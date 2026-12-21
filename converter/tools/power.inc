////////////////////////////////////////////////////////////////////////////////
// "Desligar" (destino `power`): o cartão que troca a caixa antiga "Desligar o Windows" (Alt+F4 na área de
// trabalho). O Context Menu (lv) intercepta o ExitWindowsDialog do shell32 e abre este cartão. Quatro botões
// grandes: Desligar, Reiniciar, Suspender, Bloquear. Setas escolhem, Enter faz, Esc fecha; o mouse é na hora.
// A ação roda depois que o cartão fecha (o Suspender não volta com o cartão na tela).
// LVCONVERT_POWER_DRY=1: só registra no log (testes: nunca desligar o PC de verdade).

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

struct PowerUi : ToolUi {
    int focus = 0, hot = -1, chosen = -1;
    static constexpr float kTop = 64, kTileH = 96, kGap = 8, kPad = 20;

    float WantHeight() override { return kTop + kTileH + 44; }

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
        const float top = t.card.top + (kTop + kTileH + 12) * s;
        Text(L"Setas escolhem · Enter confirma · Esc fecha", t.fDetail.Get(),
             {t.card.left + kPad * s, top, t.card.right - kPad * s, top + 20 * s}, Rgba(0xFFFFFF, 0.45f));
    }

    int HitTile(POINT p) const {
        for (int i = 0; i < kPowerCount; i++)
            if (InRect(p, TileRect(i))) return i;
        return -1;
    }
    void Move(POINT p) override { hot = HitTile(p); }
    void Leave() override { hot = -1; }
    void Up(POINT p) override {
        const int i = HitTile(p);
        if (i >= 0) Choose(i);
    }
    bool Key(WPARAM vk) override {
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

void DoPowerAction(int i) {
    wchar_t dry[8] = {};
    if (GetEnvironmentVariableW(L"LVCONVERT_POWER_DRY", dry, 8) && dry[0] == L'1') {
        Log(L"desligar: %ls (teste, nada feito)", kPowerActions[i].label);
        return;
    }
    Log(L"desligar: %ls", kPowerActions[i].label);
    const DWORD reason = SHTDN_REASON_MAJOR_OTHER | SHTDN_REASON_MINOR_OTHER | SHTDN_REASON_FLAG_PLANNED;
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
    ui.title = L"Desligar";
    ui.subtitle = L"O que o computador deve fazer?";
    ui.width = 460;
    ui.maxHeight = ui.WantHeight();
    ui.popup = true;
    const int r = RunToolWindow(inst, ui);
    if (ui.chosen >= 0) DoPowerAction(ui.chosen);
    return r;
}
