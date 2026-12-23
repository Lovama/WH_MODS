// ==WindhawkMod==
// @id              night-lv
// @name            Noite (lv)
// @description     Win+Alt+N: apaga a tela com o PC ligado e trabalhando, e um volume máximo que nenhum filme passa, com um botão para ouvi-lo
// @version         1.0.4
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @compilerOptions -luser32 -lole32 -ladvapi32 -luuid -lshell32 -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -loleaut32 -lruntimeobject -ldxva2
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Noite (lv)

**Win+Alt+N** abre um painel de vidro no canto, com duas coisas para a noite.

- **Apagar a tela:** a tela fica preta e o brilho do monitor vai a zero, mas o PC
  continua ligado e trabalhando: downloads, conversões, um assistente no
  computador. Enquanto isso o Windows não apaga a tela nem suspende sozinho.
  Mexer no mouse ou apertar uma tecla acende na hora. Se foi só um esbarrão, a
  tela apaga de novo depois de 1 minuto.
- **Volume máximo:** as falas ficam no volume de sempre e as explosões são
  seguradas no máximo que você escolher. **Ouvir o máximo** toca um som
  exatamente nesse volume: é o mais alto que vai sair. O seu volume do Windows
  não muda.

## O que saber

- O volume é segurado centésimos de segundo depois de o som alto começar: o
  primeiro instante de um estrondo pode passar um pouco.
- Vale para o aparelho de som padrão. Um player em modo exclusivo ou que manda
  o som para um receiver (Dolby, DTS) fala direto com o aparelho e escapa.
- Sem nada tocando e com a tela acesa, o mod fica parado.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: winAltN
  $name: Atalho do painel
  $name:en: Panel shortcut
  $options:
  - winAltN: Win+Alt+N
  - ctrlAltN: Ctrl+Alt+N
  - none: Nenhum
  $options:en:
  - winAltN: Win+Alt+N
  - ctrlAltN: Ctrl+Alt+N
  - none: None
- dim: true
  $name: Zerar o brilho do monitor com a tela apagada
  $name:en: Set the monitor's brightness to zero while the screen is off
  $description: Pelo cabo (DDC/CI). O brilho de antes volta ao acender
  $description:en: Through the cable (DDC/CI). The previous brightness comes back
- again: 60
  $name: Apagar de novo depois de um esbarrão (segundos)
  $name:en: Go dark again after an accidental touch (seconds)
  $description: 0 acende e encerra a noite no primeiro toque
  $description:en: 0 ends the night at the first touch
*/
// ==/WindhawkModSettings==

#include <initguid.h>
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
#include <windows.h>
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
#include <audioclient.h>
#include <audiopolicy.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi1_2.h>
#include <endpointvolume.h>
#include <inspectable.h>
#include <mmdeviceapi.h>
#include <physicalmonitorenumerationapi.h>
#include <lowlevelmonitorconfigurationapi.h>
#include <windowsx.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <functional>
#include <map>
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

std::atomic<HWND> g_osdWnd{nullptr};
constexpr UINT WM_LV_FRAME = WM_APP + 0x710;
constexpr const wchar_t* kLvGlassThread = L"Noite: permissão do vidro";
constexpr const wchar_t* kLvGlassLog = L"painel da noite: a captura do vidro falhou";
constexpr bool kLvCaptureWithFrame = false;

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
// ==lv-shared lv-cartao== (tools/shared.py copia shared/lv-cartao.h; editar lá, não aqui)
// Um cartão de vidro pronto, para um mod que só quer mostrar um: janela sem foco, sombra, borda, vidro ao vivo
// (peça lv-vidro, que vem antes), entrar e sair (devagar-rápido-devagar e 8 px), uma faixa animada pelo relógio do DWM,
// textos. O mod preenche os campos, chama Create na linha dele, e o laço de mensagens dela cuida do resto:
//   g_card.width = 320; g_card.height = 64; g_card.place = ...; g_card.draw = ...; g_card.mouse = ...;
//   if (g_card.Create(L"LvMeuCartao")) { g_card.Open(); ... g_card.Redraw(); ... g_card.Close(); ... g_card.Destroy(); }
// Fechado há 5 s ele solta a captura e a GPU. Medidas em dip; `s` é a escala do monitor. Precisa de <functional>,
// <map>, <windowsx.h>, <dwmapi.h> e <dwrite.h>.
struct LvCard {
    float width = 320, height = 64, radius = 8;
    std::function<POINT(const MONITORINFO& monitor, SIZE card, float s)> place;  // O canto do cartão, na tela.
    std::function<void(LvCard& card)> draw;                                      // O conteúdo (dentro de BeginDraw).
    std::function<void(UINT msg, WPARAM wParam, D2D1_POINT_2F at)> mouse;         // `at` em dip, a partir do cartão.
    std::function<LRESULT(UINT msg, WPARAM wParam, LPARAM lParam)> other;         // As mensagens do mod (WM_APP em diante, WM_TIMER).

    HWND hwnd = nullptr;
    float s = 1;
    bool open = false;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<ID2D1SolidColorBrush> brush;

    static constexpr float kMargin = 28;
    static constexpr double kInMs = 200, kOutMs = 240;
    static constexpr UINT_PTR kEndTimer = 0x4C01, kFreeTimer = 0x4C02, kAskTimer = 0x4C03;

    bool Create(const wchar_t* className) {
        cls = className;
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = Proc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = cls;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        RegisterClassExW(&wc);
        hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                                   WS_EX_NOREDIRECTIONBITMAP,
                               cls, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, this);
        if (!hwnd) return false;
        SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
        SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
        SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
        SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
        BOOL off = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &off, sizeof(off));
        g_osdWnd = hwnd;
        return true;
    }

    void Destroy() {
        if (!hwnd) return;
        g_osdWnd = nullptr;
        LetGo();
        DestroyWindow(hwnd);
        hwnd = nullptr;
        UnregisterClassW(cls, GetModuleHandleW(nullptr));
    }

    bool Open(HMONITOR monitor) {
        if (!hwnd || !EnsureGfx()) return false;
        if (LvGfxNew()) Free();
        RequestBorderless();
        KillTimer(hwnd, kEndTimer);
        KillTimer(hwnd, kFreeTimer);
        RefreshTheme();
        MONITORINFO mi{sizeof(mi)};
        if (!GetMonitorInfoW(monitor, &mi) || !Build(monitor)) return false;
        const SIZE size{LONG(card.right - card.left), LONG(card.bottom - card.top)};
        const POINT at = place ? place(mi, size, s) : POINT{mi.rcWork.left, mi.rcWork.top};
        const bool visible = opTo > 0 || IsWindowVisible(hwnd);
        if (!visible) {
            backShown = false;
            backFx->SetOpacity(0.0f);
            blurTarget.Reset();
        }
        open = true;
        Chrome();
        SetWindowPos(hwnd, HWND_TOPMOST, at.x - int(card.left), at.y - int(card.top), w, h,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
        StartCapture(monitor);
        Back();
        Fade(1, kInMs);
        g_gfx.dcomp->Commit();
        // A permissão da captura (só a primeira vez no processo) ainda não chegou: o vidro entra quando chegar.
        if (g_borderless < 2) SetTimer(hwnd, kAskTimer, 30, nullptr);
        return true;
    }

    void Close() {
        if (!open) return;
        open = false;
        if (GetCapture() == hwnd) ReleaseCapture();
        Fade(0, kOutMs);
        g_gfx.dcomp->Commit();
        SetTimer(hwnd, kEndTimer, UINT(opMs) + 20, nullptr);
    }

    void Redraw() {
        if (!open || !root) return;
        Chrome();
        g_gfx.dcomp->Commit();
    }

    // A faixa: um retângulo (dip, no cartão) de uma cor só, preenchido de `from` a `to` (0 a 1) em `ms`, sem acordar
    // ninguém. ms 0: agora.
    void Strip(D2D1_RECT_F r, UINT32 rgb, double from, double to, double ms) {
        if (!root) return;
        const int sw = std::max(1, int(std::round((r.right - r.left) * s))), sh = std::max(1, int(std::round((r.bottom - r.top) * s)));
        if (sw != stripW || sh != stripH || rgb != stripRgb) {
            strip.Reset();
            if (FAILED(g_gfx.dcomp->CreateSurface(sw, sh, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &strip))) return;
            stripW = sw;
            stripH = sh;
            stripRgb = rgb;
            auto bmp = TargetBitmap(sw, sh);
            if (!bmp) return;
            auto& c = g_gfx.res;
            c->SetTarget(bmp.Get());
            c->BeginDraw();
            c->SetTransform(D2D1::Matrix3x2F::Identity());
            c->Clear(Rgba(rgb));
            c->EndDraw();
            c->SetTarget(nullptr);
            Present(strip.Get(), bmp.Get());
            stripVisual->SetContent(strip.Get());
            stripVisual->SetClip(stripClip.Get());
            stripClip->SetLeft(0.0f);
            stripClip->SetTop(0.0f);
            stripClip->SetBottom(float(sh));
            Round(stripClip.Get(), sh / 2.0f);
        }
        stripVisual->SetOffsetX(std::round(card.left + r.left * s));
        stripVisual->SetOffsetY(std::round(card.top + r.top * s));
        ComPtr<IDCompositionAnimation> a;
        if (ms > 0 && SUCCEEDED(g_gfx.dcomp->CreateAnimation(&a))) {
            a->AddCubic(0, float(from * sw), float((to - from) * sw * 1000 / ms), 0, 0);
            a->End(ms / 1000, float(to * sw));
            stripClip->SetRight(a.Get());
        } else {
            stripClip->SetRight(float(to * sw));
        }
        g_gfx.dcomp->Commit();
    }
    void NoStrip() {
        if (!root || !strip) return;
        stripClip->SetRight(0.0f);
        g_gfx.dcomp->Commit();
    }

    // Só dentro de `draw`. Medidas em dip, a partir do canto do cartão.
    D2D1_RECT_F At(D2D1_RECT_F r) const {
        return {card.left + r.left * s, card.top + r.top * s, card.left + r.right * s, card.top + r.bottom * s};
    }
    enum { Left, Center, Right };
    void Text(const std::wstring& text, D2D1_RECT_F r, float size, D2D1_COLOR_F color, bool bold = false, int align = Left,
              bool icon = false) {
        auto& f = formats[int(size * 10) * 16 + int(bold) + align * 2 + int(icon) * 8];
        if (!f) {
            if (FAILED(g_gfx.dwrite->CreateTextFormat((icon ? g_gfx.iconFamily : g_gfx.textFamily).c_str(), nullptr,
                                                      bold ? DWRITE_FONT_WEIGHT_SEMI_BOLD : DWRITE_FONT_WEIGHT_NORMAL,
                                                      DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, size * s, L"", &f)))
                return;
            f->SetTextAlignment(align == Center ? DWRITE_TEXT_ALIGNMENT_CENTER
                                : align == Right ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        }
        r = At(r);
        ComPtr<IDWriteTextLayout> layout;
        if (text.empty() || FAILED(g_gfx.dwrite->CreateTextLayout(text.c_str(), UINT32(text.size()), f.Get(), r.right - r.left,
                                                                  r.bottom - r.top, &layout)))
            return;
        if (!icon) {
            ComPtr<IDWriteTypography> digits;  // Algarismos da mesma largura: a contagem não treme.
            if (SUCCEEDED(g_gfx.dwrite->CreateTypography(&digits))) {
                digits->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
                layout->SetTypography(digits.Get(), {0, UINT32(text.size())});
            }
            DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            ComPtr<IDWriteInlineObject> dots;
            g_gfx.dwrite->CreateEllipsisTrimmingSign(f.Get(), &dots);
            layout->SetTrimming(&trim, dots.Get());
        }
        brush->SetColor(color);
        dc->DrawTextLayout({r.left, r.top}, layout.Get(), brush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
    void Box(D2D1_RECT_F r, float round, D2D1_COLOR_F color) {
        brush->SetColor(color);
        dc->FillRoundedRectangle({At(r), round * s, round * s}, brush.Get());
    }

private:
    const wchar_t* cls = nullptr;
    int w = 0, h = 0, stripW = 0, stripH = 0;
    UINT32 stripRgb = 0;
    float builtW = 0, builtH = 0, builtR = 0;
    D2D1_RECT_F card{};
    HMONITOR monitor = nullptr;
    bool backShown = false;
    double opFrom = 0, opTo = 0, opMs = 1;
    LARGE_INTEGER opStart{};
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, chrome, stripVisual;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx;
    ComPtr<IDCompositionTranslateTransform> slide;
    ComPtr<IDCompositionRectangleClip> backClip, stripClip;
    ComPtr<IDCompositionSurface> backSurface, chromeSurface, strip;
    ComPtr<ID2D1Bitmap1> blurTarget, frame;
    std::map<int, ComPtr<IDWriteTextFormat>> formats;

    static void Round(IDCompositionRectangleClip* c, float r) {
        c->SetTopLeftRadiusX(r); c->SetTopLeftRadiusY(r); c->SetTopRightRadiusX(r); c->SetTopRightRadiusY(r);
        c->SetBottomLeftRadiusX(r); c->SetBottomLeftRadiusY(r); c->SetBottomRightRadiusX(r); c->SetBottomRightRadiusY(r);
    }

    static bool Glass() { return g_borderless == 2 && g_gfx.blur; }

    void Free() {
        dc.Reset(); brush.Reset();
        target.Reset(); root.Reset(); back.Reset(); chrome.Reset(); stripVisual.Reset();
        rootFx.Reset(); backFx.Reset(); slide.Reset(); backClip.Reset(); stripClip.Reset();
        backSurface.Reset(); chromeSurface.Reset(); strip.Reset(); blurTarget.Reset(); frame.Reset();
        formats.clear();
        stripW = stripH = 0;
        monitor = nullptr;
        opFrom = opTo = 0;
        opMs = 1;
    }

    // Solta a captura e a GPU. Sem o Commit o compositor guarda as remoções pendentes e nada morre: cada abertura
    // deixava uma placa inteira viva (medido em 22/12: 209 referências e 20 a 42 linhas do driver por vez).
    void LetGo() {
        StopCapture();
        Free();
        if (g_gfx.dcomp) g_gfx.dcomp->Commit();
        g_gfx = Gfx{};
    }

    bool Build(HMONITOR wanted) {
        UINT dx = 96, dy = 96;
        using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
        static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
            GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
        if (getDpi) getDpi(wanted, 0, &dx, &dy);
        const float scale = dx / 96.0f;
        if (root && monitor == wanted && scale == s && builtW == width && builtH == height && builtR == radius) return true;
        Free();
        s = scale;
        monitor = wanted;
        builtW = width;
        builtH = height;
        builtR = radius;
        const float m = std::round(kMargin * s), cw = std::round(width * s), ch = std::round(height * s);
        w = int(cw + 2 * m);
        h = int(ch + 2 * m);
        card = {m, m, m + cw, m + ch};
        auto& d = g_gfx.dcomp;
        const auto surface = [&](int sw, int sh, ComPtr<IDCompositionSurface>& out) {
            return SUCCEEDED(d->CreateSurface(sw, sh, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &out));
        };
        if (FAILED(d->CreateTargetForHwnd(hwnd, TRUE, &target)) || FAILED(d->CreateVisual(&root)) ||
            FAILED(d->CreateVisual(&back)) || FAILED(d->CreateVisual(&chrome)) || FAILED(d->CreateVisual(&stripVisual)) ||
            FAILED(d->CreateEffectGroup(&rootFx)) || FAILED(d->CreateEffectGroup(&backFx)) ||
            FAILED(d->CreateTranslateTransform(&slide)) || FAILED(d->CreateRectangleClip(&backClip)) ||
            FAILED(d->CreateRectangleClip(&stripClip)) || !surface(w, h, chromeSurface) || !surface(int(cw), int(ch), backSurface)) {
            Free();
            return false;
        }
        const float r = radius * s;
        auto* c = backClip.Get();
        c->SetLeft(0.0f); c->SetTop(0.0f); c->SetRight(cw); c->SetBottom(ch);
        Round(c, r);
        back->SetOffsetX(card.left);
        back->SetOffsetY(card.top);
        back->SetContent(backSurface.Get());
        back->SetClip(c);
        backFx->SetOpacity(0.0f);
        back->SetEffect(backFx.Get());
        backShown = false;
        chrome->SetContent(chromeSurface.Get());
        rootFx->SetOpacity(0.0f);
        root->SetEffect(rootFx.Get());
        root->SetTransform(slide.Get());
        root->AddVisual(back.Get(), FALSE, nullptr);
        root->AddVisual(chrome.Get(), TRUE, back.Get());
        root->AddVisual(stripVisual.Get(), TRUE, chrome.Get());
        target->SetRoot(root.Get());
        return true;
    }

    // Sombra, véu e bordas uma vez por tamanho; o conteúdo por cima, a cada mudança.
    void Chrome() {
        auto& c = g_gfx.res;
        const D2D1_ROUNDED_RECT shape{card, radius * s, radius * s};
        if (!frame) {
            auto shapeBmp = TargetBitmap(w, h);
            frame = TargetBitmap(w, h);
            if (!shapeBmp || !frame) return;
            ComPtr<ID2D1SolidColorBrush> b;
            c->CreateSolidColorBrush(Rgba(0), &b);
            c->SetTarget(shapeBmp.Get());
            c->BeginDraw();
            c->SetTransform(D2D1::Matrix3x2F::Identity());
            c->Clear(D2D1::ColorF(0, 0, 0, 0));
            c->FillRoundedRectangle(shape, b.Get());
            c->EndDraw();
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
            c->SetTarget(frame.Get());
            c->BeginDraw();
            c->Clear(D2D1::ColorF(0, 0, 0, 0));
            if (outside && g_gfx.shadowWide && g_gfx.shadowNear) {
                c->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), outside.Get()), nullptr);
                const auto shadow = [&](ID2D1Effect* fx, float sigma, float dark, float down) {
                    fx->SetInput(0, shapeBmp.Get());
                    fx->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, sigma * s);
                    fx->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, dark));
                    c->DrawImage(fx, D2D1::Point2F(0, down * s));
                    fx->SetInput(0, nullptr);
                };
                shadow(g_gfx.shadowWide.Get(), 9.0f, 0.46f, 6);
                shadow(g_gfx.shadowNear.Get(), 1.5f, 0.30f, 1);
                c->PopLayer();
            }
            c->EndDraw();
            c->SetTarget(nullptr);
        }
        auto bmp = TargetBitmap(w, h);
        if (!bmp) return;
        c->SetTarget(bmp.Get());
        c->BeginDraw();
        c->SetTransform(D2D1::Matrix3x2F::Identity());
        c->Clear(D2D1::ColorF(0, 0, 0, 0));
        c->DrawBitmap(frame.Get());
        brush.Reset();
        c->CreateSolidColorBrush(Glass() ? Rgba(g_glass.tint, g_glass.veil) : Rgba(0x1C1C1C, 0.97f), &brush);
        c->FillRoundedRectangle(shape, brush.Get());
        const auto line = [&](float in, ID2D1Brush* b) {
            c->DrawRoundedRectangle({{card.left + in, card.top + in, card.right - in, card.bottom - in}, radius * s - in + 0.5f,
                                     radius * s - in + 0.5f}, b, 1.0f);
        };
        brush->SetColor(Rgba(0, 0.55f));
        line(0.5f, brush.Get());
        const D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.15f)}, {0.35f, Rgba(0xFFFFFF, 0.07f)}, {1.0f, Rgba(0xFFFFFF, 0.045f)}};
        ComPtr<ID2D1GradientStopCollection> all;
        ComPtr<ID2D1LinearGradientBrush> edge;
        c->CreateGradientStopCollection(stops, 3, &all);
        if (all) c->CreateLinearGradientBrush({{0, card.top}, {0, card.bottom}}, all.Get(), &edge);
        if (edge) line(1.5f, edge.Get());
        dc = c;
        if (draw) draw(*this);
        c->EndDraw();
        c->SetTarget(nullptr);
        Present(chromeSurface.Get(), bmp.Get());
    }

    void Back() {
        if (!Glass() || !backSurface || !g_cap.valid || !g_cap.lastBitmap) return;
        const int cw = int(card.right - card.left), ch = int(card.bottom - card.top);
        if (!blurTarget) blurTarget = TargetBitmap(cw, ch);
        if (!blurTarget) return;
        RECT wr{};
        GetWindowRect(hwnd, &wr);
        const RECT& mon = g_cap.monRect;
        const float sigma = g_glass.blur * s, pad = 3 * sigma;
        const float left = wr.left + card.left - mon.left, top = wr.top + card.top - mon.top;
        const D2D1_RECT_F crop{std::max(0.0f, left - pad), std::max(0.0f, top - pad),
                               std::min(float(mon.right - mon.left), left + cw + pad), std::min(float(mon.bottom - mon.top), top + ch + pad)};
        auto& c = g_gfx.res;
        g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
        g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
        LvGlassUse(hwnd, crop);
        g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
        c->SetTarget(blurTarget.Get());
        c->BeginDraw();
        c->SetTransform(D2D1::Matrix3x2F::Identity());
        c->Clear(D2D1::ColorF(0x121212));
        c->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
        c->EndDraw();
        c->SetTarget(nullptr);
        g_gfx.crop->SetInput(0, nullptr);
        Present(backSurface.Get(), blurTarget.Get());
        if (!backShown) {
            backShown = true;
            if (auto a = Ease(0, 1, 160)) backFx->SetOpacity(a.Get());
        }
    }

    void Fade(double to, double ms) {
        const double from = opFrom + (opTo - opFrom) * EaseInOut(SinceMs(opStart) / opMs), rise = 8.0 * s;
        opFrom = from;
        opTo = to;
        opMs = ms * std::max(0.25, std::abs(to - from));
        QueryPerformanceCounter(&opStart);
        if (auto a = Ease(from, to, opMs)) rootFx->SetOpacity(a.Get());
        if (auto a = Ease(rise * (1 - from), rise * (1 - to), opMs)) slide->SetOffsetY(a.Get());
    }

    LRESULT On(UINT msg, WPARAM wParam, LPARAM lParam) {
        POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
        switch (msg) {
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, IsWindowVisible(hwnd)) || !root) return 0;
                Back();
                g_gfx.dcomp->Commit();
                return 0;
            case WM_NCHITTEST:
                ScreenToClient(hwnd, &pt);
                return open && pt.x >= card.left && pt.x < card.right && pt.y >= card.top && pt.y < card.bottom ? HTCLIENT
                                                                                                              : HTTRANSPARENT;
            case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
            case WM_MOUSEWHEEL: ScreenToClient(hwnd, &pt); [[fallthrough]];
            case WM_MOUSEMOVE: case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_RBUTTONUP: case WM_MBUTTONUP: {
                if (msg == WM_MOUSEMOVE) {
                    TRACKMOUSEEVENT leave{sizeof(leave), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&leave);
                }
                if (open && mouse) mouse(msg, wParam, {(pt.x - card.left) / s, (pt.y - card.top) / s});
                return 0;
            }
            case WM_MOUSELEAVE:
                if (open && mouse) mouse(msg, wParam, {-1, -1});
                return 0;
            case WM_TIMER:
                if (wParam == kEndTimer) {
                    KillTimer(hwnd, kEndTimer);
                    if (open) return 0;
                    ShowWindow(hwnd, SW_HIDE);
                    SetTimer(hwnd, kFreeTimer, 5000, nullptr);
                    return 0;
                }
                if (wParam == kAskTimer) {
                    if (g_borderless < 2 && open) return 0;
                    KillTimer(hwnd, kAskTimer);
                    if (open && StartCapture(monitor)) Redraw();
                    return 0;
                }
                if (wParam == kFreeTimer) {
                    KillTimer(hwnd, kFreeTimer);
                    if (open) return 0;
                    LetGo();
                    SetProcessWorkingSetSize(GetCurrentProcess(), SIZE_T(-1), SIZE_T(-1));
                    return 0;
                }
                break;
            case WM_DISPLAYCHANGE: case WM_DPICHANGED:
                if (!root) return 0;
                StopCapture();
                open = false;
                ShowWindow(hwnd, SW_HIDE);
                Free();
                SetTimer(hwnd, kFreeTimer, 5000, nullptr);
                return 0;
        }
        return other ? other(msg, wParam, lParam) : DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    static LRESULT CALLBACK Proc(HWND h, UINT msg, WPARAM wParam, LPARAM lParam) {
        if (msg == WM_NCCREATE) {
            SetWindowLongPtrW(h, GWLP_USERDATA, LONG_PTR(reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams));
            return DefWindowProcW(h, msg, wParam, lParam);
        }
        auto* me = reinterpret_cast<LvCard*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        if (!me || me->hwnd != h) return DefWindowProcW(h, msg, wParam, lParam);
        try {
            return me->On(msg, wParam, lParam);
        } catch (...) {
            LvHandlerFailed(L"cartão", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
        }
        return DefWindowProcW(h, msg, wParam, lParam);
    }
};
// ==/lv-shared lv-cartao==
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

namespace {

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;
HANDLE g_stop = nullptr, g_change = nullptr, g_worker = nullptr;

int g_hotkey = 1, g_again = 60;  // g_hotkey: 0 none, 1 Win+Alt+N, 2 Ctrl+Alt+N.
bool g_dim = true;

void LoadSettings() {
    PCWSTR key = Wh_GetStringSetting(L"hotkey");
    g_hotkey = !wcscmp(key, L"none") ? 0 : !wcscmp(key, L"ctrlAltN") ? 2 : 1;
    Wh_FreeStringSetting(key);
    g_dim = Wh_GetIntSetting(L"dim");
    g_again = std::clamp(Wh_GetIntSetting(L"again"), 0, 3600);
}

////////////////////////////////////////////////////////////////////////////////
// The sound. The limiter listens to what goes to the speakers (a loopback, which wakes this thread only while something
// plays) and lowers the *channel* volumes of each program's session: the volume of Windows and the mixer stay as they
// are. Measured 22/12: the loopback is after the sessions' volumes and before the volume of Windows, and a new channel
// volume is heard in the next 10 to 20 ms.

double g_burst = 10;                // The most a sudden noise can pass the maximum, before it is held (20 dB). Less
                                    // than that would lower the voices too, all the time.
constexpr double kHoldMs = 700;     // Loud scenes come in a row: no pumping between two shots.
constexpr double kRisePerS = 7;     // dB a second, back to the volume of before.

std::atomic<bool> g_limit{false};
std::atomic<int> g_max{35};         // %, on the scale of the Windows volume.
std::atomic<bool> g_testing{false};
std::atomic<double> g_held{0};      // dB held now, for the panel.
std::atomic<double> g_master{1};    // The volume of Windows, as amplitude.
std::atomic<HWND> g_host{nullptr};
HANDLE g_soundWake = nullptr;       // Something changed: the device, the programs, the volume, a choice.
std::atomic<bool> g_deviceChanged{true}, g_sessionsChanged{false}, g_volumeChanged{false};
constexpr UINT kHeldMessage = WM_APP + 0x702;

// The curve of the Windows volume (92% = -1.2 dB, 50% = -10 dB).
double AmpOf(int percent) {
    return percent <= 0 ? 0 : std::pow(percent / 100.0, 1.66);
}

// What the thread decides for each 10 ms of sound: alone here, so it can be tested with numbers.
struct Limiter {
    double gain = 1;          // Of every program.
    double last[3] = {1, 1, 1};  // A packet may still have the gain of before.
    double holdUntil = 0;
    // `peak`: of the packet, with the gain already in it. Returns the new gain.
    double Next(double peak, double master, double cap, double nowMs, double packetMs) {
        const double used = std::max({last[0], last[1], last[2]});
        const double raw = peak / std::max(used, 1e-4) * master;
        const double most = master > 0 ? std::min(1.0, cap * g_burst / master) : 1;
        const double want = raw > cap ? std::min(most, cap / raw) : most;
        if (want < gain) {
            gain = want;
            holdUntil = nowMs + kHoldMs;
        } else if (raw * gain > cap * 0.9) {
            holdUntil = nowMs + kHoldMs;  // Still loud.
        } else if (nowMs > holdUntil) {
            gain = std::min(want, gain * std::pow(10, kRisePerS * packetMs / 20000));
        }
        gain = std::max(gain, 1e-3);
        last[2] = last[1];
        last[1] = last[0];
        last[0] = gain;
        return gain;
    }
};

template <class T>
struct Callback : T {
    std::atomic<ULONG> refs{1};
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = --refs;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (iid != __uuidof(IUnknown) && iid != __uuidof(T)) return *out = nullptr, E_NOINTERFACE;
        *out = static_cast<T*>(this);
        AddRef();
        return S_OK;
    }
    virtual ~Callback() = default;
};
struct OnDevice final : Callback<IMMNotificationClient> {
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eConsole) {
            g_deviceChanged = true;
            SetEvent(g_soundWake);
        }
        return S_OK;
    }
};
struct OnSession final : Callback<IAudioSessionNotification> {
    HRESULT STDMETHODCALLTYPE OnSessionCreated(IAudioSessionControl*) override {
        g_sessionsChanged = true;
        SetEvent(g_soundWake);
        return S_OK;
    }
};
struct OnVolume final : Callback<IAudioEndpointVolumeCallback> {
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA) override {
        g_volumeChanged = true;
        SetEvent(g_soundWake);
        return S_OK;
    }
};

struct SoundOut {
    ComPtr<IMMDevice> device;
    ComPtr<IAudioSessionManager2> manager;
    ComPtr<IAudioEndpointVolume> volume;
    ComPtr<IAudioClient> listen;
    ComPtr<IAudioCaptureClient> packets;
    ComPtr<OnSession> onSession;
    ComPtr<OnVolume> onVolume;
    HANDLE frame = nullptr;  // A packet of the loopback.
    int channels = 2, rate = 48000;
    std::vector<ComPtr<IChannelAudioVolume>> programs;
    double applied = 1;

    static void Put(IChannelAudioVolume* v, float gain) {
        UINT32 n = 0;
        if (FAILED(v->GetChannelCount(&n)) || !n) return;
        const std::vector<float> all(n, gain);
        v->SetAllVolumes(n, all.data(), nullptr);
    }

    // The programs that have a sound session. One that closed while it was held comes back held (Windows keeps it, and a
    // dead session can't be fixed): every session that shows up gets the right volume.
    void Programs() {
        programs.clear();
        ComPtr<IAudioSessionEnumerator> all;
        int count = 0;
        if (!manager || FAILED(manager->GetSessionEnumerator(&all)) || FAILED(all->GetCount(&count))) return;
        for (int i = 0; i < count; i++) {
            ComPtr<IAudioSessionControl> control;
            ComPtr<IAudioSessionControl2> who;
            ComPtr<IChannelAudioVolume> v;
            AudioSessionState state{};
            DWORD pid = 0;
            if (FAILED(all->GetSession(i, &control)) || FAILED(control.As(&who)) || FAILED(control.As(&v))) continue;
            if (FAILED(control->GetState(&state)) || state == AudioSessionStateExpired) continue;
            who->GetProcessId(&pid);
            const bool mine = pid == GetCurrentProcessId();
            const float gain = mine || !g_limit ? 1.0f : float(applied);
            UINT32 n = 0;
            float first = 1;
            bool same = SUCCEEDED(v->GetChannelCount(&n)) && n && SUCCEEDED(v->GetChannelVolume(0, &first));
            for (UINT32 c = 1; same && c < n; c++) {
                float other = 1;
                same = SUCCEEDED(v->GetChannelVolume(c, &other)) && std::abs(other - first) < 0.001f;
            }
            // Channels that differ are a balance someone chose: not ours.
            if (same && std::abs(first - gain) > 0.001f) Put(v.Get(), gain);
            if (!mine && same) programs.push_back(v);
        }
    }

    void Apply(double gain) {
        if (std::abs(gain - applied) < 0.002 && (gain < 1 || applied == 1)) return;
        applied = gain;
        for (auto& v : programs) Put(v.Get(), float(gain));
    }

    void ReadVolume() {
        float db = 0;
        BOOL mute = FALSE;
        if (volume && SUCCEEDED(volume->GetMasterVolumeLevel(&db))) g_master = std::pow(10, db / 20.0);
        if (volume && SUCCEEDED(volume->GetMute(&mute)) && mute) g_master = 0;
    }

    void StopListening() {
        if (listen) listen->Stop();
        packets.Reset();
        listen.Reset();
    }
    bool Listen() {
        StopListening();
        WAVEFORMATEX* f = nullptr;
        if (!device || FAILED(device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, &listen)) ||
            FAILED(listen->GetMixFormat(&f))) {
            return false;
        }
        channels = f->nChannels;
        rate = f->nSamplesPerSec;
        const HRESULT hr = listen->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK | AUDCLNT_STREAMFLAGS_EVENTCALLBACK,
                                              0, 0, f, nullptr);
        const bool floats = f->wBitsPerSample == 32;  // The mix of Windows always is.
        CoTaskMemFree(f);
        if (FAILED(hr) || !floats || FAILED(listen->SetEventHandle(frame)) ||
            FAILED(listen->GetService(IID_PPV_ARGS(&packets))) || FAILED(listen->Start())) {
            Wh_Log(L"could not listen (%08X)", static_cast<unsigned>(hr));
            StopListening();
            return false;
        }
        return true;
    }

    void Close() {
        StopListening();
        if (manager && onSession) manager->UnregisterSessionNotification(onSession.Get());
        if (volume && onVolume) volume->UnregisterControlChangeNotify(onVolume.Get());
        onSession.Reset();
        onVolume.Reset();
        programs.clear();
        manager.Reset();
        volume.Reset();
        device.Reset();
    }
    void Open(IMMDeviceEnumerator* devices) {
        Close();
        if (FAILED(devices->GetDefaultAudioEndpoint(eRender, eConsole, &device))) return;  // None: until one shows up.
        device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, &manager);
        device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, &volume);
        onSession.Attach(new OnSession);
        onVolume.Attach(new OnVolume);
        Programs();  // Windows only tells about new sessions after they were listed once.
        if (manager) manager->RegisterSessionNotification(onSession.Get());
        if (volume) volume->RegisterControlChangeNotify(onVolume.Get());
        ReadVolume();
    }
};

void SoundWork() {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);  // 10 ms late is 10 ms of noise.
    {
        ComPtr<IMMDeviceEnumerator> devices;
        ComPtr<OnDevice> onDevice;
        SoundOut out;
        Limiter limiter;
        out.frame = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        onDevice.Attach(new OnDevice);
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&devices)))) {
            devices->RegisterEndpointNotificationCallback(onDevice.Get());
        }
        const HANDLE waits[] = {g_stop, g_soundWake, out.frame};
        double lastHeld = 0, lastTold = 0;
        while (devices) {
            // Held and nothing plays anymore: no packet will come to say so.
            const DWORD r = WaitForMultipleObjects(3, waits, FALSE, out.applied < 1 ? 250 : INFINITE);
            if (r == WAIT_OBJECT_0) break;
            if (g_deviceChanged.exchange(false)) out.Open(devices.Get());
            if (g_volumeChanged.exchange(false)) out.ReadVolume();
            const bool on = g_limit;
            if (on != !!out.listen) {
                limiter = Limiter{};
                if (!on) {
                    out.StopListening();
                    out.Apply(1);
                } else if (!out.Listen()) {
                    out.Close();
                }
                g_sessionsChanged = true;
            }
            if (g_sessionsChanged.exchange(false)) out.Programs();
            if (r == WAIT_TIMEOUT) {
                limiter = Limiter{};
                out.Apply(1);
            }
            UINT32 next = 0;
            HRESULT hr = S_OK;
            while (out.packets && SUCCEEDED(hr = out.packets->GetNextPacketSize(&next)) && next) {
                BYTE* data = nullptr;
                UINT32 frames = 0;
                DWORD flags = 0;
                if (FAILED(hr = out.packets->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) break;
                float peak = 0;
                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                    const float* p = reinterpret_cast<const float*>(data);
                    for (size_t i = 0, n = size_t(frames) * out.channels; i < n; i++) peak = std::max(peak, std::abs(p[i]));
                }
                out.packets->ReleaseBuffer(frames);
                if (!g_testing) out.Apply(limiter.Next(peak, g_master, AmpOf(g_max), NowMs(), frames * 1000.0 / out.rate));
            }
            if (hr == AUDCLNT_E_DEVICE_INVALIDATED || hr == AUDCLNT_E_SERVICE_NOT_RUNNING) {
                out.StopListening();
                g_deviceChanged = true;
                if (WaitForSingleObject(g_stop, 500) == WAIT_OBJECT_0) break;
                SetEvent(g_soundWake);
            }
            // The panel, at most ten times a second.
            const double held = out.applied < 0.995 ? -20 * std::log10(out.applied) : 0, now = NowMs();
            if (std::lround(held) != std::lround(lastHeld) && (now - lastTold > 100 || held == 0)) {
                lastHeld = held;
                lastTold = now;
                g_held = held;
                if (HWND h = g_host) PostMessageW(h, kHeldMessage, 0, 0);
            }
        }
        out.Apply(1);
        if (devices) devices->UnregisterEndpointNotificationCallback(onDevice.Get());
        out.Close();
        CloseHandle(out.frame);
    }
    CoUninitialize();
}

// "Ouvir o máximo": what a loud scene sounds like (a deep rumble with the noise of an explosion), with its peak exactly
// on the maximum. It comes in slowly, so nobody jumps.
std::vector<float> TestSound(int rate) {
    const size_t n = size_t(rate * 2.4);
    std::vector<float> s(n);
    UINT32 seed = 0x2545F491;
    double low = 0, low2 = 0, mid = 0, before = 0, peak = 0;
    const double a = 1 - std::exp(-2 * 3.14159265 * 130 / rate), b = 1 - std::exp(-2 * 3.14159265 * 1800 / rate);
    for (size_t i = 0; i < n; i++) {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        const double white = seed / 2147483648.0 - 1, t = double(i) / rate;
        low += a * (white - low);
        low2 += a * (low - low2);
        mid += b * (white - mid);
        const double high = mid - before;  // Without the lows, which are already there.
        before += 0.03 * (mid - before);
        s[i] = float(std::tanh(14 * low2 + 0.9 * high + 0.35 * std::sin(2 * 3.14159265 * 52 * t)));
        const double in = std::min(1.0, t / 0.35), out = std::min(1.0, (2.4 - t) / 0.6);
        s[i] *= float(EaseInOut(in) * EaseInOut(std::max(0.0, out)));
        peak = std::max(peak, std::abs(double(s[i])));
    }
    for (float& x : s) x = float(x / peak);
    return s;
}

HANDLE g_testThread = nullptr, g_testStop = nullptr;

void TestWork() {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
    {
        ComPtr<IMMDeviceEnumerator> devices;
        ComPtr<IMMDevice> device;
        ComPtr<IAudioClient> client;
        ComPtr<IAudioRenderClient> render;
        ComPtr<ISimpleAudioVolume> session;
        ComPtr<IChannelAudioVolume> channels;
        ComPtr<IAudioEndpointVolume> volume;
        WAVEFORMATEX* f = nullptr;
        UINT32 size = 0;
        const HANDLE frame = CreateEventW(nullptr, FALSE, FALSE, nullptr), waits[] = {g_stop, g_testStop, frame};
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&devices))) &&
            SUCCEEDED(devices->GetDefaultAudioEndpoint(eRender, eConsole, &device)) &&
            SUCCEEDED(device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, &client)) &&
            SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, &volume)) &&
            SUCCEEDED(client->GetMixFormat(&f)) && f->wBitsPerSample == 32 &&
            SUCCEEDED(client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_EVENTCALLBACK, 0, 0, f, nullptr)) &&
            SUCCEEDED(client->SetEventHandle(frame)) && SUCCEEDED(client->GetBufferSize(&size)) &&
            SUCCEEDED(client->GetService(IID_PPV_ARGS(&render))) && SUCCEEDED(client->GetService(IID_PPV_ARGS(&session))) &&
            SUCCEEDED(client->GetService(IID_PPV_ARGS(&channels)))) {
            SoundOut::Put(channels.Get(), 1);
            const std::vector<float> sound = TestSound(f->nSamplesPerSec);
            size_t at = 0;
            bool more = true;
            while (more) {
                if (at && WaitForMultipleObjects(3, waits, FALSE, 500) != WAIT_OBJECT_0 + 2) break;
                const bool first = !at;
                // Every 10 ms: moving the slider or the volume of Windows is heard at once.
                float own = 1, db = 0;
                session->GetMasterVolume(&own);
                volume->GetMasterVolumeLevel(&db);
                const float amp = float(std::min(1.0, AmpOf(g_max) / std::max(1e-4, std::pow(10, db / 20.0) * own)));
                UINT32 used = 0;
                BYTE* data = nullptr;
                if (FAILED(client->GetCurrentPadding(&used)) || FAILED(render->GetBuffer(size - used, &data))) break;
                float* p = reinterpret_cast<float*>(data);
                for (UINT32 i = 0; i < size - used; i++, at++) {
                    const float x = at < sound.size() ? sound[at] * amp : 0;
                    for (int c = 0; c < f->nChannels; c++) *p++ = c < 2 ? x : 0;
                }
                render->ReleaseBuffer(size - used, 0);
                if (first && FAILED(client->Start())) break;
                more = at < sound.size() + size_t(size) * 2;
            }
            client->Stop();
        } else {
            Wh_Log(L"the test sound could not play");
        }
        CoTaskMemFree(f);
        CloseHandle(frame);
    }
    CoUninitialize();
    WaitForSingleObject(g_stop, 60);  // Its last packets are still in the loopback.
    g_testing = false;
    if (HWND h = g_host) PostMessageW(h, kHeldMessage, 0, 0);
}

void StopTest() {
    if (!g_testThread) return;
    SetEvent(g_testStop);
    WaitForSingleObject(g_testThread, 3000);
    CloseHandle(g_testThread);
    g_testThread = nullptr;
}
void StartTest() {
    StopTest();
    ResetEvent(g_testStop);
    g_testing = true;
    g_testThread = LvThread(L"Noite: ouvir o máximo", [] { TestWork(); });
    if (!g_testThread) g_testing = false;
}

////////////////////////////////////////////////////////////////////////////////
// The monitor, through the cable (DDC/CI). ~60 ms a command: never on the panel's thread.

std::mutex g_monitorLock;
std::atomic<int> g_monitorTurn{0};

struct Screen {
    HMONITOR monitor;
    RECT r;
};
BOOL CALLBACK AddScreen(HMONITOR m, HDC, LPRECT r, LPARAM out) {
    reinterpret_cast<std::vector<Screen>*>(out)->push_back({m, *r});
    return TRUE;
}
std::vector<Screen> Screens() {
    std::vector<Screen> all;
    EnumDisplayMonitors(nullptr, nullptr, AddScreen, reinterpret_cast<LPARAM>(&all));
    return all;
}

// Every monitor that answers.
template <class Fn>
void EachMonitor(Fn fn) {
    int index = 0;
    for (const auto& [m, r] : Screens()) {
        DWORD n = 0;
        if (!GetNumberOfPhysicalMonitorsFromHMONITOR(m, &n) || !n) continue;
        std::vector<PHYSICAL_MONITOR> all(n);
        if (!GetPhysicalMonitorsFromHMONITOR(m, n, all.data())) continue;
        for (auto& p : all) fn(p.hPhysicalMonitor, index++);
        DestroyPhysicalMonitors(n, all.data());
    }
}
bool SendVcp(HANDLE monitor, BYTE code, DWORD value) {
    for (int i = 0; i < 3; i++) {
        if (SetVCPFeature(monitor, code, value)) return true;
        if (WaitForSingleObject(g_stop, 60) == WAIT_OBJECT_0) return SetVCPFeature(monitor, code, value);
    }
    return false;
}
std::wstring KeptName(int index) { return L"brightness" + std::to_wstring(index); }

// Never VCP D6 (power): a monitor turned off that way may leave the cable, and then no command turns it on again, only
// its own button (P-036, 22/12).
// The brightness of before is written down first: if the PC goes off in the middle, the next start gives it back.
void MonitorDark() {
    EachMonitor([](HANDLE m, int index) {
        DWORD now = 0, most = 0;
        MC_VCP_CODE_TYPE type;
        const std::wstring kept = KeptName(index);
        if (g_dim && Wh_GetIntValue(kept.c_str(), -1) < 0 && GetVCPFeatureAndVCPFeatureReply(m, 0x10, &type, &now, &most) && now > 0) {
            Wh_SetIntValue(kept.c_str(), static_cast<int>(now));
            SendVcp(m, 0x10, 0);
        }
    });
}
bool MonitorBack() {
    bool all = true;
    EachMonitor([&](HANDLE m, int index) {
        const std::wstring kept = KeptName(index);
        const int before = Wh_GetIntValue(kept.c_str(), -1);
        if (before < 0) return;
        if (SendVcp(m, 0x10, before)) Wh_SetIntValue(kept.c_str(), -1);
        else all = false;
    });
    return all;
}
// Only the last order counts: a light touch gives "back" and "dark" in a row.
HANDLE Monitor(bool dark) {
    const int turn = ++g_monitorTurn;
    return LvThread(L"Noite: monitor", [dark, turn] {
        // A monitor that has just come back ignores commands for some seconds (22/12: ~20 s).
        for (int i = 0; i < 20; i++) {
            {
                std::lock_guard lock(g_monitorLock);
                if (turn != g_monitorTurn) return;
                if (dark) return MonitorDark();
                if (MonitorBack()) return;
            }
            if (WaitForSingleObject(g_stop, 1000) == WAIT_OBJECT_0) return;
        }
    });
}

////////////////////////////////////////////////////////////////////////////////
// The dark: one black window per monitor, over everything, out of the captures and transparent to the mouse, so what
// works in this PC goes on seeing and clicking the windows under it.

struct Dark {
    HWND hwnd = nullptr;
    RECT r{};
    ComPtr<IDCompositionDesktopDevice> dcomp;  // The one that made it: the panel's card may have let go of the mod's since.
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root;
    ComPtr<IDCompositionEffectGroup> fx;
    ComPtr<IDCompositionSurface> black;
};
[[clang::no_destroy]] std::vector<Dark> g_darks;
constexpr wchar_t kDarkClass[] = L"LvNightDark";
constexpr double kDarkMs = 600;
bool g_dark = false, g_night = false;  // The screen is dark; the night goes on (it may be lit for a while).
POINT g_pointer{};
ULONGLONG g_wokeAt = 0, g_touchedAt = 0;
constexpr ULONGLONG kStaysMs = 20'000;  // Using the PC for this long after it lit: the night is over.

enum : UINT_PTR { kAgainTimer = 1, kDrawTimer };
[[clang::no_destroy]] LvCard g_panel;
bool g_dirty = false;

// Without the Commit the compositor keeps the removals waiting, and with them the whole graphics device: each night left
// one behind, 41 threads of the driver (P-056).
void CloseDarks(std::vector<Dark> darks = std::exchange(g_darks, {})) {
    for (auto& d : darks) {
        const auto dcomp = d.dcomp;
        const HWND hwnd = d.hwnd;
        d = Dark{};
        if (dcomp) dcomp->Commit();
        if (hwnd) DestroyWindow(hwnd);
    }
}

void OpenDarks(bool fade) {
    const std::vector<Screen> screens = Screens();
    // The same screens in the same places (a game changed the mode and gave it back): the black that is there stays.
    if (!g_darks.empty() && std::equal(g_darks.begin(), g_darks.end(), screens.begin(), screens.end(),
                                       [](const Dark& d, const Screen& s) { return EqualRect(&d.r, &s.r); })) {
        for (auto& d : g_darks) SetWindowPos(d.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        return;
    }
    const bool shared = g_gfx.ok;
    if (!EnsureGfx()) return;
    std::vector<Dark> old = std::exchange(g_darks, {});  // Gone only when the new ones are on the screen: no flash of light.
    auto& dcomp = g_gfx.dcomp;
    for (const auto& [monitor, r] : screens) {
        Dark d;
        d.r = r;
        d.dcomp = dcomp;
        d.hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                     WS_EX_NOREDIRECTIONBITMAP,
                                 kDarkClass, L"", WS_POPUP, r.left, r.top, r.right - r.left, r.bottom - r.top, nullptr, nullptr,
                                 GetModuleHandleW(nullptr), nullptr);
        if (!d.hwnd) continue;
        SetLayeredWindowAttributes(d.hwnd, 0, 255, LWA_ALPHA);
        SetWindowDisplayAffinity(d.hwnd, WDA_EXCLUDEFROMCAPTURE);
        for (const wchar_t* mark : {L"NonRudeHWND", L"LvOwnGlass", L"LvMotionSkip"}) SetPropW(d.hwnd, mark, reinterpret_cast<HANDLE>(1));
        BOOL no = TRUE;
        DwmSetWindowAttribute(d.hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &no, sizeof(no));
        auto bmp = TargetBitmap(8, 8);
        if (!bmp || FAILED(dcomp->CreateTargetForHwnd(d.hwnd, TRUE, &d.target)) || FAILED(dcomp->CreateVisual(&d.root)) ||
            FAILED(dcomp->CreateEffectGroup(&d.fx)) ||
            FAILED(dcomp->CreateSurface(8, 8, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &d.black))) {
            DestroyWindow(d.hwnd);
            continue;
        }
        g_gfx.res->SetTarget(bmp.Get());
        g_gfx.res->BeginDraw();
        g_gfx.res->Clear(D2D1::ColorF(0, 0, 0, 1));
        g_gfx.res->EndDraw();
        g_gfx.res->SetTarget(nullptr);
        Present(d.black.Get(), bmp.Get());
        d.root->SetContent(d.black.Get());
        // Eight pixels stretched over the monitor and past its edges, where the stretch would fade.
        d.root->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        const float w = float(r.right - r.left), h = float(r.bottom - r.top);
        d.root->SetTransform(D2D1::Matrix3x2F::Scale(w / 4, h / 4) * D2D1::Matrix3x2F::Translation(-w / 2, -h / 2));
        d.root->SetEffect(d.fx.Get());
        ComPtr<IDCompositionAnimation> a = fade ? Ease(0, 1, kDarkMs) : nullptr;
        a ? d.fx->SetOpacity(a.Get()) : d.fx->SetOpacity(1.0f);
        d.target->SetRoot(d.root.Get());
        SetWindowPos(d.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_darks.push_back(std::move(d));
    }
    dcomp->Commit();
    if (g_darks.empty()) {
        g_darks = std::move(old);  // Better the black of before than none.
    } else if (!old.empty()) {
        dcomp->WaitForCommitCompletion();
        CloseDarks(std::move(old));
    }
    if (!shared) g_gfx = Gfx{};  // Made only for this; what the black still needs, it holds.
}

// The real mouse and keyboard, seen from the background: only while the screen is dark, just lit, or with the panel open.
void Watch(bool on) {
    static bool watching;
    if (watching == on) return;
    watching = on;
    RAWINPUTDEVICE d[2]{};
    d[0].usUsagePage = d[1].usUsagePage = 1;
    d[0].usUsage = 2;
    d[1].usUsage = 6;
    d[0].dwFlags = d[1].dwFlags = on ? RIDEV_INPUTSINK : RIDEV_REMOVE;
    d[0].hwndTarget = d[1].hwndTarget = on ? g_host.load() : nullptr;
    if (!RegisterRawInputDevices(d, 2, sizeof(d[0]))) Wh_Log(L"raw input %d: %u", on, GetLastError());
}
void WatchIfNeeded() { Watch(g_dark || g_night || g_panel.open); }

void EndNight() {
    g_night = false;
    KillTimer(g_host, kAgainTimer);
    SetThreadExecutionState(ES_CONTINUOUS);
    WatchIfNeeded();
    g_dirty = true;
}

void ClosePanel() {
    StopTest();
    g_panel.Close();
    WatchIfNeeded();
}

void GoDark() {
    if (g_dark) return;
    ClosePanel();
    g_dark = g_night = true;
    KillTimer(g_host, kAgainTimer);
    // Windows keeps the screen "on" (it is only black): otherwise the compositor stops, and with it every animation,
    // capture and test of whoever is working.
    SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);
    OpenDarks(true);
    if (HANDLE t = Monitor(true)) CloseHandle(t);
    // The pointer would stay lit in the middle of the black: to the edge, where a pixel of it shows.
    GetCursorPos(&g_pointer);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromPoint(g_pointer, MONITOR_DEFAULTTONEAREST), &mi);
    SetCursorPos(mi.rcMonitor.right - 1, mi.rcMonitor.top + (mi.rcMonitor.bottom - mi.rcMonitor.top) / 3);
    WatchIfNeeded();
    Wh_Log(L"dark");
}

void OpenPanel();

void Light(bool panel) {
    if (!g_dark) return;
    g_dark = false;
    for (auto& d : g_darks) ShowWindow(d.hwnd, SW_HIDE);  // In the same frame.
    CloseDarks();
    if (HANDLE t = Monitor(false)) CloseHandle(t);
    SetCursorPos(g_pointer.x, g_pointer.y);
    g_wokeAt = g_touchedAt = GetTickCount64();
    Wh_Log(L"lit");
    if (g_again > 0) SetTimer(g_host, kAgainTimer, g_again * 1000, nullptr);
    else EndNight();
    if (panel) OpenPanel();
}

////////////////////////////////////////////////////////////////////////////////
// The panel.

enum Part { kNone, kClose, kDarkButton, kStay, kSwitch, kSlider, kTest };
struct Place {
    Part part;
    D2D1_RECT_F r;
};
int g_over = kNone;
bool g_sliding = false;
constexpr float kPanelW = 348, kPanelH = 226;

std::vector<Place> Places() {
    std::vector<Place> p{{kClose, {kPanelW - 38, 8, kPanelW - 8, 38}},
                         {kDarkButton, {kPanelW - 100, 57, kPanelW - 24, 87}},
                         {kSwitch, {kPanelW - 66, 115, kPanelW - 24, 137}},
                         {kSlider, {24, 144, kPanelW - 70, 172}},
                         {kTest, {24, 176, kPanelW - 24, 204}}};
    if (g_night) p.push_back({kStay, {kPanelW - 184, 57, kPanelW - 106, 87}});
    return p;
}

void DrawPanel(LvCard& c) {
    const auto white = [](float a) { return Rgba(0xFFFFFF, a); };
    const auto place = [](Part part) {
        for (const auto& p : Places()) if (p.part == part) return p.r;
        return D2D1_RECT_F{};
    };
    const auto button = [&](Part part, const std::wstring& text, bool strong) {
        const auto r = place(part);
        const bool over = g_over == part;
        c.Box(r, 4, strong ? Rgba(g_glass.accent, over ? 1.0f : 0.85f) : white(over ? 0.14f : 0.08f));
        c.Text(text, r, 12, white(0.95f), false, LvCard::Center);
    };
    c.Text(L"\xE708", {14, 8, 34, 38}, 14, white(0.95f), false, LvCard::Center, true);  // A moon.
    c.Text(L"Noite", {40, 8, 200, 38}, 14, white(0.95f), true);
    if (g_over == kClose) c.Box(place(kClose), 4, white(0.10f));
    c.Text(L"\xE711", place(kClose), 10, white(0.85f), false, LvCard::Center, true);

    c.Box({12, 46, kPanelW - 12, 98}, 6, white(0.05f));
    c.Text(L"Apagar a tela", {24, 53, 200, 73}, 14, white(0.95f));
    c.Text(!g_night ? L"O PC continua trabalhando" : L"Apaga de novo em " + std::to_wstring(g_again) + L" s",
           {24, 71, kPanelW - (g_night ? 186 : 104), 91}, 12, white(0.62f));
    button(kDarkButton, L"Apagar", true);
    if (g_night) button(kStay, L"Ficar acesa", false);

    c.Box({12, 104, kPanelW - 12, 214}, 6, white(0.05f));
    const bool on = g_limit;
    c.Text(L"Volume máximo", {24, 108, 200, 128}, 14, white(0.95f));
    const int held = static_cast<int>(std::lround(g_held.load()));
    const double master = g_master;
    c.Text(!on                                ? L"Nenhum som passa dele"
           : master <= AmpOf(g_max) * 1.0001 ? L"O volume do Windows já está abaixo"
           : held > 0                         ? L"Segurando agora: −" + std::to_wstring(held) + L" dB"
                                              : L"Ligado",
           {24, 125, 270, 145}, 12, white(0.62f));
    {
        const auto r = place(kSwitch);
        const float y = (r.top + r.bottom) / 2;
        c.Box({r.left, y - 10, r.left + 40, y + 10}, 10, on ? Rgba(g_glass.accent) : white(g_over == kSwitch ? 0.22f : 0.16f));
        const float x = on ? r.left + 30 : r.left + 10;
        c.Box({x - 6, y - 6, x + 6, y + 6}, 6, white(0.95f));
    }
    {
        const auto r = place(kSlider);
        const float y = (r.top + r.bottom) / 2, x = r.left + 8 + (r.right - r.left - 16) * g_max / 100.0f;
        c.Box({r.left, y - 2, r.right, y + 2}, 2, white(0.16f));
        c.Box({r.left, y - 2, x, y + 2}, 2, Rgba(g_glass.accent));
        const float k = g_sliding || g_over == kSlider ? 8.0f : 7.0f;
        c.Box({x - k, y - k, x + k, y + k}, k, white(0.95f));
        c.Text(std::to_wstring(g_max.load()) + L"%", {r.right, r.top, kPanelW - 24, r.bottom}, 12, white(0.95f), false, LvCard::Right);
    }
    button(kTest, g_testing ? L"Parar" : L"Ouvir o máximo", false);
}

void SetLimit(bool on) {
    g_limit = on;
    if (!on) g_held = 0;
    Wh_SetIntValue(L"max", g_max);
    // Kept until the PC restarts: the next day starts with the volume free.
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    const LONGLONG boot = ((LONGLONG(now.dwHighDateTime) << 32) | now.dwLowDateTime) / 10'000'000 - LONGLONG(GetTickCount64() / 1000);
    Wh_SetIntValue(L"limitBoot", on ? static_cast<int>(boot / 60 % 100'000'000) : 0);
    SetEvent(g_soundWake);
}
bool LimitWasOn() {
    const int kept = Wh_GetIntValue(L"limitBoot", 0);
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    const LONGLONG boot = ((LONGLONG(now.dwHighDateTime) << 32) | now.dwLowDateTime) / 10'000'000 - LONGLONG(GetTickCount64() / 1000);
    return kept && std::abs(kept - static_cast<int>(boot / 60 % 100'000'000)) <= 2;
}

void Slide(float x) {
    for (const auto& p : Places()) {
        if (p.part != kSlider) continue;
        g_max = std::clamp(static_cast<int>(std::lround((x - p.r.left - 8) * 100 / (p.r.right - p.r.left - 16))), 1, 100);
    }
}

void PanelMouse(UINT msg, WPARAM wParam, D2D1_POINT_2F at) {
    Part part = kNone;
    for (const auto& p : Places()) {
        if (at.x >= p.r.left && at.x < p.r.right && at.y >= p.r.top && at.y < p.r.bottom) part = p.part;
    }
    if (msg == WM_MOUSEMOVE && g_sliding) {
        Slide(at.x);
        g_dirty = true;
        return;
    }
    if (part != g_over) {
        g_over = part;
        g_dirty = true;
    }
    if (msg == WM_LBUTTONDOWN && part == kSlider) {
        g_sliding = true;
        SetCapture(g_panel.hwnd);
        Slide(at.x);
        g_dirty = true;
    } else if (msg == WM_LBUTTONUP && g_sliding) {
        g_sliding = false;
        ReleaseCapture();
        Wh_SetIntValue(L"max", g_max);
        SetEvent(g_soundWake);
        g_dirty = true;
    } else if (msg == WM_LBUTTONUP) {
        switch (part) {
            case kClose: ClosePanel(); break;
            case kDarkButton: GoDark(); break;
            case kStay: EndNight(); break;
            case kSwitch: SetLimit(!g_limit); break;
            case kTest: g_testing ? StopTest() : StartTest(); break;
            default: break;
        }
        g_dirty = true;
    } else if (msg == WM_MOUSEWHEEL && (part == kSlider || part == kTest || part == kSwitch)) {
        g_max = std::clamp(g_max + (GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? 2 : -2), 1, 100);
        Wh_SetIntValue(L"max", g_max);
        SetEvent(g_soundWake);
        g_dirty = true;
    }
}

void OpenPanel() {
    auto& c = g_panel;
    if (!c.hwnd) {
        c.width = kPanelW;
        c.height = kPanelH;
        // In the corner of the clock, above the taskbar's place even while it hides.
        c.place = [](const MONITORINFO& m, SIZE card, float s) {
            return POINT{m.rcMonitor.right - LONG(12 * s) - card.cx, m.rcMonitor.bottom - LONG(60 * s) - card.cy};
        };
        c.draw = DrawPanel;
        c.mouse = PanelMouse;
        if (!c.Create(L"LvNight")) return;
    }
    g_over = kNone;
    g_sliding = false;
    POINT pt{};
    GetCursorPos(&pt);
    c.Open(MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY));
    WatchIfNeeded();
}

// A real key or a real move of the mouse. What a program sends (SendInput) has no device: whoever is working in this PC
// doesn't light the screen.
void OnTouch(bool pressed, LONG moves) {
    if (!g_night) return;
    if (!pressed) {
        // A mouse on a table that shakes moves a count or two: not a hand.
        static LONG moved;
        static ULONGLONG since;
        const ULONGLONG now = GetTickCount64();
        if (now - since > 400) {
            since = now;
            moved = 0;
        }
        moved += moves;
        if (moved < 40) return;
        moved = 0;
    }
    g_touchedAt = GetTickCount64();
    if (g_dark) Light(true);
    else if (g_touchedAt - g_wokeAt > kStaysMs) EndNight();
}

void OnRaw(HRAWINPUT handle) {
    RAWINPUT in{};
    UINT size = sizeof(in);
    if (GetRawInputData(handle, RID_INPUT, &in, &size, sizeof(RAWINPUTHEADER)) == UINT(-1)) return;
    const bool key = in.header.dwType == RIM_TYPEKEYBOARD && !(in.data.keyboard.Flags & RI_KEY_BREAK);
    const USHORT buttons = in.header.dwType == RIM_TYPEMOUSE ? in.data.mouse.usButtonFlags : 0;
    if (g_panel.open && !g_dark) {
        if (key && in.data.keyboard.VKey == VK_ESCAPE) ClosePanel();
        if (buttons & (RI_MOUSE_LEFT_BUTTON_DOWN | RI_MOUSE_RIGHT_BUTTON_DOWN | RI_MOUSE_MIDDLE_BUTTON_DOWN)) {
            POINT pt{};
            GetCursorPos(&pt);
            if (WindowFromPoint(pt) != g_panel.hwnd) ClosePanel();
        }
    }
    if (!in.header.hDevice) return;
    if (key || buttons) OnTouch(true, 0);
    else if (in.header.dwType == RIM_TYPEMOUSE) OnTouch(false, std::abs(in.data.mouse.lLastX) + std::abs(in.data.mouse.lLastY));
}

////////////////////////////////////////////////////////////////////////////////
// The mod's window: the shortcut, the timers and the messages (docs/CONEXOES.md).

constexpr UINT kOpenMessage = WM_APP + 0x701;  // wParam: 0 opens or closes the panel, 1 goes dark, 2 lights.
constexpr int kHotkeyId = 1;

void SetHotkey(HWND hwnd) {
    UnregisterHotKey(hwnd, kHotkeyId);
    if (g_hotkey && !RegisterHotKey(hwnd, kHotkeyId, (g_hotkey == 1 ? MOD_WIN : MOD_CONTROL) | MOD_ALT | MOD_NOREPEAT, 'N')) {
        Wh_Log(L"the shortcut is taken (%u)", GetLastError());
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (msg) {
            case WM_HOTKEY:
            case kOpenMessage:
                if (msg == kOpenMessage && wParam == 1) GoDark();
                else if (g_dark) Light(msg == WM_HOTKEY);
                else if (msg == kOpenMessage && wParam == 2) break;
                else if (msg == WM_HOTKEY && GetTickCount64() - g_wokeAt < 1000) break;  // Its first key lit the screen.
                else if (g_panel.open) ClosePanel();
                else OpenPanel();
                return 0;
            case kHeldMessage:
                g_dirty = true;
                return 0;
            case WM_INPUT:
                OnRaw(reinterpret_cast<HRAWINPUT>(lParam));
                break;
            case WM_TIMER:
                if (wParam == kAgainTimer) {
                    KillTimer(hwnd, kAgainTimer);
                    if (g_night && !g_dark) GoDark();
                }
                return 0;
            case WM_DISPLAYCHANGE:
                // A monitor came or went: the dark covers what there is now.
                if (g_dark) OpenDarks(false);
                // One that was off when the light came back still has the brightness of the dark.
                if (HANDLE t = Monitor(g_dark)) CloseHandle(t);
                return 0;
            case WM_ENDSESSION:
                // The PC is going off: the monitor keeps its brightness, so it goes back now.
                if (wParam) {
                    if (g_dark) Light(false);
                    std::lock_guard lock(g_monitorLock);
                    MonitorBack();
                }
                return 0;
        }
    } catch (...) {
        LvHandlerFailed(L"Noite", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void Work() {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    LoadSettings();
    g_max = std::clamp(Wh_GetIntValue(L"max", 35), 1, 100);
    g_limit = LimitWasOn();
    g_soundWake = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    g_testStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvNightHost";
    RegisterClassW(&wc);
    WNDCLASSW dark{};
    dark.lpfnWndProc = DefWindowProcW;
    dark.hInstance = wc.hInstance;
    dark.lpszClassName = kDarkClass;
    RegisterClassW(&dark);
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0, nullptr,
                                nullptr, wc.hInstance, nullptr);
    g_host = hwnd;
    if (hwnd) {
        ChangeWindowMessageFilterEx(hwnd, kOpenMessage, MSGFLT_ALLOW, nullptr);  // From Explorer, which isn't elevated.
        SetHotkey(hwnd);
    }
    const HANDLE sound = LvThread(L"Noite: som", [] { SoundWork(); });
    if (HANDLE t = Monitor(false)) CloseHandle(t);  // If it stopped in the dark last time.
    const HANDLE waits[] = {g_stop, g_change};
    LvFrameClock clock;
    for (;;) {
        const DWORD r = MsgWaitForMultipleObjectsEx(2, waits, g_dirty ? 0 : INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1) {
            LoadSettings();
            SetHotkey(hwnd);
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        // However many moves the mouse sent, one drawing per frame.
        if (std::exchange(g_dirty, false) && g_panel.open) {
            g_panel.Redraw();
            if (!clock.Wait(g_stop)) break;
        }
    }
    StopTest();
    CloseDarks();
    Watch(false);
    SetThreadExecutionState(ES_CONTINUOUS);
    if (HANDLE t = Monitor(false)) {
        WaitForSingleObject(t, 3000);
        CloseHandle(t);
    }
    if (g_dark) SetCursorPos(g_pointer.x, g_pointer.y);
    if (sound) {
        WaitForSingleObject(sound, 3000);  // It gives the programs their volume back.
        CloseHandle(sound);
    }
    g_host = nullptr;
    g_panel.Destroy();
    LvGlassJoinAccess();
    if (hwnd) DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    UnregisterClassW(kDarkClass, wc.hInstance);
    if (SUCCEEDED(com)) CoUninitialize();
}

////////////////////////////////////////////////////////////////////////////////
// The mod's own process.

DWORD WINAPI KeepAlive(void*) {
    Sleep(INFINITE);
    return 0;
}

void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

bool IsWindhawkProcess() {
    wchar_t path[MAX_PATH];
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) return false;
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    return _wcsicmp(name, L"windhawk.exe") == 0;
}

}  // namespace

BOOL Wh_ModInit() {
    DWORD session = 0;
    if (!IsWindhawkProcess() || (ProcessIdToSessionId(GetCurrentProcessId(), &session) && session == 0))
        return FALSE;
    PCWSTR commandLine = GetCommandLineW();
    if (wcsstr(commandLine, L"-service")) return FALSE;
    PCWSTR toolMod = wcsstr(commandLine, L"-tool-mod");
    if (!toolMod) {
        g_role = Role::Launcher;
        return TRUE;
    }
    if (!wcsstr(toolMod, WH_MOD_ID)) return FALSE;  // Another mod's tool process.
    if (!LvToolAlone()) ExitProcess(1);  // shared/lv-processo.h: waits for the old one to close.
    g_role = Role::Tool;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_change = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_worker = LvThread(L"Noite", [] { Work(); });
    if (HANDLE keep = CreateThread(nullptr, 0, KeepAlive, nullptr, 0, nullptr)) CloseHandle(keep);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<BYTE*>(dos) + dos->e_lfanew);
    Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,
                       reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_role != Role::Launcher) return;
    wchar_t path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) return;
    std::wstring commandLine = L"\"" + std::wstring(path) + L"\" -tool-mod \"" WH_MOD_ID L"\"";
    HMODULE kernel = GetModuleHandleW(L"kernelbase.dll");
    if (!kernel) kernel = GetModuleHandleW(L"kernel32.dll");
    using CreateProcessInternalW_t =
        BOOL(WINAPI*)(HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, WINBOOL, DWORD, LPVOID,
                      LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    auto createProcess =
        kernel ? reinterpret_cast<CreateProcessInternalW_t>(GetProcAddress(kernel, "CreateProcessInternalW")) : nullptr;
    if (!createProcess) return;
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi;
    if (createProcess(nullptr, path, commandLine.data(), nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS, nullptr,
                      nullptr, &si, &pi, nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void Wh_ModSettingsChanged() {
    if (g_role == Role::Tool) SetEvent(g_change);
}

void Wh_ModUninit() {
    if (g_role != Role::Tool) return;
    if (g_stop) SetEvent(g_stop);
    if (g_worker) WaitForSingleObject(g_worker, 8000);
    ExitProcess(0);
}
