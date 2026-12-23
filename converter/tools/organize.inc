////////////////////////////////////////////////////////////////////////////////
// "Organizar pasta" (destino `organize`): os arquivos soltos de uma pasta (Downloads, a área de trabalho…)
// vão para subpastas por tipo: Imagens, Vídeos, Músicas, Documentos, Compactados, Instaladores. Só o
// primeiro nível; pastas, arquivos ocultos, downloads pela metade e o que foi mexido há segundos ficam.
// Move pelo IFileOperation do Explorer (Ctrl+Z na pasta desfaz); nome repetido vira "nome (2)".

struct OrgCategory {
    const wchar_t* folder;
    wchar_t glyph;
    const wchar_t* exts;  // " .a .b " (com espaços nas pontas).
};

const OrgCategory kOrgCategories[] = {
    {L"Imagens", 0xEB9F,
     L" .png .jpg .jpeg .jpe .jfif .gif .bmp .dib .tif .tiff .webp .heic .heif .avif .ico .svg .psd .raw .cr2 .cr3 "
     L".nef .arw .dng .jxl "},
    {L"Vídeos", 0xE714, L" .mp4 .m4v .mov .mkv .avi .wmv .webm .3gp .3g2 .ts .mts .m2ts .mpg .mpeg .flv "},
    {L"Músicas", 0xE8D6, L" .mp3 .wav .flac .m4a .aac .wma .ogg .opus .aif .aiff .mid .midi "},
    {L"Documentos", 0xE8A5,
     L" .pdf .doc .docx .docm .odt .rtf .txt .md .xls .xlsx .xlsm .ods .csv .ppt .pptx .odp .epub .pages .numbers "
     L".key "},
    {L"Compactados", 0xE7B8, L" .zip .7z .rar .tar .gz .tgz .bz2 .xz .cab .iso "},
    {L"Instaladores", 0xE896, L" .exe .msi .msix .msixbundle .appx .appxbundle "},
};
constexpr size_t kOrgCount = ARRAYSIZE(kOrgCategories);

struct OrgGroup {
    std::vector<std::wstring> files;
    ULONGLONG bytes = 0;
    bool on = true;
};

struct OrganizeUi : ToolUi {
    std::wstring folder;
    OrgGroup groups[kOrgCount];
    size_t others = 0;
    std::vector<int> shown;  // Categorias com arquivos.
    int hotRow = -1, hotBtn = 0;
    Button cancel, go;
    std::shared_ptr<FileOpJob> job;
    std::vector<std::wstring> made, created;  // As pastas que recebem arquivos; destas, as que nós criamos.
    static constexpr float kTop = 70, kRowH = 40;

    void Scan() {
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileExW((folder + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                    FIND_FIRST_EX_LARGE_FETCH);
        if (h == INVALID_HANDLE_VALUE) return;
        FILETIME nowFt;
        GetSystemTimeAsFileTime(&nowFt);
        const ULONGLONG now = (ULONGLONG(nowFt.dwHighDateTime) << 32) | nowFt.dwLowDateTime;
        do {
            if (fd.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) continue;
            const std::wstring ext = Lower(PathFindExtensionW(fd.cFileName));
            if (ext.empty() || ext == L".lnk" || ext == L".url" || ext == L".ini") {
                others++;
                continue;
            }
            // Ainda baixando (ou acabou de mudar).
            if (wcsstr(L" .crdownload .part .partial .download .tmp .opdownload .!ut ", (L" " + ext + L" ").c_str()))
                continue;
            const ULONGLONG mod = (ULONGLONG(fd.ftLastWriteTime.dwHighDateTime) << 32) | fd.ftLastWriteTime.dwLowDateTime;
            if (now > mod && now - mod < 5ULL * 10000000) continue;
            int found = -1;
            for (size_t c = 0; c < kOrgCount && found < 0; c++)
                if (wcsstr(kOrgCategories[c].exts, (L" " + ext + L" ").c_str())) found = int(c);
            if (found < 0) {
                others++;
                continue;
            }
            groups[found].files.push_back(folder + L"\\" + fd.cFileName);
            groups[found].bytes += (ULONGLONG(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;
        } while (FindNextFileW(h, &fd));
        FindClose(h);
        for (size_t c = 0; c < kOrgCount; c++)
            if (!groups[c].files.empty()) shown.push_back(int(c));
    }

    size_t Chosen() const {
        size_t n = 0;
        for (int c : shown) n += groups[c].on ? groups[c].files.size() : 0;
        return n;
    }

    float WantHeight() override {
        const float body = shown.empty() ? 76 : shown.size() * kRowH + 34;
        return kTop + body + 72;
    }

    void Layout() override {
        cancel.text = L"Cancelar";
        go.style = 1;
    }

    D2D1_RECT_F RowRect(size_t i) const {
        const float s = t.s, top = t.card.top + (kTop + i * kRowH) * s;
        return {t.card.left + 8 * s, top, t.card.right - 8 * s, top + kRowH * s};
    }

    void Draw(double) override {
        const float s = t.s;
        auto& dc = t.dc;
        if (job && job->done) {
            // Nada foi para lá (um arquivo em uso, cancelado): a pasta nova sai. RemoveDirectory só apaga uma vazia.
            for (const auto& dir : created)
                if (RemoveDirectoryW(dir.c_str())) std::erase(made, dir);
            if (job->ok) SelectInOpenWindows(made);
            job.reset();
            ToolClose();
        }
        if (shown.empty()) {
            const D2D1_POINT_2F c{t.card.left + 42 * s, t.card.top + (kTop + 30) * s};
            t.brush->SetColor(Rgba(0xFFFFFF, 0.08f));
            dc->FillEllipse({c, 20 * s, 20 * s}, t.brush.Get());
            Text(std::wstring(1, wchar_t(0xE8B7)), t.fGlyph.Get(), {c.x - 20 * s, c.y - 20 * s, c.x + 20 * s, c.y + 20 * s},
                 Rgba(0xFFFFFF, 0.8f));
            Text(L"Nada para organizar", t.fTitle.Get(), {t.card.left + 76 * s, c.y - 20 * s, t.card.right - 20 * s, c.y},
                 Rgba(0xFFFFFF, 0.95f));
            Text(L"Não há arquivos soltos de tipos conhecidos aqui.", t.fDetail.Get(),
                 {t.card.left + 76 * s, c.y + 2 * s, t.card.right - 20 * s, c.y + 20 * s}, Rgba(0xFFFFFF, 0.62f));
        }
        for (size_t i = 0; i < shown.size(); i++) {
            const OrgCategory& cat = kOrgCategories[shown[i]];
            const OrgGroup& g = groups[shown[i]];
            const D2D1_RECT_F r = RowRect(i);
            const bool hot = int(i) == hotRow && !job;
            if (hot) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.05f));
                dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
            }
            const float cy = (r.top + r.bottom) / 2;
            DrawCheck({r.left + 14 * s, cy - 8 * s, r.left + 30 * s, cy + 8 * s}, g.on, hot);
            Text(std::wstring(1, cat.glyph), t.fGlyph.Get(), {r.left + 40 * s, r.top, r.left + 72 * s, r.bottom},
                 Rgba(0xFFFFFF, g.on ? 0.85f : 0.35f));
            Text(cat.folder, t.fBody.Get(), {r.left + 80 * s, r.top, r.right - 150 * s, r.bottom},
                 Rgba(0xFFFFFF, g.on ? 0.95f : 0.45f));
            Text(Count(g.files.size(), L"arquivo", L"arquivos") + L" · " + SizeText(g.bytes), t.fHint.Get(),
                 {r.left + 150 * s, r.top, r.right - 14 * s, r.bottom}, Rgba(0xFFFFFF, g.on ? 0.6f : 0.3f));
        }
        if (!shown.empty()) {
            const float top = t.card.top + (kTop + shown.size() * kRowH + 6) * s;
            std::wstring stay = others ? Count(others, L"arquivo de outro tipo", L"arquivos de outros tipos") +
                                             L" e as pastas ficam onde estão"
                                       : L"As pastas ficam onde estão";
            Text(stay, t.fDetail.Get(), {t.card.left + 22 * s, top, t.card.right - 20 * s, top + 20 * s},
                 Rgba(0xFFFFFF, 0.5f));
        }
        const size_t n = Chosen();
        go.text = n ? L"Mover " + Count(n, L"arquivo", L"arquivos") : L"Organizar";
        go.enabled = n > 0 && !job;
        go.visible = !shown.empty();
        cancel.text = shown.empty() ? L"Fechar" : L"Cancelar";
        cancel.enabled = !job;
        LayoutFooter({&cancel, &go});
        DrawButton(cancel, hotBtn == 1);
        DrawButton(go, hotBtn == 2);
        if (job) {
            DrawSpinner({t.card.left + 28 * s, (go.r.top + go.r.bottom) / 2}, 7 * s);
            Text(L"Movendo…", t.fDetail.Get(), {t.card.left + 42 * s, go.r.top, cancel.r.left - 8 * s, go.r.bottom},
                 Rgba(0xFFFFFF, 0.7f));
        } else if (!shown.empty()) {
            Text(L"Ctrl+Z na pasta desfaz", t.fDetail.Get(), {t.card.left + 20 * s, go.r.top, cancel.r.left - 8 * s, go.r.bottom},
                 Rgba(0xFFFFFF, 0.42f));
        }
    }

    void Move(POINT p) override {
        hotRow = -1;
        hotBtn = cancel.Hit(p) ? 1 : go.Hit(p) ? 2 : 0;
        for (size_t i = 0; i < shown.size(); i++)
            if (InRect(p, RowRect(i))) hotRow = int(i);
    }
    void Leave() override {
        hotRow = -1;
        hotBtn = 0;
    }

    void Up(POINT p) override {
        if (job) return;
        if (cancel.Hit(p)) {
            ToolClose();
            return;
        }
        if (go.Hit(p)) {
            Start();
            return;
        }
        for (size_t i = 0; i < shown.size(); i++)
            if (InRect(p, RowRect(i))) groups[shown[i]].on = !groups[shown[i]].on;
    }

    bool Key(WPARAM vk) override {
        if (job) return vk == VK_ESCAPE;
        if (vk == VK_RETURN) {
            if (go.enabled && go.visible) Start();
            else ToolClose();
            return true;
        }
        return false;
    }

    void Start() {
        if (job || !Chosen()) return;
        struct MoveJob {
            std::wstring file, dest;
        };
        std::vector<MoveJob> moves;
        made.clear();
        created.clear();
        for (int c : shown) {
            if (!groups[c].on) continue;
            const std::wstring dest = folder + L"\\" + kOrgCategories[c].folder;
            const DWORD a = GetFileAttributesW(dest.c_str());
            if (a == INVALID_FILE_ATTRIBUTES) {
                if (CreateDirectoryW(dest.c_str(), nullptr)) created.push_back(dest);
            } else if (!(a & FILE_ATTRIBUTE_DIRECTORY)) continue;  // Um arquivo com esse nome: pula.
            made.push_back(dest);
            for (const auto& f : groups[c].files) moves.push_back({f, dest});
        }
        Log(L"organizar: %zu arquivos em %zu pastas (%ls)", moves.size(), made.size(), folder.c_str());
        job = RunFileOp(FOF_ALLOWUNDO | FOF_RENAMEONCOLLISION | FOF_NOCONFIRMMKDIR, [moves](IFileOperation* op) {
            std::vector<std::pair<std::wstring, ComPtr<IShellItem>>> dests;
            for (const auto& m : moves) {
                auto d = std::find_if(dests.begin(), dests.end(), [&](auto& x) { return x.first == m.dest; });
                if (d == dests.end()) {
                    dests.push_back({m.dest, ItemOf(m.dest)});
                    d = dests.end() - 1;
                }
                auto item = ItemOf(m.file);
                if (item && d->second) op->MoveItem(item.Get(), d->second.Get(), nullptr, nullptr);
            }
            return S_OK;
        });
    }
};

int RunOrganize(HINSTANCE inst, const std::vector<std::wstring>& files) {
    OrganizeUi ui;
    ui.folder = files[0];
    while (ui.folder.size() > 3 && ui.folder.back() == L'\\') ui.folder.pop_back();
    if (!(GetFileAttributesW(ui.folder.c_str()) & FILE_ATTRIBUTE_DIRECTORY)) ui.folder = DirOf(ui.folder);
    ui.Scan();
    ui.title = L"Organizar pasta";
    ui.subtitle = NameOf(ui.folder).empty() ? ui.folder : NameOf(ui.folder);
    ui.width = 460;
    ui.maxHeight = OrganizeUi::kTop + kOrgCount * OrganizeUi::kRowH + 34 + 72;
    Log(L"organizar: %ls", ui.folder.c_str());
    return RunToolWindow(inst, ui);
}
