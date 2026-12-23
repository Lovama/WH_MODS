// Leitor (lv): lê arquivos .md com temas escuros feitos para ambientes de pouca luz.
//
// Este arquivo é só a janela e o que a página não pode fazer sozinha: ler o arquivo, vigiar a pasta, listar os .md,
// as fontes do Windows, a barra de título da cor do tema e o vidro. O desenho e as funções ficam em ui/ (app.js).
// O motor é o WebView2 (o do Edge): ele mesmo rola e anima no vsync do monitor.
//
// Conversa com a página: textos. Dela para cá: "<comando>\n<argumentos separados por \n>"; daqui para ela: JSON com
// "t" dizendo o tipo. A ficha: docs/ai/lv-leitor.md. Compilar e instalar: tools/build-leitor.sh.
//
// Segurança (um .md pode vir de qualquer um): a página só roda os scripts da pasta ui (CSP), o texto passa pelo
// DOMPurify, imagens locais só com extensão de imagem e nunca de outro computador (\\servidor entregaria a senha
// do Windows), links abrem no navegador e um arquivo que não é .md só é mostrado na pasta, nunca executado.

#include <windows.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <dwrite_1.h>
#include <eventtoken.h>
#include <pathcch.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <wrl/client.h>

#include "sdk/WebView2.h"
#include "sdk/iids.h"

#include <algorithm>
#include <atomic>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;

namespace {

constexpr wchar_t kApp[] = L"lv-leitor";
constexpr wchar_t kUiHost[] = L"leitor.example";
constexpr wchar_t kDocHost[] = L"https://doc.example/";
constexpr wchar_t kRegKey[] = L"Software\\Lovama\\Leitor";
constexpr UINT WM_APP_CHANGED = WM_APP + 1;  // wParam: 1 = a lista de arquivos mudou, 0 = algum .md foi escrito
constexpr UINT WM_APP_LIST = WM_APP + 2;     // lParam: std::wstring* (JSON pronto)
constexpr UINT_PTR kChangeTimer = 1, kRetryTimer = 2;
constexpr UINT64 kMaxFile = 64ull << 20;

std::wstring g_dir;      // Onde está o .exe (e a pasta ui).
std::wstring g_data;     // %LOCALAPPDATA%\lv-leitor, ou a pasta de --perfil (testes).
std::wstring g_profile;  // Vazio no uso normal.
std::wstring g_config;   // O JSON das preferências, como a página mandou.
COLORREF g_back = RGB(0x1a, 0x15, 0x10);
bool g_glass = false;
ComPtr<ICoreWebView2Environment> g_env;
HWND g_host = nullptr;

struct Win;
std::vector<Win*> g_windows;

// ---------------------------------------------------------------- utilidades

void LogError(const wchar_t* name, int line, HRESULT hr) {
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-erros.log", path, MAX_PATH)) return;
    HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, 0,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t text[600];
    const int n = swprintf(text, 600, L"%04u-%02u-%02u %02u:%02u:%02u %s %.300s linha %d 0x%08X\r\n", t.wYear,
                           t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, kApp, name, line, unsigned(hr));
    char utf8[1800];
    const int bytes = n > 0 ? WideCharToMultiByte(CP_UTF8, 0, text, n, utf8, sizeof(utf8), nullptr, nullptr) : 0;
    DWORD written;
    if (bytes > 0) WriteFile(file, utf8, bytes, &written, nullptr);
    CloseHandle(file);
}

std::string Utf8(const std::wstring& s) {
    std::string out(WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), nullptr, 0, nullptr, nullptr), 0);
    WideCharToMultiByte(CP_UTF8, 0, s.data(), int(s.size()), out.data(), int(out.size()), nullptr, nullptr);
    return out;
}

std::wstring Wide(const char* p, size_t n, UINT cp, DWORD flags = 0) {
    if (!n) return {};
    const int len = MultiByteToWideChar(cp, flags, p, int(n), nullptr, 0);
    if (len <= 0) return {};
    std::wstring out(len, 0);
    MultiByteToWideChar(cp, flags, p, int(n), out.data(), len);
    return out;
}

std::wstring Json(const std::wstring& s) {
    std::wstring out = L"\"";
    out.reserve(s.size() + s.size() / 16 + 2);
    for (size_t i = 0; i < s.size(); i++) {
        const wchar_t c = s[i];
        if (c == L'"' || c == L'\\') (out += L'\\') += c;
        else if (c == L'\n') out += L"\\n";
        else if (c == L'\r') out += L"\\r";
        else if (c == L'\t') out += L"\\t";
        else if (c < 0x20 || c == 0x2028 || c == 0x2029 || (c >= 0xD800 && c <= 0xDFFF)) {
            // Um par de substitutos inteiro passa; uma metade solta vai escapada (o JSON continua válido).
            if (c >= 0xD800 && c <= 0xDBFF && i + 1 < s.size() && s[i + 1] >= 0xDC00 && s[i + 1] <= 0xDFFF) {
                out += c;
                out += s[++i];
            } else {
                wchar_t esc[8];
                swprintf(esc, 8, L"\\u%04x", unsigned(c));
                out += esc;
            }
        } else out += c;
    }
    return out += L'"';
}

std::vector<std::wstring> Lines(const std::wstring& s, size_t max) {
    std::vector<std::wstring> out;
    size_t at = 0;
    while (out.size() + 1 < max) {
        const size_t end = s.find(L'\n', at);
        if (end == std::wstring::npos) break;
        out.push_back(s.substr(at, end - at));
        at = end + 1;
    }
    out.push_back(s.substr(at));
    return out;
}

bool IsMarkdown(const std::wstring& path) {
    const wchar_t* ext = PathFindExtensionW(path.c_str());
    for (auto x : {L".md", L".markdown", L".mdown", L".mkd", L".mkdn", L".mdwn"})
        if (!_wcsicmp(ext, x)) return true;
    return false;
}

const wchar_t* ImageType(const std::wstring& path) {
    static const std::pair<const wchar_t*, const wchar_t*> types[] = {
        {L".png", L"image/png"},   {L".jpg", L"image/jpeg"},    {L".jpeg", L"image/jpeg"}, {L".gif", L"image/gif"},
        {L".webp", L"image/webp"}, {L".svg", L"image/svg+xml"}, {L".bmp", L"image/bmp"},   {L".ico", L"image/x-icon"},
        {L".avif", L"image/avif"}, {L".apng", L"image/apng"}};
    const wchar_t* ext = PathFindExtensionW(path.c_str());
    for (auto& [e, t] : types)
        if (!_wcsicmp(ext, e)) return t;
    return nullptr;
}

bool IsUnc(const std::wstring& p) {
    return p.size() > 1 && (p[0] == L'\\' || p[0] == L'/') && (p[1] == L'\\' || p[1] == L'/');
}

std::wstring FullPath(const std::wstring& path) {
    wchar_t* full = nullptr;
    std::wstring out = path;
    if (SUCCEEDED(PathAllocCanonicalize(path.c_str(), PATHCCH_ALLOW_LONG_PATHS, &full))) {
        out = full;
        LocalFree(full);
    }
    const DWORD n = GetFullPathNameW(out.c_str(), 0, nullptr, nullptr);
    if (n) {
        std::wstring abs(n, 0);
        abs.resize(GetFullPathNameW(out.c_str(), n, abs.data(), nullptr));
        out = abs;
    }
    const DWORD m = GetLongPathNameW(out.c_str(), nullptr, 0);
    if (m) {
        std::wstring lng(m, 0);
        lng.resize(GetLongPathNameW(out.c_str(), lng.data(), m));
        out = lng;
    }
    return out;
}

std::wstring ParentOf(const std::wstring& path) {
    const size_t at = path.find_last_of(L'\\');
    if (at == std::wstring::npos) return path;
    return path.substr(0, at == 2 && path[1] == L':' ? 3 : at);
}

bool Inside(const std::wstring& path, const std::wstring& root) {
    if (root.empty() || path.size() <= root.size() || _wcsnicmp(path.c_str(), root.c_str(), root.size())) return false;
    return root.back() == L'\\' || path[root.size()] == L'\\';
}

bool ReadBytes(const std::wstring& path, std::string& out) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(f, &size) && UINT64(size.QuadPart) <= kMaxFile;
    if (ok) {
        out.resize(size_t(size.QuadPart));
        DWORD got = 0;
        ok = out.empty() || ReadFile(f, out.data(), DWORD(out.size()), &got, nullptr);
        if (ok) out.resize(got);
    } else if (size.QuadPart) SetLastError(ERROR_FILE_TOO_LARGE);
    const DWORD error = GetLastError();
    CloseHandle(f);
    SetLastError(error);
    return ok;
}

bool ReadText(const std::wstring& path, std::wstring& text) {
    std::string b;
    if (!ReadBytes(path, b)) return false;
    const auto u = [&](size_t i) { return static_cast<unsigned char>(b[i]); };
    if (b.size() >= 3 && u(0) == 0xEF && u(1) == 0xBB && u(2) == 0xBF) text = Wide(b.data() + 3, b.size() - 3, CP_UTF8);
    else if (b.size() >= 2 && ((u(0) == 0xFF && u(1) == 0xFE) || (u(0) == 0xFE && u(1) == 0xFF))) {
        const bool big = u(0) == 0xFE;
        text.clear();
        for (size_t i = 2; i + 1 < b.size(); i += 2)
            text += wchar_t(big ? u(i) << 8 | u(i + 1) : u(i + 1) << 8 | u(i));
    } else {
        text = Wide(b.data(), b.size(), CP_UTF8, MB_ERR_INVALID_CHARS);
        if (text.empty() && !b.empty()) text = Wide(b.data(), b.size(), CP_ACP);  // Arquivo antigo, em ANSI.
    }
    return true;
}

// Grava num arquivo ao lado e troca: uma queda no meio não perde as preferências.
bool WriteText(const std::wstring& path, const std::wstring& text) {
    const std::wstring temp = path + L".novo";
    const std::string b = Utf8(text);
    HANDLE f = CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    DWORD put = 0;
    const bool ok = WriteFile(f, b.data(), DWORD(b.size()), &put, nullptr) && put == b.size() && FlushFileBuffers(f);
    CloseHandle(f);
    return ok && MoveFileExW(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

DWORD RegDword(const wchar_t* name, DWORD fallback) {
    DWORD value = 0, size = sizeof(value);
    return g_profile.empty() && RegGetValueW(HKEY_CURRENT_USER, kRegKey, name, RRF_RT_REG_DWORD, nullptr, &value,
                                             &size) == ERROR_SUCCESS
               ? value
               : fallback;
}

void RegPut(const wchar_t* name, DWORD type, const void* data, DWORD size) {
    if (g_profile.empty()) RegSetKeyValueW(HKEY_CURRENT_USER, kRegKey, name, type, data, size);
}

// ---------------------------------------------------------------- COM: um tratador feito de uma função

template <class I, class Sig = decltype(&I::Invoke)>
struct Handler;
template <class I, class... A>
struct Handler<I, HRESULT (STDMETHODCALLTYPE I::*)(A...)> final : I {
    std::function<HRESULT(A...)> fn;
    std::atomic<ULONG> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (iid == IID_IUnknown || iid == __uuidof(I)) {
            *out = static_cast<I*>(this);
            this->AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = --refs;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE Invoke(A... a) override {
        try {
            return fn(a...);
        } catch (...) {
            LogError(L"tratador", __LINE__, E_UNEXPECTED);
            return E_UNEXPECTED;
        }
    }
};
template <class I, class Fn>
ComPtr<I> On(Fn fn) {
    ComPtr<I> p;
    auto* h = new Handler<I>;
    h->fn = std::move(fn);
    p.Attach(h);
    return p;
}

// Só nos testes (--perfil com --depurar): a porta por onde o tools/test/leitor.mjs conversa com a página. A variável de
// ambiente do WebView2 não vale num processo elevado, que é como os testes rodam.
struct TestOptions final : ICoreWebView2EnvironmentOptions {
    std::wstring args;
    std::atomic<ULONG> refs{1};
    static HRESULT Give(const wchar_t* s, LPWSTR* out) { return SHStrDupW(s, out); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        const bool ok = iid == IID_IUnknown || iid == __uuidof(ICoreWebView2EnvironmentOptions);
        *out = ok ? this : nullptr;
        if (ok) AddRef();
        return ok ? S_OK : E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = --refs;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE get_AdditionalBrowserArguments(LPWSTR* v) override { return Give(args.c_str(), v); }
    HRESULT STDMETHODCALLTYPE put_AdditionalBrowserArguments(LPCWSTR) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE get_Language(LPWSTR* v) override { return Give(L"", v); }
    HRESULT STDMETHODCALLTYPE put_Language(LPCWSTR) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE get_TargetCompatibleBrowserVersion(LPWSTR* v) override { return Give(L"159.0.4402.50", v); }
    HRESULT STDMETHODCALLTYPE put_TargetCompatibleBrowserVersion(LPCWSTR) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE get_AllowSingleSignOnUsingOSPrimaryAccount(BOOL* v) override { return *v = FALSE, S_OK; }
    HRESULT STDMETHODCALLTYPE put_AllowSingleSignOnUsingOSPrimaryAccount(BOOL) override { return E_NOTIMPL; }
};

std::wstring Take(LPWSTR s) {
    std::wstring out = s ? s : L"";
    CoTaskMemFree(s);
    return out;
}

// ---------------------------------------------------------------- a pasta: lista e vigia

struct Listing {
    std::vector<std::wstring> files;
    int folders = 0;
    bool cut = false;
};

// `stop`: a janela espera esta linha terminar para fechar ou mudar de pasta; numa pasta enorme ou de rede, ela não pode ir até o fim.
void ListFolder(const std::wstring& root, const std::wstring& rel, int depth, Listing& out, HANDLE stop) {
    if (WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) return;
    if (++out.folders > 3000 || out.files.size() >= 2000) {
        out.cut = true;
        return;
    }
    std::vector<std::wstring> folders;
    WIN32_FIND_DATAW d;
    std::wstring base = root;
    if (base.back() != L'\\') base += L'\\';
    HANDLE h = FindFirstFileExW((base + rel + L"*").c_str(), FindExInfoBasic, &d, FindExSearchNameMatch, nullptr,
                                FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        const std::wstring name = d.cFileName;
        if (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            // Fora: escondidas, atalhos de pasta (podem dar voltas) e as de programas.
            if (name[0] == L'.' || name == L"node_modules" || name == L"__pycache__" || name == L"$RECYCLE.BIN" ||
                (d.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_REPARSE_POINT)))
                continue;
            folders.push_back(rel + name + L"\\");
        } else if (IsMarkdown(name) && !(d.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN)) out.files.push_back(rel + name);
    } while (FindNextFileW(h, &d));
    FindClose(h);
    if (depth >= 6) return;
    for (auto& f : folders) ListFolder(root, f, depth + 1, out, stop);
}

// Uma linha por janela: dorme até o Windows avisar que algo mudou na pasta (nada de perguntar de tempo em tempo).
struct Watcher {
    HANDLE stop = CreateEventW(nullptr, TRUE, FALSE, nullptr), list = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    HANDLE thread = nullptr;
    HWND window;
    std::wstring root;

    Watcher(HWND w, std::wstring r) : window(w), root(std::move(r)) {
        thread = CreateThread(
            nullptr, 0,
            [](LPVOID p) -> DWORD {
                try {
                    static_cast<Watcher*>(p)->Run();
                } catch (...) {
                    LogError(L"vigia", __LINE__, E_UNEXPECTED);
                }
                return 0;
            },
            this, 0, nullptr);
    }
    ~Watcher() {
        SetEvent(stop);
        if (thread) {
            WaitForSingleObject(thread, INFINITE);
            CloseHandle(thread);
        }
        CloseHandle(stop);
        CloseHandle(list);
    }
    void SendList() {
        Listing l;
        ListFolder(root, L"", 0, l, stop);
        if (WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) return;
        std::wstring json = L"{\"t\":\"list\",\"root\":" + Json(root) + L",\"cut\":" + (l.cut ? L"true" : L"false") +
                            L",\"files\":[";
        for (size_t i = 0; i < l.files.size(); i++) (json += i ? L"," : L"") += Json(l.files[i]);
        auto* text = new std::wstring(json + L"]}");
        if (!PostMessageW(window, WM_APP_LIST, 0, reinterpret_cast<LPARAM>(text))) delete text;
    }
    void Run() {
        HANDLE dir = CreateFileW(root.c_str(), FILE_LIST_DIRECTORY,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                                 FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr);
        OVERLAPPED ov{};
        ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        alignas(DWORD) static thread_local BYTE buffer[32768];
        const auto ask = [&] {
            ResetEvent(ov.hEvent);
            return dir != INVALID_HANDLE_VALUE &&
                   ReadDirectoryChangesW(dir, buffer, sizeof(buffer), TRUE,
                                         FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
                                             FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE,
                                         nullptr, &ov, nullptr);
        };
        bool watching = ask();
        while (true) {
            HANDLE wait[] = {stop, list, ov.hEvent};
            const DWORD r = WaitForMultipleObjects(watching ? 3 : 2, wait, FALSE, INFINITE);
            if (r == WAIT_OBJECT_0 + 1) SendList();
            else if (r == WAIT_OBJECT_0 + 2) {
                DWORD bytes = 0;
                if (!GetOverlappedResult(dir, &ov, &bytes, FALSE)) {
                    watching = false;  // A pasta sumiu (um pendrive tirado): o texto aberto continua na tela.
                    continue;
                }
                bool names = !bytes, wrote = !bytes;  // 0 bytes: mudou demais para caber; conferir tudo.
                for (size_t at = 0; bytes;) {
                    const auto* n = reinterpret_cast<const FILE_NOTIFY_INFORMATION*>(buffer + at);
                    const std::wstring name(n->FileName, n->FileNameLength / sizeof(wchar_t));
                    const bool md = IsMarkdown(name);
                    if (n->Action == FILE_ACTION_MODIFIED) wrote |= md;
                    else if (md || !*PathFindExtensionW(name.c_str())) names = wrote = true;
                    if (!n->NextEntryOffset) break;
                    at += n->NextEntryOffset;
                }
                watching = ask();
                if (names || wrote) PostMessageW(window, WM_APP_CHANGED, names, 0);
            } else break;
        }
        if (dir != INVALID_HANDLE_VALUE) {
            DWORD bytes;
            if (watching && CancelIoEx(dir, &ov)) GetOverlappedResult(dir, &ov, &bytes, TRUE);
            CloseHandle(dir);
        }
        CloseHandle(ov.hEvent);
    }
};

// ---------------------------------------------------------------- a janela

struct Win {
    HWND hwnd = nullptr;
    ComPtr<ICoreWebView2Controller> controller;
    ComPtr<ICoreWebView2> web;
    std::wstring file, root;
    FILETIME stamp{};
    UINT64 size = 0;
    std::unique_ptr<Watcher> watcher;
    bool ready = false, namesChanged = false;
    int retries = 0;
};

void Send(Win* w, const std::wstring& json) {
    if (w->web && w->ready) w->web->PostWebMessageAsJson(json.c_str());
}

void Toast(Win* w, const std::wstring& text) { Send(w, L"{\"t\":\"toast\",\"text\":" + Json(text) + L"}"); }

void ApplyLook(Win* w) {
    const BOOL dark = TRUE;
    DwmSetWindowAttribute(w->hwnd, 20 /*USE_IMMERSIVE_DARK_MODE*/, &dark, sizeof(dark));
    // O vidro é o acrílico do próprio DWM: sempre ao vivo, no ritmo do monitor, sem capturar a tela. O vidro dos
    // cartões (WGC) some das capturas (WDA_EXCLUDEFROMCAPTURE), e uma janela de leitura tem de aparecer nelas.
    const int backdrop = g_glass ? 3 : 1;
    const MARGINS margins = g_glass ? MARGINS{-1, -1, -1, -1} : MARGINS{0, 0, 0, 0};
    DwmExtendFrameIntoClientArea(w->hwnd, &margins);
    DwmSetWindowAttribute(w->hwnd, 38 /*SYSTEMBACKDROP_TYPE*/, &backdrop, sizeof(backdrop));
    // Também no vidro: a barra de título não tem o véu da página, e com algo branco atrás ela ficaria clara.
    const COLORREF caption = g_back;
    DwmSetWindowAttribute(w->hwnd, 35 /*CAPTION_COLOR*/, &caption, sizeof(caption));
    ComPtr<ICoreWebView2Controller2> c2;
    if (w->controller && SUCCEEDED(w->controller.As(&c2))) {
        // A cor de antes de a página desenhar: a do tema, nunca o branco padrão.
        const COREWEBVIEW2_COLOR c{BYTE(g_glass ? 0 : 255), GetRValue(g_back), GetGValue(g_back), GetBValue(g_back)};
        c2->put_DefaultBackgroundColor(c);
    }
    InvalidateRect(w->hwnd, nullptr, TRUE);
}

bool FileStamp(const std::wstring& path, FILETIME& time, UINT64& size) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &a) ||
        (a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        return false;
    time = a.ftLastWriteTime;
    size = UINT64(a.nFileSizeHigh) << 32 | a.nFileSizeLow;
    return true;
}

void SetRoot(Win* w, const std::wstring& root) {
    if (!_wcsicmp(root.c_str(), w->root.c_str()) && w->watcher) return;
    w->root = root;
    w->watcher.reset();
    w->watcher = std::make_unique<Watcher>(w->hwnd, root);
}

bool SendFile(Win* w, bool reload) {
    FILETIME time{};
    UINT64 size = 0;
    std::wstring text;
    // A data de antes da leitura: se ele for escrito no meio, o próximo aviso lê de novo.
    if (!FileStamp(w->file, time, size) || !ReadText(w->file, text)) return false;
    w->stamp = time;
    w->size = size;
    ULARGE_INTEGER t{{time.dwLowDateTime, time.dwHighDateTime}};
    Send(w, L"{\"t\":\"file\",\"reload\":" + std::wstring(reload ? L"true" : L"false") + L",\"path\":" + Json(w->file) +
                L",\"time\":" + std::to_wstring((t.QuadPart - 116444736000000000ull) / 10000) + L",\"text\":" +
                Json(text) + L"}");
    return true;
}

void SetTitle(Win* w) {
    SetWindowTextW(w->hwnd, w->file.empty() ? L"Leitor" : PathFindFileNameW(w->file.c_str()));
}

bool OpenFile(Win* w, const std::wstring& path) {
    const std::wstring full = FullPath(path), before = w->file;
    w->file = full;
    if (!SendFile(w, false)) {
        const DWORD error = GetLastError();
        w->file = before;
        Send(w, L"{\"t\":\"failed\"}");  // O Voltar da página não guarda uma abertura que não aconteceu.
        Toast(w, (error == ERROR_FILE_TOO_LARGE ? L"Grande demais para abrir (mais de 64 MB): "
                                                : L"Não consegui abrir: ") + full);
        return false;
    }
    SetTitle(w);
    if (!Inside(full, w->root)) SetRoot(w, ParentOf(full));
    return true;
}

Win* NewWindow(const std::wstring& path);

// Um arquivo vindo do Explorer: se já está aberto, a janela dele vem para a frente; uma janela ainda vazia serve.
void OpenFromOutside(const std::wstring& path) {
    const std::wstring full = path.empty() ? L"" : FullPath(path);
    Win* use = nullptr;
    for (Win* w : g_windows)
        if (!_wcsicmp(w->file.c_str(), full.c_str())) use = w;
    if (!use && !full.empty()) {
        for (Win* w : g_windows) {
            if (w->file.empty() && w->ready && OpenFile(w, full)) {
                use = w;
                break;
            }
        }
    }
    if (!use) {
        NewWindow(full);
        return;
    }
    if (IsIconic(use->hwnd)) ShowWindow(use->hwnd, SW_RESTORE);
    SetForegroundWindow(use->hwnd);
}

void OpenDialog(Win* w) {
    ComPtr<IFileOpenDialog> dialog;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog)))) return;
    const COMDLG_FILTERSPEC types[] = {{L"Markdown", L"*.md;*.markdown;*.mdown;*.mkd;*.mkdn;*.mdwn"},
                                       {L"Todos os arquivos", L"*.*"}};
    dialog->SetFileTypes(2, types);
    ComPtr<IShellItem> folder, item;
    if (!w->root.empty() && SUCCEEDED(SHCreateItemFromParsingName(w->root.c_str(), nullptr, IID_PPV_ARGS(&folder))))
        dialog->SetDefaultFolder(folder.Get());
    if (FAILED(dialog->Show(w->hwnd)) || FAILED(dialog->GetResult(&item))) return;
    LPWSTR path = nullptr;
    if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) OpenFile(w, Take(path));
}

void Reveal(Win* w, const std::wstring& path) {
    PIDLIST_ABSOLUTE id = ILCreateFromPathW(path.c_str());
    if (!id) {
        Toast(w, L"Não achei: " + path);
        return;
    }
    SHOpenFolderAndSelectItems(id, 0, nullptr, 0);
    ILFree(id);
}

void OpenWeb(const std::wstring& url) {
    if (!_wcsnicmp(url.c_str(), L"https://", 8) || !_wcsnicmp(url.c_str(), L"http://", 7) ||
        !_wcsnicmp(url.c_str(), L"mailto:", 7))
        ShellExecuteW(nullptr, L"open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

std::wstring FontsJson() {
    std::map<std::wstring, bool> fonts;  // nome -> de largura fixa
    ComPtr<IDWriteFactory> factory;
    ComPtr<IDWriteFontCollection> all;
    if (SUCCEEDED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                      reinterpret_cast<IUnknown**>(factory.GetAddressOf()))) &&
        SUCCEEDED(factory->GetSystemFontCollection(&all, FALSE))) {
        for (UINT32 i = 0; i < all->GetFontFamilyCount(); i++) {
            ComPtr<IDWriteFontFamily> family;
            ComPtr<IDWriteLocalizedStrings> names;
            ComPtr<IDWriteFont> font;
            if (FAILED(all->GetFontFamily(i, &family)) || FAILED(family->GetFamilyNames(&names)) ||
                FAILED(family->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                                    DWRITE_FONT_STYLE_NORMAL, &font)) ||
                font->IsSymbolFont())
                continue;
            UINT32 at = 0;
            BOOL has = FALSE;
            names->FindLocaleName(L"en-us", &at, &has);
            wchar_t name[200];
            if (FAILED(names->GetString(has ? at : 0, name, 200))) continue;
            ComPtr<IDWriteFont1> font1;
            fonts[name] = SUCCEEDED(font.As(&font1)) && font1->IsMonospacedFont();
        }
    }
    std::wstring json = L"{\"t\":\"fonts\",\"fonts\":[";
    bool first = true;
    for (auto& [name, mono] : fonts) {
        json += (first ? L"[" : L",[") + Json(name) + (mono ? L",1]" : L",0]");
        first = false;
    }
    return json + L"]}";
}

void OnPageMessage(Win* w, const std::wstring& message) {
    const auto parts = Lines(message, 2);
    const std::wstring &cmd = parts[0], arg = parts.size() > 1 ? parts[1] : L"";
    if (cmd == L"ready") {
        w->ready = true;
        Send(w, L"{\"t\":\"config\",\"data\":" + Json(g_config) + L"}");
        if (w->file.empty()) Send(w, L"{\"t\":\"empty\"}");
        else if (!SendFile(w, false)) {
            const std::wstring lost = w->file;
            w->file.clear();
            SetTitle(w);
            Send(w, L"{\"t\":\"empty\"}");
            Toast(w, L"Não consegui abrir: " + lost);
        }
        if (w->watcher) SetEvent(w->watcher->list);
    } else if (cmd == L"config") {
        g_config = arg;
        if (!WriteText(g_data + L"\\config.json", arg)) LogError(L"config", __LINE__, HRESULT_FROM_WIN32(GetLastError()));
        for (Win* other : g_windows)
            if (other != w) Send(other, L"{\"t\":\"config\",\"data\":" + Json(arg) + L"}");
    } else if (cmd == L"look") {  // "rrggbb 0|1"
        const DWORD rgb = wcstoul(arg.c_str(), nullptr, 16);
        const COLORREF back = RGB(rgb >> 16 & 255, rgb >> 8 & 255, rgb & 255);
        const bool glass = arg.size() > 7 && arg[7] == L'1';
        if (back == g_back && glass == g_glass) return;
        g_back = back;
        g_glass = glass;
        const DWORD on = glass;
        RegPut(L"Back", REG_DWORD, &rgb, sizeof(rgb));
        RegPut(L"Glass", REG_DWORD, &on, sizeof(on));
        for (Win* other : g_windows) ApplyLook(other);
    } else if (cmd == L"open") OpenFile(w, arg);
    else if (cmd == L"new") OpenFromOutside(arg);
    else if (cmd == L"dialog") OpenDialog(w);
    else if (cmd == L"web") OpenWeb(arg);
    else if (cmd == L"reveal") Reveal(w, FullPath(arg));
    else if (cmd == L"up") {
        const std::wstring up = ParentOf(w->root);
        if (up.size() < w->root.size()) SetRoot(w, up);
    } else if (cmd == L"fonts") Send(w, FontsJson());
    else if (cmd == L"close") PostMessageW(w->hwnd, WM_CLOSE, 0, 0);
    else if (cmd == L"erro") LogError((L"página: " + arg).c_str(), 0, E_FAIL);
}

// As imagens do documento: https://doc.example/<caminho inteiro, codificado>.
HRESULT ServeImage(Win* w, ICoreWebView2WebResourceRequestedEventArgs* args) {
    ComPtr<ICoreWebView2WebResourceRequest> request;
    args->get_Request(&request);
    LPWSTR raw = nullptr;
    request->get_Uri(&raw);
    std::wstring uri = Take(raw);
    if (uri.rfind(kDocHost, 0) != 0) return S_OK;
    uri = uri.substr(wcslen(kDocHost));
    uri = uri.substr(0, uri.find_first_of(L"?#"));
    // UrlUnescape com UTF-8 (os acentos chegam como %C3%A7).
    std::wstring path(uri.size() + 1, 0);
    DWORD n = DWORD(path.size());
    ComPtr<IStream> stream;
    const wchar_t* type = nullptr;
    if (SUCCEEDED(UrlUnescapeW(uri.data(), path.data(), &n, URL_UNESCAPE_AS_UTF8))) {
        path.resize(wcslen(path.c_str()));
        std::replace(path.begin(), path.end(), L'/', L'\\');
        type = ImageType(path);
        // Uma imagem em outro computador só se o próprio .md veio de lá.
        const bool away = IsUnc(path) && !Inside(path, w->root);
        std::string bytes;
        if (type && !away && path.size() > 3 && (path[1] == L':' || IsUnc(path)) && ReadBytes(path, bytes))
            stream.Attach(SHCreateMemStream(reinterpret_cast<const BYTE*>(bytes.data()), UINT(bytes.size())));
    }
    ComPtr<ICoreWebView2WebResourceResponse> response;
    const std::wstring headers = stream ? L"Content-Type: " + std::wstring(type) + L"\r\nCache-Control: no-cache" : L"";
    g_env->CreateWebResourceResponse(stream.Get(), stream ? 200 : 404, stream ? L"OK" : L"Not Found", headers.c_str(),
                                     &response);
    return args->put_Response(response.Get());
}

// Um .md solto em cima da janela chega como uma navegação para file:///.
bool TakeDrop(Win* w, const std::wstring& uri) {
    if (_wcsnicmp(uri.c_str(), L"file:", 5)) return false;
    wchar_t path[4096];
    DWORD n = 4096;
    if (FAILED(PathCreateFromUrlW(uri.c_str(), path, &n, 0)) || IsUnc(path)) return true;
    OpenFile(w, path);
    return true;
}

void CreateView(Win* w);

void SetupView(Win* w) {
    EventRegistrationToken token;
    ComPtr<ICoreWebView2Settings> settings;
    w->web->get_Settings(&settings);
    settings->put_AreDevToolsEnabled(g_profile.empty() ? FALSE : TRUE);
    settings->put_IsStatusBarEnabled(FALSE);
    settings->put_IsZoomControlEnabled(FALSE);
    settings->put_AreHostObjectsAllowed(FALSE);
    if (ComPtr<ICoreWebView2Settings3> s3; SUCCEEDED(settings.As(&s3))) s3->put_AreBrowserAcceleratorKeysEnabled(FALSE);
    if (ComPtr<ICoreWebView2Settings4> s4; SUCCEEDED(settings.As(&s4))) {
        s4->put_IsGeneralAutofillEnabled(FALSE);
        s4->put_IsPasswordAutosaveEnabled(FALSE);
    }
    if (ComPtr<ICoreWebView2Settings5> s5; SUCCEEDED(settings.As(&s5))) s5->put_IsPinchZoomEnabled(FALSE);
    if (ComPtr<ICoreWebView2Settings6> s6; SUCCEEDED(settings.As(&s6))) s6->put_IsSwipeNavigationEnabled(FALSE);
    if (ComPtr<ICoreWebView2_13> w13; SUCCEEDED(w->web.As(&w13))) {
        ComPtr<ICoreWebView2Profile> profile;
        if (SUCCEEDED(w13->get_Profile(&profile)))
            profile->put_PreferredColorScheme(COREWEBVIEW2_PREFERRED_COLOR_SCHEME_DARK);
    }
    if (ComPtr<ICoreWebView2_3> w3; SUCCEEDED(w->web.As(&w3)))
        w3->SetVirtualHostNameToFolderMapping(kUiHost, (g_dir + L"\\ui").c_str(),
                                              COREWEBVIEW2_HOST_RESOURCE_ACCESS_KIND_DENY_CORS);

    w->web->add_WebMessageReceived(
        On<ICoreWebView2WebMessageReceivedEventHandler>(
            [w](ICoreWebView2*, ICoreWebView2WebMessageReceivedEventArgs* args) -> HRESULT {
                LPWSTR source = nullptr, text = nullptr;
                args->get_Source(&source);
                if (Take(source).rfind(L"https://leitor.example/", 0) != 0) return S_OK;
                if (SUCCEEDED(args->TryGetWebMessageAsString(&text))) OnPageMessage(w, Take(text));
                return S_OK;
            })
            .Get(),
        &token);
    w->web->AddWebResourceRequestedFilter((std::wstring(kDocHost) + L"*").c_str(),
                                          COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL);
    w->web->add_WebResourceRequested(
        On<ICoreWebView2WebResourceRequestedEventHandler>(
            [w](ICoreWebView2*, ICoreWebView2WebResourceRequestedEventArgs* args) { return ServeImage(w, args); })
            .Get(),
        &token);
    w->web->add_NavigationStarting(
        On<ICoreWebView2NavigationStartingEventHandler>(
            [w](ICoreWebView2*, ICoreWebView2NavigationStartingEventArgs* args) -> HRESULT {
                LPWSTR uri = nullptr;
                args->get_Uri(&uri);
                const std::wstring u = Take(uri);
                if (u.rfind(L"https://leitor.example/", 0) == 0) {
                    w->ready = false;
                    return S_OK;
                }
                args->put_Cancel(TRUE);
                TakeDrop(w, u);
                return S_OK;
            })
            .Get(),
        &token);
    w->web->add_NewWindowRequested(
        On<ICoreWebView2NewWindowRequestedEventHandler>(
            [w](ICoreWebView2*, ICoreWebView2NewWindowRequestedEventArgs* args) -> HRESULT {
                LPWSTR uri = nullptr;
                args->get_Uri(&uri);
                args->put_Handled(TRUE);
                TakeDrop(w, Take(uri));
                return S_OK;
            })
            .Get(),
        &token);
    w->web->add_ProcessFailed(
        On<ICoreWebView2ProcessFailedEventHandler>(
            [w](ICoreWebView2*, ICoreWebView2ProcessFailedEventArgs* args) -> HRESULT {
                COREWEBVIEW2_PROCESS_FAILED_KIND kind;
                args->get_ProcessFailedKind(&kind);
                LogError(L"o motor caiu, tipo", int(kind), E_FAIL);
                if (kind == COREWEBVIEW2_PROCESS_FAILED_KIND_RENDER_PROCESS_EXITED) w->web->Reload();
                else if (kind == COREWEBVIEW2_PROCESS_FAILED_KIND_BROWSER_PROCESS_EXITED) {
                    PostMessageW(w->hwnd, WM_APP + 3, 0, 0);  // Refazer fora deste aviso.
                }
                return S_OK;
            })
            .Get(),
        &token);
    // O menu do botão direito é o do Edge (já no escuro), só com o que serve para ler.
    if (ComPtr<ICoreWebView2_11> w11; SUCCEEDED(w->web.As(&w11))) {
        w11->add_ContextMenuRequested(
            On<ICoreWebView2ContextMenuRequestedEventHandler>(
                [](ICoreWebView2*, ICoreWebView2ContextMenuRequestedEventArgs* args) -> HRESULT {
                    ComPtr<ICoreWebView2ContextMenuItemCollection> items;
                    if (FAILED(args->get_MenuItems(&items))) return S_OK;
                    UINT32 count = 0;
                    items->get_Count(&count);
                    for (UINT32 i = count; i-- > 0;) {
                        ComPtr<ICoreWebView2ContextMenuItem> item;
                        LPWSTR name = nullptr;
                        if (FAILED(items->GetValueAtIndex(i, &item)) || FAILED(item->get_Name(&name))) continue;
                        const std::wstring s = Take(name);
                        bool keep = false;
                        for (auto k : {L"copy", L"cut", L"paste", L"selectAll", L"copyLinkLocation", L"copyImage"})
                            keep |= s == k;
                        if (!keep) items->RemoveValueAtIndex(i);
                    }
                    items->get_Count(&count);
                    if (!count) args->put_Handled(TRUE);
                    return S_OK;
                })
                .Get(),
            &token);
    }
}

void FitView(Win* w) {
    if (!w->controller) return;
    RECT r;
    GetClientRect(w->hwnd, &r);
    w->controller->put_Bounds(r);
}

void CreateView(Win* w) {
    const HWND hwnd = w->hwnd;
    g_env->CreateCoreWebView2Controller(
        hwnd, On<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
                  [hwnd](HRESULT hr, ICoreWebView2Controller* controller) -> HRESULT {
                      Win* w = reinterpret_cast<Win*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
                      if (!IsWindow(hwnd) || !w) {  // Fechada antes de o motor chegar.
                          if (controller) controller->Close();
                          return S_OK;
                      }
                      if (FAILED(hr) || !controller) {
                          LogError(L"CreateCoreWebView2Controller", __LINE__, hr);
                          MessageBoxW(hwnd, L"O motor do Edge (WebView2) não abriu. Tente de novo.", L"Leitor", MB_ICONERROR);
                          DestroyWindow(hwnd);
                          return S_OK;
                      }
                      w->controller = controller;
                      controller->get_CoreWebView2(&w->web);
                      ApplyLook(w);
                      SetupView(w);
                      FitView(w);
                      controller->put_IsVisible(!IsIconic(hwnd));
                      w->web->Navigate(L"https://leitor.example/index.html");
                      if (GetForegroundWindow() == hwnd)
                          controller->MoveFocus(COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
                      return S_OK;
                  })
                  .Get());
}

void SavePlace(HWND hwnd) {
    WINDOWPLACEMENT p{sizeof(p)};
    if (GetWindowPlacement(hwnd, &p)) RegPut(L"Place", REG_BINARY, &p, sizeof(p));
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    // O Translucent Windows põe o vidro dele assim que o CreateWindowEx volta: a marca tem de vir antes (CONEXOES).
    // Sem ela a janela abre cinza-clara com algo branco atrás, até o motor desenhar.
    if (msg == WM_NCCREATE) SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
    Win* w = reinterpret_cast<Win*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!w) return DefWindowProcW(hwnd, msg, wp, lp);
    switch (msg) {
        case WM_SIZE:
            if (w->controller) w->controller->put_IsVisible(wp != SIZE_MINIMIZED);
            if (wp != SIZE_MINIMIZED) FitView(w);
            return 0;
        case WM_MOVE:
            if (w->controller) w->controller->NotifyParentWindowPositionChanged();
            return 0;
        case WM_SETFOCUS:
            if (w->controller) w->controller->MoveFocus(COREWEBVIEW2_MOVE_FOCUS_REASON_PROGRAMMATIC);
            return 0;
        case WM_NCACTIVATE:
            // O acrílico vira uma cor chapada na janela sem foco; ler ao lado de outra janela é o uso normal.
            if (g_glass) return DefWindowProcW(hwnd, msg, TRUE, lp);
            break;
        case WM_ERASEBKGND: {
            RECT r;
            GetClientRect(hwnd, &r);
            HBRUSH brush = CreateSolidBrush(g_glass ? RGB(0, 0, 0) : g_back);
            FillRect(reinterpret_cast<HDC>(wp), &r, brush);
            DeleteObject(brush);
            return 1;
        }
        case WM_GETMINMAXINFO: {
            const int dpi = GetDpiForWindow(hwnd);
            reinterpret_cast<MINMAXINFO*>(lp)->ptMinTrackSize = {MulDiv(420, dpi, 96), MulDiv(300, dpi, 96)};
            return 0;
        }
        case WM_DPICHANGED: {
            const RECT* r = reinterpret_cast<const RECT*>(lp);
            SetWindowPos(hwnd, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        case WM_APP_CHANGED:
            // Quem escreve um arquivo avisa várias vezes seguidas: junta tudo e lê uma vez só.
            w->namesChanged |= wp != 0;
            w->retries = 0;
            SetTimer(hwnd, kChangeTimer, 80, nullptr);
            return 0;
        case WM_TIMER: {
            KillTimer(hwnd, wp);
            if (wp == kChangeTimer && std::exchange(w->namesChanged, false) && w->watcher) SetEvent(w->watcher->list);
            FILETIME time;
            UINT64 size;
            if (w->file.empty() || !w->ready) return 0;
            const bool there = FileStamp(w->file, time, size);
            if (there && !CompareFileTime(&time, &w->stamp) && size == w->size) return 0;
            // Aberto por quem está gravando, ou trocado por outro com o mesmo nome: tenta mais um pouco.
            if ((!there || !SendFile(w, true)) && ++w->retries <= 5) SetTimer(hwnd, kRetryTimer, 200, nullptr);
            else if (!there) Toast(w, L"Este arquivo foi movido ou apagado. O texto continua aqui.");
            return 0;
        }
        case WM_APP_LIST: {
            std::unique_ptr<std::wstring> json(reinterpret_cast<std::wstring*>(lp));
            Send(w, *json);
            return 0;
        }
        case WM_APP + 3:
            w->web.Reset();
            w->controller.Reset();
            w->ready = false;
            CreateView(w);
            return 0;
        case WM_CLOSE:
            SavePlace(hwnd);
            break;
        case WM_ENDSESSION:
            if (wp) SavePlace(hwnd);
            return 0;
        case WM_DESTROY: {
            RemovePropW(hwnd, L"LvOwnGlass");
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            w->watcher.reset();
            MSG m;
            while (PeekMessageW(&m, hwnd, WM_APP_LIST, WM_APP_LIST, PM_REMOVE)) delete reinterpret_cast<std::wstring*>(m.lParam);
            if (w->controller) w->controller->Close();
            std::erase(g_windows, w);
            delete w;
            if (g_windows.empty()) PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

Win* NewWindow(const std::wstring& path) {
    Win* w = new Win;
    if (!path.empty()) {
        w->file = FullPath(path);
    }
    HWND hwnd = CreateWindowExW(0, L"LvLeitor", L"Leitor", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                                MulDiv(1180, GetDpiForSystem(), 96), MulDiv(860, GetDpiForSystem(), 96), nullptr, nullptr,
                                GetModuleHandleW(nullptr), nullptr);
    if (!hwnd) {
        delete w;
        return nullptr;
    }
    w->hwnd = hwnd;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(w));
    g_windows.push_back(w);
    SetTitle(w);
    ApplyLook(w);
    WINDOWPLACEMENT p{};
    DWORD size = sizeof(p);
    int show = SW_SHOWNORMAL;
    // A primeira volta para o lugar da última; as outras o Windows põe em cascata.
    if (g_windows.size() == 1 && g_profile.empty() &&
        RegGetValueW(HKEY_CURRENT_USER, kRegKey, L"Place", RRF_RT_REG_BINARY, nullptr, &p, &size) == ERROR_SUCCESS &&
        size == sizeof(p) && MonitorFromRect(&p.rcNormalPosition, MONITOR_DEFAULTTONULL)) {
        if (p.showCmd == SW_SHOWMAXIMIZED || (p.flags & WPF_RESTORETOMAXIMIZED && p.showCmd == SW_SHOWMINIMIZED))
            show = SW_SHOWMAXIMIZED;
        p.showCmd = SW_HIDE;
        SetWindowPlacement(hwnd, &p);
    }
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    if (!w->file.empty()) SetRoot(w, ParentOf(w->file));
    if (g_env) CreateView(w);
    return w;
}

LRESULT CALLBACK HostProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_COPYDATA) {
        const auto* data = reinterpret_cast<const COPYDATASTRUCT*>(lp);
        if (data->dwData == 0x4C56 && data->cbData % sizeof(wchar_t) == 0) {
            auto* path = new std::wstring(static_cast<const wchar_t*>(data->lpData), data->cbData / sizeof(wchar_t));
            if (!PostMessageW(hwnd, WM_APP, 0, reinterpret_cast<LPARAM>(path))) delete path;  // Responde já.
            return TRUE;
        }
        return FALSE;
    }
    if (msg == WM_APP) {
        std::unique_ptr<std::wstring> path(reinterpret_cast<std::wstring*>(lp));
        OpenFromOutside(*path);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int Run(const std::wstring& path, const std::wstring& port) {
    // Um processo só: o segundo entrega o arquivo ao primeiro e sai.
    std::wstring name = L"LvLeitorHost";
    for (wchar_t c : g_profile) name += c == L'\\' ? L'/' : c;
    // Quem tem a trava é o Leitor aberto; ele a solta no fim. Se estiver fechando agora, este toma o lugar dele.
    HANDLE mutex = CreateMutexW(nullptr, TRUE, (L"Local\\" + name).c_str());
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        for (int i = 0; i < 40; i++) {
            if (HWND host = FindWindowExW(HWND_MESSAGE, nullptr, name.c_str(), nullptr)) {
                DWORD pid = 0;
                GetWindowThreadProcessId(host, &pid);
                AllowSetForegroundWindow(pid);
                COPYDATASTRUCT data{0x4C56, DWORD(path.size() * sizeof(wchar_t)), const_cast<wchar_t*>(path.data())};
                DWORD_PTR ok = 0;
                if (SendMessageTimeoutW(host, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&data), SMTO_ABORTIFHUNG, 3000,
                                        &ok) && ok)
                    return 0;
            }
            const DWORD got = WaitForSingleObject(mutex, 100);
            if (got == WAIT_OBJECT_0 || got == WAIT_ABANDONED) break;
        }
        // O outro está fechando ou preso: abre por conta própria.
    }

    WNDCLASSEXW host{sizeof(host)};
    host.lpfnWndProc = HostProc;
    host.hInstance = GetModuleHandleW(nullptr);
    host.lpszClassName = name.c_str();
    RegisterClassExW(&host);
    g_host = CreateWindowExW(0, name.c_str(), nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, host.hInstance, nullptr);

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = host.hInstance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hIcon = static_cast<HICON>(LoadImageW(wc.hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, 0, 0, LR_DEFAULTSIZE));
    wc.hIconSm = static_cast<HICON>(LoadImageW(wc.hInstance, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
                                               GetSystemMetrics(SM_CYSMICON), 0));
    wc.lpszClassName = L"LvLeitor";
    RegisterClassExW(&wc);

    ReadText(g_data + L"\\config.json", g_config);
    const DWORD rgb = RegDword(L"Back", 0x1a1510);
    g_back = RGB(rgb >> 16 & 255, rgb >> 8 & 255, rgb & 255);
    g_glass = RegDword(L"Glass", 0) != 0;
    NewWindow(path);

    HMODULE loader = LoadLibraryExW((g_dir + L"\\WebView2Loader.dll").c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
    using CreateFn = HRESULT(STDAPICALLTYPE*)(PCWSTR, PCWSTR, ICoreWebView2EnvironmentOptions*,
                                              ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
    const auto create =
        loader ? reinterpret_cast<CreateFn>(GetProcAddress(loader, "CreateCoreWebView2EnvironmentWithOptions")) : nullptr;
    const auto fail = [](HRESULT hr) {
        LogError(L"WebView2", __LINE__, hr);
        MessageBoxW(nullptr, L"Falta o WebView2 (o motor do Edge). Ele vem com o Windows 11; reinstale-o pela Microsoft.",
                    L"Leitor", MB_ICONERROR);
        PostQuitMessage(1);
    };
    ComPtr<TestOptions> options;
    if (!port.empty() && !g_profile.empty()) {
        options.Attach(new TestOptions);
        options->args = L"--remote-allow-origins=* --remote-debugging-port=" + port;
    }
    const HRESULT hr =
        create ? create(nullptr, (g_data + L"\\motor").c_str(), options.Get(),
                        On<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
                            [fail](HRESULT hr, ICoreWebView2Environment* env) -> HRESULT {
                                if (FAILED(hr) || !env) {
                                    fail(hr);
                                    return S_OK;
                                }
                                g_env = env;
                                for (Win* w : std::vector<Win*>(g_windows)) CreateView(w);
                                return S_OK;
                            })
                            .Get())
               : HRESULT_FROM_WIN32(GetLastError());
    if (FAILED(hr)) fail(hr);

    MSG msg;
    int code = 0;
    do {
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        code = int(msg.wParam);
        // Um arquivo entregue por outro Leitor no instante em que a última janela fechou: ainda abre.
        while (!code && PeekMessageW(&msg, g_host, WM_APP, WM_APP, PM_REMOVE)) DispatchMessageW(&msg);
    } while (!code && !g_windows.empty());
    DestroyWindow(g_host);
    g_env.Reset();
    if (mutex) {
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
    return code;
}

}  // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    SetCurrentProcessExplicitAppUserModelID(L"Lovama.Leitor");
    if (FAILED(OleInitialize(nullptr))) return 1;

    wchar_t self[MAX_PATH];
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    g_dir = ParentOf(self);
    wchar_t local[MAX_PATH];
    ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-leitor", local, MAX_PATH);
    g_data = local;

    std::wstring path, port;
    int argc = 0;
    if (LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc)) {
        for (int i = 1; i < argc; i++) {
            if (!wcscmp(argv[i], L"--perfil") && i + 1 < argc) g_data = g_profile = FullPath(argv[++i]);
            else if (!wcscmp(argv[i], L"--depurar") && i + 1 < argc) port = argv[++i];
            else path = FullPath(argv[i]);
        }
        LocalFree(argv);
    }
    SHCreateDirectoryExW(nullptr, g_data.c_str(), nullptr);
    const int code = Run(path, port);
    OleUninitialize();
    return code;
}
