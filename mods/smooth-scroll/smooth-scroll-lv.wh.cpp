// ==WindhawkMod==
// @id              smooth-scroll-lv
// @name            Rolagem suave (lv)
// @description     A roda do mouse nas listas antigas (painel de navegação do Explorer, Regedit, Painel de Controle, MMC) rola devagar-rápido-devagar, linha a linha no ritmo do monitor, sem saltos de 3 linhas
// @version         1.1.1
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @include         regedit.exe
// @include         mmc.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -ldwmapi -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Rolagem suave (lv)

A roda do mouse nas listas antigas do Windows (a árvore do painel de
navegação do Explorer, o Regedit, o Painel de Controle e os consoles MMC)
deixa de pular 3 linhas de uma vez: cada dente da roda vira uma rolagem
devagar-rápido-devagar, linha a linha, presa ao relógio do compositor (a
taxa do monitor).

A lista de arquivos do Explorer já rola suave pelo Explorer GPU (lv) e fica
de fora. Navegadores e apps modernos também.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- durationMs: 200
  $name: Duração de cada dente da roda (ms)
  $name:en: Duration of each wheel notch (ms)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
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

#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

// ==lv-shared lv-base== (tools/shared.py copia shared/lv-base.h; editar lá, não aqui)
// lv: an exception that would reach XAML (and make it end Explorer with
// 0xc000027b) is caught and written here instead: the Windhawk log and
// %LOCALAPPDATA%\lv-erros.log (tools/saude.py shows that file).
static void LvHandlerFailed(const wchar_t* name, int line, unsigned hr) {
    Wh_Log(L"lv: %s falhou (linha %d): 0x%08X", name, line, hr);
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-erros.log", path, MAX_PATH)) return;
    HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t text[400];
    int n = wsprintfW(text, L"%04u-%02u-%02u %02u:%02u:%02u %s %s linha %d 0x%08X\r\n",
                       t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond,
                       WH_MOD_ID, name, line, hr);
    if (n > 0) {
        char utf8[1200];
        int bytes = WideCharToMultiByte(CP_UTF8, 0, text, n, utf8, sizeof(utf8), nullptr, nullptr);
        DWORD written;
        if (bytes > 0) WriteFile(file, utf8, bytes, &written, nullptr);
    }
    CloseHandle(file);
}

// lv: a thread of the mod's own that can't end the process. An exception
// escaping a thread is std::terminate (0x40000015 in libc++.whl); here it is
// written by LvHandlerFailed instead. Use for every new thread:
//   HANDLE h = LvThread(L"Busca", [] { ... });   // close or wait on h as usual
template <class Fn>
struct LvThreadJob {
    const wchar_t* name;
    Fn fn;
};

template <class Fn>
static DWORD WINAPI LvThreadStart(LPVOID param) {
    LvThreadJob<Fn>* job = static_cast<LvThreadJob<Fn>*>(param);
    try {
        job->fn();
    } catch (...) {
#ifdef WINRT_BASE_H
        LvHandlerFailed(job->name, __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
#else
        LvHandlerFailed(job->name, __LINE__, 0xE06D7363u);  // C++ exception
#endif
    }
    delete job;
    return 0;
}

template <class Fn>
static HANDLE LvThread(const wchar_t* name, Fn fn, DWORD* threadId = nullptr) {
    auto* job = new LvThreadJob<Fn>{name, static_cast<Fn&&>(fn)};
    HANDLE thread = CreateThread(nullptr, 0, LvThreadStart<Fn>, job, 0, threadId);
    if (!thread) delete job;
    return thread;
}
// ==/lv-shared lv-base==

std::atomic<int> g_durationMs{200};

// One animation per list: `total` lines asked (signed), `done` already sent.
struct Anim {
    double total = 0;
    int done = 0;
    double from = 0;   // `done` when the current segment started.
    double start = 0;  // ms.
    double pending = 0;  // Below one line (touchpads, high-resolution wheels): waits for the next message.
    double touched = 0;  // ms of the last wheel message.
    bool moving = false;
};
constexpr double kRestMs = 1000;  // A rest older than this belongs to another gesture.

std::mutex g_mutex;
[[clang::no_destroy]] std::unordered_map<HWND, Anim> g_anims;
[[clang::no_destroy]] std::unordered_set<HWND> g_subclassed;
HANDLE g_wake = nullptr;  // Auto-reset: an animation started.
HANDLE g_quit = nullptr;  // Manual-reset.
HANDLE g_thread = nullptr;

double NowMs() {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return t.QuadPart * 1000.0 / freq.QuadPart;
}

double EaseInOut(double t) {
    t = std::clamp(t, 0.0, 1.0);
    return t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2;
}

bool IsTargetClass(HWND hwnd) {
    wchar_t name[64];
    if (!GetClassNameW(hwnd, name, ARRAYSIZE(name))) return false;
    if (_wcsicmp(name, WC_TREEVIEWW) == 0 || _wcsicmp(name, L"ListBox") == 0) return true;
    if (_wcsicmp(name, WC_LISTVIEWW) == 0) {
        // The Explorer file list (under SHELLDLL_DefView) belongs to Explorer GPU (lv).
        wchar_t parent[64];
        HWND p = GetParent(hwnd);
        return !(p && GetClassNameW(p, parent, ARRAYSIZE(parent)) && _wcsicmp(parent, L"SHELLDLL_DefView") == 0);
    }
    return false;
}

LRESULT CALLBACK ListSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (msg == WM_MOUSEWHEEL && !(GET_KEYSTATE_WPARAM(wParam) & (MK_CONTROL | MK_SHIFT)) &&
        (GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_VSCROLL)) {
        UINT lines = 3;
        SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, 0, &lines, 0);
        if (lines != WHEEL_PAGESCROLL && lines > 0) {
            // Wheel up (positive) scrolls up (negative lines).
            const double asked = -double(GET_WHEEL_DELTA_WPARAM(wParam)) * lines / WHEEL_DELTA;
            {
                std::lock_guard lock(g_mutex);
                Anim& a = g_anims[hwnd];
                const double now = NowMs();
                if (now - a.touched > kRestMs || a.pending * asked < 0) a.pending = 0;
                a.touched = now;
                a.pending += asked;
                const double whole = std::trunc(a.pending);
                if (whole == 0) return 0;
                a.pending -= whole;
                // Keep the motion: the new segment starts where the list is now.
                a.from = a.done;
                a.total += whole;
                a.start = now;
                a.moving = true;
            }
            SetEvent(g_wake);
            return 0;
        }
    }
    if (msg == WM_NCDESTROY) {
        std::lock_guard lock(g_mutex);
        g_anims.erase(hwnd);
        g_subclassed.erase(hwnd);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, ListSubclassProc);
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

void Subclass(HWND hwnd) {
    {
        std::lock_guard lock(g_mutex);
        if (g_subclassed.count(hwnd)) return;
        g_subclassed.insert(hwnd);
    }
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, ListSubclassProc, 0)) {
        std::lock_guard lock(g_mutex);
        g_subclassed.erase(hwnd);
    }
}

// The frame loop: sleeps on an event while no list moves; while one does, it
// wakes once per compositor frame (the monitor's rate) and sends the lines
// due by then.

void FrameThread() {
    LvFrameClock clock;  // The shared 180 Hz clock (shared/lv-relogio.h), with the < 3 ms guard.
    HANDLE idle[2] = {g_quit, g_wake};
    for (;;) {
        bool active;
        {
            std::lock_guard lock(g_mutex);
            active = std::any_of(g_anims.begin(), g_anims.end(), [](const auto& a) { return a.second.moving; });
        }
        if (!active) {
            if (WaitForMultipleObjects(2, idle, FALSE, INFINITE) == WAIT_OBJECT_0) return;
            continue;
        }
        if (!clock.Wait(g_quit)) return;
        const double now = NowMs(), duration = std::max(1, g_durationMs.load());
        std::lock_guard lock(g_mutex);
        for (auto it = g_anims.begin(); it != g_anims.end();) {
            Anim& a = it->second;
            if (!a.moving) {
                ++it;
                continue;
            }
            const double t = (now - a.start) / duration;
            const double position = a.from + (a.total - a.from) * EaseInOut(t);
            const int due = static_cast<int>(std::lround(position)) - a.done;
            for (int i = 0; i < std::abs(due); i++) {
                PostMessageW(it->first, WM_VSCROLL, due > 0 ? SB_LINEDOWN : SB_LINEUP, 0);
            }
            a.done += due;
            if (t < 1 || a.done != static_cast<int>(std::lround(a.total))) {
                ++it;
                continue;
            }
            if (due) PostMessageW(it->first, WM_VSCROLL, SB_ENDSCROLL, 0);
            const double rest = a.pending, touched = a.touched;
            if (rest == 0) {
                it = g_anims.erase(it);
            } else {
                a = Anim{};
                a.pending = rest;
                a.touched = touched;
                ++it;
            }
        }
    }
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style, x, y, width, height, parent, menu,
                                         instance, param);
    if (hwnd && IsTargetClass(hwnd)) Subclass(hwnd);
    return hwnd;
}

BOOL CALLBACK SubclassChildren(HWND hwnd, LPARAM) {
    if (IsTargetClass(hwnd)) Subclass(hwnd);
    return TRUE;
}

BOOL CALLBACK SubclassTopLevel(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) EnumChildWindows(hwnd, SubclassChildren, 0);
    return TRUE;
}

BOOL Wh_ModInit() {
    g_durationMs = std::clamp(Wh_GetIntSetting(L"durationMs"), 60, 600);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = LvThread(L"Rolagem", [] { FrameThread(); });
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    return TRUE;
}

void Wh_ModAfterInit() {
    EnumWindows(SubclassTopLevel, 0);
}

void Wh_ModBeforeUninit() {
    if (g_quit) SetEvent(g_quit);
    if (g_thread) {
        WaitForSingleObject(g_thread, 3000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    std::unordered_set<HWND> windows;
    {
        std::lock_guard lock(g_mutex);
        windows = g_subclassed;
        g_anims.clear();
    }
    for (HWND hwnd : windows) {
        if (IsWindow(hwnd)) WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, ListSubclassProc);
    }
}

void Wh_ModUninit() {
    if (g_quit) CloseHandle(g_quit);
    if (g_wake) CloseHandle(g_wake);
    g_quit = g_wake = nullptr;
}

void Wh_ModSettingsChanged() {
    g_durationMs = std::clamp(Wh_GetIntSetting(L"durationMs"), 60, 600);
}
