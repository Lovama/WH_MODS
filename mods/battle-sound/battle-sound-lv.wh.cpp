// ==WindhawkMod==
// @id              battle-sound-lv
// @name            Som da partida (lv)
// @description     Um som curto e um cartão para voltar quando a partida do World of Tanks vai começar e você está fora do jogo; e um som ao terminar uma conversão, cópia ou download longo
// @version         1.2.3
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @compilerOptions -luser32 -lwinmm -lole32 -lmfplat -lmfreadwrite -lmfuuid -ladvapi32 -luuid -lshell32 -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -loleaut32 -lruntimeobject
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Som da partida (lv)

Você entrou na fila e saiu do jogo. Este mod avisa duas vezes que a partida
vem: quando ela **começa a carregar** (uns 30 segundos antes) e quando o botão
do World of Tanks **pisca** na barra (faltam 5 segundos). E insiste até você
voltar.

- **Em todas as saídas de som:** alto-falantes, monitor e fone ao mesmo tempo,
  seja qual for a padrão do Windows. Dá para usar só a padrão.
- **Voltar para a partida:** junto com o som, um cartão de vidro embaixo, no
  meio da tela, com a contagem. Clicar nele volta para o jogo; o botão direito
  dispensa o cartão e cala o som. Há uma opção para voltar sozinho.
- **Som ao terminar:** outro som quando acaba uma conversão, uma cópia do
  Explorer ou um download que demorou (20 segundos ou mais). Precisa do mod
  Barra de downloads (lv). Com um jogo em tela cheia na frente, fica calado.
- **Oito sons**, feitos pelo próprio mod: Gota, Vidro, Pulso, Subida, Marimba,
  Sonar, Acorde e Clarim. Todos com o mesmo volume. Ao salvar as
  configurações, o escolhido toca uma vez.
- **Um som seu:** escolha "Meu arquivo" e escreva o caminho dele (.wav, .mp3,
  .m4a, .flac, .wma). Tocam os primeiros 20 segundos, no mesmo volume dos
  outros. Se o arquivo não abrir, toca a Gota.
- **Outros jogos** que piscam o botão: acrescente o nome do .exe na lista.
- O jogo também pisca num convite de pelotão e no aviso de inatividade: aí o
  cartão só diz que o jogo está chamando.
- Não mexe no jogo: nada é carregado nele nem enviado a ele. O mod ouve o aviso
  que o Windows dá quando um botão da barra pisca e lê o diário que o jogo
  escreve (`game.log`), só com o jogo aberto e fora da frente.
- O que ele viu e fez fica em `%LOCALAPPDATA%\lv-partida.log`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- sound: drop
  $name: Sound
  $name:pt-BR: Som
  $description: Plays once when you save
  $description:pt-BR: Ao salvar, toca uma vez
  $options:
  - drop: Drop
  - glass: Glass
  - pulse: Pulse
  - rise: Rise
  - marimba: Marimba
  - sonar: Sonar
  - chord: Chord
  - call: Horn call
  - file: My own file (below)
  $options:pt-BR:
  - drop: Gota
  - glass: Vidro
  - pulse: Pulso
  - rise: Subida
  - marimba: Marimba
  - sonar: Sonar
  - chord: Acorde
  - call: Clarim
  - file: Meu arquivo (abaixo)
- volume: 70
  $name: Volume (%)
  $name:pt-BR: Volume (%)
  $description: 0 to 100, on top of the Windows volume
  $description:pt-BR: De 0 a 100, em cima do volume do Windows
- file: ""
  $name: My own file
  $name:pt-BR: Meu arquivo
  $description: Path of a .wav, .mp3, .m4a, .flac or .wma, played when the sound above is "My own file"
  $description:pt-BR: Caminho de um .wav, .mp3, .m4a, .flac ou .wma, tocado quando o som acima é "Meu arquivo"
- games: [WorldOfTanks.exe]
  $name: Games
  $name:pt-BR: Jogos
  $description: Programs whose taskbar button blinks when the battle begins
  $description:pt-BR: Programas que piscam o botão da barra quando a partida começa
- early: true
  $name: Warn as soon as the battle loads
  $name:pt-BR: Avisar já quando a partida carrega
  $description: "About 30 seconds before it begins (World of Tanks: read from its game.log)"
  $description:pt-BR: "Uns 30 segundos antes de começar (World of Tanks: lido do game.log dele)"
- insist: true
  $name: Insist until you are back
  $name:pt-BR: Insistir até você voltar
  $description: Repeats the sound; a right click on the card silences it
  $description:pt-BR: Repete o som; o botão direito no cartão cala
- everywhere: true
  $name: Play on every sound output
  $name:pt-BR: Tocar em todas as saídas de som
  $description: "Speakers, monitor and headphones at once (off: only the Windows default)"
  $description:pt-BR: "Alto-falantes, monitor e fone ao mesmo tempo (desligado: só a padrão do Windows)"
- card: true
  $name: Card to go back to the battle
  $name:pt-BR: Cartão para voltar à partida
  $description: A glass card with the countdown; a click goes back to the game
  $description:pt-BR: Um cartão de vidro com a contagem; clicar volta para o jogo
- autoReturn: false
  $name: Go back by itself
  $name:pt-BR: Voltar sozinho
  $description: Brings the game to the front as soon as the battle loads or its button blinks, whatever you are doing
  $description:pt-BR: Traz o jogo para a frente assim que a partida carrega ou o botão pisca, mesmo que você esteja digitando
- doneSound: marimba
  $name: Sound when something finishes
  $name:pt-BR: Som ao terminar
  $description: "Conversions, copies and downloads that took long (needs the mod Barra de downloads)"
  $description:pt-BR: "Conversões, cópias e downloads demorados (precisa do mod Barra de downloads)"
  $options:
  - none: None
  - drop: Drop
  - glass: Glass
  - pulse: Pulse
  - rise: Rise
  - marimba: Marimba
  - sonar: Sonar
  - chord: Chord
  - call: Horn call
  $options:pt-BR:
  - none: Nenhum
  - drop: Gota
  - glass: Vidro
  - pulse: Pulso
  - rise: Subida
  - marimba: Marimba
  - sonar: Sonar
  - chord: Acorde
  - call: Clarim
- doneSeconds: 20
  $name: Only if it took (seconds)
  $name:pt-BR: Só se demorou (segundos)
- doneConvert: true
  $name: For conversions
  $name:pt-BR: Em conversões
- doneCopy: true
  $name: For copies in Explorer
  $name:pt-BR: Em cópias do Explorer
- doneDownload: true
  $name: For downloads
  $name:pt-BR: Em downloads
*/
// ==/WindhawkModSettings==

#include <windows.h>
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
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi1_2.h>
#include <inspectable.h>
#include <audioclient.h>
#include <endpointvolume.h>
#include <functiondiscoverykeys_devpkey.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mmdeviceapi.h>
#include <mmsystem.h>
#include <windowsx.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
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
constexpr const wchar_t* kLvGlassThread = L"Som da partida: permissão do vidro";
constexpr const wchar_t* kLvGlassLog = L"cartão da partida: a captura do vidro falhou";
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

namespace {

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;
HANDLE g_stop = nullptr, g_change = nullptr, g_worker = nullptr;

////////////////////////////////////////////////////////////////////////////////
// The sounds, made here: no files. tools/test/sons.py builds this part alone, to measure and hear them.
// ==sons==

constexpr double kPi = 3.14159265358979323846;

struct Sound {
    int rate = 48000;
    std::vector<float> l, r;

    void Need(size_t n) {
        if (l.size() < n) l.resize(n), r.resize(n);
    }
};

// One of the tones that make up a note: its frequency over the note's, its volume, and the seconds it takes to fade
// (60 dB).
struct Partial {
    double ratio, gain, fade;
};

double Smooth(double x) {
    x = std::clamp(x, 0.0, 1.0);
    return x * x * (3 - 2 * x);
}

// A struck note: every partial starts together and fades at its own pace. `glide` starts it that much higher (or
// lower, negative) and brings it to the note in `settle` seconds; `pan` is -1 (left) to 1 (right).
void Strike(Sound& s, double at, double hz, double gain, double pan, const std::vector<Partial>& partials,
            double attack = 0.003, double glide = 0, double settle = 0.03) {
    const double left = std::sqrt((1 - pan) / 2) * gain, right = std::sqrt((1 + pan) / 2) * gain;
    for (const Partial& p : partials) {
        const double top = hz * p.ratio * (1 + std::max(glide, 0.0));
        if (top > s.rate * 0.4) continue;
        const size_t start = static_cast<size_t>(at * s.rate), n = static_cast<size_t>(p.fade * 1.2 * s.rate);
        s.Need(start + n);
        const double fall = std::exp(-6.9078 / (p.fade * s.rate)), closer = std::exp(-1 / (settle * s.rate));
        double level = p.gain, away = glide, phase = 0;
        for (size_t i = 0; i < n; i++) {
            const double in = Smooth(i / (attack * s.rate)), out = Smooth((n - i) / (0.03 * s.rate));
            const double v = std::sin(phase) * level * in * out;
            s.l[start + i] += static_cast<float>(v * left);
            s.r[start + i] += static_cast<float>(v * right);
            phase += 2 * kPi * hz * p.ratio * (1 + away) / s.rate;
            level *= fall;
            away *= closer;
        }
    }
}

// The partials of a string or a horn: `count` multiples of the note, the high ones softer (tilt) and fading sooner.
std::vector<Partial> Harmonics(int count, double tilt, double fade, double sooner) {
    std::vector<Partial> out;
    for (int k = 1; k <= count; k++) out.push_back({double(k), std::pow(k, -tilt), fade / (1 + sooner * (k - 1))});
    return out;
}

// A room around the sound: eight delays that feed one another, a little darker at each turn. Four short ones before
// them blur each knock, or its first echoes would be heard one by one.
void Room(Sound& s, double seconds, double wet, double bright = 0.45) {
    constexpr int kLines = 8, kLength[kLines] = {1433, 1601, 1867, 2053, 2251, 2399, 2617, 2797};
    constexpr int kBlurs = 4, kBlur[2][kBlurs] = {{113, 173, 281, 443}, {127, 191, 263, 467}};
    std::vector<double> blur[2][kBlurs];
    for (int side = 0; side < 2; side++) {
        for (int k = 0; k < kBlurs; k++) blur[side][k].assign(kBlur[side][k], 0.0);
    }
    const auto blurred = [&](int side, size_t i, double v) {
        for (int k = 0; k < kBlurs; k++) {
            double& old = blur[side][k][i % kBlur[side][k]];
            const double out = old - 0.65 * v;
            old = v + 0.65 * out;
            v = out;
        }
        return v;
    };
    std::vector<float> line[kLines];
    size_t at[kLines]{};
    double low[kLines]{}, feed[kLines];
    for (int k = 0; k < kLines; k++) {
        line[k].assign(kLength[k], 0.0f);
        feed[k] = std::pow(10.0, -3.0 * kLength[k] / (seconds * s.rate));
    }
    s.Need(s.l.size() + static_cast<size_t>(seconds * s.rate));
    for (size_t i = 0; i < s.l.size(); i++) {
        double out[kLines], sum = 0;
        for (int k = 0; k < kLines; k++) {
            low[k] += (line[k][at[k]] - low[k]) * bright;
            out[k] = low[k] * feed[k];
            sum += out[k];
        }
        const double in[2] = {blurred(0, i, s.l[i]), blurred(1, i, s.r[i])};
        for (int k = 0; k < kLines; k++) {
            line[k][at[k]] = static_cast<float>(in[k & 1] + out[k] - sum / 4);
            at[k] = (at[k] + 1) % kLength[k];
        }
        s.l[i] += static_cast<float>((out[0] - out[2] + out[4] - out[6]) * wet);
        s.r[i] += static_cast<float>((out[1] - out[3] + out[5] - out[7]) * wet);
    }
}

// How loud it sounds, in LUFS: the loudest 0.4 s, through the ear's curve (ITU-R BS.1770).
double Loudness(const Sound& s) {
    struct Filter {
        double b0, b1, b2, a1, a2, z1 = 0, z2 = 0;
        double operator()(double x) {
            const double y = b0 * x + z1;
            z1 = b1 * x - a1 * y + z2;
            z2 = b2 * x - a2 * y;
            return y;
        }
    };
    const size_t n = s.l.size(), window = static_cast<size_t>(s.rate * 0.4);
    std::vector<double> power(n);
    for (const std::vector<float>* side : {&s.l, &s.r}) {
        Filter shelf{1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585};
        Filter high{1, -2, 1, -1.99004745483398, 0.99007225036621};
        for (size_t i = 0; i < n; i++) {
            const double y = high(shelf((*side)[i]));
            power[i] += y * y;
        }
    }
    double sum = 0, best = 0;
    for (size_t i = 0; i < n; i++) {
        sum += power[i];
        if (i >= window) sum -= power[i - window];
        best = std::max(best, sum);
    }
    return best > 0 ? -0.691 + 10 * std::log10(best / double(window)) : -100;
}

// Every sound ends up equally loud, never above 0.9 of full scale, without the silence after it.
void Level(Sound& s) {
    constexpr double kLoudness = -16;  // LUFS at 100%.
    float peak = 0;
    for (size_t i = 0; i < s.l.size(); i++) peak = std::max({peak, std::fabs(s.l[i]), std::fabs(s.r[i])});
    if (peak <= 0) return;
    const float gain = static_cast<float>(std::min(std::pow(10.0, (kLoudness - Loudness(s)) / 20), 0.9 / peak));
    size_t end = 0;
    for (size_t i = 0; i < s.l.size(); i++) {
        s.l[i] *= gain;
        s.r[i] *= gain;
        if (std::fabs(s.l[i]) > 0.0003f || std::fabs(s.r[i]) > 0.0003f) end = i + 1;  // -70 dB
    }
    s.l.resize(end);
    s.r.resize(end);
    const size_t fade = std::min<size_t>(end, s.rate / 50);
    for (size_t i = 0; i < fade; i++) {
        const float out = static_cast<float>(i) / fade;
        s.l[end - 1 - i] *= out;
        s.r[end - 1 - i] *= out;
    }
}

// Notes, in Hz.
constexpr double kG3 = 196.00, kD4 = 293.66, kG4 = 392.00, kA4 = 440.00, kC5 = 523.25, kD5 = 587.33, kE5 = 659.26,
                 kFs5 = 739.99, kG5 = 783.99, kA5 = 880.00, kB5 = 987.77, kD6 = 1174.66, kE6 = 1318.51, kB6 = 1975.53;

Sound Make(std::wstring_view name) {
    Sound s;
    if (name == L"glass") {
        // Two thin glasses, a fifth apart.
        const std::vector<Partial> glass{{1, 1, 1.5}, {2.756, 0.30, 0.75}, {5.404, 0.10, 0.32}, {8.933, 0.03, 0.14}};
        Strike(s, 0, kE6, 0.9, -0.35, glass, 0.002);
        Strike(s, 0.11, kB6, 0.6, 0.2, glass, 0.002);
        Strike(s, 0.11, kE5, 0.35, 0, {{1, 1, 1.1}}, 0.02);
        Room(s, 1.5, 0.22, 0.6);
    } else if (name == L"pulse") {
        // Two soft beats and a light on the second.
        const std::vector<Partial> beat{{1, 1, 0.30}, {2, 0.45, 0.20}, {3, 0.20, 0.13}, {4, 0.08, 0.09}};
        Strike(s, 0, kG3, 1.0, 0, beat, 0.004, 0.35, 0.02);
        Strike(s, 0.19, kD4, 1.0, 0, beat, 0.004, 0.35, 0.02);
        Strike(s, 0.19, kD6, 0.22, -0.4, {{1, 1, 0.9}, {2, 0.2, 0.4}}, 0.01);
        Strike(s, 0.19, kA5, 0.22, 0.4, {{1, 1, 0.9}, {2, 0.2, 0.4}}, 0.01);
        Room(s, 0.9, 0.16);
    } else if (name == L"rise") {
        // Four notes climbing, the last one stays.
        const double notes[] = {kD5, kG5, kA5, kD6};
        for (int i = 0; i < 4; i++) {
            const double fade = i == 3 ? 1.3 : 0.5;
            Strike(s, i * 0.085, notes[i], 0.55 + i * 0.12, -0.36 + i * 0.24,
                   {{1, 1, fade}, {2, 0.28, fade * 0.6}, {3, 0.12, fade * 0.35}, {4, 0.05, fade * 0.2}}, 0.004);
        }
        Room(s, 1.2, 0.2);
    } else if (name == L"marimba") {
        // Wooden bars: the fundamental, a short fourth partial, the knock of the mallet.
        const std::vector<Partial> bar{{1, 1, 0.65}, {3.93, 0.26, 0.17}, {9.2, 0.07, 0.05}, {0.5, 0.12, 0.25}};
        Strike(s, 0, kC5, 0.9, -0.3, bar, 0.0015);
        Strike(s, 0.12, kG5, 0.8, 0, bar, 0.0015);
        Strike(s, 0.24, kE6, 0.75, 0.3, bar, 0.0015);
        Room(s, 0.8, 0.14);
    } else if (name == L"sonar") {
        // A ping that comes back twice, farther each time.
        for (int i = 0; i < 3; i++) {
            const double weaker = std::pow(0.33, i);
            Strike(s, i * 0.42, kB5, weaker, i == 1 ? -0.5 : i == 2 ? 0.5 : 0,
                   {{1, 1, 1.0}, {2, 0.18 * weaker, 0.35}, {3, 0.05 * weaker, 0.15}}, 0.006, 0.02, 0.06);
        }
        Room(s, 2.2, 0.3, 0.35);
    } else if (name == L"chord") {
        // A warm D major with the ninth: each note twice, a hair apart, one on each side. It opens bright and closes.
        const double notes[] = {kD4, kA4, kD5, kE5, kFs5};
        for (double hz : notes) {
            const std::vector<Partial> string = Harmonics(9, 1.35, 1.25, 0.42);
            Strike(s, 0, hz * 1.0018, 0.5, -0.65, string, 0.014);
            Strike(s, 0.006, hz * 0.9982, 0.5, 0.65, string, 0.014);
        }
        Strike(s, 0.02, kD6 * 1.5, 0.12, 0, {{1, 1, 0.8}}, 0.02);
        Room(s, 1.4, 0.2);
    } else if (name == L"call") {
        // Two horn notes, a fifth apart. The high partials arrive last, as in a real horn.
        const double notes[] = {kG4, kD5};
        for (int i = 0; i < 2; i++) {
            for (const Partial& p : Harmonics(10, 0.95, i ? 1.5 : 0.75, 0.16)) {
                const double late = 0.018 + 0.006 * p.ratio;
                Strike(s, i * 0.17, notes[i] * 1.0012, 0.5, -0.4, {p}, late, -0.012, 0.03);
                Strike(s, i * 0.17, notes[i] * 0.9988, 0.5, 0.4, {p}, late, -0.012, 0.03);
            }
        }
        Room(s, 1.3, 0.2, 0.4);
    } else {
        // "drop": two drops of water. The pitch jumps up as the bubble closes.
        const std::vector<Partial> bubble{{1, 1, 0.34}, {2, 0.10, 0.16}};
        Strike(s, 0, kD6 * 0.98, 1.0, -0.2, bubble, 0.004, -0.55, 0.022);
        Strike(s, 0.13, kD6 * 1.47, 0.62, 0.25, bubble, 0.004, -0.55, 0.018);
        Room(s, 1.0, 0.2, 0.55);
    }
    Level(s);
    return s;
}

// The sound as a .wav in memory. A little silence first: a sound device that was asleep eats the start.
std::vector<uint8_t> Wav(const Sound& s, int volume) {
    const double gain = std::pow(std::clamp(volume, 0, 100) / 100.0, 1.66);  // 50% sounds half as loud.
    const uint32_t lead = s.rate / 20, frames = lead + static_cast<uint32_t>(s.l.size()), bytes = frames * 4;
    std::vector<uint8_t> out(44 + bytes);
    const auto put = [&](size_t at, uint32_t value, int size) {
        for (int i = 0; i < size; i++) out[at + i] = static_cast<uint8_t>(value >> (8 * i));
    };
    std::copy_n("RIFF", 4, out.begin());
    put(4, 36 + bytes, 4);
    std::copy_n("WAVEfmt ", 8, out.begin() + 8);
    put(16, 16, 4);
    put(20, 1, 2);  // PCM
    put(22, 2, 2);
    put(24, s.rate, 4);
    put(28, s.rate * 4, 4);
    put(32, 4, 2);
    put(34, 16, 2);
    std::copy_n("data", 4, out.begin() + 36);
    put(40, bytes, 4);
    for (size_t i = 0; i < s.l.size(); i++) {
        const size_t at = 44 + (lead + i) * 4;
        put(at, static_cast<uint16_t>(std::lround(std::clamp(s.l[i] * gain, -1.0, 1.0) * 32767)), 2);
        put(at + 2, static_cast<uint16_t>(std::lround(std::clamp(s.r[i] * gain, -1.0, 1.0) * 32767)), 2);
    }
    return out;
}

// ==/sons==
////////////////////////////////////////////////////////////////////////////////
// The owner's file, decoded by Windows (the first 20 seconds), as loud as the others.

bool ReadFileSound(const std::wstring& path, Sound& s) {
    using Microsoft::WRL::ComPtr;
    ComPtr<IMFSourceReader> reader;
    if (FAILED(MFCreateSourceReaderFromURL(path.c_str(), nullptr, &reader))) return false;
    const DWORD audio = static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM);
    reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    if (FAILED(reader->SetStreamSelection(audio, TRUE))) return false;
    ComPtr<IMFMediaType> wanted, got;
    MFCreateMediaType(&wanted);
    wanted->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    wanted->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_Float);
    if (FAILED(reader->SetCurrentMediaType(audio, nullptr, wanted.Get())) ||
        FAILED(reader->GetCurrentMediaType(audio, &got))) {
        return false;
    }
    const UINT32 channels = std::max<UINT32>(1, MFGetAttributeUINT32(got.Get(), MF_MT_AUDIO_NUM_CHANNELS, 2));
    s.rate = static_cast<int>(MFGetAttributeUINT32(got.Get(), MF_MT_AUDIO_SAMPLES_PER_SECOND, 48000));
    const size_t limit = static_cast<size_t>(s.rate) * 20;
    while (s.l.size() < limit) {
        DWORD stream = 0, flags = 0;
        LONGLONG time = 0;
        ComPtr<IMFSample> sample;
        if (FAILED(reader->ReadSample(audio, 0, &stream, &flags, &time, &sample)) ||
            (flags & MF_SOURCE_READERF_ENDOFSTREAM)) {
            break;
        }
        ComPtr<IMFMediaBuffer> buffer;
        BYTE* data = nullptr;
        DWORD length = 0;
        if (!sample || FAILED(sample->ConvertToContiguousBuffer(&buffer)) ||
            FAILED(buffer->Lock(&data, nullptr, &length))) {
            continue;
        }
        const float* x = reinterpret_cast<const float*>(data);
        for (size_t i = 0; i < length / (sizeof(float) * channels) && s.l.size() < limit; i++) {
            s.l.push_back(x[i * channels]);
            s.r.push_back(x[i * channels + (channels > 1 ? 1 : 0)]);
        }
        buffer->Unlock();
    }
    if (s.l.empty()) return false;
    Level(s);
    return !s.l.empty();
}

////////////////////////////////////////////////////////////////////////////////
// Playing it.

std::vector<uint8_t> g_wav, g_doneWav;  // PlaySound reads them while they play.
std::wstring g_soundName, g_doneName;
bool g_card = true, g_autoReturn = false, g_early = true, g_insist = true, g_everywhere = true, g_doneKinds[3] = {true, true, true};
int g_doneSeconds = 20;
std::vector<std::wstring> g_games;     // Lower case.

// What the mod saw and did, so that a silent battle can be explained afterwards.
void Note(const wchar_t* format, ...) {
    wchar_t text[600], path[MAX_PATH];
    va_list args;
    va_start(args, format);
    const int n = vswprintf(text, ARRAYSIZE(text), format, args);
    va_end(args);
    if (n < 0) return;
    Wh_Log(L"%s", text);
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-partida.log", path, ARRAYSIZE(path))) return;
    HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    LARGE_INTEGER size{};
    if (GetFileSizeEx(file, &size) && size.QuadPart > 256 * 1024) {  // Months of battles: the older half goes.
        CloseHandle(file);
        const std::wstring old = std::wstring(path) + L".1";
        MoveFileExW(path, old.c_str(), MOVEFILE_REPLACE_EXISTING);
        file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_ALWAYS, 0, nullptr);
        if (file == INVALID_HANDLE_VALUE) return;
    }
    SYSTEMTIME now;
    GetLocalTime(&now);
    wchar_t line[700];
    swprintf(line, ARRAYSIZE(line), L"%04d-%02d-%02d %02d:%02d:%02d.%03d %ls\r\n", now.wYear, now.wMonth, now.wDay, now.wHour,
             now.wMinute, now.wSecond, now.wMilliseconds, text);
    char out[2100];
    DWORD done = 0;
    if (const int bytes = WideCharToMultiByte(CP_UTF8, 0, line, -1, out, sizeof(out), nullptr, nullptr); bytes > 1)
        WriteFile(file, out, bytes - 1, &done, nullptr);
    CloseHandle(file);
}

// One sound on every output at once. The Windows default may not be the one being listened to: it moves by itself when
// a game changes the screen's mode (the monitor's output goes away for a moment).
HANDLE g_hush = nullptr, g_player = nullptr;

void PlayOnAll(const std::vector<uint8_t>& wav) {
    struct Out {
        ComPtr<IAudioClient> client;
        ComPtr<IAudioRenderClient> render;
        UINT32 size = 0, sent = 0;
    };
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    {
        const auto at = [&](size_t i) { return UINT32(wav[i]) | UINT32(wav[i + 1]) << 8 | UINT32(wav[i + 2]) << 16 | UINT32(wav[i + 3]) << 24; };
        WAVEFORMATEX format{WAVE_FORMAT_PCM, 2, at(24), at(24) * 4, 4, 16, 0};  // As Wav() writes it.
        const UINT32 frames = static_cast<UINT32>((wav.size() - 44) / 4);
        ComPtr<IMMDeviceEnumerator> all;
        ComPtr<IMMDeviceCollection> list;
        UINT count = 0;
        std::vector<Out> outs;
        std::wstring names;
        CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&all));
        if (all && SUCCEEDED(all->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &list))) list->GetCount(&count);
        for (UINT i = 0; i < count; i++) {
            ComPtr<IMMDevice> device;
            Out o;
            if (FAILED(list->Item(i, &device))) continue;
            std::wstring name = L"?";
            ComPtr<IPropertyStore> props;
            PROPVARIANT v{};
            static constexpr PROPERTYKEY kFriendly{{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};
            if (SUCCEEDED(device->OpenPropertyStore(STGM_READ, &props)) && SUCCEEDED(props->GetValue(kFriendly, &v)) && v.vt == VT_LPWSTR) name = v.pwszVal;
            PropVariantClear(&v);
            HRESULT hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(o.client.GetAddressOf()));
            if (SUCCEEDED(hr)) hr = o.client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,
                                                         5000000, 0, &format, nullptr);  // Half a second.
            if (SUCCEEDED(hr)) hr = o.client->GetBufferSize(&o.size);
            if (SUCCEEDED(hr)) hr = o.client->GetService(IID_PPV_ARGS(&o.render));
            ComPtr<IAudioEndpointVolume> volume;
            BOOL mute = FALSE;
            float level = 1;
            if (SUCCEEDED(device->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(volume.GetAddressOf())))) {
                volume->GetMute(&mute);
                volume->GetMasterVolumeLevelScalar(&level);
            }
            wchar_t part[200];
            if (SUCCEEDED(hr)) swprintf(part, ARRAYSIZE(part), L"; %ls %d%%%ls", name.c_str(), static_cast<int>(level * 100 + 0.5f), mute ? L" (mudo)" : L"");
            else swprintf(part, ARRAYSIZE(part), L"; %ls falhou 0x%08X", name.c_str(), static_cast<unsigned>(hr));
            names += part;
            if (SUCCEEDED(hr)) outs.push_back(o);
        }
        const auto fill = [&](Out& o) {
            UINT32 queued = 0;
            BYTE* to = nullptr;
            if (o.sent >= frames || FAILED(o.client->GetCurrentPadding(&queued))) return;
            const UINT32 n = std::min(o.size - queued, frames - o.sent);
            if (!n || FAILED(o.render->GetBuffer(n, &to))) return;
            memcpy(to, wav.data() + 44 + size_t(o.sent) * 4, size_t(n) * 4);
            o.render->ReleaseBuffer(n, 0);
            o.sent += n;
        };
        for (Out& o : outs) fill(o);
        for (Out& o : outs) o.client->Start();
        Note(L"som em %d saída(s)%ls", static_cast<int>(outs.size()), names.c_str());
        // Fed every 100 ms while it sounds; the end is by the clock, for an output may go away in the middle.
        const ULONGLONG end = GetTickCount64() + ULONGLONG(frames) * 1000 / format.nSamplesPerSec + 150;
        while (!outs.empty() && GetTickCount64() < end && WaitForSingleObject(g_hush, 100) == WAIT_TIMEOUT)
            for (Out& o : outs) fill(o);
        for (Out& o : outs) o.client->Stop();
    }
    if (SUCCEEDED(com)) CoUninitialize();
}

void Quiet() {
    PlaySoundW(nullptr, nullptr, 0);
    if (!g_player) return;
    SetEvent(g_hush);
    WaitForSingleObject(g_player, 3000);
    CloseHandle(g_player);
    g_player = nullptr;
}

std::wstring Lower(std::wstring text) {
    if (!text.empty()) CharLowerBuffW(text.data(), static_cast<DWORD>(text.size()));
    return text;
}

// True when only the "finished" sound changed: that is the one to try out.
bool LoadSettings() {
    PCWSTR name = Wh_GetStringSetting(L"sound");
    PCWSTR file = Wh_GetStringSetting(L"file");
    Sound sound;
    bool ready = false;
    if (!wcscmp(name, L"file")) {
        std::wstring path = file;
        path.erase(std::remove(path.begin(), path.end(), L'"'), path.end());  // As "Copy as path" gives it.
        wchar_t full[MAX_PATH * 2];
        const DWORD n = ExpandEnvironmentStringsW(path.c_str(), full, ARRAYSIZE(full));
        if (n && n <= ARRAYSIZE(full) && SUCCEEDED(MFStartup(MF_VERSION, MFSTARTUP_LITE))) {
            ready = !path.empty() && ReadFileSound(full, sound);
            MFShutdown();
        }
        if (!ready) Wh_Log(L"Can't play '%s': the drop instead", path.c_str());
    }
    if (!ready) sound = Make(name);
    Quiet();  // Lets go of the old one before it is replaced.
    const int volume = Wh_GetIntSetting(L"volume");
    g_wav = Wav(sound, volume);
    PCWSTR done = Wh_GetStringSetting(L"doneSound");
    const bool onlyDone = g_soundName == name && g_doneName != done && wcscmp(done, L"none");
    g_soundName = name;
    g_doneName = done;
    g_doneWav.clear();
    if (*done && wcscmp(done, L"none")) g_doneWav = Wav(Make(done), volume);
    Wh_FreeStringSetting(done);
    g_card = Wh_GetIntSetting(L"card") != 0;
    g_autoReturn = Wh_GetIntSetting(L"autoReturn") != 0;
    g_early = Wh_GetIntSetting(L"early") != 0;
    g_insist = Wh_GetIntSetting(L"insist") != 0;
    g_everywhere = Wh_GetIntSetting(L"everywhere") != 0;
    g_doneSeconds = std::max(0, Wh_GetIntSetting(L"doneSeconds"));
    g_doneKinds[0] = Wh_GetIntSetting(L"doneConvert") != 0;
    g_doneKinds[1] = Wh_GetIntSetting(L"doneCopy") != 0;
    g_doneKinds[2] = Wh_GetIntSetting(L"doneDownload") != 0;
    Wh_FreeStringSetting(name);
    Wh_FreeStringSetting(file);
    g_games.clear();
    for (int i = 0;; i++) {
        PCWSTR game = Wh_GetStringSetting(L"games[%d]", i);
        const bool any = *game != 0;
        if (any) g_games.push_back(Lower(game));
        Wh_FreeStringSetting(game);
        if (!any) break;
    }
    if (g_games.empty()) g_games.push_back(L"worldoftanks.exe");
    return onlyDone;
}

void Play(const std::vector<uint8_t>& wav) {
    if (!wav.empty() && !PlaySoundW(reinterpret_cast<PCWSTR>(wav.data()), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT))
        Wh_Log(L"PlaySound failed (%u)", GetLastError());
}

// The battle's sound: on every output, or on the Windows default.
void Ring() {
    if (!g_everywhere) {
        Play(g_wav);
        Note(L"som na saída padrão");
        return;
    }
    if (g_wav.empty()) return;
    Quiet();
    if (!g_hush) g_hush = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    ResetEvent(g_hush);
    g_player = LvThread(L"Som em todas as saídas", [wav = g_wav] { PlayOnAll(wav); });
}

////////////////////////////////////////////////////////////////////////////////
// The taskbar button. Windows tells the shell (and whoever registers as one) each time a button blinks.

constexpr WPARAM kFlash = HSHELL_REDRAW | 0x8000;  // HSHELL_FLASH
constexpr ULONGLONG kSeriesMs = 4000;              // The next blink comes sooner: still the same call.
constexpr double kStartSeconds = 45;               // A game that is opening blinks too, when Windows keeps it back.

////////////////////////////////////////////////////////////////////////////////
// The card: the battle is loading, the countdown, it began. A click goes back to the game.

enum class Call { None, Loading, Battle, Other };  // Other: the game blinks for something else (a platoon, inactivity).
Call g_call = Call::None;
[[clang::no_destroy]] LvCard g_cardView;
HWND g_main = nullptr, g_game = nullptr;
UINT g_shellMessage = 0, g_taskbarCreated = 0;
int g_age = 0;           // Seconds since this call began.
bool g_over = false;
std::wstring g_gameName;
constexpr UINT_PTR kAlertTimer = 1, kWatchTimer = 2;
constexpr int kLeadSeconds = 5;

// A minimized game can still be the "foreground" window for a moment, when nothing else took its place.
HWND Front() {
    const HWND front = GetForegroundWindow();
    return front && IsIconic(front) ? GetDesktopWindow() : front;
}

// Ends the call: back in the game, dismissed, or too late.
void EndCall(const wchar_t* why) {
    if (g_call == Call::None) return;
    Note(L"fim do aviso: %ls", why);
    g_call = Call::None;
    KillTimer(g_main, kAlertTimer);
    g_cardView.Close();
    Quiet();
}

// As the taskbar does it: a game in exclusive full screen must not be restored from outside (P-028).
void GoToGame(HWND game) {
    if (!IsWindow(game)) return;
    // Without a click on the card this process may not take the front: an empty key makes it the last one used.
    INPUT in[2]{};
    in[0].type = in[1].type = INPUT_KEYBOARD;
    in[0].ki.wVk = in[1].ki.wVk = 0xE8;
    in[1].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(2, in, sizeof(INPUT));
    SwitchToThisWindow(game, TRUE);
}

void DrawCard(LvCard& c) {
    const int left = g_call == Call::Battle ? kLeadSeconds - g_age : 0;
    c.Box({12, 12, 48, 48}, 6, Rgba(0xFFFFFF, g_over ? 0.12f : 0.07f));
    if (left > 0) c.Text(std::to_wstring(left), {12, 12, 48, 48}, 14, Rgba(0xFFFFFF, 0.95f), true, LvCard::Center);
    else c.Text(L"\xE7FC", {12, 12, 48, 48}, 16, Rgba(0xFFFFFF, 0.95f), false, LvCard::Center, true);  // Game controller
    const std::wstring line = g_call == Call::Loading ? L"Partida encontrada" : g_call == Call::Other ? g_gameName + L" está chamando"
                              : left > 0 ? L"A partida vai começar" : L"A partida começou";
    c.Text(line, {60, 11, c.width - 14, 31}, 14, Rgba(0xFFFFFF, 0.95f), true);
    c.Text(g_call == Call::Loading ? L"Está carregando. Clique para voltar" : L"Clique para voltar", {60, 30, c.width - 14, 48}, 12,
           Rgba(0xFFFFFF, g_over ? 0.95f : 0.70f));
}

bool ShowCard(HWND game) {
    g_game = game;
    g_over = false;
    auto& c = g_cardView;
    if (!c.hwnd) {
        c.width = 268;
        c.height = 60;
        // In the middle, above where the taskbar's thumbnails open: no window covers those, and the blinking button makes
        // people hover it (docs/CONEXOES.md, LvThumbTop).
        c.place = [](const MONITORINFO& m, SIZE card, float s) {
            const int usual = m.rcMonitor.bottom - static_cast<int>(224 * s);
            int top = usual;
            if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
                const auto told = reinterpret_cast<LONG_PTR>(GetPropW(tray, L"LvThumbTop"));
                const int y = static_cast<int>(told - 0x10000);
                if (told && y < usual && y > m.rcMonitor.bottom - static_cast<int>(750 * s)) top = y;
            }
            return POINT{(m.rcMonitor.left + m.rcMonitor.right - card.cx) / 2, top - LONG(84 * s) - card.cy};  // And the volume notice.
        };
        c.draw = DrawCard;
        c.mouse = [](UINT msg, WPARAM, D2D1_POINT_2F) {
            if (msg == WM_LBUTTONUP) {
                const HWND game = g_game;
                EndCall(L"clique no cartão");
                GoToGame(game);
            } else if (msg == WM_RBUTTONUP || msg == WM_MBUTTONUP) EndCall(L"dispensado");
            else if (const bool over = msg != WM_MOUSELEAVE; over != g_over) {
                g_over = over;
                g_cardView.Redraw();
            }
        };
        if (!c.Create(L"LvBattleCard")) return false;
    }
    if (!c.Open(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY))) return false;
    if (g_call == Call::Battle) c.Strip({12, 55, c.width - 12, 57}, g_glass.accent, 1, 0, kLeadSeconds * 1000.0);
    else c.NoStrip();
    return IsWindowVisible(c.hwnd);
}

// Rings again at these seconds, and gives up at the last one.
constexpr int kRings[][8] = {{7, 14, 21, 28, 36, 44, 60, 90}, {2, 4, 7, 11, 16, 24, 34, 60}, {4, 10, 20, 0, 0, 0, 0, 0}};

void StartCall(Call call, HWND game) {
    g_call = call;
    g_age = 0;
    Ring();
    // Over something in exclusive full screen the card would throw it off the screen (P-044).
    if (g_card) Note(L"cartão: %ls", LvFullScreen() ? L"não, há uma tela cheia na frente" : ShowCard(game) ? L"apareceu" : L"NÃO ABRIU");
    g_game = game;
    SetTimer(g_main, kAlertTimer, 1000, nullptr);
    if (g_autoReturn) GoToGame(game);
}

void AlertSecond() {
    if (g_call == Call::None) return;
    if (!IsWindow(g_game)) return EndCall(L"o jogo fechou");
    if (Front() == g_game) return EndCall(L"o jogo está na frente");
    g_age++;
    const auto& rings = kRings[static_cast<int>(g_call) - 1];
    int last = 0;
    for (int at : rings) last = std::max(last, at);
    if (g_age >= last) return EndCall(L"ninguém voltou");
    if (g_insist && std::find(std::begin(rings), std::end(rings), g_age) != std::end(rings)) Ring();
    if (g_call == Call::Battle && g_age <= kLeadSeconds) g_cardView.Redraw();
}

////////////////////////////////////////////////////////////////////////////////
// The game: which window it is, whether it is in front, and what its own log says (only read, only while it is away).

struct GameLog {
    HANDLE file = INVALID_HANDLE_VALUE;
    LONGLONG at = 0;
    std::string rest;
    bool battle = false;

    bool Open() const { return file != INVALID_HANDLE_VALUE; }
    void Close() {
        if (Open()) CloseHandle(file);
        *this = GameLog{};
    }
    // World of Tanks writes game.log one folder above its program (win64\WorldOfTanks.exe).
    void Start(std::wstring exe) {
        Close();
        for (int up = 0; up < 2 && !Open(); up++) {
            const size_t cut = exe.find_last_of(L'\\');
            if (cut == std::wstring::npos) return;
            exe.resize(cut);
            file = CreateFileW((exe + L"\\game.log").c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                               OPEN_EXISTING, 0, nullptr);
        }
        LARGE_INTEGER size{};
        if (!Open() || !GetFileSizeEx(file, &size)) return Close();
        at = std::max<LONGLONG>(0, size.QuadPart - 2 * 1024 * 1024);
        More();  // Where it is now: no news.
    }
    // The new lines. True: a battle began to load.
    bool More() {
        LARGE_INTEGER size{};
        if (!Open() || !GetFileSizeEx(file, &size)) return false;
        if (size.QuadPart < at) at = 0, rest.clear();  // Written again from the start.
        bool news = false;
        char buffer[65536];
        while (at < size.QuadPart) {
            OVERLAPPED where{};
            where.Offset = static_cast<DWORD>(at);
            where.OffsetHigh = static_cast<DWORD>(at >> 32);
            DWORD got = 0;
            if (!ReadFile(file, buffer, sizeof(buffer), &got, &where) || !got) break;
            at += got;
            rest.append(buffer, got);
            size_t from = 0;
            for (size_t end; (end = rest.find('\n', from)) != std::string::npos; from = end + 1) {
                const std::string_view line(rest.data() + from, end - from);
                const size_t space = line.find("Space is changed: "), to = line.find("-> ", space == line.npos ? 0 : space);
                if (space == line.npos || to == line.npos) continue;
                const bool now = line.substr(to + 3, 6) == "Battle";  // BattleLoadingSpace, BattleSpace
                news |= now && !battle;
                battle = now;
            }
            rest.erase(0, from);
        }
        return news;
    }
};
GameLog g_log;
HWND g_watched = nullptr;      // The game's window, open and not in front.
ULONGLONG g_awaySince = 0;
std::wstring g_title;

struct Program {
    std::wstring path, name;
    double seconds = 0;  // Since it opened.
    bool game = false;
};

Program ProgramOf(HWND hwnd) {
    Program p;
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    HANDLE process = pid ? OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid) : nullptr;
    if (!process) return p;
    wchar_t path[1024];
    DWORD size = ARRAYSIZE(path);
    if (QueryFullProcessImageNameW(process, 0, path, &size)) p.path = path;
    p.name = Lower(p.path.substr(p.path.find_last_of(L'\\') + 1));
    FILETIME created, exited, kernel, user, now;
    if (GetProcessTimes(process, &created, &exited, &kernel, &user)) {
        GetSystemTimeAsFileTime(&now);
        const auto ticks = [](FILETIME t) { return (LONGLONG(t.dwHighDateTime) << 32) | t.dwLowDateTime; };
        p.seconds = (ticks(now) - ticks(created)) / 1e7;
    }
    CloseHandle(process);
    p.game = std::find(g_games.begin(), g_games.end(), p.name) != g_games.end();
    return p;
}

std::wstring TitleOf(HWND hwnd) {
    wchar_t title[128];
    return std::wstring(title, GetWindowTextW(hwnd, title, ARRAYSIZE(title)));
}

void StopWatching() {
    g_watched = nullptr;
    g_log.Close();
    KillTimer(g_main, kWatchTimer);
}

// The game went behind (or was found there): from now on its log is read, once a second.
void Watch(HWND hwnd, const Program& p) {
    if (g_watched == hwnd) return;
    g_watched = hwnd;
    g_awaySince = GetTickCount64();
    g_title = TitleOf(hwnd);
    g_log.Close();
    if (p.name == L"worldoftanks.exe") g_log.Start(p.path);
    Note(L"%ls fora da frente; diário %ls", p.name.c_str(), !g_log.Open() ? L"não achado" : g_log.battle ? L"aberto (em partida)" : L"aberto (na garagem)");
    if (g_log.Open()) SetTimer(g_main, kWatchTimer, 1000, nullptr);
}

HWND g_front = nullptr;  // The game's window, last seen in front.
void FrontChanged(HWND activated = nullptr) {
    // A game taking the screen is told as active while it still counts as minimized: what Windows told wins.
    const HWND front = activated && (activated == g_front || activated == g_watched) ? activated : Front();
    if (front && (front == g_front || front == g_watched || ProgramOf(front).game)) {
        g_front = front;
        if (g_watched == front) Note(L"jogo na frente");
        if (g_watched) StopWatching();
        EndCall(L"o jogo está na frente");
    } else if (g_front && front) {
        const HWND game = std::exchange(g_front, nullptr);
        if (IsWindow(game)) Watch(game, ProgramOf(game));
    }
}

// A game that is already open: when the mod starts, and when another one closes.
BOOL CALLBACK FindGameIn(HWND hwnd, LPARAM) {
    if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER) || TitleOf(hwnd).empty()) return TRUE;
    const Program p = ProgramOf(hwnd);
    if (!p.game) return TRUE;
    if (hwnd == Front()) g_front = hwnd;
    else Watch(hwnd, p);
    return FALSE;
}
void FindGame() { EnumWindows(FindGameIn, 0); }

void WatchSecond() {
    if (!IsWindow(g_watched)) return StopWatching();
    if (Front() == g_watched) return FrontChanged();  // It came back without a word.
    if (!g_log.More()) return;
    Note(L"o diário diz: a partida está carregando");
    if (g_early && g_call == Call::None && Front() != g_watched) StartCall(Call::Loading, g_watched);
}

ULONGLONG g_lastBlink = 0;

// `sure`: Windows said "it blinks". When the button was already lit for something else it only says "redraw".
void OnBlink(HWND hwnd, bool sure) {
    const ULONGLONG now = GetTickCount64();
    if (!sure && (hwnd != g_watched || !g_log.battle || now - g_awaySince < 3000)) return;
    const bool same = now - g_lastBlink < kSeriesMs;
    if (sure || !same) {
        const Program p = ProgramOf(hwnd);
        if (!p.game) return;
        if (!sure) {
            const std::wstring title = TitleOf(hwnd);
            if (title != std::exchange(g_title, title)) return;  // Only a new title.
        }
        g_lastBlink = now;
        if (same) return;
        const wchar_t* how = sure ? L"piscou" : L"redesenhou o botão";
        if (Front() == hwnd) return Note(L"%ls %ls, já na frente", p.name.c_str(), how);
        if (!g_watched) Watch(hwnd, p);
        if (g_log.Open()) g_log.More();
        const bool known = g_log.Open() && g_watched == hwnd;  // Its log tells a battle from a platoon's invitation.
        const bool battle = p.name == L"worldoftanks.exe" && (!known || g_log.battle);
        if (p.seconds < kStartSeconds && !(known && g_log.battle))
            return Note(L"%ls %ls %.0f s depois de abrir: não é partida", p.name.c_str(), how, p.seconds);
        g_gameName = TitleOf(hwnd);
        if (g_gameName.empty()) g_gameName = p.name;
        if (g_call == Call::Battle) return;
        Note(L"%ls %ls: %ls", p.name.c_str(), how, battle ? L"a partida vai começar" : L"está chamando");
        StartCall(battle ? Call::Battle : Call::Other, hwnd);
    }
}

// Barra de downloads tells when something finishes (docs/CONEXOES.md). wParam: 0 conversion, 1 copy, 2 download.
constexpr UINT kDoneMessage = WM_APP + 0x701;
void OnDone(WPARAM kind, LPARAM seconds) {
    if (kind > 2 || !g_doneKinds[kind] || seconds < g_doneSeconds || g_doneWav.empty() || LvFullScreen()) return;
    Wh_Log(L"Finished after %d s (kind %d)", static_cast<int>(seconds), static_cast<int>(kind));
    Play(g_doneWav);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == g_shellMessage && g_shellMessage) {
        const HWND which = reinterpret_cast<HWND>(lParam);
        const WPARAM what = wParam & 0x7FFF;
        if (wParam == kFlash) OnBlink(which, true);
        else if (what == HSHELL_REDRAW) OnBlink(which, false);
        else if (what == HSHELL_WINDOWACTIVATED) FrontChanged(which);
        else if (what == HSHELL_GETMINRECT) FrontChanged();
        else if (what == HSHELL_WINDOWDESTROYED && (which == g_watched || which == g_front)) {
            g_front = nullptr;
            if (g_call != Call::None && which == g_game) EndCall(L"o jogo fechou");
            StopWatching();
            FindGame();
        } else if (what == HSHELL_WINDOWCREATED && which != Front()) {
            if (const Program p = ProgramOf(which); p.game) Watch(which, p);  // It opened behind.
        }
        return 0;
    }
    if (message == WM_TIMER) {
        if (wParam == kAlertTimer) AlertSecond();
        else if (wParam == kWatchTimer) WatchSecond();
        return 0;
    }
    if (message == kDoneMessage) {
        OnDone(wParam, lParam);
        return 0;
    }
    if (message == g_taskbarCreated && g_taskbarCreated) {  // Explorer started again.
        DeregisterShellHookWindow(hwnd);
        RegisterShellHookWindow(hwnd);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void Work() {
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    LoadSettings();
    g_shellMessage = RegisterWindowMessageW(L"SHELLHOOK");
    g_taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvBattleSound";
    RegisterClassW(&wc);
    // A real top-level window, never shown: a message-only one doesn't get the shell's messages.
    HWND hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0, nullptr,
                                nullptr, wc.hInstance, nullptr);
    if (!hwnd || !RegisterShellHookWindow(hwnd)) Wh_Log(L"No shell messages (%u)", GetLastError());
    if (hwnd) ChangeWindowMessageFilterEx(hwnd, kDoneMessage, MSGFLT_ALLOW, nullptr);  // From Explorer, which isn't elevated.
    g_main = hwnd;
    FindGame();
    const HANDLE waits[] = {g_stop, g_change};
    for (;;) {
        const DWORD r = MsgWaitForMultipleObjectsEx(2, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1) {
            const bool done = LoadSettings();
            if (done) Play(g_doneWav);  // So the owner hears the choice.
            else Ring();
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
    }
    StopWatching();
    Quiet();
    g_cardView.Destroy();
    LvGlassJoinAccess();
    if (hwnd) {
        DeregisterShellHookWindow(hwnd);
        DestroyWindow(hwnd);
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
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
    g_worker = LvThread(L"Som da partida", [] { Work(); });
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
    if (g_worker) WaitForSingleObject(g_worker, 5000);
    ExitProcess(0);
}
