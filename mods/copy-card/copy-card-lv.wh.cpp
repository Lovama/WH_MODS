// ==WindhawkMod==
// @id              copy-card-lv
// @name            Cartão de cópia (lv)
// @description     As cópias e movimentações do Explorador aparecem num cartão de vidro ao vivo (velocidade, tempo que falta, pausar e cancelar) no lugar da janela do Windows, que continua fazendo o trabalho; depois de apagar, mover ou renomear, um aviso de desfazer
// @version         1.4.3
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -luser32 -lole32 -loleaut32 -luuid -lruntimeobject -lwindowsapp -lshell32 -lcomctl32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Cartão de cópia (lv)

Quando o Explorador copia, move ou apaga, a janela de progresso do Windows
fica escondida e um cartão de vidro ao vivo aparece no canto, acima da barra:
o que está sendo feito, o arquivo, a barra, a velocidade, o tempo que falta e
os itens restantes, com **pausar**, **cancelar** e **mostrar a janela do
Windows**.

O trabalho continua sendo do Windows: Ctrl+Z na pasta, conflitos ("substituir
ou ignorar") e o progresso na barra de tarefas são os de sempre. Quando o
Windows precisa de uma resposta, a janela dele volta sozinha.

Depois de **apagar (para a Lixeira), mover ou renomear** no Explorador, o
cartão mostra por 4 s um aviso com o botão **Desfazer** (o mesmo Ctrl+Z da
pasta). Apagar com Shift+Delete não tem volta e não mostra o aviso.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- enabled: true
  $name: Trocar a janela de progresso pelo cartão
  $name:en: Replace the progress window with the card
- undoToast: true
  $name: Aviso de desfazer depois de apagar, mover ou renomear
  $name:en: Undo notice after deleting, moving or renaming
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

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


#include <uiautomation.h>

#include <shobjidl.h>
#include <unordered_map>

struct {
    bool enabled = true;
    bool undoToast = true;
} g_settings;

void LoadSettings() {
    g_settings.enabled = Wh_GetIntSetting(L"enabled") != 0;
    g_settings.undoToast = Wh_GetIntSetting(L"undoToast") != 0;
}

constexpr UINT WM_LV_FRAME = WM_APP + 0x703;   // A new capture frame.
constexpr UINT WM_CC_UPDATE = WM_APP + 0x701;  // The reader has a new snapshot.
constexpr UINT WM_CC_SETTINGS = WM_APP + 0x702;  // The settings changed.
constexpr wchar_t kWindowClass[] = L"CopyCardLv";

std::atomic<HWND> g_osdWnd{nullptr};  // The card's window (the capture code posts frames here).
HANDLE g_uiThread = nullptr, g_readerThread = nullptr;
HANDLE g_quit = nullptr, g_readerWake = nullptr;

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
constexpr wchar_t kLvGlassThread[] = L"Cópia: acesso";
constexpr wchar_t kLvGlassLog[] = L"Cópia: a captura falhou";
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
// What the copy window shows, read by UI Automation on a thread of its own.
// The window itself stays alive (Windows keeps copying, with its Ctrl+Z,
// conflicts and taskbar progress); it is only hidden (cloaked).

struct OpInfo {
    std::wstring title, file, speed, remaining, items;
    int percent = -1;
    bool paused = false;
    bool undo = false;  // The undo notice (1.2): one "Desfazer" button, no bar.
    bool operator==(const OpInfo&) const = default;
};

////////////////////////////////////////////////////////////////////////////////
// The undo notice (1.2, idea 13). Explorer deletes, moves and renames through
// IFileOperation; its methods are hooked through the vtable of an instance
// made once (every instance shares it). The kind and items are noted per
// operation object; after PerformOperations succeeds (nothing aborted, and the
// operation could be undone: FOF_ALLOWUNDO, which Shift+Delete drops), the card
// shows the notice for 4 s. "Desfazer" brings the window where it happened to
// the front and sends it Ctrl+Z (Explorer's own undo).

struct UndoNote {
    int kind = 0;  // 1 delete, 2 move, 3 rename.
    int count = 0;
    std::wstring target;  // Destination folder or new name.
    DWORD flags = FOF_ALLOWUNDO;
};
std::mutex g_undoMutex;
[[clang::no_destroy]] std::unordered_map<void*, UndoNote> g_undoNotes;
struct UndoToast {
    OpInfo info;
    HWND origin = nullptr;  // The folder window (or desktop) to send Ctrl+Z to.
    ULONGLONG until = 0;
};
[[clang::no_destroy]] UndoToast g_undoToast;  // Under g_undoMutex.
constexpr ULONGLONG kUndoMs = 4000;

int CountItems(IUnknown* items) {
    UINT n = 0;
    ComPtr<IShellItemArray> array;
    ComPtr<IDataObject> data;
    if (items && SUCCEEDED(items->QueryInterface(IID_PPV_ARGS(&array))) && SUCCEEDED(array->GetCount(reinterpret_cast<DWORD*>(&n))))
        return static_cast<int>(n);
    if (items && SUCCEEDED(items->QueryInterface(IID_PPV_ARGS(&data))) &&
        SUCCEEDED(SHCreateShellItemArrayFromDataObject(data.Get(), IID_PPV_ARGS(&array))) &&
        SUCCEEDED(array->GetCount(reinterpret_cast<DWORD*>(&n)))) {
        return static_cast<int>(n);
    }
    return 1;
}

std::wstring DisplayName(IShellItem* item) {
    std::wstring out;
    PWSTR name = nullptr;
    if (item && SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) && name) out = name;
    CoTaskMemFree(name);
    return out;
}

void Note(void* op, int kind, int count, std::wstring target) {
    std::lock_guard lock(g_undoMutex);
    UndoNote& n = g_undoNotes[op];
    if (n.kind && n.kind != kind) n.kind = -1;  // Mixed operations: no notice.
    else n.kind = kind;
    n.count += count;
    if (!target.empty()) n.target = std::move(target);
}

using SetOperationFlags_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, DWORD);
using RenameItem_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IShellItem*, LPCWSTR, IFileOperationProgressSink*);
using RenameItems_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IUnknown*, LPCWSTR);
using MoveItem_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IShellItem*, IShellItem*, LPCWSTR, IFileOperationProgressSink*);
using MoveItems_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IUnknown*, IShellItem*);
using DeleteItem_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IShellItem*, IFileOperationProgressSink*);
using DeleteItems_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*, IUnknown*);
using PerformOperations_t = HRESULT(STDMETHODCALLTYPE*)(IFileOperation*);
using Release_t = ULONG(STDMETHODCALLTYPE*)(IFileOperation*);
SetOperationFlags_t SetOperationFlags_Original;
RenameItem_t RenameItem_Original;
RenameItems_t RenameItems_Original;
MoveItem_t MoveItem_Original;
MoveItems_t MoveItems_Original;
DeleteItem_t DeleteItem_Original;
DeleteItems_t DeleteItems_Original;
PerformOperations_t PerformOperations_Original;

HRESULT STDMETHODCALLTYPE SetOperationFlags_Hook(IFileOperation* self, DWORD flags) {
    {
        std::lock_guard lock(g_undoMutex);
        if (g_undoNotes.size() > 200) g_undoNotes.clear();  // Operations that were set up and never run.
        g_undoNotes[self].flags = flags;
    }
    return SetOperationFlags_Original(self, flags);
}
HRESULT STDMETHODCALLTYPE RenameItem_Hook(IFileOperation* self, IShellItem* item, LPCWSTR name, IFileOperationProgressSink* sink) {
    HRESULT hr = RenameItem_Original(self, item, name, sink);
    if (SUCCEEDED(hr)) Note(self, 3, 1, name ? name : L"");
    return hr;
}
HRESULT STDMETHODCALLTYPE RenameItems_Hook(IFileOperation* self, IUnknown* items, LPCWSTR name) {
    HRESULT hr = RenameItems_Original(self, items, name);
    if (SUCCEEDED(hr)) Note(self, 3, CountItems(items), name ? name : L"");
    return hr;
}
HRESULT STDMETHODCALLTYPE MoveItem_Hook(IFileOperation* self, IShellItem* item, IShellItem* folder, LPCWSTR name,
                                        IFileOperationProgressSink* sink) {
    HRESULT hr = MoveItem_Original(self, item, folder, name, sink);
    if (SUCCEEDED(hr)) Note(self, 2, 1, DisplayName(folder));
    return hr;
}
HRESULT STDMETHODCALLTYPE MoveItems_Hook(IFileOperation* self, IUnknown* items, IShellItem* folder) {
    HRESULT hr = MoveItems_Original(self, items, folder);
    if (SUCCEEDED(hr)) Note(self, 2, CountItems(items), DisplayName(folder));
    return hr;
}
HRESULT STDMETHODCALLTYPE DeleteItem_Hook(IFileOperation* self, IShellItem* item, IFileOperationProgressSink* sink) {
    HRESULT hr = DeleteItem_Original(self, item, sink);
    if (SUCCEEDED(hr)) Note(self, 1, 1, L"");
    return hr;
}
HRESULT STDMETHODCALLTYPE DeleteItems_Hook(IFileOperation* self, IUnknown* items) {
    HRESULT hr = DeleteItems_Original(self, items);
    if (SUCCEEDED(hr)) Note(self, 1, CountItems(items), L"");
    return hr;
}

bool IsFolderWindow(HWND hwnd) {
    wchar_t name[32];
    hwnd = hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
    return hwnd && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
           (!_wcsicmp(name, L"CabinetWClass") || !_wcsicmp(name, L"Progman") || !_wcsicmp(name, L"WorkerW"));
}

// Counts what was deleted for good: a USB stick or a network folder has no Recycle Bin, whatever the flags say.
struct GoneSink final : IFileOperationProgressSink {
    int gone = 0;
    std::atomic<ULONG> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid != IID_IUnknown && riid != __uuidof(IFileOperationProgressSink)) {
            *out = nullptr;
            return E_NOINTERFACE;
        }
        *out = this;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = --refs;
        if (!left) delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE StartOperations() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE FinishOperations(HRESULT) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreRenameItem(DWORD, IShellItem*, LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PostRenameItem(DWORD, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PostMoveItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PostCopyItem(DWORD, IShellItem*, IShellItem*, LPCWSTR, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PreDeleteItem(DWORD, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PostDeleteItem(DWORD, IShellItem*, HRESULT hr, IShellItem* inBin) override {
        if (SUCCEEDED(hr) && !inBin) gone++;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE PreNewItem(DWORD, IShellItem*, LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PostNewItem(DWORD, IShellItem*, LPCWSTR, LPCWSTR, DWORD, HRESULT, IShellItem*) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE UpdateProgress(UINT, UINT) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE ResetTimer() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE PauseTimer() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE ResumeTimer() override { return S_OK; }
};

HRESULT STDMETHODCALLTYPE PerformOperations_Hook(IFileOperation* self) {
    const HWND origin = GetForegroundWindow();
    bool deletes = false;
    if (g_settings.undoToast) {
        std::lock_guard lock(g_undoMutex);
        const auto it = g_undoNotes.find(self);
        deletes = it != g_undoNotes.end() && it->second.kind == 1 && (it->second.flags & FOF_ALLOWUNDO);
    }
    ComPtr<GoneSink> sink;
    if (deletes) sink.Attach(new GoneSink);
    DWORD cookie = 0;
    const bool watching = sink && SUCCEEDED(self->Advise(sink.Get(), &cookie));
    HRESULT hr = PerformOperations_Original(self);
    if (watching) self->Unadvise(cookie);
    UndoNote note;
    {
        std::lock_guard lock(g_undoMutex);
        auto it = g_undoNotes.find(self);
        if (it != g_undoNotes.end()) {
            note = it->second;
            g_undoNotes.erase(it);
        }
    }
    Wh_Log(L"Desfazer: PerformOperations hr=%08X tipo=%d itens=%d flags=%08X", static_cast<unsigned>(hr), note.kind,
           note.count, note.flags);
    BOOL aborted = FALSE;
    if (sink && sink->gone) return hr;  // Windows has asked "delete permanently?"; there is nothing to undo.
    if (FAILED(hr) || note.kind <= 0 || !note.count || !(note.flags & FOF_ALLOWUNDO) || !g_settings.undoToast ||
        (SUCCEEDED(self->GetAnyOperationsAborted(&aborted)) && aborted)) {
        return hr;
    }
    OpInfo info;
    info.undo = true;
    const std::wstring n = std::to_wstring(note.count);
    if (note.kind == 1)
        info.title = note.count == 1 ? L"Movido para a Lixeira" : n + L" itens movidos para a Lixeira";
    else if (note.kind == 2)
        info.title = (note.count == 1 ? L"Movido" : n + L" itens movidos") +
                     (note.target.empty() ? std::wstring() : L" para " + note.target);
    else
        info.title = note.count == 1 ? L"Renomeado" + (note.target.empty() ? std::wstring() : L" para " + note.target)
                                     : n + L" itens renomeados";
    const bool canUndo = IsFolderWindow(origin);
    info.file = canUndo ? L"Ctrl+Z na pasta ou o botão desfaz" : L"Ctrl+Z na pasta desfaz";
    {
        std::lock_guard lock(g_undoMutex);
        g_undoToast.info = info;
        g_undoToast.origin = canUndo ? GetAncestor(origin, GA_ROOT) : nullptr;
        g_undoToast.until = GetTickCount64() + kUndoMs;
    }
    if (HWND w = g_osdWnd) PostMessageW(w, WM_CC_UPDATE, 0, 0);
    return hr;
}

// Hooks the shared vtable of IFileOperation (made once on an STA of its own,
// so the pointer is the object itself and not a proxy).
void HookFileOperation() {
    HANDLE t = CreateThread(nullptr, 0, [](LPVOID) -> DWORD {
        if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 0;
        IFileOperation* op = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&op))) && op) {
            void** vt = *reinterpret_cast<void***>(op);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<SetOperationFlags_t>(vt[5]), SetOperationFlags_Hook, &SetOperationFlags_Original);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItem_t>(vt[12]), RenameItem_Hook, &RenameItem_Original);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<RenameItems_t>(vt[13]), RenameItems_Hook, &RenameItems_Original);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItem_t>(vt[14]), MoveItem_Hook, &MoveItem_Original);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<MoveItems_t>(vt[15]), MoveItems_Hook, &MoveItems_Original);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItem_t>(vt[18]), DeleteItem_Hook, &DeleteItem_Original);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<DeleteItems_t>(vt[19]), DeleteItems_Hook, &DeleteItems_Original);
            WindhawkUtils::SetFunctionHook(reinterpret_cast<PerformOperations_t>(vt[21]), PerformOperations_Hook, &PerformOperations_Original);
            Wh_Log(L"Desfazer: IFileOperation enganchado (PerformOperations em %p)", vt[21]);
            op->Release();
        } else {
            Wh_Log(L"Desfazer: IFileOperation não foi criado");
        }
        CoUninitialize();
        return 0;
    }, nullptr, 0, nullptr);
    if (t) {
        WaitForSingleObject(t, 3000);
        CloseHandle(t);
    }
}

struct Watched {
    HWND hwnd = nullptr;
    bool shownByUs = false;  // Uncloaked: Windows asks something, or the user asked for it.
    bool expanded = false;   // "Mais detalhes" pressed once.
    std::vector<OpInfo> ops;
};

std::mutex g_dataMutex;
[[clang::no_destroy]] std::vector<Watched> g_watched;
struct Command {
    HWND hwnd;
    int op;
    std::wstring title;  // Another copy may end between the click and the next look: the rows move up.
    size_t total;        // Rows this window had: the same number, the same row (a title still being counted changes).
    int action;  // 0 pause/resume, 1 cancel, 2 show the Windows window.
};
[[clang::no_destroy]] std::vector<Command> g_commands;

// Hides the Windows window without cloaking it: a cloaked copy window stops
// building its contents (nothing to read). It stays "shown", fully
// transparent, click-through and out of the taskbar and Alt+Tab.
void SetCloak(HWND hwnd, bool hide) {
    constexpr wchar_t kProp[] = L"LvCopyCardEx";
    const LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (hide) {
        if (GetPropW(hwnd, kProp)) return;
        SetPropW(hwnd, kProp, reinterpret_cast<HANDLE>(ex | 0x80000000LL << 1));
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE,
                          (ex | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW) & ~WS_EX_APPWINDOW);
        SetLayeredWindowAttributes(hwnd, 0, 0, LWA_ALPHA);
    } else {
        HANDLE saved = GetPropW(hwnd, kProp);
        if (!saved) return;
        RemovePropW(hwnd, kProp);
        const LONG_PTR original = reinterpret_cast<LONG_PTR>(saved) & 0xFFFFFFFFLL;
        if (!(original & WS_EX_LAYERED)) {
            SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        }
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, original);
        // Out of the taskbar and back: hide and show so the taskbar sees it.
        if (IsWindowVisible(hwnd)) {
            ShowWindow(hwnd, SW_HIDE);
            ShowWindow(hwnd, SW_SHOWNA);
        }
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

// The elements come from FindAllBuildCache with the name and the id already in them: one call into the copy
// window's thread per reading, instead of two per element (some 80).
std::wstring Name(IUIAutomationElement* e) {
    BSTR name = nullptr;
    std::wstring out;
    if (SUCCEEDED(e->get_CachedName(&name)) && name) out = name;
    SysFreeString(name);
    return out;
}

std::wstring Id(IUIAutomationElement* e) {
    BSTR id = nullptr;
    std::wstring out;
    if (SUCCEEDED(e->get_CachedAutomationId(&id)) && id) out = id;
    SysFreeString(id);
    return out;
}

bool Invoke(IUIAutomationElement* e) {
    ComPtr<IUIAutomationInvokePattern> invoke;
    if (FAILED(e->GetCurrentPatternAs(UIA_InvokePatternId, IID_PPV_ARGS(&invoke))) || !invoke) return false;
    return SUCCEEDED(invoke->Invoke());
}

std::wstring Trim(std::wstring s) {
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    size_t i = 0;
    while (i < s.size() && iswspace(s[i])) i++;
    return s.substr(i);
}

// The parts of a tile the card knows. Anything else (a conflict, a question)
// means Windows needs the user: its own window comes back.
bool KnownId(const std::wstring& id) {
    static const wchar_t* known[] = {L"eltStartText",     L"eltFirstLocation",      L"eltMiddleText",
                                     L"eltSecondLocation", L"eltEndText",            L"eltPauseButton",
                                     L"eltCancelButton",   L"eltSummary",            L"eltRateChart_New",
                                     L"eltRateChart",      L"eltItemNameLabel",      L"eltItemName",
                                     L"eltTimeRemainingLabel", L"eltTimeRemaining",  L"eltItemsRemainingLabel",
                                     L"eltItemsRemaining", L"eltDisplayModeBtn"};
    if (id.rfind(L"elt", 0) != 0) return true;  // The title bar, the window's frame.
    for (auto* k : known) {
        if (id == k) return true;
    }
    return false;
}

void ReaderThread() {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
    ComPtr<IUIAutomation> uia;
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&uia)))) {
        CoUninitialize();
        return;
    }
    ComPtr<IUIAutomationCondition> all;
    ComPtr<IUIAutomationCacheRequest> cache;
    uia->CreateTrueCondition(&all);
    if (SUCCEEDED(uia->CreateCacheRequest(&cache))) {
        cache->AddProperty(UIA_NamePropertyId);
        cache->AddProperty(UIA_AutomationIdPropertyId);
    }
    HANDLE waits[2] = {g_quit, g_readerWake};
    while (all && cache) {
        // The shell keeps the finished copy window, hidden, for the next copy: only a visible one is read
        // (CopyWindowProc wakes this thread when one shows). Read forever it cost ~2% of a core with nothing
        // being copied (21/12).
        bool any = false;
        {
            std::lock_guard lock(g_dataMutex);
            for (auto& w : g_watched) any = any || IsWindowVisible(w.hwnd);
        }
        // While a copy runs the window's text is read 4 times a second (text,
        // not motion: the bar moves on the compositor between readings).
        DWORD r = WaitForMultipleObjects(2, waits, FALSE, any ? 250 : INFINITE);
        if (r == WAIT_OBJECT_0) break;

        std::vector<HWND> windows;
        std::vector<Command> commands;
        {
            std::lock_guard lock(g_dataMutex);
            for (auto& w : g_watched) windows.push_back(w.hwnd);
            commands.swap(g_commands);
        }
        bool changed = false;
        for (HWND hwnd : windows) {
            if (!IsWindow(hwnd)) {
                std::lock_guard lock(g_dataMutex);
                std::erase_if(g_watched, [&](const Watched& w) { return w.hwnd == hwnd; });
                changed = true;
                continue;
            }
            if (!IsWindowVisible(hwnd)) {
                // Finished. If it was given back to Windows (a question), it is hidden again for the next copy.
                bool hideAgain = false;
                {
                    std::lock_guard lock(g_dataMutex);
                    for (auto& w : g_watched) {
                        if (w.hwnd != hwnd) continue;
                        changed = changed || !w.ops.empty();
                        w.ops.clear();
                        hideAgain = std::exchange(w.shownByUs, false);
                    }
                }
                if (hideAgain) SetCloak(hwnd, true);
                continue;
            }
            ComPtr<IUIAutomationElement> window;
            if (FAILED(uia->ElementFromHandle(hwnd, &window)) || !window) continue;
            ComPtr<IUIAutomationElementArray> children;
            if (FAILED(window->FindAllBuildCache(TreeScope_Descendants, all.Get(), cache.Get(), &children)) || !children)
                continue;
            int count = 0;
            children->get_Length(&count);
            std::vector<OpInfo> ops;
            bool needsUser = false;
            ComPtr<IUIAutomationElement> modeButton;
            std::vector<std::pair<ComPtr<IUIAutomationElement>, ComPtr<IUIAutomationElement>>> buttons;  // pause, cancel
            for (int i = 0; i < count; i++) {
                ComPtr<IUIAutomationElement> child;
                children->GetElement(i, &child);
                if (!child) continue;
                std::wstring id = Id(child.Get());
                if (id == L"eltDisplayModeBtn") {
                    modeButton = child;
                    continue;
                }
                if (id.rfind(L"eltTile", 0) != 0) {
                    if (!KnownId(id)) needsUser = true;
                    continue;
                }
                ComPtr<IUIAutomationElementArray> parts;
                if (FAILED(child->FindAllBuildCache(TreeScope_Descendants, all.Get(), cache.Get(), &parts)) || !parts)
                    continue;
                int n = 0;
                parts->get_Length(&n);
                OpInfo op;
                std::wstring start, first, middle, second, end;
                ComPtr<IUIAutomationElement> pause, cancel;
                for (int j = 0; j < n; j++) {
                    ComPtr<IUIAutomationElement> part;
                    parts->GetElement(j, &part);
                    if (!part) continue;
                    std::wstring pid = Id(part.Get());
                    if (!KnownId(pid)) {
                        needsUser = true;
                        continue;
                    }
                    std::wstring name = Name(part.Get());
                    if (pid == L"eltStartText") start = name;
                    else if (pid == L"eltFirstLocation") first = name;
                    else if (pid == L"eltMiddleText") middle = name;
                    else if (pid == L"eltSecondLocation") second = name;
                    else if (pid == L"eltEndText") end = name;
                    else if (pid == L"eltSummary") op.percent = !name.empty() && iswdigit(name[0]) ? _wtoi(name.c_str()) : -1;
                    else if (pid == L"eltItemName") op.file = name;
                    else if (pid == L"eltTimeRemaining") op.remaining = name;
                    else if (pid == L"eltItemsRemaining") op.items = name;
                    else if (pid == L"eltRateChart_New" || pid == L"eltRateChart") {
                        size_t at = name.find(L"Velocidade: ");
                        if (at == std::wstring::npos) at = name.find(L"Speed: ");
                        if (at != std::wstring::npos) {
                            op.speed = name.substr(name.find(L": ", at) + 2);
                            size_t per = op.speed.find(L" por segundo");
                            if (per != std::wstring::npos) op.speed = op.speed.substr(0, per) + L"/s";
                            per = op.speed.find(L" per second");
                            if (per != std::wstring::npos) op.speed = op.speed.substr(0, per) + L"/s";
                        }
                    } else if (pid == L"eltPauseButton") {
                        pause = part;
                        std::wstring lower = name;
                        for (auto& c : lower) c = static_cast<wchar_t>(towlower(c));
                        op.paused = lower.find(L"retomar") != std::wstring::npos ||
                                    lower.find(L"resume") != std::wstring::npos ||
                                    lower.find(L"continuar") != std::wstring::npos;
                    } else if (pid == L"eltCancelButton") {
                        cancel = part;
                    }
                }
                op.title = Trim(start + first + middle + second + end);
                if (op.title.empty()) op.title = Name(child.Get());
                ops.push_back(std::move(op));
                buttons.emplace_back(pause, cancel);
            }
            // The details (speed, time) only show in the bigger view.
            // Never a call into the copy window with g_dataMutex held: the
            // window's thread takes it too (Watch), and both would wait forever.
            bool expandNow = false;
            const std::wstring modeName = modeButton ? Name(modeButton.Get()) : std::wstring();
            {
                std::lock_guard lock(g_dataMutex);
                for (auto& w : g_watched) {
                    if (w.hwnd == hwnd && !w.expanded && modeButton) {
                        w.expanded = true;
                        expandNow = modeName.find(L"Mais") != std::wstring::npos ||
                                    modeName.find(L"More") != std::wstring::npos;
                    }
                }
            }
            if (expandNow) Invoke(modeButton.Get());
            for (const Command& c : commands) {
                if (c.hwnd != hwnd) continue;
                if (c.action == 2) {
                    needsUser = true;
                } else {
                    size_t at = static_cast<size_t>(std::max(c.op, 0));
                    if (at >= ops.size() || ops[at].title != c.title) {
                        size_t same = 0;
                        while (same < ops.size() && ops[same].title != c.title) same++;
                        if (same < ops.size()) at = same;
                        else if (ops.size() != c.total) continue;  // It ended: nothing of another one is touched.
                    }
                    if (at >= buttons.size()) continue;
                    auto& b = c.action == 0 ? buttons[at].first : buttons[at].second;
                    if (b) Invoke(b.Get());
                }
            }
            bool showNow = false;
            {
                std::lock_guard lock(g_dataMutex);
                for (auto& w : g_watched) {
                    if (w.hwnd != hwnd) continue;
                    if (needsUser && !w.shownByUs) {
                        w.shownByUs = true;
                        showNow = true;
                    }
                    if (w.ops != ops || showNow) changed = true;
                    w.ops = std::move(ops);
                }
            }
            if (showNow) {
                SetCloak(hwnd, false);
                if (std::any_of(commands.begin(), commands.end(),
                                [&](const Command& c) { return c.hwnd == hwnd && c.action == 2; })) {
                    SetForegroundWindow(hwnd);
                }
            }
        }
        if (changed) {
            if (HWND card = g_osdWnd) PostMessageW(card, WM_CC_UPDATE, 0, 0);
        }
    }
    cache.Reset();
    all.Reset();
    uia.Reset();
    CoUninitialize();
}

////////////////////////////////////////////////////////////////////////////////
// The card: bottom right, above the taskbar; one section per running copy.

enum class Phase { Hidden, Shown, Closing };
constexpr double kInMs = 200.0, kOutMs = 220.0, kBarMs = 240.0, kGlassMs = 160.0;
constexpr float kCardW = 400.0f, kOpH = 92.0f, kMargin = 28.0f, kGap = 12.0f;
constexpr int kMaxOps = 3;

struct Section {
    OpInfo info;
    HWND hwnd = nullptr;
    int op = 0;
    double barFrom = 0, barTo = 0;
    LARGE_INTEGER barStart{};
    ComPtr<IDCompositionVisual2> fill;
    ComPtr<IDCompositionRectangleClip> clip;
    ComPtr<IDCompositionSurface> surface;
};

struct Card {
    HWND hwnd = nullptr;
    float s = 1.0f;
    int w = 0, h = 0, count = 0;
    D2D1_RECT_F card{};
    HMONITOR monitor = nullptr;
    Phase phase = Phase::Hidden;
    bool backShown = false;
    int hover = -1;  // Section * 3 + button.
    std::vector<Section> sections;
    double opFrom = 0, opTo = 0, opMs = 1;
    LARGE_INTEGER opStart{};
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, content;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx;
    ComPtr<IDCompositionTranslateTransform> slide;
    ComPtr<IDCompositionRectangleClip> backClip;
    ComPtr<IDCompositionSurface> backSurface, contentSurface;
    ComPtr<ID2D1Bitmap1> blurTarget;
    ComPtr<IDWriteTextFormat> title, text, icon;
    HANDLE closeTimer = nullptr;
    HANDLE undoTimer = nullptr;  // The undo notice's 4 s ended: update.
};
[[clang::no_destroy]] Card g_card;

bool Glass() { return g_borderless == 2 && g_gfx.blur; }

D2D1_RECT_F SectionRect(int i) {
    const float s = g_card.s;
    return {g_card.card.left, g_card.card.top + i * kOpH * s, g_card.card.right, g_card.card.top + (i + 1) * kOpH * s};
}

// Buttons of a section: 0 pause/resume, 1 cancel, 2 the Windows window.
D2D1_RECT_F ButtonRect(int i, int b) {
    const float s = g_card.s;
    D2D1_RECT_F r = SectionRect(i);
    const float size = 28 * s, right = r.right - 10 * s - (2 - b) * (size + 2 * s);
    return {right - size, r.top + 8 * s, right, r.top + 8 * s + size};
}

D2D1_RECT_F BarRect(int i) {
    const float s = g_card.s;
    D2D1_RECT_F r = SectionRect(i);
    const float top = std::round(r.top + 58 * s);
    return {r.left + 16 * s, top, r.right - 16 * s, top + std::round(4 * s)};
}

void DrawShadowAndVeil(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush, D2D1_ROUNDED_RECT shape, int w, int h) {
    const float s = g_card.s;
    auto shapeBmp = TargetBitmap(w, h);
    ComPtr<ID2D1RectangleGeometry> whole;
    ComPtr<ID2D1RoundedRectangleGeometry> inner;
    ComPtr<ID2D1PathGeometry> outside;
    ComPtr<ID2D1GeometrySink> sink;
    g_gfx.d2dFactory->CreateRectangleGeometry({0, 0, float(w), float(h)}, &whole);
    g_gfx.d2dFactory->CreateRoundedRectangleGeometry(shape, &inner);
    g_gfx.d2dFactory->CreatePathGeometry(&outside);
    if (whole && inner && outside && SUCCEEDED(outside->Open(&sink))) {
        whole->CombineWithGeometry(inner.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.Get());
        sink->Close();
    }
    if (shapeBmp && outside && g_gfx.shadowWide && g_gfx.shadowNear) {
        ComPtr<ID2D1Image> previous;
        dc->GetTarget(&previous);
        dc->EndDraw();
        dc->SetTarget(shapeBmp.Get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        brush->SetColor(Rgba(0));
        dc->FillRoundedRectangle(shape, brush);
        dc->EndDraw();
        dc->SetTarget(previous.Get());
        dc->BeginDraw();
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
    dc->FillRoundedRectangle(shape, brush);
    const auto& c = shape.rect;
    brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{c.left + 0.5f, c.top + 0.5f, c.right - 0.5f, c.bottom - 0.5f}, shape.radiusX, shape.radiusY},
                             brush, 1.0f);
    brush->SetColor(Rgba(0xFFFFFF, 0.10f));
    dc->DrawRoundedRectangle(
        {{c.left + 1.5f, c.top + 1.5f, c.right - 1.5f, c.bottom - 1.5f}, shape.radiusX - 1, shape.radiusY - 1}, brush,
        1.0f);
}

void RenderContent() {
    auto& dc = g_gfx.res;
    const float s = g_card.s;
    auto bmp = TargetBitmap(g_card.w, g_card.h);
    if (!bmp) return;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0xFFFFFF), &brush);
    DrawShadowAndVeil(dc.Get(), brush.Get(), {g_card.card, 8 * s, 8 * s}, g_card.w, g_card.h);
    for (int i = 0; i < static_cast<int>(g_card.sections.size()); i++) {
        const OpInfo& op = g_card.sections[i].info;
        D2D1_RECT_F r = SectionRect(i);
        if (i > 0) {
            brush->SetColor(Rgba(0xFFFFFF, 0.08f));
            dc->FillRectangle({r.left + 12 * s, r.top, r.right - 12 * s, r.top + std::max(1.0f, s)}, brush.Get());
        }
        const float textRight = ButtonRect(i, 0).left - 8 * s;
        brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        dc->DrawText(op.title.c_str(), static_cast<UINT32>(op.title.size()), g_card.title.Get(),
                     {r.left + 16 * s, r.top + 10 * s, textRight, r.top + 28 * s}, brush.Get());
        if (!op.file.empty()) {
            brush->SetColor(Rgba(0xFFFFFF, 0.60f));
            dc->DrawText(op.file.c_str(), static_cast<UINT32>(op.file.size()), g_card.text.Get(),
                         {r.left + 16 * s, r.top + 30 * s, textRight, r.top + 48 * s}, brush.Get());
        }
        D2D1_RECT_F bar = BarRect(i);
        const float br = (bar.bottom - bar.top) / 2;
        if (op.undo) {  // The undo notice: title, the hint, one button.
            if (g_card.sections[i].hwnd) {
                D2D1_RECT_F b = ButtonRect(i, 2);
                if (g_card.hover == i * 3 + 2) {
                    brush->SetColor(Rgba(0xFFFFFF, 0.10f));
                    dc->FillRoundedRectangle({b, 4 * s, 4 * s}, brush.Get());
                }
                brush->SetColor(Rgba(0xFFFFFF, 0.9f));
                dc->DrawText(L"\xE7A7", 1, g_card.icon.Get(), b, brush.Get());
            }
            continue;
        }
        brush->SetColor(Rgba(0xFFFFFF, 0.18f));
        dc->FillRoundedRectangle({bar, br, br}, brush.Get());
        std::wstring line;
        auto add = [&](const std::wstring& part) {
            if (part.empty()) return;
            if (!line.empty()) line += L"  ·  ";
            line += part;
        };
        if (op.percent >= 0) add(std::to_wstring(op.percent) + L"%");
        add(op.paused ? L"Pausado" : op.speed);
        if (!op.paused && !op.remaining.empty()) add(op.remaining);
        if (!op.items.empty()) add(op.items + L" restantes");
        brush->SetColor(Rgba(0xFFFFFF, 0.70f));
        dc->DrawText(line.c_str(), static_cast<UINT32>(line.size()), g_card.text.Get(),
                     {r.left + 16 * s, bar.bottom + 6 * s, r.right - 16 * s, bar.bottom + 24 * s}, brush.Get());
        const wchar_t* glyphs[3] = {op.paused ? L"\xE768" : L"\xE769", L"\xE711", L"\xE8A7"};
        for (int b = 0; b < 3; b++) {
            D2D1_RECT_F br2 = ButtonRect(i, b);
            if (g_card.hover == i * 3 + b) {
                brush->SetColor(Rgba(0xFFFFFF, 0.10f));
                dc->FillRoundedRectangle({br2, 4 * s, 4 * s}, brush.Get());
            }
            brush->SetColor(Rgba(b == 1 && g_card.hover == i * 3 + b ? 0xFF5A5F : 0xFFFFFF, 0.9f));
            dc->DrawText(glyphs[b], 1, g_card.icon.Get(), br2, brush.Get());
        }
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

void RenderFill(Section& sec) {
    D2D1_RECT_F bar = BarRect(0);
    const int fw = static_cast<int>(std::ceil(bar.right - bar.left)), fh = static_cast<int>(std::ceil(bar.bottom - bar.top));
    auto bmp = TargetBitmap(fw, fh);
    if (!bmp) return;
    auto& dc = g_gfx.res;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(sec.info.paused ? Rgba(0xE0B040) : Rgba(g_glass.accent), &brush);
    dc->FillRoundedRectangle({{0, 0, float(fw), float(fh)}, fh / 2.0f, fh / 2.0f}, brush.Get());
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(sec.surface.Get(), bmp.Get());
}

void AnimateBar(Section& sec, double to, bool jump) {
    const D2D1_RECT_F bar = BarRect(0);
    const double w = bar.right - bar.left;
    double from = sec.barTo;
    double t = SinceMs(sec.barStart) / kBarMs;
    if (t < 1) from = sec.barFrom + (sec.barTo - sec.barFrom) * EaseInOut(t);
    if (jump) from = to;
    sec.barFrom = from;
    sec.barTo = to;
    QueryPerformanceCounter(&sec.barStart);
    if (std::abs(to - from) < 0.0001) sec.clip->SetRight(float(to * w));
    else if (auto a = Ease(from * w, to * w, kBarMs)) sec.clip->SetRight(a.Get());
}

void ReleaseVisuals() {
    Card fresh;
    fresh.hwnd = g_card.hwnd;
    fresh.closeTimer = g_card.closeTimer;
    fresh.undoTimer = g_card.undoTimer;
    g_card = std::move(fresh);
}

// (Re)builds the tree for `count` sections, keeping the bars where they are.
bool BuildVisuals(HMONITOR monitor, int count) {
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
    if (getDpi) getDpi(monitor, 0, &dpiX, &dpiY);
    const float s = dpiX / 96.0f;
    std::vector<std::pair<double, double>> bars;
    for (auto& sec : g_card.sections) bars.emplace_back(sec.barTo, sec.barTo);
    const Phase phase = g_card.phase;
    const double opFrom = g_card.opFrom, opTo = g_card.opTo, opMs = g_card.opMs;
    const LARGE_INTEGER opStart = g_card.opStart;
    const bool backShown = g_card.backShown;
    ReleaseVisuals();
    g_card.phase = phase;
    g_card.opFrom = opFrom;
    g_card.opTo = opTo;
    g_card.opMs = opMs;
    g_card.opStart = opStart;
    g_card.s = s;
    g_card.monitor = monitor;
    g_card.count = count;
    const float m = kMargin * s, cw = std::round(kCardW * s), ch = std::round(count * kOpH * s);
    g_card.w = static_cast<int>(cw + 2 * m);
    g_card.h = static_cast<int>(ch + 2 * m);
    g_card.card = {m, m, m + cw, m + ch};
    auto& dcomp = g_gfx.dcomp;
    if (FAILED(dcomp->CreateTargetForHwnd(g_card.hwnd, TRUE, &g_card.target)) ||
        FAILED(dcomp->CreateVisual(&g_card.root)) || FAILED(dcomp->CreateVisual(&g_card.back)) ||
        FAILED(dcomp->CreateVisual(&g_card.content)) || FAILED(dcomp->CreateEffectGroup(&g_card.rootFx)) ||
        FAILED(dcomp->CreateEffectGroup(&g_card.backFx)) || FAILED(dcomp->CreateTranslateTransform(&g_card.slide)) ||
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
    if (!make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_card.title) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_card.text) ||
        !make(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_CENTER,
              g_card.icon)) {
        ReleaseVisuals();
        return false;
    }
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
    g_card.backFx->SetOpacity(backShown ? 1.0f : 0.0f);
    g_card.backShown = false;
    g_card.back->SetEffect(g_card.backFx.Get());
    g_card.content->SetContent(g_card.contentSurface.Get());
    g_card.rootFx->SetOpacity(phase == Phase::Shown ? 1.0f : 0.0f);
    g_card.root->SetEffect(g_card.rootFx.Get());
    g_card.root->SetTransform(g_card.slide.Get());
    g_card.root->AddVisual(g_card.back.Get(), FALSE, nullptr);
    g_card.root->AddVisual(g_card.content.Get(), TRUE, g_card.back.Get());
    IDCompositionVisual2* above = g_card.content.Get();
    D2D1_RECT_F bar0 = BarRect(0);
    for (int i = 0; i < count; i++) {
        Section sec;
        if (i < static_cast<int>(bars.size())) sec.barFrom = sec.barTo = bars[i].second;
        D2D1_RECT_F bar = BarRect(i);
        if (FAILED(dcomp->CreateVisual(&sec.fill)) || FAILED(dcomp->CreateRectangleClip(&sec.clip)) ||
            FAILED(dcomp->CreateSurface(static_cast<UINT>(std::ceil(bar0.right - bar0.left)),
                                        static_cast<UINT>(std::ceil(bar0.bottom - bar0.top)), DXGI_FORMAT_B8G8R8A8_UNORM,
                                        DXGI_ALPHA_MODE_PREMULTIPLIED, &sec.surface))) {
            continue;
        }
        sec.fill->SetOffsetX(bar.left);
        sec.fill->SetOffsetY(bar.top);
        sec.fill->SetContent(sec.surface.Get());
        sec.clip->SetLeft(0.0f);
        sec.clip->SetTop(0.0f);
        sec.clip->SetBottom(bar.bottom - bar.top);
        sec.clip->SetRight(float(sec.barTo * (bar.right - bar.left)));
        sec.fill->SetClip(sec.clip.Get());
        g_card.root->AddVisual(sec.fill.Get(), TRUE, above);
        above = sec.fill.Get();
        g_card.sections.push_back(std::move(sec));
    }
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
    // A short rise into place (and back down when it leaves).
    const double dy = 10 * g_card.s;
    if (auto a = Ease(dy * (1 - from), dy * (1 - to), g_card.opMs)) g_card.slide->SetOffsetY(a.Get());
}

void PlaceWindow() {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(g_card.monitor, &mi);
    float taskbar = 48 * g_card.s;
    if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        RECT tr{};
        if (GetWindowRect(tray, &tr) && MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST) == g_card.monitor &&
            tr.right - tr.left > tr.bottom - tr.top) {
            taskbar = float(tr.bottom - tr.top);
        }
    }
    const int x = static_cast<int>(mi.rcMonitor.right - kGap * g_card.s - g_card.card.right);
    const int y = static_cast<int>(mi.rcMonitor.bottom - taskbar - kGap * g_card.s - g_card.card.bottom);
    SetWindowPos(g_card.hwnd, HWND_TOPMOST, x, y, g_card.w, g_card.h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// For the downloads bar (docs/CONEXOES.md): "LvCopyCard" says this mod shows the copies (the bar leaves them out), and
// "LvCopyCardTop" is where the card begins on the screen while it shows (the bar floats above it).
void TellDownloadsBar(bool shown) {
    if (!g_card.hwnd) return;
    if (g_settings.enabled) SetPropW(g_card.hwnd, L"LvCopyCard", reinterpret_cast<HANDLE>(1));
    else RemovePropW(g_card.hwnd, L"LvCopyCard");
    RECT rc{};
    if (shown && GetWindowRect(g_card.hwnd, &rc))
        SetPropW(g_card.hwnd, L"LvCopyCardTop", reinterpret_cast<HANDLE>(INT_PTR(rc.top + int(g_card.card.top)) + 0x10000));
    else RemovePropW(g_card.hwnd, L"LvCopyCardTop");
}

void SetWaitable(HANDLE timer, double ms) {
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(std::max(ms, 1.0) * 10000.0);
    SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
}

// A new snapshot from the reader.
void OnUpdate() {
    std::vector<std::pair<HWND, std::pair<int, OpInfo>>> shown;
    {
        std::lock_guard lock(g_dataMutex);
        for (auto& w : g_watched) {
            if (w.shownByUs) continue;
            for (int i = 0; i < static_cast<int>(w.ops.size()); i++) shown.push_back({w.hwnd, {i, w.ops[i]}});
        }
    }
    if (shown.size() >= kMaxOps) shown.resize(kMaxOps - 1);
    {
        std::lock_guard lock(g_undoMutex);  // The undo notice, while it lasts (last section).
        const ULONGLONG now = GetTickCount64();
        if (g_undoToast.until > now) {
            shown.push_back({g_undoToast.origin, {-1, g_undoToast.info}});
            SetWaitable(g_card.undoTimer, double(g_undoToast.until - now));
        }
    }
    if (shown.empty()) {
        if (g_card.phase == Phase::Shown) {
            g_card.phase = Phase::Closing;
            TellDownloadsBar(false);
            AnimateOpacity(0.0, kOutMs);
            g_gfx.dcomp->Commit();
            SetWaitable(g_card.closeTimer, g_card.opMs + 20);
        }
        return;
    }
    if (!EnsureGfx()) {
        // No card: the Windows window comes back.
        std::vector<HWND> show;
        {
            std::lock_guard lock(g_dataMutex);
            for (auto& w : g_watched) {
                if (!w.shownByUs) show.push_back(w.hwnd);
                w.shownByUs = true;
            }
        }
        for (HWND h : show) SetCloak(h, false);
        return;
    }
    RequestBorderless();
    if (LvGfxNew()) ReleaseVisuals();  // The driver was updated or reset: made on the old device, dead.
    const bool appearing = g_card.phase != Phase::Shown;
    if (g_card.phase == Phase::Hidden) RefreshTheme();
    const int count = static_cast<int>(shown.size());
    if (appearing || count != g_card.count || !g_card.root) {
        POINT pt{};
        GetCursorPos(&pt);
        HMONITOR monitor = g_card.phase == Phase::Hidden || !g_card.monitor
                               ? MonitorFromWindow(FindWindowW(L"Shell_TrayWnd", nullptr), MONITOR_DEFAULTTOPRIMARY)
                               : g_card.monitor;
        if (!BuildVisuals(monitor, count)) return;
        PlaceWindow();
        TellDownloadsBar(true);
        StartCapture(monitor);
    }
    bool repaint = false;
    for (int i = 0; i < count; i++) {
        Section& sec = g_card.sections[i];
        const bool pausedChanged = sec.info.paused != shown[i].second.second.paused || !sec.hwnd;
        sec.hwnd = shown[i].first;
        sec.op = shown[i].second.first;
        const int lastPercent = sec.info.percent;
        sec.info = shown[i].second.second;
        if (sec.info.percent < 0) sec.info.percent = lastPercent;
        if (pausedChanged) RenderFill(sec);
        if (sec.info.undo) AnimateBar(sec, 0, true);  // No bar on the undo notice.
        else if (sec.info.percent >= 0) AnimateBar(sec, sec.info.percent / 100.0, appearing && sec.barTo == 0);
        repaint = true;
    }
    if (repaint) RenderContent();
    RenderBack();
    if (appearing) {
        if (g_card.phase == Phase::Hidden) {
            g_card.opFrom = g_card.opTo = 0;
            g_card.opMs = 1;
        }
        g_card.phase = Phase::Shown;
        AnimateOpacity(1.0, kInMs);
    }
    g_gfx.dcomp->Commit();
}

int HitButton(POINT pt) {
    for (int i = 0; i < static_cast<int>(g_card.sections.size()); i++) {
        const bool undo = g_card.sections[i].info.undo;
        if (undo && !g_card.sections[i].hwnd) continue;
        for (int b = undo ? 2 : 0; b < 3; b++) {
            D2D1_RECT_F r = ButtonRect(i, b);
            if (pt.x >= r.left && pt.x < r.right && pt.y >= r.top && pt.y < r.bottom) return i * 3 + b;
        }
    }
    return -1;
}

LRESULT CALLBACK CardWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (msg) {
            case WM_CC_SETTINGS:
                TellDownloadsBar(g_card.phase == Phase::Shown);
                return 0;
            case WM_CC_UPDATE:
                OnUpdate();
                return 0;
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, g_card.phase != Phase::Hidden)) return 0;
                g_meter.Begin();
                RenderBack();
                g_gfx.dcomp->Commit();
                g_meter.End();
                return 0;
            case WM_MOUSEMOVE: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hit = HitButton(pt);
                if (hit != g_card.hover) {
                    g_card.hover = hit;  // Instant.
                    RenderContent();
                    g_gfx.dcomp->Commit();
                }
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                return 0;
            }
            case WM_MOUSELEAVE:
                if (g_card.hover != -1) {
                    g_card.hover = -1;
                    RenderContent();
                    g_gfx.dcomp->Commit();
                }
                return 0;
            case WM_LBUTTONUP: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                int hit = HitButton(pt);
                if (hit >= 0 && hit / 3 < static_cast<int>(g_card.sections.size()) &&
                    g_card.sections[hit / 3].info.undo) {
                    // Desfazer: the folder window to the front, then Explorer's own Ctrl+Z.
                    const HWND origin = g_card.sections[hit / 3].hwnd;
                    {
                        std::lock_guard lock(g_undoMutex);
                        g_undoToast.until = 0;
                    }
                    if (IsWindow(origin)) {
                        SetForegroundWindow(origin);
                        // Explorer's own undo command, to the list of the tab in front. Ctrl+Z got lost when the folder was
                        // not the window in front: the focus comes back to its frame, not to the list.
                        HWND view = nullptr;
                        EnumChildWindows(origin, [](HWND h, LPARAM out) -> BOOL {
                            wchar_t name[32];
                            if (!GetClassNameW(h, name, ARRAYSIZE(name)) || _wcsicmp(name, L"SHELLDLL_DefView")) return TRUE;
                            *reinterpret_cast<HWND*>(out) = h;
                            return FALSE;
                        }, reinterpret_cast<LPARAM>(&view));
                        if (view) PostMessageW(view, WM_COMMAND, 0x701B, 0);  // FCIDM_SHVIEW_UNDO.
                    }
                    g_card.hover = -1;
                    OnUpdate();
                } else if (hit >= 0 && hit / 3 < static_cast<int>(g_card.sections.size())) {
                    const Section& sec = g_card.sections[hit / 3];
                    {
                        std::lock_guard lock(g_dataMutex);
                        const size_t total = std::count_if(g_card.sections.begin(), g_card.sections.end(),
                                                           [&](const Section& s) { return s.hwnd == sec.hwnd && !s.info.undo; });
                        g_commands.push_back({sec.hwnd, sec.op, sec.info.title, total, hit % 3});
                    }
                    SetEvent(g_readerWake);
                }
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
                return MA_NOACTIVATE;
        }
    } catch (...) {
        LvHandlerFailed(L"Cópia: janela", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void UiThread() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = CardWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kWindowClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP,
                                kWindowClass, L"Cópia", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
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
    g_card.closeTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_card.undoTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    TellDownloadsBar(false);
    g_osdWnd = hwnd;
    HANDLE waits[3] = {g_quit, g_card.closeTimer, g_card.undoTimer};
    for (;;) {
        DWORD r = MsgWaitForMultipleObjectsEx(3, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 2) OnUpdate();  // The undo notice ended.
        if (r == WAIT_OBJECT_0 + 1 && g_card.phase == Phase::Closing) {
            ShowWindow(hwnd, SW_HIDE);
            g_card.phase = Phase::Hidden;
            g_meter.Report(L"cartão");
            StopCapture();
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
    // Without the Commit the removals wait in the compositor, and the whole graphics device stays alive (P-047). If something
    // still holds the device it stays, on purpose: dying inside FreeLibrary would hang Explorer (P-048).
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();
    ID3D11Device* gpu = g_gfx.d3d.Get();
    if (gpu) gpu->AddRef();
    g_gfx = Gfx{};
    if (gpu && (gpu->AddRef(), gpu->Release()) == 1) gpu->Release();
    DestroyWindow(hwnd);
    CloseHandle(g_card.closeTimer);
    CloseHandle(g_card.undoTimer);
    UnregisterClassW(kWindowClass, wc.hInstance);
    winrt::uninit_apartment();
}

////////////////////////////////////////////////////////////////////////////////
// The copy window: hidden from the moment it is created.

// Tells the reader when the window shows (a copy begins), hides (it ended) or goes away.
LRESULT CALLBACK CopyWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    const bool shows = msg == WM_WINDOWPOSCHANGED &&
                       (reinterpret_cast<const WINDOWPOS*>(lParam)->flags & (SWP_SHOWWINDOW | SWP_HIDEWINDOW));
    const LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);
    if ((shows || msg == WM_NCDESTROY) && g_readerWake) SetEvent(g_readerWake);
    return result;
}

void Watch(HWND hwnd) {
    if (!g_settings.enabled || !g_osdWnd) return;
    SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
    SetCloak(hwnd, true);
    {
        std::lock_guard lock(g_dataMutex);
        for (auto& w : g_watched) {
            if (w.hwnd == hwnd) return;
        }
        Watched w;
        w.hwnd = hwnd;
        g_watched.push_back(std::move(w));
    }
    WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, CopyWindowProc, 0);
    SetEvent(g_readerWake);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR windowName, DWORD style, int x, int y,
                                 int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND hwnd = CreateWindowExW_Original(exStyle, className, windowName, style, x, y, width, height, parent, menu,
                                         instance, param);
    if (hwnd && (reinterpret_cast<ULONG_PTR>(className) & ~static_cast<ULONG_PTR>(0xFFFF)) &&
        _wcsicmp(className, L"OperationStatusWindow") == 0) {
        Watch(hwnd);
    }
    return hwnd;
}

BOOL CALLBACK FindCopyWindows(HWND hwnd, LPARAM) {
    wchar_t name[64];
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId() && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
        _wcsicmp(name, L"OperationStatusWindow") == 0) {
        Watch(hwnd);
    }
    return TRUE;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_readerWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_uiThread = LvThread(L"Cópia", [] { UiThread(); });
    g_readerThread = LvThread(L"Cópia: leitura", [] { ReaderThread(); });
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    HookFileOperation();  // 1.2: the undo notice.
    return TRUE;
}

void Wh_ModAfterInit() {
    for (int i = 0; i < 50 && !g_osdWnd; i++) Sleep(5);
    EnumWindows(FindCopyWindows, 0);
}

void Wh_ModUninit() {
    if (g_quit) SetEvent(g_quit);
    for (HANDLE* t : {&g_readerThread, &g_uiThread}) {
        if (*t) {
            WaitForSingleObject(*t, 5000);
            CloseHandle(*t);
            *t = nullptr;
        }
    }
    LvGlassJoinAccess();  // The shared glass's access request may still be waiting (shared/lv-vidro.h).
    // Every copy window shows again.
    std::vector<HWND> show;
    {
        std::lock_guard lock(g_dataMutex);
        for (auto& w : g_watched) show.push_back(w.hwnd);
        g_watched.clear();
    }
    for (HWND h : show) {
        if (!IsWindow(h)) continue;
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, CopyWindowProc);
        SetCloak(h, false);
    }
    if (g_quit) CloseHandle(g_quit);
    if (g_readerWake) CloseHandle(g_readerWake);
    g_quit = g_readerWake = nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (HWND hwnd = g_osdWnd) PostMessageW(hwnd, WM_CC_SETTINGS, 0, 0);
}
