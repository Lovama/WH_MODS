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

void DoPowerAction(int i, bool installUpdate);
bool PowerDry() {
    wchar_t v[8] = {};
    return GetEnvironmentVariableW(L"LVCONVERT_POWER_DRY", v, 8) && v[0] == L'1';
}

// 21/12 (o dono: "quando eu apertar o botão, a tela inteira aplicar um efeito; escolha qual para cada botão"). A
// janela do cartão cobre o monitor e já tem a captura ao vivo da tela: o efeito é desenhado nela, pela GPU, depois
// da escolha, e a ação vem no fim dele.
//   Desligar:  a tela desfoca e escurece até o preto em 600 ms, encolhendo de 100% para 98% (um monitor apagando).
//   Reiniciar: durante o anel, desfoque e escurecer até 85% atrás do cartão; depois o preto em 200 ms.
//   Suspender: o escuro fecha das bordas para o centro em 450 ms ("pegar no sono").
//   Bloquear:  vidro fosco rápido (250 ms) que emenda na tela de bloqueio.
// Depois da ação: Desligar/Reiniciar seguram o preto 2,5 s (o Windows assume em outra área de trabalho) e, se nada
// aconteceu (um app segurou o desligamento), o efeito some em 300 ms e o cartão fecha. Suspender e Bloquear somem
// em 300 ms depois da volta (escondido pela tela de bloqueio). Nada clareia: só desfoque e preto.
enum class PowerFx { None, Shutdown, Restart, Sleep, Lock };

struct PowerUi : ToolUi {
    int focus = 0, hot = -1, pressed = -1, chosen = -1;
    bool update = false, install = true;  // atualização esperando; instalar ao desligar/reiniciar
    // 21/12 (o dono: "o que acontece quando aperto para desligar, animações"): Desligar e Reiniciar não agem na
    // hora; um anel na cor de destaque se fecha em volta do ícone em kCommitMs, os outros botões apagam e o Esc
    // cancela. Suspender e Bloquear agem na hora (o cartão some e a ação vem).
    int committing = -1;
    double commitT0 = 0, cancelT0 = -1e9;
    PowerFx fx = PowerFx::None;
    double fxT0 = 0, holdUntil = -1, outT0 = -1, underFrom = 0;
    bool executed = false;
    ComPtr<ID2D1Effect> blurFx;
    static constexpr double kOutMs = 300;
    static constexpr double kCommitMs = 1100, kDimMs = 220;
    static constexpr int kInstallRow = kPowerCount;  // `hot` da linha "Instalar a atualização"
    static constexpr float kTop = 72, kTileH = 108, kGap = 10, kPad = 20, kRowH = 32;

    float WantHeight() override { return kTop + kTileH + 46 + (update ? kRowH : 0); }

    D2D1_RECT_F TileRect(int i) const {
        const float s = t.s, w = (width - 2 * kPad - (kPowerCount - 1) * kGap) / kPowerCount;
        const float left = t.card.left + (kPad + i * (w + kGap)) * s, top = t.card.top + kTop * s;
        return {left, top, left + w * s, top + kTileH * s};
    }
    D2D1_RECT_F InstallRect() const {
        const float s = t.s, top = t.card.top + (kTop + kTileH + 8) * s;
        return {t.card.left + kPad * s, top, t.card.right - kPad * s, top + (kRowH - 4) * s};
    }
    // 0 → 1: quanto o pedido de Desligar/Reiniciar já andou (as outras coisas apagam junto).
    float Dim() const {
        if (committing >= 0) return float(EaseInOut((t.now - commitT0) / kDimMs));
        return float(1 - EaseInOut((t.now - cancelT0) / kDimMs));
    }

    void Draw(double) override {
        const float s = t.s, dim = Dim();
        auto& dc = t.dc;
        if (committing >= 0 && t.now - commitT0 >= kCommitMs) Choose(committing);
        for (int i = 0; i < kPowerCount; i++) {
            const D2D1_RECT_F r = TileRect(i);
            const bool isFocus = i == focus, live = committing < 0;
            const bool isHot = live && i == hot, isPressed = live && i == pressed;
            const float fade = i == committing || (committing < 0 && cancelT0 < 0) ? 1.0f : 1.0f - 0.7f * dim;
            const float radius = 12 * s;
            t.brush->SetColor(Rgba(0xFFFFFF, (isPressed ? 0.12f : isHot ? 0.085f : 0.045f) * fade));
            dc->FillRoundedRectangle({r, radius, radius}, t.brush.Get());
            if (isFocus) {
                t.brush->SetColor(Rgba(t.accent, 0.9f * fade));
                const float h = 0.75f * s;
                dc->DrawRoundedRectangle({{r.left + h, r.top + h, r.right - h, r.bottom - h}, radius - h, radius - h},
                                         t.brush.Get(), 1.5f * s);
            } else {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.06f * fade));
                dc->DrawRoundedRectangle({{r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f}, radius, radius},
                                         t.brush.Get(), 1.0f);
            }
            const D2D1_POINT_2F c{(r.left + r.right) / 2, r.top + 42 * s};
            if (i == 0) t.brush->SetColor(Rgba(t.accent, (isFocus || isHot ? 1.0f : 0.88f) * fade));
            else t.brush->SetColor(Rgba(0xFFFFFF, (isFocus || isHot ? 0.16f : 0.10f) * fade));
            dc->FillEllipse({c, 22 * s, 22 * s}, t.brush.Get());
            if (i == committing) {
                const float k = float(EaseInOut((t.now - commitT0) / kCommitMs));
                // O roxo do tema é escuro (#5E0074) e some no vidro: o anel usa ele clareado 40% para o branco.
                D2D1_COLOR_F ring = Rgba(t.accent);
                ring.r += (1 - ring.r) * 0.4f, ring.g += (1 - ring.g) * 0.4f, ring.b += (1 - ring.b) * 0.4f;
                DrawRing(c, 28 * s, 2.5f * s, -90, 360 * k, ring, 1.0f);
            }
            Text(std::wstring(1, kPowerActions[i].glyph), t.fGlyph.Get(),
                 {c.x - 22 * s, c.y - 22 * s, c.x + 22 * s, c.y + 22 * s}, Rgba(0xFFFFFF, 0.97f * fade));
            Text(kPowerActions[i].label, t.fBodyCenter.Get(), {r.left, r.top + 74 * s, r.right, r.bottom - 10 * s},
                 Rgba(0xFFFFFF, (isFocus || isHot ? 0.97f : 0.82f) * fade));
        }
        if (update) {
            const D2D1_RECT_F r = InstallRect();
            const float cy = (r.top + r.bottom) / 2, fade = 1.0f - 0.7f * (cancelT0 < 0 && committing < 0 ? 0 : dim);
            if (hot == kInstallRow && committing < 0) {
                t.brush->SetColor(Rgba(0xFFFFFF, 0.06f));
                dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
            }
            DrawCheck({r.left + 8 * s, cy - 8 * s, r.left + 24 * s, cy + 8 * s}, install, hot == kInstallRow, fade);
            Text(L"Instalar a atualização ao desligar ou reiniciar", t.fBody.Get(),
                 {r.left + 34 * s, r.top, r.right - 8 * s, r.bottom}, Rgba(0xFFFFFF, 0.95f * fade));
        }
        const float top = t.card.top + (kTop + kTileH + 14 + (update ? kRowH : 0)) * s;
        const wchar_t* hint = committing >= 0 ? L"Enter faz agora · Esc cancela"
                              : update        ? L"Setas escolhem · Enter confirma · A atualização · Esc fecha"
                                              : L"Setas escolhem · Enter confirma · Esc fecha";
        Text(hint, t.fDetail.Get(), {t.card.left + kPad * s, top, t.card.right - kPad * s, top + 20 * s},
             Rgba(0xFFFFFF, 0.45f));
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
    void Leave() override { hot = pressed = -1; }
    void Down(POINT p) override {
        const int i = Hit(p);
        pressed = i >= 0 && i < kPowerCount ? i : -1;
    }
    void Up(POINT p) override {
        pressed = -1;
        if (committing >= 0 || fx != PowerFx::None) return;
        const int i = Hit(p);
        if (i == kInstallRow) install = !install;
        else if (i >= 0) Ask(i);
    }
    bool Key(WPARAM vk) override {
        if (fx != PowerFx::None) return true;  // O efeito já começou: nada volta atrás.
        if (committing >= 0) {
            if (vk == VK_ESCAPE) Cancel();
            else if (vk == VK_RETURN || vk == VK_SPACE) Choose(committing);
            return true;  // Durante o anel, só Esc e Enter.
        }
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
            Ask(int(vk - L'1'));
            return true;
        }
        if (vk == VK_RETURN || vk == VK_SPACE) {
            Ask(focus);
            return true;
        }
        return false;
    }
    void Ask(int i) {
        focus = i;
        if (i >= 2) {  // Suspender, Bloquear: na hora.
            Choose(i);
            return;
        }
        committing = i;
        commitT0 = t.now;
        const bool inst = update && install;
        subtitle = i == 0 ? (inst ? L"Instalando a atualização e desligando…" : L"Desligando…")
                          : (inst ? L"Instalando a atualização e reiniciando…" : L"Reiniciando…");
    }
    void Cancel() {
        underFrom = Under();
        committing = -1;
        cancelT0 = t.now;
        subtitle = update ? L"Há uma atualização esperando o reinício." : L"O que o computador deve fazer?";
    }
    void Choose(int i) {
        if (chosen >= 0) return;
        chosen = i;
        focus = i;
        underFrom = Under();
        committing = -1;
        fx = i == 0 ? PowerFx::Shutdown : i == 1 ? PowerFx::Restart : i == 2 ? PowerFx::Sleep : PowerFx::Lock;
        fxT0 = t.now;
    }

    double FxMs() const {
        return fx == PowerFx::Shutdown ? 600 : fx == PowerFx::Restart ? 200 : fx == PowerFx::Sleep ? 450 : 250;
    }
    // Reiniciar: o escuro atrás do cartão enquanto o anel anda (e volta se o Esc cancela).
    float Under() const {
        if (committing == 1) return 0.85f * float(EaseInOut((t.now - commitT0) / kCommitMs));
        if (fx == PowerFx::Restart) return underFrom;
        return underFrom * float(1 - EaseInOut((t.now - cancelT0) / kDimMs));
    }

    void DrawBlur(float alpha, float scale) {
        if (alpha <= 0.003f || !t.capValid || !t.lastBmp) return;
        if (!blurFx && SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1GaussianBlur, &blurFx))) {
            blurFx->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, static_cast<UINT32>(1) /* balanced */);
            blurFx->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, static_cast<UINT32>(D2D1_BORDER_MODE_HARD));
        }
        if (!blurFx) return;
        blurFx->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, 18.0f * t.s);
        blurFx->SetInput(0, t.lastBmp.Get());
        const D2D1_POINT_2F mid{t.winW / 2.0f, t.winH / 2.0f};
        t.dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale, mid) * t.base);
        t.dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_ALIASED,
                                               D2D1::IdentityMatrix(), alpha),
                        nullptr);
        t.dc->DrawImage(blurFx.Get());
        t.dc->PopLayer();
        t.dc->SetTransform(t.base);
        blurFx->SetInput(0, nullptr);
    }
    void FillBlack(float alpha) {
        if (alpha <= 0.003f) return;
        t.brush->SetColor(D2D1::ColorF(0, 0, 0, std::min(alpha, 1.0f)));
        t.dc->FillRectangle({0, 0, float(t.winW), float(t.winH)}, t.brush.Get());
    }

    // Atrás do cartão: o Reiniciar enquanto o anel anda.
    void Backdrop() {
        const float u = Under();
        if (u <= 0.003f || fx != PowerFx::None) return;
        DrawBlur(u / 0.85f, 1.0f);
        FillBlack(u);
    }

    // Por cima de tudo (cobre o cartão): o efeito escolhido, a ação no fim, a saída de segurança.
    void Overlay() override {
        if (fx == PowerFx::None) return;
        const double p = std::clamp((t.now - fxT0) / FxMs(), 0.0, 1.0);
        const float e = float(EaseInOut(p)), out = outT0 < 0 ? 1.0f : float(1 - EaseInOut((t.now - outT0) / kOutMs));
        switch (fx) {
            case PowerFx::Shutdown:
                DrawBlur(float(EaseInOut(std::min(1.0, p / 0.6))) * out, 1.0f - 0.02f * e);
                FillBlack(e * out);
                break;
            case PowerFx::Restart:
                DrawBlur(out, 1.0f);
                FillBlack((underFrom + (1 - underFrom) * e) * out);
                break;
            case PowerFx::Lock:
                DrawBlur(e * out, 1.0f);
                FillBlack(0.25f * e * out);
                break;
            case PowerFx::Sleep: {
                const float w = float(t.winW), h = float(t.winH), feather = 320 * t.s;
                const float maxR = 0.55f * std::sqrt(w * w + h * h) + feather, r = maxR * (1 - e);
                if (r < 1) {
                    FillBlack(out);
                    break;
                }
                const float inner = std::max(0.0f, (r - feather) / r);
                D2D1_GRADIENT_STOP stops[] = {{inner, D2D1::ColorF(0, 0, 0, 0)}, {1.0f, D2D1::ColorF(0, 0, 0, out)}};
                ComPtr<ID2D1GradientStopCollection> coll;
                ComPtr<ID2D1RadialGradientBrush> radial;
                t.dc->CreateGradientStopCollection(stops, 2, &coll);
                if (coll)
                    t.dc->CreateRadialGradientBrush(
                        D2D1::RadialGradientBrushProperties({w / 2, h / 2}, {0, 0}, r, r), coll.Get(), &radial);
                if (radial) t.dc->FillRectangle({0, 0, w, h}, radial.Get());
                break;
            }
            default:
                break;
        }
        if (p >= 1 && !executed) {
            executed = true;
            DoPowerAction(chosen, update && install);  // O Suspender volta daqui só quando o PC acorda.
            t.now = NowMs();
            const bool hold = fx == PowerFx::Shutdown || fx == PowerFx::Restart;
            holdUntil = t.now + (hold ? (PowerDry() ? 400 : 2500) : 0);
        }
        if (executed && outT0 < 0 && t.now >= holdUntil) outT0 = t.now;
        if (outT0 >= 0 && t.now - outT0 >= kOutMs) ToolClose();
    }
};

PowerUi* g_powerUi = nullptr;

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
    if (PowerDry()) {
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
    ui.width = 480;
    ui.veil = 0.52f;  // Mais vidro que os outros cartões (74%): o dono queria menos opaco.
    ui.maxHeight = ui.WantHeight();
    ui.popup = true;
    ui.fixed = true;  // Sem X e sem arrastar (o dono, 21/12): Esc fecha.
    g_powerUi = &ui;
    g_cardBackdrop = [] {
        if (g_powerUi) g_powerUi->Backdrop();
    };
    const int r = RunToolWindow(inst, ui);
    g_cardBackdrop = nullptr;
    g_powerUi = nullptr;
    if (ui.chosen >= 0 && !ui.executed) DoPowerAction(ui.chosen, ui.update && ui.install);
    return r;
}
