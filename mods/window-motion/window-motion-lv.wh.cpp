// ==WindhawkMod==
// @id              window-motion-lv
// @name            Window Motion (lv)
// @description     Animações de janela pela GPU, travadas no monitor: abrir, minimizar, maximizar e fechar
// @version         1.0-lv.19
// @author          Lovama
// @github          https://github.com/Lovama
// @include         *
// @include         windhawk.exe
// @exclude         dwm.exe
// @exclude         csrss.exe
// @exclude         winlogon.exe
// @exclude         LogonUI.exe
// @exclude         consent.exe
// @exclude         lsass.exe
// @exclude         fontdrvhost.exe
// @exclude         TextInputHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         SearchHost.exe
// @exclude         ShellHost.exe
// @exclude         LockApp.exe
// @exclude         ScreenClippingHost.exe
// @exclude         Widgets.exe
// @exclude         ctfmon.exe
// @exclude         mmc.exe
// @exclude         git.exe
// @exclude         git-remote-https.exe
// @exclude         bash.exe
// @exclude         sh.exe
// @exclude         node.exe
// @exclude         rg.exe
// @exclude         clang++.exe
// @exclude         clang.exe
// @exclude         ld.lld.exe
// @exclude         AudioCaptureService.exe
// @exclude         AIVisualPIPESvr.exe
// @exclude         GimateServiceHelper.exe
// @compilerOptions -ldwmapi -lcomctl32 -luuid -lole32 -loleaut32 -lruntimeobject
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Window Motion (lv)

Animações de janela desenhadas pela GPU, no ritmo do monitor.

- **Abrir, minimizar e restaurar** (Mostrar área de trabalho também) com um
  leve inchar.
- **Maximizar e restaurar** suaves.
- **Fechar**: a janela some a partir do ponto do clique.
- Movimento devagar, rápido, devagar, sem molas.
- Uma animação só: janelas que outro mod já anima (o Flip 3D ao restaurar,
  os cartões das Ferramentas do Context Menu) ficam de fora.
- Jogos em tela cheia ficam de fora: a janela deles nunca é escondida nem
  coberta, e eles voltam para a tela sem cair de novo.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- open: true
  $name: Opening windows swell in
- dialog: true
  $name: Dialogs swell in
- minimize: true
  $name: Minimize and restore swell
- swellMs: 220
  $name: Swell duration (ms)
  $description: The Swell of the Windows Animations mod lasts about 220 ms at its 256 ms setting
- maximize: true
  $name: Smooth maximize and restore down
- maximizeMs: 300
  $name: Maximize duration (ms)
- close: true
  $name: Closing windows are eaten away from the click
- closeMs: 340
  $name: Closing duration (ms)
- showDesktopCascade: true
  $name: Show Desktop parts like a curtain
  $name:pt-BR: Mostrar a área de trabalho abre como uma cortina
  $description: "Win+D: the windows slide out to the nearest screen edge together, shrinking and fading, one right after the other, and come back the same way"
  $description:pt-BR: "Win+D: as janelas deslizam juntas para a borda mais próxima da tela, encolhendo e sumindo, uma logo depois da outra, e voltam pelo mesmo caminho"
- cascadeStepMs: 15
  $name: Cascade delay between windows (ms)
- shadow: true
  $name: Draw the window shadow during animations
- excludedApps: [""]
  $name: Programs without animations
  $description: File names, for example game.exe
- killHung: true
  $name: The X closes a frozen program at once
  $name:pt-BR: O X fecha um programa travado na hora
  $description: On a window that says "Not responding", clicking its X ends the program at once instead of waiting for it (unsaved work in it is lost)
  $description:pt-BR: Numa janela "Não está respondendo", clicar no X fecha o programa na hora, sem esperar por ele (o que não foi salvo nele se perde)
- debugLog: false
  $name: Detailed log
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
// ==lv-shared lv-processo== (tools/shared.py copia shared/lv-processo.h; editar lá, não aqui)
// lv: um processo só para cada mod de ferramenta (windhawk.exe -tool-mod). No Wh_ModInit, antes de tudo:
//   if (!LvToolAlone()) ExitProcess(1);
// Numa reinstalação espera o processo velho sair; se já há um rodando de vez, este desiste.
// O que vale é a trava existir, não quem a segura: a linha que a cria acaba logo (EntryPoint_Hook), e uma trava de
// linha morta deixa qualquer um passar. O objeto só some quando o processo dono termina (P-061).
inline bool LvToolAlone(DWORD ms = 10000) {
    static HANDLE held = nullptr;  // Aberta até o processo acabar.
    for (const ULONGLONG until = GetTickCount64() + ms;; Sleep(20)) {
        held = CreateMutexW(nullptr, FALSE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!held) return false;
        if (GetLastError() != ERROR_ALREADY_EXISTS) return true;
        CloseHandle(held);
        held = nullptr;
        if (GetTickCount64() >= until) return false;
    }
}
// ==/lv-shared lv-processo==
// ==lv-shared lv-jogo== (tools/shared.py copia shared/lv-jogo.h; editar lá, não aqui)
// lv: esta janela é de um jogo (ou de um vídeo) em tela cheia? Vale também minimizada e voltando. A janela dele não se
// esconde (cloak) nem se restaura com ShowWindowAsync: ele toma a tela exclusiva, perde na hora e se minimiza de novo
// (World of Tanks: "Unexpectedly lost exclusive fullscreen: minimising!", P-028). Fora da tela, o D3D apaga a marca e
// devolve o título à janela: o que sobra é o lugar para onde ela volta, o monitor inteiro sem ser maximizada.
// where: o lugar novo, quando a janela está mudando agora (em coordenadas da tela).
bool LvIsGameWindow(HWND hwnd, const RECT* where = nullptr) {
    if (GetPropW(hwnd, L"_D3DFullscreenWindowProp_")) return true;
    WINDOWPLACEMENT place{sizeof(place)};
    if (IsZoomed(hwnd) || !GetWindowPlacement(hwnd, &place) || place.showCmd == SW_SHOWMAXIMIZED ||
        (place.flags & WPF_RESTORETOMAXIMIZED))
        return false;
    RECT rect = place.rcNormalPosition;
    const bool away = !where && IsIconic(hwnd);
    if (where) rect = *where;
    else if (!away && !GetWindowRect(hwnd, &rect)) return false;
    MONITORINFO info{sizeof(info)};
    const HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONULL);
    if (!monitor || !GetMonitorInfoW(monitor, &info)) return false;
    // O lugar guardado é contado a partir da área de trabalho, não do monitor.
    if (away) OffsetRect(&rect, info.rcWork.left - info.rcMonitor.left, info.rcWork.top - info.rcMonitor.top);
    return rect.left <= info.rcMonitor.left && rect.top <= info.rcMonitor.top &&
           rect.right >= info.rcMonitor.right && rect.bottom >= info.rcMonitor.bottom;
}
// ==/lv-shared lv-jogo==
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
#include <dwmapi.h>  // lv: lv-quadros below.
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

#include <windows.h>

#include <commctrl.h>
#include <d2d1_1.h>
#include <d3d11.h>
#include <d3d11_4.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi1_2.h>
#include <inspectable.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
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
// ==lv-shared lv-captura== (tools/shared.py copia shared/lv-captura.h; editar lá, não aqui)
// lv: fecha uma captura do Windows (WGC) sem prender quem pediu. O serviço de captura pode travar sozinho (P-071, 23/12): o Close()
// nunca volta, e a linha que o chamou para com ele (era a do Flip 3D: o Alt+Tab sumia até reiniciar o PC).
//   LvCaptureClose(std::move(session), std::move(pool), 1000)   fecha numa linha só para isso e espera no máximo isso; false: não voltou
//   LvCaptureStuck()   uma captura está fechando há mais de 2 s: não volta mais, e as próximas podem prender também
//   LvToolReborn()     só em mod de ferramenta (precisa de lv-processo): abre um processo novo igual a este e encerra este
// Teste: com o evento "lv-captura-presa" existindo (tools/test/captura_presa.py), todo fechamento fica preso.
inline std::atomic<int> g_lvCapturesClosing{0};
inline std::atomic<ULONGLONG> g_lvCaptureSince{0};

template <class Session, class Pool>
struct LvCaptureJob {
    Session session;
    Pool pool;
    static DWORD WINAPI Run(void* param) {
        auto* job = static_cast<LvCaptureJob*>(param);
        const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        if (HANDLE test = OpenEventW(SYNCHRONIZE, FALSE, L"lv-captura-presa")) WaitForSingleObject(test, INFINITE);
        try { if (job->session) job->session.Close(); } catch (...) {}
        try { if (job->pool) job->pool.Close(); } catch (...) {}
        delete job;
        g_lvCapturesClosing--;
        if (SUCCEEDED(com)) CoUninitialize();
        return 0;
    }
};

template <class Session, class Pool>
bool LvCaptureClose(Session session, Pool pool, DWORD wait) {
    if (!session && !pool) return true;
    using Job = LvCaptureJob<Session, Pool>;
    auto* job = new Job{std::move(session), std::move(pool)};
    if (g_lvCapturesClosing++ == 0) g_lvCaptureSince = GetTickCount64();
    HANDLE thread = CreateThread(nullptr, 0, Job::Run, job, 0, nullptr);
    if (!thread) return Job::Run(job), true;
    const bool closed = wait && WaitForSingleObject(thread, wait) == WAIT_OBJECT_0;
    CloseHandle(thread);
    return closed;
}

inline bool LvCaptureStuck() {
    return g_lvCapturesClosing && GetTickCount64() - g_lvCaptureSince > 2000;
}

inline void LvToolReborn() {
    wchar_t path[MAX_PATH], line[MAX_PATH + 100];
    if (!GetModuleFileNameW(nullptr, path, MAX_PATH)) return;
    swprintf_s(line, L"\"%s\" -tool-mod \"%s\"", path, WH_MOD_ID);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(path, line, nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi)) return;
    LvHandlerFailed(L"captura presa no Windows: processo novo", 0, 0);  // Para o saude.py contar.
    TerminateProcess(GetCurrentProcess(), 1);  // A linha presa não deixaria sair de outro jeito.
}
// ==/lv-shared lv-captura==

#undef GetCurrentTime
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Security.Authorization.AppCapabilityAccess.h>

using Microsoft::WRL::ComPtr;

// The capture interop interfaces, which Windhawk's SDK doesn't have (explicit
// GUIDs: __declspec(uuid) is ignored by its compiler).
constexpr GUID kIID_IGraphicsCaptureItemInterop{
    0x3628E81B, 0x3CAC, 0x4C60,
    {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
constexpr GUID kIID_IGraphicsCaptureItem{
    0x79C3F95B, 0x31F7, 0x4EC2,
    {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};
constexpr GUID kIID_IDirect3DDxgiInterfaceAccess{
    0xA9B3D012, 0x3DF2, 0x4EE3,
    {0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1}};

struct IGraphicsCaptureItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND window,
                                              REFIID riid,
                                              void** result) = 0;
    virtual HRESULT __stdcall CreateForMonitor(HMONITOR monitor,
                                               REFIID riid,
                                               void** result) = 0;
};

struct IDirect3DDxgiInterfaceAccess : ::IUnknown {
    virtual HRESULT __stdcall GetInterface(REFIID iid, void** p) = 0;
};

namespace wgc = winrt::Windows::Graphics::Capture;
namespace wgdx = winrt::Windows::Graphics::DirectX;

////////////////////////////////////////////////////////////////////////////////
// Shared between the apps (agents) and the animation process (central).

constexpr WCHAR kCentralClass[] = L"WindowMotionLv.Central";
constexpr ULONG_PTR kEventMagic = 0x574D4C31;  // "WML1"
constexpr WPARAM kUncloakMagic = 0x574D;

enum class EventKind : UINT32 {
    Open = 1,
    Dialog,
    Minimize,
    Restore,
    Morph,
    Switch,
    Lift,
    Settle,
    Cancel,
    Close,
    MaximizeBegin,  // The image before the change goes up (synchronous).
    Maximize,       // The window has its new size: glide to it.
};

// Sent with WM_COPYDATA, the same layout for 32-bit and 64-bit apps.
struct MotionEvent {
    UINT32 kind;
    UINT32 hwnd;  // Window handles are 32-bit values, sign-extended.
    INT32 visible[4];  // Visible bounds before the change (physical pixels).
    INT32 window[4];   // Window rect before the change (physical pixels).
    INT32 point[2];    // Closing: where it's eaten away from (physical).
};

struct Settings {
    bool open;
    int openMs;
    bool dialog;
    int dialogMs;
    bool minimize;
    int minimizeMs;
    int restoreMs;
    bool morph;
    int morphMs;
    bool switching;
    int switchMs;
    bool cascade;
    int cascadeStepMs;
    bool close;
    int closeMs;
    bool maximize;
    int maximizeMs;
    bool dragLift;
    bool shadow;
    bool debugLog;
    bool killHung;  // lv.8
};

Settings g_settings;
UINT g_msgUncloak;
UINT g_msgAck;
UINT g_msgEvent;
UINT g_msgCleanup;
UINT g_msgTrack;

void LoadSettings() {
    auto ms = [](PCWSTR name, int fallback) {
        int value = Wh_GetIntSetting(name);
        return value > 0 ? std::clamp(value, 40, 2000) : fallback;
    };
    int swellMs = ms(L"swellMs", 220);
    g_settings.open = Wh_GetIntSetting(L"open");
    g_settings.openMs = swellMs;
    g_settings.dialog = Wh_GetIntSetting(L"dialog");
    g_settings.dialogMs = swellMs;
    g_settings.minimize = Wh_GetIntSetting(L"minimize");
    g_settings.minimizeMs = swellMs;
    g_settings.restoreMs = swellMs;
    g_settings.close = Wh_GetIntSetting(L"close");
    g_settings.closeMs = ms(L"closeMs", 340);
    g_settings.maximize = Wh_GetIntSetting(L"maximize");
    g_settings.maximizeMs = ms(L"maximizeMs", 300);
    // Size and place changes and switching are left to Windows (the code
    // stays, switched off).
    g_settings.morph = false;
    g_settings.morphMs = 260;
    g_settings.switching = false;
    g_settings.switchMs = 180;
    g_settings.cascade = Wh_GetIntSetting(L"showDesktopCascade");
    g_settings.cascadeStepMs =
        std::clamp(Wh_GetIntSetting(L"cascadeStepMs"), 0, 100);
    g_settings.dragLift = false;
    g_settings.shadow = Wh_GetIntSetting(L"shadow");
    g_settings.debugLog = Wh_GetIntSetting(L"debugLog");
    g_settings.killHung = Wh_GetIntSetting(L"killHung");
}

void RegisterMessages() {
    g_msgUncloak = RegisterWindowMessageW(L"WindowMotionLv.Uncloak");
    g_msgAck = RegisterWindowMessageW(L"WindowMotionLv.Ack");
    g_msgEvent = RegisterWindowMessageW(L"WindowMotionLv.Event");
    g_msgCleanup = RegisterWindowMessageW(L"WindowMotionLv.Cleanup");
    g_msgTrack = RegisterWindowMessageW(L"WindowMotionLv.Track");
}

#define LOG_DEBUG(...)               \
    do {                             \
        if (g_settings.debugLog) {   \
            Wh_Log(__VA_ARGS__);     \
        }                            \
    } while (0)

HWND HwndFromU32(UINT32 value) {
    return (HWND)(LONG_PTR)(LONG)value;
}

// Window rect and visible bounds in physical pixels, whatever the calling
// thread's DPI awareness.
bool GetPhysicalRects(HWND hwnd, RECT* window, RECT* visible) {
    DPI_AWARENESS_CONTEXT previous = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    bool ok = GetWindowRect(hwnd, window);
    if (ok && (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                            visible, sizeof(*visible))) ||
               visible->right <= visible->left)) {
        *visible = *window;
    }
    if (previous) {
        SetThreadDpiAwarenessContext(previous);
    }
    return ok;
}

////////////////////////////////////////////////////////////////////////////////
// Agent: runs inside each app. It only decides when a window is about to
// change in a way that gets an animation, hides (cloaks) the real window while
// the animation process plays its image, and shows it again when told to.

// lv: clicking the X of a window that stopped responding closes the program at once. When an app hangs, the
// DWM puts a "Ghost" window (dwm.exe) in its place, titled "(Não está respondendo)". A click on the ghost's X
// hides it and Windows then waits for the program in the background (later it may ask "Fechar o programa /
// Aguardar"). Here: the ghost was hidden, not minimized, and 300 ms later the program still does not answer
// -> it is ended. (The click cannot be simulated in a test: the ghost is dwm's, and Windows drops simulated
// input to it; only the real mouse works.) Measured 19/12: with a program frozen, a low-level mouse hook gets no input at all, so this
// follows the ghost's window events (out of context, nothing waits) instead of the mouse.
namespace hung {

constexpr UINT kCheckMs = 300;

DWORD g_threadId = 0;
HANDLE g_thread = nullptr;
HWINEVENTHOOK g_eventHook = nullptr;

struct Ghost {
    HWND ghost;
    HWND app;
    DWORD pid;
    ULONGLONG minimizedAt;
};
std::vector<Ghost> g_ghosts;
struct Pending {
    HWND app;
    DWORD pid;
    UINT_PTR timer;
};
std::vector<Pending> g_pending;

using HungWindowFromGhostWindow_t = HWND(WINAPI*)(HWND);
HungWindowFromGhostWindow_t g_hungFromGhost = nullptr;

bool IsGhost(HWND hwnd) {
    wchar_t cls[16];
    return hwnd && GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) && wcscmp(cls, L"Ghost") == 0;
}

std::wstring ProcessName(HANDLE process) {
    wchar_t path[MAX_PATH];
    DWORD size = MAX_PATH;
    if (!QueryFullProcessImageNameW(process, 0, path, &size)) return L"";
    std::wstring name(path, size);
    name = name.substr(name.find_last_of(L'\\') + 1);
    for (auto& c : name) c = static_cast<wchar_t>(towlower(c));
    return name;
}

// A window of the process that still does not answer (IsHungAppWindow asks the system, sends nothing).
struct FrozenSearch {
    DWORD pid;
    bool found;
};
BOOL CALLBACK FindFrozenOf(HWND hwnd, LPARAM param) {
    auto* search = reinterpret_cast<FrozenSearch*>(param);
    DWORD pid = 0;
    if (GetWindowThreadProcessId(hwnd, &pid) && pid == search->pid && IsHungAppWindow(hwnd)) {
        search->found = true;
        return FALSE;
    }
    return TRUE;
}

bool EndProgram(HWND app, DWORD pid) {
    if (!pid || pid == GetCurrentProcessId()) return true;
    DWORD appPid = 0;
    FrozenSearch search{pid, IsWindow(app) && GetWindowThreadProcessId(app, &appPid) && appPid == pid &&
                                 IsHungAppWindow(app)};
    if (!search.found) EnumWindows(FindFrozenOf, reinterpret_cast<LPARAM>(&search));
    if (g_settings.debugLog) Wh_Log(L"hung: check pid %u: still frozen %d", pid, search.found);
    if (!search.found) return true;  // It answered again, or closed by itself.
    HANDLE process = OpenProcess(PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) {
        Wh_Log(L"hung: cannot open %u (%u)", pid, GetLastError());
        return true;
    }
    const std::wstring name = ProcessName(process);
    // The shell and the system stay: ending them is not "closing an app".
    static const wchar_t* const kNever[] = {L"explorer.exe", L"dwm.exe",  L"csrss.exe",    L"winlogon.exe",
                                            L"windhawk.exe", L"lsass.exe", L"services.exe", L"sihost.exe"};
    bool protectedName = name.empty();
    for (const wchar_t* n : kNever) protectedName |= name == n;
    if (protectedName) {
        Wh_Log(L"hung: %s is not ended", name.c_str());
    } else if (TerminateProcess(process, 1)) {
        Wh_Log(L"hung: closed the frozen %s (%u)", name.c_str(), pid);
    } else {
        Wh_Log(L"hung: ending %s failed (%u)", name.c_str(), GetLastError());
    }
    CloseHandle(process);
    return true;
}

void CALLBACK OnEvent(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG idChild, DWORD, DWORD) {
    try {
        if (idObject != OBJID_WINDOW || idChild != CHILDID_SELF || !hwnd) return;
        auto it = std::find_if(g_ghosts.begin(), g_ghosts.end(), [&](const Ghost& g) { return g.ghost == hwnd; });
        switch (event) {
            case EVENT_SYSTEM_FOREGROUND:
            case EVENT_OBJECT_SHOW: {
                if (it != g_ghosts.end() || !IsGhost(hwnd) || !g_hungFromGhost) return;
                HWND app = g_hungFromGhost(hwnd);
                DWORD pid = 0;
                if (app && GetWindowThreadProcessId(app, &pid) && pid) g_ghosts.push_back({hwnd, app, pid, 0});
                if (g_settings.debugLog) {
                    FrozenSearch search{pid, false};
                    EnumWindows(FindFrozenOf, reinterpret_cast<LPARAM>(&search));
                    HANDLE process = OpenProcess(PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                    Wh_Log(L"hung: ghost %p for %p (pid %u, frozen %d, can end %d)", hwnd, app, pid, search.found,
                           process != nullptr);
                    if (process) CloseHandle(process);
                }
                return;
            }
            case EVENT_SYSTEM_MINIMIZESTART:
                if (it != g_ghosts.end()) it->minimizedAt = GetTickCount64();
                return;
            case EVENT_OBJECT_HIDE:
            case EVENT_OBJECT_DESTROY: {
                if (it == g_ghosts.end()) return;
                const Ghost g = *it;
                g_ghosts.erase(it);
                if (g_settings.debugLog)
                    Wh_Log(L"hung: ghost %p %s", hwnd, event == EVENT_OBJECT_HIDE ? L"hidden" : L"gone");
                // Minimized (now or just before) is not a close; a destroyed ghost may be the app recovering.
                if (event != EVENT_OBJECT_HIDE || (g.minimizedAt && GetTickCount64() - g.minimizedAt < 1000))
                    return;
                const UINT_PTR timer = SetTimer(nullptr, 0, kCheckMs, nullptr);
                if (timer) g_pending.push_back({g.app, g.pid, timer});
                return;
            }
        }
    } catch (...) {
        Wh_Log(L"hung: event handler failed");
    }
}

DWORD WINAPI ThreadProc(LPVOID) {
    try {
        g_hungFromGhost = reinterpret_cast<HungWindowFromGhostWindow_t>(
            GetProcAddress(GetModuleHandleW(L"user32.dll"), "HungWindowFromGhostWindow"));
        MSG msg;
        PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // The thread's queue exists now.
        // Foreground (0x0003) up to hide (0x8003): the events between are filtered in OnEvent.
        g_eventHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_OBJECT_HIDE, nullptr, OnEvent, 0, 0,
                                      WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        for (HWND g = FindWindowExW(nullptr, nullptr, L"Ghost", nullptr); g;
             g = FindWindowExW(nullptr, g, L"Ghost", nullptr))
            if (IsWindowVisible(g)) OnEvent(nullptr, EVENT_OBJECT_SHOW, g, OBJID_WINDOW, CHILDID_SELF, 0, 0);
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (msg.message == WM_TIMER && !msg.hwnd) {
                auto it = std::find_if(g_pending.begin(), g_pending.end(),
                                       [&](const Pending& p) { return p.timer == msg.wParam; });
                if (it != g_pending.end()) {
                    KillTimer(nullptr, it->timer);
                    const Pending pending = *it;
                    g_pending.erase(it);
                    try {
                        EndProgram(pending.app, pending.pid);
                    } catch (...) {
                        Wh_Log(L"hung: ending failed");
                    }
                }
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    } catch (...) {
        Wh_Log(L"hung: thread failed");
    }
    for (const Pending& p : g_pending) KillTimer(nullptr, p.timer);
    g_pending.clear();
    g_ghosts.clear();
    if (g_eventHook) UnhookWinEvent(g_eventHook);
    g_eventHook = nullptr;
    return 0;
}

void Start() {
    if (g_thread) return;
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
}

void Stop() {
    if (!g_thread) return;
    for (int i = 0; i < 50 && !PostThreadMessageW(g_threadId, WM_QUIT, 0, 0); i++) Sleep(50);
    WaitForSingleObject(g_thread, 5000);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

}  // namespace hung

namespace agent {

constexpr UINT_PTR kSubclassId = 0x574D4C;
constexpr UINT_PTR kOpenTimer = 0x574D0001;
constexpr UINT_PTR kWatchdogTimer = 0x574D0002;
constexpr UINT kOpenWaitMs = 40;      // At most this long for a first paint.
constexpr UINT kWatchdogMs = 250;     // How often a hidden window is checked.
constexpr DWORD kMaxCloakMs = 1500;   // Shown again after this, whatever.

struct WinState {
    bool cloaked = false;
    bool centralOwns = false;  // The animation process will show it again.
    bool transitionsOff = false;
    DWORD cloakTick = 0;
    bool openPending = false;
    EventKind openKind = EventKind::Open;
    bool restorePending = false;
    bool morphPending = false;
    RECT morphFromVisible{};
    RECT morphFromWindow{};
    bool switchPending = false;
    bool liftSent = false;
    bool minimizing = false;
    bool hiding = false;
    bool sizeCommand = false;
    bool inMoveLoop = false;
    bool sizing = false;
    bool zoomed = false;  // Maximized, as of the last change.
    bool maximizePending = false;
    int inside = 0;     // Calls to the app's own code that still need this state when they return.
    bool gone = false;  // The window was destroyed inside one of them: the outermost deletes.
};

std::atomic<bool> g_unloading;
std::mutex g_trackedLock;
std::unordered_set<HWND> g_tracked;
DWORD g_shellProcessId;

LRESULT CALLBACK SubclassProc(HWND hwnd,
                              UINT msg,
                              WPARAM wParam,
                              LPARAM lParam,
                              UINT_PTR id,
                              DWORD_PTR refData);

HWND FindCentral() {
    return FindWindowExW(HWND_MESSAGE, nullptr, kCentralClass, nullptr);
}

bool SendEvent(EventKind kind,
               HWND hwnd,
               const RECT* visible = nullptr,
               const RECT* window = nullptr,
               const POINT* point = nullptr) {
    HWND central = FindCentral();
    if (!central) {
        return false;
    }
    MotionEvent event{};
    event.kind = (UINT32)kind;
    event.hwnd = (UINT32)(ULONG_PTR)hwnd;
    RECT v{}, w{};
    if (!visible || !window) {
        GetPhysicalRects(hwnd, &w, &v);
        visible = &v;
        window = &w;
    }
    event.visible[0] = visible->left;
    event.visible[1] = visible->top;
    event.visible[2] = visible->right;
    event.visible[3] = visible->bottom;
    event.window[0] = window->left;
    event.window[1] = window->top;
    event.window[2] = window->right;
    event.window[3] = window->bottom;
    if (point) {
        event.point[0] = point->x;
        event.point[1] = point->y;
    }

    COPYDATASTRUCT data{kEventMagic, sizeof(event), &event};
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(central, WM_COPYDATA, (WPARAM)hwnd,
                             (LPARAM)&data,
                             SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT,
                             kind == EventKind::Close ||
                                     kind == EventKind::MaximizeBegin
                                 ? 120
                                 : 150,
                             &result)) {
        Wh_Log(L"The animation process didn't answer (%u)", GetLastError());
        return false;
    }
    return result == 1;
}

// Events without geometry: posted, the app never waits.
bool PostEvent(EventKind kind, HWND hwnd) {
    HWND central = FindCentral();
    return central && PostMessageW(central, g_msgEvent, (WPARAM)kind,
                                   (LPARAM)(UINT32)(ULONG_PTR)hwnd);
}

void SetTransitionsOff(HWND hwnd, WinState* s, bool off) {
    // Only undo what this mod did: an app may disable them itself.
    if (s->transitionsOff == off) {
        return;
    }
    BOOL value = off;
    if (SUCCEEDED(DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED,
                                        &value, sizeof(value)))) {
        s->transitionsOff = off;
    }
}

bool Cloak(HWND hwnd, WinState* s) {
    if (s->cloaked) {
        return true;
    }
    BOOL value = TRUE;
    HRESULT hr =
        DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &value, sizeof(value));
    if (FAILED(hr)) {
        LOG_DEBUG(L"Cloak failed for %p: 0x%08X", hwnd, hr);
        return false;
    }
    s->cloaked = true;
    s->centralOwns = false;
    s->cloakTick = GetTickCount();
    SetTimer(hwnd, kWatchdogTimer, kWatchdogMs, nullptr);
    return true;
}

// notify: the animation process is told to drop the window's image (unless
// it's the one that asked).
void Uncloak(HWND hwnd, WinState* s, bool notify = true) {
    if (!s->cloaked) {
        return;
    }
    if (notify && s->centralOwns) {
        PostEvent(EventKind::Cancel, hwnd);
    }
    BOOL value = FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &value, sizeof(value));
    s->cloaked = false;
    s->centralOwns = false;
    KillTimer(hwnd, kWatchdogTimer);
}

// Sends the event for a window this mod just hid; shows it again if the
// animation process can't take it.
void Handover(HWND hwnd,
              WinState* s,
              EventKind kind,
              const RECT* visible = nullptr,
              const RECT* window = nullptr) {
    bool sent = kind == EventKind::Morph
                    ? SendEvent(kind, hwnd, visible, window)
                    : PostEvent(kind, hwnd);
    if (sent) {
        s->centralOwns = true;
        s->cloakTick = GetTickCount();
    } else if (s->cloaked) {
        Uncloak(hwnd, s);
    }
}

bool IsExcludedClass(HWND hwnd) {
    WCHAR name[64];
    if (!GetClassNameW(hwnd, name, ARRAYSIZE(name))) {
        return true;
    }
    static const PCWSTR kExcluded[] = {
        L"#32768",
        L"tooltips_class32",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Progman",
        L"WorkerW",
        L"Windows.UI.Core.CoreWindow",
        L"ForegroundStaging",
        L"MultitaskingViewFrame",
        L"TaskListThumbnailWnd",
        L"Xaml_WindowedPopupClass",
        L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland",
        L"NotifyIconOverflowWindow",
        L"SysShadow",
        L"IME",
        L"MSCTFIME UI",
        L"ConsoleWindowClass",  // Animated by its host (conhost) instead.
        // lv.15: same owner trick in a modern terminal (ConPTY): the window is conhost's, but the system reports the
        // console program as its owner. Subclassing it from there read conhost's memory and crashed the program (P-054).
        L"PseudoConsoleWindow",
    };
    for (PCWSTR excluded : kExcluded) {
        if (_wcsicmp(name, excluded) == 0) {
            return true;
        }
    }
    return false;
}

// A top-level window that may become an app window. Its style can still
// change after it's created, so the real check happens when it's shown.
bool IsTopLevel(HWND hwnd) {
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    return !(style & WS_CHILD) &&
           GetAncestor(hwnd, GA_PARENT) == GetDesktopWindow();
}

bool IsAppWindowStyle(HWND hwnd) {
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (style & WS_CHILD) {
        return false;
    }
    if ((exStyle & WS_EX_TOOLWINDOW) && !(exStyle & WS_EX_APPWINDOW)) {
        return false;
    }
    if (exStyle & (WS_EX_NOACTIVATE | WS_EX_TRANSPARENT)) {
        return false;
    }
    bool caption = (style & WS_CAPTION) == WS_CAPTION;
    if ((exStyle & WS_EX_LAYERED) && !caption) {
        return false;
    }
    return caption || (style & WS_THICKFRAME) || (exStyle & WS_EX_APPWINDOW) ||
           (exStyle & WS_EX_DLGMODALFRAME);
}

bool IsDialog(HWND hwnd) {
    if (GetWindow(hwnd, GW_OWNER)) {
        return true;
    }
    WCHAR name[16];
    return GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           wcscmp(name, L"#32770") == 0;
}

bool IsCloakedByOthers(HWND hwnd) {
    DWORD cloaked = 0;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                           sizeof(cloaked))) &&
           cloaked;
}

// Whether a window that's about to be shown at this rect (in its own DPI
// context) gets the opening animation.
bool CanAnimateShow(HWND hwnd, const RECT& rect) {
    // LvMotionSkip (docs/CONEXOES.md): the window animates itself (the
    // lv-convert tool cards) or another mod is animating it (Flip 3D).
    if (!IsAppWindowStyle(hwnd) || IsExcludedClass(hwnd) || IsIconic(hwnd) ||
        IsCloakedByOthers(hwnd) || GetPropW(hwnd, L"LvMotionSkip") ||
        LvIsGameWindow(hwnd, &rect)) {
        return false;
    }
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (rect.left <= -30000 || width < 120 || height < 60) {
        return false;
    }
    // A borderless window covering its monitor, maximized too: a game or a
    // video player.
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    if ((style & WS_CAPTION) != WS_CAPTION) {
        HMONITOR monitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONULL);
        MONITORINFO info{sizeof(info)};
        if (!monitor || !GetMonitorInfoW(monitor, &info)) {
            return false;
        }
        if (rect.left <= info.rcMonitor.left &&
            rect.top <= info.rcMonitor.top &&
            rect.right >= info.rcMonitor.right &&
            rect.bottom >= info.rcMonitor.bottom) {
            return false;
        }
    }
    return true;
}

// Whether a window is behind another normal window it overlaps.
bool IsCovered(HWND hwnd) {
    RECT rect;
    if (!GetWindowRect(hwnd, &rect)) {
        return false;
    }
    for (HWND above = GetWindow(hwnd, GW_HWNDPREV); above;
         above = GetWindow(above, GW_HWNDPREV)) {
        if (!IsWindowVisible(above) || IsIconic(above) ||
            (GetWindowLongPtrW(above, GWL_EXSTYLE) & WS_EX_TOPMOST) ||
            IsCloakedByOthers(above)) {
            continue;
        }
        RECT other, overlap;
        if (GetWindowRect(above, &other) &&
            IntersectRect(&overlap, &rect, &other) &&
            (overlap.right - overlap.left) * (overlap.bottom - overlap.top) >
                64 * 64) {
            return true;
        }
    }
    return false;
}

// A window brought to the front by a click on the taskbar (or its previews):
// the mouse is over explorer's shell and Alt isn't held (Alt+Tab has its own
// mod).
bool IsSwitchFromTaskbar(HWND hwnd) {
    if (GetAsyncKeyState(VK_MENU) & 0x8000) {
        return false;
    }
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return false;
    }
    HWND under = WindowFromPoint(pt);
    if (!under) {
        return false;
    }
    HWND root = GetAncestor(under, GA_ROOT);
    if (root == hwnd) {
        return false;
    }
    if (!g_shellProcessId) {
        GetWindowThreadProcessId(GetShellWindow(), &g_shellProcessId);
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(root, &processId);
    return processId && processId == g_shellProcessId;
}

// Where a closing window is eaten away from: the click that closed it (the
// mouse is still over the window), else its X button.
POINT ClosePoint(HWND hwnd, const RECT& visible) {
    POINT pt{};
    DPI_AWARENESS_CONTEXT previous = SetThreadDpiAwarenessContext(
        DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    bool cursor = GetCursorPos(&pt);
    if (previous) {
        SetThreadDpiAwarenessContext(previous);
    }
    if (cursor && PtInRect(&visible, pt)) {
        return pt;
    }
    double scale = (GetDpiForWindow(hwnd) ?: 96) / 96.0;
    return {visible.right - (LONG)std::lround(23 * scale),
            visible.top + (LONG)std::lround(16 * scale)};
}

void SendOpen(HWND hwnd, WinState* s) {
    if (!s->openPending) {
        return;
    }
    s->openPending = false;
    KillTimer(hwnd, kOpenTimer);
    if (!s->cloaked) {
        return;
    }
    Handover(hwnd, s, s->openKind);
    LOG_DEBUG(L"Open %p sent (%s)", hwnd,
              s->centralOwns ? L"animating" : L"shown right away");
}

void OnChanging(HWND hwnd, WinState* s, const WINDOWPOS* wp) {
    if (g_unloading) {
        return;
    }
    bool visible = IsWindowVisible(hwnd);

    if ((wp->flags & SWP_SHOWWINDOW) && !visible) {
        RECT rect;
        GetWindowRect(hwnd, &rect);
        if (!(wp->flags & SWP_NOMOVE)) {
            OffsetRect(&rect, wp->x - rect.left, wp->y - rect.top);
        }
        if (!(wp->flags & SWP_NOSIZE)) {
            rect.right = rect.left + wp->cx;
            rect.bottom = rect.top + wp->cy;
        }
        bool dialog = IsDialog(hwnd);
        bool wanted = dialog ? g_settings.dialog : g_settings.open;
        if (wanted && CanAnimateShow(hwnd, rect) && FindCentral()) {
            SetTransitionsOff(hwnd, s, true);
            if (Cloak(hwnd, s)) {
                s->openPending = true;
                s->openKind = dialog ? EventKind::Dialog : EventKind::Open;
                return;
            }
        }
        SetTransitionsOff(hwnd, s, false);
        return;
    }

    if ((wp->flags & SWP_HIDEWINDOW) && visible) {
        s->hiding = true;
        RECT rect;
        if (g_settings.close && !s->cloaked && GetWindowRect(hwnd, &rect) &&
            CanAnimateShow(hwnd, rect) && FindCentral()) {
            SetTransitionsOff(hwnd, s, true);
            RECT window, visibleRect;
            GetPhysicalRects(hwnd, &window, &visibleRect);
            POINT point = ClosePoint(hwnd, visibleRect);
            // Synchronous: the animation process takes the window's image
            // and puts it up before the window goes away.
            if (SendEvent(EventKind::Close, hwnd, &visibleRect, &window,
                          &point)) {
                return;
            }
        }
        // Otherwise the Windows animation.
        SetTransitionsOff(hwnd, s, false);
        return;
    }

    if (!visible) {
        return;
    }

    RECT current;
    if (!GetWindowRect(hwnd, &current)) {
        return;
    }
    int x = (wp->flags & SWP_NOMOVE) ? current.left : wp->x;
    int y = (wp->flags & SWP_NOMOVE) ? current.top : wp->y;
    int cx = (wp->flags & SWP_NOSIZE) ? current.right - current.left : wp->cx;
    int cy = (wp->flags & SWP_NOSIZE) ? current.bottom - current.top : wp->cy;
    bool currentMinimized = current.left <= -30000 && current.top <= -30000;
    bool newMinimized = x <= -30000 && y <= -30000;

    // A game in full screen leaves and comes back on its own: hidden while it
    // takes the exclusive screen, it loses it at once and minimizes itself
    // (World of Tanks; docs/PROBLEMAS.md P-028).
    if (newMinimized != currentMinimized) {
        RECT next{x, y, x + cx, y + cy};
        if (LvIsGameWindow(hwnd, newMinimized ? &current : &next)) {
            LOG_DEBUG(L"Full-screen game %p: left alone", hwnd);
            s->openPending = false;
            s->minimizing = newMinimized;
            SetTransitionsOff(hwnd, s, false);
            return;
        }
    }

    if (newMinimized && !currentMinimized) {
        s->openPending = false;
        if (g_settings.minimize && FindCentral()) {
            SetTransitionsOff(hwnd, s, true);
            RECT window, visibleRect;
            GetPhysicalRects(hwnd, &window, &visibleRect);
            // Synchronous: the animation process shows the window's image at
            // its place before the window itself goes away.
            if (!SendEvent(EventKind::Minimize, hwnd, &visibleRect, &window)) {
                SetTransitionsOff(hwnd, s, false);
            }
        } else {
            SetTransitionsOff(hwnd, s, false);
        }
        s->minimizing = true;
        return;
    }

    if (currentMinimized && !newMinimized) {
        // Flip 3D (lv) brings this window back behind its overlay and marks
        // it (LvMotionSkip, docs/CONEXOES.md): one animation, not two.
        if (GetPropW(hwnd, L"LvMotionSkip")) {
            SetTransitionsOff(hwnd, s, false);
            return;
        }
        if (g_settings.minimize && FindCentral()) {
            SetTransitionsOff(hwnd, s, true);
            if (Cloak(hwnd, s)) {
                s->restorePending = true;
                return;
            }
        }
        SetTransitionsOff(hwnd, s, false);
        return;
    }

    if (currentMinimized) {
        return;
    }

    // Maximized or restored down (not dragged off the top, not full screen):
    // the image as it is goes up first, then the window is hidden while it
    // takes its new size.
    bool zoomed = IsZoomed(hwnd);
    if (zoomed != s->zoomed && !s->inMoveLoop && !s->cloaked &&
        g_settings.maximize) {
        s->zoomed = zoomed;
        int threshold = MulDiv(48, GetDpiForWindow(hwnd) ?: 96, 96);
        RECT next{x, y, x + cx, y + cy};
        bool big =
            std::abs(cx - (current.right - current.left)) >= threshold ||
            std::abs(cy - (current.bottom - current.top)) >= threshold;
        if (big && CanAnimateShow(hwnd, next) && FindCentral()) {
            SetTransitionsOff(hwnd, s, true);
            RECT window, visibleRect;
            GetPhysicalRects(hwnd, &window, &visibleRect);
            if (SendEvent(EventKind::MaximizeBegin, hwnd, &visibleRect,
                          &window)) {
                if (Cloak(hwnd, s)) {
                    s->centralOwns = true;
                    s->maximizePending = true;
                    return;
                }
                PostEvent(EventKind::Cancel, hwnd);
            }
            SetTransitionsOff(hwnd, s, false);
            return;
        }
    }

    if (!g_settings.morph && !g_settings.dragLift && !g_settings.switching) {
        SetTransitionsOff(hwnd, s, false);
        return;
    }

    bool moved = x != current.left || y != current.top;
    bool resized = cx != current.right - current.left ||
                   cy != current.bottom - current.top;
    int threshold = MulDiv(48, GetDpiForWindow(hwnd) ?: 96, 96);
    bool bigSize = std::abs(cx - (current.right - current.left)) >= threshold ||
                   std::abs(cy - (current.bottom - current.top)) >= threshold;
    bool bigMove = std::abs(x - current.left) >= threshold ||
                   std::abs(y - current.top) >= threshold;

    if (s->inMoveLoop) {
        if (s->sizing) {
            return;  // Resized by the user: follows the mouse as usual.
        }
        if (resized && bigSize && g_settings.morph && FindCentral()) {
            // A maximized or snapped window dragged off: it shrinks back to
            // its size under the mouse.
            GetPhysicalRects(hwnd, &s->morphFromWindow, &s->morphFromVisible);
            if (Cloak(hwnd, s)) {
                s->morphPending = true;
            }
            return;
        }
        if (moved && g_settings.dragLift && !s->liftSent) {
            // Only the shadow lifts: the window isn't hidden while dragged.
            s->liftSent = PostEvent(EventKind::Lift, hwnd) || true;
        }
        return;
    }

    if ((bigSize || bigMove) && g_settings.morph && FindCentral()) {
        SetTransitionsOff(hwnd, s, true);
        GetPhysicalRects(hwnd, &s->morphFromWindow, &s->morphFromVisible);
        if (Cloak(hwnd, s)) {
            s->morphPending = true;
        }
        return;
    }

    if (!(wp->flags & SWP_NOZORDER) && wp->hwndInsertAfter == HWND_TOP &&
        g_settings.switching && !s->cloaked && IsSwitchFromTaskbar(hwnd) &&
        IsCovered(hwnd) && FindCentral() && Cloak(hwnd, s)) {
        s->switchPending = true;
    }
}

bool IsBigChange(const RECT& a, const RECT& b, HWND hwnd) {
    int threshold = MulDiv(40, GetDpiForWindow(hwnd) ?: 96, 96);
    return std::abs(a.left - b.left) >= threshold ||
           std::abs(a.top - b.top) >= threshold ||
           std::abs(a.right - b.right) >= threshold ||
           std::abs(a.bottom - b.bottom) >= threshold;
}

void OnChanged(HWND hwnd, WinState* s, const WINDOWPOS* wp) {
    if (!IsIconic(hwnd)) {
        s->zoomed = IsZoomed(hwnd);
    }

    if (s->maximizePending) {
        s->maximizePending = false;
        Handover(hwnd, s, EventKind::Maximize);
        LOG_DEBUG(L"Maximize %p", hwnd);
        return;
    }

    if (s->hiding) {
        s->hiding = false;
        s->openPending = false;
        KillTimer(hwnd, kOpenTimer);
        Uncloak(hwnd, s);
        return;
    }

    if (s->minimizing) {
        s->minimizing = false;
        // Hidden mid-animation: it's minimized now, show it again so it
        // keeps its taskbar button and preview.
        // The minimize image is already playing: don't cancel it.
        Uncloak(hwnd, s, false);
        return;
    }

    if (s->openPending && (wp->flags & SWP_SHOWWINDOW)) {
        // Sent at the first paint, or after a short wait for apps that draw
        // without WM_PAINT.
        SetTimer(hwnd, kOpenTimer, kOpenWaitMs, nullptr);
        return;
    }

    if (s->restorePending) {
        s->restorePending = false;
        Handover(hwnd, s, EventKind::Restore);
        LOG_DEBUG(L"Restore %p", hwnd);
        return;
    }

    if (s->morphPending) {
        s->morphPending = false;
        RECT window, visibleRect;
        GetPhysicalRects(hwnd, &window, &visibleRect);
        if (!IsBigChange(window, s->morphFromWindow, hwnd)) {
            // The app kept (most of) its size: nothing to animate.
            if (!s->centralOwns && !s->inMoveLoop) {
                Uncloak(hwnd, s);
            }
            return;
        }
        Handover(hwnd, s, EventKind::Morph, &s->morphFromVisible,
                 &s->morphFromWindow);
        LOG_DEBUG(L"Morph %p", hwnd);
        return;
    }

    if (s->switchPending) {
        s->switchPending = false;
        Handover(hwnd, s, EventKind::Switch);
        LOG_DEBUG(L"Switch %p", hwnd);
    }
}

void Untrack(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_trackedLock);
    g_tracked.erase(hwnd);
}

// An app may destroy its window while it answers one of our messages (a dialog that closes itself as it is shown).
void Forget(WinState* s) {
    if (s->inside) s->gone = true;
    else delete s;
}

// Undoes everything on the window's own thread.
void CleanupWindow(HWND hwnd, WinState* s) {
    KillTimer(hwnd, kOpenTimer);
    KillTimer(hwnd, kWatchdogTimer);
    if (s->cloaked) {
        Uncloak(hwnd, s);
    }
    SetTransitionsOff(hwnd, s, false);
    RemoveWindowSubclass(hwnd, SubclassProc, kSubclassId);
    Untrack(hwnd);
    Forget(s);
}

// The app first; false when the window is gone, and the state with it.
bool AppFirst(HWND hwnd, WinState* s, UINT msg, WPARAM wParam, LPARAM lParam, LRESULT* result) {
    s->inside++;
    *result = DefSubclassProc(hwnd, msg, wParam, lParam);
    s->inside--;
    if (!s->gone) return true;
    if (!s->inside) delete s;
    return false;
}

LRESULT CALLBACK SubclassProc(HWND hwnd,
                              UINT msg,
                              WPARAM wParam,
                              LPARAM lParam,
                              UINT_PTR id,
                              DWORD_PTR refData) {
    WinState* s = (WinState*)refData;
    LRESULT result = 0;

    if (msg == g_msgUncloak && g_msgUncloak) {
        if (wParam == kUncloakMagic) {
            Uncloak(hwnd, s, false);
            // Back to the Windows animations for everything else (maximize,
            // Snap, closing).
            SetTransitionsOff(hwnd, s, false);
            HWND central = FindCentral();
            if (central) {
                PostMessageW(central, g_msgAck,
                             (WPARAM)(UINT32)(ULONG_PTR)hwnd, 0);
            }
            return 0;
        }
    } else if (msg == g_msgCleanup && g_msgCleanup) {
        CleanupWindow(hwnd, s);
        return 0;
    }

    switch (msg) {
        case WM_WINDOWPOSCHANGING: {
            // After the app: it may still change the position or size.
            if (AppFirst(hwnd, s, msg, wParam, lParam, &result)) OnChanging(hwnd, s, (const WINDOWPOS*)lParam);
            return result;
        }

        case WM_WINDOWPOSCHANGED: {
            if (AppFirst(hwnd, s, msg, wParam, lParam, &result)) OnChanged(hwnd, s, (const WINDOWPOS*)lParam);
            return result;
        }

        case WM_PAINT: {
            if (AppFirst(hwnd, s, msg, wParam, lParam, &result) && s->openPending && IsWindowVisible(hwnd)) {
                SendOpen(hwnd, s);
            }
            return result;
        }

        case WM_TIMER:
            if (wParam == kOpenTimer) {
                SendOpen(hwnd, s);
                return 0;
            }
            if (wParam == kWatchdogTimer) {
                if (!s->cloaked) {
                    KillTimer(hwnd, kWatchdogTimer);
                } else if (!FindCentral()) {
                    Wh_Log(L"The animation process is gone, showing %p", hwnd);
                    Uncloak(hwnd, s);
                } else if (!s->inMoveLoop && !s->openPending &&
                           GetTickCount() - s->cloakTick > kMaxCloakMs) {
                    Wh_Log(L"Animation of %p timed out, showing it", hwnd);
                    Uncloak(hwnd, s);
                }
                return 0;
            }
            break;

        case WM_SYSCOMMAND:
            s->sizeCommand = (wParam & 0xFFF0) == SC_SIZE;
            break;

        case WM_ENTERSIZEMOVE:
            s->inMoveLoop = true;
            s->sizing = s->sizeCommand;
            s->liftSent = false;
            break;

        case WM_SIZING:
            s->sizing = true;
            break;

        case WM_EXITSIZEMOVE: {
            if (!AppFirst(hwnd, s, msg, wParam, lParam, &result)) return result;
            bool lifted = s->liftSent;
            s->inMoveLoop = false;
            s->sizing = false;
            s->sizeCommand = false;
            s->liftSent = false;
            if (lifted) {
                PostEvent(EventKind::Settle, hwnd);
            }
            return result;
        }

        case WM_NCDESTROY: {
            if (s->cloaked || s->liftSent) {
                PostEvent(EventKind::Cancel, hwnd);
            }
            RemoveWindowSubclass(hwnd, SubclassProc, kSubclassId);
            Untrack(hwnd);
            result = DefSubclassProc(hwnd, msg, wParam, lParam);
            Forget(s);
            return result;
        }
    }

    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

// On the window's own thread.
void TrackOnOwnThread(HWND hwnd) {
    if (g_unloading || !IsTopLevel(hwnd) || IsExcludedClass(hwnd)) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_trackedLock);
        if (!g_tracked.insert(hwnd).second) {
            return;
        }
    }
    WinState* s = new WinState();
    s->zoomed = IsZoomed(hwnd);
    if (!SetWindowSubclass(hwnd, SubclassProc, kSubclassId, (DWORD_PTR)s)) {
        Untrack(hwnd);
        delete s;
        return;
    }
    // The animation process may run at a higher integrity level than an
    // elevated app; it must still be able to show the window again.
    ChangeWindowMessageFilterEx(hwnd, g_msgUncloak, MSGFLT_ALLOW, nullptr);
}

LRESULT CALLBACK TrackHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_msgTrack && cwp->wParam == kSubclassId) {
            TrackOnOwnThread(cwp->hwnd);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// Windows that existed before the mod was loaded.
void TrackExistingWindow(HWND hwnd) {
    DWORD threadId = GetWindowThreadProcessId(hwnd, nullptr);
    if (!threadId) {
        return;
    }
    if (threadId == GetCurrentThreadId()) {
        TrackOnOwnThread(hwnd);
        return;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, TrackHookProc, nullptr,
                                   threadId);
    if (!hook) {
        return;
    }
    DWORD_PTR result;
    SendMessageTimeoutW(hwnd, g_msgTrack, kSubclassId, 0, SMTO_ABORTIFHUNG,
                        1000, &result);
    UnhookWindowsHookEx(hook);
}

BOOL CALLBACK EnumOwnWindowsProc(HWND hwnd, LPARAM) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    if (processId == GetCurrentProcessId() && IsTopLevel(hwnd)) {
        TrackExistingWindow(hwnd);
    }
    return TRUE;
}

bool IsExcludedByUser() {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        return false;
    }
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    for (int i = 0;; i++) {
        PCWSTR excluded = Wh_GetStringSetting(L"excludedApps[%d]", i);
        bool done = !*excluded;
        bool match = !done && _wcsicmp(excluded, name) == 0;
        Wh_FreeStringSetting(excluded);
        if (done) {
            return false;
        }
        if (match) {
            return true;
        }
    }
}

// lv.8: the frozen-program watch runs in one process only, the Explorer.
bool InExplorer() {
    wchar_t path[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!n || n == MAX_PATH) return false;
    const wchar_t* name = wcsrchr(path, L'\\');
    return name && _wcsicmp(name + 1, L"explorer.exe") == 0;
}

// lv.8: the in-context EVENT_OBJECT_CREATE hook stopped working: SetWinEventHook(WINEVENT_INCONTEXT) fails
// with 126 in every process, also per thread and global (measured 19/12, also lv.7), so nothing was animated.
// Each process hooks its own window creation instead; the subclass is in place before the window is shown
// (apps create it hidden and then show it; one created already visible just skips the open animation).
using CreateWindowExW_t = decltype(&CreateWindowExW);
using CreateWindowExA_t = decltype(&CreateWindowExA);
CreateWindowExW_t g_createWindowExWOriginal;
CreateWindowExA_t g_createWindowExAOriginal;

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND hwnd = g_createWindowExWOriginal(exStyle, className, windowName, style, x, y, width, height, parent, menu,
                                          instance, param);
    if (hwnd && !(style & WS_CHILD)) TrackOnOwnThread(hwnd);
    return hwnd;
}

HWND WINAPI CreateWindowExA_Hook(DWORD exStyle, LPCSTR className, LPCSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND hwnd = g_createWindowExAOriginal(exStyle, className, windowName, style, x, y, width, height, parent, menu,
                                          instance, param);
    if (hwnd && !(style & WS_CHILD)) TrackOnOwnThread(hwnd);
    return hwnd;
}

bool Init() {
    if (IsExcludedByUser()) {
        return false;
    }
    if (!WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &g_createWindowExWOriginal) ||
        !WindhawkUtils::SetFunctionHook(CreateWindowExA, CreateWindowExA_Hook, &g_createWindowExAOriginal)) {
        Wh_Log(L"Hooking window creation failed");
        return false;
    }
    return true;
}


void AfterInit() {
    EnumWindows(EnumOwnWindowsProc, 0);
    if (g_settings.killHung && InExplorer()) hung::Start();
}

void Uninit() {
    hung::Stop();
    g_unloading = true;
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_trackedLock);
        windows.assign(g_tracked.begin(), g_tracked.end());
    }
    for (HWND hwnd : windows) {
        DWORD_PTR result;
        if (!SendMessageTimeoutW(hwnd, g_msgCleanup, 0, 0, SMTO_NORMAL, 2000,
                                 &result)) {
            Wh_Log(L"Window %p didn't answer the cleanup", hwnd);
        }
    }
}

}  // namespace agent

////////////////////////////////////////////////////////////////////////////////
// Central: the animation process. It plays every animation with the live
// image of the window (a DWM thumbnail), on an overlay above everything, plus
// a soft shadow drawn by Direct2D, one frame per screen refresh.

namespace central {

double g_secondsPerTick;

double Now() {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return counter.QuadPart * g_secondsPerTick;
}

// Frames are applied this far into each refresh, well after the compositor
// picked up the previous frame and well before it picks up the next one.
constexpr double kVsyncPhase = 0.2;

struct FrameClock {
    HANDLE timer = nullptr;
    double period = 1.0 / 180;
    double lastSlot = 0;
    bool vsync = false;
    int frames = 0;
    int skipped = 0;
    double firstSlot = 0;
    double worstGap = 0;

    void ResetStats() {
        lastSlot = 0;
        frames = 0;
        skipped = 0;
        firstSlot = 0;
        worstGap = 0;
    }
};

bool ReadCompositorTiming(double* vblank, double* period) {
    DWM_TIMING_INFO timing{};
    timing.cbSize = sizeof(timing);
    if (FAILED(DwmGetCompositionTimingInfo(nullptr, &timing)) ||
        !timing.qpcRefreshPeriod || !timing.qpcVBlank) {
        return false;
    }
    *vblank = timing.qpcVBlank * g_secondsPerTick;
    *period = timing.qpcRefreshPeriod * g_secondsPerTick;
    return *period > 0.001 && *period < 0.05;
}

// The time of the next frame: the latest refresh moment that has come if it
// didn't get a frame yet, otherwise the next one.
double NextSlot(FrameClock& clock) {
    double now = Now();
    double vblank, period;
    double slot;
    if (ReadCompositorTiming(&vblank, &period)) {
        clock.vsync = true;
        clock.period = period;
        double phase = vblank + period * kVsyncPhase;
        slot = phase + std::floor((now - phase) / period) * period;
        while (clock.lastSlot && slot < clock.lastSlot + period / 2) {
            slot += period;  // Twice after a timer that woke up early.
        }
    } else {
        clock.vsync = false;
        clock.period = 1.0 / 180;
        slot = clock.lastSlot ? clock.lastSlot + clock.period : now;
        if (slot < now - clock.period) {
            slot = now;
        }
    }
    return slot;
}

void CountFrame(FrameClock& clock, double slot) {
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
}

[[clang::no_destroy]] LvFrameMeter g_meter;  // lv: each animation burst, until the last window settles.

void LogFrameStats(const FrameClock& clock, int animations) {
    if (clock.frames < 2 || clock.lastSlot <= clock.firstSlot) {
        return;
    }
    double seconds = clock.lastSlot - clock.firstSlot;
    Wh_Log(L"Animation: %d window(s), %d frames in %.0f ms (%.1f FPS), %d "
           L"refreshes skipped, longest gap %.2f ms, screen %.3f Hz, vsync "
           L"lock %s",
           animations, clock.frames, seconds * 1000,
           (clock.frames - 1) / seconds, clock.skipped, clock.worstGap * 1000,
           1 / clock.period, clock.vsync ? L"on" : L"off");
}

// CSS-style cubic Bézier timing curve.
struct Bezier {
    double x1, y1, x2, y2;

    static double Sample(double a, double b, double t) {
        double u = 1 - t;
        return 3 * u * u * t * a + 3 * u * t * t * b + t * t * t;
    }
    static double Slope(double a, double b, double t) {
        double u = 1 - t;
        return 3 * u * u * a + 6 * u * t * (b - a) + 3 * t * t * (1 - b);
    }
    double operator()(double x) const {
        if (x <= 0) {
            return 0;
        }
        if (x >= 1) {
            return 1;
        }
        double t = x;
        for (int i = 0; i < 8; i++) {
            double error = Sample(x1, x2, t) - x;
            if (std::fabs(error) < 1e-6) {
                return Sample(y1, y2, t);
            }
            double slope = Slope(x1, x2, t);
            if (std::fabs(slope) < 1e-6) {
                break;
            }
            t -= error / slope;
        }
        double lo = 0, hi = 1;
        t = x;
        for (int i = 0; i < 40; i++) {
            double value = Sample(x1, x2, t);
            if (std::fabs(value - x) < 1e-6) {
                break;
            }
            (value < x ? lo : hi) = t;
            t = (lo + hi) / 2;
        }
        return Sample(y1, y2, t);
    }
};

// The same glide as the taskbar mod: fast start, long soft landing.
const Bezier kGlide{0.22, 0.9, 0.26, 1.0};
// Gentle start, long soft landing (opening, restoring).
const Bezier kDecelerate{0.2, 0.0, 0.0, 1.0};
// Eases in and out, like the Windows minimize.
const Bezier kInOut{0.45, 0.0, 0.55, 1.0};
const Bezier kMorph{0.2, 0.0, 0.0, 1.0};
// Closing: the eaten circle starts gently, sweeps, and lands softly.
const Bezier kEat{0.4, 0.0, 0.2, 1.0};
// The Swell scale (the Windows Animations mod's numbers).
constexpr double kSwellScale = 1.18;

double Smoothstep(double edge0, double edge1, double x) {
    if (edge1 <= edge0) {
        return x >= edge1 ? 1 : 0;
    }
    double t = std::clamp((x - edge0) / (edge1 - edge0), 0.0, 1.0);
    return t * t * (3 - 2 * t);
}

double Lerp(double a, double b, double t) {
    return a + (b - a) * t;
}

// What's on screen for a window: its visible bounds (centre and size),
// opacity, how lifted it is and how much shadow it has.
struct Visual {
    double cx = 0, cy = 0, w = 0, h = 0;
    double opacity = 1;
    double lift = 0;
    double shadow = 1;
};

Visual VisualFromRect(const RECT& rc, double opacity = 1) {
    Visual v;
    v.cx = (rc.left + rc.right) / 2.0;
    v.cy = (rc.top + rc.bottom) / 2.0;
    v.w = rc.right - rc.left;
    v.h = rc.bottom - rc.top;
    v.opacity = opacity;
    return v;
}

Visual Scaled(Visual v, double scale) {
    v.w *= scale;
    v.h *= scale;
    return v;
}

enum class Target {
    Live,   // The window's real place, read every frame.
    Fixed,  // A fixed visual (the taskbar button when minimizing).
};

struct Item {
    HWND hwnd = nullptr;
    HTHUMBNAIL thumbnail = nullptr;
    EventKind kind = EventKind::Open;
    Visual from;
    Visual current;
    Visual fixed;
    Target target = Target::Live;
    double start = 0;
    double duration = 0.25;
    const Bezier* ease = &kGlide;
    double fadeFrom = 0, fadeTo = 0.6;  // Part of the animation that fades.
    double liftTarget = 0;
    bool needsUncloak = false;
    bool shadowOnly = false;  // A dragged window: only its lifted shadow.
    bool lifted = false;
    double buttonUpSince = 0;
    bool handingOff = false;
    bool acked = false;
    int framesAfterAck = 0;
    double handoffDeadline = 0;
    // The window's geometry: live, or as it was before it was minimized.
    RECT window{};
    RECT visible{};
    double dpiScale = 1;
    // Swell: in (scale eases in, opacity smoothstep) or out (both ease out).
    bool swell = false;
    bool rising = false;
    // Closing: the window's last image, eaten away from a point.
    ComPtr<ID2D1Bitmap1> snapshot;
    ComPtr<ID2D1BitmapBrush1> snapshotBrush;
    D2D1_RECT_F snapshotSource{};
    D2D1_POINT_2F eatFrom{};
    bool rounded = true;
    double progress = 0;
    bool closing = false;  // Else the image is a ghost under the thumbnail.
    double ghostOpacity = 1;
};

std::vector<std::unique_ptr<Item>> g_items;
HWND g_ipcWnd;
HWND g_hostWnd;    // Hosts the thumbnails.
HWND g_shadowWnd;  // Below it: the shadows (DirectComposition).
RECT g_overlayRect{};
bool g_overlayVisible;
FrameClock g_clock;

// lv: the frame tick. A thread of its own waits on the compositor clock
// (shared/lv-relogio.h) while an animation runs and signals g_lvTick once per
// frame; the animation thread waits for that event while still handling the
// apps' messages. The old wake (vblank + 20 % of a frame, by the DWM timing)
// fell just after the compositor took the frame: every Commit then waited a
// whole frame for the next one (measured 20/12: Commit 5.45 ms of a 5.53 ms
// frame), with the thread deaf to messages meanwhile.
HANDLE g_lvTick = nullptr;      // auto-reset: one per compositor frame
HANDLE g_lvTickWanted = nullptr; // manual-reset: set while the overlay animates
HANDLE g_lvTickStop = nullptr;
HANDLE g_lvTickThread = nullptr;
DWORD WINAPI LvTickProc(void*) {
    LvFrameClock clock;
    const HANDLE idle[2] = {g_lvTickStop, g_lvTickWanted};
    for (;;) {
        if (WaitForMultipleObjects(2, idle, FALSE, INFINITE) != WAIT_OBJECT_0 + 1) return 0;
        clock.Reset();
        while (WaitForSingleObject(g_lvTickWanted, 0) == WAIT_OBJECT_0) {
            if (!clock.Wait(g_lvTickStop)) return 0;
            SetEvent(g_lvTick);
        }
    }
}
bool LvTickStart() {
    g_lvTick = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_lvTickWanted = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_lvTickStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_lvTick && g_lvTickWanted && g_lvTickStop)
        g_lvTickThread = CreateThread(nullptr, 0, LvTickProc, nullptr, 0, nullptr);
    if (g_lvTickThread) SetThreadPriority(g_lvTickThread, THREAD_PRIORITY_TIME_CRITICAL);
    return g_lvTickThread != nullptr;
}
void LvTickStop() {
    if (g_lvTickStop) SetEvent(g_lvTickStop);
    if (g_lvTickThread) { WaitForSingleObject(g_lvTickThread, 2000); CloseHandle(g_lvTickThread); g_lvTickThread = nullptr; }
    for (HANDLE* h : {&g_lvTick, &g_lvTickWanted, &g_lvTickStop})
        if (*h) { CloseHandle(*h); *h = nullptr; }
}
bool PumpMessages();
// Waits for the next frame tick, handling messages meanwhile. false: quit.
bool LvWaitForTick() {
    SetEvent(g_lvTickWanted);
    for (;;) {
        const DWORD result = MsgWaitForMultipleObjectsEx(1, &g_lvTick, 100, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0 || result == WAIT_TIMEOUT) return true;
        if (!PumpMessages()) return false;
    }
}
int g_burstAnimations;
double g_lastMinimizeEvent;
int g_minimizeCascade;
double g_lastRestoreEvent;
int g_restoreCascade;
// lv.11: Show Desktop (Win+D) is a batch of minimizes (or restores) a few ms apart. The first one of a batch
// starts as an ordinary swell; when the second arrives it is switched to the "curtain" too.
HWND g_firstMinimize, g_firstRestore;
// The windows of one Win+D come up to ~100 ms apart and the Windows key is down only for the first ones:
// once it is seen, everything minimized (restored) in the next 400 ms is part of the same Show Desktop.
double g_partMinimizeUntil, g_partRestoreUntil;
constexpr double kPartScale = 0.9, kPartMs = 300;
DWORD g_threadId;
HANDLE g_thread;
bool g_running;

////////////////////////////////////////////////////////////////////////////////
// Shadows: a soft shadow under each animated window, like the one Windows
// draws, so it doesn't pop in when the real window comes back. Two baked
// shadows (resting and lifted) drawn as nine-slices, hollow inside so a
// fading window isn't darkened.

constexpr int kShadowShape = 160;  // Rounded square the shadow is baked for.
constexpr int kShadowMargin = 80;
constexpr int kShadowSize = kShadowShape + 2 * kShadowMargin;
constexpr int kShadowInset = kShadowMargin + kShadowShape / 2 - 8;
constexpr float kCornerRadius = 8;

struct ShadowSpec {
    float sigma;
    float offsetY;
    float alpha;
};
constexpr ShadowSpec kRestingShadow{11, 5, 0.32f};
constexpr ShadowSpec kLiftedShadow{20, 14, 0.42f};

float RoundedRectCoverage(float px, float py, float x0, float y0, float size,
                          float radius) {
    float half = size / 2;
    float qx = std::fabs(px - (x0 + half)) - (half - radius);
    float qy = std::fabs(py - (y0 + half)) - (half - radius);
    float outside = std::hypot(std::max(qx, 0.0f), std::max(qy, 0.0f));
    float inside = std::min(std::max(qx, qy), 0.0f);
    float distance = outside + inside - radius;
    return std::clamp(0.5f - distance, 0.0f, 1.0f);
}

std::vector<UINT32> BakeShadow(const ShadowSpec& spec) {
    const int n = kShadowSize;
    std::vector<float> a(n * n), b(n * n);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            a[y * n + x] = RoundedRectCoverage(
                x + 0.5f, y + 0.5f, kShadowMargin,
                kShadowMargin + spec.offsetY, kShadowShape, kCornerRadius);
        }
    }
    int radius = (int)std::ceil(spec.sigma * 3);
    std::vector<float> kernel(2 * radius + 1);
    float sum = 0;
    for (int i = -radius; i <= radius; i++) {
        kernel[i + radius] = std::exp(-(i * i) / (2 * spec.sigma * spec.sigma));
        sum += kernel[i + radius];
    }
    for (float& k : kernel) {
        k /= sum;
    }
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            float acc = 0;
            for (int i = -radius; i <= radius; i++) {
                int xx = std::clamp(x + i, 0, n - 1);
                acc += a[y * n + xx] * kernel[i + radius];
            }
            b[y * n + x] = acc;
        }
    }
    std::vector<UINT32> pixels(n * n);
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            float acc = 0;
            for (int i = -radius; i <= radius; i++) {
                int yy = std::clamp(y + i, 0, n - 1);
                acc += b[yy * n + x] * kernel[i + radius];
            }
            float hole = RoundedRectCoverage(x + 0.5f, y + 0.5f, kShadowMargin,
                                             kShadowMargin, kShadowShape,
                                             kCornerRadius);
            float alpha = acc * spec.alpha * (1 - hole);
            // Premultiplied black: only the alpha channel.
            pixels[y * n + x] = (UINT32)std::lround(alpha * 255) << 24;
        }
    }
    return pixels;
}

// The shadows are drawn into a DirectComposition surface, not a swap chain:
// nothing calls Present, so overlays like NVIDIA's don't take the process
// for a game.
struct Graphics {
    ComPtr<ID3D11Device> d3d;
    ComPtr<IDXGIDevice> dxgi;
    ComPtr<ID2D1Factory1> d2dFactory;
    ComPtr<ID2D1Device> d2dDevice;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<ID2D1Bitmap1> resting;
    ComPtr<ID2D1Bitmap1> lifted;
    ComPtr<IDCompositionDevice> dcomp;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual> visual;
    ComPtr<IDCompositionSurface> surface;
    wgdx::Direct3D11::IDirect3DDevice captureDevice{nullptr};
    UINT width = 0, height = 0;
    bool failed = false;  // Gave up: animations go on without shadows.
    bool drewLast = false;
};

Graphics g_gfx;

bool HasSnapshots() {
    for (const auto& item : g_items) {
        if (item->snapshot) {
            return true;
        }
    }
    return false;
}

void ReleaseGraphics() {
    // Closing images belong to the device: they go with it.
    std::erase_if(g_items, [](const auto& item) { return item->closing; });
    for (auto& item : g_items) {
        item->snapshot.Reset();
        item->snapshotBrush.Reset();
    }
    // lv.18: without this Commit the compositor keeps the whole device alive (P-047).
    if (g_gfx.target) g_gfx.target->SetRoot(nullptr);
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();
    g_gfx = Graphics{.failed = g_gfx.failed};
}

bool CreateSurface(UINT width, UINT height) {
    Graphics& g = g_gfx;
    g.surface.Reset();
    HRESULT hr = g.dcomp->CreateSurface(width, height,
                                        DXGI_FORMAT_B8G8R8A8_UNORM,
                                        DXGI_ALPHA_MODE_PREMULTIPLIED,
                                        &g.surface);
    if (FAILED(hr) || FAILED(hr = g.visual->SetContent(g.surface.Get())) ||
        FAILED(hr = g.dcomp->Commit())) {
        Wh_Log(L"Shadow surface failed: 0x%08X", hr);
        return false;
    }
    g.width = width;
    g.height = height;
    g.drewLast = true;  // Starts undefined: clear it on the first frame.
    return true;
}

bool CreateGraphics(UINT width, UINT height) {
    static auto d3d11Create = (PFN_D3D11_CREATE_DEVICE)GetProcAddress(
        LoadLibraryW(L"d3d11.dll"), "D3D11CreateDevice");
    using D2D1CreateFactory_t = HRESULT(WINAPI*)(
        D2D1_FACTORY_TYPE, REFIID, const D2D1_FACTORY_OPTIONS*, void**);
    static auto d2dCreate = (D2D1CreateFactory_t)GetProcAddress(
        LoadLibraryW(L"d2d1.dll"), "D2D1CreateFactory");
    using DCompositionCreateDevice_t =
        HRESULT(WINAPI*)(IDXGIDevice*, REFIID, void**);
    static auto dcompCreate = (DCompositionCreateDevice_t)GetProcAddress(
        LoadLibraryW(L"dcomp.dll"), "DCompositionCreateDevice");
    if (!d3d11Create || !d2dCreate || !dcompCreate) {
        Wh_Log(L"Graphics libraries are missing");
        return false;
    }

    Graphics& g = g_gfx;
    const D3D_FEATURE_LEVEL levels[] = {
        D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
    HRESULT hr = d3d11Create(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                             D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels,
                             ARRAYSIZE(levels), D3D11_SDK_VERSION, &g.d3d,
                             nullptr, nullptr);
    if (FAILED(hr) || FAILED(hr = g.d3d.As(&g.dxgi))) {
        Wh_Log(L"D3D11CreateDevice failed: 0x%08X", hr);
        return false;
    }
    // Windows Graphics Capture uses the device from its own threads.
    ComPtr<ID3D11Multithread> multithread;
    if (SUCCEEDED(g.d3d.As(&multithread))) {
        multithread->SetMultithreadProtected(TRUE);
    }
    using CreateDirect3D11DeviceFromDXGIDevice_t =
        HRESULT(WINAPI*)(IDXGIDevice*, IInspectable**);
    static auto createWinrtDevice =
        (CreateDirect3D11DeviceFromDXGIDevice_t)GetProcAddress(
            GetModuleHandleW(L"d3d11.dll"),
            "CreateDirect3D11DeviceFromDXGIDevice");
    winrt::com_ptr<IInspectable> inspectable;
    if (createWinrtDevice &&
        SUCCEEDED(createWinrtDevice(g.dxgi.Get(), inspectable.put()))) {
        try {
            g.captureDevice =
                inspectable.as<wgdx::Direct3D11::IDirect3DDevice>();
        } catch (...) {
        }
    }
    if (!g.captureDevice) {
        Wh_Log(L"No capture device: closing keeps the Windows animation");
    }
    D2D1_FACTORY_OPTIONS options{};
    if (FAILED(hr = d2dCreate(D2D1_FACTORY_TYPE_SINGLE_THREADED,
                              __uuidof(ID2D1Factory1), &options,
                              (void**)g.d2dFactory.GetAddressOf())) ||
        FAILED(hr = g.d2dFactory->CreateDevice(g.dxgi.Get(), &g.d2dDevice)) ||
        FAILED(hr = g.d2dDevice->CreateDeviceContext(
                   D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &g.dc))) {
        Wh_Log(L"Direct2D setup failed: 0x%08X", hr);
        return false;
    }
    g.dc->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);

    D2D1_BITMAP_PROPERTIES1 bitmapProps = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_NONE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED));
    static std::vector<UINT32> restingPixels = BakeShadow(kRestingShadow);
    static std::vector<UINT32> liftedPixels = BakeShadow(kLiftedShadow);
    if (FAILED(hr = g.dc->CreateBitmap(
                   D2D1::SizeU(kShadowSize, kShadowSize), restingPixels.data(),
                   kShadowSize * 4, bitmapProps, &g.resting)) ||
        FAILED(hr = g.dc->CreateBitmap(
                   D2D1::SizeU(kShadowSize, kShadowSize), liftedPixels.data(),
                   kShadowSize * 4, bitmapProps, &g.lifted))) {
        Wh_Log(L"Shadow bitmaps failed: 0x%08X", hr);
        return false;
    }

    if (FAILED(hr = dcompCreate(g.dxgi.Get(), __uuidof(IDCompositionDevice),
                                (void**)g.dcomp.GetAddressOf())) ||
        FAILED(hr = g.dcomp->CreateTargetForHwnd(g_shadowWnd, TRUE,
                                                 &g.target)) ||
        FAILED(hr = g.dcomp->CreateVisual(&g.visual)) ||
        FAILED(hr = g.target->SetRoot(g.visual.Get()))) {
        Wh_Log(L"DirectComposition setup failed: 0x%08X", hr);
        return false;
    }
    return CreateSurface(width, height);
}

// Ready for drawing at the overlay's size; false when nothing is drawn there
// (no shadows and no closing window) or the GPU setup failed.
bool EnsureGraphics(bool force = false) {
    // (Also once more after the last closing window, to clear it.)
    bool needed = force || g_settings.shadow || HasSnapshots() ||
                  (g_gfx.dcomp && g_gfx.drewLast);
    if (!needed || g_gfx.failed) {
        return false;
    }
    UINT width = g_overlayRect.right - g_overlayRect.left;
    UINT height = g_overlayRect.bottom - g_overlayRect.top;
    if (!width || !height) {
        return false;
    }
    if (g_gfx.dcomp && (g_gfx.width != width || g_gfx.height != height) &&
        !CreateSurface(width, height)) {
        ReleaseGraphics();
    }
    if (!g_gfx.dcomp && !CreateGraphics(width, height)) {
        ReleaseGraphics();
        g_gfx.failed = true;
        Wh_Log(L"Shadows are off: the GPU setup failed");
        return false;
    }
    return true;
}

void DrawShadowSlices(ID2D1Bitmap1* bitmap,
                      double left,
                      double top,
                      double right,
                      double bottom,
                      double scale,
                      float opacity) {
    if (opacity <= 0.002f) {
        return;
    }
    double margin = kShadowMargin * scale;
    double inset = kShadowInset * scale;
    double ox0 = std::round(left - margin), oy0 = std::round(top - margin);
    double ox1 = std::round(right + margin), oy1 = std::round(bottom + margin);
    double dx[4] = {ox0, std::round(ox0 + inset), std::round(ox1 - inset), ox1};
    double dy[4] = {oy0, std::round(oy0 + inset), std::round(oy1 - inset), oy1};
    const float s[4] = {0, (float)kShadowInset,
                        (float)(kShadowSize - kShadowInset),
                        (float)kShadowSize};
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (row == 1 && col == 1) {
                continue;  // Hollow: nothing under the window itself.
            }
            if (dx[col + 1] <= dx[col] || dy[row + 1] <= dy[row]) {
                continue;
            }
            D2D1_RECT_F dst{(float)dx[col], (float)dy[row], (float)dx[col + 1],
                            (float)dy[row + 1]};
            D2D1_RECT_F src{s[col], s[row], s[col + 1], s[row + 1]};
            g_gfx.dc->DrawBitmap(bitmap, &dst, opacity,
                                 D2D1_INTERPOLATION_MODE_LINEAR, &src);
        }
    }
}

// The rect an item is drawn at this frame (visible bounds).
void ItemRect(const Item& item,
              double* left,
              double* top,
              double* right,
              double* bottom) {
    const Visual& v = item.current;
    *left = v.cx - v.w / 2;
    *top = v.cy - v.h / 2;
    *right = v.cx + v.w / 2;
    *bottom = v.cy + v.h / 2;
}

// A closing window: its image (with its shadow) inside a layer whose
// opacity is a radial gradient, transparent inside the eaten circle, opaque
// outside it, with a soft edge; the whole layer fades as well.
// The item's image, stretched over its rect this frame.
bool PrepareSnapshotBrush(Item& item, double left, double top, double right,
                          double bottom) {
    ID2D1DeviceContext* dc = g_gfx.dc.Get();
    if (!item.snapshotBrush) {
        D2D1_BITMAP_BRUSH_PROPERTIES1 brushProps =
            D2D1::BitmapBrushProperties1(
                D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                D2D1_INTERPOLATION_MODE_LINEAR);
        if (FAILED(dc->CreateBitmapBrush(item.snapshot.Get(), &brushProps,
                                         nullptr, &item.snapshotBrush))) {
            return false;
        }
    }
    const D2D1_RECT_F& src = item.snapshotSource;
    double sx = (right - left) / std::max(1.0f, src.right - src.left);
    double sy = (bottom - top) / std::max(1.0f, src.bottom - src.top);
    item.snapshotBrush->SetTransform(
        D2D1::Matrix3x2F::Translation(-src.left, -src.top) *
        D2D1::Matrix3x2F::Scale((float)sx, (float)sy) *
        D2D1::Matrix3x2F::Translation((float)left, (float)top));
    return true;
}

void FillSnapshot(Item& item, double left, double top, double right,
                  double bottom, float opacity) {
    ID2D1DeviceContext* dc = g_gfx.dc.Get();
    item.snapshotBrush->SetOpacity(opacity);
    dc->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    D2D1_RECT_F rect{(float)left, (float)top, (float)right, (float)bottom};
    if (item.rounded) {
        float radius = (float)(kCornerRadius * item.dpiScale);
        dc->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius),
                                 item.snapshotBrush.Get());
    } else {
        dc->FillRectangle(rect, item.snapshotBrush.Get());
    }
    dc->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);
}

void DrawClosing(Item& item, double left, double top, double right,
                 double bottom) {
    ID2D1DeviceContext* dc = g_gfx.dc.Get();
    if (!PrepareSnapshotBrush(item, left, top, right, bottom)) {
        return;
    }

    double p = item.progress;
    float cx = item.eatFrom.x - (float)g_overlayRect.left;
    float cy = item.eatFrom.y - (float)g_overlayRect.top;
    double reach = 0;
    for (double x : {left, right}) {
        for (double y : {top, bottom}) {
            reach = std::max(reach, std::hypot(x - cx, y - cy));
        }
    }
    reach += kShadowMargin * item.dpiScale;  // The shadow is eaten too.
    double feather = std::max(reach * 0.38, 64.0 * item.dpiScale);
    double outer = std::max(1.0, kEat(p) * (reach + feather));
    double inner = std::max(0.0, outer - feather);
    D2D1_GRADIENT_STOP stops[] = {
        {(float)(inner / outer), D2D1::ColorF(0, 0, 0, 0)},
        {1.0f, D2D1::ColorF(0, 0, 0, 1)},
    };
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1RadialGradientBrush> mask;
    if (FAILED(dc->CreateGradientStopCollection(stops, 2, &collection)) ||
        FAILED(dc->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties(D2D1::Point2F(cx, cy),
                                                D2D1::Point2F(),
                                                (float)outer, (float)outer),
            collection.Get(), &mask))) {
        return;
    }
    double opacity = 1 - Smoothstep(0.25, 1.0, p);
    double margin = kShadowMargin * item.dpiScale;
    D2D1_RECT_F bounds{(float)(left - margin), (float)(top - margin),
                       (float)(right + margin), (float)(bottom + margin)};
    dc->PushLayer(D2D1::LayerParameters1(bounds, nullptr,
                                         D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                         D2D1::IdentityMatrix(),
                                         (float)opacity, mask.Get()),
                  nullptr);
    if (g_settings.shadow && item.current.shadow > 0.002) {
        DrawShadowSlices(g_gfx.resting.Get(), left, top, right, bottom,
                         item.dpiScale, (float)item.current.shadow);
    }
    FillSnapshot(item, left, top, right, bottom, 1);
    dc->PopLayer();
}

void DrawShadows() {
    if (!EnsureGraphics()) {
        return;
    }
    bool any = false;
    for (const auto& item : g_items) {
        if (item->snapshot ||
            (g_settings.shadow &&
             item->current.shadow * item->current.opacity > 0.002)) {
            any = true;
            break;
        }
    }
    // Nothing to draw, twice in a row: the cleared frame is already there.
    if (!any && !g_gfx.drewLast) {
        return;
    }

    ComPtr<IDXGISurface> surface;
    POINT offset{};
    HRESULT hr = g_gfx.surface->BeginDraw(nullptr, IID_PPV_ARGS(&surface),
                                          &offset);
    ComPtr<ID2D1Bitmap1> targetBitmap;
    if (SUCCEEDED(hr)) {
        D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED));
        hr = g_gfx.dc->CreateBitmapFromDxgiSurface(surface.Get(), &props,
                                                   &targetBitmap);
        if (FAILED(hr)) {
            g_gfx.surface->EndDraw();
        }
    }
    if (FAILED(hr)) {
        Wh_Log(L"Shadow surface draw failed: 0x%08X", hr);
        ReleaseGraphics();
        return;
    }
    g_gfx.dc->SetTarget(targetBitmap.Get());
    g_gfx.dc->BeginDraw();
    g_gfx.dc->SetTransform(
        D2D1::Matrix3x2F::Translation((float)offset.x, (float)offset.y));
    g_gfx.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    for (const auto& item : g_items) {
        double left, top, right, bottom;
        ItemRect(*item, &left, &top, &right, &bottom);
        left -= g_overlayRect.left;
        right -= g_overlayRect.left;
        top -= g_overlayRect.top;
        bottom -= g_overlayRect.top;
        if (item->closing) {
            if (item->snapshot) {
                DrawClosing(*item, left, top, right, bottom);
            }
            continue;
        }
        // A maximizing window: the image from before the change, under the
        // live image that fades in over it.
        bool ghost = item->snapshot && item->ghostOpacity > 0.002;
        double alpha =
            item->current.shadow *
            std::max(item->current.opacity, ghost ? item->ghostOpacity : 0.0);
        if (ghost) {
            if (g_settings.shadow && alpha > 0.002) {
                DrawShadowSlices(g_gfx.resting.Get(), left, top, right,
                                 bottom, item->dpiScale, (float)alpha);
            }
            if (PrepareSnapshotBrush(*item, left, top, right, bottom)) {
                FillSnapshot(*item, left, top, right, bottom,
                             (float)item->ghostOpacity);
            }
            continue;
        }
        if (!g_settings.shadow || alpha <= 0.002) {
            continue;
        }
        // Small windows (flying into the taskbar) get a smaller shadow.
        double minSide = (kShadowInset - kShadowMargin) * 2 * item->dpiScale;
        double scale = item->dpiScale *
                       std::min({1.0, (right - left) / minSide,
                                 (bottom - top) / minSide});
        double lift = std::clamp(item->current.lift, 0.0, 1.0);
        // A window being dragged keeps its own shadow: only the lifted one
        // is added.
        if (!item->shadowOnly) {
            DrawShadowSlices(g_gfx.resting.Get(), left, top, right, bottom,
                             scale, (float)(alpha * (1 - lift)));
        }
        DrawShadowSlices(g_gfx.lifted.Get(), left, top, right, bottom, scale,
                         (float)(alpha * lift));
    }
    hr = g_gfx.dc->EndDraw();
    g_gfx.dc->SetTarget(nullptr);
    HRESULT endHr = g_gfx.surface->EndDraw();
    if (SUCCEEDED(hr)) {
        hr = endHr;
    }
    if (SUCCEEDED(hr)) {
        hr = g_gfx.dcomp->Commit();
    }
    if (FAILED(hr)) {
        Wh_Log(L"Shadow frame failed: 0x%08X, the GPU device is recreated",
               hr);
        ReleaseGraphics();
        return;
    }
    g_gfx.drewLast = any;
}

////////////////////////////////////////////////////////////////////////////////
// The overlay.

LRESULT CALLBACK OverlayWndProc(HWND hwnd,
                                UINT msg,
                                WPARAM wParam,
                                LPARAM lParam) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

HWND CreateOverlayWindow(PCWSTR className) {
    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
            WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_NOREDIRECTIONBITMAP,
        className, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr,
        GetModuleHandleW(nullptr), nullptr);
    if (!hwnd) {
        Wh_Log(L"Overlay window failed: %u", GetLastError());
        return nullptr;
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    BOOL disable = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &disable,
                          sizeof(disable));
    DWM_WINDOW_CORNER_PREFERENCE corners = DWMWCP_DONOTROUND;
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corners,
                          sizeof(corners));
    BOOL excluded = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_EXCLUDED_FROM_PEEK, &excluded,
                          sizeof(excluded));
    return hwnd;
}

// The whole desktop, one pixel narrower: a window covering a whole monitor
// counts as a full-screen app for the shell.
void UpdateOverlayRect() {
    RECT rect{GetSystemMetrics(SM_XVIRTUALSCREEN),
              GetSystemMetrics(SM_YVIRTUALSCREEN), 0, 0};
    rect.right = rect.left + GetSystemMetrics(SM_CXVIRTUALSCREEN) - 1;
    rect.bottom = rect.top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
    g_overlayRect = rect;
}

void ShowOverlay() {
    if (g_overlayVisible) {
        return;
    }
    UpdateOverlayRect();
    RECT rect = g_overlayRect;
    int width = rect.right - rect.left, height = rect.bottom - rect.top;

    SetWindowPos(g_hostWnd, HWND_TOPMOST, rect.left, rect.top, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    bool shadows = EnsureGraphics();
    if (shadows) {
        g_gfx.drewLast = true;  // Start from a cleared frame.
        DrawShadows();
        SetWindowPos(g_shadowWnd, g_hostWnd, rect.left, rect.top, width,
                     height, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    g_overlayVisible = true;
    g_clock.ResetStats();
    g_burstAnimations = 0;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
}

void HideOverlay() {
    if (!g_overlayVisible) {
        return;
    }
    if (g_gfx.dcomp) {
        DrawShadows();  // Clears it for the next time.
    }
    ShowWindow(g_hostWnd, SW_HIDE);
    ShowWindow(g_shadowWnd, SW_HIDE);
    g_overlayVisible = false;
    LogFrameStats(g_clock, g_burstAnimations);
    g_meter.Report(L"animação");
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);
}

////////////////////////////////////////////////////////////////////////////////
// Animations.

Item* FindItem(HWND hwnd) {
    for (auto& item : g_items) {
        if (item->hwnd == hwnd) {
            return item.get();
        }
    }
    return nullptr;
}

void RemoveItem(HWND hwnd) {
    for (auto it = g_items.begin(); it != g_items.end(); ++it) {
        if ((*it)->hwnd == hwnd) {
            if ((*it)->thumbnail) {
                DwmUnregisterThumbnail((*it)->thumbnail);
            }
            g_items.erase(it);
            return;
        }
    }
}

double DpiScaleOf(HWND hwnd) {
    UINT dpi = GetDpiForWindow(hwnd);
    return dpi ? dpi / 96.0 : 1.0;
}

// Reads the live window; false when it's gone or minimized.
bool ReadLive(Item& item, Visual* target) {
    RECT window, visibleRect;
    if (!IsWindow(item.hwnd) || IsIconic(item.hwnd) ||
        !GetPhysicalRects(item.hwnd, &window, &visibleRect)) {
        return false;
    }
    item.window = window;
    item.visible = visibleRect;
    *target = VisualFromRect(visibleRect);
    target->lift = item.liftTarget;
    target->shadow = IsZoomed(item.hwnd) ? 0 : 1;
    return true;
}

bool ApplyThumbnail(Item& item) {
    double left, top, right, bottom;
    ItemRect(item, &left, &top, &right, &bottom);

    // The thumbnail's source is the whole window; show only its visible part
    // (without the invisible resize borders).
    SIZE source{};
    if (FAILED(DwmQueryThumbnailSourceSize(item.thumbnail, &source)) ||
        source.cx <= 0 || source.cy <= 0) {
        return false;
    }
    double windowW = item.window.right - item.window.left;
    double windowH = item.window.bottom - item.window.top;
    if (windowW <= 0 || windowH <= 0) {
        return false;
    }
    double sx = source.cx / windowW, sy = source.cy / windowH;

    DWM_THUMBNAIL_PROPERTIES props{};
    props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_RECTSOURCE |
                    DWM_TNP_OPACITY | DWM_TNP_VISIBLE |
                    DWM_TNP_SOURCECLIENTAREAONLY;
    props.rcSource = {
        (LONG)std::lround((item.visible.left - item.window.left) * sx),
        (LONG)std::lround((item.visible.top - item.window.top) * sy),
        (LONG)std::lround((item.visible.right - item.window.left) * sx),
        (LONG)std::lround((item.visible.bottom - item.window.top) * sy)};
    props.rcDestination = {
        (LONG)std::lround(left - g_overlayRect.left),
        (LONG)std::lround(top - g_overlayRect.top),
        (LONG)std::lround(right - g_overlayRect.left),
        (LONG)std::lround(bottom - g_overlayRect.top)};
    if (props.rcDestination.right <= props.rcDestination.left) {
        props.rcDestination.right = props.rcDestination.left + 1;
    }
    if (props.rcDestination.bottom <= props.rcDestination.top) {
        props.rcDestination.bottom = props.rcDestination.top + 1;
    }
    props.opacity =
        (BYTE)std::lround(std::clamp(item.current.opacity, 0.0, 1.0) * 255);
    props.fVisible = TRUE;
    props.fSourceClientAreaOnly = FALSE;
    return SUCCEEDED(DwmUpdateThumbnailProperties(item.thumbnail, &props));
}

// Moves the item one frame forward. False when it's done.
bool StepItem(Item& item, double now) {
    if (item.closing) {
        // Closing: the window itself is gone.
        item.progress =
            std::clamp((now - item.start) / item.duration, 0.0, 1.0);
        return item.progress < 1;
    }
    if (!IsWindow(item.hwnd)) {
        return false;
    }

    Visual target = item.current;
    if (item.target == Target::Fixed) {
        target = item.fixed;
    } else if (!ReadLive(item, &target)) {
        target = item.current;  // Minimized or hidden meanwhile: hold.
    }

    // A drag whose end never arrived (the mouse button is up): settle.
    if (item.lifted) {
        if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
            item.buttonUpSince = 0;
        } else if (!item.buttonUpSince) {
            item.buttonUpSince = now;
        } else if (now - item.buttonUpSince > 0.15) {
            item.lifted = false;
            item.liftTarget = 0;
            item.from = item.current;
            item.start = now;
            item.duration = 0.18;
            item.ease = &kGlide;
            item.fadeFrom = item.fadeTo = 0;
            target.lift = 0;
        }
    }

    if (item.handingOff) {
        item.current = target;
        if (item.acked && ++item.framesAfterAck >= 2) {
            return false;
        }
        return now < item.handoffDeadline;
    }

    double p = item.duration > 0
                   ? std::clamp((now - item.start) / item.duration, 0.0, 1.0)
                   : 1.0;
    double e, fade;
    if (item.swell) {
        // In: the scale eases in (cubic), the opacity is a smoothstep. Out:
        // both ease out (cubic), together.
        double out = 1 - (1 - p) * (1 - p) * (1 - p);
        e = item.rising ? p * p * p : out;
        fade = item.rising ? Smoothstep(0, 1, p) : out;
    } else {
        e = (*item.ease)(p);
        fade = Smoothstep(item.fadeFrom, item.fadeTo, p);
    }
    Visual& v = item.current;
    v.cx = Lerp(item.from.cx, target.cx, e);
    v.cy = Lerp(item.from.cy, target.cy, e);
    v.w = Lerp(item.from.w, target.w, e);
    v.h = Lerp(item.from.h, target.h, e);
    v.opacity = Lerp(item.from.opacity, target.opacity, fade);
    v.lift = Lerp(item.from.lift, target.lift, e);
    v.shadow = Lerp(item.from.shadow, target.shadow, e);
    if (item.swell && item.rising && p < 1) {
        v.opacity = std::max(v.opacity, 0.04);
    }
    // The old image stays whole until the new one covers it.
    item.ghostOpacity = item.kind == EventKind::Maximize
                            ? 1 - Smoothstep(0.55, 0.8, p)
                            : 1;

    if (p < 1 || item.lifted) {
        return true;
    }
    if (!item.needsUncloak) {
        return false;  // Minimized: the image has faded into the button.
    }
    // Back at its real place: show the real window, then drop the image
    // once it's surely on screen.
    item.handingOff = true;
    item.handoffDeadline = now + 0.35;
    PostMessageW(item.hwnd, g_msgUncloak, kUncloakMagic, 0);
    return true;
}

void StartSegment(Item& item,
                  EventKind kind,
                  const Visual& from,
                  double start,
                  double duration,
                  const Bezier& ease,
                  double fadeFrom,
                  double fadeTo) {
    item.kind = kind;
    item.from = from;
    item.current = from;
    item.start = start;
    item.duration = duration;
    item.ease = &ease;
    item.fadeFrom = fadeFrom;
    item.fadeTo = fadeTo;
    item.handingOff = false;
    item.acked = false;
    item.framesAfterAck = 0;
    item.swell = false;
}

void StartSwell(Item& item,
                EventKind kind,
                const Visual& from,
                double start,
                double duration,
                bool rising) {
    StartSegment(item, kind, from, start, duration, kGlide, 0, 1);
    item.swell = true;
    item.rising = rising;
}

bool AddThumbnail(Item& item) {
    if (item.thumbnail) {
        return true;
    }
    HRESULT hr = DwmRegisterThumbnail(g_hostWnd, item.hwnd, &item.thumbnail);
    if (FAILED(hr)) {
        Wh_Log(L"DwmRegisterThumbnail failed for %p: 0x%08X", item.hwnd, hr);
        item.thumbnail = nullptr;
        return false;
    }
    item.shadowOnly = false;
    return true;
}

Item* GetOrCreateItem(HWND hwnd, bool withThumbnail, bool* created) {
    *created = false;
    Item* found = FindItem(hwnd);
    if (found) {
        return !withThumbnail || AddThumbnail(*found) ? found : nullptr;
    }
    auto item = std::make_unique<Item>();
    item->hwnd = hwnd;
    item->dpiScale = DpiScaleOf(hwnd);
    item->shadowOnly = !withThumbnail;
    if (withThumbnail && !AddThumbnail(*item)) {
        return nullptr;
    }
    g_items.push_back(std::move(item));
    *created = true;
    return g_items.back().get();
}

// Where a window goes when the desktop is shown: out toward the nearest edge of its monitor (from the
// monitor's center through the window's center), a little smaller and transparent. A window in the middle
// goes down, toward the taskbar.
Visual Parted(const Visual& v) {
    RECT rc{LONG(v.cx - v.w / 2), LONG(v.cy - v.h / 2), LONG(v.cx + v.w / 2), LONG(v.cy + v.h / 2)};
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST), &mi);
    const RECT& m = mi.rcWork;
    const double mw = m.right - m.left, mh = m.bottom - m.top;
    double dx = (v.cx - (m.left + mw / 2)) / (mw / 2), dy = (v.cy - (m.top + mh / 2)) / (mh / 2);
    const double len = std::sqrt(dx * dx + dy * dy);
    if (len < 0.15) {
        dx = 0;
        dy = 1;
    } else {
        dx /= len;
        dy /= len;
    }
    const double travel = 0.22 * std::min(mw, mh);
    Visual out = Scaled(v, kPartScale);
    out.cx += dx * travel;
    out.cy += dy * travel;
    out.opacity = 0;
    return out;
}

// Win+D (or Win+M) with a single window is no batch: the Windows key, still down, tells it apart.
bool WinKeyDown() {
    return (GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) & 0x8000;
}

void StartPart(Item& item, EventKind kind, const Visual& from, double start, bool rising) {
    StartSegment(item, kind, from, start, kPartMs / 1000.0, kInOut, 0.0, rising ? 0.7 : 0.85);
}

double CascadeDelay(double now, double* last, int* index) {
    if (!g_settings.cascade) {
        return 0;
    }
    *index = now - *last < 0.06 ? std::min(*index + 1, 12) : 0;
    *last = now;
    return *index * g_settings.cascadeStepMs / 1000.0;
}

void HandleEvent(const MotionEvent& event) {
    HWND hwnd = HwndFromU32(event.hwnd);
    EventKind kind = (EventKind)event.kind;
    double now = Now();
    RECT oldVisible{event.visible[0], event.visible[1], event.visible[2],
                    event.visible[3]};
    RECT oldWindow{event.window[0], event.window[1], event.window[2],
                   event.window[3]};

    if (kind == EventKind::Cancel) {
        RemoveItem(hwnd);
        return;
    }
    if (Item* closing = FindItem(hwnd); closing && closing->closing) {
        RemoveItem(hwnd);  // Shown again (or a new window with its handle).
    }

    bool shadowOnly = kind == EventKind::Lift || kind == EventKind::Settle;
    if (kind == EventKind::Settle && !FindItem(hwnd)) {
        return;
    }
    if (shadowOnly && !g_settings.shadow) {
        return;
    }
    bool created;
    Item* item = GetOrCreateItem(hwnd, !shadowOnly, &created);
    if (!item) {
        if (kind != EventKind::Minimize) {
            PostMessageW(hwnd, g_msgUncloak, kUncloakMagic, 0);
        }
        return;
    }
    if (created) {
        item->window = oldWindow;
        item->visible = oldVisible;
        item->current = VisualFromRect(oldVisible);
    }
    Visual live;
    bool haveLive = kind != EventKind::Minimize && ReadLive(*item, &live);
    if (!haveLive) {
        live = VisualFromRect(oldVisible);
    }
    // Retargeting a running animation starts from what's on screen.
    Visual from = created ? live : item->current;

    switch (kind) {
        case EventKind::Open:
        case EventKind::Dialog: {
            bool dialog = kind == EventKind::Dialog;
            from = Scaled(live, kSwellScale);
            from.opacity = 0;
            from.shadow = live.shadow;
            item->target = Target::Live;
            item->liftTarget = 0;
            item->needsUncloak = true;
            StartSwell(*item, kind, from, now,
                       (dialog ? g_settings.dialogMs : g_settings.openMs) /
                           1000.0,
                       true);
            break;
        }

        case EventKind::Minimize: {
            if (created) {
                from = VisualFromRect(oldVisible);
                from.shadow = IsZoomed(hwnd) ? 0 : 1;
            }
            item->window = oldWindow;
            item->visible = oldVisible;
            item->target = Target::Fixed;
            item->needsUncloak = false;
            item->lifted = false;
            item->liftTarget = 0;
            double delay = CascadeDelay(now, &g_lastMinimizeEvent,
                                        &g_minimizeCascade);
            const bool partMin = g_minimizeCascade > 0 || WinKeyDown() || now < g_partMinimizeUntil;
            if (partMin) g_partMinimizeUntil = now + 0.4;
            if (g_settings.cascade && partMin) {
                // Show Desktop: the curtain. The first window of the batch joins it now.
                if (g_minimizeCascade == 1 && g_firstMinimize != hwnd) {
                    if (Item* first = FindItem(g_firstMinimize);
                        first && first->kind == EventKind::Minimize && first->swell) {
                        first->fixed = Parted(VisualFromRect(first->visible));
                        first->fixed.shadow = first->current.shadow;
                        StartPart(*first, EventKind::Minimize, first->current, now, false);
                    }
                }
                item->fixed = Parted(VisualFromRect(oldVisible));
                item->fixed.shadow = from.shadow;
                StartPart(*item, kind, from, now + delay, false);
                g_firstMinimize = g_minimizeCascade ? g_firstMinimize : hwnd;
                break;
            }
            g_firstMinimize = hwnd;
            // Swells away where it is.
            item->fixed = Scaled(VisualFromRect(oldVisible), kSwellScale);
            item->fixed.opacity = 0;
            item->fixed.shadow = from.shadow;
            StartSwell(*item, kind, from, now + delay,
                       g_settings.minimizeMs / 1000.0, false);
            break;
        }

        case EventKind::Restore: {
            if (created || item->kind != EventKind::Minimize) {
                from = Scaled(live, kSwellScale);
                from.opacity = 0;
                from.shadow = live.shadow;
            }
            item->target = Target::Live;
            item->needsUncloak = true;
            item->liftTarget = 0;
            double delay =
                CascadeDelay(now, &g_lastRestoreEvent, &g_restoreCascade);
            const bool partRes = g_restoreCascade > 0 || WinKeyDown() || now < g_partRestoreUntil;
            if (partRes) g_partRestoreUntil = now + 0.4;
            if (g_settings.cascade && partRes) {
                // Show Desktop again: the windows come back from where they went.
                if (g_restoreCascade == 1 && g_firstRestore != hwnd) {
                    if (Item* first = FindItem(g_firstRestore);
                        first && first->kind == EventKind::Restore && first->swell) {
                        Visual back = Parted(first->current);
                        back.opacity = first->current.opacity;
                        back.shadow = first->current.shadow;
                        StartPart(*first, EventKind::Restore, back, first->start > now ? first->start : now, true);
                    }
                }
                if (created || item->kind != EventKind::Minimize || item->swell) {
                    from = Parted(live);
                    from.shadow = live.shadow;
                }
                StartPart(*item, kind, from, now + delay, true);
                g_firstRestore = g_restoreCascade ? g_firstRestore : hwnd;
                break;
            }
            g_firstRestore = hwnd;
            StartSwell(*item, kind, from, now + delay,
                       g_settings.restoreMs / 1000.0, true);
            break;
        }

        case EventKind::Maximize: {
            // From the image put up before the change (or the old rect).
            from.opacity = 0;
            item->target = Target::Live;
            item->needsUncloak = true;
            item->liftTarget = 0;
            StartSegment(*item, kind, from, now,
                         g_settings.maximizeMs / 1000.0, kEat, 0.12, 0.55);
            break;
        }

        case EventKind::Morph: {
            if (created) {
                from = VisualFromRect(oldVisible);
                from.shadow = item->current.shadow;
            }
            from.opacity = 1;
            item->target = Target::Live;
            item->needsUncloak = true;
            StartSegment(*item, kind, from, now, g_settings.morphMs / 1000.0,
                         kMorph, 0, 0);
            break;
        }

        case EventKind::Switch: {
            from = Scaled(live, 0.97);
            from.opacity = 0;
            item->target = Target::Live;
            item->needsUncloak = true;
            item->liftTarget = 0;
            StartSegment(*item, kind, from, now, g_settings.switchMs / 1000.0,
                         kGlide, 0, 0.6);
            break;
        }

        case EventKind::Lift: {
            item->target = Target::Live;
            item->lifted = true;
            item->buttonUpSince = 0;
            item->liftTarget = 1;
            StartSegment(*item, kind, from, now, 0.14, kGlide, 0, 0);
            break;
        }

        case EventKind::Settle: {
            item->target = Target::Live;
            item->lifted = false;
            item->liftTarget = 0;
            StartSegment(*item, kind, from, now, 0.18, kGlide, 0, 0);
            break;
        }

        default:
            break;
    }

    ShowOverlay();
    if (created) {
        g_burstAnimations++;
    }
    if (item->thumbnail && !ApplyThumbnail(*item)) {
        LOG_DEBUG(L"First frame failed for %p", hwnd);
    }
}

// The window's image right now, on the GPU: a Windows Graphics Capture of
// the window, one frame, copied into a texture of our own. source: the
// visible part of the window in the image.
bool CaptureWindow(HWND hwnd,
                   const RECT& window,
                   const RECT& visible,
                   ComPtr<ID2D1Bitmap1>* bitmap,
                   D2D1_RECT_F* source) {
    static HANDLE arrived = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_gfx.captureDevice || !arrived || LvCaptureStuck()) {
        return false;
    }
    try {
        auto factory = winrt::get_activation_factory<wgc::GraphicsCaptureItem>();
        ComPtr<IGraphicsCaptureItemInterop> interop;
        HRESULT hr = ((::IUnknown*)winrt::get_abi(factory))
                         ->QueryInterface(kIID_IGraphicsCaptureItemInterop,
                                          (void**)interop.GetAddressOf());
        void* rawItem = nullptr;
        if (SUCCEEDED(hr)) {
            hr = interop->CreateForWindow(hwnd, kIID_IGraphicsCaptureItem,
                                          &rawItem);
        }
        if (FAILED(hr) || !rawItem) {
            LOG_DEBUG(L"No capture item for %p: 0x%08X", hwnd, hr);
            return false;
        }
        wgc::GraphicsCaptureItem item{rawItem, winrt::take_ownership_from_abi};
        auto pool = wgc::Direct3D11CaptureFramePool::CreateFreeThreaded(
            g_gfx.captureDevice,
            wgdx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 1, item.Size());
        ResetEvent(arrived);
        HANDLE event = arrived;
        pool.FrameArrived([event](auto&&, auto&&) { SetEvent(event); });
        auto session = pool.CreateCaptureSession(item);
        try {
            session.IsCursorCaptureEnabled(false);
        } catch (...) {
        }
        try {
            session.IsBorderRequired(false);
        } catch (...) {
        }
        session.StartCapture();
        wgc::Direct3D11CaptureFrame frame{nullptr};
        DWORD begin = GetTickCount();
        for (;;) {
            frame = pool.TryGetNextFrame();
            DWORD waited = GetTickCount() - begin;
            if (frame || waited >= 80 ||
                WaitForSingleObject(arrived, 80 - waited) != WAIT_OBJECT_0) {
                if (!frame) {
                    frame = pool.TryGetNextFrame();
                }
                break;
            }
        }
        bool ok = false;
        if (frame) {
            ComPtr<IDirect3DDxgiInterfaceAccess> access;
            ComPtr<ID3D11Texture2D> texture;
            auto surface = frame.Surface();
            auto content = frame.ContentSize();
            if (SUCCEEDED(((::IUnknown*)winrt::get_abi(surface))
                              ->QueryInterface(
                                  kIID_IDirect3DDxgiInterfaceAccess,
                                  (void**)access.GetAddressOf())) &&
                SUCCEEDED(access->GetInterface(
                    __uuidof(ID3D11Texture2D),
                    (void**)texture.GetAddressOf()))) {
                D3D11_TEXTURE2D_DESC desc;
                texture->GetDesc(&desc);
                UINT width = std::min<UINT>(content.Width, desc.Width);
                UINT height = std::min<UINT>(content.Height, desc.Height);
                D3D11_TEXTURE2D_DESC copyDesc{};
                copyDesc.Width = width;
                copyDesc.Height = height;
                copyDesc.MipLevels = 1;
                copyDesc.ArraySize = 1;
                copyDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                copyDesc.SampleDesc.Count = 1;
                copyDesc.Usage = D3D11_USAGE_DEFAULT;
                copyDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
                ComPtr<ID3D11Texture2D> copy;
                ComPtr<ID3D11DeviceContext> context;
                ComPtr<IDXGISurface> dxgiSurface;
                g_gfx.d3d->GetImmediateContext(&context);
                if (width && height &&
                    SUCCEEDED(g_gfx.d3d->CreateTexture2D(&copyDesc, nullptr,
                                                         &copy))) {
                    D3D11_BOX box{0, 0, 0, width, height, 1};
                    context->CopySubresourceRegion(copy.Get(), 0, 0, 0, 0,
                                                   texture.Get(), 0, &box);
                    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
                        D2D1_BITMAP_OPTIONS_NONE,
                        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                          D2D1_ALPHA_MODE_PREMULTIPLIED));
                    ok = SUCCEEDED(copy.As(&dxgiSurface)) &&
                         SUCCEEDED(g_gfx.dc->CreateBitmapFromDxgiSurface(
                             dxgiSurface.Get(), &props, bitmap->GetAddressOf()));
                }
                // The image is the whole window or only its visible part.
                LONG windowW = window.right - window.left;
                LONG windowH = window.bottom - window.top;
                if (std::abs((LONG)width - windowW) <= 2 &&
                    std::abs((LONG)height - windowH) <= 2) {
                    *source = {(float)(visible.left - window.left),
                               (float)(visible.top - window.top),
                               (float)(visible.right - window.left),
                               (float)(visible.bottom - window.top)};
                } else {
                    *source = {0, 0, (float)width, (float)height};
                }
            }
            frame.Close();
        } else {
            LOG_DEBUG(L"No frame of %p in time", hwnd);
        }
        // lv.19: on a thread of its own: a Close() that never returns would stop every animation (P-071).
        LvCaptureClose(std::move(session), std::move(pool), 0);
        return ok;
    } catch (winrt::hresult_error const& error) {
        Wh_Log(L"Capture of %p failed: 0x%08X", hwnd,
               (unsigned)error.code().value);
    } catch (...) {
        Wh_Log(L"Capture of %p failed", hwnd);
    }
    bitmap->Reset();
    return false;
}

// A window is closing, or about to be maximized or restored down: its image
// goes up at its place, and the app is told so (true) before the window goes
// away or changes. false: the Windows animation.
bool StartCaptured(const MotionEvent& event, bool closing) {
    HWND hwnd = HwndFromU32(event.hwnd);
    RECT visible{event.visible[0], event.visible[1], event.visible[2],
                 event.visible[3]};
    RECT window{event.window[0], event.window[1], event.window[2],
                event.window[3]};
    UpdateOverlayRect();
    if (!EnsureGraphics(true)) {
        return false;
    }
    double begin = Now();
    auto item = std::make_unique<Item>();
    if (!CaptureWindow(hwnd, window, visible, &item->snapshot,
                       &item->snapshotSource)) {
        return false;
    }
    if (Now() - begin > 0.1) {
        // The app has given up waiting and plays the Windows animation.
        Wh_Log(L"Capture of %p took too long", hwnd);
        return false;
    }
    RemoveItem(hwnd);
    // Maximizing: the window's style already has its new state.
    bool zoomedBefore = closing ? IsZoomed(hwnd) : !IsZoomed(hwnd);
    Visual here = VisualFromRect(visible);
    here.shadow = zoomedBefore ? 0 : 1;
    item->hwnd = hwnd;
    item->closing = closing;
    item->dpiScale = DpiScaleOf(hwnd);
    item->window = window;
    item->visible = visible;
    item->rounded = !zoomedBefore;
    item->eatFrom = {(float)event.point[0], (float)event.point[1]};
    item->fixed = here;
    item->target = Target::Fixed;
    // Maximizing: held until the window has its new size (shown again by
    // itself if that never comes).
    StartSegment(*item, closing ? EventKind::Close : EventKind::MaximizeBegin,
                 here, Now(),
                 closing ? g_settings.closeMs / 1000.0 : 0.5, kGlide, 0, 0);
    item->needsUncloak = !closing;
    g_items.push_back(std::move(item));
    g_burstAnimations++;
    bool wasVisible = g_overlayVisible;
    ShowOverlay();
    if (wasVisible) {
        if (!IsWindowVisible(g_shadowWnd)) {
            RECT rect = g_overlayRect;
            SetWindowPos(g_shadowWnd, g_hostWnd, rect.left, rect.top,
                         rect.right - rect.left, rect.bottom - rect.top,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        DrawShadows();
    }
    // On screen before the window goes away.
    if (g_gfx.dcomp) {
        g_gfx.dcomp->WaitForCommitCompletion();
    }
    LOG_DEBUG(L"%s %p: image up in %.1f ms", closing ? L"Close" : L"Maximize",
              hwnd, (Now() - begin) * 1000);
    return FindItem(hwnd) != nullptr;
}

void RenderFrame(double slot) {
    CountFrame(g_clock, slot);
    for (size_t i = 0; i < g_items.size();) {
        Item& item = *g_items[i];
        bool keep = StepItem(item, slot) &&
                    (!item.thumbnail || ApplyThumbnail(item));
        if (!keep) {
            if (item.needsUncloak && !item.acked) {
                // Never leave a window hidden.
                PostMessageW(item.hwnd, g_msgUncloak, kUncloakMagic, 0);
            }
            if (item.thumbnail) {
                DwmUnregisterThumbnail(item.thumbnail);
            }
            g_items.erase(g_items.begin() + i);
            continue;
        }
        i++;
    }
    DrawShadows();
}

// Whether a game in full screen is in front, or coming back: windows that open
// or go away behind it aren't animated over it. The desktop, the Start menu
// and the like cover the monitor too.
bool GameOnScreen() {
    HWND front = GetForegroundWindow();
    return front && !agent::IsExcludedClass(front) && LvIsGameWindow(front);
}

// With the desktop in front the shell takes the taskbar off the top, and puts
// it back when it looks at the next activated window. A window that is hidden
// for its animation at that moment doesn't count, and the shell doesn't look
// again: an auto-hidden taskbar stays under the window and the mouse can't call
// it. Once the window is on screen, the task list gets that notice again.
void BringTaskbarBack(HWND hwnd) {
    HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!bar || GetForegroundWindow() != hwnd ||
        (GetWindowLongPtrW(bar, GWL_EXSTYLE) & WS_EX_TOPMOST)) {
        return;
    }
    HWND band = FindWindowExW(bar, nullptr, L"ReBarWindow32", nullptr);
    HWND list =
        band ? FindWindowExW(band, nullptr, L"MSTaskSwWClass", nullptr) : nullptr;
    static const UINT shellHook = RegisterWindowMessageW(L"SHELLHOOK");
    if (list && shellHook) {
        PostMessageW(list, shellHook, HSHELL_WINDOWACTIVATED, (LPARAM)hwnd);
        LOG_DEBUG(L"The taskbar was under %p: asked the shell again", hwnd);
    }
}

////////////////////////////////////////////////////////////////////////////////
// The animation process's thread.

constexpr UINT kMsgReload = WM_APP + 1;

LRESULT CALLBACK IpcWndProc(HWND hwnd,
                            UINT msg,
                            WPARAM wParam,
                            LPARAM lParam) {
    if (msg == WM_COPYDATA) {
        const COPYDATASTRUCT* data = (const COPYDATASTRUCT*)lParam;
        if (!data || data->dwData != kEventMagic ||
            data->cbData != sizeof(MotionEvent) || !data->lpData) {
            return 0;
        }
        MotionEvent event = *(const MotionEvent*)data->lpData;
        if (GameOnScreen()) {
            return 0;  // Left to Windows.
        }
        if ((EventKind)event.kind == EventKind::Close) {
            return StartCaptured(event, true) ? 1 : 0;
        }
        if ((EventKind)event.kind == EventKind::MaximizeBegin) {
            return StartCaptured(event, false) ? 1 : 0;
        }
        if ((EventKind)event.kind == EventKind::Minimize) {
            // The image must be up before the window goes away.
            HandleEvent(event);
            ReplyMessage(1);
        } else {
            ReplyMessage(1);
            HandleEvent(event);
        }
        return 1;
    }
    if (msg == g_msgEvent && g_msgEvent) {
        MotionEvent event{};
        event.kind = (UINT32)wParam;
        event.hwnd = (UINT32)lParam;
        RECT window{}, visible{};
        HWND target = HwndFromU32(event.hwnd);
        if (!IsWindow(target)) {
            RemoveItem(target);
            return 0;
        }
        if ((EventKind)event.kind != EventKind::Cancel && GameOnScreen()) {
            PostMessageW(target, g_msgUncloak, kUncloakMagic, 0);
            return 0;
        }
        GetPhysicalRects(target, &window, &visible);
        std::copy_n(&visible.left, 4, event.visible);
        std::copy_n(&window.left, 4, event.window);
        HandleEvent(event);
        return 0;
    }
    if (msg == g_msgAck && g_msgAck) {
        if (Item* item = FindItem(HwndFromU32((UINT32)wParam))) {
            if (item->handingOff) {
                item->acked = true;
            }
        }
        BringTaskbarBack(HwndFromU32((UINT32)wParam));
        return 0;
    }
    if (msg == kMsgReload) {
        LoadSettings();
        if (!g_settings.shadow && !g_settings.close && !g_settings.maximize) {
            ReleaseGraphics();
        }
        g_gfx.failed = false;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

bool PumpMessages() {
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            return false;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return true;
}

// Waits for the frame's time, handling messages meanwhile.
bool WaitForSlot(HANDLE timer, double slot) {
    for (;;) {
        double remaining = slot - Now();
        if (remaining <= 0.0002) {
            return true;
        }
        LARGE_INTEGER due;
        due.QuadPart = -(LONGLONG)(remaining * 1e7);
        if (!timer || !SetWaitableTimer(timer, &due, 0, nullptr, nullptr,
                                        FALSE)) {
            Sleep((DWORD)(remaining * 1000 + 0.5));
            return PumpMessages();
        }
        DWORD result =
            MsgWaitForMultipleObjectsEx(1, &timer, 1000, QS_ALLINPUT,
                                        MWMO_INPUTAVAILABLE);
        if (result == WAIT_OBJECT_0) {
            return true;
        }
        if (!PumpMessages()) {
            return false;
        }
    }
}

// Captures of closing windows without the yellow capture border.
DWORD WINAPI BorderlessAccessProc(void*) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        auto status = wgc::GraphicsCaptureAccess::RequestAccessAsync(
                          wgc::GraphicsCaptureAccessKind::Borderless)
                          .get();
        LOG_DEBUG(L"Borderless capture: %d", (int)status);
    } catch (...) {
        LOG_DEBUG(L"Borderless capture access isn't available");
    }
    return 0;
}

DWORD WINAPI ThreadProc(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }
    if (HANDLE thread = CreateThread(nullptr, 0, BorderlessAccessProc, nullptr,
                                     0, nullptr)) {
        CloseHandle(thread);
    }
    HINSTANCE instance = GetModuleHandleW(nullptr);

    WNDCLASSEXW ipcClass{sizeof(ipcClass)};
    ipcClass.lpfnWndProc = IpcWndProc;
    ipcClass.hInstance = instance;
    ipcClass.lpszClassName = kCentralClass;
    RegisterClassExW(&ipcClass);

    WNDCLASSEXW overlayClass{sizeof(overlayClass)};
    overlayClass.lpfnWndProc = OverlayWndProc;
    overlayClass.hInstance = instance;
    overlayClass.lpszClassName = L"WindowMotionLv.Overlay";
    RegisterClassExW(&overlayClass);

    g_hostWnd = CreateOverlayWindow(overlayClass.lpszClassName);
    g_shadowWnd = CreateOverlayWindow(overlayClass.lpszClassName);
    g_ipcWnd = CreateWindowExW(0, kCentralClass, L"", 0, 0, 0, 0, 0,
                               HWND_MESSAGE, nullptr, instance, nullptr);
    if (!g_hostWnd || !g_shadowWnd || !g_ipcWnd) {
        Wh_Log(L"The animation process couldn't start");
        return 1;
    }
    // Apps (even at a lower integrity level) talk to it.
    ChangeWindowMessageFilterEx(g_ipcWnd, WM_COPYDATA, MSGFLT_ALLOW, nullptr);
    ChangeWindowMessageFilterEx(g_ipcWnd, g_msgAck, MSGFLT_ALLOW, nullptr);
    ChangeWindowMessageFilterEx(g_ipcWnd, g_msgEvent, MSGFLT_ALLOW, nullptr);

    // Ready before the first animation, so it starts without a hitch.
    UpdateOverlayRect();
    EnsureGraphics(g_settings.close || g_settings.maximize);

    HANDLE timer = CreateWaitableTimerExW(
        nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
        TIMER_ALL_ACCESS);
    if (!timer) {
        timer = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
    }
    const bool lvTicks = LvTickStart();  // lv
    Wh_Log(L"Animation process ready");

    bool running = true;
    while (running) {
        if (g_items.empty()) {
            if (lvTicks) ResetEvent(g_lvTickWanted);  // lv: the tick thread sleeps.
            HideOverlay();
            if (LvCaptureStuck()) LvToolReborn();  // lv: with nothing on the screen.
            MSG msg;
            BOOL result = GetMessageW(&msg, nullptr, 0, 0);
            if (result <= 0) {
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            running = PumpMessages();
            continue;
        }
        double slot;
        if (lvTicks) {  // lv: right after the compositor's frame (see g_lvTick).
            running = LvWaitForTick();
            slot = Now();
            if (g_clock.lastSlot && slot <= g_clock.lastSlot) slot = g_clock.lastSlot + g_clock.period / 2;
        } else {
            slot = NextSlot(g_clock);
            running = WaitForSlot(timer, slot);
        }
        if (running && !g_items.empty()) {
            g_meter.Begin();  // lv: lv-quadros.log, like the other 180 Hz mods.
            RenderFrame(slot);
            g_meter.End();
        }
    }

    // Leave no window hidden.
    for (auto& item : g_items) {
        if (item->needsUncloak) {
            PostMessageW(item->hwnd, g_msgUncloak, kUncloakMagic, 0);
        }
        if (item->thumbnail) {
            DwmUnregisterThumbnail(item->thumbnail);
        }
    }
    g_items.clear();
    HideOverlay();
    LvTickStop();  // lv
    ReleaseGraphics();
    if (timer) {
        CloseHandle(timer);
    }
    DestroyWindow(g_ipcWnd);
    DestroyWindow(g_hostWnd);
    DestroyWindow(g_shadowWnd);
    return 0;
}

bool Start() {
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    g_secondsPerTick = 1.0 / frequency.QuadPart;
    g_thread = CreateThread(nullptr, 0, ThreadProc, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        return false;
    }
    return true;
}

void SettingsChanged() {
    if (g_ipcWnd) {
        PostMessageW(g_ipcWnd, kMsgReload, 0, 0);
    }
}

void Stop() {
    if (!g_thread) {
        return;
    }
    PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, 5000);
    CloseHandle(g_thread);
    g_thread = nullptr;
}

}  // namespace central

////////////////////////////////////////////////////////////////////////////////
// Windhawk entry points. In windhawk.exe the mod starts its own tool process
// (the animation process); everywhere else it's the agent. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process

enum class Role { None, Agent, Launcher, Central };
Role g_role = Role::None;

void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

bool IsWindhawkProcess() {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        return false;
    }
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    return _wcsicmp(name, L"windhawk.exe") == 0;
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    LoadSettings();
    RegisterMessages();

    if (!IsWindhawkProcess()) {
        if (!agent::Init()) {
            return FALSE;
        }
        g_role = Role::Agent;
        return TRUE;
    }

    PCWSTR commandLine = GetCommandLineW();
    if (wcsstr(commandLine, L"-service")) {
        return FALSE;
    }
    PCWSTR toolMod = wcsstr(commandLine, L"-tool-mod");
    if (toolMod) {
        if (!wcsstr(toolMod, WH_MOD_ID)) {
            return FALSE;  // Another mod's tool process.
        }
        if (!LvToolAlone()) ExitProcess(1);  // shared/lv-processo.h: waits for the old one to close.
        if (!central::Start()) {
            ExitProcess(1);
        }
        g_role = Role::Central;

        // The process's own main thread has nothing to do.
        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandleW(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);
        void* entryPoint =
            (BYTE*)dosHeader + ntHeaders->OptionalHeader.AddressOfEntryPoint;
        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    g_role = Role::Launcher;
    return TRUE;
}

// The animation process (central), started by the copy of the mod in windhawk.exe.
HANDLE StartCentral() {
    WCHAR path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) {
        Wh_Log(L"GetModuleFileName failed");
        return nullptr;
    }
    std::wstring commandLine =
        L"\"" + std::wstring(path) + L"\" -tool-mod \"" WH_MOD_ID L"\"";

    HMODULE kernel = GetModuleHandleW(L"kernelbase.dll");
    if (!kernel) {
        kernel = GetModuleHandleW(L"kernel32.dll");
    }
    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        WINBOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION,
        PHANDLE);
    auto createProcess =
        kernel ? (CreateProcessInternalW_t)GetProcAddress(
                     kernel, "CreateProcessInternalW")
               : nullptr;
    if (!createProcess) {
        Wh_Log(L"No CreateProcessInternalW");
        return nullptr;
    }
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi;
    if (!createProcess(nullptr, path, commandLine.data(), nullptr, nullptr,
                       FALSE, NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si,
                       &pi, nullptr)) {
        Wh_Log(L"Starting the animation process failed: %u", GetLastError());
        return nullptr;
    }
    CloseHandle(pi.hThread);
    return pi.hProcess;
}

// lv.8: after a boot the animation process was not running (19/12), with no crash on record. The launcher
// now watches it: an exit other than 0 (0 = the mod was turned off or reloaded) starts it again, after 2 s
// (also covers "already running" while an old one is still closing), at most 5 times in a row; a run of a
// minute or more resets the count.
HANDLE g_launcherStop = nullptr;
HANDLE g_launcherThread = nullptr;

DWORD WINAPI LauncherWatchProc(void*) {
    try {
        int failures = 0;
        while (failures < 5) {
            HANDLE process = StartCentral();
            const ULONGLONG started = GetTickCount64();
            DWORD exitCode = 1;
            if (process) {
                HANDLE handles[] = {g_launcherStop, process};
                const DWORD wait = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
                if (wait == WAIT_OBJECT_0) {
                    CloseHandle(process);
                    return 0;
                }
                GetExitCodeProcess(process, &exitCode);
                CloseHandle(process);
                if (exitCode == 0) return 0;
            }
            failures = GetTickCount64() - started >= 60000 ? 1 : failures + 1;
            Wh_Log(L"The animation process ended (0x%08X), starting it again (%d)", exitCode, failures);
            if (WaitForSingleObject(g_launcherStop, 2000) == WAIT_OBJECT_0) return 0;
        }
        Wh_Log(L"The animation process keeps ending; giving up");
    } catch (...) {
        Wh_Log(L"Launcher watch failed");
    }
    return 0;
}

void Wh_ModAfterInit() {
    if (g_role == Role::Agent) {
        agent::AfterInit();
        return;
    }
    if (g_role != Role::Launcher) {
        return;
    }
    g_launcherStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_launcherThread = g_launcherStop ? CreateThread(nullptr, 0, LauncherWatchProc, nullptr, 0, nullptr) : nullptr;
    if (!g_launcherThread) {
        if (HANDLE process = StartCentral()) CloseHandle(process);
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_role == Role::Agent && agent::InExplorer()) {
        if (g_settings.killHung) hung::Start();
        else hung::Stop();
    }
    if (g_role == Role::Central) {
        central::SettingsChanged();
    }
}

void Wh_ModUninit() {
    switch (g_role) {
        case Role::Agent:
            agent::Uninit();
            break;
        case Role::Central:
            central::Stop();
            ExitProcess(0);
            break;
        case Role::Launcher:
            if (g_launcherStop) SetEvent(g_launcherStop);
            if (g_launcherThread) {
                WaitForSingleObject(g_launcherThread, 5000);
                CloseHandle(g_launcherThread);
                g_launcherThread = nullptr;
            }
            if (g_launcherStop) CloseHandle(g_launcherStop);
            g_launcherStop = nullptr;
            break;
        default:
            break;
    }
}
