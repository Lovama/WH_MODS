// ==WindhawkMod==
// @id              lv-theme
// @name            Tema (lv)
// @description     Uma cor de destaque e um vidro para todos os mods (lv), ajustados num lugar só
// @version         1.0.3
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Tema (lv)

A cor de destaque e o vidro dos mods (lv) num lugar só. Mude aqui e o Context
Menu, o conversor, o Explorer GPU, o Flip 3D e o Desktop Marquee acompanham.

- **Cor de destaque**: vazio usa a do Windows; ou um código como `#9B5DE5`.
- **Vidro** (menu, animação e cartões do conversor): tom, opacidade do véu e
  desfoque.

Sem este mod (ou com ele desligado), cada mod usa os valores de sempre.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- accent: ""
  $name: Cor de destaque
  $description: Vazio usa a cor de destaque do Windows. Ou um código como #9B5DE5
- glassTint: "#161616"
  $name: Tom do vidro
  $description: A cor do véu sobre o desfoque
- glassVeil: 74
  $name: Opacidade do véu (%)
  $description: 0 mostra só o desfoque; 100 deixa o vidro sólido
- glassBlur: 40
  $name: Desfoque
  $description: Intensidade do desfoque atrás do vidro (o padrão é 40)
*/
// ==/WindhawkModSettings==

// The theme lives in HKCU\Software\Lovama\Tema while this mod runs (DWORD
// values Accent 0xRRGGBB, GlassTint 0xRRGGBB, GlassVeil 0-100, GlassBlur) and
// is removed when it stops, so every mod falls back to its own defaults. The
// mods read it when they open something; the ones that keep colors (Explorer
// GPU) also take the registered message "LvThemeChanged", broadcast here after
// each change. docs/CONEXOES.md describes the contract.
//
// It runs in a dedicated windhawk.exe process (a "tool mod"), so the key is
// written once, not by every process.

#include <windows.h>

#include <algorithm>
#include <string>

namespace {

constexpr wchar_t kKey[] = L"Software\\Lovama\\Tema";

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;
HANDLE g_toolMutex;

bool ParseHex(std::wstring text, DWORD& rgb) {
    while (!text.empty() && iswspace(text.front())) text.erase(text.begin());
    while (!text.empty() && iswspace(text.back())) text.pop_back();
    if (!text.empty() && text[0] == L'#') text.erase(0, 1);
    if (text.size() != 6) return false;
    wchar_t* end = nullptr;
    const unsigned long v = wcstoul(text.c_str(), &end, 16);
    if (!end || *end) return false;
    rgb = static_cast<DWORD>(v) & 0xFFFFFF;
    return true;
}

std::wstring StringSetting(const wchar_t* name) {
    PCWSTR v = Wh_GetStringSetting(name);
    std::wstring s = v ? v : L"";
    if (v) Wh_FreeStringSetting(v);
    return s;
}

void Broadcast() {
    static const UINT msg = RegisterWindowMessageW(L"LvThemeChanged");
    if (msg) PostMessageW(HWND_BROADCAST, msg, 0, 0);
}

void WriteTheme() {
    HKEY key;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, kKey, 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) !=
        ERROR_SUCCESS) {
        Wh_Log(L"Não deu para gravar o tema");
        return;
    }
    auto put = [&](const wchar_t* name, DWORD v) {
        RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof(v));
    };
    DWORD rgb = 0;
    if (ParseHex(StringSetting(L"accent"), rgb)) put(L"Accent", rgb);
    else RegDeleteValueW(key, L"Accent");
    put(L"GlassTint", ParseHex(StringSetting(L"glassTint"), rgb) ? rgb : 0x161616);
    put(L"GlassVeil", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"glassVeil"), 0, 100)));
    put(L"GlassBlur", static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"glassBlur"), 0, 120)));
    RegCloseKey(key);
    Broadcast();
    Wh_Log(L"Tema gravado");
}

void ClearTheme() {
    RegDeleteKeyW(HKEY_CURRENT_USER, kKey);
    Broadcast();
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
    g_toolMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
    if (!g_toolMutex) ExitProcess(1);
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        // A reload: the previous tool process is still closing (and clears the
        // theme on its way out). Take over once it's gone.
        const DWORD wait = WaitForSingleObject(g_toolMutex, 5000);
        if (wait != WAIT_OBJECT_0 && wait != WAIT_ABANDONED) ExitProcess(1);
    }
    g_role = Role::Tool;
    WriteTheme();
    // A process ends with its last thread: this one keeps it (and the theme)
    // alive until the mod stops (Wh_ModUninit ends the process).
    if (HANDLE keep = CreateThread(nullptr, 0, KeepAlive, nullptr, 0, nullptr))
        CloseHandle(keep);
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
    if (g_role == Role::Tool) WriteTheme();
}

void Wh_ModUninit() {
    if (g_role != Role::Tool) return;
    ClearTheme();
    ExitProcess(0);
}
