// ==WindhawkMod==
// @id              modern-run-dialog-ui-lv
// @name            Run Dialog (lv)
// @description     Executar (Win+R) moderno e opaco, desenhado pela GPU, com histórico, sugestões e comandos próprios
// @version         7.0.1.0-lv.10
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @include         Taskmgr.exe
// @include         windhawk.exe
// @compilerOptions -ldwmapi -lgdi32 -luser32 -lshell32 -lshlwapi -lcomctl32 -lversion -limm32 -lcomdlg32 -ld2d1 -ldwrite -ladvapi32 -lole32 -luuid -lwindowscodecs -lruntimeobject -loleaut32 -ld3d11 -ldxgi -ldcomp
// ==/WindhawkMod==
// Build: 72

// ==WindhawkModReadme==
/*
# Run Dialog (lv)

Substitui o Executar (Win+R) e o "Executar nova tarefa" do Gerenciador de
Tarefas por uma janela moderna com histórico, sugestões de apps e comandos
personalizados.

O que esta versão (lv) acrescenta:

- **Desenhada pela GPU**, no ritmo do monitor.
- **Fundo opaco**, sem transparência nem brilho exagerado.
- **Hover instantâneo**: passe rápido por vários itens e cada um acende na
  hora.
- **Rolagem suave**: os itens deslizam até o lugar, sem teletransporte e
  sem mola.

Baseado no Modern Run Dialog UI, de caotu2005.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appearanceGroup:
  - themePreset: windows_blur
    $name: "Theme"
    $name:pt-BR: "Tema"
    $description: "A preset of colors, background, and corner radius"
    $description:pt-BR: "Combinação predefinida de cores, fundo e arredondamento dos cantos"
    $options:
    - windows_blur: Windows 11 Blur (Recommended Default)
    - liquid_glass: Liquid Glass (Refractive Glass)
    - mica_alt: Windows 11 Mica (Soft Native Mica)
    - fluent_solid: Fluent Solid (Opaque Win11 Pill)
    - classic_win11: Classic Win11 (Subtle Corners & Border)
    - midnight_oled: Midnight OLED (Deep Black)
    - nord_frost: Nord Frost (Arctic Slate & Ice)
    - catppuccin_mocha: Catppuccin Mocha (Warm Dark & Lavender)
    - dracula_velvet: Dracula Velvet (Deep Plum & Violet)
    - rose_pine: Rosé Pine (Twilight & Rose Gold)
    - emerald_slate: Emerald Slate (Deep Forest & Mint)
    - warm_paper: Warm Paper (Soft Light Ivory)
    - custom: Custom Colors & Corner Radius
    $options:pt-BR:
    - windows_blur: Windows 11 Blur (Padrão recomendado)
    - liquid_glass: Liquid Glass (Vidro refrativo)
    - mica_alt: Windows 11 Mica (Mica nativa suave)
    - fluent_solid: Fluent Solid (Cápsula opaca do Windows 11)
    - classic_win11: Classic Win11 (Cantos e borda discretos)
    - midnight_oled: Midnight OLED (Preto profundo)
    - nord_frost: Nord Frost (Ardósia fria e azul-gelo)
    - catppuccin_mocha: Catppuccin Mocha (Fundo escuro quente e lavanda)
    - dracula_velvet: Dracula Velvet (Ameixa escura e violeta)
    - rose_pine: Rosé Pine (Crepúsculo e ouro rosé)
    - emerald_slate: Emerald Slate (Verde-floresta escuro e menta)
    - warm_paper: Warm Paper (Marfim suave)
    - custom: Cores e arredondamento personalizados
  - colorMode: auto
    $name: "Color Mode"
    $name:pt-BR: "Modo de cor"
    $description: "Follows Windows settings or a manually selected mode"
    $description:pt-BR: "Segue as configurações do Windows ou usa o modo selecionado"
    $options:
    - auto: Auto
    - dark: Dark Mode
    - light: Light Mode
    $options:pt-BR:
    - auto: Automático
    - dark: Modo escuro
    - light: Modo claro
  - customBgColor: ""
    $name: "Background Color"
    $name:pt-BR: "Cor de fundo"
    $description: "Color in #RRGGBB format, for example #1E1E24. An empty value uses the theme color"
    $description:pt-BR: "Cor no formato #RRGGBB, por exemplo #1E1E24. Se o campo estiver vazio, usa a cor do tema"
  - customCornerRadius: -1
    $name: "Outer Corner Radius"
    $name:pt-BR: "Raio dos cantos externos"
    $description: "From -1 to 28 px. -1 follows the theme, 0 gives square corners, 14 uses Windows-style corners, and 27 gives a pill shape"
    $description:pt-BR: "De -1 a 28 px. -1 segue o tema, 0 deixa os cantos retos, 14 usa o estilo do Windows e 27 dá formato de cápsula"
  - innerCornerRadius: "-1"
    $name: "Inner Corner Radius"
    $name:pt-BR: "Raio dos cantos internos"
    $description: "Corners of highlighted rows in history and suggestions. From -1 to 28 px"
    $description:pt-BR: "Cantos das linhas realçadas no histórico e nas sugestões. De -1 a 28 px"
  - customBackgroundPath: ""
    $name: "Background Image"
    $name:pt-BR: "Imagem de fundo"
    $description: "PNG, JPG, BMP, WebP, or GIF up to 25 MB"
    $description:pt-BR: "PNG, JPG, BMP, WebP ou GIF de até 25 MB"
  - backgroundOpacityPercent: 60
    $name: "Background Image Opacity"
    $name:pt-BR: "Opacidade do fundo"
    $description: "Opacity of the image and window background, including when no image is set. 12–100% (default 60%)"
    $description:pt-BR: "Opacidade da imagem e do fundo da janela, mesmo sem imagem. 12–100% (padrão: 84%)"
  - language: auto
    $name: "Display Language"
    $name:pt-BR: "Idioma de exibição"
    $options:
    - auto: Automatically
    - en: English
    - pt: Português (Brasil)
    $options:pt-BR:
    - auto: Automático
    - en: English
    - pt: Português (Brasil)
  $name: "Personalization"
  $name:pt-BR: "Personalização"

- windowBordersGroup:
  - customBorderColor: ""
    $name: "Border Color"
    $name:pt-BR: "Cor da borda"
    $description: "Border color in the default mode. Use #RRGGBB, for example #4C566A. An empty value uses the theme color"
    $description:pt-BR: "Cor da borda no modo padrão. Use o formato #RRGGBB, por exemplo #4C566A. Se o campo estiver vazio, usa a cor do tema"
  - windowBorderMode: default
    $name: "Window Borders"
    $name:pt-BR: "Bordas da janela"
    $description: "Color of the outer outlines of the main panels"
    $description:pt-BR: "Cor do contorno externo dos painéis principais"
    $options:
    - default: Default
    - windows: Windows-defined
    - off: Off
    $options:pt-BR:
    - default: Padrão
    - windows: Definidas pelo Windows
    - off: Desativadas
- layoutGroup:
  - dialogPosition: auto
    $name: "Window Position"
    $name:pt-BR: "Posição da janela"
    $description: "The layout determines the position in Auto mode"
    $description:pt-BR: "No modo automático, o layout determina a posição"
    $options:
    - auto: Auto (Classic Corner / Bottom-Center)
    - bottom_left: Bottom Left (Windows Classic)
    - bottom_center: Bottom Center
    - bottom_right: Bottom Right
    - top_left: Top Left
    - top_center: Top Center
    - top_right: Top Right
    - center: Screen Center (Spotlight)
    $options:pt-BR:
    - auto: Automático (canto clássico ou centro inferior)
    - bottom_left: Inferior esquerdo (Windows clássico)
    - bottom_center: Inferior central
    - bottom_right: Inferior direito
    - top_left: Superior esquerdo
    - top_center: Superior central
    - top_right: Superior direito
    - center: Centro da tela (Spotlight)
  - rememberPosition: false
    $name: "Remember Window Position"
    $name:pt-BR: "Lembrar a posição da janela"
    $description: "Opens at the last saved position. Ctrl + 0 resets it"
    $description:pt-BR: "Abre a janela na última posição salva. Ctrl + 0 a redefine"
  - dialogLayout: classic
    $name: "Window Layout"
    $name:pt-BR: "Layout da janela"
    $description: "Arrangement of the input field, lists, and buttons with personalization applied"
    $description:pt-BR: "Disposição do campo de entrada, das listas e dos botões com as configurações de personalização"
    $options:
    - classic: Classic
    - pill: Compact Mini-Pill
    - fluent: Fluent
    $options:pt-BR:
    - classic: Clássico
    - pill: Cápsula compacta
    - fluent: Fluent
  - dialogWidthPreset: default
    $name: "Window Width"
    $name:pt-BR: "Largura da janela"
    $description: "The default width follows the window layout"
    $description:pt-BR: "A largura padrão segue o layout da janela"
    $options:
    - default: Default
    - narrow: Narrow
    - wide: Wide
    $options:pt-BR:
    - default: Padrão
    - narrow: Estreita
    - wide: Larga
  - customDialogWidth: 0
    $name: "Exact Window Width"
    $name:pt-BR: "Largura exata da janela"
    $description: "From 360 to 1200 px. At 0, follows the interface scale"
    $description:pt-BR: "De 360 a 1200 px. O valor 0 segue a escala da interface"
  - customBarHeight: 0
    $name: "Input Field Height"
    $name:pt-BR: "Altura do campo de entrada"
    $description: "From 36 to 96 px. At 0, follows the interface scale"
    $description:pt-BR: "De 36 a 96 px. O valor 0 segue a escala da interface"
  - customFontSize: 0
    $name: "Font Size"
    $name:pt-BR: "Tamanho da fonte"
    $description: "From 9 to 24 DIP. At 0, follows the interface scale"
    $description:pt-BR: "De 9 a 24 DIP. O valor 0 segue a escala da interface"
  - uiScalePercent: "100"
    $name: "Interface Scale"
    $name:pt-BR: "Escala da interface"
    $description: "Overall size of the window, controls, and text"
    $description:pt-BR: "Tamanho da janela, dos controles e do texto"
    $options:
    - "85": 85% – Compact
    - "90": 90% – Slightly Smaller
    - "100": 100% – Default (Standard)
    - "110": 110% – Medium Large
    - "120": 120% – Large
    $options:pt-BR:
    - "85": 85% – Compacto
    - "90": 90% – Um pouco menor
    - "100": 100% – Padrão
    - "110": 110% – Um pouco maior
    - "120": 120% – Grande
  $name: "Layout & Position"
  $name:pt-BR: "Layout e posição"

- actionButtonsGroup:
  - hideBrowse: false
    $name: "Hide the Browse button"
    $name:pt-BR: "Ocultar o botão Procurar"
    $description: "Ctrl + O"
    $description:pt-BR: "Ctrl + O"
  - hideRun: false
    $name: "Hide the Run button"
    $name:pt-BR: "Ocultar o botão Executar"
    $description: "Enter"
    $description:pt-BR: "Enter"
  - hideClose: false
    $name: "Hide the Close button"
    $name:pt-BR: "Ocultar o botão Fechar"
    $description: "Esc"
    $description:pt-BR: "Esc"
  - hideSettings: false
    $name: "Hide the Settings button"
    $name:pt-BR: "Ocultar o botão Configurações"
    $description: "Ctrl + ,"
    $description:pt-BR: "Ctrl + ,"
  $name: "Action Buttons"
  $name:pt-BR: "Botões de ação"
  $description: "Hidden actions are available in the right-click menu"
  $description:pt-BR: "As ações ocultas continuam disponíveis no menu de contexto"

- historyBehaviorGroup:
  - maxHistoryItems: 20
    $name: "History Limit"
    $name:pt-BR: "Limite do histórico"
    $description: "Up to 50 recent commands. Zero disables the list"
    $description:pt-BR: "Até 50 comandos recentes. O valor 0 desativa a lista"
  - visibleHistoryRows: 5
    $name: "Visible History Rows"
    $name:pt-BR: "Linhas visíveis do histórico"
    $description: "From 3 to 10 rows before scrolling"
    $description:pt-BR: "De 3 a 10 linhas sem rolagem"
  - showTimestamp: true
    $name: "Date and Time in History"
    $name:pt-BR: "Data e hora no histórico"
    $description: "Short date and time formats in history"
    $description:pt-BR: "Formatos curtos de data e hora no histórico"
  - clearInitialInput: false
    $name: "Clear Input on Open"
    $name:pt-BR: "Limpar o campo de entrada ao abrir"
    $description: "Empty input field when the window opens"
    $description:pt-BR: "O campo de entrada fica vazio ao abrir a janela"
  - clearStoredHistory: false
    $name: "Clear History"
    $name:pt-BR: "Limpar o histórico"
    $description: "Recent commands are hidden from the mod history after saving"
    $description:pt-BR: "Oculta os comandos recentes no histórico do mod ao salvar"
  - taskbarClickAction: minimize
    $name: "Taskbar Icon"
    $name:pt-BR: "Ícone da barra de tarefas"
    $description: "Action when the taskbar icon is clicked"
    $description:pt-BR: "Ação ao clicar no ícone da barra de tarefas"
    $options:
    - minimize: Minimize / Restore
    - close: Close
    - hidden: Hide icon
    $options:pt-BR:
    - minimize: Minimizar ou restaurar
    - close: Fechar
    - hidden: Ocultar o ícone
  - closeOnClickOutside: true
    $name: "Close on Click Outside"
    $name:pt-BR: "Fechar ao clicar fora"
    $description: "Clicking outside closes the window"
    $description:pt-BR: "A janela fecha ao clicar fora dela"
  - runAsAdmin: false
    $name: "Elevate by Default"
    $name:pt-BR: "Executar como administrador por padrão"
    $description: "Run as administrator. Ctrl + Shift + Enter switches privileges for the current command"
    $description:pt-BR: "Executa como administrador. Ctrl + Shift + Enter alterna os privilégios do comando atual"
  - adminIndicatorPlacement: panel
    $name: "Indicator Placement"
    $name:pt-BR: "Posição do indicador"
    $description: "Where the administrator launch status appears"
    $description:pt-BR: "Local do indicador de execução como administrador"
    $options:
    - panel: Separate panel
    - field: Inline indicator
    $options:pt-BR:
    - panel: Painel separado
    - field: No campo de entrada
  - ctrlEnterSwitchesPrivileges: false
    $name: "Switch Privileges with Ctrl + Enter"
    $name:pt-BR: "Alternar privilégios com Ctrl + Enter"
    $description: "Additional shortcut to switch privileges for the current command"
    $description:pt-BR: "Atalho adicional para alternar os privilégios do comando atual"
  $name: "Behavior"
  $name:pt-BR: "Comportamento"

- customAliases:
  - - alias: "hosts"
      $name: "Short Name"
      $name:pt-BR: "Nome curto"
      $description: "Short name for launching a command"
      $description:pt-BR: "Nome curto para executar um comando"
    - command: 'notepad C:\Windows\System32\drivers\etc\hosts'
      $name: "Command or Path"
      $name:pt-BR: "Comando ou caminho"
      $description: "The command or path launched by the short name"
      $description:pt-BR: "Comando executado ou caminho aberto pelo nome curto"
    - runAsAdmin: true
      $name: "Run as Administrator"
      $name:pt-BR: "Executar como administrador"
      $description: "Elevated privileges for this command"
      $description:pt-BR: "Privilégios elevados para este comando"
  $name: "Commands"
  $name:pt-BR: "Comandos"
  $description: "Set up custom commands to launch programs and files by short name"
  $description:pt-BR: "Configure comandos personalizados para abrir programas e arquivos por nome curto"
- experimentalGroup:
  - macOsUi: false
    $name: "macOS 27 UI Style"
    $description: "Switch both Settings and Run dialog completely to macOS 27 style with traffic lights and San Francisco font"
  - macOsTheme: macos_default
    $name: "macOS 27 Theme"
    $description: "Choose between macOS 27 Default frosted glass and macOS 27 Liquid Glass"
    $options:
    - macos_default: macOS 27 Default
    - macos_liquid_glass: macOS 27 Liquid Glass
  - macOsGlassTint: 20
    $name: "Liquid Glass Clarity (0 = Clear, 100 = Tinted)"
    $description: "Adjust macOS 27 Liquid Glass transparency from 0 (crystal Clear) to 100 (Tinted)"
  - uiFontFamily: segoe_ui
    $name: "Interface Font"
    $description: "Choose between Windows default (Segoe UI) and macOS default (San Francisco / SF Pro)"
    $options:
    - segoe_ui: Windows Default (Segoe UI)
    - sf_pro: macOS Default (San Francisco)
  $name: "Experimental"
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
#include <windows.h>
#include <sddl.h>
#include <commdlg.h>
#include <dwmapi.h>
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
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <propsys.h>
#include <commctrl.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <d3d11_4.h>
#include <d3dcompiler.h>
#include <dcomp.h>
#include <dxgi1_2.h>
#include <inspectable.h>
#include <wrl/client.h>
#include <dwrite.h>
#include <wincodec.h>
#include <imm.h>
#include <roapi.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <thread>
#include <intrin.h>
#include <cstring>
#include <cwchar>
#include <cmath>
#include <string>
#include <string_view>
#include <array>
#include <vector>
#include <optional>
#include <algorithm>
#include <atomic>
#include <mutex>
#include <memory>

#include <cstdint>
#ifndef DWMWA_TRANSITIONS_FORCEDISABLED
#define DWMWA_TRANSITIONS_FORCEDISABLED 3
#endif
#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_BORDER_COLOR
#define DWMWA_BORDER_COLOR 34
#endif

// Classic Windows Run Dialog resource & control IDs in shell32.dll
constexpr int kRunDlgComboId        = 12298; // 0x300A (IDD_COMMAND)
constexpr int kRunDlgBrowseId       = 12288; // 0x3000 (IDD_BROWSE)

enum ACCENT_STATE {
    ACCENT_DISABLED = 0,
    ACCENT_ENABLE_GRADIENT = 1,
    ACCENT_ENABLE_TRANSPARENTGRADIENT = 2,
    ACCENT_ENABLE_BLURBEHIND = 3,
    ACCENT_ENABLE_ACRYLICBLURBEHIND = 4,
    ACCENT_ENABLE_HOSTBACKDROP = 5
};

struct ACCENT_POLICY {
    ACCENT_STATE AccentState;
    DWORD AccentFlags;
    DWORD GradientColor;
    DWORD AnimationId;
};

struct WINDOWCOMPOSITIONATTRIBDATA {
    DWORD Attrib;
    PVOID pvData;
    SIZE_T cbData;
};

extern "C" IMAGE_DOS_HEADER __ImageBase;

inline HINSTANCE GetModInstanceHandle() {
    return reinterpret_cast<HINSTANCE>(&__ImageBase);
}

using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
using ShowWindow_t = decltype(&ShowWindow);
using SetForegroundWindow_t = decltype(&SetForegroundWindow);
using SwitchToThisWindow_t = decltype(&SwitchToThisWindow);

ShowWindow_t ShowWindow_Orig = nullptr;
SetForegroundWindow_t SetForegroundWindow_Orig = nullptr;
SwitchToThisWindow_t SwitchToThisWindow_Orig = nullptr;

bool g_fluentMenuClassRegistered = false;
ID2D1Factory* g_pD2DFactory = nullptr;
IDWriteFactory* g_pDWriteFactory = nullptr;
IDWriteRenderingParams* g_pNaturalRenderParams = nullptr;

std::atomic<bool> g_useMacOsFont{false};
static std::wstring g_detectedMacFontFamily;
static std::atomic<bool> g_macFontDetected{false};

// Returns selected UI font: scans installed fonts (including per-user Fonts) for ANY San Francisco / SF Pro variant
const wchar_t* GetPreferredFluentFontFamily() {
    static int s_hasVariableFont = -1;
    if ((s_hasVariableFont == -1 || !g_macFontDetected.load()) && g_pDWriteFactory) {
        IDWriteFontCollection* pCollection = nullptr;
        if (SUCCEEDED(g_pDWriteFactory->GetSystemFontCollection(&pCollection, TRUE)) && pCollection) {
            UINT32 idx = 0;
            BOOL exists = FALSE;
            if (s_hasVariableFont == -1) {
                s_hasVariableFont = (SUCCEEDED(pCollection->FindFamilyName(L"Segoe UI Variable Text", &idx, &exists)) && exists) ? 1 : 0;
            }
            if (!g_macFontDetected.load()) {
                static constexpr const wchar_t* kExactCandidates[] = {
                    L"SF Pro Display", L"SF Pro Text", L"SF Pro", L"SF Pro Rounded",
                    L"San Francisco Display", L"San Francisco Text", L"San Francisco",
                    L"SF UI Display", L"SF UI Text", L".SF NS", L"SFNS", L"Helvetica Neue", L"Inter"
                };
                std::wstring found;
                for (const wchar_t* cand : kExactCandidates) {
                    exists = FALSE;
                    if (SUCCEEDED(pCollection->FindFamilyName(cand, &idx, &exists)) && exists) {
                        found = cand;
                        break;
                    }
                }
                if (found.empty()) {
                    // Fallback prefix scan across all installed font families (catches custom SF-Pro builds)
                    const UINT32 famCount = pCollection->GetFontFamilyCount();
                    for (UINT32 i = 0; i < famCount && found.empty(); ++i) {
                        IDWriteFontFamily* pFam = nullptr;
                        if (SUCCEEDED(pCollection->GetFontFamily(i, &pFam)) && pFam) {
                            IDWriteLocalizedStrings* pNames = nullptr;
                            if (SUCCEEDED(pFam->GetFamilyNames(&pNames)) && pNames) {
                                UINT32 nameLen = 0;
                                if (SUCCEEDED(pNames->GetStringLength(0, &nameLen)) && nameLen > 0 && nameLen < 128) {
                                    std::wstring nm(nameLen + 1, L'\0');
                                    if (SUCCEEDED(pNames->GetString(0, nm.data(), nameLen + 1))) {
                                        nm.resize(nameLen);
                                        if (_wcsnicmp(nm.c_str(), L"SF Pro", 6) == 0 ||
                                            _wcsnicmp(nm.c_str(), L"SF-Pro", 6) == 0 ||
                                            _wcsnicmp(nm.c_str(), L"San Francisco", 13) == 0 ||
                                            _wcsnicmp(nm.c_str(), L"SF UI", 5) == 0 ||
                                            _wcsnicmp(nm.c_str(), L"SF Compact", 10) == 0 ||
                                            _wcsnicmp(nm.c_str(), L"Helvetica", 9) == 0) {
                                            found = nm;
                                        }
                                    }
                                }
                                pNames->Release();
                            }
                            pFam->Release();
                        }
                    }
                }
                g_detectedMacFontFamily = found;
                g_macFontDetected.store(true);
            }
            pCollection->Release();
        }
    }
    if (g_useMacOsFont.load() && !g_detectedMacFontFamily.empty()) {
        return g_detectedMacFontFamily.c_str();
    }
    return (s_hasVariableFont == 1) ? L"Segoe UI Variable Text" : L"Segoe UI";
}

void ApplyFluentTextRenderingToRT(ID2D1RenderTarget* pRT) {
    if (!pRT) return;
    pRT->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    if (g_pNaturalRenderParams) {
        pRT->SetTextRenderingParams(g_pNaturalRenderParams);
    }
}

// --- CPU Policy for Liquid Glass Surface ---

bool GlassCpuAllowed(std::string_view vendor, unsigned family, unsigned model, std::string brand) {
    for (auto& ch : brand) {
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
    }
    if (vendor == "AuthenticAMD") {
        return family == 0x17 || family == 0x19 || family == 0x1A;
    }
    if (vendor != "GenuineIntel") return false;
    if (brand.find("core") != std::string::npos) {
        if (brand.find("ultra") != std::string::npos) return true;
        for (auto marker : { "i3-", "i5-", "i7-", "i9-" }) {
            auto at = brand.find(marker);
            if (at == std::string::npos) continue;
            at += 3;
            size_t end = at;
            while (end < brand.size() && brand[end] >= '0' && brand[end] <= '9') ++end;
            auto digits = brand.substr(at, end - at);
            if (digits.empty()) return false;
            if (digits.size() == 3) return false;
            if (digits.size() == 1) return digits[0] >= '7';
            unsigned generation = digits[0] - '0';
            if (digits.size() >= 5 || (digits.size() == 4 && end < brand.size() && brand[end] == 'g')) {
                generation = generation * 10 + digits[1] - '0';
            }
            return generation >= 7;
        }
    }
    if (family != 6) return false;
    switch (model) {
        case 0x8E: case 0x9E: case 0x66: case 0x7D: case 0x7E:
        case 0xA5: case 0xA6: case 0x8C: case 0x8D: case 0xA7:
        case 0x97: case 0x9A: case 0xB7: case 0xBA: case 0xBF:
        case 0xAA: case 0xAC: case 0xC5: case 0xC6: case 0xBD:
            return true;
        default:
            return false;
    }
}

bool DetectGlassCpuSupport() {
#if defined(_M_X64) || defined(__x86_64__)
    int info[4]{};
    __cpuid(info, 0);
    if (info[0] < 1) return false;
    char vendor[13]{};
    std::memcpy(vendor, &info[1], 4);
    std::memcpy(vendor + 4, &info[3], 4);
    std::memcpy(vendor + 8, &info[2], 4);
    __cpuid(info, 1);
    unsigned signature = static_cast<unsigned>(info[0]);
    unsigned baseFamily = (signature >> 8) & 15, family = baseFamily, model = (signature >> 4) & 15;
    if (baseFamily == 15) family += (signature >> 20) & 255;
    if (baseFamily == 6 || baseFamily == 15) model |= ((signature >> 16) & 15) << 4;
    char brand[49]{};
    __cpuid(info, static_cast<int>(0x80000000u));
    if (static_cast<unsigned>(info[0]) >= 0x80000004u) {
        for (unsigned i = 0; i < 3; ++i) {
            __cpuid(info, static_cast<int>(0x80000002u + i));
            std::memcpy(brand + i * 16, info, 16);
        }
    }
    return GlassCpuAllowed(vendor, family, model, brand);
#else
    return false;
#endif
}

bool g_glassCpuSupported = false;

enum class SurfaceTheme { Glass, Blur, Solid };
enum class ColorMode { Auto, Dark, Light };

struct LocalizedStrings {
    const wchar_t* placeholder;
    const wchar_t* browseBtn;
    const wchar_t* runBtn;
    const wchar_t* exitBtn;
    const wchar_t* todayPrefix;
    const wchar_t* browseTitle;
    const wchar_t* browseFilter;
    const wchar_t* appTag;
};

struct CommandAlias {
    std::wstring alias;
    std::wstring command;
    bool runAsAdmin = false;
};

enum class DialogLayout { Classic = 0, Pill = 1, Fluent = 2 };
enum class DialogWidthPreset { Default, Narrow, Wide };
enum class RunEnterAction { Normal, InvertElevation, Terminal };
enum class TaskbarIconMode { MinimizeRestore, Close, Hidden };

constexpr std::array<const wchar_t*, 3> kTaskbarIconModeValues{L"minimize", L"close", L"hidden"};

constexpr TaskbarIconMode ParseTaskbarIconMode(std::wstring_view setting) {
    if (setting == kTaskbarIconModeValues[1]) return TaskbarIconMode::Close;
    if (setting == kTaskbarIconModeValues[2]) return TaskbarIconMode::Hidden;
    return TaskbarIconMode::MinimizeRestore;
}

constexpr int kMaxHistoryItems = 50;

constexpr RunEnterAction ResolveRunEnterAction(bool ctrlSwitchesPrivileges, bool shift, bool ctrl) {
    if (ctrl && (shift || ctrlSwitchesPrivileges)) return RunEnterAction::InvertElevation;
    return shift ? RunEnterAction::Terminal : RunEnterAction::Normal;
}

constexpr bool ResolveRunElevation(bool defaultAdmin, RunEnterAction action) {
    return defaultAdmin != (action == RunEnterAction::InvertElevation);
}

constexpr bool ResolveRunElevationIndicator(bool defaultAdmin, RunEnterAction action, bool inlineIndicator) {
    return (!inlineIndicator || action != RunEnterAction::Terminal) && ResolveRunElevation(defaultAdmin, action);
}

constexpr int GetLayoutWidthDip(DialogLayout layout, DialogWidthPreset preset) {
    const int width = layout == DialogLayout::Pill ? 360 : layout == DialogLayout::Fluent ? 500 : 600;
    switch (preset) {
        case DialogWidthPreset::Narrow: return width * 85 / 100;
        case DialogWidthPreset::Wide: return width * 115 / 100;
        default: return width;
    }
}

constexpr int FitDialogWidth(int requested, int controlWidth, int scaledInputMinimum) {
    return (std::max)(requested, controlWidth + (std::max)(100, scaledInputMinimum));
}
enum class WindowBorderMode { Default, Windows, Off };

constexpr std::array<const wchar_t*, 3> kWindowBorderModeValues{L"default", L"windows", L"off"};

constexpr WindowBorderMode ResolveWindowBorderMode(WindowBorderMode mode, bool highContrast) {
    return highContrast && mode == WindowBorderMode::Default ? WindowBorderMode::Off : mode;
}

enum class RunAction : size_t { Browse, Run, Close, Settings, Count };
constexpr size_t kRunActionCount = static_cast<size_t>(RunAction::Count);
using HiddenActions = std::array<bool, kRunActionCount>;
using ActionWidths = std::array<int, kRunActionCount>;

constexpr ActionWidths VisibleActionWidths(const HiddenActions& hidden, ActionWidths widths) {
    for (size_t i = 0; i < widths.size(); ++i) {
        if (hidden[i]) widths[i] = 0;
    }
    return widths;
}

constexpr std::array<const wchar_t*, kRunActionCount> kHiddenActionKeys{
    L"hideBrowse", L"hideRun", L"hideClose", L"hideSettings"
};

constexpr std::array<const wchar_t*, 3> kDialogLayoutValues{L"classic", L"pill", L"fluent"};

constexpr DialogLayout ParseDialogLayout(std::wstring_view setting) {
    if (setting == kDialogLayoutValues[1]) return DialogLayout::Pill;
    if (setting == kDialogLayoutValues[2]) return DialogLayout::Fluent;
    return DialogLayout::Classic;
}

constexpr int kMinBackgroundOpacityPercent = 12;
constexpr int kDefaultBackgroundOpacityPercent = 60;

constexpr int CatalogOpacityToPercent(int alpha) {
    return (std::clamp(alpha, 30, 255) * 100 + 127) / 255;
}

constexpr int BackgroundOpacityToAlpha(int percent) {
    return (percent * 255 + 50) / 100;
}

struct ModSettings {
    std::wstring language = L"auto";
    std::wstring themePreset = L"windows_blur";
    SurfaceTheme surfaceTheme = SurfaceTheme::Blur;
    ColorMode colorMode = ColorMode::Auto;
    std::wstring customBgColor;
    std::wstring customBorderColor;
    WindowBorderMode windowBorderMode = WindowBorderMode::Default;
    int customCornerRadius = -1;
    int innerCornerRadius = -1;
    std::wstring dialogPosition = L"auto";
    DialogLayout dialogLayout = DialogLayout::Classic;
    DialogWidthPreset dialogWidthPreset = DialogWidthPreset::Default;
    HiddenActions hiddenActions{};
    bool rememberPosition = false;
    int uiScalePercent = 100;
    int customDialogWidth = 0;
    int customBarHeight = 0;
    int customFontSize = 0;
    TaskbarIconMode taskbarIconMode = TaskbarIconMode::MinimizeRestore;
    int glassOpacity = -100;
    int blurOpacity = 255;
    std::wstring customBackgroundPath;
    int backgroundOpacityPercent = kDefaultBackgroundOpacityPercent;
    bool enableAppSuggestions = true;
    int maxHistoryItems = 20;
    int visibleHistoryRows = 5;
    bool showTimestamp = true;
    bool clearInitialInput = false;
    bool closeOnClickOutside = false;
    bool runAsAdmin = false;
    bool inlineAdminIndicator = false;
    bool ctrlEnterSwitchesPrivileges = false;
    bool macOsUi = false;
    std::wstring macOsTheme = L"macos_default";
    int macOsGlassTint = 20;
    std::wstring uiFontFamily = L"segoe_ui";
    std::vector<CommandAlias> customAliases;
};

bool UsesClassicAutoPosition(const ModSettings& s) {
    return s.dialogLayout == DialogLayout::Classic && !s.clearInitialInput &&
           s.maxHistoryItems > 0;
}

std::wstring_view EffectiveDialogPosition(const ModSettings& s) {
    if (s.dialogLayout == DialogLayout::Fluent && s.dialogPosition == L"auto") {
        return L"bottom_left";
    }
    return s.dialogPosition;
}

bool TryParseHexColor(const std::wstring& raw, COLORREF* outRgb) {
    std::wstring s = raw;
    while (!s.empty() && iswspace(s.front())) s.erase(s.begin());
    while (!s.empty() && iswspace(s.back())) s.pop_back();
    if (!s.empty() && s.front() == L'#') s.erase(s.begin());
    if (s.size() != 6) return false;
    unsigned int val = 0;
    for (wchar_t ch : s) {
        val <<= 4;
        if (ch >= L'0' && ch <= L'9') val |= static_cast<unsigned int>(ch - L'0');
        else if (ch >= L'a' && ch <= L'f') val |= static_cast<unsigned int>(10 + (ch - L'a'));
        else if (ch >= L'A' && ch <= L'F') val |= static_cast<unsigned int>(10 + (ch - L'A'));
        else return false;
    }
    if (outRgb) {
        *outRgb = RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
    }
    return true;
}

std::wstring FormatHexColor(COLORREF rgb) {
    wchar_t buf[16] = {};
    swprintf_s(buf, L"#%02X%02X%02X", (int)GetRValue(rgb), (int)GetGValue(rgb), (int)GetBValue(rgb));
    return buf;
}

struct ResolvedThemeVisuals {
    SurfaceTheme surface = SurfaceTheme::Glass;
    bool hasCustomBg = false;
    D2D1_COLOR_F bgColor = D2D1::ColorF(0.12f, 0.12f, 0.15f, 1.0f);
    bool hasCustomBorder = false;
    D2D1_COLOR_F borderColor = D2D1::ColorF(0.32f, 0.34f, 0.40f, 1.0f);
    float cornerRadiusDip = 27.0f;
};

struct ThemeColors {
    D2D1_COLOR_F light;
    D2D1_COLOR_F dark;

    constexpr explicit ThemeColors(D2D1_COLOR_F color) : light(color), dark(color) {}
    constexpr ThemeColors(D2D1_COLOR_F lightColor, D2D1_COLOR_F darkColor)
        : light(lightColor), dark(darkColor) {}

    D2D1_COLOR_F ForMode(bool isLight) const { return isLight ? light : dark; }
};

struct ThemePreset {
    const wchar_t* key;
    const wchar_t* label;
    SurfaceTheme surface;
    float cornerRadiusDip;
    std::optional<ThemeColors> background;
    std::optional<ThemeColors> border;
};

constexpr ThemePreset kThemePresets[] = {
    {L"windows_blur", L"Windows 11 Blur", SurfaceTheme::Blur, 14.0f,
     std::nullopt,
     ThemeColors{{0.0f, 0.0f, 0.0f, 0.12f}, {1.0f, 1.0f, 1.0f, 0.15f}}},
    {L"liquid_glass", L"Liquid Glass", SurfaceTheme::Glass, 27.0f,
     std::nullopt,
     std::nullopt},
    {L"mica_alt", L"Windows 11 Mica", SurfaceTheme::Solid, 12.0f,
     ThemeColors{{0.953f, 0.957f, 0.973f, 0.97f}, {0.133f, 0.137f, 0.153f, 0.97f}},
     ThemeColors{{0.840f, 0.850f, 0.880f, 0.95f}, {0.265f, 0.275f, 0.305f, 0.95f}}},
    {L"fluent_solid", L"Fluent Solid", SurfaceTheme::Solid, 27.0f,
     ThemeColors{{0.965f, 0.968f, 0.980f, 0.98f}, {0.125f, 0.128f, 0.145f, 0.98f}},
     ThemeColors{{0.78f, 0.80f, 0.84f, 0.95f}, {0.28f, 0.30f, 0.35f, 0.95f}}},
    {L"classic_win11", L"Classic Win11", SurfaceTheme::Solid, 10.0f,
     ThemeColors{{0.975f, 0.975f, 0.980f, 0.99f}, {0.145f, 0.148f, 0.160f, 0.99f}},
     ThemeColors{{0.76f, 0.77f, 0.80f, 1.00f}, {0.31f, 0.32f, 0.36f, 1.00f}}},
    {L"midnight_oled", L"Midnight OLED", SurfaceTheme::Solid, 12.0f,
     ThemeColors{{0.043f, 0.043f, 0.058f, 0.99f}},
     ThemeColors{{0.20f, 0.22f, 0.28f, 0.95f}}},
    {L"nord_frost", L"Nord Frost", SurfaceTheme::Solid, 14.0f,
     ThemeColors{{0.180f, 0.204f, 0.251f, 0.98f}},
     ThemeColors{{0.533f, 0.753f, 0.816f, 0.88f}}},
    {L"catppuccin_mocha", L"Catppuccin Mocha", SurfaceTheme::Solid, 14.0f,
     ThemeColors{{0.118f, 0.118f, 0.180f, 0.98f}},
     ThemeColors{{0.706f, 0.745f, 0.996f, 0.82f}}},
    {L"dracula_velvet", L"Dracula Velvet", SurfaceTheme::Solid, 14.0f,
     ThemeColors{{0.157f, 0.165f, 0.212f, 0.98f}},
     ThemeColors{{0.741f, 0.576f, 0.976f, 0.85f}}},
    {L"rose_pine", L"Rosé Pine", SurfaceTheme::Solid, 14.0f,
     ThemeColors{{0.098f, 0.090f, 0.141f, 0.98f}},
     ThemeColors{{0.922f, 0.737f, 0.729f, 0.82f}}},
    {L"emerald_slate", L"Emerald Slate", SurfaceTheme::Solid, 14.0f,
     ThemeColors{{0.067f, 0.118f, 0.110f, 0.98f}},
     ThemeColors{{0.204f, 0.827f, 0.600f, 0.82f}}},
    {L"warm_paper", L"Warm Paper", SurfaceTheme::Solid, 12.0f,
     ThemeColors{{0.980f, 0.969f, 0.949f, 0.99f}},
     ThemeColors{{0.839f, 0.812f, 0.769f, 1.00f}}},
    {L"custom", nullptr, SurfaceTheme::Solid, 14.0f,
     ThemeColors{{0.96f, 0.96f, 0.98f, 0.98f}, {0.12f, 0.12f, 0.15f, 0.98f}},
     ThemeColors{{0.76f, 0.78f, 0.82f, 0.95f}, {0.32f, 0.34f, 0.40f, 0.95f}}},
};

constexpr size_t GetThemePresetIndex(std::wstring_view key) {
    for (size_t i = 0; i < std::size(kThemePresets); ++i) {
        if (key == kThemePresets[i].key) return i;
    }
    return 0; // Windows 11 Blur
}

ResolvedThemeVisuals ResolveEffectiveThemeVisuals(const ModSettings& s, bool isLight) {
    const auto& preset = kThemePresets[GetThemePresetIndex(s.themePreset)];
    ResolvedThemeVisuals v{};
    v.surface = preset.surface;
    v.cornerRadiusDip = preset.cornerRadiusDip;
    if (preset.background) {
        v.hasCustomBg = true;
        v.bgColor = preset.background->ForMode(isLight);
    }
    if (preset.border) {
        v.hasCustomBorder = true;
        v.borderColor = preset.border->ForMode(isLight);
    }

    // User custom overrides from Issue #7693 apply cleanly on top of ANY preset!
    COLORREF rgb = 0;
    if (!s.customBgColor.empty() && TryParseHexColor(s.customBgColor, &rgb)) {
        v.surface = SurfaceTheme::Solid;
        v.hasCustomBg = true;
        v.bgColor = D2D1::ColorF(GetRValue(rgb) / 255.0f, GetGValue(rgb) / 255.0f, GetBValue(rgb) / 255.0f, 1.0f); // lv: fully opaque
    }
    if (!s.customBorderColor.empty() && TryParseHexColor(s.customBorderColor, &rgb)) {
        v.hasCustomBorder = true;
        v.borderColor = D2D1::ColorF(GetRValue(rgb) / 255.0f, GetGValue(rgb) / 255.0f, GetBValue(rgb) / 255.0f, 1.0f);
    }
    if (s.macOsUi && s.customBgColor.empty()) {
        if (s.macOsTheme == L"macos_liquid_glass") {
            v.surface = SurfaceTheme::Glass;
            v.hasCustomBg = false;
            v.hasCustomBorder = false;
            v.cornerRadiusDip = 18.0f;
        } else {
            v.surface = SurfaceTheme::Blur;
            v.hasCustomBg = false;
            v.hasCustomBorder = true;
            v.borderColor = isLight ? D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.14f) : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f);
            v.cornerRadiusDip = 16.0f;
        }
    }
    if (s.customCornerRadius >= 0) {
        v.cornerRadiusDip = static_cast<float>(std::clamp(s.customCornerRadius, 0, 28));
    } else if (s.dialogLayout == DialogLayout::Pill && !s.macOsUi) {
        // Compact Mini-Pill always gets true full-pill roundness when corner radius is Auto
        v.cornerRadiusDip = 27.0f;
    }
    return v;
}



bool g_isExplorerOrTaskmgr = false;
bool g_isTaskManagerProcess = false;
UINT g_msgOpenSettings = 0;
static constexpr const wchar_t* kSettingsHostClassName  = L"WindhawkModernRunSettingsHost_v7";
static constexpr const wchar_t* kWin11SettingsClassName = L"WindhawkModernRunWin11Settings_v6";
bool g_settingsHostClassRegistered = false;
bool g_win11SettingsClassRegistered = false;
std::atomic<HWND> g_hSettingsHostWnd{nullptr};
std::atomic<HWND> g_hWin11SettingsWnd{nullptr};
HANDLE g_hSettingsHostThread = nullptr;
DWORD g_settingsHostThreadId = 0;
std::mutex g_settingsMutex;
ModSettings g_settings;
LocalizedStrings g_i18n = {
    L"Enter a command name or path",
    L"Browse",
    L"Run",
    L"Exit",
    L"Today",
    L"Select an executable program",
    L"Programs (*.exe;*.bat;*.cmd;*.com;*.msc;*.cpl)\0*.exe;*.bat;*.cmd;*.com;*.msc;*.cpl\0All Files (*.*)\0*.*\0\0",
    L"Application"
};

UINT g_msgUninit = 0;
UINT g_msgToggle = 0;
UINT g_msgTaskbarButtonCreated = 0;

enum ToggleAction : WPARAM {
    kActionMinimize = 1,
    kActionRestore = 2,
    kActionToggleWinR = 3,
    kActionReloadSettings = 4,
    kActionDeferredInputUpdate = 5
};

// Base dimensions at 96 DPI
constexpr int kBaseDlgWidth = GetLayoutWidthDip(DialogLayout::Classic, DialogWidthPreset::Default);
constexpr int kLegacyRowHeight      = 38;
constexpr int kBasePanelInset       = 11;
constexpr int kBaseRowHighlightInset = 2;
constexpr int kBaseScrollbarReserve = 12;
constexpr int kLegacyListPadding   = 20;
constexpr int kBaseDetachedGap      = 12;
constexpr int kBaseAdminBannerHeight = 32;
constexpr int kBaseInputBarHeight   = 54;
constexpr int kRunEmblemSize       = 20;
constexpr int kSettingsEmblemSize  = 24;
constexpr int kSettingsControlHeight = 32;
constexpr int kSettingsCardInset = 18;
namespace SettingsStyle {
constexpr int windowWidth = 928;
constexpr int windowHeight = 808;
constexpr int minWidth = 808;
constexpr int minHeight = 460;
constexpr int sidebarWidth = 238;
constexpr int compactSidebarWidth = 196;
constexpr int pageInset = 26;
constexpr int headingHeight = 72;
constexpr int rowHeight = 68;
constexpr int groupGap = 12;
constexpr int controlWidth = 210;
constexpr int controlGap = 8;
constexpr int toggleWidth = 40;
constexpr int toggleHeight = 20;
constexpr int textGap = 12;
constexpr int controlRadius = 4;
constexpr int textInset = 6;
constexpr int titleBandHeight = 24;
constexpr int dialogWidth = 448;
constexpr int dialogButtonWidth = 106;
constexpr int dialogFieldInset = 10;
constexpr int floatingButtonSize = 48;
constexpr int floatingButtonInset = 16;
constexpr float labelSize = 13.5f;
constexpr float controlTextSize = 12.5f;
constexpr float descriptionSize = 11.5f;
}
constexpr UINT_PTR kTimerCaret              = 9010;
constexpr UINT_PTR kTimerLuminance          = 9011;
constexpr UINT_PTR kTimerOpenAnim           = 9014;
constexpr UINT_PTR kTimerBgMedia            = 9012;
constexpr int kModernEditId         = 9901;
constexpr size_t kMaxMruEntries     = kMaxHistoryItems;

int DpiScale(int value, UINT dpi, int uiScalePercent = 100) {
    return MulDiv(value, static_cast<int>(dpi) * std::clamp(uiScalePercent, 80, 140), 96 * 100);
}

float DpiScaleF(float value, UINT dpi, int uiScalePercent = 100) {
    return value * (static_cast<float>(dpi) / 96.0f) * (std::clamp(uiScalePercent, 80, 140) / 100.0f);
}

bool IsHighContrastActive() {
    HIGHCONTRASTW hc = { sizeof(hc) };
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
           (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
}

bool IsSystemAppLightTheme() {
    DWORD val = 0;
    DWORD cb = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme",
                     RRF_RT_REG_DWORD, nullptr, &val, &cb) == ERROR_SUCCESS) {
        return val != 0;
    }
    return false;
}

D2D1_COLOR_F GetSystemAccentColorF() {
    DWORD colorization = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&colorization, &opaque))) {
        BYTE r = (colorization >> 16) & 0xFF;
        BYTE g = (colorization >> 8) & 0xFF;
        BYTE b = colorization & 0xFF;
        if (r != 0 || g != 0 || b != 0) {
            return D2D1::ColorF(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
        }
    }
    return D2D1::ColorF(0.10f, 0.47f, 0.83f, 1.0f);
}

bool WindowsUsesAccentBorder() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                        L"ColorPrevalence", RRF_RT_REG_DWORD, nullptr, &value,
                        &size) == ERROR_SUCCESS && value != 0;
}

D2D1_COLOR_F GetWindowsBorderColor(bool highContrast, bool active, bool isLight, bool isFlyout) {
    if (highContrast) {
        const COLORREF color = GetSysColor(COLOR_WINDOWTEXT);
        return D2D1::ColorF(GetRValue(color) / 255.0f, GetGValue(color) / 255.0f, GetBValue(color) / 255.0f);
    }
    if (active && WindowsUsesAccentBorder()) return GetSystemAccentColorF();

    // Match WinUI's SurfaceStrokeColorFlyout and SurfaceStrokeColorDefault resources.
    if (isFlyout) return D2D1::ColorF(0x000000, (isLight ? 15.0f : 51.0f) / 255.0f);
    return D2D1::ColorF(0x757575, 102.0f / 255.0f);
}

// --- Real-Time iOS 26 Optical Liquid Glass Snapshot, Gaussian Blur & 3D Snell's-Law Lens Refraction Engine ---

struct CleanDesktopSnapshot {
    std::vector<DWORD> pixels;
    int monX = 0;
    int monY = 0;
    int monW = 0;
    int monH = 0;
    ULONGLONG captureTick = 0;
    bool valid = false;
};

static std::mutex g_desktopSnapMutex;
static CleanDesktopSnapshot g_desktopSnap;

struct BevelPixelLUT {
    uint32_t dstIdx;
    int16_t dxR, dyR;
    int16_t dxG, dyG;
    int16_t dxB, dyB;
    uint8_t crispMix;
    uint8_t alpha;
    uint16_t invFr;
    uint16_t frR_255, frG_255, frB_255;
    uint16_t trR_a, trG_a, trB_a;
    uint8_t sheenR, sheenG, sheenB;
};

struct InteriorRowSpan {
    int y;
    int xStart, xEnd;
    int dyG;
};

struct OpticalLensGeometryLUT {
    int w = 0;
    int h = 0;
    int topAreaH = 0;
    int gapH = 0;
    int adminBannerH = 0;
    int adminGapH = 0;
    UINT dpi = 0;
    int glassPct = -9999;
    bool isLight = false;
    bool isMenu = false;
    bool anchoredTop = false;
    float cornerRadiusPx = -1.0f;
    bool edgeHighlight = true;
    uint8_t interiorAlpha = 255;
    std::vector<int16_t> interiorDxG;
    std::vector<InteriorRowSpan> interiorSpans;
    std::vector<BevelPixelLUT> bevelPixels;
};

struct PreblurredMonitorCache {
    std::vector<DWORD> softRGB;
    std::vector<DWORD> crispRGB;
    std::vector<DWORD> softPremul;
    std::vector<DWORD> quarterRGB;
    std::vector<DWORD> blurTmp;
    int monX = 0;
    int monY = 0;
    int monW = 0;
    int monH = 0;
    int halfW = 0;
    int halfH = 0;
    int quarterW = 0;
    int quarterH = 0;
    int softRad = -1;
    int crispRad = -1;
    int glassPct = -9999;
    uint8_t bakedAlpha = 0;
    bool isLight = false;
    ULONGLONG snapTick = 0;
};

struct OpticalGlassCache {
    std::vector<DWORD> premulPixels;
    OpticalLensGeometryLUT lut;
    ID2D1Bitmap* pCachedBmp = nullptr;
    ID2D1RenderTarget* pOwnerRT = nullptr;
    int wndX = -99999;
    int wndY = -99999;
    int w = 0;
    int h = 0;
    int topAreaH = -1;
    int gapH = -1;
    int adminBannerH = -1;
    int adminGapH = -1;
    int glassPct = -9999;
    bool isLight = false;
    bool isMenu = false;
    bool anchoredTop = false;
    ULONGLONG snapTick = 0;
};

static std::mutex g_opticalCacheMutex;
static PreblurredMonitorCache g_dlgMonitorBlurCache;
static PreblurredMonitorCache g_menuMonitorBlurCache;
static OpticalGlassCache g_dlgOpticalCache;
static OpticalGlassCache g_menuOpticalCache;

extern std::atomic<HWND> g_hActiveGearMenu;

void ReleaseOpticalCacheBitmap(OpticalGlassCache& c) {
    if (c.pCachedBmp) {
        c.pCachedBmp->Release();
        c.pCachedBmp = nullptr;
    }
    c.pOwnerRT = nullptr;
}

void ReleaseBackdropSnapshot() {
    {
        std::lock_guard<std::mutex> lock(g_desktopSnapMutex);
        g_desktopSnap = {};
    }
    std::lock_guard<std::mutex> lock(g_opticalCacheMutex);
    g_dlgMonitorBlurCache = {};
    g_menuMonitorBlurCache = {};
    ReleaseOpticalCacheBitmap(g_dlgOpticalCache);
    ReleaseOpticalCacheBitmap(g_menuOpticalCache);
    g_dlgOpticalCache = {};
    g_menuOpticalCache = {};
}

bool IsWdaExcludeFromCaptureSupported() {
    static int s_supported = -1;
    if (s_supported == -1) {
        s_supported = 0;
        if (HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll")) {
            using RtlGetVersion_t = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);
            if (auto pRtlGetVersion = reinterpret_cast<RtlGetVersion_t>(GetProcAddress(hNtdll, "RtlGetVersion"))) {
                RTL_OSVERSIONINFOW rovi = { sizeof(rovi) };
                if (pRtlGetVersion(&rovi) == 0) {
                    if (rovi.dwMajorVersion > 10 ||
                        (rovi.dwMajorVersion == 10 && rovi.dwBuildNumber >= 19041)) {
                        s_supported = 1;
                    }
                }
            }
        }
    }
    return s_supported == 1;
}

void DisableWindowDwmTransitions(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) return;
    BOOL disable = TRUE;
    DwmSetWindowAttribute(hWnd, DWMWA_TRANSITIONS_FORCEDISABLED, &disable, sizeof(disable));
}

void SetWindowDwmCloak(HWND hWnd, bool cloak) {
    if (!hWnd || !IsWindow(hWnd)) return;
    BOOL val = cloak ? TRUE : FALSE;
    DwmSetWindowAttribute(hWnd, DWMWA_CLOAK, &val, sizeof(val));
}

////////////////////////////////////////////////////////////////////////////////
// lv: GPU engine.
//
// The dialog is drawn by the GPU instead of the CPU:
// - A window of our own (the "host"), owned by the dialog and exactly over
//   it, shows two DirectComposition surfaces: the glass and the content.
// - The glass is live: the monitor is captured on the GPU (Windows Graphics
//   Capture, the dialog and the host excluded), blurred and tinted with
//   Direct2D effects, and bent into the liquid-glass lens by a pixel shader
//   that does, per pixel, what BuildOpticalLensGeometryLUT and
//   DrawOpticalLiquidGlassBackdrop do on the CPU. A new frame of the glass is
//   made only when something behind the dialog changes, at most once per
//   screen refresh.
// - The content (text, rows, icons, buttons) is the mod's own Direct2D
//   drawing, into a GPU bitmap instead of a DIB.
// - Open and close animate in the compositor itself (DirectComposition
//   animations), at the screen's refresh: slow, fast, slow, with a fade.
// - The dialog keeps its layered window only as an invisible click shape.
// If anything fails, the dialog goes back to the CPU renderer.

namespace lvgpu {

using Microsoft::WRL::ComPtr;
namespace wgc = winrt::Windows::Graphics::Capture;
namespace wgdx = winrt::Windows::Graphics::DirectX;

constexpr GUID kIID_IGraphicsCaptureItemInterop{
    0x3628E81B, 0x3CAC, 0x4C60,
    {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
constexpr GUID kIID_IGraphicsCaptureItem{
    0x79C3F95B, 0x31F7, 0x4EC2,
    {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};
constexpr GUID kIID_IDirect3DDxgiInterfaceAccess{
    0xA9B3D012, 0x3DF2, 0x4EE3,
    {0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1}};
constexpr GUID kClsidGaussianBlur{
    0x1feb6d69, 0x2fe6, 0x4ac9,
    {0x8c, 0x58, 0x1d, 0x7f, 0x93, 0xe7, 0xa6, 0xa5}};
constexpr GUID kClsidColorMatrix{
    0x921f03d6, 0x641c, 0x47df,
    {0x85, 0x2d, 0xb4, 0xbb, 0x61, 0x53, 0xae, 0x11}};
constexpr GUID kClsidBorder{
    0x2a2d49c0, 0x4acf, 0x43c7,
    {0x8c, 0x6a, 0x7c, 0x4a, 0x27, 0x87, 0x4d, 0x27}};

struct IGraphicsCaptureItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND window, REFIID riid,
                                              void** result) = 0;
    virtual HRESULT __stdcall CreateForMonitor(HMONITOR monitor, REFIID riid,
                                               void** result) = 0;
};

struct IDirect3DDxgiInterfaceAccess : ::IUnknown {
    virtual HRESULT __stdcall GetInterface(REFIID iid, void** p) = 0;
};

// What DrawOpticalLiquidGlassBackdrop is given for the dialog.
struct GlassParams {
    int w = 0, h = 0;
    int topAreaH = 0, gapH = 0, adminH = 0, adminGapH = 0;
    UINT dpi = 96;
    int glassPct = 0;
    bool isLight = false;
    bool anchoredTop = false;
    float cornerRadiusPx = -1;
    bool edgeHighlight = true;
    int wndX = 0, wndY = 0;
    bool operator==(const GlassParams&) const = default;
};

struct Panel {
    float top, bottom, radius;
};

struct LensShape {
    Panel panels[3];
    int count = 0;
    float bevelW = 0, maxDisp = 0, zoom = 1;
};

// The glass panels as BuildOpticalLensGeometryLUT lays them out.
LensShape GetLensShape(const GlassParams& g) {
    LensShape s;
    bool winBlur = g.glassPct <= -1000;
    bool mac = !winBlur && g.glassPct <= -190;
    float negF = (!winBlur && g.glassPct < 0)
                     ? std::clamp(-g.glassPct, 0, 100) / 100.0f
                     : 0.0f;
    float scale = g.dpi / 96.0f;
    s.zoom = winBlur ? 1.0f : (mac ? 1.055f : (1.018f + 0.022f * negF));
    s.bevelW = winBlur ? 1.5f : scale * (mac ? 20.0f : (13.0f + 5.0f * negF));
    s.maxDisp = winBlur ? 0.0f : scale * (mac ? 26.0f : (11.0f + 13.0f * negF));

    int adminExtra = g.adminH > 0 ? g.adminH + g.adminGapH : 0;
    int remTopH = g.topAreaH - adminExtra;
    int histCardH = remTopH > g.gapH ? remTopH - g.gapH : 0;
    float maxPill = g.dpi * (winBlur ? 14.0f : 27.0f) / 96.0f;
    int barH = (std::max)(2, g.h - g.topAreaH);
    float barR = (std::min)(maxPill, (std::max)(8.0f, barH * 0.5f));
    auto add = [&](float top, float bottom, float radius) {
        if (bottom <= top || s.count >= 3) return;
        if (g.cornerRadiusPx >= 0) {
            radius = std::clamp(g.cornerRadiusPx, 0.0f,
                                (std::max)(0.0f, (std::min)((float)g.w, bottom - top) * 0.5f));
        }
        s.panels[s.count++] = {top, bottom, radius};
    };
    if (!g.anchoredTop) {
        if (histCardH > 0) add(0, (float)histCardH, (std::min)(maxPill, histCardH * 0.5f));
        int adminTop = histCardH > 0 ? histCardH + g.gapH : 0;
        if (g.adminH > 0) {
            add((float)adminTop, (float)(adminTop + g.adminH), (std::min)(maxPill, g.adminH * 0.5f));
        }
        add((float)g.topAreaH, (float)g.h, barR);
    } else {
        add(0, (float)barH, barR);
        int adminTop = barH + g.adminGapH;
        if (g.adminH > 0) {
            add((float)adminTop, (float)(adminTop + g.adminH), (std::min)(maxPill, g.adminH * 0.5f));
        }
        int cardTop = barH + adminExtra + g.gapH;
        if (histCardH > 0 && g.h > cardTop) {
            add((float)cardTop, (float)g.h, (std::min)(maxPill, (g.h - cardTop) * 0.5f));
        }
    }
    return s;
}

// The blur and tint of EnsurePreblurredMonitorCache, as Gaussian sigmas at
// full resolution (its 3-pass box blurs at 1/4 or 1/2 resolution).
struct GlassLook {
    float softSigma, crispSigma, sat, tintW;
    float tint[3];
};

GlassLook GetGlassLook(const GlassParams& g) {
    GlassLook look{};
    bool winBlur = g.glassPct <= -1000;
    bool mac = !winBlur && g.glassPct <= -190;
    auto box = [](int r, float factor) {
        return r > 0 ? factor * std::sqrt((float)(r * (r + 1))) : 1.0f;
    };
    if (mac) {
        float t = std::clamp(-(g.glassPct + 190) / 100.0f, 0.0f, 1.0f);
        int r = t >= 0.08f ? std::clamp((int)std::lround(t * 5.0f), 1, 5) : 0;
        look.softSigma = look.crispSigma = box(r, 2.0f);
        look.sat = 1.22f - 0.16f * t;
        look.tintW = 0.72f * t;
        float c[3] = {g.isLight ? 248.f : 20.f, g.isLight ? 249.f : 22.f, g.isLight ? 252.f : 28.f};
        for (int i = 0; i < 3; i++) look.tint[i] = c[i] / 255.0f;
        return look;
    }
    float posF = g.glassPct > 0 ? std::clamp(g.glassPct, 0, 100) / 100.0f : 0.0f;
    float negF = (!winBlur && g.glassPct < 0) ? std::clamp(-g.glassPct, 0, 100) / 100.0f : 0.0f;
    float baseRad = winBlur ? 11.5f : (9.5f + 2.5f * posF);
    int softRad = std::clamp((int)std::lround(baseRad * g.dpi / 96.0f), 7, 18);
    int crispRad = std::clamp((softRad * 2) / 3, 5, 14);
    look.softSigma = box(softRad, 4.0f);
    look.crispSigma = box(crispRad, 4.0f);
    int winBlurOp = winBlur ? std::clamp(-(g.glassPct + 1000), 0, 255) : 0;
    look.sat = winBlur ? 1.24f
                       : (g.glassPct <= -90 ? 1.35f : (1.15f + 0.10f * negF - 0.08f * posF));
    look.tintW = winBlur ? (0.08f + (winBlurOp / 255.0f) * 0.82f)
                         : (g.glassPct <= -90 ? 0.0f
                                              : (g.glassPct < 0 ? (0.025f + 0.08f * (1.0f - negF))
                                                                : (0.11f + 0.44f * posF)));
    float c[3] = {g.isLight ? 248.f : (winBlur ? 22.f : 18.f),
                  g.isLight ? 249.f : (winBlur ? 23.f : 20.f),
                  g.isLight ? 252.f : (winBlur ? 30.f : 28.f)};
    for (int i = 0; i < 3; i++) look.tint[i] = c[i] / 255.0f;
    return look;
}

// Saturation (the CPU renderer's 77/150/29 luma) then the tint, as one matrix.
D2D1_MATRIX_5X4_F LookMatrix(const GlassLook& look) {
    const float w[3] = {77 / 256.0f, 150 / 256.0f, 29 / 256.0f};
    float s = look.sat, k = 1.0f - look.tintW;
    D2D1_MATRIX_5X4_F m{};
    float* rows[3] = {&m._11, &m._21, &m._31};
    for (int in = 0; in < 3; in++) {
        for (int out = 0; out < 3; out++) {
            rows[in][out] = (w[in] * (1 - s) + (in == out ? s : 0)) * k;
        }
    }
    m._44 = 1;
    m._51 = look.tint[0] * look.tintW;
    m._52 = look.tint[1] * look.tintW;
    m._53 = look.tint[2] * look.tintW;
    return m;
}

constexpr char kShader[] = R"(
cbuffer Params : register(b0) {
    float2 size; float2 rtOffset;
    float2 regionOrigin; float2 regionSize;
    float cx; float invZoomDelta; float bevelW; float maxDisp;
    float edgeHighlight; float panelCount; float pad0; float pad1;
    float4 panelTop; float4 panelBot; float4 panelR;
};
Texture2D softTex : register(t0);
Texture2D crispTex : register(t1);
SamplerState samp : register(s0);

float4 VS(uint id : SV_VertexID) : SV_Position {
    float2 uv = float2((id << 1) & 2, id & 2);
    return float4(uv * float2(2, -2) + float2(-1, 1), 0, 1);
}

float3 Soft(float2 p) { return softTex.SampleLevel(samp, (p - regionOrigin) / regionSize, 0).rgb; }
float3 Crisp(float2 p) { return crispTex.SampleLevel(samp, (p - regionOrigin) / regionSize, 0).rgb; }

float4 PS(float4 pos : SV_Position) : SV_Target {
    float2 px = pos.xy - rtOffset;
    float top = 0, bot = 0, cornerR = 0;
    bool found = false;
    [unroll] for (int j = 0; j < 3; j++) {
        if (!found && j < (int)panelCount && px.y >= panelTop[j] && px.y < panelBot[j]) {
            top = panelTop[j]; bot = panelBot[j]; cornerR = panelR[j]; found = true;
        }
    }
    if (!found) return float4(0, 0, 0, 0);

    float panelH = max(2.0, bot - top);
    float cy = top + panelH * 0.5;
    float hxBox = max(0.0, cx - cornerR);
    float hyBox = max(0.0, panelH * 0.5 - cornerR);
    float dx = px.x - cx, dy = px.y - cy;
    float qx = abs(dx) - hxBox, qy = abs(dy) - hyBox;
    float ox = max(qx, 0.0), oy = max(qy, 0.0);
    float outDist = sqrt(ox * ox + oy * oy);
    float inDist = min(max(qx, qy), 0.0);
    float sdf = outDist + inDist - cornerR;
    if (sdf >= 0.65) return float4(0, 0, 0, 0);

    float edgeAA = saturate(0.65 - sdf);
    float distFromEdge = max(0.0, -sdf);
    float tBevel = distFromEdge < bevelW ? 1.0 - distFromEdge / bevelW : 0.0;
    float2 basePos = px - float2(dx, dy) * invZoomDelta;
    if (tBevel <= 0.0 && edgeAA >= 0.999) {
        return float4(Soft(basePos), 1);
    }

    float2 sgn = float2(dx >= 0 ? 1 : -1, dy >= 0 ? 1 : -1);
    float2 n;
    if (outDist > 1e-4) {
        n = sgn * float2(ox, oy) / outDist;
    } else {
        float maxQ = max(qx, qy);
        float wx = exp(clamp((qx - maxQ) * 0.28, -20.0, 0.0));
        float wy = exp(clamp((qy - maxQ) * 0.28, -20.0, 0.0));
        n = sgn * float2(wx, wy);
        float l = length(n);
        if (l > 1e-4) n /= l;
    }
    float lensCurve = tBevel * tBevel * (0.38 + 0.62 * tBevel);
    float2 disp = -n * lensCurve * maxDisp;
    float2 pR = basePos + disp * 0.86, pG = basePos + disp, pB = basePos + disp * 1.14;
    float3 c = float3(Soft(pR).r, Soft(pG).g, Soft(pB).b);
    if (tBevel > 0.45) {
        float cm = saturate((tBevel - 0.45) / 0.55);
        cm = cm * cm * 0.28;
        float3 crisp = float3(Crisp(pR).r, Crisp(pG).g, Crisp(pB).b);
        c = lerp(c, crisp, cm);
    }
    float lightTL = max(0.0, -0.68 * n.x - 0.73 * n.y);
    float lightBR = max(0.0, 0.68 * n.x + 0.73 * n.y);
    float fresnel = 0;
    if (edgeHighlight > 0.5) {
        fresnel = clamp(pow(tBevel, 2.1) * (0.18 + 0.38 * lightTL + 0.28 * lightBR), 0.0, 0.76);
    }
    float3 sheen = float3((238 + 17 * lightBR) / 255.0, (246 - 6 * lightBR) / 255.0, 1);
    c = c * (1 - fresnel) + sheen * fresnel;
    float a = max(edgeAA, 1.0 / 255.0);
    return float4(c * a, a);
}
)";

struct ShaderParams {
    float size[2], rtOffset[2];
    float regionOrigin[2], regionSize[2];
    float cx, invZoomDelta, bevelW, maxDisp;
    float edgeHighlight, panelCount, pad0, pad1;
    float panelTop[4], panelBot[4], panelR[4];
};

// The GPU device is made once and kept, so the dialog opens without waiting
// for it each time.
struct Shared {
    ComPtr<ID3D11Device> d3d;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGIDevice> dxgi;
    ComPtr<ID2D1Device> d2dDevice;
    ComPtr<ID2D1Multithread> d2dLock;
    wgdx::Direct3D11::IDirect3DDevice captureDevice{nullptr};
    ComPtr<ID3DBlob> vs, ps;
};
std::mutex g_sharedLock;
Shared* g_shared = nullptr;
std::atomic<bool> g_sharedBroken{false};

void ReleaseShared() {
    std::lock_guard<std::mutex> lock(g_sharedLock);
    delete g_shared;
    g_shared = nullptr;
}

bool GetShared(Shared* out) {
    std::lock_guard<std::mutex> lock(g_sharedLock);
    if (g_shared && (g_sharedBroken.exchange(false) ||
                     g_shared->d3d->GetDeviceRemovedReason() != S_OK)) {
        delete g_shared;
        g_shared = nullptr;
    }
    if (!g_shared) {
        auto shared = std::make_unique<Shared>();
        ComPtr<ID2D1Factory1> factory;
        if (!g_pD2DFactory || FAILED(g_pD2DFactory->QueryInterface(IID_PPV_ARGS(&factory))) ||
            FAILED(factory.As(&shared->d2dLock))) {
            Wh_Log(L"GPU renderer: no multithreaded Direct2D 1.1 factory");
            return false;
        }
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
                                            D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                       D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, ARRAYSIZE(levels),
                                       D3D11_SDK_VERSION, &shared->d3d, nullptr, &shared->ctx);
        if (FAILED(hr) || FAILED(hr = shared->d3d.As(&shared->dxgi))) {
            Wh_Log(L"GPU renderer: D3D11CreateDevice failed 0x%08X", (unsigned)hr);
            return false;
        }
        ComPtr<ID3D11Multithread> multithread;
        if (SUCCEEDED(shared->d3d.As(&multithread))) multithread->SetMultithreadProtected(TRUE);
        if (FAILED(hr = factory->CreateDevice(shared->dxgi.Get(), &shared->d2dDevice))) {
            Wh_Log(L"GPU renderer: Direct2D device failed 0x%08X", (unsigned)hr);
            return false;
        }
        using CreateDevice_t = HRESULT(WINAPI*)(IDXGIDevice*, ::IInspectable**);
        static auto createWinrtDevice = (CreateDevice_t)GetProcAddress(
            GetModuleHandleW(L"d3d11.dll"), "CreateDirect3D11DeviceFromDXGIDevice");
        winrt::com_ptr<::IInspectable> inspectable;
        if (!createWinrtDevice ||
            FAILED(hr = createWinrtDevice(shared->dxgi.Get(), inspectable.put()))) {
            Wh_Log(L"GPU renderer: no capture device 0x%08X", (unsigned)hr);
            return false;
        }
        try {
            shared->captureDevice = inspectable.as<wgdx::Direct3D11::IDirect3DDevice>();
            if (!wgc::GraphicsCaptureSession::IsSupported()) {
                Wh_Log(L"GPU renderer: screen capture isn't supported");
                return false;
            }
        } catch (...) {
            Wh_Log(L"GPU renderer: capture setup failed");
            return false;
        }
        g_shared = shared.release();
    }
    *out = *g_shared;
    return true;
}

// Compiled once, kept with the device.
bool GetShaders(ComPtr<ID3DBlob>* vs, ComPtr<ID3DBlob>* ps) {
    {
        std::lock_guard<std::mutex> lock(g_sharedLock);
        if (g_shared && g_shared->vs && g_shared->ps) {
            *vs = g_shared->vs;
            *ps = g_shared->ps;
            return true;
        }
    }
    using D3DCompile_t = decltype(&D3DCompile);
    static auto compile = (D3DCompile_t)GetProcAddress(LoadLibraryW(L"d3dcompiler_47.dll"), "D3DCompile");
    if (!compile) {
        Wh_Log(L"GPU renderer: no shader compiler");
        return false;
    }
    ComPtr<ID3DBlob> errors;
    HRESULT hr = compile(kShader, sizeof(kShader) - 1, "lvglass", nullptr, nullptr, "VS", "vs_4_0",
                         D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, vs->ReleaseAndGetAddressOf(), &errors);
    if (SUCCEEDED(hr)) {
        hr = compile(kShader, sizeof(kShader) - 1, "lvglass", nullptr, nullptr, "PS", "ps_4_0",
                     D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, ps->ReleaseAndGetAddressOf(), &errors);
    }
    if (FAILED(hr)) {
        Wh_Log(L"GPU renderer: shader error 0x%08X %S", (unsigned)hr,
               errors ? (const char*)errors->GetBufferPointer() : "");
        return false;
    }
    std::lock_guard<std::mutex> lock(g_sharedLock);
    if (g_shared) {
        g_shared->vs = *vs;
        g_shared->ps = *ps;
    }
    return true;
}

constexpr double kOpenSeconds = 0.32;
constexpr double kCloseSeconds = 0.24;

// The capture permission request: the unload waits for it, or it would come
// back to code that is gone (P-062).
HANDLE g_accessThread = nullptr;
DWORD WINAPI AccessProc(void*) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        auto request = wgc::GraphicsCaptureAccess::RequestAccessAsync(
            wgc::GraphicsCaptureAccessKind::Borderless);
        if (request.wait_for(std::chrono::seconds(5)) ==
            winrt::Windows::Foundation::AsyncStatus::Started) {
            request.Cancel();
        }
    } catch (...) {
    }
    return 0;
}

class Engine {
public:
    HWND dlg = nullptr;
    HWND host = nullptr;
    std::atomic<bool> failed{false};

    bool Start(HWND dialog);
    bool Stop();  // false: the render thread is still in here, the object must stay.

    // UI thread.
    ID2D1DeviceContext* BeginContent(int w, int h);
    void EndContent(HRESULT hr);
    void SetGlass(const GlassParams& params);
    void Place(int x, int y, int w, int h);
    void ShowHost(bool show);
    void CloakHost(bool cloak);
    void PlayOpen(bool anchoredTop);
    void PlayClose(bool anchoredTop);
    bool Luminance(const RECT& rect, double* lum);
    // Asks for one more redraw of the content at the next screen refresh.
    void RequestFrame() {
        if (!frameWanted.exchange(true)) SetEvent(wake);
    }
    UINT frameMsg = 0;

private:
    // Shared, under m.
    std::mutex m;
    GlassParams glass;
    bool glassOn = false;
    bool glassThisFrame = false;
    bool glassDirty = true;
    int x = 0, y = 0, w = 0, h = 0;
    bool layoutDirty = true;
    int animKind = 0;  // 1 open, 2 close.
    bool animTop = false;
    uint64_t animSerial = 0;
    RECT lumRect{};
    double lumValue = -1;
    ULONGLONG lastOpenTick = 0;

    // The content, drawn by the UI thread, copied by the render thread.
    std::mutex contentLock;
    ComPtr<ID2D1Bitmap1> content;
    int contentW = 0, contentH = 0;
    std::atomic<bool> contentDirty{false};

    ComPtr<ID3D11Device> d3d;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGIDevice> dxgi;
    ComPtr<ID2D1Device> d2dDevice;
    ComPtr<ID2D1Multithread> d2dLock;
    ComPtr<ID2D1DeviceContext> uiDc;
    wgdx::Direct3D11::IDirect3DDevice captureDevice{nullptr};

    HANDLE thread = nullptr;
    HANDLE wake = nullptr;
    HANDLE frameEvent = nullptr;
    HANDLE animCommitted = nullptr;
    HANDLE lumReady = nullptr;
    std::atomic<bool> stop{false};
    std::atomic<bool> frameWanted{false};
    double animCommitTime = 0;
    double openAskedAt = 0;

    // Render thread only.
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<IDCompositionDevice> dcomp;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual> root, glassVisual, contentVisual;
    ComPtr<IDCompositionVirtualSurface> glassSurface, contentSurface;
    ComPtr<IDCompositionEffectGroup> fade;
    ComPtr<IDCompositionTranslateTransform> slide;
    ComPtr<IDCompositionScaleTransform> zoom;
    int surfW = 0, surfH = 0;
    int margin = 32;
    bool glassCleared = true;
    bool glassDrawn = false;

    HMONITOR captureMonitor = nullptr;
    RECT monitorRect{};
    wgc::GraphicsCaptureItem captureItem{nullptr};
    wgc::Direct3D11CaptureFramePool pool{nullptr};
    wgc::GraphicsCaptureSession session{nullptr};
    winrt::event_token frameToken{};

    RECT region{};
    RECT measuredRect{};
    ComPtr<ID3D11Texture2D> monitorTex;
    bool haveMonitor = false;
    ComPtr<ID3D11Texture2D> probeTex;  // lv: SameBackdrop
    HANDLE probeReady = nullptr;
    bool still = false;
    int unchecked = 0;
    ComPtr<ID3D11Texture2D> backdropTex, softTex, crispTex;
    ComPtr<ID2D1Bitmap1> backdropBmp, softBmp, crispBmp, lumTarget, lumRead;
    ComPtr<ID3D11ShaderResourceView> softSrv, crispSrv;
    ComPtr<ID2D1Effect> border, softBlur, crispBlur, softLook, crispLook;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11PixelShader> ps;
    ComPtr<ID3D11Buffer> cb;
    ComPtr<ID3D11SamplerState> sampler;
    bool haveBackdrop = false;
    bool contentReady = false;
    int framesSinceLum = 1000;

    static DWORD WINAPI ThreadProc(void* p) {
        ((Engine*)p)->Run();
        return 0;
    }
    void Run();
    bool CreateTree();
    bool CreateShaders();
    bool EnsureCapture(HMONITOR monitor);
    bool SameBackdrop(wgc::Direct3D11CaptureFrame const& frame, ID3D11Texture2D* fresh);
    void StopCapture();
    bool CopyRegion(ID3D11Texture2D* frame, const GlassParams& g, int w, int h, int pad);
    bool DrawGlass(const GlassParams& g);
    void ClearGlass();
    bool CopyContent();
    void MeasureLuminance(const GlassParams& g);
    void ApplyAnimation(int kind, bool top, int w, int h);
    void Fail(const wchar_t* what, HRESULT hr);
};

Engine* g_engine = nullptr;
// The engine the content is being drawn into right now (UI thread).
Engine* g_drawing = nullptr;
// The panels, for the click shape.
GlassParams g_maskShape;

double NowSeconds() {
    static LARGE_INTEGER frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (double)now.QuadPart / frequency.QuadPart;
}

void Engine::Fail(const wchar_t* what, HRESULT hr) {
    if (!failed.exchange(true)) {
        Wh_Log(L"GPU renderer: %s failed (0x%08X), back to the CPU renderer", what, (unsigned)hr);
        if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET ||
            hr == D2DERR_RECREATE_TARGET) {
            g_sharedBroken = true;
        }
        // The dialog redraws itself on the CPU.
        if (dlg && frameMsg) PostMessageW(dlg, frameMsg, 1, 0);
    }
}

bool Engine::Start(HWND dialog) {
    dlg = dialog;
    frameMsg = RegisterWindowMessageW(L"ModernRunLv.Frame");
    Shared shared;
    if (!GetShared(&shared)) return false;
    d3d = shared.d3d;
    ctx = shared.ctx;
    dxgi = shared.dxgi;
    d2dDevice = shared.d2dDevice;
    d2dLock = shared.d2dLock;
    captureDevice = shared.captureDevice;
    HRESULT hr = d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &uiDc);
    if (FAILED(hr)) {
        Wh_Log(L"GPU renderer: Direct2D context failed 0x%08X", (unsigned)hr);
        return false;
    }

    static ATOM hostClass [[maybe_unused]] = [] {
        WNDCLASSEXW wc{sizeof(wc)};
        // DefWindowProc: nothing of this mod runs in the host window, so it
        // can outlive the mod safely.
        wc.lpfnWndProc = DefWindowProcW;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = L"ModernRunLv.GpuHost";
        return RegisterClassExW(&wc);
    }();
    host = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT |
                               WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                           L"ModernRunLv.GpuHost", L"", WS_POPUP, 0, 0, 1, 1, dlg, nullptr,
                           GetModuleHandleW(nullptr), nullptr);
    if (!host) {
        Wh_Log(L"GPU renderer: host window failed %u", GetLastError());
        return false;
    }
    SetLayeredWindowAttributes(host, 0, 255, LWA_ALPHA);
    BOOL on = TRUE;
    DwmSetWindowAttribute(host, DWMWA_TRANSITIONS_FORCEDISABLED, &on, sizeof(on));
    DwmSetWindowAttribute(host, DWMWA_EXCLUDED_FROM_PEEK, &on, sizeof(on));
    DWORD corner = 1;  // DWMWCP_DONOTROUND
    DwmSetWindowAttribute(host, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
    // Neither window is part of the captured screen behind the glass.
    SetWindowDisplayAffinity(host, 0x00000011 /*WDA_EXCLUDEFROMCAPTURE*/);
    SetWindowDisplayAffinity(dlg, 0x00000011 /*WDA_EXCLUDEFROMCAPTURE*/);
    margin = MulDiv(32, GetDpiForWindow(dlg) ?: 96, 96);

    wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    frameEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    animCommitted = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    lumReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    thread = CreateThread(nullptr, 0, ThreadProc, this, 0, nullptr);
    if (!wake || !frameEvent || !animCommitted || !lumReady || !thread) {
        Wh_Log(L"GPU renderer: thread failed %u", GetLastError());
        return false;
    }

    // Captures without the yellow capture border.
    static std::once_flag access;
    std::call_once(access, [] {
        g_accessThread =
            CreateThread(nullptr, 0, AccessProc, nullptr, 0, nullptr);
    });
    Wh_Log(L"GPU renderer on");
    return true;
}

bool Engine::Stop() {
    stop = true;
    if (wake) SetEvent(wake);
    if (thread) {
        if (WaitForSingleObject(thread, 3000) != WAIT_OBJECT_0) {
            // lv.10: it was deleted anyway, under a thread still drawing with it. The object and the code stay.
            Wh_Log(L"GPU renderer: the render thread didn't stop");
            HMODULE self;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                               reinterpret_cast<LPCWSTR>(&AccessProc), &self);
            if (host) ShowWindowAsync(host, SW_HIDE);
            return false;
        }
        CloseHandle(thread);
        thread = nullptr;
    }
    for (HANDLE* e : {&wake, &frameEvent, &animCommitted, &lumReady, &probeReady}) {
        if (*e) CloseHandle(*e);
        *e = nullptr;
    }
    if (host) {
        if (GetWindowThreadProcessId(host, nullptr) == GetCurrentThreadId()) {
            DestroyWindow(host);
        } else {
            PostMessageW(host, WM_CLOSE, 0, 0);
        }
        host = nullptr;
    }
    if (dlg && IsWindow(dlg)) SetWindowDisplayAffinity(dlg, 0 /*WDA_NONE*/);
    std::lock_guard<std::mutex> lock(contentLock);
    content.Reset();
    uiDc.Reset();
    return true;
}

ID2D1DeviceContext* Engine::BeginContent(int width, int height) {
    if (failed || width <= 0 || height <= 0) return nullptr;
    contentLock.lock();
    if (!content || contentW != width || contentH != height) {
        content.Reset();
        D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        HRESULT hr = uiDc->CreateBitmap(D2D1::SizeU(width, height), nullptr, 0, props, &content);
        if (FAILED(hr)) {
            contentLock.unlock();
            Fail(L"content bitmap", hr);
            return nullptr;
        }
        contentW = width;
        contentH = height;
    }
    uiDc->SetTarget(content.Get());
    uiDc->SetDpi(96, 96);
    {
        std::lock_guard<std::mutex> lock(m);
        glassThisFrame = false;
    }
    return uiDc.Get();
}

void Engine::EndContent(HRESULT hr) {
    uiDc->SetTarget(nullptr);
    contentLock.unlock();
    if (FAILED(hr)) {
        Fail(L"content drawing", hr);
        return;
    }
    {
        std::lock_guard<std::mutex> lock(m);
        if (glassOn != glassThisFrame) {
            glassOn = glassThisFrame;
            glassDirty = true;
        }
    }
    contentDirty = true;
    SetEvent(wake);
}

void Engine::SetGlass(const GlassParams& params) {
    std::lock_guard<std::mutex> lock(m);
    glassThisFrame = true;
    if (!(glass == params)) {
        glass = params;
        glassDirty = true;
    }
}

void Engine::Place(int px, int py, int pw, int ph) {
    {
        std::lock_guard<std::mutex> lock(m);
        if (x == px && y == py && w == pw && h == ph) return;
        x = px;
        y = py;
        w = pw;
        h = ph;
        layoutDirty = true;
    }
    SetWindowPos(host, nullptr, px - margin, py - margin, pw + 2 * margin, ph + 2 * margin,
                 SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOOWNERZORDER);
    SetEvent(wake);
}

void Engine::ShowHost(bool show) {
    if (!host || (IsWindowVisible(host) != FALSE) == show) return;
    if (show) {
        bool recentOpen;
        {
            std::lock_guard<std::mutex> lock(m);
            recentOpen = GetTickCount64() - lastOpenTick < 400;
        }
        ShowWindow(host, SW_SHOWNOACTIVATE);
        if (!recentOpen) PlayOpen(glass.anchoredTop);  // Never shown without its open.
    } else {
        ShowWindow(host, SW_HIDE);
    }
}

void Engine::CloakHost(bool cloak) {
    if (!host) return;
    BOOL value = cloak;
    DwmSetWindowAttribute(host, DWMWA_CLOAK, &value, sizeof(value));
}

void Engine::PlayOpen(bool anchoredTop) {
    {
        std::lock_guard<std::mutex> lock(m);
        ULONGLONG now = GetTickCount64();
        if (animKind == 1 && now - lastOpenTick < 60) return;
        lastOpenTick = now;
        openAskedAt = NowSeconds();
        animKind = 1;
        animTop = anchoredTop;
        animSerial++;
    }
    SetEvent(wake);
}

void Engine::PlayClose(bool anchoredTop) {
    if (!host || !IsWindowVisible(host) || failed) return;
    ResetEvent(animCommitted);
    {
        std::lock_guard<std::mutex> lock(m);
        animKind = 2;
        animTop = anchoredTop;
        animSerial++;
    }
    SetEvent(wake);
    // Like the CPU renderer: the caller goes on once the window is gone.
    if (WaitForSingleObject(animCommitted, 120) != WAIT_OBJECT_0) return;
    while (!failed && NowSeconds() - animCommitTime < kCloseSeconds) {
        if (FAILED(DwmFlush())) Sleep(4);
    }
}

bool Engine::Luminance(const RECT& rect, double* lum) {
    if (failed) return false;
    bool wait;
    {
        std::lock_guard<std::mutex> lock(m);
        lumRect = rect;
        wait = lumValue < 0;
        if (wait) ResetEvent(lumReady);
    }
    SetEvent(wake);
    // Only the first answer is waited for (a moment), so the text has the
    // right colour from the first frame; later ones arrive by themselves.
    if (wait) WaitForSingleObject(lumReady, 150);
    std::lock_guard<std::mutex> lock(m);
    if (lumValue < 0) return false;
    *lum = lumValue;
    return true;
}

bool Engine::CreateShaders() {
    ComPtr<ID3DBlob> vsBlob, psBlob;
    if (!GetShaders(&vsBlob, &psBlob)) {
        Fail(L"the glass shader", E_FAIL);
        return false;
    }
    HRESULT hr;
    D3D11_BUFFER_DESC cbDesc{};
    cbDesc.ByteWidth = sizeof(ShaderParams);
    cbDesc.Usage = D3D11_USAGE_DYNAMIC;
    cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    cbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    D3D11_SAMPLER_DESC sd{};
    sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sd.MaxLOD = D3D11_FLOAT32_MAX;
    if (FAILED(hr = d3d->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &vs)) ||
        FAILED(hr = d3d->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &ps)) ||
        FAILED(hr = d3d->CreateBuffer(&cbDesc, nullptr, &cb)) ||
        FAILED(hr = d3d->CreateSamplerState(&sd, &sampler))) {
        Fail(L"the shader objects", hr);
        return false;
    }
    return true;
}

bool Engine::CreateTree() {
    HRESULT hr;
    if (FAILED(hr = d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &dc)) ||
        FAILED(hr = DCompositionCreateDevice(dxgi.Get(), IID_PPV_ARGS(&dcomp))) ||
        FAILED(hr = dcomp->CreateTargetForHwnd(host, TRUE, &target)) ||
        FAILED(hr = dcomp->CreateVisual(&root)) ||
        FAILED(hr = dcomp->CreateVisual(&glassVisual)) ||
        FAILED(hr = dcomp->CreateVisual(&contentVisual)) ||
        FAILED(hr = dcomp->CreateVirtualSurface(1, 1, DXGI_FORMAT_B8G8R8A8_UNORM,
                                                DXGI_ALPHA_MODE_PREMULTIPLIED, &glassSurface)) ||
        FAILED(hr = dcomp->CreateVirtualSurface(1, 1, DXGI_FORMAT_B8G8R8A8_UNORM,
                                                DXGI_ALPHA_MODE_PREMULTIPLIED, &contentSurface)) ||
        FAILED(hr = dcomp->CreateEffectGroup(&fade)) ||
        FAILED(hr = dcomp->CreateTranslateTransform(&slide)) ||
        FAILED(hr = dcomp->CreateScaleTransform(&zoom))) {
        Fail(L"DirectComposition setup", hr);
        return false;
    }
    ComPtr<IDCompositionTransform> group;
    IDCompositionTransform* parts[] = {zoom.Get(), slide.Get()};
    if (FAILED(hr = dcomp->CreateTransformGroup(parts, 2, &group))) {
        Fail(L"DirectComposition transforms", hr);
        return false;
    }
    root->SetOffsetX((float)margin);
    root->SetOffsetY((float)margin);
    root->SetTransform(group.Get());
    fade->SetOpacity(0.0f);  // Shown by its open animation.
    root->SetEffect(fade.Get());
    glassVisual->SetContent(glassSurface.Get());
    contentVisual->SetContent(contentSurface.Get());
    root->AddVisual(glassVisual.Get(), FALSE, nullptr);
    root->AddVisual(contentVisual.Get(), TRUE, glassVisual.Get());
    target->SetRoot(root.Get());

    const D2D1_PROPERTY_TYPE unused{};
    (void)unused;
    if (FAILED(hr = dc->CreateEffect(kClsidBorder, &border)) ||
        FAILED(hr = dc->CreateEffect(kClsidGaussianBlur, &softBlur)) ||
        FAILED(hr = dc->CreateEffect(kClsidGaussianBlur, &crispBlur)) ||
        FAILED(hr = dc->CreateEffect(kClsidColorMatrix, &softLook)) ||
        FAILED(hr = dc->CreateEffect(kClsidColorMatrix, &crispLook))) {
        Fail(L"Direct2D effects", hr);
        return false;
    }
    border->SetValue(D2D1_BORDER_PROP_EDGE_MODE_X, D2D1_BORDER_EDGE_MODE_CLAMP);
    border->SetValue(D2D1_BORDER_PROP_EDGE_MODE_Y, D2D1_BORDER_EDGE_MODE_CLAMP);
    for (ID2D1Effect* blur : {softBlur.Get(), crispBlur.Get()}) {
        blur->SetInputEffect(0, border.Get());
        blur->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, (UINT32)2 /* QUALITY */);
        blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
    }
    softLook->SetInputEffect(0, softBlur.Get());
    crispLook->SetInputEffect(0, crispBlur.Get());
    for (ID2D1Effect* look : {softLook.Get(), crispLook.Get()}) {
        look->SetValue(D2D1_COLORMATRIX_PROP_CLAMP_OUTPUT, TRUE);
    }

    D2D1_BITMAP_PROPERTIES1 lumProps = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    D2D1_BITMAP_PROPERTIES1 readProps = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_CPU_READ | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    if (FAILED(hr = dc->CreateBitmap(D2D1::SizeU(16, 16), nullptr, 0, lumProps, &lumTarget)) ||
        FAILED(hr = dc->CreateBitmap(D2D1::SizeU(16, 16), nullptr, 0, readProps, &lumRead))) {
        Fail(L"luminance bitmaps", hr);
        return false;
    }
    return CreateShaders();
}

void Engine::StopCapture() {
    try {
        if (session) session.Close();
        if (pool) {
            pool.FrameArrived(frameToken);
            pool.Close();
        }
    } catch (...) {
    }
    session = nullptr;
    pool = nullptr;
    captureItem = nullptr;
    captureMonitor = nullptr;
}

bool Engine::EnsureCapture(HMONITOR monitor) {
    if (monitor == captureMonitor && session) return true;
    StopCapture();
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) return false;
    try {
        auto factory = winrt::get_activation_factory<wgc::GraphicsCaptureItem>();
        ComPtr<IGraphicsCaptureItemInterop> interop;
        HRESULT hr = ((::IUnknown*)winrt::get_abi(factory))
                         ->QueryInterface(kIID_IGraphicsCaptureItemInterop,
                                          (void**)interop.GetAddressOf());
        void* raw = nullptr;
        if (SUCCEEDED(hr)) hr = interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &raw);
        if (FAILED(hr) || !raw) {
            Fail(L"the screen capture item", hr);
            return false;
        }
        captureItem = wgc::GraphicsCaptureItem{raw, winrt::take_ownership_from_abi};
        pool = wgc::Direct3D11CaptureFramePool::CreateFreeThreaded(
            captureDevice, wgdx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, captureItem.Size());
        HANDLE event = frameEvent;
        frameToken = pool.FrameArrived([event](auto&&, auto&&) { SetEvent(event); });
        session = pool.CreateCaptureSession(captureItem);
        try {
            session.IsCursorCaptureEnabled(false);
        } catch (...) {
        }
        try {
            session.IsBorderRequired(false);
        } catch (...) {
        }
        // lv: the capture's own default is one frame every 16 ms (60 fps), whatever the monitor does. And the
        // list of what changed in each frame (SameBackdrop).
        try {
            session.MinUpdateInterval(std::chrono::milliseconds(1));
        } catch (...) {
        }
        try {
            session.DirtyRegionMode(wgc::GraphicsCaptureDirtyRegionMode::ReportOnly);
        } catch (...) {
        }
        session.StartCapture();
    } catch (winrt::hresult_error const& e) {
        Fail(L"the screen capture", e.code().value);
        return false;
    } catch (...) {
        Fail(L"the screen capture", E_FAIL);
        return false;
    }
    captureMonitor = monitor;
    monitorRect = info.rcMonitor;
    haveBackdrop = false;
    haveMonitor = false;
    return true;
}

// lv: the glass's own commits come back as frames, though the dialog isn't in the picture: drawn every time, the
// glass would feed itself for ever. A frame that may be only ours (or that doesn't touch the glass) is compared
// with the last picture (monitorTex); the same rule as shared/lv-vidro.h.
bool Engine::SameBackdrop(wgc::Direct3D11CaptureFrame const& frame, ID3D11Texture2D* fresh) {
    RECT part = region, own{};
    GetWindowRect(host, &own);
    OffsetRect(&part, -monitorRect.left, -monitorRect.top);
    OffsetRect(&own, -monitorRect.left, -monitorRect.top);
    if (IsRectEmpty(&part)) return false;
    bool ours = true;
    try {
        for (auto const& d : frame.DirtyRegions()) {
            const RECT r{d.X, d.Y, d.X + d.Width, d.Y + d.Height};
            RECT hit, both;
            if (!IntersectRect(&hit, &r, &part)) continue;
            UnionRect(&both, &r, &own);
            ours = ours && EqualRect(&both, &own);
        }
    } catch (...) {
    }
    if (!ours && !still && ++unchecked < 8) return false;
    unchecked = 0;
    still = false;
    const UINT rw = part.right - part.left, rh = part.bottom - part.top;
    D3D11_TEXTURE2D_DESC have{};
    if (probeTex) probeTex->GetDesc(&have);
    if (have.Width != rw || have.Height != rh * 2) {
        probeTex.Reset();
        D3D11_TEXTURE2D_DESC td{};
        td.Width = rw;
        td.Height = rh * 2;
        td.MipLevels = td.ArraySize = td.SampleDesc.Count = 1;
        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.Usage = D3D11_USAGE_STAGING;
        td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(d3d->CreateTexture2D(&td, nullptr, &probeTex))) return false;
    }
    if (!probeReady) probeReady = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    ComPtr<IDXGIDevice2> dxgi2;
    if (!probeReady || FAILED(d3d.As(&dxgi2))) return false;
    const D3D11_BOX box{(UINT)part.left, (UINT)part.top, 0, (UINT)part.right, (UINT)part.bottom, 1};
    d2dLock->Enter();
    ctx->CopySubresourceRegion(probeTex.Get(), 0, 0, 0, 0, monitorTex.Get(), 0, &box);
    ctx->CopySubresourceRegion(probeTex.Get(), 0, 0, rh, 0, fresh, 0, &box);
    HRESULT hr = dxgi2->EnqueueSetEvent(probeReady);
    d2dLock->Leave();
    // A GPU too busy to answer in 20 ms: in doubt, it changed.
    if (FAILED(hr) || WaitForSingleObject(probeReady, 20) != WAIT_OBJECT_0) return false;
    D3D11_MAPPED_SUBRESOURCE map{};
    d2dLock->Enter();
    if (SUCCEEDED(ctx->Map(probeTex.Get(), 0, D3D11_MAP_READ, 0, &map))) {
        const BYTE* row = (const BYTE*)map.pData;
        still = true;
        for (UINT yy = 0; yy < rh && still; yy++) {
            still = !memcmp(row + (size_t)yy * map.RowPitch, row + (size_t)(rh + yy) * map.RowPitch, rw * 4);
        }
        ctx->Unmap(probeTex.Get(), 0);
    }
    d2dLock->Leave();
    return still;
}

// The part of the screen around the dialog, from the captured frame.
bool Engine::CopyRegion(ID3D11Texture2D* frame, const GlassParams& g, int width, int height,
                        int pad) {
    RECT want{g.wndX - pad, g.wndY - pad, g.wndX + width + pad, g.wndY + height + pad};
    RECT cut;
    if (!IntersectRect(&cut, &want, &monitorRect)) return false;
    D3D11_TEXTURE2D_DESC fd;
    frame->GetDesc(&fd);
    D3D11_BOX box{(UINT)(cut.left - monitorRect.left), (UINT)(cut.top - monitorRect.top), 0,
                  (UINT)(cut.right - monitorRect.left), (UINT)(cut.bottom - monitorRect.top), 1};
    box.right = (std::min)(box.right, fd.Width);
    box.bottom = (std::min)(box.bottom, fd.Height);
    if (box.right <= box.left || box.bottom <= box.top) return false;
    int rw = box.right - box.left, rh = box.bottom - box.top;
    HRESULT hr = S_OK;
    if (!backdropTex || region.right - region.left != rw || region.bottom - region.top != rh) {
        backdropTex.Reset();
        softTex.Reset();
        crispTex.Reset();
        backdropBmp.Reset();
        softBmp.Reset();
        crispBmp.Reset();
        softSrv.Reset();
        crispSrv.Reset();
        D3D11_TEXTURE2D_DESC td{};
        td.Width = rw;
        td.Height = rh;
        td.MipLevels = 1;
        td.ArraySize = 1;
        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.SampleDesc.Count = 1;
        td.Usage = D3D11_USAGE_DEFAULT;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_TEXTURE2D_DESC rtd = td;
        rtd.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        ComPtr<IDXGISurface> s0, s1, s2;
        D2D1_BITMAP_PROPERTIES1 plain = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        D2D1_BITMAP_PROPERTIES1 targetProps = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_TARGET,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (FAILED(hr = d3d->CreateTexture2D(&td, nullptr, &backdropTex)) ||
            FAILED(hr = d3d->CreateTexture2D(&rtd, nullptr, &softTex)) ||
            FAILED(hr = d3d->CreateTexture2D(&rtd, nullptr, &crispTex)) ||
            FAILED(hr = backdropTex.As(&s0)) || FAILED(hr = softTex.As(&s1)) ||
            FAILED(hr = crispTex.As(&s2)) ||
            FAILED(hr = dc->CreateBitmapFromDxgiSurface(s0.Get(), &plain, &backdropBmp)) ||
            FAILED(hr = dc->CreateBitmapFromDxgiSurface(s1.Get(), &targetProps, &softBmp)) ||
            FAILED(hr = dc->CreateBitmapFromDxgiSurface(s2.Get(), &targetProps, &crispBmp)) ||
            FAILED(hr = d3d->CreateShaderResourceView(softTex.Get(), nullptr, &softSrv)) ||
            FAILED(hr = d3d->CreateShaderResourceView(crispTex.Get(), nullptr, &crispSrv))) {
            backdropTex.Reset();
            Fail(L"the glass textures", hr);
            return false;
        }
        border->SetInput(0, backdropBmp.Get());
    }
    region = {(LONG)box.left + monitorRect.left, (LONG)box.top + monitorRect.top,
              (LONG)box.right + monitorRect.left, (LONG)box.bottom + monitorRect.top};
    d2dLock->Enter();
    ctx->CopySubresourceRegion(backdropTex.Get(), 0, 0, 0, 0, frame, 0, &box);
    d2dLock->Leave();
    return true;
}

bool Engine::DrawGlass(const GlassParams& g) {
    if (!backdropBmp || !softBmp || g.w <= 0 || g.h <= 0) return false;
    GlassLook look = GetGlassLook(g);
    D2D1_MATRIX_5X4_F matrix = LookMatrix(look);
    softBlur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, look.softSigma);
    crispBlur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, look.crispSigma);
    softLook->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX, matrix);
    crispLook->SetValue(D2D1_COLORMATRIX_PROP_COLOR_MATRIX, matrix);
    D2D1_RECT_F all{0, 0, (float)(region.right - region.left), (float)(region.bottom - region.top)};
    for (auto [bmp, effect] : {std::pair{softBmp.Get(), softLook.Get()},
                               std::pair{crispBmp.Get(), crispLook.Get()}}) {
        dc->SetTarget(bmp);
        dc->BeginDraw();
        dc->DrawImage(effect, nullptr, &all, D2D1_INTERPOLATION_MODE_LINEAR,
                      D2D1_COMPOSITE_MODE_SOURCE_COPY);
        HRESULT hr = dc->EndDraw();
        if (FAILED(hr)) {
            dc->SetTarget(nullptr);
            Fail(L"the glass blur", hr);
            return false;
        }
    }
    dc->SetTarget(nullptr);

    LensShape lens = GetLensShape(g);
    ShaderParams p{};
    p.size[0] = (float)g.w;
    p.size[1] = (float)g.h;
    p.regionOrigin[0] = (float)(region.left - g.wndX);
    p.regionOrigin[1] = (float)(region.top - g.wndY);
    p.regionSize[0] = (float)(region.right - region.left);
    p.regionSize[1] = (float)(region.bottom - region.top);
    p.cx = g.w * 0.5f;
    p.invZoomDelta = 1.0f - 1.0f / lens.zoom;
    p.bevelW = lens.bevelW;
    p.maxDisp = lens.maxDisp;
    p.edgeHighlight = g.edgeHighlight ? 1.0f : 0.0f;
    p.panelCount = (float)lens.count;
    for (int i = 0; i < lens.count; i++) {
        p.panelTop[i] = lens.panels[i].top;
        p.panelBot[i] = lens.panels[i].bottom;
        p.panelR[i] = lens.panels[i].radius;
    }

    ComPtr<ID3D11Texture2D> texture;
    POINT offset{};
    int uw = (std::min)(g.w, surfW), uh = (std::min)(g.h, surfH);
    if (uw <= 0 || uh <= 0) return true;
    RECT update{0, 0, uw, uh};
    HRESULT hr = glassSurface->BeginDraw(&update, IID_PPV_ARGS(&texture), &offset);
    if (FAILED(hr)) {
        Fail(L"drawing the glass", hr);
        return false;
    }
    p.rtOffset[0] = (float)offset.x;
    p.rtOffset[1] = (float)offset.y;
    ComPtr<ID3D11RenderTargetView> rtv;
    d2dLock->Enter();
    hr = d3d->CreateRenderTargetView(texture.Get(), nullptr, &rtv);
    D3D11_MAPPED_SUBRESOURCE mapped;
    if (SUCCEEDED(hr) && SUCCEEDED(hr = ctx->Map(cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        memcpy(mapped.pData, &p, sizeof(p));
        ctx->Unmap(cb.Get(), 0);
        D3D11_VIEWPORT viewport{(float)offset.x, (float)offset.y, (float)uw, (float)uh, 0, 1};
        ID3D11ShaderResourceView* srvs[] = {softSrv.Get(), crispSrv.Get()};
        ID3D11RenderTargetView* rtvs[] = {rtv.Get()};
        ctx->OMSetRenderTargets(1, rtvs, nullptr);
        ctx->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
        ctx->OMSetDepthStencilState(nullptr, 0);
        ctx->RSSetState(nullptr);
        ctx->RSSetViewports(1, &viewport);
        ctx->IASetInputLayout(nullptr);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->VSSetShader(vs.Get(), nullptr, 0);
        ctx->GSSetShader(nullptr, nullptr, 0);
        ctx->PSSetShader(ps.Get(), nullptr, 0);
        ctx->PSSetConstantBuffers(0, 1, cb.GetAddressOf());
        ctx->PSSetShaderResources(0, 2, srvs);
        ctx->PSSetSamplers(0, 1, sampler.GetAddressOf());
        ctx->Draw(3, 0);
        ID3D11ShaderResourceView* none[2] = {};
        ctx->PSSetShaderResources(0, 2, none);
        ID3D11RenderTargetView* noTarget[1] = {};
        ctx->OMSetRenderTargets(1, noTarget, nullptr);
    }
    d2dLock->Leave();
    HRESULT endHr = glassSurface->EndDraw();
    if (FAILED(hr) || FAILED(endHr)) {
        Fail(L"the glass shader pass", FAILED(hr) ? hr : endHr);
        return false;
    }
    glassCleared = false;
    glassDrawn = true;
    return true;
}

void Engine::ClearGlass() {
    if (glassCleared || surfW <= 0 || surfH <= 0) return;
    ComPtr<IDXGISurface> surface;
    POINT offset{};
    RECT update{0, 0, surfW, surfH};
    if (FAILED(glassSurface->BeginDraw(&update, IID_PPV_ARGS(&surface), &offset))) return;
    ComPtr<ID2D1Bitmap1> bmp;
    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    if (SUCCEEDED(dc->CreateBitmapFromDxgiSurface(surface.Get(), &props, &bmp))) {
        dc->SetTarget(bmp.Get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        dc->EndDraw();
        dc->SetTarget(nullptr);
    }
    glassSurface->EndDraw();
    glassCleared = true;
    glassDrawn = false;
}

bool Engine::CopyContent() {
    std::lock_guard<std::mutex> lock(contentLock);
    if (!content || surfW <= 0 || surfH <= 0) return true;
    contentDirty = false;
    ComPtr<IDXGISurface> surface;
    POINT offset{};
    RECT update{0, 0, surfW, surfH};
    HRESULT hr = contentSurface->BeginDraw(&update, IID_PPV_ARGS(&surface), &offset);
    if (FAILED(hr)) {
        Fail(L"drawing the content", hr);
        return false;
    }
    ComPtr<ID2D1Bitmap1> bmp;
    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    hr = dc->CreateBitmapFromDxgiSurface(surface.Get(), &props, &bmp);
    if (SUCCEEDED(hr)) {
        dc->SetTarget(bmp.Get());
        dc->BeginDraw();
        dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        D2D1_POINT_2F at{(float)offset.x, (float)offset.y};
        D2D1_RECT_F src{0, 0, (float)(std::min)(contentW, surfW), (float)(std::min)(contentH, surfH)};
        dc->DrawImage(content.Get(), &at, &src, D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
                      D2D1_COMPOSITE_MODE_SOURCE_COPY);
        hr = dc->EndDraw();
        dc->SetTarget(nullptr);
    }
    HRESULT endHr = contentSurface->EndDraw();
    if (FAILED(hr) || FAILED(endHr)) {
        Fail(L"copying the content", FAILED(hr) ? hr : endHr);
        return false;
    }
    contentReady = true;
    return true;
}

// The brightness behind the dialog, like SampleBackdropLuminanceFromSnap: a
// 16x16 grid of the unblurred screen.
void Engine::MeasureLuminance(const GlassParams& g) {
    RECT want;
    {
        std::lock_guard<std::mutex> lock(m);
        want = lumRect;
    }
    if (IsRectEmpty(&want)) want = {g.wndX, g.wndY, g.wndX + g.w, g.wndY + g.h};
    RECT cut;
    if (!backdropBmp || !IntersectRect(&cut, &want, &region)) return;
    D2D1_RECT_F src{(float)(cut.left - region.left), (float)(cut.top - region.top),
                    (float)(cut.right - region.left), (float)(cut.bottom - region.top)};
    dc->SetTarget(lumTarget.Get());
    dc->BeginDraw();
    dc->DrawBitmap(backdropBmp.Get(), D2D1::RectF(0, 0, 16, 16), 1.0f,
                   D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR, &src);
    HRESULT hr = dc->EndDraw();
    dc->SetTarget(nullptr);
    D2D1_MAPPED_RECT mapped;
    if (FAILED(hr) || FAILED(lumRead->CopyFromBitmap(nullptr, lumTarget.Get(), nullptr)) ||
        FAILED(lumRead->Map(D2D1_MAP_OPTIONS_READ, &mapped))) {
        return;
    }
    auto linear = [](BYTE v) {
        double c = v / 255.0;
        return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
    };
    double samples[256];
    double sum = 0;
    for (int yy = 0; yy < 16; yy++) {
        const BYTE* row = mapped.bits + yy * mapped.pitch;
        for (int xx = 0; xx < 16; xx++) {
            const BYTE* px = row + xx * 4;
            double lum = 0.2126 * linear(px[2]) + 0.7152 * linear(px[1]) + 0.0722 * linear(px[0]);
            samples[yy * 16 + xx] = lum;
            sum += lum;
        }
    }
    lumRead->Unmap();
    std::nth_element(samples, samples + 128, samples + 256);
    double value = samples[128] * 0.65 + (sum / 256) * 0.35;
    std::lock_guard<std::mutex> lock(m);
    lumValue = value;
    SetEvent(lumReady);
}

// Slow, fast, slow (cubic ease-in-out), never a spring; the fade comes in
// from where it starts.
void AddEaseInOut(IDCompositionAnimation* a, double duration, float from, float to) {
    double d = duration;
    float delta = to - from;
    a->AddCubic(0, from, 0, 0, (float)(4 * delta / (d * d * d)));
    double k = 2 / d;
    a->AddCubic(d / 2, from + delta / 2, (float)(1.5 * delta * k), (float)(-1.5 * delta * k * k),
                (float)(0.5 * delta * k * k * k));
    a->End(d, to);
}

void Engine::ApplyAnimation(int kind, bool top, int width, int height) {
    bool open = kind == 1;
    double d = open ? kOpenSeconds : kCloseSeconds;
    float distance = (float)MulDiv(16, GetDpiForWindow(dlg) ?: 96, 96) * (top ? -1.0f : 1.0f);
    float scaleFrom = 0.975f;
    zoom->SetCenterX(width * 0.5f);
    zoom->SetCenterY(top ? 0.0f : (float)height);
    ComPtr<IDCompositionAnimation> move, scale, opacity;
    if (FAILED(dcomp->CreateAnimation(&move)) || FAILED(dcomp->CreateAnimation(&scale)) ||
        FAILED(dcomp->CreateAnimation(&opacity))) {
        return;
    }
    AddEaseInOut(move.Get(), d, open ? distance : 0, open ? 0 : distance);
    AddEaseInOut(scale.Get(), d, open ? scaleFrom : 1, open ? 1 : scaleFrom);
    double f = d * 0.6;
    if (open) {
        // Fades in over the first 60%.
        opacity->AddCubic(0, 0, 0, (float)(3 / (f * f)), (float)(-2 / (f * f * f)));
        opacity->AddCubic(f, 1, 0, 0, 0);
        opacity->End(d, 1);
    } else {
        // The reverse: fades out over the last 60%.
        opacity->AddCubic(0, 1, 0, 0, 0);
        opacity->AddCubic(d - f, 1, 0, (float)(-3 / (f * f)), (float)(2 / (f * f * f)));
        opacity->End(d, 0);
    }
    slide->SetOffsetY(move.Get());
    zoom->SetScaleX(scale.Get());
    zoom->SetScaleY(scale.Get());
    fade->SetOpacity(opacity.Get());
}

void Engine::Run() {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {
    }
    if (!CreateTree()) return;
    uint64_t seenSerial = 0;
    LvFrameMeter meter;  // lv: lv-quadros.log
    while (!stop && !failed) {
        HANDLE events[] = {wake, frameEvent};
        bool openWaiting;
        {
            std::lock_guard<std::mutex> lock(m);
            openWaiting = animKind == 1 && animSerial != seenSerial;
        }
        WaitForMultipleObjects(2, events, FALSE, openWaiting ? 4 : 250);
        if (stop) break;
        meter.Begin();  // lv: a glass/content redraw (the open/close are DComp animations).

        GlassParams g;
        bool gOn, gDirty, lDirty;
        int lw, lh, kind;
        bool top;
        uint64_t serial;
        RECT wantLum;
        {
            std::lock_guard<std::mutex> lock(m);
            g = glass;
            gOn = glassOn;
            gDirty = glassDirty;
            glassDirty = false;
            lDirty = layoutDirty;
            layoutDirty = false;
            lw = w;
            lh = h;
            kind = animKind;
            top = animTop;
            serial = animSerial;
            wantLum = lumRect;
        }
        bool commit = false;

        if (lDirty && lw > 0 && lh > 0 && (lw != surfW || lh != surfH)) {
            if (FAILED(glassSurface->Resize(lw, lh)) || FAILED(contentSurface->Resize(lw, lh))) {
                Fail(L"resizing the surfaces", E_FAIL);
                break;
            }
            surfW = lw;
            surfH = lh;
            glassCleared = false;
            glassDrawn = false;
            gDirty = true;
            contentDirty = true;
            commit = true;
        }

        // The screen behind the glass (also for the text colour).
        bool newBackdrop = false;
        bool needCapture = gOn || !IsRectEmpty(&wantLum);
        if (needCapture) {
            RECT around = !IsRectEmpty(&wantLum) && !gOn
                              ? wantLum
                              : RECT{g.wndX, g.wndY, g.wndX + (std::max)(1, g.w), g.wndY + (std::max)(1, g.h)};
            if (!gOn) {
                g.wndX = around.left;
                g.wndY = around.top;
            }
            HMONITOR monitor = MonitorFromRect(&around, MONITOR_DEFAULTTONEAREST);
            if (!EnsureCapture(monitor)) break;
            wgc::Direct3D11CaptureFrame frame{nullptr};
            try {
                for (auto next = pool.TryGetNextFrame(); next; next = pool.TryGetNextFrame()) {
                    if (frame) frame.Close();
                    frame = next;
                }
            } catch (...) {
            }
            bool newFrame = false;
            if (frame) {
                // The pool reuses its buffers: the screen is kept in a copy, so
                // the glass can follow the dialog when only the dialog moves.
                ComPtr<ID3D11Texture2D> frameTex;
                try {
                    ComPtr<IDirect3DDxgiInterfaceAccess> access;
                    auto surface = frame.Surface();
                    if (SUCCEEDED(((::IUnknown*)winrt::get_abi(surface))
                                      ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess,
                                                       (void**)access.GetAddressOf()))) {
                        access->GetInterface(__uuidof(ID3D11Texture2D), (void**)frameTex.GetAddressOf());
                    }
                } catch (...) {
                }
                if (frameTex) {
                    D3D11_TEXTURE2D_DESC fd, md{};
                    frameTex->GetDesc(&fd);
                    if (monitorTex) monitorTex->GetDesc(&md);
                    if (!monitorTex || md.Width != fd.Width || md.Height != fd.Height) {
                        monitorTex.Reset();
                        D3D11_TEXTURE2D_DESC td{};
                        td.Width = fd.Width;
                        td.Height = fd.Height;
                        td.MipLevels = 1;
                        td.ArraySize = 1;
                        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
                        td.SampleDesc.Count = 1;
                        td.Usage = D3D11_USAGE_DEFAULT;
                        HRESULT hr = d3d->CreateTexture2D(&td, nullptr, &monitorTex);
                        if (FAILED(hr)) {
                            Fail(L"the screen copy", hr);
                            break;
                        }
                    }
                    // lv: with the glass drawn, only a picture that changed under it is drawn again.
                    const bool same = haveMonitor && gOn && glassDrawn && SameBackdrop(frame, frameTex.Get());
                    d2dLock->Enter();
                    ctx->CopyResource(monitorTex.Get(), frameTex.Get());
                    d2dLock->Leave();
                    haveMonitor = true;
                    newFrame = !same;
                }
                try {
                    frame.Close();
                } catch (...) {
                }
            }
            if (haveMonitor && (newFrame || gDirty || !EqualRect(&wantLum, &measuredRect))) {
                int cw = gOn ? g.w : around.right - around.left;
                int ch = gOn ? g.h : around.bottom - around.top;
                int pad = 8;
                if (gOn) {
                    pad += (int)(GetGlassLook(g).softSigma * 2.5f + GetLensShape(g).maxDisp);
                }
                if (CopyRegion(monitorTex.Get(), g, cw, ch, pad)) {
                    haveBackdrop = true;
                    newBackdrop = true;
                }
            }
            if (failed) break;
            if (newBackdrop && (++framesSinceLum >= 8 || !EqualRect(&wantLum, &measuredRect))) {
                framesSinceLum = 0;
                measuredRect = wantLum;
                MeasureLuminance(g);
            }
        }

        if (gOn && haveBackdrop && (newBackdrop || gDirty) && surfW > 0) {
            if (!DrawGlass(g)) break;
            commit = true;
        } else if (!gOn && !glassCleared) {
            ClearGlass();
            commit = true;
        }

        if (contentDirty && surfW > 0) {
            if (!CopyContent()) break;
            commit = true;
        }

        // The open waits (a moment) for the first content and glass, so it
        // never fades in an empty frame.
        bool ready = surfW > 0 && contentReady && (!gOn || glassDrawn);
        if (serial != seenSerial && kind == 1 && !ready && NowSeconds() - openAskedAt < 0.2) {
            serial = seenSerial;
        }
        if (serial != seenSerial && kind) {
            seenSerial = serial;
            ApplyAnimation(kind, top, surfW > 0 ? surfW : lw, surfH > 0 ? surfH : lh);
            commit = true;
            if (FAILED(dcomp->Commit())) {
                Fail(L"committing", E_FAIL);
                break;
            }
            animCommitTime = NowSeconds();
            SetEvent(animCommitted);
            commit = false;
            meter.End();
            if (kind == 2) meter.Report(L"vidro");  // lv: the dialog closed.
        }

        if (commit && FAILED(dcomp->Commit())) {
            Fail(L"committing", E_FAIL);
            break;
        }
        bool wantFrame = frameWanted.exchange(false);
        if (commit) meter.End();  // lv
        if (commit || wantFrame) DwmFlush();  // At most one new frame per screen refresh.
        if (wantFrame) PostMessageW(dlg, frameMsg, 0, 0);
    }
    if (!stop && !failed) Fail(L"the render loop", E_FAIL);
    StopCapture();
    if (lumReady) SetEvent(lumReady);
    if (animCommitted) SetEvent(animCommitted);
    if (target) target->SetRoot(nullptr);
    if (dcomp) dcomp->Commit();
    dc.Reset();
}

// The dialog's own layered window stays, invisible, only so clicks land on
// the panels and pass through the gaps: alpha 1 of 255 inside the panels.
struct HitMask {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ old = nullptr;
    DWORD* px = nullptr;
    int w = 0, h = 0;
    GlassParams shape;
    bool filled = false;

    void Free() {
        if (dc) {
            if (old) SelectObject(dc, old);
            DeleteDC(dc);
        }
        if (bmp) DeleteObject(bmp);
        *this = HitMask{};
    }

    bool Prepare(const GlassParams& s) {
        if (!dc || w != s.w || h != s.h) {
            Free();
            if (s.w <= 0 || s.h <= 0) return false;
            dc = CreateCompatibleDC(nullptr);
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
            bmi.bmiHeader.biWidth = s.w;
            bmi.bmiHeader.biHeight = -s.h;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            if (dc) bmp = CreateDIBSection(dc, &bmi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
            if (!dc || !bmp || !px) {
                Free();
                return false;
            }
            old = SelectObject(dc, bmp);
            w = s.w;
            h = s.h;
        }
        if (filled && shape == s) return true;
        shape = s;
        filled = true;
        memset(px, 0, (size_t)w * h * 4);
        LensShape lens = GetLensShape(s);
        for (int i = 0; i < lens.count; i++) {
            const Panel& p = lens.panels[i];
            float r = (std::min)(p.radius, (std::min)((float)w, p.bottom - p.top) * 0.5f);
            int y0 = (std::max)(0, (int)std::floor(p.top));
            int y1 = (std::min)(h, (int)std::ceil(p.bottom));
            for (int y = y0; y < y1; y++) {
                float cy = y + 0.5f;
                float d = 0;
                if (cy < p.top + r) d = p.top + r - cy;
                else if (cy > p.bottom - r) d = cy - (p.bottom - r);
                float inset = d > 0 ? r - std::sqrt((std::max)(0.0f, r * r - d * d)) : 0;
                int x0 = (std::max)(0, (int)std::ceil(inset - 0.5f));
                int x1 = (std::min)(w, (int)std::floor(w - inset + 0.5f));
                DWORD* row = px + (size_t)y * w;
                for (int x = x0; x < x1; x++) row[x] = 0x01000000;
            }
        }
        return true;
    }
};

HitMask g_mask;

// A value that eases from where it is to a new target: slow, fast, slow
// (cubic ease-in-out), never past the target.
struct Tween {
    float from = 0, to = 0;
    double start = 0, duration = 0.14;
    bool set = false;
    bool easeOut = false;  // Starts at full speed, then slows down (no slow start).

    static double Now() { return NowSeconds(); }
    float Value(double now) const {
        if (!set) return to;
        double t = duration > 0 ? (now - start) / duration : 1;
        if (t >= 1) return to;
        if (t <= 0) return from;
        double e = easeOut ? 1 - std::pow(1 - t, 3)
                           : (t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2);
        return from + (float)((to - from) * e);
    }
    bool Running(double now) const { return set && now - start < duration && from != to; }
    // Jumps straight to a value.
    void Snap(float v) {
        from = to = v;
        set = true;
        duration = 0;
    }
    void Go(float target, double now, double seconds) {
        if (set && target == to) return;
        if (!set) {
            Snap(target);
            return;
        }
        from = Value(now);
        to = target;
        start = now;
        duration = seconds;
    }
};

// Motion state of the dialog's content (GPU renderer only).
struct Motion {
    Tween scroll;      // In rows.
    Tween selRow;      // In rows.
    Tween selAlpha;
    int selLast = -1;
    struct RowHover {
        int row;
        Tween alpha;
    };
    std::vector<RowHover> hovers;
    int hoverLast = -2;
    Tween buttons[4];  // Browse, Run, Exit, Gear.
    Tween caretX;
    Tween caretAlpha;
    bool caretWasVisible = true;
    Tween lightX, lightY, lightAlpha;
    bool lightOn = false;
    std::vector<std::wstring> knownRows;
    struct Arrival {
        std::wstring key;
        double start;
    };
    std::vector<Arrival> arrivals;
    double cascadeBase = 0;
    bool running = false;

    void Reset() { *this = Motion{}; }

    float Hover(int row, double now) {
        for (auto& h : hovers) {
            if (h.row == row) return h.alpha.Value(now);
        }
        return 0;
    }
    void SetHovered(int row, double now) {
        if (row == hoverLast) return;
        hoverLast = row;
        bool found = false;
        for (auto& h : hovers) {
            h.alpha.Snap(h.row == row ? 1.0f : 0.0f); // lv: pointer feedback is instant
            found |= h.row == row;
        }
        if (!found && row >= 0) {
            RowHover h{row, {}};
            h.alpha.Snap(1);
            hovers.push_back(h);
        }
        std::erase_if(hovers, [&](const RowHover& h) {
            return h.row != row && !h.alpha.Running(now) && h.alpha.to == 0;
        });
    }
    // 0..1 of a row's arrival (cascade).
    float Arrival(const std::wstring& key, double now) {
        for (auto& a : arrivals) {
            if (a.key == key) {
                double t = (now - a.start) / 0.22;
                if (t >= 1) return 1;
                running = true;
                if (t <= 0) return 0;
                return (float)(t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2);
            }
        }
        return 1;
    }
    // Rows that weren't in the list before come in one after another.
    bool NoteRows(const std::vector<std::wstring>& keys, int firstVisible, double now) {
        std::erase_if(arrivals, [&](const auto& a) { return now - a.start > 0.6; });
        if (keys == knownRows) return false;
        for (size_t i = 0; i < keys.size(); i++) {
            if (std::find(knownRows.begin(), knownRows.end(), keys[i]) == knownRows.end()) {
                int visibleSlot = std::clamp((int)i - firstVisible, 0, 8);
                arrivals.push_back({keys[i], now + 0.028 * visibleSlot});
            }
        }
        knownRows = keys;
        return true;
    }
};

Motion g_motion;

// Icons turned into GPU bitmaps once, not every frame.
struct IconCache {
    ID2D1RenderTarget* owner = nullptr;
    std::vector<std::pair<HICON, winrt::com_ptr<ID2D1Bitmap>>> items;
    void Clear() {
        items.clear();
        owner = nullptr;
    }
};
IconCache g_icons;

}  // namespace lvgpu

// The dialog's engine, if this window has one that works.
lvgpu::Engine* LvGpuFor(HWND hWnd) {
    lvgpu::Engine* e = lvgpu::g_engine;
    return e && hWnd && e->dlg == hWnd && !e->failed ? e : nullptr;
}

void LvGpuDetach(HWND hWnd) {
    lvgpu::Engine* e = lvgpu::g_engine;
    if (!e || (hWnd && e->dlg != hWnd)) return;
    lvgpu::g_engine = nullptr;
    if (e->Stop()) delete e;
    lvgpu::g_mask.Free();
    lvgpu::g_motion.Reset();
    lvgpu::g_icons.Clear();
}

// The host follows the dialog's visibility.
void LvGpuShow(HWND hWnd, bool show) {
    if (lvgpu::Engine* e = LvGpuFor(hWnd)) e->ShowHost(show);
}

bool LvGpuAttach(HWND hWnd) {
    if (lvgpu::g_engine && lvgpu::g_engine->dlg == hWnd) return !lvgpu::g_engine->failed;
    LvGpuDetach(nullptr);
    auto* e = new lvgpu::Engine();
    if (!e->Start(hWnd)) {
        if (e->Stop()) delete e;
        Wh_Log(L"GPU renderer unavailable, the CPU renderer is used");
        return false;
    }
    lvgpu::g_engine = e;
    return true;
}

// Draws the dialog's content into the engine (instead of a DIB) for as long
// as it's alive.
struct LvGpuContentScope {
    lvgpu::Engine* engine = nullptr;
    ID2D1DeviceContext* dc = nullptr;
    HRESULT hr = S_OK;
    LvGpuContentScope(HWND hWnd, int w, int h) {
        engine = LvGpuFor(hWnd);
        if (engine) dc = engine->BeginContent(w, h);
        if (!dc) engine = nullptr;
        lvgpu::g_drawing = engine;
    }
    ~LvGpuContentScope() {
        lvgpu::g_drawing = nullptr;
        if (engine) engine->EndContent(hr);
    }
};

void CaptureCleanMonitorBackdrop(HWND hRefWnd, bool forceExcludeVisible = false) {
    // lv: the GPU renderer captures the screen live itself.
    if (LvGpuFor(hRefWnd)) return;
    HMONITOR hMon = hRefWnd && IsWindow(hRefWnd)
        ? MonitorFromWindow(hRefWnd, MONITOR_DEFAULTTONEAREST)
        : MonitorFromPoint({ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = { sizeof(mi) };
    int monX = 0, monY = 0, monW = GetSystemMetrics(SM_CXSCREEN), monH = GetSystemMetrics(SM_CYSCREEN);
    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        monX = mi.rcMonitor.left;
        monY = mi.rcMonitor.top;
        monW = mi.rcMonitor.right - mi.rcMonitor.left;
        monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
    }
    if (monW <= 0 || monH <= 0 || monW > 7680 || monH > 4320) return;

    const bool useWdaAffinity = IsWdaExcludeFromCaptureSupported();
    std::vector<HWND> excludedHwnds;
    auto excludeWndIfVisible = [&](HWND w) {
        if (w && IsWindow(w) && IsWindowVisible(w)) {
            DWORD cloaked = 0;
            if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
                return;
            }
            if (useWdaAffinity) {
                SetWindowDisplayAffinity(w, 0x00000011 /*WDA_EXCLUDEFROMCAPTURE*/);
            } else {
                SetWindowDwmCloak(w, true);
            }
            excludedHwnds.push_back(w);
        }
    };

    // ALWAYS exclude hRefWnd if it is visible so BitBlt can NEVER capture the Run dialog into its own backdrop!
    if (forceExcludeVisible || (hRefWnd && IsWindow(hRefWnd) && IsWindowVisible(hRefWnd))) {
        excludeWndIfVisible(hRefWnd);
        excludeWndIfVisible(g_hActiveGearMenu.load());
        if (!excludedHwnds.empty()) {
            // Double DwmFlush guarantees DWM has committed WDA_EXCLUDEFROMCAPTURE / DWMWA_CLOAK
            // before BitBlt reads hScreenDC, preventing any self-capture saturation feedback loop.
            DwmFlush();
            DwmFlush();
        }
    }

    HDC hScreenDC = GetDC(nullptr);
    if (hScreenDC) {
        HDC hMemDC = CreateCompatibleDC(hScreenDC);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = monW;
        bmi.bmiHeader.biHeight = -monH;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        DWORD* dibPixels = nullptr;
        HBITMAP hBmp = CreateDIBSection(hMemDC, &bmi, DIB_RGB_COLORS, (void**)&dibPixels, nullptr, 0);
        if (hBmp && dibPixels) {
            HGDIOBJ oldBmp = SelectObject(hMemDC, hBmp);
            if (BitBlt(hMemDC, 0, 0, monW, monH, hScreenDC, monX, monY, SRCCOPY)) {
                GdiFlush();
                std::lock_guard<std::mutex> lock(g_desktopSnapMutex);
                g_desktopSnap.monX = monX;
                g_desktopSnap.monY = monY;
                g_desktopSnap.monW = monW;
                g_desktopSnap.monH = monH;
                g_desktopSnap.pixels.assign(dibPixels, dibPixels + (size_t)monW * (size_t)monH);
                g_desktopSnap.captureTick = GetTickCount64();
                g_desktopSnap.valid = true;
            }
            SelectObject(hMemDC, oldBmp);
            DeleteObject(hBmp);
        }
        DeleteDC(hMemDC);
        ReleaseDC(nullptr, hScreenDC);
    }

    for (HWND w : excludedHwnds) {
        if (IsWindow(w)) {
            if (useWdaAffinity) {
                SetWindowDisplayAffinity(w, 0x00000000 /*WDA_NONE*/);
            } else {
                SetWindowDwmCloak(w, false);
            }
        }
    }
}

// Ultra-fast 3-pass separable sliding-window box blur using fixed-point reciprocal multiplication
void BlurBufferSeparableRGB(std::vector<DWORD>& buf, std::vector<DWORD>& tmp, int w, int h, int radius) {
    if (radius <= 0 || w <= 2 || h <= 2) return;
    radius = std::clamp(radius, 1, (std::min)(w - 1, h - 1) / 2);
    if (radius <= 0) return;
    const uint32_t diam = (uint32_t)(radius * 2 + 1);
    const uint32_t invDiam = (1u << 24) / diam + 1u;

    for (int pass = 0; pass < 3; ++pass) {
        // Horizontal pass: buf -> tmp
        for (int y = 0; y < h; ++y) {
            const DWORD* rowIn = &buf[(size_t)y * w];
            DWORD* rowOut = &tmp[(size_t)y * w];
            uint32_t sumR = 0, sumG = 0, sumB = 0;
            for (int k = -radius; k <= radius; ++k) {
                int idx = std::clamp(k, 0, w - 1);
                DWORD p = rowIn[idx];
                sumR += (p >> 16) & 0xFF;
                sumG += (p >> 8) & 0xFF;
                sumB += p & 0xFF;
            }
            for (int x = 0; x < w; ++x) {
                DWORD r = (sumR * invDiam) >> 24;
                DWORD g = (sumG * invDiam) >> 24;
                DWORD b = (sumB * invDiam) >> 24;
                rowOut[x] = (r << 16) | (g << 8) | b;

                int outIdx = std::clamp(x - radius, 0, w - 1);
                int inIdx  = std::clamp(x + radius + 1, 0, w - 1);
                DWORD pOut = rowIn[outIdx];
                DWORD pIn  = rowIn[inIdx];
                sumR += ((pIn >> 16) & 0xFF) - ((pOut >> 16) & 0xFF);
                sumG += ((pIn >> 8) & 0xFF)  - ((pOut >> 8) & 0xFF);
                sumB += (pIn & 0xFF)         - (pOut & 0xFF);
            }
        }
        // Vertical pass: tmp -> buf
        for (int x = 0; x < w; ++x) {
            uint32_t sumR = 0, sumG = 0, sumB = 0;
            for (int k = -radius; k <= radius; ++k) {
                int iy = std::clamp(k, 0, h - 1);
                DWORD p = tmp[(size_t)iy * w + x];
                sumR += (p >> 16) & 0xFF;
                sumG += (p >> 8) & 0xFF;
                sumB += p & 0xFF;
            }
            for (int y = 0; y < h; ++y) {
                DWORD r = (sumR * invDiam) >> 24;
                DWORD g = (sumG * invDiam) >> 24;
                DWORD b = (sumB * invDiam) >> 24;
                buf[(size_t)y * w + x] = (r << 16) | (g << 8) | b;

                int outY = std::clamp(y - radius, 0, h - 1);
                int inY  = std::clamp(y + radius + 1, 0, h - 1);
                DWORD pOut = tmp[(size_t)outY * w + x];
                DWORD pIn  = tmp[(size_t)inY * w + x];
                sumR += ((pIn >> 16) & 0xFF) - ((pOut >> 16) & 0xFF);
                sumG += ((pIn >> 8) & 0xFF)  - ((pOut >> 8) & 0xFF);
                sumB += (pIn & 0xFF)         - (pOut & 0xFF);
            }
        }
    }
}

constexpr float ClampCornerRadius(float radius, float width, float height) {
    return std::clamp(radius, 0.0f, (std::max)(0.0f, (std::min)(width, height) * 0.5f));
}

void BuildOpticalLensGeometryLUT(OpticalLensGeometryLUT& lut, int w, int h, int topAreaH, int gapH,
                                 UINT dpi, int glassPct, bool isLight, bool isMenuPanel, bool anchoredTop,
                                 int adminBannerH, int adminGapH, float cornerRadiusPx, bool edgeHighlight) {
    lut.w = w;
    lut.h = h;
    lut.topAreaH = topAreaH;
    lut.gapH = gapH;
    lut.adminBannerH = adminBannerH;
    lut.adminGapH = adminGapH;
    lut.dpi = dpi;
    lut.glassPct = glassPct;
    lut.isLight = isLight;
    lut.isMenu = isMenuPanel;
    lut.anchoredTop = anchoredTop;
    lut.cornerRadiusPx = cornerRadiusPx;
    lut.edgeHighlight = edgeHighlight;

    bool isWinBlurMode = (glassPct <= -1000);
    bool isMacCrystalGlass = (!isWinBlurMode && glassPct <= -190);
    float negF = (!isWinBlurMode && glassPct < 0) ? (std::clamp(-glassPct, 0, 100) / 100.0f) : 0.0f;
    const float zoom = isWinBlurMode ? 1.0f : (isMacCrystalGlass ? 1.055f : (1.018f + 0.022f * negF));
    const float invZoomDelta = 1.0f - (1.0f / zoom);

    // Full 255 alpha inside the glass shapes so 0% of unblurred sharp desktop text leaks through,
    // while keeping the glass crystal-clear via ultra-low tintWeight in EnsurePreblurredMonitorCache.
    lut.interiorAlpha = 255;

    const float cx = w * 0.5f;
    lut.interiorDxG.resize(w);
    for (int x = 0; x < w; ++x) {
        float dx = (x + 0.5f) - cx;
        float baseShiftX = -dx * invZoomDelta;
        lut.interiorDxG[x] = (int16_t)std::round(((float)x + baseShiftX) * 0.5f);
    }

    lut.interiorSpans.clear();
    lut.bevelPixels.clear();
    lut.bevelPixels.reserve((size_t)(w + h) * 56);

    int adminExtra = (!isMenuPanel && adminBannerH > 0) ? (adminBannerH + adminGapH) : 0;
    int remTopH = topAreaH - adminExtra;
    int histCardH = (!isMenuPanel && remTopH > gapH) ? (remTopH - gapH) : 0;

    for (int y = 0; y < h; ++y) {
        float panelTop = 0.0f;
        float panelBot = (float)h;
        float cornerR = ClampCornerRadius(
            cornerRadiusPx >= 0.0f ? cornerRadiusPx : DpiScaleF(20.0f, dpi), (float)w, panelBot - panelTop);
        float bevelW   = isWinBlurMode ? 1.5f : (isMacCrystalGlass ? (((float)dpi / 96.0f) * 20.0f) : (((float)dpi / 96.0f) * (13.0f + 5.0f * negF)));
        float maxDisp  = isWinBlurMode ? 0.0f : (isMacCrystalGlass ? (((float)dpi / 96.0f) * 26.0f) : (((float)dpi / 96.0f) * (11.0f + 13.0f * negF)));

        if (!isMenuPanel) {
            float maxPillCorner = (float)dpi * (isWinBlurMode ? 14.0f : 27.0f) / 96.0f;
            int barH = (std::max)(2, h - topAreaH);
            float barPillRadius = (std::min)(maxPillCorner, (std::max)(8.0f, (float)barH * 0.5f));
            if (!anchoredTop) {
                int adminTop = (histCardH > 0) ? (histCardH + gapH) : 0;
                if (histCardH > 0 && y < histCardH) {
                    // Panel 1 (Top): Detached History / Suggestions Card
                    panelTop = 0.0f;
                    panelBot = (float)histCardH;
                    cornerR  = (std::min)(maxPillCorner, (panelBot - panelTop) * 0.5f);
                } else if (adminBannerH > 0 && y >= adminTop && y < adminTop + adminBannerH) {
                    // Panel 2 (Above Input Bar): Amber-Orange Admin Status Pill Box
                    panelTop = (float)adminTop;
                    panelBot = (float)(adminTop + adminBannerH);
                    cornerR  = (std::min)(maxPillCorner, (panelBot - panelTop) * 0.5f);
                } else if (y >= topAreaH) {
                    // Panel 3 (Bottom): Pill Command Input Bar
                    panelTop = (float)topAreaH;
                    panelBot = (float)h;
                    cornerR  = barPillRadius;
                } else {
                    // Transparent separation gaps
                    continue;
                }
            } else {
                int adminTop = barH + adminGapH;
                int cardTop = barH + adminExtra + gapH;
                if (y < barH) {
                    // Panel 1 (Top): Pill Command Input Bar stays fixed at the top when anchoredTop is true!
                    panelTop = 0.0f;
                    panelBot = (float)barH;
                    cornerR  = barPillRadius;
                } else if (adminBannerH > 0 && y >= adminTop && y < adminTop + adminBannerH) {
                    // Panel 2 (Below Input Bar): Amber-Orange Admin Status Pill Box
                    panelTop = (float)adminTop;
                    panelBot = (float)(adminTop + adminBannerH);
                    cornerR  = (std::min)(maxPillCorner, (panelBot - panelTop) * 0.5f);
                } else if (histCardH > 0 && y >= cardTop) {
                    // Panel 3 (Bottom): Detached History / Suggestions Card expands downward!
                    panelTop = (float)cardTop;
                    panelBot = (float)h;
                    cornerR  = (std::min)(maxPillCorner, (panelBot - panelTop) * 0.5f);
                } else {
                    continue;
                }
            }
            bevelW  = isWinBlurMode ? 1.5f : (((float)dpi / 96.0f) * (13.0f + 5.0f * negF));
            maxDisp = isWinBlurMode ? 0.0f : (((float)dpi / 96.0f) * (11.0f + 13.0f * negF));
            if (cornerRadiusPx >= 0.0f) {
                cornerR = ClampCornerRadius(cornerRadiusPx, (float)w, panelBot - panelTop);
            }
        }

        float panelH = (std::max)(2.0f, panelBot - panelTop);
        float cy = panelTop + panelH * 0.5f;
        float hxBox = (std::max)(0.0f, cx - cornerR);
        float hyBox = (std::max)(0.0f, panelH * 0.5f - cornerR);

        float dy = (y + 0.5f) - cy;
        float qy = std::fabs(dy) - hyBox;
        float oy = (std::max)(qy, 0.0f);
        float baseShiftY = -dy * invZoomDelta;
        int rowDyG = (int)std::round(((float)y + baseShiftY) * 0.5f);

        int spanStart = -1;
        for (int x = 0; x < w; ++x) {
            float dx = (x + 0.5f) - cx;
            float qx = std::fabs(dx) - hxBox;
            float ox = (std::max)(qx, 0.0f);

            float outDist = std::sqrt(ox * ox + oy * oy);
            float inDist  = (std::min)((std::max)(qx, qy), 0.0f);
            float sdf     = outDist + inDist - cornerR;

            // Outside the rounded pill/squircle boundary -> 100% transparent
            if (sdf >= 0.65f) {
                if (spanStart >= 0) {
                    lut.interiorSpans.push_back({ y, spanStart, x, rowDyG });
                    spanStart = -1;
                }
                continue;
            }

            float edgeAA = std::clamp(0.65f - sdf, 0.0f, 1.0f);
            float distFromEdge = (std::max)(0.0f, -sdf);
            float tBevel = (distFromEdge < bevelW) ? (1.0f - distFromEdge / bevelW) : 0.0f;

            if (tBevel <= 0.0f && edgeAA >= 0.999f) {
                if (spanStart < 0) spanStart = x;
                continue;
            }
            if (spanStart >= 0) {
                lut.interiorSpans.push_back({ y, spanStart, x, rowDyG });
                spanStart = -1;
            }

            float nx = 0.0f, ny = 0.0f;
            if (outDist > 1e-4f) {
                nx = (dx >= 0.0f ? 1.0f : -1.0f) * (ox / outDist);
                ny = (dy >= 0.0f ? 1.0f : -1.0f) * (oy / outDist);
            } else {
                float maxQ = (std::max)(qx, qy);
                float wx = std::exp(std::clamp((qx - maxQ) * 0.28f, -20.0f, 0.0f));
                float wy = std::exp(std::clamp((qy - maxQ) * 0.28f, -20.0f, 0.0f));
                nx = (dx >= 0.0f ? 1.0f : -1.0f) * wx;
                ny = (dy >= 0.0f ? 1.0f : -1.0f) * wy;
                float nLen = std::sqrt(nx * nx + ny * ny);
                if (nLen > 1e-4f) { nx /= nLen; ny /= nLen; }
            }

            float baseShiftX = -dx * invZoomDelta;
            float lensCurve = tBevel * tBevel * (0.38f + 0.62f * tBevel);
            float dispX = -nx * lensCurve * maxDisp;
            float dispY = -ny * lensCurve * maxDisp;

            BevelPixelLUT bp{};
            bp.dstIdx = (uint32_t)((size_t)y * w + x);
            bp.dxR = (int16_t)std::round(((float)x + baseShiftX + dispX * 0.86f) * 0.5f);
            bp.dyR = (int16_t)std::round(((float)y + baseShiftY + dispY * 0.86f) * 0.5f);
            bp.dxG = (int16_t)std::round(((float)x + baseShiftX + dispX * 1.00f) * 0.5f);
            bp.dyG = (int16_t)std::round(((float)y + baseShiftY + dispY * 1.00f) * 0.5f);
            bp.dxB = (int16_t)std::round(((float)x + baseShiftX + dispX * 1.14f) * 0.5f);
            bp.dyB = (int16_t)std::round(((float)y + baseShiftY + dispY * 1.14f) * 0.5f);

            // Keep crispMix subtle and using blurred crispRGB so background text is NEVER legible at the edges
            if (tBevel > 0.45f) {
                float cm = std::clamp((tBevel - 0.45f) / 0.55f, 0.0f, 1.0f);
                cm = cm * cm * 0.28f;
                bp.crispMix = (uint8_t)std::clamp((int)std::round(cm * 255.0f), 0, 255);
            } else {
                bp.crispMix = 0;
            }

            float lightTL = (std::max)(0.0f, -0.68f * nx - 0.73f * ny);
            float lightBR = (std::max)(0.0f,  0.68f * nx + 0.73f * ny);

            // Keep the refracted surface even when the preferred border replaces its edge highlight.
            float fresnel = 0.0f;
            if (edgeHighlight) {
                fresnel = std::clamp(std::pow(tBevel, 2.1f) * (0.18f + 0.38f * lightTL + 0.28f * lightBR), 0.0f, 0.76f);
            }

            uint32_t frU8 = (uint32_t)std::clamp((int)std::round(fresnel * 256.0f), 0, 256);
            bp.invFr = (uint16_t)(256u - frU8);
            bp.frR_255 = (uint16_t)std::round((238.0f + 17.0f * lightBR) * frU8);
            bp.frG_255 = (uint16_t)std::round((246.0f - 6.0f * lightBR) * frU8);
            bp.frB_255 = (uint16_t)(255u * frU8);

            bp.alpha = (uint8_t)std::clamp((int)std::round(edgeAA * 255.0f), 1, 255);
            bp.trR_a = bp.alpha;
            bp.trG_a = bp.alpha;
            bp.trB_a = bp.alpha;

            bp.sheenR = 0;
            bp.sheenG = 0;
            bp.sheenB = 0;
            lut.bevelPixels.push_back(bp);
        }
        if (spanStart >= 0) {
            lut.interiorSpans.push_back({ y, spanStart, w, rowDyG });
        }
    }
}

void EnsurePreblurredMonitorCache(PreblurredMonitorCache& mcache, int softRad, int crispRad,
                                  int glassPct, uint8_t interiorAlpha, bool isLight, ULONGLONG snapTick) {
    if (mcache.snapTick == snapTick && mcache.softRad == softRad && mcache.crispRad == crispRad &&
        mcache.glassPct == glassPct && mcache.bakedAlpha == interiorAlpha && mcache.isLight == isLight &&
        !mcache.softRGB.empty()) {
        return;
    }

    int monX = 0, monY = 0, monW = 0, monH = 0;
    {
        std::lock_guard<std::mutex> snapLock(g_desktopSnapMutex);
        if (!g_desktopSnap.valid || g_desktopSnap.pixels.empty()) return;
        monX = g_desktopSnap.monX;
        monY = g_desktopSnap.monY;
        monW = g_desktopSnap.monW;
        monH = g_desktopSnap.monH;
        const int halfW = (std::max)(8, monW / 2);
        const int halfH = (std::max)(8, monH / 2);
        const int quarterW = (std::max)(4, monW / 4);
        const int quarterH = (std::max)(4, monH / 4);

        mcache.monX = monX;
        mcache.monY = monY;
        mcache.monW = monW;
        mcache.monH = monH;
        mcache.halfW = halfW;
        mcache.halfH = halfH;
        mcache.quarterW = quarterW;
        mcache.quarterH = quarterH;
        mcache.softRad = softRad;
        mcache.crispRad = crispRad;
        mcache.glassPct = glassPct;
        mcache.bakedAlpha = interiorAlpha;
        mcache.isLight = isLight;
        mcache.snapTick = snapTick;

        const size_t totalHalf = (size_t)halfW * (size_t)halfH;
        const size_t totalQuarter = (size_t)quarterW * (size_t)quarterH;
        mcache.softRGB.resize(totalHalf);
        mcache.crispRGB.resize(totalHalf);
        mcache.softPremul.resize(totalHalf);
        mcache.quarterRGB.resize(totalQuarter);
        mcache.blurTmp.resize(totalQuarter);

        const DWORD* snapPx = g_desktopSnap.pixels.data();
        // Dedicated Apple macOS 27 Liquid Glass (.clear) path:
        // Direct 2x2 half-res sampling (4x sharper than quarter-res!) + ultra-light 1-pass 1px micro-softness
        // so desktop shapes & icons shine crystal-clear and visibly refract through the curved glass rim!
        if (glassPct > -1000 && glassPct <= -190) {
            const float tintF = std::clamp(static_cast<float>(-(glassPct + 190)) / 100.0f, 0.0f, 1.0f);
            for (int hy = 0; hy < halfH; ++hy) {
                int sy0 = std::clamp(hy * 2,     0, monH - 1);
                int sy1 = std::clamp(hy * 2 + 1, 0, monH - 1);
                const DWORD* r0 = &snapPx[(size_t)sy0 * monW];
                const DWORD* r1 = &snapPx[(size_t)sy1 * monW];
                DWORD* dstC = &mcache.crispRGB[(size_t)hy * halfW];
                for (int hx = 0; hx < halfW; ++hx) {
                    int sx0 = std::clamp(hx * 2,     0, monW - 1);
                    int sx1 = std::clamp(hx * 2 + 1, 0, monW - 1);
                    DWORD p0 = r0[sx0], p1 = r0[sx1], p2 = r1[sx0], p3 = r1[sx1];
                    DWORD r = (((p0 >> 16) & 0xFF) + ((p1 >> 16) & 0xFF) + ((p2 >> 16) & 0xFF) + ((p3 >> 16) & 0xFF)) >> 2;
                    DWORD g = (((p0 >> 8) & 0xFF)  + ((p1 >> 8) & 0xFF)  + ((p2 >> 8) & 0xFF)  + ((p3 >> 8) & 0xFF))  >> 2;
                    DWORD b = ((p0 & 0xFF)         + (p1 & 0xFF)         + (p2 & 0xFF)         + (p3 & 0xFF))         >> 2;
                    dstC[hx] = (r << 16) | (g << 8) | b;
                }
            }
            // Apply identical Clear (0) -> Tinted (100) blur + tint uniformly to BOTH crispRGB (bevel) and softRGB (interior)
            // so there is ZERO inner rectangular seam between the curved glass rim and the center!
            if (tintF >= 0.08f) {
                int blurRad = std::clamp(static_cast<int>(std::round(tintF * 5.0f)), 1, 5);
                std::vector<DWORD> halfTmp((size_t)halfW * (size_t)halfH);
                BlurBufferSeparableRGB(mcache.crispRGB, halfTmp, halfW, halfH, blurRad);
            }
            const uint32_t intA = interiorAlpha;
            const int satScale = static_cast<int>(std::round((1.22f - 0.16f * tintF) * 256.0f));
            const int tintW = static_cast<int>(std::round((tintF * 0.72f) * 256.0f));
            const int invTintW = 256 - tintW;
            const int tR = (isLight ? 248 : 20) * tintW;
            const int tG = (isLight ? 249 : 22) * tintW;
            const int tB = (isLight ? 252 : 28) * tintW;
            for (size_t i = 0; i < totalHalf; ++i) {
                DWORD c = mcache.crispRGB[i];
                int r = (c >> 16) & 0xFF;
                int g = (c >> 8)  & 0xFF;
                int b =  c        & 0xFF;
                int luma = (77 * r + 150 * g + 29 * b) >> 8;
                r = std::clamp(luma + (((r - luma) * satScale) >> 8), 0, 255);
                g = std::clamp(luma + (((g - luma) * satScale) >> 8), 0, 255);
                b = std::clamp(luma + (((b - luma) * satScale) >> 8), 0, 255);
                r = std::clamp((r * invTintW + tR) >> 8, 0, 255);
                g = std::clamp((g * invTintW + tG) >> 8, 0, 255);
                b = std::clamp((b * invTintW + tB) >> 8, 0, 255);
                DWORD finalRgb = ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b;
                mcache.crispRGB[i] = finalRgb;
                mcache.softRGB[i]  = finalRgb;
                DWORD pr = ((DWORD)r * intA + 127) / 255;
                DWORD pg = ((DWORD)g * intA + 127) / 255;
                DWORD pb = ((DWORD)b * intA + 127) / 255;
                mcache.softPremul[i] = (intA << 24) | (pr << 16) | (pg << 8) | pb;
            }
            return;
        }

        // Downsample 4x4 into quarterRGB (16x fewer pixels than full-res -> ultra-fast 0.2ms blur!)
        for (int qy = 0; qy < quarterH; ++qy) {
            int sy0 = std::clamp(qy * 4,     0, monH - 1);
            int sy1 = std::clamp(qy * 4 + 1, 0, monH - 1);
            int sy2 = std::clamp(qy * 4 + 2, 0, monH - 1);
            int sy3 = std::clamp(qy * 4 + 3, 0, monH - 1);
            const DWORD* r0 = &snapPx[(size_t)sy0 * monW];
            const DWORD* r1 = &snapPx[(size_t)sy1 * monW];
            const DWORD* r2 = &snapPx[(size_t)sy2 * monW];
            const DWORD* r3 = &snapPx[(size_t)sy3 * monW];
            DWORD* dstQ = &mcache.quarterRGB[(size_t)qy * quarterW];
            for (int qx = 0; qx < quarterW; ++qx) {
                int sx0 = std::clamp(qx * 4,     0, monW - 1);
                int sx1 = std::clamp(qx * 4 + 2, 0, monW - 1);
                DWORD p0 = r0[sx0], p1 = r0[sx1], p2 = r1[sx0], p3 = r1[sx1];
                DWORD p4 = r2[sx0], p5 = r2[sx1], p6 = r3[sx0], p7 = r3[sx1];
                DWORD r = (((p0 >> 16) & 0xFF) + ((p1 >> 16) & 0xFF) + ((p2 >> 16) & 0xFF) + ((p3 >> 16) & 0xFF) +
                           ((p4 >> 16) & 0xFF) + ((p5 >> 16) & 0xFF) + ((p6 >> 16) & 0xFF) + ((p7 >> 16) & 0xFF)) >> 3;
                DWORD g = (((p0 >> 8) & 0xFF)  + ((p1 >> 8) & 0xFF)  + ((p2 >> 8) & 0xFF)  + ((p3 >> 8) & 0xFF)  +
                           ((p4 >> 8) & 0xFF)  + ((p5 >> 8) & 0xFF)  + ((p6 >> 8) & 0xFF)  + ((p7 >> 8) & 0xFF))  >> 3;
                DWORD b = ((p0 & 0xFF)         + (p1 & 0xFF)         + (p2 & 0xFF)         + (p3 & 0xFF)         +
                           (p4 & 0xFF)         + (p5 & 0xFF)         + (p6 & 0xFF)         + (p7 & 0xFF))         >> 3;
                dstQ[qx] = (r << 16) | (g << 8) | b;
            }
        }
    }

    // Blur at 1/4 resolution: radius 9..14 at 1/4-res equals 36px..56px Gaussian blur at full screen resolution!
    // This completely melts away any text behind the dialog while running 4x faster.
    std::vector<DWORD> crispQuarter = mcache.quarterRGB;
    BlurBufferSeparableRGB(mcache.quarterRGB, mcache.blurTmp, mcache.quarterW, mcache.quarterH, softRad);
    BlurBufferSeparableRGB(crispQuarter,      mcache.blurTmp, mcache.quarterW, mcache.quarterH, crispRad);

    // Crystal-clear vibrancy & translucent tint (supports both Liquid Glass and Windows 11 Context-Menu Acrylic Blur!)
    bool isWinBlurMode = (glassPct <= -1000);
    int winBlurOp = isWinBlurMode ? std::clamp(-(glassPct + 1000), 0, 255) : 0;
    float negF = (!isWinBlurMode && glassPct < 0) ? (std::clamp(-glassPct, 0, 100) / 100.0f) : 0.0f;
    float posF = (!isWinBlurMode && glassPct > 0) ? (std::clamp(glassPct, 0, 100) / 100.0f) : 0.0f;
    // Modern Fluent Acrylic blur: vibrant color bleed-through + smooth translucent tint (calibrated for 45% default)
    const float satBoost = isWinBlurMode
        ? 1.24f
        : ((glassPct <= -90) ? 1.35f : (1.15f + 0.10f * negF - 0.08f * posF));
    const float tintWeight = isWinBlurMode
        ? (0.08f + (winBlurOp / 255.0f) * 0.82f)
        : ((glassPct <= -90) ? 0.000f : ((glassPct < 0) ? (0.025f + 0.08f * (1.0f - negF)) : (0.11f + 0.44f * posF)));
    const int satScale = (int)std::round(satBoost * 256.0f);
    const int tintW = (int)std::round(tintWeight * 256.0f);
    const int invTintW = 256 - tintW;
    const int tintR = (isLight ? 248 : (isWinBlurMode ? 22 : 18)) * tintW;
    const int tintG = (isLight ? 249 : (isWinBlurMode ? 23 : 20)) * tintW;
    const int tintB = (isLight ? 252 : (isWinBlurMode ? 30 : 28)) * tintW;
    const uint32_t intA = interiorAlpha;

    auto applyVibrancyAndTint = [&](std::vector<DWORD>& qBuf) {
        for (size_t i = 0; i < qBuf.size(); ++i) {
            DWORD p = qBuf[i];
            int r = (p >> 16) & 0xFF;
            int g = (p >> 8)  & 0xFF;
            int b =  p        & 0xFF;
            int luma = (77 * r + 150 * g + 29 * b) >> 8;
            r = std::clamp(luma + (((r - luma) * satScale) >> 8), 0, 255);
            g = std::clamp(luma + (((g - luma) * satScale) >> 8), 0, 255);
            b = std::clamp(luma + (((b - luma) * satScale) >> 8), 0, 255);
            r = std::clamp((r * invTintW + tintR) >> 8, 0, 255);
            g = std::clamp((g * invTintW + tintG) >> 8, 0, 255);
            b = std::clamp((b * invTintW + tintB) >> 8, 0, 255);
            qBuf[i] = ((DWORD)r << 16) | ((DWORD)g << 8) | (DWORD)b;
        }
    };
    applyVibrancyAndTint(mcache.quarterRGB);
    applyVibrancyAndTint(crispQuarter);

    // Smooth bilinear upsample from 1/4-res to 1/2-res buffers
    const int qw = mcache.quarterW;
    const int qh = mcache.quarterH;
    const int hw = mcache.halfW;
    const int hh = mcache.halfH;
    for (int hy = 0; hy < hh; ++hy) {
        int qy0 = std::clamp(hy >> 1, 0, qh - 1);
        int qy1 = std::clamp(qy0 + (hy & 1), 0, qh - 1);
        const DWORD* sRow0 = &mcache.quarterRGB[(size_t)qy0 * qw];
        const DWORD* sRow1 = &mcache.quarterRGB[(size_t)qy1 * qw];
        const DWORD* cRow0 = &crispQuarter[(size_t)qy0 * qw];
        const DWORD* cRow1 = &crispQuarter[(size_t)qy1 * qw];
        DWORD* dstSoft   = &mcache.softRGB[(size_t)hy * hw];
        DWORD* dstPremul = &mcache.softPremul[(size_t)hy * hw];
        DWORD* dstCrisp  = &mcache.crispRGB[(size_t)hy * hw];

        for (int hx = 0; hx < hw; ++hx) {
            int qx0 = std::clamp(hx >> 1, 0, qw - 1);
            int qx1 = std::clamp(qx0 + (hx & 1), 0, qw - 1);

            {
                DWORD p00 = sRow0[qx0], p10 = sRow0[qx1], p01 = sRow1[qx0], p11 = sRow1[qx1];
                uint32_t r = (((p00 >> 16) & 0xFF) + ((p10 >> 16) & 0xFF) + ((p01 >> 16) & 0xFF) + ((p11 >> 16) & 0xFF)) >> 2;
                uint32_t g = (((p00 >> 8) & 0xFF)  + ((p10 >> 8) & 0xFF)  + ((p01 >> 8) & 0xFF)  + ((p11 >> 8) & 0xFF))  >> 2;
                uint32_t b = ((p00 & 0xFF)         + (p10 & 0xFF)         + (p01 & 0xFF)         + (p11 & 0xFF))         >> 2;
                dstSoft[hx] = (r << 16) | (g << 8) | b;
                dstPremul[hx] = (intA << 24)
                    | (((r * intA) >> 8) << 16)
                    | (((g * intA) >> 8) << 8)
                    |  ((b * intA) >> 8);
            }
            {
                DWORD p00 = cRow0[qx0], p10 = cRow0[qx1], p01 = cRow1[qx0], p11 = cRow1[qx1];
                uint32_t r = (((p00 >> 16) & 0xFF) + ((p10 >> 16) & 0xFF) + ((p01 >> 16) & 0xFF) + ((p11 >> 16) & 0xFF)) >> 2;
                uint32_t g = (((p00 >> 8) & 0xFF)  + ((p10 >> 8) & 0xFF)  + ((p01 >> 8) & 0xFF)  + ((p11 >> 8) & 0xFF))  >> 2;
                uint32_t b = ((p00 & 0xFF)         + (p10 & 0xFF)         + (p01 & 0xFF)         + (p11 & 0xFF))         >> 2;
                dstCrisp[hx] = (r << 16) | (g << 8) | b;
            }
        }
    }
}

// Map the renderer's background alpha (30..255) to Liquid Glass glassPct (-100..+100):
// - 30  -> -100 (ultra-clear crystal glass)
// - 215 ->  -20 (default crystal Liquid Glass with full lens refraction)
// - 255 -> +100 (dense frosted glass)
inline int MapBackgroundAlphaToGlassPct(int bgOpacity) {
    int op = std::clamp(bgOpacity, 30, 255);
    if (op <= 215) {
        double t = (op - 30) / 185.0;
        return std::clamp((int)std::lround(-100.0 + t * 80.0), -100, 100);
    }
    double t = (op - 215) / 40.0;
    return std::clamp((int)std::lround(-20.0 + t * 120.0), -100, 100);
}

// Renders zero-latency Optical Liquid Glass onto pRT using cached GPU bitmap & 1/4-res text-dissolving blur
void DrawOpticalLiquidGlassBackdrop(ID2D1RenderTarget* pRT, HWND hWnd, int w, int h,
                                    int topAreaH, int gapH,
                                    UINT dpi, int glassPct, bool isLight, bool isMenuPanel,
                                    int overrideWndX = -999999, int overrideWndY = -999999,
                                    bool anchoredTop = false,
                                    int adminBannerH = 0, int adminGapH = 0,
                                    float cornerRadiusPx = -1.0f, bool edgeHighlight = true) {
    if (!pRT || !hWnd || w <= 0 || h <= 0) return;

    int wndX = overrideWndX;
    int wndY = overrideWndY;
    if (wndX == -999999 || wndY == -999999) {
        RECT rcWnd = {};
        GetWindowRect(hWnd, &rcWnd);
        wndX = rcWnd.left;
        wndY = rcWnd.top;
    }

    // lv: drawn live on the GPU, under the content.
    if (!isMenuPanel && lvgpu::g_drawing) {
        lvgpu::GlassParams g;
        g.w = w;
        g.h = h;
        g.topAreaH = topAreaH;
        g.gapH = gapH;
        g.adminH = adminBannerH;
        g.adminGapH = adminGapH;
        g.dpi = dpi;
        g.glassPct = glassPct;
        g.isLight = isLight;
        g.anchoredTop = anchoredTop;
        g.cornerRadiusPx = cornerRadiusPx;
        g.edgeHighlight = edgeHighlight;
        g.wndX = wndX;
        g.wndY = wndY;
        lvgpu::g_drawing->SetGlass(g);
        return;
    }

    bool needCapture = false;
    ULONGLONG snapTick = 0;
    {
        std::lock_guard<std::mutex> lock(g_desktopSnapMutex);
        needCapture = (!g_desktopSnap.valid || g_desktopSnap.pixels.empty());
        snapTick = g_desktopSnap.captureTick;
    }
    if (needCapture) {
        CaptureCleanMonitorBackdrop(hWnd, true);
        std::lock_guard<std::mutex> lock(g_desktopSnapMutex);
        if (!g_desktopSnap.valid || g_desktopSnap.pixels.empty()) return;
        snapTick = g_desktopSnap.captureTick;
    }

    OpticalGlassCache* cache = isMenuPanel ? &g_menuOpticalCache : &g_dlgOpticalCache;
    PreblurredMonitorCache& mcache = isMenuPanel ? g_menuMonitorBlurCache : g_dlgMonitorBlurCache;

    std::lock_guard<std::mutex> cacheLock(g_opticalCacheMutex);
    bool needRebuildPixels =
        (cache->w != w || cache->h != h || cache->topAreaH != topAreaH || cache->gapH != gapH ||
         cache->adminBannerH != adminBannerH || cache->adminGapH != adminGapH ||
         cache->wndX != wndX || cache->wndY != wndY ||
         cache->glassPct != glassPct || cache->isLight != isLight || cache->isMenu != isMenuPanel ||
         cache->anchoredTop != anchoredTop ||
         cache->lut.dpi != dpi || cache->lut.cornerRadiusPx != cornerRadiusPx || cache->lut.edgeHighlight != edgeHighlight ||
         cache->snapTick != snapTick || (int)cache->premulPixels.size() != w * h);

    if (needRebuildPixels) {
        bool shapeOrStyleChanged = (cache->lut.w != w || cache->lut.h != h ||
                                    cache->lut.topAreaH != topAreaH || cache->lut.gapH != gapH ||
                                    cache->lut.adminBannerH != adminBannerH || cache->lut.adminGapH != adminGapH ||
                                    cache->lut.dpi != dpi || cache->lut.glassPct != glassPct ||
                                    cache->lut.isLight != isLight || cache->lut.isMenu != isMenuPanel ||
                                    cache->lut.cornerRadiusPx != cornerRadiusPx || cache->lut.edgeHighlight != edgeHighlight ||
                                    cache->lut.anchoredTop != anchoredTop);
        if (shapeOrStyleChanged) {
            BuildOpticalLensGeometryLUT(cache->lut, w, h, topAreaH, gapH, dpi, glassPct, isLight, isMenuPanel, anchoredTop,
                                        adminBannerH, adminGapH, cornerRadiusPx, edgeHighlight);
        }

        // At 1/4-res: macOS 27 Liquid Glass (-95) uses ultra-clear optical radius (2px = ~8px crystal glass)
        // so desktop shapes & icons visibly refract through the glass instead of turning into muddy fog!
        const bool isMacCrystalGlass = (glassPct > -1000 && glassPct <= -190);
        float posF = (glassPct > 0) ? (std::clamp(glassPct, 0, 100) / 100.0f) : 0.0f;
        float baseRad = isMacCrystalGlass ? 2.0f
            : ((glassPct <= -1000) ? 11.5f : (9.5f + 2.5f * posF + (isMenuPanel ? 1.0f : 0.0f)));
        float softRadF = baseRad * ((float)dpi / 96.0f);
        int softRad = isMacCrystalGlass ? std::clamp((int)std::round(softRadF), 1, 3) : std::clamp((int)std::round(softRadF), 7, 18);
        int crispRad = isMacCrystalGlass ? 1 : std::clamp((softRad * 2) / 3, 5, 14);

        EnsurePreblurredMonitorCache(mcache, softRad, crispRad, glassPct, cache->lut.interiorAlpha, isLight, snapTick);
        if (mcache.softRGB.empty() || mcache.halfW <= 0 || mcache.halfH <= 0) return;

        cache->w = w;
        cache->h = h;
        cache->topAreaH = topAreaH;
        cache->gapH = gapH;
        cache->adminBannerH = adminBannerH;
        cache->adminGapH = adminGapH;
        cache->wndX = wndX;
        cache->wndY = wndY;
        cache->glassPct = glassPct;
        cache->isLight = isLight;
        cache->isMenu = isMenuPanel;
        cache->anchoredTop = anchoredTop;
        cache->snapTick = snapTick;
        cache->premulPixels.assign((size_t)w * (size_t)h, 0);

        const int bw = mcache.halfW;
        const int bh = mcache.halfH;
        const int hx0 = (wndX - mcache.monX) >> 1;
        const int hy0 = (wndY - mcache.monY) >> 1;

        // 1. Ultra-fast interior spans
        if (cache->lut.interiorAlpha > 0) {
            const int16_t* dxArr = cache->lut.interiorDxG.data();
            const DWORD* premulBase = mcache.softPremul.data();
            for (const auto& sp : cache->lut.interiorSpans) {
                int sy = std::clamp(hy0 + sp.dyG, 0, bh - 1);
                const DWORD* srcRow = &premulBase[(size_t)sy * bw];
                DWORD* dstRow = &cache->premulPixels[(size_t)sp.y * w];
                if (hx0 + dxArr[sp.xStart] >= 0 && hx0 + dxArr[sp.xEnd - 1] < bw) {
                    const DWORD* srcOffsetRow = srcRow + hx0;
                    for (int x = sp.xStart; x < sp.xEnd; ++x) {
                        dstRow[x] = srcOffsetRow[dxArr[x]];
                    }
                } else {
                    for (int x = sp.xStart; x < sp.xEnd; ++x) {
                        dstRow[x] = srcRow[std::clamp(hx0 + dxArr[x], 0, bw - 1)];
                    }
                }
            }
        }

        // 2. Sparse 3D Snell's-law bevel pixels with anti-aliased outer capsule/squircle boundary
        const DWORD* softData  = mcache.softRGB.data();
        const DWORD* crispData = mcache.crispRGB.data();
        DWORD* outData = cache->premulPixels.data();

        for (const auto& bp : cache->lut.bevelPixels) {
            int sxR = std::clamp(hx0 + bp.dxR, 0, bw - 1);
            int syR = std::clamp(hy0 + bp.dyR, 0, bh - 1);
            int sxG = std::clamp(hx0 + bp.dxG, 0, bw - 1);
            int syG = std::clamp(hy0 + bp.dyG, 0, bh - 1);
            int sxB = std::clamp(hx0 + bp.dxB, 0, bw - 1);
            int syB = std::clamp(hy0 + bp.dyB, 0, bh - 1);

            uint32_t r = (softData[(size_t)syR * bw + sxR] >> 16) & 0xFF;
            uint32_t g = (softData[(size_t)syG * bw + sxG] >> 8)  & 0xFF;
            uint32_t b =  softData[(size_t)syB * bw + sxB]        & 0xFF;

            if (bp.crispMix > 0) {
                uint32_t rC = (crispData[(size_t)syR * bw + sxR] >> 16) & 0xFF;
                uint32_t gC = (crispData[(size_t)syG * bw + sxG] >> 8)  & 0xFF;
                uint32_t bC =  crispData[(size_t)syB * bw + sxB]        & 0xFF;
                uint32_t cm = bp.crispMix, invCm = 256 - cm;
                r = (r * invCm + rC * cm) >> 8;
                g = (g * invCm + gC * cm) >> 8;
                b = (b * invCm + bC * cm) >> 8;
            }

            uint32_t invFr = bp.invFr;
            r = (r * invFr + bp.frR_255) >> 8;
            g = (g * invFr + bp.frG_255) >> 8;
            b = (b * invFr + bp.frB_255) >> 8;

            uint32_t aByte = bp.alpha;
            uint32_t rByte = (std::min)(aByte, (r * bp.trR_a) >> 8);
            uint32_t gByte = (std::min)(aByte, (g * bp.trG_a) >> 8);
            uint32_t bByte = (std::min)(aByte, (b * bp.trB_a) >> 8);
            outData[bp.dstIdx] = (aByte << 24) | (rByte << 16) | (gByte << 8) | bByte;
        }

        ReleaseOpticalCacheBitmap(*cache);
    }

    if (!cache->pCachedBmp || cache->pOwnerRT != pRT) {
        ReleaseOpticalCacheBitmap(*cache);
        D2D1_BITMAP_PROPERTIES bmpProps = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
        if (SUCCEEDED(pRT->CreateBitmap(D2D1::SizeU((UINT32)w, (UINT32)h),
                                        cache->premulPixels.data(), (UINT32)(w * 4),
                                        &bmpProps, &cache->pCachedBmp))) {
            cache->pOwnerRT = pRT;
        }
    }

    if (cache->pCachedBmp) {
        D2D1_RECT_F dstRect = D2D1::RectF(0.0f, 0.0f, (float)w, (float)h);
        pRT->DrawBitmap(cache->pCachedBmp, dstRect, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }
}

// Computes a pure Win32 window-topology signature of visible background windows on the monitor
// (Zero GetPixel calls -> immune to mouse hover, pointer glow, DWM shadows, or open menu popups!)
uint64_t GetBackdropWindowTopologySignature(HWND hDlg) {
    HMONITOR hMon = (hDlg && IsWindow(hDlg))
        ? MonitorFromWindow(hDlg, MONITOR_DEFAULTTONEAREST)
        : MonitorFromPoint({ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = { sizeof(mi) };
    RECT rcMon = { 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        rcMon = mi.rcMonitor;
    }

    DWORD selfPid = GetCurrentProcessId();
    HWND hGearMenu = g_hActiveGearMenu.load();

    uint64_t hash = 14695981039346656037ULL;
    auto mixHash = [&](uint64_t v) {
        hash ^= v;
        hash *= 1099511628211ULL;
    };

    for (HWND w = GetTopWindow(nullptr); w != nullptr; w = GetWindow(w, GW_HWNDNEXT)) {
        if (w == hDlg || w == hGearMenu) continue;
        if (!IsWindowVisible(w) || IsIconic(w)) continue;
        if (hDlg && GetWindow(w, GW_OWNER) == hDlg) continue;

        LONG_PTR exStyle = GetWindowLongPtrW(w, GWL_EXSTYLE);
        if (exStyle & WS_EX_TOOLWINDOW) continue;

        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
            continue;
        }

        RECT rcW = {};
        if (!GetWindowRect(w, &rcW) || rcW.right <= rcW.left || rcW.bottom <= rcW.top) continue;

        RECT rcInter = {};
        if (!IntersectRect(&rcInter, &rcW, &rcMon)) continue;

        DWORD wndPid = 0;
        GetWindowThreadProcessId(w, &wndPid);
        if (wndPid == selfPid) {
            wchar_t cls[64] = {};
            if (GetClassNameW(w, cls, ARRAYSIZE(cls))) {
                // In explorer.exe, only track real File Explorer folder windows and the Desktop
                if (_wcsicmp(cls, L"CabinetWClass") != 0 &&
                    _wcsicmp(cls, L"ExploreWClass") != 0 &&
                    _wcsicmp(cls, L"Progman") != 0 &&
                    _wcsicmp(cls, L"WorkerW") != 0) {
                    continue;
                }
            }
        }

        mixHash((uint64_t)(uintptr_t)w);
        mixHash((uint64_t)(int64_t)rcW.left);
        mixHash((uint64_t)(int64_t)rcW.top);
        mixHash((uint64_t)(int64_t)rcW.right);
        mixHash((uint64_t)(int64_t)rcW.bottom);
        mixHash((uint64_t)(IsZoomed(w) ? 1 : 0));
    }
    return hash;
}

// Samples true background luminance directly from g_desktopSnap pixels directly behind the dialog
bool SampleBackdropLuminanceFromSnap(int wndX, int wndY, int w, int h, bool prevLight) {
    if (lvgpu::Engine* gpu = lvgpu::g_engine; gpu && !gpu->failed) {
        double lum = 0;
        RECT rect{wndX, wndY, wndX + w, wndY + h};
        if (w <= 0 || h <= 0 || !gpu->Luminance(rect, &lum)) return prevLight;
        return prevLight ? (lum > 0.36) : (lum > 0.44);
    }
    std::lock_guard<std::mutex> lock(g_desktopSnapMutex);
    if (!g_desktopSnap.valid || g_desktopSnap.pixels.empty() || w <= 0 || h <= 0) {
        return prevLight;
    }
    const int monX = g_desktopSnap.monX;
    const int monY = g_desktopSnap.monY;
    const int monW = g_desktopSnap.monW;
    const int monH = g_desktopSnap.monH;
    const DWORD* snapPx = g_desktopSnap.pixels.data();

    int relX = wndX - monX;
    int relY = wndY - monY;

    auto srgbToLinear = [](BYTE v) -> double {
        double c = v / 255.0;
        return (c <= 0.04045) ? (c / 12.92) : std::pow((c + 0.055) / 1.055, 2.4);
    };

    std::vector<double> samples;
    samples.reserve(256);

    int stepX = (std::max)(1, w / 16);
    int stepY = (std::max)(1, h / 16);

    for (int sy = relY + stepY / 2; sy < relY + h && sy < monH; sy += stepY) {
        if (sy < 0) continue;
        const DWORD* row = &snapPx[(size_t)sy * monW];
        for (int sx = relX + stepX / 2; sx < relX + w && sx < monW; sx += stepX) {
            if (sx < 0) continue;
            DWORD px = row[sx];
            double r = srgbToLinear((px >> 16) & 0xFF);
            double g = srgbToLinear((px >> 8) & 0xFF);
            double b = srgbToLinear(px & 0xFF);
            double lum = 0.2126 * r + 0.7152 * g + 0.0722 * b;
            samples.push_back(lum);
        }
    }

    if (samples.empty()) return prevLight;
    size_t mid = samples.size() / 2;
    std::nth_element(samples.begin(), samples.begin() + mid, samples.end());
    double medianLum = samples[mid];
    double avgLum = 0.0;
    for (double v : samples) avgLum += v;
    avgLum /= (double)samples.size();
    double effectiveLum = medianLum * 0.65 + avgLum * 0.35;

    return prevLight ? (effectiveLum > 0.36) : (effectiveLum > 0.44);
}

bool SampleCustomBgPixelsIsLight(const BYTE* bgPixels, UINT w, UINT h, bool validPrev, bool prevLight) {
    if (!bgPixels || w == 0 || h == 0) return prevLight;
    auto srgbToLinear = [](BYTE v) -> double {
        double c = v / 255.0;
        return (c <= 0.04045) ? (c / 12.92) : std::pow((c + 0.055) / 1.055, 2.4);
    };

    std::vector<double> samples;
    samples.reserve(256);
    UINT stepX = (std::max)(1u, w / 16);
    UINT stepY = (std::max)(1u, h / 16);
    for (UINT y = stepY / 2; y < h && samples.size() < 256; y += stepY) {
        const BYTE* row = bgPixels + (size_t)y * w * 4;
        for (UINT x = stepX / 2; x < w && samples.size() < 256; x += stepX) {
            const BYTE* px = row + (size_t)x * 4;
            BYTE b = px[0], g = px[1], r = px[2], a = px[3];
            if (a > 0 && a < 255) {
                r = (BYTE)(std::min)(255, (int)r * 255 / a);
                g = (BYTE)(std::min)(255, (int)g * 255 / a);
                b = (BYTE)(std::min)(255, (int)b * 255 / a);
            }
            double lum = 0.2126 * srgbToLinear(r) + 0.7152 * srgbToLinear(g) + 0.0722 * srgbToLinear(b);
            samples.push_back(lum);
        }
    }
    if (samples.empty()) return prevLight;
    size_t mid = samples.size() / 2;
    std::nth_element(samples.begin(), samples.begin() + mid, samples.end());
    double medianLum = samples[mid];
    double avgLum = 0.0;
    for (double v : samples) avgLum += v;
    avgLum /= (double)samples.size();
    double effectiveLum = medianLum * 0.65 + avgLum * 0.35;
    if (!validPrev) return effectiveLum > 0.42;
    return prevLight ? (effectiveLum > 0.36) : (effectiveLum > 0.46);
}

SurfaceTheme ResolveEffectiveSurface(const ModSettings& settings) {
    if (IsHighContrastActive()) {
        return SurfaceTheme::Solid;
    }
    if (settings.surfaceTheme == SurfaceTheme::Glass && !g_glassCpuSupported) {
        return SurfaceTheme::Blur;
    }
    return settings.surfaceTheme;
}

std::wstring ResolveEffectiveLanguageCode(std::wstring lang) {
    // Só português (Brasil) e inglês.
    if (lang == L"auto" || lang.empty())
        return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE ? L"pt" : L"en";
    return lang == L"pt" ? L"pt" : L"en";
}

bool IsRtlUiLanguage(const std::wstring&) {
    return false;
}

struct RunSupplementalStrings {
    const wchar_t* compactPlaceholder;
    const wchar_t* pinToTopMenu;
    const wchar_t* unpinFromTopMenu;
    const wchar_t* openFileLocationMenu;
    const wchar_t* deleteHistoryItem;
    const wchar_t* ggSearchEmptyHint;
    const wchar_t* ggSearchQueryPrefix;
    const wchar_t* commandTooLong;
};

const RunSupplementalStrings& GetRunSupplementalStrings(std::wstring lang) {
    struct Translation {
        std::wstring_view code;
        RunSupplementalStrings strings;
    };
    static constexpr Translation translations[] = {
        {L"pt", {
            L"Digite um comando ou caminho",
            L"Fixar no topo",
            L"Desafixar",
            L"Abrir local do arquivo",
            L"Remover do histórico",
            L"Digite uma palavra-chave para pesquisar no Google pelo navegador padrão",
            L"Pesquisar no Google: \"",
            L"O comando excede o limite de caracteres.",
        }},
        {L"en", {
            L"Enter a command or path",
            L"Pin to top",
            L"Unpin",
            L"Open file location",
            L"Remove from history",
            L"Enter a keyword to search Google in your default browser",
            L"Search Google: \"",
            L"The command exceeds the length limit.",
        }},
    };

    lang = ResolveEffectiveLanguageCode(std::move(lang));
    for (const auto& translation : translations) {
        if (translation.code == lang) return translation.strings;
    }
    return translations[ARRAYSIZE(translations) - 1].strings; // English fallback
}

LocalizedStrings GetLocalizedStringsForLanguage(std::wstring lang) {
    lang = ResolveEffectiveLanguageCode(std::move(lang));

    if (lang == L"pt") {
        return {
            L"Digite um comando ou caminho",
            L"Procurar",
            L"Executar",
            L"Fechar",
            L"Hoje",
            L"Selecionar um programa executável",
            L"Programas (*.exe;*.bat;*.cmd;*.com;*.msc;*.cpl)\0*.exe;*.bat;*.cmd;*.com;*.msc;*.cpl\0Todos os arquivos (*.*)\0*.*\0\0",
            L"Aplicativo"
        };
    }

    return {
        L"Enter a command or path",
        L"Browse",
        L"Run",
        L"Close",
        L"Today",
        L"Select an executable program",
        L"Programs (*.exe;*.bat;*.cmd;*.com;*.msc;*.cpl)\0*.exe;*.bat;*.cmd;*.com;*.msc;*.cpl\0All Files (*.*)\0*.*\0\0",
        L"Application"
    };
}

// --- Per-User Command, Timestamp & Hidden-MRU Storage in Windhawk Mod Storage ---

constexpr size_t kMaxRunTextLength = 65535;

std::wstring TrimCommandString(std::wstring_view cmd) {
    const auto first = cmd.find_first_not_of(L" \t\r\n");
    if (first == std::wstring_view::npos) return {};
    const auto last = cmd.find_last_not_of(L" \t\r\n");
    std::wstring result(cmd.substr(first, last - first + 1));
    std::replace(result.begin(), result.end(), L'\r', L' ');
    std::replace(result.begin(), result.end(), L'\n', L' ');
    return result;
}

std::wstring ReadStoredRunText(const std::wstring& key) {
    wchar_t small[512]{};
    if (const size_t copied = Wh_GetStringValue(key.c_str(), small, std::size(small))) {
        return std::wstring(small, copied);
    }
    // Windhawk returns zero both for a missing value and for an insufficient buffer.
    std::wstring value(kMaxRunTextLength + 1, L'\0');
    value.resize(Wh_GetStringValue(key.c_str(), value.data(), value.size()));
    return value;
}

std::wstring ToLowerString(std::wstring_view sv) {
    std::wstring res(sv);
    for (wchar_t& ch : res) {
        ch = towlower(ch);
    }
    return res;
}

std::wstring NormalizeCmdKey(const std::wstring& cmd) {
    auto key = ToLowerString(TrimCommandString(cmd));
    std::replace(key.begin(), key.end(), L'\t', L' ');
    return key;
}

std::wstring GetCurrentUserSidString() {
    HANDLE hToken = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
        return L"Default";
    }
    DWORD dwSize = 0;
    GetTokenInformation(hToken, TokenUser, nullptr, 0, &dwSize);
    if (dwSize == 0) {
        CloseHandle(hToken);
        return L"Default";
    }
    std::vector<BYTE> buffer(dwSize);
    std::wstring sidResult = L"Default";
    if (GetTokenInformation(hToken, TokenUser, buffer.data(), dwSize, &dwSize)) {
        auto* pTokenUser = reinterpret_cast<TOKEN_USER*>(buffer.data());
        LPWSTR strSid = nullptr;
        if (ConvertSidToStringSidW(pTokenUser->User.Sid, &strSid) && strSid) {
            sidResult = strSid;
            LocalFree(strSid);
        }
    }
    CloseHandle(hToken);
    return sidResult;
}

const std::wstring& GetCachedUserSidString() {
    static const std::wstring kSid = GetCurrentUserSidString();
    return kSid;
}

constexpr size_t kMaxHiddenMruEntries = 64;

const std::wstring& GetHistoryStorageKey() {
    static const std::wstring kKey = L"HistoryTimestamps_" + GetCachedUserSidString();
    return kKey;
}

const std::wstring& GetHistoryCountStorageKey() {
    static const std::wstring kCountKey = L"HistoryTimestampCount_" + GetCachedUserSidString();
    return kCountKey;
}

std::wstring GetHistoryItemFieldKey(const wchar_t* fieldPrefix, size_t index) {
    wchar_t buf[160] = {};
    swprintf_s(buf, L"HistoryTimestamp%s_%s_%zu", fieldPrefix, GetCachedUserSidString().c_str(), index);
    return buf;
}

const std::wstring& GetHiddenMruStorageKey() {
    static const std::wstring kHiddenKey = L"HiddenRunMru_" + GetCachedUserSidString();
    return kHiddenKey;
}

const std::wstring& GetHiddenMruCountStorageKey() {
    static const std::wstring kHiddenCountKey = L"HiddenRunMruCount_" + GetCachedUserSidString();
    return kHiddenCountKey;
}

std::wstring GetHiddenMruItemStorageKey(size_t index) {
    wchar_t buf[160] = {};
    swprintf_s(buf, L"HiddenRunMru_%s_%zu", GetCachedUserSidString().c_str(), index);
    return buf;
}

const std::wstring& GetClearAckStorageKey() {
    static const std::wstring kAckKey = L"ClearHistoryAck_" + GetCachedUserSidString();
    return kAckKey;
}

void DeleteAllStoredHistoryTimestampValues() {
    int oldCount = std::clamp(Wh_GetIntValue(GetHistoryCountStorageKey().c_str(), 0), 0, (int)kMaxMruEntries);
    for (int i = 0; i < oldCount; ++i) {
        Wh_DeleteValue(GetHistoryItemFieldKey(L"Time", (size_t)i).c_str());
        Wh_DeleteValue(GetHistoryItemFieldKey(L"Key",  (size_t)i).c_str());
        Wh_DeleteValue(GetHistoryItemFieldKey(L"Cmd",  (size_t)i).c_str());
    }
    Wh_DeleteValue(GetHistoryCountStorageKey().c_str());
    Wh_DeleteValue(GetHistoryStorageKey().c_str());
}

std::vector<std::wstring> LoadHiddenMruCommands() {
    std::vector<std::wstring> hiddenKeys;
    int count = std::clamp(Wh_GetIntValue(GetHiddenMruCountStorageKey().c_str(), 0), 0, (int)kMaxHiddenMruEntries);
    for (int i = 0; i < count; ++i) {
        auto norm = NormalizeCmdKey(ReadStoredRunText(GetHiddenMruItemStorageKey(static_cast<size_t>(i))));
        if (!norm.empty() && std::find(hiddenKeys.begin(), hiddenKeys.end(), norm) == hiddenKeys.end()) {
            hiddenKeys.push_back(std::move(norm));
        }
    }
    return hiddenKeys;
}

void SaveHiddenMruCommands(const std::vector<std::wstring>& hiddenKeys) {
    int oldCount = std::clamp(Wh_GetIntValue(GetHiddenMruCountStorageKey().c_str(), 0), 0, (int)kMaxHiddenMruEntries);
    size_t newCount = (std::min)(hiddenKeys.size(), kMaxHiddenMruEntries);

    for (size_t i = 0; i < newCount; ++i) {
        std::wstring itemKey = GetHiddenMruItemStorageKey(i);
        Wh_SetStringValue(itemKey.c_str(), hiddenKeys[i].c_str());
    }
    for (size_t i = newCount; i < (size_t)oldCount; ++i) {
        Wh_DeleteValue(GetHiddenMruItemStorageKey(i).c_str());
    }
    Wh_DeleteValue(GetHiddenMruStorageKey().c_str());

    if (newCount == 0) {
        Wh_DeleteValue(GetHiddenMruCountStorageKey().c_str());
    } else {
        Wh_SetIntValue(GetHiddenMruCountStorageKey().c_str(), (int)newCount);
    }
}

void AddCommandToHiddenMru(const std::wstring& cmd) {
    std::wstring norm = NormalizeCmdKey(cmd);
    if (norm.empty()) return;
    auto hiddenKeys = LoadHiddenMruCommands();
    if (std::find(hiddenKeys.begin(), hiddenKeys.end(), norm) == hiddenKeys.end()) {
        hiddenKeys.insert(hiddenKeys.begin(), norm);
        SaveHiddenMruCommands(hiddenKeys);
    }
}

void RemoveCommandFromHiddenMru(const std::wstring& cmd) {
    std::wstring norm = NormalizeCmdKey(cmd);
    if (norm.empty()) return;
    auto hiddenKeys = LoadHiddenMruCommands();
    auto newEnd = std::remove(hiddenKeys.begin(), hiddenKeys.end(), norm);
    if (newEnd != hiddenKeys.end()) {
        hiddenKeys.erase(newEnd, hiddenKeys.end());
        SaveHiddenMruCommands(hiddenKeys);
    }
}

void ClearCurrentUserStoredHistory() {
    DeleteAllStoredHistoryTimestampValues();

    auto hiddenKeys = LoadHiddenMruCommands();
    auto addHidden = [&](const std::wstring& rawCmd) {
        std::wstring norm = NormalizeCmdKey(rawCmd);
        if (!norm.empty() && std::find(hiddenKeys.begin(), hiddenKeys.end(), norm) == hiddenKeys.end()) {
            hiddenKeys.insert(hiddenKeys.begin(), norm);
        }
    };

    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\RunMRU",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        wchar_t mruList[64] = {};
        DWORD cbList = sizeof(mruList);
        if (RegGetValueW(hKey, nullptr, L"MRUList", RRF_RT_REG_SZ, nullptr, mruList, &cbList) == ERROR_SUCCESS) {
            for (int i = 0; mruList[i] != L'\0'; ++i) {
                wchar_t valName[2] = { mruList[i], L'\0' };
                wchar_t cmdBuf[MAX_PATH] = {};
                DWORD cbCmd = sizeof(cmdBuf);
                if (RegGetValueW(hKey, nullptr, valName, RRF_RT_REG_SZ, nullptr, cmdBuf, &cbCmd) == ERROR_SUCCESS) {
                    size_t len = wcslen(cmdBuf);
                    if (len >= 2 && cmdBuf[len - 2] == L'\\' && cmdBuf[len - 1] == L'1') {
                        cmdBuf[len - 2] = L'\0';
                    }
                    addHidden(cmdBuf);
                }
            }
        }
        RegCloseKey(hKey);
    }

    SaveHiddenMruCommands(hiddenKeys);
}

std::wstring GetUserOverrideKey(const wchar_t* name) {
    return std::wstring(L"InAppCfg_") + name + L"_" + GetCachedUserSidString();
}

static std::wstring TrimWsLocal(const wchar_t* raw) {
    std::wstring r = raw ? raw : L"";
    while (!r.empty() && iswspace(r.front())) r.erase(r.begin());
    while (!r.empty() && iswspace(r.back())) r.pop_back();
    return r;
}

struct WindhawkRawSnapshot {
    bool valid = false;
    std::wstring language;
    std::wstring themePreset;
    std::wstring customBgColor;
    std::wstring customBorderColor;
    std::wstring windowBorderMode;
    int customCornerRadius = -1;
    int innerCornerRadius = -1;
    std::wstring customBackgroundPath;
    int backgroundOpacityPercent = kDefaultBackgroundOpacityPercent;
    std::wstring dialogPosition;
    std::wstring colorMode;
    DialogLayout dialogLayout = DialogLayout::Classic;
    HiddenActions hiddenActions{};
    std::wstring uiScalePercent;
    std::wstring dialogWidthPreset;
    int customDialogWidth = 0;
    int customBarHeight = 0;
    int customFontSize = 0;
    std::wstring taskbarClickAction;
    int maxHistoryItems = 20;
    int rememberPosition = 0;
    int showTimestamp = 1;
    int clearInitialInput = 0;
    int closeOnClickOutside = 0;
    int runAsAdmin = 0;
    std::wstring adminIndicatorPlacement;
    int ctrlEnterSwitchesPrivileges = 0;
    int macOsUi = 0;
    std::wstring macOsTheme;
    int macOsGlassTint = 20;
    std::wstring uiFontFamily;
    std::vector<CommandAlias> customAliases;
};

static WindhawkRawSnapshot g_lastWhSnapshot;
static std::mutex g_whSnapshotMutex;

static bool AliasesEqual(const std::vector<CommandAlias>& a, const std::vector<CommandAlias>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i].alias != b[i].alias || a[i].command != b[i].command || a[i].runAsAdmin != b[i].runAsAdmin) {
            return false;
        }
    }
    return true;
}

static void SaveInAppAliasesOverride(const std::vector<CommandAlias>& aliases) {
    int prevCount = std::clamp(Wh_GetIntValue(GetUserOverrideKey(L"aliasCount").c_str(), -1), -1, 64);
    int newCount = static_cast<int>((std::min)(aliases.size(), static_cast<size_t>(64)));
    for (int i = 0; i < newCount; ++i) {
        Wh_SetStringValue(GetUserOverrideKey((L"aliasName_" + std::to_wstring(i)).c_str()).c_str(), aliases[i].alias.c_str());
        Wh_SetStringValue(GetUserOverrideKey((L"aliasCmd_" + std::to_wstring(i)).c_str()).c_str(), aliases[i].command.c_str());
        Wh_SetIntValue(GetUserOverrideKey((L"aliasAdmin_" + std::to_wstring(i)).c_str()).c_str(), aliases[i].runAsAdmin ? 1 : 0);
    }
    for (int i = newCount; i < prevCount; ++i) {
        Wh_DeleteValue(GetUserOverrideKey((L"aliasName_" + std::to_wstring(i)).c_str()).c_str());
        Wh_DeleteValue(GetUserOverrideKey((L"aliasCmd_" + std::to_wstring(i)).c_str()).c_str());
        Wh_DeleteValue(GetUserOverrideKey((L"aliasAdmin_" + std::to_wstring(i)).c_str()).c_str());
    }
    Wh_SetIntValue(GetUserOverrideKey(L"aliasCount").c_str(), newCount);
}

static void ClearInAppAliasesOverride() {
    int prevCount = std::clamp(Wh_GetIntValue(GetUserOverrideKey(L"aliasCount").c_str(), -1), -1, 64);
    for (int i = 0; i < prevCount; ++i) {
        Wh_DeleteValue(GetUserOverrideKey((L"aliasName_" + std::to_wstring(i)).c_str()).c_str());
        Wh_DeleteValue(GetUserOverrideKey((L"aliasCmd_" + std::to_wstring(i)).c_str()).c_str());
        Wh_DeleteValue(GetUserOverrideKey((L"aliasAdmin_" + std::to_wstring(i)).c_str()).c_str());
    }
    Wh_DeleteValue(GetUserOverrideKey(L"aliasCount").c_str());
}

std::wstring ReadGroupedStringSetting(const wchar_t* groupedKey, const wchar_t* flatKey, const wchar_t* defaultVal) {
    auto grp = WindhawkUtils::StringSetting::make(groupedKey);
    if (grp.get() && grp.get()[0] != L'\0') {
        return grp.get();
    }
    if (flatKey) {
        auto flt = WindhawkUtils::StringSetting::make(flatKey);
        if (flt.get() && flt.get()[0] != L'\0') return flt.get();
    }
    return defaultVal ? defaultVal : L"";
}

int ReadGroupedIntSetting(const wchar_t* groupedKey, const wchar_t* flatKey, int defaultVal) {
    int v = Wh_GetIntSetting(groupedKey);
    if (v != 0) return v;
    int vf = Wh_GetIntSetting(flatKey);
    if (vf != 0) return vf;
    return defaultVal;
}

int ParseInnerCornerRadius(const std::wstring& value) {
    wchar_t* end = nullptr;
    const long radius = std::wcstol(value.c_str(), &end, 10);
    return end != value.c_str() && *end == L'\0' && radius >= 0 && radius <= 28
        ? static_cast<int>(radius) : -1;
}

void ImportCatalogSettings(const WindhawkRawSnapshot& current) {
    const auto imported = GetUserOverrideKey(L"catalogSettingsImported");
    if (Wh_GetIntValue(imported.c_str(), 0)) return;

    bool saved = true;
    const auto layoutKey = GetUserOverrideKey(L"dialogLayout");
    wchar_t layout[16]{};
    const int catalogLayout = Wh_GetIntValue(GetUserOverrideKey(L"minimalModeV3").c_str(), -1);
    const bool catalogPill = catalogLayout == 1 ||
        (catalogLayout < 0 && Wh_GetIntSetting(L"layoutGroup.minimalMode") == 1);
    if (catalogPill && current.dialogLayout == DialogLayout::Classic &&
        !Wh_GetStringValue(layoutKey.c_str(), layout, ARRAYSIZE(layout))) {
        saved = Wh_SetStringValue(layoutKey.c_str(), kDialogLayoutValues[1]) && saved;
    }

    const auto opacityKey = GetUserOverrideKey(L"backgroundOpacityPercent");
    const int catalogAlphaOverride = Wh_GetIntValue(GetUserOverrideKey(L"customBackgroundOpacity").c_str(), -1);
    const int catalogAlpha = catalogAlphaOverride >= 0 ? catalogAlphaOverride
        : Wh_GetIntSetting(L"appearanceGroup.customBackgroundOpacity");
    if ((catalogAlpha > 0 || catalogAlphaOverride == 0) &&
        current.backgroundOpacityPercent == kDefaultBackgroundOpacityPercent &&
        Wh_GetIntValue(opacityKey.c_str(), -1) < 0) {
        const int percent = CatalogOpacityToPercent(catalogAlpha);
        if (percent != kDefaultBackgroundOpacityPercent) {
            saved = Wh_SetIntValue(opacityKey.c_str(), percent) && saved;
        }
    }

    const auto borderColorKey = GetUserOverrideKey(L"customBorderColor");
    wchar_t borderColor[32]{};
    const auto catalogBorderColor = WindhawkUtils::StringSetting::make(L"appearanceGroup.customBorderColor");
    if (current.customBorderColor.empty() && catalogBorderColor.get() && catalogBorderColor.get()[0] &&
        !Wh_GetStringValue(borderColorKey.c_str(), borderColor, ARRAYSIZE(borderColor))) {
        saved = Wh_SetStringValue(borderColorKey.c_str(), catalogBorderColor.get()) && saved;
    }
    if (saved) Wh_SetIntValue(imported.c_str(), 1);
}

void LoadSettings(bool fromSettingsChanged = false) {
    // Capture current raw Windhawk settings to selectively drop overrides ONLY for settings that actually changed
    WindhawkRawSnapshot curWh;
    curWh.valid                   = true;
    curWh.language                = ReadGroupedStringSetting(L"appearanceGroup.language", L"language", L"auto");
    curWh.themePreset             = ReadGroupedStringSetting(L"appearanceGroup.themePreset", L"themePreset", L"windows_blur");
    curWh.customBgColor           = ReadGroupedStringSetting(L"appearanceGroup.customBgColor", L"customBgColor", L"");
    curWh.customBorderColor       = ReadGroupedStringSetting(L"windowBordersGroup.customBorderColor", L"customBorderColor", L"");
    curWh.windowBorderMode        = ReadGroupedStringSetting(L"windowBordersGroup.windowBorderMode", nullptr, L"default");
    curWh.customCornerRadius      = Wh_GetIntSetting(L"appearanceGroup.customCornerRadius");
    curWh.innerCornerRadius = ParseInnerCornerRadius(ReadGroupedStringSetting(
        L"appearanceGroup.innerCornerRadius", nullptr, L"-1"));
    curWh.customBackgroundPath    = ReadGroupedStringSetting(L"appearanceGroup.customBackgroundPath", L"customBackgroundPath", L"");
    const int opacity = Wh_GetIntSetting(L"appearanceGroup.backgroundOpacityPercent");
    curWh.backgroundOpacityPercent = opacity != 0 ? opacity : kDefaultBackgroundOpacityPercent;
    curWh.dialogPosition          = ReadGroupedStringSetting(L"layoutGroup.dialogPosition", L"dialogPosition", L"auto");
    curWh.colorMode               = ReadGroupedStringSetting(L"appearanceGroup.colorMode", L"colorMode", L"auto");
    curWh.dialogLayout = ParseDialogLayout(ReadGroupedStringSetting(L"layoutGroup.dialogLayout", nullptr, L"classic"));
    for (size_t i = 0; i < kRunActionCount; ++i) {
        curWh.hiddenActions[i] = Wh_GetIntSetting(L"actionButtonsGroup.%s", kHiddenActionKeys[i]) != 0;
    }
    curWh.uiScalePercent          = ReadGroupedStringSetting(L"layoutGroup.uiScalePercent", L"uiScalePercent", L"100");
    curWh.dialogWidthPreset       = ReadGroupedStringSetting(L"layoutGroup.dialogWidthPreset", nullptr, L"default");
    curWh.customDialogWidth       = ReadGroupedIntSetting(L"layoutGroup.customDialogWidth", L"customDialogWidth", 0);
    curWh.customBarHeight         = ReadGroupedIntSetting(L"layoutGroup.customBarHeight", L"customBarHeight", 0);
    curWh.customFontSize          = ReadGroupedIntSetting(L"layoutGroup.customFontSize", L"customFontSize", 0);
    curWh.taskbarClickAction      = ReadGroupedStringSetting(L"historyBehaviorGroup.taskbarClickAction", L"taskbarClickAction", L"minimize");
    curWh.maxHistoryItems         = Wh_GetIntSetting(L"historyBehaviorGroup.maxHistoryItems");
    curWh.rememberPosition        = (Wh_GetIntSetting(L"layoutGroup.rememberPosition") != 0) ? 1 : 0;
    curWh.showTimestamp           = (Wh_GetIntSetting(L"historyBehaviorGroup.showTimestamp") != 0) ? 1 : 0;
    curWh.clearInitialInput       = (Wh_GetIntSetting(L"historyBehaviorGroup.clearInitialInput") != 0) ? 1 : 0;
    curWh.closeOnClickOutside     = (Wh_GetIntSetting(L"historyBehaviorGroup.closeOnClickOutside") != 0) ? 1 : 0;
    curWh.runAsAdmin              = (Wh_GetIntSetting(L"historyBehaviorGroup.runAsAdmin") != 0) ? 1 : 0;
    curWh.adminIndicatorPlacement = ReadGroupedStringSetting(L"historyBehaviorGroup.adminIndicatorPlacement", nullptr, L"panel");
    curWh.ctrlEnterSwitchesPrivileges = Wh_GetIntSetting(L"historyBehaviorGroup.ctrlEnterSwitchesPrivileges");
    curWh.macOsUi = Wh_GetIntSetting(L"experimentalGroup.macOsUi") != 0 ? 1 : 0;
    curWh.macOsTheme = ReadGroupedStringSetting(L"experimentalGroup.macOsTheme", nullptr, L"macos_default");
    curWh.macOsGlassTint = std::clamp(Wh_GetIntSetting(L"experimentalGroup.macOsGlassTint"), 0, 100);
    curWh.uiFontFamily = ReadGroupedStringSetting(L"experimentalGroup.uiFontFamily", nullptr, L"segoe_ui");
    for (int i = 0; i < 64; ++i) {
        auto aStr = WindhawkUtils::StringSetting::make(L"customAliases[%d].alias", i);
        auto cStr = WindhawkUtils::StringSetting::make(L"customAliases[%d].command", i);
        if ((!aStr.get() || !aStr.get()[0]) && (!cStr.get() || !cStr.get()[0])) break;
        std::wstring a = TrimWsLocal(aStr.get() ? aStr.get() : L"");
        std::wstring c = TrimWsLocal(cStr.get() ? cStr.get() : L"");
        if (!a.empty() && !c.empty()) {
            curWh.customAliases.push_back({ a, c, Wh_GetIntSetting(L"customAliases[%d].runAsAdmin", i) != 0 });
        }
    }

    {
        std::lock_guard<std::mutex> slock(g_whSnapshotMutex);
        if (fromSettingsChanged && g_lastWhSnapshot.valid) {
            auto dropIfChanged = [](bool changed, const wchar_t* key) {
                if (changed) Wh_DeleteValue(GetUserOverrideKey(key).c_str());
            };
            dropIfChanged(curWh.language != g_lastWhSnapshot.language, L"language");
            dropIfChanged(curWh.themePreset != g_lastWhSnapshot.themePreset, L"themePreset");
            dropIfChanged(curWh.customBgColor != g_lastWhSnapshot.customBgColor, L"customBgColor");
            dropIfChanged(curWh.customBorderColor != g_lastWhSnapshot.customBorderColor, L"customBorderColor");
            dropIfChanged(curWh.windowBorderMode != g_lastWhSnapshot.windowBorderMode, L"windowBorderMode");
            dropIfChanged(curWh.customCornerRadius != g_lastWhSnapshot.customCornerRadius, L"customCornerRadius");
            dropIfChanged(curWh.innerCornerRadius != g_lastWhSnapshot.innerCornerRadius, L"innerCornerRadius");
            dropIfChanged(curWh.customBackgroundPath != g_lastWhSnapshot.customBackgroundPath, L"customBackgroundPath");
            dropIfChanged(curWh.backgroundOpacityPercent != g_lastWhSnapshot.backgroundOpacityPercent, L"backgroundOpacityPercent");
            dropIfChanged(curWh.dialogPosition != g_lastWhSnapshot.dialogPosition, L"dialogPosition");
            dropIfChanged(curWh.colorMode != g_lastWhSnapshot.colorMode, L"colorMode");
            dropIfChanged(curWh.dialogLayout != g_lastWhSnapshot.dialogLayout, L"dialogLayout");
            for (size_t i = 0; i < kRunActionCount; ++i) {
                dropIfChanged(curWh.hiddenActions[i] != g_lastWhSnapshot.hiddenActions[i], kHiddenActionKeys[i]);
            }
            dropIfChanged(curWh.uiScalePercent != g_lastWhSnapshot.uiScalePercent, L"uiScalePercent");
            dropIfChanged(curWh.dialogWidthPreset != g_lastWhSnapshot.dialogWidthPreset, L"dialogWidthPreset");
            dropIfChanged(curWh.customDialogWidth != g_lastWhSnapshot.customDialogWidth, L"customDialogWidth");
            dropIfChanged(curWh.customBarHeight != g_lastWhSnapshot.customBarHeight, L"customBarHeight");
            dropIfChanged(curWh.customFontSize != g_lastWhSnapshot.customFontSize, L"customFontSize");
            dropIfChanged(curWh.taskbarClickAction != g_lastWhSnapshot.taskbarClickAction, L"taskbarClickAction");
            dropIfChanged(curWh.maxHistoryItems != g_lastWhSnapshot.maxHistoryItems, L"maxHistoryItems");
            dropIfChanged(curWh.rememberPosition != g_lastWhSnapshot.rememberPosition, L"rememberPosition");
            dropIfChanged(curWh.showTimestamp != g_lastWhSnapshot.showTimestamp, L"showTimestamp");
            dropIfChanged(curWh.clearInitialInput != g_lastWhSnapshot.clearInitialInput, L"clearInitialInput");
            dropIfChanged(curWh.closeOnClickOutside != g_lastWhSnapshot.closeOnClickOutside, L"closeOnClickOutside");
            dropIfChanged(curWh.runAsAdmin != g_lastWhSnapshot.runAsAdmin, L"runAsAdmin");
            dropIfChanged(curWh.adminIndicatorPlacement != g_lastWhSnapshot.adminIndicatorPlacement, L"adminIndicatorPlacement");
            dropIfChanged(curWh.ctrlEnterSwitchesPrivileges != g_lastWhSnapshot.ctrlEnterSwitchesPrivileges,
                          L"ctrlEnterSwitchesPrivileges");
            dropIfChanged(curWh.macOsUi != g_lastWhSnapshot.macOsUi, L"macOsUi");
            dropIfChanged(curWh.macOsTheme != g_lastWhSnapshot.macOsTheme, L"macOsTheme");
            dropIfChanged(curWh.macOsGlassTint != g_lastWhSnapshot.macOsGlassTint, L"macOsGlassTint");
            dropIfChanged(curWh.uiFontFamily != g_lastWhSnapshot.uiFontFamily, L"uiFontFamily");
            if (!AliasesEqual(curWh.customAliases, g_lastWhSnapshot.customAliases)) {
                ClearInAppAliasesOverride();
            }
        }
        g_lastWhSnapshot = curWh;
    }

    ImportCatalogSettings(curWh);
    ModSettings newSettings;
    newSettings.language = curWh.language;

    wchar_t strOverride[MAX_PATH] = {};
    if (Wh_GetStringValue(GetUserOverrideKey(L"language").c_str(), strOverride, MAX_PATH) > 0 && strOverride[0]) {
        newSettings.language = strOverride;
    }

    std::wstring preset = curWh.themePreset;
    {
        wchar_t ovBuf[48] = {};
        if (Wh_GetStringValue(GetUserOverrideKey(L"themePreset").c_str(), ovBuf, ARRAYSIZE(ovBuf)) > 0 && ovBuf[0]) {
            preset = ovBuf;
        }
    }
    newSettings.themePreset = preset;

    std::wstring bgHex = curWh.customBgColor;
    {
        wchar_t ovBuf[32] = {};
        if (Wh_GetStringValue(GetUserOverrideKey(L"customBgColor").c_str(), ovBuf, ARRAYSIZE(ovBuf)) > 0) {
            bgHex = (wcscmp(ovBuf, L"__NONE__") == 0) ? L"" : ovBuf;
        }
    }
    newSettings.customBgColor = bgHex;

    std::wstring bdHex = curWh.customBorderColor;
    {
        const auto key = GetUserOverrideKey(L"customBorderColor");
        wchar_t ovBuf[32] = {};
        const bool hasOverride = Wh_GetStringValue(key.c_str(), ovBuf, ARRAYSIZE(ovBuf)) > 0;
        if (hasOverride) {
            bdHex = (wcscmp(ovBuf, L"__NONE__") == 0) ? L"" : ovBuf;
        }
    }
    newSettings.customBorderColor = bdHex;
    wchar_t borderModeOverride[24]{};
    Wh_GetStringValue(GetUserOverrideKey(L"windowBorderMode").c_str(),
                      borderModeOverride, ARRAYSIZE(borderModeOverride));
    const std::wstring_view borderMode = borderModeOverride[0]
        ? std::wstring_view(borderModeOverride) : std::wstring_view(curWh.windowBorderMode);
    if (borderMode == L"windows") newSettings.windowBorderMode = WindowBorderMode::Windows;
    else if (borderMode == L"off") newSettings.windowBorderMode = WindowBorderMode::Off;

    int crOverride = Wh_GetIntValue(GetUserOverrideKey(L"customCornerRadius").c_str(), -99);
    newSettings.customCornerRadius = (crOverride >= -1) ? std::clamp(crOverride, -1, 28) : std::clamp(curWh.customCornerRadius, -1, 28);
    const int innerOverride = Wh_GetIntValue(GetUserOverrideKey(L"innerCornerRadius").c_str(), -2);
    newSettings.innerCornerRadius = innerOverride >= -1
        ? std::clamp(innerOverride, -1, 28) : curWh.innerCornerRadius;

    std::wstring bgPath = curWh.customBackgroundPath;
    {
        wchar_t ovBuf[MAX_PATH * 2] = {};
        if (Wh_GetStringValue(GetUserOverrideKey(L"customBackgroundPath").c_str(), ovBuf, ARRAYSIZE(ovBuf)) > 0) {
            bgPath = (wcscmp(ovBuf, L"__NONE__") == 0) ? L"" : ovBuf;
        }
    }
    newSettings.customBackgroundPath = bgPath;

    const int opacityOverride = Wh_GetIntValue(GetUserOverrideKey(L"backgroundOpacityPercent").c_str(), -1);
    newSettings.backgroundOpacityPercent = std::clamp(opacityOverride >= 0 ? opacityOverride : curWh.backgroundOpacityPercent,
                                                     kMinBackgroundOpacityPercent, 100);

    std::wstring posSetting = curWh.dialogPosition;
    {
        wchar_t ovBuf[32] = {};
        if (Wh_GetStringValue(GetUserOverrideKey(L"dialogPosition").c_str(), ovBuf, ARRAYSIZE(ovBuf)) > 0 && ovBuf[0]) {
            posSetting = ovBuf;
        }
    }
    newSettings.dialogPosition = posSetting;

    // Derive SurfaceTheme cleanly from Theme Preset + customBgColor (Liquid Glass & Windows Blur keep locked optimal defaults!)
    ResolvedThemeVisuals rvPreview = ResolveEffectiveThemeVisuals(newSettings, false);
    newSettings.surfaceTheme = rvPreview.surface;

    std::wstring colStr = curWh.colorMode;
    if (Wh_GetStringValue(GetUserOverrideKey(L"colorMode").c_str(), strOverride, MAX_PATH) > 0 && strOverride[0]) {
        colStr = strOverride;
    }
    if (colStr == L"light") {
        newSettings.colorMode = ColorMode::Light;
    } else if (colStr == L"dark") {
        newSettings.colorMode = ColorMode::Dark;
    } else {
        newSettings.colorMode = ColorMode::Auto;
    }

    wchar_t layoutOverride[16]{};
    Wh_GetStringValue(GetUserOverrideKey(L"dialogLayout").c_str(), layoutOverride, ARRAYSIZE(layoutOverride));
    newSettings.dialogLayout = layoutOverride[0] ? ParseDialogLayout(layoutOverride) : curWh.dialogLayout;
    for (size_t i = 0; i < kRunActionCount; ++i) {
        int value = Wh_GetIntValue(GetUserOverrideKey(kHiddenActionKeys[i]).c_str(), -1);
        newSettings.hiddenActions[i] = value < 0 ? curWh.hiddenActions[i] : value != 0;
    }

    std::wstring scaleStr = curWh.uiScalePercent;
    int scaleSetting = !scaleStr.empty() ? _wtoi(scaleStr.c_str()) : 100;
    if (scaleSetting <= 0) scaleSetting = 100;
    int scaleOverride = Wh_GetIntValue(GetUserOverrideKey(L"uiScalePercent").c_str(), -1);
    newSettings.uiScalePercent = std::clamp(scaleOverride > 0 ? scaleOverride : scaleSetting, 85, 120);

    wchar_t widthPresetOverride[16]{};
    Wh_GetStringValue(GetUserOverrideKey(L"dialogWidthPreset").c_str(), widthPresetOverride,
                      ARRAYSIZE(widthPresetOverride));
    const std::wstring_view widthPreset = widthPresetOverride[0]
        ? std::wstring_view(widthPresetOverride) : std::wstring_view(curWh.dialogWidthPreset);
    if (widthPreset == L"narrow") newSettings.dialogWidthPreset = DialogWidthPreset::Narrow;
    if (widthPreset == L"wide") newSettings.dialogWidthPreset = DialogWidthPreset::Wide;

    int widthOverride = Wh_GetIntValue(GetUserOverrideKey(L"customDialogWidth").c_str(), -1);
    int rawWidth = (widthOverride >= 0) ? widthOverride : curWh.customDialogWidth;
    newSettings.customDialogWidth = (rawWidth > 0) ? std::clamp(rawWidth, 360, 1200) : 0;

    int heightOverride = Wh_GetIntValue(GetUserOverrideKey(L"customBarHeight").c_str(), -1);
    int rawHeight = (heightOverride >= 0) ? heightOverride : curWh.customBarHeight;
    if (rawHeight >= 150) {
        rawHeight = MulDiv(rawHeight, kBaseInputBarHeight, kBaseInputBarHeight + 5 * kLegacyRowHeight + kLegacyListPadding);
    }
    newSettings.customBarHeight = (rawHeight > 0) ? std::clamp(rawHeight, 36, 96) : 0;

    int fontOverride = Wh_GetIntValue(GetUserOverrideKey(L"customFontSize").c_str(), -1);
    int rawFont = (fontOverride >= 0) ? fontOverride : curWh.customFontSize;
    newSettings.customFontSize = (rawFont > 0) ? std::clamp(rawFont, 9, 24) : 0;

    std::wstring tbAct = curWh.taskbarClickAction;
    if (Wh_GetStringValue(GetUserOverrideKey(L"taskbarClickAction").c_str(), strOverride, MAX_PATH) > 0 && strOverride[0]) {
        tbAct = strOverride;
    }
    newSettings.taskbarIconMode = ParseTaskbarIconMode(tbAct);

    // Liquid Glass & Windows Blur optical parameters are locked to their tuned defaults
    newSettings.glassOpacity = -100;
    newSettings.blurOpacity  = 255;

    // App suggestions & web search are always enabled by default
    newSettings.enableAppSuggestions = true;

    int maxHistSetting = curWh.maxHistoryItems;
    if (maxHistSetting == 0 && !fromSettingsChanged) {
        int legacyMax = Wh_GetIntSetting(L"maxHistoryItems");
        if (legacyMax > 0) maxHistSetting = legacyMax;
    }
    int maxHistOverride = Wh_GetIntValue(GetUserOverrideKey(L"maxHistoryItems").c_str(), -1);
    newSettings.maxHistoryItems = std::clamp(maxHistOverride >= 0 ? maxHistOverride : maxHistSetting, 0, kMaxHistoryItems);

    int visRowsSetting = ReadGroupedIntSetting(L"historyBehaviorGroup.visibleHistoryRows", L"visibleHistoryRows", 5);
    if (visRowsSetting <= 0) visRowsSetting = 5;
    newSettings.visibleHistoryRows = std::clamp(visRowsSetting, 3, 10);

    int rememberPosOverride = Wh_GetIntValue(GetUserOverrideKey(L"rememberPosition").c_str(), -1);
    if (rememberPosOverride >= 0) {
        newSettings.rememberPosition = (rememberPosOverride != 0);
    } else {
        newSettings.rememberPosition = curWh.rememberPosition != 0;
    }

    int showTsOverride = Wh_GetIntValue(GetUserOverrideKey(L"showTimestamp").c_str(), -1);
    newSettings.showTimestamp = (showTsOverride >= 0) ? (showTsOverride != 0) : curWh.showTimestamp != 0;
    int clearInitOverride = Wh_GetIntValue(GetUserOverrideKey(L"clearInitialInput").c_str(), -1);
    if (clearInitOverride >= 0) {
        newSettings.clearInitialInput = (clearInitOverride != 0);
    } else {
        newSettings.clearInitialInput = curWh.clearInitialInput != 0;
    }
    int closeOutOverride = Wh_GetIntValue(GetUserOverrideKey(L"closeOnClickOutside").c_str(), -1);
    newSettings.closeOnClickOutside = (closeOutOverride >= 0) ? (closeOutOverride != 0) : curWh.closeOnClickOutside != 0;

    newSettings.runAsAdmin = Wh_GetIntValue(GetUserOverrideKey(L"runAsAdmin").c_str(), curWh.runAsAdmin) != 0;
    wchar_t adminIndicatorOverride[16]{};
    Wh_GetStringValue(GetUserOverrideKey(L"adminIndicatorPlacement").c_str(), adminIndicatorOverride,
                      ARRAYSIZE(adminIndicatorOverride));
    const std::wstring_view adminIndicator = adminIndicatorOverride[0]
        ? std::wstring_view(adminIndicatorOverride) : std::wstring_view(curWh.adminIndicatorPlacement);
    newSettings.inlineAdminIndicator = adminIndicator == L"field";
    newSettings.ctrlEnterSwitchesPrivileges = Wh_GetIntValue(
        GetUserOverrideKey(L"ctrlEnterSwitchesPrivileges").c_str(), curWh.ctrlEnterSwitchesPrivileges) != 0;
    newSettings.macOsUi = Wh_GetIntValue(GetUserOverrideKey(L"macOsUi").c_str(), curWh.macOsUi) != 0;
    {
        wchar_t macThOv[32] = {};
        Wh_GetStringValue(GetUserOverrideKey(L"macOsTheme").c_str(), macThOv, ARRAYSIZE(macThOv));
        newSettings.macOsTheme = macThOv[0] ? std::wstring(macThOv) : curWh.macOsTheme;
        if (newSettings.macOsTheme != L"macos_liquid_glass") newSettings.macOsTheme = L"macos_default";
    }
    {
        int glassTintOv = Wh_GetIntValue(GetUserOverrideKey(L"macOsGlassTint").c_str(), -1);
        newSettings.macOsGlassTint = std::clamp(glassTintOv >= 0 ? glassTintOv : curWh.macOsGlassTint, 0, 100);
    }
    {
        wchar_t fontOv[32] = {};
        Wh_GetStringValue(GetUserOverrideKey(L"uiFontFamily").c_str(), fontOv, ARRAYSIZE(fontOv));
        if (fontOv[0]) {
            newSettings.uiFontFamily = fontOv;
        } else {
            newSettings.uiFontFamily = newSettings.macOsUi ? L"sf_pro" : curWh.uiFontFamily;
        }
        if (newSettings.uiFontFamily != L"sf_pro") newSettings.uiFontFamily = L"segoe_ui";
    }
    g_useMacOsFont.store(newSettings.uiFontFamily == L"sf_pro");

    newSettings.customAliases.clear();
    int aliasCountOv = Wh_GetIntValue(GetUserOverrideKey(L"aliasCount").c_str(), -1);
    if (aliasCountOv >= 0) {
        int lim = std::clamp(aliasCountOv, 0, 64);
        for (int i = 0; i < lim; ++i) {
            const auto suffix = std::to_wstring(i);
            auto a = TrimWsLocal(ReadStoredRunText(GetUserOverrideKey((L"aliasName_" + suffix).c_str())).c_str());
            auto c = TrimWsLocal(ReadStoredRunText(GetUserOverrideKey((L"aliasCmd_" + suffix).c_str())).c_str());
            if (!a.empty() && !c.empty()) {
                CommandAlias ca;
                ca.alias = a;
                ca.command = c;
                ca.runAsAdmin = (Wh_GetIntValue(GetUserOverrideKey((L"aliasAdmin_" + std::to_wstring(i)).c_str()).c_str(), 0) != 0);
                newSettings.customAliases.push_back(std::move(ca));
            }
        }
    } else {
        newSettings.customAliases = curWh.customAliases;
    }

    bool clearRequested = (Wh_GetIntSetting(L"historyBehaviorGroup.clearStoredHistory") != 0) ||
                          (Wh_GetIntSetting(L"clearStoredHistory") != 0);
    const std::wstring& ackKey = GetClearAckStorageKey();
    int ack = Wh_GetIntValue(ackKey.c_str(), 0);
    if (clearRequested) {
        if (ack == 0) {
            if (fromSettingsChanged) {
                ClearCurrentUserStoredHistory();
            }
            Wh_SetIntValue(ackKey.c_str(), 1);
        }
    } else if (ack != 0) {
        Wh_SetIntValue(ackKey.c_str(), 0);
    }

    LocalizedStrings resolvedI18n = GetLocalizedStringsForLanguage(newSettings.language);

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(newSettings);
        g_i18n = resolvedI18n;
    }
}

// --- Embedded Modern Run Icon & Automatic Windhawk Storage Lifecycle (Install / Update / Uninstall) ---

constexpr wchar_t kRunIconAssetVersion[]  = WH_MOD_VERSION L"-modern-run-icon-v2";
constexpr wchar_t kRunIconIcoFileName[]   = L"modern-run-icon.ico";
constexpr wchar_t kRunIconPngFileName[]   = L"modern-run-icon.png";
constexpr wchar_t kRunIconVersionKey[]    = L"InstalledRunIconVersion";
constexpr wchar_t kOrigRunAppId[]         = L"Microsoft.Windows.Shell.RunDialog";
constexpr wchar_t kCustomRunAppId[]       = L"Windhawk.ModernRunDialog.UI";

static const PROPERTYKEY kPKEY_AppUserModel_ID = {
    { 0x9F4C2855, 0x9F79, 0x4B39, { 0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3 } }, 5
};
static const PROPERTYKEY kPKEY_AppUserModel_RelaunchCommand = {
    { 0x9F4C2855, 0x9F79, 0x4B39, { 0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3 } }, 2
};
static const PROPERTYKEY kPKEY_AppUserModel_RelaunchIconResource = {
    { 0x9F4C2855, 0x9F79, 0x4B39, { 0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3 } }, 3
};
static const PROPERTYKEY kPKEY_AppUserModel_RelaunchDisplayNameResource = {
    { 0x9F4C2855, 0x9F79, 0x4B39, { 0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3 } }, 4
};
static const PROPERTYKEY kPKEY_AppUserModel_PreventPinning = {
    { 0x9F4C2855, 0x9F79, 0x4B39, { 0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3 } }, 9
};

#ifndef ICON_SMALL2
#define ICON_SMALL2 2
#endif

constexpr uint8_t kEmbeddedModernRunPng[12323] = {
    0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52,
    0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x08, 0x06, 0x00, 0x00, 0x00, 0x5C, 0x72, 0xA8,
    0x66, 0x00, 0x00, 0x2F, 0xEA, 0x49, 0x44, 0x41, 0x54, 0x78, 0xDA, 0xED, 0x7D, 0x79, 0x94, 0x1E,
    0xD5, 0x75, 0xE7, 0xEF, 0xBE, 0xFA, 0xBA, 0x5B, 0xDD, 0xAD, 0x1D, 0xB1, 0x2F, 0x52, 0x83, 0x00,
    0x49, 0x48, 0x48, 0x40, 0x1B, 0x49, 0x20, 0xDB, 0xC4, 0x01, 0x32, 0x71, 0xBC, 0x04, 0x90, 0x04,
    0xC4, 0x83, 0x4D, 0x98, 0xC9, 0xCC, 0xF8, 0xE4, 0xCC, 0x99, 0x33, 0xF1, 0xCC, 0xD8, 0xB1, 0x27,
    0x69, 0xDA, 0x63, 0xFB, 0xC4, 0x1E, 0x67, 0x4E, 0x7C, 0xBC, 0x12, 0x43, 0x4C, 0x9C, 0x64, 0x8C,
    0x2D, 0x16, 0x93, 0x38, 0x76, 0x1C, 0x73, 0x04, 0x42, 0x92, 0x91, 0x98, 0xC6, 0x98, 0x55, 0x66,
    0x13, 0x88, 0x4D, 0x1B, 0x42, 0x48, 0xEA, 0x6E, 0xF5, 0x56, 0xEF, 0xCE, 0x1F, 0xF5, 0x6A, 0xAF,
    0xFA, 0xBE, 0xFA, 0xF6, 0xAA, 0xE6, 0xFE, 0x44, 0xD1, 0xDF, 0x5A, 0xDF, 0xAB, 0x57, 0xEF, 0xFE,
    0xEE, 0xF2, 0xEE, 0xBB, 0x0F, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02,
    0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40,
    0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10,
    0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04,
    0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81,
    0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20,
    0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08,
    0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0xA9, 0xA0, 0x69, 0x7D, 0x75, 0x03, 0x03, 0x6A,
    0xFD, 0xB3, 0x17, 0xD0, 0xBB, 0xE3, 0x62, 0x05, 0x2D, 0x15, 0x15, 0xBE, 0x36, 0x9B, 0x28, 0x51,
    0xFD, 0xE2, 0xB6, 0x21, 0xF0, 0xF8, 0x99, 0x65, 0xE0, 0x5B, 0x07, 0xC1, 0x04, 0x62, 0xB9, 0x27,
    0x29, 0x42, 0x7F, 0xED, 0xFA, 0xBB, 0x2D, 0xE9, 0x08, 0xC1, 0xF4, 0x1E, 0xE6, 0xAC, 0x7E, 0xB4,
    0x81, 0x2D, 0x80, 0xEB, 0xD2, 0x6B, 0x34, 0x9D, 0x3A, 0x64, 0x70, 0xF0, 0x56, 0x00, 0x83, 0xDA,
    0x7D, 0x6D, 0xED, 0x55, 0x0F, 0x2E, 0x06, 0xB0, 0x14, 0xC0, 0x39, 0x00, 0x9D, 0x0A, 0xA0, 0x37,
    0x7E, 0xCD, 0x54, 0x63, 0x27, 0x70, 0xA6, 0xAE, 0xE4, 0xC4, 0xCF, 0xFA, 0x9F, 0xA7, 0xB2, 0x67,
    0x6F, 0x37, 0xC9, 0x53, 0xFA, 0xE5, 0x96, 0x6D, 0x1B, 0x55, 0x38, 0x2B, 0x57, 0x3D, 0x02, 0x19,
    0x9C, 0xA9, 0x3B, 0xB8, 0xCA, 0xD6, 0x84, 0xEF, 0x3E, 0x79, 0xFF, 0x94, 0xF9, 0xBF, 0x32, 0xFF,
    0x57, 0xDE, 0xEB, 0xEE, 0x6B, 0x09, 0x07, 0x3B, 0x9F, 0xB1, 0x02, 0xE7, 0x70, 0x5F, 0x57, 0x80,
    0x79, 0x0E, 0x28, 0x0E, 0x3C, 0x06, 0xC1, 0x32, 0xBF, 0xEC, 0x3C, 0x07, 0x14, 0xF9, 0x6D, 0x36,
    0x7F, 0x27, 0x01, 0x1C, 0x02, 0x78, 0x0F, 0x80, 0xE7, 0x00, 0xFA, 0xCD, 0x17, 0x37, 0x9F, 0x7D,
    0xC4, 0x6D, 0xF5, 0x8F, 0x36, 0xB0, 0xB5, 0x71, 0x13, 0x34, 0x6A, 0xB0, 0x0A, 0xA6, 0x01, 0x01,
    0x30, 0x61, 0xC3, 0x26, 0x85, 0x4D, 0x1B, 0x6D, 0x47, 0xE8, 0x37, 0x2F, 0x07, 0xE8, 0x3A, 0x00,
    0xBF, 0x0B, 0xE0, 0x02, 0x00, 0x33, 0xD3, 0x2F, 0x93, 0xEA, 0xEC, 0x0C, 0x4E, 0xFD, 0x36, 0x57,
    0x49, 0x16, 0x94, 0x3A, 0x80, 0xB9, 0xFD, 0xC2, 0x5F, 0xC3, 0xF5, 0x67, 0xF9, 0x2E, 0x55, 0xDD,
    0xCB, 0xDC, 0xF0, 0xA1, 0x13, 0xA5, 0xE2, 0x10, 0x01, 0x70, 0x02, 0x01, 0x90, 0x4A, 0x14, 0xFC,
    0x34, 0x52, 0x20, 0xEF, 0xBD, 0x38, 0x01, 0x58, 0x40, 0xEC, 0x3D, 0x02, 0xA0, 0xC8, 0xA5, 0xA5,
    0xD4, 0x3E, 0xDA, 0x03, 0x60, 0x1B, 0x80, 0xBB, 0x09, 0xF4, 0x2F, 0x5F, 0xD8, 0xDC, 0x37, 0xE6,
    0x2B, 0x41, 0xD2, 0xEF, 0x1E, 0x02, 0x18, 0x60, 0x05, 0x73, 0xC1, 0x6B, 0xAF, 0xDA, 0xDC, 0x0F,
    0xE0, 0x53, 0x00, 0x3E, 0x0A, 0xA0, 0x3B, 0x70, 0x69, 0xDA, 0x19, 0x39, 0xD4, 0x90, 0x4E, 0xE1,
    0x96, 0x08, 0x99, 0xB8, 0x77, 0x4D, 0xEF, 0x03, 0x4E, 0xB2, 0xC4, 0x8C, 0xF8, 0x73, 0x50, 0x83,
    0xAB, 0x88, 0x35, 0x10, 0xB6, 0x02, 0x42, 0x9A, 0x1E, 0x08, 0x5B, 0x08, 0x1C, 0x15, 0x6E, 0x82,
    0xC5, 0x71, 0xA1, 0x8F, 0x3E, 0x26, 0x63, 0x97, 0x50, 0xB4, 0xB1, 0x8E, 0x65, 0x60, 0x05, 0xDF,
    0x21, 0xD0, 0x53, 0x00, 0xBE, 0x05, 0xE0, 0x6F, 0xBE, 0xB0, 0xB9, 0x6F, 0x62, 0xC3, 0x06, 0xB6,
    0x36, 0x6D, 0x22, 0x7B, 0xDA, 0x13, 0xC0, 0x35, 0xD7, 0xDD, 0x6B, 0xDD, 0x77, 0xCF, 0xB5, 0xF6,
    0xDA, 0xAB, 0x36, 0xCF, 0x06, 0xF0, 0xE7, 0x00, 0xFE, 0x18, 0xC0, 0x0C, 0x73, 0x59, 0xB6, 0xB9,
    0x36, 0xF2, 0xBA, 0x4D, 0x20, 0x04, 0x90, 0xC1, 0x0A, 0x88, 0x13, 0x40, 0xDC, 0x15, 0x88, 0x13,
    0x42, 0x54, 0xCB, 0x27, 0x59, 0x05, 0x8E, 0x81, 0x9E, 0xA6, 0xF9, 0xA3, 0x56, 0x00, 0xA5, 0x0B,
    0x27, 0x93, 0xA3, 0xD0, 0xD8, 0xF0, 0x84, 0x32, 0x8E, 0xCC, 0x4E, 0x00, 0x9F, 0xF9, 0xC2, 0xE6,
    0xBE, 0x87, 0x06, 0x30, 0xA0, 0x06, 0x71, 0x2B, 0x67, 0x71, 0x09, 0x0A, 0x29, 0x19, 0x97, 0x5F,
    0xFD, 0x50, 0x69, 0xFB, 0xBF, 0x5E, 0x31, 0x75, 0xD9, 0xD5, 0x0F, 0x5E, 0x08, 0xC6, 0xF7, 0x18,
    0x7C, 0xB1, 0x79, 0xCB, 0x36, 0x1D, 0x42, 0xF9, 0xBA, 0x64, 0xAE, 0xA3, 0x1D, 0x5C, 0xE5, 0x2D,
    0x6C, 0x84, 0xE0, 0xD0, 0xF4, 0x13, 0xF4, 0xB2, 0x3F, 0xEF, 0x93, 0x80, 0x2B, 0xFC, 0x94, 0xEA,
    0xFB, 0xAB, 0x88, 0xD6, 0xA7, 0x0A, 0x2E, 0x01, 0x8C, 0x1B, 0x90, 0x2C, 0xEC, 0x56, 0x2A, 0x01,
    0x94, 0x8F, 0x11, 0x91, 0x6F, 0x12, 0x68, 0xC7, 0xCA, 0xA5, 0x12, 0x80, 0x29, 0x00, 0x7F, 0xF6,
    0xC5, 0xCD, 0x7D, 0x7F, 0xE1, 0xBC, 0xC9, 0xA8, 0x44, 0x02, 0x85, 0x23, 0x00, 0x57, 0xF3, 0x5F,
    0x76, 0xF5, 0x83, 0x57, 0x02, 0xF8, 0x01, 0x18, 0x0B, 0x18, 0x98, 0x02, 0xD8, 0x12, 0x6D, 0x2F,
    0xA8, 0x8B, 0x00, 0xCC, 0x63, 0x55, 0x67, 0x20, 0x30, 0x6A, 0x11, 0xF8, 0x04, 0x50, 0x99, 0x04,
    0x28, 0x40, 0x02, 0xE5, 0xA3, 0x45, 0x91, 0x30, 0xB2, 0x43, 0x04, 0xE4, 0x28, 0x3F, 0xBE, 0x7D,
    0xE5, 0x09, 0x43, 0xFF, 0x69, 0xE3, 0xA6, 0x0D, 0x26, 0x1E, 0x90, 0x4E, 0x02, 0x54, 0x2C, 0xE1,
    0xBF, 0xCF, 0xBA, 0xEF, 0x9E, 0x6B, 0xEC, 0xCB, 0xAF, 0x7E, 0xE8, 0xB7, 0x19, 0xB8, 0x1F, 0xCC,
    0xBD, 0x00, 0x6C, 0x06, 0x64, 0xDA, 0x4F, 0x50, 0x77, 0x2C, 0x20, 0x99, 0x00, 0xD2, 0xB4, 0xBF,
    0xAA, 0x52, 0xF8, 0xCB, 0xFB, 0xFD, 0xE5, 0x62, 0x00, 0x54, 0x51, 0x74, 0xBD, 0xB9, 0x0C, 0x06,
    0xA0, 0x8D, 0x97, 0xF1, 0xB7, 0xA5, 0xF7, 0xF6, 0xDD, 0x02, 0x00, 0x83, 0x83, 0x48, 0x75, 0x07,
    0x54, 0x91, 0x02, 0x7E, 0x46, 0xF8, 0x57, 0x00, 0xF8, 0x21, 0x18, 0xBD, 0xC6, 0xE4, 0x17, 0xE1,
    0x17, 0x34, 0x9E, 0x13, 0x38, 0x70, 0x64, 0xD1, 0x98, 0x9C, 0xD5, 0xAD, 0xE1, 0x2A, 0x1F, 0x67,
    0x3B, 0x8F, 0xF9, 0x47, 0x0C, 0x58, 0xCC, 0x98, 0x62, 0xC6, 0x27, 0x26, 0xB7, 0xEE, 0xFE, 0xD2,
    0xE0, 0x20, 0xE9, 0x0D, 0x1B, 0xD2, 0xE5, 0xBC, 0x20, 0x04, 0xE0, 0x44, 0x6A, 0x2E, 0xFF, 0x9D,
    0x2D, 0xB3, 0x19, 0xF8, 0x3B, 0x06, 0x4E, 0x70, 0x85, 0x5F, 0xE2, 0xE5, 0x82, 0xC6, 0x47, 0x23,
    0x22, 0x59, 0x18, 0x9C, 0x5D, 0x16, 0x39, 0xF0, 0x5D, 0xAE, 0xBB, 0x35, 0xE1, 0x73, 0xC5, 0x0F,
    0x36, 0xBF, 0x17, 0x25, 0x0F, 0xB6, 0x00, 0xB6, 0xC1, 0xF8, 0xF4, 0x67, 0x3F, 0xF0, 0xD2, 0x75,
    0x9B, 0x36, 0x91, 0xBD, 0xC1, 0x71, 0x91, 0x8B, 0x49, 0x00, 0x03, 0x03, 0xB7, 0x12, 0x06, 0x49,
    0xB3, 0xE6, 0x01, 0x30, 0x56, 0x82, 0x31, 0x25, 0xC2, 0x2F, 0x68, 0xA0, 0xC4, 0x03, 0xCC, 0x09,
    0x26, 0x40, 0x05, 0x45, 0x1F, 0x78, 0x81, 0x23, 0xC2, 0x5F, 0x4E, 0xA4, 0xB9, 0xC2, 0x67, 0x52,
    0x68, 0xA8, 0x02, 0x55, 0x04, 0xFF, 0x81, 0x5C, 0x9B, 0x9F, 0x81, 0xAF, 0xFD, 0xE9, 0x07, 0x5E,
    0x3A, 0xE5, 0x47, 0x80, 0x1E, 0xC0, 0x80, 0x2A, 0x1C, 0x01, 0xAC, 0xDF, 0xB0, 0xC9, 0x1A, 0x1C,
    0x1C, 0xD4, 0x6B, 0xAF, 0x7A, 0xE8, 0x22, 0x06, 0xFE, 0x98, 0x01, 0xCD, 0x80, 0xC5, 0x32, 0x57,
    0x2E, 0x68, 0x22, 0x2B, 0x70, 0x36, 0xA9, 0xCB, 0xF0, 0x0D, 0x0E, 0x59, 0x06, 0xE5, 0x08, 0x81,
    0xE3, 0xA7, 0xAE, 0x68, 0x03, 0x24, 0xFF, 0x2E, 0x03, 0x60, 0x05, 0x62, 0x1B, 0xC0, 0xE9, 0x00,
    0x3E, 0x43, 0x20, 0xC6, 0xC0, 0xAD, 0xC5, 0xB3, 0x00, 0xEE, 0xDE, 0xF4, 0xB4, 0x7B, 0x85, 0x9F,
    0x01, 0xD0, 0x65, 0xAE, 0x4E, 0x42, 0xFD, 0x82, 0x86, 0x89, 0x3B, 0x67, 0x74, 0xBF, 0x39, 0x24,
    0xF1, 0x5C, 0x51, 0xF8, 0x93, 0x0C, 0xF4, 0x4A, 0xBE, 0x7F, 0xD2, 0x3B, 0x5C, 0xF1, 0x08, 0x69,
    0x7F, 0xE7, 0x70, 0x26, 0x01, 0x15, 0x83, 0x35, 0x83, 0x6F, 0xF9, 0xCC, 0x07, 0x5E, 0x5C, 0x3C,
    0x38, 0x48, 0x7A, 0x60, 0x80, 0x55, 0x71, 0x08, 0x60, 0x60, 0x40, 0x01, 0x83, 0x7A, 0xCD, 0x55,
    0x0F, 0x2D, 0x65, 0xC6, 0x87, 0x9D, 0x2B, 0x64, 0x15, 0xBE, 0x63, 0x02, 0x41, 0x03, 0x3C, 0x80,
    0x72, 0x9F, 0x23, 0x4E, 0x8C, 0x07, 0x70, 0xAA, 0x9F, 0xCE, 0xBE, 0x28, 0x53, 0x65, 0xAD, 0xCF,
    0x11, 0x8F, 0x3F, 0x6E, 0x01, 0xD4, 0x16, 0x3B, 0x30, 0xBF, 0xCE, 0x00, 0x66, 0x31, 0x70, 0x33,
    0x00, 0x5C, 0xF0, 0x6C, 0xB8, 0x45, 0xB9, 0x26, 0x80, 0xF5, 0xCF, 0x2C, 0x77, 0x67, 0x37, 0xAE,
    0x07, 0xB8, 0xDB, 0x61, 0x33, 0x2F, 0x4D, 0x5A, 0x20, 0x68, 0x8C, 0xD6, 0x0F, 0xBC, 0xC1, 0xC9,
    0x3A, 0x3F, 0x5D, 0xC4, 0x10, 0x0D, 0x1E, 0xC6, 0x57, 0x81, 0xB8, 0x04, 0xC2, 0xA1, 0x4F, 0x72,
    0x84, 0x30, 0xA2, 0x61, 0xBF, 0x6A, 0x2C, 0x80, 0x34, 0xAB, 0xC0, 0x4D, 0x19, 0x04, 0x03, 0x58,
    0xFF, 0xE9, 0x0F, 0xBC, 0xD8, 0xBD, 0x71, 0x13, 0xD9, 0x1C, 0x58, 0x41, 0x98, 0x67, 0x02, 0xA0,
    0xBB, 0xEF, 0xDE, 0xA0, 0xD7, 0xAF, 0xDF, 0x64, 0xC1, 0x59, 0xD8, 0xE3, 0x99, 0xFE, 0x1C, 0xB8,
    0x89, 0xCC, 0xB5, 0x76, 0x90, 0x1C, 0xEF, 0xD6, 0x23, 0x5D, 0x79, 0xC4, 0x05, 0x2F, 0x29, 0xD8,
    0x86, 0x44, 0x5F, 0x9D, 0x13, 0x85, 0xD0, 0xCF, 0xE3, 0xE7, 0xD0, 0xE7, 0xCA, 0x85, 0xFC, 0xB2,
    0x04, 0x14, 0xAB, 0xB0, 0x71, 0x94, 0x79, 0x74, 0x1E, 0x03, 0xFD, 0x00, 0xB0, 0x71, 0xC3, 0x26,
    0x4F, 0xEE, 0x4B, 0x39, 0xB6, 0xFF, 0x09, 0x18, 0xD4, 0xAF, 0x1D, 0x59, 0xD0, 0x47, 0xC0, 0x72,
    0xDF, 0x98, 0xE2, 0xF2, 0xB6, 0x9C, 0x40, 0x50, 0x85, 0xE9, 0xEF, 0x2C, 0x13, 0xF3, 0x8D, 0xCA,
    0xE0, 0xAA, 0x4C, 0x32, 0x46, 0xB4, 0x2B, 0x90, 0xFE, 0xE7, 0xFC, 0x67, 0xAE, 0x40, 0x87, 0x97,
    0x15, 0xBB, 0xC2, 0x4B, 0x31, 0x52, 0xA0, 0xC0, 0xF7, 0x39, 0xE1, 0x31, 0x85, 0x16, 0x4B, 0xB3,
    0xF9, 0x3C, 0xD5, 0x79, 0xB5, 0xA4, 0xE1, 0xE4, 0xCB, 0x5C, 0x06, 0x60, 0xEB, 0x06, 0x6C, 0xC0,
    0xA6, 0xBC, 0x5B, 0x00, 0xEB, 0xD7, 0xBB, 0xE6, 0x3F, 0xFA, 0x19, 0xE8, 0x31, 0xC1, 0x0C, 0x12,
    0x0D, 0x26, 0x47, 0xDD, 0x16, 0x40, 0x84, 0x09, 0xD2, 0xFC, 0xF5, 0x24, 0x1D, 0x1D, 0xD6, 0xF8,
    0x1C, 0xB3, 0x0E, 0x92, 0x03, 0x7F, 0x1C, 0x8F, 0x25, 0x84, 0x34, 0x7E, 0xDC, 0x1D, 0x40, 0x6A,
    0x90, 0x2F, 0xE3, 0x3F, 0x4E, 0x74, 0x07, 0x2E, 0x02, 0x9C, 0xAA, 0x42, 0x05, 0xB0, 0x00, 0xBC,
    0x8E, 0x5E, 0x47, 0x19, 0xF4, 0xBC, 0x18, 0x01, 0x82, 0x5A, 0xCC, 0x80, 0x24, 0x8D, 0xEF, 0x3E,
    0x71, 0xFE, 0xA4, 0xFD, 0x3F, 0x2C, 0xA4, 0x14, 0x99, 0x9C, 0x0A, 0x0B, 0x1E, 0x45, 0x6C, 0x06,
    0x0A, 0x59, 0x04, 0x3E, 0xA5, 0xF8, 0xBF, 0xC0, 0x69, 0x8C, 0x94, 0xD5, 0x7F, 0x0E, 0x9F, 0xDD,
    0xBD, 0x9A, 0x85, 0x00, 0xC8, 0xD4, 0x0C, 0x20, 0xD4, 0x5B, 0x4E, 0xA8, 0x99, 0xFE, 0x3F, 0x00,
    0x5E, 0xBF, 0x7E, 0x93, 0xF5, 0xEA, 0x91, 0x13, 0x76, 0x02, 0xB8, 0x04, 0x1C, 0x49, 0xFB, 0x95,
    0x99, 0x00, 0x41, 0xDD, 0x43, 0x2C, 0xF8, 0x88, 0x42, 0x4B, 0x82, 0x13, 0x17, 0x04, 0x71, 0xD2,
    0x2A, 0x41, 0x24, 0xD4, 0x05, 0x88, 0x2C, 0x0D, 0xF6, 0xD6, 0xED, 0x52, 0xA8, 0x1A, 0x90, 0xF7,
    0x1A, 0x90, 0xB8, 0x18, 0x88, 0xEA, 0x20, 0x01, 0x5F, 0xF4, 0x09, 0x70, 0x6A, 0x62, 0x28, 0x00,
    0xCF, 0x03, 0xB4, 0xEA, 0xAB, 0x9B, 0x17, 0x1F, 0x77, 0x64, 0x9F, 0x38, 0x9F, 0x16, 0xC0, 0x00,
    0x13, 0x06, 0x89, 0xF7, 0x1C, 0x39, 0xA1, 0x0F, 0x4E, 0x49, 0x2F, 0x90, 0xE7, 0xAE, 0xA4, 0x97,
    0x86, 0x12, 0x4A, 0x10, 0x54, 0xA7, 0x21, 0xC3, 0xBA, 0x32, 0x29, 0x06, 0x10, 0x5C, 0x50, 0xEB,
    0xBF, 0xCF, 0x81, 0xC7, 0x14, 0x4B, 0x4C, 0xE1, 0x88, 0x96, 0x0F, 0x69, 0x7F, 0x22, 0x30, 0x47,
    0x23, 0x0A, 0x14, 0x99, 0x06, 0x0C, 0xC6, 0x24, 0x6A, 0xAB, 0xBA, 0x14, 0x6C, 0x6B, 0xE0, 0x7B,
    0x5D, 0x00, 0x77, 0x02, 0x38, 0xCE, 0x1E, 0x01, 0xE5, 0x10, 0x1B, 0x9E, 0xF5, 0xA2, 0xFD, 0xFD,
    0x0C, 0xF4, 0xC0, 0xC9, 0xFE, 0x23, 0x2F, 0xF2, 0x8F, 0x6C, 0xF9, 0x50, 0x02, 0x41, 0x39, 0x01,
    0x49, 0x4F, 0xC1, 0x89, 0x2A, 0x14, 0x4E, 0xCD, 0xD2, 0x4B, 0xF2, 0xD7, 0x11, 0x23, 0x83, 0xA4,
    0xCF, 0x72, 0x99, 0xB9, 0x7F, 0x4E, 0x9D, 0x55, 0xA8, 0xE6, 0x9F, 0xF6, 0xE4, 0xC5, 0x3B, 0x97,
    0xF7, 0x33, 0x94, 0xE7, 0x18, 0x00, 0xBB, 0x31, 0x4A, 0xA2, 0x75, 0x60, 0x06, 0x03, 0x9A, 0x8A,
    0xB4, 0x72, 0x51, 0x50, 0x20, 0x22, 0xE0, 0xD0, 0x2C, 0x40, 0x92, 0xAE, 0xAD, 0x64, 0x21, 0x84,
    0x2D, 0x03, 0x8A, 0x45, 0xFD, 0xC3, 0x56, 0x41, 0x7C, 0x36, 0x21, 0xE8, 0xF7, 0x73, 0xC2, 0x6C,
    0x42, 0xED, 0xB1, 0x00, 0xD7, 0x74, 0x21, 0xD7, 0x8C, 0x39, 0x0E, 0xD0, 0x38, 0x6A, 0xB2, 0x29,
    0x5A, 0x8C, 0xEB, 0xD6, 0x6F, 0xB2, 0x5E, 0x39, 0xBA, 0x60, 0x07, 0x31, 0xFA, 0x01, 0xD6, 0x60,
    0x28, 0x12, 0xDF, 0x5F, 0xD0, 0x24, 0x87, 0x20, 0x5C, 0x12, 0x34, 0x12, 0x07, 0x48, 0xF4, 0xFD,
    0x83, 0x7E, 0x3F, 0x22, 0x25, 0xC4, 0x92, 0xE2, 0x00, 0xF0, 0x63, 0x01, 0x29, 0x71, 0x00, 0xF2,
    0xE2, 0x00, 0x95, 0x2B, 0x02, 0x55, 0x77, 0x5D, 0xB0, 0x41, 0x64, 0x01, 0xD8, 0xF6, 0x57, 0x9B,
    0xCF, 0x7B, 0x6F, 0x90, 0x11, 0xF2, 0xA7, 0x55, 0x07, 0x9C, 0x15, 0x4B, 0x2F, 0x1D, 0x3F, 0xA9,
    0x8F, 0x09, 0xCB, 0x82, 0xC1, 0x5A, 0x59, 0x00, 0x24, 0x68, 0xA6, 0x4B, 0x90, 0x68, 0xCC, 0x33,
    0x52, 0xF3, 0xF3, 0x83, 0x26, 0x7E, 0xDC, 0xAD, 0x48, 0xCA, 0xF4, 0x8B, 0x4F, 0xFD, 0x05, 0x4D,
    0xFE, 0xF8, 0xAF, 0x73, 0x9D, 0x53, 0x9E, 0x81, 0xEF, 0x33, 0x83, 0x99, 0x5F, 0x02, 0x80, 0x0D,
    0x81, 0x44, 0xA0, 0xFC, 0x11, 0xC0, 0x73, 0xB7, 0x12, 0x00, 0x8C, 0xCE, 0x9E, 0xD1, 0xFF, 0xD6,
    0x79, 0x27, 0xF5, 0x8C, 0xF7, 0x74, 0xE8, 0x3A, 0x33, 0x21, 0x04, 0x82, 0xAA, 0xE2, 0x02, 0x51,
    0xDF, 0x3C, 0x1A, 0x09, 0xE0, 0x84, 0xE7, 0x49, 0xFE, 0x7D, 0x90, 0x2A, 0x92, 0x32, 0xFC, 0xE2,
    0xE4, 0x11, 0x11, 0x78, 0xF6, 0x04, 0xB7, 0xCA, 0xC3, 0x37, 0x94, 0x23, 0xF1, 0x84, 0x21, 0x13,
    0x65, 0x43, 0x7E, 0x09, 0xC0, 0x60, 0xE4, 0xF4, 0xB9, 0xEB, 0xDE, 0xE9, 0x5B, 0x80, 0xB7, 0xCF,
    0x3F, 0x39, 0xD3, 0xA2, 0x4B, 0x81, 0xA0, 0x7E, 0xFD, 0x1F, 0x8E, 0x30, 0x33, 0xC7, 0xC7, 0x1D,
    0x47, 0x44, 0x37, 0x59, 0xFB, 0x97, 0x5F, 0xE4, 0x13, 0x27, 0x01, 0x8E, 0x51, 0x45, 0xAD, 0x29,
    0xEE, 0x21, 0x3A, 0x71, 0xE2, 0x67, 0xEC, 0x94, 0xCC, 0x63, 0x1B, 0xE0, 0x47, 0x01, 0x60, 0x59,
    0x20, 0x11, 0x28, 0x67, 0x04, 0xC0, 0x84, 0xBB, 0xC8, 0xEE, 0xB8, 0x7D, 0xD4, 0x1A, 0x9B, 0xDF,
    0xBB, 0x7A, 0xBC, 0xB7, 0x1B, 0x63, 0xF3, 0x7A, 0x28, 0x71, 0x81, 0x85, 0x8C, 0x5A, 0x41, 0x03,
    0xB5, 0x7E, 0x39, 0xED, 0xC2, 0x19, 0xFF, 0xA2, 0x82, 0xF6, 0x4F, 0x22, 0x01, 0x24, 0x91, 0x02,
    0xC7, 0xCF, 0x54, 0xB3, 0x15, 0xE3, 0xB2, 0x00, 0xB0, 0x87, 0x81, 0x67, 0x00, 0xB7, 0x46, 0x60,
    0x0E, 0x09, 0xA0, 0xF4, 0x8D, 0x31, 0x02, 0x80, 0x19, 0xC7, 0x46, 0xFA, 0x46, 0xE7, 0xF4, 0x2E,
    0x03, 0x80, 0x91, 0x79, 0x33, 0x69, 0x78, 0x76, 0x77, 0x74, 0x1F, 0x87, 0xC4, 0x8B, 0x95, 0x43,
    0x8E, 0x5A, 0xD3, 0x82, 0x93, 0x56, 0xDE, 0x21, 0xC1, 0x15, 0xE0, 0xD4, 0xD8, 0x41, 0xFA, 0x6A,
    0x3F, 0xA4, 0x15, 0xEE, 0xAA, 0xE0, 0x02, 0x84, 0x4D, 0xF8, 0xEA, 0xFE, 0x05, 0x7E, 0x47, 0x9B,
    0xD7, 0x86, 0xBE, 0xFE, 0xE0, 0x92, 0x11, 0xA7, 0x2A, 0x10, 0xE5, 0x93, 0x00, 0xB8, 0xC7, 0x49,
    0x5B, 0x1A, 0xEF, 0xE9, 0xEA, 0xB7, 0x3B, 0x4A, 0x3D, 0x4C, 0xD0, 0xAC, 0x88, 0xDE, 0x59, 0x7A,
    0x4A, 0xE2, 0xCD, 0x11, 0x08, 0x5A, 0x1B, 0x20, 0x4C, 0x7F, 0x2D, 0x7D, 0x8D, 0x1F, 0x47, 0x48,
    0x80, 0x53, 0xE3, 0x05, 0x9C, 0x12, 0x8E, 0xAC, 0xAD, 0xCD, 0x7E, 0xA1, 0x50, 0xE3, 0xDA, 0x6C,
    0x03, 0x80, 0xED, 0x57, 0x7C, 0x20, 0x24, 0xF3, 0xB9, 0xCA, 0x03, 0x20, 0x5B, 0x1B, 0x47, 0x80,
    0xD6, 0xF9, 0x3E, 0x01, 0xF0, 0xF6, 0xC2, 0x05, 0x38, 0xED, 0xD1, 0x57, 0x40, 0xEC, 0xCF, 0x09,
    0xB0, 0x04, 0x04, 0x04, 0x8D, 0x1A, 0x77, 0x81, 0xC1, 0x46, 0x11, 0xBF, 0x9F, 0x42, 0x33, 0xF9,
    0x14, 0xCA, 0x07, 0x08, 0xAE, 0xEE, 0xA3, 0x50, 0x7E, 0x7F, 0x70, 0x7E, 0x3F, 0xBA, 0x12, 0x30,
    0xBC, 0x9A, 0x30, 0x48, 0x12, 0xDE, 0x4A, 0x40, 0x77, 0x05, 0x7F, 0xE0, 0xF7, 0x6A, 0xBC, 0x2E,
    0x86, 0x53, 0x3B, 0x53, 0x83, 0x78, 0x07, 0x00, 0x2C, 0x58, 0x70, 0x88, 0xF3, 0x4A, 0x00, 0x34,
    0xF5, 0x47, 0x3D, 0x36, 0x06, 0xB6, 0x94, 0x40, 0xB4, 0xDA, 0x74, 0x99, 0x67, 0xAB, 0xEC, 0xBF,
    0xE8, 0x4C, 0x9C, 0xFC, 0xAB, 0x57, 0x13, 0xEF, 0x9C, 0x4C, 0x11, 0x08, 0xEA, 0x51, 0xE9, 0xA1,
    0xC5, 0x3C, 0xC4, 0x89, 0x4B, 0x64, 0x82, 0xC9, 0x3A, 0x14, 0x49, 0xDE, 0xA1, 0x50, 0x3A, 0x70,
    0x74, 0xA9, 0x30, 0x05, 0x08, 0x81, 0x63, 0x84, 0x12, 0x25, 0x86, 0xE0, 0xA0, 0x26, 0xE6, 0x7A,
    0x84, 0xDF, 0x0D, 0x69, 0x12, 0x08, 0xAF, 0x00, 0xBC, 0x0B, 0x00, 0xEE, 0xBA, 0xFB, 0x9A, 0xD0,
    0xE6, 0xA1, 0xB9, 0x71, 0x01, 0xAC, 0xEF, 0x1E, 0x27, 0x00, 0x28, 0x9D, 0x71, 0xC9, 0x22, 0x06,
    0x96, 0xB1, 0xBF, 0x36, 0x0B, 0x00, 0x70, 0xE0, 0xDC, 0x53, 0x60, 0x5B, 0xAA, 0x6C, 0x85, 0x16,
    0x39, 0xE4, 0xC8, 0x74, 0x90, 0x57, 0x33, 0x2F, 0x99, 0x13, 0xA8, 0x92, 0x69, 0x1F, 0x8F, 0xB9,
    0x03, 0xF1, 0xB9, 0xFD, 0x54, 0x17, 0x80, 0xA2, 0x8B, 0x81, 0xE3, 0x21, 0xC3, 0x40, 0x5D, 0xBF,
    0x9A, 0xE2, 0x1A, 0xDE, 0x44, 0x86, 0x73, 0x8E, 0xA1, 0x6F, 0x3D, 0xB8, 0x7C, 0xD8, 0xA9, 0x07,
    0x48, 0xF9, 0xB4, 0x00, 0xEC, 0xD7, 0x77, 0x2A, 0x00, 0x1A, 0x44, 0xFD, 0x00, 0x3B, 0xF9, 0xFF,
    0x4C, 0xDE, 0x02, 0x20, 0x02, 0xF0, 0xF2, 0x07, 0x57, 0xE0, 0x9C, 0x7F, 0x7A, 0xA2, 0x6C, 0xC1,
    0x66, 0xB1, 0x06, 0x04, 0xD9, 0xD5, 0x24, 0x81, 0x39, 0x65, 0x6B, 0x76, 0xF2, 0xCB, 0x4F, 0x85,
    0x35, 0xB7, 0x6B, 0x9B, 0x46, 0x52, 0x7D, 0x39, 0xBA, 0xBC, 0x87, 0x42, 0x7F, 0x13, 0xCE, 0x10,
    0x71, 0x19, 0x10, 0x2A, 0x06, 0xE2, 0x2D, 0x09, 0xAE, 0x72, 0x40, 0x27, 0xB9, 0x0C, 0x04, 0x6C,
    0x07, 0x80, 0x47, 0xB7, 0x3C, 0xEC, 0xC8, 0x58, 0x1E, 0x09, 0xA0, 0x74, 0xE6, 0x6A, 0x9E, 0x72,
    0x9A, 0x7B, 0xB9, 0xE9, 0x24, 0xED, 0x5B, 0x28, 0xCE, 0x65, 0x1D, 0xEF, 0xE9, 0xC2, 0xDB, 0x4B,
    0x4F, 0xC1, 0xFC, 0x5D, 0xFB, 0x52, 0xED, 0x39, 0x09, 0x0B, 0x08, 0xB2, 0x0B, 0x4B, 0xD2, 0x4A,
    0x7E, 0xC4, 0x04, 0x1D, 0x11, 0x3F, 0x3F, 0x1E, 0x07, 0x60, 0x8F, 0x4C, 0x92, 0x84, 0x3F, 0x29,
    0xF7, 0x9F, 0xCD, 0xE6, 0xBE, 0xCC, 0xF1, 0xC4, 0xA2, 0xD4, 0x18, 0x45, 0xC5, 0xEB, 0xA1, 0xE8,
    0x67, 0x2C, 0x72, 0xB6, 0xCE, 0xDB, 0x01, 0x00, 0x73, 0x22, 0xFE, 0x7F, 0x8E, 0x14, 0xA6, 0x59,
    0x9B, 0x7C, 0xC7, 0x71, 0x0B, 0xCC, 0x3B, 0x01, 0xBE, 0x04, 0x80, 0x06, 0xFB, 0x25, 0x8C, 0x83,
    0xEC, 0x79, 0xFA, 0x13, 0xAF, 0x62, 0xEE, 0x6F, 0xF6, 0xC5, 0xBA, 0x44, 0xB4, 0xBF, 0xA0, 0xA6,
    0x00, 0x20, 0x07, 0x57, 0x02, 0x44, 0x57, 0x04, 0x50, 0x62, 0xFE, 0x7F, 0xF0, 0x2F, 0x05, 0xD7,
    0xFC, 0xB3, 0xBF, 0xF6, 0x3F, 0xFA, 0x37, 0xB6, 0x26, 0xC0, 0x1C, 0xEE, 0xFE, 0x81, 0x84, 0xF8,
    0xD6, 0xE0, 0x75, 0x94, 0x04, 0x71, 0x17, 0xD0, 0xED, 0x06, 0xB0, 0xF2, 0xB6, 0x07, 0x97, 0x0F,
    0x07, 0xC3, 0x9C, 0xB9, 0x8A, 0x01, 0x58, 0x77, 0x4C, 0xB8, 0xD7, 0xD9, 0x07, 0x60, 0x89, 0x5F,
    0x9B, 0x85, 0x12, 0x6F, 0xD9, 0x1B, 0x2B, 0x17, 0xE2, 0x9D, 0x25, 0xA7, 0x94, 0x8D, 0x05, 0x08,
    0x04, 0x59, 0xE3, 0x81, 0x4C, 0x61, 0x1F, 0xBE, 0x5C, 0x8E, 0x40, 0xD2, 0xDF, 0xB0, 0xCF, 0x1F,
    0x8F, 0x01, 0x04, 0x3D, 0xFB, 0x78, 0x26, 0xA0, 0x29, 0x15, 0x96, 0x70, 0x20, 0xE5, 0xF5, 0xF4,
    0x23, 0x10, 0xDF, 0x20, 0x66, 0xF3, 0xDA, 0x63, 0xB7, 0x3D, 0xB8, 0x7C, 0x78, 0x00, 0x71, 0xFF,
    0x3F, 0x37, 0x04, 0x40, 0xBE, 0x8D, 0xD4, 0x0F, 0xA0, 0xD7, 0xF8, 0x29, 0x54, 0x8E, 0xB5, 0xDF,
    0x5C, 0xB9, 0x10, 0x47, 0x96, 0x9C, 0x5A, 0xFE, 0xC6, 0xCA, 0xF8, 0x16, 0x64, 0xA6, 0x81, 0xEA,
    0x3E, 0x99, 0x4C, 0x02, 0x70, 0x84, 0x36, 0xF1, 0x33, 0x1C, 0x21, 0x99, 0xEA, 0x52, 0x89, 0xAB,
    0x5D, 0xFC, 0x13, 0x20, 0x9D, 0xAD, 0x00, 0xB0, 0x6B, 0xBD, 0x4E, 0x94, 0x27, 0x95, 0xB3, 0xFE,
    0x5F, 0x67, 0xCC, 0x1F, 0x87, 0x00, 0x23, 0xE6, 0x50, 0x14, 0x6F, 0xAC, 0x5C, 0x88, 0x03, 0xEB,
    0x96, 0x94, 0x2D, 0x6C, 0x26, 0x45, 0x43, 0x04, 0xD9, 0x86, 0x60, 0x5A, 0x9E, 0x5E, 0xBC, 0xDC,
    0x27, 0x27, 0x88, 0x74, 0x48, 0xDF, 0x53, 0x5C, 0xFF, 0xA7, 0x15, 0x0F, 0x49, 0xDF, 0x16, 0x2C,
    0x7B, 0xCE, 0x5F, 0xAC, 0x14, 0x39, 0x81, 0xD9, 0x59, 0xC5, 0x6C, 0x33, 0x61, 0xA7, 0x73, 0xB6,
    0x1F, 0x97, 0x8D, 0x2F, 0xB4, 0xDD, 0xFF, 0xC7, 0xC0, 0x96, 0x52, 0xC7, 0x59, 0x97, 0x3E, 0x02,
    0xE6, 0x7E, 0x00, 0x36, 0x38, 0xB8, 0x9B, 0x29, 0x97, 0x6D, 0x30, 0x31, 0x70, 0xF2, 0x93, 0xAF,
    0x60, 0xDE, 0x73, 0xFB, 0x7C, 0x23, 0x87, 0xD2, 0x09, 0x9E, 0xEA, 0xD6, 0x03, 0x82, 0x69, 0x17,
    0x07, 0x30, 0x43, 0xD1, 0x8D, 0x01, 0xA8, 0x84, 0x18, 0x00, 0x65, 0x89, 0x01, 0x44, 0xFF, 0x72,
    0x52, 0x2C, 0x20, 0x1C, 0x07, 0x08, 0xD7, 0x01, 0xE4, 0x1A, 0x63, 0x00, 0xC1, 0xA4, 0x18, 0x72,
    0x03, 0xE8, 0xBB, 0x41, 0xB8, 0xF0, 0x8E, 0x07, 0x56, 0x8C, 0x24, 0xF9, 0xFF, 0xB9, 0xB0, 0x00,
    0x4A, 0xC6, 0xFF, 0xEF, 0x38, 0xEB, 0xD2, 0x45, 0x60, 0xA7, 0xFE, 0x5F, 0xBC, 0x5D, 0x69, 0xC5,
    0x11, 0x4C, 0x97, 0x11, 0x61, 0xDF, 0xCA, 0x3E, 0xBC, 0x70, 0xED, 0xA5, 0x38, 0x7C, 0xEE, 0x49,
    0x01, 0x9F, 0x2E, 0xF4, 0xB1, 0xB2, 0x82, 0xCE, 0xF1, 0xD3, 0xCA, 0x31, 0xDD, 0x8E, 0x2A, 0x88,
    0xBF, 0xDC, 0xB6, 0x61, 0x9C, 0xE1, 0x7B, 0xB1, 0xB5, 0x2B, 0x81, 0x36, 0x24, 0xAF, 0x35, 0x48,
    0xDF, 0x45, 0xB0, 0x86, 0xDC, 0x17, 0x36, 0xB1, 0x8D, 0xA1, 0x3B, 0x1E, 0x58, 0x31, 0x92, 0x34,
    0xFF, 0xEF, 0xC9, 0x5F, 0xDB, 0xD9, 0x57, 0x79, 0x11, 0xBF, 0x7E, 0x10, 0xF7, 0x9A, 0x52, 0x66,
    0xAA, 0x16, 0x63, 0x65, 0xAA, 0x64, 0x61, 0xEF, 0xC5, 0xE7, 0x60, 0xEF, 0xC5, 0x67, 0xE3, 0x84,
    0xD7, 0x0F, 0xA1, 0x7B, 0xFF, 0x51, 0xCC, 0x7C, 0xF9, 0x00, 0x48, 0xB3, 0x1B, 0x6B, 0xF0, 0x7A,
    0x2F, 0x38, 0x8D, 0x23, 0xD3, 0x07, 0xEF, 0x36, 0x55, 0x9F, 0x22, 0x55, 0x91, 0x2C, 0xC0, 0xC4,
    0x8D, 0x42, 0x12, 0x04, 0x31, 0x98, 0x0E, 0x1C, 0x7D, 0x87, 0xC1, 0x20, 0x0A, 0x4C, 0x1F, 0x52,
    0xE4, 0x9C, 0xD1, 0xB1, 0x58, 0x45, 0x73, 0x63, 0x2D, 0x71, 0x07, 0x38, 0x79, 0xAD, 0xDD, 0x0E,
    0x00, 0x3B, 0x1E, 0xDE, 0x1A, 0x9B, 0xFF, 0xCF, 0x0D, 0x01, 0x04, 0xFD, 0x7F, 0xF3, 0x57, 0xD7,
    0x6F, 0x99, 0x10, 0x0E, 0x9D, 0x71, 0x02, 0x70, 0xC6, 0x09, 0xA0, 0x4B, 0xFA, 0xA0, 0xB4, 0x46,
    0xC7, 0xD8, 0x24, 0x4A, 0xE3, 0x53, 0x20, 0xAD, 0x41, 0xDA, 0x49, 0xB3, 0x74, 0x0E, 0x00, 0xCC,
    0x5E, 0xD2, 0x87, 0x70, 0xC1, 0xBB, 0x8D, 0x14, 0xC8, 0x73, 0x44, 0x41, 0x8E, 0x74, 0x3A, 0x93,
    0xCF, 0xE4, 0x4D, 0x46, 0x51, 0x80, 0x1F, 0x08, 0x04, 0x13, 0xA0, 0x07, 0xB1, 0x3B, 0x8D, 0x17,
    0x51, 0xF4, 0x9C, 0xA4, 0xFC, 0x29, 0x66, 0x0C, 0x10, 0x53, 0xCC, 0xD4, 0xA7, 0xBA, 0x44, 0x08,
    0xAE, 0xEE, 0xB7, 0x00, 0xD8, 0xC4, 0xBC, 0x03, 0x0F, 0x00, 0x6B, 0xDE, 0xF7, 0x5E, 0xFD, 0xF3,
    0x07, 0x2B, 0x73, 0x62, 0xDB, 0xD0, 0xF1, 0xBD, 0x31, 0x8B, 0x98, 0x77, 0x82, 0xDD, 0xF9, 0x7F,
    0xA8, 0x72, 0xE5, 0xBF, 0x6B, 0x66, 0xFD, 0xFA, 0x3E, 0x24, 0x98, 0xE6, 0x61, 0xC0, 0x6A, 0x46,
    0x04, 0xD7, 0xF8, 0x5E, 0xE3, 0x07, 0x2F, 0x47, 0x08, 0xC4, 0x49, 0xA0, 0x23, 0xC6, 0xEE, 0x73,
    0x5F, 0x1F, 0x5E, 0xF9, 0xD4, 0xE0, 0x29, 0xC3, 0x60, 0xA6, 0xC0, 0xB2, 0x9A, 0xFC, 0x58, 0x00,
    0xA5, 0xEF, 0x8D, 0xAB, 0xA9, 0x3F, 0xEC, 0xD2, 0x04, 0x2C, 0x02, 0x3C, 0xFF, 0x9F, 0x1A, 0xD2,
    0x85, 0x54, 0xFB, 0xCD, 0x17, 0x08, 0xA2, 0xE6, 0x7F, 0x51, 0x3C, 0x9B, 0x40, 0x58, 0x61, 0xE8,
    0xA9, 0xC1, 0x53, 0x86, 0x4B, 0x7F, 0x39, 0xA1, 0xA6, 0x88, 0x74, 0xDA, 0x77, 0xDB, 0x1A, 0x04,
    0xF4, 0xE6, 0xFF, 0xC1, 0xEF, 0x01, 0xD0, 0x03, 0x32, 0xF3, 0xFF, 0x94, 0x1C, 0xBC, 0xAB, 0xD8,
    0x0B, 0x54, 0xE5, 0x77, 0x04, 0x82, 0x0A, 0x24, 0xC0, 0x4D, 0xFC, 0x7C, 0xF3, 0xE8, 0x80, 0xC0,
    0x44, 0xDB, 0x01, 0xC0, 0x9A, 0x35, 0x55, 0x56, 0x1A, 0x4A, 0x39, 0xE9, 0xE8, 0x75, 0xE4, 0x44,
    0x41, 0x62, 0xFE, 0x7F, 0xA3, 0x83, 0x74, 0xC2, 0x0D, 0x82, 0xE6, 0x3A, 0x0F, 0xAD, 0x1E, 0xA9,
    0xA1, 0xF0, 0x21, 0xC3, 0xD9, 0x3E, 0xCF, 0x86, 0xC9, 0xFF, 0xB7, 0x8F, 0x95, 0x38, 0xD7, 0xF2,
    0xD0, 0x71, 0xE7, 0x98, 0x05, 0xF0, 0x0E, 0x30, 0xF7, 0x13, 0x43, 0x33, 0xA0, 0x42, 0xB5, 0xFF,
    0x5B, 0x4A, 0xA9, 0x42, 0x0F, 0x22, 0xC2, 0x95, 0xC6, 0x04, 0xE7, 0x6A, 0x1C, 0x46, 0xB6, 0x34,
    0xF1, 0xF2, 0xFF, 0x69, 0x92, 0x57, 0x8E, 0x7D, 0x72, 0x66, 0x59, 0xFF, 0xBF, 0xAD, 0x16, 0x40,
    0xE9, 0x8E, 0x09, 0x35, 0xF5, 0xEF, 0x3A, 0x35, 0x80, 0x3E, 0x77, 0xFE, 0x9F, 0xFD, 0x92, 0x28,
    0x22, 0x93, 0x82, 0x9C, 0x12, 0x7F, 0xBE, 0x06, 0x24, 0x9B, 0x99, 0x09, 0x33, 0x8D, 0xC5, 0xEC,
    0x2C, 0x61, 0x1C, 0x1A, 0xFF, 0x64, 0xEF, 0x70, 0xC7, 0xB7, 0xC6, 0xD4, 0x64, 0x19, 0xFF, 0xBF,
    0xBD, 0x2E, 0x80, 0xE5, 0x4D, 0xB8, 0x9A, 0xFC, 0x7F, 0xD2, 0xEE, 0x04, 0x4C, 0x61, 0xA2, 0x2F,
    0x02, 0x31, 0xEB, 0xDB, 0x6D, 0x63, 0x52, 0xE4, 0x89, 0xF3, 0x7C, 0x1B, 0x00, 0xA0, 0xAB, 0xF2,
    0xEE, 0xDF, 0xA5, 0xF6, 0xF7, 0x30, 0xAF, 0xF3, 0xB9, 0x2C, 0xF2, 0x96, 0x68, 0x7F, 0x81, 0x10,
    0x4B, 0x5C, 0xE6, 0x13, 0x4B, 0x9A, 0x85, 0xFC, 0xFF, 0x9D, 0x59, 0x05, 0xA8, 0xAD, 0x22, 0x56,
    0xBA, 0x7D, 0xBC, 0x44, 0x25, 0xFD, 0x08, 0xDC, 0xFD, 0xFF, 0x4C, 0x00, 0x50, 0xB6, 0xFF, 0x13,
    0x08, 0xAA, 0x13, 0x5A, 0x72, 0x13, 0xE8, 0x18, 0xBB, 0x41, 0x74, 0xE1, 0xC4, 0x2D, 0xDD, 0xA9,
    0xF9, 0xFF, 0x41, 0xB4, 0x65, 0x1A, 0xD0, 0xFA, 0xCE, 0x84, 0x93, 0x6B, 0x65, 0xF1, 0x22, 0x30,
    0x96, 0x89, 0xBE, 0x17, 0x08, 0xEA, 0xB6, 0x2C, 0xDC, 0x8C, 0xA0, 0xA1, 0x89, 0x5B, 0xBA, 0x47,
    0x4A, 0xDF, 0x19, 0x53, 0x95, 0x84, 0xBF, 0x6D, 0x2E, 0x80, 0xBD, 0x77, 0x87, 0xC9, 0x4D, 0xE6,
    0x7E, 0x00, 0x3D, 0xCE, 0x63, 0x52, 0xDE, 0x35, 0x50, 0xAE, 0x0C, 0x15, 0x81, 0x20, 0x7F, 0x4E,
    0x44, 0xBA, 0x68, 0x6F, 0x07, 0x80, 0xA9, 0xBD, 0x8F, 0xA6, 0xE6, 0xFF, 0xB7, 0xDD, 0x02, 0xE8,
    0x58, 0x74, 0xA9, 0xCB, 0x56, 0xEB, 0x8C, 0x6C, 0xEB, 0x64, 0x43, 0x47, 0xB2, 0x7A, 0x04, 0x82,
    0x44, 0xB9, 0x30, 0xEB, 0x16, 0xBC, 0x87, 0x14, 0x9E, 0xFF, 0x57, 0xF3, 0xD6, 0xE8, 0xAC, 0x67,
    0x6B, 0x35, 0x83, 0x11, 0x40, 0xDC, 0x71, 0xE7, 0x98, 0x45, 0xE0, 0x9D, 0x00, 0xBC, 0xFC, 0x7F,
    0x71, 0xFD, 0x05, 0x82, 0x6A, 0x63, 0x01, 0xEC, 0x2A, 0x50, 0x67, 0xFD, 0x3F, 0x63, 0xE5, 0xC4,
    0x2D, 0x3D, 0x15, 0xE7, 0xFF, 0xDB, 0x66, 0x01, 0x94, 0xEE, 0x9C, 0x74, 0x17, 0xF7, 0x9B, 0xFA,
    0x7F, 0xE6, 0x59, 0x80, 0xD4, 0x04, 0x02, 0x41, 0x45, 0x1B, 0x00, 0x01, 0x7F, 0xD9, 0x15, 0xF4,
    0xA1, 0x89, 0x5B, 0x7A, 0x86, 0x4B, 0xDF, 0x1C, 0x53, 0x59, 0x84, 0xBF, 0x2D, 0x31, 0x00, 0x52,
    0x1C, 0x58, 0xFF, 0x8F, 0xF8, 0xFA, 0x7F, 0x21, 0x01, 0x81, 0xA0, 0x16, 0x53, 0x00, 0x60, 0xC7,
    0xFF, 0x57, 0x3D, 0x3A, 0xB3, 0x08, 0xB5, 0x3E, 0x06, 0x10, 0x5F, 0xFF, 0x2F, 0x96, 0xBF, 0x40,
    0x50, 0xBB, 0x40, 0xB1, 0x91, 0x63, 0x1B, 0xE4, 0xF8, 0xFF, 0x13, 0x37, 0x77, 0x67, 0x96, 0xA9,
    0x96, 0x5B, 0x00, 0x93, 0x9F, 0xE8, 0xB2, 0x3B, 0xBE, 0x3F, 0x66, 0x81, 0x79, 0xB5, 0x67, 0xFC,
    0x33, 0xB7, 0x3F, 0x34, 0x21, 0x10, 0xE4, 0x5B, 0xD0, 0xCB, 0xBD, 0xA1, 0x00, 0xBC, 0x02, 0xE0,
    0x59, 0x23, 0x3E, 0xF9, 0x24, 0x00, 0xEB, 0xF6, 0x49, 0x65, 0xFF, 0xFB, 0x0E, 0x27, 0xFF, 0x1F,
    0x58, 0x6A, 0x66, 0x2F, 0xA9, 0x8A, 0x8B, 0x15, 0x08, 0x04, 0xC9, 0xC2, 0xF2, 0xD8, 0xC4, 0xCD,
    0x3D, 0xC3, 0x60, 0x56, 0xA8, 0x90, 0xFF, 0xDF, 0x36, 0x17, 0x40, 0x75, 0x38, 0xBE, 0x09, 0x39,
    0x95, 0x7F, 0x2B, 0xD6, 0xFF, 0x17, 0x08, 0x04, 0x99, 0xB1, 0x0D, 0x00, 0x3A, 0xBF, 0x7F, 0xBC,
    0x2A, 0x79, 0x6A, 0x57, 0x41, 0x10, 0xF1, 0xFF, 0x05, 0x82, 0xC6, 0x68, 0xFF, 0x50, 0xFE, 0xFF,
    0xC4, 0xC7, 0xBB, 0xAB, 0x92, 0xA9, 0x16, 0xBA, 0x00, 0x4C, 0x93, 0x9F, 0x20, 0xBB, 0xF4, 0xDD,
    0x89, 0x12, 0x60, 0xAF, 0x36, 0xCD, 0x17, 0xED, 0x2F, 0x10, 0xD4, 0x47, 0x00, 0x04, 0x60, 0x0F,
    0x80, 0x67, 0x6A, 0x51, 0xAA, 0x2D, 0xB3, 0x00, 0xAC, 0x6F, 0x3B, 0xA5, 0x89, 0x54, 0xA7, 0x5E,
    0x08, 0x98, 0xFC, 0x7F, 0x12, 0x02, 0x10, 0x08, 0x1A, 0xE0, 0xFF, 0x0F, 0x4D, 0xDC, 0xDC, 0x33,
    0x52, 0xFA, 0xD6, 0x78, 0xE6, 0xF9, 0xFF, 0x96, 0x13, 0x80, 0xBD, 0xEF, 0x11, 0xF7, 0xB7, 0x9C,
    0xFA, 0x7F, 0x4E, 0xF6, 0x9F, 0x10, 0x80, 0x40, 0x50, 0x3F, 0x9C, 0xFC, 0xFF, 0xFD, 0x3B, 0xAB,
    0x96, 0xE7, 0x96, 0x11, 0x40, 0xC7, 0xD9, 0xAB, 0x5D, 0x66, 0xBA, 0xDC, 0xFC, 0xD5, 0x72, 0xDF,
    0x04, 0x82, 0x1A, 0x41, 0xF1, 0xFA, 0x7F, 0x6A, 0xEE, 0x5A, 0x5D, 0xFD, 0x69, 0x5A, 0xE4, 0xFF,
    0x03, 0xC4, 0x9D, 0xDF, 0x1F, 0xB3, 0x00, 0xDE, 0x09, 0x76, 0xF3, 0xFF, 0x59, 0xC9, 0x9D, 0x14,
    0x08, 0x6A, 0x92, 0x5A, 0x7F, 0xFD, 0x3F, 0x68, 0xE5, 0xC4, 0xCD, 0xDD, 0x99, 0xF3, 0xFF, 0x5B,
    0x6E, 0x01, 0x74, 0xB8, 0xF9, 0xFF, 0x4E, 0xFD, 0xBF, 0x25, 0x3E, 0x29, 0x08, 0x04, 0x82, 0x1A,
    0x55, 0xB6, 0x53, 0x3D, 0x93, 0x30, 0x34, 0x71, 0x73, 0xF7, 0x70, 0xE9, 0x9B, 0xD5, 0xFB, 0xFF,
    0x40, 0xAB, 0x66, 0x01, 0x94, 0xB7, 0x5D, 0x67, 0x72, 0xFE, 0xFF, 0xB4, 0xBD, 0x47, 0x82, 0x76,
    0x81, 0xDF, 0x3D, 0x5C, 0xB0, 0x0D, 0x00, 0xAC, 0x5E, 0x9B, 0xA6, 0x6A, 0x38, 0x47, 0xA9, 0xC5,
    0xB7, 0xC3, 0xF8, 0xFF, 0xEC, 0xEF, 0x67, 0xC4, 0x22, 0xF8, 0x82, 0xFA, 0xFB, 0x3B, 0x2D, 0x99,
    0x7C, 0x1A, 0x13, 0x41, 0x68, 0xFE, 0x7F, 0xBC, 0xE7, 0x27, 0xF9, 0x1E, 0xB3, 0x9D, 0x7F, 0x37,
    0x66, 0x81, 0x79, 0x07, 0x81, 0xFB, 0x39, 0x68, 0x01, 0x08, 0x01, 0xB4, 0x51, 0x47, 0xD2, 0xB4,
    0xEB, 0x53, 0x9E, 0xCE, 0x16, 0x81, 0xDF, 0x19, 0xAE, 0xFC, 0xBC, 0x44, 0xC0, 0xAA, 0xF1, 0x4F,
    0xF4, 0x0C, 0x67, 0xA9, 0xFF, 0xD7, 0x96, 0x18, 0x40, 0xC7, 0xDF, 0x9A, 0xFA, 0x7F, 0xE0, 0x3E,
    0x32, 0xFB, 0xFF, 0x51, 0x70, 0xFE, 0x9F, 0xA6, 0xA7, 0xF0, 0x53, 0xEE, 0x0E, 0x8E, 0x1C, 0x69,
    0xAF, 0x35, 0xF3, 0x37, 0xB9, 0xEA, 0x7E, 0xAA, 0xD4, 0xE7, 0xD1, 0xCF, 0x51, 0x85, 0xD7, 0xA7,
    0xC9, 0x00, 0xF3, 0xF2, 0xFF, 0xC7, 0x3F, 0xD1, 0x33, 0x6C, 0x7D, 0x73, 0x42, 0xD5, 0x22, 0xFC,
    0x2D, 0x71, 0x01, 0x48, 0x05, 0xEA, 0xFF, 0x13, 0x7A, 0xC1, 0x4E, 0xFD, 0xFF, 0x90, 0xF5, 0x5F,
    0x40, 0x57, 0x80, 0x12, 0x74, 0xE8, 0x69, 0x2F, 0x1E, 0x40, 0xD7, 0xA1, 0x11, 0xC0, 0xD6, 0x20,
    0xCD, 0x8E, 0xA7, 0xC3, 0xE6, 0x7E, 0x71, 0x35, 0xBA, 0xA8, 0x9A, 0xA1, 0xDA, 0xE8, 0xF3, 0x35,
    0x6F, 0xF4, 0x92, 0xB7, 0xDD, 0xB6, 0xBF, 0x61, 0x36, 0x01, 0x50, 0xE6, 0x91, 0x02, 0x41, 0x31,
    0xC1, 0x32, 0x8F, 0x9D, 0xBF, 0x0A, 0x8A, 0xCC, 0x7B, 0xDE, 0xEB, 0xF0, 0x5F, 0x73, 0xB7, 0xE8,
    0x26, 0xB7, 0xCE, 0x0C, 0x81, 0x2D, 0xC2, 0xF1, 0x59, 0x5D, 0x78, 0xF8, 0x82, 0x19, 0xB0, 0xD5,
    0x34, 0xD0, 0xFE, 0x94, 0xFA, 0xC4, 0xF1, 0xFF, 0x67, 0xDA, 0x64, 0xD7, 0x78, 0xEA, 0x16, 0xA6,
    0x02, 0xD3, 0x3A, 0x5F, 0x1A, 0x8C, 0xB5, 0xC2, 0xC5, 0xB4, 0x9F, 0xA3, 0xFB, 0xBF, 0x9F, 0xB1,
    0x6B, 0x2F, 0x4E, 0x78, 0xE2, 0x75, 0x58, 0x53, 0x76, 0x73, 0x84, 0x8F, 0x72, 0x62, 0xCB, 0x52,
    0x9D, 0x9C, 0xC4, 0x1E, 0x15, 0x38, 0x82, 0xCF, 0xCA, 0x08, 0xBE, 0x82, 0x65, 0x0E, 0xE7, 0x31,
    0x79, 0x7F, 0x2D, 0x28, 0x58, 0x86, 0x14, 0x2C, 0x28, 0x94, 0xE0, 0x3E, 0xF6, 0xC9, 0xC0, 0x72,
    0x49, 0xC1, 0x23, 0x13, 0x80, 0x30, 0x8C, 0xC5, 0xCF, 0x75, 0xE0, 0xA5, 0xF3, 0x66, 0xE3, 0xA1,
    0x15, 0x33, 0x60, 0x53, 0x44, 0xD7, 0x50, 0x41, 0x59, 0x80, 0xE2, 0xF9, 0xFF, 0x53, 0x87, 0x3A,
    0xB8, 0xD9, 0xB7, 0xB4, 0x56, 0x3F, 0x93, 0x00, 0xE2, 0xAE, 0xBF, 0x1F, 0xF7, 0xF6, 0xFF, 0x83,
    0xA9, 0xFF, 0xE7, 0x8D, 0x93, 0x42, 0xD1, 0x73, 0xC0, 0x84, 0x35, 0xED, 0x5E, 0xB4, 0x79, 0x17,
    0xE6, 0xBF, 0x79, 0xB4, 0xF1, 0xFE, 0x75, 0x3D, 0x1B, 0xD4, 0x57, 0x7B, 0x4E, 0x6E, 0xD2, 0x08,
    0xE1, 0x34, 0xF2, 0xF4, 0x35, 0x3E, 0x31, 0x05, 0x04, 0x3F, 0x85, 0x00, 0x40, 0xB0, 0x58, 0x79,
    0x82, 0x1F, 0x3E, 0x82, 0x04, 0x40, 0x8E, 0x35, 0x10, 0xB0, 0x33, 0x00, 0xE0, 0x9D, 0x79, 0x1D,
    0xF8, 0xC9, 0x95, 0x0B, 0x70, 0xB0, 0xC7, 0x67, 0x01, 0x2E, 0x62, 0xF4, 0x86, 0x42, 0xFE, 0xFF,
    0x6E, 0x00, 0x17, 0x4E, 0x7C, 0xBC, 0x7B, 0xA4, 0x96, 0xF9, 0xFF, 0x96, 0xC4, 0x00, 0x3A, 0xEE,
    0x9C, 0x0A, 0xCE, 0xFF, 0x2F, 0x35, 0x57, 0x40, 0x08, 0xB0, 0x71, 0xA1, 0x34, 0x7F, 0xA0, 0xB1,
    0x8A, 0x19, 0x67, 0xFF, 0xFC, 0xE9, 0x04, 0xE1, 0x47, 0xF3, 0x85, 0xBF, 0x96, 0x9F, 0xA0, 0x0C,
    0xCE, 0x74, 0xA3, 0xD5, 0x43, 0xCD, 0xE7, 0xA4, 0xBA, 0x1B, 0x10, 0x3C, 0xC3, 0xBC, 0xC3, 0x93,
    0xF8, 0xD8, 0x3D, 0x7B, 0x71, 0xD2, 0x28, 0x23, 0x34, 0xF6, 0x8A, 0x10, 0x19, 0x88, 0x07, 0x34,
    0x5C, 0xFB, 0x73, 0x68, 0xE2, 0xE3, 0xDD, 0x23, 0xEA, 0xAF, 0xA6, 0x54, 0xAD, 0xC2, 0xDF, 0x74,
    0x02, 0x98, 0x7C, 0xF9, 0x97, 0x2A, 0xE4, 0xFF, 0x3B, 0xF5, 0xFF, 0xE3, 0x55, 0xFF, 0x28, 0xFF,
    0x47, 0x34, 0x6A, 0xB9, 0xF0, 0x81, 0x67, 0x31, 0xF7, 0xE0, 0x48, 0xE5, 0x9B, 0x56, 0xCB, 0x51,
    0xCB, 0xE0, 0x68, 0xC4, 0x39, 0x6B, 0x6D, 0x07, 0xAA, 0x21, 0x17, 0xBF, 0x33, 0x39, 0x51, 0x1B,
    0xD7, 0xC2, 0x5E, 0x48, 0x08, 0xF9, 0x45, 0x06, 0xBA, 0x06, 0xD6, 0xFF, 0xD3, 0x7E, 0x74, 0x4F,
    0xBA, 0x6D, 0x20, 0x27, 0x26, 0x91, 0xF7, 0x23, 0x9D, 0x0D, 0xB6, 0x03, 0x80, 0x3E, 0xFC, 0xCB,
    0xBA, 0x64, 0xB8, 0xA9, 0x04, 0xD0, 0xB9, 0x78, 0xAD, 0x7B, 0x6F, 0xD7, 0x99, 0x1B, 0xEF, 0xE7,
    0x2A, 0x53, 0x31, 0x38, 0x98, 0x82, 0x96, 0x8A, 0x69, 0xE8, 0xC9, 0x2F, 0x1C, 0xC0, 0xBC, 0xFD,
    0xC3, 0xD9, 0x35, 0xA9, 0x20, 0x2C, 0xF4, 0x75, 0x1B, 0x38, 0x14, 0x32, 0xF1, 0xB3, 0x62, 0xC6,
    0x98, 0xC6, 0x95, 0x8F, 0x1E, 0x8B, 0x6D, 0x3E, 0x4D, 0xB9, 0xEF, 0xB8, 0x80, 0x16, 0x72, 0x3C,
    0x1F, 0x0D, 0xE0, 0x11, 0x00, 0xB0, 0xE6, 0x5F, 0x56, 0xD7, 0x9A, 0x9A, 0xA6, 0x06, 0x01, 0x27,
    0x6E, 0xEA, 0xB4, 0x1D, 0xFF, 0x1F, 0xAB, 0xCD, 0xAD, 0x0F, 0x13, 0x0E, 0xE5, 0x74, 0x36, 0xB0,
    0x5C, 0xC4, 0x9E, 0x80, 0xF9, 0x4F, 0xBD, 0xD1, 0xF2, 0x68, 0xCA, 0xBB, 0x01, 0xC1, 0xDE, 0x4E,
    0xDF, 0x1F, 0x92, 0x2A, 0x86, 0x2E, 0xA8, 0xCC, 0x2F, 0x2C, 0x7E, 0xF1, 0x18, 0x66, 0xAC, 0x99,
    0x8D, 0xB1, 0x52, 0xD8, 0x1A, 0x29, 0xC8, 0xED, 0x73, 0xFD, 0xFF, 0x57, 0x40, 0xD8, 0x05, 0x00,
    0xF6, 0x7F, 0xB1, 0xEA, 0x8A, 0xA2, 0x35, 0xCD, 0x02, 0xB0, 0xBE, 0x3D, 0xA5, 0x3C, 0xFF, 0xDF,
    0xCC, 0xFF, 0x17, 0xA6, 0x9F, 0x3D, 0xD2, 0xA5, 0x18, 0x49, 0x9D, 0xF8, 0xF2, 0x5B, 0xE8, 0x1E,
    0x99, 0xC8, 0x2C, 0xFC, 0xCC, 0x72, 0x70, 0x70, 0x46, 0x14, 0xFE, 0xE3, 0xE0, 0xEB, 0xCC, 0x8E,
    0x44, 0x3B, 0xAF, 0x71, 0x6A, 0x3F, 0xBA, 0x0F, 0xD8, 0xFB, 0x62, 0x02, 0x79, 0x94, 0xA1, 0x17,
    0x62, 0xC6, 0xE5, 0x4F, 0x8D, 0x38, 0xD3, 0x86, 0x54, 0x54, 0x8E, 0xA4, 0xC7, 0xC6, 0x6F, 0x9A,
    0xE1, 0xD4, 0xFF, 0x03, 0xE5, 0x94, 0x00, 0x66, 0xD9, 0xFE, 0xFC, 0x7F, 0xB0, 0xFE, 0x5F, 0x21,
    0x35, 0xA5, 0xDF, 0xEC, 0xAE, 0x03, 0x47, 0xB3, 0xDD, 0x26, 0x96, 0x5D, 0x8E, 0xD3, 0x08, 0x31,
    0xD3, 0x18, 0xE7, 0x72, 0xFD, 0x48, 0xB1, 0xAF, 0x84, 0xC5, 0x80, 0xC1, 0x65, 0x28, 0xE1, 0xE4,
    0x7D, 0xC7, 0x0B, 0xEC, 0xB1, 0x11, 0x60, 0xE6, 0xFF, 0xBB, 0xFE, 0x7E, 0xA2, 0xEE, 0xE6, 0x37,
    0xCD, 0x05, 0x98, 0xE8, 0xBC, 0x1F, 0xBE, 0xFF, 0x5F, 0xBC, 0x09, 0xBF, 0xB8, 0xA7, 0x42, 0x00,
    0x33, 0x66, 0xBF, 0x71, 0x24, 0x3E, 0xC9, 0xE7, 0xBE, 0xC0, 0xC1, 0x87, 0x0C, 0xDB, 0xD6, 0x20,
    0x22, 0x68, 0x76, 0x07, 0xE5, 0xBB, 0xCC, 0x4F, 0xE0, 0x24, 0xCF, 0x9D, 0xCD, 0x23, 0x86, 0x82,
    0x32, 0x32, 0xAE, 0xBD, 0xCF, 0x3B, 0x33, 0xC4, 0x3A, 0xF0, 0x7D, 0x32, 0xFF, 0x29, 0x10, 0x3B,
    0x93, 0xDF, 0xA1, 0x5A, 0xB2, 0x14, 0xD4, 0x66, 0xD1, 0xD7, 0x38, 0x71, 0xD0, 0x29, 0x1D, 0x9F,
    0x04, 0xE4, 0x22, 0x88, 0x3D, 0xC8, 0xA9, 0xFF, 0x6F, 0xD6, 0xFF, 0x8F, 0xFF, 0xDB, 0x4E, 0xC6,
    0x4D, 0xB9, 0x24, 0x00, 0x26, 0x6C, 0x24, 0xBB, 0xF4, 0x9D, 0x49, 0xBF, 0xFE, 0x5F, 0xC1, 0xC8,
    0x96, 0x52, 0x5E, 0xED, 0x1A, 0x1E, 0x2F, 0x6F, 0x9C, 0x99, 0x61, 0x77, 0xD1, 0x72, 0xE0, 0x92,
    0x0B, 0x4F, 0x14, 0x95, 0x9F, 0x34, 0x8C, 0x03, 0x74, 0xE0, 0x3F, 0x0A, 0xFE, 0x0B, 0x87, 0xF9,
    0xC8, 0xCB, 0x1B, 0x08, 0x7C, 0x36, 0x98, 0x54, 0x64, 0xFA, 0x7E, 0x74, 0x5F, 0x09, 0x4F, 0x3C,
    0x70, 0x1C, 0xC1, 0x5D, 0xF3, 0xA8, 0x4C, 0x4B, 0x38, 0xC7, 0x24, 0x10, 0x6F, 0x37, 0xB9, 0xFE,
    0x7F, 0xCD, 0xF5, 0xFF, 0x5A, 0x46, 0x00, 0xD6, 0xD7, 0x35, 0xD9, 0xFF, 0x19, 0x6C, 0xCD, 0xD2,
    0x8B, 0xC0, 0x58, 0x1A, 0xE2, 0x65, 0x2E, 0xEE, 0xD0, 0x5D, 0xF0, 0xDA, 0xE1, 0x98, 0x72, 0xA3,
    0x18, 0x0F, 0x38, 0x66, 0xC0, 0x4D, 0x1F, 0x3B, 0x13, 0x6B, 0x2E, 0x39, 0x5B, 0x64, 0xBE, 0x69,
    0x66, 0x05, 0x9B, 0xFF, 0x7C, 0x97, 0xE1, 0xFE, 0xBF, 0x79, 0xDD, 0x08, 0xBD, 0x7F, 0x77, 0x2A,
    0xE5, 0x38, 0xE5, 0x3F, 0x19, 0x35, 0x9A, 0x7A, 0x86, 0xA1, 0xB1, 0x9B, 0xBA, 0x46, 0x3A, 0xBE,
    0x31, 0xA5, 0x26, 0xAB, 0xA8, 0xFF, 0xDF, 0x52, 0x02, 0x28, 0xCD, 0xF7, 0x72, 0x93, 0xFB, 0x89,
    0xC8, 0xAC, 0xFF, 0x4F, 0xAA, 0xFE, 0x53, 0x84, 0xD5, 0x68, 0xFE, 0x10, 0xE9, 0xD9, 0xF3, 0x56,
    0xC4, 0x90, 0xA7, 0x90, 0x96, 0xF1, 0x12, 0x9D, 0x09, 0x58, 0x7D, 0x71, 0x9F, 0xC8, 0x6A, 0x8B,
    0xB1, 0xEB, 0xE1, 0x71, 0xCF, 0x4E, 0xE0, 0xD8, 0xDD, 0x49, 0x8F, 0xED, 0x14, 0x45, 0x27, 0x99,
    0x2B, 0xD9, 0x0E, 0x00, 0xA5, 0x39, 0x36, 0x4D, 0x36, 0x42, 0x56, 0x9B, 0xDB, 0xE0, 0x48, 0xFE,
    0x7F, 0x21, 0x5D, 0x00, 0x5F, 0xBC, 0xE7, 0xBC, 0x7C, 0x30, 0x62, 0x5A, 0x72, 0x84, 0x22, 0x9C,
    0x47, 0xAB, 0x96, 0x53, 0x05, 0xE3, 0x53, 0x50, 0x73, 0x20, 0x21, 0xA6, 0xBF, 0x9D, 0xBF, 0xE3,
    0xA3, 0x53, 0x38, 0xFC, 0xBA, 0x8A, 0xBC, 0x9A, 0xFC, 0xFD, 0x23, 0x73, 0x3A, 0x62, 0x77, 0x98,
    0xF3, 0x3D, 0x16, 0x63, 0xF5, 0xFF, 0x26, 0x0E, 0x94, 0x1A, 0xD2, 0xE4, 0x26, 0xCC, 0x02, 0x30,
    0x8D, 0x7F, 0xAC, 0xD3, 0x9E, 0xF1, 0x0F, 0x13, 0x66, 0xFE, 0x3F, 0x7C, 0xCB, 0x8A, 0x72, 0xC4,
    0x6E, 0x02, 0x87, 0x47, 0x09, 0xA7, 0x9A, 0xA4, 0xC0, 0x8A, 0xE5, 0x73, 0x1C, 0x67, 0x80, 0x45,
    0xF8, 0x1B, 0xEF, 0x0D, 0x27, 0xF7, 0xE1, 0xAF, 0xB7, 0xBF, 0x0D, 0xCD, 0xEC, 0x09, 0x7D, 0xE4,
    0x76, 0x85, 0x9E, 0xBF, 0x74, 0x76, 0x4F, 0xE2, 0xAF, 0xE4, 0x78, 0x2C, 0xBA, 0x4D, 0xDF, 0x03,
    0xB3, 0xFF, 0x9F, 0xFD, 0x27, 0x2A, 0x9F, 0x04, 0xD0, 0xF9, 0x7D, 0x6F, 0xDD, 0xD5, 0x22, 0x00,
    0xCB, 0x8C, 0x99, 0xA5, 0xA8, 0xC0, 0xC3, 0x8F, 0x00, 0xCC, 0x7D, 0xFD, 0x10, 0xA2, 0xD3, 0x4B,
    0xFE, 0x4C, 0x15, 0x07, 0xE6, 0xB3, 0x19, 0x17, 0x2C, 0x9F, 0x5F, 0x59, 0x81, 0x09, 0xEA, 0x0A,
    0x89, 0x39, 0x5D, 0xEB, 0xA7, 0x01, 0x3F, 0xF7, 0xE4, 0x41, 0x4F, 0x55, 0x72, 0x98, 0x96, 0x63,
    0x44, 0xF0, 0xDC, 0xE9, 0x33, 0x8A, 0x46, 0xC5, 0x9E, 0xFF, 0x7F, 0xFC, 0xA6, 0xAE, 0xE1, 0xD2,
    0xD7, 0xEA, 0xCB, 0xFF, 0x6F, 0x2A, 0x01, 0x50, 0xC9, 0xEB, 0xDB, 0xF7, 0x00, 0xE8, 0x21, 0x40,
    0x7B, 0x8B, 0xB5, 0x0B, 0xA6, 0x04, 0x83, 0x4D, 0xED, 0xDA, 0x77, 0xC4, 0x57, 0xF4, 0xCC, 0x5E,
    0xE2, 0x4A, 0x74, 0x84, 0x11, 0x80, 0xB5, 0x17, 0x9F, 0xE6, 0x79, 0x3E, 0xC1, 0x24, 0x17, 0x61,
    0x83, 0xC6, 0xB9, 0x01, 0x51, 0xEB, 0xEA, 0xA5, 0xA7, 0x8E, 0xF9, 0xB7, 0x23, 0x9E, 0x4A, 0xE0,
    0x1D, 0x6F, 0x9F, 0xD0, 0x59, 0x1C, 0x5E, 0x8E, 0x9B, 0xA3, 0x4E, 0xFD, 0xFF, 0xB7, 0x7F, 0xD9,
    0x30, 0xB9, 0x6D, 0x7C, 0x0C, 0x80, 0xA3, 0xF5, 0xFF, 0x12, 0x0A, 0x80, 0x16, 0x65, 0xE2, 0x35,
    0xE0, 0x4C, 0xCE, 0x7D, 0xE9, 0x2D, 0x30, 0x87, 0x13, 0x51, 0x63, 0xF3, 0xFA, 0xCC, 0x38, 0xEF,
    0x1C, 0x0D, 0xA5, 0x28, 0x10, 0xF9, 0x70, 0xA2, 0x82, 0xBE, 0xFC, 0x0B, 0x09, 0x34, 0x9A, 0x0C,
    0x8E, 0x1E, 0x3E, 0x8E, 0xA3, 0xAF, 0x9D, 0x68, 0xCC, 0x4C, 0x2E, 0x3B, 0xC0, 0xDE, 0x3C, 0xB3,
    0x37, 0xFF, 0x43, 0x30, 0xEE, 0xF5, 0x38, 0xFE, 0x3F, 0x3B, 0xF9, 0xFF, 0xB8, 0xF5, 0xBD, 0x1A,
    0x83, 0x39, 0x25, 0x80, 0xF1, 0x8F, 0x75, 0xD8, 0x33, 0xFE, 0xEF, 0xA4, 0x05, 0x60, 0x8D, 0x31,
    0x52, 0x54, 0x34, 0x98, 0x56, 0x04, 0x4B, 0x20, 0xB8, 0x54, 0x99, 0x00, 0x94, 0xC6, 0x26, 0x43,
    0xC3, 0x2F, 0x3C, 0xD3, 0x6C, 0x3C, 0x4F, 0x66, 0x5C, 0x7C, 0xF1, 0x89, 0x86, 0x03, 0x1D, 0x7A,
    0x60, 0xA2, 0x90, 0xBA, 0x0A, 0x1A, 0x43, 0x82, 0x6C, 0x02, 0x9E, 0xFE, 0x31, 0xE7, 0xB3, 0x4F,
    0x0C, 0xED, 0x4D, 0x34, 0xF5, 0x93, 0x7A, 0x7A, 0xEF, 0x29, 0x9D, 0x19, 0x57, 0x20, 0xE6, 0x06,
    0xDE, 0xFC, 0x3F, 0x83, 0x76, 0x35, 0xDA, 0xB1, 0x6C, 0x28, 0x01, 0x74, 0x7C, 0x7F, 0x4A, 0x4D,
    0x7E, 0xBC, 0xA4, 0x01, 0xF4, 0x01, 0x1C, 0xCE, 0xFF, 0xCF, 0x65, 0x29, 0x16, 0x2E, 0xFB, 0x8E,
    0xDB, 0xD2, 0x93, 0x76, 0xBF, 0x55, 0xE6, 0x7D, 0xDF, 0xDE, 0xD4, 0xCC, 0x78, 0xCF, 0xCA, 0xF9,
    0x7E, 0x2E, 0x7B, 0x44, 0xF8, 0x5D, 0x92, 0x10, 0x12, 0x48, 0x32, 0x1C, 0x23, 0xD9, 0x79, 0x55,
    0x74, 0xD1, 0xEE, 0x67, 0x47, 0xC1, 0xD4, 0xE5, 0xE5, 0x9A, 0xFB, 0xB5, 0x07, 0xE3, 0x27, 0x79,
    0xFE, 0xF4, 0x19, 0x29, 0x77, 0x9D, 0xF2, 0x3A, 0x16, 0x03, 0xF3, 0xFF, 0x9D, 0xC3, 0xA5, 0xAF,
    0x4F, 0xA9, 0xA9, 0x06, 0xCC, 0xFF, 0x37, 0x85, 0x00, 0x54, 0x29, 0x50, 0xFF, 0x1F, 0xE8, 0x05,
    0xF9, 0xD5, 0x7F, 0xF2, 0x69, 0x77, 0x65, 0x2B, 0x1E, 0xDD, 0xB9, 0xFF, 0x48, 0xA6, 0x5B, 0xA6,
    0x94, 0xC2, 0xA5, 0x97, 0x9C, 0xEC, 0x0D, 0xE6, 0x34, 0x61, 0x67, 0x59, 0x24, 0x50, 0x85, 0x27,
    0x59, 0xDE, 0x3A, 0x03, 0x80, 0x17, 0x7F, 0x6D, 0x47, 0x42, 0xB3, 0x46, 0xC5, 0x47, 0xE2, 0x64,
    0xDA, 0x22, 0x67, 0x3B, 0x9A, 0x5C, 0xCE, 0xCE, 0x50, 0x3C, 0x98, 0x14, 0x1E, 0x6C, 0xDB, 0x00,
    0xA0, 0x34, 0x57, 0xD7, 0x54, 0xFF, 0xBF, 0x75, 0x31, 0x00, 0x07, 0xEB, 0x52, 0x97, 0x7F, 0xE7,
    0x52, 0xF9, 0x95, 0x67, 0xA6, 0x59, 0xCF, 0xEF, 0xCD, 0x50, 0xE4, 0x8B, 0x71, 0xE1, 0x72, 0x3B,
    0x26, 0xDC, 0x22, 0xEC, 0x0D, 0xBE, 0x53, 0x81, 0x78, 0x0A, 0x11, 0x30, 0x3E, 0xA6, 0x71, 0x78,
    0x4F, 0xB7, 0xB1, 0x18, 0x22, 0xFE, 0x3F, 0x87, 0x57, 0xFC, 0x3D, 0xBB, 0x72, 0x8E, 0x71, 0xCB,
    0xF2, 0x3A, 0x20, 0x63, 0xE3, 0x90, 0x8D, 0xF9, 0x6F, 0x83, 0x9C, 0xFA, 0x7F, 0x13, 0xFB, 0xAC,
    0x86, 0x0E, 0xA8, 0x06, 0x12, 0x00, 0xD3, 0xF8, 0x1F, 0x40, 0xCF, 0xF8, 0xC1, 0x84, 0x05, 0x86,
    0x9F, 0xFF, 0x5F, 0x98, 0x54, 0xAB, 0x32, 0x0D, 0xE5, 0xF2, 0x7E, 0xA5, 0x8B, 0x8B, 0x57, 0x9D,
    0x26, 0x02, 0xDF, 0x02, 0x57, 0x81, 0x02, 0x26, 0xC0, 0xD0, 0xD6, 0x37, 0x02, 0x66, 0x66, 0xB4,
    0x56, 0xB3, 0xBF, 0x3A, 0x8B, 0x00, 0x1C, 0x38, 0xB1, 0xAB, 0x88, 0x01, 0x91, 0x50, 0xFE, 0xBF,
    0xFE, 0x6F, 0x8A, 0xF1, 0xDF, 0x73, 0x48, 0x00, 0x1D, 0x77, 0xDA, 0x34, 0x79, 0x73, 0x49, 0x13,
    0x26, 0x8A, 0xB7, 0xFE, 0xBF, 0x8C, 0x73, 0x90, 0xE4, 0xFF, 0x27, 0xDD, 0x26, 0x06, 0xB0, 0x6C,
    0xC9, 0x3C, 0x7F, 0x9D, 0x3A, 0x89, 0x05, 0xD0, 0x34, 0x0B, 0xC0, 0x98, 0x00, 0x8A, 0x08, 0xBB,
    0x9F, 0x9B, 0x80, 0xA6, 0xE4, 0xA0, 0x6C, 0x34, 0x8D, 0xE6, 0xE5, 0xD3, 0xBB, 0x8B, 0x13, 0xFC,
    0x0B, 0xAF, 0x9C, 0x19, 0x3A, 0xFE, 0x07, 0x5D, 0x23, 0xEA, 0xAB, 0xB6, 0xD2, 0x0D, 0xF4, 0xFF,
    0x1B, 0x4A, 0x00, 0x56, 0x97, 0x76, 0x73, 0x93, 0x0B, 0xBF, 0xFF, 0x5F, 0x90, 0xB5, 0x3A, 0x5F,
    0x7B, 0x3B, 0x83, 0xFC, 0x3B, 0xF7, 0xE9, 0x3D, 0x17, 0xCE, 0x05, 0x6B, 0xF3, 0x8C, 0xD3, 0x6B,
    0x63, 0x27, 0xBD, 0x95, 0x35, 0x30, 0xD8, 0x0C, 0x42, 0xC9, 0x1A, 0xA7, 0x68, 0x66, 0xF0, 0x32,
    0xED, 0xBA, 0x28, 0xEA, 0xF0, 0x33, 0x7B, 0x3B, 0xCB, 0x68, 0x00, 0xBF, 0xDE, 0x3A, 0x02, 0xA0,
    0xDB, 0xDC, 0x83, 0x04, 0x0B, 0xC0, 0x60, 0xFF, 0x19, 0xBD, 0x98, 0x4A, 0x4C, 0x47, 0xCB, 0xD3,
    0x0E, 0x49, 0x49, 0x33, 0x64, 0x0C, 0xB8, 0xF5, 0xFF, 0x8E, 0x6D, 0x0B, 0xAC, 0x95, 0xCE, 0x19,
    0x01, 0x50, 0xC8, 0xFF, 0x37, 0x13, 0xE0, 0x51, 0x22, 0xCE, 0xF5, 0x86, 0xC0, 0x9C, 0x18, 0x79,
    0x9E, 0xF5, 0xD2, 0x81, 0xB2, 0xC3, 0xC5, 0xBD, 0xC4, 0xF3, 0x17, 0xBB, 0xD9, 0x80, 0x3A, 0x32,
    0xB0, 0x91, 0xC9, 0x07, 0x6A, 0xA7, 0xA5, 0x90, 0xF5, 0xB7, 0xDB, 0xD1, 0xC6, 0x60, 0xFF, 0xB9,
    0xFE, 0x3F, 0x31, 0x83, 0x89, 0x30, 0x35, 0x61, 0x63, 0xE4, 0xED, 0x2E, 0x28, 0x72, 0x73, 0x32,
    0x52, 0x2C, 0x00, 0x00, 0x6F, 0x9D, 0xD6, 0xEB, 0x4C, 0xCA, 0x24, 0xCA, 0x5B, 0x6C, 0x4E, 0xA7,
    0x3D, 0xC2, 0x1F, 0xDB, 0xFD, 0x87, 0x43, 0xF9, 0xFF, 0xB8, 0xF5, 0x7D, 0x0D, 0x9B, 0xFF, 0x6F,
    0x30, 0x01, 0x30, 0x1D, 0xBF, 0x91, 0x6C, 0x30, 0x5B, 0x74, 0xD7, 0x64, 0xEA, 0xFA, 0xFF, 0x06,
    0x65, 0x2F, 0xB6, 0x0C, 0x6E, 0xE1, 0x88, 0x34, 0xA1, 0x0F, 0xEA, 0xFF, 0xF3, 0xCE, 0xEB, 0x06,
    0xC0, 0xD0, 0x5A, 0x63, 0xDA, 0xED, 0x7A, 0x9A, 0x2B, 0xFF, 0xDF, 0x17, 0xD7, 0x9D, 0xDB, 0xF6,
    0x42, 0x93, 0x63, 0x66, 0x26, 0xAF, 0xED, 0xF7, 0x5F, 0x3D, 0x3C, 0xBF, 0x33, 0xD9, 0xBA, 0xE0,
    0xB0, 0x00, 0xB6, 0x53, 0x45, 0x71, 0x4C, 0x23, 0x81, 0x10, 0xC8, 0xFF, 0x6F, 0xC6, 0xA0, 0x6A,
    0x08, 0x01, 0x74, 0x7C, 0x57, 0xD3, 0xE4, 0x1F, 0x81, 0x7B, 0xEE, 0x9A, 0x5C, 0x04, 0x60, 0xD9,
    0xB4, 0xF0, 0xFF, 0x19, 0x98, 0xFF, 0xEA, 0xA1, 0x58, 0xA5, 0x9F, 0xB4, 0x81, 0xB9, 0xFA, 0xE2,
    0xD3, 0xA1, 0xB5, 0xA9, 0x55, 0x27, 0xC2, 0xDF, 0x12, 0xEC, 0x7A, 0x7C, 0x18, 0x40, 0x87, 0xE3,
    0x6B, 0x92, 0x5F, 0x69, 0x88, 0x63, 0x37, 0x8B, 0xF0, 0xE2, 0x19, 0x5D, 0x29, 0x5A, 0x29, 0x7F,
    0xAE, 0x27, 0xFB, 0x66, 0x89, 0xE3, 0xFF, 0xDF, 0x68, 0xEA, 0xFF, 0x35, 0xD8, 0xFF, 0x6F, 0x1C,
    0x01, 0xCC, 0x32, 0xFE, 0x3F, 0x99, 0xFC, 0x7F, 0x86, 0x66, 0xB7, 0x42, 0x53, 0x01, 0xF7, 0xFC,
    0xF3, 0x3A, 0x67, 0xEF, 0xE1, 0x44, 0x86, 0xA6, 0x88, 0xEF, 0x4F, 0x44, 0xB8, 0x74, 0xE5, 0x1C,
    0xD8, 0xB6, 0x5D, 0x15, 0x51, 0xB7, 0x23, 0x21, 0xA8, 0x1E, 0x33, 0xBE, 0x3D, 0xED, 0x0D, 0x27,
    0x05, 0xB9, 0xCF, 0x99, 0x81, 0x67, 0x77, 0x74, 0x78, 0x37, 0xC4, 0x5D, 0x98, 0xCD, 0x5E, 0x09,
    0x31, 0xFF, 0x2E, 0x8C, 0x75, 0x2B, 0xD8, 0xAA, 0x78, 0x63, 0xD0, 0xB4, 0x7F, 0xBB, 0x63, 0xFE,
    0x6F, 0x69, 0xB8, 0xFF, 0xDF, 0x30, 0x02, 0x18, 0x55, 0xF7, 0xB9, 0x0F, 0x4D, 0xFE, 0x3F, 0x69,
    0x02, 0xAB, 0xA2, 0xE9, 0xC1, 0xE8, 0xF4, 0xF0, 0xDC, 0x5D, 0xFB, 0xBC, 0x80, 0x1D, 0xA5, 0x94,
    0xA3, 0x66, 0x00, 0xAB, 0x2E, 0xB4, 0x9C, 0x7C, 0x7F, 0xD6, 0x2D, 0x13, 0xC6, 0x3C, 0xC7, 0x0A,
    0x9A, 0x13, 0x07, 0x20, 0x9F, 0x08, 0x18, 0x18, 0x1D, 0x9D, 0xC0, 0xD8, 0x71, 0x43, 0x06, 0xA1,
    0xBA, 0x0C, 0xF1, 0x36, 0x1E, 0x38, 0xAB, 0xB7, 0x88, 0x03, 0x51, 0x11, 0xC8, 0x66, 0xB0, 0xC9,
    0xFF, 0x7F, 0x7F, 0xC3, 0xFD, 0xFF, 0x06, 0x11, 0x80, 0x53, 0xFF, 0xAF, 0xFB, 0xAE, 0x49, 0x0B,
    0xE0, 0xB5, 0xE6, 0x15, 0xE5, 0xA5, 0x5C, 0x15, 0xD4, 0x1D, 0xA6, 0xD8, 0x4C, 0x12, 0xA7, 0x5E,
    0xC7, 0xF2, 0xF3, 0xE7, 0x80, 0xB5, 0x86, 0x66, 0x86, 0x64, 0xF9, 0x36, 0xCF, 0x43, 0x66, 0x26,
    0x6F, 0x71, 0xD5, 0x33, 0x8F, 0xBF, 0x63, 0xF4, 0x3D, 0x05, 0x6A, 0x00, 0x50, 0xA2, 0x2C, 0xBD,
    0xB9, 0x70, 0x66, 0x38, 0x00, 0xC8, 0xB9, 0x17, 0x7E, 0x2F, 0xFF, 0x9F, 0x9A, 0x90, 0xFF, 0xDF,
    0x50, 0x02, 0xE8, 0xB8, 0x53, 0xD3, 0xE4, 0xCD, 0x60, 0x00, 0x7D, 0x00, 0x2D, 0x29, 0xEA, 0xDE,
    0xAB, 0x51, 0xCC, 0xD9, 0x7B, 0x24, 0x1E, 0x4B, 0x4E, 0x89, 0x04, 0xAE, 0x58, 0xBA, 0xC0, 0x04,
    0xFF, 0x22, 0xB3, 0x7F, 0x42, 0x06, 0x8D, 0x27, 0x01, 0x63, 0x8B, 0xBD, 0xF0, 0xB4, 0x93, 0xFE,
    0x1B, 0x4C, 0xED, 0x65, 0x24, 0x57, 0xFB, 0x7D, 0x61, 0x51, 0x64, 0x05, 0x60, 0x5E, 0x95, 0x52,
    0xDC, 0xC8, 0x7C, 0x6C, 0xF4, 0xC6, 0xAE, 0xE1, 0xCE, 0xDB, 0x26, 0xD5, 0x44, 0x13, 0xFC, 0xFF,
    0x86, 0x10, 0x80, 0xD5, 0xCD, 0xAE, 0xFF, 0xEF, 0xE4, 0xFF, 0xBB, 0xF3, 0xFF, 0x14, 0xB8, 0x3B,
    0xD9, 0x52, 0xEE, 0xDB, 0xDA, 0xE9, 0xD1, 0xD2, 0x8B, 0xD6, 0xA1, 0x61, 0x64, 0x53, 0x18, 0x8C,
    0x0B, 0x97, 0x74, 0x39, 0x35, 0x02, 0xA2, 0x9F, 0xE6, 0xFC, 0xF8, 0xD2, 0xF5, 0x98, 0xF3, 0xED,
    0x6A, 0xAF, 0xDF, 0xC6, 0x80, 0xF9, 0x6F, 0x2C, 0x81, 0x1D, 0x0F, 0x4C, 0x80, 0x5D, 0xF3, 0x9F,
    0x02, 0x09, 0xA7, 0x11, 0xA3, 0xF3, 0xF0, 0x89, 0x5D, 0x48, 0x4A, 0xAC, 0xCF, 0xD5, 0x98, 0x4C,
    0xEF, 0xDE, 0xAD, 0x00, 0x50, 0x9A, 0xAD, 0x69, 0xA2, 0x49, 0x3F, 0x5D, 0xBF, 0x0B, 0xE0, 0x77,
    0xE0, 0xBA, 0xE4, 0x2E, 0xA5, 0x02, 0x69, 0x44, 0x7F, 0x60, 0xCC, 0x7B, 0xEC, 0xE5, 0x0C, 0xD7,
    0xCC, 0xB8, 0x60, 0xB1, 0xF3, 0x48, 0x6B, 0x9D, 0xF9, 0xFA, 0xC4, 0xF7, 0xAF, 0xC5, 0xFC, 0xF7,
    0x89, 0x40, 0x6B, 0x8D, 0x49, 0xED, 0x64, 0x02, 0x72, 0x44, 0xF7, 0x47, 0xE7, 0xFA, 0x0F, 0x9E,
    0xD6, 0x1B, 0xCB, 0x0C, 0xE0, 0x7C, 0x8F, 0xC9, 0x60, 0xFD, 0xBF, 0x9D, 0x00, 0x30, 0x7A, 0x43,
    0x27, 0xE3, 0xC6, 0x5C, 0x12, 0x00, 0xD3, 0xD8, 0x0D, 0x64, 0x77, 0xFF, 0x70, 0x32, 0x56, 0xFF,
    0x0F, 0x79, 0x36, 0xB5, 0x2A, 0x45, 0x5F, 0x34, 0x3B, 0xC9, 0x26, 0x69, 0x63, 0x84, 0xFC, 0x78,
    0xC0, 0xF9, 0xE7, 0xCE, 0x01, 0x33, 0x43, 0xB3, 0x4E, 0x0C, 0x79, 0xC8, 0xD2, 0xDF, 0x7A, 0x88,
    0x27, 0xEA, 0x7E, 0x39, 0xC1, 0xBE, 0xAD, 0x0F, 0xBE, 0x05, 0x6D, 0xC4, 0xD8, 0x35, 0x37, 0x39,
    0x45, 0xA1, 0x1F, 0x5D, 0xD0, 0x5D, 0xB4, 0x21, 0xE8, 0x4E, 0x62, 0x36, 0xB4, 0xFE, 0x7F, 0x53,
    0x08, 0x20, 0xEC, 0xFF, 0x63, 0x69, 0xF2, 0x06, 0xA0, 0x28, 0x5C, 0x10, 0x70, 0xCE, 0xEE, 0x03,
    0xA1, 0xB6, 0x73, 0xB2, 0x11, 0x09, 0x00, 0x58, 0x7A, 0xEE, 0x02, 0xD8, 0xDA, 0x4E, 0xB5, 0xFA,
    0x65, 0x2D, 0x40, 0x83, 0x0C, 0x4C, 0x93, 0x45, 0x4A, 0x04, 0xEC, 0x7E, 0x7E, 0x14, 0x8C, 0x92,
    0x3B, 0x09, 0x1B, 0xAA, 0xD4, 0x18, 0xED, 0xED, 0x17, 0xCE, 0x99, 0x15, 0xCE, 0x24, 0xCE, 0xB9,
    0x2B, 0xEA, 0x71, 0x1A, 0x78, 0x68, 0xF4, 0x86, 0xAE, 0x11, 0xF5, 0x65, 0xDD, 0xF0, 0xFC, 0xFF,
    0x86, 0x11, 0x80, 0xD5, 0x1D, 0xC8, 0xFF, 0xF7, 0xF7, 0xFF, 0x53, 0x55, 0xF8, 0x38, 0xB9, 0x1A,
    0x68, 0x6E, 0xE4, 0xBF, 0x73, 0xDF, 0x3B, 0x65, 0xB2, 0xFF, 0xC2, 0xA3, 0x67, 0xF5, 0xC5, 0x1D,
    0x60, 0xD6, 0x08, 0xD6, 0x00, 0x11, 0x94, 0xF5, 0x9A, 0xCA, 0x0A, 0x01, 0x55, 0x1C, 0x30, 0x8C,
    0xC7, 0xB6, 0x5A, 0x60, 0xC0, 0x49, 0x36, 0x31, 0x69, 0xC0, 0x49, 0x04, 0x70, 0xF0, 0xD4, 0xDE,
    0xD0, 0xD2, 0x5F, 0x2E, 0xC6, 0x78, 0xA4, 0x60, 0xFE, 0x3F, 0x34, 0x9A, 0x32, 0xFF, 0xDF, 0x18,
    0x17, 0x20, 0xE4, 0xFF, 0x4F, 0x83, 0x82, 0x77, 0x66, 0x60, 0xCC, 0x7C, 0xE1, 0x80, 0x4F, 0x0A,
    0x65, 0x3E, 0xBB, 0xE2, 0xBC, 0x0E, 0x44, 0x17, 0xF7, 0x88, 0xC2, 0xAF, 0x51, 0xF8, 0x43, 0x1D,
    0x9E, 0xDC, 0xF3, 0x8E, 0xFF, 0x0F, 0xD8, 0x36, 0x79, 0xF3, 0xFF, 0x9A, 0x09, 0x44, 0x1C, 0xA9,
    0x02, 0xEC, 0x04, 0x05, 0x0F, 0x2D, 0x9A, 0x5B, 0xBC, 0x3E, 0x22, 0x27, 0xFF, 0x9F, 0x4C, 0xFE,
    0xBF, 0xFE, 0x0C, 0x69, 0xFC, 0x69, 0xF3, 0x7E, 0xB7, 0x2E, 0x02, 0x18, 0xBB, 0xA1, 0xC3, 0xC6,
    0xC0, 0x96, 0x92, 0xEB, 0xFF, 0x33, 0x87, 0x8B, 0xB5, 0x14, 0x63, 0xC3, 0xC5, 0xA8, 0x15, 0xC0,
    0x20, 0xAD, 0x03, 0xAF, 0x51, 0xEA, 0x8E, 0xF4, 0xFD, 0xFD, 0x27, 0xC4, 0xAD, 0x03, 0x21, 0x80,
    0x3A, 0xFD, 0x7E, 0x7F, 0xF4, 0x10, 0x85, 0xFD, 0x48, 0x66, 0x60, 0xEB, 0x96, 0x91, 0x50, 0xE2,
    0x0F, 0x21, 0x5C, 0x98, 0x59, 0xC3, 0x4F, 0x09, 0xDA, 0x7F, 0x7A, 0x0F, 0xCA, 0x71, 0x4F, 0xFE,
    0x8A, 0x53, 0x71, 0xA0, 0xFE, 0x5F, 0xF3, 0xF2, 0xFF, 0x83, 0xA8, 0x39, 0x41, 0xB2, 0xE3, 0x4E,
    0x27, 0xB9, 0xB2, 0x7B, 0xD9, 0x65, 0x8B, 0x60, 0xEA, 0xFF, 0x07, 0x2D, 0xE0, 0xA2, 0xCA, 0xC1,
    0xEC, 0x37, 0x0F, 0xC7, 0x86, 0x49, 0x7C, 0x9B, 0x09, 0xE7, 0x59, 0x6F, 0xAF, 0x15, 0x78, 0x4F,
    0x84, 0x3F, 0x8B, 0x96, 0x0B, 0x96, 0xEE, 0xF6, 0x8E, 0x90, 0x10, 0x07, 0x76, 0x5B, 0xE0, 0xE8,
    0x6B, 0xC0, 0xC1, 0x7D, 0x30, 0xD3, 0x7F, 0x81, 0x3D, 0x19, 0x90, 0x50, 0x02, 0x9C, 0x80, 0xFD,
    0xF3, 0x3B, 0x0A, 0x65, 0x79, 0x06, 0xD2, 0xCF, 0x86, 0x8E, 0x5F, 0xDF, 0x35, 0x4C, 0x5F, 0xD2,
    0xAA, 0xD9, 0x2B, 0xE8, 0x6A, 0xB6, 0x00, 0xAC, 0x19, 0x1C, 0xF4, 0xFF, 0x9D, 0xFA, 0xFF, 0x20,
    0xE5, 0x2D, 0xDD, 0x2C, 0x0C, 0x11, 0x84, 0x5B, 0xDA, 0xF9, 0xEA, 0xA1, 0x0A, 0xDE, 0x8E, 0x8F,
    0xAB, 0x2F, 0x0B, 0x4F, 0x31, 0xF9, 0xA7, 0xE2, 0xE2, 0x05, 0x41, 0x9A, 0x6B, 0xD8, 0x56, 0x36,
    0xBF, 0x10, 0x4E, 0xB7, 0xF6, 0xE5, 0x81, 0x42, 0xCF, 0x7F, 0xFD, 0xAB, 0x63, 0x5E, 0xFD, 0x9F,
    0x94, 0xAD, 0x19, 0x00, 0x00, 0x53, 0x1D, 0x56, 0x91, 0x3B, 0x6E, 0x3B, 0x00, 0xF0, 0xF8, 0xB6,
    0xA6, 0xFA, 0xFF, 0x75, 0x11, 0x40, 0xC0, 0x3C, 0x5B, 0x67, 0x4C, 0x2E, 0x63, 0xBE, 0x84, 0xC3,
    0xFE, 0x94, 0x7B, 0xC1, 0x0F, 0x3F, 0x9F, 0xF3, 0xCC, 0x9B, 0x99, 0xCF, 0xF0, 0xE3, 0x07, 0x8E,
    0xF9, 0xD3, 0x7C, 0x81, 0xBD, 0xEC, 0x05, 0x69, 0x16, 0x6E, 0x78, 0xAF, 0x0B, 0x62, 0x0A, 0xEC,
    0xED, 0x13, 0xDD, 0x3A, 0x1C, 0xF1, 0x49, 0x7D, 0x06, 0x0E, 0xEE, 0xF5, 0xB7, 0xFF, 0x64, 0x90,
    0x97, 0x0C, 0x14, 0x4D, 0x03, 0xDE, 0xB3, 0x6C, 0x7E, 0xC2, 0xFC, 0x7F, 0x0E, 0x69, 0x99, 0x42,
    0x15, 0xE7, 0x14, 0x40, 0x36, 0xC0, 0x3B, 0x00, 0x80, 0x66, 0xAC, 0xD3, 0xDC, 0x62, 0x29, 0xC8,
    0xCA, 0xEC, 0x04, 0x10, 0x7A, 0x7E, 0x38, 0xA5, 0xE0, 0x24, 0x2B, 0x5C, 0xE2, 0x10, 0x00, 0xAB,
    0xC4, 0x8A, 0x0B, 0xB9, 0x15, 0xFA, 0xF8, 0x2B, 0xE7, 0xDC, 0xFE, 0x50, 0xB6, 0x8E, 0x71, 0xCD,
    0x53, 0xE6, 0xD0, 0x6E, 0x34, 0x82, 0x8C, 0x74, 0x6B, 0x84, 0x9F, 0xBC, 0x7F, 0x0A, 0x8A, 0x08,
    0x0A, 0x0A, 0x0A, 0x04, 0xCB, 0xFC, 0x75, 0x0F, 0x0B, 0x0A, 0x16, 0x08, 0x96, 0xF7, 0x1A, 0xCC,
    0xE7, 0x61, 0x0E, 0x0A, 0xED, 0xA7, 0x37, 0xF4, 0xE1, 0x3E, 0xEC, 0x3D, 0xB5, 0x37, 0x1E, 0xA3,
    0xC9, 0xD3, 0xC8, 0x0C, 0x77, 0x8A, 0xEB, 0xFF, 0xEF, 0x06, 0xF3, 0xCA, 0xD1, 0x1B, 0xBA, 0x86,
    0x9D, 0xC5, 0x0F, 0x79, 0x74, 0x01, 0x9C, 0xC8, 0x98, 0x06, 0xA8, 0x8F, 0xC0, 0x4B, 0xFC, 0xCB,
    0xA1, 0x50, 0x92, 0x4C, 0x31, 0x76, 0xFF, 0xF0, 0x47, 0xC4, 0xFC, 0x17, 0xF6, 0x85, 0x06, 0x08,
    0x55, 0xFA, 0x2E, 0xC3, 0x4B, 0x43, 0x0D, 0xAE, 0x4A, 0x13, 0x94, 0xA1, 0x5C, 0xF6, 0xA3, 0x45,
    0x14, 0x12, 0x7F, 0x5F, 0xF8, 0x95, 0xFB, 0x2A, 0x07, 0x3E, 0x41, 0xC1, 0x38, 0x42, 0xBC, 0xFC,
    0x57, 0xB4, 0xEF, 0xF7, 0x9D, 0xDA, 0x1B, 0xBB, 0x55, 0x49, 0x7B, 0x3E, 0xB7, 0xBB, 0x63, 0x02,
    0xA2, 0xE2, 0x4E, 0x65, 0x0C, 0x8D, 0xDE, 0xD0, 0x39, 0xAC, 0xBE, 0xD2, 0xDC, 0xF9, 0xFF, 0xBA,
    0x08, 0xA0, 0x67, 0x93, 0xA6, 0x51, 0xE7, 0x1E, 0xF6, 0x83, 0xA9, 0x17, 0x80, 0x26, 0xB0, 0x0A,
    0xF2, 0x40, 0xAE, 0x83, 0x62, 0x94, 0x20, 0xFD, 0x00, 0xD4, 0xF0, 0xF1, 0x3A, 0x4F, 0x2B, 0xC2,
    0x5F, 0x65, 0xC8, 0x25, 0x85, 0x2A, 0x28, 0xF6, 0x12, 0x57, 0x38, 0x82, 0xB4, 0x3D, 0x7C, 0x52,
    0x77, 0xCC, 0xEC, 0xCF, 0x55, 0xD5, 0x3F, 0x4A, 0x19, 0x8A, 0x8E, 0x3B, 0xB0, 0x0D, 0x00, 0x66,
    0x2C, 0xB4, 0x69, 0xB4, 0x05, 0xED, 0x29, 0xD5, 0x73, 0x0F, 0x01, 0xAC, 0x23, 0x0A, 0xF0, 0x7A,
    0x74, 0x29, 0x1C, 0x15, 0x68, 0x54, 0x12, 0xD0, 0xBD, 0x6B, 0x6F, 0xEC, 0x66, 0x65, 0xB3, 0x02,
    0x44, 0xAE, 0xAB, 0x89, 0x03, 0x84, 0x17, 0xF7, 0x44, 0x89, 0xB3, 0xD2, 0xBE, 0x5D, 0xFE, 0x14,
    0x60, 0x72, 0x00, 0x90, 0xB1, 0x7F, 0xF1, 0x5C, 0x2F, 0x48, 0x95, 0xB7, 0x44, 0x54, 0x4A, 0x8E,
    0x01, 0x78, 0xF9, 0xFF, 0x64, 0xF2, 0xFF, 0x5B, 0x95, 0x51, 0x56, 0x03, 0x01, 0x30, 0x8D, 0x6C,
    0x24, 0xBB, 0xE3, 0xDB, 0xBA, 0x44, 0xE0, 0x50, 0xFD, 0x3F, 0x4A, 0xD8, 0x0A, 0xAB, 0x48, 0xE8,
    0x18, 0x9D, 0x48, 0x19, 0x6E, 0x29, 0x4C, 0x0E, 0x11, 0xFE, 0x9A, 0x24, 0x80, 0xB3, 0x7F, 0x26,
    0x5D, 0xEB, 0xBB, 0x19, 0x80, 0x91, 0x00, 0x20, 0x03, 0x23, 0x27, 0xF6, 0xE6, 0x57, 0xFB, 0x23,
    0xD1, 0xD0, 0xF1, 0xF2, 0xFF, 0xD9, 0xE4, 0xFF, 0x8F, 0x6E, 0xB4, 0x74, 0x2B, 0xDA, 0x54, 0x75,
    0x1E, 0x80, 0xF5, 0x35, 0xA7, 0xD9, 0x9D, 0x0B, 0x78, 0x11, 0x08, 0xCB, 0x40, 0x11, 0xBE, 0x22,
    0x32, 0x47, 0xB1, 0xC6, 0xE5, 0xBC, 0xE7, 0x0F, 0xA4, 0x06, 0x87, 0xD2, 0x4D, 0x4E, 0x41, 0xAD,
    0x02, 0x90, 0xF4, 0x38, 0x3A, 0x8F, 0xCF, 0xB1, 0x7B, 0xC0, 0xF1, 0xB5, 0x16, 0xDE, 0xEB, 0xEC,
    0xBD, 0xFF, 0xC6, 0xA9, 0xDD, 0x4E, 0x0A, 0x70, 0xCE, 0xC6, 0xA0, 0x17, 0xA4, 0x8C, 0x8B, 0x88,
    0x37, 0xFF, 0x3F, 0xB2, 0xB1, 0x34, 0x02, 0x66, 0x15, 0xDB, 0xD7, 0x2C, 0x2F, 0x16, 0x40, 0xD7,
    0xA9, 0xDA, 0xF5, 0x4D, 0xFA, 0x01, 0xF4, 0x00, 0xD0, 0x44, 0x50, 0x89, 0xF4, 0x46, 0x39, 0x1F,
    0x8E, 0xC1, 0xAD, 0xD8, 0x5E, 0x3B, 0x94, 0xDD, 0xF4, 0x17, 0xD4, 0x45, 0x02, 0x59, 0xAB, 0xF3,
    0x07, 0x09, 0x21, 0x1C, 0xB1, 0xF1, 0xB5, 0x7F, 0x74, 0x79, 0xEF, 0x64, 0x4F, 0x64, 0x28, 0x52,
    0x5E, 0xCD, 0xB4, 0xC4, 0x7C, 0x99, 0xED, 0x00, 0xA0, 0xBE, 0x0C, 0xA5, 0x9B, 0x3C, 0xFF, 0x5F,
    0xB3, 0x05, 0x10, 0xC0, 0xE5, 0x6E, 0xDB, 0x39, 0x48, 0x6F, 0x05, 0xC5, 0xCC, 0x97, 0xF7, 0x85,
    0x32, 0xFE, 0x44, 0xD3, 0x37, 0x69, 0xCC, 0xB3, 0xBF, 0x7A, 0x3F, 0x68, 0xCE, 0x47, 0xB5, 0x7C,
    0xDC, 0x2A, 0xE0, 0xC4, 0xBF, 0x3A, 0x62, 0x01, 0x1C, 0x3D, 0x7F, 0x41, 0x82, 0xCE, 0xCD, 0x6B,
    0xDC, 0x89, 0x5C, 0x4B, 0xC5, 0x02, 0xC1, 0x26, 0xC2, 0x23, 0x00, 0xA0, 0x3F, 0xDD, 0x1A, 0xE1,
    0xAF, 0xC1, 0x02, 0x60, 0x1A, 0xDD, 0x48, 0x76, 0xCF, 0xA6, 0x29, 0x0B, 0xE0, 0x35, 0x41, 0x7A,
    0xE5, 0x3C, 0x93, 0x6D, 0xAA, 0x13, 0xE6, 0xBF, 0x41, 0x1C, 0xD8, 0x03, 0x80, 0x73, 0x36, 0x5F,
    0x3C, 0xAD, 0x02, 0x00, 0xC9, 0xB1, 0xD3, 0x60, 0x7D, 0x3F, 0x4F, 0xC8, 0x4D, 0x4C, 0xC9, 0x5D,
    0xE0, 0xE3, 0x6A, 0x7E, 0x1D, 0x98, 0x06, 0x74, 0x53, 0xE5, 0xC8, 0x84, 0x12, 0xDF, 0x59, 0xD0,
    0x8D, 0xA4, 0x59, 0x84, 0x1C, 0x0F, 0x45, 0xA7, 0x82, 0x36, 0xB0, 0x07, 0x9A, 0x77, 0xB5, 0x7A,
    0xD8, 0x55, 0x65, 0x01, 0x74, 0xDC, 0xE9, 0xAD, 0xD4, 0xE8, 0x03, 0xB0, 0x94, 0xFD, 0xAA, 0x6C,
    0xC5, 0x10, 0x96, 0xA8, 0x42, 0x88, 0x4E, 0x33, 0x05, 0x52, 0xFA, 0xC5, 0x02, 0x68, 0x9E, 0x09,
    0xC0, 0x21, 0x53, 0x3E, 0xCD, 0x12, 0x30, 0xEF, 0x93, 0xFF, 0x58, 0x03, 0xD0, 0x01, 0x0B, 0x40,
    0x7B, 0x07, 0xBC, 0xC7, 0xBB, 0x17, 0xCF, 0x71, 0xA2, 0x6A, 0x84, 0x5C, 0x5A, 0x72, 0x09, 0xED,
    0xF1, 0xFC, 0xFF, 0x63, 0xD7, 0x77, 0x0C, 0x97, 0xBE, 0xCA, 0xAA, 0x95, 0x3B, 0xE8, 0x54, 0x65,
    0x01, 0x94, 0x7A, 0xD3, 0xD6, 0xFF, 0xE7, 0x61, 0x6B, 0xA5, 0x2A, 0x89, 0xC0, 0xAB, 0x30, 0x1B,
    0xE2, 0xB0, 0x94, 0x1D, 0x66, 0x04, 0xCD, 0x8B, 0x06, 0xB8, 0xBE, 0x30, 0x19, 0x93, 0x9E, 0xCD,
    0x4E, 0x3F, 0x64, 0x06, 0x17, 0x43, 0x9B, 0x7B, 0xA4, 0xC0, 0xD0, 0x09, 0x69, 0x3D, 0x2E, 0xAF,
    0x4F, 0x9E, 0xD8, 0xEB, 0x58, 0x0D, 0x09, 0xF7, 0xB2, 0x00, 0xF7, 0x71, 0x1B, 0x00, 0x74, 0x9D,
    0x65, 0xD3, 0x54, 0x0B, 0x7F, 0xB4, 0x54, 0xAD, 0xDC, 0x00, 0x00, 0x91, 0xEF, 0xFF, 0x17, 0x56,
    0x42, 0x22, 0xD2, 0xCD, 0x91, 0x7A, 0x5E, 0x22, 0xFC, 0xCD, 0xEE, 0xF8, 0xF0, 0x44, 0x5D, 0x70,
    0x8B, 0x6F, 0xED, 0xBA, 0x65, 0x41, 0x6A, 0x48, 0xA8, 0x2F, 0x1B, 0x3C, 0x13, 0x01, 0x38, 0x78,
    0xF6, 0xDC, 0x22, 0xB2, 0xA0, 0x02, 0x60, 0xB3, 0x59, 0xFF, 0x3F, 0xB2, 0xC1, 0x6A, 0xE9, 0xB0,
    0xAB, 0x8A, 0x00, 0x46, 0x37, 0x94, 0xEC, 0x9E, 0xBB, 0xA7, 0x2C, 0x00, 0x6B, 0xDC, 0x30, 0x46,
    0xA1, 0x25, 0xC5, 0xCD, 0x5B, 0x20, 0x40, 0x2B, 0x02, 0x69, 0x4E, 0xAF, 0xFD, 0x25, 0x68, 0x82,
    0xE6, 0x0F, 0xC7, 0xC0, 0xB5, 0x11, 0x76, 0xDF, 0xAF, 0x0F, 0x53, 0x06, 0x07, 0x32, 0xCD, 0x5D,
    0xA1, 0x77, 0xD7, 0xFF, 0x13, 0x80, 0xE1, 0x93, 0x7A, 0x8A, 0x36, 0x1C, 0x5D, 0x02, 0xD8, 0x03,
    0x60, 0x57, 0x3B, 0x46, 0x5C, 0xE6, 0x18, 0x40, 0xE9, 0x76, 0xAD, 0xCC, 0xCD, 0xE8, 0x03, 0xB0,
    0x94, 0xA2, 0x51, 0x1D, 0x14, 0x98, 0x04, 0x08, 0x38, 0x72, 0xE9, 0xD9, 0x21, 0xDF, 0x53, 0xBB,
    0x71, 0x65, 0x32, 0x47, 0x60, 0x9E, 0x59, 0x8E, 0x7A, 0x0F, 0xF6, 0xA2, 0xF7, 0x3A, 0xE1, 0xB0,
    0x43, 0x8F, 0x35, 0x6C, 0xF3, 0xDA, 0x14, 0x18, 0x36, 0xF9, 0xCF, 0x83, 0xC7, 0x68, 0x27, 0x70,
    0xE0, 0x8C, 0xD9, 0xC5, 0x32, 0x84, 0xFC, 0x4A, 0x66, 0x8F, 0x8D, 0x6C, 0x28, 0x0D, 0x77, 0xDD,
    0x61, 0xAB, 0x56, 0xEF, 0xA0, 0x9B, 0xD9, 0x02, 0xE8, 0x9C, 0xA7, 0x1D, 0xDF, 0x24, 0x5A, 0xFF,
    0xBF, 0x80, 0x0E, 0x73, 0xD2, 0x9A, 0xC0, 0x91, 0x95, 0x7D, 0x98, 0xBD, 0xE3, 0x45, 0x44, 0x9C,
    0x02, 0xF8, 0x4B, 0x53, 0x23, 0x26, 0xC1, 0xF4, 0xD8, 0xFF, 0xA4, 0x85, 0x8A, 0x2E, 0xEE, 0x06,
    0xB8, 0x71, 0x7F, 0x77, 0x5B, 0x4F, 0x57, 0x93, 0xFB, 0xF6, 0x01, 0x7B, 0xD1, 0x7D, 0xF2, 0xAA,
    0x00, 0x13, 0x14, 0x71, 0x60, 0x25, 0xA1, 0xF3, 0xF9, 0x77, 0xD6, 0xF4, 0x25, 0xDE, 0xDF, 0xBC,
    0x55, 0xFD, 0x89, 0x19, 0x98, 0xCE, 0xC5, 0x6E, 0x05, 0x80, 0x8E, 0x59, 0x4C, 0xE3, 0x2D, 0x6E,
    0x52, 0xA9, 0x06, 0xB1, 0x59, 0x67, 0x04, 0x82, 0x7D, 0x9F, 0x2C, 0x3A, 0xED, 0x42, 0x05, 0x1C,
    0x94, 0xC0, 0xD1, 0x35, 0x8B, 0x31, 0x7B, 0xC7, 0x0B, 0x91, 0x77, 0x83, 0xE5, 0xC1, 0xC3, 0xAB,
    0x38, 0x58, 0xFC, 0x83, 0x1A, 0xBB, 0x3C, 0x50, 0x2F, 0xC2, 0xCB, 0xD9, 0xE7, 0x48, 0xAD, 0x00,
    0x5F, 0xF8, 0x01, 0x5F, 0xE0, 0x95, 0xD1, 0x3C, 0xEE, 0x63, 0x32, 0x52, 0xF5, 0xE6, 0x05, 0x27,
    0xC5, 0x2D, 0xBB, 0xDC, 0x8D, 0xC4, 0xD8, 0x5A, 0x79, 0x8B, 0x40, 0x36, 0x13, 0xEF, 0x6C, 0x57,
    0x8B, 0xB2, 0x11, 0x80, 0x66, 0x1A, 0x55, 0x64, 0xF7, 0xDE, 0x63, 0x97, 0x08, 0x58, 0xED, 0xAA,
    0x3F, 0x8A, 0x16, 0x6C, 0x28, 0x94, 0x46, 0x8C, 0x9B, 0x2C, 0x23, 0xAB, 0xFA, 0x60, 0x1D, 0x1E,
    0x46, 0xCF, 0x73, 0x7B, 0x23, 0xC2, 0x4D, 0x11, 0x2A, 0x28, 0xE2, 0xF5, 0xB6, 0x73, 0xD8, 0x73,
    0x8A, 0x82, 0xE0, 0x58, 0x24, 0xDF, 0x7B, 0x97, 0x10, 0xD0, 0xFC, 0x81, 0xFC, 0x01, 0xA3, 0x74,
    0x54, 0xC0, 0x4A, 0x78, 0xF3, 0xFA, 0x8B, 0x0A, 0xA2, 0x7C, 0x28, 0xCA, 0x82, 0x04, 0x60, 0x0F,
    0x69, 0x7E, 0x16, 0x00, 0x86, 0x37, 0x58, 0x3A, 0x97, 0x04, 0x50, 0xBA, 0x03, 0x34, 0xE5, 0x58,
    0x2B, 0x0B, 0x01, 0x2C, 0xA3, 0xC4, 0x94, 0x9F, 0x22, 0x0A, 0x43, 0x9C, 0x04, 0x8E, 0xFE, 0xD6,
    0x0A, 0xD0, 0xA4, 0x8D, 0x19, 0xBB, 0xF7, 0x07, 0x16, 0xA6, 0xC5, 0x97, 0x95, 0xB0, 0x44, 0x08,
    0xAB, 0x56, 0x7C, 0xD1, 0x65, 0xBB, 0x14, 0xE8, 0xC7, 0x18, 0x01, 0x20, 0x3E, 0xCD, 0x47, 0x60,
    0xB0, 0x29, 0x02, 0xE2, 0x12, 0xC1, 0x5B, 0xD7, 0xAD, 0xC2, 0xC8, 0xBC, 0x9E, 0x02, 0x8D, 0xC1,
    0xE0, 0x26, 0x66, 0x00, 0x80, 0xA1, 0x63, 0x1B, 0x3B, 0x86, 0xE9, 0x0B, 0xAC, 0xB8, 0x05, 0xEB,
    0xFF, 0x6B, 0x22, 0x80, 0xAE, 0xF9, 0xDA, 0x9D, 0x9B, 0x7C, 0x0F, 0x4C, 0xFE, 0x7F, 0x38, 0x80,
    0x58, 0xE8, 0x28, 0x60, 0x4C, 0x90, 0x8F, 0x5C, 0xBD, 0x0A, 0xF6, 0x23, 0xBB, 0xD0, 0xFD, 0xE4,
    0xAB, 0x91, 0x77, 0x0B, 0x96, 0xEF, 0x90, 0xB3, 0x2E, 0x8E, 0x97, 0x55, 0xA5, 0x58, 0x9F, 0x52,
    0xE2, 0x7B, 0xFE, 0xA6, 0xA0, 0x6E, 0x2D, 0xE0, 0xA3, 0x67, 0xCD, 0xC2, 0xD8, 0x15, 0x4B, 0x31,
    0xDE, 0xDB, 0x59, 0xF0, 0x31, 0xC8, 0xDB, 0xCD, 0x83, 0xA6, 0xD7, 0xFF, 0xAB, 0x33, 0x06, 0xE0,
    0xF8, 0xFF, 0xAE, 0x53, 0xE0, 0x13, 0xC0, 0xF4, 0x30, 0x83, 0xA3, 0xA9, 0xA9, 0xC3, 0x6B, 0x97,
    0x62, 0x64, 0xED, 0x12, 0xF4, 0x3C, 0xFA, 0x3C, 0xBA, 0x9E, 0xDA, 0x03, 0x65, 0x87, 0xB7, 0x9E,
    0x48, 0x5E, 0xF5, 0x2C, 0x2E, 0x41, 0xAA, 0x13, 0x10, 0x8A, 0xCC, 0x05, 0xC4, 0x9C, 0xE2, 0xA6,
    0x82, 0xBF, 0xC4, 0xC7, 0xFF, 0xEB, 0x6A, 0xFF, 0xE3, 0xA7, 0xCD, 0xC1, 0xD4, 0x9A, 0x73, 0x30,
    0xB2, 0x60, 0x66, 0xE0, 0x5B, 0x54, 0xC4, 0xE1, 0x66, 0xF6, 0xFF, 0xA3, 0x1D, 0x01, 0x99, 0x6A,
    0x0B, 0x37, 0x57, 0x6A, 0x2B, 0x01, 0xC4, 0x33, 0xEF, 0xB1, 0x2D, 0x00, 0x3B, 0xC9, 0xAB, 0xFF,
    0x07, 0x15, 0xBE, 0xAB, 0xD3, 0xC3, 0x4E, 0x4D, 0x2C, 0x15, 0xCA, 0x0C, 0xD2, 0x8C, 0xD2, 0xE4,
    0x14, 0x3A, 0x26, 0x26, 0xA1, 0x6C, 0x67, 0xED, 0x00, 0x99, 0xBA, 0xD5, 0xD1, 0xC2, 0x96, 0x82,
    0xB8, 0xF9, 0x5F, 0xD6, 0x6D, 0xE2, 0x70, 0xEA, 0x2E, 0xDC, 0x62, 0x9F, 0x44, 0xCE, 0x61, 0x11,
    0xA6, 0x3A, 0x4A, 0x98, 0xE8, 0xEE, 0x8C, 0xDD, 0x20, 0x2E, 0x1C, 0xF1, 0x06, 0x0B, 0xE8, 0x62,
    0x37, 0xC0, 0x2B, 0x8F, 0xAD, 0x2F, 0xB5, 0xA4, 0xFE, 0x5F, 0x6D, 0x16, 0x80, 0xBF, 0x46, 0xA3,
    0x0F, 0xC0, 0x92, 0xE9, 0xAB, 0xEA, 0x08, 0x49, 0x55, 0xFD, 0x4C, 0xB8, 0x13, 0x6C, 0x11, 0x26,
    0xAC, 0x4E, 0x4C, 0x74, 0x77, 0x89, 0xF9, 0xDF, 0x52, 0xE2, 0x48, 0x16, 0x71, 0x2E, 0xF6, 0x10,
    0x74, 0xA3, 0x22, 0x43, 0xC7, 0xD6, 0x97, 0xDA, 0xE6, 0xFF, 0x03, 0x19, 0x12, 0x81, 0x7A, 0xEF,
    0xB5, 0x5D, 0x6E, 0x0E, 0xE6, 0xFF, 0x4F, 0x53, 0x55, 0x67, 0xC2, 0x4D, 0x44, 0x08, 0x95, 0x98,
    0x0D, 0x3F, 0x11, 0xB4, 0xD4, 0x36, 0xA5, 0x94, 0xA3, 0xD8, 0x43, 0x2C, 0xB8, 0xFF, 0x5F, 0xEF,
    0x92, 0xA9, 0xB6, 0x5D, 0x50, 0x35, 0x31, 0x80, 0x75, 0xE1, 0x2D, 0x34, 0x31, 0xFD, 0x12, 0xE6,
    0x29, 0x18, 0x0F, 0xC8, 0xF5, 0x1E, 0xF2, 0xEF, 0x1E, 0x12, 0xE0, 0xAA, 0xDF, 0xCA, 0x39, 0xA1,
    0x19, 0xFF, 0x9F, 0xFC, 0xFA, 0xFF, 0xC3, 0xFA, 0xC7, 0x39, 0x68, 0x56, 0x99, 0x18, 0x40, 0xEF,
    0xBD, 0xB6, 0x32, 0x9B, 0x15, 0xF6, 0x13, 0x53, 0x60, 0x03, 0x90, 0xB8, 0x9F, 0x57, 0x7C, 0x8D,
    0x93, 0x4D, 0xDE, 0xC5, 0x0D, 0x68, 0xC3, 0xAD, 0xE1, 0x82, 0xDE, 0x87, 0x70, 0xA0, 0xD3, 0x5D,
    0x41, 0xBB, 0x1B, 0xC0, 0xCA, 0x63, 0xD7, 0x95, 0x86, 0xFD, 0x55, 0x0E, 0x39, 0xB3, 0x00, 0xAC,
    0xDB, 0xB4, 0xB2, 0xFF, 0x23, 0x69, 0x60, 0xAA, 0x0F, 0xC0, 0x52, 0x73, 0x31, 0x14, 0x2A, 0xA5,
    0x15, 0xFE, 0xDF, 0xBB, 0x6F, 0x50, 0x0A, 0xDA, 0xDA, 0xE9, 0xF9, 0xBF, 0x0F, 0xB1, 0xC9, 0x4F,
    0x37, 0x2B, 0x6A, 0xE8, 0xD8, 0x75, 0xD6, 0x30, 0x98, 0x15, 0xDA, 0xE4, 0xFF, 0x57, 0x8C, 0x01,
    0x74, 0x9D, 0xA8, 0x5D, 0xD1, 0xEE, 0x07, 0xD0, 0x4B, 0x7E, 0xF1, 0x95, 0x48, 0xE7, 0x8B, 0x38,
    0x08, 0x04, 0x59, 0x58, 0x2B, 0x30, 0xED, 0xB9, 0x0D, 0x00, 0x66, 0x79, 0x31, 0xB6, 0x3C, 0xC6,
    0x00, 0xFC, 0xF9, 0xAD, 0x75, 0x86, 0xBE, 0x12, 0xAA, 0x61, 0x8B, 0xF0, 0x0B, 0x04, 0xD9, 0xB9,
    0x80, 0x2C, 0x22, 0xB6, 0x61, 0xEA, 0xFF, 0x1F, 0xBB, 0xD6, 0xE2, 0x7C, 0x12, 0x80, 0x9B, 0xFF,
    0x7F, 0xDF, 0x54, 0x09, 0xC0, 0x6A, 0x0A, 0x98, 0xFF, 0x9E, 0xC5, 0x2F, 0x8E, 0xB0, 0x40, 0x90,
    0x4D, 0xF2, 0x29, 0xB4, 0x81, 0xEE, 0x1E, 0x80, 0x9F, 0xC9, 0x43, 0x18, 0x23, 0xD5, 0x05, 0x50,
    0xB7, 0xB1, 0x2B, 0xE7, 0x8B, 0x00, 0x2C, 0x13, 0x75, 0x2F, 0x10, 0xD4, 0xED, 0x05, 0xB8, 0xBE,
    0xFE, 0xD0, 0xD1, 0x6B, 0xAD, 0x11, 0xFA, 0x02, 0xAB, 0x76, 0x24, 0xFF, 0x64, 0x22, 0x00, 0xBD,
    0x6F, 0xAB, 0x5B, 0xA1, 0xA9, 0x9F, 0xBC, 0xFC, 0x7F, 0xA2, 0xE4, 0xE5, 0xBF, 0x02, 0x81, 0x20,
    0x5D, 0xF8, 0x63, 0x9E, 0xF3, 0xF6, 0x4A, 0xF2, 0xD7, 0x76, 0x02, 0x98, 0xB9, 0xEA, 0x72, 0xB7,
    0xD5, 0x6E, 0xFD, 0x3F, 0x1D, 0x0F, 0xF6, 0x93, 0x90, 0x80, 0x40, 0x90, 0x26, 0xF8, 0x61, 0xE1,
    0x37, 0xF3, 0xFF, 0xD0, 0x30, 0xF5, 0xFF, 0xF9, 0x73, 0xD0, 0xED, 0x6E, 0x66, 0x6A, 0x0C, 0x60,
    0xF8, 0x9A, 0x92, 0x3D, 0xF3, 0xBE, 0x29, 0x8B, 0x4C, 0xFD, 0x3F, 0x80, 0x54, 0xAA, 0x65, 0x23,
    0x24, 0x20, 0x10, 0x24, 0x20, 0x34, 0x5F, 0xEE, 0xAE, 0x60, 0x7E, 0x05, 0x6D, 0xAA, 0xFF, 0x97,
    0xDD, 0x02, 0xF8, 0xDF, 0x1C, 0xAE, 0xFF, 0x47, 0x61, 0x5D, 0x2F, 0x49, 0xB1, 0x02, 0x41, 0x55,
    0xC2, 0x0F, 0xC0, 0xDD, 0x04, 0x88, 0x87, 0x8E, 0x5E, 0xA3, 0x86, 0xE9, 0x4B, 0xED, 0xF7, 0xFF,
    0x53, 0x09, 0x60, 0xE6, 0x62, 0x6F, 0x6E, 0xB2, 0x9F, 0x02, 0xF9, 0xFF, 0xA1, 0xD4, 0x78, 0x81,
    0x40, 0x50, 0x85, 0x1B, 0xE0, 0x6D, 0x09, 0xB2, 0x0D, 0x00, 0x66, 0x2F, 0xD1, 0xB9, 0x90, 0xA2,
    0x52, 0x6A, 0xDC, 0x02, 0x7E, 0xFD, 0x7F, 0xF2, 0x97, 0x68, 0x23, 0x16, 0x00, 0x94, 0xA9, 0x40,
    0x81, 0x20, 0x22, 0x3C, 0x89, 0x5B, 0x92, 0x98, 0xF5, 0xFF, 0xCE, 0xFC, 0xFF, 0x91, 0x6B, 0x14,
    0xE7, 0x94, 0x00, 0x98, 0x8E, 0x5D, 0x43, 0x36, 0x7D, 0x85, 0x4B, 0x04, 0x7B, 0x6D, 0x88, 0x13,
    0x92, 0xE6, 0xFE, 0xC5, 0x1A, 0x10, 0x08, 0x92, 0x4D, 0x7F, 0x5F, 0x3E, 0xDC, 0x4D, 0x8E, 0xF6,
    0x00, 0x78, 0x36, 0x4F, 0xAA, 0x33, 0x46, 0x00, 0xF4, 0x65, 0x10, 0x7F, 0x1A, 0x3C, 0xE7, 0x3C,
    0x7B, 0x11, 0xC8, 0xE4, 0xFF, 0x73, 0x99, 0xC4, 0x3F, 0xB1, 0x00, 0x04, 0x82, 0x14, 0x65, 0xE8,
    0x95, 0x40, 0x31, 0x45, 0x0D, 0x78, 0xE8, 0xC8, 0xEF, 0x97, 0x86, 0xD5, 0xFF, 0x61, 0xA5, 0xDB,
    0x98, 0xFF, 0x5F, 0x96, 0x00, 0x66, 0x9F, 0x3B, 0x45, 0x47, 0x1C, 0xF3, 0xBF, 0x1F, 0xEE, 0xFC,
    0x3F, 0x25, 0xC4, 0x0A, 0xDC, 0xBA, 0x86, 0x24, 0x26, 0x80, 0x40, 0xE0, 0x09, 0x45, 0xC2, 0x22,
    0x59, 0xF2, 0x69, 0xC0, 0xC9, 0xFF, 0x3F, 0xDB, 0xA6, 0x23, 0x39, 0x69, 0x71, 0xDC, 0x02, 0x30,
    0x17, 0xA0, 0xC8, 0xAB, 0xFF, 0xC7, 0x08, 0x2F, 0x00, 0x44, 0xD8, 0x1D, 0x60, 0xF1, 0x03, 0x04,
    0x02, 0x70, 0x62, 0x9D, 0x6C, 0xF6, 0xEA, 0xFF, 0x91, 0xCD, 0x66, 0xFD, 0xFF, 0x91, 0x8F, 0x5A,
    0xB9, 0xB1, 0x9B, 0x4B, 0x51, 0xFF, 0xFF, 0x9D, 0x6B, 0xC8, 0xDE, 0xC0, 0x6C, 0x6D, 0xF9, 0x89,
    0xBD, 0x26, 0x35, 0x9C, 0x11, 0x33, 0x79, 0xC4, 0x0F, 0x10, 0x08, 0xE2, 0x94, 0x40, 0x66, 0xFA,
    0x1F, 0xC4, 0x6D, 0xDC, 0xFF, 0x2F, 0x3B, 0x01, 0xFC, 0x25, 0x08, 0x9F, 0x02, 0x3F, 0xF2, 0x33,
    0xBB, 0xCF, 0x52, 0x8E, 0xFF, 0xCF, 0x4C, 0x2A, 0x58, 0x02, 0x48, 0x44, 0x5D, 0x20, 0xC8, 0x1E,
    0x13, 0x60, 0x76, 0xB6, 0x33, 0x65, 0x60, 0xE8, 0xAD, 0x0F, 0x97, 0x86, 0xE9, 0x2F, 0xDA, 0x57,
    0xFF, 0xAF, 0x32, 0x01, 0xFC, 0x09, 0x08, 0x9F, 0x02, 0x2C, 0x45, 0xFD, 0x8A, 0xD1, 0xA3, 0x19,
    0x9A, 0x09, 0xCA, 0x29, 0x7E, 0x4B, 0x10, 0x7D, 0x2F, 0x10, 0x64, 0x17, 0x7E, 0xC7, 0xA6, 0xF6,
    0xFC, 0x80, 0xED, 0x00, 0xC0, 0xAB, 0x1F, 0x6A, 0x4B, 0xFD, 0xFF, 0x4C, 0x04, 0x30, 0xEB, 0x47,
    0x8C, 0x63, 0xC6, 0xFF, 0x37, 0x42, 0xAE, 0x01, 0x28, 0x9D, 0x22, 0xF8, 0x42, 0x04, 0x02, 0x41,
    0xBA, 0xF0, 0x1B, 0x58, 0x4E, 0x51, 0x79, 0x7E, 0x04, 0x00, 0x70, 0xC5, 0x15, 0x3A, 0x4F, 0x4D,
    0x0D, 0x11, 0xC0, 0xB1, 0xEB, 0x95, 0x7D, 0xED, 0x26, 0xB6, 0x9E, 0x20, 0xBD, 0x9A, 0x09, 0x20,
    0x0D, 0xE5, 0x16, 0xC8, 0x64, 0x21, 0x01, 0x81, 0x20, 0x9B, 0xDC, 0xFB, 0x5B, 0x66, 0x6A, 0x00,
    0x8A, 0x81, 0x57, 0x38, 0x87, 0xFE, 0x7F, 0x98, 0x00, 0x3E, 0xCF, 0x0A, 0x7F, 0x4E, 0xFA, 0xE9,
    0x79, 0xBA, 0x4F, 0x31, 0x96, 0x31, 0x00, 0x56, 0xDE, 0xDE, 0x17, 0xA9, 0x04, 0x20, 0x10, 0x08,
    0x52, 0xCC, 0x7F, 0xF3, 0x1F, 0x03, 0x8F, 0xBD, 0xF6, 0x6F, 0xDA, 0x5F, 0xFF, 0xAF, 0x2C, 0x01,
    0x5C, 0xB7, 0x14, 0x74, 0x0F, 0x00, 0x8B, 0xD0, 0xCF, 0x40, 0x0F, 0x03, 0x5A, 0x03, 0x8A, 0x8D,
    0xF6, 0x17, 0x02, 0x10, 0x08, 0xAA, 0x25, 0x00, 0x2F, 0x11, 0x68, 0x1B, 0x00, 0x9C, 0xFA, 0x53,
    0x4D, 0x7B, 0x73, 0xD6, 0xD4, 0x58, 0x1E, 0x80, 0x22, 0xAC, 0x63, 0x02, 0x98, 0xFD, 0xF9, 0x7F,
    0x46, 0x85, 0xE9, 0x40, 0x81, 0x40, 0x10, 0x21, 0x00, 0x06, 0x9B, 0xFC, 0x7F, 0x76, 0x4A, 0xEA,
    0x63, 0xEF, 0x07, 0x55, 0xEE, 0x44, 0xC7, 0x10, 0x00, 0xD3, 0x3D, 0x1B, 0xA0, 0xC1, 0x4C, 0xEA,
    0x21, 0x7D, 0x31, 0x47, 0x7C, 0x7E, 0x0E, 0xED, 0xEE, 0x9A, 0x9C, 0xF4, 0x23, 0xA4, 0x20, 0x78,
    0x77, 0x82, 0x53, 0x02, 0x01, 0xD0, 0xEC, 0xAC, 0xB6, 0xDD, 0xC3, 0xC0, 0x33, 0x79, 0x15, 0x93,
    0x92, 0xD7, 0x2C, 0x22, 0x5E, 0xF5, 0xB0, 0x9E, 0xCF, 0x44, 0x67, 0x99, 0xE8, 0x05, 0x91, 0x11,
    0x7E, 0x76, 0x37, 0x6F, 0x64, 0xC9, 0x03, 0x10, 0x08, 0xE2, 0x12, 0x1F, 0x4D, 0x01, 0xF6, 0x52,
    0x64, 0xC1, 0xC0, 0xD0, 0xF3, 0x57, 0x5A, 0x23, 0xF8, 0x62, 0xFE, 0xFC, 0x7F, 0x9F, 0x00, 0x6E,
    0x75, 0xAE, 0x42, 0x01, 0x27, 0x30, 0x61, 0x1E, 0xC3, 0x29, 0x5D, 0x1A, 0x34, 0xFF, 0x39, 0x5D,
    0xF9, 0x0B, 0x04, 0x82, 0x04, 0x15, 0x6F, 0x1E, 0x6F, 0x07, 0x80, 0xF7, 0x5F, 0xB6, 0x45, 0x6D,
    0xC9, 0xD1, 0xFC, 0x7F, 0xD8, 0x60, 0x31, 0xD1, 0xC9, 0x4B, 0x1E, 0xD6, 0xAB, 0x18, 0x18, 0x02,
    0xC3, 0x62, 0x80, 0x99, 0x0D, 0x09, 0xB8, 0x7B, 0x99, 0x0A, 0x03, 0x08, 0x04, 0x15, 0x9C, 0x5F,
    0x47, 0xF1, 0x1B, 0x9B, 0xC0, 0x66, 0xE0, 0xB2, 0x67, 0x7E, 0xCB, 0x7A, 0x34, 0x8F, 0x33, 0x00,
    0x81, 0x18, 0x80, 0x61, 0x03, 0x82, 0xA2, 0xA4, 0x1A, 0x26, 0xE4, 0x93, 0x80, 0x40, 0x20, 0x48,
    0x10, 0xFE, 0xF0, 0x2A, 0x40, 0x2F, 0xFF, 0x9F, 0x39, 0x5F, 0xEB, 0xFF, 0xCB, 0x13, 0x00, 0x30,
    0x0E, 0xC0, 0x86, 0x43, 0x04, 0x9E, 0xFF, 0x0F, 0xF8, 0x81, 0x40, 0x81, 0x40, 0xDC, 0x7E, 0xAE,
    0x44, 0x08, 0x9E, 0xFF, 0xFF, 0xF8, 0xFB, 0xAD, 0xE1, 0x3F, 0x67, 0x56, 0x9F, 0xCF, 0xA1, 0xF6,
    0x0F, 0xC6, 0x00, 0x00, 0x00, 0x8A, 0x70, 0x14, 0xC0, 0x30, 0xE0, 0xC4, 0x01, 0x62, 0x32, 0x4F,
    0xB2, 0xF4, 0x57, 0x20, 0x5A, 0x3F, 0xA3, 0x63, 0x0D, 0x66, 0xC7, 0xFF, 0xDF, 0xF2, 0xD0, 0xD6,
    0x5C, 0xE5, 0xFF, 0x27, 0x11, 0x00, 0x63, 0x10, 0x20, 0xC2, 0x41, 0x00, 0xFB, 0x01, 0xCC, 0x23,
    0x77, 0xA1, 0x7F, 0xCC, 0xFC, 0x17, 0x33, 0x40, 0x20, 0x48, 0x25, 0x06, 0x47, 0xF8, 0x15, 0x00,
    0x9B, 0x4D, 0xFD, 0xFF, 0xF7, 0x5D, 0xF1, 0x5E, 0xBD, 0x25, 0xA7, 0xAD, 0x2E, 0x19, 0xE7, 0x9F,
    0x3F, 0xC7, 0xAC, 0xBE, 0x48, 0x34, 0x76, 0xD9, 0x2F, 0xF5, 0x6F, 0x00, 0x2C, 0x09, 0x49, 0xBA,
    0x98, 0xFF, 0x02, 0x41, 0x26, 0xCD, 0xCF, 0xDE, 0xFE, 0x7F, 0xD8, 0xE3, 0xE6, 0xFF, 0xFF, 0xAF,
    0x1C, 0x4B, 0x8F, 0x17, 0x03, 0x78, 0xD5, 0xAD, 0xF8, 0x4D, 0xD8, 0x4E, 0x84, 0xDF, 0x8F, 0x29,
    0x7B, 0x21, 0x01, 0x81, 0x20, 0x4B, 0x4C, 0xC0, 0x5D, 0x3E, 0xF3, 0xE8, 0xF6, 0xB5, 0xF9, 0xCC,
    0xFF, 0x4F, 0x24, 0x80, 0x33, 0x8D, 0x78, 0x2B, 0xC2, 0x2F, 0x88, 0x30, 0x01, 0xA0, 0x13, 0x04,
    0x76, 0xE7, 0xFE, 0x64, 0x3F, 0x00, 0x81, 0x20, 0x53, 0x54, 0x80, 0xCC, 0x14, 0xE0, 0xCF, 0x00,
    0xE0, 0x3F, 0x30, 0xE8, 0xAF, 0xF3, 0x6D, 0xB4, 0x84, 0xB8, 0x8B, 0x00, 0xD0, 0xFB, 0x1F, 0xE5,
    0xCD, 0x44, 0x78, 0x9F, 0x09, 0x5C, 0x58, 0x24, 0xAE, 0xBF, 0x40, 0x50, 0x96, 0x02, 0x02, 0xCB,
    0x7F, 0x89, 0x81, 0x03, 0x00, 0x56, 0x6C, 0x59, 0x6D, 0x1D, 0x04, 0x33, 0xE5, 0x61, 0x07, 0xA0,
    0x8A, 0x16, 0x00, 0x00, 0xDC, 0xA0, 0xA1, 0xEE, 0xB2, 0xC8, 0x56, 0x8F, 0xDA, 0xB7, 0x81, 0xF0,
    0x7E, 0x6F, 0x83, 0x90, 0xC8, 0x26, 0xA0, 0xD3, 0x77, 0x4F, 0x10, 0xA9, 0x79, 0x2E, 0xA8, 0xCB,
    0x0A, 0x60, 0x00, 0x8A, 0x19, 0xFF, 0xF0, 0xE0, 0xA5, 0xD6, 0x41, 0x13, 0x57, 0xD3, 0x79, 0x6E,
    0x77, 0x88, 0x00, 0xEE, 0x52, 0xCE, 0x82, 0x20, 0x1A, 0xD2, 0xF7, 0x11, 0xE1, 0x71, 0x02, 0x2E,
    0x02, 0x60, 0x13, 0xD8, 0x32, 0x34, 0x90, 0xC5, 0x04, 0xAA, 0x52, 0xC8, 0xD2, 0xCE, 0x44, 0xF5,
    0xDD, 0x8A, 0x86, 0xB4, 0x89, 0x9A, 0x70, 0x4E, 0x21, 0x96, 0x7C, 0xF7, 0x4D, 0xB5, 0xF7, 0xDC,
    0x2C, 0xF9, 0x25, 0x68, 0x38, 0x99, 0xB3, 0xEF, 0x10, 0xE1, 0x1B, 0x00, 0x93, 0x55, 0x80, 0x3B,
    0x11, 0x5E, 0x0E, 0x4C, 0xC4, 0x1F, 0xFD, 0x99, 0xB6, 0xEE, 0xFF, 0x5D, 0x6B, 0xEC, 0xAA, 0xC7,
    0xEC, 0xCF, 0x12, 0xF0, 0x33, 0xA3, 0xFC, 0x19, 0x60, 0xA2, 0x32, 0x37, 0xAF, 0x62, 0xA6, 0xA0,
    0xC4, 0x0F, 0x04, 0x45, 0x71, 0xE6, 0x89, 0xAB, 0xFC, 0x82, 0x13, 0xFD, 0x67, 0xA0, 0x44, 0xC0,
    0x57, 0x7E, 0x71, 0x89, 0xF5, 0xF2, 0x47, 0xFE, 0x45, 0x5B, 0x9F, 0x27, 0x65, 0x17, 0x92, 0x8A,
    0x3F, 0xF2, 0x0B, 0x6D, 0xFD, 0xE3, 0x55, 0xCA, 0xFE, 0x9D, 0x5F, 0xD9, 0xDF, 0x22, 0xC2, 0x27,
    0x09, 0x98, 0x72, 0xC9, 0x82, 0x1A, 0x26, 0xD5, 0x94, 0x91, 0xF5, 0xA9, 0xEA, 0x9B, 0x91, 0x2F,
    0x17, 0x80, 0x1A, 0x7C, 0xBE, 0xE9, 0x6A, 0x09, 0x70, 0x81, 0x38, 0x82, 0xA3, 0xAD, 0xB6, 0x19,
    0xB0, 0xC0, 0xF8, 0x25, 0x03, 0xBF, 0xBD, 0xE6, 0x22, 0x35, 0xF1, 0x79, 0x80, 0xF3, 0xEC, 0xFB,
    0x27, 0x5B, 0x00, 0x06, 0xF7, 0x5F, 0x49, 0x9A, 0x06, 0x58, 0x29, 0xD2, 0xFF, 0x03, 0x84, 0x8B,
    0x08, 0x58, 0x93, 0x4C, 0x02, 0x5C, 0x07, 0x11, 0x70, 0x0B, 0x05, 0x1B, 0x6D, 0xFC, 0x2D, 0x11,
    0xFA, 0xE9, 0xD3, 0x37, 0x1C, 0x6B, 0x35, 0x1B, 0xE1, 0x27, 0xE0, 0x00, 0x03, 0x7F, 0xF8, 0xF3,
    0x8B, 0xAC, 0xB1, 0xB5, 0x9C, 0x8F, 0xAD, 0xBF, 0xEB, 0x73, 0xC6, 0x06, 0x58, 0x61, 0x90, 0xF4,
    0xEF, 0xFD, 0xDA, 0x5E, 0x08, 0xC2, 0xCF, 0x09, 0x38, 0x1F, 0xC0, 0x14, 0x05, 0x48, 0x83, 0x32,
    0x9C, 0x4E, 0x2C, 0x7F, 0xC1, 0x74, 0x20, 0xAA, 0xA4, 0x8A, 0x58, 0xEC, 0x6B, 0xFE, 0x61, 0x06,
    0x3E, 0xFC, 0xD3, 0x55, 0xD6, 0x43, 0xD7, 0xFE, 0x33, 0x5B, 0xF7, 0xFE, 0x1E, 0xD9, 0x45, 0xB9,
    0xB2, 0xB2, 0xF2, 0xE9, 0x2E, 0x62, 0xF8, 0xD0, 0x13, 0xF6, 0x62, 0x22, 0xDC, 0x0B, 0x60, 0x05,
    0x39, 0x24, 0x60, 0x21, 0x21, 0x35, 0x80, 0x32, 0xFE, 0x5C, 0xB5, 0x61, 0x96, 0xEA, 0x82, 0x8F,
    0x8D, 0x70, 0x27, 0x1A, 0xA5, 0xA5, 0xA8, 0xE9, 0xE7, 0xA5, 0x34, 0x8F, 0x34, 0xD7, 0x86, 0x37,
    0x35, 0xB1, 0xCF, 0x9B, 0xAC, 0xFF, 0x09, 0x60, 0x66, 0x66, 0x67, 0xAB, 0xEF, 0x12, 0x03, 0x6F,
    0x33, 0xE3, 0x86, 0x9F, 0xAC, 0x2C, 0xFD, 0xE2, 0xDA, 0x9F, 0xB2, 0x75, 0xEF, 0x07, 0x8B, 0x23,
    0xFC, 0x99, 0x24, 0xC2, 0x25, 0x81, 0x8F, 0x3C, 0x69, 0x9F, 0x02, 0xE0, 0xBB, 0x44, 0xF8, 0x90,
    0xF9, 0x92, 0x4D, 0xF0, 0x97, 0x0F, 0x57, 0x3A, 0x19, 0x35, 0xA3, 0x89, 0xC4, 0xB1, 0xB1, 0xC2,
    0x0D, 0xFF, 0x7D, 0x41, 0xA3, 0x69, 0x92, 0x0A, 0x7A, 0x4D, 0xEC, 0x94, 0xCA, 0xD4, 0x00, 0x2C,
    0x53, 0x27, 0xE3, 0x49, 0x06, 0x6E, 0xFE, 0xC7, 0x0B, 0x4B, 0x8F, 0xAF, 0xDF, 0xC7, 0xD6, 0xDD,
    0xA7, 0x14, 0x4B, 0xF8, 0x33, 0xDF, 0x0B, 0x97, 0x04, 0xFE, 0x8C, 0x59, 0x3D, 0xF5, 0xB4, 0xFE,
    0xAF, 0x44, 0xF8, 0x1C, 0x01, 0xF3, 0xCC, 0x09, 0x6C, 0x00, 0x44, 0xCE, 0x2C, 0x21, 0x45, 0x93,
    0x86, 0xA8, 0xA1, 0xAD, 0xCA, 0x60, 0x3B, 0x34, 0xD2, 0x00, 0xE0, 0x84, 0xEF, 0x73, 0x1B, 0xEE,
    0x06, 0xD7, 0x70, 0x1D, 0x5C, 0xAF, 0x25, 0x95, 0xA1, 0xAD, 0x9C, 0xFD, 0x7C, 0xD4, 0x8A, 0x91,
    0xCC, 0x35, 0x7C, 0x86, 0xCA, 0x5C, 0x83, 0xEF, 0xF2, 0xB3, 0x93, 0xE3, 0xCF, 0x25, 0x53, 0x23,
    0x63, 0x8A, 0x19, 0x7F, 0xAD, 0x81, 0xFF, 0x79, 0xFF, 0x8A, 0xD2, 0xE1, 0x6B, 0x1F, 0xD0, 0xD6,
    0xBD, 0x57, 0xAA, 0xC2, 0x09, 0x7F, 0x75, 0xF7, 0xC5, 0xC4, 0x04, 0x00, 0xE0, 0x9A, 0xA7, 0xED,
    0xF3, 0x09, 0xF8, 0x14, 0x11, 0x6E, 0x20, 0x60, 0x96, 0x97, 0x30, 0xE4, 0xCC, 0x85, 0x26, 0x56,
    0x0F, 0xAB, 0xD6, 0xE8, 0xAB, 0x76, 0xD7, 0x71, 0xCE, 0x3A, 0x92, 0x29, 0xC3, 0xB8, 0xE1, 0x32,
    0x5F, 0xAD, 0xC0, 0x41, 0x5C, 0xE7, 0x9D, 0xA0, 0x2C, 0x1D, 0x54, 0x23, 0x91, 0x35, 0x6A, 0x8E,
    0x83, 0x6B, 0xF1, 0xE3, 0x9A, 0x69, 0x19, 0x44, 0x7C, 0x1A, 0x2E, 0x77, 0xDF, 0xDC, 0x8F, 0x55,
    0xEA, 0x4F, 0xFF, 0x3C, 0x56, 0x20, 0x0A, 0xC0, 0x0C, 0xFC, 0x33, 0x33, 0xBE, 0x72, 0xCF, 0xF2,
    0xD2, 0xD6, 0xA0, 0x72, 0x2C, 0xAA, 0xE5, 0x56, 0xAD, 0x98, 0xD1, 0x8D, 0x6F, 0xB0, 0xFA, 0xC1,
    0xE9, 0x0E, 0xDB, 0xAD, 0x7F, 0xC6, 0x3E, 0x9F, 0x08, 0x1B, 0x09, 0xF8, 0x90, 0x89, 0x0F, 0x74,
    0x97, 0x8D, 0x0B, 0x50, 0x6D, 0x83, 0x90, 0x52, 0x9E, 0xD4, 0x53, 0xA5, 0x88, 0xCC, 0x32, 0x67,
    0x6A, 0x46, 0xB5, 0x23, 0xAE, 0xA0, 0xBC, 0xA9, 0x36, 0x82, 0xA9, 0x46, 0xB3, 0x52, 0x46, 0xCD,
    0xC8, 0xB5, 0x5D, 0x56, 0xDB, 0x14, 0x79, 0x3D, 0x56, 0x0C, 0x95, 0x37, 0xEF, 0x93, 0x09, 0x80,
    0x61, 0x03, 0xFC, 0x3C, 0x03, 0xFF, 0x0A, 0xE0, 0x07, 0x3F, 0xBA, 0xA0, 0xB4, 0xD3, 0x13, 0xFC,
    0x82, 0x4C, 0xF5, 0x35, 0x9C, 0x74, 0x07, 0x06, 0x58, 0x4D, 0xDE, 0x0A, 0x7C, 0xC9, 0x65, 0x3E,
    0x66, 0xBA, 0xFE, 0x37, 0x7A, 0x09, 0x80, 0x0B, 0xC9, 0x59, 0x4A, 0x7C, 0x26, 0x31, 0xE6, 0x00,
    0x6C, 0xF9, 0x3F, 0x94, 0xAE, 0xE2, 0xAA, 0xF2, 0xDB, 0x2B, 0xB0, 0x7D, 0xE8, 0x8C, 0x8C, 0xB2,
    0x11, 0x8A, 0x6A, 0x2D, 0xFA, 0xCA, 0x56, 0x4C, 0xB4, 0x41, 0x54, 0xF5, 0x49, 0xA8, 0x0D, 0x37,
    0x96, 0xAB, 0xB4, 0x34, 0xB8, 0x66, 0x8A, 0xA0, 0x96, 0x5C, 0x7B, 0x16, 0xA2, 0xE4, 0x94, 0x0B,
    0x36, 0xCB, 0x79, 0x87, 0x01, 0xEC, 0x05, 0xF0, 0x3C, 0x33, 0x9E, 0x04, 0xF8, 0x99, 0x1F, 0x2E,
    0x2B, 0x8D, 0xB9, 0x63, 0x7D, 0x00, 0xA0, 0xC1, 0x02, 0x6B, 0xFD, 0x86, 0xE1, 0xB3, 0xCC, 0xEA,
    0xC6, 0x37, 0xB4, 0x05, 0x81, 0x60, 0x9A, 0xE3, 0xFA, 0xC7, 0xA7, 0xAC, 0x01, 0x66, 0x35, 0xDD,
    0xAE, 0xAB, 0x41, 0xA4, 0xCB, 0xF4, 0x69, 0x0D, 0x7A, 0xE3, 0x88, 0x63, 0x10, 0x4D, 0xBE, 0xA0,
    0x71, 0xEE, 0xA5, 0x2A, 0x1C, 0x0B, 0xE0, 0x0A, 0x3F, 0x96, 0xA1, 0x25, 0x49, 0xA6, 0x3A, 0x55,
    0x99, 0x28, 0x58, 0x51, 0x47, 0x51, 0x96, 0x00, 0x45, 0xE3, 0xD4, 0x54, 0x55, 0x53, 0xA1, 0x15,
    0x66, 0x15, 0xB9, 0x15, 0x83, 0x84, 0xAA, 0xBB, 0x3F, 0x99, 0xAE, 0x81, 0xAB, 0x88, 0x01, 0x71,
    0x06, 0x2D, 0x4F, 0xD5, 0xB7, 0x2D, 0x78, 0xCE, 0xE7, 0xFF, 0x9F, 0xA6, 0x8E, 0xB3, 0x9D, 0x04,
    0xF8, 0xB3, 0x4E, 0x24, 0xFE, 0xD2, 0x34, 0x30, 0xF5, 0x05, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08,
    0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02,
    0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40,
    0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10,
    0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04,
    0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81,
    0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20,
    0x10, 0x08, 0x04, 0x02, 0x81, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x41, 0x0D, 0xF8, 0xFF, 0x0F,
    0xE7, 0xA3, 0x85, 0xF3, 0x95, 0x34, 0x86, 0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44, 0xAE,
    0x42, 0x60, 0x82,
};


static std::mutex g_runIconMutex;
static std::wstring g_cachedRunIcoPath;
static std::wstring g_cachedRunPngPath;
thread_local bool g_internalIconChange = false;

std::wstring GetWindhawkModIconFolderPath() {
    std::wstring res;
    wchar_t storageDir[MAX_PATH] = {};
    if (Wh_GetModStoragePath(storageDir, ARRAYSIZE(storageDir)) > 0 && storageDir[0] != L'\0') {
        CreateDirectoryW(storageDir, nullptr);
        res = storageDir;
    }
    while (!res.empty() && (res.back() == L'\\' || res.back() == L'/')) {
        res.pop_back();
    }
    return res;
}

bool DecodeEmbeddedRunPngAtSize(UINT targetSize, std::vector<BYTE>& outBgra, bool premultiply) {
    outBgra.clear();
    if (targetSize == 0 || targetSize > 512) return false;

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool needCoUninit = (hrCo == S_OK || hrCo == S_FALSE);

    bool ok = false;
    IWICImagingFactory* pWic = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&pWic))) && pWic) {
        IWICStream* pStream = nullptr;
        if (SUCCEEDED(pWic->CreateStream(&pStream)) && pStream) {
            if (SUCCEEDED(pStream->InitializeFromMemory(
                    const_cast<BYTE*>(kEmbeddedModernRunPng),
                    static_cast<DWORD>(sizeof(kEmbeddedModernRunPng))))) {
                IWICBitmapDecoder* pDecoder = nullptr;
                if (SUCCEEDED(pWic->CreateDecoderFromStream(
                        pStream, nullptr, WICDecodeMetadataCacheOnDemand, &pDecoder)) && pDecoder) {
                    IWICBitmapFrameDecode* pFrame = nullptr;
                    if (SUCCEEDED(pDecoder->GetFrame(0, &pFrame)) && pFrame) {
                        IWICBitmapScaler* pScaler = nullptr;
                        if (SUCCEEDED(pWic->CreateBitmapScaler(&pScaler)) && pScaler) {
                            if (SUCCEEDED(pScaler->Initialize(
                                    pFrame, targetSize, targetSize, WICBitmapInterpolationModeFant))) {
                                IWICFormatConverter* pConv = nullptr;
                                if (SUCCEEDED(pWic->CreateFormatConverter(&pConv)) && pConv) {
                                    REFGUID dstFmt = premultiply
                                        ? GUID_WICPixelFormat32bppPBGRA
                                        : GUID_WICPixelFormat32bppBGRA;
                                    if (SUCCEEDED(pConv->Initialize(
                                            pScaler, dstFmt, WICBitmapDitherTypeNone,
                                            nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
                                        UINT stride = targetSize * 4;
                                        UINT bufSize = stride * targetSize;
                                        outBgra.resize(bufSize);
                                        if (SUCCEEDED(pConv->CopyPixels(nullptr, stride, bufSize, outBgra.data()))) {
                                            ok = true;
                                        } else {
                                            outBgra.clear();
                                        }
                                    }
                                    pConv->Release();
                                }
                            }
                            pScaler->Release();
                        }
                        pFrame->Release();
                    }
                    pDecoder->Release();
                }
            }
            pStream->Release();
        }
        pWic->Release();
    }

    if (needCoUninit) {
        CoUninitialize();
    }
    return ok;
}

bool BuildMultiSizeIcoFromEmbeddedPng(std::vector<BYTE>& outIcoBytes) {
    outIcoBytes.clear();
    static constexpr UINT kDibSizes[] = { 16, 20, 24, 32, 40, 48, 64 };
    struct IcoFrameBlob {
        BYTE widthByte;
        BYTE heightByte;
        std::vector<BYTE> data;
    };
    std::vector<IcoFrameBlob> frames;
    frames.reserve(ARRAYSIZE(kDibSizes) + 1);

    for (UINT sz : kDibSizes) {
        std::vector<BYTE> bgra;
        if (!DecodeEmbeddedRunPngAtSize(sz, bgra, false) || bgra.size() != (size_t)sz * sz * 4) {
            return false;
        }
        UINT xorBytes = sz * sz * 4;
        UINT andRowBytes = ((sz + 31) / 32) * 4;
        UINT andBytes = andRowBytes * sz;

        BITMAPINFOHEADER bih = {};
        bih.biSize = sizeof(BITMAPINFOHEADER);
        bih.biWidth = (LONG)sz;
        bih.biHeight = (LONG)(sz * 2);
        bih.biPlanes = 1;
        bih.biBitCount = 32;
        bih.biCompression = BI_RGB;
        bih.biSizeImage = xorBytes + andBytes;

        IcoFrameBlob frame = {};
        frame.widthByte = (BYTE)sz;
        frame.heightByte = (BYTE)sz;
        frame.data.resize(sizeof(BITMAPINFOHEADER) + xorBytes + andBytes, 0);

        std::memcpy(frame.data.data(), &bih, sizeof(BITMAPINFOHEADER));
        BYTE* dstXor = frame.data.data() + sizeof(BITMAPINFOHEADER);
        BYTE* dstAnd = dstXor + xorBytes;

        for (UINT yDib = 0; yDib < sz; ++yDib) {
            UINT ySrc = sz - 1 - yDib;
            const BYTE* srcRow = bgra.data() + (size_t)ySrc * sz * 4;
            BYTE* outRow = dstXor + (size_t)yDib * sz * 4;
            std::memcpy(outRow, srcRow, (size_t)sz * 4);
            for (UINT x = 0; x < sz; ++x) {
                if (srcRow[x * 4 + 3] == 0) {
                    dstAnd[yDib * andRowBytes + (x >> 3)] |= (BYTE)(0x80 >> (x & 7));
                }
            }
        }
        frames.push_back(std::move(frame));
    }

    // Add 256x256 PNG frame
    {
        IcoFrameBlob pngFrame = {};
        pngFrame.widthByte = 0;
        pngFrame.heightByte = 0;
        pngFrame.data.assign(kEmbeddedModernRunPng, kEmbeddedModernRunPng + sizeof(kEmbeddedModernRunPng));
        frames.push_back(std::move(pngFrame));
    }

    WORD numFrames = (WORD)frames.size();
    DWORD offset = 6 + 16 * (DWORD)numFrames;
    size_t totalBytes = offset;
    for (const auto& f : frames) {
        totalBytes += f.data.size();
    }

    outIcoBytes.resize(totalBytes, 0);
    WORD icoHeader[3] = { 0, 1, numFrames };
    std::memcpy(outIcoBytes.data(), icoHeader, sizeof(icoHeader));

    #pragma pack(push, 1)
    struct ICONDIRENTRY_RAW {
        BYTE bWidth;
        BYTE bHeight;
        BYTE bColorCount;
        BYTE bReserved;
        WORD wPlanes;
        WORD wBitCount;
        DWORD dwBytesInRes;
        DWORD dwImageOffset;
    };
    #pragma pack(pop)

    auto* dirEntries = reinterpret_cast<ICONDIRENTRY_RAW*>(outIcoBytes.data() + 6);
    for (size_t i = 0; i < frames.size(); ++i) {
        dirEntries[i].bWidth = frames[i].widthByte;
        dirEntries[i].bHeight = frames[i].heightByte;
        dirEntries[i].bColorCount = 0;
        dirEntries[i].bReserved = 0;
        dirEntries[i].wPlanes = 1;
        dirEntries[i].wBitCount = 32;
        dirEntries[i].dwBytesInRes = (DWORD)frames[i].data.size();
        dirEntries[i].dwImageOffset = offset;
        std::memcpy(outIcoBytes.data() + offset, frames[i].data.data(), frames[i].data.size());
        offset += (DWORD)frames[i].data.size();
    }

    return true;
}

bool WriteBinaryFileAtomically(const std::wstring& targetPath, const void* data, size_t size) {
    if (targetPath.empty() || !data || size == 0) return false;
    std::wstring tmpPath = targetPath + L".tmp";

    DWORD attrs = GetFileAttributesW(tmpPath.c_str());
    if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_READONLY)) {
        SetFileAttributesW(tmpPath.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY);
    }

    HANDLE hFile = CreateFileW(tmpPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
                               nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        BOOL ok = WriteFile(hFile, data, (DWORD)size, &written, nullptr);
        FlushFileBuffers(hFile);
        CloseHandle(hFile);
        if (ok && written == (DWORD)size) {
            DWORD dstAttrs = GetFileAttributesW(targetPath.c_str());
            if (dstAttrs != INVALID_FILE_ATTRIBUTES && (dstAttrs & FILE_ATTRIBUTE_READONLY)) {
                SetFileAttributesW(targetPath.c_str(), dstAttrs & ~FILE_ATTRIBUTE_READONLY);
            }
            if (MoveFileExW(tmpPath.c_str(), targetPath.c_str(),
                            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
                return true;
            }
        }
        DeleteFileW(tmpPath.c_str());
    }

    HANDLE hDirect = CreateFileW(targetPath.c_str(), GENERIC_WRITE,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                 nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hDirect != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        BOOL ok = WriteFile(hDirect, data, (DWORD)size, &written, nullptr);
        FlushFileBuffers(hDirect);
        CloseHandle(hDirect);
        return ok && written == (DWORD)size;
    }
    return false;
}

bool CheckFileExistsWithMinSize(const std::wstring& path, ULONGLONG minBytes, ULONGLONG exactBytes = 0) {
    if (path.empty()) return false;
    WIN32_FILE_ATTRIBUTE_DATA fad = {};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad) ||
        (fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return false;
    }
    ULARGE_INTEGER sz = {};
    sz.LowPart = fad.nFileSizeLow;
    sz.HighPart = fad.nFileSizeHigh;
    if (exactBytes > 0) return sz.QuadPart == exactBytes;
    return sz.QuadPart >= minBytes;
}

// Automatically installs or updates modern-run-icon.ico and modern-run-icon.png inside Windhawk mod storage
void EnsureWindhawkRunIconInstalled(bool forceUpdate = false) {
    std::lock_guard<std::mutex> lock(g_runIconMutex);

    std::wstring folder = GetWindhawkModIconFolderPath();
    if (folder.empty()) {
        g_cachedRunIcoPath.clear();
        g_cachedRunPngPath.clear();
        return;
    }

    std::wstring icoPath = folder + L"\\" + kRunIconIcoFileName;
    std::wstring pngPath = folder + L"\\" + kRunIconPngFileName;

    wchar_t installedVer[128] = {};
    Wh_GetStringValue(kRunIconVersionKey, installedVer, ARRAYSIZE(installedVer));
    bool versionMatched = (wcscmp(installedVer, kRunIconAssetVersion) == 0);

    bool pngValid = CheckFileExistsWithMinSize(pngPath, sizeof(kEmbeddedModernRunPng), sizeof(kEmbeddedModernRunPng));
    bool icoValid = CheckFileExistsWithMinSize(icoPath, sizeof(kEmbeddedModernRunPng) + 4096, 0);

    if (forceUpdate || !versionMatched || !pngValid || !icoValid) {
        std::vector<BYTE> icoBytes;
        bool builtIco = BuildMultiSizeIcoFromEmbeddedPng(icoBytes) && !icoBytes.empty();
        bool wrotePng = WriteBinaryFileAtomically(pngPath, kEmbeddedModernRunPng, sizeof(kEmbeddedModernRunPng));
        bool wroteIco = builtIco && WriteBinaryFileAtomically(icoPath, icoBytes.data(), icoBytes.size());

        if (wrotePng && wroteIco) {
            Wh_SetStringValue(kRunIconVersionKey, kRunIconAssetVersion);
        } else {
            g_cachedRunIcoPath.clear();
            g_cachedRunPngPath.clear();
            return;
        }
    }

    g_cachedRunIcoPath = icoPath;
    g_cachedRunPngPath = pngPath;
}

HICON CreateCustomRunIconInMemory(int sizePx) {
    sizePx = std::clamp(sizePx, 16, 256);
    std::vector<BYTE> bgra;
    if (!DecodeEmbeddedRunPngAtSize((UINT)sizePx, bgra, false) ||
        bgra.size() != (size_t)sizePx * sizePx * 4) {
        return nullptr;
    }

    BITMAPV5HEADER bi = {};
    bi.bV5Size = sizeof(BITMAPV5HEADER);
    bi.bV5Width = sizePx;
    bi.bV5Height = -sizePx;
    bi.bV5Planes = 1;
    bi.bV5BitCount = 32;
    bi.bV5Compression = BI_BITFIELDS;
    bi.bV5RedMask   = 0x00FF0000;
    bi.bV5GreenMask = 0x0000FF00;
    bi.bV5BlueMask  = 0x000000FF;
    bi.bV5AlphaMask = 0xFF000000;

    HDC hdc = GetDC(nullptr);
    void* lpBits = nullptr;
    HBITMAP hColor = CreateDIBSection(hdc, reinterpret_cast<BITMAPINFO*>(&bi),
                                      DIB_RGB_COLORS, &lpBits, nullptr, 0);
    ReleaseDC(nullptr, hdc);
    if (!hColor || !lpBits) {
        if (hColor) DeleteObject(hColor);
        return nullptr;
    }

    std::memcpy(lpBits, bgra.data(), bgra.size());
    HBITMAP hMask = CreateBitmap(sizePx, sizePx, 1, 1, nullptr);

    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmMask = hMask;
    ii.hbmColor = hColor;
    HICON hIcon = CreateIconIndirect(&ii);

    DeleteObject(hColor);
    if (hMask) DeleteObject(hMask);
    return hIcon;
}

HICON LoadCustomRunIcon(int sizePx) {
    sizePx = std::clamp(sizePx, 16, 256);
    EnsureWindhawkRunIconInstalled(false);

    std::wstring icoPath;
    {
        std::lock_guard<std::mutex> lock(g_runIconMutex);
        icoPath = g_cachedRunIcoPath;
    }
    if (!icoPath.empty()) {
        HICON hLoaded = static_cast<HICON>(
            LoadImageW(nullptr, icoPath.c_str(), IMAGE_ICON, sizePx, sizePx, LR_LOADFROMFILE));
        if (hLoaded) {
            return hLoaded;
        }
    }
    return CreateCustomRunIconInMemory(sizePx);
}

constexpr int kWindowsRunIconIndex = 24;

void ApplyWindowTaskbarIconIdentity(HWND hDlg, bool restoreDefault = false) {
    if (!hDlg || !IsWindow(hDlg)) return;

    IPropertyStore* pps = nullptr;
    if (FAILED(SHGetPropertyStoreForWindow(hDlg, IID_PPV_ARGS(&pps))) || !pps) {
        return;
    }

    if (restoreDefault) {
        PROPVARIANT pvEmpty;
        PropVariantInit(&pvEmpty);
        pps->SetValue(kPKEY_AppUserModel_RelaunchIconResource, pvEmpty);
        pps->SetValue(kPKEY_AppUserModel_RelaunchCommand, pvEmpty);
        pps->SetValue(kPKEY_AppUserModel_RelaunchDisplayNameResource, pvEmpty);
        pps->SetValue(kPKEY_AppUserModel_PreventPinning, pvEmpty);

        PROPVARIANT pvOrigId;
        PropVariantInit(&pvOrigId);
        pvOrigId.vt = VT_LPWSTR;
        pvOrigId.pwszVal = const_cast<LPWSTR>(kOrigRunAppId);
        pps->SetValue(kPKEY_AppUserModel_ID, pvOrigId);
        pps->Commit();
        pps->Release();
        return;
    }

    std::wstring iconRes;
    {
        std::lock_guard<std::mutex> lock(g_runIconMutex);
        if (!g_cachedRunIcoPath.empty()) iconRes = g_cachedRunIcoPath + L",0";
    }

    // 1. Clear PreventPinning and the old shell32 RunDialog AppUserModel.ID (using VT_EMPTY first
    // so CWindowPropStore::SetValue permits setting Relaunch properties without E_INVALIDARG)
    PROPVARIANT pvEmpty;
    PropVariantInit(&pvEmpty);
    pps->SetValue(kPKEY_AppUserModel_PreventPinning, pvEmpty);
    pps->SetValue(kPKEY_AppUserModel_RelaunchIconResource, pvEmpty);
    pps->SetValue(kPKEY_AppUserModel_RelaunchCommand, pvEmpty);
    pps->SetValue(kPKEY_AppUserModel_RelaunchDisplayNameResource, pvEmpty);
    pps->SetValue(kPKEY_AppUserModel_ID, pvEmpty);
    pps->Commit();

    // 2. Set Relaunch properties and a dedicated custom AppUserModel.ID ("Windhawk.ModernRunDialog.UI")
    // so Windows 10/11 Taskbar never groups the Run dialog into File Explorer (Microsoft.Windows.Explorer)
    // and never overrides the icon with the cached classic Run.lnk icon (Microsoft.Windows.Shell.RunDialog)
    if (!iconRes.empty()) {
        PROPVARIANT pvIcon;
        PropVariantInit(&pvIcon);
        pvIcon.vt = VT_LPWSTR;
        pvIcon.pwszVal = const_cast<LPWSTR>(iconRes.c_str());
        pps->SetValue(kPKEY_AppUserModel_RelaunchIconResource, pvIcon);

        PROPVARIANT pvCmd;
        PropVariantInit(&pvCmd);
        pvCmd.vt = VT_LPWSTR;
        pvCmd.pwszVal = const_cast<LPWSTR>(L"explorer.exe Shell:::{2559a1f3-21d7-11d4-bdaf-00c04f60b9f0}");
        pps->SetValue(kPKEY_AppUserModel_RelaunchCommand, pvCmd);

        PROPVARIANT pvName;
        PropVariantInit(&pvName);
        pvName.vt = VT_LPWSTR;
        pvName.pwszVal = const_cast<LPWSTR>(L"@shell32.dll,-12710");
        pps->SetValue(kPKEY_AppUserModel_RelaunchDisplayNameResource, pvName);
    }

    PROPVARIANT pvCustomId;
    PropVariantInit(&pvCustomId);
    pvCustomId.vt = VT_LPWSTR;
    pvCustomId.pwszVal = const_cast<LPWSTR>(kCustomRunAppId);
    pps->SetValue(kPKEY_AppUserModel_ID, pvCustomId);
    pps->Commit();
    pps->Release();
}

void NotifyTaskbarRedrawWindowIcon(HWND hDlg) {
    if (!hDlg || !IsWindow(hDlg)) return;
    static UINT s_msgShellHook = RegisterWindowMessageW(L"SHELLHOOK");
    if (s_msgShellHook != 0) {
        if (HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
            PostMessageW(hTray, s_msgShellHook, 6 /*HSHELL_REDRAW*/, reinterpret_cast<LPARAM>(hDlg));
        }
    }
}

struct HistoryItem {
    std::wstring cmd;
    std::wstring displayCmd;
    std::wstring execTarget;
    std::wstring appName;
    std::wstring timeStr;
    HICON hIcon = nullptr;
    bool ownsIcon = true;
    bool isSuggestion = false;
    bool isShortcutFile = false;
    int webSearchKind = 0; // 0 = None, 1 = Google Search
    std::wstring webSearchQuery;
    bool isMathResult = false;
    std::wstring mathResultValue;
    bool isPinned = false;
    bool isAlias = false;
    bool aliasRunAsAdmin = false;
};

const std::wstring& GetRunItemDisplayCommand(const HistoryItem& item) {
    return item.displayCmd.empty() ? item.cmd : item.displayCmd;
}

bool IsRunShortcutExtension(const wchar_t* extension) {
    return _wcsicmp(extension, L".lnk") == 0 || _wcsicmp(extension, L".appref-ms") == 0;
}

HistoryItem RestoreRunHistoryItem(const std::wstring& command) {
    HistoryItem item;
    item.cmd = command;
    item.execTarget = command;
    if (command.size() < 3 || command.front() != L'"' || command.back() != L'"') return item;

    std::wstring target = command.substr(1, command.size() - 2);
    if (target.find(L'"') != std::wstring::npos || PathIsRelativeW(target.c_str())) return item;
    const wchar_t* filename = PathFindFileNameW(target.c_str());
    const wchar_t* extension = PathFindExtensionW(filename);
    if (extension == filename || !IsRunShortcutExtension(extension)) return item;

    item.displayCmd = TrimCommandString(std::wstring_view(filename, extension - filename));
    item.execTarget = std::move(target);
    item.isShortcutFile = true;
    return item;
}

struct ActionButtonsLayout {
    RECT rcBrowse;
    RECT rcRun;
    RECT rcClose;
    RECT rcGear;
    RECT rcEdit;
    RECT rcModifierIndicator;
};

struct RunDialogState {
    HWND hDlg = nullptr;
    bool taskbarButtonManuallyAdded = false;
    HWND hCombo = nullptr;
    HWND hOrigEdit = nullptr;
    HWND hModernEdit = nullptr;
    HWND hOkBtn = nullptr;
    HWND hAdminTooltip = nullptr;
    RECT adminTooltipRect{};
    const wchar_t* adminTooltipText = nullptr;
    bool adminTooltipActive = false;
    mutable std::array<int, 3> actionWidthsAt96Dpi{};
    RunEnterAction enterPreview = RunEnterAction::Normal;
    HWND hAdminCheck = nullptr;

    HFONT hFontEditCtl = nullptr;
    HICON hRunIcon = nullptr;
    int runIconLoadedSize = 0;
    int taskbarIconLoadedDpi = 0;
    HICON hTaskbarIconSmall = nullptr;
    HICON hTaskbarIconBig = nullptr;
    HICON hOrigIconSmall = nullptr;
    HICON hOrigIconBig = nullptr;
    std::vector<HistoryItem> history;
    std::vector<HistoryItem> suggestions;
    bool showingSuggestions = false;

    ModSettings settings;
    LocalizedStrings i18n = {};
    SurfaceTheme effectiveSurface = SurfaceTheme::Glass;
    bool isLightMode = false;
    bool backdropLightSample = false;
    bool customBgIsLight = false;
    bool customBgLumValid = false;

    struct BgMediaFrame {
        UINT width = 0;
        UINT height = 0;
        UINT delayMs = 80;
        std::vector<uint32_t> pixelsBGRA;
    };
    struct DecodedBgMedia {
        std::wstring path;
        ULONGLONG fileSize = 0;
        FILETIME lastWrite = {};
        uint64_t generation = 0;
        std::vector<BgMediaFrame> frames;
    };
    std::shared_ptr<const DecodedBgMedia> bgMedia;
    size_t bgFrameIndex = 0;
    ID2D1Bitmap* pCachedBgBmp = nullptr;
    ID2D1RenderTarget* pCachedBgRT = nullptr;
    uint64_t cachedBgGen = 0;
    size_t cachedBgFrameIdx = static_cast<size_t>(-1);

    UINT dpi = 96;
    int topAreaHeight = 0;
    int historyCardHeight = 0;
    int totalHeight = kBaseInputBarHeight;
    int normalX = 100;
    int normalY = 100;
    int renderX = 100;
    int renderY = 100;
    int lastCommittedW = 0;
    bool anchoredTop = false;
    bool hasCommittedPos = false;
    bool isInternalMove = false;
    bool userMoved = false;
    bool useLayeredPresentation = true;
    bool isPresenting = false;
    float animAlpha = 1.0f;
    bool openAnimActive = false;
    bool closingAnimActive = false;
    ULONGLONG openAnimStartTick = 0;
    int scrollOffset = 0;
    int hoveredRow = -1;
    int pressedRow = -1;
    int selectedRow = -1;
    POINT mousePt = { -1, -1 };
    bool hasMousePt = false;
    bool scrollbarHovered = false;
    bool scrollbarDragging = false;
    int scrollbarDragStartY = 0;
    int scrollbarDragStartOffset = 0;
    bool browseHovered = false;
    bool browsePressed = false;
    bool btnHovered = false;
    bool btnPressed = false;
    bool closeHovered = false;
    bool closePressed = false;
    bool gearHovered = false;
    bool macTrafficHovered = false;
    bool gearPressed = false;
    bool caretVisible = true;

    unsigned callbackDepth = 0;
    bool detached = false;
    bool launching = false;
    bool forwardNativeOk = false;
    bool isBrowsingFile = false;
    bool suppressSuggestionUpdate = false;
    bool inputUpdateQueued = false;
    std::wstring lastSuggestedQuery;
    bool pendingUninit = false;

    // Zero-latency direct window dragging state
    bool windowDragging = false;
    POINT windowDragStartCursor = { 0, 0 };
    int windowDragStartX = 0;
    int windowDragStartY = 0;
    ULONGLONG lastRunIconClickTick = 0;

    // Tab path & %Env% autocomplete state
    std::vector<std::wstring> tabCompMatches;
    int tabCompIndex = -1;

    // Real-time background window topology tracking (immune to mouse hover / menu popups)
    uint64_t lastTopologySig = 0;
    bool pendingTopologyRecapture = false;
    ULONGLONG topologyChangeTick = 0;

    // Persistent double-buffer DIB & Direct2D RenderTarget for 0-ms paint overhead
    HDC hCachedMemDC = nullptr;
    HBITMAP hCachedBmp = nullptr;
    HGDIOBJ hOldCachedBmp = nullptr;
    DWORD* cachedDibPixels = nullptr;
    int cachedDibW = 0;
    int cachedDibH = 0;
    ID2D1DCRenderTarget* pCachedRT = nullptr;

};

const std::vector<HistoryItem>& GetActiveRowItems(const RunDialogState* state) {
    return state->showingSuggestions ? state->suggestions : state->history;
}

const HistoryItem* GetSelectedRunItem(const RunDialogState* state) {
    const auto& rows = GetActiveRowItems(state);
    return state->selectedRow >= 0 && state->selectedRow < static_cast<int>(rows.size())
        ? &rows[state->selectedRow] : nullptr;
}

// Atomic state shared safely across threads
std::atomic<HWND> g_hActiveRunDlg{nullptr};
std::atomic<HWND> g_hTrackedRunDlg{nullptr};
std::atomic<unsigned> g_runCallbacksInFlight{0};
std::atomic<ULONGLONG> g_openTick{0};
std::atomic<ULONGLONG> g_lastToggleTick{0};
std::atomic<bool> g_isBrowsingFile{false};
std::atomic<bool> g_unloading{false};
std::atomic<bool> g_dlgIsForeground{false};
std::atomic<ULONGLONG> g_deactivatedByTaskbarTick{0};
thread_local bool g_internalActivation = false;

void ReleaseDialogState(RunDialogState* state);

// Both subclasses run on the dialog thread. A nested WM_NCDESTROY can remove
// them immediately, while an outer callback still owns the state and resources.
class RunDialogCallback {
public:
    explicit RunDialogCallback(RunDialogState* state = nullptr) : state_(state) {
        g_runCallbacksInFlight.fetch_add(1);
        if (state_) ++state_->callbackDepth;
    }

    ~RunDialogCallback() {
        if (state_ && --state_->callbackDepth == 0 && state_->detached) ReleaseDialogState(state_);
        g_runCallbacksInFlight.fetch_sub(1);
    }

    RunDialogCallback(const RunDialogCallback&) = delete;
    RunDialogCallback& operator=(const RunDialogCallback&) = delete;

private:
    RunDialogState* state_;
};

bool CanContinueRunDialog(const RunDialogState* state) {
    return state && !state->detached && !state->pendingUninit && !g_unloading.load();
}

inline bool IsActiveRunDialogAlive(HWND hDlg) {
    return hDlg && IsWindow(hDlg) && (IsWindowVisible(hDlg) || IsIconic(hDlg));
}

bool IsPointOnTaskbar(POINT pt) {
    HWND hHit = WindowFromPoint(pt);
    if (!hHit) return false;
    HWND hRoot = GetAncestor(hHit, GA_ROOT);
    if (!hRoot) hRoot = hHit;
    wchar_t cls[64] = {};
    if (!GetClassNameW(hRoot, cls, ARRAYSIZE(cls))) return false;
    return _wcsicmp(cls, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(cls, L"SecondaryTrayWnd") == 0;
}

bool IsWinKeyCurrentlyDown() {
    return (GetAsyncKeyState(VK_LWIN) & 0x8000) != 0 ||
           (GetAsyncKeyState(VK_RWIN) & 0x8000) != 0;
}

bool ShouldMinimizeOnTaskbarClick(HWND hWnd, ULONGLONG now) {
    if (g_isTaskManagerProcess) {
        return false;
    }
    if (IsIconic(hWnd) || !IsWindowVisible(hWnd)) {
        return false;
    }
    if (!IsWinKeyCurrentlyDown()) {
        POINT pt = {};
        GetCursorPos(&pt);
        RECT rcDlg = {};
        GetWindowRect(hWnd, &rcDlg);
        if (PtInRect(&rcDlg, pt)) {
            return false;
        }
    }
    if (g_dlgIsForeground.load() && GetForegroundWindow() == hWnd) {
        return true;
    }
    ULONGLONG taskbarTick = g_deactivatedByTaskbarTick.load();
    if (taskbarTick != 0 && (now - taskbarTick < 500)) {
        return true;
    }
    return false;
}

bool ResolveDialogLightContrast(const RunDialogState* state);
void ApplyWindowAppearance(HWND hDlg, RunDialogState* state);
bool RenderDialogToCachedBitmap(HWND hWnd, RunDialogState* state, int w, int h);
bool PresentDialogWindow(HWND hWnd, RunDialogState* state, bool redrawContents = true,
                         int overrideX = -999999, int overrideY = -999999);
void RefreshDialogVisual(HWND hWnd, RunDialogState* state, bool redrawContents = true);
void CloseActiveGearMenu();
void CloseRunDialog(HWND hDlg);
void SyncInputToNativeCombo(RunDialogState* state, const wchar_t* textOverride = nullptr);
void ExecuteCommandImmediate(RunDialogState* state, const std::wstring& rawCommand,
                             RunEnterAction action = RunEnterAction::Normal);
void PerformDialogUninit(HWND hWnd, RunDialogState* state);
void RecomputeDialogMetrics(RunDialogState* state);
void UpdateDialogEditFont(RunDialogState* state);
void RefreshDialogRunIcons(RunDialogState* state);
void UpdateAppSuggestionsForQuery(RunDialogState* state, const std::wstring& query);
void ReleaseCustomBackgroundMedia(RunDialogState* state);
void ReloadCustomBackgroundMedia(RunDialogState* state, bool showErrorIfTooLarge = false);
void StepCustomBackgroundAnimation(RunDialogState* state);
void ApplyReloadedSettingsToDialog(RunDialogState* state);
void CheckAndUpdateBackdropInRealtime(HWND hWnd, RunDialogState* state, bool forceImmediate = false);

int GetDlgScale(const RunDialogState* state) {
    return state ? std::clamp(state->settings.uiScalePercent, 85, 120) : 100;
}

int DpiScaleS(int value, const RunDialogState* state) {
    return DpiScale(value, state ? state->dpi : 96, GetDlgScale(state));
}

float DpiScaleSF(float value, const RunDialogState* state) {
    return DpiScaleF(value, state ? state->dpi : 96, GetDlgScale(state));
}

float GetFontSizeSF(float baseDip, const RunDialogState* state) {
    if (state && state->settings.customFontSize > 0) {
        float customMain = (float)std::clamp(state->settings.customFontSize, 9, 24);
        float scaledDip = baseDip * (customMain / 13.5f);
        return scaledDip * (static_cast<float>(state->dpi) / 96.0f);
    }
    return DpiScaleSF(baseDip, state);
}

int GetDlgWidth(const RunDialogState* state);

std::wstring GetEffectiveInputText(HWND hEdit, DWORD* outSelStart = nullptr, DWORD* outSelEnd = nullptr);

int GetInputBarHeight(const RunDialogState* state) {
    if (state && state->settings.customBarHeight > 0) {
        int barDip = std::clamp(state->settings.customBarHeight, 36, 96);
        return DpiScale(barDip, state->dpi, 100);
    }
    return DpiScaleS(kBaseInputBarHeight, state);
}

int GetActionButtonHeight(const RunDialogState* state, int barHeight) {
    if (state && state->settings.customBarHeight > 0) {
        UINT dpi = state->dpi;
        return std::clamp(barHeight - DpiScale(18, dpi), DpiScale(24, dpi), DpiScale(46, dpi));
    }
    return barHeight - 2 * DpiScaleS(kBasePanelInset, state);
}

constexpr int GetVerticalPanelInset(int panelHeight, int contentHeight, bool bottom) {
    return (panelHeight - contentHeight + (bottom ? 1 : 0)) / 2;
}

constexpr float GetCenteredInset(float outer, float inner) {
    return inner < outer ? (outer - inner) * 0.5f : 0.0f;
}

D2D1_RECT_F CenterVertically(D2D1_RECT_F rect, float contentHeight) {
    const float inset = GetCenteredInset(rect.bottom - rect.top, contentHeight);
    rect.top += inset;
    rect.bottom -= inset;
    return rect;
}

float GetCenteredInkTop(IDWriteTextLayout* layout, float centerY) {
    const float height = layout->GetMaxHeight();
    DWRITE_OVERHANG_METRICS ink{};
    if (SUCCEEDED(layout->GetOverhangMetrics(&ink))) {
        const float inkHeight = height + ink.top + ink.bottom;
        if (inkHeight > 0.0f) {
            return centerY + ink.top - (inkHeight < height ? inkHeight : height) * 0.5f;
        }
    }
    return centerY - height * 0.5f;
}

void DrawCenteredTextLayout(ID2D1RenderTarget* target, IDWriteTextLayout* layout,
                            const D2D1_RECT_F& bounds, ID2D1Brush* brush,
                            std::optional<float> lineOffset = std::nullopt) {
    if (!brush || bounds.right <= bounds.left || bounds.bottom <= bounds.top) return;
    const float centerY = (bounds.top + bounds.bottom) * 0.5f;
    const float y = lineOffset ? centerY - layout->GetMaxHeight() * 0.5f + *lineOffset
                               : GetCenteredInkTop(layout, centerY);
    target->PushAxisAlignedClip(bounds, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    // Preserve the measured fractional position through Direct2D rasterization.
    target->DrawTextLayout(D2D1::Point2F(bounds.left, y), layout, brush, D2D1_DRAW_TEXT_OPTIONS_NO_SNAP);
    target->PopAxisAlignedClip();
}

void DrawCenteredText(ID2D1RenderTarget* target, const wchar_t* text, UINT32 length, IDWriteTextFormat* format,
                      const D2D1_RECT_F& bounds, ID2D1Brush* brush,
                      std::optional<float> lineOffset = std::nullopt) {
    if (!length || !format || !brush || bounds.right <= bounds.left || bounds.bottom <= bounds.top ||
        bounds.bottom <= 0.0f || bounds.top >= target->GetSize().height) return;
    IDWriteTextLayout* layout = nullptr;
    if (SUCCEEDED(g_pDWriteFactory->CreateTextLayout(text, length, format,
            bounds.right - bounds.left, bounds.bottom - bounds.top, &layout))) {
        DrawCenteredTextLayout(target, layout, bounds, brush, lineOffset);
        layout->Release();
    }
}

void DrawMenuItemText(ID2D1RenderTarget* target, const std::wstring& label, const wchar_t* shortcut,
                      IDWriteTextFormat* format, const D2D1_RECT_F& labelBounds,
                      const D2D1_RECT_F& shortcutBounds, ID2D1Brush* labelBrush, ID2D1Brush* shortcutBrush) {
    if (!format || !labelBrush || label.empty() || labelBounds.right <= labelBounds.left) return;
    const auto labelLength = static_cast<UINT32>(label.size());
    const float height = labelBounds.bottom - labelBounds.top;
    winrt::com_ptr<IDWriteTextLayout> labelLayout, shortcutLayout;
    if (shortcut && shortcutBrush && shortcutBounds.right > shortcutBounds.left &&
        SUCCEEDED(g_pDWriteFactory->CreateTextLayout(label.c_str(), labelLength, format,
            labelBounds.right - labelBounds.left, height, labelLayout.put())) &&
        SUCCEEDED(g_pDWriteFactory->CreateTextLayout(shortcut, static_cast<UINT32>(wcslen(shortcut)), format,
            shortcutBounds.right - shortcutBounds.left, height, shortcutLayout.put()))) {
        shortcutLayout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
        // Keep the two baselines aligned while centering the combined text on the icon.
        const float offset = (GetCenteredInkTop(labelLayout.get(), height * 0.5f) +
                              GetCenteredInkTop(shortcutLayout.get(), height * 0.5f)) * 0.5f;
        DrawCenteredTextLayout(target, labelLayout.get(), labelBounds, labelBrush, offset);
        DrawCenteredTextLayout(target, shortcutLayout.get(), shortcutBounds, shortcutBrush, offset);
        return;
    }
    DrawCenteredText(target, label.c_str(), labelLength, format, labelBounds, labelBrush);
}

struct TextLineMetrics {
    float offset;
    float height;
};

TextLineMetrics MeasureTextLine(IDWriteTextFormat* format) {
    if (!format) return {};
    const float height = format->GetFontSize() * 3.0f;
    IDWriteTextLayout* layout = nullptr;
    // A reference line keeps the baseline stable as the contents or placeholder change.
    if (FAILED(g_pDWriteFactory->CreateTextLayout(L"Hg", 2, format, height * 2.0f, height, &layout))) return {};
    const float offset = GetCenteredInkTop(layout, height * 0.5f);
    DWRITE_TEXT_METRICS metrics{};
    layout->GetMetrics(&metrics);
    layout->Release();
    return {offset, metrics.height};
}

int GetListPadding(const RunDialogState* state, bool bottom = false) {
    const int barHeight = GetInputBarHeight(state);
    const int inset = GetVerticalPanelInset(barHeight, GetActionButtonHeight(state, barHeight), bottom);
    // The highlight itself is inset within each row to leave space between rows.
    return (std::max)(0, inset - DpiScaleS(kBaseRowHighlightInset, state));
}

int GetRowHeight(const RunDialogState* state) {
    return GetInputBarHeight(state) - GetListPadding(state) - GetListPadding(state, true);
}

inline bool HasActiveCustomBackground(const RunDialogState*) {
    return false;
}

bool NeedsBackdropSnapshot(const RunDialogState* state) {
    if (!state) return false;
    SurfaceTheme surf = ResolveEffectiveSurface(state->settings);
    return (surf == SurfaceTheme::Glass || surf == SurfaceTheme::Blur);
}

int GetVisibleRowCount(const RunDialogState* state) {
    if (!state) return 0;
    // The compact layout reveals its history when the user navigates to a row.
    if (state->settings.dialogLayout == DialogLayout::Pill && !state->showingSuggestions && state->selectedRow < 0) {
        return 0;
    }
    int totalRows = (int)GetActiveRowItems(state).size();
    int maxVis = std::clamp(state->settings.visibleHistoryRows, 3, 10);
    return (std::min)(totalRows, maxVis);
}

void ClampScrollOffset(RunDialogState* state) {
    if (!state) return;
    int totalRows = (int)GetActiveRowItems(state).size();
    int visRows = GetVisibleRowCount(state);
    int maxScroll = (std::max)(0, totalRows - visRows);
    state->scrollOffset = std::clamp(state->scrollOffset, 0, maxScroll);
}

void EnsureRowVisible(RunDialogState* state, int rowIdx) {
    if (!state || rowIdx < 0) return;
    int visRows = GetVisibleRowCount(state);
    if (visRows <= 0) return;
    if (rowIdx < state->scrollOffset) {
        state->scrollOffset = rowIdx;
    } else if (rowIdx >= state->scrollOffset + visRows) {
        state->scrollOffset = rowIdx - visRows + 1;
    }
    ClampScrollOffset(state);
}

static std::mutex g_bgMediaCacheMutex;
static std::shared_ptr<const RunDialogState::DecodedBgMedia> g_bgMediaCache;
static std::atomic<uint64_t> g_bgMediaGenCounter{1};

void ClearGlobalCustomBackgroundCache() {
    std::lock_guard<std::mutex> lock(g_bgMediaCacheMutex);
    g_bgMediaCache.reset();
}

void ReleaseCustomBackgroundMedia(RunDialogState* state) {
    if (!state) return;
    if (state->hDlg && IsWindow(state->hDlg)) {
        KillTimer(state->hDlg, kTimerBgMedia);
    }
    if (state->pCachedBgBmp) {
        state->pCachedBgBmp->Release();
        state->pCachedBgBmp = nullptr;
    }
    state->pCachedBgRT = nullptr;
    state->cachedBgGen = 0;
    state->cachedBgFrameIdx = static_cast<size_t>(-1);
    state->bgMedia.reset();
    state->bgFrameIndex = 0;
}

void ReloadCustomBackgroundMedia(RunDialogState* state, bool) {
    if (!state) return;
    const std::wstring& path = state->settings.customBackgroundPath;
    if (path.empty()) {
        ReleaseCustomBackgroundMedia(state);
        return;
    }

    WIN32_FILE_ATTRIBUTE_DATA fad = {};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad) ||
        (fad.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        ReleaseCustomBackgroundMedia(state);
        return;
    }
    ULONGLONG fileSize = (static_cast<ULONGLONG>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
    if (fileSize == 0 || fileSize > 25ULL * 1024ULL * 1024ULL) {
        Wh_Log(L"Custom background skipped (size=%llu bytes)", fileSize);
        ReleaseCustomBackgroundMedia(state);
        return;
    }

    // Fast path: reuse globally cached decoded frames if path, size, and last-write time match
    {
        std::lock_guard<std::mutex> lock(g_bgMediaCacheMutex);
        if (g_bgMediaCache && g_bgMediaCache->path == path &&
            g_bgMediaCache->fileSize == fileSize &&
            CompareFileTime(&g_bgMediaCache->lastWrite, &fad.ftLastWriteTime) == 0 &&
            !g_bgMediaCache->frames.empty()) {
            if (state->bgMedia != g_bgMediaCache) {
                ReleaseCustomBackgroundMedia(state);
                state->bgMedia = g_bgMediaCache;
                state->bgFrameIndex = 0;
            }
            if (state->bgMedia->frames.size() > 1 && state->hDlg && IsWindow(state->hDlg)) {
                UINT delay = std::clamp(state->bgMedia->frames[state->bgFrameIndex % state->bgMedia->frames.size()].delayMs, 25u, 2000u);
                SetTimer(state->hDlg, kTimerBgMedia, delay, nullptr);
            }
            return;
        }
    }

    ReleaseCustomBackgroundMedia(state);

    IWICImagingFactory* pWic = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                  IID_PPV_ARGS(&pWic));
    if (FAILED(hr) || !pWic) return;

    auto decoded = std::make_shared<RunDialogState::DecodedBgMedia>();
    decoded->path = path;
    decoded->fileSize = fileSize;
    decoded->lastWrite = fad.ftLastWriteTime;
    decoded->generation = g_bgMediaGenCounter.fetch_add(1);

    constexpr UINT kMaxCanvasDim = 4096u;
    constexpr uint64_t kMaxCanvasPixels = 16ULL * 1024ULL * 1024ULL;
    constexpr size_t kMaxDecodedBgBytes = 32ULL * 1024ULL * 1024ULL; // 32 MB hard memory budget

    IWICBitmapDecoder* pDec = nullptr;
    hr = pWic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                         WICDecodeMetadataCacheOnDemand, &pDec);
    if (SUCCEEDED(hr) && pDec) {
        UINT frameCount = 0;
        pDec->GetFrameCount(&frameCount);
        if (frameCount > 0) {
            UINT maxFrames = (std::min)(frameCount, 120u);

            UINT canvasW = 0, canvasH = 0;
            IWICMetadataQueryReader* pGlobalMeta = nullptr;
            if (SUCCEEDED(pDec->GetMetadataQueryReader(&pGlobalMeta)) && pGlobalMeta) {
                PROPVARIANT pv;
                PropVariantInit(&pv);
                if (SUCCEEDED(pGlobalMeta->GetMetadataByName(L"/logscrdesc/Width", &pv)) && pv.vt == VT_UI2) {
                    canvasW = pv.uiVal;
                }
                PropVariantClear(&pv);
                if (SUCCEEDED(pGlobalMeta->GetMetadataByName(L"/logscrdesc/Height", &pv)) && pv.vt == VT_UI2) {
                    canvasH = pv.uiVal;
                }
                PropVariantClear(&pv);
                pGlobalMeta->Release();
            }

            if (canvasW == 0 || canvasH == 0) {
                IWICBitmapFrameDecode* pF0 = nullptr;
                if (SUCCEEDED(pDec->GetFrame(0, &pF0)) && pF0) {
                    pF0->GetSize(&canvasW, &canvasH);
                    pF0->Release();
                }
            }

            // Reject oversized canvases BEFORE allocating any compositing buffer
            if (canvasW > 0 && canvasH > 0 &&
                canvasW <= kMaxCanvasDim && canvasH <= kMaxCanvasDim &&
                static_cast<uint64_t>(canvasW) * static_cast<uint64_t>(canvasH) <= kMaxCanvasPixels) {
                // Scale by the LARGER side (768px max for animated GIFs, 1024px max for static images)
                UINT maxSideLimit = (maxFrames > 1) ? 768u : 1024u;
                UINT largerSide = (std::max)(canvasW, canvasH);
                double scale = (largerSide > maxSideLimit)
                    ? (static_cast<double>(maxSideLimit) / static_cast<double>(largerSide))
                    : 1.0;
                UINT outW = (std::max)(1u, static_cast<UINT>(std::lround(canvasW * scale)));
                UINT outH = (std::max)(1u, static_cast<UINT>(std::lround(canvasH * scale)));
                size_t frameBytes = static_cast<size_t>(outW) * static_cast<size_t>(outH) * 4ULL;
                size_t totalBytes = 0;

                std::vector<uint32_t> compCanvas;
                std::vector<uint32_t> prevCanvas;
                if (maxFrames > 1) {
                    compCanvas.assign(static_cast<size_t>(canvasW) * canvasH, 0u);
                }

                for (UINT fi = 0; fi < maxFrames; ++fi) {
                    if (totalBytes + frameBytes > kMaxDecodedBgBytes) {
                        Wh_Log(L"Custom background frame budget (32 MB) reached at frame %u/%u", fi, maxFrames);
                        break;
                    }

                    IWICBitmapFrameDecode* pFrame = nullptr;
                    if (FAILED(pDec->GetFrame(fi, &pFrame)) || !pFrame) continue;

                    UINT fw = 0, fh = 0;
                    pFrame->GetSize(&fw, &fh);
                    if (fw == 0 || fh == 0 || fw > kMaxCanvasDim || fh > kMaxCanvasDim) {
                        pFrame->Release();
                        continue;
                    }

                    UINT fLeft = 0, fTop = 0, delayMs = 80, disposal = 0;
                    IWICMetadataQueryReader* pMeta = nullptr;
                    if (SUCCEEDED(pFrame->GetMetadataQueryReader(&pMeta)) && pMeta) {
                        PROPVARIANT pv;
                        PropVariantInit(&pv);
                        if (SUCCEEDED(pMeta->GetMetadataByName(L"/imgdesc/Left", &pv)) && pv.vt == VT_UI2) fLeft = pv.uiVal;
                        PropVariantClear(&pv);
                        if (SUCCEEDED(pMeta->GetMetadataByName(L"/imgdesc/Top", &pv)) && pv.vt == VT_UI2) fTop = pv.uiVal;
                        PropVariantClear(&pv);
                        if (SUCCEEDED(pMeta->GetMetadataByName(L"/grctlext/Delay", &pv)) && pv.vt == VT_UI2) {
                            delayMs = std::clamp(static_cast<UINT>(pv.uiVal) * 10u, 25u, 2000u);
                        }
                        PropVariantClear(&pv);
                        if (SUCCEEDED(pMeta->GetMetadataByName(L"/grctlext/Disposal", &pv)) && pv.vt == VT_UI1) {
                            disposal = pv.bVal;
                        }
                        PropVariantClear(&pv);
                        pMeta->Release();
                    }

                    IWICFormatConverter* pConv = nullptr;
                    if (SUCCEEDED(pWic->CreateFormatConverter(&pConv)) && pConv) {
                        if (SUCCEEDED(pConv->Initialize(pFrame, GUID_WICPixelFormat32bppPBGRA,
                                                        WICBitmapDitherTypeNone, nullptr, 0.0,
                                                        WICBitmapPaletteTypeCustom))) {
                            if (maxFrames == 1) {
                                IWICBitmapSource* pSrc = pConv;
                                IWICBitmapScaler* pScaler = nullptr;
                                if (outW != fw || outH != fh) {
                                    if (SUCCEEDED(pWic->CreateBitmapScaler(&pScaler)) && pScaler) {
                                        if (SUCCEEDED(pScaler->Initialize(pConv, outW, outH, WICBitmapInterpolationModeFant))) {
                                            pSrc = pScaler;
                                        }
                                    }
                                }
                                RunDialogState::BgMediaFrame mf;
                                mf.width = outW;
                                mf.height = outH;
                                mf.delayMs = 0;
                                mf.pixelsBGRA.resize(static_cast<size_t>(outW) * outH);
                                if (SUCCEEDED(pSrc->CopyPixels(nullptr, outW * 4, outW * outH * 4,
                                                               reinterpret_cast<BYTE*>(mf.pixelsBGRA.data())))) {
                                    totalBytes += frameBytes;
                                    decoded->frames.push_back(std::move(mf));
                                }
                                if (pScaler) pScaler->Release();
                            } else {
                                if (disposal == 3) prevCanvas = compCanvas;
                                std::vector<uint32_t> framePx(static_cast<size_t>(fw) * fh);
                                if (SUCCEEDED(pConv->CopyPixels(nullptr, fw * 4, fw * fh * 4,
                                                                reinterpret_cast<BYTE*>(framePx.data())))) {
                                    for (UINT y = 0; y < fh && (fTop + y) < canvasH; ++y) {
                                        const uint32_t* sRow = &framePx[static_cast<size_t>(y) * fw];
                                        uint32_t* dRow = &compCanvas[static_cast<size_t>(fTop + y) * canvasW + fLeft];
                                        for (UINT x = 0; x < fw && (fLeft + x) < canvasW; ++x) {
                                            uint32_t sp = sRow[x];
                                            uint32_t sa = (sp >> 24) & 0xFFu;
                                            if (sa == 255u) {
                                                dRow[x] = sp;
                                            } else if (sa > 0u) {
                                                uint32_t dp = dRow[x];
                                                uint32_t invA = 255u - sa;
                                                uint32_t ob = (sp & 0xFFu) + (((dp & 0xFFu) * invA) / 255u);
                                                uint32_t og = ((sp >> 8) & 0xFFu) + ((((dp >> 8) & 0xFFu) * invA) / 255u);
                                                uint32_t or_ = ((sp >> 16) & 0xFFu) + ((((dp >> 16) & 0xFFu) * invA) / 255u);
                                                uint32_t oa = sa + ((((dp >> 24) & 0xFFu) * invA) / 255u);
                                                dRow[x] = ((std::min)(255u, oa) << 24) |
                                                          ((std::min)(255u, or_) << 16) |
                                                          ((std::min)(255u, og) << 8) |
                                                          (std::min)(255u, ob);
                                            }
                                        }
                                    }

                                    RunDialogState::BgMediaFrame mf;
                                    mf.width = outW;
                                    mf.height = outH;
                                    mf.delayMs = delayMs;
                                    mf.pixelsBGRA.resize(static_cast<size_t>(outW) * outH);
                                    if (outW == canvasW && outH == canvasH) {
                                        mf.pixelsBGRA = compCanvas;
                                    } else {
                                        for (UINT oy = 0; oy < outH; ++oy) {
                                            UINT sy = (std::min)(canvasH - 1u, static_cast<UINT>(oy / scale));
                                            for (UINT ox = 0; ox < outW; ++ox) {
                                                UINT sx = (std::min)(canvasW - 1u, static_cast<UINT>(ox / scale));
                                                mf.pixelsBGRA[static_cast<size_t>(oy) * outW + ox] =
                                                    compCanvas[static_cast<size_t>(sy) * canvasW + sx];
                                            }
                                        }
                                    }
                                    totalBytes += frameBytes;
                                    decoded->frames.push_back(std::move(mf));

                                    if (disposal == 2) {
                                        for (UINT y = 0; y < fh && (fTop + y) < canvasH; ++y) {
                                            uint32_t* dRow = &compCanvas[static_cast<size_t>(fTop + y) * canvasW + fLeft];
                                            for (UINT x = 0; x < fw && (fLeft + x) < canvasW; ++x) dRow[x] = 0u;
                                        }
                                    } else if (disposal == 3 && !prevCanvas.empty()) {
                                        compCanvas = prevCanvas;
                                    }
                                }
                            }
                        }
                        pConv->Release();
                    }
                    pFrame->Release();
                }
            } else {
                Wh_Log(L"Custom background rejected due to oversized canvas (%ux%u)", canvasW, canvasH);
            }
        }
        pDec->Release();
    }
    pWic->Release();

    if (!decoded->frames.empty()) {
        {
            std::lock_guard<std::mutex> lock(g_bgMediaCacheMutex);
            g_bgMediaCache = decoded;
        }
        state->bgMedia = std::move(decoded);
        state->bgFrameIndex = 0;
        if (state->bgMedia->frames.size() > 1 && state->hDlg && IsWindow(state->hDlg)) {
            SetTimer(state->hDlg, kTimerBgMedia, std::clamp(state->bgMedia->frames[0].delayMs, 25u, 2000u), nullptr);
        }
    }
}

void StepCustomBackgroundAnimation(RunDialogState* state) {
    if (!state || !state->bgMedia || state->bgMedia->frames.size() <= 1 || !state->hDlg || !IsWindow(state->hDlg)) return;
    if (!IsWindowVisible(state->hDlg) || IsIconic(state->hDlg)) return;
    state->bgFrameIndex = (state->bgFrameIndex + 1) % state->bgMedia->frames.size();
    UINT nextDelay = std::clamp(state->bgMedia->frames[state->bgFrameIndex].delayMs, 25u, 2000u);
    SetTimer(state->hDlg, kTimerBgMedia, nextDelay, nullptr);
    RefreshDialogVisual(state->hDlg, state, true);
}
UINT DetectMonitorTaskbarEdge(HMONITOR, const MONITORINFO& mi) {
    int leftInset   = mi.rcWork.left - mi.rcMonitor.left;
    int rightInset  = mi.rcMonitor.right - mi.rcWork.right;
    int topInset    = mi.rcWork.top - mi.rcMonitor.top;
    int bottomInset = mi.rcMonitor.bottom - mi.rcWork.bottom;

    if (leftInset > 0 && leftInset >= rightInset && leftInset >= topInset && leftInset >= bottomInset) {
        return ABE_LEFT;
    }
    if (rightInset > 0 && rightInset >= leftInset && rightInset >= topInset && rightInset >= bottomInset) {
        return ABE_RIGHT;
    }
    if (topInset > 0 && topInset >= bottomInset) {
        return ABE_TOP;
    }
    if (bottomInset > 0) {
        return ABE_BOTTOM;
    }

    // Fallback for auto-hide taskbar
    APPBARDATA abd = { sizeof(abd) };
    if (SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
        if (abd.uEdge == ABE_LEFT || abd.uEdge == ABE_RIGHT || abd.uEdge == ABE_TOP || abd.uEdge == ABE_BOTTOM) {
            return abd.uEdge;
        }
    }
    if (HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        RECT rcTray = {};
        if (GetWindowRect(hTray, &rcTray)) {
            int tw = rcTray.right - rcTray.left;
            int th = rcTray.bottom - rcTray.top;
            if (th > tw) {
                return (rcTray.left <= mi.rcMonitor.left + 16) ? ABE_LEFT : ABE_RIGHT;
            }
            if (rcTray.top <= mi.rcMonitor.top + 16 && rcTray.bottom < mi.rcMonitor.bottom - 16) {
                return ABE_TOP;
            }
        }
    }
    return ABE_BOTTOM;
}

// Computes the effective taskbar-safe work area on hMon, accounting for Auto-Hide taskbars,
// multi-monitor SecondaryTrayWnd bars, and transparent/dock/Windhawk-styled taskbars where
// mi.rcWork equals mi.rcMonitor even though the taskbar occupies screen space at the monitor edge.
void GetEffectiveMonitorWorkArea(HMONITOR hMon, UINT dpi, RECT* outWork, UINT* outEdge = nullptr) {
    MONITORINFO mi = { sizeof(mi) };
    RECT rcMon = {};
    RECT rcWork = {};
    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        rcMon = mi.rcMonitor;
        rcWork = mi.rcWork;
    } else {
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &rcWork, 0);
        rcMon = rcWork;
        mi.rcMonitor = rcMon;
        mi.rcWork = rcWork;
    }

    UINT detectedEdge = DetectMonitorTaskbarEdge(hMon, mi);
    const int monW = rcMon.right - rcMon.left;
    const int monH = rcMon.bottom - rcMon.top;
    const int minSlice = DpiScale(4, dpi);

    auto applyTaskbarRect = [&](const RECT& rcBar, bool isVisibleWnd) {
        int bw = rcBar.right - rcBar.left;
        int bh = rcBar.bottom - rcBar.top;
        if (bw <= 0 || bh <= 0 || monW <= 0 || monH <= 0) return;

        RECT rcInter = {};
        bool intersects = IntersectRect(&rcInter, &rcBar, &rcMon) != FALSE;

        if (bh > bw && bw <= monW / 3) {
            int thickness = std::clamp(bw, DpiScale(32, dpi), DpiScale(120, dpi));
            int centerX = (rcBar.left + rcBar.right) / 2;
            if (centerX < rcMon.left + monW / 2) {
                detectedEdge = ABE_LEFT;
                if (isVisibleWnd) {
                    int safeLeft = (intersects && (rcInter.right - rcMon.left) > minSlice)
                        ? (int)rcInter.right
                        : ((int)rcMon.left + thickness);
                    rcWork.left = (std::max)(rcWork.left, (LONG)safeLeft);
                }
            } else {
                detectedEdge = ABE_RIGHT;
                if (isVisibleWnd) {
                    int safeRight = (intersects && (rcMon.right - rcInter.left) > minSlice)
                        ? (int)rcInter.left
                        : ((int)rcMon.right - thickness);
                    rcWork.right = (std::min)(rcWork.right, (LONG)safeRight);
                }
            }
        } else if (bw >= bh && bh <= monH / 3) {
            int thickness = std::clamp(bh, DpiScale(36, dpi), DpiScale(120, dpi));
            int centerY = (rcBar.top + rcBar.bottom) / 2;
            if (centerY < rcMon.top + monH / 2) {
                detectedEdge = ABE_TOP;
                if (isVisibleWnd) {
                    int safeTop = (intersects && (rcInter.bottom - rcMon.top) > minSlice)
                        ? (int)rcInter.bottom
                        : ((int)rcMon.top + thickness);
                    rcWork.top = (std::max)(rcWork.top, (LONG)safeTop);
                }
            } else {
                detectedEdge = ABE_BOTTOM;
                if (isVisibleWnd) {
                    int safeBottom = (intersects && (rcMon.bottom - rcInter.top) > minSlice)
                        ? (int)rcInter.top
                        : ((int)rcMon.bottom - thickness);
                    rcWork.bottom = (std::min)(rcWork.bottom, (LONG)safeBottom);
                }
            }
        }
    };

    auto applyTrayWindow = [&](HWND hTray) {
        if (!hTray || !IsWindow(hTray)) return;
        RECT rcTray = {};
        if (!GetWindowRect(hTray, &rcTray)) return;
        RECT rcExt = {};
        if (SUCCEEDED(DwmGetWindowAttribute(hTray, DWMWA_EXTENDED_FRAME_BOUNDS, &rcExt, sizeof(rcExt)))) {
            if ((rcExt.right - rcExt.left) > 0 && (rcExt.bottom - rcExt.top) > 0) {
                UnionRect(&rcTray, &rcTray, &rcExt);
            }
        }
        RECT rcInter = {};
        bool onThisMon = !hMon ||
                         MonitorFromWindow(hTray, MONITOR_DEFAULTTONEAREST) == hMon ||
                         IntersectRect(&rcInter, &rcTray, &rcMon) != FALSE;
        if (onThisMon) {
            applyTaskbarRect(rcTray, true);
        }
    };

    if (HWND hPrimaryTray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        applyTrayWindow(hPrimaryTray);
    }

    for (HWND hSecTray = FindWindowExW(nullptr, nullptr, L"SecondaryTrayWnd", nullptr);
         hSecTray != nullptr;
         hSecTray = FindWindowExW(nullptr, hSecTray, L"SecondaryTrayWnd", nullptr)) {
        applyTrayWindow(hSecTray);
    }

    APPBARDATA abd = { sizeof(abd) };
    if (SHAppBarMessage(ABM_GETTASKBARPOS, &abd)) {
        RECT rcInter = {};
        if (!hMon || MonitorFromRect(&abd.rc, MONITOR_DEFAULTTONEAREST) == hMon ||
            IntersectRect(&rcInter, &abd.rc, &rcMon) != FALSE) {
            applyTaskbarRect(abd.rc, true);
        }
    }

    // Final safety floor for transparent/auto-hide/Windhawk-styled taskbars where mi.rcWork == mi.rcMonitor:
    // ensure the Run dialog never overlaps the taskbar Z-order band and gets rendered behind it.
    int minBarReserve = DpiScale(52, dpi);
    int edgeTol = DpiScale(8, dpi);
    if (detectedEdge == ABE_BOTTOM && rcWork.bottom >= rcMon.bottom - edgeTol) {
        rcWork.bottom = rcMon.bottom - minBarReserve;
    } else if (detectedEdge == ABE_TOP && rcWork.top <= rcMon.top + edgeTol) {
        rcWork.top = rcMon.top + minBarReserve;
    } else if (detectedEdge == ABE_LEFT && rcWork.left <= rcMon.left + edgeTol) {
        rcWork.left = rcMon.left + minBarReserve;
    } else if (detectedEdge == ABE_RIGHT && rcWork.right >= rcMon.right - edgeTol) {
        rcWork.right = rcMon.right - minBarReserve;
    }

    if (rcWork.right - rcWork.left < DpiScale(200, dpi) ||
        rcWork.bottom - rcWork.top < DpiScale(160, dpi)) {
        rcWork = mi.rcWork;
    }

    if (outWork) *outWork = rcWork;
    if (outEdge) *outEdge = detectedEdge;
}

void GetDefaultTaskbarAnchoredPosition(HWND hDlg, int width, int height, UINT dpi,
                                       int* outX, int* outY, bool* outAnchoredTop = nullptr,
                                       bool classicCorner = false,
                                       std::wstring_view posMode = L"auto") {
    HWND hOwner = hDlg ? GetWindow(hDlg, GW_OWNER) : nullptr;
    HWND hRefWnd = (g_isTaskManagerProcess && hOwner && IsWindow(hOwner)) ? hOwner : hDlg;
    HMONITOR hMon = MonitorFromWindow(hRefWnd, MONITOR_DEFAULTTONEAREST);
    RECT rcWork = {};
    UINT edge = ABE_BOTTOM;
    GetEffectiveMonitorWorkArea(hMon, dpi, &rcWork, &edge);

    int gap = DpiScale(12, dpi);
    int workW = rcWork.right - rcWork.left;
    int workH = rcWork.bottom - rcWork.top;

    if (posMode == L"bottom_left") {
        *outX = rcWork.left + gap;
        *outY = rcWork.bottom - height - gap;
        if (outAnchoredTop) *outAnchoredTop = false;
        return;
    }
    if (posMode == L"bottom_center") {
        *outX = rcWork.left + (workW - width) / 2;
        *outY = rcWork.bottom - height - gap;
        if (outAnchoredTop) *outAnchoredTop = false;
        return;
    }
    if (posMode == L"bottom_right") {
        *outX = rcWork.right - width - gap;
        *outY = rcWork.bottom - height - gap;
        if (outAnchoredTop) *outAnchoredTop = false;
        return;
    }
    if (posMode == L"top_left") {
        *outX = rcWork.left + gap;
        *outY = rcWork.top + gap;
        if (outAnchoredTop) *outAnchoredTop = true;
        return;
    }
    if (posMode == L"top_center") {
        *outX = rcWork.left + (workW - width) / 2;
        *outY = rcWork.top + gap;
        if (outAnchoredTop) *outAnchoredTop = true;
        return;
    }
    if (posMode == L"top_right") {
        *outX = rcWork.right - width - gap;
        *outY = rcWork.top + gap;
        if (outAnchoredTop) *outAnchoredTop = true;
        return;
    }
    if (posMode == L"center") {
        *outX = rcWork.left + (workW - width) / 2;
        *outY = rcWork.top + (workH - height) / 2;
        if (outAnchoredTop) *outAnchoredTop = false;
        return;
    }

    if (classicCorner) {
        // Windows Classic Run positioning per taskbar edge:
        // - Top taskbar    -> Top-Left
        // - Right taskbar  -> Bottom-Right (to the left of the right taskbar)
        // - Left / Bottom  -> Bottom-Left (to the right of the left taskbar / above bottom taskbar)
        if (edge == ABE_TOP) {
            *outX = rcWork.left + gap;
            *outY = rcWork.top + gap;
            if (outAnchoredTop) *outAnchoredTop = true;
        } else if (edge == ABE_RIGHT) {
            *outX = rcWork.right - width - gap;
            *outY = rcWork.bottom - height - gap;
            if (outAnchoredTop) *outAnchoredTop = false;
        } else {
            *outX = rcWork.left + gap;
            *outY = rcWork.bottom - height - gap;
            if (outAnchoredTop) *outAnchoredTop = false;
        }
        return;
    }

    // Modern Pill Mode: always anchored cleanly at Bottom-Center of the effective work area
    *outX = rcWork.left + (workW - width) / 2;
    *outY = rcWork.bottom - height - gap;
    if (outAnchoredTop) *outAnchoredTop = false;
}

void SaveDialogAnchorPosition(const RunDialogState* state) {
    if (!state || !state->settings.rememberPosition) return;
    if (state->normalX <= -10000 || state->normalY <= -10000) return;
    int anchorY = state->anchoredTop ? state->normalY : (state->normalY + state->totalHeight);
    Wh_SetIntValue(GetUserOverrideKey(L"savedPosX").c_str(), state->normalX);
    Wh_SetIntValue(GetUserOverrideKey(L"savedAnchorY").c_str(), anchorY);
    Wh_SetIntValue(GetUserOverrideKey(L"savedAnchoredTop").c_str(), state->anchoredTop ? 1 : 0);
    Wh_SetIntValue(GetUserOverrideKey(L"hasSavedPos").c_str(), 1);
}

void ClampDialogToMonitorWorkArea(HWND hDlg, int* inOutX, int* inOutY, int width, int height, UINT dpi,
                                  bool useTargetPointMonitor = false) {
    HMONITOR hMon = nullptr;
    if (useTargetPointMonitor && inOutX && inOutY) {
        POINT ptCenter = { *inOutX + width / 2, *inOutY + height / 2 };
        hMon = MonitorFromPoint(ptCenter, MONITOR_DEFAULTTONEAREST);
    }
    if (!hMon) {
        HWND hOwner = hDlg ? GetWindow(hDlg, GW_OWNER) : nullptr;
        HWND hRefWnd = (g_isTaskManagerProcess && hOwner && IsWindow(hOwner)) ? hOwner : hDlg;
        hMon = MonitorFromWindow(hRefWnd, MONITOR_DEFAULTTONEAREST);
    }
    RECT rcWork = {};
    GetEffectiveMonitorWorkArea(hMon, dpi, &rcWork, nullptr);

    int margin = DpiScale(12, dpi);

    if (*inOutY + height > rcWork.bottom - margin) {
        *inOutY = rcWork.bottom - height - margin;
    }
    if (*inOutY < rcWork.top + margin) {
        *inOutY = rcWork.top + margin;
    }
    if (*inOutX + width > rcWork.right - margin) {
        *inOutX = rcWork.right - width - margin;
    }
    if (*inOutX < rcWork.left + margin) {
        *inOutX = rcWork.left + margin;
    }
}

void StartDialogOpenAnimation(RunDialogState* state) {
    if (!state || !state->hDlg || !IsWindow(state->hDlg)) return;
    // lv: opened by the compositor (slow, fast, slow, with a fade), in place.
    if (lvgpu::Engine* gpu = LvGpuFor(state->hDlg)) {
        KillTimer(state->hDlg, kTimerOpenAnim);
        state->closingAnimActive = false;
        state->openAnimActive = false;
        state->animAlpha = 1.0f;
        lvgpu::g_motion.Reset();
        gpu->PlayOpen(state->anchoredTop);
        return;
    }
    state->closingAnimActive = false;
    state->openAnimActive = true;
    state->openAnimStartTick = GetTickCount64();
    state->animAlpha = 0.08f;
    SetTimer(state->hDlg, kTimerOpenAnim, 12, nullptr);
}

void PlayDialogCloseAnimationSync(HWND hDlg, RunDialogState* state) {
    if (!state || !hDlg || !IsWindow(hDlg) || !IsWindowVisible(hDlg) || IsIconic(hDlg)) return;
    if (GetWindowThreadProcessId(hDlg, nullptr) != GetCurrentThreadId()) return;
    if (state->closingAnimActive) return;

    KillTimer(hDlg, kTimerOpenAnim);
    state->openAnimActive = false;
    state->closingAnimActive = true;

    // lv: the open in reverse, a bit quicker, by the compositor.
    if (lvgpu::Engine* gpu = LvGpuFor(hDlg)) {
        gpu->PlayClose(state->anchoredTop);
        state->closingAnimActive = false;
        return;
    }

    // Ensure the cached premultiplied bitmap is up-to-date before sliding/fading via UpdateLayeredWindow
    PresentDialogWindow(hDlg, state, true, state->normalX, state->normalY);

    ULONGLONG startTick = GetTickCount64();
    constexpr float kCloseDurationMs = 90.0f;
    int maxSlide = DpiScaleS(10, state) * (state->anchoredTop ? -1 : 1);

    while (IsWindow(hDlg)) {
        float t = std::clamp((float)(GetTickCount64() - startTick) / kCloseDurationMs, 0.0f, 1.0f);
        float ease = 1.0f - t * t;
        state->animAlpha = ease * 0.92f;
        int curY = state->normalY + (int)std::round((1.0f - ease) * maxSlide);

        PresentDialogWindow(hDlg, state, false, state->normalX, curY);
        if (t >= 1.0f) break;
        if (FAILED(DwmFlush())) {
            Sleep(12);
        }
    }
    state->closingAnimActive = false;
}

void ResizeDialogPreservingBottomAnchor(RunDialogState* state, int oldHeight) {
    if (!state || !state->hDlg || !IsWindow(state->hDlg)) return;
    int dlgW = GetDlgWidth(state);
    int prevW = (state->lastCommittedW > 0) ? state->lastCommittedW : dlgW;
    RECT rcCur = {};
    GetWindowRect(state->hDlg, &rcCur);
    int curW = rcCur.right - rcCur.left;
    int curH = rcCur.bottom - rcCur.top;
    bool posMatches = (rcCur.left == state->renderX && rcCur.top == state->renderY);
    if (oldHeight == state->totalHeight && prevW == dlgW && curW == dlgW && curH == state->totalHeight && posMatches) {
        return;
    }

    if (!state->userMoved && !state->settings.rememberPosition) {
        if (state->settings.dialogPosition != L"center") {
            // Recompute exact configured anchor (bottom_left, bottom_center, bottom_right, top_*, auto)
            // so growing/shrinking suggestions never accumulate drift or lose edge alignment.
            int anchorX = state->normalX;
            int anchorY = state->normalY;
            bool anchoredTop = state->anchoredTop;
            GetDefaultTaskbarAnchoredPosition(
                state->hDlg, dlgW, state->totalHeight, state->dpi,
                &anchorX, &anchorY, &anchoredTop,
                UsesClassicAutoPosition(state->settings),
                EffectiveDialogPosition(state->settings));
            ClampDialogToMonitorWorkArea(state->hDlg, &anchorX, &anchorY, dlgW, state->totalHeight, state->dpi, false);
            state->normalX = anchorX;
            state->normalY = anchorY;
            state->anchoredTop = anchoredTop;
        } else {
            // Screen Center: keep horizontal center exact while preserving the bottom of the input bar
            // so the text box stays steady under the user's eyes as suggestions grow/shrink above it.
            int centerX = state->normalX;
            int dummyY = state->normalY;
            GetDefaultTaskbarAnchoredPosition(
                state->hDlg, dlgW, state->totalHeight, state->dpi,
                &centerX, &dummyY, nullptr,
                UsesClassicAutoPosition(state->settings),
                EffectiveDialogPosition(state->settings));
            state->normalX = centerX;
            state->normalY += (oldHeight - state->totalHeight);
            ClampDialogToMonitorWorkArea(state->hDlg, &state->normalX, &state->normalY, dlgW, state->totalHeight, state->dpi, false);
        }
    } else {
        if (prevW != dlgW) {
            const std::wstring& posMode = state->settings.dialogPosition;
            if (posMode == L"bottom_left" || posMode == L"top_left") {
                // Keep left edge fixed
            } else if (posMode == L"bottom_right" || posMode == L"top_right") {
                state->normalX += (prevW - dlgW);
            } else {
                state->normalX += (prevW - dlgW) / 2;
            }
        }
        if (!state->anchoredTop) {
            state->normalY += (oldHeight - state->totalHeight);
        }
        ClampDialogToMonitorWorkArea(state->hDlg, &state->normalX, &state->normalY, dlgW, state->totalHeight, state->dpi, true);
    }

    if (!IsIconic(state->hDlg)) {
        int targetX = state->normalX;
        int targetY = state->normalY;
        if (state->openAnimActive) {
            float t = std::clamp((float)(GetTickCount64() - state->openAnimStartTick) / 155.0f, 0.0f, 1.0f);
            float ease = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
            targetY += (int)std::round((1.0f - ease) * DpiScaleS(10, state) * (state->anchoredTop ? -1.0f : 1.0f));
        }
        state->renderX = targetX;
        state->renderY = targetY;
        state->lastCommittedW = dlgW;
        state->hasCommittedPos = true;

        if (state->useLayeredPresentation) {
            // UpdateLayeredWindow atomically commits position, size, and alpha pixels in one DWM frame
            // without firing an intermediate SetWindowPos move that external/shell hooks can re-center.
            PresentDialogWindow(state->hDlg, state, true, targetX, targetY);
            SetWindowPos(state->hDlg, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        } else {
            state->isInternalMove = true;
            SetWindowPos(state->hDlg, HWND_TOPMOST, targetX, targetY, dlgW, state->totalHeight,
                         SWP_NOACTIVATE);
            state->isInternalMove = false;
            PresentDialogWindow(state->hDlg, state, true, targetX, targetY);
        }
    }
}

void ForceFocusModernEdit(HWND hDlg, RunDialogState* state) {
    if (!hDlg || !state || !state->hModernEdit || !IsWindow(state->hModernEdit)) return;
    if (state->isBrowsingFile || g_hActiveGearMenu.load() != nullptr) return;

    HWND hFg = GetForegroundWindow();
    if (hFg != hDlg) {
        g_internalActivation = true;
        if (SetForegroundWindow_Orig) {
            SetForegroundWindow_Orig(hDlg);
        } else {
            SetForegroundWindow(hDlg);
        }
        SetActiveWindow(hDlg);
        g_internalActivation = false;
    } else if (GetActiveWindow() != hDlg) {
        SetActiveWindow(hDlg);
    }

    if (GetFocus() != state->hModernEdit) {
        SendMessageW(hDlg, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(state->hModernEdit), TRUE);
        SetFocus(state->hModernEdit);
    }
}

void MinimizeRunDialog(RunDialogState* state) {
    if (!state || !state->hDlg || !IsWindow(state->hDlg)) return;
    CloseActiveGearMenu();
    ULONGLONG now = GetTickCount64();
    if (now - g_lastToggleTick.load() < 250) return;

    if (state->settings.taskbarIconMode == TaskbarIconMode::Close) {
        CloseRunDialog(state->hDlg);
        return;
    }

    g_dlgIsForeground.store(false);
    g_deactivatedByTaskbarTick.store(0);
    g_lastToggleTick.store(now);

    if (!state->hasCommittedPos && !IsIconic(state->hDlg) && !state->openAnimActive && !state->closingAnimActive) {
        RECT rc = {};
        GetWindowRect(state->hDlg, &rc);
        if (rc.left > -10000 && rc.top > -10000) {
            state->normalX = rc.left;
            state->normalY = rc.top;
        }
    }

    PlayDialogCloseAnimationSync(state->hDlg, state);

    DisableWindowDwmTransitions(state->hDlg);
    SetWindowDwmCloak(state->hDlg, true);

    g_internalActivation = true;
    if (ShowWindow_Orig) {
        ShowWindow_Orig(state->hDlg, SW_MINIMIZE);
    } else {
        ShowWindow(state->hDlg, SW_MINIMIZE);
    }
    g_internalActivation = false;
    state->animAlpha = 1.0f;
    state->renderX = state->normalX;
    state->renderY = state->normalY;
}

void RestoreRunDialog(RunDialogState* state) {
    if (!state || !state->hDlg || !IsWindow(state->hDlg)) return;
    ULONGLONG now = GetTickCount64();
    if (now - g_lastToggleTick.load() < 250) return;
    g_lastToggleTick.store(now);

    DisableWindowDwmTransitions(state->hDlg);
    SetWindowDwmCloak(state->hDlg, true);

    int dlgW = GetDlgWidth(state);
    ClampDialogToMonitorWorkArea(state->hDlg, &state->normalX, &state->normalY, dlgW, state->totalHeight, state->dpi);

    g_internalActivation = true;
    if (IsIconic(state->hDlg)) {
        if (ShowWindow_Orig) {
            ShowWindow_Orig(state->hDlg, SW_RESTORE);
        } else {
            ShowWindow(state->hDlg, SW_RESTORE);
        }
    }

    if (NeedsBackdropSnapshot(state)) {
        CaptureCleanMonitorBackdrop(state->hDlg, true);
        state->backdropLightSample = SampleBackdropLuminanceFromSnap(
            state->normalX, state->normalY, dlgW, state->totalHeight, state->backdropLightSample);
        state->lastTopologySig = GetBackdropWindowTopologySignature(state->hDlg);
    }
    state->pendingTopologyRecapture = false;

    LONG_PTR style = GetWindowLongPtrW(state->hDlg, GWL_STYLE);
    style &= ~(WS_CAPTION | WS_THICKFRAME | WS_MAXIMIZEBOX | WS_CLIPCHILDREN | WS_DLGFRAME | WS_BORDER);
    style |= (WS_SYSMENU | WS_MINIMIZEBOX);
    SetWindowLongPtrW(state->hDlg, GWL_STYLE, style);

    ApplyWindowAppearance(state->hDlg, state);

    StartDialogOpenAnimation(state);
    int startSlideOff = LvGpuFor(state->hDlg) ? 0 : DpiScaleS(10, state) * (state->anchoredTop ? -1 : 1);
    state->renderX = state->normalX;
    state->renderY = state->normalY + startSlideOff;
    state->lastCommittedW = dlgW;
    state->hasCommittedPos = true;

    state->isInternalMove = true;
    SetWindowPos(state->hDlg, HWND_TOPMOST,
                 state->renderX, state->renderY,
                 dlgW, state->totalHeight,
                 SWP_SHOWWINDOW | SWP_FRAMECHANGED);
    state->isInternalMove = false;

    state->caretVisible = true;
    PresentDialogWindow(state->hDlg, state, true, state->renderX, state->renderY);
    SetWindowDwmCloak(state->hDlg, false);
    LvGpuShow(state->hDlg, true);

    if (SwitchToThisWindow_Orig) {
        SwitchToThisWindow_Orig(state->hDlg, TRUE);
    }
    if (SetForegroundWindow_Orig) {
        SetForegroundWindow_Orig(state->hDlg);
    } else {
        SetForegroundWindow(state->hDlg);
    }

    g_internalActivation = false;
    g_dlgIsForeground.store(true);
    g_deactivatedByTaskbarTick.store(0);

    if (state->hModernEdit) {
        SetFocus(state->hModernEdit);
        SendMessageW(state->hModernEdit, EM_SETSEL, 0, -1);
    }
    RefreshDialogVisual(state->hDlg, state);
}

void OpenBrowseExecutableDialog(RunDialogState* state, bool autoExecute = false) {
    if (!CanContinueRunDialog(state) || !state->hDlg || state->isBrowsingFile) return;
    HWND hDlg = state->hDlg;
    state->isBrowsingFile = true;
    g_isBrowsingFile.store(true);

    wchar_t filePath[MAX_PATH] = {};

    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hDlg;
    ofn.lpstrFilter = state->i18n.browseFilter;
    ofn.lpstrFile = filePath;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = state->i18n.browseTitle;
    ofn.lpstrDefExt = L"exe";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_EXPLORER;

    BOOL picked = GetOpenFileNameW(&ofn);

    g_isBrowsingFile.store(false);
    state->isBrowsingFile = false;
    if (!CanContinueRunDialog(state) || g_hActiveRunDlg.load() != hDlg) return;

    if (picked && filePath[0] != L'\0') {
        std::wstring formattedPath = filePath;
        if (formattedPath.find(L' ') != std::wstring::npos && formattedPath.front() != L'"') {
            formattedPath = L"\"" + formattedPath + L"\"";
        }

        state->suppressSuggestionUpdate = true;
        if (state->hModernEdit && IsWindow(state->hModernEdit)) {
            SetWindowTextW(state->hModernEdit, formattedPath.c_str());
            SendMessageW(state->hModernEdit, EM_SETSEL, formattedPath.size(), formattedPath.size());
        }
        state->suppressSuggestionUpdate = false;
        SyncInputToNativeCombo(state, formattedPath.c_str());
        state->selectedRow = -1;

        if (autoExecute) {
            ExecuteCommandImmediate(state, formattedPath);
            return;
        }
    }

    if (IsWindow(hDlg)) {
        if (state->hModernEdit && IsWindow(state->hModernEdit)) {
            SetFocus(state->hModernEdit);
        }
        state->caretVisible = true;
        RefreshDialogVisual(hDlg, state);
    }
}

void LoadHistoryItems(RunDialogState* state);
ActionButtonsLayout GetActionButtonsLayout(const RunDialogState* state);


struct StoredTimestampEntry {
    ULONGLONG fileTime = 0;
    std::wstring cmdKey;
    std::wstring displayCmd;
};

std::vector<StoredTimestampEntry> LoadStoredTimestamps() {
    std::vector<StoredTimestampEntry> entries;
    int count = std::clamp(Wh_GetIntValue(GetHistoryCountStorageKey().c_str(), 0), 0, (int)kMaxMruEntries);
    for (int i = 0; i < count; ++i) {
        wchar_t timeBuf[64] = {};

        std::wstring kTime = GetHistoryItemFieldKey(L"Time", (size_t)i);
        std::wstring kKey  = GetHistoryItemFieldKey(L"Key",  (size_t)i);
        std::wstring kCmd  = GetHistoryItemFieldKey(L"Cmd",  (size_t)i);

        if (Wh_GetStringValue(kTime.c_str(), timeBuf, ARRAYSIZE(timeBuf)) == 0 || timeBuf[0] == L'\0') {
            continue;
        }
        const auto savedKey = ReadStoredRunText(kKey);
        if (savedKey.empty()) continue;
        const auto savedCommand = ReadStoredRunText(kCmd);

        wchar_t* endPtr = nullptr;
        ULONGLONG ftVal = wcstoull(timeBuf, &endPtr, 10);
        std::wstring key = NormalizeCmdKey(savedKey);
        std::wstring origCmd = TrimCommandString(savedCommand.empty() ? savedKey : savedCommand);
        if (ftVal != 0 && !key.empty()) {
            if (origCmd.empty()) origCmd = key;
            entries.push_back({ ftVal, std::move(key), std::move(origCmd) });
        }
    }
    return entries;
}

void SaveStoredTimestamps(const std::vector<StoredTimestampEntry>& entries) {
    if (entries.empty()) {
        DeleteAllStoredHistoryTimestampValues();
        return;
    }

    int oldCount = std::clamp(Wh_GetIntValue(GetHistoryCountStorageKey().c_str(), 0), 0, (int)kMaxMruEntries);
    size_t newCount = (std::min)(entries.size(), kMaxMruEntries);

    for (size_t i = 0; i < newCount; ++i) {
        wchar_t numBuf[32] = {};
        swprintf_s(numBuf, L"%llu", entries[i].fileTime);
        const std::wstring& disp = entries[i].displayCmd.empty() ? entries[i].cmdKey : entries[i].displayCmd;

        Wh_SetStringValue(GetHistoryItemFieldKey(L"Time", i).c_str(), numBuf);
        Wh_SetStringValue(GetHistoryItemFieldKey(L"Key",  i).c_str(), entries[i].cmdKey.c_str());
        Wh_SetStringValue(GetHistoryItemFieldKey(L"Cmd",  i).c_str(), disp.c_str());
    }
    for (size_t i = newCount; i < (size_t)oldCount; ++i) {
        Wh_DeleteValue(GetHistoryItemFieldKey(L"Time", i).c_str());
        Wh_DeleteValue(GetHistoryItemFieldKey(L"Key",  i).c_str());
        Wh_DeleteValue(GetHistoryItemFieldKey(L"Cmd",  i).c_str());
    }
    Wh_DeleteValue(GetHistoryStorageKey().c_str());
    Wh_SetIntValue(GetHistoryCountStorageKey().c_str(), (int)newCount);
}

void SaveCommandTimestamp(const std::wstring& cmd) {
    std::wstring cleanCmd = TrimCommandString(cmd);
    std::wstring keyName = NormalizeCmdKey(cleanCmd);
    if (keyName.empty()) return;

    RemoveCommandFromHiddenMru(cleanCmd);

    FILETIME ft = {};
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER uli = {};
    uli.LowPart  = ft.dwLowDateTime;
    uli.HighPart = ft.dwHighDateTime;

    auto entries = LoadStoredTimestamps();
    entries.erase(
        std::remove_if(entries.begin(), entries.end(),
                       [&](const StoredTimestampEntry& e) { return e.cmdKey == keyName; }),
        entries.end());
    entries.insert(entries.begin(), { uli.QuadPart, keyName, cleanCmd });
    if (entries.size() > kMaxMruEntries) {
        entries.resize(kMaxMruEntries);
    }
    SaveStoredTimestamps(entries);
}

std::wstring FormatHistoryTimestamp(const FILETIME& ftUtc, const wchar_t* todayPrefix) {
    SYSTEMTIME utc{}, local{}, now{};
    if (!FileTimeToSystemTime(&ftUtc, &utc) ||
        !SystemTimeToTzSpecificLocalTimeEx(nullptr, &utc, &local)) {
        return {};
    }
    GetLocalTime(&now);

    wchar_t timePattern[128]{}, time[256]{};
    const bool hasShortTime = GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SSHORTTIME,
                                              timePattern, ARRAYSIZE(timePattern)) > 0;
    if (!GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, hasShortTime ? 0 : TIME_NOSECONDS, &local,
                         hasShortTime ? timePattern : nullptr, time, ARRAYSIZE(time))) {
        swprintf_s(time, L"%02u:%02u", static_cast<unsigned>(local.wHour), static_cast<unsigned>(local.wMinute));
    }
    if (local.wYear == now.wYear && local.wMonth == now.wMonth && local.wDay == now.wDay) {
        return std::wstring(todayPrefix) + L", " + time;
    }
    wchar_t date[256]{};
    if (!GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &local, nullptr,
                         date, ARRAYSIZE(date), nullptr)) {
        swprintf_s(date, L"%04u-%02u-%02u", static_cast<unsigned>(local.wYear),
                   static_cast<unsigned>(local.wMonth), static_cast<unsigned>(local.wDay));
    }
    return std::wstring(date) + L" " + time;
}

std::wstring LookupOrInitTimestamp(const std::wstring& cmd,
                                   const FILETIME& fallbackMruTime,
                                   const wchar_t* todayPrefix,
                                   std::vector<StoredTimestampEntry>& entries,
                                   bool* outModified) {
    std::wstring cleanCmd = TrimCommandString(cmd);
    std::wstring keyName = NormalizeCmdKey(cleanCmd);
    if (keyName.empty()) return L"";

    for (auto& entry : entries) {
        if (entry.cmdKey == keyName && entry.fileTime != 0) {
            if (entry.displayCmd == entry.cmdKey && cleanCmd != keyName) {
                entry.displayCmd = cleanCmd;
                if (outModified) *outModified = true;
            }
            ULARGE_INTEGER uli = {};
            uli.QuadPart = entry.fileTime;
            FILETIME ft = { uli.LowPart, uli.HighPart };
            return FormatHistoryTimestamp(ft, todayPrefix);
        }
    }

    ULARGE_INTEGER uli = {};
    uli.LowPart  = fallbackMruTime.dwLowDateTime;
    uli.HighPart = fallbackMruTime.dwHighDateTime;
    if (uli.QuadPart == 0) {
        FILETIME ftNow = {};
        GetSystemTimeAsFileTime(&ftNow);
        uli.LowPart  = ftNow.dwLowDateTime;
        uli.HighPart = ftNow.dwHighDateTime;
    }

    FILETIME ft = { uli.LowPart, uli.HighPart };
    if (entries.size() < kMaxMruEntries) {
        entries.push_back({ uli.QuadPart, keyName, cleanCmd });
        if (outModified) *outModified = true;
    }

    return FormatHistoryTimestamp(ft, todayPrefix);
}

void CloseRunDialog(HWND hDlg) {
    CloseActiveGearMenu();
    if (!hDlg || !IsWindow(hDlg)) return;
    const bool sameThread = GetWindowThreadProcessId(hDlg, nullptr) == GetCurrentThreadId();
    auto* state = sameThread ? reinterpret_cast<RunDialogState*>(GetPropW(hDlg, L"WindhawkModernRunState")) : nullptr;
    RunDialogCallback callback(state);
    DisableWindowDwmTransitions(hDlg);
    if (sameThread) {
        if (CanContinueRunDialog(state)) {
            SaveDialogAnchorPosition(state);
            PlayDialogCloseAnimationSync(hDlg, state);
            if (state->detached) return;
            state->animAlpha = 0.0f;
            PresentDialogWindow(hDlg, state, false, state->renderX, state->renderY);
        }
        if (state && state->detached) return;
        SetWindowDwmCloak(hDlg, true);
        DwmFlush();
        g_internalActivation = true;
        if (ShowWindow_Orig) {
            ShowWindow_Orig(hDlg, SW_HIDE);
        } else {
            ShowWindow(hDlg, SW_HIDE);
        }
        g_internalActivation = false;
    } else {
        SetWindowDwmCloak(hDlg, true);
    }
    HWND expected = hDlg;
    g_hActiveRunDlg.compare_exchange_strong(expected, nullptr);
    HWND hCancel = GetDlgItem(hDlg, IDCANCEL);
    if (hCancel) EnableWindow(hCancel, TRUE);
    if (sameThread) {
        SendMessageW(hDlg, WM_COMMAND, MAKEWPARAM(IDCANCEL, BN_CLICKED), (LPARAM)hCancel);
        if ((!state || !state->detached) && IsWindow(hDlg)) {
            EndDialog(hDlg, IDCANCEL);
            PostMessageW(hDlg, WM_NULL, 0, 0);
        }
    } else {
        PostMessageW(hDlg, WM_COMMAND, MAKEWPARAM(IDCANCEL, BN_CLICKED), (LPARAM)hCancel);
        PostMessageW(hDlg, WM_CLOSE, 0, 0);
        PostMessageW(hDlg, WM_NULL, 0, 0);
    }
}

std::wstring GetEffectiveInputText(HWND hEdit, DWORD* outSelStart, DWORD* outSelEnd) {
    if (!hEdit || !IsWindow(hEdit)) {
        if (outSelStart) *outSelStart = 0;
        if (outSelEnd)   *outSelEnd   = 0;
        return L"";
    }

    DWORD selStart = 0, selEnd = 0;
    SendMessageW(hEdit, EM_GETSEL, (WPARAM)&selStart, (LPARAM)&selEnd);

    int textLen = GetWindowTextLengthW(hEdit);
    std::wstring text;
    if (textLen > 0) {
        text.resize((size_t)textLen + 1, L'\0');
        int copied = GetWindowTextW(hEdit, text.data(), textLen + 1);
        text.resize(copied > 0 ? (size_t)copied : 0);
    }

    // Strip any trailing CR/LF from single-line RichEdit buffer
    while (!text.empty() && (text.back() == L'\r' || text.back() == L'\n')) {
        text.pop_back();
    }

    selStart = (std::min)(selStart, (DWORD)text.size());
    selEnd   = (std::min)(selEnd,   (DWORD)text.size());

    if (outSelStart) *outSelStart = selStart;
    if (outSelEnd)   *outSelEnd   = selEnd;
    return text;
}

void SyncInputToNativeCombo(RunDialogState* state, const wchar_t* textOverride) {
    if (!state || !state->hCombo) return;

    std::wstring currentText;
    if (textOverride) {
        currentText = textOverride;
    } else if (state->hModernEdit) {
        currentText = GetEffectiveInputText(state->hModernEdit);
    }

    SendMessageW(state->hCombo, CB_SETCURSEL, (WPARAM)-1, 0);
    SetWindowTextW(state->hCombo, currentText.c_str());
    if (state->hOrigEdit) {
        SetWindowTextW(state->hOrigEdit, currentText.c_str());
        SendMessageW(state->hOrigEdit, EM_SETMODIFY, TRUE, 0);
    }
}

std::wstring UrlEncodeUtf8(std::wstring_view input) {
    if (input.empty()) return L"";
    int utf8Len = WideCharToMultiByte(CP_UTF8, 0, input.data(), (int)input.size(), nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0) return L"";
    std::string utf8(utf8Len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, input.data(), (int)input.size(), utf8.data(), utf8Len, nullptr, nullptr);

    std::wstring encoded;
    encoded.reserve(utf8.size() * 3);
    static constexpr wchar_t kHex[] = L"0123456789ABCDEF";
    for (unsigned char c : utf8) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            encoded.push_back((wchar_t)c);
        } else if (c == ' ') {
            encoded.push_back(L'+');
        } else {
            encoded.push_back(L'%');
            encoded.push_back(kHex[(c >> 4) & 0xF]);
            encoded.push_back(kHex[c & 0xF]);
        }
    }
    return encoded;
}

// --- Experimental Instant Math Calculator in Run Dialog ---

struct MathExprParser {
    std::wstring_view src;
    size_t pos = 0;
    bool error = false;
    bool hasOperatorOrFunc = false;

    void skipSpaces() {
        while (pos < src.size() && (src[pos] == L' ' || src[pos] == L'\t')) ++pos;
    }

    double parseExpression() {
        double val = parseTerm();
        while (!error) {
            skipSpaces();
            if (pos < src.size() && (src[pos] == L'+' || src[pos] == L'-' || src[pos] == L'−')) {
                wchar_t op = src[pos++];
                hasOperatorOrFunc = true;
                double rhs = parseTerm();
                if (op == L'+') val += rhs;
                else val -= rhs;
            } else {
                break;
            }
        }
        return val;
    }

    double parseTerm() {
        double val = parsePower();
        while (!error) {
            skipSpaces();
            if (pos < src.size()) {
                wchar_t ch = src[pos];
                if (ch == L'*' || ch == L'×' || ch == L'/' || ch == L'÷' || ch == L'%') {
                    ++pos;
                    hasOperatorOrFunc = true;
                    double rhs = parsePower();
                    if (ch == L'*' || ch == L'×') {
                        val *= rhs;
                    } else if (ch == L'/' || ch == L'÷') {
                        if (std::fabs(rhs) < 1e-15) { error = true; return 0.0; }
                        val /= rhs;
                    } else {
                        if (std::fabs(rhs) < 1e-15) { error = true; return 0.0; }
                        val = std::fmod(val, rhs);
                    }
                    continue;
                }
                // Implicit multiplication: e.g. 2(3+4) or (1+2)(3+4)
                if (ch == L'(') {
                    hasOperatorOrFunc = true;
                    double rhs = parsePower();
                    val *= rhs;
                    continue;
                }
            }
            break;
        }
        return val;
    }

    double parsePower() {
        double base = parseUnary();
        skipSpaces();
        if (!error && pos < src.size() && src[pos] == L'^') {
            ++pos;
            hasOperatorOrFunc = true;
            double expVal = parsePower(); // right-associative
            base = std::pow(base, expVal);
        }
        return base;
    }

    double parseUnary() {
        skipSpaces();
        if (pos < src.size() && (src[pos] == L'+' || src[pos] == L'-' || src[pos] == L'−')) {
            wchar_t op = src[pos++];
            if (op == L'-' || op == L'−') {
                return -parseUnary();
            }
            return parseUnary();
        }
        return parsePrimary();
    }

    double parsePrimary() {
        skipSpaces();
        if (pos >= src.size()) {
            error = true;
            return 0.0;
        }

        if (src[pos] == L'(') {
            ++pos;
            double val = parseExpression();
            skipSpaces();
            if (pos >= src.size() || src[pos] != L')') {
                error = true;
                return 0.0;
            }
            ++pos;
            return val;
        }

        // Parse identifier (math function or constant like sqrt, sin, cos, tan, abs, log, ln, pi, e)
        if ((src[pos] >= L'a' && src[pos] <= L'z') || (src[pos] >= L'A' && src[pos] <= L'Z')) {
            size_t idStart = pos;
            while (pos < src.size() && ((src[pos] >= L'a' && src[pos] <= L'z') ||
                                        (src[pos] >= L'A' && src[pos] <= L'Z') ||
                                        (src[pos] >= L'0' && src[pos] <= L'9'))) {
                ++pos;
            }
            std::wstring ident = ToLowerString(std::wstring(src.substr(idStart, pos - idStart)));
            skipSpaces();
            if (ident == L"pi") return 3.14159265358979323846;
            if (ident == L"e")  return 2.71828182845904523536;

            if (pos >= src.size() || src[pos] != L'(') {
                error = true;
                return 0.0;
            }
            ++pos;
            hasOperatorOrFunc = true;
            double arg = parseExpression();
            skipSpaces();
            if (pos >= src.size() || src[pos] != L')') {
                error = true;
                return 0.0;
            }
            ++pos;

            if (ident == L"sqrt") {
                if (arg < 0.0) { error = true; return 0.0; }
                return std::sqrt(arg);
            }
            if (ident == L"abs")   return std::fabs(arg);
            if (ident == L"sin")   return std::sin(arg);
            if (ident == L"cos")   return std::cos(arg);
            if (ident == L"tan")   return std::tan(arg);
            if (ident == L"log" || ident == L"log10") {
                if (arg <= 0.0) { error = true; return 0.0; }
                return std::log10(arg);
            }
            if (ident == L"ln") {
                if (arg <= 0.0) { error = true; return 0.0; }
                return std::log(arg);
            }
            if (ident == L"round") return std::round(arg);
            if (ident == L"floor") return std::floor(arg);
            if (ident == L"ceil")  return std::ceil(arg);

            error = true;
            return 0.0;
        }

        // Parse number (supports '.' or ',' as decimal separator, max 1 decimal point)
        if ((src[pos] >= L'0' && src[pos] <= L'9') || src[pos] == L'.' || src[pos] == L',') {
            std::wstring numBuf;
            bool seenDot = false;
            while (pos < src.size()) {
                wchar_t c = src[pos];
                if (c >= L'0' && c <= L'9') {
                    numBuf.push_back(c);
                    ++pos;
                } else if ((c == L'.' || c == L',') && !seenDot) {
                    seenDot = true;
                    numBuf.push_back(L'.');
                    ++pos;
                } else {
                    break;
                }
            }
            if (numBuf.empty() || numBuf == L".") {
                error = true;
                return 0.0;
            }
            wchar_t* endPtr = nullptr;
            double val = std::wcstod(numBuf.c_str(), &endPtr);
            if (!endPtr || *endPtr != L'\0') {
                error = true;
                return 0.0;
            }
            // Support trailing percentage (e.g. "250000 * 85%" or "= 15%") when '%' is not binary modulo
            size_t savePos = pos;
            skipSpaces();
            if (pos < src.size() && src[pos] == L'%') {
                size_t nextPos = pos + 1;
                while (nextPos < src.size() && iswspace(src[nextPos])) ++nextPos;
                bool followedByOperand = (nextPos < src.size()) &&
                    ((src[nextPos] >= L'0' && src[nextPos] <= L'9') ||
                     src[nextPos] == L'.' || src[nextPos] == L'(' || iswalpha(src[nextPos]));
                if (!followedByOperand) {
                    pos = pos + 1;
                    hasOperatorOrFunc = true;
                    val *= 0.01;
                } else {
                    pos = savePos;
                }
            } else {
                pos = savePos;
            }
            return val;
        }

        error = true;
        return 0.0;
    }
};

bool TryEvaluateMathExpression(std::wstring_view rawInput, std::wstring* outResultStr, std::wstring* outCleanExpr = nullptr) {
    std::wstring s = TrimCommandString(std::wstring(rawInput));
    if (s.empty() || s.size() > 128) return false;

    // Exclude file paths, URLs, environment vars, or drive letters
    if (s.find(L'\\') != std::wstring::npos || s.find(L':') != std::wstring::npos ||
        s.find(L'"') != std::wstring::npos) {
        return false;
    }

    bool hadExplicitEquals = false;
    if (!s.empty() && s.front() == L'=') {
        hadExplicitEquals = true;
        s = TrimCommandString(s.substr(1));
    }
    if (!s.empty() && s.back() == L'=') {
        hadExplicitEquals = true;
        s = TrimCommandString(s.substr(0, s.size() - 1));
    }
    if (s.empty()) return false;

    MathExprParser parser{ s, 0, false, hadExplicitEquals };
    double result = parser.parseExpression();
    parser.skipSpaces();
    if (parser.error || parser.pos != s.size() || !std::isfinite(result)) {
        return false;
    }

    // Also allow negative+positive combinations like "-5+10" where unary '-' was parsed first
    if (!parser.hasOperatorOrFunc) {
        for (size_t i = 1; i < s.size(); ++i) {
            wchar_t c = s[i];
            if (c == L'+' || c == L'-' || c == L'−' || c == L'*' || c == L'×' ||
                c == L'/' || c == L'÷' || c == L'^' || c == L'%') {
                parser.hasOperatorOrFunc = true;
                break;
            }
        }
    }
    if (!parser.hasOperatorOrFunc && !hadExplicitEquals) {
        return false;
    }

    if (std::fabs(result) < 1e-12) result = 0.0;

    wchar_t buf[64] = {};
    double rounded = std::round(result);
    if (std::fabs(result - rounded) < 1e-9 && std::fabs(rounded) < 9.0e15) {
        swprintf_s(buf, L"%lld", static_cast<long long>(rounded));
    } else {
        swprintf_s(buf, L"%.10g", result);
    }

    if (outResultStr) *outResultStr = buf;
    if (outCleanExpr) *outCleanExpr = s;
    return true;
}

void CopyTextToClipboard(HWND hOwner, const std::wstring& text) {
    if (text.empty()) return;
    if (!OpenClipboard(hOwner)) return;
    EmptyClipboard();
    size_t cb = (text.size() + 1) * sizeof(wchar_t);
    if (HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, cb)) {
        if (void* ptr = GlobalLock(hMem)) {
            memcpy(ptr, text.c_str(), cb);
            GlobalUnlock(hMem);
            SetClipboardData(CF_UNICODETEXT, hMem);
        } else {
            GlobalFree(hMem);
        }
    }
    CloseClipboard();
}

void ApplyMathResultToDialog(RunDialogState* state, const std::wstring& resultValue) {
    if (!state || resultValue.empty()) return;
    CopyTextToClipboard(state->hDlg, resultValue);
    if (state->hModernEdit && IsWindow(state->hModernEdit)) {
        SetWindowTextW(state->hModernEdit, resultValue.c_str());
        int len = (int)resultValue.size();
        SendMessageW(state->hModernEdit, EM_SETSEL, len, len);
        SetFocus(state->hModernEdit);
    }
    SyncInputToNativeCombo(state, resultValue.c_str());
    UpdateAppSuggestionsForQuery(state, resultValue);
    if (state->hDlg) {
        RefreshDialogVisual(state->hDlg, state);
    }
}

// Parses "google:<query>" (unified syntax, plus backward-compatible aliases)
int ParseWebSearchCommand(std::wstring_view rawCmd, std::wstring* outQuery) {
    std::wstring trimmed = TrimCommandString(std::wstring(rawCmd));
    std::wstring lower = ToLowerString(trimmed);

    if (lower.rfind(L"google:", 0) == 0) {
        if (outQuery) {
            *outQuery = TrimCommandString(trimmed.substr(7));
        }
        return 1;
    }
    if (lower.rfind(L"ggsearch:", 0) == 0) {
        if (outQuery) {
            *outQuery = TrimCommandString(trimmed.substr(9));
        }
        return 1;
    }
    if (lower.rfind(L"msesearch:", 0) == 0) {
        if (outQuery) {
            *outQuery = TrimCommandString(trimmed.substr(10));
        }
        return 1;
    }
    return 0;
}

std::wstring GetDefaultBrowserExecutablePath() {
    wchar_t exePath[MAX_PATH] = {};
    DWORD cch = ARRAYSIZE(exePath);
    if (SUCCEEDED(AssocQueryStringW(ASSOCF_NONE, ASSOCSTR_EXECUTABLE, L"https", L"open", exePath, &cch)) &&
        exePath[0] != L'\0' && PathFileExistsW(exePath)) {
        return exePath;
    }
    cch = ARRAYSIZE(exePath);
    if (SUCCEEDED(AssocQueryStringW(ASSOCF_NONE, ASSOCSTR_EXECUTABLE, L".htm", L"open", exePath, &cch)) &&
        exePath[0] != L'\0' && PathFileExistsW(exePath)) {
        return exePath;
    }
    return L"msedge.exe";
}

std::wstring BuildWebSearchUrl(const std::wstring& query) {
    std::wstring encoded = UrlEncodeUtf8(query);
    return encoded.empty()
        ? L"https://www.google.com"
        : (L"https://www.google.com/search?q=" + encoded);
}

void SyncNativeAdminCheckbox(RunDialogState* state, bool elevated) {
    if (!state || !state->hDlg || !state->hAdminCheck || !IsWindow(state->hAdminCheck)) return;
    EnableWindow(state->hAdminCheck, TRUE);
    WPARAM targetCheck = elevated ? BST_CHECKED : BST_UNCHECKED;
    if ((WPARAM)SendMessageW(state->hAdminCheck, BM_GETCHECK, 0, 0) != targetCheck) {
        SendMessageW(state->hAdminCheck, BM_SETCHECK, targetCheck, 0);
        int chkId = GetDlgCtrlID(state->hAdminCheck);
        SendMessageW(state->hDlg, WM_COMMAND, MAKEWPARAM(chkId, BN_CLICKED), (LPARAM)state->hAdminCheck);
    }
}

std::wstring ResolveRunExecutablePath(const std::wstring& exeToken) {
    if (exeToken.empty()) return L"";
    if (PathFileExistsW(exeToken.c_str()) && !PathIsDirectoryW(exeToken.c_str())) {
        return exeToken;
    }
    const wchar_t* exts[] = { nullptr, L".exe", L".bat", L".cmd", L".com", L".msc", L".cpl" };
    bool hasExt = (PathFindExtensionW(exeToken.c_str())[0] != L'\0');
    for (const wchar_t* ext : exts) {
        if (hasExt && ext != nullptr) continue;
        wchar_t found[MAX_PATH] = {};
        const DWORD length = SearchPathW(nullptr, exeToken.c_str(), ext, ARRAYSIZE(found), found, nullptr);
        if (length > 0 && length < ARRAYSIZE(found) &&
            found[0] != L'\0' && !PathIsDirectoryW(found)) {
            return found;
        }
    }
    std::wstring appKeyName = exeToken;
    if (!hasExt) appKeyName += L".exe";
    std::wstring subKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\" + appKeyName;
    const HKEY roots[] = { HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE };
    for (HKEY root : roots) {
        wchar_t regVal[MAX_PATH] = {};
        DWORD cb = sizeof(regVal);
        if (RegGetValueW(root, subKey.c_str(), nullptr, RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ, nullptr, regVal, &cb) == ERROR_SUCCESS &&
            regVal[0] != L'\0') {
            PathUnquoteSpacesW(regVal);
            if (PathFileExistsW(regVal) && !PathIsDirectoryW(regVal)) {
                return regVal;
            }
        }
    }
    return L"";
}

// The native Run delegate has no documented command-line contract. Keep the
// established MAX_PATH-sized handoff, and use ShellExecute for longer Explorer commands.
constexpr size_t kMaxNativeRunCommandLength = MAX_PATH - 1;
constexpr size_t kMaxProcessCommandLine = 32766; // CreateProcessW limit excluding NUL.
constexpr size_t kMaxCommandPromptLine = 8191;

struct ShellLaunchTarget {
    std::wstring file;
    std::wstring arguments;
    DWORD preparationError = ERROR_SUCCESS;
    bool isLocation = false;
};

std::wstring QuoteExecutable(std::wstring_view executable) {
    return L"\"" + std::wstring(executable) + L"\"";
}

std::wstring ShellTargetCommandLine(const ShellLaunchTarget& target) {
    auto line = QuoteExecutable(target.file);
    if (!target.arguments.empty()) line += L" " + target.arguments;
    return line;
}

bool IsShellLocation(const std::wstring& command) {
    const auto lower = ToLowerString(command);
    if (lower.starts_with(L"http://") || lower.starts_with(L"https://") ||
        lower.starts_with(L"mailto:") || lower.starts_with(L"shell:") || lower.starts_with(L"ms-settings:")) {
        return true;
    }
    return PathIsDirectoryW(command.c_str()) != FALSE;
}

ShellLaunchTarget BuildShellLaunchTarget(const std::wstring& command, bool elevated) {

    std::wstring cmdLine = command;
    if (command.find(L'%') != std::wstring::npos) {
        const auto required = ExpandEnvironmentStringsW(command.c_str(), nullptr, 0);
        if (required > 0 && required <= kMaxProcessCommandLine + 1) {
            std::wstring expanded(required, L'\0');
            const auto written = ExpandEnvironmentStringsW(command.c_str(), expanded.data(), required);
            if (written > 0 && written <= required) {
                expanded.resize(written - 1);
                cmdLine = std::move(expanded);
            }
        } else if (required > kMaxProcessCommandLine + 1) {
            return {command, {}, ERROR_FILENAME_EXCED_RANGE};
        }
    }
    if (cmdLine.size() >= 2 && cmdLine.front() == L'"' && cmdLine.back() == L'"') {
        // Only unwrap a complete location. Arguments may contain quoted strings too.
        auto whole = cmdLine.substr(1, cmdLine.size() - 2);
        if (whole.find(L'"') == std::wstring::npos && IsShellLocation(whole)) {
            return {std::move(whole), {}, ERROR_SUCCESS, true};
        }
    }
    if (IsShellLocation(cmdLine)) return {std::move(cmdLine), {}, ERROR_SUCCESS, true};

    std::wstring exePart;
    std::wstring argsPart;
    if (cmdLine.front() == L'"') {
        size_t closeQuote = cmdLine.find(L'"', 1);
        if (closeQuote != std::wstring::npos) {
            exePart = cmdLine.substr(1, closeQuote - 1);
            argsPart = TrimCommandString(cmdLine.substr(closeQuote + 1));
        } else {
            return {command, {}, ERROR_INVALID_PARAMETER};
        }
    } else {
        std::wstring wholeResolved = ResolveRunExecutablePath(cmdLine);
        if (!wholeResolved.empty()) {
            exePart = wholeResolved;
        } else {
            size_t sp = cmdLine.find_first_of(L" \t");
            if (sp != std::wstring::npos) {
                exePart = cmdLine.substr(0, sp);
                argsPart = TrimCommandString(cmdLine.substr(sp + 1));
            } else {
                exePart = cmdLine;
            }
        }
    }

    std::wstring resolved = ResolveRunExecutablePath(exePart);
    std::wstring finalFile = !resolved.empty() ? resolved : exePart;
    std::wstring finalArgs = argsPart;

    std::wstring extLower = ToLowerString(PathFindExtensionW(finalFile.c_str()));
    if (elevated && extLower == L".msc") {
        finalArgs = L"\"" + finalFile + L"\"" + (argsPart.empty() ? L"" : (L" " + argsPart));
        finalFile = L"mmc.exe";
    } else if (elevated && extLower == L".cpl") {
        finalArgs = L"\"" + finalFile + L"\"" + (argsPart.empty() ? L"" : (L" " + argsPart));
        finalFile = L"control.exe";
    } else if (elevated && extLower == L".msi") {
        finalArgs = L"/i \"" + finalFile + L"\"" + (argsPart.empty() ? L"" : (L" " + argsPart));
        finalFile = L"msiexec.exe";
    } else if (elevated && extLower == L".ps1") {
        finalArgs = L"-File \"" + finalFile + L"\"" + (argsPart.empty() ? L"" : (L" " + argsPart));
        finalFile = L"powershell.exe";
    }

    return {std::move(finalFile), std::move(finalArgs)};
}

DWORD ExecuteShellTarget(HWND owner, const ShellLaunchTarget& target, bool elevated, bool openVerb = false) {
    if (target.preparationError != ERROR_SUCCESS) return target.preparationError;
    if (target.file.empty()) return ERROR_INVALID_PARAMETER;
    const size_t length = ShellTargetCommandLine(target).size();
    if (length > kMaxProcessCommandLine) return ERROR_FILENAME_EXCED_RANGE;
    const auto extension = ToLowerString(PathFindExtensionW(target.file.c_str()));
    if ((extension == L".bat" || extension == L".cmd") &&
        length + std::wstring_view(L"cmd.exe /c ").size() > kMaxCommandPromptLine) {
        return ERROR_FILENAME_EXCED_RANGE;
    }

    SHELLEXECUTEINFOW request = {sizeof(request)};
    request.fMask = SEE_MASK_DOENVSUBST | SEE_MASK_FLAG_NO_UI;
    request.hwnd = owner;
    request.lpVerb = elevated ? L"runas" : (openVerb ? L"open" : nullptr);
    request.lpFile = target.file.c_str();
    request.lpParameters = target.arguments.empty() ? nullptr : target.arguments.c_str();
    request.nShow = SW_SHOWNORMAL;
    SetLastError(ERROR_SUCCESS);
    if (ShellExecuteExW(&request)) return ERROR_SUCCESS;
    const DWORD error = GetLastError();
    return error ? error : ERROR_GEN_FAILURE;
}


bool ResolveCustomAlias(const ModSettings& settings, const std::wstring& rawCmd,
                        std::wstring* outExpandedCmd, bool* outRunAsAdmin) {
    std::wstring trimmed = TrimCommandString(rawCmd);
    if (trimmed.empty() || settings.customAliases.empty()) return false;

    std::wstring firstTok = trimmed;
    std::wstring restArgs;
    size_t sp = trimmed.find_first_of(L" \t");
    if (sp != std::wstring::npos) {
        firstTok = trimmed.substr(0, sp);
        restArgs = TrimCommandString(trimmed.substr(sp + 1));
    }

    for (const auto& ca : settings.customAliases) {
        if (_wcsicmp(trimmed.c_str(), ca.alias.c_str()) == 0) {
            if (outExpandedCmd) *outExpandedCmd = ca.command;
            if (outRunAsAdmin) *outRunAsAdmin = ca.runAsAdmin;
            return true;
        }
        if (!restArgs.empty() && _wcsicmp(firstTok.c_str(), ca.alias.c_str()) == 0) {
            if (outExpandedCmd) *outExpandedCmd = ca.command + L" " + restArgs;
            if (outRunAsAdmin) *outRunAsAdmin = ca.runAsAdmin;
            return true;
        }
    }
    return false;
}

static constexpr int kMaxPinnedCommands = 15;

std::wstring GetPinnedItemKey(int index) {
    return GetUserOverrideKey((L"pinnedItem_" + std::to_wstring(index)).c_str());
}

std::vector<std::wstring> LoadPinnedCommands() {
    std::vector<std::wstring> out;
    int count = std::clamp(Wh_GetIntValue(GetUserOverrideKey(L"pinnedCount").c_str(), 0), 0, kMaxPinnedCommands);
    for (int i = 0; i < count; ++i) {
        std::wstring line = TrimCommandString(ReadStoredRunText(GetPinnedItemKey(i)));
        if (line.empty()) continue;
        bool dup = false;
        std::wstring key = NormalizeCmdKey(line);
        for (const auto& e : out) {
            if (NormalizeCmdKey(e) == key) { dup = true; break; }
        }
        if (!dup) out.push_back(std::move(line));
    }
    return out;
}

void SavePinnedCommands(const std::vector<std::wstring>& pinned) {
    int prevCount = std::clamp(Wh_GetIntValue(GetUserOverrideKey(L"pinnedCount").c_str(), 0), 0, kMaxPinnedCommands);
    int newCount = (std::min)(static_cast<int>(pinned.size()), kMaxPinnedCommands);
    for (int i = 0; i < newCount; ++i) {
        Wh_SetStringValue(GetPinnedItemKey(i).c_str(), pinned[i].c_str());
    }
    for (int i = newCount; i < prevCount; ++i) {
        Wh_DeleteValue(GetPinnedItemKey(i).c_str());
    }
    Wh_SetIntValue(GetUserOverrideKey(L"pinnedCount").c_str(), newCount);
}

bool IsCommandPinned(const std::wstring& cmd) {
    std::wstring key = NormalizeCmdKey(TrimCommandString(cmd));
    if (key.empty()) return false;
    auto pinned = LoadPinnedCommands();
    for (const auto& p : pinned) {
        if (NormalizeCmdKey(p) == key) return true;
    }
    return false;
}

void TogglePinCommand(const std::wstring& cmd) {
    std::wstring clean = TrimCommandString(cmd);
    std::wstring key = NormalizeCmdKey(clean);
    if (key.empty()) return;
    auto pinned = LoadPinnedCommands();
    bool removed = false;
    for (auto it = pinned.begin(); it != pinned.end(); ) {
        if (NormalizeCmdKey(*it) == key) {
            it = pinned.erase(it);
            removed = true;
        } else {
            ++it;
        }
    }
    if (!removed) {
        pinned.insert(pinned.begin(), clean);
        if (pinned.size() > 15) pinned.resize(15);
    }
    SavePinnedCommands(pinned);
}

void RemovePinnedCommand(const std::wstring& cmd) {
    std::wstring key = NormalizeCmdKey(TrimCommandString(cmd));
    if (key.empty()) return;
    auto pinned = LoadPinnedCommands();
    size_t before = pinned.size();
    for (auto it = pinned.begin(); it != pinned.end(); ) {
        if (NormalizeCmdKey(*it) == key) it = pinned.erase(it);
        else ++it;
    }
    if (pinned.size() != before) {
        SavePinnedCommands(pinned);
    }
}

void RemoveCommandFromHistoryStorage(const std::wstring& cmd) {
    std::wstring keyName = NormalizeCmdKey(cmd);
    if (keyName.empty()) return;

    RemovePinnedCommand(cmd);
    auto entries = LoadStoredTimestamps();
    auto newEnd = std::remove_if(entries.begin(), entries.end(),
                                 [&](const StoredTimestampEntry& e) { return e.cmdKey == keyName; });
    if (newEnd != entries.end()) {
        entries.erase(newEnd, entries.end());
        SaveStoredTimestamps(entries);
    }
    AddCommandToHiddenMru(cmd);
}

bool TryResolveCommandFilePath(const std::wstring& rawCmd, std::wstring* outPath, bool* outIsDir) {
    std::wstring trimmed = TrimCommandString(rawCmd);
    if (trimmed.empty()) return false;

    auto tryPath = [&](std::wstring candidate) -> bool {
        candidate = TrimCommandString(candidate);
        if (candidate.size() >= 2 && candidate.front() == L'"' && candidate.back() == L'"') {
            candidate = candidate.substr(1, candidate.size() - 2);
        }
        if (candidate.empty()) return false;
        if (candidate.front() == L'~' && (candidate.size() == 1 || candidate[1] == L'\\' || candidate[1] == L'/')) {
            wchar_t prof[MAX_PATH] = {};
            if (GetEnvironmentVariableW(L"USERPROFILE", prof, ARRAYSIZE(prof)) > 0) {
                candidate = std::wstring(prof) + candidate.substr(1);
            }
        }
        if (candidate.find(L'%') != std::wstring::npos) {
            wchar_t expBuf[1024] = {};
            DWORD n = ExpandEnvironmentStringsW(candidate.c_str(), expBuf, ARRAYSIZE(expBuf));
            if (n > 0 && n < ARRAYSIZE(expBuf)) candidate = expBuf;
        }
        for (wchar_t& ch : candidate) {
            if (ch == L'/') ch = L'\\';
        }
        DWORD attrs = GetFileAttributesW(candidate.c_str());
        if (attrs != INVALID_FILE_ATTRIBUTES) {
            if (outPath) *outPath = candidate;
            if (outIsDir) *outIsDir = (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
            return true;
        }
        // Try SearchPathW (e.g. "notepad", "cmd", "wt.exe")
        if (candidate.find(L'\\') == std::wstring::npos && candidate.find(L':') == std::wstring::npos) {
            wchar_t found[MAX_PATH] = {};
            if (SearchPathW(nullptr, candidate.c_str(), L".exe", ARRAYSIZE(found), found, nullptr) > 0) {
                if (outPath) *outPath = found;
                if (outIsDir) *outIsDir = false;
                return true;
            }
        }
        return false;
    };

    // 1. Try full string as a path (handles paths with spaces)
    if (tryPath(trimmed)) return true;

    // 2. Try first token (quoted or space-delimited executable)
    std::wstring firstTok;
    if (trimmed.front() == L'"') {
        size_t closeQ = trimmed.find(L'"', 1);
        if (closeQ != std::wstring::npos) firstTok = trimmed.substr(1, closeQ - 1);
    } else {
        size_t sp = trimmed.find_first_of(L" \t");
        if (sp != std::wstring::npos) firstTok = trimmed.substr(0, sp);
    }
    if (!firstTok.empty() && tryPath(firstTok)) return true;

    return false;
}

void OpenFileLocationInExplorer(const std::wstring& path, bool isDir) {
    if (path.empty()) return;
    if (isDir) {
        ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    } else {
        std::wstring args = L"/select,\"" + path + L"\"";
        ShellExecuteW(nullptr, L"open", L"explorer.exe", args.c_str(), nullptr, SW_SHOWNORMAL);
    }
}

ShellLaunchTarget BuildTerminalLaunchTarget(const std::wstring& trimmed) {
    std::wstring lower = ToLowerString(trimmed);
    bool isPowerShell =
        lower.rfind(L"powershell", 0) == 0 ||
        lower.rfind(L"pwsh", 0) == 0 ||
        lower.rfind(L"get-", 0) == 0 ||
        lower.rfind(L"set-", 0) == 0 ||
        lower.rfind(L"new-", 0) == 0 ||
        lower.rfind(L"remove-", 0) == 0 ||
        lower.rfind(L"test-", 0) == 0 ||
        lower.rfind(L"invoke-", 0) == 0 ||
        lower.rfind(L"start-", 0) == 0 ||
        lower.rfind(L"stop-", 0) == 0 ||
        lower.rfind(L"restart-", 0) == 0 ||
        lower.rfind(L"resolve-", 0) == 0 ||
        lower.rfind(L"select-", 0) == 0 ||
        lower.rfind(L"where-", 0) == 0 ||
        lower.rfind(L"foreach-", 0) == 0 ||
        (!trimmed.empty() && trimmed.front() == L'$');

    if (!isPowerShell && trimmed.size() + std::wstring_view(L"cmd.exe /k ").size() > kMaxCommandPromptLine) {
        return {{}, {}, ERROR_FILENAME_EXCED_RANGE};
    }

    wchar_t wtPath[MAX_PATH] = {};
    const DWORD wtLength = SearchPathW(nullptr, L"wt.exe", nullptr, ARRAYSIZE(wtPath), wtPath, nullptr);
    const bool hasWt = wtLength > 0 && wtLength < ARRAYSIZE(wtPath);

    ShellLaunchTarget target;
    auto& fileToRun = target.file;
    auto& params = target.arguments;
    if (hasWt) {
        fileToRun = wtPath;
        if (isPowerShell) {
            params = L"powershell.exe -NoExit -Command " + trimmed;
        } else {
            params = L"cmd.exe /k " + trimmed;
        }
    } else if (isPowerShell) {
        fileToRun = L"powershell.exe";
        params = L"-NoExit -Command " + trimmed;
    } else {
        fileToRun = L"cmd.exe";
        params = L"/k " + trimmed;
    }

    return target;
}

class RunLaunchScope {
public:
    explicit RunLaunchScope(RunDialogState* state) {
        if (!CanContinueRunDialog(state) || !state->hDlg || state->launching || state->isBrowsingFile) return;
        state_ = state;
        state_->launching = true;
        state_->isBrowsingFile = true;
        g_isBrowsingFile.store(true);
    }

    ~RunLaunchScope() {
        if (!state_) return;
        state_->forwardNativeOk = false;
        state_->launching = false;
        state_->isBrowsingFile = false;
        g_isBrowsingFile.store(false);
    }

    RunLaunchScope(const RunLaunchScope&) = delete;
    RunLaunchScope& operator=(const RunLaunchScope&) = delete;
    explicit operator bool() const { return state_ != nullptr; }

private:
    RunDialogState* state_ = nullptr;
};

struct RunLaunchRequest {
    std::wstring historyCommand;
    std::wstring target;
    std::wstring webQuery;
    bool isWebSearch;
    bool isShortcut;
    bool elevated;
    RunEnterAction action;
};

RunLaunchRequest ResolveRunLaunchRequest(const ModSettings& settings, const HistoryItem& item, RunEnterAction action) {
    std::wstring target = TrimCommandString(item.execTarget.empty() ? item.cmd : item.execTarget);
    bool aliasAdmin = item.isAlias && item.aliasRunAsAdmin;
    if (!item.isShortcutFile) {
        std::wstring expanded;
        bool expandedAdmin = false;
        if (ResolveCustomAlias(settings, target, &expanded, &expandedAdmin)) {
            target = TrimCommandString(expanded);
            aliasAdmin = aliasAdmin || expandedAdmin;
        }
    }
    std::wstring query = item.webSearchQuery;
    const bool webSearch = item.webSearchKind != 0 || ParseWebSearchCommand(target, &query) != 0;
    return {item.cmd.empty() ? target : item.cmd, std::move(target), std::move(query), webSearch,
            item.isShortcutFile && !item.execTarget.empty(), ResolveRunElevation(settings.runAsAdmin || aliasAdmin, action), action};
}

void ShowRunLaunchError(RunDialogState* state, DWORD error) {
    if (!CanContinueRunDialog(state)) return;
    if (error != ERROR_CANCELLED) {
        wchar_t systemMessage[512]{};
        const wchar_t* message = systemMessage;
        if (error == ERROR_FILENAME_EXCED_RANGE) {
            message = GetRunSupplementalStrings(state->settings.language).commandTooLong;
        } else if (FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, error,
                                  0, systemMessage, ARRAYSIZE(systemMessage), nullptr) == 0) {
            swprintf_s(systemMessage, L"0x%08lX", error);
        }
        MessageBoxW(state->hDlg, message, L"Modern Run", MB_OK | MB_ICONERROR);
    }
    if (CanContinueRunDialog(state) && state->hModernEdit) {
        SetFocus(state->hModernEdit);
        RefreshDialogVisual(state->hDlg, state);
    }
}

void FinishShellLaunch(RunDialogState* state, const RunLaunchRequest& request, DWORD error) {
    if (error == ERROR_SUCCESS) {
        SaveCommandTimestamp(request.historyCommand);
        if (CanContinueRunDialog(state)) CloseRunDialog(state->hDlg);
    } else {
        ShowRunLaunchError(state, error);
    }
}

void SubmitNativeRunCommand(RunDialogState* state, const RunLaunchRequest& request) {
    if (request.target.size() > kMaxNativeRunCommandLength) {
        ShowRunLaunchError(state, ERROR_FILENAME_EXCED_RANGE);
        return;
    }

    const HWND dialog = state->hDlg;
    SyncNativeAdminCheckbox(state, request.elevated);
    if (!CanContinueRunDialog(state)) return;
    if (state->hCombo) EnableWindow(state->hCombo, TRUE);
    if (state->hOrigEdit) EnableWindow(state->hOrigEdit, TRUE);
    SyncInputToNativeCombo(state, request.target.c_str());
    if (!CanContinueRunDialog(state)) return;
    if (state->hCombo) {
        const int comboId = GetDlgCtrlID(state->hCombo);
        SendMessageW(dialog, WM_COMMAND, MAKEWPARAM(comboId, CBN_EDITCHANGE), reinterpret_cast<LPARAM>(state->hCombo));
        if (!CanContinueRunDialog(state)) return;
        SendMessageW(dialog, WM_COMMAND, MAKEWPARAM(comboId, CBN_EDITUPDATE), reinterpret_cast<LPARAM>(state->hCombo));
    }
    if (!CanContinueRunDialog(state)) return;
    const HWND nativeInput = state->hOrigEdit ? state->hOrigEdit : state->hCombo;
    if (GetEffectiveInputText(nativeInput) != request.target) {
        ShowRunLaunchError(state, ERROR_INVALID_DATA);
        if (CanContinueRunDialog(state)) SyncNativeAdminCheckbox(state, state->settings.runAsAdmin);
        return;
    }

    const HWND ok = state->hOkBtn ? state->hOkBtn : GetDlgItem(dialog, IDOK);
    if (ok) EnableWindow(ok, TRUE);
    if (!CanContinueRunDialog(state)) return;
    SaveCommandTimestamp(request.historyCommand);
    state->forwardNativeOk = true;
    SendMessageW(dialog, WM_COMMAND, MAKEWPARAM(IDOK, BN_CLICKED), reinterpret_cast<LPARAM>(ok));
    if (!CanContinueRunDialog(state)) return;

    if (!IsWindowVisible(dialog) && !IsIconic(dialog)) {
        HWND expected = dialog;
        g_hActiveRunDlg.compare_exchange_strong(expected, nullptr);
        EndDialog(dialog, IDOK);
        PostMessageW(dialog, WM_NULL, 0, 0);
    } else {
        SyncNativeAdminCheckbox(state, state->settings.runAsAdmin);
    }
}

void ExecuteRunItem(RunDialogState* state, const HistoryItem& item, RunEnterAction action) {
    CloseActiveGearMenu();
    if (item.isMathResult && !item.mathResultValue.empty()) {
        ApplyMathResultToDialog(state, item.mathResultValue);
        return;
    }
    std::wstring mathResult;
    if (TryEvaluateMathExpression(item.execTarget.empty() ? item.cmd : item.execTarget, &mathResult)) {
        ApplyMathResultToDialog(state, mathResult);
        return;
    }

    auto request = ResolveRunLaunchRequest(state->settings, item, action);
    if (request.target.empty()) return;
    const bool nativeAdmin = g_isTaskManagerProcess && state->hAdminCheck && IsWindow(state->hAdminCheck);
    const bool delegateWithoutElevation = g_isTaskManagerProcess && !request.elevated;
    if (request.isWebSearch) {
        request.target = BuildWebSearchUrl(request.webQuery);
        if (!delegateWithoutElevation) {
            FinishShellLaunch(state, request, ExecuteShellTarget(state->hDlg, {request.target, {}}, false, true));
            return;
        }
    }

    if (request.action == RunEnterAction::Terminal) {
        const auto terminal = BuildTerminalLaunchTarget(request.target);
        if (!delegateWithoutElevation) {
            FinishShellLaunch(state, request, ExecuteShellTarget(state->hDlg, terminal, request.elevated));
            return;
        }
        if (terminal.preparationError != ERROR_SUCCESS) {
            ShowRunLaunchError(state, terminal.preparationError);
            return;
        }
        request.target = ShellTargetCommandLine(terminal);
    } else if (request.isShortcut && !delegateWithoutElevation) {
        const DWORD error = ExecuteShellTarget(state->hDlg, {request.target, {}}, request.elevated);
        if (error == ERROR_SUCCESS || error == ERROR_CANCELLED || request.elevated ||
            request.target.size() > kMaxNativeRunCommandLength) {
            FinishShellLaunch(state, request, error);
            return;
        }
        if (!CanContinueRunDialog(state)) return;
    } else if (!delegateWithoutElevation && !(nativeAdmin && request.elevated) &&
               (request.elevated || (request.target.size() > kMaxNativeRunCommandLength && !g_isTaskManagerProcess))) {
        const auto shellTarget = BuildShellLaunchTarget(request.target, request.elevated);
        if (!shellTarget.isLocation || request.target.size() > kMaxNativeRunCommandLength) {
            const bool elevated = request.elevated && !shellTarget.isLocation;
            FinishShellLaunch(state, request, ExecuteShellTarget(state->hDlg, shellTarget, elevated));
            return;
        }
    }

    if (request.isShortcut && request.action != RunEnterAction::Terminal) {
        request.target = request.historyCommand;
    }
    SubmitNativeRunCommand(state, request);
}

void ExecuteHistoryOrSuggestionItem(RunDialogState* state, const HistoryItem& item,
                                    RunEnterAction action = RunEnterAction::Normal) {
    RunLaunchScope launch(state);
    if (launch) ExecuteRunItem(state, item, action);
}

void ExecuteCommandImmediate(RunDialogState* state, const std::wstring& rawCommand, RunEnterAction action) {
    HistoryItem item;
    item.cmd = rawCommand;
    ExecuteHistoryOrSuggestionItem(state, item, action);
}

void TriggerRunCommand(RunDialogState* state, RunEnterAction action = RunEnterAction::Normal) {
    RunLaunchScope launch(state);
    if (!launch) return;

    const HWND edit = state->hModernEdit;
    if (edit) {
        if (HIMC composition = ImmGetContext(edit)) {
            ImmNotifyIME(composition, NI_COMPOSITIONSTR, CPS_COMPLETE, 0);
            ImmReleaseContext(edit, composition);
        }
    }
    if (!CanContinueRunDialog(state)) return;

    HistoryItem item;
    if (const auto* selected = GetSelectedRunItem(state)) {
        item = *selected;
    } else {
        item.cmd = GetEffectiveInputText(edit);
    }
    if (CanContinueRunDialog(state)) ExecuteRunItem(state, item, action);
}

bool ResolveDialogLightContrast(const RunDialogState* state) {
    if (IsHighContrastActive()) {
        COLORREF winBg = GetSysColor(COLOR_WINDOW);
        double lum = (0.299 * GetRValue(winBg) + 0.587 * GetGValue(winBg) + 0.114 * GetBValue(winBg)) / 255.0;
        return lum > 0.5;
    }
    // When a custom background image/GIF/video is active, text color always adapts
    // to the background media's luminance rather than the default Windows theme.
    if (state && HasActiveCustomBackground(state) && state->customBgLumValid) {
        return state->customBgIsLight;
    }
    if (state->settings.colorMode == ColorMode::Light) return true;
    if (state->settings.colorMode == ColorMode::Dark) return false;
    const bool systemLight = IsSystemAppLightTheme();
    const auto visuals = ResolveEffectiveThemeVisuals(state->settings, systemLight);
    if (visuals.hasCustomBg) {
        const auto& bg = visuals.bgColor;
        return 0.299f * bg.r + 0.587f * bg.g + 0.114f * bg.b > 0.54f;
    }
    return state->effectiveSurface == SurfaceTheme::Glass ? state->backdropLightSample : systemLight;
}

void ApplyWindowAppearance(HWND hDlg, RunDialogState* state) {
    if (!hDlg || !state) return;

    state->effectiveSurface = ResolveEffectiveSurface(state->settings);
    if (!NeedsBackdropSnapshot(state)) {
        ReleaseBackdropSnapshot();
    }
    state->isLightMode = ResolveDialogLightContrast(state);

    DisableWindowDwmTransitions(hDlg);

    BOOL dark = state->isLightMode ? FALSE : TRUE;
    DwmSetWindowAttribute(hDlg, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));

    // Disable Windows 11 rectangular DWM frame/shadow so our Pill Input Bar and
    // Detached Squircle Card have 100% transparent per-pixel outer corners and separation gap!
    DWORD corner = 1; // DWMWCP_DONOTROUND
    DwmSetWindowAttribute(hDlg, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    COLORREF borderCol = 0xFFFFFFFE; // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(hDlg, DWMWA_BORDER_COLOR, &borderCol, sizeof(borderCol));

    LONG_PTR exStyle = GetWindowLongPtrW(hDlg, GWL_EXSTYLE);
    exStyle &= ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_COMPOSITED);
    exStyle |= (WS_EX_APPWINDOW | WS_EX_TOPMOST);
    if (state->useLayeredPresentation) {
        exStyle |= WS_EX_LAYERED;
    }
    SetWindowLongPtrW(hDlg, GWL_EXSTYLE, exStyle);
}

void CheckAndUpdateBackdropInRealtime(HWND hWnd, RunDialogState* state, bool forceImmediate) {
    if (!state || !hWnd || !IsWindow(hWnd) || !IsWindowVisible(hWnd) || IsIconic(hWnd)) return;
    if (state->effectiveSurface != SurfaceTheme::Glass && state->effectiveSurface != SurfaceTheme::Blur) return;
    // lv: the glass is live; only the text colour follows what's behind.
    if (LvGpuFor(hWnd)) {
        bool newLight = SampleBackdropLuminanceFromSnap(
            state->normalX, state->normalY, GetDlgWidth(state), state->totalHeight, state->backdropLightSample);
        if (newLight != state->backdropLightSample) {
            state->backdropLightSample = newLight;
            bool prevMode = state->isLightMode;
            state->isLightMode = ResolveDialogLightContrast(state);
            if (state->isLightMode != prevMode) {
                ApplyWindowAppearance(hWnd, state);
                RefreshDialogVisual(hWnd, state);
            }
        }
        return;
    }
    // Never recapture while Gear menu, Custom Size window, File Browse dialog, or mouse drag is active
    if (state->isBrowsingFile || state->windowDragging || state->scrollbarDragging ||
        g_hActiveGearMenu.load() != nullptr) {
        return;
    }
    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 || (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0) {
        return;
    }

    uint64_t curSig = GetBackdropWindowTopologySignature(hWnd);
    ULONGLONG now = GetTickCount64();

    if (forceImmediate) {
        state->lastTopologySig = curSig;
        state->pendingTopologyRecapture = true;
        state->topologyChangeTick = now;
        return;
    }

    if (curSig != state->lastTopologySig) {
        state->lastTopologySig = curSig;
        state->pendingTopologyRecapture = true;
        state->topologyChangeTick = now;
        return;
    }

    if (!state->pendingTopologyRecapture) {
        return;
    }

    // Wait ~180 ms after the window topology change settles so Windows 11 DWM minimize/restore animations finish
    if (now - state->topologyChangeTick < 180) {
        return;
    }

    state->pendingTopologyRecapture = false;
    CaptureCleanMonitorBackdrop(hWnd, true);
    state->lastTopologySig = GetBackdropWindowTopologySignature(hWnd);

    int dlgW = GetDlgWidth(state);
    bool newLight = SampleBackdropLuminanceFromSnap(
        state->normalX, state->normalY, dlgW, state->totalHeight, state->backdropLightSample);

    bool changed = (newLight != state->backdropLightSample);
    state->backdropLightSample = newLight;
    bool prevMode = state->isLightMode;
    state->isLightMode = ResolveDialogLightContrast(state);

    if (changed || state->isLightMode != prevMode) {
        ApplyWindowAppearance(hWnd, state);
    }
    RefreshDialogVisual(hWnd, state);
}


struct BuiltinCommandEntry {
    const wchar_t* key;
    const wchar_t* name;
};

static constexpr BuiltinCommandEntry kBuiltinCommands[] = {
    { L"google:",          L"Google Search (Default Browser)" },
    { L"winver",           L"Windows Version" },
    { L"cmd",              L"Command Prompt" },
    { L"powershell",       L"Windows PowerShell" },
    { L"pwsh",             L"PowerShell" },
    { L"wt",               L"Windows Terminal" },
    { L"notepad",          L"Notepad" },
    { L"regedit",          L"Registry Editor" },
    { L"calc",             L"Calculator" },
    { L"mspaint",          L"Paint" },
    { L"taskmgr",          L"Task Manager" },
    { L"msconfig",         L"System Configuration" },
    { L"control",          L"Control Panel" },
    { L"explorer",         L"File Explorer" },
    { L"mstsc",            L"Remote Desktop Connection" },
    { L"cleanmgr",         L"Disk Cleanup" },
    { L"dxdiag",           L"DirectX Diagnostic Tool" },
    { L"charmap",          L"Character Map" },
    { L"magnify",          L"Magnifier" },
    { L"osk",              L"On-Screen Keyboard" },
    { L"snippingtool",     L"Snipping Tool" },
    { L"winword",          L"Microsoft Word" },
    { L"excel",            L"Microsoft Excel" },
    { L"powerpnt",         L"Microsoft PowerPoint" },
    { L"msedge",           L"Microsoft Edge" },
    { L"chrome",           L"Google Chrome" },
    { L"firefox",          L"Mozilla Firefox" },
    { L"code",             L"Visual Studio Code" },
    { L"sysdm.cpl",        L"System Properties" },
    { L"main.cpl",         L"Mouse Properties" },
    { L"ncpa.cpl",         L"Network Connections" },
    { L"appwiz.cpl",       L"Programs and Features" },
    { L"mmsys.cpl",        L"Sound" },
    { L"timedate.cpl",     L"Date and Time" },
    { L"desk.cpl",         L"Display Settings" },
    { L"inetcpl.cpl",      L"Internet Properties" },
    { L"powercfg.cpl",     L"Power Options" },
    { L"firewall.cpl",     L"Windows Defender Firewall" },
    { L"colorcpl",         L"Color Management" },
    { L"services.msc",     L"Services" },
    { L"devmgmt.msc",      L"Device Manager" },
    { L"diskmgmt.msc",     L"Disk Management" },
    { L"eventvwr.msc",     L"Event Viewer" },
    { L"gpedit.msc",       L"Local Group Policy Editor" },
    { L"lusrmgr.msc",      L"Local Users and Groups" },
    { L"perfmon.msc",      L"Performance Monitor" },
    { L"resmon",           L"Resource Monitor" },
    { L"secpol.msc",       L"Local Security Policy" },
    { L"taskschd.msc",     L"Task Scheduler" },
    { L"sndvol",           L"Volume Mixer" },
    { L"mdsched",          L"Windows Memory Diagnostic" },
    { L"mrt",              L"Malicious Software Removal Tool" },
    { L"optionalfeatures", L"Windows Features" },
    { L"shrpubw",          L"Create Shared Folder Wizard" },
    { L"sigverif",         L"File Signature Verification" },
    { L"utilman",          L"Ease of Access" },
    { L"verifier",         L"Driver Verifier Manager" },
    { L"wmimgmt.msc",      L"WMI Management" },
    { L"wsreset",          L"Microsoft Store Reset" },
    { L"write",            L"WordPad" }
};

std::wstring GetFriendlyBuiltinName(const std::wstring& baseLower) {
    for (const auto& entry : kBuiltinCommands) {
        if (baseLower == entry.key) return entry.name;
    }
    if (baseLower.size() > 4 && baseLower.substr(baseLower.size() - 4) == L".exe") {
        std::wstring noExe = baseLower.substr(0, baseLower.size() - 4);
        for (const auto& entry : kBuiltinCommands) {
            if (noExe == entry.key) return entry.name;
        }
    }
    return L"";
}

std::wstring GetExecutableDescription(const wchar_t* filePath) {
    DWORD handle = 0;
    DWORD verSize = GetFileVersionInfoSizeW(filePath, &handle);
    if (verSize == 0) return L"";

    std::vector<BYTE> verData(verSize);
    if (!GetFileVersionInfoW(filePath, handle, verSize, verData.data())) return L"";

    struct LANGANDCODEPAGE {
        WORD wLanguage;
        WORD wCodePage;
    } *lpTranslate = nullptr;
    UINT cbTranslate = 0;

    if (VerQueryValueW(verData.data(), L"\\VarFileInfo\\Translation",
                       (LPVOID*)&lpTranslate, &cbTranslate) &&
        cbTranslate >= sizeof(LANGANDCODEPAGE)) {
        const wchar_t* keys[] = { L"FileDescription", L"ProductName" };
        for (const wchar_t* k : keys) {
            wchar_t subBlock[128] = {};
            swprintf_s(subBlock, L"\\StringFileInfo\\%04x%04x\\%s",
                       lpTranslate[0].wLanguage, lpTranslate[0].wCodePage, k);
            wchar_t* val = nullptr;
            UINT len = 0;
            if (VerQueryValueW(verData.data(), subBlock, (LPVOID*)&val, &len) && val && len > 1) {
                std::wstring desc(val);
                if (!desc.empty()) return desc;
            }
        }
    }
    return L"";
}

void ResolveCommandMetadata(const std::wstring& rawCmd, HICON* outIcon, std::wstring* outAppName) {
    *outIcon = nullptr;
    outAppName->clear();

    std::wstring webQuery;
    int webSearchKind = ParseWebSearchCommand(rawCmd, &webQuery);
    if (webSearchKind != 0) {
        std::wstring browserCmd = GetDefaultBrowserExecutablePath();
        std::wstring dummyName;
        ResolveCommandMetadata(browserCmd, outIcon, &dummyName);
        *outAppName = webQuery.empty() ? L"Google Search" : (L"Google: " + webQuery);
        return;
    }

    wchar_t cmdOnly[MAX_PATH] = {};
    wcsncpy_s(cmdOnly, rawCmd.c_str(), _TRUNCATE);
    PathRemoveBlanksW(cmdOnly);
    PathRemoveArgsW(cmdOnly);
    PathUnquoteSpacesW(cmdOnly);

    if (cmdOnly[0] == L'\0') return;

    // Never invoke Win32 filesystem/SMB path APIs on '//' or '\\' or purely special characters!
    bool hasAlnum = false;
    for (const wchar_t* p = cmdOnly; *p; ++p) {
        if (iswalnum(*p)) {
            hasAlnum = true;
            break;
        }
    }
    if (!hasAlnum ||
        (cmdOnly[0] == L'/' && cmdOnly[1] == L'/') ||
        (cmdOnly[0] == L'\\' && cmdOnly[1] == L'\\')) {
        SHFILEINFOW sfi = {};
        if (SHGetFileInfoW(L".exe", FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                           SHGFI_USEFILEATTRIBUTES | SHGFI_ICON | SHGFI_LARGEICON)) {
            *outIcon = sfi.hIcon;
        }
        *outAppName = cmdOnly;
        return;
    }

    std::wstring baseName = PathFindFileNameW(cmdOnly);
    std::wstring baseLower = ToLowerString(baseName);

    std::wstring builtinName = GetFriendlyBuiltinName(baseLower);

    wchar_t foundPath[MAX_PATH] = {};
    bool found = false;

    if (SearchPathW(nullptr, cmdOnly, L".exe", MAX_PATH, foundPath, nullptr) ||
        SearchPathW(nullptr, cmdOnly, L".cpl", MAX_PATH, foundPath, nullptr) ||
        SearchPathW(nullptr, cmdOnly, L".msc", MAX_PATH, foundPath, nullptr) ||
        SearchPathW(nullptr, cmdOnly, nullptr, MAX_PATH, foundPath, nullptr)) {
        found = true;
    } else {
        std::wstring regSubKey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\";
        regSubKey += baseName;
        if (wcschr(baseName.c_str(), L'.') == nullptr) regSubKey += L".exe";

        DWORD cbData = sizeof(foundPath);
        if (RegGetValueW(HKEY_LOCAL_MACHINE, regSubKey.c_str(), nullptr, RRF_RT_REG_SZ,
                         nullptr, foundPath, &cbData) == ERROR_SUCCESS ||
            RegGetValueW(HKEY_CURRENT_USER, regSubKey.c_str(), nullptr, RRF_RT_REG_SZ,
                         nullptr, foundPath, &cbData) == ERROR_SUCCESS) {
            PathUnquoteSpacesW(foundPath);
            found = true;
        }
    }

    if (found) {
        HICON hLarge = nullptr;
        HICON hSmall = nullptr;
        if (ExtractIconExW(foundPath, 0, &hLarge, &hSmall, 1) > 0) {
            if (hLarge) {
                *outIcon = hLarge;
                if (hSmall) DestroyIcon(hSmall);
            } else if (hSmall) {
                *outIcon = hSmall;
            }
        }
        if (!*outIcon) {
            SHFILEINFOW sfi = {};
            if (SHGetFileInfoW(foundPath, 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON)) {
                *outIcon = sfi.hIcon;
            }
        }

        if (!builtinName.empty()) {
            *outAppName = builtinName;
        } else {
            std::wstring verDesc = GetExecutableDescription(foundPath);
            if (!verDesc.empty()) {
                *outAppName = verDesc;
            } else {
                SHFILEINFOW sfi = {};
                if (SHGetFileInfoW(foundPath, 0, &sfi, sizeof(sfi), SHGFI_DISPLAYNAME) && sfi.szDisplayName[0]) {
                    *outAppName = sfi.szDisplayName;
                }
            }
        }
    } else {
        SHFILEINFOW sfi = {};
        if (SHGetFileInfoW(L".exe", FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                           SHGFI_USEFILEATTRIBUTES | SHGFI_ICON | SHGFI_LARGEICON)) {
            *outIcon = sfi.hIcon;
        }
        if (!builtinName.empty()) {
            *outAppName = builtinName;
        } else if (PathIsDirectoryW(cmdOnly)) {
            *outAppName = L"File Explorer";
        } else {
            std::wstring cap = baseName;
            if (!cap.empty()) cap[0] = towupper(cap[0]);
            *outAppName = cap;
        }
    }
}

// --- PowerToys Run-Style App & Command Suggestion Catalog ---

struct AppSuggestionCandidate {
    std::wstring cmd;           // Short command or shortcut name shown in Semibold
    std::wstring execTarget;    // Command or full .lnk path to execute
    std::wstring subtitle;      // Friendly app name or folder category
    std::wstring iconSource;    // Path for lazy icon/description lookup
    std::wstring cmdLower;
    std::wstring subLower;
    HICON cachedIcon = nullptr;
    bool iconResolved = false;
    bool isShortcutFile = false;
    bool isBuiltin = false;
};

std::mutex g_catalogMutex;
std::vector<AppSuggestionCandidate> g_appCatalog;

bool IsNoiseShortcutName(std::wstring_view nameLower) {
    static constexpr std::wstring_view kSkipTokens[] = {
        L"uninstall", L"uninst", L"gỡ cài đặt", L"readme", L"release notes",
        L"help", L"documentation", L"website", L"license", L"changelog"
    };
    for (auto tok : kSkipTokens) {
        if (nameLower.find(tok) != std::wstring_view::npos) {
            return true;
        }
    }
    return false;
}

void ScanShortcutDirectoryRecursive(const std::wstring& dirPath,
                                    const std::wstring& folderLabel,
                                    int depth,
                                    std::vector<AppSuggestionCandidate>& outList) {
    if (depth > 3 || outList.size() >= 450) return;

    std::wstring pattern = dirPath + L"\\*";
    WIN32_FIND_DATAW fd = {};
    HANDLE hFind = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &fd,
                                    FindExSearchNameMatch, nullptr, FIND_FIRST_EX_LARGE_FETCH);
    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (fd.cFileName[0] == L'.') continue;
        std::wstring fullPath = dirPath + L"\\" + fd.cFileName;

        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!(fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM))) {
                ScanShortcutDirectoryRecursive(fullPath, fd.cFileName, depth + 1, outList);
            }
            continue;
        }

        const wchar_t* ext = PathFindExtensionW(fd.cFileName);
        if (!ext || !IsRunShortcutExtension(ext)) continue;

        std::wstring title(fd.cFileName, ext - fd.cFileName);
        title = TrimCommandString(title);
        if (title.empty()) continue;

        std::wstring titleLower = ToLowerString(title);
        if (IsNoiseShortcutName(titleLower)) continue;

        bool exists = false;
        for (const auto& item : outList) {
            if (item.cmdLower == titleLower || item.subLower == titleLower) {
                exists = true;
                break;
            }
        }
        if (exists) continue;

        AppSuggestionCandidate cand;
        cand.cmd = title;
        cand.execTarget = fullPath;
        cand.subtitle = folderLabel;
        cand.iconSource = fullPath;
        cand.cmdLower = std::move(titleLower);
        cand.subLower = ToLowerString(folderLabel);
        cand.isShortcutFile = true;
        outList.push_back(std::move(cand));
    } while (FindNextFileW(hFind, &fd) && outList.size() < 450);

    FindClose(hFind);
}

void EnumerateAppPathsRegistry(HKEY hRootKey, std::vector<AppSuggestionCandidate>& outList) {
    HKEY hAppPaths = nullptr;
    if (RegOpenKeyExW(hRootKey, L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths",
                      0, KEY_READ, &hAppPaths) != ERROR_SUCCESS) {
        return;
    }

    wchar_t subKeyName[MAX_PATH] = {};
    for (DWORD idx = 0; idx < 300; ++idx) {
        DWORD cchName = ARRAYSIZE(subKeyName);
        if (RegEnumKeyExW(hAppPaths, idx, subKeyName, &cchName, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }

        wchar_t targetPath[MAX_PATH] = {};
        DWORD cbTarget = sizeof(targetPath);
        if (RegGetValueW(hAppPaths, subKeyName, nullptr, RRF_RT_REG_SZ, nullptr, targetPath, &cbTarget) != ERROR_SUCCESS) {
            continue;
        }
        PathRemoveBlanksW(targetPath);
        PathUnquoteSpacesW(targetPath);
        if (targetPath[0] == L'\0') continue;

        wchar_t expandedPath[MAX_PATH] = {};
        if (ExpandEnvironmentStringsW(targetPath, expandedPath, MAX_PATH) > 0 && expandedPath[0] != L'\0') {
            wcsncpy_s(targetPath, expandedPath, _TRUNCATE);
        }

        std::wstring cmdName = subKeyName;
        const wchar_t* ext = PathFindExtensionW(subKeyName);
        if (ext && _wcsicmp(ext, L".exe") == 0) {
            cmdName.assign(subKeyName, ext - subKeyName);
        }
        std::wstring cmdLower = ToLowerString(cmdName);
        if (cmdLower.empty() || IsNoiseShortcutName(cmdLower)) continue;

        bool duplicate = false;
        for (const auto& existing : outList) {
            if (existing.cmdLower == cmdLower) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) continue;

        AppSuggestionCandidate cand;
        cand.cmd = cmdName;
        cand.execTarget = cmdName;
        cand.subtitle = GetFriendlyBuiltinName(cmdLower);
        cand.iconSource = targetPath;
        cand.cmdLower = std::move(cmdLower);
        cand.subLower = ToLowerString(cand.subtitle);
        cand.isShortcutFile = false;
        outList.push_back(std::move(cand));
    }

    RegCloseKey(hAppPaths);
}

void EnsureAppCatalogPopulated() {
    std::lock_guard<std::mutex> lock(g_catalogMutex);
    if (!g_appCatalog.empty()) {
        return;
    }

    // 1. Add built-in Windows commands & CPL/MSC tools
    for (const auto& entry : kBuiltinCommands) {
        AppSuggestionCandidate cand;
        cand.cmd = entry.key;
        cand.execTarget = entry.key;
        cand.subtitle = entry.name;
        cand.cmdLower = ToLowerString(cand.cmd);
        cand.subLower = ToLowerString(cand.subtitle);
        cand.isBuiltin = true;
        g_appCatalog.push_back(std::move(cand));
    }

    // 2. Add Registry App Paths (HKCU + HKLM)
    EnumerateAppPathsRegistry(HKEY_CURRENT_USER, g_appCatalog);
    EnumerateAppPathsRegistry(HKEY_LOCAL_MACHINE, g_appCatalog);

    // 3. Add Start Menu Programs (User + Common)
    wchar_t folderPath[MAX_PATH] = {};
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_PROGRAMS, nullptr, SHGFP_TYPE_CURRENT, folderPath))) {
        ScanShortcutDirectoryRecursive(folderPath, L"", 0, g_appCatalog);
    }
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_COMMON_PROGRAMS, nullptr, SHGFP_TYPE_CURRENT, folderPath))) {
        ScanShortcutDirectoryRecursive(folderPath, L"", 0, g_appCatalog);
    }
}

void LazilyResolveCandidateMetadata(AppSuggestionCandidate& cand, const wchar_t* defaultAppTag) {
    if (cand.subtitle.empty() && defaultAppTag) {
        cand.subtitle = defaultAppTag;
        cand.subLower = ToLowerString(cand.subtitle);
    }

    if (!cand.iconResolved) {
        cand.iconResolved = true;
        if (!cand.iconSource.empty()) {
            SHFILEINFOW sfi = {};
            if (SHGetFileInfoW(cand.iconSource.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON) && sfi.hIcon) {
                cand.cachedIcon = sfi.hIcon;
            }
        }
        if (!cand.cachedIcon) {
            std::wstring dummyName;
            ResolveCommandMetadata(cand.cmd, &cand.cachedIcon, &dummyName);
            if (cand.subtitle.empty() && !dummyName.empty()) {
                cand.subtitle = std::move(dummyName);
                cand.subLower = ToLowerString(cand.subtitle);
            }
        }
    }
}

int ScoreCandidateAgainstQuery(const std::wstring& cmdLower,
                               const std::wstring& subLower,
                               const std::wstring& queryLower,
                               int baseBonus) {
    if (queryLower.empty()) return -1;

    if (cmdLower == queryLower) return 1000 + baseBonus;
    if (cmdLower.find(queryLower) == 0) {
        return 850 + baseBonus - (int)(std::min)(cmdLower.size(), (size_t)60);
    }
    if (subLower == queryLower) return 800 + baseBonus;
    if (subLower.find(queryLower) == 0) {
        return 720 + baseBonus - (int)(std::min)(subLower.size(), (size_t)60);
    }

    // Word boundary match in command or subtitle
    size_t posCmd = cmdLower.find(queryLower);
    if (posCmd != std::wstring::npos) {
        bool wordStart = (posCmd == 0 || cmdLower[posCmd - 1] == L' ' || cmdLower[posCmd - 1] == L'-' || cmdLower[posCmd - 1] == L'_');
        return (wordStart ? 650 : 520) + baseBonus - (int)posCmd;
    }

    size_t posSub = subLower.find(queryLower);
    if (posSub != std::wstring::npos) {
        bool wordStart = (posSub == 0 || subLower[posSub - 1] == L' ' || subLower[posSub - 1] == L'-');
        return (wordStart ? 580 : 420) + baseBonus - (int)posSub;
    }

    return -1;
}

void ClearSuggestionItems(std::vector<HistoryItem>& items) {
    for (auto& item : items) {
        if (item.hIcon && item.ownsIcon) {
            DestroyIcon(item.hIcon);
            item.hIcon = nullptr;
        }
    }
    items.clear();
}

void UpdateAppSuggestionsForQuery(RunDialogState* state, const std::wstring& rawQuery) {
    if (!state) return;

    std::wstring trimmed = TrimCommandString(rawQuery);
    // Preserve the compact layout's existing suggestions behavior.
    bool isCompact = state->settings.dialogLayout == DialogLayout::Pill;
    bool appSugEnabled = isCompact || state->settings.enableAppSuggestions;
    int configuredMax  = isCompact
        ? (state->settings.maxHistoryItems > 0 ? state->settings.maxHistoryItems : 20)
        : state->settings.maxHistoryItems;

    std::wstring mathResultStr, mathCleanExpr;
    bool hasMathResult = TryEvaluateMathExpression(trimmed, &mathResultStr, &mathCleanExpr);
    int maxItems = (std::max)(hasMathResult ? 1 : 0, configuredMax);

    if ((!appSugEnabled && !hasMathResult) || maxItems <= 0 || trimmed.empty()) {
        state->lastSuggestedQuery.clear();
        if (state->showingSuggestions || !state->suggestions.empty()) {
            int oldHeight = state->totalHeight;
            state->showingSuggestions = false;
            ClearSuggestionItems(state->suggestions);
            state->hoveredRow = -1;
            state->pressedRow = -1;
            state->selectedRow = -1;
            RecomputeDialogMetrics(state);
            ResizeDialogPreservingBottomAnchor(state, oldHeight);
        }
        return;
    }

    // Instant 0ms fast-path when pressing Space (trimmed query did not change!)
    if (state->showingSuggestions && trimmed == state->lastSuggestedQuery) {
        return;
    }
    state->lastSuggestedQuery = trimmed;

    // Fast-path guard for purely special characters (e.g. "/", "//", "\\", "...") that are not math expressions:
    // Never scan catalog, extract icons, or resize window when input contains zero alphanumeric characters!
    bool hasQueryAlnum = false;
    for (wchar_t ch : trimmed) {
        if (iswalnum(ch)) {
            hasQueryAlnum = true;
            break;
        }
    }
    if (!hasQueryAlnum && !hasMathResult) {
        if (!state->showingSuggestions || !state->suggestions.empty()) {
            int oldHeight = state->totalHeight;
            state->showingSuggestions = true;
            ClearSuggestionItems(state->suggestions);
            state->hoveredRow = -1;
            state->pressedRow = -1;
            state->selectedRow = -1;
            RecomputeDialogMetrics(state);
            ResizeDialogPreservingBottomAnchor(state, oldHeight);
        }
        return;
    }

    EnsureAppCatalogPopulated();

    std::wstring queryLower = ToLowerString(trimmed);
    struct ScoredMatch {
        int score;
        HistoryItem item;
    };
    std::vector<ScoredMatch> matches;

    // 0a. Instant Math Calculator result (e.g. "1+1" -> "2")
    if (hasMathResult) {
        HistoryItem mathItem;
        mathItem.cmd = mathResultStr;
        mathItem.execTarget = mathResultStr;
        mathItem.appName = mathCleanExpr + L" = " + mathResultStr;
        mathItem.isSuggestion = true;
        mathItem.ownsIcon = false;
        mathItem.isMathResult = true;
        mathItem.mathResultValue = mathResultStr;

        {
            std::lock_guard<std::mutex> lock(g_catalogMutex);
            for (auto& cand : g_appCatalog) {
                if (cand.cmdLower == L"calc") {
                    LazilyResolveCandidateMetadata(cand, state->i18n.appTag);
                    mathItem.hIcon = cand.cachedIcon;
                    break;
                }
            }
        }
        matches.push_back({ 5000, std::move(mathItem) });
    }

    // 0b. Instant Web Search command detection (google:<keyword>)
    std::wstring webSearchKeyword;
    int webSearchKind = ParseWebSearchCommand(trimmed, &webSearchKeyword);
    if (webSearchKind != 0) {
        const auto& strings = GetRunSupplementalStrings(state->settings.language);
        HistoryItem webItem;
        webItem.cmd = trimmed;
        webItem.execTarget = trimmed;
        webItem.appName = webSearchKeyword.empty()
            ? strings.ggSearchEmptyHint
            : (std::wstring(strings.ggSearchQueryPrefix) + webSearchKeyword + L"\"");
        webItem.isSuggestion = true;
        webItem.ownsIcon = false;
        webItem.webSearchKind = 1;
        webItem.webSearchQuery = webSearchKeyword;

        {
            std::lock_guard<std::mutex> lock(g_catalogMutex);
            for (auto& cand : g_appCatalog) {
                if (cand.cmdLower == L"google:") {
                    if (!cand.iconResolved) {
                        cand.iconSource = GetDefaultBrowserExecutablePath();
                    }
                    LazilyResolveCandidateMetadata(cand, state->i18n.appTag);
                    webItem.hIcon = cand.cachedIcon;
                    break;
                }
            }
        }
        matches.push_back({ 2500, std::move(webItem) });
    }

    // 0b. Score user-defined Custom Command Aliases (highest priority after math/web)
    for (const auto& ca : state->settings.customAliases) {
        std::wstring aliasLower = ToLowerString(ca.alias);
        std::wstring cmdLower   = ToLowerString(ca.command);
        int score = ScoreCandidateAgainstQuery(aliasLower, cmdLower, queryLower, 1200);
        if (score > 0) {
            HistoryItem aliasItem;
            aliasItem.cmd = ca.alias;
            aliasItem.execTarget = ca.command;
            aliasItem.appName = ca.runAsAdmin ? (L"[Admin] " + ca.command) : ca.command;
            aliasItem.isSuggestion = true;
            aliasItem.isAlias = true;
            aliasItem.aliasRunAsAdmin = ca.runAsAdmin;
            aliasItem.ownsIcon = true;
            std::wstring dummyName;
            ResolveCommandMetadata(ca.command, &aliasItem.hIcon, &dummyName);
            matches.push_back({ score, std::move(aliasItem) });
        }
    }

    // 1. Score recent history items first (giving them a slight recency bonus and keeping their timestamp)
    for (size_t i = 0; i < state->history.size(); ++i) {
        const auto& h = state->history[i];
        std::wstring subL = ToLowerString(h.appName);
        const int bonus = 45 - (int)i * 2;
        int score = ScoreCandidateAgainstQuery(ToLowerString(GetRunItemDisplayCommand(h)), subL, queryLower, bonus);
        if (h.isShortcutFile) {
            score = (std::max)(score, ScoreCandidateAgainstQuery(ToLowerString(h.cmd), subL, queryLower, bonus));
        }
        if (score > 0) {
            HistoryItem copy = h;
            copy.ownsIcon = false;
            copy.isSuggestion = false;
            matches.push_back({ score, std::move(copy) });
        }
    }

    // 2. Score catalog items (Built-in commands, App Paths, Start Menu apps)
    {
        std::lock_guard<std::mutex> lock(g_catalogMutex);
        for (auto& cand : g_appCatalog) {
            int bonus = cand.isBuiltin ? 25 : (cand.isShortcutFile ? 0 : 15);
            int score = ScoreCandidateAgainstQuery(cand.cmdLower, cand.subLower, queryLower, bonus);
            if (score <= 0) continue;

            const bool alreadyInMatches = std::any_of(matches.begin(), matches.end(), [&](const ScoredMatch& m) {
                if (cand.isShortcutFile || m.item.isShortcutFile) {
                    return cand.isShortcutFile && m.item.isShortcutFile &&
                           _wcsicmp(m.item.execTarget.c_str(), cand.execTarget.c_str()) == 0;
                }
                const auto key = ToLowerString(m.item.cmd);
                return key == cand.cmdLower || (!cand.subtitle.empty() && key == cand.subLower);
            });
            if (alreadyInMatches) continue;

            HistoryItem item;
            item.cmd = cand.isShortcutFile ? L"\"" + cand.execTarget + L"\"" : cand.cmd;
            if (cand.isShortcutFile) item.displayCmd = cand.cmd;
            item.execTarget = cand.execTarget;
            item.appName = cand.subtitle.empty() ? state->i18n.appTag : cand.subtitle;
            item.timeStr.clear();
            item.hIcon = cand.cachedIcon;
            item.ownsIcon = false;
            item.isSuggestion = true;
            item.isShortcutFile = cand.isShortcutFile;
            matches.push_back({ score, std::move(item) });
        }
    }

    std::stable_sort(matches.begin(), matches.end(),
                     [](const ScoredMatch& a, const ScoredMatch& b) { return a.score > b.score; });

    if ((int)matches.size() > maxItems) {
        for (size_t i = static_cast<size_t>(maxItems); i < matches.size(); ++i) {
            if (matches[i].item.hIcon && matches[i].item.ownsIcon) {
                DestroyIcon(matches[i].item.hIcon);
                matches[i].item.hIcon = nullptr;
            }
        }
        matches.resize(maxItems);
    }

    // Lazily resolve icons only for the top visible rows (<= visibleHistoryRows) for 0ms typing!
    {
        std::lock_guard<std::mutex> lock(g_catalogMutex);
        int visLimit = std::clamp(state->settings.visibleHistoryRows, 3, 10);
        int resolvedCount = 0;
        for (auto& m : matches) {
            if (resolvedCount++ >= visLimit) break;
            if (!m.item.isSuggestion || m.item.hIcon != nullptr) continue;
            std::wstring keyL = ToLowerString(GetRunItemDisplayCommand(m.item));
            for (auto& cand : g_appCatalog) {
                if (cand.cmdLower == keyL) {
                    LazilyResolveCandidateMetadata(cand, state->i18n.appTag);
                    m.item.hIcon = cand.cachedIcon;
                    m.item.ownsIcon = false;
                    if (!cand.subtitle.empty()) {
                        m.item.appName = cand.subtitle;
                    }
                    break;
                }
            }
        }
    }

    int oldHeight = state->totalHeight;
    ClearSuggestionItems(state->suggestions);
    for (auto& m : matches) {
        state->suggestions.push_back(std::move(m.item));
    }
    state->showingSuggestions = true;
    state->hoveredRow = -1;
    state->pressedRow = -1;
    state->selectedRow = -1;

    RecomputeDialogMetrics(state);
    ResizeDialogPreservingBottomAnchor(state, oldHeight);
}

void LoadHistoryItems(RunDialogState* state) {
    state->selectedRow = -1;
    state->hoveredRow = -1;
    for (auto& item : state->history) {
        if (item.hIcon && item.ownsIcon) DestroyIcon(item.hIcon);
    }
    state->history.clear();

    int maxItems = state->settings.maxHistoryItems;
    if (maxItems <= 0) return;

    FILETIME ftRunMruWrite = {};
    HKEY hMruKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\RunMRU",
                      0, KEY_READ, &hMruKey) == ERROR_SUCCESS) {
        RegQueryInfoKeyW(hMruKey, nullptr, nullptr, nullptr, nullptr, nullptr,
                         nullptr, nullptr, nullptr, nullptr, nullptr, &ftRunMruWrite);
        RegCloseKey(hMruKey);
    }
    if (ftRunMruWrite.dwLowDateTime == 0 && ftRunMruWrite.dwHighDateTime == 0) {
        GetSystemTimeAsFileTime(&ftRunMruWrite);
    }

    auto storedTimestamps = LoadStoredTimestamps();
    auto hiddenMruKeys = LoadHiddenMruCommands();
    bool timestampsModified = false;

    auto isHiddenInMru = [&](const std::wstring& normKey) {
        return std::find(hiddenMruKeys.begin(), hiddenMruKeys.end(), normKey) != hiddenMruKeys.end();
    };

    auto addUniqueCommand = [&](const std::wstring& rawText, bool checkHiddenList, bool pinnedFlag = false) {
        if (!pinnedFlag && (int)state->history.size() >= maxItems) return;
        std::wstring cleanText = TrimCommandString(rawText);
        std::wstring normKey = NormalizeCmdKey(cleanText);
        if (normKey.empty()) return;

        if (checkHiddenList && isHiddenInMru(normKey)) {
            return;
        }

        for (const auto& existing : state->history) {
            if (NormalizeCmdKey(existing.cmd) == normKey) {
                return;
            }
        }

        HistoryItem item = RestoreRunHistoryItem(cleanText);
        ResolveCommandMetadata(cleanText, &item.hIcon, &item.appName);
        item.ownsIcon = true;
        item.isSuggestion = false;
        item.isPinned = pinnedFlag;
        item.timeStr = LookupOrInitTimestamp(
            cleanText, ftRunMruWrite, state->i18n.todayPrefix, storedTimestamps, &timestampsModified);
        state->history.push_back(std::move(item));
    };

    // 0. Always load Pinned Commands at the very top (never evicted by MRU limit)
    auto pinnedCommands = LoadPinnedCommands();
    for (const auto& pCmd : pinnedCommands) {
        addUniqueCommand(pCmd, false, true);
    }

    for (const auto& entry : storedTimestamps) {
        if ((int)state->history.size() >= maxItems) break;
        addUniqueCommand(entry.displayCmd.empty() ? entry.cmdKey : entry.displayCmd, false);
    }

    if (state->hCombo) {
        int count = (int)SendMessageW(state->hCombo, CB_GETCOUNT, 0, 0);
        for (int i = 0; i < count && (int)state->history.size() < maxItems; ++i) {
            int len = (int)SendMessageW(state->hCombo, CB_GETLBTEXTLEN, i, 0);
            if (len > 0 && static_cast<size_t>(len) <= kMaxRunTextLength) {
                std::wstring text(len + 1, L'\0');
                SendMessageW(state->hCombo, CB_GETLBTEXT, i, (LPARAM)text.data());
                text.resize(wcslen(text.c_str()));
                addUniqueCommand(text, true);
            }
        }
    }

    if ((int)state->history.size() < maxItems) {
        HKEY hKey = nullptr;
        if (RegOpenKeyExW(HKEY_CURRENT_USER,
                          L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\RunMRU",
                          0, KEY_READ, &hKey) == ERROR_SUCCESS) {
            wchar_t mruList[64] = {};
            DWORD cbList = sizeof(mruList);
            if (RegGetValueW(hKey, nullptr, L"MRUList", RRF_RT_REG_SZ, nullptr, mruList, &cbList) == ERROR_SUCCESS) {
                for (int i = 0; mruList[i] != L'\0' && (int)state->history.size() < maxItems; ++i) {
                    wchar_t valName[2] = { mruList[i], L'\0' };
                    DWORD bytes = 0;
                    if (RegGetValueW(hKey, nullptr, valName, RRF_RT_REG_SZ, nullptr, nullptr, &bytes) != ERROR_SUCCESS ||
                        bytes < sizeof(wchar_t) || bytes > (kMaxRunTextLength + 3) * sizeof(wchar_t)) continue;
                    std::wstring command(bytes / sizeof(wchar_t), L'\0');
                    if (RegGetValueW(hKey, nullptr, valName, RRF_RT_REG_SZ, nullptr, command.data(), &bytes) != ERROR_SUCCESS) continue;
                    command.resize(wcslen(command.c_str()));
                    if (command.ends_with(L"\\1")) command.resize(command.size() - 2);
                    addUniqueCommand(command, true);
                }
            }
            RegCloseKey(hKey);
        }
    }

    if (timestampsModified) {
        SaveStoredTimestamps(storedTimestamps);
    }
}

// Measure button label width in DIPs at 96 DPI so buttons fit both text and right-side icon cleanly
int MeasureButtonWidthAt96Dpi(const wchar_t* label, int minWidth96) {
    if (!label || !label[0]) return minWidth96;
    int textWidth96 = (int)wcslen(label) * 7;
    if (g_pDWriteFactory) {
        IDWriteTextFormat* pFmt = nullptr;
        if (SUCCEEDED(g_pDWriteFactory->CreateTextFormat(
                GetPreferredFluentFontFamily(), nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, 13.0f, L"", &pFmt))) {
            IDWriteTextLayout* pLayout = nullptr;
            if (SUCCEEDED(g_pDWriteFactory->CreateTextLayout(
                    label, (UINT32)wcslen(label), pFmt, 400.0f, 30.0f, &pLayout))) {
                DWRITE_TEXT_METRICS tm = {};
                if (SUCCEEDED(pLayout->GetMetrics(&tm))) {
                    textWidth96 = (int)std::ceil(tm.widthIncludingTrailingWhitespace);
                }
                pLayout->Release();
            }
            pFmt->Release();
        }
    }
    // 12px left pad + textWidth + 12px gap + 14px icon + 10px right pad = textWidth + 48
    int computed = textWidth96 + 48;
    return (std::max)(computed, minWidth96);
}

int GetMacOsTitleBarHeight(const RunDialogState* state) {
    if (!state || !state->settings.macOsUi) return 0;
    return DpiScaleS(32, state);
}

int GetDetachedGap(const RunDialogState* state) {
    // Classic, Fluent, and macOS 27 layouts seamlessly join sections into one unified panel
    if (state && (state->settings.macOsUi || state->settings.dialogLayout != DialogLayout::Pill)) return 0;
    return DpiScaleS(kBaseDetachedGap, state);
}

bool ShouldShowRunElevation(const RunDialogState* state) {
    bool defaultAdmin = state->settings.runAsAdmin;
    if (!defaultAdmin && !state->settings.customAliases.empty()) {
        if (const auto* item = GetSelectedRunItem(state)) {
            defaultAdmin = item->isAlias && item->aliasRunAsAdmin;
            if (!defaultAdmin && !item->isShortcutFile) {
                ResolveCustomAlias(state->settings, item->execTarget.empty() ? item->cmd : item->execTarget,
                                   nullptr, &defaultAdmin);
            }
        } else if (state->hModernEdit) {
            ResolveCustomAlias(state->settings, GetEffectiveInputText(state->hModernEdit), nullptr, &defaultAdmin);
        }
    }
    return ResolveRunElevationIndicator(defaultAdmin, state->enterPreview, state->settings.inlineAdminIndicator);
}

int GetAdminBannerHeight(const RunDialogState* state) {
    if (!state || state->settings.inlineAdminIndicator || !ShouldShowRunElevation(state)) return 0;
    return DpiScaleS(kBaseAdminBannerHeight, state);
}

int GetAdminBannerGap(const RunDialogState* state) {
    if (GetAdminBannerHeight(state) <= 0) return 0;
    return GetDetachedGap(state);
}

int GetHistoryCardHeight(const RunDialogState* state) {
    if (!state) return 0;
    return (std::max)(0, state->historyCardHeight);
}

bool IsInputAboveLists(const RunDialogState* state) {
    return state->anchoredTop && state->settings.dialogLayout != DialogLayout::Fluent;
}

int GetAdminBannerTopY(const RunDialogState* state) {
    int adminH = GetAdminBannerHeight(state);
    if (!state || adminH <= 0) return 0;
    int titleH = GetMacOsTitleBarHeight(state);
    if (!IsInputAboveLists(state)) {
        int cardH = GetHistoryCardHeight(state);
        return titleH + ((cardH > 0) ? (cardH + GetDetachedGap(state)) : 0);
    }
    return titleH + GetInputBarHeight(state) + GetAdminBannerGap(state);
}

int GetInputBarTopY(const RunDialogState* state) {
    if (!state) return 0;
    int titleH = GetMacOsTitleBarHeight(state);
    return IsInputAboveLists(state) ? titleH : (titleH + state->topAreaHeight);
}

int GetDetachedCardTopY(const RunDialogState* state) {
    if (!state || state->historyCardHeight <= 0) return 0;
    int titleH = GetMacOsTitleBarHeight(state);
    if (!IsInputAboveLists(state)) return titleH;
    int adminExtra = GetAdminBannerHeight(state) + GetAdminBannerGap(state);
    return titleH + GetInputBarHeight(state) + adminExtra + GetDetachedGap(state);
}

ActionWidths GetVisibleActionButtonWidths(const RunDialogState* state, int btnH) {
    auto& widths96 = state->actionWidthsAt96Dpi;
    if (widths96[0] == 0) {
        widths96 = {MeasureButtonWidthAt96Dpi(state->i18n.browseBtn, 86),
                    MeasureButtonWidthAt96Dpi(state->i18n.runBtn, 80),
                    MeasureButtonWidthAt96Dpi(state->i18n.exitBtn, 76)};
    }
    const auto scaleBtnW = [&](size_t index) {
        const float textScale = GetFontSizeSF(13.0f, state) / 13.0f;
        return static_cast<int>(std::ceil((widths96[index] - 48) * textScale)) + DpiScaleS(48, state);
    };
    const bool isCompact = state->settings.dialogLayout == DialogLayout::Pill;
    const bool isMacOs = state->settings.macOsUi;
    const bool compactActions = isMacOs || state->settings.dialogLayout != DialogLayout::Classic;
    const int wBrowse = compactActions ? btnH : scaleBtnW(0);
    const int wRun = isCompact ? btnH : scaleBtnW(1);
    // In macOS mode, the Red traffic-light dot closes the dialog, so hide the redundant Close (Thoát) button
    const int wClose = isMacOs ? 0 : (compactActions ? btnH : scaleBtnW(2));
    return VisibleActionWidths(state->settings.hiddenActions, {wBrowse, wRun, wClose, btnH});
}

int GetInputLeft(const RunDialogState* state) {
    return DpiScaleS(state->settings.dialogLayout == DialogLayout::Pill ? 46 : 50, state);
}

int GetModifierIndicatorWidth(const RunDialogState* state) {
    const bool reserveSlot = state->settings.inlineAdminIndicator || state->enterPreview == RunEnterAction::Terminal;
    return reserveSlot ? DpiScaleS(26, state) : 0;
}

int GetDlgWidth(const RunDialogState* state) {
    if (!state) return kBaseDlgWidth;
    const auto preset = state->settings.dialogWidthPreset;
    const int requested = preset == DialogWidthPreset::Default && state->settings.customDialogWidth > 0
        ? DpiScale(state->settings.customDialogWidth, state->dpi)
        : DpiScaleS(GetLayoutWidthDip(state->settings.dialogLayout, preset), state);
    const auto widths = GetVisibleActionButtonWidths(state, GetActionButtonHeight(state, GetInputBarHeight(state)));
    int occupiedWidth = GetModifierIndicatorWidth(state);
    int visible = occupiedWidth > 0;
    for (const auto width : widths) {
        occupiedWidth += width;
        visible += width > 0;
    }
    const int controls = GetInputLeft(state) + DpiScaleS(kBasePanelInset, state) + DpiScaleS(8, state) +
                         occupiedWidth + (std::max)(0, visible - 1) * DpiScaleS(6, state);
    return FitDialogWidth(requested, controls, DpiScaleS(100, state));
}

ActionButtonsLayout GetActionButtonsLayout(const RunDialogState* state) {
    int dlgW = GetDlgWidth(state);
    int barH = GetInputBarHeight(state);
    UINT dpi = state->dpi;
    const int btnH = GetActionButtonHeight(state, barH);
    const int gap = DpiScaleS(6, state);
    const int rightMargin = DpiScaleS(kBasePanelInset, state);
    const auto widths = GetVisibleActionButtonWidths(state, btnH);

    int barTop = GetInputBarTopY(state);
    int top = barTop + GetVerticalPanelInset(barH, btnH, false);
    ActionButtonsLayout layout = {};

    int right = dlgW - rightMargin;
    int editRightAnchor = right;
    auto placeControl = [&](int width) -> RECT {
        if (width == 0) return {};
        RECT rect{ right - width, top, right, top + btnH };
        editRightAnchor = rect.left;
        right = rect.left - gap;
        return rect;
    };
    if (state->settings.dialogLayout == DialogLayout::Fluent) {
        // Consistent Fluent order (L->R): Browse, Settings, Run (Primary), Close
        layout.rcClose  = placeControl(widths[static_cast<size_t>(RunAction::Close)]);
        layout.rcRun    = placeControl(widths[static_cast<size_t>(RunAction::Run)]);
        layout.rcGear   = placeControl(widths[static_cast<size_t>(RunAction::Settings)]);
        layout.rcBrowse = placeControl(widths[static_cast<size_t>(RunAction::Browse)]);
    } else {
        layout.rcGear   = placeControl(widths[static_cast<size_t>(RunAction::Settings)]);
        layout.rcClose  = placeControl(widths[static_cast<size_t>(RunAction::Close)]);
        layout.rcRun    = placeControl(widths[static_cast<size_t>(RunAction::Run)]);
        layout.rcBrowse = placeControl(widths[static_cast<size_t>(RunAction::Browse)]);
    }
    layout.rcModifierIndicator = placeControl(GetModifierIndicatorWidth(state));

    int editH = (std::max)(DpiScaleS(24, state), (int)std::ceil(GetFontSizeSF(13.5f, state) * 1.6f));
    editH = (std::min)(editH, barH - DpiScale(6, dpi, 100));
    int editTop = barTop + (barH - editH) / 2;
    int editLeft = GetInputLeft(state);
    layout.rcEdit = {
        editLeft,
        editTop,
        editRightAnchor - DpiScaleS(8, state),
        editTop + editH
    };
    return layout;
}

bool HasVerticalScrollbar(const RunDialogState* state) {
    if (!state) return false;
    int totalRows = (int)GetActiveRowItems(state).size();
    int visRows = GetVisibleRowCount(state);
    return totalRows > visRows && visRows > 0;
}

RECT GetScrollbarTrackRect(const RunDialogState* state) {
    if (!HasVerticalScrollbar(state)) return { 0, 0, 0, 0 };
    int dlgW = GetDlgWidth(state);
    int cardTop = GetDetachedCardTopY(state);
    int padTop = GetListPadding(state);
    int padBot = GetListPadding(state, true);
    int cardH  = GetHistoryCardHeight(state);
    int rightPad = DpiScaleS(8, state);
    int trackW = DpiScaleS(6, state);
    return {
        dlgW - rightPad - trackW,
        cardTop + padTop + DpiScaleS(4, state),
        dlgW - rightPad,
        cardTop + cardH - padBot - DpiScaleS(4, state)
    };
}

RECT GetScrollbarThumbRect(const RunDialogState* state) {
    RECT rcTrack = GetScrollbarTrackRect(state);
    if (rcTrack.right <= rcTrack.left || rcTrack.bottom <= rcTrack.top) return { 0, 0, 0, 0 };

    int totalRows = (int)GetActiveRowItems(state).size();
    int visRows = GetVisibleRowCount(state);
    if (totalRows <= visRows || visRows <= 0) return { 0, 0, 0, 0 };

    int trackH = rcTrack.bottom - rcTrack.top;
    int minThumbH = DpiScaleS(24, state);
    int thumbH = (std::max)(minThumbH, MulDiv(trackH, visRows, totalRows));
    thumbH = (std::min)(thumbH, trackH);

    int maxScroll = totalRows - visRows;
    int availSlide = (std::max)(0, trackH - thumbH);
    int thumbTop = rcTrack.top + (maxScroll > 0 ? MulDiv(availSlide, std::clamp(state->scrollOffset, 0, maxScroll), maxScroll) : 0);
    return { rcTrack.left, thumbTop, rcTrack.right, thumbTop + thumbH };
}

int HitTestHistoryRow(const RunDialogState* state, POINT pt) {
    const auto& activeRows = GetActiveRowItems(state);
    int visRows = GetVisibleRowCount(state);
    int cardTop = GetDetachedCardTopY(state);
    int padTop = GetListPadding(state);
    int padBot = GetListPadding(state, true);
    int cardH  = GetHistoryCardHeight(state);
    int rowH   = GetRowHeight(state);
    int dlgW   = GetDlgWidth(state);
    int padX   = DpiScaleS(kBasePanelInset, state);
    int scrollbarReserve = HasVerticalScrollbar(state) ? DpiScaleS(kBaseScrollbarReserve, state) : 0;

    if (activeRows.empty() || visRows <= 0 || cardH <= 0 ||
        pt.y < cardTop + padTop || pt.y >= cardTop + cardH - padBot) {
        return -1;
    }
    if (pt.x < padX || pt.x >= dlgW - padX - scrollbarReserve) return -1;
    int visIdx = (pt.y - (cardTop + padTop)) / rowH;
    if (visIdx >= 0 && visIdx < visRows) {
        int actualIdx = state->scrollOffset + visIdx;
        if (actualIdx >= 0 && actualIdx < (int)activeRows.size()) {
            return actualIdx;
        }
    }
    return -1;
}

// --- Direct2D Liquid Glass, Vector Icons & DirectWrite Rendering Helpers ---

void DrawD2DGlassRim(ID2D1RenderTarget* pRT, D2D1_RECT_F rc, float radius, UINT dpi, bool isLight, float outerThicknessDip = 1.2f) {
    // Single crisp 5-stop refractive glass rim (no secondary inner border line)
    D2D1_GRADIENT_STOP stops[5] = {
        { 0.00f, D2D1::ColorF(1.00f, 1.00f, 1.00f, isLight ? 0.88f : 0.92f) },
        { 0.30f, D2D1::ColorF(185.0f / 255.0f, 228.0f / 255.0f, 1.00f, isLight ? 0.42f : 0.46f) },
        { 0.52f, D2D1::ColorF(1.00f, 1.00f, 1.00f, isLight ? 0.22f : 0.18f) },
        { 0.76f, D2D1::ColorF(1.00f, 210.0f / 255.0f, 240.0f / 255.0f, isLight ? 0.44f : 0.48f) },
        { 1.00f, D2D1::ColorF(1.00f, 1.00f, 1.00f, isLight ? 0.72f : 0.76f) }
    };

    ID2D1GradientStopCollection* pStops = nullptr;
    if (SUCCEEDED(pRT->CreateGradientStopCollection(stops, 5, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &pStops))) {
        ID2D1LinearGradientBrush* pEdgeBrush = nullptr;
        D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES gradProps = D2D1::LinearGradientBrushProperties(
            D2D1::Point2F(rc.left, rc.top), D2D1::Point2F(rc.right, rc.bottom));
        if (SUCCEEDED(pRT->CreateLinearGradientBrush(gradProps, pStops, &pEdgeBrush))) {
            D2D1_ROUNDED_RECT outerRRect = D2D1::RoundedRect(rc, radius, radius);
            pRT->DrawRoundedRectangle(outerRRect, pEdgeBrush, DpiScaleF(outerThicknessDip, dpi));
            pEdgeBrush->Release();
        }
        pStops->Release();
    }

    if (isLight) {
        ID2D1SolidColorBrush* pDarkRim = nullptr;
        if (SUCCEEDED(pRT->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.12f), &pDarkRim))) {
            pRT->DrawRoundedRectangle(D2D1::RoundedRect(rc, radius, radius), pDarkRim, DpiScaleF(0.85f, dpi));
            pDarkRim->Release();
        }
    }
}

void DrawD2DGlassButton(ID2D1RenderTarget* pRT, D2D1_RECT_F rc, float radius, UINT dpi,
                        D2D1_COLOR_F bgTint, bool hovered, bool pressed, bool isLight) {
    D2D1_ROUNDED_RECT rrect = D2D1::RoundedRect(rc, radius, radius);

    // Layer 1: Subtle Acrylic/Glass base
    ID2D1SolidColorBrush* pBaseBr = nullptr;
    if (SUCCEEDED(pRT->CreateSolidColorBrush(
            isLight ? D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.035f) : D2D1::ColorF(0.69f, 0.69f, 0.69f, 0.06f), &pBaseBr))) {
        pRT->FillRoundedRectangle(rrect, pBaseBr);
        pBaseBr->Release();
    }

    // Layer 2: Button background tint (0.28 base opacity in live-update ControlTemplate)
    if (bgTint.a > 0.001f) {
        ID2D1SolidColorBrush* pTintBr = nullptr;
        if (SUCCEEDED(pRT->CreateSolidColorBrush(bgTint, &pTintBr))) {
            pRT->FillRoundedRectangle(rrect, pTintBr);
            pTintBr->Release();
        }
    }

    // Layer 3: Diagonal highlight sheen (0.16 normal, 0.30 PointerOver, 0.50 Pressed)
    float hlOpacity = pressed ? 0.50f : (hovered ? 0.30f : 0.16f);
    D2D1_GRADIENT_STOP hlStops[3] = {
        { 0.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.00f * hlOpacity) },
        { 0.45f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.00f) },
        { 1.00f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.533f * hlOpacity) }
    };

    ID2D1GradientStopCollection* pHlStops = nullptr;
    if (SUCCEEDED(pRT->CreateGradientStopCollection(hlStops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &pHlStops))) {
        ID2D1LinearGradientBrush* pHlBrush = nullptr;
        D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES gradProps = D2D1::LinearGradientBrushProperties(
            D2D1::Point2F(rc.left, rc.top), D2D1::Point2F(rc.right, rc.bottom));
        if (SUCCEEDED(pRT->CreateLinearGradientBrush(gradProps, pHlStops, &pHlBrush))) {
            pRT->FillRoundedRectangle(rrect, pHlBrush);
            pHlBrush->Release();
        }
        pHlStops->Release();
    }

    // Layer 4: Outer refractive border (1.2 DIP) + inner hairline border
    DrawD2DGlassRim(pRT, rc, radius, dpi, isLight, 1.2f);
}

template <typename Target>
void DrawD2DPinVector(Target* pRT, ID2D1Brush* pBr, ID2D1StrokeStyle* pStroke,
                      float cx, float cy, UINT dpi) {
    float s = (float)dpi / 96.0f;
    float sw = 1.45f * s;
    // Tilted pushpin head + needle
    pRT->DrawLine(D2D1::Point2F(cx - 2.2f * s, cy - 4.4f * s), D2D1::Point2F(cx + 4.4f * s, cy + 2.2f * s), pBr, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(cx - 0.8f * s, cy - 3.0f * s), D2D1::Point2F(cx - 3.2f * s, cy + 0.2f * s), pBr, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(cx + 3.0f * s, cy + 0.8f * s), D2D1::Point2F(cx - 0.2f * s, cy + 3.2f * s), pBr, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(cx - 3.2f * s, cy + 0.2f * s), D2D1::Point2F(cx - 0.2f * s, cy + 3.2f * s), pBr, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(cx - 1.7f * s, cy + 1.7f * s), D2D1::Point2F(cx - 4.6f * s, cy + 4.6f * s), pBr, sw, pStroke);
}

template <typename Target>
void DrawD2DClockVector(Target* pRT, ID2D1Brush* pBrush, ID2D1StrokeStyle* pStroke,
                        float cx, float cy, UINT dpi) {
    float r = DpiScaleF(5.8f, dpi);
    float sw = DpiScaleF(1.25f, dpi);
    pRT->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(cx, cy - DpiScaleF(3.2f, dpi)),
                  D2D1::Point2F(cx, cy + DpiScaleF(0.4f, dpi)), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(cx, cy + DpiScaleF(0.4f, dpi)),
                  D2D1::Point2F(cx + DpiScaleF(2.5f, dpi), cy + DpiScaleF(1.8f, dpi)), pBrush, sw, pStroke);
}

// Folder outline icon for the Browse ("Duyệt") button
template <typename Target>
void DrawD2DFolderVector(Target* pRT, ID2D1Brush* pBrush, ID2D1StrokeStyle* pStroke,
                         float cx, float cy, UINT dpi) {
    float hw = DpiScaleF(5.8f, dpi);
    float hh = DpiScaleF(4.4f, dpi);
    float left   = cx - hw;
    float right  = cx + hw;
    float top    = cy - hh;
    float bottom = cy + hh;
    float tabW   = DpiScaleF(4.4f, dpi);
    float tabH   = DpiScaleF(1.8f, dpi);
    float sw     = DpiScaleF(1.3f, dpi);

    pRT->DrawLine(D2D1::Point2F(left, top), D2D1::Point2F(left + tabW, top), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(left + tabW, top), D2D1::Point2F(left + tabW + DpiScaleF(1.4f, dpi), top + tabH), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(left, top + tabH), D2D1::Point2F(right, top + tabH), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(right, top + tabH), D2D1::Point2F(right, bottom), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(right, bottom), D2D1::Point2F(left, bottom), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(left, bottom), D2D1::Point2F(left, top), pBrush, sw, pStroke);
}

// Return/Enter arrow icon ("↵") for the Run ("Chạy") button
template <typename Target>
void DrawD2DReturnArrowVector(Target* pRT, ID2D1Brush* pBrush, ID2D1StrokeStyle* pStroke,
                              float cx, float cy, UINT dpi) {
    float sw = DpiScaleF(1.4f, dpi);
    float rightX = cx + DpiScaleF(4.4f, dpi);
    float leftX  = cx - DpiScaleF(4.4f, dpi);
    float topY   = cy - DpiScaleF(3.8f, dpi);
    float midY   = cy + DpiScaleF(1.4f, dpi);
    float arrowW = DpiScaleF(2.9f, dpi);
    float arrowH = DpiScaleF(2.7f, dpi);

    pRT->DrawLine(D2D1::Point2F(rightX, topY), D2D1::Point2F(rightX, midY), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(rightX, midY), D2D1::Point2F(leftX, midY), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(leftX + arrowW, midY - arrowH), D2D1::Point2F(leftX, midY), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(leftX + arrowW, midY + arrowH), D2D1::Point2F(leftX, midY), pBrush, sw, pStroke);
}

// Close cross icon ("✕") for the Exit ("Thoát") button
template <typename Target>
void DrawD2DCloseCrossVector(Target* pRT, ID2D1Brush* pBrush, ID2D1StrokeStyle* pStroke,
                             float cx, float cy, UINT dpi) {
    float r  = DpiScaleF(3.8f, dpi);
    float sw = DpiScaleF(1.4f, dpi);
    pRT->DrawLine(D2D1::Point2F(cx - r, cy - r), D2D1::Point2F(cx + r, cy + r), pBrush, sw, pStroke);
    pRT->DrawLine(D2D1::Point2F(cx + r, cy - r), D2D1::Point2F(cx - r, cy + r), pBrush, sw, pStroke);
}

// Crisp 8-tooth Cog/Gear vector icon ("⚙️") for the In-App Settings button next to Exit
template <typename Target>
void DrawD2DGearVector(Target* pRT, ID2D1Brush* pBrush, ID2D1StrokeStyle* pStroke,
                       float cx, float cy, UINT dpi) {
    float innerR = DpiScaleF(2.2f, dpi);
    float bodyR  = DpiScaleF(4.6f, dpi);
    float toothR = DpiScaleF(6.3f, dpi);
    float swRing = DpiScaleF(1.4f, dpi);
    float swTooth = DpiScaleF(1.55f, dpi);

    for (int i = 0; i < 8; ++i) {
        float angle = i * (3.14159265f / 4.0f);
        float c = std::cos(angle);
        float s = std::sin(angle);
        pRT->DrawLine(
            D2D1::Point2F(cx + c * (bodyR - DpiScaleF(0.4f, dpi)), cy + s * (bodyR - DpiScaleF(0.4f, dpi))),
            D2D1::Point2F(cx + c * toothR, cy + s * toothR),
            pBrush, swTooth, pStroke);
    }
    pRT->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), bodyR, bodyR), pBrush, swRing, pStroke);
    pRT->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), innerR, innerR), pBrush, DpiScaleF(1.2f, dpi), pStroke);
}

// Crisp Windows Security / Administrator Shield vector icon
template <typename Target>
void DrawD2DShieldVector(Target* pRT, ID2D1Brush* pBrush, ID2D1StrokeStyle* pStroke,
                         float cx, float cy, UINT dpi, float scale = 1.0f) {
    if (!pRT) return;
    float sw = DpiScaleF(1.32f * scale, dpi);
    auto pt = [&](float dxDip, float dyDip) -> D2D1_POINT_2F {
        return D2D1::Point2F(cx + DpiScaleF(dxDip * scale, dpi), cy + DpiScaleF(dyDip * scale, dpi));
    };

    winrt::com_ptr<ID2D1Factory> factory;
    pRT->GetFactory(factory.put());
    if (factory) {
        ID2D1PathGeometry* pPath = nullptr;
        if (SUCCEEDED(factory->CreatePathGeometry(&pPath)) && pPath) {
            ID2D1GeometrySink* pSink = nullptr;
            if (SUCCEEDED(pPath->Open(&pSink)) && pSink) {
                pSink->BeginFigure(pt(0.0f, -6.1f), D2D1_FIGURE_BEGIN_HOLLOW);
                pSink->AddLine(pt(5.2f, -4.1f));
                pSink->AddLine(pt(5.0f, 0.3f));
                pSink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(pt(4.5f, 3.9f), pt(0.0f, 6.2f)));
                pSink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(pt(-4.5f, 3.9f), pt(-5.0f, 0.3f)));
                pSink->AddLine(pt(-5.2f, -4.1f));
                pSink->EndFigure(D2D1_FIGURE_END_CLOSED);
                pSink->Close();
                pSink->Release();
                pRT->DrawGeometry(pPath, pBrush, sw, pStroke);
            }
            pPath->Release();
        }
    }
    // Checkmark emblem inside the shield
    pRT->DrawLine(pt(-2.1f, 0.2f), pt(-0.5f, 1.8f), pBrush, DpiScaleF(1.25f * scale, dpi), pStroke);
    pRT->DrawLine(pt(-0.5f, 1.8f), pt(2.4f, -1.4f), pBrush, DpiScaleF(1.25f * scale, dpi), pStroke);
}

// --- Modern Windows 11 Fluent Acrylic / Liquid Glass Popup Menu Engine ---

enum class FluentMenuIcon {
    None = 0,
    History,
    ClearTrash,
    FolderPick,
    AdminShield,
    Terminal,
    RunArrow,
    Close,
    Settings,
    Pin
};

template <typename Target>
void DrawD2DFluentMenuIcon(Target* pRT, ID2D1Brush* pBrush, ID2D1StrokeStyle* pStroke,
                           FluentMenuIcon icon, float cx, float cy, UINT dpi) {
    float sw = DpiScaleF(1.3f, dpi);
    switch (icon) {
        case FluentMenuIcon::RunArrow:
            DrawD2DReturnArrowVector(pRT, pBrush, pStroke, cx, cy, dpi);
            break;
        case FluentMenuIcon::Close:
            DrawD2DCloseCrossVector(pRT, pBrush, pStroke, cx, cy, dpi);
            break;
        case FluentMenuIcon::Settings:
            DrawD2DGearVector(pRT, pBrush, pStroke, cx, cy, dpi);
            break;
        case FluentMenuIcon::Pin:
            DrawD2DPinVector(pRT, pBrush, pStroke, cx, cy, dpi);
            break;
        case FluentMenuIcon::History: {
            // Clock / History vector
            DrawD2DClockVector(pRT, pBrush, pStroke, cx, cy, dpi);
            break;
        }
        case FluentMenuIcon::ClearTrash: {
            // Fluent Trash / Delete bin icon
            float topY = cy - DpiScaleF(4.2f, dpi);
            float botY = cy + DpiScaleF(5.8f, dpi);
            float hw   = DpiScaleF(4.5f, dpi);
            float lidW = DpiScaleF(5.8f, dpi);
            pRT->DrawLine(D2D1::Point2F(cx - lidW, topY), D2D1::Point2F(cx + lidW, topY), pBrush, sw, pStroke);
            pRT->DrawLine(D2D1::Point2F(cx - DpiScaleF(2.0f, dpi), topY - DpiScaleF(1.6f, dpi)),
                          D2D1::Point2F(cx + DpiScaleF(2.0f, dpi), topY - DpiScaleF(1.6f, dpi)), pBrush, sw, pStroke);
            D2D1_RECT_F bodyRc = D2D1::RectF(cx - hw, topY + DpiScaleF(0.4f, dpi), cx + hw, botY);
            pRT->DrawRoundedRectangle(D2D1::RoundedRect(bodyRc, DpiScaleF(1.2f, dpi), DpiScaleF(1.2f, dpi)), pBrush, sw, pStroke);
            pRT->DrawLine(D2D1::Point2F(cx - DpiScaleF(1.6f, dpi), topY + DpiScaleF(2.6f, dpi)),
                          D2D1::Point2F(cx - DpiScaleF(1.6f, dpi), botY - DpiScaleF(2.2f, dpi)), pBrush, DpiScaleF(1.15f, dpi), pStroke);
            pRT->DrawLine(D2D1::Point2F(cx + DpiScaleF(1.6f, dpi), topY + DpiScaleF(2.6f, dpi)),
                          D2D1::Point2F(cx + DpiScaleF(1.6f, dpi), botY - DpiScaleF(2.2f, dpi)), pBrush, DpiScaleF(1.15f, dpi), pStroke);
            break;
        }
        case FluentMenuIcon::FolderPick: {
            DrawD2DFolderVector(pRT, pBrush, pStroke, cx, cy, dpi);
            break;
        }
        case FluentMenuIcon::AdminShield: {
            DrawD2DShieldVector(pRT, pBrush, pStroke, cx, cy, dpi, 1.0f);
            break;
        }
        case FluentMenuIcon::Terminal: {
            const auto point = [&](float x, float y) {
                return D2D1::Point2F(cx + DpiScaleF(x, dpi), cy + DpiScaleF(y, dpi));
            };
            const auto topLeft = point(-6.5f, -5.0f);
            const auto bottomRight = point(6.5f, 5.0f);
            const float radius = DpiScaleF(1.3f, dpi);
            const auto frame = D2D1::RectF(topLeft.x, topLeft.y, bottomRight.x, bottomRight.y);
            pRT->DrawRoundedRectangle(D2D1::RoundedRect(frame, radius, radius), pBrush, sw, pStroke);
            pRT->DrawLine(point(-3.5f, -1.8f), point(-1.4f, 0.0f), pBrush, sw, pStroke);
            pRT->DrawLine(point(-1.4f, 0.0f), point(-3.5f, 1.8f), pBrush, sw, pStroke);
            pRT->DrawLine(point(0.8f, 1.8f), point(3.6f, 1.8f), pBrush, sw, pStroke);
            break;
        }
        default:
            break;
    }
}

constexpr const wchar_t* SystemMenuGlyph(FluentMenuIcon icon) {
    switch (icon) {
        case FluentMenuIcon::History: return L"\uE81C";
        case FluentMenuIcon::ClearTrash: return L"\uE74D";
        case FluentMenuIcon::FolderPick: return L"\uE8B7";
        case FluentMenuIcon::Close: return L"\uE711";
        case FluentMenuIcon::AdminShield: return L"\uEA18";
        case FluentMenuIcon::Terminal: return L"\uE756";
        case FluentMenuIcon::RunArrow: return L"\uE751";
        case FluentMenuIcon::Settings: return L"\uE713";
        case FluentMenuIcon::Pin: return L"\uE840";
        default: return L"";
    }
}

const wchar_t* GetWindowsIconFontFamily() {
    winrt::com_ptr<IDWriteFontCollection> fonts;
    UINT32 index = 0;
    BOOL exists = FALSE;
    if (g_pDWriteFactory && SUCCEEDED(g_pDWriteFactory->GetSystemFontCollection(fonts.put())) &&
        SUCCEEDED(fonts->FindFamilyName(L"Segoe Fluent Icons", &index, &exists)) && exists) {
        return L"Segoe Fluent Icons";
    }
    return L"Segoe MDL2 Assets";
}

winrt::com_ptr<IDWriteTextFormat> CreateUiIconFormat(float size) {
    winrt::com_ptr<IDWriteTextFormat> format;
    if (SUCCEEDED(g_pDWriteFactory->CreateTextFormat(GetWindowsIconFontFamily(), nullptr,
            DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            size, L"", format.put()))) {
        format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    return format;
}

void DrawRunUiIcon(ID2D1RenderTarget* target, ID2D1Brush* brush, ID2D1StrokeStyle* stroke,
                   FluentMenuIcon icon, float x, float y, UINT dpi,
                   IDWriteTextFormat* format, float modScale = 1.0f) {
    if (!brush) return;
    if (format && *SystemMenuGlyph(icon)) {
        const float half = format->GetFontSize() * 0.75f;
        DrawCenteredText(target, SystemMenuGlyph(icon), 1, format,
                         D2D1::RectF(x - half, y - half, x + half, y + half), brush);
    } else if (stroke) {
        if (icon == FluentMenuIcon::AdminShield && modScale != 1.0f) {
            DrawD2DShieldVector(target, brush, stroke, x, y, dpi, modScale);
        } else {
            DrawD2DFluentMenuIcon(target, brush, stroke, icon, x, y, dpi);
        }
    }
}

struct FluentMenuItem {
    UINT id = 0;
    std::wstring label;
    FluentMenuIcon icon = FluentMenuIcon::None;
    bool isSeparator = false;
    const wchar_t* shortcut = nullptr;
};

struct FluentMenuSession {
    RunDialogState* dlgState = nullptr;
    UINT effectiveDpi = 96;
    bool isLight = false;
    SurfaceTheme surface = SurfaceTheme::Glass;
    std::vector<FluentMenuItem> items;
    int hoveredIdx = -1;
    int pressedIdx = -1;
    int width = 260;
    int shortcutColumnWidth = 0;
    bool hasIcons = false;
    int height = 100;
    bool trackingMouse = false;
    UINT selectedCmd = 0;
    bool running = true;
    bool mouseReleasedSinceOpen = false;
    bool wasForeground = false;

    // Persistent double-buffer DIB & Direct2D RenderTarget to eliminate menu hover flicker
    HDC hCachedMemDC = nullptr;
    HBITMAP hCachedBmp = nullptr;
    HGDIOBJ hOldCachedBmp = nullptr;
    DWORD* cachedDibPixels = nullptr;
    int cachedDibW = 0;
    int cachedDibH = 0;
    ID2D1DCRenderTarget* pCachedRT = nullptr;
};

void ReleaseFluentMenuRenderCache(FluentMenuSession* p) {
    if (!p) return;
    if (p->pCachedRT) {
        {
            std::lock_guard<std::mutex> lock(g_opticalCacheMutex);
            ReleaseOpticalCacheBitmap(g_menuOpticalCache);
        }
        p->pCachedRT->Release();
        p->pCachedRT = nullptr;
    }
    if (p->hCachedMemDC) {
        if (p->hOldCachedBmp) {
            SelectObject(p->hCachedMemDC, p->hOldCachedBmp);
            p->hOldCachedBmp = nullptr;
        }
        if (p->hCachedBmp) {
            DeleteObject(p->hCachedBmp);
            p->hCachedBmp = nullptr;
        }
        DeleteDC(p->hCachedMemDC);
        p->hCachedMemDC = nullptr;
    }
    p->cachedDibPixels = nullptr;
    p->cachedDibW = 0;
    p->cachedDibH = 0;
}

std::atomic<HWND> g_hActiveGearMenu{nullptr};
constexpr UINT_PTR kTimerMenuWatchdog = 9502;
constexpr wchar_t kFluentMenuClassName[] = L"WindhawkModernRunFluentMenuWnd";
constexpr int kMenuTextInset = 12;
constexpr int kMenuIconSize = 16;
constexpr int kMenuIconColumn = kMenuIconSize + 12;
constexpr int kMenuGroupHeight = 3;
constexpr int kWindowsMenuRowHeight = 32;
void CloseActiveGearMenu() {
    if (HWND hGearMenu = g_hActiveGearMenu.load()) {
        if (IsWindow(hGearMenu)) {
            PostMessageW(hGearMenu, WM_CLOSE, 0, 0);
        }
    }
}

int GetMenuRowHeight(const FluentMenuSession* s) {
    return DpiScale(34, s->effectiveDpi);
}

int GetMenuSeparatorHeight(const FluentMenuSession* s) {
    return DpiScale(kMenuGroupHeight, s->effectiveDpi);
}

int GetMenuPadY(const FluentMenuSession* s) {
    return DpiScale(kBasePanelInset, s->effectiveDpi) - DpiScale(kBaseRowHighlightInset, s->effectiveDpi);
}

void ComputeFluentMenuMetrics(FluentMenuSession* s) {
    int rowH = GetMenuRowHeight(s);
    int sepH = GetMenuSeparatorHeight(s);
    int padY = GetMenuPadY(s);

    float maxTextW = DpiScaleF(160.0f, s->effectiveDpi);
    if (g_pDWriteFactory) {
        IDWriteTextFormat* pFmt = nullptr;
        if (SUCCEEDED(g_pDWriteFactory->CreateTextFormat(
                GetPreferredFluentFontFamily(), nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, DpiScaleF(13.0f, s->effectiveDpi), L"", &pFmt))) {
            for (const auto& item : s->items) {
                if (item.isSeparator || item.label.empty()) continue;
                IDWriteTextLayout* pLayout = nullptr;
                if (SUCCEEDED(g_pDWriteFactory->CreateTextLayout(
                        item.label.c_str(), (UINT32)item.label.size(), pFmt, 1000.0f, (float)rowH, &pLayout))) {
                    DWRITE_TEXT_METRICS tm = {};
                    if (SUCCEEDED(pLayout->GetMetrics(&tm))) {
                        maxTextW = (std::max)(maxTextW, tm.widthIncludingTrailingWhitespace);
                    }
                    pLayout->Release();
                }
            }
            pFmt->Release();
        }
    }

    const int extraRight = DpiScale(38, s->effectiveDpi);
    s->shortcutColumnWidth = std::any_of(s->items.begin(), s->items.end(), [](const FluentMenuItem& item) {
        return item.shortcut != nullptr;
    }) ? DpiScale(62, s->effectiveDpi) : 0;
    s->hasIcons = std::any_of(s->items.begin(), s->items.end(), [](const FluentMenuItem& item) {
        return item.icon != FluentMenuIcon::None;
    });
    const int labelIndent = kMenuTextInset + (s->hasIcons ? kMenuIconColumn : 0);
    s->width = DpiScale(kBasePanelInset + labelIndent, s->effectiveDpi) + (int)std::ceil(maxTextW) +
               extraRight + s->shortcutColumnWidth;
    s->width = std::clamp(s->width, DpiScale(210, s->effectiveDpi), DpiScale(460, s->effectiveDpi));

    s->height = padY * 2;
    for (const auto& item : s->items) {
        s->height += item.isSeparator ? sepH : rowH;
    }
}

int HitTestFluentMenuRow(const FluentMenuSession* s, POINT pt) {
    const int padX = DpiScale(kBasePanelInset, s->effectiveDpi);
    if (pt.x < padX || pt.x >= s->width - padX || pt.y < 0 || pt.y >= s->height) return -1;

    const int rowHeight = GetMenuRowHeight(s);
    const int separatorHeight = GetMenuSeparatorHeight(s);
    int top = GetMenuPadY(s);
    for (size_t i = 0; i < s->items.size(); ++i) {
        const bool separator = s->items[i].isSeparator;
        const int bottom = top + (separator ? separatorHeight : rowHeight);
        if (pt.y >= top && pt.y < bottom) return separator ? -1 : static_cast<int>(i);
        top = bottom;
    }
    return -1;
}


void ApplyFluentMenuWindowBackdrop(HWND hWnd, const FluentMenuSession* s) {
    if (!hWnd || !s) return;

    DisableWindowDwmTransitions(hWnd);

    BOOL dark = s->isLight ? FALSE : TRUE;
    DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));

    // Per-pixel DWM composition so the menu has rounded pill-card corners synchronized with the Input Bar!
    DWORD corner = 1; // DWMWCP_DONOTROUND
    DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    COLORREF borderCol = 0xFFFFFFFE; // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(hWnd, DWMWA_BORDER_COLOR, &borderCol, sizeof(borderCol));

    MARGINS margins = { -1, -1, -1, -1 };
    DwmExtendFrameIntoClientArea(hWnd, &margins);

    HRGN hEmptyRgn = CreateRectRgn(0, 0, -1, -1);
    DWM_BLURBEHIND bb = {};
    bb.dwFlags = DWM_BB_ENABLE | DWM_BB_BLURREGION;
    bb.fEnable = TRUE;
    bb.hRgnBlur = hEmptyRgn;
    DwmEnableBlurBehindWindow(hWnd, &bb);
    if (hEmptyRgn) DeleteObject(hEmptyRgn);
}

void PaintFluentMenu(HWND hWnd, FluentMenuSession* s) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    if (!s || !g_pD2DFactory || !g_pDWriteFactory) {
        EndPaint(hWnd, &ps);
        return;
    }

    RECT rcClient = {};
    GetClientRect(hWnd, &rcClient);
    int w = rcClient.right;
    int h = rcClient.bottom;
    UINT dpi = s->effectiveDpi;
    bool isLight = s->isLight;
    bool highContrast = IsHighContrastActive();

    if (w > 0 && h > 0) {
        if (!s->hCachedMemDC || !s->hCachedBmp || !s->pCachedRT ||
            s->cachedDibW != w || s->cachedDibH != h) {
            ReleaseFluentMenuRenderCache(s);

            s->hCachedMemDC = CreateCompatibleDC(hdc);
            if (s->hCachedMemDC) {
                BITMAPINFO bmi = {};
                bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bmi.bmiHeader.biWidth = w;
                bmi.bmiHeader.biHeight = -h;
                bmi.bmiHeader.biPlanes = 1;
                bmi.bmiHeader.biBitCount = 32;
                bmi.bmiHeader.biCompression = BI_RGB;

                s->hCachedBmp = CreateDIBSection(s->hCachedMemDC, &bmi, DIB_RGB_COLORS,
                                                 (void**)&s->cachedDibPixels, nullptr, 0);
                if (s->hCachedBmp && s->cachedDibPixels) {
                    s->hOldCachedBmp = SelectObject(s->hCachedMemDC, s->hCachedBmp);
                    D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
                        D2D1_RENDER_TARGET_TYPE_DEFAULT,
                        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
                        96.0f, 96.0f);
                    if (SUCCEEDED(g_pD2DFactory->CreateDCRenderTarget(&rtProps, &s->pCachedRT)) && s->pCachedRT) {
                        s->pCachedRT->BindDC(s->hCachedMemDC, &rcClient);
                        s->cachedDibW = w;
                        s->cachedDibH = h;
                    }
                }
            }
        }

        HDC hMemDC = s->hCachedMemDC;
        ID2D1DCRenderTarget* pRT = s->pCachedRT;
        if (hMemDC && s->hCachedBmp && s->cachedDibPixels) {
            if (pRT) {
                pRT->BindDC(hMemDC, &rcClient);
                pRT->BeginDraw();
                pRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                ApplyFluentTextRenderingToRT(pRT);

                float rimInset = DpiScaleF(0.75f, dpi);
                D2D1_RECT_F rcMenuCard = D2D1::RectF(rimInset, rimInset, (float)w - rimInset, (float)h - rimInset);
                const auto& settings = s->dlgState->settings;
                const auto borderMode = ResolveWindowBorderMode(WindowBorderMode::Default, highContrast);
                const bool glassEdgeHighlight = borderMode == WindowBorderMode::Default;
                const float menuRadiusPx = settings.customCornerRadius >= 0
                    ? DpiScaleF(static_cast<float>(settings.customCornerRadius), dpi) : -1.0f;
                const float menuCornerR = ClampCornerRadius(
                    menuRadiusPx >= 0.0f ? menuRadiusPx : DpiScaleF(20.0f, dpi),
                    rcMenuCard.right - rcMenuCard.left, rcMenuCard.bottom - rcMenuCard.top);

                // Clear outer window corners to 100% transparent
                pRT->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));

                // 1. Synchronized Pill-Card Backdrop (Liquid Glass / Frosted Windows Blur / Solid)
                if (highContrast) {
                    COLORREF winBg = GetSysColor(COLOR_WINDOW);
                    ID2D1SolidColorBrush* pHcBr = nullptr;
                    if (SUCCEEDED(pRT->CreateSolidColorBrush(
                            D2D1::ColorF(GetRValue(winBg) / 255.0f, GetGValue(winBg) / 255.0f, GetBValue(winBg) / 255.0f, 1.0f), &pHcBr))) {
                        pRT->FillRoundedRectangle(D2D1::RoundedRect(rcMenuCard, menuCornerR, menuCornerR), pHcBr);
                        pHcBr->Release();
                    }
                } else if (s->surface == SurfaceTheme::Solid) {
                    ID2D1SolidColorBrush* pSolBr = nullptr;
                    if (SUCCEEDED(pRT->CreateSolidColorBrush(
                            isLight ? D2D1::ColorF(0.96f, 0.96f, 0.98f, 1.0f)
                                    : D2D1::ColorF(0.11f, 0.12f, 0.16f, 1.0f), &pSolBr))) {
                        pRT->FillRoundedRectangle(D2D1::RoundedRect(rcMenuCard, menuCornerR, menuCornerR), pSolBr);
                        pSolBr->Release();
                    }
                } else if (s->surface == SurfaceTheme::Glass) {
                    int glassPct = (s->dlgState)
                        ? MapBackgroundAlphaToGlassPct(BackgroundOpacityToAlpha(s->dlgState->settings.backgroundOpacityPercent))
                        : -20;
                    DrawOpticalLiquidGlassBackdrop(pRT, hWnd, w, h, 0, 0, dpi, glassPct, isLight, true,
                                                   -999999, -999999, false, 0, 0, menuRadiusPx, glassEdgeHighlight);
                } else {
                    // Windows Blur: translucent vibrant Acrylic blur matching Windows 11 right-click menu (Image 2)
                    int blurOp = (s->dlgState)
                        ? BackgroundOpacityToAlpha(s->dlgState->settings.backgroundOpacityPercent)
                        : 215;
                    DrawOpticalLiquidGlassBackdrop(pRT, hWnd, w, h, 0, 0, dpi, -(1000 + blurOp), isLight, true,
                                                   -999999, -999999, false, 0, 0, menuRadiusPx, glassEdgeHighlight);
                }

                // 2. Brushes & Text Format
                D2D1_COLOR_F colText   = isLight ? D2D1::ColorF(0.08f, 0.09f, 0.12f, 1.0f) : D2D1::ColorF(0.96f, 0.97f, 0.99f, 1.0f);
                D2D1_COLOR_F colIcon   = isLight ? D2D1::ColorF(0.16f, 0.20f, 0.28f, 0.90f) : D2D1::ColorF(0.84f, 0.90f, 0.98f, 0.92f);
                D2D1_COLOR_F colSub    = isLight ? D2D1::ColorF(0.22f, 0.25f, 0.32f, 0.72f) : D2D1::ColorF(0.82f, 0.86f, 0.94f, 0.72f);

                ID2D1SolidColorBrush* pBrText = nullptr;
                ID2D1SolidColorBrush* pBrIcon = nullptr;
                ID2D1SolidColorBrush* pBrSub = nullptr;
                pRT->CreateSolidColorBrush(colText, &pBrText);
                pRT->CreateSolidColorBrush(colIcon, &pBrIcon);
                pRT->CreateSolidColorBrush(colSub, &pBrSub);

                ID2D1StrokeStyle* pRoundStroke = nullptr;
                D2D1_STROKE_STYLE_PROPERTIES strokeProps = D2D1::StrokeStyleProperties(
                    D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND);
                g_pD2DFactory->CreateStrokeStyle(strokeProps, nullptr, 0, &pRoundStroke);
                const auto iconFormat = CreateUiIconFormat(DpiScaleF(kMenuIconSize, dpi));

                IDWriteTextFormat* pFmtItem = nullptr;
                g_pDWriteFactory->CreateTextFormat(
                    GetPreferredFluentFontFamily(), nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                    DWRITE_FONT_STRETCH_NORMAL, DpiScaleF(13.0f, dpi), L"", &pFmtItem);
                if (pFmtItem) {
                    pFmtItem->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                    pFmtItem->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                }

                int padY = GetMenuPadY(s);
                int rowH = GetMenuRowHeight(s);
                int sepH = GetMenuSeparatorHeight(s);
                float curY = (float)padY;
                float padX = DpiScale(kBasePanelInset, dpi);
                float rowInset = DpiScale(kBaseRowHighlightInset, dpi);
                const float textInset = DpiScaleF(kMenuTextInset, dpi);
                const float contentLeft = padX + textInset;
                const float iconCx = contentLeft + DpiScaleF(kMenuIconSize, dpi) * 0.5f;
                const float labelLeft = contentLeft + (s->hasIcons ? DpiScaleF(kMenuIconColumn, dpi) : 0.0f);

                for (int i = 0; i < static_cast<int>(s->items.size()); ++i) {
                    const auto& item = s->items[i];
                    if (item.isSeparator) {
                        ID2D1SolidColorBrush* pDivBr = nullptr;
                        D2D1_COLOR_F divCol = isLight ? D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.09f)
                                                      : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f);
                        if (SUCCEEDED(pRT->CreateSolidColorBrush(divCol, &pDivBr))) {
                            float lineY = curY + sepH * 0.5f;
                            pRT->DrawLine(D2D1::Point2F(padX, lineY),
                                          D2D1::Point2F((float)w - padX, lineY),
                                          pDivBr, DpiScaleF(1.0f, dpi));
                            pDivBr->Release();
                        }
                        curY += sepH;
                        continue;
                    }

                    bool isHovered = i == s->hoveredIdx;
                    bool isPressed = i == s->pressedIdx;

                    if (isHovered || isPressed) {
                        D2D1_RECT_F rcPill = D2D1::RectF(
                            padX, curY + rowInset,
                            (float)w - padX, curY + rowH - rowInset);
                        const float innerPx = settings.innerCornerRadius >= 0
                            ? DpiScaleF(static_cast<float>(settings.innerCornerRadius), dpi)
                            : (rcPill.bottom - rcPill.top) * 0.5f;
                        const float pillRadius = ClampCornerRadius(
                            innerPx, rcPill.right - rcPill.left, rcPill.bottom - rcPill.top);
                        if (s->surface == SurfaceTheme::Glass && !highContrast) {
                            D2D1_COLOR_F rowTint = isLight
                                ? D2D1::ColorF(1.0f, 1.0f, 1.0f, isPressed ? 0.28f : 0.16f)
                                : D2D1::ColorF(1.0f, 1.0f, 1.0f, isPressed ? 0.18f : 0.10f);
                            DrawD2DGlassButton(pRT, rcPill, pillRadius, dpi, rowTint, isHovered, isPressed, isLight);
                        } else {
                            ID2D1SolidColorBrush* pHlBr = nullptr;
                            D2D1_COLOR_F hlCol = isLight
                                ? D2D1::ColorF(0.0f, 0.0f, 0.0f, isPressed ? 0.11f : 0.065f)
                                : D2D1::ColorF(1.0f, 1.0f, 1.0f, isPressed ? 0.15f : 0.095f);
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(hlCol, &pHlBr))) {
                                pRT->FillRoundedRectangle(D2D1::RoundedRect(rcPill, pillRadius, pillRadius), pHlBr);
                                pHlBr->Release();
                            }
                            ID2D1SolidColorBrush* pHlBorder = nullptr;
                            D2D1_COLOR_F hlBCol = isLight
                                ? D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.06f)
                                : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.08f);
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(hlBCol, &pHlBorder))) {
                                pRT->DrawRoundedRectangle(D2D1::RoundedRect(rcPill, pillRadius, pillRadius),
                                                          pHlBorder, DpiScaleF(0.8f, dpi));
                                pHlBorder->Release();
                            }
                        }
                    }

                    const float right = static_cast<float>(w) - padX;
                    const float shortcutWidth = static_cast<float>(s->shortcutColumnWidth);
                    float iconCy = curY + rowH * 0.5f;

                    if (item.icon != FluentMenuIcon::None && pBrIcon) {
                        DrawRunUiIcon(pRT, pBrIcon, pRoundStroke,
                                      item.icon, iconCx, iconCy, dpi, iconFormat.get());
                    }

                    if (pFmtItem && pBrText && !item.label.empty()) {
                        const float hintRight = right - textInset;
                        const float labelRight = hintRight - (item.shortcut ? shortcutWidth + DpiScaleF(8.0f, dpi) : 0);
                        const auto textRect = D2D1::RectF(labelLeft, curY, labelRight, curY + rowH);
                        const auto hintRect = D2D1::RectF(hintRight - shortcutWidth, curY, hintRight, curY + rowH);
                        DrawMenuItemText(pRT, item.label, item.shortcut, pFmtItem,
                                         textRect, hintRect, pBrText, pBrSub);
                    }

                    curY += rowH;
                }

                if (borderMode != WindowBorderMode::Off) {
                    if (borderMode == WindowBorderMode::Default) {
                        DrawD2DGlassRim(pRT, rcMenuCard, menuCornerR, dpi, isLight, 1.35f);
                    } else {
                        const auto outline = GetWindowsBorderColor(highContrast, s->wasForeground, isLight, /*isFlyout=*/true);
                        ID2D1SolidColorBrush* brush = nullptr;
                        if (SUCCEEDED(pRT->CreateSolidColorBrush(outline, &brush))) {
                            pRT->DrawRoundedRectangle(D2D1::RoundedRect(rcMenuCard, menuCornerR, menuCornerR),
                                                      brush, DpiScaleF(1.0f, dpi));
                            brush->Release();
                        }
                    }
                }

                pRT->EndDraw();

                if (pFmtItem)     pFmtItem->Release();
                if (pRoundStroke) pRoundStroke->Release();
                if (pBrSub)       pBrSub->Release();
                if (pBrIcon)      pBrIcon->Release();
                if (pBrText)      pBrText->Release();
            }

            BitBlt(hdc, 0, 0, w, h, hMemDC, 0, 0, SRCCOPY);
        }
    }

    EndPaint(hWnd, &ps);
}

LRESULT CALLBACK FluentMenuWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* session = reinterpret_cast<FluentMenuSession*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));

    switch (uMsg) {
        case WM_NCCREATE: {
            const auto* create = reinterpret_cast<const CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
            return TRUE;
        }

        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
            PaintFluentMenu(hWnd, session);
            return 0;

        case WM_MOUSEMOVE: {
            if (!session) return 0;
            const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int row = HitTestFluentMenuRow(session, point);
            if (!session->trackingMouse) {
                TRACKMOUSEEVENT track = {sizeof(track), TME_LEAVE, hWnd, 0};
                TrackMouseEvent(&track);
                session->trackingMouse = true;
            }
            if (row != session->hoveredIdx) {
                session->hoveredIdx = row;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            if (!session) return 0;
            session->trackingMouse = false;
            if (GetCapture() != hWnd) session->pressedIdx = -1;
            session->hoveredIdx = -1;
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;

        case WM_TIMER: {
            if (wParam != kTimerMenuWatchdog || !session) break;
            HWND owner = session->dlgState->hDlg;
            if (!owner || !IsWindow(owner) || !IsWindowVisible(owner) || IsIconic(owner) ||
                session->dlgState->pendingUninit || g_unloading.load()) {
                session->running = false;
                return 0;
            }

            const HWND foreground = GetForegroundWindow();
            if (foreground == owner || foreground == hWnd) {
                session->wasForeground = true;
            } else if (session->wasForeground && foreground) {
                session->running = false;
                return 0;
            }

            const bool mouseDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0 ||
                                   (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0 ||
                                   (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
            if (!mouseDown) {
                session->mouseReleasedSinceOpen = true;
            } else if (session->mouseReleasedSinceOpen && session->pressedIdx == -1 && GetCapture() != hWnd) {
                POINT cursor{};
                GetCursorPos(&cursor);
                RECT bounds{};
                GetWindowRect(hWnd, &bounds);
                if (!PtInRect(&bounds, cursor)) session->running = false;
            }
            return 0;
        }

        case WM_MOUSEWHEEL:
            return 0;

        case WM_LBUTTONDOWN: {
            if (!session) return 0;
            const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int row = HitTestFluentMenuRow(session, point);
            if (row >= 0) {
                session->pressedIdx = row;
                session->hoveredIdx = row;
                SetCapture(hWnd);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            if (!session) return 0;
            const POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
            const int row = HitTestFluentMenuRow(session, point);
            session->pressedIdx = -1;
            if (GetCapture() == hWnd) ReleaseCapture();
            InvalidateRect(hWnd, nullptr, FALSE);
            if (row >= 0 && session->items[row].id != 0) {
                session->selectedCmd = session->items[row].id;
                session->running = false;
                PostMessageW(hWnd, WM_NULL, 0, 0);
            }
            return 0;
        }

        case WM_KEYDOWN:
            if (session && wParam == VK_ESCAPE) {
                session->running = false;
                return 0;
            }
            break;

        case WM_ACTIVATEAPP:
            if (wParam == FALSE && session) {
                session->running = false;
                PostMessageW(hWnd, WM_NULL, 0, 0);
            }
            return 0;

        case WM_CLOSE:
            if (session) {
                session->running = false;
                PostMessageW(hWnd, WM_NULL, 0, 0);
            }
            return 0;
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

namespace WindowsMenu = winrt::Windows::UI::Xaml;

WindowsMenu::Controls::IconElement MakeWindowsMenuIcon(FluentMenuIcon icon) {
    if (icon == FluentMenuIcon::None) return nullptr;
    WindowsMenu::Controls::FontIcon result;
    result.FontFamily(WindowsMenu::Media::FontFamily(GetWindowsIconFontFamily()));
    result.FontSize(kMenuIconSize);
    result.Glyph(SystemMenuGlyph(icon));
    return result;
}

struct WindowsFluentMenuRequest {
    HWND owner;
    bool isLight;
    const std::vector<FluentMenuItem>& items;
    POINT anchorPoint;
    HANDLE done;
    std::atomic<bool> cancelled{false};
    std::optional<UINT> result;
};

constexpr UINT kShowWindowsFluentMenu = WM_APP + 1;
constexpr int kWindowsMenuAnchorSize = 4;
static HANDLE g_windowsFluentMenuThread = nullptr;
static DWORD g_windowsFluentMenuThreadId = 0;
static std::mutex g_windowsFluentMenuThreadMutex;
static std::atomic<bool> g_windowsFluentMenuActive{false};

struct WindowsFluentMenuHost {
    HWND window = nullptr;
    HWND island = nullptr;
    WindowsMenu::Hosting::DesktopWindowXamlSource source{nullptr};
    winrt::com_ptr<IDesktopWindowXamlSourceNative2> interop;

    ~WindowsFluentMenuHost() {
        interop = nullptr;
        if (source) {
            try { source.Close(); } catch (...) {}
            source = nullptr;
        }
        if (window) DestroyWindow(window);
    }

    void Initialize() {
        window = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, L"STATIC", L"",
            WS_POPUP | WS_CLIPCHILDREN, 0, 0, kWindowsMenuAnchorSize, kWindowsMenuAnchorSize,
            nullptr, nullptr, nullptr, nullptr);
        if (!window) winrt::throw_last_error();
        source = WindowsMenu::Hosting::DesktopWindowXamlSource();
        interop = source.as<IDesktopWindowXamlSourceNative2>();
        winrt::check_hresult(interop->AttachToWindow(window));
        winrt::check_hresult(interop->get_WindowHandle(&island));
        if (!island) winrt::throw_hresult(E_FAIL);
    }

    // A disengaged result requests the existing menu. A native dismissal is 0.
    std::optional<UINT> Show(const WindowsFluentMenuRequest& request) {
        if (request.cancelled || !IsWindowVisible(request.owner)) return 0;
        if (!SetTimer(window, 1, 50, nullptr)) return std::nullopt;
        struct HideHost {
            HWND window;
            WindowsMenu::Hosting::DesktopWindowXamlSource& source;
            ~HideHost() {
                KillTimer(window, 1);
                ShowWindow(window, SW_HIDE);
                try { source.Content(nullptr); } catch (...) {}
            }
        } hideHost{window, source};
        const auto theme = request.isLight ? WindowsMenu::ElementTheme::Light : WindowsMenu::ElementTheme::Dark;
        WindowsMenu::Controls::Grid anchor;
        anchor.RequestedTheme(theme);
        WindowsMenu::Controls::MenuFlyout menu;
        WindowsMenu::Style presenter(winrt::xaml_typename<WindowsMenu::Controls::MenuFlyoutPresenter>());
        presenter.Setters().Append(WindowsMenu::Setter(
            WindowsMenu::FrameworkElement::RequestedThemeProperty(), winrt::box_value(theme)));
        menu.MenuFlyoutPresenterStyle(presenter);

        UINT command = 0;
        bool closed = false;
        std::vector<WindowsMenu::Controls::MenuFlyoutItem::Click_revoker> clicks;
        for (const auto& item : request.items) {
            if (item.isSeparator) {
                WindowsMenu::Controls::MenuFlyoutSeparator separator;
                separator.Height(kMenuGroupHeight);
                separator.Padding(WindowsMenu::Thickness{0, 1, 0, 1});
                menu.Items().Append(separator);
                continue;
            }
            WindowsMenu::Controls::MenuFlyoutItem leaf;
            leaf.Text(item.label);
            leaf.MinHeight(kWindowsMenuRowHeight);
            leaf.Margin(WindowsMenu::Thickness{});
            leaf.Padding(WindowsMenu::Thickness{12, 4, 12, 4});
            if (item.shortcut) leaf.KeyboardAcceleratorTextOverride(item.shortcut);
            if (const auto icon = MakeWindowsMenuIcon(item.icon)) {
                leaf.Icon(icon);
            }
            clicks.push_back(leaf.Click(winrt::auto_revoke, [&, id = item.id](auto&&, auto&&) {
                command = id;
            }));
            menu.Items().Append(leaf);
        }
        bool opened = false;
        auto openedEvent = menu.Opened(winrt::auto_revoke, [&](auto&&, auto&&) { opened = true; });
        auto closedEvent = menu.Closed(winrt::auto_revoke, [&](auto&&, auto&&) { closed = true; });
        bool showFailed = false;
        // ShowAt needs the XamlRoot of a loaded element in a XAML Island.
        auto anchorLoaded = anchor.Loaded(winrt::auto_revoke, [&](auto&&, auto&&) {
            try {
                menu.XamlRoot(anchor.XamlRoot());
                menu.ShowAt(anchor, winrt::Windows::Foundation::Point{0, 0});
            } catch (const winrt::hresult_error& error) {
                Wh_Log(L"Windows Fluent menu unavailable (0x%08X)",
                       static_cast<unsigned>(error.code().value));
                showFailed = true;
            }
        });
        source.Content(anchor);
        SetWindowPos(window, HWND_TOPMOST, request.anchorPoint.x, request.anchorPoint.y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
        ShowWindow(window, SW_SHOW);
        SetForegroundWindow(window);
        SetWindowPos(island, nullptr, 0, 0, kWindowsMenuAnchorSize, kWindowsMenuAnchorSize, SWP_NOZORDER | SWP_SHOWWINDOW);
        anchor.UpdateLayout();
        const auto openingDeadline = GetTickCount64() + 1500;
        MSG msg{};
        while (!closed && !showFailed && !request.cancelled && !g_unloading.load() &&
               IsWindowVisible(request.owner) && !IsIconic(request.owner)) {
            if (!opened && GetTickCount64() >= openingDeadline) break;
            const BOOL result = GetMessageW(&msg, nullptr, 0, 0);
            if (result <= 0) {
                if (result == 0) PostQuitMessage(static_cast<int>(msg.wParam));
                break;
            }
            if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
                closed = true;
                break;
            }
            BOOL handled = FALSE;
            if (SUCCEEDED(interop->PreTranslateMessage(&msg, &handled)) && handled) continue;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        menu.Hide();
        if (opened || closed || request.cancelled || g_unloading.load() || !IsWindowVisible(request.owner)) {
            return command;
        }
        Wh_Log(L"Windows Fluent menu did not open");
        return std::nullopt;
    }
};

DWORD WINAPI WindowsFluentMenuThreadProc(void* readyEvent) {
    MSG msg{};
    PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE);
    SetEvent(static_cast<HANDLE>(readyEvent));
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(RoInitialize(RO_INIT_SINGLETHREADED))) return 0;
    // Keep one XAML manager and island for the lifetime of their STA.
    WindowsMenu::Hosting::WindowsXamlManager manager{nullptr};
    try {
        manager = WindowsMenu::Hosting::WindowsXamlManager::InitializeForCurrentThread();
        WindowsFluentMenuHost host;
        host.Initialize();
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            if (msg.hwnd == nullptr && msg.message == kShowWindowsFluentMenu) {
                auto& request = *reinterpret_cast<WindowsFluentMenuRequest*>(msg.lParam);
                try {
                    request.result = host.Show(request);
                } catch (const winrt::hresult_error& error) {
                    Wh_Log(L"Windows Fluent menu unavailable (0x%08X)", static_cast<unsigned>(error.code().value));
                }
                SetEvent(request.done);
                continue;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    } catch (const winrt::hresult_error& error) {
        Wh_Log(L"Windows Fluent menu host unavailable (0x%08X)", static_cast<unsigned>(error.code().value));
    }
    if (manager) {
        try { manager.Close(); } catch (...) {}
        manager = nullptr;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    RoUninitialize();
    return 0;
}

std::optional<UINT> RunWindowsFluentMenu(HWND owner, bool isLight,
                                        const std::vector<FluentMenuItem>& items,
                                        POINT anchorPoint) {
    if (g_windowsFluentMenuActive.exchange(true)) return 0;
    struct ActiveMenu {
        ~ActiveMenu() { g_windowsFluentMenuActive = false; }
    } activeMenu;
    winrt::handle done(CreateEventW(nullptr, FALSE, FALSE, nullptr));
    if (!done) return std::nullopt;
    WindowsFluentMenuRequest request{owner, isLight, items, anchorPoint, done.get()};
    winrt::handle thread;
    {
        std::lock_guard<std::mutex> lock(g_windowsFluentMenuThreadMutex);
        if (g_unloading.load()) return 0;
        if (!g_windowsFluentMenuThread) {
            winrt::handle ready(CreateEventW(nullptr, FALSE, FALSE, nullptr));
            if (!ready) return std::nullopt;
            g_windowsFluentMenuThread = CreateThread(nullptr, 0, WindowsFluentMenuThreadProc,
                                                     ready.get(), 0, &g_windowsFluentMenuThreadId);
            if (!g_windowsFluentMenuThread) return std::nullopt;
            HANDLE startEvents[] = {ready.get(), g_windowsFluentMenuThread};
            if (WaitForMultipleObjects(ARRAYSIZE(startEvents), startEvents, FALSE, INFINITE) != WAIT_OBJECT_0) {
                return std::nullopt;
            }
        }
        HANDLE threadCopy = nullptr;
        if (!DuplicateHandle(GetCurrentProcess(), g_windowsFluentMenuThread, GetCurrentProcess(),
                             &threadCopy, SYNCHRONIZE, FALSE, 0)) return std::nullopt;
        thread.attach(threadCopy);
        if (!PostThreadMessageW(g_windowsFluentMenuThreadId, kShowWindowsFluentMenu, 0,
                                reinterpret_cast<LPARAM>(&request))) return std::nullopt;
    }
    HANDLE waitEvents[] = {done.get(), thread.get()};
    bool quit = false;
    int exitCode = 0;
    for (;;) {
        const DWORD wait = MsgWaitForMultipleObjectsEx(ARRAYSIZE(waitEvents), waitEvents, INFINITE,
                                                       QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait == WAIT_OBJECT_0) break;
        if (wait == WAIT_OBJECT_0 + 1) break;
        if (wait != WAIT_OBJECT_0 + ARRAYSIZE(waitEvents)) {
            request.cancelled = true;
            WaitForMultipleObjects(ARRAYSIZE(waitEvents), waitEvents, FALSE, INFINITE);
            break;
        }
        MSG msg{};
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                quit = true;
                exitCode = static_cast<int>(msg.wParam);
                request.cancelled = true;
                continue;
            }
            if (msg.hwnd == owner) {
                if (msg.message == WM_RBUTTONDOWN || msg.message == WM_RBUTTONUP) continue;
                if (msg.message == WM_CLOSE ||
                    (g_msgUninit && msg.message == g_msgUninit) ||
                    (g_msgToggle && msg.message == g_msgToggle && msg.wParam != kActionReloadSettings)) {
                    request.cancelled = true;
                }
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (quit) PostQuitMessage(exitCode);
    return request.cancelled ? std::optional<UINT>(0) : request.result;
}

void StopWindowsFluentMenuThread() {
    std::lock_guard<std::mutex> lock(g_windowsFluentMenuThreadMutex);
    if (!g_windowsFluentMenuThread) return;
    PostThreadMessageW(g_windowsFluentMenuThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_windowsFluentMenuThread, INFINITE);
    CloseHandle(g_windowsFluentMenuThread);
    g_windowsFluentMenuThread = nullptr;
    g_windowsFluentMenuThreadId = 0;
}

UINT RunFluentPopupMenu(RunDialogState* state, std::vector<FluentMenuItem>&& menuItems, POINT ptAnchorRightBottom) {
    if (!state || !state->hDlg || !g_fluentMenuClassRegistered) return 0;

    FluentMenuSession session;
    session.dlgState = state;
    session.effectiveDpi = MulDiv(state->dpi, GetDlgScale(state), 100);
    session.surface = state->effectiveSurface;
    session.isLight = state->isLightMode;
    session.mouseReleasedSinceOpen =
        (GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0 &&
        (GetAsyncKeyState(VK_RBUTTON) & 0x8000) == 0 &&
        (GetAsyncKeyState(VK_MBUTTON) & 0x8000) == 0;
    session.wasForeground = (GetForegroundWindow() == state->hDlg);

    session.items = std::move(menuItems);
    ComputeFluentMenuMetrics(&session);

    HMONITOR hMon = MonitorFromWindow(state->hDlg, MONITOR_DEFAULTTONEAREST);
    RECT rcWork = {};
    GetEffectiveMonitorWorkArea(hMon, session.effectiveDpi, &rcWork, nullptr);

    int mainX = ptAnchorRightBottom.x - session.width;
    int mainY = (state && state->anchoredTop)
        ? (ptAnchorRightBottom.y + DpiScale(6, session.effectiveDpi))
        : (ptAnchorRightBottom.y - session.height - DpiScale(6, session.effectiveDpi));
    int margin = DpiScale(8, session.effectiveDpi);
    mainX = std::clamp(mainX, (int)rcWork.left + margin, (int)rcWork.right - session.width - margin);
    mainY = std::clamp(mainY, (int)rcWork.top + margin, (int)rcWork.bottom - session.height - margin);

    HWND hMainWnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        kFluentMenuClassName, L"",
        WS_POPUP,
        mainX, mainY, session.width, session.height,
        state->hDlg, nullptr, GetModInstanceHandle(), &session);

    if (!hMainWnd) return 0;
    g_hActiveGearMenu.store(hMainWnd);

    ApplyFluentMenuWindowBackdrop(hMainWnd, &session);

    ShowWindow(hMainWnd, SW_SHOWNOACTIVATE);
    InvalidateRect(hMainWnd, nullptr, TRUE);
    if (state->hDlg && IsWindow(state->hDlg)) {
        if (GetForegroundWindow() != state->hDlg) {
            SetForegroundWindow(state->hDlg);
        }
        if (state->hModernEdit && IsWindow(state->hModernEdit)) {
            SetFocus(state->hModernEdit);
        }
    }
    SetTimer(hMainWnd, kTimerMenuWatchdog, 30, nullptr);

    MSG msg = {};
    while (session.running && !g_unloading.load() && !state->pendingUninit &&
           IsWindow(state->hDlg) && IsWindowVisible(state->hDlg) && !IsIconic(state->hDlg) &&
           GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if ((msg.message == g_msgUninit && g_msgUninit != 0) ||
            (msg.message == g_msgToggle && g_msgToggle != 0 && msg.wParam != kActionReloadSettings)) {
            session.running = false;
            if (IsWindow(hMainWnd)) ShowWindow(hMainWnd, SW_HIDE);
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            break;
        }

        // Close menu when clicking outside the menu
        if (msg.message == WM_LBUTTONDOWN || msg.message == WM_RBUTTONDOWN ||
            msg.message == WM_MBUTTONDOWN || msg.message == WM_NCLBUTTONDOWN ||
            msg.message == WM_NCRBUTTONDOWN) {
            POINT ptClick = msg.pt;
            RECT menuBounds{};
            GetWindowRect(hMainWnd, &menuBounds);
            if (!PtInRect(&menuBounds, ptClick)) {
                session.running = false;
                if (IsWindow(hMainWnd)) ShowWindow(hMainWnd, SW_HIDE);
                // Swallow click if it was on the Gear button itself so it toggles closed instead of re-opening
                ActionButtonsLayout layout = GetActionButtonsLayout(state);
                POINT ptClient = ptClick;
                ScreenToClient(state->hDlg, &ptClient);
                if (!PtInRect(&layout.rcGear, ptClient)) {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
                break;
            }
        }

        if (msg.message == WM_KEYDOWN || msg.message == WM_SYSKEYDOWN) {
            if (msg.wParam == VK_ESCAPE) {
                session.running = false;
                break;
            }
            if (msg.wParam == VK_DOWN || msg.wParam == VK_UP) {
                const int count = static_cast<int>(session.items.size());
                const int step = msg.wParam == VK_DOWN ? 1 : -1;
                int row = session.hoveredIdx;
                for (int i = 0; i < count; ++i) {
                    row = (row + step + count) % count;
                    if (!session.items[row].isSeparator) {
                        session.hoveredIdx = row;
                        break;
                    }
                }
                InvalidateRect(hMainWnd, nullptr, FALSE);
                continue;
            }
            if (msg.wParam == VK_LEFT || msg.wParam == VK_RIGHT) continue;
            if (msg.wParam == VK_RETURN) {
                if (session.hoveredIdx >= 0 && session.items[session.hoveredIdx].id != 0) {
                    session.selectedCmd = session.items[session.hoveredIdx].id;
                    session.running = false;
                    break;
                }
                continue;
            }
        }

        if (msg.message == WM_ACTIVATEAPP && msg.wParam == FALSE) {
            session.running = false;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
            break;
        }

        TranslateMessage(&msg);
        DispatchMessageW(&msg);

        if (!IsWindow(state->hDlg) || !IsWindowVisible(state->hDlg) || IsIconic(state->hDlg) || state->pendingUninit) {
            session.running = false;
            break;
        }
    }

    g_hActiveGearMenu.store(nullptr);
    if (IsWindow(hMainWnd)) KillTimer(hMainWnd, kTimerMenuWatchdog);
    ReleaseFluentMenuRenderCache(&session);
    if (IsWindow(hMainWnd)) DestroyWindow(hMainWnd);

    return session.selectedCmd;
}

// =================================================================================================
// NATIVE WINDOWS 11 SETTINGS WINDOW (Authentic WinUI 3 Settings Card Aesthetic + windhawk.exe IPC)
// =================================================================================================
struct LayoutLocalizedStrings {
    const wchar_t* title;
    const wchar_t* description;
    const wchar_t* options[3];
};

struct ActionButtonStrings {
    const wchar_t* groupTitle;
    const wchar_t* groupDescription;
    const wchar_t* hideLabels[kRunActionCount];
    const wchar_t* labels[kRunActionCount];
    const wchar_t* shortcuts[kRunActionCount];
};

struct WindowBorderStrings {
    const wchar_t* groupTitle;
    const wchar_t* modeTitle;
    const wchar_t* description;
    const wchar_t* labels[kWindowBorderModeValues.size()];
};

WindowBorderStrings GetWindowBorderStrings(const std::wstring& rawLang) {
    const auto code = ResolveEffectiveLanguageCode(rawLang);
    if (code == L"pt") return { L"Bordas", L"Bordas da janela", L"Cor do contorno externo dos painéis principais", { L"Padrão", L"Definidas pelo Windows", L"Desativadas" } };
    return { L"Borders", L"Window Borders", L"Color of the outer outlines of the main panels", { L"Default", L"Windows-defined", L"Off" } };
}

struct TaskbarIconStrings {
    const wchar_t* title;
    const wchar_t* description;
    std::array<const wchar_t*, kTaskbarIconModeValues.size()> options;
};

TaskbarIconStrings GetTaskbarIconStrings(const std::wstring& language) {
    const auto code = ResolveEffectiveLanguageCode(language);
    if (code == L"pt") return { L"Ícone da barra de tarefas", L"Ação ao clicar no ícone da barra de tarefas", { L"Minimizar ou restaurar", L"Fechar", L"Ocultar o ícone" } };
    return { L"Taskbar Icon", L"Action when the taskbar icon is clicked", { L"Minimize / Restore", L"Close", L"Hide icon" } };
}

struct CornerRadiusStrings {
    const wchar_t* outerTitle;
    const wchar_t* innerTitle;
    const wchar_t* innerHint;
};

CornerRadiusStrings GetCornerRadiusStrings(const std::wstring& rawLang) {
    const auto code = ResolveEffectiveLanguageCode(rawLang);
    if (code == L"pt") return { L"Raio dos cantos externos", L"Raio dos cantos internos", L"Cantos das linhas realçadas no histórico, nas sugestões e no menu de contexto. De -1 a 28 px" };
    return { L"Outer Corner Radius", L"Inner Corner Radius", L"Corners of highlighted rows in history, suggestions, and the context menu. From -1 to 28 px" };
}

constexpr int kHideActionRowBase = 2420;
constexpr UINT kHiddenActionMenuBase = 810;
constexpr std::array<FluentMenuIcon, kRunActionCount> kActionMenuIcons{
    FluentMenuIcon::FolderPick, FluentMenuIcon::RunArrow, FluentMenuIcon::Close, FluentMenuIcon::Settings
};

ActionButtonStrings GetActionButtonStrings(const std::wstring& rawLang) {
    const auto code = ResolveEffectiveLanguageCode(rawLang);
    if (code == L"pt") return {
        L"Botões de ação", L"As ações ocultas continuam disponíveis no menu de contexto", { L"Ocultar o botão Procurar", L"Ocultar o botão Executar", L"Ocultar o botão Fechar", L"Ocultar o botão Configurações" }, { L"Procurar", L"Executar", L"Fechar", L"Configurações" },
        { L"Ctrl + O", L"Enter", L"Esc", L"Ctrl + ," }
    };
    return {
        L"Action Buttons", L"Hidden actions are available in the right-click menu", { L"Hide the Browse button", L"Hide the Run button", L"Hide the Close button", L"Hide the Settings button" }, { L"Browse", L"Run", L"Close", L"Settings" },
        { L"Ctrl + O", L"Enter", L"Esc", L"Ctrl + ," }
    };
}

static LayoutLocalizedStrings GetLayoutLocalizedStrings(const std::wstring& rawLang) {
    const auto code = ResolveEffectiveLanguageCode(rawLang);
    if (code == L"pt") return { L"Layout da janela", L"Disposição do campo de entrada, das listas e dos botões com as configurações de personalização", { L"Clássico", L"Cápsula compacta", L"Fluent" } };
    return { L"Window Layout", L"Arrangement of the input field, lists, and buttons with personalization applied", { L"Classic", L"Compact Mini-Pill", L"Fluent" } };
}

struct RunDisplaySettingStrings {
    const wchar_t* widthTitle;
    const wchar_t* widthDescription;
    const wchar_t* widthOptions0;
    const wchar_t* widthOptions1;
    const wchar_t* widthOptions2;
    const wchar_t* behavior;
    const wchar_t* adminTitle;
    const wchar_t* adminDefault;
    const wchar_t* adminDefaultDescription;
    const wchar_t* indicatorTitle;
    const wchar_t* indicatorDescription;
    const wchar_t* panel;
    const wchar_t* field;
    const wchar_t* ctrlEnterTitle;
    const wchar_t* ctrlEnterDescription;
};

RunDisplaySettingStrings GetRunDisplaySettingStrings(const std::wstring& language) {
    const auto code = ResolveEffectiveLanguageCode(language);
    if (code == L"pt") return {
        L"Largura da janela", L"A largura padrão segue o layout da janela", L"Padrão", L"Estreita",
        L"Larga", L"Comportamento", L"Executar como administrador", L"Executar como administrador por padrão",
        L"Executa como administrador. Ctrl + Shift + Enter alterna os privilégios do comando atual", L"Posição do indicador", L"Local do indicador de execução como administrador", L"Painel separado",
        L"No campo de entrada", L"Alternar privilégios com Ctrl + Enter", L"Atalho adicional para alternar os privilégios do comando atual"
    };
    return {
        L"Window Width", L"The default width follows the window layout", L"Default", L"Narrow",
        L"Wide", L"Behavior", L"Run as administrator", L"Elevate by Default",
        L"Run as administrator. Ctrl + Shift + Enter switches privileges for the current command", L"Indicator Placement", L"Where the administrator launch status appears", L"Separate panel",
        L"Inline indicator", L"Switch Privileges with Ctrl + Enter", L"Additional shortcut to switch privileges for the current command"
    };
}

constexpr std::array kInterfaceScaleChoices{85, 90, 100, 110, 120};

struct SettingsOptionDetails {
    const wchar_t* language;
    std::array<const wchar_t*, std::size(kThemePresets) - 1> themes;
    std::array<const wchar_t*, kInterfaceScaleChoices.size()> scales;
};

const SettingsOptionDetails& GetSettingsOptionDetails(const std::wstring& language) {
    static constexpr SettingsOptionDetails details[] = {
        {L"en",
         {L"Recommended Default", L"Refractive Glass", L"Soft Native Mica", L"Opaque Win11 Pill", L"Subtle Corners & Border", L"Deep Black",
          L"Arctic Slate & Ice", L"Warm Dark & Lavender", L"Deep Plum & Violet", L"Twilight & Rose Gold", L"Deep Forest & Mint", L"Soft Light Ivory"},
         {L"Compact", L"Slightly Smaller", L"Default (Standard)", L"Medium Large", L"Large"}},
        {L"pt",
         {L"Padrão recomendado", L"Vidro refrativo", L"Mica nativa suave", L"Cápsula opaca do Windows 11", L"Cantos e borda discretos", L"Preto profundo",
          L"Ardósia fria e azul-gelo", L"Fundo escuro quente e lavanda", L"Ameixa escura e violeta", L"Crepúsculo e ouro rosé", L"Verde-floresta escuro e menta", L"Marfim suave"},
         {L"Compacto", L"Um pouco menor", L"Padrão", L"Um pouco maior", L"Grande"}},
    };
    const auto code = ResolveEffectiveLanguageCode(language);
    for (const auto& entry : details) {
        if (code == entry.language) return entry;
    }
    return details[0];
}

std::wstring GetThemeSettingLabel(size_t index, const SettingsOptionDetails& details, const wchar_t* customLabel) {
    const auto* themeName = kThemePresets[index].label;
    return themeName ? std::wstring(themeName) + L" (" + details.themes[index] + L")" : customLabel;
}

std::wstring GetInterfaceScaleLabel(int percent, const SettingsOptionDetails& details) {
    std::wstring label = std::to_wstring(percent) + L"%";
    const auto choice = std::find(kInterfaceScaleChoices.begin(), kInterfaceScaleChoices.end(), percent);
    if (choice != kInterfaceScaleChoices.end()) {
        label += L" – ";
        label += details.scales[choice - kInterfaceScaleChoices.begin()];
    }
    return label;
}

constexpr wchar_t kSettingsVersion[] = WH_MOD_VERSION L" (build 72)";
constexpr wchar_t kColorModeSettingsGlyph[] = L"\u25D0";

struct SettingsLocalizedStrings {
    const wchar_t* winTitle;
    const wchar_t* nav0;
    const wchar_t* nav1;
    const wchar_t* nav3;
    const wchar_t* on;
    const wchar_t* off;
    const wchar_t* defBtn;
    const wchar_t* autoLbl;
    const wchar_t* pickColor;
    const wchar_t* browse;
    const wchar_t* clear;
    const wchar_t* clearNow;
    const wchar_t* custom;
    const wchar_t* colorAuto;
    const wchar_t* colorDark;
    const wchar_t* colorLight;
    const wchar_t* posBL;
    const wchar_t* posBC;
    const wchar_t* posBR;
    const wchar_t* posTL;
    const wchar_t* posTC;
    const wchar_t* posTR;
    const wchar_t* posCenter;
    const wchar_t* gThemeTitle;
    const wchar_t* gThemeSub;
    const wchar_t* themeTitle;
    const wchar_t* themeSub;
    const wchar_t* colorTitle;
    const wchar_t* colorSub;
    const wchar_t* gCustomTitle;
    const wchar_t* gCustomSub;
    const wchar_t* bgColTitle;
    const wchar_t* bgColSub;
    const wchar_t* bdColTitle;
    const wchar_t* bdColSub;
    const wchar_t* radiusSub;
    const wchar_t* bgImgTitle;
    const wchar_t* bgImgNone;
    const wchar_t* bgImgActive;
    const wchar_t* bgOpTitle;
    const wchar_t* bgOpSub;
    const wchar_t* gPosTitle;
    const wchar_t* gPosSub;
    const wchar_t* posTitle;
    const wchar_t* posSub;
    const wchar_t* remPosTitle;
    const wchar_t* remPosSub;
    const wchar_t* scaleTitle;
    const wchar_t* scaleSub;
    const wchar_t* gHistTitle;
    const wchar_t* gHistSub;
    const wchar_t* showHistTitle;
    const wchar_t* showHistSub;
    const wchar_t* clearInitTitle;
    const wchar_t* clearInitSub;
    const wchar_t* clearHistTitle;
    const wchar_t* clearHistSub;
    const wchar_t* gLangTitle;
    const wchar_t* cpTitle;
    const wchar_t* cpSwatches;
    const wchar_t* cpApply;
    const wchar_t* cpCancel;
    const wchar_t* ofnTitle;
    const wchar_t* adminMsg;
    const wchar_t* adminWarnTitle;
    const wchar_t* iconSetSub;
    const wchar_t* themeDefault;
    const wchar_t* timestampTitle;
    const wchar_t* timestampSub;
    const wchar_t* closeOutsideTitle;
    const wchar_t* closeOutsideSub;
    const wchar_t* automaticLanguage;
    const wchar_t* backgroundFiles;
    const wchar_t* allFiles;
};

static SettingsLocalizedStrings GetSettingsLocalizedStrings(const std::wstring& rawLang) {
    const auto code = ResolveEffectiveLanguageCode(rawLang);
    if (code == L"pt") return {
        L"Configurações do Modern Run", L"Personalização", L"Layout e posição",
        L"Idioma de exibição", L"Ativado", L"Desativado",
        L"Redefinir", L"Automático (canto clássico ou centro inferior)", L"Escolher",
        L"Abrir", L"Remover", L"Limpar",
        L"Cores e arredondamento personalizados", L"Automático",
        L"Modo escuro", L"Modo claro", L"Inferior esquerdo (Windows clássico)",
        L"Inferior central", L"Inferior direito", L"Superior esquerdo",
        L"Superior central", L"Superior direito", L"Centro da tela (Spotlight)",
        L"Tema e ícones", L"", L"Tema",
        L"Combinação predefinida de cores, fundo e arredondamento dos cantos", L"Modo de cor", L"Segue as configurações do Windows ou usa o modo selecionado",
        L"Cores, fundo e cantos", L"", L"Cor de fundo",
        L"Cor no formato #RRGGBB, por exemplo #1E1E24. Se o campo estiver vazio, usa a cor do tema", L"Cor da borda", L"Cor da borda no modo padrão. Use o formato #RRGGBB, por exemplo #4C566A. Se o campo estiver vazio, usa a cor do tema",
        L"De -1 a 28 px. -1 segue o tema, 0 deixa os cantos retos, 14 usa o estilo do Windows e 27 dá formato de cápsula", L"Imagem de fundo", L"PNG, JPG, BMP, WebP ou GIF de até 25 MB",
        L"Em uso: ", L"Opacidade do fundo", L"Opacidade da imagem e do fundo da janela, mesmo sem imagem. 12–100% (padrão: 84%)",
        L"Layout e posição", L"", L"Posição da janela",
        L"No modo automático, o layout determina a posição", L"Lembrar a posição da janela", L"Abre a janela na última posição salva. Ctrl + 0 a redefine",
        L"Escala da interface", L"Tamanho da janela, dos controles e do texto", L"Histórico e fechamento",
        L"", L"Mostrar histórico de comandos", L"Comandos recentes e fixados na lista",
        L"Limpar o campo de entrada ao abrir", L"O campo de entrada fica vazio ao abrir a janela", L"Limpar o histórico",
        L"Remove os comandos recentes desta lista", L"Idioma de exibição", L"Escolher uma cor",
        L"Paleta Fluent", L"Aplicar", L"Cancelar",
        L"Selecionar uma imagem de fundo", L"Os comandos serão executados como administrador", L"Executar como administrador",
        L"Conjunto de ícones da janela e do menu de contexto", L"Padrão do tema", L"Data e hora no histórico",
        L"Formatos curtos de data e hora no histórico", L"Fechar ao clicar fora", L"A janela fecha ao clicar fora dela",
        L"Automático", L"Arquivos de imagem", L"Todos os arquivos"
    };
    return {
        L"Modern Run Settings", L"Personalization", L"Layout & Position",
        L"Display language", L"On", L"Off",
        L"Reset", L"Auto (Classic Corner / Bottom-Center)", L"Choose",
        L"Open", L"Remove", L"Clear",
        L"Custom Colors & Corner Radius", L"Auto",
        L"Dark Mode", L"Light Mode", L"Bottom Left (Windows Classic)",
        L"Bottom Center", L"Bottom Right", L"Top Left",
        L"Top Center", L"Top Right", L"Screen Center (Spotlight)",
        L"Theme & Icons", L"", L"Theme",
        L"A preset of colors, background, and corner radius", L"Color Mode", L"Follows Windows settings or a manually selected mode",
        L"Colors, Background & Corners", L"", L"Background Color",
        L"Color in #RRGGBB format, for example #1E1E24. An empty value uses the theme color", L"Border Color", L"Border color in the default mode. Use #RRGGBB, for example #4C566A. An empty value uses the theme color",
        L"From -1 to 28 px. -1 follows the theme, 0 gives square corners, 14 uses Windows-style corners, and 27 gives a pill shape", L"Background Image", L"PNG, JPG, BMP, WebP, or GIF up to 25 MB",
        L"Active: ", L"Background Image Opacity", L"Opacity of the image and window background, including when no image is set. 12–100% (default 60%)",
        L"Layout & Position", L"", L"Window Position",
        L"The layout determines the position in Auto mode", L"Remember Window Position", L"Opens at the last saved position. Ctrl + 0 resets it",
        L"Interface Scale", L"Overall size of the window, controls, and text", L"History & Dismissal",
        L"", L"Show Command History", L"Recent and pinned commands in the list",
        L"Clear Input on Open", L"Empty input field when the window opens", L"Clear history",
        L"Recent commands are removed from this list", L"Display Language", L"Choose a color",
        L"Quick Fluent swatches", L"Apply", L"Cancel",
        L"Select a background image", L"Commands will run as administrator", L"Run as administrator",
        L"Icon set for the window and context menu", L"Theme default", L"Date and Time in History",
        L"Short date and time formats in history", L"Close on Click Outside", L"Clicking outside closes the window",
        L"Automatically", L"Image files", L"All files"
    };
}

enum class SettingsGroup : size_t {
    Theme, Appearance, Borders, Layout, ActionButtons, History, Administrator, Commands, Language, Experimental,
    Count
};
constexpr int kSettingsGroupHitBase = 3000;
constexpr int kCommandEditHitBase = 3100;
constexpr int kCommandAddHit = 2700;
constexpr size_t kMaxSettingsCommands = 64;

struct Win11SettingsState {
    HWND hWnd = nullptr;
    UINT dpi = 96;
    bool isLight = false;
    int activeTab = 0;
    int scrollY = 0;
    int maxScrollY = 0;
    int hoveredId = 0;
    bool draggingGlassSlider = false;
    RECT rcGlassSliderTrack = {};
    std::array<bool, static_cast<size_t>(SettingsGroup::Count)> collapsedGroups{};
    HICON hAppIcon = nullptr;
    ID2D1HwndRenderTarget* pHwndRT = nullptr;
    ModSettings settings;

    struct HitItem {
        int id = 0;
        RECT rc = {};
        std::wstring strVal;
        int intVal = 0;
    };
    std::vector<HitItem> hits;
    struct ActionTooltip {
        UINT_PTR id;
        RECT rect;
        const wchar_t* text;
    };
    HWND hActionTooltip = nullptr;
    std::vector<ActionTooltip> actionTooltips;
};

void UpdateSettingsActionTooltips(Win11SettingsState* st,
                                  std::vector<Win11SettingsState::ActionTooltip> tools) {
    if (std::equal(tools.begin(), tools.end(), st->actionTooltips.begin(), st->actionTooltips.end(),
            [](const auto& a, const auto& b) {
                return a.id == b.id && a.text == b.text && EqualRect(&a.rect, &b.rect);
            })) return;

    if (!st->hActionTooltip) {
        INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
        InitCommonControlsEx(&controls);
        st->hActionTooltip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_NOACTIVATE, TOOLTIPS_CLASSW,
            nullptr, WS_POPUP | TTS_NOPREFIX, 0, 0, 0, 0, st->hWnd, nullptr, GetModuleHandleW(nullptr), nullptr);
        if (!st->hActionTooltip) return;
    }

    SendMessageW(st->hActionTooltip, TTM_POP, 0, 0);
    TOOLINFOW info{};
    info.cbSize = sizeof(info);
    info.uFlags = TTF_SUBCLASS;
    info.hwnd = st->hWnd;
    for (const auto& tool : st->actionTooltips) {
        info.uId = tool.id;
        SendMessageW(st->hActionTooltip, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&info));
    }
    st->actionTooltips.clear();
    for (const auto& tool : tools) {
        info.uId = tool.id;
        info.rect = tool.rect;
        info.lpszText = const_cast<wchar_t*>(tool.text);
        if (SendMessageW(st->hActionTooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&info))) {
            st->actionTooltips.push_back(tool);
        }
    }
}

D2D1_COLOR_F GetWindowsSystemAccentColor(bool isLight) {
    DWORD abgr = 0;
    DWORD cb = sizeof(abgr);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                     RRF_RT_REG_DWORD, nullptr, &abgr, &cb) == ERROR_SUCCESS && abgr != 0) {
        float r = static_cast<float>(abgr & 0xFF) / 255.0f;
        float g = static_cast<float>((abgr >> 8) & 0xFF) / 255.0f;
        float b = static_cast<float>((abgr >> 16) & 0xFF) / 255.0f;
        if (!isLight) {
            r = (std::min)(1.0f, r * 1.25f + 0.12f);
            g = (std::min)(1.0f, g * 1.25f + 0.12f);
            b = (std::min)(1.0f, b * 1.25f + 0.12f);
        }
        return D2D1::ColorF(r, g, b, 1.0f);
    }
    return isLight ? D2D1::ColorF(0.000f, 0.404f, 0.753f, 1.0f)
                   : D2D1::ColorF(0.376f, 0.804f, 1.000f, 1.0f);
}

struct SettingsPalette {
    D2D1_COLOR_F colBg;
    D2D1_COLOR_F colSide;
    D2D1_COLOR_F colCard;
    D2D1_COLOR_F colCardHover;
    D2D1_COLOR_F colBorder;
    D2D1_COLOR_F colDivider;
    D2D1_COLOR_F colText;
    D2D1_COLOR_F colSub;
    D2D1_COLOR_F colAccent;
    D2D1_COLOR_F colNavSel;
    D2D1_COLOR_F colCtlBg;
    D2D1_COLOR_F colChipSel;
};

SettingsPalette GetSettingsPalette(bool isLight, bool macOsUi = false, bool macOsGlass = false) {
    if (macOsUi) {
        // macOS 27 Golden Gate: Default (even frosted) vs Ultra-Clear Liquid Glass (iOS 27 / macOS 27 crystal glass!)
        D2D1_COLOR_F colBg        = macOsGlass
            ? D2D1::ColorF(0.000f, 0.000f, 0.000f, 0.00f)
            : (isLight ? D2D1::ColorF(0.960f, 0.964f, 0.976f, 0.86f) : D2D1::ColorF(0.118f, 0.122f, 0.142f, 0.84f));
        D2D1_COLOR_F colSide      = macOsGlass
            ? (isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.12f) : D2D1::ColorF(0.120f, 0.145f, 0.195f, 0.10f))
            : (isLight ? D2D1::ColorF(0.980f, 0.984f, 0.994f, 0.78f) : D2D1::ColorF(0.148f, 0.152f, 0.176f, 0.76f));
        D2D1_COLOR_F colCard      = macOsGlass
            ? (isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.14f) : D2D1::ColorF(0.160f, 0.185f, 0.240f, 0.10f))
            : (isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.92f) : D2D1::ColorF(0.184f, 0.188f, 0.214f, 0.84f));
        D2D1_COLOR_F colCardHover = macOsGlass
            ? (isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.26f) : D2D1::ColorF(0.220f, 0.250f, 0.320f, 0.20f))
            : (isLight ? D2D1::ColorF(0.962f, 0.970f, 0.988f, 0.96f) : D2D1::ColorF(0.232f, 0.238f, 0.268f, 0.92f));
        D2D1_COLOR_F colBorder    = macOsGlass
            ? (isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.78f) : D2D1::ColorF(0.880f, 0.940f, 1.000f, 0.42f))
            : (isLight ? D2D1::ColorF(0.000f, 0.000f, 0.000f, 0.12f) : D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.14f));
        D2D1_COLOR_F colDivider   = isLight ? D2D1::ColorF(0.000f, 0.000f, 0.000f, 0.07f) : D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.08f);
        D2D1_COLOR_F colText      = isLight ? D2D1::ColorF(0.090f, 0.095f, 0.115f, 1.00f) : D2D1::ColorF(0.965f, 0.970f, 0.985f, 1.00f);
        D2D1_COLOR_F colSub       = isLight ? D2D1::ColorF(0.360f, 0.375f, 0.415f, 1.00f) : D2D1::ColorF(0.700f, 0.715f, 0.755f, 1.00f);
        D2D1_COLOR_F colAccent    = isLight ? D2D1::ColorF(0.000f, 0.478f, 1.000f, 1.00f) : D2D1::ColorF(0.039f, 0.518f, 1.000f, 1.00f);
        D2D1_COLOR_F colNavSel    = D2D1::ColorF(colAccent.r, colAccent.g, colAccent.b, isLight ? 0.16f : 0.28f);
        D2D1_COLOR_F colCtlBg     = isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.88f) : D2D1::ColorF(0.230f, 0.238f, 0.270f, 0.72f);
        D2D1_COLOR_F colChipSel   = D2D1::ColorF(colAccent.r, colAccent.g, colAccent.b, isLight ? 0.16f : 0.26f);
        return {colBg, colSide, colCard, colCardHover, colBorder, colDivider, colText, colSub, colAccent, colNavSel, colCtlBg, colChipSel};
    }
    // Balanced Windows 11 Mica / Fluent palette (even, subtle translucency matching Task Manager & Win11 Settings)
    D2D1_COLOR_F colBg        = isLight ? D2D1::ColorF(0.953f, 0.957f, 0.969f, 0.76f) : D2D1::ColorF(0.118f, 0.120f, 0.132f, 0.74f);
    D2D1_COLOR_F colSide      = isLight ? D2D1::ColorF(0.953f, 0.957f, 0.969f, 0.00f) : D2D1::ColorF(0.118f, 0.120f, 0.132f, 0.00f);
    D2D1_COLOR_F colCard      = isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.86f) : D2D1::ColorF(0.178f, 0.180f, 0.196f, 0.76f);
    D2D1_COLOR_F colCardHover = isLight ? D2D1::ColorF(0.972f, 0.976f, 0.986f, 0.94f) : D2D1::ColorF(0.224f, 0.228f, 0.248f, 0.86f);
    D2D1_COLOR_F colBorder    = isLight ? D2D1::ColorF(0.000f, 0.000f, 0.000f, 0.09f) : D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.10f);
    D2D1_COLOR_F colDivider   = isLight ? D2D1::ColorF(0.000f, 0.000f, 0.000f, 0.06f) : D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.07f);
    D2D1_COLOR_F colText      = isLight ? D2D1::ColorF(0.095f, 0.100f, 0.118f, 1.00f) : D2D1::ColorF(0.965f, 0.970f, 0.982f, 1.00f);
    D2D1_COLOR_F colSub       = isLight ? D2D1::ColorF(0.340f, 0.355f, 0.390f, 1.00f) : D2D1::ColorF(0.710f, 0.725f, 0.760f, 1.00f);
    D2D1_COLOR_F colAccent    = GetWindowsSystemAccentColor(isLight);
    D2D1_COLOR_F colNavSel    = isLight ? D2D1::ColorF(0.000f, 0.000f, 0.000f, 0.06f) : D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.085f);
    D2D1_COLOR_F colCtlBg     = isLight ? D2D1::ColorF(1.000f, 1.000f, 1.000f, 0.78f) : D2D1::ColorF(0.215f, 0.222f, 0.248f, 0.64f);
    D2D1_COLOR_F colChipSel   = D2D1::ColorF(colAccent.r, colAccent.g, colAccent.b, isLight ? 0.14f : 0.22f);
    return {colBg, colSide, colCard, colCardHover, colBorder, colDivider, colText, colSub, colAccent, colNavSel, colCtlBg, colChipSel};
}

COLORREF SettingsColorRef(const D2D1_COLOR_F& color) {
    return RGB(std::lround(color.r * 255), std::lround(color.g * 255), std::lround(color.b * 255));
}

static BOOL CALLBACK BroadcastReloadEnumProc(HWND hWnd, LPARAM) {
    if (GetPropW(hWnd, L"WindhawkModernRunApplied") != nullptr && g_msgToggle != 0) {
        PostMessageW(hWnd, g_msgToggle, kActionReloadSettings, 0);
    }
    return TRUE;
}

void BroadcastReloadToAllModernRunDialogs() {
    EnumWindows(BroadcastReloadEnumProc, 0);
}

static BOOL CALLBACK CloseRunDialogsEnumProc(HWND hWnd, LPARAM) {
    if (GetPropW(hWnd, L"WindhawkModernRunApplied") != nullptr) {
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
    }
    return TRUE;
}

void CloseAllModernRunDialogs() {
    EnumWindows(CloseRunDialogsEnumProc, 0);
}

static void RgbToHsv(COLORREF rgb, float& hDeg, float& s, float& v) {
    float r = GetRValue(rgb) / 255.0f;
    float g = GetGValue(rgb) / 255.0f;
    float b = GetBValue(rgb) / 255.0f;
    float cmax = (std::max)(r, (std::max)(g, b));
    float cmin = (std::min)(r, (std::min)(g, b));
    float d = cmax - cmin;
    v = cmax;
    s = (cmax > 0.0001f) ? (d / cmax) : 0.0f;
    if (d < 0.0001f) {
        hDeg = 0.0f;
    } else if (cmax == r) {
        hDeg = 60.0f * fmodf((g - b) / d, 6.0f);
    } else if (cmax == g) {
        hDeg = 60.0f * ((b - r) / d + 2.0f);
    } else {
        hDeg = 60.0f * ((r - g) / d + 4.0f);
    }
    if (hDeg < 0.0f) hDeg += 360.0f;
}

static COLORREF HsvToRgb(float hDeg, float s, float v) {
    hDeg = fmodf(hDeg, 360.0f);
    if (hDeg < 0.0f) hDeg += 360.0f;
    s = std::clamp(s, 0.0f, 1.0f);
    v = std::clamp(v, 0.0f, 1.0f);
    float c = v * s;
    float x = c * (1.0f - fabsf(fmodf(hDeg / 60.0f, 2.0f) - 1.0f));
    float m = v - c;
    float r = 0, g = 0, b = 0;
    if (hDeg < 60.0f)       { r = c; g = x; b = 0; }
    else if (hDeg < 120.0f) { r = x; g = c; b = 0; }
    else if (hDeg < 180.0f) { r = 0; g = c; b = x; }
    else if (hDeg < 240.0f) { r = 0; g = x; b = c; }
    else if (hDeg < 300.0f) { r = x; g = 0; b = c; }
    else                    { r = c; g = 0; b = x; }
    int ri = std::clamp(static_cast<int>(std::lround((r + m) * 255.0f)), 0, 255);
    int gi = std::clamp(static_cast<int>(std::lround((g + m) * 255.0f)), 0, 255);
    int bi = std::clamp(static_cast<int>(std::lround((b + m) * 255.0f)), 0, 255);
    return RGB(ri, gi, bi);
}

struct WinUI3ColorPickerSession {
    HWND hWnd = nullptr;
    UINT dpi = 96;
    bool isLight = false;
    SettingsLocalizedStrings ls = {};
    float hue = 210.0f;
    float sat = 0.7f;
    float val = 0.85f;
    bool confirmed = false;
    bool done = false;
    int dragMode = 0; // 1 = HS spectrum, 2 = Value slider
    int hoveredId = 0; // 1 = Apply, 2 = Cancel, 100..115 = Swatches
    RECT rcSpectrum = {};
    RECT rcValBar = {};
    RECT rcApply = {};
    RECT rcCancel = {};
    RECT rcSwatches[16] = {};
    ID2D1HwndRenderTarget* pRT = nullptr;
    ID2D1Bitmap* pSpectrumBmp = nullptr;
};

constexpr int kColorPickerSectionGap = 14;
constexpr int kColorPickerSpectrumHeight = 170;
constexpr int kColorPickerPreviewHeight = 52;
constexpr int kColorPickerPaletteHeader = 24;
constexpr int kColorPickerSwatchHeight = 28;
constexpr int kColorPickerSwatchGap = 8;
constexpr int kColorPickerHeight = 2 * kSettingsCardInset + kColorPickerSpectrumHeight +
    kColorPickerPreviewHeight + kColorPickerPaletteHeader + 2 * kColorPickerSwatchHeight +
    kColorPickerSwatchGap + 3 * kColorPickerSectionGap + kSettingsControlHeight;

static constexpr COLORREF kWinUI3CuratedSwatches[16] = {
    RGB(12, 12, 16),   RGB(30, 30, 36),   RGB(46, 52, 64),   RGB(30, 30, 46),
    RGB(40, 42, 54),   RGB(25, 23, 36),   RGB(17, 30, 28),   RGB(250, 247, 242),
    RGB(0, 120, 212),  RGB(136, 192, 208),RGB(180, 190, 254),RGB(189, 147, 249),
    RGB(235, 188, 186),RGB(52, 211, 153), RGB(245, 158, 11), RGB(255, 255, 255)
};

static void PaintWinUI3ColorPicker(HWND hWnd, WinUI3ColorPickerSession* s) {
    PAINTSTRUCT ps = {};
    BeginPaint(hWnd, &ps);
    RECT rc = {};
    GetClientRect(hWnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (!s || w <= 0 || h <= 0 || !g_pD2DFactory || !g_pDWriteFactory) {
        EndPaint(hWnd, &ps);
        return;
    }

    D2D1_SIZE_U sz = D2D1::SizeU(static_cast<UINT32>(w), static_cast<UINT32>(h));
    if (!s->pRT) {
        D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
            96.0f, 96.0f);
        D2D1_HWND_RENDER_TARGET_PROPERTIES hrtp = D2D1::HwndRenderTargetProperties(
            hWnd, sz, D2D1_PRESENT_OPTIONS_IMMEDIATELY);
        if (FAILED(g_pD2DFactory->CreateHwndRenderTarget(rtp, hrtp, &s->pRT))) {
            s->pRT = nullptr;
        }
    } else {
        D2D1_SIZE_U cur = s->pRT->GetPixelSize();
        if (cur.width != sz.width || cur.height != sz.height) {
            s->pRT->Resize(sz);
        }
    }
    if (!s->pRT) {
        EndPaint(hWnd, &ps);
        return;
    }

    if (!s->pSpectrumBmp) {
        constexpr UINT32 bw = 256, bh = 160;
        std::vector<uint32_t> px(bw * bh);
        for (UINT32 y = 0; y < bh; ++y) {
            float sat = 1.0f - (static_cast<float>(y) / static_cast<float>(bh - 1));
            for (UINT32 x = 0; x < bw; ++x) {
                float hue = (static_cast<float>(x) / static_cast<float>(bw - 1)) * 360.0f;
                COLORREF c = HsvToRgb(hue, sat, 1.0f);
                px[y * bw + x] = 0xFF000000u | (static_cast<uint32_t>(GetRValue(c)) << 16) |
                                 (static_cast<uint32_t>(GetGValue(c)) << 8) |
                                 static_cast<uint32_t>(GetBValue(c));
            }
        }
        D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
        s->pRT->CreateBitmap(D2D1::SizeU(bw, bh), px.data(), bw * 4, bp, &s->pSpectrumBmp);
    }

    auto S = [&](float v) { return DpiScaleF(v, s->dpi); };
    bool isLight = s->isLight;
    COLORREF curRgb = HsvToRgb(s->hue, s->sat, s->val);
    const auto palette = GetSettingsPalette(isLight);
    const auto colBg = palette.colBg;
    const auto colCard = palette.colCard;
    const auto colBorder = palette.colBorder;
    const auto colText = palette.colText;
    const auto colSub = palette.colSub;
    const auto colAccent = palette.colAccent;
    D2D1_COLOR_F colCur    = D2D1::ColorF(GetRValue(curRgb) / 255.0f, GetGValue(curRgb) / 255.0f, GetBValue(curRgb) / 255.0f, 1.0f);

    ID2D1HwndRenderTarget* pRT = s->pRT;
    pRT->BeginDraw();
    pRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    pRT->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);
    pRT->Clear(colBg);

    ID2D1SolidColorBrush *pBrCard = nullptr, *pBrBorder = nullptr, *pBrText = nullptr, *pBrSub = nullptr;
    ID2D1SolidColorBrush *pBrAccent = nullptr, *pBrCur = nullptr, *pBrWhite = nullptr, *pBrBlack = nullptr;
    pRT->CreateSolidColorBrush(colCard, &pBrCard);
    pRT->CreateSolidColorBrush(colBorder, &pBrBorder);
    pRT->CreateSolidColorBrush(colText, &pBrText);
    pRT->CreateSolidColorBrush(colSub, &pBrSub);
    pRT->CreateSolidColorBrush(colAccent, &pBrAccent);
    pRT->CreateSolidColorBrush(colCur, &pBrCur);
    pRT->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &pBrWhite);
    pRT->CreateSolidColorBrush(D2D1::ColorF(0.05f, 0.05f, 0.07f, 0.85f), &pBrBlack);

    const wchar_t* fontName = GetPreferredFluentFontFamily();
    IDWriteTextFormat *pFmtLabel = nullptr, *pFmtHex = nullptr, *pFmtBtn = nullptr;
    g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(12.5f), L"", &pFmtLabel);
    g_pDWriteFactory->CreateTextFormat(L"Cascadia Mono", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(13.5f), L"", &pFmtHex);
    g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(13.0f), L"", &pFmtBtn);
    if (pFmtBtn) {
        pFmtBtn->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
        pFmtBtn->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }

    if (pFmtHex) pFmtHex->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    if (pFmtLabel) pFmtLabel->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    const float pad = S(kSettingsCardInset);
    const float sectionGap = S(kColorPickerSectionGap);
    float specW = (float)w - pad * 2.0f - S(34.0f);
    const float specH = S(kColorPickerSpectrumHeight);
    D2D1_RECT_F rSpec = D2D1::RectF(pad, pad, pad + specW, pad + specH);
    s->rcSpectrum = { (LONG)rSpec.left, (LONG)rSpec.top, (LONG)rSpec.right, (LONG)rSpec.bottom };

    if (s->pSpectrumBmp) {
        pRT->DrawBitmap(s->pSpectrumBmp, rSpec);
    }
    if (s->val < 0.999f) {
        ID2D1SolidColorBrush* pShade = nullptr;
        if (SUCCEEDED(pRT->CreateSolidColorBrush(D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f - s->val), &pShade))) {
            pRT->FillRectangle(rSpec, pShade);
            pShade->Release();
        }
    }
    pRT->DrawRectangle(rSpec, pBrBorder, 1.0f);

    // Crosshair on spectrum
    float cx = rSpec.left + (s->hue / 360.0f) * (rSpec.right - rSpec.left);
    float cy = rSpec.top + (1.0f - s->sat) * (rSpec.bottom - rSpec.top);
    pRT->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), S(7.0f), S(7.0f)), pBrBlack, 2.2f);
    pRT->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), S(5.5f), S(5.5f)), pBrWhite, 2.0f);

    // Vertical Brightness / Value Slider
    float barX = rSpec.right + S(12.0f);
    D2D1_RECT_F rBar = D2D1::RectF(barX, rSpec.top, (float)w - pad, rSpec.bottom);
    s->rcValBar = { (LONG)rBar.left, (LONG)rBar.top, (LONG)rBar.right, (LONG)rBar.bottom };
    COLORREF topRgb = HsvToRgb(s->hue, s->sat, 1.0f);
    D2D1_GRADIENT_STOP stops[2] = {
        { 0.0f, D2D1::ColorF(GetRValue(topRgb) / 255.0f, GetGValue(topRgb) / 255.0f, GetBValue(topRgb) / 255.0f, 1.0f) },
        { 1.0f, D2D1::ColorF(0.0f, 0.0f, 0.0f, 1.0f) }
    };
    ID2D1GradientStopCollection* pStops = nullptr;
    if (SUCCEEDED(pRT->CreateGradientStopCollection(stops, 2, &pStops))) {
        ID2D1LinearGradientBrush* pGrad = nullptr;
        if (SUCCEEDED(pRT->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(D2D1::Point2F(rBar.left, rBar.top), D2D1::Point2F(rBar.left, rBar.bottom)),
                pStops, &pGrad))) {
            pRT->FillRoundedRectangle(D2D1::RoundedRect(rBar, S(6), S(6)), pGrad);
            pGrad->Release();
        }
        pStops->Release();
    }
    pRT->DrawRoundedRectangle(D2D1::RoundedRect(rBar, S(6), S(6)), pBrBorder, 1.0f);
    float valY = rBar.top + (1.0f - s->val) * (rBar.bottom - rBar.top);
    float barCx = (rBar.left + rBar.right) * 0.5f;
    pRT->FillEllipse(D2D1::Ellipse(D2D1::Point2F(barCx, valY), S(8.0f), S(8.0f)), pBrWhite);
    pRT->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(barCx, valY), S(8.0f), S(8.0f)), pBrBlack, 1.5f);

    // Live Preview Card + Hex & RGB readout
    const float prevY = rSpec.bottom + sectionGap;
    const auto rPrevCard = D2D1::RectF(pad, prevY, (float)w - pad, prevY + S(kColorPickerPreviewHeight));
    pRT->FillRoundedRectangle(D2D1::RoundedRect(rPrevCard, S(6), S(6)), pBrCard);
    pRT->DrawRoundedRectangle(D2D1::RoundedRect(rPrevCard, S(6), S(6)), pBrBorder, 1.0f);
    D2D1_RECT_F rSwatch = D2D1::RectF(rPrevCard.left + S(10), rPrevCard.top + S(10), rPrevCard.left + S(56), rPrevCard.bottom - S(10));
    pRT->FillRoundedRectangle(D2D1::RoundedRect(rSwatch, S(5), S(5)), pBrCur);
    pRT->DrawRoundedRectangle(D2D1::RoundedRect(rSwatch, S(5), S(5)), pBrBorder, 1.0f);

    std::wstring hexStr = FormatHexColor(curRgb);
    wchar_t rgbInfo[64] = {};
    swprintf_s(rgbInfo, L"R %u  •  G %u  •  B %u", (unsigned)GetRValue(curRgb), (unsigned)GetGValue(curRgb), (unsigned)GetBValue(curRgb));
    const float readoutCenter = (rPrevCard.top + rPrevCard.bottom) * 0.5f;
    if (pFmtHex) DrawCenteredText(pRT, hexStr.c_str(), (UINT32)hexStr.size(), pFmtHex,
        D2D1::RectF(rSwatch.right + S(12), rSwatch.top, rPrevCard.right - S(10), readoutCenter), pBrText);
    if (pFmtLabel) DrawCenteredText(pRT, rgbInfo, (UINT32)wcslen(rgbInfo), pFmtLabel,
        D2D1::RectF(rSwatch.right + S(12), readoutCenter, rPrevCard.right - S(10), rSwatch.bottom), pBrSub);

    // Quick Swatches (2 rows x 8)
    const float swTop = rPrevCard.bottom + sectionGap;
    const wchar_t* swHdr = s->ls.cpSwatches;
    if (pFmtLabel) DrawCenteredText(pRT, swHdr, (UINT32)wcslen(swHdr), pFmtLabel,
        D2D1::RectF(pad, swTop, (float)w - pad, swTop + S(20)), pBrSub);
    const float gridTop = swTop + S(kColorPickerPaletteHeader);
    const float gap = S(kColorPickerSwatchGap);
    float tileW = ((float)w - pad * 2.0f - gap * 7.0f) / 8.0f;
    const float tileH = S(kColorPickerSwatchHeight);
    for (int i = 0; i < 16; ++i) {
        int r = i / 8, c = i % 8;
        D2D1_RECT_F rt = D2D1::RectF(pad + c * (tileW + gap), gridTop + r * (tileH + gap),
                                     pad + c * (tileW + gap) + tileW, gridTop + r * (tileH + gap) + tileH);
        s->rcSwatches[i] = { (LONG)rt.left, (LONG)rt.top, (LONG)rt.right, (LONG)rt.bottom };
        COLORREF sc = kWinUI3CuratedSwatches[i];
        ID2D1SolidColorBrush* pSwBr = nullptr;
        if (SUCCEEDED(pRT->CreateSolidColorBrush(
                D2D1::ColorF(GetRValue(sc) / 255.0f, GetGValue(sc) / 255.0f, GetBValue(sc) / 255.0f, 1.0f), &pSwBr))) {
            pRT->FillRoundedRectangle(D2D1::RoundedRect(rt, S(5), S(5)), pSwBr);
            pSwBr->Release();
        }
        bool sel = (sc == curRgb) || (s->hoveredId == 100 + i);
        pRT->DrawRoundedRectangle(D2D1::RoundedRect(rt, S(5), S(5)), sel ? pBrAccent : pBrBorder, sel ? 2.0f : 1.0f);
    }

    // Bottom WinUI 3 Buttons (Apply / Cancel)
    const float btnH = S(kSettingsControlHeight);
    float btnY = (float)h - pad - btnH;
    const float btnW = ((float)w - pad * 2.0f - gap) * 0.5f;
    D2D1_RECT_F rApply  = D2D1::RectF(pad, btnY, pad + btnW, btnY + btnH);
    D2D1_RECT_F rCancel = D2D1::RectF(rApply.right + gap, btnY, (float)w - pad, btnY + btnH);
    s->rcApply  = { (LONG)rApply.left,  (LONG)rApply.top,  (LONG)rApply.right,  (LONG)rApply.bottom };
    s->rcCancel = { (LONG)rCancel.left, (LONG)rCancel.top, (LONG)rCancel.right, (LONG)rCancel.bottom };

    pRT->FillRoundedRectangle(D2D1::RoundedRect(rApply, S(5), S(5)), pBrAccent);
    if (pFmtBtn) {
        const wchar_t* okTxt = s->ls.cpApply;
        DrawCenteredText(pRT, okTxt, (UINT32)wcslen(okTxt), pFmtBtn, rApply, isLight ? pBrWhite : pBrBlack);
    }
    pRT->FillRoundedRectangle(D2D1::RoundedRect(rCancel, S(5), S(5)), pBrCard);
    pRT->DrawRoundedRectangle(D2D1::RoundedRect(rCancel, S(5), S(5)), (s->hoveredId == 2) ? pBrAccent : pBrBorder, 1.0f);
    if (pFmtBtn) {
        const wchar_t* cancelTxt = s->ls.cpCancel;
        DrawCenteredText(pRT, cancelTxt, (UINT32)wcslen(cancelTxt), pFmtBtn, rCancel, pBrText);
    }

    HRESULT hrEnd = pRT->EndDraw();
    if (pFmtLabel) pFmtLabel->Release();
    if (pFmtHex)   pFmtHex->Release();
    if (pFmtBtn)   pFmtBtn->Release();
    if (pBrCard)   pBrCard->Release();
    if (pBrBorder) pBrBorder->Release();
    if (pBrText)   pBrText->Release();
    if (pBrSub)    pBrSub->Release();
    if (pBrAccent) pBrAccent->Release();
    if (pBrCur)    pBrCur->Release();
    if (pBrWhite)  pBrWhite->Release();
    if (pBrBlack)  pBrBlack->Release();

    if (hrEnd == D2DERR_RECREATE_TARGET) {
        if (s->pSpectrumBmp) { s->pSpectrumBmp->Release(); s->pSpectrumBmp = nullptr; }
        if (s->pRT) { s->pRT->Release(); s->pRT = nullptr; }
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    EndPaint(hWnd, &ps);
}

static void UpdateColorPickerFromPoint(WinUI3ColorPickerSession* s, POINT pt) {
    if (!s) return;
    if (s->dragMode == 1) {
        float w = (float)(std::max)(1L, s->rcSpectrum.right - s->rcSpectrum.left);
        float h = (float)(std::max)(1L, s->rcSpectrum.bottom - s->rcSpectrum.top);
        s->hue = std::clamp((pt.x - s->rcSpectrum.left) / w, 0.0f, 1.0f) * 360.0f;
        s->sat = 1.0f - std::clamp((pt.y - s->rcSpectrum.top) / h, 0.0f, 1.0f);
        InvalidateRect(s->hWnd, nullptr, FALSE);
    } else if (s->dragMode == 2) {
        float h = (float)(std::max)(1L, s->rcValBar.bottom - s->rcValBar.top);
        s->val = 1.0f - std::clamp((pt.y - s->rcValBar.top) / h, 0.0f, 1.0f);
        InvalidateRect(s->hWnd, nullptr, FALSE);
    }
}

static LRESULT CALLBACK WinUI3ColorPickerWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* s = reinterpret_cast<WinUI3ColorPickerSession*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    switch (uMsg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            s = reinterpret_cast<WinUI3ColorPickerSession*>(cs->lpCreateParams);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(s));
            if (s) {
                s->hWnd = hWnd;
                BOOL dark = s->isLight ? FALSE : TRUE;
                DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
                DWORD corner = 2; // DWMWCP_ROUND
                DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
                COLORREF cap = s->isLight ? RGB(246, 247, 249) : RGB(37, 38, 41);
                DwmSetWindowAttribute(hWnd, 35 /*DWMWA_CAPTION_COLOR*/, &cap, sizeof(cap));
            }
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            PaintWinUI3ColorPicker(hWnd, s);
            return 0;
        case WM_LBUTTONDOWN: {
            if (!s) return 0;
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            if (PtInRect(&s->rcSpectrum, pt)) {
                s->dragMode = 1;
                SetCapture(hWnd);
                UpdateColorPickerFromPoint(s, pt);
                return 0;
            }
            if (PtInRect(&s->rcValBar, pt)) {
                s->dragMode = 2;
                SetCapture(hWnd);
                UpdateColorPickerFromPoint(s, pt);
                return 0;
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!s) return 0;
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            if (s->dragMode != 0) {
                UpdateColorPickerFromPoint(s, pt);
                return 0;
            }
            int hov = 0;
            if (PtInRect(&s->rcApply, pt)) hov = 1;
            else if (PtInRect(&s->rcCancel, pt)) hov = 2;
            else {
                for (int i = 0; i < 16; ++i) {
                    if (PtInRect(&s->rcSwatches[i], pt)) { hov = 100 + i; break; }
                }
            }
            if (hov != s->hoveredId) {
                s->hoveredId = hov;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (!s) return 0;
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            if (s->dragMode != 0) {
                s->dragMode = 0;
                ReleaseCapture();
                return 0;
            }
            if (PtInRect(&s->rcApply, pt)) {
                s->confirmed = true;
                s->done = true;
                DestroyWindow(hWnd);
                return 0;
            }
            if (PtInRect(&s->rcCancel, pt)) {
                s->confirmed = false;
                s->done = true;
                DestroyWindow(hWnd);
                return 0;
            }
            for (int i = 0; i < 16; ++i) {
                if (PtInRect(&s->rcSwatches[i], pt)) {
                    RgbToHsv(kWinUI3CuratedSwatches[i], s->hue, s->sat, s->val);
                    InvalidateRect(hWnd, nullptr, FALSE);
                    return 0;
                }
            }
            return 0;
        }
        case WM_KEYDOWN: {
            if (!s) return 0;
            if (wParam == VK_ESCAPE) {
                s->confirmed = false;
                s->done = true;
                DestroyWindow(hWnd);
                return 0;
            }
            if (wParam == VK_RETURN) {
                s->confirmed = true;
                s->done = true;
                DestroyWindow(hWnd);
                return 0;
            }
            break;
        }
        case WM_CLOSE:
            if (s) { s->confirmed = false; s->done = true; }
            DestroyWindow(hWnd);
            return 0;
        case WM_NCDESTROY:
            if (s) {
                if (s->pSpectrumBmp) { s->pSpectrumBmp->Release(); s->pSpectrumBmp = nullptr; }
                if (s->pRT) { s->pRT->Release(); s->pRT = nullptr; }
                s->done = true;
            }
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

bool PickColorViaWinUI3Dialog(HWND hOwner, COLORREF initialRgb, bool isLight, const SettingsLocalizedStrings& ls, UINT dpi, COLORREF* outRgb) {
    static constexpr const wchar_t* kColorClass = L"WindhawkModernRunWinUI3Color_v6";
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WinUI3ColorPickerWndProc;
    wc.hInstance = GetModInstanceHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kColorClass;
    RegisterClassExW(&wc);

    WinUI3ColorPickerSession session;
    session.dpi = dpi ? dpi : 96;
    session.isLight = isLight;
    session.ls = ls;
    RgbToHsv(initialRgb, session.hue, session.sat, session.val);

    int cw = DpiScale(364, session.dpi);
    int ch = DpiScale(kColorPickerHeight, session.dpi);
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    RECT rcAdj = { 0, 0, cw, ch };
    AdjustWindowRectEx(&rcAdj, style, FALSE, WS_EX_DLGMODALFRAME);
    int ww = rcAdj.right - rcAdj.left;
    int wh = rcAdj.bottom - rcAdj.top;

    RECT rcOwner = {};
    int px = 160, py = 120;
    if (hOwner && GetWindowRect(hOwner, &rcOwner)) {
        px = rcOwner.left + ((rcOwner.right - rcOwner.left) - ww) / 2;
        py = rcOwner.top + ((rcOwner.bottom - rcOwner.top) - wh) / 2;
    }

    HWND hDlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME, kColorClass,
        ls.cpTitle,
        style, px, py, ww, wh,
        hOwner, nullptr, GetModInstanceHandle(), &session);
    if (!hDlg) return false;

    if (hOwner) EnableWindow(hOwner, FALSE);
    ShowWindow(hDlg, SW_SHOWNORMAL);
    UpdateWindow(hDlg);
    SetForegroundWindow(hDlg);

    MSG msg = {};
    while (!session.done && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (hOwner && IsWindow(hOwner)) {
        EnableWindow(hOwner, TRUE);
        SetForegroundWindow(hOwner);
    }
    if (session.confirmed && outRgb) {
        *outRgb = HsvToRgb(session.hue, session.sat, session.val);
        return true;
    }
    return false;
}

void ApplyWin11SettingsWindowFrame(HWND hWnd, bool isLight, bool macOsUi = false, bool macOsGlass = false) {
    BOOL dark = isLight ? FALSE : TRUE;
    DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    DWORD corner = 2; // DWMWCP_ROUND
    DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
    // Extend DWM glass into the entire client area so Acrylic/Blur shines through cleanly
    MARGINS margins = { -1, -1, -1, -1 };
    DwmExtendFrameIntoClientArea(hWnd, &margins);
    // Reset caption color & hide native DWM border on macOS 27 mode so only our specular Liquid Glass rim shows
    COLORREF defaultCap = 0xFFFFFFFE; // DWMWA_COLOR_DEFAULT / DWMWA_COLOR_NONE
    DwmSetWindowAttribute(hWnd, 35 /*DWMWA_CAPTION_COLOR*/, &defaultCap, sizeof(defaultCap));
    if (macOsUi) {
        DwmSetWindowAttribute(hWnd, DWMWA_BORDER_COLOR, &defaultCap, sizeof(defaultCap));
    }
    // Always use lightweight native Mica (2 = DWMSBT_MAINWINDOW) on Settings for smooth, even macOS/Win11 frosted blur
    (void)macOsGlass;
    DWORD backdrop = 2;
    HRESULT hrBackdrop = DwmSetWindowAttribute(hWnd, 38 /*DWMWA_SYSTEMBACKDROP_TYPE*/, &backdrop, sizeof(backdrop));
    if (FAILED(hrBackdrop)) {
        // Fallback for Windows 10 / older builds via SetWindowCompositionAttribute
        if (HMODULE hUser = GetModuleHandleW(L"user32.dll")) {
            auto pSetWca = reinterpret_cast<SetWindowCompositionAttribute_t>(
                GetProcAddress(hUser, "SetWindowCompositionAttribute"));
            if (pSetWca) {
                ACCENT_POLICY policy{};
                policy.AccentState = ACCENT_ENABLE_ACRYLICBLURBEHIND;
                policy.AccentFlags = 2;
                policy.GradientColor = isLight
                    ? (macOsUi ? 0x66F5F7FC : 0x55F3F5FA)
                    : (macOsUi ? 0x66161820 : 0x5514161D);
                WINDOWCOMPOSITIONATTRIBDATA data{ 19 /*WCA_ACCENT_POLICY*/, &policy, sizeof(policy) };
                pSetWca(hWnd, &data);
            }
        }
    }
}

void DrawWin11NativeToggle(ID2D1RenderTarget* pRT, float rightX, float cy, UINT dpi,
                           bool checked, bool isLight, bool hovered, D2D1_COLOR_F accentCol, bool amber) {
    float swW = DpiScaleF(SettingsStyle::toggleWidth, dpi);
    float swH = DpiScaleF(SettingsStyle::toggleHeight, dpi);
    float leftX = rightX - swW;
    D2D1_RECT_F rc = D2D1::RectF(leftX, cy - swH * 0.5f, rightX, cy + swH * 0.5f);
    float r = swH * 0.5f;

    D2D1_COLOR_F trackCol = checked
        ? (amber ? D2D1::ColorF(0.85f, 0.50f, 0.05f, 1.0f) : accentCol)
        : (isLight ? D2D1::ColorF(0.95f, 0.95f, 0.96f, 1.0f) : D2D1::ColorF(0.18f, 0.18f, 0.20f, 1.0f));
    D2D1_COLOR_F borderCol = checked
        ? trackCol
        : (isLight ? D2D1::ColorF(0.48f, 0.49f, 0.52f, 1.0f) : D2D1::ColorF(0.62f, 0.63f, 0.66f, 1.0f));
    D2D1_COLOR_F thumbCol = checked
        ? (isLight ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f) : D2D1::ColorF(0.06f, 0.06f, 0.08f, 1.0f))
        : (isLight ? D2D1::ColorF(0.36f, 0.37f, 0.40f, 1.0f) : D2D1::ColorF(0.82f, 0.83f, 0.86f, 1.0f));

    ID2D1SolidColorBrush *pTr = nullptr, *pBd = nullptr, *pTh = nullptr;
    if (SUCCEEDED(pRT->CreateSolidColorBrush(trackCol, &pTr))) {
        pRT->FillRoundedRectangle(D2D1::RoundedRect(rc, r, r), pTr);
        pTr->Release();
    }
    if (!checked && SUCCEEDED(pRT->CreateSolidColorBrush(borderCol, &pBd))) {
        pRT->DrawRoundedRectangle(D2D1::RoundedRect(rc, r, r), pBd, DpiScaleF(1.2f, dpi));
        pBd->Release();
    }
    float thumbR = DpiScaleF(hovered ? 6.8f : 6.0f, dpi);
    float thumbCx = checked ? (rightX - r) : (leftX + r);
    if (SUCCEEDED(pRT->CreateSolidColorBrush(thumbCol, &pTh))) {
        pRT->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbCx, cy), thumbR, thumbR), pTh);
        pTh->Release();
    }
}

bool EnsureGraphicsAndIconsInitialized();
void DrawLayeredRunIcon(ID2D1RenderTarget* target, IWICImagingFactory* imaging, HICON icon,
                        const D2D1_RECT_F& bounds);

struct AliasSettingsStrings {
    const wchar_t* title;
    const wchar_t* description;
    const wchar_t* newAlias;
    const wchar_t* add;
    const wchar_t* edit;
    const wchar_t* save;
    const wchar_t* duplicate;
    const wchar_t* administrator;
    const wchar_t* remove;
    const wchar_t* keyword;
    const wchar_t* command;
    const wchar_t* elevate;
};

AliasSettingsStrings GetAliasSettingsStrings(const std::wstring& code) {
    if (code == L"pt") return {
        L"Comandos", L"Configure comandos personalizados para abrir programas e arquivos por nome curto", L"Novo comando", L"Adicionar",
        L"Editar comando", L"Salvar", L"Já existe um comando com esse nome", L"Executar como administrador",
        L"Remover", L"Nome curto", L"Comando ou caminho", L"Executar como administrador"
    };
    return {
        L"Commands", L"Set up custom commands to launch programs and files by short name", L"New command", L"Add",
        L"Edit command", L"Save", L"A command with this name already exists", L"Run as administrator",
        L"Remove", L"Short Name", L"Command or Path", L"Run as administrator"
    };
}

void DrawSettingsChoiceLabel(ID2D1RenderTarget* target, std::wstring_view label, IDWriteTextFormat* format,
                             const D2D1_RECT_F& bounds, ID2D1Brush* brush) {
    if (!format || !brush || label.empty() || bounds.right <= bounds.left || bounds.bottom <= bounds.top) return;
    winrt::com_ptr<IDWriteTextLayout> layout;
    if (FAILED(g_pDWriteFactory->CreateTextLayout(label.data(), static_cast<UINT32>(label.size()), format,
            bounds.right - bounds.left, bounds.bottom - bounds.top, layout.put()))) return;
    layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    winrt::com_ptr<IDWriteInlineObject> ellipsis;
    if (SUCCEEDED(g_pDWriteFactory->CreateEllipsisTrimmingSign(format, ellipsis.put()))) {
        const DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        layout->SetTrimming(&trimming, ellipsis.get());
    }
    DrawCenteredTextLayout(target, layout.get(), bounds, brush);
}


struct ExperimentalSettingsStrings {
    const wchar_t* tabTitle;
    const wchar_t* groupTitle;
    const wchar_t* macOsTitle;
    const wchar_t* macOsDesc;
    const wchar_t* macOsThemeTitle;
    const wchar_t* macOsThemeDesc;
    const wchar_t* macOsThemeDefault;
    const wchar_t* macOsThemeGlass;
    const wchar_t* glassSliderTitle;
    const wchar_t* glassSliderDesc;
    const wchar_t* fontTitle;
    const wchar_t* fontDesc;
    const wchar_t* fontWindows;
    const wchar_t* fontMacOs;
};

ExperimentalSettingsStrings GetExperimentalSettingsStrings(const std::wstring& rawLang) {
    const std::wstring code = ResolveEffectiveLanguageCode(rawLang);
    return {
        L"Experimental",
        L"macOS 27 UI & Typography",
        L"Switch to macOS 27 UI",
        L"Switch both Settings and Run dialog to full macOS 27 style with traffic lights and San Francisco font (restarts Run & Settings only)",
        L"macOS 27 Theme",
        L"Choose between macOS 27 Default and macOS 27 Liquid Glass",
        L"macOS 27 Default",
        L"macOS 27 Liquid Glass",
        L"Liquid Glass Clarity",
        L"Drag from 0 (Clear transparent glass) to 100 (Tinted higher contrast)",
        L"Interface Font",
        L"Choose Windows default (Segoe UI) or macOS default (San Francisco)",
        L"Windows Default (Segoe UI)",
        L"macOS Default (San Francisco)"
    };
}

constexpr int kExpMacOsToggleHit = 3500;
constexpr int kExpFontComboHit = 3501;
constexpr int kExpMacOsThemeHit = 3502;
constexpr int kMacOsCloseHit = 3510;
constexpr int kMacOsMinHit = 3511;
constexpr int kMacOsMaxHit = 3512;
constexpr UINT kRestartSettingsWindow = WM_APP + 12;


static void DrawMacOs27SpecularGlassRim(ID2D1RenderTarget* pRT, const D2D1_RECT_F& rc, float radius,
                                        float strokeWidth, bool isLight) {
    if (!pRT) return;
    // Authentic Apple Liquid Glass dual-angle Fresnel catchlight rim (bright top-left & bottom-right specular glints)
    D2D1_GRADIENT_STOP stops[5] = {
        { 0.00f, D2D1::ColorF(1.00f, 1.00f, 1.00f, isLight ? 0.96f : 0.84f) },
        { 0.26f, D2D1::ColorF(0.86f, 0.95f, 1.00f, isLight ? 0.34f : 0.20f) },
        { 0.52f, D2D1::ColorF(0.80f, 0.90f, 1.00f, isLight ? 0.16f : 0.08f) },
        { 0.78f, D2D1::ColorF(0.88f, 0.96f, 1.00f, isLight ? 0.36f : 0.22f) },
        { 1.00f, D2D1::ColorF(1.00f, 1.00f, 1.00f, isLight ? 0.88f : 0.68f) }
    };
    ID2D1GradientStopCollection* pStops = nullptr;
    if (SUCCEEDED(pRT->CreateGradientStopCollection(stops, 5, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &pStops)) && pStops) {
        ID2D1LinearGradientBrush* pGrad = nullptr;
        D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES gp = D2D1::LinearGradientBrushProperties(
            D2D1::Point2F(rc.left, rc.top), D2D1::Point2F(rc.right, rc.bottom));
        if (SUCCEEDED(pRT->CreateLinearGradientBrush(gp, pStops, &pGrad)) && pGrad) {
            pRT->DrawRoundedRectangle(D2D1::RoundedRect(rc, radius, radius), pGrad, strokeWidth);
            pGrad->Release();
        }
        pStops->Release();
    }
}

static void DrawMacOs27LiquidGlassPanel(ID2D1RenderTarget* pRT, const D2D1_RECT_F& rc, float radius,
                                        float strokeWidth, bool isLight, bool elevated = false, bool hovered = false) {
    if (!pRT || rc.right <= rc.left || rc.bottom <= rc.top) return;
    const D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(rc, radius, radius);
    // Layer 1: Ultra-sheer Apple Liquid Glass meniscus (crystal clear center = 0.01 alpha, luminous edge sheen only!)
    const float boost = hovered ? 1.65f : (elevated ? 1.15f : 1.0f);
    D2D1_GRADIENT_STOP volStops[4] = {
        { 0.00f, isLight ? D2D1::ColorF(1.00f, 1.00f, 1.00f, (std::min)(0.42f, 0.22f * boost))
                         : D2D1::ColorF(1.00f, 1.00f, 1.00f, (std::min)(0.22f, 0.11f * boost)) },
        { 0.16f, isLight ? D2D1::ColorF(1.00f, 1.00f, 1.00f, (std::min)(0.14f, 0.04f * boost))
                         : D2D1::ColorF(0.92f, 0.96f, 1.00f, (std::min)(0.08f, 0.015f * boost)) },
        { 0.84f, isLight ? D2D1::ColorF(1.00f, 1.00f, 1.00f, (std::min)(0.12f, 0.03f * boost))
                         : D2D1::ColorF(0.04f, 0.06f, 0.10f, (std::min)(0.10f, 0.02f * boost)) },
        { 1.00f, isLight ? D2D1::ColorF(1.00f, 1.00f, 1.00f, (std::min)(0.34f, 0.16f * boost))
                         : D2D1::ColorF(0.92f, 0.96f, 1.00f, (std::min)(0.18f, 0.08f * boost)) }
    };
    ID2D1GradientStopCollection* pVolStops = nullptr;
    if (SUCCEEDED(pRT->CreateGradientStopCollection(volStops, 4, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &pVolStops)) && pVolStops) {
        ID2D1LinearGradientBrush* pVolBr = nullptr;
        D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES gp = D2D1::LinearGradientBrushProperties(
            D2D1::Point2F(rc.left, rc.top), D2D1::Point2F(rc.left, rc.bottom));
        if (SUCCEEDED(pRT->CreateLinearGradientBrush(gp, pVolStops, &pVolBr)) && pVolBr) {
            pRT->FillRoundedRectangle(rr, pVolBr);
            pVolBr->Release();
        }
        pVolStops->Release();
    }
    // Layer 2: Crisp dual-angle Fresnel specular catchlight rim
    DrawMacOs27SpecularGlassRim(pRT, rc, radius, strokeWidth, isLight);
}
// Real per-pixel optical refraction + chromatic RGB dispersion for Apple macOS 27 Liquid Glass buttons & hover pills!
static void DrawMacOs27RefractiveGlassCapsule(ID2D1RenderTarget* pRT, const D2D1_RECT_F& rc, float radius,
                                              int wndX, int wndY, UINT dpi, bool isLight,
                                              bool hovered, bool pressed, D2D1_COLOR_F accentTint) {
    if (!pRT) return;
    const int bx0 = static_cast<int>(std::floor(rc.left));
    const int by0 = static_cast<int>(std::floor(rc.top));
    const int bw  = static_cast<int>(std::ceil(rc.right)) - bx0;
    const int bh  = static_cast<int>(std::ceil(rc.bottom)) - by0;
    if (bw <= 2 || bh <= 2 || bw > 1600 || bh > 200) return;

    const float cr = ClampCornerRadius(radius, static_cast<float>(bw), static_cast<float>(bh));
    const float halfW = bw * 0.5f;
    const float halfH = bh * 0.5f;
    const float qxMax = (std::max)(0.0f, halfW - cr);
    const float qyMax = (std::max)(0.0f, halfH - cr);
    const float scale = static_cast<float>(dpi) / 96.0f;
    const float bevelW = (std::min)(halfH * 0.62f, scale * (hovered ? 10.5f : 8.5f));
    const float maxDisp = scale * (pressed ? 7.0f : (hovered ? 12.5f : 9.5f));
    const float chromaShift = scale * (hovered ? 2.2f : 1.6f);
    const float zoom = pressed ? 1.06f : (hovered ? 1.15f : 1.10f);
    const float invZoomDelta = 1.0f - (1.0f / zoom);

    std::vector<DWORD> pixels((size_t)bw * (size_t)bh, 0);
    bool renderedOptics = false;
    {
        std::lock_guard<std::mutex> cacheLock(g_opticalCacheMutex);
        const PreblurredMonitorCache& mc = g_dlgMonitorBlurCache;
        if (!mc.crispRGB.empty() && mc.halfW > 0 && mc.halfH > 0) {
            renderedOptics = true;
            const int mw = mc.halfW;
            const int mh = mc.halfH;
            const DWORD* crisp = mc.crispRGB.data();
            const float baseHx = static_cast<float>(wndX + bx0 - mc.monX) * 0.5f;
            const float baseHy = static_cast<float>(wndY + by0 - mc.monY) * 0.5f;

            auto sampleHalf = [&](float fx, float fy) -> DWORD {
                int ix = std::clamp(static_cast<int>(std::round(fx)), 0, mw - 1);
                int iy = std::clamp(static_cast<int>(std::round(fy)), 0, mh - 1);
                return crisp[(size_t)iy * mw + ix];
            };

            const float tintA = accentTint.a;
            const float invTintA = 1.0f - tintA;
            const float tintR = accentTint.r * 255.0f * tintA;
            const float tintG = accentTint.g * 255.0f * tintA;
            const float tintB = accentTint.b * 255.0f * tintA;

            for (int y = 0; y < bh; ++y) {
                float dy = (y + 0.5f) - halfH;
                float ay = fabsf(dy) - qyMax;
                DWORD* dstRow = &pixels[(size_t)y * bw];
                for (int x = 0; x < bw; ++x) {
                    float dx = (x + 0.5f) - halfW;
                    float ax = fabsf(dx) - qxMax;
                    float ox = (std::max)(ax, 0.0f);
                    float oy = (std::max)(ay, 0.0f);
                    float outD = sqrtf(ox * ox + oy * oy);
                    float inD  = (std::min)((std::max)(ax, ay), 0.0f);
                    float sdf  = outD + inD - cr;
                    if (sdf >= 0.75f) continue;

                    float cov = std::clamp(0.75f - sdf, 0.0f, 1.0f);
                    float distFromEdge = (std::max)(0.0f, -sdf);

                    // Outward surface normal for curved bevel refraction
                    float nx = 0.0f, ny = 0.0f;
                    if (outD > 0.001f) {
                        nx = (dx >= 0.0f ? 1.0f : -1.0f) * (ox / outD);
                        ny = (dy >= 0.0f ? 1.0f : -1.0f) * (oy / outD);
                    } else if (ax > ay) {
                        nx = (dx >= 0.0f ? 1.0f : -1.0f);
                    } else {
                        ny = (dy >= 0.0f ? 1.0f : -1.0f);
                    }

                    // Lens magnification + Snell's-law perimeter bend
                    float shiftX = -dx * invZoomDelta;
                    float shiftY = -dy * invZoomDelta;
                    float edgeT = 0.0f;
                    if (distFromEdge < bevelW && bevelW > 0.1f) {
                        edgeT = 1.0f - (distFromEdge / bevelW);
                        float bend = edgeT * edgeT * maxDisp;
                        shiftX -= nx * bend;
                        shiftY -= ny * bend;
                    }

                    float sx = baseHx + (x + 0.5f + shiftX) * 0.5f;
                    float sy = baseHy + (y + 0.5f + shiftY) * 0.5f;

                    // Chromatic RGB dispersion along the curved bevel (prismatic glass edge!)
                    float dispC = edgeT * edgeT * chromaShift * 0.5f;
                    DWORD pR = sampleHalf(sx + nx * dispC, sy + ny * dispC);
                    DWORD pG = sampleHalf(sx, sy);
                    DWORD pB = sampleHalf(sx - nx * dispC, sy - ny * dispC);

                    float r = static_cast<float>((pR >> 16) & 0xFF);
                    float g = static_cast<float>((pG >> 8)  & 0xFF);
                    float b = static_cast<float>( pB        & 0xFF);

                    // Subtle glass vibrancy + optional accent infusion (for Run button)
                    float luma = 0.299f * r + 0.587f * g + 0.114f * b;
                    const float sat = hovered ? 1.32f : 1.22f;
                    r = std::clamp(luma + (r - luma) * sat, 0.0f, 255.0f);
                    g = std::clamp(luma + (g - luma) * sat, 0.0f, 255.0f);
                    b = std::clamp(luma + (b - luma) * sat, 0.0f, 255.0f);

                    if (tintA > 0.001f) {
                        r = r * invTintA + tintR;
                        g = g * invTintA + tintG;
                        b = b * invTintA + tintB;
                    }

                    // Specular Fresnel highlight along top-left & bottom-right bevel + luminous top meniscus
                    float diagDot = (-nx * 0.707f - ny * 0.707f);
                    float spec = 0.0f;
                    if (edgeT > 0.0f) {
                        float rimHighlight = (std::max)(0.0f, diagDot) * 0.55f + (std::max)(0.0f, -diagDot) * 0.30f;
                        spec = edgeT * edgeT * (hovered ? 1.35f : 1.0f) * (isLight ? 140.0f : 120.0f) * (0.28f + rimHighlight);
                    }
                    // Soft top glass sheen
                    float topFade = (std::max)(0.0f, 1.0f - (static_cast<float>(y) / (bh * 0.42f)));
                    spec += topFade * topFade * (hovered ? 38.0f : 22.0f);

                    r = std::clamp(r + spec, 0.0f, 255.0f);
                    g = std::clamp(g + spec, 0.0f, 255.0f);
                    b = std::clamp(b + spec * 1.04f, 0.0f, 255.0f);

                    uint32_t a = static_cast<uint32_t>(std::lround(cov * 255.0f));
                    uint32_t pr = static_cast<uint32_t>(std::lround(r * cov));
                    uint32_t pg = static_cast<uint32_t>(std::lround(g * cov));
                    uint32_t pb = static_cast<uint32_t>(std::lround(b * cov));
                    dstRow[x] = (a << 24) | (pr << 16) | (pg << 8) | pb;
                }
            }
        }
    }

    if (renderedOptics) {
        ID2D1Bitmap* pCapBmp = nullptr;
        D2D1_BITMAP_PROPERTIES bmpProps = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (SUCCEEDED(pRT->CreateBitmap(D2D1::SizeU((UINT32)bw, (UINT32)bh), pixels.data(), (UINT32)(bw * 4), bmpProps, &pCapBmp)) && pCapBmp) {
            pRT->DrawBitmap(pCapBmp, D2D1::RectF((float)bx0, (float)by0, (float)(bx0 + bw), (float)(by0 + bh)),
                            1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            pCapBmp->Release();
        }
    }
    // Finish with crisp dual-angle Fresnel catchlight rim
    DrawMacOs27SpecularGlassRim(pRT, rc, cr, DpiScaleF(pressed ? 1.6f : (hovered ? 1.45f : 1.15f), dpi), isLight);
}


void PaintWin11SettingsWindow(HWND hWnd, Win11SettingsState* st) {
    if (!hWnd) return;
    PAINTSTRUCT ps = {};
    HDC hdc = BeginPaint(hWnd, &ps);
    RECT rcClient = {};
    GetClientRect(hWnd, &rcClient);
    int w = rcClient.right - rcClient.left;
    int h = rcClient.bottom - rcClient.top;
    if (!st || w <= 0 || h <= 0) {
        EndPaint(hWnd, &ps);
        return;
    }

    if (!g_pD2DFactory || !g_pDWriteFactory) {
        EnsureGraphicsAndIconsInitialized();
    }
    if (!g_pD2DFactory || !g_pDWriteFactory) {
        HBRUSH hFallback = CreateSolidBrush(st->isLight ? RGB(243, 244, 247) : RGB(32, 32, 34));
        FillRect(hdc, &rcClient, hFallback);
        DeleteObject(hFallback);
        EndPaint(hWnd, &ps);
        return;
    }

    D2D1_SIZE_U sz = D2D1::SizeU(static_cast<UINT32>(w), static_cast<UINT32>(h));
    if (!st->pHwndRT) {
        D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            96.0f, 96.0f);
        D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps = D2D1::HwndRenderTargetProperties(
            hWnd, sz, D2D1_PRESENT_OPTIONS_IMMEDIATELY);
        if (FAILED(g_pD2DFactory->CreateHwndRenderTarget(rtProps, hwndProps, &st->pHwndRT))) {
            st->pHwndRT = nullptr;
        }
    } else {
        D2D1_SIZE_U curSz = st->pHwndRT->GetPixelSize();
        if (curSz.width != sz.width || curSz.height != sz.height) {
            st->pHwndRT->Resize(sz);
        }
    }

    ID2D1HwndRenderTarget* pRT = st->pHwndRT;
    if (pRT) {
        pRT->BeginDraw();
        pRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        pRT->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);

        UINT dpi = st->dpi;
        auto S = [&](float v) { return DpiScaleF(v, dpi); };
        bool isLight = st->isLight;
        SettingsLocalizedStrings ls = GetSettingsLocalizedStrings(st->settings.language);
        const auto& displaySettings = GetRunDisplaySettingStrings(st->settings.language);

        const bool macOsUi = st->settings.macOsUi;
        const bool macOsGlass = false; // Settings window uses lightweight macOS frosted blur; Liquid Glass applies to Run dialog
        const auto [colBg, colSide, colCard, colCardHover, colBorder, colDivider, colText, colSub, colAccent, colNavSel, colCtlBg, colChipSel] = GetSettingsPalette(isLight, macOsUi, macOsGlass);

        if (macOsGlass) {
            pRT->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
            // Real-time Apple Liquid Glass optical refraction of the live desktop behind the Settings window!
            DrawOpticalLiquidGlassBackdrop(pRT, hWnd, w, h, 0, 0, dpi, -95, isLight, true,
                                           -999999, -999999, false, 0, 0, S(8.0f), true);
            // Ultra-light veil (4% alpha) so desktop shines crystal-clear through macOS 27 Liquid Glass
            ID2D1SolidColorBrush* pVeil = nullptr;
            D2D1_COLOR_F veilCol = isLight
                ? D2D1::ColorF(1.00f, 1.00f, 1.00f, 0.04f)
                : D2D1::ColorF(0.03f, 0.04f, 0.08f, 0.06f);
            if (SUCCEEDED(pRT->CreateSolidColorBrush(veilCol, &pVeil)) && pVeil) {
                pRT->FillRectangle(D2D1::RectF(0, 0, (float)w, (float)h), pVeil);
                pVeil->Release();
            }
        } else {
            pRT->Clear(colBg);
        }

        ID2D1SolidColorBrush *pBrSide = nullptr, *pBrCard = nullptr, *pBrCardHov = nullptr, *pBrBorder = nullptr, *pBrDiv = nullptr;
        ID2D1SolidColorBrush *pBrText = nullptr, *pBrSub = nullptr, *pBrAccent = nullptr, *pBrNavSel = nullptr;
        ID2D1SolidColorBrush *pBrCtlBg = nullptr, *pBrChipSel = nullptr;
        pRT->CreateSolidColorBrush(colSide, &pBrSide);
        pRT->CreateSolidColorBrush(colCard, &pBrCard);
        pRT->CreateSolidColorBrush(colCardHover, &pBrCardHov);
        pRT->CreateSolidColorBrush(colBorder, &pBrBorder);
        pRT->CreateSolidColorBrush(colDivider, &pBrDiv);
        pRT->CreateSolidColorBrush(colText, &pBrText);
        pRT->CreateSolidColorBrush(colSub, &pBrSub);
        pRT->CreateSolidColorBrush(colAccent, &pBrAccent);
        pRT->CreateSolidColorBrush(colNavSel, &pBrNavSel);
        pRT->CreateSolidColorBrush(colCtlBg, &pBrCtlBg);
        pRT->CreateSolidColorBrush(colChipSel, &pBrChipSel);

        const wchar_t* fontName = GetPreferredFluentFontFamily();
        IDWriteTextFormat* pFmtHeader = nullptr;
        IDWriteTextFormat *pFmtNav = nullptr, *pFmtCtl = nullptr, *pFmtRight = nullptr, *pFmtGlyph = nullptr;
        g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(24.0f), L"", &pFmtHeader);
        g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_REGULAR,   DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(SettingsStyle::labelSize), L"", &pFmtNav);
        g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_REGULAR,   DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(SettingsStyle::controlTextSize), L"", &pFmtCtl);
        g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_REGULAR,   DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(13.0f), L"", &pFmtRight);
        const wchar_t* iconFont = GetWindowsIconFontFamily();
        g_pDWriteFactory->CreateTextFormat(iconFont, nullptr, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(16.0f), L"", &pFmtGlyph);
        if (pFmtNav)   pFmtNav->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        if (pFmtCtl)   {
            pFmtCtl->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            pFmtCtl->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            pFmtCtl->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            IDWriteInlineObject* pCtlEllipsis = nullptr;
            if (SUCCEEDED(g_pDWriteFactory->CreateEllipsisTrimmingSign(pFmtCtl, &pCtlEllipsis)) && pCtlEllipsis) {
                DWRITE_TRIMMING trim = { DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
                pFmtCtl->SetTrimming(&trim, pCtlEllipsis);
                pCtlEllipsis->Release();
            }
        }
        if (pFmtRight) { pFmtRight->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING); pFmtRight->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        if (pFmtGlyph) { pFmtGlyph->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); pFmtGlyph->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        winrt::com_ptr<IDWriteTextFormat> descriptionFormat;
        g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_REGULAR,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(SettingsStyle::descriptionSize), L"", descriptionFormat.put());
        const bool rtl = IsRtlUiLanguage(st->settings.language);
        if (rtl) {
            for (auto* format : {pFmtHeader, pFmtNav, pFmtCtl, descriptionFormat.get()}) {
                if (format) format->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
            }
        }
        winrt::com_ptr<IDWriteTextFormat> colorModeFormat;
        if (st->activeTab == 0 &&
            SUCCEEDED(g_pDWriteFactory->CreateTextFormat(L"Segoe UI Symbol", nullptr,
                DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                S(22.0f), L"", colorModeFormat.put()))) {
            colorModeFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            colorModeFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
        auto drawSettingsGlyph = [&](const wchar_t* glyph, const D2D1_RECT_F& rect, ID2D1Brush* brush,
                                     bool rotate = false) {
            auto* format = *glyph == kColorModeSettingsGlyph[0] ? colorModeFormat.get() : pFmtGlyph;
            if (!rotate) {
                DrawCenteredText(pRT, glyph, 1, format, rect, brush);
                return;
            }
            D2D1::Matrix3x2F transform;
            pRT->GetTransform(&transform);
            const auto center = D2D1::Point2F((rect.left + rect.right) * 0.5f, (rect.top + rect.bottom) * 0.5f);
            pRT->SetTransform(D2D1::Matrix3x2F::Rotation(180.0f, center) * transform);
            DrawCenteredText(pRT, glyph, 1, format, rect, brush);
            pRT->SetTransform(transform);
        };

        st->hits.clear();
        RECT hitClip = rcClient;
        auto addHit = [&](int id, const D2D1_RECT_F& r, const std::wstring& sv = L"", int iv = 0) {
            RECT ri = { (LONG)r.left, (LONG)r.top, (LONG)r.right, (LONG)r.bottom };
            RECT clipped{};
            if (IntersectRect(&clipped, &ri, &hitClip)) st->hits.push_back({id, clipped, sv, iv});
            return clipped;
        };

        auto drawCardText = [&](const D2D1_RECT_F& bounds, std::wstring_view title, std::wstring_view description,
                                bool fixedDescriptionOrder = false) {
            if (!pFmtNav || bounds.right <= bounds.left || bounds.bottom <= bounds.top ||
                bounds.bottom <= 0.0f || bounds.top >= static_cast<float>(h)) return;
            const float titleHeight = S(SettingsStyle::titleBandHeight);
            const float descriptionSpace = bounds.bottom - bounds.top - titleHeight;
            winrt::com_ptr<IDWriteTextLayout> descriptionLayout;
            DWRITE_TEXT_METRICS metrics{};
            if (descriptionFormat && !description.empty() && descriptionSpace > 0 &&
                SUCCEEDED(g_pDWriteFactory->CreateTextLayout(description.data(), static_cast<UINT32>(description.size()),
                    descriptionFormat.get(), bounds.right - bounds.left, descriptionSpace, descriptionLayout.put()))) {
                if (rtl && fixedDescriptionOrder) {
                    descriptionLayout->SetReadingDirection(DWRITE_READING_DIRECTION_LEFT_TO_RIGHT);
                    descriptionLayout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                }
            }
            if (descriptionLayout && SUCCEEDED(descriptionLayout->GetMetrics(&metrics))) {
                const float descriptionHeight = (std::min)(metrics.height, descriptionSpace);
                const auto textBand = CenterVertically(bounds, titleHeight + descriptionHeight);
                const auto titleBand = D2D1::RectF(textBand.left, textBand.top, textBand.right, textBand.top + titleHeight);
                DrawCenteredText(pRT, title.data(), static_cast<UINT32>(title.size()), pFmtNav, titleBand, pBrText);
                pRT->DrawTextLayout(D2D1::Point2F(textBand.left, titleBand.bottom), descriptionLayout.get(), pBrSub,
                                    D2D1_DRAW_TEXT_OPTIONS_CLIP);
            } else {
                DrawCenteredText(pRT, title.data(), static_cast<UINT32>(title.size()), pFmtNav, bounds, pBrText);
            }
        };

        // 1. Left Navigation Sidebar (Win11 Fluent Acrylic or macOS Tahoe floating glass sidebar)
        const float sideW = S(w < S(SettingsStyle::windowWidth - 24)
            ? SettingsStyle::compactSidebarWidth : SettingsStyle::sidebarWidth);
        if (macOsUi) {
            // Outer rim matches Windows 11 DWMWCP_ROUND (8 DIP) pixel-for-pixel so corners align seamlessly
            D2D1_RECT_F rOuter = D2D1::RectF(0.5f, 0.5f, (float)w - 0.5f, (float)h - 0.5f);
            if (macOsGlass) {
                DrawMacOs27SpecularGlassRim(pRT, rOuter, S(8.0f), S(1.25f), isLight);
            } else {
                pRT->DrawRoundedRectangle(D2D1::RoundedRect(rOuter, S(8.0f), S(8.0f)), pBrBorder, 1.0f);
            }
            D2D1_RECT_F rSidePanel = D2D1::RectF(S(10), S(10), sideW - S(6), (float)h - S(10));
            if (macOsGlass) {
                DrawMacOs27LiquidGlassPanel(pRT, rSidePanel, S(16), S(1.25f), isLight, true, false);
            } else {
                D2D1_ROUNDED_RECT rrSide = D2D1::RoundedRect(rSidePanel, S(14), S(14));
                pRT->FillRoundedRectangle(rrSide, pBrSide);
                pRT->DrawRoundedRectangle(rrSide, pBrBorder, 1.0f);
            }
            // macOS traffic-light window controls (Close, Minimize, Green)
            const float dotY = S(24.0f);
            const float dotR = S(5.5f);
            const float dotX0 = S(26.0f);
            const float dotGap = S(18.0f);
            const D2D1_COLOR_F dotCols[3] = {
                D2D1::ColorF(1.000f, 0.373f, 0.337f, 1.0f), // Red
                D2D1::ColorF(1.000f, 0.741f, 0.180f, 1.0f), // Yellow
                D2D1::ColorF(0.153f, 0.788f, 0.247f, 1.0f)  // Green
            };
            const bool trafficHov = (st->hoveredId == kMacOsCloseHit || st->hoveredId == kMacOsMinHit || st->hoveredId == kMacOsMaxHit);
            ID2D1SolidColorBrush* pDotGlyphBr = nullptr;
            if (trafficHov) {
                pRT->CreateSolidColorBrush(D2D1::ColorF(0.14f, 0.08f, 0.06f, 0.88f), &pDotGlyphBr);
            }
            const float gh = S(2.8f);
            const float gw = S(1.35f);
            for (int d = 0; d < 3; ++d) {
                float cx = dotX0 + d * dotGap;
                ID2D1SolidColorBrush* pDotBr = nullptr;
                if (SUCCEEDED(pRT->CreateSolidColorBrush(dotCols[d], &pDotBr))) {
                    pRT->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, dotY), dotR, dotR), pDotBr);
                    pDotBr->Release();
                }
                if (pDotGlyphBr) {
                    if (d == 0) { // ×
                        pRT->DrawLine(D2D1::Point2F(cx - gh, dotY - gh), D2D1::Point2F(cx + gh, dotY + gh), pDotGlyphBr, gw);
                        pRT->DrawLine(D2D1::Point2F(cx + gh, dotY - gh), D2D1::Point2F(cx - gh, dotY + gh), pDotGlyphBr, gw);
                    } else if (d == 1) { // −
                        pRT->DrawLine(D2D1::Point2F(cx - gh, dotY), D2D1::Point2F(cx + gh, dotY), pDotGlyphBr, gw);
                    } else { // +
                        pRT->DrawLine(D2D1::Point2F(cx - gh, dotY), D2D1::Point2F(cx + gh, dotY), pDotGlyphBr, gw);
                        pRT->DrawLine(D2D1::Point2F(cx, dotY - gh), D2D1::Point2F(cx, dotY + gh), pDotGlyphBr, gw);
                    }
                }
                if (d == 0) addHit(kMacOsCloseHit, D2D1::RectF(cx - S(8), dotY - S(8), cx + S(8), dotY + S(8)));
                if (d == 1) addHit(kMacOsMinHit,   D2D1::RectF(cx - S(8), dotY - S(8), cx + S(8), dotY + S(8)));
                if (d == 2) addHit(kMacOsMaxHit,   D2D1::RectF(cx - S(8), dotY - S(8), cx + S(8), dotY + S(8)));
            }
            if (pDotGlyphBr) pDotGlyphBr->Release();
        } else {
            pRT->FillRectangle(D2D1::RectF(0, 0, sideW, (float)h), pBrSide);
            pRT->DrawLine(D2D1::Point2F(sideW, 0.0f), D2D1::Point2F(sideW, (float)h), pBrDiv, 1.0f);
        }

        // App Header Badge on Sidebar
        {
            const float badgeTop = macOsUi ? S(44) : S(16);
            D2D1_RECT_F rBadge = D2D1::RectF(S(18), badgeTop, S(56), badgeTop + S(38));
            pRT->FillRoundedRectangle(D2D1::RoundedRect(rBadge, S(19), S(19)), pBrChipSel);
            winrt::com_ptr<IWICImagingFactory> imaging;
            if (st->hAppIcon && SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                    CLSCTX_INPROC_SERVER, IID_PPV_ARGS(imaging.put())))) {
                const float size = S(kSettingsEmblemSize);
                const float x = (rBadge.left + rBadge.right - size) * 0.5f;
                const float y = (rBadge.top + rBadge.bottom - size) * 0.5f;
                DrawLayeredRunIcon(pRT, imaging.get(), st->hAppIcon, D2D1::RectF(x, y, x + size, y + size));
            } else {
                drawSettingsGlyph(L"\uE756", rBadge, pBrAccent);
            }
            drawCardText(D2D1::RectF(S(64), rBadge.top, sideW - S(10), rBadge.bottom),
                         L"Modern Run", kSettingsVersion, true);
        }

        struct NavDef { int tab; const wchar_t* glyph; const wchar_t* label; };
        const auto languageCode = ResolveEffectiveLanguageCode(st->settings.language);
        const auto aliases = GetAliasSettingsStrings(languageCode);
        const auto expStrings = GetExperimentalSettingsStrings(st->settings.language);
        const auto& optionDetails = GetSettingsOptionDetails(st->settings.language);
        NavDef kNavs[] = {
            { 0, L"\uE790", ls.nav0 },
            { 1, L"\uE740", ls.nav1 },
            { 2, L"\uE81C", displaySettings.behavior },
            { 3, L"\uE8AC", aliases.title },
            { 4, L"\uF2B7", ls.nav3 },
            { 5, L"\uE9D9", expStrings.tabTitle }
        };
        float navY = macOsUi ? S(96.0f) : S(76.0f);
        const float navLeft = macOsUi ? S(18.0f) : S(12.0f);
        const float navRight = macOsUi ? (sideW - S(14.0f)) : (sideW - S(12.0f));
        const float navRad = macOsGlass ? S(19.0f) : (macOsUi ? S(9.0f) : S(6.0f));
        for (const auto& nv : kNavs) {
            D2D1_RECT_F rNav = D2D1::RectF(navLeft, navY, navRight, navY + S(38));
            int navId = 1000 + nv.tab;
            bool sel = (st->activeTab == nv.tab);
            bool hov = (st->hoveredId == navId);
            if (macOsGlass && (sel || hov)) {
                DrawMacOs27LiquidGlassPanel(pRT, rNav, navRad, S(1.1f), isLight, sel, hov);
                if (sel) {
                    pRT->FillRoundedRectangle(D2D1::RoundedRect(rNav, navRad, navRad), pBrNavSel);
                }
            } else if (sel || hov) {
                pRT->FillRoundedRectangle(D2D1::RoundedRect(rNav, navRad, navRad), sel ? pBrNavSel : pBrCardHov);
            }
            if (sel && !macOsUi) {
                pRT->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(rNav.left + S(1), rNav.top + S(10), rNav.left + S(4), rNav.bottom - S(10)), S(1.5f), S(1.5f)), pBrAccent);
            }
            drawSettingsGlyph(nv.glyph, D2D1::RectF(rNav.left + S(10), rNav.top, rNav.left + S(38), rNav.bottom),
                              sel ? pBrAccent : pBrSub);
            const wchar_t* lbl = nv.label;
            if (pFmtNav) {
                DrawCenteredText(pRT, lbl, (UINT32)wcslen(lbl), pFmtNav, D2D1::RectF(rNav.left + S(44), rNav.top, rNav.right - S(8), rNav.bottom), pBrText);
            }
            addHit(navId, rNav, L"", nv.tab);
            navY += S(42.0f);
        }

        const float contentX = sideW + S(SettingsStyle::pageInset);
        const float contentRight = w - S(SettingsStyle::pageInset);
        const float contentTop = S(SettingsStyle::headingHeight);
        const bool commandsPage = st->activeTab == 3;
        const float footer = commandsPage ? S(SettingsStyle::floatingButtonSize + 2 * SettingsStyle::floatingButtonInset) : 0;
        const float contentBottom = (std::max)(contentTop, h - footer);
        const wchar_t* pageTitle = kNavs[st->activeTab].label;
        if (pFmtHeader && pBrText) {
            DrawCenteredText(pRT, pageTitle, static_cast<UINT32>(wcslen(pageTitle)), pFmtHeader,
                D2D1::RectF(contentX, 0, contentRight, contentTop), pBrText);
        }
        hitClip = {static_cast<LONG>(sideW), static_cast<LONG>(contentTop), w, static_cast<LONG>(contentBottom)};
        pRT->PushAxisAlignedClip(D2D1::RectF(sideW, contentTop, static_cast<float>(w), contentBottom),
                                 D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        float curY = contentTop + S(1) - st->scrollY;

        const float rowHeight = S(SettingsStyle::rowHeight);
        const float cardInset = S(kSettingsCardInset);
        const float controlHeight = S(kSettingsControlHeight);
        const float controlGap = S(SettingsStyle::controlGap);
        std::vector<Win11SettingsState::ActionTooltip> actionTooltips;
        auto controlRect = [&](float left, float right, float top, float height) {
            return CenterVertically(D2D1::RectF(left, top, right, top + height), controlHeight);
        };
        auto settingsControl = [&](const D2D1_RECT_F& card, float top, float height) {
            const float right = card.right - cardInset;
            return controlRect(right - S(SettingsStyle::controlWidth), right, top, height);
        };
        auto drawControl = [&](const D2D1_RECT_F& rect, int id, bool selected = false) {
            const float cRad = macOsGlass ? ((rect.bottom - rect.top) * 0.5f) : S(SettingsStyle::controlRadius);
            const auto corners = D2D1::RoundedRect(rect, cRad, cRad);
            if (macOsGlass) {
                DrawMacOs27LiquidGlassPanel(pRT, rect, cRad, S(1.1f), isLight, selected, st->hoveredId == id);
                if (selected) pRT->FillRoundedRectangle(corners, pBrChipSel);
            } else {
                pRT->FillRoundedRectangle(corners, selected ? pBrChipSel : (st->hoveredId == id ? pBrCardHov : pBrCtlBg));
                pRT->DrawRoundedRectangle(corners, selected ? pBrAccent : pBrBorder, 1.0f);
            }
        };
        auto drawIconButton = [&](const D2D1_RECT_F& rect, int id, const wchar_t* glyph,
                                  const wchar_t* tooltip, bool selected = false, int index = 0) {
            drawControl(rect, id, selected);
            drawSettingsGlyph(glyph, rect, selected ? pBrAccent : pBrText);
            const RECT hit = addHit(id, rect, L"", index);
            if (!IsRectEmpty(&hit)) actionTooltips.push_back({static_cast<UINT_PTR>(id), hit, tooltip});
        };

        const float itemCardRad = macOsUi ? S(11.0f) : S(6.5f);
        auto drawSettingRowHeader = [&](const D2D1_RECT_F& card, float top, float height,
                                        const wchar_t* glyph, const wchar_t* title, const wchar_t* description,
                                        ID2D1Brush* iconBrush, bool rotateGlyph = false) {
            // Individual Win11 / macOS Settings card per row (Hình 7 grouped card layout)
            D2D1_RECT_F rcItem = D2D1::RectF(card.left, top + S(2.5f), card.right, top + height - S(2.5f));
            if (macOsGlass) {
                DrawMacOs27LiquidGlassPanel(pRT, rcItem, S(14.0f), S(1.15f), isLight, false, false);
            } else {
                D2D1_ROUNDED_RECT rrItem = D2D1::RoundedRect(rcItem, itemCardRad, itemCardRad);
                pRT->FillRoundedRectangle(rrItem, pBrCard);
                pRT->DrawRoundedRectangle(rrItem, pBrBorder, 1.0f);
            }
            const float iconLeft = card.left + cardInset;
            drawSettingsGlyph(glyph, D2D1::RectF(iconLeft, top, iconLeft + controlHeight, top + height), iconBrush, rotateGlyph);
            const float textRight = settingsControl(card, top, height).left - S(SettingsStyle::textGap);
            drawCardText(D2D1::RectF(iconLeft + controlHeight + S(SettingsStyle::textGap),
                                    top + S(SettingsStyle::textInset), textRight, top + height - S(SettingsStyle::textInset)),
                         title, description ? std::wstring_view(description) : std::wstring_view{});
        };

        struct GroupCard { D2D1_RECT_F rect; float rowsTop; bool expanded; };
        auto beginGroupCard = [&](SettingsGroup group, const wchar_t* title, const wchar_t* description, float bodyHeight) {
            const auto index = static_cast<size_t>(group);
            const int id = kSettingsGroupHitBase + static_cast<int>(index);
            const bool expanded = !st->collapsedGroups[index];
            const float headerH = S(36.0f);
            const float rowsTop = curY + headerH;
            const auto rect = D2D1::RectF(contentX, curY, contentRight, rowsTop + (expanded ? bodyHeight : 0));
            const auto header = D2D1::RectF(rect.left, rect.top, rect.right, rowsTop);
            if (bodyHeight > 0) {
                const auto button = controlRect(header.right - controlHeight, header.right, header.top, headerH);
                if (st->hoveredId == id) drawControl(button, id);
                drawSettingsGlyph(expanded ? L"\uE70E" : L"\uE70D", button, pBrSub);
                addHit(id, header);
            }
            // Clean floating section heading on translucent backdrop (Windows 11 Settings style, Hình 7)
            IDWriteTextFormat* pFmtSec = nullptr;
            if (SUCCEEDED(g_pDWriteFactory->CreateTextFormat(fontName, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                    DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, S(14.5f), L"", &pFmtSec)) && pFmtSec) {
                pFmtSec->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                if (rtl) pFmtSec->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
                DrawCenteredText(pRT, title, static_cast<UINT32>(wcslen(title)), pFmtSec,
                    D2D1::RectF(rect.left + S(4), rect.top, rect.right - controlHeight - controlGap, rowsTop), pBrText);
                pFmtSec->Release();
            }
            (void)description;
            curY = rect.bottom + S(SettingsStyle::groupGap + 6);
            return GroupCard{rect, rowsTop, expanded};
        };

        auto drawToggleRowInGroup = [&](const D2D1_RECT_F& grpRc, float rowTop, float rowH, int id,
                                        const wchar_t* glyph, const wchar_t* title, const wchar_t* desc,
                                        bool checked, bool amber = false) {
            D2D1_RECT_F rRow = D2D1::RectF(grpRc.left + 1.0f, rowTop + 1.0f, grpRc.right - 1.0f, rowTop + rowH - 1.0f);
            bool hov = (st->hoveredId == id);
            if (hov) {
                const auto highlight = D2D1::RectF(grpRc.left + S(2), rowTop + S(2), grpRc.right - S(2), rowTop + rowH - S(2));
                pRT->FillRoundedRectangle(D2D1::RoundedRect(highlight,
                    S(SettingsStyle::controlRadius), S(SettingsStyle::controlRadius)), pBrCardHov);
            }
            float cy = rowTop + rowH * 0.5f;
            drawSettingRowHeader(grpRc, rowTop, rowH, glyph, title, desc, pBrSub);
            const wchar_t* stateTxt = checked ? ls.on : ls.off;
            if (pFmtRight) {
                DrawCenteredText(pRT, stateTxt, (UINT32)wcslen(stateTxt), pFmtRight,
                              D2D1::RectF(settingsControl(grpRc, rowTop, rowH).left, rowTop,
                                          grpRc.right - cardInset - S(SettingsStyle::toggleWidth) - controlGap, rowTop + rowH), pBrText);
            }
            DrawWin11NativeToggle(pRT, grpRc.right - cardInset, cy, dpi, checked, isLight, hov, colAccent, amber);
            addHit(id, rRow);
        };

        auto drawDropdownRowInGroup = [&](const D2D1_RECT_F& grpRc, float rowTop, float rowH, int id,
                                          const wchar_t* glyph, const wchar_t* title, const wchar_t* desc,
                                          const std::wstring& curValueLabel) {
            drawSettingRowHeader(grpRc, rowTop, rowH, glyph, title, desc, pBrSub);
            const auto rcCombo = settingsControl(grpRc, rowTop, rowH);
            drawControl(rcCombo, id);
            DrawSettingsChoiceLabel(pRT, curValueLabel, pFmtNav,
                D2D1::RectF(rcCombo.left + S(12), rcCombo.top, rcCombo.right - S(28), rcCombo.bottom), pBrText);
            drawSettingsGlyph(L"\uE70D", D2D1::RectF(rcCombo.right - S(26), rcCombo.top, rcCombo.right - S(6), rcCombo.bottom), pBrSub);
            addHit(id, rcCombo);
        };

        auto drawColorRowInGroup = [&](const D2D1_RECT_F& grpRc, float rowTop, float rowH, int pickId, int resetId,
                                       const wchar_t* glyph, const wchar_t* title, const wchar_t* desc, const std::wstring& hexVal) {
            drawSettingRowHeader(grpRc, rowTop, rowH, glyph, title, desc, pBrSub);
            const auto controls = settingsControl(grpRc, rowTop, rowH);
            const auto rcReset = controlRect(controls.right - controlHeight, controls.right, rowTop, rowH);
            const auto rcPick = controlRect(controls.left, rcReset.left - controlGap, rowTop, rowH);
            drawIconButton(rcReset, resetId, L"\uE894", ls.defBtn);
            drawControl(rcPick, pickId);
            COLORREF parsedRgb = 0;
            if (!hexVal.empty() && TryParseHexColor(hexVal, &parsedRgb)) {
                ID2D1SolidColorBrush* pSw = nullptr;
                if (SUCCEEDED(pRT->CreateSolidColorBrush(
                        D2D1::ColorF(GetRValue(parsedRgb)/255.0f, GetGValue(parsedRgb)/255.0f, GetBValue(parsedRgb)/255.0f, 1.0f), &pSw))) {
                    D2D1_RECT_F rcSw = D2D1::RectF(rcPick.left + S(8), rcPick.top + S(6), rcPick.left + S(24), rcPick.bottom - S(6));
                    pRT->FillRoundedRectangle(D2D1::RoundedRect(rcSw, S(3), S(3)), pSw);
                    pRT->DrawRoundedRectangle(D2D1::RoundedRect(rcSw, S(3), S(3)), pBrBorder, 1.0f);
                    pSw->Release();
                }
                if (pFmtCtl) DrawCenteredText(pRT, hexVal.c_str(), (UINT32)hexVal.size(), pFmtCtl, D2D1::RectF(rcPick.left + S(26), rcPick.top, rcPick.right - S(4), rcPick.bottom), pBrText);
            } else {
                const wchar_t* pkTxt = ls.pickColor;
                if (pFmtCtl) DrawCenteredText(pRT, pkTxt, (UINT32)wcslen(pkTxt), pFmtCtl, rcPick, pBrText);
            }
            addHit(pickId, rcPick);
        };

        auto drawStepperRowInGroup = [&](const D2D1_RECT_F& grpRc, float rowTop, float rowH, int minusId, int plusId, int resetId,
                                         const wchar_t* glyph, const wchar_t* title, const wchar_t* desc,
                                         const std::wstring& valStr, bool rotateGlyph = false) {
            drawSettingRowHeader(grpRc, rowTop, rowH, glyph, title, desc, pBrSub, rotateGlyph);
            const auto controls = settingsControl(grpRc, rowTop, rowH);
            const auto rcReset = controlRect(controls.right - controlHeight, controls.right, rowTop, rowH);
            const auto rcPlus = controlRect(rcReset.left - controlGap - controlHeight, rcReset.left - controlGap, rowTop, rowH);
            const auto rcMin = controlRect(controls.left, controls.left + controlHeight, rowTop, rowH);
            const auto rcVal = controlRect(rcMin.right + controlGap, rcPlus.left - controlGap, rowTop, rowH);
            drawIconButton(rcReset, resetId, L"\uE894", resetId == 2227 ? ls.defBtn : ls.autoLbl);
            drawControl(rcMin, minusId);
            drawControl(rcPlus, plusId);
            if (pFmtCtl) {
                DrawCenteredText(pRT, L"−", 1, pFmtCtl, rcMin, pBrText);
                const bool numeric = rtl && !valStr.empty() && valStr.front() >= L'0' && valStr.front() <= L'9';
                if (numeric) pFmtCtl->SetReadingDirection(DWRITE_READING_DIRECTION_LEFT_TO_RIGHT);
                DrawCenteredText(pRT, valStr.c_str(), (UINT32)valStr.size(), pFmtCtl, rcVal, pBrText);
                if (numeric) pFmtCtl->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
                DrawCenteredText(pRT, L"+", 1, pFmtCtl, rcPlus, pBrText);
            }
            addHit(minusId, rcMin);
            addHit(plusId, rcPlus);
        };

        auto getPosLabel = [&](const std::wstring& k) -> std::wstring {
            if (k == L"bottom_left")   return ls.posBL;
            if (k == L"bottom_center") return ls.posBC;
            if (k == L"bottom_right")  return ls.posBR;
            if (k == L"top_left")      return ls.posTL;
            if (k == L"top_center")    return ls.posTC;
            if (k == L"top_right")     return ls.posTR;
            if (k == L"center")        return ls.posCenter;
            return ls.autoLbl;
        };

        if (st->activeTab == 0) {
            // Group 1: Chủ đề & Chế độ màu (matching Win11 SettingsExpander!)
            const float rH = rowHeight;
            auto [g1, y1, themeExpanded] = beginGroupCard(SettingsGroup::Theme,
                ls.gThemeTitle, ls.gThemeSub, 2 * rH);
            if (themeExpanded) {
                const size_t themeIndex = GetThemePresetIndex(st->settings.themePreset);
                drawDropdownRowInGroup(g1, y1, rH, 2000, L"\uE790",
                    ls.themeTitle,
                    ls.themeSub,
                    GetThemeSettingLabel(themeIndex, optionDetails, ls.custom));
                std::wstring cmLbl = (st->settings.colorMode == ColorMode::Dark) ? ls.colorDark
                                   : ((st->settings.colorMode == ColorMode::Light) ? ls.colorLight
                                                                                   : ls.colorAuto);
                drawDropdownRowInGroup(g1, y1 + rH, rH, 2100, kColorModeSettingsGlyph,
                    ls.colorTitle,
                    ls.colorSub,
                    cmLbl);
            }
            // Group 2: Tùy chỉnh màu sắc, hình nền động & bo góc (Issue #7693 + v4 Custom Media)
            auto [g2, y2, appearanceExpanded] = beginGroupCard(SettingsGroup::Appearance,
                ls.gCustomTitle, ls.gCustomSub, 5 * rH);
            if (appearanceExpanded) {
                drawColorRowInGroup(g2, y2, rH, 2201, 2202, L"\uE771",
                    ls.bgColTitle,
                    ls.bgColSub,
                    st->settings.customBgColor);
                std::wstring crStr = (st->settings.customCornerRadius < 0)
                    ? ls.themeDefault
                    : (std::to_wstring(st->settings.customCornerRadius) + L" px");
                const auto cornerStrings = GetCornerRadiusStrings(st->settings.language);
                drawStepperRowInGroup(g2, y2 + rH, rH, 2210, 2211, 2212, L"\uE744",
                    cornerStrings.outerTitle,
                    ls.radiusSub,
                    crStr, true);
                std::wstring innerRadius = st->settings.innerCornerRadius < 0
                    ? ls.themeDefault : std::to_wstring(st->settings.innerCornerRadius) + L" px";
                drawStepperRowInGroup(g2, y2 + rH * 2, rH, 2213, 2214, 2215, L"\uE744",
                    cornerStrings.innerTitle, cornerStrings.innerHint, innerRadius);
                {
                    // Custom Background Image / Animated GIF Picker
                    float rowTop = y2 + rH * 3;
                    std::wstring bgSub;
                    if (st->settings.customBackgroundPath.empty()) {
                        bgSub = ls.bgImgNone;
                    } else {
                        const wchar_t* fn = PathFindFileNameW(st->settings.customBackgroundPath.c_str());
                        bgSub = std::wstring(ls.bgImgActive) + (fn ? fn : st->settings.customBackgroundPath.c_str());
                    }
                    drawSettingRowHeader(g2, rowTop, rH, L"\uEB9F", ls.bgImgTitle, bgSub.c_str(), pBrSub);
                    const auto controls = settingsControl(g2, rowTop, rH);
                    const auto rcClear = controlRect(controls.right - controlHeight, controls.right, rowTop, rH);
                    const auto rcOpen = controlRect(controls.left, rcClear.left - controlGap, rowTop, rH);
                    drawControl(rcOpen, 2220);
                    const wchar_t* openLabel = ls.browse;
                    DrawCenteredText(pRT, openLabel, static_cast<UINT32>(wcslen(openLabel)), pFmtCtl, rcOpen, pBrText);
                    addHit(2220, rcOpen);
                    drawIconButton(rcClear, 2221, L"\uE894", ls.clear);
                }
                {
                    drawStepperRowInGroup(g2, y2 + rH * 4, rH, 2225, 2226, 2227, L"\uE890",
                        ls.bgOpTitle,
                        ls.bgOpSub,
                        std::to_wstring(st->settings.backgroundOpacityPercent) + L"%");
                }
            }
            const auto borders = GetWindowBorderStrings(st->settings.language);
            auto [borderGroup, borderY, bordersExpanded] = beginGroupCard(SettingsGroup::Borders,
                borders.groupTitle, L"", 2 * rH);
            if (bordersExpanded) {
                drawColorRowInGroup(borderGroup, borderY, rH, 2203, 2204, L"\uED66",
                    ls.bdColTitle, ls.bdColSub, st->settings.customBorderColor);
                drawDropdownRowInGroup(borderGroup, borderY + rH, rH, 2230, L"\uE739",
                    borders.modeTitle, borders.description, borders.labels[static_cast<int>(st->settings.windowBorderMode)]);
            }
        } else if (st->activeTab == 1) {
            const auto layoutStrings = GetLayoutLocalizedStrings(st->settings.language);
            const float rH = rowHeight;
            auto [g1, y1, layoutExpanded] = beginGroupCard(SettingsGroup::Layout,
                ls.gPosTitle, ls.gPosSub, 5 * rH);
            if (layoutExpanded) {
                drawDropdownRowInGroup(g1, y1, rH, 2300, L"\uE7C2",
                    ls.posTitle,
                    ls.posSub,
                    getPosLabel(st->settings.dialogPosition));
                drawToggleRowInGroup(g1, y1 + rH, rH, 2403, L"\uE718",
                    ls.remPosTitle,
                    ls.remPosSub,
                    st->settings.rememberPosition);
                drawDropdownRowInGroup(g1, y1 + rH * 2, rH, 2401, L"\uE7C4",
                    layoutStrings.title,
                    layoutStrings.description,
                    layoutStrings.options[static_cast<int>(st->settings.dialogLayout)]);
                const std::array widthLabels{displaySettings.widthOptions0, displaySettings.widthOptions1,
                                             displaySettings.widthOptions2};
                drawDropdownRowInGroup(g1, y1 + rH * 3, rH, 2411, L"\uE799",
                    displaySettings.widthTitle, displaySettings.widthDescription,
                    widthLabels[static_cast<size_t>(st->settings.dialogWidthPreset)]);
                drawDropdownRowInGroup(g1, y1 + rH * 4, rH, 2410, L"\uE71E",
                    ls.scaleTitle,
                    ls.scaleSub,
                    GetInterfaceScaleLabel(st->settings.uiScalePercent, optionDetails));
            }
            const auto actions = GetActionButtonStrings(st->settings.language);
            auto [buttonGroup, rowY, actionbuttonsExpanded] = beginGroupCard(SettingsGroup::ActionButtons,
                actions.groupTitle, actions.groupDescription, kRunActionCount * rH);
            if (actionbuttonsExpanded) {
                constexpr std::array<const wchar_t*, kRunActionCount> glyphs{
                    L"\uE8B7", L"\uE751", L"\uE8BB", L"\uE713"
                };
                for (size_t i = 0; i < kRunActionCount; ++i) {
                    drawToggleRowInGroup(buttonGroup, rowY + rH * i, rH,
                        kHideActionRowBase + static_cast<int>(i), glyphs[i], actions.hideLabels[i], actions.shortcuts[i],
                        st->settings.hiddenActions[i]);
                }
            }
        } else if (st->activeTab == 2) {
            const float rH = rowHeight;
            auto [g1, y1, historyExpanded] = beginGroupCard(SettingsGroup::History,
                ls.gHistTitle, ls.gHistSub, 6 * rH);
            if (historyExpanded) {
                drawToggleRowInGroup(g1, y1, rH, 2501, L"\uE81C",
                    ls.showHistTitle,
                    ls.showHistSub,
                    st->settings.maxHistoryItems > 0);
                drawToggleRowInGroup(g1, y1 + rH, rH, 2504, L"\uEC92",
                    ls.timestampTitle, ls.timestampSub,
                    st->settings.showTimestamp);
                drawToggleRowInGroup(g1, y1 + rH * 2, rH, 2502, L"\uE75C",
                    ls.clearInitTitle,
                    ls.clearInitSub,
                    st->settings.clearInitialInput);
                drawToggleRowInGroup(g1, y1 + rH * 3, rH, 2505, L"\uE7C9",
                    ls.closeOutsideTitle, ls.closeOutsideSub,
                    st->settings.closeOnClickOutside);
                const auto taskbar = GetTaskbarIconStrings(st->settings.language);
                drawDropdownRowInGroup(g1, y1 + rH * 4, rH, 2506, L"\uE90E",
                    taskbar.title, taskbar.description,
                    taskbar.options[static_cast<size_t>(st->settings.taskbarIconMode)]);
                // Clear history row
                float clrY = y1 + rH * 5;
                drawSettingRowHeader(g1, clrY, rH, L"\uE74D", ls.clearHistTitle, ls.clearHistSub, pBrSub);
                const auto rcClr = settingsControl(g1, clrY, rH);
                drawControl(rcClr, 2510);
                const wchar_t* btnTxt = ls.clearNow;
                if (pFmtCtl) DrawCenteredText(pRT, btnTxt, (UINT32)wcslen(btnTxt), pFmtCtl, rcClr, pBrText);
                addHit(2510, rcClr);
            }
            auto [adminGroup, adminY, administratorExpanded] = beginGroupCard(SettingsGroup::Administrator,
                displaySettings.adminTitle, L"", 3 * rH);
            if (administratorExpanded) {
                drawToggleRowInGroup(adminGroup, adminY, rH, 2503, L"\uEA18",
                    displaySettings.adminDefault, displaySettings.adminDefaultDescription, st->settings.runAsAdmin, true);
                drawDropdownRowInGroup(adminGroup, adminY + rH, rH, 2507, L"\uE7EF",
                    displaySettings.indicatorTitle, displaySettings.indicatorDescription,
                    st->settings.inlineAdminIndicator ? displaySettings.field : displaySettings.panel);
                drawToggleRowInGroup(adminGroup, adminY + rH * 2, rH, 2508, L"\uEDA7",
                    displaySettings.ctrlEnterTitle, displaySettings.ctrlEnterDescription, st->settings.ctrlEnterSwitchesPrivileges);
            }
        } else if (commandsPage) {
            const int count = static_cast<int>((std::min)(st->settings.customAliases.size(), kMaxSettingsCommands));
            const auto [card, rowsTop, expanded] = beginGroupCard(SettingsGroup::Commands,
                aliases.title, aliases.description, count * rowHeight);
            if (expanded) {
                for (int i = 0; i < count; ++i) {
                    const auto& command = st->settings.customAliases[i];
                    const float top = rowsTop + i * rowHeight;
                    drawSettingRowHeader(card, top, rowHeight, L"\uE8EC",
                        command.alias.c_str(), command.command.c_str(), pBrSub);
                    const auto controls = settingsControl(card, top, rowHeight);
                    const auto remove = controlRect(controls.right - controlHeight, controls.right, top, rowHeight);
                    const auto edit = controlRect(remove.left - controlGap - controlHeight, remove.left - controlGap, top, rowHeight);
                    const auto admin = controlRect(edit.left - controlGap - controlHeight, edit.left - controlGap, top, rowHeight);
                    drawIconButton(admin, 2800 + i, L"\uEA18", aliases.administrator, command.runAsAdmin, i);
                    drawIconButton(edit, kCommandEditHitBase + i, L"\uE70F", aliases.edit, false, i);
                    drawIconButton(remove, 2900 + i, L"\uE894", aliases.remove, false, i);
                }
            }
        } else if (st->activeTab == 4) {
            // TAB 4: Language dropdown + quick grid
            struct LangItem { int id; const wchar_t* code; const wchar_t* label; };
            static constexpr LangItem kLangs[] = {
                { 2600, L"auto",  nullptr }, { 2602, L"en", L"English" }, { 2613, L"pt", L"Português (Brasil)" }
            };
            int cols = 3;
            int rows = (ARRAYSIZE(kLangs) + cols - 1) / cols;
            const float gap = controlGap;
            const float ch = controlHeight;
            const float gridH = 2 * cardInset + rows * ch + (rows - 1) * gap;
            const auto [g1, y1, expanded] = beginGroupCard(SettingsGroup::Language, ls.gLangTitle, L"", gridH);
            if (expanded) {
                D2D1_ROUNDED_RECT rrLang = D2D1::RoundedRect(D2D1::RectF(g1.left, y1, g1.right, y1 + gridH), itemCardRad, itemCardRad);
                pRT->FillRoundedRectangle(rrLang, pBrCard);
                pRT->DrawRoundedRectangle(rrLang, pBrBorder, 1.0f);
                const float gx = g1.left + cardInset;
                const float gw = (g1.right - g1.left) - 2 * cardInset;
                const float cw = (gw - gap * (cols - 1)) / (float)cols;
                for (int i = 0; i < (int)ARRAYSIZE(kLangs); ++i) {
                    int r = i / cols, c = i % cols;
                    const float left = gx + c * (cw + gap);
                    const float top = y1 + cardInset + r * (ch + gap);
                    const auto rcChip = D2D1::RectF(left, top, left + cw, top + ch);
                    bool sel = (st->settings.language == kLangs[i].code);
                    drawControl(rcChip, kLangs[i].id, sel);
                    const wchar_t* label = kLangs[i].label ? kLangs[i].label : ls.automaticLanguage;
                    if (pFmtCtl) DrawCenteredText(pRT, label, static_cast<UINT32>(wcslen(label)), pFmtCtl, rcChip, sel ? pBrAccent : pBrText);
                    addHit(kLangs[i].id, rcChip, kLangs[i].code);
                }
            }
        } else if (st->activeTab == 5) {
            // Tab 5: Experimental (macOS 27 UI + macOS 27 Theme + Liquid Glass Clear->Tinted Slider + Font Selector)
            const float rH = rowHeight;
            st->rcGlassSliderTrack = {};
            auto [gExp, yExp, expExpanded] = beginGroupCard(SettingsGroup::Experimental,
                expStrings.groupTitle, L"", 4 * rH);
            if (expExpanded) {
                drawToggleRowInGroup(gExp, yExp, rH, kExpMacOsToggleHit, L"\uE7F4",
                    expStrings.macOsTitle, expStrings.macOsDesc, st->settings.macOsUi);
                std::wstring macThLbl = (st->settings.macOsTheme == L"macos_liquid_glass")
                    ? expStrings.macOsThemeGlass : expStrings.macOsThemeDefault;
                drawDropdownRowInGroup(gExp, yExp + rH, rH, kExpMacOsThemeHit, L"\uE790",
                    expStrings.macOsThemeTitle, expStrings.macOsThemeDesc, macThLbl);
                std::wstring fontLbl = (st->settings.uiFontFamily == L"sf_pro")
                    ? expStrings.fontMacOs : expStrings.fontWindows;
                std::wstring fontDescLive = expStrings.fontDesc;
                if (st->settings.uiFontFamily == L"sf_pro") {
                    const wchar_t* activeF = GetPreferredFluentFontFamily();
                    if (g_detectedMacFontFamily.empty()) {
                        fontDescLive = (ResolveEffectiveLanguageCode(st->settings.language) == L"pt")
                            ? L"SF Pro não está instalada (usando Segoe UI; instale SF-Pro.ttf/otf nas fontes do Windows)"
                            : L"SF Pro not installed on Windows (using Segoe UI — install SF-Pro.ttf/otf to enable)";
                    } else {
                        fontDescLive = std::wstring((ResolveEffectiveLanguageCode(st->settings.language) == L"pt") ? L"Fonte em uso: " : L"Active font: ") + activeF;
                    }
                }
                // Row 3: Horizontal iOS/macOS 27 Liquid Glass Clarity Slider (0 = Clear -> 100 = Tinted)
                {
                    const float slTop = yExp + rH * 2;
                    const int tintVal = std::clamp(st->settings.macOsGlassTint, 0, 100);
                    drawSettingRowHeader(gExp, slTop, rH, L"\uE706",
                        expStrings.glassSliderTitle, expStrings.glassSliderDesc, pBrSub);
                    const auto ctrl = settingsControl(gExp, slTop, rH);
                    const float cy = (ctrl.top + ctrl.bottom) * 0.5f;
                    const float lblW = S(36.0f);
                    const float trackL = ctrl.left + lblW;
                    const float trackR = ctrl.right - lblW;
                    const float trackH = S(5.0f);
                    const float thumbR = S(8.5f);
                    const float t = tintVal / 100.0f;
                    const float thumbX = trackL + t * (std::max)(1.0f, trackR - trackL);

                    st->rcGlassSliderTrack = {
                        static_cast<LONG>(trackL - thumbR),
                        static_cast<LONG>(cy - S(16.0f)),
                        static_cast<LONG>(trackR + thumbR),
                        static_cast<LONG>(cy + S(16.0f))
                    };

                    D2D1_RECT_F rcTrack = D2D1::RectF(trackL, cy - trackH * 0.5f, trackR, cy + trackH * 0.5f);
                    pRT->FillRoundedRectangle(D2D1::RoundedRect(rcTrack, trackH * 0.5f, trackH * 0.5f), pBrBorder);
                    if (thumbX > trackL + 1.0f) {
                        D2D1_RECT_F rcFill = D2D1::RectF(trackL, cy - trackH * 0.5f, thumbX, cy + trackH * 0.5f);
                        pRT->FillRoundedRectangle(D2D1::RoundedRect(rcFill, trackH * 0.5f, trackH * 0.5f), pBrAccent);
                    }
                    ID2D1SolidColorBrush* pThumbBr = nullptr;
                    if (SUCCEEDED(pRT->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f), &pThumbBr)) && pThumbBr) {
                        pRT->FillEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumbR, thumbR), pThumbBr);
                        pRT->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(thumbX, cy), thumbR, thumbR), pBrBorder, S(1.0f));
                        pThumbBr->Release();
                    }
                    if (pFmtCtl) {
                        DrawCenteredText(pRT, L"Clear", 5, pFmtCtl, D2D1::RectF(ctrl.left - S(4), ctrl.top, trackL - S(4), ctrl.bottom), pBrSub);
                        std::wstring valTxt = std::to_wstring(tintVal) + L"%";
                        DrawCenteredText(pRT, valTxt.c_str(), static_cast<UINT32>(valTxt.size()), pFmtCtl,
                            D2D1::RectF(trackR + S(4), ctrl.top, ctrl.right + S(4), ctrl.bottom), pBrText);
                    }
                }
                drawDropdownRowInGroup(gExp, yExp + rH * 3, rH, kExpFontComboHit, L"\uE8D2",
                    expStrings.fontTitle, fontDescLive.c_str(), fontLbl);
            }
        }

        const float totalContentHeight = curY + st->scrollY + S(SettingsStyle::groupGap);
        st->maxScrollY = (std::max)(0, static_cast<int>(std::ceil(totalContentHeight - contentBottom)));
        if (st->scrollY > st->maxScrollY) {
            st->scrollY = st->maxScrollY;
            InvalidateRect(hWnd, nullptr, FALSE);
        }
        pRT->PopAxisAlignedClip();
        if (commandsPage) {
            hitClip = {static_cast<LONG>(sideW), static_cast<LONG>(contentBottom), w, h};
            const float size = S(SettingsStyle::floatingButtonSize);
            const float bottom = h - S(SettingsStyle::floatingButtonInset);
            const auto button = D2D1::RectF(contentRight - size, bottom - size, contentRight, bottom);
            const auto center = D2D1::Point2F(button.left + size * 0.5f, button.top + size * 0.5f);
            const auto circle = D2D1::Ellipse(center, size * 0.5f, size * 0.5f);
            pRT->FillEllipse(circle, pBrChipSel);
            pRT->DrawEllipse(circle, pBrAccent, st->hoveredId == kCommandAddHit ? S(2) : S(1));
            drawSettingsGlyph(L"\uE710", button, pBrAccent);
            const RECT hit = addHit(kCommandAddHit, button);
            if (!IsRectEmpty(&hit)) actionTooltips.push_back({kCommandAddHit, hit, aliases.newAlias});
        }
        HRESULT hrEnd = pRT->EndDraw();
        UpdateSettingsActionTooltips(st, std::move(actionTooltips));

        if (pFmtHeader) pFmtHeader->Release();
        if (pFmtNav)    pFmtNav->Release();
        if (pFmtCtl)    pFmtCtl->Release();
        if (pFmtRight)  pFmtRight->Release();
        if (pFmtGlyph)  pFmtGlyph->Release();
        if (pBrSide)    pBrSide->Release();
        if (pBrCard)    pBrCard->Release();
        if (pBrCardHov) pBrCardHov->Release();
        if (pBrBorder)  pBrBorder->Release();
        if (pBrDiv)     pBrDiv->Release();
        if (pBrText)    pBrText->Release();
        if (pBrSub)     pBrSub->Release();
        if (pBrAccent)  pBrAccent->Release();
        if (pBrNavSel)  pBrNavSel->Release();
        if (pBrCtlBg)   pBrCtlBg->Release();
        if (pBrChipSel) pBrChipSel->Release();

        if (hrEnd == D2DERR_RECREATE_TARGET) {
            st->pHwndRT->Release();
            st->pHwndRT = nullptr;
            InvalidateRect(hWnd, nullptr, FALSE);
        }
    } else {
        HBRUSH hFallback = CreateSolidBrush(st->isLight ? RGB(243, 244, 247) : RGB(32, 32, 34));
        FillRect(hdc, &rcClient, hFallback);
        DeleteObject(hFallback);
    }

    EndPaint(hWnd, &ps);
}

struct WinUI3ComboFlyoutSession {
    HWND hWnd = nullptr;
    UINT dpi = 96;
    bool isLight = false;
    bool rtl = false;
    std::vector<std::pair<int, std::wstring>> items;
    int checkedId = 0;
    int hoveredIdx = -1;
    int scrollY = 0;
    int maxScrollY = 0;
    int chosenId = 0;
    bool done = false;
    ID2D1HwndRenderTarget* pRT = nullptr;
};

constexpr int kDropdownPad = 5;
constexpr int kDropdownRowHeight = 36;

constexpr int GetDropdownRowIndex(int y, int scroll, int pad, int rowHeight, int count) {
    const int rowY = y + scroll - pad;
    if (rowY < 0) return -1;
    const int index = rowY / rowHeight;
    return index < count ? index : -1;
}

static void PaintWinUI3ComboFlyout(HWND hWnd, WinUI3ComboFlyoutSession* s) {
    PAINTSTRUCT ps = {};
    BeginPaint(hWnd, &ps);
    RECT rc = {};
    GetClientRect(hWnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (!s || w <= 0 || h <= 0 || !g_pD2DFactory || !g_pDWriteFactory) {
        EndPaint(hWnd, &ps);
        return;
    }

    D2D1_SIZE_U sz = D2D1::SizeU(static_cast<UINT32>(w), static_cast<UINT32>(h));
    if (!s->pRT) {
        D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
            96.0f, 96.0f);
        D2D1_HWND_RENDER_TARGET_PROPERTIES hrtp = D2D1::HwndRenderTargetProperties(
            hWnd, sz, D2D1_PRESENT_OPTIONS_IMMEDIATELY);
        if (FAILED(g_pD2DFactory->CreateHwndRenderTarget(rtp, hrtp, &s->pRT))) {
            s->pRT = nullptr;
        }
    }
    if (!s->pRT) {
        EndPaint(hWnd, &ps);
        return;
    }

    auto S = [&](float v) { return DpiScaleF(v, s->dpi); };
    bool isLight = s->isLight;
    const auto palette = GetSettingsPalette(isLight);
    const auto colBg = palette.colCard;
    const auto colBorder = palette.colBorder;
    const auto colRowHov = palette.colCardHover;
    const auto colRowSel = palette.colNavSel;
    const auto colText = palette.colText;
    const auto colAccent = palette.colAccent;

    ID2D1HwndRenderTarget* pRT = s->pRT;
    pRT->BeginDraw();
    pRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    pRT->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);
    pRT->Clear(colBg);

    ID2D1SolidColorBrush *pBrBorder = nullptr, *pBrHov = nullptr, *pBrSel = nullptr, *pBrText = nullptr, *pBrAccent = nullptr;
    pRT->CreateSolidColorBrush(colBorder, &pBrBorder);
    pRT->CreateSolidColorBrush(colRowHov, &pBrHov);
    pRT->CreateSolidColorBrush(colRowSel, &pBrSel);
    pRT->CreateSolidColorBrush(colText, &pBrText);
    pRT->CreateSolidColorBrush(colAccent, &pBrAccent);

    IDWriteTextFormat* pFmt = nullptr;
    g_pDWriteFactory->CreateTextFormat(GetPreferredFluentFontFamily(), nullptr,
        DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
        S(13.5f), L"", &pFmt);
    if (pFmt) {
        if (s->rtl) pFmt->SetReadingDirection(DWRITE_READING_DIRECTION_RIGHT_TO_LEFT);
        pFmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        pFmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }

    const float pad = static_cast<float>(DpiScale(kDropdownPad, s->dpi));
    const float rowH = static_cast<float>(DpiScale(kDropdownRowHeight, s->dpi));
    float curY = pad - (float)s->scrollY;
    for (int i = 0; i < (int)s->items.size(); ++i) {
        const auto rRow = CenterVertically(D2D1::RectF(pad, curY, (float)w - pad, curY + rowH),
                                           rowH - S(2.0f));
        bool sel = (s->items[i].first == s->checkedId);
        bool hov = (i == s->hoveredIdx);
        if (hov || sel) {
            pRT->FillRoundedRectangle(D2D1::RoundedRect(rRow, S(4.5f), S(4.5f)), hov ? pBrHov : pBrSel);
        }
        // Signature WinUI 3 vertical accent indicator pill on the left edge of the selected item
        if (sel && pBrAccent) {
            D2D1_RECT_F rPill = D2D1::RectF(rRow.left + S(1.0f), rRow.top + S(9.0f), rRow.left + S(4.0f), rRow.bottom - S(9.0f));
            pRT->FillRoundedRectangle(D2D1::RoundedRect(rPill, S(1.5f), S(1.5f)), pBrAccent);
        }
        if (pFmt && pBrText) {
            DrawSettingsChoiceLabel(pRT, s->items[i].second, pFmt,
                D2D1::RectF(rRow.left + S(12.0f), rRow.top, rRow.right - S(10.0f), rRow.bottom), pBrText);
        }
        curY += rowH;
    }

    if (pBrBorder) {
        pRT->DrawRectangle(D2D1::RectF(0.5f, 0.5f, (float)w - 0.5f, (float)h - 0.5f), pBrBorder, 1.0f);
    }

    HRESULT hrEnd = pRT->EndDraw();
    if (pFmt)      pFmt->Release();
    if (pBrBorder) pBrBorder->Release();
    if (pBrHov)    pBrHov->Release();
    if (pBrSel)    pBrSel->Release();
    if (pBrText)   pBrText->Release();
    if (pBrAccent) pBrAccent->Release();
    if (hrEnd == D2DERR_RECREATE_TARGET) {
        s->pRT->Release();
        s->pRT = nullptr;
        InvalidateRect(hWnd, nullptr, FALSE);
    }
    EndPaint(hWnd, &ps);
}

static LRESULT CALLBACK WinUI3ComboFlyoutWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* s = reinterpret_cast<WinUI3ComboFlyoutSession*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    switch (uMsg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            s = reinterpret_cast<WinUI3ComboFlyoutSession*>(cs->lpCreateParams);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(s));
            if (s) {
                s->hWnd = hWnd;
                BOOL dark = s->isLight ? FALSE : TRUE;
                DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
                DWORD corner = 2; // DWMWCP_ROUND (native Win11 rounded corners + shadow)
                DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
            }
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            PaintWinUI3ComboFlyout(hWnd, s);
            return 0;
        case WM_MOUSEWHEEL: {
            if (s && s->maxScrollY > 0) {
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                s->scrollY = std::clamp(s->scrollY - (delta / 3), 0, s->maxScrollY);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (s) {
                int y = (short)HIWORD(lParam);
                const int idx = GetDropdownRowIndex(y, s->scrollY, DpiScale(kDropdownPad, s->dpi),
                                                    DpiScale(kDropdownRowHeight, s->dpi), static_cast<int>(s->items.size()));
                if (idx != s->hoveredIdx) {
                    s->hoveredIdx = idx;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (s) {
                int y = (short)HIWORD(lParam);
                const int idx = GetDropdownRowIndex(y, s->scrollY, DpiScale(kDropdownPad, s->dpi),
                                                    DpiScale(kDropdownRowHeight, s->dpi), static_cast<int>(s->items.size()));
                if (idx >= 0) {
                    s->chosenId = s->items[idx].first;
                }
                s->done = true;
                DestroyWindow(hWnd);
            }
            return 0;
        }
        case WM_KEYDOWN: {
            if (!s) return 0;
            if (wParam == VK_ESCAPE) {
                s->done = true;
                DestroyWindow(hWnd);
                return 0;
            }
            if (wParam == VK_DOWN || wParam == VK_UP) {
                int count = (int)s->items.size();
                if (count > 0) {
                    int cur = s->hoveredIdx;
                    if (cur < 0) {
                        for (int i = 0; i < count; ++i) if (s->items[i].first == s->checkedId) cur = i;
                    }
                    cur = (wParam == VK_DOWN) ? ((cur + 1) % count) : ((cur - 1 + count) % count);
                    s->hoveredIdx = cur;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
                return 0;
            }
            if (wParam == VK_RETURN && s->hoveredIdx >= 0 && s->hoveredIdx < (int)s->items.size()) {
                s->chosenId = s->items[s->hoveredIdx].first;
                s->done = true;
                DestroyWindow(hWnd);
                return 0;
            }
            break;
        }
        case WM_ACTIVATE: {
            if (LOWORD(wParam) == WA_INACTIVE && s && !s->done) {
                s->done = true;
                DestroyWindow(hWnd);
            }
            return 0;
        }
        case WM_NCDESTROY:
            if (s) {
                if (s->pRT) { s->pRT->Release(); s->pRT = nullptr; }
                s->done = true;
            }
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

int ShowWinUI3ComboFlyout(HWND hOwner, const RECT& rcCombo, const std::vector<std::pair<int, std::wstring>>& items,
                          int checkedId, bool isLight, UINT dpi, bool rtl) {
    if (items.empty()) return 0;
    static constexpr const wchar_t* kComboClass = L"WindhawkModernRunWinUI3Combo_v6";
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DROPSHADOW;
    wc.lpfnWndProc = WinUI3ComboFlyoutWndProc;
    wc.hInstance = GetModInstanceHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kComboClass;
    RegisterClassExW(&wc);

    WinUI3ComboFlyoutSession session;
    session.dpi = dpi ? dpi : 96;
    session.isLight = isLight;
    session.rtl = rtl;
    session.items = items;
    session.checkedId = checkedId;

    int padPx = DpiScale(kDropdownPad, session.dpi);
    int rowPx = DpiScale(kDropdownRowHeight, session.dpi);
    int totalH = padPx * 2 + rowPx * static_cast<int>(items.size());
    int maxVisH = DpiScale(372, session.dpi);
    int popH = (std::min)(totalH, maxVisH);
    session.maxScrollY = (std::max)(0, totalH - popH);

    const int comboW = rcCombo.right - rcCombo.left;
    int contentWidth = 228;
    for (const auto& item : items) {
        contentWidth = (std::max)(contentWidth, MeasureButtonWidthAt96Dpi(item.second.c_str(), 0));
    }
    int popW = (std::max)(comboW + DpiScale(28, session.dpi), DpiScale(contentWidth, session.dpi));

    POINT ptTopLeft = { rcCombo.left, rcCombo.bottom + DpiScale(4, session.dpi) };
    ClientToScreen(hOwner, &ptTopLeft);

    HMONITOR hMon = MonitorFromPoint(ptTopLeft, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    if (GetMonitorInfoW(hMon, &mi)) {
        popW = (std::min)(popW, (std::max)(1, static_cast<int>(mi.rcWork.right - mi.rcWork.left) - 16));
        if (ptTopLeft.y + popH > mi.rcWork.bottom - 8) {
            POINT ptAbove = { rcCombo.left, rcCombo.top - DpiScale(4, session.dpi) };
            ClientToScreen(hOwner, &ptAbove);
            ptTopLeft.y = (std::max)(mi.rcWork.top + 8, ptAbove.y - popH);
        }
        if (ptTopLeft.x + popW > mi.rcWork.right - 8) {
            ptTopLeft.x = mi.rcWork.right - 8 - popW;
        }
        if (ptTopLeft.x < mi.rcWork.left + 8) {
            ptTopLeft.x = mi.rcWork.left + 8;
        }
    }

    HWND hPop = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kComboClass, L"",
        WS_POPUP, ptTopLeft.x, ptTopLeft.y, popW, popH,
        hOwner, nullptr, GetModInstanceHandle(), &session);
    if (!hPop) return 0;

    ShowWindow(hPop, SW_SHOWNORMAL);
    UpdateWindow(hPop);
    SetForegroundWindow(hPop);

    MSG msg = {};
    while (!session.done && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return session.chosenId;
}

struct CommandEditorSession {
    SettingsPalette palette;
    AliasSettingsStrings strings;
    UINT dpi;
    const std::vector<CommandAlias>& commands;
    int editIndex;
    HWND name = nullptr;
    HWND target = nullptr;
    HWND admin = nullptr;
    HWND status = nullptr;
    HBRUSH background = nullptr;
    HBRUSH field = nullptr;
    bool confirmed = false;
    bool done = false;
    CommandAlias result;
};

static std::wstring ReadCommandEditorField(HWND edit) {
    std::wstring value(GetWindowTextLengthW(edit) + 1, L'\0');
    GetWindowTextW(edit, value.data(), static_cast<int>(value.size()));
    return TrimWsLocal(value.c_str());
}

static void DrawSettingsRoundedBox(HDC dc, const RECT& bounds, int radius, COLORREF fill, COLORREF border) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    auto oldBrush = SelectObject(dc, brush);
    auto oldPen = SelectObject(dc, pen);
    RoundRect(dc, bounds.left, bounds.top, bounds.right, bounds.bottom, 2 * radius, 2 * radius);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBrush);
    DeleteObject(pen);
    DeleteObject(brush);
}

static LRESULT CALLBACK CommandEditorWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* s = reinterpret_cast<CommandEditorSession*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    if (uMsg == WM_NCCREATE) {
        const auto* create = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);
    }
    if (!s) return DefWindowProcW(hWnd, uMsg, wParam, lParam);

    const auto& palette = s->palette;
    const auto radius = DpiScale(SettingsStyle::controlRadius, s->dpi);
    switch (uMsg) {
        case WM_ERASEBKGND: {
            RECT area{};
            GetClientRect(hWnd, &area);
            FillRect(reinterpret_cast<HDC>(wParam), &area, s->background);
            return TRUE;
        }
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(hWnd, &paint);
            const int xPad = DpiScale(SettingsStyle::dialogFieldInset, s->dpi);
            for (HWND edit : {s->name, s->target}) {
                if (!edit) continue;
                RECT bounds{};
                GetWindowRect(edit, &bounds);
                MapWindowPoints(nullptr, hWnd, reinterpret_cast<POINT*>(&bounds), 2);
                InflateRect(&bounds, xPad, DpiScale(SettingsStyle::textInset, s->dpi));
                DrawSettingsRoundedBox(dc, bounds, radius, SettingsColorRef(palette.colCtlBg),
                    SettingsColorRef(GetFocus() == edit ? palette.colAccent : palette.colBorder));
            }
            EndPaint(hWnd, &paint);
            return 0;
        }
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT: {
            const auto dc = reinterpret_cast<HDC>(wParam);
            const bool field = uMsg == WM_CTLCOLOREDIT;
            if (field) SetBkColor(dc, SettingsColorRef(palette.colCtlBg));
            else SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, SettingsColorRef(reinterpret_cast<HWND>(lParam) == s->status ? palette.colAccent : palette.colText));
            return reinterpret_cast<LRESULT>(field ? s->field : s->background);
        }
        case WM_DRAWITEM: {
            const auto& item = *reinterpret_cast<const DRAWITEMSTRUCT*>(lParam);
            const bool primary = item.CtlID == IDOK;
            const bool pressed = (item.itemState & ODS_SELECTED) != 0;
            const bool focused = (item.itemState & ODS_FOCUS) != 0;
            FillRect(item.hDC, &item.rcItem, s->background);
            DrawSettingsRoundedBox(item.hDC, item.rcItem, radius,
                SettingsColorRef(pressed || primary ? palette.colCardHover : palette.colCtlBg),
                SettingsColorRef(primary || focused ? palette.colAccent : palette.colBorder));
            const auto label = ReadCommandEditorField(item.hwndItem);
            const auto font = reinterpret_cast<HFONT>(SendMessageW(item.hwndItem, WM_GETFONT, 0, 0));
            auto oldFont = SelectObject(item.hDC, font);
            SetBkMode(item.hDC, TRANSPARENT);
            SetTextColor(item.hDC, SettingsColorRef(primary ? palette.colAccent : palette.colText));
            auto bounds = item.rcItem;
            DrawTextW(item.hDC, label.c_str(), static_cast<int>(label.size()), &bounds, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(item.hDC, oldFont);
            return TRUE;
        }
        case WM_NOTIFY: {
            const auto* hdr = reinterpret_cast<const NMHDR*>(lParam);
            if (!hdr || hdr->hwndFrom != s->admin || hdr->code != NM_CUSTOMDRAW) break;
            auto& draw = *reinterpret_cast<NMCUSTOMDRAW*>(lParam);
            if (draw.dwDrawStage != CDDS_PREPAINT) break;
            const bool checked = SendMessageW(s->admin, BM_GETCHECK, 0, 0) == BST_CHECKED;
            FillRect(draw.hdc, &draw.rc, s->background);
            const int size = DpiScale(16, s->dpi);
            const int y = draw.rc.top + (draw.rc.bottom - draw.rc.top - size) / 2;
            const RECT square{draw.rc.left, y, draw.rc.left + size, y + size};
            DrawSettingsRoundedBox(draw.hdc, square, radius,
                SettingsColorRef(checked ? palette.colAccent : palette.colCtlBg),
                SettingsColorRef(checked ? palette.colAccent : palette.colBorder));
            if (checked) {
                const auto color = palette.colAccent;
                const bool bright = color.r * 0.2126f + color.g * 0.7152f + color.b * 0.0722f > 0.55f;
                HPEN pen = CreatePen(PS_SOLID, DpiScale(2, s->dpi), bright ? RGB(0, 0, 0) : RGB(255, 255, 255));
                const auto old = SelectObject(draw.hdc, pen);
                MoveToEx(draw.hdc, square.left + size / 4, square.top + size / 2, nullptr);
                LineTo(draw.hdc, square.left + size / 2 - 1, square.bottom - size / 4 - 1);
                LineTo(draw.hdc, square.right - size / 4, square.top + size / 4);
                SelectObject(draw.hdc, old);
                DeleteObject(pen);
            }
            RECT label = draw.rc;
            label.left = square.right + DpiScale(SettingsStyle::controlGap, s->dpi);
            const auto oldFont = SelectObject(draw.hdc, reinterpret_cast<HFONT>(SendMessageW(s->admin, WM_GETFONT, 0, 0)));
            SetBkMode(draw.hdc, TRANSPARENT);
            SetTextColor(draw.hdc, SettingsColorRef(palette.colText));
            DrawTextW(draw.hdc, s->strings.elevate, -1, &label, DT_SINGLELINE | DT_VCENTER);
            if (draw.uItemState & CDIS_FOCUS) DrawFocusRect(draw.hdc, &draw.rc);
            SelectObject(draw.hdc, oldFont);
            return CDRF_SKIPDEFAULT;
        }
        case WM_COMMAND: {
            const int id = LOWORD(wParam);
            const auto control = reinterpret_cast<HWND>(lParam);
            if (control == s->name || control == s->target) {
                if (HIWORD(wParam) == EN_SETFOCUS || HIWORD(wParam) == EN_KILLFOCUS) {
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
                if (HIWORD(wParam) == EN_CHANGE) SetWindowTextW(s->status, L"");
            }
            if (id == IDOK) {
                auto name = ReadCommandEditorField(s->name);
                auto target = ReadCommandEditorField(s->target);
                if (name.empty() || target.empty()) {
                    SetFocus(name.empty() ? s->name : s->target);
                    return 0;
                }
                if (name.size() > kMaxRunTextLength || target.size() > kMaxRunTextLength) {
                    wchar_t error[512]{};
                    FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                                   nullptr, ERROR_FILENAME_EXCED_RANGE, 0, error, ARRAYSIZE(error), nullptr);
                    MessageBoxW(hWnd, error, s->editIndex >= 0 ? s->strings.edit : s->strings.newAlias, MB_OK | MB_ICONERROR);
                    return 0;
                }
                if (s->editIndex >= 0) {
                    for (size_t i = 0; i < s->commands.size(); ++i) {
                        if (i != static_cast<size_t>(s->editIndex) &&
                            _wcsicmp(s->commands[i].alias.c_str(), name.c_str()) == 0) {
                            SetWindowTextW(s->status, s->strings.duplicate);
                            SetFocus(s->name);
                            return 0;
                        }
                    }
                }
                const bool elevated = SendMessageW(s->admin, BM_GETCHECK, 0, 0) == BST_CHECKED;
                s->result = {std::move(name), std::move(target), elevated};
                s->confirmed = true;
                DestroyWindow(hWnd);
                return 0;
            }
            if (id == IDCANCEL) {
                DestroyWindow(hWnd);
                return 0;
            }
            break;
        }
        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;
        case WM_NCDESTROY:
            s->done = true;
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            break;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static std::optional<CommandAlias> ShowCommandEditor(HWND owner, bool light, const std::wstring& language, UINT dpi,
                                                     const std::vector<CommandAlias>& commands, int editIndex) {
    const auto code = ResolveEffectiveLanguageCode(language);
    CommandEditorSession session{GetSettingsPalette(light), GetAliasSettingsStrings(code), dpi, commands, editIndex};
    const auto& strings = session.strings;
    const auto settingsText = GetSettingsLocalizedStrings(language);
    const auto* existing = editIndex >= 0 ? &commands[editIndex] : nullptr;

    static constexpr const wchar_t* windowClass = L"WindhawkModernRunAddAlias_v6";
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = CommandEditorWndProc;
    wc.hInstance = GetModInstanceHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = windowClass;
    RegisterClassExW(&wc);

    constexpr int width = SettingsStyle::dialogWidth;
    constexpr int inset = kSettingsCardInset;
    constexpr int fieldWindowHeight = kSettingsControlHeight - 2 * SettingsStyle::textInset;
    constexpr int labelHeight = SettingsStyle::titleBandHeight;
    constexpr int labelGap = SettingsStyle::controlGap / 2;
    constexpr int groupGap = SettingsStyle::groupGap;
    constexpr int fieldHeight = kSettingsControlHeight;
    constexpr int targetTop = inset + labelHeight + labelGap + fieldHeight + groupGap;
    constexpr int checkTop = targetTop + labelHeight + labelGap + fieldHeight + groupGap;
    constexpr int statusTop = checkTop + kSettingsControlHeight;
    constexpr int buttonsTop = statusTop + labelHeight + labelGap;
    constexpr int buttonWidth = SettingsStyle::dialogButtonWidth;
    constexpr int cancelLeft = width - inset - buttonWidth;
    const auto scale = [dpi](int value) { return DpiScale(value, dpi); };
    RECT frame{0, 0, scale(width), scale(buttonsTop + kSettingsControlHeight + inset)};
    const DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
    AdjustWindowRectExForDpi(&frame, style, FALSE, WS_EX_DLGMODALFRAME, dpi);
    RECT ownerRect{};
    GetWindowRect(owner, &ownerRect);
    MONITORINFO monitor{sizeof(monitor)};
    const int windowWidth = frame.right - frame.left;
    const int windowHeight = frame.bottom - frame.top;
    int x = ownerRect.left + (ownerRect.right - ownerRect.left - windowWidth) / 2;
    int y = ownerRect.top + (ownerRect.bottom - ownerRect.top - windowHeight) / 2;
    if (GetMonitorInfoW(MonitorFromWindow(owner, MONITOR_DEFAULTTONEAREST), &monitor)) {
        x = std::clamp(x, static_cast<int>(monitor.rcWork.left),
                       (std::max)(static_cast<int>(monitor.rcWork.left), static_cast<int>(monitor.rcWork.right) - windowWidth));
        y = std::clamp(y, static_cast<int>(monitor.rcWork.top),
                       (std::max)(static_cast<int>(monitor.rcWork.top), static_cast<int>(monitor.rcWork.bottom) - windowHeight));
    }

    const DWORD readingStyle = IsRtlUiLanguage(language) ? WS_EX_RTLREADING : 0;
    session.background = CreateSolidBrush(SettingsColorRef(session.palette.colBg));
    session.field = CreateSolidBrush(SettingsColorRef(session.palette.colCtlBg));
    HWND dialog = CreateWindowExW(WS_EX_DLGMODALFRAME | readingStyle, windowClass, existing ? strings.edit : strings.newAlias,
        style, x, y, windowWidth, windowHeight, owner, nullptr, GetModInstanceHandle(), &session);
    if (!dialog) {
        DeleteObject(session.field);
        DeleteObject(session.background);
        return std::nullopt;
    }
    ApplyWin11SettingsWindowFrame(dialog, light);

    const auto makeFont = [dpi](float size) {
        return CreateFontW(-static_cast<int>(std::lround(DpiScaleF(size, dpi))), 0, 0, 0,
            FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, GetPreferredFluentFontFamily());
    };
    HFONT labelFont = makeFont(SettingsStyle::labelSize);
    HFONT buttonFont = makeFont(SettingsStyle::controlTextSize);
    auto addControl = [&](const wchar_t* kind, const wchar_t* text, DWORD flags, int left, int top,
                          int w, int h, int id, HFONT font) {
        const DWORD exStyle = wcscmp(kind, L"EDIT") == 0 ? 0 : readingStyle;
        HWND control = CreateWindowExW(exStyle, kind, text, WS_CHILD | WS_VISIBLE | flags, scale(left), scale(top),
            scale(w), scale(h), dialog, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)), GetModInstanceHandle(), nullptr);
        if (control && font) SendMessageW(control, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        return control;
    };
    const auto addField = [&](int id, int top, const wchar_t* label, const wchar_t* value) {
        constexpr int fieldInset = SettingsStyle::dialogFieldInset;
        addControl(L"STATIC", label, SS_CENTERIMAGE, inset, top, width - 2 * inset, labelHeight, 0, labelFont);
        return addControl(L"EDIT", value, WS_TABSTOP | ES_AUTOHSCROLL, inset + fieldInset,
            top + labelHeight + labelGap + SettingsStyle::textInset, width - 2 * (inset + fieldInset),
            fieldWindowHeight, id, labelFont);
    };
    session.name = addField(101, inset, strings.keyword, existing ? existing->alias.c_str() : L"");
    session.target = addField(102, targetTop, strings.command, existing ? existing->command.c_str() : L"");
    session.admin = addControl(L"BUTTON", strings.elevate, WS_TABSTOP | BS_AUTOCHECKBOX,
        inset, checkTop, width - 2 * inset, kSettingsControlHeight, 103, labelFont);
    if (existing && existing->runAsAdmin) SendMessageW(session.admin, BM_SETCHECK, BST_CHECKED, 0);
    session.status = addControl(L"STATIC", L"", SS_CENTERIMAGE, inset, statusTop, width - 2 * inset, labelHeight, 0, buttonFont);
    addControl(L"BUTTON", existing ? strings.save : strings.add, WS_TABSTOP | BS_OWNERDRAW,
        cancelLeft - SettingsStyle::controlGap - buttonWidth, buttonsTop, buttonWidth, kSettingsControlHeight, IDOK, buttonFont);
    addControl(L"BUTTON", settingsText.cpCancel, WS_TABSTOP | BS_OWNERDRAW,
        cancelLeft, buttonsTop, buttonWidth, kSettingsControlHeight, IDCANCEL, buttonFont);

    EnableWindow(owner, FALSE);
    ShowWindow(dialog, SW_SHOWNORMAL);
    UpdateWindow(dialog);
    SetFocus(session.name);
    if (existing) SendMessageW(session.name, EM_SETSEL, 0, -1);

    MSG msg{};
    while (!session.done && GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            SendMessageW(dialog, WM_COMMAND, IDCANCEL, 0);
        } else if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN) {
            SendMessageW(dialog, WM_COMMAND, GetDlgCtrlID(GetFocus()) == IDCANCEL ? IDCANCEL : IDOK, 0);
        } else if (!IsDialogMessageW(dialog, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    if (msg.message == WM_QUIT) PostQuitMessage(static_cast<int>(msg.wParam));
    if (IsWindow(dialog)) DestroyWindow(dialog);
    DeleteObject(labelFont);
    DeleteObject(buttonFont);
    DeleteObject(session.background);
    DeleteObject(session.field);
    if (IsWindow(owner)) {
        EnableWindow(owner, TRUE);
        SetForegroundWindow(owner);
    }
    if (session.confirmed) return std::move(session.result);
    return std::nullopt;
}

LRESULT CALLBACK Win11SettingsWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<Win11SettingsState*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    if (uMsg == g_msgToggle && g_msgToggle != 0 && wParam == kActionReloadSettings && st) {
        LoadSettings(false);
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            st->settings = g_settings;
        }
        st->isLight = (st->settings.colorMode == ColorMode::Light) ? true
                    : ((st->settings.colorMode == ColorMode::Dark) ? false : IsSystemAppLightTheme());
        ApplyWin11SettingsWindowFrame(hWnd, st->isLight, st->settings.macOsUi, st->settings.macOsTheme == L"macos_liquid_glass");
        InvalidateRect(hWnd, nullptr, FALSE);
        return 0;
    }
    switch (uMsg) {
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            st = reinterpret_cast<Win11SettingsState*>(cs->lpCreateParams);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(st));
            if (st) {
                st->hWnd = hWnd;
                if (const UINT windowDpi = GetDpiForWindow(hWnd)) st->dpi = windowDpi;
                ApplyWin11SettingsWindowFrame(hWnd, st->isLight, st->settings.macOsUi, st->settings.macOsTheme == L"macos_liquid_glass");
                st->hAppIcon = LoadCustomRunIcon(DpiScale(kSettingsEmblemSize, st->dpi));
                if (st->hAppIcon) {
                    SendMessageW(hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(st->hAppIcon));
                    SendMessageW(hWnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(st->hAppIcon));
                }
            }
            return 0;
        }
        case WM_NCCALCSIZE:
            if (wParam == TRUE && st && st->settings.macOsUi) {
                return 0; // Borderless macOS 27 window: removes Windows titlebar & [-][□][×] completely
            }
            return DefWindowProcW(hWnd, uMsg, wParam, lParam);
        case WM_NCHITTEST: {
            LRESULT hit = DefWindowProcW(hWnd, uMsg, wParam, lParam);
            if (hit == HTCLIENT && st && st->settings.macOsUi) {
                POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
                ScreenToClient(hWnd, &pt);
                if (pt.y < DpiScale(52, st->dpi)) {
                    bool onControl = false;
                    for (const auto& h : st->hits) {
                        if (PtInRect(&h.rc, pt)) { onControl = true; break; }
                    }
                    if (!onControl) return HTCAPTION;
                }
            }
            return hit;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_GETMINMAXINFO: {
            auto* limits = reinterpret_cast<MINMAXINFO*>(lParam);
            const UINT dpi = st ? st->dpi : GetDpiForSystem();
            MONITORINFO monitor{sizeof(monitor)};
            if (GetMonitorInfoW(MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST), &monitor)) {
                limits->ptMinTrackSize.x = (std::min)(monitor.rcWork.right - monitor.rcWork.left,
                    static_cast<LONG>(DpiScale(SettingsStyle::minWidth, dpi)));
                limits->ptMinTrackSize.y = (std::min)(monitor.rcWork.bottom - monitor.rcWork.top,
                    static_cast<LONG>(DpiScale(SettingsStyle::minHeight, dpi)));
            }
            return 0;
        }
        case WM_DPICHANGED: {
            if (!st) break;
            const UINT dpi = HIWORD(wParam);
            st->scrollY = MulDiv(st->scrollY, dpi, st->dpi);
            st->dpi = dpi;
            const auto& rect = *reinterpret_cast<const RECT*>(lParam);
            SetWindowPos(hWnd, nullptr, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }
        case WM_SIZE: {
            if (st && st->pHwndRT && wParam != SIZE_MINIMIZED) {
                UINT nw = LOWORD(lParam);
                UINT nh = HIWORD(lParam);
                if (nw > 0 && nh > 0) {
                    st->pHwndRT->Resize(D2D1::SizeU(nw, nh));
                }
            }
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }
        case WM_PAINT:
            PaintWin11SettingsWindow(hWnd, st);
            return 0;
        case WM_MOUSEWHEEL: {
            if (st) {
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                st->scrollY = std::clamp(st->scrollY - (delta / 3), 0, st->maxScrollY);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (st && st->activeTab == 5 && !IsRectEmpty(&st->rcGlassSliderTrack)) {
                POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
                if (PtInRect(&st->rcGlassSliderTrack, pt)) {
                    st->draggingGlassSlider = true;
                    SetCapture(hWnd);
                    float pad = DpiScaleF(8.5f, st->dpi);
                    float tL = st->rcGlassSliderTrack.left + pad;
                    float tR = st->rcGlassSliderTrack.right - pad;
                    int val = std::clamp(static_cast<int>(std::lround(((pt.x - tL) / (std::max)(1.0f, tR - tL)) * 100.0f)), 0, 100);
                    if (val != st->settings.macOsGlassTint) {
                        st->settings.macOsGlassTint = val;
                        Wh_SetIntValue(GetUserOverrideKey(L"macOsGlassTint").c_str(), val);
                        LoadSettings(false);
                        InvalidateRect(hWnd, nullptr, FALSE);
                        BroadcastReloadToAllModernRunDialogs();
                    }
                    return 0;
                }
            }
            return 0;
        }
        case WM_CAPTURECHANGED:
            if (st) st->draggingGlassSlider = false;
            return 0;
        case WM_MOUSEMOVE: {
            if (st) {
                POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
                if (st->draggingGlassSlider) {
                    if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
                        st->draggingGlassSlider = false;
                        ReleaseCapture();
                        return 0;
                    }
                    float pad = DpiScaleF(8.5f, st->dpi);
                    float tL = st->rcGlassSliderTrack.left + pad;
                    float tR = st->rcGlassSliderTrack.right - pad;
                    int val = std::clamp(static_cast<int>(std::lround(((pt.x - tL) / (std::max)(1.0f, tR - tL)) * 100.0f)), 0, 100);
                    if (val != st->settings.macOsGlassTint) {
                        st->settings.macOsGlassTint = val;
                        Wh_SetIntValue(GetUserOverrideKey(L"macOsGlassTint").c_str(), val);
                        LoadSettings(false);
                        InvalidateRect(hWnd, nullptr, FALSE);
                        BroadcastReloadToAllModernRunDialogs();
                    }
                    return 0;
                }
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hWnd, 0};
                TrackMouseEvent(&track);
                int newHov = 0;
                for (const auto& h : st->hits) {
                    if (PtInRect(&h.rc, pt)) { newHov = h.id; break; }
                }
                if (newHov != st->hoveredId) {
                    st->hoveredId = newHov;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (st && st->hoveredId != 0) {
                st->hoveredId = 0;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP: {
            if (!st) return 0;
            if (st->draggingGlassSlider) {
                st->draggingGlassSlider = false;
                ReleaseCapture();
                return 0;
            }
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            SettingsLocalizedStrings ls = GetSettingsLocalizedStrings(st->settings.language);
            const bool rtl = IsRtlUiLanguage(st->settings.language);
            for (const auto& hit : st->hits) {
                if (!PtInRect(&hit.rc, pt)) continue;
                int id = hit.id;
                bool changed = false;

                if (id >= kSettingsGroupHitBase && id < kSettingsGroupHitBase + static_cast<int>(SettingsGroup::Count)) {
                    auto& collapsed = st->collapsedGroups[id - kSettingsGroupHitBase];
                    collapsed = !collapsed;
                    st->hoveredId = 0;
                    InvalidateRect(hWnd, nullptr, FALSE);
                    return 0;
                }
                if (id >= 1000 && id <= 1005) {
                    st->activeTab = hit.intVal;
                    st->scrollY = 0;
                    InvalidateRect(hWnd, nullptr, FALSE);
                    return 0;
                }
                if (id == 2000) {
                    const auto& optionDetails = GetSettingsOptionDetails(st->settings.language);
                    std::vector<std::pair<int, std::wstring>> opts;
                    opts.reserve(std::size(kThemePresets));
                    for (size_t i = 0; i < std::size(kThemePresets); ++i) {
                        opts.emplace_back(static_cast<int>(i + 1), GetThemeSettingLabel(i, optionDetails, ls.custom));
                    }
                    const int selected = static_cast<int>(GetThemePresetIndex(st->settings.themePreset) + 1);
                    const int choice = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, selected, st->isLight, st->dpi, rtl);
                    if (choice >= 1 && choice <= static_cast<int>(std::size(kThemePresets))) {
                        const auto& preset = kThemePresets[choice - 1];
                        Wh_SetStringValue(GetUserOverrideKey(L"themePreset").c_str(), preset.key);
                        if (std::wstring_view(preset.key) != L"custom") {
                            Wh_SetStringValue(GetUserOverrideKey(L"customBgColor").c_str(), L"__NONE__");
                            Wh_SetStringValue(GetUserOverrideKey(L"customBorderColor").c_str(), L"__NONE__");
                            Wh_SetIntValue(GetUserOverrideKey(L"customCornerRadius").c_str(), -1);
                        }
                        changed = true;
                    }
                } else if (id == 2100) {
                    std::vector<std::pair<int, std::wstring>> opts = {
                        { 1, ls.colorAuto },
                        { 2, ls.colorDark },
                        { 3, ls.colorLight }
                    };
                    int curIdx = (st->settings.colorMode == ColorMode::Dark) ? 2 : ((st->settings.colorMode == ColorMode::Light) ? 3 : 1);
                    int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, curIdx, st->isLight, st->dpi, rtl);
                    if (sel >= 1 && sel <= 3) {
                        static const wchar_t* kC[] = { L"", L"auto", L"dark", L"light" };
                        Wh_SetStringValue(GetUserOverrideKey(L"colorMode").c_str(), kC[sel]);
                        changed = true;
                    }
                } else if (id == 2201) {
                    COLORREF initRgb = RGB(30, 30, 36);
                    TryParseHexColor(st->settings.customBgColor, &initRgb);
                    COLORREF picked = 0;
                    if (PickColorViaWinUI3Dialog(hWnd, initRgb, st->isLight, ls, st->dpi, &picked)) {
                        Wh_SetStringValue(GetUserOverrideKey(L"customBgColor").c_str(), FormatHexColor(picked).c_str());
                        changed = true;
                    }
                } else if (id == 2202) {
                    Wh_SetStringValue(GetUserOverrideKey(L"customBgColor").c_str(), L"__NONE__");
                    changed = true;
                } else if (id == 2203) {
                    COLORREF initRgb = RGB(80, 90, 110);
                    TryParseHexColor(st->settings.customBorderColor, &initRgb);
                    COLORREF picked = 0;
                    if (PickColorViaWinUI3Dialog(hWnd, initRgb, st->isLight, ls, st->dpi, &picked)) {
                        Wh_SetStringValue(GetUserOverrideKey(L"customBorderColor").c_str(), FormatHexColor(picked).c_str());
                        changed = true;
                    }
                } else if (id == 2204) {
                    Wh_SetStringValue(GetUserOverrideKey(L"customBorderColor").c_str(), L"__NONE__");
                    changed = true;
                } else if (id == 2210 || id == 2211 || id == 2212) {
                    int cur = (st->settings.customCornerRadius < 0) ? 14 : st->settings.customCornerRadius;
                    int next = (id == 2212) ? -1 : std::clamp(cur + (id == 2211 ? 2 : -2), 0, 28);
                    Wh_SetIntValue(GetUserOverrideKey(L"customCornerRadius").c_str(), next);
                    changed = true;
                } else if (id == 2213 || id == 2214 || id == 2215) {
                    const int current = st->settings.innerCornerRadius;
                    const int radius = current < 0 ? 14 : current;
                    const int next = id == 2215 ? -1 : std::clamp(radius + (id == 2214 ? 1 : -1), 0, 28);
                    changed = next != current &&
                        Wh_SetIntValue(GetUserOverrideKey(L"innerCornerRadius").c_str(), next);
                } else if (id == 2220) {
                    wchar_t fileBuf[MAX_PATH * 2] = {};
                    std::wstring initDir;
                    if (!st->settings.customBackgroundPath.empty()) {
                        size_t slash = st->settings.customBackgroundPath.find_last_of(L"\\/");
                        if (slash != std::wstring::npos && slash > 0) {
                            initDir = st->settings.customBackgroundPath.substr(0, slash);
                        }
                    }
                    if (initDir.empty()) {
                        PWSTR picPath = nullptr;
                        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Pictures, 0, nullptr, &picPath)) && picPath) {
                            initDir = picPath;
                            CoTaskMemFree(picPath);
                        } else {
                            wchar_t prof[MAX_PATH] = {};
                            if (GetEnvironmentVariableW(L"USERPROFILE", prof, ARRAYSIZE(prof)) > 0) {
                                initDir = std::wstring(prof) + L"\\Pictures";
                            }
                        }
                    }
                    OPENFILENAMEW ofn = { sizeof(ofn) };
                    ofn.hwndOwner = hWnd;
                    const auto formats = L"*.png;*.jpg;*.jpeg;*.gif;*.bmp;*.webp";
                    std::wstring fileFilter;
                    for (const auto* part : {ls.backgroundFiles, formats, ls.allFiles, L"*.*"}) {
                        fileFilter.append(part).push_back(L'\0');
                    }
                    ofn.lpstrFilter = fileFilter.c_str();
                    ofn.lpstrFile = fileBuf;
                    ofn.nMaxFile = ARRAYSIZE(fileBuf);
                    ofn.lpstrInitialDir = initDir.empty() ? nullptr : initDir.c_str();
                    ofn.lpstrTitle = ls.ofnTitle;
                    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
                    if (GetOpenFileNameW(&ofn) && fileBuf[0] != L'\0') {
                        Wh_SetStringValue(GetUserOverrideKey(L"customBackgroundPath").c_str(), fileBuf);
                        changed = true;
                    }
                } else if (id == 2221) {
                    Wh_SetStringValue(GetUserOverrideKey(L"customBackgroundPath").c_str(), L"__NONE__");
                    changed = true;
                } else if (id == 2225 || id == 2226 || id == 2227) {
                    const int nextOp = id == 2227 ? kDefaultBackgroundOpacityPercent
                        : std::clamp(st->settings.backgroundOpacityPercent + (id == 2226 ? 10 : -10),
                                     kMinBackgroundOpacityPercent, 100);
                    Wh_SetIntValue(GetUserOverrideKey(L"backgroundOpacityPercent").c_str(), nextOp);
                    changed = true;
                } else if (id == 2230) {
                    const auto borders = GetWindowBorderStrings(st->settings.language);
                    std::vector<std::pair<int, std::wstring>> options;
                    for (int i = 0; i < static_cast<int>(kWindowBorderModeValues.size()); ++i) {
                        options.emplace_back(i + 1, borders.labels[i]);
                    }
                    const int current = static_cast<int>(st->settings.windowBorderMode) + 1;
                    const int selected = ShowWinUI3ComboFlyout(hWnd, hit.rc, options, current, st->isLight, st->dpi, rtl);
                    if (selected >= 1 && selected <= static_cast<int>(kWindowBorderModeValues.size()) && selected != current) {
                        changed = Wh_SetStringValue(GetUserOverrideKey(L"windowBorderMode").c_str(),
                                                    kWindowBorderModeValues[selected - 1]);
                    }
                } else if (id == 2300) {
                    std::vector<std::pair<int, std::wstring>> opts = {
                        { 1, ls.autoLbl },
                        { 2, ls.posBL },
                        { 3, ls.posBC },
                        { 4, ls.posBR },
                        { 5, ls.posTL },
                        { 6, ls.posTC },
                        { 7, ls.posTR },
                        { 8, ls.posCenter }
                    };
                    static const wchar_t* kP[] = { L"", L"auto", L"bottom_left", L"bottom_center", L"bottom_right", L"top_left", L"top_center", L"top_right", L"center" };
                    int curIdx = 1;
                    for (int k = 1; k <= 8; ++k) if (st->settings.dialogPosition == kP[k]) curIdx = k;
                    int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, curIdx, st->isLight, st->dpi, rtl);
                    if (sel >= 1 && sel <= 8) {
                        Wh_SetStringValue(GetUserOverrideKey(L"dialogPosition").c_str(), kP[sel]);
                        Wh_SetIntValue(GetUserOverrideKey(L"hasSavedPos").c_str(), 0);
                        changed = true;
                    }
                } else if (id == 2401) {
                    const auto layoutStrings = GetLayoutLocalizedStrings(st->settings.language);
                    std::vector<std::pair<int, std::wstring>> opts = {
                        { 1, layoutStrings.options[0] },
                        { 2, layoutStrings.options[1] },
                        { 3, layoutStrings.options[2] },
                    };
                    int current = static_cast<int>(st->settings.dialogLayout) + 1;
                    int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, current, st->isLight, st->dpi, rtl);
                    if (sel >= 1 && sel <= 3 && sel != current) {
                        changed = Wh_SetStringValue(GetUserOverrideKey(L"dialogLayout").c_str(), kDialogLayoutValues[sel - 1]);
                    }
                } else if (id == 2403) {
                    Wh_SetIntValue(GetUserOverrideKey(L"rememberPosition").c_str(), st->settings.rememberPosition ? 0 : 1);
                    changed = true;
                } else if (id == 2411) {
                    const auto& str = GetRunDisplaySettingStrings(st->settings.language);
                    const std::vector<std::pair<int, std::wstring>> opts{
                        {1, str.widthOptions0}, {2, str.widthOptions1}, {3, str.widthOptions2}
                    };
                    const int current = static_cast<int>(st->settings.dialogWidthPreset) + 1;
                    const int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, current, st->isLight, st->dpi, rtl);
                    if (sel >= 1 && sel <= 3 && sel != current) {
                        constexpr std::array keys{L"default", L"narrow", L"wide"};
                        changed = Wh_SetStringValue(GetUserOverrideKey(L"dialogWidthPreset").c_str(), keys[sel - 1]);
                    }
                } else if (id == 2410) {
                    const auto& optionDetails = GetSettingsOptionDetails(st->settings.language);
                    std::vector<std::pair<int, std::wstring>> opts;
                    opts.reserve(kInterfaceScaleChoices.size());
                    for (size_t i = 0; i < kInterfaceScaleChoices.size(); ++i) {
                        opts.emplace_back(kInterfaceScaleChoices[i], GetInterfaceScaleLabel(kInterfaceScaleChoices[i], optionDetails));
                    }
                    int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, st->settings.uiScalePercent, st->isLight, st->dpi, rtl);
                    if (sel >= 85 && sel <= 120) {
                        Wh_SetIntValue(GetUserOverrideKey(L"uiScalePercent").c_str(), sel);
                        changed = true;
                    }
                } else if (id >= kHideActionRowBase &&
                           id < kHideActionRowBase + static_cast<int>(kRunActionCount)) {
                    size_t action = static_cast<size_t>(id - kHideActionRowBase);
                    changed = Wh_SetIntValue(GetUserOverrideKey(kHiddenActionKeys[action]).c_str(),
                                             st->settings.hiddenActions[action] ? 0 : 1);
                } else if (id == 2501) {
                    Wh_SetIntValue(GetUserOverrideKey(L"maxHistoryItems").c_str(), (st->settings.maxHistoryItems > 0) ? 0 : 20);
                    changed = true;
                } else if (id == 2502) {
                    Wh_SetIntValue(GetUserOverrideKey(L"clearInitialInput").c_str(), st->settings.clearInitialInput ? 0 : 1);
                    changed = true;
                } else if (id == 2503) {
                    bool nextAdmin = !st->settings.runAsAdmin;
                    if (nextAdmin) {
                        int res = MessageBoxW(hWnd,
                            ls.adminMsg,
                            ls.adminWarnTitle,
                            MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2);
                        if (res != IDYES) return 0;
                    }
                    Wh_SetIntValue(GetUserOverrideKey(L"runAsAdmin").c_str(), nextAdmin ? 1 : 0);
                    changed = true;
                } else if (id == 2507) {
                    const auto& str = GetRunDisplaySettingStrings(st->settings.language);
                    const std::vector<std::pair<int, std::wstring>> opts{{1, str.panel}, {2, str.field}};
                    const int current = st->settings.inlineAdminIndicator ? 2 : 1;
                    const int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, current, st->isLight, st->dpi, rtl);
                    if (sel >= 1 && sel <= 2 && sel != current) {
                        changed = Wh_SetStringValue(GetUserOverrideKey(L"adminIndicatorPlacement").c_str(),
                                                    sel == 2 ? L"field" : L"panel");
                    }
                } else if (id == 2508) {
                    changed = Wh_SetIntValue(GetUserOverrideKey(L"ctrlEnterSwitchesPrivileges").c_str(),
                                             st->settings.ctrlEnterSwitchesPrivileges ? 0 : 1);
                } else if (id == 2504) {
                    Wh_SetIntValue(GetUserOverrideKey(L"showTimestamp").c_str(), st->settings.showTimestamp ? 0 : 1);
                    changed = true;
                } else if (id == 2505) {
                    Wh_SetIntValue(GetUserOverrideKey(L"closeOnClickOutside").c_str(), st->settings.closeOnClickOutside ? 0 : 1);
                    changed = true;
                } else if (id == 2506) {
                    const auto taskbar = GetTaskbarIconStrings(st->settings.language);
                    const int current = static_cast<int>(st->settings.taskbarIconMode) + 1;
                    const std::vector<std::pair<int, std::wstring>> opts{
                        {1, taskbar.options[0]}, {2, taskbar.options[1]}, {3, taskbar.options[2]}
                    };
                    const int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, current, st->isLight, st->dpi, rtl);
                    if (sel >= 1 && sel <= static_cast<int>(kTaskbarIconModeValues.size()) && sel != current) {
                        changed = Wh_SetStringValue(GetUserOverrideKey(L"taskbarClickAction").c_str(), kTaskbarIconModeValues[sel - 1]);
                    }
                } else if (id == 2510) {
                    ClearCurrentUserStoredHistory();
                    changed = true;
                } else if (id == kCommandAddHit ||
                           (id >= kCommandEditHitBase && id < kCommandEditHitBase + static_cast<int>(kMaxSettingsCommands))) {
                    auto list = st->settings.customAliases;
                    const int editIndex = id == kCommandAddHit ? -1 : hit.intVal;
                    if (editIndex < static_cast<int>(list.size())) {
                        auto command = ShowCommandEditor(hWnd, st->isLight, st->settings.language, st->dpi, list, editIndex);
                        if (!IsWindow(hWnd)) return 0;
                        if (command) {
                            if (editIndex >= 0) {
                                list[editIndex] = std::move(*command);
                                changed = true;
                            } else {
                                const auto duplicate = std::find_if(list.begin(), list.end(), [&](const auto& item) {
                                    return _wcsicmp(item.alias.c_str(), command->alias.c_str()) == 0;
                                });
                                if (duplicate != list.end()) {
                                    *duplicate = std::move(*command);
                                    changed = true;
                                } else if (list.size() < kMaxSettingsCommands) {
                                    list.push_back(std::move(*command));
                                    changed = true;
                                }
                            }
                            if (changed) SaveInAppAliasesOverride(list);
                        }
                    }
                } else if (id >= 2800 && id < 2900) {
                    int idx = hit.intVal;
                    if (idx >= 0 && idx < (int)st->settings.customAliases.size()) {
                        auto list = st->settings.customAliases;
                        list[idx].runAsAdmin = !list[idx].runAsAdmin;
                        SaveInAppAliasesOverride(list);
                        changed = true;
                    }
                } else if (id >= 2900 && id < 3000) {
                    int idx = hit.intVal;
                    if (idx >= 0 && idx < (int)st->settings.customAliases.size()) {
                        auto list = st->settings.customAliases;
                        list.erase(list.begin() + idx);
                        SaveInAppAliasesOverride(list);
                        changed = true;
                    }
                } else if (id >= 2600 && id <= 2621) {
                    Wh_SetStringValue(GetUserOverrideKey(L"language").c_str(), hit.strVal.c_str());
                    changed = true;
                } else if (id == kMacOsCloseHit) {
                    PostMessageW(hWnd, WM_CLOSE, 0, 0);
                    return 0;
                } else if (id == kMacOsMinHit) {
                    ShowWindow(hWnd, SW_MINIMIZE);
                    return 0;
                } else if (id == kMacOsMaxHit) {
                    ShowWindow(hWnd, IsZoomed(hWnd) ? SW_RESTORE : SW_MAXIMIZE);
                    return 0;
                } else if (id == kExpMacOsToggleHit) {
                    const bool nextMac = !st->settings.macOsUi;
                    Wh_SetIntValue(GetUserOverrideKey(L"macOsUi").c_str(), nextMac ? 1 : 0);
                    // Auto-switch default font to San Francisco when enabling macOS 27 (and back to Segoe UI when off)
                    Wh_SetStringValue(GetUserOverrideKey(L"uiFontFamily").c_str(), nextMac ? L"sf_pro" : L"segoe_ui");
                    LoadSettings(false);
                    // Safe restart: close all open Run dialogs (NEVER restart explorer.exe) and restart Settings window
                    CloseAllModernRunDialogs();
                    if (HWND hHost = g_hSettingsHostWnd.load()) {
                        PostMessageW(hHost, kRestartSettingsWindow, 5 /*Experimental tab*/, 0);
                    }
                    return 0;
                } else if (id == kExpMacOsThemeHit) {
                    const auto expStrings = GetExperimentalSettingsStrings(st->settings.language);
                    const int current = (st->settings.macOsTheme == L"macos_liquid_glass") ? 2 : 1;
                    const std::vector<std::pair<int, std::wstring>> opts{
                        {1, expStrings.macOsThemeDefault}, {2, expStrings.macOsThemeGlass}
                    };
                    const int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, current, st->isLight, st->dpi, rtl);
                    if ((sel == 1 || sel == 2) && sel != current) {
                        Wh_SetStringValue(GetUserOverrideKey(L"macOsTheme").c_str(),
                                          sel == 2 ? L"macos_liquid_glass" : L"macos_default");
                        LoadSettings(false);
                        CloseAllModernRunDialogs();
                        if (HWND hHost = g_hSettingsHostWnd.load()) {
                            PostMessageW(hHost, kRestartSettingsWindow, 5 /*Experimental tab*/, 0);
                        }
                        return 0;
                    }
                } else if (id == kExpFontComboHit) {
                    const auto expStrings = GetExperimentalSettingsStrings(st->settings.language);
                    const int current = (st->settings.uiFontFamily == L"sf_pro") ? 2 : 1;
                    const std::vector<std::pair<int, std::wstring>> opts{
                        {1, expStrings.fontWindows}, {2, expStrings.fontMacOs}
                    };
                    const int sel = ShowWinUI3ComboFlyout(hWnd, hit.rc, opts, current, st->isLight, st->dpi, rtl);
                    if ((sel == 1 || sel == 2) && sel != current) {
                        Wh_SetStringValue(GetUserOverrideKey(L"uiFontFamily").c_str(), sel == 2 ? L"sf_pro" : L"segoe_ui");
                        LoadSettings(false);
                        CloseAllModernRunDialogs();
                        if (HWND hHost = g_hSettingsHostWnd.load()) {
                            PostMessageW(hHost, kRestartSettingsWindow, 5 /*Experimental tab*/, 0);
                        }
                        return 0;
                    }
                }

                if (changed) {
                    LoadSettings(false);
                    {
                        std::lock_guard<std::mutex> lock(g_settingsMutex);
                        st->settings = g_settings;
                    }
                    st->isLight = (st->settings.colorMode == ColorMode::Light) ? true
                                : ((st->settings.colorMode == ColorMode::Dark) ? false : IsSystemAppLightTheme());
                    SetWindowTextW(hWnd, GetSettingsLocalizedStrings(st->settings.language).winTitle);
                    ApplyWin11SettingsWindowFrame(hWnd, st->isLight, st->settings.macOsUi, st->settings.macOsTheme == L"macos_liquid_glass");
                    InvalidateRect(hWnd, nullptr, FALSE);
                    BroadcastReloadToAllModernRunDialogs();
                }
                break;
            }
            return 0;
        }
        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;
        case WM_NCDESTROY: {
            HWND expected = hWnd;
            const bool wasSettingsWindow = g_hWin11SettingsWnd.compare_exchange_strong(expected, nullptr);
            if (st && st->hActionTooltip) {
                DestroyWindow(st->hActionTooltip);
                st->hActionTooltip = nullptr;
            }
            if (st && st->pHwndRT) {
                st->pHwndRT->Release();
                st->pHwndRT = nullptr;
            }
            if (st && st->hAppIcon) {
                DestroyIcon(st->hAppIcon);
                st->hAppIcon = nullptr;
            }
            if (wasSettingsWindow) {
                delete st;
            }
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

void ShowModernRunSettingsWindow(HWND hWnd, int command) {
    ShowWindow(hWnd, command);
    if (!IsWindowVisible(hWnd)) {
        // A tool process started hidden can inherit SW_HIDE for its first ShowWindow call.
        SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
}

void ShowOrFocusWin11SettingsWindow(int initialTab = 0) {
    if (g_unloading.load() || !g_win11SettingsClassRegistered) return;
    HWND hExisting = g_hWin11SettingsWnd.load();
    if (hExisting && IsWindow(hExisting)) {
        ShowModernRunSettingsWindow(hExisting, IsIconic(hExisting) ? SW_RESTORE : SW_SHOW);
        BringWindowToTop(hExisting);
        SetForegroundWindow(hExisting);
        return;
    }
    EnsureGraphicsAndIconsInitialized();
    LoadSettings(false);
    auto* st = new Win11SettingsState();
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        st->settings = g_settings;
    }
    POINT curPt = { 0, 0 };
    GetCursorPos(&curPt);
    HMONITOR hMon = MonitorFromPoint(curPt, MONITOR_DEFAULTTOPRIMARY);
    const UINT dpi = GetDpiForSystem();
    st->dpi = dpi;
    st->activeTab = std::clamp(initialTab, 0, 5);
    st->isLight = (st->settings.colorMode == ColorMode::Light) ? true
                : ((st->settings.colorMode == ColorMode::Dark) ? false : IsSystemAppLightTheme());

    MONITORINFO mi{sizeof(mi)};
    RECT workArea{};
    if (GetMonitorInfoW(hMon, &mi)) workArea = mi.rcWork;
    else SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    auto windowRect = [&](UINT targetDpi) {
        const LONG width = (std::min)(static_cast<LONG>(DpiScale(SettingsStyle::windowWidth, targetDpi)), workArea.right - workArea.left);
        const LONG height = (std::min)(static_cast<LONG>(DpiScale(SettingsStyle::windowHeight, targetDpi)), workArea.bottom - workArea.top);
        const LONG x = workArea.left + (workArea.right - workArea.left - width) / 2;
        const LONG y = workArea.top + (workArea.bottom - workArea.top - height) / 2;
        return RECT{x, y, x + width, y + height};
    };
    const auto rect = windowRect(dpi);

    SettingsLocalizedStrings lsInit = GetSettingsLocalizedStrings(st->settings.language);
    // WS_POPUP without WS_THICKFRAME eliminates the thick white DWM border on macOS 27 mode
    const DWORD winStyle = st->settings.macOsUi
        ? (WS_POPUP | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU)
        : (WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX);
    HWND hWnd = CreateWindowExW(
        WS_EX_APPWINDOW, kWin11SettingsClassName,
        lsInit.winTitle,
        winStyle,
        rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, GetModInstanceHandle(), st);
    if (!hWnd) {
        Wh_Log(L"Could not create the Modern Run Settings window (err=%lu)", GetLastError());
        delete st;
        return;
    }
    if (st->dpi != dpi) {
        const auto actual = windowRect(st->dpi);
        SetWindowPos(hWnd, nullptr, actual.left, actual.top, actual.right - actual.left, actual.bottom - actual.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
    g_hWin11SettingsWnd.store(hWnd);
    ShowModernRunSettingsWindow(hWnd, SW_SHOWNORMAL);
    UpdateWindow(hWnd);
    BringWindowToTop(hWnd);
    SetForegroundWindow(hWnd);
}

LRESULT CALLBACK SettingsHostWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == g_msgOpenSettings && g_msgOpenSettings != 0) {
        ShowOrFocusWin11SettingsWindow();
        return 1;
    }
    if (uMsg == kRestartSettingsWindow) {
        const int targetTab = static_cast<int>(wParam);
        if (HWND hSet = g_hWin11SettingsWnd.load(); hSet && IsWindow(hSet)) {
            DestroyWindow(hSet);
        }
        ShowOrFocusWin11SettingsWindow(targetTab);
        return 1;
    }
    if (uMsg == WM_CLOSE) {
        if (HWND hSet = g_hWin11SettingsWnd.load(); hSet && IsWindow(hSet)) {
            DestroyWindow(hSet);
        }
        DestroyWindow(hWnd);
        return 0;
    }
    if (uMsg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

DWORD WINAPI SettingsHostThreadProc(LPVOID) {
    // Create the queue before publishing the host window.
    MSG initMsg = {};
    PeekMessageW(&initMsg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    HINSTANCE hInst = GetModInstanceHandle();

    WNDCLASSEXW wcSet = { sizeof(wcSet) };
    wcSet.style = CS_HREDRAW | CS_VREDRAW;
    wcSet.lpfnWndProc = Win11SettingsWndProc;
    wcSet.hInstance = hInst;
    wcSet.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcSet.lpszClassName = kWin11SettingsClassName;
    if (RegisterClassExW(&wcSet)) {
        g_win11SettingsClassRegistered = true;
    } else if (GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        g_win11SettingsClassRegistered = true;
    } else {
        Wh_Log(L"Warning: RegisterClassExW(Win11Settings) failed (err=%lu)", GetLastError());
    }

    WNDCLASSEXW wcHost = { sizeof(wcHost) };
    wcHost.lpfnWndProc = SettingsHostWndProc;
    wcHost.hInstance = hInst;
    wcHost.lpszClassName = kSettingsHostClassName;
    if (RegisterClassExW(&wcHost)) {
        g_settingsHostClassRegistered = true;
    } else if (GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        g_settingsHostClassRegistered = true;
    } else {
        Wh_Log(L"Warning: RegisterClassExW(SettingsHost) failed (err=%lu)", GetLastError());
    }

    HWND hHost = nullptr;
    if (g_settingsHostClassRegistered && g_win11SettingsClassRegistered && !g_unloading.load()) {
        hHost = CreateWindowExW(
            WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kSettingsHostClassName, L"",
            WS_POPUP, -32000, -32000, 0, 0,
            nullptr, nullptr, hInst, nullptr);
    }

    if (hHost) {
        // Allow open-settings messages even if Windhawk runs elevated (e.g., portable mode).
        ChangeWindowMessageFilterEx(hHost, g_msgOpenSettings, MSGFLT_ALLOW, nullptr);
        g_hSettingsHostWnd.store(hHost);
        MSG msg = {};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        HWND expected = hHost;
        g_hSettingsHostWnd.compare_exchange_strong(expected, nullptr);
    } else {
        Wh_Log(L"Could not initialize the Modern Run Settings host (err=%lu)", GetLastError());
    }

    if (SUCCEEDED(com)) {
        CoUninitialize();
    }
    return 0;
}

void OpenModernSettingsApp(RunDialogState* state) {
    if (!state || g_unloading.load() || !g_msgOpenSettings) return;
    HWND hHost = FindWindowW(kSettingsHostClassName, nullptr);
    if (!hHost) {
        Wh_Log(L"Modern Run Settings host window not found");
        return;
    }
    DWORD pid = 0;
    if (GetWindowThreadProcessId(hHost, &pid) && pid != 0) {
        AllowSetForegroundWindow(pid);
    }
    if (PostMessageW(hHost, g_msgOpenSettings, 0, 0)) {
        CloseRunDialog(state->hDlg);
    }
}
void SetRunTaskbarButtonVisible(RunDialogState* state, bool visible) {
    const HRESULT apartment = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(apartment) && apartment != RPC_E_CHANGED_MODE) return;
    {
        winrt::com_ptr<ITaskbarList> taskbar;
        if (SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr, CLSCTX_INPROC_SERVER,
                                      IID_ITaskbarList, taskbar.put_void())) &&
            SUCCEEDED(taskbar->HrInit())) {
            if (visible) {
                state->taskbarButtonManuallyAdded = SUCCEEDED(taskbar->AddTab(state->hDlg));
            } else if (SUCCEEDED(taskbar->DeleteTab(state->hDlg))) {
                state->taskbarButtonManuallyAdded = false;
            }
        }
    }
    if (SUCCEEDED(apartment)) CoUninitialize();
}

void ApplyReloadedSettingsToDialog(RunDialogState* state) {
    if (!state || !state->hDlg || !IsWindow(state->hDlg)) return;
    LoadSettings(false);
    // Fast-path: if ONLY macOsGlassTint changed (slider drag), update live without moving window or re-capturing backdrop!
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        if (state->settings.macOsUi == g_settings.macOsUi &&
            state->settings.macOsTheme == g_settings.macOsTheme &&
            state->settings.themePreset == g_settings.themePreset &&
            state->settings.colorMode == g_settings.colorMode &&
            state->settings.dialogLayout == g_settings.dialogLayout &&
            state->settings.dialogPosition == g_settings.dialogPosition &&
            state->settings.uiScalePercent == g_settings.uiScalePercent &&
            state->settings.language == g_settings.language &&
            state->settings.backgroundOpacityPercent == g_settings.backgroundOpacityPercent &&
            state->settings.customCornerRadius == g_settings.customCornerRadius &&
            state->settings.innerCornerRadius == g_settings.innerCornerRadius &&
            state->settings.customBgColor == g_settings.customBgColor &&
            state->settings.customBorderColor == g_settings.customBorderColor &&
            state->settings.customBackgroundPath == g_settings.customBackgroundPath &&
            state->settings.runAsAdmin == g_settings.runAsAdmin &&
            state->settings.inlineAdminIndicator == g_settings.inlineAdminIndicator &&
            state->settings.rememberPosition == g_settings.rememberPosition &&
            state->settings.maxHistoryItems == g_settings.maxHistoryItems &&
            state->settings.showTimestamp == g_settings.showTimestamp &&
            state->settings.hiddenActions == g_settings.hiddenActions &&
            state->settings.uiFontFamily == g_settings.uiFontFamily &&
            state->settings.taskbarIconMode == g_settings.taskbarIconMode) {
            state->settings.macOsGlassTint = g_settings.macOsGlassTint;
            RefreshDialogVisual(state->hDlg, state);
            return;
        }
    }
    int oldHeight = state->totalHeight;
    const bool taskbarWasHidden = state->settings.taskbarIconMode == TaskbarIconMode::Hidden;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        state->settings = g_settings;
        state->i18n = g_i18n;
        state->actionWidthsAt96Dpi = {};
    }
    SyncNativeAdminCheckbox(state, state->settings.runAsAdmin);
    UpdateDialogEditFont(state);
    RefreshDialogRunIcons(state);
    ReloadCustomBackgroundMedia(state, false);
    LoadHistoryItems(state);
    std::wstring curText = GetEffectiveInputText(state->hModernEdit);
    UpdateAppSuggestionsForQuery(state, curText);
    RecomputeDialogMetrics(state);
    if (!state->settings.rememberPosition) {
        int dlgW = GetDlgWidth(state);
        int newX = state->normalX;
        int newY = state->normalY;
        bool anchoredTop = state->anchoredTop;
        GetDefaultTaskbarAnchoredPosition(state->hDlg, dlgW, state->totalHeight, state->dpi,
                                          &newX, &newY, &anchoredTop,
                                          UsesClassicAutoPosition(state->settings),
                                          EffectiveDialogPosition(state->settings));
        ClampDialogToMonitorWorkArea(state->hDlg, &newX, &newY, dlgW, state->totalHeight, state->dpi, false);
        state->normalX = newX;
        state->normalY = newY;
        state->renderX = newX;
        state->renderY = newY;
        state->anchoredTop = anchoredTop;
        state->userMoved = false;
        state->lastCommittedW = dlgW;
        state->hasCommittedPos = true;
        state->isInternalMove = true;
        SetWindowPos(state->hDlg, HWND_TOPMOST, newX, newY, dlgW, state->totalHeight, SWP_NOACTIVATE);
        state->isInternalMove = false;
    } else {
        ResizeDialogPreservingBottomAnchor(state, oldHeight);
    }
    ApplyWindowAppearance(state->hDlg, state);
    const bool taskbarIsHidden = state->settings.taskbarIconMode == TaskbarIconMode::Hidden;
    if (taskbarWasHidden != taskbarIsHidden && IsWindowVisible(state->hDlg)) {
        SetRunTaskbarButtonVisible(state, !taskbarIsHidden);
    }
    if (NeedsBackdropSnapshot(state)) {
        int dlgW = GetDlgWidth(state);
        CaptureCleanMonitorBackdrop(state->hDlg, true);
        state->backdropLightSample = SampleBackdropLuminanceFromSnap(
            state->normalX, state->normalY, dlgW, state->totalHeight, state->backdropLightSample);
        state->isLightMode = ResolveDialogLightContrast(state);
    }
    RefreshDialogVisual(state->hDlg, state);
    PresentDialogWindow(state->hDlg, state, true, state->normalX, state->normalY);
}

void UpdateDialogEditFont(RunDialogState* state) {
    if (!state) return;
    if (state->hFontEditCtl) {
        DeleteObject(state->hFontEditCtl);
    }
    int fontPx = (int)std::round(GetFontSizeSF(13.5f, state));
    state->hFontEditCtl = CreateFontW(
        -fontPx, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, GetPreferredFluentFontFamily());
    if (state->hModernEdit && IsWindow(state->hModernEdit)) {
        SendMessageW(state->hModernEdit, WM_SETFONT, (WPARAM)state->hFontEditCtl, FALSE);
    }
}

void RefreshDialogRunIcons(RunDialogState* state) {
    if (!state) return;
    const int barIconSize = DpiScaleS(kRunEmblemSize, state);
    if (!state->hRunIcon || state->runIconLoadedSize != barIconSize) {
        if (state->hRunIcon) {
            DestroyIcon(state->hRunIcon);
            state->hRunIcon = nullptr;
        }
        state->hRunIcon = LoadCustomRunIcon(barIconSize);
        state->runIconLoadedSize = barIconSize;
    }

    if (state->hDlg && IsWindow(state->hDlg)) {
        if (!state->hTaskbarIconSmall || !state->hTaskbarIconBig || state->taskbarIconLoadedDpi != (int)state->dpi) {
            int smPx = DpiScale(24, state->dpi);
            int bigPx = DpiScale(48, state->dpi);
            if (state->hTaskbarIconSmall) {
                DestroyIcon(state->hTaskbarIconSmall);
                state->hTaskbarIconSmall = nullptr;
            }
            if (state->hTaskbarIconBig) {
                DestroyIcon(state->hTaskbarIconBig);
                state->hTaskbarIconBig = nullptr;
            }
            state->hTaskbarIconSmall = LoadCustomRunIcon(smPx);
            state->hTaskbarIconBig = LoadCustomRunIcon(bigPx);
            state->taskbarIconLoadedDpi = (int)state->dpi;

            ApplyWindowTaskbarIconIdentity(state->hDlg);

            // Never add WS_CAPTION here! Adding WS_CAPTION on a visible dialog triggers win32kfull!xxxRedrawTitle
            // / WM_NCUAHDRAWCAPTION to paint the classic Aero Basic titlebar over the top of the window.
            g_internalIconChange = true;
            if (state->hTaskbarIconSmall) {
                SendMessageW(state->hDlg, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(state->hTaskbarIconSmall));
                SendMessageW(state->hDlg, WM_SETICON, ICON_SMALL2, reinterpret_cast<LPARAM>(state->hTaskbarIconSmall));
            }
            if (state->hTaskbarIconBig) {
                SendMessageW(state->hDlg, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(state->hTaskbarIconBig));
            }
            g_internalIconChange = false;

            NotifyTaskbarRedrawWindowIcon(state->hDlg);
        }
    }
}

void RecomputeDialogMetrics(RunDialogState* state) {
    if (!state) return;
    int barH = GetInputBarHeight(state);
    int gapH = GetDetachedGap(state);

    ClampScrollOffset(state);
    int visRowCount = GetVisibleRowCount(state);
    int padTop = GetListPadding(state);
    int padBot = GetListPadding(state, true);
    int rowH   = GetRowHeight(state);

    state->historyCardHeight = (visRowCount > 0) ? (padTop + visRowCount * rowH + padBot) : 0;
    int histExtra  = (state->historyCardHeight > 0) ? (state->historyCardHeight + gapH) : 0;
    int adminH     = GetAdminBannerHeight(state);
    int adminExtra = (adminH > 0) ? (adminH + GetAdminBannerGap(state)) : 0;

    state->topAreaHeight = histExtra + adminExtra;
    state->totalHeight   = GetMacOsTitleBarHeight(state) + state->topAreaHeight + barH;
}

void RefreshRunDialogMetrics(RunDialogState* state) {
    const int oldHeight = state->totalHeight;
    RecomputeDialogMetrics(state);
    if (state->totalHeight != oldHeight ||
        (state->hasCommittedPos && GetDlgWidth(state) != state->lastCommittedW)) {
        ResizeDialogPreservingBottomAnchor(state, oldHeight);
    }
    RefreshDialogVisual(state->hDlg, state);
}

void ScheduleDeferredInputUpdate(RunDialogState* state) {
    if (!state || !state->hDlg || !IsWindow(state->hDlg)) return;
    if (!state->suppressSuggestionUpdate) {
        state->selectedRow = -1;
        state->tabCompMatches.clear();
        state->tabCompIndex = -1;
    }
    state->caretVisible = true;
    RefreshDialogVisual(state->hDlg, state);
    if (!state->inputUpdateQueued) {
        state->inputUpdateQueued = true;
        PostMessageW(state->hDlg, g_msgToggle, kActionDeferredInputUpdate, 0);
    }
}

void ResetDialogToDefaultPosition(HWND hWnd, RunDialogState* state) {
    if (!hWnd || !state || !IsWindow(hWnd)) return;
    Wh_SetIntValue(GetUserOverrideKey(L"hasSavedPos").c_str(), 0);
    int dlgW = GetDlgWidth(state);
    int newX = state->normalX;
    int newY = state->normalY;
    bool anchoredTop = state->anchoredTop;
    GetDefaultTaskbarAnchoredPosition(hWnd, dlgW, state->totalHeight, state->dpi,
                                     &newX, &newY, &anchoredTop,
                                     UsesClassicAutoPosition(state->settings),
                                     EffectiveDialogPosition(state->settings));
    ClampDialogToMonitorWorkArea(hWnd, &newX, &newY, dlgW, state->totalHeight, state->dpi, false);
    state->normalX = newX;
    state->normalY = newY;
    state->renderX = newX;
    state->renderY = newY;
    state->anchoredTop = anchoredTop;
    state->userMoved = false;
    state->lastCommittedW = dlgW;
    state->hasCommittedPos = true;
    state->isInternalMove = true;
    SetWindowPos(hWnd, HWND_TOPMOST, newX, newY, dlgW, state->totalHeight, SWP_NOACTIVATE);
    state->isInternalMove = false;
    if (NeedsBackdropSnapshot(state)) {
        CaptureCleanMonitorBackdrop(hWnd, false);
        state->backdropLightSample = SampleBackdropLuminanceFromSnap(
            state->normalX, state->normalY, dlgW, state->totalHeight, state->backdropLightSample);
        state->isLightMode = ResolveDialogLightContrast(state);
    }
    RefreshDialogVisual(hWnd, state);
    PresentDialogWindow(hWnd, state, true, newX, newY);
}

bool TryTabCompletePathOrEnv(HWND hEdit, RunDialogState* state, bool reverse) {
    if (!hEdit || !state) return false;
    std::wstring curText = GetEffectiveInputText(hEdit);
    if (curText.empty()) return false;

    auto applyMatch = [&](const std::wstring& match) {
        state->suppressSuggestionUpdate = true;
        SetWindowTextW(hEdit, match.c_str());
        SendMessageW(hEdit, EM_SETSEL, match.size(), match.size());
        state->suppressSuggestionUpdate = false;
        RefreshDialogVisual(state->hDlg, state);
    };

    // Cycle through existing Tab-completion candidates if user pressed Tab repeatedly
    if (!state->tabCompMatches.empty() && state->tabCompIndex >= 0 &&
        state->tabCompIndex < (int)state->tabCompMatches.size() &&
        curText == state->tabCompMatches[state->tabCompIndex]) {
        int n = (int)state->tabCompMatches.size();
        state->tabCompIndex = (state->tabCompIndex + (reverse ? -1 : 1) + n) % n;
        applyMatch(state->tabCompMatches[state->tabCompIndex]);
        return true;
    }

    state->tabCompMatches.clear();
    state->tabCompIndex = -1;

    std::wstring trimmed = curText;
    // Strip leading whitespace only (preserve quotes/trailing spaces in path)
    while (!trimmed.empty() && iswspace(trimmed.front())) trimmed.erase(trimmed.begin());
    if (trimmed.empty()) return false;

    bool hadLeadingQuote = (trimmed.front() == L'"');
    std::wstring work = hadLeadingQuote ? trimmed.substr(1) : trimmed;
    if (work.empty()) return false;

    // Case A: Environment variable name completion (e.g. "%appd" -> "%APPDATA%\")
    if (work.front() == L'%' && work.find(L'%', 1) == std::wstring::npos &&
        work.find(L'\\') == std::wstring::npos && work.find(L'/') == std::wstring::npos) {
        std::wstring prefixLower = ToLowerString(work.substr(1));
        std::vector<std::wstring> envMatches;
        if (LPWCH envBlock = GetEnvironmentStringsW()) {
            for (const wchar_t* p = envBlock; *p; p += wcslen(p) + 1) {
                if (*p == L'=') continue; // skip internal "=C:" entries
                const wchar_t* eq = wcschr(p, L'=');
                if (!eq || eq == p) continue;
                std::wstring varName(p, eq - p);
                std::wstring varLower = ToLowerString(varName);
                if (prefixLower.empty() || varLower.rfind(prefixLower, 0) == 0) {
                    envMatches.push_back((hadLeadingQuote ? L"\"%" : L"%") + varName + L"%\\");
                }
            }
            FreeEnvironmentStringsW(envBlock);
        }
        if (envMatches.empty()) return false;
        std::sort(envMatches.begin(), envMatches.end(), [](const std::wstring& a, const std::wstring& b) {
            return _wcsicmp(a.c_str(), b.c_str()) < 0;
        });
        state->tabCompMatches = std::move(envMatches);
        state->tabCompIndex = reverse ? ((int)state->tabCompMatches.size() - 1) : 0;
        applyMatch(state->tabCompMatches[state->tabCompIndex]);
        return true;
    }

    // Case B: Filesystem path completion (e.g. "C:\Use", "%APPDATA%\Mic", "~\Doc", "\\server\share\")
    bool looksLikePath =
        (work.size() >= 3 && iswalpha(work[0]) && work[1] == L':' && (work[2] == L'\\' || work[2] == L'/')) ||
        (work.size() >= 2 && work[0] == L'\\' && work[1] == L'\\') ||
        (work.size() >= 2 && work[0] == L'~' && (work[1] == L'\\' || work[1] == L'/')) ||
        (work.front() == L'%' && work.find(L'%', 1) != std::wstring::npos &&
         (work.find(L'\\') != std::wstring::npos || work.find(L'/') != std::wstring::npos));

    if (!looksLikePath) return false;

    size_t lastSep = work.find_last_of(L"\\/");
    if (lastSep == std::wstring::npos) return false;

    std::wstring displayDir = work.substr(0, lastSep + 1);
    std::wstring namePrefix = work.substr(lastSep + 1);

    // Expand leading "~" or "%ENV%" for directory enumeration while preserving displayDir in output
    std::wstring expandedDir = displayDir;
    if (!expandedDir.empty() && expandedDir.front() == L'~') {
        wchar_t prof[MAX_PATH] = {};
        if (GetEnvironmentVariableW(L"USERPROFILE", prof, ARRAYSIZE(prof)) > 0) {
            expandedDir = std::wstring(prof) + expandedDir.substr(1);
        }
    }
    if (expandedDir.find(L'%') != std::wstring::npos) {
        wchar_t expBuf[1024] = {};
        DWORD nExp = ExpandEnvironmentStringsW(expandedDir.c_str(), expBuf, ARRAYSIZE(expBuf));
        if (nExp > 0 && nExp < ARRAYSIZE(expBuf)) {
            expandedDir = expBuf;
        }
    }
    for (wchar_t& ch : expandedDir) {
        if (ch == L'/') ch = L'\\';
    }

    std::wstring searchPattern = expandedDir + namePrefix + L"*";
    WIN32_FIND_DATAW fd = {};
    HANDLE hFind = FindFirstFileW(searchPattern.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return false;

    struct PathCand {
        std::wstring text;
        bool isDir;
    };
    std::vector<PathCand> cands;
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        bool isDir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        std::wstring full = (hadLeadingQuote ? L"\"" : L"") + displayDir + fd.cFileName + (isDir ? L"\\" : L"");
        cands.push_back({ std::move(full), isDir });
        if (cands.size() >= 128) break;
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    if (cands.empty()) return false;

    std::sort(cands.begin(), cands.end(), [](const PathCand& a, const PathCand& b) {
        if (a.isDir != b.isDir) return a.isDir > b.isDir; // Directories first
        return _wcsicmp(a.text.c_str(), b.text.c_str()) < 0;
    });

    state->tabCompMatches.reserve(cands.size());
    for (auto& c : cands) {
        state->tabCompMatches.push_back(std::move(c.text));
    }
    state->tabCompIndex = reverse ? ((int)state->tabCompMatches.size() - 1) : 0;
    applyMatch(state->tabCompMatches[state->tabCompIndex]);
    return true;
}

RunEnterAction GetCurrentEnterAction(const RunDialogState* state) {
    if ((GetKeyState(VK_MENU) & 0x8000) != 0) return RunEnterAction::Normal;
    return ResolveRunEnterAction(state->settings.ctrlEnterSwitchesPrivileges,
        (GetKeyState(VK_SHIFT) & 0x8000) != 0, (GetKeyState(VK_CONTROL) & 0x8000) != 0);
}

void UpdateRunLaunchPreview(RunDialogState* state, RunEnterAction action) {
    if (!state || state->enterPreview == action) return;
    state->enterPreview = action;
    RefreshRunDialogMetrics(state);
}

LRESULT CALLBACK ModernEditSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                        UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
    auto* state = reinterpret_cast<RunDialogState*>(dwRefData);
    RunDialogCallback callback(state);
    if (!state || state->detached) return DefSubclassProc(hWnd, uMsg, wParam, lParam);

    if (uMsg == WM_GETDLGCODE) {
        return DLGC_WANTALLKEYS | DLGC_WANTCHARS | DLGC_WANTARROWS | DLGC_HASSETSEL;
    }

    if (uMsg == WM_IME_SETCONTEXT) {
        lParam &= ~(ISC_SHOWUICOMPOSITIONWINDOW | ISC_SHOWUIGUIDELINE);
    }

    if (uMsg == WM_MOUSEWHEEL && state && state->hDlg) {
        SendMessageW(state->hDlg, WM_MOUSEWHEEL, wParam, lParam);
        return 0;
    }

    if (state && (uMsg == WM_KEYDOWN || uMsg == WM_KEYUP || uMsg == WM_SYSKEYDOWN || uMsg == WM_SYSKEYUP) &&
        (wParam == VK_CONTROL || wParam == VK_SHIFT || wParam == VK_MENU)) {
        UpdateRunLaunchPreview(state, GetCurrentEnterAction(state));
    }

    if (uMsg == WM_KEYDOWN && state) {
        state->caretVisible = true;
        const bool ctrlDown = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        const bool shiftDown = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        const bool altDown = (GetKeyState(VK_MENU) & 0x8000) != 0;
        if (ctrlDown && !shiftDown && !altDown) {
            if (wParam == 'O') {
                OpenBrowseExecutableDialog(state);
                return 0;
            }
            if (wParam == VK_OEM_COMMA) {
                OpenModernSettingsApp(state);
                return 0;
            }
        }
        if (wParam == VK_ESCAPE) {
            CloseRunDialog(state->hDlg);
            return 0;
        }
        if ((wParam == '0' || wParam == VK_NUMPAD0) && (GetKeyState(VK_CONTROL) & 0x8000) != 0) {
            ResetDialogToDefaultPosition(state->hDlg, state);
            return 0;
        }
        if (wParam == VK_RETURN) {
            TriggerRunCommand(state, GetCurrentEnterAction(state));
            return 0;
        }
        if (wParam == VK_TAB) {
            const auto* item = GetSelectedRunItem(state);
            if (!item && TryTabCompletePathOrEnv(hWnd, state, shiftDown)) {
                return 0;
            }
            const auto& activeRows = GetActiveRowItems(state);
            if (!item && !activeRows.empty()) {
                item = &activeRows[std::clamp(state->scrollOffset, 0, static_cast<int>(activeRows.size()) - 1)];
            }
            if (item) {
                const std::wstring fillCmd = item->cmd;
                SetWindowTextW(hWnd, fillCmd.c_str());
                if (CanContinueRunDialog(state)) {
                    SendMessageW(hWnd, EM_SETSEL, fillCmd.size(), fillCmd.size());
                }
                return 0;
            }
        }
        if (wParam == VK_DELETE && !state->showingSuggestions && !state->history.empty()) {
            int targetIdx = (state->hoveredRow >= 0 && state->hoveredRow < (int)state->history.size())
                            ? state->hoveredRow
                            : state->selectedRow;
            if (targetIdx >= 0 && targetIdx < (int)state->history.size()) {
                int oldHeight = state->totalHeight;
                RemoveCommandFromHistoryStorage(state->history[targetIdx].cmd);
                state->hoveredRow = -1;
                state->selectedRow = -1;
                LoadHistoryItems(state);
                RecomputeDialogMetrics(state);
                ResizeDialogPreservingBottomAnchor(state, oldHeight);
                RefreshDialogVisual(state->hDlg, state);
                return 0;
            }
        }
        if (wParam == VK_UP || wParam == VK_DOWN || wParam == VK_PRIOR || wParam == VK_NEXT) {
            const auto& activeRows = GetActiveRowItems(state);
            if (!activeRows.empty()) {
                int n = (int)activeRows.size();
                if (state->selectedRow >= n) state->selectedRow = -1;
                int step = (wParam == VK_PRIOR || wParam == VK_NEXT) ? (std::max)(1, GetVisibleRowCount(state) - 1) : 1;
                if (wParam == VK_UP || wParam == VK_PRIOR) {
                    if (state->selectedRow <= 0) {
                        state->selectedRow = (wParam == VK_UP) ? (n - 1) : 0;
                    } else {
                        state->selectedRow = (std::max)(0, state->selectedRow - step);
                    }
                } else {
                    if (state->selectedRow < 0) {
                        state->selectedRow = 0;
                    } else if (state->selectedRow >= n - 1) {
                        state->selectedRow = (wParam == VK_DOWN) ? 0 : (n - 1);
                    } else {
                        state->selectedRow = (std::min)(n - 1, state->selectedRow + step);
                    }
                }
                EnsureRowVisible(state, state->selectedRow);
                RefreshRunDialogMetrics(state);
                return 0;
            }
        }
    }

    if (uMsg == WM_CHAR && (wParam == VK_RETURN || wParam == VK_ESCAPE || wParam == VK_TAB ||
                           (wParam == 0x0F && (GetKeyState(VK_CONTROL) & 0x8000) != 0))) {
        return 0;
    }

    // Let RICHEDIT50W / TSF process all keystrokes, Vietnamese Telex/VNI compositions, and Space 100% natively!
    LRESULT res = DefSubclassProc(hWnd, uMsg, wParam, lParam);

    if (CanContinueRunDialog(state)) {
        if (uMsg == WM_IME_COMPOSITION || uMsg == WM_IME_ENDCOMPOSITION || uMsg == WM_IME_CHAR ||
            uMsg == WM_CHAR || uMsg == WM_PASTE || uMsg == WM_CUT || uMsg == WM_SETTEXT) {
            ScheduleDeferredInputUpdate(state);
        } else if (uMsg == WM_KEYUP || uMsg == WM_KEYDOWN || uMsg == EM_SETSEL) {
            state->caretVisible = true;
            RefreshDialogVisual(state->hDlg, state);
        }
    }

    if (uMsg == WM_NCDESTROY) {
        RemoveWindowSubclass(hWnd, ModernEditSubclassProc, uIdSubclass);
        if (state->hModernEdit == hWnd) state->hModernEdit = nullptr;
    }
    return res;
}

LRESULT CALLBACK RunDlgSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                    UINT_PTR uIdSubclass, DWORD_PTR dwRefData);

void DetachDialogState(HWND hWnd, RunDialogState* state, bool restoreIcons) {
    if (!state || state->detached) return;
    state->detached = true;
    RemoveWindowSubclass(hWnd, RunDlgSubclassProc, 1);
    if (const HWND edit = std::exchange(state->hModernEdit, nullptr); edit && GetParent(edit) == hWnd) {
        RemoveWindowSubclass(edit, ModernEditSubclassProc, 1);
        DestroyWindow(edit);
    }
    if (const HWND tooltip = std::exchange(state->hAdminTooltip, nullptr)) DestroyWindow(tooltip);
    if (state->taskbarButtonManuallyAdded) SetRunTaskbarButtonVisible(state, false);
    CloseActiveGearMenu();
    KillTimer(hWnd, kTimerCaret);
    KillTimer(hWnd, kTimerLuminance);
    KillTimer(hWnd, kTimerBgMedia);
    HWND expectedActive = hWnd;
    g_hActiveRunDlg.compare_exchange_strong(expectedActive, nullptr);
    g_isBrowsingFile.store(false);
    KillTimer(hWnd, kTimerOpenAnim);
    LvGpuDetach(hWnd);
    RemovePropW(hWnd, L"WindhawkModernRunState");
    RemovePropW(hWnd, L"WindhawkModernRunApplied");
    if (restoreIcons && IsWindow(hWnd)) {
        g_internalIconChange = true;
        ApplyWindowTaskbarIconIdentity(hWnd, true);
        SendMessageW(hWnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(state->hOrigIconSmall));
        SendMessageW(hWnd, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(state->hOrigIconBig));
        g_internalIconChange = false;
    }
    HWND expectedTracked = hWnd;
    g_hTrackedRunDlg.compare_exchange_strong(expectedTracked, nullptr);
    state->hDlg = nullptr;
}

void ReleaseDialogState(RunDialogState* state) {
    ReleaseBackdropSnapshot();
    ReleaseCustomBackgroundMedia(state);
    for (auto& item : state->history) {
        if (item.hIcon && item.ownsIcon) DestroyIcon(item.hIcon);
    }
    state->history.clear();
    ClearSuggestionItems(state->suggestions);
    if (state->hFontEditCtl) {
        DeleteObject(state->hFontEditCtl);
        state->hFontEditCtl = nullptr;
    }
    if (state->pCachedRT) {
        state->pCachedRT->Release();
        state->pCachedRT = nullptr;
    }
    if (state->hCachedMemDC) {
        if (state->hOldCachedBmp) {
            SelectObject(state->hCachedMemDC, state->hOldCachedBmp);
            state->hOldCachedBmp = nullptr;
        }
        if (state->hCachedBmp) {
            DeleteObject(state->hCachedBmp);
            state->hCachedBmp = nullptr;
        }
        DeleteDC(state->hCachedMemDC);
        state->hCachedMemDC = nullptr;
    }
    state->cachedDibPixels = nullptr;
    if (state->hTaskbarIconSmall) {
        DestroyIcon(state->hTaskbarIconSmall);
        state->hTaskbarIconSmall = nullptr;
    }
    if (state->hTaskbarIconBig) {
        DestroyIcon(state->hTaskbarIconBig);
        state->hTaskbarIconBig = nullptr;
    }
    if (state->hRunIcon) {
        DestroyIcon(state->hRunIcon);
        state->hRunIcon = nullptr;
    }
    delete state;
}

void PerformDialogUninit(HWND hWnd, RunDialogState* state) {
    DisableWindowDwmTransitions(hWnd);
    SetWindowDwmCloak(hWnd, true);
    DetachDialogState(hWnd, state, true);
    if (IsWindow(hWnd)) {
        EndDialog(hWnd, IDCANCEL);
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
        PostMessageW(hWnd, WM_NULL, 0, 0);
    }
}

void DrawLayeredRunIcon(ID2D1RenderTarget* target, IWICImagingFactory* imaging, HICON icon,
                        const D2D1_RECT_F& bounds) {
    if (!icon) return;
    winrt::com_ptr<IWICBitmap> source;
    if (FAILED(imaging->CreateBitmapFromHICON(icon, source.put()))) return;

    winrt::com_ptr<IWICFormatConverter> pixels;
    if (FAILED(imaging->CreateFormatConverter(pixels.put())) ||
        FAILED(pixels->Initialize(source.get(), GUID_WICPixelFormat32bppPBGRA,
                                  WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom))) return;

    winrt::com_ptr<ID2D1Bitmap> bitmap;
    const auto properties = D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
    if (SUCCEEDED(target->CreateBitmapFromWicBitmap(pixels.get(), properties, bitmap.put()))) {
        target->DrawBitmap(bitmap.get(), bounds);
    }
}

// lv: draws an icon from the GPU icon cache.
void LvDrawIconCached(ID2D1RenderTarget* target, HICON icon, const D2D1_RECT_F& bounds) {
    if (!icon || !target) return;
    auto& cache = lvgpu::g_icons;
    if (cache.owner != target) {
        cache.items.clear();
        cache.owner = target;
    }
    for (auto& [handle, bitmap] : cache.items) {
        if (handle == icon) {
            target->DrawBitmap(bitmap.get(), bounds);
            return;
        }
    }
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    const HRESULT apartment = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        winrt::com_ptr<IWICImagingFactory> imaging;
        winrt::com_ptr<IWICBitmap> source;
        winrt::com_ptr<IWICFormatConverter> pixels;
        const auto properties = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(imaging.put()))) &&
            SUCCEEDED(imaging->CreateBitmapFromHICON(icon, source.put())) &&
            SUCCEEDED(imaging->CreateFormatConverter(pixels.put())) &&
            SUCCEEDED(pixels->Initialize(source.get(), GUID_WICPixelFormat32bppPBGRA,
                                         WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom))) {
            target->CreateBitmapFromWicBitmap(pixels.get(), properties, bitmap.put());
        }
    }
    if (SUCCEEDED(apartment)) CoUninitialize();
    if (!bitmap) return;
    if (cache.items.size() >= 128) cache.items.erase(cache.items.begin());
    cache.items.emplace_back(icon, bitmap);
    target->DrawBitmap(bitmap.get(), bounds);
}

// A row's icon (a suggestion's is looked up the first time it's shown).
HICON ResolveRunRowIcon(RunDialogState* state, int index) {
    const auto& rows = GetActiveRowItems(state);
    if (index < 0 || index >= static_cast<int>(rows.size())) return nullptr;
    if (!rows[index].hIcon && rows[index].isSuggestion && state->showingSuggestions) {
        std::lock_guard<std::mutex> lock(g_catalogMutex);
        const auto key = ToLowerString(GetRunItemDisplayCommand(rows[index]));
        for (auto& candidate : g_appCatalog) {
            if (candidate.cmdLower == key) {
                LazilyResolveCandidateMetadata(candidate, state->i18n.appTag);
                state->suggestions[index].hIcon = candidate.cachedIcon;
                state->suggestions[index].ownsIcon = false;
                break;
            }
        }
    }
    return rows[index].hIcon;
}

void DrawRunDialogIcons(ID2D1RenderTarget* target, RunDialogState* state, int visibleRows,
                        int cardTop, int barTop, int barHeight) {
    if (visibleRows == 0 && !state->hRunIcon) return;
    const HRESULT apartment = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        winrt::com_ptr<IWICImagingFactory> imaging;
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(imaging.put())))) {
            const auto drawIcon = [&](int x, int y, HICON icon, int size) {
                const auto bounds = D2D1::RectF(static_cast<float>(x), static_cast<float>(y),
                                                static_cast<float>(x + size), static_cast<float>(y + size));
                if (lvgpu::g_drawing) {
                    LvDrawIconCached(target, icon, bounds);
                } else {
                    DrawLayeredRunIcon(target, imaging.get(), icon, bounds);
                }
            };

            const auto& rows = GetActiveRowItems(state);
            const int iconSize = DpiScaleS(18, state);
            const int iconX = DpiScaleS(22, state);
            const int rowHeight = GetRowHeight(state);
            const int rowsTop = cardTop + GetListPadding(state);
            for (int visibleIndex = 0; visibleIndex < visibleRows; ++visibleIndex) {
                const int index = state->scrollOffset + visibleIndex;
                if (index < 0 || index >= static_cast<int>(rows.size())) continue;
                if (!rows[index].hIcon && rows[index].isSuggestion && state->showingSuggestions) {
                    std::lock_guard<std::mutex> lock(g_catalogMutex);
                    const auto key = ToLowerString(GetRunItemDisplayCommand(rows[index]));
                    for (auto& candidate : g_appCatalog) {
                        if (candidate.cmdLower == key) {
                            LazilyResolveCandidateMetadata(candidate, state->i18n.appTag);
                            state->suggestions[index].hIcon = candidate.cachedIcon;
                            state->suggestions[index].ownsIcon = false;
                            break;
                        }
                    }
                }
                const int iconY = rowsTop + visibleIndex * rowHeight + (rowHeight - iconSize) / 2;
                drawIcon(iconX, iconY, rows[index].hIcon, iconSize);
            }

            if (state->hRunIcon) {
                const int size = state->runIconLoadedSize > 0 ? state->runIconLoadedSize : DpiScaleS(kRunEmblemSize, state);
                const int x = (DpiScaleS(kBaseInputBarHeight, state) - size) / 2 + DpiScaleS(4, state);
                const int y = barTop + (barHeight - size) / 2;
                drawIcon(x, y, state->hRunIcon, size);
            }
        }
    }
    if (SUCCEEDED(apartment)) CoUninitialize();
}

bool RenderDialogToCachedBitmap(HWND hWnd, RunDialogState* state, int w, int h) {
            if (!hWnd || !state || !g_pD2DFactory || !g_pDWriteFactory || w <= 0 || h <= 0) {
                return false;
            }

            RECT rcClient = { 0, 0, w, h };
            UINT dpi = state->dpi;
            int scalePct = GetDlgScale(state);
            UINT effectiveDpi = MulDiv(dpi, scalePct, 100);
            bool isLight = state->isLightMode;
            SurfaceTheme surface = (state->settings.macOsUi && state->settings.macOsTheme == L"macos_liquid_glass") ? SurfaceTheme::Glass : state->effectiveSurface;
            bool highContrast = IsHighContrastActive();
            const auto& activeRows = GetActiveRowItems(state);
            int visRows = GetVisibleRowCount(state);
            ActionButtonsLayout layout = GetActionButtonsLayout(state);

            // lv: drawn into a GPU bitmap when the GPU renderer is on.
            LvGpuContentScope lvGpu(hWnd, w, h);
            lvgpu::g_motion.running = false;

            if (w > 0 && h > 0) {
                if (!lvGpu.dc && (!state->hCachedMemDC || !state->hCachedBmp || !state->pCachedRT ||
                    state->cachedDibW != w || state->cachedDibH != h)) {
                    if (state->pCachedRT) {
                        {
                            std::lock_guard<std::mutex> lock(g_opticalCacheMutex);
                            ReleaseOpticalCacheBitmap(g_dlgOpticalCache);
                        }
                        state->pCachedRT->Release();
                        state->pCachedRT = nullptr;
                    }
                    if (state->hCachedMemDC) {
                        if (state->hOldCachedBmp) {
                            SelectObject(state->hCachedMemDC, state->hOldCachedBmp);
                            state->hOldCachedBmp = nullptr;
                        }
                        if (state->hCachedBmp) {
                            DeleteObject(state->hCachedBmp);
                            state->hCachedBmp = nullptr;
                        }
                        DeleteDC(state->hCachedMemDC);
                        state->hCachedMemDC = nullptr;
                    }
                    state->cachedDibPixels = nullptr;

                    state->hCachedMemDC = CreateCompatibleDC(nullptr);
                    if (state->hCachedMemDC) {
                        BITMAPINFO bmi = {};
                        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                        bmi.bmiHeader.biWidth = w;
                        bmi.bmiHeader.biHeight = -h;
                        bmi.bmiHeader.biPlanes = 1;
                        bmi.bmiHeader.biBitCount = 32;
                        bmi.bmiHeader.biCompression = BI_RGB;

                        state->hCachedBmp = CreateDIBSection(state->hCachedMemDC, &bmi, DIB_RGB_COLORS,
                                                             (void**)&state->cachedDibPixels, nullptr, 0);
                        if (state->hCachedBmp && state->cachedDibPixels) {
                            state->hOldCachedBmp = SelectObject(state->hCachedMemDC, state->hCachedBmp);
                            D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(
                                D2D1_RENDER_TARGET_TYPE_DEFAULT,
                                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
                                96.0f, 96.0f);
                            if (SUCCEEDED(g_pD2DFactory->CreateDCRenderTarget(&rtProps, &state->pCachedRT)) && state->pCachedRT) {
                                state->pCachedRT->BindDC(state->hCachedMemDC, &rcClient);
                                state->cachedDibW = w;
                                state->cachedDibH = h;
                            }
                        }
                    }
                }

                HDC hMemDC = state->hCachedMemDC;
                ID2D1RenderTarget* pRT = lvGpu.dc ? static_cast<ID2D1RenderTarget*>(lvGpu.dc)
                                                  : static_cast<ID2D1RenderTarget*>(state->pCachedRT);
                if (lvGpu.dc || (hMemDC && state->hCachedBmp && state->cachedDibPixels)) {
                    if (pRT) {
                        if (!lvGpu.dc) state->pCachedRT->BindDC(hMemDC, &rcClient);
                        pRT->BeginDraw();
                        pRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                        pRT->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);

                        ApplyFluentTextRenderingToRT(pRT);

                        int gapH      = GetDetachedGap(state);
                        int cardH     = GetHistoryCardHeight(state);
                        int adminH    = GetAdminBannerHeight(state);
                        int adminGapH = GetAdminBannerGap(state);
                        int barH      = GetInputBarHeight(state);
                        int cardTop   = GetDetachedCardTopY(state);
                        int adminTop  = GetAdminBannerTopY(state);
                        int barTop    = GetInputBarTopY(state);
                        float rimInset = DpiScaleSF(0.75f, state);
                        D2D1_RECT_F rcHistCard  = D2D1::RectF(rimInset, (float)cardTop + rimInset,
                                                              (float)w - rimInset, (float)(cardTop + cardH) - rimInset);
                        D2D1_RECT_F rcAdminPill = D2D1::RectF(rimInset, (float)adminTop + rimInset,
                                                              (float)w - rimInset, (float)(adminTop + adminH) - rimInset);
                        D2D1_RECT_F rcBarPill   = D2D1::RectF(rimInset, (float)barTop + rimInset,
                                                              (float)w - rimInset, (float)(barTop + barH) - rimInset);
                        ResolvedThemeVisuals themeVis = ResolveEffectiveThemeVisuals(state->settings, isLight);
                        float maxPillCorner = DpiScaleSF(themeVis.cornerRadiusDip, state);
                        const float backdropRadiusPx = state->settings.customCornerRadius >= 0 ? maxPillCorner : -1.0f;
                        const bool glassEdgeHighlight = state->settings.windowBorderMode == WindowBorderMode::Default;
                        float barCornerR   = (std::min)(maxPillCorner, (rcBarPill.bottom - rcBarPill.top) * 0.5f);
                        float adminCornerR = (adminH > 0)
                            ? (std::min)(maxPillCorner, (rcAdminPill.bottom - rcAdminPill.top) * 0.5f)
                            : 0.0f;
                        float histCornerR  = (cardH > 0)
                            ? (std::min)(maxPillCorner, (rcHistCard.bottom - rcHistCard.top) * 0.5f)
                            : 0.0f;

                        // Clear entire window surface to 100% transparent so pill corners and detached gap are see-through
                        pRT->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));

                        const bool isUnifiedPanel = (gapH == 0);
                        D2D1_RECT_F rcUnified = D2D1::RectF(rimInset, rimInset, (float)w - rimInset, (float)h - rimInset);
                        float unifiedCornerR = (std::min)(maxPillCorner, (rcUnified.bottom - rcUnified.top) * 0.5f);
                        auto fillActiveShapes = [&](ID2D1Brush* pBrush) {
                            if (!pBrush) return;
                            if (isUnifiedPanel) {
                                pRT->FillRoundedRectangle(D2D1::RoundedRect(rcUnified, unifiedCornerR, unifiedCornerR), pBrush);
                                return;
                            }
                            if (cardH > 0) {
                                pRT->FillRoundedRectangle(D2D1::RoundedRect(rcHistCard, histCornerR, histCornerR), pBrush);
                            }
                            if (adminH > 0) {
                                pRT->FillRoundedRectangle(D2D1::RoundedRect(rcAdminPill, adminCornerR, adminCornerR), pBrush);
                            }
                            pRT->FillRoundedRectangle(D2D1::RoundedRect(rcBarPill, barCornerR, barCornerR), pBrush);
                        };

                        // lv: the click shape, and a helper to draw something faded.
                        if (lvGpu.dc) {
                            lvgpu::GlassParams shape;
                            const bool fullShape = state->settings.macOsUi;
                            shape.w = w;
                            shape.h = h;
                            shape.topAreaH = (isUnifiedPanel || fullShape) ? 0 : state->topAreaHeight;
                            shape.gapH = fullShape ? 0 : gapH;
                            shape.adminH = (isUnifiedPanel || fullShape) ? 0 : adminH;
                            shape.adminGapH = (isUnifiedPanel || fullShape) ? 0 : adminGapH;
                            shape.dpi = effectiveDpi;
                            shape.anchoredTop = IsInputAboveLists(state);
                            shape.cornerRadiusPx = fullShape ? 0.0f : maxPillCorner;
                            lvgpu::g_maskShape = shape;
                        }
                        auto lvFaded = [&](float opacity, auto&& draw) {
                            if (opacity >= 0.999f || !lvGpu.dc) {
                                draw();
                            } else if (opacity > 0.001f) {
                                lvGpu.dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr,
                                    D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), opacity),
                                    nullptr);
                                draw();
                                lvGpu.dc->PopLayer();
                            }
                        };

                        // 1. Paint Surface Backdrop strictly inside the Detached Card, Admin Pill Box, and Pill Input Bar
                        if (highContrast) {
                            COLORREF winBg = GetSysColor(COLOR_WINDOW);
                            ID2D1SolidColorBrush* pHcBr = nullptr;
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(
                                    D2D1::ColorF(GetRValue(winBg) / 255.0f, GetGValue(winBg) / 255.0f, GetBValue(winBg) / 255.0f, 1.0f), &pHcBr))) {
                                fillActiveShapes(pHcBr);
                                pHcBr->Release();
                            }
                        } else if (surface == SurfaceTheme::Glass) {
                            bool hasBgMedia = (state->bgMedia && !state->bgMedia->frames.empty());
                            int glassPct = hasBgMedia
                                ? -20
                                : ((state->settings.macOsUi && state->settings.macOsTheme == L"macos_liquid_glass")
                                    ? (-190 - std::clamp(state->settings.macOsGlassTint, 0, 100))
                                    : MapBackgroundAlphaToGlassPct(BackgroundOpacityToAlpha(state->settings.backgroundOpacityPercent)));
                            const float effRadiusPx = (state->settings.dialogLayout == DialogLayout::Pill && state->settings.customCornerRadius < 0)
                                ? maxPillCorner : backdropRadiusPx;
                            DrawOpticalLiquidGlassBackdrop(pRT, hWnd, w, h,
                                                           isUnifiedPanel ? 0 : state->topAreaHeight, gapH,
                                                           effectiveDpi, glassPct, isLight, false,
                                                           state->normalX, state->normalY, IsInputAboveLists(state),
                                                           isUnifiedPanel ? 0 : adminH, isUnifiedPanel ? 0 : adminGapH,
                                                           effRadiusPx, glassEdgeHighlight);
                        } else if (surface == SurfaceTheme::Blur) {
                            // The blur renderer accepts alpha bytes.
                            bool hasBgMedia = (state->bgMedia && !state->bgMedia->frames.empty());
                            int blurOp = hasBgMedia
                                ? 215
                                : BackgroundOpacityToAlpha(state->settings.backgroundOpacityPercent);
                            const float effRadiusPx = (state->settings.dialogLayout == DialogLayout::Pill && state->settings.customCornerRadius < 0)
                                ? maxPillCorner : backdropRadiusPx;
                            DrawOpticalLiquidGlassBackdrop(pRT, hWnd, w, h,
                                                           isUnifiedPanel ? 0 : state->topAreaHeight, gapH,
                                                           effectiveDpi, -(1000 + blurOp), isLight, false,
                                                           state->normalX, state->normalY, IsInputAboveLists(state),
                                                           isUnifiedPanel ? 0 : adminH, isUnifiedPanel ? 0 : adminGapH,
                                                           effRadiusPx, glassEdgeHighlight);
                        } else {
                            bool hasBgMedia = (state->bgMedia && !state->bgMedia->frames.empty());
                            D2D1_COLOR_F solidCol = themeVis.hasCustomBg
                                ? themeVis.bgColor
                                : (isLight ? D2D1::ColorF(0.96f, 0.96f, 0.98f, 1.0f)
                                           : D2D1::ColorF(0.12f, 0.12f, 0.15f, 1.0f));
                            if (themeVis.hasCustomBg) {
                                solidCol.a = 1.0f;  // lv: a custom color is always fully opaque
                            } else if (!hasBgMedia) {
                                float opScale = state->settings.backgroundOpacityPercent / 100.0f;
                                solidCol.a = std::clamp(solidCol.a * opScale, 0.08f, 1.0f);
                            }
                            ID2D1SolidColorBrush* pSolidBr = nullptr;
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(solidCol, &pSolidBr))) {
                                fillActiveShapes(pSolidBr);
                                pSolidBr->Release();
                            }
                        }

                        // 1b. Overlay Custom Static Image / Animated GIF clipped cleanly inside each rounded panel
                        if (!highContrast && state->bgMedia && !state->bgMedia->frames.empty() && g_pD2DFactory) {
                            size_t frameIdx = state->bgFrameIndex % state->bgMedia->frames.size();
                            const auto& fr = state->bgMedia->frames[frameIdx];
                            if (fr.width > 0 && fr.height > 0 && !fr.pixelsBGRA.empty()) {
                                bool needCreate = (!state->pCachedBgBmp || state->pCachedBgRT != pRT ||
                                                   state->cachedBgGen != state->bgMedia->generation);
                                if (!needCreate) {
                                    D2D1_SIZE_U curBmpSz = state->pCachedBgBmp->GetPixelSize();
                                    if (curBmpSz.width != fr.width || curBmpSz.height != fr.height) needCreate = true;
                                }
                                if (needCreate) {
                                    if (state->pCachedBgBmp) {
                                        state->pCachedBgBmp->Release();
                                        state->pCachedBgBmp = nullptr;
                                    }
                                    D2D1_BITMAP_PROPERTIES bmpProps = D2D1::BitmapProperties(
                                        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
                                    if (SUCCEEDED(pRT->CreateBitmap(D2D1::SizeU(fr.width, fr.height),
                                                                    fr.pixelsBGRA.data(), fr.width * 4,
                                                                    bmpProps, &state->pCachedBgBmp)) && state->pCachedBgBmp) {
                                        state->pCachedBgRT = pRT;
                                        state->cachedBgGen = state->bgMedia->generation;
                                        state->cachedBgFrameIdx = frameIdx;
                                    }
                                } else if (state->cachedBgFrameIdx != frameIdx) {
                                    D2D1_RECT_U dstU = D2D1::RectU(0, 0, fr.width, fr.height);
                                    state->pCachedBgBmp->CopyFromMemory(&dstU, fr.pixelsBGRA.data(), fr.width * 4);
                                    state->cachedBgFrameIdx = frameIdx;
                                }
                                ID2D1Bitmap* pBgBmp = state->pCachedBgBmp;
                                if (pBgBmp) {
                                    float bgOp = state->settings.backgroundOpacityPercent / 100.0f;
                                    ID2D1SolidColorBrush* pScrimBr = nullptr;
                                    pRT->CreateSolidColorBrush(
                                        isLight ? D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.36f * bgOp)
                                                : D2D1::ColorF(0.05f, 0.06f, 0.09f, 0.34f * bgOp),
                                        &pScrimBr);

                                    // Compute ONE unified aspect-fill destination + source rect across the entire dialog
                                    // so the image flows seamlessly across History Card + Input Bar instead of duplicating!
                                    D2D1_RECT_F fullDst = (cardH > 0)
                                        ? D2D1::RectF(
                                            (std::min)(rcHistCard.left, rcBarPill.left),
                                            (std::min)(rcHistCard.top, rcBarPill.top),
                                            (std::max)(rcHistCard.right, rcBarPill.right),
                                            (std::max)(rcHistCard.bottom, rcBarPill.bottom))
                                        : rcBarPill;
                                    float fullW = (std::max)(1.0f, fullDst.right - fullDst.left);
                                    float fullH = (std::max)(1.0f, fullDst.bottom - fullDst.top);
                                    float imgAspect = static_cast<float>(fr.width) / static_cast<float>(fr.height);
                                    float fullAspect = fullW / fullH;
                                    D2D1_RECT_F fullSrc = D2D1::RectF(0.0f, 0.0f, static_cast<float>(fr.width), static_cast<float>(fr.height));
                                    if (imgAspect > fullAspect) {
                                        float cropW = static_cast<float>(fr.height) * fullAspect;
                                        float ox = (static_cast<float>(fr.width) - cropW) * 0.5f;
                                        fullSrc = D2D1::RectF(ox, 0.0f, ox + cropW, static_cast<float>(fr.height));
                                    } else {
                                        float cropH = static_cast<float>(fr.width) / fullAspect;
                                        float oy = (static_cast<float>(fr.height) - cropH) * 0.5f;
                                        fullSrc = D2D1::RectF(0.0f, oy, static_cast<float>(fr.width), oy + cropH);
                                    }

                                    auto drawBgInRoundedRect = [&](const D2D1_RECT_F& dstRc, float cr) {
                                        float dw = dstRc.right - dstRc.left;
                                        float dh = dstRc.bottom - dstRc.top;
                                        if (dw <= 1.0f || dh <= 1.0f) return;
                                        ID2D1RoundedRectangleGeometry* pGeo = nullptr;
                                        if (SUCCEEDED(g_pD2DFactory->CreateRoundedRectangleGeometry(
                                                D2D1::RoundedRect(dstRc, cr, cr), &pGeo)) && pGeo) {
                                            pRT->PushLayer(D2D1::LayerParameters(dstRc, pGeo), nullptr);
                                            pRT->DrawBitmap(pBgBmp, fullDst, bgOp, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, fullSrc);
                                            if (pScrimBr) pRT->FillRectangle(dstRc, pScrimBr);
                                            pRT->PopLayer();
                                            pGeo->Release();
                                        }
                                    };

                                    if (isUnifiedPanel) {
                                        drawBgInRoundedRect(rcUnified, unifiedCornerR);
                                    } else {
                                        if (cardH > 0) drawBgInRoundedRect(rcHistCard, histCornerR);
                                        drawBgInRoundedRect(rcBarPill, barCornerR);
                                    }
                                    if (pScrimBr) pScrimBr->Release();
                                }
                            }
                        }

                        // lv: the light that followed the mouse is off (it read as glare).
                        if (false && lvGpu.dc && !highContrast) {
                            auto& mo = lvgpu::g_motion;
                            const double now = lvgpu::NowSeconds();
                            const bool lightOn = state->hasMousePt && !state->windowDragging;
                            if (!mo.lightAlpha.set) mo.lightAlpha.Snap(0);
                            mo.lightAlpha.Snap(lightOn ? 1.0f : 0.0f); // lv: instant
                            if (lightOn) {
                                if (!mo.lightOn) {
                                    mo.lightX.Snap((float)state->mousePt.x);
                                    mo.lightY.Snap((float)state->mousePt.y);
                                }
                                mo.lightX.Snap((float)state->mousePt.x);
                                mo.lightY.Snap((float)state->mousePt.y);
                            }
                            mo.lightOn = lightOn;
                            const float lightA = mo.lightAlpha.Value(now);
                            mo.running |= mo.lightAlpha.Running(now) || mo.lightX.Running(now) || mo.lightY.Running(now);
                            if (lightA > 0.003f) {
                                const float peak = (isLight ? 0.34f : 0.10f) * lightA;
                                D2D1_GRADIENT_STOP stops[] = {
                                    {0.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, peak)},
                                    {0.45f, D2D1::ColorF(1.0f, 1.0f, 1.0f, peak * 0.38f)},
                                    {1.0f, D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.0f)},
                                };
                                winrt::com_ptr<ID2D1GradientStopCollection> stopCollection;
                                winrt::com_ptr<ID2D1RadialGradientBrush> lightBrush;
                                const float radius = DpiScaleSF(170.0f, state);
                                if (SUCCEEDED(pRT->CreateGradientStopCollection(stops, 3, stopCollection.put())) &&
                                    SUCCEEDED(pRT->CreateRadialGradientBrush(
                                        D2D1::RadialGradientBrushProperties(
                                            D2D1::Point2F(mo.lightX.Value(now), mo.lightY.Value(now)),
                                            D2D1::Point2F(0, 0), radius, radius),
                                        stopCollection.get(), lightBrush.put()))) {
                                    fillActiveShapes(lightBrush.get());
                                }
                            }
                        }

                        // 2. Create Brushes & Round-Cap Stroke Style (Crisp Image 1 Fluent Typography - ZERO muddy drop shadow!)
                        D2D1_COLOR_F colPrimary, colSecondary, colTime, colHint;
                        if (highContrast) {
                            COLORREF fg = GetSysColor(COLOR_WINDOWTEXT);
                            colPrimary = colSecondary = colTime = colHint =
                                D2D1::ColorF(GetRValue(fg) / 255.0f, GetGValue(fg) / 255.0f, GetBValue(fg) / 255.0f, 1.0f);
                        } else {
                            // Exact Image 1 palette: pure white Semibold heading & warm silver-gray Regular description
                            colPrimary   = isLight ? D2D1::ColorF(0.06f, 0.07f, 0.09f, 1.00f) : D2D1::ColorF(1.00f, 1.00f, 1.00f, 1.00f);
                            colSecondary = isLight ? D2D1::ColorF(0.24f, 0.26f, 0.30f, 0.90f) : D2D1::ColorF(0.84f, 0.85f, 0.87f, 0.90f);
                            colTime      = isLight ? D2D1::ColorF(0.26f, 0.28f, 0.33f, 0.84f) : D2D1::ColorF(0.82f, 0.84f, 0.87f, 0.82f);
                            colHint      = isLight ? D2D1::ColorF(0.30f, 0.33f, 0.38f, 0.78f) : D2D1::ColorF(0.80f, 0.82f, 0.86f, 0.76f);
                        }

                        ID2D1SolidColorBrush* pBrPrimary = nullptr;
                        ID2D1SolidColorBrush* pBrSecondary = nullptr;
                        ID2D1SolidColorBrush* pBrTime = nullptr;
                        ID2D1SolidColorBrush* pBrHint = nullptr;
                        pRT->CreateSolidColorBrush(colPrimary, &pBrPrimary);
                        pRT->CreateSolidColorBrush(colSecondary, &pBrSecondary);
                        pRT->CreateSolidColorBrush(colTime, &pBrTime);
                        pRT->CreateSolidColorBrush(colHint, &pBrHint);

                        ID2D1StrokeStyle* pRoundStroke = nullptr;
                        D2D1_STROKE_STYLE_PROPERTIES strokeProps = D2D1::StrokeStyleProperties(
                            D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND);
                        g_pD2DFactory->CreateStrokeStyle(strokeProps, nullptr, 0, &pRoundStroke);
                        const auto iconFormat = CreateUiIconFormat(DpiScaleF(16.0f, effectiveDpi));

                        // 3. Create DirectWrite Text Formats using Fluent Variable Typography (Image 1)
                        const wchar_t* fluentFont = GetPreferredFluentFontFamily();
                        IDWriteTextFormat* pFmtRow = nullptr;
                        IDWriteTextFormat* pFmtTime = nullptr;
                        IDWriteTextFormat* pFmtInput = nullptr;
                        IDWriteTextFormat* pFmtBtn = nullptr;

                        g_pDWriteFactory->CreateTextFormat(
                            fluentFont, nullptr, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL,
                            DWRITE_FONT_STRETCH_NORMAL, GetFontSizeSF(13.5f, state), L"", &pFmtRow);
                        g_pDWriteFactory->CreateTextFormat(
                            fluentFont, nullptr, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL,
                            DWRITE_FONT_STRETCH_NORMAL, GetFontSizeSF(12.0f, state), L"", &pFmtTime);
                        g_pDWriteFactory->CreateTextFormat(
                            fluentFont, nullptr, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL,
                            DWRITE_FONT_STRETCH_NORMAL, GetFontSizeSF(13.5f, state), L"", &pFmtInput);
                        g_pDWriteFactory->CreateTextFormat(
                            fluentFont, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                            DWRITE_FONT_STRETCH_NORMAL, GetFontSizeSF(13.0f, state), L"", &pFmtBtn);

                        if (pFmtRow) {
                            pFmtRow->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                            pFmtRow->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                            IDWriteInlineObject* pEllipsis = nullptr;
                            if (SUCCEEDED(g_pDWriteFactory->CreateEllipsisTrimmingSign(pFmtRow, &pEllipsis))) {
                                DWRITE_TRIMMING trim = { DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
                                pFmtRow->SetTrimming(&trim, pEllipsis);
                                pEllipsis->Release();
                            }
                        }
                        if (pFmtTime) {
                            pFmtTime->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                            pFmtTime->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                            pFmtTime->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                            IDWriteInlineObject* ellipsis = nullptr;
                            if (SUCCEEDED(g_pDWriteFactory->CreateEllipsisTrimmingSign(pFmtTime, &ellipsis))) {
                                DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
                                pFmtTime->SetTrimming(&trim, ellipsis);
                                ellipsis->Release();
                            }
                        }
                        if (pFmtInput) {
                            pFmtInput->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                            pFmtInput->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                        }
                        if (pFmtBtn) {
                            pFmtBtn->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                            pFmtBtn->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                            pFmtBtn->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                        }

                        int padTop = GetListPadding(state);
                        int rowHInt = GetRowHeight(state);
                        float textLeftX = static_cast<float>(layout.rcEdit.left);
                        bool hasScrollbar = HasVerticalScrollbar(state);
                        float sbReserve = hasScrollbar ? DpiScaleS(kBaseScrollbarReserve, state) : 0.0f;

                        const auto& strings = GetRunSupplementalStrings(state->settings.language);

                        // 4. Draw History / App Suggestion Rows
                        {
                            // lv (GPU renderer): hover and click are instant; the wheel glides
                            // without a slow start; the arrow keys slide the selection; new
                            // suggestions come in one after another. Nothing springs.
                            const bool lvMotion = lvGpu.dc != nullptr;
                            auto& mo = lvgpu::g_motion;
                            const double lvNow = lvgpu::NowSeconds();
                            const float listTop = (float)(cardTop + padTop);
                            float scrollF = (float)state->scrollOffset;
                            int firstRow = state->scrollOffset;
                            int rowSlots = visRows;
                            std::vector<std::wstring> lvKeys;
                            if (lvMotion) {
                                // lv: the wheel glides, but moves on the very next frame (ease-out, no
                                // slow start, never past the target). Ticks in a row continue
                                // from where the list is.
                                mo.scroll.easeOut = true;
                                mo.scroll.Go((float)state->scrollOffset, lvNow, 0.18);
                                scrollF = mo.scroll.Value(lvNow);
                                firstRow = (std::max)(0, (int)std::floor(scrollF));
                                rowSlots = visRows + 2;
                                lvKeys.reserve(activeRows.size());
                                for (const auto& row : activeRows) {
                                    lvKeys.push_back(GetRunItemDisplayCommand(row) + L"\x1f" + row.appName);
                                }
                                if (mo.NoteRows(lvKeys, state->scrollOffset, lvNow)) {
                                    lvgpu::g_icons.items.clear();  // Icons may have been freed.
                                }
                                mo.SetHovered(state->hoveredRow == state->selectedRow ? -1 : state->hoveredRow, lvNow);
                                if (!mo.selAlpha.set) mo.selAlpha.Snap(0);
                                if (state->selectedRow >= 0) {
                                    const bool lvByMouse = state->selectedRow == state->hoveredRow;
                                    if (mo.selLast < 0 || mo.selAlpha.Value(lvNow) <= 0.001f || lvByMouse) {
                                        mo.selRow.Snap((float)state->selectedRow);
                                    } else {
                                        mo.selRow.Go((float)state->selectedRow, lvNow, 0.18);
                                    }
                                    if (lvByMouse) mo.selAlpha.Snap(1.0f); else mo.selAlpha.Go(1.0f, lvNow, 0.14);
                                } else {
                                    mo.selAlpha.Snap(0.0f);  // lv: no fade out
                                }
                                mo.selLast = state->selectedRow;
                                mo.running |= mo.scroll.Running(lvNow) || mo.selRow.Running(lvNow) ||
                                              mo.selAlpha.Running(lvNow);
                                for (const auto& hv : mo.hovers) mo.running |= hv.alpha.Running(lvNow);
                                pRT->PushAxisAlignedClip(
                                    D2D1::RectF(0.0f, listTop, (float)w, listTop + (float)(visRows * rowHInt)),
                                    D2D1_ANTIALIAS_MODE_ALIASED);
                            }

                            auto drawRowPill = [&](float rowTop, float rowH, bool isHovered, bool isPressed, bool isSelected) {
                                    float padX = DpiScaleS(kBasePanelInset, state);
                                    float padY = DpiScaleS(kBaseRowHighlightInset, state);
                                    D2D1_RECT_F rcPill = D2D1::RectF(padX, rowTop + padY, (float)w - padX - sbReserve, rowTop + rowH - padY);
                                    const int innerRadius = state->settings.innerCornerRadius;
                                    const float innerPx = innerRadius >= 0 ? DpiScaleSF(static_cast<float>(innerRadius), state)
                                        : (rcPill.bottom - rcPill.top) * 0.5f;
                                    const float rowPillRadius = ClampCornerRadius(
                                        innerPx, rcPill.right - rcPill.left, rcPill.bottom - rcPill.top);
                                    if (state->settings.macOsUi && state->settings.macOsTheme == L"macos_liquid_glass") {
                                        // Real optical refraction + chromatic dispersion on hovered/selected row capsule!
                                        D2D1_COLOR_F rowAcc = isLight
                                            ? D2D1::ColorF(1.0f, 1.0f, 1.0f, isPressed ? 0.20f : 0.08f)
                                            : D2D1::ColorF(1.0f, 1.0f, 1.0f, isPressed ? 0.14f : 0.04f);
                                        DrawMacOs27RefractiveGlassCapsule(pRT, rcPill, rowPillRadius,
                                            state->normalX, state->normalY, effectiveDpi, isLight,
                                            isHovered || isSelected, isPressed, rowAcc);
                                    } else if (surface == SurfaceTheme::Glass) {
                                        D2D1_COLOR_F rowTint = isLight
                                            ? D2D1::ColorF(0.0f, 0.0f, 0.0f, isPressed ? 0.14f : (isSelected ? 0.09f : 0.055f))
                                            : D2D1::ColorF(1.0f, 1.0f, 1.0f, isPressed ? 0.24f : 0.13f);
                                        DrawD2DGlassButton(pRT, rcPill, rowPillRadius, effectiveDpi, rowTint, isHovered, isPressed, isLight);
                                    } else {
                                        ID2D1SolidColorBrush* pHlBr = nullptr;
                                        D2D1_COLOR_F hlCol = isLight
                                            ? D2D1::ColorF(0.0f, 0.0f, 0.0f, isPressed ? 0.12f : 0.07f)
                                            : D2D1::ColorF(1.0f, 1.0f, 1.0f, isPressed ? 0.16f : 0.10f);
                                        if (SUCCEEDED(pRT->CreateSolidColorBrush(hlCol, &pHlBr))) {
                                            pRT->FillRoundedRectangle(D2D1::RoundedRect(rcPill, rowPillRadius, rowPillRadius), pHlBr);
                                            pHlBr->Release();
                                        }
                                    }
                            };

                            // The selection slides from row to row.
                            if (lvMotion && state->selectedRow < (int)activeRows.size()) {
                                const float selA = mo.selAlpha.Value(lvNow);
                                if (selA > 0.001f) {
                                    const float selTop = listTop + (mo.selRow.Value(lvNow) - scrollF) * rowHInt;
                                    const bool selHovered = state->selectedRow >= 0 &&
                                                            state->hoveredRow == state->selectedRow;
                                    lvFaded(selA, [&] { drawRowPill(selTop, (float)rowHInt, selHovered, false, true); });
                                }
                            }

                            for (int visIdx = 0; visIdx < rowSlots; ++visIdx) {
                                int i = firstRow + visIdx;
                                if (i < 0 || i >= (int)activeRows.size()) break;

                                float rowTop = lvMotion ? listTop + ((float)i - scrollF) * rowHInt
                                                        : (float)(cardTop + padTop + visIdx * rowHInt);
                                if (lvMotion && rowTop >= listTop + (float)(visRows * rowHInt)) break;
                                float rowH   = (float)rowHInt;
                                bool isHovered  = (i == state->hoveredRow);
                                bool isPressed  = (i == state->pressedRow);
                                bool isSelected = (i == state->selectedRow);

                                if (!lvMotion) {
                                    if (isHovered || isPressed || isSelected) {
                                        drawRowPill(rowTop, rowH, isHovered, isPressed, isSelected);
                                    }
                                } else if (isPressed) {
                                    drawRowPill(rowTop, rowH, true, true, isSelected);
                                } else if (!isSelected) {
                                    const float hoverA = mo.Hover(i, lvNow);
                                    lvFaded(hoverA, [&] { drawRowPill(rowTop, rowH, true, false, false); });
                                }

                                // A new row comes in: rises a little and fades in.
                                const float arrive = lvMotion ? mo.Arrival(lvKeys[i], lvNow) : 1.0f;
                                const bool arriving = arrive < 0.999f;
                                D2D1_MATRIX_3X2_F lvRowTransform{};
                                if (arriving) {
                                    pRT->GetTransform(&lvRowTransform);
                                    pRT->SetTransform(D2D1::Matrix3x2F::Translation(
                                        0.0f, DpiScaleSF(7.0f, state) * (1.0f - arrive)) * lvRowTransform);
                                    lvGpu.dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr,
                                        D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(),
                                        (std::max)(0.0f, arrive)), nullptr);
                                }

                                const float rowCenter = rowTop + rowH * 0.5f;
                                const float insetRight = static_cast<float>(w) - DpiScaleS(kBasePanelInset, state) - sbReserve;
                                const float statusX = insetRight - DpiScaleSF(16.0f, state);
                                float rightLimit = insetRight - DpiScaleSF(10.0f, state);
                                const auto& rowItem = activeRows[i];

                                if (!rowItem.isSuggestion && state->settings.showTimestamp && pFmtTime && pBrTime && !rowItem.timeStr.empty()) {
                                    const float timeRight = statusX - DpiScaleSF(16.0f, state);
                                    rightLimit = timeRight;
                                    const std::wstring& tStr = rowItem.timeStr;
                                    const float maxTimeWidth = (std::min)(DpiScaleSF(220.0f, state), w * 0.48f);
                                    IDWriteTextLayout* pTimeLayout = nullptr;
                                    if (SUCCEEDED(g_pDWriteFactory->CreateTextLayout(
                                            tStr.c_str(), (UINT32)tStr.size(), pFmtTime, maxTimeWidth, rowH, &pTimeLayout))) {
                                        DWRITE_TEXT_METRICS tm = {};
                                        pTimeLayout->GetMetrics(&tm);
                                        DrawCenteredTextLayout(pRT, pTimeLayout,
                                            D2D1::RectF(timeRight - maxTimeWidth, rowTop, timeRight, rowTop + rowH), pBrTime);
                                        rightLimit = timeRight - (std::min)(maxTimeWidth, tm.widthIncludingTrailingWhitespace) -
                                                     DpiScaleSF(12.0f, state);
                                        pTimeLayout->Release();
                                    }
                                    if (rowItem.isPinned) {
                                        ID2D1SolidColorBrush* pPinBr = nullptr;
                                        D2D1_COLOR_F pinCol = isLight
                                            ? D2D1::ColorF(0.82f, 0.45f, 0.05f, 0.95f)
                                            : D2D1::ColorF(1.00f, 0.78f, 0.28f, 0.95f);
                                        if (SUCCEEDED(pRT->CreateSolidColorBrush(pinCol, &pPinBr))) {
                                            DrawRunUiIcon(pRT, pPinBr, pRoundStroke, FluentMenuIcon::Pin,
                                                          statusX, rowCenter, effectiveDpi, iconFormat.get());
                                            pPinBr->Release();
                                        }
                                    } else {
                                        DrawRunUiIcon(pRT, pBrTime, pRoundStroke, FluentMenuIcon::History,
                                                      statusX, rowCenter, effectiveDpi, iconFormat.get());
                                    }
                                } else if (!rowItem.isSuggestion && rowItem.isPinned && pRoundStroke) {
                                    rightLimit = statusX - DpiScaleSF(13.0f, state);
                                    ID2D1SolidColorBrush* pPinBr = nullptr;
                                    D2D1_COLOR_F pinCol = isLight
                                        ? D2D1::ColorF(0.82f, 0.45f, 0.05f, 0.95f)
                                        : D2D1::ColorF(1.00f, 0.78f, 0.28f, 0.95f);
                                    if (SUCCEEDED(pRT->CreateSolidColorBrush(pinCol, &pPinBr))) {
                                        DrawRunUiIcon(pRT, pPinBr, pRoundStroke, FluentMenuIcon::Pin,
                                                      statusX, rowCenter, effectiveDpi, iconFormat.get());
                                        pPinBr->Release();
                                    }
                                } else if (rowItem.isSuggestion && pBrTime && pRoundStroke) {
                                    rightLimit = statusX - DpiScaleSF(13.0f, state);
                                    DrawRunUiIcon(pRT, pBrTime, pRoundStroke, FluentMenuIcon::RunArrow,
                                                  statusX, rowCenter, effectiveDpi, iconFormat.get());
                                }

                                if (pFmtRow && pBrPrimary) {
                                    const std::wstring& cmdStr = GetRunItemDisplayCommand(rowItem);
                                    const std::wstring& appStr = rowItem.appName;
                                    std::wstring fullStr = cmdStr;
                                    if (!appStr.empty() && _wcsicmp(cmdStr.c_str(), appStr.c_str()) != 0) {
                                        fullStr += L"   –   " + appStr;
                                    }

                                    const float availW = (std::max)(0.0f, rightLimit - textLeftX);
                                    IDWriteTextLayout* pRowLayout = nullptr;
                                    if (availW > 0.0f && SUCCEEDED(g_pDWriteFactory->CreateTextLayout(
                                            fullStr.c_str(), (UINT32)fullStr.size(), pFmtRow, availW, rowH, &pRowLayout))) {
                                        DWRITE_TEXT_RANGE cmdRange = { 0, (UINT32)cmdStr.size() };
                                        pRowLayout->SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD, cmdRange);

                                        if (fullStr.size() > cmdStr.size() && pBrSecondary) {
                                            DWRITE_TEXT_RANGE appRange = {
                                                (UINT32)cmdStr.size(),
                                                (UINT32)(fullStr.size() - cmdStr.size())
                                            };
                                            pRowLayout->SetDrawingEffect(pBrSecondary, appRange);
                                        }

                                        DrawCenteredTextLayout(pRT, pRowLayout,
                                            D2D1::RectF(textLeftX, rowTop, textLeftX + availW, rowTop + rowH), pBrPrimary);
                                        pRowLayout->Release();
                                    }
                                }
                                if (lvMotion) {
                                    const float iconSize = (float)DpiScaleS(18, state);
                                    const float iconX = (float)DpiScaleS(22, state);
                                    const float iconY = rowTop + std::floor((rowH - iconSize) * 0.5f);
                                    LvDrawIconCached(pRT, ResolveRunRowIcon(state, i),
                                        D2D1::RectF(iconX, iconY, iconX + iconSize, iconY + iconSize));
                                }
                                if (arriving) {
                                    lvGpu.dc->PopLayer();
                                    pRT->SetTransform(lvRowTransform);
                                }
                            }
                            if (lvMotion) pRT->PopAxisAlignedClip();
                        }

                        // 4b. Draw Sleek Fluent Vertical Scrollbar inside Detached Card
                        if (hasScrollbar) {
                            RECT rcTrackWin = GetScrollbarTrackRect(state);
                            RECT rcThumbWin = GetScrollbarThumbRect(state);
                            D2D1_RECT_F rcTrack = D2D1::RectF((float)rcTrackWin.left, (float)rcTrackWin.top,
                                                              (float)rcTrackWin.right, (float)rcTrackWin.bottom);
                            D2D1_RECT_F rcThumb = D2D1::RectF((float)rcThumbWin.left, (float)rcThumbWin.top,
                                                              (float)rcThumbWin.right, (float)rcThumbWin.bottom);
                            float sbRadius = (rcTrack.right - rcTrack.left) * 0.5f;

                            ID2D1SolidColorBrush* pTrackBr = nullptr;
                            D2D1_COLOR_F trackCol = isLight
                                ? D2D1::ColorF(0.0f, 0.0f, 0.0f, state->scrollbarHovered ? 0.10f : 0.05f)
                                : D2D1::ColorF(1.0f, 1.0f, 1.0f, state->scrollbarHovered ? 0.12f : 0.06f);
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(trackCol, &pTrackBr))) {
                                pRT->FillRoundedRectangle(D2D1::RoundedRect(rcTrack, sbRadius, sbRadius), pTrackBr);
                                pTrackBr->Release();
                            }

                            ID2D1SolidColorBrush* pThumbBr = nullptr;
                            float thumbAlpha = state->scrollbarDragging ? 0.72f : (state->scrollbarHovered ? 0.55f : 0.36f);
                            D2D1_COLOR_F thumbCol = isLight
                                ? D2D1::ColorF(0.15f, 0.18f, 0.24f, thumbAlpha)
                                : D2D1::ColorF(0.92f, 0.94f, 0.98f, thumbAlpha);
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(thumbCol, &pThumbBr))) {
                                pRT->FillRoundedRectangle(D2D1::RoundedRect(rcThumb, sbRadius, sbRadius), pThumbBr);
                                pThumbBr->Release();
                            }
                        }

                        // 5. Draw Input Text inside the Pill Input Bar (supports multi-line wrap in Translate Mode)
                        const RECT rcEditWin = layout.rcEdit;
                        const float editH = static_cast<float>(rcEditWin.bottom - rcEditWin.top);
                        const float editTop = (rcBarPill.top + rcBarPill.bottom - editH) * 0.5f;
                        const auto rcEdit = D2D1::RectF(static_cast<float>(rcEditWin.left), editTop,
                                                       static_cast<float>(rcEditWin.right), editTop + editH);
                        const float editW = rcEdit.right - rcEdit.left;
                        const auto inputLine = MeasureTextLine(pFmtInput);
                        const float inputTextTop = rcEdit.top + inputLine.offset;

                        DWORD selStart = 0, selEnd = 0;
                        std::wstring displayStr = GetEffectiveInputText(state->hModernEdit, &selStart, &selEnd);
                        UINT32 textLen = (UINT32)displayStr.size();
                        if (selStart > textLen) selStart = textLen;
                        if (selEnd > textLen)   selEnd = textLen;

                        pRT->PushAxisAlignedClip(rcEdit, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

                        float caretXPos = 0.0f;
                        const float caretH = inputLine.height > 0.0f ? (std::min)(inputLine.height, editH) : editH;
                        const float caretYPos = inputTextTop + (editH - caretH) * 0.5f;
                        float scrollOffsetX = 0.0f;

                        const wchar_t* placeholderStr = state->settings.dialogLayout == DialogLayout::Pill
                            ? strings.compactPlaceholder
                            : state->i18n.placeholder;

                        if (textLen == 0) {
                            if (pFmtInput && pBrHint) {
                                DrawCenteredText(pRT, placeholderStr, static_cast<UINT32>(wcslen(placeholderStr)),
                                                 pFmtInput, rcEdit, pBrHint, inputLine.offset);
                            }
                        } else if (pFmtInput && pBrPrimary) {
                            IDWriteTextLayout* pInputLayout = nullptr;
                            if (SUCCEEDED(g_pDWriteFactory->CreateTextLayout(
                                    displayStr.c_str(), textLen, pFmtInput, 10000.0f, editH, &pInputLayout))) {
                                FLOAT hitX = 0.0f, hitY = 0.0f;
                                DWRITE_HIT_TEST_METRICS htm = {};
                                if (SUCCEEDED(pInputLayout->HitTestTextPosition(selEnd, FALSE, &hitX, &hitY, &htm))) {
                                    caretXPos = hitX;
                                }

                                float scrollPad = DpiScaleSF(6.0f, state);
                                if (caretXPos > editW - scrollPad) {
                                    scrollOffsetX = caretXPos - (editW - scrollPad);
                                }

                                if (selStart != selEnd) {
                                    DWORD s0 = (std::min)(selStart, selEnd);
                                    DWORD s1 = (std::max)(selStart, selEnd);
                                    FLOAT x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
                                    DWRITE_HIT_TEST_METRICS m0 = {}, m1 = {};
                                    pInputLayout->HitTestTextPosition(s0, FALSE, &x0, &y0, &m0);
                                    pInputLayout->HitTestTextPosition(s1, FALSE, &x1, &y1, &m1);

                                    D2D1_COLOR_F accent = GetSystemAccentColorF();
                                    accent.a = 0.45f;
                                    ID2D1SolidColorBrush* pSelBr = nullptr;
                                    if (SUCCEEDED(pRT->CreateSolidColorBrush(accent, &pSelBr))) {
                                        const float selTop = inputTextTop + m0.top;
                                        pRT->FillRectangle(
                                            D2D1::RectF(rcEdit.left + x0 - scrollOffsetX, selTop,
                                                        rcEdit.left + x1 - scrollOffsetX, selTop + m0.height),
                                            pSelBr);
                                        pSelBr->Release();
                                    }
                                }

                                pRT->DrawTextLayout(D2D1::Point2F(rcEdit.left - scrollOffsetX, inputTextTop),
                                                    pInputLayout, pBrPrimary, D2D1_DRAW_TEXT_OPTIONS_NO_SNAP);
                                pInputLayout->Release();
                            }
                        }

                        bool editFocused = (GetFocus() == state->hModernEdit) ||
                                           (GetForegroundWindow() == hWnd && !state->isBrowsingFile);
                        if (lvGpu.dc && pBrPrimary) {
                            // lv: the caret glides to its place and its blink fades.
                            auto& mo = lvgpu::g_motion;
                            const double now = lvgpu::NowSeconds();
                            float cx = rcEdit.left + caretXPos - scrollOffsetX + DpiScaleSF(0.8f, state);
                            cx = std::clamp(cx, rcEdit.left + DpiScaleSF(0.8f, state), rcEdit.right - DpiScaleSF(1.5f, state));
                            const bool show = editFocused && state->caretVisible;
                            const bool moved = mo.caretX.set && std::fabs(mo.caretX.to - cx) > 0.01f;
                            mo.caretX.Go(cx, now, 0.085);
                            if (!mo.caretAlpha.set || moved) {
                                mo.caretAlpha.Snap(show ? 1.0f : 0.0f);
                            } else {
                                mo.caretAlpha.Go(show ? 1.0f : 0.0f, now, 0.16);
                            }
                            mo.running |= mo.caretX.Running(now) || mo.caretAlpha.Running(now);
                            const float caretA = editFocused ? mo.caretAlpha.Value(now) : 0.0f;
                            if (caretA > 0.003f) {
                                const float drawX = mo.caretX.Value(now);
                                float padY = DpiScaleSF(3.5f, state);
                                pBrPrimary->SetOpacity(caretA);
                                pRT->DrawLine(D2D1::Point2F(drawX, caretYPos + padY),
                                              D2D1::Point2F(drawX, caretYPos + caretH - padY),
                                              pBrPrimary, DpiScaleSF(1.25f, state));
                                pBrPrimary->SetOpacity(1.0f);
                            }
                        } else if (editFocused && state->caretVisible && pBrPrimary) {
                            float cx = rcEdit.left + caretXPos - scrollOffsetX + DpiScaleSF(0.8f, state);
                            cx = std::clamp(cx, rcEdit.left + DpiScaleSF(0.8f, state), rcEdit.right - DpiScaleSF(1.5f, state));
                            float padY = DpiScaleSF(3.5f, state);
                            pRT->DrawLine(D2D1::Point2F(cx, caretYPos + padY),
                                          D2D1::Point2F(cx, caretYPos + caretH - padY),
                                          pBrPrimary, DpiScaleSF(1.25f, state));
                        }

                        pRT->PopAxisAlignedClip();

                        // 6. Draw action buttons in the input bar.
                        const bool isFluent = state->settings.dialogLayout == DialogLayout::Fluent;
                        enum class ActionBtnKind { Browse, Run, Exit, Gear };
                        auto drawActionButton = [&](RECT rWin, const wchar_t* label, ActionBtnKind kind,
                                                    bool hovered, bool pressed) {
                            if (rWin.right <= rWin.left || rWin.bottom <= rWin.top) return;
                            D2D1_RECT_F rcBtn = D2D1::RectF((float)rWin.left, (float)rWin.top,
                                                            (float)rWin.right, (float)rWin.bottom);
                            float btnRadius = isFluent ? DpiScaleSF(4.0f, state)
                                                       : (rcBtn.bottom - rcBtn.top) * 0.5f;
                            D2D1_ROUNDED_RECT rr = D2D1::RoundedRect(rcBtn, btnRadius, btnRadius);

                            D2D1_COLOR_F contentCol = {};

                            if (!isFluent && surface == SurfaceTheme::Glass && !highContrast) {
                                D2D1_COLOR_F glassTint = {};
                                if (kind == ActionBtnKind::Browse || kind == ActionBtnKind::Gear) {
                                    glassTint = isLight
                                        ? D2D1::ColorF(0.06f, 0.08f, 0.14f, pressed ? 0.16f : (hovered ? 0.10f : 0.05f))
                                        : D2D1::ColorF(0.85f, 0.92f, 1.00f, pressed ? 0.20f : (hovered ? 0.13f : 0.07f));
                                } else if (kind == ActionBtnKind::Run) {
                                    glassTint = isLight
                                        ? D2D1::ColorF(0.06f, 0.45f, 0.90f, pressed ? 0.34f : (hovered ? 0.24f : 0.14f))
                                        : D2D1::ColorF(0.12f, 0.54f, 0.98f, pressed ? 0.40f : (hovered ? 0.30f : 0.18f));
                                } else {
                                    glassTint = isLight
                                        ? D2D1::ColorF(0.82f, 0.16f, 0.26f, pressed ? 0.30f : (hovered ? 0.20f : 0.12f))
                                        : D2D1::ColorF(0.92f, 0.22f, 0.32f, pressed ? 0.36f : (hovered ? 0.26f : 0.16f));
                                }
                                if (state->settings.macOsUi && state->settings.macOsTheme == L"macos_liquid_glass") {
                                    // Real optical pixel refraction + prismatic chromatic rim on every Liquid Glass button!
                                    D2D1_COLOR_F btnTint = (kind == ActionBtnKind::Run)
                                        ? (isLight ? D2D1::ColorF(0.00f, 0.48f, 1.00f, pressed ? 0.36f : (hovered ? 0.28f : 0.20f))
                                                   : D2D1::ColorF(0.04f, 0.52f, 1.00f, pressed ? 0.40f : (hovered ? 0.30f : 0.22f)))
                                        : D2D1::ColorF(1.0f, 1.0f, 1.0f, pressed ? 0.14f : (hovered ? 0.08f : 0.02f));
                                    DrawMacOs27RefractiveGlassCapsule(pRT, rcBtn, btnRadius,
                                        state->normalX, state->normalY, effectiveDpi, isLight,
                                        hovered, pressed, btnTint);
                                } else {
                                    DrawD2DGlassButton(pRT, rcBtn, btnRadius, effectiveDpi, glassTint, hovered, pressed, isLight);
                                }
                                contentCol = isLight
                                    ? D2D1::ColorF(0.05f, 0.06f, 0.10f, pressed ? 0.86f : 1.0f)
                                    : D2D1::ColorF(0.99f, 0.99f, 1.00f, pressed ? 0.86f : 1.0f);
                            } else {
                                D2D1_COLOR_F fillCol = {};
                                D2D1_COLOR_F borderCol = {};
                                if (isFluent) {
                                    auto systemColor = [](int index) {
                                        COLORREF color = GetSysColor(index);
                                        return D2D1::ColorF(GetRValue(color) / 255.0f,
                                                            GetGValue(color) / 255.0f,
                                                            GetBValue(color) / 255.0f);
                                    };
                                    const bool isRun = kind == ActionBtnKind::Run;
                                    if (highContrast) {
                                        const bool highlighted = pressed || hovered;
                                        fillCol = systemColor(highlighted ? COLOR_HIGHLIGHT : COLOR_BTNFACE);
                                        if (isRun) borderCol = systemColor(COLOR_BTNTEXT);
                                        contentCol = systemColor(highlighted ? COLOR_HIGHLIGHTTEXT : COLOR_BTNTEXT);
                                    } else {
                                        const float ink = isLight ? 0.0f : 1.0f;
                                        if (isRun) {
                                            D2D1_COLOR_F acc = GetWindowsSystemAccentColor(isLight);
                                            float mul = pressed ? 0.84f : (hovered ? 1.08f : 1.0f);
                                            fillCol = D2D1::ColorF(
                                                (std::min)(1.0f, acc.r * mul),
                                                (std::min)(1.0f, acc.g * mul),
                                                (std::min)(1.0f, acc.b * mul),
                                                pressed ? 0.88f : (hovered ? 0.98f : 0.92f));
                                            borderCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, isLight ? 0.14f : 0.20f);
                                            contentCol = isLight
                                                ? D2D1::ColorF(1.0f, 1.0f, 1.0f, pressed ? 0.85f : 1.0f)
                                                : D2D1::ColorF(0.05f, 0.06f, 0.09f, pressed ? 0.82f : 0.96f);
                                        } else if (kind == ActionBtnKind::Exit && (hovered || pressed)) {
                                            fillCol = D2D1::ColorF(0.77f, 0.17f, 0.22f, pressed ? 0.85f : 0.72f);
                                            borderCol = D2D1::ColorF(1.0f, 0.45f, 0.48f, 0.32f);
                                            contentCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
                                        } else {
                                            fillCol = isLight
                                                ? D2D1::ColorF(1.0f, 1.0f, 1.0f, pressed ? 0.40f : (hovered ? 0.76f : 0.56f))
                                                : D2D1::ColorF(1.0f, 1.0f, 1.0f, pressed ? 0.045f : (hovered ? 0.115f : 0.065f));
                                            borderCol = D2D1::ColorF(ink, ink, ink, isLight ? 0.10f : 0.09f);
                                            contentCol = D2D1::ColorF(ink, ink, ink, pressed ? 0.68f : 0.92f);
                                        }
                                    }
                                } else if (kind == ActionBtnKind::Browse || kind == ActionBtnKind::Gear) {
                                    fillCol = D2D1::ColorF(0.17f, 0.18f, 0.22f, pressed ? 0.95f : (hovered ? 0.91f : 0.86f));
                                    borderCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, hovered ? 0.28f : 0.16f);
                                    contentCol = D2D1::ColorF(0.98f, 0.98f, 0.99f, 1.0f);
                                } else if (kind == ActionBtnKind::Run) {
                                    fillCol = pressed
                                        ? D2D1::ColorF(0.07f, 0.40f, 0.74f, 0.96f)
                                        : (hovered ? D2D1::ColorF(0.14f, 0.52f, 0.89f, 0.98f)
                                                   : D2D1::ColorF(0.09f, 0.47f, 0.83f, 0.95f));
                                    borderCol = D2D1::ColorF(0.38f, 0.68f, 0.98f, hovered ? 0.65f : 0.40f);
                                    contentCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
                                } else {
                                    fillCol = pressed
                                        ? D2D1::ColorF(0.25f, 0.11f, 0.14f, 0.94f)
                                        : (hovered ? D2D1::ColorF(0.39f, 0.16f, 0.21f, 0.96f)
                                                   : D2D1::ColorF(0.31f, 0.13f, 0.17f, 0.90f));
                                    borderCol = D2D1::ColorF(0.66f, 0.28f, 0.34f, hovered ? 0.62f : 0.40f);
                                    contentCol = D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f);
                                }

                                if (pressed && !isFluent) {
                                    contentCol.a *= 0.86f;
                                }

                                ID2D1SolidColorBrush* pFillBr = nullptr;
                                if (fillCol.a > 0.0f && SUCCEEDED(pRT->CreateSolidColorBrush(fillCol, &pFillBr))) {
                                    pRT->FillRoundedRectangle(rr, pFillBr);
                                    pFillBr->Release();
                                }

                                ID2D1SolidColorBrush* pBorderBr = nullptr;
                                if (borderCol.a > 0.0f && SUCCEEDED(pRT->CreateSolidColorBrush(borderCol, &pBorderBr))) {
                                    pRT->DrawRoundedRectangle(rr, pBorderBr, DpiScaleSF(1.0f, state));
                                    pBorderBr->Release();
                                }
                            }

                            ID2D1SolidColorBrush* pContentBr = nullptr;
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(contentCol, &pContentBr))) {
                                bool iconOnly = (label == nullptr || label[0] == L'\0');
                                float iconCx = iconOnly
                                    ? ((rcBtn.left + rcBtn.right) * 0.5f)
                                    : (rcBtn.right - DpiScaleSF(16.0f, state));
                                float iconCy = (rcBtn.top + rcBtn.bottom) * 0.5f;

                                if (!iconOnly && pFmtBtn && label) {
                                    D2D1_RECT_F rcText = D2D1::RectF(
                                        rcBtn.left + DpiScaleSF(13.0f, state),
                                        rcBtn.top,
                                        rcBtn.right - DpiScaleSF(26.0f, state),
                                        rcBtn.bottom);
                                    DrawCenteredText(pRT, label, (UINT32)wcslen(label), pFmtBtn, rcText, pContentBr);
                                }

                                const auto icon = kind == ActionBtnKind::Gear ? FluentMenuIcon::Settings
                                    : kind == ActionBtnKind::Browse ? FluentMenuIcon::FolderPick
                                    : kind == ActionBtnKind::Run ? FluentMenuIcon::RunArrow : FluentMenuIcon::Close;
                                DrawRunUiIcon(pRT, pContentBr, pRoundStroke, icon,
                                              iconCx, iconCy, effectiveDpi, iconFormat.get());

                                pContentBr->Release();
                            }
                        };

                        bool isCompact = state->settings.dialogLayout == DialogLayout::Pill;
                        bool compactActions = isCompact || isFluent || state->settings.macOsUi;
                        // lv: hover cross-fades in and out (GPU renderer).
                        auto lvActionButton = [&](int index, RECT rWin, const wchar_t* label, ActionBtnKind kind,
                                                  bool hovered, bool pressed) {
                            if (!lvGpu.dc) {
                                drawActionButton(rWin, label, kind, hovered, pressed);
                                return;
                            }
                            auto& tween = lvgpu::g_motion.buttons[index];
                            const double now = lvgpu::NowSeconds();
                            if (!tween.set) tween.Snap(0);
                            tween.Snap(hovered || pressed ? 1.0f : 0.0f); // lv: instant
                            lvgpu::g_motion.running |= tween.Running(now);
                            const float a = pressed ? 1.0f : tween.Value(now);
                            if (pressed || a >= 0.999f) {
                                drawActionButton(rWin, label, kind, true, pressed);
                            } else if (a <= 0.001f) {
                                drawActionButton(rWin, label, kind, false, false);
                            } else {
                                lvFaded(1.0f - a, [&] { drawActionButton(rWin, label, kind, false, false); });
                                lvFaded(a, [&] { drawActionButton(rWin, label, kind, true, false); });
                            }
                        };
                        lvActionButton(0, layout.rcBrowse, compactActions ? nullptr : state->i18n.browseBtn,
                                       ActionBtnKind::Browse, state->browseHovered, state->browsePressed);
                        const wchar_t* runBtnLabel   = isCompact ? nullptr : state->i18n.runBtn;
                        const wchar_t* closeBtnLabel = compactActions ? nullptr : state->i18n.exitBtn;
                        lvActionButton(1, layout.rcRun,   runBtnLabel,   ActionBtnKind::Run,  state->btnHovered,   state->btnPressed);
                        lvActionButton(2, layout.rcClose, closeBtnLabel, ActionBtnKind::Exit, state->closeHovered, state->closePressed);
                        lvActionButton(3, layout.rcGear,  nullptr,       ActionBtnKind::Gear, state->gearHovered,  state->gearPressed);

                        const bool terminalPreview = state->enterPreview == RunEnterAction::Terminal;
                        if (terminalPreview || (state->settings.inlineAdminIndicator && ShouldShowRunElevation(state))) {
                            winrt::com_ptr<ID2D1SolidColorBrush> indicatorBrush;
                            const D2D1_COLOR_F indicatorColor = highContrast ? colPrimary : isLight
                                ? D2D1::ColorF(0.70f, 0.35f, 0.01f, 1.0f)
                                : D2D1::ColorF(1.00f, 0.71f, 0.18f, 1.0f);
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(indicatorColor, indicatorBrush.put()))) {
                                const auto& box = layout.rcModifierIndicator;
                                const auto glyph = terminalPreview ? FluentMenuIcon::Terminal : FluentMenuIcon::AdminShield;
                                DrawRunUiIcon(pRT, indicatorBrush.get(), pRoundStroke, glyph,
                                    (box.left + box.right) * 0.5f, (box.top + box.bottom) * 0.5f, effectiveDpi, iconFormat.get());
                            }
                        }

                        // Separate administrator indicator panel.
                        const wchar_t* adminStatus = GetRunDisplaySettingStrings(state->settings.language).adminTitle;
                        if (adminH > 0) {
                            D2D1_ROUNDED_RECT rrAdmin = D2D1::RoundedRect(rcAdminPill, adminCornerR, adminCornerR);
                            if (!highContrast) {
                                D2D1_GRADIENT_STOP ambStops[2] = {
                                    { 0.0f, D2D1::ColorF(1.00f, 0.58f, 0.08f, isLight ? 0.17f : 0.22f) },
                                    { 1.0f, D2D1::ColorF(0.96f, 0.42f, 0.04f, isLight ? 0.11f : 0.15f) }
                                };
                                ID2D1GradientStopCollection* pAmbStops = nullptr;
                                if (SUCCEEDED(pRT->CreateGradientStopCollection(ambStops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, &pAmbStops)) && pAmbStops) {
                                    ID2D1LinearGradientBrush* pAmbWash = nullptr;
                                    D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES gp = D2D1::LinearGradientBrushProperties(
                                        D2D1::Point2F(rcAdminPill.left, rcAdminPill.top),
                                        D2D1::Point2F(rcAdminPill.right, rcAdminPill.bottom));
                                    if (SUCCEEDED(pRT->CreateLinearGradientBrush(gp, pAmbStops, &pAmbWash)) && pAmbWash) {
                                        pRT->FillRoundedRectangle(rrAdmin, pAmbWash);
                                        pAmbWash->Release();
                                    }
                                    pAmbStops->Release();
                                }
                            }

                            D2D1_COLOR_F colAmberBanner = highContrast
                                ? colPrimary
                                : (isLight ? D2D1::ColorF(0.80f, 0.36f, 0.01f, 1.00f)
                                           : D2D1::ColorF(1.00f, 0.71f, 0.18f, 1.00f));
                            ID2D1SolidColorBrush* pBrAmberBanner = nullptr;
                            if (SUCCEEDED(pRT->CreateSolidColorBrush(colAmberBanner, &pBrAmberBanner)) && pBrAmberBanner) {
                                float pillInnerPadX = DpiScaleS(kBasePanelInset, state);
                                float iconSlotW     = DpiScaleSF(19.0f, state);
                                float availBannerW  = (std::max)(DpiScaleSF(60.0f, state),
                                                                 (rcAdminPill.right - rcAdminPill.left) - pillInnerPadX * 2.0f - iconSlotW);
                                float targetFontPx  = DpiScaleSF(12.2f, state);
                                UINT32 bannerLen    = (UINT32)wcslen(adminStatus);
                                float measuredTextW = availBannerW;

                                IDWriteTextFormat* pFmtMeasure = nullptr;
                                if (SUCCEEDED(g_pDWriteFactory->CreateTextFormat(
                                        fluentFont, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                                        DWRITE_FONT_STRETCH_NORMAL, targetFontPx, L"", &pFmtMeasure)) && pFmtMeasure) {
                                    pFmtMeasure->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                                    IDWriteTextLayout* pMeasureLayout = nullptr;
                                    if (SUCCEEDED(g_pDWriteFactory->CreateTextLayout(
                                            adminStatus, bannerLen, pFmtMeasure, 2000.0f, (float)adminH, &pMeasureLayout)) && pMeasureLayout) {
                                        DWRITE_TEXT_METRICS tm = {};
                                        if (SUCCEEDED(pMeasureLayout->GetMetrics(&tm))) {
                                            measuredTextW = tm.widthIncludingTrailingWhitespace;
                                            if (measuredTextW > availBannerW && measuredTextW > 1.0f) {
                                                float ratio = availBannerW / measuredTextW;
                                                targetFontPx = (std::max)(DpiScaleF(9.4f, state->dpi), targetFontPx * ratio);
                                                measuredTextW = availBannerW;
                                            }
                                        }
                                        pMeasureLayout->Release();
                                    }
                                    pFmtMeasure->Release();
                                }

                                IDWriteTextFormat* pFmtAdmin = nullptr;
                                if (SUCCEEDED(g_pDWriteFactory->CreateTextFormat(
                                        fluentFont, nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL,
                                        DWRITE_FONT_STRETCH_NORMAL, targetFontPx, L"", &pFmtAdmin)) && pFmtAdmin) {
                                    pFmtAdmin->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                                    pFmtAdmin->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
                                    IDWriteInlineObject* pAdminEllipsis = nullptr;
                                    if (SUCCEEDED(g_pDWriteFactory->CreateEllipsisTrimmingSign(pFmtAdmin, &pAdminEllipsis)) && pAdminEllipsis) {
                                        DWRITE_TRIMMING trim = { DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
                                        pFmtAdmin->SetTrimming(&trim, pAdminEllipsis);
                                        pAdminEllipsis->Release();
                                    }

                                    IDWriteTextLayout* pFinalLayout = nullptr;
                                    if (SUCCEEDED(g_pDWriteFactory->CreateTextLayout(
                                            adminStatus, bannerLen, pFmtAdmin, availBannerW, (float)adminH, &pFinalLayout)) && pFinalLayout) {
                                        DWRITE_TEXT_METRICS tmFinal = {};
                                        if (SUCCEEDED(pFinalLayout->GetMetrics(&tmFinal))) {
                                            measuredTextW = (std::min)(availBannerW, tmFinal.widthIncludingTrailingWhitespace + DpiScaleSF(2.0f, state));
                                        }
                                        float groupW = iconSlotW + measuredTextW;
                                        float groupStartX = (rcAdminPill.left + rcAdminPill.right - groupW) * 0.5f;
                                        groupStartX = (std::max)(rcAdminPill.left + pillInnerPadX, groupStartX);
                                        float centerY = (rcAdminPill.top + rcAdminPill.bottom) * 0.5f;

                                        const float iconCenter = 8.0f;
                                        DrawRunUiIcon(pRT, pBrAmberBanner, pRoundStroke, FluentMenuIcon::AdminShield,
                                                      groupStartX + DpiScaleSF(iconCenter, state), centerY, effectiveDpi,
                                                      iconFormat.get(), 0.90f);
                                        const float textLeft = groupStartX + iconSlotW;
                                        DrawCenteredTextLayout(pRT, pFinalLayout,
                                            D2D1::RectF(textLeft, rcAdminPill.top,
                                                        (std::min)(textLeft + availBannerW, rcAdminPill.right - pillInnerPadX),
                                                        rcAdminPill.bottom), pBrAmberBanner);
                                        pFinalLayout->Release();
                                    }
                                    pFmtAdmin->Release();
                                }
                                pBrAmberBanner->Release();
                            }
                        }

                        const auto borderMode = ResolveWindowBorderMode(state->settings.windowBorderMode, highContrast);
                        if (borderMode != WindowBorderMode::Off) {
                            auto drawSurfaceBorder = [&](const D2D1_RECT_F& rc, float cr, float thick, const D2D1_COLOR_F* color) {
                                if (color) {
                                    ID2D1SolidColorBrush* pBrRim = nullptr;
                                    if (SUCCEEDED(pRT->CreateSolidColorBrush(*color, &pBrRim)) && pBrRim) {
                                        pRT->DrawRoundedRectangle(D2D1::RoundedRect(rc, cr, cr), pBrRim, DpiScaleSF(thick, state));
                                        pBrRim->Release();
                                    }
                                } else {
                                    DrawD2DGlassRim(pRT, rc, cr, effectiveDpi, isLight, thick);
                                }
                            };
                            if (isUnifiedPanel) {
                                if (state->settings.macOsUi && state->settings.macOsTheme == L"macos_liquid_glass") {
                                    // Pure crystal-clear interior + crisp Apple dual-angle Fresnel specular rim
                                    DrawMacOs27SpecularGlassRim(pRT, rcUnified, unifiedCornerR, DpiScaleSF(1.5f, state), isLight);
                                } else if (borderMode == WindowBorderMode::Default) {
                                    const auto* custom = themeVis.hasCustomBorder ? &themeVis.borderColor : nullptr;
                                    drawSurfaceBorder(rcUnified, unifiedCornerR, 1.25f, custom);
                                } else {
                                    const D2D1_COLOR_F outline = GetWindowsBorderColor(highContrast, GetForegroundWindow() == hWnd,
                                                                                       isLight, /*isFlyout=*/false);
                                    drawSurfaceBorder(rcUnified, unifiedCornerR, 1.0f, &outline);
                                }
                                // Crisp 1px horizontal dividers between unified sections (zero extra rounded corner seams!)
                                D2D1_COLOR_F sepCol = isLight
                                    ? D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.10f)
                                    : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.11f);
                                ID2D1SolidColorBrush* pBrSep = nullptr;
                                if (SUCCEEDED(pRT->CreateSolidColorBrush(sepCol, &pBrSep)) && pBrSep) {
                                    const float sepL = rimInset + DpiScaleSF(1.0f, state);
                                    const float sepR = (float)w - rimInset - DpiScaleSF(1.0f, state);
                                    const float sepW = DpiScaleSF(1.0f, state);
                                    int macTitleH = GetMacOsTitleBarHeight(state);
                                    if (macTitleH > 0) {
                                        pRT->DrawLine(D2D1::Point2F(sepL, (float)macTitleH), D2D1::Point2F(sepR, (float)macTitleH), pBrSep, sepW);
                                    }
                                    if (cardH > 0) {
                                        float divY = IsInputAboveLists(state) ? (float)cardTop : (float)(cardTop + cardH);
                                        pRT->DrawLine(D2D1::Point2F(sepL, divY), D2D1::Point2F(sepR, divY), pBrSep, sepW);
                                    }
                                    if (adminH > 0) {
                                        float divY = IsInputAboveLists(state) ? (float)adminTop : (float)(adminTop + adminH);
                                        pRT->DrawLine(D2D1::Point2F(sepL, divY), D2D1::Point2F(sepR, divY), pBrSep, sepW);
                                    }
                                    pBrSep->Release();
                                }
                            } else if (borderMode == WindowBorderMode::Default) {
                                const auto* custom = themeVis.hasCustomBorder ? &themeVis.borderColor : nullptr;
                                const auto adminColor = D2D1::ColorF(1.00f, 0.65f, 0.14f, isLight ? 0.65f : 0.78f);
                                if (cardH > 0) drawSurfaceBorder(rcHistCard, histCornerR, 1.25f, custom);
                                if (adminH > 0) drawSurfaceBorder(rcAdminPill, adminCornerR, 1.15f, &adminColor);
                                drawSurfaceBorder(rcBarPill, barCornerR, 1.25f, custom);
                            } else {
                                const D2D1_COLOR_F outline = GetWindowsBorderColor(highContrast, GetForegroundWindow() == hWnd,
                                                                                   isLight, /*isFlyout=*/false);
                                if (cardH > 0) drawSurfaceBorder(rcHistCard, histCornerR, 1.0f, &outline);
                                if (adminH > 0) drawSurfaceBorder(rcAdminPill, adminCornerR, 1.0f, &outline);
                                drawSurfaceBorder(rcBarPill, barCornerR, 1.0f, &outline);
                            }
                        }

                        // macOS 27 Run Dialog Titlebar + 3 Traffic Light Controls (with authentic ×, −, + hover glyphs!)
                        if (int macTitleH = GetMacOsTitleBarHeight(state); macTitleH > 0) {
                            const float dotY = macTitleH * 0.5f;
                            const float dotR = DpiScaleSF(5.8f, state);
                            const float dotX0 = DpiScaleSF(18.0f, state);
                            const float dotGap = DpiScaleSF(19.0f, state);
                            const D2D1_COLOR_F dotCols[3] = {
                                D2D1::ColorF(1.000f, 0.373f, 0.337f, 1.0f), // Red (Close)
                                D2D1::ColorF(1.000f, 0.741f, 0.180f, 1.0f), // Yellow (Minimize)
                                D2D1::ColorF(0.153f, 0.788f, 0.247f, 1.0f)  // Green (Settings)
                            };
                            ID2D1SolidColorBrush* pGlyphBr = nullptr;
                            if (state->macTrafficHovered) {
                                pRT->CreateSolidColorBrush(D2D1::ColorF(0.14f, 0.08f, 0.06f, 0.85f), &pGlyphBr);
                            }
                            const float gHalf = DpiScaleSF(2.8f, state);
                            const float gStroke = DpiScaleSF(1.35f, state);
                            for (int d = 0; d < 3; ++d) {
                                float cx = dotX0 + d * dotGap;
                                ID2D1SolidColorBrush* pDotBr = nullptr;
                                if (SUCCEEDED(pRT->CreateSolidColorBrush(dotCols[d], &pDotBr)) && pDotBr) {
                                    pRT->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, dotY), dotR, dotR), pDotBr);
                                    pDotBr->Release();
                                }
                                if (pGlyphBr) {
                                    if (d == 0) { // ×
                                        pRT->DrawLine(D2D1::Point2F(cx - gHalf, dotY - gHalf), D2D1::Point2F(cx + gHalf, dotY + gHalf), pGlyphBr, gStroke, pRoundStroke);
                                        pRT->DrawLine(D2D1::Point2F(cx + gHalf, dotY - gHalf), D2D1::Point2F(cx - gHalf, dotY + gHalf), pGlyphBr, gStroke, pRoundStroke);
                                    } else if (d == 1) { // −
                                        pRT->DrawLine(D2D1::Point2F(cx - gHalf, dotY), D2D1::Point2F(cx + gHalf, dotY), pGlyphBr, gStroke, pRoundStroke);
                                    } else { // +
                                        pRT->DrawLine(D2D1::Point2F(cx - gHalf, dotY), D2D1::Point2F(cx + gHalf, dotY), pGlyphBr, gStroke, pRoundStroke);
                                        pRT->DrawLine(D2D1::Point2F(cx, dotY - gHalf), D2D1::Point2F(cx, dotY + gHalf), pGlyphBr, gStroke, pRoundStroke);
                                    }
                                }
                            }
                            if (pGlyphBr) pGlyphBr->Release();
                            if (pFmtBtn && pBrPrimary) {
                                const wchar_t* runTitle = (state->i18n.runBtn && state->i18n.runBtn[0]) ? state->i18n.runBtn : L"Run";
                                pFmtBtn->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                                DrawCenteredText(pRT, runTitle, static_cast<UINT32>(wcslen(runTitle)), pFmtBtn,
                                    D2D1::RectF(0.0f, 0.0f, (float)w, (float)macTitleH), pBrPrimary);
                                pFmtBtn->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                            }
                        }
                        // lv: with the GPU renderer the rows already drew their icons (they move with them).
                        DrawRunDialogIcons(pRT, state, lvGpu.dc ? 0 : visRows, cardTop, barTop, barH);
                        {
                            HRESULT lvEndHr = pRT->EndDraw();
                            if (lvGpu.dc) {
                                lvGpu.hr = lvEndHr;
                                // More frames while something is still moving.
                                if (lvgpu::g_motion.running && SUCCEEDED(lvEndHr)) lvGpu.engine->RequestFrame();
                            }
                        }

                        if (pFmtBtn)   pFmtBtn->Release();
                        if (pFmtInput) pFmtInput->Release();
                        if (pFmtTime)  pFmtTime->Release();
                        if (pFmtRow)   pFmtRow->Release();
                        if (pRoundStroke) pRoundStroke->Release();
                        if (pBrHint)      pBrHint->Release();
                        if (pBrTime)      pBrTime->Release();
                        if (pBrSecondary) pBrSecondary->Release();
                        if (pBrPrimary)   pBrPrimary->Release();
                    }

                    return true;
                }
            }
            return false;
}

bool PresentDialogWindow(HWND hWnd, RunDialogState* state, bool redrawContents, int overrideX, int overrideY) {
    if (!state || state->detached || !hWnd || !IsWindow(hWnd) || IsIconic(hWnd) || state->isPresenting) return false;

    int w = GetDlgWidth(state);
    int h = state->totalHeight;
    if (w <= 0 || h <= 0) return false;

    state->isPresenting = true;
    struct PresentScopeReset {
        bool* flag;
        ~PresentScopeReset() { *flag = false; }
    } scopeReset{ &state->isPresenting };

    if (overrideX != -999999 && overrideY != -999999) {
        state->renderX = overrideX;
        state->renderY = overrideY;
    }

    // lv: the GPU renderer shows the dialog in its own window above it; the
    // dialog's layered window only keeps the click shape (invisible).
    if (state->useLayeredPresentation && LvGpuFor(hWnd)) {
        if (redrawContents || !lvgpu::g_mask.filled || lvgpu::g_maskShape.w != w ||
            lvgpu::g_maskShape.h != h) {
            if (!RenderDialogToCachedBitmap(hWnd, state, w, h)) return false;
        }
        if (state->detached) return false;
        if (lvgpu::Engine* gpu = LvGpuFor(hWnd)) {
            gpu->Place(state->renderX, state->renderY, w, h);
            if (lvgpu::g_maskShape.w == w && lvgpu::g_maskShape.h == h &&
                lvgpu::g_mask.Prepare(lvgpu::g_maskShape)) {
                LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
                if ((exStyle & WS_EX_LAYERED) == 0) {
                    SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
                }
                POINT ptDst = { state->renderX, state->renderY };
                SIZE szWnd = { w, h };
                POINT ptSrc = { 0, 0 };
                BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
                return UpdateLayeredWindow(hWnd, nullptr, &ptDst, &szWnd, lvgpu::g_mask.dc, &ptSrc, 0,
                                           &bf, ULW_ALPHA) != FALSE;
            }
        }
        // Otherwise the CPU renderer below takes over.
        redrawContents = true;
    }

    bool needRender = redrawContents || !state->hCachedMemDC || !state->hCachedBmp ||
                      !state->cachedDibPixels || state->cachedDibW != w || state->cachedDibH != h;
    if (needRender) {
        if (!RenderDialogToCachedBitmap(hWnd, state, w, h)) {
            return false;
        }
    }
    if (state->detached) return false;

    if (state->useLayeredPresentation) {
        LONG_PTR exStyle = GetWindowLongPtrW(hWnd, GWL_EXSTYLE);
        if ((exStyle & WS_EX_LAYERED) == 0) {
            SetWindowLongPtrW(hWnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        }

        BYTE alphaByte = (BYTE)std::clamp((int)std::round(state->animAlpha * 255.0f), 0, 255);
        POINT ptDst = { state->renderX, state->renderY };
        SIZE szWnd = { w, h };
        POINT ptSrc = { 0, 0 };
        BLENDFUNCTION bf = { AC_SRC_OVER, 0, alphaByte, AC_SRC_ALPHA };
        // Blitting premultiplied pixels directly would flash a black rectangle.
        return UpdateLayeredWindow(hWnd, nullptr, &ptDst, &szWnd, state->hCachedMemDC, &ptSrc, 0, &bf, ULW_ALPHA) != FALSE;
    }

    // Defensive fallback if layered presentation is disabled
    HDC hdc = GetDC(hWnd);
    if (hdc) {
        const BOOL presented = BitBlt(hdc, 0, 0, w, h, state->hCachedMemDC, 0, 0, SRCCOPY);
        ReleaseDC(hWnd, hdc);
        return presented != FALSE;
    }
    return false;
}

void UpdateAdminIndicatorTooltip(RunDialogState* state) {
    const bool active = state->settings.inlineAdminIndicator && ShouldShowRunElevation(state);
    if (active) {
        const auto rect = GetActionButtonsLayout(state).rcModifierIndicator;
        const auto text = GetRunDisplaySettingStrings(state->settings.language).adminTitle;
        TOOLINFOW tool{};
        tool.cbSize = sizeof(tool);
        tool.uFlags = TTF_SUBCLASS;
        tool.hwnd = state->hDlg;
        tool.uId = 1;
        tool.rect = rect;
        tool.lpszText = const_cast<wchar_t*>(text);
        if (!state->hAdminTooltip) {
            INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
            InitCommonControlsEx(&controls);
            state->hAdminTooltip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_NOACTIVATE, TOOLTIPS_CLASSW,
                nullptr, WS_POPUP | TTS_NOPREFIX, 0, 0, 0, 0, state->hDlg, nullptr, GetModuleHandleW(nullptr), nullptr);
            if (!state->hAdminTooltip) return;
            SendMessageW(state->hAdminTooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
        } else if (!EqualRect(&state->adminTooltipRect, &rect) || state->adminTooltipText != text) {
            SendMessageW(state->hAdminTooltip, TTM_SETTOOLINFOW, 0, reinterpret_cast<LPARAM>(&tool));
        }
        state->adminTooltipRect = rect;
        state->adminTooltipText = text;
    }
    if (state->hAdminTooltip && active != state->adminTooltipActive) {
        SendMessageW(state->hAdminTooltip, TTM_ACTIVATE, active, 0);
        state->adminTooltipActive = active;
    }
}

void RefreshDialogVisual(HWND hWnd, RunDialogState* state, bool redrawContents) {
    if (!hWnd || !IsWindow(hWnd) || IsIconic(hWnd)) return;
    if (state && state->useLayeredPresentation) {
        PresentDialogWindow(hWnd, state, redrawContents);
        UpdateAdminIndicatorTooltip(state);
    } else {
        InvalidateRect(hWnd, nullptr, FALSE);
    }
}

LRESULT CALLBACK RunDlgSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                    UINT_PTR, DWORD_PTR dwRefData) {
    auto* state = reinterpret_cast<RunDialogState*>(dwRefData);
    RunDialogCallback callback(state);
    if (!state || state->detached) return DefSubclassProc(hWnd, uMsg, wParam, lParam);

    // lv: one more frame of the content's motion (or, with wParam 1, the GPU
    // renderer stopped and the CPU one redraws).
    static const UINT lvFrameMsg = RegisterWindowMessageW(L"ModernRunLv.Frame");
    if (uMsg == lvFrameMsg) {
        if (wParam == 1) LvGpuDetach(hWnd);
        if (IsWindowVisible(hWnd) && !IsIconic(hWnd)) RefreshDialogVisual(hWnd, state);
        return 0;
    }

    if (g_msgTaskbarButtonCreated && uMsg == g_msgTaskbarButtonCreated &&
        state && state->settings.taskbarIconMode == TaskbarIconMode::Hidden) {
        SetRunTaskbarButtonVisible(state, false);
    }

    if (uMsg == g_msgUninit && g_msgUninit != 0) {
        if (state->callbackDepth > 1) {
            state->pendingUninit = true;
            CloseActiveGearMenu();
            HWND hPopup = GetWindow(hWnd, GW_ENABLEDPOPUP);
            if (hPopup && hPopup != hWnd && IsWindow(hPopup)) {
                PostMessageW(hPopup, WM_COMMAND, MAKEWPARAM(IDCANCEL, BN_CLICKED), 0);
                PostMessageW(hPopup, WM_CLOSE, 0, 0);
            }
            return 0;
        }
        PerformDialogUninit(hWnd, state);
        return 1;
    }

    if (uMsg == g_msgToggle && g_msgToggle != 0) {
        if (!state) return 0;
        switch (wParam) {
            case kActionMinimize:
                MinimizeRunDialog(state);
                break;
            case kActionRestore:
                RestoreRunDialog(state);
                break;
            case kActionToggleWinR:
                if (IsIconic(hWnd) || !g_dlgIsForeground.load() || GetForegroundWindow() != hWnd) {
                    RestoreRunDialog(state);
                } else {
                    CloseRunDialog(hWnd);
                }
                break;
            case kActionReloadSettings:
                ApplyReloadedSettingsToDialog(state);
                break;
            case kActionDeferredInputUpdate: {
                state->inputUpdateQueued = false;
                if (!state->hModernEdit || !IsWindow(state->hModernEdit)) break;
                state->caretVisible = true;
                std::wstring curText = GetEffectiveInputText(state->hModernEdit);
                if (!state->suppressSuggestionUpdate) {
                    state->scrollOffset = 0;
                    UpdateAppSuggestionsForQuery(state, curText);
                    if (!CanContinueRunDialog(state)) break;
                    RefreshRunDialogMetrics(state);
                } else {
                    RefreshDialogVisual(hWnd, state);
                }
                if (GetForegroundWindow() == hWnd && !state->isBrowsingFile && GetFocus() != state->hModernEdit) {
                    SetFocus(state->hModernEdit);
                }
                break;
            }
        }
        return 0;
    }

    switch (uMsg) {
        case WM_NCCALCSIZE:
            return 0;

        case WM_NCACTIVATE:
            return TRUE;

        case WM_NCPAINT:
        case 0x00AE: // WM_NCUAHDRAWCAPTION (blocks uxtheme Aero Basic caption bar painting)
        case 0x00AF: // WM_NCUAHDRAWFRAME   (blocks uxtheme non-client frame painting)
            return 0;

        case WM_GETICON: {
            if (state) {
                if (wParam == ICON_BIG && state->hTaskbarIconBig) {
                    return reinterpret_cast<LRESULT>(state->hTaskbarIconBig);
                }
                if ((wParam == ICON_SMALL || wParam == ICON_SMALL2) && state->hTaskbarIconSmall) {
                    return reinterpret_cast<LRESULT>(state->hTaskbarIconSmall);
                }
            }
            break;
        }

        case WM_SETICON: {
            if (state && !g_internalIconChange) {
                if (wParam == ICON_BIG && state->hTaskbarIconBig) {
                    lParam = reinterpret_cast<LPARAM>(state->hTaskbarIconBig);
                } else if ((wParam == ICON_SMALL || wParam == ICON_SMALL2) && state->hTaskbarIconSmall) {
                    lParam = reinterpret_cast<LPARAM>(state->hTaskbarIconSmall);
                }
            }
            break;
        }

        case WM_STYLECHANGING: {
            if (wParam == static_cast<WPARAM>(GWL_STYLE) && lParam && !g_internalIconChange) {
                auto* ss = reinterpret_cast<STYLESTRUCT*>(lParam);
                ss->styleNew &= ~(WS_CAPTION | WS_THICKFRAME | WS_MAXIMIZEBOX | WS_CLIPCHILDREN | WS_DLGFRAME | WS_BORDER);
                ss->styleNew |= (WS_SYSMENU | WS_MINIMIZEBOX);
            }
            if (wParam == static_cast<WPARAM>(GWL_EXSTYLE) && lParam && state && state->useLayeredPresentation &&
                !state->pendingUninit && !g_unloading.load()) {
                auto* ss = reinterpret_cast<STYLESTRUCT*>(lParam);
                ss->styleNew |= (WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_APPWINDOW);
            }
            break;
        }

        case WM_SETTINGCHANGE:
        case WM_SYSCOLORCHANGE:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
        case WM_THEMECHANGED: {
            if (state) {
                ApplyWindowAppearance(hWnd, state);
                RefreshDialogVisual(hWnd, state);
            }
            break;
        }

        case WM_DPICHANGED: {
            if (state) {
                state->dpi = HIWORD(wParam);
                UpdateDialogEditFont(state);
                RefreshDialogRunIcons(state);
                RecomputeDialogMetrics(state);
                const RECT* prcSuggested = reinterpret_cast<const RECT*>(lParam);
                int dlgW = GetDlgWidth(state);
                int newX = prcSuggested ? prcSuggested->left : state->normalX;
                int newY = prcSuggested ? prcSuggested->top  : state->normalY;
                ClampDialogToMonitorWorkArea(hWnd, &newX, &newY, dlgW, state->totalHeight, state->dpi);
                state->normalX = newX;
                state->normalY = newY;
                state->renderX = newX;
                state->renderY = newY;
                state->lastCommittedW = dlgW;
                state->hasCommittedPos = true;
                state->isInternalMove = true;
                SetWindowPos(hWnd, HWND_TOPMOST, newX, newY, dlgW, state->totalHeight,
                             SWP_NOACTIVATE | SWP_FRAMECHANGED);
                state->isInternalMove = false;
                RefreshDialogVisual(hWnd, state);
            }
            return 0;
        }

        case WM_SYSCOMMAND: {
            UINT cmd = (wParam & 0xFFF0);
            if (cmd == SC_MINIMIZE) {
                MinimizeRunDialog(state);
                return 0;
            }
            if (cmd == SC_RESTORE) {
                RestoreRunDialog(state);
                return 0;
            }
            break;
        }

        case WM_WINDOWPOSCHANGING: {
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && state && !IsIconic(hWnd)) {
                if (!(wp->flags & SWP_NOSIZE) && wp->x > -10000 && wp->y > -10000) {
                    wp->cx = GetDlgWidth(state);
                    wp->cy = state->totalHeight;
                }
                if (state->hasCommittedPos && !state->windowDragging && !state->isInternalMove && !state->isPresenting &&
                    !(wp->flags & SWP_NOMOVE) && wp->x > -10000 && wp->y > -10000) {
                    wp->x = state->renderX;
                    wp->y = state->renderY;
                }
            }
            break;
        }

        case WM_EXITSIZEMOVE: {
            if (state && !IsIconic(hWnd) && state->effectiveSurface == SurfaceTheme::Glass &&
                state->settings.colorMode == ColorMode::Auto) {
                bool newSample = SampleBackdropLuminanceFromSnap(
                    state->normalX, state->normalY, GetDlgWidth(state), state->totalHeight, state->backdropLightSample);
                if (newSample != state->backdropLightSample) {
                    state->backdropLightSample = newSample;
                    ApplyWindowAppearance(hWnd, state);
                    RefreshDialogVisual(hWnd, state);
                }
            }
            break;
        }

        case WM_WINDOWPOSCHANGED: {
            auto* wp = reinterpret_cast<WINDOWPOS*>(lParam);
            if (wp && (wp->flags & SWP_HIDEWINDOW)) LvGpuShow(hWnd, false);
            if (wp && (wp->flags & SWP_SHOWWINDOW)) LvGpuShow(hWnd, true);
            if (wp && state && !state->isPresenting && !state->isInternalMove && !IsIconic(hWnd) && !(wp->flags & SWP_NOMOVE)) {
                if (wp->x > -10000 && wp->y > -10000 && !state->openAnimActive && !state->closingAnimActive) {
                    if (state->windowDragging) {
                        state->normalX = wp->x;
                        state->normalY = wp->y;
                        state->renderX = wp->x;
                        state->renderY = wp->y;
                        if (state->effectiveSurface == SurfaceTheme::Glass) {
                            RefreshDialogVisual(hWnd, state);
                        }
                    } else if (state->hasCommittedPos &&
                               (wp->x != state->renderX || wp->y != state->renderY)) {
                        // Reject unsolicited external/shell repositioning and restore our committed anchor
                        PresentDialogWindow(hWnd, state, false, state->renderX, state->renderY);
                    }
                }
            }
            break;
        }

        case WM_KEYDOWN:
        case WM_CHAR:
        case WM_IME_STARTCOMPOSITION: {
            if (state && state->hModernEdit && IsWindow(state->hModernEdit) && GetFocus() != state->hModernEdit) {
                SetFocus(state->hModernEdit);
                return SendMessageW(state->hModernEdit, uMsg, wParam, lParam);
            }
            break;
        }

        case WM_SHOWWINDOW:
            if (wParam == TRUE && state) {
                ApplyWindowTaskbarIconIdentity(hWnd);
                NotifyTaskbarRedrawWindowIcon(hWnd);
                SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                ForceFocusModernEdit(hWnd, state);
                LvGpuShow(hWnd, true);
            } else if (wParam == FALSE) {
                LvGpuShow(hWnd, false);
                CloseActiveGearMenu();
                if (!IsIconic(hWnd)) {
                    HWND expected = hWnd;
                    g_hActiveRunDlg.compare_exchange_strong(expected, nullptr);
                }
            }
            break;

        case WM_CLOSE:
            CloseRunDialog(hWnd);
            return 0;

        case WM_TIMER: {
            if (wParam == kTimerCaret && state) {
                if (!IsIconic(hWnd)) {
                    state->caretVisible = !state->caretVisible;
                    RefreshDialogVisual(hWnd, state);
                }
                return 0;
            }
            if (wParam == kTimerLuminance && state) {
                if (!IsIconic(hWnd) && state->effectiveSurface == SurfaceTheme::Glass) {
                    CheckAndUpdateBackdropInRealtime(hWnd, state, false);
                }
                return 0;
            }
            if (wParam == kTimerBgMedia && state) {
                StepCustomBackgroundAnimation(state);
                return 0;
            }
            if (wParam == kTimerOpenAnim && state) {
                if (IsIconic(hWnd)) {
                    KillTimer(hWnd, kTimerOpenAnim);
                    state->openAnimActive = false;
                    state->animAlpha = 1.0f;
                    return 0;
                }
                float t = std::clamp((float)(GetTickCount64() - state->openAnimStartTick) / 155.0f, 0.0f, 1.0f);
                float ease = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
                state->animAlpha = 0.08f + 0.92f * ease;
                int slideOff = (int)std::round((1.0f - ease) * DpiScaleS(10, state) * (state->anchoredTop ? -1.0f : 1.0f));
                int targetY = state->normalY + slideOff;
                if (t >= 1.0f) {
                    KillTimer(hWnd, kTimerOpenAnim);
                    state->openAnimActive = false;
                    state->animAlpha = 1.0f;
                    targetY = state->normalY;
                }
                PresentDialogWindow(hWnd, state, false, state->normalX, targetY);
                if (state->hModernEdit && GetFocus() != state->hModernEdit && !state->isBrowsingFile) {
                    SetFocus(state->hModernEdit);
                }
                return 0;
            }
            break;
        }

        case WM_MOUSEWHEEL: {
            if (state && HasVerticalScrollbar(state)) {
                short zDelta = GET_WHEEL_DELTA_WPARAM(wParam);
                int step = (zDelta > 0) ? -1 : 1;
                if (std::abs(zDelta) >= WHEEL_DELTA * 2) {
                    step *= 2;
                }
                int oldOffset = state->scrollOffset;
                state->scrollOffset += step;
                ClampScrollOffset(state);
                if (state->scrollOffset != oldOffset) {
                    if (state->hasMousePt) {
                        state->hoveredRow = HitTestHistoryRow(state, state->mousePt);
                    }
                    RefreshDialogVisual(hWnd, state);
                }
            }
            return 0;
        }

        case WM_COMMAND: {
            if (LOWORD(wParam) == kModernEditId) {
                if (state && (HIWORD(wParam) == EN_CHANGE || HIWORD(wParam) == EN_UPDATE)) {
                    ScheduleDeferredInputUpdate(state);
                } else if (state && HIWORD(wParam) == EN_KILLFOCUS) {
                    if (GetForegroundWindow() == hWnd && !state->isBrowsingFile &&
                        g_hActiveGearMenu.load() == nullptr) {
                        PostMessageW(hWnd, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(state->hModernEdit), TRUE);
                    }
                }
                return 0;
            }
            if (LOWORD(wParam) == IDOK) {
                if (std::exchange(state->forwardNativeOk, false)) break;
                TriggerRunCommand(state);
                return 0;
            }
            break;
        }

        case WM_ACTIVATEAPP: {
            if (wParam == FALSE) {
                CloseActiveGearMenu();
            }
            break;
        }

        case WM_ACTIVATE: {
            if (LOWORD(wParam) == WA_INACTIVE) {
                POINT pt = {};
                GetCursorPos(&pt);
                if (g_dlgIsForeground.load() && IsPointOnTaskbar(pt)) {
                    g_deactivatedByTaskbarTick.store(GetTickCount64());
                } else {
                    g_deactivatedByTaskbarTick.store(0);
                }
                g_dlgIsForeground.store(false);
                CloseActiveGearMenu();
                UpdateRunLaunchPreview(state, RunEnterAction::Normal);
                if (state && state->settings.closeOnClickOutside &&
                    IsWindowVisible(hWnd) && !IsIconic(hWnd) && !state->launching &&
                    (!state->isBrowsingFile || g_hActiveGearMenu.load() != nullptr)) {
                    if (GetTickCount64() - g_openTick.load() > 300) {
                        CloseRunDialog(hWnd);
                        return 0;
                    }
                }
            } else {
                g_dlgIsForeground.store(true);
                g_deactivatedByTaskbarTick.store(0);
                if (!IsIconic(hWnd) && IsWindowVisible(hWnd) && state) {
                    UpdateRunLaunchPreview(state, GetCurrentEnterAction(state));
                    if (!state->isBrowsingFile && g_hActiveGearMenu.load() == nullptr) {
                        SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                    }
                    if (state->hModernEdit && !state->isBrowsingFile) {
                        SetFocus(state->hModernEdit);
                    }
                }
            }
            if (LOWORD(wParam) == WA_INACTIVE && state) {
                state->windowDragging = false;
            }
            if (state && state->effectiveSurface == SurfaceTheme::Glass && IsWindowVisible(hWnd) && !IsIconic(hWnd)) {
                CheckAndUpdateBackdropInRealtime(hWnd, state, false);
            }
            if (IsWindowVisible(hWnd) && !IsIconic(hWnd)) {
                RefreshDialogVisual(hWnd, state);
            }
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_CAPTURECHANGED: {
            if (state && (HWND)lParam != hWnd) {
                if (state->windowDragging) {
                    state->windowDragging = false;
                    SaveDialogAnchorPosition(state);
                    if (state->effectiveSurface == SurfaceTheme::Glass && state->settings.colorMode == ColorMode::Auto) {
                        bool newSample = SampleBackdropLuminanceFromSnap(
                            state->normalX, state->normalY, GetDlgWidth(state), state->totalHeight, state->backdropLightSample);
                        if (newSample != state->backdropLightSample) {
                            state->backdropLightSample = newSample;
                            ApplyWindowAppearance(hWnd, state);
                            RefreshDialogVisual(hWnd, state);
                        }
                    }
                }
                state->scrollbarDragging = false;
            }
            break;
        }

        case WM_MOUSEMOVE: {
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            if (int macTitleH = GetMacOsTitleBarHeight(state); macTitleH > 0) {
                bool inTraffic = (pt.y >= 0 && pt.y < macTitleH && pt.x >= DpiScaleS(8, state) && pt.x <= DpiScaleS(72, state));
                if (inTraffic != state->macTrafficHovered) {
                    state->macTrafficHovered = inTraffic;
                    RefreshDialogVisual(hWnd, state);
                }
            }

            if (state->windowDragging) {
                if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) == 0) {
                    state->windowDragging = false;
                    SaveDialogAnchorPosition(state);
                    ReleaseCapture();
                    return 0;
                }
                POINT ptScreen = {};
                GetCursorPos(&ptScreen);
                int newX = state->windowDragStartX + (ptScreen.x - state->windowDragStartCursor.x);
                int newY = state->windowDragStartY + (ptScreen.y - state->windowDragStartCursor.y);
                if (newX != state->normalX || newY != state->normalY) {
                    state->userMoved = true;
                    state->normalX = newX;
                    state->normalY = newY;
                    PresentDialogWindow(hWnd, state, state->effectiveSurface != SurfaceTheme::Solid, newX, newY);
                }
                return 0;
            }

            if (state->scrollbarDragging && HasVerticalScrollbar(state)) {
                RECT rcTrack = GetScrollbarTrackRect(state);
                RECT rcThumb = GetScrollbarThumbRect(state);
                int thumbH = rcThumb.bottom - rcThumb.top;
                int availSlide = (std::max)(1, static_cast<int>((rcTrack.bottom - rcTrack.top) - thumbH));
                int totalRows = (int)GetActiveRowItems(state).size();
                int visRows = GetVisibleRowCount(state);
                int maxScroll = (std::max)(1, totalRows - visRows);
                int deltaY = pt.y - state->scrollbarDragStartY;
                int newOffset = state->scrollbarDragStartOffset + MulDiv(deltaY, maxScroll, availSlide);
                state->scrollOffset = std::clamp(newOffset, 0, maxScroll);
                RefreshDialogVisual(hWnd, state);
                return 0;
            }

            int newHoverRow = HitTestHistoryRow(state, pt);
            ActionButtonsLayout layout = GetActionButtonsLayout(state);
            RECT rcTrack = GetScrollbarTrackRect(state);
            bool newSbHover     = HasVerticalScrollbar(state) && PtInRect(&rcTrack, pt);
            bool newBrowseHover = PtInRect(&layout.rcBrowse, pt);
            bool newBtnHover    = PtInRect(&layout.rcRun, pt);
            bool newCloseHover  = PtInRect(&layout.rcClose, pt);
            bool newGearHover   = PtInRect(&layout.rcGear, pt);

            // lv: the light follows the mouse (GPU renderer).
            if (lvgpu::Engine* gpu = LvGpuFor(hWnd)) {
                if (!state->hasMousePt) {
                    TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hWnd, 0 };
                    TrackMouseEvent(&tme);
                }
                gpu->RequestFrame();
            }
            state->mousePt = pt;
            state->hasMousePt = true;

            if (newHoverRow != state->hoveredRow ||
                newSbHover != state->scrollbarHovered ||
                newBrowseHover != state->browseHovered ||
                newBtnHover != state->btnHovered ||
                newCloseHover != state->closeHovered ||
                newGearHover != state->gearHovered) {
                state->hoveredRow       = newHoverRow;
                state->scrollbarHovered = newSbHover;
                state->browseHovered    = newBrowseHover;
                state->btnHovered       = newBtnHover;
                state->closeHovered     = newCloseHover;
                state->gearHovered      = newGearHover;

                TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hWnd, 0 };
                TrackMouseEvent(&tme);
                RefreshDialogVisual(hWnd, state);
            }
            return 0;
        }

        case WM_MOUSELEAVE: {
            if (state->hoveredRow != -1 || state->pressedRow != -1 || state->hasMousePt ||
                state->scrollbarHovered ||
                state->browseHovered || state->browsePressed ||
                state->btnHovered || state->btnPressed ||
                state->closeHovered || state->closePressed ||
                state->gearHovered || state->gearPressed) {
                state->hoveredRow       = -1;
                state->pressedRow       = -1;
                state->hasMousePt       = false;
                state->scrollbarHovered = false;
                state->browseHovered    = false;
                state->browsePressed    = false;
                state->btnHovered       = false;
                state->btnPressed       = false;
                state->closeHovered     = false;
                state->closePressed     = false;
                state->gearHovered      = false;
                state->gearPressed      = false;
                RefreshDialogVisual(hWnd, state);
            }
            return 0;
        }

        case WM_LBUTTONDOWN: {
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            if (int macTitleH = GetMacOsTitleBarHeight(state); macTitleH > 0 && pt.y >= 0 && pt.y < macTitleH) {
                int dotX0 = DpiScaleS(18, state);
                int dotGap = DpiScaleS(18, state);
                int hitR = DpiScaleS(8, state);
                if (abs(pt.x - dotX0) <= hitR) {
                    CloseRunDialog(hWnd);
                    return 0;
                }
                if (abs(pt.x - (dotX0 + dotGap)) <= hitR) {
                    ShowWindow(hWnd, SW_MINIMIZE);
                    return 0;
                }
                if (abs(pt.x - (dotX0 + 2 * dotGap)) <= hitR) {
                    OpenModernSettingsApp(state);
                    return 0;
                }
                ReleaseCapture();
                SendMessageW(hWnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
                return 0;
            }
            ActionButtonsLayout layout = GetActionButtonsLayout(state);

            if (HasVerticalScrollbar(state)) {
                RECT rcTrack = GetScrollbarTrackRect(state);
                RECT rcThumb = GetScrollbarThumbRect(state);
                RECT rcHitTrack = { rcTrack.left - DpiScaleS(4, state), rcTrack.top, rcTrack.right + DpiScaleS(2, state), rcTrack.bottom };
                if (PtInRect(&rcHitTrack, pt)) {
                    if (PtInRect(&rcThumb, pt)) {
                        state->scrollbarDragging = true;
                        state->scrollbarDragStartY = pt.y;
                        state->scrollbarDragStartOffset = state->scrollOffset;
                        SetCapture(hWnd);
                    } else {
                        int visRows = GetVisibleRowCount(state);
                        if (pt.y < rcThumb.top) {
                            state->scrollOffset -= (std::max)(1, visRows - 1);
                        } else {
                            state->scrollOffset += (std::max)(1, visRows - 1);
                        }
                        ClampScrollOffset(state);
                    }
                    RefreshDialogVisual(hWnd, state);
                    return 0;
                }
            }

            if (PtInRect(&layout.rcBrowse, pt)) {
                state->browsePressed = true;
                SetCapture(hWnd);
                RefreshDialogVisual(hWnd, state);
                return 0;
            }
            if (PtInRect(&layout.rcRun, pt)) {
                state->btnPressed = true;
                SetCapture(hWnd);
                RefreshDialogVisual(hWnd, state);
                return 0;
            }
            if (PtInRect(&layout.rcClose, pt)) {
                state->closePressed = true;
                SetCapture(hWnd);
                RefreshDialogVisual(hWnd, state);
                return 0;
            }
            if (PtInRect(&layout.rcGear, pt)) {
                state->gearPressed = true;
                SetCapture(hWnd);
                RefreshDialogVisual(hWnd, state);
                return 0;
            }
            if (PtInRect(&layout.rcEdit, pt) && state->hModernEdit) {
                SetFocus(state->hModernEdit);
                int len = GetWindowTextLengthW(state->hModernEdit);
                SendMessageW(state->hModernEdit, EM_SETSEL, len, len);
                state->caretVisible = true;
                RefreshDialogVisual(hWnd, state);
                return 0;
            }

            int row = HitTestHistoryRow(state, pt);
            if (row != -1) {
                state->pressedRow = row;
                SetCapture(hWnd);
                RefreshDialogVisual(hWnd, state);
                return 0;
            }

            // Double-click on the left Run icon resets the dialog back to its default centered position
            if (pt.x < layout.rcEdit.left && pt.y >= layout.rcEdit.top - DpiScaleS(12, state) &&
                pt.y <= layout.rcEdit.bottom + DpiScaleS(12, state)) {
                ULONGLONG nowTick = GetTickCount64();
                if (state->lastRunIconClickTick != 0 &&
                    (nowTick - state->lastRunIconClickTick) <= GetDoubleClickTime()) {
                    state->lastRunIconClickTick = 0;
                    ResetDialogToDefaultPosition(hWnd, state);
                    return 0;
                }
                state->lastRunIconClickTick = nowTick;
            } else {
                state->lastRunIconClickTick = 0;
            }

            state->windowDragging = true;
            GetCursorPos(&state->windowDragStartCursor);
            state->windowDragStartX = state->normalX;
            state->windowDragStartY = state->normalY;
            SetCapture(hWnd);
            return 0;
        }

        case WM_LBUTTONUP: {
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            ActionButtonsLayout layout = GetActionButtonsLayout(state);

            if (state->windowDragging) {
                state->windowDragging = false;
                ReleaseCapture();
                SaveDialogAnchorPosition(state);
                if (state->effectiveSurface == SurfaceTheme::Glass && state->settings.colorMode == ColorMode::Auto) {
                    bool newSample = SampleBackdropLuminanceFromSnap(
                        state->normalX, state->normalY, GetDlgWidth(state), state->totalHeight, state->backdropLightSample);
                    if (newSample != state->backdropLightSample) {
                        state->backdropLightSample = newSample;
                        ApplyWindowAppearance(hWnd, state);
                        RefreshDialogVisual(hWnd, state);
                    }
                }
                return 0;
            }

            if (state->scrollbarDragging) {
                state->scrollbarDragging = false;
                ReleaseCapture();
                RefreshDialogVisual(hWnd, state);
                return 0;
            }
            if (state->pressedRow != -1) {
                int targetRow = state->pressedRow;
                state->pressedRow = -1;
                ReleaseCapture();
                RefreshDialogVisual(hWnd, state);
                int releasedRow = HitTestHistoryRow(state, pt);
                const auto& activeRows = GetActiveRowItems(state);
                if (releasedRow == targetRow && targetRow >= 0 && targetRow < (int)activeRows.size()) {
                    HistoryItem chosen = activeRows[targetRow];
                    ExecuteHistoryOrSuggestionItem(state, chosen);
                }
                return 0;
            }
            if (state->browsePressed) {
                state->browsePressed = false;
                ReleaseCapture();
                RefreshDialogVisual(hWnd, state);
                if (PtInRect(&layout.rcBrowse, pt)) {
                    OpenBrowseExecutableDialog(state);
                }
                return 0;
            }
            if (state->btnPressed) {
                state->btnPressed = false;
                ReleaseCapture();
                RefreshDialogVisual(hWnd, state);
                if (PtInRect(&layout.rcRun, pt)) TriggerRunCommand(state);
                return 0;
            }
            if (state->closePressed) {
                state->closePressed = false;
                ReleaseCapture();
                RefreshDialogVisual(hWnd, state);
                if (PtInRect(&layout.rcClose, pt)) CloseRunDialog(hWnd);
                return 0;
            }
            if (state->gearPressed) {
                state->gearPressed = false;
                ReleaseCapture();
                RefreshDialogVisual(hWnd, state);
                if (PtInRect(&layout.rcGear, pt)) {
                    OpenModernSettingsApp(state);
                }
                return 0;
            }
            break;
        }

        case WM_RBUTTONDOWN: {
            if (!state) return 0;
            const auto& activeList = state->showingSuggestions ? state->suggestions : state->history;
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            int row = HitTestHistoryRow(state, pt);
            if (row >= 0 && row < (int)activeList.size()) {
                state->selectedRow = row;
                RefreshDialogVisual(hWnd, state);
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            if (!state) return 0;
            const auto& activeList = state->showingSuggestions ? state->suggestions : state->history;
            POINT pt = { (short)LOWORD(lParam), (short)HIWORD(lParam) };
            int row = HitTestHistoryRow(state, pt);
            std::vector<FluentMenuItem> ctxItems;
            std::wstring targetCmd;
            std::wstring resolvedFilePath;
            bool resolvedIsDir = false;
            bool hasFileLoc = false;
            if (row >= 0 && row < (int)activeList.size() &&
                !activeList[row].isMathResult && activeList[row].webSearchKind == 0) {
                const HistoryItem& hitItem = activeList[row];
                int oldH = state->totalHeight;
                state->selectedRow = row;
                RecomputeDialogMetrics(state);
                if (state->totalHeight != oldH) {
                    ResizeDialogPreservingBottomAnchor(state, oldH);
                }
                RefreshDialogVisual(hWnd, state);
                targetCmd = hitItem.cmd;
                bool currentlyPinned   = hitItem.isPinned || IsCommandPinned(targetCmd);
                bool canDeleteFromHistory = (!state->showingSuggestions || !hitItem.isSuggestion || !hitItem.timeStr.empty());
                hasFileLoc = TryResolveCommandFilePath(targetCmd, &resolvedFilePath, &resolvedIsDir);
                const auto& strings = GetRunSupplementalStrings(state->settings.language);

                {
                    FluentMenuItem pinItem;
                    pinItem.id    = 797;
                    pinItem.label = currentlyPinned ? strings.unpinFromTopMenu : strings.pinToTopMenu;
                    pinItem.icon  = FluentMenuIcon::Pin;
                    ctxItems.push_back(std::move(pinItem));
                }
                if (hasFileLoc) {
                    FluentMenuItem openLocItem;
                    openLocItem.id    = 798;
                    openLocItem.label = strings.openFileLocationMenu;
                    openLocItem.icon  = FluentMenuIcon::FolderPick;
                    ctxItems.push_back(std::move(openLocItem));
                }
                if (canDeleteFromHistory) {
                    FluentMenuItem delItem;
                    delItem.id    = 799;
                    delItem.label = strings.deleteHistoryItem;
                    delItem.icon  = FluentMenuIcon::ClearTrash;
                    ctxItems.push_back(std::move(delItem));
                }
            }

            if (std::any_of(state->settings.hiddenActions.begin(), state->settings.hiddenActions.end(),
                            [](bool hidden) { return hidden; })) {
                if (!ctxItems.empty()) {
                    FluentMenuItem separator;
                    separator.isSeparator = true;
                    ctxItems.push_back(std::move(separator));
                }
                const auto actions = GetActionButtonStrings(state->settings.language);
                for (size_t i = 0; i < kRunActionCount; ++i) {
                    if (!state->settings.hiddenActions[i]) continue;
                    FluentMenuItem item;
                    item.id = kHiddenActionMenuBase + static_cast<UINT>(i);
                    item.label = actions.labels[i];
                    item.icon = kActionMenuIcons[i];
                    item.shortcut = actions.shortcuts[i];
                    ctxItems.push_back(std::move(item));
                }
            }
            if (ctxItems.empty()) return 0;
            POINT ptScreen = pt;
            if (!GetCursorPos(&ptScreen)) {
                ClientToScreen(hWnd, &ptScreen);
            }
            state->isBrowsingFile = true;
            g_isBrowsingFile.store(true);
            std::optional<UINT> nativeCommand = RunWindowsFluentMenu(hWnd, state->isLightMode, ctxItems, ptScreen);
            UINT cmd = nativeCommand.value_or(0);
            if (!nativeCommand && CanContinueRunDialog(state)) {
                cmd = RunFluentPopupMenu(state, std::move(ctxItems), ptScreen);
            }
            g_isBrowsingFile.store(false);
            state->isBrowsingFile = false;
            if (!CanContinueRunDialog(state) || g_hActiveRunDlg.load() != hWnd) return 0;

            if (cmd >= kHiddenActionMenuBase &&
                cmd < kHiddenActionMenuBase + static_cast<UINT>(kRunActionCount)) {
                switch (static_cast<RunAction>(cmd - kHiddenActionMenuBase)) {
                    case RunAction::Browse: OpenBrowseExecutableDialog(state); break;
                    case RunAction::Run: TriggerRunCommand(state); break;
                    case RunAction::Close: CloseRunDialog(hWnd); break;
                    case RunAction::Settings: OpenModernSettingsApp(state); break;
                    case RunAction::Count: break;
                }
                return 0;
            }

            if (cmd == 797) {
                int oldH = state->totalHeight;
                TogglePinCommand(targetCmd);
                state->hoveredRow = -1;
                state->selectedRow = -1;
                LoadHistoryItems(state);
                if (state->showingSuggestions) {
                    UpdateAppSuggestionsForQuery(state, GetEffectiveInputText(state->hModernEdit));
                }
                RecomputeDialogMetrics(state);
                ResizeDialogPreservingBottomAnchor(state, oldH);
                RefreshDialogVisual(hWnd, state);
            } else if (cmd == 798 && hasFileLoc) {
                OpenFileLocationInExplorer(resolvedFilePath, resolvedIsDir);
            } else if (cmd == 799) {
                int oldH = state->totalHeight;
                RemoveCommandFromHistoryStorage(targetCmd);
                state->hoveredRow = -1;
                state->selectedRow = -1;
                LoadHistoryItems(state);
                if (state->showingSuggestions) {
                    UpdateAppSuggestionsForQuery(state, GetEffectiveInputText(state->hModernEdit));
                }
                RecomputeDialogMetrics(state);
                ResizeDialogPreservingBottomAnchor(state, oldH);
                RefreshDialogVisual(hWnd, state);
            }
            ForceFocusModernEdit(hWnd, state);
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            if (!IsIconic(hWnd) && state) {
                if (state->useLayeredPresentation) {
                    PresentDialogWindow(hWnd, state, true);
                } else {
                    int w = GetDlgWidth(state);
                    int h = state->totalHeight;
                    if (RenderDialogToCachedBitmap(hWnd, state, w, h) && state->hCachedMemDC) {
                        BitBlt(hdc, 0, 0, w, h, state->hCachedMemDC, 0, 0, SRCCOPY);
                    }
                }
            }
            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            LvGpuDetach(hWnd);
            break;

        case WM_NCDESTROY: {
            DetachDialogState(hWnd, state, false);
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

static std::mutex g_gfxInitMutex;

bool EnsureGraphicsAndIconsInitialized() {
    std::lock_guard<std::mutex> lock(g_gfxInitMutex);
    if (!g_pD2DFactory) {
        // lv: multithreaded Direct2D 1.1, so the GPU renderer's thread can share it.
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1),
                                     nullptr, reinterpret_cast<void**>(&g_pD2DFactory))) &&
            FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                                     nullptr, reinterpret_cast<void**>(&g_pD2DFactory)))) {
            return false;
        }
    }
    if (!g_pDWriteFactory) {
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                       reinterpret_cast<IUnknown**>(&g_pDWriteFactory)))) {
            return false;
        }
    }
    if (g_pDWriteFactory && !g_pNaturalRenderParams) {
        IDWriteRenderingParams* pDefParams = nullptr;
        if (SUCCEEDED(g_pDWriteFactory->CreateRenderingParams(&pDefParams)) && pDefParams) {
            g_pDWriteFactory->CreateCustomRenderingParams(
                pDefParams->GetGamma(),
                pDefParams->GetEnhancedContrast(),
                pDefParams->GetClearTypeLevel(),
                pDefParams->GetPixelGeometry(),
                DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC,
                &g_pNaturalRenderParams);
            pDefParams->Release();
        }
    }
    EnsureWindhawkRunIconInstalled(false);
    return true;
}

static bool PrepareRunDialogAttachment(RunDialogState* state) {
    const HWND dialog = state->hDlg;
    static HMODULE richEditModule = LoadLibraryW(L"msftedit.dll");
    const auto createInput = [&](const wchar_t* className) {
        return CreateWindowExW(0, className, L"",
            WS_CHILD | WS_TABSTOP | ES_LEFT | ES_AUTOHSCROLL,
            -32000, -32000, DpiScale(800, state->dpi), DpiScale(28, state->dpi),
            dialog, reinterpret_cast<HMENU>(static_cast<INT_PTR>(kModernEditId)),
            GetModuleHandleW(nullptr), nullptr);
    };

    if (richEditModule) state->hModernEdit = createInput(L"RICHEDIT50W");
    if (state->hModernEdit) {
        SendMessageW(state->hModernEdit, WM_USER + 89 /*EM_SETTEXTMODE*/, 1 | 32, 0);
        SendMessageW(state->hModernEdit, WM_USER + 69 /*EM_SETEVENTMASK*/, 0, 0x00000001 /*ENM_CHANGE*/);
    } else {
        state->hModernEdit = createInput(L"EDIT");
    }
    if (!state->hModernEdit) return false;

    const auto ref = reinterpret_cast<DWORD_PTR>(state);
    if (SetWindowSubclass(state->hModernEdit, ModernEditSubclassProc, 1, ref) &&
        SetPropW(dialog, L"WindhawkModernRunApplied", reinterpret_cast<HANDLE>(1)) &&
        SetPropW(dialog, L"WindhawkModernRunState", reinterpret_cast<HANDLE>(state)) &&
        SetWindowSubclass(dialog, RunDlgSubclassProc, 1, ref)) {
        return true;
    }

    RemovePropW(dialog, L"WindhawkModernRunState");
    RemovePropW(dialog, L"WindhawkModernRunApplied");
    RemoveWindowSubclass(state->hModernEdit, ModernEditSubclassProc, 1);
    DestroyWindow(state->hModernEdit);
    state->hModernEdit = nullptr;
    return false;
}

bool TransformRunDialog(HWND hDlg) {
    RunDialogCallback entry;
    if (g_unloading.load() || g_runCallbacksInFlight.load() != 1 || g_hTrackedRunDlg.load()) return false;
    if (!hDlg || !IsWindow(hDlg) || GetPropW(hDlg, L"WindhawkModernRunApplied")) return false;
    if (!EnsureGraphicsAndIconsInitialized()) return false;

    auto preparedState = std::make_unique<RunDialogState>();
    auto* state = preparedState.get();
    state->hDlg = hDlg;
    state->dpi  = GetDpiForWindow(hDlg);
    if (state->dpi == 0) state->dpi = 96;

    // Reload latest cross-process in-app settings so explorer.exe and Taskmgr.exe stay synchronized
    LoadSettings(false);
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        state->settings = g_settings;
        state->i18n = g_i18n;
    }

    state->hOrigIconSmall = reinterpret_cast<HICON>(SendMessageW(hDlg, WM_GETICON, ICON_SMALL, 0));
    state->hOrigIconBig = reinterpret_cast<HICON>(SendMessageW(hDlg, WM_GETICON, ICON_BIG, 0));
    if (g_unloading.load() || !PrepareRunDialogAttachment(state)) return false;

    state = preparedState.release();
    RunDialogCallback callback(state);
    g_hTrackedRunDlg.store(hDlg);
    if (!CanContinueRunDialog(state)) {
        DetachDialogState(hDlg, state, false);
        return false;
    }

    DisableWindowDwmTransitions(hDlg);
    SetWindowDwmCloak(hDlg, true);

    if (IsWindowVisible(hDlg)) {
        g_internalActivation = true;
        if (ShowWindow_Orig) {
            ShowWindow_Orig(hDlg, SW_HIDE);
        } else {
            ShowWindow(hDlg, SW_HIDE);
        }
        g_internalActivation = false;
    }

    LONG_PTR style = GetWindowLongPtrW(hDlg, GWL_STYLE);
    style &= ~(WS_CAPTION | WS_THICKFRAME | WS_MAXIMIZEBOX | WS_CLIPCHILDREN | WS_DLGFRAME | WS_BORDER);
    style |= (WS_SYSMENU | WS_MINIMIZEBOX);
    SetWindowLongPtrW(hDlg, GWL_STYLE, style);

    // Clear WS_EX_LAYERED first to reset any prior LWA state, then enable true ULW WS_EX_LAYERED + WS_EX_TOPMOST
    LONG_PTR exStyle = GetWindowLongPtrW(hDlg, GWL_EXSTYLE);
    exStyle &= ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE | WS_EX_COMPOSITED | WS_EX_LAYERED);
    exStyle |= (WS_EX_APPWINDOW | WS_EX_TOPMOST);
    SetWindowLongPtrW(hDlg, GWL_EXSTYLE, exStyle);
    SetWindowLongPtrW(hDlg, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);

    for (HWND hChild = GetWindow(hDlg, GW_CHILD); hChild != nullptr; hChild = GetWindow(hChild, GW_HWNDNEXT)) {
        if (hChild == state->hModernEdit) continue;
        wchar_t cls[64] = {};
        GetClassNameW(hChild, cls, ARRAYSIZE(cls));
        int id = GetDlgCtrlID(hChild);

        LONG_PTR cStyle = GetWindowLongPtrW(hChild, GWL_STYLE);
        if (cStyle & WS_TABSTOP) {
            SetWindowLongPtrW(hChild, GWL_STYLE, cStyle & ~WS_TABSTOP);
        }

        if (_wcsicmp(cls, L"Static") == 0) {
            ShowWindow(hChild, SW_HIDE);
            EnableWindow(hChild, FALSE);
        } else if (_wcsicmp(cls, L"Button") == 0) {
            DWORD btnType = (DWORD)(cStyle & BS_TYPEMASK);
            if (id == IDOK) {
                state->hOkBtn = hChild;
            } else if (btnType == BS_AUTOCHECKBOX || btnType == BS_CHECKBOX) {
                state->hAdminCheck = hChild;
                if (SendMessageW(hChild, BM_GETCHECK, 0, 0) == BST_CHECKED) {
                    state->settings.runAsAdmin = true;
                }
            }
            SetWindowPos(hChild, nullptr, -32000, -32000, 1, 1, SWP_NOZORDER | SWP_NOACTIVATE);
            ShowWindow(hChild, SW_HIDE);
            EnableWindow(hChild, FALSE);
        } else if (id == kRunDlgComboId || _wcsicmp(cls, L"ComboBox") == 0 || _wcsicmp(cls, L"ComboBoxEx32") == 0) {
            if (!state->hCombo || id == kRunDlgComboId) {
                state->hCombo = hChild;
                state->hOrigEdit = FindWindowExW(hChild, nullptr, L"Edit", nullptr);
                if (!state->hOrigEdit) {
                    HWND hInnerCombo = FindWindowExW(hChild, nullptr, L"ComboBox", nullptr);
                    if (hInnerCombo) {
                        EnableWindow(hInnerCombo, FALSE);
                        state->hOrigEdit = FindWindowExW(hInnerCombo, nullptr, L"Edit", nullptr);
                    }
                }
            }
            SetWindowPos(hChild, nullptr, -32000, -32000, 1, 1, SWP_NOZORDER | SWP_NOACTIVATE);
            ShowWindow(hChild, SW_HIDE);
            EnableWindow(hChild, FALSE);
            if (state->hOrigEdit) {
                EnableWindow(state->hOrigEdit, FALSE);
            }
        } else {
            ShowWindow(hChild, SW_HIDE);
            EnableWindow(hChild, FALSE);
        }
    }

    if (IsWindowVisible(hDlg)) {
        g_internalActivation = true;
        if (ShowWindow_Orig) {
            ShowWindow_Orig(hDlg, SW_HIDE);
        } else {
            ShowWindow(hDlg, SW_HIDE);
        }
        g_internalActivation = false;
    }

    if (g_msgTaskbarButtonCreated && g_isTaskManagerProcess) {
        ChangeWindowMessageFilterEx(hDlg, g_msgTaskbarButtonCreated, MSGFLT_ALLOW, nullptr);
    }
    RefreshDialogRunIcons(state);
    if (!state->hRunIcon) {
        ExtractIconExW(L"shell32.dll", kWindowsRunIconIndex, nullptr, &state->hRunIcon, 1);
    }

    LoadHistoryItems(state);
    UpdateDialogEditFont(state);
    RecomputeDialogMetrics(state);
    ReloadCustomBackgroundMedia(state, false);

    int dlgW = GetDlgWidth(state);
    int newX = 100;
    int newY = 100;
    bool anchoredTop = false;
    GetDefaultTaskbarAnchoredPosition(hDlg, dlgW, state->totalHeight, state->dpi,
                                     &newX, &newY, &anchoredTop,
                                     UsesClassicAutoPosition(state->settings),
                                     EffectiveDialogPosition(state->settings));

    bool restoredSavedPos = false;
    if (state->settings.rememberPosition &&
        Wh_GetIntValue(GetUserOverrideKey(L"hasSavedPos").c_str(), 0) == 1) {
        int savedX       = Wh_GetIntValue(GetUserOverrideKey(L"savedPosX").c_str(), newX);
        int savedAnchorY = Wh_GetIntValue(GetUserOverrideKey(L"savedAnchorY").c_str(),
                                          anchoredTop ? newY : (newY + state->totalHeight));
        bool savedTop    = Wh_GetIntValue(GetUserOverrideKey(L"savedAnchoredTop").c_str(), anchoredTop ? 1 : 0) != 0;
        anchoredTop = savedTop;
        newX = savedX;
        newY = anchoredTop ? savedAnchorY : (savedAnchorY - state->totalHeight);
        restoredSavedPos = true;
    }
    ClampDialogToMonitorWorkArea(hDlg, &newX, &newY, dlgW, state->totalHeight, state->dpi, restoredSavedPos);

    state->normalX = newX;
    state->normalY = newY;
    state->anchoredTop = anchoredTop;

    // lv: the GPU renderer (the CPU one stays as the fallback).
    if (state->useLayeredPresentation) {
        LvGpuAttach(hDlg);
    }

    if (NeedsBackdropSnapshot(state)) {
        CaptureCleanMonitorBackdrop(hDlg, false);
        state->backdropLightSample = SampleBackdropLuminanceFromSnap(
            newX, newY, dlgW, state->totalHeight, false);
        state->lastTopologySig = GetBackdropWindowTopologySignature(hDlg);
    }
    state->pendingTopologyRecapture = false;

    ApplyWindowAppearance(hDlg, state);

    if (!CanContinueRunDialog(state)) {
        if (!state->detached) PerformDialogUninit(hDlg, state);
        return true;
    }

    if (state->hModernEdit) {
        SendMessageW(state->hModernEdit, EM_SETLIMITTEXT, kMaxRunTextLength, 0);
        SendMessageW(state->hModernEdit, WM_SETFONT, (WPARAM)state->hFontEditCtl, FALSE);

        state->suppressSuggestionUpdate = true;
        if (state->settings.clearInitialInput) {
            SetWindowTextW(state->hModernEdit, L"");
        } else if (state->hCombo) {
            const auto initialText = GetEffectiveInputText(state->hOrigEdit ? state->hOrigEdit : state->hCombo);
            SetWindowTextW(state->hModernEdit, initialText.c_str());
            SendMessageW(state->hModernEdit, EM_SETSEL, 0, -1);
        } else if (!state->history.empty()) {
            const std::wstring& latestCmd = state->history.front().cmd;
            SetWindowTextW(state->hModernEdit, latestCmd.c_str());
            SendMessageW(state->hModernEdit, EM_SETSEL, 0, -1);
        }
        state->suppressSuggestionUpdate = false;
        ShowWindow(state->hModernEdit, SW_SHOWNA);
    }

    SetTimer(hDlg, kTimerCaret, 530, nullptr);
    SetTimer(hDlg, kTimerLuminance, 150, nullptr);
    StartDialogOpenAnimation(state);
    int initSlideOff = LvGpuFor(hDlg) ? 0 : DpiScaleS(10, state) * (state->anchoredTop ? -1 : 1);
    state->renderX = newX;
    state->renderY = newY + initSlideOff;
    state->lastCommittedW = dlgW;
    state->hasCommittedPos = true;

    // 1. Commit final window geometry & frame changes while STILL hidden and DWM-cloaked (prevents black bar flash)
    state->isInternalMove = true;
    SetWindowPos(hDlg, HWND_TOPMOST, state->renderX, state->renderY, dlgW, state->totalHeight,
                 SWP_FRAMECHANGED | SWP_NOACTIVATE);
    state->isInternalMove = false;

    // 2. Upload the per-pixel alpha surface to the finalized geometry BEFORE showing
    const bool firstFrame = PresentDialogWindow(hDlg, state, true, state->renderX, state->renderY);
    if (!firstFrame || !CanContinueRunDialog(state)) {
        if (!state->detached) PerformDialogUninit(hDlg, state);
        return true;
    }

    // 3. Show while still cloaked, re-commit layered surface so DWM has a valid frame, then uncloak cleanly
    g_internalActivation = true;
    if (ShowWindow_Orig) {
        ShowWindow_Orig(hDlg, SW_SHOW);
    } else {
        ShowWindow(hDlg, SW_SHOW);
    }
    g_internalActivation = false;
    if (!CanContinueRunDialog(state) || !PresentDialogWindow(hDlg, state, false, state->renderX, state->renderY)) {
        if (!state->detached) PerformDialogUninit(hDlg, state);
        return true;
    }
    SetWindowDwmCloak(hDlg, false);
    LvGpuShow(hDlg, true);
    NotifyTaskbarRedrawWindowIcon(hDlg);

    ULONGLONG now = GetTickCount64();
    g_openTick.store(now);
    g_lastToggleTick.store(now);
    g_isBrowsingFile.store(false);
    g_dlgIsForeground.store(true);
    g_deactivatedByTaskbarTick.store(0);
    g_hActiveRunDlg.store(hDlg);

    ForceFocusModernEdit(hDlg, state);
    if (state->hModernEdit) {
        PostMessageW(hDlg, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(state->hModernEdit), TRUE);
    }
    RefreshDialogVisual(hDlg, state);
    return true;
}

// --- Zero-Hang Non-Blocking Run Dialog Interception (Safe for Mod Update / Reload / Uninit) ---

bool IsRunDialogWindow(HWND hDlg) {
    if (!hDlg || !IsWindow(hDlg)) return false;

    wchar_t dlgCls[32] = {};
    if (!GetClassNameW(hDlg, dlgCls, ARRAYSIZE(dlgCls)) || wcscmp(dlgCls, L"#32770") != 0) {
        return false;
    }

    if (GetDlgItem(hDlg, kRunDlgComboId) != nullptr &&
        GetDlgItem(hDlg, kRunDlgBrowseId) != nullptr &&
        GetDlgItem(hDlg, IDOK) != nullptr &&
        GetDlgItem(hDlg, IDCANCEL) != nullptr) {
        return true;
    }

    // Fallback detection for Task Manager's "Create new task" (#32770) dialog across all Windows 10/11 builds
    if (g_isTaskManagerProcess &&
        GetDlgItem(hDlg, IDOK) != nullptr &&
        GetDlgItem(hDlg, IDCANCEL) != nullptr) {
        bool hasCombo = false;
        bool hasFileDialogView = false;
        for (HWND hChild = GetWindow(hDlg, GW_CHILD); hChild != nullptr; hChild = GetWindow(hChild, GW_HWNDNEXT)) {
            wchar_t cCls[64] = {};
            if (!GetClassNameW(hChild, cCls, ARRAYSIZE(cCls))) continue;
            if (_wcsicmp(cCls, L"ComboBox") == 0 || _wcsicmp(cCls, L"ComboBoxEx32") == 0) {
                hasCombo = true;
            } else if (_wcsicmp(cCls, L"DUIViewWndClassName") == 0 ||
                       _wcsicmp(cCls, L"SHELLDLL_DefView") == 0 ||
                       _wcsicmp(cCls, L"SysListView32") == 0 ||
                       _wcsicmp(cCls, L"SysTreeView32") == 0) {
                hasFileDialogView = true;
                break;
            }
        }
        if (hasCombo && !hasFileDialogView) {
            return true;
        }
    }

    return false;
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    HWND hActive = g_hActiveRunDlg.load();
    if (!g_unloading.load() && !g_isBrowsingFile.load() &&
        !IsActiveRunDialogAlive(hActive) &&
        nCmdShow != SW_HIDE && hWnd && IsWindow(hWnd) &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId() &&
        (GetWindowLongW(hWnd, GWL_STYLE) & WS_CHILD) == 0 &&
        !GetPropW(hWnd, L"WindhawkModernRunApplied") &&
        IsRunDialogWindow(hWnd)) {
        if (TransformRunDialog(hWnd)) return TRUE;
    }
    if (!g_internalActivation && hActive && hWnd == hActive) {
        if (nCmdShow == SW_MINIMIZE || nCmdShow == SW_SHOWMINIMIZED || nCmdShow == SW_FORCEMINIMIZE) {
            PostMessageW(hActive, g_msgToggle, kActionMinimize, 0);
            return TRUE;
        }
        if ((nCmdShow == SW_RESTORE || nCmdShow == SW_SHOWNORMAL || nCmdShow == SW_SHOW) && IsIconic(hWnd)) {
            PostMessageW(hActive, g_msgToggle, kActionRestore, 0);
            return TRUE;
        }
    }
    return ShowWindow_Orig(hWnd, nCmdShow);
}

void WINAPI SwitchToThisWindow_Hook(HWND hWnd, BOOL fUnknown) {
    HWND hActive = g_hActiveRunDlg.load();
    if (!g_internalActivation && hActive && hWnd == hActive && !g_isBrowsingFile.load()) {
        ULONGLONG now = GetTickCount64();
        if (now - g_openTick.load() > 350 && now - g_lastToggleTick.load() > 250) {
            POINT pt = {};
            GetCursorPos(&pt);
            RECT rcDlg = {};
            GetWindowRect(hWnd, &rcDlg);
            if (IsWinKeyCurrentlyDown() || !PtInRect(&rcDlg, pt)) {
                if (ShouldMinimizeOnTaskbarClick(hWnd, now)) {
                    PostMessageW(hActive, g_msgToggle, kActionMinimize, 0);
                } else {
                    PostMessageW(hActive, g_msgToggle, kActionRestore, 0);
                }
                return;
            }
        }
    }
    if (SwitchToThisWindow_Orig) {
        SwitchToThisWindow_Orig(hWnd, fUnknown);
    }
}

BOOL WINAPI SetForegroundWindow_Hook(HWND hWnd) {
    HWND hActive = g_hActiveRunDlg.load();
    if (!g_internalActivation && hActive && hWnd == hActive && !g_isBrowsingFile.load()) {
        ULONGLONG now = GetTickCount64();
        if (now - g_openTick.load() > 350 && now - g_lastToggleTick.load() > 250) {
            POINT pt = {};
            GetCursorPos(&pt);
            RECT rcDlg = {};
            GetWindowRect(hWnd, &rcDlg);
            if (IsWinKeyCurrentlyDown() || !PtInRect(&rcDlg, pt)) {
                if (ShouldMinimizeOnTaskbarClick(hWnd, now)) {
                    PostMessageW(hActive, g_msgToggle, kActionMinimize, 0);
                } else {
                    PostMessageW(hActive, g_msgToggle, kActionRestore, 0);
                }
                return TRUE;
            }
        }
    }
    return SetForegroundWindow_Orig(hWnd);
}

void ReleaseGlobalResources() {
    ReleaseBackdropSnapshot();
    LvGpuDetach(nullptr);
    lvgpu::ReleaseShared();
    {
        std::lock_guard<std::mutex> lock(g_catalogMutex);
        for (auto& cand : g_appCatalog) {
            if (cand.cachedIcon) {
                DestroyIcon(cand.cachedIcon);
                cand.cachedIcon = nullptr;
            }
        }
        g_appCatalog.clear();
        g_appCatalog.shrink_to_fit();
    }
    {
        std::lock_guard<std::mutex> lock(g_gfxInitMutex);
        if (g_pNaturalRenderParams) {
            g_pNaturalRenderParams->Release();
            g_pNaturalRenderParams = nullptr;
        }
        if (g_pDWriteFactory) {
            g_pDWriteFactory->Release();
            g_pDWriteFactory = nullptr;
        }
        if (g_pD2DFactory) {
            g_pD2DFactory->Release();
            g_pD2DFactory = nullptr;
        }
    }
    ClearGlobalCustomBackgroundCache();
    if (g_fluentMenuClassRegistered) {
        UnregisterClassW(kFluentMenuClassName, GetModInstanceHandle());
        g_fluentMenuClassRegistered = false;
    }
    if (g_win11SettingsClassRegistered) {
        UnregisterClassW(kWin11SettingsClassName, GetModInstanceHandle());
        g_win11SettingsClassRegistered = false;
    }
    if (g_settingsHostClassRegistered) {
        UnregisterClassW(kSettingsHostClassName, GetModInstanceHandle());
        g_settingsHostClassRegistered = false;
    }
}

void WaitUntilDialogSubclassRemoved() {
    for (;;) {
        HWND dialog = g_hTrackedRunDlg.load();
        const auto callbacks = g_runCallbacksInFlight.load();
        if (!dialog && callbacks == 0) return;

        if (dialog && GetPropW(dialog, L"WindhawkModernRunState")) {
            CloseActiveGearMenu();
            DWORD_PTR result = 0;
            SendMessageTimeoutW(dialog, g_msgUninit, 0, 0, SMTO_NORMAL, 200, &result);
        } else if (dialog && callbacks == 0) {
            g_hTrackedRunDlg.compare_exchange_strong(dialog, nullptr);
        }
        Sleep(20);
    }
}

void StopSettingsHostCleanly() {
    if (HWND hSet = g_hWin11SettingsWnd.load(); hSet && IsWindow(hSet)) {
        PostMessageW(hSet, WM_CLOSE, 0, 0);
    }
    if (HWND hHost = g_hSettingsHostWnd.load(); hHost && IsWindow(hHost)) {
        PostMessageW(hHost, WM_CLOSE, 0, 0);
    }
    if (g_settingsHostThreadId != 0) {
        PostThreadMessageW(g_settingsHostThreadId, WM_QUIT, 0, 0);
    }
    if (g_hSettingsHostThread) {
        WaitForSingleObject(g_hSettingsHostThread, 2000);
        CloseHandle(g_hSettingsHostThread);
        g_hSettingsHostThread = nullptr;
        g_settingsHostThreadId = 0;
    }
}

// -----------------------------------------------------------------------------
// explorer.exe & Taskmgr.exe part (Run Dialog hooks)
// -----------------------------------------------------------------------------
bool IsExplorerOrTaskmgrProcess() {
    wchar_t exePath[MAX_PATH] = {};
    if (GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath)) == 0) {
        return false;
    }
    const wchar_t* exeName = PathFindFileNameW(exePath);
    if (!exeName) return false;
    if (_wcsicmp(exeName, L"Taskmgr.exe") == 0) {
        g_isTaskManagerProcess = true;
        return true;
    }
    return _wcsicmp(exeName, L"explorer.exe") == 0;
}

BOOL RunDialogModInit() {
    g_unloading.store(false);
    g_glassCpuSupported = DetectGlassCpuSupport();

    g_msgUninit = RegisterWindowMessageW(L"Windhawk_Uninit_" WH_MOD_ID);
    g_msgToggle = RegisterWindowMessageW(L"Windhawk_Toggle_" WH_MOD_ID);
    g_msgOpenSettings = RegisterWindowMessageW(L"Windhawk_OpenRunSettings_" WH_MOD_ID);
    g_msgTaskbarButtonCreated = RegisterWindowMessageW(L"TaskbarButtonCreated");
    if (!g_msgUninit || !g_msgToggle) return FALSE;

    WNDCLASSEXW wc = { sizeof(wc) };
    wc.style = 0;
    wc.lpfnWndProc = FluentMenuWndProc;
    wc.hInstance = GetModInstanceHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kFluentMenuClassName;
    if (RegisterClassExW(&wc)) {
        g_fluentMenuClassRegistered = true;
    } else {
        Wh_Log(L"Warning: RegisterClassExW failed with error %lu", GetLastError());
        g_fluentMenuClassRegistered = false;
    }

    LoadSettings(false);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWindow_Hook, &ShowWindow_Orig);
    WindhawkUtils::SetFunctionHook(SetForegroundWindow, SetForegroundWindow_Hook, &SetForegroundWindow_Orig);
    WindhawkUtils::SetFunctionHook(SwitchToThisWindow, SwitchToThisWindow_Hook, &SwitchToThisWindow_Orig);

    return TRUE;
}

static BOOL CALLBACK RunDialogAfterInitEnumProc(HWND hWnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hWnd, &pid);
    if (pid == GetCurrentProcessId() && IsRunDialogWindow(hWnd) &&
        !GetPropW(hWnd, L"WindhawkModernRunApplied")) {
        ShowWindowAsync(hWnd, SW_SHOW);
    }
    return TRUE;
}

void RunDialogModAfterInit() {
    EnumWindows(RunDialogAfterInitEnumProc, 0);
}

void RunDialogModSettingsChanged() {
    LoadSettings(true);
    if (HWND hDlg = g_hActiveRunDlg.load()) {
        PostMessageW(hDlg, g_msgToggle, kActionReloadSettings, 0);
    }
}

void RunDialogModBeforeUninit() {
    g_unloading.store(true);
    CloseActiveGearMenu();
    WaitUntilDialogSubclassRemoved();
}

void RunDialogModUninit() {
    WaitUntilDialogSubclassRemoved();
    StopWindowsFluentMenuThread();
    ReleaseGlobalResources();
    if (HANDLE access = std::exchange(lvgpu::g_accessThread, nullptr)) {
        WaitForSingleObject(access, 6000);
        CloseHandle(access);
    }
}

// -----------------------------------------------------------------------------
// Dedicated windhawk.exe -tool-mod process part (Settings UI host)
// -----------------------------------------------------------------------------
BOOL WhTool_ModInit() {
    g_unloading.store(false);
    LoadSettings(false);
    g_msgToggle       = RegisterWindowMessageW(L"Windhawk_Toggle_" WH_MOD_ID);
    g_msgOpenSettings = RegisterWindowMessageW(L"Windhawk_OpenRunSettings_" WH_MOD_ID);
    if (!g_msgOpenSettings) return FALSE;
    g_hSettingsHostThread = CreateThread(nullptr, 0, SettingsHostThreadProc, nullptr, 0, &g_settingsHostThreadId);
    if (!g_hSettingsHostThread) {
        Wh_Log(L"Could not start the Modern Run Settings host thread (err=%lu)", GetLastError());
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettings(true);
    if (HWND hSet = g_hWin11SettingsWnd.load(); hSet && IsWindow(hSet) && g_msgToggle != 0) {
        PostMessageW(hSet, g_msgToggle, kActionReloadSettings, 0);
    }
}

void WhTool_ModUninit() {
    g_unloading.store(true);
    StopSettingsHostCleanly();
    ReleaseGlobalResources();
}

void Wh_ModBeforeUninit() {
    if (g_isExplorerOrTaskmgr) {
        RunDialogModBeforeUninit();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    if (IsExplorerOrTaskmgrProcess()) {
        g_isExplorerOrTaskmgr = true;
        return RunDialogModInit();
    }

    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        if (!LvToolAlone()) ExitProcess(1);  // shared/lv-processo.h: waits for the old one to close.

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_isExplorerOrTaskmgr) {
        RunDialogModAfterInit();
        return;
    }

    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isExplorerOrTaskmgr) {
        RunDialogModSettingsChanged();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorerOrTaskmgr) {
        RunDialogModUninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}