////////////////////////////////////////////////////////////////////////////////
// "Cortar vídeo…" (destino `trim`): o quadro do vídeo grande, uma tira de miniaturas e duas alças para o
// início e o fim. Arrastar uma alça mostra o quadro daquele instante (decodificado pela GPU, numa linha de
// execução à parte: o mais recente pedido ganha); arrastar o meio move o trecho inteiro; Espaço toca o
// trecho (sem som). "Cortar" passa o trecho ao conversor (g_opt.trimStart/End), que corta sem recodificar
// quando dá (MP4/MOV com H.264/HEVC e AAC: o início vai para o quadro-chave anterior) e, senão, recodifica
// em H.264 pela GPU. O resultado sai ao lado: "nome (corte).mp4".

struct TrimShared {
    std::mutex m;
    std::atomic<bool> stop{false}, playing{false};
    std::atomic<LONGLONG> want{0}, playEnd{0};
    std::atomic<int> wantGen{0};
    HANDLE wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    // Do vídeo (sob `m`).
    bool opened = false, failed = false, passthrough = false, hardware = false;
    LONGLONG duration = 0;
    UINT32 width = 0, height = 0, rotation = 0, drawRotation = 0, stripRotation = 0;
    double fps = 30;
    std::wstring codec;
    // O quadro mais recente (sob `m`).
    std::vector<BYTE> frame;
    UINT32 fw = 0, fh = 0;
    LONGLONG frameTs = -1;
    int frameGen = 0;
    // A tira (sob `m`).
    std::vector<std::vector<BYTE>> strip;
    std::vector<LONGLONG> stripTs;
    UINT32 sw = 0, sth = 0;
    int stripGen = 0;
    ~TrimShared() {
        if (wake) CloseHandle(wake);
    }
};

constexpr int kStripCount = 12;

// Um leitor que entrega quadros BGRA de `w`×`h` (já em pé, como aparecem). O processador de vídeo do Windows
// gira o quadro sozinho (o giro de celular, MF_MT_VIDEO_ROTATION); se não girar, `outRot` diz quanto falta
// girar no desenho, e o tamanho pedido volta a ser o deitado.
ComPtr<IMFSourceReader> OpenFrameReader(const std::wstring& path, UINT32 w, UINT32 h, UINT32 rotation,
                                        IMFDXGIDeviceManager* mgr, UINT32& outW, UINT32& outH, UINT32& outRot,
                                        bool lowLatency = false) {
    ComPtr<IMFAttributes> ra;
    MFCreateAttributes(&ra, 4);
    ra->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);
    // Baixa latência: o decodificador entrega o quadro-chave sem esperar os seguintes (só serve à tira, onde
    // a ordem não importa).
    if (lowLatency) ra->SetUINT32(MF_LOW_LATENCY, TRUE);
    if (mgr) {
        ra->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, TRUE);
        ra->SetUnknown(MF_SOURCE_READER_D3D_MANAGER, mgr);
    }
    ComPtr<IMFSourceReader> r;
    if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), ra.Get(), &r))) return nullptr;
    const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
    r->SetStreamSelection(DWORD(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    r->SetStreamSelection(vs, TRUE);
    auto ask = [&](UINT32 aw, UINT32 ah) {
        ComPtr<IMFMediaType> rt, cur;
        MFCreateMediaType(&rt);
        rt->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        rt->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);
        MFSetAttributeSize(rt.Get(), MF_MT_FRAME_SIZE, aw, ah);
        if (FAILED(r->SetCurrentMediaType(vs, nullptr, rt.Get())) || FAILED(r->GetCurrentMediaType(vs, &cur))) return false;
        MFGetAttributeSize(cur.Get(), MF_MT_FRAME_SIZE, &outW, &outH);
        outRot = 0;
        cur->GetUINT32(MF_MT_VIDEO_ROTATION, &outRot);
        return true;
    };
    if (!ask(w, h)) return nullptr;
    if ((outRot == 90 || outRot == 270) && !ask(h, w)) return nullptr;  // Não girou: pede deitado e gira no desenho.
    return r;
}

bool CopyFrame(IMFSample* s, UINT32 w, UINT32 h, std::vector<BYTE>& out) {
    ComPtr<IMFMediaBuffer> buf;
    if (!s || FAILED(s->ConvertToContiguousBuffer(&buf))) return false;
    out.resize(size_t(w) * h * 4);
    const size_t row = size_t(w) * 4;
    ComPtr<IMF2DBuffer> b2;
    BYTE* scan0 = nullptr;
    LONG pitch = 0;
    if (SUCCEEDED(buf.As(&b2)) && SUCCEEDED(b2->Lock2D(&scan0, &pitch))) {
        for (UINT32 y = 0; y < h; y++) memcpy(&out[y * row], scan0 + LONG(y) * pitch, row);
        b2->Unlock2D();
        return true;
    }
    BYTE* data = nullptr;
    DWORD len = 0;
    if (FAILED(buf->Lock(&data, nullptr, &len))) return false;
    const bool ok = len >= row * h;
    if (ok) memcpy(out.data(), data, row * h);
    buf->Unlock();
    return ok;
}

void Seek(IMFSourceReader* r, LONGLONG ts) {
    PROPVARIANT v;
    PropVariantInit(&v);
    v.vt = VT_I8;
    v.hVal.QuadPart = std::max<LONGLONG>(0, ts);
    r->SetCurrentPosition(GUID_NULL, v);
}

void TrimDecoder(std::shared_ptr<TrimShared> sh, std::wstring path, float boxW, float boxH, float stripH) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    MFStartup(MF_VERSION);
    {
        // O que o arquivo tem: tamanho, giro, quadros por segundo, codecs, duração.
        UINT32 w = 0, h = 0, rotation = 0, fn = 30, fd = 1;
        GUID vsub{}, asub{};
        bool hasAudio = false;
        LONGLONG duration = 0;
        {
            ComPtr<IMFSourceReader> probe;
            if (SUCCEEDED(MFCreateSourceReaderFromURL(path.c_str(), nullptr, &probe))) {
                for (DWORD i = 0; i < 32; i++) {
                    ComPtr<IMFMediaType> nt;
                    const HRESULT hr = probe->GetNativeMediaType(i, 0, &nt);
                    if (hr == MF_E_INVALIDSTREAMNUMBER) break;
                    if (FAILED(hr)) continue;
                    GUID major{};
                    nt->GetGUID(MF_MT_MAJOR_TYPE, &major);
                    if (major == MFMediaType_Video && !w) {
                        nt->GetGUID(MF_MT_SUBTYPE, &vsub);
                        MFGetAttributeSize(nt.Get(), MF_MT_FRAME_SIZE, &w, &h);
                        MFVideoArea area{};
                        UINT32 got = 0;
                        if (SUCCEEDED(nt->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, reinterpret_cast<UINT8*>(&area), sizeof(area), &got)) &&
                            got == sizeof(area) && area.Area.cx > 0 && area.Area.cy > 0)
                            w = UINT32(area.Area.cx), h = UINT32(area.Area.cy);
                        nt->GetUINT32(MF_MT_VIDEO_ROTATION, &rotation);
                        MFGetAttributeRatio(nt.Get(), MF_MT_FRAME_RATE, &fn, &fd);
                    }
                    if (major == MFMediaType_Audio && !hasAudio) {
                        hasAudio = true;
                        nt->GetGUID(MF_MT_SUBTYPE, &asub);
                    }
                }
                PROPVARIANT v;
                PropVariantInit(&v);
                if (SUCCEEDED(probe->GetPresentationAttribute(DWORD(MF_SOURCE_READER_MEDIASOURCE), MF_PD_DURATION, &v)) &&
                    v.vt == VT_UI8)
                    duration = LONGLONG(v.uhVal.QuadPart);
                PropVariantClear(&v);
            }
        }
        const std::wstring ext = ExtOf(path);
        const bool mp4 = ext == L".mp4" || ext == L".m4v" || ext == L".mov";
        const bool pass = mp4 && (vsub == MFVideoFormat_H264 || vsub == MFVideoFormat_HEVC) &&
                          (!hasAudio || asub == MFAudioFormat_AAC);
        if (!w || !h || duration <= 0) {
            std::lock_guard l(sh->m);
            sh->failed = true;
            sh->opened = true;
        } else {
            // Tamanho do quadro decodificado: cabe na caixa (girado como aparece na tela).
            const bool turned = rotation == 90 || rotation == 270;
            const float dw = float(turned ? h : w), dh = float(turned ? w : h);
            const float k = std::min({boxW / dw, boxH / dh, 1.0f});
            const UINT32 ow = std::max<UINT32>(2, UINT32(dw * k) & ~1u), oh = std::max<UINT32>(2, UINT32(dh * k) & ~1u);
            const float ks = stripH / dh;
            const UINT32 tw2 = std::max<UINT32>(2, UINT32(dw * ks) & ~1u), th2 = std::max<UINT32>(2, UINT32(dh * ks) & ~1u);
            // NVDEC pelo D3D11; sem ele, o decodificador da CPU.
            ComPtr<ID3D11Device> device;
            ComPtr<IMFDXGIDeviceManager> mgr;
            {
                UINT token = 0;
                const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
                ComPtr<ID3D10Multithread> mt;
                if (SUCCEEDED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                                D3D11_CREATE_DEVICE_VIDEO_SUPPORT | D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, 2,
                                                D3D11_SDK_VERSION, &device, nullptr, nullptr)) &&
                    SUCCEEDED(device.As(&mt)) && SUCCEEDED(MFCreateDXGIDeviceManager(&token, &mgr)) &&
                    SUCCEEDED(mgr->ResetDevice(device.Get(), token)))
                    mt->SetMultithreadProtected(TRUE);
                else
                    mgr.Reset();
            }
            UINT32 fw = 0, fh = 0, sw = 0, shh = 0;
            UINT32 drawRot = 0, stripRot = 0;
            ComPtr<IMFSourceReader> reader = mgr ? OpenFrameReader(path, ow, oh, rotation, mgr.Get(), fw, fh, drawRot) : nullptr;
            const bool hardware = reader != nullptr;
            if (!reader) reader = OpenFrameReader(path, ow, oh, rotation, nullptr, fw, fh, drawRot);
            ComPtr<IMFSourceReader> stripReader =
                hardware ? OpenFrameReader(path, tw2, th2, rotation, mgr.Get(), sw, shh, stripRot, true) : nullptr;
            if (!stripReader) stripReader = OpenFrameReader(path, tw2, th2, rotation, nullptr, sw, shh, stripRot, true);
            {
                std::lock_guard l(sh->m);
                sh->opened = true;
                sh->failed = !reader;
                sh->passthrough = pass;
                sh->hardware = hardware;
                sh->duration = duration;
                sh->width = w;
                sh->height = h;
                sh->rotation = rotation;
                sh->drawRotation = drawRot;
                sh->stripRotation = stripRot;
                sh->fps = fd ? double(fn) / fd : 30;
                sh->codec = vsub == MFVideoFormat_H264 ? L"H.264" : vsub == MFVideoFormat_HEVC ? L"HEVC" : L"";
                sh->sw = sw;
                sh->sth = shh;
            }
            Log(L"cortar: %ux%u, giro %u (falta %u), %.0f s, gpu %d, sem recodificar %d", w, h, rotation, drawRot,
                duration / 1e7, hardware, pass);
            const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
            auto publish = [&](std::vector<BYTE>& px, LONGLONG ts) {
                std::lock_guard l(sh->m);
                sh->frame.swap(px);
                sh->fw = fw;
                sh->fh = fh;
                sh->frameTs = ts;
                sh->frameGen++;
            };
            // A tira, numa linha de execução própria: não disputa com o arrasto das alças.
            std::thread stripper;
            if (stripReader) {
                stripper = std::thread([sh, stripReader, sw, shh, duration] {
                    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
                    const double t0 = NowMs();
                    const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
                    for (int i = 0; i < kStripCount && !sh->stop; i++) {
                        // Um quadro-chave perto de cada ponto.
                        Seek(stripReader.Get(), LONGLONG((i + 0.5) / kStripCount * double(duration)));
                        std::vector<BYTE> tpx;
                        for (int tries = 0; tries < 4 && !sh->stop; tries++) {
                            DWORD si = 0, flags = 0;
                            LONGLONG ts = 0;
                            ComPtr<IMFSample> sample;
                            if (FAILED(stripReader->ReadSample(vs, 0, &si, &flags, &ts, &sample)) ||
                                (flags & MF_SOURCE_READERF_ENDOFSTREAM))
                                break;
                            if (sample && CopyFrame(sample.Get(), sw, shh, tpx)) {
                                std::lock_guard l(sh->m);
                                sh->strip.push_back(std::move(tpx));
                                sh->stripTs.push_back(ts);
                                sh->stripGen++;
                                break;
                            }
                        }
                    }
                    Log(L"cortar: tira em %.0f ms", NowMs() - t0);
                    CoUninitialize();
                });
            }
            int served = -1;
            std::vector<BYTE> px;
            while (reader && !sh->stop) {
                const int gen = sh->wantGen;
                const LONGLONG want = sh->want;
                if (sh->playing) {
                    // Toca de `want` até o fim do trecho, no ritmo do relógio.
                    Seek(reader.Get(), want);
                    LONGLONG first = -1;
                    double wall0 = 0;
                    while (sh->playing && !sh->stop && sh->wantGen == gen) {
                        DWORD si = 0, flags = 0;
                        LONGLONG ts = 0;
                        ComPtr<IMFSample> sample;
                        if (FAILED(reader->ReadSample(vs, 0, &si, &flags, &ts, &sample)) ||
                            (flags & MF_SOURCE_READERF_ENDOFSTREAM) || ts >= sh->playEnd) {
                            sh->playing = false;
                            break;
                        }
                        if (!sample || ts < want - 200000) continue;
                        if (first < 0) first = ts, wall0 = NowMs();
                        const double due = wall0 + double(ts - first) / 10000.0;
                        while (NowMs() < due - 1 && sh->playing && sh->wantGen == gen) Sleep(1);
                        if (CopyFrame(sample.Get(), fw, fh, px)) publish(px, ts);
                    }
                    served = sh->wantGen;
                    continue;
                }
                if (gen != served) {
                    // O quadro daquele instante: primeiro o quadro-chave (na hora), depois o exato.
                    served = gen;
                    Seek(reader.Get(), want);
                    bool first = true;
                    std::vector<BYTE> last;
                    LONGLONG lastTs = -1;
                    for (;;) {
                        DWORD si = 0, flags = 0;
                        LONGLONG ts = 0;
                        ComPtr<IMFSample> sample;
                        if (FAILED(reader->ReadSample(vs, 0, &si, &flags, &ts, &sample)) ||
                            (flags & MF_SOURCE_READERF_ENDOFSTREAM))
                            break;
                        if (!sample) continue;
                        LONGLONG dur = 0;
                        sample->GetSampleDuration(&dur);
                        // Só copia da GPU o que vai aparecer: o primeiro (na hora) e o do instante.
                        const bool hit = ts + std::max<LONGLONG>(dur, 1) > want;
                        if (hit || first) {
                            if (!CopyFrame(sample.Get(), fw, fh, last)) break;
                            lastTs = ts;
                        }
                        if (hit) break;
                        if (first) {
                            std::vector<BYTE> copy = last;
                            publish(copy, ts);
                            first = false;
                        }
                        if (sh->wantGen != gen || sh->stop) break;
                    }
                    if (lastTs >= 0 && sh->wantGen == gen) publish(last, lastTs);
                    continue;
                }
                WaitForSingleObject(sh->wake, 250);
            }
            if (stripper.joinable()) stripper.join();
        }
    }
    MFShutdown();
    CoUninitialize();
}

std::wstring ClockText(LONGLONG ticks) {
    const double sec = std::max<LONGLONG>(0, ticks) / 1e7;
    const int whole = int(sec), tenth = int((sec - whole) * 10);
    wchar_t b[32];
    if (whole >= 3600) swprintf_s(b, L"%d:%02d:%02d,%d", whole / 3600, whole / 60 % 60, whole % 60, tenth);
    else swprintf_s(b, L"%d:%02d,%d", whole / 60, whole % 60, tenth);
    return b;
}

std::wstring SpanText(LONGLONG ticks) {
    const double sec = ticks / 1e7;
    wchar_t b[32];
    if (sec < 60) swprintf_s(b, L"%.1f s", sec);
    else return ClockText(ticks);
    for (wchar_t* p = b; *p; p++)
        if (*p == L'.') *p = L',';
    return b;
}

struct TrimUi : ToolUi {
    std::wstring path;
    std::shared_ptr<TrimShared> sh = std::make_shared<TrimShared>();
    bool known = false, failed = false, passthrough = false;
    LONGLONG duration = 0, startT = 0, endT = 0;
    UINT32 rotation = 0, drawRotation = 0, stripRotation = 0;
    double fps = 30;
    float aspect = 9.0f / 16.0f;  // Altura / largura, como aparece.
    ComPtr<ID2D1Bitmap1> frame;
    int frameGen = -1, stripGen = -1;
    LONGLONG frameTs = -1;
    std::vector<ComPtr<ID2D1Bitmap1>> strip;
    int active = 0;  // 0 início, 1 fim.
    int drag = 0;    // 1 início, 2 fim, 3 o trecho.
    LONGLONG grab = 0;
    int hotHandle = 0;
    Button cancel, cut;
    int hotBtn = 0;
    bool accepted = false;
    static constexpr float kBoxW = 640, kBoxMaxH = 360, kTop = 68, kTlH = 52;

    float BoxH() const { return std::min(kBoxMaxH, kBoxW * aspect); }
    float WantHeight() override { return kTop + BoxH() + 14 + kTlH + 8 + 22 + 20 + 72; }

    D2D1_RECT_F Box() const {
        const float s = t.s, h = BoxH(), w = std::min(kBoxW, h / aspect);
        const float cx = (t.card.left + t.card.right) / 2, top = t.card.top + kTop * s;
        return {std::round(cx - w * s / 2), top, std::round(cx + w * s / 2), top + h * s};
    }
    D2D1_RECT_F Timeline() const {
        const float s = t.s, top = t.card.top + (kTop + BoxH() + 14) * s;
        return {t.card.left + 20 * s, top, t.card.right - 20 * s, top + kTlH * s};
    }
    float XOf(LONGLONG ts) const {
        const D2D1_RECT_F r = Timeline();
        return r.left + float(duration > 0 ? double(ts) / double(duration) : 0) * (r.right - r.left);
    }
    LONGLONG TimeAt(float x) const {
        const D2D1_RECT_F r = Timeline();
        return LONGLONG(std::clamp((x - r.left) / (r.right - r.left), 0.0f, 1.0f) * double(duration));
    }
    LONGLONG MinSpan() const { return std::max<LONGLONG>(5000000, LONGLONG(1e7 / std::max(1.0, fps))); }

    void Layout() override {
        cancel.text = L"Cancelar";
        cut.text = L"Cortar";
        cut.style = 1;
    }

    void Opened() override {
        auto shared = sh;
        const std::wstring p = path;
        const float s = t.s;
        Detached([shared, p, s] { TrimDecoder(shared, p, kBoxW * s, kBoxMaxH * s, kTlH * s); });
    }

    void Closing() override {
        sh->stop = true;
        sh->playing = false;
        SetEvent(sh->wake);
    }

    void Request(LONGLONG ts) {
        sh->playing = false;
        sh->want = ts;
        sh->wantGen++;
        SetEvent(sh->wake);
    }

    ComPtr<ID2D1Bitmap1> MakeBitmap(const std::vector<BYTE>& px, UINT32 w, UINT32 h) {
        ComPtr<ID2D1Bitmap1> b;
        if (px.size() < size_t(w) * h * 4) return b;
        auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                             D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96);
        t.dc->CreateBitmap(D2D1::SizeU(w, h), px.data(), w * 4, props, &b);
        return b;
    }

    void Sync() {
        std::lock_guard l(sh->m);
        if (!known && sh->opened) {
            known = true;
            failed = sh->failed;
            passthrough = sh->passthrough;
            duration = sh->duration;
            rotation = sh->rotation;
            drawRotation = sh->drawRotation;
            stripRotation = sh->stripRotation;
            fps = sh->fps;
            endT = duration;
            const bool turned = rotation == 90 || rotation == 270;
            if (sh->width && sh->height)
                aspect = std::clamp(float(turned ? sh->width : sh->height) / float(turned ? sh->height : sh->width), 0.3f, 2.0f);
            if (!failed) Request(0);
        }
        if (sh->frameGen != frameGen && !sh->frame.empty()) {
            frameGen = sh->frameGen;
            frameTs = sh->frameTs;
            // Mesmo tamanho: reaproveita o bitmap.
            if (frame && frame->GetPixelSize().width == sh->fw && frame->GetPixelSize().height == sh->fh) {
                const D2D1_RECT_U all{0, 0, sh->fw, sh->fh};
                frame->CopyFromMemory(&all, sh->frame.data(), sh->fw * 4);
            } else {
                frame = MakeBitmap(sh->frame, sh->fw, sh->fh);
            }
        }
        if (sh->stripGen != stripGen) {
            stripGen = sh->stripGen;
            for (size_t i = strip.size(); i < sh->strip.size(); i++) strip.push_back(MakeBitmap(sh->strip[i], sh->sw, sh->sth));
        }
    }

    // Um bitmap girado `rot` graus (o que o decodificador não girou) e cabendo em `r`; `cover` preenche
    // cortando as bordas. O giro do vídeo (MF_MT_VIDEO_ROTATION) é o que falta para ficar em pé, no sentido
    // horário da tela.
    void DrawTurned(ID2D1Bitmap1* b, D2D1_RECT_F r, bool cover, float alpha, UINT32 rot) {
        if (!b) return;
        const D2D1_SIZE_F z = b->GetSize();
        const bool turned = rot == 90 || rot == 270;
        const float dw = turned ? z.height : z.width, dh = turned ? z.width : z.height;
        const float rw = r.right - r.left, rh = r.bottom - r.top;
        const float k = cover ? std::max(rw / dw, rh / dh) : std::min(rw / dw, rh / dh);
        const D2D1_POINT_2F c{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
        D2D1::Matrix3x2F base;
        t.dc->GetTransform(&base);
        t.dc->SetTransform(D2D1::Matrix3x2F::Rotation(float(rot), c) * base);
        const float w = z.width * k, h = z.height * k;
        t.dc->DrawBitmap(b, {c.x - w / 2, c.y - h / 2, c.x + w / 2, c.y + h / 2}, alpha,
                         D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
        t.dc->SetTransform(base);
    }

    void Draw(double) override {
        Sync();
        const float s = t.s;
        auto& dc = t.dc;
        const D2D1_RECT_F box = Box();
        // O quadro.
        t.brush->SetColor(Rgba(0x000000, 0.45f));
        dc->FillRoundedRectangle({box, 6 * s, 6 * s}, t.brush.Get());
        if (frame) {
            ComPtr<ID2D1RoundedRectangleGeometry> clip;
            t.factory->CreateRoundedRectangleGeometry({box, 6 * s, 6 * s}, &clip);
            dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), clip.Get()), nullptr);
            DrawTurned(frame.Get(), box, false, 1, drawRotation);
            dc->PopLayer();
        } else if (known && failed) {
            Text(L"O Windows não lê este vídeo", t.fBodyCenter.Get(), box, Rgba(0xFFFFFF, 0.8f));
        } else {
            DrawSpinner({(box.left + box.right) / 2, (box.top + box.bottom) / 2}, 14 * s);
        }
        if (sh->playing) {
            // Tocando: um botão de pausa discreto no canto (Espaço para).
            const D2D1_POINT_2F c{box.left + 26 * s, box.top + 26 * s};
            t.brush->SetColor(Rgba(0x000000, 0.5f));
            dc->FillEllipse({c, 16 * s, 16 * s}, t.brush.Get());
            t.brush->SetColor(Rgba(0xFFFFFF, 0.9f));
            dc->FillRectangle({c.x - 5 * s, c.y - 6 * s, c.x - 2 * s, c.y + 6 * s}, t.brush.Get());
            dc->FillRectangle({c.x + 2 * s, c.y - 6 * s, c.x + 5 * s, c.y + 6 * s}, t.brush.Get());
        }
        // A linha do tempo: tira de miniaturas, o trecho escolhido e as alças.
        const D2D1_RECT_F tl = Timeline();
        ComPtr<ID2D1RoundedRectangleGeometry> tlClip;
        t.factory->CreateRoundedRectangleGeometry({tl, 6 * s, 6 * s}, &tlClip);
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), tlClip.Get()), nullptr);
        t.brush->SetColor(Rgba(0xFFFFFF, 0.06f));
        dc->FillRectangle(tl, t.brush.Get());
        const float tile = (tl.right - tl.left) / kStripCount;
        for (size_t i = 0; i < strip.size() && i < size_t(kStripCount); i++) {
            const D2D1_RECT_F cell{tl.left + tile * i, tl.top, tl.left + tile * (i + 1) + 0.5f, tl.bottom};
            dc->PushAxisAlignedClip(cell, D2D1_ANTIALIAS_MODE_ALIASED);
            DrawTurned(strip[i].Get(), cell, true, 0.9f, stripRotation);
            dc->PopAxisAlignedClip();
        }
        if (known && !failed) {
            const float x0 = XOf(startT), x1 = XOf(endT);
            t.brush->SetColor(Rgba(0, 0.6f));
            dc->FillRectangle({tl.left, tl.top, x0, tl.bottom}, t.brush.Get());
            dc->FillRectangle({x1, tl.top, tl.right, tl.bottom}, t.brush.Get());
        }
        dc->PopLayer();
        if (known && !failed) {
            const float x0 = XOf(startT), x1 = XOf(endT), hw = 10 * s;
            t.brush->SetColor(Rgba(t.accent));
            dc->FillRectangle({x0, tl.top, x1, tl.top + 2 * s}, t.brush.Get());
            dc->FillRectangle({x0, tl.bottom - 2 * s, x1, tl.bottom}, t.brush.Get());
            auto handle = [&](float x, bool left, bool hot) {
                const D2D1_RECT_F h{left ? x - hw : x, tl.top - 2 * s, left ? x : x + hw, tl.bottom + 2 * s};
                t.brush->SetColor(Rgba(t.accent));
                dc->FillRoundedRectangle({h, 3 * s, 3 * s}, t.brush.Get());
                if (hot) {
                    t.brush->SetColor(Rgba(0xFFFFFF, 0.18f));
                    dc->FillRoundedRectangle({h, 3 * s, 3 * s}, t.brush.Get());
                }
                const float cx = (h.left + h.right) / 2, cy = (h.top + h.bottom) / 2;
                t.brush->SetColor(Rgba(0xFFFFFF, 0.9f));
                dc->FillRoundedRectangle({{cx - 1 * s, cy - 8 * s, cx + 1 * s, cy + 8 * s}, s, s}, t.brush.Get());
            };
            handle(x0, true, hotHandle == 1 || drag == 1);
            handle(x1, false, hotHandle == 2 || drag == 2);
            // O quadro mostrado.
            if (frameTs >= 0) {
                const float x = std::clamp(XOf(frameTs), tl.left, tl.right);
                t.brush->SetColor(Rgba(0xFFFFFF, 0.9f));
                dc->FillRectangle({x - 1 * s, tl.top + 4 * s, x + 1 * s, tl.bottom - 4 * s}, t.brush.Get());
            }
            // Tempos.
            const float y = tl.bottom + 8 * s;
            const D2D1_RECT_F row{tl.left, y, tl.right, y + 22 * s};
            Text(L"Início " + ClockText(startT), t.fDetail.Get(), row, Rgba(0xFFFFFF, active == 0 ? 0.95f : 0.6f));
            Text(L"Duração " + SpanText(endT - startT), t.fDetailC.Get(), row, Rgba(0xFFFFFF, 0.8f));
            Text(L"Fim " + ClockText(endT), t.fHint.Get(), row, Rgba(0xFFFFFF, active == 1 ? 0.95f : 0.6f));
            const std::wstring hint = passthrough ? L"Sem recodificar: o corte começa no quadro-chave mais próximo antes do início · Espaço toca"
                                                  : L"Recodifica em H.264 pela placa de vídeo · Espaço toca";
            Text(hint, t.fDetail.Get(), {tl.left, row.bottom, tl.right, row.bottom + 20 * s}, Rgba(0xFFFFFF, 0.42f));
        }
        cut.enabled = known && !failed && (startT > 500000 || endT < duration - 500000);
        LayoutFooter({&cancel, &cut});
        DrawButton(cancel, hotBtn == 1);
        DrawButton(cut, hotBtn == 2);
    }

    int HandleAt(POINT p) const {
        if (!known || failed) return 0;
        const D2D1_RECT_F tl = Timeline();
        if (p.y < tl.top - 8 * t.s || p.y > tl.bottom + 8 * t.s) return 0;
        const float x0 = XOf(startT), x1 = XOf(endT), reach = 12 * t.s;
        const float d0 = std::abs(p.x - (x0 - 5 * t.s)), d1 = std::abs(p.x - (x1 + 5 * t.s));
        if (d0 <= reach && d0 <= d1) return 1;
        if (d1 <= reach) return 2;
        if (p.x > x0 && p.x < x1) return 3;
        return 0;
    }

    void SetHandle(int which, LONGLONG ts) {
        const LONGLONG span = MinSpan();
        if (which == 1) startT = std::clamp<LONGLONG>(ts, 0, endT - span);
        else endT = std::clamp<LONGLONG>(ts, startT + span, duration);
        active = which - 1;
        Request(active == 0 ? startT : std::max<LONGLONG>(0, endT - LONGLONG(1e7 / std::max(1.0, fps))));
    }

    void Move(POINT p) override {
        hotBtn = cancel.Hit(p) ? 1 : cut.Hit(p) ? 2 : 0;
        if (drag == 1 || drag == 2) {
            SetHandle(drag, TimeAt(float(p.x)));
        } else if (drag == 3) {
            const LONGLONG span = endT - startT;
            startT = std::clamp<LONGLONG>(TimeAt(float(p.x)) - grab, 0, duration - span);
            endT = startT + span;
            Request(active == 0 ? startT : endT - LONGLONG(1e7 / std::max(1.0, fps)));
        }
        hotHandle = drag ? 0 : HandleAt(p);
    }
    void Leave() override {
        hotBtn = 0;
        hotHandle = 0;
    }

    void Down(POINT p) override {
        if (!known || failed) return;
        const int h = HandleAt(p);
        if (h == 1 || h == 2) {
            drag = h;
            active = h - 1;
            sh->playing = false;
            return;
        }
        if (h == 3) {
            drag = 3;
            grab = TimeAt(float(p.x)) - startT;
            sh->playing = false;
            return;
        }
        const D2D1_RECT_F tl = Timeline();
        if (InRect(p, {tl.left - 10 * t.s, tl.top - 6 * t.s, tl.right + 10 * t.s, tl.bottom + 6 * t.s})) {
            // Fora do trecho: a alça mais perto vem até o clique.
            const LONGLONG at = TimeAt(float(p.x));
            drag = std::llabs(at - startT) <= std::llabs(at - endT) ? 1 : 2;
            SetHandle(drag, at);
        }
    }

    void Up(POINT p) override {
        if (drag) {
            drag = 0;
            return;
        }
        if (cancel.Hit(p)) ToolClose();
        else if (cut.Hit(p)) Accept();
    }

    void Accept() {
        if (!cut.enabled) return;
        accepted = true;
        ToolClose();
    }

    bool Key(WPARAM vk) override {
        if (!known || failed) return false;
        const bool shift = GetKeyState(VK_SHIFT) < 0;
        const LONGLONG step = shift ? 10000000 : 1000000;
        switch (vk) {
            case VK_LEFT: SetHandle(active + 1, (active == 0 ? startT : endT) - step); return true;
            case VK_RIGHT: SetHandle(active + 1, (active == 0 ? startT : endT) + step); return true;
            case VK_HOME: SetHandle(active + 1, 0); return true;
            case VK_END: SetHandle(active + 1, duration); return true;
            case VK_TAB:
                active = 1 - active;
                Request(active == 0 ? startT : endT - LONGLONG(1e7 / std::max(1.0, fps)));
                return true;
            case VK_SPACE:
                if (sh->playing) {
                    sh->playing = false;
                } else {
                    sh->want = startT;
                    sh->playEnd = endT;
                    sh->wantGen++;
                    sh->playing = true;
                    SetEvent(sh->wake);
                }
                return true;
            case VK_RETURN: Accept(); return true;
        }
        return false;
    }

    HCURSOR Cursor(POINT p) override {
        const int h = drag ? drag : HandleAt(p);
        if (h == 1 || h == 2) return LoadCursorW(nullptr, IDC_SIZEWE);
        if (h == 3) return LoadCursorW(nullptr, IDC_SIZEALL);
        return nullptr;
    }
};

// Devolve true se a pessoa escolheu um trecho (em g_opt.trimStart/End).
bool RunTrim(HINSTANCE inst, const std::vector<std::wstring>& files) {
    if (files.empty()) return false;
    TrimUi ui;
    ui.path = files[0];
    ui.title = L"Cortar vídeo";
    ui.subtitle = NameOf(files[0]);
    ui.width = 680;
    ui.maxHeight = TrimUi::kTop + TrimUi::kBoxMaxH + 14 + TrimUi::kTlH + 8 + 22 + 20 + 72;
    Log(L"cortar: %ls", files[0].c_str());
    RunToolWindow(inst, ui);
    if (!ui.accepted) return false;
    g_opt.trimStart = ui.startT;
    g_opt.trimEnd = ui.endT;
    Log(L"cortar: de %ls a %ls", ClockText(ui.startT).c_str(), ClockText(ui.endT).c_str());
    return true;
}
