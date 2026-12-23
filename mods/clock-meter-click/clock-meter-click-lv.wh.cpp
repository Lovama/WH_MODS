// ==WindhawkMod==
// @id              clock-meter-click-lv
// @name            Clique no medidor (lv)
// @description     Clicar nos números de CPU, GPU e RAM ao lado do relógio, ou no cantinho da barra, abre o Gerenciador de Tarefas (clique direito no cantinho: Luz noturna)
// @version         1.3.2
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clique no medidor (lv)

Clicar nos números de CPU, GPU e RAM ao lado do relógio abre o **Gerenciador
de Tarefas** direto na aba **Desempenho**. Clicar na hora ou na data continua
abrindo o calendário e as notificações, como sempre.

O medidor em si vem de dois mods:

- **Taskbar Clock Customization** (oficial, de m417z): escreve os números na
  linha de cima do relógio (`CPU %cpu%  GPU %gpu%%newline%RAM %ram%  %gpu_temp%`)
  e a hora e a data na de baixo (`%time%%newline%%date%`).
- **Taskbar Styler (lv)**: deixa o relógio em duas colunas
  (`StackPanel` com `Orientation=Horizontal`); os números ficam à esquerda.

Com o relógio numa coluna só (sem o estilo do Styler), o clique nos números não
faz nada.

**O cantinho** (os últimos pixels da barra, no canto direito da tela):

- clique esquerdo: Gerenciador na aba **Processos**;
- clique direito: Configurações > Sistema > Tela > **Luz noturna**;
- clique do meio: aba **Detalhes**.

Se o "Mostrar área de trabalho" do Windows estiver ligado, o cantinho deixa de
mostrar a área de trabalho (Win+D continua). Com o Gerenciador já aberto, o
clique só o traz para a frente, na aba em que estava.
*/
// ==/WindhawkModReadme==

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
#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>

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
#include <windhawk_utils.h>
#include <shellapi.h>

#include <atomic>
#include <string>

#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>

using namespace winrt::Windows::UI::Xaml;
using winrt::Windows::Foundation::IInspectable;

// ---------------------------------------------------------------------------
// Task Manager on the Performance page
// ---------------------------------------------------------------------------
// Taskmgr.exe takes no page on its command line (only "startup"); it reads
// "DefaultStartPage" (0 Processes, 1 Performance, ...) from its settings.json
// when it opens, and writes the file back when it closes. So: set 1, open it,
// and once it has closed put the old value back. The old value waits in the
// mod's storage ("restore" = old + 2; 1 = there was none) in case Explorer
// restarts in between.

static HANDLE g_stop;                   // set by Wh_ModUninit: waiting threads leave
static std::atomic<HANDLE> g_waiter;    // the thread waiting for Task Manager to close
static std::atomic<HANDLE> g_opener;    // the thread opening it (ShellExecuteEx takes a moment)
static std::atomic<HANDLE> g_light;     // the thread opening the night light settings

static std::wstring TmSettingsPath() {
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Microsoft\\Windows\\TaskManager\\settings.json", path, MAX_PATH))
        return L"";
    return path;
}

static bool ReadAll(const std::wstring& path, std::string& out) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(f, &size) && size.QuadPart > 0 && size.QuadPart < (16 << 20);
    if (ok) {
        out.resize((size_t)size.QuadPart);
        DWORD read = 0;
        ok = ReadFile(f, out.data(), (DWORD)out.size(), &read, nullptr) && read == out.size();
    }
    CloseHandle(f);
    return ok;
}

// The new text goes to a file beside it and then takes its place in one step:
// Task Manager never reads half a file. The previous one stays as
// settings.json.lv-anterior.
static bool WriteAll(const std::wstring& path, const std::string& text) {
    std::wstring tmp = path + L".lv-novo";
    HANDLE f = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    bool ok = WriteFile(f, text.data(), (DWORD)text.size(), &written, nullptr) && written == text.size();
    FlushFileBuffers(f);
    CloseHandle(f);
    if (ok) {
        CopyFileW(path.c_str(), (path + L".lv-anterior").c_str(), FALSE);
        ok = MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
    }
    if (!ok) DeleteFileW(tmp.c_str());
    return ok;
}

// Sets "DefaultStartPage" to value; *old gets the value it had (-1: none).
static bool SetStartPage(int value, int* old) {
    std::wstring path = TmSettingsPath();
    std::string s;
    if (path.empty() || !ReadAll(path, s)) return false;
    std::string num = std::to_string(value);
    size_t key = s.find("\"DefaultStartPage\"");
    if (key == std::string::npos) {
        if (old) *old = -1;
        size_t brace = s.find('{');
        if (brace == std::string::npos) return false;
        size_t next = s.find_first_not_of(" \t\r\n", brace + 1);
        bool empty = next != std::string::npos && s[next] == '}';
        s.insert(brace + 1, "\"DefaultStartPage\":" + num + (empty ? "" : ","));
    } else {
        size_t colon = s.find(':', key);
        if (colon == std::string::npos) return false;
        size_t i = s.find_first_not_of(" \t\r\n", colon + 1);
        if (i == std::string::npos) return false;
        size_t j = i;
        while (j < s.size() && (isdigit((unsigned char)s[j]) || s[j] == '-')) j++;
        if (j == i) return false;
        if (old) *old = atoi(s.substr(i, j - i).c_str());
        if (s.compare(i, j - i, num) == 0) return true;
        s.replace(i, j - i, num);
    }
    return WriteAll(path, s);
}

static void RestoreStartPage() {
    int pending = Wh_GetIntValue(L"restore", 0);
    if (!pending) return;
    int old = pending == 1 ? 0 : pending - 2;   // none before = Processes, the default
    if (SetStartPage(old, nullptr)) {
        Wh_DeleteValue(L"restore");
        Wh_Log(L"página inicial do Gerenciador de volta: %d", old);
    } else {
        Wh_Log(L"não deu para devolver a página inicial do Gerenciador");
    }
}

static HWND FindTaskManager() {
    return FindWindowW(L"TaskManagerWindow", nullptr);
}

// Waits (on its own thread) for Task Manager to close, then restores the page.
static void WaitAndRestore(HANDLE process) {
    HANDLE thread = LvThread(L"Gerenciador", [process] {
        HANDLE handles[2] = {process, g_stop};
        DWORD r = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
        CloseHandle(process);
        if (r == WAIT_OBJECT_0) RestoreStartPage();
    });
    if (!thread) {
        CloseHandle(process);
        return;
    }
    if (HANDLE prev = g_waiter.exchange(thread)) CloseHandle(prev);
}

// page: 0 Processes, 1 Performance, 5 Details.
static void OpenTaskManager(int page) {
    if (HANDLE busy = g_opener.load(); busy && WaitForSingleObject(busy, 0) == WAIT_TIMEOUT) return;
    HANDLE thread = LvThread(L"AbrirGerenciador", [page] {
        HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        if (FindTaskManager()) {
            // Already open: it only comes to the front (one instance).
            ShellExecuteW(nullptr, nullptr, L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL);
        } else {
            int old = 0;
            bool set = SetStartPage(page, &old);
            if (set && old != page && !Wh_GetIntValue(L"restore", 0)) Wh_SetIntValue(L"restore", old + 2);
            SHELLEXECUTEINFOW sei{sizeof(sei)};
            sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_FLAG_NO_UI;
            sei.lpFile = L"taskmgr.exe";
            sei.nShow = SW_SHOWNORMAL;
            if (!set) Wh_Log(L"não deu para gravar a página inicial no settings.json do Gerenciador");
            if (ShellExecuteExW(&sei) && sei.hProcess) {
                WaitAndRestore(sei.hProcess);
            } else {
                Wh_Log(L"Gerenciador não abriu (%u)", GetLastError());
                RestoreStartPage();
            }
        }
        if (SUCCEEDED(co)) CoUninitialize();
    });
    if (HANDLE prev = g_opener.exchange(thread)) CloseHandle(prev);
}

// ---------------------------------------------------------------------------
// The click
// ---------------------------------------------------------------------------
// Mouse down on the clock: OmniButton::HandlePointerPressed (here: was it on
// the numbers column?). Mouse up: IconView::OnClicked(point, ...) opens the
// calendar; after a press on the numbers it opens Task Manager instead.

// UI thread only. The mark lasts 1.5 s: a press on the numbers dragged away
// (no click) must not turn a later click on another tray icon into Task Manager.
static bool g_pressOnMeter;
static ULONGLONG g_pressTime;

static FrameworkElement FindByName(DependencyObject root, std::wstring_view name, int depth = 0) {
    if (!root || depth > 24) return nullptr;
    if (auto fe = root.try_as<FrameworkElement>(); fe && fe.Name() == name) return fe;
    int n = Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < n; i++) {
        if (auto r = FindByName(Media::VisualTreeHelper::GetChild(root, i), name, depth + 1)) return r;
    }
    return nullptr;
}

// Left button (or a touch/pen contact) on the numbers column: the clock's top
// line, beside the time when the Styler lays the clock out in two columns.
static bool PressIsOnMeter(IInspectable const& sender, Input::PointerRoutedEventArgs const& args) {
    auto tb = FindByName(sender.try_as<DependencyObject>(), L"TimeInnerTextBlock");
    if (!tb) return false;
    auto panel = Media::VisualTreeHelper::GetParent(tb).try_as<Controls::StackPanel>();
    if (!panel || panel.Orientation() != Controls::Orientation::Horizontal) return false;
    auto point = args.GetCurrentPoint(tb);
    if (!point.Properties().IsLeftButtonPressed()) return false;
    // Up to the middle of the gap between the two columns.
    return point.Position().X < tb.ActualWidth() + panel.Spacing() / 2;
}

using HandlePointer_t = void(WINAPI*)(void*, IInspectable const&, Input::PointerRoutedEventArgs const&);
HandlePointer_t HandlePointerPressed_Original;
void WINAPI HandlePointerPressed_Hook(void* pThis, IInspectable const& sender, Input::PointerRoutedEventArgs const& args) {
    g_pressOnMeter = false;
    try {
        g_pressOnMeter = PressIsOnMeter(sender, args);
        g_pressTime = GetTickCount64();
    } catch (...) {
        LvHandlerFailed(L"PointerPressed", __LINE__, (unsigned)winrt::to_hresult().value);
    }
    HandlePointerPressed_Original(pThis, sender, args);
}

using OnClicked_t = bool(WINAPI*)(void*, winrt::Windows::Foundation::Point const&, bool, bool, int);
OnClicked_t IconView_OnClicked_Original;
bool WINAPI IconView_OnClicked_Hook(void* pThis, winrt::Windows::Foundation::Point const& p, bool a, bool b, int type) {
    if (g_pressOnMeter && GetTickCount64() - g_pressTime < 1500) {
        g_pressOnMeter = false;
        Wh_Log(L"clique no medidor: Gerenciador de Tarefas");
        OpenTaskManager(1);
        return true;
    }
    g_pressOnMeter = false;
    return IconView_OnClicked_Original(pThis, p, a, b, type);
}

// ---------------------------------------------------------------------------
// The corner (the last pixels of the taskbar, at the screen's edge)
// ---------------------------------------------------------------------------
// The taskbar's input goes through the XAML island's input site, not window
// messages, and Windows' own "show desktop" strip takes its clicks before any
// IconView hook sees them. So a low-level mouse hook, on a thread of its own,
// looks only at where the button went down: in the corner the press and the
// release are swallowed (no "show desktop", no menu) and the release opens Task
// Manager on that button's page. Outside the corner it only compares numbers.

static DWORD g_hookThreadId;
static HANDLE g_hookThread;
static int g_cornerPage = -1;  // hook thread only; -1: no press in the corner

static bool InCorner(POINT pt) {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    RECT rc;
    if (!tray || !GetWindowRect(tray, &rc)) return false;
    const int width = MulDiv(8, GetDpiForWindow(tray), 96);
    return pt.y >= rc.top && pt.y < rc.bottom && pt.x >= rc.right - width && pt.x < rc.right;
}

static LRESULT CALLBACK CornerMouseProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const auto* m = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
        int page = -1;
        bool down = false;
        switch (wp) {
            case WM_LBUTTONDOWN: down = true; [[fallthrough]];
            case WM_LBUTTONUP: page = 0; break;
            case WM_RBUTTONDOWN: down = true; [[fallthrough]];
            case WM_RBUTTONUP: page = 1; break;
            case WM_MBUTTONDOWN: down = true; [[fallthrough]];
            case WM_MBUTTONUP: page = 5; break;
        }
        if (page >= 0) {
            if (down) {
                // A game in full screen has the whole screen: the corner is its own.
                g_cornerPage = InCorner(m->pt) && !LvFullScreen() ? page : -1;
                if (g_cornerPage >= 0) return 1;
            } else if (g_cornerPage == page) {
                g_cornerPage = -1;
                if (InCorner(m->pt)) {
                    if (page == 1) {
                        // Right click: Settings > Display > Night light (not on the hook thread).
                        Wh_Log(L"clique direito no cantinho: Luz noturna");
                        if (HANDLE t = LvThread(L"LuzNoturna", [] {
                                HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
                                ShellExecuteW(nullptr, L"open", L"ms-settings:nightlight", nullptr, nullptr,
                                              SW_SHOWNORMAL);
                                if (SUCCEEDED(co)) CoUninitialize();
                            })) {
                            if (HANDLE prev = g_light.exchange(t)) CloseHandle(prev);
                        }
                    } else {
                        Wh_Log(L"clique no cantinho: Gerenciador na página %d", page);
                        OpenTaskManager(page);
                    }
                }
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static void StartCornerHook() {
    g_hookThread = LvThread(L"Cantinho", [] {
        HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, CornerMouseProc, GetModuleHandleW(nullptr), 0);
        if (!hook) {
            Wh_Log(L"gancho do mouse falhou (%u)", GetLastError());
            return;
        }
        MSG msg;
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) DispatchMessageW(&msg);
        UnhookWindowsHookEx(hook);
    }, &g_hookThreadId);
}

static void StopCornerHook() {
    if (!g_hookThread) return;
    PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_hookThread, 3000);
    CloseHandle(g_hookThread);
    g_hookThread = nullptr;
}

// The clock's numbers live in SystemTray.dll. Explorer, just restarted, may
// start this mod before it loads that DLL: then wait for it (LoadLibraryExW)
// instead of giving up. The corner hook needs nothing from it.
static std::atomic<bool> g_trayHooked;

static bool HookTray(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: void __cdecl winrt::SystemTray::implementation::OmniButton::HandlePointerPressed(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs const &))"},
         &HandlePointerPressed_Original, HandlePointerPressed_Hook},
        {{LR"(protected: bool __cdecl winrt::SystemTray::implementation::IconView::OnClicked(struct winrt::Windows::Foundation::Point const &,bool,bool,enum winrt::Windows::Devices::Input::PointerDeviceType))"},
         &IconView_OnClicked_Original, IconView_OnClicked_Hook},
    };
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"HookSymbols falhou (o cantinho continua)");
        return false;
    }
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
static LoadLibraryExW_t LoadLibraryExW_Original;

static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && name && !g_trayHooked) {
        const wchar_t* base = wcsrchr(name, L'\\');
        base = base ? base + 1 : name;
        if (!_wcsicmp(base, L"SystemTray.dll") && !g_trayHooked.exchange(true)) {
            Wh_Log(L"SystemTray.dll carregou agora: ligando o clique nos números");
            if (HookTray(module)) Wh_ApplyHookOperations();
        }
    }
    return module;
}

BOOL Wh_ModInit() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    StartCornerHook();
    if (HMODULE module = GetModuleHandleW(L"SystemTray.dll")) {
        g_trayHooked = true;
        HookTray(module);
        return TRUE;
    }
    Wh_Log(L"SystemTray.dll ainda não carregou: espero por ele");
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    auto load = kernelBase ? reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(kernelBase, "LoadLibraryExW")) : nullptr;
    if (!load || !Wh_SetFunctionHook(reinterpret_cast<void*>(load), reinterpret_cast<void*>(LoadLibraryExW_Hook),
                                     reinterpret_cast<void**>(&LoadLibraryExW_Original)))
        Wh_Log(L"gancho do LoadLibraryExW falhou (só o cantinho)");
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_trayHooked) {
        if (HMODULE module = GetModuleHandleW(L"SystemTray.dll"); module && !g_trayHooked.exchange(true)) {
            if (HookTray(module)) Wh_ApplyHookOperations();
        }
    }
    // A page left at Performance by a Task Manager opened before Explorer
    // restarted: put it back now, or when that Task Manager closes.
    if (!Wh_GetIntValue(L"restore", 0)) return;
    DWORD pid = 0;
    if (HWND tm = FindTaskManager()) GetWindowThreadProcessId(tm, &pid);
    HANDLE process = pid ? OpenProcess(SYNCHRONIZE, FALSE, pid) : nullptr;
    if (process) {
        WaitAndRestore(process);
    } else {
        RestoreStartPage();
    }
}

void Wh_ModUninit() {
    StopCornerHook();
    if (g_stop) SetEvent(g_stop);
    for (auto* slot : {&g_opener, &g_light}) {
        if (HANDLE thread = slot->exchange(nullptr)) {
            WaitForSingleObject(thread, 5000);
            CloseHandle(thread);
        }
    }
    if (HANDLE thread = g_waiter.exchange(nullptr)) {
        WaitForSingleObject(thread, 2000);
        CloseHandle(thread);
    }
    if (g_stop) CloseHandle(g_stop);
}
