// ==WindhawkMod==
// @id              space-peek-lv
// @name            Espiar com Espaço (lv)
// @description     Espaço numa pasta ou na área de trabalho mostra o arquivo selecionado num cartão de vidro, como o Quick Look
// @version         1.0
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -lshell32 -lshlwapi -luser32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Espiar com Espaço (lv)

Selecione um arquivo numa pasta (ou na área de trabalho) e aperte **Espaço**:
ele aparece num cartão de vidro no meio da tela, sem abrir programa nenhum.

- **Imagens** (JPG, PNG, HEIC, WebP…) no tamanho real, até caber na tela,
  já giradas como a câmera tirou.
- **PDF**: a primeira página.
- **Textos e código** (TXT, MD, JSON, CPP, PY…): o começo do arquivo.
- **Vídeos, músicas, pastas e o resto**: a miniatura do Windows, com tipo,
  tamanho, duração e resolução.

**Espaço** ou **Esc** fecha, **Enter** abre o arquivo, clicar fora também
fecha. Digitando um nome para achar um arquivo, o Espaço continua sendo
espaço.

Precisa do Conversor (lv-convert) instalado: o cartão é desenhado por ele,
dentro do Explorer, a 180 Hz, com o mesmo vidro do menu.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- desktop: true
  $name: Na área de trabalho também
  $description: Espaço também espia os ícones da área de trabalho
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <windhawk_utils.h>

#include <string>

// O Espaço chega ao Explorer pelo laço de mensagens de cada janela, que chama
// TranslateMessage antes de entregar a tecla. Aqui ela é trocada por WM_NULL
// quando vira uma espiada (sem o caractere de espaço depois).

bool g_desktop = true;
thread_local ULONGLONG t_lastTypeAhead = 0;  // Última letra digitada na lista (busca por nome).

std::wstring ClassOf(HWND hwnd) {
    wchar_t name[64] = {};
    GetClassNameW(hwnd, name, ARRAYSIZE(name));
    return name;
}

// A lista de itens de uma pasta ou da área de trabalho (a nativa: com o
// Explorer GPU (lv), o foco do teclado continua nela).
bool IsItemList(HWND hwnd, bool* desktop) {
    if (!hwnd) return false;
    const std::wstring cls = ClassOf(hwnd);
    if (cls != L"DirectUIHWND" && cls != L"SysListView32") return false;
    HWND view = GetParent(hwnd);
    if (!view || ClassOf(view) != L"SHELLDLL_DefView") return false;
    const std::wstring host = ClassOf(GetParent(view));
    *desktop = host == L"Progman" || host == L"WorkerW";
    return true;
}

bool ModifiersDown() {
    for (int key : {VK_CONTROL, VK_SHIFT, VK_MENU, VK_LWIN, VK_RWIN})
        if (GetKeyState(key) & 0x8000) return true;
    return false;
}

// O navegador do Shell dono da lista: a aba (ShellTabWindowClass), a janela,
// ou o Progman para a área de trabalho. CWM_GETISHELLBROWSER não soma referência.
IShellBrowser* BrowserFor(HWND list) {
    constexpr UINT kGetShellBrowser = WM_USER + 7;
    for (HWND w = GetParent(list); w; w = GetParent(w)) {
        DWORD_PTR result = 0;
        if (SendMessageTimeoutW(w, kGetShellBrowser, 0, 0, SMTO_ABORTIFHUNG, 200, &result) && result)
            return reinterpret_cast<IShellBrowser*>(result);
    }
    DWORD_PTR result = 0;
    if (HWND shell = GetShellWindow();
        shell && SendMessageTimeoutW(shell, kGetShellBrowser, 0, 0, SMTO_ABORTIFHUNG, 200, &result) && result)
        return reinterpret_cast<IShellBrowser*>(result);
    return nullptr;
}

// O item a espiar: o focado, se estiver selecionado; senão o primeiro selecionado.
std::wstring SelectedPath(HWND list) {
    IShellBrowser* browser = BrowserFor(list);
    if (!browser) return {};
    IShellView* view = nullptr;
    if (FAILED(browser->QueryActiveShellView(&view)) || !view) return {};
    std::wstring path;
    IFolderView2* fv = nullptr;
    if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&fv)))) {
        IShellItem* item = nullptr;
        int focused = -1;
        DWORD state = 0;
        PITEMID_CHILD child = nullptr;
        if (SUCCEEDED(fv->GetFocusedItem(&focused)) && focused >= 0 && SUCCEEDED(fv->Item(focused, &child)) && child) {
            if (SUCCEEDED(fv->GetSelectionState(child, &state)) && (state & SVSI_SELECT))
                fv->GetItem(focused, IID_PPV_ARGS(&item));
            CoTaskMemFree(child);
        }
        if (!item) {
            IShellItemArray* selection = nullptr;
            DWORD count = 0;
            if (SUCCEEDED(fv->GetSelection(FALSE, &selection)) && selection) {
                if (SUCCEEDED(selection->GetCount(&count)) && count) selection->GetItemAt(0, &item);
                selection->Release();
            }
        }
        if (item) {
            PWSTR name = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &name)) && name) {
                path = name;
                CoTaskMemFree(name);
            }
            item->Release();
        }
        fv->Release();
    }
    view->Release();
    return path;
}

std::wstring Expand(const wchar_t* text) {
    wchar_t out[MAX_PATH * 2];
    const DWORD n = ExpandEnvironmentStringsW(text, out, ARRAYSIZE(out));
    return n && n <= ARRAYSIZE(out) ? std::wstring(out) : std::wstring();
}

// Como o palco do Conversor: uma cópia nova do lv-stage.dll por espiada
// (globais próprias; o original continua substituível), numa linha de
// execução própria dentro do Explorer. O Explorer está em primeiro plano,
// então o cartão anda a 180 Hz e já recebe o teclado.
struct PeekJob {
    std::wstring dll, cmd;
    HMODULE self = nullptr;
};

DWORD WINAPI PeekThread(void* param) {
    PeekJob* job = static_cast<PeekJob*>(param);
    HMODULE self = job->self;
    if (HMODULE m = LoadLibraryW(job->dll.c_str())) {
        using RunFn = int (*)(const wchar_t*);
        if (auto run = reinterpret_cast<RunFn>(GetProcAddress(m, "LvStageRun"))) run(job->cmd.c_str());
        FreeLibrary(m);
    } else {
        Wh_Log(L"espiar: LoadLibrary falhou (%lu)", GetLastError());
    }
    DeleteFileW(job->dll.c_str());  // Se ainda estiver em uso, a próxima espiada apaga.
    delete job;
    FreeLibraryAndExitThread(self, 0);
    return 0;
}

bool StartPeek(const std::wstring& path) {
    const std::wstring cmd = L"--peek \"" + path + L"\"";
    const std::wstring dll = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll");
    if (!dll.empty() && GetFileAttributesW(dll.c_str()) != INVALID_FILE_ATTRIBUTES) {
        wchar_t temp[MAX_PATH];
        GetTempPathW(MAX_PATH, temp);
        const std::wstring dir = std::wstring(temp) + L"lv-stage\\";
        CreateDirectoryW(dir.c_str(), nullptr);
        WIN32_FIND_DATAW fd;
        HANDLE find = FindFirstFileW((dir + L"lv-peek-*.dll").c_str(), &fd);
        if (find != INVALID_HANDLE_VALUE) {
            do DeleteFileW((dir + fd.cFileName).c_str());
            while (FindNextFileW(find, &fd));
            FindClose(find);
        }
        const std::wstring copy = dir + L"lv-peek-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                                  std::to_wstring(GetTickCount64()) + L".dll";
        if (CopyFileW(dll.c_str(), copy.c_str(), FALSE)) {
            auto* job = new PeekJob{copy, cmd};
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&PeekThread),
                               &job->self);
            if (HANDLE h = CreateThread(nullptr, 0, PeekThread, job, 0, nullptr)) {
                CloseHandle(h);
                return true;
            }
            if (job->self) FreeLibrary(job->self);
            DeleteFileW(copy.c_str());
            delete job;
        }
    }
    // Sem o DLL: o conversor como processo (primeiro plano cedido a ele).
    const std::wstring exe = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-convert.exe");
    if (exe.empty() || GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES) return false;
    std::wstring line = L"\"" + exe + L"\" " + cmd;
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    AllowSetForegroundWindow(ASFW_ANY);
    if (!CreateProcessW(exe.c_str(), line.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) return false;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return true;
}

// true: a tecla virou espiada (ou repetição dela) e não segue adiante.
bool HandleSpace(const MSG* msg) {
    bool desktop = false;
    if (!IsItemList(msg->hwnd, &desktop) || (desktop && !g_desktop) || ModifiersDown()) return false;
    // Busca por nome em andamento: o espaço faz parte do nome.
    if (GetTickCount64() - t_lastTypeAhead < 1000) return false;
    if (msg->lParam & (1 << 30)) return true;  // Segurando o Espaço: uma espiada só.
    const std::wstring path = SelectedPath(msg->hwnd);
    if (path.empty()) return false;  // Nada selecionado (ou um item virtual): o Espaço de sempre.
    Wh_Log(L"espiar: %s", path.c_str());
    return StartPeek(path);
}

void NoteKey(const MSG* msg) {
    bool desktop = false;
    if ((GetKeyState(VK_CONTROL) & 0x8000) || (GetKeyState(VK_MENU) & 0x8000)) return;
    if (!IsItemList(msg->hwnd, &desktop)) return;
    const UINT ch = MapVirtualKeyW(static_cast<UINT>(msg->wParam), MAPVK_VK_TO_CHAR) & 0x7FFFFFFF;
    if (ch > L' ') t_lastTypeAhead = GetTickCount64();
    else if (msg->wParam != VK_SPACE) t_lastTypeAhead = 0;  // Setas, Enter, Esc: a busca acabou.
}

using TranslateMessage_t = BOOL(WINAPI*)(const MSG*);
TranslateMessage_t TranslateMessage_Original;

BOOL WINAPI TranslateMessage_Hook(const MSG* msg) {
    if (msg && msg->message == WM_KEYDOWN) {
        if (msg->wParam == VK_SPACE) {
            if (HandleSpace(msg)) {
                // O laço entrega a mensagem logo depois: vazia, ela não faz nada.
                const_cast<MSG*>(msg)->message = WM_NULL;
                return TRUE;
            }
        } else {
            NoteKey(msg);
        }
    }
    return TranslateMessage_Original(msg);
}

void LoadSettings() {
    g_desktop = Wh_GetIntSetting(L"desktop") != 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    if (!WindhawkUtils::SetFunctionHook(TranslateMessage, TranslateMessage_Hook, &TranslateMessage_Original)) {
        Wh_Log(L"espiar: gancho do TranslateMessage falhou");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
