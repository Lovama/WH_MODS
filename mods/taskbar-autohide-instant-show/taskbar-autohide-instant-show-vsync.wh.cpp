// ==WindhawkMod==
// @id              taskbar-autohide-instant-show-vsync
// @name            Taskbar Instant Reveal (lv)
// @description     Barra de tarefas oculta que aparece na hora, com animação travada no vsync
// @version         2.2-vsync.6
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lversion -ldwmapi -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Instant Reveal (lv)

Com a barra de tarefas em ocultar automaticamente, ela aparece **sem o
atraso** do Windows assim que o mouse encosta na borda.

- A animação de entrada e saída é travada no vsync do monitor.
- Movimento suave, sem molas nem quiques.

Baseado no Taskbar Auto-Hide Instant Show, de Bo0ii.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- animationType: slideFade
  $name: Animation type
  $description: How the taskbar appears and disappears
  $options:
    - none: No animation (instant)
    - slide: Slide (default with speedup)
    - fade: Fade (opacity)
    - slideFade: Slide + Fade (silky smooth)
- showSpeedup: 500
  $name: Show speedup % (Slide mode only)
  $description: >-
    How fast the show slide animation plays. 100 = normal Windows speed,
    200 = 2x faster, 400 = 4x faster. Only used for Slide animation type.
- hideSpeedup: 300
  $name: Hide speedup % (Slide mode only)
  $description: >-
    How fast the hide slide animation plays. 100 = normal Windows speed,
    200 = 2x faster, 400 = 4x faster. Only used for Slide animation type.
- showDuration: 512
  $name: Show duration in ms (Elastic/Bounce/Fade modes)
  $description: >-
    Duration of the show animation in milliseconds for non-Slide animation
    types. Lower = faster. Try 150-300.
- hideDuration: 256
  $name: Hide duration in ms (Elastic/Bounce/Fade modes)
  $description: >-
    Duration of the hide animation in milliseconds for non-Slide animation
    types. Lower = faster. Try 150-300.
- vsyncLock: true
  $name: Lock frames to the screen refresh
  $description: >-
    Draw exactly one animation frame per screen refresh, timed from the
    compositor, so the motion is even at the monitor's full rate.
- frameRate: 180
  $name: Animation frame rate (without vsync lock)
  $description: >-
    Frame rate used only when the vsync lock is off or the screen's timing
    can't be read.
- unhideDelay: 7
  $name: Unhide delay in ms
  $description: >-
    Delay before the taskbar starts appearing when you move the mouse to
    the screen edge. Default Windows value is 50. Set to 1 for instant.
- hideDelay: 7
  $name: Hide delay in ms
  $description: >-
    Delay before the taskbar starts hiding after the mouse leaves.
    Default Windows value is 500. Set to 1 for instant.
- oldTaskbarOnWin11: false
  $name: Use old taskbar on Windows 11
  $description: >-
    Enable this if you use ExplorerPatcher or similar to use the old
    Windows 10 taskbar on Windows 11.
- edgeDetection: false
  $name: Edge detection for empty monitors
  $description: >-
    Enable this if the taskbar does not appear when hovering the screen
    edge on a monitor with no visible windows, or when a fullscreen app
    swallows the mouse-edge event. Creates a background thread that polls
    the cursor position.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>
#include <math.h>
#include <psapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <vector>
#include <cwchar>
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

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct {
    int animationType;
    int showSpeedup;
    int hideSpeedup;
    int showDuration;
    int hideDuration;
    int frameRate;
    bool vsyncLock;
    int unhideDelay;
    int hideDelay;
    bool oldTaskbarOnWin11;
    bool edgeDetection;
} g_settings;

enum class WinVersion {
    Unsupported,
    Win10,
    Win11,
    Win11_24H2,
};

WinVersion g_winVersion;

std::atomic<bool> g_initialized;
std::atomic<bool> g_explorerPatcherInitialized;

double g_recipCyclesPerSecond;

std::atomic<DWORD> g_slideWindowThreadId;
int g_slideWindowSpeedup;
double g_slideWindowStartTime;
double g_slideWindowLastFrameStartTime;
std::atomic<int> g_animationGeneration{0};

void TimerInitialize() {
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    double cyclesPerSecond = static_cast<double>(freq.QuadPart);
    g_recipCyclesPerSecond = 1.0 / cyclesPerSecond;
}

double TimerGetCycles() {
    LARGE_INTEGER T1;
    QueryPerformanceCounter(&T1);
    return static_cast<double>(T1.QuadPart);
}

double TimerGetSeconds() {
    return TimerGetCycles() * g_recipCyclesPerSecond;
}

using Sleep_t = decltype(&Sleep);
Sleep_t Sleep_Original;

// vsync: animation frames locked to the screen refresh.
//
// The time between two refreshes is split in a fixed way: a frame is applied
// this far into it (a fraction of the refresh), well after the compositor
// picked up the previous frame and well before it picks up the next one, so
// each frame reliably makes the following refresh.
constexpr double kVsyncPhase = 0.2;

struct FrameClock {
    HANDLE timer = nullptr;
    double period = 0;    // Seconds per frame.
    double lastSlot = 0;  // Time of the last frame, 0 before the first.
    bool vsync = false;
    // Stats for the log.
    int frames = 0;
    int skipped = 0;
    double firstSlot = 0;
    double worstGap = 0;

    FrameClock() {
        // High resolution: wakes within ~0.5 ms instead of the 1-15.6 ms
        // of a normal timer or Sleep.
        timer = CreateWaitableTimerExW(nullptr, nullptr,
                                       CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                       TIMER_ALL_ACCESS);
        if (!timer) {
            timer = CreateWaitableTimerExW(nullptr, nullptr, 0,
                                           TIMER_ALL_ACCESS);
        }
    }
    ~FrameClock() {
        if (timer) {
            CloseHandle(timer);
        }
    }
    FrameClock(const FrameClock&) = delete;
    FrameClock& operator=(const FrameClock&) = delete;
};

bool ReadCompositorTiming(double* vblank, double* period) {
    DWM_TIMING_INFO timing{};
    timing.cbSize = sizeof(timing);
    if (FAILED(DwmGetCompositionTimingInfo(nullptr, &timing)) ||
        !timing.qpcRefreshPeriod || !timing.qpcVBlank) {
        return false;
    }
    *vblank = timing.qpcVBlank * g_recipCyclesPerSecond;
    *period = timing.qpcRefreshPeriod * g_recipCyclesPerSecond;
    // 20 Hz .. 1000 Hz, anything else is a bogus reading.
    return *period > 0.001 && *period < 0.05;
}

void WaitUntil(FrameClock& clock, double target) {
    double remaining = target - TimerGetSeconds();
    // A timer can wake a little early: that's still this frame.
    if (remaining <= 0.0002) {
        return;
    }
    if (clock.timer) {
        LARGE_INTEGER due;
        due.QuadPart = -(LONGLONG)(remaining * 1e7);
        if (SetWaitableTimer(clock.timer, &due, 0, nullptr, nullptr, FALSE)) {
            WaitForSingleObject(clock.timer, 1000);
            return;
        }
    }
    (Sleep_Original ? Sleep_Original : Sleep)((DWORD)(remaining * 1000 + 0.5));
}

// Waits until it's time to apply the next frame and returns that frame's
// time. With the vsync lock, the time is the refresh's moment (not when the
// thread woke up), so consecutive frames are exactly one refresh apart in the
// animation too and the taskbar moves by the same amount on every refresh.
double WaitForNextFrame(FrameClock& clock) {
    double slot;
    double vblank, period;
    if (g_settings.vsyncLock && ReadCompositorTiming(&vblank, &period)) {
        clock.vsync = true;
        clock.period = period;
        double now = TimerGetSeconds();
        double phase = vblank + period * kVsyncPhase;
        // The latest refresh moment that has come; the next one if this one
        // already got its frame.
        slot = phase + std::floor((now - phase) / period) * period;
        // Twice when the timer woke up a little early: now is still before the
        // last frame's moment, and one period more is that same frame again.
        while (clock.lastSlot && slot < clock.lastSlot + period / 2) {
            slot += period;
        }
        WaitUntil(clock, slot);
    } else {
        clock.vsync = false;
        clock.period = 1.0 / std::clamp(g_settings.frameRate, 10, 1000);
        double now = TimerGetSeconds();
        slot = clock.lastSlot ? clock.lastSlot + clock.period : now;
        if (slot < now - clock.period) {
            slot = now;  // Fell behind: don't try to catch up.
        }
        WaitUntil(clock, slot);
    }

    if (clock.lastSlot) {
        double gap = slot - clock.lastSlot;
        clock.worstGap = std::max(clock.worstGap, gap);
        int missed = (int)std::lround(gap / clock.period) - 1;
        if (missed > 0) {
            clock.skipped += missed;
        }
    } else {
        clock.firstSlot = slot;
    }
    clock.frames++;
    clock.lastSlot = slot;
    return slot;
}

void LogFrameStats(const FrameClock& clock, PCWSTR what) {
    if (clock.frames < 2 || clock.lastSlot <= clock.firstSlot) {
        return;
    }
    double seconds = clock.lastSlot - clock.firstSlot;
    Wh_Log(L"Animation (%s): %d frames in %.0f ms (%.1f FPS), %d refreshes "
           L"skipped, longest gap %.2f ms, screen %.3f Hz, vsync lock %s",
           what, clock.frames, seconds * 1000, (clock.frames - 1) / seconds,
           clock.skipped, clock.worstGap * 1000, 1 / clock.period,
           clock.vsync ? L"on" : L"off");
}

// Raises the thread's priority for the length of an animation, so a busy
// explorer doesn't delay frames.
class AnimationPriority {
   public:
    AnimationPriority() : m_previous(GetThreadPriority(GetCurrentThread())) {
        if (m_previous < THREAD_PRIORITY_HIGHEST) {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
        }
    }
    ~AnimationPriority() {
        if (m_previous != THREAD_PRIORITY_ERROR_RETURN) {
            SetThreadPriority(GetCurrentThread(), m_previous);
        }
    }

   private:
    int m_previous;
};

// The native slide (Slide mode) asks for its frames through Sleep; this
// clock paces them while it runs.
FrameClock* g_slideClock;

double EaseOutCubic(double t) {
    double t1 = t - 1.0;
    return t1 * t1 * t1 + 1.0;
}

double EaseInCubic(double t) {
    return t * t * t;
}

double EaseOutQuint(double t) {
    double t1 = 1.0 - t;
    return 1.0 - t1 * t1 * t1 * t1 * t1;
}

double EaseInQuint(double t) {
    return t * t * t * t * t;
}

// lv: slow-fast-slow (cubic ease-in-out); no spring, bounce or overshoot.
double EaseInOutCubic(double t) {
    return t < 0.5 ? 4.0 * t * t * t : 1.0 - pow(-2.0 * t + 2.0, 3.0) / 2.0;
}

using GetTickCount_t = decltype(&GetTickCount);
GetTickCount_t GetTickCount_Original;
DWORD WINAPI GetTickCount_Hook() {
    if (g_slideWindowThreadId != GetCurrentThreadId()) {
        return GetTickCount_Original();
    }

    DWORD ms = (DWORD)((g_slideWindowLastFrameStartTime -
                         g_slideWindowStartTime) *
                            1000.0 * (g_slideWindowSpeedup / 100.0) +
                        0.5);

    return ms;
}

void WINAPI Sleep_Hook(DWORD dwMilliseconds) {
    if (g_slideWindowThreadId != GetCurrentThreadId() || !g_slideClock) {
        Sleep_Original(dwMilliseconds);
        return;
    }

    // vsync: the native slide's next frame lands on the next refresh, and
    // its progress (through GetTickCount) is that refresh's time.
    g_slideWindowLastFrameStartTime = WaitForNextFrame(*g_slideClock);
}

// Rounded, not cut: cutting makes the 1 px steps uneven.
static int Lerp(int a, int b, double t) {
    return a + (int)std::lround((b - a) * t);
}

void DoCustomAnimation(HWND hWnd,
                       const RECT* startRect,
                       const RECT* endRect,
                       bool show,
                       int myAnimGen) {
    int animType = g_settings.animationType;
    int duration = show ? g_settings.showDuration : g_settings.hideDuration;

    if (duration <= 0) {
        SetWindowPos(hWnd, NULL, endRect->left, endRect->top,
                     endRect->right - endRect->left,
                     endRect->bottom - endRect->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        return;
    }

    bool usePosition = (animType == 1 || animType == 2 || animType == 4 ||
                        animType == 5);
    bool useFade = (animType == 3 || animType == 4);

    LONG_PTR originalExStyle = 0;
    if (useFade) {
        originalExStyle = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
        if (!(originalExStyle & WS_EX_LAYERED)) {
            SetWindowLongPtr(hWnd, GWL_EXSTYLE,
                             originalExStyle | WS_EX_LAYERED);
        }
        SetLayeredWindowAttributes(hWnd, 0, show ? 0 : 255, LWA_ALPHA);
        DwmFlush();
    }

    if (useFade && !usePosition && show) {
        SetWindowPos(hWnd, NULL, endRect->left, endRect->top,
                     endRect->right - endRect->left,
                     endRect->bottom - endRect->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }

    // vsync: progress follows the frames' refresh times, so every refresh
    // moves the taskbar by the same amount and a late frame doesn't slow the
    // animation down. The first frame already shows one refresh of motion.
    AnimationPriority priority;
    FrameClock clock;
    LvFrameMeter meter;  // lv: lv-quadros.log
    const double durationSeconds = duration / 1000.0;
    double startTime = -1;

    for (;;) {
        if (g_animationGeneration.load() != myAnimGen) {
            break;
        }

        double frameTime = WaitForNextFrame(clock);
        if (g_animationGeneration.load() != myAnimGen) {
            break;
        }
        meter.Begin();  // lv
        if (startTime < 0) {
            startTime = frameTime - clock.period;
        }

        double t = std::min(1.0, (frameTime - startTime) / durationSeconds);

        double posT = t;
        double alphaT = t;

        if (show) {
            switch (animType) {
                case 3:
                    alphaT = EaseInOutCubic(t);
                    break;
                case 4:
                    posT = EaseInOutCubic(t);
                    alphaT = EaseInOutCubic(t);
                    break;
            }
        } else {
            switch (animType) {
                case 3:
                    alphaT = EaseInOutCubic(t);
                    break;
                case 4:
                    posT = EaseInOutCubic(t);
                    alphaT = EaseInOutCubic(t);
                    break;
            }
        }

        if (usePosition) {
            int x = Lerp(startRect->left, endRect->left, posT);
            int y = Lerp(startRect->top, endRect->top, posT);
            int w = Lerp(startRect->right - startRect->left,
                         endRect->right - endRect->left, posT);
            int h = Lerp(startRect->bottom - startRect->top,
                         endRect->bottom - endRect->top, posT);
            SetWindowPos(hWnd, NULL, x, y, w, h,
                         SWP_NOZORDER | SWP_NOACTIVATE);
        }

        if (useFade) {
            double a = show ? alphaT : 1.0 - alphaT;
            long alpha = std::lround(255.0 * std::clamp(a, 0.0, 1.0));
            // Position and opacity are applied in the same refresh: both
            // calls happen early in it (kVsyncPhase), so the compositor
            // picks them up together without waiting on DwmFlush.
            SetLayeredWindowAttributes(hWnd, 0, (BYTE)std::clamp(alpha, 1L, 255L),
                                       LWA_ALPHA);
        }

        meter.End();  // lv
        if (t >= 1.0) {
            break;
        }
    }

    LogFrameStats(clock, show ? L"show" : L"hide");
    meter.Report(show ? L"mostrar" : L"esconder");  // lv

    if (usePosition) {
        SetWindowPos(hWnd, NULL, endRect->left, endRect->top,
                     endRect->right - endRect->left,
                     endRect->bottom - endRect->top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }

    if (useFade) {
        if (!show) {
            SetLayeredWindowAttributes(hWnd, 0, 0, LWA_ALPHA);
            DwmFlush();
            SetWindowPos(hWnd, NULL, endRect->left, endRect->top,
                         endRect->right - endRect->left,
                         endRect->bottom - endRect->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            DwmFlush();
        }

        // Remove WS_EX_LAYERED while window is either:
        //   - off-screen (hide) — no flash possible
        //   - at full alpha (show) — seamless transition
        if (!(originalExStyle & WS_EX_LAYERED)) {
            SetWindowLongPtr(hWnd, GWL_EXSTYLE, originalExStyle);
            DwmFlush();
        }

        // Only restore full alpha if window was already layered
        if (show && (originalExStyle & WS_EX_LAYERED)) {
            SetLayeredWindowAttributes(hWnd, 0, 255, LWA_ALPHA);
        }
    }
}

using TrayUI_SlideWindow_t = void(WINAPI*)(void* pThis,
                                           HWND hWnd,
                                           const RECT* rect,
                                           HMONITOR monitor,
                                           bool show,
                                           bool animate);
TrayUI_SlideWindow_t TrayUI_SlideWindow_Original;
void WINAPI TrayUI_SlideWindow_Hook(void* pThis,
                                    HWND hWnd,
                                    const RECT* rect,
                                    HMONITOR monitor,
                                    bool show,
                                    bool animate) {
    Wh_Log(L"> show=%d animType=%d animate=%d", show, g_settings.animationType,
           animate);

    // lv (vsync.4): an invisible window isn't slid, as in Windows' own
    // SlideWindow. While the taskbar is hidden, each change in the tray's
    // width makes TrayUI::InvisibleUnhide hide the window (SW_HIDE), show and
    // hide the taskbar unseen, all inside XAML's layout pass. Animating there
    // blocked the taskbar's thread for both animations (~0.8 s per change) and
    // let other mods' work run in the middle of the layout (Explorer crashed).
    if (!IsWindowVisible(hWnd)) {
        TrayUI_SlideWindow_Original(pThis, hWnd, rect, monitor, show, animate);
        return;
    }

    if (g_settings.animationType == -1) {
        // No animation — snap to final position instantly.
        TrayUI_SlideWindow_Original(pThis, hWnd, rect, monitor, show, false);
    } else if (g_settings.animationType == 0) {
        g_slideWindowSpeedup =
            show ? g_settings.showSpeedup : g_settings.hideSpeedup;
        g_slideWindowStartTime = TimerGetSeconds();
        g_slideWindowLastFrameStartTime = g_slideWindowStartTime;
        AnimationPriority priority;
        FrameClock clock;
        g_slideClock = &clock;
        g_slideWindowThreadId = GetCurrentThreadId();

        TrayUI_SlideWindow_Original(pThis, hWnd, rect, monitor, show, animate);

        g_slideWindowThreadId = 0;
        g_slideClock = nullptr;
        LogFrameStats(clock, show ? L"slide show" : L"slide hide");
    } else {
        int animGen = ++g_animationGeneration;

        RECT startRect;
        GetWindowRect(hWnd, &startRect);

        if (show) {
            // Suppress pre-animation flash: hide window, let the
            // original update internal TrayUI state invisibly, then
            // restore the start position for our custom animation.
            LONG_PTR exStyle = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
            bool addedLayered = !(exStyle & WS_EX_LAYERED);
            if (addedLayered)
                SetWindowLongPtr(hWnd, GWL_EXSTYLE,
                                 exStyle | WS_EX_LAYERED);
            SetLayeredWindowAttributes(hWnd, 0, 0, LWA_ALPHA);
            DwmFlush();

            TrayUI_SlideWindow_Original(pThis, hWnd, rect, monitor, show,
                                        false);

            // Move back to hidden start position
            SetWindowPos(hWnd, NULL, startRect.left, startRect.top,
                         startRect.right - startRect.left,
                         startRect.bottom - startRect.top,
                         SWP_NOZORDER | SWP_NOACTIVATE);

            // Restore window style before custom animation
            if (addedLayered) {
                SetWindowLongPtr(hWnd, GWL_EXSTYLE, exStyle);
            } else {
                SetLayeredWindowAttributes(hWnd, 0, 0, LWA_ALPHA);
            }
            DwmFlush();

            DoCustomAnimation(hWnd, &startRect, rect, show, animGen);
        } else {
            DoCustomAnimation(hWnd, &startRect, rect, show, animGen);

            TrayUI_SlideWindow_Original(pThis, hWnd, rect, monitor, show,
                                        false);
        }
    }
}

void WatchKeepBar(HWND hWnd);  // lv

using SetTimer_t = decltype(&SetTimer);
SetTimer_t SetTimer_Original;
UINT_PTR WINAPI SetTimer_Hook(HWND hWnd,
                              UINT_PTR nIDEvent,
                              UINT uElapse,
                              TIMERPROC lpTimerFunc) {
    if (hWnd && (nIDEvent == 2 || nIDEvent == 3)) {
        wchar_t className[64];
        if (GetClassName(hWnd, className, ARRAYSIZE(className)) > 0) {
            if (wcscmp(className, L"Shell_TrayWnd") == 0 ||
                wcscmp(className, L"Shell_SecondaryTrayWnd") == 0) {
                if (nIDEvent == 2 && className[6] == L'T') WatchKeepBar(hWnd);  // lv: the taskbar was made after the mod.
                uElapse = (nIDEvent == 3) ? g_settings.unhideDelay
                                          : g_settings.hideDelay;
            }
        }
    }
    return SetTimer_Original(hWnd, nIDEvent, uElapse, lpTimerFunc);
}

// lv: a window that comes out of the taskbar (the Media Island's card, docs/CONEXOES.md) asks it to wait with the
// property "LvKeepBar". The timer that hides the taskbar is put off until then.
constexpr UINT kKeepBarRetryMs = 50;

LRESULT CALLBACK KeepBarProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (msg == WM_TIMER && wParam == 2 && GetProp(hWnd, L"LvKeepBar")) {
        SetTimer_Original(hWnd, 2, kKeepBarRetryMs, reinterpret_cast<TIMERPROC>(lParam));
        return 0;
    }
    return DefSubclassProc(hWnd, msg, wParam, lParam);
}

HWND FindOwnTaskbar() {
    for (HWND h = nullptr; (h = FindWindowEx(nullptr, h, L"Shell_TrayWnd", nullptr));) {
        DWORD pid = 0;
        GetWindowThreadProcessId(h, &pid);
        if (pid == GetCurrentProcessId()) return h;
    }
    return nullptr;
}

std::atomic<HWND> g_keepBarWnd{nullptr};
void WatchKeepBar(HWND hWnd) {
    if (!hWnd || g_keepBarWnd.load() == hWnd) return;
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, KeepBarProc, 0)) g_keepBarWnd = hWnd;
}

// --- Edge detection for empty monitors ---

HANDLE g_edgeCheckThread = NULL;
std::atomic<bool> g_edgeCheckRunning{false};

HWND FindTaskbarForMonitor(HMONITOR hMon) {
    HWND hTaskbar = FindWindow(L"Shell_TrayWnd", NULL);
    if (hTaskbar) {
        HMONITOR tbMon =
            MonitorFromWindow(hTaskbar, MONITOR_DEFAULTTONEAREST);
        if (tbMon == hMon)
            return hTaskbar;
    }

    HWND hSecondary = NULL;
    while ((hSecondary = FindWindowEx(NULL, hSecondary,
                                      L"Shell_SecondaryTrayWnd", NULL))) {
        HMONITOR tbMon =
            MonitorFromWindow(hSecondary, MONITOR_DEFAULTTONEAREST);
        if (tbMon == hMon)
            return hSecondary;
    }
    return NULL;
}

bool IsTaskbarEffectivelyHidden(HWND hTaskbar, HMONITOR hMon) {
    RECT tr;
    GetWindowRect(hTaskbar, &tr);

    MONITORINFO mi = {sizeof(mi)};
    if (!GetMonitorInfo(hMon, &mi))
        return false;

    RECT overlap;
    if (!IntersectRect(&overlap, &tr, &mi.rcMonitor))
        return true;

    int visH = overlap.bottom - overlap.top;
    int visW = overlap.right - overlap.left;
    int tbH = tr.bottom - tr.top;
    int tbW = tr.right - tr.left;

    // Hidden if less than half visible in either dimension
    return (tbH > 0 && visH < tbH / 2) || (tbW > 0 && visW < tbW / 2);
}

bool IsCursorAtMonitorEdge(POINT pt, HMONITOR hMon) {
    MONITORINFO mi = {sizeof(mi)};
    if (!GetMonitorInfo(hMon, &mi))
        return false;

    return pt.y >= mi.rcMonitor.bottom - 1 ||
           pt.y <= mi.rcMonitor.top ||
           pt.x >= mi.rcMonitor.right - 1 ||
           pt.x <= mi.rcMonitor.left;
}

DWORD WINAPI EdgeCheckThreadProc(LPVOID) {
    // Fast poll so we notice the cursor hitting the edge immediately.
    const DWORD pollInterval = 20;
    // Re-post the unhide trigger while the cursor sits at the edge and
    // the taskbar is still hidden. No one-shot latch — a single
    // PostMessage can be swallowed by foreground apps (fullscreen Chrome,
    // terminals, games), so we keep retrying until it takes or the cursor
    // leaves.
    const DWORD retryInterval = 150;

    DWORD lastRetryTime = 0;

    while (g_edgeCheckRunning) {
        POINT pt;
        if (GetCursorPos(&pt)) {
            HMONITOR hMon =
                MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

            if (IsCursorAtMonitorEdge(pt, hMon)) {
                DWORD now = GetTickCount();
                if (lastRetryTime == 0 ||
                    now - lastRetryTime >= retryInterval) {
                    HWND hTaskbar = FindTaskbarForMonitor(hMon);
                    if (hTaskbar &&
                        IsTaskbarEffectivelyHidden(hTaskbar, hMon)) {
                        PostMessage(hTaskbar, WM_TIMER, 3, 0);
                    }
                    lastRetryTime = now ? now : 1;
                }
            } else {
                lastRetryTime = 0;
            }
        }

        Sleep_Original ? Sleep_Original(pollInterval)
                       : Sleep(pollInterval);
    }

    return 0;
}

void StartEdgeCheckThread() {
    if (g_edgeCheckThread)
        return;

    g_edgeCheckRunning = true;
    g_edgeCheckThread =
        CreateThread(NULL, 0, EdgeCheckThreadProc, NULL, 0, NULL);
}

void StopEdgeCheckThread() {
    if (!g_edgeCheckThread)
        return;

    g_edgeCheckRunning = false;
    WaitForSingleObject(g_edgeCheckThread, 2000);
    CloseHandle(g_edgeCheckThread);
    g_edgeCheckThread = NULL;
}

bool HookTaskbarSymbols() {
    HMODULE module;
    if (g_winVersion <= WinVersion::Win10) {
        module = GetModuleHandle(nullptr);
    } else {
        module = LoadLibrary(L"taskbar.dll");
        if (!module) {
            Wh_Log(L"Couldn't load taskbar.dll");
            return false;
        }
    }

    // explorer.exe, taskbar.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: virtual void __cdecl TrayUI::SlideWindow(struct HWND__ *,struct tagRECT const *,struct HMONITOR__ *,bool,bool))"},
            &TrayUI_SlideWindow_Original,
            TrayUI_SlideWindow_Hook,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

WinVersion GetExplorerVersion() {
    VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(nullptr, nullptr);
    if (!fixedFileInfo) {
        return WinVersion::Unsupported;
    }

    WORD major = HIWORD(fixedFileInfo->dwFileVersionMS);
    WORD minor = LOWORD(fixedFileInfo->dwFileVersionMS);
    WORD build = HIWORD(fixedFileInfo->dwFileVersionLS);
    WORD qfe = LOWORD(fixedFileInfo->dwFileVersionLS);

    Wh_Log(L"Version: %u.%u.%u.%u", major, minor, build, qfe);

    switch (major) {
        case 10:
            if (build < 22000) {
                return WinVersion::Win10;
            } else if (build < 26100) {
                return WinVersion::Win11;
            } else {
                return WinVersion::Win11_24H2;
            }
            break;
    }

    return WinVersion::Unsupported;
}

struct EXPLORER_PATCHER_HOOK {
    PCSTR symbol;
    void** pOriginalFunction;
    void* hookFunction = nullptr;
    bool optional = false;

    template <typename Prototype>
    EXPLORER_PATCHER_HOOK(
        PCSTR symbol,
        Prototype** originalFunction,
        std::type_identity_t<Prototype*> hookFunction = nullptr,
        bool optional = false)
        : symbol(symbol),
          pOriginalFunction(reinterpret_cast<void**>(originalFunction)),
          hookFunction(reinterpret_cast<void*>(hookFunction)),
          optional(optional) {}
};

bool HookExplorerPatcherSymbols(HMODULE explorerPatcherModule) {
    if (g_explorerPatcherInitialized.exchange(true)) {
        return true;
    }

    if (g_winVersion >= WinVersion::Win11) {
        g_winVersion = WinVersion::Win10;
    }

    EXPLORER_PATCHER_HOOK hooks[] = {
        {R"(?SlideWindow@TrayUI@@UEAAXPEAUHWND__@@PEBUtagRECT@@PEAUHMONITOR__@@_N3@Z)",
         &TrayUI_SlideWindow_Original, TrayUI_SlideWindow_Hook},
    };

    bool succeeded = true;

    for (const auto& hook : hooks) {
        void* ptr = (void*)GetProcAddress(explorerPatcherModule, hook.symbol);
        if (!ptr) {
            Wh_Log(L"ExplorerPatcher symbol%s doesn't exist: %S",
                   hook.optional ? L" (optional)" : L"", hook.symbol);
            if (!hook.optional) {
                succeeded = false;
            }
            continue;
        }

        if (hook.hookFunction) {
            Wh_SetFunctionHook(ptr, hook.hookFunction, hook.pOriginalFunction);
        } else {
            *hook.pOriginalFunction = ptr;
        }
    }

    if (!succeeded) {
        Wh_Log(L"HookExplorerPatcherSymbols failed");
    } else if (g_initialized) {
        Wh_ApplyHookOperations();
    }

    return succeeded;
}

bool IsExplorerPatcherModule(HMODULE module) {
    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(module, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            return false;
    }

    PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\');
    if (!moduleFileName) {
        return false;
    }

    moduleFileName++;

    if (_wcsnicmp(L"ep_taskbar.", moduleFileName, sizeof("ep_taskbar.") - 1) ==
        0) {
        Wh_Log(L"ExplorerPatcher taskbar module: %s", moduleFileName);
        return true;
    }

    return false;
}

bool HandleLoadedExplorerPatcher() {
    HMODULE hMods[1024];
    DWORD cbNeeded;
    if (EnumProcessModules(GetCurrentProcess(), hMods, sizeof(hMods),
                           &cbNeeded)) {
        for (size_t i = 0; i < cbNeeded / sizeof(HMODULE); i++) {
            if (IsExplorerPatcherModule(hMods[i])) {
                return HookExplorerPatcherSymbols(hMods[i]);
            }
        }
    }

    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !((ULONG_PTR)module & 3) && !g_explorerPatcherInitialized) {
        if (IsExplorerPatcherModule(module)) {
            HookExplorerPatcherSymbols(module);
        }
    }

    return module;
}

void LoadSettings() {
    LPCWSTR animType = Wh_GetStringSetting(L"animationType");
    if (wcscmp(animType, L"none") == 0) {
        g_settings.animationType = -1;
    } else if (wcscmp(animType, L"fade") == 0) {
        g_settings.animationType = 3;
    } else if (wcscmp(animType, L"slideFade") == 0 ||
               // lv: the old spring choices (elastic, bounce, overshoot) are gone.
               wcscmp(animType, L"elastic") == 0 || wcscmp(animType, L"bounce") == 0 ||
               wcscmp(animType, L"overshoot") == 0) {
        g_settings.animationType = 4;
    } else {
        g_settings.animationType = 0;
    }
    Wh_FreeStringSetting(animType);

    g_settings.showSpeedup = Wh_GetIntSetting(L"showSpeedup");
    g_settings.hideSpeedup = Wh_GetIntSetting(L"hideSpeedup");
    g_settings.showDuration = Wh_GetIntSetting(L"showDuration");
    g_settings.hideDuration = Wh_GetIntSetting(L"hideDuration");
    g_settings.frameRate = Wh_GetIntSetting(L"frameRate");
    g_settings.vsyncLock = Wh_GetIntSetting(L"vsyncLock");
    g_settings.unhideDelay = Wh_GetIntSetting(L"unhideDelay");
    g_settings.hideDelay = Wh_GetIntSetting(L"hideDelay");
    g_settings.oldTaskbarOnWin11 = Wh_GetIntSetting(L"oldTaskbarOnWin11");
    g_settings.edgeDetection = Wh_GetIntSetting(L"edgeDetection");
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    g_winVersion = GetExplorerVersion();
    if (g_winVersion == WinVersion::Unsupported) {
        Wh_Log(L"Unsupported Windows version");
        return FALSE;
    }

    if (g_settings.oldTaskbarOnWin11) {
        bool hasWin10Taskbar = g_winVersion < WinVersion::Win11_24H2;

        if (g_winVersion >= WinVersion::Win11) {
            g_winVersion = WinVersion::Win10;
        }

        if (hasWin10Taskbar && !HookTaskbarSymbols()) {
            return FALSE;
        }
    } else if (!HookTaskbarSymbols()) {
        return FALSE;
    }

    if (!HandleLoadedExplorerPatcher()) {
        Wh_Log(L"HandleLoadedExplorerPatcher failed");
        return FALSE;
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");

    auto pKernelBaseLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
        kernelBaseModule, "LoadLibraryExW");
    WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);

    auto pKernelBaseGetTickCount = (decltype(&GetTickCount))GetProcAddress(
        kernelBaseModule, "GetTickCount");
    WindhawkUtils::SetFunctionHook(
        pKernelBaseGetTickCount, GetTickCount_Hook, &GetTickCount_Original);

    auto pKernelBaseSleep =
        (decltype(&Sleep))GetProcAddress(kernelBaseModule, "Sleep");
    WindhawkUtils::SetFunctionHook(pKernelBaseSleep, Sleep_Hook,
                                       &Sleep_Original);

    HMODULE user32Module = GetModuleHandle(L"user32.dll");
    auto pSetTimer =
        (decltype(&SetTimer))GetProcAddress(user32Module, "SetTimer");
    WindhawkUtils::SetFunctionHook(pSetTimer, SetTimer_Hook,
                                       &SetTimer_Original);

    TimerInitialize();

    g_initialized = true;

    if (g_settings.edgeDetection) {
        StartEdgeCheckThread();
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_explorerPatcherInitialized) {
        HandleLoadedExplorerPatcher();
    }
    WatchKeepBar(FindOwnTaskbar());  // lv
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (HWND hWnd = g_keepBarWnd.exchange(nullptr)) {  // lv
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, KeepBarProc);
    }
    StopEdgeCheckThread();
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");

    bool prevOldTaskbarOnWin11 = g_settings.oldTaskbarOnWin11;

    LoadSettings();

    if (g_settings.edgeDetection) {
        StartEdgeCheckThread();
    } else {
        StopEdgeCheckThread();
    }

    *bReload = g_settings.oldTaskbarOnWin11 != prevOldTaskbarOnWin11;

    return TRUE;
}
