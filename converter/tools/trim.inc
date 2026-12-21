////////////////////////////////////////////////////////////////////////////////
// "Cortar vídeo…" (destino `trim`) e o GIF de um vídeo só (modo GIF). O quadro grande, uma tira de
// miniaturas e, nela, os trechos (duas alças cada) e a agulha:
//  - arrastar uma alça mostra o quadro daquele instante (decodificado pela GPU, o pedido mais recente ganha);
//    a barrinha acima do trecho move o trecho inteiro; clicar ou arrastar no resto da tira move só a agulha;
//  - passar o mouse na tira mostra, na hora, a miniatura daquele ponto (media.inc, ThumbFeed);
//  - Espaço toca com som (WASAPI; o vídeo segue o relógio do som); `,` e `.` andam um quadro; I e O põem o
//    início e o fim na agulha; A adiciona um trecho (ou divide o atual na agulha); Delete tira o trecho;
//  - Girar (90° por vez, só a marca do arquivo), Recortar (retângulo com alças e proporções; obriga a
//    recodificar), Sem som e Salvar quadro (PNG no tamanho original, ao lado).
// "Cortar" passa tudo ao conversor (g_opt.edit): sem recodificar quando dá (MP4/MOV com H.264/HEVC e AAC;
// cada trecho começa no quadro-chave anterior), senão H.264 pela GPU. Sai "nome (corte).mp4", ou um arquivo
// por trecho. No modo GIF: um trecho só (até 30 s), sem som, e sai "nome.gif".

constexpr int kStripCount = 12;
constexpr LONGLONG kGifMax = 30LL * 10000000;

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

// Um botão pequeno com ícone (Segoe Fluent Icons), que pode ficar ligado.
struct Chip {
    D2D1_RECT_F r{};
    wchar_t icon = 0;
    std::wstring text;
    float w = 0;
    bool on = false, visible = true, enabled = true;
    bool Hit(POINT p) const { return visible && enabled && InRect(p, r); }
};

void DrawChip(const Chip& c, bool hot) {
    if (!c.visible) return;
    const float s = t.s, r4 = 4 * s;
    if (c.on) {
        t.brush->SetColor(Rgba(t.accent, c.enabled ? 1.0f : 0.4f));
        t.dc->FillRoundedRectangle({c.r, r4, r4}, t.brush.Get());
        if (hot) {
            t.brush->SetColor(Rgba(0xFFFFFF, 0.10f));
            t.dc->FillRoundedRectangle({c.r, r4, r4}, t.brush.Get());
        }
    } else {
        t.brush->SetColor(Rgba(0xFFFFFF, !c.enabled ? 0.03f : hot ? 0.12f : 0.07f));
        t.dc->FillRoundedRectangle({c.r, r4, r4}, t.brush.Get());
    }
    const float a = c.enabled ? 0.94f : 0.4f;
    Text(std::wstring(1, c.icon), t.fChevron.Get(), {c.r.left + 8 * s, c.r.top, c.r.left + 26 * s, c.r.bottom}, Rgba(0xFFFFFF, a));
    Text(c.text, t.fDetail.Get(), {c.r.left + 30 * s, c.r.top, c.r.right - 4 * s, c.r.bottom}, Rgba(0xFFFFFF, a));
}

// "Salvar quadro" numa linha de execução à parte; o cartão lê o resultado.
struct FrameSave {
    std::mutex m;
    bool busy = false, done = false;
    std::wstring text;
};

struct TrimSeg {
    LONGLONG a = 0, b = 0;
};

struct TrimUi : ToolUi {
    std::wstring path;
    bool gifMode = false;
    std::shared_ptr<VideoFeed> feed = std::make_shared<VideoFeed>();
    std::shared_ptr<ThumbFeed> thumbs = std::make_shared<ThumbFeed>();
    std::shared_ptr<FrameSave> save = std::make_shared<FrameSave>();
    // O vídeo.
    bool known = false, failed = false, passthrough = false, hasAudio = false, needShow = false;
    MediaInfo info;
    LONGLONG duration = 0;
    UINT32 drawRotation = 0, thumbRotation = 0;
    // A escolha: os trechos (em ordem, sem se cruzar), o que as alças mexem, a agulha.
    std::vector<TrimSeg> segs;
    int cur = 0;
    LONGLONG head = 0;
    int active = 0;  // Alça das setas: 0 início, 1 fim.
    UINT32 userRot = 0;
    bool mute = false, cropOn = false;
    NRect crop;  // Na imagem em pé (sem o giro pedido).
    TrimEdit edit;
    bool accepted = false;
    // O que aparece.
    ComPtr<ID2D1Bitmap1> frame, hoverBmp;
    int frameGen = -1, stripGen = -1, hoverSeen = -1;
    LONGLONG frameTs = -1;
    std::vector<ComPtr<ID2D1Bitmap1>> strip;
    std::wstring notice;
    double noticeT0 = -1e9;
    bool noticeHold = false;
    // O mouse.
    enum { kNone, kStart, kEnd, kRange, kHead, kCropMove, kCropHandle };  // kCropHandle + 0..7.
    int drag = kNone;
    LONGLONG grab = 0;
    POINT dragFrom{};
    NRect cropFrom;
    int hotHandle = 0, hotChip = -1, hotCrop = -1, hotBtn = 0;
    bool overTl = false;
    float hoverX = 0;
    // Controles.
    enum { cRotate, cCrop, cMute, cSave, cAdd, cRemove, cCount };
    Chip chips[cCount];
    Segmented aspects, mode;
    Button cancel, cut;

    static constexpr float kBoxW = 640, kBoxMaxH = 360, kTop = 68, kTlH = 52, kThumbH = 90;
    static constexpr float kBelow = 14 + kTlH + 8 + 22 + 8 + 28 + 8 + 28 + 72;
    static constexpr double kAspects[] = {0, 16.0 / 9, 9.0 / 16, 1, 4.0 / 3};

    // Altura / largura como aparece (com o giro pedido).
    float Aspect() const {
        if (!known || failed || !info.w || !info.h) return 9.0f / 16.0f;
        float w = float(info.DispW()), h = float(info.DispH());
        if (userRot % 180) std::swap(w, h);
        return std::clamp(h / w, 0.3f, 2.0f);
    }
    float BoxH() const { return std::min(kBoxMaxH, kBoxW * Aspect()); }
    float WantHeight() override { return kTop + BoxH() + kBelow; }

    D2D1_RECT_F Box() const {
        const float s = t.s, h = BoxH(), w = std::min(kBoxW, h / Aspect());
        const float cx = (t.card.left + t.card.right) / 2, top = t.card.top + kTop * s;
        return {std::round(cx - w * s / 2), top, std::round(cx + w * s / 2), std::round(top + h * s)};
    }
    D2D1_RECT_F Timeline() const {
        const float s = t.s, top = t.card.top + (kTop + BoxH() + 14) * s;
        return {t.card.left + 20 * s, top, t.card.right - 20 * s, top + kTlH * s};
    }
    D2D1_RECT_F TimesRow() const {
        const D2D1_RECT_F tl = Timeline();
        return {tl.left, tl.bottom + 8 * t.s, tl.right, tl.bottom + 30 * t.s};
    }
    D2D1_RECT_F ChipsRow() const {
        const D2D1_RECT_F r = TimesRow();
        return {r.left, r.bottom + 8 * t.s, r.right, r.bottom + 36 * t.s};
    }
    D2D1_RECT_F HintRow() const {
        const D2D1_RECT_F r = ChipsRow();
        return {r.left, r.bottom + 8 * t.s, r.right, r.bottom + 36 * t.s};
    }
    float XOf(LONGLONG ts) const {
        const D2D1_RECT_F r = Timeline();
        return r.left + float(duration > 0 ? double(ts) / double(duration) : 0) * (r.right - r.left);
    }
    LONGLONG TimeAt(float x) const {
        const D2D1_RECT_F r = Timeline();
        return LONGLONG(std::clamp((x - r.left) / (r.right - r.left), 0.0f, 1.0f) * double(duration));
    }
    LONGLONG FrameDur() const { return LONGLONG(1e7 / std::max(1.0, info.fps)); }
    LONGLONG MinSpan() const { return std::max<LONGLONG>(5000000, FrameDur()); }
    TrimSeg& Cur() { return segs[size_t(cur)]; }
    LONGLONG LowBound(int i) const { return i > 0 ? segs[size_t(i) - 1].b : 0; }
    LONGLONG HighBound(int i) const { return i + 1 < int(segs.size()) ? segs[size_t(i) + 1].a : duration; }

    void Layout() override {
        cancel.text = L"Cancelar";
        cut.text = gifMode ? L"Criar GIF" : L"Cortar";
        cut.style = 1;
        const wchar_t icons[cCount] = {0xE7AD, 0xE7A8, 0xE74F, 0xE722, 0xE710, 0xE738};
        const wchar_t* texts[cCount] = {L"Girar", L"Recortar", L"Sem som", L"Salvar quadro", L"Adicionar trecho", L"Tirar trecho"};
        for (int i = 0; i < cCount; i++) {
            chips[i].icon = icons[i];
            chips[i].text = texts[i];
            chips[i].w = std::ceil(TextWidth(texts[i], t.fDetail.Get())) + 42 * t.s;
        }
        aspects.items = {L"Livre", L"16:9", L"9:16", L"1:1", L"4:3"};
        mode.items = {L"Juntar em um arquivo", L"Um arquivo por trecho"};
    }

    void Opened() override {
        auto f = feed;
        auto th = thumbs;
        const std::wstring p = path;
        const float s = t.s;
        Detached([f, p, s] { VideoFeedThread(f, p, kBoxW * s, kBoxW * s); });
        Detached([th, p, s] { ThumbFeedThread(th, p, kThumbH * s, kStripCount); });
    }

    void Closing() override {
        feed->Stop();
        thumbs->Stop();
    }

    void Show(LONGLONG ts) {
        head = std::clamp<LONGLONG>(ts, 0, std::max<LONGLONG>(0, duration - 1));
        feed->Show(head);
    }

    void Notice(const std::wstring& text, bool hold = false) {
        notice = text;
        noticeT0 = t.now;
        noticeHold = hold;
    }

    ComPtr<ID2D1Bitmap1> MakeBitmap(const std::vector<BYTE>& px, UINT32 w, UINT32 h, ID2D1Bitmap1* reuse = nullptr) {
        if (px.size() < size_t(w) * h * 4 || !w || !h) return nullptr;
        if (reuse && reuse->GetPixelSize().width == w && reuse->GetPixelSize().height == h) {
            const D2D1_RECT_U all{0, 0, w, h};
            reuse->CopyFromMemory(&all, px.data(), w * 4);
            return reuse;
        }
        ComPtr<ID2D1Bitmap1> b;
        auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                             D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96);
        t.dc->CreateBitmap(D2D1::SizeU(w, h), px.data(), w * 4, props, &b);
        return b;
    }

    void Sync() {
        {
            std::lock_guard l(feed->m);
            if (!known && feed->opened) {
                known = true;
                failed = feed->failed;
                info = feed->info;
                drawRotation = feed->drawRotation;
                duration = info.duration;
                const std::wstring ext = ExtOf(path);
                passthrough = (ext == L".mp4" || ext == L".m4v" || ext == L".mov") &&
                              (info.vsub == MFVideoFormat_H264 || info.vsub == MFVideoFormat_HEVC) &&
                              (!info.audio || info.asub == MFAudioFormat_AAC);
                hasAudio = info.audio;
                if (!failed) {
                    segs = {{0, gifMode ? std::min(duration, 100000000LL) : duration}};
                    cur = 0;
                    needShow = true;
                }
            }
            if (feed->frameGen != frameGen && !feed->frame.empty()) {
                frameGen = feed->frameGen;
                frameTs = feed->frameTs;
                frame = MakeBitmap(feed->frame, feed->fw, feed->fh, frame.Get());
            }
        }
        if (needShow) {
            needShow = false;
            Show(0);
        }
        {
            std::lock_guard l(thumbs->m);
            thumbRotation = thumbs->rot;
            if (thumbs->stripGen != stripGen) {
                stripGen = thumbs->stripGen;
                for (size_t i = strip.size(); i < thumbs->strip.size(); i++)
                    strip.push_back(MakeBitmap(thumbs->strip[i], thumbs->tw, thumbs->th));
            }
            if (thumbs->hoverServed != hoverSeen && !thumbs->hover.empty()) {
                hoverSeen = thumbs->hoverServed;
                hoverBmp = MakeBitmap(thumbs->hover, thumbs->tw, thumbs->th, hoverBmp.Get());
            }
        }
        {
            std::lock_guard l(save->m);
            if (save->done) {
                save->done = false;
                Notice(save->text);
            }
        }
        // Tocando, a agulha acompanha o vídeo.
        if (feed->playing) t.alive = true;
        if (feed->playing && frameTs >= 0) head = frameTs;
    }

    // Um bitmap girado `rot` graus (sentido horário) cabendo em `r`; `cover` preenche cortando as bordas.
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
        t.dc->DrawBitmap(b, {c.x - w / 2, c.y - h / 2, c.x + w / 2, c.y + h / 2}, alpha, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
        t.dc->SetTransform(base);
    }

    // O recorte na prévia (pixels) e as alças dele: 0..3 cantos (sup. esq., sup. dir., inf. dir., inf. esq.),
    // 4..7 lados (cima, direita, baixo, esquerda).
    D2D1_RECT_F CropBox() const {
        const D2D1_RECT_F b = Box();
        const NRect d = TurnRect(crop, userRot);
        const float bw = b.right - b.left, bh = b.bottom - b.top;
        return {b.left + float(d.x) * bw, b.top + float(d.y) * bh, b.left + float(d.x + d.w) * bw, b.top + float(d.y + d.h) * bh};
    }
    D2D1_POINT_2F CropPoint(int i) const {
        const D2D1_RECT_F c = CropBox();
        const float mx = (c.left + c.right) / 2, my = (c.top + c.bottom) / 2;
        const D2D1_POINT_2F pts[8] = {{c.left, c.top}, {c.right, c.top}, {c.right, c.bottom}, {c.left, c.bottom},
                                      {mx, c.top},     {c.right, my},    {mx, c.bottom},      {c.left, my}};
        return pts[i];
    }
    int CropAt(POINT p) const {
        if (!cropOn || !known || failed) return -1;
        const int n = aspects.sel ? 4 : 8;
        const float reach = 11 * t.s;
        for (int i = 0; i < n; i++) {
            const D2D1_POINT_2F q = CropPoint(i);
            if (std::abs(p.x - q.x) <= reach && std::abs(p.y - q.y) <= reach) return i;
        }
        return InRect(p, CropBox()) ? 8 : -1;
    }

    // A proporção escolhida, no maior retângulo que cabe, centrado onde o recorte está.
    void ApplyAspect() {
        if (!aspects.sel) return;
        const D2D1_RECT_F b = Box();
        const double bw = b.right - b.left, bh = b.bottom - b.top, a = kAspects[aspects.sel];
        const NRect d = TurnRect(crop, userRot);
        const double wPx = std::min(bw, bh * a), hPx = wPx / a;
        const double w = wPx / bw, h = hPx / bh;
        const double cx = std::clamp(d.x + d.w / 2, w / 2, 1 - w / 2), cy = std::clamp(d.y + d.h / 2, h / 2, 1 - h / 2);
        crop = UnturnRect({cx - w / 2, cy - h / 2, w, h}, userRot);
    }

    void CropDrag(POINT p) {
        const D2D1_RECT_F b = Box();
        const double bw = b.right - b.left, bh = b.bottom - b.top;
        const NRect d0 = TurnRect(cropFrom, userRot);
        double L = d0.x, T = d0.y, R = d0.x + d0.w, B = d0.y + d0.h;
        const double mx = std::clamp((p.x - b.left) / bw, 0.0, 1.0), my = std::clamp((p.y - b.top) / bh, 0.0, 1.0);
        const double minW = std::max(0.05, 24.0 * t.s / bw), minH = std::max(0.05, 24.0 * t.s / bh);
        if (drag == kCropMove) {
            L = std::clamp(d0.x + (p.x - dragFrom.x) / bw, 0.0, 1 - d0.w);
            T = std::clamp(d0.y + (p.y - dragFrom.y) / bh, 0.0, 1 - d0.h);
            R = L + d0.w;
            B = T + d0.h;
        } else {
            const int h = drag - kCropHandle;
            const bool mL = h == 0 || h == 3 || h == 7, mR = h == 1 || h == 2 || h == 5;
            const bool mT = h == 0 || h == 1 || h == 4, mB = h == 2 || h == 3 || h == 6;
            if (mL) L = std::min(mx, R - minW);
            if (mR) R = std::max(mx, L + minW);
            if (mT) T = std::min(my, B - minH);
            if (mB) B = std::max(my, T + minH);
            if (aspects.sel && h < 4) {
                // Canto com proporção: o canto oposto fica; o tamanho segue o mouse e cabe na imagem.
                const double a = kAspects[aspects.sel], ax = mL ? R : L, ay = mT ? B : T;
                double w = (R - L) * bw, hh = (B - T) * bh;
                if (w / hh > a) w = hh * a;
                else hh = w / a;
                const double maxW = (mL ? ax : 1 - ax) * bw, maxH = (mT ? ay : 1 - ay) * bh;
                const double k = std::min({1.0, maxW / w, maxH / hh});
                w *= k;
                hh *= k;
                L = mL ? ax - w / bw : ax;
                R = mL ? ax : ax + w / bw;
                T = mT ? ay - hh / bh : ay;
                B = mT ? ay : ay + hh / bh;
            }
        }
        crop = UnturnRect({L, T, R - L, B - T}, userRot);
    }

    void DrawCrop(D2D1_RECT_F box) {
        const float s = t.s;
        const D2D1_RECT_F c = CropBox();
        auto& dc = t.dc;
        t.brush->SetColor(Rgba(0x000000, 0.55f));
        dc->FillRectangle({box.left, box.top, box.right, c.top}, t.brush.Get());
        dc->FillRectangle({box.left, c.bottom, box.right, box.bottom}, t.brush.Get());
        dc->FillRectangle({box.left, c.top, c.left, c.bottom}, t.brush.Get());
        dc->FillRectangle({c.right, c.top, box.right, c.bottom}, t.brush.Get());
        // Terços.
        t.brush->SetColor(Rgba(0xFFFFFF, 0.28f));
        for (int i = 1; i < 3; i++) {
            const float x = c.left + (c.right - c.left) * i / 3, y = c.top + (c.bottom - c.top) * i / 3;
            dc->DrawLine({x, c.top}, {x, c.bottom}, t.brush.Get(), 1.0f);
            dc->DrawLine({c.left, y}, {c.right, y}, t.brush.Get(), 1.0f);
        }
        t.brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        dc->DrawRectangle({c.left + 0.75f, c.top + 0.75f, c.right - 0.75f, c.bottom - 0.75f}, t.brush.Get(), 1.5f);
        const int n = aspects.sel ? 4 : 8;
        for (int i = 0; i < n; i++) {
            const D2D1_POINT_2F q = CropPoint(i);
            const bool hot = hotCrop == i || drag == kCropHandle + i;
            const float hw = (i < 4 ? 5 : (i % 2 ? 2.5f : 8)) * s, hh = (i < 4 ? 5 : (i % 2 ? 8 : 2.5f)) * s;
            t.brush->SetColor(Rgba(0x000000, 0.35f));
            dc->FillRoundedRectangle({{q.x - hw - s, q.y - hh - s, q.x + hw + s, q.y + hh + s}, 2 * s, 2 * s}, t.brush.Get());
            t.brush->SetColor(hot ? Rgba(t.accent) : Rgba(0xFFFFFF, 1));
            dc->FillRoundedRectangle({{q.x - hw, q.y - hh, q.x + hw, q.y + hh}, 1.5f * s, 1.5f * s}, t.brush.Get());
        }
    }

    bool Changed() const {
        if (gifMode) return true;
        if (segs.size() != 1) return true;
        if (segs[0].a > 500000 || segs[0].b < duration - 500000) return true;
        return userRot || mute || (cropOn && !crop.Full());
    }

    void Draw(double) override {
        Sync();
        const float s = t.s;
        auto& dc = t.dc;
        const bool ready = known && !failed;
        const D2D1_RECT_F box = Box();
        // O quadro.
        t.brush->SetColor(Rgba(0x000000, 0.45f));
        dc->FillRoundedRectangle({box, 6 * s, 6 * s}, t.brush.Get());
        if (frame) {
            ComPtr<ID2D1RoundedRectangleGeometry> clip;
            t.factory->CreateRoundedRectangleGeometry({box, 6 * s, 6 * s}, &clip);
            dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), clip.Get()), nullptr);
            DrawTurned(frame.Get(), box, false, 1, (drawRotation + userRot) % 360);
            if (cropOn) DrawCrop(box);
            dc->PopLayer();
        } else if (known && failed) {
            Text(L"O Windows não lê este vídeo", t.fBodyCenter.Get(), box, Rgba(0xFFFFFF, 0.8f));
        } else {
            DrawSpinner({(box.left + box.right) / 2, (box.top + box.bottom) / 2}, 14 * s);
        }
        if (ready && frameTs >= 0 && !cropOn) {
            // O instante do quadro, no canto.
            const std::wstring tx = ClockText(frameTs);
            const float w = (frameTs >= 36000000000LL ? 76 : 60) * s;
            const D2D1_RECT_F pill{box.right - w - 8 * s, box.bottom - 30 * s, box.right - 8 * s, box.bottom - 8 * s};
            t.brush->SetColor(Rgba(0x000000, 0.55f));
            dc->FillRoundedRectangle({pill, 11 * s, 11 * s}, t.brush.Get());
            Text(tx, t.fDetailC.Get(), pill, Rgba(0xFFFFFF, 0.92f));
        }
        if (feed->playing) {
            // Tocando: um botão de pausa discreto no canto (Espaço ou clique param).
            const D2D1_POINT_2F c{box.left + 26 * s, box.top + 26 * s};
            t.brush->SetColor(Rgba(0x000000, 0.5f));
            dc->FillEllipse({c, 16 * s, 16 * s}, t.brush.Get());
            t.brush->SetColor(Rgba(0xFFFFFF, 0.9f));
            dc->FillRectangle({c.x - 5 * s, c.y - 6 * s, c.x - 2 * s, c.y + 6 * s}, t.brush.Get());
            dc->FillRectangle({c.x + 2 * s, c.y - 6 * s, c.x + 5 * s, c.y + 6 * s}, t.brush.Get());
        }
        // A linha do tempo: a tira, os trechos, as alças e a agulha.
        const D2D1_RECT_F tl = Timeline();
        ComPtr<ID2D1RoundedRectangleGeometry> tlClip;
        t.factory->CreateRoundedRectangleGeometry({tl, 6 * s, 6 * s}, &tlClip);
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), tlClip.Get()), nullptr);
        t.brush->SetColor(Rgba(0xFFFFFF, 0.06f));
        dc->FillRectangle(tl, t.brush.Get());
        const float tile = (tl.right - tl.left) / kStripCount;
        const UINT32 thumbRot = (thumbRotation + userRot) % 360;
        for (size_t i = 0; i < strip.size() && i < size_t(kStripCount); i++) {
            const D2D1_RECT_F cell{tl.left + tile * i, tl.top, tl.left + tile * (i + 1) + 0.5f, tl.bottom};
            dc->PushAxisAlignedClip(cell, D2D1_ANTIALIAS_MODE_ALIASED);
            DrawTurned(strip[i].Get(), cell, true, 0.9f, thumbRot);
            dc->PopAxisAlignedClip();
        }
        if (ready) {
            // Escuro fora dos trechos.
            t.brush->SetColor(Rgba(0, 0.6f));
            float x = tl.left;
            for (const auto& g : segs) {
                dc->FillRectangle({x, tl.top, XOf(g.a), tl.bottom}, t.brush.Get());
                x = XOf(g.b);
            }
            dc->FillRectangle({x, tl.top, tl.right, tl.bottom}, t.brush.Get());
        }
        dc->PopLayer();
        if (ready) {
            // Os outros trechos: contorno fino.
            for (int i = 0; i < int(segs.size()); i++) {
                if (i == cur) continue;
                const float x0 = XOf(segs[size_t(i)].a), x1 = XOf(segs[size_t(i)].b);
                t.brush->SetColor(Rgba(t.accent, 0.75f));
                dc->DrawRectangle({x0 + 0.75f, tl.top + 0.75f, x1 - 0.75f, tl.bottom - 0.75f}, t.brush.Get(), 1.5f);
            }
            const float x0 = XOf(Cur().a), x1 = XOf(Cur().b), hw = 10 * s;
            t.brush->SetColor(Rgba(t.accent));
            dc->FillRectangle({x0, tl.top, x1, tl.top + 2 * s}, t.brush.Get());
            dc->FillRectangle({x0, tl.bottom - 2 * s, x1, tl.bottom}, t.brush.Get());
            // A barrinha que move o trecho inteiro.
            const bool barHot = hotHandle == kRange || drag == kRange;
            const float bt = barHot ? 10 * s : 8 * s;
            t.brush->SetColor(Rgba(t.accent, barHot ? 1.0f : 0.8f));
            dc->FillRoundedRectangle({{x0, tl.top - bt, x1, tl.top - 3 * s}, 2 * s, 2 * s}, t.brush.Get());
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
            handle(x0, true, hotHandle == kStart || drag == kStart);
            handle(x1, false, hotHandle == kEnd || drag == kEnd);
            // O mouse sobre a tira: uma linha fina.
            if (overTl && !drag) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.45f));
                dc->FillRectangle({hoverX - 0.5f * s, tl.top, hoverX + 0.5f * s, tl.bottom}, t.brush.Get());
            }
            // A agulha.
            const float hx = std::clamp(XOf(head), tl.left, tl.right);
            t.brush->SetColor(Rgba(0x000000, 0.4f));
            dc->FillRoundedRectangle({{hx - 2.5f * s, tl.top - 5 * s, hx + 2.5f * s, tl.bottom + 5 * s}, 2 * s, 2 * s}, t.brush.Get());
            t.brush->SetColor(Rgba(0xFFFFFF, 0.98f));
            dc->FillRoundedRectangle({{hx - 1.25f * s, tl.top - 4 * s, hx + 1.25f * s, tl.bottom + 4 * s}, s, s}, t.brush.Get());
            // Tempos.
            const D2D1_RECT_F row = TimesRow();
            Text(L"Início " + ClockText(Cur().a), t.fDetail.Get(), row, Rgba(0xFFFFFF, active == 0 ? 0.95f : 0.6f));
            std::wstring mid = L"Duração " + SpanText(Cur().b - Cur().a);
            if (segs.size() > 1) {
                LONGLONG total = 0;
                for (const auto& g : segs) total += g.b - g.a;
                mid = L"Trecho " + std::to_wstring(cur + 1) + L" de " + std::to_wstring(segs.size()) + L" · " +
                      SpanText(Cur().b - Cur().a) + L" · total " + SpanText(total);
            }
            Text(mid, t.fDetailC.Get(), row, Rgba(0xFFFFFF, 0.8f));
            Text(L"Fim " + ClockText(Cur().b), t.fHint.Get(), row, Rgba(0xFFFFFF, active == 1 ? 0.95f : 0.6f));
            // Os botões pequenos.
            const D2D1_RECT_F cr = ChipsRow();
            chips[cMute].visible = !gifMode && hasAudio;
            chips[cAdd].visible = !gifMode;
            chips[cRemove].visible = !gifMode && segs.size() > 1;
            chips[cCrop].on = cropOn;
            chips[cMute].on = mute;
            chips[cSave].enabled = !save->busy;
            float x = cr.left;
            for (int i : {cRotate, cCrop, cMute, cSave}) {
                if (!chips[i].visible) continue;
                chips[i].r = {x, cr.top, x + chips[i].w, cr.bottom};
                x += chips[i].w + 6 * s;
            }
            float xr = cr.right;
            for (int i : {cAdd, cRemove}) {
                if (!chips[i].visible) continue;
                chips[i].r = {xr - chips[i].w, cr.top, xr, cr.bottom};
                xr -= chips[i].w + 6 * s;
            }
            for (int i = 0; i < cCount; i++) DrawChip(chips[i], hotChip == i);
            // A linha de baixo: as proporções do recorte, um aviso ou as teclas.
            const D2D1_RECT_F hr = HintRow();
            if (cropOn) {
                aspects.Layout(hr.left, hr.top, hr.bottom - hr.top, t.fBodyCenter.Get());
                aspects.Draw();
                if (!gifMode)
                    Text(L"Recortar recodifica o vídeo", t.fHint.Get(), {aspects.r.right + 12 * s, hr.top, hr.right, hr.bottom},
                         Rgba(0xFFFFFF, 0.5f));
            } else {
                float na = 0;
                if (!notice.empty()) {
                    const double age = t.now - noticeT0;
                    na = noticeHold ? 1.0f : age < 2600 ? 1.0f : float(1 - EaseInOut((age - 2600) / 400));
                }
                if (na > 0) {
                    Text(notice, t.fDetail.Get(), hr, Rgba(0xFFFFFF, 0.9f * na));
                } else {
                    Text(gifMode ? L"Espaço toca · vírgula e ponto: quadro a quadro · I e O: início e fim · até 30 s"
                                 : L"Espaço toca · vírgula e ponto: quadro a quadro · I e O: início e fim · A: mais um trecho",
                         t.fDetail.Get(), hr, Rgba(0xFFFFFF, 0.42f));
                }
            }
        }
        // Rodapé: juntar ou separar os trechos (ou como sai), e os botões.
        cut.enabled = ready && Changed();
        LayoutFooter({&cancel, &cut});
        if (ready) {
            if (segs.size() > 1 && !gifMode) {
                mode.Layout(t.card.left + 20 * s, cancel.r.top, cancel.r.bottom - cancel.r.top, t.fBodyCenter.Get());
                mode.Draw();
            } else {
                const wchar_t* how = gifMode       ? L"GIF de 12 quadros por segundo, até 640 px"
                                     : cropOn      ? L"Recodifica em H.264 pela placa de vídeo"
                                     : passthrough ? L"Sem recodificar: começa no quadro-chave antes do início"
                                                   : L"Recodifica em H.264 pela placa de vídeo";
                Text(how, t.fDetail.Get(), {t.card.left + 20 * s, cancel.r.top, cancel.r.left - 12 * s, cancel.r.bottom},
                     Rgba(0xFFFFFF, 0.45f));
            }
        }
        DrawButton(cancel, hotBtn == 1);
        DrawButton(cut, hotBtn == 2);
        // A miniatura do mouse, por cima de tudo (aparece e some na hora).
        if (ready && overTl && !drag && hoverBmp) {
            const D2D1_SIZE_U z = hoverBmp->GetPixelSize();
            const bool turned = thumbRot % 180 != 0;
            const float dw = float(turned ? z.height : z.width), dh = float(turned ? z.width : z.height);
            const float h = kThumbH * s, w = std::min(220 * s, dw * h / dh);
            const float left = std::clamp(hoverX - w / 2, t.card.left + 12 * s, t.card.right - 12 * s - w);
            const D2D1_RECT_F r{left, tl.top - 16 * s - h, left + w, tl.top - 16 * s};
            t.brush->SetColor(Rgba(0x000000, 0.45f));
            dc->FillRoundedRectangle({{r.left - 2 * s, r.top - 2 * s, r.right + 2 * s, r.bottom + 2 * s}, 7 * s, 7 * s}, t.brush.Get());
            ComPtr<ID2D1RoundedRectangleGeometry> clip;
            t.factory->CreateRoundedRectangleGeometry({r, 5 * s, 5 * s}, &clip);
            dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), clip.Get()), nullptr);
            t.brush->SetColor(Rgba(0x000000, 1));
            dc->FillRectangle(r, t.brush.Get());
            DrawTurned(hoverBmp.Get(), r, true, 1, thumbRot);
            const D2D1_RECT_F pill{(r.left + r.right) / 2 - 30 * s, r.bottom - 24 * s, (r.left + r.right) / 2 + 30 * s, r.bottom - 6 * s};
            t.brush->SetColor(Rgba(0x000000, 0.6f));
            dc->FillRoundedRectangle({pill, 9 * s, 9 * s}, t.brush.Get());
            Text(ClockText(TimeAt(hoverX)), t.fDetailC.Get(), pill, Rgba(0xFFFFFF, 0.95f));
            dc->PopLayer();
            t.brush->SetColor(Rgba(0xFFFFFF, 0.25f));
            dc->DrawRoundedRectangle({{r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f}, 5 * s, 5 * s}, t.brush.Get(), 1.0f);
        }
    }

    // O que está sob o mouse na tira: alça de início/fim, a barrinha do trecho, ou nada.
    int HandleAt(POINT p) const {
        if (!known || failed) return kNone;
        const D2D1_RECT_F tl = Timeline();
        const float s = t.s;
        const float x0 = XOf(segs[size_t(cur)].a), x1 = XOf(segs[size_t(cur)].b);
        if (p.y >= tl.top - 2 * s && p.y <= tl.bottom + 8 * s) {
            const float reach = 12 * s;
            const float d0 = std::abs(p.x - (x0 - 5 * s)), d1 = std::abs(p.x - (x1 + 5 * s));
            if (d0 <= reach && d0 <= d1) return kStart;
            if (d1 <= reach) return kEnd;
        }
        if (p.y >= tl.top - 13 * s && p.y < tl.top - 2 * s && p.x >= x0 && p.x <= x1) return kRange;
        return kNone;
    }
    bool InTimeline(POINT p) const {
        const D2D1_RECT_F tl = Timeline();
        return InRect(p, {tl.left - 10 * t.s, tl.top - 2 * t.s, tl.right + 10 * t.s, tl.bottom + 8 * t.s});
    }

    void SetHandle(int which, LONGLONG ts) {
        const LONGLONG span = MinSpan();
        TrimSeg& g = Cur();
        if (which == kStart) {
            LONGLONG lo = LowBound(cur);
            if (gifMode) lo = std::max(lo, g.b - kGifMax);
            g.a = std::clamp<LONGLONG>(ts, lo, std::max(lo, g.b - span));
            active = 0;
            Show(g.a);
        } else {
            LONGLONG hi = HighBound(cur);
            if (gifMode) hi = std::min(hi, g.a + kGifMax);
            g.b = std::clamp<LONGLONG>(ts, std::min(hi, g.a + span), hi);
            active = 1;
            Show(g.b - FrameDur());
        }
    }

    void Move(POINT p) override {
        hotBtn = cancel.Hit(p) ? 1 : cut.Hit(p) ? 2 : 0;
        hotChip = -1;
        for (int i = 0; i < cCount; i++)
            if (chips[i].Hit(p)) hotChip = i;
        aspects.hot = cropOn ? aspects.HitTest(p) : -1;
        mode.hot = segs.size() > 1 ? mode.HitTest(p) : -1;
        if (drag == kStart || drag == kEnd) {
            SetHandle(drag, TimeAt(float(p.x)));
        } else if (drag == kRange) {
            TrimSeg& g = Cur();
            const LONGLONG span = g.b - g.a;
            g.a = std::clamp<LONGLONG>(TimeAt(float(p.x)) - grab, LowBound(cur), HighBound(cur) - span);
            g.b = g.a + span;
            Show(active == 0 ? g.a : g.b - FrameDur());
        } else if (drag == kHead) {
            Show(TimeAt(float(p.x)));
        } else if (drag >= kCropMove) {
            CropDrag(p);
        }
        hotHandle = drag ? kNone : HandleAt(p);
        hotCrop = drag ? -1 : CropAt(p);
        overTl = !drag && known && !failed && hotHandle == kNone && InTimeline(p) && p.y >= Timeline().top;
        if (overTl) {
            const D2D1_RECT_F tl = Timeline();
            hoverX = std::clamp(float(p.x), tl.left, tl.right);
            // Miniatura do ponto (400 passos na tira: mexer um pixel não pede outra).
            thumbs->Hover(LONGLONG(std::round((hoverX - tl.left) / (tl.right - tl.left) * 400)) * duration / 400);
        }
    }
    void Leave() override {
        hotBtn = 0;
        hotHandle = kNone;
        hotChip = -1;
        hotCrop = -1;
        aspects.hot = mode.hot = -1;
        overTl = false;
    }

    void Down(POINT p) override {
        if (!known || failed) return;
        const int c = CropAt(p);
        if (c >= 0) {
            feed->Pause();
            drag = c == 8 ? kCropMove : kCropHandle + c;
            dragFrom = p;
            cropFrom = crop;
            return;
        }
        const int h = HandleAt(p);
        if (h == kStart || h == kEnd) {
            drag = h;
            active = h == kStart ? 0 : 1;
            feed->Pause();
            return;
        }
        if (h == kRange) {
            drag = kRange;
            grab = TimeAt(float(p.x)) - Cur().a;
            feed->Pause();
            return;
        }
        if (InTimeline(p)) {
            // Clicar num outro trecho o escolhe; em qualquer ponto, a agulha vai até lá.
            const LONGLONG at = TimeAt(float(p.x));
            for (int i = 0; i < int(segs.size()); i++)
                if (at >= segs[size_t(i)].a && at < segs[size_t(i)].b) cur = i;
            drag = kHead;
            Show(at);
            return;
        }
        if (InRect(p, Box()) && !cropOn) TogglePlay();
    }

    void Up(POINT p) override {
        if (drag) {
            drag = kNone;
            hotHandle = HandleAt(p);
            hotCrop = CropAt(p);
            return;
        }
        if (cancel.Hit(p)) return ToolClose();
        if (cut.Hit(p)) return Accept();
        for (int i = 0; i < cCount; i++)
            if (chips[i].Hit(p)) return ChipAction(i);
        if (cropOn) {
            const int a = aspects.HitTest(p);
            if (a >= 0 && a != aspects.sel) {
                aspects.Select(a);
                ApplyAspect();
                return;
            }
        }
        if (segs.size() > 1) {
            const int m = mode.HitTest(p);
            if (m >= 0) mode.Select(m);
        }
    }

    void ChipAction(int i) {
        switch (i) {
            case cRotate:
                userRot = (userRot + 90) % 360;
                ApplyAspect();
                break;
            case cCrop:
                cropOn = !cropOn;
                if (cropOn) {
                    feed->Pause();
                    if (crop.Full()) ApplyAspect();
                }
                break;
            case cMute:
                mute = !mute;
                feed->sound = !mute;
                break;
            case cSave: SaveFrame(); break;
            case cAdd: AddSegment(); break;
            case cRemove: RemoveSegment(); break;
        }
    }

    void TogglePlay() {
        if (feed->playing) {
            feed->Pause();
            return;
        }
        const TrimSeg& g = Cur();
        const LONGLONG from = head >= g.a && head < g.b - 2 * FrameDur() ? head : g.a;
        feed->sound = !mute;
        feed->Play(from, g.b);
    }

    // Um trecho novo: na agulha, se ela está fora dos trechos; dentro do trecho atual, divide ali; senão
    // logo depois do atual.
    void AddSegment() {
        feed->Pause();
        const LONGLONG span = MinSpan();
        TrimSeg& g = Cur();
        auto freeAt = [&](LONGLONG ts) {
            for (const auto& o : segs)
                if (ts >= o.a && ts < o.b) return false;
            return true;
        };
        if (head > g.a + span && head < g.b - span) {
            const TrimSeg second{head, g.b};
            g.b = head;
            segs.insert(segs.begin() + cur + 1, second);
            cur++;
            Notice(L"Trecho dividido na agulha");
            return;
        }
        LONGLONG a = freeAt(head) ? head : g.b;
        LONGLONG limit = duration;
        for (const auto& o : segs)
            if (o.a >= a) limit = std::min(limit, o.a);
        if (limit - a < span) {
            Notice(L"Não há espaço livre depois deste trecho");
            return;
        }
        const TrimSeg n{a, std::min(limit, a + std::max<LONGLONG>(span, std::min<LONGLONG>(g.b - g.a, 50000000)))};
        segs.push_back(n);
        std::sort(segs.begin(), segs.end(), [](const TrimSeg& x, const TrimSeg& y) { return x.a < y.a; });
        for (int i = 0; i < int(segs.size()); i++)
            if (segs[size_t(i)].a == n.a) cur = i;
        Show(n.a);
    }

    void RemoveSegment() {
        if (segs.size() < 2) return;
        feed->Pause();
        segs.erase(segs.begin() + cur);
        cur = std::min(cur, int(segs.size()) - 1);
        Show(Cur().a);
    }

    void SaveFrame() {
        if (!known || failed) return;
        {
            std::lock_guard l(save->m);
            if (save->busy) return;
            save->busy = true;
        }
        const LONGLONG at = frameTs >= 0 ? frameTs : head;
        const std::wstring out = Unique(DirOf(path), StemOf(path) + L" (quadro " + FrameStamp(at) + L")", L".png");
        const UINT32 rot = userRot;
        const NRect c = cropOn ? crop : NRect{};
        auto sv = save;
        const std::wstring p = path;
        Notice(L"Salvando o quadro…", true);
        Detached([sv, p, at, rot, c, out] {
            CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
            MFStartup(MF_VERSION);
            std::wstring err;
            const bool ok = SaveFramePng(p, at, rot, c, out, err);
            if (ok) SelectInOpenWindows({out});
            MFShutdown();
            CoUninitialize();
            std::lock_guard l(sv->m);
            sv->busy = false;
            sv->done = true;
            sv->text = ok ? L"Quadro salvo: " + NameOf(out) : L"Não deu para salvar o quadro: " + err;
        });
    }

    void Accept() {
        if (!cut.enabled) return;
        edit = TrimEdit{};
        for (const auto& g : segs) edit.ranges.push_back({g.a, g.b});
        edit.separate = !gifMode && segs.size() > 1 && mode.sel == 1;
        edit.mute = !gifMode && mute;
        edit.gif = gifMode;
        edit.rotate = userRot;
        edit.crop = cropOn ? crop : NRect{};
        accepted = true;
        ToolClose();
    }

    bool Key(WPARAM vk) override {
        if (!known || failed) return false;
        if (GetKeyState(VK_CONTROL) < 0) return false;
        const bool shift = GetKeyState(VK_SHIFT) < 0;
        const LONGLONG step = shift ? 10000000 : 1000000;
        TrimSeg& g = Cur();
        switch (vk) {
            case VK_LEFT: SetHandle(active == 0 ? kStart : kEnd, (active == 0 ? g.a : g.b) - step); return true;
            case VK_RIGHT: SetHandle(active == 0 ? kStart : kEnd, (active == 0 ? g.a : g.b) + step); return true;
            case VK_HOME: SetHandle(active == 0 ? kStart : kEnd, 0); return true;
            case VK_END: SetHandle(active == 0 ? kStart : kEnd, duration); return true;
            case VK_TAB:
                active = 1 - active;
                Show(active == 0 ? g.a : g.b - FrameDur());
                return true;
            case VK_SPACE: TogglePlay(); return true;
            case VK_OEM_COMMA:
                feed->Pause();
                Show((frameTs >= 0 && head - frameTs < FrameDur() ? frameTs : head) - FrameDur() + FrameDur() / 4);
                return true;
            case VK_OEM_PERIOD:
                feed->Pause();
                Show((frameTs >= 0 && head - frameTs < FrameDur() ? frameTs : head) + FrameDur() + FrameDur() / 4);
                return true;
            case 'I': SetHandle(kStart, head); return true;
            case 'O': SetHandle(kEnd, head + FrameDur()); return true;
            case 'A':
                if (!gifMode) AddSegment();
                return true;
            case VK_DELETE:
                if (!gifMode) RemoveSegment();
                return true;
            case 'S': SaveFrame(); return true;
            case 'R': ChipAction(cRotate); return true;
            case 'C': ChipAction(cCrop); return true;
            case 'M':
                if (!gifMode && hasAudio) ChipAction(cMute);
                return true;
            case VK_RETURN: Accept(); return true;
        }
        return false;
    }

    HCURSOR Cursor(POINT p) override {
        const int c = drag >= kCropMove ? (drag == kCropMove ? 8 : drag - kCropHandle) : drag ? -1 : CropAt(p);
        if (c == 8) return LoadCursorW(nullptr, IDC_SIZEALL);
        if (c == 0 || c == 2) return LoadCursorW(nullptr, IDC_SIZENWSE);
        if (c == 1 || c == 3) return LoadCursorW(nullptr, IDC_SIZENESW);
        if (c == 4 || c == 6) return LoadCursorW(nullptr, IDC_SIZENS);
        if (c == 5 || c == 7) return LoadCursorW(nullptr, IDC_SIZEWE);
        const int h = drag ? drag : HandleAt(p);
        if (h == kStart || h == kEnd) return LoadCursorW(nullptr, IDC_SIZEWE);
        if (h == kRange) return LoadCursorW(nullptr, IDC_SIZEALL);
        return nullptr;
    }
};

// Devolve true se a pessoa escolheu (em g_opt.edit). `gif`: o cartão do GIF de um vídeo só.
bool RunTrim(HINSTANCE inst, const std::vector<std::wstring>& files, bool gif = false) {
    if (files.empty()) return false;
    TrimUi ui;
    ui.path = files[0];
    ui.gifMode = gif;
    ui.title = gif ? L"Criar GIF" : L"Cortar vídeo";
    ui.subtitle = NameOf(files[0]);
    ui.width = 680;
    ui.maxHeight = TrimUi::kTop + TrimUi::kBoxMaxH + TrimUi::kBelow;
    Log(L"%ls: %ls", gif ? L"gif" : L"cortar", files[0].c_str());
    RunToolWindow(inst, ui);
    if (!ui.accepted) return false;
    g_opt.edit = ui.edit;
    Log(L"cortar: %ls", EditText(g_opt.edit).c_str());
    return true;
}
