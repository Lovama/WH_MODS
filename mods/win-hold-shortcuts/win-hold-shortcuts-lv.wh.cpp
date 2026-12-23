// ==WindhawkMod==
// @id              win-hold-shortcuts-lv
// @name            Atalhos ao segurar Win (lv)
// @description     Segurar a tecla Windows mostra um cartão de vidro ao vivo com os atalhos do Windows, do Explorador e dos mods; soltando o Win, dá para pesquisar e usar um atalho
// @version         1.0.5
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -luser32 -lole32 -loleaut32 -luuid -lruntimeobject -lwindowsapp
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Atalhos ao segurar Win (lv)

Segure a tecla **Windows** por um instante: aparece um cartão de vidro ao vivo
com os atalhos do Windows, do Explorador e dos mods (lv).

- Ao **soltar** o Win o cartão fica aberto (o Iniciar não abre) e a busca
  recebe o que você digita: o nome, as teclas ou palavras parecidas.
- **Enter** ou um clique usam o atalho; **Esc**, um clique fora ou o Win de
  novo fecham.
- Um atalho com Win (Win+E etc.) apertado normalmente não mostra o cartão.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- holdMs: 1000
  $name: Tempo segurando o Win (ms)
  $name:en: How long to hold Win (ms)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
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
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi.h>
#include <inspectable.h>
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
    int holdMs = 1000;
} g_settings;

void LoadSettings() {
    g_settings.holdMs = std::clamp(Wh_GetIntSetting(L"holdMs"), 300, 3000);
}

constexpr UINT WM_SC_HOLD = WM_APP + 0x601;      // wParam 1: Win went down. 0: cancel.
constexpr UINT WM_SC_RELEASED = WM_APP + 0x602;  // Win came up while the card shows: take focus.
constexpr UINT WM_LV_FRAME = WM_APP + 0x603;     // A new capture frame.
constexpr UINT WM_SC_CLOSE = WM_APP + 0x604;
constexpr wchar_t kWindowClass[] = L"WinHoldShortcutsLv";

std::atomic<HWND> g_osdWnd{nullptr};  // The card's window (the capture code posts frames here).
std::atomic<bool> g_cardOpen{false};
HANDLE g_uiThread = nullptr, g_keysThread = nullptr;
DWORD g_keysThreadId = 0;
HANDLE g_quit = nullptr;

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
[[clang::no_destroy]] LvFrameMeter g_meter;  // O cartão: cada quadro desenhado, até sumir.

// Para a peça lv-vidro (shared/lv-vidro.h).
constexpr wchar_t kLvGlassThread[] = L"Atalhos: acesso";
constexpr wchar_t kLvGlassLog[] = L"Atalhos: a captura falhou";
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
// The shortcuts. "keys" is shown as key caps (split at '+'); the card can
// also press them (Enter or a click) when every part is a real key.

struct Shortcut {
    const wchar_t* group;
    const wchar_t* keys;
    const wchar_t* name;
    const wchar_t* tags;  // Extra words for the search.
};

const Shortcut kShortcuts[] = {
    {L"Windows", L"Win", L"Iniciar", L"menu start"},
    {L"Windows", L"Win+E", L"Explorador de Arquivos", L"pastas arquivos explorer"},
    {L"Windows", L"Win+D", L"Mostrar a área de trabalho", L"desktop minimizar"},
    {L"Windows", L"Win+M", L"Minimizar todas as janelas", L""},
    {L"Windows", L"Win+L", L"Bloquear o PC", L"travar sair"},
    {L"Windows", L"Win+I", L"Configurações", L"settings"},
    {L"Windows", L"Win+S", L"Pesquisar", L"busca search"},
    {L"Windows", L"Win+A", L"Configurações rápidas", L"wifi som bluetooth"},
    {L"Windows", L"Win+N", L"Notificações e calendário", L"central"},
    {L"Windows", L"Win+X", L"Menu do botão Iniciar", L"link rápido"},
    {L"Windows", L"Win+Tab", L"Visão de tarefas", L"áreas de trabalho virtuais"},
    {L"Windows", L"Win+Ctrl+D", L"Nova área de trabalho virtual", L""},
    {L"Windows", L"Win+Ctrl+→", L"Próxima área de trabalho virtual", L"trocar"},
    {L"Windows", L"Win+←", L"Encaixar a janela à esquerda", L"snap dividir"},
    {L"Windows", L"Win+→", L"Encaixar a janela à direita", L"snap dividir"},
    {L"Windows", L"Win+↑", L"Maximizar a janela", L""},
    {L"Windows", L"Win+Shift+→", L"Mover a janela para o outro monitor", L"tela"},
    {L"Windows", L"Win+Z", L"Layouts de encaixe", L"snap"},
    {L"Windows", L"Win+.", L"Emoji e símbolos", L"emoticon"},
    {L"Windows", L"Win+H", L"Ditado por voz", L"falar"},
    {L"Windows", L"Win+P", L"Projetar (segunda tela)", L"monitor"},
    {L"Windows", L"Win+G", L"Game Bar", L"jogo xbox"},
    {L"Windows", L"Win+1…9", L"Abrir o app da barra nessa posição", L"número"},
    {L"Windows", L"Ctrl+Shift+Esc", L"Gerenciador de Tarefas", L"processos"},
    {L"Windows", L"Alt+F4", L"Fechar a janela", L"sair"},
    {L"Windows", L"Win+PrtScn", L"Captura da tela inteira (salva)", L"print screenshot"},
    {L"Explorador", L"Ctrl+N", L"Nova janela", L""},
    {L"Explorador", L"Ctrl+T", L"Nova aba", L""},
    {L"Explorador", L"Ctrl+W", L"Fechar a aba", L""},
    {L"Explorador", L"Ctrl+Shift+N", L"Nova pasta", L"criar"},
    {L"Explorador", L"F2", L"Renomear", L"nome"},
    {L"Explorador", L"Alt+Enter", L"Propriedades", L""},
    {L"Explorador", L"Alt+↑", L"Pasta acima", L"voltar subir"},
    {L"Explorador", L"Alt+←", L"Voltar", L""},
    {L"Explorador", L"Ctrl+L", L"Barra de endereço", L"caminho"},
    {L"Explorador", L"Ctrl+Shift+C", L"Copiar como caminho", L"endereço"},
    {L"Explorador", L"Alt+P", L"Painel de visualização", L"preview"},
    {L"Explorador", L"Ctrl+Z", L"Desfazer (volta uma exclusão ou cópia)", L"voltar"},
    {L"Explorador", L"F5", L"Atualizar", L"recarregar"},
    {L"Mods (lv)", L"Espaço", L"Espiar o arquivo selecionado", L"quick look prévia"},
    {L"Mods (lv)", L"Shift+Clique direito", L"Menu completo (todas as opções)", L"contexto"},
    {L"Mods (lv)", L"Win+V", L"Histórico da Área de transferência", L"copiar colar clipboard"},
    {L"Mods (lv)", L"Win+R", L"Executar", L"run comando"},
    {L"Mods (lv)", L"Alt+Tab", L"Flip 3D das janelas", L"trocar"},
    {L"Mods (lv)", L"Ctrl+Alt+Tab", L"Só as janelas do mesmo app", L"trocar flip 3d"},
    {L"Mods (lv)", L"Alt+F4", L"Desligar de vidro (na área de trabalho)", L"reiniciar suspender bloquear energia"},
    {L"Mods (lv)", L"Ctrl+Shift+T", L"Explorador: reabrir a aba fechada", L"pasta voltar"},
    {L"Mods (lv)", L"Win+Shift+G", L"Magic Pointer: mandar para a IA", L"claude gemini"},
    {L"Mods (lv)", L"Win+Shift+S", L"Barra de captura", L"print recorte gravar desenhar editar"},
    {L"Mods (lv)", L"Win+Alt+N", L"Noite: apagar a tela, volume máximo", L"filme dormir brilho som limite"},
    {L"Mods (lv)", L"Roda na barra", L"Volume", L"som"},
    {L"Mods (lv)", L"Shift+Roda na barra", L"Brilho do monitor (1%)", L"tela luz"},
    {L"Mods (lv)", L"Ctrl+Roda num app", L"Volume só desse app (na barra)", L"som mixer"},
    {L"Mods (lv)", L"Shift+Clique no X", L"Miniatura: fechar todas do app", L"janelas fechar"},
    {L"Mods (lv)", L"2 cliques no X", L"Fechar app travado na hora", L"não está respondendo matar"},
    {L"Mods (lv)", L"Clique no microfone", L"Microfone mudo (na ilha)", L"mic mutar"},
    {L"Mods (lv)", L"Clique no medidor", L"Gerenciador de Tarefas: Desempenho", L"cpu gpu ram"},
    {L"Mods (lv)", L"Ctrl+Alt+F8", L"Explorador: visão GPU", L"overlay"},
    {L"Mods (lv)", L"Segurar Win", L"Este cartão de atalhos", L"ajuda"},
};
constexpr int kShortcutCount = static_cast<int>(sizeof(kShortcuts) / sizeof(kShortcuts[0]));

// Lowercase without accents, for the search.
std::wstring Fold(const std::wstring& text) {
    std::wstring out;
    wchar_t buffer[512];
    int n = FoldStringW(MAP_COMPOSITE, text.c_str(), -1, buffer, 512);
    std::wstring decomposed = n > 0 ? std::wstring(buffer) : text;
    for (wchar_t c : decomposed) {
        if (c >= 0x0300 && c <= 0x036F) continue;  // Combining accents.
        out.push_back(static_cast<wchar_t>(towlower(c)));
    }
    return out;
}

// Virtual keys for a shortcut, or empty if it can't be pressed for the user.
std::vector<WORD> KeysOf(const wchar_t* keys) {
    std::vector<WORD> out;
    std::wstring all = keys;
    size_t start = 0;
    while (start <= all.size()) {
        size_t plus = all.find(L'+', start);
        std::wstring part = all.substr(start, plus == std::wstring::npos ? std::wstring::npos : plus - start);
        start = plus == std::wstring::npos ? all.size() + 1 : plus + 1;
        WORD vk = 0;
        if (part == L"Win") vk = VK_LWIN;
        else if (part == L"Ctrl") vk = VK_CONTROL;
        else if (part == L"Shift") vk = VK_SHIFT;
        else if (part == L"Alt") vk = VK_MENU;
        else if (part == L"Esc") vk = VK_ESCAPE;
        else if (part == L"Tab") vk = VK_TAB;
        else if (part == L"Enter") vk = VK_RETURN;
        else if (part == L"Espaço") vk = VK_SPACE;
        else if (part == L"PrtScn") vk = VK_SNAPSHOT;
        else if (part == L"←") vk = VK_LEFT;
        else if (part == L"→") vk = VK_RIGHT;
        else if (part == L"↑") vk = VK_UP;
        else if (part == L"↓") vk = VK_DOWN;
        else if (part == L".") vk = VK_OEM_PERIOD;
        else if (part.size() >= 2 && part[0] == L'F' && iswdigit(part[1])) vk = static_cast<WORD>(VK_F1 + _wtoi(part.c_str() + 1) - 1);
        else if (part.size() == 1 && (iswalnum(part[0]))) vk = static_cast<WORD>(towupper(part[0]));
        if (!vk) return {};
        out.push_back(vk);
    }
    // "Win" alone opens Start; Alt+Tab and Alt+F4 would act on the card itself.
    if (out.size() < 2 || (out[0] == VK_MENU && (out[1] == VK_TAB || out[1] == VK_F4))) return {};
    if (out.size() == 3 && out[0] == VK_CONTROL && out[1] == VK_MENU && out[2] == VK_TAB) return {};  // Flip 3D too.
    return out;
}

void PressKeys(const std::vector<WORD>& keys) {
    std::vector<INPUT> inputs;
    for (WORD vk : keys) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = vk;
        if (vk == VK_LEFT || vk == VK_RIGHT || vk == VK_UP || vk == VK_DOWN || vk == VK_LWIN) in.ki.dwFlags = KEYEVENTF_EXTENDEDKEY;
        inputs.push_back(in);
    }
    for (auto it = keys.rbegin(); it != keys.rend(); ++it) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = *it;
        in.ki.dwFlags = KEYEVENTF_KEYUP;
        if (*it == VK_LEFT || *it == VK_RIGHT || *it == VK_UP || *it == VK_DOWN || *it == VK_LWIN) in.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
        inputs.push_back(in);
    }
    SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
}

////////////////////////////////////////////////////////////////////////////////
// The card: search field on top, the shortcuts below in three columns.

enum class Phase { Hidden, Shown, Closing };
constexpr double kInMs = 180.0, kOutMs = 150.0, kGlassMs = 160.0;
constexpr float kCardW = 900.0f, kMargin = 32.0f, kPad = 20.0f, kHeader = 56.0f, kRow = 28.0f, kGroupRow = 30.0f;
constexpr int kRowsPerColumn = 22;  // 1.0.2: 62 linhas (eram 56) em 3 colunas.

struct Line {
    int shortcut = -1;      // -1: a group title.
    const wchar_t* group = nullptr;
    D2D1_RECT_F rect{};
};

struct Card {
    HWND hwnd = nullptr;
    float s = 1.0f;
    int w = 0, h = 0;
    D2D1_RECT_F card{};
    HMONITOR monitor = nullptr;
    Phase phase = Phase::Hidden;
    bool focused = false, backShown = false;
    std::wstring query;
    std::vector<Line> lines;
    std::vector<int> order;  // Visible shortcuts, in order (for the arrows).
    int selected = 0, hover = -1;
    double opFrom = 0, opTo = 0, opMs = 1;
    LARGE_INTEGER opStart{};
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, content;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx;
    ComPtr<IDCompositionScaleTransform> scale;
    ComPtr<IDCompositionRectangleClip> backClip;
    ComPtr<IDCompositionSurface> backSurface, contentSurface;
    ComPtr<ID2D1Bitmap1> blurTarget;
    ComPtr<IDWriteTextFormat> text, textBold, key, search;
    HANDLE holdTimer = nullptr;   // Win held long enough.
    HANDLE closeTimer = nullptr;  // The exit ended: hide.
};
[[clang::no_destroy]] Card g_card;

void SetWaitable(HANDLE timer, double ms) {
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(std::max(ms, 1.0) * 10000.0);
    SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
}

bool Glass() { return g_borderless == 2 && g_gfx.blur; }

// Builds the visible list for the current search.
void Layout() {
    const float s = g_card.s;
    g_card.lines.clear();
    g_card.order.clear();
    const std::wstring q = Fold(g_card.query);
    const float colW = (g_card.card.right - g_card.card.left - 2 * kPad * s) / 3;
    const float top = g_card.card.top + kHeader * s + 8 * s;
    int column = 0, row = 0;
    float y = top;
    const wchar_t* lastGroup = nullptr;
    auto place = [&](float height) {
        if (row >= kRowsPerColumn || y + height > g_card.card.bottom - kPad * s) {
            column++;
            row = 0;
            y = top;
        }
        float x = g_card.card.left + kPad * s + column * colW;
        D2D1_RECT_F r = {x, y, x + colW - 12 * s, y + height};
        y += height;
        row++;
        return r;
    };
    for (int i = 0; i < kShortcutCount && column < 3; i++) {
        const Shortcut& sc = kShortcuts[i];
        if (!q.empty()) {
            std::wstring hay = Fold(std::wstring(sc.name) + L" " + sc.keys + L" " + sc.tags + L" " + sc.group);
            if (hay.find(q) == std::wstring::npos) continue;
        }
        if (sc.group != lastGroup) {
            if (row >= kRowsPerColumn - 1) {  // No title alone at a column's end.
                column++;
                row = 0;
                y = top;
            }
            if (column >= 3) break;
            Line title;
            title.group = sc.group;
            title.rect = place(kGroupRow * s);
            g_card.lines.push_back(title);
            lastGroup = sc.group;
        }
        if (column >= 3) break;
        Line line;
        line.shortcut = i;
        line.rect = place(kRow * s);
        if (column >= 3) break;
        g_card.lines.push_back(line);
        g_card.order.push_back(i);
    }
    g_card.selected = std::clamp(g_card.selected, 0, std::max(0, static_cast<int>(g_card.order.size()) - 1));
}

void DrawKeys(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush, const wchar_t* keys, float right, float cy) {
    // Right-aligned key caps.
    const float s = g_card.s, h = 20 * s;
    std::vector<std::wstring> parts;
    std::wstring all = keys;
    size_t start = 0;
    while (true) {
        size_t plus = all.find(L'+', start);
        parts.push_back(all.substr(start, plus == std::wstring::npos ? std::wstring::npos : plus - start));
        if (plus == std::wstring::npos) break;
        start = plus + 1;
    }
    float x = right;
    for (auto it = parts.rbegin(); it != parts.rend(); ++it) {
        ComPtr<IDWriteTextLayout> layout;
        g_gfx.dwrite->CreateTextLayout(it->c_str(), static_cast<UINT32>(it->size()), g_card.key.Get(), 400 * s, h,
                                       &layout);
        if (!layout) continue;
        DWRITE_TEXT_METRICS m{};
        layout->GetMetrics(&m);
        const float w = std::max(h, m.width + 12 * s);
        D2D1_RECT_F cap = {x - w, cy - h / 2, x, cy + h / 2};
        brush->SetColor(Rgba(0xFFFFFF, 0.10f));
        dc->FillRoundedRectangle({cap, 4 * s, 4 * s}, brush);
        brush->SetColor(Rgba(0xFFFFFF, 0.16f));
        dc->DrawRoundedRectangle({{cap.left + 0.5f, cap.top + 0.5f, cap.right - 0.5f, cap.bottom - 0.5f}, 4 * s, 4 * s},
                                 brush, 1.0f);
        brush->SetColor(Rgba(0xFFFFFF, 0.92f));
        dc->DrawTextLayout({cap.left + (w - m.width) / 2, cap.top + (h - m.height) / 2}, layout.Get(), brush);
        x -= w + 4 * s;
    }
}

void RenderContent() {
    auto& dc = g_gfx.res;
    const float s = g_card.s, radius = 8 * s;
    const auto& c = g_card.card;
    D2D1_ROUNDED_RECT shape = {c, radius, radius};
    auto shapeBmp = TargetBitmap(g_card.w, g_card.h), bmp = TargetBitmap(g_card.w, g_card.h);
    if (!shapeBmp || !bmp) return;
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

    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    if (outside && g_gfx.shadowWide && g_gfx.shadowNear) {
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), outside.Get()), nullptr);
        g_gfx.shadowWide->SetInput(0, shapeBmp.Get());
        g_gfx.shadowWide->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 12.0f * s);
        g_gfx.shadowWide->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.50f));
        dc->DrawImage(g_gfx.shadowWide.Get(), D2D1::Point2F(0, 8 * s));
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
    brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{c.left + 0.5f, c.top + 0.5f, c.right - 0.5f, c.bottom - 0.5f}, radius, radius},
                             brush.Get(), 1.0f);
    brush->SetColor(Rgba(0xFFFFFF, 0.10f));
    dc->DrawRoundedRectangle({{c.left + 1.5f, c.top + 1.5f, c.right - 1.5f, c.bottom - 1.5f}, radius - 1, radius - 1},
                             brush.Get(), 1.0f);

    // Search field.
    D2D1_RECT_F field = {c.left + kPad * s, c.top + 14 * s, c.right - kPad * s, c.top + 46 * s};
    brush->SetColor(Rgba(0xFFFFFF, 0.07f));
    dc->FillRoundedRectangle({field, 6 * s, 6 * s}, brush.Get());
    brush->SetColor(g_card.focused ? Rgba(g_glass.accent, 0.9f) : Rgba(0xFFFFFF, 0.12f));
    dc->DrawRoundedRectangle({{field.left + 0.5f, field.top + 0.5f, field.right - 0.5f, field.bottom - 0.5f}, 6 * s,
                              6 * s},
                             brush.Get(), 1.0f);
    const wchar_t* searchIcon = L"\xE721";
    brush->SetColor(Rgba(0xFFFFFF, 0.6f));
    dc->DrawText(searchIcon, 1, g_card.search.Get(), {field.left + 10 * s, field.top, field.left + 30 * s, field.bottom},
                 brush.Get());
    D2D1_RECT_F textRect = {field.left + 36 * s, field.top, field.right - 10 * s, field.bottom};
    if (g_card.query.empty()) {
        const wchar_t* hint = g_card.focused ? L"Pesquisar atalhos (Esc fecha)" : L"Solte o Win para pesquisar";
        brush->SetColor(Rgba(0xFFFFFF, 0.45f));
        dc->DrawText(hint, static_cast<UINT32>(wcslen(hint)), g_card.text.Get(), textRect, brush.Get());
    } else {
        brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        dc->DrawText(g_card.query.c_str(), static_cast<UINT32>(g_card.query.size()), g_card.text.Get(), textRect,
                     brush.Get());
    }
    if (g_card.focused) {
        // Caret after the text (steady, no blinking).
        ComPtr<IDWriteTextLayout> layout;
        g_gfx.dwrite->CreateTextLayout(g_card.query.c_str(), static_cast<UINT32>(g_card.query.size()),
                                       g_card.text.Get(), textRect.right - textRect.left, textRect.bottom - textRect.top,
                                       &layout);
        float caretX = textRect.left;
        if (layout && !g_card.query.empty()) {
            DWRITE_TEXT_METRICS m{};
            layout->GetMetrics(&m);
            caretX += m.widthIncludingTrailingWhitespace;
        }
        brush->SetColor(Rgba(g_glass.accent));
        dc->FillRectangle({caretX + 1, field.top + 9 * s, caretX + 1 + std::max(1.0f, s), field.bottom - 9 * s},
                          brush.Get());
    }

    // The list.
    const int selectedShortcut = g_card.order.empty() ? -1 : g_card.order[g_card.selected];
    for (size_t i = 0; i < g_card.lines.size(); i++) {
        const Line& line = g_card.lines[i];
        const auto& r = line.rect;
        if (line.shortcut < 0) {
            brush->SetColor(Rgba(g_glass.accent));
            dc->DrawText(line.group, static_cast<UINT32>(wcslen(line.group)), g_card.textBold.Get(),
                         {r.left + 8 * s, r.top + 6 * s, r.right, r.bottom}, brush.Get());
            continue;
        }
        const Shortcut& sc = kShortcuts[line.shortcut];
        const bool hot = static_cast<int>(i) == g_card.hover, sel = g_card.focused && line.shortcut == selectedShortcut;
        if (hot || sel) {
            brush->SetColor(Rgba(0xFFFFFF, sel ? 0.10f : 0.06f));
            dc->FillRoundedRectangle({{r.left, r.top + 1 * s, r.right, r.bottom - 1 * s}, 4 * s, 4 * s}, brush.Get());
        }
        brush->SetColor(Rgba(0xFFFFFF, 0.90f));
        dc->DrawText(sc.name, static_cast<UINT32>(wcslen(sc.name)), g_card.text.Get(),
                     {r.left + 8 * s, r.top, r.right - 120 * s, r.bottom}, brush.Get());
        DrawKeys(dc.Get(), brush.Get(), sc.keys, r.right - 6 * s, (r.top + r.bottom) / 2);
    }
    if (g_card.order.empty()) {
        const wchar_t* none = L"Nenhum atalho com esse nome";
        brush->SetColor(Rgba(0xFFFFFF, 0.5f));
        dc->DrawText(none, static_cast<UINT32>(wcslen(none)), g_card.text.Get(),
                     {c.left + kPad * s + 8 * s, c.top + kHeader * s + 12 * s, c.right, c.top + kHeader * s + 40 * s},
                     brush.Get());
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_card.contentSurface.Get(), bmp.Get());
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
    fresh.holdTimer = g_card.holdTimer;
    fresh.closeTimer = g_card.closeTimer;
    g_card = std::move(fresh);
}

bool BuildVisuals(HMONITOR monitor) {
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
    if (getDpi) getDpi(monitor, 0, &dpiX, &dpiY);
    const float s = dpiX / 96.0f;
    ReleaseVisuals();
    g_card.s = s;
    g_card.monitor = monitor;
    const float m = kMargin * s, cw = std::round(kCardW * s);
    const float ch = std::round((kHeader + 8 + kRowsPerColumn * kRow + 2 * kGroupRow + kPad) * s);
    g_card.w = static_cast<int>(cw + 2 * m);
    g_card.h = static_cast<int>(ch + 2 * m);
    g_card.card = {m, m, m + cw, m + ch};
    auto& dcomp = g_gfx.dcomp;
    if (FAILED(dcomp->CreateTargetForHwnd(g_card.hwnd, TRUE, &g_card.target)) ||
        FAILED(dcomp->CreateVisual(&g_card.root)) || FAILED(dcomp->CreateVisual(&g_card.back)) ||
        FAILED(dcomp->CreateVisual(&g_card.content)) || FAILED(dcomp->CreateEffectGroup(&g_card.rootFx)) ||
        FAILED(dcomp->CreateEffectGroup(&g_card.backFx)) || FAILED(dcomp->CreateScaleTransform(&g_card.scale)) ||
        FAILED(dcomp->CreateRectangleClip(&g_card.backClip)) ||
        FAILED(dcomp->CreateSurface(g_card.w, g_card.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                    &g_card.contentSurface)) ||
        FAILED(dcomp->CreateSurface(static_cast<UINT>(cw), static_cast<UINT>(ch), DXGI_FORMAT_B8G8R8A8_UNORM,
                                    DXGI_ALPHA_MODE_PREMULTIPLIED, &g_card.backSurface))) {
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
        DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        ComPtr<IDWriteInlineObject> ellipsis;
        g_gfx.dwrite->CreateEllipsisTrimmingSign(out.Get(), &ellipsis);
        out->SetTrimming(&trim, ellipsis.Get());
        return true;
    };
    if (!make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_card.text) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_card.textBold) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_card.key) ||
        !make(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 14.0f * s, DWRITE_TEXT_ALIGNMENT_CENTER,
              g_card.search)) {
        ReleaseVisuals();
        return false;
    }
    g_card.textBold->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    const float radius = 8 * s;
    auto* clip = g_card.backClip.Get();
    clip->SetLeft(0.0f);
    clip->SetTop(0.0f);
    clip->SetRight(cw);
    clip->SetBottom(ch);
    clip->SetTopLeftRadiusX(radius);
    clip->SetTopLeftRadiusY(radius);
    clip->SetTopRightRadiusX(radius);
    clip->SetTopRightRadiusY(radius);
    clip->SetBottomLeftRadiusX(radius);
    clip->SetBottomLeftRadiusY(radius);
    clip->SetBottomRightRadiusX(radius);
    clip->SetBottomRightRadiusY(radius);
    g_card.back->SetOffsetX(g_card.card.left);
    g_card.back->SetOffsetY(g_card.card.top);
    g_card.back->SetContent(g_card.backSurface.Get());
    g_card.back->SetClip(clip);
    g_card.backFx->SetOpacity(0.0f);
    g_card.back->SetEffect(g_card.backFx.Get());
    g_card.content->SetContent(g_card.contentSurface.Get());
    g_card.scale->SetCenterX((g_card.card.left + g_card.card.right) / 2);
    g_card.scale->SetCenterY((g_card.card.top + g_card.card.bottom) / 2);
    g_card.rootFx->SetOpacity(0.0f);
    g_card.root->SetEffect(g_card.rootFx.Get());
    g_card.root->SetTransform(g_card.scale.Get());
    g_card.root->AddVisual(g_card.back.Get(), FALSE, nullptr);
    g_card.root->AddVisual(g_card.content.Get(), TRUE, g_card.back.Get());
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
    if (auto a = Ease(0.97 + 0.03 * from, 0.97 + 0.03 * to, g_card.opMs)) {
        g_card.scale->SetScaleX(a.Get());
        g_card.scale->SetScaleY(a.Get());
    }
}

void Redraw() {
    if (g_card.phase == Phase::Hidden) return;
    RenderContent();
    g_gfx.dcomp->Commit();
}

void Open() {
    if (g_card.phase == Phase::Shown || !EnsureGfx()) return;
    if (LvGfxNew()) ReleaseVisuals();  // The driver was updated or reset: made on the old device, dead.
    RequestBorderless();
    POINT pt{};
    GetCursorPos(&pt);
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    if (g_card.phase == Phase::Hidden) {
        RefreshTheme();
        if (!BuildVisuals(monitor)) return;
        g_card.query.clear();
        g_card.selected = 0;
        g_card.hover = -1;
        g_card.focused = false;
        Layout();
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(monitor, &mi);
        const RECT& wa = mi.rcWork;
        const int x = (wa.left + wa.right) / 2 - g_card.w / 2, y = (wa.top + wa.bottom) / 2 - g_card.h / 2;
        SetWindowPos(g_card.hwnd, HWND_TOPMOST, x, y, g_card.w, g_card.h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        StartCapture(monitor);
        g_card.opFrom = g_card.opTo = 0;
        g_card.opMs = 1;
    }
    g_card.phase = Phase::Shown;
    g_cardOpen = true;
    RenderContent();
    RenderBack();
    AnimateOpacity(1.0, kInMs);
    g_gfx.dcomp->Commit();
}

void Close() {
    if (g_card.phase != Phase::Shown) return;
    g_card.phase = Phase::Closing;
    g_cardOpen = false;
    g_card.focused = false;
    AnimateOpacity(0.0, kOutMs);
    g_gfx.dcomp->Commit();
    SetWaitable(g_card.closeTimer, g_card.opMs + 20);
}

void Run(int shortcut) {
    std::vector<WORD> keys = KeysOf(kShortcuts[shortcut].keys);
    Close();
    if (keys.empty()) return;
    // The card gives the focus back first, then the keys go to that window.
    HWND next = GetWindow(g_card.hwnd, GW_HWNDNEXT);
    while (next && (!IsWindowVisible(next) || (GetWindowLongPtrW(next, GWL_EXSTYLE) & WS_EX_TOOLWINDOW))) {
        next = GetWindow(next, GW_HWNDNEXT);
    }
    if (next) SetForegroundWindow(next);
    PressKeys(keys);
}

int HitLine(POINT pt) {
    for (size_t i = 0; i < g_card.lines.size(); i++) {
        const auto& r = g_card.lines[i].rect;
        if (g_card.lines[i].shortcut >= 0 && pt.x >= r.left && pt.x < r.right && pt.y >= r.top && pt.y < r.bottom) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

LRESULT CALLBACK CardWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (msg) {
            case WM_SC_HOLD:
                if (wParam) SetWaitable(g_card.holdTimer, g_settings.holdMs);
                else CancelWaitableTimer(g_card.holdTimer);
                return 0;
            case WM_SC_RELEASED:
                if (g_card.phase == Phase::Shown) {
                    SetForegroundWindow(hwnd);
                    SetFocus(hwnd);
                    g_card.focused = GetForegroundWindow() == hwnd;
                    Redraw();
                }
                return 0;
            case WM_SC_CLOSE:
                Close();
                return 0;
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, g_card.phase != Phase::Hidden)) return 0;
                g_meter.Begin();
                RenderBack();
                g_gfx.dcomp->Commit();
                g_meter.End();
                return 0;
            case WM_ACTIVATE:
                if (LOWORD(wParam) == WA_INACTIVE && g_card.focused) Close();
                return 0;
            case WM_CHAR:
                if (g_card.phase != Phase::Shown) return 0;
                if (wParam == VK_BACK) {
                    if (!g_card.query.empty()) g_card.query.pop_back();
                } else if (wParam >= 32 && wParam != 127) {
                    if (g_card.query.size() < 40) g_card.query.push_back(static_cast<wchar_t>(wParam));
                } else {
                    return 0;
                }
                g_card.selected = 0;
                g_card.hover = -1;
                Layout();
                Redraw();
                return 0;
            case WM_KEYDOWN:
                if (g_card.phase != Phase::Shown) return 0;
                if (wParam == VK_ESCAPE) {
                    Close();
                } else if (wParam == VK_RETURN) {
                    if (!g_card.order.empty()) Run(g_card.order[g_card.selected]);
                } else if (wParam == VK_DOWN || wParam == VK_UP) {
                    const int n = static_cast<int>(g_card.order.size());
                    if (n) g_card.selected = (g_card.selected + (wParam == VK_DOWN ? 1 : n - 1)) % n;
                    Redraw();
                }
                return 0;
            case WM_MOUSEMOVE: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hit = HitLine(pt);
                if (hit != g_card.hover) {
                    g_card.hover = hit;  // Instant: drawn in this same frame.
                    Redraw();
                }
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                return 0;
            }
            case WM_MOUSELEAVE:
                if (g_card.hover != -1) {
                    g_card.hover = -1;
                    Redraw();
                }
                return 0;
            case WM_LBUTTONUP: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hit = HitLine(pt);
                if (hit >= 0) Run(g_card.lines[hit].shortcut);
                return 0;
            }
            case WM_NCHITTEST: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &pt);
                const auto& c = g_card.card;
                return (g_card.phase == Phase::Shown && pt.x >= c.left && pt.x < c.right && pt.y >= c.top &&
                        pt.y < c.bottom)
                           ? HTCLIENT
                           : HTTRANSPARENT;
            }
            case WM_MOUSEACTIVATE:
                return MA_ACTIVATE;
        }
    } catch (...) {
        LvHandlerFailed(L"Atalhos: janela", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void OnHoldTimer() {
    // Still held, and no other key since: the card.
    if ((GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0)) Open();
}

void OnCloseTimer() {
    if (g_card.phase != Phase::Closing) return;
    ShowWindow(g_card.hwnd, SW_HIDE);
    g_card.phase = Phase::Hidden;
    g_meter.Report(L"cartão");
    StopCapture();
}

void UiThread() {
    LvOnlyOne one;
    if (!one.Wait(L"Local\\lv-win-hold-shortcuts", g_quit)) return;
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = CardWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOREDIRECTIONBITMAP, kWindowClass,
                                L"Atalhos", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
        winrt::uninit_apartment();
        return;
    }
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
    SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
    BOOL noTransitions = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTransitions, sizeof(noTransitions));
    g_card.hwnd = hwnd;
    g_card.holdTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_card.closeTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_osdWnd = hwnd;
    HANDLE waits[3] = {g_quit, g_card.holdTimer, g_card.closeTimer};
    for (;;) {
        DWORD r = MsgWaitForMultipleObjectsEx(3, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        try {
            if (r == WAIT_OBJECT_0 + 1) OnHoldTimer();
            if (r == WAIT_OBJECT_0 + 2) OnCloseTimer();
        } catch (...) {
            LvHandlerFailed(L"Atalhos: tempo", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    g_osdWnd = nullptr;
    g_cardOpen = false;
    StopCapture();
    ReleaseVisuals();
    // Without the Commit the removals wait in the compositor, and the whole graphics device stays alive (P-047). If something
    // still holds the device it stays, on purpose: dying inside FreeLibrary would hang Explorer (P-048).
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();
    ID3D11Device* gpu = g_gfx.d3d.Get();
    if (gpu) gpu->AddRef();
    g_gfx = Gfx{};
    if (gpu && (gpu->AddRef(), gpu->Release()) == 1) gpu->Release();
    DestroyWindow(hwnd);
    CloseHandle(g_card.holdTimer);
    CloseHandle(g_card.closeTimer);
    UnregisterClassW(kWindowClass, wc.hInstance);
    winrt::uninit_apartment();
}

////////////////////////////////////////////////////////////////////////////////
// The Win key: a low-level keyboard hook on a thread of its own.
// - Win down: the card's thread starts the hold timer.
// - Any other key while Win is down: a normal Win shortcut; no card.
// - Win up with the card showing: Windows must not open Start. The release is
//   taken, an unused key (vk E8) is tapped and the release sent again: Start
//   only opens when Win goes up with nothing pressed in between.

HHOOK g_keyHook = nullptr;
bool g_winDown = false, g_combo = false, g_takeNextUp = false;
DWORD g_winTime = 0;  // The last Win down (KBDLLHOOKSTRUCT::time).

void ReleaseWinQuietly(DWORD vk) {
    INPUT in[3]{};
    in[0].type = in[1].type = in[2].type = INPUT_KEYBOARD;
    in[0].ki.wVk = 0xE8;
    in[1].ki.wVk = 0xE8;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    in[2].ki.wVk = static_cast<WORD>(vk);
    in[2].ki.dwFlags = KEYEVENTF_KEYUP | KEYEVENTF_EXTENDEDKEY;
    SendInput(3, in, sizeof(INPUT));
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        auto* k = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        HWND card = g_osdWnd;
        const bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
        if (card && !(k->flags & LLKHF_INJECTED)) {
            if (k->vkCode == VK_LWIN || k->vkCode == VK_RWIN) {
                if (down) {
                    // A held key repeats at least once a second. After a longer silence this is a new press: the
                    // release never came here (Win+L: the lock screen took it), and the card would never open again.
                    const bool repeat = g_winDown && k->time - g_winTime < 1500;
                    g_winTime = k->time;
                    if (!repeat) {
                        g_winDown = true;
                        g_combo = g_takeNextUp = false;
                        if (g_cardOpen) {
                            // Win again with the card open: close it, no Start.
                            PostMessageW(card, WM_SC_CLOSE, 0, 0);
                            g_takeNextUp = true;
                            g_combo = true;
                        } else {
                            PostMessageW(card, WM_SC_HOLD, 1, 0);
                        }
                    }
                } else {
                    g_winDown = false;
                    PostMessageW(card, WM_SC_HOLD, 0, 0);
                    if (g_takeNextUp || (g_cardOpen && !g_combo)) {
                        const bool focus = !g_takeNextUp;
                        g_takeNextUp = false;
                        ReleaseWinQuietly(k->vkCode);
                        if (focus) PostMessageW(card, WM_SC_RELEASED, 0, 0);
                        return 1;
                    }
                }
            } else if (down && g_winDown && k->vkCode != 0xE8) {
                // A Win shortcut: no card.
                if (!g_combo) {
                    g_combo = true;
                    PostMessageW(card, WM_SC_HOLD, 0, 0);
                    if (g_cardOpen) PostMessageW(card, WM_SC_CLOSE, 0, 0);
                }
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
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) DispatchMessageW(&msg);
    if (g_keyHook) UnhookWindowsHookEx(g_keyHook);
    g_keyHook = nullptr;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_uiThread = LvThread(L"Atalhos", [] { UiThread(); });
    g_keysThread = LvThread(L"Atalhos: teclas", [] { KeysThread(); }, &g_keysThreadId);
    return TRUE;
}

void Wh_ModUninit() {
    if (g_keysThreadId) PostThreadMessageW(g_keysThreadId, WM_QUIT, 0, 0);
    if (g_quit) SetEvent(g_quit);
    for (HANDLE* t : {&g_keysThread, &g_uiThread}) {
        if (*t) {
            WaitForSingleObject(*t, 5000);
            CloseHandle(*t);
            *t = nullptr;
        }
    }
    LvGlassJoinAccess();  // The shared glass's access request may still be waiting (shared/lv-vidro.h).
    if (g_quit) CloseHandle(g_quit);
    g_quit = nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
