// Perfil do driver NVIDIA só para lv-convert.exe: o palco do conversor nunca
// tem o foco, e o recurso "Idle Application" do driver limita processos sem
// foco a 30 fps. Este perfil põe esse limite em 180 (a taxa do monitor).
// Uso (prompt elevado): nv-profile.exe create | delete | show
// Compilar: tools/build-nv-profile.sh
#include <windows.h>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <cwchar>

typedef void* (*QI)(unsigned);
struct Setting {
    unsigned version;
    wchar_t name[2048];
    unsigned id, type, location, isCurrentPredefined, isPredefinedValid;
    union { unsigned u32; unsigned char bin[4100]; } predefined;
    union { unsigned u32; unsigned char bin[4100]; } current;
};
struct App {
    unsigned version, isPredefined;
    wchar_t appName[2048], userFriendlyName[2048], launcher[2048], fileInFolder[2048];
};
struct Profile {
    unsigned version;
    wchar_t name[2048];
    unsigned gpuSupport, isPredefined, numOfApps, numOfSettings;
};

constexpr wchar_t kProfile[] = L"lv-convert (Context Menu lv)";
constexpr wchar_t kExe[] = L"lv-convert.exe";
constexpr unsigned kIdleMaxFps = 0x10835016;  // Idle Application Max FPS Limit

int wmain(int argc, wchar_t** argv) {
    const wchar_t* mode = argc > 1 ? argv[1] : L"show";
    HMODULE m = LoadLibraryW(L"nvapi64.dll");
    if (!m) { puts("nvapi64.dll ausente"); return 1; }
    auto qi = reinterpret_cast<QI>(GetProcAddress(m, "nvapi_QueryInterface"));
    auto init = reinterpret_cast<int (*)()>(qi(0x0150E828));
    auto createSession = reinterpret_cast<int (*)(void**)>(qi(0x0694D52E));
    auto load = reinterpret_cast<int (*)(void*)>(qi(0x375DBD6B));
    auto save = reinterpret_cast<int (*)(void*)>(qi(0xFCBC7E14));
    auto findProfile = reinterpret_cast<int (*)(void*, const wchar_t*, void**)>(qi(0x7E4A9A0B));
    auto findApp = reinterpret_cast<int (*)(void*, const wchar_t*, void**, App*)>(qi(0xEEE566B2));
    auto createProfile = reinterpret_cast<int (*)(void*, Profile*, void**)>(qi(0xCC176068));
    auto deleteProfile = reinterpret_cast<int (*)(void*, void*)>(qi(0x17093206));
    auto createApp = reinterpret_cast<int (*)(void*, void*, App*)>(qi(0x4347A9DE));
    auto setSetting = reinterpret_cast<int (*)(void*, void*, Setting*)>(qi(0x577DD202));
    auto getSetting = reinterpret_cast<int (*)(void*, void*, unsigned, Setting*)>(qi(0x73BF8338));
    if (!init || init() != 0) { puts("NVAPI não iniciou"); return 1; }
    void* s = nullptr;
    if (createSession(&s) || load(s)) { puts("sessão DRS falhou"); return 1; }
    if (!wcscmp(mode, L"backup") && argc > 2) {
        // Cópia de todo o banco de perfis do driver, para restaurar se preciso.
        auto toFile = reinterpret_cast<int (*)(void*, const wchar_t*)>(qi(0x2BE25DF8));
        int r = toFile ? toFile(s, argv[2]) : -1;
        printf("backup %d\n", r);
        return r != 0;
    }
    void* p = nullptr;
    int found = findProfile(s, kProfile, &p);
    if (!wcscmp(mode, L"delete")) {
        if (found) { puts("perfil não existe"); return 0; }
        int r = deleteProfile(s, p);
        int w = r ? r : save(s);
        printf("apagar %d, salvar %d\n", r, w);
        return r || w;
    }
    if (!wcscmp(mode, L"create")) {
        if (found) {
            Profile pr{};
            pr.version = sizeof(Profile) | (1 << 16);
            wcscpy(pr.name, kProfile);
            int r = createProfile(s, &pr, &p);
            if (r) { printf("criar perfil %d\n", r); return 1; }
            App a{};
            a.version = unsigned(offsetof(App, fileInFolder) + sizeof(a.fileInFolder)) | (2 << 16);
            wcscpy(a.appName, kExe);
            wcscpy(a.userFriendlyName, L"lv-convert");
            r = createApp(s, p, &a);
            if (r) { printf("criar aplicativo %d\n", r); return 1; }
        }
        Setting st{};
        st.version = sizeof(Setting) | (1 << 16);
        st.id = kIdleMaxFps;
        st.type = 0;
        st.current.u32 = 180;
        int r = setSetting(s, p, &st);
        int w = r ? r : save(s);
        printf("definir %d, salvar %d\n", r, w);
        if (r || w) return 1;
    }
    // show
    void* ap = nullptr;
    App a{};
    a.version = unsigned(offsetof(App, fileInFolder) + sizeof(a.fileInFolder)) | (2 << 16);
    int r = findApp(s, kExe, &ap, &a);
    printf("%ls: %s\n", kExe, r ? "sem perfil" : "com perfil");
    if (!r) {
        Setting st{};
        st.version = sizeof(Setting) | (1 << 16);
        int g = getSetting(s, ap, kIdleMaxFps, &st);
        printf("Idle Application Max FPS Limit: %s %u\n", g ? "(padrão)" : "=", g ? 0u : st.current.u32);
    }
    return 0;
}
