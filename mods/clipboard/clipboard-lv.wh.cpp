// ==WindhawkMod==
// @id              clipboard-lv
// @name            Área de transferência (lv)
// @description     Histórico da área de transferência em vidro: Win+V abre perto do cursor de texto, com busca, imagens, arquivos e itens fixados
// @version         1.0
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -luser32 -lshell32 -lshlwapi -lwindowscodecs
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Área de transferência (lv)

Troca o painel do Win+V do Windows por um cartão de vidro do Conversor
(lv-convert), desenhado dentro do Explorer a 180 Hz:

- **Win+V** abre o cartão logo abaixo do cursor de texto (ou do ponteiro).
  Digite para buscar; ↑/↓ escolhem; **Enter** ou o clique cola na janela em
  que você estava. **Del** apaga um item (Ctrl+Z desfaz enquanto o cartão
  está aberto); **Ctrl+P** ou o alfinete fixa. Win+V de novo, Esc ou clicar
  fora fecha.
- Guarda **textos, imagens e arquivos copiados** (até 50, mais os fixados),
  em `%LOCALAPPDATA%\lv-clipboard`. Os não fixados somem quando o Windows
  reinicia, como no histórico do Windows; os fixados ficam. Uma queda ou
  reinício do Explorer não apaga nada.
- **Senhas não entram**: o que o app marca para ficar fora do histórico
  (gerenciadores de senha fazem isso) é ignorado, como no Windows.

Precisa do Conversor (lv-convert) instalado.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- winV: true
  $name: Win+V abre o histórico
  $description: No lugar do painel do Windows. Desligado, o histórico continua sendo guardado, mas o Win+V volta a ser o do Windows
- maxItems: 50
  $name: Quantos itens guardar
  $description: Além dos fixados. Os mais velhos saem primeiro
- images: true
  $name: Guardar imagens
  $description: Capturas de tela e imagens copiadas (em PNG)
- files: true
  $name: Guardar arquivos copiados
  $description: A lista de arquivos copiados no Explorer (só os caminhos, não os arquivos)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <string>
#include <vector>

struct {
    bool winV = true, images = true, files = true;
    int maxItems = 50;
} g_set;

std::wstring Expand(const wchar_t* text) {
    wchar_t out[MAX_PATH * 2];
    const DWORD n = ExpandEnvironmentStringsW(text, out, ARRAYSIZE(out));
    return n && n <= ARRAYSIZE(out) ? std::wstring(out) : std::wstring();
}

std::wstring g_dir;  // %LOCALAPPDATA%\lv-clipboard\ (com a barra no fim)

////////////////////////////////////////////////////////////////////////////////
// O índice: o mesmo formato que o cartão (converter/tools/clip.inc) lê e grava.

struct Item {
    std::wstring id, hash, extra, preview;
    wchar_t kind = L't';
    bool pinned = false;
    ULONGLONG time = 0;
};

std::string Utf8(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), nullptr, 0, nullptr, nullptr);
    std::string s(size_t(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), int(w.size()), s.data(), n, nullptr, nullptr);
    return s;
}

std::wstring Wide(const std::string& s) {
    if (s.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0);
    std::wstring w(size_t(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), n);
    return w;
}

bool ReadAll(const std::wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    bool ok = size.QuadPart < (64LL << 20);
    if (ok) {
        out.resize(size_t(size.QuadPart));
        DWORD got = 0;
        ok = out.empty() || (ReadFile(h, out.data(), DWORD(out.size()), &got, nullptr) && got == out.size());
    }
    CloseHandle(h);
    return ok;
}

bool WriteAll(const std::wstring& path, const void* data, size_t size) {
    const std::wstring tmp = path + L".tmp";
    HANDLE h = CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    DWORD wrote = 0;
    const bool ok = !size || (WriteFile(h, data, DWORD(size), &wrote, nullptr) && wrote == size);
    CloseHandle(h);
    if (!ok || !MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING)) {
        DeleteFileW(tmp.c_str());
        return false;
    }
    return true;
}

struct IndexLock {
    HANDLE m = CreateMutexW(nullptr, FALSE, L"Local\\lv-clipboard");
    IndexLock() {
        if (m) WaitForSingleObject(m, 2000);
    }
    ~IndexLock() {
        if (m) {
            ReleaseMutex(m);
            CloseHandle(m);
        }
    }
};

std::vector<std::wstring> Split(const std::wstring& line, wchar_t sep) {
    std::vector<std::wstring> out;
    size_t a = 0;
    for (size_t b; (b = line.find(sep, a)) != std::wstring::npos; a = b + 1) out.push_back(line.substr(a, b - a));
    out.push_back(line.substr(a));
    return out;
}

std::vector<Item> LoadIndex(std::wstring* header) {
    std::vector<Item> out;
    std::string raw;
    if (!ReadAll(g_dir + L"index.txt", raw)) return out;
    bool first = true;
    for (auto line : Split(Wide(raw), L'\n')) {
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (first) {
            first = false;
            if (header) *header = line;
            continue;
        }
        const auto f = Split(line, L'\t');
        if (f.size() < 7 || f[0].empty()) continue;
        Item it;
        it.id = f[0];
        it.kind = f[1].empty() ? L't' : f[1][0];
        it.pinned = f[2] == L"1";
        it.time = _wcstoui64(f[3].c_str(), nullptr, 10);
        it.hash = f[4];
        it.extra = f[5];
        it.preview = f[6];
        out.push_back(std::move(it));
    }
    return out;
}

void SaveIndex(const std::wstring& header, const std::vector<Item>& items) {
    std::wstring text = header + L"\n";
    for (const auto& it : items)
        text += it.id + L"\t" + std::wstring(1, it.kind) + L"\t" + (it.pinned ? L"1" : L"0") + L"\t" + std::to_wstring(it.time) +
                L"\t" + it.hash + L"\t" + it.extra + L"\t" + it.preview + L"\n";
    const std::string bytes = Utf8(text);
    WriteAll(g_dir + L"index.txt", bytes.data(), bytes.size());
}

const wchar_t* Ext(wchar_t kind) { return kind == L'i' ? L".png" : kind == L'f' ? L".lst" : L".txt"; }

void DropPayload(const Item& it) { DeleteFileW((g_dir + it.id + Ext(it.kind)).c_str()); }

ULONGLONG NowUnixMs() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    const ULONGLONG t = (ULONGLONG(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    return (t - 116444736000000000ULL) / 10000;
}

// Quando o Windows ligou (ms desde 1970). Muda só ao reiniciar: uma queda do Explorer não apaga o histórico.
ULONGLONG BootUnixMs() { return NowUnixMs() - GetTickCount64(); }

// "lv-clipboard\t2\t<quando o Windows ligou>".
std::wstring MyHeader() { return L"lv-clipboard\t2\t" + std::to_wstring(BootUnixMs()); }

bool SameBoot(const std::wstring& header) {
    const auto f = Split(header, L'\t');
    if (f.size() < 3 || f[0] != L"lv-clipboard" || f[1] != L"2") return false;
    const LONGLONG diff = LONGLONG(_wcstoui64(f[2].c_str(), nullptr, 10)) - LONGLONG(BootUnixMs());
    return diff > -60000 && diff < 60000;  // O relógio pode ter sido acertado um pouco.
}

// Ao assumir: se o Windows reiniciou, os não fixados saem. Sobras de "apagar" do cartão também.
void StartupCleanup() {
    IndexLock lock;
    std::wstring header;
    auto items = LoadIndex(&header);
    const std::wstring mine = MyHeader();
    if (!SameBoot(header)) {
        size_t dropped = 0;
        std::vector<Item> keep;
        for (auto& it : items) {
            if (it.pinned) keep.push_back(it);
            else {
                DropPayload(it);
                dropped++;
            }
        }
        SaveIndex(mine, keep);
        Wh_Log(L"Windows reiniciou: %zu item(ns) não fixado(s) saíram, %zu fixado(s) ficam", dropped, keep.size());
    }
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((g_dir + L"*.del.*").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do DeleteFileW((g_dir + fd.cFileName).c_str());
        while (FindNextFileW(find, &fd));
        FindClose(find);
    }
}

////////////////////////////////////////////////////////////////////////////////
// O que foi copiado.

std::wstring HashOf(const void* data, size_t size) {
    ULONGLONG h = 14695981039346656037ULL;  // FNV-1a
    const BYTE* p = static_cast<const BYTE*>(data);
    for (size_t i = 0; i < size; i++) h = (h ^ p[i]) * 1099511628211ULL;
    wchar_t b[20];
    swprintf_s(b, L"%016llx", h);
    return b;
}

std::wstring PreviewOf(const std::wstring& text) {
    std::wstring out;
    bool space = false;
    for (wchar_t c : text) {
        if (out.size() >= 400) break;
        if (c < 32 || c == 127 || iswspace(c)) {
            space = !out.empty();
            continue;
        }
        if (space) out += L' ';
        space = false;
        out += c;
    }
    return out;
}

// Um DIB (CF_DIB ou CF_DIBV5) de 24 ou 32 bits em PNG.
bool DibToPng(IWICImagingFactory* wic, const BYTE* dib, size_t size, std::string& png, UINT& outW, UINT& outH) {
    if (size < sizeof(BITMAPINFOHEADER)) return false;
    const auto* bi = reinterpret_cast<const BITMAPINFOHEADER*>(dib);
    const int w = bi->biWidth, h = std::abs(bi->biHeight), bpp = bi->biBitCount;
    if (w <= 0 || h <= 0 || w > 20000 || h > 20000 || (bpp != 24 && bpp != 32)) return false;
    if (bi->biCompression != BI_RGB && bi->biCompression != BI_BITFIELDS) return false;
    size_t offset = bi->biSize + size_t(bi->biClrUsed) * 4;
    if (bi->biCompression == BI_BITFIELDS && bi->biSize == sizeof(BITMAPINFOHEADER)) offset += 12;
    const size_t stride = ((size_t(w) * bpp + 31) / 32) * 4;
    if (offset + stride * h > size) return false;
    std::vector<BYTE> px(size_t(w) * h * 4);
    bool anyAlpha = false;
    for (int y = 0; y < h; y++) {
        const BYTE* src = dib + offset + stride * size_t(bi->biHeight > 0 ? h - 1 - y : y);
        BYTE* dst = px.data() + size_t(y) * w * 4;
        for (int x = 0; x < w; x++) {
            const BYTE* s = src + size_t(x) * (bpp / 8);
            dst[x * 4] = s[0];
            dst[x * 4 + 1] = s[1];
            dst[x * 4 + 2] = s[2];
            dst[x * 4 + 3] = bpp == 32 ? s[3] : 255;
            anyAlpha |= bpp == 32 && s[3];
        }
    }
    if (bpp == 32 && !anyAlpha)  // O DIB comum vem com alfa zerado: é opaco.
        for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;
    IWICBitmap* bmp = nullptr;
    IStream* stream = nullptr;
    IWICBitmapEncoder* enc = nullptr;
    IWICBitmapFrameEncode* frame = nullptr;
    bool ok = SUCCEEDED(wic->CreateBitmapFromMemory(UINT(w), UINT(h), GUID_WICPixelFormat32bppBGRA, UINT(w) * 4,
                                                    UINT(px.size()), px.data(), &bmp)) &&
              SUCCEEDED(CreateStreamOnHGlobal(nullptr, TRUE, &stream)) &&
              SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) &&
              SUCCEEDED(enc->Initialize(stream, WICBitmapEncoderNoCache)) &&
              SUCCEEDED(enc->CreateNewFrame(&frame, nullptr)) && SUCCEEDED(frame->Initialize(nullptr)) &&
              SUCCEEDED(frame->WriteSource(bmp, nullptr)) && SUCCEEDED(frame->Commit()) && SUCCEEDED(enc->Commit());
    if (ok) {
        HGLOBAL mem = nullptr;
        ok = SUCCEEDED(GetHGlobalFromStream(stream, &mem));
        STATSTG st{};
        if (ok) ok = SUCCEEDED(stream->Stat(&st, STATFLAG_NONAME));
        if (ok) {
            const void* p = GlobalLock(mem);
            png.assign(static_cast<const char*>(p), size_t(st.cbSize.QuadPart));
            GlobalUnlock(mem);
        }
    }
    for (IUnknown* u : std::initializer_list<IUnknown*>{frame, enc, stream, bmp})
        if (u) u->Release();
    outW = UINT(w);
    outH = UINT(h);
    return ok;
}

bool PngSize(IWICImagingFactory* wic, const std::string& png, UINT& w, UINT& h) {
    IWICStream* stream = nullptr;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    const bool ok = SUCCEEDED(wic->CreateStream(&stream)) &&
                    SUCCEEDED(stream->InitializeFromMemory(reinterpret_cast<BYTE*>(const_cast<char*>(png.data())),
                                                           DWORD(png.size()))) &&
                    SUCCEEDED(wic->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand, &dec)) &&
                    SUCCEEDED(dec->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h));
    for (IUnknown* u : std::initializer_list<IUnknown*>{frame, dec, stream})
        if (u) u->Release();
    return ok;
}

struct Capture {
    wchar_t kind = 0;  // 0: nada para guardar.
    std::wstring text, ownId;
    std::vector<std::wstring> files;
    std::string png, dib;
};

UINT g_fmtPng, g_fmtOwn, g_fmtExclude, g_fmtHistory, g_fmtIgnore;

std::string ClipBytes(UINT format) {
    std::string out;
    if (HANDLE h = GetClipboardData(format)) {
        if (const void* p = GlobalLock(h)) {
            out.assign(static_cast<const char*>(p), GlobalSize(h));
            GlobalUnlock(h);
        }
    }
    return out;
}

// Lê a área de transferência (aberta pelo menor tempo possível).
Capture ReadClipboard(HWND hwnd) {
    Capture c;
    bool open = false;
    for (int i = 0; i < 10 && !(open = OpenClipboard(hwnd)); i++) Sleep(15);
    if (!open) return c;
    // Fora do histórico: o que o app pede (senhas) e o que pede para ser ignorado.
    bool skip = IsClipboardFormatAvailable(g_fmtExclude) || IsClipboardFormatAvailable(g_fmtIgnore);
    if (!skip && IsClipboardFormatAvailable(g_fmtHistory)) {
        const std::string v = ClipBytes(g_fmtHistory);
        skip = v.size() >= 4 && *reinterpret_cast<const DWORD*>(v.data()) == 0;
    }
    if (!skip && IsClipboardFormatAvailable(g_fmtOwn)) {
        const std::string v = ClipBytes(g_fmtOwn);
        c.ownId.assign(reinterpret_cast<const wchar_t*>(v.data()), wcsnlen(reinterpret_cast<const wchar_t*>(v.data()), v.size() / 2));
    } else if (!skip && IsClipboardFormatAvailable(CF_HDROP)) {
        if (g_set.files)
            if (HANDLE h = GetClipboardData(CF_HDROP)) {
                const UINT n = DragQueryFileW(static_cast<HDROP>(h), 0xFFFFFFFF, nullptr, 0);
                for (UINT i = 0; i < n && i < 5000; i++) {
                    wchar_t path[MAX_PATH * 4];
                    if (DragQueryFileW(static_cast<HDROP>(h), i, path, ARRAYSIZE(path))) c.files.push_back(path);
                }
                if (!c.files.empty()) c.kind = L'f';
            }
    } else if (!skip && IsClipboardFormatAvailable(CF_UNICODETEXT)) {
        if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
            if (const auto* p = static_cast<const wchar_t*>(GlobalLock(h))) {
                c.text.assign(p, wcsnlen(p, GlobalSize(h) / sizeof(wchar_t)));
                GlobalUnlock(h);
            }
        }
        if (c.text.size() <= (4u << 20) && c.text.find_first_not_of(L" \t\r\n") != std::wstring::npos) c.kind = L't';
    } else if (!skip && g_set.images) {
        if (IsClipboardFormatAvailable(g_fmtPng)) c.png = ClipBytes(g_fmtPng);
        if (c.png.empty()) c.dib = ClipBytes(IsClipboardFormatAvailable(CF_DIBV5) ? CF_DIBV5 : CF_DIB);
        if ((!c.png.empty() || !c.dib.empty()) && c.png.size() + c.dib.size() < (200u << 20)) c.kind = L'i';
    }
    CloseClipboard();
    return c;
}

IWICImagingFactory* g_wic = nullptr;

void Store(Capture& c) {
    if (!c.ownId.empty()) {
        // O cartão colou um item: ele só sobe.
        IndexLock lock;
        std::wstring header;
        auto items = LoadIndex(&header);
        auto it = std::find_if(items.begin(), items.end(), [&](const Item& i) { return i.id == c.ownId; });
        if (it != items.end()) {
            Item moved = *it;
            moved.time = NowUnixMs();
            items.erase(it);
            items.insert(items.begin(), moved);
            SaveIndex(header, items);
        }
        return;
    }
    if (!c.kind) return;
    Item item;
    item.kind = c.kind;
    item.time = NowUnixMs();
    std::string payload;
    if (c.kind == L't') {
        payload = Utf8(c.text);
        item.preview = PreviewOf(c.text);
    } else if (c.kind == L'f') {
        std::wstring list, names;
        for (const auto& f : c.files) {
            list += f + L"\n";
            if (names.size() < 400) names += (names.empty() ? L"" : L" · ") + std::wstring(PathFindFileNameW(f.c_str()));
        }
        payload = Utf8(list);
        item.preview = PreviewOf(names);
        item.extra = std::to_wstring(c.files.size());
    } else {
        UINT w = 0, h = 0;
        if (!c.png.empty()) {
            payload = std::move(c.png);
            if (!g_wic || !PngSize(g_wic, payload, w, h)) return;
        } else if (!g_wic || !DibToPng(g_wic, reinterpret_cast<const BYTE*>(c.dib.data()), c.dib.size(), payload, w, h)) {
            return;
        }
        item.extra = std::to_wstring(w) + L"x" + std::to_wstring(h);
        item.preview = L"Imagem " + item.extra;
    }
    item.hash = HashOf(payload.data(), payload.size());
    IndexLock lock;
    std::wstring header;
    auto items = LoadIndex(&header);
    if (header.empty()) header = MyHeader();
    // O mesmo conteúdo de novo: o item sobe (fixado continua fixado).
    auto same = std::find_if(items.begin(), items.end(), [&](const Item& i) { return i.kind == item.kind && i.hash == item.hash; });
    if (same != items.end()) {
        Item moved = *same;
        moved.time = item.time;
        items.erase(same);
        items.insert(items.begin(), moved);
        SaveIndex(header, items);
        return;
    }
    item.id = std::to_wstring(item.time) + L"-" + item.hash.substr(0, 6);
    if (!WriteAll(g_dir + item.id + Ext(item.kind), payload.data(), payload.size())) {
        Wh_Log(L"não gravou %ls", item.id.c_str());
        return;
    }
    items.insert(items.begin(), item);
    // Passou do limite: saem os mais velhos não fixados.
    int unpinned = 0;
    for (auto it = items.begin(); it != items.end();) {
        if (!it->pinned && ++unpinned > g_set.maxItems) {
            DropPayload(*it);
            it = items.erase(it);
        } else {
            ++it;
        }
    }
    SaveIndex(header, items);
}

////////////////////////////////////////////////////////////////////////////////
// O cartão: como o Espiar e o Em uso, uma cópia nova do lv-stage.dll numa linha de execução própria
// dentro do Explorer.

constexpr wchar_t kCardTitle[] = L"Área de transferência";

struct CardJob {
    std::wstring dll, cmd;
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
    delete job;
    FreeLibraryAndExitThread(self, 0);
    return 0;
}

HWND OpenCard() {
    struct Find {
        HWND found = nullptr;
    } f;
    EnumWindows(
        [](HWND h, LPARAM l) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            wchar_t cls[32] = {}, title[64] = {};
            if (pid == GetCurrentProcessId() && GetClassNameW(h, cls, 32) && !wcscmp(cls, L"LvConvertTool") &&
                InternalGetWindowText(h, title, 64) && !wcscmp(title, kCardTitle) && IsWindowVisible(h)) {
                reinterpret_cast<Find*>(l)->found = h;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&f));
    return f.found;
}

void ShowCard() {
    // Win+V de novo com o cartão aberto: fecha.
    if (HWND open = OpenCard()) {
        PostMessageW(open, WM_CLOSE, 0, 0);
        return;
    }
    const std::wstring dll = Expand(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll");
    if (dll.empty() || GetFileAttributesW(dll.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"cartão: o Conversor (lv-stage.dll) não está instalado");
        return;
    }
    // Onde abrir: logo abaixo do cursor de texto da janela em foco; sem ele, do ponteiro.
    HWND target = GetForegroundWindow();
    POINT at{}, top{};
    GUITHREADINFO gti{sizeof(gti)};
    if (target && GetGUIThreadInfo(GetWindowThreadProcessId(target, nullptr), &gti) && gti.hwndCaret &&
        !IsRectEmpty(&gti.rcCaret)) {
        at = {gti.rcCaret.left, gti.rcCaret.bottom};
        top = {gti.rcCaret.left, gti.rcCaret.top};
        ClientToScreen(gti.hwndCaret, &at);
        ClientToScreen(gti.hwndCaret, &top);
    } else {
        GetCursorPos(&at);
        top = at;
        at.y += 12;
    }
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    const std::wstring dir = std::wstring(temp) + L"lv-stage\\";
    CreateDirectoryW(dir.c_str(), nullptr);
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileW((dir + L"lv-clip-*.dll").c_str(), &fd);
    if (find != INVALID_HANDLE_VALUE) {
        do DeleteFileW((dir + fd.cFileName).c_str());  // As que ainda estão em uso ficam.
        while (FindNextFileW(find, &fd));
        FindClose(find);
    }
    const std::wstring copy = dir + L"lv-clip-" + std::to_wstring(GetTickCount64()) + L".dll";
    if (!CopyFileW(dll.c_str(), copy.c_str(), FALSE)) return;
    std::wstring folder = g_dir;
    if (!folder.empty() && folder.back() == L'\\') folder.pop_back();
    const std::wstring cmd = L"--near " + std::to_wstring(at.x) + L"," + std::to_wstring(at.y) + L"," + std::to_wstring(top.y) +
                             L" --from " + std::to_wstring(reinterpret_cast<UINT_PTR>(target)) + L" clip \"" + folder + L"\"";
    auto* job = new CardJob{copy, cmd};
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&CardThread), &job->self);
    if (HANDLE t = CreateThread(nullptr, 0, CardThread, job, 0, nullptr)) {
        CloseHandle(t);
        return;
    }
    if (job->self) FreeLibrary(job->self);
    DeleteFileW(copy.c_str());
    delete job;
}

////////////////////////////////////////////////////////////////////////////////
// Win+V. Um gancho de teclado de baixo nível na linha de execução do ouvinte: engole o V (descida e
// subida) e avisa a janela, que abre o cartão. Uma tecla vazia (0xE8) enquanto o Win está apertado faz o
// Windows não abrir o Iniciar ao soltar o Win.

constexpr UINT WM_LV_OPEN = WM_APP + 1;
constexpr UINT_PTR kDebounce = 1;
HWND g_listener = nullptr;
HHOOK g_keyHook = nullptr;
bool g_lwin = false, g_rwin = false, g_eatV = false;

LRESULT CALLBACK KeyHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION) {
        const auto* k = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lp);
        const bool down = wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN, up = wp == WM_KEYUP || wp == WM_SYSKEYUP;
        if (k->vkCode == VK_LWIN) g_lwin = down ? true : up ? false : g_lwin;
        else if (k->vkCode == VK_RWIN) g_rwin = down ? true : up ? false : g_rwin;
        else if (k->vkCode == 'V') {
            if (down && g_eatV) return 1;  // Repetição com a tecla presa.
            if (down && (g_lwin || g_rwin) && g_set.winV && GetAsyncKeyState(VK_CONTROL) >= 0 &&
                GetAsyncKeyState(VK_MENU) >= 0 && GetAsyncKeyState(VK_SHIFT) >= 0) {
                g_eatV = true;
                PostMessageW(g_listener, WM_LV_OPEN, 0, 0);
                return 1;
            }
            if (up && g_eatV) {
                g_eatV = false;
                return 1;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

LRESULT CALLBACK ListenerProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CLIPBOARDUPDATE:
            // Alguns apps põem os formatos aos poucos: espera eles terminarem.
            SetTimer(hwnd, kDebounce, 60, nullptr);
            return 0;
        case WM_TIMER:
            if (wp == kDebounce) {
                KillTimer(hwnd, kDebounce);
                Capture c = ReadClipboard(hwnd);
                Store(c);
            }
            return 0;
        case WM_LV_OPEN: {
            INPUT in[2] = {};
            in[0].type = in[1].type = INPUT_KEYBOARD;
            in[0].ki.wVk = in[1].ki.wVk = 0xE8;
            in[1].ki.dwFlags = KEYEVENTF_KEYUP;
            SendInput(2, in, sizeof(INPUT));
            ShowCard();
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

HANDLE g_thread = nullptr;
DWORD g_threadId = 0;
HANDLE g_stop = nullptr;

void UpdateKeyHook() {
    // Na linha de execução do ouvinte (o gancho precisa de uma fila de mensagens).
    if (g_set.winV && !g_keyHook) {
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&KeyHook), &self);
        g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, self, 0);
        if (!g_keyHook) Wh_Log(L"Win+V: o gancho de teclado falhou (%lu)", GetLastError());
    } else if (!g_set.winV && g_keyHook) {
        UnhookWindowsHookEx(g_keyHook);
        g_keyHook = nullptr;
        g_lwin = g_rwin = g_eatV = false;
    }
}

constexpr UINT WM_LV_SETTINGS = WM_APP + 2;

DWORD WINAPI ListenerThread(void*) {
    // Só um Explorer escuta: há vários processos quando as pastas abrem em processo separado (ou num
    // Explorer aberto como administrador). O primeiro pega o mutex; os outros esperam e assumem se ele sair.
    HANDLE owner = CreateMutexW(nullptr, FALSE, L"Local\\lv-clipboard-listener");
    if (!owner) owner = OpenMutexW(SYNCHRONIZE, FALSE, L"Local\\lv-clipboard-listener");
    if (!owner) {
        Wh_Log(L"sem o mutex do ouvinte (%lu)", GetLastError());
        return 0;
    }
    const HANDLE waits[2] = {g_stop, owner};
    const DWORD got = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
    if (got != WAIT_OBJECT_0 + 1 && got != WAIT_ABANDONED_0 + 1) {
        CloseHandle(owner);
        return 0;
    }
    Wh_Log(L"este Explorer (%lu) guarda a área de transferência", GetCurrentProcessId());
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));
    StartupCleanup();
    WNDCLASSW wc{};
    wc.lpfnWndProc = ListenerProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvClipboardListener";
    RegisterClassW(&wc);
    g_listener = CreateWindowExW(0, wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (g_listener && !AddClipboardFormatListener(g_listener)) Wh_Log(L"AddClipboardFormatListener falhou (%lu)", GetLastError());
    UpdateKeyHook();
    for (bool quit = false; !quit;) {
        if (MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0) break;
        MSG m;
        while (!quit && PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) quit = true;
            else if (m.message == WM_LV_SETTINGS && !m.hwnd) UpdateKeyHook();
            else {
                TranslateMessage(&m);
                DispatchMessageW(&m);
            }
        }
    }
    if (g_keyHook) UnhookWindowsHookEx(g_keyHook);
    g_keyHook = nullptr;
    if (g_listener) {
        RemoveClipboardFormatListener(g_listener);
        DestroyWindow(g_listener);
        g_listener = nullptr;
    }
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    if (g_wic) g_wic->Release();
    g_wic = nullptr;
    CoUninitialize();
    ReleaseMutex(owner);
    CloseHandle(owner);
    return 0;
}

void LoadSettings() {
    g_set.winV = Wh_GetIntSetting(L"winV") != 0;
    g_set.images = Wh_GetIntSetting(L"images") != 0;
    g_set.files = Wh_GetIntSetting(L"files") != 0;
    g_set.maxItems = std::clamp(Wh_GetIntSetting(L"maxItems"), 1, 500);
}

BOOL Wh_ModInit() {
    LoadSettings();
    g_dir = Expand(L"%LOCALAPPDATA%\\lv-clipboard\\");
    if (g_dir.empty()) return FALSE;
    CreateDirectoryW(g_dir.c_str(), nullptr);
    g_fmtPng = RegisterClipboardFormatW(L"PNG");
    g_fmtOwn = RegisterClipboardFormatW(L"LvClipboardOwn");
    g_fmtExclude = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    g_fmtHistory = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
    g_fmtIgnore = RegisterClipboardFormatW(L"Clipboard Viewer Ignore");
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, ListenerThread, nullptr, 0, &g_threadId);
    return g_thread != nullptr;
}

void Wh_ModUninit() {
    if (g_thread) {
        SetEvent(g_stop);
        WaitForSingleObject(g_thread, 5000);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
    if (g_stop) CloseHandle(g_stop);
    g_stop = nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    if (g_threadId) PostThreadMessageW(g_threadId, WM_LV_SETTINGS, 0, 0);
}
