// ==WindhawkMod==
// @id              magic-pointer-lv
// @name            Magic Pointer (lv)
// @description     Chacoalhe o mouse, selecione qualquer coisa na tela e mande para o app do Claude ou do Gemini
// @version         1.0.6-lv.12
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -ladvapi32 -lole32 -loleaut32 -lwinhttp -limm32 -ld3d11 -ldxgi -ldcomp -ldwmapi
// @license         GPL-3.0-only
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Magic Pointer (lv)

Chacoalhe o mouse (ou use o atalho) e o ponteiro vira uma varinha: aponte
para algo ou arraste um retângulo para selecionar uma parte da tela.

- **A seleção voa** até a miniatura do cartão, desenhada pela GPU.
- **Perguntar ao Claude** ou **ao Gemini** abre o app instalado (ou o site,
  se não houver app), numa conversa nova, com a imagem colada. Nada é
  enviado: você escreve a pergunta lá.
- **Google Lens**, **Copiar imagem** e **Copiar texto** (o texto da imagem é
  lido pelo Windows).
- A opção escolhida fica em negrito; Claude, Gemini e Lens fecham o cartão
  sozinhos, e copiar mostra um ✓.
- **Teclado**: setas ou Tab para escolher, Enter para confirmar, 1 a 5 vão
  direto. **Esc** ou um clique fora fecham.
- Em português e inglês.

Com uma chave de API (Gemini, ChatGPT ou Claude) nas configurações, o
cartão também responde ali mesmo.

Baseado no Magic Pointer, de Rono.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- shake: true
  $name: Shake to activate
  $description: Wiggle the mouse to summon the Magic Pointer
  $name:pt-BR: "Sacudir para ativar"
  $description:pt-BR: "Balance o mouse para chamar o Magic Pointer"
- sensitivity: 1
  $name: Shake sensitivity (1-10)
  $description: >-
    1 needs a large, fast shake. 10 activates with a small, gentle wiggle.
  $name:pt-BR: "Sensibilidade da sacudida (1-10)"
  $description:pt-BR: "1 exige uma sacudida grande e rápida. 10 ativa com um movimento pequeno e suave."
- hotkey: Win+Shift+G
  $name: Keyboard shortcut
  $description: >-
    Also summons the Magic Pointer, for example Win+Shift+G or Ctrl+Alt+Space.
    Leave empty to disable
  $name:pt-BR: "Atalho de teclado"
  $description:pt-BR: "Também chama o Magic Pointer, por exemplo Win+Shift+G ou Ctrl+Alt+Space. Deixe vazio para desativar"
- typeToAsk: false
  $name: Start typing to ask
  $description: >-
    After summoning the pointer, just start typing to ask a question without
    selecting anything. The card opens with your text and no image. Turn
    this off to keep your typing in the app you were using
  $name:pt-BR: "Digitar para perguntar"
  $description:pt-BR: "Depois de chamar o ponteiro, basta começar a digitar para fazer uma pergunta sem selecionar nada. O cartão abre com o seu texto e sem imagem. Desative para que o que você digita fique no aplicativo que estava usando"
- appActions: true
  $name: Actions for the app
  $description: >-
    The card offers options that fit the app the selection came from: explain
    or debug code in editors and terminals, summarize in browsers, explain a
    formula in Excel, improve a text or suggest a reply in Word, mail and chat
    apps. They type the request into Claude or Gemini (the last one used)
  $name:pt-BR: "Ações conforme o app"
  $description:pt-BR: "O cartão oferece opções que combinam com o app de onde veio a seleção: explicar ou achar o erro no código em editores e terminais, resumir em navegadores, explicar uma fórmula no Excel, melhorar um texto ou sugerir uma resposta no Word, no e-mail e nos apps de conversa. Elas escrevem o pedido no Claude ou no Gemini (o último usado)"
- excludedApps: [""]
  $name: Excluded apps
  $description: >-
    Shaking never summons the Magic Pointer while one of these is in the
    foreground or under the pointer. Use a program name (game.exe), a path
    with wildcards (C:\Games\*) or a window title
  $name:pt-BR: "Aplicativos excluídos"
  $description:pt-BR: "Sacudir o mouse nunca chama o Magic Pointer enquanto um destes estiver em primeiro plano ou sob o ponteiro. Use o nome de um programa (game.exe), um caminho com curingas (C:\\Games\\*) ou o título de uma janela"
- fullscreen: true
  $name: Ignore shakes in fullscreen apps and games
  $description: Includes borderless fullscreen games, videos and presentations
  $name:pt-BR: "Ignorar sacudidas em aplicativos e jogos em tela cheia"
  $description:pt-BR: "Inclui jogos em tela cheia sem bordas, vídeos e apresentações"
- glowColor: "accent"
  $name: Glow color
  $description: >-
    Any color, like #4285F4, 66,133,244 or purple. Use "accent" for your
    Windows accent color or "rainbow" for Google's colors
  $name:pt-BR: "Cor do brilho"
  $description:pt-BR: "Qualquer cor, como #4285F4, 66,133,244 ou purple. Use \"accent\" para a cor de destaque do Windows ou \"rainbow\" para as cores do Google"
- glass: true
  $name: Glass effect
  $description: >-
    Give the card and hint Windows' live frosted glass, which follows what is
    behind them. Turn it off for solid colors
  $name:pt-BR: "Efeito de vidro"
  $description:pt-BR: "Dá ao cartão e à dica o vidro fosco dinâmico do Windows, que acompanha o que está atrás deles. Desative para usar cores sólidas"
- ripple: true
  $name: Ripple animation
  $description: Gently bulge and ripple the screen when the Magic Pointer appears
  $name:pt-BR: "Animação de ondulação"
  $description:pt-BR: "Estufa e ondula suavemente a tela quando o Magic Pointer aparece"
- theme: auto
  $name: Theme
  $options:
  - auto: Follow Windows
  - light: Light
  - dark: Dark
  $name:pt-BR: "Tema"
  $options:pt-BR:
  - auto: "Seguir o Windows"
  - light: "Claro"
  - dark: "Escuro"
- language: auto
  $name: Language
  $description: >-
    The language of Magic Pointer's on-screen text: the hint, the card, its
    buttons and its messages. Auto follows your Windows display language.
    This settings page follows the language of Windhawk itself
  $options:
  - auto: Auto (Windows display language)
  - en: English
  - pt-BR: Português do Brasil (Portuguese)
  $name:pt-BR: "Idioma"
  $description:pt-BR: "O idioma dos textos na tela do Magic Pointer: a dica, o cartão, seus botões e suas mensagens. Auto segue o idioma de exibição do Windows. Esta página de configurações segue o idioma do próprio Windhawk"
- pointerSize: 25
  $name: Pointer size (%)
  $name:pt-BR: "Tamanho do ponteiro (%)"
- customCursor: ""
  $name: Custom pointer file
  $description: >-
    Optional. The full path of a .cur or .ani file (animated cursors work
    too), such as C:\Cursors\arrow.ani, to show instead of the Magic Pointer
    arrow. It appears only while the Magic Pointer is on screen, with the
    same glow, and never changes your normal cursors. Pointer size scales
    it. Leave empty for the default
  $name:pt-BR: "Arquivo de ponteiro personalizado"
  $description:pt-BR: "Opcional. O caminho completo de um arquivo .cur ou .ani (cursores animados também funcionam), como C:\\Cursors\\arrow.ani, para exibir no lugar da seta do Magic Pointer. Ele aparece somente enquanto o Magic Pointer está na tela, com o mesmo brilho, e nunca altera seus cursores normais. O tamanho do ponteiro o dimensiona. Deixe vazio para usar o padrão"
- dim: 50
  $name: Dim outside the selection (%)
  $description: >-
    Darken the area outside your rectangle while you drag. The selected area
    stays clear. 0 turns dimming off
  $name:pt-BR: "Escurecer fora da seleção (%)"
  $description:pt-BR: "Escurece a área fora do seu retângulo enquanto você arrasta. A área selecionada continua clara. 0 desativa o escurecimento"
- hint: false
  $name: Show hint
  $description: Show the "Select anything to ask Gemini" bubble when the Magic Pointer appears
  $name:pt-BR: "Mostrar dica"
  $description:pt-BR: "Mostra o balão \"Selecione qualquer coisa para perguntar ao Gemini\" quando o Magic Pointer aparece"
- timeout: 15
  $name: Put away after (seconds)
  $description: Put the Magic Pointer away when the mouse stays still this long (0 = never)
  $name:pt-BR: "Ocultar após (segundos)"
  $description:pt-BR: "Oculta o Magic Pointer quando o mouse fica parado por este tempo (0 = nunca)"
- highlight: true
  $name: Highlight what you point at
  $description: Outline the button, image or text under the pointer so that one click selects it
  $name:pt-BR: "Destacar o que você aponta"
  $description:pt-BR: "Contorna o botão, a imagem ou o texto sob o ponteiro para que um clique o selecione"
- ocr: true
  $name: Recognize text (OCR)
  $description: >-
    Read the text in every selection with the OCR built into Windows, to
    copy it and to give the AI more context
  $name:pt-BR: "Reconhecer texto (OCR)"
  $description:pt-BR: "Lê o texto de cada seleção com o OCR integrado ao Windows, para copiá-lo e dar mais contexto à IA"
- browser: default
  $name: Browser
  $description: >-
    The browser that opens Gemini and Google Lens. If the one you pick isn't
    installed, your Windows default browser is used
  $options:
  - default: Windows default browser
  - chrome: Google Chrome
  - edge: Microsoft Edge
  - firefox: Mozilla Firefox
  - brave: Brave
  - zen: Zen Browser
  - opera: Opera
  - vivaldi: Vivaldi
  - librewolf: LibreWolf
  - waterfox: Waterfox
  - floorp: Floorp
  - custom: Other (set its program below)
  $name:pt-BR: "Navegador"
  $description:pt-BR: "O navegador que abre o Gemini e o Google Lens. Se o escolhido não estiver instalado, o navegador padrão do Windows será usado"
  $options:pt-BR:
  - default: "Navegador padrão do Windows"
  - chrome: "Google Chrome"
  - edge: "Microsoft Edge"
  - firefox: "Mozilla Firefox"
  - brave: "Brave"
  - zen: "Zen Browser"
  - opera: "Opera"
  - vivaldi: "Vivaldi"
  - librewolf: "LibreWolf"
  - waterfox: "Waterfox"
  - floorp: "Floorp"
  - custom: "Outro (defina o programa abaixo)"
- browserPath: ""
  $name: Other browser program
  $description: >-
    Only used when Browser is set to Other: the full path of the browser's
    program, such as C:\Apps\MyBrowser\browser.exe
  $name:pt-BR: "Outro programa de navegador"
  $description:pt-BR: "Usado apenas quando Navegador está definido como Outro: o caminho completo do programa do navegador, como C:\\Apps\\MyBrowser\\browser.exe"
- screenshotFolder: ""
  $name: Screenshot folder
  $description: >-
    Folder used by Save image. Leave empty to use your Windows Screenshots
    folder. To change it, enter a full folder path; environment variables such
    as %USERPROFILE% are supported. Missing folders are created automatically.
- apiKey: ""
  $name: API key
  $description: >-
    Optional. A Gemini, ChatGPT or Claude API key; the mod recognizes which
    one it is. Get one at https://aistudio.google.com/apikey (Gemini, free),
    https://platform.openai.com/api-keys (ChatGPT) or
    https://platform.claude.com/settings/keys (Claude)
  $name:pt-BR: "Chave de API"
  $description:pt-BR: "Opcional. Uma chave de API do Gemini, do ChatGPT ou do Claude; o mod reconhece sozinho qual é. Obtenha uma em https://aistudio.google.com/apikey (Gemini, gratuita), https://platform.openai.com/api-keys (ChatGPT) ou https://platform.claude.com/settings/keys (Claude)"
- model: fast
  $name: Model
  $description: >-
    How the AI answers. Fast starts in a second or two. Balanced and
    Smartest think longer: better answers, but they start later and cost
    more. If the chosen model isn't available (busy, or it needs a paid
    plan), a faster one answers instead
  $options:
  - fast: Fast (recommended)
  - balanced: Balanced
  - smart: Smartest
  $name:pt-BR: "Modelo"
  $description:pt-BR: "Como a IA responde. Rápido começa a responder em um ou dois segundos. Equilibrado e O mais inteligente pensam por mais tempo: respostas melhores, mas demoram mais para começar e custam mais. Se o modelo escolhido não estiver disponível (ocupado ou exigindo um plano pago), um modelo mais rápido responde no lugar dele"
  $options:pt-BR:
  - fast: "Rápido (recomendado)"
  - balanced: "Equilibrado"
  - smart: "O mais inteligente"
- suggestions: false
  $name: Smart suggestions
  $description: >-
    Automatically upload each selection's image and text to your AI provider
    (Google, OpenAI or Anthropic) for up to three suggestions (needs an API
    key). Off by default
  $name:pt-BR: "Sugestões inteligentes"
  $description:pt-BR: "Envia automaticamente ao seu provedor de IA (Google, OpenAI ou Anthropic) a imagem e o texto de cada seleção para obter até três sugestões (requer uma chave de API). Desativado por padrão"
- translateTo: auto
  $name: Translate to
  $description: >-
    The language of the Translate button on the card, which is shown when an
    API key is set. The AI reads the text in your selection and translates
    it into this language. Auto uses the Language setting
  $options:
  - auto: Auto (same as Language)
  - Arabic: العربية (Arabic)
  - Bengali: বাংলা (Bengali)
  - Chinese (Simplified): 简体中文 (Chinese (Simplified))
  - Chinese (Traditional): 繁體中文 (Chinese (Traditional))
  - Croatian: Hrvatski (Croatian)
  - Czech: Čeština (Czech)
  - Danish: Dansk (Danish)
  - Dutch: Nederlands (Dutch)
  - English: English
  - Finnish: Suomi (Finnish)
  - French: Français (French)
  - German: Deutsch (German)
  - Greek: Ελληνικά (Greek)
  - Hebrew: עברית (Hebrew)
  - Hindi: हिन्दी (Hindi)
  - Hungarian: Magyar (Hungarian)
  - Indonesian: Bahasa Indonesia (Indonesian)
  - Italian: Italiano (Italian)
  - Japanese: 日本語 (Japanese)
  - Korean: 한국어 (Korean)
  - Norwegian: Norsk bokmål (Norwegian)
  - Persian: فارسی (Persian)
  - Polish: Polski (Polish)
  - Portuguese: Português (Portuguese)
  - Romanian: Română (Romanian)
  - Russian: Русский (Russian)
  - Spanish: Español (Spanish)
  - Swedish: Svenska (Swedish)
  - Tamil: தமிழ் (Tamil)
  - Thai: ไทย (Thai)
  - Turkish: Türkçe (Turkish)
  - Ukrainian: Українська (Ukrainian)
  - Vietnamese: Tiếng Việt (Vietnamese)
  $name:pt-BR: "Traduzir para"
  $description:pt-BR: "O idioma do botão Traduzir no cartão, exibido quando há uma chave de API configurada. A IA lê o texto da sua seleção e o traduz para este idioma. Auto usa a configuração Idioma"
*/
// ==/WindhawkModSettings==

#include <windowsx.h>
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
#include <shellapi.h>
#include <objbase.h>
#include <oleauto.h>
#include <exdisp.h>
#include <shldisp.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <servprov.h>
#include <uiautomation.h>
#include <wincodec.h>
#include <d2d1.h>
#include <dwrite.h>
#include <winhttp.h>
#include <imm.h>
#include <d3d11.h>
#include <dcomp.h>
#include <inspectable.h>
#include <winstring.h>
#include <dwmapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>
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

////////////////////////////////////////////////////////////////////////////////
// Basics

constexpr float kPi = 3.14159265358979f;

constexpr UINT WM_APP_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_PICK = WM_APP + 2;
constexpr UINT WM_APP_AI = WM_APP + 3;
constexpr UINT WM_APP_OCR = WM_APP + 4;
constexpr UINT WM_APP_BROWSER = WM_APP + 5;
constexpr UINT WM_APP_TEMP_FILE = WM_APP + 6;
constexpr UINT WM_APP_FOREGROUND = WM_APP + 7;
constexpr UINT WM_APP_RIPPLE = WM_APP + 8;

constexpr int kHotkeyActivate = 1;
constexpr int kHotkeyEscape = 2;
constexpr int kHotkeyCardEscape = 3;  // lv: Esc closes the card.

template <typename T>
void PostOwned(HWND hwnd, UINT message, std::unique_ptr<T> object) {
    T* raw = object.release();
    if (!hwnd ||
        !PostMessageW(hwnd, message, 0, reinterpret_cast<LPARAM>(raw))) {
        delete raw;
    }
}

template <typename T>
T GetProc(PCWSTR module, const char* name) {
    HMODULE handle = GetModuleHandleW(module);
    if (!handle) {
        handle = LoadLibraryExW(module, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!handle) {
        return nullptr;
    }
    return reinterpret_cast<T>(
        reinterpret_cast<void*>(GetProcAddress(handle, name)));
}

struct OsVersion {
    DWORD major;
    DWORD minor;
    DWORD build;
};

const OsVersion& GetOsVersion() {
    static const OsVersion version = [] {
        OsVersion result{6, 1, 7601};
        using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
        if (auto rtlGetVersion =
                GetProc<RtlGetVersion_t>(L"ntdll.dll", "RtlGetVersion")) {
            OSVERSIONINFOW info{};
            info.dwOSVersionInfoSize = sizeof(info);
            if (rtlGetVersion(&info) == 0) {
                result = {info.dwMajorVersion, info.dwMinorVersion,
                          info.dwBuildNumber};
            }
        }
        return result;
    }();
    return version;
}

bool IsWindows81OrLater() {
    const OsVersion& v = GetOsVersion();
    return v.major > 6 || (v.major == 6 && v.minor >= 3);
}

bool IsWindows10Build(DWORD build) {
    const OsVersion& v = GetOsVersion();
    return v.major > 10 || (v.major == 10 && v.build >= build);
}

bool IsWindows11() {
    return IsWindows10Build(22000);
}

template <typename T>
class ComPtr {
  public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& other) noexcept : ptr_(std::exchange(other.ptr_, nullptr)) {}
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            ptr_ = std::exchange(other.ptr_, nullptr);
        }
        return *this;
    }

    T* Get() const { return ptr_; }
    T* operator->() const { return ptr_; }
    explicit operator bool() const { return ptr_ != nullptr; }
    T** Put() {
        Reset();
        return &ptr_;
    }
    void** PutVoid() { return reinterpret_cast<void**>(Put()); }
    void Reset() {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }

  private:
    T* ptr_ = nullptr;
};

constexpr GUID kClsidCUIAutomation = {
    0xff48dba4, 0x60ef, 0x4201, {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};
constexpr GUID kClsidCUIAutomation8 = {
    0xe22ad333, 0xb25f, 0x460c, {0x83, 0xd0, 0x05, 0x81, 0x10, 0x73, 0x95, 0xc9}};
constexpr GUID kIidIUIAutomation = {
    0x30cbe57d, 0xd9d0, 0x452a, {0xab, 0x13, 0x7a, 0xc5, 0xac, 0x48, 0x25, 0xee}};
constexpr GUID kIidIUIAutomation2 = {
    0x34723aff, 0x0c9d, 0x49d0, {0x98, 0x96, 0x7a, 0xb5, 0x2d, 0xf8, 0xcd, 0x8a}};
constexpr GUID kIidIUIAutomationValuePattern = {
    0xa94cd8b1, 0x0844, 0x4cd6, {0x9d, 0x2d, 0x64, 0x05, 0x37, 0xab, 0x39, 0xe9}};
constexpr GUID kClsidWICImagingFactory1 = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
constexpr GUID kIidIWICImagingFactory = {
    0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
constexpr GUID kGuidContainerFormatPng = {
    0x1b7cfaf4, 0x713f, 0x473c, {0xbb, 0xcd, 0x61, 0x37, 0x42, 0x5f, 0xae, 0xaf}};
constexpr GUID kGuidWICPixelFormat24bppBGR = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x0c}};
constexpr GUID kClsidShellWindows = {
    0x9ba05972, 0xf6a8, 0x11cf, {0xa4, 0x42, 0x00, 0xa0, 0xc9, 0x0a, 0x8f, 0x39}};
constexpr GUID kIidIShellWindows = {
    0x85cb6900, 0x4d95, 0x11cf, {0x96, 0x0c, 0x00, 0x80, 0xc7, 0xf4, 0xee, 0x85}};
constexpr GUID kSidSTopLevelBrowser = {
    0x4c96be40, 0x915c, 0x11cf, {0x99, 0xd3, 0x00, 0xaa, 0x00, 0x4a, 0xe8, 0x37}};
constexpr GUID kIidIShellBrowser = {
    0x000214e2, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIidIServiceProvider = {
    0x6d5140c1, 0x7436, 0x11ce, {0x80, 0x34, 0x00, 0xaa, 0x00, 0x60, 0x09, 0xfa}};
constexpr GUID kIidIDispatch = {
    0x00020400, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIidIShellFolderViewDual = {
    0xe7a1af80, 0x4d96, 0x11cf, {0x96, 0x0c, 0x00, 0x80, 0xc7, 0xf4, 0xee, 0x85}};
constexpr GUID kIidIShellDispatch2 = {
    0xa4c6892c, 0x3ba9, 0x11d2, {0x9d, 0xea, 0x00, 0xc0, 0x4f, 0xb1, 0x61, 0x62}};
constexpr GUID kGuidContainerFormatJpeg = {
    0x19e4a5aa, 0x5662, 0x4fc5, {0xa0, 0xc0, 0x17, 0x58, 0x02, 0x8e, 0x10, 0x57}};
constexpr GUID kIidIOcrEngineStatics = {
    0x5bffa85a, 0x3384, 0x3540, {0x99, 0x40, 0x69, 0x91, 0x20, 0xd4, 0x28, 0xa8}};
constexpr GUID kIidISoftwareBitmapStatics = {
    0xdf0385db, 0x672f, 0x4a9d, {0x80, 0x6e, 0xc2, 0x44, 0x2f, 0x34, 0x3e, 0x86}};
constexpr GUID kIidICryptographicBufferStatics = {
    0x320b7e22, 0x3cb0, 0x4cdf, {0x86, 0x63, 0x1d, 0x28, 0x91, 0x00, 0x65, 0xeb}};
constexpr GUID kIidIAsyncInfo = {
    0x00000036, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

double NowMs() {
    static const double msPerTick = [] {
        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        return 1000.0 / static_cast<double>(frequency.QuadPart);
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) * msPerTick;
}

inline float Clamp01(float v) {
    return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
}

inline double EaseOutCubic(double t) {
    t = std::clamp(t, 0.0, 1.0);
    const double u = 1.0 - t;
    return 1.0 - u * u * u;
}

// lv: slow-fast-slow (cubic ease-in-out); replaces the overshooting pop.
inline double EaseInOutCubic(double t) {
    t = std::clamp(t, 0.0, 1.0);
    return t < 0.5 ? 4.0 * t * t * t : 1.0 - std::pow(-2.0 * t + 2.0, 3.0) / 2.0;
}

////////////////////////////////////////////////////////////////////////////////
// Monitors and DPI

UINT GetMonitorDpi(HMONITOR monitor) {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpiForMonitor =
        GetProc<GetDpiForMonitor_t>(L"shcore.dll", "GetDpiForMonitor");
    UINT dpiX = 0;
    UINT dpiY = 0;
    if (getDpiForMonitor && monitor &&
        SUCCEEDED(getDpiForMonitor(monitor, 0 /* MDT_EFFECTIVE_DPI */, &dpiX,
                                   &dpiY)) &&
        dpiX) {
        return dpiX;
    }
    HDC dc = GetDC(nullptr);
    const int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
    if (dc) {
        ReleaseDC(nullptr, dc);
    }
    return dpi > 0 ? static_cast<UINT>(dpi) : 96;
}

float DpiScaleAt(POINT pt) {
    return GetMonitorDpi(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST)) /
           96.0f;
}

RECT MonitorRectAt(POINT pt, bool workArea) {
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST),
                        &info)) {
        return workArea ? info.rcWork : info.rcMonitor;
    }
    return {0, 0, GetSystemMetrics(SM_CXSCREEN),
            GetSystemMetrics(SM_CYSCREEN)};
}

RECT VirtualScreenRect() {
    const int x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    const int y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    return {x, y, x + GetSystemMetrics(SM_CXVIRTUALSCREEN),
            y + GetSystemMetrics(SM_CYVIRTUALSCREEN)};
}

POINT RectCenter(const RECT& rc) {
    return {rc.left + (rc.right - rc.left) / 2,
            rc.top + (rc.bottom - rc.top) / 2};
}

////////////////////////////////////////////////////////////////////////////////
// Strings

std::string ToUtf8(const wchar_t* text, size_t length) {
    if (!length) {
        return {};
    }
    const int size = WideCharToMultiByte(CP_UTF8, 0, text,
                                         static_cast<int>(length), nullptr, 0,
                                         nullptr, nullptr);
    std::string result(size > 0 ? size : 0, '\0');
    if (size > 0) {
        WideCharToMultiByte(CP_UTF8, 0, text, static_cast<int>(length),
                            result.data(), size, nullptr, nullptr);
    }
    return result;
}

std::string ToUtf8(const std::wstring& text) {
    return ToUtf8(text.data(), text.size());
}

std::wstring FromUtf8(const std::string& text) {
    if (text.empty()) {
        return {};
    }
    const int size = MultiByteToWideChar(CP_UTF8, 0, text.data(),
                                         static_cast<int>(text.size()),
                                         nullptr, 0);
    std::wstring result(size > 0 ? size : 0, L'\0');
    if (size > 0) {
        MultiByteToWideChar(CP_UTF8, 0, text.data(),
                            static_cast<int>(text.size()), result.data(),
                            size);
    }
    return result;
}

std::wstring Trim(const std::wstring& text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && iswspace(text[begin])) {
        begin++;
    }
    while (end > begin && iswspace(text[end - 1])) {
        end--;
    }
    return text.substr(begin, end - begin);
}

bool ContainsNoCase(const std::string& haystack, const char* needle) {
    const size_t needleLength = strlen(needle);
    if (needleLength > haystack.size()) {
        return false;
    }
    for (size_t i = 0; i + needleLength <= haystack.size(); i++) {
        size_t j = 0;
        while (j < needleLength &&
               tolower(static_cast<unsigned char>(haystack[i + j])) ==
                   tolower(static_cast<unsigned char>(needle[j]))) {
            j++;
        }
        if (j == needleLength) {
            return true;
        }
    }
    return false;
}

void AppendJsonString(std::string& out, const std::string& text) {
    out += '"';
    for (unsigned char c : text) {
        switch (c) {
            case '"':
                out += "\\\"";
                break;
            case '\\':
                out += "\\\\";
                break;
            case '\n':
                out += "\\n";
                break;
            case '\r':
                out += "\\r";
                break;
            case '\t':
                out += "\\t";
                break;
            default:
                if (c < 0x20) {
                    char escaped[8];
                    snprintf(escaped, sizeof(escaped), "\\u%04x", c);
                    out += escaped;
                } else {
                    out += static_cast<char>(c);
                }
        }
    }
    out += '"';
}

std::string Base64Encode(const uint8_t* data, size_t size) {
    static const char kTable[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve((size + 2) / 3 * 4);
    size_t i = 0;
    for (; i + 2 < size; i += 3) {
        const uint32_t v = (uint32_t(data[i]) << 16) |
                           (uint32_t(data[i + 1]) << 8) | data[i + 2];
        out += kTable[v >> 18];
        out += kTable[(v >> 12) & 63];
        out += kTable[(v >> 6) & 63];
        out += kTable[v & 63];
    }
    if (i < size) {
        uint32_t v = uint32_t(data[i]) << 16;
        if (i + 1 < size) {
            v |= uint32_t(data[i + 1]) << 8;
        }
        out += kTable[v >> 18];
        out += kTable[(v >> 12) & 63];
        out += i + 1 < size ? kTable[(v >> 6) & 63] : '=';
        out += '=';
    }
    return out;
}

////////////////////////////////////////////////////////////////////////////////
// JSON reader

struct Json;
struct JsonField;

struct Json {
    enum class Type { Null, Bool, Number, String, Array, Object };

    Type type = Type::Null;
    bool boolean = false;
    double number = 0;
    std::string string;
    std::vector<Json> items;
    std::vector<JsonField> fields;

    const Json* Get(const char* key) const;
    const Json* At(size_t index) const {
        return type == Type::Array && index < items.size() ? &items[index]
                                                           : nullptr;
    }
    bool IsString() const { return type == Type::String; }
};

struct JsonField {
    std::string key;
    Json value;
};

const Json* Json::Get(const char* key) const {
    if (type != Type::Object) {
        return nullptr;
    }
    for (const JsonField& field : fields) {
        if (field.key == key) {
            return &field.value;
        }
    }
    return nullptr;
}

class JsonReader {
  public:
    JsonReader(const char* begin, const char* end) : p_(begin), end_(end) {}

    bool ReadDocument(Json& out) {
        if (!ReadValue(out, 0)) {
            return false;
        }
        SkipSpace();
        return p_ == end_;
    }

  private:
    void SkipSpace() {
        while (p_ < end_ &&
               (*p_ == ' ' || *p_ == '\t' || *p_ == '\n' || *p_ == '\r')) {
            p_++;
        }
    }

    bool Literal(const char* word) {
        const size_t length = strlen(word);
        if (static_cast<size_t>(end_ - p_) < length ||
            memcmp(p_, word, length) != 0) {
            return false;
        }
        p_ += length;
        return true;
    }

    bool ReadHex4(uint32_t& out) {
        if (end_ - p_ < 4) {
            return false;
        }
        out = 0;
        for (int i = 0; i < 4; i++) {
            const char c = *p_++;
            out <<= 4;
            if (c >= '0' && c <= '9') {
                out |= c - '0';
            } else if (c >= 'a' && c <= 'f') {
                out |= c - 'a' + 10;
            } else if (c >= 'A' && c <= 'F') {
                out |= c - 'A' + 10;
            } else {
                return false;
            }
        }
        return true;
    }

    static void AppendUtf8(std::string& out, uint32_t cp) {
        if (cp < 0x80) {
            out += static_cast<char>(cp);
        } else if (cp < 0x800) {
            out += static_cast<char>(0xC0 | (cp >> 6));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else if (cp < 0x10000) {
            out += static_cast<char>(0xE0 | (cp >> 12));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            out += static_cast<char>(0xF0 | (cp >> 18));
            out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }

    bool ReadString(std::string& out) {
        p_++;  // Opening quote.
        while (p_ < end_) {
            const char c = *p_++;
            if (c == '"') {
                return true;
            }
            if (c != '\\') {
                out += c;
                continue;
            }
            if (p_ >= end_) {
                return false;
            }
            const char escaped = *p_++;
            switch (escaped) {
                case '"':
                case '\\':
                case '/':
                    out += escaped;
                    break;
                case 'b':
                    out += '\b';
                    break;
                case 'f':
                    out += '\f';
                    break;
                case 'n':
                    out += '\n';
                    break;
                case 'r':
                    out += '\r';
                    break;
                case 't':
                    out += '\t';
                    break;
                case 'u': {
                    uint32_t cp;
                    if (!ReadHex4(cp)) {
                        return false;
                    }
                    if (cp >= 0xD800 && cp <= 0xDBFF && end_ - p_ >= 6 &&
                        p_[0] == '\\' && p_[1] == 'u') {
                        const char* save = p_;
                        p_ += 2;
                        uint32_t low;
                        if (ReadHex4(low) && low >= 0xDC00 && low <= 0xDFFF) {
                            cp = 0x10000 + ((cp - 0xD800) << 10) +
                                 (low - 0xDC00);
                        } else {
                            p_ = save;
                        }
                    }
                    AppendUtf8(out, cp);
                    break;
                }
                default:
                    return false;
            }
        }
        return false;
    }

    bool ReadNumber(double& out) {
        char buffer[64];
        size_t length = 0;
        while (p_ < end_ && length < sizeof(buffer) - 1 &&
               ((*p_ >= '0' && *p_ <= '9') || *p_ == '-' || *p_ == '+' ||
                *p_ == '.' || *p_ == 'e' || *p_ == 'E')) {
            buffer[length++] = *p_++;
        }
        if (!length) {
            return false;
        }
        buffer[length] = '\0';
        out = strtod(buffer, nullptr);
        return true;
    }

    bool ReadValue(Json& out, int depth) {
        if (depth > 64) {
            return false;
        }
        SkipSpace();
        if (p_ >= end_) {
            return false;
        }
        const char c = *p_;
        if (c == '{') {
            p_++;
            out.type = Json::Type::Object;
            SkipSpace();
            if (p_ < end_ && *p_ == '}') {
                p_++;
                return true;
            }
            for (;;) {
                SkipSpace();
                JsonField field;
                if (p_ >= end_ || *p_ != '"' || !ReadString(field.key)) {
                    return false;
                }
                SkipSpace();
                if (p_ >= end_ || *p_ != ':') {
                    return false;
                }
                p_++;
                if (!ReadValue(field.value, depth + 1)) {
                    return false;
                }
                out.fields.push_back(std::move(field));
                SkipSpace();
                if (p_ < end_ && *p_ == ',') {
                    p_++;
                    continue;
                }
                if (p_ < end_ && *p_ == '}') {
                    p_++;
                    return true;
                }
                return false;
            }
        }
        if (c == '[') {
            p_++;
            out.type = Json::Type::Array;
            SkipSpace();
            if (p_ < end_ && *p_ == ']') {
                p_++;
                return true;
            }
            for (;;) {
                Json item;
                if (!ReadValue(item, depth + 1)) {
                    return false;
                }
                out.items.push_back(std::move(item));
                SkipSpace();
                if (p_ < end_ && *p_ == ',') {
                    p_++;
                    continue;
                }
                if (p_ < end_ && *p_ == ']') {
                    p_++;
                    return true;
                }
                return false;
            }
        }
        if (c == '"') {
            out.type = Json::Type::String;
            return ReadString(out.string);
        }
        if (c == 't') {
            out.type = Json::Type::Bool;
            out.boolean = true;
            return Literal("true");
        }
        if (c == 'f') {
            out.type = Json::Type::Bool;
            return Literal("false");
        }
        if (c == 'n') {
            return Literal("null");
        }
        out.type = Json::Type::Number;
        return ReadNumber(out.number);
    }

    const char* p_;
    const char* end_;
};

bool ParseJson(const std::string& text, Json& out) {
    return JsonReader(text.data(), text.data() + text.size()).ReadDocument(out);
}

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class ThemeMode { Auto, Light, Dark };

struct Settings {
    bool shake = true;
    int sensitivity = 5;
    std::wstring hotkey;
    bool typeToAsk = true;
    std::vector<std::wstring> excludedApps;
    bool disableInFullscreen = true;
    std::wstring glowColor;
    bool glass = true;
    bool ripple = true;
    ThemeMode theme = ThemeMode::Auto;
    std::wstring language;
    int pointerSize = 100;
    std::wstring customCursor;
    int dim = 50;
    bool hint = true;
    int timeoutSec = 15;
    bool highlight = true;
    bool ocr = true;
    std::wstring browser;
    std::wstring browserPath;
    std::wstring screenshotFolder;
    std::wstring apiKey;
    std::wstring model;
    bool suggestions = false;
    std::wstring translateTo;
    bool appActions = true;  // lv
};

std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value;
    Wh_FreeStringSetting(value);
    return Trim(result);
}

std::wstring GetApiKeySetting(PCWSTR name) {
    std::wstring key;
    for (wchar_t c : GetStringSetting(name)) {
        if (c > L' ' && c < 0x7F) {
            key += c;
        }
    }
    return key;
}

Settings LoadSettings() {
    Settings s;
    s.shake = Wh_GetIntSetting(L"shake") != 0;
    const int sensitivity = Wh_GetIntSetting(L"sensitivity");
    s.sensitivity = sensitivity <= 0 ? 5 : std::min(sensitivity, 10);
    s.hotkey = GetStringSetting(L"hotkey");
    s.typeToAsk = Wh_GetIntSetting(L"typeToAsk") != 0;
    for (int i = 0; i < 256; i++) {
        const std::wstring app =
            GetStringSetting((L"excludedApps[" + std::to_wstring(i) + L"]").c_str());
        if (app.empty()) {
            continue;
        }
        s.excludedApps.push_back(app);
    }
    s.disableInFullscreen = Wh_GetIntSetting(L"fullscreen") != 0;
    s.glowColor = GetStringSetting(L"glowColor");
    s.glass = Wh_GetIntSetting(L"glass") != 0;
    s.ripple = Wh_GetIntSetting(L"ripple") != 0;

    const std::wstring theme = GetStringSetting(L"theme");
    s.theme = theme == L"light"  ? ThemeMode::Light
              : theme == L"dark" ? ThemeMode::Dark
                                 : ThemeMode::Auto;
    s.language = GetStringSetting(L"language");

    const int pointerSize = Wh_GetIntSetting(L"pointerSize");
    s.pointerSize = pointerSize <= 0 ? 100 : std::clamp(pointerSize, 50, 300);
    s.customCursor = GetStringSetting(L"customCursor");
    s.dim = std::clamp(Wh_GetIntSetting(L"dim"), 0, 80);
    s.hint = Wh_GetIntSetting(L"hint") != 0;
    s.timeoutSec = std::clamp(Wh_GetIntSetting(L"timeout"), 0, 3600);
    s.highlight = Wh_GetIntSetting(L"highlight") != 0;
    s.ocr = Wh_GetIntSetting(L"ocr") != 0;
    s.browser = GetStringSetting(L"browser");
    s.browserPath = GetStringSetting(L"browserPath");
    s.screenshotFolder = GetStringSetting(L"screenshotFolder");
    s.apiKey = GetApiKeySetting(L"apiKey");
    s.model = GetStringSetting(L"model");
    s.suggestions = Wh_GetIntSetting(L"suggestions") != 0;
    s.appActions = Wh_GetIntSetting(L"appActions") != 0;
    s.translateTo = GetStringSetting(L"translateTo");
    return s;
}

Settings g_settings;

enum class Provider { Gemini, OpenAi, Anthropic };

PCWSTR ProviderName(Provider provider) {
    switch (provider) {
        case Provider::OpenAi:
            return L"ChatGPT";
        case Provider::Anthropic:
            return L"Claude";
        case Provider::Gemini:
            break;
    }
    return L"Gemini";
}

Provider ProviderOfKey(const std::wstring& key) {
    if (_wcsnicmp(key.c_str(), L"sk-ant-", 7) == 0) {
        return Provider::Anthropic;
    }
    if (_wcsnicmp(key.c_str(), L"sk-", 3) == 0) {
        return Provider::OpenAi;
    }
    return Provider::Gemini;
}

bool ActiveProvider(const Settings& settings, Provider& provider) {
    if (settings.apiKey.empty()) {
        return false;
    }
    provider = ProviderOfKey(settings.apiKey);
    return true;
}

bool HasAiKey() {
    return !g_settings.apiKey.empty();
}

std::wstring AssistantName() {
    return ProviderName(ProviderOfKey(g_settings.apiKey));
}

bool SystemUsesDarkTheme() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) != ERROR_SUCCESS) {
        return false;
    }
    return value == 0;
}

bool UseDarkTheme() {
    switch (g_settings.theme) {
        case ThemeMode::Light:
            return false;
        case ThemeMode::Dark:
            return true;
        case ThemeMode::Auto:
            break;
    }
    return SystemUsesDarkTheme();
}

////////////////////////////////////////////////////////////////////////////////
// Languages

#define MAGIC_POINTER_TEXTS(X) \
    X(HintText, L"Select anything to ask {0}") \
    X(HintTextTyping, L"Select anything or start typing to ask {0}") \
    X(Close, L"Close") \
    X(AskInGemini, L"Ask in Gemini") \
    X(AskInClaude, L"Ask in Claude") \
    X(SearchWithLens, L"Search with Google Lens") \
    X(TranslateTo, L"Translate to {0}") \
    X(CopyImage, L"Copy image") \
    X(SaveImage, L"Save image") \
    X(ImageSaved, L"Image saved to {0}") \
    X(ImageSaveFailed, L"Couldn't save the image. Check the screenshots folder in settings.") \
    X(Retry, L"Retry") \
    X(StopThinking, L"Stop thinking") \
    X(Send, L"Send") \
    X(InputHelp, L"Enter to send; Shift+Enter for a new line") \
    X(CopyText, L"Copy text") \
    X(AddSelection, L"Add another selection") \
    X(WhatIsThis, L"What is this?") \
    X(ExplainThis, L"Explain this to me") \
    X(SummarizeThis, L"Summarize this for me") \
    X(AskPlaceholder, L"Ask about your selection…") \
    X(AskAnythingPlaceholder, L"Ask anything…") \
    X(FollowUpPlaceholder, L"Ask a follow-up…") \
    X(Thinking, L"Thinking…") \
    X(Copy, L"Copy") \
    X(SelectAll, L"Select all") \
    X(NoApiKeyHint, L"Add a Gemini, ChatGPT or Claude API key in the mod's settings to get answers right here.") \
    X(ImageCopied, L"Image copied") \
    X(ImageCopyFailed, L"Couldn't copy the image") \
    X(ImageCopyRetry, L"Couldn't copy the image. Try again.") \
    X(ReadingText, L"Still reading the text…") \
    X(NoTextFound, L"No text found in the selection") \
    X(TextCopied, L"Text copied") \
    X(TextCopyFailed, L"Couldn't copy the text") \
    X(AnswerCopied, L"Answer copied") \
    X(AnswerCopyFailed, L"Couldn't copy the answer") \
    X(OpeningLens, L"Opening Google Lens in your browser…") \
    X(OpeningGeminiOne, L"Opening Gemini and attaching your image…") \
    X(OpeningGeminiMany, L"Opening Gemini and attaching your images…") \
    X(OpeningGeminiText, L"Opening Gemini and adding your question…") \
    X(ClickBoxToAttach, L"Click Gemini's message box, then press Ctrl+V to attach the image.") \
    X(Stopped, L"Stopped.") \
    X(StoppedEarly, L"Stopped before the answer finished.") \
    X(RequestFailed, L"Couldn't start the request.") \
    X(DraftAddedOne, L"The image was added. Type your question in Gemini.") \
    X(DraftAddedMany, L"The images were added. Type your question in Gemini.") \
    X(QuestionInGemini, L"Your question is in Gemini.") \
    X(DraftPartial, L"Only {0} of {1} images could be confirmed. Check Gemini, and add the rest with Ctrl+V in its message box.") \
    X(ClipboardChangedOne, L"The clipboard changed before the image could be pasted: use Copy image, then press Ctrl+V in Gemini.") \
    X(ClipboardChangedMany, L"The clipboard changed before the images could be pasted. Ask in Gemini again to retry.") \
    X(IfNotAttachedOne, L"If the image isn't attached, click Gemini's message box and press Ctrl+V.") \
    X(IfNotAttachedMany, L"If the images aren't attached, click Gemini's message box and press Ctrl+V.") \
    X(ClickBoxOne, L"Click Gemini's message box and press Ctrl+V to attach the image. Your question is kept here.") \
    X(ClickBoxMany, L"Click Gemini's message box and press Ctrl+V to attach the images. Your question is kept here.") \
    X(ClickBoxText, L"Click Gemini's message box and type your question. Your question is kept here.") \
    X(BrowserFailedOne, L"Couldn't open the browser. The image is copied; paste it into Gemini with Ctrl+V.") \
    X(BrowserFailedMany, L"Couldn't open the browser. The images are copied; paste them into Gemini with Ctrl+V.") \
    X(BrowserFailedText, L"Couldn't open the browser.") \
    X(PageUnreadable, L"Magic Pointer couldn't read the page in your browser. If a notice is open over it, close it and click Ask in Gemini again.") \
    X(ErrKeyInvalid, L"Your {0} API key isn't valid. Check it in the mod's settings.") \
    X(ErrKeyForbidden, L"This API key can't use {0} (403). Check the key in the mod's settings.") \
    X(ErrModelMissing, L"The model \"{0}\" isn't available to your key. Pick another model in the mod's settings.") \
    X(ErrNoFreeQuota, L"Your Gemini plan has no free quota for \"{0}\". Choose the Fast model in the mod's settings, or add billing to your key.") \
    X(ErrNoCredit, L"Your {0} account has run out of credit. Add credit or a payment method to it, then try again.") \
    X(ErrTimeout, L"{0} didn't answer in time. Try again in a moment.") \
    X(ModelBusy, L"Your chosen model isn't available right now. A faster one is answering instead.") \
    X(ErrRateLimit, L"You've reached {0}'s rate limit for now. Try again in a moment.") \
    X(ErrServer, L"{0} is having trouble right now ({1}). Try again in a moment.") \
    X(ErrGeneric, L"{0} returned an error ({1}).") \
    X(ErrNoConnection, L"Couldn't receive {0}'s answer. Check your internet connection (error {1}). Try asking again.") \
    X(ErrInterrupted, L"The connection to {0} was interrupted. This answer is incomplete (error {1}). Try asking again.") \
    X(ErrInterruptedBy, L"{0} interrupted this answer: {1}") \
    X(ErrUnreadable, L"{0} returned an unreadable response. Try asking again.") \
    X(ErrOutputLimit, L"{0} reached its output limit. This answer is incomplete. Try asking for a shorter answer.") \
    X(ErrStoppedBecause, L"{0} stopped this answer ({1}). Try asking another way.") \
    X(ErrUnconfirmed, L"{0} stopped before confirming that the answer was complete. Try asking again.") \
    X(ErrNoAnswer, L"{0} didn't return an answer. Try asking another way.") \
    X(ErrCouldntReach, L"Couldn't reach {0}. Check your internet connection (error {1}).") \
    X(ErrStreaming, L"{0} returned a streaming error.") \
    X(LensSearching, L"Searching with Google Lens…") \
    X(LensUploadFailed, L"Couldn't upload automatically. The image is on your clipboard: paste it at lens.google.com.")

enum class Str : uint16_t {
#define X(id, text) id,
    MAGIC_POINTER_TEXTS(X)
#undef X
    Count
};

const PCWSTR kEnglishTexts[] = {
#define X(id, text) text,
    MAGIC_POINTER_TEXTS(X)
#undef X
};

static_assert(ARRAYSIZE(kEnglishTexts) == static_cast<size_t>(Str::Count));

struct TextEntry {
    Str id;
    PCWSTR text;
};

struct LanguageInfo {
    PCWSTR code;
    PCWSTR english;
    PCWSTR native;
    bool rtl;
    bool spaceless;
    const TextEntry* texts;
    size_t textCount;
};

const LanguageInfo* GetLanguages(size_t& count);

struct ActiveLanguage {
    const LanguageInfo* info;
    std::vector<PCWSTR> texts;
};

std::mutex g_languageMutex;
std::vector<std::unique_ptr<ActiveLanguage>> g_languageCache;
std::atomic<const ActiveLanguage*> g_language{nullptr};
std::atomic<bool> g_languageChosen{false};

const LanguageInfo* FindLanguage(const std::wstring& code) {
    size_t count = 0;
    const LanguageInfo* languages = GetLanguages(count);
    for (size_t i = 0; i < count; i++) {
        if (_wcsicmp(languages[i].code, code.c_str()) == 0) {
            return &languages[i];
        }
    }
    return nullptr;
}

const LanguageInfo* FindLanguageByEnglishName(const std::wstring& name) {
    size_t count = 0;
    const LanguageInfo* languages = GetLanguages(count);
    for (size_t i = 0; i < count; i++) {
        if (_wcsicmp(languages[i].english, name.c_str()) == 0) {
            return &languages[i];
        }
    }
    return nullptr;
}

const LanguageInfo* LanguageFromTag(std::wstring tag) {
    for (wchar_t& c : tag) {
        c = c >= L'A' && c <= L'Z' ? static_cast<wchar_t>(c + (L'a' - L'A')) : c;
    }
    const size_t dash = tag.find(L'-');
    const std::wstring primary = tag.substr(0, dash);
    const std::wstring region =
        dash == std::wstring::npos ? std::wstring() : tag.substr(dash);
    if (primary == L"zh") {
        const bool traditional = region.find(L"hant") != std::wstring::npos ||
                                 region.find(L"-tw") != std::wstring::npos ||
                                 region.find(L"-hk") != std::wstring::npos ||
                                 region.find(L"-mo") != std::wstring::npos;
        return FindLanguage(traditional ? L"zh-TW" : L"zh-CN");
    }
    if (primary == L"pt") {
        return FindLanguage(L"pt-BR");
    }
    if (primary == L"no" || primary == L"nn") {
        return FindLanguage(L"nb");
    }
    if (primary == L"iw") {
        return FindLanguage(L"he");
    }
    return FindLanguage(primary);
}

const LanguageInfo* WindowsLanguage() {
    ULONG count = 0;
    ULONG size = 0;
    if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &count, nullptr, &size) &&
        size > 0) {
        std::vector<WCHAR> names(size);
        if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &count, names.data(),
                                        &size)) {
            for (const WCHAR* name = names.data(); *name; name += wcslen(name) + 1) {
                if (const LanguageInfo* info = LanguageFromTag(name)) {
                    return info;
                }
            }
        }
    }
    WCHAR name[LOCALE_NAME_MAX_LENGTH]{};
    if (LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT), name,
                         ARRAYSIZE(name), 0)) {
        if (const LanguageInfo* info = LanguageFromTag(name)) {
            return info;
        }
    }
    return FindLanguage(L"en");
}

const ActiveLanguage* ActivateLanguage(const LanguageInfo* info) {
    std::lock_guard<std::mutex> lock(g_languageMutex);
    for (const auto& cached : g_languageCache) {
        if (cached->info == info) {
            return cached.get();
        }
    }
    auto language = std::make_unique<ActiveLanguage>();
    language->info = info;
    language->texts.assign(static_cast<size_t>(Str::Count), nullptr);
    for (size_t i = 0; i < info->textCount; i++) {
        language->texts[static_cast<size_t>(info->texts[i].id)] = info->texts[i].text;
    }
    g_languageCache.push_back(std::move(language));
    return g_languageCache.back().get();
}

void SetLanguage(const std::wstring& setting) {
    const LanguageInfo* info = nullptr;
    if (!setting.empty() && _wcsicmp(setting.c_str(), L"auto") != 0) {
        info = FindLanguage(setting);
    }
    g_languageChosen = info != nullptr;
    if (!info) {
        info = WindowsLanguage();
    }
    if (info) {
        g_language.store(ActivateLanguage(info), std::memory_order_release);
    }
}

PCWSTR Tr(Str id) {
    const ActiveLanguage* language = g_language.load(std::memory_order_acquire);
    const size_t index = static_cast<size_t>(id);
    if (language && language->texts[index]) {
        return language->texts[index];
    }
    return kEnglishTexts[index];
}

std::wstring TrFormat(Str id,
                      const std::wstring& first,
                      const std::wstring& second = {}) {
    const std::wstring text = Tr(id);
    std::wstring result;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == L'{' && i + 2 < text.size() && text[i + 2] == L'}' &&
            (text[i + 1] == L'0' || text[i + 1] == L'1')) {
            result += text[i + 1] == L'0' ? first : second;
            i += 2;
        } else {
            result += text[i];
        }
    }
    return result;
}

std::wstring JoinSentences(const std::wstring& first, const std::wstring& second) {
    const ActiveLanguage* language = g_language.load(std::memory_order_acquire);
    return language && language->info->spaceless ? first + second
                                                 : first + L" " + second;
}

const LanguageInfo* CurrentLanguage() {
    const ActiveLanguage* language = g_language.load(std::memory_order_acquire);
    return language ? language->info : nullptr;
}

bool UiIsRtl() {
    const LanguageInfo* language = CurrentLanguage();
    return language && language->rtl;
}

bool UiIsEnglish() {
    const LanguageInfo* language = CurrentLanguage();
    return !language || _wcsicmp(language->code, L"en") == 0;
}

bool StartsWithRtl(const std::wstring& text) {
    constexpr size_t kLimit = 64;
    WORD types[kLimit];
    const size_t length = std::min(text.size(), kLimit);
    if (length == 0 ||
        !GetStringTypeW(CT_CTYPE2, text.c_str(), static_cast<int>(length), types)) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (types[i] == C2_LEFTTORIGHT) {
            return false;
        }
        if (types[i] == C2_RIGHTTOLEFT) {
            return true;
        }
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// Colors

struct Color {
    float r, g, b, a;
};

constexpr Color Rgb(int r, int g, int b, float a = 1.0f) {
    return {r / 255.0f, g / 255.0f, b / 255.0f, a};
}

inline Color WithAlpha(Color c, float a) {
    c.a = a;
    return c;
}

inline Color Mix(const Color& x, const Color& y, float t) {
    return {x.r + (y.r - x.r) * t, x.g + (y.g - x.g) * t,
            x.b + (y.b - x.b) * t, x.a + (y.a - x.a) * t};
}

constexpr Color kWhite = Rgb(255, 255, 255);
constexpr Color kBlack = Rgb(0, 0, 0);
constexpr Color kGoogleBlue = Rgb(66, 133, 244);
constexpr Color kGoogleRed = Rgb(234, 67, 53);
constexpr Color kGoogleYellow = Rgb(251, 188, 4);
constexpr Color kGoogleGreen = Rgb(52, 168, 83);

Color GoogleGradient(float t) {
    static const Color kStops[] = {kGoogleBlue, kGoogleRed, kGoogleYellow,
                                   kGoogleGreen};
    t -= floorf(t);
    const float x = t * 4.0f;
    const int i = static_cast<int>(x);
    float f = x - i;
    f = f * f * (3.0f - 2.0f * f);
    return Mix(kStops[i & 3], kStops[(i + 1) & 3], f);
}

struct Hsl {
    float h, s, l;  // Hue in degrees, saturation and lightness 0..1.
};

Hsl ToHsl(const Color& c) {
    const float mx = std::max({c.r, c.g, c.b});
    const float mn = std::min({c.r, c.g, c.b});
    Hsl out{0, 0, (mx + mn) * 0.5f};
    const float d = mx - mn;
    if (d > 1e-5f) {
        out.s = out.l > 0.5f ? d / (2.0f - mx - mn) : d / (mx + mn);
        if (mx == c.r) {
            out.h = (c.g - c.b) / d + (c.g < c.b ? 6.0f : 0.0f);
        } else if (mx == c.g) {
            out.h = (c.b - c.r) / d + 2.0f;
        } else {
            out.h = (c.r - c.g) / d + 4.0f;
        }
        out.h *= 60.0f;
    }
    return out;
}

Color FromHsl(Hsl hsl, float alpha = 1.0f) {
    hsl.h = fmodf(hsl.h, 360.0f);
    if (hsl.h < 0) {
        hsl.h += 360.0f;
    }
    hsl.s = Clamp01(hsl.s);
    hsl.l = Clamp01(hsl.l);
    const float q = hsl.l < 0.5f ? hsl.l * (1 + hsl.s) : hsl.l + hsl.s - hsl.l * hsl.s;
    const float p = 2 * hsl.l - q;
    auto channel = [&](float t) {
        t -= floorf(t);
        if (t < 1.0f / 6) return p + (q - p) * 6 * t;
        if (t < 0.5f) return q;
        if (t < 2.0f / 3) return p + (q - p) * (2.0f / 3 - t) * 6;
        return p;
    };
    const float h = hsl.h / 360.0f;
    return {channel(h + 1.0f / 3), channel(h), channel(h - 1.0f / 3), alpha};
}

struct GlowPalette {
    bool rainbow = false;
    Color color = kGoogleBlue;

    Color At(float t) const {
        if (rainbow) {
            return GoogleGradient(t);
        }
        return color;
    }

    Color Base() const { return rainbow ? kGoogleBlue : color; }

    Color Accent(bool dark) const {
        Hsl hsl = ToHsl(Base());
        if (dark) {
            hsl.l = std::max(hsl.l, 0.68f);
        } else {
            hsl.l = std::min(hsl.l, 0.42f);
        }
        return FromHsl(hsl);
    }
};

GlowPalette MakeGlowPalette(Color base) {
    GlowPalette palette;
    palette.color = base;
    return palette;
}

GlowPalette ParseGlowColor(std::wstring text) {
    for (wchar_t& c : text) {
        c = towlower(c);
    }
    text = Trim(text);
    const Color fallback = kGoogleBlue;
    if (text == L"rainbow" || text == L"google") {
        GlowPalette palette;
        palette.rainbow = true;
        return palette;
    }
    if (text.empty()) {
        return MakeGlowPalette(fallback);
    }
    if (text == L"accent" || text == L"system" || text == L"windows") {
        DWORD value = 0;
        DWORD size = sizeof(value);
        if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                         L"AccentColor", RRF_RT_REG_DWORD, nullptr, &value,
                         &size) == ERROR_SUCCESS) {
            return MakeGlowPalette(Rgb(value & 0xFF, (value >> 8) & 0xFF,
                                       (value >> 16) & 0xFF));
        }
        return MakeGlowPalette(fallback);
    }
    static const struct {
        PCWSTR name;
        Color color;
    } kNames[] = {
        {L"blue", Rgb(66, 133, 244)},    {L"red", Rgb(234, 67, 53)},
        {L"green", Rgb(52, 168, 83)},    {L"yellow", Rgb(251, 188, 4)},
        {L"orange", Rgb(255, 128, 32)},  {L"purple", Rgb(150, 92, 255)},
        {L"violet", Rgb(150, 92, 255)},  {L"pink", Rgb(255, 92, 170)},
        {L"magenta", Rgb(232, 64, 220)}, {L"cyan", Rgb(0, 200, 230)},
        {L"teal", Rgb(0, 168, 150)},     {L"white", Rgb(240, 244, 255)},
        {L"gold", Rgb(240, 180, 40)},    {L"mint", Rgb(64, 220, 160)},
    };
    for (const auto& entry : kNames) {
        if (text == entry.name) {
            return MakeGlowPalette(entry.color);
        }
    }

    std::wstring hex = text;
    if (!hex.empty() && hex[0] == L'#') {
        hex.erase(0, 1);
    }
    const bool isHex =
        (hex.size() == 3 || hex.size() == 6) &&
        hex.find_first_not_of(L"0123456789abcdef") == std::wstring::npos;
    if (isHex) {
        const unsigned long v = wcstoul(hex.c_str(), nullptr, 16);
        if (hex.size() == 3) {
            return MakeGlowPalette(Rgb(((v >> 8) & 0xF) * 17, ((v >> 4) & 0xF) * 17,
                                       (v & 0xF) * 17));
        }
        return MakeGlowPalette(Rgb((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF));
    }

    int values[3];
    int count = 0;
    for (size_t i = 0; i < text.size() && count < 3;) {
        if (iswdigit(text[i])) {
            values[count++] = std::min(255, _wtoi(text.c_str() + i));
            while (i < text.size() && iswdigit(text[i])) {
                i++;
            }
        } else {
            i++;
        }
    }
    if (count == 3) {
        return MakeGlowPalette(Rgb(values[0], values[1], values[2]));
    }
    return MakeGlowPalette(fallback);
}

GlowPalette g_glow = MakeGlowPalette(kGoogleBlue);

constexpr double kGlowPeriodMs = 3200.0;

float GlowBreath(double now) {
    return 0.62f + 0.38f * sinf(static_cast<float>(
                               fmod(now, kGlowPeriodMs) / kGlowPeriodMs) * 2.0f * kPi);
}

inline uint32_t PackPremultiplied(const Color& c, float coverage) {
    const float a = Clamp01(c.a * coverage);
    if (a <= 0.0f) {
        return 0;
    }
    const uint32_t alpha = static_cast<uint32_t>(a * 255.0f + 0.5f);
    auto channel = [&](float v) {
        return std::min(alpha,
                        static_cast<uint32_t>(Clamp01(v) * a * 255.0f + 0.5f));
    };
    return (alpha << 24) | (channel(c.r) << 16) | (channel(c.g) << 8) |
           channel(c.b);
}

inline void BlendOver(uint32_t& dst, uint32_t src) {
    const uint32_t sa = src >> 24;
    if (sa == 0) {
        return;
    }
    if (sa == 255) {
        dst = src;
        return;
    }
    const uint32_t inv = 255 - sa;
    const uint32_t d = dst;
    uint32_t rb = (d & 0x00FF00FF) * inv + 0x00800080;
    rb = ((rb + ((rb >> 8) & 0x00FF00FF)) >> 8) & 0x00FF00FF;
    uint32_t ag = ((d >> 8) & 0x00FF00FF) * inv + 0x00800080;
    ag = (ag + ((ag >> 8) & 0x00FF00FF)) & 0xFF00FF00;
    dst = src + (rb | ag);
}

inline void BlendColor(uint32_t& dst, const Color& c, float coverage) {
    BlendOver(dst, PackPremultiplied(c, coverage));
}

////////////////////////////////////////////////////////////////////////////////
// Surfaces

class Surface {
  public:
    Surface() = default;
    ~Surface() { Reset(); }
    Surface(const Surface&) = delete;
    Surface& operator=(const Surface&) = delete;

    bool Resize(int width, int height) {
        width = std::max(width, 1);
        height = std::max(height, 1);
        if (!bits_ || width > stride_ || height > capacityHeight_) {
            Reset();
            const int capacityWidth = (width + 63) & ~63;
            const int capacityHeight = (height + 63) & ~63;

            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(info.bmiHeader);
            info.bmiHeader.biWidth = capacityWidth;
            info.bmiHeader.biHeight = -capacityHeight;  // Top-down.
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            info.bmiHeader.biCompression = BI_RGB;

            dc_ = CreateCompatibleDC(nullptr);
            if (!dc_) {
                return false;
            }
            void* bits = nullptr;
            bitmap_ = CreateDIBSection(dc_, &info, DIB_RGB_COLORS, &bits,
                                       nullptr, 0);
            if (!bitmap_ || !bits) {
                Reset();
                return false;
            }
            oldBitmap_ = SelectObject(dc_, bitmap_);
            bits_ = static_cast<uint32_t*>(bits);
            stride_ = capacityWidth;
            capacityHeight_ = capacityHeight;
        }
        width_ = width;
        height_ = height;
        Clear();
        return true;
    }

    void Reset() {
        if (dc_) {
            if (oldBitmap_) {
                SelectObject(dc_, oldBitmap_);
            }
            DeleteDC(dc_);
        }
        if (bitmap_) {
            DeleteObject(bitmap_);
        }
        dc_ = nullptr;
        bitmap_ = nullptr;
        oldBitmap_ = nullptr;
        bits_ = nullptr;
        width_ = height_ = stride_ = capacityHeight_ = 0;
    }

    void Clear() {
        for (int y = 0; y < height_; y++) {
            memset(Row(y), 0, static_cast<size_t>(width_) * 4);
        }
    }

    void Swap(Surface& other) {
        std::swap(dc_, other.dc_);
        std::swap(bitmap_, other.bitmap_);
        std::swap(oldBitmap_, other.oldBitmap_);
        std::swap(bits_, other.bits_);
        std::swap(width_, other.width_);
        std::swap(height_, other.height_);
        std::swap(stride_, other.stride_);
        std::swap(capacityHeight_, other.capacityHeight_);
    }

    bool Valid() const { return bits_ != nullptr; }
    int Width() const { return width_; }
    int Height() const { return height_; }
    int Stride() const { return stride_; }
    HDC Dc() const { return dc_; }
    uint32_t* Row(int y) { return bits_ + static_cast<size_t>(y) * stride_; }
    const uint32_t* Row(int y) const {
        return bits_ + static_cast<size_t>(y) * stride_;
    }

  private:
    HDC dc_ = nullptr;
    HBITMAP bitmap_ = nullptr;
    HGDIOBJ oldBitmap_ = nullptr;
    uint32_t* bits_ = nullptr;
    int width_ = 0;
    int height_ = 0;
    int stride_ = 0;
    int capacityHeight_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// Signed distance shapes

struct Vec2 {
    float x, y;
};

inline float SdRoundRect(float px,
                         float py,
                         float left,
                         float top,
                         float right,
                         float bottom,
                         float radius) {
    const float hw = (right - left) * 0.5f;
    const float hh = (bottom - top) * 0.5f;
    const float r = std::max(0.0f, std::min(radius, std::min(hw, hh)));
    const float qx = fabsf(px - (left + hw)) - hw + r;
    const float qy = fabsf(py - (top + hh)) - hh + r;
    const float ox = std::max(qx, 0.0f);
    const float oy = std::max(qy, 0.0f);
    return sqrtf(ox * ox + oy * oy) + std::min(std::max(qx, qy), 0.0f) - r;
}

float SdPolygon(const Vec2* v, int n, Vec2 p) {
    float d = (p.x - v[0].x) * (p.x - v[0].x) + (p.y - v[0].y) * (p.y - v[0].y);
    float sign = 1.0f;
    for (int i = 0, j = n - 1; i < n; j = i, i++) {
        const Vec2 e{v[j].x - v[i].x, v[j].y - v[i].y};
        const Vec2 w{p.x - v[i].x, p.y - v[i].y};
        const float t =
            Clamp01((w.x * e.x + w.y * e.y) / (e.x * e.x + e.y * e.y));
        const Vec2 b{w.x - e.x * t, w.y - e.y * t};
        d = std::min(d, b.x * b.x + b.y * b.y);
        const bool c1 = p.y >= v[i].y;
        const bool c2 = p.y < v[j].y;
        const bool c3 = e.x * w.y > e.y * w.x;
        if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) {
            sign = -sign;
        }
    }
    return sign * sqrtf(d);
}

inline float SdSegment(Vec2 p, Vec2 a, Vec2 b) {
    const Vec2 pa{p.x - a.x, p.y - a.y};
    const Vec2 ba{b.x - a.x, b.y - a.y};
    const float lengthSq = ba.x * ba.x + ba.y * ba.y;
    const float h =
        lengthSq > 0 ? Clamp01((pa.x * ba.x + pa.y * ba.y) / lengthSq) : 0.0f;
    const float dx = pa.x - ba.x * h;
    const float dy = pa.y - ba.y * h;
    return sqrtf(dx * dx + dy * dy);
}

inline float Erfc(float x) {
    const float z = fabsf(x);
    const float t = 1.0f / (1.0f + 0.3275911f * z);
    const float y =
        t *
        (0.254829592f +
         t * (-0.284496736f +
              t * (1.421413741f + t * (-1.453152027f + t * 1.061405429f)))) *
        expf(-z * z);
    return x >= 0 ? y : 2.0f - y;
}

inline float SoftCoverage(float distance, float sigma) {
    return 0.5f * Erfc(distance / (sigma * 1.41421356f));
}

inline float FastAtan2(float y, float x) {
    const float ax = fabsf(x);
    const float ay = fabsf(y);
    const float mx = std::max(ax, ay);
    const float mn = std::min(ax, ay);
    const float a = mx > 0 ? mn / mx : 0.0f;
    const float s = a * a;
    float r = ((-0.0464964749f * s + 0.15931422f) * s - 0.327622764f) * s * a +
              a;
    if (ay > ax) {
        r = 1.57079637f - r;
    }
    if (x < 0) {
        r = 3.14159274f - r;
    }
    return y < 0 ? -r : r;
}

template <typename DistanceFn, typename ColorFn>
void FillShape(Surface& s,
               float x0,
               float y0,
               float x1,
               float y1,
               DistanceFn distance,
               ColorFn color) {
    const int ix0 = std::max(0, static_cast<int>(floorf(x0)));
    const int iy0 = std::max(0, static_cast<int>(floorf(y0)));
    const int ix1 = std::min(s.Width(), static_cast<int>(ceilf(x1)));
    const int iy1 = std::min(s.Height(), static_cast<int>(ceilf(y1)));
    for (int y = iy0; y < iy1; y++) {
        uint32_t* row = s.Row(y);
        const float py = y + 0.5f;
        for (int x = ix0; x < ix1; x++) {
            const float px = x + 0.5f;
            const float coverage = Clamp01(0.5f - distance(px, py));
            if (coverage > 0.0f) {
                BlendColor(row[x], color(px, py), coverage);
            }
        }
    }
}

void FillRoundRect(Surface& s,
                   float l,
                   float t,
                   float r,
                   float b,
                   float radius,
                   Color c) {
    FillShape(
        s, l - 1, t - 1, r + 1, b + 1,
        [&](float x, float y) { return SdRoundRect(x, y, l, t, r, b, radius); },
        [&](float, float) { return c; });
}

void FillRoundRectGradient(Surface& s,
                           float l,
                           float t,
                           float r,
                           float b,
                           float radius,
                           Color top,
                           Color bottom) {
    const float height = std::max(1.0f, b - t);
    FillShape(
        s, l - 1, t - 1, r + 1, b + 1,
        [&](float x, float y) { return SdRoundRect(x, y, l, t, r, b, radius); },
        [&](float, float y) { return Mix(top, bottom, Clamp01((y - t) / height)); });
}

void StrokeRoundRect(Surface& s,
                     float l,
                     float t,
                     float r,
                     float b,
                     float radius,
                     float width,
                     Color c) {
    FillShape(
        s, l - width, t - width, r + width, b + width,
        [&](float x, float y) {
            return fabsf(SdRoundRect(x, y, l, t, r, b, radius)) - width * 0.5f;
        },
        [&](float, float) { return c; });
}

void StrokeRoundRectDashed(Surface& s,
                           float l,
                           float t,
                           float r,
                           float b,
                           float radius,
                           float width,
                           float dash,
                           Color c) {
    const float cx = (l + r) * 0.5f;
    const float cy = (t + b) * 0.5f;
    const float perimeter = 2.0f * ((r - l) + (b - t));
    const int dashes = std::max(4, static_cast<int>(perimeter / (dash * 2.0f)));
    FillShape(
        s, l - width, t - width, r + width, b + width,
        [&](float x, float y) {
            return fabsf(SdRoundRect(x, y, l, t, r, b, radius)) - width * 0.5f;
        },
        [&](float x, float y) {
            const float angle = FastAtan2(y - cy, x - cx) / (2.0f * kPi) + 0.5f;
            const float phase = angle * dashes;
            return (phase - floorf(phase)) < 0.5f ? c : WithAlpha(c, 0.0f);
        });
}

void StrokeCircle(Surface& s,
                  float cx,
                  float cy,
                  float radius,
                  float width,
                  Color c) {
    FillShape(
        s, cx - radius - width, cy - radius - width, cx + radius + width,
        cy + radius + width,
        [&](float x, float y) {
            return fabsf(sqrtf((x - cx) * (x - cx) + (y - cy) * (y - cy)) -
                         radius) -
                   width * 0.5f;
        },
        [&](float, float) { return c; });
}

void StrokeLine(Surface& s, Vec2 a, Vec2 b, float width, Color c) {
    const float half = width * 0.5f;
    FillShape(
        s, std::min(a.x, b.x) - width, std::min(a.y, b.y) - width,
        std::max(a.x, b.x) + width, std::max(a.y, b.y) + width,
        [&](float x, float y) { return SdSegment({x, y}, a, b) - half; },
        [&](float, float) { return c; });
}

void FillPolygon(Surface& s, const Vec2* points, int count, float round, Color c) {
    float x0 = points[0].x, y0 = points[0].y, x1 = x0, y1 = y0;
    for (int i = 1; i < count; i++) {
        x0 = std::min(x0, points[i].x);
        y0 = std::min(y0, points[i].y);
        x1 = std::max(x1, points[i].x);
        y1 = std::max(y1, points[i].y);
    }
    FillShape(
        s, x0 - round - 1, y0 - round - 1, x1 + round + 1, y1 + round + 1,
        [&](float x, float y) {
            return SdPolygon(points, count, {x, y}) - round;
        },
        [&](float, float) { return c; });
}

void DrawShadow(Surface& s,
                float l,
                float t,
                float r,
                float b,
                float radius,
                float sigma,
                Color c) {
    const float reach = sigma * 3.0f;
    const int ix0 = std::max(0, static_cast<int>(floorf(l - reach)));
    const int iy0 = std::max(0, static_cast<int>(floorf(t - reach)));
    const int ix1 = std::min(s.Width(), static_cast<int>(ceilf(r + reach)));
    const int iy1 = std::min(s.Height(), static_cast<int>(ceilf(b + reach)));
    for (int y = iy0; y < iy1; y++) {
        uint32_t* row = s.Row(y);
        for (int x = ix0; x < ix1; x++) {
            const float d = SdRoundRect(x + 0.5f, y + 0.5f, l, t, r, b, radius);
            const float coverage = SoftCoverage(d, sigma);
            if (coverage > 0.002f) {
                BlendColor(row[x], c, coverage);
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// The Gemini sparkle

const Vec2* SparklePolygon(int* count) {
    constexpr int kPoints = 64;
    struct Shape {
        Vec2 points[kPoints];
        Shape() {
            const float exponent = 2.0f / 0.56f;
            for (int i = 0; i < kPoints; i++) {
                const float t = 2.0f * kPi * i / kPoints;
                const float c = cosf(t);
                const float s = sinf(t);
                points[i] = {copysignf(powf(fabsf(c), exponent), c),
                             copysignf(powf(fabsf(s), exponent), s)};
            }
        }
    };
    static const Shape shape;
    *count = kPoints;
    return shape.points;
}

inline float SdSparkle(Vec2 p, float cx, float cy, float radius, float angle) {
    struct Quadrant {
        Vec2 points[16];
        Vec2 edges[16];
        float inverseLength[16];
        Quadrant() {
            int count;
            const Vec2* polygon = SparklePolygon(&count);
            for (int i = 0; i < 16; i++) {
                points[i] = polygon[i];
                edges[i] = {polygon[i + 1].x - polygon[i].x,
                             polygon[i + 1].y - polygon[i].y};
                inverseLength[i] = 1.0f /
                    (edges[i].x * edges[i].x + edges[i].y * edges[i].y);
            }
        }
    };
    static const Quadrant quadrant;
    const float c = cosf(-angle);
    const float s = sinf(-angle);
    const float x = (p.x - cx) / radius;
    const float y = (p.y - cy) / radius;
    const Vec2 q{fabsf(x * c - y * s), fabsf(x * s + y * c)};
    float distanceSq = 1e9f;
    bool inside = false;
    for (int i = 0; i < 16; i++) {
        const Vec2 a = quadrant.points[i];
        const Vec2 e = quadrant.edges[i];
        const Vec2 w{q.x - a.x, q.y - a.y};
        const float t = Clamp01((w.x * e.x + w.y * e.y) * quadrant.inverseLength[i]);
        const Vec2 d{w.x - e.x * t, w.y - e.y * t};
        distanceSq = std::min(distanceSq, d.x * d.x + d.y * d.y);
        if (q.y >= a.y && q.y < a.y + e.y && e.x * w.y > e.y * w.x) {
            inside = true;
        }
    }
    return (inside ? -1.0f : 1.0f) * sqrtf(distanceSq) * radius;
}

void FillSparkleGradient(Surface& s,
                         float cx,
                         float cy,
                         float radius,
                         float angle,
                         float phase) {
    FillShape(
        s, cx - radius - 1, cy - radius - 1, cx + radius + 1, cy + radius + 1,
        [&](float x, float y) {
            return SdSparkle({x, y}, cx, cy, radius, angle);
        },
        [&](float x, float y) {
            const Color color =
                g_glow.At(phase + 0.5f * (x - cx + y - cy) / (radius * 2.0f));
            const float d = sqrtf((x - cx) * (x - cx) + (y - cy) * (y - cy));
            return Mix(color, kWhite, 0.55f * Clamp01(1.0f - d / (radius * 0.5f)));
        });
}

////////////////////////////////////////////////////////////////////////////////
// Images

struct Image {
    int width = 0;
    int height = 0;
    std::vector<uint32_t> pixels;  // Opaque BGRA, top-down.

    bool Empty() const { return pixels.empty(); }
};

Image DownscaleImage(const Image& src, int maxSide) {
    if (src.Empty()) {
        return {};
    }
    const int longest = std::max(src.width, src.height);
    if (longest <= maxSide) {
        return src;
    }
    Image dst;
    dst.width = std::max(1, static_cast<int>(int64_t(src.width) * maxSide / longest));
    dst.height = std::max(1, static_cast<int>(int64_t(src.height) * maxSide / longest));
    dst.pixels.resize(static_cast<size_t>(dst.width) * dst.height);
    for (int y = 0; y < dst.height; y++) {
        const int sy0 = static_cast<int>(int64_t(y) * src.height / dst.height);
        const int sy1 = std::max(
            sy0 + 1, static_cast<int>(int64_t(y + 1) * src.height / dst.height));
        for (int x = 0; x < dst.width; x++) {
            const int sx0 = static_cast<int>(int64_t(x) * src.width / dst.width);
            const int sx1 = std::max(
                sx0 + 1, static_cast<int>(int64_t(x + 1) * src.width / dst.width));
            uint32_t sumR = 0, sumG = 0, sumB = 0, count = 0;
            for (int sy = sy0; sy < sy1; sy++) {
                const uint32_t* row =
                    &src.pixels[static_cast<size_t>(sy) * src.width];
                for (int sx = sx0; sx < sx1; sx++) {
                    const uint32_t p = row[sx];
                    sumR += (p >> 16) & 0xFF;
                    sumG += (p >> 8) & 0xFF;
                    sumB += p & 0xFF;
                    count++;
                }
            }
            dst.pixels[static_cast<size_t>(y) * dst.width + x] =
                0xFF000000 | ((sumR / count) << 16) | ((sumG / count) << 8) |
                (sumB / count);
        }
    }
    return dst;
}

void DrawImageRounded(Surface& s,
                      const Image& image,
                      float l,
                      float t,
                      float r,
                      float b,
                      float radius,
                      Color letterbox) {
    if (image.Empty()) {
        return;
    }
    const float aspect = static_cast<float>(image.width) / image.height;
    const float boxAspect = (r - l) / (b - t);
    if (aspect > boxAspect * 2.0f || aspect < boxAspect * 0.5f) {
        FillRoundRect(s, l, t, r, b, radius, letterbox);
        const float scale = std::min((r - l) / image.width, (b - t) / image.height);
        const float w = image.width * scale;
        const float h = image.height * scale;
        const float x = l + ((r - l) - w) * 0.5f;
        const float y = t + ((b - t) - h) * 0.5f;
        l = x;
        t = y;
        r = x + w;
        b = y + h;
        radius = std::min(radius * 0.35f, std::min(w, h) * 0.5f);
    }
    const float scale = std::max((r - l) / image.width, (b - t) / image.height);
    const float sourceX = (image.width - (r - l) / scale) * 0.5f;
    const float sourceY = (image.height - (b - t) / scale) * 0.5f;
    auto sample = [&](float u, float v) {
        u = std::clamp(u, 0.0f, image.width - 1.0f);
        v = std::clamp(v, 0.0f, image.height - 1.0f);
        const int x0 = static_cast<int>(u);
        const int y0 = static_cast<int>(v);
        const int x1 = std::min(x0 + 1, image.width - 1);
        const int y1 = std::min(y0 + 1, image.height - 1);
        const float fx = u - x0;
        const float fy = v - y0;
        auto px = [&](int x, int y) {
            return image.pixels[static_cast<size_t>(y) * image.width + x];
        };
        auto channel = [&](int shift) {
            const float top = ((px(x0, y0) >> shift) & 0xFF) * (1 - fx) +
                              ((px(x1, y0) >> shift) & 0xFF) * fx;
            const float bottom = ((px(x0, y1) >> shift) & 0xFF) * (1 - fx) +
                                 ((px(x1, y1) >> shift) & 0xFF) * fx;
            return (top * (1 - fy) + bottom * fy) / 255.0f;
        };
        return Color{channel(16), channel(8), channel(0), 1.0f};
    };
    FillShape(
        s, l, t, r, b,
        [&](float x, float y) { return SdRoundRect(x, y, l, t, r, b, radius); },
        [&](float x, float y) {
            return sample(sourceX + (x - l) / scale - 0.5f,
                          sourceY + (y - t) / scale - 0.5f);
        });
}

////////////////////////////////////////////////////////////////////////////////
// Text

constexpr int kTextOversample = 4;
constexpr size_t kMaxSmoothBlock = 1000;

bool HasCjk(const wchar_t* text, size_t length) {
    return std::any_of(text, text + length, [](wchar_t c) {
        return (c >= 0x2E80 && c <= 0x9FFF) || (c >= 0xD840 && c <= 0xD87F) ||
               (c >= 0xF900 && c <= 0xFAFF) || (c >= 0xFF00 && c <= 0xFFEF);
    });
}

bool HasRtl(const wchar_t* text, size_t length) {
    return std::any_of(text, text + length, [](wchar_t c) {
        return (c >= 0x0590 && c <= 0x08FF) || (c >= 0xFB1D && c <= 0xFDFF) ||
               (c >= 0xFE70 && c <= 0xFEFF);
    });
}

////////////////////////////////////////////////////////////////////////////////
// Emoji

constexpr GUID kIidID2D1Factory = {
    0x06152247, 0x6f50, 0x465a, {0x92, 0x45, 0x11, 0x8b, 0xfd, 0x3b, 0x60, 0x07}};
constexpr GUID kIidIDWriteFactory = {
    0xb859ee5a, 0xd838, 0x4b5b, {0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48}};

struct CodeRange {
    uint32_t first;
    uint32_t last;
};

constexpr CodeRange kEmojiRanges[] = {
    {0x231A, 0x231B},   {0x23E9, 0x23EC},   {0x23F0, 0x23F0},   {0x23F3, 0x23F3},
    {0x25FD, 0x25FE},   {0x2614, 0x2615},   {0x2648, 0x2653},   {0x267F, 0x267F},
    {0x2693, 0x2693},   {0x26A1, 0x26A1},   {0x26AA, 0x26AB},   {0x26BD, 0x26BE},
    {0x26C4, 0x26C5},   {0x26CE, 0x26CE},   {0x26D4, 0x26D4},   {0x26EA, 0x26EA},
    {0x26F2, 0x26F3},   {0x26F5, 0x26F5},   {0x26FA, 0x26FA},   {0x26FD, 0x26FD},
    {0x2705, 0x2705},   {0x270A, 0x270B},   {0x2728, 0x2728},   {0x274C, 0x274C},
    {0x274E, 0x274E},   {0x2753, 0x2755},   {0x2757, 0x2757},   {0x2795, 0x2797},
    {0x27B0, 0x27B0},   {0x27BF, 0x27BF},   {0x2B1B, 0x2B1C},   {0x2B50, 0x2B50},
    {0x2B55, 0x2B55},   {0x1F004, 0x1F004}, {0x1F0CF, 0x1F0CF}, {0x1F18E, 0x1F18E},
    {0x1F191, 0x1F19A}, {0x1F201, 0x1F201}, {0x1F21A, 0x1F21A}, {0x1F22F, 0x1F22F},
    {0x1F232, 0x1F236}, {0x1F238, 0x1F23A}, {0x1F250, 0x1F251}, {0x1F300, 0x1F9FF},
    {0x1FA70, 0x1FAFF}};

bool IsEmojiCode(uint32_t code) {
    return std::any_of(std::begin(kEmojiRanges), std::end(kEmojiRanges),
                       [code](const CodeRange& range) {
                           return code >= range.first && code <= range.last;
                       });
}

size_t EmojiElementEnd(const wchar_t* text, size_t length, size_t start, bool afterJoiner) {
    const wchar_t unit = text[start];
    size_t end = start + 1;
    if ((unit >= L'0' && unit <= L'9') || unit == L'#' || unit == L'*') {
        if (end < length && text[end] == 0xFE0F) {
            end++;
        }
        return end < length && text[end] == 0x20E3 ? end + 1 : start;
    }
    uint32_t code = unit;
    if (IS_HIGH_SURROGATE(unit) && end < length && IS_LOW_SURROGATE(text[end])) {
        code = 0x10000 + ((unit - 0xD800u) << 10) + (text[end] - 0xDC00u);
        end++;
    }
    if (code >= 0x1F1E6 && code <= 0x1F1FF) {
        return start;
    }
    bool emoji = (afterJoiner && code >= 0x2190) || IsEmojiCode(code);
    if (end < length && text[end] == 0xFE0E) {
        return start;
    }
    if (end < length && text[end] == 0xFE0F) {
        emoji = emoji || code == 0xA9 || code == 0xAE || code >= 0x203C;
        end++;
    }
    if (!emoji) {
        return start;
    }
    if (end + 1 < length && text[end] == 0xD83C && text[end + 1] >= 0xDFFB &&
        text[end + 1] <= 0xDFFF) {
        end += 2;
    }
    while (code == 0x1F3F4 && end + 1 < length && text[end] == 0xDB40 &&
           text[end + 1] >= 0xDC20 && text[end + 1] <= 0xDC7F) {
        end += 2;
    }
    return end;
}

size_t EmojiLength(const wchar_t* text, size_t length) {
    if (length == 0) {
        return 0;
    }
    const wchar_t unit = text[0];
    const bool keycap = (unit >= L'0' && unit <= L'9') || unit == L'#' || unit == L'*';
    if (!keycap && unit != 0xA9 && unit != 0xAE && unit < 0x203C) {
        return 0;
    }
    size_t end = EmojiElementEnd(text, length, 0, false);
    while (end > 0 && end + 1 < length && text[end] == 0x200D) {
        const size_t next = EmojiElementEnd(text, length, end + 1, true);
        if (next == end + 1) {
            break;
        }
        end = next;
    }
    return end;
}

size_t CharLength(const wchar_t* text, size_t length) {
    if (const size_t emoji = EmojiLength(text, length)) {
        return emoji;
    }
    return length > 1 && IS_HIGH_SURROGATE(text[0]) && IS_LOW_SURROGATE(text[1]) ? 2 : 1;
}

std::wstring CutAtCharacter(const std::wstring& text, size_t limit) {
    size_t end = 0;
    while (end < text.size()) {
        const size_t next = end + CharLength(text.c_str() + end, text.size() - end);
        if (next > limit) {
            break;
        }
        end = next;
    }
    return text.substr(0, end);
}

struct EmojiGlyph {
    int width = 0;
    int height = 0;
    int left = 0;
    int baseline = 0;
    int advance = 0;
    bool mono = false;
    std::vector<uint32_t> pixels;
};

class EmojiRenderer {
  public:
    std::shared_ptr<const EmojiGlyph> Get(const wchar_t* text, size_t length, int px) {
        px = std::clamp(px, 6, 300);
        const std::wstring key(text, length);
        for (const Entry& entry : cache_) {
            if (entry.px == px && entry.text == key) {
                return entry.glyph;
            }
        }
        std::shared_ptr<const EmojiGlyph> glyph = Render(key, px);
        if (cache_.size() >= 256) {
            cache_.clear();
        }
        cache_.push_back({key, px, glyph});
        return glyph;
    }

    void Clear() {
        cache_.clear();
        brush_.Reset();
        target_.Reset();
        dwrite_.Reset();
        d2d_.Reset();
        if (dc_) {
            DeleteDC(dc_);
            dc_ = nullptr;
        }
        failed_ = false;
    }

  private:
    struct Entry {
        std::wstring text;
        int px;
        std::shared_ptr<const EmojiGlyph> glyph;
    };

    bool Create() {
        using CreateD2dFactory = HRESULT(WINAPI*)(D2D1_FACTORY_TYPE, REFIID,
                                                  const D2D1_FACTORY_OPTIONS*, void**);
        using CreateDWriteFactory = HRESULT(WINAPI*)(DWRITE_FACTORY_TYPE, REFIID, IUnknown**);
        if (!IsWindows81OrLater()) {
            return false;
        }
        const auto createD2d = GetProc<CreateD2dFactory>(L"d2d1.dll", "D2D1CreateFactory");
        const auto createDWrite =
            GetProc<CreateDWriteFactory>(L"dwrite.dll", "DWriteCreateFactory");
        dc_ = CreateCompatibleDC(nullptr);
        if (!createD2d || !createDWrite || !dc_ ||
            FAILED(createD2d(D2D1_FACTORY_TYPE_SINGLE_THREADED, kIidID2D1Factory, nullptr,
                             d2d_.PutVoid())) ||
            FAILED(createDWrite(DWRITE_FACTORY_TYPE_SHARED, kIidIDWriteFactory,
                                reinterpret_cast<IUnknown**>(dwrite_.Put())))) {
            return false;
        }
        const D2D1_RENDER_TARGET_PROPERTIES properties = {
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
            96.0f,
            96.0f,
            D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE,
            D2D1_FEATURE_LEVEL_DEFAULT};
        const D2D1_COLOR_F white = {1.0f, 1.0f, 1.0f, 1.0f};
        return SUCCEEDED(d2d_->CreateDCRenderTarget(&properties, target_.Put())) &&
               SUCCEEDED(target_->CreateSolidColorBrush(white, brush_.Put()));
    }

    std::shared_ptr<const EmojiGlyph> Render(const std::wstring& text, int px) {
        if (!target_ && !failed_) {
            failed_ = !Create();
        }
        if (failed_) {
            return nullptr;
        }
        ComPtr<IDWriteTextFormat> format;
        ComPtr<IDWriteTextLayout> layout;
        if (FAILED(dwrite_->CreateTextFormat(L"Segoe UI Emoji", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                                             DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                             static_cast<float>(px), L"en-us", format.Put()))) {
            return nullptr;
        }
        format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        if (FAILED(dwrite_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                             format.Get(), 4096.0f, 4096.0f, layout.Put()))) {
            return nullptr;
        }
        DWRITE_TEXT_METRICS metrics{};
        DWRITE_LINE_METRICS line{};
        UINT32 lines = 1;
        layout->GetMetrics(&metrics);
        layout->GetLineMetrics(&line, 1, &lines);
        const int pad = std::max(2, px / 6);
        auto glyph = std::make_shared<EmojiGlyph>();
        glyph->advance = static_cast<int>(std::lround(metrics.widthIncludingTrailingWhitespace));
        glyph->left = pad;
        glyph->baseline = pad + static_cast<int>(std::lround(line.baseline > 0 ? line.baseline
                                                                                 : metrics.height * 0.8f));
        glyph->width = static_cast<int>(std::ceil(metrics.widthIncludingTrailingWhitespace)) + 2 * pad;
        glyph->height = static_cast<int>(std::ceil(metrics.height)) + 2 * pad;
        if (glyph->advance <= 0 || glyph->width > 2048 || glyph->height > 2048) {
            return nullptr;
        }

        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = glyph->width;
        info.bmiHeader.biHeight = -glyph->height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP bitmap = CreateDIBSection(dc_, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bitmap || !bits) {
            if (bitmap) {
                DeleteObject(bitmap);
            }
            return nullptr;
        }
        HGDIOBJ old = SelectObject(dc_, bitmap);
        const RECT area{0, 0, glyph->width, glyph->height};
        const D2D1_COLOR_F clear = {0.0f, 0.0f, 0.0f, 0.0f};
        bool drawn = SUCCEEDED(target_->BindDC(dc_, &area));
        if (drawn) {
            target_->BeginDraw();
            target_->Clear(clear);
            target_->DrawTextLayout({static_cast<float>(pad), static_cast<float>(pad)},
                                    layout.Get(), brush_.Get(),
                                    D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            drawn = SUCCEEDED(target_->EndDraw());
        }
        GdiFlush();
        if (drawn) {
            const uint32_t* source = static_cast<const uint32_t*>(bits);
            glyph->pixels.assign(source, source + static_cast<size_t>(glyph->width) * glyph->height);
            glyph->mono = std::all_of(glyph->pixels.begin(), glyph->pixels.end(), [](uint32_t p) {
                const int alpha = static_cast<int>(p >> 24);
                return std::abs(static_cast<int>((p >> 16) & 0xFF) - alpha) <= 2 &&
                       std::abs(static_cast<int>((p >> 8) & 0xFF) - alpha) <= 2 &&
                       std::abs(static_cast<int>(p & 0xFF) - alpha) <= 2;
            });
        } else {
            failed_ = true;
        }
        SelectObject(dc_, old);
        DeleteObject(bitmap);
        return drawn ? glyph : nullptr;
    }

    std::vector<Entry> cache_;
    ComPtr<ID2D1Factory> d2d_;
    ComPtr<IDWriteFactory> dwrite_;
    ComPtr<ID2D1DCRenderTarget> target_;
    ComPtr<ID2D1SolidColorBrush> brush_;
    HDC dc_ = nullptr;
    bool failed_ = false;
};

EmojiRenderer g_emoji;

struct EmojiRun {
    size_t start;
    size_t length;
    std::shared_ptr<const EmojiGlyph> glyph;
};

std::vector<EmojiRun> FindEmoji(HFONT font, const wchar_t* text, size_t length) {
    std::vector<EmojiRun> runs;
    int px = 0;
    for (size_t i = 0; i < length;) {
        const size_t count = EmojiLength(text + i, length - i);
        if (count == 0) {
            i++;
            continue;
        }
        if (px == 0) {
            LOGFONTW info{};
            px = GetObjectW(font, sizeof(info), &info) ? std::abs(static_cast<int>(info.lfHeight)) : -1;
        }
        if (px > 0) {
            if (auto glyph = g_emoji.Get(text + i, count, px)) {
                runs.push_back({i, count, std::move(glyph)});
            }
        }
        i += count;
    }
    if (!runs.empty() && HasRtl(text, length)) {
        runs.clear();
    }
    return runs;
}

////////////////////////////////////////////////////////////////////////////////
// Text rendering

class FontCache {
  public:
    void Init() {
        static const PCWSTR kUiFaces[] = {L"Segoe UI Variable Text",
                                          L"Segoe UI", L"Tahoma"};
        static const PCWSTR kMonoFaces[] = {L"Cascadia Mono", L"Consolas",
                                            L"Courier New"};
        static const PCWSTR kIconFaces[] = {L"Segoe Fluent Icons",
                                            L"Segoe MDL2 Assets"};
        face_ = PickFace(kUiFaces, ARRAYSIZE(kUiFaces), true);
        const std::wstring semibold = face_ + L" Semibold";
        const PCWSTR kSemiboldFaces[] = {semibold.c_str()};
        semiboldFace_ = PickFace(kSemiboldFaces, ARRAYSIZE(kSemiboldFaces), false);
        monoFace_ = PickFace(kMonoFaces, ARRAYSIZE(kMonoFaces), true);
        iconFace_ = PickFace(kIconFaces, ARRAYSIZE(kIconFaces), false);
        iconGlyphs_.clear();
    }

    HFONT Get(int px, int weight, bool mono = false, bool italic = false) {
        return Find(px, weight, mono ? 1 : 0, italic);
    }

    HFONT Icons(int px) {
        return iconFace_.empty() ? nullptr : Find(px, FW_NORMAL, 2);
    }

    bool HasIcon(wchar_t glyph) {
        if (iconFace_.empty()) {
            return false;
        }
        for (const auto& known : iconGlyphs_) {
            if (known.first == glyph) {
                return known.second;
            }
        }
        bool has = false;
        if (HDC dc = CreateCompatibleDC(nullptr)) {
            HGDIOBJ old = SelectObject(dc, Icons(16));
            WORD index = 0xFFFF;
            has = GetGlyphIndicesW(dc, &glyph, 1, &index,
                                   GGI_MARK_NONEXISTING_GLYPHS) != GDI_ERROR &&
                  index != 0xFFFF;
            SelectObject(dc, old);
            DeleteDC(dc);
        }
        iconGlyphs_.push_back({glyph, has});
        return has;
    }

    HFONT Hinted(HFONT font) {
        for (const Entry& entry : entries_) {
            if (entry.font == font && entry.kind == 0) {
                return Find(entry.px, entry.weight, 3, entry.italic);
            }
        }
        return font;
    }

    HFONT Fine(HFONT font) {
        for (const auto& known : fine_) {
            if (known.first == font) {
                return known.second;
            }
        }
        LOGFONTW lf{};
        HFONT fine = nullptr;
        const bool hinted = std::any_of(entries_.begin(), entries_.end(), [font](const Entry& e) {
            return e.font == font && e.kind != 0;
        });
        if (!hinted && GetObjectW(font, sizeof(lf), &lf)) {
            TEXTMETRICW metrics{};
            if (HDC dc = CreateCompatibleDC(nullptr)) {
                HGDIOBJ old = SelectObject(dc, font);
                GetTextMetricsW(dc, &metrics);
                SelectObject(dc, old);
                DeleteDC(dc);
            }
            if (metrics.tmHeight > 0) {
                lf.lfHeight = metrics.tmHeight * kTextOversample;
                lf.lfWidth = 0;
                fine = CreateFontIndirectW(&lf);
            }
        }
        fine_.push_back({font, fine});
        return fine;
    }

    void Clear() {
        for (const Entry& entry : entries_) {
            DeleteObject(entry.font);
        }
        entries_.clear();
        for (const auto& known : fine_) {
            if (known.second) {
                DeleteObject(known.second);
            }
        }
        fine_.clear();
    }

  private:
    struct Entry {
        int px;
        int weight;
        int kind;  // 0 = text, 1 = monospace, 2 = icons, 3 = hinted text.
        HFONT font;
        bool italic;
    };

    HFONT Find(int px, int weight, int kind, bool italic = false) {
        px = std::max(px, 6);
        for (const Entry& entry : entries_) {
            if (entry.px == px && entry.weight == weight && entry.kind == kind &&
                entry.italic == italic) {
                return entry.font;
            }
        }
        const std::wstring& face =
            kind == 2   ? iconFace_
            : kind == 1 ? monoFace_
            : kind == 0 && weight == FW_SEMIBOLD && !semiboldFace_.empty() ? semiboldFace_
                                                                           : face_;
        HFONT font = CreateFontW(-px, 0, 0, 0, weight, italic, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_TT_PRECIS,
                                 CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                                 DEFAULT_PITCH | FF_DONTCARE, face.c_str());
        if (font) {
            entries_.push_back({px, weight, kind, font, italic});
        }
        return font ? font : static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    }

    static int CALLBACK EnumFontProc(const LOGFONTW*,
                                     const TEXTMETRICW*,
                                     DWORD,
                                     LPARAM param) {
        *reinterpret_cast<bool*>(param) = true;
        return 0;
    }

    static std::wstring PickFace(const PCWSTR* faces, size_t count, bool fallbackToLast) {
        HDC dc = GetDC(nullptr);
        for (size_t i = 0; i < count; i++) {
            LOGFONTW lf{};
            lf.lfCharSet = DEFAULT_CHARSET;
            wcsncpy_s(lf.lfFaceName, faces[i], _TRUNCATE);
            bool found = false;
            EnumFontFamiliesExW(dc, &lf, EnumFontProc,
                                reinterpret_cast<LPARAM>(&found), 0);
            if (found) {
                ReleaseDC(nullptr, dc);
                return faces[i];
            }
        }
        ReleaseDC(nullptr, dc);
        return fallbackToLast ? faces[count - 1] : L"";
    }

    std::vector<Entry> entries_;
    std::vector<std::pair<wchar_t, bool>> iconGlyphs_;  // Which glyphs exist.
    std::vector<std::pair<HFONT, HFONT>> fine_;
    std::wstring face_ = L"Segoe UI";
    std::wstring semiboldFace_;
    std::wstring monoFace_ = L"Consolas";
    std::wstring iconFace_;
};

FontCache g_fonts;

struct WrappedTextLine {
    size_t start;
    size_t length;
    std::vector<int> extents;
};

class TextPainter {
  public:
    SIZE Measure(HFONT font, const std::wstring& text, int maxWidth, UINT flags) {
        if ((flags & DT_WORDBREAK) && !FindEmoji(font, text.c_str(), text.size()).empty()) {
            int width = 0;
            const std::vector<WrappedTextLine> lines = Wrap(font, text, std::max(maxWidth, 1));
            for (const WrappedTextLine& line : lines) {
                width = std::max(width, line.extents.empty() ? 0 : line.extents.back());
            }
            return {width, static_cast<LONG>(lines.size()) *
                               Measure(font, L"Mg", 1, DT_SINGLELINE).cy};
        }
        EnsureMeasureDc();
        const int k = Oversample(font, text.c_str(), text.size(), flags);
        HGDIOBJ old = SelectObject(measureDc_, font);
        RECT rc{0, 0, std::max(maxWidth, 1) * k, 0};
        DrawTextW(measureDc_, text.empty() ? L" " : text.c_str(),
                  text.empty() ? 1 : static_cast<int>(text.size()), &rc,
                  flags | DT_CALCRECT | DT_NOPREFIX | ReadingOrder(text));
        SelectObject(measureDc_, old);
        return {(rc.right - rc.left + k - 1) / k, (rc.bottom - rc.top) / k};
    }

    int Width(HFONT font, const wchar_t* text, int length) {
        if (length <= 0) {
            return 0;
        }
        if (!FindEmoji(font, text, length).empty()) {
            std::vector<int> extents;
            Extents(font, std::wstring(text, length), extents);
            return extents.back();
        }
        EnsureMeasureDc();
        const int k = Oversample(font, text, length);
        HGDIOBJ old = SelectObject(measureDc_, font);
        SIZE size{};
        GetTextExtentPoint32W(measureDc_, text, length, &size);
        SelectObject(measureDc_, old);
        return (size.cx + k - 1) / k;
    }

    void Extents(HFONT font, const std::wstring& text, std::vector<int>& out) {
        out.assign(text.size(), 0);
        if (text.empty()) {
            return;
        }
        EnsureMeasureDc();
        const HFONT original = font;
        const int k = Oversample(font, text.c_str(), text.size());
        HGDIOBJ old = SelectObject(measureDc_, font);
        SIZE size{};
        GetTextExtentExPointW(measureDc_, text.c_str(),
                              static_cast<int>(text.size()), 0, nullptr,
                              out.data(), &size);
        SelectObject(measureDc_, old);
        for (int& extent : out) {
            extent = (extent + k - 1) / k;
        }
        const std::vector<EmojiRun> emoji = FindEmoji(original, text.c_str(), text.size());
        if (emoji.empty()) {
            return;
        }
        const std::vector<int> natural = out;
        int shift = 0;
        size_t done = 0;
        for (const EmojiRun& run : emoji) {
            for (size_t i = done; i < run.start; i++) {
                out[i] = natural[i] + shift;
            }
            const size_t last = run.start + run.length - 1;
            const int before = run.start ? natural[run.start - 1] : 0;
            for (size_t i = run.start; i <= last; i++) {
                out[i] = before + shift + run.glyph->advance;
            }
            shift += run.glyph->advance - (natural[last] - before);
            done = last + 1;
        }
        for (size_t i = done; i < out.size(); i++) {
            out[i] = natural[i] + shift;
        }
    }

    std::vector<WrappedTextLine> Wrap(HFONT font, const std::wstring& text, int width) {
        std::vector<WrappedTextLine> lines;
        size_t start = 0;
        while (start < text.size()) {
            const size_t newline = text.find(L'\n', start);
            const size_t end = newline == std::wstring::npos ? text.size() : newline;
            if (start == end) {
                lines.push_back({start, 0, {}});
                start++;
                continue;
            }
            std::vector<int> extents;
            Extents(font, text.substr(start, end - start), extents);
            size_t fit = 0;
            while (fit < extents.size() && extents[fit] <= std::max(width, 1)) {
                fit++;
            }
            if (fit < extents.size()) {
                if (fit > 0 && IS_HIGH_SURROGATE(text[start + fit - 1]) &&
                    IS_LOW_SURROGATE(text[start + fit])) {
                    fit--;
                }
                size_t word = fit;
                while (word > 0 && !iswspace(text[start + word - 1])) {
                    word--;
                }
                if (word > 0) {
                    fit = word;
                }
            }
            if (fit == 0) {
                fit = CharLength(text.c_str() + start, end - start);
            }
            fit = std::min(fit, end - start);
            extents.resize(fit);
            lines.push_back({start, fit, std::move(extents)});
            start += fit;
            if (start == end && newline != std::wstring::npos) {
                start++;
            }
        }
        return lines;
    }

    void Draw(Surface& dst,
              HFONT font,
              const std::wstring& text,
              RECT layout,
              RECT clip,
              UINT flags,
              Color color,
              bool subpixel = true) {
        if (DrawEmoji(dst, font, text, layout, clip, flags, color, subpixel)) {
            return;
        }
        RECT bounds{0, 0, dst.Width(), dst.Height()};
        IntersectRect(&clip, &clip, &bounds);
        IntersectRect(&clip, &clip, &layout);
        const int w = clip.right - clip.left;
        const int h = clip.bottom - clip.top;
        HFONT chosen = font;
        const int k = subpixel ? Oversample(chosen, text.c_str(), text.size(), flags) : 1;
        if (w <= 0 || h <= 0 || text.empty() || !mask_.Resize(w * k, h * k)) {
            return;
        }
        HDC dc = mask_.Dc();
        HGDIOBJ old = SelectObject(dc, font);
        TEXTMETRICW one{};
        GetTextMetricsW(dc, &one);
        SelectObject(dc, chosen);
        SetTextColor(dc, RGB(255, 255, 255));
        SetBkMode(dc, TRANSPARENT);
        OffsetRect(&layout, -clip.left, -clip.top);
        if (k > 1) {
            TEXTMETRICW used{};
            GetTextMetricsW(dc, &used);
            LONG top = layout.top;
            if (flags & DT_VCENTER) {
                top += (layout.bottom - layout.top - one.tmHeight) / 2;
                flags &= ~static_cast<UINT>(DT_VCENTER);
            }
            const LONG y = (top + one.tmAscent) * k - used.tmAscent;
            layout = {layout.left * k, y, layout.right * k, y + (layout.bottom - top) * k};
            flags |= DT_NOCLIP;
        }
        DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &layout,
                  flags | DT_NOPREFIX | ReadingOrder(text));
        SelectObject(dc, old);
        GdiFlush();

        const float luminance = color.r * 0.3f + color.g * 0.59f + color.b * 0.11f;
        const float gamma = k > 1 ? (luminance < 0.5f ? 0.62f : 0.72f)
                                  : (luminance < 0.5f ? 0.8f : 1.0f);
        float lut[256];
        for (int i = 0; i < 256; i++) {
            lut[i] = powf(i / 255.0f, gamma);
        }
        for (int y = 0; y < h; y++) {
            const uint32_t* src[kTextOversample];
            for (int j = 0; j < k; j++) {
                src[j] = mask_.Row(y * k + j);
            }
            uint32_t* row = dst.Row(clip.top + y) + clip.left;
            for (int x = 0; x < w; x++) {
                uint32_t m = 0;
                for (int j = 0; j < k; j++) {
                    for (int i = 0; i < k; i++) {
                        m += src[j][x * k + i] & 0xFF;
                    }
                }
                m = (m + k * k / 2) / (k * k);
                if (m) {
                    BlendColor(row[x], color, lut[m]);
                }
            }
        }
        if (w * h * k * k > 1 << 20) {
            mask_.Reset();
        }
    }

    void Draw(Surface& dst,
              HFONT font,
              const std::wstring& text,
              RECT layout,
              UINT flags,
              Color color) {
        Draw(dst, font, text, layout, layout, flags, color);
    }

    ~TextPainter() {
        if (measureDc_) {
            DeleteDC(measureDc_);
        }
    }

  private:
    static int Oversample(HFONT& font, const wchar_t* text, size_t length, UINT flags = 0) {
        if (HasCjk(text, length) || (flags & DT_WORDBREAK && length > kMaxSmoothBlock)) {
            font = g_fonts.Hinted(font);
        } else if (const HFONT fine = g_fonts.Fine(font)) {
            font = fine;
            return kTextOversample;
        }
        return 1;
    }

    static UINT ReadingOrder(const std::wstring& text) {
        return UiIsRtl() && StartsWithRtl(text) ? DT_RTLREADING : 0;
    }

    static void DrawEmojiGlyph(Surface& dst,
                               const EmojiGlyph& glyph,
                               int x,
                               int y,
                               RECT clip,
                               Color color) {
        const RECT bounds{0, 0, dst.Width(), dst.Height()};
        RECT box{x, y, x + glyph.width, y + glyph.height};
        if (!IntersectRect(&clip, &clip, &bounds) || !IntersectRect(&box, &box, &clip)) {
            return;
        }
        for (int row = box.top; row < box.bottom; row++) {
            const uint32_t* source = glyph.pixels.data() + static_cast<size_t>(row - y) * glyph.width;
            uint32_t* target = dst.Row(row);
            for (int column = box.left; column < box.right; column++) {
                const uint32_t pixel = source[column - x];
                if (glyph.mono) {
                    BlendColor(target[column], color, (pixel >> 24) / 255.0f);
                } else {
                    BlendOver(target[column], pixel);
                }
            }
        }
    }

    bool DrawEmoji(Surface& dst,
                   HFONT font,
                   const std::wstring& text,
                   RECT layout,
                   RECT clip,
                   UINT flags,
                   Color color,
                   bool subpixel) {
        if (text.empty() || (flags & DT_END_ELLIPSIS)) {
            return false;
        }
        const std::vector<EmojiRun> emoji = FindEmoji(font, text.c_str(), text.size());
        if (emoji.empty()) {
            return false;
        }
        IntersectRect(&clip, &clip, &layout);
        if (flags & DT_WORDBREAK) {
            const int pitch = Measure(font, L"Mg", 1, DT_SINGLELINE).cy;
            const std::vector<WrappedTextLine> lines = Wrap(font, text, layout.right - layout.left);
            for (size_t row = 0; row < lines.size(); row++) {
                RECT rc = layout;
                rc.top += static_cast<LONG>(row) * pitch;
                rc.bottom = rc.top + pitch;
                Draw(dst, font, text.substr(lines[row].start, lines[row].length), rc, clip,
                     (flags & ~static_cast<UINT>(DT_WORDBREAK)) | DT_SINGLELINE, color, subpixel);
            }
            return true;
        }
        std::vector<int> extents;
        Extents(font, text, extents);
        HGDIOBJ old = SelectObject(measureDc_, font);
        TEXTMETRICW metrics{};
        GetTextMetricsW(measureDc_, &metrics);
        SelectObject(measureDc_, old);
        int x = layout.left;
        if (flags & DT_CENTER) {
            x += (layout.right - layout.left - extents.back()) / 2;
        } else if (flags & DT_RIGHT) {
            x = layout.right - extents.back();
        }
        const int top = layout.top + (flags & DT_VCENTER
                                          ? (layout.bottom - layout.top - metrics.tmHeight) / 2
                                          : 0);
        const UINT plainFlags = (flags & ~static_cast<UINT>(DT_CENTER | DT_RIGHT)) | DT_LEFT;
        size_t plain = 0;
        auto drawPlain = [&](size_t end) {
            if (end > plain) {
                RECT rc = layout;
                rc.left = x + (plain ? extents[plain - 1] : 0);
                Draw(dst, font, text.substr(plain, end - plain), rc, clip, plainFlags, color,
                     subpixel);
            }
        };
        for (const EmojiRun& run : emoji) {
            drawPlain(run.start);
            DrawEmojiGlyph(dst, *run.glyph,
                           x + (run.start ? extents[run.start - 1] : 0) - run.glyph->left,
                           top + metrics.tmAscent - run.glyph->baseline, clip, color);
            plain = run.start + run.length;
        }
        drawPlain(text.size());
        return true;
    }

    void EnsureMeasureDc() {
        if (!measureDc_) {
            measureDc_ = CreateCompatibleDC(nullptr);
        }
    }

    Surface mask_;
    HDC measureDc_ = nullptr;
};

////////////////////////////////////////////////////////////////////////////////
// Native formula layout. All glyphs and rules stay local and share a baseline.

struct MathGlyph {
    std::wstring text;
    HFONT font = nullptr;
    int x = 0, y = 0, width = 0, height = 0;
};
struct MathRule { float x1, y1, x2, y2, width; };
struct MathLayout {
    int width = 0, height = 0, baseline = 0;
    std::wstring plain;
    std::vector<MathGlyph> glyphs;
    std::vector<MathRule> rules;
    bool limits = false;
};

class MathFontCache {
  public:
    struct Font { HFONT handle; int ascent; int height; };
    Font Get(int px, int style = 0) {
        px = std::clamp(px, 7, 512);
        for (const Entry& entry : entries_)
            if (entry.px == px && entry.style == style) return entry.font;
        // Cambria Math exposes oversized GDI line metrics for extensible glyphs.
        // Cambria provides the same basic shapes with conventional line metrics.
        HFONT font = CreateFontW(-px, 0, 0, 0, style & 2 ? FW_SEMIBOLD : FW_NORMAL,
            style & 1, FALSE, FALSE, DEFAULT_CHARSET, OUT_TT_PRECIS,
            CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Cambria");
        if (!font) return {static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT)),px,px + 3};
        TEXTMETRICW metrics{};
        HDC dc = CreateCompatibleDC(nullptr);
        if (dc) {
            HGDIOBJ old = SelectObject(dc,font); GetTextMetricsW(dc,&metrics);
            SelectObject(dc,old); DeleteDC(dc);
        }
        Font result{font,metrics.tmAscent ? static_cast<int>(metrics.tmAscent) : px,
            metrics.tmHeight ? static_cast<int>(metrics.tmHeight) : px + 3};
        entries_.push_back({px,style,result});
        return result;
    }
    void Clear() {
        for (const Entry& entry : entries_) DeleteObject(entry.font.handle);
        entries_.clear();
    }
  private:
    struct Entry { int px; int style; Font font; };
    std::vector<Entry> entries_;
};

MathFontCache g_mathFonts;
void ClearMathFonts() { g_mathFonts.Clear(); }

namespace formula {

void Place(MathLayout& target,const MathLayout& box,int x,int y) {
    for (MathGlyph glyph : box.glyphs) {
        glyph.x += x; glyph.y += y; target.glyphs.push_back(std::move(glyph));
    }
    for (MathRule rule : box.rules) {
        rule.x1 += x; rule.x2 += x; rule.y1 += y; rule.y2 += y;
        target.rules.push_back(rule);
    }
}
MathLayout Text(TextPainter& painter,const std::wstring& text,int px,int style = 0) {
    if (text.empty()) return {};
    const auto font = g_mathFonts.Get(px,style);
    MathLayout result;
    result.width = painter.Width(font.handle,text.c_str(),static_cast<int>(text.size()));
    result.height = font.height; result.baseline = font.ascent; result.plain = text;
    result.glyphs.push_back({text,font.handle,0,0,result.width,result.height});
    return result;
}
MathLayout Row(const std::vector<MathLayout>& boxes) {
    MathLayout result;
    for (const auto& box : boxes) result.baseline = std::max(result.baseline,box.baseline);
    for (const auto& box : boxes) {
        const int top = result.baseline - box.baseline;
        Place(result,box,result.width,top);
        result.width += box.width; result.height = std::max(result.height,top + box.height);
        result.plain += box.plain;
    }
    return result;
}
MathLayout Space(int width,const std::wstring& plain = L" ") {
    MathLayout result; result.width = width; result.plain = plain; return result;
}
MathLayout Scripts(const MathLayout& base,const MathLayout& sup,
                   const MathLayout& sub,int px,bool centered = false) {
    if (!sup.height && !sub.height) return base;
    MathLayout result;
    const int gap = std::max(1,px / 12);
    if (centered) {
        result.width = std::max({base.width,sup.width,sub.width});
        const int top = sup.height ? sup.height + gap : 0;
        Place(result,sup,(result.width - sup.width) / 2,0);
        Place(result,base,(result.width - base.width) / 2,top);
        Place(result,sub,(result.width - sub.width) / 2,top + base.height + gap);
        result.baseline = top + base.baseline;
        result.height = top + base.height + (sub.height ? sub.height + gap : 0);
    } else {
        const int supTop = sup.height ? base.baseline - std::max(px * 3 / 5,sup.height * 2 / 3) - sup.baseline : 0;
        const int subTop = sub.height ? base.baseline + std::max(px / 3,2) - sub.baseline : 0;
        const int top = std::min({0,supTop,subTop});
        const int x = base.width + std::max(0,px / 20);
        Place(result,base,0,-top); Place(result,sup,x,supTop - top); Place(result,sub,x,subTop - top);
        result.baseline = base.baseline - top;
        result.height = std::max({base.height,supTop + sup.height,subTop + sub.height}) - top;
        result.width = x + std::max(sup.width,sub.width);
    }
    result.plain = base.plain;
    if (sub.height) result.plain += L"_(" + sub.plain + L")";
    if (sup.height) result.plain += L"^(" + sup.plain + L")";
    return result;
}
MathLayout Fraction(const MathLayout& numerator,const MathLayout& denominator,int px,bool bar = true) {
    MathLayout result;
    const int pad = std::max(2,px / 8),gap = std::max(2,px / 7);
    result.width = std::max(numerator.width,denominator.width) + 2 * pad;
    const int rule = numerator.height + gap;
    Place(result,numerator,(result.width - numerator.width) / 2,0);
    Place(result,denominator,(result.width - denominator.width) / 2,rule + gap + 1);
    if (bar) result.rules.push_back({0.0f,static_cast<float>(rule),static_cast<float>(result.width),
        static_cast<float>(rule),std::max(1.0f,px / 18.0f)});
    result.height = rule + gap + 1 + denominator.height;
    result.baseline = rule + std::max(2,px / 4);
    result.height = std::max(result.height,result.baseline + 1);
    result.plain = L"(" + numerator.plain + L")/(" + denominator.plain + L")";
    return result;
}
std::wstring Symbol(const std::wstring& name) {
    static const std::pair<PCWSTR,PCWSTR> symbols[] = {
        {L"alpha",L"α"},{L"beta",L"β"},{L"gamma",L"γ"},{L"delta",L"δ"},
        {L"epsilon",L"ϵ"},{L"varepsilon",L"ε"},{L"zeta",L"ζ"},{L"eta",L"η"},
        {L"theta",L"θ"},{L"vartheta",L"ϑ"},{L"iota",L"ι"},{L"kappa",L"κ"},
        {L"lambda",L"λ"},{L"mu",L"μ"},{L"nu",L"ν"},{L"xi",L"ξ"},
        {L"pi",L"π"},{L"varpi",L"ϖ"},{L"rho",L"ρ"},{L"varrho",L"ϱ"},
        {L"sigma",L"σ"},{L"varsigma",L"ς"},{L"tau",L"τ"},{L"upsilon",L"υ"},
        {L"phi",L"ϕ"},{L"varphi",L"φ"},{L"chi",L"χ"},{L"psi",L"ψ"},{L"omega",L"ω"},
        {L"Gamma",L"Γ"},{L"Delta",L"Δ"},{L"Theta",L"Θ"},{L"Lambda",L"Λ"},
        {L"Xi",L"Ξ"},{L"Pi",L"Π"},{L"Sigma",L"Σ"},{L"Upsilon",L"Υ"},
        {L"Phi",L"Φ"},{L"Psi",L"Ψ"},{L"Omega",L"Ω"},
        {L"pm",L"±"},{L"mp",L"∓"},{L"times",L"×"},{L"cdot",L"·"},{L"div",L"÷"},
        {L"le",L"≤"},{L"leq",L"≤"},{L"ge",L"≥"},{L"geq",L"≥"},
        {L"ne",L"≠"},{L"neq",L"≠"},{L"approx",L"≈"},{L"sim",L"∼"},
        {L"simeq",L"≃"},{L"equiv",L"≡"},{L"propto",L"∝"},
        {L"infty",L"∞"},{L"partial",L"∂"},{L"nabla",L"∇"},
        {L"in",L"∈"},{L"notin",L"∉"},{L"ni",L"∋"},{L"subset",L"⊂"},
        {L"subseteq",L"⊆"},{L"supset",L"⊃"},{L"supseteq",L"⊇"},
        {L"cup",L"∪"},{L"cap",L"∩"},{L"setminus",L"∖"},
        {L"emptyset",L"∅"},{L"varnothing",L"∅"},{L"forall",L"∀"},{L"exists",L"∃"},
        {L"neg",L"¬"},{L"land",L"∧"},{L"lor",L"∨"},{L"wedge",L"∧"},{L"vee",L"∨"},
        {L"to",L"→"},{L"rightarrow",L"→"},{L"longrightarrow",L"⟶"},
        {L"leftarrow",L"←"},{L"longleftarrow",L"⟵"},{L"leftrightarrow",L"↔"},
        {L"Rightarrow",L"⇒"},{L"Longrightarrow",L"⟹"},{L"Leftarrow",L"⇐"},
        {L"Leftrightarrow",L"⇔"},{L"iff",L"⟺"},{L"mapsto",L"↦"},
        {L"uparrow",L"↑"},{L"downarrow",L"↓"},{L"updownarrow",L"↕"},
        {L"rightleftharpoons",L"⇌"},{L"leftrightharpoons",L"⇋"},
        {L"sum",L"∑"},{L"prod",L"∏"},{L"coprod",L"∐"},
        {L"int",L"∫"},{L"iint",L"∬"},{L"iiint",L"∭"},{L"oint",L"∮"},
        {L"bigcup",L"⋃"},{L"bigcap",L"⋂"},
        {L"ldots",L"…"},{L"dots",L"…"},{L"cdots",L"⋯"},{L"vdots",L"⋮"},{L"ddots",L"⋱"},
        {L"ell",L"ℓ"},{L"hbar",L"ℏ"},{L"Re",L"ℜ"},{L"Im",L"ℑ"},
        {L"angle",L"∠"},{L"degree",L"°"},{L"circ",L"∘"},{L"perp",L"⊥"},
        {L"parallel",L"∥"},{L"mid",L"∣"},{L"vert",L"|"},{L"Vert",L"‖"},
        {L"langle",L"⟨"},{L"rangle",L"⟩"},{L"lbrace",L"{"},{L"rbrace",L"}"},
        {L"lbrack",L"["},{L"rbrack",L"]"},{L"lfloor",L"⌊"},{L"rfloor",L"⌋"},
        {L"lceil",L"⌈"},{L"rceil",L"⌉"},{L"backslash",L"∖"},
        {L"checkmark",L"✓"},{L"therefore",L"∴"},{L"because",L"∵"}
    };
    for (const auto& entry : symbols) if (name == entry.first) return entry.second;
    return {};
}

class Parser {
  public:
    Parser(const std::wstring& source,TextPainter& painter,bool display,int depth = 0)
        : source_(source),painter_(painter),display_(display),depth_(depth) {}
    MathLayout Parse(int px,int style = 1) {
        if (depth_ > 48) return Text(painter_,source_,px,0);
        MathLayout result = Sequence(px,style);
        if (pos_ < source_.size())
            result = Row({result,Text(painter_,source_.substr(pos_),px,0)});
        return result;
    }
  private:
    void Skip() { while (pos_ < source_.size() && iswspace(source_[pos_])) pos_++; }
    bool Starts(const std::wstring& value) const { return source_.compare(pos_,value.size(),value) == 0; }
    std::wstring Command() {
        if (pos_ >= source_.size() || source_[pos_] != L'\\') return {};
        pos_++; const size_t start = pos_;
        while (pos_ < source_.size() && iswalpha(source_[pos_])) pos_++;
        if (pos_ == start && pos_ < source_.size()) pos_++;
        return source_.substr(start,pos_ - start);
    }
    std::wstring RawGroup(wchar_t open = L'{',wchar_t close = L'}') {
        Skip();
        if (pos_ >= source_.size()) return {};
        if (source_[pos_] != open) {
            if (source_[pos_] == L'\\') return L"\\" + Command();
            return source_.substr(pos_++,1);
        }
        const size_t start = ++pos_;
        int nesting = 1;
        while (pos_ < source_.size()) {
            if (source_[pos_] == L'\\' && pos_ + 1 < source_.size() &&
                (source_[pos_ + 1] == open || source_[pos_ + 1] == close)) { pos_ += 2; continue; }
            if (source_[pos_] == open) nesting++;
            if (source_[pos_] == close && --nesting == 0) {
                const auto value = source_.substr(start,pos_ - start); pos_++; return value;
            }
            pos_++;
        }
        return source_.substr(start);
    }
    MathLayout Child(const std::wstring& value,int px,int style) {
        return Parser(value,painter_,display_,depth_ + atomDepth_ + 1).Parse(px,style);
    }
    MathLayout Argument(int px,int style) {
        Skip();
        if (pos_ >= source_.size() || source_[pos_] == L'}') return {};
        return source_[pos_] == L'{' ? Child(RawGroup(),px,style) : Atom(px,style);
    }
    std::wstring Delimiter() {
        Skip();
        if (pos_ >= source_.size()) return {};
        if (source_[pos_] == L'.') { pos_++; return {}; }
        if (source_[pos_] == L'\\') {
            const auto name = Command(),symbol = Symbol(name);
            return symbol.empty() ? name : symbol;
        }
        return source_.substr(pos_++,1);
    }
    MathLayout Delimit(const MathLayout& body,const std::wstring& left,
                       const std::wstring& right,int px) {
        const int height = std::max(px,body.height);
        auto l = Text(painter_,left,height * 4 / 5,0),r = Text(painter_,right,height * 4 / 5,0);
        if (l.height) l.baseline = l.height / 2 + px / 4;
        if (r.height) r.baseline = r.height / 2 + px / 4;
        auto result = Row({l,body,r});
        result.plain = left + body.plain + right;
        return result;
    }
    MathLayout Sequence(int px,int style,bool untilRight = false) {
        std::vector<MathLayout> boxes;
        size_t tokens = 0;
        while (pos_ < source_.size() && tokens++ < 8192) {
            Skip();
            if (pos_ >= source_.size() || source_[pos_] == L'}' ||
                (untilRight && Starts(L"\\right"))) break;
            const size_t before = pos_;
            MathLayout base = Atom(px,style),sup,sub;
            bool centered = base.limits;
            for (;;) {
                Skip();
                if (Starts(L"\\limits")) { pos_ += 7; centered = true; continue; }
                if (Starts(L"\\nolimits")) { pos_ += 9; centered = false; continue; }
                if (pos_ < source_.size() && (source_[pos_] == L'^' || source_[pos_] == L'_')) {
                    const wchar_t marker = source_[pos_++];
                    auto value = Argument(std::max(7,px * 7 / 10),style);
                    if (marker == L'^') sup = std::move(value); else sub = std::move(value);
                    continue;
                }
                if (pos_ < source_.size() && source_[pos_] == L'\'') {
                    std::wstring primes;
                    while (pos_ < source_.size() && source_[pos_] == L'\'') { primes += L'′'; pos_++; }
                    sup = Text(painter_,primes,std::max(7,px * 7 / 10),0); continue;
                }
                break;
            }
            boxes.push_back(Scripts(base,sup,sub,px,centered));
            if (pos_ == before) pos_++;
        }
        return Row(boxes);
    }
    MathLayout Matrix(const std::wstring& env,const std::wstring& content,int px,int style) {
        std::vector<std::vector<std::wstring>> strings(1,std::vector<std::wstring>(1));
        int braces = 0,nested = 0;
        for (size_t i = 0; i < content.size(); i++) {
            if (content.compare(i,7,L"\\begin{") == 0) nested++;
            if (content.compare(i,5,L"\\end{") == 0) nested = std::max(0,nested - 1);
            if (content[i] == L'{' && (i == 0 || content[i - 1] != L'\\')) braces++;
            if (content[i] == L'}' && (i == 0 || content[i - 1] != L'\\')) braces--;
            if (!braces && !nested && content[i] == L'&' && (i == 0 || content[i - 1] != L'\\')) {
                strings.back().push_back({});
            } else if (!braces && !nested && content.compare(i,2,L"\\\\") == 0) {
                if (strings.size() < 64) strings.push_back(std::vector<std::wstring>(1));
                i++;
                if (i + 1 < content.size() && content[i + 1] == L'[') {
                    const size_t end = content.find(L']',i + 2);
                    if (end != std::wstring::npos) i = end;
                }
            } else strings.back().back() += content[i];
        }
        if (strings.size() > 1 && strings.back().size() == 1 && Trim(strings.back()[0]).empty()) strings.pop_back();
        size_t columns = 0;
        for (const auto& row : strings) columns = std::max(columns,std::min<size_t>(row.size(),32));
        std::vector<int> widths(columns,0);
        std::vector<std::vector<MathLayout>> cells;
        for (const auto& row : strings) {
            cells.push_back({});
            for (size_t c = 0; c < columns; c++) {
                auto box = Child(c < row.size() ? row[c] : L"",px,style);
                widths[c] = std::max(widths[c],box.width);
                cells.back().push_back(std::move(box));
            }
        }
        MathLayout result;
        const int gap = std::max(4,px * 3 / 4);
        const bool aligned = env.find(L"align") != std::wstring::npos || env == L"split";
        for (const auto& row : cells) {
            int ascent = 0,descent = 0;
            for (const auto& box : row) {
                ascent = std::max(ascent,box.baseline);
                descent = std::max(descent,box.height - box.baseline);
            }
            int x = 0;
            for (size_t c = 0; c < row.size(); c++) {
                const int offset = aligned ? (c % 2 == 0 ? widths[c] - row[c].width : 0)
                                           : (widths[c] - row[c].width) / 2;
                Place(result,row[c],x + offset,result.height + ascent - row[c].baseline);
                x += widths[c];
                if (c + 1 < row.size()) x += aligned && c % 2 == 0 ? px / 4 : gap;
                if (c) result.plain += L'\t';
                result.plain += row[c].plain;
            }
            result.width = std::max(result.width,x);
            result.height += ascent + descent + std::max(2,px / 3);
            result.plain += L'\n';
        }
        result.height = std::max(0,result.height - std::max(2,px / 3));
        result.baseline = result.height / 2 + px / 4;
        if (!result.plain.empty()) result.plain.pop_back();
        if (env == L"pmatrix") return Delimit(result,L"(",L")",px);
        if (env == L"bmatrix") return Delimit(result,L"[",L"]",px);
        if (env == L"Bmatrix") return Delimit(result,L"{",L"}",px);
        if (env == L"vmatrix") return Delimit(result,L"|",L"|",px);
        if (env == L"Vmatrix") return Delimit(result,L"‖",L"‖",px);
        if (env == L"cases") return Delimit(result,L"{",L"",px);
        return result;
    }
    MathLayout Chemistry(const std::wstring& source,int px,bool units = false) {
        if (units) {
            const size_t fraction = source.find(L"//");
            if (fraction != std::wstring::npos) return Fraction(
                Child(source.substr(0,fraction),px * 9 / 10,0),
                Child(source.substr(fraction + 2),px * 9 / 10,0),px);
            return Child(source,px,0);
        }
        std::vector<MathLayout> boxes;
        bool element = false;
        const int small = std::max(7,px * 7 / 10);
        MathLayout leadingSup,leadingSub;
        for (size_t i = 0; i < source.size();) {
            auto append = [&](const std::wstring& value) { boxes.push_back(Text(painter_,value,px,0)); };
            if (iswspace(source[i])) {
                boxes.push_back(Space(std::max(2,px / 3)));
                element = false; i++; continue;
            }
            std::wstring arrow;
            size_t arrowLength = 0;
            static const std::pair<PCWSTR,PCWSTR> arrows[] = {
                {L"<-->",L"⟷"},{L"<=>>",L"⇌"},{L"<<=>",L"⇋"},
                {L"<=>",L"⇌"},{L"<->",L"↔"},{L"->",L"⟶"},{L"<-",L"⟵"},{L"=>",L"⇒"}};
            for (const auto& value : arrows) {
                const size_t length = wcslen(value.first);
                if (source.compare(i,length,value.first) == 0) {
                    arrow = value.second; arrowLength = length; break;
                }
            }
            if (!arrow.empty()) {
                i += arrowLength;
                MathLayout above,below;
                for (int label = 0; label < 2 && i < source.size() && source[i] == L'['; label++) {
                    const size_t end = source.find(L']',i + 1);
                    if (end == std::wstring::npos) break;
                    auto value = Child(source.substr(i + 1,end - i - 1),small,0);
                    if (label == 0) above = std::move(value); else below = std::move(value);
                    i = end + 1;
                }
                boxes.push_back(Space(std::max(2,px / 4)));
                boxes.push_back(Scripts(Text(painter_,arrow,px + px / 3,0),above,below,px,true));
                boxes.push_back(Space(std::max(2,px / 4))); element = false; continue;
            }
            if (source[i] == L'^' || source[i] == L'_') {
                const bool sup = source[i++] == L'^';
                size_t end = i; std::wstring value;
                if (i < source.size() && source[i] == L'{') {
                    int level = 1; end = i + 1;
                    while (end < source.size() && level) {
                        if (source[end] == L'{') level++;
                        if (source[end] == L'}') level--;
                        if (level) end++;
                    }
                    value = source.substr(i + 1,end - i - 1); i = std::min(end + 1,source.size());
                } else {
                    while (end < source.size() && (iswdigit(source[end]) || source[end] == L'+' || source[end] == L'-')) end++;
                    if (end == i && end < source.size()) end++;
                    value = source.substr(i,end - i); i = end;
                }
                auto script = Child(value,small,0);
                if (!element && (boxes.empty() || leadingSup.height || leadingSub.height)) {
                    if (sup) leadingSup = std::move(script); else leadingSub = std::move(script);
                } else {
                    MathLayout base;
                    if (!boxes.empty()) { base = std::move(boxes.back()); boxes.pop_back(); }
                    boxes.push_back(Scripts(base,sup ? script : MathLayout{},sup ? MathLayout{} : script,px));
                }
                continue;
            }
            if (iswdigit(source[i])) {
                const size_t start = i++;
                while (i < source.size() && iswdigit(source[i])) i++;
                const auto number = source.substr(start,i - start);
                if (element && !boxes.empty()) {
                    auto base = std::move(boxes.back()); boxes.pop_back();
                    boxes.push_back(Scripts(base,{},Text(painter_,number,small,0),px));
                } else append(number);
                continue;
            }
            if ((source[i] == L'+' || source[i] == L'-') && element && !boxes.empty()) {
                auto base = std::move(boxes.back()); boxes.pop_back();
                boxes.push_back(Scripts(base,Text(painter_,source[i] == L'-' ? L"−" : L"+",small,0),{},px));
                i++; continue;
            }
            if (source[i] == L'\\') {
                size_t end = i + 1;
                while (end < source.size() && iswalpha(source[end])) end++;
                if (end == i + 1 && end < source.size()) end++;
                if (end < source.size() && source[end] == L'{') {
                    int level = 1; end++;
                    while (end < source.size() && level) {
                        if (source[end] == L'{') level++;
                        if (source[end] == L'}') level--;
                        end++;
                    }
                }
                boxes.push_back(Child(source.substr(i,end - i),px,0)); i = end; element = true; continue;
            }
            if (source[i] == L'*' || source[i] == L'.') { append(L"·"); element = false; i++; continue; }
            if (source[i] == L'+' || source[i] == L'=') {
                boxes.push_back(Space(std::max(2,px / 4))); append(source.substr(i++,1));
                boxes.push_back(Space(std::max(2,px / 4))); element = false; continue;
            }
            if (source[i] == L'{' || source[i] == L'}') { i++; continue; }
            const wchar_t c = source[i++];
            auto atom = Text(painter_,std::wstring(1,c),px,0);
            if (leadingSup.height || leadingSub.height) {
                MathLayout prefix = Scripts({},leadingSup,leadingSub,px);
                atom = Row({prefix,atom}); leadingSup = {}; leadingSub = {};
            }
            boxes.push_back(std::move(atom));
            element = iswalpha(c) || c == L')' || c == L']';
        }
        if (leadingSup.height || leadingSub.height) boxes.push_back(Scripts({},leadingSup,leadingSub,px));
        return Row(boxes);
    }
    MathLayout Environment(const std::wstring& name,int px,int style) {
        const std::wstring opening = L"\\begin{" + name + L"}";
        const std::wstring closing = L"\\end{" + name + L"}";
        const size_t start = pos_;
        size_t end = source_.size();
        int level = 1;
        for (size_t i = pos_; i < source_.size();) {
            if (source_.compare(i,opening.size(),opening) == 0) {
                level++; i += opening.size();
            } else if (source_.compare(i,closing.size(),closing) == 0) {
                if (--level == 0) { end = i; pos_ = i + closing.size(); break; }
                i += closing.size();
            } else i++;
        }
        if (end == source_.size()) pos_ = end;
        std::wstring content = source_.substr(start,end - start);
        if (name == L"array") {
            size_t begin = content.find_first_not_of(L" \t\r\n");
            if (begin != std::wstring::npos && content[begin] == L'{') {
                const size_t close = content.find(L'}',begin + 1);
                if (close != std::wstring::npos) content.erase(0,close + 1);
            }
        }
        if (name == L"equation" || name == L"equation*" || name == L"displaymath")
            return Child(content,px,style);
        return Matrix(name,content,px,style);
    }

    MathLayout Radical(const MathLayout& body,const MathLayout& index,int px) {
        MathLayout result;
        const int pad = std::max(2,px / 8);
        const int lead = std::max(px * 3 / 5,index.width + px / 3);
        const int top = std::max(pad,index.height / 2);
        const int bodyX = lead + pad;
        Place(result,body,bodyX,top + pad);
        Place(result,index,0,0);
        result.width = bodyX + body.width + pad;
        result.height = top + pad + body.height;
        result.baseline = top + pad + body.baseline;
        const float width = std::max(1.0f,px / 17.0f);
        const float lower = static_cast<float>(std::max(top + px / 2,result.height - pad));
        const float shoulder = static_cast<float>(top + std::max(2,px / 3));
        const float hook = static_cast<float>(lead - px / 3);
        result.rules.push_back({hook - px / 5.0f,shoulder + px / 5.0f,hook,shoulder,width});
        result.rules.push_back({hook,shoulder,static_cast<float>(lead - px / 7),lower,width});
        result.rules.push_back({static_cast<float>(lead - px / 7),lower,static_cast<float>(lead),static_cast<float>(top),width});
        result.rules.push_back({static_cast<float>(lead),static_cast<float>(top),static_cast<float>(result.width),static_cast<float>(top),width});
        result.plain = index.plain.empty() ? L"sqrt(" + body.plain + L")"
                                          : L"root[" + index.plain + L"](" + body.plain + L")";
        return result;
    }

    MathLayout Accent(const MathLayout& body,const std::wstring& name,int px) {
        MathLayout result;
        const bool below = name == L"underline" || name == L"underbrace";
        const int extra = std::max(3,px / 5);
        Place(result,body,0,below ? 0 : extra);
        result.width = body.width;
        result.height = body.height + extra;
        result.baseline = body.baseline + (below ? 0 : extra);
        result.plain = body.plain;
        const float y = below ? body.height + extra * 0.5f : extra * 0.5f;
        const float thickness = std::max(1.0f,px / 18.0f);
        const float right = static_cast<float>(std::max(1,body.width));
        if (name == L"hat" || name == L"widehat") {
            result.rules.push_back({0,y + 1,right * 0.5f,0,thickness});
            result.rules.push_back({right * 0.5f,0,right,y + 1,thickness});
        } else if (name == L"vec" || name == L"overrightarrow") {
            result.rules.push_back({0,y,right,y,thickness});
            result.rules.push_back({right - extra,y - extra * 0.5f,right,y,thickness});
            result.rules.push_back({right - extra,y + extra * 0.5f,right,y,thickness});
        } else if (name == L"dot" || name == L"ddot") {
            const float center = right * 0.5f;
            const float offset = name == L"ddot" ? extra * 0.6f : 0;
            result.rules.push_back({center - offset,y,center - offset + 0.1f,y,std::max(1.5f,thickness)});
            if (offset) result.rules.push_back({center + offset,y,center + offset + 0.1f,y,std::max(1.5f,thickness)});
        } else if (name == L"tilde" || name == L"widetilde") {
            for (int i = 0; i < 8; i++) {
                const float a = i / 8.0f, b = (i + 1) / 8.0f;
                result.rules.push_back({right * a,extra * (0.5f - 0.3f * sinf(2 * kPi * a)),
                    right * b,extra * (0.5f - 0.3f * sinf(2 * kPi * b)),thickness});
            }
        } else {
            result.rules.push_back({0,y,right,y,thickness});
        }
        return result;
    }

    MathLayout Atom(int px,int style) {
        Skip();
        if (pos_ >= source_.size()) return {};
        if (depth_ + atomDepth_ >= 48) {
            const std::wstring literal = source_.substr(pos_);
            pos_ = source_.size();
            return Text(painter_,literal,px,0);
        }
        struct AtomScope {
            int& depth;
            ~AtomScope() { depth--; }
        };
        atomDepth_++;
        AtomScope scope{atomDepth_};
        if (source_[pos_] == L'{') return Child(RawGroup(),px,style);
        if (source_[pos_] != L'\\') {
            const wchar_t c = source_[pos_++];
            if (c == L'$') return {}; // Nested math delimiters, e.g. mhchem arrow labels.
            if (c == L'~') return Space(std::max(2,px / 3));
            if (c == L'&') return Space(std::max(2,px / 2));
            if (c == L'-') return Text(painter_,L"−",px,0);
            if (wcschr(L"=+<>±×÷",c)) return Row({Space(std::max(1,px / 7),L""),
                Text(painter_,std::wstring(1,c),px,0),Space(std::max(1,px / 7),L"")});
            std::wstring value(1,c);
            if (IS_HIGH_SURROGATE(c) && pos_ < source_.size() && IS_LOW_SURROGATE(source_[pos_]))
                value += source_[pos_++];
            return Text(painter_,value,px,iswalpha(c) ? style : style & ~1);
        }
        const std::wstring name = Command();
        const int small = std::max(7,px * 4 / 5);
        if (name == L"frac" || name == L"dfrac" || name == L"tfrac") {
            const int size = name == L"dfrac" ? px : small;
            const auto numerator = Argument(size,style);
            const auto denominator = Argument(size,style);
            return Fraction(numerator,denominator,px);
        }
        if (name == L"binom" || name == L"dbinom" || name == L"tbinom") {
            const auto top = Argument(small,style),bottom = Argument(small,style);
            return Delimit(Fraction(top,bottom,px,false),L"(",L")",px);
        }
        if (name == L"sqrt") {
            Skip();
            MathLayout index;
            if (pos_ < source_.size() && source_[pos_] == L'[')
                index = Child(RawGroup(L'[',L']'),std::max(7,px * 3 / 5),style);
            return Radical(Argument(px,style),index,px);
        }
        if (name == L"left") {
            const auto left = Delimiter();
            const auto body = Sequence(px,style,true);
            std::wstring right;
            if (Starts(L"\\right")) { pos_ += 6; right = Delimiter(); }
            return Delimit(body,left,right,px);
        }
        if (name == L"right" || name == L"middle") return Text(painter_,Delimiter(),px,0);
        if (name == L"big" || name == L"Big" || name == L"bigg" || name == L"Bigg" ||
            name == L"bigl" || name == L"bigr" || name == L"Bigl" || name == L"Bigr")
            return Text(painter_,Delimiter(),px * 4 / 3,0);
        if (name == L"begin") return Environment(RawGroup(),px,style);
        if (name == L"end") { RawGroup(); return {}; }
        if (name == L"ce" || name == L"pu") return Chemistry(RawGroup(),px,name == L"pu");
        if (name == L"text" || name == L"textrm" || name == L"mbox" || name == L"textnormal") {
            std::wstring text = RawGroup();
            for (size_t i = 0; i + 1 < text.size(); i++)
                if (text[i] == L'\\' && wcschr(L"{}$%#&_",text[i + 1])) text.erase(i,1);
            return Text(painter_,text,px,0);
        }
        if (name == L"mathrm" || name == L"mathsf" || name == L"mathtt" || name == L"operatorname")
            return Child(RawGroup(),px,style & ~1);
        if (name == L"mathbf" || name == L"boldsymbol" || name == L"bm")
            return Child(RawGroup(),px,style | 2);
        if (name == L"mathit") return Child(RawGroup(),px,style | 1);
        if (name == L"mathbb" || name == L"mathcal" || name == L"mathscr") {
            std::wstring value = RawGroup();
            if (name == L"mathbb" && value.size() == 1) {
                const std::wstring letters = L"CHNPQRZ";
                const std::wstring symbols = L"ℂℍℕℙℚℝℤ";
                const size_t found = letters.find(value[0]);
                if (found != std::wstring::npos) return Text(painter_,symbols.substr(found,1),px,0);
            }
            return Child(value,px,name == L"mathbb" ? 0 : style | 1);
        }
        if (name == L"overline" || name == L"bar" || name == L"underline" ||
            name == L"hat" || name == L"widehat" || name == L"vec" || name == L"overrightarrow" ||
            name == L"dot" || name == L"ddot" || name == L"tilde" || name == L"widetilde" ||
            name == L"overbrace" || name == L"underbrace")
            return Accent(Argument(px,style),name,px);
        if (name == L"overset" || name == L"stackrel" || name == L"underset") {
            auto annotation = Argument(small,style),body = Argument(px,style);
            return Scripts(body,name == L"underset" ? MathLayout{} : annotation,
                name == L"underset" ? annotation : MathLayout{},px,true);
        }
        if (name == L"substack") return Matrix(L"gathered",RawGroup(),small,style);
        if (name == L"phantom" || name == L"hphantom" || name == L"vphantom") {
            auto result = Argument(px,style);
            result.glyphs.clear(); result.rules.clear(); result.plain.clear();
            if (name == L"hphantom") result.height = result.baseline = 0;
            if (name == L"vphantom") result.width = 0;
            return result;
        }
        if (name == L"," || name == L":" || name == L";" || name == L" " ||
            name == L"quad" || name == L"qquad" || name == L"enspace" || name == L"!") {
            const int width = name == L"qquad" ? px * 2 : name == L"quad" ? px
                : name == L"enspace" ? px / 2 : name == L"!" ? 0
                : name == L"," ? std::max(1,px / 6) : std::max(2,px / 3);
            return Space(width,name == L"!" ? L"" : L" ");
        }
        if (name == L"displaystyle" || name == L"textstyle" || name == L"scriptstyle" ||
            name == L"scriptscriptstyle" || name == L"nonumber" || name == L"notag") return {};
        if (name == L"label") { RawGroup(); return {}; }
        if (name == L"tag") return Delimit(Child(RawGroup(),px,0),L"(",L")",px);
        if (name == L"color" || name == L"textcolor") {
            RawGroup();
            return name == L"textcolor" ? Argument(px,style) : MathLayout{};
        }
        static const PCWSTR functions[] = {L"sin",L"cos",L"tan",L"cot",L"sec",L"csc",
            L"arcsin",L"arccos",L"arctan",L"sinh",L"cosh",L"tanh",L"log",L"ln",L"exp",
            L"det",L"dim",L"gcd",L"ker",L"Pr",L"max",L"min",L"sup",L"inf",L"lim",L"limsup",L"liminf"};
        for (PCWSTR function : functions) if (name == function) {
            auto result = Text(painter_,name,px,0);
            result.limits = display_ && (name == L"lim" || name == L"limsup" || name == L"liminf" ||
                                         name == L"max" || name == L"min" || name == L"sup" || name == L"inf");
            return result;
        }
        const std::wstring symbol = Symbol(name);
        if (!symbol.empty()) {
            const bool large = name == L"sum" || name == L"prod" || name == L"coprod" ||
                name == L"bigcup" || name == L"bigcap" || name == L"int" || name == L"iint" ||
                name == L"iiint" || name == L"oint";
            auto result = Text(painter_,symbol,large && display_ ? px * 3 / 2 : px,0);
            result.limits = large && display_ && name.find(L"int") == std::wstring::npos;
            if (name == L"pm" || name == L"mp" || name == L"times" || name == L"cdot" ||
                name == L"le" || name == L"leq" || name == L"ge" || name == L"geq" ||
                name == L"ne" || name == L"neq" || name == L"approx" || name == L"to" ||
                name == L"rightarrow")
                return Row({Space(std::max(1,px / 7),L""),result,Space(std::max(1,px / 7),L"")});
            return result;
        }
        if (name == L"\\") return Space(std::max(2,px / 2));
        if (name.size() == 1 && iswpunct(name[0])) return Text(painter_,name,px,0);
        // Unsupported macros stay visible rather than silently discarding their meaning.
        return Text(painter_,L"\\" + name,px,0);
    }

    const std::wstring& source_;
    TextPainter& painter_;
    bool display_;
    int depth_;
    int atomDepth_ = 0;
    size_t pos_ = 0;
};

} // namespace formula

MathLayout LayoutMath(const std::wstring& source,int px,TextPainter& painter,bool display = false) {
    // Formula text comes from streamed model responses; malformed groups must stay bounded.
    const std::wstring bounded = source.substr(0,32768);
    auto result = formula::Parser(bounded,painter,display).Parse(std::clamp(px,7,256));
    if (result.height == 0) {
        const auto font = g_mathFonts.Get(px);
        result.height = font.height; result.baseline = font.ascent;
    }
    return result;
}

void DrawMath(Surface& surface,TextPainter& painter,const MathLayout& layout,
              int x,int y,Color color,const RECT& clip) {
    const RECT bounds{0,0,surface.Width(),surface.Height()};
    RECT visible;
    if (!IntersectRect(&visible,&bounds,&clip)) return;
    for (const MathGlyph& glyph : layout.glyphs) {
        const RECT rect{x + glyph.x,y + glyph.y,x + glyph.x + glyph.width + 1,y + glyph.y + glyph.height};
        RECT glyphClip;
        if (IntersectRect(&glyphClip,&rect,&visible))
            painter.Draw(surface,glyph.font,glyph.text,rect,glyphClip,DT_SINGLELINE | DT_LEFT,color);
    }
    for (const MathRule& rule : layout.rules) {
        const Vec2 a{rule.x1 + x,rule.y1 + y},b{rule.x2 + x,rule.y2 + y};
        const float left = std::max(static_cast<float>(visible.left),std::min(a.x,b.x) - rule.width);
        const float top = std::max(static_cast<float>(visible.top),std::min(a.y,b.y) - rule.width);
        const float right = std::min(static_cast<float>(visible.right),std::max(a.x,b.x) + rule.width);
        const float bottom = std::min(static_cast<float>(visible.bottom),std::max(a.y,b.y) + rule.width);
        if (right <= left || bottom <= top) continue;
        FillShape(surface,left,top,right,bottom,
            [&](float px,float py) { return SdSegment({px,py},a,b) - rule.width * 0.5f; },
            [&](float,float) { return color; });
    }
}

////////////////////////////////////////////////////////////////////////////////
// Icons, drawn on a 16x16 design grid centered at (cx, cy)

enum class Icon { Close, Copy, Save, Search, External, Send, Plus, Translate, Check };

void DrawIcon(Surface& s, Icon icon, float cx, float cy, float scale, Color c) {
    const float u = scale;  // One design unit.
    auto P = [&](float x, float y) { return Vec2{cx + (x - 8) * u, cy + (y - 8) * u}; };
    const float w = 1.6f * u;
    switch (icon) {
        case Icon::Close:
            StrokeLine(s, P(4, 4), P(12, 12), w, c);
            StrokeLine(s, P(12, 4), P(4, 12), w, c);
            break;
        case Icon::Copy: {
            Vec2 a = P(5.5f, 5.5f);
            Vec2 b = P(14, 14);
            StrokeRoundRect(s, a.x, a.y, b.x, b.y, 2.0f * u, w * 0.9f, c);
            StrokeLine(s, P(2, 10.5f), P(2, 4), w * 0.9f, c);
            StrokeLine(s, P(4, 2), P(10.5f, 2), w * 0.9f, c);
            StrokeLine(s, P(2, 4), P(4, 2), w * 0.9f, c);
            break;
        }
        case Icon::Save:
            StrokeLine(s, P(8, 2), P(8, 10), w, c);
            StrokeLine(s, P(4.5f, 6.5f), P(8, 10), w, c);
            StrokeLine(s, P(8, 10), P(11.5f, 6.5f), w, c);
            StrokeLine(s, P(2.5f, 10.5f), P(2.5f, 14), w, c);
            StrokeLine(s, P(2.5f, 14), P(13.5f, 14), w, c);
            StrokeLine(s, P(13.5f, 14), P(13.5f, 10.5f), w, c);
            break;
        case Icon::Search: {
            Vec2 center = P(7, 7);
            StrokeCircle(s, center.x, center.y, 4.6f * u, w, c);
            StrokeLine(s, P(10.4f, 10.4f), P(14, 14), w * 1.1f, c);
            break;
        }
        case Icon::External:
            StrokeLine(s, P(4, 12), P(12, 4), w, c);
            StrokeLine(s, P(6, 4), P(12, 4), w, c);
            StrokeLine(s, P(12, 4), P(12, 10), w, c);
            break;
        case Icon::Send: {
            const Vec2 points[] = {P(2.5f, 2.5f), P(14.5f, 8), P(2.5f, 13.5f),
                                   P(5.2f, 8)};
            FillPolygon(s, points, 4, 0.6f * u, c);
            break;
        }
        case Icon::Check:  // lv: sem a fonte de ícones, o "feito" não sai como "copiar".
            StrokeLine(s, P(3, 8.5f), P(6.5f, 12), w, c);
            StrokeLine(s, P(6.5f, 12), P(13, 4.5f), w, c);
            break;
        case Icon::Plus:
            StrokeLine(s, P(8, 2.5f), P(8, 13.5f), w, c);
            StrokeLine(s, P(2.5f, 8), P(13.5f, 8), w, c);
            break;
        case Icon::Translate:
            StrokeLine(s, P(1, 14), P(4.5f, 6), w * 0.85f, c);
            StrokeLine(s, P(4.5f, 6), P(8, 14), w * 0.85f, c);
            StrokeLine(s, P(2.5f, 11), P(6.5f, 11), w * 0.85f, c);
            StrokeLine(s, P(12, 1.8f), P(12, 3.4f), w * 0.85f, c);
            StrokeLine(s, P(9.2f, 4.4f), P(14.8f, 4.4f), w * 0.85f, c);
            StrokeLine(s, P(10.6f, 4.4f), P(13.8f, 9), w * 0.85f, c);
            StrokeLine(s, P(13.4f, 4.4f), P(10.2f, 9), w * 0.85f, c);
            break;
    }
}

enum class Glyph : wchar_t {
    Close = 0xE711,
    Copy = 0xE8C8,
    Save = 0xE896,
    Search = 0xE721,
    OpenInNew = 0xE8A7,
    Send = 0xE725,
    Add = 0xE710,
    Camera = 0xE722,
    Text = 0xE8D2,
    Translate = 0xE8C1,
    Check = 0xE73E,
};

void DrawGlyph(Surface& s,
               TextPainter& text,
               Glyph glyph,
               float cx,
               float cy,
               float scale,
               Color c) {
    const int px = static_cast<int>(lroundf(16 * scale));
    if (g_fonts.HasIcon(static_cast<wchar_t>(glyph))) {
        HFONT font = g_fonts.Icons(px);
        const LONG x = lroundf(cx);
        const LONG y = lroundf(cy);
        const RECT rc{x - px, y - px, x + px, y + px};
        text.Draw(s, font, std::wstring(1, static_cast<wchar_t>(glyph)), rc,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE, c);
        return;
    }
    Icon icon = Icon::Copy;
    switch (glyph) {
        case Glyph::Close:
            icon = Icon::Close;
            break;
        case Glyph::Save:
            icon = Icon::Save;
            break;
        case Glyph::Search:
        case Glyph::Camera:
            icon = Icon::Search;
            break;
        case Glyph::OpenInNew:
            icon = Icon::External;
            break;
        case Glyph::Send:
            icon = Icon::Send;
            break;
        case Glyph::Add:
            icon = Icon::Plus;
            break;
        case Glyph::Translate:
            icon = Icon::Translate;
            break;
        case Glyph::Copy:
        case Glyph::Text:
            icon = Icon::Copy;
            break;
        case Glyph::Check:
            icon = Icon::Check;
            break;
    }
    DrawIcon(s, icon, cx, cy, scale, c);
}

// lv: the assistants' marks. Claude: its orange starburst. Gemini: its
// four-pointed sparkle in blue, violet and rose.
void DrawAssistantMark(Surface& s, int assistant, float cx, float cy, float radius) {
    if (assistant == 1) {
        const Color orange = Rgb(217, 119, 87);
        constexpr float kPi = 3.14159265f;
        for (int i = 0; i < 12; i++) {
            const float angle = kPi * i / 6.0f + 0.13f;
            const float reach = radius * (i % 2 ? 0.80f : 1.0f);
            const Vec2 from{cx + cosf(angle) * radius * 0.16f, cy + sinf(angle) * radius * 0.16f};
            const Vec2 to{cx + cosf(angle) * reach, cy + sinf(angle) * reach};
            StrokeLine(s, from, to, std::max(1.2f, radius * 0.24f), orange);
        }
        return;
    }
    radius *= 1.4f;  // lv: the sparkle's thin points read smaller than Claude's mark.
    const Color blue = Rgb(66, 133, 244), violet = Rgb(155, 114, 203), rose = Rgb(217, 101, 112);
    FillShape(
        s, cx - radius - 1, cy - radius - 1, cx + radius + 1, cy + radius + 1,
        [&](float x, float y) { return SdSparkle({x, y}, cx, cy, radius, 0.0f); },
        [&](float x, float y) {
            const float t = Clamp01(0.5f + ((x - cx) + (y - cy)) / (radius * 3.0f));
            return t < 0.5f ? Mix(blue, violet, t * 2) : Mix(violet, rose, (t - 0.5f) * 2);
        });
}

////////////////////////////////////////////////////////////////////////////////
// Layered windows

HINSTANCE g_instance;

constexpr WCHAR kMessageWindowClass[] = L"MagicPointerMessages_" WH_MOD_ID;
constexpr WCHAR kLayerWindowClass[] = L"MagicPointerLayer_" WH_MOD_ID;
constexpr WCHAR kOverlayWindowClass[] = L"MagicPointerOverlay_" WH_MOD_ID;
constexpr WCHAR kCardWindowClass[] = L"MagicPointerCard_" WH_MOD_ID;

bool g_layersChanged;

int g_styleVersion = 1;

void ConfigurePixelWindow(HWND hwnd, const Color* glass = nullptr);

class LayeredWindow {
  public:
    bool Create(bool clickThrough,
                bool activatable,
                PCWSTR className,
                void* param) {
        DWORD exStyle = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
        if (!activatable) {
            exStyle |= WS_EX_NOACTIVATE;
        }
        if (clickThrough) {
            exStyle |= WS_EX_TRANSPARENT;
        }
        hwnd_ = CreateWindowExW(exStyle, className, L"Magic Pointer", WS_POPUP,
                                0, 0, 1, 1, nullptr, nullptr, g_instance,
                                param);
        if (hwnd_) ConfigurePixelWindow(hwnd_);
        return hwnd_ != nullptr;
    }

    void Destroy() {
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
        }
        visible_ = false;
    }

    bool Present(Surface& surface, int x, int y, BYTE alpha, const RECT* dirty = nullptr) {
        if (!hwnd_ || !surface.Valid()) {
            return false;
        }
        POINT dst{x, y};
        SIZE size{surface.Width(), surface.Height()};
        POINT src{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        GdiFlush();  // Finish GDI text/drawing before uploading the DIB pixels.
        const bool partial = dirty && x == x_ && y == y_ && size.cx == width_ &&
                             size.cy == height_ && alpha == alpha_;
        UPDATELAYEREDWINDOWINFO info{sizeof(info), nullptr, &dst, &size, surface.Dc(),
                                     &src, 0, &blend, ULW_ALPHA, dirty};
        if (!(partial ? UpdateLayeredWindowIndirect(hwnd_, &info)
                      : UpdateLayeredWindow(hwnd_, nullptr, &dst, &size, surface.Dc(),
                                            &src, 0, &blend, ULW_ALPHA))) {
            return false;
        }
        x_ = x;
        y_ = y;
        width_ = size.cx;
        height_ = size.cy;
        alpha_ = alpha;
        return true;
    }

    void Move(int x, int y) {
        if (hwnd_ && (x != x_ || y != y_)) {
            SetWindowPos(hwnd_, nullptr, x, y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER);
            x_ = x;
            y_ = y;
        }
    }

    void SetAlpha(BYTE alpha) {
        if (hwnd_ && alpha != alpha_) {
            BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
            UpdateLayeredWindow(hwnd_, nullptr, nullptr, nullptr, nullptr,
                                nullptr, 0, &blend, ULW_ALPHA);
            alpha_ = alpha;
        }
    }

    void Show(bool activate = false) {
        if (hwnd_ && !visible_) {
            SetWindowPos(hwnd_, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW |
                             (activate ? 0 : SWP_NOACTIVATE));
            visible_ = true;
            g_layersChanged = true;
        }
    }

    void Hide() {
        if (hwnd_ && visible_) {
            ShowWindow(hwnd_, SW_HIDE);
            visible_ = false;
        }
    }

    HWND Hwnd() const { return hwnd_; }
    bool Visible() const { return visible_; }
    int X() const { return x_; }
    int Y() const { return y_; }
    int Width() const { return width_; }
    int Height() const { return height_; }
    BYTE Alpha() const { return alpha_; }
    void SetPosition(int x, int y) {
        x_ = x;
        y_ = y;
    }
    void AdoptPresented(int x, int y, int width, int height, BYTE alpha) {
        x_ = x;
        y_ = y;
        width_ = width;
        height_ = height;
        alpha_ = alpha;
    }

  private:
    HWND hwnd_ = nullptr;
    bool visible_ = false;
    int x_ = 0;
    int y_ = 0;
    int width_ = 0;
    int height_ = 0;
    BYTE alpha_ = 255;
};

void WaitForComposition() {
    using DwmFlush_t = HRESULT(WINAPI*)();
    static auto dwmFlush = GetProc<DwmFlush_t>(L"dwmapi.dll", "DwmFlush");
    if (dwmFlush && SUCCEEDED(dwmFlush())) {
        dwmFlush();
    } else {
        Sleep(30);
    }
}

inline uint32_t ScalePremultiplied(uint32_t pixel, uint32_t alpha) {
    uint32_t rb = (pixel & 0x00FF00FF) * alpha + 0x00800080;
    rb = ((rb + ((rb >> 8) & 0x00FF00FF)) >> 8) & 0x00FF00FF;
    uint32_t ag = ((pixel >> 8) & 0x00FF00FF) * alpha + 0x00800080;
    ag = (ag + ((ag >> 8) & 0x00FF00FF)) & 0xFF00FF00;
    return rb | ag;
}

////////////////////////////////////////////////////////////////////////////////
// Glass

enum class Backdrop { None, Blur };

struct AccentPolicy {
    int state;
    int flags;
    DWORD gradientColor;  // 0xAABBGGRR.
    int animationId;
};

struct WindowCompositionAttributeData {
    int attribute;
    PVOID data;
    SIZE_T size;
};

using SetWindowCompositionAttribute_t =
    BOOL(WINAPI*)(HWND, WindowCompositionAttributeData*);

SetWindowCompositionAttribute_t GetSetWindowCompositionAttribute() {
    static auto function = GetProc<SetWindowCompositionAttribute_t>(
        L"user32.dll", "SetWindowCompositionAttribute");
    return function;
}

bool TransparencyEnabled() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    RegGetValueW(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value != 0;
}

Backdrop ChooseBackdrop() {
    return g_settings.glass && IsWindows10Build(17134) && TransparencyEnabled()
               ? Backdrop::Blur : Backdrop::None;
}

void SetDwmAttribute(HWND hwnd, DWORD attribute, const void* value, DWORD size) {
    using DwmSetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    static auto setAttribute = GetProc<DwmSetWindowAttribute_t>(
        L"dwmapi.dll", "DwmSetWindowAttribute");
    if (setAttribute) {
        setAttribute(hwnd, attribute, value, size);
    }
}

void ConfigurePixelWindow(HWND hwnd, const Color* glass) {
    const DWORD nonClient = 1;  // DWMNCRP_DISABLED.
    SetDwmAttribute(hwnd, 2 /* DWMWA_NCRENDERING_POLICY */, &nonClient, sizeof(nonClient));
    const BOOL noTransitions = TRUE;
    SetDwmAttribute(hwnd, 3 /* DWMWA_TRANSITIONS_FORCEDISABLED */, &noTransitions, sizeof(noTransitions));
    if (IsWindows11()) {
        const COLORREF border = 0xFFFFFFFE;  // DWMWA_COLOR_NONE.
        SetDwmAttribute(hwnd, 34 /* DWMWA_BORDER_COLOR */, &border, sizeof(border));
    }
    if (IsWindows10Build(22621)) {
        const DWORD backdrop = 1;  // DWMSBT_NONE.
        SetDwmAttribute(hwnd, 38 /* DWMWA_SYSTEMBACKDROP_TYPE */, &backdrop, sizeof(backdrop));
    }
    if (auto setAttribute = GetSetWindowCompositionAttribute()) {
        auto channel = [](float v) { return static_cast<DWORD>(v * 255.0f + 0.5f); };
        AccentPolicy policy{glass ? 4 /* ACCENT_ENABLE_ACRYLICBLURBEHIND */ : 0, 0,
                            glass ? 0x01000000 | channel(glass->b) << 16 |
                                        channel(glass->g) << 8 | channel(glass->r)
                                  : 0,
                            0};
        WindowCompositionAttributeData data{19 /* WCA_ACCENT_POLICY */, &policy,
                                            sizeof(policy)};
        setAttribute(hwnd, &data);
    }
    if (IsWindows11()) {
        const DWORD corners = glass ? 2 : 1;  // DWMWCP_ROUND, DWMWCP_DONOTROUND.
        SetDwmAttribute(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &corners, sizeof(corners));
    }
}

struct OpaquePixels {
    const uint32_t* pixels;
    int width;
    int height;
    int stride;
};

inline uint32_t SampleOpaquePixels(const OpaquePixels& image, float x, float y) {
    x = std::clamp(x, 0.0f, static_cast<float>(image.width - 1));
    y = std::clamp(y, 0.0f, static_cast<float>(image.height - 1));
    const int x0 = static_cast<int>(x), y0 = static_cast<int>(y);
    const int x1 = std::min(x0 + 1, image.width - 1);
    const int y1 = std::min(y0 + 1, image.height - 1);
    const uint32_t fx = static_cast<uint32_t>((x - x0) * 256.0f + 0.5f);
    const uint32_t fy = static_cast<uint32_t>((y - y0) * 256.0f + 0.5f);
    auto lerp = [](uint32_t a, uint32_t b, uint32_t weight) {
        const uint32_t rb = (((a & 0x00FF00FF) * (256 - weight) +
                              (b & 0x00FF00FF) * weight) >> 8) & 0x00FF00FF;
        const uint32_t g = (((a & 0x0000FF00) * (256 - weight) +
                             (b & 0x0000FF00) * weight) >> 8) & 0x0000FF00;
        return 0xFF000000 | rb | g;
    };
    const uint32_t* row0 = image.pixels + static_cast<size_t>(y0) * image.stride;
    const uint32_t* row1 = image.pixels + static_cast<size_t>(y1) * image.stride;
    return lerp(lerp(row0[x0], row0[x1], fx), lerp(row1[x0], row1[x1], fx), fy);
}

Color GlassTint(bool dark) {
    return dark ? Rgb(25, 26, 32, 0.80f) : Rgb(249, 249, 252, 0.82f);
}

class GlassPanel {
  public:
    bool Create(bool activatable, bool clickThrough, PCWSTR className, void* param) {
        if (panel_.Hwnd()) {
            return true;
        }
        if (!underlay_.Hwnd() &&
            !underlay_.Create(true, false, kLayerWindowClass, nullptr)) {
            return false;
        }
        if (!panel_.Create(clickThrough, activatable, className, param)) {
            return false;
        }
        StyleWindow();
        return true;
    }

    void Destroy() {
        panel_.Destroy();
        underlay_.Destroy();
    }

    void Configure(bool dark) {
        backdrop_ = ChooseBackdrop();
        dark_ = dark;
        if (panel_.Hwnd()) {
            StyleWindow();
        }
    }

    Backdrop Material() const { return backdrop_; }
    bool Dark() const { return dark_; }

    float Radius(float scale) const { return 8.0f * scale; }
    BYTE Alpha() const { return panel_.Alpha(); }

    void Present(Surface& content, int x, int y, BYTE alpha = 255) {
        x_ = x;
        y_ = y;
        panel_.Present(content, x, y, alpha);
        underlay_.Move(x - margin_, y - margin_);
    }

    void PresentUnderlay(Surface& underlay, int margin, BYTE alpha) {
        margin_ = margin;
        underlay_.Present(underlay, x_ - margin, y_ - margin, alpha);
    }

    void SetAlpha(BYTE alpha) { panel_.SetAlpha(alpha); }
    void SetUnderlayAlpha(BYTE alpha) { underlay_.SetAlpha(alpha); }

    void Move(int x, int y) {
        if (x == x_ && y == y_) {
            return;
        }
        x_ = x;
        y_ = y;
        constexpr UINT kFlags = SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
        HDWP defer = BeginDeferWindowPos(2);
        if (defer) {
            defer = DeferWindowPos(defer, panel_.Hwnd(), nullptr, x, y, 0, 0, kFlags);
        }
        if (defer) {
            defer = DeferWindowPos(defer, underlay_.Hwnd(), nullptr, x - margin_,
                                   y - margin_, 0, 0, kFlags);
        }
        if (defer) {
            EndDeferWindowPos(defer);
        }
        panel_.SetPosition(x, y);
        underlay_.SetPosition(x - margin_, y - margin_);
    }

    void FollowPanel(int x, int y) {
        x_ = x;
        y_ = y;
        panel_.SetPosition(x, y);
        underlay_.Move(x - margin_, y - margin_);
    }

    void Show(bool activate) {
        panel_.Show(activate);
        underlay_.Show();
        SetWindowPos(underlay_.Hwnd(), panel_.Hwnd(), 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }

    void Hide() {
        panel_.Hide();
        underlay_.Hide();
    }

    bool Visible() const { return panel_.Visible(); }
    HWND Hwnd() const { return panel_.Hwnd(); }
    HWND UnderlayHwnd() const { return underlay_.Hwnd(); }
    int X() const { return x_; }
    int Y() const { return y_; }

  private:
    void StyleWindow() {
        const Color tint = GlassTint(dark_);
        ConfigurePixelWindow(panel_.Hwnd(), backdrop_ == Backdrop::Blur ? &tint : nullptr);
    }

    LayeredWindow panel_;
    LayeredWindow underlay_;
    Backdrop backdrop_ = Backdrop::None;
    bool dark_ = false;
    int x_ = 0;
    int y_ = 0;
    int margin_ = 0;
};

void PaintPanelBase(Surface& s, const GlassPanel& panel, float scale) {
    const float w = static_cast<float>(s.Width());
    const float h = static_cast<float>(s.Height());
    const bool dark = panel.Dark();
    const float radius = panel.Radius(scale);
    if (panel.Material() == Backdrop::Blur) {
        FillRoundRect(s, 0, 0, w, h, radius, GlassTint(dark));
    } else {
        FillRoundRectGradient(s, 0, 0, w, h, radius,
                              dark ? Rgb(40, 41, 47, 0.985f) : Rgb(252, 252, 253, 0.985f),
                              dark ? Rgb(32, 33, 38, 0.985f) : Rgb(244, 245, 248, 0.985f));
    }
    StrokeRoundRect(s, 0.5f, 0.5f, w - 0.5f, h - 0.5f, radius - 0.5f, 0.8f,
                    dark ? WithAlpha(kWhite, 0.14f) : WithAlpha(kBlack, 0.10f));
}

std::vector<float> BlurCoverage(std::vector<float> mask, int width, int height, float sigma);

void PaintPanelUnderlay(Surface& s,
                        int w,
                        int h,
                        int margin,
                        float radius,
                        float scale,
                        bool dark,
                        float glow,
                        float phase) {
    if (!s.Resize(w + margin * 2, h + margin * 2)) return;
    const float l = static_cast<float>(margin);
    const float t = static_cast<float>(margin);
    const float r = l + w;
    const float b = t + h;
    const int width = s.Width(), height = s.Height();
    std::vector<float> body(static_cast<size_t>(width) * height, 0);
    std::vector<float> emission(body.size(), 0);
    const float emitterWidth = 1.8f * scale;
    for (int y = margin; y < margin + h; y++) {
        const float v = Clamp01((y + 0.5f - t) / h);
        const float weight = 0.12f + 0.88f * v * v * (3.0f - 2.0f * v);
        for (int x = margin; x < margin + w; x++) {
            const float distance = SdRoundRect(x + 0.5f, y + 0.5f, l, t, r, b, radius);
            const float coverage = Clamp01(0.5f - distance);
            const size_t index = static_cast<size_t>(y) * width + x;
            body[index] = coverage;
            emission[index] = coverage * Clamp01(emitterWidth + distance + 0.5f) * weight;
        }
    }
    const float tightSigma = 3.8f * scale, softSigma = 9.0f * scale, wideSigma = 17.0f * scale;
    const auto tight = BlurCoverage(emission, width, height, tightSigma);
    const auto soft = BlurCoverage(emission, width, height, softSigma);
    const auto wide = BlurCoverage(emission, width, height, wideSigma);
    const float normalize = 2.506628f / emitterWidth;
    const auto shadow = BlurCoverage(body, width, height, 16.0f * scale);
    const auto contact = BlurCoverage(body, width, height, 2.0f * scale);
    const int shadowOffset = static_cast<int>(lroundf(6 * scale));
    const int contactOffset = static_cast<int>(lroundf(2 * scale));
    const float cx = (l + r) * 0.5f;
    const float cy = (t + b) * 0.5f;
    for (int y = 0; y < height; y++) {
        uint32_t* row = s.Row(y);
        const float py = y + 0.5f;
        for (int x = 0; x < width; x++) {
            const float px = x + 0.5f;
            const size_t index = static_cast<size_t>(y) * width + x;
            const float outside = 1.0f - body[index];
            if (outside <= 0) continue;
            const float light = Clamp01(glow * normalize * (
                0.46f * tightSigma * tight[index] + 0.18f * softSigma * soft[index] +
                0.07f * wideSigma * wide[index]));
            const float shadowAlpha = Clamp01(
                (y >= shadowOffset ? shadow[static_cast<size_t>(y - shadowOffset) * width + x] : 0) *
                    (dark ? 0.26f : 0.16f) +
                (y >= contactOffset ? contact[static_cast<size_t>(y - contactOffset) * width + x] : 0) *
                    (dark ? 0.16f : 0.10f));
            const float a = (light + shadowAlpha * (1 - light)) * outside;
            if (a <= 0) continue;
            const float hue = g_glow.rainbow
                ? FastAtan2(py - cy, (px - cx) * (b - t) / (r - l)) / (2 * kPi) + phase : 0;
            const Color color = g_glow.At(hue);
            uint32_t noise = static_cast<uint32_t>(x) * 0x9E3779B9u ^ static_cast<uint32_t>(y) * 0x85EBCA6Bu;
            noise ^= noise >> 16;
            noise *= 0x7FEB352Du;
            noise ^= noise >> 15;
            const float threshold = ((noise & 65535) + 0.5f) / 65536.0f;
            const uint32_t alpha = static_cast<uint32_t>(a * 255 + threshold);
            auto channel = [&](float c) {
                return std::min(alpha, static_cast<uint32_t>(Clamp01(c * light * outside) * 255 + threshold));
            };
            row[x] = (alpha << 24) | (channel(color.r) << 16) | (channel(color.g) << 8) | channel(color.b);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// The Magic Pointer

struct PointerFrame {
    float scale;    // Pixels per design unit.
    float phase;    // Drift of the glow colors, 0..1.
    float pop;      // Entrance of the sparkle, 0..1.
    float glow;     // Strength of the glow, 0..1.
    float breathe;  // Gentle pulse, 0..1, wraps.
};

struct ArrowGeometry {
    Vec2 points[4];  // Tip, right wing, notch, left wing.
    Vec2 center;
    Vec2 axis;
    float length;
};

const ArrowGeometry& GetArrow() {
    static const ArrowGeometry arrow = [] {
        const float angle = 36.0f * kPi / 180.0f;
        const Vec2 along{sinf(angle), cosf(angle)};
        const Vec2 across{cosf(angle), -sinf(angle)};
        const float length = 22.0f;
        const float halfWidth = 9.6f;
        const float notch = 0.72f;
        ArrowGeometry g;
        g.points[0] = {0, 0};
        g.points[1] = {along.x * length + across.x * halfWidth,
                       along.y * length + across.y * halfWidth};
        g.points[2] = {along.x * length * notch, along.y * length * notch};
        g.points[3] = {along.x * length - across.x * halfWidth,
                       along.y * length - across.y * halfWidth};
        g.center = {along.x * length * 0.55f, along.y * length * 0.55f};
        g.axis = along;
        g.length = length;
        return g;
    }();
    return arrow;
}

constexpr float kArrowRound = 2.3f;
constexpr float kGlowTight = 2.8f;
constexpr float kGlowWide = 8.5f;
constexpr Vec2 kSparkleCenter{11.5f, -9.5f};
constexpr float kSparkleRadius = 7.2f;
constexpr float kSparkleGlowSigma = 4.6f;

std::vector<float> BlurCoverage(std::vector<float> mask, int width, int height, float sigma) {
    int lower = std::max(1, static_cast<int>(floorf(sqrtf(4.0f * sigma * sigma + 1.0f))));
    if (!(lower & 1)) {
        lower--;
    }
    const int lowerPasses = std::clamp(static_cast<int>(lroundf(
        (12.0f * sigma * sigma - 3.0f * lower * lower - 12.0f * lower - 9.0f) /
        (-4.0f * lower - 4.0f))), 0, 3);
    std::vector<float> horizontal(mask.size());
    std::vector<float> columnSums(width);
    for (int pass = 0; pass < 3; pass++) {
        const int diameter = pass < lowerPasses ? lower : lower + 2;
        const int radius = diameter / 2;
        for (int y = 0; y < height; y++) {
            const size_t row = static_cast<size_t>(y) * width;
            float sum = 0;
            for (int x = 0; x <= std::min(radius, width - 1); x++) {
                sum += mask[row + x];
            }
            for (int x = 0; x < width; x++) {
                horizontal[row + x] = std::max(0.0f, sum / diameter);
                if (x - radius >= 0) sum -= mask[row + x - radius];
                if (x + radius + 1 < width) sum += mask[row + x + radius + 1];
            }
        }
        std::fill(columnSums.begin(), columnSums.end(), 0.0f);
        for (int y = 0; y <= std::min(radius, height - 1); y++) {
            const float* row = horizontal.data() + static_cast<size_t>(y) * width;
            for (int x = 0; x < width; x++) columnSums[x] += row[x];
        }
        for (int y = 0; y < height; y++) {
            float* row = mask.data() + static_cast<size_t>(y) * width;
            const float* leaving = y >= radius
                ? horizontal.data() + static_cast<size_t>(y - radius) * width : nullptr;
            const float* entering = y + radius + 1 < height
                ? horizontal.data() + static_cast<size_t>(y + radius + 1) * width : nullptr;
            for (int x = 0; x < width; x++) {
                row[x] = std::max(0.0f, columnSums[x] / diameter);
                if (leaving) columnSums[x] -= leaving[x];
                if (entering) columnSums[x] += entering[x];
            }
        }
    }
    return mask;
}

void RenderPointer(const PointerFrame& f,
                   std::vector<uint32_t>& pixels,
                   int& width,
                   int& height,
                   int& hotX,
                   int& hotY) {
    const ArrowGeometry& arrow = GetArrow();
    const float glowReach = kGlowWide * 3.2f;
    const float sparkleReach = kSparkleRadius * 1.25f + kSparkleGlowSigma * 3.2f;

    float minX = 0, minY = 0, maxX = 0, maxY = 0;
    for (const Vec2& p : arrow.points) {
        minX = std::min(minX, p.x);
        minY = std::min(minY, p.y);
        maxX = std::max(maxX, p.x);
        maxY = std::max(maxY, p.y);
    }
    minX -= kArrowRound + glowReach;
    minY -= kArrowRound + glowReach;
    maxX += kArrowRound + glowReach;
    maxY += kArrowRound + glowReach;
    minX = std::min(minX, kSparkleCenter.x - sparkleReach);
    minY = std::min(minY, kSparkleCenter.y - sparkleReach);
    maxX = std::max(maxX, kSparkleCenter.x + sparkleReach);
    maxY = std::max(maxY, kSparkleCenter.y + sparkleReach);

    const float s = std::min(f.scale, 253.0f / std::max(maxX - minX, maxY - minY));
    hotX = static_cast<int>(ceilf(-minX * s));
    hotY = static_cast<int>(ceilf(-minY * s));
    width = hotX + static_cast<int>(ceilf(maxX * s)) + 1;
    height = hotY + static_cast<int>(ceilf(maxY * s)) + 1;
    pixels.assign(static_cast<size_t>(width) * height, 0);

    const float pulse = sinf(2.0f * kPi * f.breathe);
    const float pop = static_cast<float>(EaseInOutCubic(f.pop));
    const float sparkleRadius = kSparkleRadius * pop * (1.0f + 0.025f * pulse);
    const float sparkleAngle =
        (1.0f - static_cast<float>(EaseOutCubic(f.pop))) * kPi * 0.5f +
        0.035f * sinf(2.0f * kPi * f.breathe);
    const float sparkleOpacity = Clamp01(f.pop * 2.5f);
    const float glow = f.glow * (0.62f + 0.38f * pulse);
    const float spread = 1.0f + 0.07f * pulse;
    const float tight = kGlowTight * spread;
    const float wide = kGlowWide * spread;
    const float sparkleSigma = kSparkleGlowSigma * spread;
    const Vec2 shadowOffset{0.65f, 1.7f};
    const Color shadow = WithAlpha(kBlack, 0.24f);
    const Color rim = WithAlpha(Mix(g_glow.Base(), kBlack, 0.60f), 0.28f);
    const Color bodyBottom = Rgb(242, 244, 248);

    auto coverage = [&](Vec2 p, float d, auto distance) {
        if (fabsf(d * s) >= 1.0f) {
            return Clamp01(0.5f - d * s);
        }
        float sum = 0;
        for (float oy : {-0.25f, 0.25f}) {
            for (float ox : {-0.25f, 0.25f}) {
                sum += Clamp01(0.5f - distance({p.x + ox / s, p.y + oy / s}) * s * 2.0f);
            }
        }
        return sum * 0.25f;
    };

    std::vector<float> sparkleMask(pixels.size(), 0);
    if (sparkleRadius > 0.05f) {
        const float reach = sparkleRadius * 1.25f + 1.0f / s;
        const int firstX = std::max(0, static_cast<int>(floorf(hotX + (kSparkleCenter.x - reach) * s)));
        const int lastX = std::min(width, static_cast<int>(ceilf(hotX + (kSparkleCenter.x + reach) * s)));
        const int firstY = std::max(0, static_cast<int>(floorf(hotY + (kSparkleCenter.y - reach) * s)));
        const int lastY = std::min(height, static_cast<int>(ceilf(hotY + (kSparkleCenter.y + reach) * s)));
        for (int y = firstY; y < lastY; y++) {
            for (int x = firstX; x < lastX; x++) {
                const Vec2 p{(x + 0.5f - hotX) / s, (y + 0.5f - hotY) / s};
                const float d = SdSparkle(p, kSparkleCenter.x, kSparkleCenter.y,
                                          sparkleRadius, sparkleAngle);
                sparkleMask[static_cast<size_t>(y) * width + x] = sparkleOpacity * coverage(p, d, [&](Vec2 q) {
                    return SdSparkle(q, kSparkleCenter.x, kSparkleCenter.y, sparkleRadius, sparkleAngle);
                });
            }
        }
    }
    const auto sparkleTight = BlurCoverage(sparkleMask, width, height, 1.1f * s);
    const auto sparkleWide = BlurCoverage(sparkleMask, width, height, sparkleSigma * s);
    const auto sparkleShadow = BlurCoverage(sparkleMask, width, height, 1.3f * s);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            const Vec2 p{(x + 0.5f - hotX) / s, (y + 0.5f - hotY) / s};
            uint32_t px = 0;

            const float dArrow = SdPolygon(arrow.points, 4, p) - kArrowRound;
            const float dShadow =
                SdPolygon(arrow.points, 4,
                          {p.x - shadowOffset.x, p.y - shadowOffset.y}) - kArrowRound;
            BlendColor(px, shadow, SoftCoverage(dShadow, 1.8f));

            const size_t index = static_cast<size_t>(y) * width + x;
            const int shadowX = x - static_cast<int>(lroundf(0.4f * s));
            const int shadowY = y - static_cast<int>(lroundf(s));
            if (shadowX >= 0 && shadowY >= 0) {
                BlendColor(px, WithAlpha(kBlack, 0.19f),
                           sparkleShadow[static_cast<size_t>(shadowY) * width + shadowX]);
            }

            if (glow > 0.0f && dArrow < glowReach) {
                const float d = std::max(dArrow, 0.0f);
                const float a = glow *
                    (0.38f * expf(-0.5f * d * d / (tight * tight)) +
                     0.68f * SoftCoverage(dArrow, wide));
                const Color color = g_glow.rainbow
                    ? g_glow.At(FastAtan2(p.y - arrow.center.y, p.x - arrow.center.x) /
                                    (2.0f * kPi) + f.phase) : g_glow.Base();
                BlendColor(px, color, a);
            }

            const float starGlow = glow * (0.95f * sparkleTight[index] + 1.45f * sparkleWide[index]);
            if (starGlow > 0.001f) {
                const Color color = g_glow.rainbow
                    ? g_glow.At(FastAtan2(p.y - kSparkleCenter.y, p.x - kSparkleCenter.x) /
                                    (2.0f * kPi) + f.phase + 0.33f) : g_glow.Base();
                BlendColor(px, color, starGlow);
            }

            const float body = coverage(p, dArrow, [&](Vec2 q) {
                return SdPolygon(arrow.points, 4, q) - kArrowRound;
            });
            if (body > 0.0f) {
                const float along = Clamp01((p.x * arrow.axis.x + p.y * arrow.axis.y) /
                                            arrow.length);
                BlendColor(px, Mix(kWhite, bodyBottom, along), body);
                const float inner = coverage(p, dArrow + 0.55f, [&](Vec2 q) {
                    return SdPolygon(arrow.points, 4, q) - kArrowRound + 0.55f;
                });
                BlendColor(px, rim, std::max(0.0f, body - inner));
            }
            if (sparkleMask[index] > 0) {
                const float starCoverage = sparkleMask[index];
                if (starCoverage > 0.0f) {
                    const float r = sqrtf((p.x - kSparkleCenter.x) * (p.x - kSparkleCenter.x) +
                                          (p.y - kSparkleCenter.y) * (p.y - kSparkleCenter.y));
                    const float highlight = expf(-r * r /
                                                  (sparkleRadius * sparkleRadius * 0.23f));
                    const Color tint = Mix(g_glow.At(f.phase), kWhite,
                                           0.80f + 0.16f * highlight);
                    BlendColor(px, tint, starCoverage);
                }
            }
            pixels[static_cast<size_t>(y) * width + x] = px;
        }
    }
}

std::wstring ExpandVariables(const std::wstring& text);

struct CursorImage {
    int width = 0;
    int height = 0;
    int hotX = 0;
    int hotY = 0;
    std::vector<uint32_t> pixels;
};

struct CursorEntry {
    int width;
    int height;
    int bits;
    int hotX;
    int hotY;
    size_t offset;
    size_t size;
};

struct CursorStep {
    size_t frame;
    double end;
};

struct CursorFile {
    std::vector<uint8_t> bytes;
    std::vector<std::vector<CursorEntry>> frames;
    std::vector<CursorStep> steps;
};

struct PreparedCursor {
    int width = 0;
    int height = 0;
    int hotX = 0;
    int hotY = 0;
    std::vector<uint32_t> pixels;
    std::vector<uint8_t> glow;
    std::vector<uint8_t> hue;
    RECT reach = {};
};

uint32_t ReadLe(const uint8_t* data, int count) {
    uint32_t value = 0;
    for (int i = 0; i < count; i++) {
        value |= static_cast<uint32_t>(data[i]) << (8 * i);
    }
    return value;
}

bool ReadCursorEntries(const std::vector<uint8_t>& bytes,
                       size_t begin,
                       size_t end,
                       std::vector<CursorEntry>& entries) {
    static const uint8_t kPng[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};
    if (end > bytes.size() || begin >= end || end - begin < 6) {
        return false;
    }
    const uint8_t* base = bytes.data() + begin;
    const size_t length = end - begin;
    const uint32_t type = ReadLe(base + 2, 2);
    const size_t count = ReadLe(base + 4, 2);
    if (ReadLe(base, 2) != 0 || (type != 1 && type != 2) || count == 0 ||
        count > 64 || 6 + 16 * count > length) {
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        const uint8_t* record = base + 6 + 16 * i;
        const size_t size = ReadLe(record + 8, 4);
        const size_t offset = ReadLe(record + 12, 4);
        if (size < 26 || offset > length || size > length - offset) {
            continue;
        }
        const uint8_t* data = base + offset;
        int64_t width;
        int64_t height;
        int bits = 32;
        if (memcmp(data, kPng, sizeof(kPng)) == 0) {
            width = (static_cast<int64_t>(data[16]) << 24) | (data[17] << 16) |
                    (data[18] << 8) | data[19];
            height = (static_cast<int64_t>(data[20]) << 24) | (data[21] << 16) |
                     (data[22] << 8) | data[23];
        } else if (ReadLe(data, 4) >= 40 && ReadLe(data, 4) <= 124 && ReadLe(data + 12, 2) == 1 &&
                   (ReadLe(data + 16, 4) == BI_RGB || ReadLe(data + 16, 4) == BI_BITFIELDS)) {
            int64_t rows = static_cast<int32_t>(ReadLe(data + 8, 4));
            width = static_cast<int32_t>(ReadLe(data + 4, 4));
            height = (rows < 0 ? -rows : rows) / 2;
            bits = static_cast<int>(ReadLe(data + 14, 2));
            if (bits != 1 && bits != 4 && bits != 8 && bits != 16 && bits != 24 && bits != 32) {
                continue;
            }
        } else {
            continue;
        }
        if (width < 1 || width > 512 || height < 1 || height > 512) {
            continue;
        }
        const int w = static_cast<int>(width);
        const int h = static_cast<int>(height);
        const int hotX = type == 2 ? static_cast<int>(ReadLe(record + 4, 2)) : w / 2;
        const int hotY = type == 2 ? static_cast<int>(ReadLe(record + 6, 2)) : h / 2;
        entries.push_back({w, h, bits, std::min(hotX, w - 1), std::min(hotY, h - 1),
                           begin + offset, size});
    }
    return !entries.empty();
}

bool ReadAnimatedCursor(CursorFile& file) {
    const std::vector<uint8_t>& bytes = file.bytes;
    uint32_t defaultRate = 6;
    std::vector<uint32_t> rates;
    std::vector<uint32_t> sequence;
    size_t position = 12;
    while (position + 8 <= bytes.size()) {
        const uint8_t* chunk = bytes.data() + position;
        const size_t body = position + 8;
        const size_t size = std::min<size_t>(ReadLe(chunk + 4, 4), bytes.size() - body);
        if (memcmp(chunk, "anih", 4) == 0 && size >= 36) {
            defaultRate = ReadLe(bytes.data() + body + 28, 4);
        } else if (memcmp(chunk, "rate", 4) == 0 || memcmp(chunk, "seq ", 4) == 0) {
            std::vector<uint32_t>& list = chunk[0] == 'r' ? rates : sequence;
            for (size_t i = 0; i + 4 <= size && list.size() < 4096; i += 4) {
                list.push_back(ReadLe(bytes.data() + body + i, 4));
            }
        } else if (memcmp(chunk, "LIST", 4) == 0 && size >= 4 &&
                   memcmp(bytes.data() + body, "fram", 4) == 0) {
            const size_t listEnd = body + size;
            for (size_t sub = body + 4; sub + 8 <= listEnd && file.frames.size() < 512;) {
                const size_t subSize =
                    std::min<size_t>(ReadLe(bytes.data() + sub + 4, 4), listEnd - sub - 8);
                if (memcmp(bytes.data() + sub, "icon", 4) == 0) {
                    std::vector<CursorEntry> entries;
                    ReadCursorEntries(bytes, sub + 8, sub + 8 + subSize, entries);
                    file.frames.push_back(std::move(entries));
                }
                sub += 8 + subSize + (subSize & 1);
            }
        }
        position = body + size + (size & 1);
    }
    const size_t count = sequence.empty() ? file.frames.size() : sequence.size();
    double end = 0;
    for (size_t i = 0; i < count; i++) {
        const size_t frame = sequence.empty() ? i : sequence[i];
        if (frame >= file.frames.size() || file.frames[frame].empty()) {
            continue;
        }
        end += std::clamp<uint32_t>(i < rates.size() ? rates[i] : defaultRate, 1, 600) *
               (1000.0 / 60.0);
        file.steps.push_back({frame, end});
    }
    return !file.steps.empty();
}

bool ReadCursorFile(CursorFile& file) {
    const std::vector<uint8_t>& bytes = file.bytes;
    if (bytes.size() > 12 && memcmp(bytes.data(), "RIFF", 4) == 0 &&
        memcmp(bytes.data() + 8, "ACON", 4) == 0) {
        return ReadAnimatedCursor(file);
    }
    std::vector<CursorEntry> entries;
    if (!ReadCursorEntries(bytes, 0, bytes.size(), entries)) {
        return false;
    }
    file.frames.push_back(std::move(entries));
    file.steps.push_back({0, 1000.0});
    return true;
}

std::shared_ptr<const CursorFile> LoadCustomCursor(const std::wstring& setting) {
    std::wstring path = Trim(setting);
    if (path.size() > 1 && path.front() == L'"' && path.back() == L'"') {
        path = Trim(path.substr(1, path.size() - 2));
    }
    if (path.empty()) {
        return nullptr;
    }
    path = ExpandVariables(path);
    HANDLE handle = CreateFileW(path.c_str(), GENERIC_READ,
                                FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Couldn't open the custom cursor %s (error %u)", path.c_str(), GetLastError());
        return nullptr;
    }
    auto file = std::make_shared<CursorFile>();
    LARGE_INTEGER size{};
    bool loaded = GetFileSizeEx(handle, &size) && size.QuadPart >= 22 &&
                  size.QuadPart <= 16 * 1024 * 1024;
    if (loaded) {
        DWORD read = 0;
        file->bytes.resize(static_cast<size_t>(size.QuadPart));
        loaded = ReadFile(handle, file->bytes.data(), static_cast<DWORD>(size.QuadPart), &read,
                          nullptr) &&
                 read == size.QuadPart;
    }
    CloseHandle(handle);
    if (!loaded) {
        Wh_Log(L"Couldn't read the custom cursor %s", path.c_str());
        return nullptr;
    }
    if (!ReadCursorFile(*file)) {
        Wh_Log(L"%s isn't a cursor file Magic Pointer can use", path.c_str());
        return nullptr;
    }
    Wh_Log(L"Custom cursor %s: %d frame(s), %d step(s)", path.c_str(),
           static_cast<int>(file->frames.size()), static_cast<int>(file->steps.size()));
    return file;
}

bool DecodeCursorEntry(const CursorFile& file, const CursorEntry& entry, CursorImage& image) {
    HICON icon = CreateIconFromResourceEx(
        const_cast<PBYTE>(file.bytes.data() + entry.offset), static_cast<DWORD>(entry.size), TRUE,
        0x00030000, entry.width, entry.height, LR_DEFAULTCOLOR);
    if (!icon) {
        return false;
    }
    ICONINFO info{};
    BITMAP bitmap{};
    bool ok = GetIconInfo(icon, &info) &&
              GetObjectW(info.hbmColor ? info.hbmColor : info.hbmMask, sizeof(bitmap), &bitmap);
    const int width = bitmap.bmWidth;
    const int height = info.hbmColor ? bitmap.bmHeight : bitmap.bmHeight / 2;
    ok = ok && width > 0 && height > 0 && width <= 1024 && height <= 1024;
    HDC dc = ok ? GetDC(nullptr) : nullptr;
    ok = ok && dc;
    auto read = [&](HBITMAP source, int rows, std::vector<uint32_t>& out) {
        BITMAPINFO format{};
        format.bmiHeader.biSize = sizeof(format.bmiHeader);
        format.bmiHeader.biWidth = width;
        format.bmiHeader.biHeight = -rows;
        format.bmiHeader.biPlanes = 1;
        format.bmiHeader.biBitCount = 32;
        format.bmiHeader.biCompression = BI_RGB;
        out.assign(static_cast<size_t>(width) * rows, 0);
        return GetDIBits(dc, source, 0, rows, out.data(), &format, DIB_RGB_COLORS) == rows;
    };
    std::vector<uint32_t> color;
    std::vector<uint32_t> mask;
    if (ok) {
        ok = info.hbmColor ? read(info.hbmColor, height, color) && read(info.hbmMask, height, mask)
                           : read(info.hbmMask, height * 2, mask);
    }
    if (ok) {
        image.width = width;
        image.height = height;
        image.hotX = std::clamp(entry.hotX * width / entry.width, 0, width - 1);
        image.hotY = std::clamp(entry.hotY * height / entry.height, 0, height - 1);
        image.pixels.assign(static_cast<size_t>(width) * height, 0);
        const bool alpha = info.hbmColor && entry.bits == 32 && bitmap.bmBitsPixel == 32 &&
                           std::any_of(color.begin(), color.end(),
                                       [](uint32_t pixel) { return (pixel >> 24) != 0; });
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                const size_t i = static_cast<size_t>(y) * width + x;
                uint32_t pixel;
                if (!info.hbmColor) {
                    const bool andBit = (mask[i] & 0xFFFFFF) != 0;
                    const bool xorBit = (mask[i + static_cast<size_t>(height) * width] & 0xFFFFFF) != 0;
                    pixel = andBit && !xorBit ? 0 : xorBit ? 0xFFFFFFFFu : 0xFF000000u;
                } else if (alpha) {
                    pixel = color[i];
                } else {
                    const uint32_t rgb = color[i] & 0xFFFFFF;
                    pixel = (mask[i] & 0xFFFFFF) && !rgb ? 0 : 0xFF000000u | rgb;
                }
                image.pixels[i] = pixel;
            }
        }
    }
    if (dc) {
        ReleaseDC(nullptr, dc);
    }
    if (info.hbmColor) {
        DeleteObject(info.hbmColor);
    }
    if (info.hbmMask) {
        DeleteObject(info.hbmMask);
    }
    DestroyIcon(icon);
    return ok;
}

std::vector<std::vector<std::pair<int, float>>> ResizeTaps(int from, int to) {
    std::vector<std::vector<std::pair<int, float>>> taps(to);
    const double ratio = static_cast<double>(from) / to;
    for (int i = 0; i < to; i++) {
        if (ratio > 1.0) {
            const double low = i * ratio;
            const double high = (i + 1) * ratio;
            for (int j = static_cast<int>(low); j < from && j < high; j++) {
                taps[i].push_back(
                    {j, static_cast<float>(std::min<double>(high, j + 1) - std::max<double>(low, j))});
            }
        } else {
            const double center = (i + 0.5) * ratio - 0.5;
            const int first = static_cast<int>(floor(center));
            const float fraction = static_cast<float>(center - first);
            taps[i].push_back({std::clamp(first, 0, from - 1), 1.0f - fraction});
            taps[i].push_back({std::clamp(first + 1, 0, from - 1), fraction});
        }
    }
    return taps;
}

std::vector<uint32_t> ResampleCursorImage(const CursorImage& image, int width, int height) {
    std::vector<float> source(image.pixels.size() * 4);
    for (size_t i = 0; i < image.pixels.size(); i++) {
        const uint32_t pixel = image.pixels[i];
        const float alpha = static_cast<float>(pixel >> 24);
        source[i * 4] = ((pixel >> 16) & 255) * alpha / 255.0f;
        source[i * 4 + 1] = ((pixel >> 8) & 255) * alpha / 255.0f;
        source[i * 4 + 2] = (pixel & 255) * alpha / 255.0f;
        source[i * 4 + 3] = alpha;
    }
    const auto columns = ResizeTaps(image.width, width);
    const auto rows = ResizeTaps(image.height, height);
    std::vector<float> across(static_cast<size_t>(width) * image.height * 4);
    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < width; x++) {
            float sum[4] = {};
            float total = 0;
            for (const auto& tap : columns[x]) {
                const float* from = &source[(static_cast<size_t>(y) * image.width + tap.first) * 4];
                for (int c = 0; c < 4; c++) {
                    sum[c] += from[c] * tap.second;
                }
                total += tap.second;
            }
            for (int c = 0; c < 4; c++) {
                across[(static_cast<size_t>(y) * width + x) * 4 + c] = sum[c] / total;
            }
        }
    }
    std::vector<uint32_t> out(static_cast<size_t>(width) * height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float sum[4] = {};
            float total = 0;
            for (const auto& tap : rows[y]) {
                const float* from = &across[(static_cast<size_t>(tap.first) * width + x) * 4];
                for (int c = 0; c < 4; c++) {
                    sum[c] += from[c] * tap.second;
                }
                total += tap.second;
            }
            const uint32_t alpha = static_cast<uint32_t>(std::clamp(sum[3] / total, 0.0f, 255.0f) + 0.5f);
            auto channel = [&](int c) {
                return std::min(alpha, static_cast<uint32_t>(std::clamp(sum[c] / total, 0.0f, 255.0f) + 0.5f));
            };
            out[static_cast<size_t>(y) * width + x] =
                (alpha << 24) | (channel(0) << 16) | (channel(1) << 8) | channel(2);
        }
    }
    return out;
}

std::vector<float> SquaredDistanceToMask(const std::vector<uint8_t>& inside, int width, int height) {
    constexpr float kFar = 1e20f;
    const int longest = std::max(width, height);
    std::vector<float> squared(static_cast<size_t>(width) * height);
    std::vector<float> line(longest);
    std::vector<float> result(longest);
    std::vector<float> bounds(longest + 1);
    std::vector<int> vertex(longest);
    auto transform = [&](int count) {
        int k = 0;
        vertex[0] = 0;
        bounds[0] = -kFar;
        bounds[1] = kFar;
        for (int q = 1; q < count; q++) {
            float cross;
            for (;;) {
                const int p = vertex[k];
                cross = ((line[q] + static_cast<float>(q) * q) - (line[p] + static_cast<float>(p) * p)) /
                        (2.0f * (q - p));
                if (k == 0 || cross > bounds[k]) {
                    break;
                }
                k--;
            }
            k++;
            vertex[k] = q;
            bounds[k] = cross;
            bounds[k + 1] = kFar;
        }
        k = 0;
        for (int q = 0; q < count; q++) {
            while (bounds[k + 1] < q) {
                k++;
            }
            result[q] = static_cast<float>(q - vertex[k]) * (q - vertex[k]) + line[vertex[k]];
        }
    };
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            line[y] = inside[static_cast<size_t>(y) * width + x] ? 0.0f : kFar;
        }
        transform(height);
        for (int y = 0; y < height; y++) {
            squared[static_cast<size_t>(y) * width + x] = result[y];
        }
    }
    for (int y = 0; y < height; y++) {
        std::copy_n(&squared[static_cast<size_t>(y) * width], width, line.begin());
        transform(width);
        std::copy_n(result.begin(), width, &squared[static_cast<size_t>(y) * width]);
    }
    return squared;
}

bool PrepareCursor(const CursorFile& file, size_t frame, float scale, PreparedCursor& out) {
    const std::vector<CursorEntry>& entries = file.frames[frame];
    if (entries.empty()) {
        return false;
    }
    auto longest = [](const CursorEntry& entry) { return std::max(entry.width, entry.height); };
    const CursorEntry& nominal = *std::min_element(
        entries.begin(), entries.end(),
        [&](const CursorEntry& a, const CursorEntry& b) { return longest(a) < longest(b); });
    const float s = std::min(scale, 221.0f / longest(nominal));
    const int width = std::max(1, static_cast<int>(lroundf(nominal.width * s)));
    const int height = std::max(1, static_cast<int>(lroundf(nominal.height * s)));
    const int wanted = std::max(width, height);
    std::vector<const CursorEntry*> order;
    for (const CursorEntry& entry : entries) {
        order.push_back(&entry);
    }
    std::stable_sort(order.begin(), order.end(), [&](const CursorEntry* a, const CursorEntry* b) {
        const bool aFits = longest(*a) >= wanted;
        const bool bFits = longest(*b) >= wanted;
        if (aFits != bFits) {
            return aFits;
        }
        if (longest(*a) != longest(*b)) {
            return aFits == (longest(*a) < longest(*b));
        }
        return a->bits > b->bits;
    });
    CursorImage image;
    bool decoded = false;
    for (size_t i = 0; i < order.size() && !decoded; i++) {
        decoded = DecodeCursorEntry(file, *order[i], image);
    }
    if (!decoded) {
        return false;
    }

    const int fullMargin = static_cast<int>(ceilf(kGlowWide * 3.2f * s));
    const int margin = std::max(0, std::min(fullMargin, (253 - wanted) / 2));
    out.width = width + margin * 2;
    out.height = height + margin * 2;
    out.hotX = margin + std::clamp(static_cast<int>(lroundf(image.hotX * static_cast<float>(width) / image.width)),
                                   0, width - 1);
    out.hotY = margin + std::clamp(static_cast<int>(lroundf(image.hotY * static_cast<float>(height) / image.height)),
                                   0, height - 1);
    const std::vector<uint32_t> picture = ResampleCursorImage(image, width, height);
    const size_t total = static_cast<size_t>(out.width) * out.height;
    out.pixels.assign(total, 0);
    for (int y = 0; y < height; y++) {
        std::copy_n(&picture[static_cast<size_t>(y) * width], width,
                    &out.pixels[static_cast<size_t>(y + margin) * out.width + margin]);
    }

    uint32_t strongest = 0;
    double sumX = 0;
    double sumY = 0;
    double sumAlpha = 0;
    RECT bounds = {out.width, out.height, 0, 0};
    for (int y = 0; y < out.height; y++) {
        for (int x = 0; x < out.width; x++) {
            const uint32_t alpha = out.pixels[static_cast<size_t>(y) * out.width + x] >> 24;
            strongest = std::max(strongest, alpha);
            sumAlpha += alpha;
            sumX += alpha * (x + 0.5);
            sumY += alpha * (y + 0.5);
            if (alpha) {
                bounds = {std::min<LONG>(bounds.left, x), std::min<LONG>(bounds.top, y),
                          std::max<LONG>(bounds.right, x + 1), std::max<LONG>(bounds.bottom, y + 1)};
            }
        }
    }
    if (sumAlpha > 0) {
        out.reach = {std::max(0, out.hotX - static_cast<int>(bounds.left)),
                     std::max(0, out.hotY - static_cast<int>(bounds.top)),
                     std::max(0, static_cast<int>(bounds.right) - out.hotX),
                     std::max(0, static_cast<int>(bounds.bottom) - out.hotY)};
    }
    const float centerX = sumAlpha > 0 ? static_cast<float>(sumX / sumAlpha) : out.width * 0.5f;
    const float centerY = sumAlpha > 0 ? static_cast<float>(sumY / sumAlpha) : out.height * 0.5f;
    const uint32_t threshold = std::clamp<uint32_t>(strongest / 2, 1, 128);
    std::vector<uint8_t> inside(total);
    for (size_t i = 0; i < total; i++) {
        inside[i] = (out.pixels[i] >> 24) >= threshold;
    }
    const std::vector<float> squared = SquaredDistanceToMask(inside, out.width, out.height);

    const float tight = kGlowTight * s;
    const float wide = kGlowWide * s;
    const int levels = static_cast<int>(ceilf(wide * 13.6f)) + 2;
    std::vector<float> falloff(levels);
    for (int i = 0; i < levels; i++) {
        const float d = i * 0.25f;
        falloff[i] =
            Clamp01(0.38f * expf(-0.5f * d * d / (tight * tight)) + 0.68f * SoftCoverage(d, wide)) * 255.0f;
    }
    const float limit = (levels - 1) / 4.0f + 0.5f;
    out.glow.assign(total, 0);
    out.hue.assign(total, 0);
    for (int y = 0; y < out.height; y++) {
        for (int x = 0; x < out.width; x++) {
            const size_t i = static_cast<size_t>(y) * out.width + x;
            if (squared[i] < limit * limit) {
                const float position = std::max(0.0f, sqrtf(squared[i]) - 0.5f) * 4.0f;
                const int index = std::min(levels - 2, static_cast<int>(position));
                float value = falloff[index] + (falloff[index + 1] - falloff[index]) * std::min(1.0f, position - index);
                if (margin < fullMargin) {
                    const float edge = std::min(std::min(x + 0.5f, out.width - x - 0.5f),
                                                std::min(y + 0.5f, out.height - y - 0.5f));
                    const float u = Clamp01(edge / std::max(margin, 1));
                    value *= u * u * (3.0f - 2.0f * u);
                }
                out.glow[i] = static_cast<uint8_t>(value + 0.5f);
            }
            const float turn = FastAtan2(y + 0.5f - centerY, x + 0.5f - centerX) / (2.0f * kPi);
            out.hue[i] = static_cast<uint8_t>(static_cast<int>((turn + 1.0f) * 256.0f) & 255);
        }
    }
    return true;
}

HCURSOR CursorFromPixels(const uint32_t* pixels,
                         int width,
                         int height,
                         int hotX,
                         int hotY) {
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP color =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!color || !bits) {
        if (color) {
            DeleteObject(color);
        }
        return nullptr;
    }

    uint32_t* out = static_cast<uint32_t*>(bits);
    for (size_t i = 0; i < static_cast<size_t>(width) * height; i++) {
        const uint32_t p = pixels[i];
        const uint32_t a = p >> 24;
        if (!a) {
            out[i] = 0;
            continue;
        }
        auto channel = [&](int shift) {
            return std::min<uint32_t>(255, (((p >> shift) & 255) * 255 + a / 2) / a);
        };
        out[i] = (a << 24) | (channel(16) << 16) | (channel(8) << 8) | channel(0);
    }
    GdiFlush();

    const int maskStride = ((width + 15) / 16) * 2;
    std::vector<uint8_t> maskBits(static_cast<size_t>(maskStride) * height, 0);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (!(pixels[static_cast<size_t>(y) * width + x] >> 24)) {
                maskBits[static_cast<size_t>(y) * maskStride + x / 8] |= 0x80 >> (x & 7);
            }
        }
    }
    HBITMAP mask = CreateBitmap(width, height, 1, 1, maskBits.data());
    ICONINFO iconInfo{};
    iconInfo.fIcon = FALSE;
    iconInfo.xHotspot = static_cast<DWORD>(hotX);
    iconInfo.yHotspot = static_cast<DWORD>(hotY);
    iconInfo.hbmMask = mask;
    iconInfo.hbmColor = color;
    HCURSOR cursor = mask ? CreateIconIndirect(&iconInfo) : nullptr;
    DeleteObject(color);
    if (mask) {
        DeleteObject(mask);
    }
    return cursor;
}

HCURSOR CreatePointerCursor(const PointerFrame& frame) {
    std::vector<uint32_t> pixels;
    int width, height, hotX, hotY;
    RenderPointer(frame, pixels, width, height, hotX, hotY);
    return CursorFromPixels(pixels.data(), width, height, hotX, hotY);
}

HCURSOR RenderCustomCursor(const PreparedCursor& frame, float glow, float phase) {
    uint32_t colors[256];
    for (int i = 0; i < 256; i++) {
        colors[i] = PackPremultiplied(g_glow.At(i / 256.0f), 1.0f);
    }
    const int shift = static_cast<int>(lroundf(phase * 256.0f));
    const uint32_t strength = static_cast<uint32_t>(Clamp01(glow) * 256.0f + 0.5f);
    std::vector<uint32_t> pixels(frame.pixels.size());
    for (size_t i = 0; i < pixels.size(); i++) {
        uint32_t pixel = 0;
        const uint32_t alpha = (frame.glow[i] * strength + 128) >> 8;
        if (alpha) {
            pixel = ScalePremultiplied(colors[g_glow.rainbow ? (frame.hue[i] + shift) & 255 : 0], alpha);
        }
        BlendOver(pixel, frame.pixels[i]);
        pixels[i] = pixel;
    }
    return CursorFromPixels(pixels.data(), frame.width, frame.height, frame.hotX, frame.hotY);
}

class PointerCursors {
  public:
    ~PointerCursors() { Clear(); }

    void SetCustom(std::shared_ptr<const CursorFile> file) {
        Invalidate();
        custom_ = std::move(file);
    }

    RECT Reach() const {
        RECT reach{};
        for (const auto& frame : prepared_) {
            if (frame) {
                reach = {std::max(reach.left, frame->reach.left), std::max(reach.top, frame->reach.top),
                         std::max(reach.right, frame->reach.right),
                         std::max(reach.bottom, frame->reach.bottom)};
            }
        }
        return reach;
    }

    void SetScale(float scale) {
        if (fabsf(scale - scale_) < 0.01f) {
            return;
        }
        Invalidate();
        scale_ = scale;
    }

    void Invalidate() {
        for (HCURSOR& cursor : loop_) {
            if (cursor) {
                retired_.push_back(cursor);
                cursor = nullptr;
            }
        }
        if (customCursor_) {
            retired_.push_back(customCursor_);
            customCursor_ = nullptr;
        }
        prepared_.clear();
        customKey_ = -1;
    }

    void StartPop(double now) {
        popStart_ = now;
        popFrameAt_ = -1e9;
        animationStart_ = now;
    }

    void ReleaseRetired(HCURSOR onScreen) {
        for (HCURSOR cursor : retired_) {
            if (cursor != onScreen) {
                DestroyCursor(cursor);
            }
        }
        retired_.clear();
    }

    HCURSOR Current(double now) {
        if (custom_) {
            if (HCURSOR cursor = CurrentCustom(now)) {
                return cursor;
            }
        }
        const double loopT = fmod(now, kLoopMs) / kLoopMs;
        const double sincePop = now - popStart_;
        if (sincePop >= 0 && sincePop < kPopMs) {
            if (transient_ && now - popFrameAt_ < popCostMs_ * 2.0) {
                return transient_;
            }
            PointerFrame frame{scale_, static_cast<float>(loopT),
                               static_cast<float>(sincePop / kPopMs),
                               static_cast<float>(EaseOutCubic(sincePop / 260.0)),
                               static_cast<float>(loopT)};
            const double started = NowMs();
            if (HCURSOR cursor = CreatePointerCursor(frame)) {
                popCostMs_ = NowMs() - started;
                popFrameAt_ = now;
                if (transient_) {
                    retired_.push_back(transient_);
                }
                transient_ = cursor;
                return cursor;
            }
        }

        if (transient_) {
            retired_.push_back(transient_);
            transient_ = nullptr;
        }
        const int index = static_cast<int>(loopT * kLoopFrames) % kLoopFrames;
        if (!loop_[index]) {
            const float t = static_cast<float>(index) / kLoopFrames;
            loop_[index] = CreatePointerCursor({scale_, t, 1.0f, 1.0f, t});
        }
        return loop_[index] ? loop_[index] : LoadCursorW(nullptr, IDC_ARROW);
    }

    double NextChange(double now) const {
        if (now - popStart_ < kPopMs) {
            return 15.0;
        }
        const double frameMs = kLoopMs / kLoopFrames;
        return frameMs - fmod(now, frameMs) + 0.5;
    }

    void Clear() {
        for (HCURSOR& cursor : loop_) {
            if (cursor) {
                DestroyCursor(cursor);
                cursor = nullptr;
            }
        }
        if (transient_) {
            DestroyCursor(transient_);
            transient_ = nullptr;
        }
        if (customCursor_) {
            DestroyCursor(customCursor_);
            customCursor_ = nullptr;
        }
        prepared_.clear();
        customKey_ = -1;
        for (HCURSOR cursor : retired_) {
            DestroyCursor(cursor);
        }
        retired_.clear();
    }

  private:
    static constexpr int kLoopFrames = 192;
    static constexpr double kLoopMs = kGlowPeriodMs;
    static constexpr double kPopMs = 420.0;

    HCURSOR CurrentCustom(double now) {
        const CursorFile& file = *custom_;
        const double loopT = fmod(now, kLoopMs) / kLoopMs;
        const double sincePop = now - popStart_;
        const bool popping = sincePop >= 0 && sincePop < kPopMs;
        const int glowIndex = static_cast<int>(loopT * kLoopFrames) % kLoopFrames;
        const double position = fmod(std::max(0.0, now - animationStart_), file.steps.back().end);
        const size_t step = std::min<size_t>(
            std::upper_bound(file.steps.begin(), file.steps.end(), position,
                             [](double time, const CursorStep& candidate) { return time < candidate.end; }) -
                file.steps.begin(),
            file.steps.size() - 1);
        const int64_t key = ((static_cast<int64_t>(step) * kLoopFrames + glowIndex) << 6) +
                            (popping ? 1 + static_cast<int>(sincePop / 16.0) : 0);
        if (customCursor_ && key == customKey_) {
            return customCursor_;
        }
        const size_t frame = file.steps[step].frame;
        if (prepared_.size() != file.frames.size()) {
            prepared_.resize(file.frames.size());
        }
        if (!prepared_[frame]) {
            size_t bytes = 0;
            for (const auto& other : prepared_) {
                bytes += other ? other->pixels.size() * 6 : 0;
            }
            if (bytes > 96 * 1024 * 1024) {
                prepared_.clear();
                prepared_.resize(file.frames.size());
            }
            auto prepared = std::make_unique<PreparedCursor>();
            if (!PrepareCursor(file, frame, scale_, *prepared)) {
                Wh_Log(L"Couldn't prepare the custom cursor");
                custom_.reset();
                return nullptr;
            }
            prepared_[frame] = std::move(prepared);
        }
        const float t = static_cast<float>(glowIndex) / kLoopFrames;
        const float reveal = popping ? static_cast<float>(EaseOutCubic(sincePop / 260.0)) : 1.0f;
        HCURSOR cursor = RenderCustomCursor(*prepared_[frame],
                                            reveal * (0.62f + 0.38f * sinf(2.0f * kPi * t)), t);
        if (!cursor) {
            return nullptr;
        }
        if (customCursor_) {
            retired_.push_back(customCursor_);
        }
        customCursor_ = cursor;
        customKey_ = key;
        return cursor;
    }

    HCURSOR loop_[kLoopFrames] = {};
    HCURSOR transient_ = nullptr;
    std::vector<HCURSOR> retired_;
    float scale_ = 1.0f;
    double popStart_ = -1e9;
    double popFrameAt_ = -1e9;
    double popCostMs_ = 0;
    std::shared_ptr<const CursorFile> custom_;
    std::vector<std::unique_ptr<PreparedCursor>> prepared_;
    HCURSOR customCursor_ = nullptr;
    int64_t customKey_ = -1;
    double animationStart_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// The hint next to the pointer

class HintPill {
  public:
    void Show(POINT cursor, float scale, bool dark, double now) {
        if (!panel_.Create(false, true, kLayerWindowClass, nullptr)) {
            return;
        }
        if (fabsf(scale - scale_) > 0.01f || dark != panel_.Dark() ||
            styleVersion_ != g_styleVersion || !content_.Valid()) {
            scale_ = scale;
            styleVersion_ = g_styleVersion;
            panel_.Configure(dark);
            Render();
        }
        shownAt_ = now;
        state_ = State::In;
        const POINT pos = Placement(cursor);
        panel_.Present(content_, pos.x, pos.y, 0);
        panel_.PresentUnderlay(underlay_, margin_, 0);
        panel_.Show(false);
    }

    void SetReach(const RECT& reach) { reach_ = reach; }

    void Follow(POINT cursor) {
        if (state_ != State::Hidden) {
            const POINT pos = Placement(cursor);
            panel_.Move(pos.x, pos.y);
        }
    }

    void FadeOut(double now) {
        if (state_ == State::In || state_ == State::Shown) {
            state_ = State::Out;
            fadeOutAt_ = now;
        }
    }

    void HideNow() {
        state_ = State::Hidden;
        panel_.Hide();
    }

    double Tick(double now) {
        switch (state_) {
            case State::In: {
                const double t = (now - shownAt_) / 180.0;
                const BYTE alpha = static_cast<BYTE>(EaseOutCubic(t) * 255);
                panel_.SetUnderlayAlpha(static_cast<BYTE>(alpha * GlowBreath(now)));
                panel_.SetAlpha(alpha);
                if (t >= 1.0) {
                    state_ = State::Shown;
                    return 0.0;  // lv: the next vblank (was 60 Hz)
                }
                return 0;
            }
            case State::Out: {
                const double t = (now - fadeOutAt_) / 200.0;
                if (t >= 1.0) {
                    HideNow();
                    return 1e9;
                }
                const BYTE alpha = static_cast<BYTE>((1.0 - t) * 255);
                panel_.SetAlpha(alpha);
                panel_.SetUnderlayAlpha(alpha);
                return 0;
            }
            case State::Shown:
                panel_.SetUnderlayAlpha(static_cast<BYTE>(255.0f * GlowBreath(now) + 0.5f));
                return 0.0;  // lv: the next vblank (was 60 Hz)
            default:
                return 1e9;
        }
    }

    bool Visible() const { return state_ != State::Hidden; }
    double ShownAt() const { return shownAt_; }
    HWND Hwnd() const { return panel_.Hwnd(); }
    HWND UnderlayHwnd() const { return panel_.UnderlayHwnd(); }
    void Destroy() { panel_.Destroy(); }

  private:
    enum class State { Hidden, In, Shown, Out };

    void Render() {
        const float s = scale_;
        const bool dark = panel_.Dark();
        HFONT font = g_fonts.Get(static_cast<int>(lroundf(13.5f * s)), FW_SEMIBOLD);
        const std::wstring hint = TrFormat(
            g_settings.typeToAsk ? Str::HintTextTyping : Str::HintText, AssistantName());
        const int textWidth =
            text_.Width(font, hint.c_str(), static_cast<int>(hint.size()));
        width_ = static_cast<int>(ceilf((10 + 18 + 8 + 14) * s)) + textWidth;
        height_ = static_cast<int>(ceilf(34 * s));
        margin_ = static_cast<int>(ceilf(84 * s));

        Surface foreground;
        if (!foreground.Resize(width_, height_) || !content_.Resize(width_, height_)) {
            return;
        }
        FillSparkleGradient(foreground, (10 + 9) * s, height_ * 0.5f, 7.5f * s,
                            0.0f, 0.05f);
        const RECT textRect{static_cast<LONG>((10 + 18 + 8) * s), 0, width_, height_};
        text_.Draw(foreground, font, hint, textRect,
                   DT_SINGLELINE | DT_VCENTER | DT_LEFT,
                   dark ? WithAlpha(kWhite, 0.96f) : WithAlpha(kBlack, 0.88f));
        PaintPanelBase(content_, panel_, s);
        for (int y = 0; y < height_; y++) {
            for (int x = 0; x < width_; x++) {
                BlendOver(content_.Row(y)[x], foreground.Row(y)[x]);
            }
        }
        PaintPanelUnderlay(underlay_, width_, height_, margin_, panel_.Radius(s), s,
                           dark, dark ? 0.85f : 0.65f, 0.0f);
    }

    POINT Placement(POINT cursor) const {
        const RECT monitor = MonitorRectAt(cursor, false);
        const auto clear = [&](int least, LONG reach) {
            return std::max(static_cast<int>(least * scale_), static_cast<int>(reach + 6 * scale_));
        };
        int x = cursor.x + clear(26, reach_.right);
        int y = cursor.y + clear(26, reach_.bottom);
        if (x + width_ > monitor.right) {
            x = cursor.x - clear(12, reach_.left) - width_;
        }
        if (y + height_ > monitor.bottom) {
            y = cursor.y - clear(20, reach_.top) - height_;
        }
        return {x, y};
    }

    GlassPanel panel_;
    Surface content_;
    Surface underlay_;
    TextPainter text_;
    float scale_ = 0;
    int styleVersion_ = 0;
    int width_ = 0;
    int height_ = 0;
    int margin_ = 0;
    double shownAt_ = 0;
    double fadeOutAt_ = 0;
    RECT reach_{};
    State state_ = State::Hidden;
};

////////////////////////////////////////////////////////////////////////////////
// Raster workers and the selection outline
class RasterWorkers {
  public:
    ~RasterWorkers() { Reset(); }
    void Reset() {
        if (work_) {
            WaitForThreadpoolWorkCallbacks(work_, TRUE);
            CloseThreadpoolWork(work_);
            work_ = nullptr;
        }
        if (pool_) {
            DestroyThreadpoolEnvironment(&environment_);
            CloseThreadpool(pool_);
            pool_ = nullptr;
        }
        renderRow_ = {};
        attempted_ = false;
    }

    void ForRows(int first, int last, const std::function<void(int)>& renderRow, bool parallel,
                 int batchSize = 16) {
        if (parallel && !attempted_) {
            attempted_ = true;
            SYSTEM_INFO system;
            GetSystemInfo(&system);
            workerCount_ = std::min<DWORD>(2, system.dwNumberOfProcessors > 1
                                           ? system.dwNumberOfProcessors - 1 : 0u);
            if (workerCount_) {
                pool_ = CreateThreadpool(nullptr);
                if (pool_) {
                    InitializeThreadpoolEnvironment(&environment_);
                    SetThreadpoolCallbackPool(&environment_, pool_);
                    SetThreadpoolThreadMaximum(pool_, workerCount_);
                    if (SetThreadpoolThreadMinimum(pool_, workerCount_)) {
                        work_ = CreateThreadpoolWork(Callback, this, &environment_);
                    }
                }
            }
        }
        if (!parallel || !work_) {
            for (int y = first; y < last; y++) renderRow(y);
            return;
        }
        renderRow_ = renderRow;
        nextRow_ = first;
        lastRow_ = last;
        batchSize_ = std::max(1, batchSize);
        for (unsigned i = 0; i < workerCount_; i++) SubmitThreadpoolWork(work_);
        Run();
        WaitForThreadpoolWorkCallbacks(work_, FALSE);
        renderRow_ = {};
    }

  private:
    static void CALLBACK Callback(PTP_CALLBACK_INSTANCE, void* context, PTP_WORK) {
        static_cast<RasterWorkers*>(context)->Run();
    }
    void Run() {
        for (;;) {
            const int first = nextRow_.fetch_add(batchSize_, std::memory_order_relaxed);
            if (first >= lastRow_) return;
            for (int y = first; y < std::min(first + batchSize_, lastRow_); y++) renderRow_(y);
        }
    }
    PTP_POOL pool_ = nullptr;
    PTP_WORK work_ = nullptr;
    TP_CALLBACK_ENVIRON environment_{};
    std::function<void(int)> renderRow_;
    std::atomic<int> nextRow_{0};
    int lastRow_ = 0;
    int batchSize_ = 16;
    unsigned workerCount_ = 0;
    bool attempted_ = false;
};

enum class FrameStyle { Hover, Drag, Selected };

float OutlineCoverage(float x, float y, float l, float t, float r, float b,
                      float radius, float border) {
    auto distance = [&](float px, float py) {
        return fabsf(SdRoundRect(px, py, l, t, r, b, radius)) - border * 0.5f;
    };
    const float d = distance(x, y);
    if (fabsf(d) >= 1.0f) return Clamp01(0.5f - d);
    float coverage = 0;
    for (float dy : {-0.25f, 0.25f}) {
        for (float dx : {-0.25f, 0.25f}) {
            coverage += Clamp01(0.5f - distance(x + dx, y + dy) * 2.0f);
        }
    }
    return coverage * 0.25f;
}

class GlowFrame {
  public:
    void Show(const RECT& rect, FrameStyle style, float scale, double now, bool animate) {
        if (!window_.Hwnd() && !window_.Create(true, false, kLayerWindowClass, nullptr)) return;
        const float target[4] = {static_cast<float>(rect.left),
                                 static_cast<float>(rect.top),
                                 static_cast<float>(rect.right),
                                 static_cast<float>(rect.bottom)};
        const bool wasVisible = visible_ && opacityTo_ > 0;
        if (animate && wasVisible && style == style_) {
            for (int i = 0; i < 4; i++) {
                from_[i] = current_[i];
                to_[i] = target[i];
            }
            moveStart_ = now;
            moveDuration_ = 150.0;
        } else {
            for (int i = 0; i < 4; i++) {
                from_[i] = to_[i] = current_[i] = target[i];
            }
            moveDuration_ = 0;
        }
        const bool restyle =
            !visible_ || style != style_ || fabsf(scale - scale_) > 0.01f;
        if (style == FrameStyle::Selected && style_ != FrameStyle::Selected) {
            flashStart_ = now;
        }
        style_ = style;
        scale_ = scale;
        if (!wasVisible) {
            StartFade(now, 1.0f, style == FrameStyle::Hover ? 140.0 : 0.0);
        }
        visible_ = true;
        if (restyle) {
            Render(now);
        }
    }

    void FadeOut(double now) {
        if (visible_ && opacityTo_ > 0) {
            StartFade(now, 0.0f, style_ == FrameStyle::Hover ? 140.0 : 380.0);
        }
    }

    void HideNow() {
        visible_ = false;
        opacity_ = opacityTo_ = 0;
        window_.Hide();
    }

    void Conceal() { window_.Hide(); }

    double Tick(double now) {
        if (!visible_) {
            return 1e9;
        }
        if (moveDuration_ > 0) {
            const double t = (now - moveStart_) / moveDuration_;
            const float eased = static_cast<float>(EaseOutCubic(t));
            for (int i = 0; i < 4; i++) {
                current_[i] = from_[i] + (to_[i] - from_[i]) * eased;
            }
            if (t >= 1.0) {
                moveDuration_ = 0;
            }
        }
        if (fadeDuration_ > 0) {
            const double t = (now - fadeStart_) / fadeDuration_;
            opacity_ = opacityFrom_ +
                       (opacityTo_ - opacityFrom_) *
                           static_cast<float>(EaseOutCubic(t));
            if (t >= 1.0) {
                fadeDuration_ = 0;
                opacity_ = opacityTo_;
                if (opacityTo_ <= 0) {
                    HideNow();
                    return 1e9;
                }
            }
        }
        Render(now);
        return 0.0;  // lv: the next vblank (was 60 Hz)
    }

    bool Visible() const { return visible_; }
    FrameStyle Style() const { return style_; }
    HWND Hwnd() const { return window_.Hwnd(); }

    void Destroy() {
        window_.Destroy();
        composite_.Reset();
        workers_.Reset();
        for (Bloom& bloom : blooms_) bloom = {};
        masksReady_ = false;
        visible_ = false;
    }

  private:
    struct Look {
        float border;
        float tightSigma, tightAlpha;
        float wideSigma, wideAlpha;
    };

    Look CurrentLook(double now) const {
        Look look;
        switch (style_) {
            case FrameStyle::Hover:
                look = {1.1f, 3.0f, 0.34f, 12.0f, 0.16f};
                break;
            case FrameStyle::Drag:
                look = {1.3f, 3.6f, 0.42f, 14.0f, 0.20f};
                break;
            case FrameStyle::Selected:
            default:
                look = {1.4f, 4.0f, 0.46f, 16.0f, 0.22f};
                break;
        }
        const double sinceFlash = now - flashStart_;
        if (style_ == FrameStyle::Selected && sinceFlash < 500.0) {
            const float flash = static_cast<float>(1.0 - EaseOutCubic(sinceFlash / 500.0));
            look.tightAlpha = std::min(1.0f, look.tightAlpha + 0.35f * flash);
            look.wideAlpha = std::min(1.0f, look.wideAlpha + 0.30f * flash);
        }
        const float pulse = GlowBreath(now);
        look.tightAlpha *= pulse;
        look.wideAlpha *= pulse;
        return look;
    }

    void StartFade(double now, float to, double duration) {
        opacityFrom_ = opacity_;
        opacityTo_ = to;
        fadeStart_ = now;
        fadeDuration_ = duration;
        if (duration <= 0) {
            opacity_ = to;
        }
    }

    BYTE AlphaByte() const {
        return static_cast<BYTE>(Clamp01(opacity_) * 255.0f + 0.5f);
    }

    struct Bloom {
        std::vector<float> core, tight, wide;
    };

    static void BuildBloom(Bloom& bloom, RECT part, float l, float t, float r, float b,
                    float radius, float border, float tight, float wide) {
        const int padding = static_cast<int>(ceilf(wide * 3.0f)) + 6;
        const int width = part.right - part.left, height = part.bottom - part.top;
        const int workWidth = width + padding * 2, workHeight = height + padding * 2;
        const int left = part.left - padding, top = part.top - padding;
        std::vector<float> outline(static_cast<size_t>(workWidth) * workHeight, 0);
        const float reach = border * 0.5f + 1.0f;
        const int firstX = std::max(0, static_cast<int>(floorf(l - reach)) - left);
        const int lastX = std::min(workWidth, static_cast<int>(ceilf(r + reach)) - left);
        for (int y = 0; y < workHeight; y++) {
            const float py = top + y + 0.5f;
            if (py < t - reach || py > b + reach) continue;
            auto span = [&](int first, int last) {
                for (int x = first; x < last; x++) {
                    outline[static_cast<size_t>(y) * workWidth + x] = OutlineCoverage(
                        left + x + 0.5f, py, l, t, r, b, radius, border);
                }
            };
            if (py > t + radius + reach && py < b - radius - reach) {
                span(firstX, std::min(lastX, static_cast<int>(ceilf(l + reach)) - left));
                span(std::max(firstX, static_cast<int>(floorf(r - reach)) - left), lastX);
            } else {
                span(firstX, lastX);
            }
        }
        const auto tightBlur = BlurCoverage(outline, workWidth, workHeight, tight);
        const auto wideBlur = BlurCoverage(outline, workWidth, workHeight, wide);
        const size_t pixels = static_cast<size_t>(width) * height;
        bloom.core.resize(pixels);
        bloom.tight.resize(pixels);
        bloom.wide.resize(pixels);
        const float tightGain = 2.506628f * tight / border;
        const float wideGain = 2.506628f * wide / border;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                const size_t src = static_cast<size_t>(y + padding) * workWidth + x + padding;
                const size_t dst = static_cast<size_t>(y) * width + x;
                bloom.core[dst] = outline[src];
                bloom.tight[dst] = tightBlur[src] * tightGain;
                bloom.wide[dst] = wideBlur[src] * wideGain;
            }
        }
    }

    void Render(double now) {
        const float l = current_[0];
        const float t = current_[1];
        const float r = std::max(current_[2], l + 1);
        const float b = std::max(current_[3], t + 1);
        const float s = scale_;
        const Look look = CurrentLook(now);

        const float radius = std::min(12.0f * s, std::min(r - l, b - t) * 0.5f);
        const float border = look.border * s;
        const float tight = look.tightSigma * s;
        const float wide = look.wideSigma * s;
        const float phase = style_ == FrameStyle::Hover
                                ? 0.0f
                                : static_cast<float>(fmod(now / 2800.0, 1.0));

        const int outer = static_cast<int>(ceilf(wide * 4.0f + border));
        const int inner = outer;
        const bool rebuild = !masksReady_ || maskScale_ != s || maskStyle_ != style_ ||
                             !std::equal(std::begin(current_), std::end(current_), std::begin(maskRect_));

        const RECT outerRect{static_cast<LONG>(floorf(l)) - outer,
                             static_cast<LONG>(floorf(t)) - outer,
                             static_cast<LONG>(ceilf(r)) + outer,
                             static_cast<LONG>(ceilf(b)) + outer};
        const RECT innerRect{static_cast<LONG>(ceilf(l)) + inner,
                             static_cast<LONG>(ceilf(t)) + inner,
                             static_cast<LONG>(floorf(r)) - inner,
                             static_cast<LONG>(floorf(b)) - inner};
        RECT parts[4];
        int count;
        if (innerRect.right <= innerRect.left || innerRect.bottom <= innerRect.top) {
            parts[0] = outerRect;
            count = 1;
        } else {
            parts[0] = {outerRect.left, outerRect.top, outerRect.right, innerRect.top};
            parts[1] = {outerRect.left, innerRect.bottom, outerRect.right, outerRect.bottom};
            parts[2] = {outerRect.left, innerRect.top, innerRect.left, innerRect.bottom};
            parts[3] = {innerRect.right, innerRect.top, outerRect.right, innerRect.bottom};
            count = 4;
        }

        uint32_t colors[64];
        uint32_t lines[64];
        for (int i = 0; i < 64; i++) {
            const Color c = g_glow.At(i / 64.0f);
            colors[i] = PackPremultiplied(c, 1.0f);
            lines[i] = PackPremultiplied(Mix(c, kWhite, 0.65f), 1.0f);
        }

        const float cx = (l + r) * 0.5f;
        const float cy = (t + b) * 0.5f;
        if (rebuild) {
            workers_.ForRows(0, count, [&](int i) {
                BuildBloom(blooms_[i], parts[i], l, t, r, b, radius, border, tight, wide);
            }, count > 1 &&
               static_cast<uint64_t>(outerRect.right - outerRect.left) *
                   (outerRect.bottom - outerRect.top) >= 300000, 1);
        }
        for (int i = 0; i < 4; i++) {
            if (i >= count) {
                stripUsed_[i] = false;
                continue;
            }
            const RECT& part = parts[i];
            Surface& surface = surfaces_[i];
            stripUsed_[i] = false;
            if (!surface.Resize(part.right - part.left, part.bottom - part.top)) {
                masksReady_ = false;
                continue;
            }
            Bloom& bloom = blooms_[i];
            for (int y = 0; y < surface.Height(); y++) {
                uint32_t* row = surface.Row(y);
                const float py = part.top + y + 0.5f;
                for (int x = 0; x < surface.Width(); x++) {
                    const float px = part.left + x + 0.5f;
                    const size_t index = static_cast<size_t>(y) * surface.Width() + x;
                    const float glow = Clamp01(look.tightAlpha * bloom.tight[index] +
                                               look.wideAlpha * bloom.wide[index]);
                    const float edge = bloom.core[index];
                    if (glow < 0.5f / 255.0f && edge <= 0.0f) {
                        continue;
                    }
                    int c = 0;
                    if (g_glow.rainbow) {
                        float hue = FastAtan2(py - cy, px - cx) / (2.0f * kPi) + phase;
                        hue -= floorf(hue);
                        c = static_cast<int>(hue * 64.0f) & 63;
                    }
                    uint32_t pixel = ScalePremultiplied(
                        colors[c], static_cast<uint32_t>(glow * 255.0f + 0.5f));
                    if (edge > 0.0f) {
                        BlendOver(pixel, ScalePremultiplied(
                                             lines[c], static_cast<uint32_t>(
                                                           edge * 222.0f + 0.5f)));
                    }
                    row[x] = pixel;
                }
            }
            stripUsed_[i] = true;
            partRects_[i] = part;
        }
        masksReady_ = std::all_of(stripUsed_, stripUsed_ + count, [](bool used) { return used; });
        if (masksReady_) {
            std::copy_n(current_, 4, maskRect_);
            maskScale_ = s;
            maskStyle_ = style_;
        }
        if (!composite_.Resize(outerRect.right - outerRect.left, outerRect.bottom - outerRect.top)) return;
        for (int i = 0; i < count; i++) {
            if (!stripUsed_[i]) continue;
            const Surface& source = surfaces_[i];
            const int offsetX = partRects_[i].left - outerRect.left;
            const int offsetY = partRects_[i].top - outerRect.top;
            for (int y = 0; y < source.Height(); y++) {
                memcpy(composite_.Row(offsetY + y) + offsetX, source.Row(y),
                       static_cast<size_t>(source.Width()) * sizeof(uint32_t));
            }
        }
        window_.Present(composite_, outerRect.left, outerRect.top, AlphaByte());
        window_.Show();
    }

    LayeredWindow window_;
    Surface composite_;
    Surface surfaces_[4];
    RECT partRects_[4] = {};
    bool stripUsed_[4] = {};
    Bloom blooms_[4];
    RasterWorkers workers_;
    float maskRect_[4]{};
    float maskScale_ = 0;
    FrameStyle maskStyle_ = FrameStyle::Hover;
    bool masksReady_ = false;
    float from_[4] = {};
    float to_[4] = {};
    float current_[4] = {};
    double moveStart_ = 0;
    double moveDuration_ = 0;
    float opacity_ = 0;
    float opacityFrom_ = 0;
    float opacityTo_ = 0;
    double fadeStart_ = 0;
    double fadeDuration_ = 0;
    double flashStart_ = -1e9;
    FrameStyle style_ = FrameStyle::Hover;
    float scale_ = 1.0f;
    bool visible_ = false;
};

////////////////////////////////////////////////////////////////////////////////
// The ripple

struct RippleWave {
    float displacement;
    float opacity;
    float light;
};

RippleWave EvaluateRippleWave(float distance, float sigma, float strength) {
    const float u = distance / sigma;
    const float envelope = expf(-0.5f * u * u);
    return {-strength * u * envelope,
            Clamp01(envelope * 4.0f),
            0.055f * envelope};
}

extern std::atomic<bool> g_stopping;
extern std::atomic<int> g_helperThreads;

float MonitorFrameMs(const RECT& monitor) {
    const POINT center{(monitor.left + monitor.right) / 2, (monitor.top + monitor.bottom) / 2};
    MONITORINFOEXW info{};
    info.cbSize = sizeof(info);
    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (GetMonitorInfoW(MonitorFromPoint(center, MONITOR_DEFAULTTONEAREST), &info) &&
        EnumDisplaySettingsW(info.szDevice, ENUM_CURRENT_SETTINGS, &mode) &&
        mode.dmDisplayFrequency > 1) {
        return 1000.0f / static_cast<float>(std::clamp<DWORD>(mode.dmDisplayFrequency, 60, 144));
    }
    return 1000.0f / 60.0f;
}

struct RippleCapture {
    Surface snapshot;
    Surface canvas;
    RECT monitor{};
    int centerY = 0;
    HWND window = nullptr;
    HWND notify = nullptr;
    std::atomic<float> frameMs{1000.0f / 60.0f};
    std::atomic<bool> canceled{false};
    std::atomic<bool> warming{false};
    std::atomic<bool> warmed{false};
    std::atomic<int> top{0};
    std::atomic<int> bottom{0};
};

struct RippleCaptureMessage {
    std::shared_ptr<RippleCapture> capture;
    bool first = false;
    bool complete = false;
    bool failed = false;
};

std::vector<std::pair<int, int>> PlanRippleStripes(int width, int height, int centerY) {
    std::vector<std::pair<int, int>> stripes;
    const int rows = std::max(64, 2200000 / std::max(width, 1));
    if (height <= rows) {
        stripes.push_back({0, height});
        return stripes;
    }
    int top = std::clamp(centerY - rows / 2, 0, height - rows);
    int bottom = top + rows;
    stripes.push_back({top, bottom});
    while (top > 0 || bottom < height) {
        if (top > 0) {
            const int count = std::min(rows, top);
            stripes.push_back({top - count, top});
            top -= count;
        }
        if (bottom < height) {
            const int count = std::min(rows, height - bottom);
            stripes.push_back({bottom, bottom + count});
            bottom += count;
        }
    }
    return stripes;
}

DWORD WINAPI RippleCaptureThreadProc(LPVOID param) {
    std::unique_ptr<std::shared_ptr<RippleCapture>> holder(
        static_cast<std::shared_ptr<RippleCapture>*>(param));
    const std::shared_ptr<RippleCapture> capture = *holder;
    const int width = capture->monitor.right - capture->monitor.left;
    const int height = capture->monitor.bottom - capture->monitor.top;
    auto stopped = [&] { return capture->canceled.load() || g_stopping.load(); };
    auto post = [&](bool first, bool complete, bool failed) {
        auto message = std::make_unique<RippleCaptureMessage>();
        message->capture = capture;
        message->first = first;
        message->complete = complete;
        message->failed = failed;
        PostOwned(capture->notify, WM_APP_RIPPLE, std::move(message));
    };

    capture->frameMs = MonitorFrameMs(capture->monitor);
    bool ok = capture->snapshot.Resize(width, height) && capture->canvas.Resize(width, height);
    HDC screen = ok ? GetDC(nullptr) : nullptr;
    ok = ok && screen;
    if (ok) {
        capture->warming = true;
        if (!stopped()) {
            POINT destination{capture->monitor.left, capture->monitor.top};
            SIZE size{width, height};
            POINT source{0, 0};
            BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            capture->warmed = UpdateLayeredWindow(capture->window, nullptr, &destination, &size,
                                                  capture->canvas.Dc(), &source, 0, &blend,
                                                  ULW_ALPHA) != FALSE;
        }
        capture->warming = false;
    }
    const auto stripes = PlanRippleStripes(width, height, capture->centerY);
    int top = 0;
    int bottom = 0;
    for (size_t i = 0; ok && i < stripes.size() && !stopped(); i++) {
        const int begin = stripes[i].first;
        const int end = stripes[i].second;
        if (!BitBlt(capture->snapshot.Dc(), 0, begin, width, end - begin, screen,
                    capture->monitor.left, capture->monitor.top + begin,
                    SRCCOPY | CAPTUREBLT)) {
            ok = false;
            break;
        }
        GdiFlush();
        if (i == 0) {
            top = begin;
            bottom = end;
        } else if (end == top) {
            top = begin;
        } else {
            bottom = end;
        }
        capture->top.store(top, std::memory_order_release);
        capture->bottom.store(bottom, std::memory_order_release);
        const bool last = i + 1 == stripes.size();
        if (i == 0 || last) {
            post(i == 0, last, false);
        }
    }
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    if (!ok && !stopped()) {
        post(false, true, true);
    }
    g_helperThreads--;
    return 0;
}

// lv: the ripple on the GPU. The original shaded every pixel of the wave on
// the CPU (4.2 ms a frame, worst 9 ms, measured 20/12), on a 15.6 ms timer
// (~100 fps), and dropped to 2x2 or 3x3 pixel blocks when slow. The same
// formula now runs in a pixel shader over the captured screen (a texture,
// uploaded as the capture's stripes arrive), at full resolution, presented
// through DirectComposition once per compositor frame. Any failure here
// falls back to the original CPU path.
struct RippleGpuConstants {
    float centerX, centerY, radius, sigma;
    float strength, alpha, edgeWidth, rainbow;
    float width, height, capTop, capBottom;
    float light[4];
    float colors[64][4];
};

constexpr char kRippleShader[] = R"(
cbuffer C : register(b0) {
    float2 center; float radius; float sigma;
    float strength; float alpha; float edgeWidth; float rainbow;
    float2 size; float capTop; float capBottom;
    float4 light;
    float4 colors[64];
};
Texture2D snap : register(t0);
SamplerState smp : register(s0);
float4 vs(uint id : SV_VertexID) : SV_Position {
    float2 uv = float2((id << 1) & 2, id & 2);
    return float4(uv * float2(2, -2) + float2(-1, 1), 0, 1);
}
float4 ps(float4 pos : SV_Position) : SV_Target {
    float x = pos.x - 0.5, y = pos.y - 0.5;
    float2 d = float2(x, y) - center;
    float dist = length(d);
    float u = (dist - radius) / sigma;
    float env = exp(-0.5 * u * u);
    float op = saturate(env * 4.0) * alpha;
    float la = 0.055 * env * alpha;
    if (y < capTop || y >= capBottom || (op < 1.5 / 255.0 && la < 0.5 / 255.0)) return 0;
    float4 c = 0;
    if (op >= 1.5 / 255.0) {
        float e = saturate(min(y, size.y - 1 - y) / edgeWidth);
        if (x < edgeWidth || size.x - 1 - x < edgeWidth)
            e = min(e, saturate(min(x, size.x - 1 - x) / edgeWidth));
        float disp = (-strength * u * env) * e * e * (3 - 2 * e) / max(dist, 1.0);
        float2 s = clamp(float2(x, y) + d * disp, 0, size - 1);
        c = float4(snap.SampleLevel(smp, (s + 0.5) / size, 0).rgb, 1) * op;
    }
    if (la >= 0.5 / 255.0) {
        float4 l = light;
        if (rainbow > 0.5) {
            float ph = atan2(d.y, d.x) / 6.28318530718;
            l = colors[(uint)((ph - floor(ph)) * 64.0) & 63];
        }
        l *= la;
        c = l + c * (1 - l.a);
    }
    return c;
}
)";

class RippleGpu {
  public:
    ~RippleGpu() { Release(); }

    // Ready for a ripple over this monitor (physical pixels). False: use the CPU.
    bool Begin(const RECT& monitor) {
        if (failed_) return false;
        const int w = monitor.right - monitor.left, h = monitor.bottom - monitor.top;
        if (w <= 0 || h <= 0 || !EnsureDevice()) return Fail();
        if (!hwnd_) {
            hwnd_ = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOREDIRECTIONBITMAP |
                                        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                    kLayerWindowClass, L"Magic Pointer", WS_POPUP, 0, 0, 1, 1,
                                    nullptr, nullptr, g_instance, nullptr);
            if (!hwnd_) return Fail();
            SetLayeredWindowAttributes(hwnd_, 0, 255, LWA_ALPHA);
            ConfigurePixelWindow(hwnd_);
        }
        if (w != width_ || h != height_) {
            chain_.Reset(); rtv_.Reset(); snapshot_.Reset(); view_.Reset(); visual_.Reset(); target_.Reset();
            DXGI_SWAP_CHAIN_DESC1 desc{};
            desc.Width = w; desc.Height = h;
            desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            desc.SampleDesc.Count = 1;
            desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            desc.BufferCount = 3;  // One frame may wait in the queue: Present never blocks this thread.
            desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
            desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
            ComPtr<IDXGIDevice> dxgi; ComPtr<IDXGIAdapter> adapter; ComPtr<IDXGIFactory2> factory;
            ComPtr<ID3D11Texture2D> buffer;
            D3D11_TEXTURE2D_DESC tex{};
            tex.Width = w; tex.Height = h; tex.MipLevels = 1; tex.ArraySize = 1;
            tex.Format = DXGI_FORMAT_B8G8R8A8_UNORM; tex.SampleDesc.Count = 1;
            tex.Usage = D3D11_USAGE_DEFAULT; tex.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            if (FAILED(d3d_->QueryInterface(__uuidof(IDXGIDevice), dxgi.PutVoid())) ||
                FAILED(dxgi->GetAdapter(adapter.Put())) ||
                FAILED(adapter->GetParent(__uuidof(IDXGIFactory2), factory.PutVoid())) ||
                FAILED(factory->CreateSwapChainForComposition(d3d_.Get(), &desc, nullptr, chain_.Put())) ||
                FAILED(chain_->GetBuffer(0, __uuidof(ID3D11Texture2D), buffer.PutVoid())) ||
                FAILED(d3d_->CreateRenderTargetView(buffer.Get(), nullptr, rtv_.Put())) ||
                FAILED(d3d_->CreateTexture2D(&tex, nullptr, snapshot_.Put())) ||
                FAILED(d3d_->CreateShaderResourceView(snapshot_.Get(), nullptr, view_.Put())) ||
                FAILED(dcomp_->CreateTargetForHwnd(hwnd_, TRUE, target_.Put())) ||
                FAILED(dcomp_->CreateVisual(visual_.Put())) ||
                FAILED(visual_->SetContent(chain_.Get())) ||
                FAILED(target_->SetRoot(visual_.Get())) ||
                FAILED(dcomp_->Commit())) {
                return Fail();
            }
            width_ = w; height_ = h;
        }
        SetWindowPos(hwnd_, HWND_TOPMOST, monitor.left, monitor.top, w, h, SWP_NOACTIVATE);
        uploadedTop_ = uploadedBottom_ = 0;
        return true;
    }

    // Copies the captured rows [top, bottom) not yet on the GPU.
    void Upload(const Surface& snapshot, int top, int bottom) {
        if (!snapshot.Valid() || bottom <= top) return;
        top = std::max(top, 0); bottom = std::min(bottom, height_);
        auto copy = [&](int a, int b) {
            if (b <= a) return;
            const D3D11_BOX box{0, static_cast<UINT>(a), 0, static_cast<UINT>(width_), static_cast<UINT>(b), 1};
            context_->UpdateSubresource(snapshot_.Get(), 0, &box, snapshot.Row(a),
                                        static_cast<UINT>(snapshot.Stride()) * 4, 0);
        };
        if (uploadedBottom_ <= uploadedTop_) {
            copy(top, bottom);
            uploadedTop_ = top; uploadedBottom_ = bottom;
            return;
        }
        if (top < uploadedTop_) { copy(top, uploadedTop_); uploadedTop_ = top; }
        if (bottom > uploadedBottom_) { copy(uploadedBottom_, bottom); uploadedBottom_ = bottom; }
    }

    bool Draw(const RippleGpuConstants& constants) {
        context_->UpdateSubresource(constants_.Get(), 0, nullptr, &constants, 0, 0);
        const float clear[4] = {0, 0, 0, 0};
        ID3D11RenderTargetView* rtv = rtv_.Get();
        context_->OMSetRenderTargets(1, &rtv, nullptr);
        context_->ClearRenderTargetView(rtv, clear);
        const D3D11_VIEWPORT viewport{0, 0, static_cast<float>(width_), static_cast<float>(height_), 0, 1};
        context_->RSSetViewports(1, &viewport);
        context_->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context_->IASetInputLayout(nullptr);
        context_->VSSetShader(vs_.Get(), nullptr, 0);
        context_->PSSetShader(ps_.Get(), nullptr, 0);
        ID3D11Buffer* cb = constants_.Get();
        context_->PSSetConstantBuffers(0, 1, &cb);
        ID3D11ShaderResourceView* srv = view_.Get();
        context_->PSSetShaderResources(0, 1, &srv);
        ID3D11SamplerState* sampler = sampler_.Get();
        context_->PSSetSamplers(0, 1, &sampler);
        context_->Draw(3, 0);
        return SUCCEEDED(chain_->Present(0, 0));
    }

    // The ripple's own thread: from start for duration ms, one frame per
    // compositor frame (Present here takes ~3 ms of waiting in windhawk.exe,
    // measured 20/12, so it must not run on the thread of the other
    // animations). The window shows after the first frame is presented.
    struct Run {
        std::shared_ptr<RippleCapture> capture;
        float centerX = 0, centerY = 0, scale = 1, maxRadius = 0;
        double start = 0, duration = 0;
        GlowPalette glow;
    };
    bool StartRun(Run run) {
        StopRun();
        run_ = std::move(run);
        if (!stop_) stop_ = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!stop_) return false;
        ResetEvent(stop_);
        lost_ = false;
        thread_ = CreateThread(nullptr, 0, RunThread, this, 0, nullptr);
        if (thread_) SetThreadPriority(thread_, THREAD_PRIORITY_HIGHEST);
        return thread_ != nullptr;
    }
    void StopRun() {
        if (thread_) {
            SetEvent(stop_);
            WaitForSingleObject(thread_, 2000);
            CloseHandle(thread_);
            thread_ = nullptr;
        }
        run_.capture.reset();
    }
    bool Lost() const { return lost_; }

    void Hide() { if (hwnd_) ShowWindow(hwnd_, SW_HIDE); }
    HWND Hwnd() const { return hwnd_; }

    void Release() {
        StopRun();
        if (stop_) { CloseHandle(stop_); stop_ = nullptr; }
        visual_.Reset(); target_.Reset(); rtv_.Reset(); chain_.Reset(); view_.Reset(); snapshot_.Reset();
        constants_.Reset(); sampler_.Reset(); vs_.Reset(); ps_.Reset(); dcomp_.Reset(); context_.Reset(); d3d_.Reset();
        if (hwnd_) { DestroyWindow(hwnd_); hwnd_ = nullptr; }
        width_ = height_ = 0;
    }

  private:
    static DWORD WINAPI RunThread(void* self) {
        static_cast<RippleGpu*>(self)->RunLoop();
        return 0;
    }

    // Same wave as the CPU path (Ripple::Render): position, width, strength
    // and fades over time, shaded by kRippleShader.
    void RunLoop() {
        LvFrameClock clock;
        LvFrameMeter meter;  // lv-quadros.log, "ripple"
        bool shown = false;
        const int w = width_, h = height_;
        while (WaitForSingleObject(stop_, 0) != WAIT_OBJECT_0) {
            meter.Begin();
            const double now = NowMs();
            const float t = static_cast<float>(std::clamp((now - run_.start) / run_.duration, 0.0, 1.0));
            const float elapsed = static_cast<float>(now - run_.start);
            const float travel = t * t * (3.0f - 2.0f * t);
            const float in = Clamp01(elapsed / 180.0f);
            const float out = Clamp01((t - 0.55f) / 0.45f);
            const float fadeIn = in * in * (3.0f - 2.0f * in);
            const float fadeOut = 1.0f - out * out * (3.0f - 2.0f * out);
            const int capturedTop = run_.capture->top.load(std::memory_order_acquire);
            const int capturedBottom = run_.capture->bottom.load(std::memory_order_acquire);
            Upload(run_.capture->snapshot, capturedTop, capturedBottom);
            const int margin = static_cast<int>(ceilf(9.0f * run_.scale)) + 2;
            RippleGpuConstants c{};
            c.centerX = run_.centerX; c.centerY = run_.centerY;
            c.radius = travel * run_.maxRadius;
            c.sigma = (40.0f + 38.0f * travel) * run_.scale;
            c.strength = 14.0f * run_.scale * fadeIn * fadeOut;
            c.alpha = fadeIn * fadeOut;
            c.edgeWidth = 24.0f * run_.scale;
            c.rainbow = run_.glow.rainbow ? 1.0f : 0.0f;
            c.width = static_cast<float>(w); c.height = static_cast<float>(h);
            c.capTop = static_cast<float>(capturedTop > 0 ? capturedTop + margin : 0);
            c.capBottom = static_cast<float>(capturedBottom < h ? capturedBottom - margin : h);
            if (capturedBottom <= capturedTop) c.capTop = c.capBottom = 0;
            for (int i = 0; i < 64; i++) {
                const Color color = run_.glow.At(i / 64.0f + t * 0.2f);
                const float a = Clamp01(color.a);
                c.colors[i][0] = Clamp01(color.r) * a; c.colors[i][1] = Clamp01(color.g) * a;
                c.colors[i][2] = Clamp01(color.b) * a; c.colors[i][3] = a;
            }
            std::copy_n(c.colors[0], 4, c.light);
            if (!Draw(c)) { lost_ = true; break; }
            meter.End();
            if (!shown) { ShowWindowAsync(hwnd_, SW_SHOWNOACTIVATE); shown = true; }
            if (t >= 1.0f) break;
            if (!clock.Wait(stop_)) break;
        }
        meter.Report(L"ripple");
    }

    bool Fail() {
        Wh_Log(L"Ripple on the GPU unavailable; using the CPU");
        failed_ = true;
        Release();
        return false;
    }

    bool EnsureDevice() {
        if (dcomp_) return true;
        using Compile = HRESULT(WINAPI*)(LPCVOID, SIZE_T, LPCSTR, const void*, void*, LPCSTR, LPCSTR, UINT, UINT,
                                         ID3DBlob**, ID3DBlob**);
        HMODULE compiler = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        const auto compile = compiler ? reinterpret_cast<Compile>(GetProcAddress(compiler, "D3DCompile")) : nullptr;
        if (!compile) return false;
        ComPtr<ID3DBlob> vsCode, psCode;
        if (FAILED(compile(kRippleShader, sizeof(kRippleShader) - 1, "ripple", nullptr, nullptr, "vs", "vs_4_0",
                           0, 0, vsCode.Put(), nullptr)) ||
            FAILED(compile(kRippleShader, sizeof(kRippleShader) - 1, "ripple", nullptr, nullptr, "ps", "ps_4_0",
                           0, 0, psCode.Put(), nullptr))) {
            return false;
        }
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1,
                                            D3D_FEATURE_LEVEL_10_0};
        ComPtr<IDXGIDevice> dxgi;
        D3D11_BUFFER_DESC cb{};
        cb.ByteWidth = sizeof(RippleGpuConstants);
        cb.Usage = D3D11_USAGE_DEFAULT;
        cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        D3D11_SAMPLER_DESC sd{};
        sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        sd.MaxLOD = D3D11_FLOAT32_MAX;
        if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                     levels, 4, D3D11_SDK_VERSION, d3d_.Put(), nullptr, context_.Put())) ||
            FAILED(d3d_->QueryInterface(__uuidof(IDXGIDevice), dxgi.PutVoid())) ||
            FAILED(DCompositionCreateDevice(dxgi.Get(), __uuidof(IDCompositionDevice), dcomp_.PutVoid())) ||
            FAILED(d3d_->CreateVertexShader(vsCode->GetBufferPointer(), vsCode->GetBufferSize(), nullptr, vs_.Put())) ||
            FAILED(d3d_->CreatePixelShader(psCode->GetBufferPointer(), psCode->GetBufferSize(), nullptr, ps_.Put())) ||
            FAILED(d3d_->CreateBuffer(&cb, nullptr, constants_.Put())) ||
            FAILED(d3d_->CreateSamplerState(&sd, sampler_.Put()))) {
            dcomp_.Reset();
            return false;
        }
        ComPtr<IDXGIDevice1> latency;
        if (SUCCEEDED(d3d_->QueryInterface(__uuidof(IDXGIDevice1), latency.PutVoid()))) latency->SetMaximumFrameLatency(2);
        return true;
    }

    ComPtr<ID3D11Device> d3d_;
    ComPtr<ID3D11DeviceContext> context_;
    ComPtr<IDCompositionDevice> dcomp_;
    ComPtr<IDCompositionTarget> target_;
    ComPtr<IDCompositionVisual> visual_;
    ComPtr<IDXGISwapChain1> chain_;
    ComPtr<ID3D11RenderTargetView> rtv_;
    ComPtr<ID3D11Texture2D> snapshot_;
    ComPtr<ID3D11ShaderResourceView> view_;
    ComPtr<ID3D11Buffer> constants_;
    ComPtr<ID3D11SamplerState> sampler_;
    ComPtr<ID3D11VertexShader> vs_;
    ComPtr<ID3D11PixelShader> ps_;
    HWND hwnd_ = nullptr;
    int width_ = 0, height_ = 0;
    int uploadedTop_ = 0, uploadedBottom_ = 0;
    bool failed_ = false;
    HANDLE thread_ = nullptr;
    HANDLE stop_ = nullptr;
    Run run_;
    std::atomic<bool> lost_{false};
};

class Ripple {
  public:
    static constexpr double kDurationMs = 1650.0;

    bool Prepare(POINT center, float scale, HWND notify) {
        Stop();
        if (!window_.Hwnd() && !window_.Create(true, false, kLayerWindowClass, nullptr)) {
            return false;
        }
        monitor_ = MonitorRectAt(center, false);
        const int w = monitor_.right - monitor_.left;
        const int h = monitor_.bottom - monitor_.top;
        if (w <= 0 || h <= 0) {
            return false;
        }
        center_ = {static_cast<float>(center.x - monitor_.left),
                   static_cast<float>(center.y - monitor_.top)};
        scale_ = scale;
        float farthest = 0;
        for (const Vec2 corner : {Vec2{0, 0}, Vec2{static_cast<float>(w), 0},
                                  Vec2{0, static_cast<float>(h)},
                                  Vec2{static_cast<float>(w), static_cast<float>(h)}}) {
            farthest = std::max(farthest, hypotf(corner.x - center_.x, corner.y - center_.y));
        }
        maxRadius_ = farthest + 100.0f * scale;

        auto capture = std::make_shared<RippleCapture>();
        capture->monitor = monitor_;
        capture->centerY = static_cast<int>(center_.y);
        capture->window = window_.Hwnd();
        capture->notify = notify;
        auto* holder = new std::shared_ptr<RippleCapture>(capture);
        g_helperThreads++;
        HANDLE thread = CreateThread(nullptr, 0, RippleCaptureThreadProc, holder, 0, nullptr);
        if (!thread) {
            g_helperThreads--;
            delete holder;
            return false;
        }
        CloseHandle(thread);
        capture_ = std::move(capture);
        return true;
    }

    bool Owns(const std::shared_ptr<RippleCapture>& capture) const {
        return capture_ && capture_ == capture;
    }

    bool Capturing() const { return capture_ != nullptr; }

    double FrameMs() const { return frameMs_; }

    void Launch(double now, double fastestFrameMs) {
        if (!capture_ || active_) {
            return;
        }
        frameMs_ = std::max<double>(capture_->frameMs.load(), fastestFrameMs);
        surface_.Swap(capture_->canvas);
        if (!surface_.Valid() || !capture_->snapshot.Valid()) {
            Stop();
            return;
        }
        ResetFrames(surface_.Height());
        gpuActive_ = gpu_.Begin(monitor_);  // lv: the GPU ripple, else the CPU one.
        if (capture_->warmed && !gpuActive_) {
            window_.AdoptPresented(monitor_.left, monitor_.top, surface_.Width(),
                                   surface_.Height(), 255);
            firstFrame_ = false;
        }
        start_ = std::max(now, NowMs());
        active_ = true;
        if (gpuActive_) {  // lv: drawn by the GPU ripple's own thread.
            RippleGpu::Run run;
            run.capture = capture_;
            run.centerX = center_.x; run.centerY = center_.y;
            run.scale = scale_; run.maxRadius = maxRadius_;
            run.start = start_; run.duration = kDurationMs;
            run.glow = g_glow;
            if (gpu_.StartRun(std::move(run))) {
                g_layersChanged = true;
                return;
            }
            gpuActive_ = false;
        }
        Render(start_);
        window_.Show();
    }

    double Tick(double now) {
        if (!active_) {
            return 1e9;
        }
        if (now - start_ >= kDurationMs) {
            Stop();
            return 1e9;
        }
        if (gpuActive_) {  // lv: its thread draws; here only its end is awaited.
            if (gpu_.Lost()) {  // The GPU went away: the CPU path from here on.
                gpu_.StopRun();
                gpu_.Hide();
                gpuActive_ = false;
                window_.Show();
            } else {
                return std::max(1.0, kDurationMs - (now - start_));
            }
        }
        Render(now);
        return frameMs_;
    }

    void Stop() {
        workers_.Reset();
        active_ = false;
        window_.Hide();
        gpu_.StopRun();
        gpu_.Hide();
        gpuActive_ = false;
        if (capture_) {
            capture_->canceled = true;
            for (int i = 0; i < 100 && capture_->warming; i++) {
                Sleep(1);
            }
            capture_.reset();
        }
        surface_.Reset();
        wave_.clear();
        rows_.clear();
    }

    bool Active() const { return active_; }
    HWND Hwnd() const { return gpuActive_ ? gpu_.Hwnd() : window_.Hwnd(); }
    void Destroy() {
        Stop();
        window_.Destroy();
        gpu_.Release();
    }

  private:
    struct RasterWave {
        float displacement;
        uint32_t opacity;
        uint32_t lightAlpha;
        uint32_t light;
    };

    struct RowSpans {
        int begin[2] = {0, 0};
        int end[2] = {0, 0};
    };

    void ResetFrames(int height) {
        rows_.assign(static_cast<size_t>(height), RowSpans{});
        drawnFirst_ = drawnLast_ = 0;
        drawnX0_ = drawnX1_ = 0;
        firstFrame_ = true;
        step_ = 1;
        averageMs_ = -1;
    }

    void ClearRow(int y) {
        RowSpans& spans = rows_[y];
        uint32_t* row = surface_.Row(y);
        for (int i = 0; i < 2; i++) {
            if (spans.end[i] > spans.begin[i]) {
                memset(row + spans.begin[i], 0,
                       static_cast<size_t>(spans.end[i] - spans.begin[i]) * sizeof(uint32_t));
            }
        }
        spans = {};
    }

    void AdaptQuality(double frameMs) {
        const double limit = std::clamp(frameMs_ * 1.5, 14.0, 20.0);
        averageMs_ = averageMs_ < 0 ? frameMs : averageMs_ * 0.5 + frameMs * 0.5;
        if (step_ < 3 && averageMs_ > limit) {
            step_++;
            averageMs_ = -1;
        } else if (step_ > 1 &&
                   averageMs_ * step_ * step_ / ((step_ - 1) * (step_ - 1)) * 0.8 < limit * 0.6) {
            step_--;
            averageMs_ = -1;
        }
    }

    void Render(double now) {
        const double frameStart = NowMs();
        const float t = static_cast<float>(std::clamp((now - start_) / kDurationMs, 0.0, 1.0));
        const float elapsed = static_cast<float>(now - start_);
        const int w = surface_.Width();
        const int h = surface_.Height();
        if (!capture_ || rows_.size() != static_cast<size_t>(h)) {
            return;
        }

        const float travel = t * t * (3.0f - 2.0f * t);
        const float radius = travel * maxRadius_;
        const float sigma = (40.0f + 38.0f * travel) * scale_;
        const float in = Clamp01(elapsed / 180.0f);
        const float out = Clamp01((t - 0.55f) / 0.45f);
        const float fadeIn = in * in * (3.0f - 2.0f * in);
        const float fadeOut = 1.0f - out * out * (3.0f - 2.0f * out);
        const float strength = 14.0f * scale_ * fadeIn * fadeOut;
        const float alpha = fadeIn * fadeOut;

        uint32_t colors[64];
        for (int i = 0; i < 64; i++) {
            colors[i] = PackPremultiplied(g_glow.At(i / 64.0f + t * 0.2f), 1.0f);
        }

        const float reach = sigma * 3.8f;
        const int offset = static_cast<int>(ceilf(reach * 4.0f));
        wave_.resize(static_cast<size_t>(offset) * 2 + 2);
        size_t firstWave = wave_.size();
        size_t lastWave = 0;
        for (size_t i = 0; i < wave_.size(); i++) {
            const RippleWave wave = EvaluateRippleWave((static_cast<int>(i) - offset) / 4.0f,
                                                        sigma, strength);
            RasterWave& entry = wave_[i];
            entry.displacement = wave.displacement;
            entry.opacity = static_cast<uint32_t>(wave.opacity * alpha * 255.0f + 0.5f);
            entry.lightAlpha = static_cast<uint32_t>(wave.light * alpha * 255.0f + 0.5f);
            entry.light = g_glow.rainbow ? 0 : ScalePremultiplied(colors[0], entry.lightAlpha);
            if (entry.lightAlpha > 0 ||
                (entry.opacity > 1 &&
                 fabsf(entry.displacement) * entry.opacity >= 0.03f * 255.0f)) {
                firstWave = std::min(firstWave, i);
                lastWave = i;
            }
        }

        float inner = 0;
        float outer = 0;
        int firstY = 0;
        int lastY = 0;
        if (firstWave <= lastWave) {
            inner = std::max(0.0f, radius + (static_cast<int>(firstWave) - offset) * 0.25f - 1.0f);
            outer = radius + (static_cast<int>(lastWave) + 1 - offset) * 0.25f + 1.0f;
            const int capturedTop = capture_->top.load(std::memory_order_acquire);
            const int capturedBottom = capture_->bottom.load(std::memory_order_acquire);
            const int margin = static_cast<int>(ceilf(9.0f * scale_)) + 2;
            firstY = std::max(capturedTop > 0 ? capturedTop + margin : 0,
                              static_cast<int>(floorf(center_.y - outer)));
            lastY = std::min(capturedBottom < h ? capturedBottom - margin : h,
                             static_cast<int>(ceilf(center_.y + outer)));
        }
        const bool drawing = firstY < lastY;
        const float cx = center_.x;
        const float cy = center_.y;
        int firstX = 0;
        int lastX = 0;
        if (drawing) {
            firstX = std::max(0, static_cast<int>(floorf(cx - outer)));
            lastX = std::min(w, static_cast<int>(ceilf(cx + outer)) + 1);
        }

        const int step = step_;
        int rowsFirst = firstY;
        int rowsLast = lastY;
        int changedX0 = firstX;
        int changedX1 = lastX;
        if (drawnFirst_ < drawnLast_) {
            rowsFirst = drawing ? std::min(rowsFirst, drawnFirst_) : drawnFirst_;
            rowsLast = drawing ? std::max(rowsLast, drawnLast_) : drawnLast_;
            changedX0 = drawing ? std::min(changedX0, drawnX0_) : drawnX0_;
            changedX1 = drawing ? std::max(changedX1, drawnX1_) : drawnX1_;
        }
        drawnFirst_ = drawing ? firstY / step * step : 0;
        drawnLast_ = drawing ? std::min(h, (lastY + step - 1) / step * step) : 0;
        drawnX0_ = firstX;
        drawnX1_ = lastX;

        const Surface& snapshotSurface = capture_->snapshot;
        const OpaquePixels snapshot{snapshotSurface.Valid() ? snapshotSurface.Row(0) : nullptr,
                                    snapshotSurface.Width(), snapshotSurface.Height(),
                                    snapshotSurface.Stride()};
        const RasterWave* waves = wave_.data();
        const int waveCount = static_cast<int>(wave_.size());
        const float edgeWidth = 24.0f * scale_;
        const bool rainbow = g_glow.rainbow;

        auto shade = [&](float x, float y) -> uint32_t {
            const float dx = x - cx;
            const float dy = y - cy;
            const float distance = sqrtf(dx * dx + dy * dy);
            const int index = static_cast<int>((distance - radius) * 4.0f) + offset;
            if (index < 0 || index >= waveCount) {
                return 0;
            }
            const RasterWave& wave = waves[index];
            uint32_t pixel = 0;
            if (snapshot.pixels && wave.opacity > 1) {
                float edge = Clamp01(std::min(y, h - 1 - y) / edgeWidth);
                if (x < edgeWidth || w - 1 - x < edgeWidth) {
                    edge = std::min(edge, Clamp01(std::min(x, w - 1 - x) / edgeWidth));
                }
                const float displacement = wave.displacement * edge * edge *
                    (3.0f - 2.0f * edge) / std::max(distance, 1.0f);
                pixel = SampleOpaquePixels(snapshot, x + dx * displacement, y + dy * displacement);
                if (wave.opacity < 255) {
                    pixel = ScalePremultiplied(pixel, wave.opacity);
                }
            }
            if (wave.lightAlpha) {
                uint32_t light = wave.light;
                if (rainbow) {
                    const float phase = FastAtan2(dy, dx) / (2.0f * kPi);
                    light = ScalePremultiplied(
                        colors[static_cast<int>((phase - floorf(phase)) * 64.0f) & 63],
                        wave.lightAlpha);
                }
                BlendOver(pixel, light);
            }
            return pixel;
        };

        auto renderBlock = [&](int block) {
            const int y0 = block * step;
            const int y1 = std::min(h, y0 + step);
            RowSpans spans[4];
            RowSpans leader;
            bool any = false;
            for (int y = y0; y < y1; y++) {
                ClearRow(y);
                const float dy = y - cy;
                if (y < firstY || y >= lastY || fabsf(dy) >= outer) {
                    continue;
                }
                const float xo = sqrtf(std::max(0.0f, outer * outer - dy * dy));
                const float xi = fabsf(dy) < inner
                                     ? sqrtf(std::max(0.0f, inner * inner - dy * dy)) : 0.0f;
                const float edges[2][2] = {{cx - xo, cx - xi}, {cx + xi, cx + xo}};
                for (int i = 0; i < 2; i++) {
                    const int begin = std::max(0, static_cast<int>(ceilf(edges[i][0])));
                    const int end = std::min(w, static_cast<int>(ceilf(edges[i][1])));
                    if (end <= begin) {
                        continue;
                    }
                    spans[y - y0].begin[i] = begin;
                    spans[y - y0].end[i] = end;
                    if (leader.end[i] <= leader.begin[i]) {
                        leader.begin[i] = begin;
                        leader.end[i] = end;
                    } else {
                        leader.begin[i] = std::min(leader.begin[i], begin);
                        leader.end[i] = std::max(leader.end[i], end);
                    }
                    any = true;
                }
            }
            if (!any) {
                return;
            }
            uint32_t* leaderRow = surface_.Row(y0);
            const float blockCenter = (step - 1) * 0.5f;
            for (int i = 0; i < 2; i++) {
                for (int bx = leader.begin[i] / step * step; bx < leader.end[i]; bx += step) {
                    const uint32_t pixel = shade(bx + blockCenter, y0 + blockCenter);
                    if (!pixel) {
                        continue;
                    }
                    const int to = std::min(bx + step, leader.end[i]);
                    for (int x = std::max(bx, leader.begin[i]); x < to; x++) {
                        leaderRow[x] = pixel;
                    }
                }
            }
            for (int y = y0 + 1; y < y1; y++) {
                uint32_t* row = surface_.Row(y);
                for (int i = 0; i < 2; i++) {
                    const int begin = spans[y - y0].begin[i];
                    const int end = spans[y - y0].end[i];
                    if (end > begin) {
                        memcpy(row + begin, leaderRow + begin,
                               static_cast<size_t>(end - begin) * sizeof(uint32_t));
                    }
                }
                rows_[y] = spans[y - y0];
            }
            rows_[y0] = leader;
        };

        workers_.ForRows(rowsFirst / step, (rowsLast + step - 1) / step, renderBlock,
                         static_cast<uint64_t>(w) * h >= 500000, std::max(1, 16 / step));
        const RECT changed{changedX0, rowsFirst / step * step, changedX1,
                           std::min(h, (rowsLast + step - 1) / step * step)};
        if (firstFrame_) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255);
            firstFrame_ = false;
        } else if (changed.right > changed.left && changed.bottom > changed.top) {
            window_.Present(surface_, monitor_.left, monitor_.top, 255, &changed);
        }
        AdaptQuality(NowMs() - frameStart);
    }

    RippleGpu gpu_;
    bool gpuActive_ = false;
    LayeredWindow window_;
    Surface surface_;
    std::shared_ptr<RippleCapture> capture_;
    RECT monitor_{};
    Vec2 center_{};
    float scale_ = 1.0f;
    float maxRadius_ = 0;
    double start_ = 0;
    bool active_ = false;
    std::vector<RasterWave> wave_;
    std::vector<RowSpans> rows_;
    int drawnFirst_ = 0;
    int drawnLast_ = 0;
    int drawnX0_ = 0;
    int drawnX1_ = 0;
    bool firstFrame_ = true;
    int step_ = 1;
    double averageMs_ = -1;
    double frameMs_ = 1000.0 / 60.0;
    RasterWorkers workers_;
};

////////////////////////////////////////////////////////////////////////////////
// The input overlay

void OnOverlayMouse(UINT message, POINT screenPoint);
HCURSOR OverlayCursor();
void OnDisplayChanged();

void OutsideRectangles(RECT screen, RECT opening, RECT (&parts)[4]) {
    RECT hole;
    if (!IntersectRect(&hole, &screen, &opening)) {
        parts[0] = screen;
        parts[1] = parts[2] = parts[3] = {};
        return;
    }
    parts[0] = {screen.left, screen.top, screen.right, hole.top};
    parts[1] = {screen.left, hole.bottom, screen.right, screen.bottom};
    parts[2] = {screen.left, hole.top, hole.left, hole.bottom};
    parts[3] = {hole.right, hole.top, screen.right, hole.bottom};
}

bool RenderSelectionDimMask(Surface& mask, RECT screen, RECT opening, float feather) {
    if (!mask.Resize(screen.right - screen.left, screen.bottom - screen.top)) return false;
    for (int y = 0; y < mask.Height(); y++) {
        std::fill_n(mask.Row(y), mask.Width(), 0xFF000000u);
    }
    RECT hole;
    if (IntersectRect(&hole, &screen, &opening)) {
        for (int y = hole.top; y < hole.bottom; y++) {
            std::fill_n(mask.Row(y - screen.top) + hole.left - screen.left,
                        hole.right - hole.left, 0u);
        }
    }
    feather = std::max(feather, 1.0f);
    const LONG padding = static_cast<LONG>(ceilf(feather)) + 1;
    RECT bounds{opening.left - padding, opening.top - padding,
                opening.right + padding, opening.bottom + padding};
    if (IntersectRect(&bounds, &bounds, &screen)) {
        RECT parts[4];
        OutsideRectangles(bounds, opening, parts);
        for (RECT part : parts) {
            for (int y = part.top; y < part.bottom; y++) {
                uint32_t* row = mask.Row(y - screen.top);
                for (int x = part.left; x < part.right; x++) {
                    const float distance = SdRoundRect(x + 0.5f, y + 0.5f,
                        opening.left, opening.top, opening.right, opening.bottom, 0);
                    const float t = Clamp01(distance / feather);
                    const uint32_t alpha = static_cast<uint32_t>(t * t * (3 - 2 * t) * 255 + 0.5f);
                    row[x - screen.left] = alpha << 24;
                }
            }
        }
    }
    return true;
}

class InputOverlay {
  public:
    bool Create() {
        hwnd_ = CreateWindowExW(
            WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            kOverlayWindowClass, L"Magic Pointer", WS_POPUP, 0, 0, 1, 1,
            nullptr, nullptr, g_instance, nullptr);
        if (hwnd_) {
            SetLayeredWindowAttributes(hwnd_, 0, 1, LWA_ALPHA);
            if (!dimWindow_.Create(true, false, kLayerWindowClass, nullptr)) {
                Destroy();
                return false;
            }
        }
        return hwnd_ != nullptr;
    }

    void Show(int dimPercent) {
        if (!hwnd_) {
            return;
        }
        const RECT screen = VirtualScreenRect();
        ClearSelection();
        dimPercent_ = std::clamp(dimPercent, 0, 80);
        SetLayeredWindowAttributes(hwnd_, 0, 1, LWA_ALPHA);
        SetWindowPos(hwnd_, HWND_TOPMOST, screen.left, screen.top,
                     screen.right - screen.left, screen.bottom - screen.top,
                     SWP_SHOWWINDOW | SWP_NOACTIVATE);
        visible_ = true;
        g_layersChanged = true;
    }

    void SetSelection(RECT rect, double now) {
        opening_ = rect;
        dimDirty_ = true;
        if (!dimming_ && dimPercent_ > 0) {
            dimming_ = true;
            dimStart_ = now;
        }
    }

    void ClearSelection() {
        dimming_ = false;
        dimDirty_ = false;
        dimAlpha_ = 0;
        dimWindow_.Hide();
        dimMask_.Reset();
    }

    void Hide() {
        ClearSelection();
        if (hwnd_ && visible_) {
            ShowWindow(hwnd_, SW_HIDE);
        }
        visible_ = false;
    }

    double Tick(double now) {
        if (!visible_ || !dimming_) {
            return 1e9;
        }
        const double t = (now - dimStart_) / 160.0;
        const BYTE alpha = static_cast<BYTE>(dimPercent_ * 255.0 / 100.0 * EaseOutCubic(t) + 0.5);
        if (alpha != dimAlpha_ || dimDirty_) {
            if (dimDirty_) {
                const RECT screen = VirtualScreenRect();
                if (RenderSelectionDimMask(dimMask_, screen, opening_,
                        6.0f * DpiScaleAt(RectCenter(opening_)))) {
                    dimWindow_.Present(dimMask_, screen.left, screen.top, alpha);
                    dimDirty_ = false;
                }
            } else {
                dimWindow_.SetAlpha(alpha);
            }
            if (alpha) dimWindow_.Show();
            else dimWindow_.Hide();
            dimAlpha_ = alpha;
        }
        return t >= 1.0 ? 1e9 : 0;
    }

    bool Visible() const { return visible_; }
    HWND Hwnd() const { return hwnd_; }
    HWND DimHwnd() const { return dimWindow_.Hwnd(); }

    void Destroy() {
        dimWindow_.Destroy();
        dimMask_.Reset();
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
        }
        visible_ = false;
    }

    static LRESULT CALLBACK WndProc(HWND hwnd,
                                    UINT message,
                                    WPARAM wParam,
                                    LPARAM lParam) {
        switch (message) {
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;

            case WM_SETCURSOR:
                SetCursor(OverlayCursor());
                return TRUE;

            case WM_ERASEBKGND: {
                RECT rc;
                GetClientRect(hwnd, &rc);
                FillRect(reinterpret_cast<HDC>(wParam), &rc,
                         static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));
                return 1;
            }

            case WM_MOUSEMOVE:
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:
            case WM_RBUTTONDOWN:
            case WM_RBUTTONUP:
            case WM_MBUTTONUP:
            case WM_CAPTURECHANGED: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (message == WM_CAPTURECHANGED) {
                    GetCursorPos(&pt);
                } else {
                    ClientToScreen(hwnd, &pt);
                }
                OnOverlayMouse(message, pt);
                return 0;
            }

            case WM_DISPLAYCHANGE:
                OnDisplayChanged();
                break;
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

  private:
    HWND hwnd_ = nullptr;
    bool visible_ = false;
    LayeredWindow dimWindow_;
    Surface dimMask_;
    RECT opening_{};
    int dimPercent_ = 0;
    BYTE dimAlpha_ = 0;
    bool dimming_ = false;
    bool dimDirty_ = false;
    double dimStart_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// Shake detection

class ShakeDetector {
  public:
    void Configure(int sensitivity) {
        minDistance_ = 1300.0 - 100.0 * sensitivity;
        minRatio_ = 5.0 - 0.3 * sensitivity;
        Clear();
    }

    void Clear() {
        samples_.clear();
        pathLength_ = 0;
    }

    bool AddPoint(double now, POINT pt, float dpiScale) {
        if (!samples_.empty() && samples_.back().x == pt.x &&
            samples_.back().y == pt.y) {
            return false;
        }

        if (samples_.size() >= 2 && now - samples_.back().time < 4.0) {
            Sample& last = samples_.back();
            const Sample& previous = samples_[samples_.size() - 2];
            pathLength_ -= last.segment;
            last.x = pt.x;
            last.y = pt.y;
            last.segment = Distance(previous.x, previous.y, pt.x, pt.y);
            pathLength_ += last.segment;
        } else {
            const double segment =
                samples_.empty() ? 0.0
                                 : Distance(samples_.back().x,
                                            samples_.back().y, pt.x, pt.y);
            samples_.push_back({now, pt.x, pt.y, segment});
            pathLength_ += segment;
        }

        while (samples_.size() > 1 && now - samples_.front().time > kWindowMs) {
            samples_.pop_front();
            pathLength_ -= samples_.front().segment;
            samples_.front().segment = 0;
        }
        if (samples_.size() <= 1) {
            pathLength_ = 0;
        }

        if (samples_.size() < 6 || pathLength_ < minDistance_ * dpiScale) {
            return false;
        }

        LONG minX = samples_.front().x, maxX = minX;
        LONG minY = samples_.front().y, maxY = minY;
        for (const Sample& sample : samples_) {
            minX = std::min(minX, sample.x);
            maxX = std::max(maxX, sample.x);
            minY = std::min(minY, sample.y);
            maxY = std::max(maxY, sample.y);
        }
        const double diagonal = Distance(minX, minY, maxX, maxY);
        return diagonal >= 1.0 && pathLength_ >= diagonal * minRatio_;
    }

  private:
    struct Sample {
        double time;
        LONG x;
        LONG y;
        double segment;  // Distance from the previous sample.
    };

    static double Distance(LONG x1, LONG y1, LONG x2, LONG y2) {
        return std::hypot(static_cast<double>(x2 - x1),
                          static_cast<double>(y2 - y1));
    }

    static constexpr double kWindowMs = 1000.0;
    std::deque<Sample> samples_;
    double pathLength_ = 0;
    double minDistance_ = 800.0;
    double minRatio_ = 3.5;
};

bool AnyMouseButtonDown() {
    return (GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) |
            GetAsyncKeyState(VK_MBUTTON) | GetAsyncKeyState(VK_XBUTTON1) |
            GetAsyncKeyState(VK_XBUTTON2)) &
           0x8000;
}

bool ForegroundIsFullscreen();

bool CanSummonNow() {
    CURSORINFO cursorInfo{};
    cursorInfo.cbSize = sizeof(cursorInfo);
    if (!GetCursorInfo(&cursorInfo) || !(cursorInfo.flags & CURSOR_SHOWING) ||
        (cursorInfo.flags & CURSOR_SUPPRESSED)) {
        return false;
    }

    RECT clip;
    if (GetClipCursor(&clip)) {
        const RECT monitor = MonitorRectAt(cursorInfo.ptScreenPos, false);
        if (clip.left > monitor.left || clip.top > monitor.top ||
            clip.right < monitor.right || clip.bottom < monitor.bottom) {
            return false;
        }
    }

    if (g_settings.disableInFullscreen) {
        QUERY_USER_NOTIFICATION_STATE state;
        if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
            (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
             state == QUNS_PRESENTATION_MODE)) {
            return false;
        }
        if (ForegroundIsFullscreen()) {
            return false;
        }
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Apps where shaking the mouse is part of using them

bool WildcardMatch(const wchar_t* pattern, const wchar_t* text) {
    const wchar_t* star = nullptr;
    const wchar_t* resume = nullptr;
    while (*text) {
        if (*pattern == L'*') {
            star = pattern++;
            resume = text;
        } else if (*pattern == L'?' || towlower(*pattern) == towlower(*text)) {
            pattern++;
            text++;
        } else if (star) {
            pattern = star + 1;
            text = ++resume;
        } else {
            return false;
        }
    }
    while (*pattern == L'*') {
        pattern++;
    }
    return !*pattern;
}

std::wstring ProcessPathOfWindow(HWND hwnd) {
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    if (!processId) {
        return {};
    }
    HANDLE process =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return {};
    }
    WCHAR path[MAX_PATH * 2];
    DWORD size = ARRAYSIZE(path);
    std::wstring result;
    if (QueryFullProcessImageNameW(process, 0, path, &size)) {
        result.assign(path, size);
    }
    CloseHandle(process);
    return result;
}

bool IsAppExcluded(HWND hwnd) {
    if (!hwnd || g_settings.excludedApps.empty()) {
        return false;
    }
    hwnd = GetAncestor(hwnd, GA_ROOT);
    if (!hwnd) {
        return false;
    }
    const std::wstring path = ProcessPathOfWindow(hwnd);
    const size_t slash = path.find_last_of(L"\\/");
    const std::wstring name =
        slash == std::wstring::npos ? path : path.substr(slash + 1);
    WCHAR title[256] = L"";
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    for (const std::wstring& pattern : g_settings.excludedApps) {
        if (pattern.find_first_of(L"\\/:") != std::wstring::npos) {
            if (!path.empty() && WildcardMatch(pattern.c_str(), path.c_str())) {
                return true;
            }
        } else if (!name.empty() &&
                   (WildcardMatch(pattern.c_str(), name.c_str()) ||
                    (pattern.find(L'.') == std::wstring::npos &&
                     WildcardMatch((pattern + L".exe").c_str(), name.c_str())))) {
            return true;
        }
        if (title[0] && WildcardMatch(pattern.c_str(), title)) {
            return true;
        }
    }
    return false;
}

bool IsWindowCloaked(HWND hwnd);

bool ForegroundIsFullscreen() {
    HWND hwnd = GetForegroundWindow();
    if (!hwnd || !IsWindowVisible(hwnd) || IsWindowCloaked(hwnd)) {
        return false;
    }
    WCHAR className[64] = L"";
    GetClassNameW(hwnd, className, ARRAYSIZE(className));
    for (PCWSTR shell : {L"Progman", L"WorkerW", L"Shell_TrayWnd",
                         L"Shell_SecondaryTrayWnd"}) {
        if (wcscmp(className, shell) == 0) {
            return false;
        }
    }
    const LONG style = GetWindowLongW(hwnd, GWL_STYLE);
    if ((style & WS_CAPTION) == WS_CAPTION) {
        return false;
    }
    RECT rect;
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    if (!GetWindowRect(hwnd, &rect) ||
        !GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST),
                         &monitor)) {
        return false;
    }
    return rect.left <= monitor.rcMonitor.left &&
           rect.top <= monitor.rcMonitor.top &&
           rect.right >= monitor.rcMonitor.right &&
           rect.bottom >= monitor.rcMonitor.bottom;
}

bool ShakeExcludedAt(POINT pt) {
    if (g_settings.excludedApps.empty()) {
        return false;
    }
    return IsAppExcluded(GetForegroundWindow()) || IsAppExcluded(WindowFromPoint(pt));
}

////////////////////////////////////////////////////////////////////////////////
// Keyboard shortcut parsing, for strings like "Win+Shift+G"

bool ParseHotkey(const std::wstring& text, UINT& modifiers, UINT& key) {
    modifiers = 0;
    key = 0;
    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(L'+', start);
        if (end == std::wstring::npos) {
            end = text.size();
        }
        std::wstring token = Trim(text.substr(start, end - start));
        start = end + 1;
        if (token.empty()) {
            if (end == text.size()) {
                break;
            }
            continue;
        }
        for (wchar_t& c : token) {
            c = towlower(c);
        }

        if (token == L"ctrl" || token == L"control") {
            modifiers |= MOD_CONTROL;
        } else if (token == L"alt") {
            modifiers |= MOD_ALT;
        } else if (token == L"shift") {
            modifiers |= MOD_SHIFT;
        } else if (token == L"win" || token == L"windows" ||
                   token == L"meta" || token == L"super") {
            modifiers |= MOD_WIN;
        } else if (token.size() == 1 &&
                   ((token[0] >= L'a' && token[0] <= L'z') ||
                    (token[0] >= L'0' && token[0] <= L'9'))) {
            key = towupper(token[0]);
        } else if (token.size() >= 2 && token.size() <= 3 && token[0] == L'f' &&
                   iswdigit(token[1])) {
            const int number = _wtoi(token.c_str() + 1);
            if (number >= 1 && number <= 24) {
                key = VK_F1 + number - 1;
            }
        } else {
            static const struct {
                PCWSTR name;
                UINT vk;
            } kKeys[] = {
                {L"space", VK_SPACE},     {L"enter", VK_RETURN},
                {L"return", VK_RETURN},   {L"tab", VK_TAB},
                {L"backspace", VK_BACK},  {L"insert", VK_INSERT},
                {L"ins", VK_INSERT},      {L"delete", VK_DELETE},
                {L"del", VK_DELETE},      {L"home", VK_HOME},
                {L"end", VK_END},         {L"pageup", VK_PRIOR},
                {L"pgup", VK_PRIOR},      {L"pagedown", VK_NEXT},
                {L"pgdn", VK_NEXT},       {L"up", VK_UP},
                {L"down", VK_DOWN},       {L"left", VK_LEFT},
                {L"right", VK_RIGHT},     {L"printscreen", VK_SNAPSHOT},
                {L"prtsc", VK_SNAPSHOT},  {L"pause", VK_PAUSE},
                {L"`", VK_OEM_3},         {L"-", VK_OEM_MINUS},
                {L"=", VK_OEM_PLUS},      {L"[", VK_OEM_4},
                {L"]", VK_OEM_6},         {L"\\", VK_OEM_5},
                {L";", VK_OEM_1},         {L"'", VK_OEM_7},
                {L",", VK_OEM_COMMA},     {L".", VK_OEM_PERIOD},
                {L"/", VK_OEM_2},
            };
            for (const auto& entry : kKeys) {
                if (token == entry.name) {
                    key = entry.vk;
                    break;
                }
            }
            if (!key) {
                return false;
            }
        }
    }
    return key != 0;
}

////////////////////////////////////////////////////////////////////////////////
// Finding what's under the pointer with UI Automation

struct PickResult {
    uint32_t id = 0;
    bool found = false;
    RECT rect{};
    std::wstring text;
};

bool IsWindowCloaked(HWND hwnd) {
    using DwmGetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, PVOID, DWORD);
    static auto getAttribute = GetProc<DwmGetWindowAttribute_t>(
        L"dwmapi.dll", "DwmGetWindowAttribute");
    DWORD cloaked = 0;
    return getAttribute &&
           SUCCEEDED(getAttribute(hwnd, 14 /* DWMWA_CLOAKED */, &cloaked,
                                  sizeof(cloaked))) &&
           cloaked;
}

HWND TopLevelWindowAt(POINT pt) {
    const DWORD self = GetCurrentProcessId();
    for (HWND hwnd = GetTopWindow(nullptr); hwnd;
         hwnd = GetWindow(hwnd, GW_HWNDNEXT)) {
        if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
            continue;
        }
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == self) {
            continue;
        }
        const LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if (exStyle & WS_EX_TRANSPARENT) {
            continue;
        }
        RECT rc;
        if (!GetWindowRect(hwnd, &rc) || !PtInRect(&rc, pt)) {
            continue;
        }
        if (exStyle & WS_EX_LAYERED) {
            BYTE alpha = 255;
            DWORD flags = 0;
            COLORREF key;
            if (GetLayeredWindowAttributes(hwnd, &key, &alpha, &flags) &&
                (flags & LWA_ALPHA) && alpha == 0) {
                continue;
            }
        }
        if (IsWindowCloaked(hwnd)) {
            continue;
        }
        HRGN region = CreateRectRgn(0, 0, 0, 0);
        const int regionType = region ? GetWindowRgn(hwnd, region) : ERROR;
        const bool inRegion =
            regionType == ERROR ||
            (regionType != NULLREGION &&
             PtInRegion(region, pt.x - rc.left, pt.y - rc.top));
        if (region) {
            DeleteObject(region);
        }
        if (inRegion) {
            return hwnd;
        }
    }
    return nullptr;
}

HWND DeepestChildAt(HWND hwnd, POINT pt) {
    for (int depth = 0; depth < 32; depth++) {
        POINT client = pt;
        ScreenToClient(hwnd, &client);
        HWND child = ChildWindowFromPointEx(
            hwnd, client, CWP_SKIPINVISIBLE | CWP_SKIPTRANSPARENT);
        if (!child || child == hwnd) {
            break;
        }
        hwnd = child;
    }
    return hwnd;
}

class ElementPicker {
  public:
    bool Start(HWND notify) {
        if (thread_) {
            return true;
        }
        notify_ = notify;
        stop_ = false;
        event_ = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (!event_) {
            return false;
        }
        thread_ = CreateThread(nullptr, 0, ThreadProc, this, 0, nullptr);
        if (!thread_) {
            CloseHandle(event_);
            event_ = nullptr;
            return false;
        }
        return true;
    }

    void Stop() {
        if (!thread_) {
            return;
        }
        stop_ = true;
        SetEvent(event_);
        if (WaitForSingleObject(thread_, 3000) == WAIT_OBJECT_0) {
            CloseHandle(thread_);
            CloseHandle(event_);
        }
        thread_ = nullptr;
        event_ = nullptr;
    }

    uint32_t Request(POINT pt) {
        if (!thread_) {
            return 0;
        }
        std::lock_guard<std::mutex> lock(mutex_);
        pendingPoint_ = pt;
        pendingId_ = ++lastId_;
        hasPending_ = true;
        SetEvent(event_);
        return pendingId_;
    }

    uint32_t LatestId() {
        std::lock_guard<std::mutex> lock(mutex_);
        return lastId_;
    }

  private:
    static DWORD WINAPI ThreadProc(LPVOID param) {
        static_cast<ElementPicker*>(param)->Run();
        return 0;
    }

    void Run() {
        const HRESULT coInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

        ComPtr<IUIAutomation> automation;
        if (FAILED(CoCreateInstance(kClsidCUIAutomation8, nullptr,
                                    CLSCTX_INPROC_SERVER, kIidIUIAutomation,
                                    automation.PutVoid()))) {
            CoCreateInstance(kClsidCUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                             kIidIUIAutomation, automation.PutVoid());
        }

        ComPtr<IUIAutomationCacheRequest> cache;
        ComPtr<IUIAutomationCondition> condition;
        if (automation) {
            ComPtr<IUIAutomation2> automation2;
            if (SUCCEEDED(automation->QueryInterface(kIidIUIAutomation2,
                                                     automation2.PutVoid()))) {
                automation2->put_ConnectionTimeout(1500);
                automation2->put_TransactionTimeout(1500);
            }
            if (SUCCEEDED(automation->CreateCacheRequest(cache.Put()))) {
                cache->AddProperty(UIA_BoundingRectanglePropertyId);
                cache->AddProperty(UIA_ControlTypePropertyId);
                cache->AddProperty(UIA_IsOffscreenPropertyId);
                cache->AddProperty(UIA_NamePropertyId);
            }
            automation->get_ControlViewCondition(condition.Put());
        }
        if (!automation || !cache || !condition) {
            Wh_Log(L"UI Automation is unavailable, outlining windows only");
        }

        while (!stop_) {
            WaitForSingleObject(event_, INFINITE);
            if (stop_) {
                break;
            }
            POINT pt;
            uint32_t id;
            {
                std::lock_guard<std::mutex> lock(mutex_);
                if (!hasPending_) {
                    continue;
                }
                pt = pendingPoint_;
                id = pendingId_;
                hasPending_ = false;
            }

            auto result = std::make_unique<PickResult>();
            result->id = id;
            Pick(automation.Get(), cache.Get(), condition.Get(), pt, *result);
            if (stop_) {
                break;
            }
            PostOwned(notify_, WM_APP_PICK, std::move(result));
        }

        condition.Reset();
        cache.Reset();
        automation.Reset();
        if (SUCCEEDED(coInit)) {
            CoUninitialize();
        }
    }

    static bool IsMeaningfulType(CONTROLTYPEID type) {
        switch (type) {
            case UIA_ButtonControlTypeId:
            case UIA_CheckBoxControlTypeId:
            case UIA_ComboBoxControlTypeId:
            case UIA_EditControlTypeId:
            case UIA_HyperlinkControlTypeId:
            case UIA_ImageControlTypeId:
            case UIA_ListItemControlTypeId:
            case UIA_MenuItemControlTypeId:
            case UIA_RadioButtonControlTypeId:
            case UIA_SliderControlTypeId:
            case UIA_SplitButtonControlTypeId:
            case UIA_TabItemControlTypeId:
            case UIA_TreeItemControlTypeId:
            case UIA_DataItemControlTypeId:
            case UIA_HeaderItemControlTypeId:
                return true;
        }
        return false;
    }

    static bool IsLabelContainer(CONTROLTYPEID type) {
        return type == UIA_ButtonControlTypeId ||
               type == UIA_HyperlinkControlTypeId ||
               type == UIA_ListItemControlTypeId ||
               type == UIA_MenuItemControlTypeId ||
               type == UIA_TabItemControlTypeId ||
               type == UIA_TreeItemControlTypeId ||
               type == UIA_DataItemControlTypeId ||
               type == UIA_HeaderItemControlTypeId ||
               type == UIA_SplitButtonControlTypeId;
    }

    void Pick(IUIAutomation* automation,
              IUIAutomationCacheRequest* cache,
              IUIAutomationCondition* condition,
              POINT pt,
              PickResult& out) {
        HWND top = TopLevelWindowAt(pt);
        if (!top) {
            return;
        }
        HWND target = DeepestChildAt(top, pt);

        const RECT monitor = MonitorRectAt(pt, false);
        const double monitorArea =
            double(monitor.right - monitor.left) * (monitor.bottom - monitor.top);
        auto area = [](const RECT& rc) {
            return double(rc.right - rc.left) * (rc.bottom - rc.top);
        };
        auto reasonable = [&](const RECT& rc, double maxShare) {
            const LONG w = rc.right - rc.left;
            const LONG h = rc.bottom - rc.top;
            return w >= 6 && h >= 6 && area(rc) <= monitorArea * maxShare;
        };

        auto fallbackToWindow = [&] {
            RECT rc;
            if (target != top && GetWindowRect(target, &rc) &&
                reasonable(rc, 0.6) && PtInRect(&rc, pt)) {
                out.found = true;
                out.rect = rc;
            }
        };

        if (!automation || !cache || !condition) {
            fallbackToWindow();
            return;
        }

        struct Node {
            IUIAutomationElement* element;
            RECT rect;
            CONTROLTYPEID type;
        };
        std::vector<Node> path;
        auto release = [&] {
            for (Node& node : path) {
                node.element->Release();
            }
            path.clear();
        };

        IUIAutomationElement* element = nullptr;
        if (FAILED(automation->ElementFromHandleBuildCache(target, cache,
                                                           &element)) ||
            !element) {
            fallbackToWindow();
            return;
        }
        Node root{element, {}, 0};
        element->get_CachedBoundingRectangle(&root.rect);
        element->get_CachedControlType(&root.type);
        path.push_back(root);

        for (int depth = 0; depth < 40 && !stop_; depth++) {
            IUIAutomationElementArray* children = nullptr;
            if (FAILED(path.back().element->FindAllBuildCache(
                    TreeScope_Children, condition, cache, &children)) ||
                !children) {
                break;
            }
            int length = 0;
            children->get_Length(&length);
            Node best{nullptr, {}, 0};
            double bestArea = 0;
            for (int i = 0; i < length && i < 2000; i++) {
                IUIAutomationElement* child = nullptr;
                if (FAILED(children->GetElement(i, &child)) || !child) {
                    continue;
                }
                RECT rc{};
                BOOL offscreen = FALSE;
                CONTROLTYPEID type = 0;
                child->get_CachedBoundingRectangle(&rc);
                child->get_CachedIsOffscreen(&offscreen);
                child->get_CachedControlType(&type);
                const double childArea = area(rc);
                if (!offscreen && childArea > 0 && PtInRect(&rc, pt) &&
                    (!best.element || childArea <= bestArea)) {
                    if (best.element) {
                        best.element->Release();
                    }
                    best = {child, rc, type};
                    bestArea = childArea;
                } else {
                    child->Release();
                }
            }
            children->Release();
            if (!best.element) {
                break;
            }
            path.push_back(best);
        }

        int chosen = -1;
        int fallback = -1;
        for (int i = static_cast<int>(path.size()) - 1; i >= 0; i--) {
            const Node& node = path[i];
            if (!reasonable(node.rect, 0.85)) {
                if (area(node.rect) > monitorArea * 0.85) {
                    break;
                }
                continue;
            }
            if (node.type == UIA_TextControlTypeId) {
                if (i > 0 && IsLabelContainer(path[i - 1].type) &&
                    reasonable(path[i - 1].rect, 0.85)) {
                    continue;
                }
                chosen = i;
                break;
            }
            if (IsMeaningfulType(node.type)) {
                chosen = i;
                break;
            }
            if (fallback < 0 && i > 0 && reasonable(node.rect, 0.6) &&
                node.rect.right - node.rect.left >= 24 &&
                node.rect.bottom - node.rect.top >= 16) {
                fallback = i;
            }
        }
        if (chosen < 0) {
            chosen = fallback;
        }

        if (chosen >= 0) {
            out.found = true;
            out.rect = path[chosen].rect;
            BSTR name = nullptr;
            if (SUCCEEDED(path[chosen].element->get_CachedName(&name)) && name) {
                out.text = Trim(std::wstring(name, SysStringLen(name)));
                SysFreeString(name);
            }
            if (out.text.size() > 4000) {
                out.text.resize(4000);
            }
        } else {
            fallbackToWindow();
        }
        release();
    }

    HANDLE thread_ = nullptr;
    HANDLE event_ = nullptr;
    HWND notify_ = nullptr;
    std::atomic<bool> stop_{false};
    std::mutex mutex_;
    POINT pendingPoint_{};
    uint32_t pendingId_ = 0;
    uint32_t lastId_ = 0;
    bool hasPending_ = false;
};

////////////////////////////////////////////////////////////////////////////////
// Screen capture, PNG and the clipboard

bool CaptureScreen(const RECT& rect, Image& out) {
    const int width = rect.right - rect.left;
    const int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0) {
        return false;
    }
    HDC screen = GetDC(nullptr);
    if (!screen) {
        return false;
    }
    HDC memory = CreateCompatibleDC(screen);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool ok = false;
    if (memory && bitmap && bits) {
        HGDIOBJ old = SelectObject(memory, bitmap);
        ok = BitBlt(memory, 0, 0, width, height, screen, rect.left, rect.top,
                    SRCCOPY | CAPTUREBLT);
        GdiFlush();
        SelectObject(memory, old);
        if (ok) {
            const uint32_t* pixels = static_cast<const uint32_t*>(bits);
            out.width = width;
            out.height = height;
            out.pixels.assign(pixels, pixels + static_cast<size_t>(width) * height);
            for (uint32_t& pixel : out.pixels) {
                pixel |= 0xFF000000;
            }
        }
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    if (memory) {
        DeleteDC(memory);
    }
    ReleaseDC(nullptr, screen);
    return ok;
}

bool EncodeImage(const Image& image,
                 std::vector<uint8_t>& out,
                 bool jpeg,
                 float quality = 0.9f) {
    if (image.Empty()) {
        return false;
    }
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IStream> stream;
    ComPtr<IWICBitmapEncoder> encoder;
    ComPtr<IWICBitmapFrameEncode> frame;
    ComPtr<IPropertyBag2> properties;
    if (FAILED(CoCreateInstance(kClsidWICImagingFactory1, nullptr,
                                CLSCTX_INPROC_SERVER, kIidIWICImagingFactory,
                                factory.PutVoid())) ||
        FAILED(CreateStreamOnHGlobal(nullptr, TRUE, stream.Put())) ||
        FAILED(factory->CreateEncoder(
            jpeg ? kGuidContainerFormatJpeg : kGuidContainerFormatPng, nullptr,
            encoder.Put())) ||
        FAILED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) ||
        FAILED(encoder->CreateNewFrame(frame.Put(), properties.Put()))) {
        return false;
    }
    if (jpeg && properties) {
        PROPBAG2 option{};
        option.pstrName = const_cast<LPOLESTR>(L"ImageQuality");
        VARIANT value;
        VariantInit(&value);
        value.vt = VT_R4;
        value.fltVal = quality;
        properties->Write(1, &option, &value);
    }
    if (FAILED(frame->Initialize(properties.Get())) ||
        FAILED(frame->SetSize(image.width, image.height))) {
        return false;
    }
    WICPixelFormatGUID format = kGuidWICPixelFormat24bppBGR;
    if (FAILED(frame->SetPixelFormat(&format)) ||
        !IsEqualGUID(format, kGuidWICPixelFormat24bppBGR)) {
        return false;
    }
    const UINT stride = (static_cast<UINT>(image.width) * 3 + 3) & ~3u;
    std::vector<BYTE> rows(static_cast<size_t>(stride) * image.height);
    for (int y = 0; y < image.height; y++) {
        BYTE* dst = &rows[static_cast<size_t>(y) * stride];
        const uint32_t* src = &image.pixels[static_cast<size_t>(y) * image.width];
        for (int x = 0; x < image.width; x++) {
            dst[x * 3] = src[x] & 0xFF;
            dst[x * 3 + 1] = (src[x] >> 8) & 0xFF;
            dst[x * 3 + 2] = (src[x] >> 16) & 0xFF;
        }
    }
    if (FAILED(frame->WritePixels(image.height, stride,
                                  static_cast<UINT>(rows.size()), rows.data())) ||
        FAILED(frame->Commit()) || FAILED(encoder->Commit())) {
        return false;
    }

    HGLOBAL global = nullptr;
    STATSTG stat{};
    if (FAILED(GetHGlobalFromStream(stream.Get(), &global)) ||
        FAILED(stream->Stat(&stat, STATFLAG_NONAME))) {
        return false;
    }
    const size_t size = static_cast<size_t>(stat.cbSize.QuadPart);
    const void* data = GlobalLock(global);
    if (!data) {
        return false;
    }
    out.assign(static_cast<const uint8_t*>(data),
               static_cast<const uint8_t*>(data) + size);
    GlobalUnlock(global);
    return !out.empty();
}

bool EncodePng(const Image& image, std::vector<uint8_t>& out) {
    return EncodeImage(image, out, false);
}

std::wstring ScreenshotFolder(const std::wstring& configuredFolder) {
    std::wstring folder = configuredFolder;
    if (folder.empty()) {
        // Use the known folder so redirected Pictures/OneDrive locations work.
        constexpr GUID screenshotsId = {
            0xb7bede81, 0xdf94, 0x4682, {0xa7, 0xd8, 0x57, 0xa5, 0x26, 0x20, 0xb8, 0x6f}};
        PWSTR path = nullptr;
        const HRESULT result = SHGetKnownFolderPath(screenshotsId, KF_FLAG_CREATE,
                                                    nullptr, &path);
        if (SUCCEEDED(result) && path) {
            folder = path;
        }
        CoTaskMemFree(path);
        if (folder.empty()) {
            // Screenshots wasn't a known folder on Windows 7.
            const OsVersion& version = GetOsVersion();
            if (version.major > 6 || (version.major == 6 && version.minor > 1)) {
                return {};
            }
            WCHAR pictures[MAX_PATH];
            if (FAILED(SHGetFolderPathW(nullptr, CSIDL_MYPICTURES | CSIDL_FLAG_CREATE,
                                       nullptr, SHGFP_TYPE_CURRENT, pictures))) {
                return {};
            }
            folder = std::wstring(pictures) + L"\\Screenshots";
        }
    } else {
        if (folder.size() >= 2 && folder.front() == L'"' && folder.back() == L'"') {
            folder = folder.substr(1, folder.size() - 2);
        }
        const DWORD required = ExpandEnvironmentStringsW(folder.c_str(), nullptr, 0);
        if (!required || required > 32768) {
            return {};
        }
        std::vector<WCHAR> expanded(required);
        const DWORD length = ExpandEnvironmentStringsW(folder.c_str(), expanded.data(), required);
        if (!length || length > required) {
            return {};
        }
        folder.assign(expanded.data());
    }
    std::replace(folder.begin(), folder.end(), L'/', L'\\');
    const bool drivePath = folder.size() >= 3 && iswalpha(folder[0]) &&
                           folder[1] == L':' && folder[2] == L'\\';
    const bool uncPath = folder.size() > 2 && folder[0] == L'\\' && folder[1] == L'\\';
    if (!drivePath && !uncPath) {
        return {};  // Never save relative to the Windhawk working directory.
    }
    const int created = SHCreateDirectoryExW(nullptr, folder.c_str(), nullptr);
    if (created != ERROR_SUCCESS && created != ERROR_ALREADY_EXISTS &&
        created != ERROR_FILE_EXISTS) {
        return {};
    }
    const DWORD attributes = GetFileAttributesW(folder.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return {};
    }
    return folder;
}

bool SaveScreenshot(const Image& image, const std::wstring& configuredFolder,
                    std::wstring& savedPath) {
    savedPath.clear();
    if (image.width <= 0 || image.height <= 0 ||
        static_cast<uint64_t>(image.width) * image.height > UINT_MAX / 4 ||
        image.pixels.size() != static_cast<size_t>(image.width) * image.height) {
        return false;
    }
    std::vector<uint8_t> png;
    if (!EncodePng(image, png) || png.size() > MAXDWORD) {
        return false;
    }
    std::wstring folder = ScreenshotFolder(configuredFolder);
    if (folder.empty()) {
        return false;
    }
    if (folder.back() != L'\\') {
        folder += L'\\';
    }
    SYSTEMTIME time{};
    GetLocalTime(&time);
    WCHAR name[80];
    swprintf(name, ARRAYSIZE(name), L"Magic Pointer %04u-%02u-%02u %02u%02u%02u-%03u",
             time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute,
             time.wSecond, time.wMilliseconds);
    for (unsigned attempt = 0; attempt < 1000; attempt++) {
        const std::wstring path = folder + name +
            (attempt ? L"-" + std::to_wstring(attempt) : L"") + L".png";
        HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
                                  nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file == INVALID_HANDLE_VALUE) {
            const DWORD error = GetLastError();
            if (error == ERROR_FILE_EXISTS || error == ERROR_ALREADY_EXISTS) {
                continue;
            }
            return false;
        }
        DWORD written = 0;
        const bool ok = WriteFile(file, png.data(), static_cast<DWORD>(png.size()),
                                  &written, nullptr) && written == png.size();
        CloseHandle(file);
        if (!ok) {
            DeleteFileW(path.c_str());
            return false;
        }
        savedPath = path;
        return true;
    }
    return false;
}

bool OpenClipboardWithRetry(HWND owner) {
    for (int attempt = 0; attempt < 10; attempt++) {
        if (OpenClipboard(owner)) {
            return true;
        }
        Sleep(15);
    }
    return false;
}

HGLOBAL GlobalFromBytes(const void* data, size_t size) {
    HGLOBAL global = GlobalAlloc(GMEM_MOVEABLE, size);
    if (global) {
        void* dst = GlobalLock(global);
        if (dst) {
            memcpy(dst, data, size);
            GlobalUnlock(global);
        } else {
            GlobalFree(global);
            global = nullptr;
        }
    }
    return global;
}

struct ClipboardImageData {
    std::vector<BYTE> dib, dibV5;
    std::vector<uint8_t> png;
};

bool BuildClipboardImageData(const Image& image, ClipboardImageData& data) {
    data = {};
    if (image.width <= 0 || image.height <= 0 ||
        static_cast<uint64_t>(image.width) * image.height > UINT_MAX / 4 ||
        image.pixels.size() < static_cast<uint64_t>(image.width) * image.height) return false;
    const UINT stride = (static_cast<UINT>(image.width) * 3 + 3) & ~3u;
    data.dib.resize(sizeof(BITMAPINFOHEADER) + static_cast<size_t>(stride) * image.height);
    BITMAPINFOHEADER* header = reinterpret_cast<BITMAPINFOHEADER*>(data.dib.data());
    header->biSize = sizeof(BITMAPINFOHEADER);
    header->biWidth = image.width;
    header->biHeight = image.height;
    header->biPlanes = 1;
    header->biBitCount = 24;
    header->biCompression = BI_RGB;
    header->biSizeImage = stride * image.height;
    BYTE* pixels = data.dib.data() + sizeof(BITMAPINFOHEADER);
    for (int y = 0; y < image.height; y++) {
        BYTE* dst = pixels + static_cast<size_t>(image.height - 1 - y) * stride;
        const uint32_t* src = &image.pixels[static_cast<size_t>(y) * image.width];
        for (int x = 0; x < image.width; x++) {
            dst[x * 3] = src[x] & 0xFF;
            dst[x * 3 + 1] = (src[x] >> 8) & 0xFF;
            dst[x * 3 + 2] = (src[x] >> 16) & 0xFF;
        }
    }

    const size_t pixelBytes = static_cast<size_t>(image.width) * image.height * 4;
    data.dibV5.resize(sizeof(BITMAPV5HEADER) + pixelBytes);
    auto* v5 = reinterpret_cast<BITMAPV5HEADER*>(data.dibV5.data());
    v5->bV5Size = sizeof(BITMAPV5HEADER);
    v5->bV5Width = image.width;
    v5->bV5Height = -image.height;
    v5->bV5Planes = 1;
    v5->bV5BitCount = 32;
    v5->bV5Compression = BI_BITFIELDS;
    v5->bV5SizeImage = static_cast<DWORD>(pixelBytes);
    v5->bV5RedMask = 0x00FF0000;
    v5->bV5GreenMask = 0x0000FF00;
    v5->bV5BlueMask = 0x000000FF;
    v5->bV5AlphaMask = 0xFF000000;
    v5->bV5CSType = LCS_sRGB;
    v5->bV5Intent = LCS_GM_IMAGES;
    auto* opaquePixels = reinterpret_cast<uint32_t*>(data.dibV5.data() + sizeof(BITMAPV5HEADER));
    for (size_t i = 0; i < pixelBytes / 4; i++) opaquePixels[i] = image.pixels[i] | 0xFF000000u;
    EncodePng(image, data.png);
    return true;
}

bool CopyImageToClipboard(HWND owner, const Image& image) {
    ClipboardImageData data;
    if (!BuildClipboardImageData(image, data)) return false;
    struct Format {
        UINT type;
        HGLOBAL memory;
    } formats[]{
        {RegisterClipboardFormatW(L"PNG"), data.png.empty() ? nullptr : GlobalFromBytes(data.png.data(), data.png.size())},
        {CF_DIBV5, GlobalFromBytes(data.dibV5.data(), data.dibV5.size())},
        {CF_DIB, GlobalFromBytes(data.dib.data(), data.dib.size())},
    };
    bool ok = false;
    if (OpenClipboardWithRetry(owner)) {
        if (EmptyClipboard()) {
            for (Format& format : formats) {
                if (format.type && format.memory && SetClipboardData(format.type, format.memory)) {
                    format.memory = nullptr;  // Ownership passed to Windows.
                    ok = true;
                }
            }
        }
        CloseClipboard();
    }
    for (Format& format : formats) if (format.memory) GlobalFree(format.memory);
    return ok;
}

std::vector<BYTE> BuildClipboardFileDrop(const std::vector<std::wstring>& paths) {
    size_t characters = 1;  // The list ends with one more terminator.
    for (const std::wstring& path : paths) {
        if (path.empty() || path.find(L'\0') != std::wstring::npos) return {};
        characters += path.size() + 1;
    }
    if (paths.empty()) return {};
    std::vector<BYTE> bytes(sizeof(DROPFILES) + characters * sizeof(wchar_t), 0);
    auto* drop = reinterpret_cast<DROPFILES*>(bytes.data());
    drop->pFiles = sizeof(DROPFILES);
    drop->fWide = TRUE;
    auto* names = reinterpret_cast<wchar_t*>(bytes.data() + sizeof(DROPFILES));
    for (const std::wstring& path : paths) {
        memcpy(names, path.data(), path.size() * sizeof(wchar_t));
        names += path.size() + 1;  // Its terminator is already zero.
    }
    return bytes;
}

bool CopyImageFileToClipboard(HWND owner, const std::vector<std::wstring>& paths,
                              DWORD expectedSequence = 0) {
    for (const std::wstring& path : paths) {
        const DWORD attributes = GetFileAttributesW(path.c_str());
        if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) return false;
    }
    const auto bytes = BuildClipboardFileDrop(paths);
    HGLOBAL drop = bytes.empty() ? nullptr : GlobalFromBytes(bytes.data(), bytes.size());
    const DWORD effect = DROPEFFECT_COPY;
    HGLOBAL copyEffect = GlobalFromBytes(&effect, sizeof(effect));
    const UINT effectFormat = RegisterClipboardFormatW(L"Preferred DropEffect");
    bool ok = false;
    if (drop && OpenClipboardWithRetry(owner)) {
        if ((!expectedSequence || GetClipboardSequenceNumber() == expectedSequence) &&
            EmptyClipboard() && SetClipboardData(CF_HDROP, drop)) {
            drop = nullptr;
            ok = true;
            if (effectFormat && copyEffect && SetClipboardData(effectFormat, copyEffect)) copyEffect = nullptr;
        }
        CloseClipboard();
    }
    if (drop) GlobalFree(drop);
    if (copyEffect) GlobalFree(copyEffect);
    return ok;
}

std::wstring g_storageDir;
extern std::atomic<bool> g_stopping;
constexpr double kGeminiFileLifetimeMs = 30.0 * 60 * 1000;
struct TemporaryGeminiFile { std::wstring path; double expires; };
std::mutex g_geminiFilesMutex;
std::vector<TemporaryGeminiFile> g_geminiFiles;

double CleanupGeminiFiles(double now) {
    double next = 1e9;
    std::lock_guard<std::mutex> lock(g_geminiFilesMutex);
    for (auto it = g_geminiFiles.begin(); it != g_geminiFiles.end();) {
        if (now >= it->expires) {
            if (DeleteFileW(it->path.c_str()) || GetLastError() == ERROR_FILE_NOT_FOUND) {
                it = g_geminiFiles.erase(it);
                continue;
            }
            it->expires = now + 60000;  // An upload may still have the file open.
        }
        next = std::min(next, it->expires - now);
        ++it;
    }
    return next;
}

void DeleteExpiredGeminiFiles(bool all = false) {
    std::lock_guard<std::mutex> lock(g_geminiFilesMutex);
    if (g_storageDir.empty()) return;
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW((g_storageDir + L"\\gemini-selection-*.png").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE) return;
    FILETIME current{};
    GetSystemTimeAsFileTime(&current);
    auto ticks = [](FILETIME time) { return (static_cast<uint64_t>(time.dwHighDateTime) << 32) | time.dwLowDateTime; };
    do {
        if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            (all || (ticks(current) >= ticks(data.ftLastWriteTime) &&
             ticks(current) - ticks(data.ftLastWriteTime) >= static_cast<uint64_t>(kGeminiFileLifetimeMs * 10000)))) {
            DeleteFileW((g_storageDir + L"\\" + data.cFileName).c_str());
        }
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

std::wstring WriteGeminiImageFile(const Image& image, HWND notify) {
    if (g_storageDir.empty() || image.width <= 0 || image.height <= 0 ||
        image.pixels.size() != static_cast<size_t>(image.width) * image.height) return {};
    std::vector<uint8_t> png;
    if (!EncodePng(image, png) || png.size() > MAXDWORD) return {};
    // Serialize file creation with shutdown cleanup so an in-flight handoff
    // cannot leave a new screenshot behind after the mod is disabled.
    std::lock_guard<std::mutex> lock(g_geminiFilesMutex);
    if (g_stopping) return {};
    static std::atomic<unsigned> sequence{0};
    const std::wstring path = g_storageDir + L"\\gemini-selection-" +
        std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64()) +
        L"-" + std::to_wstring(++sequence) + L".png";
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                              CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (file == INVALID_HANDLE_VALUE) return {};
    DWORD written = 0;
    const bool ok = WriteFile(file, png.data(), static_cast<DWORD>(png.size()), &written, nullptr) && written == png.size();
    CloseHandle(file);  // Close before Chrome opens the file.
    if (!ok) { DeleteFileW(path.c_str()); return {}; }
    g_geminiFiles.push_back({path, NowMs() + kGeminiFileLifetimeMs});
    if (notify) PostMessageW(notify, WM_APP_TEMP_FILE, 0, 0);
    return path;
}

bool CopyTextToClipboard(HWND owner, const std::wstring& text) {
    HGLOBAL global =
        GlobalFromBytes(text.c_str(), (text.size() + 1) * sizeof(wchar_t));
    if (!global) {
        return false;
    }
    if (!OpenClipboardWithRetry(owner)) {
        GlobalFree(global);
        return false;
    }
    EmptyClipboard();
    const bool ok = SetClipboardData(CF_UNICODETEXT, global) != nullptr;
    if (!ok) {
        GlobalFree(global);
    }
    CloseClipboard();
    return ok;
}

std::wstring ReadClipboardText(HWND owner) {
    std::wstring text;
    if (!IsClipboardFormatAvailable(CF_UNICODETEXT) ||
        !OpenClipboardWithRetry(owner)) {
        return text;
    }
    if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
        if (const wchar_t* chars = static_cast<const wchar_t*>(GlobalLock(data))) {
            text = chars;
            GlobalUnlock(data);
        }
    }
    CloseClipboard();
    return text;
}

////////////////////////////////////////////////////////////////////////////////
// Opening the browser

std::atomic<int> g_helperThreads{0};

std::wstring Lowercase(std::wstring text) {
    for (wchar_t& c : text) c = towlower(c);
    return text;
}

std::wstring FileNameOf(const std::wstring& path) {
    const size_t slash = path.find_last_of(L"\\/");
    return Lowercase(slash == std::wstring::npos ? path : path.substr(slash + 1));
}

bool IsProcessElevated() {
    static const bool elevated = [] {
        HANDLE token;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
            return false;
        }
        TOKEN_ELEVATION elevation{};
        DWORD size = sizeof(elevation);
        const bool result = GetTokenInformation(token, TokenElevation,
                                                &elevation, sizeof(elevation),
                                                &size) &&
                            elevation.TokenIsElevated;
        CloseHandle(token);
        return result;
    }();
    return elevated;
}

bool ShellExecuteThroughExplorer(const std::wstring& target,
                                 const std::wstring& parameters = {}) {
    ComPtr<IShellWindows> shellWindows;
    if (FAILED(CoCreateInstance(kClsidShellWindows, nullptr,
                                CLSCTX_LOCAL_SERVER, kIidIShellWindows,
                                shellWindows.PutVoid()))) {
        return false;
    }
    VARIANT empty;
    VariantInit(&empty);
    long hwnd = 0;
    ComPtr<IDispatch> dispatch;
    if (shellWindows->FindWindowSW(&empty, &empty, SWC_DESKTOP, &hwnd,
                                   SWFO_NEEDDISPATCH, dispatch.Put()) != S_OK ||
        !dispatch) {
        return false;
    }
    ComPtr<IServiceProvider> provider;
    ComPtr<IShellBrowser> browser;
    ComPtr<IShellView> view;
    ComPtr<IDispatch> background;
    ComPtr<IShellFolderViewDual> folderView;
    ComPtr<IDispatch> application;
    ComPtr<IShellDispatch2> shell;
    if (FAILED(dispatch->QueryInterface(kIidIServiceProvider,
                                        provider.PutVoid())) ||
        FAILED(provider->QueryService(kSidSTopLevelBrowser, kIidIShellBrowser,
                                      browser.PutVoid())) ||
        FAILED(browser->QueryActiveShellView(view.Put())) ||
        FAILED(view->GetItemObject(SVGIO_BACKGROUND, kIidIDispatch,
                                   background.PutVoid())) ||
        FAILED(background->QueryInterface(kIidIShellFolderViewDual,
                                          folderView.PutVoid())) ||
        FAILED(folderView->get_Application(application.Put())) ||
        FAILED(application->QueryInterface(kIidIShellDispatch2,
                                           shell.PutVoid()))) {
        return false;
    }
    BSTR file = SysAllocString(target.c_str());
    VARIANT none;
    VariantInit(&none);
    VARIANT arguments;
    VariantInit(&arguments);
    if (!parameters.empty()) {
        arguments.vt = VT_BSTR;
        arguments.bstrVal = SysAllocString(parameters.c_str());
    }
    VARIANT show;
    VariantInit(&show);
    show.vt = VT_I4;
    show.lVal = SW_SHOWNORMAL;
    const HRESULT hr = shell->ShellExecute(file, arguments, none, none, show);
    SysFreeString(file);
    VariantClear(&arguments);
    return SUCCEEDED(hr);
}

////////////////////////////////////////////////////////////////////////////////
// Choosing the browser

struct KnownBrowser {
    PCWSTR id;         // The value of the Browser setting.
    PCWSTR process;    // The program whose windows are the browser's.
    PCWSTR program;    // What gets started; differs when a launcher starts it.
    PCWSTR places[4];  // Where it installs when Windows has no record of it.
};

constexpr KnownBrowser kBrowsers[] = {
    {L"chrome", L"chrome.exe", L"chrome.exe",
     {L"%ProgramFiles%\\Google\\Chrome\\Application",
      L"%ProgramFiles(x86)%\\Google\\Chrome\\Application",
      L"%LOCALAPPDATA%\\Google\\Chrome\\Application",
      L"%ProgramW6432%\\Google\\Chrome\\Application"}},
    {L"edge", L"msedge.exe", L"msedge.exe",
     {L"%ProgramFiles(x86)%\\Microsoft\\Edge\\Application",
      L"%ProgramFiles%\\Microsoft\\Edge\\Application",
      L"%ProgramW6432%\\Microsoft\\Edge\\Application", nullptr}},
    {L"firefox", L"firefox.exe", L"firefox.exe",
     {L"%ProgramFiles%\\Mozilla Firefox", L"%ProgramFiles(x86)%\\Mozilla Firefox",
      L"%ProgramW6432%\\Mozilla Firefox", nullptr}},
    {L"brave", L"brave.exe", L"brave.exe",
     {L"%ProgramFiles%\\BraveSoftware\\Brave-Browser\\Application",
      L"%LOCALAPPDATA%\\BraveSoftware\\Brave-Browser\\Application",
      L"%ProgramFiles(x86)%\\BraveSoftware\\Brave-Browser\\Application",
      L"%ProgramW6432%\\BraveSoftware\\Brave-Browser\\Application"}},
    {L"zen", L"zen.exe", L"zen.exe",
     {L"%ProgramFiles%\\Zen Browser", L"%LOCALAPPDATA%\\Zen Browser",
      L"%LOCALAPPDATA%\\Programs\\Zen Browser", L"%ProgramW6432%\\Zen Browser"}},
    {L"opera", L"opera.exe", L"launcher.exe",
     {L"%LOCALAPPDATA%\\Programs\\Opera", L"%ProgramFiles%\\Opera",
      L"%ProgramW6432%\\Opera", nullptr}},
    {L"vivaldi", L"vivaldi.exe", L"vivaldi.exe",
     {L"%LOCALAPPDATA%\\Vivaldi\\Application", L"%ProgramFiles%\\Vivaldi\\Application",
      L"%ProgramW6432%\\Vivaldi\\Application", nullptr}},
    {L"librewolf", L"librewolf.exe", L"librewolf.exe",
     {L"%ProgramFiles%\\LibreWolf", L"%LOCALAPPDATA%\\LibreWolf",
      L"%ProgramW6432%\\LibreWolf", nullptr}},
    {L"waterfox", L"waterfox.exe", L"waterfox.exe",
     {L"%ProgramFiles%\\Waterfox", L"%LOCALAPPDATA%\\Waterfox",
      L"%ProgramW6432%\\Waterfox", nullptr}},
    {L"floorp", L"floorp.exe", L"floorp.exe",
     {L"%ProgramFiles%\\Ablaze Floorp", L"%LOCALAPPDATA%\\Ablaze Floorp",
      L"%ProgramW6432%\\Ablaze Floorp", nullptr}},
};

bool IsKnownBrowserName(const std::wstring& name) {
    for (const KnownBrowser& browser : kBrowsers) {
        if (name == browser.process) return true;
    }
    for (PCWSTR other : {L"browser.exe", L"chromium.exe", L"thorium.exe"}) {
        if (name == other) return true;
    }
    return false;
}

struct BrowserTarget {
    std::wstring file;       // What to start. Empty: the Windows default browser.
    std::wstring process;    // Name of the program whose windows are the browser's.
    bool anyKnown = false;   // Windows of well-known browsers count as well.
    // lv: which assistant gets the draft (see kAssistantGemini), and whether
    // it's that assistant's own Windows app rather than its web page.
    int assistant = 0;
    bool app = false;
};

bool BrowserOwnsProcess(const std::wstring& name, const BrowserTarget& browser) {
    if (!browser.process.empty() && name == browser.process) return true;
    return (browser.process.empty() || browser.anyKnown) && IsKnownBrowserName(name);
}

std::wstring ProgramOfCommand(const std::wstring& line) {
    const std::wstring command = Trim(line);
    if (command.empty()) return {};
    if (command[0] == L'"') {
        const size_t close = command.find(L'"', 1);
        return close == std::wstring::npos ? command.substr(1) : command.substr(1, close - 1);
    }
    const size_t exe = Lowercase(command).find(L".exe");
    return exe != std::wstring::npos ? command.substr(0, exe + 4)
                                     : command.substr(0, command.find(L' '));
}

bool IsFile(const std::wstring& path) {
    const DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring ExpandVariables(const std::wstring& text) {
    WCHAR expanded[MAX_PATH * 2];
    const DWORD size = ExpandEnvironmentStringsW(text.c_str(), expanded, ARRAYSIZE(expanded));
    return size > 0 && size <= ARRAYSIZE(expanded) ? std::wstring(expanded) : text;
}

bool ReadRegistryString(HKEY root, const std::wstring& subkey, PCWSTR name, REGSAM view,
                        std::wstring& value) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(root, subkey.c_str(), 0, KEY_READ | view, &key) != ERROR_SUCCESS) {
        return false;
    }
    WCHAR buffer[1024];
    DWORD size = sizeof(buffer);
    const LSTATUS status = RegGetValueW(key, nullptr, name, RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ,
                                        nullptr, buffer, &size);
    RegCloseKey(key);
    value = status == ERROR_SUCCESS ? buffer : L"";
    return !value.empty();
}

std::wstring FindBrowserProgram(const KnownBrowser& browser) {
    struct Hive {
        HKEY root;
        REGSAM view;
    };
    const Hive hives[] = {{HKEY_CURRENT_USER, 0},
                          {HKEY_LOCAL_MACHINE, KEY_WOW64_64KEY},
                          {HKEY_LOCAL_MACHINE, KEY_WOW64_32KEY}};
    for (PCWSTR exe : {browser.process, browser.program}) {
        for (const Hive& hive : hives) {
            std::wstring path;
            if (ReadRegistryString(
                    hive.root,
                    std::wstring(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\") + exe,
                    nullptr, hive.view, path)) {
                path = ProgramOfCommand(path);
                if (IsFile(path)) return path;
            }
        }
    }
    for (const Hive& hive : hives) {
        HKEY clients = nullptr;
        if (RegOpenKeyExW(hive.root, L"SOFTWARE\\Clients\\StartMenuInternet", 0,
                          KEY_READ | hive.view, &clients) != ERROR_SUCCESS) {
            continue;
        }
        WCHAR name[256];
        for (DWORD i = 0;; i++) {
            DWORD length = ARRAYSIZE(name);
            if (RegEnumKeyExW(clients, i, name, &length, nullptr, nullptr, nullptr, nullptr) !=
                ERROR_SUCCESS) {
                break;
            }
            std::wstring command;
            if (!ReadRegistryString(
                    hive.root,
                    std::wstring(L"SOFTWARE\\Clients\\StartMenuInternet\\") + name +
                        L"\\shell\\open\\command",
                    nullptr, hive.view, command)) {
                continue;
            }
            const std::wstring path = ProgramOfCommand(command);
            const std::wstring file = FileNameOf(path);
            if ((file == browser.process || file == browser.program) && IsFile(path)) {
                RegCloseKey(clients);
                return path;
            }
        }
        RegCloseKey(clients);
    }
    for (PCWSTR place : browser.places) {
        if (!place) continue;
        for (PCWSTR exe : {browser.program, browser.process}) {
            const std::wstring path = ExpandVariables(place) + L"\\" + exe;
            if (IsFile(path)) return path;
        }
    }
    return {};
}

std::wstring DefaultBrowserProcess() {
    std::wstring progId;
    std::wstring command;
    if (!ReadRegistryString(HKEY_CURRENT_USER,
                            L"Software\\Microsoft\\Windows\\Shell\\Associations\\UrlAssociations\\https\\UserChoice",
                            L"ProgId", 0, progId) ||
        !ReadRegistryString(HKEY_CLASSES_ROOT, progId + L"\\shell\\open\\command", nullptr, 0,
                            command)) {
        return {};
    }
    const std::wstring program = FileNameOf(ProgramOfCommand(command));
    return program == L"launcher.exe" ? std::wstring(L"opera.exe") : program;
}

BrowserTarget DefaultBrowser() {
    BrowserTarget browser;
    browser.process = DefaultBrowserProcess();
    browser.anyKnown = !browser.process.empty() && !IsKnownBrowserName(browser.process);
    return browser;
}

BrowserTarget ResolveBrowser(const std::wstring& choice, const std::wstring& customPath) {
    const std::wstring id = Lowercase(Trim(choice));
    if (id == L"custom") {
        std::wstring path = Trim(customPath);
        if (path.size() > 1 && path.front() == L'"' && path.back() == L'"') {
            path = Trim(path.substr(1, path.size() - 2));
        }
        path = ExpandVariables(path);
        if (IsFile(path)) {
            BrowserTarget browser;
            browser.file = path;
            browser.process = FileNameOf(path);
            browser.anyKnown = true;
            return browser;
        }
        return DefaultBrowser();
    }
    for (const KnownBrowser& known : kBrowsers) {
        if (id == known.id) {
            const std::wstring file = FindBrowserProgram(known);
            if (file.empty()) break;
            BrowserTarget browser;
            browser.file = file;
            browser.process = known.process;
            return browser;
        }
    }
    return DefaultBrowser();  // "default", or a browser that isn't installed.
}

BrowserTarget SelectedBrowser() {
    return ResolveBrowser(g_settings.browser, g_settings.browserPath);
}

bool OpenWithBrowser(const std::wstring& target, BrowserTarget& browser) {
    if (!browser.file.empty()) {
        const std::wstring parameters = L'"' + target + L'"';
        if ((IsProcessElevated() && ShellExecuteThroughExplorer(browser.file, parameters)) ||
            reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", browser.file.c_str(),
                                                    parameters.c_str(), nullptr,
                                                    SW_SHOWNORMAL)) > 32) {
            return true;
        }
        Wh_Log(L"Couldn't start %s", browser.file.c_str());
        browser = DefaultBrowser();
    }
    return (IsProcessElevated() && ShellExecuteThroughExplorer(target)) ||
           reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", target.c_str(), nullptr,
                                                   nullptr, SW_SHOWNORMAL)) > 32;
}

struct OpenJob {
    std::wstring target;
    BrowserTarget browser;
};

DWORD WINAPI OpenThreadProc(LPVOID param) {
    std::unique_ptr<OpenJob> job(static_cast<OpenJob*>(param));
    const HRESULT coInit =
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (!OpenWithBrowser(job->target, job->browser)) {
        Wh_Log(L"Couldn't open %s", job->target.c_str());
    }
    if (SUCCEEDED(coInit)) {
        CoUninitialize();
    }
    g_helperThreads--;
    return 0;
}

void OpenInBrowser(const std::wstring& target, const BrowserTarget& browser) {
    auto* param = new OpenJob{target, browser};
    g_helperThreads++;
    HANDLE thread = CreateThread(nullptr, 0, OpenThreadProc, param, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_helperThreads--;
        delete param;
    }
}

extern std::atomic<bool> g_stopping;

struct BrowserHandoffJob {
    uint32_t id = 0;
    HWND notify = nullptr;
    DWORD clipboardSequence = 0;
    std::wstring prompt;
    std::vector<std::shared_ptr<const Image>> images;  // Everything the user selected.
    std::vector<std::wstring> imagePaths;              // The PNG files made from them.
    std::vector<std::wstring> onClipboard;             // The files the clipboard should hold right now.
    BrowserTarget browser;  // Where Gemini opens, and whose windows get the draft.
    std::atomic<bool> canceled{false};
};

struct BrowserHandoffMessage {
    uint32_t id = 0;
    bool pasted = false;
    std::wstring status;
};

bool IsGeminiChatUrl(std::wstring value) {
    value = Lowercase(Trim(value));
    if (value.rfind(L"https://", 0) == 0) value.erase(0, 8);
    constexpr PCWSTR host = L"gemini.google.com/";
    if (value.rfind(host, 0) != 0) return false;
    size_t i = wcslen(host);
    if (value.compare(i, 2, L"u/") == 0) {
        i += 2;
        const size_t digits = i;
        while (i < value.size() && iswdigit(value[i])) i++;
        if (i == digits || i >= value.size() || value[i] != L'/') return false;
        i++;
    }
    if (value.compare(i, 3, L"app") != 0) return false;
    i += 3;
    return i == value.size() || value[i] == L'/' || value[i] == L'?' || value[i] == L'#';
}

// lv: the assistants the card can hand a draft to.
constexpr int kAssistantGemini = 0;
constexpr int kAssistantClaude = 1;

std::wstring StripScheme(std::wstring value) {
    value = Lowercase(Trim(value));
    if (value.rfind(L"https://", 0) == 0) value.erase(0, 8);
    return value;
}

// A new, empty Claude chat: claude.ai/new.
bool IsClaudeNewChatUrl(const std::wstring& url) {
    const std::wstring value = StripScheme(url);
    constexpr std::wstring_view page = L"claude.ai/new";
    if (value.compare(0, page.size(), page) != 0) return false;
    const size_t i = page.size();
    return i == value.size() || value[i] == L'/' || value[i] == L'?' || value[i] == L'#';
}

// Gemini's new chat page (no conversation open): .../app, nothing after.
bool IsGeminiNewChatUrl(const std::wstring& url) {
    if (!IsGeminiChatUrl(url)) return false;
    std::wstring value = StripScheme(url);
    const size_t cut = value.find_first_of(L"?#");
    if (cut != std::wstring::npos) value.resize(cut);
    while (!value.empty() && value.back() == L'/') value.pop_back();
    return value.size() >= 4 && value.compare(value.size() - 4, 4, L"/app") == 0;
}

// The page the draft may go to. A Windows app keeps its last conversation
// open, so only its new chat page counts (never an ongoing conversation).
bool IsDraftPageUrl(const BrowserTarget& target, const std::wstring& url) {
    if (target.assistant == kAssistantClaude) return IsClaudeNewChatUrl(url);
    return target.app ? IsGeminiNewChatUrl(url) : IsGeminiChatUrl(url);
}

bool PastesSeveralFiles(const std::wstring& process) {
    for (PCWSTR name : {L"claude.exe", L"gemini.exe", L"chrome.exe", L"msedge.exe", L"brave.exe", L"opera.exe", L"vivaldi.exe",
                        L"browser.exe", L"chromium.exe", L"thorium.exe"}) {
        if (process == name) return true;
    }
    return false;
}

bool IsTargetBrowserWindow(HWND hwnd, const BrowserTarget& browser) {
    return BrowserOwnsProcess(FileNameOf(ProcessPathOfWindow(hwnd)), browser);
}

std::wstring CachedElementString(IUIAutomationElement* element, PROPERTYID property) {
    VARIANT value;
    VariantInit(&value);
    std::wstring text;
    if (SUCCEEDED(element->GetCachedPropertyValue(property, &value)) && value.vt == VT_BSTR && value.bstrVal) {
        text.assign(value.bstrVal, SysStringLen(value.bstrVal));
    }
    VariantClear(&value);
    return text;
}

std::wstring CurrentElementString(IUIAutomationElement* element, PROPERTYID property) {
    VARIANT value;
    VariantInit(&value);
    std::wstring text;
    if (SUCCEEDED(element->GetCurrentPropertyValue(property, &value)) && value.vt == VT_BSTR && value.bstrVal) {
        text.assign(value.bstrVal, SysStringLen(value.bstrVal));
    }
    VariantClear(&value);
    return text;
}

ComPtr<IUIAutomationElement> ContainingDocument(IUIAutomationTreeWalker* walker,
                                               IUIAutomationElement* element) {
    ComPtr<IUIAutomationElement> current;
    element->AddRef();
    *current.Put() = element;
    for (int depth = 0; depth < 32 && current; depth++) {
        CONTROLTYPEID type = 0;
        if (SUCCEEDED(current->get_CurrentControlType(&type)) && type == UIA_DocumentControlTypeId) {
            return current;
        }
        ComPtr<IUIAutomationElement> parent;
        if (FAILED(walker->GetParentElement(current.Get(), parent.Put()))) break;
        current = std::move(parent);
    }
    return {};
}

ComPtr<IUIAutomationElement> FindGeminiComposer(IUIAutomation* automation,
                                               HWND browser, const BrowserTarget& target,
                                               bool& verifiedPage,
                                               bool* sawDocument = nullptr) {
    verifiedPage = false;
    if (sawDocument) *sawDocument = false;
    ComPtr<IUIAutomationElement> root;
    ComPtr<IUIAutomationTreeWalker> walker;
    ComPtr<IUIAutomationCondition> editCondition, documentCondition;
    ComPtr<IUIAutomationCacheRequest> cache;
    VARIANT type;
    VariantInit(&type);
    type.vt = VT_I4;
    if (FAILED(automation->ElementFromHandle(browser, root.Put())) || !root ||
        FAILED(automation->get_ControlViewWalker(walker.Put())) || !walker ||
        FAILED(automation->CreateCacheRequest(cache.Put()))) return {};
    type.lVal = UIA_EditControlTypeId;
    if (FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId, type, editCondition.Put()))) return {};
    type.lVal = UIA_DocumentControlTypeId;
    if (FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId, type, documentCondition.Put()))) return {};
    for (PROPERTYID property : {UIA_NamePropertyId, UIA_ClassNamePropertyId,
                                UIA_ValueValuePropertyId, UIA_IsOffscreenPropertyId,
                                UIA_IsEnabledPropertyId, UIA_IsKeyboardFocusablePropertyId}) {
        cache->AddProperty(property);
    }

    ComPtr<IUIAutomationElementArray> documents;
    if (SUCCEEDED(root->FindAllBuildCache(TreeScope_Descendants, documentCondition.Get(), cache.Get(), documents.Put())) &&
        documents) {
        int count = 0;
        documents->get_Length(&count);
        if (sawDocument) *sawDocument = count > 0;
        for (int i = 0; i < std::min(count, 64); i++) {
            ComPtr<IUIAutomationElement> document;
            BOOL offscreen = TRUE;
            if (SUCCEEDED(documents->GetElement(i, document.Put())) && document &&
                SUCCEEDED(document->get_CachedIsOffscreen(&offscreen)) && !offscreen &&
                IsDraftPageUrl(target, CachedElementString(document.Get(), UIA_ValueValuePropertyId))) {
                verifiedPage = true;
            }
        }
    }

    ComPtr<IUIAutomationElementArray> edits;
    if (FAILED(root->FindAllBuildCache(TreeScope_Descendants, editCondition.Get(), cache.Get(), edits.Put())) || !edits) {
        return {};
    }
    int count = 0;
    edits->get_Length(&count);
    struct Candidate {
        ComPtr<IUIAutomationElement> edit;
        int score;
    };
    std::vector<Candidate> candidates;
    bool addressBar = false;
    for (int i = 0; i < std::min(count, 128); i++) {
        ComPtr<IUIAutomationElement> edit;
        if (FAILED(edits->GetElement(i, edit.Put())) || !edit) continue;
        BOOL offscreen = TRUE, enabled = FALSE, focusable = FALSE;
        edit->get_CachedIsOffscreen(&offscreen);
        edit->get_CachedIsEnabled(&enabled);
        edit->get_CachedIsKeyboardFocusable(&focusable);
        if (offscreen || !enabled) continue;
        if (IsDraftPageUrl(target, CachedElementString(edit.Get(), UIA_ValueValuePropertyId)) &&
            !ContainingDocument(walker.Get(), edit.Get())) {
            addressBar = true;
            continue;
        }
        if (!focusable) continue;
        const std::wstring name = Lowercase(CachedElementString(edit.Get(), UIA_NamePropertyId));
        const std::wstring className = Lowercase(CachedElementString(edit.Get(), UIA_ClassNamePropertyId));
        if (name.find(L"search") != std::wstring::npos) continue;
        const bool claude = target.assistant == kAssistantClaude;
        const int score = name.find(claude ? L"claude" : L"gemini") != std::wstring::npos ? 30
                          : name.find(L"prompt") != std::wstring::npos ? 20
                          : className.find(claude ? L"prosemirror" : L"ql-editor") != std::wstring::npos
                              ? 20 : 0;
        if (score) candidates.push_back({std::move(edit), score});
    }
    if (addressBar) verifiedPage = true;

    ComPtr<IUIAutomationElement> best;
    int bestScore = -1;
    bool tied = false;
    for (Candidate& candidate : candidates) {
        const auto document = ContainingDocument(walker.Get(), candidate.edit.Get());
        if (!document) continue;  // Not in a web page.
        const std::wstring address = CurrentElementString(document.Get(), UIA_ValueValuePropertyId);
        if (address.empty() ? !addressBar : !IsDraftPageUrl(target, address)) continue;
        if (!address.empty()) verifiedPage = true;
        if (candidate.score > bestScore) {
            bestScore = candidate.score;
            best = std::move(candidate.edit);
            tied = false;
        } else if (candidate.score == bestScore) {
            tied = true;
        }
    }
    if (tied) return {};
    return best;
}

struct BrowserAttachmentSnapshot {
    bool readable = false;
    std::vector<std::wstring> items;
};

std::wstring ElementRuntimeKey(IUIAutomationElement* element) {
    SAFEARRAY* id = nullptr;
    if (FAILED(element->GetRuntimeId(&id)) || !id) return {};
    LONG first = 0, last = -1;
    LONG* values = nullptr;
    std::wstring key;
    if (SUCCEEDED(SafeArrayGetLBound(id, 1, &first)) &&
        SUCCEEDED(SafeArrayGetUBound(id, 1, &last)) && last >= first && last - first < 64 &&
        SUCCEEDED(SafeArrayAccessData(id, reinterpret_cast<void**>(&values)))) {
        for (LONG i = 0; i <= last - first; i++) key += std::to_wstring(values[i]) + L":";
        SafeArrayUnaccessData(id);
    }
    SafeArrayDestroy(id);
    return key;
}

BrowserAttachmentSnapshot ReadBrowserAttachments(IUIAutomation* automation, HWND browser,
                                                 const RECT& editor) {
    BrowserAttachmentSnapshot result;
    ComPtr<IUIAutomationElement> root;
    ComPtr<IUIAutomationCondition> condition;
    ComPtr<IUIAutomationCacheRequest> cache;
    ComPtr<IUIAutomationElementArray> elements;
    VARIANT type;
    VariantInit(&type);
    type.vt = VT_I4;
    type.lVal = UIA_ImageControlTypeId;
    int count = 0;
    if (FAILED(automation->ElementFromHandle(browser, root.Put())) || !root ||
        FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId, type, condition.Put())) ||
        FAILED(automation->CreateCacheRequest(cache.Put()))) return result;
    cache->AddProperty(UIA_IsOffscreenPropertyId);
    cache->AddProperty(UIA_BoundingRectanglePropertyId);
    if (FAILED(root->FindAllBuildCache(TreeScope_Descendants, condition.Get(), cache.Get(), elements.Put())) ||
        !elements || FAILED(elements->get_Length(&count))) return result;
    result.readable = true;
    const float scale = DpiScaleAt(RectCenter(editor));
    const RECT around{editor.left - static_cast<LONG>(140 * scale), editor.top - static_cast<LONG>(360 * scale),
                      editor.right + static_cast<LONG>(440 * scale), editor.bottom + static_cast<LONG>(60 * scale)};
    for (int i = 0; i < std::min(count, 256); i++) {
        ComPtr<IUIAutomationElement> element;
        BOOL offscreen = TRUE;
        RECT bounds{}, overlap;
        if (FAILED(elements->GetElement(i, element.Put())) || !element ||
            FAILED(element->get_CachedIsOffscreen(&offscreen)) || offscreen ||
            FAILED(element->get_CachedBoundingRectangle(&bounds)) ||
            !IntersectRect(&overlap, &bounds, &around)) continue;
        const auto key = ElementRuntimeKey(element.Get());
        if (!key.empty()) result.items.push_back(key);
    }
    return result;
}

size_t CountNewBrowserAttachments(const BrowserAttachmentSnapshot& before,
                                  const BrowserAttachmentSnapshot& after) {
    if (!before.readable || !after.readable) return 0;
    return static_cast<size_t>(std::count_if(after.items.begin(), after.items.end(), [&](const std::wstring& item) {
        return std::find(before.items.begin(), before.items.end(), item) == before.items.end();
    }));
}

std::vector<INPUT> BrowserImagePasteInputs() {
    std::vector<INPUT> inputs(4);
    for (INPUT& input : inputs) input.type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;
    inputs[1].ki.wVk = 'V';
    inputs[2].ki.wVk = 'V';
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    return inputs;
}

std::wstring BrowserDraftText(const std::wstring& prompt) {
    std::wstring text = prompt.substr(0, 4000);
    for (wchar_t& c : text) {
        if (c < L' ' || c == 0x7F) c = L' ';
    }
    return text;
}

std::vector<INPUT> BrowserDraftInputs(const std::wstring& prompt) {
    std::vector<INPUT> inputs;
    const std::wstring text = BrowserDraftText(prompt);
    inputs.reserve(text.size() * 2);
    for (wchar_t c : text) {
        INPUT down{};
        down.type = INPUT_KEYBOARD;
        down.ki.wScan = c;
        down.ki.dwFlags = KEYEVENTF_UNICODE;
        inputs.push_back(down);
        down.ki.dwFlags |= KEYEVENTF_KEYUP;
        inputs.push_back(down);
    }
    return inputs;
}

std::wstring CollapseSpacing(const std::wstring& text) {
    std::wstring out;
    bool pending = false;
    for (wchar_t c : text) {
        if (c == 0x200B) continue;
        if (iswspace(c) || c == 0xA0) {
            pending = !out.empty();
            continue;
        }
        if (pending) out += L' ';
        pending = false;
        out += c;
    }
    return out;
}

bool ContainsIgnoringSpacing(const std::wstring& text, const std::wstring& part) {
    const std::wstring needle = CollapseSpacing(part);
    return needle.empty() || CollapseSpacing(text).find(needle) != std::wstring::npos;
}

bool BrowserStillTarget(HWND expectedBrowser, const BrowserHandoffJob& job) {
    return !g_stopping && !job.canceled && expectedBrowser &&
           GetForegroundWindow() == expectedBrowser;
}

bool BrowserKeysAllowed(HWND expectedBrowser, const BrowserHandoffJob& job) {
    return BrowserStillTarget(expectedBrowser, job) &&
           !(GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
           !(GetAsyncKeyState(VK_SHIFT) & 0x8000) &&
           !(GetAsyncKeyState(VK_MENU) & 0x8000) &&
           !(GetAsyncKeyState(VK_LWIN) & 0x8000) &&
           !(GetAsyncKeyState(VK_RWIN) & 0x8000);
}

bool BrowserPasteStillValid(HWND expectedBrowser, DWORD clipboardSequence,
                            const BrowserHandoffJob& job) {
    return BrowserKeysAllowed(expectedBrowser, job) &&
           GetClipboardSequenceNumber() == clipboardSequence;
}

bool ClipboardHoldsFiles(HWND owner, const std::vector<std::wstring>& paths) {
    bool holds = false;
    if (paths.empty() || !OpenClipboardWithRetry(owner)) return false;
    if (HANDLE drop = GetClipboardData(CF_HDROP)) {
        const HDROP files = static_cast<HDROP>(drop);
        holds = DragQueryFileW(files, 0xFFFFFFFF, nullptr, 0) == paths.size();
        for (UINT i = 0; holds && i < paths.size(); i++) {
            WCHAR name[MAX_PATH * 2]{};
            holds = DragQueryFileW(files, i, name, ARRAYSIZE(name)) &&
                    _wcsicmp(name, paths[i].c_str()) == 0;
        }
    }
    CloseClipboard();
    return holds;
}

bool ClipboardStillOurs(BrowserHandoffJob& job) {
    const DWORD sequence = GetClipboardSequenceNumber();
    if (sequence == job.clipboardSequence) return true;
    if (!ClipboardHoldsFiles(job.notify, job.onClipboard)) return false;
    job.clipboardSequence = sequence;
    return true;
}

bool BrowserComposerStillCurrent(IUIAutomation* automation, IUIAutomationElement* composer,
                                 HWND browser, const BrowserHandoffJob& job, bool forPaste,
                                 bool requireFocus) {
    auto allowed = [&] {
        return forPaste ? BrowserPasteStillValid(browser, job.clipboardSequence, job)
                        : BrowserKeysAllowed(browser, job);
    };
    if (!allowed()) return false;
    bool verified = false;
    auto current = FindGeminiComposer(automation, browser, job.browser, verified);
    BOOL same = FALSE;
    if (!verified || !current ||
        FAILED(automation->CompareElements(composer, current.Get(), &same)) || !same) return false;
    if (requireFocus) {
        ComPtr<IUIAutomationElement> focused;
        same = FALSE;
        if (FAILED(automation->GetFocusedElement(focused.Put())) || !focused ||
            FAILED(automation->CompareElements(composer, focused.Get(), &same)) || !same) return false;
    }
    return allowed();
}

bool FocusBrowserComposer(IUIAutomation* automation, IUIAutomationElement* composer,
                          HWND browser, const BrowserHandoffJob& job, bool forPaste) {
    auto allowed = [&] {
        return forPaste ? BrowserPasteStillValid(browser, job.clipboardSequence, job)
                        : BrowserKeysAllowed(browser, job);
    };
    if (!BrowserComposerStillCurrent(automation, composer, browser, job, forPaste, false) ||
        FAILED(composer->SetFocus())) return false;
    for (int attempt = 0; attempt < 8; attempt++) {
        ComPtr<IUIAutomationElement> focused;
        BOOL same = FALSE;
        if (SUCCEEDED(automation->GetFocusedElement(focused.Put())) && focused &&
            SUCCEEDED(automation->CompareElements(composer, focused.Get(), &same)) && same) {
            return allowed();
        }
        if (!BrowserStillTarget(browser, job)) return false;
        Sleep(50);
    }
    return false;
}

bool ReadElementText(IUIAutomationElement* element, std::wstring& text) {
    ComPtr<IUIAutomationValuePattern> value;
    BSTR raw = nullptr;
    if (FAILED(element->GetCurrentPatternAs(UIA_ValuePatternId, kIidIUIAutomationValuePattern,
                                            value.PutVoid())) || !value ||
        FAILED(value->get_CurrentValue(&raw)) || !raw) return false;
    text.assign(raw, SysStringLen(raw));
    SysFreeString(raw);
    return true;
}

class SteadyCandidate {
  public:
    static constexpr double kSteadyMs = 800.0;

    bool Update(const std::wstring& key, double now) {
        if (key.empty() || key != key_) {
            key_ = key;
            since_ = now;
            return false;
        }
        return now - since_ >= kSteadyMs;
    }

  private:
    std::wstring key_;
    double since_ = 0;
};

struct BrowserWindowSearch {
    const BrowserTarget* browser;
    std::vector<HWND> windows;
    bool minimized = false;  // Minimized windows count too.
};

BOOL CALLBACK CollectBrowserWindow(HWND hwnd, LPARAM param) {
    auto* search = reinterpret_cast<BrowserWindowSearch*>(param);
    if (IsWindowVisible(hwnd) && (search->minimized || !IsIconic(hwnd)) &&
        IsTargetBrowserWindow(hwnd, *search->browser)) {
        search->windows.push_back(hwnd);
    }
    return TRUE;
}

void BringToFront(HWND window) {
    if (IsIconic(window)) ShowWindow(window, SW_RESTORE);
    BringWindowToTop(window);
    SetForegroundWindow(window);
}

std::vector<std::wstring> OpenGeminiComposerKeys(IUIAutomation* automation,
                                                 const BrowserTarget& browser) {
    BrowserWindowSearch search{&browser, {}};
    EnumWindows(CollectBrowserWindow, reinterpret_cast<LPARAM>(&search));
    const std::vector<HWND>& windows = search.windows;
    std::vector<std::wstring> keys;
    for (int attempt = 0; attempt < 6; attempt++) {
        keys.clear();
        bool waiting = false;
        for (HWND window : windows) {
            bool verified = false;
            if (auto composer = FindGeminiComposer(automation, window, browser, verified)) {
                const std::wstring key = ElementRuntimeKey(composer.Get());
                if (!key.empty()) keys.push_back(key);
            } else if (verified) {
                waiting = true;
            }
        }
        if (!waiting) break;
        Sleep(150);
    }
    return keys;
}

HWND FindNewGeminiWindow(IUIAutomation* automation, const BrowserTarget& browser,
                         const std::vector<std::wstring>& alreadyOpen) {
    BrowserWindowSearch search{&browser, {}, true};
    EnumWindows(CollectBrowserWindow, reinterpret_cast<LPARAM>(&search));
    HWND minimized = nullptr;
    for (HWND window : search.windows) {
        if (IsIconic(window)) {  // Its page can't be looked into: the title has to do.
            WCHAR title[256]{};
            GetWindowTextW(window, title, ARRAYSIZE(title));
            if (!minimized && Lowercase(title).find(L"gemini") != std::wstring::npos) minimized = window;
            continue;
        }
        bool verified = false;
        auto composer = FindGeminiComposer(automation, window, browser, verified);
        if (!composer) continue;
        const std::wstring key = ElementRuntimeKey(composer.Get());
        if (!key.empty() && std::find(alreadyOpen.begin(), alreadyOpen.end(), key) == alreadyOpen.end()) {
            return window;
        }
    }
    return minimized;
}

std::wstring BrowserDraftStatus(size_t total, size_t added, bool questionTyped, bool clipboardOurs) {
    if (total == 0) return Tr(questionTyped ? Str::QuestionInGemini : Str::ClickBoxText);
    const bool several = total > 1;
    if (added >= total) return Tr(several ? Str::DraftAddedMany : Str::DraftAddedOne);
    auto typed = [&](const std::wstring& status) {
        return questionTyped ? JoinSentences(Tr(Str::QuestionInGemini), status) : status;
    };
    if (added > 0) {
        return typed(TrFormat(Str::DraftPartial, std::to_wstring(added), std::to_wstring(total)));
    }
    if (!clipboardOurs) {
        return typed(Tr(several ? Str::ClipboardChangedMany : Str::ClipboardChangedOne));
    }
    if (questionTyped) {
        return typed(Tr(several ? Str::IfNotAttachedMany : Str::IfNotAttachedOne));
    }
    return Tr(several ? Str::ClickBoxMany : Str::ClickBoxOne);
}

struct BrowserDraftState {
    std::wstring composer;
    bool keysSent = false;
    bool everTyped = false;
    int attempts = 0;
    int pastes = 0;
    RECT editor{};
    BrowserAttachmentSnapshot baseline;
};

enum class DraftOutcome { Added, Partial, Retry };

std::vector<INPUT> BrowserSelectAllInputs() {
    std::vector<INPUT> inputs = BrowserImagePasteInputs();
    inputs[1].ki.wVk = 'A';
    inputs[2].ki.wVk = 'A';
    return inputs;
}

bool ReadSteadyText(IUIAutomationElement* element, std::wstring& text, HWND browser,
                    const BrowserHandoffJob& job) {
    bool readable = ReadElementText(element, text);
    for (int steady = 0, tries = 0; readable && steady < 2 && tries < 50 && BrowserStillTarget(browser, job); tries++) {
        Sleep(150);
        std::wstring again;
        readable = ReadElementText(element, again);
        steady = readable && again == text ? steady + 1 : 0;
        text = std::move(again);
    }
    return readable;
}

DraftOutcome FillBrowserDraft(IUIAutomation* automation, IUIAutomationElement* composer,
                              HWND browser, BrowserHandoffJob& job, BrowserDraftState& state,
                              double deadline, std::wstring& status) {
    state.attempts++;
    if (state.pastes == 0) composer->get_CurrentBoundingRectangle(&state.editor);
    const std::wstring question = BrowserDraftText(job.prompt);
    const size_t total = job.images.size();
    const bool oneByOne = job.imagePaths.size() > 1 &&
                          !PastesSeveralFiles(FileNameOf(ProcessPathOfWindow(browser)));
    const size_t pastes = total == 0 ? 0 : oneByOne ? job.imagePaths.size() : 1;
    // lv: one paste per picture, never again: a paste that can't be confirmed
    // (the apps don't show their attachments to UI Automation) was repeated,
    // so a right-click, which moved the focus away and back, pasted it twice.
    const int maxPastes = static_cast<int>(pastes);
    bool questionAdded = question.empty();
    bool clipboardOurs = true;
    size_t confirmed = 0;
    auto attached = [&] {
        return std::min(CountNewBrowserAttachments(state.baseline,
                                                   ReadBrowserAttachments(automation, browser, state.editor)),
                        pastes);
    };
    auto imagesAdded = [&] {
        return confirmed < pastes ? (oneByOne ? confirmed : 0)
               : oneByOne ? job.imagePaths.size()
               : job.imagePaths.empty() ? std::min<size_t>(1, total) : total;
    };
    auto fail = [&](bool retryable) {
        status = BrowserDraftStatus(total, imagesAdded(), questionAdded && !question.empty(), clipboardOurs);
        const bool again = retryable && clipboardOurs && state.attempts < 6 && NowMs() < deadline &&
                           BrowserStillTarget(browser, job);
        return again ? DraftOutcome::Retry : DraftOutcome::Partial;
    };
    auto focusComposer = [&](bool forPaste) {
        for (int attempt = 0; attempt < 20 && BrowserStillTarget(browser, job); attempt++) {
            if (!BrowserKeysAllowed(browser, job)) {
                Sleep(100);
                continue;
            }
            if (BrowserComposerStillCurrent(automation, composer, browser, job, forPaste, true)) return true;
            if (!FocusBrowserComposer(automation, composer, browser, job, forPaste)) return false;
        }
        return false;
    };

    bool overwrite = false;
    if (!questionAdded) {
        std::wstring shown;
        const bool readable = state.everTyped ? ReadSteadyText(composer, shown, browser, job)
                                              : ReadElementText(composer, shown);
        if (readable ? ContainsIgnoringSpacing(shown, question) : state.keysSent) {
            questionAdded = state.keysSent = true;
        } else if (readable && state.everTyped) {
            state.keysSent = false;
            overwrite = !CollapseSpacing(shown).empty();
        }
    }
    if (!questionAdded && !state.keysSent) {
        if (!focusComposer(false)) return fail(true);
        auto keys = BrowserDraftInputs(question);
        if (overwrite) {
            const std::vector<INPUT> selectAll = BrowserSelectAllInputs();
            keys.insert(keys.begin(), selectAll.begin(), selectAll.end());
        }
        state.everTyped = true;
        if (SendInput(static_cast<UINT>(keys.size()), keys.data(), sizeof(INPUT)) == keys.size()) {
            state.keysSent = true;
            const double typedAt = NowMs();
            const double typingMs = std::min(15000.0, 3000.0 + 5.0 * static_cast<double>(question.size()));
            while (!questionAdded && NowMs() - typedAt < typingMs && BrowserStillTarget(browser, job)) {
                Sleep(50);
                std::wstring shown;
                const bool readable = ReadElementText(composer, shown);
                if (!BrowserComposerStillCurrent(automation, composer, browser, job, false, true)) break;
                questionAdded = readable ? ContainsIgnoringSpacing(shown, question)
                                         : NowMs() - typedAt > 300;
            }
        }
    }

    while (true) {
        if (state.pastes > 0 && BrowserComposerStillCurrent(automation, composer, browser, job, false, false)) {
            confirmed = std::max(confirmed, attached());
        }
        if (confirmed >= pastes || state.pastes >= maxPastes || NowMs() >= deadline ||
            (state.pastes > 0 && !state.baseline.readable) || !BrowserStillTarget(browser, job)) {
            break;
        }
        if (!ClipboardStillOurs(job)) {
            clipboardOurs = false;
            break;
        }
        if (!focusComposer(true)) break;
        const size_t index = oneByOne ? confirmed : 0;
        if (oneByOne) {
            const std::vector<std::wstring> next{job.imagePaths[index]};
            if (!CopyImageFileToClipboard(job.notify, next, job.clipboardSequence)) {
                clipboardOurs = false;
                break;
            }
            job.clipboardSequence = GetClipboardSequenceNumber();
            job.onClipboard = next;
        }
        if (state.pastes == 0) {
            state.baseline = ReadBrowserAttachments(automation, browser, state.editor);
            for (int retry = 0; retry < 3 && !state.baseline.readable &&
                 BrowserPasteStillValid(browser, job.clipboardSequence, job); retry++) {
                Sleep(100);
                state.baseline = ReadBrowserAttachments(automation, browser, state.editor);
            }
        }
        auto keys = BrowserImagePasteInputs();
        if (!BrowserComposerStillCurrent(automation, composer, browser, job, true, true)) {
            clipboardOurs = GetClipboardSequenceNumber() == job.clipboardSequence;
            break;
        }
        if (SendInput(static_cast<UINT>(keys.size()), keys.data(), sizeof(INPUT)) != keys.size()) {
            INPUT release[2]{};
            for (INPUT& input : release) { input.type = INPUT_KEYBOARD; input.ki.dwFlags = KEYEVENTF_KEYUP; }
            release[0].ki.wVk = 'V';
            release[1].ki.wVk = VK_CONTROL;
            SendInput(2, release, sizeof(INPUT));
            break;
        }
        state.pastes++;
        const size_t wanted = oneByOne ? index + 1 : 1;
        const double sentAt = NowMs();
        const double giveUp = std::min(sentAt + 20000, deadline + 5000);
        double waitUntil = sentAt + (state.baseline.readable ? 5000 : 1500);
        while (confirmed < wanted && NowMs() < waitUntil && NowMs() < giveUp && BrowserStillTarget(browser, job)) {
            Sleep(150);
            if (!BrowserComposerStillCurrent(automation, composer, browser, job, false, true)) break;
            confirmed = std::max(confirmed, attached());
            if (!questionAdded && state.keysSent) {
                std::wstring shown;
                if (ReadElementText(composer, shown) && ContainsIgnoringSpacing(shown, question)) {
                    questionAdded = true;
                    waitUntil = std::max(waitUntil, NowMs() + 4000);
                } else {
                    waitUntil = std::max(waitUntil, NowMs() + 1500);
                }
            }
        }
    }
    if (confirmed < pastes) {
        return fail(state.pastes == 0 || (state.baseline.readable && state.pastes < maxPastes));
    }
    if (state.keysSent && !questionAdded &&
        BrowserComposerStillCurrent(automation, composer, browser, job, false, true)) {
        std::wstring shown;
        questionAdded = ReadElementText(composer, shown) &&
                        ContainsIgnoringSpacing(shown, question) &&
                        BrowserComposerStillCurrent(automation, composer, browser, job, false, true);
    }
    if (!questionAdded) return fail(true);
    if (imagesAdded() < total) return fail(false);
    const double settledAt = NowMs() + 700;
    while (NowMs() < settledAt && BrowserStillTarget(browser, job)) Sleep(50);
    std::wstring shown;
    if (!BrowserComposerStillCurrent(automation, composer, browser, job, false, false) ||
        (!question.empty() && ReadElementText(composer, shown) && !ContainsIgnoringSpacing(shown, question)) ||
        attached() < pastes) {
        return fail(true);
    }
    return DraftOutcome::Added;
}

ComPtr<IUIAutomation> CreateAutomation() {
    ComPtr<IUIAutomation> automation;
    if (FAILED(CoCreateInstance(kClsidCUIAutomation8, nullptr, CLSCTX_INPROC_SERVER,
                                kIidIUIAutomation, automation.PutVoid()))) {
        CoCreateInstance(kClsidCUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                         kIidIUIAutomation, automation.PutVoid());
    }
    if (automation) {
        ComPtr<IUIAutomation2> automation2;
        if (SUCCEEDED(automation->QueryInterface(kIidIUIAutomation2, automation2.PutVoid()))) {
            automation2->put_ConnectionTimeout(700);
            automation2->put_TransactionTimeout(700);
        }
    }
    return automation;
}

// lv: the texts written for Gemini, for the assistant actually used.
std::wstring AssistantText(std::wstring text, int assistant) {
    if (assistant != kAssistantClaude) return text;
    for (size_t at = text.find(L"Gemini"); at != std::wstring::npos;
         at = text.find(L"Gemini", at + 6)) {
        text.replace(at, 6, L"Claude");
    }
    return text;
}

// lv: the assistant's own Windows app, if it's installed.
std::wstring AssistantAppPath(int assistant) {
    WCHAR path[MAX_PATH];
    const PCWSTR place = assistant == kAssistantClaude
                             ? L"%LOCALAPPDATA%\\AnthropicClaude\\claude.exe"
                             : L"%LOCALAPPDATA%\\Google\\Gemini\\Gemini.exe";
    const DWORD length = ExpandEnvironmentStringsW(place, path, ARRAYSIZE(path));
    if (length == 0 || length > ARRAYSIZE(path)) return {};
    const DWORD attributes = GetFileAttributesW(path);
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY)
               ? std::wstring(path) : std::wstring();
}

// lv: where a draft for the assistant goes: its app when possible, else its
// web page in the Browser setting's browser.
BrowserTarget AssistantTarget(int assistant) {
    BrowserTarget target;
    const std::wstring app = AssistantAppPath(assistant);
    if (!app.empty()) {
        target.file = app;
        target.process = assistant == kAssistantClaude ? L"claude.exe" : L"gemini.exe";
    } else {
        target = SelectedBrowser();
    }
    target.assistant = assistant;
    target.app = !app.empty();
    return target;
}

bool ShellOpen(const std::wstring& target) {
    return (IsProcessElevated() && ShellExecuteThroughExplorer(target)) ||
           reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", target.c_str(), nullptr,
                                                   nullptr, SW_SHOWNORMAL)) > 32;
}

// lv: opens the assistant's new chat: the app (Claude through its own
// claude:// link to the new chat page), or the web page.
bool LaunchAssistant(BrowserTarget& target) {
    if (!target.app) {
        return OpenWithBrowser(target.assistant == kAssistantClaude
                                   ? L"https://claude.ai/new"
                                   : L"https://gemini.google.com/app",
                               target);
    }
    if (target.assistant == kAssistantClaude && ShellOpen(L"claude://claude.ai/new")) {
        return true;
    }
    return ShellOpen(target.file);
}

DWORD WINAPI BrowserHandoffThreadProc(LPVOID param) {
    std::unique_ptr<std::shared_ptr<BrowserHandoffJob>> holder(
        static_cast<std::shared_ptr<BrowserHandoffJob>*>(param));
    const std::shared_ptr<BrowserHandoffJob> job = *holder;
    auto result = std::make_unique<BrowserHandoffMessage>();
    result->id = job->id;
    const HRESULT coInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (!job->images.empty() && SUCCEEDED(coInit) && !job->canceled && !g_stopping) {
        for (const auto& image : job->images) {
            const std::wstring path = WriteGeminiImageFile(*image, job->notify);
            if (path.empty()) {  // All of them or none: a part of the pictures would mislead.
                job->imagePaths.clear();
                break;
            }
            job->imagePaths.push_back(path);
        }
        if (!job->canceled && !g_stopping && GetClipboardSequenceNumber() == job->clipboardSequence && !job->imagePaths.empty() &&
            CopyImageFileToClipboard(job->notify, job->imagePaths, job->clipboardSequence)) {
            job->clipboardSequence = GetClipboardSequenceNumber();
            job->onClipboard = job->imagePaths;
        }
    }
    ComPtr<IUIAutomation> automation;
    if (SUCCEEDED(coInit)) automation = CreateAutomation();
    // lv: an app shows its new chat page in a window that may already be
    // open, so only the page counts there (see IsDraftPageUrl).
    const std::vector<std::wstring> alreadyOpen =
        automation && !job->canceled && !job->browser.app
            ? OpenGeminiComposerKeys(automation.Get(), job->browser)
            : std::vector<std::wstring>();
    const bool launched = !job->canceled && !g_stopping && LaunchAssistant(job->browser);
    bool newChatAsked = false;
    HWND verifiedBrowser = nullptr;
    SteadyCandidate steady;
    BrowserDraftState draft;
    double blankSince = -1;  // When the window began to show no page.
    double lastRestart = 0;  // When the UI Automation client last started over.
    double leftAt = -1;
    bool everSawDocument = false;
    const double launchedAt = NowMs();
    double lastPush = launchedAt;
    int pushes = 0;
    const double deadline = launchedAt + 30000;
    auto pushForward = [&] {
        const double now = NowMs();
        if (verifiedBrowser || pushes >= 6 || now - launchedAt < 1200 || now - lastPush < 700) return;
        lastPush = now;
        pushes++;
        if (HWND window = FindNewGeminiWindow(automation.Get(), job->browser, alreadyOpen)) BringToFront(window);
    };
    while (launched && automation && !job->canceled && !g_stopping && NowMs() < deadline) {
        const HWND foreground = GetForegroundWindow();
        const bool inBrowser = IsWindowVisible(foreground) && IsTargetBrowserWindow(foreground, job->browser);
        if (verifiedBrowser && !inBrowser) {
            if (leftAt < 0) leftAt = NowMs();
            if (NowMs() - leftAt > 1500) break;
        } else {
            leftAt = -1;
        }
        if (!inBrowser) {
            steady.Update(L"", NowMs());
            pushForward();
            Sleep(100);
            continue;
        }
        bool verifiedPage = false;
        bool sawDocument = false;
        auto composer = FindGeminiComposer(automation.Get(), foreground, job->browser, verifiedPage,
                                           &sawDocument);
        if (!verifiedPage) pushForward();  // This window isn't the one with Gemini.
        if (sawDocument) {
            blankSince = -1;
            everSawDocument = true;
        } else {
            const double now = NowMs();
            if (blankSince < 0) {
                blankSince = now;
                lastRestart = now;
            }
            if (now - lastRestart > 1200) {
                if (ComPtr<IUIAutomation> fresh = CreateAutomation()) automation = std::move(fresh);
                lastRestart = now;
            }
        }
        if (verifiedPage) verifiedBrowser = foreground;
        // lv: Gemini's app reopens on its last conversation: its new chat
        // shortcut (Ctrl+Shift+O, as on the web) is asked once, never Enter.
        if (!verifiedPage && sawDocument && !newChatAsked && job->browser.app &&
            job->browser.assistant == kAssistantGemini && NowMs() - launchedAt > 600 &&
            BrowserKeysAllowed(foreground, *job)) {
            newChatAsked = true;
            INPUT keys[6]{};
            const WORD order[3] = {VK_CONTROL, VK_SHIFT, 'O'};
            for (int k = 0; k < 3; k++) {
                keys[k].type = keys[5 - k].type = INPUT_KEYBOARD;
                keys[k].ki.wVk = keys[5 - k].ki.wVk = order[k];
                keys[5 - k].ki.dwFlags = KEYEVENTF_KEYUP;
            }
            SendInput(6, keys, sizeof(INPUT));
        }
        std::wstring key = composer ? ElementRuntimeKey(composer.Get()) : std::wstring();
        if (std::find(alreadyOpen.begin(), alreadyOpen.end(), key) != alreadyOpen.end()) key.clear();
        if (!key.empty() && key != draft.composer) {
            draft.composer = key;
            draft.keysSent = false;
            draft.attempts = 0;
        }
        if (steady.Update(key, NowMs()) &&
            FocusBrowserComposer(automation.Get(), composer.Get(), foreground, *job, false)) {
            const DraftOutcome outcome = FillBrowserDraft(automation.Get(), composer.Get(), foreground,
                                                         *job, draft, deadline, result->status);
            if (outcome != DraftOutcome::Retry || draft.pastes > 0) {
                // lv: once something is pasted, it's done (see maxPastes).
                result->pasted = outcome == DraftOutcome::Added ||
                                 (draft.pastes > 0 && job->browser.app);
                break;
            }
            steady.Update(L"", NowMs());
        }
        Sleep(100);
    }
    if (!launched) {
        result->status = Tr(job->images.empty()      ? Str::BrowserFailedText
                            : job->images.size() > 1 ? Str::BrowserFailedMany
                                                     : Str::BrowserFailedOne);
    }
    if (!result->pasted && result->status.empty()) {
        result->status = everSawDocument
            ? BrowserDraftStatus(job->images.size(), 0, false, true)
            : std::wstring(Tr(Str::PageUnreadable));
    }
    automation.Reset();
    if (SUCCEEDED(coInit)) CoUninitialize();
    result->status = AssistantText(result->status, job->browser.assistant);
    if (!job->canceled && !g_stopping) PostOwned(job->notify, WM_APP_BROWSER, std::move(result));
    g_helperThreads--;
    return 0;
}

bool StartBrowserHandoff(const std::shared_ptr<BrowserHandoffJob>& job) {
    auto* holder = new std::shared_ptr<BrowserHandoffJob>(job);
    g_helperThreads++;
    HANDLE thread = CreateThread(nullptr, 0, BrowserHandoffThreadProc, holder, 0, nullptr);
    if (!thread) {
        delete holder;
        g_helperThreads--;
        return false;
    }
    CloseHandle(thread);
    return true;
}

std::wstring UiLanguage() {
    WCHAR locale[LOCALE_NAME_MAX_LENGTH] = L"en";
    GetUserDefaultLocaleName(locale, LOCALE_NAME_MAX_LENGTH);
    std::wstring language = locale;
    const size_t dash = language.find(L'-');
    if (dash != std::wstring::npos) {
        language.resize(dash);
    }
    return language.empty() ? L"en" : language;
}

std::wstring GoogleLanguage() {
    const LanguageInfo* language = CurrentLanguage();
    if (!g_languageChosen || !language) {
        return UiLanguage();
    }
    return _wcsicmp(language->code, L"nb") == 0 ? L"no" : language->code;
}

constexpr double kLensPageLifetimeMs = 10.0 * 60 * 1000;
extern HWND g_messageWindow;
struct TemporaryLensPage { std::wstring path; double expires; };
std::mutex g_lensPagesMutex;
std::vector<TemporaryLensPage> g_lensPages;

void TrackLensPage(const std::wstring& path, double expires) {
    std::lock_guard<std::mutex> lock(g_lensPagesMutex);
    const auto found = std::find_if(g_lensPages.begin(), g_lensPages.end(),
        [&](const TemporaryLensPage& page) { return page.path == path; });
    if (found == g_lensPages.end()) {
        g_lensPages.push_back({path, expires});
    } else {
        found->expires = expires;
    }
}

double CleanupLensPages(double now) {
    double next = 1e9;
    std::lock_guard<std::mutex> lock(g_lensPagesMutex);
    for (auto it = g_lensPages.begin(); it != g_lensPages.end();) {
        if (now >= it->expires) {
            if (DeleteFileW(it->path.c_str()) || GetLastError() == ERROR_FILE_NOT_FOUND ||
                GetLastError() == ERROR_PATH_NOT_FOUND) {
                it = g_lensPages.erase(it);
                continue;
            }
            it->expires = now + 60000;  // A browser may still have the page open.
        }
        next = std::min(next, it->expires - now);
        ++it;
    }
    return next;
}

void DeleteOldLensPages(bool all) {
    if (g_storageDir.empty()) {
        return;
    }
    WIN32_FIND_DATAW data{};
    HANDLE find = FindFirstFileW((g_storageDir + L"\\lens-*.html").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    FILETIME current{};
    GetSystemTimeAsFileTime(&current);
    const ULONGLONG nowTicks = (ULONGLONG(current.dwHighDateTime) << 32) | current.dwLowDateTime;
    const double now = NowMs();
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        const std::wstring path = g_storageDir + L"\\" + data.cFileName;
        const ULONGLONG written = (ULONGLONG(data.ftLastWriteTime.dwHighDateTime) << 32) |
                                  data.ftLastWriteTime.dwLowDateTime;
        const double age = nowTicks >= written ? (nowTicks - written) / 10000.0 : 0.0;
        if (all || age >= kLensPageLifetimeMs) {
            if (!DeleteFileW(path.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND &&
                GetLastError() != ERROR_PATH_NOT_FOUND) {
                TrackLensPage(path, now + 60000);
            }
        } else {
            TrackLensPage(path, now + kLensPageLifetimeMs - age);
        }
    } while (FindNextFileW(find, &data));
    FindClose(find);
}

struct LensJob {
    std::shared_ptr<const Image> image;
    std::wstring language;
    std::wstring query;
    BrowserTarget browser;
    HWND notify = nullptr;
};

std::string HtmlEscape(const std::wstring& text) {
    std::string out;
    for (const char c : ToUtf8(text)) {
        switch (c) {
            case '&':
                out += "&amp;";
                break;
            case '<':
                out += "&lt;";
                break;
            case '>':
                out += "&gt;";
                break;
            case '"':
                out += "&quot;";
                break;
            default:
                out += c;
        }
    }
    return out;
}

std::string ScriptString(const std::wstring& text) {
    std::string quoted;
    AppendJsonString(quoted, ToUtf8(text));
    std::string out;
    for (const char c : quoted) {
        if (c == '<') {
            out += "\\u003c";
        } else {
            out += c;
        }
    }
    return out;
}

std::string BuildLensPage(const std::vector<uint8_t>& png,
                          const std::wstring& language,
                          const std::wstring& query) {
    std::string page = "<!DOCTYPE html>\n<html lang=\"" + HtmlEscape(language) + "\"";
    if (UiIsRtl()) {
        page += " dir=\"rtl\"";
    }
    page +=
        "><head><meta charset=\"utf-8\">"
        "<meta name=\"referrer\" content=\"no-referrer\">"
        "<title>Google Lens</title><style>"
        "html,body{height:100%;margin:0;background:#1f1f1f;color:#e3e3e3;"
        "font:15px 'Segoe UI',system-ui,sans-serif}"
        "body{display:flex;flex-direction:column;align-items:center;"
        "justify-content:center;gap:14px}"
        "img{max-width:360px;max-height:220px;border-radius:14px}"
        "button{font:inherit;padding:9px 20px;border:0;border-radius:20px;"
        "background:#a8c7fa;color:#062e6f;cursor:pointer}"
        "</style></head><body><img id=\"p\" alt=\"\">"
        "<div id=\"s\">";
    page += HtmlEscape(Tr(Str::LensSearching));
    page += "</div><button id=\"b\" hidden>";
    page += HtmlEscape(Tr(Str::SearchWithLens));
    page +=
        "</button>"
        "<form id=\"f\" method=\"POST\" enctype=\"multipart/form-data\" "
        "action=\"https://lens.google.com/v3/upload?hl=";
    page += ToUtf8(language);
    page += "&amp;st=";
    page += std::to_string(GetTickCount64());
    page +=
        "\"><input type=\"file\" name=\"encoded_image\" id=\"i\" hidden>"
        "</form><script>\nconst data=\"";
    page += Base64Encode(png.data(), png.size());
    page +=
        "\";\n"
        "document.getElementById('p').src='data:image/png;base64,'+data;\n"
        "const button=document.getElementById('b');\n"
        "const query=";
    page += ScriptString(query);
    page +=
        ";\n"
        "if(query)document.getElementById('f').action+='&q='+encodeURIComponent(query);\n"
        "function go(){try{\n"
        "const bytes=Uint8Array.from(atob(data),c=>c.charCodeAt(0));\n"
        "const transfer=new DataTransfer();\n"
        "transfer.items.add(new File([bytes],'selection.png',{type:'image/png'}));\n"
        "document.getElementById('i').files=transfer.files;\n"
        "try{sessionStorage.setItem('sent','1');}catch(e){}\n"
        "document.getElementById('f').submit();\n"
        "}catch(e){document.getElementById('s').textContent=";
    page += ScriptString(Tr(Str::LensUploadFailed));
    page +=
        ";button.hidden=false;}}\n"
        "button.onclick=go;\n"
        "let sent=false;try{sent=sessionStorage.getItem('sent')==='1';}catch(e){}\n"
        "if(sent){document.getElementById('s').textContent='';button.hidden=false;}"
        "else{setTimeout(()=>{button.hidden=false;},5000);go();}\n"
        "</script></body></html>\n";
    return page;
}

DWORD WINAPI LensThreadProc(LPVOID param) {
    std::unique_ptr<LensJob> job(static_cast<LensJob*>(param));
    const HRESULT coInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    std::vector<uint8_t> png;
    const bool encoded = EncodePng(DownscaleImage(*job->image, 1000), png);
    if (SUCCEEDED(coInit)) {
        CoUninitialize();
    }
    if (encoded && !g_storageDir.empty() && !g_stopping) {
        const std::string page = BuildLensPage(png, job->language, job->query);
        static std::atomic<unsigned> sequence{0};
        const std::wstring path = g_storageDir + L"\\lens-" +
            std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64()) +
            L"-" + std::to_wstring(++sequence) + L".html";
        HANDLE file = page.size() <= MAXDWORD ?
            CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                        CREATE_NEW, FILE_ATTRIBUTE_TEMPORARY, nullptr) : INVALID_HANDLE_VALUE;
        if (file != INVALID_HANDLE_VALUE) {
            DWORD written = 0;
            const BOOL ok = WriteFile(file, page.data(),
                                      static_cast<DWORD>(page.size()), &written,
                                      nullptr);
            CloseHandle(file);
            if (ok && written == page.size()) {
                TrackLensPage(path, NowMs() + kLensPageLifetimeMs);
                if (!g_stopping && job->notify) PostMessageW(job->notify, WM_APP_TEMP_FILE, 0, 0);
                if (!g_stopping) OpenInBrowser(path, job->browser);
            } else if (!DeleteFileW(path.c_str())) {
                TrackLensPage(path, NowMs() + 60000);
                if (!g_stopping && job->notify) PostMessageW(job->notify, WM_APP_TEMP_FILE, 0, 0);
            }
        }
    }
    g_helperThreads--;
    return 0;
}

void SearchWithLens(std::shared_ptr<const Image> image,
                    const std::wstring& query,
                    const BrowserTarget& browser) {
    auto* job = new LensJob{std::move(image), GoogleLanguage(), query, browser, g_messageWindow};
    g_helperThreads++;
    HANDLE thread = CreateThread(nullptr, 0, LensThreadProc, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
    } else {
        g_helperThreads--;
        delete job;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Text recognition with the OCR engine built into Windows 10 and later

namespace abi {

struct IAsyncInfo : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(UINT32* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Status(int* status) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT* error) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
};

struct IOcrLine : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Words(IInspectable** words) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Text(HSTRING* text) = 0;
};

struct IOcrLineList : IInspectable {  // IVectorView<OcrLine>
    virtual HRESULT STDMETHODCALLTYPE GetAt(UINT32 index, IOcrLine** line) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Size(UINT32* size) = 0;
};

struct IOcrResult : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Lines(IOcrLineList** lines) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_TextAngle(IInspectable** angle) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Text(HSTRING* text) = 0;
};

struct IOcrOperation : IInspectable {  // IAsyncOperation<OcrResult>
    virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown* handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown** handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(IOcrResult** result) = 0;
};

struct IOcrEngine : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE RecognizeAsync(IInspectable* bitmap,
                                                     IOcrOperation** operation) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_RecognizerLanguage(
        IInspectable** language) = 0;
};

struct IOcrEngineStatics : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_MaxImageDimension(UINT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AvailableRecognizerLanguages(
        IInspectable** languages) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsLanguageSupported(IInspectable* language,
                                                          boolean* supported) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryCreateFromLanguage(IInspectable* language,
                                                            IOcrEngine** engine) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryCreateFromUserProfileLanguages(
        IOcrEngine** engine) = 0;
};

struct ISoftwareBitmapStatics : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Copy(IInspectable* source,
                                           IInspectable** copy) = 0;
    virtual HRESULT STDMETHODCALLTYPE Convert(IInspectable* source,
                                              int format,
                                              IInspectable** converted) = 0;
    virtual HRESULT STDMETHODCALLTYPE ConvertWithAlpha(IInspectable* source,
                                                       int format,
                                                       int alpha,
                                                       IInspectable** converted) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCopyFromBuffer(IInspectable* buffer,
                                                           int format,
                                                           INT32 width,
                                                           INT32 height,
                                                           IInspectable** bitmap) = 0;
};

struct ICryptographicBufferStatics : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Compare(IInspectable* a,
                                              IInspectable* b,
                                              boolean* equal) = 0;
    virtual HRESULT STDMETHODCALLTYPE GenerateRandom(UINT32 length,
                                                     IInspectable** buffer) = 0;
    virtual HRESULT STDMETHODCALLTYPE GenerateRandomNumber(UINT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateFromByteArray(UINT32 size,
                                                          BYTE* bytes,
                                                          IInspectable** buffer) = 0;
};

constexpr int kBitmapPixelFormatBgra8 = 87;
constexpr int kAsyncStarted = 0;
constexpr int kAsyncCompleted = 1;

}  // namespace abi

class WinRt {
  public:
    static const WinRt& Get() {
        static const WinRt instance;
        return instance;
    }

    bool Available() const {
        return getActivationFactory_ && createString_ && deleteString_ &&
               rawBuffer_;
    }

    template <typename T>
    bool Factory(PCWSTR className, const GUID& iid, ComPtr<T>& out) const {
        HSTRING name = nullptr;
        if (!Available() ||
            FAILED(createString_(className,
                                 static_cast<UINT32>(wcslen(className)), &name))) {
            return false;
        }
        const HRESULT hr = getActivationFactory_(name, iid, out.PutVoid());
        deleteString_(name);
        return SUCCEEDED(hr) && out;
    }

    std::wstring Take(HSTRING text) const {
        if (!text) {
            return {};
        }
        UINT32 length = 0;
        PCWSTR raw = rawBuffer_(text, &length);
        std::wstring result(raw ? raw : L"", raw ? length : 0);
        deleteString_(text);
        return result;
    }

  private:
    using RoGetActivationFactory_t = HRESULT(WINAPI*)(HSTRING, REFIID, void**);
    using WindowsCreateString_t = HRESULT(WINAPI*)(PCWSTR, UINT32, HSTRING*);
    using WindowsDeleteString_t = HRESULT(WINAPI*)(HSTRING);
    using WindowsGetStringRawBuffer_t = PCWSTR(WINAPI*)(HSTRING, UINT32*);

    WinRt() {
        if (!IsWindows10Build(10240)) {
            return;
        }
        getActivationFactory_ = GetProc<RoGetActivationFactory_t>(
            L"combase.dll", "RoGetActivationFactory");
        createString_ = GetProc<WindowsCreateString_t>(L"combase.dll",
                                                       "WindowsCreateString");
        deleteString_ = GetProc<WindowsDeleteString_t>(L"combase.dll",
                                                       "WindowsDeleteString");
        rawBuffer_ = GetProc<WindowsGetStringRawBuffer_t>(
            L"combase.dll", "WindowsGetStringRawBuffer");
    }

    RoGetActivationFactory_t getActivationFactory_ = nullptr;
    WindowsCreateString_t createString_ = nullptr;
    WindowsDeleteString_t deleteString_ = nullptr;
    WindowsGetStringRawBuffer_t rawBuffer_ = nullptr;
};

Image UpscaleImage2x(const Image& src) {
    Image dst;
    dst.width = src.width * 2;
    dst.height = src.height * 2;
    dst.pixels.resize(static_cast<size_t>(dst.width) * dst.height);
    auto channel = [](uint32_t p, int shift) {
        return static_cast<float>((p >> shift) & 0xFF);
    };
    for (int y = 0; y < dst.height; y++) {
        const float sy = std::max(0.0f, (y + 0.5f) * 0.5f - 0.5f);
        const int y0 = std::min(static_cast<int>(sy), src.height - 1);
        const int y1 = std::min(y0 + 1, src.height - 1);
        const float fy = sy - y0;
        const uint32_t* row0 = &src.pixels[static_cast<size_t>(y0) * src.width];
        const uint32_t* row1 = &src.pixels[static_cast<size_t>(y1) * src.width];
        for (int x = 0; x < dst.width; x++) {
            const float sx = std::max(0.0f, (x + 0.5f) * 0.5f - 0.5f);
            const int x0 = std::min(static_cast<int>(sx), src.width - 1);
            const int x1 = std::min(x0 + 1, src.width - 1);
            const float fx = sx - x0;
            uint32_t out = 0xFF000000;
            for (int shift = 0; shift < 24; shift += 8) {
                const float top = channel(row0[x0], shift) +
                                  (channel(row0[x1], shift) - channel(row0[x0], shift)) * fx;
                const float bottom = channel(row1[x0], shift) +
                                     (channel(row1[x1], shift) - channel(row1[x0], shift)) * fx;
                out |= static_cast<uint32_t>(top + (bottom - top) * fy + 0.5f) << shift;
            }
            dst.pixels[static_cast<size_t>(y) * dst.width + x] = out;
        }
    }
    return dst;
}

std::atomic<bool> g_stopping{false};

std::wstring RecognizeText(const Image& source) {
    const WinRt& winrt = WinRt::Get();
    ComPtr<abi::IOcrEngineStatics> ocrStatics;
    ComPtr<abi::ISoftwareBitmapStatics> bitmapStatics;
    ComPtr<abi::ICryptographicBufferStatics> bufferStatics;
    if (source.Empty() ||
        !winrt.Factory(L"Windows.Media.Ocr.OcrEngine", kIidIOcrEngineStatics,
                       ocrStatics) ||
        !winrt.Factory(L"Windows.Graphics.Imaging.SoftwareBitmap",
                       kIidISoftwareBitmapStatics, bitmapStatics) ||
        !winrt.Factory(L"Windows.Security.Cryptography.CryptographicBuffer",
                       kIidICryptographicBufferStatics, bufferStatics)) {
        return {};
    }
    ComPtr<abi::IOcrEngine> engine;
    if (FAILED(ocrStatics->TryCreateFromUserProfileLanguages(engine.Put())) ||
        !engine) {
        Wh_Log(L"No OCR language is installed");
        return {};
    }

    UINT32 maxDimension = 0;
    if (FAILED(ocrStatics->get_MaxImageDimension(&maxDimension)) ||
        !maxDimension) {
        maxDimension = 2600;
    }
    const int maxSide = static_cast<int>(maxDimension);
    const Image* image = &source;
    Image scaled;
    const int longest = std::max(source.width, source.height);
    if (longest * 2 <= maxSide &&
        static_cast<int64_t>(source.width) * source.height <= 1500 * 1000) {
        scaled = UpscaleImage2x(source);
        image = &scaled;
    } else if (longest > maxSide) {
        scaled = DownscaleImage(source, maxSide);
        image = &scaled;
    }
    if (image->width < 40 || image->height < 40) {
        Image padded;
        padded.width = std::max(image->width, 40);
        padded.height = std::max(image->height, 40);
        padded.pixels.assign(static_cast<size_t>(padded.width) * padded.height,
                             image->pixels[0]);
        for (int y = 0; y < image->height; y++) {
            std::copy_n(&image->pixels[static_cast<size_t>(y) * image->width],
                        image->width,
                        &padded.pixels[static_cast<size_t>(y) * padded.width]);
        }
        scaled = std::move(padded);
        image = &scaled;
    }

    ComPtr<IInspectable> buffer;
    ComPtr<IInspectable> bitmap;
    ComPtr<abi::IOcrOperation> operation;
    ComPtr<abi::IAsyncInfo> info;
    if (FAILED(bufferStatics->CreateFromByteArray(
            static_cast<UINT32>(image->pixels.size() * 4),
            reinterpret_cast<BYTE*>(const_cast<uint32_t*>(image->pixels.data())),
            buffer.Put())) ||
        FAILED(bitmapStatics->CreateCopyFromBuffer(
            buffer.Get(), abi::kBitmapPixelFormatBgra8, image->width,
            image->height, bitmap.Put())) ||
        FAILED(engine->RecognizeAsync(bitmap.Get(), operation.Put())) ||
        FAILED(operation->QueryInterface(kIidIAsyncInfo, info.PutVoid()))) {
        return {};
    }
    int status = abi::kAsyncStarted;
    const double deadline = NowMs() + 15000;
    while (SUCCEEDED(info->get_Status(&status)) &&
           status == abi::kAsyncStarted) {
        if (g_stopping || NowMs() > deadline) {
            info->Cancel();
            return {};
        }
        Sleep(10);
    }
    ComPtr<abi::IOcrResult> result;
    ComPtr<abi::IOcrLineList> lines;
    UINT32 count = 0;
    if (status != abi::kAsyncCompleted ||
        FAILED(operation->GetResults(result.Put())) || !result ||
        FAILED(result->get_Lines(lines.Put())) || !lines ||
        FAILED(lines->get_Size(&count))) {
        return {};
    }
    std::wstring text;
    for (UINT32 i = 0; i < count; i++) {
        ComPtr<abi::IOcrLine> line;
        HSTRING lineText = nullptr;
        if (SUCCEEDED(lines->GetAt(i, line.Put())) && line &&
            SUCCEEDED(line->get_Text(&lineText))) {
            const std::wstring value = winrt.Take(lineText);
            if (!value.empty()) {
                if (!text.empty()) {
                    text += L'\n';
                }
                text += value;
            }
        }
    }
    return text;
}

bool OcrAvailable() {
    return WinRt::Get().Available();
}

struct OcrJob {
    HWND notify;
    uint32_t attachmentId;
    std::shared_ptr<const Image> image;
};

struct OcrResultMessage {
    uint32_t attachmentId;
    std::wstring text;
};

DWORD WINAPI OcrThreadProc(LPVOID param) {
    std::unique_ptr<OcrJob> job(static_cast<OcrJob*>(param));
    const HRESULT coInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    const double start = NowMs();
    auto message = std::make_unique<OcrResultMessage>();
    message->attachmentId = job->attachmentId;
    message->text = RecognizeText(*job->image);
    Wh_Log(L"OCR: %d characters in %d ms",
           static_cast<int>(message->text.size()),
           static_cast<int>(NowMs() - start));
    if (SUCCEEDED(coInit)) {
        CoUninitialize();
    }
    if (!g_stopping) {
        PostOwned(job->notify, WM_APP_OCR, std::move(message));
    }
    g_helperThreads--;
    return 0;
}

bool StartOcr(HWND notify,
              uint32_t attachmentId,
              std::shared_ptr<const Image> image) {
    if (!OcrAvailable() || !image || image->Empty()) {
        return false;
    }
    auto* job = new OcrJob{notify, attachmentId, std::move(image)};
    g_helperThreads++;
    HANDLE thread = CreateThread(nullptr, 0, OcrThreadProc, job, 0, nullptr);
    if (thread) {
        CloseHandle(thread);
        return true;
    }
    g_helperThreads--;
    delete job;
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// AI API client

#ifndef WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
#define WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY 4
#endif
#ifndef WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3
#define WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3 0x00002000
#endif
#ifndef WINHTTP_OPTION_ENABLE_HTTP_PROTOCOL
#define WINHTTP_OPTION_ENABLE_HTTP_PROTOCOL 133
#endif
#ifndef WINHTTP_PROTOCOL_FLAG_HTTP2
#define WINHTTP_PROTOCOL_FLAG_HTTP2 0x1
#endif

enum class AiEvent { Chunk, Done, Error, Suggestions, Note };

struct AiMessage {
    uint32_t requestId = 0;
    AiEvent event = AiEvent::Done;
    bool partial = false;  // More suggestions are on the way.
    std::wstring text;
    std::vector<std::wstring> suggestions;
};

struct ChatTurn {
    bool fromUser;
    std::string text;  // UTF-8.
};

struct AiJob {
    uint32_t id = 0;
    bool suggestions = false;
    Provider provider = Provider::Gemini;
    std::wstring apiKey;
    std::wstring model;
    std::vector<std::wstring> fallbackModels;  // Tried when `model` isn't available.
    std::vector<std::shared_ptr<const Image>> images;
    std::string context;  // Text of the selection, UTF-8.
    std::string language;
    std::vector<ChatTurn> history;  // Ends with the new question.
    HWND notify = nullptr;
    std::atomic<bool> canceled{false};
    std::atomic<HINTERNET> request{nullptr};

    void Cancel() {
        canceled = true;
        if (HINTERNET handle = request.exchange(nullptr)) {
            WinHttpCloseHandle(handle);  // Aborts a blocking read.
        }
    }
};

PCWSTR TierModel(Provider provider, int tier) {
    static const PCWSTR kModels[3][3] = {
        {L"gemini-flash-lite-latest", L"gemini-3.6-flash", L"gemini-pro-latest"},
        {L"gpt-6-luna", L"gpt-6.1-terra", L"gpt-6.1-sol"},
        {L"claude-haiku-5-5", L"claude-sonnet-5-5", L"claude-opus-5-5"},
    };
    const int row = provider == Provider::OpenAi      ? 1
                    : provider == Provider::Anthropic ? 2
                                                      : 0;
    return kModels[row][std::clamp(tier, 0, 2)];
}

PCWSTR DefaultModel(Provider provider) {
    return TierModel(provider, 0);
}

int SelectedTier(const Settings& settings) {
    return settings.model == L"smart" ? 2 : settings.model == L"balanced" ? 1 : 0;
}

bool UsesModelId(const Settings& settings, Provider provider) {
    return provider == Provider::Gemini && settings.model.rfind(L"gemini", 0) == 0;
}

std::wstring SelectedModel(const Settings& settings, Provider provider) {
    return UsesModelId(settings, provider)
               ? settings.model
               : std::wstring(TierModel(provider, SelectedTier(settings)));
}

std::vector<std::wstring> FallbackModels(const Settings& settings, Provider provider) {
    std::vector<std::wstring> models;
    for (int tier = UsesModelId(settings, provider) ? 0 : SelectedTier(settings) - 1;
         tier >= 0; tier--) {
        models.push_back(TierModel(provider, tier));
    }
    return models;
}

std::wstring SanitizeModel(std::wstring model) {
    if (model.rfind(L"models/", 0) == 0) {
        model.erase(0, 7);
    }
    std::wstring result;
    for (wchar_t c : model) {
        if (iswalnum(c) || c == L'-' || c == L'.' || c == L'_') {
            result += c;
        }
    }
    return result;
}

struct ModelQuirks {
    std::wstring model;
    bool suggestions;
    int step;
};

std::mutex g_quirksMutex;
std::vector<ModelQuirks> g_quirks;

struct UnavailableModel {
    std::wstring model;
    double until;
};

std::vector<UnavailableModel> g_unavailable;

int LastStep(Provider provider) {
    return provider == Provider::OpenAi ? 2 : 3;
}

int FirstStep(Provider provider, const std::wstring& model, bool suggestions) {
    switch (provider) {
        case Provider::OpenAi:
            return suggestions &&
                           (model == L"gpt-6-luna" || model == L"gpt-6.1-terra")
                       ? 0
                       : 1;
        case Provider::Anthropic:
            if (!suggestions) {
                return 2;
            }
            return model == L"claude-haiku-5-5"    ? 0
                   : model == L"claude-sonnet-5-5" ? 1
                                                   : 2;
        case Provider::Gemini:
            break;
    }
    // Gemini 3.8 Flash and Pro reject "minimal". Latest aliases can also
    // move to a model with different thinking support, so prefer "low".
    const bool supportsMinimal =
        model == L"gemini-flash-lite-latest" ||
        model == L"gemini-3.5-flash-lite" ||
        model == L"gemini-3.1-flash-lite" ||
        model == L"gemini-3.6-flash" ||
        model == L"gemini-3-flash-preview";
    return suggestions && supportsMinimal ? 0 : 1;
}

int GetStep(Provider provider, const std::wstring& model, bool suggestions) {
    std::lock_guard<std::mutex> lock(g_quirksMutex);
    for (const ModelQuirks& quirks : g_quirks) {
        if (quirks.model == model && quirks.suggestions == suggestions) {
            return quirks.step;
        }
    }
    return FirstStep(provider, model, suggestions);
}

void SetStep(const std::wstring& model, bool suggestions, int step) {
    std::lock_guard<std::mutex> lock(g_quirksMutex);
    for (ModelQuirks& quirks : g_quirks) {
        if (quirks.model == model && quirks.suggestions == suggestions) {
            quirks.step = step;
            return;
        }
    }
    g_quirks.push_back({model, suggestions, step});
}

bool IsModelUnavailable(const std::wstring& model) {
    std::lock_guard<std::mutex> lock(g_quirksMutex);
    const double now = NowMs();
    for (const UnavailableModel& entry : g_unavailable) {
        if (entry.model == model && entry.until > now) {
            return true;
        }
    }
    return false;
}

void SetModelUnavailable(const std::wstring& model, double milliseconds) {
    if (milliseconds <= 0) {
        return;
    }
    std::lock_guard<std::mutex> lock(g_quirksMutex);
    for (UnavailableModel& entry : g_unavailable) {
        if (entry.model == model) {
            entry.until = NowMs() + milliseconds;
            return;
        }
    }
    g_unavailable.push_back({model, NowMs() + milliseconds});
}

void ClearUnavailableModels() {
    std::lock_guard<std::mutex> lock(g_quirksMutex);
    g_unavailable.clear();
}

std::string SystemInstruction(const AiJob& job) {
    std::string text;
    if (job.suggestions) {
        text =
            "You suggest what someone might want to ask or do with a part of "
            "their screen they just selected.";
    } else if (job.images.empty()) {
        text =
            "You are Magic Pointer, the " + ToUtf8(ProviderName(job.provider)) +
            " assistant built into the "
            "user's Windows PC. The user opened Magic Pointer and typed a "
            "question without selecting anything on their screen, so there is "
            "no image. Answer directly and concisely, in the language they "
            "write in. Prefer short paragraphs and bullet points, use bold "
            "sparingly. Use Markdown, fenced code blocks with a language label, "
            "and tables when helpful. When asked to translate, reply with only "
            "the translation, written in the language they name, keeping its "
            "line breaks.";
    } else {
        text =
            "You are Magic Pointer, the " + ToUtf8(ProviderName(job.provider)) +
            " assistant built into the "
            "user's Windows PC. The user pointed at part of their screen and "
            "selected it; the attached image is exactly what they selected. "
            "Answer their request about it directly and concisely, in the "
            "language they write in. Prefer short paragraphs and bullet "
            "points and use Markdown, fenced code blocks with a language label, "
            "and tables when helpful. If the request is "
            "vague, briefly say what the selection shows and the most useful "
            "thing you can tell them about it. When asked to translate, "
            "translate all the text in the selection into the language they "
            "name and reply with only that translation, written in that "
            "language whatever language the request is in, keeping its line "
            "breaks.";
    }
    if (!job.suggestions) {
        text += " Use $...$ for inline math and $$...$$ for display equations. "
                "Write chemistry as \\ce{...} inside math delimiters.";
    }
    if (!job.context.empty()) {
        text += "\n\nText in the selection, from the app and from text "
                "recognition (it may contain recognition errors):\n\"\"\"\n";
        text += job.context;
        text += "\n\"\"\"";
    }
    return text;
}

constexpr char kSuggestionPrompt[] =
    "Suggest exactly three short, specific things I might want to ask or do "
    "with this selection next. Rules: each at most 45 characters; written "
    "from my point of view (use I or me); cover different intents such as "
    "understanding it, transforming it, getting ideas from it or acting on "
    "it; nothing generic like \"Tell me more\" or \"Explain this\"; no "
    "emojis; nothing that needs other software. Reply with only a JSON array "
    "of three strings.";

std::string SuggestionPrompt(const AiJob& job) {
    std::string prompt = kSuggestionPrompt;
    if (!job.language.empty()) {
        prompt += " Write them in " + job.language + ".";
    }
    return prompt;
}

std::string BuildGeminiBody(const AiJob& job,
                            const std::vector<std::string>& images,
                            int step) {
    std::string body = "{\"systemInstruction\":{\"parts\":[{\"text\":";
    AppendJsonString(body, SystemInstruction(job));
    body += "}]},\"contents\":[";

    auto appendImages = [&] {
        for (const std::string& image : images) {
            body += "{\"inlineData\":{\"mimeType\":\"image/jpeg\",\"data\":\"";
            body += image;
            body += "\"}},";
        }
    };

    if (job.suggestions) {
        body += "{\"role\":\"user\",\"parts\":[";
        appendImages();
        body += "{\"text\":";
        AppendJsonString(body, SuggestionPrompt(job));
        body += "}]}";
    } else {
        for (size_t i = 0; i < job.history.size(); i++) {
            const ChatTurn& turn = job.history[i];
            if (i > 0) {
                body += ',';
            }
            body += turn.fromUser ? "{\"role\":\"user\",\"parts\":["
                                  : "{\"role\":\"model\",\"parts\":[";
            if (i == 0) {
                appendImages();
            }
            body += "{\"text\":";
            AppendJsonString(body,
                             turn.text.empty() ? std::string(" ") : turn.text);
            body += "}]}";
        }
    }
    body += "],\"generationConfig\":{";
    switch (step) {
        case 0:
            body += "\"thinkingConfig\":{\"thinkingLevel\":\"minimal\"},";
            break;
        case 1:
            body += "\"thinkingConfig\":{\"thinkingLevel\":\"low\"},";
            break;
        case 2:
            // Positive budgets also work with models that cannot turn off
            // thinking; never retry a Gemini 3 request with a zero budget.
            body += "\"thinkingConfig\":{\"thinkingBudget\":1024},";
            break;
        default:
            break;
    }
    if (job.suggestions) {
        body += "\"responseMimeType\":\"application/json\",";
        // This limit includes thought tokens as well as the three chips.
        body += "\"maxOutputTokens\":2048,";
    }
    if (body.back() == ',') {
        body.pop_back();
    }
    body += "}}";
    return body;
}

std::string BuildOpenAiBody(const AiJob& job,
                            const std::wstring& model,
                            const std::vector<std::string>& images,
                            int step) {
    std::string body = "{\"model\":";
    AppendJsonString(body, ToUtf8(model));
    body += ",\"stream\":true,\"store\":false,\"instructions\":";
    AppendJsonString(body, SystemInstruction(job));
    body += ",\"input\":[";

    auto appendImages = [&] {
        for (const std::string& image : images) {
            body += "{\"type\":\"input_image\",\"image_url\":\"data:image/jpeg;base64,";
            body += image;
            body += "\"},";
        }
    };

    if (job.suggestions) {
        body += "{\"role\":\"user\",\"content\":[";
        appendImages();
        body += "{\"type\":\"input_text\",\"text\":";
        AppendJsonString(body, SuggestionPrompt(job));
        body += "}]}";
    } else {
        for (size_t i = 0; i < job.history.size(); i++) {
            const ChatTurn& turn = job.history[i];
            if (i > 0) {
                body += ',';
            }
            const std::string text = turn.text.empty() ? std::string(".") : turn.text;
            if (turn.fromUser) {
                body += "{\"role\":\"user\",\"content\":[";
                if (i == 0) {
                    appendImages();
                }
                body += "{\"type\":\"input_text\",\"text\":";
                AppendJsonString(body, text);
                body += "}]}";
            } else {
                body += "{\"role\":\"assistant\",\"content\":";
                AppendJsonString(body, text);
                body += '}';
            }
        }
    }
    body += ']';
    switch (step) {
        case 0:
            body += ",\"reasoning\":{\"effort\":\"none\"}";
            break;
        case 1:
            body += ",\"reasoning\":{\"effort\":\"low\"}";
            break;
        default:
            break;
    }
    if (job.suggestions) {
        body += ",\"max_output_tokens\":2048";
    }
    body += '}';
    return body;
}

std::string BuildAnthropicBody(const AiJob& job,
                               const std::wstring& model,
                               const std::vector<std::string>& images,
                               int step) {
    std::string body = "{\"model\":";
    AppendJsonString(body, ToUtf8(model));
    body += job.suggestions ? ",\"max_tokens\":2048" : ",\"max_tokens\":8192";
    body += ",\"stream\":true,\"system\":";
    AppendJsonString(body, SystemInstruction(job));
    body += ",\"messages\":[";

    auto appendImages = [&] {
        for (const std::string& image : images) {
            body += "{\"type\":\"image\",\"source\":{\"type\":\"base64\","
                    "\"media_type\":\"image/jpeg\",\"data\":\"";
            body += image;
            body += "\"}},";
        }
    };

    if (job.suggestions) {
        body += "{\"role\":\"user\",\"content\":[";
        appendImages();
        body += "{\"type\":\"text\",\"text\":";
        AppendJsonString(body, SuggestionPrompt(job));
        body += "}]}";
    } else {
        for (size_t i = 0; i < job.history.size(); i++) {
            const ChatTurn& turn = job.history[i];
            if (i > 0) {
                body += ',';
            }
            const std::string text = turn.text.empty() ? std::string(".") : turn.text;
            if (turn.fromUser) {
                body += "{\"role\":\"user\",\"content\":[";
                if (i == 0) {
                    appendImages();
                }
                body += "{\"type\":\"text\",\"text\":";
                AppendJsonString(body, text);
                body += "}]}";
            } else {
                body += "{\"role\":\"assistant\",\"content\":";
                AppendJsonString(body, text);
                body += '}';
            }
        }
    }
    body += ']';
    switch (step) {
        case 0:
            body += ",\"thinking\":{\"type\":\"disabled\"},"
                    "\"output_config\":{\"effort\":\"low\"}";
            break;
        case 1:
            body += ",\"thinking\":{\"type\":\"between_tools\"},"
                    "\"output_config\":{\"effort\":\"low\"}";
            break;
        case 2:
            body += ",\"output_config\":{\"effort\":\"low\"}";
            break;
        default:
            break;
    }
    body += '}';
    return body;
}

std::string BuildRequestBody(const AiJob& job,
                             const std::wstring& model,
                             const std::vector<std::string>& images,
                             int step) {
    switch (job.provider) {
        case Provider::OpenAi:
            return BuildOpenAiBody(job, model, images, step);
        case Provider::Anthropic:
            return BuildAnthropicBody(job, model, images, step);
        case Provider::Gemini:
            break;
    }
    return BuildGeminiBody(job, images, step);
}

void ExtractResponseText(const Json& root,
                         std::string& text,
                         std::string& finishReason) {
    if (const Json* candidates = root.Get("candidates")) {
        if (const Json* candidate = candidates->At(0)) {
            if (const Json* content = candidate->Get("content")) {
                if (const Json* parts = content->Get("parts")) {
                    for (const Json& part : parts->items) {
                        const Json* thought = part.Get("thought");
                        if (thought && thought->boolean) {
                            continue;
                        }
                        if (const Json* partText = part.Get("text")) {
                            text += partText->string;
                        }
                    }
                }
            }
            if (const Json* reason = candidate->Get("finishReason")) {
                finishReason = reason->string;
            }
        }
    }
    if (const Json* feedback = root.Get("promptFeedback")) {
        if (const Json* reason = feedback->Get("blockReason")) {
            finishReason = reason->string;
        }
    }
}

std::string ApiErrorMessage(const std::string& body) {
    Json root;
    if (ParseJson(body, root)) {
        if (const Json* error = root.Get("error")) {
            if (const Json* message = error->Get("message")) {
                return message->string;
            }
        }
        if (const Json* first = root.At(0)) {  // Streamed errors are arrays.
            if (const Json* error = first->Get("error")) {
                if (const Json* message = error->Get("message")) {
                    return message->string;
                }
            }
        }
    }
    return {};
}

std::string ApiErrorCode(const std::string& body) {
    Json root;
    if (ParseJson(body, root)) {
        if (const Json* error = root.Get("error")) {
            for (const char* key : {"code", "type"}) {
                if (const Json* value = error->Get(key)) {
                    if (value->IsString() && !value->string.empty()) {
                        return value->string;
                    }
                }
            }
        }
    }
    return {};
}

bool IsBillingError(const std::string& apiMessage, const std::string& apiCode) {
    return ContainsNoCase(apiCode, "quota") || ContainsNoCase(apiCode, "credit") ||
           ContainsNoCase(apiCode, "billing") || ContainsNoCase(apiCode, "spend_limit") ||
           ContainsNoCase(apiMessage, "credit balance") ||
           ContainsNoCase(apiMessage, "current quota");
}

bool IsInvalidKey(Provider provider, DWORD status, const std::string& apiMessage) {
    return provider == Provider::Gemini
               ? status == 400 && ContainsNoCase(apiMessage, "API key")
               : status == 401;
}

struct ModelTrouble {
    bool tryOther = false;
    double blockMs = 0;
};

ModelTrouble DiagnoseModel(Provider provider,
                           DWORD status,
                           bool timedOut,
                           const std::string& apiMessage,
                           const std::string& apiCode) {
    constexpr double kMinute = 60000.0;
    if (status == 0) {
        return timedOut ? ModelTrouble{true, 2 * kMinute} : ModelTrouble{};
    }
    if (IsInvalidKey(provider, status, apiMessage) || status == 401 || status == 402) {
        return {};
    }
    if (provider != Provider::Gemini && (status == 400 || status == 429) &&
        IsBillingError(apiMessage, apiCode)) {
        return {};
    }
    if (status == 404) {
        return {true, 5 * kMinute};
    }
    if (status == 403) {
        return ContainsNoCase(apiMessage, "model") || ContainsNoCase(apiCode, "model")
                   ? ModelTrouble{true, 5 * kMinute}
                   : ModelTrouble{};
    }
    if (status == 429) {
        return {true, provider == Provider::Gemini && ContainsNoCase(apiMessage, "limit: 0")
                          ? 5 * kMinute
                          : kMinute};
    }
    if (status == 400) {
        return {true, 0};
    }
    return status >= 500 ? ModelTrouble{true, 2 * kMinute} : ModelTrouble{};
}

std::wstring FriendlyError(Provider provider,
                           DWORD status,
                           const std::string& apiMessage,
                           const std::string& apiCode,
                           const std::wstring& model) {
    const std::wstring name = ProviderName(provider);
    if (IsInvalidKey(provider, status, apiMessage)) {
        return TrFormat(Str::ErrKeyInvalid, name);
    }
    if (status == 403) {
        return TrFormat(Str::ErrKeyForbidden, name);
    }
    if (status == 404) {
        return TrFormat(Str::ErrModelMissing, model);
    }
    if (provider != Provider::Gemini &&
        (status == 402 ||
         ((status == 400 || status == 429) && IsBillingError(apiMessage, apiCode)))) {
        return TrFormat(Str::ErrNoCredit, name);
    }
    if (status == 429) {
        if (provider == Provider::Gemini && ContainsNoCase(apiMessage, "limit: 0")) {
            return TrFormat(Str::ErrNoFreeQuota, model);
        }
        return TrFormat(Str::ErrRateLimit, name);
    }
    if (status >= 500) {
        return TrFormat(Str::ErrServer, name, std::to_wstring(status));
    }
    if (!apiMessage.empty()) {
        return FromUtf8(apiMessage);
    }
    return TrFormat(Str::ErrGeneric, name, std::to_wstring(status));
}

bool NeedsOtherTuning(Provider provider, DWORD status, const std::string& apiMessage) {
    if (status != 400) {
        return false;
    }
    switch (provider) {
        case Provider::OpenAi:
            return ContainsNoCase(apiMessage, "reasoning") ||
                   ContainsNoCase(apiMessage, "effort");
        case Provider::Anthropic:
            return ContainsNoCase(apiMessage, "thinking") ||
                   ContainsNoCase(apiMessage, "effort") ||
                   ContainsNoCase(apiMessage, "output_config");
        case Provider::Gemini:
            break;
    }
    return ContainsNoCase(apiMessage, "thinking") ||
           ContainsNoCase(apiMessage, "budget");
}

const Json* JsonPath(const Json& root, std::initializer_list<const char*> keys) {
    const Json* value = &root;
    for (const char* key : keys) {
        value = value ? value->Get(key) : nullptr;
    }
    return value;
}

std::string JsonText(const Json* value) {
    return value && value->IsString() ? value->string : std::string();
}

void ReadOpenAiEvent(const Json& root,
                     std::string& text,
                     std::string& finishReason,
                     std::string& streamError) {
    const std::string type = JsonText(root.Get("type"));
    if (type == "response.output_text.delta" || type == "response.refusal.delta") {
        text += JsonText(root.Get("delta"));
    } else if (type == "response.completed") {
        finishReason = "STOP";
    } else if (type == "response.incomplete") {
        const std::string reason =
            JsonText(JsonPath(root, {"response", "incomplete_details", "reason"}));
        finishReason = reason == "max_output_tokens" ? "MAX_TOKENS"
                       : reason.empty()              ? "INCOMPLETE"
                                                     : reason;
    } else if (type == "response.failed") {
        streamError = JsonText(JsonPath(root, {"response", "error", "message"}));
        if (streamError.empty()) {
            streamError = JsonText(JsonPath(root, {"response", "error", "code"}));
        }
        if (streamError.empty()) {
            streamError = ToUtf8(TrFormat(Str::ErrStreaming, ProviderName(Provider::OpenAi)));
        }
    } else if (type == "error") {
        streamError = JsonText(root.Get("message"));
        if (streamError.empty()) {
            streamError = ToUtf8(TrFormat(Str::ErrStreaming, ProviderName(Provider::OpenAi)));
        }
    }
}

void ReadAnthropicEvent(const Json& root,
                        std::string& text,
                        std::string& finishReason,
                        std::string& streamError) {
    const std::string type = JsonText(root.Get("type"));
    if (type == "content_block_delta") {
        const Json* delta = root.Get("delta");
        if (delta && JsonText(delta->Get("type")) == "text_delta") {
            text += JsonText(delta->Get("text"));
        }
    } else if (type == "message_delta") {
        const std::string reason = JsonText(JsonPath(root, {"delta", "stop_reason"}));
        if (!reason.empty()) {
            finishReason = reason == "end_turn" || reason == "stop_sequence" ? "STOP"
                           : reason == "max_tokens"                         ? "MAX_TOKENS"
                                                                            : reason;
        }
    } else if (type == "error") {
        streamError = JsonText(JsonPath(root, {"error", "message"}));
        if (streamError.empty()) {
            streamError = ToUtf8(TrFormat(Str::ErrStreaming, ProviderName(Provider::Anthropic)));
        }
    }
}

void ReadStreamEvent(Provider provider,
                     const Json& root,
                     std::string& text,
                     std::string& finishReason,
                     std::string& streamError) {
    switch (provider) {
        case Provider::OpenAi:
            ReadOpenAiEvent(root, text, finishReason, streamError);
            return;
        case Provider::Anthropic:
            ReadAnthropicEvent(root, text, finishReason, streamError);
            return;
        case Provider::Gemini:
            break;
    }
    if (const Json* error = root.Get("error")) {
        if (const Json* message = error->Get("message")) {
            streamError = message->string;
        }
        if (streamError.empty()) {
            streamError = ToUtf8(TrFormat(Str::ErrStreaming, ProviderName(provider)));
        }
        return;
    }
    ExtractResponseText(root, text, finishReason);
}

class SseParser {
  public:
    template <typename OnEvent>
    void Feed(const char* data, size_t size, OnEvent onEvent) {
        buffer_.append(data, size);
        for (;;) {
            size_t separator = std::string::npos;
            size_t separatorLength = 0;
            const size_t lf = buffer_.find("\n\n");
            const size_t crlf = buffer_.find("\r\n\r\n");
            if (lf != std::string::npos &&
                (crlf == std::string::npos || lf < crlf)) {
                separator = lf;
                separatorLength = 2;
            } else if (crlf != std::string::npos) {
                separator = crlf;
                separatorLength = 4;
            }
            if (separator == std::string::npos) {
                break;
            }
            Emit(buffer_.substr(0, separator), onEvent);
            buffer_.erase(0, separator + separatorLength);
        }
    }

    template <typename OnEvent>
    void Finish(OnEvent onEvent) {
        if (!buffer_.empty()) {
            Emit(buffer_, onEvent);
            buffer_.clear();
        }
    }

  private:
    template <typename OnEvent>
    static void Emit(const std::string& event, OnEvent onEvent) {
        std::string data;
        size_t start = 0;
        while (start < event.size()) {
            size_t end = event.find('\n', start);
            if (end == std::string::npos) {
                end = event.size();
            }
            std::string line = event.substr(start, end - start);
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.rfind("data:", 0) == 0) {
                if (!data.empty()) {
                    data += '\n';
                }
                data += line.substr(line.size() > 5 && line[5] == ' ' ? 6 : 5);
            }
            start = end + 1;
        }
        if (!data.empty()) {
            onEvent(data);
        }
    }

    std::string buffer_;
};

std::mutex g_sessionMutex;
HINTERNET g_session;

HINTERNET ApiSession() {
    std::lock_guard<std::mutex> lock(g_sessionMutex);
    if (g_session) {
        return g_session;
    }
    HINTERNET session = WinHttpOpen(
        L"MagicPointer/1.1 (Windhawk)",
        IsWindows81OrLater() ? WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
                             : WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) {
        session = WinHttpOpen(L"MagicPointer/1.1 (Windhawk)",
                              WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    }
    if (!session) {
        return nullptr;
    }
    DWORD protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2 |
                      WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3;
    if (!WinHttpSetOption(session, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols,
                          sizeof(protocols))) {
        protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
        WinHttpSetOption(session, WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols,
                         sizeof(protocols));
    }
    DWORD http2 = WINHTTP_PROTOCOL_FLAG_HTTP2;
    WinHttpSetOption(session, WINHTTP_OPTION_ENABLE_HTTP_PROTOCOL, &http2,
                     sizeof(http2));
    WinHttpSetTimeouts(session, 15000, 15000, 30000, 90000);
    g_session = session;
    return session;
}

void CloseApiSession() {
    std::lock_guard<std::mutex> lock(g_sessionMutex);
    if (g_session) {
        WinHttpCloseHandle(g_session);
        g_session = nullptr;
    }
}

struct HttpResult {
    DWORD status = 0;
    DWORD error = 0;
    bool awaitedResponse = false;
    std::string body;  // Only kept for error responses.
};

struct ApiEndpoint {
    PCWSTR host;
    std::wstring path;
    std::wstring headers;
};

ApiEndpoint EndpointFor(const AiJob& job, const std::wstring& model) {
    switch (job.provider) {
        case Provider::OpenAi:
            return {L"api.openai.com", L"/v1/responses",
                    L"Content-Type: application/json\r\n"
                    L"Authorization: Bearer " +
                        job.apiKey + L"\r\n"};
        case Provider::Anthropic:
            return {L"api.anthropic.com", L"/v1/messages",
                    L"Content-Type: application/json\r\n"
                    L"anthropic-version: 2023-06-01\r\n"
                    L"x-api-key: " +
                        job.apiKey + L"\r\n"};
        case Provider::Gemini:
            break;
    }
    return {L"generativelanguage.googleapis.com",
            L"/v1beta/models/" + model + L":streamGenerateContent?alt=sse",
            L"Content-Type: application/json\r\n"
            L"x-goog-api-key: " +
                job.apiKey + L"\r\n"};
}

template <typename OnData>
HttpResult SendToApi(const ApiEndpoint& endpoint,
                     const std::string& body,
                     std::atomic<bool>* canceled,
                     std::atomic<HINTERNET>* requestSlot,
                     DWORD firstByteTimeout,
                     DWORD receiveTimeout,
                     OnData onData) {
    HttpResult result;
    HINTERNET session = ApiSession();
    if (!session) {
        result.error = GetLastError();
        return result;
    }
    HINTERNET connection = WinHttpConnect(
        session, endpoint.host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    HINTERNET request =
        connection
            ? WinHttpOpenRequest(connection, L"POST", endpoint.path.c_str(), nullptr,
                                 WINHTTP_NO_REFERER,
                                 WINHTTP_DEFAULT_ACCEPT_TYPES,
                                 WINHTTP_FLAG_SECURE)
            : nullptr;
    if (!request) {
        result.error = GetLastError();
        if (connection) {
            WinHttpCloseHandle(connection);
        }
        return result;
    }
    WinHttpSetTimeouts(request, 15000, 15000, 30000,
                       static_cast<int>(firstByteTimeout));

    if (requestSlot) {
        requestSlot->store(request);
        if (*canceled) {
            if (HINTERNET handle = requestSlot->exchange(nullptr)) {
                WinHttpCloseHandle(handle);
            }
        }
    }

    result.awaitedResponse =
        !(canceled && *canceled) &&
        WinHttpSendRequest(request, endpoint.headers.c_str(), static_cast<DWORD>(-1),
                           const_cast<char*>(body.data()), static_cast<DWORD>(body.size()),
                           static_cast<DWORD>(body.size()), 0);
    bool ok = result.awaitedResponse && WinHttpReceiveResponse(request, nullptr);
    if (ok) {
        WinHttpSetTimeouts(request, 15000, 15000, 30000,
                           static_cast<int>(receiveTimeout));
        DWORD status = 0;
        DWORD size = sizeof(status);
        ok = WinHttpQueryHeaders(
                 request,
                 WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                 WINHTTP_HEADER_NAME_BY_INDEX, &status, &size,
                 WINHTTP_NO_HEADER_INDEX) != FALSE;
        result.status = status;
        char buffer[8192];
        while (ok) {
            DWORD available = 0;
            DWORD read = 0;
            if ((canceled && *canceled) ||
                !WinHttpQueryDataAvailable(request, &available) ||
                (available > 0 &&
                 !WinHttpReadData(request, buffer,
                                  std::min<DWORD>(available, sizeof(buffer)),
                                  &read))) {
                ok = false;
                break;
            }
            if (read == 0) {
                break;
            }
            if (status == 200) {
                onData(buffer, static_cast<size_t>(read));
            } else if (result.body.size() < 65536) {
                result.body.append(buffer, read);
            }
        }
    }
    if (!ok && !result.error) {
        result.error = GetLastError();
        if (!result.error) {
            result.error = ERROR_WINHTTP_CONNECTION_ERROR;
        }
    }

    if (requestSlot) {
        if (HINTERNET handle = requestSlot->exchange(nullptr)) {
            WinHttpCloseHandle(handle);
        }
    } else {
        WinHttpCloseHandle(request);
    }
    WinHttpCloseHandle(connection);
    return result;
}

void PostAiMessage(AiJob& job,
                       AiEvent event,
                       std::wstring text,
                       std::vector<std::wstring> suggestions = {},
                       bool partial = false) {
    if (job.canceled) {
        return;
    }
    auto message = std::make_unique<AiMessage>();
    message->requestId = job.id;
    message->event = event;
    message->partial = partial;
    message->text = std::move(text);
    message->suggestions = std::move(suggestions);
    PostOwned(job.notify, WM_APP_AI, std::move(message));
}

std::wstring CleanSuggestion(std::string item) {
    while (!item.empty() && (item.back() == ' ' || item.back() == ',' ||
                             item.back() == '"' || item.back() == '.')) {
        item.pop_back();
    }
    size_t start = 0;
    while (start < item.size() &&
           (item[start] == ' ' || item[start] == '"' || item[start] == '-' ||
            item[start] == '*' || item[start] == '[')) {
        start++;
    }
    size_t digits = start;
    while (digits < item.size() &&
           isdigit(static_cast<unsigned char>(item[digits]))) {
        digits++;
    }
    if (digits > start && digits + 1 < item.size() &&
        (item[digits] == '.' || item[digits] == ')') && item[digits + 1] == ' ') {
        start = digits + 2;
    }
    item.erase(0, start);
    std::wstring wide = Trim(FromUtf8(item));
    return wide.size() <= 80 ? wide : std::wstring();
}

std::vector<std::wstring> ParsePartialSuggestions(const std::string& text) {
    std::vector<std::wstring> result;
    size_t i = text.find('[');
    if (i == std::string::npos) {
        return result;
    }
    for (i++; i < text.size() && result.size() < 3; i++) {
        if (text[i] == ']') {
            break;
        }
        if (text[i] != '"') {
            continue;
        }
        size_t end = i + 1;
        while (end < text.size() && text[end] != '"') {
            end += text[end] == '\\' ? 2 : 1;
        }
        if (end >= text.size()) {
            break;
        }
        Json value;
        if (ParseJson(text.substr(i, end - i + 1), value) && value.IsString()) {
            std::wstring item = CleanSuggestion(value.string);
            if (!item.empty()) {
                result.push_back(std::move(item));
            }
        }
        i = end;
    }
    return result;
}

std::vector<std::wstring> ParseSuggestions(const std::string& text) {
    std::vector<std::wstring> result;
    auto add = [&](const std::string& item) {
        std::wstring wide = CleanSuggestion(item);
        if (!wide.empty() && result.size() < 3) {
            result.push_back(std::move(wide));
        }
    };

    std::string json = text;
    const size_t open = json.find('[');
    const size_t close = json.rfind(']');
    if (open != std::string::npos && close != std::string::npos && close > open) {
        json = json.substr(open, close - open + 1);
    }
    Json root;
    if (ParseJson(json, root) && root.type == Json::Type::Array) {
        for (const Json& item : root.items) {
            if (item.IsString()) {
                add(item.string);
            }
        }
        return result;
    }
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find('\n', start);
        if (end == std::string::npos) {
            end = text.size();
        }
        add(text.substr(start, end - start));
        start = end + 1;
    }
    return result;
}

constexpr int kSuggestionImageSize = 768;
constexpr int kAnswerImageSize = 1536;

DWORD WINAPI AiThreadProc(LPVOID param) {
    std::unique_ptr<std::shared_ptr<AiJob>> holder(
        static_cast<std::shared_ptr<AiJob>*>(param));
    AiJob& job = **holder;

    std::vector<std::string> images;
    const HRESULT coInit = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (const auto& image : job.images) {
        std::vector<uint8_t> jpeg;
        const Image scaled = DownscaleImage(
            *image, job.suggestions ? kSuggestionImageSize : kAnswerImageSize);
        if (!job.canceled &&
            EncodeImage(scaled, jpeg, true, job.suggestions ? 0.8f : 0.9f)) {
            images.push_back(Base64Encode(jpeg.data(), jpeg.size()));
        }
    }
    if (SUCCEEDED(coInit)) {
        CoUninitialize();
    }

    const std::wstring name = ProviderName(job.provider);
    std::vector<std::wstring> models;
    auto addModel = [&](const std::wstring& candidate) {
        const std::wstring clean = SanitizeModel(candidate);
        if (!clean.empty() && std::find(models.begin(), models.end(), clean) == models.end()) {
            models.push_back(clean);
        }
    };
    addModel(job.model);
    for (const std::wstring& candidate : job.fallbackModels) {
        addModel(candidate);
    }
    if (models.empty()) {
        models.push_back(DefaultModel(job.provider));
    }
    auto skipUnavailable = [&](size_t from) {
        while (from + 1 < models.size() && IsModelUnavailable(models[from])) {
            from++;
        }
        return from;
    };
    bool noted = false;
    auto noteFallback = [&] {
        if (!noted && !job.suggestions) {
            noted = true;
            PostAiMessage(job, AiEvent::Note, Tr(Str::ModelBusy));
        }
    };
    size_t index = skipUnavailable(0);
    if (index > 0) {
        noteFallback();
    }
    std::wstring model = models[index];
    int step = GetStep(job.provider, model, job.suggestions);
    auto switchModel = [&](double blockMs) {
        SetModelUnavailable(model, blockMs);
        index = skipUnavailable(index + 1);
        model = models[index];
        step = GetStep(job.provider, model, job.suggestions);
        noteFallback();
    };

    // At most four thinking settings for each of up to three models.
    constexpr int kMaxAttempts = 12;
    for (int attempt = 0; attempt < kMaxAttempts && !job.canceled; attempt++) {
        const ApiEndpoint endpoint = EndpointFor(job, model);
        const std::string body = BuildRequestBody(job, model, images, step);
        std::string answer;
        std::string finishReason;
        std::string streamError;
        bool invalidEvent = false;
        size_t shownSuggestions = 0;
        const double start = NowMs();
        double firstText = -1;
        SseParser sse;
        auto onEvent = [&](const std::string& data) {
            if (data == "[DONE]") {
                return;
            }
            Json root;
            if (!ParseJson(data, root) || root.type != Json::Type::Object) {
                const std::string error = ApiErrorMessage(data);
                if (!error.empty()) {
                    streamError = error;
                }
                invalidEvent = true;
                return;
            }
            std::string text;
            ReadStreamEvent(job.provider, root, text, finishReason, streamError);
            if (text.empty()) {
                return;
            }
            if (firstText < 0) {
                firstText = NowMs() - start;
            }
            answer += text;
            if (!job.suggestions) {
                PostAiMessage(job, AiEvent::Chunk, FromUtf8(text));
                return;
            }
            std::vector<std::wstring> partial = ParsePartialSuggestions(answer);
            if (partial.size() > shownSuggestions && partial.size() < 3) {
                shownSuggestions = partial.size();
                PostAiMessage(job, AiEvent::Suggestions, L"",
                              std::move(partial), true);
            }
        };

        const DWORD receiveTimeout = job.suggestions ? 20000 : 90000;
        HttpResult result = SendToApi(
            endpoint, body, &job.canceled, &job.request,
            index + 1 < models.size() ? std::min<DWORD>(receiveTimeout, 30000)
                                      : receiveTimeout,
            receiveTimeout,
            [&](const char* data, size_t size) { sse.Feed(data, size, onEvent); });
        if (job.canceled) {
            break;
        }

        if (result.status == 200) {
            SetStep(model, job.suggestions, step);
            sse.Finish(onEvent);
            Wh_Log(L"%s %s: first text after %d ms, done after %d ms",
                   model.c_str(), job.suggestions ? L"suggestions" : L"answer",
                   static_cast<int>(firstText), static_cast<int>(NowMs() - start));
            if (!job.suggestions && answer.empty() && !streamError.empty() && !result.error &&
                attempt + 1 < kMaxAttempts && index + 1 < models.size()) {
                Wh_Log(L"%s failed before answering (%S), trying %s", model.c_str(),
                       streamError.c_str(), models[index + 1].c_str());
                switchModel(60000);
                continue;
            }
            std::wstring note;
            if (result.error) {
                note = TrFormat(answer.empty() ? Str::ErrNoConnection
                                               : Str::ErrInterrupted,
                                name, std::to_wstring(result.error));
            } else if (!streamError.empty()) {
                note = answer.empty() ? FromUtf8(streamError)
                                      : TrFormat(Str::ErrInterruptedBy, name,
                                                 FromUtf8(streamError));
            } else if (invalidEvent) {
                note = TrFormat(Str::ErrUnreadable, name);
            } else if (finishReason == "MAX_TOKENS") {
                note = TrFormat(Str::ErrOutputLimit, name);
            } else if (!finishReason.empty() && finishReason != "STOP") {
                note = TrFormat(Str::ErrStoppedBecause, name, FromUtf8(finishReason));
            } else if (finishReason.empty()) {
                note = TrFormat(Str::ErrUnconfirmed, name);
            } else if (answer.empty()) {
                note = TrFormat(Str::ErrNoAnswer, name);
            }
            if (job.suggestions) {
                PostAiMessage(job, AiEvent::Suggestions, note,
                              note.empty() ? ParseSuggestions(answer)
                                           : ParsePartialSuggestions(answer));
                break;
            }
            PostAiMessage(job,
                          note.empty() ? AiEvent::Done : AiEvent::Error,
                          note);
            break;
        }

        const std::string apiMessage = ApiErrorMessage(result.body);
        const std::string apiCode = ApiErrorCode(result.body);
        if (attempt + 1 < kMaxAttempts && step < LastStep(job.provider) &&
            NeedsOtherTuning(job.provider, result.status, apiMessage)) {
            step++;
            Wh_Log(L"%s: trying another thinking setting (%d)", model.c_str(), step);
            continue;
        }
        const bool timedOut = result.status == 0 && result.awaitedResponse &&
                              result.error == ERROR_WINHTTP_TIMEOUT;
        const ModelTrouble trouble =
            DiagnoseModel(job.provider, result.status, timedOut, apiMessage, apiCode);
        if (attempt + 1 < kMaxAttempts && index + 1 < models.size() && trouble.tryOther &&
            (!job.suggestions || result.status == 404)) {
            Wh_Log(L"%s isn't available (%u %u), trying %s", model.c_str(), result.status,
                   result.error, models[index + 1].c_str());
            switchModel(trouble.blockMs);
            continue;
        }

        std::wstring error;
        if (timedOut) {
            error = TrFormat(Str::ErrTimeout, name);
        } else if (result.status == 0) {
            error = TrFormat(Str::ErrCouldntReach, name, std::to_wstring(result.error));
        } else {
            error = FriendlyError(job.provider, result.status, apiMessage, apiCode, model);
        }
        Wh_Log(L"%s request failed: %u %u %S", name.c_str(), result.status,
               result.error, apiMessage.c_str());
        PostAiMessage(job,
                      job.suggestions ? AiEvent::Suggestions
                                      : AiEvent::Error,
                      error);
        break;
    }

    g_helperThreads--;
    return 0;
}

std::shared_ptr<AiJob> StartAiJob(std::shared_ptr<AiJob> job) {
    auto* param = new std::shared_ptr<AiJob>(job);
    g_helperThreads++;
    HANDLE thread = CreateThread(nullptr, 0, AiThreadProc, param, 0, nullptr);
    if (!thread) {
        g_helperThreads--;
        delete param;
        return nullptr;
    }
    CloseHandle(thread);
    return job;
}

////////////////////////////////////////////////////////////////////////////////
// The card that opens next to a selection

HWND g_messageWindow;
uint32_t g_lastRequestId;
uint32_t g_lastAttachmentId;

std::shared_ptr<AiJob> NewAiJob(bool suggestions) {
    Provider provider;
    if (!ActiveProvider(g_settings, provider)) {
        return nullptr;
    }
    auto job = std::make_shared<AiJob>();
    job->id = ++g_lastRequestId;
    job->suggestions = suggestions;
    job->provider = provider;
    job->apiKey = g_settings.apiKey;
    if (suggestions) {
        job->model = DefaultModel(provider);
        job->fallbackModels.push_back(SelectedModel(g_settings, provider));
    } else {
        job->model = SelectedModel(g_settings, provider);
        job->fallbackModels = FallbackModels(g_settings, provider);
    }
    job->notify = g_messageWindow;
    return job;
}

void BeginAddSelection();
void OnCardClosed();
void RequestTick();

struct Attachment {
    std::shared_ptr<const Image> image;  // As captured.
    Image thumb;                         // Downscaled for the card.
    std::wstring text;     // The element's own text, when one was selected.
    std::wstring ocrText;  // Text recognized in the image.
    uint32_t id = 0;
    bool ocrPending = false;
};

struct Palette {
    bool dark;
    Color text, secondary, tertiary, divider, controlFill, controlFillHover,
        controlFillFocus, controlBorder, controlStrong, subtleHover,
        subtlePressed, accent, onAccent, selection, error, userBubble, codeBg,
        tooltipBg, tooltipBorder;
};

Palette MakePalette(bool dark) {
    Palette p{};
    p.dark = dark;
    const Color ink = dark ? kWhite : kBlack;
    p.text = WithAlpha(ink, dark ? 1.0f : 0.894f);
    p.secondary = WithAlpha(ink, dark ? 0.786f : 0.606f);
    p.tertiary = WithAlpha(ink, dark ? 0.544f : 0.446f);
    p.divider = WithAlpha(ink, dark ? 0.0837f : 0.0803f);
    p.controlFill = dark ? WithAlpha(kWhite, 0.0605f) : WithAlpha(kWhite, 0.70f);
    p.controlFillHover =
        dark ? WithAlpha(kWhite, 0.0837f) : Rgb(249, 249, 249, 0.50f);
    p.controlFillFocus = dark ? Rgb(30, 30, 30, 0.70f) : kWhite;
    p.controlBorder = WithAlpha(ink, dark ? 0.07f : 0.0578f);
    p.controlStrong = WithAlpha(ink, dark ? 0.544f : 0.446f);
    p.subtleHover = WithAlpha(ink, dark ? 0.0605f : 0.0373f);
    p.subtlePressed = WithAlpha(ink, dark ? 0.0419f : 0.0241f);
    p.accent = g_glow.Accent(dark);
    const float luminance =
        p.accent.r * 0.2126f + p.accent.g * 0.7152f + p.accent.b * 0.0722f;
    p.onAccent = luminance > 0.45f ? Rgb(0, 0, 0, 0.9f) : kWhite;
    p.selection = WithAlpha(p.accent, 0.38f);
    p.error = dark ? Rgb(255, 153, 164) : Rgb(196, 43, 28);
    p.userBubble = WithAlpha(p.accent, dark ? 0.22f : 0.14f);
    p.codeBg = WithAlpha(kBlack, dark ? 0.24f : 0.045f);
    p.tooltipBg = dark ? Rgb(44, 44, 44, 0.98f) : Rgb(249, 249, 249, 0.98f);
    p.tooltipBorder = WithAlpha(kBlack, dark ? 0.45f : 0.10f);
    return p;
}

std::wstring WindowsLanguageName() {
    WCHAR locale[LOCALE_NAME_MAX_LENGTH]{};
    if (!LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT),
                          locale, ARRAYSIZE(locale), 0)) {
        return L"English";
    }
    if (_wcsnicmp(locale, L"zh", 2) == 0) {  // Chinese comes in two scripts.
        const bool traditional = wcsstr(locale, L"TW") || wcsstr(locale, L"HK") ||
                                 wcsstr(locale, L"MO") || wcsstr(locale, L"Hant");
        return traditional ? L"Chinese (Traditional)" : L"Chinese (Simplified)";
    }
    WCHAR name[80]{};
    return GetLocaleInfoEx(locale, LOCALE_SENGLISHLANGUAGENAME, name,
                           ARRAYSIZE(name)) > 0
               ? std::wstring(name)
               : std::wstring(L"English");
}

std::wstring TranslationLanguage() {
    if (!g_settings.translateTo.empty() && g_settings.translateTo != L"auto") {
        return g_settings.translateTo;
    }
    const LanguageInfo* language = CurrentLanguage();
    return g_languageChosen && language ? std::wstring(language->english)
                                        : WindowsLanguageName();
}

std::wstring TranslationLanguageName() {
    const std::wstring language = TranslationLanguage();
    if (!UiIsEnglish()) {
        if (const LanguageInfo* info = FindLanguageByEnglishName(language)) {
            return info->native;
        }
    }
    return language;
}

std::wstring TranslatePrompt(const std::wstring& language) {
    return L"Translate all the text in this selection into " + language +
           L". Reply with only the translation in " + language +
           L", keeping its line breaks. Don't describe the picture or explain "
           L"anything.";
}

struct CardTurn {
    bool fromUser = false;
    std::wstring text;
    bool streaming = false;
    bool error = false;
    std::wstring errorText = {};  // Status after a preserved partial answer.
    std::wstring prompt = {};  // The actual user prompt, including translation instructions.
};

enum class ChipAction { Ask, AskInBrowser, AskInClaude, Lens, CopyImage, CopyText };

// lv: the assistant last chosen on the card; Send without a key uses it.
std::atomic<int> g_lastAssistant{0};

struct Chip {
    std::wstring label;
    ChipAction action;
    std::wstring prompt = {};  // lv: typed into the assistant when the box is empty.
};

// lv: the app in front when the pointer was summoned (its .exe, lowercase),
// for the options that fit it (appActions).
std::wstring g_lvSourceApp;

// lv: options for the app the selection came from. Each one types its request
// into the assistant last used; never Enter (the owner's rule).
std::vector<std::pair<std::wstring, std::wstring>> LvAppActions(const std::wstring& exe) {
    const bool en = UiIsEnglish();
    auto is = [&](std::initializer_list<const wchar_t*> names) {
        for (const wchar_t* name : names)
            if (exe == name) return true;
        return false;
    };
    std::vector<std::pair<std::wstring, std::wstring>> out;
    auto add = [&](const wchar_t* enLabel, const wchar_t* ptLabel, const wchar_t* enPrompt, const wchar_t* ptPrompt) {
        out.push_back({en ? enLabel : ptLabel, en ? enPrompt : ptPrompt});
    };
    if (is({L"windowsterminal.exe", L"wt.exe", L"cmd.exe", L"powershell.exe", L"pwsh.exe", L"conhost.exe",
            L"openconsole.exe", L"wsl.exe", L"bash.exe", L"mintty.exe"})) {
        add(L"Explain this error", L"Explicar este erro",
            L"Explain this error: what caused it and how do I fix it?",
            L"Explique este erro: o que causou e como eu corrijo?");
        add(L"Explain this command", L"Explicar este comando",
            L"Explain what this command and its output mean.",
            L"Explique o que este comando e a saída dele significam.");
    } else if (is({L"code.exe", L"cursor.exe", L"devenv.exe", L"idea64.exe", L"pycharm64.exe", L"clion64.exe",
                   L"rider64.exe", L"webstorm64.exe", L"sublime_text.exe", L"notepad++.exe", L"zed.exe",
                   L"windsurf.exe", L"studio64.exe"})) {
        add(L"Explain this code", L"Explicar este código",
            L"Explain this code: what it does and how it works.",
            L"Explique este código: o que ele faz e como funciona.");
        add(L"Find the bug", L"Achar o erro",
            L"Is there a bug here? Explain the cause and how to fix it.",
            L"Tem algum erro aqui? Explique a causa e como corrigir.");
    } else if (is({L"chrome.exe", L"msedge.exe", L"firefox.exe", L"brave.exe", L"opera.exe", L"vivaldi.exe",
                   L"zen.exe", L"librewolf.exe", L"floorp.exe", L"waterfox.exe", L"arc.exe"})) {
        add(L"Summarize this", L"Resumir isto",
            L"Summarize this in a few short points.",
            L"Resuma isto em poucos pontos curtos.");
        add(L"Is this true?", L"Isso é verdade?",
            L"Is this accurate? Point out anything that looks wrong or misleading.",
            L"Isso está correto? Aponte o que parecer errado ou enganoso.");
    } else if (is({L"excel.exe", L"scalc.exe", L"soffice.bin"})) {
        add(L"Explain this formula", L"Explicar esta fórmula",
            L"Explain this formula or table: what it calculates, step by step.",
            L"Explique esta fórmula ou tabela: o que ela calcula, passo a passo.");
        add(L"Write a formula", L"Escrever uma fórmula",
            L"Write an Excel formula for this. Explain where to put it.",
            L"Escreva uma fórmula do Excel para isto. Explique onde colocar.");
    } else if (is({L"whatsapp.exe", L"whatsapp.root.exe", L"discord.exe", L"telegram.exe", L"ms-teams.exe",
                   L"teams.exe", L"slack.exe", L"signal.exe", L"outlook.exe", L"olk.exe", L"thunderbird.exe"})) {
        add(L"Suggest a reply", L"Sugerir resposta",
            L"Suggest a short, natural reply to this message.",
            L"Sugira uma resposta curta e natural para esta mensagem.");
        add(L"Improve this text", L"Melhorar este texto",
            L"Rewrite this text so it reads clear and natural, keeping its meaning.",
            L"Reescreva este texto para ficar claro e natural, mantendo o sentido.");
    } else if (is({L"winword.exe", L"notepad.exe", L"wordpad.exe", L"swriter.exe", L"obsidian.exe",
                   L"notion.exe", L"onenote.exe"})) {
        add(L"Improve this text", L"Melhorar este texto",
            L"Rewrite this text so it reads clear and natural, keeping its meaning.",
            L"Reescreva este texto para ficar claro e natural, mantendo o sentido.");
        add(L"Fix the grammar", L"Corrigir o português",
            L"Fix spelling and grammar in this text. Show only the corrected text.",
            L"Corrija a ortografia e a gramática deste texto. Mostre só o texto corrigido.");
    }
    return out;
}

struct TextBlock {
    enum class Kind { Paragraph, Heading, Bullet, Code, Quote, Rule, Table, Math };
    Kind kind;
    std::wstring bullet;
    std::wstring text;
    int level = 0;
    std::wstring language;
    std::vector<std::vector<std::wstring>> rows;
    std::vector<int> align;  // -1 = left, 0 = center, 1 = right.
    int quoteDepth = 0;
};

enum InlineStyle { InlineBold = 1, InlineItalic = 2, InlineCode = 4, InlineStrike = 8 };

struct InlineSpan {
    std::wstring text;
    int style = 0;
    std::wstring link;
    std::wstring math;
    bool displayMath = false;
    std::shared_ptr<MathLayout> formula;
    std::shared_ptr<Image> fittedMath;
};

struct MarkdownMath {
    size_t end = 0;
    std::wstring source;
    bool display = false;
};

bool ReadMarkdownMath(const std::wstring& text, size_t start, MarkdownMath& token) {
    if (start >= text.size()) return false;
    std::wstring close;
    size_t opening = 0;
    bool dollars = false;
    if (text[start] == L'$') {
        dollars = true;
        opening = start + 1 < text.size() && text[start + 1] == L'$' ? 2 : 1;
        close.assign(opening, L'$');
        if (opening == 1 && (start + 1 == text.size() || iswspace(text[start + 1]))) return false;
    } else if (text.compare(start, 2, L"\\(") == 0 || text.compare(start, 2, L"\\[") == 0) {
        opening = 2;
        close = text[start + 1] == L'(' ? L"\\)" : L"\\]";
    } else if (text.compare(start, 4, L"\\ce{") == 0 || text.compare(start, 4, L"\\pu{") == 0) {
        int depth = 1;
        for (size_t i = start + 4; i < text.size(); i++) {
            if (text[i] == L'\\' && i + 1 < text.size()) { i++; continue; }
            if (text[i] == L'{') depth++;
            if (text[i] == L'}' && --depth == 0) {
                token = {i + 1, text.substr(start, i + 1 - start), false};
                return true;
            }
        }
        return false;
    } else {
        return false;
    }
    int braces = 0;
    for (size_t i = start + opening; i < text.size(); i++) {
        if (braces == 0 && text.compare(i, close.size(), close) == 0) {
            if (dollars && opening == 1 &&
                (i == start + opening || iswspace(text[i - 1]) ||
                 (i + 1 < text.size() && (iswdigit(text[i + 1]) || text[i + 1] == L'$')))) continue;
            token = {i + close.size(), text.substr(start + opening, i - start - opening),
                     opening == 2 && (dollars || text[start + 1] == L'[')};
            return !Trim(token.source).empty();
        }
        if (text[i] == L'\\' && i + 1 < text.size()) { i++; continue; }
        if (text[i] == L'{') braces++;
        if (text[i] == L'}' && braces > 0) braces--;
        if (opening == 1 && text[i] == L'\n') return false;
    }
    return false;
}

std::vector<std::wstring> MarkdownLogicalLines(const std::wstring& text) {
    std::vector<std::wstring> lines;
    std::wstring line;
    wchar_t fenceChar = 0;
    size_t fenceLength = 0;
    for (size_t i = 0; i < text.size();) {
        if (line.empty()) {
            const size_t end = text.find(L'\n', i);
            std::wstring physical = text.substr(i, end == std::wstring::npos ? text.size() - i : end - i);
            if (!physical.empty() && physical.back() == L'\r') physical.pop_back();
            const std::wstring trimmed = Trim(physical);
            size_t length = 0;
            if (!trimmed.empty() && (trimmed[0] == L'`' || trimmed[0] == L'~')) {
                while (length < trimmed.size() && trimmed[length] == trimmed[0]) length++;
            }
            if (fenceLength || length >= 3) {
                if (!fenceLength) { fenceChar = trimmed[0]; fenceLength = length; }
                else if (length >= fenceLength && trimmed[0] == fenceChar && Trim(trimmed.substr(length)).empty()) fenceLength = 0;
                lines.push_back(std::move(physical));
                if (end == std::wstring::npos) return lines;
                i = end + 1;
                continue;
            }
        }
        if (text[i] == L'`') {
            size_t count = 1;
            while (i + count < text.size() && text[i + count] == L'`') count++;
            const size_t end = text.find(std::wstring(count, L'`'), i + count);
            if (end != std::wstring::npos && text.find(L'\n', i) > end) {
                line += text.substr(i, end + count - i); i = end + count; continue;
            }
        }
        MarkdownMath math;
        if (ReadMarkdownMath(text, i, math)) {
            line += text.substr(i, math.end - i); i = math.end; continue;
        }
        if (text[i] == L'\\' && i + 1 < text.size() && text[i + 1] != L'\n') {
            line += text.substr(i, 2); i += 2; continue;
        }
        if (text[i] == L'\n') {
            if (!line.empty() && line.back() == L'\r') line.pop_back();
            lines.push_back(std::move(line)); line.clear(); i++;
        } else {
            line += text[i++];
        }
    }
    lines.push_back(std::move(line));
    return lines;
}

bool IsSafeResponseLink(const std::wstring& url) {
    for (wchar_t c : url) {
        if (c <= L' ' || c == L'"' || c == L'\'') return false;
    }
    const std::wstring lower = Lowercase(url);
    return (lower.rfind(L"https://", 0) == 0 && url.size() > 8) ||
           (lower.rfind(L"http://", 0) == 0 && url.size() > 7) ||
           (lower.rfind(L"mailto:", 0) == 0 && url.size() > 7);
}

std::vector<InlineSpan> ParseInlineMarkdown(const std::wstring& text,
                                          int style = 0, int depth = 0) {
    std::vector<InlineSpan> spans;
    auto append = [&](const std::wstring& value, int flags, const std::wstring& link = L"") {
        if (value.empty()) return;
        if (!spans.empty() && spans.back().math.empty() &&
            spans.back().style == flags && spans.back().link == link) {
            spans.back().text += value;
        } else {
            spans.push_back({value, flags, link});
        }
    };
    auto appendSpan = [&](InlineSpan span) {
        if (span.math.empty()) append(span.text, span.style, span.link);
        else spans.push_back(std::move(span));
    };
    for (size_t i = 0; i < text.size();) {
        MarkdownMath math;
        if (ReadMarkdownMath(text, i, math)) {
            InlineSpan span{math.source, style, L""};
            span.math = math.source;
            span.displayMath = math.display;
            spans.push_back(std::move(span));
            i = math.end;
            continue;
        }
        if ((text.compare(i, 2, L"\\(") == 0 || text.compare(i, 2, L"\\[") == 0)) {
            append(text.substr(i, 2), style); i += 2; continue;
        }
        if (text[i] == L'\\' && i + 1 < text.size() && iswpunct(text[i + 1])) {
            append(text.substr(i + 1, 1), style);
            i += 2;
            continue;
        }
        if (text[i] == L'`') {
            size_t count = 1;
            while (i + count < text.size() && text[i + count] == L'`') count++;
            const std::wstring marker(count, L'`');
            const size_t end = text.find(marker, i + count);
            if (end != std::wstring::npos) {
                append(text.substr(i + count, end - i - count), style | InlineCode);
                i = end + count;
                continue;
            }
        }
        // Images use their alternative text; remote content is never fetched.
        const bool image = text[i] == L'!' && i + 1 < text.size() && text[i + 1] == L'[';
        const size_t bracket = image ? i + 1 : i;
        if (text[bracket] == L'[' && depth < 8) {
            const size_t labelEnd = text.find(L"](", bracket + 1);
            if (labelEnd != std::wstring::npos) {
                size_t end = labelEnd + 2;
                int nesting = 1;
                for (; end < text.size(); end++) {
                    if (text[end] == L'\\' && end + 1 < text.size()) { end++; continue; }
                    if (text[end] == L'(') nesting++;
                    if (text[end] == L')' && --nesting == 0) break;
                }
                if (end < text.size()) {
                    std::wstring url = Trim(text.substr(labelEnd + 2, end - labelEnd - 2));
                    const size_t title = url.find_first_of(L" \t\r\n");
                    if (title != std::wstring::npos) url.resize(title);
                    if (url.size() > 1 && url.front() == L'<' && url.back() == L'>') {
                        url = url.substr(1, url.size() - 2);
                    }
                    for (InlineSpan span : ParseInlineMarkdown(
                             text.substr(bracket + 1, labelEnd - bracket - 1), style, depth + 1)) {
                        span.link = !image && IsSafeResponseLink(url) ? url : L"";
                        appendSpan(std::move(span));
                    }
                    i = end + 1;
                    continue;
                }
            }
        }
        if (text[i] == L'<') {
            const size_t end = text.find(L'>', i + 1);
            if (end != std::wstring::npos) {
                const std::wstring url = text.substr(i + 1, end - i - 1);
                if (IsSafeResponseLink(url)) {
                    append(url, style, url);
                    i = end + 1;
                    continue;
                }
            }
        }
        if ((text.compare(i, 8, L"https://") == 0 || text.compare(i, 7, L"http://") == 0) &&
            (i == 0 || iswspace(text[i - 1]) || text[i - 1] == L'(')) {
            size_t end = i;
            while (end < text.size() && !iswspace(text[end]) && text[end] != L'<' &&
                   text[end] != L'>' && text[end] != L'"') end++;
            while (end > i && wcschr(L".,;:!?", text[end - 1])) end--;
            if (end > i && text[end - 1] == L')') {
                int balance = 0;
                for (size_t p = i; p < end; p++) balance += (text[p] == L'(') - (text[p] == L')');
                while (end > i && text[end - 1] == L')' && balance++ < 0) end--;
            }
            const std::wstring url = text.substr(i, end - i);
            if (IsSafeResponseLink(url)) {
                append(url, style, url);
                i = end;
                continue;
            }
        }
        if (depth < 8 && (text[i] == L'*' || text[i] == L'_' || text[i] == L'~')) {
            const wchar_t c = text[i];
            size_t count = i + 1 < text.size() && text[i + 1] == c ? 2 : 1;
            if (c != L'~' && count == 2 && i + 2 < text.size() && text[i + 2] == c) count = 3;
            const bool insideWord = c == L'_' && i > 0 && iswalnum(text[i - 1]);
            if (!insideWord && (c != L'~' || count == 2) &&
                i + count < text.size() && !iswspace(text[i + count])) {
                const std::wstring marker(count, c);
                size_t end = i + count;
                for (; end < text.size(); end++) {
                    MarkdownMath expression;
                    if (ReadMarkdownMath(text, end, expression)) { end = expression.end - 1; continue; }
                    if (text[end] == L'`') {
                        size_t ticks = 1;
                        while (end + ticks < text.size() && text[end + ticks] == L'`') ticks++;
                        const size_t closing = text.find(std::wstring(ticks, L'`'), end + ticks);
                        if (closing != std::wstring::npos) { end = closing + ticks - 1; continue; }
                    }
                    if (text.compare(end, count, marker) == 0 && end > i + count &&
                        !iswspace(text[end - 1]) && text[end - 1] != L'\\') break;
                }
                if (end < text.size()) {
                    const int flag = c == L'~' ? InlineStrike : count == 3 ? InlineBold | InlineItalic
                                                              : count == 2 ? InlineBold : InlineItalic;
                    for (const InlineSpan& span : ParseInlineMarkdown(
                             text.substr(i + count, end - i - count), style | flag, depth + 1)) {
                        appendSpan(span);
                    }
                    i = end + count;
                    continue;
                }
            }
        }
        if (text[i] == L'&') {
            static const std::pair<PCWSTR, PCWSTR> entities[] = {
                {L"&amp;", L"&"}, {L"&lt;", L"<"}, {L"&gt;", L">"},
                {L"&quot;", L"\""}, {L"&#39;", L"'"}, {L"&nbsp;", L" "}};
            bool decoded = false;
            for (const auto& entity : entities) {
                const size_t size = wcslen(entity.first);
                if (text.compare(i, size, entity.first) == 0) {
                    append(entity.second, style);
                    i += size;
                    decoded = true;
                    break;
                }
            }
            if (decoded) continue;
        }
        append(text.substr(i++, 1), style);
    }
    return spans;
}

std::vector<std::wstring> MarkdownCells(std::wstring line) {
    line = Trim(line);
    if (!line.empty() && line.front() == L'|') line.erase(0, 1);
    if (!line.empty() && line.back() == L'|' &&
        (line.size() < 2 || line[line.size() - 2] != L'\\')) line.pop_back();
    std::vector<std::wstring> cells;
    std::wstring cell;
    size_t fence = 0;
    for (size_t i = 0; i < line.size(); i++) {
        MarkdownMath math;
        if (fence == 0 && ReadMarkdownMath(line, i, math)) {
            cell += line.substr(i, math.end - i); i = math.end - 1; continue;
        }
        if (line[i] == L'\\' && i + 1 < line.size()) {
            cell += line[i++];
            cell += line[i];
        } else if (line[i] == L'`') {
            size_t count = 1;
            while (i + count < line.size() && line[i + count] == L'`') count++;
            if (fence == 0) fence = count;
            else if (fence == count) fence = 0;
            cell.append(count, L'`');
            i += count - 1;
        } else if (line[i] == L'|' && fence == 0) {
            cells.push_back(Trim(cell));
            cell.clear();
        } else {
            cell += line[i];
        }
    }
    cells.push_back(Trim(cell));
    return cells;
}

bool MarkdownTableDivider(const std::wstring& line, std::vector<int>& align) {
    align.clear();
    for (std::wstring cell : MarkdownCells(line)) {
        const bool left = !cell.empty() && cell.front() == L':';
        const bool right = !cell.empty() && cell.back() == L':';
        if (left) cell.erase(0, 1);
        if (right && !cell.empty()) cell.pop_back();
        if (cell.size() < 3 || cell.find_first_not_of(L'-') != std::wstring::npos) return false;
        align.push_back(left && right ? 0 : right ? 1 : -1);
    }
    return !align.empty();
}

bool MarkdownRule(const std::wstring& line) {
    wchar_t marker = 0;
    int count = 0;
    for (wchar_t c : line) {
        if (c == L' ' || c == L'\t') continue;
        if (!marker && (c == L'*' || c == L'-' || c == L'_')) marker = c;
        if (c != marker || !marker) return false;
        count++;
    }
    return count >= 3;
}

std::vector<TextBlock> ParseMarkdown(const std::wstring& text, int nesting = 0) {
    std::vector<std::wstring> lines = MarkdownLogicalLines(text);

    std::vector<TextBlock> blocks;
    bool joinParagraph = false;
    for (size_t i = 0; i < lines.size(); i++) {
        const std::wstring line = Trim(lines[i]);
        if (line.empty()) { joinParagraph = false; continue; }
        if (line[0] == L'>' && nesting < 8) {
            std::wstring quoted;
            for (; i < lines.size(); i++) {
                std::wstring part = Trim(lines[i]);
                if (!part.empty() && part[0] == L'>') {
                    part.erase(0, 1);
                    if (!part.empty() && part[0] == L' ') part.erase(0, 1);
                    // Logical lines keep multiline math together; remove the matching
                    // outer quote marker from each physical continuation as well.
                    for (size_t newline = part.find(L'\n'); newline != std::wstring::npos;
                         newline = part.find(L'\n', newline + 1)) {
                        size_t marker = newline + 1;
                        while (marker < part.size() && (part[marker] == L' ' || part[marker] == L'\t')) marker++;
                        if (marker < part.size() && part[marker] == L'>') {
                            part.erase(marker, 1);
                            if (marker < part.size() && part[marker] == L' ') part.erase(marker, 1);
                        }
                    }
                } else {
                    const bool blockStart = part.empty() || MarkdownRule(part) || part[0] == L'#' ||
                        part.rfind(L"```", 0) == 0 || part.rfind(L"~~~", 0) == 0 ||
                        (part.size() > 1 && wcschr(L"-*+", part[0]) && iswspace(part[1]));
                    if (blockStart) break;
                }
                if (!quoted.empty()) quoted += L'\n';
                quoted += part;
            }
            i--;
            for (TextBlock block : ParseMarkdown(quoted, nesting + 1)) {
                block.quoteDepth++;
                if (block.kind == TextBlock::Kind::Paragraph) block.kind = TextBlock::Kind::Quote;
                if (block.kind == TextBlock::Kind::Quote) block.level = block.quoteDepth;
                blocks.push_back(std::move(block));
            }
            joinParagraph = false;
            continue;
        }
        size_t fence = 0;
        if (line[0] == L'`' || line[0] == L'~') {
            while (fence < line.size() && line[fence] == line[0]) fence++;
        }
        if (fence >= 3) {
            TextBlock block{TextBlock::Kind::Code, L"", L""};
            block.language = Trim(line.substr(fence));
            const std::wstring language = Lowercase(block.language);
            if (language == L"math" || language == L"chem" || language == L"mhchem") {
                block.kind = TextBlock::Kind::Math;
            }
            for (i++; i < lines.size(); i++) {
                const std::wstring close = Trim(lines[i]);
                size_t length = 0;
                while (length < close.size() && close[length] == line[0]) length++;
                if (length >= fence && Trim(close.substr(length)).empty()) break;
                block.text += lines[i];
                if (i + 1 < lines.size()) block.text += L'\n';
            }
            blocks.push_back(std::move(block));
            joinParagraph = false;
            continue;
        }
        std::vector<int> align;
        if (i + 1 < lines.size() && line.find(L'|') != std::wstring::npos &&
            MarkdownTableDivider(lines[i + 1], align) && MarkdownCells(line).size() == align.size()) {
            TextBlock block{TextBlock::Kind::Table, L"", L""};
            block.align = std::move(align);
            block.rows.push_back(MarkdownCells(line));
            i += 2;
            for (; i < lines.size() && !Trim(lines[i]).empty() && lines[i].find(L'|') != std::wstring::npos; i++) {
                auto cells = MarkdownCells(lines[i]);
                cells.resize(block.align.size());
                block.rows.push_back(std::move(cells));
            }
            i--;
            blocks.push_back(std::move(block));
            joinParagraph = false;
            continue;
        }
        size_t heading = 0;
        while (heading < line.size() && line[heading] == L'#') heading++;
        if (heading > 0 && heading <= 6 && heading < line.size() && iswspace(line[heading])) {
            std::wstring value = Trim(line.substr(heading));
            size_t end = value.size();
            while (end > 0 && value[end - 1] == L'#') end--;
            if (end < value.size() && end > 0 && iswspace(value[end - 1])) value = Trim(value.substr(0, end));
            blocks.push_back({TextBlock::Kind::Heading, L"", value, static_cast<int>(heading)});
            joinParagraph = false;
        } else if (i + 1 < lines.size() && !Trim(lines[i + 1]).empty() &&
                   (Trim(lines[i + 1]).find_first_not_of(L'=') == std::wstring::npos ||
                    Trim(lines[i + 1]).find_first_not_of(L'-') == std::wstring::npos)) {
            blocks.push_back({TextBlock::Kind::Heading, L"", line,
                              Trim(lines[i + 1])[0] == L'=' ? 1 : 2});
            i++;
            joinParagraph = false;
        } else if (MarkdownRule(line)) {
            blocks.push_back({TextBlock::Kind::Rule, L"", L""});
            joinParagraph = false;
        } else {
            size_t digits = 0;
            while (digits < line.size() && iswdigit(line[digits])) digits++;
            const bool ordered = digits > 0 && digits < 10 && digits + 1 < line.size() &&
                                 (line[digits] == L'.' || line[digits] == L')') && iswspace(line[digits + 1]);
            const bool bullet = line.size() > 1 && wcschr(L"-*+\x2022", line[0]) && iswspace(line[1]);
            if (ordered || bullet) {
                const size_t marker = ordered ? digits + 1 : 1;
                std::wstring value = Trim(line.substr(marker));
                std::wstring prefix = ordered ? line.substr(0, marker) : L"\x2022";
                if (value.size() >= 3 && value[0] == L'[' && value[2] == L']' &&
                    (value[1] == L' ' || value[1] == L'x' || value[1] == L'X')) {
                    prefix = value[1] == L' ' ? L"\x2610" : L"\x2611";
                    value = Trim(value.substr(3));
                }
                int indent = 0;
                for (wchar_t c : lines[i]) {
                    if (c != L' ' && c != L'\t') break;
                    indent += c == L'\t' ? 4 : 1;
                }
                blocks.push_back({TextBlock::Kind::Bullet, prefix, value, std::min(4, indent / 2)});
                joinParagraph = false;
            } else if (!blocks.empty() && blocks.back().kind == TextBlock::Kind::Bullet &&
                       !lines[i].empty() && iswspace(lines[i][0])) {
                blocks.back().text += (i > 0 && Trim(lines[i - 1]).empty() ? L"\n\n" : L" ") + line;
                joinParagraph = false;
            } else if (joinParagraph && !blocks.empty() && blocks.back().kind == TextBlock::Kind::Paragraph) {
                const std::wstring& previous = lines[i - 1];
                const bool hardBreak = previous.size() >= 2 &&
                    previous.compare(previous.size() - 2, 2, L"  ") == 0;
                const bool escapedBreak = !previous.empty() && previous.back() == L'\\';
                if (escapedBreak && !blocks.back().text.empty()) blocks.back().text.pop_back();
                blocks.back().text += (hardBreak || escapedBreak ? L"\n" : L" ") + line;
            } else {
                blocks.push_back({TextBlock::Kind::Paragraph, L"", line});
                joinParagraph = true;
            }
        }
    }
    return blocks;
}

// lv: the selection flies into its thumbnail on the card. DirectComposition
// animates it on the GPU at the display's own rate (180 Hz here), eased
// slow-fast-slow, no overshoot.
constexpr wchar_t kFlightWindowClass[] = L"MagicPointerLvFlight";
constexpr double kFlightMs = 420.0;

class SelectionFlight {
  public:
    HWND Hwnd() const { return hwnd_; }

    bool Launch(const Image& image, RECT from, RECT to, float radius) {
        Stop();
        if (image.Empty() || IsRectEmpty(&from) || IsRectEmpty(&to) || !EnsureDevice()) {
            return false;
        }
        RECT area;
        UnionRect(&area, &from, &to);
        hwnd_ = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                                    WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                                kFlightWindowClass, L"", WS_POPUP, area.left, area.top,
                                area.right - area.left, area.bottom - area.top, nullptr,
                                nullptr, g_instance, nullptr);
        if (!hwnd_ || FAILED(dcomp_->CreateTargetForHwnd(hwnd_, TRUE, target_.Put())) ||
            !Build(image, from, to, radius, area)) {
            Stop();
            return false;
        }
        SetWindowPos(hwnd_, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        dcomp_->Commit();
        // Outlives the flight by a few frames, so the card has drawn the
        // thumbnail underneath when it goes.
        SetTimer(hwnd_, 1, static_cast<UINT>(kFlightMs + 60), nullptr);
        return true;
    }

    void Stop() {
        root_.Reset();
        target_.Reset();
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = nullptr;
        }
        if (dcomp_) dcomp_->Commit();
    }

    void Release() {
        Stop();
        dcomp_.Reset();
        d3dContext_.Reset();
        d3d_.Reset();
    }

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

  private:
    bool EnsureDevice() {
        if (dcomp_) return true;
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
                                            D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
        if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                     D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, 4,
                                     D3D11_SDK_VERSION, d3d_.Put(), nullptr,
                                     d3dContext_.Put()))) {
            return false;
        }
        ComPtr<IDXGIDevice> dxgi;
        if (FAILED(d3d_->QueryInterface(__uuidof(IDXGIDevice), dxgi.PutVoid())) ||
            FAILED(DCompositionCreateDevice(dxgi.Get(), __uuidof(IDCompositionDevice),
                                            dcomp_.PutVoid()))) {
            d3dContext_.Reset();
            d3d_.Reset();
            return false;
        }
        return true;
    }

    // a to b over the flight, smoothstep: 3t^2 - 2t^3.
    bool Ease(float a, float b, ComPtr<IDCompositionAnimation>& anim) {
        if (FAILED(dcomp_->CreateAnimation(anim.Put()))) return false;
        const float d = static_cast<float>(kFlightMs / 1000.0);
        anim->AddCubic(0.0, a, 0.0f, 3.0f * (b - a) / (d * d), -2.0f * (b - a) / (d * d * d));
        anim->End(d, b);
        return true;
    }

    bool Build(const Image& image, RECT from, RECT to, float radius, RECT area) {
        const int w = image.width, h = image.height;
        ComPtr<IDCompositionSurface> surface;
        if (FAILED(dcomp_->CreateSurface(w, h, DXGI_FORMAT_B8G8R8A8_UNORM,
                                         DXGI_ALPHA_MODE_IGNORE, surface.Put()))) {
            return false;
        }
        ComPtr<ID3D11Texture2D> texture;
        POINT offset{};
        if (FAILED(surface->BeginDraw(nullptr, __uuidof(ID3D11Texture2D), texture.PutVoid(),
                                      &offset))) {
            return false;
        }
        const D3D11_BOX box{static_cast<UINT>(offset.x), static_cast<UINT>(offset.y), 0,
                            static_cast<UINT>(offset.x + w), static_cast<UINT>(offset.y + h), 1};
        d3dContext_->UpdateSubresource(texture.Get(), 0, &box, image.pixels.data(),
                                       static_cast<UINT>(w) * 4, 0);
        texture.Reset();
        surface->EndDraw();

        // The parent is the visible rectangle, from the selection to the
        // thumbnail, rounding its corners as it lands. The child is the
        // picture inside it, shrinking (or growing) to fill the thumbnail
        // the way the card crops it.
        ComPtr<IDCompositionVisual> picture;
        ComPtr<IDCompositionScaleTransform> scale;
        ComPtr<IDCompositionRectangleClip> clip;
        if (FAILED(dcomp_->CreateVisual(root_.Put())) ||
            FAILED(dcomp_->CreateVisual(picture.Put())) ||
            FAILED(dcomp_->CreateScaleTransform(scale.Put())) ||
            FAILED(dcomp_->CreateRectangleClip(clip.Put()))) {
            return false;
        }
        picture->SetContent(surface.Get());
        picture->SetBitmapInterpolationMode(DCOMPOSITION_BITMAP_INTERPOLATION_MODE_LINEAR);
        picture->SetTransform(scale.Get());
        root_->AddVisual(picture.Get(), FALSE, nullptr);
        root_->SetClip(clip.Get());

        const float fw = static_cast<float>(from.right - from.left);
        const float fh = static_cast<float>(from.bottom - from.top);
        const float tw = static_cast<float>(to.right - to.left);
        const float th = static_cast<float>(to.bottom - to.top);
        const float s0 = std::max(fw / w, fh / h);
        const float s1 = std::max(tw / w, th / h);
        const float cropX = (w * s1 - tw) * 0.5f, cropY = (h * s1 - th) * 0.5f;

        ComPtr<IDCompositionAnimation> a;
        bool ok = true;
        auto set = [&](float x0, float x1, auto apply) {
            if (Ease(x0, x1, a)) apply(a.Get()); else ok = false;
        };
        set(from.left - area.left, to.left - area.left, [&](auto* v) { root_->SetOffsetX(v); });
        set(from.top - area.top, to.top - area.top, [&](auto* v) { root_->SetOffsetY(v); });
        clip->SetLeft(0.0f);
        clip->SetTop(0.0f);
        set(fw, tw, [&](auto* v) { clip->SetRight(v); });
        set(fh, th, [&](auto* v) { clip->SetBottom(v); });
        set(0.0f, radius, [&](auto* v) {
            clip->SetTopLeftRadiusX(v); clip->SetTopLeftRadiusY(v);
            clip->SetTopRightRadiusX(v); clip->SetTopRightRadiusY(v);
            clip->SetBottomLeftRadiusX(v); clip->SetBottomLeftRadiusY(v);
            clip->SetBottomRightRadiusX(v); clip->SetBottomRightRadiusY(v);
        });
        set(s0, s1, [&](auto* v) { scale->SetScaleX(v); });
        set(s0, s1, [&](auto* v) { scale->SetScaleY(v); });
        set(0.0f, -cropX, [&](auto* v) { picture->SetOffsetX(v); });
        set(0.0f, -cropY, [&](auto* v) { picture->SetOffsetY(v); });
        return ok && SUCCEEDED(target_->SetRoot(root_.Get()));
    }

    HWND hwnd_ = nullptr;
    ComPtr<ID3D11Device> d3d_;
    ComPtr<ID3D11DeviceContext> d3dContext_;
    ComPtr<IDCompositionDevice> dcomp_;
    ComPtr<IDCompositionTarget> target_;
    ComPtr<IDCompositionVisual> root_;
};

SelectionFlight g_flight;

LRESULT CALLBACK SelectionFlight::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_TIMER:
            if (hwnd == g_flight.Hwnd()) g_flight.Stop();
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

class AskCard {
  public:
    bool Create() { return panel_.Create(true, false, kCardWindowClass, this); }

    void Destroy() {
        Close();
        panel_.Destroy();
        chrome_.Reset();
        surface_.Reset();
        convo_.Reset();
        underlay_.Reset();
    }

    bool Begin(const RECT& selection, double now) {
        Close();
        if (closing_) {
            closing_ = false;
            panel_.Hide();
        }
        if (!Create()) {
            return false;
        }
        open_ = true;
        suspended_ = false;
        dragged_ = false;
        selection_ = selection;
        placed_ = false;
        openTime_ = now;
        scale_ = DpiScaleAt(RectCenter(selection));
        Restyle();
        return true;
    }

    void Reveal() {
        panel_.Show(true);
        SetForegroundWindow(panel_.Hwnd());
        SetFocus(panel_.Hwnd());
    }

    void Open(Attachment attachment, const RECT& selection, double now) {
        if (!Begin(selection, now)) {
            return;
        }
        Attach(std::move(attachment));
        ResetChips();
        StartSuggestions(now);
        Update(now);
        Reveal();
    }

    bool OpenTyped(const RECT& anchor, const std::wstring& text, double now) {
        if (!Begin(anchor, now)) {
            return false;
        }
        ResetChips();
        InsertText(text);
        Update(now);
        Reveal();
        return GetForegroundWindow() == panel_.Hwnd();
    }

    void AppendTyped(const std::wstring& text, double now) {
        if (!open_ || text.empty()) {
            return;
        }
        InsertText(text);
        caretStart_ = now;
        caretOn_ = true;
        Update(now);
    }

    void AddAttachment(Attachment attachment, double now) {
        if (!open_) {
            return;
        }
        Attach(std::move(attachment));
        ResetChips();
        StartSuggestions(now);
        Resume(now);
    }

    void Suspend() {
        if (open_ && !suspended_) {
            suspended_ = true;
            panel_.Hide();
        }
    }

    void Resume(double now, bool activate = true) {
        if (open_ && suspended_) {
            suspended_ = false;
            openTime_ = now;
            Update(now);
            panel_.Show(activate);
            if (activate) {
                SetForegroundWindow(panel_.Hwnd());
                SetFocus(panel_.Hwnd());
            }
        }
    }

    void Close() {
        if (!open_) {
            return;
        }
        CancelChat();
        CancelSuggestions();
        if (browserJob_) {
            browserJob_->canceled = true;
            browserJob_.reset();
        }
        open_ = false;
        suspended_ = false;
        flashHit_ = -1;
        flyingThumb_ = -1;
        copiedHit_ = -1;
        if (GetCapture() == panel_.Hwnd()) {
            ReleaseCapture();
        }
        if (panel_.Visible()) {
            closing_ = true;
            closeStart_ = NowMs();
            closeX_ = panel_.X();
            closeY_ = panel_.Y();
            RequestTick();
        } else {
            panel_.Hide();
        }
        attachments_.clear();
        turns_.clear();
        chips_.clear();
        convoItems_.clear();
        answerLines_.clear();
        richActions_.clear();
        answerText_.clear();
        answerAnchor_ = answerCaret_ = 0;
        answerFocused_ = selectingAnswer_ = false;
        input_.clear();
        inputLayoutText_.clear();
        inputLines_.clear();
        caret_ = anchor_ = 0;
        caretRowHint_ = preferredInputX_ = -1;
        inputEnsureCaret_ = true;
        inputScroll_ = 0;
        scroll_ = 0;
        status_.clear();
        hover_ = pressed_ = kHitNone;
        OnCardClosed();
    }

    bool IsOpen() const { return open_; }
    // lv: where thumbnail `index` will rest on screen, and hide it until the
    // flight lands there.
    bool FlyInto(size_t index, double now, RECT& rect, float& radius) {
        if (!open_ || index >= thumbRects_.size()) return false;
        const RECT& rc = thumbRects_[index];
        rect = {windowPos_.x + rc.left, windowPos_.y + rc.top, windowPos_.x + rc.right,
                windowPos_.y + rc.bottom};
        radius = S(6);
        flyingThumb_ = static_cast<int>(index);
        flightEnd_ = now + kFlightMs;
        return true;
    }
    size_t AttachmentCount() const { return attachments_.size(); }
    void Landed() { flyingThumb_ = -1; }
    // lv: on screen (not waiting behind an app it handed a draft to).
    bool Shown() const { return open_ && !suspended_; }
    HWND PanelHwnd() const { return panel_.Hwnd(); }
    bool CanAddMore() const {
        return open_ && turns_.empty() && attachments_.size() < 3;
    }
    bool IsWaiting() const {
        return chipsLoading_ || (!turns_.empty() && turns_.back().streaming &&
                                 turns_.back().text.empty());
    }
    HWND Hwnd() const { return panel_.Hwnd(); }
    HWND UnderlayHwnd() const { return panel_.UnderlayHwnd(); }

    void OnSettingsChanged(double now) {
        if (!open_) {
            return;
        }
        Restyle();
        if (turns_.empty() && !chipsLoading_) {
            ResetChips();
        }
        Update(now);
    }

    bool Closing() const { return closing_; }

    double Tick(double now) {
        if (closing_) {
            const double k = std::clamp((now - closeStart_) / kCloseMs, 0.0, 1.0);
            if (k >= 1.0) {
                closing_ = false;
                panel_.Hide();
            } else {
                const double e = k * k * (3 - 2 * k);
                panel_.SetAlpha(static_cast<BYTE>((1 - e) * 255 + 0.5));
                panel_.SetUnderlayAlpha(static_cast<BYTE>((1 - e) * GlowBreath(now) * 255 + 0.5));
                panel_.Move(closeX_, closeY_ + static_cast<int>(e * S(6)));
                return 0;
            }
        }
        if (!open_ || suspended_) {
            return 1e9;
        }
        double next = 1e9;
        bool render = false;

        if (flyingThumb_ >= 0) {
            if (now >= flightEnd_) {
                flyingThumb_ = -1;
                render = true;
            } else {
                next = std::min(next, flightEnd_ - now);
            }
        }
        if (flashHit_ >= 0) {
            if (now - flashStart_ < kFlashMs || !FinishFlash(now)) {
                render = true;
                next = 0;
            } else if (!open_ || suspended_) {
                return 1e9;
            }
        }
        if (copiedHit_ >= 0) {
            if (now >= copiedUntil_) {
                copiedHit_ = -1;
                render = true;
            } else {
                next = std::min(next, copiedUntil_ - now);
            }
        }
        if (now - openTime_ < std::max(kAppearMs, CascadeEndMs()) + 20) {
            render = true;
            next = 0;
        }
        if (!status_.empty()) {
            if (now >= statusUntil_) {
                status_.clear();
                Update(now);
            } else {
                next = std::min(next, statusUntil_ - now);
            }
        }
        if (focused_ && !answerFocused_) {
            const double blink = std::max<double>(GetCaretBlinkTime(), 200);
            const double phase = fmod(now - caretStart_, blink * 2);
            const bool on = phase < blink;
            if (on != caretOn_) {
                caretOn_ = on;
                render = true;
            }
            next = std::min(next, blink - fmod(phase, blink) + 1);
        }
        if (chipsLoading_) {
            const double waited = now - suggestionsStart_;
            if ((chips_.empty() && waited > kSuggestionsPatienceMs) ||
                waited > kSuggestionsLimitMs) {
                Wh_Log(L"Suggestions took too long");
                CancelSuggestions();
                if (chips_.empty()) {
                    ResetChips();
                }
                Update(now);
            }
        }
        if (IsWaiting() || HasPendingOcr() ||
            (!turns_.empty() && turns_.back().streaming)) {
            render = true;
            next = std::min(next, 33.0);
        }
        panel_.SetUnderlayAlpha(static_cast<BYTE>(
            EaseOutCubic((now - openTime_) / kAppearMs) * GlowBreath(now) * 255.0f + 0.5f));
        next = std::min(next, 0.0);  // lv: the next vblank (was 60 Hz)
        if (selectingAnswer_ && (answerDragPoint_.y < convoRect_.top ||
                                answerDragPoint_.y >= convoRect_.bottom)) {
            ScrollBy(answerDragPoint_.y < convoRect_.top ? -SI(8) : SI(8));
            answerCaret_ = AnswerIndexAt(answerDragPoint_);
            render = true;
        }
        if (hover_ != kHitNone && hover_ <= kHitInput && !tooltipShown_) {
            const double wait = kTooltipDelayMs - (now - hoverStart_);
            if (wait <= 0) {
                tooltipShown_ = true;
                render = true;
            } else {
                next = std::min(next, wait);
            }
        }
        if (render) {
            Present(now);
        }
        return next;
    }

    void OnAiMessage(std::unique_ptr<AiMessage> message, double now) {
        if (!open_) {
            return;
        }
        if (message->requestId == chatId_ && chatId_ && !turns_.empty()) {
            CardTurn& turn = turns_.back();
            switch (message->event) {
                case AiEvent::Chunk:
                    turn.text += message->text;
                    break;
                case AiEvent::Done:
                    turn.streaming = false;
                    chatJob_.reset();
                    break;
                case AiEvent::Error:
                    turn.streaming = false;
                    turn.error = true;
                    if (turn.text.empty()) {
                        turn.text = message->text;
                    } else {
                        turn.errorText = message->text;
                    }
                    chatJob_.reset();
                    break;
                case AiEvent::Note:
                    SetStatus(message->text, now);
                    break;
                case AiEvent::Suggestions:
                    break;
            }
            convoDirty_ = true;
            Update(now);
        } else if (message->requestId == suggestionsId_ && suggestionsId_ &&
                   message->event == AiEvent::Suggestions) {
            if (turns_.empty()) {
                if (!message->suggestions.empty()) {
                    chips_.clear();
                    for (const std::wstring& suggestion : message->suggestions) {
                        chips_.push_back({suggestion, ChipAction::Ask});
                    }
                } else if (!message->partial) {
                    ResetChips();  // Nothing came back: the usual questions.
                }
            }
            if (!message->partial) {
                chipsLoading_ = false;
                suggestionsJob_.reset();
                suggestionsId_ = 0;
            }
            Update(now);
        }
    }

    void OnBrowserHandoff(std::unique_ptr<BrowserHandoffMessage> message, double now) {
        if (!open_ || !browserJob_ || message->id != browserJob_->id) return;
        browserJob_.reset();
        if (message->pasted) {
            Close();
        } else {
            SetStatus(message->status, now);
            Resume(now, false);  // Keep focus in Gemini or its upload dialog.
            Update(now);
        }
    }

    void OnOcrResult(uint32_t attachmentId, std::wstring text, double now) {
        bool found = false;
        for (Attachment& attachment : attachments_) {
            if (attachment.id == attachmentId) {
                attachment.ocrPending = false;
                attachment.ocrText = Trim(text);
                found = true;
            }
        }
        if (!found || !open_) {
            return;
        }
        if (turns_.empty() && !chipsLoading_ && !HasAiKey()) {
            ResetChips();  // Offers to copy the text.
        }
        Update(now);
    }

    static LRESULT CALLBACK WndProc(HWND hwnd,
                                    UINT message,
                                    WPARAM wParam,
                                    LPARAM lParam) {
        if (message == WM_NCCREATE) {
            auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        }
        auto* card =
            reinterpret_cast<AskCard*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (card) {
            LRESULT result = 0;
            if (card->HandleMessage(hwnd, message, wParam, lParam, result)) {
                return result;
            }
        }
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }

  private:
    static constexpr double kAppearMs = 220.0;
    static constexpr double kTooltipDelayMs = 0.0;  // lv: instant, like all pointer feedback.
    static constexpr double kSuggestionsPatienceMs = 8000.0;
    static constexpr double kSuggestionsLimitMs = 15000.0;

    enum Hit {
        kHitNone = 0,
        kHitClose,
        kHitCopy,
        kHitCopyText,
        kHitLens,
        kHitGemini,
        kHitClaude,
        kHitTranslate,
        kHitSave,
        kHitAdd,
        kHitSend,
        kHitInput,
        kHitConvo,
        kHitChip = 100,        // + chip index.
        kHitCopyAnswer = 200,  // + turn index.
        kHitRetryAnswer = 100000,  // + latest assistant turn index.
    };

    struct HitRect {
        RECT rect;
        int id;
    };

    struct PanelKey {
        int width = 0;
        int height = 0;
        bool dark = false;
        Backdrop material = Backdrop::None;
        int style = 0;
        int scale = 0;
        bool operator==(const PanelKey&) const = default;
    };

    struct ConvoItem {
        enum class Kind { UserBubble, Text, Thinking, CopyButton, Sparkle,
                          CodePanel, CodeCopyButton, RetryButton, QuoteBar, Rule, TableCell };
        Kind kind;
        RECT rect;  // In conversation coordinates.
        RECT textRect;
        std::wstring text;
        std::wstring bullet;
        HFONT font;
        Color color;
        int turn;
        bool code;
        std::vector<InlineSpan> spans = {};
        int align = -1;
        int hit = 0;
        bool header = false;
    };

    struct AnswerRun {
        size_t offset;
        size_t length;
        HFONT font;
        Color color;
        int style;
        std::wstring link;
        int top = 0;
        int height = 0;
        std::shared_ptr<MathLayout> math;
        std::shared_ptr<Image> fittedMath;
    };

    struct AnswerLine {
        RECT rect;  // Conversation coordinates, independent of scrolling.
        size_t start;
        size_t length;
        std::vector<int> extents;
        HFONT font;
        Color color;
        int turn;
        std::vector<AnswerRun> runs = {};
        RECT clip = {};
    };

    struct RichAction {
        RECT rect;
        std::wstring text;
        bool link;
    };

    float S(float v) const { return v * scale_; }
    int SI(float v) const { return static_cast<int>(lroundf(v * scale_)); }

    HFONT BodyFont() { return g_fonts.Get(SI(14), FW_NORMAL); }
    HFONT HeadingFont() { return g_fonts.Get(SI(15), FW_SEMIBOLD); }
    HFONT SmallFont() { return g_fonts.Get(SI(12), FW_NORMAL); }
    HFONT CodeFont() { return g_fonts.Get(SI(13), FW_NORMAL, true); }
    HFONT InputFont() {
        const HFONT font = g_fonts.Get(SI(14), FW_NORMAL);
        return HasCjk(input_.c_str(), input_.size()) ? g_fonts.Hinted(font) : font;
    }
    HFONT ChipFont() { return g_fonts.Get(SI(14), FW_NORMAL); }

    void Restyle() {
        palette_ = MakePalette(UseDarkTheme());
        panel_.Configure(palette_.dark);
        chromeKey_ = {};
        underlayKey_ = {};
        convoDirty_ = true;
    }

    void Attach(Attachment attachment) {
        attachment.id = ++g_lastAttachmentId;
        attachment.ocrPending =
            g_settings.ocr && StartOcr(g_messageWindow, attachment.id, attachment.image);
        attachments_.push_back(std::move(attachment));
    }

    bool HasPendingOcr() const {
        for (const Attachment& attachment : attachments_) {
            if (attachment.ocrPending) {
                return true;
            }
        }
        return false;
    }

    ////////////////////////////////////////////////////////////////////////
    // Actions

    void SetStatus(const std::wstring& text, double now) {
        status_ = text;
        statusUntil_ = now + 4500;
    }

    const Attachment* MainAttachment() const {
        return attachments_.empty() ? nullptr : &attachments_.front();
    }

    std::wstring CopyableText() const {
        std::wstring text;
        for (const Attachment& attachment : attachments_) {
            const std::wstring& part =
                attachment.text.empty() ? attachment.ocrText : attachment.text;
            if (!part.empty()) {
                if (!text.empty()) {
                    text += L"\n\n";
                }
                text += part;
            }
        }
        return text;
    }

    std::wstring ContextText() const {
        std::wstring text;
        auto add = [&](const std::wstring& part) {
            if (part.empty() || text.find(part) != std::wstring::npos) {
                return;
            }
            if (!text.empty()) {
                text += L"\n\n";
            }
            text += part;
        };
        for (const Attachment& attachment : attachments_) {
            add(attachment.text);
            add(attachment.ocrText);
        }
        if (text.size() > 8000) {
            text.resize(8000);
        }
        return text;
    }

    // lv: runs the flashed option. False while it has to wait (the text of
    // the picture is still being read).
    bool FinishFlash(double now) {
        const size_t index = static_cast<size_t>(flashHit_ - kHitChip);
        if (index >= chips_.size()) {
            flashHit_ = -1;
            return true;
        }
        const ChipAction action = chips_[index].action;
        // lv: an option for the app types its own request when the box is empty.
        const std::wstring question = BrowserQuestion().empty() ? chips_[index].prompt : BrowserQuestion();
        if (action == ChipAction::CopyText && CopyableText().empty() && HasPendingOcr() &&
            now - flashStart_ < 4000) {
            return false;
        }
        flashHit_ = -1;
        switch (action) {
            case ChipAction::AskInBrowser:
                AskInBrowser(now, question, kAssistantGemini);
                return true;  // Closes once the draft is in the app.
            case ChipAction::AskInClaude:
                AskInBrowser(now, question, kAssistantClaude);
                return true;
            case ChipAction::Lens:
                OpenLens(now);
                Close();
                return true;
            case ChipAction::CopyImage:
            case ChipAction::CopyText: {
                // lv: copies stay on the card: a check mark, no message.
                const Attachment* first = MainAttachment();
                const std::wstring text = CopyableText();
                const bool ok = action == ChipAction::CopyImage
                                    ? first && CopyImageToClipboard(panel_.Hwnd(), *first->image)
                                    : !text.empty() && CopyTextToClipboard(panel_.Hwnd(), text);
                if (ok) {
                    copiedHit_ = kHitChip + static_cast<int>(index);
                    copiedUntil_ = now + kCopiedMs;
                }
                Present(now);
                return true;
            }
            default:
                break;
        }
        return true;
    }

    void CopyImage(double now) {
        if (const Attachment* a = MainAttachment()) {
            SetStatus(CopyImageToClipboard(panel_.Hwnd(), *a->image)
                          ? Tr(Str::ImageCopied)
                          : Tr(Str::ImageCopyFailed),
                      now);
        }
    }

    void SaveImage(double now) {
        if (const Attachment* a = MainAttachment()) {
            std::wstring path;
            SetStatus(SaveScreenshot(*a->image, g_settings.screenshotFolder, path)
                          ? TrFormat(Str::ImageSaved, path)
                          : Tr(Str::ImageSaveFailed), now);
        }
    }

    void CopyText(double now) {
        const std::wstring text = CopyableText();
        if (text.empty()) {
            SetStatus(HasPendingOcr() ? Tr(Str::ReadingText)
                                      : Tr(Str::NoTextFound),
                      now);
            return;
        }
        SetStatus(CopyTextToClipboard(panel_.Hwnd(), text)
                      ? Tr(Str::TextCopied)
                      : Tr(Str::TextCopyFailed),
                  now);
    }

    void OpenLens(double now) {
        if (const Attachment* a = MainAttachment()) {
            CopyImageToClipboard(panel_.Hwnd(), *a->image);
            SearchWithLens(a->image, CutAtCharacter(BrowserDraftText(Trim(input_)), 500),
                           SelectedBrowser());
            SetStatus(Tr(Str::OpeningLens), now);
        }
    }

    std::wstring BrowserQuestion() const {
        const std::wstring typed = Trim(input_);
        if (!typed.empty()) {
            return typed;
        }
        for (size_t i = turns_.size(); i-- > 0;) {
            if (turns_[i].fromUser) {
                return Trim(turns_[i].text);
            }
        }
        return {};
    }

    void AskInBrowser(double now, const std::wstring& prompt, int assistant = -1) {
        // lv: Claude or Gemini, in its own app when it's installed.
        if (assistant < 0) assistant = g_lastAssistant.load();
        if (assistant != g_lastAssistant.load()) {
            g_lastAssistant = assistant;
            Wh_SetIntValue(L"lastAssistant", assistant);
        }
        const Attachment* first = MainAttachment();
        if (first && !CopyImageToClipboard(panel_.Hwnd(), *first->image)) {
            SetStatus(Tr(Str::ImageCopyRetry), now);
            return;
        }
        if (browserJob_) browserJob_->canceled = true;
        auto job = std::make_shared<BrowserHandoffJob>();
        job->id = ++g_lastRequestId;
        job->notify = g_messageWindow;
        job->clipboardSequence = GetClipboardSequenceNumber();
        job->prompt = prompt;
        for (const Attachment& attachment : attachments_) {
            job->images.push_back(attachment.image);
        }
        job->browser = AssistantTarget(assistant);
        browserJob_ = job;
        CancelSuggestions();
        const bool several = attachments_.size() > 1;
        if (StartBrowserHandoff(job)) {
            SetStatus(AssistantText(Tr(!first ? Str::OpeningGeminiText
                                       : several ? Str::OpeningGeminiMany
                                                 : Str::OpeningGeminiOne),
                                    assistant),
                      now);
            Suspend();  // Let the browser receive focus and the paste.
        } else {
            browserJob_.reset();
            OpenInBrowser(assistant == kAssistantClaude ? L"https://claude.ai/new"
                                                        : L"https://gemini.google.com/app",
                          SelectedBrowser());
            if (first) {
                SetStatus(Tr(Str::ClickBoxToAttach), now);
            }
        }
    }

    void ResetChips() {
        chips_.clear();
        if (attachments_.empty()) {
            return;
        }
        if (!HasAiKey()) {
            if (g_settings.appActions) {  // lv: options for the app the selection came from.
                const ChipAction assistant = g_lastAssistant.load() == kAssistantGemini ? ChipAction::AskInBrowser
                                                                                        : ChipAction::AskInClaude;
                for (auto& [label, prompt] : LvAppActions(g_lvSourceApp))
                    chips_.push_back({label, assistant, prompt});
            }
            chips_.push_back({Tr(Str::AskInClaude), ChipAction::AskInClaude});
            chips_.push_back({Tr(Str::AskInGemini), ChipAction::AskInBrowser});
            chips_.push_back({Tr(Str::SearchWithLens), ChipAction::Lens});
            if (!CopyableText().empty()) {
                chips_.push_back({Tr(Str::CopyText), ChipAction::CopyText});
            }
            chips_.push_back({Tr(Str::CopyImage), ChipAction::CopyImage});
        } else {
            chips_.push_back({Tr(Str::WhatIsThis), ChipAction::Ask});
            chips_.push_back({Tr(Str::ExplainThis), ChipAction::Ask});
            chips_.push_back({Tr(Str::SummarizeThis), ChipAction::Ask});
        }
    }

    void StartSuggestions(double now) {
        CancelSuggestions();
        if (!g_settings.suggestions || attachments_.empty()) {
            return;
        }
        auto job = NewAiJob(true);
        if (!job) {
            return;
        }
        for (const Attachment& attachment : attachments_) {
            job->images.push_back(attachment.image);
        }
        job->context = ToUtf8(ContextText());
        if (!UiIsEnglish()) {
            job->language = ToUtf8(CurrentLanguage()->english);
        }
        suggestionsJob_ = StartAiJob(job);
        if (suggestionsJob_) {
            suggestionsId_ = job->id;
            suggestionsStart_ = now;
            chipsLoading_ = true;
            chips_.clear();
        }
    }

    void CancelSuggestions() {
        if (suggestionsJob_) {
            suggestionsJob_->Cancel();
            suggestionsJob_.reset();
        }
        suggestionsId_ = 0;
        chipsLoading_ = false;
    }

    void CancelChat() {
        if (chatJob_) {
            chatJob_->Cancel();
            chatJob_.reset();
        }
        chatId_ = 0;
        if (!turns_.empty() && turns_.back().streaming) {
            turns_.back().streaming = false;
            turns_.back().error = true;
            if (turns_.back().text.empty()) {
                turns_.back().text = Tr(Str::Stopped);
            } else {
                turns_.back().errorText = Tr(Str::StoppedEarly);
            }
            convoDirty_ = true;
        }
    }

    bool IsGenerating() const {
        return !turns_.empty() && turns_.back().streaming;
    }

    void Retry(size_t turn, double now) {
        if (IsGenerating() || turn == 0 || turn + 1 != turns_.size() ||
            turns_[turn].fromUser || !turns_[turn - 1].fromUser || !HasAiKey()) {
            return;
        }
        const CardTurn question = turns_[turn - 1];
        turns_.resize(turn - 1);
        ClearAnswerSelection();
        Submit(question.text, now, true, question.prompt);
    }

    void Submit(std::wstring question, double now, bool keepInput = false,
                std::wstring prompt = {}) {
        question = Trim(question);
        if (question.empty() || !open_ || IsGenerating()) {
            return;
        }
        if (prompt.empty()) {
            prompt = question;
        }
        auto job = NewAiJob(false);
        if (!job) {
            AskInBrowser(now, prompt);
            Update(now);
            return;
        }
        CancelChat();
        CancelSuggestions();
        chips_.clear();

        for (const Attachment& attachment : attachments_) {
            job->images.push_back(attachment.image);
        }
        job->context = ToUtf8(ContextText());
        for (size_t i = 0; i + 1 < turns_.size(); i += 2) {
            if (turns_[i].fromUser && !turns_[i + 1].error) {
                job->history.push_back({true, ToUtf8(turns_[i].prompt.empty()
                                                       ? turns_[i].text : turns_[i].prompt)});
                job->history.push_back({false, ToUtf8(turns_[i + 1].text)});
            }
        }
        job->history.push_back({true, ToUtf8(prompt)});

        turns_.push_back({true, question, false, false, {}, prompt});
        turns_.push_back({false, L"", true, false});
        if (!keepInput) {
            input_.clear();
            caret_ = anchor_ = 0;
            inputScroll_ = 0;
        }
        stickToBottom_ = true;
        convoDirty_ = true;

        chatJob_ = StartAiJob(job);
        if (chatJob_) {
            chatId_ = job->id;
        } else {
            turns_.back().streaming = false;
            turns_.back().error = true;
            turns_.back().text = Tr(Str::RequestFailed);
        }
        Update(now);
    }

    void Translate(double now) {
        Submit(TrFormat(Str::TranslateTo, TranslationLanguageName()), now, true,
               TranslatePrompt(TranslationLanguage()));
    }

    void Activate(int hit, double now) {
        if (ActivateRichText(hit, now)) {
            Update(now);
            return;
        }
        if (hit >= kHitRetryAnswer) {
            Retry(static_cast<size_t>(hit - kHitRetryAnswer), now);
            return;
        }
        if (hit >= kHitCopyAnswer) {
            const size_t turn = static_cast<size_t>(hit - kHitCopyAnswer);
            if (turn < turns_.size()) {
                SetStatus(CopyTextToClipboard(panel_.Hwnd(), turns_[turn].text)
                              ? Tr(Str::AnswerCopied)
                              : Tr(Str::AnswerCopyFailed),
                          now);
            }
        } else if (hit >= kHitChip) {
            const size_t index = static_cast<size_t>(hit - kHitChip);
            if (index >= chips_.size()) {
                return;
            }
            const Chip chip = chips_[index];
            if (chip.action == ChipAction::Ask) {
                Submit(chip.label, now);
                return;
            }
            // lv: no status line: the option flashes, then it runs and the
            // card closes (see FinishFlash).
            if (flashHit_ < 0) {
                flashHit_ = hit;
                flashStart_ = now;
                Present(now);
                RequestTick();
            }
            return;
        } else {
            switch (hit) {
                case kHitClose:
                    Close();
                    return;
                case kHitCopy:
                    CopyImage(now);
                    break;
                case kHitSave:
                    SaveImage(now);
                    break;
                case kHitCopyText:
                    CopyText(now);
                    break;
                case kHitLens:
                    OpenLens(now);
                    break;
                case kHitGemini:
                    AskInBrowser(now, BrowserQuestion(), kAssistantGemini);
                    break;
                case kHitClaude:
                    AskInBrowser(now, BrowserQuestion(), kAssistantClaude);
                    break;
                case kHitTranslate:
                    Translate(now);
                    return;
                case kHitAdd:
                    if (CanAddMore()) {
                        BeginAddSelection();
                    }
                    return;
                case kHitSend:
                    if (IsGenerating()) {
                        CancelChat();
                        Update(now);
                    } else {
                        Submit(input_, now);
                    }
                    return;
                default:
                    return;
            }
        }
        Update(now);
    }

    ////////////////////////////////////////////////////////////////////////
    // Text input

    int InputLineHeight() {
        return std::max(1L, text_.Measure(InputFont(), L"Mg", 1, DT_SINGLELINE).cy);
    }

    void WrapInput(int width) {
        width = std::max(1, width);
        if (inputLayoutText_ == input_ && inputLayoutWidth_ == width &&
            inputLayoutFont_ == InputFont() && !inputLines_.empty()) {
            return;
        }
        caretRowHint_ = -1;
        inputEnsureCaret_ = true;
        inputLayoutText_ = input_;
        inputLayoutWidth_ = width;
        inputLayoutFont_ = InputFont();
        inputLines_ = text_.Wrap(InputFont(), input_, width);
        if (inputLines_.empty() || (!input_.empty() && input_.back() == L'\n')) {
            inputLines_.push_back({input_.size(), 0, {}});
        }
    }

    size_t InputRow(int index) const {
        if (index == caret_ && caretRowHint_ >= 0 &&
            static_cast<size_t>(caretRowHint_) < inputLines_.size()) {
            const WrappedTextLine& line = inputLines_[caretRowHint_];
            if (index >= static_cast<int>(line.start) &&
                index <= static_cast<int>(line.start + line.length)) {
                return static_cast<size_t>(caretRowHint_);
            }
        }
        size_t row = 0;
        while (row + 1 < inputLines_.size() &&
               inputLines_[row + 1].start <= static_cast<size_t>(index)) {
            row++;
        }
        return row;
    }

    int InputX(const WrappedTextLine& line, int index) const {
        const size_t offset = static_cast<size_t>(std::clamp(
            index - static_cast<int>(line.start), 0, static_cast<int>(line.length)));
        return offset ? line.extents[offset - 1] : 0;
    }

    POINT InputCaretPoint() {
        const size_t row = InputRow(caret_);
        return {inputText_.left + InputX(inputLines_[row], caret_),
                inputText_.top + static_cast<int>(row) * InputLineHeight() - inputScroll_};
    }

    int PrevChar(int i) const {
        int previous = 0;
        for (int p = 0; p < i;) {
            previous = p;
            p += static_cast<int>(CharLength(input_.c_str() + p, input_.size() - p));
        }
        return previous;
    }

    int NextChar(int i) const {
        const int size = static_cast<int>(input_.size());
        return i >= size ? size : i + static_cast<int>(CharLength(input_.c_str() + i, size - i));
    }

    int PrevWord(int i) const {
        while (i > 0 && iswspace(input_[i - 1])) {
            i--;
        }
        while (i > 0 && !iswspace(input_[i - 1])) {
            i--;
        }
        return i;
    }

    int NextWord(int i) const {
        const int size = static_cast<int>(input_.size());
        while (i < size && !iswspace(input_[i])) {
            i++;
        }
        while (i < size && iswspace(input_[i])) {
            i++;
        }
        return i;
    }

    void DeleteSelection() {
        caretRowHint_ = -1;
        preferredInputX_ = -1;
        inputEnsureCaret_ = true;
        if (anchor_ != caret_) {
            const int a = std::min(anchor_, caret_);
            const int b = std::max(anchor_, caret_);
            input_.erase(a, b - a);
            caret_ = anchor_ = a;
        }
    }

    void InsertText(std::wstring text) {
        std::wstring normalized;
        normalized.reserve(text.size());
        for (size_t i = 0; i < text.size(); i++) {
            if (text[i] == L'\r') {
                normalized += L'\n';
                if (i + 1 < text.size() && text[i + 1] == L'\n') i++;
            } else if (text[i] == L'\t') {
                normalized += L"    ";
            } else if (text[i] == L'\n' || text[i] >= L' ') {
                normalized += text[i];
            }
        }
        text = std::move(normalized);
        DeleteSelection();
        const size_t room = input_.size() < 4000 ? 4000 - input_.size() : 0;
        if (text.size() > room) {
            text.resize(room);
            if (!text.empty() && IS_HIGH_SURROGATE(text.back())) text.pop_back();
        }
        input_.insert(caret_, text);
        caret_ += static_cast<int>(text.size());
        anchor_ = caret_;
    }

    void MoveCaret(int position, bool extend, int rowHint = -1) {
        caretRowHint_ = rowHint;
        preferredInputX_ = -1;
        inputEnsureCaret_ = true;
        caret_ = std::clamp(position, 0, static_cast<int>(input_.size()));
        if (!extend) {
            anchor_ = caret_;
        }
    }

    int InputIndexOnRow(size_t row, int x) const {
        const WrappedTextLine& line = inputLines_[row];
        int previous = 0;
        for (size_t i = 0; i < line.length;) {
            const size_t next = i + CharLength(input_.c_str() + line.start + i, line.length - i);
            const int width = line.extents[next - 1];
            if (x < (previous + width) / 2) return static_cast<int>(line.start + i);
            previous = width;
            i = next;
        }
        return static_cast<int>(line.start + line.length);
    }

    int InputRowAt(POINT pt) {
        return std::clamp(
            static_cast<int>(pt.y - inputText_.top + inputScroll_) / InputLineHeight(),
            0, static_cast<int>(inputLines_.size()) - 1);
    }

    int InputIndexAt(POINT pt) {
        return InputIndexOnRow(static_cast<size_t>(InputRowAt(pt)), pt.x - inputText_.left);
    }

    void ScrollInputBy(int delta) {
        const int maxScroll = std::max(0, static_cast<int>(inputLines_.size()) * InputLineHeight() -
                                         static_cast<int>(inputText_.bottom - inputText_.top));
        inputScroll_ = std::clamp(inputScroll_ + delta, 0, maxScroll);
        inputEnsureCaret_ = false;
    }

    bool HandleKey(WPARAM key, double now) {
        const bool ctrl = GetKeyState(VK_CONTROL) & 0x8000;
        const bool shift = GetKeyState(VK_SHIFT) & 0x8000;
        // lv: with no question box, the keys pick an option: arrows or Tab
        // move, Enter or Space picks, 1-9 pick directly.
        if (inputRect_.right <= inputRect_.left && !chips_.empty() && !answerFocused_) {
            const int count = static_cast<int>(chips_.size());
            const int current = hover_ >= kHitChip && hover_ < kHitChip + count ? hover_ - kHitChip : -1;
            if (key == VK_DOWN || key == VK_UP || key == VK_TAB) {
                const bool back = key == VK_UP || (key == VK_TAB && shift);
                const int nextIndex = current < 0 ? (back ? count - 1 : 0)
                                                  : (current + (back ? count - 1 : 1)) % count;
                SetHover(kHitChip + nextIndex, now);
                return true;
            }
            if ((key == VK_RETURN || key == VK_SPACE) && current >= 0) {
                Activate(kHitChip + current, now);
                return true;
            }
            if (key >= '1' && key <= '9' && static_cast<int>(key - '1') < count && !ctrl) {
                Activate(kHitChip + static_cast<int>(key - '1'), now);
                return true;
            }
        }
        if (answerFocused_) {
            if (ctrl && key == 'A') {
                answerAnchor_ = 0;
                answerCaret_ = answerText_.size();
                Present(now);
                return true;
            }
            if (ctrl && (key == 'C' || key == 'X')) {
                CopyAnswerSelection(now);
                return true;
            }
            if (key == VK_ESCAPE) {
                Close();
                return true;
            }
            if (key == VK_UP || key == VK_DOWN || key == VK_PRIOR || key == VK_NEXT) {
                const int step = key == VK_UP || key == VK_DOWN ? SI(48)
                    : std::max(SI(48), static_cast<int>(convoRect_.bottom - convoRect_.top) - SI(40));
                ScrollBy(key == VK_UP || key == VK_PRIOR ? -step : step);
                Present(now);
                return true;
            }
            if (key == VK_LEFT || key == VK_RIGHT || key == VK_HOME || key == VK_END) {
                const size_t size = answerText_.size();
                if (!shift && answerAnchor_ != answerCaret_ && (key == VK_LEFT || key == VK_RIGHT)) {
                    answerCaret_ = key == VK_LEFT ? std::min(answerAnchor_, answerCaret_)
                                                  : std::max(answerAnchor_, answerCaret_);
                } else if (key == VK_HOME) {
                    answerCaret_ = 0;
                } else if (key == VK_END) {
                    answerCaret_ = size;
                } else if (key == VK_LEFT && answerCaret_ > 0) {
                    answerCaret_--;
                    if (answerCaret_ > 0 && IS_LOW_SURROGATE(answerText_[answerCaret_])) {
                        answerCaret_--;
                    }
                } else if (key == VK_RIGHT && answerCaret_ < size) {
                    answerCaret_++;
                    if (answerCaret_ < size && IS_LOW_SURROGATE(answerText_[answerCaret_])) {
                        answerCaret_++;
                    }
                }
                if (!shift) {
                    answerAnchor_ = answerCaret_;
                }
                Present(now);
                return true;
            }
            if (key == VK_RETURN || (ctrl && key == 'V')) {
                ClearAnswerSelection();
            } else {
                return false;
            }
        }
        switch (key) {
            case VK_ESCAPE:
                Close();
                return true;
            case VK_RETURN:
                if (shift) {
                    InsertText(L"\n");
                    break;
                }
                Submit(input_, now);
                return true;
            case VK_LEFT:
                if (!shift && anchor_ != caret_) {
                    MoveCaret(std::min(anchor_, caret_), false);
                } else {
                    MoveCaret(ctrl ? PrevWord(caret_) : PrevChar(caret_), shift);
                }
                break;
            case VK_RIGHT:
                if (!shift && anchor_ != caret_) {
                    MoveCaret(std::max(anchor_, caret_), false);
                } else {
                    MoveCaret(ctrl ? NextWord(caret_) : NextChar(caret_), shift);
                }
                break;
            case VK_HOME:
                MoveCaret(ctrl ? 0 : static_cast<int>(inputLines_[InputRow(caret_)].start),
                          shift, ctrl ? -1 : static_cast<int>(InputRow(caret_)));
                break;
            case VK_END: {
                const WrappedTextLine& line = inputLines_[InputRow(caret_)];
                MoveCaret(ctrl ? static_cast<int>(input_.size())
                               : static_cast<int>(line.start + line.length), shift,
                          ctrl ? -1 : static_cast<int>(InputRow(caret_)));
                break;
            }
            case VK_BACK:
                if (anchor_ == caret_) {
                    anchor_ = ctrl ? PrevWord(caret_) : PrevChar(caret_);
                }
                DeleteSelection();
                break;
            case VK_DELETE:
                if (anchor_ == caret_) {
                    anchor_ = ctrl ? NextWord(caret_) : NextChar(caret_);
                }
                DeleteSelection();
                break;
            case VK_UP:
            case VK_DOWN: {
                const size_t row = InputRow(caret_);
                const int target = std::clamp(static_cast<int>(row) + (key == VK_UP ? -1 : 1),
                                             0, static_cast<int>(inputLines_.size()) - 1);
                const int x = preferredInputX_ >= 0 ? preferredInputX_
                                                    : InputX(inputLines_[row], caret_);
                MoveCaret(InputIndexOnRow(static_cast<size_t>(target), x), shift, target);
                preferredInputX_ = x;
                break;
            }
            case VK_PRIOR:
            case VK_NEXT: {
                const int page = std::max(SI(48), static_cast<int>(convoRect_.bottom - convoRect_.top) - SI(40));
                ScrollBy(key == VK_PRIOR ? -page : page);
                Present(now);
                return true;
            }
            case 'A':
                if (!ctrl) {
                    return false;
                }
                anchor_ = 0;
                caret_ = static_cast<int>(input_.size());
                break;
            case 'C':
            case 'X':
                if (!ctrl) {
                    return false;
                }
                if (anchor_ != caret_) {
                    const int a = std::min(anchor_, caret_);
                    const int b = std::max(anchor_, caret_);
                    CopyTextToClipboard(panel_.Hwnd(), input_.substr(a, b - a));
                    if (key == 'X') {
                        DeleteSelection();
                    }
                }
                break;
            case 'V':
                if (!ctrl) {
                    return false;
                }
                InsertText(ReadClipboardText(panel_.Hwnd()));
                break;
            default:
                return false;
        }
        inputEnsureCaret_ = true;
        caretStart_ = now;
        caretOn_ = true;
        Update(now);
        return true;
    }

    void ScrollBy(int delta) {
        const int viewport = convoRect_.bottom - convoRect_.top;
        const int maxScroll = std::max(0, contentHeight_ - viewport);
        scroll_ = std::clamp(scroll_ + delta, 0, maxScroll);
        stickToBottom_ = !answerFocused_ && scroll_ >= maxScroll;
        UpdateCopyHits();
    }

    void ClearAnswerSelection() {
        answerFocused_ = selectingAnswer_ = false;
        answerAnchor_ = answerCaret_ = 0;
    }

    void CopyAnswerSelection(double now) {
        const size_t a = std::min(answerAnchor_, answerCaret_);
        const size_t b = std::max(answerAnchor_, answerCaret_);
        if (a < b && b <= answerText_.size()) {
            SetStatus(CopyTextToClipboard(panel_.Hwnd(), answerText_.substr(a, b - a))
                          ? Tr(Str::TextCopied) : Tr(Str::TextCopyFailed), now);
            Update(now);
        }
    }

    size_t AnswerIndexAt(POINT pt) const {
        if (answerLines_.empty()) {
            return 0;
        }
        const int y = pt.y - convoRect_.top + scroll_;
        const int x = pt.x - convoRect_.left;
        const AnswerLine* nearest = &answerLines_.front();
        int best = INT_MAX;
        for (const AnswerLine& line : answerLines_) {
            const int vertical = y < line.rect.top ? line.rect.top - y
                               : y >= line.rect.bottom ? y - line.rect.bottom + 1 : 0;
            const int horizontal = x < line.rect.left ? line.rect.left - x
                                 : x > line.rect.right ? x - line.rect.right : 0;
            const int gap = vertical * std::max(1, convoWidth_) + horizontal;
            if (gap < best) {
                nearest = &line;
                best = gap;
            }
        }
        int previous = 0;
        for (size_t i = 0; i < nearest->length;) {
            const size_t next =
                i + CharLength(answerText_.c_str() + nearest->start + i, nearest->length - i);
            const int end = nearest->extents[next - 1];
            if (x - nearest->rect.left < (previous + end) / 2) {
                return nearest->start + i;
            }
            previous = end;
            i = next;
        }
        return nearest->start + nearest->length;
    }

    void SelectAnswerAt(POINT pt, bool extend, bool word) {
        answerFocused_ = true;
        stickToBottom_ = false;
        answerCaret_ = AnswerIndexAt(pt);
        if (!extend) {
            answerAnchor_ = answerCaret_;
        }
        if (word && !answerText_.empty()) {
            size_t start = std::min(answerCaret_, answerText_.size() - 1);
            size_t end = start;
            while (start > 0 && !iswspace(answerText_[start - 1])) {
                start--;
            }
            while (end < answerText_.size() && !iswspace(answerText_[end])) {
                end++;
            }
            answerAnchor_ = start;
            answerCaret_ = end;
        }
    }


    ////////////////////////////////////////////////////////////////////////
    // Layout

    static constexpr int kHitRich = 200000;

    HFONT SpanFont(HFONT base, int style, bool code) {
        LOGFONTW info{};
        GetObjectW(base, sizeof(info), &info);
        return g_fonts.Get(std::max(6, static_cast<int>(std::abs(info.lfHeight))),
                           style & InlineBold ? FW_BOLD : info.lfWeight,
                           code || (style & InlineCode), style & InlineItalic);
    }

    ConvoItem RichItem(const std::wstring& source, RECT rc, HFONT font,
                       Color color, int turn, bool literal = false, bool displayMath = false) {
        ConvoItem item{ConvoItem::Kind::Text, rc, rc, L"", L"", font, color, turn, literal};
        item.spans = displayMath ? std::vector<InlineSpan>{{source, 0, L"", source, true}}
                     : literal ? std::vector<InlineSpan>{{source, 0, L""}}
                               : ParseInlineMarkdown(source);
        LOGFONTW info{};
        GetObjectW(font, sizeof(info), &info);
        const int available = std::max(1L, rc.right - rc.left);
        for (InlineSpan& span : item.spans) {
            if (!span.math.empty()) {
                int px = std::max(7, static_cast<int>(std::abs(info.lfHeight))) + (span.displayMath ? SI(2) : 0);
                MathLayout formula = LayoutMath(span.math, px, text_, span.displayMath);
                while (formula.width > available && px > 7) {
                    px = std::max(7, px - std::max(1, px / 8));
                    formula = LayoutMath(span.math, px, text_, span.displayMath);
                }
                span.text = formula.plain.empty() ? span.math : formula.plain;
                bool ready = true;
                if (formula.width > available) {
                    Surface raster;
                    if (static_cast<uint64_t>(formula.width) * formula.height <= 16 * 1024 * 1024 &&
                        raster.Resize(formula.width, formula.height)) {
                        DrawMath(raster, text_, formula, 0, 0, kWhite,
                                 {0, 0, formula.width, formula.height});
                        Image image;
                        image.width = formula.width;
                        image.height = formula.height;
                        for (int row = 0; row < image.height; row++) {
                            image.pixels.insert(image.pixels.end(), raster.Row(row), raster.Row(row) + image.width);
                        }
                        const int longest = std::max(image.width, image.height);
                        const int maxSide = std::max(1, static_cast<int>(int64_t(available) * longest / image.width));
                        span.fittedMath = std::make_shared<Image>(DownscaleImage(image, maxSide));
                        formula.baseline = static_cast<int>(int64_t(formula.baseline) * span.fittedMath->height / formula.height);
                        formula.width = span.fittedMath->width;
                        formula.height = span.fittedMath->height;
                    } else {
                        span.text = span.math;  // Keep all source visible if a formula cannot be rasterized.
                        ready = false;
                    }
                }
                if (ready) span.formula = std::make_shared<MathLayout>(std::move(formula));
            }
            item.text += span.text;
        }
        return item;
    }

    std::vector<AnswerLine> WrapRichText(const ConvoItem& item) {
        struct Unit {
            size_t start, length, span;
            int width, height, baseline;
            HFONT font;
            Color color;
            int style;
            std::wstring link;
            std::shared_ptr<MathLayout> math;
            std::shared_ptr<Image> fittedMath;
            bool newline, space, display;
        };
        std::vector<Unit> units;
        size_t offset = 0;
        const auto spans = item.spans.empty()
            ? std::vector<InlineSpan>{{item.text, 0, L""}} : item.spans;
        const int available = std::max(1L, item.textRect.right - item.textRect.left);
        const int padding = SI(3);
        for (size_t spanIndex = 0; spanIndex < spans.size(); spanIndex++) {
            const InlineSpan& span = spans[spanIndex];
            HFONT font = SpanFont(item.font, span.style, item.code);
            if (HasCjk(span.text.c_str(), span.text.size())) font = g_fonts.Hinted(font);
            const Color color = span.link.empty() ? item.color : palette_.accent;
            if (span.formula) {
                units.push_back({offset, span.text.size(), spanIndex, span.formula->width,
                    span.formula->height, span.formula->baseline, font, color, span.style,
                    span.link, span.formula, span.fittedMath, false, false, span.displayMath});
            } else {
                TEXTMETRICW metrics{};
                if (HDC dc = CreateCompatibleDC(nullptr)) {
                    HGDIOBJ old = SelectObject(dc, font);
                    GetTextMetricsW(dc, &metrics);
                    SelectObject(dc, old);
                    DeleteDC(dc);
                }
                const int height = metrics.tmHeight > 0 ? metrics.tmHeight
                    : text_.Measure(font, L"Mg", 1, DT_SINGLELINE).cy;
                const int baseline = metrics.tmAscent > 0 ? metrics.tmAscent : height * 4 / 5;
                std::vector<int> extents;
                text_.Extents(font, span.text, extents);
                for (size_t p = 0; p < span.text.size();) {
                    const size_t length = CharLength(span.text.c_str() + p, span.text.size() - p);
                    const bool newline = span.text[p] == L'\n';
                    const int width = newline ? 0 : std::max(0, extents[p + length - 1] - (p ? extents[p - 1] : 0));
                    units.push_back({offset + p, length, spanIndex, width, height, baseline,
                        font, color, span.style, span.link, {}, {}, newline,
                        !newline && iswspace(span.text[p]) != 0, false});
                    p += length;
                }
            }
            offset += span.text.size();
        }
        std::vector<AnswerLine> lines;
        const int defaultHeight = text_.Measure(item.font, L"Mg", 1, DT_SINGLELINE).cy;
        int y = item.textRect.top;
        size_t first = 0;
        do {
            size_t last = first;
            size_t breakAt = first;
            int width = 0;
            const bool display = first < units.size() && units[first].display;
            while (last < units.size() && !units[last].newline) {
                if (last > first && (display || units[last].display)) break;
                if (width + units[last].width > available && last > first) {
                    if (breakAt > first) last = breakAt;
                    break;
                }
                width += units[last].width;
                last++;
                if (units[last - 1].space) breakAt = last;
                if (display) break;
            }
            int ascent = 0;
            int descent = 0;
            width = 0;
            for (size_t p = first; p < last; p++) {
                width += units[p].width;
                ascent = std::max(ascent, units[p].baseline);
                descent = std::max(descent, units[p].height - units[p].baseline);
            }
            const int extra = display ? SI(8) : padding;
            const int height = std::max(defaultHeight, ascent + descent) + extra;
            const int inset = display ? extra / 2 : 0;
            int left = item.textRect.left;
            if (display || item.align == 0) left += std::max(0, available - width) / 2;
            else if (item.align == 1) left += std::max(0, available - width);
            const size_t start = first < units.size() ? units[first].start : item.text.size();
            const size_t end = last > first ? units[last - 1].start + units[last - 1].length : start;
            AnswerLine line{{left, y, left + width, y + height}, start, end - start,
                            {}, item.font, item.color, item.turn};
            line.clip = {item.textRect.left, y, item.textRect.right, y + height};
            int x = 0;
            size_t previousSpan = static_cast<size_t>(-1);
            for (size_t p = first; p < last; p++) {
                const Unit& unit = units[p];
                for (size_t c = 0; c < unit.length; c++) {
                    line.extents.push_back(x + static_cast<int>(unit.width * (c + 1) / unit.length));
                }
                const int top = inset + ascent - unit.baseline;
                if (!unit.math && previousSpan == unit.span && !line.runs.empty() &&
                    !line.runs.back().math) {
                    line.runs.back().length += unit.length;
                } else {
                    AnswerRun run{unit.start - start, unit.length, unit.font, unit.color,
                                  unit.style, unit.link};
                    run.top = top;
                    run.height = unit.height;
                    run.math = unit.math;
                    run.fittedMath = unit.fittedMath;
                    line.runs.push_back(std::move(run));
                }
                previousSpan = unit.span;
                x += unit.width;
            }
            lines.push_back(std::move(line));
            y += height;
            first = last;
            if (first < units.size() && units[first].newline) first++;
        } while (first < units.size());
        return lines;
    }

    int RichHeight(const ConvoItem& item) {
        const auto lines = WrapRichText(item);
        return lines.empty() ? 0 : lines.back().rect.bottom - item.textRect.top;
    }

    int AddRichAction(const RECT& rect, const std::wstring& value, bool link) {
        richActions_.push_back({rect, value, link});
        return kHitRich + static_cast<int>(richActions_.size()) - 1;
    }

    bool ActivateRichText(int hit, double now) {
        if (hit < kHitRich) return false;
        const size_t index = static_cast<size_t>(hit - kHitRich);
        if (index < richActions_.size()) {
            const RichAction action = richActions_[index];
            if (action.link) {
                if (IsSafeResponseLink(action.text)) OpenInBrowser(action.text, SelectedBrowser());
            } else {
                SetStatus(CopyTextToClipboard(panel_.Hwnd(), action.text)
                              ? Tr(Str::TextCopied) : Tr(Str::TextCopyFailed), now);
            }
        }
        return true;
    }

    void LayoutConversation() {
        convoItems_.clear();
        richActions_.clear();
        const int width = convoWidth_;
        const int textLeft = SI(26);
        int y = 0;
        for (size_t t = 0; t < turns_.size(); t++) {
            const CardTurn& turn = turns_[t];
            const int turnIndex = static_cast<int>(t);
            if (turn.fromUser) {
                HFONT font = BodyFont();
                const int maxWidth = static_cast<int>(width * 0.82f) - SI(24);
                const SIZE size = text_.Measure(font, turn.text, maxWidth, DT_WORDBREAK);
                const int bubbleWidth = std::min(maxWidth, static_cast<int>(size.cx) + SI(3)) + SI(24);
                const int bubbleHeight = size.cy + SI(16);
                convoItems_.push_back({ConvoItem::Kind::UserBubble,
                    {width - bubbleWidth, y, width, y + bubbleHeight},
                    {width - bubbleWidth + SI(12), y + SI(8), width - SI(12), y + SI(8) + size.cy},
                    turn.text, L"", font, palette_.text, turnIndex, false});
                y += bubbleHeight + SI(14);
                continue;
            }
            convoItems_.push_back({ConvoItem::Kind::Sparkle,
                {0, y + SI(1), SI(18), y + SI(19)}, {}, L"", L"", nullptr,
                palette_.text, turnIndex, false});
            if (turn.streaming && turn.text.empty()) {
                const RECT rc{textLeft, y - SI(1), width, y + SI(21)};
                convoItems_.push_back({ConvoItem::Kind::Thinking, rc, rc, Tr(Str::Thinking),
                    L"", BodyFont(), palette_.secondary, turnIndex, false});
                y += SI(34);
                continue;
            }
            if (turn.error && turn.errorText.empty()) {
                ConvoItem item = RichItem(turn.text, {textLeft, y, width, y},
                                          BodyFont(), palette_.error, turnIndex, true);
                const int height = RichHeight(item);
                item.rect.bottom = item.textRect.bottom = y + height;
                convoItems_.push_back(std::move(item));
                y += height;
            } else {
                bool first = true;
                int previousQuoteDepth = 0;
                int previousQuoteEnd = y;
                for (const TextBlock& block : ParseMarkdown(turn.text)) {
                    if (!first) y += block.kind == TextBlock::Kind::Heading ? SI(10) : SI(7);
                    first = false;
                    const int depth = std::min(4, block.quoteDepth);
                    const int blockLeft = textLeft + SI(depth * 12);
                    const int quoteTop = y;
                    auto finishQuote = [&] {
                        for (int level = 0; level < depth; level++) {
                            const int x = textLeft + SI(2 + level * 12);
                            const int top = level < previousQuoteDepth ? previousQuoteEnd : quoteTop;
                            convoItems_.push_back({ConvoItem::Kind::QuoteBar,
                                {x, top, x + std::max(1, SI(2)), y}, {}, L"", L"", nullptr,
                                WithAlpha(palette_.text, 0.30f), turnIndex, false});
                        }
                        previousQuoteDepth = depth;
                        previousQuoteEnd = y;
                    };
                    if (block.kind == TextBlock::Kind::Rule) {
                        convoItems_.push_back({ConvoItem::Kind::Rule,
                            {blockLeft, y + SI(5), width, y + SI(6)}, {}, L"", L"", nullptr,
                            WithAlpha(palette_.text, 0.25f), turnIndex, false});
                        y += SI(12);
                        finishQuote();
                        continue;
                    }
                    if (block.kind == TextBlock::Kind::Table) {
                        const size_t columns = block.align.size();
                        const int tableWidth = width - blockLeft;
                        std::vector<int> edges{ blockLeft };
                        // Every cell remains visible; long content wraps within its column.
                        for (size_t c = 1; c <= columns; c++)
                            edges.push_back(blockLeft + static_cast<int>(c * tableWidth / columns));
                        for (size_t row = 0; row < block.rows.size(); row++) {
                            std::vector<ConvoItem> cells;
                            int height = SI(28);
                            for (size_t c = 0; c < columns; c++) {
                                ConvoItem cell = RichItem(block.rows[row][c],
                                    {edges[c] + SI(6), y + SI(5), edges[c + 1] - SI(6), y},
                                    row == 0 ? g_fonts.Get(SI(13), FW_BOLD) : g_fonts.Get(SI(13), FW_NORMAL),
                                    palette_.text, turnIndex);
                                cell.kind = ConvoItem::Kind::TableCell;
                                cell.align = block.align[c];
                                cell.header = row == 0;
                                height = std::max(height, RichHeight(cell) + SI(10));
                                cell.rect = {edges[c], y, edges[c + 1], y};
                                cells.push_back(std::move(cell));
                            }
                            for (ConvoItem& cell : cells) {
                                cell.rect.bottom = y + height;
                                cell.textRect.bottom = y + height - SI(5);
                                convoItems_.push_back(std::move(cell));
                            }
                            y += height;
                        }
                        finishQuote();
                        continue;
                    }
                    if (block.kind == TextBlock::Kind::Math) {
                        std::wstring source = block.text;
                        if (Lowercase(block.language) == L"chem" || Lowercase(block.language) == L"mhchem") {
                            source = L"\\ce{" + source + L"}";
                        }
                        ConvoItem formula = RichItem(source, {blockLeft, y, width, y},
                            BodyFont(), palette_.text, turnIndex, false, true);
                        const int height = RichHeight(formula);
                        formula.rect.bottom = formula.textRect.bottom = y + height;
                        convoItems_.push_back(std::move(formula));
                        y += height;
                        finishQuote();
                        continue;
                    }
                    if (block.kind == TextBlock::Kind::Code) {
                        std::wstring display;
                        int column = 0;
                        for (wchar_t c : block.text) {
                            if (c == L'\t') {
                                const int spaces = 4 - column % 4;
                                display.append(spaces, L' ');
                                column += spaces;
                            } else {
                                display += c;
                                column = c == L'\n' ? 0 : column + 1;
                            }
                        }
                        if (!display.empty() && display.back() == L'\n') display.pop_back();
                        ConvoItem code = RichItem(display,
                            {blockLeft + SI(10), y + SI(32), width - SI(10), y},
                            CodeFont(), palette_.text, turnIndex, true);
                        const int height = RichHeight(code);
                        const int bottom = y + SI(40) + height;
                        const RECT panel{blockLeft, y, width, bottom};
                        convoItems_.push_back({ConvoItem::Kind::CodePanel, panel,
                            {blockLeft + SI(10), y, width - SI(84), y + SI(28)}, block.language,
                            L"", SmallFont(), palette_.secondary, turnIndex, true});
                        const std::wstring label = Tr(Str::Copy);
                        const int buttonWidth = std::min(width - blockLeft - SI(12),
                            std::max(SI(64), text_.Width(SmallFont(), label.c_str(), static_cast<int>(label.size())) + SI(40)));
                        const RECT button{width - buttonWidth - SI(4), y + SI(2), width - SI(4), y + SI(28)};
                        ConvoItem copy{ConvoItem::Kind::CodeCopyButton, button, {}, label,
                            L"", SmallFont(), palette_.secondary, turnIndex, false};
                        copy.hit = AddRichAction(button, block.text, false);
                        convoItems_.push_back(std::move(copy));
                        code.rect.bottom = code.textRect.bottom = code.textRect.top + height;
                        convoItems_.push_back(std::move(code));
                        y = bottom;
                        finishQuote();
                        continue;
                    }
                    HFONT font = block.kind == TextBlock::Kind::Heading
                        ? g_fonts.Get(SI(block.level == 1 ? 19 : block.level == 2 ? 17 : 15), FW_SEMIBOLD)
                        : BodyFont();
                    int left = blockLeft;
                    if (block.kind == TextBlock::Kind::Bullet) left += SI(20 + block.level * 12);
                    ConvoItem item = RichItem(block.text, {left, y, width, y}, font,
                        block.kind == TextBlock::Kind::Quote ? palette_.secondary : palette_.text, turnIndex);
                    const int height = RichHeight(item);
                    item.rect = {block.kind == TextBlock::Kind::Bullet ? left - SI(20) : left, y, width, y + height};
                    item.textRect.bottom = y + height;
                    item.bullet = block.bullet;
                    convoItems_.push_back(std::move(item));
                    y += height;
                    finishQuote();
                }
            }
            y += SI(8);
            if (turn.error && !turn.errorText.empty()) {
                ConvoItem item = RichItem(turn.errorText, {textLeft, y, width, y},
                    BodyFont(), palette_.error, turnIndex, true);
                const int height = RichHeight(item);
                item.rect.bottom = item.textRect.bottom = y + height;
                convoItems_.push_back(std::move(item));
                y += height + SI(8);
            }
            const std::wstring copyLabel = Tr(Str::Copy);
            const int copyWidth = std::max(SI(72), SI(32) +
                text_.Width(SmallFont(), copyLabel.c_str(), static_cast<int>(copyLabel.size())) + SI(10));
            convoItems_.push_back({ConvoItem::Kind::CopyButton,
                {textLeft - SI(8), y, textLeft - SI(8) + copyWidth, y + SI(28)}, {}, copyLabel,
                L"", SmallFont(), palette_.secondary, turnIndex, false});
            if (!turn.streaming && t + 1 == turns_.size()) {
                const std::wstring label = Tr(Str::Retry);
                const int retryWidth = SI(32) + text_.Width(SmallFont(), label.c_str(),
                    static_cast<int>(label.size())) + SI(10);
                const int x = textLeft + copyWidth;
                convoItems_.push_back({ConvoItem::Kind::RetryButton,
                    {x, y, std::min(width, x + retryWidth), y + SI(28)}, {}, label,
                    L"", SmallFont(), palette_.secondary, turnIndex, false});
            }
            y += SI(42);
        }
        contentHeight_ = std::max(0, y - SI(14));
        BuildAnswerLines();
    }

    void BuildAnswerLines() {
        answerLines_.clear();
        answerText_.clear();
        const ConvoItem* previous = nullptr;
        for (const ConvoItem& item : convoItems_) {
            if (item.kind != ConvoItem::Kind::Text && item.kind != ConvoItem::Kind::TableCell) continue;
            if (!answerText_.empty()) {
                if (item.kind == ConvoItem::Kind::TableCell && previous &&
                    previous->kind == ConvoItem::Kind::TableCell) {
                    answerText_ += previous->rect.top == item.rect.top ? L"\t" : L"\n";
                } else {
                    answerText_ += L"\n\n";
                }
            }
            previous = &item;
            if (!item.bullet.empty()) answerText_ += item.bullet + L" ";
            const size_t base = answerText_.size();
            answerText_ += item.text;
            for (AnswerLine line : WrapRichText(item)) {
                line.start += base;
                for (const AnswerRun& run : line.runs) {
                    if (run.link.empty()) continue;
                    const int left = line.rect.left + (run.offset ? line.extents[run.offset - 1] : 0);
                    const int right = line.rect.left + line.extents[run.offset + run.length - 1];
                    RECT visible;
                    const RECT link{left, line.rect.top, right, line.rect.bottom};
                    if (IntersectRect(&visible, &link, &line.clip)) AddRichAction(visible, run.link, true);
                }
                answerLines_.push_back(std::move(line));
            }
        }
        answerAnchor_ = std::min(answerAnchor_, answerText_.size());
        answerCaret_ = std::min(answerCaret_, answerText_.size());
    }

    void DrawAnswerLine(Surface& target, const AnswerLine& line, int dx, int dy,
                        const RECT& clip, bool decorations = true) {
        RECT bounds = line.clip;
        OffsetRect(&bounds, dx, dy);
        RECT lineClip;
        if (!IntersectRect(&lineClip, &bounds, &clip)) return;
        for (const AnswerRun& run : line.runs) {
            const int x = line.rect.left + dx + (run.offset ? line.extents[run.offset - 1] : 0);
            const int right = line.rect.left + dx + line.extents[run.offset + run.length - 1];
            const int top = line.rect.top + dy + run.top;
            const RECT rc{x, top, right + SI(1), top + run.height + SI(3)};
            RECT visible;
            if (!IntersectRect(&visible, &rc, &lineClip)) continue;
            if (decorations && (run.style & InlineCode)) {
                FillRoundRect(target, static_cast<float>(visible.left), static_cast<float>(visible.top),
                    static_cast<float>(visible.right), static_cast<float>(visible.bottom), S(2), palette_.codeBg);
            }
            if (run.fittedMath) {
                for (int py = visible.top; py < visible.bottom; py++) {
                    const int sy = py - top;
                    if (sy < 0 || sy >= run.fittedMath->height) continue;
                    for (int px = visible.left; px < visible.right; px++) {
                        const int sx = px - x;
                        if (sx < 0 || sx >= run.fittedMath->width) continue;
                        const uint32_t pixel = run.fittedMath->pixels[static_cast<size_t>(sy) * run.fittedMath->width + sx];
                        BlendColor(target.Row(py)[px], run.color, (pixel & 0xFF) / 255.0f);
                    }
                }
            } else if (run.math) {
                DrawMath(target, text_, *run.math, x, top, run.color, visible);
            } else {
                RECT room = rc;
                std::wstring text = answerText_.substr(line.start + run.offset, run.length);
                if (run.style & InlineItalic) {
                    room.right += SI(3);
                    if (!StartsWithRtl(text)) text += L' ';
                }
                text_.Draw(target, run.font, text, room, lineClip, DT_SINGLELINE | DT_LEFT, run.color);
            }
            if ((run.style & InlineStrike) || !run.link.empty()) {
                const float y = static_cast<float>(run.style & InlineStrike ?
                    (rc.top + rc.bottom) / 2 : rc.bottom - SI(3));
                if (y >= lineClip.top && y < lineClip.bottom)
                    StrokeLine(target, {static_cast<float>(visible.left), y},
                        {static_cast<float>(visible.right), y}, std::max(1.0f, S(1)), run.color);
            }
        }
    }

    bool ConversationCacheCoversViewport() const {
        const int viewport = std::max(1, static_cast<int>(convoRect_.bottom - convoRect_.top));
        return convo_.Valid() && convo_.Width() == std::max(1, convoWidth_) &&
               scroll_ >= convoCacheTop_ &&
               scroll_ + viewport <= convoCacheTop_ + convo_.Height();
    }

    void RenderConversation() {
        const int viewport = std::max(1, static_cast<int>(convoRect_.bottom - convoRect_.top));
        const int cacheHeight = std::min(std::max(1, contentHeight_), viewport * 3);
        convoCacheTop_ = std::clamp(scroll_ - viewport, 0,
                                   std::max(0, contentHeight_ - cacheHeight));
        if (!convo_.Resize(std::max(1, convoWidth_), cacheHeight)) {
            return;
        }
        const int cacheBottom = convoCacheTop_ + cacheHeight;
        for (const ConvoItem& item : convoItems_) {
            if (item.rect.bottom <= convoCacheTop_ || item.rect.top >= cacheBottom) {
                continue;
            }
            RECT textRect = item.textRect;
            OffsetRect(&textRect, 0, -convoCacheTop_);
            const float l = static_cast<float>(item.rect.left);
            const float t = static_cast<float>(item.rect.top - convoCacheTop_);
            const float r = static_cast<float>(item.rect.right);
            const float b = static_cast<float>(item.rect.bottom - convoCacheTop_);
            switch (item.kind) {
                case ConvoItem::Kind::UserBubble:
                    FillRoundRect(convo_, l, t, r, b, S(8), palette_.userBubble);
                    text_.Draw(convo_, item.font, item.text, textRect,
                               DT_WORDBREAK, item.color);
                    break;
                case ConvoItem::Kind::Text:
                    if (!item.bullet.empty()) {
                        const RECT bulletRect{item.rect.left, textRect.top,
                                              textRect.left, textRect.bottom};
                        text_.Draw(convo_, item.font, item.bullet, bulletRect,
                                   DT_LEFT | DT_SINGLELINE, palette_.secondary);
                    }
                    break;
                case ConvoItem::Kind::CodePanel:
                    FillRoundRect(convo_, l, t, r, b, S(6), palette_.codeBg);
                    text_.Draw(convo_, item.font, item.text, textRect,
                               DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS, item.color);
                    break;
                case ConvoItem::Kind::QuoteBar:
                case ConvoItem::Kind::Rule:
                    FillRoundRect(convo_, l, t, r, b, S(1), item.color);
                    break;
                case ConvoItem::Kind::TableCell:
                    if (item.header) FillRoundRect(convo_, l, t, r, b, 0, palette_.codeBg);
                    StrokeRoundRect(convo_, l + 0.5f, t + 0.5f, r - 0.5f, b - 0.5f,
                                    0, 1.0f, palette_.controlBorder);
                    break;
                default:
                    break;
            }
        }
        for (const AnswerLine& line : answerLines_) {
            if (line.rect.bottom <= convoCacheTop_ || line.rect.top >= cacheBottom) {
                continue;
            }
            DrawAnswerLine(convo_, line, 0, -convoCacheTop_,
                           {0, 0, convo_.Width(), convo_.Height()});
        }
        convoDirty_ = false;
    }

    void UpdateCopyHits() {
        hits_.erase(std::remove_if(hits_.begin(), hits_.end(),
                                   [](const HitRect& hit) {
                                       return hit.id >= kHitCopyAnswer;
                                   }),
                    hits_.end());
        for (const ConvoItem& item : convoItems_) {
            if (item.kind != ConvoItem::Kind::CopyButton &&
                item.kind != ConvoItem::Kind::RetryButton) {
                continue;
            }
            RECT rc = item.rect;
            OffsetRect(&rc, convoRect_.left, convoRect_.top - scroll_);
            RECT visible;
            if (IntersectRect(&visible, &rc, &convoRect_)) {
                hits_.insert(hits_.begin(), HitRect{visible,
                    (item.kind == ConvoItem::Kind::RetryButton ? kHitRetryAnswer : kHitCopyAnswer) + item.turn});
            }
        }
        for (size_t i = 0; i < richActions_.size(); i++) {
            RECT rc = richActions_[i].rect;
            OffsetRect(&rc, convoRect_.left, convoRect_.top - scroll_);
            RECT visible;
            if (IntersectRect(&visible, &rc, &convoRect_))
                hits_.insert(hits_.begin(), HitRect{visible, kHitRich + static_cast<int>(i)});
        }
    }

    void Layout() {
        width_ = SI(400);
        const int pad = SI(12);
        hits_.clear();

        int x = pad;
        const int headerTop = pad;
        const int thumbSize = SI(56);
        thumbRects_.clear();
        for (size_t i = 0; i < attachments_.size(); i++) {
            thumbRects_.push_back({x, headerTop, x + thumbSize, headerTop + thumbSize});
            x += thumbSize + SI(8);
        }
        addRect_ = {};
        if (CanAddMore()) {
            addRect_ = {x, headerTop, x + thumbSize, headerTop + thumbSize};
            hits_.push_back({addRect_, kHitAdd});
        }
        const bool hasKey = HasAiKey();
        const bool hasImage = !attachments_.empty();
        // lv: only Close up there; everything else is in the list below
        // (Claude, Gemini, Lens, copy), not twice.
        std::vector<int> buttons{kHitClose};
        if (hasKey && hasImage) {
            buttons.push_back(kHitTranslate);
        }
        const int count = static_cast<int>(buttons.size());
        const int right = width_ - pad + SI(4);
        const int used = std::max<int>(x - SI(8), addRect_.right);
        const int gaps = SI(6) + SI(2) * (count - 2);
        const int buttonSize =
            std::clamp((right - used - SI(6) - gaps) / count, SI(26), SI(32));
        int bx = right - buttonSize;
        const bool wrapButtons = used + SI(6) + SI(26) * count + gaps > right;
        const int by = wrapButtons ? headerTop + thumbSize + SI(6) : headerTop - SI(4);
        for (RECT& rc : buttonRects_) {
            rc = {};
        }
        for (int id : buttons) {
            buttonRects_[id] = {bx, by, bx + buttonSize, by + buttonSize};
            hits_.push_back({buttonRects_[id], id});
            bx -= buttonSize + (id == kHitClose ? SI(6) : SI(2));
        }
        const bool emptyHeader = attachments_.empty() && addRect_.right <= addRect_.left;
        int y = emptyHeader ? by + buttonSize
                            : std::max(headerTop + thumbSize, by + buttonSize);

        convoWidth_ = width_ - pad * 2;
        convoRect_ = {};
        if (!turns_.empty()) {
            if (convoDirty_ || convoLayoutWidth_ != convoWidth_) {
                LayoutConversation();
                convoLayoutWidth_ = convoWidth_;
                convoDirty_ = true;
            }
            y += SI(14);
            const RECT work = MonitorRectAt(RectCenter(selection_), true);
            const int maxHeight = std::clamp(
                static_cast<int>((work.bottom - work.top) * 0.5f), SI(140), SI(560));
            const int height = std::min(contentHeight_, maxHeight);
            convoRect_ = {pad, y, width_ - pad, y + height};
            const int maxScroll = std::max(0, contentHeight_ - height);
            if (stickToBottom_) {
                scroll_ = maxScroll;
            }
            scroll_ = std::clamp(scroll_, 0, maxScroll);
            y += height;
        }

        statusText_ = status_;
        statusIsHint_ = false;
        // lv: no "add an API key" hint: the questions are asked in the apps.
        statusRect_ = {};
        if (!statusText_.empty()) {
            const SIZE size = text_.Measure(SmallFont(), statusText_,
                                            width_ - pad * 2, DT_WORDBREAK);
            y += SI(10);
            statusRect_ = {pad, y, width_ - pad, y + size.cy};
            y += size.cy;
        }

        // lv: without an API key there's no box to ask in: the question is
        // written in Claude's or Gemini's app.
        const bool askHere = HasAiKey();
        y += askHere ? SI(12) : 0;
        const int sendSize = SI(30);
        const int textWidth = width_ - pad * 2 - SI(12) - SI(5) - sendSize - SI(8);
        WrapInput(textWidth);
        const int lineHeight = InputLineHeight();
        const int visibleLines = std::clamp(static_cast<int>(inputLines_.size()), 1, 5);
        const int inputHeight = std::max(SI(40), visibleLines * lineHeight + SI(20));
        inputRect_ = {pad, y, width_ - pad, y + inputHeight};
        sendRect_ = {inputRect_.right - SI(5) - sendSize, inputRect_.bottom - SI(5) - sendSize,
                     inputRect_.right - SI(5), inputRect_.bottom - SI(5)};
        const int textTop = inputRect_.top + (inputHeight - visibleLines * lineHeight) / 2;
        inputText_ = {inputRect_.left + SI(12), textTop,
                      sendRect_.left - SI(8), textTop + visibleLines * lineHeight};
        if (askHere) {
            hits_.push_back({sendRect_, kHitSend});
            hits_.push_back({inputRect_, kHitInput});
        }
        if (convoRect_.bottom > convoRect_.top) {
            hits_.push_back({convoRect_, kHitConvo});
        }
        y = askHere ? inputRect_.bottom : y;
        if (!askHere) {
            inputRect_ = sendRect_ = inputText_ = {};
        }

        chipRects_.clear();
        dividerY_ = -1;
        if (turns_.empty() && (chipsLoading_ || !chips_.empty())) {
            y += SI(10);
            dividerY_ = y;
            y += SI(5);
            const size_t count = chipsLoading_ ? std::max<size_t>(3, chips_.size())
                                               : chips_.size();
            for (size_t i = 0; i < count; i++) {
                const RECT rc{SI(5), y, width_ - SI(5), y + SI(36)};
                chipRects_.push_back(rc);
                if (i < chips_.size()) {
                    hits_.push_back({rc, kHitChip + static_cast<int>(i)});
                }
                y += SI(36);
            }
            y += SI(5);
        } else {
            y += pad;
        }
        height_ = y;
        UpdateCopyHits();

        const int caretY = static_cast<int>(InputRow(caret_)) * lineHeight;
        const int visibleHeight = inputText_.bottom - inputText_.top;
        if (inputEnsureCaret_) {
            if (caretY + lineHeight > inputScroll_ + visibleHeight) {
                inputScroll_ = caretY + lineHeight - visibleHeight;
            } else if (caretY < inputScroll_) {
                inputScroll_ = caretY;
            }
            inputEnsureCaret_ = false;
        }
        inputScroll_ = std::clamp(inputScroll_, 0,
            std::max(0, static_cast<int>(inputLines_.size()) * lineHeight - visibleHeight));
    }

    void Position() {
        const POINT anchor = dragged_ ? POINT{cardPos_.x + width_ / 2, cardPos_.y + SI(24)}
                                      : RectCenter(selection_);
        const RECT work = MonitorRectAt(anchor, true);
        const int gap = SI(12);
        const int edge = SI(8);
        if (!placed_) {
            const POINT candidates[] = {
                {selection_.left, selection_.bottom + gap},
                {selection_.left, selection_.top - gap - height_},
                {selection_.right + gap, selection_.top},
                {selection_.left - gap - width_, selection_.top},
                {selection_.right - gap - width_, selection_.bottom - gap - height_},
            };
            cardPos_ = candidates[0];
            for (const POINT& candidate : candidates) {
                if (candidate.y >= work.top + edge &&
                    candidate.y + height_ <= work.bottom - edge &&
                    candidate.x + width_ / 2 >= work.left &&
                    candidate.x + width_ / 2 <= work.right) {
                    cardPos_ = candidate;
                    break;
                }
            }
            placed_ = true;
        }
        const int minX = work.left + edge;
        const int maxX = std::max(minX, static_cast<int>(work.right) - edge - width_);
        const int x = std::clamp(static_cast<int>(cardPos_.x), minX, maxX);
        int y = std::min(static_cast<int>(cardPos_.y),
                         static_cast<int>(work.bottom) - edge - height_);
        y = std::max(y, static_cast<int>(work.top) + edge);
        windowPos_ = {x, y};
    }

    void Update(double now) {
        if (!open_) {
            return;
        }
        Layout();
        if (convoDirty_) {
            RenderConversation();
        }
        Position();
        Present(now);
    }

    ////////////////////////////////////////////////////////////////////////
    // Rendering

    PanelKey Key() const {
        return {width_, height_, palette_.dark, panel_.Material(), g_styleVersion, SI(100)};
    }

    void RenderBase() {
        if (chrome_.Valid() && Key() == chromeKey_) {
            return;
        }
        chromeKey_ = Key();
        chrome_.Resize(width_, height_);
        PaintPanelBase(chrome_, panel_, scale_);
    }

    bool RenderUnderlay() {
        const PanelKey key = Key();
        if (underlay_.Valid() && key == underlayKey_) {
            return false;
        }
        underlayKey_ = key;
        underlayMargin_ = SI(84);
        PaintPanelUnderlay(underlay_, width_, height_, underlayMargin_,
                           panel_.Radius(scale_), scale_, palette_.dark,
                           palette_.dark ? 0.95f : 0.70f, 0.0f);
        return true;
    }

    // lv: the assistant buttons show the assistant's own mark; the one Send
    // uses (the last chosen) has a soft ring.
    void DrawAssistantButton(int id, int assistant) {
        const RECT& rc = buttonRects_[id];
        if (rc.right <= rc.left) {
            return;
        }
        const float l = static_cast<float>(rc.left), t = static_cast<float>(rc.top);
        const float r = static_cast<float>(rc.right), b = static_cast<float>(rc.bottom);
        if (hover_ == id) {
            FillRoundRect(surface_, l, t, r, b, S(4),
                          pressed_ == id ? palette_.subtlePressed : palette_.subtleHover);
        } else if (g_lastAssistant.load() == assistant) {
            StrokeRoundRect(surface_, l + 0.5f, t + 0.5f, r - 0.5f, b - 0.5f, S(4), 1.0f,
                            palette_.controlBorder);
        }
        DrawAssistantMark(surface_, assistant, (l + r) * 0.5f, (t + b) * 0.5f, S(7.5f));
    }

    void DrawButton(int id, Glyph glyph) {
        const RECT& rc = buttonRects_[id];
        if (rc.right <= rc.left) {
            return;
        }
        const bool hovered = hover_ == id;
        if (hovered) {
            FillRoundRect(surface_, static_cast<float>(rc.left),
                          static_cast<float>(rc.top), static_cast<float>(rc.right),
                          static_cast<float>(rc.bottom), S(4),
                          pressed_ == id ? palette_.subtlePressed : palette_.subtleHover);
        }
        DrawGlyph(surface_, text_, glyph, (rc.left + rc.right) * 0.5f,
                  (rc.top + rc.bottom) * 0.5f, scale_,
                  hovered ? palette_.text : palette_.secondary);
    }

    void DrawThumbnails(double now) {
        for (size_t i = 0; i < attachments_.size() && i < thumbRects_.size(); i++) {
            if (static_cast<int>(i) == flyingThumb_ && now < flightEnd_) {
                continue;  // lv: still flying in.
            }
            const RECT& rc = thumbRects_[i];
            Attachment& attachment = attachments_[i];
            const int wanted =
                std::min(static_cast<int>(rc.right - rc.left) * 2,
                         std::max(attachment.image->width, attachment.image->height));
            if (attachment.thumb.Empty() ||
                std::max(attachment.thumb.width, attachment.thumb.height) < wanted) {
                attachment.thumb = DownscaleImage(*attachment.image, std::max(1, wanted));
            }
            const float l = static_cast<float>(rc.left);
            const float t = static_cast<float>(rc.top);
            const float r = static_cast<float>(rc.right);
            const float b = static_cast<float>(rc.bottom);
            DrawImageRounded(surface_, attachment.thumb, l, t, r, b, S(6),
                             palette_.controlFill);
            StrokeRoundRect(surface_, l + 0.5f, t + 0.5f, r - 0.5f, b - 0.5f, S(6),
                            1.0f, palette_.controlBorder);
            if (attachment.ocrPending) {
                const float sweep = static_cast<float>(fmod(now / 1300.0, 1.0));
                const float lineY = t - S(8) + (b - t + S(16)) * sweep;
                const float sigma = S(5);
                const Color glow = Mix(g_glow.At(static_cast<float>(now / 3000.0)),
                                       kWhite, 0.35f);
                FillShape(
                    surface_, l, std::max(t, lineY - sigma * 3), r,
                    std::min(b, lineY + sigma * 3),
                    [&](float x, float y) {
                        return SdRoundRect(x, y, l, t, r, b, S(6));
                    },
                    [&](float, float y) {
                        const float d = (y - lineY) / sigma;
                        return WithAlpha(glow, 0.75f * expf(-d * d));
                    });
            }
        }
        if (addRect_.right > addRect_.left) {
            const bool hovered = hover_ == kHitAdd;
            const Color color = hovered ? palette_.text : palette_.secondary;
            const float l = static_cast<float>(addRect_.left);
            const float t = static_cast<float>(addRect_.top);
            const float r = static_cast<float>(addRect_.right);
            const float b = static_cast<float>(addRect_.bottom);
            if (hovered) {
                FillRoundRect(surface_, l, t, r, b, S(6), palette_.subtleHover);
            }
            StrokeRoundRectDashed(surface_, l + S(1), t + S(1), r - S(1), b - S(1),
                                  S(6), S(1.2f), S(4), WithAlpha(color, 0.75f));
            DrawGlyph(surface_, text_, Glyph::Add, (l + r) * 0.5f, (t + b) * 0.5f,
                      scale_, color);
        }
    }

    void DrawConversation(double now) {
        if (!ConversationCacheCoversViewport()) {
            RenderConversation();
        }
        const int viewport = convoRect_.bottom - convoRect_.top;
        const int fade = SI(18);
        const bool fadeTop = scroll_ > 0;
        const bool fadeBottom = scroll_ + viewport < contentHeight_;
        for (int y = 0; y < viewport; y++) {
            const int sourceY = y + scroll_ - convoCacheTop_;
            if (sourceY < 0 || sourceY >= convo_.Height()) {
                continue;
            }
            float factor = 1.0f;
            if (fadeTop && y < fade) {
                factor = std::min(factor, static_cast<float>(y) / fade);
            }
            if (fadeBottom && viewport - y < fade) {
                factor = std::min(factor, static_cast<float>(viewport - y) / fade);
            }
            const uint32_t* src = convo_.Row(sourceY);
            uint32_t* dst = surface_.Row(convoRect_.top + y) + convoRect_.left;
            const uint32_t k = static_cast<uint32_t>(factor * 255.0f + 0.5f);
            for (int x = 0; x < convoWidth_ && x < convo_.Width(); x++) {
                uint32_t pixel = src[x];
                if (!pixel) {
                    continue;
                }
                if (k < 255) {
                    pixel = ScalePremultiplied(pixel, k);
                }
                BlendOver(dst[x], pixel);
            }
        }

        const size_t selectionStart = std::min(answerAnchor_, answerCaret_);
        const size_t selectionEnd = std::max(answerAnchor_, answerCaret_);
        if (selectionStart < selectionEnd) {
            for (const AnswerLine& line : answerLines_) {
                const size_t a = std::max(selectionStart, line.start);
                const size_t b = std::min(selectionEnd, line.start + line.length);
                if (a >= b) {
                    continue;
                }
                const size_t first = a - line.start;
                const size_t last = b - line.start;
                RECT layout = line.rect;
                OffsetRect(&layout, convoRect_.left, convoRect_.top - scroll_);
                RECT highlight = layout;
                highlight.left += first ? line.extents[first - 1] : 0;
                highlight.right = layout.left + (last ? line.extents[last - 1] : 0);
                RECT clip;
                RECT lineClip = line.clip;
                OffsetRect(&lineClip, convoRect_.left, convoRect_.top - scroll_);
                if (IntersectRect(&clip, &highlight, &lineClip) &&
                    IntersectRect(&clip, &clip, &convoRect_)) {
                    FillRoundRect(surface_, static_cast<float>(clip.left),
                                  static_cast<float>(clip.top), static_cast<float>(clip.right),
                                  static_cast<float>(clip.bottom), S(2),
                                  WithAlpha(palette_.accent, focused_ ? 0.28f : 0.15f));
                    DrawAnswerLine(surface_, line, convoRect_.left,
                                   convoRect_.top - scroll_, clip, false);
                }
            }
        }

        for (const ConvoItem& item : convoItems_) {
            RECT rc = item.rect;
            OffsetRect(&rc, convoRect_.left, convoRect_.top - scroll_);
            RECT visible;
            if (!IntersectRect(&visible, &rc, &convoRect_)) {
                continue;
            }
            switch (item.kind) {
                case ConvoItem::Kind::Sparkle: {
                    const bool working = item.turn == static_cast<int>(turns_.size()) - 1 &&
                                         turns_.back().streaming;
                    const float angle =
                        working ? static_cast<float>(fmod(now / 900.0, 1.0)) * 2.0f * kPi
                                : 0.0f;
                    FillSparkleGradient(surface_, (rc.left + rc.right) * 0.5f,
                                        (rc.top + rc.bottom) * 0.5f, S(8.5f), angle,
                                        working ? static_cast<float>(now / 2000.0) : 0.1f);
                    break;
                }
                case ConvoItem::Kind::Thinking: {
                    text_.Draw(surface_, item.font, item.text, rc, convoRect_,
                               DT_SINGLELINE | DT_VCENTER | DT_LEFT, palette_.secondary);
                    const int width = text_.Width(item.font, item.text.c_str(),
                                                  static_cast<int>(item.text.size()));
                    const float sweep = static_cast<float>(fmod(now / 1300.0, 1.0));
                    const float center = rc.left + (width + S(60)) * sweep - S(30);
                    const RECT shine{static_cast<LONG>(center - S(22)), rc.top,
                                     static_cast<LONG>(center + S(22)), rc.bottom};
                    RECT clip;
                    if (IntersectRect(&clip, &shine, &visible)) {
                        text_.Draw(surface_, item.font, item.text, rc, clip,
                                   DT_SINGLELINE | DT_VCENTER | DT_LEFT, palette_.accent);
                    }
                    break;
                }
                case ConvoItem::Kind::CopyButton:
                case ConvoItem::Kind::CodeCopyButton:
                case ConvoItem::Kind::RetryButton: {
                    const bool retry = item.kind == ConvoItem::Kind::RetryButton;
                    const bool code = item.kind == ConvoItem::Kind::CodeCopyButton;
                    const int hit = code ? item.hit : (retry ? kHitRetryAnswer : kHitCopyAnswer) + item.turn;
                    const bool hovered = hover_ == hit;
                    if (hovered) {
                        FillRoundRect(surface_, static_cast<float>(visible.left),
                                      static_cast<float>(visible.top),
                                      static_cast<float>(visible.right),
                                      static_cast<float>(visible.bottom), S(4),
                                      palette_.subtleHover);
                    }
                    const Color color = hovered ? palette_.text : palette_.secondary;
                    const float cy = (rc.top + rc.bottom) * 0.5f;
                    if (cy > convoRect_.top && cy < convoRect_.bottom) {
                        if (retry) {
                            const RECT icon{rc.left + SI(7), rc.top, rc.left + SI(29), rc.bottom};
                            text_.Draw(surface_, BodyFont(), L"\x21BB", icon, convoRect_,
                                       DT_SINGLELINE | DT_VCENTER | DT_CENTER, color, false);
                        } else {
                            DrawGlyph(surface_, text_, Glyph::Copy, rc.left + S(16), cy,
                                      scale_ * 0.875f, color);
                        }
                    }
                    const RECT label{rc.left + SI(32), rc.top, rc.right, rc.bottom};
                    text_.Draw(surface_, item.font, item.text, label, convoRect_,
                               DT_SINGLELINE | DT_VCENTER | DT_LEFT, color);
                    break;
                }
                default:
                    break;
            }
        }
    }

    void DrawInput() {
        const bool inputFocused = focused_ && !answerFocused_;
        const float l = static_cast<float>(inputRect_.left);
        const float t = static_cast<float>(inputRect_.top);
        const float r = static_cast<float>(inputRect_.right);
        const float b = static_cast<float>(inputRect_.bottom);
        const float radius = S(4);
        const bool hovered = hover_ == kHitInput || hover_ == kHitSend;
        FillRoundRect(surface_, l, t, r, b, radius,
                      inputFocused ? palette_.controlFillFocus
                      : hovered ? palette_.controlFillHover
                                : palette_.controlFill);
        StrokeRoundRect(surface_, l + 0.5f, t + 0.5f, r - 0.5f, b - 0.5f, radius,
                        1.0f, palette_.controlBorder);
        const float line = inputFocused ? std::max(2.0f, S(2)) : 1.0f;
        const Color lineColor = inputFocused ? palette_.accent : palette_.controlStrong;
        FillShape(
            surface_, l, b - line - 1, r, b,
            [&](float x, float y) {
                return std::max(SdRoundRect(x, y, l, t, r, b, radius), b - line - y);
            },
            [&](float, float) { return lineColor; });

        HFONT font = InputFont();
        const int lineHeight = InputLineHeight();
        const int selectionStart = std::min(anchor_, caret_);
        const int selectionEnd = std::max(anchor_, caret_);
        if (input_.empty()) {
            const RECT placeholder{inputText_.left, inputText_.top, inputText_.right,
                                   inputText_.top + lineHeight};
            text_.Draw(surface_, font,
                       !turns_.empty()         ? Tr(Str::FollowUpPlaceholder)
                       : attachments_.empty() ? Tr(Str::AskAnythingPlaceholder)
                                              : Tr(Str::AskPlaceholder),
                       placeholder, DT_SINGLELINE | DT_LEFT | DT_END_ELLIPSIS,
                       palette_.secondary);
        } else {
            for (size_t row = 0; row < inputLines_.size(); row++) {
                const WrappedTextLine& line = inputLines_[row];
                const int top = inputText_.top + static_cast<int>(row) * lineHeight - inputScroll_;
                RECT layout{inputText_.left, top, inputText_.right, top + lineHeight};
                RECT clip;
                if (!IntersectRect(&clip, &layout, &inputText_)) continue;
                const int start = std::max(selectionStart, static_cast<int>(line.start));
                const int end = std::min(selectionEnd, static_cast<int>(line.start + line.length));
                if (start < end || (selectionStart <= static_cast<int>(line.start + line.length) &&
                                   selectionEnd > static_cast<int>(line.start + line.length))) {
                    RECT selected{inputText_.left + InputX(line, start), top,
                                  inputText_.left + InputX(line, end), top + lineHeight};
                    if (selectionEnd > static_cast<int>(line.start + line.length)) {
                        selected.right += SI(5);
                    }
                    RECT visible;
                    if (IntersectRect(&visible, &selected, &inputText_)) {
                        FillRoundRect(surface_, static_cast<float>(visible.left),
                                      static_cast<float>(visible.top), static_cast<float>(visible.right),
                                      static_cast<float>(visible.bottom), S(2), palette_.selection);
                    }
                }
                text_.Draw(surface_, font, input_.substr(line.start, line.length),
                           layout, clip, DT_SINGLELINE | DT_LEFT, palette_.text);
            }
        }
        if (inputFocused && caretOn_) {
            const POINT caret = InputCaretPoint();
            if (caret.y >= inputText_.top && caret.y + lineHeight <= inputText_.bottom) {
                const float x = caret.x + 0.5f;
                StrokeLine(surface_, {x, static_cast<float>(caret.y)},
                           {x, static_cast<float>(caret.y + lineHeight)},
                           std::max(1.0f, S(1)), palette_.text);
            }
        }

        const float sl = static_cast<float>(sendRect_.left);
        const float st = static_cast<float>(sendRect_.top);
        const float sr = static_cast<float>(sendRect_.right);
        const float sb = static_cast<float>(sendRect_.bottom);
        const bool generating = IsGenerating();
        const bool enabled = generating || !Trim(input_).empty();
        if (enabled) {
            FillRoundRect(surface_, sl, st, sr, sb, S(4),
                          hover_ == kHitSend ? WithAlpha(palette_.accent, 0.9f)
                                             : palette_.accent);
        } else if (hover_ == kHitSend) {
            FillRoundRect(surface_, sl, st, sr, sb, S(4), palette_.subtleHover);
        }
        if (generating) {
            FillRoundRect(surface_, (sl + sr) * 0.5f - S(5), (st + sb) * 0.5f - S(5),
                          (sl + sr) * 0.5f + S(5), (st + sb) * 0.5f + S(5), S(1),
                          palette_.onAccent);
        } else {
            DrawGlyph(surface_, text_, Glyph::Send, (sl + sr) * 0.5f, (st + sb) * 0.5f,
                      scale_ * 0.875f, enabled ? palette_.onAccent : palette_.tertiary);
        }
    }

    // lv: 0..1, how far option `i` has entered, slow-fast-slow.
    float CascadeAlpha(size_t i, double now) const {
        const double t = (now - openTime_ - kCascadeStepMs * static_cast<double>(i)) / kCascadeMs;
        const float k = static_cast<float>(std::clamp(t, 0.0, 1.0));
        return k * k * (3.0f - 2.0f * k);
    }

    double CascadeEndMs() const {
        return kCascadeStepMs * static_cast<double>(chipRects_.size()) + kCascadeMs;
    }

    // lv: blends a drawn area back toward the plain card, so it fades in.
    void FadeIntoChrome(const RECT& rc, float a) {
        const int x0 = std::max<int>(0, rc.left), x1 = std::min<int>(width_, rc.right);
        const int y0 = std::max<int>(0, rc.top), y1 = std::min<int>(height_, rc.bottom);
        if (chrome_.Width() < x1 || chrome_.Height() < y1) return;
        const uint32_t w = static_cast<uint32_t>(a * 256.0f + 0.5f), iw = 256 - w;
        for (int y = y0; y < y1; y++) {
            uint32_t* dst = surface_.Row(y);
            const uint32_t* base = chrome_.Row(y);
            for (int x = x0; x < x1; x++) {
                const uint32_t d = dst[x], c = base[x];
                const uint32_t rb = (((d & 0xFF00FF) * w + (c & 0xFF00FF) * iw) >> 8) & 0xFF00FF;
                const uint32_t ag = ((((d >> 8) & 0xFF00FF) * w + ((c >> 8) & 0xFF00FF) * iw) >> 8) & 0xFF00FF;
                dst[x] = rb | (ag << 8);
            }
        }
    }

    void DrawChips(double now) {
        if (chipRects_.empty()) {
            return;
        }
        if (dividerY_ >= 0) {
            FillRoundRect(surface_, static_cast<float>(SI(12)),
                          static_cast<float>(dividerY_),
                          static_cast<float>(width_ - SI(12)),
                          static_cast<float>(dividerY_) + std::max(1.0f, S(1)), 0,
                          palette_.divider);
        }
        for (size_t i = 0; i < chipRects_.size(); i++) {
            const RECT& rc = chipRects_[i];
            const float l = static_cast<float>(rc.left);
            const float t = static_cast<float>(rc.top);
            const float r = static_cast<float>(rc.right);
            const float b = static_cast<float>(rc.bottom);
            const float cy = (t + b) * 0.5f;
            const float a = CascadeAlpha(i, now);
            const float slide = (1.0f - a) * S(10);
            const float iconX = l + S(21) + slide;
            if (i >= chips_.size()) {
                FillSparkleGradient(surface_, iconX, cy, S(6.5f),
                                    static_cast<float>(fmod(now / 1100.0, 1.0)) * 2.0f * kPi,
                                    static_cast<float>(now / 2000.0));
                const float sweep = static_cast<float>(fmod(now / 1200.0 + i * 0.15, 1.0));
                const float barL = l + S(41);
                const float barR = barL + (r - S(16) - barL) * (i % 3 == 0   ? 0.62f
                                                                 : i % 3 == 1 ? 0.80f
                                                                              : 0.52f);
                const float barT = cy - S(5);
                const float barB = cy + S(5);
                const float center = barL + (barR - barL + S(80)) * sweep - S(40);
                FillShape(
                    surface_, barL, barT, barR, barB,
                    [&](float x, float y) {
                        return SdRoundRect(x, y, barL, barT, barR, barB, S(5));
                    },
                    [&](float x, float) {
                        const float k = Clamp01(1.0f - fabsf(x - center) / S(48));
                        return Mix(WithAlpha(palette_.text, 0.08f),
                                   WithAlpha(palette_.accent, 0.45f), k);
                    });
                continue;
            }
            const int id = kHitChip + static_cast<int>(i);
            const bool flashing = flashHit_ == id;
            const bool hovered = hover_ == id && !flashing;
            if (hovered) {
                FillRoundRect(surface_, l, t, r, b, S(4),
                              pressed_ == id ? palette_.subtlePressed : palette_.subtleHover);
            }
            const Chip& chip = chips_[i];
            const Color iconColor = hovered ? palette_.text : palette_.secondary;
            const bool copied = copiedHit_ == id && now < copiedUntil_;
            switch (copied ? ChipAction::Ask : chip.action) {
                case ChipAction::Ask:
                    if (copied) {
                        DrawGlyph(surface_, text_, Glyph::Check, iconX, cy, scale_, palette_.accent);
                        break;
                    }
                    FillSparkleGradient(surface_, iconX, cy, S(6.5f), 0.0f,
                                        0.1f + 0.2f * static_cast<float>(i));
                    break;
                case ChipAction::AskInBrowser:
                    DrawAssistantMark(surface_, kAssistantGemini, iconX, cy, S(6.5f));
                    break;
                case ChipAction::AskInClaude:
                    DrawAssistantMark(surface_, kAssistantClaude, iconX, cy, S(6.5f));
                    break;
                case ChipAction::Lens:
                    DrawGlyph(surface_, text_, Glyph::Camera, iconX, cy, scale_, iconColor);
                    break;
                case ChipAction::CopyImage:
                    DrawGlyph(surface_, text_, Glyph::Copy, iconX, cy, scale_, iconColor);
                    break;
                case ChipAction::CopyText:
                    DrawGlyph(surface_, text_, Glyph::Text, iconX, cy, scale_, iconColor);
                    break;
            }
            const RECT label{static_cast<LONG>(l + S(41) + slide), rc.top,
                             static_cast<LONG>(r - S(12)), rc.bottom};
            text_.Draw(surface_, flashing ? g_fonts.Get(SI(14), FW_BOLD) : ChipFont(),
                       chip.label, label,
                       DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_END_ELLIPSIS,
                       palette_.text);
            if (a < 1.0f) {
                FadeIntoChrome(rc, a);
            }
        }
    }

    void DrawTooltip() {
        std::wstring tooltip;
        switch (hover_) {
            case kHitClose:
                tooltip = Tr(Str::Close);
                break;
            case kHitGemini:
                tooltip = Tr(Str::AskInGemini);
                break;
            case kHitClaude:
                tooltip = Tr(Str::AskInClaude);
                break;
            case kHitLens:
                tooltip = Tr(Str::SearchWithLens);
                break;
            case kHitTranslate:
                tooltip = TrFormat(Str::TranslateTo, TranslationLanguageName());
                break;
            case kHitCopy:
                tooltip = Tr(Str::CopyImage);
                break;
            case kHitSave:
                tooltip = Tr(Str::SaveImage);
                break;
            case kHitCopyText:
                tooltip = Tr(Str::CopyText);
                break;
            case kHitAdd:
                tooltip = Tr(Str::AddSelection);
                break;
            case kHitSend:
                tooltip = Tr(IsGenerating() ? Str::StopThinking : Str::Send);
                break;
            case kHitInput:
                tooltip = Tr(Str::InputHelp);
                break;
        }
        if (tooltip.empty() || !tooltipShown_) {
            return;
        }
        const RECT& target = hover_ == kHitAdd ? addRect_
                             : hover_ == kHitSend ? sendRect_
                             : hover_ == kHitInput ? inputRect_ : buttonRects_[hover_];
        HFONT font = SmallFont();
        const int width =
            text_.Width(font, tooltip.c_str(), static_cast<int>(tooltip.size())) + SI(18);
        const int height = SI(28);
        const int minLeft = SI(4);
        const int maxLeft = std::max(minLeft, width_ - SI(4) - width);
        const int left = std::clamp(
            static_cast<int>((target.left + target.right) / 2 - width / 2), minLeft, maxLeft);
        const int top = hover_ == kHitSend || hover_ == kHitInput
                            ? target.top - height - SI(6) : target.bottom + SI(6);
        const float l = static_cast<float>(left);
        const float t = static_cast<float>(top);
        const float r = static_cast<float>(left + width);
        const float b = static_cast<float>(top + height);
        DrawShadow(surface_, l, t + S(2), r, b + S(2), S(4), S(4),
                   WithAlpha(kBlack, palette_.dark ? 0.35f : 0.12f));
        FillRoundRect(surface_, l, t, r, b, S(4), palette_.tooltipBg);
        StrokeRoundRect(surface_, l + 0.5f, t + 0.5f, r - 0.5f, b - 0.5f, S(4), 1.0f,
                        palette_.tooltipBorder);
        const RECT rc{left, top, left + width, top + height};
        text_.Draw(surface_, font, tooltip, rc, DT_SINGLELINE | DT_VCENTER | DT_CENTER,
                   palette_.text);
    }

    void Present(double now) {
        if (!open_ || suspended_ || width_ <= 0) {
            return;
        }
        const double eased = EaseOutCubic((now - openTime_) / kAppearMs);
        const int rise = static_cast<int>((1.0 - eased) * S(8));
        RenderBase();
        if (!surface_.Resize(width_, height_)) {
            return;
        }
        for (int y = 0; y < height_; y++) {
            memcpy(surface_.Row(y), chrome_.Row(y), static_cast<size_t>(width_) * 4);
        }

        DrawThumbnails(now);
        DrawButton(kHitClose, Glyph::Close);
        DrawAssistantButton(kHitClaude, kAssistantClaude);
        DrawAssistantButton(kHitGemini, kAssistantGemini);
        DrawButton(kHitLens, Glyph::Camera);
        DrawButton(kHitTranslate, Glyph::Translate);
        DrawButton(kHitCopy, Glyph::Copy);
        DrawButton(kHitSave, Glyph::Save);
        DrawButton(kHitCopyText, Glyph::Text);

        if (!turns_.empty() && convo_.Valid()) {
            DrawConversation(now);
        }
        if (!statusText_.empty()) {
            text_.Draw(surface_, SmallFont(), statusText_, statusRect_, DT_WORDBREAK,
                       statusIsHint_ ? palette_.secondary : palette_.text);
        }
        if (inputRect_.right > inputRect_.left) {
            DrawInput();
        }
        DrawChips(now);
        DrawTooltip();

        panel_.Present(surface_, windowPos_.x, windowPos_.y + rise,
                       static_cast<BYTE>(eased * 255.0 + 0.5));

        const float glow = static_cast<float>(eased) * GlowBreath(now);
        const BYTE underlayAlpha = static_cast<BYTE>(glow * 255.0f + 0.5f);
        if (RenderUnderlay()) {
            panel_.PresentUnderlay(underlay_, underlayMargin_, underlayAlpha);
        } else {
            panel_.SetUnderlayAlpha(underlayAlpha);
        }
    }

    ////////////////////////////////////////////////////////////////////////
    // Window messages

    int HitTest(POINT pt) const {
        for (const HitRect& hit : hits_) {
            if (PtInRect(&hit.rect, pt)) {
                return hit.id;
            }
        }
        return kHitNone;
    }

    void SetHover(int hit, double now) {
        if (hit != hover_) {
            hover_ = hit;
            hoverStart_ = now;
            tooltipShown_ = false;
            Present(now);
        }
    }

    bool HandleMessage(HWND hwnd,
                       UINT message,
                       WPARAM wParam,
                       LPARAM lParam,
                       LRESULT& result) {
        const double now = NowMs();
        switch (message) {
            case WM_NCHITTEST: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &pt);
                result = HitTest(pt) != kHitNone ? HTCLIENT : HTCAPTION;
                return true;
            }

            case WM_NCRBUTTONDOWN:
            case WM_NCRBUTTONUP:
            case WM_NCLBUTTONDBLCLK:
                result = 0;
                return true;

            case WM_CONTEXTMENU: {
                POINT screen{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (screen.x == -1 && screen.y == -1) {
                    screen = {convoRect_.left + SI(32), convoRect_.top + SI(16)};
                    ClientToScreen(hwnd, &screen);
                }
                POINT pt = screen;
                ScreenToClient(hwnd, &pt);
                if (PtInRect(&convoRect_, pt) && !answerText_.empty()) {
                    SetFocus(hwnd);
                    if (!answerFocused_ || answerAnchor_ == answerCaret_) {
                        SelectAnswerAt(pt, false, true);
                        Present(now);
                    }
                    HMENU menu = CreatePopupMenu();
                    if (menu) {
                        AppendMenuW(menu, MF_STRING, 1,
                                    (std::wstring(Tr(Str::Copy)) + L"\tCtrl+C").c_str());
                        AppendMenuW(menu, MF_STRING, 2,
                                    (std::wstring(Tr(Str::SelectAll)) + L"\tCtrl+A").c_str());
                        const UINT action = TrackPopupMenu(menu,
                            TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON |
                                (UiIsRtl() ? TPM_LAYOUTRTL : 0),
                            screen.x, screen.y, 0, hwnd, nullptr);
                        DestroyMenu(menu);
                        if (action == 1) {
                            CopyAnswerSelection(now);
                        } else if (action == 2) {
                            answerAnchor_ = 0;
                            answerCaret_ = answerText_.size();
                            Present(now);
                        }
                    }
                }
                result = 0;
                return true;
            }

            case WM_SETCURSOR:
                if (LOWORD(lParam) == HTCLIENT) {
                    POINT pt;
                    GetCursorPos(&pt);
                    ScreenToClient(hwnd, &pt);
                    const int hit = HitTest(pt);
                    PCWSTR cursor = IDC_ARROW;
                    if (hit == kHitInput || (hit == kHitConvo && !answerLines_.empty())) {
                        cursor = IDC_IBEAM;
                    } else if (hit != kHitNone && hit != kHitConvo) {
                        cursor = IDC_HAND;
                    }
                    SetCursor(LoadCursorW(nullptr, cursor));
                    result = TRUE;
                    return true;
                }
                return false;

            case WM_MOUSEMOVE: {
                const POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (!trackingMouse_) {
                    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                    trackingMouse_ = TrackMouseEvent(&track);
                }
                if (selectingAnswer_) {
                    answerDragPoint_ = pt;
                    if (pt.y < convoRect_.top || pt.y >= convoRect_.bottom) {
                        ScrollBy(pt.y < convoRect_.top ? -SI(12) : SI(12));
                    }
                    answerCaret_ = AnswerIndexAt(pt);
                    Present(now);
                    RequestTick();
                } else if (selectingText_) {
                    if (pt.y < inputText_.top || pt.y >= inputText_.bottom) {
                        ScrollInputBy(pt.y < inputText_.top ? -InputLineHeight() : InputLineHeight());
                    }
                    MoveCaret(InputIndexAt(pt), true, InputRowAt(pt));
                    Update(now);
                } else {
                    SetHover(HitTest(pt), now);
                }
                result = 0;
                return true;
            }

            case WM_NCMOUSEMOVE:
                SetHover(kHitNone, now);
                return false;

            case WM_MOUSELEAVE:
                trackingMouse_ = false;
                SetHover(kHitNone, now);
                result = 0;
                return true;

            case WM_LBUTTONDOWN:
            case WM_LBUTTONDBLCLK: {
                const POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                SetFocus(hwnd);
                pressed_ = HitTest(pt);
                if (pressed_ == kHitInput) {
                    ClearAnswerSelection();
                    const bool shift = GetKeyState(VK_SHIFT) & 0x8000;
                    MoveCaret(InputIndexAt(pt), shift, InputRowAt(pt));
                    if (message == WM_LBUTTONDBLCLK && !input_.empty()) {
                        int begin = caret_;
                        int end = caret_;
                        while (begin > 0 && !iswspace(input_[begin - 1])) {
                            begin--;
                        }
                        while (end < static_cast<int>(input_.size()) &&
                               !iswspace(input_[end])) {
                            end++;
                        }
                        anchor_ = begin;
                        caret_ = end;
                        caretRowHint_ = -1;
                    } else {
                        selectingText_ = true;
                        SetCapture(hwnd);
                    }
                    caretStart_ = now;
                    caretOn_ = true;
                    Update(now);
                } else if (pressed_ == kHitConvo && !answerLines_.empty()) {
                    SelectAnswerAt(pt, GetKeyState(VK_SHIFT) & 0x8000,
                                   message == WM_LBUTTONDBLCLK);
                    answerDragPoint_ = pt;
                    selectingAnswer_ = message != WM_LBUTTONDBLCLK;
                    if (selectingAnswer_) {
                        SetCapture(hwnd);
                    }
                    Present(now);
                    RequestTick();
                } else if (pressed_ != kHitNone) {
                    Present(now);
                }
                result = 0;
                return true;
            }

            case WM_LBUTTONUP: {
                const POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                if (selectingAnswer_) {
                    answerCaret_ = AnswerIndexAt(pt);
                    selectingAnswer_ = false;
                    ReleaseCapture();
                    Present(now);
                } else if (selectingText_) {
                    selectingText_ = false;
                    ReleaseCapture();
                } else if (pressed_ != kHitNone && pressed_ != kHitInput &&
                           pressed_ == HitTest(pt)) {
                    const int hit = pressed_;
                    pressed_ = kHitNone;
                    Activate(hit, now);
                }
                if (pressed_ != kHitNone) {
                    pressed_ = kHitNone;
                    Present(now);
                }
                result = 0;
                return true;
            }

            case WM_CAPTURECHANGED:
                selectingText_ = false;
                selectingAnswer_ = false;
                return false;

            case WM_MOUSEWHEEL: {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hwnd, &pt);
                const int delta = -GET_WHEEL_DELTA_WPARAM(wParam) * SI(48) / WHEEL_DELTA;
                if (PtInRect(&inputRect_, pt)) {
                    ScrollInputBy(delta);
                    Present(now);
                } else if (!turns_.empty()) {
                    ScrollBy(delta);
                    Present(now);
                }
                result = 0;
                return true;
            }

            case WM_KEYDOWN:
                if (HandleKey(wParam, now)) {
                    result = 0;
                    return true;
                }
                return false;

            case WM_CHAR:
                if (wParam >= 0x20 && wParam != 0x7F) {
                    ClearAnswerSelection();
                    InsertText(std::wstring(1, static_cast<wchar_t>(wParam)));
                    caretStart_ = now;
                    caretOn_ = true;
                    Update(now);
                }
                result = 0;
                return true;

            case WM_SETFOCUS:
                focused_ = true;
                caretStart_ = now;
                caretOn_ = true;
                Present(now);
                return false;

            case WM_KILLFOCUS:
                focused_ = false;
                Present(now);
                return false;

            case WM_IME_STARTCOMPOSITION:
                if (HIMC context = ImmGetContext(hwnd)) {
                    COMPOSITIONFORM form{};
                    form.dwStyle = CFS_POINT;
                    form.ptCurrentPos = InputCaretPoint();
                    ImmSetCompositionWindow(context, &form);
                    ImmReleaseContext(hwnd, context);
                }
                return false;

            case WM_WINDOWPOSCHANGED: {
                const WINDOWPOS* pos = reinterpret_cast<const WINDOWPOS*>(lParam);
                if (!(pos->flags & SWP_NOMOVE) && open_ &&
                    (pos->x != panel_.X() || pos->y != panel_.Y())) {
                    panel_.FollowPanel(pos->x, pos->y);
                    cardPos_ = {pos->x, pos->y};
                    windowPos_ = cardPos_;
                    dragged_ = true;
                    openTime_ = std::min(openTime_, now - kAppearMs - 1);
                    Present(now);
                }
                return false;
            }

            case WM_DPICHANGED:
                scale_ = HIWORD(wParam) / 96.0f;
                chromeKey_ = {};
                underlayKey_ = {};
                convoDirty_ = true;
                Update(now);
                result = 0;
                return true;

            case WM_CLOSE:
                Close();
                result = 0;
                return true;
        }
        return false;
    }

    GlassPanel panel_;
    Surface surface_;
    Surface chrome_;
    Surface convo_;
    Surface underlay_;
    TextPainter text_;
    Palette palette_ = MakePalette(false);
    float scale_ = 1.0f;

    bool open_ = false;
    bool suspended_ = false;
    bool placed_ = false;
    bool dragged_ = false;
    double openTime_ = 0;
    RECT selection_{};
    POINT cardPos_{};
    POINT windowPos_{};

    std::vector<Attachment> attachments_;
    std::vector<CardTurn> turns_;
    std::vector<Chip> chips_;
    bool chipsLoading_ = false;
    double suggestionsStart_ = 0;
    std::shared_ptr<AiJob> chatJob_;
    std::shared_ptr<AiJob> suggestionsJob_;
    std::shared_ptr<BrowserHandoffJob> browserJob_;
    uint32_t chatId_ = 0;
    uint32_t suggestionsId_ = 0;

    std::wstring input_;
    int caret_ = 0;
    int anchor_ = 0;  // The other end of the text selection.
    int inputScroll_ = 0;  // Vertical offset of the multiline editor.
    int caretRowHint_ = -1;  // Resolves the shared caret position at a soft wrap.
    int preferredInputX_ = -1;
    bool inputEnsureCaret_ = true;
    bool selectingText_ = false;
    std::wstring inputLayoutText_;
    int inputLayoutWidth_ = 0;
    HFONT inputLayoutFont_ = nullptr;
    std::vector<WrappedTextLine> inputLines_;

    std::wstring status_;
    double statusUntil_ = 0;
    std::wstring statusText_;
    bool statusIsHint_ = false;

    int width_ = 0;
    int height_ = 0;
    std::vector<RECT> thumbRects_;
    int flyingThumb_ = -1;
    double flightEnd_ = 0;
    // lv: the option picked flashes, bold and glowing, then the card closes.
    int flashHit_ = -1;
    double flashStart_ = 0;
    static constexpr double kFlashMs = 220.0;
    // lv: a copied option shows a check mark in place of its icon for a moment.
    int copiedHit_ = -1;
    double copiedUntil_ = 0;
    static constexpr double kCopiedMs = 1400.0;
    // lv: options enter one after another, sliding a little and fading in.
    static constexpr double kCascadeStepMs = 35.0;
    static constexpr double kCascadeMs = 200.0;
    // lv: the card fades out and sinks a little as it closes.
    bool closing_ = false;
    double closeStart_ = 0;
    int closeX_ = 0, closeY_ = 0;
    static constexpr double kCloseMs = 150.0;
    RECT addRect_{};
    RECT buttonRects_[kHitAdd + 1] = {};
    RECT convoRect_{};
    RECT statusRect_{};
    RECT inputRect_{};
    RECT inputText_{};
    RECT sendRect_{};
    int dividerY_ = -1;
    std::vector<RECT> chipRects_;
    std::vector<HitRect> hits_;

    PanelKey chromeKey_, underlayKey_;
    int underlayMargin_ = 0;

    std::vector<ConvoItem> convoItems_;
    std::vector<AnswerLine> answerLines_;
    std::vector<RichAction> richActions_;
    std::wstring answerText_;
    size_t answerAnchor_ = 0;
    size_t answerCaret_ = 0;
    bool answerFocused_ = false;
    bool selectingAnswer_ = false;
    POINT answerDragPoint_{};
    int convoWidth_ = 0;
    int convoLayoutWidth_ = 0;
    int convoCacheTop_ = 0;
    int contentHeight_ = 0;
    bool convoDirty_ = true;
    int scroll_ = 0;
    bool stickToBottom_ = true;

    int hover_ = kHitNone;
    int pressed_ = kHitNone;
    double hoverStart_ = 0;
    bool tooltipShown_ = false;
    bool trackingMouse_ = false;
    bool focused_ = false;
    bool caretOn_ = true;
    double caretStart_ = 0;
};

////////////////////////////////////////////////////////////////////////////////
// The Magic Pointer's state, input and animation

enum class PointerState { Off, Pointing, Pressed, Dragging };

InputOverlay g_overlay;
PointerCursors g_cursors;
HintPill g_pill;
GlowFrame g_frame;
Ripple g_ripple;
AskCard g_card;
ElementPicker g_picker;
ShakeDetector g_shake;

PointerState g_state = PointerState::Off;
HCURSOR g_currentCursor;
bool g_addingToCard;
bool g_revealPending;
bool g_releasingCapture;
bool g_escapeRegistered;
bool g_hotkeyRegistered;
POINT g_pressPoint;
double g_lastActivity;
double g_selectedAt;
float g_pointerScale = 1.0f;
HMONITOR g_pointerMonitor;
PickResult g_hover;
bool g_hoverValid;

POINT g_lastRawPoint{LONG_MIN, LONG_MIN};
HMONITOR g_shakeMonitor;
float g_shakeDpiScale = 1.0f;
HWINEVENTHOOK g_foregroundHook;
HWND g_shakePollingWindow;
HWND g_middleClickWindow;
std::wstring g_windhawkExecutable;
std::wstring g_windhawkUiDirectory;
constexpr UINT_PTR kShakePollingTimer = 1;

HANDLE g_timer;
HANDLE g_rippleTimer;
bool g_highResolutionTimer;
bool g_rippleTimerArmed;
bool g_timerArmed;
double g_timerDue;
double g_lastTick = -1e9;
// lv: 180 Hz. The original ticked its animations (hint pill, frame, card,
// overlay) on a fixed 60 Hz timer. Ticks now land just after each vblank:
// refresh period and phase from DWM, read again at most every 500 ms.
struct LvVsync {
    double base = 0, period = 1000.0 / 180.0, readAt = -1e9;
    void Read(double now) {
        if (now - readAt < 500.0) return;
        readAt = now;
        DWM_TIMING_INFO info{sizeof(info)};
        LARGE_INTEGER frequency;
        QueryPerformanceFrequency(&frequency);
        if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &info)) && info.qpcRefreshPeriod) {
            const double msPerTick = 1000.0 / static_cast<double>(frequency.QuadPart);
            base = static_cast<double>(info.qpcVBlank) * msPerTick;
            period = static_cast<double>(info.qpcRefreshPeriod) * msPerTick;
        }
    }
    // The first vblank after t, plus 0.5 ms so the frame is drawn for it.
    double After(double t) {
        Read(NowMs());
        return base + std::ceil((t - base) / period) * period + 0.5;
    }
};
LvVsync g_lvVsync;
LvFrameMeter g_lvMeter;  // lv: animation ticks, in lv-quadros.log.
// lv: a waitable timer in this background process keeps the 15.6 ms system
// tick (measured: 62 fps), so an animation frame instead waits for the
// compositor clock in the worker loop. It can return at once in windhawk.exe:
// under 3 ms, DwmFlush waits for the frame instead.
bool g_lvVsyncFrame;
LvFrameClock g_lvClock;  // lv: the shared 180 Hz clock (shared/lv-relogio.h).
void LvWaitVblank() { g_lvClock.Wait(); }
double LvFrameMs() { g_lvVsync.Read(NowMs()); return g_lvVsync.period; }
constexpr double kHintMs = 4500.0;

float PointerScaleAt(POINT pt) {
    DWORD baseSize = 32;
    DWORD size = sizeof(baseSize);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors",
                     L"CursorBaseSize", RRF_RT_REG_DWORD, nullptr, &baseSize,
                     &size) != ERROR_SUCCESS ||
        baseSize < 32 || baseSize > 256) {
        baseSize = 32;
    }
    const float scale =
        DpiScaleAt(pt) * (baseSize / 32.0f) * g_settings.pointerSize / 100.0f;
    return std::clamp(scale, 0.75f, 3.5f);
}

HCURSOR OverlayCursor() {
    return g_currentCursor ? g_currentCursor : LoadCursorW(nullptr, IDC_ARROW);
}

void UpdatePointerCursor(double now) {
    HCURSOR cursor = g_cursors.Current(now);
    if (cursor != g_currentCursor) {
        g_currentCursor = cursor;
        SetCursor(cursor);
    }
    g_cursors.ReleaseRetired(g_currentCursor);
}

void ArmTimer(double due, double now) {
    LARGE_INTEGER dueTime;
    dueTime.QuadPart = -std::max<LONGLONG>(1, static_cast<LONGLONG>((due - now) * 10000.0));
    SetWaitableTimer(g_timer, &dueTime, 0, nullptr, nullptr, FALSE);
    g_timerArmed = true;
    g_timerDue = due;
}

void RequestTick() {
    const double now = NowMs();
    const double due = std::max(now, g_lvVsync.After(g_lastTick + 1.0));  // lv: next vblank
    if (due - now <= LvFrameMs() + 1.0) {  // lv: the very next frame waits for the compositor.
        g_lvVsyncFrame = true;
        return;
    }
    if (g_timerArmed && g_timerDue <= due) {
        return;
    }
    ArmTimer(due, now);
}

void ArmRippleTimer(double due, double now) {
    LARGE_INTEGER dueTime;
    dueTime.QuadPart = -std::max<LONGLONG>(1, static_cast<LONGLONG>((due - now) * 10000.0));
    SetWaitableTimer(g_rippleTimer, &dueTime, 0, nullptr, nullptr, FALSE);
    g_rippleTimerArmed = true;
}

void RequestRippleTick() {
    if (!g_rippleTimer) {
        RequestTick();
        return;
    }
    if (!g_rippleTimerArmed) {
        const double now = NowMs();
        ArmRippleTimer(now + g_ripple.FrameMs(), now);
    }
}

bool AnythingActive() {
    return g_state != PointerState::Off || g_card.IsOpen() || g_card.Closing() ||
           g_frame.Visible() || g_pill.Visible() || g_overlay.Visible() ||
           g_ripple.Active();
}

void ArrangeLayers() {
    if (!g_layersChanged) {
        return;
    }
    g_layersChanged = false;
    const HWND order[] = {
        g_overlay.Hwnd(),     g_overlay.DimHwnd(), g_ripple.Hwnd(), g_frame.Hwnd(),
        g_pill.UnderlayHwnd(), g_pill.Hwnd(),       g_card.UnderlayHwnd(),
        g_card.Hwnd(),        g_flight.Hwnd(),
    };
    for (HWND hwnd : order) {
        if (hwnd && IsWindowVisible(hwnd)) {
            SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER);
        }
    }
}

void ShowHint(POINT pt, double now) {
    if (g_settings.hint) {
        g_pill.SetReach(g_cursors.Reach());
        g_pill.Show(pt, DpiScaleAt(pt), UseDarkTheme(), now);
    }
}

void RevealPointerHelpers(POINT pt, double now) {
    if (!g_revealPending) {
        return;
    }
    g_revealPending = false;
    if (g_state != PointerState::Pointing) {
        return;
    }
    ShowHint(pt, now);
    if (g_settings.highlight && g_picker.Start(g_messageWindow)) {
        g_picker.Request(pt);
    }
}

constexpr int kHotkeyTypeFirst = 64;

std::vector<int> g_typingHotkeys;
bool g_typingRegistered;
HKL g_typingLayout;

bool IsTypingKey(UINT vk) {
    return (vk >= '0' && vk <= '9') || (vk >= 'A' && vk <= 'Z') ||
           (vk >= VK_NUMPAD0 && vk <= VK_DIVIDE) ||
           (vk >= VK_OEM_1 && vk <= VK_OEM_3) ||
           (vk >= VK_OEM_4 && vk <= VK_OEM_8) || vk == VK_OEM_102;
}

std::wstring TypedText(UINT vk, UINT modifiers, HKL layout, bool capsLock) {
    BYTE state[256] = {};
    state[vk] = 0x80;
    if (modifiers & MOD_SHIFT) {
        state[VK_SHIFT] = 0x80;
    }
    if (capsLock) {
        state[VK_CAPITAL] = 1;
    }
    WCHAR buffer[8] = {};
    const UINT scan = MapVirtualKeyExW(vk, MAPVK_VK_TO_VSC, layout);
    const int count =
        ToUnicodeEx(vk, scan, state, buffer, ARRAYSIZE(buffer), 0x4, layout);
    std::wstring text;
    for (int i = 0; i < count; i++) {
        if (buffer[i] >= 0x20 && buffer[i] != 0x7F) {
            text += buffer[i];
        }
    }
    return text;
}

void UnregisterTypingKeys() {
    for (int id : g_typingHotkeys) {
        UnregisterHotKey(g_messageWindow, id);
    }
    g_typingHotkeys.clear();
    g_typingRegistered = false;
}

void RegisterTypingKeys() {
    g_typingRegistered = true;
    int id = kHotkeyTypeFirst;
    for (UINT vk = '0'; vk <= VK_OEM_102; vk++) {
        if (!IsTypingKey(vk)) {
            continue;
        }
        for (const UINT modifiers : {0u, static_cast<UINT>(MOD_SHIFT)}) {
            if (RegisterHotKey(g_messageWindow, id, modifiers, vk)) {
                g_typingHotkeys.push_back(id);
            }
            id++;
        }
    }
}

void UpdateTypingCapture() {
    const bool wanted = g_settings.typeToAsk && g_state == PointerState::Pointing &&
                        !g_addingToCard && g_messageWindow;
    if (wanted && !g_typingRegistered) {
        RegisterTypingKeys();
    } else if (!wanted && g_typingRegistered) {
        UnregisterTypingKeys();
    }
}

void TrackMiddleClick(USHORT buttons) {
    if (buttons & RI_MOUSE_MIDDLE_BUTTON_DOWN) {
        POINT pt;
        g_middleClickWindow =
            GetCursorPos(&pt) ? GetAncestor(WindowFromPoint(pt), GA_ROOT) : nullptr;
    } else if (buttons & (RI_MOUSE_LEFT_BUTTON_DOWN | RI_MOUSE_RIGHT_BUTTON_DOWN)) {
        g_middleClickWindow = nullptr;
    }
}

void StopAutoscroll() {
    const HWND window = std::exchange(g_middleClickWindow, nullptr);
    DWORD processId = 0;
    const DWORD thread =
        window && window == GetForegroundWindow() ? GetWindowThreadProcessId(window, &processId) : 0;
    if (!thread || processId == GetCurrentProcessId()) {
        return;
    }
    GUITHREADINFO info{sizeof(info)};
    const HWND target =
        GetGUIThreadInfo(thread, &info) && info.hwndFocus ? info.hwndFocus : window;
    constexpr WPARAM kUnassignedKey = 0xE8;
    PostMessageW(target, WM_KEYDOWN, kUnassignedKey, 1);
    PostMessageW(target, WM_KEYUP, kUnassignedKey, 0xC0000001);
}

void ActivatePointer(POINT pt, double now) {
    if (g_state != PointerState::Off) {
        g_cursors.StartPop(now);
        if (!g_pill.Visible() && !g_revealPending) {
            ShowHint(pt, now);
        }
        g_lastActivity = now;
        RequestTick();
        return;
    }
    if (g_card.IsOpen() && !g_addingToCard) {
        g_card.Close();
    }
    g_frame.HideNow();
    StopAutoscroll();
    {  // lv: the app in front, for the options that fit it (appActions).
        std::wstring path = ProcessPathOfWindow(GetAncestor(GetForegroundWindow(), GA_ROOT));
        const size_t slash = path.find_last_of(L"\\/");
        if (slash != std::wstring::npos) path = path.substr(slash + 1);
        for (wchar_t& c : path) c = towlower(c);
        if (path != L"windhawk.exe") g_lvSourceApp = path;
    }
    g_pointerScale = PointerScaleAt(pt);
    g_pointerMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    g_cursors.SetScale(g_pointerScale);
    const bool capturing =
        g_settings.ripple && g_ripple.Prepare(pt, DpiScaleAt(pt), g_messageWindow);
    now = NowMs();
    g_cursors.StartPop(now);
    g_overlay.Show(g_settings.dim);
    g_state = PointerState::Pointing;
    UpdatePointerCursor(now);
    g_escapeRegistered =
        RegisterHotKey(g_messageWindow, kHotkeyEscape, MOD_NOREPEAT, VK_ESCAPE);
    g_lastActivity = now;
    g_hoverValid = false;
    g_revealPending = true;
    if (g_settings.highlight) {
        g_picker.Start(g_messageWindow);
    }
    if (!capturing) {
        RevealPointerHelpers(pt, now);
    }
    UpdateTypingCapture();
    RequestTick();
}

void DeactivatePointer(double now, bool keepFrame) {
    if (g_state == PointerState::Off) {
        return;
    }
    g_state = PointerState::Off;
    UpdateTypingCapture();
    g_revealPending = false;
    if (GetCapture() == g_overlay.Hwnd()) {
        g_releasingCapture = true;
        ReleaseCapture();
        g_releasingCapture = false;
    }
    if (g_escapeRegistered) {
        UnregisterHotKey(g_messageWindow, kHotkeyEscape);
        g_escapeRegistered = false;
    }
    g_pill.FadeOut(now);
    g_ripple.Stop();
    if (!keepFrame) {
        g_frame.FadeOut(now);
    }
    SetCursor(LoadCursorW(nullptr, IDC_ARROW));
    g_overlay.Hide();
    g_currentCursor = nullptr;
    g_cursors.Clear();
    POINT pt;
    if (GetCursorPos(&pt)) {
        SetCursorPos(pt.x, pt.y);
    }
    g_hoverValid = false;
    if (g_addingToCard) {
        g_addingToCard = false;
        g_card.Resume(now);
    }
    RequestTick();
}

void OnCardClosed() {
    if (g_frame.Visible() && g_frame.Style() == FrameStyle::Selected) {
        g_frame.FadeOut(NowMs());
        RequestTick();
    }
}

void BeginAddSelection() {
    if (!g_card.CanAddMore()) {
        return;
    }
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return;
    }
    g_card.Suspend();
    g_addingToCard = true;
    ActivatePointer(pt, NowMs());
}

void CompleteSelection(RECT rect, const std::wstring& text, double now) {
    const POINT center = RectCenter(rect);
    const RECT monitor = MonitorRectAt(center, false);
    IntersectRect(&rect, &rect, &monitor);
    const bool adding = g_addingToCard && g_card.IsOpen();
    g_addingToCard = false;
    if (IsRectEmpty(&rect)) {
        DeactivatePointer(now, false);
        if (adding) {
            g_card.Resume(now);
        }
        return;
    }

    g_frame.Conceal();
    g_pill.HideNow();
    g_ripple.Stop();
    DeactivatePointer(now, true);
    WaitForComposition();

    auto image = std::make_shared<Image>();
    if (!CaptureScreen(rect, *image)) {
        Wh_Log(L"Screen capture failed");
        g_frame.HideNow();
        if (adding) {
            g_card.Resume(now);
        }
        return;
    }
    now = NowMs();
    g_frame.Show(rect, FrameStyle::Selected, DpiScaleAt(center), now, false);
    g_selectedAt = now;

    Attachment attachment;
    std::shared_ptr<const Image> flying = image;
    attachment.image = std::move(image);
    attachment.text = text;
    if (adding) {
        g_card.AddAttachment(std::move(attachment), now);
    } else {
        g_card.Open(std::move(attachment), rect, now);
    }
    // lv: the selection flies into its thumbnail.
    RECT thumb;
    float radius;
    if (g_card.AttachmentCount() &&
        g_card.FlyInto(g_card.AttachmentCount() - 1, now, thumb, radius) &&
        g_flight.Launch(*flying, rect, thumb, radius)) {
        g_frame.HideNow();
        g_layersChanged = true;
    } else {
        g_card.Landed();  // No flight: show the thumbnail at once.
    }
    RequestTick();
}

RECT DragRect(POINT pt) {
    return {std::min(g_pressPoint.x, pt.x), std::min(g_pressPoint.y, pt.y),
            std::max(g_pressPoint.x, pt.x) + 1, std::max(g_pressPoint.y, pt.y) + 1};
}

void OnOverlayMouse(UINT message, POINT pt) {
    if (g_state == PointerState::Off) {
        return;
    }
    const double now = NowMs();
    g_lastActivity = now;
    switch (message) {
        case WM_MOUSEMOVE: {
            HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
            if (monitor != g_pointerMonitor) {
                g_pointerMonitor = monitor;
                const float scale = PointerScaleAt(pt);
                if (fabsf(scale - g_pointerScale) > 0.01f) {
                    g_pointerScale = scale;
                    g_cursors.SetScale(scale);
                    UpdatePointerCursor(now);
                }
            }
            g_pill.Follow(pt);
            if (g_state == PointerState::Pressed) {
                const LONG threshold = static_cast<LONG>(5 * DpiScaleAt(pt));
                if (labs(pt.x - g_pressPoint.x) > threshold ||
                    labs(pt.y - g_pressPoint.y) > threshold) {
                    g_state = PointerState::Dragging;
                    g_ripple.Stop();
                    g_pill.FadeOut(now);
                    g_hoverValid = false;
                }
            }
            if (g_state == PointerState::Dragging) {
                const RECT rect = DragRect(pt);
                g_overlay.SetSelection(rect, now);
                g_frame.Show(rect, FrameStyle::Drag, DpiScaleAt(pt), now, false);
            } else if (g_state == PointerState::Pointing && g_settings.highlight) {
                g_picker.Request(pt);
            }
            break;
        }

        case WM_LBUTTONDOWN:
            if (g_state == PointerState::Pointing) {
                g_state = PointerState::Pressed;
                g_pressPoint = pt;
                SetCapture(g_overlay.Hwnd());
            }
            break;

        case WM_LBUTTONUP: {
            const PointerState state = g_state;
            if (GetCapture() == g_overlay.Hwnd()) {
                g_releasingCapture = true;
                ReleaseCapture();
                g_releasingCapture = false;
            }
            if (state == PointerState::Dragging) {
                const RECT rect = DragRect(pt);
                if (rect.right - rect.left >= 8 && rect.bottom - rect.top >= 8) {
                    CompleteSelection(rect, L"", now);
                } else {
                    g_state = PointerState::Pointing;
                    g_overlay.ClearSelection();
                    g_frame.FadeOut(now);
                }
            } else if (state == PointerState::Pressed) {
                if (g_hoverValid && PtInRect(&g_hover.rect, pt)) {
                    const PickResult hover = g_hover;
                    CompleteSelection(hover.rect, hover.text, now);
                } else {
                    DeactivatePointer(now, false);
                }
            }
            break;
        }

        case WM_RBUTTONUP:
        case WM_MBUTTONUP:
            DeactivatePointer(now, false);
            break;

        case WM_CAPTURECHANGED:
            if (!g_releasingCapture && (g_state == PointerState::Pressed ||
                                        g_state == PointerState::Dragging)) {
                g_state = PointerState::Pointing;
                g_overlay.ClearSelection();
                g_frame.FadeOut(now);
            }
            break;
    }
    UpdateTypingCapture();
}

void OnRippleCapture(std::unique_ptr<RippleCaptureMessage> message) {
    if (!g_ripple.Owns(message->capture)) {
        return;
    }
    const double now = NowMs();
    bool reveal = message->complete;
    if (message->failed && !g_ripple.Active()) {
        g_ripple.Stop();
        reveal = true;
    } else if (message->first && g_state != PointerState::Off) {
        g_ripple.Launch(now, g_highResolutionTimer ? 0.0 : LvFrameMs());
        reveal = reveal || !g_ripple.Active();
        RequestRippleTick();
        RequestTick();
    }
    if (reveal) {
        POINT pt;
        if (GetCursorPos(&pt)) {
            RevealPointerHelpers(pt, now);
        }
    }
}

void OnPickResult(std::unique_ptr<PickResult> result) {
    if (g_state != PointerState::Pointing) {
        return;
    }
    const double now = NowMs();
    POINT pt;
    GetCursorPos(&pt);
    if (result->found && PtInRect(&result->rect, pt)) {
        RECT rect = result->rect;
        const RECT monitor = MonitorRectAt(pt, false);
        IntersectRect(&rect, &rect, &monitor);
        if (IsRectEmpty(&rect)) {
            return;
        }
        const bool same = g_hoverValid && EqualRect(&rect, &g_hover.rect);
        g_hover = *result;
        g_hover.rect = rect;
        g_hoverValid = true;
        if (!same || !g_frame.Visible()) {
            g_frame.Show(rect, FrameStyle::Hover, DpiScaleAt(pt), now, true);
        }
    } else if (result->id == g_picker.LatestId()) {
        g_hoverValid = false;
        g_frame.FadeOut(now);
    }
}

void OnTypedKey(UINT modifiers, UINT vk, double now) {
    if (!g_card.IsOpen()) {
        if (g_state != PointerState::Pointing || !g_settings.typeToAsk) {
            return;
        }
        const HWND foreground = GetForegroundWindow();
        g_typingLayout = GetKeyboardLayout(
            foreground ? GetWindowThreadProcessId(foreground, nullptr) : 0);
    }
    const std::wstring text =
        TypedText(vk, modifiers, g_typingLayout, (GetKeyState(VK_CAPITAL) & 1) != 0);
    if (g_card.IsOpen()) {
        g_card.AppendTyped(text, now);
        return;
    }
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return;
    }
    g_frame.HideNow();
    g_pill.HideNow();
    g_ripple.Stop();
    int spaceId = kHotkeyTypeFirst + 256;
    for (const UINT spaceModifiers : {0u, static_cast<UINT>(MOD_SHIFT)}) {
        if (RegisterHotKey(g_messageWindow, spaceId, spaceModifiers, VK_SPACE)) {
            g_typingHotkeys.push_back(spaceId);
        }
        spaceId++;
    }
    const RECT anchor{pt.x, pt.y, pt.x + 1, pt.y + 1};
    g_card.OpenTyped(anchor, text, now);
    DeactivatePointer(now, false);
    RequestTick();
}

void OnShake(POINT pt) {
    const double now = NowMs();
    if (g_state == PointerState::Off) {
        if (!CanSummonNow()) {
            return;
        }
        if (ShakeExcludedAt(pt)) {
            Wh_Log(L"Shake ignored: excluded app");
            return;
        }
    }
    Wh_Log(L"Shake at %d,%d", pt.x, pt.y);
    ActivatePointer(pt, now);
}

// lv: the card closes with a click anywhere outside it (it never takes the
// click: the click still goes where it was made).
void CloseCardOnClickOutside(HRAWINPUT input) {
    if (!g_card.Shown() || g_state != PointerState::Off) return;
    RAWINPUT raw{};
    UINT size = sizeof(raw);
    if (GetRawInputData(input, RID_INPUT, &raw, &size, sizeof(RAWINPUTHEADER)) == static_cast<UINT>(-1) ||
        raw.header.dwType != RIM_TYPEMOUSE) {
        return;
    }
    const USHORT flags = raw.data.mouse.usButtonFlags;
    if (!(flags & (RI_MOUSE_LEFT_BUTTON_DOWN | RI_MOUSE_RIGHT_BUTTON_DOWN |
                   RI_MOUSE_MIDDLE_BUTTON_DOWN))) {
        return;
    }
    POINT pt;
    RECT card;
    if (GetCursorPos(&pt) && GetWindowRect(g_card.PanelHwnd(), &card) && !PtInRect(&card, pt)) {
        g_card.Close();
    }
}

// lv: Esc closes the card while it's on screen, wherever the focus is.
bool g_cardEscapeRegistered = false;

void SyncCardEscape() {
    const bool want = g_card.Shown() && g_state == PointerState::Off;
    if (want == g_cardEscapeRegistered) return;
    g_cardEscapeRegistered =
        want ? RegisterHotKey(g_messageWindow, kHotkeyCardEscape, MOD_NOREPEAT, VK_ESCAPE) != FALSE
             : (UnregisterHotKey(g_messageWindow, kHotkeyCardEscape), false);
}

void OnRawMouseInput() {
    if (!g_settings.shake) {
        return;
    }
    POINT pt;
    if (!GetCursorPos(&pt) ||
        (pt.x == g_lastRawPoint.x && pt.y == g_lastRawPoint.y)) {
        return;  // Clicks, the wheel, and movement that didn't move the cursor.
    }
    g_lastRawPoint = pt;
    if (AnyMouseButtonDown()) {
        g_shake.Clear();
        return;
    }
    HMONITOR monitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (monitor != g_shakeMonitor) {
        g_shakeMonitor = monitor;
        g_shakeDpiScale = GetMonitorDpi(monitor) / 96.0f;
    }
    if (g_shake.AddPoint(NowMs(), pt, g_shakeDpiScale)) {
        g_shake.Clear();
        OnShake(pt);
    }
}

void OnHotkey(int id, LPARAM lParam) {
    const double now = NowMs();
    if (id >= kHotkeyTypeFirst) {
        OnTypedKey(LOWORD(lParam), HIWORD(lParam), now);
        return;
    }
    if (id == kHotkeyEscape) {
        DeactivatePointer(now, false);
        return;
    }
    if (id == kHotkeyCardEscape) {
        g_card.Close();
        return;
    }
    if (id != kHotkeyActivate) {
        return;
    }
    if (g_state != PointerState::Off) {
        DeactivatePointer(now, false);
        return;
    }
    CURSORINFO cursorInfo{};
    cursorInfo.cbSize = sizeof(cursorInfo);
    if (GetCursorInfo(&cursorInfo) && (cursorInfo.flags & CURSOR_SHOWING)) {
        ActivatePointer(cursorInfo.ptScreenPos, now);
    }
}

bool IsWindhawkUiWindow(HWND hwnd) {
    if (!hwnd || g_windhawkExecutable.empty()) {
        return false;
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    if (!processId || processId == GetCurrentProcessId()) {
        return false;
    }
    const std::wstring path = ProcessPathOfWindow(hwnd);
    return !path.empty() &&
           (_wcsicmp(path.c_str(), g_windhawkExecutable.c_str()) == 0 ||
            (!g_windhawkUiDirectory.empty() &&
             path.size() > g_windhawkUiDirectory.size() &&
             _wcsnicmp(path.c_str(), g_windhawkUiDirectory.c_str(),
                       g_windhawkUiDirectory.size()) == 0));
}

void RefreshShakePolling() {
    const HWND foreground = GetForegroundWindow();
    const HWND target = g_settings.shake && !g_stopping &&
                                IsWindhawkUiWindow(foreground)
                            ? foreground
                            : nullptr;
    if (target == g_shakePollingWindow) {
        return;
    }
    if (g_shakePollingWindow) {
        KillTimer(g_messageWindow, kShakePollingTimer);
        g_shakePollingWindow = nullptr;
    }
    g_shake.Clear();
    g_lastRawPoint = {LONG_MIN, LONG_MIN};
    if (target && g_messageWindow) {
        // Sample only while Windhawk's UI is foreground, providing a fallback
        // if background raw mouse input is unavailable. The normal handler
        // deduplicates raw and sampled positions and keeps all safety checks.
        if (SetTimer(g_messageWindow, kShakePollingTimer, 16, nullptr)) {
            g_shakePollingWindow = target;
        } else {
            Wh_Log(L"Windhawk UI shake timer failed: %u", GetLastError());
        }
    }
}

void CALLBACK ForegroundChanged(HWINEVENTHOOK, DWORD event, HWND, LONG, LONG,
                                DWORD, DWORD) {
    if (event == EVENT_SYSTEM_FOREGROUND && g_messageWindow && !g_stopping) {
        PostMessageW(g_messageWindow, WM_APP_FOREGROUND, 0, 0);
    }
}

void StopShakeMonitoring() {
    if (g_foregroundHook) {
        UnhookWinEvent(g_foregroundHook);
        g_foregroundHook = nullptr;
    }
    if (g_shakePollingWindow) {
        KillTimer(g_messageWindow, kShakePollingTimer);
        g_shakePollingWindow = nullptr;
    }
    g_shake.Clear();
    g_lastRawPoint = {LONG_MIN, LONG_MIN};
}

void ConfigureShakeMonitoring() {
    if (!g_settings.shake || g_stopping) {
        StopShakeMonitoring();
        return;
    }
    if (g_windhawkExecutable.empty()) {
        WCHAR executable[MAX_PATH];
        const DWORD length = GetModuleFileNameW(nullptr, executable, ARRAYSIZE(executable));
        if (length && length < ARRAYSIZE(executable)) {
            g_windhawkExecutable.assign(executable, length);
            const size_t slash = g_windhawkExecutable.find_last_of(L"\\/");
            if (slash != std::wstring::npos) {
                g_windhawkUiDirectory = g_windhawkExecutable.substr(0, slash + 1) + L"UI\\";
            }
        }
    }
    if (!g_foregroundHook) {
        g_foregroundHook = SetWinEventHook(
            EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
            ForegroundChanged, 0, 0, WINEVENT_OUTOFCONTEXT);
        if (!g_foregroundHook) {
            Wh_Log(L"Foreground monitoring failed: %u", GetLastError());
        }
    }
    RefreshShakePolling();
}

void OnDisplayChanged() {
    const double now = NowMs();
    DeactivatePointer(now, false);
    g_frame.HideNow();
}

void RegisterActivationHotkey() {
    if (g_hotkeyRegistered) {
        UnregisterHotKey(g_messageWindow, kHotkeyActivate);
        g_hotkeyRegistered = false;
    }
    if (g_settings.hotkey.empty()) {
        return;
    }
    UINT modifiers;
    UINT key;
    if (!ParseHotkey(g_settings.hotkey, modifiers, key)) {
        Wh_Log(L"Couldn't understand the shortcut \"%s\"", g_settings.hotkey.c_str());
        return;
    }
    g_hotkeyRegistered = RegisterHotKey(g_messageWindow, kHotkeyActivate,
                                        modifiers | MOD_NOREPEAT, key);
    if (!g_hotkeyRegistered) {
        Wh_Log(L"The shortcut %s is taken by another app (error %u)",
               g_settings.hotkey.c_str(), GetLastError());
    }
}

void ApplySettings(const Settings& settings) {
    const double now = NowMs();
    DeactivatePointer(now, false);
    g_ripple.Stop();
    g_settings = settings;
    ClearUnavailableModels();
    SetLanguage(g_settings.language);
    g_glow = ParseGlowColor(g_settings.glowColor);
    g_styleVersion++;
    g_cursors.Clear();
    g_cursors.SetCustom(LoadCustomCursor(g_settings.customCursor));
    g_shake.Configure(g_settings.sensitivity);
    ConfigureShakeMonitoring();
    RegisterActivationHotkey();
    g_card.OnSettingsChanged(now);
}

double TickAll(double now) {
    double next = std::min(CleanupGeminiFiles(now), CleanupLensPages(now));
    if (g_state != PointerState::Off) {
        UpdatePointerCursor(now);
        next = std::min(next, g_cursors.NextChange(now));
        POINT cursorPosition;
        if (g_revealPending && !g_ripple.Capturing() && GetCursorPos(&cursorPosition)) {
            RevealPointerHelpers(cursorPosition, now);
        }
        if (g_pill.Visible() && now - g_pill.ShownAt() >= kHintMs) {
            g_pill.FadeOut(now);
        } else if (g_pill.Visible()) {
            next = std::min(next, kHintMs - (now - g_pill.ShownAt()));
        }
        if (g_settings.timeoutSec > 0 && g_state == PointerState::Pointing) {
            const double timeout = g_settings.timeoutSec * 1000.0;
            const double idle = now - g_lastActivity;
            if (idle >= timeout) {
                DeactivatePointer(now, false);
            } else {
                next = std::min(next, timeout - idle);
            }
        }
    }

    if (g_state == PointerState::Off && g_frame.Visible() &&
        g_frame.Style() == FrameStyle::Selected) {
        const double age = now - g_selectedAt;
        const bool working = g_card.IsOpen() && g_card.IsWaiting();
        if (age > 1200.0 && (!working || age > 12000.0)) {
            g_frame.FadeOut(now);
        }
    }

    next = std::min(next, g_overlay.Tick(now));
    if (!g_rippleTimer) {
        next = std::min(next, g_ripple.Tick(now));
    }
    next = std::min(next, g_pill.Tick(now));
    next = std::min(next, g_frame.Tick(now));
    next = std::min(next, g_card.Tick(now));
    return next;
}

void OnTimer() {
    g_timerArmed = false;
    const double now = NowMs();
    g_lastTick = now;
    g_lvMeter.Begin();
    const double next = TickAll(now);
    ArrangeLayers();
    g_lvMeter.End();
    if (next > 50.0) g_lvMeter.Report(L"animação");  // lv: nothing animating now.
    if (next < 1e8) {
        const double finished = NowMs();
        // lv: an animation frame waits for the next vblank, not 16.7 ms.
        if (next <= LvFrameMs()) g_lvVsyncFrame = true;
        else ArmTimer(std::max(now + next, finished), finished);
    }
}

void OnRippleTimer() {
    g_rippleTimerArmed = false;
    const double now = NowMs();
    const double next = g_ripple.Tick(now);
    if (next < 1e8) {
        const double finished = NowMs();
        ArmRippleTimer(std::max(now + next, finished), finished);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Worker thread

HANDLE g_workerThread;
HANDLE g_workerReadyEvent;

LRESULT CALLBACK LayerWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void Shutdown() {
    g_flight.Release();
    StopShakeMonitoring();
    const double now = NowMs();
    DeactivatePointer(now, false);
    UnregisterTypingKeys();
    g_card.Destroy();
    g_frame.Destroy();
    g_ripple.Destroy();
    g_pill.Destroy();
    g_overlay.Destroy();
    g_picker.Stop();
    g_cursors.Clear();
    if (g_hotkeyRegistered) {
        UnregisterHotKey(g_messageWindow, kHotkeyActivate);
        g_hotkeyRegistered = false;
    }
    RAWINPUTDEVICE device{};
    device.usUsagePage = 0x01;  // HID_USAGE_PAGE_GENERIC
    device.usUsage = 0x02;      // HID_USAGE_GENERIC_MOUSE
    device.dwFlags = RIDEV_REMOVE;
    device.hwndTarget = nullptr;
    RegisterRawInputDevices(&device, 1, sizeof(device));
}

LRESULT CALLBACK MessageWndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_INPUT: {
            CloseCardOnClickOutside(reinterpret_cast<HRAWINPUT>(lParam));
            RAWINPUT input;
            UINT size = sizeof(input);
            if (GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT, &input,
                                &size, sizeof(RAWINPUTHEADER)) != static_cast<UINT>(-1) &&
                input.header.dwType == RIM_TYPEMOUSE) {
                TrackMiddleClick(input.data.mouse.usButtonFlags);
            }
            OnRawMouseInput();
            break;  // DefWindowProc still has to clean up the input.
        }

        case WM_HOTKEY:
            OnHotkey(static_cast<int>(wParam), lParam);
            return 0;

        case WM_TIMER:
            if (wParam == kShakePollingTimer && g_shakePollingWindow) {
                if (GetForegroundWindow() != g_shakePollingWindow) {
                    RefreshShakePolling();
                } else {
                    OnRawMouseInput();
                }
            }
            return 0;

        case WM_APP_FOREGROUND:
            RefreshShakePolling();
            return 0;

        case WM_APP_SETTINGS: {
            std::unique_ptr<Settings> settings(reinterpret_cast<Settings*>(lParam));
            ApplySettings(*settings);
            return 0;
        }

        case WM_APP_PICK:
            OnPickResult(std::unique_ptr<PickResult>(reinterpret_cast<PickResult*>(lParam)));
            return 0;

        case WM_APP_RIPPLE:
            OnRippleCapture(std::unique_ptr<RippleCaptureMessage>(
                reinterpret_cast<RippleCaptureMessage*>(lParam)));
            return 0;

        case WM_APP_AI:
            g_card.OnAiMessage(
                std::unique_ptr<AiMessage>(reinterpret_cast<AiMessage*>(lParam)),
                NowMs());
            return 0;

        case WM_APP_BROWSER:
            g_card.OnBrowserHandoff(
                std::unique_ptr<BrowserHandoffMessage>(reinterpret_cast<BrowserHandoffMessage*>(lParam)),
                NowMs());
            return 0;

        case WM_APP_TEMP_FILE:
            RequestTick();
            return 0;

        case WM_APP_OCR: {
            std::unique_ptr<OcrResultMessage> result(
                reinterpret_cast<OcrResultMessage*>(lParam));
            g_card.OnOcrResult(result->attachmentId, std::move(result->text), NowMs());
            return 0;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            Shutdown();
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

bool RegisterWindowClasses() {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.hInstance = g_instance;

    wc.lpfnWndProc = MessageWndProc;
    wc.lpszClassName = kMessageWindowClass;
    if (!RegisterClassExW(&wc)) {
        return false;
    }

    wc.lpfnWndProc = LayerWndProc;
    wc.lpszClassName = kLayerWindowClass;
    if (!RegisterClassExW(&wc)) {
        return false;
    }

    wc.lpfnWndProc = InputOverlay::WndProc;
    wc.lpszClassName = kOverlayWindowClass;
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    if (!RegisterClassExW(&wc)) {
        return false;
    }

    {
        WNDCLASSEXW flight = wc;
        flight.lpfnWndProc = SelectionFlight::WndProc;
        flight.lpszClassName = kFlightWindowClass;
        flight.hbrBackground = nullptr;
        RegisterClassExW(&flight);
    }

    wc.lpfnWndProc = AskCard::WndProc;
    wc.lpszClassName = kCardWindowClass;
    wc.style = CS_DBLCLKS;
    wc.hbrBackground = nullptr;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    return RegisterClassExW(&wc) != 0;
}

void UnregisterWindowClasses() {
    UnregisterClassW(kMessageWindowClass, g_instance);
    UnregisterClassW(kLayerWindowClass, g_instance);
    UnregisterClassW(kOverlayWindowClass, g_instance);
    UnregisterClassW(kCardWindowClass, g_instance);
    UnregisterClassW(kFlightWindowClass, g_instance);
}

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

DWORD WINAPI WorkerThreadProc(LPVOID) {
    const HRESULT coInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_fonts.Init();
    g_glow = ParseGlowColor(g_settings.glowColor);

    auto fail = [&](PCWSTR what) {
        Wh_Log(L"%s failed: %u", what, GetLastError());
        StopShakeMonitoring();
        if (g_messageWindow) {
            DestroyWindow(g_messageWindow);
            g_messageWindow = nullptr;
        }
        UnregisterWindowClasses();
        if (SUCCEEDED(coInit)) {
            CoUninitialize();
        }
        SetEvent(g_workerReadyEvent);
        return 1;
    };

    if (!RegisterWindowClasses()) {
        return fail(L"RegisterClassExW");
    }
    g_messageWindow = CreateWindowExW(0, kMessageWindowClass, L"", 0, 0, 0, 0, 0,
                                      HWND_MESSAGE, nullptr, g_instance, nullptr);
    if (!g_messageWindow) {
        return fail(L"CreateWindowExW");
    }

    g_timer = CreateWaitableTimerExW(nullptr, nullptr,
                                     CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                     TIMER_ALL_ACCESS);
    g_highResolutionTimer = g_timer != nullptr;
    if (!g_timer) {
        g_timer = CreateWaitableTimerExW(nullptr, nullptr, 0, TIMER_ALL_ACCESS);
    }
    if (!g_timer) {
        return fail(L"CreateWaitableTimerExW");
    }
    // lv: no timer of its own for the ripple: it is drawn on the GPU now and
    // ticks with the other animations, on the compositor clock (TickAll).
    g_rippleTimer = nullptr;

    RAWINPUTDEVICE device{};
    device.usUsagePage = 0x01;  // HID_USAGE_PAGE_GENERIC
    device.usUsage = 0x02;      // HID_USAGE_GENERIC_MOUSE
    device.dwFlags = RIDEV_INPUTSINK;
    device.hwndTarget = g_messageWindow;
    if (!RegisterRawInputDevices(&device, 1, sizeof(device))) {
        CloseHandle(g_timer);
        g_timer = nullptr;
        if (g_rippleTimer) {
            CloseHandle(g_rippleTimer);
            g_rippleTimer = nullptr;
        }
        return fail(L"RegisterRawInputDevices");
    }

    if (!g_overlay.Create()) {
        Wh_Log(L"Couldn't create the overlay: %u", GetLastError());
    }
    g_shake.Configure(g_settings.sensitivity);
    ConfigureShakeMonitoring();
    RegisterActivationHotkey();
    SetEvent(g_workerReadyEvent);
    g_cursors.SetCustom(LoadCustomCursor(g_settings.customCursor));

    const HANDLE timers[2] = {g_timer, g_rippleTimer};
    const DWORD timerCount = g_rippleTimer ? 2 : 1;
    bool running = true;
    while (running) {
        DWORD result;
        if (g_lvVsyncFrame) {  // lv: an animation frame, on the compositor clock.
            g_lvVsyncFrame = false;
            LvWaitVblank();
            OnTimer();
            result = WAIT_OBJECT_0 + timerCount;  // As if input woke the loop.
        } else {
            result = MsgWaitForMultipleObjectsEx(
                timerCount, timers, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        }
        if (result > WAIT_OBJECT_0 + timerCount) {
            Wh_Log(L"MsgWaitForMultipleObjectsEx failed: %u", GetLastError());
            break;
        }
        const bool timerDue =
            result == WAIT_OBJECT_0 || WaitForSingleObject(g_timer, 0) == WAIT_OBJECT_0;
        const bool rippleDue =
            g_rippleTimer && (result == WAIT_OBJECT_0 + 1 ||
                              WaitForSingleObject(g_rippleTimer, 0) == WAIT_OBJECT_0);
        if (timerDue) {
            OnTimer();
        }
        if (rippleDue) {
            OnRippleTimer();
        }
        bool tick = false;
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }
            if (msg.message != WM_INPUT) {
                tick = true;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (running && tick && AnythingActive()) {
            RequestTick();
        }
        if (running) {
            ArrangeLayers();
            SyncCardEscape();
        }
    }

    if (g_messageWindow && IsWindow(g_messageWindow)) {
        DestroyWindow(g_messageWindow);  // Only if the loop failed.
    }
    g_messageWindow = nullptr;
    g_fonts.Clear();
    g_emoji.Clear();
    ClearMathFonts();
    CloseHandle(g_timer);
    g_timer = nullptr;
    if (g_rippleTimer) {
        CloseHandle(g_rippleTimer);
        g_rippleTimer = nullptr;
    }
    UnregisterWindowClasses();
    if (SUCCEEDED(coInit)) {
        CoUninitialize();
    }
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    g_instance = GetModuleHandleW(nullptr);
    g_settings = LoadSettings();
    g_lastAssistant = std::clamp(Wh_GetIntValue(L"lastAssistant", 1), 0, 1);  // lv: Claude first.
    SetLanguage(g_settings.language);

    WCHAR storage[MAX_PATH];
    if (Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) {
        g_storageDir = storage;
    }
    if (!g_storageDir.empty()) {
        CreateDirectoryW(g_storageDir.c_str(), nullptr);
        DeleteExpiredGeminiFiles();
        DeleteOldLensPages(false);
    }

    g_workerReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_workerReadyEvent) {
        return FALSE;
    }
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_workerThread) {
        return FALSE;
    }
    HANDLE handles[] = {g_workerReadyEvent, g_workerThread};
    WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE, INFINITE);
    if (g_messageWindow) PostMessageW(g_messageWindow, WM_APP_TEMP_FILE, 0, 0);
    return g_messageWindow != nullptr;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    PostOwned(g_messageWindow, WM_APP_SETTINGS,
              std::make_unique<Settings>(LoadSettings()));
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    g_stopping = true;
    if (g_messageWindow) {
        PostMessageW(g_messageWindow, WM_CLOSE, 0, 0);
    }
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 5000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    for (int i = 0; i < 40 && g_helperThreads > 0; i++) {
        Sleep(50);
    }
    if (g_helperThreads == 0) {
        CloseApiSession();
    }
    DeleteExpiredGeminiFiles(true);
    DeleteOldLensPages(true);
}

bool g_isToolModProcessLauncher;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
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
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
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
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

////////////////////////////////////////////////////////////////////////////////
// Translations

const TextEntry kTexts_pt_BR[] = {
    {Str::HintText, L"Selecione qualquer coisa para perguntar ao {0}"},
    {Str::HintTextTyping, L"Selecione qualquer coisa ou comece a digitar para perguntar ao {0}"},
    {Str::Close, L"Fechar"},
    {Str::AskInGemini, L"Perguntar ao Gemini"},
    {Str::AskInClaude, L"Perguntar ao Claude"},
    {Str::SearchWithLens, L"Pesquisar com o Google Lens"},
    {Str::TranslateTo, L"Traduzir para: {0}"},
    {Str::CopyImage, L"Copiar imagem"},
    {Str::CopyText, L"Copiar texto"},
    {Str::AddSelection, L"Adicionar outra seleção"},
    {Str::WhatIsThis, L"O que é isto?"},
    {Str::ExplainThis, L"Explique isto"},
    {Str::SummarizeThis, L"Resuma isto"},
    {Str::AskPlaceholder, L"Pergunte sobre sua seleção…"},
    {Str::AskAnythingPlaceholder, L"Pergunte qualquer coisa…"},
    {Str::FollowUpPlaceholder, L"Faça outra pergunta…"},
    {Str::Thinking, L"Pensando…"},
    {Str::Copy, L"Copiar"},
    {Str::SelectAll, L"Selecionar tudo"},
    {Str::NoApiKeyHint, L"Adicione uma chave de API do Gemini, do ChatGPT ou do Claude nas configurações do mod para receber respostas aqui mesmo."},
    {Str::ImageCopied, L"Imagem copiada"},
    {Str::ImageCopyFailed, L"Não foi possível copiar a imagem"},
    {Str::ImageCopyRetry, L"Não foi possível copiar a imagem. Tente novamente."},
    {Str::ReadingText, L"Ainda lendo o texto…"},
    {Str::NoTextFound, L"Nenhum texto encontrado na seleção"},
    {Str::TextCopied, L"Texto copiado"},
    {Str::TextCopyFailed, L"Não foi possível copiar o texto"},
    {Str::AnswerCopied, L"Resposta copiada"},
    {Str::AnswerCopyFailed, L"Não foi possível copiar a resposta"},
    {Str::OpeningLens, L"Abrindo o Google Lens no seu navegador…"},
    {Str::OpeningGeminiOne, L"Abrindo o Gemini e anexando sua imagem…"},
    {Str::OpeningGeminiMany, L"Abrindo o Gemini e anexando suas imagens…"},
    {Str::OpeningGeminiText, L"Abrindo o Gemini e adicionando sua pergunta…"},
    {Str::ClickBoxToAttach, L"Clique na caixa de mensagem do Gemini e pressione Ctrl+V para anexar a imagem."},
    {Str::Stopped, L"Interrompido."},
    {Str::StoppedEarly, L"Interrompido antes de a resposta terminar."},
    {Str::RequestFailed, L"Não foi possível iniciar a solicitação."},
    {Str::DraftAddedOne, L"A imagem foi adicionada. Digite sua pergunta no Gemini."},
    {Str::DraftAddedMany, L"As imagens foram adicionadas. Digite sua pergunta no Gemini."},
    {Str::QuestionInGemini, L"Sua pergunta já está no Gemini."},
    {Str::DraftPartial, L"Imagens confirmadas: {0} de {1}. Confira o Gemini e adicione as demais com Ctrl+V na caixa de mensagem dele."},
    {Str::ClipboardChangedOne, L"A área de transferência mudou antes de a imagem poder ser colada: use Copiar imagem e depois pressione Ctrl+V no Gemini."},
    {Str::ClipboardChangedMany, L"A área de transferência mudou antes de as imagens poderem ser coladas. Pergunte novamente no Gemini para tentar de novo."},
    {Str::IfNotAttachedOne, L"Se a imagem não estiver anexada, clique na caixa de mensagem do Gemini e pressione Ctrl+V."},
    {Str::IfNotAttachedMany, L"Se as imagens não estiverem anexadas, clique na caixa de mensagem do Gemini e pressione Ctrl+V."},
    {Str::ClickBoxOne, L"Clique na caixa de mensagem do Gemini e pressione Ctrl+V para anexar a imagem. Sua pergunta é mantida aqui."},
    {Str::ClickBoxMany, L"Clique na caixa de mensagem do Gemini e pressione Ctrl+V para anexar as imagens. Sua pergunta é mantida aqui."},
    {Str::ClickBoxText, L"Clique na caixa de mensagem do Gemini e digite sua pergunta. Sua pergunta é mantida aqui."},
    {Str::BrowserFailedOne, L"Não foi possível abrir o navegador. A imagem foi copiada; cole-a no Gemini com Ctrl+V."},
    {Str::BrowserFailedMany, L"Não foi possível abrir o navegador. As imagens foram copiadas; cole-as no Gemini com Ctrl+V."},
    {Str::BrowserFailedText, L"Não foi possível abrir o navegador."},
    {Str::PageUnreadable, L"O Magic Pointer não conseguiu ler a página no seu navegador. Se houver um aviso aberto sobre ela, feche-o e clique em Perguntar ao Gemini novamente."},
    {Str::ErrKeyInvalid, L"Sua chave de API do {0} não é válida. Verifique-a nas configurações do mod."},
    {Str::ErrKeyForbidden, L"Esta chave de API não pode usar o {0} (403). Verifique a chave nas configurações do mod."},
    {Str::ErrModelMissing, L"O modelo \"{0}\" não está disponível para sua chave. Escolha outro modelo nas configurações do mod."},
    {Str::ErrNoFreeQuota, L"Seu plano do Gemini não tem cota gratuita para \"{0}\". Escolha o modelo Rápido nas configurações do mod ou adicione faturamento à sua chave."},
    {Str::ErrNoCredit, L"O crédito da sua conta do {0} acabou. Adicione crédito ou uma forma de pagamento e tente novamente."},
    {Str::ErrTimeout, L"O {0} não respondeu a tempo. Tente novamente daqui a pouco."},
    {Str::ModelBusy, L"O modelo escolhido não está disponível no momento. Um modelo mais rápido está respondendo no lugar dele."},
    {Str::ErrRateLimit, L"Você atingiu o limite de solicitações do {0} por enquanto. Tente novamente daqui a pouco."},
    {Str::ErrServer, L"O {0} está com problemas no momento ({1}). Tente novamente daqui a pouco."},
    {Str::ErrGeneric, L"O {0} retornou um erro ({1})."},
    {Str::ErrNoConnection, L"Não foi possível receber a resposta do {0}. Verifique sua conexão com a Internet (erro {1}) e tente novamente."},
    {Str::ErrInterrupted, L"A conexão com o {0} foi interrompida e a resposta ficou incompleta (erro {1}). Tente novamente."},
    {Str::ErrInterruptedBy, L"O {0} interrompeu esta resposta: {1}"},
    {Str::ErrUnreadable, L"O {0} retornou uma resposta ilegível. Tente novamente."},
    {Str::ErrOutputLimit, L"O {0} atingiu o limite de tamanho e a resposta ficou incompleta. Tente pedir uma resposta mais curta."},
    {Str::ErrStoppedBecause, L"O {0} interrompeu a resposta ({1}). Tente reformular a pergunta."},
    {Str::ErrUnconfirmed, L"O {0} parou antes de confirmar que a resposta estava completa. Tente novamente."},
    {Str::ErrNoAnswer, L"O {0} não retornou nenhuma resposta. Tente reformular a pergunta."},
    {Str::ErrCouldntReach, L"Não foi possível acessar o {0}. Verifique sua conexão com a Internet (erro {1})."},
    {Str::ErrStreaming, L"O {0} retornou um erro de streaming."},
    {Str::LensSearching, L"Pesquisando com o Google Lens…"},
    {Str::LensUploadFailed, L"Não foi possível enviar automaticamente. A imagem está na área de transferência: cole-a em lens.google.com."},
};

const LanguageInfo kLanguageTable[] = {
    {L"en", L"English", L"English", false, false, nullptr, 0},
    {L"pt-BR", L"Portuguese", L"Português", false, false, kTexts_pt_BR, ARRAYSIZE(kTexts_pt_BR)},
};

const LanguageInfo* GetLanguages(size_t& count) {
    count = ARRAYSIZE(kLanguageTable);
    return kLanguageTable;
}
