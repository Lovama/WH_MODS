////////////////////////////////////////////////////////////////////////////////
// "Desligar" (destino `power`): o cartão que troca a caixa antiga "Desligar o Windows" (Alt+F4 na área de
// trabalho). O Context Menu (lv) intercepta o ExitWindowsDialog do shell32 e abre este cartão. Quatro botões
// grandes: Desligar, Reiniciar, Suspender, Bloquear. Setas escolhem, Enter faz, Esc fecha; o mouse é na hora.
// Sem o X e sem arrastar (`fixed`). A ação roda depois que o cartão fecha (o Suspender não volta com o cartão na tela).
// Com uma atualização esperando o reinício (a mesma chave que o Windows Update deixa), aparece a linha "Instalar
// a atualização" (marcada, como o "Atualizar e desligar" do Windows; A troca): Desligar e Reiniciar a instalam.
// LVCONVERT_POWER_DRY=1: só registra no log (testes: nunca desligar o PC de verdade).
// LVCONVERT_POWER_UPDATE=1: finge uma atualização esperando (só para testar a linha).

struct PowerAction {
    wchar_t glyph;
    const wchar_t* label;
};

const PowerAction kPowerActions[] = {
    {0xE7E8, L"Desligar"},
    {0xE777, L"Reiniciar"},
    {0xE708, L"Suspender"},
    {0xE72E, L"Bloquear"},
};
constexpr int kPowerCount = ARRAYSIZE(kPowerActions);

bool EnvIsOne(const wchar_t* name) {
    wchar_t v[8] = {};
    return GetEnvironmentVariableW(name, v, 8) && v[0] == L'1';
}

bool PowerUpdatePending() {
    if (EnvIsOne(L"LVCONVERT_POWER_UPDATE")) return true;
    HKEY key = nullptr;
    const bool waits = RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                                     L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\WindowsUpdate\\Auto Update\\RebootRequired",
                                     0, KEY_READ, &key) == ERROR_SUCCESS;
    if (key) RegCloseKey(key);
    return waits;
}

struct PowerUi : ToolUi {
    int focus = 0, hot = -1, chosen = -1;
    bool update = false, install = true;  // atualização esperando; instalar ao desligar/reiniciar
    static constexpr int kInstallRow = kPowerCount;  // `hot` da linha "Instalar a atualização"
    static constexpr float kTop = 64, kTileH = 96, kGap = 8, kPad = 20, kRowH = 32;

    float WantHeight() override { return kTop + kTileH + 44 + (update ? kRowH : 0); }

    D2D1_RECT_F InstallRect() const {
        const float s = t.s, top = t.card.top + (kTop + kTileH + 8) * s;
        return {t.card.left + kPad * s, top, t.card.right - kPad * s, top + (kRowH - 4) * s};
    }

    D2D1_RECT_F TileRect(int i) const {
        const float s = t.s, w = (width - 2 * kPad - (kPowerCount - 1) * kGap) / kPowerCount;
        const float left = t.card.left + (kPad + i * (w + kGap)) * s, top = t.card.top + kTop * s;
        return {left, top, left + w * s, top + kTileH * s};
    }

    void Draw(double) override {
        const float s = t.s;
        auto& dc = t.dc;
        for (int i = 0; i < kPowerCount; i++) {
            const D2D1_RECT_F r = TileRect(i);
            const bool isHot = i == hot, isFocus = i == focus;
            t.brush->SetColor(Rgba(0xFFFFFF, isHot ? 0.12f : 0.06f));
            dc->FillRoundedRectangle({r, 8 * s, 8 * s}, t.brush.Get());
            if (isFocus) {
                t.brush->SetColor(Rgba(t.accent, 1.0f));
                const float h = 1 * s;
                dc->DrawRoundedRectangle({{r.left + h, r.top + h, r.right - h, r.bottom - h}, 7 * s, 7 * s}, t.brush.Get(),
                                         2 * s);
            }
            const D2D1_POINT_2F c{(r.left + r.right) / 2, r.top + 38 * s};
            t.brush->SetColor(Rgba(i == 0 ? kDanger : t.accent, isFocus || isHot ? 0.95f : 0.75f));
            dc->FillEllipse({c, 20 * s, 20 * s}, t.brush.Get());
            Text(std::wstring(1, kPowerActions[i].glyph), t.fGlyph.Get(),
                 {c.x - 20 * s, c.y - 20 * s, c.x + 20 * s, c.y + 20 * s}, Rgba(0xFFFFFF, 1.0f));
            Text(kPowerActions[i].label, t.fBodyCenter.Get(), {r.left, r.top + 64 * s, r.right, r.bottom - 8 * s},
                 Rgba(0xFFFFFF, 0.95f));
        }
        if (update) {
            const D2D1_RECT_F r = InstallRect();
            const float cy = (r.top + r.bottom) / 2;
            if (hot == kInstallRow) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.06f));
                dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
            }
            DrawCheck({r.left + 8 * s, cy - 8 * s, r.left + 24 * s, cy + 8 * s}, install, hot == kInstallRow);
            Text(L"Instalar a atualização ao desligar ou reiniciar", t.fBody.Get(),
                 {r.left + 34 * s, r.top, r.right - 8 * s, r.bottom}, Rgba(0xFFFFFF, 0.95f));
        }
        const float top = t.card.top + (kTop + kTileH + 12 + (update ? kRowH : 0)) * s;
        Text(update ? L"Setas escolhem · Enter confirma · A atualização · Esc fecha"
                    : L"Setas escolhem · Enter confirma · Esc fecha",
             t.fDetail.Get(),
             {t.card.left + kPad * s, top, t.card.right - kPad * s, top + 20 * s}, Rgba(0xFFFFFF, 0.45f));
    }

    int HitTile(POINT p) const {
        for (int i = 0; i < kPowerCount; i++)
            if (InRect(p, TileRect(i))) return i;
        return -1;
    }
    int Hit(POINT p) const {
        if (update && InRect(p, InstallRect())) return kInstallRow;
        return HitTile(p);
    }
    void Move(POINT p) override { hot = Hit(p); }
    void Leave() override { hot = -1; }
    void Up(POINT p) override {
        const int i = Hit(p);
        if (i == kInstallRow) install = !install;
        else if (i >= 0) Choose(i);
    }
    bool Key(WPARAM vk) override {
        if (update && vk == L'A') {
            install = !install;
            return true;
        }
        if (vk == VK_LEFT || vk == VK_UP) {
            focus = (focus + kPowerCount - 1) % kPowerCount;
            return true;
        }
        if (vk == VK_RIGHT || vk == VK_DOWN || vk == VK_TAB) {
            focus = (focus + 1) % kPowerCount;
            return true;
        }
        if (vk >= L'1' && vk < L'1' + kPowerCount) {
            Choose(int(vk - L'1'));
            return true;
        }
        if (vk == VK_RETURN || vk == VK_SPACE) {
            Choose(focus);
            return true;
        }
        return false;
    }
    void Choose(int i) {
        if (chosen >= 0) return;
        chosen = i;
        focus = i;
        ToolClose();
    }
};

bool EnableShutdownPrivilege() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &token)) return false;
    TOKEN_PRIVILEGES tp{1};
    tp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
    const bool ok = LookupPrivilegeValueW(nullptr, SE_SHUTDOWN_NAME, &tp.Privileges[0].Luid) &&
                    AdjustTokenPrivileges(token, FALSE, &tp, 0, nullptr, nullptr) && GetLastError() == ERROR_SUCCESS;
    CloseHandle(token);
    return ok;
}

void DoPowerAction(int i, bool installUpdate) {
    installUpdate = installUpdate && i <= 1;
    const wchar_t* with = installUpdate ? L", instalando a atualização" : L"";
    if (EnvIsOne(L"LVCONVERT_POWER_DRY")) {
        Log(L"desligar: %ls%ls (teste, nada feito)", kPowerActions[i].label, with);
        return;
    }
    Log(L"desligar: %ls%ls", kPowerActions[i].label, with);
    const DWORD reason = SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_MINOR_OTHER | SHTDN_REASON_FLAG_PLANNED;
    if (installUpdate) {  // Como o "Atualizar e desligar/reiniciar" do Windows: instala antes (sem o híbrido).
        EnableShutdownPrivilege();
        const DWORD flags = SHUTDOWN_INSTALL_UPDATES | (i == 0 ? SHUTDOWN_POWEROFF : SHUTDOWN_RESTART);
        using InitiateFn = DWORD(WINAPI*)(LPWSTR, LPWSTR, DWORD, DWORD, DWORD);
        DWORD err = ERROR_PROC_NOT_FOUND;
        if (HMODULE adv = GetModuleHandleW(L"advapi32.dll"))
            if (auto initiate = reinterpret_cast<InitiateFn>(GetProcAddress(adv, "InitiateShutdownW")))
                err = initiate(nullptr, nullptr, 0, flags, reason);
        if (err == ERROR_SUCCESS) return;
        Log(L"desligar: InitiateShutdown %lu, sem instalar", err);
    }
    switch (i) {
        case 0:  // Como o Desligar do Windows: com a inicialização rápida (híbrido) quando ela existe.
            EnableShutdownPrivilege();
            if (!ExitWindowsEx(EWX_SHUTDOWN | EWX_POWEROFF | EWX_HYBRID_SHUTDOWN, reason))
                ExitWindowsEx(EWX_SHUTDOWN | EWX_POWEROFF, reason);
            break;
        case 1:
            EnableShutdownPrivilege();
            ExitWindowsEx(EWX_REBOOT, reason);
            break;
        case 2:
            if (HMODULE pp = LoadLibraryW(L"powrprof.dll")) {
                using SuspendFn = BOOLEAN(WINAPI*)(BOOLEAN, BOOLEAN, BOOLEAN);
                if (auto suspend = reinterpret_cast<SuspendFn>(GetProcAddress(pp, "SetSuspendState")))
                    suspend(FALSE, FALSE, FALSE);
                FreeLibrary(pp);
            }
            break;
        case 3:
            LockWorkStation();
            break;
    }
}

int RunPower(HINSTANCE inst) {
    PowerUi ui;
    ui.update = PowerUpdatePending();
    ui.title = L"Desligar";
    ui.subtitle = ui.update ? L"Há uma atualização esperando o reinício." : L"O que o computador deve fazer?";
    ui.width = 460;
    ui.maxHeight = ui.WantHeight();
    ui.popup = true;
    ui.fixed = true;  // Sem X e sem arrastar (o dono, 21/12): Esc fecha.
    const int r = RunToolWindow(inst, ui);
    if (ui.chosen >= 0) DoPowerAction(ui.chosen, ui.update && ui.install);
    return r;
}
