////////////////////////////////////////////////////////////////////////////////
// Mídia para os cartões (Cortar vídeo, Espiar) e o conversor: ler o que um vídeo tem, quadros BGRA já em pé
// (o giro de celular aplicado pelo processador de vídeo do Windows), som pelo WASAPI e um relógio para o vídeo
// seguir o som. Tudo em linhas de execução próprias; o cartão só lê o quadro mais recente a cada vsync.
// Incluído pelo lv-convert.cpp antes do Transcode.

double NowMs();

struct MediaInfo {
    bool video = false, audio = false;
    UINT32 w = 0, h = 0;  // Visíveis, sem girar (como gravado).
    UINT32 rotation = 0;  // MF_MT_VIDEO_ROTATION: quanto girar no sentido horário da tela para ficar em pé.
    double fps = 30;
    LONGLONG duration = 0;  // 100 ns.
    GUID vsub{}, asub{};
    UINT32 aRate = 0, aChannels = 0;
    bool Turned() const { return rotation == 90 || rotation == 270; }
    UINT32 DispW() const { return Turned() ? h : w; }  // Em pé, como aparece.
    UINT32 DispH() const { return Turned() ? w : h; }
};

bool ProbeMedia(const std::wstring& path, MediaInfo& mi) {
    ComPtr<IMFSourceReader> r;
    if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), nullptr, &r))) return false;
    for (DWORD i = 0; i < 32; i++) {
        ComPtr<IMFMediaType> nt;
        const HRESULT hr = r->GetNativeMediaType(i, 0, &nt);
        if (hr == MF_E_INVALIDSTREAMNUMBER) break;
        if (FAILED(hr)) continue;
        GUID major{};
        nt->GetGUID(MF_MT_MAJOR_TYPE, &major);
        if (major == MFMediaType_Video && !mi.video) {
            mi.video = true;
            nt->GetGUID(MF_MT_SUBTYPE, &mi.vsub);
            MFGetAttributeSize(nt.Get(), MF_MT_FRAME_SIZE, &mi.w, &mi.h);
            MFVideoArea area{};
            UINT32 got = 0;
            if (SUCCEEDED(nt->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, reinterpret_cast<UINT8*>(&area), sizeof(area), &got)) &&
                got == sizeof(area) && area.Area.cx > 0 && area.Area.cy > 0 && UINT32(area.Area.cx) <= mi.w &&
                UINT32(area.Area.cy) <= mi.h)
                mi.w = UINT32(area.Area.cx), mi.h = UINT32(area.Area.cy);
            nt->GetUINT32(MF_MT_VIDEO_ROTATION, &mi.rotation);
            UINT32 fn = 0, fd = 0;
            if (SUCCEEDED(MFGetAttributeRatio(nt.Get(), MF_MT_FRAME_RATE, &fn, &fd)) && fn && fd) mi.fps = double(fn) / fd;
        }
        if (major == MFMediaType_Audio && !mi.audio) {
            mi.audio = true;
            nt->GetGUID(MF_MT_SUBTYPE, &mi.asub);
            mi.aRate = MFGetAttributeUINT32(nt.Get(), MF_MT_AUDIO_SAMPLES_PER_SECOND, 0);
            mi.aChannels = MFGetAttributeUINT32(nt.Get(), MF_MT_AUDIO_NUM_CHANNELS, 0);
        }
    }
    PROPVARIANT v;
    PropVariantInit(&v);
    if (SUCCEEDED(r->GetPresentationAttribute(DWORD(MF_SOURCE_READER_MEDIASOURCE), MF_PD_DURATION, &v)) && v.vt == VT_UI8)
        mi.duration = LONGLONG(v.uhVal.QuadPart);
    PropVariantClear(&v);
    return mi.video || mi.audio;
}

// NVDEC pelo D3D11 (nullptr se não der: o leitor usa o decodificador da CPU).
ComPtr<IMFDXGIDeviceManager> MakeVideoManager() {
    ComPtr<ID3D11Device> device;
    ComPtr<IMFDXGIDeviceManager> mgr;
    UINT token = 0;
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
    ComPtr<ID3D10Multithread> mt;
    if (SUCCEEDED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                    D3D11_CREATE_DEVICE_VIDEO_SUPPORT | D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, 2,
                                    D3D11_SDK_VERSION, &device, nullptr, nullptr)) &&
        SUCCEEDED(device.As(&mt)) && SUCCEEDED(MFCreateDXGIDeviceManager(&token, &mgr)) &&
        SUCCEEDED(mgr->ResetDevice(device.Get(), token))) {
        mt->SetMultithreadProtected(TRUE);
        return mgr;
    }
    return nullptr;
}

// Pede ao leitor `w`×`h` em pé (`rotation` é o giro do arquivo). O processador de vídeo do Windows gira o
// quadro sozinho quando o tamanho pedido é o em pé; se ele não girar, pede o deitado e `outRot` diz quanto
// falta girar (no desenho, ou na marca do arquivo de saída). Pedir o deitado com ele girando dá faixas pretas.
bool AskUpright(IMFSourceReader* r, DWORD stream, const GUID& subtype, UINT32 w, UINT32 h, UINT32 rotation,
                IMFMediaType* extra, UINT32& outW, UINT32& outH, UINT32& outRot, ComPtr<IMFMediaType>* current = nullptr) {
    auto ask = [&](UINT32 aw, UINT32 ah) {
        ComPtr<IMFMediaType> rt, cur;
        MFCreateMediaType(&rt);
        if (extra) extra->CopyAllItems(rt.Get());
        rt->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        rt->SetGUID(MF_MT_SUBTYPE, subtype);
        MFSetAttributeSize(rt.Get(), MF_MT_FRAME_SIZE, aw, ah);
        if (FAILED(r->SetCurrentMediaType(stream, nullptr, rt.Get())) || FAILED(r->GetCurrentMediaType(stream, &cur)))
            return false;
        MFGetAttributeSize(cur.Get(), MF_MT_FRAME_SIZE, &outW, &outH);
        outRot = 0;
        cur->GetUINT32(MF_MT_VIDEO_ROTATION, &outRot);
        if (current) *current = cur;
        return true;
    };
    const bool turned = rotation == 90 || rotation == 270;
    if (!ask(w, h)) return false;
    if ((outRot == 90 || outRot == 270) && turned && !ask(h, w)) return false;
    return true;
}

ComPtr<IMFSourceReader> OpenFrameReader(const std::wstring& path, UINT32 w, UINT32 h, UINT32 rotation,
                                        IMFDXGIDeviceManager* mgr, UINT32& outW, UINT32& outH, UINT32& outRot,
                                        bool lowLatency = false) {
    ComPtr<IMFAttributes> ra;
    MFCreateAttributes(&ra, 4);
    ra->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);
    // Baixa latência: o decodificador entrega o quadro-chave sem esperar os seguintes (só para miniaturas,
    // onde a ordem não importa).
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
    if (!AskUpright(r.Get(), vs, MFVideoFormat_RGB32, w, h, rotation, nullptr, outW, outH, outRot)) return nullptr;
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

// Espera até `ms` (NowMs) com um temporizador de alta resolução (Sleep(1) pode dormir 15 ms).
HANDLE MakeTimer() { return CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS); }
void SleepUntil(double ms, HANDLE timer) {
    const double left = ms - NowMs();
    if (left <= 0) return;
    if (timer) {
        LARGE_INTEGER due;
        due.QuadPart = -LONGLONG(left * 10000.0);
        if (SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE)) {
            WaitForSingleObject(timer, DWORD(left) + 50);
            return;
        }
    }
    Sleep(DWORD(std::max(1.0, left)));
}

////////////////////////////////////////////////////////////////////////////////
// Som: decodifica do arquivo (PCM float) e toca pelo WASAPI compartilhado, que converte taxa e canais
// sozinho. `position` é o instante que está saindo da caixa de som agora: o relógio do vídeo.

#ifndef AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM
#define AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM 0x80000000
#endif
#ifndef AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY
#define AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY 0x08000000
#endif

struct AudioOut {
    std::thread th;
    std::atomic<bool> stop{false}, done{false};
    std::atomic<LONGLONG> position{-1};
    void Play(const std::wstring& path, LONGLONG from, LONGLONG until) {
        Halt();
        stop = false;
        done = false;
        position = -1;
        th = std::thread([this, path, from, until] {
            try {
                Run(path, from, until);
            } catch (...) {
                Log(L"som: exceção 0x%08lX", static_cast<unsigned long>(winrt::to_hresult()));
                done = true;
            }
        });
    }
    void Halt() {
        stop = true;
        if (th.joinable()) th.join();
        position = -1;
    }
    ~AudioOut() { Halt(); }

    void Run(std::wstring path, LONGLONG from, LONGLONG until) {
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        MFStartup(MF_VERSION);
        HANDLE ev = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        [&] {
            ComPtr<IMFSourceReader> r;
            if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), nullptr, &r))) return;
            const DWORD as = DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM);
            r->SetStreamSelection(DWORD(MF_SOURCE_READER_ALL_STREAMS), FALSE);
            if (FAILED(r->SetStreamSelection(as, TRUE))) return;
            ComPtr<IMFMediaType> pt, cur;
            MFCreateMediaType(&pt);
            pt->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
            pt->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_Float);
            if (FAILED(r->SetCurrentMediaType(as, nullptr, pt.Get()))) {
                pt->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
                pt->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
                if (FAILED(r->SetCurrentMediaType(as, nullptr, pt.Get()))) return;
            }
            if (FAILED(r->GetCurrentMediaType(as, &cur))) return;
            WAVEFORMATEX* wf = nullptr;
            UINT32 wfSize = 0;
            if (FAILED(MFCreateWaveFormatExFromMFMediaType(cur.Get(), &wf, &wfSize)) || !wf) return;
            std::unique_ptr<WAVEFORMATEX, void (*)(void*)> hold(wf, CoTaskMemFree);
            const size_t block = wf->nBlockAlign;
            const double rate = wf->nSamplesPerSec;
            if (!block || rate <= 0) return;
            Seek(r.Get(), from);
            ComPtr<IMMDeviceEnumerator> en;
            ComPtr<IMMDevice> dev;
            ComPtr<IAudioClient> ac;
            if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) ||
                FAILED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) ||
                FAILED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(ac.GetAddressOf()))))
                return;
            HRESULT hr = ac->Initialize(AUDCLNT_SHAREMODE_SHARED,
                                        AUDCLNT_STREAMFLAGS_EVENTCALLBACK | AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM |
                                            AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,
                                        1000000, 0, wf, nullptr);
            if (FAILED(hr)) {
                Log(L"som: WASAPI recusou o formato (%ls)", HrText(hr).c_str());
                return;
            }
            UINT32 frames = 0;
            ComPtr<IAudioRenderClient> rc;
            ComPtr<IAudioClock> clk;
            UINT64 freq = 1;
            if (FAILED(ac->GetBufferSize(&frames)) || FAILED(ac->SetEventHandle(ev)) ||
                FAILED(ac->GetService(IID_PPV_ARGS(&rc))) || FAILED(ac->GetService(IID_PPV_ARGS(&clk))) ||
                FAILED(clk->GetFrequency(&freq)) || !freq)
                return;
            std::vector<BYTE> q;
            size_t qpos = 0;
            bool eos = false;
            LONGLONG base = -1;
            auto refill = [&] {
                while (q.size() - qpos < block * frames * 2 && !eos && !stop) {
                    DWORD si = 0, flags = 0;
                    LONGLONG ts = 0;
                    ComPtr<IMFSample> s;
                    if (FAILED(r->ReadSample(as, 0, &si, &flags, &ts, &s)) || (flags & MF_SOURCE_READERF_ENDOFSTREAM)) {
                        eos = true;
                        break;
                    }
                    if (!s) continue;
                    ComPtr<IMFMediaBuffer> b;
                    BYTE* d = nullptr;
                    DWORD len = 0;
                    if (FAILED(s->ConvertToContiguousBuffer(&b)) || FAILED(b->Lock(&d, nullptr, &len))) continue;
                    size_t skip = 0, take = len - len % block;
                    if (ts < from) skip = std::min(take, size_t(double(from - ts) * rate / 1e7) * block);
                    const LONGLONG end = ts + LONGLONG(double(take / block) * 1e7 / rate);
                    if (until > 0 && end > until) {
                        take = std::min(take, size_t(std::max(0.0, double(until - ts) * rate / 1e7)) * block);
                        eos = true;
                    }
                    if (skip < take) {
                        if (base < 0) base = ts + LONGLONG(double(skip / block) * 1e7 / rate);
                        if (qpos) {
                            q.erase(q.begin(), q.begin() + std::ptrdiff_t(qpos));
                            qpos = 0;
                        }
                        q.insert(q.end(), d + skip, d + take);
                    }
                    b->Unlock();
                }
            };
            auto feed = [&] {
                UINT32 pad = 0;
                if (FAILED(ac->GetCurrentPadding(&pad))) return;
                const UINT32 n = UINT32(std::min<size_t>(frames - pad, (q.size() - qpos) / block));
                BYTE* dst = nullptr;
                if (n && SUCCEEDED(rc->GetBuffer(n, &dst))) {
                    memcpy(dst, q.data() + qpos, size_t(n) * block);
                    qpos += size_t(n) * block;
                    rc->ReleaseBuffer(n, 0);
                }
            };
            refill();
            feed();
            if (base < 0) return;
            ac->Start();
            Log(L"som: tocando de %.2f s, %u Hz, %u canais", base / 1e7, wf->nSamplesPerSec, wf->nChannels);
            while (!stop) {
                WaitForSingleObject(ev, 100);
                feed();
                refill();
                UINT64 pos = 0;
                if (SUCCEEDED(clk->GetPosition(&pos, nullptr))) position = base + LONGLONG(double(pos) * 1e7 / double(freq));
                UINT32 pad = 0;
                ac->GetCurrentPadding(&pad);
                if (eos && qpos >= q.size() && pad == 0) break;
            }
            ac->Stop();
        }();
        done = true;
        CloseHandle(ev);
        MFShutdown();
        CoUninitialize();
    }
};

////////////////////////////////////////////////////////////////////////////////
// O quadro grande: Show(t) mostra o quadro daquele instante (primeiro o quadro-chave, na hora, depois o
// exato); Play(de, até) toca com som, preso ao relógio do som. O pedido mais recente ganha.

struct VideoFeed {
    std::mutex m;
    std::atomic<bool> stop{false}, playing{false}, sound{true};
    std::atomic<LONGLONG> want{0}, playEnd{0};
    std::atomic<int> wantGen{0};
    HANDLE wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    // Sob `m`.
    bool opened = false, failed = false, hardware = false;
    MediaInfo info;
    UINT32 drawRotation = 0;  // O que o processador não girou.
    std::vector<BYTE> frame;
    UINT32 fw = 0, fh = 0;
    LONGLONG frameTs = -1;
    int frameGen = 0;
    ~VideoFeed() {
        if (wake) CloseHandle(wake);
    }
    void Show(LONGLONG t) {
        playing = false;
        want = t;
        wantGen++;
        SetEvent(wake);
    }
    void Play(LONGLONG from, LONGLONG until) {
        want = from;
        playEnd = until;
        wantGen++;
        playing = true;
        SetEvent(wake);
    }
    void Pause() {
        playing = false;
        SetEvent(wake);
    }
    void Stop() {
        stop = true;
        playing = false;
        SetEvent(wake);
    }
};

// `boxW`×`boxH`: o maior tamanho em que o quadro vai aparecer (pixels).
void VideoFeedThread(std::shared_ptr<VideoFeed> f, std::wstring path, float boxW, float boxH) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    MFStartup(MF_VERSION);
    {
        MediaInfo mi;
        const bool ok = ProbeMedia(path, mi) && mi.video && mi.w && mi.h && mi.duration > 0;
        ComPtr<IMFDXGIDeviceManager> mgr;
        ComPtr<IMFSourceReader> reader;
        UINT32 fw = 0, fh = 0, drawRot = 0;
        bool hardware = false;
        if (ok) {
            const float k = std::min({boxW / float(mi.DispW()), boxH / float(mi.DispH()), 1.0f});
            const UINT32 ow = std::max<UINT32>(2, UINT32(mi.DispW() * k) & ~1u),
                         oh = std::max<UINT32>(2, UINT32(mi.DispH() * k) & ~1u);
            mgr = MakeVideoManager();
            if (mgr) reader = OpenFrameReader(path, ow, oh, mi.rotation, mgr.Get(), fw, fh, drawRot);
            hardware = reader != nullptr;
            if (!reader) reader = OpenFrameReader(path, ow, oh, mi.rotation, nullptr, fw, fh, drawRot);
        }
        {
            std::lock_guard l(f->m);
            f->opened = true;
            f->failed = !reader;
            f->info = mi;
            f->hardware = hardware;
            f->drawRotation = drawRot;
        }
        Log(L"vídeo: %ux%u, giro %u (falta %u), %.1f s, %.2f fps, som %d, gpu %d", mi.w, mi.h, mi.rotation, drawRot,
            mi.duration / 1e7, mi.fps, mi.audio, hardware);
        const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
        LONGLONG publishedTs = -1;
        auto publish = [&](std::vector<BYTE>& px, LONGLONG ts) {
            publishedTs = ts;
            std::lock_guard l(f->m);
            f->frame.swap(px);
            f->fw = fw;
            f->fh = fh;
            f->frameTs = ts;
            f->frameGen++;
        };
        AudioOut audio;
        HANDLE timer = MakeTimer();
        int served = -1;
        std::vector<BYTE> px;
        // Onde o leitor está: o último quadro lido e quanto ele dura. Pedir um instante logo à frente (o
        // quadro seguinte, a agulha andando) continua a leitura sem voltar ao quadro-chave.
        LONGLONG readTs = -1, readDur = 0;
        while (reader && !f->stop) {
            const int gen = f->wantGen;
            const LONGLONG want = f->want;
            if (f->playing) {
                served = gen;
                Seek(reader.Get(), want);
                readTs = -1;
                const LONGLONG until = f->playEnd;
                const bool withSound = mi.audio && f->sound;
                if (withSound) audio.Play(path, want, until);
                // O relógio: o som quando ele está tocando, senão o tempo de parede desde a última leitura.
                LONGLONG anchorTs = want;
                double anchorMs = NowMs();
                bool started = false;
                while (f->playing && !f->stop && f->wantGen == gen) {
                    DWORD si = 0, flags = 0;
                    LONGLONG ts = 0;
                    ComPtr<IMFSample> sample;
                    if (FAILED(reader->ReadSample(vs, 0, &si, &flags, &ts, &sample)) ||
                        (flags & MF_SOURCE_READERF_ENDOFSTREAM) || (until > 0 && ts >= until)) {
                        // Espera o som acabar de sair antes de parar.
                        while (withSound && !audio.done && f->playing && f->wantGen == gen && !f->stop) Sleep(10);
                        f->playing = false;
                        break;
                    }
                    if (!sample) continue;
                    LONGLONG dur = 0;
                    sample->GetSampleDuration(&dur);
                    if (ts + std::max<LONGLONG>(dur, 1) <= want) continue;  // Antes do pedido (do quadro-chave até lá).
                    if (!started) {
                        started = true;
                        anchorTs = ts;
                        anchorMs = NowMs();
                    }
                    for (;;) {
                        if (!f->playing || f->stop || f->wantGen != gen) break;
                        if (withSound && !audio.done) {
                            const LONGLONG p = audio.position;
                            if (p >= 0) {
                                anchorTs = p;
                                anchorMs = NowMs();
                            } else if (NowMs() - anchorMs < 400) {
                                // O som ainda não saiu: o primeiro quadro espera por ele (sem adiantar o vídeo).
                                if (ts > anchorTs) {
                                    SleepUntil(NowMs() + 2, timer);
                                    continue;
                                }
                                break;
                            }
                        }
                        const double clockMs = anchorMs + double(ts - anchorTs) / 10000.0;
                        if (NowMs() >= clockMs - 1) break;
                        SleepUntil(std::min(clockMs - 1, NowMs() + 8), timer);
                    }
                    if (!f->playing || f->stop || f->wantGen != gen) break;
                    readTs = ts;
                    readDur = dur;
                    if (CopyFrame(sample.Get(), fw, fh, px)) publish(px, ts);
                }
                audio.Halt();
                Log(L"tocar: parou em %.2f s (som %d)", readTs / 1e7, withSound);
                continue;
            }
            if (gen != served) {
                served = gen;
                // O quadro na tela já é o daquele instante: nada a fazer.
                if (readTs >= 0 && readTs == publishedTs && want >= readTs && want < readTs + std::max<LONGLONG>(readDur, 1))
                    continue;
                bool first = true;
                if (readTs >= 0 && want > readTs && want - readTs < 20000000) {
                    first = false;  // Continua de onde parou: só o quadro pedido aparece.
                } else {
                    Seek(reader.Get(), want);
                    readTs = -1;
                }
                std::vector<BYTE> last;
                LONGLONG lastTs = -1;
                for (;;) {
                    DWORD si = 0, flags = 0;
                    LONGLONG ts = 0;
                    ComPtr<IMFSample> sample;
                    if (FAILED(reader->ReadSample(vs, 0, &si, &flags, &ts, &sample)) ||
                        (flags & MF_SOURCE_READERF_ENDOFSTREAM)) {
                        readTs = -1;  // No fim: o próximo pedido busca de novo.
                        break;
                    }
                    if (!sample) continue;
                    LONGLONG dur = 0;
                    sample->GetSampleDuration(&dur);
                    readTs = ts;
                    readDur = dur;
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
                    if (f->wantGen != gen || f->stop) break;
                }
                if (lastTs >= 0 && f->wantGen == gen) publish(last, lastTs);
                continue;
            }
            WaitForSingleObject(f->wake, 250);
        }
        if (timer) CloseHandle(timer);
    }
    MFShutdown();
    CoUninitialize();
}

////////////////////////////////////////////////////////////////////////////////
// Miniaturas: a tira (N pontos do vídeo) e a do mouse (o quadro-chave perto do instante sob o ponteiro, o
// pedido mais recente ganha). Um leitor de baixa latência: o quadro-chave sai sem esperar os seguintes.

struct ThumbFeed {
    std::mutex m;
    std::atomic<bool> stop{false};
    std::atomic<LONGLONG> hoverWant{-1};
    std::atomic<int> hoverGen{0};
    HANDLE wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    // Sob `m`.
    UINT32 tw = 0, th = 0, rot = 0;
    std::vector<std::vector<BYTE>> strip;
    std::vector<LONGLONG> stripTs;
    int stripGen = 0;
    std::vector<BYTE> hover;
    LONGLONG hoverTs = -1;
    int hoverServed = -1;
    ~ThumbFeed() {
        if (wake) CloseHandle(wake);
    }
    void Hover(LONGLONG t) {
        if (hoverWant == t) return;
        hoverWant = t;
        hoverGen++;
        SetEvent(wake);
    }
    void Stop() {
        stop = true;
        SetEvent(wake);
    }
};

void ThumbFeedThread(std::shared_ptr<ThumbFeed> f, std::wstring path, float thumbH, int count) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    MFStartup(MF_VERSION);
    {
        MediaInfo mi;
        if (ProbeMedia(path, mi) && mi.video && mi.duration > 0) {
            const float k = thumbH / float(mi.DispH());
            const UINT32 ow = std::max<UINT32>(2, UINT32(mi.DispW() * k) & ~1u), oh = std::max<UINT32>(2, UINT32(thumbH) & ~1u);
            UINT32 tw = 0, th = 0, rot = 0;
            ComPtr<IMFDXGIDeviceManager> mgr = MakeVideoManager();
            ComPtr<IMFSourceReader> r = mgr ? OpenFrameReader(path, ow, oh, mi.rotation, mgr.Get(), tw, th, rot, true) : nullptr;
            if (!r) r = OpenFrameReader(path, ow, oh, mi.rotation, nullptr, tw, th, rot, true);
            {
                std::lock_guard l(f->m);
                f->tw = tw;
                f->th = th;
                f->rot = rot;
            }
            const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
            auto grab = [&](LONGLONG at, std::vector<BYTE>& px, LONGLONG& got) {
                Seek(r.Get(), at);
                for (int tries = 0; tries < 4 && !f->stop; tries++) {
                    DWORD si = 0, flags = 0;
                    LONGLONG ts = 0;
                    ComPtr<IMFSample> s;
                    if (FAILED(r->ReadSample(vs, 0, &si, &flags, &ts, &s)) || (flags & MF_SOURCE_READERF_ENDOFSTREAM)) return false;
                    if (s && CopyFrame(s.Get(), tw, th, px)) {
                        got = ts;
                        return true;
                    }
                }
                return false;
            };
            const double t0 = NowMs();
            int next = 0;
            int hoverServed = -1;
            while (r && !f->stop) {
                const int hg = f->hoverGen;
                if (hg != hoverServed && f->hoverWant >= 0) {
                    hoverServed = hg;
                    std::vector<BYTE> px;
                    LONGLONG got = -1;
                    if (grab(f->hoverWant, px, got) && f->hoverGen == hg) {
                        std::lock_guard l(f->m);
                        f->hover.swap(px);
                        f->hoverTs = got;
                        f->hoverServed = hg;
                    }
                    continue;
                }
                if (next < count) {
                    std::vector<BYTE> px;
                    LONGLONG got = -1;
                    grab(LONGLONG((next + 0.5) / count * double(mi.duration)), px, got);
                    std::lock_guard l(f->m);
                    f->strip.push_back(std::move(px));  // Vazio se falhou: o cartão pula.
                    f->stripTs.push_back(got);
                    f->stripGen++;
                    if (++next == count) Log(L"miniaturas: tira em %.0f ms", NowMs() - t0);
                    continue;
                }
                WaitForSingleObject(f->wake, 250);
            }
        }
    }
    MFShutdown();
    CoUninitialize();
}

////////////////////////////////////////////////////////////////////////////////
// Retângulos normalizados (0..1) ao girar a imagem em passos de 90° no sentido horário.

struct NRect {
    double x = 0, y = 0, w = 1, h = 1;
    bool Full() const { return x <= 1e-4 && y <= 1e-4 && w >= 1 - 1e-4 && h >= 1 - 1e-4; }
};

// A imagem gira `deg` (horário): onde o retângulo vai parar.
NRect TurnRect(NRect r, UINT32 deg) {
    for (UINT32 i = 0; i < (deg / 90) % 4; i++) r = {1 - (r.y + r.h), r.x, r.h, r.w};
    return r;
}
// O contrário: na imagem girada `deg`, de onde o retângulo veio.
NRect UnturnRect(NRect r, UINT32 deg) { return TurnRect(r, (360 - deg % 360) % 360); }

// Picos do som para desenhar a forma de onda: `buckets` valores 0..1 (o maior |amostra| de cada pedaço).
bool AudioPeaks(const std::wstring& path, size_t buckets, std::vector<float>& out, LONGLONG& duration,
                const std::atomic<bool>* stop = nullptr) {
    ComPtr<IMFSourceReader> r;
    if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), nullptr, &r))) return false;
    const DWORD as = DWORD(MF_SOURCE_READER_FIRST_AUDIO_STREAM);
    r->SetStreamSelection(DWORD(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    if (FAILED(r->SetStreamSelection(as, TRUE))) return false;
    ComPtr<IMFMediaType> pt, cur;
    MFCreateMediaType(&pt);
    pt->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    pt->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_Float);
    if (FAILED(r->SetCurrentMediaType(as, nullptr, pt.Get())) || FAILED(r->GetCurrentMediaType(as, &cur))) return false;
    const UINT32 ch = std::max<UINT32>(1, MFGetAttributeUINT32(cur.Get(), MF_MT_AUDIO_NUM_CHANNELS, 2));
    const double rate = MFGetAttributeUINT32(cur.Get(), MF_MT_AUDIO_SAMPLES_PER_SECOND, 48000);
    PROPVARIANT v;
    PropVariantInit(&v);
    duration = 0;
    if (SUCCEEDED(r->GetPresentationAttribute(DWORD(MF_SOURCE_READER_MEDIASOURCE), MF_PD_DURATION, &v)) && v.vt == VT_UI8)
        duration = LONGLONG(v.uhVal.QuadPart);
    PropVariantClear(&v);
    if (duration <= 0 || !buckets) return false;
    out.assign(buckets, 0.0f);
    const double perBucket = double(duration) / 1e7 * rate / double(buckets);
    for (;;) {
        if (stop && *stop) return false;
        DWORD si = 0, flags = 0;
        LONGLONG ts = 0;
        ComPtr<IMFSample> s;
        if (FAILED(r->ReadSample(as, 0, &si, &flags, &ts, &s)) || (flags & MF_SOURCE_READERF_ENDOFSTREAM)) break;
        if (!s) continue;
        ComPtr<IMFMediaBuffer> b;
        BYTE* d = nullptr;
        DWORD len = 0;
        if (FAILED(s->ConvertToContiguousBuffer(&b)) || FAILED(b->Lock(&d, nullptr, &len))) continue;
        const float* x = reinterpret_cast<const float*>(d);
        const size_t frames = len / (sizeof(float) * ch);
        const double first = double(ts) / 1e7 * rate;
        for (size_t i = 0; i < frames; i++) {
            const size_t k = std::min(buckets - 1, size_t((first + double(i)) / perBucket));
            float peak = 0;
            for (UINT32 c = 0; c < ch; c++) peak = std::max(peak, std::fabs(x[i * ch + c]));
            out[k] = std::max(out[k], std::min(peak, 1.0f));
        }
        b->Unlock();
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// O que o cartão "Cortar vídeo" pede ao conversor: trechos, juntar ou separar, sem som, girar e recortar.
// Vai como texto no fim de --opts: "s=0-50000000/90000000-120000000;m=1;a=1;r=90;c=0.1:0.2:0.5:0.5;g=1".

struct TrimEdit {
    std::vector<std::pair<LONGLONG, LONGLONG>> ranges;  // 100 ns, em ordem.
    bool separate = false;  // Um arquivo por trecho.
    bool mute = false;
    bool gif = false;       // O GIF de um vídeo só (o trecho, até 30 s).
    UINT32 rotate = 0;      // A mais, no sentido horário, sobre o giro do arquivo.
    NRect crop;             // Na imagem em pé (o giro do arquivo aplicado, o `rotate` não), 0..1.
    bool Any() const { return !ranges.empty() || mute || rotate || !crop.Full() || gif; }
    LONGLONG Span() const {
        LONGLONG n = 0;
        for (auto& [a, b] : ranges) n += b - a;
        return n;
    }
};

std::wstring EditText(const TrimEdit& e) {
    if (!e.Any()) return L"";
    std::wstring s = L"s=";
    for (size_t i = 0; i < e.ranges.size(); i++)
        s += (i ? L"/" : L"") + std::to_wstring(e.ranges[i].first) + L"-" + std::to_wstring(e.ranges[i].second);
    wchar_t b[160];
    swprintf_s(b, L";m=%d;a=%d;g=%d;r=%u;c=%.6f:%.6f:%.6f:%.6f", e.separate ? 1 : 0, e.mute ? 1 : 0, e.gif ? 1 : 0,
               e.rotate, e.crop.x, e.crop.y, e.crop.w, e.crop.h);
    return s + b;
}

void ParseEdit(const std::wstring& text, TrimEdit& e) {
    e = TrimEdit{};
    size_t at = 0;
    while (at < text.size()) {
        size_t end = text.find(L';', at);
        if (end == std::wstring::npos) end = text.size();
        const std::wstring part = text.substr(at, end - at);
        at = end + 1;
        if (part.size() < 2 || part[1] != L'=') continue;
        const std::wstring v = part.substr(2);
        switch (part[0]) {
            case L's': {
                size_t p = 0;
                while (p < v.size()) {
                    size_t q = v.find(L'/', p);
                    if (q == std::wstring::npos) q = v.size();
                    long long a = 0, b = 0;
                    if (swscanf(v.substr(p, q - p).c_str(), L"%lld-%lld", &a, &b) == 2 && b > a && a >= 0)
                        e.ranges.push_back({a, b});
                    p = q + 1;
                }
                std::sort(e.ranges.begin(), e.ranges.end());
                break;
            }
            case L'm': e.separate = v == L"1"; break;
            case L'a': e.mute = v == L"1"; break;
            case L'g': e.gif = v == L"1"; break;
            case L'r': e.rotate = UINT32(_wtoi(v.c_str())) % 360 / 90 * 90; break;
            case L'c': {
                NRect c;
                if (swscanf(v.c_str(), L"%lf:%lf:%lf:%lf", &c.x, &c.y, &c.w, &c.h) == 4 && c.w > 0.01 && c.h > 0.01) {
                    c.x = std::clamp(c.x, 0.0, 1.0);
                    c.y = std::clamp(c.y, 0.0, 1.0);
                    c.w = std::min(c.w, 1 - c.x);
                    c.h = std::min(c.h, 1 - c.y);
                    e.crop = c;
                }
                break;
            }
        }
    }
}

// O recorte em pixels (pares, para o NV12) de um quadro `w`×`h`.
RECT CropPixels(const NRect& c, UINT32 w, UINT32 h) {
    LONG x0 = LONG(std::lround(c.x * w)) & ~1L, y0 = LONG(std::lround(c.y * h)) & ~1L;
    LONG x1 = LONG(std::lround((c.x + c.w) * w)) & ~1L, y1 = LONG(std::lround((c.y + c.h) * h)) & ~1L;
    x1 = std::clamp<LONG>(x1, x0 + 2, LONG(w) & ~1L);
    y1 = std::clamp<LONG>(y1, y0 + 2, LONG(h) & ~1L);
    x0 = std::min(x0, x1 - 2);
    y0 = std::min(y0, y1 - 2);
    return {x0, y0, x1, y1};
}

// Recorta quadros NV12/P010 na GPU (o processador de vídeo do D3D11): da textura do decodificador para uma
// textura nova do tamanho do recorte, que vai direto para o codificador. Nada passa pela CPU.
struct GpuCrop {
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11VideoDevice> vdev;
    ComPtr<ID3D11VideoContext> vctx;
    ComPtr<ID3D11VideoProcessorEnumerator> en;
    ComPtr<ID3D11VideoProcessor> vp;
    ComPtr<IMFVideoSampleAllocatorEx> alloc;
    RECT src{};
    UINT outW = 0, outH = 0;

    bool Init(IMFDXGIDeviceManager* mgr, UINT inW, UINT inH, RECT crop, IMFMediaType* outType) {
        HANDLE h = nullptr;
        if (FAILED(mgr->OpenDeviceHandle(&h))) return false;
        HRESULT hr = mgr->GetVideoService(h, IID_PPV_ARGS(&dev));
        mgr->CloseDeviceHandle(h);
        if (FAILED(hr)) return false;
        ComPtr<ID3D11DeviceContext> ctx;
        dev->GetImmediateContext(&ctx);
        if (FAILED(dev.As(&vdev)) || FAILED(ctx.As(&vctx))) return false;
        src = crop;
        outW = UINT(crop.right - crop.left);
        outH = UINT(crop.bottom - crop.top);
        D3D11_VIDEO_PROCESSOR_CONTENT_DESC d{};
        d.InputFrameFormat = D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE;
        d.InputWidth = inW;
        d.InputHeight = inH;
        d.OutputWidth = outW;
        d.OutputHeight = outH;
        d.Usage = D3D11_VIDEO_USAGE_OPTIMAL_QUALITY;
        if (FAILED(vdev->CreateVideoProcessorEnumerator(&d, &en)) || FAILED(vdev->CreateVideoProcessor(en.Get(), 0, &vp)))
            return false;
        // Sem conversão de cor: entra e sai como veio (BT.709 limitado no caso comum).
        D3D11_VIDEO_PROCESSOR_COLOR_SPACE cs{};
        cs.YCbCr_Matrix = 1;
        cs.Nominal_Range = D3D11_VIDEO_PROCESSOR_NOMINAL_RANGE_16_235;
        vctx->VideoProcessorSetStreamColorSpace(vp.Get(), 0, &cs);
        vctx->VideoProcessorSetOutputColorSpace(vp.Get(), &cs);
        vctx->VideoProcessorSetStreamFrameFormat(vp.Get(), 0, D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE);
        vctx->VideoProcessorSetStreamSourceRect(vp.Get(), 0, TRUE, &src);
        const RECT dst{0, 0, LONG(outW), LONG(outH)};
        vctx->VideoProcessorSetStreamDestRect(vp.Get(), 0, TRUE, &dst);
        vctx->VideoProcessorSetOutputTargetRect(vp.Get(), TRUE, &dst);
        ComPtr<IMFAttributes> a;
        MFCreateAttributes(&a, 2);
        a->SetUINT32(MF_SA_D3D11_BINDFLAGS, D3D11_BIND_RENDER_TARGET);
        if (FAILED(MFCreateVideoSampleAllocatorEx(IID_PPV_ARGS(&alloc))) || FAILED(alloc->SetDirectXManager(mgr)) ||
            FAILED(alloc->InitializeSampleAllocatorEx(4, 32, a.Get(), outType)))
            return false;
        return true;
    }

    // false: a amostra não é uma textura (o chamador recorta na CPU).
    bool Run(IMFSample* in, ComPtr<IMFSample>& out, HRESULT& hr) {
        hr = S_OK;
        ComPtr<IMFMediaBuffer> b;
        ComPtr<IMFDXGIBuffer> db;
        if (FAILED(in->GetBufferByIndex(0, &b)) || FAILED(b.As(&db))) return false;
        ComPtr<ID3D11Texture2D> tex, outTex;
        UINT sub = 0;
        if (FAILED(hr = db->GetResource(IID_PPV_ARGS(&tex))) || FAILED(hr = db->GetSubresourceIndex(&sub))) return true;
        D3D11_VIDEO_PROCESSOR_INPUT_VIEW_DESC iv{};
        iv.ViewDimension = D3D11_VPIV_DIMENSION_TEXTURE2D;
        iv.Texture2D.ArraySlice = sub;
        ComPtr<ID3D11VideoProcessorInputView> inView;
        if (FAILED(hr = vdev->CreateVideoProcessorInputView(tex.Get(), en.Get(), &iv, &inView))) return true;
        ComPtr<IMFMediaBuffer> ob;
        ComPtr<IMFDXGIBuffer> odb;
        if (FAILED(hr = alloc->AllocateSample(&out)) || FAILED(hr = out->GetBufferByIndex(0, &ob)) ||
            FAILED(hr = ob.As(&odb)) || FAILED(hr = odb->GetResource(IID_PPV_ARGS(&outTex))))
            return true;
        D3D11_VIDEO_PROCESSOR_OUTPUT_VIEW_DESC ov{};
        ov.ViewDimension = D3D11_VPOV_DIMENSION_TEXTURE2D;
        ComPtr<ID3D11VideoProcessorOutputView> outView;
        if (FAILED(hr = vdev->CreateVideoProcessorOutputView(outTex.Get(), en.Get(), &ov, &outView))) return true;
        D3D11_VIDEO_PROCESSOR_STREAM st{};
        st.Enable = TRUE;
        st.pInputSurface = inView.Get();
        if (FAILED(hr = vctx->VideoProcessorBlt(vp.Get(), outView.Get(), 0, 1, &st))) return true;
        // Um buffer de textura novo diz que tem 0 bytes; o gravador recusa (E_INVALIDARG) sem o tamanho.
        DWORD len = 0;
        ComPtr<IMF2DBuffer> o2;
        if (SUCCEEDED(ob.As(&o2)) && SUCCEEDED(o2->GetContiguousLength(&len))) ob->SetCurrentLength(len);
        LONGLONG v = 0;
        if (SUCCEEDED(in->GetSampleTime(&v))) out->SetSampleTime(v);
        if (SUCCEEDED(in->GetSampleDuration(&v))) out->SetSampleDuration(v);
        return true;
    }
};

// O mesmo na CPU, para quando o decodificador não usa a GPU: copia as linhas do recorte (Y e UV).
HRESULT CpuCropNv12(IMFSample* in, RECT c, UINT32 frameH, ComPtr<IMFSample>& out) {
    ComPtr<IMFMediaBuffer> b;
    HRESULT hr;
    if (FAILED(hr = in->ConvertToContiguousBuffer(&b))) return hr;
    BYTE* base = nullptr;
    LONG pitch = 0;
    DWORD len = 0;
    ComPtr<IMF2DBuffer> b2;
    bool locked2d = false;
    if (SUCCEEDED(b.As(&b2)) && SUCCEEDED(b2->Lock2D(&base, &pitch))) {
        locked2d = true;
        b->GetCurrentLength(&len);
    } else {
        if (FAILED(hr = b->Lock(&base, nullptr, &len))) return hr;
        pitch = 0;
    }
    const UINT32 cw = UINT32(c.right - c.left), ch = UINT32(c.bottom - c.top);
    if (!pitch) pitch = len && frameH ? LONG(len / frameH * 2 / 3) : 0;
    // Linhas da luma no buffer (o decodificador pode ter acolchoado a altura).
    const UINT32 rows = pitch > 0 && len ? std::max<UINT32>(frameH, UINT32(len / DWORD(pitch) * 2 / 3)) : frameH;
    ComPtr<IMFMediaBuffer> ob;
    BYTE* dst = nullptr;
    if (pitch <= 0 || FAILED(hr = MFCreateMemoryBuffer(DWORD(cw * ch * 3 / 2), &ob)) || FAILED(hr = ob->Lock(&dst, nullptr, nullptr))) {
        locked2d ? b2->Unlock2D() : b->Unlock();
        return FAILED(hr) ? hr : E_FAIL;
    }
    for (UINT32 y = 0; y < ch; y++) memcpy(dst + size_t(y) * cw, base + size_t(c.top + y) * pitch + c.left, cw);
    const BYTE* uv = base + size_t(rows) * pitch;
    BYTE* duv = dst + size_t(cw) * ch;
    for (UINT32 y = 0; y < ch / 2; y++) memcpy(duv + size_t(y) * cw, uv + size_t(c.top / 2 + y) * pitch + c.left, cw);
    ob->Unlock();
    ob->SetCurrentLength(DWORD(cw * ch * 3 / 2));
    locked2d ? b2->Unlock2D() : b->Unlock();
    if (FAILED(hr = MFCreateSample(&out)) || FAILED(hr = out->AddBuffer(ob.Get()))) return hr;
    LONGLONG v = 0;
    if (SUCCEEDED(in->GetSampleTime(&v))) out->SetSampleTime(v);
    if (SUCCEEDED(in->GetSampleDuration(&v))) out->SetSampleDuration(v);
    return S_OK;
}

// O tipo de entrada do gravador para quadros recortados: o do leitor com o tamanho novo.
ComPtr<IMFMediaType> CroppedType(IMFMediaType* cur, UINT32 w, UINT32 h) {
    ComPtr<IMFMediaType> t2;
    MFCreateMediaType(&t2);
    cur->CopyAllItems(t2.Get());
    MFSetAttributeSize(t2.Get(), MF_MT_FRAME_SIZE, w, h);
    for (const GUID& k : {MF_MT_MINIMUM_DISPLAY_APERTURE, MF_MT_GEOMETRIC_APERTURE, MF_MT_PAN_SCAN_APERTURE,
                          MF_MT_SAMPLE_SIZE, MF_MT_DEFAULT_STRIDE})
        t2->DeleteItem(k);
    GUID sub{};
    t2->GetGUID(MF_MT_SUBTYPE, &sub);
    t2->SetUINT32(MF_MT_DEFAULT_STRIDE, sub == MFVideoFormat_P010 ? w * 2 : w);
    return t2;
}

////////////////////////////////////////////////////////////////////////////////
// Um quadro do vídeo como PNG, no tamanho original (em pé, com o giro e o recorte pedidos).

std::wstring FrameStamp(LONGLONG ticks) {
    const double sec = std::max<LONGLONG>(0, ticks) / 1e7;
    const int whole = int(sec), tenth = int((sec - whole) * 10);
    wchar_t b[48];
    if (whole >= 3600) swprintf_s(b, L"%dh%02dm%02d,%ds", whole / 3600, whole / 60 % 60, whole % 60, tenth);
    else swprintf_s(b, L"%dm%02d,%ds", whole / 60, whole % 60, tenth);
    return b;
}

bool SaveFramePng(const std::wstring& path, LONGLONG at, UINT32 extraRot, const NRect& crop, const std::wstring& out,
                  std::wstring& err) {
    MediaInfo mi;
    if (!ProbeMedia(path, mi) || !mi.video) {
        err = L"O Windows não lê este vídeo";
        return false;
    }
    UINT32 fw = 0, fh = 0, rot = 0;
    ComPtr<IMFDXGIDeviceManager> mgr = MakeVideoManager();
    ComPtr<IMFSourceReader> r = mgr ? OpenFrameReader(path, mi.DispW() & ~1u, mi.DispH() & ~1u, mi.rotation, mgr.Get(), fw, fh, rot) : nullptr;
    if (!r) r = OpenFrameReader(path, mi.DispW() & ~1u, mi.DispH() & ~1u, mi.rotation, nullptr, fw, fh, rot);
    if (!r) {
        err = L"O Windows não lê este vídeo";
        return false;
    }
    Seek(r.Get(), at);
    std::vector<BYTE> px;
    const DWORD vs = DWORD(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
    bool got = false;
    for (int i = 0; i < 2000 && !got; i++) {
        DWORD si = 0, flags = 0;
        LONGLONG ts = 0;
        ComPtr<IMFSample> s;
        if (FAILED(r->ReadSample(vs, 0, &si, &flags, &ts, &s)) || (flags & MF_SOURCE_READERF_ENDOFSTREAM)) break;
        if (!s) continue;
        LONGLONG dur = 0;
        s->GetSampleDuration(&dur);
        if (ts + std::max<LONGLONG>(dur, 1) <= at) continue;
        got = CopyFrame(s.Get(), fw, fh, px);
    }
    if (!got) {
        err = L"Não deu para ler o quadro";
        return false;
    }
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IWICBitmap> bmp;
    ComPtr<IWICBitmapClipper> clip;
    ComPtr<IWICBitmapFlipRotator> turn;
    ComPtr<IWICStream> st;
    ComPtr<IWICBitmapEncoder> enc;
    ComPtr<IWICBitmapFrameEncode> fr;
    HRESULT hr;
    if (FAILED(hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) ||
        FAILED(hr = wic->CreateBitmapFromMemory(fw, fh, GUID_WICPixelFormat32bppBGR, fw * 4, UINT(px.size()), px.data(), &bmp))) {
        err = HrText(hr);
        return false;
    }
    // O quadro ainda deitado (o processador não girou): o recorte volta para o deitado e o giro todo é aqui.
    const NRect c = rot ? UnturnRect(crop, rot) : crop;
    const RECT cr = CropPixels(c, fw, fh);
    const WICRect wr{cr.left, cr.top, cr.right - cr.left, cr.bottom - cr.top};
    const UINT32 turnDeg = (rot + extraRot) % 360;
    const WICBitmapTransformOptions opt = turnDeg == 90    ? WICBitmapTransformRotate90
                                          : turnDeg == 180 ? WICBitmapTransformRotate180
                                          : turnDeg == 270 ? WICBitmapTransformRotate270
                                                           : WICBitmapTransformRotate0;
    if (FAILED(hr = wic->CreateBitmapClipper(&clip)) || FAILED(hr = clip->Initialize(bmp.Get(), &wr)) ||
        FAILED(hr = wic->CreateBitmapFlipRotator(&turn)) || FAILED(hr = turn->Initialize(clip.Get(), opt)) ||
        FAILED(hr = wic->CreateStream(&st)) || FAILED(hr = st->InitializeFromFilename(out.c_str(), GENERIC_WRITE)) ||
        FAILED(hr = wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) ||
        FAILED(hr = enc->Initialize(st.Get(), WICBitmapEncoderNoCache)) || FAILED(hr = enc->CreateNewFrame(&fr, nullptr)) ||
        FAILED(hr = fr->Initialize(nullptr))) {
        err = HrText(hr);
        st.Reset();
        DeleteFileW(out.c_str());
        return false;
    }
    UINT ow = 0, oh = 0;
    turn->GetSize(&ow, &oh);
    WICPixelFormatGUID pf = GUID_WICPixelFormat24bppBGR;
    if (FAILED(hr = fr->SetSize(ow, oh)) || FAILED(hr = fr->SetPixelFormat(&pf)) ||
        FAILED(hr = fr->WriteSource(turn.Get(), nullptr)) || FAILED(hr = fr->Commit()) || FAILED(hr = enc->Commit())) {
        err = HrText(hr);
        enc.Reset();
        st.Reset();
        DeleteFileW(out.c_str());
        return false;
    }
    Log(L"quadro: %ls (%ux%u, %.2f s)", out.c_str(), ow, oh, at / 1e7);
    return true;
}
