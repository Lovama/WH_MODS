// ==WindhawkMod==
// @id              lv-fundo
// @name            Fundo animado (lv)
// @description     A sua foto atrás dos ícones, viva e devagar: estrelas cintilando, núcleo respirando, nuvens de sombra e gás ondulando, e uma deriva suave
// @version         1.1.1
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Fundo animado (lv)

Um papel de parede animado a partir de uma foto (feito para uma foto do céu,
como a Via Láctea): as estrelas cintilam, a luz do centro respira e
corre pela faixa, nuvens de sombra passam pela galáxia, o gás ondula e a foto
passeia bem devagar. Só o núcleo clareia;
o resto só escurece, e o preto continua preto (bom para OLED). A 180 Hz.

- Desenhado na GPU por um programa à parte, o `lv-fundo.exe`
  (`%LOCALAPPDATA%\Programs\lv-fundo`). Um erro nele não derruba a área de
  trabalho nem a barra.
- Fica atrás dos ícones, no lugar do papel de parede.
- Pausa sozinho quando a área de trabalho não aparece (janela maximizada,
  jogo em tela cheia, tela apagada, sessão travada) e volta quando ela aparece.

Desligar o mod fecha o programa e o papel de parede de sempre volta.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- image: ""
  $name: Imagem
  $description: O caminho de uma foto (JPG, PNG…). Vazio usa o papel de parede do Windows. Ela cobre a tela, centrada; o ideal é do tamanho da tela ou maior (4K numa tela 1080p fica mais nítida)
- twinkle: 100
  $name: Estrelas cintilando (%)
  $description: As estrelas perdem brilho e voltam, devagar, cada uma no seu ritmo (100 = até 75%); 0 desliga
- breath: 100
  $name: Respiração do núcleo (%)
  $description: O centro da galáxia clareia e volta, e a luz corre dele até as pontas da faixa (100 = até 15% mais claro, 300 = até 45%); 0 desliga
- breathSeconds: 12
  $name: Segundos de uma respiração
  $description: Quanto leva o núcleo para clarear e voltar (de 2 a 600)
- drift: 100
  $name: Deriva da foto (%)
  $description: A foto passeia bem devagar (menos de 1 px por segundo), com um zoom pequeno para não aparecer borda; 0 deixa parada
- waves: 100
  $name: Nuvens de sombra e gás (%)
  $description: Nuvens de sombra passam pela Via Láctea (100 = até 60% mais escuro) e as faixas de poeira ondulam. As estrelas não saem do lugar; 0 desliga
- speed: 100
  $name: Velocidade (%)
  $description: Do cintilar, das nuvens, do gás e da deriva (50 = metade, 1000 = dez vezes); a respiração segue os segundos acima
*/
// ==/WindhawkModSettings==

// This mod draws nothing. It runs in its own windhawk.exe process (a "tool mod", like Tema (lv)): it writes
// the settings to HKCU\Software\Lovama\Fundo, starts %LOCALAPPDATA%\Programs\lv-fundo\lv-fundo.exe (built from
// fundo/lv-fundo.cpp by tools/build-fundo.sh), starts it again if it ends (a crash, a new build), and closes
// it when the mod stops. After a settings change it posts the registered message "LvFundoChanged" to the
// program's hidden window (class LvFundoMsg). docs/CONEXOES.md describes the contract.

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

#include <algorithm>
#include <string>

namespace {

constexpr wchar_t kKey[] = L"Software\\Lovama\\Fundo";

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;
HANDLE g_stop, g_watcher;

void WriteSettings() {
    HKEY key;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) !=
        ERROR_SUCCESS) {
        Wh_Log(L"Não deu para gravar as configurações");
        return;
    }
    auto put = [&](const wchar_t* name, DWORD v) {
        RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof(v));
    };
    put(L"Twinkle", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"twinkle"), 0, 300)));
    put(L"Breath", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"breath"), 0, 300)));
    put(L"BreathSeconds", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"breathSeconds"), 2, 600)));
    put(L"Drift", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"drift"), 0, 300)));
    put(L"Waves", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"waves"), 0, 300)));
    put(L"Speed", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"speed"), 0, 1000)));
    std::wstring image;
    if (PCWSTR v = Wh_GetStringSetting(L"image")) {
        image = v;
        Wh_FreeStringSetting(v);
    }
    // Sem aspas em volta (o "Copiar como caminho" do Explorer põe).
    while (!image.empty() && (iswspace(image.back()) || image.back() == L'"')) image.pop_back();
    while (!image.empty() && (iswspace(image.front()) || image.front() == L'"')) image.erase(image.begin());
    RegSetValueExW(key, L"Image", 0, REG_SZ, reinterpret_cast<const BYTE*>(image.c_str()),
                   static_cast<DWORD>((image.size() + 1) * sizeof(wchar_t)));
    // As configurações do prisma e da poeira (versões anteriores) não servem mais.
    for (const wchar_t* old : {L"TurnSeconds", L"Rays", L"Beams", L"Swing", L"Background", L"Glass", L"Light",
                               L"Dust", L"Glow"})
        RegDeleteValueW(key, old);
    RegCloseKey(key);
    static const UINT msg = RegisterWindowMessageW(L"LvFundoChanged");
    if (HWND w = FindWindowW(L"LvFundoMsg", nullptr)) PostMessageW(w, msg, 0, 0);
}

std::wstring ExePath() {
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Programs\\lv-fundo\\lv-fundo.exe", path, MAX_PATH)) return L"";
    return path;
}

// Waits for the stop event for `ms`; true if the mod is stopping.
bool Stopping(DWORD ms) {
    return WaitForSingleObject(g_stop, ms) == WAIT_OBJECT_0;
}

void CloseProgram(HANDLE process) {
    if (HWND w = FindWindowW(L"LvFundoMsg", nullptr)) PostMessageW(w, WM_CLOSE, 0, 0);
    if (process && WaitForSingleObject(process, 3000) == WAIT_TIMEOUT) {
        Wh_Log(L"lv-fundo não fechou em 3 s: encerrando");
        TerminateProcess(process, 1);
    }
}

// Keeps lv-fundo.exe running while the mod is on. A copy that ends is started again (a new build ends the
// old one with --sair); 5 ends in 2 minutes is a crash loop: stop trying until the mod is reloaded.
void Watch() {
    DWORD ends[5] = {};
    int count = 0;
    bool missingLogged = false;
    while (!Stopping(0)) {
        HANDLE process = nullptr;
        if (HWND w = FindWindowW(L"LvFundoMsg", nullptr)) {
            DWORD pid = 0;
            GetWindowThreadProcessId(w, &pid);
            process = OpenProcess(SYNCHRONIZE | PROCESS_TERMINATE, FALSE, pid);
        }
        if (!process) {
            const std::wstring exe = ExePath();
            if (exe.empty() || GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES) {
                if (!missingLogged) Wh_Log(L"Sem %s (tools/build-fundo.sh): tentando de novo a cada 10 s", exe.c_str());
                missingLogged = true;
                if (Stopping(10000)) break;
                continue;
            }
            missingLogged = false;
            std::wstring cmd = L"\"" + exe + L"\"";
            STARTUPINFOW si{sizeof(si)};
            si.dwFlags = STARTF_FORCEOFFFEEDBACK;
            PROCESS_INFORMATION pi{};
            if (!CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS, nullptr,
                                nullptr, &si, &pi)) {
                LvHandlerFailed(L"Abrir lv-fundo.exe", __LINE__, HRESULT_FROM_WIN32(GetLastError()));
                if (Stopping(10000)) break;
                continue;
            }
            CloseHandle(pi.hThread);
            process = pi.hProcess;
            Wh_Log(L"lv-fundo ligado (pid %lu)", pi.dwProcessId);
        }
        HANDLE waits[2] = {g_stop, process};
        const DWORD r = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
        if (r == WAIT_OBJECT_0) {
            CloseProgram(process);
            CloseHandle(process);
            break;
        }
        DWORD code = 0;
        GetExitCodeProcess(process, &code);
        CloseHandle(process);
        Wh_Log(L"lv-fundo terminou (código %lu)", code);
        const DWORD now = GetTickCount();
        ends[count % 5] = now;
        count++;
        if (count >= 5 && now - ends[count % 5] < 120000) {
            LvHandlerFailed(L"lv-fundo caiu 5 vezes em 2 min", __LINE__, code);
            Stopping(INFINITE);
            break;
        }
        if (Stopping(1000)) break;
    }
}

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
    WriteSettings();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_watcher = LvThread(L"Vigia do lv-fundo", [] { Watch(); });
    // A process ends with its last thread: this one keeps it alive until the mod stops.
    if (HANDLE keep = CreateThread(nullptr, 0, KeepAlive, nullptr, 0, nullptr)) CloseHandle(keep);
    // The process's own main thread has nothing to do.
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
    if (g_role == Role::Tool) WriteSettings();
}

void Wh_ModUninit() {
    if (g_role != Role::Tool) return;
    if (g_stop) SetEvent(g_stop);
    if (g_watcher) WaitForSingleObject(g_watcher, 5000);
    ExitProcess(0);
}
