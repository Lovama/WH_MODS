// ==WindhawkMod==
// @id              in-use-lv
// @name            Em uso (lv)
// @description     Quando o Windows não deixa ejetar um pendrive ou apagar um arquivo, mostra quem está usando e deixa fechar
// @version         1.0.1
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -lshell32 -lshlwapi -luser32 -lcfgmgr32 -lsetupapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Em uso (lv)

Dois avisos do Windows que não dizem **quem** está usando, trocados pelo
cartão "Quem está usando?" do Conversor (lv-convert):

- **Ejetar um pendrive ou HD externo** (pelo menu do disco ou pelo ícone
  "Remover hardware com segurança"): se o Windows recusar porque o disco está
  em uso, no lugar do aviso abre "Quem está usando o disco", com os programas
  que têm arquivos abertos nele, os que rodam dele e o que o Windows apontou
  como culpado. "Fechar" pede para o programa fechar (ele ainda pergunta se
  quer salvar); "Fechar janelas" fecha as pastas abertas no disco. Quando a
  lista esvaziar, é só ejetar de novo.
- **Arquivo em uso** (ao apagar, mover ou renomear): ao lado do diálogo
  "Arquivo em Uso" abre "Quem está usando" com os itens selecionados na
  pasta. Feche o programa por ali e clique em "Tentar Novamente" no diálogo;
  o cartão some junto com ele.

Precisa do Conversor (lv-convert) instalado: o cartão é desenhado por ele,
dentro do Explorer, a 180 Hz, com o mesmo vidro do menu.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- eject: true
  $name: Ao ejetar um disco
  $description: Se o Windows recusar ejetar um pendrive ou HD externo em uso, abre "Quem está usando o disco" no lugar do aviso
- fileInUse: true
  $name: Arquivo em uso
  $description: Quando aparece "Arquivo em Uso" ao apagar, mover ou renomear, abre ao lado "Quem está usando" com os itens selecionados
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <cfgmgr32.h>
#include <exdisp.h>
#include <setupapi.h>
#include <shlguid.h>
#include <shlobj.h>
#include <winioctl.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <string>
#include <vector>

struct {
    bool eject = true;
    bool fileInUse = true;
} g_set;

std::wstring Expand(const wchar_t* text) {
    wchar_t out[MAX_PATH * 2];
    const DWORD n = ExpandEnvironmentStringsW(text, out, ARRAYSIZE(out));
    return n && n <= ARRAYSIZE(out) ? std::wstring(out) : std::wstring();
}

////////////////////////////////////////////////////////////////////////////////
// O cartão: como o Espiar, uma cópia nova do lv-stage.dll numa linha de
// execução própria dentro do Explorer (180 Hz, já com o teclado).

struct CardJob {
    std::wstring dll, cmd, list;
    HMODULE self = nullptr;
};

DWORD WINAPI CardThread(void* param) {
    CardJob* job = static_cast<CardJob*>(param);
    HMODULE self = job->self;
    if (HMODULE m = LoadLibraryW(job->dll.c_str())) {
        using RunFn = int (*)(const wchar_t*);
        if (auto run = reinterpret_cast<RunFn>(GetProcAddress(m, "LvStageRun"))) run(job->cmd.c_str());
        FreeLibrary(m);
    } else {
        Wh_Log(L"cartão: LoadLibrary falhou (%lu)", GetLastError());
    }
    DeleteFileW(job->dll.c_str());  // Se ainda estiver em uso, o próximo cartão apaga.
    DeleteFileW(job->list.c_str());
    delete job;
    FreeLibraryAndExitThread(self, 0);
    return 0;
}

// "Quem está usando?" com `files`; `flags` vão antes do destino (ex.: --beside <janela>).
bool StartLocks(const std::vector<std::wstring>& flags, const std::vector<std::wstring>& files) {
    const std::wstring dll = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll");
    if (files.empty() || dll.empty() || GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"cartão: o Conversor (lv-stage.dll) não está instalado");
        return false;
    }
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    const std::wstring stamp = std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64());
    const std::wstring dir = std::wstring(temp) + L"lv-stage\\";
    CreateDirectoryW(dir.c_str(), nullptr);
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((dir + L"lv-inuse-*.dll").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do DeleteFileW((dir + fd.cFileName).c_str());  // As que ainda estão em uso ficam.
        while (FindNextFileW(find, &fd));
        FindClose(find);
    }
    const std::wstring copy = dir + L"lv-inuse-" + stamp + L".dll";
    const std::wstring list = std::wstring(temp) + L"lv-inuse-" + stamp + L".txt";
    std::wstring text = L"\xFEFF";
    for (const auto& f : files) text += f + L"\r\n";
    HANDLE h = CreateFileW(list.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD wrote = 0;
    WriteFile(h, text.data(), DWORD(text.size() * sizeof(wchar_t)), &wrote, nullptr);
    CloseHandle(h);
    if (!CopyFileW(dll.c_str(), copy.c_str(), FALSE)) {
        DeleteFileW(list.c_str());
        return false;
    }
    std::wstring cmd;
    for (const auto& f : flags) cmd += L"\"" + f + L"\" ";
    cmd += L"locks \"@" + list + L"\"";
    auto* job = new CardJob{copy, cmd, list};
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&CardThread), &job->self);
    if (HANDLE t = CreateThread(nullptr, 0, CardThread, job, 0, nullptr)) {
        CloseHandle(t);
        return true;
    }
    if (job->self) FreeLibrary(job->self);
    DeleteFileW(copy.c_str());
    DeleteFileW(list.c_str());
    delete job;
    return false;
}

////////////////////////////////////////////////////////////////////////////////
// Ejetar. O menu do disco e "Remover hardware com segurança" pedem a ejeção
// ao PnP (cfgmgr32). Sem onde guardar o motivo da recusa, o Windows mostra o
// próprio aviso ("Este dispositivo está em uso…"). Quando o aparelho tem uma
// letra de disco embaixo, o pedido segue com um lugar para o motivo (o aviso
// não aparece) e, se for recusado, abre o cartão daquele disco.

const GUID kDiskInterface = {0x53f56307, 0xb6bf, 0x11d0, {0x94, 0xf2, 0x00, 0xa0, 0xc9, 0x1e, 0xfb, 0x8b}};

bool DeviceNumber(HANDLE h, STORAGE_DEVICE_NUMBER& n) {
    DWORD got = 0;
    return DeviceIoControl(h, IOCTL_STORAGE_GET_DEVICE_NUMBER, nullptr, 0, &n, sizeof(n), &got, nullptr) != FALSE;
}

// As letras cujo disco fica sob o nó `target` da árvore de aparelhos (ou é ele).
std::vector<wchar_t> LettersUnder(DEVINST target) {
    // Os discos ligados: número → nó.
    std::vector<std::pair<DWORD, DEVINST>> disks;
    HDEVINFO set = SetupDiGetClassDevsW(&kDiskInterface, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set != INVALID_HANDLE_VALUE) {
        SP_DEVICE_INTERFACE_DATA itf{sizeof(itf)};
        for (DWORD i = 0; SetupDiEnumDeviceInterfaces(set, nullptr, &kDiskInterface, i, &itf); i++) {
            DWORD need = 0;
            SetupDiGetDeviceInterfaceDetailW(set, &itf, nullptr, 0, &need, nullptr);
            if (!need) continue;
            std::vector<BYTE> buf(need);
            auto* detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buf.data());
            detail->cbSize = sizeof(*detail);
            SP_DEVINFO_DATA info{sizeof(info)};
            if (!SetupDiGetDeviceInterfaceDetailW(set, &itf, detail, need, nullptr, &info)) continue;
            HANDLE h = CreateFileW(detail->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
            if (h == INVALID_HANDLE_VALUE) continue;
            STORAGE_DEVICE_NUMBER n{};
            if (DeviceNumber(h, n)) disks.push_back({n.DeviceNumber, info.DevInst});
            CloseHandle(h);
        }
        SetupDiDestroyDeviceInfoList(set);
    }
    std::vector<wchar_t> out;
    const DWORD drives = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if (!(drives & (1u << i))) continue;
        const wchar_t letter = wchar_t(L'A' + i);
        const wchar_t root[] = {letter, L':', L'\\', 0};
        const UINT type = GetDriveTypeW(root);
        if (type != DRIVE_REMOVABLE && type != DRIVE_FIXED) continue;
        const wchar_t volume[] = {L'\\', L'\\', L'.', L'\\', letter, L':', 0};
        HANDLE h = CreateFileW(volume, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        STORAGE_DEVICE_NUMBER n{};
        const bool ok = DeviceNumber(h, n) && n.DeviceType == FILE_DEVICE_DISK;
        CloseHandle(h);
        if (!ok) continue;
        for (auto& [number, node] : disks) {
            if (number != n.DeviceNumber) continue;
            for (DEVINST d = node, up = 0; d; d = CM_Get_Parent(&up, d, 0) == CR_SUCCESS ? up : 0)
                if (d == target) {
                    out.push_back(letter);
                    break;
                }
        }
    }
    return out;
}

thread_local int t_inEject = 0;  // As versões sem _Ex chamam as com _Ex: só a de fora trata.

template <class Call>
CONFIGRET HandleEject(const wchar_t* fn, DEVINST dev, PPNP_VETO_TYPE vetoType, LPWSTR vetoName, ULONG nameLen, Call call) {
    if (!g_set.eject || t_inEject) return call(vetoType, vetoName, nameLen);
    const std::vector<wchar_t> letters = LettersUnder(dev);
    if (letters.empty()) return call(vetoType, vetoName, nameLen);
    PNP_VETO_TYPE myType = PNP_VetoTypeUnknown;
    wchar_t myName[MAX_PATH] = {};
    t_inEject++;
    const CONFIGRET r = vetoType ? call(vetoType, vetoName, nameLen) : call(&myType, myName, ULONG(MAX_PATH));
    t_inEject--;
    const PNP_VETO_TYPE got = vetoType ? *vetoType : myType;
    Wh_Log(L"%ls: disco %lc:, resultado %lu, recusa %d (%ls)", fn, letters[0], r, int(got),
           vetoType ? (vetoName ? vetoName : L"") : myName);
    if (r == CR_REMOVE_VETOED || (r == CR_SUCCESS && got != PNP_VetoTypeUnknown)) {
        const std::wstring root = std::wstring(1, letters[0]) + L":\\";
        StartLocks({}, {root});
    }
    return r;
}

using EjectW_t = CONFIGRET(WINAPI*)(DEVINST, PPNP_VETO_TYPE, LPWSTR, ULONG, ULONG);
using EjectExW_t = CONFIGRET(WINAPI*)(DEVINST, PPNP_VETO_TYPE, LPWSTR, ULONG, ULONG, HMACHINE);
EjectW_t EjectW_Orig, RemoveW_Orig;
EjectExW_t EjectExW_Orig, RemoveExW_Orig;

CONFIGRET WINAPI EjectW_Hook(DEVINST d, PPNP_VETO_TYPE t, LPWSTR n, ULONG l, ULONG f) {
    return HandleEject(L"ejetar", d, t, n, l, [&](PPNP_VETO_TYPE t2, LPWSTR n2, ULONG l2) { return EjectW_Orig(d, t2, n2, l2, f); });
}
CONFIGRET WINAPI EjectExW_Hook(DEVINST d, PPNP_VETO_TYPE t, LPWSTR n, ULONG l, ULONG f, HMACHINE m) {
    if (m) return EjectExW_Orig(d, t, n, l, f, m);  // Outro computador: não é com a gente.
    return HandleEject(L"ejetar", d, t, n, l,
                       [&](PPNP_VETO_TYPE t2, LPWSTR n2, ULONG l2) { return EjectExW_Orig(d, t2, n2, l2, f, m); });
}
CONFIGRET WINAPI RemoveW_Hook(DEVINST d, PPNP_VETO_TYPE t, LPWSTR n, ULONG l, ULONG f) {
    return HandleEject(L"remover", d, t, n, l, [&](PPNP_VETO_TYPE t2, LPWSTR n2, ULONG l2) { return RemoveW_Orig(d, t2, n2, l2, f); });
}
CONFIGRET WINAPI RemoveExW_Hook(DEVINST d, PPNP_VETO_TYPE t, LPWSTR n, ULONG l, ULONG f, HMACHINE m) {
    if (m) return RemoveExW_Orig(d, t, n, l, f, m);
    return HandleEject(L"remover", d, t, n, l,
                       [&](PPNP_VETO_TYPE t2, LPWSTR n2, ULONG l2) { return RemoveExW_Orig(d, t2, n2, l2, f, m); });
}

////////////////////////////////////////////////////////////////////////////////
// "Arquivo em Uso". A janela de progresso das operações de arquivo
// (OperationStatusWindow) troca o título para "Arquivo em Uso" quando um item
// está preso. Um WinEvent deste processo vê a troca; os itens são os
// selecionados na pasta de onde a operação saiu (a janela do Explorer mais
// acima na tela com seleção, ou a área de trabalho).

bool IsInUseTitle(const wchar_t* title) {
    static const wchar_t* const kTitles[] = {L"Arquivo em Uso", L"Pasta em Uso",    L"File In Use",
                                             L"Folder In Use",  L"Archivo en uso", L"Carpeta en uso"};
    for (const wchar_t* t : kTitles)
        if (!_wcsicmp(title, t)) return true;
    return false;
}

std::vector<std::wstring> SelectionOf(IDispatch* disp) {
    std::vector<std::wstring> out;
    IServiceProvider* sp = nullptr;
    IShellBrowser* sb = nullptr;
    IShellView* view = nullptr;
    IFolderView2* fv = nullptr;
    IShellItemArray* items = nullptr;
    if (SUCCEEDED(disp->QueryInterface(IID_PPV_ARGS(&sp))) &&
        SUCCEEDED(sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&sb))) && SUCCEEDED(sb->QueryActiveShellView(&view)) &&
        SUCCEEDED(view->QueryInterface(IID_PPV_ARGS(&fv))) && SUCCEEDED(fv->GetSelection(FALSE, &items)) && items) {
        DWORD count = 0;
        items->GetCount(&count);
        for (DWORD i = 0; i < count && out.size() < 500; i++) {
            IShellItem* item = nullptr;
            PWSTR path = nullptr;
            if (SUCCEEDED(items->GetItemAt(i, &item)) && SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) && path) {
                out.push_back(path);
                CoTaskMemFree(path);
            }
            if (item) item->Release();
        }
    }
    for (IUnknown* u : std::initializer_list<IUnknown*>{items, fv, view, sb, sp})
        if (u) u->Release();
    return out;
}

std::vector<std::wstring> SourceSelection() {
    // A ordem na tela (de cima para baixo) das janelas de pasta e da área de trabalho.
    struct Top {
        std::vector<HWND> order;
    } top;
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            reinterpret_cast<Top*>(l)->order.push_back(h);
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&top));
    auto rank = [&](HWND h) {
        auto it = std::find(top.order.begin(), top.order.end(), h);
        return it == top.order.end() ? top.order.size() : size_t(it - top.order.begin());
    };
    std::vector<std::pair<size_t, IDispatch*>> candidates;
    IShellWindows* windows = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&windows)))) {
        long count = 0;
        windows->get_Count(&count);
        for (long i = 0; i < count; i++) {
            VARIANT v;
            VariantInit(&v);
            v.vt = VT_I4;
            v.lVal = i;
            IDispatch* disp = nullptr;
            IWebBrowser2* browser = nullptr;
            SHANDLE_PTR hwnd = 0;
            if (SUCCEEDED(windows->Item(v, &disp)) && disp && SUCCEEDED(disp->QueryInterface(IID_PPV_ARGS(&browser))) &&
                SUCCEEDED(browser->get_HWND(&hwnd)) && IsWindowVisible(HWND(hwnd)) && !IsIconic(HWND(hwnd))) {
                candidates.push_back({rank(HWND(hwnd)), disp});
                disp = nullptr;
            }
            if (browser) browser->Release();
            if (disp) disp->Release();
        }
        VARIANT empty;
        VariantInit(&empty);
        long hwnd = 0;
        IDispatch* desktop = nullptr;
        if (SUCCEEDED(windows->FindWindowSW(&empty, &empty, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, &desktop)) && desktop)
            candidates.push_back({rank(GetShellWindow()), desktop});
        windows->Release();
    }
    std::sort(candidates.begin(), candidates.end(), [](auto& a, auto& b) { return a.first < b.first; });
    std::vector<std::wstring> out;
    for (auto& [r, disp] : candidates) {
        if (out.empty()) out = SelectionOf(disp);
        disp->Release();
    }
    return out;
}

DWORD WINAPI InUseThread(void* param) {
    HWND dialog = static_cast<HWND>(param);
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&InUseThread), &self);
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    const std::vector<std::wstring> files = SourceSelection();
    CoUninitialize();
    Wh_Log(L"arquivo em uso: %zu item(ns) selecionado(s)", files.size());
    if (!files.empty())
        StartLocks({L"--beside", std::to_wstring(reinterpret_cast<UINT_PTR>(dialog))}, files);
    if (self) FreeLibraryAndExitThread(self, 0);
    return 0;
}

std::mutex g_shownLock;
std::vector<HWND> g_shown;  // Diálogos com cartão aberto (enquanto o título for "em uso").

void CALLBACK OnWinEvent(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG obj, LONG child, DWORD, DWORD) {
    if (!g_set.fileInUse || !hwnd || obj != OBJID_WINDOW || child != CHILDID_SELF) return;
    wchar_t cls[32] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) || wcscmp(cls, L"OperationStatusWindow")) return;
    wchar_t title[128] = {};
    InternalGetWindowText(hwnd, title, ARRAYSIZE(title));
    const bool inUse = event != EVENT_OBJECT_HIDE && event != EVENT_OBJECT_DESTROY && IsWindowVisible(hwnd) && IsInUseTitle(title);
    std::lock_guard l(g_shownLock);
    auto it = std::find(g_shown.begin(), g_shown.end(), hwnd);
    if (!inUse) {
        if (it != g_shown.end()) g_shown.erase(it);
        return;
    }
    if (it != g_shown.end()) return;
    g_shown.push_back(hwnd);
    Wh_Log(L"arquivo em uso: \"%ls\"", title);
    if (HANDLE t = CreateThread(nullptr, 0, InUseThread, hwnd, 0, nullptr)) CloseHandle(t);
}

HANDLE g_watch = nullptr, g_stop = nullptr;

DWORD WINAPI WatchThread(void*) {
    // Dois ganchos: no meio dos dois ficam o foco, a seleção e cada mudança de posição (o Explorer manda muitas
    // por segundo), que acordariam esta linha à toa.
    HWINEVENTHOOK hooks[2] = {SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE, nullptr, OnWinEvent,
                                              GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT),
                              SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, OnWinEvent,
                                              GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT)};
    if (!hooks[0] || !hooks[1]) Wh_Log(L"arquivo em uso: SetWinEventHook falhou (%lu)", GetLastError());
    while (MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
    }
    for (HWINEVENTHOOK hook : hooks)
        if (hook) UnhookWinEvent(hook);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////

void LoadSettings() {
    g_set.eject = Wh_GetIntSetting(L"eject") != 0;
    g_set.fileInUse = Wh_GetIntSetting(L"fileInUse") != 0;
}

BOOL Wh_ModInit() {
    LoadSettings();
    HMODULE cfg = LoadLibraryExW(L"cfgmgr32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!cfg) {
        Wh_Log(L"cfgmgr32 não carregou");
        return FALSE;
    }
    auto hook = [&](const char* name, void* detour, void** orig) {
        void* target = reinterpret_cast<void*>(GetProcAddress(cfg, name));
        if (!target || !Wh_SetFunctionHook(target, detour, orig)) Wh_Log(L"gancho falhou: %S", name);
    };
    hook("CM_Request_Device_EjectW", reinterpret_cast<void*>(EjectW_Hook), reinterpret_cast<void**>(&EjectW_Orig));
    hook("CM_Request_Device_Eject_ExW", reinterpret_cast<void*>(EjectExW_Hook), reinterpret_cast<void**>(&EjectExW_Orig));
    hook("CM_Query_And_Remove_SubTreeW", reinterpret_cast<void*>(RemoveW_Hook), reinterpret_cast<void**>(&RemoveW_Orig));
    hook("CM_Query_And_Remove_SubTree_ExW", reinterpret_cast<void*>(RemoveExW_Hook),
         reinterpret_cast<void**>(&RemoveExW_Orig));
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_watch = CreateThread(nullptr, 0, WatchThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModUninit() {
    if (g_watch) {
        SetEvent(g_stop);
        WaitForSingleObject(g_watch, INFINITE);
        CloseHandle(g_watch);
        g_watch = nullptr;
    }
    if (g_stop) CloseHandle(g_stop);
    g_stop = nullptr;
}

void Wh_ModSettingsChanged() { LoadSettings(); }
