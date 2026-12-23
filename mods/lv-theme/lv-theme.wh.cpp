// ==WindhawkMod==
// @id              lv-theme
// @name            Tema (lv)
// @description     Uma cor de destaque e um vidro para todos os mods (lv), ajustados num lugar só
// @version         1.1.2
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @license         MIT
// @compilerOptions -lole32 -luuid -lwindowscodecs -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Tema (lv)

A cor de destaque e o vidro dos mods (lv) num lugar só. Mude aqui e o Context
Menu, o conversor, o Explorer GPU, o Flip 3D e o Desktop Marquee acompanham.

- **Cor de destaque**: vazio usa a do Windows; ou um código como `#9B5DE5`.
- **Cor tirada do fundo** (liga e desliga numa chave): a cor de destaque sai da
  foto do papel de parede (ou do Fundo animado (lv), quando ligado) e muda junto
  com ela. Desligada, vale a cor de cima.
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
- accentFromWallpaper: false
  $name: Cor tirada do fundo
  $description: A cor de destaque sai da foto do papel de parede (ou do Fundo animado) e muda junto com ela. Desligue para usar a cor de cima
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

#include <shlobj.h>
#include <wincodec.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace {

constexpr wchar_t kKey[] = L"Software\\Lovama\\Tema";

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;

// lv 1.1: accent from the wallpaper (accentFromWallpaper).
SRWLOCK g_lock = SRWLOCK_INIT;
DWORD g_wallAccent = 0;        // 0xRRGGBB
bool g_wallAccentValid = false;
std::wstring g_wallKey;        // path + write time of the photo it came from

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
    AcquireSRWLockShared(&g_lock);
    const bool fromWall = Wh_GetIntSetting(L"accentFromWallpaper") != 0 && g_wallAccentValid;
    const DWORD wall = g_wallAccent;
    ReleaseSRWLockShared(&g_lock);
    if (fromWall) put(L"Accent", wall);
    else if (ParseHex(StringSetting(L"accent"), rgb)) put(L"Accent", rgb);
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

// The photo behind the desktop: the Fundo animado (lv) one while its key is
// there, else the Windows wallpaper (the transcoded copy covers slideshows).
std::wstring WallpaperPath() {
    wchar_t buffer[MAX_PATH * 2];
    DWORD size = sizeof(buffer);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Lovama\\Fundo", L"Image", RRF_RT_REG_SZ, nullptr, buffer,
                     &size) == ERROR_SUCCESS &&
        GetFileAttributesW(buffer) != INVALID_FILE_ATTRIBUTES)
        return buffer;
    size = sizeof(buffer);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"WallPaper", RRF_RT_REG_SZ, nullptr, buffer,
                     &size) == ERROR_SUCCESS &&
        buffer[0] && GetFileAttributesW(buffer) != INVALID_FILE_ATTRIBUTES)
        return buffer;
    PWSTR roaming = nullptr;
    std::wstring path;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &roaming)))
        path = std::wstring(roaming) + L"\\Microsoft\\Windows\\Themes\\TranscodedWallpaper";
    CoTaskMemFree(roaming);
    return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES ? path : std::wstring();
}

std::wstring FileKey(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data)) return path;
    wchar_t stamp[64];
    swprintf(stamp, 64, L"|%08X%08X|%08X", data.ftLastWriteTime.dwHighDateTime, data.ftLastWriteTime.dwLowDateTime,
             data.nFileSizeLow);
    return path + stamp;
}

void HslToRgb(float h, float s, float l, float& r, float& g, float& b) {
    auto hue = [](float p, float q, float t) {
        if (t < 0) t += 1;
        if (t > 1) t -= 1;
        if (t < 1.0f / 6) return p + (q - p) * 6 * t;
        if (t < 0.5f) return q;
        if (t < 2.0f / 3) return p + (q - p) * (2.0f / 3 - t) * 6;
        return p;
    };
    const float q = l < 0.5f ? l * (1 + s) : l + s - l * s, p = 2 * l - q;
    r = hue(p, q, h + 1.0f / 3);
    g = hue(p, q, h);
    b = hue(p, q, h - 1.0f / 3);
}

// The photo's most present vivid color, as an accent that reads on dark
// surfaces: hue buckets weighted by saturation and brightness (grays and
// blacks don't vote), the winning bucket's average, then saturation and
// lightness held in a range (never brighter than 62 % lightness).
bool AccentFromImage(const std::wstring& path, DWORD& out) {
    IWICImagingFactory* factory = nullptr;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))))
        return false;
    bool ok = false;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    UINT w = 0, h = 0;
    if (SUCCEEDED(factory->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                                     WICDecodeMetadataCacheOnDemand, &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w && h &&
        SUCCEEDED(factory->CreateBitmapScaler(&scaler))) {
        const UINT tw = 96, th = std::max<UINT>(1, static_cast<UINT>(96.0 * h / w));
        std::vector<BYTE> px(tw * th * 4);
        if (SUCCEEDED(scaler->Initialize(frame, tw, th, WICBitmapInterpolationModeFant)) &&
            SUCCEEDED(factory->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(scaler, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr,
                                            0, WICBitmapPaletteTypeCustom)) &&
            SUCCEEDED(converter->CopyPixels(nullptr, tw * 4, static_cast<UINT>(px.size()), px.data()))) {
            constexpr int kBins = 24;
            double weight[kBins] = {}, sr[kBins] = {}, sg[kBins] = {}, sb[kBins] = {}, total = 0;
            for (size_t i = 0; i + 3 < px.size(); i += 4) {
                const float b = px[i] / 255.0f, g = px[i + 1] / 255.0f, r = px[i + 2] / 255.0f;
                const float mx = std::max({r, g, b}), mn = std::min({r, g, b}), c = mx - mn;
                if (mx < 0.06f || c < 0.03f) continue;
                const float sat = c / mx;
                float hue = mx == r ? std::fmod((g - b) / c + 6.0f, 6.0f) : mx == g ? (b - r) / c + 2 : (r - g) / c + 4;
                const int bin = std::min(kBins - 1, static_cast<int>(hue / 6.0f * kBins));
                const double wgt = sat * mx;
                weight[bin] += wgt;
                sr[bin] += wgt * r;
                sg[bin] += wgt * g;
                sb[bin] += wgt * b;
                total += wgt;
            }
            int best = -1;
            double bestScore = 0;
            for (int i = 0; i < kBins; i++) {
                const double score =
                    weight[i] + 0.5 * (weight[(i + 1) % kBins] + weight[(i + kBins - 1) % kBins]);
                if (score > bestScore) bestScore = score, best = i;
            }
            // A gray or almost black photo has no color to give.
            if (best >= 0 && total > 0.0005 * (px.size() / 4)) {
                double wsum = 0, r = 0, g = 0, b = 0;
                for (int d = -1; d <= 1; d++) {
                    const int i = (best + d + kBins) % kBins;
                    wsum += weight[i], r += sr[i], g += sg[i], b += sb[i];
                }
                r /= wsum, g /= wsum, b /= wsum;
                const float mx = static_cast<float>(std::max({r, g, b})), mn = static_cast<float>(std::min({r, g, b}));
                float hh = 0;
                if (mx > mn) {
                    const float c = mx - mn;
                    hh = mx == static_cast<float>(r) ? std::fmod(static_cast<float>((g - b) / c) + 6.0f, 6.0f)
                         : mx == static_cast<float>(g) ? static_cast<float>((b - r) / c) + 2
                                                       : static_cast<float>((r - g) / c) + 4;
                    hh /= 6.0f;
                }
                float l = (mx + mn) / 2, s = mx == mn ? 0 : (mx - mn) / (1 - std::fabs(2 * l - 1));
                s = std::clamp(s, 0.45f, 0.85f);
                l = std::clamp(l, 0.50f, 0.62f);
                float fr, fg, fb;
                HslToRgb(hh, s, l, fr, fg, fb);
                auto byte = [](float v) { return static_cast<DWORD>(std::lround(std::clamp(v, 0.0f, 1.0f) * 255)); };
                out = (byte(fr) << 16) | (byte(fg) << 8) | byte(fb);
                ok = true;
            }
        }
    }
    if (converter) converter->Release();
    if (scaler) scaler->Release();
    if (frame) frame->Release();
    if (decoder) decoder->Release();
    factory->Release();
    return ok;
}

// Recomputes when the photo changed (path or file). True if the accent changed.
bool RefreshWallAccent() {
    const std::wstring path = WallpaperPath();
    const std::wstring key = path.empty() ? std::wstring() : FileKey(path);
    AcquireSRWLockShared(&g_lock);
    const bool same = key == g_wallKey;
    ReleaseSRWLockShared(&g_lock);
    if (same) return false;
    DWORD rgb = 0;
    const bool valid = !path.empty() && AccentFromImage(path, rgb);
    AcquireSRWLockExclusive(&g_lock);
    const bool changed = valid != g_wallAccentValid || (valid && rgb != g_wallAccent);
    g_wallKey = key;
    g_wallAccent = rgb;
    g_wallAccentValid = valid;
    ReleaseSRWLockExclusive(&g_lock);
    Wh_Log(L"Cor do fundo: %s -> %s #%06X", path.c_str(), valid ? L"ok" : L"sem cor", rgb);
    return changed;
}

// Watches the wallpaper (Control Panel\Desktop), the Fundo animado key and
// the Themes folder (slideshow); waits for the writes to settle, then
// recomputes. Nothing runs between changes.
DWORD WINAPI KeepAlive(void*) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HKEY desktop = nullptr, lovama = nullptr;
    RegOpenKeyExW(HKEY_CURRENT_USER, L"Control Panel\\Desktop", 0, KEY_NOTIFY, &desktop);
    RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Lovama", 0, KEY_NOTIFY, &lovama);
    HANDLE desktopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    HANDLE lovamaEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    std::wstring themes;
    PWSTR roaming = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &roaming)))
        themes = std::wstring(roaming) + L"\\Microsoft\\Windows\\Themes";
    CoTaskMemFree(roaming);
    HANDLE folder = themes.empty() ? INVALID_HANDLE_VALUE
                                   : FindFirstChangeNotificationW(themes.c_str(), FALSE,
                                                                  FILE_NOTIFY_CHANGE_LAST_WRITE |
                                                                      FILE_NOTIFY_CHANGE_FILE_NAME);
    // Each watch is set again before the photo is read: a change made meanwhile is not lost.
    const auto watch = [](HKEY key, BOOL subtree, HANDLE event) {
        ResetEvent(event);
        if (key) RegNotifyChangeKeyValue(key, subtree, REG_NOTIFY_CHANGE_LAST_SET | REG_NOTIFY_THREAD_AGNOSTIC, event, TRUE);
    };
    watch(desktop, FALSE, desktopEvent);
    watch(lovama, TRUE, lovamaEvent);
    for (;;) {
        if (RefreshWallAccent() && Wh_GetIntSetting(L"accentFromWallpaper")) WriteTheme();
        const HANDLE handles[3] = {desktopEvent, lovamaEvent, folder};
        const DWORD wait = WaitForMultipleObjects(folder != INVALID_HANDLE_VALUE ? 3 : 2, handles, FALSE, INFINITE);
        Sleep(700);  // a new wallpaper is written in several steps
        if (wait == WAIT_OBJECT_0) watch(desktop, FALSE, desktopEvent);
        else if (wait == WAIT_OBJECT_0 + 1) watch(lovama, TRUE, lovamaEvent);
        else if (wait == WAIT_OBJECT_0 + 2) FindNextChangeNotification(folder);
        else Sleep(1000);
    }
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
