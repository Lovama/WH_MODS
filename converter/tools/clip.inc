////////////////////////////////////////////////////////////////////////////////
// "Área de transferência" (destino `clip`): o histórico que o mod Área de transferência (lv) guarda em
// %LOCALAPPDATA%\lv-clipboard. O Win+V abre este cartão perto do cursor de texto: busca, miniaturas das
// imagens, fixar, apagar (Ctrl+Z desfaz enquanto o cartão está aberto). Enter ou o clique põe o item na
// área de transferência e cola na janela que estava em foco.
//
// A pasta (o contrato com o mod, docs/CONEXOES.md):
//   index.txt  UTF-8. 1ª linha "lv-clipboard\t2\t<quando o Windows ligou, ms>"; depois um item
//              por linha, o mais novo primeiro: id \t tipo (t, i, f) \t fixado (0/1) \t ms desde 1970 \t
//              hash \t extra (imagem "LxA", arquivos a contagem) \t prévia (sem \t nem quebras).
//   <id>.txt   o texto (UTF-8); <id>.png a imagem; <id>.lst os caminhos (UTF-8, um por linha).
// Quem lê e grava o índice segura o mutex "Local\lv-clipboard". O formato "LvClipboardOwn" (o id) marca o
// que este cartão pôs na área de transferência: o mod só sobe o item, sem criar outro.

struct ClipItem {
    std::wstring id, hash, extra, preview, lower;
    wchar_t kind = L't';
    bool pinned = false;
    ULONGLONG time = 0;
};

std::string ClipUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

std::wstring ClipWide(const std::string& s) {
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), n);
    return w;
}

bool ClipRead(const std::wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    bool ok = size.QuadPart < (256LL << 20);
    if (ok) {
        out.resize(size_t(size.QuadPart));
        DWORD got = 0;
        ok = out.empty() || (ReadFile(h, out.data(), DWORD(out.size()), &got, nullptr) && got == out.size());
    }
    CloseHandle(h);
    return ok;
}

bool ClipWrite(const std::wstring& path, const std::string& data) {
    const std::wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD wrote = 0;
    const bool ok = data.empty() || (WriteFile(h, data.data(), DWORD(data.size()), &wrote, nullptr) && wrote == data.size() &&
                                     FlushFileBuffers(h));  // No disco antes de trocar de nome: uma queda de luz deixaria zeros.
    CloseHandle(h);
    if (!ok || !MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

struct ClipLock {
    HANDLE m = CreateMutexW(nullptr, FALSE, L"Local\\lv-clipboard");
    ClipLock() {
        if (m) WaitForSingleObject(m, 2000);
    }
    ~ClipLock() {
        if (m) {
            ReleaseMutex(m);
            CloseHandle(m);
        }
    }
};

std::vector<std::wstring> ClipSplit(const std::wstring& line, wchar_t sep) {
    std::vector<std::wstring> out;
    size_t a = 0;
    for (size_t b; (b = line.find(sep, a)) != std::wstring::npos; a = b + 1) out.push_back(line.substr(a, b - a));
    out.push_back(line.substr(a));
    return out;
}

// Lê o índice; `header` fica com a primeira linha (o mod a confere ao iniciar).
// ok = false: o índice existe e não deu para ler. Quem ia gravar desiste: gravaria uma lista vazia por cima, e os
// fixados se perderiam (o mod faz igual).
std::vector<ClipItem> ClipLoad(const std::wstring& dir, std::wstring* header = nullptr, bool* ok = nullptr) {
    std::vector<ClipItem> out;
    std::string raw;
    const std::wstring path = dir + L"index.txt";
    if (ok) *ok = true;
    for (int i = 0; !ClipRead(path, raw); i++) {
        if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND) return out;
        if (i == 10) {
            if (ok) *ok = false;
            return out;
        }
        Sleep(50);
    }
    const std::wstring text = ClipWide(raw);
    bool first = true;
    for (const auto& line0 : ClipSplit(text, L'\n')) {
        std::wstring line = line0;
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (first) {
            first = false;
            if (header) *header = line;
            continue;
        }
        const auto f = ClipSplit(line, L'\t');
        if (f.size() < 7 || f[0].empty()) continue;
        ClipItem it;
        it.id = f[0];
        it.kind = f[1].empty() ? L't' : f[1][0];
        it.pinned = f[2] == L"1";
        it.time = _wcstoui64(f[3].c_str(), nullptr, 10);
        it.hash = f[4];
        it.extra = f[5];
        it.preview = f[6];
        it.lower = Lower(it.preview);
        out.push_back(std::move(it));
    }
    return out;
}

bool ClipSave(const std::wstring& dir, const std::wstring& header, const std::vector<ClipItem>& items) {
    std::wstring text = header + L"\n";
    for (const auto& it : items)
        text += it.id + L"\t" + std::wstring(1, it.kind) + L"\t" + (it.pinned ? L"1" : L"0") + L"\t" +
                std::to_wstring(it.time) + L"\t" + it.hash + L"\t" + it.extra + L"\t" + it.preview + L"\n";
    return ClipWrite(dir + L"index.txt", ClipUtf8(text));
}

const wchar_t* ClipExt(wchar_t kind) { return kind == L'i' ? L".png" : kind == L'f' ? L".lst" : L".txt"; }

FILETIME ClipStamp(const std::wstring& dir) {
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    GetFileAttributesExW((dir + L"index.txt").c_str(), GetFileExInfoStandard, &fad);
    return fad.ftLastWriteTime;
}

// Miniaturas das imagens: decodificadas numa linha de execução à parte (um PNG grande leva dezenas de ms).
struct ClipThumbJob {
    std::mutex m;
    std::condition_variable cv;
    std::deque<std::wstring> queue;
    std::map<std::wstring, ComPtr<IWICBitmap>> ready;
    bool stop = false;
};

void ClipThumbThread(std::shared_ptr<ClipThumbJob> job, std::wstring dir, UINT maxW, UINT maxH) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    {
        ComPtr<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
        for (;;) {
            std::wstring id;
            {
                std::unique_lock l(job->m);
                job->cv.wait(l, [&] { return job->stop || !job->queue.empty(); });
                if (job->stop) break;
                id = job->queue.front();
                job->queue.pop_front();
            }
            ComPtr<IWICBitmap> out;
            ComPtr<IWICBitmapDecoder> dec;
            ComPtr<IWICBitmapFrameDecode> frame;
            ComPtr<IWICBitmapScaler> scaler;
            UINT w = 0, h = 0;
            if (wic &&
                SUCCEEDED(wic->CreateDecoderFromFilename((dir + id + L".png").c_str(), nullptr, GENERIC_READ,
                                                         WICDecodeMetadataCacheOnDemand, &dec)) &&
                SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w && h) {
                const double k = std::min({1.0, double(maxW) / w, double(maxH) / h});
                const UINT tw2 = std::max(1u, UINT(std::lround(w * k))), th2 = std::max(1u, UINT(std::lround(h * k)));
                if (SUCCEEDED(wic->CreateBitmapScaler(&scaler)) &&
                    SUCCEEDED(scaler->Initialize(frame.Get(), tw2, th2, WICBitmapInterpolationMode(4))))
                    wic->CreateBitmapFromSource(scaler.Get(), WICBitmapCacheOnLoad, &out);
            }
            std::lock_guard l(job->m);
            job->ready[id] = out;  // Mesmo vazio: não tenta de novo.
        }
    }
    CoUninitialize();
}

struct ClipUi : ToolUi {
    std::wstring dir, header;
    std::vector<ClipItem> items;
    std::vector<int> shown;  // Índices em `items` que passam na busca.
    std::map<std::wstring, ComPtr<ID2D1Bitmap1>> thumbs;
    std::set<std::wstring> asked;
    std::shared_ptr<ClipThumbJob> thumbJob = std::make_shared<ClipThumbJob>();
    TextBox search;
    Scroller scroll;
    ComPtr<IDWriteTextFormat> fWrap, fLine;
    int sel = 0, hot = -1, hotPin = -1;
    bool downOnList = false;
    std::wstring pasteId;
    FILETIME stamp{};
    double checkT = 0, openedT = 0;
    bool wasActive = false;
    struct Removed {
        ClipItem item;
        size_t at = 0;
    };
    std::vector<Removed> removed;  // Para o Ctrl+Z; os arquivos ficam como <id>.del<ext> até fechar.
    static constexpr float kSearchTop = 68, kListTop = 110, kPad = 12;

    static float RowH(const ClipItem& it) { return it.kind == L'i' ? 84 : it.kind == L'f' ? 52 : 60; }

    float ContentH() const {
        float h = 0;
        for (int i : shown) h += RowH(items[size_t(i)]) + 2;
        return h;
    }

    float WantHeight() override {
        const float body = shown.empty() ? 92 : std::max(60.0f, ContentH());
        return kListTop + body + kPad;
    }

    void Filter() {
        const std::wstring keep = sel >= 0 && sel < int(shown.size()) ? items[size_t(shown[size_t(sel)])].id : L"";
        const std::wstring q = Lower(search.text);
        shown.clear();
        // Fixados primeiro, depois do mais novo para o mais velho (a ordem do índice).
        for (int pass = 0; pass < 2; pass++)
            for (size_t i = 0; i < items.size(); i++) {
                const ClipItem& it = items[i];
                if (it.pinned != (pass == 0)) continue;
                if (!q.empty() && it.lower.find(q) == std::wstring::npos &&
                    !(it.kind == L'i' && std::wstring(L"imagem").find(q) == 0))
                    continue;
                shown.push_back(int(i));
            }
        sel = 0;
        for (size_t k = 0; k < shown.size(); k++)
            if (items[size_t(shown[k])].id == keep) sel = int(k);
        if (shown.empty()) sel = -1;
    }

    void Reload() {
        {
            ClipLock lock;
            bool ok = false;
            auto disk = ClipLoad(dir, &header, &ok);
            if (!ok) return;  // Preso por outro programa: fica como está e tenta de novo na próxima volta.
            items = std::move(disk);
        }
        stamp = ClipStamp(dir);
        Filter();
    }

    void Layout() override {
        wchar_t family[64] = L"Segoe UI";
        t.fBody->GetFontFamilyName(family, ARRAYSIZE(family));
        ComPtr<IDWriteInlineObject> sign;
        const DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        fWrap = MakeFormat(family, DWRITE_FONT_WEIGHT_NORMAL, 14 * t.s, DWRITE_TEXT_ALIGNMENT_LEADING);
        if (fWrap) {
            fWrap->SetWordWrapping(DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
            fWrap->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            fWrap->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, 19 * t.s, 15 * t.s);
            if (SUCCEEDED(t.dw->CreateEllipsisTrimmingSign(fWrap.Get(), &sign))) fWrap->SetTrimming(&trim, sign.Get());
        }
        fLine = MakeFormat(family, DWRITE_FONT_WEIGHT_NORMAL, 14 * t.s, DWRITE_TEXT_ALIGNMENT_LEADING);
        sign.Reset();
        if (fLine && SUCCEEDED(t.dw->CreateEllipsisTrimmingSign(fLine.Get(), &sign))) fLine->SetTrimming(&trim, sign.Get());
        search.placeholder = L"Buscar";
        search.maxLen = 200;
        g_focus = &search;
        Detached([job = thumbJob, d = dir, w = UINT(120 * t.s), h = UINT(68 * t.s)] { ClipThumbThread(job, d, w, h); });
    }

    void Opened() override { openedT = t.now; }

    D2D1_RECT_F ListView() const {
        const float s = t.s;
        return {t.card.left + 8 * s, t.card.top + kListTop * s, t.card.right - 8 * s, t.card.bottom - kPad * s};
    }

    // A faixa da linha `k` de `shown` (na tela, já com a rolagem).
    D2D1_RECT_F RowRect(size_t k) const {
        const float s = t.s;
        const D2D1_RECT_F v = ListView();
        float y = 0;
        for (size_t j = 0; j < k; j++) y += (RowH(items[size_t(shown[j])]) + 2) * s;
        const float h = RowH(items[size_t(shown[k])]) * s;
        return {v.left, v.top + y - scroll.pos, v.right - 6 * s, v.top + y - scroll.pos + h};
    }

    D2D1_RECT_F PinRect(const D2D1_RECT_F& r) const {
        const float s = t.s, cy = r.top + 22 * s;
        return {r.right - 36 * s, cy - 14 * s, r.right - 8 * s, cy + 14 * s};
    }

    void Reveal(int k) {
        if (k < 0 || k >= int(shown.size())) return;
        const float s = t.s;
        float y = 0;
        for (int j = 0; j < k; j++) y += (RowH(items[size_t(shown[size_t(j)])]) + 2) * s;
        scroll.Reveal(y, y + RowH(items[size_t(shown[size_t(k)])]) * s);
    }

    ID2D1Bitmap1* Thumb(const ClipItem& it) {
        if (auto f = thumbs.find(it.id); f != thumbs.end()) return f->second.Get();
        ComPtr<IWICBitmap> wb;
        bool done = false;
        {
            std::lock_guard l(thumbJob->m);
            if (auto r = thumbJob->ready.find(it.id); r != thumbJob->ready.end()) {
                wb = r->second;
                done = true;
            } else if (!asked.count(it.id)) {
                asked.insert(it.id);
                thumbJob->queue.push_back(it.id);
                thumbJob->cv.notify_one();
            }
        }
        if (!done) return nullptr;
        auto& slot = thumbs[it.id];
        if (wb) slot = ToD2D(wb.Get());
        return slot.Get();
    }

    void DrawRow(size_t k, const D2D1_RECT_F& r) {
        const float s = t.s;
        auto& dc = t.dc;
        const ClipItem& it = items[size_t(shown[k])];
        const bool isSel = int(k) == sel, isHot = int(k) == hot;
        if (isSel || isHot) {
            t.brush->SetColor(Rgba(0xFFFFFF, isSel ? 0.085f : 0.05f));
            dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
        }
        if (isSel) {
            t.brush->SetColor(Rgba(t.accent));
            const float cy = (r.top + r.bottom) / 2;
            dc->FillRoundedRectangle({{r.left, cy - 8 * s, r.left + 3 * s, cy + 8 * s}, 1.5f * s, 1.5f * s}, t.brush.Get());
        }
        const float left = r.left + 14 * s, right = r.right - 44 * s;
        if (it.kind == L't') {
            dc->PushAxisAlignedClip({left, r.top + 8 * s, right, r.bottom - 8 * s}, D2D1_ANTIALIAS_MODE_ALIASED);
            ComPtr<IDWriteTextLayout> l;
            if (fWrap && SUCCEEDED(t.dw->CreateTextLayout(it.preview.c_str(), UINT32(it.preview.size()), fWrap.Get(),
                                                          right - left, 38 * s, &l))) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.93f));
                dc->DrawTextLayout({left, r.top + 10 * s}, l.Get(), t.brush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
            dc->PopAxisAlignedClip();
        } else if (it.kind == L'i') {
            const D2D1_RECT_F box{left, r.top + 8 * s, left + 120 * s, r.bottom - 8 * s};
            if (ID2D1Bitmap1* b = Thumb(it)) {
                const D2D1_SIZE_F sz = b->GetSize();
                const float k2 = std::min((box.right - box.left) / sz.width, (box.bottom - box.top) / sz.height);
                const float w = std::round(sz.width * k2), h = std::round(sz.height * k2);
                const D2D1_RECT_F img{box.left, std::round((box.top + box.bottom - h) / 2), box.left + w,
                                      std::round((box.top + box.bottom - h) / 2) + h};
                dc->DrawBitmap(b, img, 1.0f, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                t.brush->SetColor(Rgba(0xFFFFFF, 0.12f));
                dc->DrawRectangle({img.left + 0.5f, img.top + 0.5f, img.right - 0.5f, img.bottom - 0.5f}, t.brush.Get());
            } else {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.05f));
                dc->FillRoundedRectangle({box, 4 * s, 4 * s}, t.brush.Get());
            }
            Text(L"Imagem", fLine.Get(), {box.right + 12 * s, r.top + 18 * s, right, r.top + 38 * s}, Rgba(0xFFFFFF, 0.93f));
            std::wstring size = it.extra;
            if (auto x = size.find(L'x'); x != std::wstring::npos) size.replace(x, 1, L" × ");
            Text(size, t.fDetail.Get(), {box.right + 12 * s, r.top + 40 * s, right, r.top + 58 * s}, Rgba(0xFFFFFF, 0.6f));
        } else {
            const size_t n = size_t(_wtoi(it.extra.c_str()));
            Text(std::wstring(1, wchar_t(n > 1 ? 0xE8B7 : 0xE8A5)), t.fGlyph.Get(),
                 {left - 4 * s, r.top, left + 28 * s, r.bottom}, Rgba(0xFFFFFF, 0.8f));
            const std::wstring first = it.preview.substr(0, it.preview.find(L" · "));
            Text(first, fLine.Get(), {left + 36 * s, r.top + 7 * s, right, r.top + 27 * s}, Rgba(0xFFFFFF, 0.93f));
            Text(n > 1 ? L"e mais " + Count(n - 1, L"item", L"itens") : L"Arquivo", t.fDetail.Get(),
                 {left + 36 * s, r.top + 27 * s, right, r.top + 45 * s}, Rgba(0xFFFFFF, 0.6f));
        }
        // Fixar: sempre à vista quando fixado; nos outros, com o ponteiro ou a seleção.
        if (it.pinned || isHot || isSel) {
            const D2D1_RECT_F p = PinRect(r);
            const bool pinHot = int(k) == hotPin;
            if (pinHot) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.09f));
                dc->FillRoundedRectangle({p, 4 * s, 4 * s}, t.brush.Get());
            }
            Text(std::wstring(1, wchar_t(it.pinned ? 0xE840 : 0xE718)), t.fChevron.Get(), p,
                 it.pinned ? Rgba(t.accent) : Rgba(0xFFFFFF, pinHot ? 0.95f : 0.6f));
        }
    }

    void Draw(double dt) override {
        const float s = t.s;
        auto& dc = t.dc;
        // O índice mudou (copiou algo com o cartão aberto): relê.
        if (t.now - checkT > 300) {
            checkT = t.now;
            const FILETIME now = ClipStamp(dir);
            if (CompareFileTime(&now, &stamp)) Reload();
        }
        // Como o painel do Windows: perdeu o foco, fecha.
        const bool active = GetForegroundWindow() == t.hwnd;
        if (active) wasActive = true;
        else if (wasActive && pasteId.empty()) ToolClose();
        if (search.changed) {
            search.changed = false;
            Filter();
            scroll.to = scroll.pos = 0;
        }
        search.r = {t.card.left + 16 * s, t.card.top + kSearchTop * s, t.card.right - 16 * s, t.card.top + (kSearchTop + 32) * s};
        DrawTextBox(search, false);
        const D2D1_RECT_F view = ListView();
        if (shown.empty()) {
            const D2D1_POINT_2F c{t.card.left + 42 * s, view.top + 34 * s};
            t.brush->SetColor(Rgba(0xFFFFFF, 0.08f));
            dc->FillEllipse({c, 20 * s, 20 * s}, t.brush.Get());
            Text(std::wstring(1, wchar_t(0xF0E3)), t.fGlyph.Get(), {c.x - 20 * s, c.y - 20 * s, c.x + 20 * s, c.y + 20 * s},
                 Rgba(0xFFFFFF, 0.8f));
            const bool none = items.empty();
            Text(none ? L"Nada copiado ainda" : L"Nada encontrado", t.fTitle.Get(),
                 {t.card.left + 76 * s, c.y - 20 * s, t.card.right - 20 * s, c.y}, Rgba(0xFFFFFF, 0.95f));
            Text(none ? L"Copie um texto, uma imagem ou arquivos." : L"Nenhum item tem \"" + search.text + L"\".",
                 t.fDetail.Get(), {t.card.left + 76 * s, c.y + 2 * s, t.card.right - 20 * s, c.y + 20 * s},
                 Rgba(0xFFFFFF, 0.62f));
            return;
        }
        scroll.view = view;
        scroll.SetContent(ContentH() * s);
        scroll.Update(dt);
        dc->PushAxisAlignedClip(view, D2D1_ANTIALIAS_MODE_ALIASED);
        for (size_t k = 0; k < shown.size(); k++) {
            const D2D1_RECT_F r = RowRect(k);
            if (r.bottom < view.top || r.top > view.bottom) continue;
            DrawRow(k, r);
        }
        dc->PopAxisAlignedClip();
        scroll.Draw();
    }

    int RowAt(POINT p) const {
        const D2D1_RECT_F view = ListView();
        if (!InRect(p, view)) return -1;
        for (size_t k = 0; k < shown.size(); k++)
            if (InRect(p, RowRect(k))) return int(k);
        return -1;
    }

    void Move(POINT p) override {
        if (scroll.dragging) {
            scroll.Drag(p);
            return;
        }
        if (search.selecting) BoxDrag(search, p);
        scroll.hot = scroll.OnBar(p);
        hot = scroll.hot ? -1 : RowAt(p);
        hotPin = hot >= 0 && InRect(p, PinRect(RowRect(size_t(hot)))) ? hot : -1;
    }
    void Leave() override { hot = hotPin = -1; }
    HCURSOR Cursor(POINT p) override {
        return InRect(p, search.r) ? LoadCursorW(nullptr, IDC_IBEAM) : nullptr;
    }

    void Down(POINT p) override {
        downOnList = false;
        if (InRect(p, search.r)) {
            BoxDown(search, p);
            return;
        }
        if (scroll.Down(p)) return;
        downOnList = RowAt(p) >= 0;
    }

    void Up(POINT p) override {
        search.selecting = false;
        if (scroll.dragging) {
            scroll.dragging = false;
            return;
        }
        const int k = RowAt(p);
        if (!downOnList || k < 0) return;
        sel = k;
        if (InRect(p, PinRect(RowRect(size_t(k))))) TogglePin();
        else Choose();
    }

    void Wheel(POINT, int delta) override { scroll.Wheel(delta, 120 * t.s); }

    void Char(wchar_t c) override {
        if (c >= 32 && c != 127 && GetKeyState(VK_CONTROL) >= 0) BoxInsert(search, std::wstring(1, c));
    }

    bool Key(WPARAM vk) override {
        const bool ctrl = GetKeyState(VK_CONTROL) < 0;
        const int n = int(shown.size());
        switch (vk) {
            case VK_UP:
            case VK_DOWN:
                if (n) {
                    sel = std::clamp(sel + (vk == VK_DOWN ? 1 : -1), 0, n - 1);
                    Reveal(sel);
                }
                return true;
            case VK_PRIOR:
            case VK_NEXT:
                if (n) {
                    sel = std::clamp(sel + (vk == VK_NEXT ? 5 : -5), 0, n - 1);
                    Reveal(sel);
                }
                return true;
            case VK_RETURN:
                Choose();
                return true;
            case VK_DELETE:
                Remove();
                return true;
            case VK_ESCAPE:
                if (!search.text.empty()) {
                    search.SetText(L"");
                    return true;
                }
                return false;
        }
        if (ctrl && vk == 'P') {
            TogglePin();
            return true;
        }
        if (ctrl && vk == 'Z') {
            Undo();
            return true;
        }
        return BoxKey(search, vk);
    }

    ClipItem* Selected() { return sel >= 0 && sel < int(shown.size()) ? &items[size_t(shown[size_t(sel)])] : nullptr; }

    void TogglePin() {
        ClipItem* it = Selected();
        if (!it) return;
        const std::wstring id = it->id;
        bool pinned = false;
        {
            ClipLock lock;
            bool ok = false;
            auto disk = ClipLoad(dir, &header, &ok);
            if (!ok) return;
            for (auto& d : disk)
                if (d.id == id) pinned = d.pinned = !d.pinned;
            ClipSave(dir, header, disk);
            items = std::move(disk);
        }
        stamp = ClipStamp(dir);
        Filter();
        for (size_t k = 0; k < shown.size(); k++)
            if (items[size_t(shown[k])].id == id) sel = int(k);
        Reveal(sel);
        Log(L"área de transferência: %ls %ls", pinned ? L"fixou" : L"soltou", id.c_str());
    }

    void Remove() {
        ClipItem* it = Selected();
        if (!it) return;
        const std::wstring id = it->id;
        {
            ClipLock lock;
            bool ok = false;
            auto disk = ClipLoad(dir, &header, &ok);
            if (!ok) return;
            for (size_t i = 0; i < disk.size(); i++) {
                if (disk[i].id != id) continue;
                const std::wstring ext = ClipExt(disk[i].kind);
                MoveFileExW((dir + id + ext).c_str(), (dir + id + L".del" + ext).c_str(), MOVEFILE_REPLACE_EXISTING);
                removed.push_back({disk[i], i});
                disk.erase(disk.begin() + std::ptrdiff_t(i));
                break;
            }
            ClipSave(dir, header, disk);
            items = std::move(disk);
        }
        stamp = ClipStamp(dir);
        const int keep = sel;
        Filter();
        sel = shown.empty() ? -1 : std::min(keep, int(shown.size()) - 1);
        Log(L"área de transferência: apagou %ls", id.c_str());
    }

    void Undo() {
        if (removed.empty()) return;
        Removed r = removed.back();
        const std::wstring ext = ClipExt(r.item.kind);
        {
            ClipLock lock;
            bool ok = false;
            auto disk = ClipLoad(dir, &header, &ok);
            if (!ok) return;
            removed.pop_back();
            MoveFileExW((dir + r.item.id + L".del" + ext).c_str(), (dir + r.item.id + ext).c_str(), MOVEFILE_REPLACE_EXISTING);
            disk.insert(disk.begin() + std::ptrdiff_t(std::min(r.at, disk.size())), r.item);
            ClipSave(dir, header, disk);
            items = std::move(disk);
        }
        stamp = ClipStamp(dir);
        Filter();
        for (size_t k = 0; k < shown.size(); k++)
            if (items[size_t(shown[k])].id == r.item.id) sel = int(k);
        Reveal(sel);
    }

    // Põe o item na área de transferência; a colagem vem depois que o cartão fecha (RunClip).
    void Choose() {
        ClipItem* it = Selected();
        if (!it || !pasteId.empty()) return;
        std::string data;
        if (!ClipRead(dir + it->id + ClipExt(it->kind), data)) {
            Log(L"área de transferência: %ls sumiu", it->id.c_str());
            return;
        }
        if (!ClipboardOpen(t.hwnd)) {  // Outro programa a segura: seguir em frente colaria o que já estava nela.
            Log(L"área de transferência: ocupada, nada foi colado");
            return;
        }
        EmptyClipboard();
        auto put = [](UINT format, const void* p, size_t n) {
            if (HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, std::max<size_t>(n, 1))) {
                if (n) memcpy(GlobalLock(h), p, n);
                GlobalUnlock(h);
                if (!SetClipboardData(format, h)) GlobalFree(h);
            }
        };
        bool ok = true;
        if (it->kind == L't') {
            const std::wstring w = ClipWide(data);
            put(CF_UNICODETEXT, w.c_str(), (w.size() + 1) * sizeof(wchar_t));
        } else if (it->kind == L'f') {
            std::wstring list;
            for (auto line : ClipSplit(ClipWide(data), L'\n')) {
                if (!line.empty() && line.back() == L'\r') line.pop_back();
                if (!line.empty()) list += line + L'\0';
            }
            list += L'\0';
            std::string drop(sizeof(DROPFILES), '\0');
            auto* df = reinterpret_cast<DROPFILES*>(drop.data());
            df->pFiles = sizeof(DROPFILES);
            df->fWide = TRUE;
            drop.append(reinterpret_cast<const char*>(list.data()), list.size() * sizeof(wchar_t));
            put(CF_HDROP, drop.data(), drop.size());
            const DWORD effect = DROPEFFECT_COPY;
            put(RegisterClipboardFormatW(CFSTR_PREFERREDDROPEFFECT), &effect, sizeof(effect));
        } else {
            // PNG (com transparência, para quem entende) e um DIB de 32 bits para os outros.
            put(RegisterClipboardFormatW(L"PNG"), data.data(), data.size());
            ok = false;
            ComPtr<IWICStream> stream;
            ComPtr<IWICBitmapDecoder> dec;
            ComPtr<IWICBitmapFrameDecode> frame;
            ComPtr<IWICFormatConverter> conv;
            UINT w = 0, h = 0;
            if (t.wic && SUCCEEDED(t.wic->CreateStream(&stream)) &&
                SUCCEEDED(stream->InitializeFromMemory(reinterpret_cast<BYTE*>(data.data()), DWORD(data.size()))) &&
                SUCCEEDED(t.wic->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnDemand, &dec)) &&
                SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w && h &&
                SUCCEEDED(t.wic->CreateFormatConverter(&conv)) &&
                SUCCEEDED(conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                           WICBitmapPaletteTypeCustom))) {
                const size_t stride = size_t(w) * 4;
                std::string dib(sizeof(BITMAPINFOHEADER) + stride * h, '\0');
                auto* bi = reinterpret_cast<BITMAPINFOHEADER*>(dib.data());
                bi->biSize = sizeof(BITMAPINFOHEADER);
                bi->biWidth = LONG(w);
                bi->biHeight = LONG(h);  // De baixo para cima, como o DIB pede.
                bi->biPlanes = 1;
                bi->biBitCount = 32;
                bi->biCompression = BI_RGB;
                bi->biSizeImage = DWORD(stride * h);
                std::vector<BYTE> px(stride * h);
                if (SUCCEEDED(conv->CopyPixels(nullptr, UINT(stride), UINT(px.size()), px.data()))) {
                    BYTE* out = reinterpret_cast<BYTE*>(dib.data()) + sizeof(BITMAPINFOHEADER);
                    for (UINT y = 0; y < h; y++) memcpy(out + stride * (h - 1 - y), px.data() + stride * y, stride);
                    put(CF_DIB, dib.data(), dib.size());
                    ok = true;
                }
            }
        }
        const std::wstring id = it->id;
        put(RegisterClipboardFormatW(L"LvClipboardOwn"), id.c_str(), (id.size() + 1) * sizeof(wchar_t));
        CloseClipboard();
        Log(L"área de transferência: escolheu %ls (%lc)%ls", id.c_str(), it->kind, ok ? L"" : L", só PNG");
        pasteId = id;
        ToolClose();
    }

    void Closing() override {
        {
            std::lock_guard l(thumbJob->m);
            thumbJob->stop = true;
        }
        thumbJob->cv.notify_all();
        // O que foi apagado e não voltou com Ctrl+Z.
        for (const auto& r : removed) DeleteFileW((dir + r.item.id + L".del" + ClipExt(r.item.kind)).c_str());
    }
};

// Cola na janela que estava em foco quando o Win+V foi apertado.
void ClipPasteInto(HWND target) {
    if (!target || !IsWindow(target)) return;
    SetForegroundWindow(target);
    for (int i = 0; i < 40 && GetForegroundWindow() != target; i++) Sleep(5);
    Sleep(20);
    INPUT in[4] = {};
    for (auto& i : in) i.type = INPUT_KEYBOARD;
    in[0].ki.wVk = VK_CONTROL;
    in[1].ki.wVk = 'V';
    in[2].ki.wVk = 'V';
    in[2].ki.dwFlags = KEYEVENTF_KEYUP;
    in[3].ki.wVk = VK_CONTROL;
    in[3].ki.dwFlags = KEYEVENTF_KEYUP;
    const UINT sent = SendInput(4, in, sizeof(INPUT));
    // Um app aberto como administrador não aceita teclas do Explorer: o item fica na área de transferência.
    wchar_t cls[64] = {};
    GetClassNameW(target, cls, 64);
    Log(L"área de transferência: Ctrl+V em %ls (%ls, %u teclas)", cls, GetForegroundWindow() == target ? L"na frente" : L"não veio para a frente", sent);
}

int RunClip(HINSTANCE inst, const std::vector<std::wstring>& files) {
    ClipUi ui;
    ui.dir = files[0];
    if (!ui.dir.empty() && ui.dir.back() != L'\\') ui.dir += L'\\';
    ui.Reload();
    ui.title = L"Área de transferência";
    ui.subtitle = L"Enter cola · Del apaga · Ctrl+P fixa";
    ui.width = 380;
    ui.maxHeight = 520;
    ui.popup = true;
    Log(L"área de transferência: %zu itens", ui.items.size());
    const HWND target = g_fgAtStart ? GetAncestor(g_fgAtStart, GA_ROOT) : nullptr;
    const int r = RunToolWindow(inst, ui);
    if (!ui.pasteId.empty()) ClipPasteInto(target);
    else if (target && IsWindow(target)) SetForegroundWindow(target);  // Fechou sem colar: o foco volta.
    return r;
}
