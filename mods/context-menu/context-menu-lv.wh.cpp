// ==WindhawkMod==
// @id              context-menu-lv
// @name            Context Menu (lv)
// @description     Menu do botão direito em vidro desfocado ao vivo, desenhado pela GPU no Explorer, na área de trabalho e na barra de tarefas: animações suaves, itens organizados
// @version         1.0-lv.27
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lshcore -lgdi32 -luser32 -lole32 -loleaut32 -luuid -lshell32 -lshlwapi -lruntimeobject -lwindowsapp
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Context Menu (lv)

O menu do botão direito (Explorer, área de trabalho e barra de tarefas)
desenhado pela GPU, no ritmo do monitor.

- **Vidro desfocado ao vivo**, véu grafite, sombra suave; o item sob o mouse
  fica roxo na hora.
- **Animações curtas, sem molas**: abre saindo do cursor, submenus deslizam,
  o clique confirma com um flash.
- **Organizado**: Recortar, Copiar, Colar, Renomear, Compartilhar e Excluir
  numa faixa de ícones; Abrir e Abrir com juntos no topo; itens de programas
  em **Programas** e itens raros em **Mais opções**. **Shift + clique
  direito** mostra o menu completo.
- **Novo** com lista própria (Pasta, texto, Office, código); o ícone voa até
  o lugar e o item já fica pronto para renomear.
- **Perguntar ao Claude / ao Gemini**: abre o app com os arquivos anexados.
- **Copiar caminho** em vários formatos, cada um com prévia.
- **Converter para**: só os formatos que fazem sentido.
  - Imagens: PNG, JPG, HEIC, BMP, TIFF, ICO, PDF (várias: juntar em um PDF),
    reduzir para 1920 ou 1280 px.
  - PDF: PNG/JPG por página, Word, TXT, compactar.
  - Word, Excel, PowerPoint e HTML: PDF.
  - Vídeo: MP4 (H.264 na GPU), caber em 25 ou 10 MB, GIF (de um vídeo:
    escolher o trecho), MP3, M4A; vários: juntar vídeos.
  - Áudio: MP3, M4A, WAV.
- **Extrair aqui** (.zip, .7z, .rar, .tar, .gz, .cab, .iso) e **Compactar em
  .zip**.
- **Ferramentas** (cada uma só onde faz sentido):
  - **Quem está usando?**: os programas que prendem o arquivo ou a pasta,
    com Fechar.
  - **Renomear em lote…**: numerar, substituir ou pela data da foto
    (Ctrl+Z na pasta desfaz).
  - **Limpar dados da foto**: uma cópia sem GPS, câmera e datas.
  - **Marca d'água…**: texto (9 lugares, tamanho, opacidade) e borda, com
    prévia.
  - **Cortar vídeo…**: trechos com prévia e som, girar, recortar, tirar o
    som, salvar um quadro; sem recodificar quando dá.
  - **Organizar pasta**: Imagens, Vídeos, Documentos… (Ctrl+Z desfaz).
  - **Achar duplicados**: pelo conteúdo; as cópias vão para a Lixeira.
  - **Cor da pasta**: a pasta aparece na cor escolhida; Padrão devolve o ícone
    de antes.
  - No fundo da pasta: **Organizar esta pasta** e **Achar duplicados aqui**.

O trabalho roda no lv-convert, fora do Explorer. A animação roda dentro dele,
a 180 fps: os arquivos saem dos ícones, giram no centro e o resultado pousa
no lugar exato (com o Explorer GPU (lv), no ícone desenhado pela GPU).
Trabalhos longos vão para um cartão no canto. **Mais opções…** abre a janela
com formato, tamanho, qualidade, DPI, página, vídeo e pasta de destino.

Requer o lv-convert em `%LOCALAPPDATA%\Programs\lv-convert`
(`tools/build-converter.sh`).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- iconRow: true
  $name: Faixa de ícones no topo
  $description: Recortar, Copiar, Colar, Renomear, Compartilhar e Excluir como ícones
- groupPrograms: true
  $name: Agrupar programas
  $description: Itens de programas num submenu Programas e itens raros do Windows em Mais opções
- animate: true
  $name: Animar ao abrir e fechar
- glass: true
  $name: Vidro desfocado ao vivo
  $description: O fundo desfoca o que está atrás do menu, em tempo real. Menus abertos não aparecem em capturas de tela
- askAssistants: true
  $name: Perguntar ao Claude e ao Gemini
  $description: Em arquivos, abre o app num chat novo com os arquivos anexados (a mensagem não é enviada)
- terminalHere: true
  $name: Abrir no Terminal com opções
  $description: O item Abrir no Terminal vira um submenu (Prompt de comando, PowerShell 7, Windows PowerShell, WSL, Git Bash, Developer PowerShell), abrindo na pasta. Shift no clique abre como administrador
- quickNew: true
  $name: Novo com lista própria
  $description: O submenu Novo mostra só Pasta, .txt, .bat, .css, .xlsx, .html, .js, .pptx, .py e .docx, e já começa a renomear
- convert: true
  $name: Converter para
  $description: Em arquivos, converte para outros formatos (imagem, PDF, Word, áudio, vídeo) com o lv-convert, mostrando o progresso num cartão de vidro
- tools: true
  $name: Ferramentas
  $description: Submenu com Quem está usando?, Renomear em lote, Limpar dados da foto, Marca d'água, Cortar vídeo, Organizar pasta e Achar duplicados (com o lv-convert)
- folderColor: true
  $name: Cor da pasta
  $description: Em Ferramentas, pinta o ícone das pastas selecionadas; Padrão devolve o ícone de antes
- powerCard: true
  $name: Desligar de vidro (Alt+F4)
  $description: Alt+F4 na área de trabalho abre um cartão de vidro com Desligar, Reiniciar, Suspender e Bloquear no lugar da caixa antiga (com o lv-convert). Com uma atualização esperando o reinício, o cartão oferece instalá-la
*/
// ==/WindhawkModSettings==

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
#include <windowsx.h>
#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <inspectable.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <appmodel.h>
#include <uiautomation.h>
#include <wincodec.h>
#include <exdisp.h>
#include <thumbcache.h>
#include <servprov.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <optional>
#include <random>
#include <string>
#include <thread>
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

// Windhawk's Clang ignores __declspec(uuid) on hand-declared interfaces, so
// these use explicit GUIDs and raw QueryInterface.
struct {
    bool iconRow = true;
    bool groupPrograms = true;
    bool animate = true;
    bool glass = true;
    bool quickNew = true;
    bool convert = true;
    bool tools = true;
    bool powerCard = true;
    bool folderColor = true;
    bool askAssistants = true;
    bool terminalHere = true;
} g_settings;

// lv.20: the glass core (D3D11/D2D/DComp, WGC capture, theme) is the shared piece lv-vidro,
// the same as the cards'. The menu adds the life lock, the delayed stop and MenuEase (below).
std::atomic<HWND> g_osdWnd{nullptr};  // The root popup while a menu is open (WM_LV_FRAME goes here).
constexpr UINT WM_LV_FRAME = WM_APP + 0x4C1;
constexpr wchar_t kLvGlassThread[] = L"Menu: permissão do vidro";
constexpr wchar_t kLvGlassLog[] = L"Glass: capture failed";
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

UINT32 AccentRgb() { return g_glass.accent; }

UINT32 ReadAccentRgb() {
    if (const DWORD theme = LvThemeValue(L"Accent", 0xFFFFFFFF); theme != 0xFFFFFFFF) return theme & 0xFFFFFF;
    DWORD color = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) return color & 0xFFFFFF;
    return 0x680081;
}

bool IsPortuguese() { return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE; }

////////////////////////////////////////////////////////////////////////////////
// The menu model, read from the HMENU the caller passed.

struct Icon {
    std::vector<UINT32> pixels;  // Premultiplied BGRA, top-down.
    int w = 0, h = 0;
    ComPtr<ID2D1Bitmap> bitmap;
};

struct Entry {
    enum Kind { Command, Separator, Submenu, Group, Accordion } kind = Command;
    std::wstring text, shortcut, key;  // key: lowercase text without & and dots.
    UINT id = 0;
    HMENU hmenu = nullptr;  // The menu this item belongs to.
    int index = -1;         // Its position there.
    HMENU sub = nullptr;
    bool disabled = false, checked = false, radio = false, isDefault = false;
    bool child = false;  // A row inside the accordion.
    wchar_t glyph = 0;
    std::shared_ptr<Icon> icon;
    std::vector<Entry> children;  // Group: our own submenu (Programas, Mais opções); Accordion: its rows.
    bool selectable() const { return kind != Separator && !disabled; }
    bool opens() const { return kind == Submenu || kind == Group; }
};

struct RowButton {
    UINT id;
    HMENU hmenu;
    int index;
    wchar_t glyph;
    bool disabled;
};

std::wstring Normalize(const std::wstring& text) {
    std::wstring out;
    for (wchar_t c : text) {
        if (c == L'&' || c == L'.' || c == 0x2026) continue;
        out += static_cast<wchar_t>(towlower(c));
    }
    while (!out.empty() && out.back() == L' ') out.pop_back();
    while (!out.empty() && out.front() == L' ') out.erase(out.begin());
    return out;
}

void SplitLabel(const wchar_t* raw, std::wstring& text, std::wstring& shortcut) {
    std::wstring s(raw);
    size_t tab = s.find(L'\t');
    if (tab != std::wstring::npos) {
        shortcut = s.substr(tab + 1);
        s = s.substr(0, tab);
    }
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == L'&') {
            if (i + 1 < s.size() && s[i + 1] == L'&') {
                text += L'&';
                i++;
            }
            continue;
        }
        text += s[i];
    }
}

// Draws with GDI twice, on black and on white, and recovers the alpha from
// the difference: shell icons drawn through WM_DRAWITEM don't carry alpha.
std::shared_ptr<Icon> CaptureMatted(int w, int h, void (*draw)(HDC, RECT, void*), void* ctx) {
    if (w <= 0 || h <= 0 || w > 256 || h > 256) return nullptr;
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    UINT32* bits[2] = {};
    HBITMAP dib[2] = {};
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return nullptr;
    for (int pass = 0; pass < 2; pass++) {
        dib[pass] = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, reinterpret_cast<void**>(&bits[pass]), nullptr, 0);
        if (!dib[pass]) continue;
        std::fill(bits[pass], bits[pass] + w * h, pass ? 0x00FFFFFFu : 0u);
        HGDIOBJ old = SelectObject(dc, dib[pass]);
        draw(dc, RECT{0, 0, w, h}, ctx);
        GdiFlush();
        SelectObject(dc, old);
    }
    DeleteDC(dc);
    std::shared_ptr<Icon> icon;
    if (bits[0] && bits[1]) {
        icon = std::make_shared<Icon>();
        icon->w = w;
        icon->h = h;
        icon->pixels.resize(w * h);
        bool any = false;
        for (int i = 0; i < w * h; i++) {
            UINT32 b = bits[0][i], wh = bits[1][i];
            int diff = (((wh >> 16) & 0xFF) - ((b >> 16) & 0xFF) + ((wh >> 8) & 0xFF) - ((b >> 8) & 0xFF) +
                        (wh & 0xFF) - (b & 0xFF)) / 3;
            int a = std::clamp(255 - diff, 0, 255);
            int r = std::min<int>((b >> 16) & 0xFF, a), g = std::min<int>((b >> 8) & 0xFF, a),
                bl = std::min<int>(b & 0xFF, a);
            icon->pixels[i] = (UINT32(a) << 24) | (r << 16) | (g << 8) | bl;
            any = any || a;
        }
        if (!any) icon.reset();
    }
    for (HBITMAP d : dib) if (d) DeleteObject(d);
    return icon;
}

struct OwnerDrawCtx {
    HWND owner;
    HMENU menu;
    UINT id;
    ULONG_PTR data;
};

void OwnerDrawThunk(HDC dc, RECT rc, void* p) {
    auto* c = static_cast<OwnerDrawCtx*>(p);
    DRAWITEMSTRUCT dis{};
    dis.CtlType = ODT_MENU;
    dis.itemID = c->id;
    dis.itemAction = ODA_DRAWENTIRE;
    dis.hwndItem = reinterpret_cast<HWND>(c->menu);
    dis.hDC = dc;
    dis.rcItem = rc;
    dis.itemData = c->data;
    SendMessageW(c->owner, WM_DRAWITEM, 0, reinterpret_cast<LPARAM>(&dis));
}

std::shared_ptr<Icon> IconFromOwner(HWND owner, HMENU menu, UINT id, ULONG_PTR data) {
    MEASUREITEMSTRUCT mis{};
    mis.CtlType = ODT_MENU;
    mis.itemID = id;
    mis.itemData = data;
    SendMessageW(owner, WM_MEASUREITEM, 0, reinterpret_cast<LPARAM>(&mis));
    int w = static_cast<int>(mis.itemWidth), h = static_cast<int>(mis.itemHeight);
    if (w <= 0 || h <= 0) w = h = GetSystemMetrics(SM_CXSMICON);
    OwnerDrawCtx ctx{owner, menu, id, data};
    return CaptureMatted(w, h, OwnerDrawThunk, &ctx);
}

std::shared_ptr<Icon> IconFromBitmap(HBITMAP bmp) {
    BITMAP info{};
    if (!GetObjectW(bmp, sizeof(info), &info) || info.bmWidth <= 0 || info.bmHeight == 0) return nullptr;
    int w = info.bmWidth, h = std::abs(info.bmHeight);
    if (w > 256 || h > 256) return nullptr;
    auto icon = std::make_shared<Icon>();
    icon->w = w;
    icon->h = h;
    icon->pixels.resize(w * h);
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    HDC dc = GetDC(nullptr);
    int lines = GetDIBits(dc, bmp, 0, h, icon->pixels.data(), &bi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    if (lines != h) return nullptr;
    bool hasAlpha = info.bmBitsPixel == 32 &&
        std::any_of(icon->pixels.begin(), icon->pixels.end(), [](UINT32 p) { return (p >> 24) != 0; });
    if (!hasAlpha) {
        for (UINT32& p : icon->pixels) p |= 0xFF000000;
    } else {
        // Shell menu bitmaps are premultiplied (PARGB); keep color <= alpha.
        for (UINT32& p : icon->pixels) {
            UINT32 a = p >> 24;
            UINT32 r = std::min((p >> 16) & 0xFF, a), g = std::min((p >> 8) & 0xFF, a), b = std::min(p & 0xFF, a);
            p = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }
    return icon;
}

// lv.3: app icons for the Abrir section and the assistants.
void IconDrawThunk(HDC dc, RECT rc, void* p) {
    DrawIconEx(dc, rc.left, rc.top, static_cast<HICON>(p), rc.right - rc.left, rc.bottom - rc.top, 0, nullptr,
               DI_NORMAL);
}

std::shared_ptr<Icon> IconFromHicon(HICON hicon, int px) {
    if (!hicon) return nullptr;
    auto icon = CaptureMatted(px, px, IconDrawThunk, hicon);
    DestroyIcon(hicon);
    return icon;
}

// An app's own icon, from its .exe.
std::shared_ptr<Icon> IconOfExe(const std::wstring& exe, int px) {
    HICON hicon = nullptr;
    if (exe.empty() || SHDefExtractIconW(exe.c_str(), 0, 0, &hicon, nullptr, MAKELONG(px, px)) != S_OK) return nullptr;
    return IconFromHicon(hicon, px);
}

// The icon Explorer shows for a file or folder.
std::shared_ptr<Icon> IconOfItem(const std::wstring& path, int px) {
    if (path.empty()) return nullptr;
    SHFILEINFOW info{};
    HICON hicon = nullptr;
    if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info), SHGFI_ICONLOCATION) && info.szDisplayName[0] &&
        info.szDisplayName[0] != L'*' &&
        SHDefExtractIconW(info.szDisplayName, info.iIcon, 0, &hicon, nullptr, MAKELONG(px, px)) == S_OK) {
        return IconFromHicon(hicon, px);
    }
    info = {};
    if (SHGetFileInfoW(path.c_str(), 0, &info, sizeof(info), SHGFI_ICON | (px <= 24 ? SHGFI_SMALLICON : 0))) {
        return IconFromHicon(info.hIcon, px);
    }
    return nullptr;
}

[[clang::no_destroy]] std::vector<std::pair<std::wstring, std::shared_ptr<Icon>>> g_iconCache;

void ClearIconCache() { g_iconCache.clear(); }

std::shared_ptr<Icon> CachedExeIcon(const std::wstring& exe, int px) {
    if (exe.empty()) return nullptr;
    std::wstring key = exe + L"|" + std::to_wstring(px);
    for (auto& [k, icon] : g_iconCache) {
        if (k == key) return icon;
    }
    auto icon = IconOfExe(exe, px);
    if (g_iconCache.size() > 48) g_iconCache.clear();
    g_iconCache.push_back({key, icon});
    return icon;
}

std::wstring Lower(std::wstring v) {
    for (wchar_t& c : v) c = static_cast<wchar_t>(towlower(c));
    return v;
}

bool FileExists(const std::wstring& path) {
    DWORD a = path.empty() ? INVALID_FILE_ATTRIBUTES : GetFileAttributesW(path.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring Expand(const wchar_t* place) {
    wchar_t path[MAX_PATH];
    DWORD n = ExpandEnvironmentStringsW(place, path, ARRAYSIZE(path));
    return n && n <= ARRAYSIZE(path) ? std::wstring(path) : std::wstring();
}

// The program Windows runs for a file type's verb (nullptr: the default).
std::wstring AssocExe(const std::wstring& ext, const wchar_t* verb) {
    if (ext.empty()) return {};
    wchar_t buffer[MAX_PATH * 2];
    DWORD n = ARRAYSIZE(buffer);
    if (FAILED(AssocQueryStringW(ASSOCF_NOTRUNCATE | ASSOCF_INIT_IGNOREUNKNOWN, ASSOCSTR_EXECUTABLE, ext.c_str(), verb,
                                 buffer, &n))) {
        return {};
    }
    std::wstring exe = buffer;
    std::wstring name = Lower(PathFindFileNameW(exe.c_str()));
    // Hosts and the "choose an app" dialog have no icon of the app itself.
    if (name == L"openwith.exe" || name == L"rundll32.exe" || name == L"dllhost.exe" || !FileExists(exe)) return {};
    return exe;
}

// The .exe inside an installed Store app (Windows Terminal...).
std::wstring PackageExe(const wchar_t* family, const wchar_t* exe) {
    UINT32 count = 0, length = 0;
    if (GetPackagesByPackageFamily(family, &count, nullptr, &length, nullptr) != ERROR_INSUFFICIENT_BUFFER || !count) {
        return {};
    }
    std::vector<PWSTR> names(count);
    std::vector<wchar_t> buffer(length);
    if (GetPackagesByPackageFamily(family, &count, names.data(), &length, buffer.data()) != ERROR_SUCCESS || !count) {
        return {};
    }
    wchar_t path[MAX_PATH];
    UINT32 pathLength = ARRAYSIZE(path);
    if (GetPackagePathByFullName(names[0], &pathLength, path) != ERROR_SUCCESS) return {};
    std::wstring full = std::wstring(path) + L"\\" + exe;
    return FileExists(full) ? full : std::wstring();
}

wchar_t GlyphFor(const std::wstring& k) {
    struct G { const wchar_t* text; wchar_t glyph; };
    static const G table[] = {
        {L"abrir", 0xE8E5}, {L"open", 0xE8E5},
        {L"abrir em nova guia", 0xE8A7}, {L"open in new tab", 0xE8A7},
        {L"abrir em nova janela", 0xE8A7}, {L"open in new window", 0xE8A7},
        {L"abrir com", 0xE7AC}, {L"open with", 0xE7AC},
        {L"fixar no acesso rápido", 0xE718}, {L"pin to quick access", 0xE718},
        {L"desafixar do acesso rápido", 0xE77A}, {L"unpin from quick access", 0xE77A},
        {L"fixar em iniciar", 0xE718}, {L"pin to start", 0xE718},
        {L"desafixar de iniciar", 0xE77A}, {L"unpin from start", 0xE77A},
        {L"fixar na barra de tarefas", 0xE718}, {L"pin to taskbar", 0xE718},
        {L"propriedades", 0xE946}, {L"properties", 0xE946},
        {L"atualizar", 0xE72C}, {L"refresh", 0xE72C},
        {L"exibir", 0xE890}, {L"view", 0xE890},
        {L"classificar por", 0xE8CB}, {L"sort by", 0xE8CB},
        {L"agrupar por", 0xF168}, {L"group by", 0xF168},
        {L"novo", 0xE710}, {L"new", 0xE710},
        {L"personalizar", 0xE771}, {L"personalize", 0xE771},
        {L"configurações de vídeo", 0xE7F4}, {L"display settings", 0xE7F4},
        {L"abrir no terminal", 0xE756}, {L"open in terminal", 0xE756},
        {L"enviar para", 0xE724}, {L"send to", 0xE724},
        {L"criar atalho", 0xE71B}, {L"create shortcut", 0xE71B},
        {L"copiar como caminho", 0xE8C8}, {L"copy as path", 0xE8C8},
        {L"imprimir", 0xE749}, {L"print", 0xE749},
        {L"restaurar versões anteriores", 0xE81C}, {L"restore previous versions", 0xE81C},
        {L"executar como administrador", 0xE7EF}, {L"run as administrator", 0xE7EF},
        {L"abrir local do arquivo", 0xE838}, {L"open file location", 0xE838},
        {L"esvaziar lixeira", 0xE74D}, {L"empty recycle bin", 0xE74D},
        {L"desfazer", 0xE7A7}, {L"undo", 0xE7A7}, {L"refazer", 0xE7A6}, {L"redo", 0xE7A6},
        {L"editar", 0xE70F}, {L"edit", 0xE70F},
        {L"girar para a direita", 0xE7AD}, {L"rotate right", 0xE7AD},
        {L"girar para a esquerda", 0xE7AD}, {L"rotate left", 0xE7AD},
        {L"extrair tudo", 0xE8B7}, {L"extract all", 0xE8B7},
        {L"colar atalho", 0xE71B}, {L"paste shortcut", 0xE71B},
        {L"configurações da barra de tarefas", 0xE713}, {L"taskbar settings", 0xE713},
        {L"gerenciador de tarefas", 0xE9D9}, {L"task manager", 0xE9D9},
        {L"recortar", 0xE8C6}, {L"cut", 0xE8C6}, {L"copiar", 0xE8C8}, {L"copy", 0xE8C8},
        {L"colar", 0xE77F}, {L"paste", 0xE77F}, {L"renomear", 0xE8AC}, {L"rename", 0xE8AC},
        {L"compartilhar", 0xE72D}, {L"share", 0xE72D}, {L"excluir", 0xE74D}, {L"delete", 0xE74D},
    };
    for (const G& g : table) if (k == g.text) return g.glyph;
    // "Desfazer Novo", "Desfazer Excluir"... (Windows names the action).
    if (k.rfind(L"desfazer", 0) == 0 || k.rfind(L"undo", 0) == 0) return 0xE7A7;
    if (k.rfind(L"refazer", 0) == 0 || k.rfind(L"redo", 0) == 0) return 0xE7A6;
    return 0;
}

std::vector<Entry> ReadMenu(HMENU menu, HWND owner) {
    std::vector<Entry> entries;
    int count = GetMenuItemCount(menu);
    for (int i = 0; i < count; i++) {
        wchar_t buffer[512] = {};
        MENUITEMINFOW mii{sizeof(mii)};
        mii.fMask = MIIM_FTYPE | MIIM_STATE | MIIM_ID | MIIM_SUBMENU | MIIM_DATA | MIIM_BITMAP |
                    MIIM_STRING | MIIM_CHECKMARKS;
        mii.dwTypeData = buffer;
        mii.cch = ARRAYSIZE(buffer) - 1;
        if (!GetMenuItemInfoW(menu, i, TRUE, &mii)) continue;
        Entry e;
        e.hmenu = menu;
        e.index = i;
        e.id = mii.wID;
        if (mii.fType & MFT_SEPARATOR) {
            e.kind = Entry::Separator;
            entries.push_back(std::move(e));
            continue;
        }
        e.sub = mii.hSubMenu;
        e.kind = e.sub ? Entry::Submenu : Entry::Command;
        e.disabled = (mii.fState & (MFS_DISABLED | MFS_GRAYED)) != 0;
        e.checked = (mii.fState & MFS_CHECKED) != 0;
        e.radio = (mii.fType & MFT_RADIOCHECK) != 0;
        e.isDefault = (mii.fState & MFS_DEFAULT) != 0;
        SplitLabel(buffer, e.text, e.shortcut);
        e.key = Normalize(e.text);
        if (mii.hbmpItem == HBMMENU_CALLBACK) {
            e.icon = IconFromOwner(owner, menu, mii.wID, mii.dwItemData);
        } else if (reinterpret_cast<ULONG_PTR>(mii.hbmpItem) > 11) {
            e.icon = IconFromBitmap(mii.hbmpItem);
        } else if (mii.hbmpUnchecked && !e.checked) {
            e.icon = IconFromBitmap(mii.hbmpUnchecked);
        }
        if ((mii.fType & MFT_OWNERDRAW) && e.text.empty()) {
            // A fully owner-drawn item: keep its picture as the label.
            e.icon = IconFromOwner(owner, menu, mii.wID, mii.dwItemData);
            if (!e.icon) continue;
        }
        if (!e.icon) e.glyph = GlyphFor(e.key);
        if (e.text.empty() && !e.icon) continue;
        entries.push_back(std::move(e));
    }
    return entries;
}

void TidySeparators(std::vector<Entry>& v) {
    std::vector<Entry> out;
    for (Entry& e : v) {
        if (e.kind == Entry::Separator && (out.empty() || out.back().kind == Entry::Separator)) continue;
        out.push_back(std::move(e));
    }
    while (!out.empty() && out.back().kind == Entry::Separator) out.pop_back();
    v = std::move(out);
}

////////////////////////////////////////////////////////////////////////////////
// Organization of the shell's file and folder menus.

bool InList(const std::wstring& k, std::initializer_list<const wchar_t*> list) {
    for (const wchar_t* s : list) if (k == s) return true;
    return false;
}

int RowButtonOrder(const std::wstring& k) {
    if (InList(k, {L"recortar", L"cut"})) return 0;
    if (InList(k, {L"copiar", L"copy"})) return 1;
    if (InList(k, {L"colar", L"paste"})) return 2;
    if (InList(k, {L"renomear", L"rename"})) return 3;
    if (InList(k, {L"compartilhar", L"share"})) return 4;
    if (InList(k, {L"excluir", L"delete"})) return 5;
    return -1;
}

bool IsRare(const std::wstring& k) {
    return InList(k, {L"enviar para", L"send to", L"criar atalho", L"create shortcut",
                      L"conceder acesso a", L"give access to", L"incluir na biblioteca",
                      L"include in library", L"restaurar versões anteriores",
                      L"restore previous versions", L"copiar como caminho", L"copy as path",
                      L"imprimir", L"print", L"girar para a direita", L"girar para a esquerda",
                      L"rotate right", L"rotate left",
                      L"definir como plano de fundo da área de trabalho",
                      L"set as desktop background", L"mapear unidade de rede",
                      L"map network drive", L"desconectar unidade de rede",
                      L"disconnect network drive", L"formatar", L"format", L"ejetar", L"eject",
                      L"transmitir para dispositivo", L"cast to device",
                      L"solucionar problemas de compatibilidade", L"troubleshoot compatibility",
                      L"personalizar esta pasta", L"customize this folder"});
}

bool IsWindowsKeep(const std::wstring& k) {
    return InList(k, {L"abrir", L"open", L"abrir em nova guia", L"open in new tab",
                      L"abrir em nova janela", L"open in new window", L"abrir com", L"open with",
                      L"fixar no acesso rápido", L"pin to quick access",
                      L"desafixar do acesso rápido", L"unpin from quick access",
                      L"fixar em iniciar", L"pin to start", L"desafixar de iniciar",
                      L"unpin from start", L"fixar na barra de tarefas", L"pin to taskbar",
                      L"editar", L"edit", L"executar como administrador", L"run as administrator",
                      L"abrir local do arquivo", L"open file location", L"instalar", L"install",
                      L"extrair tudo", L"extract all", L"montar", L"mount", L"exibir", L"view",
                      L"classificar por", L"sort by", L"agrupar por", L"group by", L"atualizar",
                      L"refresh", L"desfazer", L"undo", L"refazer", L"redo", L"colar atalho",
                      L"paste shortcut", L"novo", L"new", L"configurações de vídeo",
                      L"display settings", L"personalizar", L"personalize", L"propriedades",
                      L"properties", L"abrir no terminal", L"open in terminal",
                      L"esvaziar lixeira", L"empty recycle bin", L"restaurar", L"restore",
                      L"visualizar", L"preview", L"reproduzir", L"play"});
}

bool StaysOnTop(const Entry& e) {
    const std::wstring& k = e.key;
    return (k.find(L"code") != std::wstring::npos && k.find(L"visual studio") == std::wstring::npos &&
            (k.find(L"abrir com") == 0 || k.find(L"open with") == 0)) ||
           k.find(L"claude code") != std::wstring::npos;
}

// lv.3: what the menu was opened on.
struct Selection {
    bool known = false;        // Read from the view (a tree: always folders).
    bool onlyFolders = false;  // Folders and drives only (a .zip is a file).
    std::vector<std::wstring> files;  // File-system files, for Claude and Gemini.
    std::wstring first;        // The first item's path.
    bool firstIsFolder = false;
    std::wstring title;        // The item's name, or "3 itens".
    std::vector<std::wstring> paths;  // Every file-system item (files and folders).
};

bool IsItemMenu(const std::vector<Entry>& entries) {
    for (const Entry& e : entries) {
        if (InList(e.key, {L"recortar", L"cut", L"copiar", L"copy", L"excluir", L"delete", L"renomear", L"rename"})) {
            return true;
        }
    }
    return false;
}

// Items Windows or a program adds that don't belong: Copilot, PowerToys'
// Novo+, and VLC's "play this folder" items on folders.
bool HiddenEntry(const Entry& e, const Selection& sel) {
    const std::wstring& k = e.key;
    if (k.find(L"copilot") != std::wstring::npos) return true;
    if (InList(k, {L"novo+", L"nova+", L"new+"})) return true;
    if (sel.onlyFolders && k.find(L"vlc") != std::wstring::npos) return true;
    return false;
}

// The Abrir section, in this order; -1: not part of it.
int OpenRank(const Entry& e) {
    if (e.kind == Entry::Separator) return -1;
    const std::wstring& k = e.key;
    auto starts = [&](const wchar_t* prefix) { return k.rfind(prefix, 0) == 0; };
    if (InList(k, {L"abrir", L"open"})) return 0;
    if (starts(L"abrir em nova guia") || starts(L"open in new tab")) return 1;
    if (starts(L"abrir em nova janela") || starts(L"open in new window")) return 2;
    if (InList(k, {L"abrir com", L"open with"})) return 3;
    if (StaysOnTop(e) || starts(L"abrir com ") || starts(L"open with ")) return 4;
    if (InList(k, {L"editar", L"edit"}) || starts(L"editar com") || starts(L"editar no") || starts(L"editar em") ||
        starts(L"edit with") || starts(L"edit in")) {
        return 5;
    }
    if (InList(k, {L"abrir no terminal", L"open in terminal"})) return 6;
    if (InList(k, {L"abrir local do arquivo", L"open file location", L"abrir local da pasta",
                   L"open folder location"})) {
        return 7;
    }
    return -1;
}

// lv.5: verbs that programs add in the registry (Abrir com Code, Git...) carry
// an Icon value; an item Windows shows without a picture gets it from there.
struct VerbIcon {
    std::wstring key;   // Normalize()d text.
    std::wstring file;  // Icon file.
    int index = 0;
};

std::wstring VerbText(HKEY verb, const std::wstring& name) {
    wchar_t buffer[512];
    DWORD size = sizeof(buffer);
    std::wstring text;
    if (RegGetValueW(verb, nullptr, L"MUIVerb", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, buffer, &size) ==
            ERROR_SUCCESS ||
        (size = sizeof(buffer),
         RegGetValueW(verb, nullptr, nullptr, RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, buffer, &size) ==
             ERROR_SUCCESS)) {
        text = buffer;
    }
    if (!text.empty() && text[0] == L'@') {
        wchar_t resolved[512];
        text = SUCCEEDED(SHLoadIndirectString(text.c_str(), resolved, ARRAYSIZE(resolved), nullptr)) ? resolved : L"";
    }
    return text.empty() ? name : text;
}

void ReadVerbIcons(const std::wstring& path, std::vector<VerbIcon>& out) {
    HKEY shell;
    if (RegOpenKeyExW(HKEY_CLASSES_ROOT, path.c_str(), 0, KEY_READ, &shell) != ERROR_SUCCESS) return;
    wchar_t name[256];
    for (DWORD i = 0;; i++) {
        DWORD length = ARRAYSIZE(name);
        if (RegEnumKeyExW(shell, i, name, &length, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
        HKEY verb;
        if (RegOpenKeyExW(shell, name, 0, KEY_READ, &verb) != ERROR_SUCCESS) continue;
        wchar_t raw[MAX_PATH * 2], icon[MAX_PATH * 2];
        DWORD size = sizeof(raw);
        if (RegGetValueW(verb, nullptr, L"Icon", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND, nullptr, raw,
                         &size) == ERROR_SUCCESS &&
            ExpandEnvironmentStringsW(raw, icon, ARRAYSIZE(icon))) {
            VerbIcon v;
            v.key = Normalize(VerbText(verb, name));
            std::wstring file = icon;
            size_t comma = file.rfind(L',');
            if (comma != std::wstring::npos && comma + 1 < file.size() &&
                (iswdigit(file[comma + 1]) || file[comma + 1] == L'-')) {
                v.index = _wtoi(file.c_str() + comma + 1);
                file.resize(comma);
            }
            while (!file.empty() && (file.back() == L'"' || iswspace(file.back()))) file.pop_back();
            while (!file.empty() && (file.front() == L'"' || iswspace(file.front()))) file.erase(file.begin());
            v.file = file;
            if (!v.key.empty() && !v.file.empty()) out.push_back(std::move(v));
        }
        RegCloseKey(verb);
    }
    RegCloseKey(shell);
}

void DecorateVerbs(std::vector<Entry>& entries, const Selection& sel, int px) {
    std::vector<VerbIcon> verbs;
    for (const wchar_t* key : {L"*\\shell", L"AllFilesystemObjects\\shell", L"Directory\\shell",
                               L"Directory\\Background\\shell", L"Folder\\shell", L"Drive\\shell",
                               L"DesktopBackground\\shell"}) {
        ReadVerbIcons(key, verbs);
    }
    if (!sel.first.empty() && !sel.firstIsFolder) {
        std::wstring ext = PathFindExtensionW(sel.first.c_str());
        if (!ext.empty()) {
            ReadVerbIcons(L"SystemFileAssociations\\" + ext + L"\\shell", verbs);
            wchar_t progid[256];
            DWORD size = sizeof(progid);
            if (RegGetValueW(HKEY_CLASSES_ROOT, ext.c_str(), nullptr, RRF_RT_REG_SZ, nullptr, progid, &size) ==
                ERROR_SUCCESS) {
                ReadVerbIcons(std::wstring(progid) + L"\\shell", verbs);
            }
        }
    }
    for (Entry& e : entries) {
        if (e.icon || e.kind == Entry::Separator || e.key.empty()) continue;
        for (const VerbIcon& v : verbs) {
            if (v.key != e.key) continue;
            std::wstring cacheKey = v.file + L"," + std::to_wstring(v.index);
            std::shared_ptr<Icon> icon;
            bool cached = false;
            for (auto& [k, c] : g_iconCache) {
                if (k == cacheKey + L"|" + std::to_wstring(px)) {
                    icon = c;
                    cached = true;
                }
            }
            if (!cached) {
                HICON hicon = nullptr;
                if (SHDefExtractIconW(v.file.c_str(), v.index, 0, &hicon, nullptr, MAKELONG(px, px)) == S_OK) {
                    icon = IconFromHicon(hicon, px);
                }
                if (g_iconCache.size() > 48) g_iconCache.clear();
                g_iconCache.push_back({cacheKey + L"|" + std::to_wstring(px), icon});
            }
            if (icon) {
                e.icon = icon;
                e.glyph = 0;
            }
            break;
        }
    }
}

// lv.6: items a program adds through its own handler (Abrir com Code,
// Analisar com TreeSize, NVIDIA...) carry no icon anywhere Windows exposes;
// the app is recognized by its Start menu shortcut, whose icon is used.
struct AppShortcut {
    std::wstring name;  // Lowercase shortcut name, without .lnk.
    std::wstring path;
};
[[clang::no_destroy]] std::vector<AppShortcut> g_shortcuts;
ULONGLONG g_shortcutsAt = 0;

void ScanShortcuts(const std::wstring& dir, int depth) {
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((dir + L"\\*").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE) return;
    do {
        std::wstring name = data.cFileName;
        if (name == L"." || name == L"..") continue;
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (depth < 2) ScanShortcuts(dir + L"\\" + name, depth + 1);
            continue;
        }
        std::wstring lower = Lower(name);
        if (lower.size() <= 4 || lower.compare(lower.size() - 4, 4, L".lnk") != 0) continue;
        lower.resize(lower.size() - 4);
        if (lower.find(L"uninstall") != std::wstring::npos || lower.find(L"desinstalar") != std::wstring::npos ||
            lower.find(L"ajuda") != std::wstring::npos || lower.find(L"help") != std::wstring::npos ||
            lower.find(L"administrator") != std::wstring::npos || lower.find(L"readme") != std::wstring::npos) {
            continue;
        }
        g_shortcuts.push_back({lower, dir + L"\\" + name});
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

const AppShortcut* ShortcutNamed(const std::wstring& name) {
    for (const AppShortcut& a : g_shortcuts) {
        if (a.name == name) return &a;
    }
    return nullptr;
}

const AppShortcut* ShortcutFor(const std::wstring& key) {
    if (g_shortcuts.empty() || GetTickCount64() - g_shortcutsAt > 10 * 60 * 1000) {
        g_shortcuts.clear();
        g_shortcutsAt = GetTickCount64();
        ScanShortcuts(Expand(L"%ProgramData%\\Microsoft\\Windows\\Start Menu\\Programs"), 0);
        ScanShortcuts(Expand(L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs"), 0);
    }
    // Items whose text doesn't name the app's shortcut.
    struct Alias { const wchar_t* text; const wchar_t* shortcut; };
    static const Alias aliases[] = {
        {L"abrir com code", L"visual studio code"}, {L"open with code", L"visual studio code"},
        {L"file locksmith", L"powertoys (preview)"}, {L"file locksmith", L"powertoys"},
        {L"powerrename", L"powertoys (preview)"}, {L"powerrename", L"powertoys"},
        {L"nvidia", L"nvidia app"},
    };
    for (const Alias& a : aliases) {
        if (key.find(a.text) != std::wstring::npos) {
            if (const AppShortcut* found = ShortcutNamed(a.shortcut)) return found;
        }
    }
    const AppShortcut* best = nullptr;
    for (const AppShortcut& a : g_shortcuts) {
        if (a.name.size() >= 5 && key.find(a.name) != std::wstring::npos && (!best || a.name.size() > best->name.size())) {
            best = &a;
        }
    }
    return best;
}

// The icon of the app a shortcut opens (its own icon setting, or its
// target's), never the shortcut's picture with the arrow overlay.
constexpr GUID kClsidShellLink = {0x00021401, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIidShellLinkW = {0x000214F9, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIidPersistFile = {0x0000010B, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

std::shared_ptr<Icon> IconOfShortcutTarget(const std::wstring& lnk, int px) {
    ComPtr<IShellLinkW> link;
    ComPtr<IPersistFile> file;
    if (FAILED(CoCreateInstance(kClsidShellLink, nullptr, CLSCTX_INPROC_SERVER, kIidShellLinkW,
                                reinterpret_cast<void**>(link.GetAddressOf()))) ||
        FAILED(link->QueryInterface(kIidPersistFile, reinterpret_cast<void**>(file.GetAddressOf()))) ||
        FAILED(file->Load(lnk.c_str(), STGM_READ))) {
        return nullptr;
    }
    wchar_t raw[MAX_PATH * 2] = {}, path[MAX_PATH * 2] = {};
    int index = 0;
    if (SUCCEEDED(link->GetIconLocation(raw, ARRAYSIZE(raw), &index)) && raw[0] &&
        ExpandEnvironmentStringsW(raw, path, ARRAYSIZE(path))) {
        HICON hicon = nullptr;
        if (SHDefExtractIconW(path, index, 0, &hicon, nullptr, MAKELONG(px, px)) == S_OK) {
            return IconFromHicon(hicon, px);
        }
    }
    raw[0] = 0;
    if (SUCCEEDED(link->GetPath(raw, ARRAYSIZE(raw), nullptr, 0)) && raw[0] &&
        ExpandEnvironmentStringsW(raw, path, ARRAYSIZE(path))) {
        std::wstring target = path;
        std::wstring ext = Lower(PathFindExtensionW(target.c_str()));
        if (ext == L".exe") return IconOfExe(target, px);
        return IconOfItem(target, px);
    }
    return nullptr;
}

void DecorateApps(std::vector<Entry>& entries, int px) {
    for (Entry& e : entries) {
        if (e.kind == Entry::Group) {
            DecorateApps(e.children, px);
            continue;
        }
        if (e.icon || e.kind == Entry::Separator || e.key.empty()) continue;
        const AppShortcut* app = ShortcutFor(e.key);
        if (!app) continue;
        std::wstring cacheKey = L"lnk:" + app->path + L"|" + std::to_wstring(px);
        std::shared_ptr<Icon> icon;
        bool cached = false;
        for (auto& [k, c] : g_iconCache) {
            if (k == cacheKey) {
                icon = c;
                cached = true;
            }
        }
        if (!cached) {
            icon = IconOfShortcutTarget(app->path, px);
            if (g_iconCache.size() > 48) g_iconCache.clear();
            g_iconCache.push_back({cacheKey, icon});
        }
        if (icon) {
            e.icon = icon;
            e.glyph = 0;
        }
    }
}

// Each Abrir item gets the icon of the app it opens.
void DecorateOpen(std::vector<Entry>& entries, const Selection& sel, int px) {
    const std::wstring explorer = Expand(L"%WINDIR%\\explorer.exe");
    const bool file = !sel.first.empty() && !sel.firstIsFolder;
    const std::wstring ext = file ? std::wstring(PathFindExtensionW(sel.first.c_str())) : std::wstring();
    for (Entry& e : entries) {
        if (e.icon || e.kind == Entry::Separator) continue;
        std::shared_ptr<Icon> icon;
        switch (OpenRank(e)) {
            case 0:
                if (sel.firstIsFolder) {
                    icon = CachedExeIcon(explorer, px);
                } else if (file) {
                    std::wstring exe = AssocExe(ext, nullptr);
                    icon = !exe.empty() ? CachedExeIcon(exe, px) : nullptr;
                    if (!icon) icon = IconOfItem(sel.first, px);
                }
                break;
            case 1:
            case 2:
            case 7:
                icon = CachedExeIcon(explorer, px);
                break;
            case 5: {
                std::wstring exe = file ? AssocExe(ext, L"edit") : std::wstring();
                if (exe.empty() && (e.key.find(L"bloco de notas") != std::wstring::npos ||
                                    e.key.find(L"notepad") != std::wstring::npos || e.key == L"editar" ||
                                    e.key == L"edit")) {
                    exe = Expand(L"%WINDIR%\\notepad.exe");
                }
                if (exe.empty() && e.key.find(L"paint") != std::wstring::npos) {
                    exe = Expand(L"%WINDIR%\\system32\\mspaint.exe");
                }
                icon = CachedExeIcon(exe, px);
                break;
            }
            case 6:
                icon = CachedExeIcon(PackageExe(L"Microsoft.WindowsTerminal_8wekyb3d8bbwe", L"WindowsTerminal.exe"), px);
                if (!icon) {
                    icon = CachedExeIcon(PackageExe(L"Microsoft.WindowsTerminalPreview_8wekyb3d8bbwe",
                                                    L"WindowsTerminal.exe"), px);
                }
                break;
        }
        if (icon) {
            e.icon = std::move(icon);
            e.glyph = 0;
        }
    }
}

Entry SeparatorEntry() {
    Entry sep;
    sep.kind = Entry::Separator;
    return sep;
}

void Organize(std::vector<Entry>& entries, std::vector<RowButton>& row, std::vector<Entry> asks) {
    if (g_settings.iconRow) {
        std::vector<std::pair<int, RowButton>> found;
        for (const Entry& e : entries) {
            int order = e.kind == Entry::Command ? RowButtonOrder(e.key) : -1;
            if (order >= 0 && e.glyph) found.push_back({order, {e.id, e.hmenu, e.index, e.glyph, e.disabled}});
        }
        if (found.size() >= 2) {
            std::sort(found.begin(), found.end(), [](auto& a, auto& b) { return a.first < b.first; });
            for (auto& f : found) row.push_back(f.second);
            entries.erase(std::remove_if(entries.begin(), entries.end(),
                                         [](const Entry& e) {
                                             return e.kind == Entry::Command && RowButtonOrder(e.key) >= 0 && e.glyph;
                                         }),
                          entries.end());
        }
    }
    // lv.3: the Abrir section goes first, between two lines, then Claude and
    // Gemini; the programs are grouped among the rest.
    std::vector<std::pair<int, Entry>> open;
    {
        std::vector<Entry> rest;
        for (Entry& e : entries) {
            int rank = OpenRank(e);
            if (rank >= 0) open.push_back({rank, std::move(e)});
            else rest.push_back(std::move(e));
        }
        std::stable_sort(open.begin(), open.end(), [](auto& a, auto& b) { return a.first < b.first; });
        entries = std::move(rest);
    }
    if (g_settings.groupPrograms) {
        bool pt = IsPortuguese();
        Entry programs, more;
        programs.kind = more.kind = Entry::Group;
        programs.text = pt ? L"Programas" : L"Programs";
        programs.glyph = 0xE71D;
        more.text = pt ? L"Mais opções" : L"More options";
        more.glyph = 0xE712;
        int programsAt = -1;
        std::vector<Entry> kept;
        for (Entry& e : entries) {
            if (e.kind == Entry::Separator || StaysOnTop(e) || IsWindowsKeep(e.key)) {
                kept.push_back(std::move(e));
            } else if (IsRare(e.key)) {
                if (programsAt < 0) programsAt = static_cast<int>(kept.size());
                more.children.push_back(std::move(e));
            } else if (e.icon || e.kind == Entry::Submenu) {
                if (programsAt < 0) programsAt = static_cast<int>(kept.size());
                programs.children.push_back(std::move(e));
            } else {
                kept.push_back(std::move(e));
            }
        }
        if (programs.children.size() == 1) {
            kept.insert(kept.begin() + programsAt, std::move(programs.children[0]));
            programs.children.clear();
        }
        if (programsAt >= 0) {
            std::vector<Entry> groups;
            if (!programs.children.empty()) groups.push_back(std::move(programs));
            if (!more.children.empty()) groups.push_back(std::move(more));
            if (!groups.empty()) {
                Entry sep;
                sep.kind = Entry::Separator;
                groups.insert(groups.begin(), sep);
                groups.push_back(sep);
                kept.insert(kept.begin() + std::min<size_t>(programsAt, kept.size()),
                            std::make_move_iterator(groups.begin()), std::make_move_iterator(groups.end()));
            }
        }
        entries = std::move(kept);
    }
    TidySeparators(entries);
    std::vector<Entry> head;
    for (auto& o : open) head.push_back(std::move(o.second));
    if (!head.empty() && !asks.empty()) head.push_back(SeparatorEntry());
    for (Entry& e : asks) head.push_back(std::move(e));
    if (!head.empty()) {
        head.push_back(SeparatorEntry());
        entries.insert(entries.begin(), std::make_move_iterator(head.begin()), std::make_move_iterator(head.end()));
    }
    TidySeparators(entries);
}

////////////////////////////////////////////////////////////////////////////////
// Live glass. Windows Graphics Capture records the monitor on our own D3D
// device; each new frame is copied into one texture on the capture thread
// (under D2D's multithread lock) and the menus blur their part of it with D2D.
// The menu windows are excluded from the capture, so they never blur
// themselves. The capture keeps running a few seconds after a menu closes, so
// the next menu has glass from its first frame.

std::mutex g_capLife;  // Start/stop versus each other and versus rendering.

void ClearIconCache();

// The piece's EnsureGfx, plus the menu's icon bitmaps: they belong to a lost device too.
bool CmEnsureGfx() {
    if (g_gfx.ok && g_gfx.d3d && g_gfx.d3d->GetDeviceRemovedReason() != S_OK) {
        {
            std::lock_guard life(g_capLife);
            StopCapture();
        }
        ClearIconCache();
    }
    return EnsureGfx();
}

void CmStopCapture() {
    std::lock_guard life(g_capLife);
    StopCapture();
}

// Stops the capture a few seconds after the last menu, on its own thread (a
// window timer could outlive the mod).
std::mutex g_stopMutex;
std::condition_variable g_stopCv;
std::chrono::steady_clock::time_point g_stopAt{};
bool g_stopArmed = false, g_stopQuit = false;
[[clang::no_destroy]] std::optional<std::thread> g_stopThread;
std::atomic<bool> g_menuOpen{false};

void StopperMain() {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    std::unique_lock lock(g_stopMutex);
    while (!g_stopQuit) {
        if (!g_stopArmed) {
            g_stopCv.wait(lock);
            continue;
        }
        if (g_stopCv.wait_until(lock, g_stopAt) == std::cv_status::timeout && g_stopArmed &&
            std::chrono::steady_clock::now() >= g_stopAt) {
            g_stopArmed = false;
            lock.unlock();
            {
                std::lock_guard life(g_capLife);
                if (!g_menuOpen) StopCapture();
            }
            lock.lock();
        }
    }
    lock.unlock();
    winrt::uninit_apartment();
}

void ArmStop() {
    std::lock_guard lock(g_stopMutex);
    g_stopAt = std::chrono::steady_clock::now() + std::chrono::seconds(4);
    g_stopArmed = true;
    if (!g_stopThread) {
        try {
            g_stopThread.emplace(StopperMain);
        } catch (...) {
        }
    }
    g_stopCv.notify_all();
}

void CancelStop() {
    std::lock_guard lock(g_stopMutex);
    g_stopArmed = false;
}

bool CmStartCapture(HMONITOR monitor) {
    if (!g_settings.glass) return false;
    CancelStop();
    std::lock_guard life(g_capLife);
    const bool on = StartCapture(monitor);
    Wh_Log(L"Glass: %s (borderless %d)", on ? L"on" : L"off", g_borderless.load());
    return on;
}

////////////////////////////////////////////////////////////////////////////////
// Popups: one window per open menu level. Its DirectComposition tree:
//   root (scale + opacity, the open and close motion)
//     back       live blur of the screen behind the card, own fade
//     chromeTop  shadow, graphite tint, grain and borders (one surface,
//     chromeCap  split so the card's bottom edge can move: the accordion)
//     rows       one visual per row over a shared surface (the cascade)

constexpr wchar_t kPopupClass[] = L"ContextMenuLvPopup";
constexpr UINT_PTR kCloseTimer = 1;
constexpr UINT_PTR kIntentTimer = 2;
// lv.19: the shell fills some verbs in after the menu is built (CMF_ASYNCVERBSTATE: "Esvaziar Lixeira" comes
// in disabled and is enabled once the bin was looked at). The states are read again for a few seconds.
constexpr UINT_PTR kStateTimer = 3;
constexpr UINT kStateEveryMs = 100, kStateTicks = 30;
constexpr double kOpenMs = 140.0, kSubOpenMs = 120.0, kCloseMs = 80.0, kFlashMs = 60.0, kGlassMs = 200.0;
constexpr double kRowMs = 120.0, kRowStaggerMs = 8.0, kRowStaggerCapMs = 80.0, kAccordionMs = 140.0;
constexpr UINT kQuickBase = 0x7F000000;

struct Slot {
    RECT rc;
    int entry;  // -1: the icon row.
};

// lv.27: what still runs this mod's code on Explorer's own threads (an open menu, one fading out, a new file's flight and
// rename, the terminal being started). The unload waits for it: a window or timer that outlives the DLL brings Explorer
// down (P-062).
std::atomic<int> g_inUse{0};
struct InUse {
    InUse() { ++g_inUse; }
    ~InUse() { --g_inUse; }
    InUse(const InUse&) = delete;
    InUse& operator=(const InUse&) = delete;
};

struct Popup {
    InUse use;
    HWND hwnd = nullptr;
    HMENU hmenu = nullptr;  // Null for our own groups.
    std::vector<Entry> entries;
    std::vector<RowButton> row;
    std::wstring title;      // lv.5: the item's name, left of the row buttons.
    RECT titleRect{};
    float s = 1.0f;
    int margin = 0;
    RECT card{};        // Window coordinates, as it is now.
    int maxBottom = 0;  // Card bottom with the accordion open.
    POINT origin{};     // Window position on screen.
    int w = 0, h = 0;
    std::vector<RECT> rects;     // Per entry, window coordinates.
    std::vector<RECT> rowRects;  // Per row button.
    std::vector<Slot> slots;
    int hover = -1;      // Entry index, or -2 - row button.
    int openChild = -1;  // Entry index whose submenu is open.
    int flash = -100;    // Item confirmed by a click.
    bool keyboard = false, expanded = false, submenu = false, glass = false, backShown = false;
    POINT anchor{};      // Scale center, window coordinates.
    int dx = 0, dy = 0;  // Slide at open.
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, chromeTop, chromeCap, rows;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx;
    ComPtr<IDCompositionScaleTransform> scale;
    ComPtr<IDCompositionRectangleClip> backClip, topClip, capClip;
    ComPtr<IDCompositionSurface> backSurface, chromeSurface, itemsSurface;
    std::vector<ComPtr<IDCompositionVisual2>> slotVisuals;
    ComPtr<ID2D1Bitmap1> blurTarget;
    ComPtr<IDWriteTextFormat> font, fontBold, fontRight, glyphs, glyphsSmall;

    RECT ScreenCard() const {
        return {origin.x + card.left, origin.y + card.top, origin.x + card.right, origin.y + card.bottom};
    }
    int CapHeight() const { return static_cast<int>(14 * s); }
};

std::mutex g_listsLock;  // The two lists of windows that end by themselves: each folder window has its own thread.
[[clang::no_destroy]] std::vector<std::unique_ptr<Popup>> g_closing;  // Fading out after the menu ended.

// Smoothstep (3t^2 - 2t^3): slow-fast-slow, no overshoot. The value holds at
// `from` during the delay.
ComPtr<IDCompositionAnimation> MenuEase(float from, float to, double ms, double delayMs = 0) {
    ComPtr<IDCompositionAnimation> a;
    if (FAILED(g_gfx.dcomp->CreateAnimation(&a))) return nullptr;
    double delay = delayMs / 1000.0;
    float d = static_cast<float>(ms / 1000.0);
    if (delay > 0) a->AddCubic(0.0, from, 0.0f, 0.0f, 0.0f);
    a->AddCubic(delay, from, 0.0f, 3.0f * (to - from) / (d * d), -2.0f * (to - from) / (d * d * d));
    a->End(delay + d, to);
    return a;
}

// The menu font size Windows uses (Settings > Accessibility > Text size
// included), at 100%.
float MenuFontPx() {
    NONCLIENTMETRICSW ncm{sizeof(ncm)};
    if (SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0, 96) && ncm.lfMenuFont.lfHeight) {
        return static_cast<float>(std::abs(ncm.lfMenuFont.lfHeight));
    }
    return 12.0f;
}

bool MakeFormats(Popup& p) {
    float size = MenuFontPx() * p.s;
    auto make = [&](const wchar_t* family, DWRITE_FONT_WEIGHT weight, float sz, ComPtr<IDWriteTextFormat>& out,
                    DWRITE_TEXT_ALIGNMENT align) {
        if (FAILED(g_gfx.dwrite->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                                  DWRITE_FONT_STRETCH_NORMAL, sz, L"", &out))) {
            return false;
        }
        out->SetTextAlignment(align);
        out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        return true;
    };
    return make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, size, p.font, DWRITE_TEXT_ALIGNMENT_LEADING) &&
           make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_SEMI_BOLD, size, p.fontBold, DWRITE_TEXT_ALIGNMENT_LEADING) &&
           make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, size, p.fontRight, DWRITE_TEXT_ALIGNMENT_TRAILING) &&
           make(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 16.0f * p.s, p.glyphs, DWRITE_TEXT_ALIGNMENT_CENTER) &&
           make(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 10.0f * p.s, p.glyphsSmall, DWRITE_TEXT_ALIGNMENT_CENTER);
}

float TextWidth(IDWriteTextFormat* format, const std::wstring& text) {
    if (text.empty()) return 0;
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(g_gfx.dwrite->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), format, 4000.0f,
                                              100.0f, &layout))) {
        return 0;
    }
    DWRITE_TEXT_METRICS m{};
    layout->GetMetrics(&m);
    return m.widthIncludingTrailingWhitespace;
}

// Sizes, at 100%: rows 28 px, separators 9 px, icon row 40 px, 4 px padding.
// The window leaves room around the card for the shadow. Its size is fixed
// at creation, with the accordion open, so the card can grow inside it.
void Layout(Popup& p) {
    const float s = p.s;
    const int pad = static_cast<int>(4 * s), rowH = static_cast<int>(28 * s), sepH = static_cast<int>(9 * s);
    const int rowBarH = static_cast<int>(40 * s);
    float textW = 0, shortcutW = 0;
    bool hasFullPicture = false;
    int pictureW = 0, hiddenRows = 0;
    auto measure = [&](const Entry& e) {
        if (e.kind == Entry::Separator) return;
        if (e.text.empty() && e.icon) {
            hasFullPicture = true;
            pictureW = std::max(pictureW, e.icon->w);
        }
        float indent = e.child ? 12 * s : 0;
        textW = std::max(textW, indent + TextWidth(e.isDefault ? p.fontBold.Get() : p.font.Get(), e.text));
        shortcutW = std::max(shortcutW, TextWidth(p.fontRight.Get(), e.shortcut));
    };
    for (const Entry& e : p.entries) {
        measure(e);
        if (e.kind == Entry::Accordion) {
            for (const Entry& c : e.children) measure(c);
            if (!p.expanded) hiddenRows += static_cast<int>(e.children.size());
        }
    }
    int cardW = static_cast<int>(40 * s + textW + (shortcutW > 0 ? 24 * s + shortcutW : 0) + 36 * s);
    if (hasFullPicture) cardW = std::max(cardW, pictureW + static_cast<int>(16 * s));
    if (!p.row.empty()) {
        int need = static_cast<int>(p.row.size() * 40 * s + 16 * s);
        if (!p.title.empty()) {
            // Room for the name; a long one fades instead of widening the card.
            need += static_cast<int>(std::min(TextWidth(p.fontBold.Get(), p.title) + 16 * s, 150 * s));
        }
        cardW = std::max(cardW, need);
    }
    cardW = std::clamp(cardW, static_cast<int>(200 * s), static_cast<int>(560 * s));

    p.margin = static_cast<int>(28 * s);
    int y = p.margin + pad;
    p.rowRects.clear();
    p.slots.clear();
    if (!p.row.empty()) {
        int bw = static_cast<int>(40 * s);
        int total = bw * static_cast<int>(p.row.size());
        int x = p.title.empty() ? p.margin + (cardW - total) / 2
                                : p.margin + cardW - static_cast<int>(6 * s) - total;
        p.titleRect = {p.margin + static_cast<int>(14 * s), y, x - static_cast<int>(6 * s),
                       y + rowBarH - static_cast<int>(4 * s)};
        int top = y;
        for (size_t i = 0; i < p.row.size(); i++) {
            p.rowRects.push_back({x, y, x + bw, y + rowBarH - static_cast<int>(4 * s)});
            x += bw;
        }
        y += rowBarH;
        if (!p.entries.empty()) y += sepH;
        p.slots.push_back({{p.margin, top, p.margin + cardW, y}, -1});
    }
    p.rects.clear();
    for (size_t i = 0; i < p.entries.size(); i++) {
        const Entry& e = p.entries[i];
        int hgt = e.kind == Entry::Separator ? sepH
                  : (e.text.empty() && e.icon) ? std::max(rowH, e.icon->h + static_cast<int>(6 * s))
                                               : rowH;
        p.rects.push_back({p.margin, y, p.margin + cardW, y + hgt});
        p.slots.push_back({p.rects.back(), static_cast<int>(i)});
        y += hgt;
    }
    y += pad;
    p.card = {p.margin, p.margin, p.margin + cardW, y};
    p.maxBottom = y + hiddenRows * rowH;
    p.w = cardW + 2 * p.margin;
    p.h = p.maxBottom + p.margin;
}

void EnsureBitmap(Icon& icon) {
    if (icon.bitmap || icon.pixels.empty()) return;
    D2D1_BITMAP_PROPERTIES props = {{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, 96, 96};
    g_gfx.res->CreateBitmap({static_cast<UINT32>(icon.w), static_cast<UINT32>(icon.h)}, icon.pixels.data(),
                            icon.w * 4, props, &icon.bitmap);
}


D2D1_COLOR_F Mix(D2D1_COLOR_F a, D2D1_COLOR_F b, float t) {
    return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t};
}

// The card's frame: soft shadow outside it, graphite tint (translucent over
// the glass), a faint grain, a dark hairline and a light inner edge that
// fades downwards.
void RenderChrome(Popup& p) {
    auto& dc = g_gfx.res;
    const float s = p.s, radius = 8 * s;
    D2D1_RECT_F card = {float(p.card.left), float(p.card.top), float(p.card.right), float(p.maxBottom)};
    D2D1_ROUNDED_RECT shape = {card, radius, radius};
    auto shapeBmp = TargetBitmap(p.w, p.h), chrome = TargetBitmap(p.w, p.h);
    if (!shapeBmp || !chrome) return;

    dc->SetTarget(shapeBmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->CreateSolidColorBrush(Rgba(0), &brush);
    dc->FillRoundedRectangle(shape, brush.Get());
    dc->EndDraw();

    ComPtr<ID2D1RectangleGeometry> whole;
    ComPtr<ID2D1RoundedRectangleGeometry> inner;
    ComPtr<ID2D1PathGeometry> outside;
    ComPtr<ID2D1GeometrySink> sink;
    g_gfx.d2dFactory->CreateRectangleGeometry({0, 0, float(p.w), float(p.h)}, &whole);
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
    // lv.3: a smooth, even veil (no grain): strong enough that the card
    // looks the same over a bright or a dark background.
    brush->SetColor(p.glass ? Rgba(g_glass.tint, g_glass.veil) : Rgba(0x1C1C1C, 0.97f));
    dc->FillRoundedRectangle(shape, brush.Get());
    brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{card.left + 0.5f, card.top + 0.5f, card.right - 0.5f, card.bottom - 0.5f}, radius, radius},
                             brush.Get(), 1.0f);
    D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.15f)}, {0.35f, Rgba(0xFFFFFF, 0.07f)},
                                  {1.0f, Rgba(0xFFFFFF, 0.045f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1LinearGradientBrush> edge;
    dc->CreateGradientStopCollection(stops, 3, &collection);
    if (collection) {
        dc->CreateLinearGradientBrush({{0, card.top}, {0, card.bottom}}, collection.Get(), &edge);
    }
    if (edge) {
        dc->DrawRoundedRectangle(
            {{card.left + 1.5f, card.top + 1.5f, card.right - 1.5f, card.bottom - 1.5f}, radius - 1, radius - 1},
            edge.Get(), 1.0f);
    }
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(p.chromeSurface.Get(), chrome.Get());
}

// The live blur of what is behind the card.
void RenderBack(Popup& p) {
    if (!p.glass || !p.backSurface || !g_cap.valid || !g_cap.lastBitmap || !g_gfx.blur) return;
    const float s = p.s;
    const int cw = p.card.right - p.card.left, ch = p.maxBottom - p.card.top;
    if (!p.blurTarget) p.blurTarget = TargetBitmap(cw, ch);
    if (!p.blurTarget) return;
    const RECT& mon = g_cap.monRect;
    const float sigma = g_glass.blur * s, pad = 3 * sigma;
    float left = float(p.origin.x + p.card.left - mon.left), top = float(p.origin.y + p.card.top - mon.top);
    float monW = float(mon.right - mon.left), monH = float(mon.bottom - mon.top);
    D2D1_RECT_F crop = {std::max(0.0f, left - pad), std::max(0.0f, top - pad), std::min(monW, left + cw + pad),
                        std::min(monH, top + ch + pad)};
    auto& dc = g_gfx.res;
    g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
    g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
    LvGlassUse(p.hwnd, crop);
    g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
    dc->SetTarget(p.blurTarget.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0x121212));
    dc->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
    dc->EndDraw();
    dc->SetTarget(nullptr);
    g_gfx.crop->SetInput(0, nullptr);
    Present(p.backSurface.Get(), p.blurTarget.Get());
    if (!p.backShown) {
        p.backShown = true;
        if (g_settings.animate) {
            if (auto a = MenuEase(0.0f, 1.0f, kGlassMs)) p.backFx->SetOpacity(a.Get());
        } else {
            p.backFx->SetOpacity(1.0f);
        }
    }
}

// Rows: highlights, icons, text. Hover redraws only this surface.
void RenderItems(Popup& p) {
    if (!p.itemsSurface) return;
    ComPtr<ID2D1DeviceContext> dc;
    POINT off{};
    if (FAILED(p.itemsSurface->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext),
                                         reinterpret_cast<void**>(dc.GetAddressOf()), &off))) {
        return;
    }
    const float s = p.s;
    dc->SetDpi(96, 96);
    dc->SetTransform(D2D1::Matrix3x2F::Translation(static_cast<float>(off.x), static_cast<float>(off.y)));
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

    ComPtr<ID2D1SolidColorBrush> brush;
    dc->CreateSolidColorBrush(Rgba(0), &brush);
    auto fill = [&](D2D1_RECT_F r, float radius, D2D1_COLOR_F c) {
        brush->SetColor(c);
        dc->FillRoundedRectangle({r, radius, radius}, brush.Get());
    };
    D2D1_RECT_F card = {float(p.card.left), float(p.card.top), float(p.card.right), float(p.card.bottom)};

    const D2D1_COLOR_F accent = Rgba(AccentRgb());
    const D2D1_COLOR_F flash = Mix(accent, Rgba(0xFFFFFF), 0.32f), ring = Mix(accent, Rgba(0xFFFFFF), 0.55f);
    const D2D1_COLOR_F text = Rgba(0xF2F2F2), dim = Rgba(0xA0A0A0), off_ = Rgba(0x6E6E6E);

    // Separators fade out at both ends.
    D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.0f)},
                                  {0.14f, Rgba(0xFFFFFF, 0.085f)},
                                  {0.86f, Rgba(0xFFFFFF, 0.085f)},
                                  {1.0f, Rgba(0xFFFFFF, 0.0f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1LinearGradientBrush> line;
    dc->CreateGradientStopCollection(stops, 4, &collection);
    if (collection) dc->CreateLinearGradientBrush({{card.left, 0}, {card.right, 0}}, collection.Get(), &line);
    auto separator = [&](float y) {
        if (line) dc->FillRectangle({card.left + 8 * s, y, card.right - 8 * s, y + 1}, line.Get());
    };
    auto highlight = [&](D2D1_RECT_F r, bool flashing) {
        fill(r, 4 * s, flashing ? flash : accent);
        if (p.keyboard && !flashing) {
            brush->SetColor(ring);
            dc->DrawRoundedRectangle({{r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f}, 4 * s, 4 * s},
                                     brush.Get(), 1.0f);
        }
    };

    for (size_t i = 0; i < p.row.size(); i++) {
        const RECT& r = p.rowRects[i];
        int id = -2 - static_cast<int>(i);
        bool hot = (p.hover == id || p.flash == id) && !p.row[i].disabled;
        if (hot) highlight({float(r.left + 2 * s), float(r.top), float(r.right - 2 * s), float(r.bottom)}, p.flash == id);
        brush->SetColor(p.row[i].disabled ? off_ : text);
        wchar_t g[2] = {p.row[i].glyph, 0};
        dc->DrawTextW(g, 1, p.glyphs.Get(), {float(r.left), float(r.top), float(r.right), float(r.bottom)}, brush.Get());
    }
    if (!p.title.empty() && !p.row.empty() && p.titleRect.right > p.titleRect.left) {
        const D2D1_RECT_F tr = {float(p.titleRect.left), float(p.titleRect.top), float(p.titleRect.right),
                                float(p.titleRect.bottom)};
        const float width = tr.right - tr.left;
        const float fade = std::min(28 * s, width);
        ComPtr<ID2D1Brush> ink = brush;
        if (TextWidth(p.fontBold.Get(), p.title) > width) {
            // Too long: it fades out to the right before the buttons.
            D2D1_GRADIENT_STOP ts[] = {{0.0f, text}, {(width - fade) / width, text}, {1.0f, Rgba(0xF2F2F2, 0.0f)}};
            ComPtr<ID2D1GradientStopCollection> tc;
            ComPtr<ID2D1LinearGradientBrush> tb;
            dc->CreateGradientStopCollection(ts, 3, &tc);
            if (tc) dc->CreateLinearGradientBrush({{tr.left, 0}, {tr.right, 0}}, tc.Get(), &tb);
            if (tb) ink = tb;
        }
        brush->SetColor(text);
        dc->PushAxisAlignedClip(tr, D2D1_ANTIALIAS_MODE_ALIASED);
        dc->DrawTextW(p.title.c_str(), static_cast<UINT32>(p.title.size()), p.fontBold.Get(),
                      {tr.left, tr.top, tr.left + 4000, tr.bottom}, ink.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        dc->PopAxisAlignedClip();
    }
    if (!p.row.empty() && !p.entries.empty()) separator(float(p.rowRects[0].bottom) + 8 * s);

    for (size_t i = 0; i < p.entries.size(); i++) {
        const Entry& e = p.entries[i];
        const RECT& r = p.rects[i];
        if (e.kind == Entry::Separator) {
            separator(std::floor(float(r.top + r.bottom) / 2));
            continue;
        }
        int index = static_cast<int>(i);
        bool hot = (p.hover == index || p.openChild == index || p.flash == index) && !e.disabled;
        if (hot) {
            highlight({float(r.left) + 4 * s, float(r.top) + 1 * s, float(r.right) - 4 * s, float(r.bottom) - 1 * s},
                      p.flash == index);
        }
        D2D1_COLOR_F color = e.disabled ? off_ : text;
        float cy = float(r.top + r.bottom) / 2;
        if (e.text.empty() && e.icon) {
            EnsureBitmap(*e.icon);
            if (e.icon->bitmap) {
                float x = float(r.left) + 8 * s, y = std::floor(cy - e.icon->h / 2.0f);
                dc->DrawBitmap(e.icon->bitmap.Get(), {x, y, x + e.icon->w, y + e.icon->h});
            }
            continue;
        }
        float indent = e.child ? 12 * s : 0;
        D2D1_RECT_F iconBox = {std::floor(float(r.left) + 12 * s + indent), std::floor(cy - 8 * s),
                               std::floor(float(r.left) + 12 * s + indent) + std::round(16 * s),
                               std::floor(cy - 8 * s) + std::round(16 * s)};
        if (e.checked) {
            brush->SetColor(color);
            wchar_t g[2] = {e.radio ? wchar_t(0xE915) : wchar_t(0xE73E), 0};
            dc->DrawTextW(g, 1, e.radio ? p.glyphsSmall.Get() : p.glyphs.Get(), iconBox, brush.Get());
        } else if (e.icon) {
            EnsureBitmap(*e.icon);
            if (e.icon->bitmap) {
                dc->DrawBitmap(e.icon->bitmap.Get(), iconBox, e.disabled ? 0.45f : 1.0f,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
        } else if (e.glyph) {
            brush->SetColor(e.child && !hot ? Mix(text, dim, 0.35f) : color);
            wchar_t g[2] = {e.glyph, 0};
            dc->DrawTextW(g, 1, p.glyphs.Get(), iconBox, brush.Get());
        }
        brush->SetColor(color);
        D2D1_RECT_F label = {float(r.left) + 40 * s + indent, float(r.top), float(r.right) - 32 * s, float(r.bottom)};
        dc->DrawTextW(e.text.c_str(), static_cast<UINT32>(e.text.size()), e.isDefault ? p.fontBold.Get() : p.font.Get(),
                      label, brush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        if (!e.shortcut.empty()) {
            brush->SetColor(hot ? text : dim);
            dc->DrawTextW(e.shortcut.c_str(), static_cast<UINT32>(e.shortcut.size()), p.fontRight.Get(), label,
                          brush.Get());
        }
        if (e.opens() || e.kind == Entry::Accordion) {
            brush->SetColor(hot ? text : dim);
            wchar_t g[2] = {e.kind == Entry::Accordion ? wchar_t(p.expanded ? 0xE70E : 0xE70D) : wchar_t(0xE76C), 0};
            dc->DrawTextW(g, 1, p.glyphsSmall.Get(),
                          {float(r.right) - 30 * s, float(r.top), float(r.right) - 12 * s, float(r.bottom)}, brush.Get());
        }
    }
    p.itemsSurface->EndDraw();
}

void Commit() { g_gfx.dcomp->Commit(); }

// One visual per row, all over the items surface, clipped to their row.
template <typename F>
void BuildSlotVisuals(Popup& p, F animate) {
    p.rows->RemoveAllVisuals();
    p.slotVisuals.clear();
    for (size_t i = 0; i < p.slots.size(); i++) {
        const RECT& rc = p.slots[i].rc;
        ComPtr<IDCompositionVisual2> v;
        ComPtr<IDCompositionRectangleClip> clip;
        ComPtr<IDCompositionEffectGroup> fx;
        if (FAILED(g_gfx.dcomp->CreateVisual(&v)) || FAILED(g_gfx.dcomp->CreateRectangleClip(&clip)) ||
            FAILED(g_gfx.dcomp->CreateEffectGroup(&fx))) {
            continue;
        }
        clip->SetLeft(float(rc.left));
        clip->SetTop(float(rc.top));
        clip->SetRight(float(rc.right));
        clip->SetBottom(float(rc.bottom));
        v->SetContent(p.itemsSurface.Get());
        v->SetClip(clip.Get());
        v->SetEffect(fx.Get());
        if (g_settings.animate) animate(i, v.Get(), fx.Get());
        p.rows->AddVisual(v.Get(), FALSE, nullptr);
        p.slotVisuals.push_back(v);
    }
}

void SetCardBottom(Popup& p, int from, int to, double ms) {
    const int top = p.card.top, cap = p.CapHeight();
    if (g_settings.animate && from != to) {
        if (auto a = MenuEase(float(from - top), float(to - top), ms)) p.backClip->SetBottom(a.Get());
        if (auto a = MenuEase(float(from - cap), float(to - cap), ms)) p.topClip->SetBottom(a.Get());
        if (auto a = MenuEase(float(from - p.maxBottom), float(to - p.maxBottom), ms)) p.chromeCap->SetOffsetY(a.Get());
    } else {
        p.backClip->SetBottom(float(to - top));
        p.topClip->SetBottom(float(to - cap));
        p.chromeCap->SetOffsetY(float(to - p.maxBottom));
    }
}

LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);

float DpiScaleAt(POINT pt) {
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    return dx / 96.0f;
}

bool BuildTree(Popup& p) {
    auto& d = g_gfx.dcomp;
    const int cw = p.card.right - p.card.left, chMax = p.maxBottom - p.card.top;
    if (FAILED(d->CreateTargetForHwnd(p.hwnd, TRUE, &p.target)) || FAILED(d->CreateVisual(&p.root)) ||
        FAILED(d->CreateVisual(&p.back)) || FAILED(d->CreateVisual(&p.chromeTop)) ||
        FAILED(d->CreateVisual(&p.chromeCap)) || FAILED(d->CreateVisual(&p.rows)) ||
        FAILED(d->CreateEffectGroup(&p.rootFx)) || FAILED(d->CreateEffectGroup(&p.backFx)) ||
        FAILED(d->CreateScaleTransform(&p.scale)) || FAILED(d->CreateRectangleClip(&p.backClip)) ||
        FAILED(d->CreateRectangleClip(&p.topClip)) || FAILED(d->CreateRectangleClip(&p.capClip)) ||
        FAILED(d->CreateSurface(p.w, p.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &p.chromeSurface)) ||
        FAILED(d->CreateSurface(p.w, p.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &p.itemsSurface))) {
        return false;
    }
    if (p.glass &&
        FAILED(d->CreateSurface(cw, chMax, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &p.backSurface))) {
        p.glass = false;
    }
    p.root->SetEffect(p.rootFx.Get());
    p.root->SetTransform(p.scale.Get());
    p.scale->SetCenterX(float(p.anchor.x));
    p.scale->SetCenterY(float(p.anchor.y));

    const float radius = 8 * p.s;
    p.back->SetOffsetX(float(p.card.left));
    p.back->SetOffsetY(float(p.card.top));
    p.backClip->SetLeft(0.0f);
    p.backClip->SetTop(0.0f);
    p.backClip->SetRight(float(cw));
    auto* c = p.backClip.Get();
    c->SetTopLeftRadiusX(radius);
    c->SetTopLeftRadiusY(radius);
    c->SetTopRightRadiusX(radius);
    c->SetTopRightRadiusY(radius);
    c->SetBottomLeftRadiusX(radius);
    c->SetBottomLeftRadiusY(radius);
    c->SetBottomRightRadiusX(radius);
    c->SetBottomRightRadiusY(radius);
    p.back->SetClip(p.backClip.Get());
    p.back->SetEffect(p.backFx.Get());
    p.backFx->SetOpacity(0.0f);
    if (p.backSurface) p.back->SetContent(p.backSurface.Get());

    p.topClip->SetLeft(0.0f);
    p.topClip->SetTop(0.0f);
    p.topClip->SetRight(float(p.w));
    p.chromeTop->SetContent(p.chromeSurface.Get());
    p.chromeTop->SetClip(p.topClip.Get());
    p.capClip->SetLeft(0.0f);
    p.capClip->SetTop(float(p.maxBottom - p.CapHeight()));
    p.capClip->SetRight(float(p.w));
    p.capClip->SetBottom(float(p.h));
    p.chromeCap->SetContent(p.chromeSurface.Get());
    p.chromeCap->SetClip(p.capClip.Get());
    SetCardBottom(p, p.card.bottom, p.card.bottom, 0);

    p.root->AddVisual(p.back.Get(), FALSE, nullptr);
    p.root->AddVisual(p.chromeTop.Get(), FALSE, nullptr);
    p.root->AddVisual(p.chromeCap.Get(), FALSE, nullptr);
    p.root->AddVisual(p.rows.Get(), FALSE, nullptr);
    p.target->SetRoot(p.root.Get());
    return true;
}

// Places the card so its corner is at `cardAt` (flipped to fit), creates the
// window and starts the opening motion.
bool ShowPopup(Popup& p, POINT cardAt, bool flipX, bool flipY, const RECT& bounds) {
    int cw = p.card.right - p.card.left, ch = p.maxBottom - p.card.top;
    int x = cardAt.x, y = cardAt.y;
    if (flipX) x -= cw;
    if (flipY) y -= ch - (p.maxBottom - p.card.bottom);  // The collapsed card meets the cursor.
    if (x + cw > bounds.right) x = std::max<int>(bounds.left, bounds.right - cw);
    if (y + ch > bounds.bottom) y = std::max<int>(bounds.top, bounds.bottom - ch);
    x = std::max<int>(x, bounds.left);
    y = std::max<int>(y, bounds.top);
    p.origin = {x - p.card.left, y - p.card.top};
    if (!p.submenu) {
        // Grow from the corner nearest the cursor.
        int ax = std::clamp<int>(cardAt.x - p.origin.x, p.card.left, p.card.right);
        int ay = std::clamp<int>(cardAt.y - p.origin.y, p.card.top, p.card.bottom);
        p.anchor = {ax, ay};
    } else {
        p.anchor = {p.dx > 0 ? p.card.right : p.card.left, std::clamp<int>(cardAt.y - p.origin.y, p.card.top, p.card.bottom)};
    }

    p.hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP,
                             kPopupClass, L"", WS_POPUP, p.origin.x, p.origin.y, p.w, p.h, nullptr, nullptr,
                             GetModuleHandleW(nullptr), nullptr);
    if (!p.hwnd) return false;
    BOOL disable = TRUE;
    DwmSetWindowAttribute(p.hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &disable, sizeof(disable));
    if (p.glass) SetWindowDisplayAffinity(p.hwnd, WDA_EXCLUDEFROMCAPTURE);
    if (!BuildTree(p)) {
        p.target.Reset();
        DestroyWindow(p.hwnd);
        p.hwnd = nullptr;
        return false;
    }
    RenderChrome(p);
    RenderItems(p);
    {
        std::unique_lock life(g_capLife, std::try_to_lock);
        if (life.owns_lock()) RenderBack(p);
    }

    const double openMs = p.submenu ? kSubOpenMs : kOpenMs;
    BuildSlotVisuals(p, [&](size_t i, IDCompositionVisual2* v, IDCompositionEffectGroup* fx) {
        double delay = std::min(i * kRowStaggerMs, kRowStaggerCapMs);
        if (auto a = MenuEase(0.0f, 1.0f, kRowMs, delay)) fx->SetOpacity(a.Get());
        if (auto a = MenuEase(3.0f * p.s, 0.0f, kRowMs + 20, delay)) v->SetOffsetY(a.Get());
    });
    if (g_settings.animate) {
        if (auto a = MenuEase(0.0f, 1.0f, openMs)) p.rootFx->SetOpacity(a.Get());
        if (p.dx) if (auto a = MenuEase(float(p.dx), 0.0f, openMs)) p.root->SetOffsetX(a.Get());
        if (p.dy) if (auto a = MenuEase(float(p.dy), 0.0f, openMs)) p.root->SetOffsetY(a.Get());
        if (!p.submenu) {
            if (auto a = MenuEase(0.96f, 1.0f, openMs)) p.scale->SetScaleX(a.Get());
            if (auto a = MenuEase(0.96f, 1.0f, openMs)) p.scale->SetScaleY(a.Get());
        }
    }
    Commit();
    SetWindowPos(p.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return true;
}

// Fade plus a slight shrink towards the anchor; `holdMs` keeps the menu still
// first (the confirmation flash).
void FadeAway(std::unique_ptr<Popup> p, double holdMs = 0) {
    if (!p || !p->hwnd) return;
    if (!g_settings.animate) {
        p->target.Reset();
        DestroyWindow(p->hwnd);
        Commit();
        return;
    }
    if (auto a = MenuEase(1.0f, 0.0f, kCloseMs, holdMs)) p->rootFx->SetOpacity(a.Get());
    p->scale->SetCenterX(float(p->anchor.x));
    p->scale->SetCenterY(float(p->anchor.y));
    if (auto a = MenuEase(1.0f, 0.98f, kCloseMs, holdMs)) p->scale->SetScaleX(a.Get());
    if (auto a = MenuEase(1.0f, 0.98f, kCloseMs, holdMs)) p->scale->SetScaleY(a.Get());
    Commit();
    SetTimer(p->hwnd, kCloseTimer, static_cast<UINT>(holdMs + kCloseMs + 40), nullptr);
    std::lock_guard lock(g_listsLock);
    g_closing.push_back(std::move(p));
}

////////////////////////////////////////////////////////////////////////////////
// "Novo arquivo rápido": creates the file in the folder the menu was opened
// in, then starts renaming it, like Explorer's own New items.

struct QuickType {
    const wchar_t* pt;
    const wchar_t* en;
    const wchar_t* ext;  // Null: a folder.
    wchar_t glyph;       // When the type has no icon.
    const wchar_t* namePt;
    const wchar_t* nameEn;
};
// lv.4: the user's list: Pasta, then alphabetical.
const QuickType kQuick[] = {
    {L"Pasta", L"Folder", nullptr, 0xE8B7, L"Nova pasta", L"New folder"},
    {L"Arquivo de texto", L"Text file", L".txt", 0xE8A5, L"Novo arquivo de texto", L"New text file"},
    {L"Batch", L"Batch", L".bat", 0xE756, L"Novo script", L"New script"},
    {L"CSS", L"CSS", L".css", 0xE790, L"estilo", L"style"},
    {L"Excel", L"Excel", L".xlsx", 0xE80A, L"Nova planilha", L"New spreadsheet"},
    {L"HTML", L"HTML", L".html", 0xE774, L"index", L"index"},
    {L"JavaScript", L"JavaScript", L".js", 0xE943, L"script", L"script"},
    {L"PowerPoint", L"PowerPoint", L".pptx", 0xE8A1, L"Nova apresentação", L"New presentation"},
    {L"Python", L"Python", L".py", 0xE943, L"script", L"script"},
    {L"Word", L"Word", L".docx", 0xE8A5, L"Novo documento", L"New document"},
};

// The template Windows' own Novo uses for a type (HKCR\.ext[\ProgID]\ShellNew
// FileName), so Office files open as valid documents.
std::wstring ShellNewTemplate(const wchar_t* ext) {
    std::vector<std::wstring> keys = {std::wstring(ext) + L"\\ShellNew"};
    wchar_t progid[256];
    DWORD size = sizeof(progid);
    if (RegGetValueW(HKEY_CLASSES_ROOT, ext, nullptr, RRF_RT_REG_SZ, nullptr, progid, &size) == ERROR_SUCCESS) {
        keys.insert(keys.begin(), std::wstring(ext) + L"\\" + progid + L"\\ShellNew");
    }
    for (const auto& key : keys) {
        wchar_t raw[MAX_PATH], path[MAX_PATH];
        size = sizeof(raw);
        if (RegGetValueW(HKEY_CLASSES_ROOT, key.c_str(), L"FileName", RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND,
                         nullptr, raw, &size) != ERROR_SUCCESS) {
            continue;
        }
        DWORD n = ExpandEnvironmentStringsW(raw, path, ARRAYSIZE(path));
        if (!n || n > ARRAYSIZE(path)) continue;
        std::wstring full = path;
        if (PathIsRelativeW(path)) full = Expand(L"%WINDIR%\\ShellNew\\") + path;
        if (FileExists(full)) return full;
    }
    return {};
}

// The icon Explorer shows for files of a type (or for a folder).
std::shared_ptr<Icon> IconOfType(const wchar_t* ext, int px) {
    SHFILEINFOW info{};
    std::wstring name = ext ? std::wstring(L"x") + ext : std::wstring(L"x");
    DWORD attributes = ext ? FILE_ATTRIBUTE_NORMAL : FILE_ATTRIBUTE_DIRECTORY;
    if (!SHGetFileInfoW(name.c_str(), attributes, &info, sizeof(info),
                        SHGFI_USEFILEATTRIBUTES | SHGFI_ICON | (px <= 24 ? SHGFI_SMALLICON : 0)) ||
        !info.hIcon) {
        return nullptr;
    }
    return IconFromHicon(info.hIcon, px);
}

bool ClassIs(HWND hwnd, const wchar_t* name) {
    wchar_t cls[64];
    return hwnd && GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) && wcscmp(cls, name) == 0;
}

// lv.6: the old CWM_GETISHELLBROWSER message (WM_USER + 7) returns nothing
// on current Windows builds, so the view is found the documented way: through
// IShellWindows (the desktop, or the window whose view is the menu's owner).
constexpr GUID kClsidShellWindows = {0x9BA05972, 0xF6A8, 0x11CF, {0xA4, 0x42, 0x00, 0xA0, 0xC9, 0x0A, 0x8F, 0x39}};
constexpr GUID kIidShellWindows = {0x85CB6900, 0x4D95, 0x11CF, {0x96, 0x0C, 0x00, 0x80, 0xC7, 0xF4, 0xEE, 0x85}};
constexpr GUID kSidTopLevelBrowser = {0x4C96BE40, 0x915C, 0x11CF, {0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37}};
constexpr GUID kIidShellBrowser = {0x000214E2, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIidServiceProvider = {0x6D5140C1, 0x7436, 0x11CE, {0x80, 0x34, 0x00, 0xAA, 0x00, 0x60, 0x09, 0xFA}};
constexpr GUID kIidWebBrowserApp = {0x0002DF05, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

ComPtr<IShellView> ViewFromDispatch(IDispatch* dispatch) {
    ComPtr<IServiceProvider> provider;
    ComPtr<IShellBrowser> browser;
    ComPtr<IShellView> view;
    if (!dispatch ||
        FAILED(dispatch->QueryInterface(kIidServiceProvider, reinterpret_cast<void**>(provider.GetAddressOf()))) ||
        FAILED(provider->QueryService(kSidTopLevelBrowser, kIidShellBrowser,
                                      reinterpret_cast<void**>(browser.GetAddressOf()))) ||
        FAILED(browser->QueryActiveShellView(&view))) {
        return nullptr;
    }
    return view;
}

ComPtr<IShellView> ViewFor(HWND owner) {
    HWND defview = nullptr;
    for (HWND w = owner; w && !defview; w = GetParent(w)) {
        if (ClassIs(w, L"SHELLDLL_DefView")) defview = w;
    }
    HWND top = GetAncestor(owner, GA_ROOT);
    if (ClassIs(top, L"WorkerW")) top = GetShellWindow();
    ComPtr<IShellView> view;
    if (auto* browser = reinterpret_cast<IShellBrowser*>(SendMessageW(top, WM_USER + 7, 0, 0))) {
        if (SUCCEEDED(browser->QueryActiveShellView(&view)) && view) return view;
        view.Reset();
    }
    ComPtr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(kClsidShellWindows, nullptr, CLSCTX_ALL, kIidShellWindows,
                                reinterpret_cast<void**>(windows.GetAddressOf()))) ||
        !windows) {
        Wh_Log(L"view: no ShellWindows");
        return nullptr;
    }
    if (ClassIs(top, L"Progman")) {
        VARIANT location, root;
        VariantInit(&location);
        VariantInit(&root);
        location.vt = VT_I4;
        location.lVal = CSIDL_DESKTOP;
        long hwnd = 0;
        ComPtr<IDispatch> dispatch;
        if (SUCCEEDED(windows->FindWindowSW(&location, &root, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, &dispatch)) &&
            dispatch) {
            view = ViewFromDispatch(dispatch.Get());
        }
        Wh_Log(L"view: desktop %d", view ? 1 : 0);
        return view;
    }
    long count = 0;
    windows->get_Count(&count);
    for (long i = 0; i < count && i < 64; i++) {
        VARIANT index;
        VariantInit(&index);
        index.vt = VT_I4;
        index.lVal = i;
        ComPtr<IDispatch> dispatch;
        if (FAILED(windows->Item(index, &dispatch)) || !dispatch) continue;
        ComPtr<IWebBrowserApp> app;
        SHANDLE_PTR handle = 0;
        if (SUCCEEDED(dispatch->QueryInterface(kIidWebBrowserApp, reinterpret_cast<void**>(app.GetAddressOf()))) &&
            SUCCEEDED(app->get_HWND(&handle)) && reinterpret_cast<HWND>(handle) != top) {
            continue;  // Another window.
        }
        ComPtr<IShellView> candidate = ViewFromDispatch(dispatch.Get());
        HWND window = nullptr;
        if (candidate && SUCCEEDED(candidate->GetWindow(&window)) && (!defview || window == defview)) {
            Wh_Log(L"view: window %ld", i);
            return candidate;
        }
    }
    Wh_Log(L"view: not found among %ld", count);
    return nullptr;
}

std::wstring FolderOf(IShellView* view) {
    ComPtr<IFolderView> fv;
    ComPtr<IPersistFolder2> folder;
    PIDLIST_ABSOLUTE pidl = nullptr;
    std::wstring path;
    if (view && SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&fv))) &&
        SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&folder))) && SUCCEEDED(folder->GetCurFolder(&pidl))) {
        wchar_t buffer[MAX_PATH] = {};
        if (SHGetPathFromIDListW(pidl, buffer)) path = buffer;
        CoTaskMemFree(pidl);
    }
    return path;
}

// lv.7: after Novo, the new item's icon flies from its row in the menu to
// where the item appeared in the folder or on the desktop, growing to its
// real size, then fades onto it (one click-through window, DirectComposition,
// smoothstep, no overshoot).
constexpr wchar_t kFlightClass[] = L"ContextMenuLvFlight";
constexpr double kFlightMs = 360.0, kFlightFadeMs = 110.0;

struct Flight {
    InUse use;
    HWND hwnd = nullptr;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> visual;
    ComPtr<IDCompositionSurface> surface;
};
[[clang::no_destroy]] std::vector<std::unique_ptr<Flight>> g_flights;

void EndFlight(HWND hwnd) {
    std::unique_ptr<Flight> flight;
    {
        std::lock_guard lock(g_listsLock);
        for (auto it = g_flights.begin(); it != g_flights.end(); ++it) {
            if ((*it)->hwnd != hwnd) continue;
            flight = std::move(*it);
            g_flights.erase(it);
            break;
        }
    }
    if (!flight) return;
    flight->target.Reset();
    DestroyWindow(hwnd);
}

LRESULT CALLBACK FlightWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_TIMER:
            KillTimer(hwnd, wp);
            EndFlight(hwnd);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

bool LaunchFlight(const RECT& from, const RECT& to, const std::wstring& path, const wchar_t* ext) {
    if (!g_settings.animate || !CmEnsureGfx()) return false;
    const int size = std::clamp<int>(to.right - to.left, 16, 256);
    auto icon = IconOfItem(path, size);
    if (!icon) icon = IconOfType(ext, size);
    if (!icon) return false;
    EnsureBitmap(*icon);
    if (!icon->bitmap) return false;
    RECT bounds;
    UnionRect(&bounds, &from, &to);
    InflateRect(&bounds, 8, 8);
    auto f = std::make_unique<Flight>();
    f->hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_NOREDIRECTIONBITMAP |
                                  WS_EX_TRANSPARENT,
                              kFlightClass, L"", WS_POPUP, bounds.left, bounds.top, bounds.right - bounds.left,
                              bounds.bottom - bounds.top, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!f->hwnd) return false;
    BOOL disable = TRUE;
    DwmSetWindowAttribute(f->hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &disable, sizeof(disable));
    auto& d = g_gfx.dcomp;
    ComPtr<IDCompositionScaleTransform> scale;
    ComPtr<IDCompositionEffectGroup> fx;
    auto bitmap = TargetBitmap(size, size);
    if (!bitmap || FAILED(d->CreateTargetForHwnd(f->hwnd, TRUE, &f->target)) || FAILED(d->CreateVisual(&f->visual)) ||
        FAILED(d->CreateScaleTransform(&scale)) || FAILED(d->CreateEffectGroup(&fx)) ||
        FAILED(d->CreateSurface(size, size, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &f->surface))) {
        f->target.Reset();
        DestroyWindow(f->hwnd);
        return false;
    }
    auto& dc = g_gfx.res;
    dc->SetTarget(bitmap.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->DrawBitmap(icon->bitmap.Get(), {0, 0, float(size), float(size)}, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(f->surface.Get(), bitmap.Get());

    // Start: the menu row's 16 px icon; end: the item's icon, full size.
    const float fromSize = float(std::max<LONG>(1, from.right - from.left));
    const float startScale = fromSize / float(size);
    const float sx = float((from.left + from.right) / 2 - bounds.left) - size / 2.0f;
    const float sy = float((from.top + from.bottom) / 2 - bounds.top) - size / 2.0f;
    const float ex = float(to.left - bounds.left), ey = float(to.top - bounds.top);
    f->visual->SetContent(f->surface.Get());
    f->visual->SetTransform(scale.Get());
    f->visual->SetEffect(fx.Get());
    scale->SetCenterX(size / 2.0f);
    scale->SetCenterY(size / 2.0f);
    if (auto a = MenuEase(sx, ex, kFlightMs)) f->visual->SetOffsetX(a.Get());
    if (auto a = MenuEase(sy, ey, kFlightMs)) f->visual->SetOffsetY(a.Get());
    if (auto a = MenuEase(startScale, 1.0f, kFlightMs)) {
        scale->SetScaleX(a.Get());
        scale->SetScaleY(a.Get());
    }
    if (auto a = MenuEase(1.0f, 0.0f, kFlightFadeMs, kFlightMs - 30.0)) fx->SetOpacity(a.Get());
    f->target->SetRoot(f->visual.Get());
    ShowWindow(f->hwnd, SW_SHOWNOACTIVATE);
    Commit();
    SetTimer(f->hwnd, 1, static_cast<UINT>(kFlightMs + kFlightFadeMs + 40.0), nullptr);
    std::lock_guard lock(g_listsLock);
    g_flights.push_back(std::move(f));
    return true;
}

// Explorer GPU (lv) draws the list itself, so the native layout is not what
// is on screen: its overlay answers where an item's icon is (registered
// message "lv-explorer-gpu-item-rect" with a small named mapping; the contract
// is in docs/CONEXOES.md). Returns 0 without that overlay, -1 when the overlay
// doesn't know the item yet, 1 with the rect.
int GpuItemRect(HWND list, const std::wstring& path, RECT& icon) {
    static const UINT msg = RegisterWindowMessageW(L"lv-explorer-gpu-item-rect");
    const HWND root = GetAncestor(list, GA_ROOT);
    if (!msg || !root || path.size() >= 1024) return 0;
    RECT r;
    GetWindowRect(list, &r);
    const POINT mid{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    HWND overlay = nullptr;
    for (HWND w = FindWindowExW(root, nullptr, nullptr, nullptr); w && !overlay; w = FindWindowExW(root, w, nullptr, nullptr)) {
        wchar_t cls[96] = {};
        GetClassNameW(w, cls, 96);
        const size_t n = wcslen(cls);
        RECT wr;
        if (n >= 8 && !wcscmp(cls + n - 8, L"-overlay") && wcsstr(cls, L"explorer-gpu") && IsWindowVisible(w) &&
            GetWindowRect(w, &wr) && PtInRect(&wr, mid))
            overlay = w;
    }
    if (!overlay) return 0;
    struct Query {
        DWORD size;
        RECT icon, cell;
        wchar_t path[1024];
    };
    static UINT serial = 0;
    const UINT cookie = (GetCurrentProcessId() << 12) ^ (0x800 | (++serial & 0x7FF));
    wchar_t name[64];
    swprintf_s(name, L"Local\\lv-explorer-gpu-item-rect-%u", cookie);
    HANDLE map = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(Query), name);
    if (!map) return 0;
    int result = -1;
    if (auto* q = static_cast<Query*>(MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Query)))) {
        q->size = sizeof(Query);
        wcscpy_s(q->path, path.c_str());
        DWORD_PTR found = 0;
        if (SendMessageTimeoutW(overlay, msg, 0, cookie, SMTO_ABORTIFHUNG, 250, &found) && found &&
            q->icon.right > q->icon.left && q->icon.bottom > q->icon.top) {
            icon = q->icon;
            result = 1;
        }
        UnmapViewOfFile(q);
    }
    CloseHandle(map);
    return result;
}

// Where the item's icon is on screen, from the view's layout. *gpuPending:
// Explorer GPU draws this view but hasn't listed the new item yet.
bool ItemIconRect(IShellView* view, PCUITEMID_CHILD child, const std::wstring& full, RECT& out, bool* gpuPending) {
    ComPtr<IFolderView> fv;
    ComPtr<IFolderView2> fv2;
    HWND window = nullptr;
    POINT at{};
    if (gpuPending) *gpuPending = false;
    if (FAILED(view->QueryInterface(IID_PPV_ARGS(&fv))) || FAILED(view->GetWindow(&window)) || !window) return false;
    HWND list = FindWindowExW(window, nullptr, L"SysListView32", nullptr);
    if (!list) list = FindWindowExW(window, nullptr, L"DirectUIHWND", nullptr);
    if (!list) list = window;
    RECT gpu;
    switch (GpuItemRect(list, full, gpu)) {
        case 1: {
            // The slot is square; a thumbnail keeps the same box.
            const int side = std::min(gpu.right - gpu.left, gpu.bottom - gpu.top);
            const int left = (gpu.left + gpu.right - side) / 2, top = (gpu.top + gpu.bottom - side) / 2;
            out = {left, top, left + side, top + side};
            return true;
        }
        case -1:
            if (gpuPending) *gpuPending = true;
            return false;
        default:
            break;
    }
    const float scale = GetDpiForWindow(list) / 96.0f;
    int iconSize = 48;
    FOLDERVIEWMODE mode = FVM_ICON;
    if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&fv2)))) fv2->GetViewModeAndIconSize(&mode, &iconSize);
    const int size = std::clamp<int>(static_cast<int>(std::lround(iconSize * scale)), 16, 256);
    RECT visible;
    GetWindowRect(list, &visible);
    if (SUCCEEDED(fv->GetItemPosition(child, &at))) {
        ClientToScreen(list, &at);
        int left = at.x, top = at.y + static_cast<int>(std::lround(2 * scale));
        if (mode == FVM_ICON || mode == FVM_THUMBNAIL || mode == FVM_THUMBSTRIP) {
            POINT spacing{};
            if (FAILED(fv->GetSpacing(&spacing)) || spacing.x <= 0) spacing.x = size + static_cast<int>(28 * scale);
            left += std::max(0, static_cast<int>(spacing.x - size) / 2);
        } else {
            left += static_cast<int>(std::lround(4 * scale));
        }
        out = {left, top, left + size, top + size};
        RECT overlap;
        if (IntersectRect(&overlap, &out, &visible)) return true;
    }
    // Unknown layout: land in the middle of the view.
    const int cx = (visible.left + visible.right) / 2, cy = (visible.top + visible.bottom) / 2;
    const int big = static_cast<int>(std::lround(48 * scale));
    out = {cx - big / 2, cy - big / 2, cx + big / 2, cy + big / 2};
    return visible.right > visible.left;
}

struct PendingRename {
    ComPtr<IShellView> view;
    std::wstring name, full, folder;
    const wchar_t* ext = nullptr;
    RECT from{};
    bool hasFrom = false, refreshed = false;
    int tries = 0, stage = 0, gpuWaits = 0;  // stage 0: waiting for the item, 1: flying.
    ULONGLONG landAt = 0;
    UINT_PTR timer = 0;
    std::shared_ptr<InUse> use;  // While the timer runs.
};
[[clang::no_destroy]] PendingRename g_rename;

// The new item in the view, once the view has it.
PIDLIST_RELATIVE NewItemChild() {
    ComPtr<IFolderView> fv;
    ComPtr<IShellFolder> folder;
    PIDLIST_RELATIVE child = nullptr;
    if (SUCCEEDED(g_rename.view->QueryInterface(IID_PPV_ARGS(&fv))) &&
        SUCCEEDED(fv->GetFolder(IID_PPV_ARGS(&folder))) &&
        SUCCEEDED(folder->ParseDisplayName(nullptr, nullptr, const_cast<LPWSTR>(g_rename.name.c_str()), nullptr,
                                           &child, nullptr))) {
    }
    return child;
}

void CALLBACK RenameTick(HWND, UINT, UINT_PTR id, DWORD) {
    bool done = ++g_rename.tries > 70 || !g_rename.view;
    if (!done && g_rename.stage == 1) {
        if (GetTickCount64() < g_rename.landAt) return;
        if (PIDLIST_RELATIVE child = NewItemChild()) {
            g_rename.view->SelectItem(reinterpret_cast<PCUITEMID_CHILD>(child),
                                      SVSI_EDIT | SVSI_SELECT | SVSI_DESELECTOTHERS | SVSI_FOCUSED);
            CoTaskMemFree(child);
        }
        done = true;
    } else if (!done) {
        if (PIDLIST_RELATIVE child = NewItemChild()) {
            auto item = reinterpret_cast<PCUITEMID_CHILD>(child);
            // Selecting fails until the view shows the item.
            if (FAILED(g_rename.view->SelectItem(item, SVSI_SELECT | SVSI_DESELECTOTHERS | SVSI_ENSUREVISIBLE |
                                                           SVSI_FOCUSED))) {
                CoTaskMemFree(child);
                if (g_rename.tries == 12 && !g_rename.refreshed) {
                    g_rename.refreshed = true;
                    SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, g_rename.folder.c_str(), nullptr);
                }
                return;
            }
            RECT to;
            bool gpuPending = false;
            const bool located = g_rename.hasFrom && ItemIconRect(g_rename.view.Get(), item, g_rename.full, to, &gpuPending);
            if (gpuPending && ++g_rename.gpuWaits < 10) {
                // Explorer GPU lists it a moment after the native view: wait for the exact spot.
                CoTaskMemFree(child);
                return;
            }
            bool flying = located && LaunchFlight(g_rename.from, to, g_rename.full, g_rename.ext);
            Wh_Log(L"novo: flight=%d from=%ld,%ld to=%ld,%ld,%ld", flying, g_rename.from.left, g_rename.from.top,
                   to.left, to.top, to.right - to.left);
            if (flying) {
                g_rename.stage = 1;
                g_rename.landAt = GetTickCount64() + static_cast<ULONGLONG>(kFlightMs);
            } else {
                g_rename.view->SelectItem(item, SVSI_EDIT | SVSI_SELECT | SVSI_DESELECTOTHERS | SVSI_ENSUREVISIBLE |
                                                    SVSI_FOCUSED);
                done = true;
            }
            CoTaskMemFree(child);
        } else if (g_rename.tries == 12 && !g_rename.refreshed) {
            // The view missed the notification: make it read the folder again.
            g_rename.refreshed = true;
            SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, g_rename.folder.c_str(), nullptr);
        }
    }
    if (done) {
        KillTimer(nullptr, id);
        g_rename = {};
    }
}

// lv.27: a folder that asks for an administrator (C:\, Program Files) refuses the direct way: Windows' own operation makes the
// item, with its request on screen, as the Novo submenu of Windows does.
bool CreateWithRequest(HWND owner, const std::wstring& folder, const std::wstring& name, bool isFolder,
                       const std::wstring& source) {
    ComPtr<IFileOperation> op;
    ComPtr<IShellItem> into, from;
    BOOL aborted = FALSE;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&op))) ||
        FAILED(SHCreateItemFromParsingName(folder.c_str(), nullptr, IID_PPV_ARGS(&into)))) {
        return false;
    }
    op->SetOwnerWindow(GetAncestor(owner, GA_ROOT));
    if (!source.empty() && SUCCEEDED(SHCreateItemFromParsingName(source.c_str(), nullptr, IID_PPV_ARGS(&from)))) {
        op->CopyItem(from.Get(), into.Get(), name.c_str(), nullptr);
    } else {
        op->NewItem(into.Get(), isFolder ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL, name.c_str(), nullptr, nullptr);
    }
    return SUCCEEDED(op->PerformOperations()) && SUCCEEDED(op->GetAnyOperationsAborted(&aborted)) && !aborted &&
           GetFileAttributesW((folder + L"\\" + name).c_str()) != INVALID_FILE_ATTRIBUTES;
}

void CreateQuick(HWND owner, IShellView* view, const std::wstring& folder, size_t type, const RECT* from) {
    if (folder.empty() || type >= ARRAYSIZE(kQuick)) return;
    const QuickType& q = kQuick[type];
    bool pt = IsPortuguese();
    std::wstring base = pt ? q.namePt : q.nameEn;
    std::wstring ext = q.ext ? q.ext : L"";
    std::wstring name = base + ext;
    for (int n = 2; GetFileAttributesW((folder + L"\\" + name).c_str()) != INVALID_FILE_ATTRIBUTES && n < 1000; n++) {
        name = base + L" (" + std::to_wstring(n) + L")" + ext;
    }
    std::wstring full = folder + L"\\" + name;
    if (q.ext) {
        std::wstring source = ShellNewTemplate(q.ext);
        if (!source.empty() && CopyFileW(source.c_str(), full.c_str(), TRUE)) {
            SetFileAttributesW(full.c_str(), FILE_ATTRIBUTE_NORMAL);  // Templates can be read-only.
        } else {
            HANDLE f = CreateFileW(full.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (f != INVALID_HANDLE_VALUE) CloseHandle(f);
            else if (GetLastError() != ERROR_ACCESS_DENIED || !CreateWithRequest(owner, folder, name, false, source)) return;
        }
        SHChangeNotify(SHCNE_CREATE, SHCNF_PATHW | SHCNF_FLUSH, full.c_str(), nullptr);
    } else {
        if (!CreateDirectoryW(full.c_str(), nullptr) &&
            (GetLastError() != ERROR_ACCESS_DENIED || !CreateWithRequest(owner, folder, name, true, L""))) {
            return;
        }
        SHChangeNotify(SHCNE_MKDIR, SHCNF_PATHW | SHCNF_FLUSH, full.c_str(), nullptr);
    }
    if (g_rename.timer) KillTimer(nullptr, g_rename.timer);
    g_rename = {};
    g_rename.view = view;
    g_rename.name = name;
    g_rename.full = full;
    g_rename.folder = folder;
    g_rename.ext = q.ext;
    if (from && from->right > from->left) {
        g_rename.from = *from;
        g_rename.hasFrom = true;
    }
    g_rename.use = std::make_shared<InUse>();
    g_rename.timer = SetTimer(nullptr, 0, 25, RenameTick);
}

// lv.4: Windows' Novo submenu is replaced by our own list.
Entry MakeNewGroup(const Entry& original, int px) {
    bool pt = IsPortuguese();
    Entry group;
    group.kind = Entry::Group;
    group.text = original.text.empty() ? (pt ? L"Novo" : L"New") : original.text;
    group.key = original.key;
    group.glyph = 0xE710;
    group.icon = original.icon;
    for (size_t i = 0; i < ARRAYSIZE(kQuick); i++) {
        Entry c;
        c.kind = Entry::Command;
        c.id = kQuickBase + static_cast<UINT>(i);
        c.text = pt ? kQuick[i].pt : kQuick[i].en;
        c.key = Normalize(c.text);
        c.shortcut = kQuick[i].ext ? kQuick[i].ext : L"";
        c.icon = IconOfType(kQuick[i].ext, px);
        if (!c.icon) c.glyph = kQuick[i].glyph;
        if (i == 0) {
            group.children.push_back(std::move(c));
            Entry sep;
            sep.kind = Entry::Separator;
            group.children.push_back(std::move(sep));
            continue;
        }
        group.children.push_back(std::move(c));
    }
    return group;
}

////////////////////////////////////////////////////////////////////////////////
// lv.3: what the menu was opened on, read from the Explorer view.

Selection ReadSelection(HWND owner) {
    Selection sel;
    for (HWND w = owner; w; w = GetParent(w)) {
        if (ClassIs(w, L"NamespaceTreeControl") || ClassIs(w, L"SysTreeView32")) {
            // The navigation pane only lists folders, drives and libraries.
            sel.known = sel.onlyFolders = sel.firstIsFolder = true;
            return sel;
        }
        if (ClassIs(w, L"SHELLDLL_DefView")) break;
    }
    ComPtr<IShellView> view = ViewFor(owner);
    ComPtr<IFolderView> fv;
    ComPtr<IShellItemArray> items;
    DWORD count = 0;
    if (!view || FAILED(view.As(&fv)) || FAILED(fv->Items(SVGIO_SELECTION, IID_PPV_ARGS(&items))) || !items ||
        FAILED(items->GetCount(&count)) || !count) {
        return sel;
    }
    sel.known = sel.onlyFolders = true;
    for (DWORD i = 0; i < count && i < 512; i++) {
        if (i == 1) sel.title.clear();
        ComPtr<IShellItem> item;
        if (FAILED(items->GetItemAt(i, &item)) || !item) continue;
        SFGAOF attributes = 0;
        item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM, &attributes);
        bool folder = (attributes & SFGAO_FOLDER) && !(attributes & SFGAO_STREAM);
        std::wstring path;
        PWSTR raw = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &raw)) && raw) {
            path = raw;
            CoTaskMemFree(raw);
        }
        if (i == 0) {
            sel.first = path;
            sel.firstIsFolder = folder;
            PWSTR name = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &name)) && name) {
                sel.title = name;
                CoTaskMemFree(name);
            }
        }
        if (!path.empty()) sel.paths.push_back(path);
        if (!folder) {
            sel.onlyFolders = false;
            if (!path.empty()) sel.files.push_back(path);
        }
    }
    if (count > 1) sel.title = std::to_wstring(count) + (IsPortuguese() ? L" itens" : L" items");
    return sel;
}

////////////////////////////////////////////////////////////////////////////////
// lv.3: "Perguntar ao Claude / ao Gemini". Like Magic Pointer: the files go on
// the clipboard, the app opens on a new chat, and once its message box is
// found (UI Automation) and steady, Ctrl+V attaches them. Enter is never sent.

constexpr UINT kAskBase = 0x7F001000;
constexpr int kAskClaude = 0, kAskGemini = 1;

constexpr GUID kClsidCUIAutomation = {0xff48dba4, 0x60ef, 0x4201, {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};
constexpr GUID kClsidCUIAutomation8 = {0xe22ad333, 0xb25f, 0x460c, {0x83, 0xd0, 0x05, 0x81, 0x10, 0x73, 0x95, 0xc9}};
constexpr GUID kIidIUIAutomation = {0x30cbe57d, 0xd9d0, 0x452a, {0xab, 0x13, 0x7a, 0xc5, 0xac, 0x48, 0x25, 0xee}};
constexpr GUID kIidIUIAutomation2 = {0x34723aff, 0x0c9d, 0x49d0, {0x98, 0x96, 0x7a, 0xb5, 0x2d, 0xf8, 0xcd, 0x8a}};

[[clang::no_destroy]] std::thread g_askThread;
std::atomic<bool> g_askCancel{false};

std::wstring AssistantExe(int which) {
    std::wstring exe = Expand(which == kAskClaude ? L"%LOCALAPPDATA%\\AnthropicClaude\\claude.exe"
                                                  : L"%LOCALAPPDATA%\\Google\\Gemini\\Gemini.exe");
    return FileExists(exe) ? exe : std::wstring();
}

std::vector<Entry> MakeAskEntries(const Selection& sel, int px) {
    std::vector<Entry> asks;
    if (!g_settings.askAssistants || sel.files.empty()) return asks;
    bool pt = IsPortuguese();
    for (int which : {kAskClaude, kAskGemini}) {
        std::wstring exe = AssistantExe(which);
        if (exe.empty()) continue;
        Entry e;
        e.kind = Entry::Command;
        e.id = kAskBase + static_cast<UINT>(which);
        e.text = which == kAskClaude ? (pt ? L"Perguntar ao Claude" : L"Ask Claude")
                                     : (pt ? L"Perguntar ao Gemini" : L"Ask Gemini");
        e.key = Normalize(e.text);
        e.icon = CachedExeIcon(exe, px);
        if (!e.icon) e.glyph = 0xE8BD;
        asks.push_back(std::move(e));
    }
    return asks;
}

// lv.18: Windows' "Abrir no Terminal" becomes a submenu: Prompt de comando,
// PowerShell 7, Windows PowerShell, each WSL distro, Git Bash and Developer
// PowerShell (VS), only those installed. All open in Windows Terminal in the
// folder; Shift held on the click opens it as administrator (UAC). Without
// Windows Terminal, each opens in its own console.
constexpr UINT kTermBase = 0x7F004000;
constexpr int kTermMax = 32;

struct TermTarget {
    std::wstring text;
    std::wstring profile;  // A Windows Terminal profile id, or empty.
    std::wstring exe;      // The program (icon; the command line when no profile).
    std::wstring args;     // Its arguments when no profile.
    bool separatorBefore = false;
};

std::wstring TerminalExe() {
    std::wstring wt = Expand(L"%LOCALAPPDATA%\\Microsoft\\WindowsApps\\wt.exe");
    return FileExists(wt) ? wt : std::wstring();
}

// The profiles in Windows Terminal's settings (just their text: is an id there?).
std::wstring TerminalSettings() {
    std::wstring path = Expand(
        L"%LOCALAPPDATA%\\Packages\\Microsoft.WindowsTerminal_8wekyb3d8bbwe\\LocalState\\settings.json");
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0,
                           nullptr);
    if (f == INVALID_HANDLE_VALUE) return {};
    std::string bytes;
    LARGE_INTEGER size{};
    if (GetFileSizeEx(f, &size) && size.QuadPart > 0 && size.QuadPart < (4 << 20)) {
        bytes.resize(static_cast<size_t>(size.QuadPart));
        DWORD got = 0;
        if (!ReadFile(f, bytes.data(), static_cast<DWORD>(bytes.size()), &got, nullptr)) got = 0;
        bytes.resize(got);
    }
    CloseHandle(f);
    std::wstring text(bytes.size(), L'\0');
    text.resize(static_cast<size_t>(
        MultiByteToWideChar(CP_UTF8, 0, bytes.data(), static_cast<int>(bytes.size()), text.data(),
                            static_cast<int>(text.size()))));
    return Lower(text);
}

// WSL distros (not Docker's), from the registry.
std::vector<std::wstring> WslDistros() {
    std::vector<std::wstring> out;
    if (!FileExists(Expand(L"%WINDIR%\\System32\\wsl.exe"))) return out;
    HKEY lxss;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Lxss", 0, KEY_READ, &lxss))
        return out;
    wchar_t sub[128];
    for (DWORD i = 0;; i++) {
        DWORD len = ARRAYSIZE(sub);
        if (RegEnumKeyExW(lxss, i, sub, &len, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
        wchar_t name[128] = {};
        DWORD size = sizeof(name);
        if (RegGetValueW(lxss, sub, L"DistributionName", RRF_RT_REG_SZ, nullptr, name, &size) == ERROR_SUCCESS &&
            name[0] && Lower(name).rfind(L"docker-desktop", 0) != 0)
            out.push_back(name);
    }
    RegCloseKey(lxss);
    return out;
}

std::vector<TermTarget> TerminalTargets() {
    std::vector<TermTarget> out;
    const std::wstring settings = TerminalExe().empty() ? std::wstring() : TerminalSettings();
    auto has = [&](const wchar_t* id) { return settings.find(id) != std::wstring::npos; };
    const std::wstring cmd = Expand(L"%WINDIR%\\System32\\cmd.exe");
    const std::wstring pwsh = Expand(L"%ProgramFiles%\\PowerShell\\7\\pwsh.exe");
    const std::wstring winps = Expand(L"%WINDIR%\\System32\\WindowsPowerShell\\v1.0\\powershell.exe");
    out.push_back({L"Prompt de comando", has(L"{0caa0dad-35be-5f56-a8ff-afceeeaa6101}")
                                             ? L"{0caa0dad-35be-5f56-a8ff-afceeeaa6101}" : L"", cmd, L""});
    if (FileExists(pwsh))
        out.push_back({L"PowerShell 7", has(L"{574e775e-4f2a-5b96-ac1e-a2962a402336}")
                                            ? L"{574e775e-4f2a-5b96-ac1e-a2962a402336}" : L"", pwsh, L"-NoLogo"});
    out.push_back({L"Windows PowerShell", has(L"{61c54bbd-c2c6-5271-96e7-009a87ff44bf}")
                                              ? L"{61c54bbd-c2c6-5271-96e7-009a87ff44bf}" : L"", winps, L"-NoLogo"});
    bool first = true;
    for (const std::wstring& d : WslDistros()) {
        TermTarget t{d + L" (WSL)", L"", Expand(L"%WINDIR%\\System32\\wsl.exe"), L"-d " + d};
        t.separatorBefore = first;
        first = false;
        out.push_back(std::move(t));
    }
    const std::wstring git = Expand(L"%ProgramFiles%\\Git\\bin\\bash.exe");
    if (FileExists(git)) {
        TermTarget t{L"Git Bash", L"", git, L"--login -i"};
        t.separatorBefore = first;
        out.push_back(std::move(t));
    }
    // Developer PowerShell of the newest Visual Studio Windows Terminal knows.
    for (const wchar_t* id : {L"{54c5c029-ed1e-5fa3-89db-743bedc4b84e}" /*VS 18*/,
                              L"{58d96b0f-1f00-5e98-8bd1-be7cd530616b}" /*VS 2022*/}) {
        if (!has(id)) continue;
        TermTarget t{L"Developer PowerShell (VS)", id, winps, L""};
        t.separatorBefore = true;
        out.push_back(std::move(t));
        break;
    }
    if (out.size() > kTermMax) out.resize(kTermMax);
    return out;
}

// A path as one quoted argument: a trailing backslash ("C:\") would escape the
// closing quote, and Windows Terminal reads ';' as a new command.
std::wstring QuoteArg(const std::wstring& path, bool terminal) {
    std::wstring out = L"\"";
    for (wchar_t c : path) {
        if (terminal && c == L';') out += L'\\';
        out += c;
    }
    if (!path.empty() && path.back() == L'\\') out += L'\\';
    return out + L"\"";
}

Entry MakeTerminalGroup(const Entry& windows, const std::vector<TermTarget>& targets, int px) {
    Entry g = windows;
    g.kind = Entry::Group;
    g.id = 0;
    g.sub = nullptr;
    g.hmenu = nullptr;
    g.index = -1;
    g.children.clear();
    for (size_t i = 0; i < targets.size(); i++) {
        if (targets[i].separatorBefore) g.children.push_back(SeparatorEntry());
        Entry e;
        e.kind = Entry::Command;
        e.id = kTermBase + static_cast<UINT>(i);
        e.text = targets[i].text;
        e.key = Normalize(e.text);
        e.icon = CachedExeIcon(targets[i].exe, px);
        if (!e.icon) e.glyph = 0xE756;
        g.children.push_back(std::move(e));
    }
    return g;
}

void OpenTerminal(TermTarget target, std::wstring folder, bool admin) {
    if (folder.empty() || !PathIsDirectoryW(folder.c_str())) return;
    HANDLE h = LvThread(L"Terminal aqui", [target, folder, admin, use = std::make_shared<InUse>()] {
        std::wstring file, params;
        const std::wstring wt = TerminalExe();
        const bool wsl = target.exe.find(L"wsl.exe") != std::wstring::npos;
        if (!wt.empty()) {
            file = wt;
            params = L"-d " + QuoteArg(folder, true);
            if (!target.profile.empty()) {
                params += L" -p " + target.profile;
            } else {
                params += L" --title " + QuoteArg(target.text, true) + L" " + QuoteArg(target.exe, true);
                if (wsl) params += L" --cd " + QuoteArg(folder, true);
                if (!target.args.empty()) params += L" " + target.args;
            }
        } else {
            // An elevated console ignores the working folder, so it goes in the command.
            file = target.exe;
            const bool isCmd = target.exe.find(L"cmd.exe") != std::wstring::npos;
            const bool isPs = target.exe.find(L"powershell") != std::wstring::npos ||
                              target.exe.find(L"pwsh") != std::wstring::npos;
            params = isCmd  ? L"/k cd /d " + QuoteArg(folder, false)
                     : isPs ? L"-NoExit -Command Set-Location -LiteralPath " + QuoteArg(folder, false)
                     : wsl  ? target.args + L" --cd " + QuoteArg(folder, false)
                            : target.args;
        }
        SHELLEXECUTEINFOW info{sizeof(info)};
        info.fMask = SEE_MASK_NOASYNC | SEE_MASK_FLAG_NO_UI;
        info.lpVerb = admin ? L"runas" : L"open";
        info.lpFile = file.c_str();
        info.lpParameters = params.c_str();
        info.lpDirectory = folder.c_str();
        info.nShow = SW_SHOWNORMAL;
        if (!ShellExecuteExW(&info)) Wh_Log(L"terminal: falhou %u (%s %s)", GetLastError(), file.c_str(), params.c_str());
    });
    if (h) CloseHandle(h);
}

// lv.8: "Copiar caminho".
constexpr UINT kCopyBase = 0x7F002000;
enum CopyKind { CopyPath, CopyQuoted, CopyDoubled, CopySlashes, CopyName, CopyStem, CopyFolder, CopyCount };

std::wstring CopyOne(int kind, const std::wstring& path) {
    std::wstring name = PathFindFileNameW(path.c_str());
    switch (kind) {
        case CopyPath:
            return path;
        case CopyQuoted:
            return L"\"" + path + L"\"";
        case CopyDoubled: {
            std::wstring out;
            for (wchar_t c : path) {
                out += c;
                if (c == L'\\') out += L'\\';
            }
            return out;
        }
        case CopySlashes: {
            std::wstring out = path;
            std::replace(out.begin(), out.end(), L'\\', L'/');
            return out;
        }
        case CopyName:
            return name;
        case CopyStem: {
            size_t dot = name.rfind(L'.');
            return dot != std::wstring::npos && dot > 0 ? name.substr(0, dot) : name;
        }
        case CopyFolder: {
            std::wstring folder = path;
            size_t slash = folder.find_last_of(L'\\');
            if (slash != std::wstring::npos) folder.resize(slash == 2 ? 3 : slash);  // "C:\"
            return folder;
        }
    }
    return path;
}

std::wstring CopyText(int kind, const std::vector<std::wstring>& paths) {
    std::wstring text;
    for (size_t i = 0; i < paths.size(); i++) {
        if (i) text += L"\r\n";
        text += CopyOne(kind, paths[i]);
    }
    return text;
}

bool SetClipboardText(HWND owner, const std::wstring& text) {
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t));
    if (!memory) return false;
    if (auto* dst = static_cast<wchar_t*>(GlobalLock(memory))) {
        memcpy(dst, text.c_str(), (text.size() + 1) * sizeof(wchar_t));
        GlobalUnlock(memory);
    }
    bool ok = false;
    for (int attempt = 0; attempt < 10; attempt++) {
        if (!OpenClipboard(owner)) {
            Sleep(20);
            continue;
        }
        ok = EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, memory);
        CloseClipboard();
        break;
    }
    if (!ok) GlobalFree(memory);
    return ok;
}

// The preview on the right: the start and the end of the result.
std::wstring CopyPreview(const std::wstring& text) {
    constexpr size_t kMax = 26;
    if (text.size() <= kMax) return text;
    return text.substr(0, 9) + L"\x2026" + text.substr(text.size() - (kMax - 10));
}

Entry MakeCopyGroup(const Selection& sel) {
    Entry group;
    if (sel.paths.empty()) return group;
    bool pt = IsPortuguese();
    group.kind = Entry::Group;
    group.text = pt ? L"Copiar caminho" : L"Copy path";
    group.key = Normalize(group.text);
    group.glyph = 0xE8C8;
    struct Option { int kind; const wchar_t* pt; const wchar_t* en; wchar_t glyph; };
    static const Option options[] = {
        {CopyPath, L"Caminho", L"Path", 0xE8C8},
        {CopyQuoted, L"Caminho entre aspas", L"Path in quotes", 0xE8C8},
        {CopyDoubled, L"Caminho com \\\\ (código)", L"Path with \\\\ (code)", 0xE943},
        {CopySlashes, L"Caminho com /", L"Path with /", 0xE943},
        {-1, nullptr, nullptr, 0},
        {CopyName, L"Nome", L"Name", 0xE8AC},
        {CopyStem, L"Nome sem extensão", L"Name without extension", 0xE8AC},
        {-1, nullptr, nullptr, 0},
        {CopyFolder, L"Pasta onde está", L"Containing folder", 0xE838},
    };
    const bool several = sel.paths.size() > 1;
    for (const Option& o : options) {
        Entry e;
        if (o.kind < 0) {
            e.kind = Entry::Separator;
            group.children.push_back(std::move(e));
            continue;
        }
        e.kind = Entry::Command;
        e.id = kCopyBase + static_cast<UINT>(o.kind);
        e.text = pt ? o.pt : o.en;
        e.key = Normalize(e.text);
        e.glyph = o.glyph;
        e.shortcut = several ? std::to_wstring(sel.paths.size()) + (pt ? L" linhas" : L" lines")
                             : CopyPreview(CopyOne(o.kind, sel.paths[0]));
        group.children.push_back(std::move(e));
    }
    return group;
}

// "Cor da pasta" (lv.24, idea 71): the folder's icon in another color. The icons are Windows' own folder tinted, one
// .ico per color in %LOCALAPPDATA%\\lv-pastas, and the folder's desktop.ini points to it, as Properties > Personalizar
// does. What the folder had before (Downloads has its own icon) is kept in the same desktop.ini, for Padrão.
constexpr UINT kColorBase = 0x7F002800;
void* volatile g_colorThread = nullptr;
struct FolderColor { const wchar_t* pt; const wchar_t* en; const wchar_t* file; UINT32 rgb; };
constexpr FolderColor kFolderColors[] = {
    {L"Roxo", L"Purple", L"roxo", 0x9152D6},      {L"Azul", L"Blue", L"azul", 0x3E86F0},
    {L"Turquesa", L"Teal", L"turquesa", 0x27A9A5}, {L"Verde", L"Green", L"verde", 0x43A85C},
    {L"Laranja", L"Orange", L"laranja", 0xF07C2C}, {L"Vermelho", L"Red", L"vermelho", 0xDB4650},
    {L"Rosa", L"Pink", L"rosa", 0xE25A9E},         {L"Cinza", L"Gray", L"cinza", 0x8B9099},
};

// Windows' folder at this size, in the color (0: as it is). Premultiplied.
std::shared_ptr<Icon> TintedFolder(int px, UINT32 rgb) {
    HICON hicon = nullptr;
    if (SHDefExtractIconW(Expand(L"%WINDIR%\\System32\\imageres.dll").c_str(), -3, 0, &hicon, nullptr, MAKELONG(px, px)) != S_OK)
        return nullptr;
    auto icon = IconFromHicon(hicon, px);
    if (!icon || !rgb) return icon;
    const float to[3] = {float(rgb >> 16 & 0xFF) / 255.f, float(rgb >> 8 & 0xFF) / 255.f, float(rgb & 0xFF) / 255.f};
    for (UINT32& p : icon->pixels) {
        const float a = float(p >> 24);
        if (a < 1.f) continue;
        // The light of the yellow front is the color itself; lighter goes to white, darker to black.
        const float light = (.299f * float(p >> 16 & 0xFF) + .587f * float(p >> 8 & 0xFF) + .114f * float(p & 0xFF)) / a / .80f;
        UINT32 out = p & 0xFF000000;
        for (int c = 0; c < 3; c++) {
            const float v = light <= 1.f ? to[c] * light : to[c] + (1.f - to[c]) * std::min(1.f, (light - 1.f) * 2.f);
            out |= static_cast<UINT32>(std::lround(std::clamp(v, 0.f, 1.f) * a)) << (16 - 8 * c);
        }
        p = out;
    }
    return icon;
}

std::shared_ptr<Icon> CachedFolderIcon(int px, UINT32 rgb) {
    const std::wstring key = L"lv-cor|" + std::to_wstring(rgb) + L"|" + std::to_wstring(px);
    for (auto& [k, icon] : g_iconCache) {
        if (k == key) return icon;
    }
    auto icon = TintedFolder(px, rgb);
    g_iconCache.push_back({key, icon});
    return icon;
}

Entry MakeColorGroup(const Selection& sel, int px) {
    Entry group;
    if (!g_settings.folderColor || !sel.onlyFolders || sel.paths.empty() || !sel.files.empty()) return group;
    for (const auto& path : sel.paths) {
        if (PathIsRootW(path.c_str())) return group;
    }
    const bool pt = IsPortuguese();
    group.kind = Entry::Group;
    group.text = sel.paths.size() > 1 ? (pt ? L"Cor das pastas" : L"Folder color") : (pt ? L"Cor da pasta" : L"Folder color");
    group.key = Normalize(group.text);
    group.glyph = 0xE790;
    for (UINT i = 0; i <= ARRAYSIZE(kFolderColors); i++) {
        const bool plain = i == ARRAYSIZE(kFolderColors);
        if (plain) group.children.push_back(SeparatorEntry());
        Entry e;
        e.kind = Entry::Command;
        e.id = kColorBase + i;
        e.text = plain ? (pt ? L"Padrão" : L"Default") : (pt ? kFolderColors[i].pt : kFolderColors[i].en);
        e.key = Normalize(e.text);
        e.icon = CachedFolderIcon(px, plain ? 0 : kFolderColors[i].rgb);
        group.children.push_back(std::move(e));
    }
    return group;
}

bool WritePngTo(IWICImagingFactory* wic, Icon& icon, std::vector<BYTE>& out) {
    ComPtr<IStream> stream;
    ComPtr<IWICBitmap> bitmap;
    ComPtr<IWICFormatConverter> straight;
    ComPtr<IWICBitmapEncoder> encoder;
    ComPtr<IWICBitmapFrameEncode> frame;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    const UINT stride = UINT(icon.w) * 4;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)) ||
        FAILED(wic->CreateBitmapFromMemory(icon.w, icon.h, GUID_WICPixelFormat32bppPBGRA, stride, stride * icon.h,
                                           reinterpret_cast<BYTE*>(icon.pixels.data()), &bitmap)) ||
        FAILED(wic->CreateFormatConverter(&straight)) ||
        FAILED(straight->Initialize(bitmap.Get(), format, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) ||
        FAILED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder)) ||
        FAILED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) || FAILED(encoder->CreateNewFrame(&frame, nullptr)) ||
        FAILED(frame->Initialize(nullptr)) || FAILED(frame->SetSize(icon.w, icon.h)) || FAILED(frame->SetPixelFormat(&format)) ||
        FAILED(frame->WriteSource(straight.Get(), nullptr)) || FAILED(frame->Commit()) || FAILED(encoder->Commit()))
        return false;
    HGLOBAL memory = nullptr;
    STATSTG stat{};
    if (FAILED(GetHGlobalFromStream(stream.Get(), &memory)) || FAILED(stream->Stat(&stat, STATFLAG_NONAME))) return false;
    const BYTE* bytes = static_cast<const BYTE*>(GlobalLock(memory));
    if (!bytes) return false;
    out.assign(bytes, bytes + stat.cbSize.QuadPart);
    GlobalUnlock(memory);
    return true;
}

// The .ico of a color, made the first time it is used.
std::wstring FolderColorFile(const FolderColor& color) {
    const std::wstring dir = Expand(L"%LOCALAPPDATA%\\lv-pastas"), path = dir + L"\\" + color.file + L".ico";
    if (FileExists(path)) return path;
    CreateDirectoryW(dir.c_str(), nullptr);
    ComPtr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic)))) return L"";
    constexpr int kSizes[] = {16, 20, 24, 32, 40, 48, 64, 96, 128, 256};
    constexpr WORD n = ARRAYSIZE(kSizes);
    std::vector<BYTE> file(6 + 16 * n), png;
    reinterpret_cast<WORD*>(file.data())[1] = 1;
    reinterpret_cast<WORD*>(file.data())[2] = n;
    for (WORD i = 0; i < n; i++) {
        auto icon = TintedFolder(kSizes[i], color.rgb);
        if (!icon || !WritePngTo(wic.Get(), *icon, png)) return L"";
        const BYTE size = static_cast<BYTE>(kSizes[i]);  // 256 is written as 0.
        const DWORD bytes = static_cast<DWORD>(png.size()), at = static_cast<DWORD>(file.size());
        BYTE* e = file.data() + 6 + 16 * i;
        e[0] = e[1] = size;
        e[4] = 1;
        e[6] = 32;
        memcpy(e + 8, &bytes, 4);
        memcpy(e + 12, &at, 4);
        file.insert(file.end(), png.begin(), png.end());
    }
    const std::wstring made = path + L".novo";
    HANDLE h = CreateFileW(made.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return L"";
    DWORD written = 0;
    const bool ok = WriteFile(h, file.data(), static_cast<DWORD>(file.size()), &written, nullptr) && written == file.size();
    CloseHandle(h);
    return ok && MoveFileExW(made.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) ? path : L"";
}

// Large and medium icons show the folder's preview, which Windows keeps by the path: the old color stayed there however
// the folder changed (P-038). Asking for it once by force throws the kept ones away, in every size.
void ForgetFolderPreview(const std::wstring& folder) {
    ComPtr<IThumbnailCache> cache;
    ComPtr<IShellItem> item;
    ComPtr<ISharedBitmap> bitmap;
    if (FAILED(CoCreateInstance(__uuidof(LocalThumbnailCache), nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&cache))) ||
        FAILED(SHCreateItemFromParsingName(folder.c_str(), nullptr, IID_PPV_ARGS(&item))))
        return;
    cache->GetThumbnail(item.Get(), 256, WTS_FORCEEXTRACTION, &bitmap, nullptr, nullptr);
}

// index: kFolderColors, or one past it for the icon of before.
void ColorFolders(const std::vector<std::wstring>& folders, UINT index) {
    const bool plain = index >= ARRAYSIZE(kFolderColors);
    const std::wstring ours = Expand(L"%LOCALAPPDATA%\\lv-pastas\\"), file = plain ? L"" : FolderColorFile(kFolderColors[index]);
    if (!plain && file.empty()) {
        Wh_Log(L"color: could not make the icon");
        return;
    }
    for (const auto& folder : folders) {
        const std::wstring ini = folder + L"\\desktop.ini";
        wchar_t now[MAX_PATH + 16] = L"", before[MAX_PATH + 16] = L"";
        GetPrivateProfileStringW(L".ShellClassInfo", L"IconResource", L"", now, ARRAYSIZE(now), ini.c_str());
        GetPrivateProfileStringW(L"LvCor", L"Antes", L"", before, ARRAYSIZE(before), ini.c_str());
        const bool colored = _wcsnicmp(now, ours.c_str(), ours.size()) == 0;
        if (plain && !colored) continue;  // Not ours: nothing to take out.
        // The dates stay: folders are sorted by them.
        HANDLE h = CreateFileW(folder.c_str(), FILE_READ_ATTRIBUTES | FILE_WRITE_ATTRIBUTES,
                               FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                               FILE_FLAG_BACKUP_SEMANTICS, nullptr);
        FILETIME made{}, read{}, written{};
        const bool dated = h != INVALID_HANDLE_VALUE && GetFileTime(h, &made, &read, &written);
        std::wstring icon = plain ? before : file;
        int number = 0;
        if (plain && !icon.empty()) number = PathParseIconLocationW(icon.data());
        SHFOLDERCUSTOMSETTINGS settings{sizeof(settings)};
        settings.dwMask = FCSM_ICONFILE;
        settings.pszIconFile = plain && icon.empty() ? nullptr : icon.data();
        settings.iIconIndex = number;
        const HRESULT hr = SHGetSetFolderCustomSettings(&settings, folder.c_str(), FCS_FORCEWRITE);
        if (SUCCEEDED(hr)) {
            if (plain) WritePrivateProfileStringW(L"LvCor", nullptr, nullptr, ini.c_str());
            else if (!colored && now[0]) WritePrivateProfileStringW(L"LvCor", L"Antes", now, ini.c_str());
        }
        if (dated) SetFileTime(h, nullptr, nullptr, &written);
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
        ForgetFolderPreview(folder);
        SHChangeNotify(SHCNE_UPDATEITEM, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, folder.c_str(), nullptr);
        Wh_Log(L"color: %s = %u, hr=0x%08X", folder.c_str(), index, static_cast<unsigned>(hr));
    }
}

void StartColor(std::vector<std::wstring> folders, UINT index) {
    HANDLE thread = LvThread(L"Cor da pasta", [folders = std::move(folders), index] {
        const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        ColorFolders(folders, index);
        if (SUCCEEDED(com)) CoUninitialize();
    });
    if (thread) {
        // The mod can't go while it runs (a few ms): the next one, or the unload, waits for it.
        if (HANDLE old = static_cast<HANDLE>(InterlockedExchangePointer(&g_colorThread, thread))) {
            WaitForSingleObject(old, 5000);
            CloseHandle(old);
        }
    }
}

// "Converter para" (lv.9+). The work runs in lv-convert.exe (its own process,
// so a long video or a stuck Word never holds up explorer); the animation runs
// in explorer through lv-stage.dll (StartStage). Only the formats that make
// sense for every selected file are offered.
constexpr UINT kConvertBase = 0x7F003000;

enum ConvKind { ConvImage, ConvPdf, ConvWord, ConvExcel, ConvSlides, ConvWeb, ConvVideo, ConvAudio, ConvNone };

ConvKind ConvKindOf(const std::wstring& ext) {
    auto in = [&](std::initializer_list<const wchar_t*> list) {
        for (auto x : list)
            if (ext == x) return true;
        return false;
    };
    if (in({L".png", L".jpg", L".jpeg", L".jpe", L".jfif", L".bmp", L".dib", L".gif", L".tif", L".tiff", L".webp",
            L".heic", L".heif", L".avif", L".ico", L".jxr", L".wdp", L".dds"}))
        return ConvImage;
    if (ext == L".pdf") return ConvPdf;
    if (in({L".doc", L".docx", L".docm", L".dot", L".dotx", L".rtf", L".odt", L".txt"})) return ConvWord;
    if (in({L".xls", L".xlsx", L".xlsm", L".xlsb", L".ods", L".csv"})) return ConvExcel;
    if (in({L".ppt", L".pptx", L".pptm", L".pps", L".ppsx", L".odp"})) return ConvSlides;
    if (in({L".html", L".htm", L".mht", L".mhtml", L".svg"})) return ConvWeb;
    if (in({L".mp4", L".m4v", L".mov", L".mkv", L".avi", L".wmv", L".webm", L".3gp", L".3g2", L".ts", L".mts",
            L".m2ts", L".mpg", L".mpeg"}))
        return ConvVideo;
    if (in({L".mp3", L".wav", L".flac", L".m4a", L".aac", L".wma", L".ogg", L".opus", L".aif", L".aiff"}))
        return ConvAudio;
    return ConvNone;
}

// The formats one file converts to; never its own.
std::vector<std::wstring> ConvTargets(const std::wstring& ext) {
    std::vector<std::wstring> all;
    switch (ConvKindOf(ext)) {
        case ConvImage: all = {L"png", L"jpg", L"heic", L"bmp", L"tiff", L"ico", L"pdf", L"fit1920", L"fit1280"}; break;
        case ConvPdf: all = {L"png", L"jpg", L"docx", L"txt", L"pdfsmall"}; break;
        case ConvWord: all = {L"pdf", L"docx", L"txt"}; break;
        case ConvExcel:
        case ConvSlides:
        case ConvWeb: all = {L"pdf"}; break;
        case ConvVideo: all = {L"mp4", L"mp4size25", L"mp4size10", L"gif", L"mp3", L"m4a"}; break;
        case ConvAudio: all = {L"mp3", L"m4a", L"wav"}; break;
        default: break;
    }
    auto same = [&](const std::wstring& t) {
        if (t == L"jpg") return ext == L".jpg" || ext == L".jpeg" || ext == L".jpe" || ext == L".jfif";
        if (t == L"tiff") return ext == L".tif" || ext == L".tiff";
        if (t == L"bmp") return ext == L".bmp" || ext == L".dib";
        return ext == L"." + t;
    };
    all.erase(std::remove_if(all.begin(), all.end(), same), all.end());
    return all;
}

std::wstring ConverterExe() {
    std::wstring exe = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-convert.exe");
    return FileExists(exe) ? exe : std::wstring();
}

Entry MakeConvertGroup(const Selection& sel, std::vector<std::wstring>& targets) {
    Entry group;
    targets.clear();
    if (!g_settings.convert || sel.files.empty() || ConverterExe().empty()) return group;
    bool allImages = true, allVideos = true;
    for (size_t i = 0; i < sel.files.size(); i++) {
        std::wstring ext = Lower(PathFindExtensionW(sel.files[i].c_str()));
        allImages = allImages && ConvKindOf(ext) == ConvImage;
        allVideos = allVideos && ConvKindOf(ext) == ConvVideo;
        std::vector<std::wstring> mine = ConvTargets(ext);
        if (i == 0) {
            targets = mine;
        } else {
            std::erase_if(targets, [&](const std::wstring& t) {
                return std::find(mine.begin(), mine.end(), t) == mine.end();
            });
        }
        if (targets.empty()) break;
    }
    const size_t n = sel.files.size();
    if (allImages && n > 1) targets.push_back(L"pdfmerge");
    if (allVideos && n > 1) targets.push_back(L"vidmerge");
    if (targets.empty()) return group;
    const bool pt = IsPortuguese();
    const ConvKind first = ConvKindOf(Lower(PathFindExtensionW(sel.files[0].c_str())));
    group.kind = Entry::Group;
    group.text = pt ? L"Converter para" : L"Convert to";
    group.key = Normalize(group.text);
    group.glyph = 0xE8AB;
    for (size_t i = 0; i < targets.size(); i++) {
        const std::wstring& t = targets[i];
        Entry e;
        if (t == L"pdfmerge" || t == L"pdfsmall" || t == L"vidmerge" ||
            (t == L"mp4size25" && i > 0) || (t == L"gif" && i > 0 && targets[i - 1] == L"mp4size10") ||
            (t == L"fit1920" && i > 0 && targets[i - 1] != L"fit1920")) {
            Entry sep;
            sep.kind = Entry::Separator;
            group.children.push_back(std::move(sep));
        }
        e.kind = Entry::Command;
        e.id = kConvertBase + static_cast<UINT>(i);
        if (t == L"png") {
            e.text = L"PNG";
            e.shortcut = first == ConvPdf ? (pt ? L"uma por página" : L"one per page") : (pt ? L"sem perdas" : L"lossless");
        } else if (t == L"jpg") {
            e.text = L"JPG";
            e.shortcut = first == ConvPdf ? (pt ? L"uma por página" : L"one per page") : (pt ? L"menor" : L"smaller");
        } else if (t == L"heic") {
            e.text = L"HEIC";
            e.shortcut = pt ? L"metade do tamanho" : L"half the size";
        } else if (t == L"fit1920" || t == L"fit1280") {
            e.text = (pt ? L"Reduzir para " : L"Shrink to ") + t.substr(3) + L" px";
            e.shortcut = pt ? L"mesmo formato" : L"same format";
        } else if (t == L"pdfsmall") {
            e.text = pt ? L"Compactar PDF" : L"Compress PDF";
            e.shortcut = pt ? L"páginas como imagem" : L"pages as images";
        } else if (t == L"gif") {
            e.text = L"GIF";
            e.shortcut = n == 1 ? (pt ? L"escolher o trecho" : L"pick the part") : (pt ? L"até 10 s" : L"up to 10 s");
        } else if (t == L"mp4size25" || t == L"mp4size10") {
            e.text = (pt ? L"Caber em " : L"Fit in ") + t.substr(7) + L" MB";
            e.shortcut = t == L"mp4size25" ? (pt ? L"para e-mail" : L"for email") : (pt ? L"para o Discord" : L"for Discord");
        } else if (t == L"vidmerge") {
            e.text = pt ? L"Juntar vídeos" : L"Join videos";
            e.shortcut = std::to_wstring(n) + (pt ? L" vídeos" : L" videos");

        } else if (t == L"bmp") {
            e.text = L"BMP";
        } else if (t == L"tiff") {
            e.text = L"TIFF";
            e.shortcut = pt ? L"sem perdas" : L"lossless";
        } else if (t == L"ico") {
            e.text = L"ICO";
            e.shortcut = pt ? L"ícone" : L"icon";
        } else if (t == L"pdf") {
            e.text = L"PDF";
            if (allImages && n > 1) e.shortcut = pt ? L"um por imagem" : L"one per image";
        } else if (t == L"pdfmerge") {
            e.text = pt ? L"Juntar em um PDF" : L"Combine into one PDF";
            e.shortcut = std::to_wstring(n) + (pt ? L" páginas" : L" pages");
        } else if (t == L"docx") {
            e.text = L"Word (DOCX)";
        } else if (t == L"txt") {
            e.text = pt ? L"Texto (TXT)" : L"Text (TXT)";
        } else if (t == L"mp4") {
            e.text = L"MP4";
            e.shortcut = L"H.264 · GPU";
        } else if (t == L"mp3") {
            e.text = L"MP3";
            e.shortcut = pt ? L"áudio" : L"audio";
        } else if (t == L"m4a") {
            e.text = L"M4A";
            e.shortcut = pt ? L"áudio AAC" : L"AAC audio";
        } else if (t == L"wav") {
            e.text = L"WAV";
            e.shortcut = pt ? L"sem perdas" : L"lossless";
        }
        e.glyph = (t == L"mp4" || t.starts_with(L"mp4size") || t == L"vidmerge") ? 0xE714
                  : (t == L"mp3" || t == L"m4a" || t == L"wav") ? 0xE8D6
                  : (t == L"pdf" || t == L"pdfmerge" || t == L"pdfsmall" || t == L"docx" || t == L"txt") ? 0xE8A5
                  : (t == L"fit1920" || t == L"fit1280") ? 0xE740
                                                                                      : 0xE91B;
        e.key = Normalize(e.text);
        group.children.push_back(std::move(e));
    }
    // A janela do lv-convert com formato, tamanho, qualidade, DPI e pasta.
    Entry sep, more;
    sep.kind = Entry::Separator;
    group.children.push_back(std::move(sep));
    more.kind = Entry::Command;
    more.id = kConvertBase + static_cast<UINT>(targets.size());
    more.text = pt ? L"Mais opções…" : L"More options…";
    more.key = Normalize(more.text);
    more.glyph = 0xE713;
    group.children.push_back(std::move(more));
    targets.push_back(L"options");
    return group;
}

// lv.13: "Extrair aqui" (archives) and "Compactar em .zip" (any files or
// folders), done by lv-convert with tar.exe and shown with the same animation.
// They share the convert ids: their targets go after the "Converter para" ones.
bool IsArchive(const std::wstring& path) {
    const std::wstring e = Lower(PathFindExtensionW(path.c_str()));
    for (auto x : {L".zip", L".7z", L".rar", L".tar", L".gz", L".tgz", L".bz2", L".tbz2", L".xz", L".txz", L".cab",
                   L".iso"})
        if (e == x) return true;
    return false;
}

std::vector<Entry> MakeArchiveEntries(const Selection& sel, std::vector<std::wstring>& targets) {
    std::vector<Entry> out;
    if (!g_settings.convert || sel.paths.empty() || ConverterExe().empty()) return out;
    const bool pt = IsPortuguese();
    bool allArchives = sel.files.size() == sel.paths.size();
    for (const auto& f : sel.files) allArchives = allArchives && IsArchive(f);
    auto add = [&](const std::wstring& target, const wchar_t* ptText, const wchar_t* enText, wchar_t glyph) {
        Entry e;
        e.kind = Entry::Command;
        e.id = kConvertBase + static_cast<UINT>(targets.size());
        e.text = pt ? ptText : enText;
        e.key = Normalize(e.text);
        e.glyph = glyph;
        targets.push_back(target);
        out.push_back(std::move(e));
    };
    if (allArchives) add(L"unzip", L"Extrair aqui", L"Extract here", 0xE838);
    if (!(allArchives && sel.paths.size() == 1 && Lower(PathFindExtensionW(sel.paths[0].c_str())) == L".zip"))
        add(L"zip", L"Compactar em .zip", L"Compress to .zip", 0xE7B8);
    return out;
}

// lv.15: "Ferramentas", done by lv-convert (converter/tools/): a glass card in
// the middle of the screen, drawn inside explorer like the conversions. Each
// item shows only where it makes sense. Their targets go after the convert and
// archive ones (same id range) and they all take ss.toolPaths.
bool IsToolTarget(const std::wstring& t) {
    return InList(t, {L"locks", L"rename", L"strip", L"trim", L"organize", L"dupes", L"mark"});
}

bool IsStripImage(const std::wstring& path) {
    const std::wstring e = Lower(PathFindExtensionW(path.c_str()));
    return InList(e, {L".jpg", L".jpeg", L".jpe", L".jfif", L".png", L".webp", L".heic", L".heif", L".tif", L".tiff"});
}

Entry ToolEntry(std::vector<std::wstring>& targets, const std::wstring& target, const wchar_t* text,
                const wchar_t* shortcut, wchar_t glyph) {
    Entry e;
    e.kind = Entry::Command;
    e.id = kConvertBase + static_cast<UINT>(targets.size());
    e.text = text;
    if (shortcut) e.shortcut = shortcut;
    e.key = Normalize(e.text);
    e.glyph = glyph;
    targets.push_back(target);
    return e;
}

Entry ToolsGroup(std::vector<Entry> children) {
    Entry group;
    if (children.empty()) return group;
    group.kind = Entry::Group;
    group.text = IsPortuguese() ? L"Ferramentas" : L"Tools";
    group.key = Normalize(group.text);
    group.glyph = 0xE90F;
    group.children = std::move(children);
    return group;
}

// Selected items.
Entry MakeToolsGroup(const Selection& sel, std::vector<std::wstring>& targets) {
    if (!g_settings.tools || sel.paths.empty() || ConverterExe().empty()) return Entry{};
    const bool pt = IsPortuguese();
    const size_t n = sel.paths.size();
    const bool allFiles = sel.files.size() == n;
    bool allPhotos = allFiles, allImages = allFiles;
    for (const auto& f : sel.files) {
        allPhotos = allPhotos && IsStripImage(f);
        allImages = allImages && ConvKindOf(Lower(PathFindExtensionW(f.c_str()))) == ConvImage;
    }
    const bool oneVideo =
        allFiles && n == 1 && ConvKindOf(Lower(PathFindExtensionW(sel.files[0].c_str()))) == ConvVideo;
    const bool oneFolder = n == 1 && sel.firstIsFolder && sel.files.empty() && !PathIsRootW(sel.paths[0].c_str());
    const bool anyFolder = sel.files.size() < n;
    std::vector<Entry> c;
    const bool oneDrive = n == 1 && PathIsRootW(sel.paths[0].c_str());  // Lista as alças abertas no disco.
    c.push_back(ToolEntry(targets, L"locks",
                          oneDrive ? (pt ? L"Quem está usando o disco?" : L"Who is using the drive?")
                                   : (pt ? L"Quem está usando?" : L"Who is using it?"),
                          nullptr, 0xE72E));
    if (n >= 2) c.push_back(ToolEntry(targets, L"rename", pt ? L"Renomear em lote…" : L"Batch rename…", nullptr, 0xE8AC));
    if (allPhotos)
        c.push_back(ToolEntry(targets, L"strip", pt ? L"Limpar dados da foto" : L"Remove photo data",
                              pt ? L"cópia sem GPS" : L"copy without GPS", 0xEA18));
    if (allImages)
        c.push_back(ToolEntry(targets, L"mark", pt ? L"Marca d'água…" : L"Watermark…",
                              pt ? L"texto e borda" : L"text and border", 0xE70F));
    if (oneVideo) c.push_back(ToolEntry(targets, L"trim", pt ? L"Cortar vídeo…" : L"Trim video…", nullptr, 0xE8C6));
    if (oneFolder) c.push_back(ToolEntry(targets, L"organize", pt ? L"Organizar pasta" : L"Organize folder", nullptr, 0xE8B7));
    if (anyFolder || n >= 2)
        c.push_back(ToolEntry(targets, L"dupes", pt ? L"Achar duplicados" : L"Find duplicates", nullptr, 0xE8C8));
    return ToolsGroup(std::move(c));
}

// The folder's background menu: the folder itself.
Entry MakeFolderToolsGroup(const std::wstring& folder, std::vector<std::wstring>& targets) {
    if (!g_settings.tools || folder.empty() || ConverterExe().empty()) return Entry{};
    const bool pt = IsPortuguese();
    std::vector<Entry> c;
    if (!PathIsRootW(folder.c_str()))
        c.push_back(ToolEntry(targets, L"organize", pt ? L"Organizar esta pasta" : L"Organize this folder", nullptr, 0xE8B7));
    c.push_back(ToolEntry(targets, L"dupes", pt ? L"Achar duplicados aqui" : L"Find duplicates here", nullptr, 0xE8C8));
    return ToolsGroup(std::move(c));
}

// lv-convert started in advance when "Converter para" opens, so the GPU driver
// is already loaded when a format is clicked; the order then goes in a file.
struct WarmConverter {
    HANDLE event = nullptr, process = nullptr;
    std::wstring name;
};

void WarmConvert(WarmConverter& w) {
    if (w.event) return;
    std::wstring exe = ConverterExe();
    if (exe.empty()) return;
    w.name = L"lv-convert-warm-" + std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64());
    w.event = CreateEventW(nullptr, TRUE, FALSE, (L"Local\\" + w.name).c_str());
    if (!w.event) return;
    std::wstring cmd = L"\"" + exe + L"\" --warm " + w.name + L" " + std::to_wstring(GetCurrentProcessId());
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        w.process = pi.hProcess;
    } else {
        CloseHandle(w.event);
        w.event = nullptr;
    }
}

// Releases the waiting process: with no order file it just exits.
void FinishWarm(WarmConverter& w) {
    if (w.event) {
        SetEvent(w.event);
        CloseHandle(w.event);
        w.event = nullptr;
    }
    if (w.process) {
        CloseHandle(w.process);
        w.process = nullptr;
    }
}

// lv.12: the animation runs here, inside explorer, from lv-stage.dll (built
// with lv-convert). DWM accepts only 30 updates a second from a process that
// doesn't own the foreground window, and when a conversion starts the
// foreground is explorer, so a separate process could never reach 180 Hz.
// lv-convert still does the conversion itself, in its own process, and
// reports its progress through shared memory. Each run loads a fresh copy of
// the DLL: its own globals (two conversions at once) and the original stays
// replaceable by tools/build-converter.sh.
struct StageJob {
    std::wstring dll, cmd;
    HMODULE self = nullptr;
};

DWORD WINAPI StageThread(void* param) {
    StageJob* job = static_cast<StageJob*>(param);
    HMODULE self = job->self;
    if (HMODULE m = LoadLibraryW(job->dll.c_str())) {
        using RunFn = int (*)(const wchar_t*);
        if (auto run = reinterpret_cast<RunFn>(GetProcAddress(m, "LvStageRun"))) run(job->cmd.c_str());
        else Wh_Log(L"converter: LvStageRun missing");
        FreeLibrary(m);
    } else {
        Wh_Log(L"converter: LoadLibrary(stage) failed %lu", GetLastError());
    }
    DeleteFileW(job->dll.c_str());  // Still loaded by a helper thread: the next run cleans it.
    delete job;
    // The thread held a reference to this mod, so disabling it mid-animation is safe.
    FreeLibraryAndExitThread(self, 0);
    return 0;
}

bool StartStage(WarmConverter& w, const std::vector<std::wstring>& args) {
    std::wstring dll = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll");
    if (!FileExists(dll)) return false;
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    const std::wstring dir = std::wstring(temp) + L"lv-stage\\";
    CreateDirectoryW(dir.c_str(), nullptr);
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((dir + L"lv-stage-*.dll").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do DeleteFileW((dir + fd.cFileName).c_str());  // Copies still in use stay.
        while (FindNextFileW(find, &fd));
        FindClose(find);
    }
    const std::wstring copy = dir + L"lv-stage-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                              std::to_wstring(GetTickCount64()) + L".dll";
    if (!CopyFileW(dll.c_str(), copy.c_str(), FALSE)) return false;
    // Flags first, then the target (or --options) and the list: args ends with those two.
    std::wstring cmd;
    auto add = [&](const std::wstring& a) { cmd += L"\"" + a + L"\" "; };
    for (size_t i = 0; i + 2 < args.size(); i++) add(args[i]);
    const bool handoff = w.event && w.process && WaitForSingleObject(w.process, 0) == WAIT_TIMEOUT;
    if (handoff) {
        // The waiting lv-convert goes to the stage, which gives it the order.
        add(L"--handoff");
        add(w.name);
        add(std::to_wstring(reinterpret_cast<UINT_PTR>(w.event)));
        add(std::to_wstring(reinterpret_cast<UINT_PTR>(w.process)));
    }
    for (size_t i = args.size() - 2; i < args.size(); i++) add(args[i]);
    auto job = new StageJob{copy, cmd};
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&StageThread), &job->self);
    HANDLE h = CreateThread(nullptr, 0, StageThread, job, 0, nullptr);
    if (!h) {
        if (job->self) FreeLibrary(job->self);
        DeleteFileW(copy.c_str());
        delete job;
        return false;
    }
    CloseHandle(h);
    if (handoff) {
        // The stage owns these handles now.
        w.event = nullptr;
        w.process = nullptr;
    }
    return true;
}

// `at` is where the menu was opened (the clicked item) and `owner` its window:
// the files fly from there and the new ones land back in it.
void StartConvert(WarmConverter& w, const std::wstring& target, const std::vector<std::wstring>& files, POINT at,
                  HWND owner) {
    std::wstring exe = ConverterExe();
    if (exe.empty() || files.empty()) return;
    // The list goes in a file (lv-convert deletes it): many paths would not
    // fit on a command line.
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    std::wstring list = std::wstring(temp) + L"lv-convert-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                        std::to_wstring(GetTickCount64()) + L".txt";
    std::wstring text = L"\xFEFF";
    for (const auto& f : files) text += f + L"\r\n";
    HANDLE h = CreateFileW(list.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD wrote = 0;
    WriteFile(h, text.data(), static_cast<DWORD>(text.size() * sizeof(wchar_t)), &wrote, nullptr);
    CloseHandle(h);
    const std::vector<std::wstring> args = {L"--at", std::to_wstring(at.x) + L"," + std::to_wstring(at.y), L"--from",
                                            std::to_wstring(reinterpret_cast<UINT_PTR>(GetAncestor(owner, GA_ROOT))),
                                            target == L"options" ? L"--options" : target, L"@" + list};
    if (StartStage(w, args)) return;
    if (w.event && w.process && WaitForSingleObject(w.process, 0) == WAIT_TIMEOUT) {
        // The waiting process takes the order: one argument per line.
        std::wstring order = L"\xFEFF";
        for (const auto& a : args) order += a + L"\r\n";
        std::wstring file = std::wstring(temp) + w.name + L".args";
        HANDLE f = CreateFileW(file.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            DWORD n = 0;
            WriteFile(f, order.data(), static_cast<DWORD>(order.size() * sizeof(wchar_t)), &n, nullptr);
            CloseHandle(f);
            AllowSetForegroundWindow(GetProcessId(w.process));  // "Mais opções…" opens in front.
            FinishWarm(w);
            return;
        }
    }
    std::wstring cmd = L"\"" + exe + L"\"";
    for (const auto& a : args) cmd += L" \"" + a + L"\"";
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    } else {
        Wh_Log(L"converter: CreateProcess failed %lu", GetLastError());
        DeleteFileW(list.c_str());
    }
}

// lv.21: Alt+F4 on the desktop (or the taskbar) calls shell32's ExitWindowsDialog (ordinal 60): the old
// "Shut Down Windows" box. It becomes the glass card `power` of lv-stage (Desligar, Reiniciar, Suspender,
// Bloquear). lv.22: with an update waiting for the restart the card itself offers to install it (before, the
// hook left Windows' own box for that).
using ExitWindowsDialog_t = void(WINAPI*)(HWND);
ExitWindowsDialog_t ExitWindowsDialog_Original;

HWND OpenPowerCard() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            wchar_t cls[32] = {}, title[32] = {};
            if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, 32) && !wcscmp(cls, L"LvConvertTool") &&
                InternalGetWindowText(h, title, 32) && !wcscmp(title, L"Desligar") && IsWindowVisible(h)) {
                *reinterpret_cast<HWND*>(l) = h;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

void WINAPI ExitWindowsDialog_Hook(HWND owner) {
    if (g_settings.powerCard) {
        if (HWND open = OpenPowerCard()) {
            SetForegroundWindow(open);
            return;
        }
        WarmConverter none;
        wchar_t windir[MAX_PATH] = {};
        GetWindowsDirectoryW(windir, MAX_PATH);
        if (StartStage(none, {L"power", windir})) return;
        Wh_Log(L"power: lv-stage.dll missing, Windows' box instead");
    }
    ExitWindowsDialog_Original(owner);
}

std::wstring ProcessNameOf(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    std::wstring name;
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t buffer[MAX_PATH];
        DWORD n = ARRAYSIZE(buffer);
        if (QueryFullProcessImageNameW(process, 0, buffer, &n)) name = Lower(PathFindFileNameW(buffer));
        CloseHandle(process);
    }
    return name;
}

bool CopyFilesToClipboard(HWND owner, const std::vector<std::wstring>& files) {
    size_t chars = 1;
    for (const auto& f : files) chars += f.size() + 1;
    HGLOBAL drop = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, sizeof(DROPFILES) + chars * sizeof(wchar_t));
    if (!drop) return false;
    if (auto* d = static_cast<DROPFILES*>(GlobalLock(drop))) {
        d->pFiles = sizeof(DROPFILES);
        d->fWide = TRUE;
        auto* names = reinterpret_cast<wchar_t*>(reinterpret_cast<BYTE*>(d) + sizeof(DROPFILES));
        for (const auto& f : files) {
            memcpy(names, f.data(), f.size() * sizeof(wchar_t));
            names += f.size() + 1;
        }
        GlobalUnlock(drop);
    }
    HGLOBAL effect = GlobalAlloc(GMEM_MOVEABLE, sizeof(DWORD));
    if (effect) {
        if (auto* v = static_cast<DWORD*>(GlobalLock(effect))) {
            *v = DROPEFFECT_COPY;
            GlobalUnlock(effect);
        }
    }
    bool ok = false;
    for (int attempt = 0; attempt < 10; attempt++) {
        if (!OpenClipboard(owner)) {
            Sleep(20);
            continue;
        }
        if (EmptyClipboard() && SetClipboardData(CF_HDROP, drop)) {
            drop = nullptr;
            ok = true;
            UINT format = RegisterClipboardFormatW(L"Preferred DropEffect");
            if (effect && format && SetClipboardData(format, effect)) effect = nullptr;
        }
        CloseClipboard();
        break;
    }
    if (drop) GlobalFree(drop);
    if (effect) GlobalFree(effect);
    return ok;
}

std::wstring StripScheme(const std::wstring& url) {
    std::wstring v = Lower(url);
    while (!v.empty() && iswspace(v.front())) v.erase(v.begin());
    while (!v.empty() && iswspace(v.back())) v.pop_back();
    if (v.rfind(L"https://", 0) == 0) v.erase(0, 8);
    return v;
}

// A new, empty chat: claude.ai/new, or Gemini's .../app with nothing after.
bool IsNewChatUrl(int which, const std::wstring& url) {
    std::wstring v = StripScheme(url);
    if (which == kAskClaude) {
        const std::wstring page = L"claude.ai/new";
        return v.rfind(page, 0) == 0 &&
               (v.size() == page.size() || v[page.size()] == L'/' || v[page.size()] == L'?' || v[page.size()] == L'#');
    }
    size_t cut = v.find_first_of(L"?#");
    if (cut != std::wstring::npos) v.resize(cut);
    while (!v.empty() && v.back() == L'/') v.pop_back();
    const std::wstring host = L"gemini.google.com/";
    if (v.rfind(host, 0) != 0) return false;
    std::wstring rest = v.substr(host.size());
    if (rest.rfind(L"u/", 0) == 0) {
        size_t i = 2;
        while (i < rest.size() && iswdigit(rest[i])) i++;
        if (i == 2 || i >= rest.size() || rest[i] != L'/') return false;
        rest = rest.substr(i + 1);
    }
    return rest == L"app";
}

std::wstring UiaString(IUIAutomationElement* element, PROPERTYID property, bool cached) {
    VARIANT value;
    VariantInit(&value);
    std::wstring text;
    HRESULT hr = cached ? element->GetCachedPropertyValue(property, &value)
                        : element->GetCurrentPropertyValue(property, &value);
    if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal) text.assign(value.bstrVal, SysStringLen(value.bstrVal));
    VariantClear(&value);
    return text;
}

ComPtr<IUIAutomationElement> ContainingDocument(IUIAutomationTreeWalker* walker, IUIAutomationElement* element) {
    ComPtr<IUIAutomationElement> current = element;
    for (int depth = 0; depth < 32 && current; depth++) {
        CONTROLTYPEID type = 0;
        if (SUCCEEDED(current->get_CurrentControlType(&type)) && type == UIA_DocumentControlTypeId) return current;
        ComPtr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(current.Get(), &parent))) break;
        current = std::move(parent);
    }
    return nullptr;
}

std::wstring RuntimeKey(IUIAutomationElement* element) {
    SAFEARRAY* id = nullptr;
    if (FAILED(element->GetRuntimeId(&id)) || !id) return {};
    LONG first = 0, last = -1;
    std::wstring key;
    int* values = nullptr;
    if (SUCCEEDED(SafeArrayGetLBound(id, 1, &first)) && SUCCEEDED(SafeArrayGetUBound(id, 1, &last)) &&
        SUCCEEDED(SafeArrayAccessData(id, reinterpret_cast<void**>(&values)))) {
        for (LONG i = 0; i <= last - first; i++) key += std::to_wstring(values[i]) + L".";
        SafeArrayUnaccessData(id);
    }
    SafeArrayDestroy(id);
    return key;
}

// The app's message box on its new chat page (Magic Pointer's rules: the
// composer is an Edit named "Prompt"/after the app, ProseMirror or ql-editor).
ComPtr<IUIAutomationElement> FindComposer(IUIAutomation* uia, HWND window, int which, bool& verified,
                                          bool& sawDocument) {
    verified = sawDocument = false;
    ComPtr<IUIAutomationElement> root;
    ComPtr<IUIAutomationTreeWalker> walker;
    ComPtr<IUIAutomationCondition> editCondition, documentCondition;
    ComPtr<IUIAutomationCacheRequest> cache;
    VARIANT type;
    VariantInit(&type);
    type.vt = VT_I4;
    if (FAILED(uia->ElementFromHandle(window, &root)) || !root || FAILED(uia->get_ControlViewWalker(&walker)) ||
        !walker || FAILED(uia->CreateCacheRequest(&cache))) {
        return nullptr;
    }
    type.lVal = UIA_EditControlTypeId;
    if (FAILED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId, type, &editCondition))) return nullptr;
    type.lVal = UIA_DocumentControlTypeId;
    if (FAILED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId, type, &documentCondition))) return nullptr;
    for (PROPERTYID property : {UIA_NamePropertyId, UIA_ClassNamePropertyId, UIA_ValueValuePropertyId,
                                UIA_IsOffscreenPropertyId, UIA_IsEnabledPropertyId,
                                UIA_IsKeyboardFocusablePropertyId}) {
        cache->AddProperty(property);
    }
    ComPtr<IUIAutomationElementArray> documents;
    if (SUCCEEDED(root->FindAllBuildCache(TreeScope_Descendants, documentCondition.Get(), cache.Get(), &documents)) &&
        documents) {
        int count = 0;
        documents->get_Length(&count);
        sawDocument = count > 0;
        for (int i = 0; i < std::min(count, 64); i++) {
            ComPtr<IUIAutomationElement> document;
            BOOL offscreen = TRUE;
            if (SUCCEEDED(documents->GetElement(i, &document)) && document &&
                SUCCEEDED(document->get_CachedIsOffscreen(&offscreen)) && !offscreen &&
                IsNewChatUrl(which, UiaString(document.Get(), UIA_ValueValuePropertyId, true))) {
                verified = true;
            }
        }
    }
    ComPtr<IUIAutomationElementArray> edits;
    if (FAILED(root->FindAllBuildCache(TreeScope_Descendants, editCondition.Get(), cache.Get(), &edits)) || !edits) {
        return nullptr;
    }
    int count = 0;
    edits->get_Length(&count);
    ComPtr<IUIAutomationElement> best;
    int bestScore = 0;
    bool tied = false;
    for (int i = 0; i < std::min(count, 128); i++) {
        ComPtr<IUIAutomationElement> edit;
        if (FAILED(edits->GetElement(i, &edit)) || !edit) continue;
        BOOL offscreen = TRUE, enabled = FALSE, focusable = FALSE;
        edit->get_CachedIsOffscreen(&offscreen);
        edit->get_CachedIsEnabled(&enabled);
        edit->get_CachedIsKeyboardFocusable(&focusable);
        if (offscreen || !enabled || !focusable) continue;
        const std::wstring name = Lower(UiaString(edit.Get(), UIA_NamePropertyId, true));
        const std::wstring cls = Lower(UiaString(edit.Get(), UIA_ClassNamePropertyId, true));
        if (name.find(L"search") != std::wstring::npos || name.find(L"pesquis") != std::wstring::npos) continue;
        const bool claude = which == kAskClaude;
        int score = name.find(claude ? L"claude" : L"gemini") != std::wstring::npos ? 30
                    : name.find(L"prompt") != std::wstring::npos                     ? 20
                    : cls.find(claude ? L"prosemirror" : L"ql-editor") != std::wstring::npos ? 20
                                                                                             : 0;
        if (!score) continue;
        auto document = ContainingDocument(walker.Get(), edit.Get());
        if (!document) continue;
        const std::wstring address = UiaString(document.Get(), UIA_ValueValuePropertyId, false);
        if (address.empty() || !IsNewChatUrl(which, address)) continue;
        verified = true;
        if (score > bestScore) {
            bestScore = score;
            best = std::move(edit);
            tied = false;
        } else if (score == bestScore) {
            tied = true;
        }
    }
    return tied ? nullptr : best;
}

void SendChord(std::initializer_list<WORD> keys) {
    std::vector<INPUT> inputs;
    for (WORD k : keys) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = k;
        inputs.push_back(in);
    }
    for (auto it = keys.end(); it != keys.begin();) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wVk = *--it;
        in.ki.dwFlags = KEYEVENTF_KEYUP;
        inputs.push_back(in);
    }
    SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
}

struct AppWindowSearch {
    std::wstring process;
    HWND found = nullptr;
};

BOOL CALLBACK FindAppWindowProc(HWND hwnd, LPARAM param) {
    auto* search = reinterpret_cast<AppWindowSearch*>(param);
    if (IsWindowVisible(hwnd) && !GetWindow(hwnd, GW_OWNER) && GetWindowTextLengthW(hwnd) > 0 &&
        !(GetWindowLongW(hwnd, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) && ProcessNameOf(hwnd) == search->process) {
        search->found = hwnd;
        return FALSE;
    }
    return TRUE;
}

bool ModifiersUp() {
    for (int vk : {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN}) {
        if (GetAsyncKeyState(vk) & 0x8000) return false;
    }
    return true;
}

void AskMain(int which, std::wstring process, DWORD clipboard) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return;
    {
        ComPtr<IUIAutomation> uia;
        if (FAILED(CoCreateInstance(kClsidCUIAutomation8, nullptr, CLSCTX_INPROC_SERVER, kIidIUIAutomation,
                                    reinterpret_cast<void**>(uia.GetAddressOf())))) {
            CoCreateInstance(kClsidCUIAutomation, nullptr, CLSCTX_INPROC_SERVER, kIidIUIAutomation,
                             reinterpret_cast<void**>(uia.GetAddressOf()));
        }
        ComPtr<IUIAutomation2> uia2;
        if (uia && SUCCEEDED(uia->QueryInterface(kIidIUIAutomation2, reinterpret_cast<void**>(uia2.GetAddressOf())))) {
            uia2->put_ConnectionTimeout(700);
            uia2->put_TransactionTimeout(700);
        }
        const ULONGLONG start = GetTickCount64();
        ULONGLONG lastPush = start, steadySince = 0;
        int pushes = 0, pasteTries = 0;
        bool newChatAsked = false;
        std::wstring steadyKey;
        while (uia && !g_askCancel && GetTickCount64() - start < 25000) {
            const ULONGLONG now = GetTickCount64();
            HWND fg = GetForegroundWindow();
            if (!fg || ProcessNameOf(fg) != process) {
                steadyKey.clear();
                if (pushes < 6 && now - start > 1200 && now - lastPush > 700) {
                    lastPush = now;
                    pushes++;
                    AppWindowSearch search{process};
                    EnumWindows(FindAppWindowProc, reinterpret_cast<LPARAM>(&search));
                    if (search.found) {
                        if (IsIconic(search.found)) ShowWindow(search.found, SW_RESTORE);
                        SetForegroundWindow(search.found);
                    }
                }
                Sleep(100);
                continue;
            }
            bool verified = false, sawDocument = false;
            ComPtr<IUIAutomationElement> composer = FindComposer(uia.Get(), fg, which, verified, sawDocument);
            // Gemini's app reopens on its last conversation: its new chat
            // shortcut is asked once.
            if (which == kAskGemini && !verified && sawDocument && !newChatAsked && now - start > 600 &&
                ModifiersUp()) {
                newChatAsked = true;
                SendChord({VK_CONTROL, VK_SHIFT, 'O'});
            }
            std::wstring key = composer ? RuntimeKey(composer.Get()) : std::wstring();
            if (key.empty() || key != steadyKey) {
                steadyKey = key;
                steadySince = now;
                Sleep(100);
                continue;
            }
            if (now - steadySince < 800) {
                Sleep(100);
                continue;
            }
            if (GetClipboardSequenceNumber() != clipboard) break;  // Something else was copied since.
            bool focused = false;
            if (SUCCEEDED(composer->SetFocus())) {
                for (int i = 0; i < 8 && !focused; i++) {
                    ComPtr<IUIAutomationElement> current;
                    BOOL same = FALSE;
                    focused = SUCCEEDED(uia->GetFocusedElement(&current)) && current &&
                              SUCCEEDED(uia->CompareElements(composer.Get(), current.Get(), &same)) && same;
                    if (!focused) Sleep(50);
                }
            }
            if (focused && GetForegroundWindow() == fg && ModifiersUp()) {
                SendChord({VK_CONTROL, 'V'});
                break;
            }
            if (++pasteTries >= 3) break;
            steadySince = GetTickCount64();
        }
    }
    CoUninitialize();
}

void StopAsk() {
    g_askCancel = true;
    if (g_askThread.joinable()) g_askThread.join();
}

void StartAsk(HWND owner, int which, const std::vector<std::wstring>& files) {
    std::wstring exe = AssistantExe(which);
    if (exe.empty() || files.empty() || !CopyFilesToClipboard(owner, files)) return;
    DWORD clipboard = GetClipboardSequenceNumber();
    StopAsk();
    bool launched = which == kAskClaude &&
                    reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", L"claude://claude.ai/new", nullptr,
                                                            nullptr, SW_SHOWNORMAL)) > 32;
    if (!launched) {
        launched = reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", exe.c_str(), nullptr, nullptr,
                                                           SW_SHOWNORMAL)) > 32;
    }
    if (!launched) return;
    g_askCancel = false;
    g_askThread = std::thread(AskMain, which, Lower(PathFindFileNameW(exe.c_str())), clipboard);
}

////////////////////////////////////////////////////////////////////////////////
// The menu session: a modal loop like TrackPopupMenu's.

struct Session {
    HWND owner = nullptr;
    UINT flags = 0;
    bool notify = true;
    std::vector<std::unique_ptr<Popup>> stack;
    std::vector<HMENU> initialized;
    RECT bounds{};
    bool done = false;
    UINT result = 0;
    double holdMs = 0;  // Flash before closing.
    bool sawButtonDown = false;
    POINT lastPt{-1, -1};
    ComPtr<IShellView> view;  // For "Novo arquivo rápido".
    std::wstring folder;
    std::vector<std::wstring> askFiles;  // For "Perguntar ao Claude / ao Gemini".
    RECT picked{};  // The chosen row's icon on screen (the Novo flight starts there).
    std::vector<std::wstring> copyPaths;  // For "Copiar caminho".
    std::vector<std::wstring> colorPaths;  // For "Cor da pasta".
    std::vector<std::wstring> convertFiles, convertTargets;  // For "Converter para".
    std::vector<std::wstring> zipPaths;                      // "Compactar em .zip" takes folders too.
    std::vector<std::wstring> toolPaths;                     // "Ferramentas": the items, or the folder.
    WarmConverter warm;  // lv-convert waiting since "Converter para" opened.
    std::wstring termFolder;          // "Abrir no Terminal".
    std::vector<TermTarget> terms;
    bool chosenWithShift = false;
};

std::atomic<Session*> g_session{nullptr};

bool OpenSubmenu(Session& ss, size_t level, int index) {
    // Close anything deeper first; it fades while the new one slides in.
    while (ss.stack.size() > level + 1) {
        FadeAway(std::move(ss.stack.back()));
        ss.stack.pop_back();
    }
    Popup& parent = *ss.stack[level];
    const Entry& e = parent.entries[index];
    auto child = std::make_unique<Popup>();
    child->s = parent.s;
    child->glass = parent.glass;
    child->submenu = true;
    if (e.kind == Entry::Group) {
        child->entries = e.children;
        for (const auto& c : e.children)
            if (c.kind == Entry::Command && c.id >= kConvertBase && c.id < kConvertBase + 0x100) {
                WarmConvert(ss.warm);
                break;
            }
    } else {
        child->hmenu = e.sub;
        if (ss.notify) {
            SendMessageW(ss.owner, WM_INITMENUPOPUP, reinterpret_cast<WPARAM>(e.sub), MAKELPARAM(e.index, FALSE));
            ss.initialized.push_back(e.sub);
        }
        child->entries = ReadMenu(e.sub, ss.owner);
        TidySeparators(child->entries);
    }
    if (child->entries.empty() || !MakeFormats(*child)) return false;
    Layout(*child);
    RECT pc = parent.ScreenCard();
    const RECT& row = parent.rects[index];
    int rowTop = parent.origin.y + row.top;
    int cw = child->card.right - child->card.left;
    bool left = pc.right + cw - static_cast<int>(2 * child->s) > ss.bounds.right;
    POINT at = {left ? pc.left + static_cast<int>(2 * child->s) : pc.right - static_cast<int>(2 * child->s),
                rowTop - static_cast<int>(4 * child->s)};
    child->dx = static_cast<int>((left ? 8 : -8) * child->s);
    if (!ShowPopup(*child, at, left, false, ss.bounds)) return false;
    parent.openChild = index;
    RenderItems(parent);
    Commit();
    ss.stack.push_back(std::move(child));
    return true;
}

void CloseFrom(Session& ss, size_t level, double holdMs = 0) {
    while (ss.stack.size() > level) {
        FadeAway(std::move(ss.stack.back()), holdMs);
        ss.stack.pop_back();
    }
    if (!ss.stack.empty()) {
        ss.stack.back()->openChild = -1;
        RenderItems(*ss.stack.back());
        Commit();
    }
}

// Opens or closes "Novo arquivo rápido" inside its menu: the card grows or
// shrinks, the rows below glide, the new rows cascade in.
void ToggleAccordion(Session& ss, size_t level, int index) {
    CloseFrom(ss, level + 1);
    Popup& p = *ss.stack[level];
    const int oldBottom = p.card.bottom;
    const size_t n = p.entries[index].children.size();
    if (!n) return;
    if (!p.expanded) {
        std::vector<Entry> kids = p.entries[index].children;
        p.entries.insert(p.entries.begin() + index + 1, std::make_move_iterator(kids.begin()),
                         std::make_move_iterator(kids.end()));
        p.expanded = true;
    } else {
        p.entries.erase(p.entries.begin() + index + 1, p.entries.begin() + index + 1 + n);
        p.expanded = false;
    }
    p.hover = index;
    p.openChild = -1;
    Layout(p);
    const float delta = float(p.card.bottom - oldBottom);
    RenderItems(p);
    const bool open = p.expanded;
    BuildSlotVisuals(p, [](size_t, IDCompositionVisual2*, IDCompositionEffectGroup*) {});
    if (g_settings.animate) {
        for (size_t i = 0; i < p.slots.size(); i++) {
            int e = p.slots[i].entry;
            IDCompositionVisual2* v = p.slotVisuals.size() > i ? p.slotVisuals[i].Get() : nullptr;
            if (!v || e <= index) continue;
            if (open && e <= index + static_cast<int>(n)) {
                ComPtr<IDCompositionEffectGroup> fx;
                if (SUCCEEDED(g_gfx.dcomp->CreateEffectGroup(&fx))) {
                    double delay = (e - index - 1) * 12.0;
                    if (auto a = MenuEase(0.0f, 1.0f, kRowMs, delay)) fx->SetOpacity(a.Get());
                    v->SetEffect(fx.Get());
                }
                if (auto a = MenuEase(-4.0f * p.s, 0.0f, kAccordionMs, (e - index - 1) * 12.0)) v->SetOffsetY(a.Get());
            } else {
                if (auto a = MenuEase(-delta, 0.0f, kAccordionMs)) v->SetOffsetY(a.Get());
            }
        }
    }
    SetCardBottom(p, oldBottom, p.card.bottom, kAccordionMs);
    Commit();
}

void NotifySelect(Session& ss, Popup& p, int index) {
    if (!ss.notify || index < 0) return;
    const Entry& e = p.entries[index];
    if (!e.hmenu || (e.kind != Entry::Command && e.kind != Entry::Submenu)) return;
    UINT flags = MF_HILITE | (e.sub ? MF_POPUP : 0) | (e.disabled ? MF_DISABLED : 0);
    WPARAM item = e.sub ? static_cast<WPARAM>(e.index) : e.id;
    SendMessageW(ss.owner, WM_MENUSELECT, MAKEWPARAM(item, flags), reinterpret_cast<LPARAM>(e.hmenu));
}

void SetHover(Session& ss, size_t level, int hover, bool keyboard = false) {
    Popup& p = *ss.stack[level];
    if (p.hover == hover && p.keyboard == keyboard) return;
    p.hover = hover;
    p.keyboard = keyboard;
    if (hover >= 0) NotifySelect(ss, p, hover);
    RenderItems(p);
    Commit();
}

// The chosen item flashes; every level then fades together.
void Choose(Session& ss, size_t level, int item, UINT id) {
    Popup& p = *ss.stack[level];
    if (item >= 0 && item < static_cast<int>(p.rects.size())) {
        const RECT& r = p.rects[item];
        const int cy = p.origin.y + (r.top + r.bottom) / 2, half = static_cast<int>(std::lround(8 * p.s));
        const int left = p.origin.x + r.left + static_cast<int>(std::lround(12 * p.s));
        ss.picked = {left, cy - half, left + 2 * half, cy + half};
    }
    p.flash = item;
    RenderItems(p);
    Commit();
    ss.holdMs = g_settings.animate ? kFlashMs : 0;
    ss.chosenWithShift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    ss.result = id;
    ss.done = true;
}

void ActivateEntry(Session& ss, size_t level, int index) {
    Popup& p = *ss.stack[level];
    const Entry& e = p.entries[index];
    if (!e.selectable()) return;
    if (e.kind == Entry::Accordion) {
        ToggleAccordion(ss, level, index);
        return;
    }
    if (e.opens()) {
        if (p.openChild != index) OpenSubmenu(ss, level, index);
        return;
    }
    Choose(ss, level, index, e.id);
}

bool PointInTriangle(POINT p, POINT a, POINT b, POINT c) {
    auto sign = [](POINT p1, POINT p2, POINT p3) {
        return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
    };
    long d1 = sign(p, a, b), d2 = sign(p, b, c), d3 = sign(p, c, a);
    bool neg = d1 < 0 || d2 < 0 || d3 < 0, pos = d1 > 0 || d2 > 0 || d3 > 0;
    return !(neg && pos);
}

// Which popup and item are under a screen point.
bool HitTest(Session& ss, POINT pt, size_t& level, int& item) {
    for (size_t l = ss.stack.size(); l-- > 0;) {
        Popup& p = *ss.stack[l];
        RECT card = p.ScreenCard();
        if (!PtInRect(&card, pt)) continue;
        level = l;
        item = -1;
        POINT local = {pt.x - p.origin.x, pt.y - p.origin.y};
        for (size_t i = 0; i < p.rowRects.size(); i++) {
            if (PtInRect(&p.rowRects[i], local)) item = -2 - static_cast<int>(i);
        }
        for (size_t i = 0; i < p.rects.size(); i++) {
            if (PtInRect(&p.rects[i], local) && p.entries[i].kind != Entry::Separator) item = static_cast<int>(i);
        }
        return true;
    }
    return false;
}

void OnMouseMove(Session& ss, POINT pt, bool fromTimer) {
    POINT prev = ss.lastPt;
    ss.lastPt = pt;
    size_t level;
    int item;
    if (!HitTest(ss, pt, level, item)) {
        // Outside every menu: only the item whose submenu is open stays lit.
        Popup& last = *ss.stack.back();
        if (last.hover != -1 && !fromTimer && !last.keyboard) SetHover(ss, ss.stack.size() - 1, -1);
        return;
    }
    Popup& p = *ss.stack[level];
    // Heading for an open submenu: keep it while the pointer stays inside the
    // triangle between where it was and the submenu's near edge.
    if (!fromTimer && p.openChild >= 0 && level + 1 < ss.stack.size() && item != p.openChild && prev.x >= 0) {
        RECT c = ss.stack[level + 1]->ScreenCard();
        bool toRight = c.left >= p.ScreenCard().left;
        POINT a = {toRight ? c.left : c.right, c.top}, b = {toRight ? c.left : c.right, c.bottom};
        if (PointInTriangle(pt, prev, a, b)) {
            SetTimer(ss.stack[0]->hwnd, kIntentTimer, 300, nullptr);
            ss.lastPt = prev;  // Keep the triangle anchored where the move began.
            return;
        }
    }
    KillTimer(ss.stack[0]->hwnd, kIntentTimer);
    SetHover(ss, level, item);
    if (item >= 0 && p.entries[item].opens() && !p.entries[item].disabled) {
        if (p.openChild != item) OpenSubmenu(ss, level, item);
    } else if (item != p.openChild && level + 1 < ss.stack.size() && item >= 0) {
        CloseFrom(ss, level + 1);
    }
}

void OnButtonUp(Session& ss, POINT pt) {
    size_t level;
    int item;
    if (!HitTest(ss, pt, level, item)) return;
    Popup& p = *ss.stack[level];
    if (item <= -2) {
        const RowButton& b = p.row[-2 - item];
        if (!b.disabled) Choose(ss, level, item, b.id);
    } else if (item >= 0) {
        ActivateEntry(ss, level, item);
    }
}

void MoveKeyFocus(Session& ss, int dir) {
    Popup& p = *ss.stack.back();
    int n = static_cast<int>(p.entries.size());
    if (!n) return;
    int i = p.hover < 0 ? (dir > 0 ? -1 : n) : p.hover;
    for (int step = 0; step < n; step++) {
        i = (i + dir + n) % n;
        if (p.entries[i].kind != Entry::Separator) {
            SetHover(ss, ss.stack.size() - 1, i, true);
            return;
        }
    }
}

void OnKey(Session& ss, WPARAM key) {
    size_t level = ss.stack.size() - 1;
    Popup& p = *ss.stack[level];
    switch (key) {
        case VK_DOWN: MoveKeyFocus(ss, 1); break;
        case VK_UP: MoveKeyFocus(ss, -1); break;
        case VK_RIGHT:
            if (p.hover >= 0 && p.entries[p.hover].kind == Entry::Accordion && !p.expanded) {
                ToggleAccordion(ss, level, p.hover);
                SetHover(ss, level, p.hover, true);
            } else if (p.hover >= 0 && p.entries[p.hover].opens() && !p.entries[p.hover].disabled &&
                       OpenSubmenu(ss, level, p.hover)) {
                MoveKeyFocus(ss, 1);
            }
            break;
        case VK_LEFT:
            if (level > 0) CloseFrom(ss, level);
            break;
        case VK_RETURN:
        case VK_SPACE:
            if (p.hover >= 0) {
                if (p.entries[p.hover].opens()) {
                    if (OpenSubmenu(ss, level, p.hover)) MoveKeyFocus(ss, 1);
                } else {
                    int hover = p.hover;
                    ActivateEntry(ss, level, hover);
                    if (!ss.done) SetHover(ss, level, hover, true);
                }
            } else if (p.hover <= -2 && !p.row[-2 - p.hover].disabled) {
                Choose(ss, level, p.hover, p.row[-2 - p.hover].id);
            }
            break;
        case VK_ESCAPE:
            if (level > 0) CloseFrom(ss, level);
            else ss.done = true;
            break;
        case VK_MENU:
        case VK_F10:
        case VK_LWIN:
        case VK_RWIN:
            ss.done = true;
            break;
    }
}

bool IsOurs(Session& ss, HWND hwnd) {
    for (auto& p : ss.stack) if (p->hwnd == hwnd) return true;
    return false;
}

LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_LV_FRAME: {
            Session* ss = g_session;
            const bool open = ss && !ss->stack.empty() && ss->stack[0]->hwnd == hwnd;
            std::unique_lock life(g_capLife, std::defer_lock);
            if (wp) {
                life.lock();  // The display went off or came back: the capture stops or starts.
            } else if (!life.try_lock()) {
                g_cap.pending = false;
                return 0;
            }
            if (!LvGlassFrame(wp, open)) return 0;
            for (auto& p : ss->stack) RenderBack(*p);
            Commit();
            return 0;
        }
        case WM_TIMER:
            if (wp == kCloseTimer) {
                KillTimer(hwnd, kCloseTimer);
                std::unique_ptr<Popup> p;
                {
                    std::lock_guard lock(g_listsLock);
                    for (size_t i = 0; i < g_closing.size() && !p; i++) {
                        if (g_closing[i]->hwnd != hwnd) continue;
                        p = std::move(g_closing[i]);
                        g_closing.erase(g_closing.begin() + i);
                    }
                }
                if (p) {
                    p->target.Reset();
                    DestroyWindow(hwnd);
                    Commit();
                }
                return 0;
            }
            break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// lv.19: reads enabled/checked again from the real menu; redraws the levels that changed.
bool LiveState(HMENU menu, int index, UINT id, bool& disabled, bool& checked) {
    if (!menu || index < 0) return false;
    MENUITEMINFOW mii{sizeof(mii)};
    mii.fMask = MIIM_STATE | MIIM_ID;
    if (!GetMenuItemInfoW(menu, index, TRUE, &mii) || mii.wID != id) return false;  // Moved: leave it.
    disabled = (mii.fState & (MFS_DISABLED | MFS_GRAYED)) != 0;
    checked = (mii.fState & MFS_CHECKED) != 0;
    return true;
}

void RefreshStates(Session& ss) {
    for (auto& popup : ss.stack) {
        Popup& p = *popup;
        bool changed = false;
        auto update = [&](Entry& e) {
            if (e.kind == Entry::Separator || e.kind == Entry::Group || !e.hmenu) return;
            bool disabled, checked;
            if (!LiveState(e.hmenu, e.index, e.id, disabled, checked)) return;
            if (disabled != e.disabled || checked != e.checked) {
                e.disabled = disabled;
                e.checked = checked;
                changed = true;
            }
        };
        for (Entry& e : p.entries) {
            update(e);
            for (Entry& c : e.children) update(c);
        }
        for (RowButton& b : p.row) {
            bool disabled, checked;
            if (LiveState(b.hmenu, b.index, b.id, disabled, checked) && disabled != b.disabled) {
                b.disabled = disabled;
                changed = true;
            }
        }
        if (changed) {
            RenderItems(p);
            Commit();
        }
    }
}

void RunLoop(Session& ss) {
    HWND capture = ss.stack[0]->hwnd;
    SetCapture(capture);
    UINT stateTicks = 0;
    SetTimer(capture, kStateTimer, kStateEveryMs, nullptr);
    while (!ss.done) {
        MSG msg;
        if (!GetMessageW(&msg, nullptr, 0, 0)) {
            PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }
        if (msg.message >= WM_MOUSEFIRST && msg.message <= WM_MOUSELAST && IsOurs(ss, msg.hwnd)) {
            POINT pt = {GET_X_LPARAM(msg.lParam), GET_Y_LPARAM(msg.lParam)};
            if (msg.message != WM_MOUSEWHEEL && msg.message != WM_MOUSEHWHEEL) ClientToScreen(msg.hwnd, &pt);
            switch (msg.message) {
                case WM_MOUSEMOVE:
                    if (pt.x != ss.lastPt.x || pt.y != ss.lastPt.y) OnMouseMove(ss, pt, false);
                    break;
                case WM_LBUTTONDOWN:
                case WM_RBUTTONDOWN:
                case WM_MBUTTONDOWN: {
                    size_t level;
                    int item;
                    if (!HitTest(ss, pt, level, item)) ss.done = true;  // Click outside closes.
                    else ss.sawButtonDown = true;
                    break;
                }
                case WM_LBUTTONUP:
                case WM_RBUTTONUP:
                    // The release of the click that opened the menu is ignored.
                    if (ss.sawButtonDown) OnButtonUp(ss, pt);
                    break;
            }
            continue;
        }
        if (msg.message == WM_TIMER && msg.hwnd == capture && msg.wParam == kStateTimer) {
            RefreshStates(ss);
            if (++stateTicks >= kStateTicks) KillTimer(capture, kStateTimer);
            continue;
        }
        if (msg.message == WM_TIMER && msg.hwnd == capture && msg.wParam == kIntentTimer) {
            KillTimer(capture, kIntentTimer);
            POINT pt;
            GetCursorPos(&pt);
            OnMouseMove(ss, pt, true);
            continue;
        }
        if (msg.message == WM_KEYDOWN || msg.message == WM_SYSKEYDOWN) {
            OnKey(ss, msg.wParam);
            continue;
        }
        if (msg.message == WM_KEYUP || msg.message == WM_SYSKEYUP || msg.message == WM_CHAR ||
            msg.message == WM_SYSCHAR) {
            continue;
        }
        if (msg.message >= WM_NCMOUSEMOVE && msg.message <= WM_NCMBUTTONDBLCLK) {
            if (msg.message != WM_NCMOUSEMOVE) ss.done = true;
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
        if (!ss.done && GetCapture() != capture) ss.done = true;  // Another window or app took over.
    }
    KillTimer(capture, kStateTimer);
    if (GetCapture() == capture) ReleaseCapture();
}

////////////////////////////////////////////////////////////////////////////////
// TrackPopupMenu hooks.

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
TrackPopupMenuEx_t TrackPopupMenuEx_Original;
using TrackPopupMenu_t = decltype(&TrackPopupMenu);
TrackPopupMenu_t TrackPopupMenu_Original;

enum class Place { None, Files, Taskbar };

Place WhereIs(HWND owner) {
    HWND root = GetAncestor(owner, GA_ROOT);
    if (ClassIs(root, L"Shell_TrayWnd") || ClassIs(root, L"Shell_SecondaryTrayWnd")) return Place::Taskbar;
    if (ClassIs(root, L"CabinetWClass") || ClassIs(root, L"ExploreWClass") || ClassIs(root, L"Progman") ||
        ClassIs(root, L"WorkerW")) {
        return Place::Files;
    }
    return Place::None;
}

bool IsShellItemMenu(HWND owner) {
    for (HWND w = owner; w; w = GetParent(w)) {
        if (ClassIs(w, L"SHELLDLL_DefView") || ClassIs(w, L"NamespaceTreeControl") || ClassIs(w, L"SysTreeView32")) {
            return true;
        }
    }
    return false;
}

// The background menu of a folder or the desktop (it has "Novo" and no item
// commands): its "Novo" becomes our own list.
void AddQuickNew(Session& ss, Popup& root, HWND owner) {
    if (!g_settings.quickNew || !root.row.empty()) {
        Wh_Log(L"novo: off=%d row=%d", !g_settings.quickNew, static_cast<int>(root.row.size()));
        return;
    }
    int at = -1;
    for (size_t i = 0; i < root.entries.size(); i++) {
        const Entry& e = root.entries[i];
        if (e.kind == Entry::Submenu && InList(e.key, {L"novo", L"new"})) at = static_cast<int>(i);
        if (InList(e.key, {L"excluir", L"delete", L"renomear", L"rename", L"recortar", L"cut"})) {
            Wh_Log(L"novo: item menu (%s)", e.key.c_str());
            return;
        }
    }
    if (at < 0) {
        Wh_Log(L"novo: no Novo submenu");
        return;
    }
    ss.view = ViewFor(owner);
    ss.folder = FolderOf(ss.view.Get());
    Wh_Log(L"novo: view=%d folder=%s", ss.view ? 1 : 0, ss.folder.c_str());
    if (ss.folder.empty()) return;
    root.entries[at] = MakeNewGroup(root.entries[at], static_cast<int>(std::lround(16 * root.s)));
}

// The folder's background menu (no item clicked): "Ferramentas" right after "Novo".
void AddFolderTools(Session& ss, Popup& root, HWND owner) {
    if (!g_settings.tools || !root.row.empty()) return;
    int after = -1, before = -1;
    for (size_t i = 0; i < root.entries.size(); i++) {
        const Entry& e = root.entries[i];
        if (InList(e.key, {L"excluir", L"delete", L"renomear", L"rename", L"recortar", L"cut"})) return;  // An item.
        if (InList(e.key, {L"novo", L"new"})) after = static_cast<int>(i);
        if (before < 0 && InList(e.key, {L"propriedades", L"properties"})) before = static_cast<int>(i);
    }
    if (ss.folder.empty()) {
        if (!ss.view) ss.view = ViewFor(owner);
        ss.folder = FolderOf(ss.view.Get());
    }
    Entry tools = MakeFolderToolsGroup(ss.folder, ss.convertTargets);
    if (tools.kind != Entry::Group) return;
    ss.toolPaths = {ss.folder};
    const size_t at = after >= 0 ? size_t(after) + 1 : before >= 0 ? size_t(before) : root.entries.size();
    root.entries.insert(root.entries.begin() + static_cast<std::ptrdiff_t>(at), std::move(tools));
    Wh_Log(L"ferramentas: pasta %s", ss.folder.c_str());
}

// lv.18: Windows' "Abrir no Terminal" (on one folder or drive, or on a
// folder's background) becomes our submenu of terminals; without it, the
// submenu goes right under Abrir com Code and Claude Code.
void AddTerminals(Session& ss, Popup& root, HWND owner, const Selection& sel) {
    if (!g_settings.terminalHere) return;
    std::wstring folder;
    if (sel.known) {
        if (sel.paths.size() == 1 && sel.firstIsFolder) folder = sel.first;
    } else {
        if (!ss.view) ss.view = ViewFor(owner);
        folder = !ss.folder.empty() ? ss.folder : FolderOf(ss.view.Get());
    }
    if (folder.empty() || !PathIsDirectoryW(folder.c_str())) return;
    ss.terms = TerminalTargets();
    if (ss.terms.empty()) return;
    ss.termFolder = folder;
    const int px = static_cast<int>(std::lround(16 * root.s));
    for (Entry& e : root.entries) {
        if (e.kind == Entry::Command && OpenRank(e) == 6) {
            e = MakeTerminalGroup(e, ss.terms, px);
            Wh_Log(L"terminal: pasta %s (no lugar do item do Windows)", folder.c_str());
            return;
        }
    }
    Entry windows;
    windows.text = IsPortuguese() ? L"Abrir no Terminal" : L"Open in Terminal";
    windows.key = Normalize(windows.text);
    windows.icon = CachedExeIcon(PackageExe(L"Microsoft.WindowsTerminal_8wekyb3d8bbwe", L"WindowsTerminal.exe"), px);
    if (!windows.icon) windows.glyph = 0xE756;
    std::vector<Entry> terms{MakeTerminalGroup(windows, ss.terms, px)};
    int last = -1;
    for (size_t i = 0; i < root.entries.size(); i++)
        if (root.entries[i].kind == Entry::Command && StaysOnTop(root.entries[i])) last = static_cast<int>(i);
    size_t at = 0;
    if (last >= 0) {
        at = size_t(last) + 1;
    } else {
        // After the Abrir section (it ends with a line), else at the top.
        if (!root.entries.empty() && OpenRank(root.entries[0]) >= 0) {
            for (size_t i = 0; i < root.entries.size(); i++)
                if (root.entries[i].kind == Entry::Separator) {
                    at = i + 1;
                    break;
                }
        }
        terms.push_back(SeparatorEntry());
    }
    root.entries.insert(root.entries.begin() + static_cast<std::ptrdiff_t>(at), std::make_move_iterator(terms.begin()),
                        std::make_move_iterator(terms.end()));
    TidySeparators(root.entries);
    Wh_Log(L"terminal: pasta %s em %d", folder.c_str(), static_cast<int>(at));
}

BOOL RunMenu(HMENU menu, UINT flags, int x, int y, HWND owner, const TPMPARAMS* params, bool& handled) {
    handled = false;
    if (g_session || !menu || !IsWindow(owner) || GetWindowThreadProcessId(owner, nullptr) != GetCurrentThreadId()) {
        return FALSE;
    }
    Place place = WhereIs(owner);
    if (place == Place::None || !CmEnsureGfx()) return FALSE;
    RefreshTheme();

    InUse use;
    Session ss;
    struct WarmGuard {
        Session& ss;
        ~WarmGuard() { FinishWarm(ss.warm); }
    } warmGuard{ss};
    ss.owner = owner;
    ss.flags = flags;
    ss.notify = !(flags & TPM_NONOTIFY);
    g_session = &ss;
    g_menuOpen = true;
    handled = true;

    if (ss.notify) {
        SendMessageW(owner, WM_ENTERMENULOOP, TRUE, 0);
        SendMessageW(owner, WM_INITMENU, reinterpret_cast<WPARAM>(menu), 0);
        SendMessageW(owner, WM_INITMENUPOPUP, reinterpret_cast<WPARAM>(menu), 0);
        ss.initialized.push_back(menu);
    }
    auto root = std::make_unique<Popup>();
    root->hmenu = menu;
    POINT at = {x, y};
    root->s = DpiScaleAt(at);
    root->entries = ReadMenu(menu, owner);
    bool full = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
    const bool shellItems = place == Place::Files && IsShellItemMenu(owner);
    std::vector<Entry> asks;
    Selection termSel;
    if (shellItems) {
        Selection sel;
        const bool itemMenu = IsItemMenu(root->entries);
        if (itemMenu) sel = ReadSelection(owner);
        termSel = sel;
        termSel.known = itemMenu;  // Here: "an item menu" (the background has none).
        root->entries.erase(std::remove_if(root->entries.begin(), root->entries.end(),
                                           [&](const Entry& e) { return HiddenEntry(e, sel); }),
                            root->entries.end());
        const int px = static_cast<int>(std::lround(16 * root->s));
        DecorateVerbs(root->entries, sel, px);
        DecorateOpen(root->entries, sel, px);
        DecorateApps(root->entries, px);
        if (itemMenu) {
            asks = MakeAskEntries(sel, px);
            ss.askFiles = sel.files;
            root->title = sel.title;
            Entry copy = MakeCopyGroup(sel);
            if (copy.kind == Entry::Group) {
                // Ours replaces Windows' "Copiar como caminho".
                root->entries.erase(std::remove_if(root->entries.begin(), root->entries.end(),
                                                   [](const Entry& e) {
                                                       return InList(e.key, {L"copiar como caminho", L"copy as path"});
                                                   }),
                                    root->entries.end());
                if (!asks.empty()) asks.push_back(SeparatorEntry());
                asks.push_back(std::move(copy));
                ss.copyPaths = sel.paths;
            }
            Entry convert = MakeConvertGroup(sel, ss.convertTargets);
            if (convert.kind == Entry::Group) {
                if (!asks.empty() && asks.back().kind != Entry::Separator && asks.back().kind != Entry::Group)
                    asks.push_back(SeparatorEntry());
                asks.push_back(std::move(convert));
                ss.convertFiles = sel.files;
            }
            for (auto& e : MakeArchiveEntries(sel, ss.convertTargets)) asks.push_back(std::move(e));
            ss.zipPaths = sel.paths;
            Entry color = MakeColorGroup(sel, static_cast<int>(std::lround(16 * root->s)));
            Entry tools = MakeToolsGroup(sel, ss.convertTargets);
            if (color.kind == Entry::Group) {
                ss.colorPaths = sel.paths;
                if (tools.kind == Entry::Group) {
                    tools.children.push_back(SeparatorEntry());
                    tools.children.push_back(std::move(color));
                } else {
                    asks.push_back(std::move(color));  // The tools are off.
                }
            }
            if (tools.kind == Entry::Group) {
                asks.push_back(std::move(tools));
                ss.toolPaths = sel.paths;
            }
        }
        Wh_Log(L"menu: item=%d known=%d folders=%d files=%d first=%s title=%s", itemMenu, sel.known,
               sel.onlyFolders, static_cast<int>(sel.files.size()), sel.first.c_str(), sel.title.c_str());
    }
    if (shellItems && !full && root->entries.size() >= 6) {
        Organize(root->entries, root->row, std::move(asks));
        DecorateApps(root->entries, static_cast<int>(std::lround(16 * root->s)));
    } else {
        if (!asks.empty()) {
            asks.push_back(SeparatorEntry());
            root->entries.insert(root->entries.begin(), std::make_move_iterator(asks.begin()),
                                 std::make_move_iterator(asks.end()));
        }
        TidySeparators(root->entries);
    }
    if (place == Place::Files && !full && IsShellItemMenu(owner)) {
        AddQuickNew(ss, *root, owner);
        AddFolderTools(ss, *root, owner);
    }
    if (shellItems) AddTerminals(ss, *root, owner, termSel);
    {
        wchar_t cls[64] = {}, rootCls[64] = {};
        GetClassNameW(owner, cls, ARRAYSIZE(cls));
        GetClassNameW(GetAncestor(owner, GA_ROOT), rootCls, ARRAYSIZE(rootCls));
        Wh_Log(L"menu: place=%d owner=%s root=%s shell=%d full=%d row=%d entries=%d", static_cast<int>(place), cls,
               rootCls, IsShellItemMenu(owner), full, static_cast<int>(root->row.size()),
               static_cast<int>(root->entries.size()));
        for (const Entry& e : root->entries) {
            Wh_Log(L"  kind=%d key=[%s] icon=%d glyph=%04X sub=%d children=%d", static_cast<int>(e.kind),
                   e.key.c_str(), e.icon ? 1 : 0, e.glyph, e.sub ? 1 : 0, static_cast<int>(e.children.size()));
        }
    }

    HMONITOR mon = MonitorFromPoint(at, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    ss.bounds = place == Place::Taskbar ? mi.rcMonitor : mi.rcWork;
    root->glass = CmStartCapture(mon);

    bool ok = (!root->entries.empty() || !root->row.empty()) && MakeFormats(*root);
    if (ok) {
        Layout(*root);
        int cw = root->card.right - root->card.left, ch = root->card.bottom - root->card.top;
        bool flipX = (flags & TPM_RIGHTALIGN) != 0, flipY = (flags & TPM_BOTTOMALIGN) != 0;
        if (flags & TPM_CENTERALIGN) at.x -= cw / 2;
        if (flags & TPM_VCENTERALIGN) at.y -= ch / 2;
        if (!flipX && at.x + cw > ss.bounds.right) flipX = true;
        if (!flipY && at.y + (root->maxBottom - root->card.top) > ss.bounds.bottom) flipY = true;
        root->dy = static_cast<int>((flipY ? 6 : -6) * root->s);
        ok = ShowPopup(*root, at, flipX, flipY, ss.bounds);
    }
    if (ok) {
        g_osdWnd = root->hwnd;
        // What changed on the screen while the menu was being made had nobody to tell: one more drawing.
        g_cap.pending = true;
        PostMessageW(root->hwnd, WM_LV_FRAME, 0, 0);
        ss.stack.push_back(std::move(root));
        RunLoop(ss);
    }
    g_osdWnd = nullptr;
    LvGlassFrame(0, false);  // The capture stays warm for a few seconds, with nobody to draw for.

    CloseFrom(ss, 0, ss.result ? ss.holdMs : 0);
    if (ss.notify) {
        SendMessageW(owner, WM_MENUSELECT, MAKEWPARAM(0, 0xFFFF), 0);
        for (auto it = ss.initialized.rbegin(); it != ss.initialized.rend(); ++it) {
            SendMessageW(owner, WM_UNINITMENUPOPUP, reinterpret_cast<WPARAM>(*it), 0);
        }
        SendMessageW(owner, WM_EXITMENULOOP, TRUE, 0);
    }
    g_session = nullptr;
    g_menuOpen = false;
    ArmStop();

    if (!ok) {
        handled = false;  // Let Windows show its own menu.
        return FALSE;
    }
    UINT result = ss.result;
    if (result >= kQuickBase && result < kQuickBase + ARRAYSIZE(kQuick)) {
        CreateQuick(owner, ss.view.Get(), ss.folder, result - kQuickBase, &ss.picked);
        result = 0;
    }
    if (result >= kCopyBase && result < kCopyBase + CopyCount) {
        SetClipboardText(owner, CopyText(static_cast<int>(result - kCopyBase), ss.copyPaths));
        result = 0;
    }
    if (result >= kColorBase && result <= kColorBase + ARRAYSIZE(kFolderColors)) {
        StartColor(ss.colorPaths, result - kColorBase);
        result = 0;
    }
    if (result >= kConvertBase && result < kConvertBase + ss.convertTargets.size()) {
        const std::wstring& target = ss.convertTargets[result - kConvertBase];
        StartConvert(ss.warm, target,
                     IsToolTarget(target)                       ? ss.toolPaths
                     : target == L"zip" || target == L"unzip" ? ss.zipPaths
                                                                : ss.convertFiles,
                     POINT{x, y}, owner);
        result = 0;
    }
    if (result >= kTermBase && result < kTermBase + ss.terms.size()) {
        OpenTerminal(ss.terms[result - kTermBase], ss.termFolder, ss.chosenWithShift);
        result = 0;
    }
    if (result == kAskBase + kAskClaude || result == kAskBase + kAskGemini) {
        StartAsk(owner, static_cast<int>(result - kAskBase), ss.askFiles);
        result = 0;
    }
    if (flags & TPM_RETURNCMD) return static_cast<BOOL>(result);
    if (result) PostMessageW(owner, WM_COMMAND, result, 0);
    return TRUE;
}

BOOL WINAPI TrackPopupMenuEx_Hook(HMENU menu, UINT flags, int x, int y, HWND owner, LPTPMPARAMS params) {
    bool handled;
    BOOL r = RunMenu(menu, flags, x, y, owner, params, handled);
    if (handled) return r;
    return TrackPopupMenuEx_Original(menu, flags, x, y, owner, params);
}

BOOL WINAPI TrackPopupMenu_Hook(HMENU menu, UINT flags, int x, int y, int reserved, HWND owner, const RECT* rc) {
    bool handled;
    BOOL r = RunMenu(menu, flags, x, y, owner, nullptr, handled);
    if (handled) return r;
    return TrackPopupMenu_Original(menu, flags, x, y, reserved, owner, rc);
}

////////////////////////////////////////////////////////////////////////////////

void LoadSettings() {
    g_settings.iconRow = Wh_GetIntSetting(L"iconRow") != 0;
    g_settings.groupPrograms = Wh_GetIntSetting(L"groupPrograms") != 0;
    g_settings.animate = Wh_GetIntSetting(L"animate") != 0;
    g_settings.glass = Wh_GetIntSetting(L"glass") != 0;
    g_settings.quickNew = Wh_GetIntSetting(L"quickNew") != 0;
    g_settings.askAssistants = Wh_GetIntSetting(L"askAssistants") != 0;
    g_settings.terminalHere = Wh_GetIntSetting(L"terminalHere") != 0;
    g_settings.convert = Wh_GetIntSetting(L"convert") != 0;
    g_settings.tools = Wh_GetIntSetting(L"tools") != 0;
    g_settings.powerCard = Wh_GetIntSetting(L"powerCard") != 0;
    g_settings.folderColor = Wh_GetIntSetting(L"folderColor") != 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    RefreshTheme();
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = PopupWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kPopupClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    WNDCLASSEXW flight{sizeof(flight)};
    flight.lpfnWndProc = FlightWndProc;
    flight.hInstance = GetModuleHandleW(nullptr);
    flight.lpszClassName = kFlightClass;
    RegisterClassExW(&flight);
    if (g_settings.glass) RequestBorderless();
    Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenuEx), reinterpret_cast<void*>(TrackPopupMenuEx_Hook),
                       reinterpret_cast<void**>(&TrackPopupMenuEx_Original));
    Wh_SetFunctionHook(reinterpret_cast<void*>(TrackPopupMenu), reinterpret_cast<void*>(TrackPopupMenu_Hook),
                       reinterpret_cast<void**>(&TrackPopupMenu_Original));
    if (HMODULE shell32 = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32)) {
        if (void* exitDialog = reinterpret_cast<void*>(GetProcAddress(shell32, MAKEINTRESOURCEA(60))))
            Wh_SetFunctionHook(exitDialog, reinterpret_cast<void*>(ExitWindowsDialog_Hook),
                               reinterpret_cast<void**>(&ExitWindowsDialog_Original));
        else Wh_Log(L"power: ExitWindowsDialog not found");
    }
    return TRUE;
}

void Wh_ModUninit() {
    // An open menu closes, and what is fading, flying or being renamed ends by itself on its own thread.
    if (HWND open = g_osdWnd) PostMessageW(open, WM_CANCELMODE, 0, 0);
    g_askCancel = true;
    for (int i = 0; i < 600 && g_inUse; i++) Sleep(10);
    const bool stuck = g_inUse != 0;  // Windows' request for an administrator, still unanswered.
    if (stuck) {
        HMODULE self;  // The code stays, for it to come back to.
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                           reinterpret_cast<LPCWSTR>(&PopupWndProc), &self);
        Wh_Log(L"uninit: %d still in use", g_inUse.load());
    } else {
        Sleep(20);  // The last instructions after the count went down.
    }
    {
        std::lock_guard lock(g_stopMutex);
        g_stopQuit = true;
        g_stopCv.notify_all();
    }
    if (g_stopThread && g_stopThread->joinable()) g_stopThread->join();
    g_stopThread.reset();
    CmStopCapture();
    LvGlassJoinAccess();
    if (HANDLE color = static_cast<HANDLE>(InterlockedExchangePointer(&g_colorThread, nullptr))) {
        WaitForSingleObject(color, 5000);
        CloseHandle(color);
    }
    StopAsk();
    if (stuck) return;
    ClearIconCache();
    UnregisterClassW(kPopupClass, GetModuleHandleW(nullptr));
    UnregisterClassW(kFlightClass, GetModuleHandleW(nullptr));
    // Without the Commit the removals wait in the compositor, and the whole graphics device stays alive (P-047). If something
    // still holds the device it stays, on purpose: dying inside FreeLibrary would hang Explorer (P-048).
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();
    ID3D11Device* gpu = g_gfx.d3d.Get();
    if (gpu) gpu->AddRef();
    g_gfx = Gfx{};
    if (gpu && (gpu->AddRef(), gpu->Release()) == 1) gpu->Release();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_settings.glass) RequestBorderless();
    else CmStopCapture();
}
