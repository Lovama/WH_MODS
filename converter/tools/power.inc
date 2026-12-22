////////////////////////////////////////////////////////////////////////////////
// "Desligar" (destino `power`): o cartão que troca a caixa antiga "Desligar o Windows" (Alt+F4 na área de
// trabalho). O Context Menu (lv) intercepta o ExitWindowsDialog do shell32 e abre este cartão. Quatro botões
// grandes: Desligar, Reiniciar, Suspender, Bloquear. Setas escolhem, Enter faz, Esc fecha; o mouse é na hora.
// Sem o X e sem arrastar (`fixed`). A ação roda depois que o cartão fecha (o Suspender não volta com o cartão na tela).
// Com uma atualização esperando o reinício (a mesma chave que o Windows Update deixa), aparece a linha "Instalar
// a atualização" (marcada, como o "Atualizar e desligar" do Windows; A troca): Desligar e Reiniciar a instalam.
// Quem segura o desligamento (ideia 91, 22/12): embaixo dos botões, os programas que pediram ao Windows para esperar, os que não
// respondem e os que têm algo sem salvar no título. Clicar num deles fecha o cartão e o traz para a frente.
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
// Testes: a variável só vale no hospedeiro. No Explorer de verdade vale o arquivo %LOCALAPPDATA%\\lv-power-dry mexido
// há menos de 2 minutos (assim um esquecido não deixa o cartão sem funcionar). Um teste já desligou o PC do dono
// (P-018): nunca abrir o cartão no Explorer sem ele.
bool PowerDry() {
    wchar_t v[8] = {};
    if (GetEnvironmentVariableW(L"LVCONVERT_POWER_DRY", v, 8) && v[0] == L'1') return true;
    wchar_t dir[MAX_PATH] = {};
    WIN32_FILE_ATTRIBUTE_DATA d{};
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", dir, MAX_PATH) ||
        !GetFileAttributesExW((std::wstring(dir) + L"\\lv-power-dry").c_str(), GetFileExInfoStandard, &d))
        return false;
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    auto ticks = [](FILETIME f) { return ULONGLONG(f.dwHighDateTime) << 32 | f.dwLowDateTime; };
    return ticks(now) < ticks(d.ftLastWriteTime) + 120ull * 10000000;
}

struct PowerHolder {
    DWORD pid;
    HWND window;       // A que vai para a frente.
    std::wstring app, why;
    int rank;          // 0 pediu para esperar, 1 não responde, 2 sem salvar.
};

std::wstring PowerAppName(DWORD pid) {
    wchar_t path[MAX_PATH * 2] = {};
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        DWORD n = ARRAYSIZE(path);
        if (!QueryFullProcessImageNameW(h, 0, path, &n)) path[0] = 0;
        CloseHandle(h);
    }
    if (std::wstring known = path[0] ? FileDescription(path) : L""; !known.empty() && known.size() <= 40) return known;
    std::wstring name = path;
    name = name.substr(name.rfind(L'\\') + 1);
    if (const size_t dot = name.rfind(L'.'); dot != std::wstring::npos) name.resize(dot);
    if (!name.empty()) name[0] = wchar_t(towupper(name[0]));
    return name;
}

std::vector<PowerHolder> PowerHolders() {
    std::vector<PowerHolder> out;
    EnumWindows([](HWND h, LPARAM param) -> BOOL {
        auto& list = *reinterpret_cast<std::vector<PowerHolder>*>(param);
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (!pid || pid == GetCurrentProcessId()) return TRUE;
        PowerHolder found{pid, h, {}, {}, 9};
        wchar_t text[512] = {};
        DWORD n = ARRAYSIZE(text);
        const bool visible = IsWindowVisible(h);
        if (ShutdownBlockReasonQuery(h, text, &n) && text[0]) {
            found.rank = 0;
            found.why = text;
        } else if (visible && IsHungAppWindow(h)) {
            found.rank = 1;
            found.why = L"não está respondendo";
        } else if (visible && InternalGetWindowText(h, text, ARRAYSIZE(text)) > 1 && (text[0] == L'*' || text[0] == L'\x25CF')) {
            wchar_t cls[32] = {};
            GetClassNameW(h, cls, ARRAYSIZE(cls));
            if (!wcscmp(cls, L"Notepad")) return TRUE;  // O Bloco de Notas guarda sozinho o que não foi salvo.
            found.rank = 2;
            found.why = L"tem algo sem salvar";
        } else {
            return TRUE;
        }
        for (auto& o : list) {
            if (o.pid != pid) continue;
            if (found.rank < o.rank) o.rank = found.rank, o.why = found.why;
            if (visible && !IsWindowVisible(o.window)) o.window = h;
            return TRUE;
        }
        list.push_back(std::move(found));
        return TRUE;
    }, reinterpret_cast<LPARAM>(&out));
    for (auto& o : out) {
        o.app = PowerAppName(o.pid);
        if (o.app.empty()) o.app = L"Um programa";
        for (auto& c : o.why) if (c == L'\n' || c == L'\r') c = L' ';
        if (IsWindowVisible(o.window)) continue;
        // Quem pediu foi uma janela escondida: a que o dono conhece é outra do mesmo programa.
        struct Find { DWORD pid; HWND window; } find{o.pid, nullptr};
        EnumWindows([](HWND h, LPARAM param) -> BOOL {
            auto& f = *reinterpret_cast<Find*>(param);
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            if (pid != f.pid || !IsWindowVisible(h) || GetWindow(h, GW_OWNER) || !GetWindowTextLengthW(h)) return TRUE;
            f.window = h;
            return FALSE;
        }, reinterpret_cast<LPARAM>(&find));
        o.window = find.window;
    }
    std::stable_sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return a.rank < b.rank; });
    return out;
}

// A ação vem no fim do efeito (power-tela.inc). Depois dela, Desligar/Reiniciar seguram o preto até o Windows
// assumir (4 s; se um app segurou o desligamento, a tela volta em 500 ms) e o Suspender abre os olhos na volta.
enum class PowerFx { None, Shutdown, Restart, Sleep, Lock };

struct PowerUi : ToolUi {
    int focus = 0, hot = -1, pressed = -1, chosen = -1;
    bool update = false, install = true;  // atualização esperando; instalar ao desligar/reiniciar
    // 21/12 (o dono: "o que acontece quando aperto para desligar, animações"): Desligar e Reiniciar não agem na
    // hora; um anel na cor de destaque se fecha em volta do ícone em kCommitMs, os outros botões apagam e o Esc
    // cancela. Suspender e Bloquear não têm anel: o efeito começa na hora e a ação vem no fim dele.
    int committing = -1;
    double commitT0 = 0, cancelT0 = -1e9;
    PowerFx fx = PowerFx::None;
    double fxT0 = 0, holdUntil = -1, outT0 = -1, lifeT0 = 0;
    float lifeFrom = 0;
    int body = 1;  // O corpo do anel: 1 Desligar, 2 Reiniciar.
    bool executed = false;
    PowerScreen screen;
    static constexpr double kOutMs = 500, kGuardMs = 400;
    static constexpr double kCommitMs = 1100, kDimMs = 220;
    static constexpr int kInstallRow = kPowerCount;  // `hot` da linha "Instalar a atualização"
    static constexpr float kTop = 72, kTileH = 108, kGap = 10, kPad = 20, kRowH = 32;
    std::vector<PowerHolder> holders;
    HWND goTo = nullptr;  // Clicado na lista: vai para a frente depois de o cartão fechar.
    static constexpr int kHolderRow = 10, kHoldersMax = 3;  // `hot` da primeira linha da lista
    static constexpr float kHolderHead = 26, kHolderH = 28;

    int HolderRows() const { return std::min(int(holders.size()), kHoldersMax); }
    float HoldersHeight() const { return holders.empty() ? 0 : kHolderHead + HolderRows() * kHolderH + 4; }
    float WantHeight() override { return kTop + kTileH + 46 + (update ? kRowH : 0) + HoldersHeight(); }
    D2D1_RECT_F HolderRect(int i) const {
        const float s = t.s, top = t.card.top + (kTop + kTileH + 8 + (update ? kRowH : 0) + kHolderHead + i * kHolderH) * s;
        return {t.card.left + kPad * s, top, t.card.right - kPad * s, top + (kHolderH - 2) * s};
    }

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
        if (!holders.empty()) {
            const float fade = 1.0f - 0.7f * (cancelT0 < 0 && committing < 0 ? 0 : dim);
            const D2D1_RECT_F first = HolderRect(0);
            std::wstring head = L"Podem segurar o desligamento";
            if (int(holders.size()) > kHoldersMax) head += L" (e mais " + std::to_wstring(holders.size() - kHoldersMax) + L")";
            Text(head, t.fDetail.Get(), {first.left + 8 * s, first.top - (kHolderHead - 4) * s, first.right, first.top - 2 * s},
                 Rgba(0xFFFFFF, 0.55f * fade));
            for (int i = 0; i < HolderRows(); i++) {
                const D2D1_RECT_F r = HolderRect(i);
                if (hot == kHolderRow + i && committing < 0 && holders[i].window) {
                    t.brush->SetColor(Rgba(0xFFFFFF, 0.06f));
                    dc->FillRoundedRectangle({r, 6 * s, 6 * s}, t.brush.Get());
                }
                const float cy = (r.top + r.bottom) / 2;
                t.brush->SetColor(Rgba(holders[i].rank == 2 ? 0xFFFFFF : 0xFFC46B, (holders[i].rank == 2 ? 0.6f : 0.95f) * fade));
                dc->FillEllipse({{r.left + 14 * s, cy}, 3 * s, 3 * s}, t.brush.Get());
                Text(holders[i].app + L": " + holders[i].why, t.fBody.Get(), {r.left + 28 * s, r.top, r.right - 8 * s, r.bottom},
                     Rgba(0xFFFFFF, 0.92f * fade));
            }
        }
        const float top = t.card.top + (kTop + kTileH + 14 + (update ? kRowH : 0) + HoldersHeight()) * s;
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
        for (int i = 0; i < HolderRows(); i++)
            if (InRect(p, HolderRect(i))) return kHolderRow + i;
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
        if (committing >= 0 || fx != PowerFx::None || t.now - t.openT0 < kGuardMs) return;
        const int i = Hit(p);
        if (i == kInstallRow) {
            install = !install;
        } else if (i >= kHolderRow) {
            goTo = holders[i - kHolderRow].window;
            if (goTo) ToolClose();
        } else if (i >= 0) {
            Ask(i);
        }
    }
    bool Key(WPARAM vk) override {
        if (fx != PowerFx::None) return true;  // O efeito já começou: nada volta atrás.
        // O cartão rouba o teclado ao abrir: o que já vinha sendo digitado em outra janela não pode confirmar nada
        // (P-018). Por isso também só o Enter confirma, nunca o Espaço.
        if (vk != VK_ESCAPE && t.now - t.openT0 < kGuardMs) return true;
        if (committing >= 0) {
            if (vk == VK_ESCAPE) Cancel();
            else if (vk == VK_RETURN) Choose(committing);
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
        if (vk == VK_RETURN) {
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
        body = i + 1;
        commitT0 = lifeT0 = t.now;
        const bool inst = update && install;
        subtitle = i == 0 ? (inst ? L"Instalando a atualização e desligando…" : L"Desligando…")
                          : (inst ? L"Instalando a atualização e reiniciando…" : L"Reiniciando…");
    }
    void Cancel() {
        lifeFrom = Life();
        committing = -1;
        cancelT0 = t.now;
        subtitle = update ? L"Há uma atualização esperando o reinício." : L"O que o computador deve fazer?";
    }
    void Choose(int i) {
        if (chosen >= 0) return;
        chosen = i;
        focus = i;
        lifeFrom = Life();
        if (committing < 0) lifeT0 = t.now;
        committing = -1;
        screen.Ready(300);
        screen.Block();
        fx = i == 0 ? PowerFx::Shutdown : i == 1 ? PowerFx::Restart : i == 2 ? PowerFx::Sleep : PowerFx::Lock;
        fxT0 = t.now;
    }

    double FxMs() const { return fx == PowerFx::Lock ? 420 : fx == PowerFx::Sleep ? 1500 : 1400; }
    // Quanto a tela está viva: cresce com o anel, volta se o Esc cancela, fica cheia no efeito.
    float Life() const {
        if (fx != PowerFx::None) return lifeFrom + (1 - lifeFrom) * float(EaseInOut((t.now - fxT0) / 300));
        if (committing >= 0) return float(EaseInOut((t.now - commitT0) / kCommitMs));
        return lifeFrom * float(1 - EaseInOut((t.now - cancelT0) / kDimMs));
    }
    void Opened() override { screen.Open(reinterpret_cast<HINSTANCE>(GetWindowLongPtrW(t.hwnd, GWLP_HINSTANCE))); }
    void Closing() override { screen.Close(); }

    void Before() override {
        if (fx == PowerFx::None) {
            if (committing < 0 && cancelT0 < 0) return;
            const float in = committing >= 0 ? float(EaseInOut((t.now - commitT0) / 150))
                                             : float(1 - EaseInOut((t.now - cancelT0) / kDimMs));
            screen.Draw(body, Life(), 0, in, t.now - lifeT0, Centre(body - 1));
            return;
        }
        const double p = std::clamp((t.now - fxT0) / FxMs(), 0.0, 1.0);
        const double out = outT0 < 0 ? 0.0 : EaseInOut((t.now - outT0) / kOutMs);
        t.cardAlpha = float(1 - EaseInOut((t.now - fxT0) / 220));
        // Suspender: na volta os olhos abrem (o mesmo fechar, ao contrário).
        const bool wake = fx == PowerFx::Sleep && outT0 >= 0;
        const float alpha = wake ? float(1 - EaseInOut((t.now - outT0 - kOutMs * 0.6) / (kOutMs * 0.4))) : float(1 - out);
        const float in = float(EaseInOut((t.now - lifeT0) / 150));
        screen.Draw(fx == PowerFx::Shutdown ? 1 : fx == PowerFx::Restart ? 2 : fx == PowerFx::Sleep ? 3 : 4, Life(),
                    wake ? 0.36f * float(1 - out) : float(p), std::min(in, alpha), t.now - lifeT0, Centre(chosen));
        if (p >= 1 && !executed && drawnEnd) {  // O último quadro (o preto) já está na tela.
            executed = true;
            DoPowerAction(chosen, update && install);  // O Suspender volta daqui só quando o PC acorda.
            t.now = NowMs();
            const bool off = fx == PowerFx::Shutdown || fx == PowerFx::Restart;
            holdUntil = t.now + (PowerDry() ? 400 : off ? 4000 : fx == PowerFx::Lock ? 700 : 0);
        }
        drawnEnd = p >= 1;
        if (executed && outT0 < 0 && t.now >= holdUntil) outT0 = t.now;
        if (outT0 >= 0 && t.now - outT0 >= kOutMs) ToolClose();
    }
    bool drawnEnd = false;

    // O centro do ícone do botão, em pixels do monitor: de onde a tela pulsa e para onde ela vai.
    D2D1_POINT_2F Centre(int i) const {
        const D2D1_RECT_F r = TileRect(i);
        return {(r.left + r.right) / 2 + t.origin.x - t.monRect.left, r.top + 42 * t.s + t.origin.y - t.monRect.top};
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
    const double asked = NowMs();
    ui.holders = PowerHolders();
    Log(L"desligar: %d podem segurar (%.1f ms)", int(ui.holders.size()), NowMs() - asked);
    for (auto& h : ui.holders) Log(L"  %ls: %ls", h.app.c_str(), h.why.c_str());
    ui.title = L"Desligar";
    ui.subtitle = ui.update ? L"Há uma atualização esperando o reinício." : L"O que o computador deve fazer?";
    ui.width = 480;
    ui.veil = 0.52f;  // Mais vidro que os outros cartões (74%): o dono queria menos opaco.
    ui.maxHeight = ui.WantHeight();
    ui.popup = true;
    ui.fixed = true;  // Sem X e sem arrastar (o dono, 21/12): Esc fecha.
    const int r = RunToolWindow(inst, ui);
    if (ui.goTo && ui.chosen < 0) SwitchToThisWindow(ui.goTo, TRUE);  // Nunca SW_RESTORE: um jogo em tela cheia cai (P-028).
    if (ui.chosen >= 0 && !ui.executed) DoPowerAction(ui.chosen, ui.update && ui.install);
    return r;
}
