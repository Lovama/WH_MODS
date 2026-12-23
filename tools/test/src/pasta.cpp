// Conversa com uma janela de pasta do Explorador que está fora da tela, sem tomar a frente nem o teclado: digita, aperta
// Ctrl+V, conta o que há na vista nativa e fotografa. Quem abre a janela e a leva para fora é o tools/test/filtro.ps1.
//   pasta.exe <hwnd> ação...   digita:abc  tecla:8  espera:300  conta  foto:arquivo.bmp  colar  desfazer
//   pasta.exe 0 guarda:arq | imagem | devolve:arq     a área de transferência do dono: guardar, pôr uma imagem, devolver
#include <windows.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <exdisp.h>
#include <shlwapi.h>
#include <wrl/client.h>
#include <cstdio>
#include <map>
#include <string>
#include <vector>
using Microsoft::WRL::ComPtr;

static HWND Overlay(HWND frame) {
    HWND found = nullptr;
    EnumChildWindows(frame, [](HWND h, LPARAM p) -> BOOL {
        wchar_t c[128];
        if (GetClassNameW(h, c, 128) && wcsstr(c, L"explorer-gpu-lv") && wcsstr(c, L"-overlay") && IsWindowVisible(h)) {
            *reinterpret_cast<HWND*>(p) = h;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&found));
    return found;
}

static ComPtr<IFolderView2> View(HWND frame) {
    ComPtr<IShellWindows> windows;
    CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&windows));
    long n = 0;
    if (windows) windows->get_Count(&n);
    for (long i = 0; i < n; i++) {
        VARIANT v{};
        v.vt = VT_I4;
        v.lVal = i;
        ComPtr<IDispatch> d;
        ComPtr<IWebBrowserApp> app;
        SHANDLE_PTR h = 0;
        if (windows->Item(v, &d) != S_OK || FAILED(d.As(&app)) || FAILED(app->get_HWND(&h)) || HWND(h) != frame) continue;
        ComPtr<IServiceProvider> sp;
        ComPtr<IShellBrowser> browser;
        ComPtr<IShellView> view;
        ComPtr<IFolderView2> fv;
        if (SUCCEEDED(d.As(&sp)) && SUCCEEDED(sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser))) &&
            SUCCEEDED(browser->QueryActiveShellView(&view)))
            view.As(&fv);
        return fv;
    }
    return nullptr;
}

static void Count(HWND frame) {
    ComPtr<IFolderView2> fv = View(frame);
    if (!fv) { puts("sem vista"); return; }
    int all = -1, selected = -1, focus = -1;
    fv->ItemCount(SVGIO_ALLVIEW, &all);
    fv->ItemCount(SVGIO_SELECTION, &selected);
    ComPtr<IShellItem> item;
    wchar_t* name = nullptr;
    if (SUCCEEDED(fv->GetFocusedItem(&focus)) && focus >= 0 && SUCCEEDED(fv->GetItem(focus, IID_PPV_ARGS(&item))))
        item->GetDisplayName(SIGDN_NORMALDISPLAY, &name);
    printf("na vista %d, selecionados %d, foco %ls\n", all, selected, name ? name : L"-");
    CoTaskMemFree(name);
}

// Os itens que a vista do Explorer tem a mais (dobrados) e os que já não estão no disco.
static void Check(HWND frame) {
    ComPtr<IFolderView2> fv = View(frame);
    ComPtr<IShellItemArray> items;
    if (!fv) return;
    DWORD n = 0;
    if (SUCCEEDED(fv->Items(SVGIO_ALLVIEW, IID_PPV_ARGS(&items)))) items->GetCount(&n);
    std::map<std::wstring, int> seen;
    int ghosts = 0;
    for (DWORD i = 0; i < n; i++) {
        ComPtr<IShellItem> item;
        wchar_t* path = nullptr;
        if (FAILED(items->GetItemAt(i, &item)) || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) continue;
        seen[path]++;
        if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) {
            if (!ghosts++) printf("     fantasma: %ls\n", PathFindFileNameW(path));
        }
        CoTaskMemFree(path);
    }
    int twice = 0;
    for (const auto& [path, times] : seen)
        if (times > 1 && !twice++) printf("     dobrado: %ls (%d vezes)\n", PathFindFileNameW(path.c_str()), times);
    printf("confere: %d dobrados, %d fantasmas\n", twice, ghosts);
}

static void Photo(HWND w, const wchar_t* path) {
    RECT r;
    GetWindowRect(w, &r);
    const int W = r.right - r.left, H = r.bottom - r.top;
    HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
    BITMAPINFO bi{{sizeof(BITMAPINFOHEADER), W, H, 1, 32, BI_RGB}};
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    SelectObject(dc, bmp);
    PrintWindow(w, dc, 2 /*PW_RENDERFULLCONTENT*/);
    GdiFlush();
    BITMAPFILEHEADER fh{0x4D42, DWORD(54 + W * H * 4), 0, 0, 54};
    FILE* f = _wfopen(path, L"wb");
    if (f) { fwrite(&fh, 14, 1, f); fwrite(&bi, 40, 1, f); fwrite(bits, 4, W * H, f); fclose(f); }
}

// Ctrl não chega por mensagem: o estado das teclas é o da linha da janela. Unida a ela por um instante, só ela o vê.
static void Control(HWND target, WPARAM key) {
    const DWORD thread = GetWindowThreadProcessId(target, nullptr);
    AttachThreadInput(GetCurrentThreadId(), thread, TRUE);
    BYTE keys[256], old[256];
    GetKeyboardState(old);
    memcpy(keys, old, 256);
    keys[VK_CONTROL] |= 0x80;
    SetKeyboardState(keys);
    PostMessageW(target, WM_KEYDOWN, key, 1);
    Sleep(150);
    SetKeyboardState(old);
    AttachThreadInput(GetCurrentThreadId(), thread, FALSE);
}

static bool Clip() {
    for (int i = 0; i < 20; i++) { if (OpenClipboard(nullptr)) return true; Sleep(50); }
    puts("a área de transferência não abriu");
    return false;
}

static void Keep(const wchar_t* path) {
    if (!Clip()) return;
    FILE* f = _wfopen(path, L"wb");
    int kept = 0, lost = 0;
    for (UINT format = 0; (format = EnumClipboardFormats(format));) {
        if (format == CF_BITMAP || format == CF_PALETTE || format == CF_ENHMETAFILE || format == CF_METAFILEPICT) { lost++; continue; }
        HANDLE h = GetClipboardData(format);
        void* p = h ? GlobalLock(h) : nullptr;
        if (!p) { lost++; continue; }
        const DWORD size = DWORD(GlobalSize(h));
        wchar_t name[128] = L"";
        if (format >= 0xC000) GetClipboardFormatNameW(format, name, 128);
        fwrite(&format, 4, 1, f); fwrite(name, 2, 128, f); fwrite(&size, 4, 1, f); fwrite(p, 1, size, f);
        GlobalUnlock(h);
        kept++;
    }
    fclose(f);
    CloseClipboard();
    printf("guardados %d formatos (%d de fora)\n", kept, lost);
}

static void Restore(const wchar_t* path) {
    FILE* f = _wfopen(path, L"rb");
    if (!f || !Clip()) return;
    EmptyClipboard();
    int n = 0;
    UINT format; wchar_t name[128]; DWORD size;
    while (fread(&format, 4, 1, f) == 1 && fread(name, 2, 128, f) == 128 && fread(&size, 4, 1, f) == 1) {
        HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, size ? size : 1);
        fread(GlobalLock(h), 1, size, f);
        GlobalUnlock(h);
        n += SetClipboardData(name[0] ? RegisterClipboardFormatW(name) : format, h) != nullptr;
    }
    CloseClipboard();
    fclose(f);
    printf("devolvidos %d formatos\n", n);
}

static void Image() {
    const int W = 320, H = 200;
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, 40 + W * H * 4);
    auto* p = static_cast<BYTE*>(GlobalLock(h));
    *reinterpret_cast<BITMAPINFOHEADER*>(p) = {40, W, H, 1, 32, BI_RGB};
    for (int i = 0; i < W * H; i++) reinterpret_cast<DWORD*>(p + 40)[i] = DWORD((i % W) * 255 / W) << 16 | 0x4080;
    GlobalUnlock(h);
    if (!Clip()) return;
    EmptyClipboard();
    SetClipboardData(CF_DIB, h);
    // Fora do histórico e da nuvem: é um teste, não algo que o dono copiou.
    const DWORD zero = 0;
    for (const wchar_t* name : {L"ExcludeClipboardContentFromMonitorProcessing", L"CanIncludeInClipboardHistory", L"CanUploadToCloudClipboard"}) {
        HGLOBAL z = GlobalAlloc(GMEM_MOVEABLE, 4);
        *static_cast<DWORD*>(GlobalLock(z)) = zero;
        GlobalUnlock(z);
        SetClipboardData(RegisterClipboardFormatW(name), z);
    }
    CloseClipboard();
    puts("imagem na área de transferência");
}

int wmain(int argc, wchar_t** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const HWND frame = argc > 1 ? HWND(ULONG_PTR(_wcstoui64(argv[1], nullptr, 10))) : nullptr;
    for (int i = 2; i < argc; i++) {
        const std::wstring a = argv[i];
        const size_t colon = a.find(L':');
        const std::wstring what = a.substr(0, colon), arg = colon == a.npos ? L"" : a.substr(colon + 1);
        const HWND pane = frame ? Overlay(frame) : nullptr;
        if (what == L"espera") Sleep(_wtoi(arg.c_str()));
        else if (what == L"guarda") Keep(arg.c_str());
        else if (what == L"devolve") Restore(arg.c_str());
        else if (what == L"imagem") Image();
        else if (!pane) { puts("sem a janela de desenho do Explorer GPU"); return 1; }
        else if (what == L"digita") for (wchar_t c : arg) { PostMessageW(pane, WM_CHAR, c, 1); Sleep(40); }
        else if (what == L"tecla") { DWORD_PTR r; SendMessageTimeoutW(pane, WM_KEYDOWN, _wtoi(arg.c_str()), 1, SMTO_ABORTIFHUNG, 3000, &r); Sleep(40); }
        else if (what == L"conta") Count(frame);
        else if (what == L"confere") Check(frame);
        else if (what == L"foto") Photo(frame, arg.c_str());
        else if (what == L"colar") Control(pane, 'V');
        else if (what == L"desfazer") Control(pane, 'Z');
        else { printf("ação desconhecida: %ls\n", what.c_str()); return 1; }
    }
    return 0;
}
