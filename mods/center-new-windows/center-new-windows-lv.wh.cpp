// ==WindhawkMod==
// @id              center-new-windows-lv
// @name            Centralizar Novas Janelas (lv)
// @description     Janelas novas abrem maximizadas quando podem ser maximizadas; as outras abrem centralizadas
// @version         1.0.1.1-lv.2
// @author          Lovama
// @github          https://github.com/Lovama
// @include         *
// @compilerOptions -luser32 -ldwmapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- maximizeResizable: true
  $name: Maximize windows that can be maximized
  $name:pt-BR: Maximizar as janelas que podem ser maximizadas
  $description: >
    New windows with a maximize button and a resizable frame open maximized
    (like the maximize button, not F11 full screen). The others are centered.
  $description:pt-BR: >
    Janelas novas com botão de maximizar e borda redimensionável abrem
    maximizadas (como o botão maximizar, não a tela cheia do F11). As
    outras são centralizadas.
- fadeTrickEnabled: false
  $name: Enable Fade Trick
  $name:pt-BR: Ativar Fade Trick
  $description: >
    When enabled, the window is made transparent before being shown, then
    repositioned while invisible, becoming visible only after the delay below.
    Use this if an app overrides the centered position after ShowWindow,
    causing a visible jump.
  $description:pt-BR: >
    Quando ativado, a janela é tornada transparente antes de ser exibida e
    reposicionada enquanto invisível, tornando-se visível apenas após o
    atraso abaixo. Use isso se um aplicativo sobrescreve a posição
    centralizada após o ShowWindow, causando um salto visível.
- fadeDelayMs: 25
  $name: Fade delay (ms)
  $name:pt-BR: Atraso do fade (ms)
  $description: >
    Only used when Fade Trick is enabled above.
    How many milliseconds the window stays fully transparent while being
    repositioned to its centered position. One frame at 60 Hz takes ~16 ms;
    the default of 25 ms adds a small safety margin so the repositioned
    frame is fully composited before the window becomes visible again.
    Safe range: 1–500. Values below 16 may cause a brief flash on slow GPUs.
  $description:pt-BR: >
    Usado apenas quando o Fade Trick acima está ativo.
    Define por quantos milissegundos a janela permanece completamente
    transparente enquanto é reposicionada para o centro da tela. Um quadro
    a 60 Hz dura ~16 ms; o padrão de 25 ms adiciona uma margem de segurança
    para que o quadro reposicionado seja totalmente composto antes de a
    janela voltar a ficar visível. Intervalo seguro: 1–500. Valores abaixo
    de 16 podem causar um flash breve em GPUs lentas.
- resizeEnabled: false
  $name: Resize windows to default size
  $name:pt-BR: Redimensionar janelas para tamanho padrão
  $description: >
    When enabled, new windows are resized to the width and height defined
    below before being centered. The app may also override this if it
    enforces its own minimum or fixed size. Dialogs (see below) are never
    resized. UWP windows are never resized.
  $description:pt-BR: >
    Quando ativado, as novas janelas são redimensionadas para a largura e
    altura definidas abaixo antes de serem centralizadas. O aplicativo também
    pode ignorar isso se impuser seu próprio tamanho mínimo ou fixo.
    Diálogos (veja abaixo) nunca são redimensionados. Janelas UWP nunca
    são redimensionadas.
- resizeWidth: 1024
  $name: Default width (px)
  $name:pt-BR: Largura padrão (px)
  $description: Target window width in pixels when resizing is enabled.
  $description:pt-BR: Largura alvo da janela em pixels quando o redimensionamento está ativado.
- resizeHeight: 768
  $name: Default height (px)
  $name:pt-BR: Altura padrão (px)
  $description: Target window height in pixels when resizing is enabled.
  $description:pt-BR: Altura alvo da janela em pixels quando o redimensionamento está ativado.
- centerDialogs: false
  $name: Always center dialogs (file picker, Save As, Open…)
  $name:pt-BR: Sempre centralizar diálogos (seletor de arquivo, Salvar como, Abrir…)
  $description: >
    When enabled, owned Win32 dialogs (window class #32770) are always
    centered on the screen every time they appear, regardless of where the
    parent application places them. This covers the file picker (Save As,
    Open File), print dialogs, font pickers, and other standard Win32
    dialogs. Dialogs are never resized. Note: this setting affects all
    standard Win32 dialogs, not only file pickers.
  $description:pt-BR: >
    Quando ativado, diálogos Win32 owned (classe de janela #32770) são
    sempre centralizados na tela toda vez que aparecem, independentemente
    de onde o aplicativo pai os posiciona. Isso cobre o seletor de arquivo
    (Salvar como, Abrir arquivo), diálogos de impressão, seletores de
    fonte e outros diálogos Win32 padrão. Diálogos nunca são
    redimensionados. Observação: esta configuração afeta todos os diálogos
    Win32 padrão, não apenas seletores de arquivo.
- centerUWP: true
  $name: Center UWP and WinUI windows
  $name:pt-BR: Centralizar janelas UWP e WinUI
  $description: >
    When enabled, UWP and WinUI application windows (such as Windows
    Settings, Microsoft Store, Calculator, etc.) are centered on the screen
    when they first appear. Some apps like Microsoft Store may show a brief
    position jump because they create and reposition multiple internal
    windows during initialization.
  $description:pt-BR: >
    Quando ativado, janelas de aplicativos UWP e WinUI (como Configurações,
    Microsoft Store, Calculadora, etc.) são centralizadas na tela ao
    aparecerem pela primeira vez. Alguns apps como a Microsoft Store podem
    apresentar um breve salto de posição porque criam e reposicionam
    múltiplas janelas internas durante a inicialização.
- centerOffsetY: 0
  $name: Vertical offset (px)
  $name:pt-BR: Deslocamento vertical (px)
  $description: >
    Shifts the centered position up or down by this many pixels.
    Use a negative value (e.g. -30) to move windows up, or a positive
    value (e.g. 30) to move them down. Useful if you use a dock or
    status bar that is not detected by the system work area.
  $description:pt-BR: >
    Desloca a posição centralizada para cima ou para baixo por esta
    quantidade de pixels. Use um valor negativo (ex.: -30) para mover
    as janelas para cima, ou positivo (ex.: 30) para mover para baixo.
    Útil se você usa uma dock ou barra de status que não é detectada
    pela área de trabalho do sistema.
- excludeClasses:
    - ""
  $name: Excluded window classes
  $name:pt-BR: Classes de janela excluídas
  $description: >
    Window class names that should NOT be centered or resized.
    Use Spy++ (included with Visual Studio) or the free WinSpy++ tool
    to find a window's class name.
  $description:pt-BR: >
    Nomes de classe de janela que NÃO devem ser centralizados nem
    redimensionados. Use o Spy++ (incluído no Visual Studio) ou a ferramenta
    gratuita WinSpy++ para encontrar o nome de classe de uma janela.
- excludeProcesses:
    - ""
  $name: Excluded processes
  $name:pt-BR: Processos excluídos
  $description: >
    Executable names whose windows should NOT be centered or resized
    (lowercase, e.g. onedrive.exe).
  $description:pt-BR: >
    Nomes de executável cujas janelas NÃO devem ser centralizadas nem
    redimensionadas (em minúsculas, ex.: onedrive.exe).
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Centralizar Novas Janelas (lv)

Toda janela nova que pode ser maximizada (tem o botão maximizar e a borda
redimensionável) **abre maximizada**, como se você clicasse em maximizar
(não é a tela cheia do F11: a barra de tarefas continua à vista). Ao
restaurar, ela volta centralizada.

As janelas que não podem ser maximizadas abrem **centralizadas**, como no
original. Diálogos, janelas de ferramenta, jogos em tela cheia e os
processos da lista de exclusão ficam como estão.

Baseado no Center New Windows, de DanIsOnGit.
*/
// ==/WindhawkModReadme==

/**
 * Implementation notes
 * ────────────────────
 * Three hook strategies cover all supported window types:
 *
 * 1. ShowWindow (all processes):
 *    · Centers windows on first appearance.
 *    · DWM shadow compensation via DWMWA_EXTENDED_FRAME_BOUNDS.
 *    · g_centeredAtom tracks first-time vs tray-restore.
 *    · Optional Fade Trick for apps that override position after show.
 *
 * 2. SetWindowPos (all processes) — regular window grace period:
 *    · After first-time centering, a 2-second grace period blocks any
 *      SetWindowPos calls that try to move the window elsewhere.
 *    · Catches Firefox/Floorp session-restore (~700ms after ShowWindow).
 *    · Timestamp stored via SetProp(hwnd, g_graceAtom, tick) — thread-safe,
 *      no shared array needed. Position is recomputed from current size on
 *      each blocked call so resizes during the grace period are handled.
 *
 * 3. SetWindowPos (explorer.exe + ApplicationFrameHost.exe) — UWP:
 *    · Path 1: CoreWindow positioned → center parent frame.
 *    · Path 2: Frame repositioned during 3s grace → redirect to center.
 *    · ShowWindow fallback with timer polling for late-sized frames.
 */

#include <windhawk_api.h>
#include <windows.h>
#include <dwmapi.h>
#include <algorithm>
#include <atomic>
#include <cwctype>
#include <mutex>
#include <new>
#include <string>
#include <vector>

// ════════════════════════════════════════════════════════════════════════════
// UWP frame tracking
// ════════════════════════════════════════════════════════════════════════════

// The hooks run on any thread of explorer.exe and ApplicationFrameHost.exe,
// so the table is only touched under g_uwpLock and values are copied out.
struct UwpTrackedFrame {
    HWND      frameWnd;
    int       centeredX;
    int       centeredY;
    bool      positioned;
    ULONGLONG tick;
};

#define UWP_MAX_TRACKED 16
static UwpTrackedFrame g_uwpTracked[UWP_MAX_TRACKED] = {};
static SRWLOCK g_uwpLock = SRWLOCK_INIT;
static constexpr ULONGLONG UWP_GRACE_MS = 3000;

static bool UwpIsTracked(HWND frame) {
    AcquireSRWLockShared(&g_uwpLock);
    bool found = false;
    for (int i = 0; i < UWP_MAX_TRACKED && !found; i++)
        found = g_uwpTracked[i].frameWnd == frame;
    ReleaseSRWLockShared(&g_uwpLock);
    return found;
}

// Claims a slot for the frame; false if it is already tracked or the table
// is full.
static bool UwpClaimFrame(HWND frame) {
    ULONGLONG now = GetTickCount64();
    AcquireSRWLockExclusive(&g_uwpLock);
    int freeSlot = -1;
    bool tracked = false;
    for (int i = 0; i < UWP_MAX_TRACKED; i++) {
        UwpTrackedFrame& t = g_uwpTracked[i];
        if (t.frameWnd == frame) {
            tracked = true;
            break;
        }
        if (freeSlot < 0 && (t.frameWnd == nullptr || !IsWindow(t.frameWnd) ||
                             now - t.tick > UWP_GRACE_MS * 2))
            freeSlot = i;
    }
    if (!tracked && freeSlot >= 0)
        g_uwpTracked[freeSlot] = {frame, 0, 0, false, now};
    ReleaseSRWLockExclusive(&g_uwpLock);
    return !tracked && freeSlot >= 0;
}

static void UwpSetCentered(HWND frame, int x, int y) {
    AcquireSRWLockExclusive(&g_uwpLock);
    for (int i = 0; i < UWP_MAX_TRACKED; i++) {
        UwpTrackedFrame& t = g_uwpTracked[i];
        if (t.frameWnd == frame) {
            t.centeredX = x;
            t.centeredY = y;
            t.positioned = true;
            t.tick = GetTickCount64();
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_uwpLock);
}

// The centered position of a tracked frame still in its grace period.
static bool UwpGraceTarget(HWND frame, int* x, int* y) {
    AcquireSRWLockShared(&g_uwpLock);
    bool ok = false;
    for (int i = 0; i < UWP_MAX_TRACKED; i++) {
        const UwpTrackedFrame& t = g_uwpTracked[i];
        if (t.frameWnd == frame) {
            ok = t.positioned && GetTickCount64() - t.tick < UWP_GRACE_MS;
            *x = t.centeredX;
            *y = t.centeredY;
            break;
        }
    }
    ReleaseSRWLockShared(&g_uwpLock);
    return ok;
}

// ════════════════════════════════════════════════════════════════════════════
// Regular window grace period tracking
// ════════════════════════════════════════════════════════════════════════════
//
// After a window is first centered, a 2-second grace period blocks
// SetWindowPos calls that try to move it. This catches apps like
// Firefox and Floorp that restore saved session position ~700ms after
// ShowWindow.
//
// Thread-safety: per m417z's review, the previous fixed array was not
// thread-safe. We now store only a timestamp on the HWND via SetProp so
// that state is owned by the HWND itself — no shared array needed.
// In HookedSetWindowPos we retrieve the timestamp, check the grace period,
// and recompute the centered position from the current window size so the
// position stays correct even if the app resized the window after centering.
// SetProp/GetProp are thread-safe for the same HWND.

static ATOM g_graceAtom = 0; // stores GetTickCount64() low 32 bits on the HWND
static constexpr ULONGLONG REG_GRACE_MS = 2000;

// ════════════════════════════════════════════════════════════════════════════
// Common state
// ════════════════════════════════════════════════════════════════════════════

static ATOM g_centeredAtom = 0;
static thread_local bool g_inHook = false;

static std::wstring g_thisExeName;
static bool g_isExplorer     = false;
static bool g_isAppFrameHost = false;

// ════════════════════════════════════════════════════════════════════════════
// Settings
// ════════════════════════════════════════════════════════════════════════════

// Per m417z's review: centerOffsetY is read from multiple threads (hook
// callbacks) and written by LoadSettings. A single std::atomic<int> is both
// more efficient and more correct than protecting one int with a full SRWLOCK.
static std::atomic<int> g_centerOffsetY{0};

struct Settings {
    bool maximizeResizable = true;  // lv: abrir maximizada quando pode
    bool fadeTrickEnabled = false;
    int  fadeDelayMs      = 25;
    bool resizeEnabled    = false;
    int  resizeWidth      = 1024;
    int  resizeHeight     = 768;
    bool centerDialogs    = false;
    bool centerUWP        = true;
    std::vector<std::wstring> excludeClasses;
    std::vector<std::wstring> excludeProcesses;
};

static Settings g_settings;
static SRWLOCK  g_srw = SRWLOCK_INIT;

static std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(),
        [](wchar_t c) { return static_cast<wchar_t>(std::towlower(c)); });
    return s;
}

static void LoadSettings() {
    Settings fresh;
    fresh.fadeTrickEnabled = Wh_GetIntSetting(L"fadeTrickEnabled") != 0;
    fresh.maximizeResizable = Wh_GetIntSetting(L"maximizeResizable") != 0;  // lv
    int delay = Wh_GetIntSetting(L"fadeDelayMs");
    fresh.fadeDelayMs = (delay < 1) ? 1 : (delay > 500) ? 500 : delay;
    fresh.resizeEnabled = Wh_GetIntSetting(L"resizeEnabled") != 0;
    int rw = Wh_GetIntSetting(L"resizeWidth");
    int rh = Wh_GetIntSetting(L"resizeHeight");
    fresh.resizeWidth  = (rw > 0) ? rw : 1024;
    fresh.resizeHeight = (rh > 0) ? rh : 768;
    fresh.centerDialogs = Wh_GetIntSetting(L"centerDialogs") != 0;
    fresh.centerUWP     = Wh_GetIntSetting(L"centerUWP") != 0;
    g_centerOffsetY.store(Wh_GetIntSetting(L"centerOffsetY"), std::memory_order_relaxed);

    for (int i = 0; ; ++i) {
        PCWSTR val = Wh_GetStringSetting(L"excludeClasses[%d]", i);
        if (!val || val[0] == L'\0') { Wh_FreeStringSetting(val); break; }
        fresh.excludeClasses.emplace_back(val);
        Wh_FreeStringSetting(val);
    }
    for (int i = 0; ; ++i) {
        PCWSTR val = Wh_GetStringSetting(L"excludeProcesses[%d]", i);
        if (!val || val[0] == L'\0') { Wh_FreeStringSetting(val); break; }
        fresh.excludeProcesses.emplace_back(ToLower(val));
        Wh_FreeStringSetting(val);
    }

    AcquireSRWLockExclusive(&g_srw);
    g_settings = std::move(fresh);
    ReleaseSRWLockExclusive(&g_srw);
}

static Settings GetSettingsSnapshot() {
    AcquireSRWLockShared(&g_srw);
    Settings copy = g_settings;
    ReleaseSRWLockShared(&g_srw);
    return copy;
}

// ════════════════════════════════════════════════════════════════════════════
// Internal exclusion lists
// ════════════════════════════════════════════════════════════════════════════

static const wchar_t* const g_internalExcludeProcesses[] = {
    L"photoshop.exe",
    L"shellexperiencehost.exe",   L"startmenuexperiencehost.exe",
    L"searchhost.exe",            L"lockapp.exe",
    L"systemsettings.exe",        L"textinputhost.exe",
    L"widgets.exe",               L"phoneexperiencehost.exe",
    L"gamebarpresencewriter.exe", L"runtimebroker.exe",
    L"dllhost.exe",               L"sihost.exe",
    L"taskhostw.exe",             L"ctfmon.exe",
    L"credentialuibroker.exe",    L"windowsterminal.exe",
    L"backgroundtaskhost.exe",    L"securityhealthsystray.exe",
    L"onedrive.exe",              L"mspcmanager.exe",
    L"msedgewebview2.exe",        L"conhost.exe",
    L"svchost.exe",
};

static bool IsInternallyExcluded() {
    for (const auto* name : g_internalExcludeProcesses)
        if (g_thisExeName == name) return true;
    return false;
}

static const wchar_t* const g_internalExcludeClasses[] = {
    L"MsoSplash",
    L"Microsoft.UI.Content.PopupWindowSiteBridge",
    L"DropdownWindow",
    L"Windows.UI.Core.CoreWindow",
    L"Shell_TrayWnd",              L"Shell_SecondaryTrayWnd",
    L"NotifyIconOverflowWindow",
    L"Progman",                    L"WorkerW",
    L"Windows.UI.Input.InputSite.WindowClass",
    L"XamlExplorerHostIslandWindow",
};

// ════════════════════════════════════════════════════════════════════════════
// Window class detection
// ════════════════════════════════════════════════════════════════════════════

static bool IsCoreWindow(HWND hwnd) {
    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, 64);
    return wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0;
}

static bool IsAppFrame(HWND hwnd) {
    wchar_t cls[64] = {};
    GetClassNameW(hwnd, cls, 64);
    return wcscmp(cls, L"ApplicationFrameWindow") == 0;
}

static HWND FindParentFrame(HWND coreWnd) {
    HWND root = GetAncestor(coreWnd, GA_ROOT);
    if (root && root != coreWnd && IsAppFrame(root))
        return root;
    return nullptr;
}

// ════════════════════════════════════════════════════════════════════════════
// Regular window helpers
// ════════════════════════════════════════════════════════════════════════════

static bool IsBlocklisted(HWND hwnd, const Settings& s,
                           const wchar_t* cachedClass = nullptr) {
    for (const auto& p : s.excludeProcesses)
        if (p == g_thisExeName) return true;

    wchar_t buf[256] = {};
    const wchar_t* cn = cachedClass;
    if (!cn) { GetClassNameW(hwnd, buf, 256); cn = buf; }

    for (const auto* cls : g_internalExcludeClasses)
        if (wcscmp(cn, cls) == 0) return true;
    for (const auto& c : s.excludeClasses)
        if (c == cn) return true;

    return false;
}

static bool IsTopLevelDialogWindow(HWND hwnd, const wchar_t* cn) {
    if (wcscmp(cn, L"#32770") != 0) return false;
    DWORD style = static_cast<DWORD>(GetWindowLong(hwnd, GWL_STYLE));
    return !(style & WS_CHILD);
}

static bool ShouldHandleWindow(HWND hwnd, const Settings& s,
                                const wchar_t* dlgClass) {
    if (GetWindow(hwnd, GW_OWNER) != nullptr) return false;

    DWORD style = static_cast<DWORD>(GetWindowLong(hwnd, GWL_STYLE));
    if (style & WS_CHILD)      return false;
    if (!(style & WS_CAPTION)) return false;
    if (style & WS_MAXIMIZE)   return false;
    if (wcscmp(dlgClass, L"#32770") == 0) return false;

    DWORD exStyle = static_cast<DWORD>(GetWindowLong(hwnd, GWL_EXSTYLE));
    if (exStyle & WS_EX_TOOLWINDOW) return false;
    if (exStyle & WS_EX_NOACTIVATE) return false;

    RECT rect;
    if (!GetWindowRect(hwnd, &rect)) return false;
    if ((rect.right - rect.left) < 100) return false;
    if ((rect.bottom - rect.top) <  50) return false;

    if (IsBlocklisted(hwnd, s)) return false;
    return true;
}

// lv: true during this process's first 15 s (its first windows).
static bool ProcessIsYoung() {
    static const ULONGLONG started = [] {
        FILETIME c{}, e{}, k{}, u{};
        GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u);
        return (static_cast<ULONGLONG>(c.dwHighDateTime) << 32) | c.dwLowDateTime;
    }();
    FILETIME now{};
    GetSystemTimeAsFileTime(&now);
    const ULONGLONG t = (static_cast<ULONGLONG>(now.dwHighDateTime) << 32) | now.dwLowDateTime;
    return t - started < 15ull * 10000000ull;
}

static bool CanResizeWindow(HWND hwnd) {
    DWORD style   = static_cast<DWORD>(GetWindowLong(hwnd, GWL_STYLE));
    DWORD exStyle = static_cast<DWORD>(GetWindowLong(hwnd, GWL_EXSTYLE));

    if (!(style & WS_THICKFRAME))   return false;
    if (!(style & WS_MAXIMIZEBOX))  return false;
    if (style & WS_POPUP)           return false;
    if (exStyle & WS_EX_TOOLWINDOW) return false;

    RECT rect;
    if (!GetWindowRect(hwnd, &rect)) return false;
    if ((rect.right - rect.left) < 150) return false;
    if ((rect.bottom - rect.top) < 100) return false;
    return true;
}

// ════════════════════════════════════════════════════════════════════════════
// Centering functions
// ════════════════════════════════════════════════════════════════════════════

using SetWindowPos_t = decltype(&SetWindowPos);
static SetWindowPos_t pOrigSetWindowPos = nullptr;

static BOOL CallRealSetWindowPos(HWND hWnd, HWND hAfter,
                                  int X, int Y, int cx, int cy, UINT f) {
    if (pOrigSetWindowPos)
        return pOrigSetWindowPos(hWnd, hAfter, X, Y, cx, cy, f);
    return SetWindowPos(hWnd, hAfter, X, Y, cx, cy, f);
}

static void ResizeWindow(HWND hwnd, const Settings& s) {
    if (!s.resizeEnabled)       return;
    if (!CanResizeWindow(hwnd)) return;
    CallRealSetWindowPos(hwnd, nullptr, 0, 0, s.resizeWidth, s.resizeHeight,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static void CenterWindow(HWND hwnd) {
    RECT rect;
    if (!GetWindowRect(hwnd, &rect)) return;

    const int w = rect.right - rect.left;
    const int h = rect.bottom - rect.top;
    if (w <= 0 || h <= 0) return;

    // ── DWM frame bounds ─────────────────────────────────────────────────────
    // DWMWA_EXTENDED_FRAME_BOUNDS always returns physical pixels. GetWindowRect
    // returns virtual pixels for DPI-unaware processes. Comparing the two lets
    // us detect whether the OS is virtualising coordinates for this window
    // without relying on GetDpiForWindow, which returns the DPI as seen by the
    // calling process (always 96 when injected into a DPI-unaware app).
    bool  dwmAvailable = false;
    RECT  frame        = rect;
    float dwmScaleX    = 1.0f;

    if (IsWindowVisible(hwnd) &&
        SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                         &frame, sizeof(frame))))
    {
        dwmAvailable = true;
        const int fw = frame.right  - frame.left;
        if (fw > 0 && w > 0) dwmScaleX = static_cast<float>(fw) / static_cast<float>(w);
    }

    // hasScaling: true when the OS is applying coordinate virtualisation.
    // The DWM ratio is used only as a detection signal — it is slightly
    // imprecise because the OS rounds virtual→physical per-pixel.
    //
    // For the actual conversion we use GetDpiForSystem(), which returns the
    // system-wide DPI setting (e.g. 120 for 125%, 144 for 150%) regardless
    // of the calling process's DPI awareness. This gives an exact ratio.
    const bool hasScaling = (dwmScaleX > 1.01f);

    // Exact scale: GetDpiForSystem() / 96. Only used when hasScaling is true.
    float scaleX = 1.0f;
    float scaleY = 1.0f;
    if (hasScaling) {
        const float sysDpi = static_cast<float>(GetDpiForSystem());
        scaleX = scaleY = (sysDpi > 0.f) ? sysDpi / 96.f : dwmScaleX;
    }

    // DWM shadow offsets: only meaningful without coordinate scaling.
    // When hasScaling, frame > rect due to virtualisation — shadow cannot be
    // isolated from the scale difference, so offsets are left as zero.
    int offsetL = 0, offsetT = 0, offsetR = 0, offsetB = 0;
    if (dwmAvailable && !hasScaling) {
        offsetL = std::max(0, (int)(frame.left   - rect.left));
        offsetT = std::max(0, (int)(frame.top    - rect.top));
        offsetR = std::max(0, (int)(rect.right   - frame.right));
        offsetB = std::max(0, (int)(rect.bottom  - frame.bottom));
    }

    const int visW = w - offsetL - offsetR;
    const int visH = h - offsetT - offsetB;

    HMONITOR    hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi   = { sizeof(MONITORINFO) };
    if (!GetMonitorInfo(hMon, &mi)) return;

    // rcWork is always in physical pixels. When hasScaling, divide by the
    // exact system scale to convert to virtual pixels (same space as
    // GetWindowRect and SetWindowPos for DPI-unaware windows).
    const LONG originX = mi.rcMonitor.left;
    const LONG originY = mi.rcMonitor.top;

    const int waLeft   = static_cast<int>(originX + (mi.rcWork.left   - originX) / scaleX);
    const int waTop    = static_cast<int>(originY + (mi.rcWork.top    - originY) / scaleY);
    const int waRight  = static_cast<int>(originX + (mi.rcWork.right  - originX) / scaleX);
    const int waBottom = static_cast<int>(originY + (mi.rcWork.bottom - originY) / scaleY);

    const int userOffsetY = g_centerOffsetY.load(std::memory_order_relaxed);

    const int x = waLeft + (waRight  - waLeft - visW) / 2 - offsetL;
    const int y = waTop  + (waBottom - waTop  - visH) / 2 - offsetT;

    CallRealSetWindowPos(hwnd, nullptr, x, y + userOffsetY, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// Center + register for grace period protection.
// Stores a timestamp on the HWND via SetProp so HookedSetWindowPos can detect
// whether the grace period is still active — thread-safe per m417z's review.
static void CenterWindowWithGrace(HWND hwnd) {
    CenterWindow(hwnd);

    if (g_graceAtom) {
        // Store the low 32 bits of GetTickCount64() as the grace start time.
        // Overflow after ~49 days is benign: the grace period check uses
        // subtraction, which wraps correctly in unsigned arithmetic.
        DWORD tick = static_cast<DWORD>(GetTickCount64());
        SetProp(hwnd, reinterpret_cast<LPCWSTR>(g_graceAtom),
                reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(tick)));
    }
}

static void CenterFrameUWP(HWND frame) {
    RECT rc = {};
    GetWindowRect(frame, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    HMONITOR hMon = MonitorFromWindow(frame, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    if (!GetMonitorInfo(hMon, &mi)) return;

    // UWP frames are always Per-Monitor-aware, so GetWindowRect and
    // SetWindowPos use physical pixels. No DPI virtualisation fix needed here.
    const RECT& wa = mi.rcWork;
    const int x = wa.left + (wa.right - wa.left - w) / 2;
    const int y = wa.top + (wa.bottom - wa.top - h) / 2 +
                  g_centerOffsetY.load(std::memory_order_relaxed);
    UwpSetCentered(frame, x, y);

    CallRealSetWindowPos(frame, nullptr, x, y, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static bool IsFrameMaximized(HWND frame) {
    WINDOWPLACEMENT wp = { sizeof(wp) };
    return GetWindowPlacement(frame, &wp) && wp.showCmd == SW_SHOWMAXIMIZED;
}

// ════════════════════════════════════════════════════════════════════════════
// Fade trick
// ════════════════════════════════════════════════════════════════════════════

struct FadeRestoreData {
    HWND hwnd; DWORD originalExStyle; BYTE originalAlpha; DWORD delayMs;
};

// Set on unload: pending restores run at once, and Wh_ModUninit joins them.
static HANDLE g_fadeStopEvent = nullptr;
static std::mutex g_fadeThreadsMutex;
static std::vector<HANDLE> g_fadeThreads;

static void TrackFadeThread(HANDLE thread) {
    std::lock_guard<std::mutex> lock(g_fadeThreadsMutex);
    for (size_t i = 0; i < g_fadeThreads.size();) {
        if (WaitForSingleObject(g_fadeThreads[i], 0) == WAIT_OBJECT_0) {
            CloseHandle(g_fadeThreads[i]);
            g_fadeThreads.erase(g_fadeThreads.begin() + i);
        } else {
            i++;
        }
    }
    g_fadeThreads.push_back(thread);
}

static DWORD WINAPI FadeRestoreThread(LPVOID param) {
    auto* d = reinterpret_cast<FadeRestoreData*>(param);
    WaitForSingleObject(g_fadeStopEvent, d->delayMs);
    if (IsWindow(d->hwnd)) {
        if (d->originalExStyle & WS_EX_LAYERED)
            SetLayeredWindowAttributes(d->hwnd, 0, d->originalAlpha, LWA_ALPHA);
        else {
            LONG cur = GetWindowLong(d->hwnd, GWL_EXSTYLE);
            SetWindowLong(d->hwnd, GWL_EXSTYLE, cur & ~WS_EX_LAYERED);
        }
    }
    delete d;
    return 0;
}

// ════════════════════════════════════════════════════════════════════════════
// Hook: SetWindowPos — all processes
// ════════════════════════════════════════════════════════════════════════════

BOOL WINAPI HookedSetWindowPos(HWND hWnd, HWND hWndInsertAfter,
                                int X, int Y, int cx, int cy, UINT uFlags) {
    // ── UWP paths (explorer.exe + ApplicationFrameHost.exe only) ─────
    if (g_isExplorer || g_isAppFrameHost) {
        bool uwpEnabled;
        {
            AcquireSRWLockShared(&g_srw);
            uwpEnabled = g_settings.centerUWP;
            ReleaseSRWLockShared(&g_srw);
        }

        if (uwpEnabled) {
            if (IsCoreWindow(hWnd) && !(uFlags & SWP_NOMOVE)) {
                RECT rc = {};
                GetWindowRect(hWnd, &rc);
                int w = (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
                int h = (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;

                if (w >= 200 && h >= 200) {
                    HWND frame = FindParentFrame(hWnd);
                    if (frame && !IsFrameMaximized(frame) && UwpClaimFrame(frame))
                        CenterFrameUWP(frame);
                }
                return pOrigSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
            }

            if (IsAppFrame(hWnd)) {
                if (!UwpIsTracked(hWnd)) {
                    RECT rc = {};
                    GetWindowRect(hWnd, &rc);
                    int w = (uFlags & SWP_NOSIZE) ? (rc.right - rc.left) : cx;
                    int h = (uFlags & SWP_NOSIZE) ? (rc.bottom - rc.top) : cy;

                    if (w >= 200 && h >= 200 && !IsFrameMaximized(hWnd) &&
                        UwpClaimFrame(hWnd)) {
                        HMONITOR hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
                        MONITORINFO mi = { sizeof(mi) };
                        if (GetMonitorInfo(hMon, &mi)) {
                            const RECT& wa = mi.rcWork;
                            const int x = wa.left + (wa.right - wa.left - w) / 2;
                            const int y = wa.top + (wa.bottom - wa.top - h) / 2 +
                                          g_centerOffsetY.load(std::memory_order_relaxed);
                            UwpSetCentered(hWnd, x, y);
                            uFlags &= ~SWP_NOMOVE;
                            return pOrigSetWindowPos(hWnd, hWndInsertAfter,
                                x, y, cx, cy, uFlags);
                        }
                    }
                } else if (!(uFlags & SWP_NOMOVE) && !IsFrameMaximized(hWnd)) {  // lv
                    int x, y;
                    if (UwpGraceTarget(hWnd, &x, &y))
                        return pOrigSetWindowPos(hWnd, hWndInsertAfter,
                            x, y, cx, cy, uFlags);
                }
            }
        }
    }

    // ── Regular window grace period (all processes) ──────────────────
    // Per m417z's review: instead of a shared array (not thread-safe), we
    // store only a timestamp on the HWND via SetProp and recompute the
    // centered position from the current window size here. This is
    // thread-safe because SetProp/GetProp are per-HWND, and recalculating
    // from the current size handles the case where the app resized the
    // window after ShowWindow but before the grace period expires.
    if (!(uFlags & SWP_NOMOVE) && g_graceAtom) {
        HANDLE prop = GetProp(hWnd, reinterpret_cast<LPCWSTR>(g_graceAtom));
        if (prop && IsZoomed(hWnd)) {
            // lv: a maximized window is never moved by the grace period.
            RemoveProp(hWnd, reinterpret_cast<LPCWSTR>(g_graceAtom));
        } else if (prop) {
            DWORD storedTick = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(prop));
            DWORD now        = static_cast<DWORD>(GetTickCount64());
            if (now - storedTick < static_cast<DWORD>(REG_GRACE_MS)) {
                // Grace period still active. Per m417z's review: apply the
                // original call first (with SWP_NOMOVE) so any resize the app
                // requests takes effect, then centre using the final size.
                // Without this order, CenterWindow would use the pre-resize
                // size and the position would be off when cx/cy change.
                pOrigSetWindowPos(hWnd, hWndInsertAfter,
                    X, Y, cx, cy, uFlags | SWP_NOMOVE);
                g_inHook = true;
                CenterWindow(hWnd);
                g_inHook = false;
                return TRUE;
            } else {
                // Grace period expired — remove the prop so future calls pass through.
                RemoveProp(hWnd, reinterpret_cast<LPCWSTR>(g_graceAtom));
            }
        }
    }

    return pOrigSetWindowPos(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

// ════════════════════════════════════════════════════════════════════════════
// UWP timer callback
// ════════════════════════════════════════════════════════════════════════════

// A frame too small at ShowWindow gets retry timers whose callback is mod
// code, so frames with timers left are recorded and Wh_ModUninit kills them.
static constexpr UINT_PTR kUwpTimerIds[] = {0xCF01, 0xCF02, 0xCF03, 0xCF04};
static constexpr UINT kUwpTimerDelays[] = {50, 150, 300, 500};

struct UwpPendingFrame {
    HWND frame;
    int timersLeft;
};
static std::vector<UwpPendingFrame> g_uwpPending;  // guarded by g_uwpLock

static void UwpTimerDone(HWND frame) {
    AcquireSRWLockExclusive(&g_uwpLock);
    for (size_t i = 0; i < g_uwpPending.size(); i++) {
        if (g_uwpPending[i].frame == frame) {
            if (--g_uwpPending[i].timersLeft <= 0)
                g_uwpPending.erase(g_uwpPending.begin() + i);
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_uwpLock);
}

static VOID CALLBACK UwpCenterTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    UwpTimerDone(hwnd);
    if (!IsWindow(hwnd) || !IsAppFrame(hwnd)) return;
    if (UwpIsTracked(hwnd)) return;

    RECT rc = {};
    GetWindowRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    if (w >= 200 && h >= 200 && !IsFrameMaximized(hwnd) && UwpClaimFrame(hwnd))
        CenterFrameUWP(hwnd);
}

static void UwpStartTimers(HWND frame) {
    int started = 0;
    for (size_t i = 0; i < ARRAYSIZE(kUwpTimerIds); i++)
        if (SetTimer(frame, kUwpTimerIds[i], kUwpTimerDelays[i], UwpCenterTimerProc))
            started++;
    if (!started) return;
    AcquireSRWLockExclusive(&g_uwpLock);
    bool found = false;
    for (auto& p : g_uwpPending) {
        if (p.frame == frame) {
            // Restarted timers replace the old ones, so the count resets.
            p.timersLeft = started;
            found = true;
            break;
        }
    }
    if (!found)
        g_uwpPending.push_back({frame, started});
    ReleaseSRWLockExclusive(&g_uwpLock);
}

// Runs proc on the window's thread and waits for it (as in taskbar-labels).
static UINT g_runFromWindowThreadMsg = 0;

struct RunFromWindowThreadParam {
    void (*proc)(HWND);
    HWND hwnd;
};

static LRESULT CALLBACK RunFromWindowThreadHook(int nCode, WPARAM wParam,
                                                LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const CWPSTRUCT* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (cwp->message == g_runFromWindowThreadMsg) {
            auto* p = reinterpret_cast<RunFromWindowThreadParam*>(cwp->lParam);
            p->proc(p->hwnd);
        }
    }
    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

static bool RunFromWindowThread(HWND hwnd, void (*proc)(HWND)) {
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        proc(hwnd);
        return true;
    }
    if (!g_runFromWindowThreadMsg) return false;
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RunFromWindowThreadHook,
                                   nullptr, tid);
    if (!hook) return false;
    RunFromWindowThreadParam param{proc, hwnd};
    SendMessageW(hwnd, g_runFromWindowThreadMsg, 0,
                 reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

static void UwpKillTimers(HWND frame) {
    for (UINT_PTR id : kUwpTimerIds)
        KillTimer(frame, id);
}

// ════════════════════════════════════════════════════════════════════════════
// Hook: ShowWindow — all processes
// ════════════════════════════════════════════════════════════════════════════

using ShowWindow_t = decltype(&ShowWindow);
static ShowWindow_t pOrigShowWindow = nullptr;

BOOL WINAPI HookedShowWindow(HWND hwnd, int nCmdShow) {
    bool lateNew = false;  // lv: see the visible-window case below.
    if (g_inHook) goto call_original;

    // ── UWP frame path ───────────────────────────────────────────────
    if (!IsWindowVisible(hwnd) && IsAppFrame(hwnd) &&
        (nCmdShow == SW_SHOW || nCmdShow == SW_SHOWNORMAL ||
         nCmdShow == SW_SHOWNOACTIVATE || nCmdShow == SW_SHOWDEFAULT))
    {
        bool uwpEnabled;
        {
            AcquireSRWLockShared(&g_srw);
            uwpEnabled = g_settings.centerUWP;
            ReleaseSRWLockShared(&g_srw);
        }

        if (uwpEnabled && !UwpIsTracked(hwnd)) {
            g_inHook = true;
            BOOL ret = pOrigShowWindow(hwnd, nCmdShow);

            if (!UwpIsTracked(hwnd)) {
                RECT rc = {};
                GetWindowRect(hwnd, &rc);
                int w = rc.right - rc.left;
                int h = rc.bottom - rc.top;

                if (w >= 200 && h >= 200) {
                    if (!IsFrameMaximized(hwnd) && UwpClaimFrame(hwnd)) {
                        CenterFrameUWP(hwnd);
                        // lv: maximize when the frame can be maximized (the
                        // restore position stays centered).
                        bool maximize;
                        {
                            AcquireSRWLockShared(&g_srw);
                            maximize = g_settings.maximizeResizable;
                            ReleaseSRWLockShared(&g_srw);
                        }
                        if (maximize && CanResizeWindow(hwnd))
                            pOrigShowWindow(hwnd, SW_MAXIMIZE);
                    }
                } else {
                    UwpStartTimers(hwnd);
                }
            }

            g_inHook = false;
            return ret;
        }
    }

    // ── Regular path: nCmdShow filter ─────────────────────────────────
    switch (nCmdShow) {
        case SW_SHOW: case SW_SHOWNORMAL: case SW_SHOWDEFAULT:
        case SW_SHOWNA: case SW_RESTORE:
            break;
        default:
            goto call_original;
    }

    // lv: some apps (Paint) create their main window already visible and call
    // ShowWindow afterwards. Such a window still gets the maximize, but only
    // in a process that has just started, so an old window shown again is
    // never touched.
    if (IsWindowVisible(hwnd)) {
        if ((nCmdShow != SW_SHOW && nCmdShow != SW_SHOWNORMAL && nCmdShow != SW_SHOWDEFAULT) ||
            !ProcessIsYoung() || GetProp(hwnd, reinterpret_cast<LPCWSTR>(g_centeredAtom)))
            goto call_original;
        lateNew = true;
    }

    // ── Slow path ─────────────────────────────────────────────────────
    {
        Settings s = GetSettingsSnapshot();
        wchar_t dlgClass[256] = {};
        GetClassNameW(hwnd, dlgClass, 256);

        // ── Dialog path ───────────────────────────────────────────────
        if (!lateNew && s.centerDialogs &&
            IsTopLevelDialogWindow(hwnd, dlgClass) &&
            !IsBlocklisted(hwnd, s, dlgClass))
        {
            HWND dlgOwner = GetWindow(hwnd, GW_OWNER);
            if (dlgOwner) {
                wchar_t ownerClass[16] = {};
                GetClassNameW(dlgOwner, ownerClass, 16);
                if (wcscmp(ownerClass, L"#32770") == 0) goto call_original;
            }

            g_inHook = true;
            BOOL result = pOrigShowWindow(hwnd, nCmdShow);
            CenterWindowWithGrace(hwnd);
            g_inHook = false;
            return result;
        }

        // ── Regular window path ───────────────────────────────────────
        if (ShouldHandleWindow(hwnd, s, dlgClass)) {
            if (lateNew && !(s.maximizeResizable && CanResizeWindow(hwnd)))
                goto call_original;  // lv: a visible window is only maximized, never moved.
            const bool alreadyCentered =
                GetProp(hwnd, reinterpret_cast<LPCWSTR>(g_centeredAtom)) != nullptr;

            if (!alreadyCentered)
                SetProp(hwnd, reinterpret_cast<LPCWSTR>(g_centeredAtom),
                        reinterpret_cast<HANDLE>(1));

            g_inHook = true;

            // lv: a new window that can be maximized opens maximized, from a
            // centered restore position. Only for activating shows (SW_SHOWNA
            // and SW_RESTORE keep the original behavior).
            if (!alreadyCentered && s.maximizeResizable && CanResizeWindow(hwnd) &&
                (nCmdShow == SW_SHOW || nCmdShow == SW_SHOWNORMAL || nCmdShow == SW_SHOWDEFAULT)) {
                CenterWindow(hwnd);
                BOOL result = pOrigShowWindow(hwnd, SW_SHOWMAXIMIZED);
                g_inHook = false;
                return result;
            }

            if (s.fadeTrickEnabled) {
                DWORD origExStyle = static_cast<DWORD>(GetWindowLong(hwnd, GWL_EXSTYLE));
                bool wasLayered = (origExStyle & WS_EX_LAYERED) != 0;
                BYTE origAlpha  = 255;
                bool fadeApplied = false;

                if (!wasLayered) {
                    SetWindowLong(hwnd, GWL_EXSTYLE, origExStyle | WS_EX_LAYERED);
                    SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);
                    fadeApplied = true;
                } else {
                    COLORREF key = 0; DWORD flags = 0;
                    if (GetLayeredWindowAttributes(hwnd, &key, &origAlpha, &flags)) {
                        SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);
                        fadeApplied = true;
                    }
                }

                BOOL result = pOrigShowWindow(hwnd, nCmdShow);
                if (!alreadyCentered) ResizeWindow(hwnd, s);

                if (!alreadyCentered)
                    CenterWindowWithGrace(hwnd);
                else
                    CenterWindow(hwnd);

                if (fadeApplied) {
                    auto* d = new (std::nothrow) FadeRestoreData{
                        hwnd, origExStyle, origAlpha,
                        static_cast<DWORD>(s.fadeDelayMs)
                    };
                    if (d) {
                        HANDLE thread = CreateThread(nullptr, 0,
                            FadeRestoreThread, d, 0, nullptr);
                        if (thread) TrackFadeThread(thread);
                        else {
                            if (wasLayered) SetLayeredWindowAttributes(hwnd, 0, origAlpha, LWA_ALPHA);
                            else SetWindowLong(hwnd, GWL_EXSTYLE, origExStyle);
                            delete d;
                        }
                    } else {
                        if (wasLayered) SetLayeredWindowAttributes(hwnd, 0, origAlpha, LWA_ALPHA);
                        else SetWindowLong(hwnd, GWL_EXSTYLE, origExStyle);
                    }
                }

                g_inHook = false;
                return result;
            } else {
                if (!alreadyCentered) ResizeWindow(hwnd, s);

                if (!alreadyCentered)
                    CenterWindowWithGrace(hwnd);
                else
                    CenterWindow(hwnd);

                g_inHook = false;
            }
        }
    }

call_original:
    return pOrigShowWindow(hwnd, nCmdShow);
}

// ════════════════════════════════════════════════════════════════════════════
// Mod lifecycle
// ════════════════════════════════════════════════════════════════════════════

static void CacheExeName() {
    wchar_t path[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring full(path);
    const auto slash = full.find_last_of(L"\\/");
    g_thisExeName = ToLower(
        slash != std::wstring::npos ? full.substr(slash + 1) : full);
}

BOOL Wh_ModInit() {
    CacheExeName();
    g_isExplorer     = (g_thisExeName == L"explorer.exe");
    g_isAppFrameHost = (g_thisExeName == L"applicationframehost.exe");

    if (IsInternallyExcluded()) {
        Wh_Log(L"Center New Windows: skipped (excluded: %s)",
               g_thisExeName.c_str());
        return FALSE;
    }

    g_centeredAtom = GlobalAddAtomW(L"Wh_CenterNewWindows_v1");
    if (!g_centeredAtom) {
        Wh_Log(L"Center New Windows: failed to register centered atom");
        return FALSE;
    }

    g_graceAtom = GlobalAddAtomW(L"Wh_CenterNewWindows_Grace_v1");
    if (!g_graceAtom) {
        Wh_Log(L"Center New Windows: failed to register grace atom");
        GlobalDeleteAtom(g_centeredAtom);
        g_centeredAtom = 0;
        return FALSE;
    }

    LoadSettings();

    g_fadeStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_runFromWindowThreadMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(ShowWindow),
            reinterpret_cast<void*>(HookedShowWindow),
            reinterpret_cast<void**>(&pOrigShowWindow)))
    {
        Wh_Log(L"Center New Windows: failed to hook ShowWindow");
        GlobalDeleteAtom(g_graceAtom);   g_graceAtom = 0;
        GlobalDeleteAtom(g_centeredAtom); g_centeredAtom = 0;
        return FALSE;
    }

    if (!Wh_SetFunctionHook(
            reinterpret_cast<void*>(::SetWindowPos),
            reinterpret_cast<void*>(HookedSetWindowPos),
            reinterpret_cast<void**>(&pOrigSetWindowPos)))
    {
        Wh_Log(L"Center New Windows: failed to hook SetWindowPos");
        GlobalDeleteAtom(g_graceAtom);   g_graceAtom = 0;
        GlobalDeleteAtom(g_centeredAtom); g_centeredAtom = 0;
        return FALSE;
    }

    Wh_Log(L"Center New Windows v" WH_MOD_VERSION L": ready (process: %s)",
           g_thisExeName.c_str());
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    Wh_Log(L"Center New Windows: settings reloaded");
}

void Wh_ModUninit() {
    // Pending fades restore their windows right away.
    if (g_fadeStopEvent) SetEvent(g_fadeStopEvent);
    std::vector<HANDLE> fadeThreads;
    {
        std::lock_guard<std::mutex> lock(g_fadeThreadsMutex);
        fadeThreads.swap(g_fadeThreads);
    }
    for (HANDLE h : fadeThreads) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
    }
    if (g_fadeStopEvent) {
        CloseHandle(g_fadeStopEvent);
        g_fadeStopEvent = nullptr;
    }

    // Killed on each frame's own thread, so a callback already running
    // finishes first.
    std::vector<UwpPendingFrame> pending;
    AcquireSRWLockExclusive(&g_uwpLock);
    pending.swap(g_uwpPending);
    memset(g_uwpTracked, 0, sizeof(g_uwpTracked));
    ReleaseSRWLockExclusive(&g_uwpLock);
    for (const auto& p : pending)
        if (IsWindow(p.frame))
            RunFromWindowThread(p.frame, UwpKillTimers);

    if (g_graceAtom) {
        GlobalDeleteAtom(g_graceAtom);
        g_graceAtom = 0;
    }
    if (g_centeredAtom) {
        GlobalDeleteAtom(g_centeredAtom);
        g_centeredAtom = 0;
    }
    Wh_Log(L"Center New Windows: unloaded");
}
