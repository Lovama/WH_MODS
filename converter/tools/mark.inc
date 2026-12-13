////////////////////////////////////////////////////////////////////////////////
// "Marca d'água…" (destino `mark`): o cartão com a prévia na primeira imagem, desenhada pela mesma
// DrawMarked do conversor (a prévia é o resultado). Ao aceitar, o palco e o conversor gravam
// "nome (marca).ext" ao lado de cada imagem, no mesmo formato. Os últimos ajustes ficam em
// HKCU\Software\Lovama\lv-convert\Marca.

constexpr wchar_t kMarkKey[] = L"Software\\Lovama\\lv-convert\\Marca";

struct MarkLoad {
    std::mutex m;
    std::vector<BYTE> px;
    UINT w = 0, h = 0;
    std::atomic<bool> done{false}, failed{false}, stop{false};
};

struct MarkUi : ToolUi {
    std::vector<std::wstring> files;
    UINT imgW = 0, imgH = 0;  // A primeira imagem, já em pé.
    MarkEdit m;
    TextBox text;
    Segmented ink, size, opacity, border, borderInk;
    Button cancel, apply;
    int hotBtn = 0, hotCell = -1;
    TextBox* hotBox = nullptr;
    bool accepted = false;
    std::shared_ptr<MarkLoad> load = std::make_shared<MarkLoad>();
    ComPtr<ID2D1Bitmap1> image;
    ComPtr<ID2D1CommandList> textList;
    ComPtr<ID2D1Effect> shadow;
    float fontSize = 0;
    double imageT0 = -1;
    float boxW = 0, boxH = 0;  // DIPs: cabe o resultado com a borda grossa; nunca muda (nada pula).
    D2D1_RECT_F box{}, all{}, img{}, cells[9]{};
    static constexpr float kBoxW = 560, kBoxMaxH = 315, kTop = 68, kRowH = 32, kRowStep = 44, kLabelW = 62;

    void FitBox() {
        const double w = imgW ? imgW : 16, h = imgH ? imgH : 9, b = std::min(w, h) * 0.04;
        const double f = std::min(kBoxW / (w + 2 * b), kBoxMaxH / (h + 2 * b));
        boxW = float(std::round((w + 2 * b) * f));
        boxH = float(std::round((h + 2 * b) * f));
    }
    float RowsTop() const { return kTop + boxH + 18; }
    float WantHeight() override { return RowsTop() + 2 * kRowStep + kRowH + 20 + 72; }

    std::vector<Segmented*> Segs() { return {&ink, &size, &opacity, &border, &borderInk}; }

    void Layout() override {
        const float s = t.s, L = t.card.left + 20 * s;
        m.accent = t.accent;
        const float cx = (t.card.left + t.card.right) / 2, top = t.card.top + kTop * s;
        box = {std::round(cx - boxW * s / 2), top, std::round(cx + boxW * s / 2), top + std::round(boxH * s)};
        const float y0 = t.card.top + RowsTop() * s, x0 = L + kLabelW * s;
        text.r = {x0, y0, x0 + 268 * s, y0 + kRowH * s};
        ink.items = {L"Branco", L"Preto"};
        ink.Layout(text.r.right + 10 * s, y0, kRowH * s, t.fBodyCenter.Get());
        const float y1 = y0 + kRowStep * s, cw = 20 * s, ch = 9 * s, gap = 3 * s;
        const float gy = y1 + (kRowH * s - (3 * ch + 2 * gap)) / 2;
        for (int i = 0; i < 9; i++) {
            const float x = x0 + (i % 3) * (cw + gap), y = gy + (i / 3) * (ch + gap);
            cells[i] = {x, y, x + cw, y + ch};
        }
        size.items = {L"Pequeno", L"Médio", L"Grande"};
        size.Layout(x0 + 3 * cw + 2 * gap + 16 * s, y1, kRowH * s, t.fBodyCenter.Get());
        opacity.items = {L"40%", L"70%", L"100%"};
        opacity.Layout(size.r.right + 10 * s, y1, kRowH * s, t.fBodyCenter.Get());
        const float y2 = y1 + kRowStep * s;
        border.items = {L"Sem", L"Fina", L"Grossa"};
        border.Layout(x0, y2, kRowH * s, t.fBodyCenter.Get());
        borderInk.items = {L"Branca", L"Preta", L"Destaque"};
        borderInk.Layout(border.r.right + 10 * s, y2, kRowH * s, t.fBodyCenter.Get());
        ink.sel = m.ink;
        size.sel = m.size;
        opacity.sel = m.opacity <= 40 ? 0 : m.opacity <= 70 ? 1 : 2;
        border.sel = m.border;
        borderInk.sel = m.borderInk;
        cancel.text = L"Cancelar";
        apply.text = L"Aplicar";
        apply.style = 1;
        LayoutFooter({&cancel, &apply});
        if (!shadow && SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1Shadow, &shadow)))
            shadow->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION, static_cast<UINT32>(2) /* quality */);
        Rebuild();
    }

    // O resultado (com a borda desta escolha) no meio da caixa, e o texto de novo. Fora do desenho.
    void Rebuild() {
        const double w = imgW ? imgW : 16, h = imgH ? imgH : 9, b = std::min(w, h) * m.BorderK();
        const double bw = box.right - box.left, bh = box.bottom - box.top;
        const double f = std::min(bw / (w + 2 * b), bh / (h + 2 * b));
        const float aw = float((w + 2 * b) * f), ah = float((h + 2 * b) * f);
        const float cx = (box.left + box.right) / 2, cy = (box.top + box.bottom) / 2;
        all = {cx - aw / 2, cy - ah / 2, cx + aw / 2, cy + ah / 2};
        const float inset = float(b * f);
        img = {all.left + inset, all.top + inset, all.right - inset, all.bottom - inset};
        MarkTextList(t.dc.Get(), img, m, textList, fontSize);
        apply.enabled = m.Any();
    }

    void Opened() override {
        auto l = load;
        const std::wstring path = files[0];
        // Sem borda a imagem ocupa a caixa toda: a prévia é carregada nesse tamanho (o maior).
        const double w = imgW ? imgW : 16, h = imgH ? imgH : 9;
        const double f = std::min((box.right - box.left) / w, (box.bottom - box.top) / h);
        const UINT tw = std::max<UINT>(1, UINT(std::lround(w * f))), th = std::max<UINT>(1, UINT(std::lround(h * f)));
        const bool flatten = MarkExt(path) == L".jpg" || MarkExt(path) == L".bmp" || MarkExt(path) == L".heic";
        Detached([l, path, tw, th, flatten] {
            CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            const double t0 = NowMs();
            Gpu g;
            Source src;
            Pixels px;
            std::wstring err;
            const bool ok = g.InitWic() && LoadImageFile(g, path, src, err) &&
                            RenderSource(g, src, tw, th, D2D1::RectF(0, 0, float(tw), float(th)), flatten, px, err);
            if (ok && !l->stop) {
                std::lock_guard lock(l->m);
                l->px = std::move(px.data);
                l->w = tw;
                l->h = th;
            }
            l->failed = !ok;
            l->done = true;
            Log(L"marca: prévia %ux%u em %.0f ms%ls%ls", tw, th, NowMs() - t0, ok ? L"" : L", falhou: ", err.c_str());
            CoUninitialize();
        });
        // A primeira vez que o DirectWrite abre esta fonte leva centenas de ms: abre já, fora do desenho.
        Detached([] {
            IDWriteFactory* dw = MarkWrite();
            ComPtr<IDWriteTextFormat> f;
            ComPtr<IDWriteTextLayout> l;
            DWRITE_TEXT_METRICS tm{};
            if (dw && SUCCEEDED(dw->CreateTextFormat(L"Segoe UI Variable Display", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                                     DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 40, L"", &f)) &&
                SUCCEEDED(dw->CreateTextLayout(L"\u00A9 Ag", 4, f.Get(), 1000, 100, &l)))
                l->GetMetrics(&tm);
        });
        g_focus = &text;
        text.SelectAll();
    }
    void Closing() override { load->stop = true; }

    void Draw(double) override {
        const float s = t.s;
        auto& dc = t.dc;
        if (!image && load->done && !load->failed) {
            std::lock_guard lock(load->m);
            auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                                 D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
            if (load->w && SUCCEEDED(dc->CreateBitmap(D2D1::SizeU(load->w, load->h), load->px.data(), load->w * 4, props, &image)))
                imageT0 = t.now;
        }
        // A caixa da prévia: um fundo escuro (a transparência de um PNG aparece escura).
        t.brush->SetColor(Rgba(0x000000, 0.35f));
        dc->FillRoundedRectangle({box, 6 * s, 6 * s}, t.brush.Get());
        const float fade = image ? float(EaseInOut((t.now - imageT0) / kRowFadeMs)) : 0.0f;
        DrawMarked(dc.Get(), image.Get(), img, all, m, textList.Get(), fontSize, shadow, image ? fade : 1.0f);
        if (!image) {
            if (load->failed) Text(L"O Windows não lê esta imagem", t.fBodyCenter.Get(), box, Rgba(0xFFFFFF, 0.8f));
            else DrawSpinner({(box.left + box.right) / 2, (box.top + box.bottom) / 2}, 10 * s);
        }
        // Os controles.
        const float L = t.card.left + 20 * s;
        auto label = [&](const wchar_t* tx, float top) {
            Text(tx, t.fDetail.Get(), {L, top, L + kLabelW * s, top + kRowH * s}, Rgba(0xFFFFFF, 0.62f));
        };
        label(L"Texto", text.r.top);
        label(L"Lugar", size.r.top);
        label(L"Borda", border.r.top);
        DrawTextBox(text, hotBox == &text);
        for (Segmented* g : Segs()) g->Draw();
        for (int i = 0; i < 9; i++) {
            const bool on = i == m.pos, hot = i == hotCell;
            t.brush->SetColor(on ? Rgba(t.accent) : Rgba(0xFFFFFF, hot ? 0.24f : 0.09f));
            dc->FillRoundedRectangle({cells[i], 2 * s, 2 * s}, t.brush.Get());
        }
        // Rodapé.
        std::wstring status;
        D2D1_COLOR_F color = Rgba(0xFFFFFF, 0.62f);
        if (!m.Any()) {
            status = L"Escreva um texto ou escolha uma borda";
        } else if (files.size() == 1) {
            status = L"Sai “" + StemOf(files[0]) + (m.text.empty() ? L" (borda)" : L" (marca)") + MarkExt(files[0]) +
                     L"” ao lado";
        } else {
            status = std::to_wstring(files.size()) + L" imagens: cada uma ganha uma cópia ao lado";
        }
        Text(status, t.fDetail.Get(), {L, apply.r.top, cancel.r.left - 8 * s, apply.r.bottom}, color);
        DrawButton(cancel, hotBtn == 1);
        DrawButton(apply, hotBtn == 2);
    }

    void Move(POINT p) override {
        hotBtn = cancel.Hit(p) ? 1 : apply.Hit(p) ? 2 : 0;
        hotBox = InRect(p, text.r) ? &text : nullptr;
        hotCell = -1;
        for (int i = 0; i < 9; i++)
            if (InRect(p, {cells[i].left - 1.5f * t.s, cells[i].top - 1.5f * t.s, cells[i].right + 1.5f * t.s, cells[i].bottom + 1.5f * t.s}))
                hotCell = i;
        for (Segmented* g : Segs()) g->hot = g->HitTest(p);
        if (text.selecting) BoxDrag(text, p);
    }
    void Leave() override {
        hotBtn = 0;
        hotCell = -1;
        hotBox = nullptr;
        for (Segmented* g : Segs()) g->hot = -1;
    }

    void Down(POINT p) override {
        if (InRect(p, text.r)) {
            g_focus = &text;
            BoxDown(text, p);
            return;
        }
        if (hotCell >= 0) {
            m.pos = hotCell;
            Rebuild();
            return;
        }
        auto pick = [&](Segmented& g, int& field, std::initializer_list<int> values) {
            const int i = g.HitTest(p);
            if (i < 0) return false;
            g.Select(i);
            field = *(values.begin() + i);
            Rebuild();
            return true;
        };
        if (pick(ink, m.ink, {0, 1}) || pick(size, m.size, {0, 1, 2}) || pick(opacity, m.opacity, {40, 70, 100}) ||
            pick(border, m.border, {0, 1, 2}) || pick(borderInk, m.borderInk, {0, 1, 2}))
            return;
    }
    void Up(POINT p) override {
        text.selecting = false;
        if (cancel.Hit(p)) ToolClose();
        else if (apply.Hit(p)) Accept();
    }

    void SyncText() {
        if (text.text == m.text) return;
        m.text = text.text;
        Rebuild();
    }
    bool Key(WPARAM vk) override {
        if (vk == VK_RETURN) {
            Accept();
            return true;
        }
        if (BoxKey(text, vk)) {
            SyncText();
            return true;
        }
        return false;
    }
    void Char(wchar_t c) override {
        if (c >= 32) {
            BoxInsert(text, std::wstring(1, c));
            SyncText();
        }
    }
    HCURSOR Cursor(POINT p) override { return InRect(p, text.r) ? LoadCursorW(nullptr, IDC_IBEAM) : nullptr; }

    void Accept() {
        if (!m.Any()) return;
        accepted = true;
        ToolClose();
    }
};

void LoadMarkSettings(MarkEdit& m) {
    auto dword = [](const wchar_t* name, int fallback) {
        DWORD v = 0, size = sizeof(v);
        return RegGetValueW(HKEY_CURRENT_USER, kMarkKey, name, RRF_RT_REG_DWORD, nullptr, &v, &size) == ERROR_SUCCESS
                   ? int(v) : fallback;
    };
    wchar_t buf[256]{};
    DWORD size = sizeof(buf);
    if (RegGetValueW(HKEY_CURRENT_USER, kMarkKey, L"Text", RRF_RT_REG_SZ, nullptr, buf, &size) == ERROR_SUCCESS) m.text = buf;
    m.pos = std::clamp(dword(L"Position", 8), 0, 8);
    m.size = std::clamp(dword(L"Size", 1), 0, 2);
    m.opacity = std::clamp(dword(L"Opacity", 70), 10, 100);
    m.ink = std::clamp(dword(L"Ink", 0), 0, 1);
    m.border = std::clamp(dword(L"Border", 0), 0, 2);
    m.borderInk = std::clamp(dword(L"BorderInk", 0), 0, 2);
}

void SaveMarkSettings(const MarkEdit& m) {
    RegSetKeyValueW(HKEY_CURRENT_USER, kMarkKey, L"Text", REG_SZ, m.text.c_str(), DWORD((m.text.size() + 1) * sizeof(wchar_t)));
    auto dword = [](const wchar_t* name, int v) {
        const DWORD d = DWORD(v);
        RegSetKeyValueW(HKEY_CURRENT_USER, kMarkKey, name, REG_DWORD, &d, sizeof(d));
    };
    dword(L"Position", m.pos);
    dword(L"Size", m.size);
    dword(L"Opacity", m.opacity);
    dword(L"Ink", m.ink);
    dword(L"Border", m.border);
    dword(L"BorderInk", m.borderInk);
}

bool RunMark(HINSTANCE inst, std::vector<std::wstring>& files) {
    std::erase_if(files, [](const std::wstring& f) { return KindOf(f) != kImage; });
    if (files.empty()) return false;
    MarkUi ui;
    ui.files = files;
    {
        Gpu g;
        Source s;
        std::wstring err;
        if (g.InitWic() && LoadImageFile(g, files[0], s, err)) {
            ui.imgW = s.ow();
            ui.imgH = s.oh();
        }
    }
    LoadMarkSettings(ui.m);
    ui.text.maxLen = 80;
    ui.text.placeholder = L"Ex.: © Seu nome";
    ui.text.SetText(ui.m.text);
    ui.FitBox();
    ui.title = L"Marca d'água";
    ui.subtitle = files.size() == 1 ? NameOf(files[0]) : std::to_wstring(files.size()) + L" imagens · prévia na primeira";
    ui.width = 600;
    ui.maxHeight = ui.WantHeight();
    Log(L"marca: %zu imagem(ns), a primeira %ux%u", files.size(), ui.imgW, ui.imgH);
    RunToolWindow(inst, ui);
    if (!ui.accepted) return false;
    g_opt.mark = ui.m;
    SaveMarkSettings(ui.m);
    return true;
}
