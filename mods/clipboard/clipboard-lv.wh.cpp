// ==WindhawkMod==
// @id              clipboard-lv
// @name            Área de transferência (lv)
// @description     Histórico da área de transferência em vidro: Win+V abre perto do cursor de texto, com busca, imagens, arquivos e itens fixados
// @version         1.2.2
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -luser32 -lshell32 -lshlwapi -lwindowscodecs -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -loleaut32 -lruntimeobject -lwindowsapp
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Área de transferência (lv)

Troca o painel do Win+V do Windows por um cartão de vidro do Conversor
(lv-convert), desenhado dentro do Explorer a 180 Hz:

- **Win+V** abre o cartão logo abaixo do cursor de texto (ou do ponteiro).
  Digite para buscar; ↑/↓ escolhem; **Enter** ou o clique cola na janela em
  que você estava. **Del** apaga um item (Ctrl+Z desfaz enquanto o cartão
  está aberto); **Ctrl+P** ou o alfinete fixa. Win+V de novo, Esc ou clicar
  fora fecha.
- Guarda **textos, imagens e arquivos copiados** (até 50, mais os fixados),
  em `%LOCALAPPDATA%\lv-clipboard`. Os não fixados somem quando o Windows
  reinicia, como no histórico do Windows; os fixados ficam. Uma queda ou
  reinício do Explorer não apaga nada.
- **Senhas não entram**: o que o app marca para ficar fora do histórico
  (gerenciadores de senha fazem isso) é ignorado, como no Windows.

Precisa do Conversor (lv-convert) instalado.

## Prateleira

Arraste um arquivo do Explorador até a **borda direita** da tela: uma
prateleira de vidro abre e guarda ele ali. Depois, arraste da prateleira
para outra pasta: o arquivo é **movido** (Ctrl+Z desfaz). Com itens
guardados fica uma abinha na borda; o mouse sobre ela abre a prateleira.
Clique mostra o arquivo na pasta; o botão do meio tira da prateleira (o
arquivo fica onde está); o X tira todos. A lista some ao reiniciar.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- winV: true
  $name: Win+V abre o histórico
  $description: No lugar do painel do Windows. Desligado, o histórico continua sendo guardado, mas o Win+V volta a ser o do Windows
- maxItems: 50
  $name: Quantos itens guardar
  $description: Além dos fixados. Os mais velhos saem primeiro
- images: true
  $name: Guardar imagens
  $description: Capturas de tela e imagens copiadas (em PNG)
- files: true
  $name: Guardar arquivos copiados
  $description: A lista de arquivos copiados no Explorer (só os caminhos, não os arquivos)
- shelf: true
  $name: Prateleira de arquivos
  $description: Arrastar um arquivo até a borda direita da tela guarda ele numa prateleira; arrastar de lá para uma pasta move o arquivo
*/
// ==/WindhawkModSettings==

#include <windows.h>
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
#include <windowsx.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <wincodec.h>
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
#include <windhawk_utils.h>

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

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

using Microsoft::WRL::ComPtr;
namespace capture = winrt::Windows::Graphics::Capture;
namespace directx = winrt::Windows::Graphics::DirectX;
namespace direct3d11 = winrt::Windows::Graphics::DirectX::Direct3D11;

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

// Prateleira (1.1): o que a peça lv-vidro pede antes dela.
constexpr UINT WM_LV_FRAME = WM_APP + 0x601;  // Um quadro novo da captura.
constexpr UINT WM_LV_DRAG = WM_APP + 0x610;   // wParam 1: um arrasto do Explorador começou; 0: acabou.
constexpr wchar_t kShelfClass[] = L"LvShelf";
std::atomic<HWND> g_osdWnd{nullptr};  // A janela da prateleira (nome pedido pela peça lv-vidro).
constexpr wchar_t kLvGlassThread[] = L"Prateleira: acesso";
constexpr wchar_t kLvGlassLog[] = L"Prateleira: captura falhou";
constexpr bool kLvCaptureWithFrame = false;  // Sem a permissão "sem borda", sem vidro (cor sólida).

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

struct {
    bool winV = true, images = true, files = true, shelf = true;
    int maxItems = 50;
} g_set;

std::wstring Expand(const wchar_t* text) {
    wchar_t out[MAX_PATH * 2];
    const DWORD n = ExpandEnvironmentStringsW(text, out, ARRAYSIZE(out));
    return n && n <= ARRAYSIZE(out) ? std::wstring(out) : std::wstring();
}

std::wstring g_dir;  // %LOCALAPPDATA%\lv-clipboard\ (com a barra no fim)

////////////////////////////////////////////////////////////////////////////////
// O índice: o mesmo formato que o cartão (converter/tools/clip.inc) lê e grava.

struct Item {
    std::wstring id, hash, extra, preview;
    wchar_t kind = L't';
    bool pinned = false;
    ULONGLONG time = 0;
};

std::string Utf8(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

std::wstring Wide(const std::string& s) {
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), n);
    return w;
}

bool ReadAll(const std::wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    bool ok = size.QuadPart < (64LL << 20);
    if (ok) {
        out.resize(size_t(size.QuadPart));
        DWORD got = 0;
        ok = out.empty() || (ReadFile(h, out.data(), DWORD(out.size()), &got, nullptr) && got == out.size());
    }
    CloseHandle(h);
    return ok;
}

bool WriteAll(const std::wstring& path, const void* data, size_t size) {
    const std::wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD wrote = 0;
    // No disco antes de trocar de nome: uma queda de luz logo depois deixaria o arquivo novo cheio de zeros.
    const bool ok = !size || (WriteFile(h, data, DWORD(size), &wrote, nullptr) && wrote == size && FlushFileBuffers(h));
    CloseHandle(h);
    if (!ok || !MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

struct IndexLock {
    HANDLE m = CreateMutexW(nullptr, FALSE, L"Local\\lv-clipboard");
    IndexLock() {
        if (m) WaitForSingleObject(m, 2000);
    }
    ~IndexLock() {
        if (m) {
            ReleaseMutex(m);
            CloseHandle(m);
        }
    }
};

std::vector<std::wstring> Split(const std::wstring& line, wchar_t sep) {
    std::vector<std::wstring> out;
    size_t a = 0;
    for (size_t b; (b = line.find(sep, a)) != std::wstring::npos; a = b + 1) out.push_back(line.substr(a, b - a));
    out.push_back(line.substr(a));
    return out;
}

// Falso: o índice existe e não deu para ler (preso por um antivírus, por exemplo). Quem ia gravar desiste: gravaria uma
// lista vazia por cima, e os fixados se perderiam.
bool LoadIndex(std::vector<Item>& out, std::wstring* header) {
    std::string raw;
    const std::wstring path = g_dir + L"index.txt";
    for (int i = 0; !ReadAll(path, raw); i++) {
        if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES && GetLastError() == ERROR_FILE_NOT_FOUND) return true;
        if (i == 10) {
            Wh_Log(L"o índice existe e não abre: nada foi gravado");
            return false;
        }
        Sleep(50);
    }
    bool first = true;
    for (auto line : Split(Wide(raw), L'\n')) {
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (first) {
            first = false;
            if (header) *header = line;
            continue;
        }
        const auto f = Split(line, L'\t');
        if (f.size() < 7 || f[0].empty()) continue;
        Item it;
        it.id = f[0];
        it.kind = f[1].empty() ? L't' : f[1][0];
        it.pinned = f[2] == L"1";
        it.time = _wcstoui64(f[3].c_str(), nullptr, 10);
        it.hash = f[4];
        it.extra = f[5];
        it.preview = f[6];
        out.push_back(std::move(it));
    }
    return true;
}

void SaveIndex(const std::wstring& header, const std::vector<Item>& items) {
    std::wstring text = header + L"\n";
    for (const auto& it : items)
        text += it.id + L"\t" + std::wstring(1, it.kind) + L"\t" + (it.pinned ? L"1" : L"0") + L"\t" + std::to_wstring(it.time) +
                L"\t" + it.hash + L"\t" + it.extra + L"\t" + it.preview + L"\n";
    const std::string bytes = Utf8(text);
    WriteAll(g_dir + L"index.txt", bytes.data(), bytes.size());
}

const wchar_t* Ext(wchar_t kind) { return kind == L'i' ? L".png" : kind == L'f' ? L".lst" : L".txt"; }

void DropPayload(const Item& it) { DeleteFileW((g_dir + it.id + Ext(it.kind)).c_str()); }

ULONGLONG NowUnixMs() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    const ULONGLONG t = (ULONGLONG(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    return (t - 116444736000000000ULL) / 10000;
}

// Quando o Windows ligou (ms desde 1970). Muda só ao reiniciar: uma queda do Explorer não apaga o histórico.
ULONGLONG BootUnixMs() { return NowUnixMs() - GetTickCount64(); }

// "lv-clipboard\t2\t<quando o Windows ligou>".
std::wstring MyHeader() { return L"lv-clipboard\t2\t" + std::to_wstring(BootUnixMs()); }

bool SameBoot(const std::wstring& header) {
    const auto f = Split(header, L'\t');
    if (f.size() < 3 || f[0] != L"lv-clipboard" || f[1] != L"2") return false;
    const LONGLONG diff = LONGLONG(_wcstoui64(f[2].c_str(), nullptr, 10)) - LONGLONG(BootUnixMs());
    return diff > -60000 && diff < 60000;  // O relógio pode ter sido acertado um pouco.
}

// Ao assumir: se o Windows reiniciou, os não fixados saem. Sobras de "apagar" do cartão também.
void StartupCleanup() {
    IndexLock lock;
    std::wstring header;
    std::vector<Item> items;
    if (!LoadIndex(items, &header)) return;
    const std::wstring mine = MyHeader();
    if (!SameBoot(header)) {
        size_t dropped = 0;
        std::vector<Item> keep;
        for (auto& it : items) {
            if (it.pinned) keep.push_back(it);
            else {
                DropPayload(it);
                dropped++;
            }
        }
        SaveIndex(mine, keep);
        Wh_Log(L"Windows reiniciou: %zu item(ns) não fixado(s) saíram, %zu fixado(s) ficam", dropped, keep.size());
    }
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((g_dir + L"*.del.*").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do DeleteFileW((g_dir + fd.cFileName).c_str());
        while (FindNextFileW(find, &fd));
        FindClose(find);
    }
}

////////////////////////////////////////////////////////////////////////////////
// O que foi copiado.

std::wstring HashOf(const void* data, size_t size) {
    ULONGLONG h = 14695981039346656037ULL;  // FNV-1a
    const BYTE* p = static_cast<const BYTE*>(data);
    for (size_t i = 0; i < size; i++) h = (h ^ p[i]) * 1099511628211ULL;
    wchar_t b[20];
    swprintf_s(b, L"%016llx", h);
    return b;
}

std::wstring PreviewOf(const std::wstring& text) {
    std::wstring out;
    bool space = false;
    for (wchar_t c : text) {
        if (out.size() >= 400) break;
        if (c < 32 || c == 127 || iswspace(c)) {
            space = !out.empty();
            continue;
        }
        if (space) out += L' ';
        space = false;
        out += c;
    }
    return out;
}

// Um DIB (CF_DIB ou CF_DIBV5) de 24 ou 32 bits em PNG.
bool DibToPng(IWICImagingFactory* wic, const BYTE* dib, size_t size, std::string& png, UINT& outW, UINT& outH) {
    if (size < sizeof(BITMAPINFOHEADER)) return false;
    const auto* bi = reinterpret_cast<const BITMAPINFOHEADER*>(dib);
    const int w = bi->biWidth, h = std::abs(bi->biHeight), bpp = bi->biBitCount;
    if (w <= 0 || h <= 0 || w > 20000 || h > 20000 || (bpp != 24 && bpp != 32)) return false;
    if (bi->biCompression != BI_RGB && bi->biCompression != BI_BITFIELDS) return false;
    size_t offset = bi->biSize + size_t(bi->biClrUsed) * 4;
    if (bi->biCompression == BI_BITFIELDS && bi->biSize == sizeof(BITMAPINFOHEADER)) offset += 12;
    const size_t stride = ((size_t(w) * bpp + 31) / 32) * 4;
    if (offset + stride * h > size) return false;
    std::vector<BYTE> px(size_t(w) * h * 4);
    bool anyAlpha = false;
    for (int y = 0; y < h; y++) {
        const BYTE* src = dib + offset + stride * size_t(bi->biHeight > 0 ? h - 1 - y : y);
        BYTE* dst = px.data() + size_t(y) * w * 4;
        for (int x = 0; x < w; x++) {
            const BYTE* s = src + size_t(x) * (bpp / 8);
            dst[x * 4] = s[0];
            dst[x * 4 + 1] = s[1];
            dst[x * 4 + 2] = s[2];
            dst[x * 4 + 3] = bpp == 32 ? s[3] : 255;
            anyAlpha |= bpp == 32 && s[3];
        }
    }
    if (bpp == 32 && !anyAlpha)  // O DIB comum vem com alfa zerado: é opaco.
        for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    IWICBitmap* bmp = nullptr;
    IStream* stream = nullptr;
    IWICBitmapEncoder* enc = nullptr;
    IWICBitmapFrameEncode* frame = nullptr;
    bool ok = SUCCEEDED(wic->CreateBitmapFromMemory(UINT(w), UINT(h), GUID_WICPixelFormat32bppBGRA, UINT(w) * 4,
                                                    UINT(px.size()), px.data(), &bmp)) &&
              SUCCEEDED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)) &&
              SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) &&
              SUCCEEDED(enc->Initialize(stream, WICBitmapEncoderNoCache)) &&
              SUCCEEDED(enc->CreateNewFrame(&frame, nullptr)) && SUCCEEDED(frame->Initialize(nullptr)) &&
              SUCCEEDED(frame->WriteSource(bmp, nullptr)) && SUCCEEDED(frame->Commit()) && SUCCEEDED(enc->Commit());
    if (ok) {
        HGLOBAL mem = nullptr;
        ok = SUCCEEDED(GetHGlobalFromStream(stream, &mem));
        STATSTG st{};
        if (ok) ok = SUCCEEDED(stream->Stat(&st, STATFLAG_NONAME));
        if (ok) {
            const void* p = GlobalLock(mem);
            png.assign(static_cast<const char*>(p), size_t(st.cbSize.QuadPart));
            GlobalUnlock(mem);
        }
    }
    for (IUnknown* u : std::initializer_list<IUnknown*>{frame, enc, stream, bmp})
        if (u) u->Release();
    outW = UINT(w);
    outH = UINT(h);
    return ok;
}

bool PngSize(IWICImagingFactory* wic, const std::string& png, UINT& w, UINT& h) {
    IWICStream* stream = nullptr;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    const bool ok = SUCCEEDED(wic->CreateStream(&stream)) &&
                    SUCCEEDED(stream->InitializeFromMemory(reinterpret_cast<BYTE*>(const_cast<char*>(png.data())),
                                                           DWORD(png.size()))) &&
                    SUCCEEDED(wic->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand, &dec)) &&
                    SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h));
    for (IUnknown* u : std::initializer_list<IUnknown*>{frame, dec, stream})
        if (u) u->Release();
    return ok;
}

struct ClipCapture {
    wchar_t kind = 0;  // 0: nada para guardar.
    std::wstring text, ownId;
    std::vector<std::wstring> files;
    std::string png, dib;
};

UINT g_fmtPng, g_fmtOwn, g_fmtExclude, g_fmtHistory, g_fmtIgnore;

std::string ClipBytes(UINT format) {
    std::string out;
    if (HANDLE h = GetClipboardData(format)) {
        if (const void* p = GlobalLock(h)) {
            out.assign(static_cast<const char*>(p), GlobalSize(h));
            GlobalUnlock(h);
        }
    }
    return out;
}

// Lê a área de transferência (aberta pelo menor tempo possível).
ClipCapture ReadClipboard(HWND hwnd) {
    ClipCapture c;
    bool open = false;
    for (int i = 0; i < 10 && !(open = OpenClipboard(hwnd)); i++) Sleep(15);
    if (!open) return c;
    // Fora do histórico: o que o app pede (senhas) e o que pede para ser ignorado.
    bool skip = IsClipboardFormatAvailable(g_fmtExclude) || IsClipboardFormatAvailable(g_fmtIgnore);
    if (!skip && IsClipboardFormatAvailable(g_fmtHistory)) {
        const std::string v = ClipBytes(g_fmtHistory);
        skip = v.size() >= 4 && *reinterpret_cast<const DWORD*>(v.data()) == 0;
    }
    if (!skip && IsClipboardFormatAvailable(g_fmtOwn)) {
        const std::string v = ClipBytes(g_fmtOwn);
        c.ownId.assign(reinterpret_cast<const wchar_t*>(v.data()), wcsnlen(reinterpret_cast<const wchar_t*>(v.data()), v.size() / 2));
    } else if (!skip && IsClipboardFormatAvailable(CF_HDROP)) {
        if (g_set.files)
            if (HANDLE h = GetClipboardData(CF_HDROP)) {
                const UINT n = DragQueryFileW(static_cast<HDROP>(h), 0xFFFFFFFF, nullptr, 0);
                for (UINT i = 0; i < n && i < 5000; i++) {
                    wchar_t path[MAX_PATH * 4];
                    if (DragQueryFileW(static_cast<HDROP>(h), i, path, ARRAYSIZE(path))) c.files.push_back(path);
                }
                if (!c.files.empty()) c.kind = L'f';
            }
    } else if (!skip && IsClipboardFormatAvailable(CF_UNICODETEXT)) {
        if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
            if (const auto* p = static_cast<const wchar_t*>(GlobalLock(h))) {
                c.text.assign(p, wcsnlen(p, GlobalSize(h) / sizeof(wchar_t)));
                GlobalUnlock(h);
            }
        }
        if (c.text.size() <= (4u << 20) && c.text.find_first_not_of(L" \t\r\n") != std::wstring::npos) c.kind = L't';
    } else if (!skip && g_set.images) {
        if (IsClipboardFormatAvailable(g_fmtPng)) c.png = ClipBytes(g_fmtPng);
        if (c.png.empty()) c.dib = ClipBytes(IsClipboardFormatAvailable(CF_DIBV5) ? CF_DIBV5 : CF_DIB);
        if ((!c.png.empty() || !c.dib.empty()) && c.png.size() + c.dib.size() < (200u << 20)) c.kind = L'i';
    }
    CloseClipboard();
    return c;
}

IWICImagingFactory* g_wic = nullptr;

void Store(ClipCapture& c) {
    if (!c.ownId.empty()) {
        // O cartão colou um item: ele só sobe.
        IndexLock lock;
        std::wstring header;
        std::vector<Item> items;
        if (!LoadIndex(items, &header)) return;
        auto it = std::find_if(items.begin(), items.end(), [&](const Item& i) { return i.id == c.ownId; });
        if (it != items.end()) {
            Item moved = *it;
            moved.time = NowUnixMs();
            items.erase(it);
            items.insert(items.begin(), moved);
            SaveIndex(header, items);
        }
        return;
    }
    if (!c.kind) return;
    Item item;
    item.kind = c.kind;
    item.time = NowUnixMs();
    std::string payload;
    if (c.kind == L't') {
        payload = Utf8(c.text);
        item.preview = PreviewOf(c.text);
    } else if (c.kind == L'f') {
        std::wstring list, names;
        for (const auto& f : c.files) {
            list += f + L"\n";
            if (names.size() < 400) names += (names.empty() ? L"" : L" · ") + std::wstring(PathFindFileNameW(f.c_str()));
        }
        payload = Utf8(list);
        item.preview = PreviewOf(names);
        item.extra = std::to_wstring(c.files.size());
    } else {
        UINT w = 0, h = 0;
        if (!c.png.empty()) {
            payload = std::move(c.png);
            if (!g_wic || !PngSize(g_wic, payload, w, h)) return;
        } else if (!g_wic || !DibToPng(g_wic, reinterpret_cast<const BYTE*>(c.dib.data()), c.dib.size(), payload, w, h)) {
            return;
        }
        item.extra = std::to_wstring(w) + L"x" + std::to_wstring(h);
        item.preview = L"Imagem " + item.extra;
    }
    item.hash = HashOf(payload.data(), payload.size());
    IndexLock lock;
    std::wstring header;
    std::vector<Item> items;
    if (!LoadIndex(items, &header)) return;
    if (header.empty()) header = MyHeader();
    // O mesmo conteúdo de novo: o item sobe (fixado continua fixado).
    auto same = std::find_if(items.begin(), items.end(), [&](const Item& i) { return i.kind == item.kind && i.hash == item.hash; });
    if (same != items.end()) {
        Item moved = *same;
        moved.time = item.time;
        items.erase(same);
        items.insert(items.begin(), moved);
        SaveIndex(header, items);
        return;
    }
    item.id = std::to_wstring(item.time) + L"-" + item.hash.substr(0, 6);
    if (!WriteAll(g_dir + item.id + Ext(item.kind), payload.data(), payload.size())) {
        Wh_Log(L"não gravou %ls", item.id.c_str());
        return;
    }
    items.insert(items.begin(), item);
    // Passou do limite: saem os mais velhos não fixados.
    int unpinned = 0;
    for (auto it = items.begin(); it != items.end();) {
        if (!it->pinned && ++unpinned > g_set.maxItems) {
            DropPayload(*it);
            it = items.erase(it);
        } else {
            ++it;
        }
    }
    SaveIndex(header, items);
}

////////////////////////////////////////////////////////////////////////////////
// O cartão: como o Espiar e o Em uso, uma cópia nova do lv-stage.dll numa linha de execução própria
// dentro do Explorer.

constexpr wchar_t kCardTitle[] = L"Área de transferência";

struct CardJob {
    std::wstring dll, cmd;  // dll: a instalada; o cartão usa uma cópia dela.
    HMODULE self = nullptr;
};

void RunCard(const CardJob& job) {
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    const std::wstring dir = std::wstring(temp) + L"lv-stage\\";
    CreateDirectoryW(dir.c_str(), nullptr);
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((dir + L"lv-clip-*.dll").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do DeleteFileW((dir + fd.cFileName).c_str());  // As que ainda estão em uso ficam.
        while (FindNextFileW(find, &fd));
        FindClose(find);
    }
    const std::wstring copy = dir + L"lv-clip-" + std::to_wstring(GetTickCount64()) + L".dll";
    if (!CopyFileW(job.dll.c_str(), copy.c_str(), FALSE)) return;
    if (HMODULE m = LoadLibraryW(copy.c_str())) {
        using RunFn = int (*)(const wchar_t*);
        if (auto run = reinterpret_cast<RunFn>(GetProcAddress(m, "LvStageRun"))) run(job.cmd.c_str());
        FreeLibrary(m);
    } else {
        Wh_Log(L"cartão: LoadLibrary falhou (%lu)", GetLastError());
    }
    DeleteFileW(copy.c_str());  // Se ainda estiver em uso, o próximo cartão apaga.
}

DWORD WINAPI CardThread(void* param) {
    CardJob* job = static_cast<CardJob*>(param);
    HMODULE self = job->self;
    try {
        RunCard(*job);
    } catch (...) {
        LvHandlerFailed(L"Área de transferência: cartão", __LINE__, 0);
    }
    delete job;
    FreeLibraryAndExitThread(self, 0);
    return 0;
}

HWND OpenCard() {
    struct Find {
        HWND found = nullptr;
    } f;
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            wchar_t cls[32] = {}, title[64] = {};
            if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, 32) && !wcscmp(cls, L"LvConvertTool") &&
                InternalGetWindowText(h, title, 64) && !wcscmp(title, kCardTitle) && IsWindowVisible(h)) {
                reinterpret_cast<Find*>(l)->found = h;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&f));
    return f.found;
}

void ShowCard() {
    // Win+V de novo com o cartão aberto: fecha.
    if (HWND open = OpenCard()) {
        PostMessageW(open, WM_CLOSE, 0, 0);
        return;
    }
    const std::wstring dll = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll");
    if (dll.empty() || GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"cartão: o Conversor (lv-stage.dll) não está instalado");
        return;
    }
    // Onde abrir: logo abaixo do cursor de texto da janela em foco; sem ele, do ponteiro.
    HWND target = GetForegroundWindow();
    POINT at{}, top{};
    GUITHREADINFO gti{sizeof(gti)};
    if (target && GetGUIThreadInfo(GetWindowThreadProcessId(target, nullptr), &gti) && gti.hwndCaret &&
        !IsRectEmpty(&gti.rcCaret)) {
        at = {gti.rcCaret.left, gti.rcCaret.bottom};
        top = {gti.rcCaret.left, gti.rcCaret.top};
        ClientToScreen(gti.hwndCaret, &at);
        ClientToScreen(gti.hwndCaret, &top);
    } else {
        GetCursorPos(&at);
        top = at;
        at.y += 12;
    }
    std::wstring folder = g_dir;
    if (!folder.empty() && folder.back() == L'\\') folder.pop_back();
    const std::wstring cmd = L"--near " + std::to_wstring(at.x) + L"," + std::to_wstring(at.y) + L"," + std::to_wstring(top.y) +
                             L" --from " + std::to_wstring(reinterpret_cast<UINT_PTR>(target)) + L" clip \"" + folder + L"\"";
    auto* job = new CardJob{dll, cmd};
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&CardThread), &job->self);
    if (HANDLE t = CreateThread(nullptr, 0, CardThread, job, 0, nullptr)) {
        CloseHandle(t);
        return;
    }
    if (job->self) FreeLibrary(job->self);
    delete job;
}

////////////////////////////////////////////////////////////////////////////////
// Win+V. Um gancho de teclado de baixo nível numa linha de execução só dele: engole o V (descida e subida) e
// abre o cartão. O Windows espera a resposta do gancho a cada tecla do PC inteiro, e o ouvinte às vezes passa
// centenas de ms ocupado (uma imagem grande, a área presa por outro app): até a 1.1.1 eram a mesma linha, e
// digitar esperava junto. Uma tecla vazia (0xE8) enquanto o Win está apertado faz o Windows não abrir o Iniciar
// ao soltar o Win.

constexpr UINT WM_LV_OPEN = WM_APP + 1;
constexpr UINT_PTR kDebounce = 1;
HWND g_listener = nullptr;
HANDLE g_keyThread = nullptr, g_keyStop = nullptr;
bool g_eatV = false;  // Só na linha do gancho.
DWORD g_vTime = 0;

LRESULT CALLBACK KeyHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const auto* k = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
        const bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN, up = wp == WM_KEYUP || wp == WM_SYSKEYUP;
        if (k->vkCode == 'V') {
            // Repetição com a tecla presa. Depois de mais de 1,5 s é outra descida: a subida não passou por aqui
            // (o PC foi bloqueado nesse meio-tempo).
            const bool repeat = down && g_eatV && k->time - g_vTime < 1500;
            if (down) g_vTime = k->time;
            if (repeat) return 1;
            if (down && (GetAsyncKeyState(VK_LWIN) < 0 || GetAsyncKeyState(VK_RWIN) < 0) &&
                GetAsyncKeyState(VK_CONTROL) >= 0 && GetAsyncKeyState(VK_MENU) >= 0 && GetAsyncKeyState(VK_SHIFT) >= 0) {
                g_eatV = true;
                PostThreadMessageW(GetCurrentThreadId(), WM_LV_OPEN, 0, 0);
                return 1;
            }
            const bool eaten = g_eatV;
            g_eatV = false;
            if (up && eaten) return 1;
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

void KeyThread() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&KeyHook), &self);
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, self, 0);
    if (!hook) {
        Wh_Log(L"Win+V: o gancho de teclado falhou (%lu)", GetLastError());
        return;
    }
    while (MsgWaitForMultipleObjects(1, &g_keyStop, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message != WM_LV_OPEN || m.hwnd) {
                DispatchMessageW(&m);
                continue;
            }
            INPUT in[2] = {};
            in[0].type = in[1].type = INPUT_KEYBOARD;
            in[0].ki.wVk = in[1].ki.wVk = 0xE8;
            in[1].ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(2, in, sizeof(INPUT));
            ShowCard();
        }
    }
    UnhookWindowsHookEx(hook);
    g_eatV = false;
}

// Na linha do ouvinte (só o Explorer que guarda a área de transferência tem o gancho).
void UpdateKeyHook(bool on) {
    if (on == (g_keyThread != nullptr) || !g_keyStop) return;
    if (on) {
        ResetEvent(g_keyStop);
        g_keyThread = LvThread(L"Win+V", [] { KeyThread(); });
        return;
    }
    SetEvent(g_keyStop);
    WaitForSingleObject(g_keyThread, 5000);
    CloseHandle(g_keyThread);
    g_keyThread = nullptr;
}

LRESULT CALLBACK ListenerProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CLIPBOARDUPDATE:
            // Alguns apps põem os formatos aos poucos: espera eles terminarem.
            SetTimer(hwnd, kDebounce, 60, nullptr);
            return 0;
        case WM_TIMER:
            if (wp == kDebounce) {
                KillTimer(hwnd, kDebounce);
                ClipCapture c = ReadClipboard(hwnd);
                Store(c);
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HANDLE g_stop = nullptr;

constexpr UINT WM_LV_SETTINGS = WM_APP + 2;

DWORD WINAPI ListenerThread(void*) {
    // Só um Explorer escuta: há vários processos quando as pastas abrem em processo separado (ou num
    // Explorer aberto como administrador). O primeiro pega o mutex; os outros esperam e assumem se ele sair.
    HANDLE owner = CreateMutexW(nullptr, FALSE, L"Local\\lv-clipboard-listener");
    if (!owner) owner = OpenMutexW(SYNCHRONIZE, FALSE, L"Local\\lv-clipboard-listener");
    if (!owner) {
        Wh_Log(L"sem o mutex do ouvinte (%lu)", GetLastError());
        return 0;
    }
    const HANDLE waits[2] = {g_stop, owner};
    const DWORD got = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (got != WAIT_OBJECT_0 + 1 && got != WAIT_ABANDONED_0 + 1) {
        CloseHandle(owner);
        return 0;
    }
    Wh_Log(L"este Explorer (%lu) guarda a área de transferência", GetCurrentProcessId());
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));
    StartupCleanup();
    WNDCLASSW wc{};
    wc.lpfnWndProc = ListenerProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvClipboardListener";
    RegisterClassW(&wc);
    g_listener = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (g_listener && !AddClipboardFormatListener(g_listener)) Wh_Log(L"AddClipboardFormatListener falhou (%lu)", GetLastError());
    UpdateKeyHook(g_set.winV);
    for (bool quit = false; !quit;) {
        if (MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0) break;
        MSG m;
        while (!quit && PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) quit = true;
            else if (m.message == WM_LV_SETTINGS && !m.hwnd) UpdateKeyHook(g_set.winV);
            else {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
    }
    UpdateKeyHook(false);
    if (g_listener) {
        RemoveClipboardFormatListener(g_listener);
        DestroyWindow(g_listener);
        g_listener = nullptr;
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    if (g_wic) g_wic->Release();
    g_wic = nullptr;
    CoUninitialize();
    ReleaseMutex(owner);
    CloseHandle(owner);
    return 0;
}

// ==== Prateleira (1.1) ========================================================
// Ideia 43 (19/12): arrastar um arquivo do Explorador até a borda direita da tela guarda ele numa prateleira
// de vidro; depois, arrastar da prateleira para uma pasta **move** o arquivo (decisão do dono: sempre mover;
// Ctrl+Z desfaz, é o Explorador que move). A lista some ao reiniciar o Explorer (só a lista: os arquivos
// não são tocados).
// - Arrasto começou: o gancho em DoDragDrop (ole32) avisa a janela da prateleira, que mostra uma aba na
//   borda direita e uma faixa fina, da altura da tela, que aceita o arrasto. Encostou: o painel abre.
// - Com itens: fica a aba com o número (sem vidro ao vivo, para não capturar a tela o tempo todo); o mouse
//   sobre ela abre o painel (vidro ao vivo: a captura roda só com ele aberto, e mais 5 s).
// - No painel: arrastar um item move; clique mostra o arquivo na pasta; botão do meio tira da prateleira;
//   o X do topo tira todos.
// Uma janela só, numa linha de execução STA (OLE) própria; um só Explorer tem a prateleira (mutex).

enum class ShelfMode { Hidden, Tab, Open };
constexpr int kShelfMax = 12;
constexpr double kShelfInMs = 200.0, kShelfOutMs = 180.0, kShelfTabMs = 150.0, kShelfGlassMs = 160.0;
constexpr float kPanelW = 260.0f, kEdgeGap = 12.0f, kShadow = 28.0f, kHeaderH = 36.0f, kRowH = 36.0f,
                kPanelPad = 6.0f, kTabW = 22.0f, kTabH = 56.0f, kStripW = 6.0f;

struct ShelfItem {
    std::wstring path, name;
    UINT iconW = 0, iconH = 0;
    std::vector<BYTE> icon;  // BGRA pré-multiplicado.
};

struct Shelf {
    HWND hwnd = nullptr;
    HMONITOR monitor = nullptr;
    float s = 1.0f;
    int w = 0, h = 0;
    RECT work{};
    ShelfMode mode = ShelfMode::Hidden;
    bool dragging = false;     // Um arrasto do Explorador em andamento.
    bool dropInside = false;   // O arrasto está sobre a prateleira.
    bool tracking = false;     // TrackMouseEvent pedido.
    bool backShown = false;
    int hover = -1;            // Linha sob o ponteiro; -2 = o X do topo.
    int pressed = -1;
    POINT pressPt{};
    std::vector<ShelfItem> items;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, tab, panel, back, chrome;
    ComPtr<IDCompositionEffectGroup> tabFx, panelFx, backFx;
    ComPtr<IDCompositionTranslateTransform> slide;
    ComPtr<IDCompositionRectangleClip> backClip;
    ComPtr<IDCompositionSurface> tabSurface, chromeSurface, backSurface;
    ComPtr<ID2D1Bitmap1> blurTarget;
    ComPtr<IDWriteTextFormat> title, row, count, glyph;
    D2D1_RECT_F panelCard{}, tabCard{};
    int backW = 0, backH = 0;
    HANDLE timer = nullptr;  // Etapas: 1 fechar depois de soltar; 2 esconder; 3 parar a captura.
    HANDLE tick = nullptr;   // 1 s: tira da lista o que sumiu do disco; esconde em tela cheia.
    int timerStage = 0;
    bool closeAfterDrop = false;
};
[[clang::no_destroy]] Shelf g_shelf;
HANDLE g_shelfQuit = nullptr, g_shelfThread = nullptr, g_shelfMutex = nullptr;
std::atomic<DWORD> g_shelfThreadId{0};

using DoDragDrop_t = HRESULT(WINAPI*)(LPDATAOBJECT, LPDROPSOURCE, DWORD, LPDWORD);
DoDragDrop_t g_doDragDropOriginal = nullptr;

// Qualquer Explorer (pastas em processo separado também) avisa a janela da prateleira.
HRESULT WINAPI DoDragDrop_Hook(LPDATAOBJECT data, LPDROPSOURCE source, DWORD allowed, LPDWORD effect) {
    HWND shelf = GetCurrentThreadId() == g_shelfThreadId ? nullptr : FindWindowW(kShelfClass, nullptr);
    if (shelf) PostMessageW(shelf, WM_LV_DRAG, 1, 0);
    const HRESULT hr = g_doDragDropOriginal(data, source, allowed, effect);
    if (shelf) PostMessageW(shelf, WM_LV_DRAG, 0, 0);
    return hr;
}

void SetShelfStage(int stage, double ms) {
    g_shelf.timerStage = stage;
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(ms * 10000.0);
    SetWaitableTimer(g_shelf.timer, &due, 0, nullptr, nullptr, FALSE);
}

bool ShelfGlass() { return g_borderless == 2 && g_gfx.blur; }

void LoadItemIcon(ShelfItem& item, float s) {
    ComPtr<IShellItem> shell;
    ComPtr<IShellItemImageFactory> factory;
    HBITMAP hbitmap = nullptr;
    const int size = int(std::round(40 * s));
    if (FAILED(SHCreateItemFromParsingName(item.path.c_str(), nullptr, IID_PPV_ARGS(&shell))) || !shell ||
        FAILED(shell.As(&factory)) || FAILED(factory->GetImage({size, size}, SIIGBF_BIGGERSIZEOK, &hbitmap)) ||
        !hbitmap)
        return;
    BITMAP info{};
    GetObjectW(hbitmap, sizeof(info), &info);
    const int width = info.bmWidth, height = std::abs(info.bmHeight);
    std::vector<BYTE> pixels(size_t(std::max(width, 0)) * std::max(height, 0) * 4);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = width;
    bi.bmiHeader.biHeight = -height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = GetDC(nullptr);
    const int rows = width > 0 ? GetDIBits(dc, hbitmap, 0, height, pixels.data(), &bi, DIB_RGB_COLORS) : 0;
    ReleaseDC(nullptr, dc);
    DeleteObject(hbitmap);
    if (rows != height || width <= 0) return;
    // Ícones e miniaturas do shell vêm retos ou pré-multiplicados; o D2D quer pré-multiplicado.
    bool anyAlpha = false, straight = false;
    for (size_t i = 0; i < pixels.size(); i += 4) {
        if (pixels[i + 3]) anyAlpha = true;
        if (pixels[i] > pixels[i + 3] || pixels[i + 1] > pixels[i + 3] || pixels[i + 2] > pixels[i + 3]) straight = true;
    }
    for (size_t i = 0; i < pixels.size(); i += 4) {
        if (!anyAlpha) {
            pixels[i + 3] = 255;
            continue;
        }
        if (straight)
            for (int c = 0; c < 3; ++c) pixels[i + c] = BYTE(pixels[i + c] * pixels[i + 3] / 255);
    }
    item.iconW = UINT(width);
    item.iconH = UINT(height);
    item.icon = std::move(pixels);
}

// Itens cujo arquivo sumiu (movido para fora pela prateleira, apagado, renomeado) saem da lista.
bool PruneShelf() {
    const size_t before = g_shelf.items.size();
    std::erase_if(g_shelf.items, [](const ShelfItem& i) {
        return GetFileAttributesW(i.path.c_str()) == INVALID_FILE_ATTRIBUTES;
    });
    return g_shelf.items.size() != before;
}

void DrawShelfText(ID2D1DeviceContext* dc, const std::wstring& text, IDWriteTextFormat* format, D2D1_RECT_F r,
                   ID2D1Brush* brush) {
    ComPtr<IDWriteTextLayout> layout;
    if (text.empty() || FAILED(g_gfx.dwrite->CreateTextLayout(text.c_str(), UINT32(text.size()), format,
                                                              r.right - r.left, r.bottom - r.top, &layout)))
        return;
    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    ComPtr<IDWriteInlineObject> ellipsis;
    g_gfx.dwrite->CreateEllipsisTrimmingSign(format, &ellipsis);
    layout->SetTrimming(&trim, ellipsis.Get());
    dc->DrawTextLayout({r.left, r.top}, layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

// Sombra larga + sombra perto + véu + bordas, igual aos outros cartões de vidro.
void DrawCardBase(ID2D1DeviceContext* dc, D2D1_ROUNDED_RECT shape, bool glass, ID2D1SolidColorBrush* brush) {
    const float s = g_shelf.s;
    auto shapeBmp = TargetBitmap(g_shelf.w, g_shelf.h);
    ComPtr<ID2D1Image> previous;
    dc->GetTarget(&previous);
    if (shapeBmp && g_gfx.shadowWide && g_gfx.shadowNear) {
        dc->EndDraw();
        dc->SetTarget(shapeBmp.Get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        brush->SetColor(Rgba(0));
        dc->FillRoundedRectangle(shape, brush);
        dc->EndDraw();
        dc->SetTarget(previous.Get());
        dc->BeginDraw();
        ComPtr<ID2D1RectangleGeometry> whole;
        ComPtr<ID2D1RoundedRectangleGeometry> inner;
        ComPtr<ID2D1PathGeometry> outside;
        ComPtr<ID2D1GeometrySink> sink;
        g_gfx.d2dFactory->CreateRectangleGeometry({0, 0, float(g_shelf.w), float(g_shelf.h)}, &whole);
        g_gfx.d2dFactory->CreateRoundedRectangleGeometry(shape, &inner);
        g_gfx.d2dFactory->CreatePathGeometry(&outside);
        if (whole && inner && outside && SUCCEEDED(outside->Open(&sink))) {
            whole->CombineWithGeometry(inner.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.Get());
            sink->Close();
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
    }
    brush->SetColor(glass ? Rgba(g_glass.tint, g_glass.veil) : Rgba(0x1C1C1C, 0.97f));
    dc->FillRoundedRectangle(shape, brush);
    const auto& c = shape.rect;
    const float r = shape.radiusX;
    brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{c.left + 0.5f, c.top + 0.5f, c.right - 0.5f, c.bottom - 0.5f}, r, r}, brush, 1.0f);
    D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.15f)}, {0.35f, Rgba(0xFFFFFF, 0.07f)},
                                  {1.0f, Rgba(0xFFFFFF, 0.045f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1LinearGradientBrush> edge;
    dc->CreateGradientStopCollection(stops, 3, &collection);
    if (collection) dc->CreateLinearGradientBrush({{0, c.top}, {0, c.bottom}}, collection.Get(), &edge);
    if (edge)
        dc->DrawRoundedRectangle({{c.left + 1.5f, c.top + 1.5f, c.right - 1.5f, c.bottom - 1.5f}, r - 1, r - 1},
                                 edge.Get(), 1.0f);
}

D2D1_RECT_F ShelfRowRect(int i) {
    const auto& c = g_shelf.panelCard;
    const float s = g_shelf.s, top = c.top + (kPanelPad + kHeaderH + kRowH * i) * s;
    return {c.left + kPanelPad * s, top, c.right - kPanelPad * s, top + kRowH * s};
}

D2D1_RECT_F ShelfClearRect() {
    const auto& c = g_shelf.panelCard;
    const float s = g_shelf.s, top = c.top + kPanelPad * s + (kHeaderH - 28) / 2 * s;
    return {c.right - (kPanelPad + 8 + 28) * s, top, c.right - (kPanelPad + 8) * s, top + 28 * s};
}

void Layout() {
    const float s = g_shelf.s;
    const int n = std::max<int>(1, int(g_shelf.items.size()));
    const float ph = std::round((kPanelPad * 2 + kHeaderH + kRowH * n) * s);
    const float right = float(g_shelf.w) - kEdgeGap * s, left = right - std::round(kPanelW * s);
    const float top = std::round((g_shelf.h - ph) / 2);
    g_shelf.panelCard = {left, top, right, top + ph};
    const float th = std::round(kTabH * s), ttop = std::round((g_shelf.h - th) / 2);
    g_shelf.tabCard = {float(g_shelf.w) - std::round(kTabW * s), ttop, float(g_shelf.w) + 8 * s, ttop + th};
}

void RenderTab() {
    auto bmp = TargetBitmap(g_shelf.w, g_shelf.h);
    if (!bmp) return;
    auto& dc = g_gfx.res;
    const float s = g_shelf.s;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0), &brush);
    const auto& c = g_shelf.tabCard;
    DrawCardBase(dc.Get(), {c, 8 * s, 8 * s}, false, brush.Get());
    const D2D1_RECT_F inside = {c.left, c.top, float(g_shelf.w), c.bottom};
    if (g_shelf.dragging) {  // Arrastando: a aba ganha a cor de destaque e um +.
        brush->SetColor(Rgba(g_glass.accent));
        dc->FillRectangle({c.left + 1 * s, c.top + 10 * s, c.left + 3 * s, c.bottom - 10 * s}, brush.Get());
    }
    brush->SetColor(Rgba(0xFFFFFF, 0.92f));
    if (g_shelf.items.empty()) {
        dc->DrawText(L"\xE710", 1, g_shelf.glyph.Get(), inside, brush.Get());  // Add
    } else {
        const std::wstring n = std::to_wstring(g_shelf.items.size());
        dc->DrawText(n.c_str(), UINT32(n.size()), g_shelf.count.Get(), inside, brush.Get());
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_shelf.tabSurface.Get(), bmp.Get());
}

void RenderPanel() {
    auto bmp = TargetBitmap(g_shelf.w, g_shelf.h);
    if (!bmp) return;
    auto& dc = g_gfx.res;
    const float s = g_shelf.s;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0), &brush);
    const auto& c = g_shelf.panelCard;
    DrawCardBase(dc.Get(), {c, 8 * s, 8 * s}, ShelfGlass(), brush.Get());
    // Topo: "Prateleira" e o X que tira tudo.
    const float hx = c.left + (kPanelPad + 10) * s, htop = c.top + kPanelPad * s;
    brush->SetColor(Rgba(0xFFFFFF, 0.62f));
    DrawShelfText(dc.Get(), L"Prateleira", g_shelf.title.Get(), {hx, htop, c.right - 48 * s, htop + kHeaderH * s},
                  brush.Get());
    if (!g_shelf.items.empty()) {
        const D2D1_RECT_F x = ShelfClearRect();
        if (g_shelf.hover == -2) {
            brush->SetColor(Rgba(0xFFFFFF, 0.08f));
            dc->FillRoundedRectangle({x, 4 * s, 4 * s}, brush.Get());
        }
        brush->SetColor(Rgba(0xFFFFFF, 0.80f));
        dc->DrawText(L"\xE711", 1, g_shelf.glyph.Get(), x, brush.Get());  // Cancel
    }
    if (g_shelf.items.empty()) {
        const D2D1_RECT_F r = ShelfRowRect(0);
        brush->SetColor(Rgba(0xFFFFFF, 0.55f));
        DrawShelfText(dc.Get(), L"Solte aqui para guardar", g_shelf.row.Get(), {r.left + 10 * s, r.top, r.right, r.bottom},
                      brush.Get());
    }
    for (int i = 0; i < int(g_shelf.items.size()); i++) {
        const D2D1_RECT_F r = ShelfRowRect(i);
        if (g_shelf.hover == i) {  // Instantâneo: aparece e some no mesmo quadro.
            brush->SetColor(Rgba(0xFFFFFF, 0.07f));
            dc->FillRoundedRectangle({r, 4 * s, 4 * s}, brush.Get());
        }
        const ShelfItem& item = g_shelf.items[size_t(i)];
        const float icon = std::round(20 * s), ix = r.left + 10 * s, iy = std::round((r.top + r.bottom - icon) / 2);
        if (!item.icon.empty()) {
            ComPtr<ID2D1Bitmap1> b;
            D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_NONE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            if (SUCCEEDED(dc->CreateBitmap({item.iconW, item.iconH}, item.icon.data(), item.iconW * 4, props, &b))) {
                // Miniatura que não é quadrada: cabe no quadrado, centrada.
                const float k = std::min(icon / item.iconW, icon / item.iconH);
                const float dw = item.iconW * k, dh = item.iconH * k;
                dc->DrawBitmap(b.Get(), {ix + (icon - dw) / 2, iy + (icon - dh) / 2, ix + (icon + dw) / 2, iy + (icon + dh) / 2},
                               1.0f, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
            }
        }
        brush->SetColor(Rgba(0xFFFFFF, 0.92f));
        DrawShelfText(dc.Get(), item.name, g_shelf.row.Get(), {ix + icon + 10 * s, r.top, r.right - 10 * s, r.bottom},
                      brush.Get());
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_shelf.chromeSurface.Get(), bmp.Get());
}

void RenderShelfBack() {
    if (!ShelfGlass() || !g_shelf.backSurface || !g_cap.valid || !g_cap.lastBitmap) return;
    const auto& c = g_shelf.panelCard;
    const int cw = int(c.right - c.left), ch = int(c.bottom - c.top);
    if (!g_shelf.blurTarget) g_shelf.blurTarget = TargetBitmap(g_shelf.backW, g_shelf.backH);
    if (!g_shelf.blurTarget) return;
    RECT wr{};
    GetWindowRect(g_shelf.hwnd, &wr);
    const RECT& mon = g_cap.monRect;
    const float sigma = g_glass.blur * g_shelf.s, pad = 3 * sigma;
    const float left = float(wr.left + c.left - mon.left), top = float(wr.top + c.top - mon.top);
    const float monW = float(mon.right - mon.left), monH = float(mon.bottom - mon.top);
    D2D1_RECT_F crop = {std::max(0.0f, left - pad), std::max(0.0f, top - pad), std::min(monW, left + cw + pad),
                        std::min(monH, top + ch + pad)};
    auto& dc = g_gfx.res;
    g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
    g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
    LvGlassUse(g_shelf.hwnd, crop);
    g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
    dc->SetTarget(g_shelf.blurTarget.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0x121212));
    dc->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
    dc->EndDraw();
    dc->SetTarget(nullptr);
    g_gfx.crop->SetInput(0, nullptr);
    Present(g_shelf.backSurface.Get(), g_shelf.blurTarget.Get());
    if (!g_shelf.backShown) {
        g_shelf.backShown = true;
        if (auto a = Ease(0, 1, kShelfGlassMs)) g_shelf.backFx->SetOpacity(a.Get());
    }
}

void SetBackClip() {
    const auto& c = g_shelf.panelCard;
    const float r = 8 * g_shelf.s, cw = c.right - c.left, ch = c.bottom - c.top;
    auto* clip = g_shelf.backClip.Get();
    clip->SetLeft(0.0f);
    clip->SetTop(0.0f);
    clip->SetRight(cw);
    clip->SetBottom(ch);
    clip->SetTopLeftRadiusX(r);
    clip->SetTopLeftRadiusY(r);
    clip->SetTopRightRadiusX(r);
    clip->SetTopRightRadiusY(r);
    clip->SetBottomLeftRadiusX(r);
    clip->SetBottomLeftRadiusY(r);
    clip->SetBottomRightRadiusX(r);
    clip->SetBottomRightRadiusY(r);
    g_shelf.back->SetOffsetX(c.left);
    g_shelf.back->SetOffsetY(c.top);
}

void ReleaseShelfVisuals() {
    Shelf fresh;
    fresh.hwnd = g_shelf.hwnd;
    fresh.timer = g_shelf.timer;
    fresh.tick = g_shelf.tick;
    fresh.items = std::move(g_shelf.items);
    fresh.dragging = g_shelf.dragging;
    g_shelf = std::move(fresh);
}

bool BuildShelfVisuals(HMONITOR monitor) {
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
    if (getDpi) getDpi(monitor, 0, &dpiX, &dpiY);
    const float s = dpiX / 96.0f;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) return false;
    if (g_shelf.root && g_shelf.monitor == monitor && std::abs(g_shelf.s - s) < 0.001f &&
        EqualRect(&g_shelf.work, &mi.rcWork))
        return true;
    ReleaseShelfVisuals();
    g_shelf.s = s;
    g_shelf.monitor = monitor;
    g_shelf.work = mi.rcWork;
    g_shelf.w = int(std::round((kPanelW + kEdgeGap + kShadow) * s));
    g_shelf.h = int(mi.rcWork.bottom - mi.rcWork.top);
    // O fundo de vidro cabe no maior painel possível (todos os itens).
    g_shelf.backW = int(std::round(kPanelW * s));
    g_shelf.backH = int(std::round((kPanelPad * 2 + kHeaderH + kRowH * kShelfMax) * s));
    auto& dcomp = g_gfx.dcomp;
    if (FAILED(dcomp->CreateTargetForHwnd(g_shelf.hwnd, TRUE, &g_shelf.target)) ||
        FAILED(dcomp->CreateVisual(&g_shelf.root)) || FAILED(dcomp->CreateVisual(&g_shelf.tab)) ||
        FAILED(dcomp->CreateVisual(&g_shelf.panel)) || FAILED(dcomp->CreateVisual(&g_shelf.back)) ||
        FAILED(dcomp->CreateVisual(&g_shelf.chrome)) || FAILED(dcomp->CreateEffectGroup(&g_shelf.tabFx)) ||
        FAILED(dcomp->CreateEffectGroup(&g_shelf.panelFx)) || FAILED(dcomp->CreateEffectGroup(&g_shelf.backFx)) ||
        FAILED(dcomp->CreateTranslateTransform(&g_shelf.slide)) || FAILED(dcomp->CreateRectangleClip(&g_shelf.backClip)) ||
        FAILED(dcomp->CreateSurface(g_shelf.w, g_shelf.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                    &g_shelf.tabSurface)) ||
        FAILED(dcomp->CreateSurface(g_shelf.w, g_shelf.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                    &g_shelf.chromeSurface)) ||
        FAILED(dcomp->CreateSurface(UINT(g_shelf.backW), UINT(g_shelf.backH), DXGI_FORMAT_B8G8R8A8_UNORM,
                                    DXGI_ALPHA_MODE_PREMULTIPLIED, &g_shelf.backSurface))) {
        ReleaseShelfVisuals();
        return false;
    }
    auto make = [&](const wchar_t* family, DWRITE_FONT_WEIGHT weight, float size, DWRITE_TEXT_ALIGNMENT align,
                    ComPtr<IDWriteTextFormat>& out) {
        if (FAILED(g_gfx.dwrite->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                                  DWRITE_FONT_STRETCH_NORMAL, size, L"", &out)))
            return false;
        out->SetTextAlignment(align);
        out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        return true;
    };
    if (!make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_shelf.title) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING, g_shelf.row) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.0f * s, DWRITE_TEXT_ALIGNMENT_CENTER,
              g_shelf.count) ||
        !make(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_CENTER,
              g_shelf.glyph)) {
        ReleaseShelfVisuals();
        return false;
    }
    Layout();
    SetBackClip();
    g_shelf.back->SetContent(g_shelf.backSurface.Get());
    g_shelf.back->SetClip(g_shelf.backClip.Get());
    g_shelf.backFx->SetOpacity(0.0f);
    g_shelf.back->SetEffect(g_shelf.backFx.Get());
    g_shelf.chrome->SetContent(g_shelf.chromeSurface.Get());
    g_shelf.tab->SetContent(g_shelf.tabSurface.Get());
    g_shelf.tabFx->SetOpacity(0.0f);
    g_shelf.tab->SetEffect(g_shelf.tabFx.Get());
    g_shelf.panelFx->SetOpacity(0.0f);
    g_shelf.panel->SetEffect(g_shelf.panelFx.Get());
    g_shelf.panel->SetTransform(g_shelf.slide.Get());
    g_shelf.panel->AddVisual(g_shelf.back.Get(), FALSE, nullptr);
    g_shelf.panel->AddVisual(g_shelf.chrome.Get(), TRUE, g_shelf.back.Get());
    g_shelf.root->AddVisual(g_shelf.tab.Get(), FALSE, nullptr);
    g_shelf.root->AddVisual(g_shelf.panel.Get(), TRUE, g_shelf.tab.Get());
    g_shelf.target->SetRoot(g_shelf.root.Get());
    return true;
}

// A área que aceita o mouse e o arrasto: a aba, a faixa da borda (só arrastando) e o painel aberto.
void UpdateRegion() {
    const float s = g_shelf.s, m = 12 * s;
    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    auto add = [&](int l, int t, int r, int b) {
        HRGN part = CreateRectRgn(l, t, r, b);
        CombineRgn(rgn, rgn, part, RGN_OR);
        DeleteObject(part);
    };
    const auto& t = g_shelf.tabCard;
    add(int(t.left), int(t.top), g_shelf.w, int(t.bottom));
    if (g_shelf.dragging) add(g_shelf.w - int(std::round(kStripW * s)), 0, g_shelf.w, g_shelf.h);
    if (g_shelf.mode == ShelfMode::Open) {
        const auto& c = g_shelf.panelCard;
        add(int(c.left - m), int(c.top - m), g_shelf.w, int(c.bottom + m));
    }
    SetWindowRgn(g_shelf.hwnd, rgn, TRUE);  // A janela fica com a região.
}

// Mostra a aba (com itens, ou arrastando) no monitor dado; refaz os visuais se o monitor mudou.
bool EnsureShelfShown(HMONITOR monitor) {
    if (!EnsureGfx()) return false;
    if (LvGfxNew()) ReleaseShelfVisuals();  // Driver trocado ou reiniciado: o que era do dispositivo antigo morreu.
    RequestBorderless();
    const bool rebuilt = !g_shelf.root || g_shelf.monitor != monitor;
    if (rebuilt) {
        RefreshTheme();
        if (!BuildShelfVisuals(monitor)) return false;
    }
    Layout();
    if (rebuilt || g_shelf.mode == ShelfMode::Hidden) {
        SetWindowPos(g_shelf.hwnd, HWND_TOPMOST, g_shelf.work.right - g_shelf.w, g_shelf.work.top, g_shelf.w,
                     g_shelf.h, SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
    }
    if (g_shelf.mode == ShelfMode::Hidden) {
        g_shelf.mode = ShelfMode::Tab;
        RenderTab();
        if (auto a = Ease(0, 1, kShelfTabMs)) g_shelf.tabFx->SetOpacity(a.Get());
    }
    return true;
}

void HideShelf() {
    if (g_shelf.mode == ShelfMode::Hidden) return;
    if (auto a = Ease(1, 0, kShelfTabMs)) g_shelf.tabFx->SetOpacity(a.Get());
    if (g_shelf.mode == ShelfMode::Open) {
        if (auto a = Ease(1, 0, kShelfOutMs)) g_shelf.panelFx->SetOpacity(a.Get());
    }
    g_shelf.mode = ShelfMode::Hidden;
    g_gfx.dcomp->Commit();
    SetShelfStage(2, std::max(kShelfTabMs, kShelfOutMs) + 20);
}

void OpenPanel() {
    if (g_shelf.mode == ShelfMode::Open || !g_shelf.root) return;
    PruneShelf();
    Layout();
    SetBackClip();
    g_shelf.mode = ShelfMode::Open;
    g_shelf.hover = -1;
    StartCapture(g_shelf.monitor);
    g_shelf.blurTarget.Reset();
    RenderPanel();
    RenderShelfBack();
    UpdateRegion();
    const float slide = g_shelf.panelCard.right - g_shelf.panelCard.left + kEdgeGap * g_shelf.s;
    if (auto a = Ease(0, 1, kShelfInMs)) g_shelf.panelFx->SetOpacity(a.Get());
    if (auto a = Ease(slide, 0, kShelfInMs)) g_shelf.slide->SetOffsetX(a.Get());
    if (auto a = Ease(1, 0, kShelfTabMs)) g_shelf.tabFx->SetOpacity(a.Get());
    g_gfx.dcomp->Commit();
    if (!g_shelf.tracking) {
        TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, g_shelf.hwnd, 0};
        g_shelf.tracking = TrackMouseEvent(&tme) != FALSE;
    }
}

// Volta à aba (ou some, sem itens e sem arrasto).
void ClosePanel() {
    if (g_shelf.mode != ShelfMode::Open) return;
    g_shelf.closeAfterDrop = false;
    const float slide = g_shelf.panelCard.right - g_shelf.panelCard.left + kEdgeGap * g_shelf.s;
    if (auto a = Ease(1, 0, kShelfOutMs)) g_shelf.panelFx->SetOpacity(a.Get());
    if (auto a = Ease(0, slide, kShelfOutMs)) g_shelf.slide->SetOffsetX(a.Get());
    g_shelf.hover = -1;
    if (g_shelf.items.empty() && !g_shelf.dragging) {
        g_shelf.mode = ShelfMode::Tab;
        HideShelf();
        return;
    }
    g_shelf.mode = ShelfMode::Tab;
    Layout();
    RenderTab();
    if (auto a = Ease(0, 1, kShelfTabMs)) g_shelf.tabFx->SetOpacity(a.Get());
    UpdateRegion();
    g_gfx.dcomp->Commit();
    SetShelfStage(3, 5000);  // A captura fica uns segundos, para reabrir sem esperar o vidro.
}

// O estado sem o painel: aba se há itens ou arrasto; nada, se não.
void RefreshShelf() {
    if (g_shelf.mode == ShelfMode::Open) return;
    const bool want = (g_shelf.dragging || !g_shelf.items.empty()) && !LvFullScreen();
    if (!want) {
        HideShelf();
        return;
    }
    POINT pt{};
    GetCursorPos(&pt);
    const HMONITOR monitor = g_shelf.dragging ? MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY)
                                              : (g_shelf.monitor ? g_shelf.monitor : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY));
    if (!EnsureShelfShown(monitor)) return;
    RenderTab();
    UpdateRegion();
    g_gfx.dcomp->Commit();
}

bool AddShelfItems(IDataObject* data) {
    ComPtr<IShellItemArray> array;
    DWORD count = 0;
    if (FAILED(SHCreateShellItemArrayFromDataObject(data, IID_PPV_ARGS(&array))) || !array ||
        FAILED(array->GetCount(&count)))
        return false;
    bool added = false;
    for (DWORD i = 0; i < count; i++) {
        ComPtr<IShellItem> item;
        PWSTR path = nullptr, name = nullptr;
        if (FAILED(array->GetItemAt(i, &item)) || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) || !path)
            continue;
        ShelfItem entry;
        entry.path = path;
        CoTaskMemFree(path);
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) && name) {
            entry.name = name;
            CoTaskMemFree(name);
        } else {
            entry.name = entry.path.substr(entry.path.find_last_of(L'\\') + 1);
        }
        std::erase_if(g_shelf.items, [&](const ShelfItem& x) { return _wcsicmp(x.path.c_str(), entry.path.c_str()) == 0; });
        LoadItemIcon(entry, g_shelf.s);
        g_shelf.items.insert(g_shelf.items.begin(), std::move(entry));
        added = true;
    }
    if (g_shelf.items.size() > size_t(kShelfMax)) g_shelf.items.resize(size_t(kShelfMax));
    return added;
}

bool HasFiles(IDataObject* data) {
    ComPtr<IShellItemArray> array;
    DWORD count = 0;
    if (FAILED(SHCreateShellItemArrayFromDataObject(data, IID_PPV_ARGS(&array))) || !array ||
        FAILED(array->GetCount(&count)) || !count)
        return false;
    ComPtr<IShellItem> item;
    SFGAOF attrs = 0;
    return SUCCEEDED(array->GetItemAt(0, &item)) && SUCCEEDED(item->GetAttributes(SFGAO_FILESYSTEM, &attrs)) &&
           (attrs & SFGAO_FILESYSTEM);
}

// "Guardar na prateleira" no rótulo do arrasto (o Explorador desenha).
void SetDropLabel(IDataObject* data, bool show) {
    static const CLIPFORMAT format = CLIPFORMAT(RegisterClipboardFormatW(CFSTR_DROPDESCRIPTION));
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, sizeof(DROPDESCRIPTION));
    if (!mem) return;
    if (auto* d = static_cast<DROPDESCRIPTION*>(GlobalLock(mem))) {
        d->type = show ? DROPIMAGE_LINK : DROPIMAGE_INVALID;
        if (show) {
            lstrcpynW(d->szMessage, L"Guardar na %1", MAX_PATH);
            lstrcpynW(d->szInsert, L"prateleira", MAX_PATH);
        }
        GlobalUnlock(mem);
    }
    FORMATETC fe{format, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM sm{};
    sm.tymed = TYMED_HGLOBAL;
    sm.hGlobal = mem;
    if (FAILED(data->SetData(&fe, &sm, TRUE))) GlobalFree(mem);
}

class ShelfDropTarget final : public IDropTarget {
    LONG refs_ = 1;
    bool accept_ = false;
    ComPtr<IDropTargetHelper> helper_;
    DWORD Effect(DWORD allowed) const {
        if (!accept_) return DROPEFFECT_NONE;
        return (allowed & DROPEFFECT_LINK) ? DROPEFFECT_LINK : (allowed & DROPEFFECT_COPY) ? DROPEFFECT_COPY : DROPEFFECT_NONE;
    }

public:
    ShelfDropTarget() { CoCreateInstance(CLSID_DragDropHelper, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&helper_)); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** out) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *out = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ULONG(InterlockedIncrement(&refs_)); }
    ULONG STDMETHODCALLTYPE Release() override {
        const LONG n = InterlockedDecrement(&refs_);
        if (!n) delete this;
        return ULONG(n);
    }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data, DWORD, POINTL pt, DWORD* effect) override {
        try {
            accept_ = data && HasFiles(data);
            *effect = Effect(*effect);
            if (accept_) SetDropLabel(data, true);
            POINT p{pt.x, pt.y};
            if (helper_) helper_->DragEnter(g_shelf.hwnd, data, &p, *effect);
            if (accept_) {
                g_shelf.dropInside = true;
                OpenPanel();
            }
        } catch (...) {
            LvHandlerFailed(L"Prateleira: arrasto entrou", __LINE__, 0);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD, POINTL pt, DWORD* effect) override {
        *effect = Effect(*effect);
        POINT p{pt.x, pt.y};
        if (helper_) helper_->DragOver(&p, *effect);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override {
        try {
            if (helper_) helper_->DragLeave();
            g_shelf.dropInside = false;
            if (g_shelf.mode == ShelfMode::Open && !g_shelf.closeAfterDrop) ClosePanel();
        } catch (...) {
            LvHandlerFailed(L"Prateleira: arrasto saiu", __LINE__, 0);
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data, DWORD, POINTL pt, DWORD* effect) override {
        try {
            *effect = Effect(*effect);
            POINT p{pt.x, pt.y};
            if (helper_) helper_->Drop(data, &p, *effect);
            g_shelf.dropInside = false;
            if (accept_ && data) SetDropLabel(data, false);
            const bool added = accept_ && data && AddShelfItems(data);
            Wh_Log(L"Prateleira: soltou, guardou %d, itens %zu", int(added), g_shelf.items.size());
            if (added) {
                Layout();
                SetBackClip();
                g_shelf.blurTarget.Reset();
                RenderPanel();
                RenderShelfBack();
                UpdateRegion();
                g_gfx.dcomp->Commit();
            }
            // Fica aberto um instante, para ver o que entrou; depois volta à aba.
            g_shelf.closeAfterDrop = true;
            SetShelfStage(1, 1200);
        } catch (...) {
            LvHandlerFailed(L"Prateleira: soltar", __LINE__, 0);
        }
        return S_OK;
    }
};
ShelfDropTarget* g_shelfDrop = nullptr;

// Linha (0..n-1), -2 o X do topo, -1 nada.
int ShelfHit(POINT pt) {
    if (g_shelf.mode != ShelfMode::Open) return -1;
    const D2D1_RECT_F x = ShelfClearRect();
    if (!g_shelf.items.empty() && pt.x >= x.left && pt.x < x.right && pt.y >= x.top && pt.y < x.bottom) return -2;
    for (int i = 0; i < int(g_shelf.items.size()); i++) {
        const D2D1_RECT_F r = ShelfRowRect(i);
        if (pt.x >= r.left && pt.x < r.right && pt.y >= r.top && pt.y < r.bottom) return i;
    }
    return -1;
}

bool InPanel(POINT pt) {
    const auto& c = g_shelf.panelCard;
    return g_shelf.mode == ShelfMode::Open && pt.x >= c.left && pt.x < c.right && pt.y >= c.top && pt.y < c.bottom;
}

bool InTab(POINT pt) {
    const auto& t = g_shelf.tabCard;
    return pt.x >= t.left && pt.y >= t.top && pt.y < t.bottom;
}

void ShowInFolder(const std::wstring& path) {
    if (PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(path.c_str())) {
        SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        ILFree(pidl);
    }
}

// Arrastar um item para fora: só "mover" é permitido (o Explorador move e o Ctrl+Z desfaz).
void DragOut(int index) {
    if (index < 0 || index >= int(g_shelf.items.size())) return;
    const std::wstring path = g_shelf.items[size_t(index)].path;
    ComPtr<IShellItem> item;
    ComPtr<IDataObject> data;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item))) || !item ||
        FAILED(item->BindToHandler(nullptr, BHID_DataObject, IID_PPV_ARGS(&data))) || !data) {
        if (PruneShelf()) RenderPanel();
        return;
    }
    static const CLIPFORMAT preferred = CLIPFORMAT(RegisterClipboardFormatW(CFSTR_PREFERREDDROPEFFECT));
    if (HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, sizeof(DWORD))) {
        if (auto* v = static_cast<DWORD*>(GlobalLock(mem))) {
            *v = DROPEFFECT_MOVE;
            GlobalUnlock(mem);
        }
        FORMATETC fe{preferred, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM sm{};
        sm.tymed = TYMED_HGLOBAL;
        sm.hGlobal = mem;
        if (FAILED(data->SetData(&fe, &sm, TRUE))) GlobalFree(mem);
    }
    ClosePanel();  // Sai da frente enquanto o arquivo vai para a pasta.
    DWORD effect = DROPEFFECT_NONE;
    const HRESULT hr = SHDoDragDrop(g_shelf.hwnd, data.Get(), nullptr, DROPEFFECT_MOVE, &effect);
    Wh_Log(L"Prateleira: arrastou para fora hr=0x%08X efeito=%lu", unsigned(hr), effect);
    // O Explorador move em segundo plano: o item sai da lista quando o arquivo some (verificado a cada 1 s).
}

LRESULT CALLBACK ShelfWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (msg) {
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, g_shelf.mode == ShelfMode::Open)) return 0;
                RenderShelfBack();
                g_gfx.dcomp->Commit();
                return 0;
            case WM_LV_DRAG:
                g_shelf.dragging = wParam != 0;
                if (!g_shelf.dragging && g_shelf.mode == ShelfMode::Open && !g_shelf.closeAfterDrop) {
                    POINT pt{};
                    GetCursorPos(&pt);
                    ScreenToClient(hwnd, &pt);
                    if (!InPanel(pt)) ClosePanel();
                }
                RefreshShelf();
                if (g_shelf.mode == ShelfMode::Open) {
                    UpdateRegion();
                    g_gfx.dcomp->Commit();
                }
                return 0;
            case WM_NCHITTEST:
                return HTCLIENT;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_SETCURSOR:
                SetCursor(LoadCursorW(nullptr, IDC_ARROW));
                return TRUE;
            case WM_MOUSEMOVE: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (!g_shelf.tracking) {
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                    g_shelf.tracking = TrackMouseEvent(&tme) != FALSE;
                }
                if (g_shelf.mode == ShelfMode::Tab && InTab(pt)) {
                    OpenPanel();
                    return 0;
                }
                if (g_shelf.pressed >= 0 && (wParam & MK_LBUTTON)) {
                    if (std::abs(pt.x - g_shelf.pressPt.x) > GetSystemMetrics(SM_CXDRAG) ||
                        std::abs(pt.y - g_shelf.pressPt.y) > GetSystemMetrics(SM_CYDRAG)) {
                        const int index = g_shelf.pressed;
                        g_shelf.pressed = -1;
                        ReleaseCapture();
                        DragOut(index);
                    }
                    return 0;
                }
                const int hit = ShelfHit(pt);
                if (hit != g_shelf.hover && g_shelf.mode == ShelfMode::Open) {
                    g_shelf.hover = hit;
                    RenderPanel();
                    g_gfx.dcomp->Commit();
                }
                return 0;
            }
            case WM_MOUSELEAVE:
                g_shelf.tracking = false;
                if (g_shelf.mode == ShelfMode::Open && !g_shelf.dragging && g_shelf.pressed < 0 &&
                    !g_shelf.closeAfterDrop)
                    ClosePanel();
                return 0;
            case WM_LBUTTONDOWN: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                const int hit = ShelfHit(pt);
                if (hit >= 0) {
                    g_shelf.pressed = hit;
                    g_shelf.pressPt = pt;
                    SetCapture(hwnd);
                }
                return 0;
            }
            case WM_LBUTTONUP: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                const int pressed = g_shelf.pressed;
                g_shelf.pressed = -1;
                if (GetCapture() == hwnd) ReleaseCapture();
                const int hit = ShelfHit(pt);
                if (hit == -2) {
                    g_shelf.items.clear();  // Só a lista: os arquivos ficam onde estão.
                    ClosePanel();
                } else if (hit >= 0 && hit == pressed) {
                    ShowInFolder(g_shelf.items[size_t(hit)].path);
                }
                return 0;
            }
            case WM_MBUTTONUP: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                const int hit = ShelfHit(pt);
                if (hit >= 0) {
                    g_shelf.items.erase(g_shelf.items.begin() + hit);
                    if (g_shelf.items.empty()) {
                        ClosePanel();
                    } else {
                        Layout();
                        SetBackClip();
                        g_shelf.hover = ShelfHit(pt);
                        g_shelf.blurTarget.Reset();
                        RenderPanel();
                        RenderShelfBack();
                        UpdateRegion();
                        g_gfx.dcomp->Commit();
                    }
                }
                return 0;
            }
            case WM_DISPLAYCHANGE:
            case WM_DPICHANGED:
            case WM_SETTINGCHANGE:  // A barra de tarefas mudou de tamanho (área de trabalho nova).
                if (msg == WM_SETTINGCHANGE && wParam != SPI_SETWORKAREA) break;
                StopCapture();
                ShowWindow(hwnd, SW_HIDE);
                ReleaseShelfVisuals();
                RefreshShelf();
                return 0;
        }
    } catch (...) {
        LvHandlerFailed(L"Prateleira: janela", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void OnShelfTimer() {
    switch (g_shelf.timerStage) {
        case 1:  // Depois de soltar: volta à aba, se o ponteiro não está no painel.
            g_shelf.closeAfterDrop = false;
            if (g_shelf.mode == ShelfMode::Open) {
                POINT pt{};
                GetCursorPos(&pt);
                ScreenToClient(g_shelf.hwnd, &pt);
                if (!InPanel(pt) || g_shelf.dragging) ClosePanel();
            }
            break;
        case 2:  // A saída acabou.
            if (g_shelf.mode != ShelfMode::Hidden) break;
            ShowWindow(g_shelf.hwnd, SW_HIDE);
            SetShelfStage(3, 5000);
            break;
        case 3:
            if (g_shelf.mode != ShelfMode::Open) StopCapture();
            g_shelf.timerStage = 0;
            break;
    }
}

void OnShelfTick() {
    if (g_shelf.items.empty() && g_shelf.mode == ShelfMode::Hidden) return;
    const bool pruned = PruneShelf();
    if (g_shelf.mode == ShelfMode::Open) {
        if (pruned) {
            if (g_shelf.items.empty() && !g_shelf.dragging) {
                ClosePanel();
                return;
            }
            Layout();
            SetBackClip();
            g_shelf.blurTarget.Reset();
            RenderPanel();
            RenderShelfBack();
            UpdateRegion();
            g_gfx.dcomp->Commit();
        }
        return;
    }
    RefreshShelf();  // Também some/volta com um jogo em tela cheia.
}

void ShelfThread() {
    if (FAILED(OleInitialize(nullptr))) return;
    g_shelfThreadId = GetCurrentThreadId();
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = ShelfWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kShelfClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                                    WS_EX_NOREDIRECTIONBITMAP,
                                kShelfClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
        g_shelfThreadId = 0;
        OleUninitialize();
        return;
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
    SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
    BOOL noTransitions = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTransitions, sizeof(noTransitions));
    g_shelf.hwnd = hwnd;
    g_shelfDrop = new ShelfDropTarget();
    if (FAILED(RegisterDragDrop(hwnd, g_shelfDrop))) Wh_Log(L"Prateleira: RegisterDragDrop falhou");
    // Um Explorer com menos privilégio que o processo que arrasta também pode soltar aqui.
    ChangeWindowMessageFilterEx(hwnd, WM_LV_DRAG, MSGFLT_ALLOW, nullptr);
    g_shelf.timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_shelf.tick = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    // O relógio de 1 s (um arquivo que sumiu, um jogo em tela cheia) só anda com alguma coisa na prateleira.
    bool ticking = false;
    g_osdWnd = hwnd;
    HANDLE waits[3] = {g_shelfQuit, g_shelf.timer, g_shelf.tick};
    for (;;) {
        const DWORD r = MsgWaitForMultipleObjectsEx(3, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        try {
            if (r == WAIT_OBJECT_0 + 1) OnShelfTimer();
            else if (r == WAIT_OBJECT_0 + 2) OnShelfTick();
        } catch (...) {
            LvHandlerFailed(L"Prateleira: tempo", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        const bool tick = !g_shelf.items.empty() || g_shelf.mode != ShelfMode::Hidden;
        if (tick == ticking) continue;
        ticking = tick;
        LARGE_INTEGER due;
        due.QuadPart = -10000000LL;
        if (tick) SetWaitableTimer(g_shelf.tick, &due, 1000, nullptr, nullptr, FALSE);
        else CancelWaitableTimer(g_shelf.tick);
    }
    g_osdWnd = nullptr;
    RevokeDragDrop(hwnd);
    g_shelfDrop->Release();
    g_shelfDrop = nullptr;
    StopCapture();
    g_shelf.items.clear();
    ReleaseShelfVisuals();
    // Without the Commit the removals wait in the compositor, and the whole graphics device stays alive (P-047). If something
    // still holds the device it stays, on purpose: dying inside FreeLibrary would hang Explorer (P-048).
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();
    ID3D11Device* gpu = g_gfx.d3d.Get();
    if (gpu) gpu->AddRef();
    g_gfx = Gfx{};
    if (gpu && (gpu->AddRef(), gpu->Release()) == 1) gpu->Release();
    DestroyWindow(hwnd);
    CloseHandle(g_shelf.timer);
    CloseHandle(g_shelf.tick);
    g_shelf.timer = g_shelf.tick = nullptr;
    g_shelf.hwnd = nullptr;
    UnregisterClassW(kShelfClass, wc.hInstance);
    g_shelfThreadId = 0;
    OleUninitialize();
}

void StartShelf() {
    if (g_shelfThread || !g_set.shelf) return;
    // Um só Explorer tem a prateleira (pastas em processo separado também carregam o mod).
    g_shelfMutex = CreateMutexW(nullptr, FALSE, L"Local\\lv-shelf");
    if (!g_shelfMutex) return;
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(g_shelfMutex);
        g_shelfMutex = nullptr;
        return;
    }
    g_shelfQuit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_shelfThread = LvThread(L"Prateleira", [] { ShelfThread(); });
}

void StopShelf() {
    if (g_shelfQuit) SetEvent(g_shelfQuit);
    if (g_shelfThread) {
        WaitForSingleObject(g_shelfThread, 5000);
        CloseHandle(g_shelfThread);
        g_shelfThread = nullptr;
    }
    if (g_shelfQuit) CloseHandle(g_shelfQuit);
    g_shelfQuit = nullptr;
    if (g_shelfMutex) {
        CloseHandle(g_shelfMutex);
        g_shelfMutex = nullptr;
    }
}
// ==== fim da Prateleira =======================================================

void LoadSettings() {
    g_set.winV = Wh_GetIntSetting(L"winV") != 0;
    g_set.images = Wh_GetIntSetting(L"images") != 0;
    g_set.files = Wh_GetIntSetting(L"files") != 0;
    g_set.maxItems = std::clamp(Wh_GetIntSetting(L"maxItems"), 1, 500);
    g_set.shelf = Wh_GetIntSetting(L"shelf") != 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_dir = Expand(L"%LOCALAPPDATA%\\lv-clipboard\\");
    if (g_dir.empty()) return FALSE;
    CreateDirectoryW(g_dir.c_str(), nullptr);
    g_fmtPng = RegisterClipboardFormatW(L"PNG");
    g_fmtOwn = RegisterClipboardFormatW(L"LvClipboardOwn");
    g_fmtExclude = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    g_fmtHistory = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
    g_fmtIgnore = RegisterClipboardFormatW(L"Clipboard Viewer Ignore");
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_keyStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, ListenerThread, nullptr, 0, &g_threadId);
    if (!g_thread) return FALSE;
    // Prateleira: todo Explorer avisa quando um arrasto começa e acaba.
    if (void* doDragDrop = reinterpret_cast<void*>(GetProcAddress(LoadLibraryW(L"ole32.dll"), "DoDragDrop")))
        Wh_SetFunctionHook(doDragDrop, reinterpret_cast<void*>(DoDragDrop_Hook),
                           reinterpret_cast<void**>(&g_doDragDropOriginal));
    return TRUE;
}

void Wh_ModAfterInit() {
    StartShelf();
}

void Wh_ModUninit() {
    StopShelf();
    if (g_thread) {
        SetEvent(g_stop);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    LvGlassJoinAccess();  // The shared glass's access request may still be waiting (shared/lv-vidro.h).
    if (g_stop) CloseHandle(g_stop);
    if (g_keyStop) CloseHandle(g_keyStop);
    g_stop = g_keyStop = nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_set.shelf) StartShelf();
    else StopShelf();
    if (g_threadId) PostThreadMessageW(g_threadId, WM_LV_SETTINGS, 0, 0);
}
