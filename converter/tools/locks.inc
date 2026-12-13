////////////////////////////////////////////////////////////////////////////////
// "Quem está usando?" (destino `locks`): os programas que seguram um arquivo ou uma pasta, pelo Restart
// Manager do Windows (o mesmo que os instaladores usam), atualizados sozinhos a cada 0,6 s. "Fechar" pede
// com educação (WM_CLOSE: o programa ainda pergunta se quer salvar); se em 4 s ele não fechou, o botão
// vira "Forçar". Explorer, serviços e processos do sistema não têm botão.

struct LockFound {
    DWORD pid = 0;
    FILETIME start{};
    std::wstring app, detail, exe;
    int type = 0;  // RM_APP_TYPE.
    ComPtr<IWICBitmap> icon;
};

struct LockShared {
    std::mutex m;
    std::vector<LockFound> found;
    std::atomic<int> generation{0};
    std::atomic<bool> stop{false}, ready{false};
    size_t files = 0;
    bool truncated = false, failed = false;
    HANDLE wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    ~LockShared() {
        if (wake) CloseHandle(wake);
    }
};

// Os arquivos de uma pasta (sem seguir atalhos de pasta), até `cap`.
void CollectFiles(const std::wstring& path, std::vector<std::wstring>& out, size_t cap, bool& truncated,
                  const std::atomic<bool>* stop = nullptr) {
    const DWORD a = GetFileAttributesW(path.c_str());
    if (a == INVALID_FILE_ATTRIBUTES) return;
    if (!(a & FILE_ATTRIBUTE_DIRECTORY)) {
        out.push_back(path);
        return;
    }
    std::vector<std::wstring> dirs{path};
    while (!dirs.empty()) {
        if (stop && *stop) return;
        const std::wstring dir = dirs.back();
        dirs.pop_back();
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                    FIND_FIRST_EX_LARGE_FETCH);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
            const std::wstring full = dir + L"\\" + fd.cFileName;
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) dirs.push_back(full);
            } else {
                out.push_back(full);
                if (out.size() >= cap) {
                    truncated = true;
                    FindClose(h);
                    return;
                }
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
}

std::wstring ProcessPath(DWORD pid) {
    std::wstring out;
    if (HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t buf[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(buf);
        if (QueryFullProcessImageNameW(p, 0, buf, &n)) out.assign(buf, n);
        CloseHandle(p);
    }
    return out;
}

void LockPoller(std::shared_ptr<LockShared> sh, std::vector<std::wstring> inputs, int iconPx) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        ComPtr<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
        std::vector<std::wstring> files;
        bool truncated = false;
        for (const auto& p : inputs) {
            CollectFiles(p, files, 5000, truncated, &sh->stop);
            if (truncated) break;
        }
        {
            std::lock_guard l(sh->m);
            sh->files = files.size();
            sh->truncated = truncated;
        }
        DWORD session = 0;
        WCHAR key[CCH_RM_SESSION_KEY + 1] = {};
        if (RmStartSession(&session, 0, key) != ERROR_SUCCESS) {
            std::lock_guard l(sh->m);
            sh->failed = true;
            sh->ready = true;
        } else {
            std::vector<LPCWSTR> ptrs;
            for (const auto& f : files) ptrs.push_back(f.c_str());
            for (size_t i = 0; i < ptrs.size(); i += 1000)
                RmRegisterResources(session, UINT(std::min<size_t>(1000, ptrs.size() - i)), ptrs.data() + i, 0, nullptr,
                                    0, nullptr);
            std::vector<std::pair<std::wstring, ComPtr<IWICBitmap>>> icons;  // Por programa.
            while (!sh->stop) {
                UINT needed = 0, count = 0;
                DWORD reasons = 0;
                std::vector<RM_PROCESS_INFO> info;
                DWORD r = RmGetList(session, &needed, &count, nullptr, &reasons);
                if (r == ERROR_MORE_DATA) {
                    info.resize(needed + 4);
                    count = UINT(info.size());
                    r = RmGetList(session, &needed, &count, info.data(), &reasons);
                    info.resize(r == ERROR_SUCCESS ? count : 0);
                }
                std::vector<LockFound> found;
                for (const auto& pi : info) {
                    LockFound f;
                    f.pid = pi.Process.dwProcessId;
                    f.start = pi.Process.ProcessStartTime;
                    f.app = pi.strAppName;
                    f.type = pi.ApplicationType;
                    f.exe = ProcessPath(f.pid);
                    if (f.app.empty()) f.app = f.exe.empty() ? L"Processo " + std::to_wstring(f.pid) : NameOf(f.exe);
                    switch (f.type) {
                        case RmService: f.detail = std::wstring(L"Serviço do Windows · ") + pi.strServiceShortName; break;
                        case RmExplorer: f.detail = L"Uma pasta aberta ou o painel de visualização (Alt+P)"; break;
                        case RmCritical: f.detail = L"Processo do sistema"; break;
                        default:
                            f.detail = (f.exe.empty() ? std::wstring(L"Processo") : NameOf(f.exe)) + L" · PID " +
                                       std::to_wstring(f.pid);
                    }
                    if (!f.exe.empty()) {
                        auto it = std::find_if(icons.begin(), icons.end(), [&](auto& x) { return x.first == f.exe; });
                        if (it == icons.end()) {
                            icons.push_back({f.exe, ShellImage(wic.Get(), f.exe, iconPx, SIIGBF_ICONONLY)});
                            it = icons.end() - 1;
                        }
                        f.icon = it->second;
                    }
                    found.push_back(std::move(f));
                }
                {
                    std::lock_guard l(sh->m);
                    sh->found = std::move(found);
                }
                sh->generation++;
                sh->ready = true;
                WaitForSingleObject(sh->wake, 600);
            }
            RmEndSession(session);
        }
    }
    CoUninitialize();
}

struct LockRow {
    LockFound f;
    ComPtr<ID2D1Bitmap1> icon;
    double inT0 = 0, outT0 = -1, closeT0 = 0;
    int state = 0;  // 0 nada, 1 fechando, 2 pode forçar, 3 sem permissão.
    Button btn;
    bool Closable() const {
        return f.type != RmService && f.type != RmExplorer && f.type != RmCritical && f.pid != GetCurrentProcessId();
    }
};

int CloseWindowsOf(DWORD pid) {
    struct Ctx {
        DWORD pid;
        int n;
    } c{pid, 0};
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            auto* c = reinterpret_cast<Ctx*>(l);
            DWORD p = 0;
            GetWindowThreadProcessId(h, &p);
            if (p == c->pid && IsWindowVisible(h) && !GetWindow(h, GW_OWNER)) {
                PostMessageW(h, WM_CLOSE, 0, 0);
                c->n++;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&c));
    return c.n;
}

struct LocksUi : ToolUi {
    std::shared_ptr<LockShared> sh = std::make_shared<LockShared>();
    std::vector<std::wstring> inputs;
    std::vector<LockRow> rows;
    int seen = -1, hotRow = -1;
    Scroller sc;
    Button all, ok;
    int hotBtn = 0;  // 1 todos, 2 pronto.
    static constexpr float kRowH = 52, kTop = 68, kMaxRows = 6;

    size_t Live() const {
        return size_t(std::count_if(rows.begin(), rows.end(), [](const LockRow& r) { return r.outT0 < 0; }));
    }
    float BodyH() const {
        if (!sh->ready) return 56;
        if (rows.empty()) return 96;
        return std::min<float>(float(rows.size()), kMaxRows) * kRowH;
    }
    float WantHeight() override { return kTop + BodyH() + 12 + 72; }

    void Layout() override {
        all.text = L"Fechar todos";
        ok.text = L"Pronto";
        ok.style = 1;
    }

    void Opened() override {
        const int px = int(std::lround(32 * t.s));
        auto shared = sh;
        auto list = inputs;
        Detached([shared, list, px] { LockPoller(shared, list, px); });
    }

    void Closing() override {
        sh->stop = true;
        SetEvent(sh->wake);
    }

    void Sync() {
        if (sh->generation == seen) return;
        seen = sh->generation;
        std::vector<LockFound> found;
        {
            std::lock_guard l(sh->m);
            found = sh->found;
            if (sh->truncated) subtitle = DisplayTarget() + L" · os primeiros " + Thousands(sh->files) + L" arquivos";
        }
        auto same = [](const LockFound& a, const LockFound& b) {
            return a.pid == b.pid && CompareFileTime(&a.start, &b.start) == 0;
        };
        for (auto& r : rows)
            if (r.outT0 < 0 && std::none_of(found.begin(), found.end(), [&](auto& f) { return same(f, r.f); }))
                r.outT0 = t.now;
        for (auto& f : found) {
            auto it = std::find_if(rows.begin(), rows.end(), [&](auto& r) { return same(r.f, f); });
            if (it != rows.end()) {
                it->f.app = f.app;
                if (it->outT0 >= 0) it->outT0 = -1, it->inT0 = t.now;  // Voltou.
                continue;
            }
            LockRow r;
            r.f = f;
            r.icon = ToD2D(f.icon.Get());
            r.inT0 = t.now;
            r.btn.text = L"Fechar";
            rows.push_back(std::move(r));
        }
    }

    std::wstring DisplayTarget() const {
        if (inputs.size() != 1) return Count(inputs.size(), L"item", L"itens");
        return NameOf(inputs[0]);
    }

    D2D1_RECT_F RowRect(size_t i) const {
        const float s = t.s, top = t.card.top + kTop * s + i * kRowH * s - sc.pos;
        return {t.card.left + 8 * s, top, t.card.right - 8 * s, top + kRowH * s};
    }

    void Draw(double dt) override {
        Sync();
        const float s = t.s;
        auto& dc = t.dc;
        // Linhas que sumiram somem com um fade e saem da lista.
        rows.erase(std::remove_if(rows.begin(), rows.end(),
                                  [](const LockRow& r) { return r.outT0 >= 0 && t.now - r.outT0 > kRowFadeMs; }),
                   rows.end());
        // Quem fechou de vez some; quem não fechou em 4 s pode ser forçado.
        for (auto& r : rows)
            if (r.state == 1 && t.now - r.closeT0 > 4000) r.state = 2;
        sc.view = {t.card.left, t.card.top + kTop * s, t.card.right - 8 * s, t.card.top + (kTop + BodyH()) * s};
        sc.SetContent(rows.size() * kRowH * s);
        sc.Update(dt);
        const D2D1_RECT_F body{t.card.left, sc.view.top, t.card.right, sc.view.bottom};
        if (!sh->ready) {
            DrawSpinner({t.card.left + 36 * s, body.top + 26 * s}, 9 * s);
            Text(L"Procurando…", t.fBody.Get(), {t.card.left + 60 * s, body.top + 8 * s, t.card.right - 20 * s, body.top + 44 * s},
                 Rgba(0xFFFFFF, 0.8f));
        } else if (rows.empty()) {
            const bool failed = sh->failed;
            const D2D1_POINT_2F c{t.card.left + 42 * s, body.top + 44 * s};
            t.brush->SetColor(Rgba(failed ? kDanger : 0x6CCB5F, 0.16f));
            dc->FillEllipse({c, 20 * s, 20 * s}, t.brush.Get());
            Text(std::wstring(1, wchar_t(failed ? 0xE783 : 0xE73E)), t.fGlyph.Get(),
                 {c.x - 20 * s, c.y - 20 * s, c.x + 20 * s, c.y + 20 * s}, Rgba(failed ? kDanger : 0x6CCB5F));
            Text(failed ? L"O Windows não respondeu" : L"Nenhum programa está usando", t.fTitle.Get(),
                 {t.card.left + 76 * s, body.top + 24 * s, t.card.right - 20 * s, body.top + 44 * s}, Rgba(0xFFFFFF, 0.95f));
            Text(failed ? L"Tente de novo em instantes." : L"Já dá para apagar, mover ou renomear.", t.fDetail.Get(),
                 {t.card.left + 76 * s, body.top + 46 * s, t.card.right - 20 * s, body.top + 64 * s}, Rgba(0xFFFFFF, 0.62f));
        } else {
            dc->PushAxisAlignedClip(body, D2D1_ANTIALIAS_MODE_ALIASED);
            for (size_t i = 0; i < rows.size(); i++) {
                LockRow& r = rows[i];
                const D2D1_RECT_F rr = RowRect(i);
                if (rr.bottom < body.top || rr.top > body.bottom) continue;
                const float a = Phase(r.inT0, kRowFadeMs) * (r.outT0 >= 0 ? 1 - Phase(r.outT0, kRowFadeMs) : 1);
                dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                     D2D1::IdentityMatrix(), a),
                              nullptr);
                if (int(i) == hotRow) {
                    t.brush->SetColor(Rgba(0xFFFFFF, 0.05f));
                    dc->FillRoundedRectangle({rr, 6 * s, 6 * s}, t.brush.Get());
                }
                const float cy = (rr.top + rr.bottom) / 2;
                const D2D1_RECT_F ic{rr.left + 12 * s, cy - 16 * s, rr.left + 44 * s, cy + 16 * s};
                if (r.icon) {
                    dc->DrawBitmap(r.icon.Get(), ic, 1.0f, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
                } else {
                    Text(std::wstring(1, wchar_t(0xE7C4)), t.fGlyph.Get(), ic, Rgba(0xFFFFFF, 0.7f));
                }
                const float textRight = rr.right - 128 * s;
                Text(r.f.app, t.fBody.Get(), {rr.left + 56 * s, rr.top + 7 * s, textRight, cy + 1 * s}, Rgba(0xFFFFFF, 0.95f));
                Text(r.f.detail, t.fDetail.Get(), {rr.left + 56 * s, cy + 1 * s, textRight, rr.bottom - 7 * s},
                     Rgba(0xFFFFFF, 0.55f));
                r.btn.r = {rr.right - 112 * s, cy - 15 * s, rr.right - 12 * s, cy + 15 * s};
                r.btn.visible = r.Closable() && (r.state == 0 || r.state == 2);
                r.btn.style = r.state == 2 ? 2 : 0;
                r.btn.text = r.state == 2 ? L"Forçar" : L"Fechar";
                if (r.btn.visible) {
                    DrawButton(r.btn, int(i) == hotRow && hotBtn == 10);
                } else if (r.state == 1) {
                    DrawSpinner({rr.right - 100 * s, cy}, 7 * s);
                    Text(L"Fechando…", t.fDetail.Get(), {rr.right - 88 * s, rr.top, rr.right - 12 * s, rr.bottom},
                         Rgba(0xFFFFFF, 0.7f));
                } else if (r.state == 3) {
                    Text(L"Precisa de admin", t.fDetail.Get(), {rr.right - 120 * s, rr.top, rr.right - 12 * s, rr.bottom},
                         Rgba(0xFFFFFF, 0.55f));
                }
                dc->PopLayer();
            }
            dc->PopAxisAlignedClip();
            sc.Draw();
        }
        size_t closable = 0;
        for (auto& r : rows) closable += r.outT0 < 0 && r.Closable() && r.state == 0;
        all.visible = closable >= 2;
        LayoutFooter({&all, &ok});
        DrawButton(all, hotBtn == 1);
        DrawButton(ok, hotBtn == 2);
        if (!rows.empty())
            Text(L"Atualiza sozinho", t.fDetail.Get(),
                 {t.card.left + 20 * s, ok.r.top, all.visible ? all.r.left - 8 * s : ok.r.left - 8 * s, ok.r.bottom},
                 Rgba(0xFFFFFF, 0.42f));
    }

    void Move(POINT p) override {
        hotRow = -1;
        hotBtn = 0;
        sc.hot = sc.OnBar(p);
        if (sc.dragging) {
            sc.Drag(p);
            return;
        }
        if (all.Hit(p)) hotBtn = 1;
        else if (ok.Hit(p)) hotBtn = 2;
        else if (InRect(p, sc.view))
            for (size_t i = 0; i < rows.size(); i++)
                if (InRect(p, RowRect(i))) {
                    hotRow = int(i);
                    if (rows[i].btn.Hit(p)) hotBtn = 10;
                }
    }
    void Leave() override {
        hotRow = -1;
        hotBtn = 0;
        sc.hot = false;
    }
    void Down(POINT p) override { sc.Down(p); }

    void CloseRow(LockRow& r, bool force) {
        if (force || r.state == 2) {
            HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, r.f.pid);
            if (!h || !TerminateProcess(h, 1)) r.state = 3;
            else r.state = 1, r.closeT0 = t.now;
            if (h) CloseHandle(h);
        } else if (CloseWindowsOf(r.f.pid) > 0) {
            r.state = 1;
            r.closeT0 = t.now;
        } else {
            r.state = 2;  // Sem janela: só forçando.
        }
        SetEvent(sh->wake);
    }

    void Up(POINT p) override {
        if (sc.dragging) {
            sc.dragging = false;
            return;
        }
        if (ok.Hit(p)) {
            ToolClose();
            return;
        }
        if (all.Hit(p)) {
            for (auto& r : rows)
                if (r.outT0 < 0 && r.Closable() && r.state == 0) CloseRow(r, false);
            return;
        }
        if (!InRect(p, sc.view)) return;
        for (auto& r : rows)
            if (r.outT0 < 0 && r.btn.Hit(p)) CloseRow(r, false);
    }

    void Wheel(POINT, int delta) override { sc.Wheel(delta, 3 * kRowH * t.s); }

    bool Key(WPARAM vk) override {
        if (vk == VK_RETURN) {
            ToolClose();
            return true;
        }
        return false;
    }
};

int RunLocks(HINSTANCE inst, const std::vector<std::wstring>& files) {
    LocksUi ui;
    ui.inputs = files;
    ui.title = L"Quem está usando";
    ui.subtitle = ui.DisplayTarget();
    ui.width = 480;
    ui.maxHeight = LocksUi::kTop + LocksUi::kMaxRows * LocksUi::kRowH + 12 + 72;
    Log(L"quem usa: %ls", ui.subtitle.c_str());
    return RunToolWindow(inst, ui);
}
