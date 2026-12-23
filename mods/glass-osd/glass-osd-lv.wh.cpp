// ==WindhawkMod==
// @id              glass-osd-lv
// @name            Avisos de vidro (lv)
// @description     Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume), Ctrl + roda sobre um app (volume só dele), Ctrl + clique do meio (cala só ele) e Shift + roda na barra (brilho, passo de 1%); bateria dos fones sem fio ao conectar e quando acaba; disco quase cheio, GPU quente e programa pesado esquecido
// @version         1.5.1
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -luser32 -lole32 -loleaut32 -luuid -ldxva2 -lruntimeobject -lwindowsapp -lshell32 -lkernel32 -lsetupapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Avisos de vidro (lv)

O aviso de volume do Windows vira um cartão de **vidro desfocado ao vivo**,
desenhado pela GPU, embaixo no centro da tela, com entrada e saída suaves.

- **Teclas de volume** (e as do teclado multimídia): o cartão de vidro no
  lugar do aviso do Windows.
- **Roda do mouse na barra de tarefas**: muda o volume (passo de 2%).
- **Ctrl + roda sobre o ícone de um app na barra**: muda o volume só
  daquele app (o cartão mostra o ícone dele).
- **Ctrl + clique do meio sobre o ícone de um app**: cala só aquele app; de
  novo, devolve o som.
- **Programa pesado**: um programa que passa minutos gastando o processador
  sem estar na frente aparece no aviso, com o ícone e quanto gasta.
- **Shift + roda na barra**: muda o brilho do monitor em passos de 1%
  (monitor externo por DDC/CI).

Substitui o mod oficial *Taskbar Volume Control* (deixe-o desligado).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- volumeStep: 2
  $name: Passo do volume (%)
  $name:en: Volume step (%)
- brightnessStep: 1
  $name: Passo do brilho (%)
  $name:en: Brightness step (%)
- volumeKeys: true
  $name: Teclas de volume com o aviso de vidro
  $name:en: Volume keys show the glass card
- taskbarWheel: true
  $name: Roda do mouse na barra muda o volume (com Shift, o brilho)
  $name:en: Mouse wheel over the taskbar changes the volume (with Shift, the brightness)
- appWheel: true
  $name: Ctrl + roda sobre um app na barra muda o volume só dele
  $name:en: Ctrl + wheel over an app on the taskbar changes only its volume
- appMute: true
  $name: Ctrl + clique do meio sobre um app na barra cala só ele
  $name:en: Ctrl + middle click on an app on the taskbar mutes only it
- heavyCpu: 8
  $name: Aviso de programa pesado (% do processador)
  $name:en: Heavy program warning (% of the processor)
  $description: Um programa que não está na frente e gasta isto ou mais, sem parar, mostra o aviso (uma vez por hora cada um). Num processador de 12 threads, 8% é um núcleo inteiro. Com um jogo em tela cheia, espera ele sair. 0 desliga
  $description:en: A program that is not in front and uses this much or more, nonstop, shows the card (once an hour each). On a 12-thread processor, 8% is a whole core. With a full-screen game it waits for it to close. 0 turns it off
- heavyMinutes: 5
  $name: Programa pesado, depois de quantos minutos
  $name:en: Heavy program, after how many minutes
- battery: true
  $name: Bateria dos fones e aparelhos sem fio
  $name:en: Battery of wireless headphones and devices
  $description: Ao conectar um aparelho Bluetooth que informa a bateria ao Windows (fones como os Galaxy Buds), o aviso mostra o nível; abaixo de 15% e de 5%, avisa em vermelho
  $description:en: When a Bluetooth device that reports its battery to Windows connects (headphones such as Galaxy Buds), the card shows its level; below 15% and 5% it warns in red
- diskLow: 10
  $name: Aviso de disco quase cheio (% livre)
  $name:en: Nearly full disk warning (% free)
  $description: Um disco fixo que fica abaixo deste espaço livre mostra o aviso (e de novo abaixo da metade dele); ao ligar o PC, só se já estiver abaixo da metade. 0 desliga
  $description:en: A fixed disk that falls below this much free space shows the card (and again below half of it); at startup only if already below half. 0 turns it off
- gpuHot: 80
  $name: Aviso de GPU quente (°C)
  $name:en: Hot GPU warning (°C)
  $description: Placa NVIDIA neste calor ou mais mostra o aviso; com um jogo em tela cheia, espera ele sair e mostra a maior temperatura. 0 desliga
  $description:en: An NVIDIA card at this heat or more shows the card; with a full-screen game it waits for it to close and shows the peak. 0 turns it off
- holdMs: 1500
  $name: Tempo na tela (ms)
  $name:en: Time on screen (ms)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
// ==lv-shared lv-tela-cheia== (tools/shared.py copia shared/lv-tela-cheia.h; editar lá, não aqui)
// lv: há um jogo, um vídeo ou uma apresentação em tela cheia na frente? Avisos e cartões esperam. O estado é o do
// Windows, menos um engano dele: com a barra de tarefas que se esconde, uma janela só maximizada cobre o monitor
// inteiro e pode contar como "ocupado" (aconteceu em 19/12; em 21/12 não). Uma chamada custa ~0,1 ms.
#include <windows.h>
#include <shellapi.h>
bool LvFullScreen() {
    QUERY_USER_NOTIFICATION_STATE state{};
    if (FAILED(SHQueryUserNotificationState(&state))) return false;
    if (state == QUNS_RUNNING_D3D_FULL_SCREEN || state == QUNS_PRESENTATION_MODE) return true;
    if (state != QUNS_BUSY) return false;
    const HWND front = GetForegroundWindow();
    return !front || !IsZoomed(front) || (GetWindowLongW(front, GWL_STYLE) & WS_CAPTION) != WS_CAPTION;
}
// ==/lv-shared lv-tela-cheia==
// ==lv-shared lv-um-so== (tools/shared.py copia shared/lv-um-so.h; editar lá, não aqui)
// lv: um Explorer só. Pastas em processo separado, ou um Explorer aberto como administrador, carregam o mod
// outra vez, e dois cartões iguais apareceriam um sobre o outro. A linha do cartão começa com
//   LvOnlyOne one;
//   if (!one.Wait(L"Local\\lv-<nome>", g_quit)) return;
// e só segue no processo dono; se ele sair (ou cair), o próximo assume. Enquanto espera, o mod não tem janela
// (g_osdWnd nulo) e os ganchos têm de deixar as teclas passar.
struct LvOnlyOne {
    HANDLE mutex = nullptr;

    bool Wait(const wchar_t* name, HANDLE quit) {
        mutex = CreateMutexW(nullptr, FALSE, name);
        if (!mutex) mutex = OpenMutexW(SYNCHRONIZE, FALSE, name);  // Criado por um Explorer de administrador.
        if (!mutex) return true;
        const HANDLE waits[2] = {quit, mutex};
        if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0) return true;
        CloseHandle(mutex);
        mutex = nullptr;
        return false;
    }
    ~LvOnlyOne() {
        if (!mutex) return;
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
};
// ==/lv-shared lv-um-so==

#include <windows.h>
#include <windowsx.h>
#include <winternl.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi.h>
#include <inspectable.h>
#include <mmdeviceapi.h>
#include <endpointvolume.h>
#include <audiopolicy.h>
#include <uiautomation.h>
#include <propsys.h>
#include <shellapi.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include <setupapi.h>
#include <devpkey.h>
#include <appmodel.h>
#include <physicalmonitorenumerationapi.h>
#include <highlevelmonitorconfigurationapi.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <mutex>
#include <string>
#include <vector>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Security.Authorization.AppCapabilityAccess.h>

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

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

using Microsoft::WRL::ComPtr;
namespace capture = winrt::Windows::Graphics::Capture;
namespace directx = winrt::Windows::Graphics::DirectX;
namespace direct3d11 = winrt::Windows::Graphics::DirectX::Direct3D11;


struct {
    int volumeStep = 2;
    int brightnessStep = 1;
    bool volumeKeys = true;
    bool taskbarWheel = true;
    bool appWheel = true;
    bool appMute = true;
    int heavyCpu = 8;  // % of the whole processor; 0: off.
    int heavyMinutes = 5;
    int holdMs = 1500;
    bool battery = true;
    int diskLow = 10;  // % free; 0: off.
    int gpuHot = 80;   // °C; 0: off.
} g_settings;

void LoadSettings() {
    g_settings.volumeStep = std::clamp(Wh_GetIntSetting(L"volumeStep"), 1, 20);
    g_settings.brightnessStep = std::clamp(Wh_GetIntSetting(L"brightnessStep"), 1, 20);
    g_settings.volumeKeys = Wh_GetIntSetting(L"volumeKeys") != 0;
    g_settings.taskbarWheel = Wh_GetIntSetting(L"taskbarWheel") != 0;
    g_settings.appWheel = Wh_GetIntSetting(L"appWheel") != 0;
    g_settings.appMute = Wh_GetIntSetting(L"appMute") != 0;
    g_settings.heavyCpu = std::clamp(Wh_GetIntSetting(L"heavyCpu"), 0, 100);
    g_settings.heavyMinutes = std::clamp(Wh_GetIntSetting(L"heavyMinutes"), 1, 120);
    g_settings.holdMs = std::clamp(Wh_GetIntSetting(L"holdMs"), 500, 10000);
    g_settings.battery = Wh_GetIntSetting(L"battery") != 0;
    g_settings.diskLow = std::clamp(Wh_GetIntSetting(L"diskLow"), 0, 50);
    g_settings.gpuHot = std::clamp(Wh_GetIntSetting(L"gpuHot"), 0, 110);
}

// Messages to the card's window (its own thread, "Avisos").
constexpr UINT WM_OSD_KEY = WM_APP + 0x501;    // wParam: VK_VOLUME_*.
constexpr UINT WM_OSD_WHEEL = WM_APP + 0x502;  // wParam: wheel delta, lParam: 1 = Shift (brightness).
constexpr UINT WM_LV_FRAME = WM_APP + 0x503;   // A new capture frame.
constexpr UINT WM_OSD_BRIGHT = WM_APP + 0x504; // The brightness thread read the monitor.
constexpr UINT WM_OSD_SESSION = WM_APP + 0x50F;  // A program started to play (while one waits for its volume).
constexpr UINT WM_OSD_APPWHEEL = WM_APP + 0x505; // wParam: wheel delta, lParam: screen point (Ctrl + wheel).
constexpr UINT WM_OSD_BATTERY = WM_APP + 0x506;  // wParam: level (0-100), lParam: 1 = low (warn).
constexpr UINT WM_OSD_APPMUTE = WM_APP + 0x510;  // lParam: screen point (Ctrl + middle click).
constexpr UINT WM_OSD_HEAVY = WM_APP + 0x511;    // wParam: % of the processor; lParam: new std::wstring, the program's path.
constexpr UINT WM_OSD_ALERT = WM_APP + 0x507;    // wParam: 0 disk, 1 GPU; lParam: disk (letter << 16 | GB free), GPU °C.
constexpr wchar_t kWindowClass[] = L"GlassOsdLv";

std::atomic<HWND> g_osdWnd{nullptr};
HANDLE g_osdThread = nullptr;
HANDLE g_keysThread = nullptr;
DWORD g_keysThreadId = 0;
HANDLE g_brightThread = nullptr;
HANDLE g_batteryThread = nullptr;
HANDLE g_systemThread = nullptr;
HANDLE g_brightWake = nullptr;  // Auto-reset: a new brightness target.
HANDLE g_quit = nullptr;        // Manual-reset: the mod is unloading.

////////////////////////////////////////////////////////////////////////////////
// Graphics: D3D11 + D2D + DirectComposition, on the card's thread only.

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
[[clang::no_destroy]] LvFrameMeter g_meter;  // O aviso: cada quadro desenhado, até sumir.

// Para a peça lv-vidro (shared/lv-vidro.h).
constexpr wchar_t kLvGlassThread[] = L"Avisos: acesso";
constexpr wchar_t kLvGlassLog[] = L"Avisos: captura falhou";
constexpr bool kLvCaptureWithFrame = false;  // sem a permissão, sem vidro.

// ==lv-shared lv-vidro== (tools/shared.py copia shared/lv-vidro.h; editar lá, não aqui)
// Vidro ao vivo: D3D11 + D2D + DirectComposition e a captura WGC do monitor, desfocada pelo D2D.
// O mod define antes: g_osdWnd (std::atomic<HWND>, a janela que recebe WM_LV_FRAME a cada quadro),
// WM_LV_FRAME, kLvGlassThread e kLvGlassLog (nomes), kLvCaptureWithFrame (capturar sem a permissão
// "sem borda"). Precisa de <vector>, <dxgi1_2.h> e <winrt/Windows.Foundation.Collections.h>.
// No mod: o desenho do vidro chama LvGlassUse(janela, crop) ao lado do SetValue do recorte, e o WM_LV_FRAME
// começa com `if (!LvGlassFrame(wParam, visivel)) return 0;`. Teste: tools/test/build.sh vidro e bin/vidro.exe.
// Travas: sempre g_cap.mutex antes do ID2D1Multithread, nunca o contrário.


static constexpr GUID kIID_IGraphicsCaptureItemInterop{
    0x3628E81B, 0x3CAC, 0x4C60, {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
static constexpr GUID kIID_IGraphicsCaptureItem{
    0x79C3F95B, 0x31F7, 0x4EC2, {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};
static constexpr GUID kIID_IDirect3DDxgiInterfaceAccess{
    0xA9B3D012, 0x3DF2, 0x4EE3, {0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1}};

struct IGraphicsCaptureItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND window, REFIID riid, void** result) = 0;
    virtual HRESULT __stdcall CreateForMonitor(HMONITOR monitor, REFIID riid, void** result) = 0;
};
struct IDirect3DDxgiInterfaceAccess : ::IUnknown {
    virtual HRESULT __stdcall GetInterface(REFIID iid, void** p) = 0;
};
extern "C" HRESULT __stdcall CreateDirect3D11DeviceFromDXGIDevice(IDXGIDevice* dxgiDevice,
                                                                  ::IInspectable** graphicsDevice);

struct Gfx {
    ComPtr<ID3D11Device> d3d;
    ComPtr<ID2D1Factory1> d2dFactory;
    ComPtr<ID2D1Device> d2d;
    ComPtr<ID2D1DeviceContext> res;
    ComPtr<IDCompositionDesktopDevice> dcomp;
    ComPtr<IDWriteFactory> dwrite;
    ComPtr<ID2D1Effect> crop, blur, saturate, shadowWide, shadowNear;
    std::wstring textFamily = L"Segoe UI";
    std::wstring iconFamily = L"Segoe Fluent Icons";
    bool ok = false;
};
[[clang::no_destroy]] Gfx g_gfx;
// Sobe a cada dispositivo novo (o primeiro, ou depois de um driver trocado ou reiniciado): o que o mod guardou
// do anterior (visuais, superfícies, bitmaps) morreu com ele e tem de ser refeito.
int g_lvGfxMade = 0;

// Verdadeiro uma vez por dispositivo novo: o mod refaz o que guardou (um só lugar por mod, depois do EnsureGfx).
bool LvGfxNew() {
    static int seen = 0;
    return std::exchange(seen, g_lvGfxMade) != g_lvGfxMade;
}

bool FamilyExists(const wchar_t* name) {
    ComPtr<IDWriteFontCollection> fonts;
    if (FAILED(g_gfx.dwrite->GetSystemFontCollection(&fonts, FALSE))) return false;
    UINT32 index;
    BOOL exists = FALSE;
    fonts->FindFamilyName(name, &index, &exists);
    return exists;
}

void StopCapture();

bool EnsureGfx() {
    if (g_gfx.ok) {
        if (g_gfx.d3d && g_gfx.d3d->GetDeviceRemovedReason() == S_OK) return true;
        StopCapture();
        g_gfx = Gfx{};
    }
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
                                        D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                 levels, 4, D3D11_SDK_VERSION, &g_gfx.d3d, nullptr, nullptr))) {
        return false;
    }
    ComPtr<IDXGIDevice> dxgi;
    if (FAILED(g_gfx.d3d.As(&dxgi))) return false;
    D2D1_FACTORY_OPTIONS options{};
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &options,
                                 reinterpret_cast<void**>(g_gfx.d2dFactory.GetAddressOf()))) ||
        FAILED(g_gfx.d2dFactory->CreateDevice(dxgi.Get(), &g_gfx.d2d)) ||
        FAILED(g_gfx.d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &g_gfx.res)) ||
        FAILED(DCompositionCreateDevice2(g_gfx.d2d.Get(), __uuidof(IDCompositionDesktopDevice),
                                         reinterpret_cast<void**>(g_gfx.dcomp.GetAddressOf()))) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(g_gfx.dwrite.GetAddressOf())))) {
        g_gfx = Gfx{};
        return false;
    }
    g_gfx.textFamily = FamilyExists(L"Segoe UI Variable Text") ? L"Segoe UI Variable Text" : L"Segoe UI";
    g_gfx.iconFamily = FamilyExists(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";
    auto& r = g_gfx.res;
    if (SUCCEEDED(r->CreateEffect(CLSID_D2D1Crop, &g_gfx.crop)) &&
        SUCCEEDED(r->CreateEffect(CLSID_D2D1GaussianBlur, &g_gfx.blur)) &&
        SUCCEEDED(r->CreateEffect(CLSID_D2D1Saturation, &g_gfx.saturate))) {
        g_gfx.crop->SetValue(D2D1_CROP_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        g_gfx.blur->SetInputEffect(0, g_gfx.crop.Get());
        g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, static_cast<UINT32>(2));  // Quality.
        g_gfx.saturate->SetInputEffect(0, g_gfx.blur.Get());
        g_gfx.saturate->SetValue(0u, 1.15f);
    } else {
        g_gfx.crop.Reset();
        g_gfx.blur.Reset();
        g_gfx.saturate.Reset();
    }
    for (ComPtr<ID2D1Effect>* fx : {std::addressof(g_gfx.shadowWide), std::addressof(g_gfx.shadowNear)}) {
        if (SUCCEEDED(r->CreateEffect(CLSID_D2D1Shadow, fx->GetAddressOf()))) {
            (*fx)->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION, static_cast<UINT32>(2));
        }
    }
    g_gfx.ok = true;
    g_lvGfxMade++;
    return true;
}

D2D1_COLOR_F Rgba(UINT32 rgb, float a = 1.0f) {
    return {((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f, a};
}

// Tema (lv): HKCU\Software\Lovama\Tema (docs/CONEXOES.md).
DWORD LvThemeValue(const wchar_t* name, DWORD fallback) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Lovama\\Tema", name, RRF_RT_REG_DWORD, nullptr, &value,
                        &size) == ERROR_SUCCESS
               ? value
               : fallback;
}

struct ThemeGlass {
    UINT32 tint = 0x161616, accent = 0x680081;
    float veil = 0.74f, blur = 40.0f;
} g_glass;

void RefreshTheme() {
    if (const DWORD theme = LvThemeValue(L"Accent", 0xFFFFFFFF); theme != 0xFFFFFFFF) {
        g_glass.accent = theme & 0xFFFFFF;
    } else {
        DWORD color = 0;
        BOOL opaque = FALSE;
        g_glass.accent = SUCCEEDED(DwmGetColorizationColor(&color, &opaque)) ? color & 0xFFFFFF : 0x680081;
    }
    g_glass.tint = LvThemeValue(L"GlassTint", 0x161616) & 0xFFFFFF;
    g_glass.veil = std::min<DWORD>(LvThemeValue(L"GlassVeil", 74), 100) / 100.0f;
    g_glass.blur = float(std::min<DWORD>(LvThemeValue(L"GlassBlur", 40), 120));
}

// O que o vidro lê da tela (o cartão mais o alcance do blur) e a janela dele, em coordenadas do monitor.
struct LvGlassArea {
    RECT source, window;
    int part;  // Uma janela pode ter mais de um vidro (a barra e a lupa da Barra de captura).
};

struct Capture {
    std::mutex mutex;
    capture::GraphicsCaptureItem item{nullptr};
    capture::Direct3D11CaptureFramePool pool{nullptr};
    capture::GraphicsCaptureSession session{nullptr};
    winrt::event_token token{};
    HMONITOR monitor = nullptr;
    RECT monRect{};
    ComPtr<ID3D11Texture2D> last;
    ComPtr<ID2D1Bitmap1> lastBitmap;
    bool running = false;
    std::atomic<bool> valid{false};
    std::atomic<bool> pending{false};
    std::atomic<int> inFlight{0};
    // Onde há vidro agora (LvGlassUse). `areasOld`: outro desenho começou, o próximo LvGlassUse refaz a lista.
    // `idle`: cartão escondido com a captura ainda quente: ninguém é avisado.
    std::mutex areaMutex;
    std::vector<LvGlassArea> areas;
    bool areasOld = false, idle = false;
    // A conferência dos pixels (só na captura, com `mutex`).
    ComPtr<ID3D11Texture2D> probe;
    HANDLE probeReady = nullptr;
    bool still = false;
    int unchecked = 0;
    HMONITOR resume = nullptr;  // A tela apagou com a captura ligada: volta aqui.
};
[[clang::no_destroy]] Capture g_cap;

void LvGlassUse(HWND window, const D2D1_RECT_F& source, int part = 0) {
    LvGlassArea a{{LONG(std::floor(source.left)), LONG(std::floor(source.top)), LONG(std::ceil(source.right)),
                   LONG(std::ceil(source.bottom))},
                  {},
                  part};
    GetWindowRect(window, &a.window);
    OffsetRect(&a.window, -g_cap.monRect.left, -g_cap.monRect.top);
    std::lock_guard lock(g_cap.areaMutex);
    if (g_cap.areasOld) g_cap.areas.clear();
    g_cap.areasOld = g_cap.idle = false;
    for (auto& b : g_cap.areas) {
        if (b.part == part && EqualRect(&b.window, &a.window)) {
            b = a;
            return;
        }
    }
    g_cap.areas.push_back(a);
}

// 0 not asked, 1 asking, 2 allowed, 3 denied (without it Windows draws a
// yellow frame around the captured monitor, so then there is no glass).
std::atomic<int> g_borderless{0};
std::atomic<bool> g_lvGlassDone{false};  // LvGlassJoinAccess ran: the mod is unloading.
HANDLE g_lvAccessThread = nullptr;  // The access request's thread (Wh_ModUninit waits: LvGlassJoinAccess).

void RequestBorderless() {
    int expected = 0;
    if (g_lvGlassDone || !g_borderless.compare_exchange_strong(expected, 1)) return;
    HANDLE thread = LvThread(kLvGlassThread, [] {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        bool allowed = false;
        try {
            auto op = capture::GraphicsCaptureAccess::RequestAccessAsync(capture::GraphicsCaptureAccessKind::Borderless);
            if (op.wait_for(std::chrono::seconds(5)) == winrt::Windows::Foundation::AsyncStatus::Completed) {
                allowed = op.GetResults() ==
                          winrt::Windows::Security::Authorization::AppCapabilityAccess::AppCapabilityAccessStatus::Allowed;
            } else {
                op.Cancel();
            }
        } catch (...) {
        }
        g_borderless = allowed ? 2 : 3;
        winrt::uninit_apartment();
    });
    if (thread) g_lvAccessThread = thread;
    else g_borderless = 3;
}

// Tela apagada: não há vblank, e com uma captura aberta e algo se mexendo (o progresso de uma cópia longa) o
// compositor gira sem ritmo (medido em 21/12: 6.865 quadros/s, um núcleo inteiro). O aviso de energia chega
// numa linha do sistema; o WM_LV_FRAME com wParam 1 leva para a linha do cartão, que para e religa a captura.
std::atomic<bool> g_lvScreenOff{false};
HANDLE g_lvScreenNotify = nullptr;
std::atomic<int> g_lvScreenCalls{0};

ULONG CALLBACK LvGlassScreen(PVOID, ULONG type, PVOID data) {
    g_lvScreenCalls++;
    const auto* setting = static_cast<const POWERBROADCAST_SETTING*>(data);
    if (type == PBT_POWERSETTINGCHANGE && setting && setting->DataLength >= sizeof(DWORD)) {
        const bool off = *reinterpret_cast<const DWORD*>(setting->Data) == 0;
        if (g_lvScreenOff.exchange(off) != off) {
            if (HWND h = g_osdWnd) PostMessageW(h, WM_LV_FRAME, 1, 0);
        }
    }
    g_lvScreenCalls--;
    return 0;
}

void LvGlassWatchScreen(bool on) {
    using RegisterFn = DWORD(WINAPI*)(LPCGUID, DWORD, HANDLE, HANDLE*);
    using UnregisterFn = DWORD(WINAPI*)(HANDLE);
    if (on == (g_lvScreenNotify != nullptr) || (on && g_lvGlassDone)) return;
    HMODULE power = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!power) return;
    if (on) {
        static constexpr GUID kDisplayState{
            0x6FE69556, 0x704A, 0x47A0, {0x8F, 0x24, 0xC2, 0x8D, 0x93, 0x6F, 0xDA, 0x47}};
        struct {
            ULONG(CALLBACK* call)(PVOID, ULONG, PVOID);
            PVOID context;
        } params{LvGlassScreen, nullptr};
        auto subscribe = reinterpret_cast<RegisterFn>(GetProcAddress(power, "PowerSettingRegisterNotification"));
        HANDLE handle = nullptr;
        if (subscribe && subscribe(&kDisplayState, 2 /*DEVICE_NOTIFY_CALLBACK*/, &params, &handle) == ERROR_SUCCESS)
            g_lvScreenNotify = handle;  // Fica com a powrprof.dll carregada.
        else FreeLibrary(power);
        return;
    }
    if (auto stop = reinterpret_cast<UnregisterFn>(GetProcAddress(power, "PowerSettingUnregisterNotification")))
        stop(g_lvScreenNotify);
    g_lvScreenNotify = nullptr;
    while (g_lvScreenCalls > 0) Sleep(1);
    FreeLibrary(power);
}

// Wh_ModUninit, after the card's thread ended: the access request can still be
// waiting (up to 5 s); unloading the mod under it would leave the thread running
// code that is gone. The same for the screen notice.
void LvGlassJoinAccess() {
    g_lvGlassDone = true;
    LvGlassWatchScreen(false);
    if (!g_lvAccessThread) return;
    WaitForSingleObject(g_lvAccessThread, 6000);
    CloseHandle(g_lvAccessThread);
    g_lvAccessThread = nullptr;
}

// O que fazer com um quadro novo da tela. O compositor entrega um quadro também quando só a janela do cartão
// muda, e ela nem aparece na captura: desenhar nesse caso provocaria o próximo quadro, para sempre (medido em
// 21/12: 180 desenhos/s com a tela parada). Fora do que o vidro lê, nada; dentro, desenhar; e conferir os
// pixels quando a mudança pode ser só nossa (cabe na janela de um cartão) ou a cada 8 quadros sem conferir
// (dois cartões lado a lado, de mods diferentes, se provocariam).
enum class LvLook { Nothing, Check, Draw };

LvLook LvGlassLook(capture::Direct3D11CaptureFrame const& frame, std::vector<RECT>& parts) {
    if (!g_cap.valid) return LvLook::Draw;  // O primeiro quadro: o cartão estava esperando o vidro.
    std::vector<LvGlassArea> areas;
    {
        std::lock_guard lock(g_cap.areaMutex);
        if (g_cap.idle) return LvLook::Nothing;
        areas = g_cap.areas;
    }
    if (areas.empty()) return LvLook::Draw;
    std::vector<RECT> dirty;  // Vazio (Windows sem a lista): conferir tudo o que o vidro lê.
    try {
        for (auto const& r : frame.DirtyRegions()) dirty.push_back({r.X, r.Y, r.X + r.Width, r.Y + r.Height});
    } catch (...) {
    }
    bool ours = true;
    for (const auto& a : areas) {
        RECT part = dirty.empty() ? a.source : RECT{};
        for (const RECT& d : dirty) {
            RECT hit;
            if (!IntersectRect(&hit, &d, &a.source)) continue;
            UnionRect(&part, &part, &hit);
            bool inside = false;
            for (const auto& b : areas) {
                if (RECT in; IntersectRect(&in, &d, &b.window) && EqualRect(&in, &d)) inside = true;
            }
            if (!inside) ours = false;
        }
        if (!IsRectEmpty(&part)) parts.push_back(part);
    }
    if (parts.empty()) return LvLook::Nothing;
    return ours || g_cap.still || ++g_cap.unchecked >= 8 ? LvLook::Check : LvLook::Draw;
}

// Os pedaços do quadro anterior (g_cap.last) e os do novo, um embaixo do outro, para a memória.
bool LvGlassProbe(ID3D11DeviceContext* ctx, ID3D11Texture2D* fresh, const std::vector<RECT>& parts) {
    UINT w = 0, h = 0;
    for (const RECT& r : parts) {
        w = std::max(w, UINT(r.right - r.left));
        h += 2 * UINT(r.bottom - r.top);
    }
    D3D11_TEXTURE2D_DESC have{};
    if (g_cap.probe) g_cap.probe->GetDesc(&have);
    if (have.Width < w || have.Height < h) {
        g_cap.probe.Reset();
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = (std::max(w, have.Width) + 63) & ~63u;
        desc.Height = (std::max(h, have.Height) + 63) & ~63u;
        desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_STAGING;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(g_gfx.d3d->CreateTexture2D(&desc, nullptr, &g_cap.probe))) return false;
    }
    if (!g_cap.probeReady) g_cap.probeReady = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    ComPtr<IDXGIDevice2> dxgi;
    if (!g_cap.probeReady || FAILED(g_gfx.d3d.As(&dxgi))) return false;
    UINT y = 0;
    for (const RECT& r : parts) {
        const D3D11_BOX box{UINT(r.left), UINT(r.top), 0, UINT(r.right), UINT(r.bottom), 1};
        const UINT height = UINT(r.bottom - r.top);
        ctx->CopySubresourceRegion(g_cap.probe.Get(), 0, 0, y, 0, g_cap.last.Get(), 0, &box);
        ctx->CopySubresourceRegion(g_cap.probe.Get(), 0, 0, y + height, 0, fresh, 0, &box);
        y += 2 * height;
    }
    return SUCCEEDED(dxgi->EnqueueSetEvent(g_cap.probeReady));  // Avisa quando a GPU acabar, sem prender ninguém.
}

bool LvGlassDiffers(ID3D11DeviceContext* ctx, ID2D1Multithread* mt, const std::vector<RECT>& parts) {
    // Uma GPU ocupada demais (um jogo): na dúvida, mudou.
    if (WaitForSingleObject(g_cap.probeReady, 20) != WAIT_OBJECT_0) return true;
    D3D11_MAPPED_SUBRESOURCE m{};
    if (mt) mt->Enter();
    const HRESULT hr = ctx->Map(g_cap.probe.Get(), 0, D3D11_MAP_READ, 0, &m);
    if (mt) mt->Leave();
    if (FAILED(hr)) return true;
    bool differs = false;
    const BYTE* row = static_cast<const BYTE*>(m.pData);
    for (const RECT& r : parts) {
        const size_t bytes = size_t(r.right - r.left) * 4, height = size_t(r.bottom - r.top);
        for (size_t i = 0; i < height && !differs; i++)
            differs = memcmp(row + i * m.RowPitch, row + (height + i) * m.RowPitch, bytes) != 0;
        if (differs) break;
        row += 2 * height * m.RowPitch;
    }
    if (mt) mt->Enter();
    ctx->Unmap(g_cap.probe.Get(), 0);
    if (mt) mt->Leave();
    return differs;
}

void OnFrame(capture::Direct3D11CaptureFramePool const& sender, winrt::Windows::Foundation::IInspectable const&) {
    g_cap.inFlight++;
    try {
        auto frame = sender.TryGetNextFrame();
        if (frame) {
            auto surface = frame.Surface();
            winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
            reinterpret_cast<::IUnknown*>(winrt::get_abi(surface))
                ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess, access.put_void());
            ComPtr<ID3D11Texture2D> tex;
            if (access && SUCCEEDED(access->GetInterface(__uuidof(ID3D11Texture2D),
                                                         reinterpret_cast<void**>(tex.GetAddressOf())))) {
                std::lock_guard lock(g_cap.mutex);
                if (g_cap.running && g_cap.last && g_gfx.d3d) {
                    D3D11_TEXTURE2D_DESC a{}, b{};
                    tex->GetDesc(&a);
                    g_cap.last->GetDesc(&b);
                    if (a.Width == b.Width && a.Height == b.Height && a.Format == b.Format) {
                        ComPtr<ID2D1Multithread> mt;
                        g_gfx.d2dFactory.As(&mt);
                        ComPtr<ID3D11DeviceContext> ctx;
                        g_gfx.d3d->GetImmediateContext(&ctx);
                        std::vector<RECT> parts;
                        const LvLook look = LvGlassLook(frame, parts);
                        if (mt) mt->Enter();
                        const bool probed = look == LvLook::Check && LvGlassProbe(ctx.Get(), tex.Get(), parts);
                        ctx->CopyResource(g_cap.last.Get(), tex.Get());
                        if (mt) mt->Leave();
                        g_cap.valid = true;
                        bool draw = look == LvLook::Draw;
                        if (look == LvLook::Check) {
                            draw = !probed || LvGlassDiffers(ctx.Get(), mt.Get(), parts);
                            g_cap.still = !draw;
                            g_cap.unchecked = 0;
                        }
                        HWND h = g_osdWnd;
                        if (draw && h && !g_cap.pending.exchange(true)) PostMessageW(h, WM_LV_FRAME, 0, 0);
                    }
                }
            }
            frame.Close();
        }
    } catch (...) {
    }
    g_cap.inFlight--;
}

void StopCapture() {
    capture::GraphicsCaptureSession session{nullptr};
    capture::Direct3D11CaptureFramePool pool{nullptr};
    winrt::event_token token{};
    {
        std::lock_guard lock(g_cap.mutex);
        g_cap.running = false;
        g_cap.valid = false;
        session = std::move(g_cap.session);
        pool = std::move(g_cap.pool);
        token = g_cap.token;
        g_cap.session = nullptr;
        g_cap.pool = nullptr;
        g_cap.token = {};
        g_cap.resume = nullptr;
    }
    try { if (pool) pool.FrameArrived(token); } catch (...) {}
    try { if (session) session.Close(); } catch (...) {}
    try { if (pool) pool.Close(); } catch (...) {}
    while (g_cap.inFlight > 0) Sleep(1);
    g_cap.last.Reset();
    g_cap.lastBitmap.Reset();
    g_cap.probe.Reset();
    g_cap.item = nullptr;
    g_cap.monitor = nullptr;
}

bool StartCapture(HMONITOR monitor) {
    // Sem a permissão "sem borda" o Windows desenha uma moldura amarela: sem vidro, a não ser
    // num mod que precisa da captura mesmo assim (kLvCaptureWithFrame).
    if ((kLvCaptureWithFrame ? g_borderless < 2 : g_borderless != 2) || !monitor || !g_gfx.ok) return false;
    if (g_cap.running && g_cap.monitor == monitor) return true;
    StopCapture();
    LvGlassWatchScreen(true);
    if (g_lvScreenOff) {  // Ninguém vendo: a captura começa quando a tela acender (LvGlassFrame).
        g_cap.resume = monitor;
        return true;
    }
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) return false;
    try {
        auto factory = winrt::get_activation_factory<capture::GraphicsCaptureItem>();
        winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
        winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                                 ->QueryInterface(kIID_IGraphicsCaptureItemInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &raw));
        capture::GraphicsCaptureItem item{raw, winrt::take_ownership_from_abi};
        auto size = item.Size();
        if (size.Width <= 0 || size.Height <= 0) return false;
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(g_gfx.d3d.As(&dxgi));
        winrt::com_ptr<::IInspectable> inspectable;
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dxgi.Get(), inspectable.put()));
        auto device = inspectable.as<direct3d11::IDirect3DDevice>();
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = static_cast<UINT>(size.Width);
        desc.Height = static_cast<UINT>(size.Height);
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        ComPtr<ID3D11Texture2D> last;
        winrt::check_hresult(g_gfx.d3d->CreateTexture2D(&desc, nullptr, &last));
        ComPtr<IDXGISurface> lastSurface;
        winrt::check_hresult(last.As(&lastSurface));
        ComPtr<ID2D1Bitmap1> lastBitmap;
        D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        winrt::check_hresult(g_gfx.res->CreateBitmapFromDxgiSurface(lastSurface.Get(), &props, &lastBitmap));
        auto pool = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            device, directx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, size);
        auto session = pool.CreateCaptureSession(item);
        try { session.IsBorderRequired(false); } catch (...) {}
        try { session.IsCursorCaptureEnabled(false); } catch (...) {}
        // Sem isto a captura entrega no máximo 60 quadros/s (o intervalo padrão é de 16 ms). E a lista do que
        // mudou em cada quadro (LvGlassLook).
        try { session.MinUpdateInterval(std::chrono::milliseconds(1)); } catch (...) {}
        try { session.DirtyRegionMode(capture::GraphicsCaptureDirtyRegionMode::ReportOnly); } catch (...) {}
        {
            std::lock_guard lock(g_cap.areaMutex);
            g_cap.areas.clear();
            g_cap.areasOld = g_cap.idle = false;
        }
        {
            std::lock_guard lock(g_cap.mutex);
            g_cap.still = false;
            g_cap.unchecked = 0;
            g_cap.pending = false;
            g_cap.item = item;
            g_cap.pool = pool;
            g_cap.session = session;
            g_cap.monitor = monitor;
            g_cap.monRect = mi.rcMonitor;
            g_cap.last = last;
            g_cap.lastBitmap = lastBitmap;
            g_cap.valid = false;
            g_cap.running = true;
            g_cap.token = pool.FrameArrived(OnFrame);
        }
        session.StartCapture();
        return true;
    } catch (...) {
        Wh_Log(L"%s", kLvGlassLog);
    }
    StopCapture();
    return false;
}

// O começo do WM_LV_FRAME, na linha do cartão. Falso: não há o que desenhar. wParam 1: a tela apagou (a captura
// para) ou acendeu (volta).
bool LvGlassFrame(WPARAM screen, bool visible) {
    if (screen) {
        if (g_lvScreenOff) {
            if (HMONITOR monitor = g_cap.running ? g_cap.monitor : nullptr) {
                StopCapture();
                g_cap.resume = monitor;
            }
        } else if (HMONITOR monitor = std::exchange(g_cap.resume, nullptr)) {
            StartCapture(monitor);
        }
        return false;
    }
    g_cap.pending = false;
    std::lock_guard lock(g_cap.areaMutex);
    g_cap.areasOld = true;
    g_cap.idle = !visible;
    return visible;
}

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

double SinceMs(LARGE_INTEGER start) {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (t.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
}

double EaseInOut(double t) {
    t = std::clamp(t, 0.0, 1.0);
    return t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2;
}

// Cubic ease in-out (slow-fast-slow, no overshoot) as a compositor animation:
// it runs on the DWM's clock, at the monitor's rate.
ComPtr<IDCompositionAnimation> Ease(double from, double to, double ms) {
    ComPtr<IDCompositionAnimation> a;
    if (FAILED(g_gfx.dcomp->CreateAnimation(&a))) return nullptr;
    const double d = std::max(ms, 1.0) / 1000.0, h = d / 2, delta = to - from;
    a->AddCubic(0.0, float(from), 0.0f, 0.0f, float(4 * delta / (d * d * d)));
    a->AddCubic(h, float(from + delta * 0.5), float(delta * 3 / d), float(-delta * 6 / (d * d)),
                float(delta * 4 / (d * d * d)));
    a->End(d, float(to));
    return a;
}

ComPtr<ID2D1Bitmap1> TargetBitmap(int w, int h) {
    ComPtr<ID2D1Bitmap1> b;
    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    g_gfx.res->CreateBitmap({static_cast<UINT32>(std::max(w, 1)), static_cast<UINT32>(std::max(h, 1))}, nullptr, 0,
                            props, &b);
    return b;
}

void Present(IDCompositionSurface* surface, ID2D1Bitmap1* bitmap) {
    if (!surface || !bitmap) return;
    ComPtr<ID2D1DeviceContext> dc;
    POINT off{};
    if (FAILED(surface->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), reinterpret_cast<void**>(dc.GetAddressOf()),
                                  &off))) {
        return;
    }
    dc->SetDpi(96, 96);
    dc->SetTransform(D2D1::Matrix3x2F::Translation(float(off.x), float(off.y)));
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->DrawBitmap(bitmap, nullptr, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    surface->EndDraw();
}
// ==/lv-shared lv-vidro==


////////////////////////////////////////////////////////////////////////////////
// Live glass: a WGC capture of the monitor (the card's window is excluded
// from capture), blurred by D2D on each new frame while the card shows.


////////////////////////////////////////////////////////////////////////////////
// Volume (default render device) and brightness (DDC/CI).

bool WithEndpointVolume(auto&& fn) {
    ComPtr<IMMDeviceEnumerator> enumerator;
    ComPtr<IMMDevice> device;
    ComPtr<IAudioEndpointVolume> volume;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))) ||
        FAILED(enumerator->GetDefaultAudioEndpoint(eRender, eMultimedia, &device)) ||
        FAILED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr,
                                reinterpret_cast<void**>(volume.GetAddressOf())))) {
        return false;
    }
    fn(volume.Get());
    return true;
}

// Changes the volume by `steps` steps (0 = only read; mute toggles the mute).
// Returns the new level (0..100) and the mute state.
bool ChangeVolume(int steps, bool toggleMute, int* level, bool* muted) {
    return WithEndpointVolume([&](IAudioEndpointVolume* v) {
        float scalar = 0;
        BOOL mute = FALSE;
        v->GetMasterVolumeLevelScalar(&scalar);
        v->GetMute(&mute);
        int value = static_cast<int>(std::lround(scalar * 100.0f));
        if (toggleMute) {
            mute = !mute;
            v->SetMute(mute, nullptr);
        } else if (steps) {
            const int step = g_settings.volumeStep;
            int next = steps > 0 ? (value / step + steps) * step : ((value + step - 1) / step + steps) * step;
            next = std::clamp(next, 0, 100);
            if (next != value) v->SetMasterVolumeLevelScalar(next / 100.0f, nullptr);
            if (mute && steps > 0) {
                mute = FALSE;
                v->SetMute(FALSE, nullptr);
            }
            value = next;
        }
        *level = value;
        *muted = mute != FALSE;
    });
}

// Brightness: the card shows the target at once; a thread of its own talks
// to the monitor (DDC/CI is slow: tens of ms per call) and always applies the
// newest target.
std::atomic<int> g_brightTarget{-1};  // -1: not read yet.
std::atomic<int> g_brightApplied{-1};
std::atomic<bool> g_brightOk{false};
std::atomic<int> g_brightPendingSteps{0};  // Steps asked before the first read.

// The handle of a monitor dies when the monitor goes off and comes back (5 minutes away, its own button), and nothing says
// so: every order "works" or fails and the brightness stays (P-039). So after a pause the monitor is opened and read
// again (its buttons or Noite may have changed it too), an order that fails opens it again, and the last one is checked.
void BrightnessThread() {
    HMONITOR lastMonitor = nullptr;
    std::vector<PHYSICAL_MONITOR> monitors;
    auto release = [&] {
        if (!monitors.empty()) DestroyPhysicalMonitors(static_cast<DWORD>(monitors.size()), monitors.data());
        monitors.clear();
    };
    HANDLE waits[2] = {g_quit, g_brightWake};
    // False: the mod is going away.
    auto rest = [&](DWORD ms) { return WaitForMultipleObjects(2, waits, FALSE, ms) != WAIT_OBJECT_0; };
    DWORD rangeMin = 0, rangeMax = 100;
    auto read = [&](int* percent) {
        DWORD minimum = 0, current = 0, maximum = 0;
        if (monitors.empty() || !GetMonitorBrightness(monitors[0].hPhysicalMonitor, &minimum, &current, &maximum) ||
            maximum <= minimum)
            return false;
        rangeMin = minimum, rangeMax = maximum;
        *percent = static_cast<int>(((current - minimum) * 100 + (maximum - minimum) / 2) / (maximum - minimum));
        return true;
    };
    constexpr ULONGLONG kStaleMs = 3000;
    ULONGLONG usedAt = 0;
    int failures = 0, checks = 0, again = 0, ordered = -1;  // In a row; checks left of the last order; repeats of it.
    bool unsure = false, reopen = false, dash = false;  // The last order has not been seen on the monitor; its handle looks
                                                       // dead; the card shows "—".
    for (;;) {
        // The monitor with the taskbar the wheel was over is the primary one
        // in practice; the cursor's monitor covers the other cases.
        POINT pt{};
        GetCursorPos(&pt);
        HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
        const bool asked = g_brightPendingSteps || (g_brightTarget >= 0 && g_brightTarget != g_brightApplied);
        if (monitor != lastMonitor || (asked && (!g_brightOk || GetTickCount64() - usedAt > kStaleMs)) || reopen ||
            lastMonitor == nullptr) {
            release();
            DWORD count = 0;
            if (GetNumberOfPhysicalMonitorsFromHMONITOR(monitor, &count) && count) {
                monitors.resize(count);
                if (!GetPhysicalMonitorsFromHMONITOR(monitor, count, monitors.data())) monitors.clear();
            }
            // DDC/CI sometimes refuses a read right after another: a few tries.
            int percent = 0;
            bool ok = false;
            for (int attempt = 0; attempt < 4 && !monitors.empty() && !ok; attempt++) {
                if (attempt) Sleep(60);
                ok = read(&percent);
            }
            const bool same = monitor == lastMonitor;
            lastMonitor = monitor;
            if (ok) {
                usedAt = GetTickCount64();
                failures = 0;
                reopen = false;
                // The steps asked meanwhile count from what the monitor really has.
                const int was = same ? g_brightApplied.load() : -1;
                g_brightApplied = percent;
                const int pending = g_brightPendingSteps.exchange(0) * g_settings.brightnessStep;
                int target = g_brightTarget, wanted;
                do {
                    wanted = std::clamp((target < 0 || was < 0 ? percent : unsure ? target : percent + target - was) + pending, 0, 100);
                } while (!g_brightTarget.compare_exchange_weak(target, wanted));
                g_brightOk = true;
                if ((asked && wanted != target) || dash) {
                    dash = false;
                    if (HWND h = g_osdWnd) PostMessageW(h, WM_OSD_BRIGHT, 0, 1);
                }
            } else {
                g_brightOk = false;
                // One that has just come back ignores everything for up to 20 s.
                if ((asked || reopen) && ++failures < 40) {
                    if (!dash && asked) {
                        dash = true;
                        if (HWND h = g_osdWnd) PostMessageW(h, WM_OSD_BRIGHT, 1, 1);
                    }
                    if (!rest(500)) break;
                    continue;
                }
                failures = 0;
                g_brightPendingSteps = 0;
                g_brightTarget = g_brightApplied = -1;
                unsure = reopen = false;
                checks = 0;
            }
        }
        const int target = g_brightTarget;
        if (g_brightOk && target >= 0 && target != g_brightApplied) {
            bool all = true;
            for (auto& m : monitors) {
                const DWORD value = rangeMin + (rangeMax - rangeMin) * static_cast<DWORD>(target) / 100;
                if (!SetMonitorBrightness(m.hPhysicalMonitor, value)) {
                    Sleep(60);
                    all = SetMonitorBrightness(m.hPhysicalMonitor, value) && all;
                }
            }
            usedAt = GetTickCount64();
            if (all) {
                again = target == ordered ? again + 1 : 0;
                ordered = target;
                g_brightApplied = target;
                checks = 20;
                unsure = true;
                failures = 0;
            } else {
                g_brightOk = false;  // Open it again.
                if (++failures >= 40) g_brightTarget = g_brightApplied.load(), failures = 0;
                else if (!rest(failures > 2 ? 500 : 60)) break;
            }
            continue;  // A newer target may have arrived meanwhile.
        }
        if (g_brightOk && checks > 0) {  // Did it obey? Read once the wheel rests.
            const DWORD r = WaitForMultipleObjects(2, waits, FALSE, checks == 20 ? 300 : 1000);
            if (r == WAIT_OBJECT_0) break;
            int percent = 0;
            if (r != WAIT_TIMEOUT) continue;
            checks--;
            if (read(&percent)) {
                usedAt = GetTickCount64();
                unsure = false;
                if (std::abs(percent - g_brightApplied) > 1) {
                    g_brightApplied = percent;  // Ordered again, from the top.
                    int mine = ordered;
                    if (again >= 5) g_brightTarget.compare_exchange_strong(mine, percent), ordered = -1;
                } else {
                    checks = 0;
                }
            } else if (checks % 2 == 0) {
                reopen = true;  // Two silent reads: it said yes, but may be dead.
            }
            continue;
        }
        if (!rest(INFINITE)) break;
    }
    release();
}

////////////////////////////////////////////////////////////////////////////////
// The card. One window (click-through, never active, excluded from capture)
// with a DirectComposition tree:
//   root  (opacity + scale: the slow-fast-slow entry and exit)
//     back   live blur of the screen behind the card (rounded clip)
//     chrome shadow, theme veil, edges, icon, number, the bar's track
//     fill   the bar in the accent color; its clip's right edge moves

enum class Kind { Volume, Brightness, App, Battery, Disk, GpuHot, Heavy };  // App: one app's audio sessions (Ctrl + wheel).
// Disk, GpuHot (1.3): a warning with a text in place of the bar and the number (g_alertText).
bool IsAlert(Kind k) { return k == Kind::Disk || k == Kind::GpuHot || k == Kind::Heavy; }
[[clang::no_destroy]] std::wstring g_alertText;
enum class Phase { Hidden, Shown, Closing };

constexpr double kInMs = 170.0, kOutMs = 220.0, kBarMs = 140.0, kGlassMs = 160.0;
constexpr float kCardW = 208.0f, kCardH = 44.0f, kMargin = 28.0f, kGap = 14.0f;
constexpr float kIconPx = 16.0f;  // Fluent icons are 16 px glyphs (not text).

struct Card {
    HWND hwnd = nullptr;
    float s = 1.0f;
    float width = kCardW;    // Of the card, unscaled: a warning grows with its text.
    int w = 0, h = 0;        // Window size.
    D2D1_RECT_F card{};      // Card rectangle, window coordinates.
    D2D1_RECT_F bar{};       // The bar's track.
    HMONITOR monitor = nullptr;
    Phase phase = Phase::Hidden;
    Kind kind = Kind::Volume;
    int value = 0;
    bool muted = false;
    int appX = 0;            // Kind::App: the middle of the app's button (screen).
    bool backShown = false;
    // The bar's motion, so a new step starts from where the bar is now.
    double barFrom = 0, barTo = 0;
    LARGE_INTEGER barStart{};
    // Opacity at the last phase change, to continue an interrupted exit.
    double opFrom = 0, opTo = 0, opMs = 1;
    LARGE_INTEGER opStart{};
    int wheelPendingVolume = 0, wheelPendingBright = 0, wheelPendingApp = 0;
    ComPtr<ID2D1Bitmap1> appIcon;  // Kind::App: the app's icon in place of the glyph.
    std::wstring appIconPath;
    int appIconMade = 0;  // g_lvGfxMade: the icon belongs to the graphics device.
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, chrome, fill;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx;
    ComPtr<IDCompositionScaleTransform> scale;
    ComPtr<IDCompositionRectangleClip> backClip, fillClip;
    ComPtr<IDCompositionSurface> backSurface, chromeSurface, fillSurface;
    ComPtr<ID2D1Bitmap1> blurTarget;
    ComPtr<IDWriteTextFormat> number, icon, label;
    HANDLE timer = nullptr;  // Waitable: hold, then exit, then stop the capture.
    int timerStage = 0;      // 1: hold ended -> exit. 2: exit ended -> hide. 3: idle -> stop capture.
};
[[clang::no_destroy]] Card g_card;


void SetTimerStage(int stage, double ms) {
    g_card.timerStage = stage;
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(ms * 10000.0);
    SetWaitableTimer(g_card.timer, &due, 0, nullptr, nullptr, FALSE);
}


const wchar_t* IconFor(Kind kind, int value, bool muted) {
    if (kind == Kind::Brightness) return L"\xE706";
    if (kind == Kind::Disk) return L"\xEDA2";    // HardDrive
    if (kind == Kind::GpuHot || kind == Kind::Heavy) return L"\xE7BA";  // Warning
    if (kind == Kind::Battery) {  // Battery0..Battery9, full: Battery10.
        static const wchar_t levels[11][2] = {{0xE850, 0}, {0xE851, 0}, {0xE852, 0}, {0xE853, 0}, {0xE854, 0}, {0xE855, 0},
                                              {0xE856, 0}, {0xE857, 0}, {0xE858, 0}, {0xE859, 0}, {0xE83F, 0}};
        return levels[std::clamp(value / 10, 0, 10)];
    }
    if (muted) return L"\xE74F";
    if (value == 0) return L"\xE992";
    if (value < 34) return L"\xE993";
    if (value < 67) return L"\xE994";
    return L"\xE995";
}

bool Glass() { return g_borderless == 2 && g_gfx.blur; }

void RenderChrome() {
    auto& dc = g_gfx.res;
    const float s = g_card.s, radius = (g_card.card.bottom - g_card.card.top) / 2;
    D2D1_ROUNDED_RECT shape = {g_card.card, radius, radius};
    auto shapeBmp = TargetBitmap(g_card.w, g_card.h), chrome = TargetBitmap(g_card.w, g_card.h);
    if (!shapeBmp || !chrome) return;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(shapeBmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0), &brush);
    dc->FillRoundedRectangle(shape, brush.Get());
    dc->EndDraw();

    ComPtr<ID2D1RectangleGeometry> whole;
    ComPtr<ID2D1RoundedRectangleGeometry> inner;
    ComPtr<ID2D1PathGeometry> outside;
    ComPtr<ID2D1GeometrySink> sink;
    g_gfx.d2dFactory->CreateRectangleGeometry({0, 0, float(g_card.w), float(g_card.h)}, &whole);
    g_gfx.d2dFactory->CreateRoundedRectangleGeometry(shape, &inner);
    g_gfx.d2dFactory->CreatePathGeometry(&outside);
    if (whole && inner && outside && SUCCEEDED(outside->Open(&sink))) {
        whole->CombineWithGeometry(inner.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.Get());
        sink->Close();
    }

    dc->SetTarget(chrome.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    if (outside && g_gfx.shadowWide && g_gfx.shadowNear) {
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), outside.Get()), nullptr);
        g_gfx.shadowWide->SetInput(0, shapeBmp.Get());
        g_gfx.shadowWide->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 9.0f * s);
        g_gfx.shadowWide->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.46f));
        dc->DrawImage(g_gfx.shadowWide.Get(), D2D1::Point2F(0, 6 * s));
        g_gfx.shadowNear->SetInput(0, shapeBmp.Get());
        g_gfx.shadowNear->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 1.5f * s);
        g_gfx.shadowNear->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.30f));
        dc->DrawImage(g_gfx.shadowNear.Get(), D2D1::Point2F(0, 1 * s));
        dc->PopLayer();
        g_gfx.shadowWide->SetInput(0, nullptr);
        g_gfx.shadowNear->SetInput(0, nullptr);
    }
    brush->SetColor(Glass() ? Rgba(g_glass.tint, g_glass.veil) : Rgba(0x1C1C1C, 0.97f));
    dc->FillRoundedRectangle(shape, brush.Get());
    const auto& c = g_card.card;
    brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{c.left + 0.5f, c.top + 0.5f, c.right - 0.5f, c.bottom - 0.5f}, radius, radius},
                             brush.Get(), 1.0f);
    D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.15f)}, {0.35f, Rgba(0xFFFFFF, 0.07f)},
                                  {1.0f, Rgba(0xFFFFFF, 0.045f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1LinearGradientBrush> edge;
    dc->CreateGradientStopCollection(stops, 3, &collection);
    if (collection) dc->CreateLinearGradientBrush({{0, c.top}, {0, c.bottom}}, collection.Get(), &edge);
    if (edge) {
        dc->DrawRoundedRectangle({{c.left + 1.5f, c.top + 1.5f, c.right - 1.5f, c.bottom - 1.5f}, radius - 1, radius - 1},
                                 edge.Get(), 1.0f);
    }

    // Icon, track, number.
    const bool dim = g_card.kind != Kind::Brightness && g_card.muted;
    const bool lowBattery = (g_card.kind == Kind::Battery && g_card.value < 15) || IsAlert(g_card.kind);
    const float cy = (c.top + c.bottom) / 2;
    brush->SetColor(Rgba(dim || lowBattery ? 0xFF5A5F : 0xFFFFFF, 0.92f));
    if ((g_card.kind == Kind::App || g_card.kind == Kind::Heavy) && g_card.appIcon) {
        const float x = c.left + 14 * s + 4 * s;  // 16 px icon in the glyph's 24 px box.
        dc->DrawBitmap(g_card.appIcon.Get(), {x, cy - 8 * s, x + 16 * s, cy + 8 * s}, dim ? 0.5f : 1.0f);
    } else {
        const wchar_t* glyph = IconFor(g_card.kind, g_card.value, g_card.muted);
        dc->DrawText(glyph, static_cast<UINT32>(wcslen(glyph)), g_card.icon.Get(),
                     {c.left + 14 * s, cy - 12 * s, c.left + 14 * s + 24 * s, cy + 12 * s}, brush.Get());
    }
    const auto& b = g_card.bar;
    if (IsAlert(g_card.kind)) {  // The text in the place of the bar and the number.
        brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        dc->DrawText(g_alertText.c_str(), static_cast<UINT32>(g_alertText.size()), g_card.label.Get(),
                     {b.left - 4 * s, cy - 12 * s, c.right - 16 * s, cy + 12 * s}, brush.Get());
        dc->EndDraw();
        dc->SetTarget(nullptr);
        Present(g_card.chromeSurface.Get(), chrome.Get());
        return;
    }
    const float br = (b.bottom - b.top) / 2;
    brush->SetColor(Rgba(0xFFFFFF, 0.22f));
    dc->FillRoundedRectangle({b, br, br}, brush.Get());
    if (g_card.kind == Kind::App && g_card.muted) {  // Its own icon stands on the left: the "muted" goes in the number's place.
        const float right = c.right - 14 * s;
        brush->SetColor(Rgba(0xFF5A5F, 0.95f));
        dc->DrawText(L"\xE74F", 1, g_card.icon.Get(), {right - 24 * s, cy - 12 * s, right, cy + 12 * s}, brush.Get());
        dc->EndDraw();
        dc->SetTarget(nullptr);
        Present(g_card.chromeSurface.Get(), chrome.Get());
        return;
    }
    wchar_t text[8];
    int n = g_card.value < 0 ? wsprintfW(text, L"\x2014") : wsprintfW(text, L"%d", g_card.value);  // —: app without sound
    brush->SetColor(Rgba(0xFFFFFF, dim ? 0.55f : 0.95f));
    dc->DrawText(text, n, g_card.number.Get(), {b.right + 8 * s, cy - 12 * s, c.right - 16 * s, cy + 12 * s},
                 brush.Get());
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_card.chromeSurface.Get(), chrome.Get());
}

void RenderFill() {
    const auto& b = g_card.bar;
    const int fw = static_cast<int>(std::ceil(b.right - b.left)), fh = static_cast<int>(std::ceil(b.bottom - b.top));
    auto bmp = TargetBitmap(fw, fh);
    if (!bmp) return;
    auto& dc = g_gfx.res;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    if (IsAlert(g_card.kind)) {  // No bar.
        dc->EndDraw();
        dc->SetTarget(nullptr);
        Present(g_card.fillSurface.Get(), bmp.Get());
        return;
    }
    const bool dim = g_card.kind != Kind::Brightness && g_card.muted;
    const bool lowBattery = g_card.kind == Kind::Battery && g_card.value < 15;
    dc->CreateSolidColorBrush(dim ? Rgba(0xFFFFFF, 0.35f) : lowBattery ? Rgba(0xFF5A5F) : Rgba(g_glass.accent), &brush);
    const float r = fh / 2.0f;
    dc->FillRoundedRectangle({{0, 0, float(fw), float(fh)}, r, r}, brush.Get());
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_card.fillSurface.Get(), bmp.Get());
}

void RenderBack() {
    if (!Glass() || !g_card.backSurface || !g_cap.valid || !g_cap.lastBitmap) return;
    const auto& c = g_card.card;
    const int cw = static_cast<int>(c.right - c.left), ch = static_cast<int>(c.bottom - c.top);
    if (!g_card.blurTarget) g_card.blurTarget = TargetBitmap(cw, ch);
    if (!g_card.blurTarget) return;
    RECT wr{};
    GetWindowRect(g_card.hwnd, &wr);
    const RECT& mon = g_cap.monRect;
    const float sigma = g_glass.blur * g_card.s, pad = 3 * sigma;
    float left = float(wr.left + c.left - mon.left), top = float(wr.top + c.top - mon.top);
    float monW = float(mon.right - mon.left), monH = float(mon.bottom - mon.top);
    D2D1_RECT_F crop = {std::max(0.0f, left - pad), std::max(0.0f, top - pad), std::min(monW, left + cw + pad),
                        std::min(monH, top + ch + pad)};
    auto& dc = g_gfx.res;
    g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
    g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
    LvGlassUse(g_card.hwnd, crop);
    g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
    dc->SetTarget(g_card.blurTarget.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0x121212));
    dc->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
    dc->EndDraw();
    dc->SetTarget(nullptr);
    g_gfx.crop->SetInput(0, nullptr);
    Present(g_card.backSurface.Get(), g_card.blurTarget.Get());
    if (!g_card.backShown) {
        g_card.backShown = true;
        if (auto a = Ease(0, 1, kGlassMs)) g_card.backFx->SetOpacity(a.Get());
    }
}

void ReleaseVisuals() {
    Card fresh;
    fresh.hwnd = g_card.hwnd;
    fresh.timer = g_card.timer;
    fresh.phase = Phase::Hidden;
    fresh.appIcon = std::move(g_card.appIcon);  // Made before Show(), which may be building the card.
    fresh.appIconPath = std::move(g_card.appIconPath);
    fresh.appIconMade = g_card.appIconMade;
    g_card = std::move(fresh);
}

// Builds the composition tree for the card's monitor (size by its DPI).
bool BuildVisuals(HMONITOR monitor, float width) {
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
    if (getDpi) getDpi(monitor, 0, &dpiX, &dpiY);
    const float s = dpiX / 96.0f;
    if (g_card.root && g_card.monitor == monitor && std::abs(g_card.s - s) < 0.001f && g_card.width == width) return true;
    ReleaseVisuals();
    g_card.s = s;
    g_card.monitor = monitor;
    g_card.width = width;
    const float m = kMargin * s, cw = std::round(width * s), ch = std::round(kCardH * s);
    g_card.w = static_cast<int>(cw + 2 * m);
    g_card.h = static_cast<int>(ch + 2 * m);
    g_card.card = {m, m, m + cw, m + ch};
    const float barLeft = m + 46 * s, barRight = m + cw - 52 * s, cy = m + ch / 2, bh = std::round(4 * s);
    g_card.bar = {barLeft, std::round(cy - bh / 2), barRight, std::round(cy - bh / 2) + bh};

    auto& dcomp = g_gfx.dcomp;
    if (FAILED(dcomp->CreateTargetForHwnd(g_card.hwnd, TRUE, &g_card.target)) ||
        FAILED(dcomp->CreateVisual(&g_card.root)) || FAILED(dcomp->CreateVisual(&g_card.back)) ||
        FAILED(dcomp->CreateVisual(&g_card.chrome)) || FAILED(dcomp->CreateVisual(&g_card.fill)) ||
        FAILED(dcomp->CreateEffectGroup(&g_card.rootFx)) || FAILED(dcomp->CreateEffectGroup(&g_card.backFx)) ||
        FAILED(dcomp->CreateScaleTransform(&g_card.scale)) || FAILED(dcomp->CreateRectangleClip(&g_card.backClip)) ||
        FAILED(dcomp->CreateRectangleClip(&g_card.fillClip)) ||
        FAILED(dcomp->CreateSurface(g_card.w, g_card.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                    &g_card.chromeSurface)) ||
        FAILED(dcomp->CreateSurface(static_cast<UINT>(cw), static_cast<UINT>(ch), DXGI_FORMAT_B8G8R8A8_UNORM,
                                    DXGI_ALPHA_MODE_PREMULTIPLIED, &g_card.backSurface)) ||
        FAILED(dcomp->CreateSurface(static_cast<UINT>(std::ceil(barRight - barLeft)), static_cast<UINT>(bh),
                                    DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &g_card.fillSurface))) {
        ReleaseVisuals();
        return false;
    }
    auto make = [&](const wchar_t* family, DWRITE_FONT_WEIGHT weight, float size, DWRITE_TEXT_ALIGNMENT align,
                    ComPtr<IDWriteTextFormat>& out) {
        if (FAILED(g_gfx.dwrite->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                                  DWRITE_FONT_STRETCH_NORMAL, size, L"", &out))) {
            return false;
        }
        out->SetTextAlignment(align);
        out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        return true;
    };
    if (!make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_SEMI_BOLD, 14.0f * s, DWRITE_TEXT_ALIGNMENT_TRAILING,
              g_card.number) ||
        !make(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, kIconPx * s, DWRITE_TEXT_ALIGNMENT_CENTER,
              g_card.icon) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 13.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_card.label)) {
        ReleaseVisuals();
        return false;
    }
    const auto& c = g_card.card;
    const float radius = ch / 2;
    g_card.backClip->SetLeft(0.0f);
    g_card.backClip->SetTop(0.0f);
    g_card.backClip->SetRight(cw);
    g_card.backClip->SetBottom(ch);
    {
        auto* clip = g_card.backClip.Get();
        clip->SetTopLeftRadiusX(radius);
        clip->SetTopLeftRadiusY(radius);
        clip->SetTopRightRadiusX(radius);
        clip->SetTopRightRadiusY(radius);
        clip->SetBottomLeftRadiusX(radius);
        clip->SetBottomLeftRadiusY(radius);
        clip->SetBottomRightRadiusX(radius);
        clip->SetBottomRightRadiusY(radius);
    }
    g_card.back->SetOffsetX(c.left);
    g_card.back->SetOffsetY(c.top);
    g_card.back->SetContent(g_card.backSurface.Get());
    g_card.back->SetClip(g_card.backClip.Get());
    g_card.backFx->SetOpacity(0.0f);
    g_card.back->SetEffect(g_card.backFx.Get());
    g_card.chrome->SetContent(g_card.chromeSurface.Get());
    g_card.fill->SetOffsetX(g_card.bar.left);
    g_card.fill->SetOffsetY(g_card.bar.top);
    g_card.fill->SetContent(g_card.fillSurface.Get());
    g_card.fillClip->SetLeft(0.0f);
    g_card.fillClip->SetTop(0.0f);
    g_card.fillClip->SetBottom(g_card.bar.bottom - g_card.bar.top);
    g_card.fillClip->SetRight(0.0f);
    g_card.fill->SetClip(g_card.fillClip.Get());
    g_card.scale->SetCenterX((c.left + c.right) / 2);
    g_card.scale->SetCenterY((c.top + c.bottom) / 2);
    g_card.rootFx->SetOpacity(0.0f);
    g_card.root->SetEffect(g_card.rootFx.Get());
    g_card.root->SetTransform(g_card.scale.Get());
    g_card.root->AddVisual(g_card.back.Get(), FALSE, nullptr);
    g_card.root->AddVisual(g_card.chrome.Get(), TRUE, g_card.back.Get());
    g_card.root->AddVisual(g_card.fill.Get(), TRUE, g_card.chrome.Get());
    g_card.target->SetRoot(g_card.root.Get());
    return true;
}

double CurrentOpacity() {
    if (g_card.phase == Phase::Hidden) return 0;
    double t = SinceMs(g_card.opStart) / g_card.opMs;
    return g_card.opFrom + (g_card.opTo - g_card.opFrom) * EaseInOut(t);
}

void AnimateOpacity(double to, double ms) {
    const double from = CurrentOpacity();
    g_card.opFrom = from;
    g_card.opTo = to;
    g_card.opMs = ms * std::max(0.25, std::abs(to - from));
    QueryPerformanceCounter(&g_card.opStart);
    if (auto a = Ease(from, to, g_card.opMs)) g_card.rootFx->SetOpacity(a.Get());
    // Scale: 0.96 hidden, 1 shown, along with the opacity.
    if (auto a = Ease(0.96 + 0.04 * from, 0.96 + 0.04 * to, g_card.opMs)) {
        g_card.scale->SetScaleX(a.Get());
        g_card.scale->SetScaleY(a.Get());
    }
}

void AnimateBar(double to) {
    const double w = g_card.bar.right - g_card.bar.left;
    double from = g_card.barTo;
    double t = SinceMs(g_card.barStart) / kBarMs;
    if (t < 1) from = g_card.barFrom + (g_card.barTo - g_card.barFrom) * EaseInOut(t);
    if (g_card.phase == Phase::Hidden) from = to;  // Appears already at the value.
    g_card.barFrom = from;
    g_card.barTo = to;
    QueryPerformanceCounter(&g_card.barStart);
    if (std::abs(to - from) < 0.0001) {
        g_card.fillClip->SetRight(float(to * w));
    } else if (auto a = Ease(from * w, to * w, kBarMs)) {
        g_card.fillClip->SetRight(a.Get());
    }
}

// Where the taskbar's thumbnails start (screen y): the last ones told by Miniaturas instantâneas, or Windows' usual size.
int ThumbnailTop(HWND tray, int taskbarTop) {
    const auto told = reinterpret_cast<LONG_PTR>(GetPropW(tray, L"LvThumbTop"));
    const int top = told ? static_cast<int>(told - 0x10000) : 0;
    const int usual = taskbarTop - static_cast<int>(176 * g_card.s);
    return told && top < taskbarTop && top > taskbarTop - static_cast<int>(700 * g_card.s) ? std::min(top, usual) : usual;
}

// True if the window changed its place.
bool PlaceWindow(HMONITOR monitor) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(monitor, &mi);
    // Above the taskbar (its height even while it hides itself), centered.
    float taskbar = 48 * g_card.s;
    if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        RECT tr{};
        if (GetWindowRect(tray, &tr) && MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST) == monitor &&
            tr.right - tr.left > tr.bottom - tr.top) {
            taskbar = float(tr.bottom - tr.top);
        }
    }
    int x = (mi.rcMonitor.left + mi.rcMonitor.right) / 2 - g_card.w / 2;
    int bottom = static_cast<int>(mi.rcMonitor.bottom - taskbar);
    // One app's volume: the wheel is over its button, whose thumbnail opens in this place, in a window band above every
    // ordinary window. So the card goes above it, over the same button.
    if (g_card.kind == Kind::App) {
        // Only the shadow may leave the screen: the card keeps the same gap from its edges.
        const int gap = static_cast<int>(kGap * g_card.s);
        const int first = mi.rcMonitor.left + gap - static_cast<int>(g_card.card.left);
        const int last = mi.rcMonitor.right - gap - static_cast<int>(g_card.card.right);
        x = std::clamp(g_card.appX - static_cast<int>((g_card.card.left + g_card.card.right) / 2), first, std::max(first, last));
        if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
            tray && MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST) == monitor) {
            bottom = ThumbnailTop(tray, bottom);
        }
    }
    const int y = static_cast<int>(bottom - kGap * g_card.s - g_card.card.bottom);
    if (RECT now{}; IsWindowVisible(g_card.hwnd) && GetWindowRect(g_card.hwnd, &now) && now.left == x && now.top == y) return false;
    SetWindowPos(g_card.hwnd, HWND_TOPMOST, x, y, g_card.w, g_card.h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
    return true;
}

// A warning as wide as its text (208 to 340 px at 100%); the rest is always 208.
float CardWidth(Kind kind) {
    if (!IsAlert(kind)) return kCardW;
    ComPtr<IDWriteTextFormat> format;
    ComPtr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS m{};
    if (FAILED(g_gfx.dwrite->CreateTextFormat(g_gfx.textFamily.c_str(), nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                                              DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"", &format)) ||
        FAILED(g_gfx.dwrite->CreateTextLayout(g_alertText.c_str(), static_cast<UINT32>(g_alertText.size()), format.Get(), 2000, 40, &layout)) ||
        FAILED(layout->GetMetrics(&m))) {
        return kCardW;
    }
    return std::clamp(std::ceil(m.widthIncludingTrailingWhitespace) + 64, kCardW, 340.0f);
}

void Show(Kind kind, int value, bool muted, int holdMs = -1) {
    if (!EnsureGfx()) return;
    if (LvGfxNew()) ReleaseVisuals();  // The driver was updated or reset: made on the old device, dead.
    RequestBorderless();
    POINT pt{};
    GetCursorPos(&pt);
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    const float width = CardWidth(kind);
    const bool moved = g_card.monitor != monitor || g_card.width != width;
    const bool appearing = g_card.phase == Phase::Hidden || moved;
    const bool kindChanged = g_card.kind != kind;
    if (appearing) {
        RefreshTheme();
        if (moved && g_card.phase != Phase::Hidden) {
            ShowWindow(g_card.hwnd, SW_HIDE);
            g_card.phase = Phase::Hidden;
        }
        if (!BuildVisuals(monitor, width)) return;
        g_card.backShown = false;
        g_card.backFx->SetOpacity(0.0f);
        g_card.blurTarget.Reset();
    }
    g_card.kind = kind;
    g_card.value = value;
    g_card.muted = muted;
    RenderChrome();
    if (appearing || kindChanged) RenderFill();
    else if (kind != Kind::Brightness) RenderFill();  // Mute changes the fill's color.
    if (kindChanged && !appearing) g_card.phase = Phase::Shown, g_card.barTo = std::max(0, value) / 100.0;
    AnimateBar(std::max(0, value) / 100.0);
    if (appearing) {
        PlaceWindow(monitor);
        StartCapture(monitor);
        RenderBack();
    } else {
        // Only moves if the kind, the app or the thumbnail changed its place; the glass behind it is another then.
        if (PlaceWindow(monitor) || kindChanged) RenderBack();
    }
    if (g_card.phase != Phase::Shown) {
        if (g_card.phase == Phase::Hidden) {
            g_card.opFrom = g_card.opTo = 0;
            g_card.opMs = 1;
        }
        g_card.phase = Phase::Shown;
        AnimateOpacity(1.0, kInMs);
    }
    g_gfx.dcomp->Commit();
    SetTimerStage(1, holdMs > 0 ? holdMs : g_settings.holdMs);
}

void OnTimer() {
    switch (g_card.timerStage) {
        case 1:  // Hold ended: exit.
            if (g_card.phase != Phase::Shown) break;
            g_card.phase = Phase::Closing;
            AnimateOpacity(0.0, kOutMs);
            g_gfx.dcomp->Commit();
            SetTimerStage(2, g_card.opMs + 20);
            break;
        case 2:  // Exit ended: hide; keep the capture a few seconds for the next step.
            if (g_card.phase != Phase::Closing) break;
            ShowWindow(g_card.hwnd, SW_HIDE);
            g_card.phase = Phase::Hidden;
            g_meter.Report(L"aviso");
            SetTimerStage(3, 5000);
            break;
        case 3:
            if (g_card.phase == Phase::Hidden) StopCapture();
            g_card.timerStage = 0;
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// One app's volume (Ctrl + wheel over its taskbar button). The button's UI
// Automation id is "Appid: <AppUserModelID>"; an audio session belongs to the
// app when its process (or a parent with the same exe: Chrome, Discord) has
// that id: packaged app id, a window's explicit id, or the exe path (also in
// the taskbar's "{known folder}\rest" form).

// ==lv-shared lv-som-app== (tools/shared.py copia shared/lv-som-app.h; editar lá, não aqui)
// lv: de qual botão da barra é este processo? O botão se chama "Appid: <AppUserModelID>"; um som é dele quando o processo que toca (ou um
// pai com o mesmo programa: Chrome, Discord; ou o dono de um ajudante sem janela: TIDALPlayer) tem esse nome: o do pacote, o de uma janela, o caminho do programa (também na forma
// "{pasta conhecida}\\resto") ou o do atalho fixado. Precisa de ComPtr, <vector>, <string>, <shlobj.h>, <propsys.h>, <appmodel.h> e -lshell32.
#include <tlhelp32.h>
struct KnownFolder { std::wstring path, guid; };
const std::vector<KnownFolder>& KnownFolders() {
    static const std::vector<KnownFolder> list = [] {
        static const GUID ids[] = {
            {0x6D809377, 0x6AF0, 0x444B, {0x89, 0x57, 0xA3, 0x77, 0x3F, 0x02, 0x20, 0x0E}},  // ProgramFilesX64
            {0x7C5A40EF, 0xA0FB, 0x4BFC, {0x87, 0x4A, 0xC0, 0xF2, 0xE0, 0xB9, 0xFA, 0x8E}},  // ProgramFilesX86
            {0x1AC14E77, 0x02E7, 0x4E5D, {0xB7, 0x44, 0x2E, 0xB1, 0xAE, 0x51, 0x98, 0xB7}},  // System
            {0xF38BF404, 0x1D43, 0x42F2, {0x93, 0x05, 0x67, 0xDE, 0x0B, 0x28, 0xFC, 0x23}},  // Windows
            {0x5CD7AEE2, 0x2219, 0x4A67, {0xB8, 0x5D, 0x6C, 0x9C, 0xE1, 0x56, 0x60, 0xCB}},  // UserProgramFiles
            {0xF1B32785, 0x6FBA, 0x4FCF, {0x9D, 0x55, 0x7B, 0x8E, 0x7F, 0x15, 0x70, 0x91}},  // LocalAppData
            {0x3EB685DB, 0x65F9, 0x4CF6, {0xA0, 0x3A, 0xE3, 0xEF, 0x65, 0x72, 0x9F, 0x3D}},  // RoamingAppData
        };
        std::vector<KnownFolder> out;
        for (const GUID& id : ids) {
            PWSTR path = nullptr;
            if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &path)) && path) {
                wchar_t guid[64];
                StringFromGUID2(id, guid, ARRAYSIZE(guid));
                out.push_back({path, guid});
            }
            CoTaskMemFree(path);
        }
        return out;
    }();
    return list;
}

bool SameId(const std::wstring& a, const std::wstring& b) { return !a.empty() && _wcsicmp(a.c_str(), b.c_str()) == 0; }

std::wstring ProcessPath(DWORD pid) {
    std::wstring out;
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t path[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(h, 0, path, &n)) out.assign(path, n);
        CloseHandle(h);
    }
    return out;
}

bool ProcessHasId(DWORD pid, const std::wstring& aumid) {
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t id[130];  // APPLICATION_USER_MODEL_ID_MAX_LENGTH
        UINT32 len = ARRAYSIZE(id);
        const bool packaged = GetApplicationUserModelId(h, &len, id) == ERROR_SUCCESS;
        CloseHandle(h);
        if (packaged && SameId(id, aumid)) return true;
    }
    const std::wstring path = ProcessPath(pid);
    if (SameId(path, aumid)) return true;
    for (const auto& kf : KnownFolders()) {
        if (path.size() > kf.path.size() && _wcsnicmp(path.c_str(), kf.path.c_str(), kf.path.size()) == 0 &&
            SameId(kf.guid + path.substr(kf.path.size()), aumid)) {
            return true;
        }
    }
    struct Find { DWORD pid; const std::wstring* aumid; bool found; } find{pid, &aumid, false};
    EnumWindows([](HWND hwnd, LPARAM param) -> BOOL {
        auto& f = *reinterpret_cast<Find*>(param);
        DWORD owner = 0;
        GetWindowThreadProcessId(hwnd, &owner);
        if (owner != f.pid) return TRUE;
        ComPtr<IPropertyStore> store;
        if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) return TRUE;
        static const PROPERTYKEY kAppUserModelId = {
            {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(store->GetValue(kAppUserModelId, &value)) && value.vt == VT_LPWSTR && value.pwszVal &&
            SameId(value.pwszVal, *f.aumid)) {
            f.found = true;
        }
        PropVariantClear(&value);
        return f.found ? FALSE : TRUE;
    }, reinterpret_cast<LPARAM>(&find));
    return find.found;
}

// The program behind a button whose name comes from its shortcut: Opera's window says nothing about itself, and the
// taskbar calls it "OperaSoftware.OperaWebBrowser.…", as its pinned shortcut does.
std::wstring ShortcutTarget(const std::wstring& aumid) {
    ComPtr<IShellItem2> item;
    static const PROPERTYKEY kLinkTarget = {{0xB9B4B3FC, 0x2B51, 0x4A42, {0xB5, 0xD8, 0x32, 0x41, 0x46, 0xAF, 0xCF, 0x25}}, 2};
    PWSTR path = nullptr;
    std::wstring out;
    if (SUCCEEDED(SHCreateItemFromParsingName((L"shell:AppsFolder\\" + aumid).c_str(), nullptr, IID_PPV_ARGS(&item))) &&
        SUCCEEDED(item->GetString(kLinkTarget, &path)) && path && path[1] == L':')
        out = path;
    CoTaskMemFree(path);
    return out;
}

// The shortcut's own program, or the one its launcher keeps in a folder of its own (Discord, Claude: Update.exe or a
// small claude.exe above app-1.2.3\\claude.exe).
bool FromShortcut(const std::wstring& target, const std::wstring& exe) {
    if (target.empty() || exe.empty()) return false;
    if (SameId(target, exe)) return true;
    const size_t dir = target.rfind(L'\\') + 1, name = exe.rfind(L'\\') + 1;
    if (exe.size() <= dir || _wcsnicmp(target.c_str(), exe.c_str(), dir) != 0) return false;
    return SameId(target.substr(dir), exe.substr(name)) || SameId(target.substr(dir), L"Update.exe");
}

// Os processos de agora, com os pais.
struct LvProcesses {
    struct Proc { DWORD parent; std::wstring name; };
    std::vector<std::pair<DWORD, Proc>> list;

    LvProcesses() {
        const HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE) return;
        PROCESSENTRY32W pe{sizeof(pe)};
        for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe))
            list.push_back({pe.th32ProcessID, {pe.th32ParentProcessID, pe.szExeFile}});
        CloseHandle(snap);
    }
    const Proc* Find(DWORD pid) const {
        for (auto& p : list) if (p.first == pid) return &p.second;
        return nullptr;
    }
};

// A helper with a name of its own (TIDAL's sound comes from resources\\...\\TIDALPlayer.exe): it lives under its parent's folder
// and shows no window. A game under Steam's folder has a window, so it is never Steam's; what Windows' own folder holds is not Explorer's.
bool IsHelperOf(DWORD pid, DWORD parent) {
    const std::wstring exe = ProcessPath(pid), owner = ProcessPath(parent);
    const size_t dir = owner.rfind(L'\\') + 1;
    if (exe.empty() || !dir || exe.size() <= dir || _wcsnicmp(exe.c_str(), owner.c_str(), dir) != 0) return false;
    wchar_t windows[MAX_PATH];
    const UINT n = GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
    if (n && n < ARRAYSIZE(windows) && _wcsnicmp(owner.c_str(), windows, n) == 0) return false;
    struct Find { DWORD pid; bool found; } find{pid, false};
    EnumWindows([](HWND hwnd, LPARAM param) -> BOOL {
        auto& f = *reinterpret_cast<Find*>(param);
        DWORD of = 0;
        GetWindowThreadProcessId(hwnd, &of);
        f.found = of == f.pid && IsWindowVisible(hwnd);
        return !f.found;
    }, reinterpret_cast<LPARAM>(&find));
    return !find.found;
}

// `target`: ShortcutTarget(aumid), guardado por quem chama.
bool ProcessOfApp(const LvProcesses& procs, DWORD pid, const std::wstring& aumid, const std::wstring& target) {
    const LvProcesses::Proc* self = procs.Find(pid);
    for (int depth = 0; depth < 4 && pid; depth++) {
        if (ProcessHasId(pid, aumid) || FromShortcut(target, ProcessPath(pid))) return true;
        const LvProcesses::Proc* info = procs.Find(pid);
        const LvProcesses::Proc* parent = info ? procs.Find(info->parent) : nullptr;
        // Only up through the same program (its helper processes), never to its launcher. A WebView2's sound is of the
        // program that shows it.
        const bool web = info && _wcsicmp(info->name.c_str(), L"msedgewebview2.exe") == 0;
        const bool same = parent && self && _wcsicmp(parent->name.c_str(), self->name.c_str()) == 0;
        const bool helper = parent && !web && !same && IsHelperOf(pid, info->parent);
        pid = parent && (web || same || helper) ? info->parent : 0;
        if (web || helper) self = parent;
    }
    return false;
}
// ==/lv-shared lv-som-app==

struct AppAudio {
    std::vector<ComPtr<ISimpleAudioVolume>> volumes;
    std::wstring exe;  // For the icon.
};

AppAudio FindAppAudio(const std::wstring& aumid) {
    AppAudio out;
    const std::wstring target = ShortcutTarget(aumid);
    const LvProcesses procs;
    ComPtr<IMMDeviceEnumerator> enumerator;
    ComPtr<IMMDeviceCollection> devices;
    UINT count = 0;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))) ||
        FAILED(enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &devices)) ||
        FAILED(devices->GetCount(&count))) {
        return out;
    }
    for (UINT d = 0; d < count; d++) {
        ComPtr<IMMDevice> device;
        ComPtr<IAudioSessionManager2> manager;
        ComPtr<IAudioSessionEnumerator> sessions;
        int n = 0;
        if (FAILED(devices->Item(d, &device)) ||
            FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                    reinterpret_cast<void**>(manager.GetAddressOf()))) ||
            FAILED(manager->GetSessionEnumerator(&sessions)) || FAILED(sessions->GetCount(&n))) {
            continue;
        }
        for (int i = 0; i < n; i++) {
            ComPtr<IAudioSessionControl> control;
            ComPtr<IAudioSessionControl2> control2;
            DWORD pid = 0;
            if (FAILED(sessions->GetSession(i, &control)) || FAILED(control.As(&control2)) ||
                control2->IsSystemSoundsSession() == S_OK || FAILED(control2->GetProcessId(&pid)) || !pid) {
                continue;
            }
            ComPtr<ISimpleAudioVolume> volume;
            if (ProcessOfApp(procs, pid, aumid, target) && SUCCEEDED(control.As(&volume))) {
                out.volumes.push_back(volume);
                if (out.exe.empty()) out.exe = ProcessPath(pid);
            }
        }
    }
    if (out.exe.empty()) out.exe = target;  // Silent for now: the icon all the same.
    return out;
}

// An app that has played nothing yet has no volume in Windows. The one asked for is kept and given to it when its sound
// starts: Windows tells when, nothing polls. The card's thread only.
void OnAppSession();
struct OnSession final : IAudioSessionNotification {
    std::atomic<ULONG> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (id != __uuidof(IUnknown) && id != __uuidof(IAudioSessionNotification)) return *out = nullptr, E_NOINTERFACE;
        AddRef();
        *out = this;
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = --refs;
        if (!left) delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE OnSessionCreated(IAudioSessionControl*) override {
        if (HWND h = g_osdWnd) PostMessageW(h, WM_OSD_SESSION, 0, 0);
        return S_OK;
    }
};
struct Waiting {
    struct App {
        std::wstring first;  // The button's id.
        int second;          // The volume.
        int mute = -1;       // 0 or 1: asked with the middle button. -1: as Windows has it.
    };
    std::vector<App> apps;
    std::vector<ComPtr<IAudioSessionManager2>> outputs;
    ComPtr<OnSession> notify;
    void Stop() {
        for (auto& m : outputs) m->UnregisterSessionNotification(notify.Get());
        outputs.clear();
        notify.Reset();
    }
    void Start() {
        if (!outputs.empty()) return;
        ComPtr<IMMDeviceEnumerator> enumerator;
        ComPtr<IMMDeviceCollection> devices;
        UINT count = 0;
        if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))) ||
            FAILED(enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &devices)) || FAILED(devices->GetCount(&count)))
            return;
        notify.Attach(new OnSession);
        for (UINT i = 0; i < count; i++) {
            ComPtr<IMMDevice> device;
            ComPtr<IAudioSessionManager2> manager;
            ComPtr<IAudioSessionEnumerator> sessions;
            int n = 0;
            if (SUCCEEDED(devices->Item(i, &device)) &&
                SUCCEEDED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                           reinterpret_cast<void**>(manager.GetAddressOf()))) &&
                SUCCEEDED(manager->RegisterSessionNotification(notify.Get()))) {
                // Windows only tells who has already asked for the list.
                if (SUCCEEDED(manager->GetSessionEnumerator(&sessions))) sessions->GetCount(&n);
                outputs.push_back(manager);
            }
        }
    }
};
[[clang::no_destroy]] Waiting g_waiting;

void OnAppSession() {
    std::erase_if(g_waiting.apps, [](const auto& app) {
        AppAudio found = FindAppAudio(app.first);
        for (auto& v : found.volumes) {
            if (app.second >= 0) v->SetMasterVolume(app.second / 100.0f, nullptr);
            if (app.mute >= 0) v->SetMute(app.mute, nullptr);
        }
        return !found.volumes.empty();
    });
    if (g_waiting.apps.empty()) g_waiting.Stop();
}

// The app's icon for the card (16 px at the card's scale), drawn by GDI into a
// 32-bit DIB and premultiplied for D2D.
ComPtr<ID2D1Bitmap1> AppIconBitmap(const std::wstring& exe) {
    ComPtr<ID2D1Bitmap1> out;
    const int px = std::max(16, static_cast<int>(16 * g_card.s + 0.5f));
    HICON icon = nullptr;
    if (exe.empty() || FAILED(SHDefExtractIconW(exe.c_str(), 0, 0, &icon, nullptr, MAKELONG(px, px))) || !icon)
        return out;
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), px, -px, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib && bits) {
        HGDIOBJ old = SelectObject(dc, dib);
        DrawIconEx(dc, 0, 0, icon, px, px, 0, nullptr, DI_NORMAL);
        GdiFlush();
        auto* p = static_cast<BYTE*>(bits);
        bool anyAlpha = false;
        for (int i = 0; i < px * px; i++) anyAlpha |= p[i * 4 + 3] != 0;
        for (int i = 0; i < px * px; i++) {
            BYTE* c = p + i * 4;
            if (!anyAlpha) c[3] = 255;  // An old icon without alpha: opaque.
            c[0] = BYTE(c[0] * c[3] / 255), c[1] = BYTE(c[1] * c[3] / 255), c[2] = BYTE(c[2] * c[3] / 255);
        }
        D2D1_BITMAP_PROPERTIES1 props =
            D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        g_gfx.res->CreateBitmap({UINT32(px), UINT32(px)}, bits, px * 4, props, &out);
        SelectObject(dc, old);
    }
    if (dib) DeleteObject(dib);
    DeleteDC(dc);
    DestroyIcon(icon);
    return out;
}

void CardIcon(const std::wstring& exe) {
    if (exe == g_card.appIconPath && g_card.appIconMade == g_lvGfxMade) return;
    g_card.appIconPath = exe;
    g_card.appIcon = AppIconBitmap(exe);
    g_card.appIconMade = g_lvGfxMade;
}

// The app under the point: the taskbar button's "Appid: ..." (walking up from
// the element under the cursor). Cached for a moment: a wheel turn sends
// several notches to the same button.
std::wstring AppIdAt(POINT pt) {
    static ComPtr<IUIAutomation> automation;
    static std::wstring lastId;
    static POINT lastPt{};
    static ULONGLONG lastAt = 0;
    const ULONGLONG now = GetTickCount64();
    if (now - lastAt < 1000 && std::abs(pt.x - lastPt.x) < 4 && std::abs(pt.y - lastPt.y) < 4) {
        lastAt = now;
        return lastId;
    }
    lastId.clear();
    lastPt = pt;
    lastAt = now;
    if (!automation && FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER,
                                               IID_PPV_ARGS(&automation)))) {
        return lastId;
    }
    ComPtr<IUIAutomationElement> element;
    ComPtr<IUIAutomationTreeWalker> walker;
    if (FAILED(automation->ElementFromPoint(pt, &element)) || !element ||
        FAILED(automation->get_RawViewWalker(&walker))) {
        return lastId;
    }
    for (int depth = 0; depth < 6 && element; depth++) {
        BSTR id = nullptr;
        if (SUCCEEDED(element->get_CurrentAutomationId(&id)) && id) {
            std::wstring s(id, SysStringLen(id));
            SysFreeString(id);
            if (s.rfind(L"Appid: ", 0) == 0) {
                s = s.substr(7);
                while (!s.empty() && s.back() == L' ') s.pop_back();
                lastId = s;
                RECT box{};
                g_card.appX = SUCCEEDED(element->get_CurrentBoundingRectangle(&box)) && box.right > box.left ? (box.left + box.right) / 2 : pt.x;
                return lastId;
            }
        }
        ComPtr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(element.Get(), &parent))) break;
        element = parent;
    }
    return lastId;
}

struct AppAudioFound {
    AppAudio found;
    std::wstring id;
    ULONGLONG at = 0;
};
[[clang::no_destroy]] AppAudioFound g_appAudio;  // The card's thread only.

// The app under the point, in g_appAudio, with its icon in the card. Empty: not over an app button.
std::wstring AppUnder(POINT pt) {
    const std::wstring aumid = AppIdAt(pt);
    if (aumid.empty()) return {};
    // The search walks every process, audio session and window: kept for 1.5 s, not once per wheel notch.
    AppAudio& app = g_appAudio.found;
    const ULONGLONG now = GetTickCount64();
    if (aumid != g_appAudio.id || now - g_appAudio.at > 1500) {
        g_appAudio = {FindAppAudio(aumid), aumid, now};
        Wh_Log(L"Avisos: app %s, %d sessões de áudio, exe %s", aumid.c_str(), static_cast<int>(app.volumes.size()),
               app.exe.c_str());
    }
    if (!EnsureGfx()) return {};
    CardIcon(app.exe);
    return aumid;
}

void OnAppVolume(int steps, POINT pt) {
    const std::wstring aumid = AppUnder(pt);
    if (aumid.empty()) return;
    AppAudio& app = g_appAudio.found;
    if (app.volumes.empty()) {
        auto kept = std::find_if(g_waiting.apps.begin(), g_waiting.apps.end(), [&](const auto& a) { return a.first == aumid; });
        if (kept == g_waiting.apps.end()) {
            // Windows keeps the last volume of each app but does not tell it: the last one this mod gave, or 100.
            kept = g_waiting.apps.insert(g_waiting.apps.end(), {aumid, std::clamp(Wh_GetIntValue(aumid.c_str(), 100), 0, 100)});
        }
        if (kept->second < 0) kept->second = std::clamp(Wh_GetIntValue(aumid.c_str(), 100), 0, 100);  // Only muted so far.
        if (steps > 0 && kept->mute == 1) kept->mute = 0;
        const int step = g_settings.volumeStep, value = kept->second;
        kept->second = std::clamp(steps > 0 ? (value / step + steps) * step : ((value + step - 1) / step + steps) * step, 0, 100);
        Wh_SetIntValue(aumid.c_str(), kept->second);
        g_waiting.Start();
        Show(Kind::App, kept->second, kept->mute == 1);
        return;
    }
    float scalar = 0;
    BOOL mute = FALSE;
    app.volumes[0]->GetMasterVolume(&scalar);
    app.volumes[0]->GetMute(&mute);
    const int value = static_cast<int>(std::lround(scalar * 100.0f)), step = g_settings.volumeStep;
    int next = steps > 0 ? (value / step + steps) * step : ((value + step - 1) / step + steps) * step;
    next = std::clamp(next, 0, 100);
    for (auto& v : app.volumes) {
        v->SetMasterVolume(next / 100.0f, nullptr);
        if (steps > 0 && mute) v->SetMute(FALSE, nullptr);
    }
    Wh_SetIntValue(aumid.c_str(), next);
    Show(Kind::App, next, mute && steps <= 0);
}

// Ctrl + middle click: silences the app, and again gives its sound back.
void OnAppMute(POINT pt) {
    const std::wstring aumid = AppUnder(pt);
    if (aumid.empty()) return;
    AppAudio& app = g_appAudio.found;
    if (app.volumes.empty()) {  // Silent so far: it starts muted when it plays.
        auto kept = std::find_if(g_waiting.apps.begin(), g_waiting.apps.end(), [&](const auto& a) { return a.first == aumid; });
        if (kept == g_waiting.apps.end()) kept = g_waiting.apps.insert(g_waiting.apps.end(), {aumid, -1});
        kept->mute = kept->mute != 1;
        g_waiting.Start();
        Show(Kind::App, kept->second >= 0 ? kept->second : std::clamp(Wh_GetIntValue(aumid.c_str(), 100), 0, 100), kept->mute == 1);
        return;
    }
    bool playing = false;
    for (auto& v : app.volumes) {
        BOOL mute = FALSE;
        playing |= SUCCEEDED(v->GetMute(&mute)) && !mute;
    }
    for (auto& v : app.volumes) v->SetMute(playing, nullptr);
    float scalar = 1;
    app.volumes[0]->GetMasterVolume(&scalar);
    Show(Kind::App, static_cast<int>(std::lround(scalar * 100.0f)), playing);
}

// A program working hard with nobody looking at it (WM_OSD_HEAVY).
void OnHeavy(int percent, const std::wstring& path) {
    if (!EnsureGfx()) return;
    CardIcon(path);
    std::wstring name = path.substr(path.rfind(L'\\') + 1);
    if (const size_t dot = name.rfind(L'.'); dot != std::wstring::npos) name.resize(dot);
    if (_wcsicmp(name.c_str(), L"svchost") == 0) name = L"Serviço do Windows";
    if (name.size() > 24) name = name.substr(0, 23) + L"…";
    if (!name.empty()) name[0] = static_cast<wchar_t>(towupper(name[0]));
    g_alertText = name + L": " + std::to_wstring(percent) + L"% do processador";
    Show(Kind::Heavy, 0, false, 6000);
}

void OnVolume(int steps, bool toggleMute) {
    int level = 0;
    bool muted = false;
    if (ChangeVolume(steps, toggleMute, &level, &muted)) Show(Kind::Volume, level, muted);
}

void OnBrightness(int steps) {
    int current = g_brightTarget;
    if (!g_brightOk || current < 0) {
        g_brightPendingSteps += steps;  // The brightness thread reads the monitor, then shows.
        SetEvent(g_brightWake);
        return;
    }
    int next;
    do {
        next = std::clamp(current + steps * g_settings.brightnessStep, 0, 100);
    } while (!g_brightTarget.compare_exchange_weak(current, next));
    SetEvent(g_brightWake);
    Show(Kind::Brightness, next, false);
}

////////////////////////////////////////////////////////////////////////////////
// 1.2: the battery of wireless devices (ideia 53). Windows keeps the level a Bluetooth device reports (hands-free
// profile or GATT battery service: headphones such as Galaxy Buds) in DEVPKEY_Bluetooth_Battery on its device
// nodes. Every 30 s (and right away at start) the level of each connected device is read; one device, several
// nodes: grouped by name. The card shows when a device connects and when it falls below 15% and 5%. Receivers
// with their own software (Logitech G HUB, Razer) do not report it to Windows: nothing for them.

const DEVPROPKEY kBatteryKey = {{0x104EA319, 0x6EE2, 0x4701, {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}}, 2};
const DEVPROPKEY kConnectedKey = {{0x83DA6326, 0x97A6, 0x4088, {0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29}}, 15};
const DEVPROPKEY kNameKey = {{0xB725F130, 0x47EF, 0x101A, {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}}, 10};

struct BatteryDevice {
    std::wstring name;
    int level = -1;
};

std::vector<BatteryDevice> ReadBatteries() {
    std::vector<BatteryDevice> out;
    HDEVINFO set = SetupDiGetClassDevsW(nullptr, nullptr, nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (set == INVALID_HANDLE_VALUE) return out;
    SP_DEVINFO_DATA info{sizeof(info)};
    for (DWORD i = 0; SetupDiEnumDeviceInfo(set, i, &info); i++) {
        DEVPROPTYPE type = 0;
        BYTE level = 0;
        if (!SetupDiGetDevicePropertyW(set, &info, &kBatteryKey, &type, &level, sizeof(level), nullptr, 0) ||
            type != DEVPROP_TYPE_BYTE || level > 100)
            continue;
        DEVPROP_BOOLEAN connected = DEVPROP_TRUE;
        if (SetupDiGetDevicePropertyW(set, &info, &kConnectedKey, &type, reinterpret_cast<BYTE*>(&connected),
                                      sizeof(connected), nullptr, 0) &&
            type == DEVPROP_TYPE_BOOLEAN && connected != DEVPROP_TRUE)
            continue;
        wchar_t name[256] = {};
        if (!SetupDiGetDevicePropertyW(set, &info, &kNameKey, &type, reinterpret_cast<BYTE*>(name), sizeof(name) - 2,
                                       nullptr, 0) ||
            type != DEVPROP_TYPE_STRING)
            wcscpy_s(name, L"?");
        auto it = std::find_if(out.begin(), out.end(), [&](auto& d) { return d.name == name; });
        if (it == out.end()) out.push_back({name, int(level)});
        else it->level = std::min(it->level, int(level));
    }
    SetupDiDestroyDeviceInfoList(set);
    return out;
}

void BatteryThread() {
    LvOnlyOne one;
    if (!one.Wait(L"Local\\lv-glass-osd-battery", g_quit)) return;
    struct Known {
        std::wstring name;
        int level;
        bool seen;
    };
    std::vector<Known> known;
    bool first = true;
    do {
        if (!g_settings.battery) continue;
        auto now = ReadBatteries();
        for (auto& k : known) k.seen = false;
        for (const auto& d : now) {
            auto it = std::find_if(known.begin(), known.end(), [&](auto& k) { return k.name == d.name; });
            int show = -1;
            bool low = false;
            if (it == known.end()) {
                known.push_back({d.name, d.level, true});
                show = first ? (d.level < 15 ? d.level : -1) : d.level;  // At start: only if low.
                low = d.level < 15;
            } else {
                it->seen = true;
                if ((it->level >= 15 && d.level < 15) || (it->level >= 5 && d.level < 5)) show = d.level, low = true;
                it->level = d.level;
            }
            Wh_Log(L"Avisos: bateria %s %d%%", d.name.c_str(), d.level);
            HWND h = g_osdWnd;
            if (show >= 0 && h) PostMessageW(h, WM_OSD_BATTERY, show, low ? 1 : 0);
        }
        std::erase_if(known, [](auto& k) { return !k.seen; });  // Disconnected: shows again on the next connect.
        first = false;
    } while (WaitForSingleObject(g_quit, 30000) == WAIT_TIMEOUT);
}

////////////////////////////////////////////////////////////////////////////////
// 1.3: warnings of the system. Every 30 s: the free space of each fixed disk and the NVIDIA card's temperature
// (NVML, nvml.dll of the driver, loaded only when the GPU warning is on). A disk warns when it falls below
// `diskLow`% free and again below half of that; at start only if already below half (C: at 6% would show at
// every start otherwise). The GPU warns at `gpuHot` °C and again only after cooling 5 °C. With a full-screen
// app in front (a game, a presentation) nothing shows: the disk waits, the GPU keeps its peak and shows
// "chegou a" when the game closes.

struct Nvml {
    HMODULE dll = nullptr;
    void* device = nullptr;
    int (*getTemp)(void*, int, unsigned*) = nullptr;
    int (*shutdown)() = nullptr;
    bool Open() {
        if (dll) return device != nullptr;
        dll = LoadLibraryExW(L"nvml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!dll) return false;
        auto init = reinterpret_cast<int (*)()>(GetProcAddress(dll, "nvmlInit_v2"));
        auto byIndex = reinterpret_cast<int (*)(unsigned, void**)>(GetProcAddress(dll, "nvmlDeviceGetHandleByIndex_v2"));
        getTemp = reinterpret_cast<int (*)(void*, int, unsigned*)>(GetProcAddress(dll, "nvmlDeviceGetTemperature"));
        shutdown = reinterpret_cast<int (*)()>(GetProcAddress(dll, "nvmlShutdown"));
        if (!init || !byIndex || !getTemp || !shutdown || init() != 0) {
            shutdown = nullptr;
            return false;
        }
        if (byIndex(0, &device) != 0) device = nullptr;
        return device != nullptr;
    }
    int Temperature() {  // -1: none.
        unsigned t = 0;
        return device && getTemp(device, 0 /* NVML_TEMPERATURE_GPU */, &t) == 0 ? int(t) : -1;
    }
    void Close() {
        if (shutdown) shutdown();
        if (dll) FreeLibrary(dll);
        *this = Nvml{};
    }
};

// 1.5: who works hard behind the user's back (ideia 90). One question to Windows brings the processor time of every process; each
// program (its processes together) that stays over `heavyCpu` for `heavyMinutes`, never being the one in front, is told once an hour.
struct HeavyWatch {
    struct Process {
        DWORD pid;
        LONGLONG created, used;
    };
    struct Program {
        std::wstring name;
        double percent = 0;   // In this round.
        double sum = 0;       // Of the rounds since `since`.
        int rounds = 0;
        DWORD pid = 0;        // The one that worked the most.
        LONGLONG most = 0;
        ULONGLONG since = 0, told = 0;
    };
    std::vector<Process> before;
    std::vector<Program> programs;
    ULONGLONG at = 0;

    void Round(HWND card, bool busy) {
        using Query_t = LONG(NTAPI*)(int, void*, ULONG, ULONG*);
        static const auto query = reinterpret_cast<Query_t>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQuerySystemInformation"));
        std::vector<BYTE> data(1 << 20);
        ULONG need = 0;
        LONG status = -1;
        for (int i = 0; query && i < 4 && (status = query(5 /* SystemProcessInformation */, data.data(), ULONG(data.size()), &need)) < 0; i++) {
            data.resize(size_t(need) + (256 << 10));
        }
        if (status < 0) return;
        const ULONGLONG now = GetTickCount64();
        const double span = double(now - at) * 10000.0 * std::max<DWORD>(1, GetActiveProcessorCount(ALL_PROCESSOR_GROUPS));
        std::wstring front;
        DWORD frontPid = 0;
        GetWindowThreadProcessId(GetForegroundWindow(), &frontPid);
        for (auto& p : programs) p.percent = 0, p.most = 0;
        std::vector<Process> all;
        for (const BYTE* p = data.data();;) {  // SYSTEM_PROCESS_INFORMATION, 64 bits.
            const DWORD next = *reinterpret_cast<const DWORD*>(p), pid = DWORD(*reinterpret_cast<const ULONG_PTR*>(p + 80));
            const LONGLONG created = *reinterpret_cast<const LONGLONG*>(p + 32);
            const LONGLONG used = *reinterpret_cast<const LONGLONG*>(p + 40) + *reinterpret_cast<const LONGLONG*>(p + 48);
            const auto& image = *reinterpret_cast<const UNICODE_STRING*>(p + 56);
            if (pid > 4 && image.Buffer) {
                const std::wstring name(image.Buffer, image.Length / sizeof(wchar_t));
                if (pid == frontPid) front = name;
                all.push_back({pid, created, used});
                auto old = std::find_if(before.begin(), before.end(), [&](const Process& o) { return o.pid == pid && o.created == created; });
                const LONGLONG spent = at && old != before.end() ? used - old->used : 0;
                if (spent > 0) {
                    auto it = std::find_if(programs.begin(), programs.end(), [&](const Program& g) { return SameId(g.name, name); });
                    if (it == programs.end()) it = programs.insert(programs.end(), Program{name});
                    it->percent += 100.0 * double(spent) / span;
                    if (spent > it->most) it->most = spent, it->pid = pid;
                }
            }
            if (!next) break;
            p += next;
        }
        before = std::move(all);
        at = now;
        for (auto& p : programs) {
            // The conversions are the user's own, with their progress on the screen.
            if (p.percent < g_settings.heavyCpu || SameId(p.name, front) || _wcsicmp(p.name.c_str(), L"lv-convert.exe") == 0) {
                p.since = 0;
                p.sum = p.rounds = 0;
                continue;
            }
            if (!p.since) p.since = now;
            p.sum += p.percent;
            p.rounds++;
            if (now - p.since < g_settings.heavyMinutes * 60000ULL || (p.told && now - p.told < 3600000)) continue;
            if (busy || !card) continue;  // Later, if it is still at it.
            const int percent = static_cast<int>(std::lround(p.sum / p.rounds));
            auto path = std::make_unique<std::wstring>(ProcessPath(p.pid));
            if (path->empty()) *path = p.name;
            Wh_Log(L"Avisos: %s gasta %d%% do processador há %d min", p.name.c_str(), percent, static_cast<int>((now - p.since) / 60000));
            if (PostMessageW(card, WM_OSD_HEAVY, percent, reinterpret_cast<LPARAM>(path.get()))) path.release();
            p.told = now;
            break;  // One card at a time.
        }
        std::erase_if(programs, [&](const Program& p) { return !p.since && (!p.told || now - p.told > 3600000); });
    }
};

void SystemThread() {
    LvOnlyOne one;
    if (!one.Wait(L"Local\\lv-glass-osd-system", g_quit)) return;
    struct DiskStep {
        wchar_t letter;
        int step;  // 0 fine, 1 below diskLow, 2 below half of it.
    };
    std::vector<DiskStep> disks;
    Nvml nvml;
    HeavyWatch heavy;
    bool first = true, gpuArmed = true;
    int gpuPeak = -1;  // Hot while a full-screen app was in front: shown when it leaves.
    do {
        HWND h = g_osdWnd;
        const bool busy = LvFullScreen();
        if (g_settings.diskLow > 0) {
            const DWORD mask = GetLogicalDrives();
            for (int i = 2; i < 26; i++) {  // C: on.
                if (!(mask & (1u << i))) continue;
                const wchar_t root[] = {wchar_t(L'A' + i), L':', L'\\', 0};
                if (GetDriveTypeW(root) != DRIVE_FIXED) continue;
                ULARGE_INTEGER avail{}, total{}, freeBytes{};
                if (!GetDiskFreeSpaceExW(root, &avail, &total, &freeBytes) || !total.QuadPart) continue;
                const double pct = 100.0 * double(freeBytes.QuadPart) / double(total.QuadPart);
                const double half = g_settings.diskLow / 2.0;
                int step = pct < half ? 2 : pct < g_settings.diskLow ? 1 : 0;
                auto it = std::find_if(disks.begin(), disks.end(), [&](auto& d) { return d.letter == root[0]; });
                const int before = it == disks.end() ? (first ? 1 : 0) : it->step;
                if (it == disks.end()) {
                    disks.push_back({root[0], 0});
                    it = disks.end() - 1;
                } else if (step < it->step && pct < (it->step == 2 ? half : double(g_settings.diskLow)) + 1.0) {
                    step = it->step;  // 1 point of margin: a disk around the line does not warn again and again.
                }
                if (step > before) {
                    if (busy || !h) continue;  // Later: the step stays where it was.
                    const int gb = int(std::min<ULONGLONG>(freeBytes.QuadPart >> 30, 0xFFFF));
                    Wh_Log(L"Avisos: disco %c: %.1f%% livre (%d GB)", root[0], pct, gb);
                    PostMessageW(h, WM_OSD_ALERT, 0, (LPARAM(root[0]) << 16) | gb);
                }
                it->step = step;
            }
        }
        if (g_settings.gpuHot > 0 && nvml.Open()) {
            const int t = nvml.Temperature();
            if (first) Wh_Log(L"Avisos: GPU %d C ao ligar (NVML)", t);
            if (t >= g_settings.gpuHot && gpuArmed) {
                if (busy || !h) {
                    gpuPeak = std::max(gpuPeak, t);
                } else {
                    Wh_Log(L"Avisos: GPU a %d C", t);
                    PostMessageW(h, WM_OSD_ALERT, 1, t);
                    gpuArmed = false;
                    gpuPeak = -1;
                }
            } else if (gpuPeak >= 0 && !busy && h) {
                Wh_Log(L"Avisos: GPU chegou a %d C", gpuPeak);
                PostMessageW(h, WM_OSD_ALERT, 2, gpuPeak);
                gpuPeak = -1;
                gpuArmed = t >= 0 && t <= g_settings.gpuHot - 5;
            }
            if (!gpuArmed && t >= 0 && t <= g_settings.gpuHot - 5 && gpuPeak < 0) gpuArmed = true;
        }
        if (g_settings.heavyCpu > 0) heavy.Round(h, busy);
        else heavy = {};
        first = false;
    } while (WaitForSingleObject(g_quit, 30000) == WAIT_TIMEOUT);
    nvml.Close();
}

LRESULT CALLBACK OsdWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (msg) {
            case WM_OSD_KEY:
                if (wParam == VK_VOLUME_MUTE) OnVolume(0, true);
                else OnVolume(wParam == VK_VOLUME_UP ? 1 : -1, false);
                return 0;
            case WM_OSD_WHEEL: {
                int& pending = lParam ? g_card.wheelPendingBright : g_card.wheelPendingVolume;
                pending += static_cast<short>(LOWORD(wParam));
                int notches = pending / WHEEL_DELTA;
                if (!notches) return 0;
                pending -= notches * WHEEL_DELTA;
                if (lParam) OnBrightness(notches);
                else OnVolume(notches, false);
                return 0;
            }
            case WM_OSD_APPWHEEL: {
                g_card.wheelPendingApp += static_cast<short>(LOWORD(wParam));
                const int notches = g_card.wheelPendingApp / WHEEL_DELTA;
                if (!notches) return 0;
                g_card.wheelPendingApp -= notches * WHEEL_DELTA;
                OnAppVolume(notches, {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
                return 0;
            }
            case WM_OSD_APPMUTE:
                OnAppMute({GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
                return 0;
            case WM_OSD_HEAVY: {
                std::unique_ptr<std::wstring> path(reinterpret_cast<std::wstring*>(lParam));
                OnHeavy(static_cast<int>(wParam), *path);
                return 0;
            }
            case WM_OSD_SESSION:
                OnAppSession();
                return 0;
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, g_card.phase != Phase::Hidden)) return 0;
                g_meter.Begin();
                RenderBack();
                g_gfx.dcomp->Commit();
                g_meter.End();
                return 0;
            case WM_OSD_BATTERY:
                Show(Kind::Battery, int(wParam), false, lParam ? 4000 : 2500);
                return 0;
            case WM_OSD_ALERT: {
                wchar_t text[64];
                if (wParam == 0) {
                    swprintf_s(text, L"%c: %d GB livres", wchar_t(lParam >> 16), int(lParam & 0xFFFF));
                } else if (wParam == 1) {
                    swprintf_s(text, L"GPU a %d \u00B0C", int(lParam));
                } else {
                    swprintf_s(text, L"GPU chegou a %d \u00B0C", int(lParam));
                }
                g_alertText = text;
                Show(wParam == 0 ? Kind::Disk : Kind::GpuHot, 0, false, 5000);
                return 0;
            }
            case WM_OSD_BRIGHT:
                // wParam 1: the monitor does not answer yet ("—").
                if (wParam) Show(Kind::Brightness, -1, false);
                else if (g_brightTarget >= 0) Show(Kind::Brightness, g_brightTarget, false);
                return 0;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_NCHITTEST:
                return HTTRANSPARENT;
        }
    } catch (...) {
        LvHandlerFailed(L"Avisos: janela", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void OsdThread() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = OsdWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT |
                                    WS_EX_LAYERED | WS_EX_NOREDIRECTIONBITMAP,
                                kWindowClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
        winrt::uninit_apartment();
        return;
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
    SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
    BOOL noTransitions = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTransitions, sizeof(noTransitions));
    g_card.hwnd = hwnd;
    g_card.timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_osdWnd = hwnd;

    // Event-driven: sleeps until a message, the card's timer or the quit
    // signal. The motion itself runs on the compositor's clock.
    HANDLE waits[2] = {g_quit, g_card.timer};
    for (;;) {
        DWORD r = MsgWaitForMultipleObjectsEx(2, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1) {
            try {
                OnTimer();
            } catch (...) {
                LvHandlerFailed(L"Avisos: tempo", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
            }
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    g_osdWnd = nullptr;
    StopCapture();
    ReleaseVisuals();
    g_card.appIcon.Reset();
    g_card.appIconPath.clear();
    g_appAudio = {};
    g_waiting.Stop();
    g_waiting.apps.clear();
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();  // Without it the removals wait, and the whole graphics device stays alive (P-047).
    // If something still holds the device it stays, on purpose: dying inside FreeLibrary would hang Explorer (P-048).
    ID3D11Device* gpu = g_gfx.d3d.Get();
    if (gpu) gpu->AddRef();
    g_gfx = Gfx{};
    if (gpu && (gpu->AddRef(), gpu->Release()) == 1) gpu->Release();
    DestroyWindow(hwnd);
    CloseHandle(g_card.timer);
    g_card.timer = nullptr;
    UnregisterClassW(kWindowClass, wc.hInstance);
    winrt::uninit_apartment();
}

////////////////////////////////////////////////////////////////////////////////
// Volume keys: a low-level keyboard hook on a thread that does nothing else
// (so typing never waits on the card). The keys are taken from Windows, so
// its own volume flyout does not show; the card's thread changes the volume.

HHOOK g_keyHook = nullptr;

LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && g_settings.volumeKeys) {
        auto* k = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        if (k->vkCode == VK_VOLUME_UP || k->vkCode == VK_VOLUME_DOWN || k->vkCode == VK_VOLUME_MUTE) {
            HWND h = g_osdWnd;
            if (h) {
                if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) PostMessageW(h, WM_OSD_KEY, k->vkCode, 0);
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void KeysThread() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&KeyboardProc), &self);
    g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        DispatchMessageW(&msg);
    }
    if (g_keyHook) UnhookWindowsHookEx(g_keyHook);
    g_keyHook = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Mouse wheel over the taskbar: the hook on the taskbar's XAML input site
// (as the official Taskbar Volume Control does).

bool IsTaskbarWindow(HWND hwnd) {
    wchar_t name[32];
    if (!GetClassNameW(hwnd, name, ARRAYSIZE(name))) return false;
    return _wcsicmp(name, L"Shell_TrayWnd") == 0 || _wcsicmp(name, L"Shell_SecondaryTrayWnd") == 0;
}

WNDPROC InputSiteWindowProc_Original;
LRESULT CALLBACK InputSiteWindowProc_Hook(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    // Ctrl + middle click over an app's button: silences only it. The press and its release never reach the button (a middle click
    // opens another window of the app).
    static bool swallowed = false;
    if (msg == WM_POINTERDOWN && g_settings.appMute && IS_POINTER_THIRDBUTTON_WPARAM(wParam) && GetKeyState(VK_CONTROL) < 0 &&
        GetKeyState(VK_MENU) >= 0 && GetKeyState(VK_SHIFT) >= 0) {
        HWND osd = g_osdWnd;
        if (osd && IsTaskbarWindow(GetAncestor(hwnd, GA_ROOT))) {
            swallowed = true;
            PostMessageW(osd, WM_OSD_APPMUTE, 0, lParam);
            return 0;
        }
    }
    if (msg == WM_POINTERUP && std::exchange(swallowed, false)) return 0;
    // Ctrl + wheel over an app's button: that app's volume (the card's thread
    // finds the app by UI Automation; nothing here waits on it).
    if (msg == WM_POINTERWHEEL && g_settings.taskbarWheel && g_settings.appWheel && GetCapture() == nullptr &&
        GetKeyState(VK_CONTROL) < 0 && GetKeyState(VK_MENU) >= 0 && GetKeyState(VK_SHIFT) >= 0) {
        HWND root = GetAncestor(hwnd, GA_ROOT);
        HWND osd = g_osdWnd;
        if (osd && IsTaskbarWindow(root)) {
            PostMessageW(osd, WM_OSD_APPWHEEL, static_cast<WORD>(GET_WHEEL_DELTA_WPARAM(wParam)),
                         MAKELPARAM(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)));
            return 0;
        }
    }
    if ((msg == WM_POINTERWHEEL || msg == WM_POINTERHWHEEL) && g_settings.taskbarWheel && GetCapture() == nullptr &&
        GetKeyState(VK_CONTROL) >= 0 && GetKeyState(VK_MENU) >= 0) {
        HWND root = GetAncestor(hwnd, GA_ROOT);
        HWND osd = g_osdWnd;
        if (osd && IsTaskbarWindow(root)) {
            // Shift + wheel may arrive as a horizontal wheel.
            const bool shift = GetKeyState(VK_SHIFT) < 0 || GetAsyncKeyState(VK_SHIFT) < 0 || msg == WM_POINTERHWHEEL;
            PostMessageW(osd, WM_OSD_WHEEL, static_cast<WORD>(GET_WHEEL_DELTA_WPARAM(wParam)), shift ? 1 : 0);
            return 0;
        }
    }
    return InputSiteWindowProc_Original(hwnd, msg, wParam, lParam);
}

std::atomic<bool> g_inputSiteHooked{false};
bool g_initialized = false;

void HookInputSite(HWND inputSite) {
    if (g_inputSiteHooked) return;
    HWND bridge = GetParent(inputSite);
    wchar_t name[64];
    if (!bridge || !GetClassNameW(bridge, name, ARRAYSIZE(name)) ||
        _wcsicmp(name, L"Windows.UI.Composition.DesktopWindowContentBridge") != 0) {
        return;
    }
    HWND root = GetParent(bridge);
    if (!root || !IsTaskbarWindow(root)) return;
    if (g_inputSiteHooked.exchange(true)) return;
    auto wndProc = reinterpret_cast<WNDPROC>(GetWindowLongPtrW(inputSite, GWLP_WNDPROC));
    WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook, &InputSiteWindowProc_Original);
    if (g_initialized) Wh_ApplyHookOperations();
    Wh_Log(L"Avisos: roda da barra ligada");
}

void HookExistingTaskbar() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD pid = 0;
    if (!tray || !GetWindowThreadProcessId(tray, &pid) || pid != GetCurrentProcessId()) return;
    HWND bridge = FindWindowExW(tray, nullptr, L"Windows.UI.Composition.DesktopWindowContentBridge", nullptr);
    HWND site = bridge ? FindWindowExW(bridge, nullptr, L"Windows.UI.Input.InputSite.WindowClass", nullptr) : nullptr;
    if (site) HookInputSite(site);
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU,
                                           HINSTANCE, LPVOID, DWORD);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x, int y,
                                    int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param,
                                    DWORD band) {
    HWND hwnd = CreateWindowInBand_Original(exStyle, className, windowName, style, x, y, width, height, parent, menu,
                                            instance, param, band);
    if (hwnd && (reinterpret_cast<ULONG_PTR>(className) & ~static_cast<ULONG_PTR>(0xFFFF)) &&
        _wcsicmp(className, L"Windows.UI.Input.InputSite.WindowClass") == 0) {
        HookInputSite(hwnd);
    }
    return hwnd;
}

////////////////////////////////////////////////////////////////////////////////

BOOL Wh_ModInit() {
    LoadSettings();
    if (HMODULE user32 = LoadLibraryExW(L"user32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        if (auto p = reinterpret_cast<CreateWindowInBand_t>(GetProcAddress(user32, "CreateWindowInBand"))) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);
        }
    }
    g_quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_brightWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_osdThread = LvThread(L"Avisos", [] { OsdThread(); });
    g_brightThread = LvThread(L"Avisos: brilho", [] { BrightnessThread(); });
    g_batteryThread = LvThread(L"Avisos: bateria", [] { BatteryThread(); });
    g_systemThread = LvThread(L"Avisos: sistema", [] { SystemThread(); });
    g_keysThread = LvThread(L"Avisos: teclas", [] { KeysThread(); }, &g_keysThreadId);
    g_initialized = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    HookExistingTaskbar();
}

void Wh_ModUninit() {
    if (g_keysThreadId) PostThreadMessageW(g_keysThreadId, WM_QUIT, 0, 0);
    if (g_quit) SetEvent(g_quit);
    for (HANDLE* t : {&g_keysThread, &g_osdThread, &g_brightThread, &g_batteryThread, &g_systemThread}) {
        if (*t) {
            WaitForSingleObject(*t, 5000);
            CloseHandle(*t);
            *t = nullptr;
        }
    }
    LvGlassJoinAccess();  // The shared glass's access request may still be waiting (shared/lv-vidro.h).
    if (g_quit) CloseHandle(g_quit);
    if (g_brightWake) CloseHandle(g_brightWake);
    g_quit = g_brightWake = nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
