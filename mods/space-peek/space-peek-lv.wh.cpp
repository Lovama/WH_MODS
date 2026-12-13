// ==WindhawkMod==
// @id              space-peek-lv
// @name            Espiar com Espaço (lv)
// @description     Espaço numa pasta ou na área de trabalho mostra o arquivo selecionado num cartão de vidro, como o Quick Look
// @version         1.1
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
- **Vídeos** tocando, com som: barra de tempo para arrastar, clique no
  vídeo pausa.
- **Músicas e áudios** tocando, com a forma de onda (clique nela para pular)
  e a capa do disco.
- **Pacotes** (.zip, .7z, .rar, .tar, .gz…): o que tem dentro, em árvore,
  com os tamanhos.
- **PDF**: a primeira página.
- **Textos e código** (TXT, MD, JSON, CPP, PY…): o começo do arquivo.
- **Pastas e o resto**: a miniatura do Windows, com tipo e tamanho.

**← / →** passam para o arquivo vizinho (na ordem em que a pasta está
mostrando) sem fechar o cartão, que muda de tamanho devagar; a seleção na
pasta acompanha. **Espaço** ou **Esc** fecha, **Enter** abre o arquivo,
clicar fora também fecha. Digitando um nome para achar um arquivo, o Espaço
continua sendo espaço.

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

#include <algorithm>
#include <mutex>
#include <string>
#include <vector>

// O Espaço chega ao Explorer pelo laço de mensagens de cada janela, que chama
// TranslateMessage antes de entregar a tecla. Aqui ela é trocada por WM_NULL
// quando vira uma espiada (sem o caractere de espaço depois).

bool g_desktop = true;
thread_local ULONGLONG t_lastTypeAhead = 0;  // Última letra digitada na lista (busca por nome).

// As setas do cartão trocam de arquivo e mandam "LvPeekSelect" (wParam = posição na lista que ele recebeu)
// para a lista da pasta; aqui ela vira a seleção. Os itens da última espiada ficam guardados.
UINT g_selectMsg = 0;
struct PeekItems {
    std::mutex m;
    HWND list = nullptr;
    std::vector<PITEMID_CHILD> items;
    void Clear() {
        for (auto* p : items) CoTaskMemFree(p);
        items.clear();
        list = nullptr;
    }
} g_peek;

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

// A pasta inteira na ordem da tela (até 1500 itens para cada lado) e onde está o item a espiar: o focado,
// se estiver selecionado; senão o primeiro selecionado. Só itens com caminho de verdade (sem "Este Computador",
// Lixeira e outros virtuais).
struct PeekList {
    std::vector<std::wstring> paths;
    std::vector<PITEMID_CHILD> items;  // Na mesma ordem; de quem recebe.
    size_t index = 0;
};

std::wstring PathOf(IShellFolder* folder, PCUITEMID_CHILD child) {
    SFGAOF attrs = SFGAO_FILESYSTEM;
    if (FAILED(folder->GetAttributesOf(1, &child, &attrs)) || !(attrs & SFGAO_FILESYSTEM)) return {};
    STRRET str{};
    PWSTR name = nullptr;
    if (FAILED(folder->GetDisplayNameOf(child, SHGDN_FORPARSING, &str)) || FAILED(StrRetToStrW(&str, child, &name)) || !name)
        return {};
    std::wstring path = name;
    CoTaskMemFree(name);
    return path.size() > 2 && (path[1] == L':' || PathIsUNCW(path.c_str())) ? path : std::wstring();
}

bool BuildPeekList(HWND list, PeekList& out) {
    IShellBrowser* browser = BrowserFor(list);
    if (!browser) return false;
    IShellView* view = nullptr;
    if (FAILED(browser->QueryActiveShellView(&view)) || !view) return false;
    IFolderView2* fv = nullptr;
    IShellFolder* folder = nullptr;
    IEnumIDList* all = nullptr;
    PITEMID_CHILD target = nullptr;
    if (SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&fv)))) {
        int focused = -1, chosen = -1;
        if (SUCCEEDED(fv->GetFocusedItem(&focused)) && focused >= 0) {
            PITEMID_CHILD child = nullptr;
            DWORD state = 0;
            if (SUCCEEDED(fv->Item(focused, &child)) && child) {
                if (SUCCEEDED(fv->GetSelectionState(child, &state)) && (state & SVSI_SELECT)) chosen = focused;
                CoTaskMemFree(child);
            }
        }
        if (chosen < 0 && FAILED(fv->GetSelectedItem(-1, &chosen))) chosen = -1;
        if (chosen >= 0) fv->Item(chosen, &target);
        if (target) fv->GetFolder(IID_PPV_ARGS(&folder));
        if (folder) fv->Items(SVGIO_ALLVIEW | SVGIO_FLAG_VIEWORDER, IID_PPV_ARGS(&all));
    }
    bool ok = false;
    if (target && folder) {
        std::vector<PITEMID_CHILD> items;
        if (all) {
            PITEMID_CHILD child = nullptr;
            ULONG got = 0;
            while (all->Next(1, &child, &got) == S_OK && child) items.push_back(child);
        }
        const UINT size = ILGetSize(target);
        size_t at = items.size();
        for (size_t i = 0; i < items.size(); i++)
            if (ILGetSize(items[i]) == size && !memcmp(items[i], target, size)) {
                at = i;
                break;
            }
        if (at == items.size()) {  // Não achou na lista: espia só ele.
            for (auto* p : items) CoTaskMemFree(p);
            items.assign(1, ILCloneChild(target));
            at = 0;
        }
        const size_t lo = at > 1500 ? at - 1500 : 0, hi = std::min(items.size(), at + 1501);
        for (size_t i = 0; i < items.size(); i++) {
            std::wstring path = i >= lo && i < hi ? PathOf(folder, items[i]) : std::wstring();
            if (path.empty()) {
                if (i == at) break;  // O próprio item não tem caminho: o Espaço de sempre.
                CoTaskMemFree(items[i]);
                items[i] = nullptr;
                continue;
            }
            if (i == at) {
                out.index = out.paths.size();
                ok = true;
            }
            out.paths.push_back(std::move(path));
            out.items.push_back(items[i]);
            items[i] = nullptr;
        }
        for (auto* p : items) CoTaskMemFree(p);
        if (!ok) {
            for (auto* p : out.items) CoTaskMemFree(p);
            out = PeekList{};
        }
    }
    if (target) CoTaskMemFree(target);
    if (all) all->Release();
    if (folder) folder->Release();
    if (fv) fv->Release();
    view->Release();
    return ok;
}

// A seta do cartão: o item vira a seleção na pasta (e aparece, se estava fora da tela).
void SelectPeekItem(HWND list, WPARAM index) {
    PITEMID_CHILD item = nullptr;
    {
        std::lock_guard l(g_peek.m);
        if (list != g_peek.list || index >= g_peek.items.size()) return;
        item = ILCloneChild(g_peek.items[index]);
    }
    if (!item) return;
    if (IShellBrowser* browser = BrowserFor(list)) {
        IShellView* view = nullptr;
        if (SUCCEEDED(browser->QueryActiveShellView(&view)) && view) {
            view->SelectItem(item, SVSI_SELECT | SVSI_DESELECTOTHERS | SVSI_ENSUREVISIBLE | SVSI_FOCUSED);
            view->Release();
        }
    }
    CoTaskMemFree(item);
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

bool StartPeek(const PeekList& peek, HWND list) {
    // A lista vai num arquivo (UTF-16); o conversor apaga depois de ler.
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    const std::wstring listPath = std::wstring(temp) + L"lv-peek-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                                  std::to_wstring(GetTickCount64()) + L".txt";
    std::wstring text = L"\xFEFF";
    for (const auto& p : peek.paths) text += p + L"\r\n";
    HANDLE f = CreateFileW(listPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD wrote = 0;
    const bool written = WriteFile(f, text.data(), DWORD(text.size() * sizeof(wchar_t)), &wrote, nullptr) &&
                         wrote == text.size() * sizeof(wchar_t);
    CloseHandle(f);
    if (!written) {
        DeleteFileW(listPath.c_str());
        return false;
    }
    const std::wstring cmd = L"--peek --index " + std::to_wstring(peek.index) + L" --view " +
                             std::to_wstring(reinterpret_cast<UINT_PTR>(list)) + L" \"@" + listPath + L"\"";
    const std::wstring dll = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll");
    if (!dll.empty() && GetFileAttributesW(dll.c_str()) != INVALID_FILE_ATTRIBUTES) {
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
    std::wstring line = L"\"" + exe + L"\" " + cmd;
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    AllowSetForegroundWindow(ASFW_ANY);
    if (exe.empty() || GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES ||
        !CreateProcessW(exe.c_str(), line.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        DeleteFileW(listPath.c_str());
        return false;
    }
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
    PeekList peek;
    if (!BuildPeekList(msg->hwnd, peek)) return false;  // Nada selecionado (ou um item virtual): o Espaço de sempre.
    Wh_Log(L"espiar: %s (%zu de %zu)", peek.paths[peek.index].c_str(), peek.index + 1, peek.paths.size());
    const bool started = StartPeek(peek, msg->hwnd);
    std::lock_guard l(g_peek.m);
    g_peek.Clear();
    if (started) {
        g_peek.list = msg->hwnd;
        g_peek.items.swap(peek.items);
    }
    for (auto* p : peek.items) CoTaskMemFree(p);
    return started;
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
    if (msg && g_selectMsg && msg->message == g_selectMsg) {
        SelectPeekItem(msg->hwnd, msg->wParam);
        const_cast<MSG*>(msg)->message = WM_NULL;
        return TRUE;
    }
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
    g_selectMsg = RegisterWindowMessageW(L"LvPeekSelect");
    if (!WindhawkUtils::SetFunctionHook(TranslateMessage, TranslateMessage_Hook, &TranslateMessage_Original)) {
        Wh_Log(L"espiar: gancho do TranslateMessage falhou");
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    std::lock_guard l(g_peek.m);
    g_peek.Clear();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}
