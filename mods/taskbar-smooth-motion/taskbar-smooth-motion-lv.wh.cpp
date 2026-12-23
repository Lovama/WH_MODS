// ==WindhawkMod==
// @id              taskbar-smooth-motion-lv
// @name            Taskbar Smooth Motion (lv)
// @description     Ícones da barra de tarefas deslizam ao abrir e fechar apps; o dock acompanha, e um sinal ao lado do risco mostra quem está fazendo som; tudo pela GPU
// @version         1.0-lv.10
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -lruntimeobject -luser32 -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Smooth Motion (lv)

Quando um app abre ou fecha, os ícones da barra de tarefas **deslizam** até
o novo lugar em vez de pular.

- Botões novos crescem e aparecem; os que fecham diminuem e somem.
- O fundo do dock (tema DockLike) estica e encolhe junto com os ícones.
- **Quem está fazendo som:** três barrinhas ao lado do risco do app, da cor
  dele. Calado, viram três pontos. Acompanham o risco quando ele cresce e
  encolhe.
- Tudo roda no compositor do Windows, pela GPU, no ritmo do monitor.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- slideIcons: true
  $name: Icons glide to their new place
- iconInOut: true
  $name: New buttons grow in, closing buttons fade out
- dockBackground: true
  $name: Dock background follows the icons
- hoverSpring: true
  $name: Icon grows under the mouse and shrinks when pressed (instant)
- soundSign: true
  $name: Three small bars beside the running indicator of the apps that are playing sound (dots when muted)
- durationMs: 320
  $name: Glide duration (ms)
- hoverScale: 108
  $name: Icon size under the mouse (%)
- pressScale: 88
  $name: Icon size while pressed (%)
- debugLog: false
  $name: Detailed log
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
// ==lv-shared lv-na-linha== (tools/shared.py copia shared/lv-na-linha.h; editar lá, não aqui)
// lv: roda uma função na linha de execução de uma janela, a partir do LAÇO DE MENSAGENS dela, e espera acabar.
//   LvOnWindowThread(janela, [](void* p) { ... }, p, &rodou, 200)
// Devolve true se a função rodou sem exceção. "rodou" diz se ela chegou a começar. O número é quanto esperar por uma
// linha ocupada antes de nem tentar (0: tenta de qualquer jeito; o descarregamento do mod usa 0). Mais um número limita
// a espera pela vez da função: só para um gancho que roda na partida do Explorer, quando a outra linha pode estar
// esperando pela nossa. Depois dele a função não roda mais.
//
// O RunFromWindowThread de costume dos mods do Windhawk roda a função dentro de um SendMessage. A linha da barra de
// tarefas atende mensagens enviadas também no MEIO do layout do XAML: com a barra escondida, cada mudança de largura
// da bandeja chama ShowWindow/SetWindowPos lá de dentro (TrayUI::InvisibleUnhide). Tirar um elemento da barra nessa
// hora deixava o laço do XAML com um filho já destruído e o Explorer caía (P-020). A mensagem postada só sai pelo
// laço de mensagens, nunca dentro de um layout. De quebra, ali o COM pode chamar outros processos (dentro de um
// SendMessage ele recusa: RPC_E_CANTCALLOUT_ININPUTSYNCCALL).
struct LvThreadCall {
    void (*proc)(void*);
    void* param;
    HANDLE done;
    bool ran = false, ok = false;
};

inline UINT LvThreadCallMessage() {
    static const UINT message = RegisterWindowMessageW(L"LvOnWindowThread");
    return message;
}

inline LRESULT CALLBACK LvThreadCallHook(int code, WPARAM wParam, LPARAM lParam) {
    auto msg = reinterpret_cast<MSG*>(lParam);
    // O wParam da mensagem é o endereço deste gancho: a cópia desta peça em outro mod não atende as nossas.
    if (code == HC_ACTION && (wParam & PM_REMOVE) && msg->message == LvThreadCallMessage() &&
        msg->wParam == reinterpret_cast<WPARAM>(&LvThreadCallHook)) {
        auto call = reinterpret_cast<LvThreadCall*>(msg->lParam);
        *msg = {};
        call->ran = true;
        try {
            call->proc(call->param);
            call->ok = true;
        } catch (...) {
            Wh_Log(L"exception in a call on another thread");
        }
        SetEvent(call->done);  // Daqui em diante "call" pode não existir mais.
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

inline bool LvOnWindowThread(HWND hwnd, void (*proc)(void*), void* param, bool* ran = nullptr, UINT probeMs = 200,
                             DWORD waitMs = INFINITE) {
    if (ran) *ran = false;
    const DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) {
        if (ran) *ran = true;
        try {
            proc(param);
            return true;
        } catch (...) {
            Wh_Log(L"exception in a call on this thread");
            return false;
        }
    }
    if (probeMs && !SendMessageTimeoutW(hwnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, probeMs, nullptr)) {
        Wh_Log(L"the window's thread is busy");
        return false;
    }
    LvThreadCall call{proc, param, CreateEventW(nullptr, TRUE, FALSE, nullptr)};
    HANDLE waits[2] = {call.done, OpenThread(SYNCHRONIZE, FALSE, tid)};
    // Enquanto espera, atende as mensagens enviadas às janelas desta linha: a outra pode estar esperando por elas.
    auto wait = [&waits](DWORD ms) {
        const ULONGLONG until = GetTickCount64() + ms;
        for (;;) {
            const ULONGLONG now = GetTickCount64();
            const DWORD left = ms == INFINITE ? INFINITE : now < until ? static_cast<DWORD>(until - now) : 0;
            const DWORD r = MsgWaitForMultipleObjectsEx(2, waits, left, QS_SENDMESSAGE, 0);
            if (r == WAIT_FAILED) return WaitForMultipleObjects(2, waits, FALSE, left);
            if (r != WAIT_OBJECT_0 + 2) return r;
            MSG m;
            PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE | PM_QS_SENDMESSAGE);
        }
    };
    HHOOK hook = call.done && waits[1] ? SetWindowsHookExW(WH_GETMESSAGE, LvThreadCallHook, nullptr, tid) : nullptr;
    // Para a linha, e não para a janela: uma mensagem de janela some se a janela for destruída antes.
    if (hook && PostThreadMessageW(tid, LvThreadCallMessage(), reinterpret_cast<WPARAM>(&LvThreadCallHook),
                                   reinterpret_cast<LPARAM>(&call))) {
        wait(waitMs);
    }
    if (hook) {
        UnhookWindowsHookEx(hook);
        // O evento é sinalizado de dentro do gancho: antes de voltar (e, quem sabe, descarregar esta DLL), espera a
        // linha sair dele. Ela só responde a uma mensagem enviada depois de voltar ao seu laço.
        HWND alive = IsWindow(hwnd) ? hwnd : nullptr;
        if (!alive) {
            EnumThreadWindows(tid, [](HWND h, LPARAM out) -> BOOL {
                *reinterpret_cast<HWND*>(out) = h;
                return FALSE;
            }, reinterpret_cast<LPARAM>(&alive));
        }
        if (alive) SendMessageTimeoutW(alive, WM_NULL, 0, 0, SMTO_NORMAL, 5000, nullptr);
        if (call.ran) wait(INFINITE);  // O limite acabou com ela já rodando: "call" é desta pilha.
    }
    if (waits[1]) CloseHandle(waits[1]);
    if (call.done) CloseHandle(call.done);
    if (ran) *ran = call.ran;
    return call.ok;
}
// ==/lv-shared lv-na-linha==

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

#include <windows.h>
#include <appmodel.h>
#include <audiopolicy.h>
#include <mmdeviceapi.h>
#include <propsys.h>
#include <shlobj.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace wfn = winrt::Windows::Foundation::Numerics;
namespace wuc = winrt::Windows::UI::Composition;
namespace xaml = winrt::Windows::UI::Xaml;
namespace xc = winrt::Windows::UI::Xaml::Controls;
namespace xh = winrt::Windows::UI::Xaml::Hosting;
namespace xi = winrt::Windows::UI::Xaml::Input;
namespace xm = winrt::Windows::UI::Xaml::Media;

using xaml::FrameworkElement;
using xaml::UIElement;
using xm::VisualTreeHelper;
using Microsoft::WRL::ComPtr;

namespace {

// ==lv-shared lv-som-app== (tools/shared.py copia shared/lv-som-app.h; editar lá, não aqui)
// lv: de qual botão da barra é este processo? O botão se chama "Appid: <AppUserModelID>"; um som é dele quando o processo que toca (ou um
// pai com o mesmo programa: Chrome, Discord; ou o dono de um ajudante sem janela: TIDALPlayer) tem esse nome: o do pacote, o de uma janela, o caminho do programa (também na forma
// "{pasta conhecida}\\resto") ou o do atalho fixado. Precisa de ComPtr, <vector>, <string>, <shlobj.h>, <propsys.h>, <appmodel.h> e -lshell32.
#include <tlhelp32.h>
struct KnownFolder { std::wstring path, guid; };
const std::vector<KnownFolder>& KnownFolders() {
    static const std::vector<KnownFolder> list = [] {
        static const GUID ids[] = {
            {0x6D809377, 0x6AF0, 0x444B, {0x89, 0x57, 0xA3, 0x77, 0x3F, 0x02, 0x20, 0x0E}},  // ProgramFilesX64
            {0x7C5A40EF, 0xA0FB, 0x4BFC, {0x87, 0x4A, 0xC0, 0xF2, 0xE0, 0xB9, 0xFA, 0x8E}},  // ProgramFilesX86
            {0x1AC14E77, 0x02E7, 0x4E5D, {0xB7, 0x44, 0x2E, 0xB1, 0xAE, 0x51, 0x98, 0xB7}},  // System
            {0xF38BF404, 0x1D43, 0x42F2, {0x93, 0x05, 0x67, 0xDE, 0x0B, 0x28, 0xFC, 0x23}},  // Windows
            {0x5CD7AEE2, 0x2219, 0x4A67, {0xB8, 0x5D, 0x6C, 0x9C, 0xE1, 0x56, 0x60, 0xCB}},  // UserProgramFiles
            {0xF1B32785, 0x6FBA, 0x4FCF, {0x9D, 0x55, 0x7B, 0x8E, 0x7F, 0x15, 0x70, 0x91}},  // LocalAppData
            {0x3EB685DB, 0x65F9, 0x4CF6, {0xA0, 0x3A, 0xE3, 0xEF, 0x65, 0x72, 0x9F, 0x3D}},  // RoamingAppData
        };
        std::vector<KnownFolder> out;
        for (const GUID& id : ids) {
            PWSTR path = nullptr;
            if (SUCCEEDED(SHGetKnownFolderPath(id, 0, nullptr, &path)) && path) {
                wchar_t guid[64];
                StringFromGUID2(id, guid, ARRAYSIZE(guid));
                out.push_back({path, guid});
            }
            CoTaskMemFree(path);
        }
        return out;
    }();
    return list;
}

bool SameId(const std::wstring& a, const std::wstring& b) { return !a.empty() && _wcsicmp(a.c_str(), b.c_str()) == 0; }

std::wstring ProcessPath(DWORD pid) {
    std::wstring out;
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t path[MAX_PATH * 2];
        DWORD n = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(h, 0, path, &n)) out.assign(path, n);
        CloseHandle(h);
    }
    return out;
}

bool ProcessHasId(DWORD pid, const std::wstring& aumid) {
    if (HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid)) {
        wchar_t id[130];  // APPLICATION_USER_MODEL_ID_MAX_LENGTH
        UINT32 len = ARRAYSIZE(id);
        const bool packaged = GetApplicationUserModelId(h, &len, id) == ERROR_SUCCESS;
        CloseHandle(h);
        if (packaged && SameId(id, aumid)) return true;
    }
    const std::wstring path = ProcessPath(pid);
    if (SameId(path, aumid)) return true;
    for (const auto& kf : KnownFolders()) {
        if (path.size() > kf.path.size() && _wcsnicmp(path.c_str(), kf.path.c_str(), kf.path.size()) == 0 &&
            SameId(kf.guid + path.substr(kf.path.size()), aumid)) {
            return true;
        }
    }
    struct Find { DWORD pid; const std::wstring* aumid; bool found; } find{pid, &aumid, false};
    EnumWindows([](HWND hwnd, LPARAM param) -> BOOL {
        auto& f = *reinterpret_cast<Find*>(param);
        DWORD owner = 0;
        GetWindowThreadProcessId(hwnd, &owner);
        if (owner != f.pid) return TRUE;
        ComPtr<IPropertyStore> store;
        if (FAILED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store)))) return TRUE;
        static const PROPERTYKEY kAppUserModelId = {
            {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(store->GetValue(kAppUserModelId, &value)) && value.vt == VT_LPWSTR && value.pwszVal &&
            SameId(value.pwszVal, *f.aumid)) {
            f.found = true;
        }
        PropVariantClear(&value);
        return f.found ? FALSE : TRUE;
    }, reinterpret_cast<LPARAM>(&find));
    return find.found;
}

// The program behind a button whose name comes from its shortcut: Opera's window says nothing about itself, and the
// taskbar calls it "OperaSoftware.OperaWebBrowser.…", as its pinned shortcut does.
std::wstring ShortcutTarget(const std::wstring& aumid) {
    ComPtr<IShellItem2> item;
    static const PROPERTYKEY kLinkTarget = {{0xB9B4B3FC, 0x2B51, 0x4A42, {0xB5, 0xD8, 0x32, 0x41, 0x46, 0xAF, 0xCF, 0x25}}, 2};
    PWSTR path = nullptr;
    std::wstring out;
    if (SUCCEEDED(SHCreateItemFromParsingName((L"shell:AppsFolder\\" + aumid).c_str(), nullptr, IID_PPV_ARGS(&item))) &&
        SUCCEEDED(item->GetString(kLinkTarget, &path)) && path && path[1] == L':')
        out = path;
    CoTaskMemFree(path);
    return out;
}

// The shortcut's own program, or the one its launcher keeps in a folder of its own (Discord, Claude: Update.exe or a
// small claude.exe above app-1.2.3\\claude.exe).
bool FromShortcut(const std::wstring& target, const std::wstring& exe) {
    if (target.empty() || exe.empty()) return false;
    if (SameId(target, exe)) return true;
    const size_t dir = target.rfind(L'\\') + 1, name = exe.rfind(L'\\') + 1;
    if (exe.size() <= dir || _wcsnicmp(target.c_str(), exe.c_str(), dir) != 0) return false;
    return SameId(target.substr(dir), exe.substr(name)) || SameId(target.substr(dir), L"Update.exe");
}

// Os processos de agora, com os pais.
struct LvProcesses {
    struct Proc { DWORD parent; std::wstring name; };
    std::vector<std::pair<DWORD, Proc>> list;

    LvProcesses() {
        const HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (snap == INVALID_HANDLE_VALUE) return;
        PROCESSENTRY32W pe{sizeof(pe)};
        for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe))
            list.push_back({pe.th32ProcessID, {pe.th32ParentProcessID, pe.szExeFile}});
        CloseHandle(snap);
    }
    const Proc* Find(DWORD pid) const {
        for (auto& p : list) if (p.first == pid) return &p.second;
        return nullptr;
    }
};

// A helper with a name of its own (TIDAL's sound comes from resources\\...\\TIDALPlayer.exe): it lives under its parent's folder
// and shows no window. A game under Steam's folder has a window, so it is never Steam's; what Windows' own folder holds is not Explorer's.
bool IsHelperOf(DWORD pid, DWORD parent) {
    const std::wstring exe = ProcessPath(pid), owner = ProcessPath(parent);
    const size_t dir = owner.rfind(L'\\') + 1;
    if (exe.empty() || !dir || exe.size() <= dir || _wcsnicmp(exe.c_str(), owner.c_str(), dir) != 0) return false;
    wchar_t windows[MAX_PATH];
    const UINT n = GetWindowsDirectoryW(windows, ARRAYSIZE(windows));
    if (n && n < ARRAYSIZE(windows) && _wcsnicmp(owner.c_str(), windows, n) == 0) return false;
    struct Find { DWORD pid; bool found; } find{pid, false};
    EnumWindows([](HWND hwnd, LPARAM param) -> BOOL {
        auto& f = *reinterpret_cast<Find*>(param);
        DWORD of = 0;
        GetWindowThreadProcessId(hwnd, &of);
        f.found = of == f.pid && IsWindowVisible(hwnd);
        return !f.found;
    }, reinterpret_cast<LPARAM>(&find));
    return !find.found;
}

// `target`: ShortcutTarget(aumid), guardado por quem chama.
bool ProcessOfApp(const LvProcesses& procs, DWORD pid, const std::wstring& aumid, const std::wstring& target) {
    const LvProcesses::Proc* self = procs.Find(pid);
    for (int depth = 0; depth < 4 && pid; depth++) {
        if (ProcessHasId(pid, aumid) || FromShortcut(target, ProcessPath(pid))) return true;
        const LvProcesses::Proc* info = procs.Find(pid);
        const LvProcesses::Proc* parent = info ? procs.Find(info->parent) : nullptr;
        // Only up through the same program (its helper processes), never to its launcher. A WebView2's sound is of the
        // program that shows it.
        const bool web = info && _wcsicmp(info->name.c_str(), L"msedgewebview2.exe") == 0;
        const bool same = parent && self && _wcsicmp(parent->name.c_str(), self->name.c_str()) == 0;
        const bool helper = parent && !web && !same && IsHelperOf(pid, info->parent);
        pid = parent && (web || same || helper) ? info->parent : 0;
        if (web || helper) self = parent;
    }
    return false;
}
// ==/lv-shared lv-som-app==

struct Settings {
    bool slideIcons = true;
    bool iconInOut = true;
    bool dockBackground = true;
    bool hoverSpring = true;
    bool soundSign = true;
    int durationMs = 320;
    float hoverScale = 1.08f;
    float pressScale = 0.88f;
    bool debugLog = false;
} g_settings;

#define LOGD(...)                  \
    do {                           \
        if (g_settings.debugLog) { \
            Wh_Log(__VA_ARGS__);   \
        }                          \
    } while (0)

std::atomic<bool> g_unloading;
std::atomic<HWND> g_taskbarWnd;

////////////////////////////////////////////////////////////////////////////////
// Getting to the taskbar's XAML (same route as Taskbar Styler / Island Media
// Controls: TaskbarHost holds the taskbar's root element).

using CTaskBand_GetTaskbarHost_t = void(WINAPI*)(void* pThis, void* result);
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void* pThis);
using Std_Ref_Decref_t = void(WINAPI*)(void* pThis);
using TrayUI_StartTaskbar_t = void(WINAPI*)(void* pThis);

void* CTaskBand_ITaskListWndSite_vftable;
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original;
Std_Ref_Decref_t Std_Ref_Decref_Original;
TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original;

HWND FindCurrentProcessTaskbarWnd() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hwnd, LPARAM param) -> BOOL {
            DWORD pid = 0;
            wchar_t className[64]{};
            if (GetWindowThreadProcessId(hwnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassNameW(hwnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(param) = hwnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

xaml::XamlRoot GetTaskbarXamlRoot(HWND taskbarWnd) {
    HWND taskSwWnd =
        reinterpret_cast<HWND>(GetPropW(taskbarWnd, L"TaskbandHWND"));
    if (!taskSwWnd) {
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(taskSwWnd, 0));
    if (!taskBand) {
        return nullptr;
    }
    void* taskBandForSite = taskBand;
    for (int i = 0; i < 20; ++i) {
        if (*reinterpret_cast<void**>(taskBandForSite) ==
            CTaskBand_ITaskListWndSite_vftable) {
            break;
        }
        taskBandForSite = reinterpret_cast<void**>(taskBandForSite) + 1;
        if (i == 19) {
            return nullptr;
        }
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForSite, taskbarHostSharedPtr);
    auto releaseTaskbarHost = [&] {
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
            taskbarHostSharedPtr[1] = nullptr;
        }
    };
    if (!taskbarHostSharedPtr[0] || !TaskbarHost_FrameHeight_Original) {
        releaseTaskbarHost();
        return nullptr;
    }

    // TaskbarHost::FrameHeight starts with "sub rsp, N; add rcx, OFFSET":
    // OFFSET is where TaskbarHost keeps its root element.
    const BYTE* bytes =
        reinterpret_cast<const BYTE*>(TaskbarHost_FrameHeight_Original);
    if (!(bytes[0] == 0x48 && bytes[1] == 0x83 && bytes[2] == 0xEC &&
          bytes[4] == 0x48 && bytes[5] == 0x83 && bytes[6] == 0xC1 &&
          bytes[7] <= 0x7F)) {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight code");
        releaseTaskbarHost();
        return nullptr;
    }
    size_t elementOffset = bytes[7];

    auto elementUnknown = *reinterpret_cast<IUnknown**>(
        reinterpret_cast<BYTE*>(taskbarHostSharedPtr[0]) + elementOffset);
    FrameworkElement taskbarElement{nullptr};
    if (elementUnknown) {
        elementUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                       winrt::put_abi(taskbarElement));
    }

    auto root = taskbarElement ? taskbarElement.XamlRoot() : nullptr;
    releaseTaskbarHost();
    return root;
}

using WindowThreadProc = void (*)(void* param);

////////////////////////////////////////////////////////////////////////////////
// Tree helpers.

FrameworkElement FindChildByName(FrameworkElement const& root,
                                 std::wstring_view name,
                                 int depth = 32) {
    if (!root || depth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child =
            VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
        if (!child) {
            continue;
        }
        if (child.Name() == name) {
            return child;
        }
        if (auto found = FindChildByName(child, name, depth - 1)) {
            return found;
        }
    }
    return nullptr;
}

template <typename T>
T FindChildOfType(FrameworkElement const& root, int depth = 8) {
    if (!root || depth <= 0) {
        return nullptr;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        auto child = VisualTreeHelper::GetChild(root, i);
        if (auto typed = child.try_as<T>()) {
            return typed;
        }
        if (auto fe = child.try_as<FrameworkElement>()) {
            if (auto found = FindChildOfType<T>(fe, depth - 1)) {
                return found;
            }
        }
    }
    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Animation helpers. Animations go through the element's composition
// properties (UIElement.StartAnimation on Translation/Scale/Opacity), so they
// run in the compositor at the display's refresh rate. A new animation starts
// from the property's current, possibly still animating value
// (this.StartingValue), so interrupted motion continues without a jump.

struct AnimationState {
    wuc::Compositor compositor{nullptr};
    wuc::CompositionEasingFunction glideEasing{nullptr};
    wuc::CompositionEasingFunction outEasing{nullptr};
};

AnimationState g_anim;

wf::TimeSpan Ms(double ms) {
    return wf::TimeSpan{(int64_t)(ms * 10000)};
}

float Snap(double value) {
    return (float)value;
}

// Elements whose composition properties Windows already drives through
// their handout visual: XAML refuses the UIElement properties there, so our
// animations go to the same handout visual (still on the GPU).
std::unordered_set<void*> g_handoutElements;

void StartElementAnimation(UIElement const& element,
                           PCWSTR property,
                           wuc::CompositionAnimation const& animation) {
    void* key = winrt::get_abi(element);
    animation.Target(property);
    if (!g_handoutElements.contains(key)) {
        try {
            element.StartAnimation(animation);
            return;
        } catch (...) {
            LOGD(L"UIElement.StartAnimation(%s) failed: %08X, using the "
                 L"handout visual",
                 property, winrt::to_hresult());
            g_handoutElements.insert(key);
        }
    }
    try {
        if (wcscmp(property, L"Translation") == 0) {
            xh::ElementCompositionPreview::SetIsTranslationEnabled(element,
                                                                   true);
        }
        xh::ElementCompositionPreview::GetElementVisual(element)
            .StartAnimation(property, animation);
    } catch (...) {
        LOGD(L"Visual.StartAnimation(%s) failed: %08X", property,
             winrt::to_hresult());
    }
}

void SetCenter(UIElement const& element, wfn::float3 center) {
    void* key = winrt::get_abi(element);
    if (!g_handoutElements.contains(key)) {
        try {
            element.CenterPoint(center);
            return;
        } catch (...) {
            g_handoutElements.insert(key);
        }
    }
    try {
        xh::ElementCompositionPreview::GetElementVisual(element).CenterPoint(
            center);
    } catch (...) {
    }
}

// Whether something other than this mod has moved the element (dragging a
// button): its translation is left alone then.
bool HasForeignTranslation(UIElement const& element) {
    if (g_handoutElements.contains(winrt::get_abi(element))) {
        return false;
    }
    try {
        auto own = element.Translation();
        return own.x != 0 || own.y != 0;
    } catch (...) {
        g_handoutElements.insert(winrt::get_abi(element));
        return false;
    }
}

// Glide from (current + offset) back to the layout position.
void AnimateTranslationFrom(UIElement const& element, wfn::float3 offset) {
    auto anim = g_anim.compositor.CreateVector3KeyFrameAnimation();
    anim.SetVector3Parameter(L"offset", offset);
    anim.InsertExpressionKeyFrame(0.0f, L"this.StartingValue + offset");
    anim.InsertKeyFrame(1.0f, wfn::float3{0, 0, 0}, g_anim.glideEasing);
    anim.Duration(Ms(g_settings.durationMs));
    StartElementAnimation(element, L"Translation", anim);
}

// Scale from (current * factor) back to the given end value.
void AnimateScaleFrom(UIElement const& element,
                      wfn::float3 factor,
                      wfn::float3 end,
                      double durationMs) {
    auto anim = g_anim.compositor.CreateVector3KeyFrameAnimation();
    anim.SetVector3Parameter(L"factor", factor);
    anim.InsertExpressionKeyFrame(0.0f, L"this.StartingValue * factor");
    anim.InsertKeyFrame(1.0f, end, g_anim.glideEasing);
    anim.Duration(Ms(durationMs));
    StartElementAnimation(element, L"Scale", anim);
}

void AnimateScaleFromTo(UIElement const& element,
                        wfn::float3 from,
                        wfn::float3 to,
                        double durationMs,
                        wuc::CompositionEasingFunction const& easing) {
    auto anim = g_anim.compositor.CreateVector3KeyFrameAnimation();
    anim.InsertKeyFrame(0.0f, from);
    anim.InsertKeyFrame(1.0f, to, easing);
    anim.Duration(Ms(durationMs));
    StartElementAnimation(element, L"Scale", anim);
}

void AnimateOpacityFromTo(UIElement const& element,
                          float from,
                          float to,
                          double durationMs,
                          wuc::CompositionEasingFunction const& easing) {
    auto anim = g_anim.compositor.CreateScalarKeyFrameAnimation();
    anim.InsertKeyFrame(0.0f, from);
    anim.InsertKeyFrame(1.0f, to, easing);
    anim.Duration(Ms(durationMs));
    StartElementAnimation(element, L"Opacity", anim);
}

// lv: hover and press change the size on the next frame (the pointer is
// always instant, and nothing springs).
void SnapScaleTo(UIElement const& element, float scale) {
    auto snap = g_anim.compositor.CreateVector3KeyFrameAnimation();
    snap.InsertKeyFrame(1.0f, wfn::float3{scale, scale, 1});
    snap.Duration(Ms(1));
    StartElementAnimation(element, L"Scale", snap);
}

// Puts an element back at rest: a 1 ms animation to the resting values
// replaces whatever ours left on it.
void ResetFacades(UIElement const& element) {
    try {
        auto t = g_anim.compositor.CreateVector3KeyFrameAnimation();
        t.InsertKeyFrame(1.0f, wfn::float3{0, 0, 0});
        t.Duration(Ms(1));
        StartElementAnimation(element, L"Translation", t);
        auto s = g_anim.compositor.CreateVector3KeyFrameAnimation();
        s.InsertKeyFrame(1.0f, wfn::float3{1, 1, 1});
        s.Duration(Ms(1));
        StartElementAnimation(element, L"Scale", s);
        auto o = g_anim.compositor.CreateScalarKeyFrameAnimation();
        o.InsertKeyFrame(1.0f, 1.0f);
        o.Duration(Ms(1));
        StartElementAnimation(element, L"Opacity", o);
    } catch (...) {
    }
}

////////////////////////////////////////////////////////////////////////////////
// Tracking the taskbar's buttons.

struct Rect {
    double x = 0, y = 0, w = 0, h = 0;
};

// Who is making sound (lv.8): three small bars beside the running indicator. A composition visual handed to the button, so
// the taskbar's layout never changes and the sign glides with its button.
enum class Sound { None, Playing, Muted };

struct SoundSign {
    wuc::ContainerVisual root{nullptr};
    wuc::SpriteVisual bars[3]{nullptr, nullptr, nullptr};
    wuc::CompositionColorBrush brush{nullptr};
    Sound state = Sound::None;
    wfn::float3 at{};
    winrt::Windows::UI::Color color{};
};

struct TrackedButton {
    std::wstring appId;  // "Appid: ..." without the prefix.
    SoundSign sign;
    FrameworkElement element{nullptr};
    FrameworkElement icon{nullptr};       // Image#Icon (hover, ghost).
    FrameworkElement indicator{nullptr};  // Rectangle#RunningIndicator.
    xm::ImageSource iconSource{nullptr};
    Rect rect;
    Rect iconRect;  // Relative to the button.
    bool indicatorShown = false;
    bool present = false;
    bool hovered = false;
    bool pressed = false;
    bool handlersAdded = false;
    UINT seenScan = 0;
};

struct TaskbarState {
    xaml::XamlRoot xamlRoot{nullptr};
    FrameworkElement root{nullptr};      // XamlRoot content.
    FrameworkElement repeater{nullptr};  // ItemsRepeater#TaskbarFrameRepeater
    xc::Panel rootGrid{nullptr};         // Its parent (TaskbarFrame RootGrid).
    FrameworkElement dock{nullptr};      // Taskbar.TaskbarBackground > Grid.
    xc::Canvas overlay{nullptr};         // Ghosts of closing buttons.
    Rect dockRect;
    bool dockKnown = false;
    double rootWidth = 0, rootHeight = 0;
    UINT scan = 0;
    bool baselineDone = false;
    winrt::event_token layoutUpdatedToken{};
    winrt::event_token unloadedToken{};
    std::unordered_map<void*, TrackedButton> buttons;
    UINT_PTR retryTimer = 0;
    int retryCount = 0;
};

TaskbarState* g_state;  // Only touched on the taskbar thread.

// Timers that remove ghosts; a DispatcherQueueTimer must stay referenced to
// tick.
std::vector<winrt::Windows::System::DispatcherQueueTimer> g_ghostTimers;

wf::IInspectable g_pointerEnteredHandler{nullptr};
wf::IInspectable g_pointerExitedHandler{nullptr};
wf::IInspectable g_pointerPressedHandler{nullptr};
wf::IInspectable g_pointerReleasedHandler{nullptr};
wf::IInspectable g_pointerCaptureLostHandler{nullptr};

bool RectOf(FrameworkElement const& element,
            UIElement const& relativeTo,
            Rect* rect) {
    try {
        // lv.6: the layout place, without this mod's own Translation on the
        // element. TransformToVisual counts it, so a button still gliding
        // looked moved again on the next layout pass and glided back: the
        // icons shook (+22, -22 px) when an app opened or closed. The
        // parent's place plus the element's layout offset leaves it out.
        auto parent = VisualTreeHelper::GetParent(element).try_as<UIElement>();
        wf::Point point;
        if (parent) {
            point = parent.TransformToVisual(relativeTo).TransformPoint({0, 0});
            auto offset = element.ActualOffset();
            point.X += offset.x;
            point.Y += offset.y;
        } else {
            point = element.TransformToVisual(relativeTo).TransformPoint({0, 0});
        }
        rect->x = point.X;
        rect->y = point.Y;
        rect->w = element.ActualWidth();
        rect->h = element.ActualHeight();
        return true;
    } catch (...) {
        return false;
    }
}

TrackedButton* FindTracked(wf::IInspectable const& sender) {
    if (!g_state || !sender) {
        return nullptr;
    }
    auto it = g_state->buttons.find(winrt::get_abi(
        sender.try_as<FrameworkElement>()));
    return it == g_state->buttons.end() ? nullptr : &it->second;
}

void UpdateHoverScale(TrackedButton& button) {
    if (!g_settings.hoverSpring || !button.icon) {
        return;
    }
    float target = button.pressed   ? g_settings.pressScale
                   : button.hovered ? g_settings.hoverScale
                                    : 1.0f;
    double w = button.icon.ActualWidth(), h = button.icon.ActualHeight();
    SetCenter(button.icon, wfn::float3{Snap(w / 2), Snap(h / 2), 0});
    SnapScaleTo(button.icon, target);
}

void CreatePointerHandlers() {
    if (g_pointerEnteredHandler) {
        return;
    }
    auto onEnter = [](wf::IInspectable const& sender,
                      xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->hovered = true;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    auto onExit = [](wf::IInspectable const& sender,
                     xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->hovered = false;
                b->pressed = false;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    auto onPress = [](wf::IInspectable const& sender,
                      xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->pressed = true;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    auto onRelease = [](wf::IInspectable const& sender,
                        xi::PointerRoutedEventArgs const&) {
        try {
            if (auto b = FindTracked(sender)) {
                b->pressed = false;
                UpdateHoverScale(*b);
            }
        } catch (...) {
        }
    };
    g_pointerEnteredHandler = winrt::box_value(xi::PointerEventHandler(onEnter));
    g_pointerExitedHandler = winrt::box_value(xi::PointerEventHandler(onExit));
    g_pointerPressedHandler = winrt::box_value(xi::PointerEventHandler(onPress));
    g_pointerReleasedHandler =
        winrt::box_value(xi::PointerEventHandler(onRelease));
    g_pointerCaptureLostHandler =
        winrt::box_value(xi::PointerEventHandler(onExit));
}

void AddPointerHandlers(TrackedButton& button) {
    if (button.handlersAdded) {
        return;
    }
    try {
        CreatePointerHandlers();
        auto& e = button.element;
        // handledEventsToo: the taskbar's buttons mark these as handled.
        e.AddHandler(UIElement::PointerEnteredEvent(), g_pointerEnteredHandler,
                     true);
        e.AddHandler(UIElement::PointerExitedEvent(), g_pointerExitedHandler,
                     true);
        e.AddHandler(UIElement::PointerPressedEvent(), g_pointerPressedHandler,
                     true);
        e.AddHandler(UIElement::PointerReleasedEvent(),
                     g_pointerReleasedHandler, true);
        e.AddHandler(UIElement::PointerCaptureLostEvent(),
                     g_pointerCaptureLostHandler, true);
        button.handlersAdded = true;
    } catch (...) {
        LOGD(L"AddHandler failed: %08X", winrt::to_hresult());
    }
}

void RemovePointerHandlers(TrackedButton& button) {
    if (!button.handlersAdded) {
        return;
    }
    try {
        auto& e = button.element;
        e.RemoveHandler(UIElement::PointerEnteredEvent(),
                        g_pointerEnteredHandler);
        e.RemoveHandler(UIElement::PointerExitedEvent(),
                        g_pointerExitedHandler);
        e.RemoveHandler(UIElement::PointerPressedEvent(),
                        g_pointerPressedHandler);
        e.RemoveHandler(UIElement::PointerReleasedEvent(),
                        g_pointerReleasedHandler);
        e.RemoveHandler(UIElement::PointerCaptureLostEvent(),
                        g_pointerCaptureLostHandler);
    } catch (...) {
    }
    button.handlersAdded = false;
}

// No BrushTransition on the button backgrounds: XAML only supports it
// between SolidColorBrush values, and the DockLike theme paints them with
// AcrylicBrush, so the first hover or state change made XAML throw and crash
// explorer (Windows.UI.Xaml.dll 0xc000027b). The hover highlight stays
// instant.

// Windows parks the buttons of closed apps and rebuilds their insides for the next one.
bool IsInside(xaml::DependencyObject part, FrameworkElement const& button) {
    for (int depth = 0; part && depth < 12; depth++) {
        if (part == button) {
            return true;
        }
        part = VisualTreeHelper::GetParent(part);
    }
    return false;
}

void FillButtonParts(TrackedButton& button) {
    // lv.8 (P-049): until here, from the fifth app opened and closed on, this mod kept animating parts no longer on the screen.
    if (button.icon && !IsInside(button.icon, button.element)) {
        button.icon = nullptr;
    }
    if (button.indicator && !IsInside(button.indicator, button.element)) {
        button.indicator = nullptr;
    }
    if (!button.icon) {
        button.icon = FindChildByName(button.element, L"Icon", 6);
        if (button.icon && !button.icon.try_as<xc::Image>()) {
            // Only Image icons: other kinds (animated Start logo) keep their
            // own animations.
            button.icon = nullptr;
        }
    }
    if (!button.indicator) {
        button.indicator =
            FindChildByName(button.element, L"RunningIndicator", 6);
    }
    // lv: the icon and the running indicator are animated through their
    // handout visual from the start. Windows animates the icon's press
    // through GetElementVisual (SharedAnimations::StartItemPressedScaleAnimation);
    // once this mod had used the UIElement facades on it (hover/press scale,
    // right after Explorer starts), that call failed with E_ACCESSDENIED and
    // Explorer went down (0xc000027b) on the first press of a taskbar button.
    // The key is the IUIElement pointer, as StartElementAnimation sees it
    // (a FrameworkElement's own pointer is another interface).
    if (button.icon) {
        g_handoutElements.insert(winrt::get_abi(button.icon.as<UIElement>()));
    }
    if (button.indicator) {
        g_handoutElements.insert(
            winrt::get_abi(button.indicator.as<UIElement>()));
    }
    if (button.icon) {
        if (auto image = button.icon.try_as<xc::Image>()) {
            if (auto source = image.Source()) {
                button.iconSource = source;
            }
        }
        RectOf(button.icon, button.element, &button.iconRect);
    }
}

void SpawnGhost(TrackedButton const& button) {
    if (!g_state->overlay || !button.iconSource || button.iconRect.w <= 0) {
        return;
    }
    Rect overlayRect;
    if (!RectOf(g_state->overlay, g_state->root, &overlayRect)) {
        return;
    }
    try {
        xc::Image ghost;
        ghost.Source(button.iconSource);
        ghost.Width(button.iconRect.w);
        ghost.Height(button.iconRect.h);
        ghost.Stretch(xm::Stretch::Uniform);
        ghost.IsHitTestVisible(false);
        xc::Canvas::SetLeft(ghost,
                            button.rect.x + button.iconRect.x - overlayRect.x);
        xc::Canvas::SetTop(ghost,
                           button.rect.y + button.iconRect.y - overlayRect.y);
        g_state->overlay.Children().Append(ghost);
        ghost.CenterPoint(wfn::float3{Snap(button.iconRect.w / 2),
                                      Snap(button.iconRect.h / 2), 0});
        double duration = std::max(120.0, g_settings.durationMs * 0.7);
        AnimateScaleFromTo(ghost, {1, 1, 1}, {0.6f, 0.6f, 1}, duration,
                           g_anim.outEasing);
        AnimateOpacityFromTo(ghost, 1, 0, duration, g_anim.outEasing);

        // Remove it once the animation is over.
        auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
        if (queue) {
            auto timer = queue.CreateTimer();
            timer.Interval(Ms(duration + 40));
            timer.IsRepeating(false);
            xc::Canvas overlay = g_state->overlay;
            timer.Tick([ghost, overlay](auto const& sender, auto const&) {
                try {
                    uint32_t index;
                    if (overlay.Children().IndexOf(ghost, index)) {
                        overlay.Children().RemoveAt(index);
                    }
                } catch (...) {
                }
                sender.Stop();
                std::erase(g_ghostTimers, sender);
            });
            timer.Start();
            g_ghostTimers.push_back(timer);
        }
    } catch (...) {
        LOGD(L"Ghost failed: %08X", winrt::to_hresult());
    }
}

// Only the buttons (Start, search, apps, overflow...), not the system tray
// when Windows puts it in the same row: its position follows the tray's
// width, which the island mod animates on its own.
bool IsAnimatedButton(FrameworkElement const& element) {
    auto name = winrt::get_class_name(element);
    std::wstring_view view(name);
    return view.starts_with(L"Taskbar.") &&
           view.find(L"Button") != std::wstring_view::npos;
}

bool IsElementShown(FrameworkElement const& element, Rect const& rect) {
    if (element.Visibility() != xaml::Visibility::Visible) {
        return false;
    }
    if (rect.w <= 0.5 || rect.h <= 0.5) {
        return false;
    }
    // Recycled elements can be parked far outside the view.
    return std::abs(rect.x) < 20000 && std::abs(rect.y) < 20000;
}

void AnimateDock() {
    if (!g_settings.dockBackground || !g_state->dock) {
        return;
    }
    Rect rect;
    if (!RectOf(g_state->dock, g_state->root, &rect) || rect.w <= 1) {
        return;
    }
    if (g_state->dockKnown && g_state->baselineDone) {
        const Rect& old = g_state->dockRect;
        double oldCenter = old.x + old.w / 2;
        double newCenter = rect.x + rect.w / 2;
        double dx = oldCenter - newCenter;
        double sx = old.w / rect.w;
        if ((std::abs(dx) > 0.25 || std::abs(sx - 1) > 0.001) &&
            std::abs(dx) < 2000 && sx > 0.2 && sx < 5) {
            // Scale about the centre, so the corners stay put: a few percent
            // of stretch on an 8 px radius is invisible.
            SetCenter(g_state->dock,
                wfn::float3{Snap(rect.w / 2), Snap(rect.h / 2), 0});
            AnimateTranslationFrom(g_state->dock, {Snap(dx), 0, 0});
            AnimateScaleFrom(g_state->dock, {Snap(sx), 1, 1}, {1, 1, 1},
                             g_settings.durationMs);
            LOGD(L"Dock: %.1f px, width %.1f -> %.1f", dx, old.w, rect.w);
        }
    }
    g_state->dockRect = rect;
    g_state->dockKnown = true;
}

// The indicator's place and width, for the sound sign. Its own growing and shrinking is Windows' (a scale on top of the layout, which
// jumps to the final width at once): a second animation here, until lv.7, multiplied that one and the line stretched to 37 px on its way
// from 16 to 6.
void ReadIndicator(TrackedButton& button) {
    if (!button.indicator) {
        return;
    }
    double width = button.indicator.ActualWidth();
    button.indicatorShown = button.indicator.Visibility() == xaml::Visibility::Visible && button.indicator.Opacity() > 0.01 && width > 0.5;
}

constexpr float kBarHeight[3] = {3, 5, 4};
constexpr float kBarWidth = 2, kBarStep = 3, kSignGap = 3;

std::map<std::wstring, Sound> g_sounds;  // By button. Taskbar thread.

void RemoveSign(TrackedButton& button) {
    if (!button.sign.root) {
        return;
    }
    button.sign = {};
    try {
        xh::ElementCompositionPreview::SetElementChildVisual(button.element, nullptr);
    } catch (...) {
        // The element is already gone.
    }
}

void UpdateSign(TrackedButton& button) {
    auto& sign = button.sign;
    auto found = g_sounds.find(button.appId);
    const Sound state = !g_settings.soundSign || found == g_sounds.end() ? Sound::None : found->second;
    if (state == Sound::None && sign.state == Sound::None) {
        return;
    }
    auto compositor = g_anim.compositor;
    const auto duration = Ms(g_settings.durationMs * 0.8);
    // Where, and in which color: the indicator's own.
    wfn::float3 at{(float)std::round(button.rect.w / 2 + kSignGap), (float)std::round(button.rect.h - 2), 0};
    winrt::Windows::UI::Color color{0xFF, 0x9A, 0x9A, 0x9A};
    if (Rect r; button.indicator && RectOf(button.indicator, button.element, &r) && r.w > 0.5 && r.h > 0.5) {
        at = {(float)std::round(r.x + (button.indicatorShown ? r.w : r.w / 2) + kSignGap), (float)std::round(r.y + r.h), 0};
        if (auto shape = button.indicator.try_as<xaml::Shapes::Shape>(); shape && button.indicatorShown) {
            if (auto fill = shape.Fill().try_as<xm::SolidColorBrush>()) {
                color = fill.Color();
                color.A = (uint8_t)(color.A * fill.Opacity());
            }
        }
    }
    if (!sign.root) {
        if (xh::ElementCompositionPreview::GetElementChildVisual(button.element)) {
            return;  // Someone else's: left alone.
        }
        sign.root = compositor.CreateContainerVisual();
        sign.brush = compositor.CreateColorBrush(color);
        for (int i = 0; i < 3; i++) {
            auto bar = compositor.CreateSpriteVisual();
            bar.Brush(sign.brush);
            bar.Size({kBarWidth, kBarHeight[i]});
            bar.Offset({i * kBarStep, -kBarHeight[i], 0});
            bar.CenterPoint({0, kBarHeight[i], 0});
            bar.Scale({1, 0, 1});
            sign.root.Children().InsertAtTop(bar);
            sign.bars[i] = bar;
        }
        sign.root.Opacity(0);
        xh::ElementCompositionPreview::SetElementChildVisual(button.element, sign.root);
    }
    if (sign.state == Sound::None) {  // Appears in place.
        sign.root.StopAnimation(L"Offset");
        sign.root.Offset(at);
        sign.brush.StopAnimation(L"Color");
        sign.brush.Color(color);
    } else {
        if (std::abs(at.x - sign.at.x) > 0.25f || std::abs(at.y - sign.at.y) > 0.25f) {
            auto move = compositor.CreateVector3KeyFrameAnimation();
            move.InsertKeyFrame(1, at, g_anim.glideEasing);
            move.Duration(Ms(200));  // Windows' own pace for the indicator.
            sign.root.StartAnimation(L"Offset", move);
        }
        if (color != sign.color) {
            auto tint = compositor.CreateColorKeyFrameAnimation();
            tint.InsertKeyFrame(1, color, g_anim.glideEasing);
            tint.Duration(Ms(200));
            sign.brush.StartAnimation(L"Color", tint);
        }
    }
    if (state != Sound::None) {
        sign.at = at;
        sign.color = color;
    }
    if (state == sign.state) {
        return;
    }
    LOGD(L"Som: %s %d", button.appId.c_str(), (int)state);
    sign.state = state;
    auto fade = compositor.CreateScalarKeyFrameAnimation();
    fade.InsertKeyFrame(1, state == Sound::None ? 0.0f : state == Sound::Muted ? 0.6f : 1.0f, g_anim.glideEasing);
    fade.Duration(duration);
    sign.root.StartAnimation(L"Opacity", fade);
    for (int i = 0; i < 3; i++) {
        auto grow = compositor.CreateVector3KeyFrameAnimation();
        grow.InsertKeyFrame(1, {1, state == Sound::Playing ? 1.0f : state == Sound::Muted ? 2 / kBarHeight[i] : 0.0f, 1}, g_anim.glideEasing);
        grow.Duration(duration);
        sign.bars[i].StartAnimation(L"Scale", grow);
    }
}

// The sound thread: which buttons it looks for, and what it found.
struct SoundWatch {
    std::mutex mutex;
    std::vector<std::wstring> ids;                               // The taskbar's buttons.
    winrt::Windows::System::DispatcherQueue queue{nullptr};      // The taskbar thread's.
    HANDLE wake = nullptr, quit = nullptr, thread = nullptr;     // `wake`: auto-reset.
    std::atomic<bool> renew{true}, devices{true};                // Sessions came or went; outputs did.
};
SoundWatch g_soundWatch;

// Windows tells everything: a new session, a play or a pause, the volume, a device. Nothing here does more than wake the thread.
struct SoundEvents final : IAudioSessionEvents, IAudioSessionNotification, IMMNotificationClient {
    std::atomic<ULONG> refs{1};
    HRESULT Tell(bool renew) {
        if (renew) g_soundWatch.renew = true;
        SetEvent(g_soundWatch.wake);
        return S_OK;
    }
    HRESULT Outputs() {
        g_soundWatch.devices = true;
        return Tell(true);
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID id, void** out) override {
        if (id == __uuidof(IUnknown) || id == __uuidof(IAudioSessionEvents)) *out = static_cast<IAudioSessionEvents*>(this);
        else if (id == __uuidof(IAudioSessionNotification)) *out = static_cast<IAudioSessionNotification*>(this);
        else if (id == __uuidof(IMMNotificationClient)) *out = static_cast<IMMNotificationClient*>(this);
        else return *out = nullptr, E_NOINTERFACE;
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG left = --refs;
        if (!left) delete this;
        return left;
    }
    HRESULT STDMETHODCALLTYPE OnDisplayNameChanged(LPCWSTR, LPCGUID) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnIconPathChanged(LPCWSTR, LPCGUID) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnSimpleVolumeChanged(float, BOOL, LPCGUID) override { return Tell(false); }
    HRESULT STDMETHODCALLTYPE OnChannelVolumeChanged(DWORD, float*, DWORD, LPCGUID) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnGroupingParamChanged(LPCGUID, LPCGUID) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnStateChanged(AudioSessionState state) override { return Tell(state == AudioSessionStateExpired); }
    HRESULT STDMETHODCALLTYPE OnSessionDisconnected(AudioSessionDisconnectReason) override { return Tell(true); }
    HRESULT STDMETHODCALLTYPE OnSessionCreated(IAudioSessionControl*) override { return Tell(true); }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return Outputs(); }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return Outputs(); }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return Outputs(); }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow, ERole, LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
};

// The compiler's headers only name it.
struct ISoundMeter : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
};
constexpr GUID kSoundMeterId{0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};

void SoundLoop() {
    struct Session {
        ComPtr<IAudioSessionControl> control;
        ComPtr<ISoundMeter> meter;
        ComPtr<ISimpleAudioVolume> volume;
        DWORD pid = 0;
        ULONGLONG loud = 0;  // When it last made a sound.
    };
    struct Owner {
        bool yes;
        ULONGLONG at;
    };
    ComPtr<IMMDeviceEnumerator> enumerator;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator)))) return;
    ComPtr<SoundEvents> events;
    events.Attach(new SoundEvents);
    enumerator->RegisterEndpointNotificationCallback(events.Get());
    std::vector<ComPtr<IAudioSessionManager2>> outputs;
    std::vector<Session> sessions;
    std::map<std::pair<DWORD, std::wstring>, Owner> owners;
    std::map<std::wstring, std::wstring> targets;
    std::map<std::wstring, Sound> told;
    auto drop = [&] {
        for (auto& s : sessions) s.control->UnregisterAudioSessionNotification(events.Get());
        sessions.clear();
    };
    auto dropOutputs = [&] {
        drop();
        for (auto& m : outputs) m->UnregisterSessionNotification(events.Get());
        outputs.clear();
    };
    const HANDLE waits[2] = {g_soundWatch.quit, g_soundWatch.wake};
    // A new session that starts to play between being listed and being listened to may never tell:
    // for a moment after each arrival the list is read again.
    ULONGLONG settle = 0;
    for (;;) {
        if (g_soundWatch.renew.exchange(false)) settle = GetTickCount64() + 1500;
        if (g_soundWatch.devices.exchange(false)) {
            dropOutputs();
            ComPtr<IMMDeviceCollection> devices;
            UINT count = 0;
            if (SUCCEEDED(enumerator->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &devices))) devices->GetCount(&count);
            for (UINT d = 0; d < count; d++) {
                ComPtr<IMMDevice> device;
                ComPtr<IAudioSessionManager2> manager;
                if (SUCCEEDED(devices->Item(d, &device)) &&
                    SUCCEEDED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(manager.GetAddressOf()))) &&
                    SUCCEEDED(manager->RegisterSessionNotification(events.Get()))) {
                    outputs.push_back(manager);
                }
            }
        }
        const bool settling = GetTickCount64() < settle;
        if (settling) {
            std::map<DWORD, ULONGLONG> loud;
            for (const auto& s : sessions) loud[s.pid] = std::max(loud[s.pid], s.loud);
            drop();
            for (auto& manager : outputs) {
                ComPtr<IAudioSessionEnumerator> list;
                int n = 0;
                if (FAILED(manager->GetSessionEnumerator(&list)) || FAILED(list->GetCount(&n))) continue;
                for (int i = 0; i < n; i++) {
                    Session s;
                    ComPtr<IAudioSessionControl2> more;
                    if (FAILED(list->GetSession(i, &s.control)) || FAILED(s.control.As(&more)) || more->IsSystemSoundsSession() == S_OK ||
                        FAILED(more->GetProcessId(&s.pid)) || !s.pid ||
                        FAILED(s.control->QueryInterface(kSoundMeterId, reinterpret_cast<void**>(s.meter.GetAddressOf()))) ||
                        FAILED(s.control.As(&s.volume)) || FAILED(s.control->RegisterAudioSessionNotification(events.Get()))) {
                        continue;
                    }
                    s.loud = loud[s.pid];
                    sessions.push_back(std::move(s));
                }
            }
            std::erase_if(owners, [&](const auto& o) {
                return std::none_of(sessions.begin(), sessions.end(), [&](const Session& s) { return s.pid == o.first.first; });
            });
        }
        std::vector<std::wstring> ids;
        {
            std::lock_guard lock(g_soundWatch.mutex);
            ids = g_soundWatch.ids;
        }
        const ULONGLONG now = GetTickCount64();
        std::map<std::wstring, Sound> states;
        std::unique_ptr<LvProcesses> processes;  // Only when there is someone new to place.
        bool open = false;
        for (auto& s : sessions) {
            AudioSessionState state{};
            if (FAILED(s.control->GetState(&state)) || state != AudioSessionStateActive) continue;
            open = true;
            BOOL mute = FALSE;
            float peak = 0;
            s.volume->GetMute(&mute);
            if (SUCCEEDED(s.meter->GetPeakValue(&peak)) && peak > 0.0001f) s.loud = now;
            // An open but silent sound (a game's menu, a paused page) is not "making sound"; short silences do not blink the sign.
            if (!mute && (!s.loud || now - s.loud > 2000)) continue;
            for (const auto& id : ids) {
                auto [owner, fresh] = owners.try_emplace({s.pid, id}, Owner{});
                if (fresh || (!owner->second.yes && now - owner->second.at > 15000)) {
                    if (!processes) processes = std::make_unique<LvProcesses>();
                    auto [target, unknown] = targets.try_emplace(id);
                    if (unknown) target->second = ShortcutTarget(id);
                    owner->second = {ProcessOfApp(*processes, s.pid, id, target->second), now};
                }
                if (!owner->second.yes) continue;
                Sound& to = states[id];
                if (to != Sound::Playing) to = mute ? Sound::Muted : Sound::Playing;
            }
        }
        if (states != told) {
            told = states;
            std::lock_guard lock(g_soundWatch.mutex);
            if (g_soundWatch.queue) {
                g_soundWatch.queue.TryEnqueue([states] { try {
                    g_sounds = states;
                    if (g_state) {
                        for (auto& [key, button] : g_state->buttons) {
                            if (button.present) UpdateSign(button);
                        }
                    }
                } catch (...) { LvHandlerFailed(L"Som", __LINE__, (unsigned)winrt::to_hresult().value); }
                });
            }
        }
        // Just after an arrival it looks again soon. With no sound open it sleeps until Windows tells; with one open, twice a second it asks whether it is heard.
        const DWORD r = WaitForMultipleObjects(2, waits, FALSE, settling ? 200 : open ? 500 : INFINITE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1 && WaitForSingleObject(g_soundWatch.quit, 40) == WAIT_OBJECT_0) break;  // Several come together.
    }
    dropOutputs();
    enumerator->UnregisterEndpointNotificationCallback(events.Get());
}

void StartSound() {
    auto& w = g_soundWatch;
    if (w.thread || !g_settings.soundSign) return;
    w.wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    w.quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    w.renew = w.devices = true;
    w.thread = LvThread(L"Barra: som", [] {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        SoundLoop();
        winrt::uninit_apartment();
    });
}

void StopSound() {
    auto& w = g_soundWatch;
    if (!w.thread) return;
    SetEvent(w.quit);
    WaitForSingleObject(w.thread, 10000);
    for (HANDLE* h : {&w.thread, &w.wake, &w.quit}) CloseHandle(std::exchange(*h, nullptr));
    winrt::Windows::System::DispatcherQueue queue{nullptr};
    {
        std::lock_guard lock(w.mutex);
        std::swap(queue, w.queue);
        w.ids.clear();
    }
    // lv: nothing of ours may be left in the taskbar's queue when this DLL goes (P-062). It is served in order: once this
    // one ran, so did the others. The caller then runs on that thread, so this one has returned too.
    if (HANDLE ran = queue ? CreateEventW(nullptr, TRUE, FALSE, nullptr) : nullptr) {
        try {
            if (!queue.TryEnqueue([ran] { SetEvent(ran); }) || WaitForSingleObject(ran, 5000) == WAIT_OBJECT_0) CloseHandle(ran);
        } catch (...) {
        }
    }
}

void ScanButtons() {
    auto& state = *g_state;
    state.scan++;

    // A resized taskbar (DPI, monitor, settings) moves everything: take the
    // new layout as it is.
    double rootWidth = state.root.ActualWidth();
    double rootHeight = state.root.ActualHeight();
    bool resized = std::abs(rootWidth - state.rootWidth) > 0.5 ||
                   std::abs(rootHeight - state.rootHeight) > 0.5;
    state.rootWidth = rootWidth;
    state.rootHeight = rootHeight;
    bool animate = state.baselineDone && !resized;

    struct Change {
        TrackedButton* button;
        double dx, dy;
        bool isNew;
    };
    std::vector<Change> changes;
    int appeared = 0, disappeared = 0;
    std::vector<std::wstring> soundIds;

    int count = VisualTreeHelper::GetChildrenCount(state.repeater);
    for (int i = 0; i < count; ++i) {
        auto element = VisualTreeHelper::GetChild(state.repeater, i)
                           .try_as<FrameworkElement>();
        if (!element || !IsAnimatedButton(element)) {
            continue;
        }
        Rect rect;
        if (!RectOf(element, state.root, &rect)) {
            continue;
        }
        void* key = winrt::get_abi(element);
        auto [it, inserted] = state.buttons.try_emplace(key);
        TrackedButton& button = it->second;
        if (inserted) {
            button.element = element;
        }
        button.seenScan = state.scan;

        bool shown = IsElementShown(element, rect);
        if (!shown) {
            if (button.present) {
                disappeared++;
                if (animate && g_settings.iconInOut) {
                    SpawnGhost(button);
                }
            }
            button.present = false;
            RemoveSign(button);
            continue;
        }

        FillButtonParts(button);
        if (g_settings.hoverSpring) {
            AddPointerHandlers(button);
        }

        if (!button.present) {
            appeared++;
            changes.push_back({&button, 0, 0, true});
        } else {
            double dx = button.rect.x - rect.x;
            double dy = button.rect.y - rect.y;
            if ((std::abs(dx) > 0.25 || std::abs(dy) > 0.25) &&
                std::abs(dx) < 3000 && std::abs(dy) < 3000) {
                changes.push_back({&button, dx, dy, false});
            }
        }
        ReadIndicator(button);
        button.rect = rect;
        button.present = true;
        if (rect.x < -1000 || rect.y < -1000) {  // Closed, and parked by the taskbar around -10000 for the next app.
            RemoveSign(button);
            button.appId.clear();
        } else if (g_settings.soundSign) {
            std::wstring_view id;
            const auto name = xaml::Automation::AutomationProperties::GetAutomationId(element);
            if (std::wstring_view(name).starts_with(L"Appid: ")) {
                id = std::wstring_view(name).substr(7);
                while (!id.empty() && id.back() == L' ') id.remove_suffix(1);
            }
            if (button.appId != id) {
                RemoveSign(button);  // The same element, now another app's.
            }
            button.appId = id;
            if (!id.empty()) soundIds.push_back(button.appId);
            UpdateSign(button);
        }
    }

    // Buttons no longer in the repeater at all: closed.
    for (auto it = state.buttons.begin(); it != state.buttons.end();) {
        if (it->second.seenScan != state.scan) {
            if (it->second.present) {
                disappeared++;
                if (animate && g_settings.iconInOut) {
                    SpawnGhost(it->second);
                }
            }
            RemovePointerHandlers(it->second);
            RemoveSign(it->second);
            it = state.buttons.erase(it);
        } else {
            ++it;
        }
    }

    // Many buttons coming and going at once is the taskbar being rebuilt,
    // not apps opening: no animation then.
    if (appeared + disappeared > 4) {
        animate = false;
    }

    if (animate) {
        for (auto& change : changes) {
            auto& element = change.button->element;
            // Something else (dragging a button) owns its translation.
            if (HasForeignTranslation(element)) {
                continue;
            }
            if (change.isNew) {
                if (g_settings.iconInOut) {
                    auto& r = change.button->rect;
                    SetCenter(element,
                        wfn::float3{Snap(r.w / 2), Snap(r.h / 2), 0});
                    AnimateScaleFromTo(element, {0.6f, 0.6f, 1}, {1, 1, 1},
                                       g_settings.durationMs,
                                       g_anim.glideEasing);
                    AnimateOpacityFromTo(element, 0, 1,
                                         g_settings.durationMs * 0.75,
                                         g_anim.glideEasing);
                }
            } else if (g_settings.slideIcons) {
                AnimateTranslationFrom(
                    element, {Snap(change.dx), Snap(change.dy), 0});
            }
        }
        if (!changes.empty() || appeared || disappeared) {
            LOGD(L"Layout: %zu moved/new, %d appeared, %d gone",
                 changes.size(), appeared, disappeared);
        }
    }

    if (g_settings.soundSign) {
        std::sort(soundIds.begin(), soundIds.end());
        std::lock_guard lock(g_soundWatch.mutex);
        if (soundIds != g_soundWatch.ids) {
            g_soundWatch.ids = soundIds;
            if (g_soundWatch.wake) SetEvent(g_soundWatch.wake);
        }
    }

    AnimateDock();
    state.baselineDone = true;
}

void OnLayoutUpdated() {
    if (!g_state || g_unloading) {
        return;
    }
    try {
        ScanButtons();
    } catch (...) {
        Wh_Log(L"Scan failed: %08X", winrt::to_hresult());
    }
}

////////////////////////////////////////////////////////////////////////////////
// Attach / detach (taskbar thread).

void Detach(bool resetVisuals);
void ScheduleRetry();

bool Attach() {
    HWND taskbarWnd = g_taskbarWnd;
    if (!taskbarWnd) {
        return false;
    }
    auto xamlRoot = GetTaskbarXamlRoot(taskbarWnd);
    if (!xamlRoot) {
        return false;
    }
    auto root = xamlRoot.Content().try_as<FrameworkElement>();
    if (!root) {
        return false;
    }
    auto repeater = FindChildByName(root, L"TaskbarFrameRepeater");
    if (!repeater) {
        return false;
    }
    auto rootGrid =
        VisualTreeHelper::GetParent(repeater).try_as<xc::Panel>();
    if (!rootGrid) {
        return false;
    }

    auto state = new TaskbarState;
    state->xamlRoot = xamlRoot;
    state->root = root;
    state->repeater = repeater;
    state->rootGrid = rootGrid;

    // The dock's painted background (DockLike paints this Grid).
    int count = VisualTreeHelper::GetChildrenCount(rootGrid);
    for (int i = 0; i < count; ++i) {
        auto child =
            VisualTreeHelper::GetChild(rootGrid, i).try_as<FrameworkElement>();
        if (child &&
            winrt::get_class_name(child) == L"Taskbar.TaskbarBackground") {
            state->dock = FindChildOfType<xc::Grid>(child, 2);
            break;
        }
    }

    // Overlay for the ghosts of closing buttons: a Canvas measures as 0x0,
    // so the taskbar's layout doesn't change.
    xc::Canvas overlay;
    overlay.Name(L"WindhawkSmoothMotionOverlay");
    overlay.IsHitTestVisible(false);
    overlay.HorizontalAlignment(xaml::HorizontalAlignment::Left);
    overlay.VerticalAlignment(xaml::VerticalAlignment::Top);
    if (auto grid = rootGrid.try_as<xc::Grid>()) {
        xc::Grid::SetColumnSpan(overlay, 64);
        xc::Grid::SetRowSpan(overlay, 64);
    }
    rootGrid.Children().Append(overlay);
    state->overlay = overlay;

    g_anim.compositor =
        xh::ElementCompositionPreview::GetElementVisual(overlay).Compositor();
    // lv: glide slow-fast-slow (cubic ease-in-out), no overshoot.
    g_anim.glideEasing = g_anim.compositor.CreateCubicBezierEasingFunction(
        {0.65f, 0.0f}, {0.35f, 1.0f});
    g_anim.outEasing = g_anim.compositor.CreateCubicBezierEasingFunction(
        {0.4f, 0.0f}, {0.9f, 0.6f});

    g_state = state;
    {
        std::lock_guard lock(g_soundWatch.mutex);
        g_soundWatch.queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    }
    state->layoutUpdatedToken = repeater.LayoutUpdated(
        [](auto const&, auto const&) { try { OnLayoutUpdated();  } catch (...) { LvHandlerFailed(L"LayoutUpdated", __LINE__, (unsigned)winrt::to_hresult().value); } // lv: nenhuma exceção escapa para o XAML
});
    state->unloadedToken =
        repeater.Unloaded([](auto const&, auto const&) { try {
            Wh_Log(L"Taskbar unloaded, waiting for the new one");
            Detach(false);
            ScheduleRetry();
         } catch (...) { LvHandlerFailed(L"Unloaded", __LINE__, (unsigned)winrt::to_hresult().value); } // lv: nenhuma exceção escapa para o XAML
});

    ScanButtons();
    Wh_Log(L"Attached: %zu buttons, dock background %s",
           state->buttons.size(), state->dock ? L"found" : L"not found");
    return true;
}

void Detach(bool resetVisuals) {
    auto state = g_state;
    if (!state) {
        return;
    }
    g_state = nullptr;
    try {
        state->repeater.LayoutUpdated(state->layoutUpdatedToken);
        state->repeater.Unloaded(state->unloadedToken);
    } catch (...) {
    }
    for (auto& [key, button] : state->buttons) {
        RemovePointerHandlers(button);
        if (resetVisuals) {
            RemoveSign(button);
        }
        if (resetVisuals && g_anim.compositor) {
            ResetFacades(button.element);
            if (button.icon) {
                ResetFacades(button.icon);
            }
            if (button.indicator) {
                ResetFacades(button.indicator);
            }
        }
    }
    if (resetVisuals) {
        if (state->dock && g_anim.compositor) {
            ResetFacades(state->dock);
        }
    }
    for (auto& timer : g_ghostTimers) {
        try {
            timer.Stop();
        } catch (...) {
        }
    }
    g_ghostTimers.clear();
    g_handoutElements.clear();
    try {
        uint32_t index;
        if (state->overlay &&
            state->rootGrid.Children().IndexOf(state->overlay, index)) {
            state->rootGrid.Children().RemoveAt(index);
        }
    } catch (...) {
    }
    delete state;
}

UINT_PTR g_retryTimer;
int g_retryCount;

void CALLBACK RetryTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    if (g_unloading || g_state) {
        KillTimer(nullptr, g_retryTimer);
        g_retryTimer = 0;
        return;
    }
    bool attached = false;
    try {
        attached = Attach();
    } catch (...) {
        Wh_Log(L"Attach failed: %08X", winrt::to_hresult());
    }
    if (attached || ++g_retryCount > 60) {
        KillTimer(nullptr, g_retryTimer);
        g_retryTimer = 0;
        if (!attached) {
            Wh_Log(L"Taskbar not found, giving up");
        }
    }
}

// Taskbar thread: try again every 500 ms until the taskbar's XAML is there.
void ScheduleRetry() {
    if (g_retryTimer || g_unloading) {
        return;
    }
    g_retryCount = 0;
    g_retryTimer = SetTimer(nullptr, 0, 500, RetryTimerProc);
}

void AttachOrRetry() {
    if (g_state) {
        return;
    }
    bool attached = false;
    try {
        attached = Attach();
    } catch (...) {
        Wh_Log(L"Attach failed: %08X", winrt::to_hresult());
    }
    if (!attached) {
        ScheduleRetry();
    }
}

void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);
    if (g_unloading) {
        return;
    }
    g_taskbarWnd = FindCurrentProcessTaskbarWnd();
    if (HWND wnd = g_taskbarWnd) {
        LvOnWindowThread(wnd, [](void*) { AttachOrRetry(); }, nullptr, nullptr, 1000, 3000);
    }
}

void LoadSettings() {
    g_settings.slideIcons = Wh_GetIntSetting(L"slideIcons");
    g_settings.iconInOut = Wh_GetIntSetting(L"iconInOut");
    g_settings.dockBackground = Wh_GetIntSetting(L"dockBackground");
    g_settings.hoverSpring = Wh_GetIntSetting(L"hoverSpring");
    g_settings.soundSign = Wh_GetIntSetting(L"soundSign");
    g_settings.durationMs =
        std::clamp(Wh_GetIntSetting(L"durationMs"), 60, 2000);
    g_settings.hoverScale =
        std::clamp(Wh_GetIntSetting(L"hoverScale"), 50, 200) / 100.0f;
    g_settings.pressScale =
        std::clamp(Wh_GetIntSetting(L"pressScale"), 50, 200) / 100.0f;
    g_settings.debugLog = Wh_GetIntSetting(L"debugLog");
}

bool HookTaskbarSymbols() {
    HMODULE taskbarDll = LoadLibraryExW(L"taskbar.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!taskbarDll) {
        Wh_Log(L"Couldn't load taskbar.dll");
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"const CTaskBand::`vftable'{for `ITaskListWndSite'}"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{L"public: virtual class std::shared_ptr<class TaskbarHost> __cdecl "
          L"CTaskBand::GetTaskbarHost(void)const "},
         &CTaskBand_GetTaskbarHost_Original},
        {{L"public: int __cdecl TaskbarHost::FrameHeight(void)const "},
         &TaskbarHost_FrameHeight_Original},
        {{L"public: void __cdecl std::_Ref_count_base::_Decref(void)"},
         &Std_Ref_Decref_Original},
        {{L"public: virtual void __cdecl TrayUI::StartTaskbar(void)"},
         &TrayUI_StartTaskbar_Original, TrayUI_StartTaskbar_Hook},
    };
    return WindhawkUtils::HookSymbols(taskbarDll, hooks, ARRAYSIZE(hooks));
}

// lv: a busy taskbar is waited for. Giving up left our handlers in its XAML, and with the DLL gone the next layout took the
// Explorer down (P-062).
void RunOnTaskbar(WindowThreadProc proc) {
    HWND wnd = g_taskbarWnd;
    if (!wnd || !IsWindow(wnd)) {
        wnd = FindCurrentProcessTaskbarWnd();
        g_taskbarWnd = wnd;
    }
    if (wnd) {
        LvOnWindowThread(wnd, proc, nullptr, nullptr, 0);
    }
}

}  // namespace

BOOL Wh_ModInit() {
    Wh_Log(L">");
    LoadSettings();
    if (!HookTaskbarSymbols()) {
        Wh_Log(L"Failed to hook taskbar symbols");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    RunOnTaskbar([](void*) { AttachOrRetry(); });
    StartSound();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    g_unloading = true;
    StopSound();
    RunOnTaskbar([](void*) {
        if (g_retryTimer) {
            KillTimer(nullptr, g_retryTimer);
            g_retryTimer = 0;
        }
        Detach(true);
    });
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    StopSound();
    RunOnTaskbar([](void*) {
        g_sounds.clear();
        Detach(true);
        LoadSettings();
        AttachOrRetry();
    });
    StartSound();
}
