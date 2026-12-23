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
