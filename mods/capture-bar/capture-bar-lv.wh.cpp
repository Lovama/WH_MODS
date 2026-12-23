// ==WindhawkMod==
// @id              capture-bar-lv
// @name            Barra de captura (lv)
// @description     Win+Shift+S abre uma barra de vidro: recorte, janela, tela inteira e um editor na própria tela (setas, formas, caneta, texto, números, desfoque, cores, fixar), atraso de 3 s, conta-gotas, régua, captura com rolagem, gravar vídeo (H.264 pela GPU, com o som do PC) e GIF; salva em Capturas e copia
// @version         2.1.3
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -luser32 -lole32 -loleaut32 -luuid -lruntimeobject -lwindowsapp -lmfplat -lmfreadwrite -lmfuuid -lwindowscodecs -ld3dcompiler -lshell32 -lshlwapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Barra de captura (lv)

**Win+Shift+S** (no lugar do atalho do Windows) abre uma barra de vidro ao vivo
no alto da tela, com a tela escurecida por baixo:

- **Foto**, **Vídeo** ou **GIF**, e a área: **recorte** (arraste), **janela**
  (clique numa janela) ou **tela inteira**.
- **Editor na própria tela** depois da foto: seta, linha, retângulo, elipse,
  caneta, marca-texto, bloco de texto, números, desfocar, pixelar e destacar
  uma área; 10 cores ou qualquer outra (com conta-gotas), espessura pela roda
  do mouse, contorno/translúcido/cheio, desfazer e refazer. Tudo o que foi
  desenhado pode ser movido, redimensionado e recolorido depois, e a borda da
  foto ainda estica. **Enter** copia e salva, **Ctrl+C** só copia, **Ctrl+S**
  salva como (PNG ou JPG), **Ctrl+F** fixa a foto na tela. Segure **Ctrl** ao
  soltar o mouse para copiar e salvar direto, sem o editor.
- **Rolagem** (o botão das setas): escolha a janela ou recorte a parte que rola.
  A página desce sozinha, de onde está até o fim, e vira uma imagem só. Esc,
  mexer o mouse ou o botão ■ param antes e guardam o que já foi.
- **HDR**: com o HDR do monitor ligado, jogos e vídeos HDR saem com a cor certa
  (antes estouravam para branco); o resto sai idêntico ao que está na tela.
- **Última área**: a mesma área da captura anterior, com um clique.
- **Atraso de 3 s**: a barra sai da frente e a captura acontece depois (para
  abrir um menu, por exemplo). Um clique no aviso cancela.
- **Conta-gotas**: uma lupa mostra os pixels; o clique copia a cor (#RRGGBB).
- **Régua**: arraste entre dois pontos e veja a distância em pixels.
- **Vídeo**: H.264 pelo codificador da placa de vídeo, com o som do PC
  (ligue ou desligue no botão do alto-falante). **GIF**: curto (até 20 s).
  Win+Shift+S de novo, ou o botão ■ no aviso, para.

Fotos vão para **Imagens\Capturas** e gravações para **Vídeos\Capturas**; tudo
é copiado (a foto como imagem; vídeo e GIF como arquivo). Esc ou o botão
direito fecham a barra. O aviso no fim abre o arquivo; a pasta abre no botão
ao lado.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hotkey: winShiftS
  $name: Atalho
  $name:en: Shortcut
  $options:
  - winShiftS: Win+Shift+S (no lugar do Windows)
  - ctrlShiftS: Ctrl+Shift+S
- editor: true
  $name: Abrir o editor depois da foto
  $name:en: Open the editor after a photo
  $description: Desligado, a foto é copiada e salva na hora (como segurar Ctrl ao soltar o mouse)
- audio: true
  $name: Gravar o som do PC nos vídeos (padrão)
  $name:en: Record the PC's sound in videos (default)
- videoFps: 60
  $name: Quadros por segundo do vídeo
  $name:en: Video frames per second
- gifFps: 15
  $name: Quadros por segundo do GIF
  $name:en: GIF frames per second
- gifMaxSeconds: 20
  $name: Duração máxima do GIF (s)
  $name:en: Longest GIF (s)
- gifMaxWidth: 960
  $name: Largura máxima do GIF (px)
  $name:en: Widest GIF (px)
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
#include <windowsx.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi.h>
#include <inspectable.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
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


#include <audioclient.h>
#include <codecapi.h>
#include <d3d11_4.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mmdeviceapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <deque>
#include <functional>
#include <memory>
#include <optional>

struct {
    bool ctrlShiftS = false;
    int videoFps = 60;
    int gifFps = 15;
    int gifMaxSeconds = 20;
    int gifMaxWidth = 960;
    bool audio = true;
    bool editor = true;
} g_settings;

void LoadSettings() {
    PCWSTR hotkey = Wh_GetStringSetting(L"hotkey");
    g_settings.ctrlShiftS = hotkey && wcscmp(hotkey, L"ctrlShiftS") == 0;
    Wh_FreeStringSetting(hotkey);
    g_settings.videoFps = std::clamp(Wh_GetIntSetting(L"videoFps"), 15, 120);
    g_settings.gifFps = std::clamp(Wh_GetIntSetting(L"gifFps"), 5, 30);
    g_settings.gifMaxSeconds = std::clamp(Wh_GetIntSetting(L"gifMaxSeconds"), 3, 60);
    g_settings.gifMaxWidth = std::clamp(Wh_GetIntSetting(L"gifMaxWidth"), 240, 3840);
    g_settings.audio = Wh_GetIntSetting(L"audio") != 0;
    g_settings.editor = Wh_GetIntSetting(L"editor") != 0;
}

constexpr UINT WM_CB_HOTKEY = WM_APP + 0x801;   // The shortcut.
constexpr UINT WM_CB_ESC = WM_APP + 0x802;      // Esc while the bar is open.
constexpr UINT WM_LV_FRAME = WM_APP + 0x803;    // A new capture frame.
constexpr UINT WM_CB_SAVED = WM_APP + 0x804;    // lParam: Saved* (owned by the receiver).
constexpr UINT WM_CB_RECSTOP = WM_APP + 0x805;  // A GIF reached its longest length.
constexpr UINT WM_CB_SCROLL = WM_APP + 0x806;   // The scrolling capture: wParam 1 ended; lParam the height so far.
constexpr wchar_t kOverlayClass[] = L"CaptureBarLv";
constexpr wchar_t kPillClass[] = L"CaptureBarLv.Pill";
constexpr wchar_t kPinClass[] = L"CaptureBarLv.Pin";

std::atomic<HWND> g_osdWnd{nullptr};  // The overlay (the capture code posts frames here).
std::atomic<bool> g_overlayOpen{false}, g_recording{false}, g_scrolling{false};
HANDLE g_uiThread = nullptr, g_keysThread = nullptr, g_quit = nullptr;
DWORD g_keysThreadId = 0;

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
[[clang::no_destroy]] LvFrameMeter g_meter;  // A barra: cada quadro desenhado, até sumir.

// Para a peça lv-vidro (shared/lv-vidro.h).
constexpr wchar_t kLvGlassThread[] = L"Captura: acesso";
constexpr wchar_t kLvGlassLog[] = L"Captura: a captura falhou";
constexpr bool kLvCaptureWithFrame = true;  // a barra precisa dos pixels mesmo com a moldura.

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

// ==lv-shared lv-hdr== (tools/shared.py copia shared/lv-hdr.h; editar lá, não aqui)
// lv: a foto certa de um monitor em HDR. A captura do Windows em 8 bits corta tudo o que passa do branco comum: um jogo com
// Auto HDR ou um vídeo HDR sai estourado e esbranquiçado (P-045). Aqui a tela é pedida em ponto flutuante (scRGB) e convertida
// na GPU: o que cabe no SDR sai idêntico, bit a bit; o que passa é comprimido pelo canal mais forte, que segura a cor.
//   LvHdrMonitor(monitor, &white)   o monitor está em HDR? `white`: o branco comum em scRGB (1 = 80 nits)
//   LvHdrMap::Run(...)              um quadro em ponto flutuante → uma textura BGRA8 (com `ease`, o pico anda devagar: gravação)
//   LvHdrShot(...)                  uma foto só do monitor, já convertida (~30 ms); falso: use a de 8 bits
// Precisa de: lv-vidro (interfaces da captura) antes, e -ld3dcompiler nas opções do mod.
#include <d3dcompiler.h>
#include <dxgi1_6.h>

inline bool LvHdrMonitor(HMONITOR monitor, float* white) {
    *white = 1;
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) return false;
    ComPtr<IDXGIFactory1> factory;  // Uma nova a cada vez: ela guarda o que viu ao nascer.
    if (FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))) return false;
    bool hdr = false;
    ComPtr<IDXGIAdapter1> adapter;
    for (UINT i = 0; !hdr && factory->EnumAdapters1(i, adapter.ReleaseAndGetAddressOf()) == S_OK; i++) {
        ComPtr<IDXGIOutput> output;
        for (UINT j = 0; adapter->EnumOutputs(j, output.ReleaseAndGetAddressOf()) == S_OK; j++) {
            ComPtr<IDXGIOutput6> output6;
            DXGI_OUTPUT_DESC1 desc{};
            if (FAILED(output.As(&output6)) || FAILED(output6->GetDesc1(&desc)) || desc.Monitor != monitor) continue;
            hdr = desc.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020;
        }
    }
    if (!hdr) return false;
    UINT32 paths = 0, modes = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &paths, &modes) != ERROR_SUCCESS) return false;
    std::vector<DISPLAYCONFIG_PATH_INFO> path(paths);
    std::vector<DISPLAYCONFIG_MODE_INFO> mode(modes);
    if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &paths, path.data(), &modes, mode.data(), nullptr) != ERROR_SUCCESS) return false;
    for (UINT32 i = 0; i < paths; i++) {
        DISPLAYCONFIG_SOURCE_DEVICE_NAME source{};
        source.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME, sizeof(source), path[i].sourceInfo.adapterId, path[i].sourceInfo.id};
        if (DisplayConfigGetDeviceInfo(&source.header) != ERROR_SUCCESS || wcscmp(source.viewGdiDeviceName, info.szDevice)) continue;
        DISPLAYCONFIG_SDR_WHITE_LEVEL level{};
        level.header = {DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL, sizeof(level), path[i].targetInfo.adapterId, path[i].targetInfo.id};
        if (DisplayConfigGetDeviceInfo(&level.header) != ERROR_SUCCESS || !level.SDRWhiteLevel) return false;
        *white = level.SDRWhiteLevel / 1000.0f;
        return true;
    }
    return false;
}

struct LvHdrMap {
    ComPtr<ID3D11ComputeShader> peak, settle;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> pixel;
    ComPtr<ID3D11Buffer> constants, state;
    ComPtr<ID3D11UnorderedAccessView> stateWrite;
    ComPtr<ID3D11ShaderResourceView> stateRead;
    bool first = true;

    bool Make(ID3D11Device* device) {
        static const char kCode[] = R"(
cbuffer C : register(b0) { uint2 at; uint2 size; float scale; float ease; uint2 from; };
Texture2D<float4> shot : register(t0);
ByteAddressBuffer seen : register(t1);
RWByteAddressBuffer state : register(u0);
groupshared uint strongest;
[numthreads(16, 16, 1)] void peak(uint3 id : SV_DispatchThreadID, uint index : SV_GroupIndex) {
    if (index == 0) strongest = 0;
    GroupMemoryBarrierWithGroupSync();
    if (all(id.xy < size)) {
        float3 c = shot.Load(int3(at + id.xy, 0)).rgb;
        InterlockedMax(strongest, asuint(min(max(max(c.r, max(c.g, c.b)) * scale, 0), 100)));
    }
    GroupMemoryBarrierWithGroupSync();
    if (index == 0) state.InterlockedMax(0, strongest);
}
[numthreads(1, 1, 1)] void settle() {
    float now = max(asfloat(state.Load(0)), 1), before = max(asfloat(state.Load(4)), 1);
    state.Store(4, asuint(lerp(before, now, ease)));
    state.Store(0, 0);
}
float4 vertex(uint id : SV_VertexID) : SV_Position { return float4(id == 2 ? 3 : -1, id == 1 ? 3 : -1, 0, 1); }
float4 pixel(float4 p : SV_Position) : SV_Target {
    float3 c = max(shot.Load(int3(from + uint2(p.xy), 0)).rgb * scale, 0);
    float top = max(asfloat(seen.Load(4)), 1), strong = max(c.r, max(c.g, c.b));
    const float knee = 0.6;
    if (top > 1.004 && strong > knee) {  // 1,004: o arredondamento de uma tela comum não conta.
        float a = min((strong - knee) / (1 - knee), (top - knee) / (1 - knee)), whole = (top - knee) / (1 - knee);
        c *= (knee + (1 - knee) * a * (1 + a / (whole * whole)) / (1 + a)) / strong;
    }
    c = saturate(c);
    return float4(c <= 0.0031308 ? c * 12.92 : 1.055 * pow(c, 1 / 2.4) - 0.055, 1);
})";
        auto compile = [&](const char* entry, const char* target, ComPtr<ID3DBlob>& out) {
            return SUCCEEDED(D3DCompile(kCode, sizeof(kCode) - 1, nullptr, nullptr, nullptr, entry, target, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &out,
                                        nullptr));
        };
        // Compilados uma vez por processo (~50 ms).
        [[clang::no_destroy]] static ComPtr<ID3DBlob> a, b, c, d;
        static std::mutex once;
        {
            std::lock_guard lock(once);
            if (!d && (!compile("peak", "cs_5_0", a) || !compile("settle", "cs_5_0", b) || !compile("vertex", "vs_5_0", c) ||
                       !compile("pixel", "ps_5_0", d))) {
                return false;
            }
        }
        D3D11_BUFFER_DESC cb{32, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        D3D11_BUFFER_DESC raw{16, D3D11_USAGE_DEFAULT, D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE, 0,
                              D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0};
        const UINT zeros[4]{};
        D3D11_SUBRESOURCE_DATA zero{zeros, 0, 0};
        D3D11_UNORDERED_ACCESS_VIEW_DESC write{};
        write.Format = DXGI_FORMAT_R32_TYPELESS;
        write.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        write.Buffer = {0, 4, D3D11_BUFFER_UAV_FLAG_RAW};
        D3D11_SHADER_RESOURCE_VIEW_DESC read{};
        read.Format = DXGI_FORMAT_R32_TYPELESS;
        read.ViewDimension = D3D11_SRV_DIMENSION_BUFFEREX;
        read.BufferEx = {0, 4, D3D11_BUFFEREX_SRV_FLAG_RAW};
        first = true;
        return SUCCEEDED(device->CreateComputeShader(a->GetBufferPointer(), a->GetBufferSize(), nullptr, &peak)) &&
               SUCCEEDED(device->CreateComputeShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &settle)) &&
               SUCCEEDED(device->CreateVertexShader(c->GetBufferPointer(), c->GetBufferSize(), nullptr, &vertex)) &&
               SUCCEEDED(device->CreatePixelShader(d->GetBufferPointer(), d->GetBufferSize(), nullptr, &pixel)) &&
               SUCCEEDED(device->CreateBuffer(&cb, nullptr, &constants)) && SUCCEEDED(device->CreateBuffer(&raw, &zero, &state)) &&
               SUCCEEDED(device->CreateUnorderedAccessView(state.Get(), &write, &stateWrite)) &&
               SUCCEEDED(device->CreateShaderResourceView(state.Get(), &read, &stateRead));
    }

    // `area`: o pedaço de `source` (ponto flutuante) que enche `out` (BGRA8, alvo de desenho, do tamanho da área). `focus`: de onde
    // sai o pico.
    bool Run(ID3D11Device* device, ID3D11DeviceContext* ctx, ID3D11Texture2D* source, RECT area, RECT focus, ID3D11Texture2D* out,
             float white, float ease = 1) {
        ComPtr<ID3D11ShaderResourceView> view;
        ComPtr<ID3D11RenderTargetView> target;
        if (!pixel || FAILED(device->CreateShaderResourceView(source, nullptr, &view)) ||
            FAILED(device->CreateRenderTargetView(out, nullptr, &target))) {
            return false;
        }
        const UINT w = area.right - area.left, h = area.bottom - area.top;
        struct {
            UINT at[2], size[2];
            float scale, ease;
            UINT from[2];
        } c{{UINT(focus.left), UINT(focus.top)}, {UINT(focus.right - focus.left), UINT(focus.bottom - focus.top)}, 1 / white,
            first ? 1 : ease, {UINT(area.left), UINT(area.top)}};
        first = false;
        ctx->UpdateSubresource(constants.Get(), 0, nullptr, &c, 0, 0);
        ID3D11ShaderResourceView* views[] = {view.Get(), nullptr};
        ID3D11UnorderedAccessView* noWrite = nullptr;
        ctx->CSSetConstantBuffers(0, 1, constants.GetAddressOf());
        ctx->CSSetShaderResources(0, 2, views);
        ctx->CSSetUnorderedAccessViews(0, 1, stateWrite.GetAddressOf(), nullptr);
        ctx->CSSetShader(peak.Get(), nullptr, 0);
        ctx->Dispatch((c.size[0] + 15) / 16, (c.size[1] + 15) / 16, 1);
        ctx->CSSetShader(settle.Get(), nullptr, 0);
        ctx->Dispatch(1, 1, 1);
        ctx->CSSetUnorderedAccessViews(0, 1, &noWrite, nullptr);
        ID3D11ShaderResourceView* none[2]{};
        ctx->CSSetShaderResources(0, 2, none);
        views[1] = stateRead.Get();
        const D3D11_VIEWPORT port{0, 0, float(w), float(h), 0, 1};
        ctx->IASetInputLayout(nullptr);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->RSSetState(nullptr);
        ctx->RSSetViewports(1, &port);
        ctx->OMSetBlendState(nullptr, nullptr, ~0u);
        ctx->OMSetDepthStencilState(nullptr, 0);
        ctx->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
        ctx->VSSetShader(vertex.Get(), nullptr, 0);
        ctx->GSSetShader(nullptr, nullptr, 0);
        ctx->PSSetShader(pixel.Get(), nullptr, 0);
        ctx->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
        ctx->PSSetShaderResources(0, 2, views);
        ctx->Draw(3, 0);
        ctx->PSSetShaderResources(0, 2, none);
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
        return true;
    }
};

// Uma foto do pedaço `area` do monitor (em pixels dele), convertida: BGRA, de cima para baixo. Num aparelho D3D só dela, para nunca
// esperar pelo vidro. O pico é o de `focus`, o que interessa: um vídeo HDR no canto não escurece o recorte de um texto.
inline bool LvHdrShot(HMONITOR monitor, float white, RECT area, RECT focus, std::vector<BYTE>& pixels) {
    try {
        ComPtr<ID3D11Device> device;
        ComPtr<ID3D11DeviceContext> ctx;
        const D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
        winrt::check_hresult(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, &level, 1,
                                               D3D11_SDK_VERSION, &device, nullptr, &ctx));
        LvHdrMap map;
        if (!map.Make(device.Get())) return false;
        auto factory = winrt::get_activation_factory<capture::GraphicsCaptureItem>();
        winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
        winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                                 ->QueryInterface(kIID_IGraphicsCaptureItemInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &raw));
        capture::GraphicsCaptureItem item{raw, winrt::take_ownership_from_abi};
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(device.As(&dxgi));
        winrt::com_ptr<::IInspectable> inspectable;
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dxgi.Get(), inspectable.put()));
        auto pool = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            inspectable.as<direct3d11::IDirect3DDevice>(), directx::DirectXPixelFormat::R16G16B16A16Float, 1, item.Size());
        auto session = pool.CreateCaptureSession(item);
        try { session.IsBorderRequired(false); } catch (...) {}
        try { session.IsCursorCaptureEnabled(false); } catch (...) {}
        winrt::handle arrived{CreateEventW(nullptr, FALSE, FALSE, nullptr)};
        const HANDLE wake = arrived.get();
        auto token = pool.FrameArrived([wake](auto&&, auto&&) { SetEvent(wake); });
        session.StartCapture();
        bool ok = false;
        if (WaitForSingleObject(wake, 400) == WAIT_OBJECT_0) {
            if (auto frame = pool.TryGetNextFrame()) {
                winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
                winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(frame.Surface()))
                                         ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess, access.put_void()));
                ComPtr<ID3D11Texture2D> source, out, staging;
                winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D), reinterpret_cast<void**>(source.GetAddressOf())));
                D3D11_TEXTURE2D_DESC desc{};
                source->GetDesc(&desc);
                const UINT w = area.right - area.left, h = area.bottom - area.top;
                D3D11_TEXTURE2D_DESC to{};
                to.Width = w;
                to.Height = h;
                to.MipLevels = to.ArraySize = 1;
                to.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                to.SampleDesc.Count = 1;
                to.BindFlags = D3D11_BIND_RENDER_TARGET;
                if (area.left >= 0 && area.top >= 0 && area.right <= LONG(desc.Width) && area.bottom <= LONG(desc.Height)) {
                    winrt::check_hresult(device->CreateTexture2D(&to, nullptr, &out));
                    to.BindFlags = 0;
                    to.Usage = D3D11_USAGE_STAGING;
                    to.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                    winrt::check_hresult(device->CreateTexture2D(&to, nullptr, &staging));
                    D3D11_MAPPED_SUBRESOURCE m{};
                    if (map.Run(device.Get(), ctx.Get(), source.Get(), area, focus, out.Get(), white)) {
                        ctx->CopyResource(staging.Get(), out.Get());
                        if (SUCCEEDED(ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &m))) {
                            pixels.resize(size_t(w) * h * 4);
                            for (UINT y = 0; y < h; y++) {
                                memcpy(pixels.data() + size_t(y) * w * 4, static_cast<BYTE*>(m.pData) + size_t(y) * m.RowPitch, size_t(w) * 4);
                            }
                            ctx->Unmap(staging.Get(), 0);
                            ok = true;
                        }
                    }
                }
                frame.Close();
            }
        }
        try { pool.FrameArrived(token); } catch (...) {}
        try { session.Close(); } catch (...) {}
        try { pool.Close(); } catch (...) {}
        return ok;
    } catch (...) {
        return false;
    }
}
// ==/lv-shared lv-hdr==

// ==lv-shared lv-costura== (tools/shared.py copia shared/lv-costura.h; editar lá, não aqui)
// lv: emenda fotos de uma janela que rola numa imagem comprida (captura com rolagem). Só contas, sem Windows: o teste
// (tools/test/src/costura.cpp) roda com páginas desenhadas.
//   LvStitch s;  s.Begin(w, h, pixels);  s.Add(pixels, esperado) → quantos pixels a página andou (0: nada, -1: não achou a emenda)
// Os pixels são BGRA, de cima para baixo. O que não se mexe entre duas fotos (cabeçalho e rodapé presos, barras laterais) não
// conta para achar a emenda; o cabeçalho fica só no topo e o rodapé só no fim.
struct LvStitch {
    static constexpr int kCols = 48;
    int w = 0, h = 0, at = 0;       // `at`: onde a última foto começa na imagem.
    std::vector<BYTE> image;        // w × (at + h).
    std::vector<int> cells;         // A média de cada pedaço de linha da última foto.

    int Height() const { return at + h; }

    std::vector<int> CellsOf(const std::vector<BYTE>& p) const {
        std::vector<int> out(size_t(h) * kCols);
        for (int y = 0; y < h; y++) {
            const BYTE* row = p.data() + size_t(y) * w * 4;
            for (int c = 0; c < kCols; c++) {
                const int from = w * c / kCols, to = std::max(from + 1, w * (c + 1) / kCols);
                int sum = 0;
                for (int x = from; x < to && x < w; x++) sum += row[x * 4] + 2 * row[x * 4 + 1] + row[x * 4 + 2];
                out[size_t(y) * kCols + c] = sum * 4 / (to - from);  // Em 1/16 de tom.
            }
        }
        return out;
    }
    static bool Near(int a, int b) { return std::abs(a - b) <= 24; }  // 1,5 tom.

    // Quanto de duas fotos seguidas é diferente (0 a 1): a rolagem suave ainda anda?
    static double Changed(const std::vector<int>& a, const std::vector<int>& b) {
        size_t n = 0;
        for (size_t i = 0; i < a.size(); i++) n += !Near(a[i], b[i]);
        return a.empty() ? 0 : double(n) / a.size();
    }

    void Begin(int width, int height, const std::vector<BYTE>& pixels) {
        w = width;
        h = height;
        at = 0;
        image = pixels;
        cells = CellsOf(pixels);
    }

    int Add(const std::vector<BYTE>& pixels, int expected) {
        std::vector<int> now = CellsOf(pixels);
        // As linhas de cima e de baixo que ficaram iguais: presas (ou vazias, e aí tanto faz).
        auto same = [&](int y) {
            for (int c = 0; c < kCols; c++) {
                if (!Near(cells[size_t(y) * kCols + c], now[size_t(y) * kCols + c])) return false;
            }
            return true;
        };
        int head = 0, foot = 0;
        while (head < h && same(head)) head++;
        if (head == h) return 0;
        while (foot < h - head && same(h - 1 - foot)) foot++;
        // Os pedaços que dizem alguma coisa: mudaram de uma foto para a outra e não são fundo liso.
        struct Cell {
            int y, c, value;
        };
        std::vector<Cell> marks;
        for (int y = head; y < h - foot; y++) {
            for (int c = 0; c < kCols; c++) {
                const size_t i = size_t(y) * kCols + c;
                const bool edge = (y > 0 && !Near(now[i], now[i - kCols])) || (y + 1 < h && !Near(now[i], now[i + kCols]));
                if (edge && !Near(now[i], cells[i])) marks.push_back({y, c, now[i]});
            }
        }
        if (marks.size() < 12) {  // Quase nada se mexeu: um cursor piscando, um relógio. Não é rolagem.
            cells = std::move(now);
            return 0;
        }
        const int longest = h - foot - head - std::max(16, (h - foot - head) / 10);
        double best = 0;
        std::vector<double> score(std::max(1, longest + 1));
        for (int d = 1; d <= longest; d++) {
            int hit = 0, seen = 0;
            for (const Cell& m : marks) {
                if (m.y + d >= h - foot) break;
                seen++;
                hit += Near(cells[size_t(m.y + d) * kCols + m.c], m.value);
            }
            if (seen >= 12 && seen >= int(marks.size()) / 12) score[d] = double(hit) / seen;
            best = std::max(best, score[d]);
        }
        if (best < 0.6) return -1;
        // Empate (linhas repetidas de uma tabela): a mais perto do passo de antes. Quanto melhor o casamento, menor a folga: linhas que
        // só mudam no número perdem por menos de 1% para as certas (P-055).
        const double slack = std::clamp(2 * (1 - best), 0.002, 0.02);
        int found = 0;
        for (int d = 1; d <= longest; d++) {
            if (score[d] < best - slack) continue;
            if (!found || std::abs(d - expected) < std::abs(found - expected)) found = d;
        }
        // Longe do passo esperado, só um casamento bom: num salto maior que a foto, linhas parecidas casam no lugar errado (nota
        // 0,75 na página do teste), e um pedaço some sem aviso (P-055). Um passo certo com um vídeo no meio tem 0,87. Quem chama
        // volta um pouco e tenta passos menores.
        if (score[found] < 0.82 && std::abs(found - expected) > std::max(24, expected / 4)) return -1;
        // Até onde vai o cabeçalho preso: a divisa que melhor explica as linhas, paradas acima dela e andando abaixo. (Uma barra de
        // título que só mudou de cor não casa com nenhuma das duas, e fica do lado das vizinhas.)
        head = 0;
        for (int y = 0, sum = 0, top = 0; y + found < h - foot; y++) {
            for (int c = 0; c < kCols; c++) {
                const int v = now[size_t(y) * kCols + c];
                sum += Near(cells[size_t(y) * kCols + c], v) - Near(cells[size_t(y + found) * kCols + c], v);
            }
            if (sum > top) {
                top = sum;
                head = y + 1;
            }
        }
        at += found;
        image.resize(size_t(w) * 4 * (at + h));
        // Por cima do fim da foto anterior: o rodapé preso dela some debaixo da página.
        memcpy(image.data() + size_t(at + head) * w * 4, pixels.data() + size_t(head) * w * 4, size_t(h - head) * w * 4);
        cells = std::move(now);
        return found;
    }
};
// ==/lv-shared lv-costura==


////////////////////////////////////////////////////////////////////////////////
// Live glass: a WGC capture of the monitor (the card's window is excluded
// from capture), blurred by D2D on each new frame while the card shows.


////////////////////////////////////////////////////////////////////////////////
// Files and the clipboard.

std::wstring KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR path = nullptr;
    std::wstring out;
    if (SUCCEEDED(SHGetKnownFolderPath(id, KF_FLAG_CREATE, nullptr, &path)) && path) out = path;
    CoTaskMemFree(path);
    return out;
}

// Imagens\Capturas or Vídeos\Capturas, with the date and time in the name.
std::wstring NewFilePath(bool video, const wchar_t* stem, const wchar_t* ext) {
    std::wstring folder = KnownFolder(video ? FOLDERID_Videos : FOLDERID_Pictures);
    if (folder.empty()) return {};
    folder += L"\\Capturas";
    CreateDirectoryW(folder.c_str(), nullptr);
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t base[128];
    swprintf_s(base, L"%s %04d-%02d-%02d %02d-%02d-%02d", stem, t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute,
               t.wSecond);
    std::wstring path = folder + L"\\" + base + ext;
    for (int i = 2; GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES && i < 100; i++) {
        path = folder + L"\\" + base + L" (" + std::to_wstring(i) + L")" + ext;
    }
    return path;
}

struct Saved {
    std::wstring path;        // The file (empty: nothing saved).
    std::wstring text;        // What the pill says.
    std::vector<BYTE> png;    // An image: its PNG...
    std::vector<BYTE> dib;    // ...and a DIB for the apps that only read that.
    std::wstring clipText;    // Or text (the color).
    bool fileOnClipboard = false;  // A recording: the file itself is copied.
    UINT32 swatch = 0xFFFFFFFF;    // The color, for the pill.
};

bool PutOnClipboard(HWND owner, const Saved& saved) {
    // Another app may have it for a moment (a clipboard history reads it at every copy).
    for (int i = 0; !OpenClipboard(owner); i++) {
        if (i == 20) return false;
        Sleep(15);
    }
    EmptyClipboard();
    auto put = [](UINT format, const void* data, size_t size) {
        HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, size);
        if (!mem) return;
        if (void* p = GlobalLock(mem)) {
            memcpy(p, data, size);
            GlobalUnlock(mem);
            if (SetClipboardData(format, mem)) return;
        }
        GlobalFree(mem);
    };
    if (!saved.dib.empty()) put(CF_DIB, saved.dib.data(), saved.dib.size());
    if (!saved.png.empty()) put(RegisterClipboardFormatW(L"PNG"), saved.png.data(), saved.png.size());
    if (!saved.clipText.empty()) {
        put(CF_UNICODETEXT, saved.clipText.c_str(), (saved.clipText.size() + 1) * sizeof(wchar_t));
    }
    if (saved.fileOnClipboard && !saved.path.empty()) {
        std::vector<BYTE> drop(sizeof(DROPFILES) + (saved.path.size() + 2) * sizeof(wchar_t));
        auto* files = reinterpret_cast<DROPFILES*>(drop.data());
        files->pFiles = sizeof(DROPFILES);
        files->fWide = TRUE;
        memcpy(drop.data() + sizeof(DROPFILES), saved.path.c_str(), saved.path.size() * sizeof(wchar_t));
        put(CF_HDROP, drop.data(), drop.size());
        DWORD effect = DROPEFFECT_COPY;
        put(RegisterClipboardFormatW(CFSTR_PREFERREDDROPEFFECT), &effect, sizeof(effect));
    }
    CloseClipboard();
    return true;
}

// What the photo becomes: copied and saved, only copied, saved where the user says, or also kept on the screen.
enum class Finish { Both, CopyOnly, Ask, Pin };

// The threads that write a file (the "Salvar como" window lives on one): the mod can't go before them, or Explorer would
// run code that is gone (P-062).
std::mutex g_savingMutex;
[[clang::no_destroy]] std::vector<HANDLE> g_saving;
void KeepSaving(HANDLE thread) {
    if (!thread) return;
    std::lock_guard lock(g_savingMutex);
    std::erase_if(g_saving, [](HANDLE h) { return WaitForSingleObject(h, 0) == WAIT_OBJECT_0 && CloseHandle(h); });
    g_saving.push_back(thread);
}

// "Salvar como": the path, empty if the user gave up. On a thread of its own.
std::wstring AskPath() {
    std::wstring out;
    // Over everything and in the foreground: the bar has just closed and the app of before has the keyboard.
    HWND owner = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"Static", L"", WS_POPUP, GetSystemMetrics(SM_CXSCREEN) / 2,
                                 GetSystemMetrics(SM_CYSCREEN) / 3, 0, 0, nullptr, nullptr, nullptr, nullptr);
    SetForegroundWindow(owner);
    ComPtr<IFileSaveDialog> dialog;
    ComPtr<IShellItem> folder, chosen;
    const std::wstring suggested = NewFilePath(false, L"Captura", L".png");
    if (SUCCEEDED(CoCreateInstance(CLSID_FileSaveDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog)))) {
        const COMDLG_FILTERSPEC types[] = {{L"PNG", L"*.png"}, {L"JPG", L"*.jpg"}};
        dialog->SetFileTypes(2, types);
        dialog->SetDefaultExtension(L"png");
        dialog->SetFileName(PathFindFileNameW(suggested.c_str()));
        if (SUCCEEDED(SHCreateItemFromParsingName(suggested.substr(0, suggested.rfind(L'\\')).c_str(), nullptr,
                                                  IID_PPV_ARGS(&folder)))) {
            dialog->SetDefaultFolder(folder.Get());
        }
        PWSTR path = nullptr;
        if (dialog->Show(owner) == S_OK && SUCCEEDED(dialog->GetResult(&chosen)) &&
            SUCCEEDED(chosen->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
            out = path;
            CoTaskMemFree(path);
        }
    }
    DestroyWindow(owner);
    return out;
}

// BGRA pixels (top-down) → a PNG on disk and in memory, and a DIB.
void SavePhoto(std::vector<BYTE> pixels, int w, int h, Finish how, const std::wstring& done = L"Captura copiada e salva") {
    HANDLE thread = LvThread(L"Captura: salvar", [pixels = std::move(pixels), w, h, how, done]() mutable {
        auto saved = std::make_unique<Saved>();
        if (SUCCEEDED(CoInitializeEx(nullptr, how == Finish::Ask ? COINIT_APARTMENTTHREADED : COINIT_MULTITHREADED))) {
            ComPtr<IWICImagingFactory> wic;
            if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                           IID_PPV_ARGS(&wic)))) {
                auto encode = [&](IStream* stream, REFGUID container) {
                    ComPtr<IWICBitmapEncoder> encoder;
                    ComPtr<IWICBitmapFrameEncode> frame;
                    ComPtr<IPropertyBag2> props;
                    ComPtr<IWICBitmap> bitmap;
                    // The encoder may pick another pixel format (24 bits):
                    // WriteSource converts, WritePixels would not.
                    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGR;
                    auto fine = [&](IPropertyBag2* bag) {
                        if (container != GUID_ContainerFormatJpeg) return true;
                        PROPBAG2 name{};
                        name.pstrName = const_cast<LPOLESTR>(L"ImageQuality");
                        VARIANT quality{};
                        quality.vt = VT_R4;
                        quality.fltVal = 0.95f;
                        return SUCCEEDED(bag->Write(1, &name, &quality));
                    };
                    return SUCCEEDED(wic->CreateBitmapFromMemory(w, h, GUID_WICPixelFormat32bppBGR, w * 4,
                                                                 static_cast<UINT>(pixels.size()), pixels.data(),
                                                                 &bitmap)) &&
                           SUCCEEDED(wic->CreateEncoder(container, nullptr, &encoder)) &&
                           SUCCEEDED(encoder->Initialize(stream, WICBitmapEncoderNoCache)) &&
                           SUCCEEDED(encoder->CreateNewFrame(&frame, &props)) && fine(props.Get()) &&
                           SUCCEEDED(frame->Initialize(props.Get())) && SUCCEEDED(frame->SetSize(w, h)) &&
                           SUCCEEDED(frame->SetPixelFormat(&format)) &&
                           SUCCEEDED(frame->WriteSource(bitmap.Get(), nullptr)) && SUCCEEDED(frame->Commit()) &&
                           SUCCEEDED(encoder->Commit());
                };
                ComPtr<IStream> memory;
                if (SUCCEEDED(CreateStreamOnHGlobal(nullptr, TRUE, &memory)) && encode(memory.Get(), GUID_ContainerFormatPng)) {
                    HGLOBAL global = nullptr;
                    STATSTG stat{};
                    if (SUCCEEDED(GetHGlobalFromStream(memory.Get(), &global)) &&
                        SUCCEEDED(memory->Stat(&stat, STATFLAG_NONAME))) {
                        if (void* p = GlobalLock(global)) {
                            saved->png.assign(static_cast<BYTE*>(p), static_cast<BYTE*>(p) + stat.cbSize.QuadPart);
                            GlobalUnlock(global);
                        }
                    }
                }
                std::wstring path;
                if (how == Finish::Ask) path = AskPath();
                else if (how != Finish::CopyOnly) path = NewFilePath(false, L"Captura", L".png");
                const wchar_t* ext = PathFindExtensionW(path.c_str());
                if (!_wcsicmp(ext, L".jpg") || !_wcsicmp(ext, L".jpeg")) {
                    ComPtr<IStream> file;
                    if (SUCCEEDED(SHCreateStreamOnFileEx(path.c_str(), STGM_WRITE | STGM_CREATE, FILE_ATTRIBUTE_NORMAL, TRUE, nullptr,
                                                         &file)) &&
                        encode(file.Get(), GUID_ContainerFormatJpeg)) {
                        saved->path = path;
                    }
                } else if (!path.empty() && !saved->png.empty()) {
                    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                                              how == Finish::Ask ? CREATE_ALWAYS : CREATE_NEW,  // The dialog asked.
                                              FILE_ATTRIBUTE_NORMAL, nullptr);
                    if (file != INVALID_HANDLE_VALUE) {
                        DWORD written = 0;
                        if (WriteFile(file, saved->png.data(), static_cast<DWORD>(saved->png.size()), &written,
                                      nullptr) &&
                            written == saved->png.size()) {
                            saved->path = path;
                        }
                        CloseHandle(file);
                    }
                }
            }
            CoUninitialize();
        }
        // The DIB: bottom-up, 32 bits, opaque.
        BITMAPINFOHEADER header{sizeof(header)};
        header.biWidth = w;
        header.biHeight = h;
        header.biPlanes = 1;
        header.biBitCount = 32;
        header.biCompression = BI_RGB;
        header.biSizeImage = static_cast<DWORD>(w) * h * 4;
        saved->dib.resize(sizeof(header) + header.biSizeImage);
        memcpy(saved->dib.data(), &header, sizeof(header));
        for (int y = 0; y < h; y++) {
            BYTE* dst = saved->dib.data() + sizeof(header) + static_cast<size_t>(h - 1 - y) * w * 4;
            const BYTE* src = pixels.data() + static_cast<size_t>(y) * w * 4;
            memcpy(dst, src, static_cast<size_t>(w) * 4);
            for (int x = 0; x < w; x++) dst[x * 4 + 3] = 0xFF;
        }
        saved->text = how == Finish::CopyOnly ? L"Captura copiada"
                      : saved->path.empty()   ? L"Captura copiada (não foi salva)"
                      : how == Finish::Pin    ? L"Fixada na tela: a roda muda o tamanho, o botão direito fecha"
                                              : done;
        HWND owner = g_osdWnd;
        if (!owner || !PostMessageW(owner, WM_CB_SAVED, 0, reinterpret_cast<LPARAM>(saved.get()))) return;
        saved.release();
    });
    KeepSaving(thread);
}

////////////////////////////////////////////////////////////////////////////////
// Recording: its own D3D11 device and WGC session (with the pointer), so the
// encoder never shares a device with the glass. MP4: H.264 by the GPU's
// encoder through Media Foundation (+ AAC of what the PC plays). GIF: frames
// read back and written by WIC on a thread of its own.

struct GifFrame {
    std::vector<BYTE> pixels;
    LONGLONG time = 0;  // 100 ns since the start.
};

// BGRA → NV12 on the GPU, with the matrix said out loud: BT.709, 16–235. Left to itself the sink writer's own converter uses BT.601,
// which players read as 709: strong colors came out shifted (P-045).
struct VideoColors {
    ComPtr<ID3D11VideoDevice> device;
    ComPtr<ID3D11VideoContext1> context;
    ComPtr<ID3D11VideoProcessorEnumerator> modes;
    ComPtr<ID3D11VideoProcessor> processor;

    bool Make(ID3D11Device* d3d, ID3D11DeviceContext* ctx, UINT w, UINT h) {
        D3D11_VIDEO_PROCESSOR_CONTENT_DESC desc{D3D11_VIDEO_FRAME_FORMAT_PROGRESSIVE, {60, 1}, w, h, {60, 1}, w, h, D3D11_VIDEO_USAGE_OPTIMAL_QUALITY};
        if (FAILED(d3d->QueryInterface(IID_PPV_ARGS(&device))) || FAILED(ctx->QueryInterface(IID_PPV_ARGS(&context))) ||
            FAILED(device->CreateVideoProcessorEnumerator(&desc, &modes)) || FAILED(device->CreateVideoProcessor(modes.Get(), 0, &processor))) {
            processor.Reset();
            return false;
        }
        context->VideoProcessorSetStreamColorSpace1(processor.Get(), 0, DXGI_COLOR_SPACE_RGB_FULL_G22_NONE_P709);
        context->VideoProcessorSetOutputColorSpace1(processor.Get(), DXGI_COLOR_SPACE_YCBCR_STUDIO_G22_LEFT_P709);
        context->VideoProcessorSetStreamAutoProcessingMode(processor.Get(), 0, FALSE);  // No "enhancements" of the driver.
        return true;
    }

    bool Run(ID3D11Texture2D* from, ID3D11Texture2D* to) {
        D3D11_VIDEO_PROCESSOR_INPUT_VIEW_DESC in{};
        in.ViewDimension = D3D11_VPIV_DIMENSION_TEXTURE2D;
        D3D11_VIDEO_PROCESSOR_OUTPUT_VIEW_DESC out{};
        out.ViewDimension = D3D11_VPOV_DIMENSION_TEXTURE2D;
        ComPtr<ID3D11VideoProcessorInputView> input;
        ComPtr<ID3D11VideoProcessorOutputView> output;
        if (FAILED(device->CreateVideoProcessorInputView(from, modes.Get(), &in, &input)) ||
            FAILED(device->CreateVideoProcessorOutputView(to, modes.Get(), &out, &output))) {
            return false;
        }
        D3D11_VIDEO_PROCESSOR_STREAM stream{};
        stream.Enable = TRUE;
        stream.pInputSurface = input.Get();
        return SUCCEEDED(context->VideoProcessorBlt(processor.Get(), output.Get(), 0, 1, &stream));
    }
};

struct Recorder {
    bool gif = false, audio = false;
    std::wstring path;
    RECT crop{};  // In the monitor's pixels.
    int w = 0, h = 0;
    LARGE_INTEGER start{};
    LONGLONG interval = 0;  // 100 ns between frames.
    LONGLONG lastVideo = -1;
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IMFDXGIDeviceManager> manager;
    ComPtr<IMFSinkWriter> writer;
    DWORD videoStream = 0, audioStream = 0;
    std::mutex writeMutex;
    ComPtr<ID3D11Texture2D> lastTexture, staging;
    bool hdr = false;  // The monitor is in HDR: frames come in floating point and go through `map`.
    float white = 1;
    LvHdrMap map;
    ComPtr<ID3D11Texture2D> converted;  // GIF; the video's BGRA picture before NV12.
    VideoColors colors;
    capture::GraphicsCaptureItem item{nullptr};
    capture::Direct3D11CaptureFramePool pool{nullptr};
    capture::GraphicsCaptureSession session{nullptr};
    winrt::event_token token{};
    std::atomic<bool> running{false};
    // Audio.
    ComPtr<IAudioClient> audioClient;
    ComPtr<IAudioCaptureClient> audioCapture;
    UINT32 rate = 48000, channels = 2;
    bool floatInput = true;
    WORD inBits = 32;
    HANDLE audioThread = nullptr, audioStop = nullptr;
    // GIF.
    std::mutex gifMutex;
    std::deque<GifFrame> gifQueue;
    HANDLE gifThread = nullptr, gifWake = nullptr;
    bool gifEnd = false;
    LONGLONG endTime = 0;
};
[[clang::no_destroy]] std::unique_ptr<Recorder> g_rec;
std::atomic<int> g_recCalls{0};  // OnRecFrame calls running now.
constexpr GUID kSubtypeFloat{0x00000003, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71}};
bool g_mfStarted = false;

LONGLONG Since100ns(LARGE_INTEGER start) {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (now.QuadPart - start.QuadPart) * 10000000LL / freq.QuadPart;
}

HRESULT WriteVideo(Recorder& r, ID3D11Texture2D* texture, LONGLONG time) {
    ComPtr<IMFMediaBuffer> buffer;
    ComPtr<IMFSample> sample;
    HRESULT hr = MFCreateDXGISurfaceBuffer(__uuidof(ID3D11Texture2D), texture, 0, FALSE, &buffer);
    if (FAILED(hr)) return hr;
    ComPtr<IMF2DBuffer> buffer2d;
    DWORD length = 0;
    if (SUCCEEDED(buffer.As(&buffer2d)) && SUCCEEDED(buffer2d->GetContiguousLength(&length))) {
        buffer->SetCurrentLength(length);
    }
    if (FAILED(hr = MFCreateSample(&sample)) || FAILED(hr = sample->AddBuffer(buffer.Get()))) return hr;
    sample->SetSampleTime(time);
    sample->SetSampleDuration(r.interval);
    std::lock_guard lock(r.writeMutex);
    return r.writer ? r.writer->WriteSample(r.videoStream, sample.Get()) : E_FAIL;
}

// The recorded area of a frame, as BGRA8.
bool CopyRecorded(Recorder& r, ID3D11Texture2D* source, ID3D11Texture2D* to) {
    if (!r.hdr) {
        const D3D11_BOX box{static_cast<UINT>(r.crop.left), static_cast<UINT>(r.crop.top), 0, static_cast<UINT>(r.crop.left + r.w),
                            static_cast<UINT>(r.crop.top + r.h), 1};
        r.context->CopySubresourceRegion(to, 0, 0, 0, 0, source, 0, &box);
        return true;
    }
    const RECT area{r.crop.left, r.crop.top, r.crop.left + r.w, r.crop.top + r.h};
    // The peak moves slowly: a flash in a game must not dim the whole picture at once.
    return r.map.Run(r.device.Get(), r.context.Get(), source, area, area, to, r.white, 0.08f);
}

void OnRecFrame(capture::Direct3D11CaptureFramePool const& sender, winrt::Windows::Foundation::IInspectable const&) {
    g_recCalls++;  // Counted before looking: StopRecorder waits for it to reach 0 before the recorder goes away.
    struct Leave {
        ~Leave() { g_recCalls--; }
    } leave;
    Recorder* r = g_rec.get();
    if (!r) return;
    try {
        auto frame = sender.TryGetNextFrame();
        if (frame && r->running) {
            const LONGLONG now = Since100ns(r->start);
            // The frame rate's ceiling (a still screen sends nothing: the
            // last frame lasts until the next).
            if (r->lastVideo < 0 || now - r->lastVideo >= r->interval - r->interval / 8) {
                winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
                reinterpret_cast<::IUnknown*>(winrt::get_abi(frame.Surface()))
                    ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess, access.put_void());
                ComPtr<ID3D11Texture2D> source;
                if (access && SUCCEEDED(access->GetInterface(__uuidof(ID3D11Texture2D),
                                                             reinterpret_cast<void**>(source.GetAddressOf())))) {
                    if (!r->gif) {
                        D3D11_TEXTURE2D_DESC desc{};
                        desc.Width = r->w;
                        desc.Height = r->h;
                        desc.MipLevels = 1;
                        desc.ArraySize = 1;
                        desc.Format = r->colors.processor ? DXGI_FORMAT_NV12 : DXGI_FORMAT_B8G8R8A8_UNORM;
                        desc.SampleDesc.Count = 1;
                        desc.Usage = D3D11_USAGE_DEFAULT;
                        desc.BindFlags = r->colors.processor ? D3D11_BIND_RENDER_TARGET : D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
                        ComPtr<ID3D11Texture2D> texture;
                        if (SUCCEEDED(r->device->CreateTexture2D(&desc, nullptr, &texture)) &&
                            CopyRecorded(*r, source.Get(), r->converted ? r->converted.Get() : texture.Get()) &&
                            (!r->colors.processor || r->colors.Run(r->converted.Get(), texture.Get()))) {
                            if (SUCCEEDED(WriteVideo(*r, texture.Get(), now))) {
                                r->lastVideo = now;
                                r->lastTexture = texture;
                            }
                        }
                    } else {
                        if (r->converted && CopyRecorded(*r, source.Get(), r->converted.Get())) {
                            r->context->CopyResource(r->staging.Get(), r->converted.Get());
                        } else {
                            CopyRecorded(*r, source.Get(), r->staging.Get());
                        }
                        // The big and fast ones take longer to write than to record (1920 px: 360 ms a frame): past 1 GB
                        // waiting in Explorer's memory, frames are skipped and the one before stays longer.
                        const bool room = [&] {
                            std::lock_guard lock(r->gifMutex);
                            return r->gifQueue.size() * r->w * r->h * 4 < (size_t{1} << 30);
                        }();
                        D3D11_MAPPED_SUBRESOURCE map{};
                        if (room && SUCCEEDED(r->context->Map(r->staging.Get(), 0, D3D11_MAP_READ, 0, &map))) {
                            GifFrame f;
                            f.time = now;
                            f.pixels.resize(static_cast<size_t>(r->w) * r->h * 4);
                            for (int y = 0; y < r->h; y++) {
                                memcpy(f.pixels.data() + static_cast<size_t>(y) * r->w * 4,
                                       static_cast<BYTE*>(map.pData) + static_cast<size_t>(y) * map.RowPitch,
                                       static_cast<size_t>(r->w) * 4);
                            }
                            r->context->Unmap(r->staging.Get(), 0);
                            {
                                std::lock_guard lock(r->gifMutex);
                                r->gifQueue.push_back(std::move(f));
                            }
                            SetEvent(r->gifWake);
                            r->lastVideo = now;
                        }
                        if (now >= g_settings.gifMaxSeconds * 10000000LL) {
                            if (HWND h = g_osdWnd) PostMessageW(h, WM_CB_RECSTOP, 0, 0);
                        }
                    }
                }
            }
        }
        if (frame) frame.Close();
    } catch (...) {
    }
}

// What the PC plays (loopback of the default output), as 16-bit PCM.
void AudioLoop(Recorder* r) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
    const UINT32 frameBytes = 2 * 2;  // Out: 2 channels, 16 bits.
    LONGLONG written = 0;            // Frames written.
    std::vector<BYTE> out;
    auto write = [&](const BYTE* data, UINT32 frames) {
        if (!frames) return;
        ComPtr<IMFMediaBuffer> buffer;
        ComPtr<IMFSample> sample;
        const DWORD bytes = frames * frameBytes;
        if (FAILED(MFCreateMemoryBuffer(bytes, &buffer))) return;
        BYTE* p = nullptr;
        if (FAILED(buffer->Lock(&p, nullptr, nullptr))) return;
        if (data) memcpy(p, data, bytes);
        else memset(p, 0, bytes);
        buffer->Unlock();
        buffer->SetCurrentLength(bytes);
        if (FAILED(MFCreateSample(&sample)) || FAILED(sample->AddBuffer(buffer.Get()))) return;
        sample->SetSampleTime(written * 10000000LL / r->rate);
        sample->SetSampleDuration(static_cast<LONGLONG>(frames) * 10000000LL / r->rate);
        {
            std::lock_guard lock(r->writeMutex);
            if (r->writer) r->writer->WriteSample(r->audioStream, sample.Get());
        }
        written += frames;
    };
    r->audioClient->Start();
    while (WaitForSingleObject(r->audioStop, 10) == WAIT_TIMEOUT) {
        UINT32 packet = 0;
        bool got = false;
        while (SUCCEEDED(r->audioCapture->GetNextPacketSize(&packet)) && packet) {
            BYTE* data = nullptr;
            UINT32 frames = 0;
            DWORD flags = 0;
            UINT64 qpcPosition = 0;
            if (FAILED(r->audioCapture->GetBuffer(&data, &frames, &flags, nullptr, &qpcPosition))) break;
            got = true;
            // Where this packet belongs on the recording's clock.
            LARGE_INTEGER freq;
            QueryPerformanceFrequency(&freq);
            const LONGLONG startHns = r->start.QuadPart * 10000000LL / freq.QuadPart;
            const LONGLONG packetTime = static_cast<LONGLONG>(qpcPosition) - startHns;
            const LONGLONG expected = written * 10000000LL / r->rate;
            UINT32 skip = 0;
            if (packetTime > expected + 200000) {
                write(nullptr, static_cast<UINT32>((packetTime - expected) * r->rate / 10000000LL));
            } else if (packetTime < expected - 200000) {
                skip = static_cast<UINT32>(std::min<LONGLONG>(frames, (expected - packetTime) * r->rate / 10000000LL));
            }
            if (packetTime + static_cast<LONGLONG>(frames) * 10000000LL / r->rate > 0 && frames > skip) {
                const UINT32 n = frames - skip;
                out.resize(static_cast<size_t>(n) * frameBytes);
                auto* dst = reinterpret_cast<int16_t*>(out.data());
                const bool silent = (flags & AUDCLNT_BUFFERFLAGS_SILENT) || !data;
                for (UINT32 i = 0; i < n; i++) {
                    for (UINT32 c = 0; c < 2; c++) {
                        const UINT32 from = std::min(c, r->channels - 1);
                        float v = 0;
                        if (!silent) {
                            const size_t index = static_cast<size_t>(i + skip) * r->channels + from;
                            if (r->floatInput) v = reinterpret_cast<const float*>(data)[index];
                            else if (r->inBits == 16) v = reinterpret_cast<const int16_t*>(data)[index] / 32768.0f;
                            else if (r->inBits == 32) v = reinterpret_cast<const int32_t*>(data)[index] / 2147483648.0f;
                        }
                        dst[i * 2 + c] = static_cast<int16_t>(std::clamp(v, -1.0f, 1.0f) * 32767.0f);
                    }
                }
                write(out.data(), n);
            }
            r->audioCapture->ReleaseBuffer(frames);
        }
        // Nothing playing sends nothing: silence keeps the sound in step.
        if (!got) {
            const LONGLONG now = Since100ns(r->start), expected = written * 10000000LL / r->rate;
            if (now - expected > 1000000) write(nullptr, static_cast<UINT32>((now - 500000 - expected) * r->rate / 10000000LL));
        }
    }
    r->audioClient->Stop();
    CoUninitialize();
}

void GifLoop(Recorder* r) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
    ComPtr<IWICImagingFactory> wic;
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> encoder;
    bool ok = SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) &&
              SUCCEEDED(wic->CreateStream(&stream)) &&
              SUCCEEDED(stream->InitializeFromFilename(r->path.c_str(), GENERIC_WRITE)) &&
              SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatGif, nullptr, &encoder)) &&
              SUCCEEDED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache));
    if (ok) {
        // Loops forever.
        ComPtr<IWICMetadataQueryWriter> meta;
        if (SUCCEEDED(encoder->GetMetadataQueryWriter(&meta))) {
            PROPVARIANT v;
            PropVariantInit(&v);
            static BYTE app[] = "NETSCAPE2.0";
            v.vt = VT_UI1 | VT_VECTOR;
            v.caub.cElems = 11;
            v.caub.pElems = app;
            meta->SetMetadataByName(L"/appext/Application", &v);
            static BYTE loop[] = {3, 1, 0, 0, 0};
            v.caub.cElems = 5;
            v.caub.pElems = loop;
            meta->SetMetadataByName(L"/appext/Data", &v);
        }
    }
    const double scale = std::min(1.0, double(g_settings.gifMaxWidth) / r->w);
    const UINT ow = std::max(1, static_cast<int>(r->w * scale)), oh = std::max(1, static_cast<int>(r->h * scale));
    std::optional<GifFrame> previous;
    auto writeFrame = [&](const GifFrame& f, LONGLONG until) {
        if (!ok) return;
        ComPtr<IWICBitmap> bitmap;
        ComPtr<IWICBitmapSource> source;
        ComPtr<IWICBitmapScaler> scaler;
        ComPtr<IWICPalette> palette;
        ComPtr<IWICFormatConverter> converter;
        ComPtr<IWICBitmapFrameEncode> frame;
        ComPtr<IPropertyBag2> props;
        if (FAILED(wic->CreateBitmapFromMemory(r->w, r->h, GUID_WICPixelFormat32bppBGR, r->w * 4,
                                               static_cast<UINT>(f.pixels.size()), const_cast<BYTE*>(f.pixels.data()),
                                               &bitmap))) {
            return;
        }
        source = bitmap;
        if (scale < 1.0 && SUCCEEDED(wic->CreateBitmapScaler(&scaler)) &&
            SUCCEEDED(scaler->Initialize(bitmap.Get(), ow, oh, WICBitmapInterpolationModeFant))) {
            source = scaler;
        }
        WICPixelFormatGUID format = GUID_WICPixelFormat8bppIndexed;
        if (FAILED(wic->CreatePalette(&palette)) || FAILED(palette->InitializeFromBitmap(source.Get(), 256, FALSE)) ||
            FAILED(wic->CreateFormatConverter(&converter)) ||
            FAILED(converter->Initialize(source.Get(), format, WICBitmapDitherTypeErrorDiffusion, palette.Get(), 0,
                                         WICBitmapPaletteTypeCustom)) ||
            FAILED(encoder->CreateNewFrame(&frame, &props)) || FAILED(frame->Initialize(props.Get())) ||
            FAILED(frame->SetSize(ow, oh)) || FAILED(frame->SetPixelFormat(&format)) ||
            FAILED(frame->SetPalette(palette.Get()))) {
            return;
        }
        ComPtr<IWICMetadataQueryWriter> meta;
        if (SUCCEEDED(frame->GetMetadataQueryWriter(&meta))) {
            PROPVARIANT v;
            PropVariantInit(&v);
            v.vt = VT_UI2;
            v.uiVal = static_cast<USHORT>(std::clamp<LONGLONG>((until - f.time) / 100000, 2, 65535));  // 1/100 s.
            meta->SetMetadataByName(L"/grctlext/Delay", &v);
        }
        if (SUCCEEDED(frame->WriteSource(converter.Get(), nullptr))) frame->Commit();
    };
    for (;;) {
        WaitForSingleObject(r->gifWake, INFINITE);
        for (;;) {
            std::optional<GifFrame> next;
            bool end = false;
            {
                std::lock_guard lock(r->gifMutex);
                if (!r->gifQueue.empty()) {
                    next = std::move(r->gifQueue.front());
                    r->gifQueue.pop_front();
                } else {
                    end = r->gifEnd;
                }
            }
            if (next) {
                if (previous) writeFrame(*previous, next->time);
                previous = std::move(next);
                continue;
            }
            if (end) {
                if (previous) writeFrame(*previous, std::max(r->endTime, previous->time + 100000));
                if (ok) encoder->Commit();
                encoder.Reset();
                stream.Reset();
                wic.Reset();
                CoUninitialize();
                return;
            }
            break;
        }
    }
}

bool StartRecorder(bool gif, RECT area /* screen */, HMONITOR monitor, bool audio) {
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) return false;
    auto r = std::make_unique<Recorder>();
    r->gif = gif;
    r->audio = audio && !gif;
    RECT crop{area.left - mi.rcMonitor.left, area.top - mi.rcMonitor.top, area.right - mi.rcMonitor.left,
              area.bottom - mi.rcMonitor.top};
    crop.left = std::max(0L, crop.left);
    crop.top = std::max(0L, crop.top);
    crop.right = std::min(mi.rcMonitor.right - mi.rcMonitor.left, crop.right);
    crop.bottom = std::min(mi.rcMonitor.bottom - mi.rcMonitor.top, crop.bottom);
    r->w = (crop.right - crop.left) & ~1;  // H.264: even sizes.
    r->h = (crop.bottom - crop.top) & ~1;
    if (r->w < 16 || r->h < 16) return false;
    r->crop = crop;
    r->interval = 10000000LL / (gif ? g_settings.gifFps : g_settings.videoFps);
    r->path = NewFilePath(true, L"Gravação", gif ? L".gif" : L".mp4");
    if (r->path.empty()) return false;
    struct Failed {  // Nothing was recorded: no empty file stays behind.
        std::unique_ptr<Recorder>& r;
        ~Failed() {
            if (!r) return;
            r->writer.Reset();
            DeleteFileW(r->path.c_str());
        }
    } failed{r};
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                 D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_VIDEO_SUPPORT, levels, 2,
                                 D3D11_SDK_VERSION, &r->device, nullptr, &r->context))) {
        return false;
    }
    ComPtr<ID3D11Multithread> mt;
    if (SUCCEEDED(r->device.As(&mt))) mt->SetMultithreadProtected(TRUE);
    try {
        auto factory = winrt::get_activation_factory<capture::GraphicsCaptureItem>();
        winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
        winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                                 ->QueryInterface(kIID_IGraphicsCaptureItemInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &raw));
        r->item = capture::GraphicsCaptureItem{raw, winrt::take_ownership_from_abi};
    } catch (...) {
        return false;
    }
    r->hdr = LvHdrMonitor(monitor, &r->white) && r->map.Make(r->device.Get());
    if (gif) {
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = r->w;
        desc.Height = r->h;
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_STAGING;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(r->device->CreateTexture2D(&desc, nullptr, &r->staging))) return false;
        if (r->hdr) {
            desc.Usage = D3D11_USAGE_DEFAULT;
            desc.CPUAccessFlags = 0;
            desc.BindFlags = D3D11_BIND_RENDER_TARGET;
            if (FAILED(r->device->CreateTexture2D(&desc, nullptr, &r->converted))) return false;
        }
        r->gifWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    } else {
        if (!g_mfStarted) g_mfStarted = SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_FULL));
        if (!g_mfStarted) return false;
        if (r->colors.Make(r->device.Get(), r->context.Get(), r->w, r->h)) {
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width = r->w;
            desc.Height = r->h;
            desc.MipLevels = desc.ArraySize = 1;
            desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            desc.SampleDesc.Count = 1;
            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
            if (FAILED(r->device->CreateTexture2D(&desc, nullptr, &r->converted))) return false;
        }
        const bool own = r->colors.processor != nullptr;
        UINT token = 0;
        ComPtr<IMFAttributes> attributes;
        if (FAILED(MFCreateDXGIDeviceManager(&token, &r->manager)) ||
            FAILED(r->manager->ResetDevice(r->device.Get(), token)) || FAILED(MFCreateAttributes(&attributes, 4))) {
            return false;
        }
        attributes->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, TRUE);
        attributes->SetUnknown(MF_SINK_WRITER_D3D_MANAGER, r->manager.Get());
        attributes->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, TRUE);
        if (FAILED(MFCreateSinkWriterFromURL(r->path.c_str(), nullptr, attributes.Get(), &r->writer))) return false;
        const UINT32 fps = g_settings.videoFps;
        ComPtr<IMFMediaType> out, in;
        MFCreateMediaType(&out);
        out->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        out->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264);
        // About 0.12 bits per pixel per frame: sharp text, sane files.
        out->SetUINT32(MF_MT_AVG_BITRATE,
                       static_cast<UINT32>(std::clamp(double(r->w) * r->h * fps * 0.12, 4e6, 80e6)));
        out->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
        out->SetUINT32(MF_MT_MPEG2_PROFILE, eAVEncH264VProfile_High);
        MFSetAttributeSize(out.Get(), MF_MT_FRAME_SIZE, r->w, r->h);
        MFSetAttributeRatio(out.Get(), MF_MT_FRAME_RATE, fps, 1);
        MFSetAttributeRatio(out.Get(), MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
        // Which colors these are. Without it each player guesses, and a wrong guess washes the picture out (P-045).
        out->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235);
        out->SetUINT32(MF_MT_YUV_MATRIX, own ? MFVideoTransferMatrix_BT709 : MFVideoTransferMatrix_BT601);
        out->SetUINT32(MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709);
        out->SetUINT32(MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709);
        if (FAILED(r->writer->AddStream(out.Get(), &r->videoStream))) return false;
        MFCreateMediaType(&in);
        in->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE, own ? MFNominalRange_16_235 : MFNominalRange_0_255);
        if (own) in->SetUINT32(MF_MT_YUV_MATRIX, MFVideoTransferMatrix_BT709);
        in->SetUINT32(MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709);
        in->SetUINT32(MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709);
        in->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        in->SetGUID(MF_MT_SUBTYPE, own ? MFVideoFormat_NV12 : MFVideoFormat_ARGB32);
        in->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
        MFSetAttributeSize(in.Get(), MF_MT_FRAME_SIZE, r->w, r->h);
        MFSetAttributeRatio(in.Get(), MF_MT_FRAME_RATE, fps, 1);
        MFSetAttributeRatio(in.Get(), MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
        if (FAILED(r->writer->SetInputMediaType(r->videoStream, in.Get(), nullptr))) {
            if (own) return false;
            in->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);
            if (FAILED(r->writer->SetInputMediaType(r->videoStream, in.Get(), nullptr))) return false;
        }
        if (r->audio) {
            // The default output, captured as it plays.
            ComPtr<IMMDeviceEnumerator> enumerator;
            ComPtr<IMMDevice> endpoint;
            WAVEFORMATEX* mix = nullptr;
            bool audioOk =
                SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator))) &&
                SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &endpoint)) &&
                SUCCEEDED(endpoint->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                             reinterpret_cast<void**>(r->audioClient.GetAddressOf()))) &&
                SUCCEEDED(r->audioClient->GetMixFormat(&mix)) && mix;
            if (audioOk) {
                r->rate = mix->nSamplesPerSec;
                r->channels = std::max<WORD>(1, mix->nChannels);
                r->inBits = mix->wBitsPerSample;
                r->floatInput = mix->wFormatTag == WAVE_FORMAT_IEEE_FLOAT;
                if (mix->wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
                    r->floatInput = reinterpret_cast<WAVEFORMATEXTENSIBLE*>(mix)->SubFormat ==
                                    kSubtypeFloat;
                }
                audioOk = (r->rate == 48000 || r->rate == 44100) &&
                          SUCCEEDED(r->audioClient->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK,
                                                               2000000, 0, mix, nullptr)) &&
                          SUCCEEDED(r->audioClient->GetService(IID_PPV_ARGS(&r->audioCapture)));
            }
            if (mix) CoTaskMemFree(mix);
            ComPtr<IMFMediaType> aout, ain;
            if (audioOk) {
                MFCreateMediaType(&aout);
                aout->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
                aout->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_AAC);
                aout->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
                aout->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, r->rate);
                aout->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, 2);
                aout->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 24000);  // 192 kbit/s.
                MFCreateMediaType(&ain);
                ain->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
                ain->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
                ain->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
                ain->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, r->rate);
                ain->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, 2);
                ain->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, 4);
                ain->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, r->rate * 4);
                audioOk = SUCCEEDED(r->writer->AddStream(aout.Get(), &r->audioStream)) &&
                          SUCCEEDED(r->writer->SetInputMediaType(r->audioStream, ain.Get(), nullptr));
            }
            if (!audioOk) {
                // No sound (or an output the AAC encoder does not take): the
                // video alone. The stream may already be half added, so the
                // writer starts over.
                r->audio = false;
                r->audioCapture.Reset();
                r->audioClient.Reset();
                r->writer.Reset();
                DeleteFileW(r->path.c_str());
                if (FAILED(MFCreateSinkWriterFromURL(r->path.c_str(), nullptr, attributes.Get(), &r->writer)) ||
                    FAILED(r->writer->AddStream(out.Get(), &r->videoStream)) ||
                    FAILED(r->writer->SetInputMediaType(r->videoStream, in.Get(), nullptr))) {
                    return false;
                }
            }
        }
        if (FAILED(r->writer->BeginWriting())) return false;
    }
    try {
        winrt::com_ptr<::IInspectable> inspectable;
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(r->device.As(&dxgi));
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dxgi.Get(), inspectable.put()));
        auto device = inspectable.as<direct3d11::IDirect3DDevice>();
        r->pool = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            device, r->hdr ? directx::DirectXPixelFormat::R16G16B16A16Float : directx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2,
            r->item.Size());
        r->session = r->pool.CreateCaptureSession(r->item);
        try { r->session.IsBorderRequired(false); } catch (...) {}
        try { r->session.IsCursorCaptureEnabled(true); } catch (...) {}
        // The capture's own ceiling is 60 frames/s (16 ms); OnRecFrame keeps the chosen rate.
        if (!gif && g_settings.videoFps > 60) {
            try { r->session.MinUpdateInterval(std::chrono::milliseconds(1)); } catch (...) {}
        }
        r->token = r->pool.FrameArrived(OnRecFrame);
    } catch (...) {
        if (r->writer) r->writer->Finalize();
        r->writer.Reset();
        DeleteFileW(r->path.c_str());
        return false;
    }
    QueryPerformanceCounter(&r->start);
    r->running = true;
    Recorder* raw = r.get();
    g_rec = std::move(r);
    if (raw->gif) {
        raw->gifThread = LvThread(L"Captura: GIF", [raw] { GifLoop(raw); });
    }
    if (raw->audio) {
        raw->audioStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        raw->audioThread = LvThread(L"Captura: áudio", [raw] { AudioLoop(raw); });
    }
    try {
        raw->session.StartCapture();
    } catch (...) {
    }
    g_recording = true;
    return true;
}

// Stops and finishes the file on a thread of its own; the pill says when.
void StopRecorder(bool wait) {
    std::unique_ptr<Recorder> r = std::move(g_rec);
    g_recording = false;
    if (!r) return;
    r->running = false;
    try { if (r->pool) r->pool.FrameArrived(r->token); } catch (...) {}
    try { if (r->session) r->session.Close(); } catch (...) {}
    try { if (r->pool) r->pool.Close(); } catch (...) {}
    while (g_recCalls > 0) Sleep(1);
    Recorder* raw = r.release();
    auto finish = [raw] {
        std::unique_ptr<Recorder> r(raw);
        const LONGLONG end = Since100ns(r->start);
        if (r->audioThread) {
            SetEvent(r->audioStop);
            WaitForSingleObject(r->audioThread, 5000);
            CloseHandle(r->audioThread);
            CloseHandle(r->audioStop);
        }
        bool ok = false;
        if (r->gif) {
            {
                std::lock_guard lock(r->gifMutex);
                r->gifEnd = true;
                r->endTime = end;
            }
            SetEvent(r->gifWake);
            if (r->gifThread) {
                WaitForSingleObject(r->gifThread, INFINITE);
                CloseHandle(r->gifThread);
            }
            CloseHandle(r->gifWake);
            ok = r->lastVideo >= 0;
        } else if (r->writer) {
            // The last picture lasts until the end.
            if (r->lastTexture && end > r->lastVideo + r->interval) WriteVideo(*r, r->lastTexture.Get(), end - r->interval);
            ok = r->lastVideo >= 0 && SUCCEEDED(r->writer->Finalize());
            std::lock_guard lock(r->writeMutex);
            r->writer.Reset();
        }
        auto saved = std::make_unique<Saved>();
        if (ok) {
            saved->path = r->path;
            saved->fileOnClipboard = true;
            saved->text = r->gif ? L"GIF copiado e salvo" : L"Vídeo copiado e salvo";
        } else {
            DeleteFileW(r->path.c_str());
            saved->text = L"A gravação falhou";
        }
        r.reset();
        HWND owner = g_osdWnd;
        if (owner && PostMessageW(owner, WM_CB_SAVED, 0, reinterpret_cast<LPARAM>(saved.get()))) saved.release();
    };
    if (wait) {
        finish();
    } else {
        KeepSaving(LvThread(L"Captura: salvar", finish));
    }
}

////////////////////////////////////////////////////////////////////////////////
// The overlay: the whole monitor, a dim veil with the glass bar on top.

enum class Mode { Rect, Window, Picker, Ruler };
enum class Kind { Photo, Video, Gif, Scroll };
enum class Pill { None, Countdown, Recording, Scrolling, Toast };

enum ButtonId {
    kPhoto, kVideo, kGif, kScroll, kRect, kWindow, kFull, kLast, kDelay, kAudio, kPicker, kRuler, kClose, kButtonCount
};
struct ButtonDef {
    ButtonId id;
    const wchar_t* glyph;
    const wchar_t* name;
    bool separatorBefore;
};
const ButtonDef kButtons[] = {
    {kPhoto, L"\xE722", L"Foto", false},
    {kVideo, L"\xE714", L"Gravar vídeo (H.264 pela GPU)", false},
    {kGif, L"GIF", L"Gravar um GIF curto", false},
    {kScroll, L"\xEC8F", L"Rolagem: a página inteira numa imagem", false},
    {kRect, L"\xF407", L"Recorte retangular", true},
    {kWindow, L"\xE7C4", L"Janela", false},
    {kFull, L"\xE740", L"Tela inteira", false},
    {kLast, L"\xE81C", L"A mesma área da última vez", false},
    {kDelay, L"\xE916", L"Atraso de 3 s", true},
    {kAudio, L"\xE767", L"Gravar o som do PC", false},
    {kPicker, L"\xEF3C", L"Conta-gotas: copia a cor", true},
    {kRuler, L"\xED5E", L"Régua: arraste entre dois pontos", false},
    {kClose, L"\xE711", L"Fechar (Esc)", true},
};

struct WindowRect {
    HWND hwnd;
    RECT rect;  // Screen.
};

struct PillUi {
    HWND hwnd = nullptr;
    Pill state = Pill::None;
    int w = 0, h = 0;
    D2D1_RECT_F card{};
    bool backShown = false, closing = false;
    int hover = -1;  // 0 the main area, 1 the side button.
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, content;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx;
    ComPtr<IDCompositionTranslateTransform> slide;
    ComPtr<IDCompositionRectangleClip> backClip;
    ComPtr<IDCompositionSurface> backSurface, contentSurface;
    ComPtr<ID2D1Bitmap1> blurTarget;
    std::wstring text, path;
    UINT32 swatch = 0xFFFFFFFF;
    int countdown = 0, scrolled = 0;
    LARGE_INTEGER recStart{};
    HANDLE tick = nullptr, hide = nullptr;
    bool redraw = false;  // DrawPending draws it.
};

struct Ui {
    HWND hwnd = nullptr;
    HWND before = nullptr;  // The foreground window before the bar opened.
    HMONITOR monitor = nullptr;
    RECT mon{};
    float s = 1.0f;
    int w = 0, h = 0;
    bool open = false, closing = false;
    Mode mode = Mode::Rect;
    Kind kind = Kind::Photo;
    bool delay = false, audio = true;
    POINT cursor{-1, -1};
    bool dragging = false, rulerShown = false;
    POINT a{}, b{};
    int hoverButton = -1;
    RECT last{};  // The area of the last capture (screen), for kLast.
    std::vector<WindowRect> windows;
    int hoverWindow = -1;
    D2D1_RECT_F bar{};
    std::vector<D2D1_RECT_F> buttonRects;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root;
    ComPtr<IDCompositionEffectGroup> rootFx;
    ComPtr<IDCompositionSurface> surface;
    ComPtr<ID2D1Bitmap1> frame;  // The whole overlay, drawn here, then shown.
    ComPtr<ID3D11Texture2D> pixels[3];  // 1×1, for the color under the pointer.
    bool pixelFilled[3] = {};
    int pixelNext = 0;
    ComPtr<IDWriteTextFormat> text, label, icon, iconBig, gifText;
    UINT32 pickedColor = 0;
    HANDLE closeTimer = nullptr;
    bool redraw = false;  // Something changed: DrawPending draws it, once per monitor frame.
    int settle = 0;       // The color picker: frames left until the color read is the pointer's (ReadPixel).
    int made = 0;         // g_lvGfxMade of the visuals.
    // What waits for the countdown.
    std::function<void()> pending;
    PillUi pill;
};
[[clang::no_destroy]] Ui g_ui;

bool Glass() { return g_borderless == 2 && g_gfx.blur; }

bool MakeFormat(const wchar_t* family, DWRITE_FONT_WEIGHT weight, float size, DWRITE_TEXT_ALIGNMENT align,
                ComPtr<IDWriteTextFormat>& out) {
    if (FAILED(g_gfx.dwrite->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                              DWRITE_FONT_STRETCH_NORMAL, size, L"", &out))) {
        return false;
    }
    out->SetTextAlignment(align);
    out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    return true;
}

// The shadow of a glass shape, drawn once per size and place (two blurs that used to run on every frame, over
// a bitmap of the whole monitor).
struct ShapeShadow {
    D2D1_ROUNDED_RECT shape{};
    float s = 0;
    int made = 0;  // g_lvGfxMade.
    D2D1_POINT_2F at{};
    ComPtr<ID2D1Bitmap1> bitmap;
};
[[clang::no_destroy]] ShapeShadow g_barShadow, g_pillShadow;

void DrawShapeShadow(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush, D2D1_ROUNDED_RECT shape, float s,
                     ShapeShadow& cache) {
    if (!g_gfx.shadowWide || !g_gfx.shadowNear) return;
    if (!cache.bitmap || cache.made != g_lvGfxMade || cache.s != s || memcmp(&cache.shape, &shape, sizeof(shape))) {
        cache = {shape, s, g_lvGfxMade};
        const float reach = std::ceil(36 * s);  // 3 × 9 of blur and 6 down, and room.
        cache.at = {std::floor(shape.rect.left - reach), std::floor(shape.rect.top - reach)};
        const int w = static_cast<int>(std::ceil(shape.rect.right + reach) - cache.at.x),
                  h = static_cast<int>(std::ceil(shape.rect.bottom + reach) - cache.at.y);
        D2D1_ROUNDED_RECT local = shape;
        local.rect.left -= cache.at.x, local.rect.right -= cache.at.x;
        local.rect.top -= cache.at.y, local.rect.bottom -= cache.at.y;
        auto shapeBmp = TargetBitmap(w, h), bitmap = TargetBitmap(w, h);
        ComPtr<ID2D1RectangleGeometry> whole;
        ComPtr<ID2D1RoundedRectangleGeometry> inner;
        ComPtr<ID2D1PathGeometry> outside;
        ComPtr<ID2D1GeometrySink> sink;
        g_gfx.d2dFactory->CreateRectangleGeometry({0, 0, float(w), float(h)}, &whole);
        g_gfx.d2dFactory->CreateRoundedRectangleGeometry(local, &inner);
        g_gfx.d2dFactory->CreatePathGeometry(&outside);
        if (whole && inner && outside && SUCCEEDED(outside->Open(&sink))) {
            whole->CombineWithGeometry(inner.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.Get());
            sink->Close();
        }
        if (!shapeBmp || !bitmap || !outside) return;
        ComPtr<ID2D1Image> previous;
        dc->GetTarget(&previous);
        dc->EndDraw();
        dc->SetTarget(shapeBmp.Get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        brush->SetColor(Rgba(0));
        dc->FillRoundedRectangle(local, brush);
        dc->EndDraw();
        dc->SetTarget(bitmap.Get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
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
        dc->EndDraw();
        g_gfx.shadowWide->SetInput(0, nullptr);
        g_gfx.shadowNear->SetInput(0, nullptr);
        dc->SetTarget(previous.Get());
        dc->BeginDraw();
        cache.bitmap = bitmap;
    }
    const D2D1_SIZE_F size = cache.bitmap->GetSize();
    const D2D1_RECT_F to{cache.at.x, cache.at.y, cache.at.x + size.width, cache.at.y + size.height};
    dc->DrawBitmap(cache.bitmap.Get(), to, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
}

void DrawGlassShape(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush, D2D1_ROUNDED_RECT shape, float s, HWND window,
                    ShapeShadow& shadow) {
    DrawShapeShadow(dc, brush, shape, s, shadow);
    const auto& c = shape.rect;
    // The live glass under the shape.
    if (Glass() && g_cap.valid && g_cap.lastBitmap) {
        ComPtr<ID2D1RoundedRectangleGeometry> clip;
        g_gfx.d2dFactory->CreateRoundedRectangleGeometry(shape, &clip);
        RECT wr{};
        GetWindowRect(window, &wr);
        const RECT& mon = g_cap.monRect;
        const float sigma = g_glass.blur * s, pad = 3 * sigma;
        const float left = float(wr.left - mon.left), top = float(wr.top - mon.top);
        const float monW = float(mon.right - mon.left), monH = float(mon.bottom - mon.top);
        D2D1_RECT_F crop = {std::max(0.0f, left + c.left - pad), std::max(0.0f, top + c.top - pad),
                            std::min(monW, left + c.right + pad), std::min(monH, top + c.bottom + pad)};
        g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
        g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
        LvGlassUse(window, crop);
        g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), clip.Get()), nullptr);
        dc->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
        dc->PopLayer();
        g_gfx.crop->SetInput(0, nullptr);
    }
    brush->SetColor(Glass() ? Rgba(g_glass.tint, g_glass.veil) : Rgba(0x1C1C1C, 0.97f));
    dc->FillRoundedRectangle(shape, brush);
    brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{c.left + 0.5f, c.top + 0.5f, c.right - 0.5f, c.bottom - 0.5f}, shape.radiusX, shape.radiusY},
                             brush, 1.0f);
    brush->SetColor(Rgba(0xFFFFFF, 0.10f));
    dc->DrawRoundedRectangle(
        {{c.left + 1.5f, c.top + 1.5f, c.right - 1.5f, c.bottom - 1.5f}, shape.radiusX - 1, shape.radiusY - 1}, brush,
        1.0f);
}

void LayoutBar() {
    const float s = g_ui.s, size = 36 * s, height = 32 * s, gap = 2 * s, sep = 13 * s, pad = 6 * s;
    float width = pad * 2;
    for (const auto& b : kButtons) width += size + gap + (b.separatorBefore ? sep : 0);
    width -= gap;
    const float left = std::round((g_ui.w - width) / 2), top = std::round(24 * s);
    g_ui.bar = {left, top, left + width, top + height + pad * 2};
    g_ui.buttonRects.clear();
    float x = left + pad;
    for (const auto& b : kButtons) {
        if (b.separatorBefore) x += sep;
        g_ui.buttonRects.push_back({x, top + pad, x + size, top + pad + height});
        x += size + gap;
    }
}

int HitBar(POINT pt) {
    for (size_t i = 0; i < g_ui.buttonRects.size(); i++) {
        const auto& r = g_ui.buttonRects[i];
        if (pt.x >= r.left && pt.x < r.right && pt.y >= r.top && pt.y < r.bottom) return static_cast<int>(i);
    }
    return -1;
}

bool InBar(POINT pt) {
    return pt.x >= g_ui.bar.left && pt.x < g_ui.bar.right && pt.y >= g_ui.bar.top && pt.y < g_ui.bar.bottom;
}

bool Selected(ButtonId id) {
    switch (id) {
        case kPhoto: return g_ui.kind == Kind::Photo;
        case kVideo: return g_ui.kind == Kind::Video;
        case kGif: return g_ui.kind == Kind::Gif;
        case kScroll: return g_ui.kind == Kind::Scroll;
        case kRect: return g_ui.mode == Mode::Rect;
        case kWindow: return g_ui.mode == Mode::Window;
        case kDelay: return g_ui.delay;
        case kAudio: return g_ui.audio && g_ui.kind == Kind::Video;
        case kPicker: return g_ui.mode == Mode::Picker;
        case kRuler: return g_ui.mode == Mode::Ruler;
        default: return false;
    }
}

RECT NormalRect(POINT a, POINT b) {
    return {std::min(a.x, b.x), std::min(a.y, b.y), std::max(a.x, b.x) + 1, std::max(a.y, b.y) + 1};
}

// The color under the pointer, from the live capture. While the pointer moves
// the read never waits for the GPU: each call copies into the next of 3 small
// textures and takes the color from the one copied 2 calls ago (ready by
// then). `wait` (the click) reads this very pixel. (GDI's GetPixel on the
// screen costs about 500 ms here: not an option.)
UINT32 ReadPixel(POINT pt, bool wait = false) {
    if (!g_cap.valid || !g_cap.last || !g_gfx.d3d) return g_ui.pickedColor;
    for (auto& texture : g_ui.pixels) {
        if (texture) continue;
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = desc.Height = 1;
        desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_STAGING;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(g_gfx.d3d->CreateTexture2D(&desc, nullptr, &texture))) return g_ui.pickedColor;
    }
    D3D11_TEXTURE2D_DESC last{};
    g_cap.last->GetDesc(&last);
    if (pt.x < 0 || pt.y < 0 || pt.x >= static_cast<LONG>(last.Width) || pt.y >= static_cast<LONG>(last.Height)) {
        return g_ui.pickedColor;
    }
    ComPtr<ID2D1Multithread> mt;
    g_gfx.d2dFactory.As(&mt);
    ComPtr<ID3D11DeviceContext> ctx;
    g_gfx.d3d->GetImmediateContext(&ctx);
    UINT32 color = g_ui.pickedColor;
    const int slot = g_ui.pixelNext;
    g_ui.pixelNext = (slot + 1) % 3;
    D3D11_BOX box{static_cast<UINT>(pt.x), static_cast<UINT>(pt.y), 0, static_cast<UINT>(pt.x + 1),
                  static_cast<UINT>(pt.y + 1), 1};
    // The same order as OnFrame (g_cap.mutex, then the D2D lock): the other
    // order lets a frame arriving now and this wait on each other forever.
    {
        std::lock_guard lock(g_cap.mutex);
        if (mt) mt->Enter();
        ctx->CopySubresourceRegion(g_ui.pixels[slot].Get(), 0, 0, 0, 0, g_cap.last.Get(), 0, &box);
        if (mt) mt->Leave();
    }
    g_ui.pixelFilled[slot] = true;
    const int read = wait ? slot : (slot + 1) % 3;  // The oldest copy.
    if (!g_ui.pixelFilled[read]) return color;
    if (mt) mt->Enter();
    D3D11_MAPPED_SUBRESOURCE map{};
    if (SUCCEEDED(ctx->Map(g_ui.pixels[read].Get(), 0, D3D11_MAP_READ, wait ? 0 : D3D11_MAP_FLAG_DO_NOT_WAIT,
                           &map))) {
        color = *static_cast<UINT32*>(map.pData) & 0xFFFFFF;  // BGRA in memory = 0xAARRGGBB.
        ctx->Unmap(g_ui.pixels[read].Get(), 0);
    }
    if (mt) mt->Leave();
    return color;
}

std::wstring Hex(UINT32 rgb) {
    wchar_t text[16];
    swprintf_s(text, L"#%06X", rgb & 0xFFFFFF);
    return text;
}

void DrawLabel(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush, const std::wstring& text, float x, float y,
               bool rightAlign = false) {
    const float s = g_ui.s;
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(g_gfx.dwrite->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), g_ui.label.Get(), 2000,
                                              24 * s, &layout))) {
        return;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    const float w = std::ceil(m.widthIncludingTrailingWhitespace) + 16 * s, h = 24 * s;
    if (rightAlign) x -= w;
    x = std::clamp(x, 4 * s, g_ui.w - w - 4 * s);
    y = std::clamp(y, 4 * s, g_ui.h - h - 4 * s);
    brush->SetColor(Rgba(0x1C1C1C, 0.92f));
    dc->FillRoundedRectangle({{x, y, x + w, y + h}, 4 * s, 4 * s}, brush);
    brush->SetColor(Rgba(0xFFFFFF, 0.95f));
    dc->DrawTextLayout({x + 8 * s, y}, layout.Get(), brush);
}

////////////////////////////////////////////////////////////////////////////////
// The editor (2.0, idea 72): the photo stays where it was taken, with a glass bar of tools next to it. Everything
// is drawn by the GPU over the frozen photo; nothing touches the pixels until the end, so every mark can still be
// moved, resized, recolored or undone.

enum class Tool { Select, Arrow, Line, Rect, Ellipse, Pen, Marker, Text, Step, Blur, Pixel, Focus, Count };
enum class Paint { Outline, Soft, Solid };

struct Mark {
    Tool tool = Tool::Arrow;
    UINT32 color = 0;
    float width = 4;
    Paint paint = Paint::Outline;
    std::vector<D2D1_POINT_2F> pts;  // Monitor pixels: two ends, one place, or every point of a pen.
    std::wstring text;
    float size = 20;
    int number = 0;
    ComPtr<ID2D1PathGeometry> path;    // Of a pen, made when first drawn.
    ComPtr<IDWriteTextLayout> layout;  // Of a text.
    void Changed() {
        path.Reset();
        layout.Reset();
    }
};

struct EdState {
    std::vector<Mark> marks;
    RECT area{};
};

enum EdId {
    kEdTool = 0,  // + Tool
    kEdUndo = 100, kEdRedo, kEdPin, kEdSaveAs, kEdCopy, kEdCancel, kEdDone,
    kEdColor = 200,  // + index of kInks
    kEdCustom = 250, kEdDropper,
    kEdWidth = 300,  // + index of kWidths
    kEdPaint = 350,  // + Paint
    kEdShade = 400, kEdHue, kEdCard,
};
struct EdButton {
    int id;
    D2D1_RECT_F rect;
};
enum class EdDrag { None, Create, Mark, Handle, Area, AreaHandle, Shade, Hue };

constexpr UINT32 kInks[] = {0xE5484D, 0xF5842B, 0xFFD23F, 0x3FB868, 0x22B8CF,
                            0x3B82F6, 0x9152D6, 0xE25A9E, 0xFFFFFF, 0x111111};
constexpr const wchar_t* kInkNames[] = {L"Vermelho", L"Laranja", L"Amarelo", L"Verde", L"Turquesa",
                                        L"Azul", L"Roxo", L"Rosa", L"Branco", L"Preto"};
constexpr float kWidths[] = {2, 4, 8, 14};
constexpr const wchar_t* kToolNames[] = {
    L"Selecionar e mover (V)", L"Seta (S)", L"Linha (L)", L"Retângulo (R); Shift: quadrado", L"Elipse (E); Shift: círculo",
    L"Caneta (C)", L"Marca-texto (M)", L"Texto (T)", L"Número (N)", L"Desfocar (D)", L"Pixelar (P)", L"Destacar uma área (F)"};
constexpr wchar_t kToolKeys[] = L"VSLRECMTNDPF";

struct Editor {
    bool on = false;
    std::vector<BYTE> pixels;  // The whole monitor, so the area can still grow.
    int w = 0, h = 0, made = 0;
    ComPtr<ID2D1Bitmap1> shot;
    std::vector<std::pair<int, ComPtr<ID2D1Bitmap1>>> soft;  // The photo blurred (key > 0) or in blocks (< 0).
    RECT area{};
    std::vector<Mark> marks;
    std::vector<EdState> undo, redo;
    std::array<size_t, 3> row{};  // EdPushOnce.
    // What is chosen stays for the next capture.
    Tool tool = Tool::Arrow;
    UINT32 color = kInks[0];
    float width = 4, size = 20;
    Paint paint = Paint::Outline;
    bool loaded = false;
    int selected = -1, typing = -1;
    size_t caret = 0;
    EdDrag drag = EdDrag::None;
    int handle = 0;
    D2D1_POINT_2F from{};
    EdState before;
    bool moved = false;
    bool panel = false, picking = false;  // The custom color, and its dropper.
    float hue = 0, sat = 0, val = 0;
    int hover = -1;
    ULONGLONG discardAt = 0;  // Esc with something drawn: the second one throws it away.
    D2D1_RECT_F card{}, colors{};
    std::vector<EdButton> buttons;
};
[[clang::no_destroy]] Editor g_ed;
[[clang::no_destroy]] ShapeShadow g_edShadow, g_edPanelShadow;

void CloseOverlay(bool now = false);
void RedrawOverlay();
void PinPhoto(const std::vector<BYTE>& pixels, int w, int h, POINT at);

D2D1_POINT_2F Pt(POINT p) { return {float(p.x), float(p.y)}; }
bool Within(const D2D1_RECT_F& r, D2D1_POINT_2F p) { return p.x >= r.left && p.x < r.right && p.y >= r.top && p.y < r.bottom; }
D2D1_RECT_F Grow(D2D1_RECT_F r, float by) { return {r.left - by, r.top - by, r.right + by, r.bottom + by}; }
D2D1_RECT_F BoxOf(D2D1_POINT_2F a, D2D1_POINT_2F b) {
    return {std::min(a.x, b.x), std::min(a.y, b.y), std::max(a.x, b.x), std::max(a.y, b.y)};
}
bool IsBox(Tool t) {
    return t == Tool::Rect || t == Tool::Ellipse || t == Tool::Blur || t == Tool::Pixel || t == Tool::Focus;
}
bool IsLine(Tool t) { return t == Tool::Arrow || t == Tool::Line; }
bool IsPen(Tool t) { return t == Tool::Pen || t == Tool::Marker; }
// Black or white, what can be read over the color.
UINT32 Over(UINT32 c) {
    return ((c >> 16 & 0xFF) * 299 + (c >> 8 & 0xFF) * 587 + (c & 0xFF) * 114) / 1000 > 150 ? 0x111111 : 0xFFFFFF;
}

UINT32 FromHsv(float h, float s, float v) {
    auto f = [&](float n) {
        const float k = std::fmod(n + h * 6, 6.0f);
        return static_cast<UINT32>(std::lround(255 * (v - v * s * std::max(0.0f, std::min({k, 4 - k, 1.0f})))));
    };
    return f(5) << 16 | f(3) << 8 | f(1);
}
void ToHsv(UINT32 c, float& h, float& s, float& v) {
    const float r = (c >> 16 & 0xFF) / 255.0f, g = (c >> 8 & 0xFF) / 255.0f, b = (c & 0xFF) / 255.0f;
    const float hi = std::max({r, g, b}), lo = std::min({r, g, b}), d = hi - lo;
    v = hi;
    s = hi > 0 ? d / hi : 0;
    if (d <= 0) return;  // Gray: the hue stays as it was.
    h = hi == r ? (g - b) / d : hi == g ? 2 + (b - r) / d : 4 + (r - g) / d;
    h = h < 0 ? h / 6 + 1 : h / 6;
}

IDWriteTextLayout* TextOf(Mark& m) {
    if (!m.layout) {
        ComPtr<IDWriteTextFormat> format;
        if (FAILED(g_gfx.dwrite->CreateTextFormat(g_gfx.textFamily.c_str(), nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                                  DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, m.size * g_ui.s, L"",
                                                  &format))) {
            return nullptr;
        }
        g_gfx.dwrite->CreateTextLayout(m.text.c_str(), static_cast<UINT32>(m.text.size()), format.Get(), 8192, 8192, &m.layout);
        if (m.layout) m.layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    return m.layout.Get();
}

float StepRadius(const Mark& m) { return (9 + m.width * 1.1f) * g_ui.s; }

// Everything the mark covers.
D2D1_RECT_F Bounds(Mark& m) {
    if (m.pts.empty()) return {};
    if (m.tool == Tool::Step) return Grow(BoxOf(m.pts[0], m.pts[0]), StepRadius(m));
    if (m.tool == Tool::Text) {
        DWRITE_TEXT_METRICS t{};
        if (auto* layout = TextOf(m)) layout->GetMetrics(&t);
        const float pad = m.size * 0.4f * g_ui.s;
        return {m.pts[0].x - pad, m.pts[0].y - pad * 0.6f,
                m.pts[0].x + std::max(t.widthIncludingTrailingWhitespace, 4.0f) + pad, m.pts[0].y + t.height + pad * 0.6f};
    }
    D2D1_RECT_F r = BoxOf(m.pts[0], m.pts[0]);
    for (const auto& p : m.pts) {
        r = {std::min(r.left, p.x), std::min(r.top, p.y), std::max(r.right, p.x), std::max(r.bottom, p.y)};
    }
    return IsPen(m.tool) || IsLine(m.tool) ? Grow(r, m.width * g_ui.s) : r;
}

float ToSegment(D2D1_POINT_2F p, D2D1_POINT_2F a, D2D1_POINT_2F b) {
    const float dx = b.x - a.x, dy = b.y - a.y, d = dx * dx + dy * dy;
    const float t = d > 0 ? std::clamp(((p.x - a.x) * dx + (p.y - a.y) * dy) / d, 0.0f, 1.0f) : 0;
    return std::hypot(p.x - a.x - t * dx, p.y - a.y - t * dy);
}

bool Touches(Mark& m, D2D1_POINT_2F p) {
    const float near_ = m.width * g_ui.s / 2 + 6 * g_ui.s;
    if (m.pts.empty()) return false;
    if (IsLine(m.tool)) return ToSegment(p, m.pts[0], m.pts[1]) <= near_ + (m.tool == Tool::Arrow ? m.width : 0);
    if (IsPen(m.tool)) {
        const float reach = m.tool == Tool::Marker ? near_ + m.width * g_ui.s : near_;
        for (size_t i = 1; i < m.pts.size(); i++) {
            if (ToSegment(p, m.pts[i - 1], m.pts[i]) <= reach) return true;
        }
        return std::hypot(p.x - m.pts[0].x, p.y - m.pts[0].y) <= reach;
    }
    const D2D1_RECT_F r = Bounds(m);
    if ((m.tool == Tool::Rect || m.tool == Tool::Ellipse) && m.paint == Paint::Outline) {
        if (m.tool == Tool::Rect) return Within(Grow(r, near_), p) && !Within(Grow(r, -near_), p);
        const float cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2;
        const float rx = std::max(1.0f, (r.right - r.left) / 2), ry = std::max(1.0f, (r.bottom - r.top) / 2);
        const float d = std::hypot((p.x - cx) / rx, (p.y - cy) / ry);
        return std::abs(d - 1) * std::min(rx, ry) <= near_;
    }
    return Within(r, p);
}

int MarkAt(D2D1_POINT_2F p) {
    for (int i = static_cast<int>(g_ed.marks.size()) - 1; i >= 0; i--) {
        if (Touches(g_ed.marks[i], p)) return i;
    }
    return -1;
}

// The points of the selected mark that can be pulled: the two ends, or the four corners (bit 0: right, bit 1: bottom).
int HandlesOf(Mark& m, D2D1_POINT_2F out[4]) {
    if (IsLine(m.tool)) {
        out[0] = m.pts[0];
        out[1] = m.pts[1];
        return 2;
    }
    if (!IsBox(m.tool)) return 0;
    for (int i = 0; i < 4; i++) out[i] = {m.pts[i & 1].x, m.pts[i >> 1].y};
    return 4;
}

D2D1_RECT_F AreaF() { return {float(g_ed.area.left), float(g_ed.area.top), float(g_ed.area.right), float(g_ed.area.bottom)}; }
// The 8 handles of the photo's edge: 0..2 across, 0..2 down, without the middle.
int AreaHandles(D2D1_POINT_2F out[8], int dir[8][2]) {
    const auto a = AreaF();
    int n = 0;
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            if (x == 1 && y == 1) continue;
            out[n] = {a.left + (a.right - a.left) * x / 2, a.top + (a.bottom - a.top) * y / 2};
            dir[n][0] = x - 1;
            dir[n][1] = y - 1;
            n++;
        }
    }
    return n;
}

void EdPush() {
    g_ed.undo.push_back({g_ed.marks, g_ed.area});
    if (g_ed.undo.size() > 200) g_ed.undo.erase(g_ed.undo.begin());
    g_ed.redo.clear();
}

void EdStopTyping() {
    if (g_ed.typing < 0) return;
    const int i = std::exchange(g_ed.typing, -1);
    if (g_ed.marks[i].text.empty()) {
        g_ed.marks.erase(g_ed.marks.begin() + i);
        g_ed.selected = -1;
        // A text born empty leaves nothing to undo; one that was erased does.
        if (!g_ed.undo.empty() && g_ed.undo.back().marks.size() == g_ed.marks.size()) g_ed.undo.pop_back();
    }
}

// Many small changes in a row (the wheel, the arrow keys) are one thing to undo.
void EdPushOnce(int kind) {
    const std::array<size_t, 3> now{static_cast<size_t>(kind), static_cast<size_t>(g_ed.selected), g_ed.undo.size()};
    if (g_ed.row == now) return;
    EdPush();
    g_ed.row = {now[0], now[1], g_ed.undo.size()};
}

void EdStep(bool back) {
    EdStopTyping();
    auto &from = back ? g_ed.undo : g_ed.redo, &to = back ? g_ed.redo : g_ed.undo;
    if (from.empty()) return;
    to.push_back({std::move(g_ed.marks), g_ed.area});
    g_ed.marks = std::move(from.back().marks);
    g_ed.area = from.back().area;
    from.pop_back();
    g_ed.selected = -1;
}

// The photo blurred or in blocks, whole, once per strength.
ID2D1Bitmap1* SoftShot(int key) {
    for (auto& [k, bitmap] : g_ed.soft) {
        if (k == key) return bitmap.Get();
    }
    auto& dc = g_gfx.res;
    const int cell = key < 0 ? -key : 1;
    auto out = TargetBitmap((g_ed.w + cell - 1) / cell, (g_ed.h + cell - 1) / cell);
    if (!out) return nullptr;
    dc->SetTarget(out.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    if (key < 0) {
        dc->DrawBitmap(g_ed.shot.Get(), D2D1::RectF(0, 0, float(g_ed.w) / cell, float(g_ed.h) / cell), 1.0f,
                       D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC, nullptr);
    } else {
        ComPtr<ID2D1Effect> blur;
        if (SUCCEEDED(dc->CreateEffect(CLSID_D2D1GaussianBlur, &blur))) {
            blur->SetInput(0, g_ed.shot.Get());
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, float(key));
            blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
            dc->DrawImage(blur.Get());
        }
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    g_ed.soft.push_back({key, out});
    return out.Get();
}
int SoftKey(const Mark& m) {
    const float strength = (5 + m.width * 1.4f) * g_ui.s;
    return m.tool == Tool::Pixel ? -static_cast<int>(std::lround(strength)) : static_cast<int>(std::lround(strength));
}

// Before BeginDraw: what has a target of its own.
bool EdPrepare() {
    if (!g_ed.shot || g_ed.made != g_lvGfxMade) {
        g_ed.made = g_lvGfxMade;
        g_ed.soft.clear();
        g_ed.shot.Reset();
        for (auto& m : g_ed.marks) m.Changed();
        const auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                                   D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96, 96);
        if (FAILED(g_gfx.res->CreateBitmap(D2D1::SizeU(g_ed.w, g_ed.h), g_ed.pixels.data(), g_ed.w * 4, props, &g_ed.shot))) {
            return false;
        }
    }
    for (const auto& m : g_ed.marks) {
        if (m.tool == Tool::Blur || m.tool == Tool::Pixel) SoftShot(SoftKey(m));
    }
    return true;
}

ComPtr<ID2D1StrokeStyle> RoundStroke(bool dashed = false) {
    ComPtr<ID2D1StrokeStyle> style;
    auto p = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_FLAT, D2D1_LINE_JOIN_ROUND);
    if (dashed) p.startCap = p.endCap = D2D1_CAP_STYLE_FLAT;
    constexpr float dashes[] = {4, 3};
    if (dashed) p.dashStyle = D2D1_DASH_STYLE_CUSTOM;
    g_gfx.d2dFactory->CreateStrokeStyle(p, dashed ? dashes : nullptr, dashed ? 2 : 0, &style);
    return style;
}

// Through the middles of the points: a curve, not corners.
ID2D1PathGeometry* PenPath(Mark& m) {
    if (m.path) return m.path.Get();
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(g_gfx.d2dFactory->CreatePathGeometry(&m.path)) || FAILED(m.path->Open(&sink))) return nullptr;
    const auto& p = m.pts;
    sink->BeginFigure(p[0], D2D1_FIGURE_BEGIN_HOLLOW);
    for (size_t i = 1; i + 1 < p.size(); i++) {
        sink->AddQuadraticBezier({p[i], {(p[i].x + p[i + 1].x) / 2, (p[i].y + p[i + 1].y) / 2}});
    }
    sink->AddLine(p.size() > 1 ? p.back() : D2D1_POINT_2F{p[0].x + 0.1f, p[0].y});
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    sink->Close();
    return m.path.Get();
}

void DrawArrow(ID2D1DeviceContext* dc, ID2D1Brush* brush, D2D1_POINT_2F a, D2D1_POINT_2F b, float w, float edge, float s,
               ID2D1StrokeStyle* round) {
    const float length = std::hypot(b.x - a.x, b.y - a.y);
    if (length < 1) return;
    const float ux = (b.x - a.x) / length, uy = (b.y - a.y) / length;
    const float head = std::min(length, w * 2.6f + 9 * s), half = head * 0.52f;
    const D2D1_POINT_2F neck{b.x - ux * head * 0.82f, b.y - uy * head * 0.82f};
    dc->DrawLine(a, neck, brush, w + edge, round);
    ComPtr<ID2D1PathGeometry> tip;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(g_gfx.d2dFactory->CreatePathGeometry(&tip)) || FAILED(tip->Open(&sink))) return;
    sink->BeginFigure(b, D2D1_FIGURE_BEGIN_FILLED);
    sink->AddLine({b.x - ux * head - uy * half, b.y - uy * head + ux * half});
    sink->AddLine(neck);
    sink->AddLine({b.x - ux * head + uy * half, b.y - uy * head - ux * half});
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();
    dc->FillGeometry(tip.Get(), brush);
    dc->DrawGeometry(tip.Get(), brush, std::max(1.0f, w * 0.3f) + edge, round);
}

void DrawMark(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush, Mark& m, ID2D1StrokeStyle* round) {
    if (m.pts.empty()) return;
    const float s = g_ui.s, w = m.width * s;
    const bool two = m.pts.size() > 1;
    // A thin dark edge, so the mark can be read over anything.
    auto twice = [&](auto draw) {
        brush->SetColor(Rgba(0, 0.28f));
        draw(w + 2 * s);
        brush->SetColor(Rgba(m.color));
        draw(w);
    };
    switch (m.tool) {
        case Tool::Arrow:
            if (two) twice([&](float width) { DrawArrow(dc, brush, m.pts[0], m.pts[1], w, width - w, s, round); });
            break;
        case Tool::Line:
            if (two) twice([&](float width) { dc->DrawLine(m.pts[0], m.pts[1], brush, width, round); });
            break;
        case Tool::Rect:
        case Tool::Ellipse: {
            if (!two) break;
            const D2D1_RECT_F r = BoxOf(m.pts[0], m.pts[1]);
            const D2D1_ROUNDED_RECT box{r, std::min(w, 6 * s), std::min(w, 6 * s)};
            const D2D1_ELLIPSE oval{{(r.left + r.right) / 2, (r.top + r.bottom) / 2}, (r.right - r.left) / 2, (r.bottom - r.top) / 2};
            if (m.paint != Paint::Outline) {
                brush->SetColor(Rgba(m.color, m.paint == Paint::Soft ? 0.28f : 1.0f));
                if (m.tool == Tool::Rect) dc->FillRoundedRectangle(box, brush);
                else dc->FillEllipse(oval, brush);
            }
            twice([&](float width) {
                if (m.tool == Tool::Rect) dc->DrawRoundedRectangle(box, brush, width);
                else dc->DrawEllipse(oval, brush, width);
            });
            break;
        }
        case Tool::Pen:
            if (auto* path = PenPath(m)) twice([&](float width) { dc->DrawGeometry(path, brush, width, round); });
            break;
        case Tool::Marker:
            // One stroke: crossing itself doesn't darken it.
            if (auto* path = PenPath(m)) {
                brush->SetColor(Rgba(m.color, 0.40f));
                dc->DrawGeometry(path, brush, w * 2 + 8 * s, round);
            }
            break;
        case Tool::Text: {
            auto* layout = TextOf(m);
            if (!layout) break;
            const D2D1_RECT_F r = Bounds(m);
            const float corner = 5 * s;
            if (m.paint != Paint::Outline) {
                brush->SetColor(m.paint == Paint::Solid ? Rgba(m.color) : Rgba(0x111111, 0.72f));
                dc->FillRoundedRectangle({r, corner, corner}, brush);
            } else {
                brush->SetColor(Rgba(Over(m.color) == 0xFFFFFF ? 0xFFFFFF : 0x000000, 0.45f));
                for (auto [x, y] : {std::pair{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
                    dc->DrawTextLayout({m.pts[0].x + x * s, m.pts[0].y + y * s}, layout, brush);
                }
            }
            brush->SetColor(Rgba(m.paint == Paint::Solid ? Over(m.color) : m.color));
            dc->DrawTextLayout(m.pts[0], layout, brush);
            break;
        }
        case Tool::Step: {
            const float r = StepRadius(m);
            brush->SetColor(Rgba(0, 0.28f));
            dc->FillEllipse({m.pts[0], r + s, r + s}, brush);
            brush->SetColor(Rgba(m.color));
            dc->FillEllipse({m.pts[0], r, r}, brush);
            const std::wstring n = std::to_wstring(m.number);
            ComPtr<IDWriteTextFormat> format;
            if (MakeFormat(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_BOLD, r * (n.size() > 1 ? 0.95f : 1.15f),
                           DWRITE_TEXT_ALIGNMENT_CENTER, format)) {
                brush->SetColor(Rgba(Over(m.color)));
                dc->DrawText(n.c_str(), static_cast<UINT32>(n.size()), format.Get(), Grow(BoxOf(m.pts[0], m.pts[0]), r), brush);
            }
            break;
        }
        case Tool::Blur:
        case Tool::Pixel: {
            if (!two) break;
            const int key = SoftKey(m);
            for (auto& [k, bitmap] : g_ed.soft) {
                if (k != key) continue;
                const float cell = key < 0 ? float(-key) : 1.0f;
                const D2D1_RECT_F r = BoxOf(m.pts[0], m.pts[1]);
                dc->PushAxisAlignedClip(r, D2D1_ANTIALIAS_MODE_ALIASED);
                const auto size = bitmap->GetSize();
                dc->DrawBitmap(bitmap.Get(), D2D1::RectF(0, 0, size.width * cell, size.height * cell), 1.0f,
                               D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR, nullptr);
                dc->PopAxisAlignedClip();
            }
            break;
        }
        default: break;
    }
}

// The photo and everything over it, in monitor pixels.
void DrawPhoto(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush) {
    dc->DrawBitmap(g_ed.shot.Get(), D2D1::RectF(0, 0, float(g_ed.w), float(g_ed.h)), 1.0f, D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
                   nullptr);
    auto round = RoundStroke();
    auto draw = [&](bool soft) {
        for (auto& m : g_ed.marks) {
            if ((m.tool == Tool::Blur || m.tool == Tool::Pixel) == soft && m.tool != Tool::Focus) DrawMark(dc, brush, m, round.Get());
        }
    };
    draw(true);  // What hides goes under what is drawn.
    // The areas to look at: the rest of the photo gets darker.
    ComPtr<ID2D1Geometry> rest;
    ComPtr<ID2D1RectangleGeometry> whole;
    g_gfx.d2dFactory->CreateRectangleGeometry(AreaF(), &whole);
    rest = whole;
    bool any = false;
    for (auto& m : g_ed.marks) {
        if (m.tool != Tool::Focus || m.pts.size() < 2 || !rest) continue;
        ComPtr<ID2D1RoundedRectangleGeometry> hole;
        ComPtr<ID2D1PathGeometry> next;
        ComPtr<ID2D1GeometrySink> sink;
        g_gfx.d2dFactory->CreateRoundedRectangleGeometry({BoxOf(m.pts[0], m.pts[1]), 6 * g_ui.s, 6 * g_ui.s}, &hole);
        g_gfx.d2dFactory->CreatePathGeometry(&next);
        if (!hole || !next || FAILED(next->Open(&sink))) continue;
        rest->CombineWithGeometry(hole.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.Get());
        sink->Close();
        rest = next;
        any = true;
    }
    if (any) {
        brush->SetColor(Rgba(0, 0.58f));
        dc->FillGeometry(rest.Get(), brush);
    }
    draw(false);
}

// The final picture: the area's pixels, with everything drawn.
bool EdExport(std::vector<BYTE>& pixels, int& w, int& h) {
    if (!EdPrepare()) return false;
    w = g_ed.area.right - g_ed.area.left;
    h = g_ed.area.bottom - g_ed.area.top;
    auto& dc = g_gfx.res;
    auto target = TargetBitmap(w, h);
    ComPtr<ID2D1Bitmap1> read;
    ComPtr<ID2D1SolidColorBrush> brush;
    const auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_CPU_READ | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                                               D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
    if (!target || FAILED(dc->CreateBitmap(D2D1::SizeU(w, h), nullptr, 0, props, &read)) ||
        FAILED(dc->CreateSolidColorBrush(Rgba(0), &brush))) {
        return false;
    }
    dc->SetTarget(target.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Translation(-float(g_ed.area.left), -float(g_ed.area.top)));
    DrawPhoto(dc.Get(), brush.Get());
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    const HRESULT hr = dc->EndDraw();
    dc->SetTarget(nullptr);
    D2D1_MAPPED_RECT map{};
    if (FAILED(hr) || FAILED(read->CopyFromBitmap(nullptr, target.Get(), nullptr)) || FAILED(read->Map(D2D1_MAP_OPTIONS_READ, &map))) {
        return false;
    }
    pixels.resize(static_cast<size_t>(w) * h * 4);
    for (int y = 0; y < h; y++) {
        memcpy(pixels.data() + static_cast<size_t>(y) * w * 4, map.bits + static_cast<size_t>(y) * map.pitch, static_cast<size_t>(w) * 4);
    }
    read->Unmap();
    return true;
}

// The bar of tools: under the photo, over it if there is no room, or inside.
void EdLayout() {
    const float s = g_ui.s, b = 32 * s, gap = 2 * s, sep = 11 * s, pad = 6 * s, dot = 22 * s;
    std::vector<EdButton>& out = g_ed.buttons;
    out.clear();
    std::vector<int> first;
    for (int i = 0; i < static_cast<int>(Tool::Count); i++) first.push_back(kEdTool + i);
    first.insert(first.end(), {-1, kEdUndo, kEdRedo, -1, kEdPin, kEdSaveAs, kEdCopy, -1, kEdCancel, kEdDone});
    float width = pad * 2 - gap;
    for (int id : first) width += id < 0 ? sep - gap : b + gap;
    const float height = pad * 2 + b + 6 * s + dot + 2 * s;
    const auto a = AreaF();
    float left = std::clamp((a.left + a.right - width) / 2, 8 * s, std::max(8 * s, g_ui.w - width - 8 * s));
    float top = a.bottom + 10 * s;
    if (top + height > g_ui.h - 8 * s) top = a.top - 10 * s - height;
    if (top < 8 * s) top = std::max(8 * s, std::min(a.bottom, float(g_ui.h)) - 14 * s - height);
    left = std::round(left);
    top = std::round(top);
    g_ed.card = {left, top, left + std::ceil(width), top + height};
    float x = left + pad;
    for (int id : first) {
        if (id < 0) {
            x += sep - gap;
            continue;
        }
        out.push_back({id, {x, top + pad, x + b, top + pad + b}});
        x += b + gap;
    }
    const float y = top + pad + b + 6 * s;
    x = left + pad + 5 * s;
    auto add = [&](int id, float w) {
        out.push_back({id, {x, y, x + w, y + dot}});
        x += w + 4 * s;
    };
    for (int i = 0; i < static_cast<int>(std::size(kInks)); i++) add(kEdColor + i, dot);
    add(kEdCustom, dot);
    x += 9 * s;
    for (int i = 0; i < static_cast<int>(std::size(kWidths)); i++) add(kEdWidth + i, dot + 4 * s);
    x += 9 * s;
    for (int i = 0; i < 3; i++) add(kEdPaint + i, dot + 6 * s);
    // The custom color, next to the bar.
    if (g_ed.panel) {
        const float pw = 236 * s, ph = 178 * s;
        const float px = std::clamp(left + 240 * s, 8 * s, g_ui.w - pw - 8 * s);
        float py = top - ph - 8 * s;
        if (py < 8 * s) py = g_ed.card.bottom + 8 * s;
        if (py + ph > g_ui.h - 8 * s) py = std::max(8 * s, g_ui.h - ph - 8 * s);
        g_ed.colors = {std::round(px), std::round(py), std::round(px) + pw, std::round(py) + ph};
        const auto& c = g_ed.colors;
        out.push_back({kEdShade, {c.left + 10 * s, c.top + 10 * s, c.right - 34 * s, c.bottom - 42 * s}});
        out.push_back({kEdHue, {c.right - 24 * s, c.top + 10 * s, c.right - 10 * s, c.bottom - 42 * s}});
        out.push_back({kEdDropper, {c.right - 42 * s, c.bottom - 36 * s, c.right - 10 * s, c.bottom - 6 * s}});
    }
}

int EdHit(D2D1_POINT_2F p) {
    for (int i = static_cast<int>(g_ed.buttons.size()) - 1; i >= 0; i--) {
        if (Within(g_ed.buttons[i].rect, p)) return g_ed.buttons[i].id;
    }
    return Within(g_ed.card, p) || (g_ed.panel && Within(g_ed.colors, p)) ? kEdCard : -1;
}

void DrawToolIcon(ID2D1DeviceContext* dc, ID2D1SolidColorBrush* brush, Tool tool, const D2D1_RECT_F& r, ID2D1StrokeStyle* round) {
    const float s = g_ui.s, w = 1.4f * s, x = (r.left + r.right) / 2, y = (r.top + r.bottom) / 2;
    auto p = [&](float dx, float dy) { return D2D1_POINT_2F{x + dx * s, y + dy * s}; };
    auto line = [&](float ax, float ay, float bx, float by, float width) { dc->DrawLine(p(ax, ay), p(bx, by), brush, width, round); };
    auto poly = [&](std::initializer_list<D2D1_POINT_2F> pts, bool fill) {
        ComPtr<ID2D1PathGeometry> g;
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(g_gfx.d2dFactory->CreatePathGeometry(&g)) || FAILED(g->Open(&sink))) return;
        sink->BeginFigure(*pts.begin(), fill ? D2D1_FIGURE_BEGIN_FILLED : D2D1_FIGURE_BEGIN_HOLLOW);
        for (auto it = pts.begin() + 1; it != pts.end(); ++it) sink->AddLine(*it);
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        if (fill) dc->FillGeometry(g.Get(), brush);
        else dc->DrawGeometry(g.Get(), brush, w, round);
    };
    const D2D1_COLOR_F full = brush->GetColor();
    auto faint = [&](float a) { brush->SetColor({full.r, full.g, full.b, full.a * a}); };
    switch (tool) {
        case Tool::Select: poly({p(-4, -7), p(-4, 6), p(-0.8f, 3), p(1.2f, 7), p(3.2f, 6), p(1.3f, 2.2f), p(5.5f, 2)}, false); break;
        case Tool::Arrow: line(-6, 6, 5.5f, -5.5f, w); line(-1, -6, 6, -6, w); line(6, 1, 6, -6, w); break;
        case Tool::Line: line(-6, 6, 6, -6, w); break;
        case Tool::Rect: dc->DrawRoundedRectangle({{x - 7 * s, y - 5.5f * s, x + 7 * s, y + 5.5f * s}, s, s}, brush, w); break;
        case Tool::Ellipse: dc->DrawEllipse({p(0, 0), 7 * s, 6 * s}, brush, w); break;
        case Tool::Pen: {
            ComPtr<ID2D1PathGeometry> g;
            ComPtr<ID2D1GeometrySink> sink;
            if (FAILED(g_gfx.d2dFactory->CreatePathGeometry(&g)) || FAILED(g->Open(&sink))) break;
            sink->BeginFigure(p(-7, 3), D2D1_FIGURE_BEGIN_HOLLOW);
            sink->AddBezier({p(-4, -10), p(-1, -6), p(-2, 0)});
            sink->AddBezier({p(-3, 7), p(1, 7), p(7, -4)});
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
            sink->Close();
            dc->DrawGeometry(g.Get(), brush, w, round);
            break;
        }
        case Tool::Marker:
            line(-3, 1, 4, -6, 4.5f * s);
            line(-4, 2, -5, 3, 2.5f * s);
            faint(0.5f);
            line(-6, 7, 6, 7, 2.5f * s);
            break;
        case Tool::Text: line(-6, -6, 6, -6, w); line(0, -6, 0, 7, w); line(-6, -6, -6, -4, w); line(6, -6, 6, -4, w); line(-2, 7, 2, 7, w); break;
        case Tool::Step: dc->DrawEllipse({p(0, 0), 7 * s, 7 * s}, brush, w); line(0.6f, -3.5f, 0.6f, 3.5f, w); line(-1.4f, -2.2f, 0.6f, -3.5f, w); break;
        case Tool::Blur:
            for (int i = 0; i < 3; i++) {
                faint(0.9f - 0.3f * float(i));
                dc->DrawEllipse({p(0, 0), (2.2f + 2.4f * float(i)) * s, (2.2f + 2.4f * float(i)) * s}, brush, w);
            }
            break;
        case Tool::Pixel:
            for (int i = 0; i < 9; i++) {
                faint((i * 5) % 3 == 0 ? 1.0f : (i * 5) % 3 == 1 ? 0.55f : 0.25f);
                const auto c = p(-6.5f + 4.5f * float(i % 3), -6.5f + 4.5f * float(i / 3));
                dc->FillRectangle({c.x, c.y, c.x + 4 * s, c.y + 4 * s}, brush);
            }
            break;
        case Tool::Focus:
            for (int i = 0; i < 4; i++) {
                const float sx = i & 1 ? 1.0f : -1.0f, sy = i & 2 ? 1.0f : -1.0f;
                line(7 * sx, 6 * sy, 3.5f * sx, 6 * sy, w);
                line(7 * sx, 6 * sy, 7 * sx, 2.5f * sy, w);
            }
            dc->FillEllipse({p(0, 0), 2 * s, 2 * s}, brush);
            break;
        default: break;
    }
    brush->SetColor(full);
}

std::wstring EdName(int id) {
    if (id >= kEdTool && id < kEdTool + static_cast<int>(Tool::Count)) return kToolNames[id - kEdTool];
    if (id >= kEdColor && id < kEdColor + static_cast<int>(std::size(kInks))) return kInkNames[id - kEdColor];
    if (id >= kEdWidth && id < kEdWidth + static_cast<int>(std::size(kWidths))) return L"Espessura (ou a roda do mouse)";
    switch (id) {
        case kEdUndo: return L"Desfazer (Ctrl+Z)";
        case kEdRedo: return L"Refazer (Ctrl+Y)";
        case kEdPin: return L"Fixar na tela (Ctrl+F)";
        case kEdSaveAs: return L"Salvar como… (Ctrl+S)";
        case kEdCopy: return L"Só copiar (Ctrl+C)";
        case kEdCancel: return L"Descartar (Esc)";
        case kEdDone: return L"Copiar e salvar (Enter)";
        case kEdCustom: return L"Outra cor";
        case kEdDropper: return L"Pegar uma cor da foto";
        case kEdPaint: return L"Só o contorno";
        case kEdPaint + 1: return L"Fundo translúcido";
        case kEdPaint + 2: return L"Cheio";
        default: return {};
    }
}

UINT32 PixelOf(POINT p) {
    p.x = std::clamp<LONG>(p.x, 0, g_ed.w - 1);
    p.y = std::clamp<LONG>(p.y, 0, g_ed.h - 1);
    const BYTE* at = g_ed.pixels.data() + (static_cast<size_t>(p.y) * g_ed.w + p.x) * 4;
    return UINT32(at[2]) << 16 | UINT32(at[1]) << 8 | at[0];
}

float LabelWidth(const std::wstring& text) {
    ComPtr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS m{};
    if (SUCCEEDED(g_gfx.dwrite->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), g_ui.label.Get(), 2000, 100, &layout))) {
        layout->GetMetrics(&m);
    }
    return std::ceil(m.widthIncludingTrailingWhitespace) + 16 * g_ui.s;
}

void RenderEditor() {
    if (!EdPrepare()) return;
    EdLayout();
    auto& dc = g_gfx.res;
    const float s = g_ui.s, W = float(g_ui.w), H = float(g_ui.h);
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(g_ui.frame.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0xFFFFFF), &brush);
    auto round = RoundStroke(), dashed = RoundStroke(true);
    const auto a = AreaF();
    brush->SetColor(Rgba(0, 0.5f));
    dc->FillRectangle({0, 0, W, a.top}, brush.Get());
    dc->FillRectangle({0, a.bottom, W, H}, brush.Get());
    dc->FillRectangle({0, a.top, a.left, a.bottom}, brush.Get());
    dc->FillRectangle({a.right, a.top, W, a.bottom}, brush.Get());
    dc->PushAxisAlignedClip(a, D2D1_ANTIALIAS_MODE_ALIASED);
    DrawPhoto(dc.Get(), brush.Get());
    dc->PopAxisAlignedClip();
    auto knob = [&](D2D1_POINT_2F p, float r) {
        brush->SetColor(Rgba(0xFFFFFF));
        dc->FillEllipse({p, r, r}, brush.Get());
        brush->SetColor(Rgba(g_glass.accent));
        dc->DrawEllipse({p, r, r}, brush.Get(), 1.5f * s);
    };
    brush->SetColor(Rgba(g_glass.accent));
    dc->DrawRectangle(Grow(a, 0.5f), brush.Get(), 1.0f);
    D2D1_POINT_2F at[8];
    int dir[8][2];
    for (int i = 0, n = AreaHandles(at, dir); i < n; i++) knob(at[i], 3.5f * s);
    if (g_ed.selected >= 0 && g_ed.drag != EdDrag::Create) {
        Mark& m = g_ed.marks[g_ed.selected];
        if (!IsLine(m.tool)) {
            const D2D1_RECT_F box = Grow(Bounds(m), 3 * s);
            brush->SetColor(Rgba(0, 0.6f));
            dc->DrawRectangle(box, brush.Get(), 1.0f);
            brush->SetColor(Rgba(0xFFFFFF));
            dc->DrawRectangle(box, brush.Get(), 1.0f, dashed.Get());
        }
        for (int i = 0, n = HandlesOf(m, at); i < n; i++) knob(at[i], 4 * s);
        if (g_ed.typing == g_ed.selected) {
            if (auto* layout = TextOf(m)) {
                float x = 0, y = 0;
                DWRITE_HIT_TEST_METRICS hit{};
                layout->HitTestTextPosition(static_cast<UINT32>(g_ed.caret), FALSE, &x, &y, &hit);
                brush->SetColor(Rgba(m.paint == Paint::Solid ? Over(m.color) : 0xFFFFFF));
                const float cx = std::round(m.pts[0].x + x);
                dc->FillRectangle({cx, m.pts[0].y + y, cx + std::max(1.0f, 1.5f * s), m.pts[0].y + y + hit.height}, brush.Get());
            }
        }
    }
    {
        const std::wstring size = std::to_wstring(g_ed.area.right - g_ed.area.left) + L" × " + std::to_wstring(g_ed.area.bottom - g_ed.area.top);
        const bool above = a.top >= 32 * s && g_ed.card.bottom > a.top;  // The bar isn't up there.
        DrawLabel(dc.Get(), brush.Get(), size, above ? a.left : a.left + 6 * s, above ? a.top - 30 * s : a.top + 6 * s);
    }
    // The bar.
    DrawGlassShape(dc.Get(), brush.Get(), {g_ed.card, 8 * s, 8 * s}, s, g_ui.hwnd, g_edShadow);
    const Mark* chosen = g_ed.selected >= 0 ? &g_ed.marks[g_ed.selected] : nullptr;
    const UINT32 color = chosen ? chosen->color : g_ed.color;
    const float width = chosen ? chosen->width : g_ed.width;
    const Paint paint = chosen ? chosen->paint : g_ed.paint;
    const Tool shape = chosen ? chosen->tool : g_ed.tool;
    const bool known = std::find(std::begin(kInks), std::end(kInks), color) != std::end(kInks);
    if (g_ed.panel) DrawGlassShape(dc.Get(), brush.Get(), {g_ed.colors, 8 * s, 8 * s}, s, g_ui.hwnd, g_edPanelShadow);
    for (const auto& [id, r] : g_ed.buttons) {
        const bool hover = g_ed.hover == id;
        auto back = [&](bool on) {
            if (!on && !hover) return;
            brush->SetColor(Rgba(0xFFFFFF, on ? (hover ? 0.18f : 0.13f) : 0.08f));
            dc->FillRoundedRectangle({r, 4 * s, 4 * s}, brush.Get());
        };
        const D2D1_POINT_2F mid{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
        if (id < kEdTool + static_cast<int>(Tool::Count)) {
            const bool on = static_cast<int>(g_ed.tool) == id - kEdTool;
            back(on);
            if (on) {
                brush->SetColor(Rgba(g_glass.accent));
                dc->FillRoundedRectangle({{mid.x - 8 * s, r.bottom - 3 * s, mid.x + 8 * s, r.bottom - s}, s, s}, brush.Get());
            }
            brush->SetColor(Rgba(0xFFFFFF, 0.92f));
            DrawToolIcon(dc.Get(), brush.Get(), static_cast<Tool>(id - kEdTool), r, round.Get());
        } else if (id >= kEdUndo && id <= kEdDone) {
            constexpr const wchar_t* glyphs[] = {L"\xE7A7", L"\xE7A6", L"\xE718", L"\xE792", L"\xE8C8", L"\xE711", L"\xE73E"};
            const bool dim = (id == kEdUndo && g_ed.undo.empty()) || (id == kEdRedo && g_ed.redo.empty());
            if (id == kEdDone) {
                brush->SetColor(Rgba(g_glass.accent, hover ? 1.0f : 0.85f));
                dc->FillRoundedRectangle({r, 4 * s, 4 * s}, brush.Get());
            } else if (!dim) {
                back(false);
            }
            brush->SetColor(Rgba(id == kEdCancel && hover ? 0xFF5A5F : 0xFFFFFF, dim ? 0.3f : 0.92f));
            dc->DrawText(glyphs[id - kEdUndo], 1, g_ui.icon.Get(), r, brush.Get());
        } else if (id >= kEdColor && id <= kEdCustom) {
            const bool custom = id == kEdCustom, on = custom ? !known : kInks[id - kEdColor] == color;
            const float radius = (hover || on ? 9.0f : 8.0f) * s;
            if (custom && known) {
                // A wheel of colors: "another one".
                for (int i = 0; i < 6; i++) {
                    ComPtr<ID2D1PathGeometry> g;
                    ComPtr<ID2D1GeometrySink> sink;
                    if (FAILED(g_gfx.d2dFactory->CreatePathGeometry(&g)) || FAILED(g->Open(&sink))) break;
                    const float a0 = float(i) * 1.0472f, a1 = a0 + 1.0472f;
                    sink->BeginFigure(mid, D2D1_FIGURE_BEGIN_FILLED);
                    sink->AddLine({mid.x + radius * std::cos(a0), mid.y + radius * std::sin(a0)});
                    sink->AddArc({{mid.x + radius * std::cos(a1), mid.y + radius * std::sin(a1)}, {radius, radius}, 0,
                                  D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL});
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sink->Close();
                    brush->SetColor(Rgba(FromHsv(float(i) / 6, 0.75f, 0.95f)));
                    dc->FillGeometry(g.Get(), brush.Get());
                }
            } else {
                brush->SetColor(Rgba(custom ? color : kInks[id - kEdColor]));
                dc->FillEllipse({mid, radius, radius}, brush.Get());
            }
            brush->SetColor(Rgba(0xFFFFFF, on ? 0.95f : 0.22f));
            const float ring = on ? radius + 1.5f * s : radius - 0.5f;
            dc->DrawEllipse({mid, ring, ring}, brush.Get(), on ? 1.5f * s : 1.0f);
        } else if (id >= kEdWidth && id < kEdWidth + static_cast<int>(std::size(kWidths))) {
            const float w = kWidths[id - kEdWidth];
            back(std::abs(w - width) < 0.5f);
            brush->SetColor(Rgba(0xFFFFFF, 0.92f));
            const float radius = (1.2f + w * 0.42f) * s;
            dc->FillEllipse({mid, radius, radius}, brush.Get());
        } else if (id >= kEdPaint && id < kEdPaint + 3) {
            const bool counts = shape == Tool::Rect || shape == Tool::Ellipse || shape == Tool::Text;
            const int kind = id - kEdPaint;
            if (counts) back(static_cast<int>(paint) == kind);
            const D2D1_ROUNDED_RECT box{{mid.x - 7 * s, mid.y - 5 * s, mid.x + 7 * s, mid.y + 5 * s}, 2 * s, 2 * s};
            if (kind) {
                brush->SetColor(Rgba(0xFFFFFF, (kind == 1 ? 0.3f : 0.9f) * (counts ? 1.0f : 0.35f)));
                dc->FillRoundedRectangle(box, brush.Get());
            }
            brush->SetColor(Rgba(0xFFFFFF, counts ? 0.92f : 0.3f));
            dc->DrawRoundedRectangle(box, brush.Get(), 1.3f * s);
        } else if (id == kEdShade || id == kEdHue) {
            auto fill = [&](D2D1_COLOR_F from, D2D1_COLOR_F to, bool down) {
                const D2D1_GRADIENT_STOP stops[] = {{0, from}, {1, to}};
                ComPtr<ID2D1GradientStopCollection> set;
                ComPtr<ID2D1LinearGradientBrush> gradient;
                dc->CreateGradientStopCollection(stops, 2, &set);
                if (!set) return;
                dc->CreateLinearGradientBrush({{r.left, r.top}, down ? D2D1_POINT_2F{r.left, r.bottom} : D2D1_POINT_2F{r.right, r.top}},
                                              set.Get(), &gradient);
                if (gradient) dc->FillRectangle(r, gradient.Get());
            };
            if (id == kEdShade) {
                fill(Rgba(0xFFFFFF), Rgba(FromHsv(g_ed.hue, 1, 1)), false);
                fill(Rgba(0, 0), Rgba(0), true);
                const D2D1_POINT_2F here{r.left + (r.right - r.left) * g_ed.sat, r.bottom - (r.bottom - r.top) * g_ed.val};
                brush->SetColor(Rgba(0, 0.6f));
                dc->DrawEllipse({here, 6 * s, 6 * s}, brush.Get(), 3 * s);
                brush->SetColor(Rgba(0xFFFFFF));
                dc->DrawEllipse({here, 6 * s, 6 * s}, brush.Get(), 1.5f * s);
            } else {
                D2D1_GRADIENT_STOP stops[7];
                for (int i = 0; i < 7; i++) stops[i] = {float(i) / 6, Rgba(FromHsv(float(i % 6) / 6, 1, 1))};
                ComPtr<ID2D1GradientStopCollection> set;
                ComPtr<ID2D1LinearGradientBrush> gradient;
                dc->CreateGradientStopCollection(stops, 7, &set);
                if (set) dc->CreateLinearGradientBrush({{r.left, r.top}, {r.left, r.bottom}}, set.Get(), &gradient);
                if (gradient) dc->FillRectangle(r, gradient.Get());
                const float y = r.top + (r.bottom - r.top) * g_ed.hue;
                brush->SetColor(Rgba(0xFFFFFF));
                dc->DrawRoundedRectangle({{r.left - 2 * s, y - 3 * s, r.right + 2 * s, y + 3 * s}, 2 * s, 2 * s}, brush.Get(), 1.5f * s);
            }
        } else if (id == kEdDropper) {
            back(g_ed.picking);
            brush->SetColor(Rgba(0xFFFFFF, 0.92f));
            dc->DrawText(L"\xEF3C", 1, g_ui.icon.Get(), r, brush.Get());
            const auto& c = g_ed.colors;
            const D2D1_RECT_F sw{c.left + 10 * s, c.bottom - 31 * s, c.left + 30 * s, c.bottom - 11 * s};
            brush->SetColor(Rgba(color));
            dc->FillRoundedRectangle({sw, 4 * s, 4 * s}, brush.Get());
            const std::wstring hex = Hex(color);
            brush->SetColor(Rgba(0xFFFFFF, 0.92f));
            dc->DrawText(hex.c_str(), static_cast<UINT32>(hex.size()), g_ui.label.Get(), {sw.right + 8 * s, sw.top - 4 * s, r.left, sw.bottom + 4 * s},
                         brush.Get());
        }
    }
    // One label: what is under the pointer, or what to do.
    std::wstring name = EdName(g_ed.hover);
    float labelX = (g_ed.card.left + g_ed.card.right) / 2;
    for (const auto& [id, r] : g_ed.buttons) {
        if (id == g_ed.hover) labelX = (r.left + r.right) / 2;
    }
    if (g_ed.discardAt) name = L"Esc de novo descarta o desenho";
    if (!name.empty()) {
        const bool under = g_ed.card.bottom + 34 * s < H;
        DrawLabel(dc.Get(), brush.Get(), name, labelX - LabelWidth(name) / 2, under ? g_ed.card.bottom + 8 * s : g_ed.card.top - 32 * s);
    }
    if (g_ed.picking && g_ed.hover < 0) {
        const UINT32 c = PixelOf(g_ui.cursor);
        const D2D1_POINT_2F p{g_ui.cursor.x + 22 * s, g_ui.cursor.y + 22 * s};
        brush->SetColor(Rgba(c));
        dc->FillEllipse({p, 11 * s, 11 * s}, brush.Get());
        brush->SetColor(Rgba(0xFFFFFF));
        dc->DrawEllipse({p, 11 * s, 11 * s}, brush.Get(), 1.5f * s);
        DrawLabel(dc.Get(), brush.Get(), Hex(c), p.x + 16 * s, p.y - 12 * s);
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_ui.surface.Get(), g_ui.frame.Get());
}

// A choice of the bar goes to the selected mark too.
template <class Fn>
void EdApply(Fn change, bool wheel = false) {
    if (g_ed.selected < 0) return;
    if (g_ed.typing < 0) wheel ? EdPushOnce(1) : EdPush();
    change(g_ed.marks[g_ed.selected]);
    g_ed.marks[g_ed.selected].Changed();
}
void EdSetColor(UINT32 color, bool push = true) {
    g_ed.color = color;
    if (push) EdApply([&](Mark& m) { m.color = color; });
    else if (g_ed.selected >= 0) g_ed.marks[g_ed.selected].color = color;
}
void EdRemember() {
    Wh_SetIntValue(L"edTool", static_cast<int>(g_ed.tool));
    Wh_SetIntValue(L"edColor", static_cast<int>(g_ed.color));
    Wh_SetIntValue(L"edWidth", static_cast<int>(std::lround(g_ed.width * 10)));
    Wh_SetIntValue(L"edSize", static_cast<int>(std::lround(g_ed.size)));
    Wh_SetIntValue(L"edPaint", static_cast<int>(g_ed.paint));
}

// The photo is taken: the bar of capture goes, the editor comes in its place.
void OpenEditor(std::vector<BYTE> pixels, int w, int h, RECT area) {
    if (!g_ed.loaded) {
        g_ed.loaded = true;
        g_ed.tool = static_cast<Tool>(std::clamp(Wh_GetIntValue(L"edTool", static_cast<int>(Tool::Arrow)), 0, static_cast<int>(Tool::Count) - 1));
        g_ed.color = static_cast<UINT32>(Wh_GetIntValue(L"edColor", static_cast<int>(kInks[0]))) & 0xFFFFFF;
        g_ed.width = std::clamp(Wh_GetIntValue(L"edWidth", 40) / 10.0f, 1.0f, 40.0f);
        g_ed.size = std::clamp(float(Wh_GetIntValue(L"edSize", 20)), 10.0f, 120.0f);
        g_ed.paint = static_cast<Paint>(std::clamp(Wh_GetIntValue(L"edPaint", 0), 0, 2));
    }
    g_ed.pixels = std::move(pixels);
    g_ed.w = w;
    g_ed.h = h;
    g_ed.shot.Reset();
    g_ed.soft.clear();
    g_ed.area = {std::max(0L, area.left), std::max(0L, area.top), std::min<LONG>(w, area.right), std::min<LONG>(h, area.bottom)};
    g_ed.marks.clear();
    g_ed.undo.clear();
    g_ed.redo.clear();
    g_ed.selected = g_ed.typing = g_ed.hover = -1;
    g_ed.drag = EdDrag::None;
    g_ed.panel = g_ed.picking = false;
    g_ed.discardAt = 0;
    g_ed.on = true;
    RedrawOverlay();
}

void CloseEditor() {
    if (!g_ed.on) return;
    g_ed.on = false;
    g_ed.drag = EdDrag::None;
    EdRemember();
    g_ed.shot.Reset();
    g_ed.soft.clear();
    g_ed.marks.clear();
    g_ed.undo.clear();
    g_ed.redo.clear();
    g_ed.before = {};
    g_ed.selected = g_ed.typing = -1;
    std::vector<BYTE>().swap(g_ed.pixels);
    g_edShadow = g_edPanelShadow = {};
}

void EdFinish(Finish how) {
    EdStopTyping();
    std::vector<BYTE> pixels;
    int w = 0, h = 0;
    if (!EdExport(pixels, w, h)) {
        Wh_Log(L"editor: could not make the picture");
        return;  // Nothing is lost: the editor stays.
    }
    const POINT at{g_ed.area.left + g_ui.mon.left, g_ed.area.top + g_ui.mon.top};
    CloseOverlay();
    if (how == Finish::Pin) PinPhoto(pixels, w, h, at);
    SavePhoto(std::move(pixels), w, h, how);
}

void EdCancel() {
    if (g_ed.typing >= 0) {
        EdStopTyping();
    } else if (g_ed.picking || g_ed.panel) {
        g_ed.picking = g_ed.panel = false;
    } else if (g_ed.selected >= 0) {
        g_ed.selected = -1;
    } else if (!g_ed.marks.empty() && !(g_ed.discardAt && GetTickCount64() - g_ed.discardAt < 4000)) {
        g_ed.discardAt = GetTickCount64();
    } else {
        CloseOverlay();
        return;
    }
    RedrawOverlay();
}

void EdTool(Tool tool) {
    EdStopTyping();
    g_ed.tool = tool;
    g_ed.picking = false;
    if (tool != Tool::Select) g_ed.selected = -1;
}

void EdButtonDown(int id) {
    if (id == kEdUndo || id == kEdRedo) EdStep(id == kEdUndo);
    else if (id == kEdPin) return EdFinish(Finish::Pin);
    else if (id == kEdSaveAs) return EdFinish(Finish::Ask);
    else if (id == kEdCopy) return EdFinish(Finish::CopyOnly);
    else if (id == kEdDone) return EdFinish(Finish::Both);
    else if (id == kEdCancel) {
        EdStopTyping();
        g_ed.selected = -1;
        g_ed.panel = g_ed.picking = false;
        return EdCancel();
    } else if (id >= kEdTool && id < kEdTool + static_cast<int>(Tool::Count)) EdTool(static_cast<Tool>(id - kEdTool));
    else if (id >= kEdColor && id < kEdColor + static_cast<int>(std::size(kInks))) {
        EdSetColor(kInks[id - kEdColor]);
        ToHsv(g_ed.color, g_ed.hue, g_ed.sat, g_ed.val);
    } else if (id == kEdCustom) {
        g_ed.panel = !g_ed.panel;
        g_ed.picking = false;
        ToHsv(g_ed.selected >= 0 ? g_ed.marks[g_ed.selected].color : g_ed.color, g_ed.hue, g_ed.sat, g_ed.val);
    } else if (id == kEdDropper) g_ed.picking = !g_ed.picking;
    else if (id >= kEdWidth && id < kEdWidth + static_cast<int>(std::size(kWidths))) {
        g_ed.width = kWidths[id - kEdWidth];
        EdApply([&](Mark& m) { m.width = g_ed.width; });
    } else if (id >= kEdPaint && id < kEdPaint + 3) {
        g_ed.paint = static_cast<Paint>(id - kEdPaint);
        EdApply([&](Mark& m) { m.paint = g_ed.paint; });
    }
    RedrawOverlay();
}

void EdShade(D2D1_POINT_2F p) {
    for (const auto& [id, r] : g_ed.buttons) {
        const float x = std::clamp((p.x - r.left) / (r.right - r.left), 0.0f, 1.0f), y = std::clamp((p.y - r.top) / (r.bottom - r.top), 0.0f, 1.0f);
        if (id == kEdShade && g_ed.drag == EdDrag::Shade) {
            g_ed.sat = x;
            g_ed.val = 1 - y;
        } else if (id == kEdHue && g_ed.drag == EdDrag::Hue) {
            g_ed.hue = std::min(y, 0.999f);
        }
    }
    EdSetColor(FromHsv(g_ed.hue, g_ed.sat, g_ed.val), false);
}

void EdDown(POINT pt) {
    const D2D1_POINT_2F p = Pt(pt);
    const float s = g_ui.s;
    g_ed.discardAt = 0;
    const int id = EdHit(p);
    if (id >= 0) {
        if (id == kEdShade || id == kEdHue) {
            if (g_ed.selected >= 0 && g_ed.typing < 0) EdPush();
            g_ed.drag = id == kEdShade ? EdDrag::Shade : EdDrag::Hue;
            SetCapture(g_ui.hwnd);
            EdShade(p);
            RedrawOverlay();
        } else if (id != kEdCard) {
            EdButtonDown(id);
        }
        return;
    }
    if (g_ed.picking) {
        EdSetColor(PixelOf(pt));
        ToHsv(g_ed.color, g_ed.hue, g_ed.sat, g_ed.val);
        g_ed.picking = false;
        RedrawOverlay();
        return;
    }
    g_ed.panel = false;
    const bool typed = g_ed.typing >= 0;
    if (typed && Within(Bounds(g_ed.marks[g_ed.typing]), p)) {
        // Where the text is clicked, the caret goes.
        Mark& m = g_ed.marks[g_ed.typing];
        BOOL trailing = FALSE, inside = FALSE;
        DWRITE_HIT_TEST_METRICS hit{};
        if (auto* layout = TextOf(m)) {
            layout->HitTestPoint(p.x - m.pts[0].x, p.y - m.pts[0].y, &trailing, &inside, &hit);
            g_ed.caret = std::min(m.text.size(), static_cast<size_t>(hit.textPosition) + (trailing ? hit.length : 0));
        }
        RedrawOverlay();
        return;
    }
    EdStopTyping();
    g_ed.before = {g_ed.marks, g_ed.area};
    g_ed.from = p;
    g_ed.moved = false;
    auto begin = [&](EdDrag drag, int handle = 0) {
        g_ed.drag = drag;
        g_ed.handle = handle;
        SetCapture(g_ui.hwnd);
        RedrawOverlay();
    };
    D2D1_POINT_2F at[8];
    int dir[8][2];
    if (g_ed.selected >= 0) {
        for (int i = 0, n = HandlesOf(g_ed.marks[g_ed.selected], at); i < n; i++) {
            if (std::hypot(p.x - at[i].x, p.y - at[i].y) <= 9 * s) return begin(EdDrag::Handle, i);
        }
    }
    for (int i = 0, n = AreaHandles(at, dir); i < n; i++) {
        if (std::hypot(p.x - at[i].x, p.y - at[i].y) <= 8 * s) return begin(EdDrag::AreaHandle, i);
    }
    if (!Within(AreaF(), p)) {
        g_ed.selected = -1;
        RedrawOverlay();
        return;
    }
    if (g_ed.tool == Tool::Select || (g_ed.tool == Tool::Text && MarkAt(p) >= 0 && g_ed.marks[MarkAt(p)].tool == Tool::Text)) {
        g_ed.selected = MarkAt(p);
        if (g_ed.selected >= 0 && g_ed.tool == Tool::Text) {  // Write in it again.
            EdPush();
            g_ed.typing = g_ed.selected;
            g_ed.caret = g_ed.marks[g_ed.typing].text.size();
            RedrawOverlay();
            return;
        }
        return begin(g_ed.selected >= 0 ? EdDrag::Mark : EdDrag::Area);
    }
    if (typed && g_ed.tool == Tool::Text) {  // The click only ended the text.
        g_ed.selected = -1;
        RedrawOverlay();
        return;
    }
    EdPush();
    Mark m;
    m.tool = g_ed.tool;
    m.color = g_ed.color;
    m.width = g_ed.width;
    m.paint = g_ed.paint;
    m.size = g_ed.size;
    m.pts = {p};
    if (IsBox(m.tool) || IsLine(m.tool)) m.pts.push_back(p);
    if (m.tool == Tool::Step) {
        for (const auto& other : g_ed.marks) m.number = std::max(m.number, other.number);
        m.number++;
    }
    if (m.tool == Tool::Text) m.pts[0].y -= m.size * s * 0.7f;
    g_ed.marks.push_back(std::move(m));
    g_ed.selected = static_cast<int>(g_ed.marks.size()) - 1;
    if (g_ed.tool == Tool::Text) {
        g_ed.typing = g_ed.selected;
        g_ed.caret = 0;
        RedrawOverlay();
        return;
    }
    begin(EdDrag::Create);
}

// Shift: squares, circles and lines at 45°.
D2D1_POINT_2F Straight(Tool tool, D2D1_POINT_2F from, D2D1_POINT_2F p) {
    if (GetKeyState(VK_SHIFT) >= 0) return p;
    const float dx = p.x - from.x, dy = p.y - from.y;
    if (IsLine(tool)) {
        const float step = 0.785398f, angle = std::round(std::atan2(dy, dx) / step) * step, d = std::hypot(dx, dy);
        return {from.x + d * std::cos(angle), from.y + d * std::sin(angle)};
    }
    const float d = std::max(std::abs(dx), std::abs(dy));
    return {from.x + (dx < 0 ? -d : d), from.y + (dy < 0 ? -d : d)};
}

void EdMove(POINT pt) {
    const D2D1_POINT_2F p = Pt(pt);
    const float dx = p.x - g_ed.from.x, dy = p.y - g_ed.from.y;
    if (g_ed.drag == EdDrag::None) {
        g_ed.hover = EdHit(p);
        return;
    }
    if (g_ed.drag != EdDrag::Create && !g_ed.moved && std::hypot(dx, dy) < 3 * g_ui.s && g_ed.drag != EdDrag::Shade && g_ed.drag != EdDrag::Hue) {
        return;  // A click isn't a pull.
    }
    g_ed.moved = true;
    switch (g_ed.drag) {
        case EdDrag::Create: {
            Mark& m = g_ed.marks[g_ed.selected];
            if (IsPen(m.tool)) {
                if (GetKeyState(VK_SHIFT) < 0) m.pts = {m.pts[0], Straight(Tool::Line, m.pts[0], p)};
                else if (std::hypot(p.x - m.pts.back().x, p.y - m.pts.back().y) >= 2 * g_ui.s) m.pts.push_back(p);
                m.path.Reset();
            } else if (m.tool == Tool::Step) {
                m.pts[0] = p;
            } else {
                m.pts[1] = Straight(m.tool, m.pts[0], p);
            }
            break;
        }
        case EdDrag::Mark: {
            Mark& m = g_ed.marks[g_ed.selected];
            m.pts = g_ed.before.marks[g_ed.selected].pts;
            for (auto& q : m.pts) q = {q.x + dx, q.y + dy};
            m.path.Reset();
            break;
        }
        case EdDrag::Handle: {
            Mark& m = g_ed.marks[g_ed.selected];
            if (IsLine(m.tool)) {
                m.pts[g_ed.handle] = Straight(m.tool, m.pts[1 - g_ed.handle], p);
            } else {
                const int right = g_ed.handle & 1, down = g_ed.handle >> 1;
                const D2D1_POINT_2F q = Straight(m.tool, {m.pts[1 - right].x, m.pts[1 - down].y}, p);
                m.pts[right].x = q.x;
                m.pts[down].y = q.y;
            }
            break;
        }
        case EdDrag::Area: {
            RECT r = g_ed.before.area;
            OffsetRect(&r, std::clamp<int>(int(dx), -r.left, g_ed.w - r.right), std::clamp<int>(int(dy), -r.top, g_ed.h - r.bottom));
            g_ed.area = r;
            break;
        }
        case EdDrag::AreaHandle: {
            D2D1_POINT_2F at[8];
            int dir[8][2];
            AreaHandles(at, dir);
            RECT r = g_ed.before.area;
            const int x = dir[g_ed.handle][0], y = dir[g_ed.handle][1];
            if (x < 0) r.left = std::clamp<LONG>(r.left + LONG(dx), 0, r.right - 8);
            if (x > 0) r.right = std::clamp<LONG>(r.right + LONG(dx), r.left + 8, g_ed.w);
            if (y < 0) r.top = std::clamp<LONG>(r.top + LONG(dy), 0, r.bottom - 8);
            if (y > 0) r.bottom = std::clamp<LONG>(r.bottom + LONG(dy), r.top + 8, g_ed.h);
            g_ed.area = r;
            break;
        }
        case EdDrag::Shade:
        case EdDrag::Hue: EdShade(p); break;
        default: break;
    }
}

void EdUp() {
    const EdDrag drag = std::exchange(g_ed.drag, EdDrag::None);
    if (drag == EdDrag::None) return;
    ReleaseCapture();
    if (drag == EdDrag::Create) {
        const Mark& m = g_ed.marks[g_ed.selected];
        const bool tiny = m.pts.size() == 2 && !IsPen(m.tool) && std::hypot(m.pts[1].x - m.pts[0].x, m.pts[1].y - m.pts[0].y) < 4 * g_ui.s;
        if (tiny) {  // Only a click: nothing was drawn. Over a mark, it is chosen.
            g_ed.marks.pop_back();
            g_ed.undo.pop_back();
            g_ed.selected = MarkAt(g_ed.from);
        } else if (IsPen(m.tool) || m.tool == Tool::Step) {
            g_ed.selected = -1;  // The next one can start right over it.
        }
    } else if (g_ed.moved && drag != EdDrag::Shade && drag != EdDrag::Hue) {
        g_ed.undo.push_back(std::move(g_ed.before));
        g_ed.redo.clear();
    }
    g_ed.before = {};
    RedrawOverlay();
}

std::wstring ClipboardText() {
    std::wstring out;
    for (int i = 0; !OpenClipboard(g_ui.hwnd); i++) {  // Another program may be reading it.
        if (i == 20) return out;
        Sleep(5);
    }
    if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
        if (auto* text = static_cast<const wchar_t*>(GlobalLock(h))) {
            out.assign(text, wcsnlen(text, std::min<size_t>(GlobalSize(h) / 2, 4000)));
            GlobalUnlock(h);
        }
    }
    CloseClipboard();
    std::erase(out, L'\r');
    return out;
}

void EdType(const std::wstring& text) {
    Mark& m = g_ed.marks[g_ed.typing];
    m.text.insert(g_ed.caret, text);
    g_ed.caret += text.size();
    m.layout.Reset();
}

// True: the key was for the text.
bool EdTextKey(WPARAM key, bool ctrl) {
    Mark& m = g_ed.marks[g_ed.typing];
    auto line = [&](bool end) {
        size_t i = g_ed.caret;
        if (end) while (i < m.text.size() && m.text[i] != L'\n') i++;
        else while (i > 0 && m.text[i - 1] != L'\n') i--;
        return i;
    };
    // An emoji has two units.
    auto back = [&] { return g_ed.caret - (g_ed.caret > 1 && IS_LOW_SURROGATE(m.text[g_ed.caret - 1]) ? 2 : g_ed.caret > 0 ? 1 : 0); };
    auto next = [&] { return g_ed.caret + (g_ed.caret + 1 < m.text.size() && IS_HIGH_SURROGATE(m.text[g_ed.caret]) ? 2 : g_ed.caret < m.text.size() ? 1 : 0); };
    switch (key) {
        case VK_LEFT: g_ed.caret = back(); return true;
        case VK_RIGHT: g_ed.caret = next(); return true;
        case VK_HOME: g_ed.caret = line(false); return true;
        case VK_END: g_ed.caret = line(true); return true;
        case VK_UP:
        case VK_DOWN: {
            float x = 0, y = 0;
            BOOL trailing = FALSE, inside = FALSE;
            DWRITE_HIT_TEST_METRICS hit{};
            auto* layout = TextOf(m);
            if (!layout) return true;
            layout->HitTestTextPosition(static_cast<UINT32>(g_ed.caret), FALSE, &x, &y, &hit);
            const float to = key == VK_UP ? y - hit.height / 2 : y + hit.height * 1.5f;
            if (to < 0) return true;
            layout->HitTestPoint(x, to, &trailing, &inside, &hit);
            g_ed.caret = std::min(m.text.size(), static_cast<size_t>(hit.textPosition) + (trailing ? hit.length : 0));
            return true;
        }
        case VK_BACK: {
            const size_t to = back();
            m.text.erase(to, g_ed.caret - to);
            g_ed.caret = to;
            m.layout.Reset();
            return true;
        }
        case VK_DELETE: m.text.erase(g_ed.caret, next() - g_ed.caret); m.layout.Reset(); return true;
        case 'V':
            if (ctrl) EdType(ClipboardText());
            return true;
        case VK_RETURN:
            if (!ctrl) return true;  // A new line comes by WM_CHAR.
            return false;
    }
    return !ctrl;
}

void EdKey(WPARAM key) {
    if (key == VK_ESCAPE) return EdCancel();  // Usually swallowed by the hook, which sends WM_CB_ESC.
    // AltGr comes as Ctrl+Alt: that is a letter.
    const bool ctrl = GetKeyState(VK_CONTROL) < 0 && GetKeyState(VK_MENU) >= 0, shift = GetKeyState(VK_SHIFT) < 0;
    g_ed.discardAt = 0;
    if (g_ed.typing >= 0 && EdTextKey(key, ctrl)) return RedrawOverlay();
    if (ctrl) {
        switch (key) {
            case 'Z': EdStep(!shift); break;
            case 'Y': EdStep(false); break;
            case 'C': return EdFinish(Finish::CopyOnly);
            case 'S': return EdFinish(Finish::Ask);
            case 'F': return EdFinish(Finish::Pin);
            case VK_RETURN: return EdFinish(Finish::Both);
            case 'D':
                if (g_ed.selected >= 0) {
                    EdPush();
                    Mark copy = g_ed.marks[g_ed.selected];
                    for (auto& p : copy.pts) p = {p.x + 14 * g_ui.s, p.y + 14 * g_ui.s};
                    copy.Changed();
                    g_ed.marks.push_back(std::move(copy));
                    g_ed.selected = static_cast<int>(g_ed.marks.size()) - 1;
                }
                break;
        }
        return RedrawOverlay();
    }
    if (key == VK_RETURN) return EdFinish(Finish::Both);
    if ((key == VK_DELETE || key == VK_BACK) && g_ed.selected >= 0) {
        EdPush();
        g_ed.marks.erase(g_ed.marks.begin() + g_ed.selected);
        g_ed.selected = -1;
    } else if (key >= VK_LEFT && key <= VK_DOWN && g_ed.selected >= 0) {
        EdPushOnce(2);
        const float step = shift ? 10.0f : 1.0f;
        const float x = key == VK_LEFT ? -step : key == VK_RIGHT ? step : 0, y = key == VK_UP ? -step : key == VK_DOWN ? step : 0;
        for (auto& p : g_ed.marks[g_ed.selected].pts) p = {p.x + x, p.y + y};
        g_ed.marks[g_ed.selected].path.Reset();
    } else if (key >= 'A' && key <= 'Z') {
        for (int i = 0; i < static_cast<int>(Tool::Count); i++) {
            if (kToolKeys[i] == static_cast<wchar_t>(key)) EdTool(static_cast<Tool>(i));
        }
    }
    RedrawOverlay();
}

void EdWheel(int notches) {
    const Tool tool = g_ed.selected >= 0 ? g_ed.marks[g_ed.selected].tool : g_ed.tool;
    if (tool == Tool::Text) {
        g_ed.size = std::clamp((g_ed.selected >= 0 ? g_ed.marks[g_ed.selected].size : g_ed.size) + 2 * notches, 10.0f, 120.0f);
        EdApply([](Mark& m) { m.size = g_ed.size; }, true);
    } else {
        g_ed.width = std::clamp((g_ed.selected >= 0 ? g_ed.marks[g_ed.selected].width : g_ed.width) + notches, 1.0f, 40.0f);
        EdApply([](Mark& m) { m.width = g_ed.width; }, true);
    }
    RedrawOverlay();
}

LPCWSTR EdCursor() {
    const D2D1_POINT_2F p = Pt(g_ui.cursor);
    if (EdHit(p) >= 0) return IDC_ARROW;
    if (g_ed.picking) return IDC_CROSS;
    D2D1_POINT_2F at[8];
    int dir[8][2];
    if (g_ed.selected >= 0) {
        for (int i = 0, n = HandlesOf(g_ed.marks[g_ed.selected], at); i < n; i++) {
            if (std::hypot(p.x - at[i].x, p.y - at[i].y) <= 9 * g_ui.s) return IDC_SIZEALL;
        }
    }
    for (int i = 0, n = AreaHandles(at, dir); i < n; i++) {
        if (std::hypot(p.x - at[i].x, p.y - at[i].y) > 8 * g_ui.s) continue;
        return !dir[i][0] ? IDC_SIZENS : !dir[i][1] ? IDC_SIZEWE : dir[i][0] == dir[i][1] ? IDC_SIZENWSE : IDC_SIZENESW;
    }
    if (!Within(AreaF(), p)) return IDC_ARROW;
    if (g_ed.tool == Tool::Select) return MarkAt(p) >= 0 ? IDC_SIZEALL : IDC_ARROW;
    return g_ed.tool == Tool::Text ? IDC_IBEAM : IDC_CROSS;
}

// What the overlay's window gets while the editor is open. False: not for the editor.
bool EdMessage(UINT msg, WPARAM wParam, LPARAM lParam, LRESULT& result) {
    result = 0;
    const POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    switch (msg) {
        case WM_CB_ESC:
        case WM_CLOSE:
        case WM_CB_HOTKEY: EdCancel(); return true;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, EdCursor()));
            result = TRUE;
            return true;
        case WM_MOUSEACTIVATE: result = MA_ACTIVATE; return true;
        case WM_MOUSEMOVE:
            g_ui.cursor = pt;
            EdMove(pt);
            RedrawOverlay();
            return true;
        case WM_LBUTTONDOWN: g_ui.cursor = pt; EdDown(pt); return true;
        case WM_LBUTTONUP: EdUp(); return true;
        case WM_CAPTURECHANGED:
            if (reinterpret_cast<HWND>(lParam) != g_ui.hwnd) EdUp();
            return true;
        case WM_RBUTTONUP:
            if (g_ed.drag == EdDrag::None) {
                EdTool(Tool::Select);
                RedrawOverlay();
            }
            return true;
        case WM_MOUSEWHEEL: EdWheel(GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? 1 : -1); return true;
        case WM_KEYDOWN:
            if (g_ed.drag == EdDrag::None) EdKey(wParam);
            return true;
        case WM_CHAR:
            if (g_ed.typing >= 0 && g_ed.drag == EdDrag::None && (GetKeyState(VK_CONTROL) >= 0 || GetKeyState(VK_MENU) < 0)) {
                if (wParam == L'\r') EdType(L"\n");
                else if (wParam >= L' ' && wParam != 0x7F) EdType(std::wstring(1, static_cast<wchar_t>(wParam)));
                RedrawOverlay();
            }
            return true;
    }
    return false;
}

void RenderOverlay() {
    if (!g_ui.frame || !g_ui.surface) return;
    if (g_ed.on) return RenderEditor();
    auto& dc = g_gfx.res;
    const float s = g_ui.s, W = float(g_ui.w), H = float(g_ui.h);
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(g_ui.frame.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0xFFFFFF), &brush);
    const POINT c = g_ui.cursor;
    const bool onBar = InBar(c);
    // The veil, with a hole where the capture goes.
    std::optional<RECT> hole;
    if (g_ui.mode == Mode::Rect && g_ui.dragging) hole = NormalRect(g_ui.a, g_ui.b);
    if (g_ui.mode == Mode::Window && g_ui.hoverWindow >= 0) {
        RECT r = g_ui.windows[g_ui.hoverWindow].rect;
        OffsetRect(&r, -g_ui.mon.left, -g_ui.mon.top);
        hole = r;
    }
    const float veil = g_ui.mode == Mode::Picker ? 0.0f : g_ui.mode == Mode::Ruler ? 0.18f : 0.38f;
    if (veil > 0) {
        brush->SetColor(Rgba(0, veil));
        if (hole) {
            const RECT& r = *hole;
            dc->FillRectangle({0, 0, W, float(r.top)}, brush.Get());
            dc->FillRectangle({0, float(r.bottom), W, H}, brush.Get());
            dc->FillRectangle({0, float(r.top), float(r.left), float(r.bottom)}, brush.Get());
            dc->FillRectangle({float(r.right), float(r.top), W, float(r.bottom)}, brush.Get());
        } else {
            dc->FillRectangle({0, 0, W, H}, brush.Get());
        }
    }
    if (hole) {
        const RECT& r = *hole;
        brush->SetColor(Rgba(g_glass.accent));
        dc->DrawRectangle({r.left + 1.0f, r.top + 1.0f, r.right - 1.0f, r.bottom - 1.0f}, brush.Get(), 2.0f);
        DrawLabel(dc.Get(), brush.Get(),
                  std::to_wstring(r.right - r.left) + L" × " + std::to_wstring(r.bottom - r.top),
                  float(r.right), float(r.bottom) + 6 * s, true);
    }
    // A crosshair while choosing where to start.
    if (g_ui.mode == Mode::Rect && !g_ui.dragging && c.x >= 0 && !onBar) {
        brush->SetColor(Rgba(0xFFFFFF, 0.55f));
        dc->FillRectangle({float(c.x), 0, float(c.x) + 1, H}, brush.Get());
        dc->FillRectangle({0, float(c.y), W, float(c.y) + 1}, brush.Get());
    }
    if (g_ui.mode == Mode::Ruler && (g_ui.dragging || g_ui.rulerShown)) {
        const D2D1_POINT_2F p1{g_ui.a.x + 0.5f, g_ui.a.y + 0.5f}, p2{g_ui.b.x + 0.5f, g_ui.b.y + 0.5f};
        brush->SetColor(Rgba(0, 0.6f));
        dc->DrawLine(p1, p2, brush.Get(), 3.0f);
        brush->SetColor(Rgba(g_glass.accent));
        dc->DrawLine(p1, p2, brush.Get(), 1.0f);
        for (auto p : {p1, p2}) {
            brush->SetColor(Rgba(0xFFFFFF));
            dc->FillEllipse({p, 3 * s, 3 * s}, brush.Get());
            brush->SetColor(Rgba(g_glass.accent));
            dc->DrawEllipse({p, 3 * s, 3 * s}, brush.Get(), 1.0f);
        }
        const int dx = std::abs(g_ui.b.x - g_ui.a.x), dy = std::abs(g_ui.b.y - g_ui.a.y);
        wchar_t text[96];
        swprintf_s(text, L"%.1f px   ·   %d × %d", std::sqrt(double(dx) * dx + double(dy) * dy), dx, dy);
        DrawLabel(dc.Get(), brush.Get(), text, p2.x + 12 * s, p2.y + 12 * s);
    } else if (g_ui.mode == Mode::Ruler && c.x >= 0 && !onBar) {
        brush->SetColor(Rgba(0xFFFFFF, 0.55f));
        dc->FillRectangle({float(c.x), 0, float(c.x) + 1, H}, brush.Get());
        dc->FillRectangle({0, float(c.y), W, float(c.y) + 1}, brush.Get());
    }
    // The magnifier: 15×15 pixels, 8 times bigger, and the color.
    if (g_ui.mode == Mode::Picker && c.x >= 0 && !onBar && g_cap.valid && g_cap.lastBitmap) {
        constexpr int kCells = 15;
        const float zoom = 8 * s, size = kCells * zoom;
        float x = c.x + 20 * s, y = c.y + 20 * s;
        if (x + size > W - 8 * s) x = c.x - 20 * s - size;
        if (y + size + 30 * s > H - 8 * s) y = c.y - 20 * s - size - 30 * s;
        const D2D1_RECT_F box{x, y, x + size, y + size};
        brush->SetColor(Rgba(0, 0.5f));
        dc->FillRoundedRectangle({{box.left - 2 * s, box.top - 2 * s, box.right + 2 * s, box.bottom + 30 * s},
                                  8 * s, 8 * s},
                                 brush.Get());
        ComPtr<ID2D1RoundedRectangleGeometry> clip;
        g_gfx.d2dFactory->CreateRoundedRectangleGeometry({box, 6 * s, 6 * s}, &clip);
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), clip.Get()), nullptr);
        const D2D1_RECT_F src{float(c.x - kCells / 2), float(c.y - kCells / 2), float(c.x + kCells / 2 + 1),
                              float(c.y + kCells / 2 + 1)};
        dc->DrawBitmap(g_cap.lastBitmap.Get(), box, 1.0f, D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR, src);
        LvGlassUse(g_ui.hwnd, src, 1);
        dc->PopLayer();
        const float cx = box.left + (kCells / 2) * zoom, cy = box.top + (kCells / 2) * zoom;
        brush->SetColor(Rgba(0));
        dc->DrawRectangle({cx - 1, cy - 1, cx + zoom + 1, cy + zoom + 1}, brush.Get(), 1.0f);
        brush->SetColor(Rgba(0xFFFFFF));
        dc->DrawRectangle({cx, cy, cx + zoom, cy + zoom}, brush.Get(), 1.0f);
        brush->SetColor(Rgba(0xFFFFFF, 0.35f));
        dc->DrawRoundedRectangle({box, 6 * s, 6 * s}, brush.Get(), 1.0f);
        const D2D1_RECT_F sw{box.left + 4 * s, box.bottom + 8 * s, box.left + 18 * s, box.bottom + 22 * s};
        brush->SetColor(Rgba(g_ui.pickedColor));
        dc->FillRoundedRectangle({sw, 3 * s, 3 * s}, brush.Get());
        brush->SetColor(Rgba(0xFFFFFF, 0.5f));
        dc->DrawRoundedRectangle({sw, 3 * s, 3 * s}, brush.Get(), 1.0f);
        const std::wstring hex = Hex(g_ui.pickedColor);
        brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        dc->DrawText(hex.c_str(), static_cast<UINT32>(hex.size()), g_ui.label.Get(),
                     {sw.right + 8 * s, box.bottom + 3 * s, box.right, box.bottom + 27 * s}, brush.Get());
    }
    // The bar.
    DrawGlassShape(dc.Get(), brush.Get(), {g_ui.bar, 8 * s, 8 * s}, s, g_ui.hwnd, g_barShadow);
    for (size_t i = 0; i < std::size(kButtons); i++) {
        const auto& def = kButtons[i];
        const auto& r = g_ui.buttonRects[i];
        if (def.separatorBefore) {
            const float x = std::round(r.left - 7 * s);
            brush->SetColor(Rgba(0xFFFFFF, 0.14f));
            dc->FillRectangle({x, r.top + 6 * s, x + std::max(1.0f, s), r.bottom - 6 * s}, brush.Get());
        }
        const bool selected = Selected(def.id);
        const bool hover = g_ui.hoverButton == static_cast<int>(i);
        if (selected || hover) {
            brush->SetColor(Rgba(0xFFFFFF, selected ? (hover ? 0.18f : 0.13f) : 0.08f));
            dc->FillRoundedRectangle({r, 4 * s, 4 * s}, brush.Get());
        }
        if (selected) {
            const float mid = (r.left + r.right) / 2;
            brush->SetColor(Rgba(g_glass.accent));
            dc->FillRoundedRectangle({{mid - 8 * s, r.bottom - 3 * s, mid + 8 * s, r.bottom - 1 * s}, 1 * s, 1 * s},
                                     brush.Get());
        }
        const bool dim = (def.id == kAudio && g_ui.kind != Kind::Video) || (def.id == kLast && IsRectEmpty(&g_ui.last));
        brush->SetColor(Rgba(def.id == kClose && hover ? 0xFF5A5F : 0xFFFFFF, dim ? 0.35f : 0.92f));
        const wchar_t* glyph = def.id == kAudio && !g_ui.audio ? L"\xE74F" : def.glyph;
        IDWriteTextFormat* format = def.id == kGif ? g_ui.gifText.Get() : g_ui.icon.Get();
        dc->DrawText(glyph, static_cast<UINT32>(wcslen(glyph)), format, r, brush.Get());
    }
    // What the pointed button does, under the bar.
    if (g_ui.hoverButton >= 0) {
        const auto& r = g_ui.buttonRects[g_ui.hoverButton];
        std::wstring name = kButtons[g_ui.hoverButton].name;
        if (kButtons[g_ui.hoverButton].id == kAudio) name += g_ui.audio ? L": ligado" : L": desligado";
        if (kButtons[g_ui.hoverButton].id == kDelay) name += g_ui.delay ? L": ligado" : L": desligado";
        ComPtr<IDWriteTextLayout> layout;
        if (SUCCEEDED(g_gfx.dwrite->CreateTextLayout(name.c_str(), static_cast<UINT32>(name.size()), g_ui.label.Get(),
                                                     2000, 24 * s, &layout))) {
            DWRITE_TEXT_METRICS m{};
            layout->GetMetrics(&m);
            const float w = std::ceil(m.widthIncludingTrailingWhitespace) + 16 * s;
            DrawLabel(dc.Get(), brush.Get(), name, (r.left + r.right) / 2 - w / 2, g_ui.bar.bottom + 8 * s);
        }
    } else if (!onBar) {
        const wchar_t* hint = g_ui.mode == Mode::Picker   ? L"Clique para copiar a cor"
                              : g_ui.mode == Mode::Ruler  ? L"Arraste entre dois pontos"
                              : g_ui.kind == Kind::Scroll ? (g_ui.mode == Mode::Window ? L"Clique na janela que rola" : L"Arraste sobre a parte que rola")
                              : g_ui.mode == Mode::Window ? L"Clique numa janela"
                              : g_ui.kind == Kind::Photo  ? L"Arraste para recortar"
                                                          : L"Arraste a área a gravar";
        ComPtr<IDWriteTextLayout> layout;
        if (SUCCEEDED(g_gfx.dwrite->CreateTextLayout(hint, static_cast<UINT32>(wcslen(hint)), g_ui.label.Get(), 2000,
                                                     24 * s, &layout))) {
            DWRITE_TEXT_METRICS m{};
            layout->GetMetrics(&m);
            const float w = std::ceil(m.widthIncludingTrailingWhitespace) + 16 * s;
            DrawLabel(dc.Get(), brush.Get(), hint, (g_ui.bar.left + g_ui.bar.right) / 2 - w / 2,
                      g_ui.bar.bottom + 8 * s);
        }
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_ui.surface.Get(), g_ui.frame.Get());
}

////////////////////////////////////////////////////////////////////////////////
// The pill: countdown, recording clock, "saved". Bottom center, above the bar.

constexpr double kInMs = 170.0, kOutMs = 220.0;

void SetWaitable(HANDLE timer, double ms, LONG periodMs = 0) {
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(std::max(ms, 1.0) * 10000.0);
    SetWaitableTimer(timer, &due, periodMs, nullptr, nullptr, FALSE);
}

std::wstring PillText() {
    auto& p = g_ui.pill;
    switch (p.state) {
        case Pill::Countdown: return L"Capturando em " + std::to_wstring(p.countdown);
        case Pill::Recording: {
            const int sec = static_cast<int>(SinceMs(p.recStart) / 1000);
            wchar_t text[64];
            swprintf_s(text, L"%s  %02d:%02d", g_rec && g_rec->gif ? L"GIF" : L"Gravando", sec / 60, sec % 60);
            return text;
        }
        case Pill::Scrolling: return L"Rolando…  " + std::to_wstring(p.scrolled) + L" px";
        case Pill::Toast: return p.text;
        default: return {};
    }
}

void RenderPill() {
    auto& p = g_ui.pill;
    if (!p.contentSurface || p.state == Pill::None) return;
    auto& dc = g_gfx.res;
    const float s = g_ui.s;
    auto bmp = TargetBitmap(p.w, p.h);
    if (!bmp) return;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0xFFFFFF), &brush);
    const float radius = (p.card.bottom - p.card.top) / 2;
    DrawGlassShape(dc.Get(), brush.Get(), {p.card, radius, radius}, s, p.hwnd, g_pillShadow);
    const auto& c = p.card;
    float x = c.left + 16 * s;
    const float midY = (c.top + c.bottom) / 2;
    if (p.state == Pill::Recording) {
        brush->SetColor(Rgba(0xE81123));
        dc->FillEllipse({{x + 5 * s, midY}, 5 * s, 5 * s}, brush.Get());
        x += 18 * s;
    } else if (p.state == Pill::Toast && p.swatch != 0xFFFFFFFF) {
        brush->SetColor(Rgba(p.swatch));
        dc->FillRoundedRectangle({{x, midY - 7 * s, x + 14 * s, midY + 7 * s}, 3 * s, 3 * s}, brush.Get());
        brush->SetColor(Rgba(0xFFFFFF, 0.5f));
        dc->DrawRoundedRectangle({{x, midY - 7 * s, x + 14 * s, midY + 7 * s}, 3 * s, 3 * s}, brush.Get(), 1.0f);
        x += 22 * s;
    } else {
        const wchar_t* glyph = p.state == Pill::Countdown ? L"\xE916" : p.state == Pill::Scrolling ? L"\xEC8F" : L"\xE73E";
        brush->SetColor(Rgba(p.state == Pill::Toast ? g_glass.accent : 0xFFFFFF, 0.95f));
        dc->DrawText(glyph, 1, g_ui.icon.Get(), {x - 4 * s, c.top, x + 20 * s, c.bottom}, brush.Get());
        x += 24 * s;
    }
    const std::wstring text = PillText();
    const bool side = p.state == Pill::Recording || p.state == Pill::Scrolling || (p.state == Pill::Toast && !p.path.empty());
    const float sideLeft = c.right - 40 * s;
    if (p.hover == 0 && p.state == Pill::Toast && !p.path.empty()) {
        brush->SetColor(Rgba(0xFFFFFF, 0.08f));
        dc->FillRoundedRectangle({{c.left + 4 * s, c.top + 4 * s, sideLeft - 2 * s, c.bottom - 4 * s}, radius - 4 * s,
                                  radius - 4 * s},
                                 brush.Get());
    }
    brush->SetColor(Rgba(0xFFFFFF, 0.95f));
    dc->DrawText(text.c_str(), static_cast<UINT32>(text.size()), g_ui.text.Get(),
                 {x, c.top, side ? sideLeft - 4 * s : c.right - 16 * s, c.bottom}, brush.Get());
    if (side) {
        const D2D1_RECT_F b{sideLeft, c.top + 4 * s, c.right - 4 * s, c.bottom - 4 * s};
        if (p.hover == 1) {
            brush->SetColor(Rgba(0xFFFFFF, 0.10f));
            dc->FillRoundedRectangle({b, radius - 4 * s, radius - 4 * s}, brush.Get());
        }
        brush->SetColor(Rgba(0xFFFFFF, 0.92f));
        const wchar_t* glyph = p.state == Pill::Toast ? L"\xE838" : L"\xE71A";  // Stop / folder.
        dc->DrawText(glyph, 1, g_ui.icon.Get(), b, brush.Get());
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(p.contentSurface.Get(), bmp.Get());
}

void ReleasePillVisuals() {
    auto& p = g_ui.pill;
    p.target.Reset();
    p.root.Reset();
    p.back.Reset();
    p.content.Reset();
    p.rootFx.Reset();
    p.backFx.Reset();
    p.slide.Reset();
    p.backClip.Reset();
    p.backSurface.Reset();
    p.contentSurface.Reset();
    p.blurTarget.Reset();
}

// The driver was updated or reset: what was made on the old device is dead (the bar would open invisible).
void ForgetOldDevice() {
    if (g_ui.made == g_lvGfxMade) return;
    g_ui.made = g_lvGfxMade;
    ReleasePillVisuals();
    g_ui.target.Reset();
    g_ui.root.Reset();
    g_ui.rootFx.Reset();
    g_ui.surface.Reset();
    g_ui.frame.Reset();
    for (auto& texture : g_ui.pixels) texture.Reset();
    g_ui.pixelFilled[0] = g_ui.pixelFilled[1] = g_ui.pixelFilled[2] = false;
}

bool EnsureFormats() {
    if (g_ui.text) return true;
    const float s = g_ui.s;
    return MakeFormat(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
                      g_ui.text) &&
           MakeFormat(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
                      g_ui.label) &&
           MakeFormat(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 16.0f * s, DWRITE_TEXT_ALIGNMENT_CENTER,
                      g_ui.icon) &&
           MakeFormat(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_BOLD, 12.0f * s, DWRITE_TEXT_ALIGNMENT_CENTER,
                      g_ui.gifText);
}

float ScaleFor(HMONITOR monitor) {
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
    if (getDpi) getDpi(monitor, 0, &dpiX, &dpiY);
    return dpiX / 96.0f;
}

void ShowPill(Pill state) {
    auto& p = g_ui.pill;
    if (!EnsureGfx()) return;
    ForgetOldDevice();
    const bool appearing = p.state == Pill::None || p.closing;
    p.state = state;
    p.closing = false;
    p.hover = -1;
    if (!g_ui.monitor) {
        POINT pt{};
        GetCursorPos(&pt);
        g_ui.monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        g_ui.s = ScaleFor(g_ui.monitor);
    }
    if (!EnsureFormats()) return;
    StartCapture(g_ui.monitor);
    const float s = g_ui.s, m = 28 * s;
    const std::wstring text = PillText();
    ComPtr<IDWriteTextLayout> layout;
    float textW = 120 * s;
    if (SUCCEEDED(g_gfx.dwrite->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), g_ui.text.Get(), 2000,
                                                 40 * s, &layout))) {
        DWRITE_TEXT_METRICS metrics{};
        layout->GetMetrics(&metrics);
        textW = std::ceil(metrics.widthIncludingTrailingWhitespace);
    }
    const bool side = state == Pill::Recording || state == Pill::Scrolling || (state == Pill::Toast && !p.path.empty());
    const float cw = std::round(16 * s + 24 * s + textW + (side ? 48 * s : 16 * s)), ch = std::round(40 * s);
    const int w = static_cast<int>(cw + 2 * m), h = static_cast<int>(ch + 2 * m);
    if (w != p.w || h != p.h || !p.root) {
        ReleasePillVisuals();
        p.w = w;
        p.h = h;
        p.card = {m, m, m + cw, m + ch};
        auto& dcomp = g_gfx.dcomp;
        if (FAILED(dcomp->CreateTargetForHwnd(p.hwnd, TRUE, &p.target)) || FAILED(dcomp->CreateVisual(&p.root)) ||
            FAILED(dcomp->CreateVisual(&p.content)) || FAILED(dcomp->CreateEffectGroup(&p.rootFx)) ||
            FAILED(dcomp->CreateTranslateTransform(&p.slide)) ||
            FAILED(dcomp->CreateSurface(w, h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                        &p.contentSurface))) {
            ReleasePillVisuals();
            return;
        }
        p.content->SetContent(p.contentSurface.Get());
        p.root->SetEffect(p.rootFx.Get());
        p.root->SetTransform(p.slide.Get());
        p.root->AddVisual(p.content.Get(), FALSE, nullptr);
        p.target->SetRoot(p.root.Get());
        if (!appearing) p.rootFx->SetOpacity(1.0f);
    }
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(g_ui.monitor, &mi);
    float taskbar = 48 * s;
    if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        RECT tr{};
        if (GetWindowRect(tray, &tr) && MonitorFromWindow(tray, MONITOR_DEFAULTTONEAREST) == g_ui.monitor &&
            tr.right - tr.left > tr.bottom - tr.top) {
            taskbar = float(tr.bottom - tr.top);
        }
    }
    const int x = (mi.rcMonitor.left + mi.rcMonitor.right) / 2 - w / 2;
    const int y = static_cast<int>(mi.rcMonitor.bottom - taskbar - 14 * s - p.card.bottom);
    SetWindowPos(p.hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    RenderPill();
    if (appearing) {
        if (auto a = Ease(0, 1, kInMs)) p.rootFx->SetOpacity(a.Get());
        if (auto a = Ease(10 * s, 0, kInMs)) p.slide->SetOffsetY(a.Get());
    }
    g_gfx.dcomp->Commit();
}

void HidePill() {
    auto& p = g_ui.pill;
    if (p.state == Pill::None || p.closing || !p.rootFx) {
        p.state = Pill::None;
        return;
    }
    p.closing = true;
    CancelWaitableTimer(p.tick);
    if (auto a = Ease(1, 0, kOutMs)) p.rootFx->SetOpacity(a.Get());
    if (auto a = Ease(0, 10 * g_ui.s, kOutMs)) p.slide->SetOffsetY(a.Get());
    g_gfx.dcomp->Commit();
    SetWaitable(p.hide, kOutMs + 20);
}

void Toast(std::unique_ptr<Saved> saved) {
    auto& p = g_ui.pill;
    p.text = saved->text;
    p.path = saved->path;
    p.swatch = saved->swatch;
    ShowPill(Pill::Toast);
    SetWaitable(p.tick, 3500);
}

////////////////////////////////////////////////////////////////////////////////
// One drawing per monitor frame. The mouse sends up to 1000 moves a second
// and each used to draw the whole screen (551 a second in lv-quadros.log); now
// a message only says that something changed and the thread's loop draws once.

void RedrawOverlay() {
    g_ui.redraw = true;
    g_ui.settle = 3;
}

// What the messages asked for. False: nothing to draw.
bool DrawPending() {
    const bool bar = std::exchange(g_ui.redraw, false) && g_ui.open;
    const bool pill = std::exchange(g_ui.pill.redraw, false) && g_ui.pill.state != Pill::None && !g_ui.pill.closing;
    if (!bar && !pill) return false;
    if (bar) g_meter.Begin();
    if (bar) {
        if (g_ui.mode == Mode::Picker) {
            g_ui.pickedColor = ReadPixel(g_ui.cursor);
            // The color comes from the copy of 2 reads ago: two more frames and it is this pixel's.
            if (--g_ui.settle > 0) g_ui.redraw = true;
        }
        RenderOverlay();
    }
    if (pill) RenderPill();
    g_gfx.dcomp->Commit();
    if (bar) g_meter.End();
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Open, act, close.

void CollectWindows() {
    g_ui.windows.clear();
    EnumWindows(
        [](HWND hwnd, LPARAM) -> BOOL {
            if (hwnd == g_ui.hwnd || hwnd == g_ui.pill.hwnd || !IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;
            const LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
            if (ex & (WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW)) return TRUE;
            BOOL cloaked = FALSE;
            DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
            if (cloaked) return TRUE;
            wchar_t name[64];
            GetClassNameW(hwnd, name, ARRAYSIZE(name));
            if (!wcscmp(name, L"Progman") || !wcscmp(name, L"WorkerW")) return TRUE;
            RECT r{};
            if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r)))) GetWindowRect(hwnd, &r);
            RECT clipped{};
            if (!IntersectRect(&clipped, &r, &g_ui.mon) || clipped.right - clipped.left < 8 ||
                clipped.bottom - clipped.top < 8) {
                return TRUE;
            }
            g_ui.windows.push_back({hwnd, clipped});
            return TRUE;
        },
        0);
}

void UpdateHoverWindow() {
    g_ui.hoverWindow = -1;
    if (g_ui.mode != Mode::Window || InBar(g_ui.cursor)) return;
    const POINT screen{g_ui.cursor.x + g_ui.mon.left, g_ui.cursor.y + g_ui.mon.top};
    for (size_t i = 0; i < g_ui.windows.size(); i++) {  // Top to bottom.
        if (PtInRect(&g_ui.windows[i].rect, screen)) {
            g_ui.hoverWindow = static_cast<int>(i);
            return;
        }
    }
}

void CloseOverlay(bool now) {
    if (!g_ui.open) return;
    CloseEditor();
    g_meter.Report(L"barra");
    g_ui.open = false;
    g_overlayOpen = false;
    g_ui.dragging = false;
    ReleaseCapture();
    if (GetForegroundWindow() == g_ui.hwnd && g_ui.before && IsWindow(g_ui.before)) SetForegroundWindow(g_ui.before);
    g_ui.before = nullptr;
    if (now || !g_ui.rootFx) {
        ShowWindow(g_ui.hwnd, SW_HIDE);
        g_ui.closing = false;
    } else {
        g_ui.closing = true;
        if (auto a = Ease(1, 0, 120)) g_ui.rootFx->SetOpacity(a.Get());
        g_gfx.dcomp->Commit();
        SetWaitable(g_ui.closeTimer, 140);
    }
    if (g_ui.pill.state == Pill::None && !g_recording && !g_scrolling) StopCapture();
}

void ShowOverlay();

void OpenOverlay() {
    if (!EnsureGfx()) return;
    RefreshTheme();
    POINT pt{};
    GetCursorPos(&pt);
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) return;
    const float s = ScaleFor(monitor);
    ForgetOldDevice();
    const bool rebuild = monitor != g_ui.monitor || s != g_ui.s || !g_ui.root;
    if (s != g_ui.s) {
        g_ui.text.Reset();
        g_ui.label.Reset();
        g_ui.icon.Reset();
        g_ui.gifText.Reset();
        ReleasePillVisuals();
    }
    g_ui.monitor = monitor;
    g_ui.mon = mi.rcMonitor;
    g_ui.s = s;
    g_ui.w = mi.rcMonitor.right - mi.rcMonitor.left;
    g_ui.h = mi.rcMonitor.bottom - mi.rcMonitor.top;
    if (!EnsureFormats()) return;
    if (rebuild) {
        g_ui.target.Reset();
        g_ui.root.Reset();
        g_ui.rootFx.Reset();
        g_ui.surface.Reset();
        g_ui.frame.Reset();
        auto& dcomp = g_gfx.dcomp;
        if (FAILED(dcomp->CreateTargetForHwnd(g_ui.hwnd, TRUE, &g_ui.target)) || FAILED(dcomp->CreateVisual(&g_ui.root)) ||
            FAILED(dcomp->CreateEffectGroup(&g_ui.rootFx)) ||
            FAILED(dcomp->CreateSurface(g_ui.w, g_ui.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                        &g_ui.surface))) {
            g_ui.root.Reset();
            return;
        }
        g_ui.frame = TargetBitmap(g_ui.w, g_ui.h);
        g_ui.root->SetContent(g_ui.surface.Get());
        g_ui.root->SetEffect(g_ui.rootFx.Get());
        g_ui.target->SetRoot(g_ui.root.Get());
    }
    LayoutBar();
    // Always opens on a photo of a rectangle (the delay and the sound stay as they were).
    g_ui.mode = Mode::Rect;
    g_ui.kind = Kind::Photo;
    g_ui.dragging = g_ui.rulerShown = false;
    g_ui.hoverButton = -1;
    g_ui.cursor = {pt.x - mi.rcMonitor.left, pt.y - mi.rcMonitor.top};
    g_ui.hoverButton = HitBar(g_ui.cursor);
    CollectWindows();
    StartCapture(monitor);
    g_ui.open = true;
    g_ui.closing = false;
    g_overlayOpen = true;
    CancelWaitableTimer(g_ui.closeTimer);
    ShowOverlay();
}

// The window on the screen, with the keyboard.
void ShowOverlay() {
    SetWindowPos(g_ui.hwnd, HWND_TOPMOST, g_ui.mon.left, g_ui.mon.top, g_ui.w, g_ui.h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    // In the foreground while open (as the Snipping Tool): the DWM takes only
    // 30 frames/s from a process without the foreground window, and the bar
    // redraws on every pointer move. The app before it gets it back on close.
    g_ui.before = GetForegroundWindow();
    if (g_ui.before == g_ui.hwnd) g_ui.before = nullptr;
    if (!SetForegroundWindow(g_ui.hwnd) || GetForegroundWindow() != g_ui.hwnd) {
        // The foreground lock: only the process that got the last input may
        // take the foreground. A tap of an unused key (vk E8) makes it ours.
        INPUT in[2]{};
        in[0].type = in[1].type = INPUT_KEYBOARD;
        in[0].ki.wVk = in[1].ki.wVk = 0xE8;
        in[1].ki.dwFlags = KEYEVENTF_KEYUP;
        SendInput(2, in, sizeof(INPUT));
        SetForegroundWindow(g_ui.hwnd);
    }
    RenderOverlay();
    if (auto a = Ease(0, 1, 150)) g_ui.rootFx->SetOpacity(a.Get());
    g_gfx.dcomp->Commit();
}

// BGRA pixels of a screen rectangle. On a monitor in HDR, a shot of its own in floating point, with its peak taken from `focus`
// (the 8-bit one cuts everything over the common white, P-045); else from the live capture.
bool GrabPixels(RECT screen, RECT focus, std::vector<BYTE>& pixels, int& w, int& h) {
    if (float white = 1; g_ui.monitor && LvHdrMonitor(g_ui.monitor, &white)) {
        RECT area{}, part{};
        if (IntersectRect(&area, &screen, &g_ui.mon) && IntersectRect(&part, &focus, &area)) {
            OffsetRect(&area, -g_ui.mon.left, -g_ui.mon.top);
            OffsetRect(&part, -g_ui.mon.left, -g_ui.mon.top);
            if (LvHdrShot(g_ui.monitor, white, area, part, pixels)) {
                w = area.right - area.left;
                h = area.bottom - area.top;
                return true;
            }
        }
    }
    if (!g_cap.valid || !g_cap.last) return false;
    RECT r{screen.left - g_cap.monRect.left, screen.top - g_cap.monRect.top, screen.right - g_cap.monRect.left,
           screen.bottom - g_cap.monRect.top};
    D3D11_TEXTURE2D_DESC last{};
    g_cap.last->GetDesc(&last);
    r.left = std::max(0L, r.left);
    r.top = std::max(0L, r.top);
    r.right = std::min(static_cast<LONG>(last.Width), r.right);
    r.bottom = std::min(static_cast<LONG>(last.Height), r.bottom);
    w = r.right - r.left;
    h = r.bottom - r.top;
    if (w <= 0 || h <= 0) return false;
    D3D11_TEXTURE2D_DESC desc{};
    desc.Width = w;
    desc.Height = h;
    desc.MipLevels = desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ComPtr<ID3D11Texture2D> staging;
    if (FAILED(g_gfx.d3d->CreateTexture2D(&desc, nullptr, &staging))) return false;
    ComPtr<ID2D1Multithread> mt;
    g_gfx.d2dFactory.As(&mt);
    ComPtr<ID3D11DeviceContext> ctx;
    g_gfx.d3d->GetImmediateContext(&ctx);
    bool ok = false;
    D3D11_BOX box{static_cast<UINT>(r.left), static_cast<UINT>(r.top), 0, static_cast<UINT>(r.right),
                  static_cast<UINT>(r.bottom), 1};
    // The same order as OnFrame (g_cap.mutex, then the D2D lock): the other
    // order lets a frame arriving now and this wait on each other forever.
    {
        std::lock_guard lock(g_cap.mutex);
        if (mt) mt->Enter();
        ctx->CopySubresourceRegion(staging.Get(), 0, 0, 0, 0, g_cap.last.Get(), 0, &box);
        if (mt) mt->Leave();
    }
    if (mt) mt->Enter();
    D3D11_MAPPED_SUBRESOURCE map{};
    if (SUCCEEDED(ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &map))) {
        pixels.resize(static_cast<size_t>(w) * h * 4);
        for (int y = 0; y < h; y++) {
            memcpy(pixels.data() + static_cast<size_t>(y) * w * 4,
                   static_cast<BYTE*>(map.pData) + static_cast<size_t>(y) * map.RowPitch, static_cast<size_t>(w) * 4);
        }
        ctx->Unmap(staging.Get(), 0);
        ok = true;
    }
    if (mt) mt->Leave();
    return ok;
}

////////////////////////////////////////////////////////////////////////////////
// The scrolling capture: the wheel turns over the chosen area, each stop is
// photographed and sewn to the one before (shared/lv-costura.h). On a thread
// and a D3D device of its own: the glass and the pill never wait for it.

HANDLE g_scrollThread = nullptr, g_scrollStop = nullptr;

// The chosen area, read again and again (the bar's windows are out of every capture).
struct AreaReader {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID3D11Texture2D> staging, converted;
    capture::Direct3D11CaptureFramePool pool{nullptr};
    capture::GraphicsCaptureSession session{nullptr};
    LvHdrMap map;
    bool hdr = false, filled = false;
    float white = 1;
    RECT area{};

    bool Open(HMONITOR monitor, RECT part) {
        area = part;
        const D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
        if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, &level, 1, D3D11_SDK_VERSION,
                                     &device, nullptr, &ctx))) {
            return false;
        }
        hdr = LvHdrMonitor(monitor, &white) && map.Make(device.Get());
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = area.right - area.left;
        desc.Height = area.bottom - area.top;
        desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BindFlags = D3D11_BIND_RENDER_TARGET;
        if (FAILED(device->CreateTexture2D(&desc, nullptr, &converted))) return false;
        desc.BindFlags = 0;
        desc.Usage = D3D11_USAGE_STAGING;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(device->CreateTexture2D(&desc, nullptr, &staging))) return false;
        auto factory = winrt::get_activation_factory<capture::GraphicsCaptureItem>();
        winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
        winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                                 ->QueryInterface(kIID_IGraphicsCaptureItemInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &raw));
        capture::GraphicsCaptureItem item{raw, winrt::take_ownership_from_abi};
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(device.As(&dxgi));
        winrt::com_ptr<::IInspectable> inspectable;
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dxgi.Get(), inspectable.put()));
        pool = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            inspectable.as<direct3d11::IDirect3DDevice>(),
            hdr ? directx::DirectXPixelFormat::R16G16B16A16Float : directx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, item.Size());
        session = pool.CreateCaptureSession(item);
        try { session.IsBorderRequired(false); } catch (...) {}
        try { session.IsCursorCaptureEnabled(false); } catch (...) {}
        session.StartCapture();
        return true;
    }

    // The area as it is now (a still screen sends nothing: then it is the one before). False: no picture yet.
    bool Read(std::vector<BYTE>& pixels) {
        capture::Direct3D11CaptureFrame frame{nullptr};
        while (auto next = pool.TryGetNextFrame()) {
            if (frame) frame.Close();
            frame = next;
        }
        if (frame) {
            winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
            winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(frame.Surface()))
                                     ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess, access.put_void()));
            ComPtr<ID3D11Texture2D> source;
            winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D), reinterpret_cast<void**>(source.GetAddressOf())));
            const D3D11_BOX box{UINT(area.left), UINT(area.top), 0, UINT(area.right), UINT(area.bottom), 1};
            if (!hdr) ctx->CopySubresourceRegion(staging.Get(), 0, 0, 0, 0, source.Get(), 0, &box);
            else if (map.Run(device.Get(), ctx.Get(), source.Get(), area, area, converted.Get(), white)) ctx->CopyResource(staging.Get(), converted.Get());
            filled = true;
            frame.Close();
        }
        D3D11_MAPPED_SUBRESOURCE m{};
        if (!filled || FAILED(ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &m))) return false;
        const size_t w = area.right - area.left, h = area.bottom - area.top;
        pixels.resize(w * h * 4);
        for (size_t y = 0; y < h; y++) memcpy(pixels.data() + y * w * 4, static_cast<BYTE*>(m.pData) + y * m.RowPitch, w * 4);
        ctx->Unmap(staging.Get(), 0);
        return true;
    }
    ~AreaReader() {
        try { if (session) session.Close(); } catch (...) {}
        try { if (pool) pool.Close(); } catch (...) {}
    }
};

void TurnWheel(int notches) {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = MOUSEEVENTF_WHEEL;
    in.mi.mouseData = static_cast<DWORD>(-WHEEL_DELTA);
    for (int i = 0; i < notches; i++) SendInput(1, &in, sizeof(in));
}

void ScrollLoop(HMONITOR monitor, RECT mon, RECT screen) {
    constexpr int kTallest = 32000;
    auto stopped = [](DWORD ms) { return WaitForSingleObject(g_scrollStop, ms) == WAIT_OBJECT_0; };
    // Ctrl would zoom the page and Shift would turn it sideways.
    for (int i = 0; i < 100 && (GetAsyncKeyState(VK_CONTROL) < 0 || GetAsyncKeyState(VK_SHIFT) < 0 || GetAsyncKeyState(VK_MENU) < 0); i++) {
        if (stopped(20)) return;
    }
    POINT before{};
    GetCursorPos(&before);
    const POINT over{(screen.left + screen.right) / 2, (screen.top + screen.bottom) / 2};
    SetCursorPos(over.x, over.y);
    // Moved by the user: the capture ends there and the pointer is theirs.
    auto theirs = [&] {
        POINT now{};
        return GetCursorPos(&now) && (std::abs(now.x - over.x) > 24 || std::abs(now.y - over.y) > 24);
    };
    RECT part = screen;
    OffsetRect(&part, -mon.left, -mon.top);
    LvStitch page;
    std::vector<BYTE> shot;
    std::vector<int> cells, last, rest;
    AreaReader reader;
    // The page at rest: three looks in a row with nothing moving (or 1.2 s: a video on the page never rests). After a turn of
    // the wheel it first has to leave the place of before: a page that starts late looked still, the wheel turned again, and
    // the double jump lost a piece of the page (P-055). Nothing in 0.45 s: it did not move.
    auto settle = [&](DWORD first) {
        last.clear();
        const ULONGLONG turned = GetTickCount64();
        bool left = rest.empty();
        if (stopped(first)) return false;
        for (int i = 0, still = 0; i < 40 && still < 3; i++) {
            if (!reader.Read(shot)) {
                if (stopped(20)) return false;
                continue;
            }
            cells = page.CellsOf(shot);
            left = left || LvStitch::Changed(rest, cells) >= 0.004 || GetTickCount64() - turned > 450;
            still = left && !last.empty() && LvStitch::Changed(last, cells) < 0.004 ? still + 1 : 0;
            last.swap(cells);
            if (still < 3 && stopped(30)) return false;
        }
        rest = last;
        return true;
    };
    bool any = false, lost = false;
    page.w = part.right - part.left;
    page.h = part.bottom - part.top;
    if (reader.Open(monitor, part) && settle(150) && !shot.empty()) {
        page.Begin(page.w, page.h, shot);
        any = true;
        int notches = 1, expected = 1, idle = 0;
        while (!theirs() && page.Height() < kTallest && size_t(page.w) * page.Height() < 120'000'000) {
            TurnWheel(notches);
            if (!settle(70)) break;
            const int moved = page.Add(shot, expected);
            if (moved < 0) {
                // Too far for one step (or the page changed on its own): back a little and shorter steps.
                if (notches > 1) {
                    INPUT in{};
                    in.type = INPUT_MOUSE;
                    in.mi.dwFlags = MOUSEEVENTF_WHEEL;
                    in.mi.mouseData = WHEEL_DELTA;
                    for (int i = 0; i < notches - 1; i++) SendInput(1, &in, sizeof(in));
                    expected = std::max(1, expected / notches);
                    notches = 1;
                    if (!settle(70)) break;
                    if (page.Add(shot, expected) >= 0) continue;
                }
                lost = true;
                break;
            }
            if (!moved) {  // The end; a second look for the pages that load more as they go.
                if (++idle == 2 || stopped(350)) break;
                continue;
            }
            idle = 0;
            // As many notches as leave more than half of the area to match: even two turns at once still share a piece.
            const double each = double(moved) / notches;
            notches = std::clamp(int(page.h * 0.42 / each), 1, 8);
            expected = int(each * notches);
            if (HWND h = g_osdWnd) PostMessageW(h, WM_CB_SCROLL, 0, page.Height());
        }
    }
    if (!theirs()) SetCursorPos(before.x, before.y);
    if (HWND h = g_osdWnd) PostMessageW(h, WM_CB_SCROLL, 1, page.Height());
    if (!any) return;
    const std::wstring size = std::to_wstring(page.w) + L" × " + std::to_wstring(page.Height());
    const bool rolled = page.at > 0;
    const int width = page.w, height = page.Height();
    SavePhoto(std::move(page.image), width, height, Finish::Both,
              !rolled ? L"Esta parte não rolou: salvei só o que aparece"
              : lost  ? L"A página mudou no meio: salva até ali (" + size + L")"
                      : L"Página copiada e salva (" + size + L")");
}

void StopScrolling(bool wait) {
    if (!g_scrollThread) return;
    SetEvent(g_scrollStop);
    if (!wait) return;
    WaitForSingleObject(g_scrollThread, 8000);
    CloseHandle(std::exchange(g_scrollThread, nullptr));
    CloseHandle(std::exchange(g_scrollStop, nullptr));
}

void StartScrolling(RECT screen) {
    RECT area{};
    if (g_scrolling || !IntersectRect(&area, &screen, &g_ui.mon) || area.right - area.left < 64 || area.bottom - area.top < 64) {
        auto saved = std::make_unique<Saved>();
        saved->text = L"Área pequena demais para rolar";
        Toast(std::move(saved));
        return;
    }
    StopScrolling(true);  // The handles of the one before.
    g_scrollStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_scrolling = true;
    g_ui.pill.scrolled = area.bottom - area.top;
    g_ui.pill.path.clear();
    ShowPill(Pill::Scrolling);
    const HMONITOR monitor = g_ui.monitor;
    const RECT mon = g_ui.mon;
    g_scrollThread = LvThread(L"Captura: rolagem", [monitor, mon, area] {
        struct Leave {
            ~Leave() { g_scrolling = false; }
        } leave;
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        ScrollLoop(monitor, mon, area);
        winrt::uninit_apartment();
    });
    if (!g_scrollThread) g_scrolling = false;
}

void StartRecording(RECT screen, Kind kind) {
    if (!StartRecorder(kind == Kind::Gif, screen, g_ui.monitor, g_ui.audio)) {
        auto saved = std::make_unique<Saved>();
        saved->text = L"Não deu para gravar";
        Toast(std::move(saved));
        return;
    }
    QueryPerformanceCounter(&g_ui.pill.recStart);
    g_ui.pill.path.clear();
    ShowPill(Pill::Recording);
    SetWaitable(g_ui.pill.tick, 1000, 1000);
}

// The capture itself, after the countdown if there is one.
void Act(RECT screen) {
    const Kind kind = g_ui.kind;
    g_ui.last = screen;
    const bool edit = g_settings.editor && GetKeyState(VK_CONTROL) >= 0;
    auto run = [screen, kind, edit] {
        if (kind == Kind::Photo) {
            std::vector<BYTE> pixels;
            int w = 0, h = 0;
            if (edit && GrabPixels(g_ui.mon, screen, pixels, w, h)) {
                RECT area = screen;
                OffsetRect(&area, -g_ui.mon.left, -g_ui.mon.top);
                OpenEditor(std::move(pixels), w, h, area);
                if (!g_ui.open) {  // After the countdown.
                    g_ui.open = g_overlayOpen = true;
                    g_ui.closing = false;
                    CancelWaitableTimer(g_ui.closeTimer);
                    ShowOverlay();
                }
                SetFocus(g_ui.hwnd);
                return;
            }
            const bool ok = GrabPixels(screen, screen, pixels, w, h);
            CloseOverlay();
            if (ok) {
                SavePhoto(std::move(pixels), w, h, Finish::Both);
            } else {
                auto saved = std::make_unique<Saved>();
                saved->text = L"Não deu para capturar";
                Toast(std::move(saved));
            }
        } else if (kind == Kind::Scroll) {
            CloseOverlay(true);
            StartScrolling(screen);
        } else {
            CloseOverlay();
            StartRecording(screen, kind);
        }
    };
    if (!g_ui.delay) {
        run();
        return;
    }
    // Out of the way for 3 s (to open a menu, say), then the capture.
    g_ui.pending = run;
    g_ui.open = false;
    g_overlayOpen = false;
    ReleaseCapture();
    ShowWindow(g_ui.hwnd, SW_HIDE);
    g_ui.pill.countdown = 3;
    g_ui.pill.path.clear();
    ShowPill(Pill::Countdown);
    SetWaitable(g_ui.pill.tick, 1000, 1000);
}

void OnButton(ButtonId id) {
    switch (id) {
        case kPhoto: g_ui.kind = Kind::Photo; break;
        case kVideo: g_ui.kind = Kind::Video; break;
        case kGif: g_ui.kind = Kind::Gif; break;
        case kRect:
        case kWindow:
            g_ui.mode = id == kRect ? Mode::Rect : Mode::Window;
            break;
        case kScroll:
            g_ui.kind = Kind::Scroll;
            g_ui.mode = Mode::Window;
            break;
        case kFull:
            // Scrolling: the window on top (the taskbar would come along).
            Act(g_ui.kind == Kind::Scroll && !g_ui.windows.empty() ? g_ui.windows[0].rect : g_ui.mon);
            return;
        case kLast: {
            RECT r{};
            if (!IntersectRect(&r, &g_ui.last, &g_ui.mon)) return;  // None yet, or on the other monitor.
            Act(r);
            return;
        }
        case kDelay: g_ui.delay = !g_ui.delay; break;
        case kAudio:
            g_ui.audio = !g_ui.audio;
            g_ui.kind = Kind::Video;
            break;
        case kPicker:
            g_ui.mode = Mode::Picker;
            g_ui.kind = Kind::Photo;
            break;
        case kRuler:
            g_ui.mode = Mode::Ruler;
            g_ui.rulerShown = false;
            break;
        case kClose: CloseOverlay(); return;
        default: break;
    }
    // Video and GIF only go with an area.
    if (g_ui.kind != Kind::Photo && (g_ui.mode == Mode::Picker || g_ui.mode == Mode::Ruler)) g_ui.mode = Mode::Rect;
    UpdateHoverWindow();
    RedrawOverlay();
}

void OnPillTick() {
    auto& p = g_ui.pill;
    if (p.state == Pill::Countdown) {
        if (--p.countdown <= 0) {
            CancelWaitableTimer(p.tick);
            HidePill();
            auto run = std::move(g_ui.pending);
            g_ui.pending = nullptr;
            g_ui.open = true;  // run() closes what is left.
            if (run) run();
            return;
        }
        ShowPill(Pill::Countdown);
    } else if (p.state == Pill::Recording) {
        ShowPill(Pill::Recording);
    } else if (p.state == Pill::Toast) {
        HidePill();
    }
}

void StopRecordingNow() {
    if (!g_recording) return;
    CancelWaitableTimer(g_ui.pill.tick);
    g_ui.pill.text = L"Salvando…";
    g_ui.pill.path.clear();
    g_ui.pill.swatch = 0xFFFFFFFF;
    ShowPill(Pill::Toast);
    StopRecorder(false);
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        if (LRESULT result = 0; g_ed.on && g_ui.open && EdMessage(msg, wParam, lParam, result)) return result;
        switch (msg) {
            case WM_CB_HOTKEY:
                if (g_scrolling) StopScrolling(false);
                else if (g_recording) StopRecordingNow();
                else if (g_ui.open) CloseOverlay();
                else if (g_ui.pill.state != Pill::Countdown) OpenOverlay();
                return 0;
            case WM_KEYDOWN:
                if (wParam != VK_ESCAPE) break;
                [[fallthrough]];
            case WM_CB_ESC:
                if (g_scrolling) StopScrolling(false);
                else if (g_ui.open) CloseOverlay();
                return 0;
            case WM_CB_SCROLL:
                if (g_ui.pill.state != Pill::Scrolling) return 0;
                g_ui.pill.scrolled = static_cast<int>(lParam);
                if (wParam) HidePill();  // The photo's own "saved" comes next.
                else ShowPill(Pill::Scrolling);
                return 0;
            case WM_CB_RECSTOP:
                StopRecordingNow();
                return 0;
            case WM_CB_SAVED: {
                std::unique_ptr<Saved> saved(reinterpret_cast<Saved*>(lParam));
                PutOnClipboard(hwnd, *saved);
                Toast(std::move(saved));
                return 0;
            }
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, g_ui.open || g_ui.pill.state != Pill::None)) return 0;
                RedrawOverlay();
                g_ui.pill.redraw = true;
                return 0;
            case WM_SETCURSOR:
                SetCursor(LoadCursorW(nullptr, InBar(g_ui.cursor) ? IDC_ARROW : IDC_CROSS));
                return TRUE;
            case WM_MOUSEMOVE: {
                if (!g_ui.open) return 0;
                g_ui.cursor = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                g_ui.hoverButton = g_ui.dragging ? -1 : HitBar(g_ui.cursor);
                if (g_ui.dragging) g_ui.b = g_ui.cursor;
                UpdateHoverWindow();
                RedrawOverlay();  // In the very next frame: the pointer never waits.
                return 0;
            }
            case WM_LBUTTONDOWN: {
                if (!g_ui.open) return 0;
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (InBar(pt)) return 0;
                if (g_ui.mode == Mode::Rect || g_ui.mode == Mode::Ruler) {
                    g_ui.dragging = true;
                    g_ui.rulerShown = false;
                    g_ui.a = g_ui.b = pt;
                    SetCapture(hwnd);
                    RedrawOverlay();
                }
                return 0;
            }
            case WM_LBUTTONUP: {
                if (!g_ui.open) return 0;
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (g_ui.dragging) {
                    g_ui.dragging = false;
                    ReleaseCapture();
                    g_ui.b = pt;
                    if (g_ui.mode == Mode::Ruler) {
                        g_ui.rulerShown = true;
                        RedrawOverlay();
                        return 0;
                    }
                    RECT r = NormalRect(g_ui.a, g_ui.b);
                    if (r.right - r.left < 4 || r.bottom - r.top < 4) {
                        RedrawOverlay();
                        return 0;
                    }
                    OffsetRect(&r, g_ui.mon.left, g_ui.mon.top);
                    Act(r);
                    return 0;
                }
                const int hit = HitBar(pt);
                if (hit >= 0) {
                    OnButton(kButtons[hit].id);
                    return 0;
                }
                if (g_ui.mode == Mode::Window && g_ui.hoverWindow >= 0) {
                    Act(g_ui.windows[g_ui.hoverWindow].rect);
                } else if (g_ui.mode == Mode::Picker && !InBar(pt)) {
                    const UINT32 color = ReadPixel(pt, true);
                    CloseOverlay();
                    auto saved = std::make_unique<Saved>();
                    saved->clipText = Hex(color);
                    saved->swatch = color;
                    saved->text = L"Copiado " + saved->clipText;
                    PutOnClipboard(hwnd, *saved);
                    Toast(std::move(saved));
                }
                return 0;
            }
            case WM_RBUTTONUP:
            case WM_CLOSE:  // Alt+F4: closed as with Esc, the window itself stays.
                CloseOverlay();
                return 0;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
        }
    } catch (...) {
        LvHandlerFailed(L"Captura: barra", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK PillWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        auto& p = g_ui.pill;
        auto hitOf = [&](POINT pt) {
            const auto& c = p.card;
            if (p.state == Pill::None || p.closing || pt.x < c.left || pt.x >= c.right || pt.y < c.top ||
                pt.y >= c.bottom) {
                return -1;
            }
            const bool side = p.state == Pill::Recording || p.state == Pill::Scrolling || (p.state == Pill::Toast && !p.path.empty());
            return side && pt.x >= c.right - 40 * g_ui.s ? 1 : 0;
        };
        switch (msg) {
            case WM_NCHITTEST: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &pt);
                return hitOf(pt) >= 0 ? HTCLIENT : HTTRANSPARENT;
            }
            case WM_MOUSEMOVE: {
                const int hit = hitOf({GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
                if (hit != p.hover) {
                    p.hover = hit;
                    p.redraw = true;
                }
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                return 0;
            }
            case WM_MOUSELEAVE:
                if (p.hover != -1) {
                    p.hover = -1;
                    p.redraw = true;
                }
                return 0;
            case WM_LBUTTONUP: {
                const int hit = hitOf({GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
                if (hit < 0) return 0;
                if (p.state == Pill::Scrolling) {
                    if (hit == 1) StopScrolling(false);
                } else if (p.state == Pill::Recording) {
                    if (hit == 1) StopRecordingNow();
                } else if (p.state == Pill::Toast && !p.path.empty()) {
                    const std::wstring path = p.path;
                    if (hit == 0) {
                        ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                    } else if (PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(path.c_str())) {
                        SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
                        ILFree(pidl);
                    }
                    HidePill();
                } else if (p.state == Pill::Countdown) {
                    // A click cancels the countdown.
                    CancelWaitableTimer(p.tick);
                    g_ui.pending = nullptr;
                    HidePill();
                }
                return 0;
            }
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
        }
    } catch (...) {
        LvHandlerFailed(L"Captura: aviso", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// A photo kept on the screen, over the windows: drag it, the wheel changes its size, the right button closes it.
struct Pin {
    HWND hwnd = nullptr;
    int w = 0, h = 0;
    float scale = 1;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root;
    ComPtr<IDCompositionSurface> surface;
};
[[clang::no_destroy]] std::vector<std::unique_ptr<Pin>> g_pins;

LRESULT CALLBACK PinWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        const auto found = std::find_if(g_pins.begin(), g_pins.end(), [&](const auto& p) { return p->hwnd == hwnd; });
        switch (msg) {
            case WM_NCHITTEST: return HTCAPTION;
            case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
            case WM_NCRBUTTONUP:
            case WM_NCLBUTTONDBLCLK: DestroyWindow(hwnd); return 0;
            case WM_CONTEXTMENU: return 0;
            case WM_MOUSEWHEEL: {
                if (found == g_pins.end()) return 0;
                Pin& p = **found;
                const float old = p.scale;
                p.scale = std::clamp(old * (GET_WHEEL_DELTA_WPARAM(wParam) > 0 ? 1.1f : 1 / 1.1f), 0.2f, 4.0f);
                if (std::abs(p.scale - 1) < 0.04f) p.scale = 1;
                const POINT at{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};  // Stays under the pointer.
                RECT r{};
                GetWindowRect(hwnd, &r);
                const float k = p.scale / old;
                p.root->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR);
                p.root->SetTransform(D2D1::Matrix3x2F::Scale(p.scale, p.scale));
                SetWindowPos(hwnd, nullptr, at.x - std::lround((at.x - r.left) * k), at.y - std::lround((at.y - r.top) * k),
                             std::max(1L, std::lround(p.w * p.scale)), std::max(1L, std::lround(p.h * p.scale)),
                             SWP_NOZORDER | SWP_NOACTIVATE);
                g_gfx.dcomp->Commit();
                return 0;
            }
            case WM_NCDESTROY:
                if (found != g_pins.end()) {
                    (*found)->hwnd = nullptr;
                    g_pins.erase(found);
                }
                break;
        }
    } catch (...) {
        LvHandlerFailed(L"Captura: fixada", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

HWND MakeWindow(const wchar_t* cls, WNDPROC proc, DWORD exStyle);

void PinPhoto(const std::vector<BYTE>& pixels, int w, int h, POINT at) {
    auto pin = std::make_unique<Pin>();
    pin->w = w;
    pin->h = h;
    pin->hwnd = MakeWindow(kPinClass, PinWndProc, 0);
    if (!pin->hwnd) return;
    SetWindowDisplayAffinity(pin->hwnd, WDA_NONE);  // It is a picture on the screen: captures show it.
    auto bitmap = TargetBitmap(w, h);
    ComPtr<ID2D1SolidColorBrush> brush;
    auto& dcomp = g_gfx.dcomp;
    if (!bitmap || FAILED(bitmap->CopyFromMemory(nullptr, pixels.data(), w * 4)) ||
        FAILED(dcomp->CreateTargetForHwnd(pin->hwnd, TRUE, &pin->target)) || FAILED(dcomp->CreateVisual(&pin->root)) ||
        FAILED(dcomp->CreateSurface(w, h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &pin->surface)) ||
        FAILED(g_gfx.res->CreateSolidColorBrush(Rgba(0xFFFFFF, 0.28f), &brush))) {
        DestroyWindow(pin->hwnd);
        return;
    }
    g_gfx.res->SetTarget(bitmap.Get());
    g_gfx.res->BeginDraw();
    g_gfx.res->SetTransform(D2D1::Matrix3x2F::Identity());
    g_gfx.res->DrawRectangle({0.5f, 0.5f, w - 0.5f, h - 0.5f}, brush.Get(), 1.0f);
    g_gfx.res->EndDraw();
    g_gfx.res->SetTarget(nullptr);
    Present(pin->surface.Get(), bitmap.Get());
    pin->root->SetContent(pin->surface.Get());
    pin->target->SetRoot(pin->root.Get());
    dcomp->Commit();
    SetWindowPos(pin->hwnd, HWND_TOPMOST, at.x, at.y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
    g_pins.push_back(std::move(pin));
}

HWND MakeWindow(const wchar_t* cls, WNDPROC proc, DWORD exStyle) {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(exStyle | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP,
                                cls, L"Captura", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) return nullptr;
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
    SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
    BOOL noTransitions = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTransitions, sizeof(noTransitions));
    return hwnd;
}

void UiThread() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    g_ui.hwnd = MakeWindow(kOverlayClass, OverlayWndProc, 0);
    g_ui.pill.hwnd = MakeWindow(kPillClass, PillWndProc, 0);
    if (!g_ui.hwnd || !g_ui.pill.hwnd) {
        winrt::uninit_apartment();
        return;
    }
    g_ui.audio = g_settings.audio;
    g_ui.closeTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_ui.pill.tick = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_ui.pill.hide = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_osdWnd = g_ui.hwnd;
    RequestBorderless();
    HANDLE waits[4] = {g_quit, g_ui.closeTimer, g_ui.pill.tick, g_ui.pill.hide};
    LvFrameClock clock;
    for (;;) {
        DWORD r = MsgWaitForMultipleObjectsEx(4, waits, g_ui.redraw || g_ui.pill.redraw ? 0 : INFINITE, QS_ALLINPUT,
                                              MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        try {
            if (r == WAIT_OBJECT_0 + 1 && g_ui.closing) {
                g_ui.closing = false;
                ShowWindow(g_ui.hwnd, SW_HIDE);
            } else if (r == WAIT_OBJECT_0 + 2) {
                OnPillTick();
            } else if (r == WAIT_OBJECT_0 + 3 && g_ui.pill.closing) {
                g_ui.pill.closing = false;
                g_ui.pill.state = Pill::None;
                ShowWindow(g_ui.pill.hwnd, SW_HIDE);
                if (!g_ui.open && !g_recording) StopCapture();
            }
        } catch (...) {
            LvHandlerFailed(L"Captura: tempo", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
        }
        MSG msg;
        // Leaves between messages too: a long queue (moves posted faster than
        // drawn) must not hold the unload past its 10 s wait, after which
        // the code of these windows is gone.
        while (WaitForSingleObject(g_quit, 0) != WAIT_OBJECT_0 && PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (WaitForSingleObject(g_quit, 0) == WAIT_OBJECT_0) break;
        try {
            if (DrawPending() && !clock.Wait(g_quit)) break;
        } catch (...) {
            LvHandlerFailed(L"Captura: desenho", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
        }
    }
    g_osdWnd = nullptr;
    StopScrolling(true);
    StopRecorder(true);
    StopCapture();
    ReleasePillVisuals();
    g_ui.target.Reset();
    g_ui.root.Reset();
    g_ui.rootFx.Reset();
    g_ui.surface.Reset();
    g_ui.frame.Reset();
    for (auto& texture : g_ui.pixels) texture.Reset();
    g_ui.pixelFilled[0] = g_ui.pixelFilled[1] = g_ui.pixelFilled[2] = false;
    g_ui.text.Reset();
    g_ui.label.Reset();
    g_ui.icon.Reset();
    g_ui.gifText.Reset();
    CloseEditor();
    g_barShadow = g_pillShadow = {};
    while (!g_pins.empty()) {
        const HWND pin = g_pins.back()->hwnd;
        if (!pin || !DestroyWindow(pin)) g_pins.pop_back();
    }
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();  // Without it the removals wait, and the whole graphics device stays alive (P-047).
    // If something still holds the device it stays, on purpose: dying inside FreeLibrary would hang Explorer (P-048).
    ID3D11Device* gpu = g_gfx.d3d.Get();
    if (gpu) gpu->AddRef();
    g_gfx = Gfx{};
    if (gpu && (gpu->AddRef(), gpu->Release()) == 1) gpu->Release();
    DestroyWindow(g_ui.hwnd);
    DestroyWindow(g_ui.pill.hwnd);
    for (HANDLE h : {g_ui.closeTimer, g_ui.pill.tick, g_ui.pill.hide}) CloseHandle(h);
    UnregisterClassW(kOverlayClass, GetModuleHandleW(nullptr));
    UnregisterClassW(kPillClass, GetModuleHandleW(nullptr));
    UnregisterClassW(kPinClass, GetModuleHandleW(nullptr));
    if (g_mfStarted) MFShutdown();
    g_mfStarted = false;
    winrt::uninit_apartment();
}

////////////////////////////////////////////////////////////////////////////////
// The shortcut: Win+Shift+S (in place of the Windows one) or Ctrl+Shift+S.

HHOOK g_keyHook = nullptr;
bool g_swallowS = false;

void TapUnusedKey() {
    // Win went down and comes up with nothing the system saw in between:
    // that would open Start. An unused key in between stops it.
    INPUT in[2]{};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = 0xE8;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
}

LRESULT CALLBACK KeyProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const auto* k = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        const bool down = wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN;
        if (!(k->flags & LLKHF_INJECTED)) {
            if (k->vkCode == 'S') {
                if (down) {
                    const bool win = (GetAsyncKeyState(VK_LWIN) | GetAsyncKeyState(VK_RWIN)) < 0;
                    const bool shift = GetAsyncKeyState(VK_SHIFT) < 0;
                    const bool ctrl = GetAsyncKeyState(VK_CONTROL) < 0;
                    const bool alt = GetAsyncKeyState(VK_MENU) < 0;
                    const bool match = g_settings.ctrlShiftS ? (ctrl && shift && !win && !alt)
                                                             : (win && shift && !ctrl && !alt);
                    const HWND h = g_osdWnd;  // Null: no bar here, the key goes on to Windows.
                    if ((match && h) || g_swallowS) {
                        if (!g_swallowS) {
                            if (win) TapUnusedKey();
                            PostMessageW(h, WM_CB_HOTKEY, 0, 0);
                        }
                        g_swallowS = true;
                        return 1;
                    }
                } else if (g_swallowS) {
                    g_swallowS = false;
                    return 1;
                }
            } else if (k->vkCode == VK_ESCAPE && down && (g_overlayOpen || g_scrolling)) {
                if (HWND h = g_osdWnd) PostMessageW(h, WM_CB_ESC, 0, 0);
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void KeysThread() {
    g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyProc, GetModuleHandleW(nullptr), 0);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_keyHook) UnhookWindowsHookEx(g_keyHook);
    g_keyHook = nullptr;
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_uiThread = LvThread(L"Captura", [] { UiThread(); });
    g_keysThread = LvThread(L"Captura: teclas", [] {
        g_keysThreadId = GetCurrentThreadId();
        KeysThread();
    });
    return TRUE;
}

void Wh_ModUninit() {
    if (g_keysThreadId) PostThreadMessageW(g_keysThreadId, WM_QUIT, 0, 0);
    if (g_quit) SetEvent(g_quit);
    for (HANDLE* t : {&g_keysThread, &g_uiThread}) {
        if (*t) {
            WaitForSingleObject(*t, 10000);
            CloseHandle(*t);
            *t = nullptr;
        }
    }
    for (HANDLE saving : std::exchange(g_saving, {})) {  // Nothing starts another: the threads that do are gone.
        // A "Salvar como" still open: closed as with Cancelar (the photo is already copied).
        for (int i = 0; i < 1200 && WaitForSingleObject(saving, 50) == WAIT_TIMEOUT; i++) {
            EnumThreadWindows(GetThreadId(saving), [](HWND h, LPARAM) -> BOOL { PostMessageW(h, WM_COMMAND, IDCANCEL, 0); return TRUE; }, 0);
        }
        CloseHandle(saving);
    }
    LvGlassJoinAccess();  // The shared glass's access request may still be waiting (shared/lv-vidro.h).
    if (g_quit) CloseHandle(g_quit);
    g_quit = nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
