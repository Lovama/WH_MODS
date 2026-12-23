// ==WindhawkMod==
// @id              desktop-marquee-fade-lv
// @name            Desktop Marquee (lv)
// @description     Retângulo de seleção da área de trabalho na sua cor de destaque, com fade suave ao soltar
// @version         1.0.0-lv.11
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @compilerOptions -luser32 -lgdi32 -ldwmapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Desktop Marquee (lv)

O retângulo de seleção da área de trabalho passa a usar a **cor de destaque
do Windows** (a mesma do Explorer) e some com um **fade suave** quando você
solta o botão do mouse.

- A cor acompanha o destaque do Windows sozinha; dá para escolher outra nas
  configurações.
- Só a área de trabalho muda: o resto do Windows continua com as cores dele.

Baseado no Desktop Marquee Fade, de angel_lov.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- speed: 100
  $name: Animation Speed (%)
  $description: Animation speed in percent (50-500). Default is 100.
- duration: 150
  $name: Animation Duration (ms)
  $description: Animation duration in milliseconds (100-2000). Default is 300.
- delay: 300
  $name: Delay before fading (ms)
  $name:pt-BR: Atraso antes de sumir (ms)
  $description: After you release the mouse, the rectangle stays still this long before it starts to fade (0-2000).
  $description:pt-BR: Depois de soltar o mouse, o retângulo fica parado esse tempo antes de começar a sumir (0 a 2000).
- initial_alpha: 90
  $name: Manual Initial Opacity
  $description: Starting opacity (1-255). Only used if Auto-calculate Opacity is disabled. Default is 90.
- auto_calc_opacity: false
  $name: Auto-calculate Opacity
  $description: Automatically sets starting opacity based on speed and duration settings.
- accelerate_if_covered: true
  $name: Accelerate if covered
  $description: Speeds up the fade 4x whenever another window is in the foreground.
- single_instance: false
  $name: Single Instance Only
  $description: If ON, only one fading rectangle can be active at a time.
- use_custom_color: false
  $name: Use Custom Colors
  $description: Overrides the fade overlay's fill and border colors with the values below. Off uses your Windows accent color for the drag rectangle and its fade.
- custom_fill_color: "9E47BA"
  $name: Custom Fill Color (HEX)
  $description: Hex fill color for the fade overlay (e.g. 783838).
- custom_border_color: "9E47BA"
  $name: Custom Border Color (HEX)
  $description: Hex border color for the fade overlay (e.g. FF8F8F).
*/
// ==/WindhawkModSettings==

#include <map>
// ==lv-shared lv-relogio== (tools/shared.py copia shared/lv-relogio.h; editar lá, não aqui)
// lv: the 180 Hz clock. Wait() returns once per compositor frame (the monitor's
// rate, vsync), for animation loops that run on a thread of their own.
// DCompositionWaitForCompositorClock can return at once (seen in windhawk.exe and
// in Smooth Cursor: 1939 "fps"): a frame that comes back under 3 ms after the
// previous one waits for the composition with DwmFlush instead. The 3 ms are
// counted from the previous frame, not from the start of the wait, so a frame
// with long work and a legitimately short wait is not held back.
// Never call Wait() on a thread that owns windows or hooks that must stay
// responsive (Explorer's STA, a low-level mouse hook): it blocks.
#include <dwmapi.h>

struct LvFrameClock {
    LARGE_INTEGER last{};

    // Waits for the next frame. false: stop was signalled (stop may be null).
    bool Wait(HANDLE stop = nullptr, DWORD timeoutMs = 100) {
        using WaitClock = DWORD(WINAPI*)(UINT, const HANDLE*, DWORD);
        static const WaitClock waitClock = [] {
            HMODULE dcomp = GetModuleHandleW(L"dcomp.dll");
            if (!dcomp) dcomp = LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            return dcomp ? reinterpret_cast<WaitClock>(GetProcAddress(dcomp, "DCompositionWaitForCompositorClock"))
                         : nullptr;
        }();
        static const LONGLONG freq = [] {
            LARGE_INTEGER f;
            QueryPerformanceFrequency(&f);
            return f.QuadPart;
        }();
        bool flush = !waitClock;
        if (waitClock) {
            const DWORD r = stop ? waitClock(1, &stop, timeoutMs) : waitClock(0, nullptr, timeoutMs);
            if (stop && r == WAIT_OBJECT_0) return false;
            LARGE_INTEGER now;
            QueryPerformanceCounter(&now);
            flush = last.QuadPart && (now.QuadPart - last.QuadPart) * 1000 < 3 * freq;
        }
        if (flush) {
            DwmFlush();
            if (stop && WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) return false;
        }
        QueryPerformanceCounter(&last);
        return true;
    }
    // After an idle stretch (optional: a frame long after the last one never flushes).
    void Reset() { last.QuadPart = 0; }
};
// ==/lv-shared lv-relogio==
#include <atomic>
#include <algorithm>
#include <cmath>
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
// ==lv-shared lv-quadros== (tools/shared.py copia shared/lv-quadros.h; editar lá, não aqui)
// lv: frame meter. Begin() when a frame's work starts, End() after its
// Commit/Present, Report() when the animation or the card ends. Report writes
// one line to %LOCALAPPDATA%\lv-quadros.log (tools/verify.sh and saude.py show it):
//   <date> <time> <mod> <what>: N quadros, ritmo X ms (Y fps), pior Z ms, K acima de 1,5 quadro;
//   trabalho X ms, pior Z ms
// The pace counts only frames that follow one another (a gap under 100 ms): a
// glass card redraws when the screen behind it changes, not on a fixed clock
// (a live wallpaper at 50 fps gives 50 fps), so for glass the number that says
// "180 Hz safe" is the work: under one frame (5.6 ms).
// "acima de 1,5 quadro" are the drops; "trabalho" is what the frame cost the
// thread (a slow Commit shows here: the DWM takes 30 frames/s from a process
// without the foreground window).
struct LvFrameMeter {
    LARGE_INTEGER freq{}, last{}, begin{};
    int frames = 0, paced = 0, slow = 0;
    double sumGap = 0, worstGap = 0, sumWork = 0, worstWork = 0;

    static double Now(LARGE_INTEGER f) {
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t);
        return t.QuadPart * 1000.0 / f.QuadPart;
    }
    void Begin() {
        if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&begin);
    }
    void End() {
        if (!begin.QuadPart) return;
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        const double work = (now.QuadPart - begin.QuadPart) * 1000.0 / freq.QuadPart;
        sumWork += work;
        if (work > worstWork) worstWork = work;
        if (last.QuadPart) {
            const double gap = (begin.QuadPart - last.QuadPart) * 1000.0 / freq.QuadPart;
            if (gap < 100.0) {
                paced++;
                sumGap += gap;
                if (gap > worstGap) worstGap = gap;
                if (gap > 1.5 * Period()) slow++;
            }
        }
        last = begin;
        begin.QuadPart = 0;
        frames++;
    }
    static double Period() {
        static double period = [] {
            DWM_TIMING_INFO info{sizeof(info)};
            LARGE_INTEGER f;
            QueryPerformanceFrequency(&f);
            if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &info)) && info.qpcRefreshPeriod)
                return info.qpcRefreshPeriod * 1000.0 / f.QuadPart;
            return 1000.0 / 180.0;
        }();
        return period;
    }
    void Report(const wchar_t* what) {
        if (frames >= 10) {
            wchar_t path[MAX_PATH];
            if (ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-quadros.log", path, MAX_PATH)) {
                HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                          OPEN_ALWAYS, 0, nullptr);
                if (file != INVALID_HANDLE_VALUE) {
                    SYSTEMTIME t;
                    GetLocalTime(&t);
                    const double gap = paced ? sumGap / paced : 0, work = sumWork / frames;
                    wchar_t text[400];
                    int n = swprintf(text, 400,
                                     L"%04u-%02u-%02u %02u:%02u:%02u %s %s: %d quadros, ritmo %.2f ms (%.0f fps), "
                                     L"pior %.2f ms, %d acima de 1,5 quadro; trabalho %.2f ms, pior %.2f ms\r\n",
                                     t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, WH_MOD_ID, what,
                                     frames, gap, gap > 0 ? 1000.0 / gap : 0.0, worstGap, slow, work, worstWork);
                    char utf8[1200];
                    int bytes = n > 0 ? WideCharToMultiByte(CP_UTF8, 0, text, n, utf8, sizeof(utf8), nullptr, nullptr)
                                      : 0;
                    DWORD written;
                    if (bytes > 0) WriteFile(file, utf8, bytes, &written, nullptr);
                    CloseHandle(file);
                }
            }
            Wh_Log(L"%s: %d quadros, pior ritmo %.2f ms, %d acima de 1,5 quadro, pior trabalho %.2f ms", what, frames,
                   worstGap, slow, worstWork);
        }
        *this = LvFrameMeter{};
    }
};
// ==/lv-shared lv-quadros==

struct AnimPayload {
    RECT rc;
};

std::atomic<int>  g_settingSpeed{100};
std::atomic<int>  g_settingDuration{300};
std::atomic<int>  g_settingDelay{300};  // lv.6: the rectangle stays still this long before fading.
std::atomic<int>  g_settingInitialAlpha{90};
std::atomic<bool> g_settingAutoCalcAlpha{false};
std::atomic<bool> g_settingAccelerateIfCovered{true};
std::atomic<bool> g_settingSingleInstance{false};
std::atomic<bool> g_settingUseCustomColor{false};
std::atomic<DWORD> g_settingCustomFillColor{0x8C8C8C};
std::atomic<DWORD> g_settingCustomBorderColor{0xB4B4B4};

HWND   g_hManagerWnd = NULL;
HHOOK  g_hMouseHook  = NULL;
HANDLE g_hThread     = NULL;
DWORD  g_dwThreadId  = 0;
// lv.5: the hook has a thread of its own that does nothing else. While a
// low-level hook's thread doesn't answer, Windows holds every mouse event of
// the whole system (up to its timeout, ~300-500 ms each): the pre-check below
// (WindowFromPoint sends WM_NCHITTEST to the window under the pointer and
// waits for its thread) ran on the hook's thread, so a hung window there made
// the mouse crawl. Now only the windows' thread waits.
HANDLE g_hHookThread   = NULL;
DWORD  g_dwHookThreadId = 0;

POINT g_dragStart = {0};
std::atomic<bool> g_isDragging{false};
std::atomic<bool> g_isStartPointValid{false};

HWND g_hCachedDesktopTopLevel  = NULL;
HWND g_hCachedSysListView32    = NULL;

#define TIMER_ID_FADE        1
#define WM_START_ANIMATION   (WM_USER + 1)
#define WM_PRECHECK_START    (WM_USER + 2)
#define WM_FADE_TICK         (WM_USER + 3)

// The animation border starts at this alpha rather than fully opaque.
// The live drag marquee is visually softer than a flat 255 border, so
// starting fully solid produced a visible "pop" at mouse-up. 190 keeps
// the handoff seamless.
constexpr int kAnimBorderStartAlpha = 190;

// lv: the fade follows the compositor clock (one step per monitor refresh,
// 180 Hz here) instead of a 16 ms timer, and its opacity comes from the time
// since it started, slow-fast-slow (cubic ease-in-out).
struct AnimState {
    LONGLONG startQpc;
    double durationMs;
};
std::map<HWND, AnimState> g_animations;
std::atomic<int> g_fadeCount{0};
std::atomic<bool> g_fadeTickPending{false};
HANDLE g_fadeWake = NULL;
HANDLE g_fadeStop = NULL;
HANDLE g_fadeThread = NULL;

double FadeNowMs() {
    static LARGE_INTEGER freq = [] { LARGE_INTEGER f; QueryPerformanceFrequency(&f); return f; }();
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return now.QuadPart * 1000.0 / freq.QuadPart;
}

double EaseInOutCubic(double t) {
    t = t < 0.0 ? 0.0 : (t > 1.0 ? 1.0 : t);
    return t < 0.5 ? 4.0 * t * t * t : 1.0 - pow(-2.0 * t + 2.0, 3.0) / 2.0;
}

// Wakes once per compositor frame while a fade runs and asks the worker
// thread (which also owns the low-level mouse hook, so it must never wait
// on the clock itself) to step the fades.
DWORD WINAPI FadeTickerProc(LPVOID) {
    LvFrameClock clock;  // lv: the shared 180 Hz clock (shared/lv-relogio.h).
    HANDLE idle[2] = {g_fadeStop, g_fadeWake};
    for (;;) {
        if (g_fadeCount.load() == 0) {
            if (WaitForMultipleObjects(2, idle, FALSE, INFINITE) == WAIT_OBJECT_0) break;
            continue;
        }
        if (!clock.Wait(g_fadeStop)) break;
        // lv.11: a post that fails must not leave the tick pending, or the fade would stop there forever.
        if (!g_fadeTickPending.exchange(true) &&
            !(g_hManagerWnd && PostMessageW(g_hManagerWnd, WM_FADE_TICK, 0, 0)))
            g_fadeTickPending.store(false);
    }
    return 0;
}

// One step of every running fade; returns when done. Runs on the worker thread.
[[clang::no_destroy]] LvFrameMeter g_meter;  // lv: each fade, in lv-quadros.log.

void StepFades() {
    g_meter.Begin();
    double now = FadeNowMs();
    bool covered = false;
    if (g_settingAccelerateIfCovered.load()) {
        HWND fg = GetForegroundWindow();
        if (fg) {
            HWND hRoot = GetAncestor(fg, GA_ROOT);
            wchar_t cls[64];
            covered = GetClassNameW(hRoot, cls, 64) && wcscmp(cls, L"Progman") != 0 &&
                      wcscmp(cls, L"WorkerW") != 0;
        }
    }
    for (auto it = g_animations.begin(); it != g_animations.end();) {
        AnimState& st = it->second;
        double elapsed = now - st.startQpc / 1000.0;
        // lv.6: a window came over the desktop during the delay: no more waiting.
        if (covered && elapsed < 0) {
            st.startQpc = (LONGLONG)(now * 1000.0);
            elapsed = 0;
        }
        // A window came over the desktop: finish within about 5 frames.
        if (covered && st.durationMs - elapsed > 28.0) st.durationMs = elapsed + 28.0;
        double t = st.durationMs > 0 ? elapsed / st.durationMs : 1.0;
        // lv.7: during the delay t is negative; unclamped, 1 - EaseInOutCubic(t) went far above 1 and the
        // BYTE wrapped, so the rectangle showed a random opacity from 0 ms (seen by the owner 19/12).
        if (t < 0.0) t = 0.0;
        if (t >= 1.0) {
            DestroyWindow(it->first);
            it = g_animations.erase(it);
            continue;
        }
        BYTE alpha = (BYTE)lround(255.0 * (1.0 - EaseInOutCubic(t)));
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        UpdateLayeredWindow(it->first, NULL, NULL, NULL, NULL, NULL, 0, &blend, ULW_ALPHA);
        ++it;
    }
    g_fadeCount.store((int)g_animations.size());
    g_meter.End();
    if (g_animations.empty()) g_meter.Report(L"fade");
}

// ---------------------------------------------------------------------------
// lv: accent color
// ---------------------------------------------------------------------------
// The live drag rectangle is drawn by the desktop's list view (comctl32) in
// the system highlight color. comctl32 is told the accent color instead
// (only comctl32, so nothing else in Explorer changes), and the fade uses the
// same color, so the handoff at mouse-up keeps the same purple. The accent is
// read like File Explorer's selection reads it (DWM colorization).

using GetSysColor_t = decltype(&GetSysColor);
using GetSysColorBrush_t = decltype(&GetSysColorBrush);
GetSysColor_t GetSysColor_orig = nullptr;
GetSysColorBrush_t GetSysColorBrush_orig = nullptr;

std::atomic<bool> g_accentOn{false};
std::atomic<COLORREF> g_accent{RGB(0, 120, 215)};
std::atomic<HBRUSH> g_accentBrush{nullptr};

// Tema (lv): HKCU\Software\Lovama\Tema, gravado pelo mod Tema (lv) enquanto ele roda
// (docs/CONEXOES.md). Sem ele, o valor de sempre.
DWORD LvThemeValue(const wchar_t* name, DWORD fallback) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Lovama\\Tema", name, RRF_RT_REG_DWORD, nullptr, &value,
                        &size) == ERROR_SUCCESS
               ? value
               : fallback;
}

COLORREF ReadAccentColor() {
    if (const DWORD theme = LvThemeValue(L"Accent", 0xFFFFFFFF); theme != 0xFFFFFFFF)
        return RGB((theme >> 16) & 0xFF, (theme >> 8) & 0xFF, theme & 0xFF);
    DWORD color = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque)) && (color >> 24)) {
        return RGB((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
    }
    return GetSysColor_orig ? GetSysColor_orig(COLOR_HIGHLIGHT)
                            : GetSysColor(COLOR_HIGHLIGHT);
}

// Whether a caller is comctl32 (either version), cached per module.
std::atomic<HMODULE> g_comctlModules[4];
std::atomic<HMODULE> g_otherModules[16];
std::atomic<unsigned> g_otherNext{0};

bool IsComctlCaller(void* returnAddress) {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            (LPCWSTR)returnAddress, &module) ||
        !module) {
        return false;
    }
    for (auto& known : g_comctlModules) {
        if (known.load(std::memory_order_relaxed) == module) return true;
    }
    for (auto& known : g_otherModules) {
        if (known.load(std::memory_order_relaxed) == module) return false;
    }
    WCHAR path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(module, path, MAX_PATH);
    const bool comctl = length >= 13 && length < MAX_PATH &&
                        _wcsicmp(path + length - 13, L"\\comctl32.dll") == 0;
    if (comctl) {
        for (auto& slot : g_comctlModules) {
            HMODULE empty = nullptr;
            if (slot.compare_exchange_strong(empty, module)) break;
        }
    } else {
        g_otherModules[g_otherNext++ % 16].store(module);
    }
    return comctl;
}

// Another mod can hook GetSysColor on top of this one (translucent-windows-lv
// does in explorer). Then the direct caller is that mod, not comctl32, so
// also look a few frames further up the stack.
bool IsComctlCallStack(void* returnAddress) {
    if (IsComctlCaller(returnAddress)) return true;
    void* frames[5] = {};
    const USHORT count = RtlCaptureStackBackTrace(1, 5, frames, nullptr);
    for (USHORT i = 0; i < count; i++) {
        if (frames[i] && frames[i] != returnAddress &&
            IsComctlCaller(frames[i])) {
            return true;
        }
    }
    return false;
}

bool IsSelectionColor(int index) {
    return index == COLOR_HIGHLIGHT || index == COLOR_HOTLIGHT;
}

COLORREF WINAPI GetSysColor_hook(int index) {
    if (IsSelectionColor(index) && g_accentOn.load() &&
        IsComctlCallStack(__builtin_return_address(0))) {
        return g_accent.load();
    }
    return GetSysColor_orig(index);
}

HBRUSH WINAPI GetSysColorBrush_hook(int index) {
    if (IsSelectionColor(index) && g_accentOn.load() &&
        IsComctlCallStack(__builtin_return_address(0))) {
        if (HBRUSH brush = g_accentBrush.load()) return brush;
    }
    return GetSysColorBrush_orig(index);
}

// The desktop list view, if this process has it.
HWND GetRealDesktopListView(HWND* outDesktopTopLevel);

// comctl32 keeps the system colors it uses, read again on WM_SYSCOLORCHANGE.
void RefreshListViewColors() {
    HWND listView = GetRealDesktopListView(nullptr);
    DWORD processId = 0;
    if (listView) GetWindowThreadProcessId(listView, &processId);
    if (listView && processId == GetCurrentProcessId()) {
        SendMessageTimeoutW(listView, WM_SYSCOLORCHANGE, 0, 0,
                            SMTO_ABORTIFHUNG | SMTO_NORMAL, 200, nullptr);
    }
}

// Reads the accent; when it changed, comctl32 and the fade take it.
void UpdateAccentColor(bool force) {
    const COLORREF accent = ReadAccentColor();
    if (!force && accent == g_accent.load() && g_accentBrush.load()) return;
    g_accent.store(accent);
    // The old brush may still be held by comctl32: it's kept, not deleted.
    g_accentBrush.store(CreateSolidBrush(accent));
    if (g_accentOn.load()) RefreshListViewColors();
}

// ---------------------------------------------------------------------------
// Color helpers
// ---------------------------------------------------------------------------

COLORREF GetTargetFillColor() {
    if (g_settingUseCustomColor.load()) {
        DWORD hex = g_settingCustomFillColor.load();
        return RGB((hex >> 16) & 0xFF, (hex >> 8) & 0xFF, hex & 0xFF);
    }
    return g_accent.load();  // lv: the same color as the live rectangle.
}

COLORREF GetTargetBorderColor() {
    if (g_settingUseCustomColor.load()) {
        DWORD hex = g_settingCustomBorderColor.load();
        return RGB((hex >> 16) & 0xFF, (hex >> 8) & 0xFF, hex & 0xFF);
    }
    return g_accent.load();
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

int CalculateSmartAlpha(int speed, int duration) {
    // Perceptually what matters is how long the marquee actually stays visible:
    //   actualDuration = duration * 100 / speed
    // A short flash needs more initial punch; a long linger looks better dimmer.
    int actualDuration = (duration * 100) / speed;
    if (actualDuration < 16) actualDuration = 16;

    // Anchor: at the defaults (speed=100, duration=300) this returns ~90,
    // matching the manual default so toggling auto-calc changes nothing.
    const double kRefMs    = 300.0;
    const double kRefAlpha = 90.0;
    double scale      = std::sqrt(kRefMs / (double)actualDuration);
    double calculated = kRefAlpha * scale;
    return std::max(30, std::min(150, (int)lround(calculated)));
}

DWORD ParseHexColor(PCWSTR hexStr) {
    if (!hexStr) return 0;
    const wchar_t* p = hexStr;
    while (*p == L' ' || *p == L'\t') p++;
    if      (p[0] == L'0' && (p[1] == L'x' || p[1] == L'X')) p += 2;
    else if (p[0] == L'#') p += 1;
    return wcstoul(p, nullptr, 16);
}

DWORD ParseHexColorOrDefault(PCWSTR hexStr, DWORD defaultValue) {
    // Wh_GetStringSetting returns L"" (not NULL) for unset fields; an empty
    // string would silently parse to 0 (black) without this guard.
    if (!hexStr || hexStr[0] == L'\0') return defaultValue;
    return ParseHexColor(hexStr);
}

void LoadSettings() {
    g_settingSpeed.store(
        std::max(50, std::min(500, Wh_GetIntSetting(L"speed"))));
    g_settingDuration.store(
        std::max(100, std::min(2000, Wh_GetIntSetting(L"duration"))));
    g_settingInitialAlpha.store(
        std::max(1, std::min(255, Wh_GetIntSetting(L"initial_alpha"))));
    g_settingDelay.store(std::max(0, std::min(2000, Wh_GetIntSetting(L"delay"))));
    g_settingAutoCalcAlpha.store(
        Wh_GetIntSetting(L"auto_calc_opacity") != 0);
    g_settingAccelerateIfCovered.store(
        Wh_GetIntSetting(L"accelerate_if_covered") != 0);
    g_settingSingleInstance.store(
        Wh_GetIntSetting(L"single_instance") != 0);
    g_settingUseCustomColor.store(
        Wh_GetIntSetting(L"use_custom_color") != 0);

    // RAII: auto-frees the string on scope exit.
    WindhawkUtils::StringSetting fillStr =
        WindhawkUtils::StringSetting::make(L"custom_fill_color");
    g_settingCustomFillColor.store(
        ParseHexColorOrDefault(fillStr.get(), 0x8C8C8C));

    WindhawkUtils::StringSetting borderStr =
        WindhawkUtils::StringSetting::make(L"custom_border_color");
    g_settingCustomBorderColor.store(
        ParseHexColorOrDefault(borderStr.get(), 0xB4B4B4));
}

// ---------------------------------------------------------------------------
// Painting
// ---------------------------------------------------------------------------

void PaintMarqueeDIB(HWND hwnd, int width, int height,
                     int alphaBorder, int alphaFill, int borderThickness) {
    HDC hdcScreen = GetDC(NULL);
    HDC hdcMem    = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi        = {0};
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       = width;
    bmi.bmiHeader.biHeight      = -height;  // top-down
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biBitCount    = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void*   pBits     = nullptr;
    HBITMAP hBitmap   = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS,
                                         &pBits, NULL, 0);
    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hdcMem, hBitmap);

    if (pBits) {
        COLORREF fillCol   = GetTargetFillColor();
        COLORREF borderCol = GetTargetBorderColor();

        BYTE fillR = GetRValue(fillCol),   fillG = GetGValue(fillCol),   fillB = GetBValue(fillCol);
        BYTE borR  = GetRValue(borderCol), borG  = GetGValue(borderCol), borB  = GetBValue(borderCol);

        // Clamp border thickness so a tiny rect never becomes all border.
        int bt    = borderThickness;
        int maxBt = std::max(1, std::min(width, height) / 2);
        bt = std::max(1, std::min(bt, maxBt));

        DWORD* pixels = (DWORD*)pBits;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                bool isBorder = (x < bt || x >= width - bt ||
                                 y < bt || y >= height - bt);
                if (isBorder) {
                    BYTE r = (borR * alphaBorder) / 255;
                    BYTE g = (borG * alphaBorder) / 255;
                    BYTE b = (borB * alphaBorder) / 255;
                    pixels[y * width + x] =
                        ((DWORD)alphaBorder << 24) | (r << 16) | (g << 8) | b;
                } else {
                    BYTE r = (fillR * alphaFill) / 255;
                    BYTE g = (fillG * alphaFill) / 255;
                    BYTE b = (fillB * alphaFill) / 255;
                    pixels[y * width + x] =
                        ((DWORD)alphaFill << 24) | (r << 16) | (g << 8) | b;
                }
            }
        }

        POINT        ptSrc  = {0, 0};
        SIZE         szWnd  = {width, height};
        BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd, hdcScreen, NULL, &szWnd,
                            hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
    }

    SelectObject(hdcMem, hOldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(NULL, hdcScreen);
}

// ---------------------------------------------------------------------------
// Overlay window — one per active animation
// ---------------------------------------------------------------------------

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg,
                                 WPARAM wParam, LPARAM lParam) {
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Desktop list-view discovery
// ---------------------------------------------------------------------------

HWND GetRealDesktopListView(HWND* outDesktopTopLevel) {
    HWND hProgman      = FindWindowW(L"Progman", L"Program Manager");
    HWND hDesktopDefView =
        FindWindowExW(hProgman, NULL, L"SHELLDLL_DefView", NULL);

    if (hDesktopDefView) {
        if (outDesktopTopLevel) *outDesktopTopLevel = hProgman;
    } else {
        HWND hWorkerW = NULL;
        while ((hWorkerW = FindWindowExW(NULL, hWorkerW,
                                        L"WorkerW", NULL)) != NULL) {
            hDesktopDefView =
                FindWindowExW(hWorkerW, NULL, L"SHELLDLL_DefView", NULL);
            if (hDesktopDefView) {
                if (outDesktopTopLevel) *outDesktopTopLevel = hWorkerW;
                break;
            }
        }
    }
    if (!hDesktopDefView) return NULL;
    return FindWindowExW(hDesktopDefView, NULL, L"SysListView32", L"FolderView");
}

// ---------------------------------------------------------------------------
// Manager window — receives posted messages from the hook thread
// ---------------------------------------------------------------------------

LRESULT CALLBACK ManagerWndProc(HWND hwnd, UINT msg,
                                 WPARAM wParam, LPARAM lParam) {
    if (msg == WM_PRECHECK_START) {
        POINT* ppt = (POINT*)lParam;
        // lv: a changed accent is taken before this drag draws anything.
        UpdateAccentColor(false);

        g_hCachedSysListView32 =
            GetRealDesktopListView(&g_hCachedDesktopTopLevel);
        bool isValid = false;

        if (g_hCachedSysListView32 && g_hCachedDesktopTopLevel) {
            RECT rcDesktop;
            GetWindowRect(g_hCachedSysListView32, &rcDesktop);

            if (PtInRect(&rcDesktop, *ppt)) {
                // rcDesktop spans the whole screen regardless of covering
                // windows, so confirm the desktop is actually topmost here.
                HWND hwndAt     = WindowFromPoint(*ppt);
                HWND hRootAt    = hwndAt ? GetAncestor(hwndAt, GA_ROOT) : NULL;

                if (hRootAt == g_hCachedDesktopTopLevel) {
                    DWORD sysListViewPid = 0;
                    GetWindowThreadProcessId(g_hCachedSysListView32,
                                             &sysListViewPid);

                    // Only the explorer.exe that owns the desktop SysListView32
                    // should spawn an overlay. Any other instance must bail so
                    // it doesn't produce a duplicate animation for the same drag.
                    // In-process LVM_HITTEST via SendMessage is also only reliable
                    // from the owning process.
                    if (sysListViewPid != GetCurrentProcessId()) {
                        // Not our SysListView32 — skip entirely.
                        isValid = false;
                    } else {
                        LVHITTESTINFO lvhti;
                        ZeroMemory(&lvhti, sizeof(lvhti));
                        lvhti.pt = *ppt;
                        ScreenToClient(g_hCachedSysListView32, &lvhti.pt);
                        DWORD_PTR dwResult = 0;

                        bool isOnIcon = false;
                        if (SendMessageTimeoutW(g_hCachedSysListView32,
                                                LVM_HITTEST, 0, (LPARAM)&lvhti,
                                                SMTO_ABORTIFHUNG | SMTO_NORMAL,
                                                50, &dwResult)) {
                            isOnIcon = ((int)dwResult != -1);
                        }
                        isValid = !isOnIcon;
                    }
                }
            }
        }

        g_isStartPointValid.store(isValid);
        delete ppt;
        return 0;
    }

    if (msg == WM_FADE_TICK) {
        g_fadeTickPending.store(false);
        StepFades();
        return 0;
    }

    if (msg == WM_START_ANIMATION) {
        AnimPayload* payload = (AnimPayload*)lParam;

        if (g_settingSingleInstance.load()) {
            for (auto const& pair : g_animations) {
                KillTimer(pair.first, TIMER_ID_FADE);
                DestroyWindow(pair.first);
            }
            g_animations.clear();
            g_fadeCount.store(0);
        }

        HWND hOverlay = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            L"FadeMarqueeOverlayClass", NULL, WS_POPUP,
            payload->rc.left, payload->rc.top,
            payload->rc.right  - payload->rc.left,
            payload->rc.bottom - payload->rc.top,
            NULL, NULL, GetModuleHandle(NULL), NULL);

        if (hOverlay) {
            int speed    = g_settingSpeed.load();
            int duration = g_settingDuration.load();
            int targetFillAlpha = g_settingAutoCalcAlpha.load()
                ? CalculateSmartAlpha(speed, duration)
                : g_settingInitialAlpha.load();

            int actualDuration = (duration * 100) / speed;
            if (actualDuration < 16) actualDuration = 16;

            // DPI-scale the border thickness for consistent appearance on
            // mixed-DPI multi-monitor setups.
            UINT dpi = GetDpiForWindow(hOverlay);
            if (dpi == 0) dpi = 96;
            int borderThickness = std::max(1, (int)lround((double)dpi / 96.0));

            int w = payload->rc.right  - payload->rc.left;
            int h = payload->rc.bottom - payload->rc.top;

            AnimState st;
            // lv.6: the fade starts after the delay (until then the time is negative: full opacity).
            st.startQpc   = (LONGLONG)((FadeNowMs() + g_settingDelay.load()) * 1000.0);
            st.durationMs = actualDuration;

            g_animations[hOverlay] = st;
            
            // Build the bitmap exactly ONCE
            PaintMarqueeDIB(hOverlay, w, h,
                            kAnimBorderStartAlpha, targetFillAlpha,
                            borderThickness);

            // Insert just above whatever window sits directly above the desktop
            // so the overlay is never drawn on top of real windows.
            HWND hAbove = GetWindow(g_hCachedDesktopTopLevel, GW_HWNDPREV);
            SetWindowPos(hOverlay,
                         hAbove ? hAbove : HWND_TOP,
                         0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE |
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);

            g_fadeCount.store((int)g_animations.size());
            if (g_fadeWake) SetEvent(g_fadeWake);
        }

        delete payload;
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// Low-level mouse hook — runs in its own thread (HookThreadProc); it only
// notes the point and posts to the manager window, never waits.
// ---------------------------------------------------------------------------

LRESULT CALLBACK MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        MSLLHOOKSTRUCT* pMouse = (MSLLHOOKSTRUCT*)lParam;

        if (wParam == WM_LBUTTONDOWN) {
            g_dragStart = pMouse->pt;
            g_isDragging.store(true);
            g_isStartPointValid.store(false);

            // Asynchronous pre-check: post the click point to the manager
            // window for desktop-ownership and icon-hit validation.
            POINT* ppt = new POINT{pMouse->pt.x, pMouse->pt.y};
            if (!PostMessageW(g_hManagerWnd, WM_PRECHECK_START, 0, (LPARAM)ppt)) delete ppt;

        } else if (wParam == WM_LBUTTONUP && g_isDragging.load()) {
            g_isDragging.store(false);

            if (g_isStartPointValid.load()) {
                int w = abs((int)pMouse->pt.x - (int)g_dragStart.x);
                int h = abs((int)pMouse->pt.y - (int)g_dragStart.y);

                if (w > 10 && h > 10) {
                    int left = std::min((int)g_dragStart.x, (int)pMouse->pt.x);
                    int top  = std::min((int)g_dragStart.y, (int)pMouse->pt.y);

                    AnimPayload* payload = new AnimPayload;
                    payload->rc = {left, top, left + w, top + h};
                    if (!PostMessageW(g_hManagerWnd, WM_START_ANIMATION, 0, (LPARAM)payload))
                        delete payload;
                }
            }
        }
    }
    return CallNextHookEx(g_hMouseHook, nCode, wParam, lParam);
}

DWORD WINAPI HookThreadProc(LPVOID) {
    g_hMouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc,
                                     GetModuleHandle(NULL), 0);
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        DispatchMessage(&msg);
    }
    if (g_hMouseHook) UnhookWindowsHookEx(g_hMouseHook);
    g_hMouseHook = NULL;
    return 0;
}

// ---------------------------------------------------------------------------
// Worker thread — owns the message loop, the hook, and the overlay windows
// ---------------------------------------------------------------------------

DWORD WINAPI WorkerThreadProc(LPVOID) {
    WNDCLASSW wcm = {0, ManagerWndProc, 0, 0, GetModuleHandle(NULL),
                     NULL, NULL, NULL, NULL, L"FadeMarqueeManagerClass"};
    RegisterClassW(&wcm);

    WNDCLASSW wco = {0, OverlayWndProc, 0, 0, GetModuleHandle(NULL),
                     NULL, NULL, NULL, NULL, L"FadeMarqueeOverlayClass"};
    RegisterClassW(&wco);

    g_hManagerWnd = CreateWindowExW(0, L"FadeMarqueeManagerClass", NULL, 0,
                                    0, 0, 0, 0, HWND_MESSAGE, NULL,
                                    GetModuleHandle(NULL), NULL);
    // The hook starts once the manager window exists (it posts there).
    g_hHookThread = CreateThread(NULL, 0, HookThreadProc, NULL, 0,
                                 &g_dwHookThreadId);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        DispatchMessage(&msg);
    }

    // The hook stops first (it posts here), then the queue is drained. Its
    // thread may not have a message queue yet right after starting: the
    // WM_QUIT is posted again until it takes.
    if (g_hHookThread) {
        while (!PostThreadMessageW(g_dwHookThreadId, WM_QUIT, 0, 0) &&
               WaitForSingleObject(g_hHookThread, 10) == WAIT_TIMEOUT) {
        }
        WaitForSingleObject(g_hHookThread, INFINITE);
        CloseHandle(g_hHookThread);
        g_hHookThread = NULL;
    }

    // Drain any unprocessed posted messages to free their heap payloads.
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_START_ANIMATION && msg.lParam)
            delete (AnimPayload*)msg.lParam;
        else if (msg.message == WM_PRECHECK_START && msg.lParam)
            delete (POINT*)msg.lParam;
    }

    // Tear down all live overlays.
    for (auto const& pair : g_animations) {
        KillTimer(pair.first, TIMER_ID_FADE);
        DestroyWindow(pair.first);
    }
    g_animations.clear();

    if (g_hManagerWnd) DestroyWindow(g_hManagerWnd);

    UnregisterClassW(L"FadeMarqueeManagerClass", GetModuleHandle(NULL));
    UnregisterClassW(L"FadeMarqueeOverlayClass", GetModuleHandle(NULL));
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    // Avoid installing the global hook in instances launched as /factory or -Embedding
    PCWSTR cmdLine = GetCommandLineW();
    if (cmdLine && (wcsstr(cmdLine, L"/factory") || wcsstr(cmdLine, L"-Embedding"))) {
        return FALSE;
    }

    // Ensure we only install the hook on the shell explorer instance
    HWND hShell = GetShellWindow();
    if (hShell) {
        DWORD shellPid = 0;
        GetWindowThreadProcessId(hShell, &shellPid);
        if (shellPid != 0 && shellPid != GetCurrentProcessId()) {
            return FALSE;
        }
    }

    LoadSettings();
    UpdateAccentColor(true);
    WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_hook,
                                   &GetSysColor_orig);
    WindhawkUtils::SetFunctionHook(GetSysColorBrush, GetSysColorBrush_hook,
                                   &GetSysColorBrush_orig);
    g_fadeWake = CreateEventW(NULL, FALSE, FALSE, NULL);
    g_fadeStop = CreateEventW(NULL, TRUE, FALSE, NULL);
    g_fadeThread = CreateThread(NULL, 0, FadeTickerProc, NULL, 0, NULL);
    g_hThread = CreateThread(NULL, 0, WorkerThreadProc, NULL, 0, &g_dwThreadId);
    return g_hThread != NULL;
}

// lv: the hooks are in place now; comctl32 reads the colors again.
void Wh_ModAfterInit() {
    g_accentOn.store(true);
    UpdateAccentColor(true);
}

// lv: back to the system highlight before the hooks go.
void Wh_ModBeforeUninit() {
    g_accentOn.store(false);
    RefreshListViewColors();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    if (g_fadeStop) SetEvent(g_fadeStop);
    if (g_fadeThread) {
        WaitForSingleObject(g_fadeThread, INFINITE);
        CloseHandle(g_fadeThread);
    }
    if (g_hThread) {
        // lv.11: right after starting the thread may have no message queue yet; the WM_QUIT is posted again until it
        // takes (it was sent once, and the wait below never ended).
        while (!PostThreadMessageW(g_dwThreadId, WM_QUIT, 0, 0) &&
               WaitForSingleObject(g_hThread, 10) == WAIT_TIMEOUT) {
        }
        // Wait unconditionally: the teardown is quick, and a timed-out wait
        // would unload the DLL while the worker thread is still executing
        // WndProc code that lives in it — a guaranteed crash.
        WaitForSingleObject(g_hThread, INFINITE);
        CloseHandle(g_hThread);
    }
    // The worker still wakes the fade clock until it ends: these go last.
    if (g_fadeWake) CloseHandle(g_fadeWake);
    if (g_fadeStop) CloseHandle(g_fadeStop);
}
