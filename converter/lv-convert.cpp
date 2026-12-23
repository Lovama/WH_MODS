// lv-convert 1.7: converte, extrai e compacta arquivos a partir do menu do botão direito (Context Menu lv),
// e as ferramentas do submenu "Ferramentas".
//
//   lv-convert.exe <destino> <arquivo>... | @lista.txt
//   lv-convert.exe --nogui <destino> <arquivo>...   (sem animação, para testes)
//
// Destinos: png jpg heic bmp tiff ico pdf pdfmerge pdfsmall fit1920 fit1280 docx txt mp4 gif mp3 m4a wav
//           unzip zip strip trim.
// Ferramentas (cartão de vidro, converter/tools/): locks rename organize dupes; trim (e gif de um vídeo só)
// abrem o cartão de corte antes (trechos, girar, recortar, sem som; media.inc toca o vídeo com som).
//
// Cada coisa onde rende mais: imagens e áudio na CPU (WIC e Media Foundation), páginas de PDF pelo
// renderizador nativo do Windows num contexto Direct2D, vídeo na GPU (NVDEC decodifica, inclusive HEVC 10
// bits/HDR, e a NVENC codifica). Office e HTML usam o próprio Word/Excel/PowerPoint e o Edge; extrair e
// compactar, o tar.exe do Windows.
//
// A animação (palco) é desenhada pela GPU a cada vsync com DirectComposition. Compilado com
// -DLV_STAGE_DLL vira lv-stage.dll: o Context Menu a carrega no explorer, porque o DWM limita a 30
// atualizações por segundo uma janela de processo que não está em primeiro plano. O trabalho vai para um
// processo à parte (--worker) e o progresso volta por memória compartilhada.

#include <windows.h>
#include <windowsx.h>
#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dxgi1_6.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <wincodec.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shcore.h>
#include <shlwapi.h>
#include <shellapi.h>
#include <exdisp.h>
#include <uiautomation.h>
#include <shldisp.h>
#include <shlguid.h>
#include <servprov.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <d3d10.h>
#include <mferror.h>
#include <strmif.h>
#include <codecapi.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <restartmanager.h>
#include <bcrypt.h>
#include <tlhelp32.h>
#include <winevt.h>
#include <powrprof.h>
#include <map>
#include <condition_variable>
#include <deque>
#include <set>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Data.Pdf.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Security.Authorization.AppCapabilityAccess.h>

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif

using Microsoft::WRL::ComPtr;
namespace capture = winrt::Windows::Graphics::Capture;
namespace directx = winrt::Windows::Graphics::DirectX;
namespace direct3d11 = winrt::Windows::Graphics::DirectX::Direct3D11;

////////////////////////////////////////////////////////////////////////////////
// Pequenos utilitários.

std::wstring Lower(std::wstring s) {
    for (auto& c : s) c = static_cast<wchar_t>(towlower(c));
    return s;
}
std::wstring ExtOf(const std::wstring& p) { return Lower(PathFindExtensionW(p.c_str())); }
std::wstring NameOf(const std::wstring& p) { return PathFindFileNameW(p.c_str()); }
std::wstring StemOf(const std::wstring& p) {
    std::wstring n = NameOf(p);
    size_t dot = n.rfind(L'.');
    return dot != std::wstring::npos && dot > 0 ? n.substr(0, dot) : n;
}
std::wstring DirOf(const std::wstring& p) {
    size_t k = p.find_last_of(L"\\/");
    return k == std::wstring::npos ? L"." : p.substr(0, k);
}
bool Exists(const std::wstring& p) { return GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES; }

// "nome.png", senão "nome (2).png", "nome (3).png"…
std::wstring Unique(const std::wstring& dir, const std::wstring& stem, const std::wstring& ext) {
    std::wstring p = dir + L"\\" + stem + ext;
    for (int i = 2; Exists(p); i++) p = dir + L"\\" + stem + L" (" + std::to_wstring(i) + L")" + ext;
    return p;
}

// Tema (lv): HKCU\Software\Lovama\Tema, gravado pelo mod Tema (lv) enquanto ele roda
// (docs/CONEXOES.md). Sem ele, o valor de sempre.
DWORD LvThemeValue(const wchar_t* name, DWORD fallback) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Lovama\\Tema", name, RRF_RT_REG_DWORD, nullptr, &value,
                        &size) == ERROR_SUCCESS
               ? value
               : fallback;
}

std::wstring HrText(HRESULT hr) {
    wchar_t buf[512] = {};
    DWORD n = FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, hr, 0, buf,
                             ARRAYSIZE(buf), nullptr);
    std::wstring s(buf, n);
    while (!s.empty() && (s.back() == L'\n' || s.back() == L'\r' || s.back() == L' ' || s.back() == L'.')) s.pop_back();
    if (s.empty()) {
        wchar_t code[32];
        swprintf(code, 32, L"erro %08X", static_cast<unsigned>(hr));
        s = code;
    }
    return s;
}

// O log fica aberto (abrir e fechar a cada linha custava ~8 ms com o antivírus olhando o arquivo, e o Log
// roda na linha do cartão). FILE_APPEND_DATA: cada linha vai inteira para o fim, mesmo com vários processos
// (o palco no Explorer, o worker, o ajudante das alças) escrevendo juntos.
struct LogFile {
    std::mutex m;
    HANDLE h = INVALID_HANDLE_VALUE;
    bool tried = false;
    ~LogFile() {
        if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    }
};
LogFile g_log;

void Log(const wchar_t* fmt, ...) {
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t head[48];
    swprintf(head, 48, L"%02d:%02d:%02d.%03d [%lu] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
             GetCurrentProcessId());
    std::wstring line = head;
    va_list args, copy;
    va_start(args, fmt);
    va_copy(copy, args);
    const int len = _vscwprintf(fmt, copy);
    va_end(copy);
    if (len > 0) {
        const size_t at = line.size();
        line.resize(at + size_t(len) + 1);
        _vsnwprintf(line.data() + at, size_t(len) + 1, fmt, args);
        line.resize(at + size_t(len));
    }
    va_end(args);
    line += L"\r\n";
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, line.data(), int(line.size()), nullptr, 0, nullptr, nullptr);
    std::string utf8(size_t(std::max(0, bytes)), '\0');
    if (bytes > 0) WideCharToMultiByte(CP_UTF8, 0, line.data(), int(line.size()), utf8.data(), bytes, nullptr, nullptr);
    std::lock_guard l(g_log.m);
    if (!g_log.tried) {
        g_log.tried = true;
        wchar_t path[MAX_PATH];
        GetTempPathW(MAX_PATH, path);
        wcscat_s(path, L"lv-convert.log");
        // Passou de 8 MB: o antigo vira lv-convert.old.log.
        WIN32_FILE_ATTRIBUTE_DATA fad{};
        if (GetFileAttributesExW(path, GetFileExInfoStandard, &fad) && (fad.nFileSizeHigh || fad.nFileSizeLow > (8u << 20))) {
            std::wstring old = path;
            old.replace(old.size() - 4, 4, L".old.log");
            MoveFileExW(path, old.c_str(), MOVEFILE_REPLACE_EXISTING);
        }
        g_log.h = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    if (g_log.h == INVALID_HANDLE_VALUE) return;
    DWORD wrote = 0;
    WriteFile(g_log.h, utf8.data(), DWORD(utf8.size()), &wrote, nullptr);
}

bool WriteAll(const std::wstring& path, const void* data, size_t size) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    const BYTE* p = static_cast<const BYTE*>(data);
    bool ok = true;
    while (size && ok) {
        DWORD chunk = static_cast<DWORD>(std::min<size_t>(size, 1u << 30)), wrote = 0;
        ok = WriteFile(h, p, chunk, &wrote, nullptr) && wrote == chunk;
        p += chunk;
        size -= chunk;
    }
    CloseHandle(h);
    if (!ok) DeleteFileW(path.c_str());
    return ok;
}

bool ReadAll(const std::wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0,
                           nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    GetFileSizeEx(h, &size);
    out.resize(static_cast<size_t>(size.QuadPart));
    DWORD got = 0;
    bool ok = ReadFile(h, out.data(), static_cast<DWORD>(out.size()), &got, nullptr) && got == out.size();
    CloseHandle(h);
    return ok;
}

////////////////////////////////////////////////////////////////////////////////
// Tipos de arquivo e destinos (o menu usa a mesma tabela).

enum Kind { kImage, kPdf, kWord, kExcel, kSlides, kWeb, kVideo, kAudio, kArchive, kOther };

Kind KindOf(const std::wstring& path) {
    const std::wstring e = ExtOf(path);
    auto in = [&](std::initializer_list<const wchar_t*> list) {
        for (auto x : list)
            if (e == x) return true;
        return false;
    };
    if (in({L".png", L".jpg", L".jpeg", L".jpe", L".jfif", L".bmp", L".dib", L".gif", L".tif", L".tiff", L".webp",
            L".heic", L".heif", L".avif", L".ico", L".jxr", L".wdp", L".dds"}))
        return kImage;
    if (e == L".pdf") return kPdf;
    if (in({L".doc", L".docx", L".docm", L".dot", L".dotx", L".rtf", L".odt", L".txt"})) return kWord;
    if (in({L".xls", L".xlsx", L".xlsm", L".xlsb", L".ods", L".csv"})) return kExcel;
    if (in({L".ppt", L".pptx", L".pptm", L".pps", L".ppsx", L".odp"})) return kSlides;
    if (in({L".html", L".htm", L".mht", L".mhtml", L".svg"})) return kWeb;
    if (in({L".mp4", L".m4v", L".mov", L".mkv", L".avi", L".wmv", L".webm", L".3gp", L".3g2", L".ts", L".mts",
            L".m2ts", L".mpg", L".mpeg"}))
        return kVideo;
    if (in({L".mp3", L".wav", L".flac", L".m4a", L".aac", L".wma", L".ogg", L".opus", L".aif", L".aiff"}))
        return kAudio;
    if (in({L".zip", L".7z", L".rar", L".tar", L".gz", L".tgz", L".bz2", L".tbz2", L".xz", L".txz", L".cab", L".iso"}))
        return kArchive;
    return kOther;
}

std::wstring TargetLabel(const std::wstring& t) {
    if (t == L"pdfmerge") return L"PDF";
    if (t == L"pdfsmall") return L"PDF compacto";
    if (t == L"docx") return L"Word";
    if (t == L"fit1920") return L"1920 px";
    if (t == L"fit1280") return L"1280 px";
    if (t == L"mp4size25") return L"25 MB";
    if (t == L"mp4size10") return L"10 MB";
    if (t == L"vidmerge") return L"MP4";
    if (t == L"mark") return L"marca d'água";
    std::wstring u = t;
    for (auto& c : u) c = static_cast<wchar_t>(towupper(c));
    return u;
}

////////////////////////////////////////////////////////////////////////////////
// Estado compartilhado entre o trabalho e o cartão.

enum class State { Running, Done, Failed, Cancelled };

struct Shared {
    std::mutex m;
    std::wstring title, detail;
    std::vector<std::wstring> select;  // O que mostrar no Explorer ao terminar.
    State state = State::Running;
    std::atomic<double> progress{0}, stepEnd{0};
    std::atomic<bool> creep{false};  // Passo sem progresso fino (Office, Edge, imagem).
    std::atomic<bool> cancel{false};
    std::atomic<bool> finished{false};
    std::atomic<bool> selected{false};  // O Explorer já mostra (e selecionou) os arquivos novos.
    std::atomic<int> failedCount{0};
};
Shared g;

// O conversor sem janela (--worker) e o palco dentro do Explorer (lv-stage.dll) conversam por esta
// memória compartilhada. O palco precisa rodar no Explorer: o DWM só aceita 30 atualizações por segundo
// de um processo que não é o da janela em primeiro plano, e ao converter o primeiro plano é o Explorer.
struct Wire {
    volatile LONG lock;
    LONG cancel, finished, selected, failedCount, state, creep, alive;
    double progress, stepEnd;
    wchar_t title[512], detail[2048];
    LONG selectChars;
    wchar_t select[1 << 17];  // Caminhos separados por \n.
};
Wire* g_wire = nullptr;
HANDLE g_workerProcess = nullptr;  // Palco: o processo que converte (para notar se ele parar).

struct WireLock {
    Wire* w;
    // Um conversor encerrado com a trava na mão não prende o palco (que roda no Explorer) para sempre.
    explicit WireLock(Wire* w) : w(w) {
        for (int i = 1; InterlockedCompareExchange(&w->lock, 1, 0); i++) {
            Sleep(i < 50 ? 0 : 1);
            if (i % 50 == 0 && g_workerProcess && WaitForSingleObject(g_workerProcess, 0) == WAIT_OBJECT_0) break;
        }
    }
    ~WireLock() { InterlockedExchange(&w->lock, 0); }
};

void CopyText(wchar_t* dst, size_t cap, const std::wstring& src) {
    const size_t n = std::min(src.size(), cap - 1);
    wmemcpy(dst, src.data(), n);
    dst[n] = 0;
}

// Conversor: o estado de g vai para a memória; o cancelamento volta.
void PushWire() {
    Wire* w = g_wire;
    if (!w) return;
    if (w->cancel) g.cancel = true;
    const bool finished = g.finished, selected = g.selected;
    std::wstring sel;
    WireLock lock(w);
    {
        std::lock_guard l(g.m);
        CopyText(w->title, std::size(w->title), g.title);
        CopyText(w->detail, std::size(w->detail), g.detail);
        w->state = LONG(g.state);
        for (const auto& x : g.select) sel += x + L"\n";
    }
    size_t n = std::min(sel.size(), std::size(w->select) - 1);
    if (n < sel.size()) n = sel.rfind(L'\n', n) + 1;  // Não coube tudo: só caminhos inteiros.
    wmemcpy(w->select, sel.data(), n);
    w->select[n] = 0;
    w->selectChars = LONG(n);
    w->progress = g.progress;
    w->stepEnd = g.stepEnd;
    w->creep = g.creep;
    w->failedCount = g.failedCount;
    w->finished = finished;
    w->selected = selected;
}

// O progresso numa tabela pública (docs/CONEXOES.md): a barra do topo (taskbar-progress-lv) mostra a conversão.
// Uma linha por conversor; quem lê ignora a de um processo que já saiu.
struct ProgressSlot {
    volatile LONG pid;  // 0: livre.
    volatile LONG seq;  // Ímpar enquanto escreve.
    double progress;
    wchar_t title[128];
    wchar_t detail[192];
};
struct ProgressTable {
    DWORD size;
    DWORD version;
    ProgressSlot slots[8];
};
HANDLE g_progressMap = nullptr;
ProgressTable* g_progressTable = nullptr;
ProgressSlot* g_progressSlot = nullptr;

bool PidAlive(DWORD pid) {
    HANDLE p = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (!p) return false;
    const bool alive = WaitForSingleObject(p, 0) == WAIT_TIMEOUT;
    CloseHandle(p);
    return alive;
}

// Uma conversão começou ou acabou: a barra dorme até este aviso (e olha a cada 3 s, se ele se perder).
void ProgressChanged() {
    if (HANDLE e = CreateEventW(nullptr, FALSE, FALSE, L"Local\\lv-convert-progress-changed")) {
        SetEvent(e);
        CloseHandle(e);
    }
}

void ClaimProgressSlot() {
    g_progressMap = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(ProgressTable),
                                       L"Local\\lv-convert-progress");
    if (!g_progressMap) return;
    g_progressTable = static_cast<ProgressTable*>(MapViewOfFile(g_progressMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(ProgressTable)));
    if (!g_progressTable) return;
    g_progressTable->size = sizeof(ProgressTable);
    g_progressTable->version = 1;
    const LONG self = LONG(GetCurrentProcessId());
    for (auto& slot : g_progressTable->slots) {
        LONG owner = slot.pid;
        // Livre, ou de um conversor que saiu sem devolver.
        if (owner && PidAlive(DWORD(owner))) continue;
        if (InterlockedCompareExchange(&slot.pid, self, owner) == owner) {
            g_progressSlot = &slot;
            ProgressChanged();
            break;
        }
    }
}

void PushProgress() {
    ProgressSlot* s = g_progressSlot;
    if (!s) return;
    std::wstring title, detail;
    {
        std::lock_guard l(g.m);
        title = g.title;
        detail = g.detail;
    }
    InterlockedIncrement(&s->seq);
    s->progress = g.progress;
    CopyText(s->title, std::size(s->title), title);
    CopyText(s->detail, std::size(s->detail), detail);
    InterlockedIncrement(&s->seq);
}

void ReleaseProgressSlot() {
    if (g_progressSlot) {
        InterlockedExchange(&g_progressSlot->pid, 0);
        ProgressChanged();
    }
    g_progressSlot = nullptr;
    if (g_progressTable) UnmapViewOfFile(g_progressTable);
    if (g_progressMap) CloseHandle(g_progressMap);
    g_progressTable = nullptr;
    g_progressMap = nullptr;
}

// Palco: lê o estado do conversor e manda o cancelamento.
void PullWire() {
    Wire* w = g_wire;
    if (!w) return;
    if (g.cancel) w->cancel = 1;
    bool finished, selected;
    {
        WireLock lock(w);
        finished = w->finished;
        selected = w->selected;
        g.progress = w->progress;
        g.stepEnd = w->stepEnd;
        g.creep = w->creep != 0;
        g.failedCount = w->failedCount;
        std::lock_guard l(g.m);
        g.title = w->title;
        g.detail = w->detail;
        g.state = State(w->state);
        g.select.clear();
        std::wstring all(w->select, w->selectChars);
        for (size_t at = 0; at < all.size();) {
            size_t nl = all.find(L'\n', at);
            if (nl == std::wstring::npos) nl = all.size();
            if (nl > at) g.select.push_back(all.substr(at, nl - at));
            at = nl + 1;
        }
    }
    if (!finished && g_workerProcess && WaitForSingleObject(g_workerProcess, 0) == WAIT_OBJECT_0) {
        // O conversor parou sem terminar: o palco mostra a falha em vez de girar para sempre.
        WireLock lock(w);
        if (!w->finished) {
            std::lock_guard l(g.m);
            g.state = g.cancel ? State::Cancelled : State::Failed;
            g.title = g.cancel ? L"Cancelado" : L"Não foi possível converter";
            g.detail = g.cancel ? L"" : L"O conversor parou inesperadamente";
            g.failedCount = g.cancel ? 0 : 1;
            finished = selected = true;
        }
    }
    g.finished = finished;
    g.selected = selected;
}

#include "tools/media.inc"

// "Mais opções…". Os padrões são os do menu.
// "Marca d'água…" (destino `mark`): o que o cartão pediu. Vai ao conversor no fim do --opts, com o texto
// em hexadecimal (UTF-16), para nada nele se confundir com os separadores.
struct MarkEdit {
    std::wstring text;
    int pos = 8;         // 0..8: da esquerda para a direita, de cima para baixo (8 = canto de baixo à direita).
    int size = 1;        // Pequeno, médio, grande.
    int opacity = 70;    // %.
    int ink = 0;         // 0 branco, 1 preto.
    int border = 0;      // 0 sem, 1 fina, 2 grossa.
    int borderInk = 0;   // 0 branca, 1 preta, 2 cor de destaque.
    UINT32 accent = 0x9B5DE5;
    bool Any() const { return !text.empty() || border; }
    float BorderK() const { return border == 1 ? 0.015f : border == 2 ? 0.04f : 0.0f; }  // Do lado menor.
    UINT32 BorderRgb() const { return borderInk == 0 ? 0xFFFFFF : borderInk == 1 ? 0x000000 : accent; }
};

std::wstring MarkText(const MarkEdit& m) {
    if (!m.Any()) return L"";
    std::wstring hex;
    wchar_t b[8];
    for (wchar_t c : m.text) {
        swprintf(b, 8, L"%04X", unsigned(c));
        hex += b;
    }
    wchar_t tail[128];
    swprintf(tail, 128, L";p=%d;z=%d;o=%d;k=%d;b=%d;bc=%d;ac=%06X", m.pos, m.size, m.opacity, m.ink, m.border,
             m.borderInk, m.accent & 0xFFFFFF);
    return L"t=" + hex + tail;
}

void ParseMark(const std::wstring& s, MarkEdit& m) {
    size_t at = 0;
    while (at < s.size()) {
        size_t end = s.find(L';', at);
        if (end == std::wstring::npos) end = s.size();
        const std::wstring part = s.substr(at, end - at);
        at = end + 1;
        const size_t eq = part.find(L'=');
        if (eq == std::wstring::npos) continue;
        const std::wstring k = part.substr(0, eq), v = part.substr(eq + 1);
        if (k == L"t") {
            m.text.clear();
            for (size_t i = 0; i + 4 <= v.size(); i += 4) m.text += wchar_t(wcstoul(v.substr(i, 4).c_str(), nullptr, 16));
        } else if (k == L"ac") {
            m.accent = wcstoul(v.c_str(), nullptr, 16) & 0xFFFFFF;
        } else {
            const int n = _wtoi(v.c_str());
            if (k == L"p") m.pos = std::clamp(n, 0, 8);
            else if (k == L"z") m.size = std::clamp(n, 0, 2);
            else if (k == L"o") m.opacity = std::clamp(n, 10, 100);
            else if (k == L"k") m.ink = std::clamp(n, 0, 1);
            else if (k == L"b") m.border = std::clamp(n, 0, 2);
            else if (k == L"bc") m.borderInk = std::clamp(n, 0, 2);
        }
    }
}

struct Options {
    int maxSide = 0;            // Imagens: lado maior, 0 = original.
    float jpgQuality = 0.95f;
    double pdfDpi = 300;        // PDF -> imagem.
    int pageSize = 0;           // Imagem -> PDF: 0 tamanho da imagem, 1 A4, 2 Carta.
    double videoFactor = 0.12;  // Bits por pixel por quadro.
    bool videoKeepSource = true;  // Nunca abaixo do bitrate da fonte (qualidade alta).
    UINT32 videoHeight = 0;     // 0 = original.
    UINT32 audioBps = 0;        // Bytes/s; 0 = o máximo do codificador.
    std::wstring outDir;        // Vazio = a pasta do arquivo.
    TrimEdit edit;              // "Cortar vídeo" e o GIF de um vídeo só: o que o cartão pediu.
    MarkEdit mark;              // "Marca d'água…".
};
Options g_opt;
HWND g_beside = nullptr;  // --beside: o cartão abre ao lado desta janela (o diálogo "Arquivo em Uso").
POINT g_near{};           // --near x,y,topo: o cartão abre logo abaixo deste ponto (o cursor de texto, no Win+V).
LONG g_nearTop = 0;
bool g_hasNear = false;
size_t g_peekIndex = 0;   // --index: no Espiar, qual da lista aparece primeiro.
HWND g_peekView = nullptr;  // --view: a lista do Explorer, que segue as setas do Espiar.

std::wstring OutDir(const std::wstring& in) { return g_opt.outDir.empty() ? DirOf(in) : g_opt.outDir; }

// Tamanho de saída de uma imagem com o limite de lado maior.
void FitMax(UINT w, UINT h, UINT& ow, UINT& oh) {
    ow = w;
    oh = h;
    const UINT m = static_cast<UINT>(g_opt.maxSide);
    if (m && std::max(w, h) > m) {
        double k = double(m) / std::max(w, h);
        ow = std::max(1u, static_cast<UINT>(std::lround(w * k)));
        oh = std::max(1u, static_cast<UINT>(std::lround(h * k)));
    }
}

void SetText(const std::wstring& title, const std::wstring& detail) {
    std::lock_guard lock(g.m);
    if (!title.empty()) g.title = title;
    g.detail = detail;
}

////////////////////////////////////////////////////////////////////////////////
// GPU do trabalho: D3D11 + D2D + WIC.

struct Gpu {
    ComPtr<ID3D11Device> d3d;
    ComPtr<ID2D1Factory1> factory;
    ComPtr<ID2D1Device> d2d;
    ComPtr<ID2D1DeviceContext> dc;
    ComPtr<IWICImagingFactory> wic;
    bool ok = false;

    // Imagens: só o WIC, na CPU.
    bool InitWic() {
        return wic || SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                                 IID_PPV_ARGS(&wic)));
    }
    // PDF: o renderizador do Windows desenha num contexto Direct2D.
    bool Init() {
        if (ok) return true;
        if (!InitWic()) return false;
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
        if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                     levels, 2, D3D11_SDK_VERSION, &d3d, nullptr, nullptr)))
            return false;
        ComPtr<IDXGIDevice> dxgi;
        D2D1_FACTORY_OPTIONS options{};
        if (FAILED(d3d.As(&dxgi)) ||
            FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), &options,
                                     reinterpret_cast<void**>(factory.GetAddressOf()))) ||
            FAILED(factory->CreateDevice(dxgi.Get(), &d2d)) ||
            FAILED(d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &dc)))
            return false;
        dc->SetDpi(96, 96);
        dc->SetUnitMode(D2D1_UNIT_MODE_PIXELS);
        ok = true;
        return true;
    }
};

// Pixels BGRA pré-multiplicados, linha a linha.
struct Pixels {
    UINT w = 0, h = 0;
    std::vector<BYTE> data;
    double dpiX = 96, dpiY = 96;
    bool HasAlpha() const {
        for (size_t i = 3; i < data.size(); i += 4)
            if (data[i] != 255) return true;
        return false;
    }
};

bool ReadBack(Gpu& gpu, ID2D1Bitmap1* target, Pixels& px) {
    D2D1_SIZE_U sz = target->GetPixelSize();
    ComPtr<ID2D1Bitmap1> cpu;
    auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_CPU_READ | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                                         D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    if (FAILED(gpu.dc->CreateBitmap(sz, nullptr, 0, props, &cpu)) || FAILED(cpu->CopyFromBitmap(nullptr, target, nullptr)))
        return false;
    D2D1_MAPPED_RECT m{};
    if (FAILED(cpu->Map(D2D1_MAP_OPTIONS_READ, &m))) return false;
    px.w = sz.width;
    px.h = sz.height;
    px.data.resize(size_t(sz.width) * sz.height * 4);
    for (UINT y = 0; y < sz.height; y++) memcpy(&px.data[size_t(y) * sz.width * 4], m.bits + size_t(y) * m.pitch, sz.width * 4);
    cpu->Unmap();
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Imagens.

struct Source {
    ComPtr<IWICBitmapSource> pbgra;  // 32bppPBGRA, sem orientação aplicada.
    UINT w = 0, h = 0;
    int orient = 1;  // EXIF 1..8.
    double dpiX = 96, dpiY = 96;
    GUID container{};
    WICPixelFormatGUID framePf{};
    UINT ow() const { return orient >= 5 ? h : w; }
    UINT oh() const { return orient >= 5 ? w : h; }
};

int ReadOrientation(IWICBitmapFrameDecode* frame) {
    ComPtr<IWICMetadataQueryReader> q;
    if (FAILED(frame->GetMetadataQueryReader(&q))) return 1;
    for (auto name : {L"System.Photo.Orientation", L"/app1/ifd/{ushort=274}", L"/ifd/{ushort=274}"}) {
        PROPVARIANT v;
        PropVariantInit(&v);
        int o = 0;
        if (SUCCEEDED(q->GetMetadataByName(name, &v))) {
            if (v.vt == VT_UI2) o = v.uiVal;
            else if (v.vt == VT_UI4) o = static_cast<int>(v.ulVal);
            else if (v.vt == VT_I4) o = v.lVal;
            else if (v.vt == VT_UI1) o = v.bVal;
        }
        PropVariantClear(&v);
        if (o >= 1 && o <= 8) return o;
    }
    return 1;
}

bool LoadImageFile(Gpu& gpu, const std::wstring& path, Source& s, std::wstring& err) {
    ComPtr<IWICBitmapDecoder> dec;
    HRESULT hr = gpu.wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand,
                                                    &dec);
    if (FAILED(hr)) {
        err = hr == WINCODEC_ERR_COMPONENTNOTFOUND ? L"O Windows não lê este formato de imagem" : HrText(hr);
        return false;
    }
    dec->GetContainerFormat(&s.container);
    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(hr = dec->GetFrame(0, &frame))) {
        err = HrText(hr);
        return false;
    }
    frame->GetPixelFormat(&s.framePf);
    frame->GetSize(&s.w, &s.h);
    frame->GetResolution(&s.dpiX, &s.dpiY);
    if (s.dpiX < 1 || s.dpiY < 1) s.dpiX = s.dpiY = 96;
    s.orient = ReadOrientation(frame.Get());
    ComPtr<IWICFormatConverter> conv;
    if (FAILED(hr = gpu.wic->CreateFormatConverter(&conv)) ||
        FAILED(hr = conv->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom))) {
        err = HrText(hr);
        return false;
    }
    s.pbgra = conv;
    return true;
}

// Desenha a imagem orientada em `dest` numa tela outW x outH (fundo branco
// ou transparente). Na CPU, com o WIC: exato pixel a pixel, sem limite de
// tamanho e mais rápido que ir e voltar da GPU para uma imagem só.
bool RenderSource(Gpu& gpu, Source& s, UINT outW, UINT outH, D2D1_RECT_F dest, bool white, Pixels& px,
                  std::wstring& err) {
    const float dw = dest.right - dest.left, dh = dest.bottom - dest.top;
    px.dpiX = s.dpiX;
    px.dpiY = s.dpiY;
    // CPU: orienta à mão, escala com o WIC.
    std::vector<BYTE> raw(size_t(s.w) * s.h * 4);
    HRESULT hr = s.pbgra->CopyPixels(nullptr, s.w * 4, static_cast<UINT>(raw.size()), raw.data());
    if (FAILED(hr)) {
        err = HrText(hr);
        return false;
    }
    const UINT ow = s.ow(), oh = s.oh();
    std::vector<BYTE> oriented(size_t(ow) * oh * 4);
    for (UINT y = 0; y < s.h; y++) {
        for (UINT x = 0; x < s.w; x++) {
            UINT X = x, Y = y, W = s.w - 1, H = s.h - 1;
            switch (s.orient) {
                case 2: X = W - x; break;
                case 3: X = W - x; Y = H - y; break;
                case 4: Y = H - y; break;
                case 5: X = y; Y = x; break;
                case 6: X = H - y; Y = x; break;
                case 7: X = H - y; Y = W - x; break;
                case 8: X = y; Y = W - x; break;
            }
            memcpy(&oriented[(size_t(Y) * ow + X) * 4], &raw[(size_t(y) * s.w + x) * 4], 4);
        }
    }
    raw.clear();
    px.w = outW;
    px.h = outH;
    px.data.assign(size_t(outW) * outH * 4, 0);
    const UINT tw = static_cast<UINT>(std::lround(dw)), th = static_cast<UINT>(std::lround(dh));
    const UINT ox = static_cast<UINT>(std::lround(dest.left)), oy = static_cast<UINT>(std::lround(dest.top));
    std::vector<BYTE> scaled;
    const BYTE* srcData = oriented.data();
    if (tw != ow || th != oh) {
        ComPtr<IWICBitmap> bmp;
        ComPtr<IWICBitmapScaler> scaler;
        scaled.resize(size_t(tw) * th * 4);
        if (FAILED(hr = gpu.wic->CreateBitmapFromMemory(ow, oh, GUID_WICPixelFormat32bppPBGRA, ow * 4,
                                                        static_cast<UINT>(oriented.size()), oriented.data(), &bmp)) ||
            FAILED(hr = gpu.wic->CreateBitmapScaler(&scaler)) ||
            FAILED(hr = scaler->Initialize(bmp.Get(), tw, th, static_cast<WICBitmapInterpolationMode>(4) /* HighQualityCubic */)) ||
            FAILED(hr = scaler->CopyPixels(nullptr, tw * 4, static_cast<UINT>(scaled.size()), scaled.data()))) {
            err = HrText(hr);
            return false;
        }
        srcData = scaled.data();
    }
    for (UINT y = 0; y < th && oy + y < outH; y++)
        memcpy(&px.data[(size_t(oy + y) * outW + ox) * 4], srcData + size_t(y) * tw * 4,
               size_t(std::min(tw, outW - ox)) * 4);
    if (white) {
        for (size_t i = 0; i < px.data.size(); i += 4) {
            BYTE add = static_cast<BYTE>(255 - px.data[i + 3]);
            px.data[i] += add;
            px.data[i + 1] += add;
            px.data[i + 2] += add;
            px.data[i + 3] = 255;
        }
    }
    return true;
}

void PropWrite(IPropertyBag2* bag, const wchar_t* name, VARIANT v) {
    PROPBAG2 opt{};
    opt.pstrName = const_cast<LPOLESTR>(name);
    bag->Write(1, &opt, &v);
}

bool Encode(Gpu& gpu, const Pixels& px, REFGUID container, IStream* stream, bool alpha, std::wstring& err) {
    ComPtr<IWICBitmapEncoder> enc;
    ComPtr<IWICBitmapFrameEncode> frame;
    ComPtr<IPropertyBag2> bag;
    HRESULT hr;
    if (FAILED(hr = gpu.wic->CreateEncoder(container, nullptr, &enc)) ||
        FAILED(hr = enc->Initialize(stream, WICBitmapEncoderNoCache)) || FAILED(hr = enc->CreateNewFrame(&frame, &bag))) {
        err = HrText(hr);
        return false;
    }
    if (container == GUID_ContainerFormatJpeg) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_R4;
        v.fltVal = g_opt.jpgQuality;
        PropWrite(bag.Get(), L"ImageQuality", v);
        v.vt = VT_UI1;
        v.bVal = 3;  // WICJpegYCrCbSubsampling444: cor sem subamostragem.
        PropWrite(bag.Get(), L"JpegYCrCbSubsampling", v);
    } else if (container == GUID_ContainerFormatHeif) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_R4;
        v.fltVal = std::max(g_opt.jpgQuality, 0.9f);
        PropWrite(bag.Get(), L"ImageQuality", v);
    } else if (container == GUID_ContainerFormatTiff) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_UI1;
        v.bVal = 6;  // WICTiffCompressionZIP: sem perdas.
        PropWrite(bag.Get(), L"TiffCompressionMethod", v);
    }
    WICPixelFormatGUID pf = alpha ? GUID_WICPixelFormat32bppBGRA : GUID_WICPixelFormat24bppBGR;
    ComPtr<IWICBitmap> bmp;
    ComPtr<IWICFormatConverter> conv;
    if (FAILED(hr = frame->Initialize(bag.Get())) || FAILED(hr = frame->SetSize(px.w, px.h)) ||
        FAILED(hr = frame->SetResolution(px.dpiX, px.dpiY)) || FAILED(hr = frame->SetPixelFormat(&pf)) ||
        FAILED(hr = gpu.wic->CreateBitmapFromMemory(px.w, px.h, GUID_WICPixelFormat32bppPBGRA, px.w * 4,
                                                    static_cast<UINT>(px.data.size()),
                                                    const_cast<BYTE*>(px.data.data()), &bmp)) ||
        FAILED(hr = gpu.wic->CreateFormatConverter(&conv)) ||
        FAILED(hr = conv->Initialize(bmp.Get(), pf, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)) ||
        FAILED(hr = frame->WriteSource(conv.Get(), nullptr)) || FAILED(hr = frame->Commit()) ||
        FAILED(hr = enc->Commit())) {
        err = HrText(hr);
        return false;
    }
    return true;
}

bool EncodeToFile(Gpu& gpu, const Pixels& px, REFGUID container, const std::wstring& path, bool alpha,
                  std::wstring& err) {
    ComPtr<IWICStream> stream;
    HRESULT hr;
    if (FAILED(hr = gpu.wic->CreateStream(&stream)) ||
        FAILED(hr = stream->InitializeFromFilename(path.c_str(), GENERIC_WRITE))) {
        err = HrText(hr);
        return false;
    }
    bool ok = Encode(gpu, px, container, stream.Get(), alpha, err);
    stream.Reset();
    if (!ok) DeleteFileW(path.c_str());
    return ok;
}

bool EncodeToMemory(Gpu& gpu, const Pixels& px, REFGUID container, bool alpha, std::string& out, std::wstring& err) {
    ComPtr<IStream> stream;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &stream))) return false;
    if (!Encode(gpu, px, container, stream.Get(), alpha, err)) return false;
    STATSTG st{};
    stream->Stat(&st, STATFLAG_NONAME);
    out.resize(static_cast<size_t>(st.cbSize.QuadPart));
    LARGE_INTEGER zero{};
    stream->Seek(zero, STREAM_SEEK_SET, nullptr);
    ULONG got = 0;
    stream->Read(out.data(), static_cast<ULONG>(out.size()), &got);
    return got == out.size();
}

// .ico com 256, 128, 64, 48, 32, 24 e 16 px, cada um em PNG.
bool WriteIco(Gpu& gpu, Source& s, const std::wstring& out, std::wstring& err) {
    const int sizes[] = {256, 128, 64, 48, 32, 24, 16};
    std::vector<std::string> pngs;
    for (int sz : sizes) {
        float scale = std::min(float(sz) / float(s.ow()), float(sz) / float(s.oh()));
        float w = std::max(1.0f, std::round(s.ow() * scale)), h = std::max(1.0f, std::round(s.oh() * scale));
        float x = std::floor((sz - w) / 2), y = std::floor((sz - h) / 2);
        Pixels px;
        if (!RenderSource(gpu, s, sz, sz, D2D1::RectF(x, y, x + w, y + h), false, px, err)) return false;
        px.dpiX = px.dpiY = 96;
        std::string png;
        if (!EncodeToMemory(gpu, px, GUID_ContainerFormatPng, true, png, err)) return false;
        pngs.push_back(std::move(png));
    }
    std::string ico;
    auto u16 = [&](uint16_t v) { ico.append(reinterpret_cast<char*>(&v), 2); };
    auto u32 = [&](uint32_t v) { ico.append(reinterpret_cast<char*>(&v), 4); };
    u16(0);
    u16(1);
    u16(static_cast<uint16_t>(pngs.size()));
    uint32_t offset = 6 + 16 * static_cast<uint32_t>(pngs.size());
    for (size_t i = 0; i < pngs.size(); i++) {
        ico += static_cast<char>(sizes[i] >= 256 ? 0 : sizes[i]);
        ico += static_cast<char>(sizes[i] >= 256 ? 0 : sizes[i]);
        ico += '\0';
        ico += '\0';
        u16(1);
        u16(32);
        u32(static_cast<uint32_t>(pngs[i].size()));
        u32(offset);
        offset += static_cast<uint32_t>(pngs[i].size());
    }
    for (auto& p : pngs) ico += p;
    if (!WriteAll(out, ico.data(), ico.size())) {
        err = L"Não deu para gravar o arquivo";
        return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// PDF de imagens, escrito à mão. JPEG entra como está (DCTDecode); o resto
// vira PNG pelo WIC e os dados IDAT entram direto como FlateDecode com o
// preditor PNG: sem perdas e compacto.

struct PdfOut {
    std::string b = "%PDF-1.4\n%\xE2\xE3\xCF\xD3\n";
    std::vector<size_t> off{0};
    int New() {
        off.push_back(0);
        return static_cast<int>(off.size() - 1);
    }
    void Obj(int id, const std::string& body) {
        off[id] = b.size();
        b += std::to_string(id) + " 0 obj\n" + body + "\nendobj\n";
    }
    void Stream(int id, const std::string& dict, const std::string& data) {
        off[id] = b.size();
        b += std::to_string(id) + " 0 obj\n<< " + dict + " /Length " + std::to_string(data.size()) + " >>\nstream\n";
        b += data;
        b += "\nendstream\nendobj\n";
    }
    void Finish(int root) {
        size_t xref = b.size();
        b += "xref\n0 " + std::to_string(off.size()) + "\n0000000000 65535 f \n";
        char line[32];
        for (size_t i = 1; i < off.size(); i++) {
            snprintf(line, sizeof(line), "%010zu 00000 n \n", off[i]);
            b += line;
        }
        b += "trailer\n<< /Size " + std::to_string(off.size()) + " /Root " + std::to_string(root) +
             " 0 R >>\nstartxref\n" + std::to_string(xref) + "\n%%EOF\n";
    }
};

std::string Num(double v) {
    char s[32];
    snprintf(s, sizeof(s), "%.3f", v);
    return s;
}

uint32_t Be32(const std::string& s, size_t at) {
    return (uint32_t(uint8_t(s[at])) << 24) | (uint32_t(uint8_t(s[at + 1])) << 16) |
           (uint32_t(uint8_t(s[at + 2])) << 8) | uint32_t(uint8_t(s[at + 3]));
}

// Uma página por imagem. A página tem a proporção da imagem e o lado maior
// do tamanho do lado maior de uma A4 (842 pt).
bool AddImagePage(Gpu& gpu, PdfOut& pdf, std::vector<int>& kids, int pagesId, const std::wstring& path,
                  std::wstring& err) {
    Source s;
    if (!LoadImageFile(gpu, path, s, err)) return false;
    std::string data, dict;
    UINT w, h;
    FitMax(s.ow(), s.oh(), w, h);
    const bool jpegAsIs = w == s.ow() && h == s.oh() && s.container == GUID_ContainerFormatJpeg && s.orient == 1 &&
                          (s.framePf == GUID_WICPixelFormat24bppBGR || s.framePf == GUID_WICPixelFormat8bppGray);
    if (jpegAsIs && ReadAll(path, data)) {
        dict = "/Type /XObject /Subtype /Image /Width " + std::to_string(w) + " /Height " + std::to_string(h) +
               " /ColorSpace " + (s.framePf == GUID_WICPixelFormat8bppGray ? "/DeviceGray" : "/DeviceRGB") +
               " /BitsPerComponent 8 /Filter /DCTDecode";
    } else {
        Pixels px;
        if (!RenderSource(gpu, s, w, h, D2D1::RectF(0, 0, float(w), float(h)), true, px, err)) return false;
        std::string png;
        if (!EncodeToMemory(gpu, px, GUID_ContainerFormatPng, false, png, err)) return false;
        data.clear();
        bool rgb = false;
        for (size_t at = 8; at + 12 <= png.size();) {
            uint32_t len = Be32(png, at);
            std::string type = png.substr(at + 4, 4);
            if (type == "IHDR") rgb = png[at + 8 + 9] == 2 && png[at + 8 + 8] == 8 && png[at + 8 + 12] == 0;
            if (type == "IDAT") data.append(png, at + 8, len);
            at += 12 + size_t(len);
        }
        if (!rgb || data.empty()) {
            err = L"PNG inesperado do WIC";
            return false;
        }
        dict = "/Type /XObject /Subtype /Image /Width " + std::to_string(w) + " /Height " + std::to_string(h) +
               " /ColorSpace /DeviceRGB /BitsPerComponent 8 /Filter /FlateDecode /DecodeParms << /Predictor 15 "
               "/Colors 3 /BitsPerComponent 8 /Columns " +
               std::to_string(w) + " >>";
    }
    // Página do tamanho da imagem (lado maior = lado maior da A4), ou A4 /
    // Carta na orientação da imagem, com a imagem inteira centrada.
    double pw, ph, iw, ih, ix = 0, iy = 0;
    if (g_opt.pageSize == 0) {
        if (w >= h) {
            pw = 842;
            ph = 842.0 * h / w;
        } else {
            ph = 842;
            pw = 842.0 * w / h;
        }
        iw = pw;
        ih = ph;
    } else {
        double a = g_opt.pageSize == 1 ? 595.28 : 612, b = g_opt.pageSize == 1 ? 841.89 : 792;
        pw = w > h ? b : a;
        ph = w > h ? a : b;
        double k = std::min(pw / w, ph / h);
        iw = w * k;
        ih = h * k;
        ix = (pw - iw) / 2;
        iy = (ph - ih) / 2;
    }
    int img = pdf.New(), content = pdf.New(), page = pdf.New();
    pdf.Stream(img, dict, data);
    pdf.Stream(content, "", "q " + Num(iw) + " 0 0 " + Num(ih) + " " + Num(ix) + " " + Num(iy) + " cm /Im0 Do Q");
    pdf.Obj(page, "<< /Type /Page /Parent " + std::to_string(pagesId) + " 0 R /MediaBox [0 0 " + Num(pw) + " " +
                      Num(ph) + "] /Resources << /XObject << /Im0 " + std::to_string(img) +
                      " 0 R >> >> /Contents " + std::to_string(content) + " 0 R >>");
    kids.push_back(page);
    return true;
}

bool FinishPdf(PdfOut& pdf, int catalog, int pages, const std::vector<int>& kids, const std::wstring& out,
               std::wstring& err) {
    std::string list;
    for (int k : kids) list += std::to_string(k) + " 0 R ";
    pdf.Obj(pages, "<< /Type /Pages /Kids [ " + list + "] /Count " + std::to_string(kids.size()) + " >>");
    pdf.Obj(catalog, "<< /Type /Catalog /Pages " + std::to_string(pages) + " 0 R >>");
    pdf.Finish(catalog);
    if (!WriteAll(out, pdf.b.data(), pdf.b.size())) {
        err = L"Não deu para gravar o PDF";
        return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// PDF -> imagens: o renderizador nativo do Windows desenha cada página num
// contexto Direct2D (GPU).

struct PdfRenderParams {
    D2D_RECT_F SourceRect;
    UINT32 DestinationWidth;
    UINT32 DestinationHeight;
    D2D_COLOR_F BackgroundColor;
    BOOLEAN IgnoreHighContrast;
};
struct IPdfRendererNative : ::IUnknown {
    virtual HRESULT __stdcall RenderPageToSurface(::IUnknown* page, IDXGISurface* surface, POINT offset,
                                                  PdfRenderParams* params) = 0;
    virtual HRESULT __stdcall RenderPageToDeviceContext(::IUnknown* page, ID2D1DeviceContext* dc,
                                                        PdfRenderParams* params) = 0;
};
using PdfCreateRendererFn = HRESULT(__stdcall*)(IDXGIDevice*, IPdfRendererNative**);


bool PdfToImages(Gpu& gpu, const std::wstring& in, const std::wstring& target, size_t index, size_t total,
                 std::vector<std::wstring>& select, std::wstring& err) {
    using namespace winrt::Windows::Data::Pdf;
    using namespace winrt::Windows::Storage;
    PdfDocument doc{nullptr};
    try {
        auto file = StorageFile::GetFileFromPathAsync(winrt::hstring(in)).get();
        doc = PdfDocument::LoadFromFileAsync(file).get();
    } catch (winrt::hresult_error const& e) {
        err = e.code() == HRESULT_FROM_WIN32(ERROR_WRONG_PASSWORD) ? L"PDF protegido por senha"
                                                                    : std::wstring(e.message());
        return false;
    }
    static HMODULE lib = LoadLibraryW(L"Windows.Data.Pdf.dll");
    auto create = lib ? reinterpret_cast<PdfCreateRendererFn>(GetProcAddress(lib, "PdfCreateRenderer")) : nullptr;
    ComPtr<IDXGIDevice> dxgi;
    ComPtr<IPdfRendererNative> renderer;
    if (!create || FAILED(gpu.d3d.As(&dxgi)) || FAILED(create(dxgi.Get(), &renderer))) {
        err = L"Renderizador de PDF indisponível";
        return false;
    }
    const UINT pages = doc.PageCount();
    if (!pages) {
        err = L"PDF sem páginas";
        return false;
    }
    const bool png = target == L"png";
    const std::wstring ext = png ? L".png" : L".jpg";
    std::wstring dir = OutDir(in), folder;
    if (pages > 1) {
        folder = Unique(dir, StemOf(in), L"");
        if (!CreateDirectoryW(folder.c_str(), nullptr)) {
            err = L"Não deu para criar a pasta das páginas";
            return false;
        }
    }
    const int digits = std::max(2, static_cast<int>(std::to_wstring(pages).size()));
    const UINT maxSize = gpu.dc->GetMaximumBitmapSize();
    const std::wstring name = NameOf(in);
    std::wstring single;
    for (UINT i = 0; i < pages; i++) {
        if (g.cancel) return false;
        {
            std::wstring d = name + L" · página " + std::to_wstring(i + 1) + L" de " + std::to_wstring(pages);
            if (total > 1) d += L" · " + std::to_wstring(index + 1) + L" de " + std::to_wstring(total);
            SetText(L"", d);
        }
        auto page = doc.GetPage(i);
        auto size = page.Size();  // DIPs (1/96 pol.).
        double scale = g_opt.pdfDpi / 96.0;
        scale = std::min({scale, maxSize / std::max(1.0, double(size.Width)), maxSize / std::max(1.0, double(size.Height))});
        UINT w = std::max(1u, static_cast<UINT>(std::lround(size.Width * scale)));
        UINT h = std::max(1u, static_cast<UINT>(std::lround(size.Height * scale)));
        auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
                                             D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
                                             96, 96);
        ComPtr<ID2D1Bitmap1> bmp;
        HRESULT hr = gpu.dc->CreateBitmap(D2D1::SizeU(w, h), nullptr, 0, props, &bmp);
        if (FAILED(hr)) {
            err = HrText(hr);
            return false;
        }
        PdfRenderParams params{};
        params.DestinationWidth = w;
        params.DestinationHeight = h;
        params.BackgroundColor = D2D1::ColorF(1, 1, 1, 1);
        params.IgnoreHighContrast = TRUE;
        gpu.dc->SetTarget(bmp.Get());
        gpu.dc->BeginDraw();
        gpu.dc->Clear(D2D1::ColorF(1, 1, 1, 1));
        hr = renderer->RenderPageToDeviceContext(reinterpret_cast<::IUnknown*>(winrt::get_abi(page)), gpu.dc.Get(),
                                                 &params);
        HRESULT end = gpu.dc->EndDraw();
        gpu.dc->SetTarget(nullptr);
        Pixels px;
        if (FAILED(hr) || FAILED(end) || !ReadBack(gpu, bmp.Get(), px)) {
            err = HrText(FAILED(hr) ? hr : end);
            return false;
        }
        px.dpiX = px.dpiY = scale * 96.0;
        std::wstring out;
        if (pages == 1) {
            out = Unique(dir, StemOf(in), ext);
        } else {
            wchar_t num[16];
            swprintf(num, 16, L"%0*u", digits, i + 1);
            out = folder + L"\\" + StemOf(in) + L" - " + num + ext;
        }
        if (!EncodeToFile(gpu, px, png ? GUID_ContainerFormatPng : GUID_ContainerFormatJpeg, out, false, err)) return false;
        if (pages == 1) single = out;
        g.progress = (double(index) + double(i + 1) / pages) / double(total);
    }
    select.push_back(pages > 1 ? folder : single);
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Office por automação (IDispatch, argumentos nomeados).

VARIANT VStr(const std::wstring& s) {
    VARIANT v;
    VariantInit(&v);
    v.vt = VT_BSTR;
    v.bstrVal = SysAllocString(s.c_str());
    return v;
}
VARIANT VInt(long n) {
    VARIANT v;
    VariantInit(&v);
    v.vt = VT_I4;
    v.lVal = n;
    return v;
}
VARIANT VBool(bool b) {
    VARIANT v;
    VariantInit(&v);
    v.vt = VT_BOOL;
    v.boolVal = b ? VARIANT_TRUE : VARIANT_FALSE;
    return v;
}

struct NamedArg {
    const wchar_t* name;
    VARIANT value;
};

HRESULT Invoke(IDispatch* obj, WORD flags, const wchar_t* member, std::vector<NamedArg> args, VARIANT* result,
               std::wstring* err = nullptr) {
    if (result) VariantInit(result);
    if (!obj) return E_POINTER;
    std::vector<LPOLESTR> names{const_cast<LPOLESTR>(member)};
    if (flags != DISPATCH_PROPERTYPUT)
        for (auto& a : args) names.push_back(const_cast<LPOLESTR>(a.name));
    std::vector<DISPID> ids(names.size());
    HRESULT hr = obj->GetIDsOfNames(IID_NULL, names.data(), static_cast<UINT>(names.size()), LOCALE_USER_DEFAULT,
                                    ids.data());
    std::vector<VARIANT> vals;
    for (auto& a : args) vals.push_back(a.value);
    if (SUCCEEDED(hr)) {
        DISPPARAMS dp{};
        DISPID put = DISPID_PROPERTYPUT;
        dp.cArgs = static_cast<UINT>(vals.size());
        dp.rgvarg = vals.data();
        if (flags == DISPATCH_PROPERTYPUT) {
            dp.cNamedArgs = 1;
            dp.rgdispidNamedArgs = &put;
        } else {
            dp.cNamedArgs = dp.cArgs;
            dp.rgdispidNamedArgs = ids.data() + 1;
        }
        EXCEPINFO ei{};
        hr = obj->Invoke(ids[0], IID_NULL, LOCALE_USER_DEFAULT, flags, &dp, result, &ei, nullptr);
        if (hr == DISP_E_EXCEPTION && err && ei.bstrDescription) *err = ei.bstrDescription;
        SysFreeString(ei.bstrSource);
        SysFreeString(ei.bstrDescription);
        SysFreeString(ei.bstrHelpFile);
    }
    for (auto& v : vals) VariantClear(&v);
    return hr;
}

ComPtr<IDispatch> GetObj(IDispatch* obj, const wchar_t* member) {
    VARIANT r;
    ComPtr<IDispatch> out;
    if (SUCCEEDED(Invoke(obj, DISPATCH_PROPERTYGET, member, {}, &r)) && r.vt == VT_DISPATCH) out.Attach(r.pdispVal);
    else VariantClear(&r);
    return out;
}

long GetLong(IDispatch* obj, const wchar_t* member) {
    VARIANT r;
    long n = 0;
    if (SUCCEEDED(Invoke(obj, DISPATCH_PROPERTYGET, member, {}, &r)) &&
        SUCCEEDED(VariantChangeType(&r, &r, 0, VT_I4)))
        n = r.lVal;
    VariantClear(&r);
    return n;
}

ComPtr<IDispatch> CreateApp(const wchar_t* progId) {
    CLSID clsid;
    ComPtr<IDispatch> app;
    if (SUCCEEDED(CLSIDFromProgID(progId, &clsid)))
        CoCreateInstance(clsid, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(&app));
    return app;
}

// Fecha o app só se fomos nós que o abrimos (invisível e sem nada aberto).
void QuitIfIdle(IDispatch* app, const wchar_t* collection, bool word) {
    auto docs = GetObj(app, collection);
    if (GetLong(app, L"Visible") != 0 || (docs && GetLong(docs.Get(), L"Count") > 0)) return;
    VARIANT r;
    if (word) Invoke(app, DISPATCH_METHOD, L"Quit", {{L"SaveChanges", VInt(0)}}, &r);
    else Invoke(app, DISPATCH_METHOD, L"Quit", {}, &r);
    VariantClear(&r);
}

struct PdfWarning {
    std::wstring key;
    DWORD old = 0;
    bool had = false, set = false;
    void Suppress(IDispatch* app) {
        VARIANT v;
        if (FAILED(Invoke(app, DISPATCH_PROPERTYGET, L"Version", {}, &v)) || v.vt != VT_BSTR) {
            VariantClear(&v);
            return;
        }
        key = L"Software\\Microsoft\\Office\\" + std::wstring(v.bstrVal) + L"\\Word\\Options";
        VariantClear(&v);
        DWORD size = sizeof(old);
        had = RegGetValueW(HKEY_CURRENT_USER, key.c_str(), L"DisableConvertPdfWarning", RRF_RT_REG_DWORD, nullptr, &old,
                           &size) == ERROR_SUCCESS;
        DWORD one = 1;
        set = RegSetKeyValueW(HKEY_CURRENT_USER, key.c_str(), L"DisableConvertPdfWarning", REG_DWORD, &one,
                              sizeof(one)) == ERROR_SUCCESS;
    }
    void Restore() {
        if (!set) return;
        if (had) RegSetKeyValueW(HKEY_CURRENT_USER, key.c_str(), L"DisableConvertPdfWarning", REG_DWORD, &old, sizeof(old));
        else RegDeleteKeyValueW(HKEY_CURRENT_USER, key.c_str(), L"DisableConvertPdfWarning");
        set = false;
    }
};

bool OfficeConvert(Kind kind, const std::wstring& in, const std::wstring& target, const std::wstring& out,
                   std::wstring& err) {
    const wchar_t* progId = kind == kExcel ? L"Excel.Application" : kind == kSlides ? L"PowerPoint.Application"
                                                                                   : L"Word.Application";
    auto app = CreateApp(progId);
    if (!app) {
        err = kind == kExcel ? L"Precisa do Excel instalado" : kind == kSlides ? L"Precisa do PowerPoint instalado"
                                                                               : L"Precisa do Word instalado";
        return false;
    }
    VARIANT r, doc;
    VariantInit(&doc);
    PdfWarning pdfWarning;
    HRESULT hr = E_FAIL;
    std::wstring why;
    if (kind == kExcel) {
        Invoke(app.Get(), DISPATCH_PROPERTYPUT, L"DisplayAlerts", {{nullptr, VBool(false)}}, nullptr);
        auto books = GetObj(app.Get(), L"Workbooks");
        hr = Invoke(books.Get(), DISPATCH_METHOD, L"Open",
                    {{L"Filename", VStr(in)}, {L"UpdateLinks", VInt(0)}, {L"ReadOnly", VBool(true)},
                     {L"AddToMru", VBool(false)}},
                    &doc, &why);
        if (SUCCEEDED(hr) && doc.vt == VT_DISPATCH) {
            hr = Invoke(doc.pdispVal, DISPATCH_METHOD, L"ExportAsFixedFormat",
                        {{L"Type", VInt(0)}, {L"Filename", VStr(out)}, {L"Quality", VInt(0)},
                         {L"OpenAfterPublish", VBool(false)}},
                        &r, &why);
            VariantClear(&r);
            Invoke(doc.pdispVal, DISPATCH_METHOD, L"Close", {{L"SaveChanges", VBool(false)}}, &r);
            VariantClear(&r);
        }
        VariantClear(&doc);
        QuitIfIdle(app.Get(), L"Workbooks", false);
    } else if (kind == kSlides) {
        auto pres = GetObj(app.Get(), L"Presentations");
        hr = Invoke(pres.Get(), DISPATCH_METHOD, L"Open",
                    {{L"FileName", VStr(in)}, {L"ReadOnly", VInt(-1)}, {L"Untitled", VInt(0)}, {L"WithWindow", VInt(0)}},
                    &doc, &why);
        if (SUCCEEDED(hr) && doc.vt == VT_DISPATCH) {
            hr = Invoke(doc.pdispVal, DISPATCH_METHOD, L"SaveAs", {{L"FileName", VStr(out)}, {L"FileFormat", VInt(32)}},
                        &r, &why);
            VariantClear(&r);
            Invoke(doc.pdispVal, DISPATCH_METHOD, L"Close", {}, &r);
            VariantClear(&r);
        }
        VariantClear(&doc);
        QuitIfIdle(app.Get(), L"Presentations", false);
    } else {
        Invoke(app.Get(), DISPATCH_PROPERTYPUT, L"DisplayAlerts", {{nullptr, VInt(0)}}, nullptr);
        // Abrir um PDF mostra "o Word vai converter seu PDF…" mesmo invisível,
        // e espera um clique. A opção "não mostrar de novo" fica ligada só
        // durante a conversão; o valor de antes volta no fim.
        if (ExtOf(in) == L".pdf") pdfWarning.Suppress(app.Get());
        auto docs = GetObj(app.Get(), L"Documents");
        hr = Invoke(docs.Get(), DISPATCH_METHOD, L"Open",
                    {{L"FileName", VStr(in)}, {L"ConfirmConversions", VBool(false)}, {L"ReadOnly", VBool(true)},
                     {L"AddToRecentFiles", VBool(false)}, {L"Visible", VBool(false)}},
                    &doc, &why);
        if (SUCCEEDED(hr) && doc.vt == VT_DISPATCH) {
            if (target == L"pdf") {
                hr = Invoke(doc.pdispVal, DISPATCH_METHOD, L"ExportAsFixedFormat",
                            {{L"OutputFileName", VStr(out)}, {L"ExportFormat", VInt(17)},
                             {L"OpenAfterExport", VBool(false)}, {L"OptimizeFor", VInt(0)},
                             {L"CreateBookmarks", VInt(1)}},
                            &r, &why);
            } else if (target == L"docx") {
                hr = Invoke(doc.pdispVal, DISPATCH_METHOD, L"SaveAs2",
                            {{L"FileName", VStr(out)}, {L"FileFormat", VInt(16)}, {L"AddToRecentFiles", VBool(false)}},
                            &r, &why);
            } else {
                hr = Invoke(doc.pdispVal, DISPATCH_METHOD, L"SaveAs2",
                            {{L"FileName", VStr(out)}, {L"FileFormat", VInt(7)}, {L"Encoding", VInt(65001)},
                             {L"AddToRecentFiles", VBool(false)}},
                            &r, &why);
            }
            VariantClear(&r);
            Invoke(doc.pdispVal, DISPATCH_METHOD, L"Close", {{L"SaveChanges", VInt(0)}}, &r);
            VariantClear(&r);
        }
        VariantClear(&doc);
        QuitIfIdle(app.Get(), L"Documents", true);
        pdfWarning.Restore();
    }
    if (FAILED(hr) || !Exists(out)) {
        err = !why.empty() ? why : HrText(hr);
        return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// HTML/SVG -> PDF pelo Edge sem janela.

bool RemoveTree(const std::wstring& dir) {
    std::wstring from = dir + L'\0';
    SHFILEOPSTRUCTW op{};
    op.wFunc = FO_DELETE;
    op.pFrom = from.c_str();
    op.fFlags = FOF_NO_UI;
    return SHFileOperationW(&op) == 0;
}

bool HtmlToPdf(const std::wstring& in, const std::wstring& out, std::wstring& err) {
    std::wstring edge;
    for (auto base : {L"%ProgramFiles(x86)%", L"%ProgramFiles%"}) {
        wchar_t p[MAX_PATH];
        ExpandEnvironmentStringsW((std::wstring(base) + L"\\Microsoft\\Edge\\Application\\msedge.exe").c_str(), p,
                                  MAX_PATH);
        if (Exists(p)) {
            edge = p;
            break;
        }
    }
    if (edge.empty()) {
        err = L"Precisa do Microsoft Edge";
        return false;
    }
    wchar_t tmp[MAX_PATH];
    GetTempPathW(MAX_PATH, tmp);
    std::wstring profile = std::wstring(tmp) + L"lv-convert-edge-" + std::to_wstring(GetCurrentProcessId());
    wchar_t url[4096];
    DWORD urlLen = ARRAYSIZE(url);
    if (FAILED(UrlCreateFromPathW(in.c_str(), url, &urlLen, 0))) {
        err = L"Caminho inválido";
        return false;
    }
    std::wstring cmd = L"\"" + edge + L"\" --headless --disable-extensions --no-first-run --no-default-browser-check "
                       L"--no-pdf-header-footer --user-data-dir=\"" + profile + L"\" --print-to-pdf=\"" + out +
                       L"\" \"" + url + L"\"";
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(edge.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        err = HrText(HRESULT_FROM_WIN32(GetLastError()));
        return false;
    }
    for (int waited = 0; WaitForSingleObject(pi.hProcess, 100) == WAIT_TIMEOUT; waited += 100) {
        if (g.cancel || waited > 120000) {
            TerminateProcess(pi.hProcess, 1);
            break;
        }
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    Sleep(200);
    RemoveTree(profile);
    if (!Exists(out)) {
        err = L"O Edge não gerou o PDF";
        return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Áudio e vídeo: Media Foundation, API de transcodificação, transforms de
// hardware permitidos (decodificação e H.264 na GPU).

// Melhor tipo de saída do codificador (AAC ou MP3) para a taxa e os canais
// da fonte.
bool PickAudio(const GUID& subtype, UINT32 rate, UINT32 channels, ComPtr<IMFMediaType>& out, UINT32 maxBps = g_opt.audioBps) {
    ComPtr<IMFCollection> types;
    if (FAILED(MFTranscodeGetAudioOutputAvailableTypes(subtype, MFT_ENUM_FLAG_ALL & ~MFT_ENUM_FLAG_FIELDOFUSE, nullptr,
                                                       &types)))
        return false;
    DWORD n = 0;
    types->GetElementCount(&n);
    ComPtr<IMFMediaType> best;
    double bestScore = -1;
    const UINT32 wantCh = std::min<UINT32>(std::max<UINT32>(channels, 1), 2);
    for (DWORD i = 0; i < n; i++) {
        ComPtr<IUnknown> unk;
        ComPtr<IMFMediaType> t;
        if (FAILED(types->GetElement(i, &unk)) || FAILED(unk.As(&t))) continue;
        UINT32 r = MFGetAttributeUINT32(t.Get(), MF_MT_AUDIO_SAMPLES_PER_SECOND, 0);
        UINT32 c = MFGetAttributeUINT32(t.Get(), MF_MT_AUDIO_NUM_CHANNELS, 0);
        UINT32 bps = MFGetAttributeUINT32(t.Get(), MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 0);
        double fit = !maxBps ? double(bps) : bps <= maxBps ? double(bps) : -double(bps);
        double score = (r == rate ? 4 : r == 48000 ? 2 : r == 44100 ? 1 : 0) * 1e9 + (c == wantCh ? 1e8 : 0) + fit;
        if (score > bestScore) {
            bestScore = score;
            best = t;
        }
    }
    if (!best || FAILED(MFCreateMediaType(&out))) return false;
    return SUCCEEDED(best->CopyAllItems(out.Get()));
}

ComPtr<IMFMediaType> PcmType(UINT32 rate, UINT32 ch) {
    ComPtr<IMFMediaType> t;
    MFCreateMediaType(&t);
    t->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    t->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
    t->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, ch);
    t->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, rate);
    t->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
    t->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, ch * 2);
    t->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, rate * ch * 2);
    t->SetUINT32(MF_MT_ALL_SAMPLES_INDEPENDENT, TRUE);
    return t;
}

enum class Media { Ok, Fail, Retry };

// Leitor -> gravador. Com `hardware`, os dois compartilham um dispositivo
// D3D11: o vídeo é decodificado na GPU, fica em textura NV12 e vai direto para
// o codificador H.264 da placa (NVENC), sem passar pela CPU. Com `edit` (o
// "Cortar vídeo"): só os trechos, um após o outro; sem som; o giro a mais vai
// na marca do arquivo; o recorte é feito na GPU (GpuCrop) antes do codificador.
// Com `goal` ("Caber em 25 MB"): a taxa sai do tamanho e da duração, a resolução
// cai (720p, 480p, 360p) se a taxa não der para a imagem, e a NVENC usa VBR com
// pico (média = alvo).
struct SizeGoal {
    UINT64 bytes = 0;
    double squeeze = 1.0;  // A segunda tentativa, se passou do alvo: 85%.
    bool least = false;    // Sai: a taxa já é a menor que ainda mostra alguma coisa; tentar de novo não diminui.
};
// Menos que isso não é mais um vídeo (240p). Vídeo longo demais: passa do alvo, e o aviso diz.
constexpr double kLeastVideoBps = 80000;
UINT32 GoalAudioBps(const SizeGoal& goal, double seconds) {  // Em bytes/s, do codificador: 96 ou 128 kbps.
    const double all = seconds > 0 ? double(goal.bytes) * 8 * 0.96 / seconds : 0;
    return goal.bytes <= 12000000 || all < 600000 ? 12000u : 16000u;
}
Media Transcode(const std::wstring& in, const std::wstring& target, const std::wstring& out, bool hardware,
                size_t index, size_t total, std::wstring& err, const TrimEdit* edit = nullptr,
                SizeGoal* goal = nullptr) {
    const bool wantVideo = target == L"mp4";
    const Media soft = hardware ? Media::Retry : Media::Fail;
    HRESULT hr;
    ComPtr<ID3D11Device> device;
    ComPtr<IMFDXGIDeviceManager> manager;
    if (hardware && wantVideo) {
        UINT token = 0;
        const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
        ComPtr<ID3D10Multithread> mt;
        if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                     D3D11_CREATE_DEVICE_VIDEO_SUPPORT | D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, 2,
                                     D3D11_SDK_VERSION, &device, nullptr, nullptr)) ||
            FAILED(device.As(&mt)) || FAILED(MFCreateDXGIDeviceManager(&token, &manager)) ||
            FAILED(manager->ResetDevice(device.Get(), token))) {
            err = L"Sem dispositivo de vídeo da GPU";
            return Media::Retry;
        }
        mt->SetMultithreadProtected(TRUE);
    }
    ComPtr<IMFAttributes> ra;
    MFCreateAttributes(&ra, 3);
    ra->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, hardware);
    ra->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);
    if (manager) ra->SetUnknown(MF_SOURCE_READER_D3D_MANAGER, manager.Get());
    ComPtr<IMFSourceReader> reader;
    if (FAILED(hr = MFCreateSourceReaderFromURL(in.c_str(), ra.Get(), &reader))) {
        err = hr == MF_E_UNSUPPORTED_BYTESTREAM_TYPE || hr == MF_E_UNSUPPORTED_FORMAT ? L"O Windows não lê este formato"
                                                                                        : HrText(hr);
        return Media::Fail;
    }
    reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    constexpr DWORD kNone = 0xFFFFFFFF;
    DWORD vIdx = kNone, aIdx = kNone;
    ComPtr<IMFMediaType> vNative, aNative;
    for (DWORD i = 0; i < 64; i++) {
        ComPtr<IMFMediaType> nt;
        hr = reader->GetNativeMediaType(i, 0, &nt);
        if (hr == MF_E_INVALIDSTREAMNUMBER) break;
        if (FAILED(hr)) continue;
        GUID major{};
        nt->GetGUID(MF_MT_MAJOR_TYPE, &major);
        if (major == MFMediaType_Video && vIdx == kNone) vIdx = i, vNative = nt;
        if (major == MFMediaType_Audio && aIdx == kNone) aIdx = i, aNative = nt;
    }
    if (!wantVideo) vIdx = kNone;
    // HEVC de 10 bits (Main 10, comum em gravações de jogos e celulares): pedir NV12 de 8 bits ao
    // decodificador o faz decodificar na CPU (5 núcleos). Em P010, ele usa a GPU (6x mais rápido, 15x
    // menos CPU) e o gravador converte para 8 bits, também na GPU. Sem o processador avançado do leitor.
    bool tenBit = false;
    if (hardware && vIdx != kNone) {
        GUID sub{};
        vNative->GetGUID(MF_MT_SUBTYPE, &sub);
        tenBit = sub == MFVideoFormat_HEVC && MFGetAttributeUINT32(vNative.Get(), MF_MT_MPEG2_PROFILE, 0) == 2;
        if (tenBit) {
            ra->DeleteItem(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING);
            ComPtr<IMFSourceReader> plain;
            if (SUCCEEDED(MFCreateSourceReaderFromURL(in.c_str(), ra.Get(), &plain))) {
                reader = plain;
                reader->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
            } else {
                tenBit = false;
            }
        }
    }
    if (wantVideo && vIdx == kNone) {
        err = L"O arquivo não tem vídeo";
        return Media::Fail;
    }
    if (!wantVideo && aIdx == kNone) {
        err = L"O arquivo não tem áudio";
        return Media::Fail;
    }
    if (edit && edit->mute && wantVideo) aIdx = kNone;
    LONGLONG duration = 0;
    {
        PROPVARIANT v;
        PropVariantInit(&v);
        if (SUCCEEDED(reader->GetPresentationAttribute(static_cast<DWORD>(MF_SOURCE_READER_MEDIASOURCE), MF_PD_DURATION,
                                                       &v)) &&
            v.vt == VT_UI8)
            duration = static_cast<LONGLONG>(v.uhVal.QuadPart);
        PropVariantClear(&v);
    }

    ComPtr<IMFAttributes> wa;
    MFCreateAttributes(&wa, 4);
    wa->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, hardware);
    wa->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, TRUE);
    wa->SetGUID(MF_TRANSCODE_CONTAINERTYPE, target == L"mp3"   ? MFTranscodeContainerType_MP3
                                            : target == L"wav" ? MFTranscodeContainerType_WAVE
                                                               : MFTranscodeContainerType_MPEG4);
    if (manager) wa->SetUnknown(MF_SINK_WRITER_D3D_MANAGER, manager.Get());
    ComPtr<IMFSinkWriter> writer;
    if (FAILED(hr = MFCreateSinkWriterFromURL(out.c_str(), nullptr, wa.Get(), &writer))) {
        err = HrText(hr);
        return Media::Fail;
    }
    auto fail = [&](Media m, HRESULT why) {
        writer.Reset();
        reader.Reset();
        DeleteFileW(out.c_str());
        if (err.empty()) err = HrText(why);
        if (m == Media::Retry) Log(L"recodificar: a GPU falhou (%ls); de novo sem ela", err.c_str());
        return m;
    };
    DWORD wv = kNone, wau = kNone;
    // O recorte: na GPU (texturas do decodificador) ou, sem ela, na CPU.
    std::unique_ptr<GpuCrop> gpuCrop;
    RECT crop{};
    bool cropping = false;
    UINT32 frameH = 0;
    if (vIdx != kNone) {
        reader->SetStreamSelection(vIdx, TRUE);
        UINT32 w = 0, h = 0, fn = 30, fd = 1, pn = 1, pdn = 1;
        MFGetAttributeSize(vNative.Get(), MF_MT_FRAME_SIZE, &w, &h);
        UINT32 rotation = 0;
        vNative->GetUINT32(MF_MT_VIDEO_ROTATION, &rotation);
        const bool turned = rotation == 90 || rotation == 270;
        // 1088 linhas codificadas, 1080 visíveis: sai só a parte visível.
        MFVideoArea area{};
        UINT32 got = 0;
        if (SUCCEEDED(vNative->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, reinterpret_cast<UINT8*>(&area), sizeof(area),
                                       &got)) &&
            got == sizeof(area) && area.Area.cx > 0 && area.Area.cy > 0 && area.Area.cx <= LONG(w) &&
            area.Area.cy <= LONG(h)) {
            w = static_cast<UINT32>(area.Area.cx);
            h = static_cast<UINT32>(area.Area.cy);
        }
        MFGetAttributeRatio(vNative.Get(), MF_MT_FRAME_RATE, &fn, &fd);
        if (FAILED(MFGetAttributeRatio(vNative.Get(), MF_MT_PIXEL_ASPECT_RATIO, &pn, &pdn)) || !pn || !pdn) pn = pdn = 1;
        if (!fn || !fd) fn = 30, fd = 1;
        const UINT32 visW = w, visH = h;
        if (g_opt.videoHeight && h > g_opt.videoHeight) {
            w = static_cast<UINT32>(std::lround(double(w) * g_opt.videoHeight / h));
            h = g_opt.videoHeight;
        }
        // Caber num tamanho: a taxa do vídeo é o que sobra do áudio; com pouca taxa para a imagem (menos de
        // 0,06 bit por pixel por quadro), a resolução cai até 360p; com quase nenhuma, até 240p.
        double goalRate = 0;
        if (goal && goal->bytes && duration > 0) {
            const double sec = double(duration) / 1e7, fpsG = fd ? double(fn) / fd : 30.0;
            const double audioBits = aIdx != kNone ? GoalAudioBps(*goal, sec) * 8.0 : 0.0;
            goalRate = double(goal->bytes) * 8 * 0.96 * goal->squeeze / sec - audioBits;
            goal->least = goalRate <= kLeastVideoBps;
            goalRate = std::max(kLeastVideoBps, goalRate);
            const UINT32 baseW = w, baseH = h, baseShort = std::min(w, h);
            for (const UINT32 side : {1080u, 720u, 480u, 360u, 240u}) {
                const double perPixel = goalRate / (double(w) * h * fpsG);
                if (perPixel >= (std::min(w, h) > 360 ? 0.06 : 0.025) || std::min(w, h) <= 240) break;
                if (baseShort <= side) continue;
                const double k = double(side) / baseShort;
                w = std::max<UINT32>(2, UINT32(std::lround(baseW * k / 2)) * 2);
                h = std::max<UINT32>(2, UINT32(std::lround(baseH * k / 2)) * 2);
            }
            Log(L"tamanho: alvo %.1f MB em %.1f s: vídeo %.0f kbps, %ux%u (aperto %.2f)", goal->bytes / 1e6, sec,
                goalRate / 1000, w, h, goal->squeeze);
        }
        w &= ~1u;
        h &= ~1u;
        ComPtr<IMFMediaType> rt, cur, ot;
        MFCreateMediaType(&rt);
        rt->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        rt->SetGUID(MF_MT_SUBTYPE, tenBit ? MFVideoFormat_P010 : MFVideoFormat_NV12);
        UINT32 fw = w, fh = h, leftRot = rotation;  // O quadro que sai do leitor; o giro que ainda falta.
        if (tenBit) {
            UINT32 cw = 0, ch = 0;
            MFGetAttributeSize(vNative.Get(), MF_MT_FRAME_SIZE, &cw, &ch);
            MFSetAttributeSize(rt.Get(), MF_MT_FRAME_SIZE, cw, ch);  // Tamanho codificado; o recorte vai junto.
            // O espaço de cores da fonte (HDR10: BT.2020 + PQ), para o gravador converter para SDR BT.709.
            for (const GUID& key : {MF_MT_VIDEO_PRIMARIES, MF_MT_TRANSFER_FUNCTION, MF_MT_YUV_MATRIX,
                                    MF_MT_VIDEO_NOMINAL_RANGE}) {
                UINT32 v = 0;
                if (SUCCEEDED(vNative->GetUINT32(key, &v))) rt->SetUINT32(key, v);
            }
        } else {
            MFSetAttributeSize(rt.Get(), MF_MT_FRAME_SIZE, w, h);
        }
        MFSetAttributeRatio(rt.Get(), MF_MT_FRAME_RATE, fn, fd);
        MFSetAttributeRatio(rt.Get(), MF_MT_PIXEL_ASPECT_RATIO, pn, pdn);
        rt->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
        if (tenBit) {
            if (FAILED(hr = reader->SetCurrentMediaType(vIdx, nullptr, rt.Get())) ||
                FAILED(hr = reader->GetCurrentMediaType(vIdx, &cur)))
                return fail(soft, hr);
            MFGetAttributeSize(cur.Get(), MF_MT_FRAME_SIZE, &fw, &fh);
        } else {
            // Vídeo de celular (giro na marca do arquivo): o processador do leitor entrega o quadro já em pé
            // quando o tamanho pedido é o em pé; pedir o deitado dava faixas pretas e o giro duas vezes.
            if (!AskUpright(reader.Get(), vIdx, MFVideoFormat_NV12, turned ? h : w, turned ? w : h, rotation, rt.Get(), fw,
                            fh, leftRot, &cur))
                return fail(soft, MF_E_INVALIDMEDIATYPE);
        }
        frameH = fh;
        // O tamanho gravado: o do quadro (em pé, ou deitado se o giro ficou na marca), ou o do recorte.
        UINT32 ew = tenBit ? w : fw, eh = tenBit ? h : fh;
        if (edit && !edit->crop.Full()) {
            cropping = true;
            // O recorte vem na imagem em pé; se o quadro ainda está deitado, volta para o deitado.
            const NRect c = leftRot ? UnturnRect(edit->crop, leftRot) : edit->crop;
            if (tenBit) {
                crop = CropPixels(c, visW, visH);
                ew = std::max<UINT32>(2, UINT32(std::lround(double(crop.right - crop.left) * w / visW)) & ~1u);
                eh = std::max<UINT32>(2, UINT32(std::lround(double(crop.bottom - crop.top) * h / visH)) & ~1u);
            } else {
                crop = CropPixels(c, fw, fh);
                ew = UINT32(crop.right - crop.left);
                eh = UINT32(crop.bottom - crop.top);
            }
            ComPtr<IMFMediaType> cropped = CroppedType(cur.Get(), UINT32(crop.right - crop.left), UINT32(crop.bottom - crop.top));
            if (manager) {
                gpuCrop = std::make_unique<GpuCrop>();
                if (!gpuCrop->Init(manager.Get(), fw, fh, crop, cropped.Get())) {
                    err = L"Não deu para recortar na placa de vídeo";
                    return fail(soft, E_FAIL);
                }
            } else if (tenBit) {
                return fail(Media::Fail, E_FAIL);
            }
            cur = cropped;
            Log(L"recorte: %ld,%ld %ldx%ld de %ux%u, %ls", crop.left, crop.top, crop.right - crop.left,
                crop.bottom - crop.top, fw, fh, gpuCrop ? L"na GPU" : L"na CPU");
        }
        const double fps = double(fn) / fd;
        const UINT32 src = MFGetAttributeUINT32(vNative.Get(), MF_MT_AVG_BITRATE, 0);
        double rate = double(ew) * eh * fps * g_opt.videoFactor;
        if (src) rate = g_opt.videoKeepSource ? std::max(rate, double(src)) : std::min(rate, double(src));
        rate = std::clamp(rate, g_opt.videoKeepSource ? 2e6 : 5e5, 120e6);
        // Num tamanho: a taxa calculada, sem passar de uma qualidade já muito alta (vídeos curtos).
        if (goalRate > 0) rate = std::min(goalRate, std::max(double(ew) * eh * fps * 0.2, 1e6));
        MFCreateMediaType(&ot);
        ot->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        ot->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264);
        MFSetAttributeSize(ot.Get(), MF_MT_FRAME_SIZE, ew, eh);
        MFSetAttributeRatio(ot.Get(), MF_MT_FRAME_RATE, fn, fd);
        MFSetAttributeRatio(ot.Get(), MF_MT_PIXEL_ASPECT_RATIO, pn, pdn);
        ot->SetUINT32(MF_MT_AVG_BITRATE, static_cast<UINT32>(rate));
        ot->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
        ot->SetUINT32(MF_MT_MPEG2_PROFILE, eAVEncH264VProfile_High);
        ot->SetUINT32(MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709);
        ot->SetUINT32(MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709);
        ot->SetUINT32(MF_MT_YUV_MATRIX, MFVideoTransferMatrix_BT709);
        ot->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235);
        // O giro que o leitor não aplicou, mais o pedido no "Cortar vídeo", fica na marca do arquivo.
        const UINT32 outRot = (leftRot + (edit ? edit->rotate : 0)) % 360;
        if (outRot) ot->SetUINT32(MF_MT_VIDEO_ROTATION, outRot);
        if (FAILED(hr = writer->AddStream(ot.Get(), &wv)) ||
            FAILED(hr = writer->SetInputMediaType(wv, cur.Get(), nullptr)))
            return fail(soft, hr);
        if (goalRate > 0) {
            // VBR com pico: a média fica no alvo (o tamanho), os picos até 1,5x (cenas difíceis).
            ComPtr<ICodecAPI> api;
            static const GUID kCodecApi = {0x901db4c7, 0x31ce, 0x41a2, {0x85, 0xdc, 0x8f, 0xa0, 0xbf, 0x41, 0xb8, 0xda}};
            if (SUCCEEDED(writer->GetServiceForStream(wv, GUID_NULL, kCodecApi, reinterpret_cast<void**>(api.GetAddressOf())))) {
                VARIANT v;
                VariantInit(&v);
                v.vt = VT_UI4;
                v.ulVal = eAVEncCommonRateControlMode_PeakConstrainedVBR;
                const HRESULT h1 = api->SetValue(&CODECAPI_AVEncCommonRateControlMode, &v);
                v.ulVal = static_cast<ULONG>(rate);
                api->SetValue(&CODECAPI_AVEncCommonMeanBitRate, &v);
                v.ulVal = static_cast<ULONG>(rate * 1.5);
                api->SetValue(&CODECAPI_AVEncCommonMaxBitRate, &v);
                Log(L"tamanho: VBR com pico %ls", SUCCEEDED(h1) ? L"ligado" : L"recusado (fica o padrão)");
            }
        }
        Log(L"vídeo %ux%u %.3f fps, %u bps (fonte %u), giro %u (fonte %u), gpu=%d%ls", ew, eh, fps,
            static_cast<UINT32>(rate), src, outRot, rotation, hardware, tenBit ? L", HEVC 10 bits decodificado na GPU" : L"");
    }
    if (aIdx != kNone) {
        reader->SetStreamSelection(aIdx, TRUE);
        UINT32 rate = MFGetAttributeUINT32(aNative.Get(), MF_MT_AUDIO_SAMPLES_PER_SECOND, 48000);
        UINT32 ch = std::min<UINT32>(std::max<UINT32>(MFGetAttributeUINT32(aNative.Get(), MF_MT_AUDIO_NUM_CHANNELS, 2), 1), 2);
        ComPtr<IMFMediaType> ot;
        if (target == L"wav") {
            ot = PcmType(rate, ch);
        } else if (!PickAudio(target == L"mp3" ? MFAudioFormat_MP3 : MFAudioFormat_AAC, rate, ch, ot,
                              goal && goal->bytes ? GoalAudioBps(*goal, double(duration) / 1e7) : g_opt.audioBps)) {
            err = L"Codificador de áudio indisponível";
            return fail(Media::Fail, E_FAIL);
        }
        UINT32 orate = MFGetAttributeUINT32(ot.Get(), MF_MT_AUDIO_SAMPLES_PER_SECOND, rate);
        UINT32 och = MFGetAttributeUINT32(ot.Get(), MF_MT_AUDIO_NUM_CHANNELS, ch);
        ComPtr<IMFMediaType> pcm = PcmType(orate, och), cur;
        if (FAILED(hr = reader->SetCurrentMediaType(aIdx, nullptr, pcm.Get())) ||
            FAILED(hr = reader->GetCurrentMediaType(aIdx, &cur)) || FAILED(hr = writer->AddStream(ot.Get(), &wau)) ||
            FAILED(hr = writer->SetInputMediaType(wau, cur.Get(), nullptr)))
            return fail(Media::Fail, hr);
        Log(L"áudio %u Hz %u ch -> %u Hz %u ch, %u B/s", rate, ch, orate, och,
            MFGetAttributeUINT32(ot.Get(), MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 0));
    }
    if (FAILED(hr = writer->BeginWriting())) {
        err = L"começar a gravar: " + HrText(hr);
        return fail(soft, hr);
    }
    // "Cortar vídeo" recodificando: só os trechos, com o começo exato, um logo após o outro.
    const bool trimming = edit && !edit->ranges.empty();
    size_t ri = 0;
    LONGLONG offset = 0;
    auto startRange = [&] {
        if (vIdx != kNone) reader->SetStreamSelection(vIdx, TRUE);
        if (aIdx != kNone) reader->SetStreamSelection(aIdx, TRUE);
        Seek(reader.Get(), edit->ranges[ri].first);
    };
    if (trimming) {
        duration = edit->Span();
        startRange();
    }
    bool vEnd = wv == kNone, aEnd = wau == kNone;
    for (;;) {
        if (vEnd && aEnd) {
            if (!trimming || ri + 1 >= edit->ranges.size()) break;
            offset += edit->ranges[ri].second - edit->ranges[ri].first;
            ri++;
            vEnd = wv == kNone;
            aEnd = wau == kNone;
            startRange();
            continue;
        }
        if (g.cancel) return fail(Media::Fail, E_ABORT);
        DWORD si = 0, flags = 0;
        LONGLONG ts = 0;
        ComPtr<IMFSample> sample;
        if (FAILED(hr = reader->ReadSample(static_cast<DWORD>(MF_SOURCE_READER_ANY_STREAM), 0, &si, &flags, &ts, &sample)))
            return fail(soft, hr);
        const bool isVideo = si == vIdx;
        const DWORD ws = isVideo ? wv : wau;
        if (flags & MF_SOURCE_READERF_ERROR) return fail(soft, E_FAIL);
        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) {
            (isVideo ? vEnd : aEnd) = true;
            continue;
        }
        if (trimming) {
            const auto [a, b] = edit->ranges[ri];
            if (ts >= b) {
                (isVideo ? vEnd : aEnd) = true;
                reader->SetStreamSelection(si, FALSE);
                continue;
            }
            if (ts < a) continue;
            ts = ts - a + offset;
            if (sample) sample->SetSampleTime(ts);
        }
        if (flags & MF_SOURCE_READERF_STREAMTICK) writer->SendStreamTick(ws, ts);
        if (sample && isVideo && cropping) {
            ComPtr<IMFSample> cut;
            if (!gpuCrop || !gpuCrop->Run(sample.Get(), cut, hr)) hr = CpuCropNv12(sample.Get(), crop, frameH, cut);
            if (FAILED(hr) || !cut) {
                err = std::wstring(L"recorte: ") + HrText(FAILED(hr) ? hr : E_FAIL);
                return fail(soft, FAILED(hr) ? hr : E_FAIL);
            }
            if (MFGetAttributeUINT32(sample.Get(), MFSampleExtension_CleanPoint, 0)) cut->SetUINT32(MFSampleExtension_CleanPoint, 1);
            sample = cut;
        }
        if (sample && FAILED(hr = writer->WriteSample(ws, sample.Get()))) {
            if (err.empty()) err = (isVideo ? L"gravar vídeo: " : L"gravar áudio: ") + HrText(hr);
            return fail(soft, hr);
        }
        if (duration > 0)
            g.progress = (double(index) + std::clamp(double(ts) / double(duration), 0.0, 1.0)) / double(total);
    }
    if (FAILED(hr = writer->Finalize())) return fail(soft, hr);
    return Media::Ok;
}

////////////////////////////////////////////////////////////////////////////////
// Mostra o resultado nas janelas do Explorer já abertas na pasta (e na área
// de trabalho): seleciona os arquivos novos, sem abrir nada.

ComPtr<IShellFolderViewDual> ViewOf(IDispatch* window, bool desktop) {
    ComPtr<IShellFolderViewDual> view;
    if (desktop) {
        ComPtr<IServiceProvider> sp;
        ComPtr<IShellBrowser> browser;
        ComPtr<IShellView> sv;
        ComPtr<IDispatch> disp;
        if (SUCCEEDED(window->QueryInterface(IID_PPV_ARGS(&sp))) &&
            SUCCEEDED(sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser))) &&
            SUCCEEDED(browser->QueryActiveShellView(&sv)) &&
            SUCCEEDED(sv->GetItemObject(SVGIO_BACKGROUND, IID_PPV_ARGS(&disp))))
            disp.As(&view);
        return view;
    }
    ComPtr<IWebBrowserApp> app;
    ComPtr<IDispatch> doc;
    if (SUCCEEDED(window->QueryInterface(IID_PPV_ARGS(&app))) && SUCCEEDED(app->get_Document(&doc)) && doc)
        doc.As(&view);
    return view;
}

std::wstring FolderPathOf(IShellFolderViewDual* view, ComPtr<Folder>& folder) {
    ComPtr<Folder2> f2;
    ComPtr<FolderItem> self;
    BSTR path = nullptr;
    std::wstring out;
    if (SUCCEEDED(view->get_Folder(&folder)) && folder && SUCCEEDED(folder.As(&f2)) &&
        SUCCEEDED(f2->get_Self(&self)) && self && SUCCEEDED(self->get_Path(&path)) && path)
        out = path;
    SysFreeString(path);
    return out;
}

void SelectInOpenWindows(const std::vector<std::wstring>& items) {
    if (items.empty()) return;
    const std::wstring dir = Lower(DirOf(items[0]));
    ComPtr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&windows)))) return;
    std::vector<std::pair<ComPtr<IShellFolderViewDual>, ComPtr<Folder>>> views;
    auto consider = [&](ComPtr<IShellFolderViewDual> view) {
        if (!view) return;
        ComPtr<Folder> folder;
        if (Lower(FolderPathOf(view.Get(), folder)) == dir) views.push_back({view, folder});
    };
    {
        VARIANT loc, empty;
        VariantInit(&loc);
        VariantInit(&empty);
        loc.vt = VT_I4;
        loc.lVal = CSIDL_DESKTOP;
        long hwnd = 0;
        ComPtr<IDispatch> disp;
        if (windows->FindWindowSW(&loc, &empty, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, &disp) == S_OK && disp)
            consider(ViewOf(disp.Get(), true));
    }
    long count = 0;
    windows->get_Count(&count);
    for (long i = 0; i < count; i++) {
        VARIANT at;
        VariantInit(&at);
        at.vt = VT_I4;
        at.lVal = i;
        ComPtr<IDispatch> disp;
        if (SUCCEEDED(windows->Item(at, &disp)) && disp) consider(ViewOf(disp.Get(), false));
    }
    for (auto& [view, folder] : views) {
        bool first = true;
        for (const auto& item : items) {
            // O Explorer pode ainda não ter visto o arquivo novo.
            for (int attempt = 0; attempt < 12; attempt++) {
                ComPtr<FolderItem> fi;
                BSTR name = SysAllocString(NameOf(item).c_str());
                HRESULT hr = folder->ParseName(name, &fi);
                SysFreeString(name);
                if (SUCCEEDED(hr) && fi) {
                    VARIANT v;
                    VariantInit(&v);
                    v.vt = VT_DISPATCH;
                    v.pdispVal = fi.Get();
                    int flags = SVSI_SELECT | (first ? SVSI_DESELECTOTHERS | SVSI_ENSUREVISIBLE | SVSI_FOCUSED : 0);
                    view->SelectItem(&v, flags);
                    first = false;
                    break;
                }
                Sleep(120);
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// O trabalho.

////////////////////////////////////////////////////////////////////////////////
// Formatos extras: imagem reduzida, PDF compacto, GIF de vídeo, extrair e compactar.

// "Reduzir para 1920 px": o mesmo formato (JPG para os que o Windows não grava), lado maior limitado.
bool FitImage(Gpu& gpu, const std::wstring& in, int maxSide, std::vector<std::wstring>& select, std::wstring& err) {
    if (!gpu.InitWic()) {
        err = L"WIC indisponível";
        return false;
    }
    Source s;
    if (!LoadImageFile(gpu, in, s, err)) return false;
    const std::wstring e = ExtOf(in);
    GUID c = GUID_ContainerFormatJpeg;
    std::wstring ext = L".jpg";
    if (e == L".png" || e == L".gif" || e == L".ico" || e == L".webp") c = GUID_ContainerFormatPng, ext = L".png";
    else if (e == L".bmp" || e == L".dib") c = GUID_ContainerFormatBmp, ext = L".bmp";
    else if (e == L".tif" || e == L".tiff") c = GUID_ContainerFormatTiff, ext = L".tiff";
    else if (e == L".heic" || e == L".heif") c = GUID_ContainerFormatHeif, ext = L".heic";
    // Já cabe e o formato é o mesmo: gravar de novo só perderia qualidade.
    if (int(std::max(s.ow(), s.oh())) <= maxSide && (ext == e || (ext == L".jpg" && e == L".jpeg") || (ext == L".tiff" && e == L".tif"))) {
        err = L"A imagem já tem até " + std::to_wstring(maxSide) + L" px";
        return false;
    }
    const int keep = g_opt.maxSide;
    g_opt.maxSide = maxSide;
    UINT ow, oh;
    FitMax(s.ow(), s.oh(), ow, oh);
    g_opt.maxSide = keep;
    const bool alpha = c == GUID_ContainerFormatPng || c == GUID_ContainerFormatTiff;
    Pixels px;
    if (!RenderSource(gpu, s, ow, oh, D2D1::RectF(0, 0, float(ow), float(oh)), !alpha, px, err)) return false;
    const std::wstring out = Unique(OutDir(in), StemOf(in) + L" (" + std::to_wstring(maxSide) + L" px)", ext);
    if (!EncodeToFile(gpu, px, c, out, alpha && px.HasAlpha(), err)) return false;
    select.push_back(out);
    return true;
}

// PDF compacto: cada página vira JPEG a 150 DPI. Ótimo para PDFs escaneados ou cheios de fotos; o texto
// deixa de ser selecionável. Se não ficar menor, o original basta e nada é gravado.
bool PdfCompress(Gpu& gpu, const std::wstring& in, size_t index, size_t total, std::vector<std::wstring>& select,
                 std::wstring& err) {
    using namespace winrt::Windows::Data::Pdf;
    using namespace winrt::Windows::Storage;
    PdfDocument doc{nullptr};
    try {
        doc = PdfDocument::LoadFromFileAsync(StorageFile::GetFileFromPathAsync(winrt::hstring(in)).get()).get();
    } catch (winrt::hresult_error const& e) {
        err = e.code() == HRESULT_FROM_WIN32(ERROR_WRONG_PASSWORD) ? L"PDF protegido por senha"
                                                                    : std::wstring(e.message());
        return false;
    }
    static HMODULE lib = LoadLibraryW(L"Windows.Data.Pdf.dll");
    auto create = lib ? reinterpret_cast<PdfCreateRendererFn>(GetProcAddress(lib, "PdfCreateRenderer")) : nullptr;
    ComPtr<IDXGIDevice> dxgi;
    ComPtr<IPdfRendererNative> renderer;
    if (!create || FAILED(gpu.d3d.As(&dxgi)) || FAILED(create(dxgi.Get(), &renderer)) || !gpu.InitWic()) {
        err = L"Renderizador de PDF indisponível";
        return false;
    }
    const UINT pages = doc.PageCount();
    PdfOut pdf;
    const int catalog = pdf.New(), pagesId = pdf.New();
    std::vector<int> kids;
    const float keepQ = g_opt.jpgQuality;
    g_opt.jpgQuality = 0.78f;
    struct Restore {
        float q;
        ~Restore() { g_opt.jpgQuality = q; }
    } restore{keepQ};
    for (UINT i = 0; i < pages; i++) {
        if (g.cancel) return false;
        SetText(L"", NameOf(in) + L" · página " + std::to_wstring(i + 1) + L" de " + std::to_wstring(pages));
        auto page = doc.GetPage(i);
        const auto size = page.Size();  // DIPs.
        const double k = 150.0 / 96.0;
        const UINT w = std::max(1u, UINT(std::lround(size.Width * k))), h = std::max(1u, UINT(std::lround(size.Height * k)));
        auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
                                             D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
                                             96, 96);
        ComPtr<ID2D1Bitmap1> bmp;
        HRESULT hr = gpu.dc->CreateBitmap(D2D1::SizeU(w, h), nullptr, 0, props, &bmp);
        if (FAILED(hr)) {
            err = HrText(hr);
            return false;
        }
        PdfRenderParams params{};
        params.DestinationWidth = w;
        params.DestinationHeight = h;
        params.BackgroundColor = D2D1::ColorF(1, 1, 1, 1);
        params.IgnoreHighContrast = TRUE;
        gpu.dc->SetTarget(bmp.Get());
        gpu.dc->BeginDraw();
        gpu.dc->Clear(D2D1::ColorF(1, 1, 1, 1));
        hr = renderer->RenderPageToDeviceContext(reinterpret_cast<::IUnknown*>(winrt::get_abi(page)), gpu.dc.Get(),
                                                 &params);
        const HRESULT end = gpu.dc->EndDraw();
        gpu.dc->SetTarget(nullptr);
        Pixels px;
        std::string jpg;
        if (FAILED(hr) || FAILED(end) || !ReadBack(gpu, bmp.Get(), px) ||
            !EncodeToMemory(gpu, px, GUID_ContainerFormatJpeg, false, jpg, err)) {
            if (err.empty()) err = HrText(FAILED(hr) ? hr : end);
            return false;
        }
        const double pw = size.Width * 72.0 / 96.0, ph = size.Height * 72.0 / 96.0;
        const int img = pdf.New(), content = pdf.New(), pg = pdf.New();
        pdf.Stream(img, "/Type /XObject /Subtype /Image /Width " + std::to_string(w) + " /Height " + std::to_string(h) +
                            " /ColorSpace /DeviceRGB /BitsPerComponent 8 /Filter /DCTDecode",
                   jpg);
        pdf.Stream(content, "", "q " + Num(pw) + " 0 0 " + Num(ph) + " 0 0 cm /Im0 Do Q");
        pdf.Obj(pg, "<< /Type /Page /Parent " + std::to_string(pagesId) + " 0 R /MediaBox [0 0 " + Num(pw) + " " +
                        Num(ph) + "] /Resources << /XObject << /Im0 " + std::to_string(img) + " 0 R >> >> /Contents " +
                        std::to_string(content) + " 0 R >>");
        kids.push_back(pg);
        g.progress = (double(index) + double(i + 1) / pages) / double(total);
    }
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    GetFileAttributesExW(in.c_str(), GetFileExInfoStandard, &fa);
    const ULONGLONG before = (ULONGLONG(fa.nFileSizeHigh) << 32) | fa.nFileSizeLow;
    std::string list;
    for (int kid : kids) list += std::to_string(kid) + " 0 R ";
    pdf.Obj(pagesId, "<< /Type /Pages /Kids [ " + list + "] /Count " + std::to_string(kids.size()) + " >>");
    pdf.Obj(catalog, "<< /Type /Catalog /Pages " + std::to_string(pagesId) + " 0 R >>");
    pdf.Finish(catalog);
    if (before && pdf.b.size() >= before * 95 / 100) {
        err = L"O PDF já está compacto";
        return false;
    }
    const std::wstring out = Unique(OutDir(in), StemOf(in) + L" (compacto)", L".pdf");
    if (!WriteAll(out, pdf.b.data(), pdf.b.size())) {
        err = L"Não deu para gravar o PDF";
        return false;
    }
    Log(L"pdf compacto: %llu -> %zu bytes", before, pdf.b.size());
    select.push_back(out);
    return true;
}

// GIF: 12 quadros por segundo, até 640 px no lado maior, paleta própria por quadro. Sem `edit`, os
// primeiros 10 s; com ele (o cartão de corte em modo GIF), o trecho escolhido (até 30 s), recortado e girado.
bool VideoToGif(Gpu& gpu, const std::wstring& in, const std::wstring& out, size_t index, size_t total,
                std::wstring& err, const TrimEdit* edit = nullptr) {
    if (!gpu.InitWic()) {
        err = L"WIC indisponível";
        return false;
    }
    MediaInfo mi;
    if (!ProbeMedia(in, mi) || !mi.video) {
        err = L"O Windows não lê este vídeo";
        return false;
    }
    if (!mi.w || !mi.h) {
        err = L"Tamanho de vídeo desconhecido";
        return false;
    }
    const NRect crop = edit ? edit->crop : NRect{};
    const UINT32 userRot = edit ? edit->rotate : 0;
    // O tamanho final (em pé, recortado, girado) cabe em 640 px; o quadro é pedido nessa escala.
    const double bw = mi.DispW(), bh = mi.DispH();
    double cw = crop.w * bw, ch = crop.h * bh;
    if (userRot == 90 || userRot == 270) std::swap(cw, ch);
    const double k = std::min({1.0, 640.0 / cw, 640.0 / ch});
    UINT32 fw = 0, fh = 0, rot = 0;
    ComPtr<IMFSourceReader> reader =
        OpenFrameReader(in, std::max<UINT32>(2, UINT32(bw * k) & ~1u), std::max<UINT32>(2, UINT32(bh * k) & ~1u), mi.rotation,
                        nullptr, fw, fh, rot);
    if (!reader) {
        err = L"O Windows não lê este vídeo";
        return false;
    }
    // O quadro ainda deitado (o processador não girou): o recorte volta para o deitado e o giro todo é aqui.
    const RECT cr = CropPixels(rot ? UnturnRect(crop, rot) : crop, fw, fh);
    const WICRect wr{cr.left, cr.top, cr.right - cr.left, cr.bottom - cr.top};
    const UINT32 turnDeg = (rot + userRot) % 360;
    const WICBitmapTransformOptions turnOpt = turnDeg == 90    ? WICBitmapTransformRotate90
                                              : turnDeg == 180 ? WICBitmapTransformRotate180
                                              : turnDeg == 270 ? WICBitmapTransformRotate270
                                                               : WICBitmapTransformRotate0;
    const UINT32 ow = turnDeg % 180 ? UINT32(wr.Height) : UINT32(wr.Width), oh = turnDeg % 180 ? UINT32(wr.Width) : UINT32(wr.Height);
    LONGLONG from = 0, until = 10LL * 10000000;
    if (edit && !edit->ranges.empty()) {
        from = edit->ranges[0].first;
        until = std::min(edit->ranges[0].second, from + 30LL * 10000000);
    }
    if (from > 0) Seek(reader.Get(), from);
    const DWORD vs = static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
    HRESULT hr;
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> enc;
    if (FAILED(hr = gpu.wic->CreateStream(&stream)) || FAILED(hr = stream->InitializeFromFilename(out.c_str(), GENERIC_WRITE)) ||
        FAILED(hr = gpu.wic->CreateEncoder(GUID_ContainerFormatGif, nullptr, &enc)) ||
        FAILED(hr = enc->Initialize(stream.Get(), WICBitmapEncoderNoCache))) {
        err = HrText(hr);
        return false;
    }
    {
        // Repetir para sempre (extensão NETSCAPE2.0).
        ComPtr<IWICMetadataQueryWriter> meta;
        if (SUCCEEDED(enc->GetMetadataQueryWriter(&meta))) {
            PROPVARIANT v;
            PropVariantInit(&v);
            static UCHAR app[] = "NETSCAPE2.0";
            v.vt = VT_UI1 | VT_VECTOR;
            v.caub.cElems = 11;
            v.caub.pElems = app;
            meta->SetMetadataByName(L"/appext/Application", &v);
            static UCHAR loop[] = {3, 1, 0, 0, 0};
            v.caub.cElems = 5;
            v.caub.pElems = loop;
            meta->SetMetadataByName(L"/appext/Data", &v);
        }
    }
    // Até ~12 quadros por segundo. Cada quadro fica o tempo que ficou no vídeo (gravação de tela tem quadros irregulares;
    // com o tempo fixo, saía acelerado): ele só é gravado quando o próximo chega e diz até quando.
    constexpr LONGLONG kStep = 10000000 / 12;
    LONGLONG next = from, shownAt = from, lastEnd = from;
    int frames = 0;
    std::vector<BYTE> pix, incoming;
    auto fail = [&](HRESULT why) {
        enc.Reset();
        stream.Reset();
        DeleteFileW(out.c_str());
        if (err.empty()) err = HrText(why);
        return false;
    };
    auto write = [&](LONGLONG to) -> HRESULT {  // O quadro guardado em `pix`, de shownAt até `to`.
        auto cs = [&](LONGLONG t) { return (t - from + 50000) / 100000; };
        const USHORT delay = USHORT(std::clamp<LONGLONG>(cs(to) - cs(shownAt), 2, 65535));
        ComPtr<IWICBitmap> bmp;
        ComPtr<IWICBitmapClipper> clip;
        ComPtr<IWICBitmapFlipRotator> turn;
        ComPtr<IWICPalette> pal;
        ComPtr<IWICFormatConverter> conv;
        ComPtr<IWICBitmapFrameEncode> frame;
        WICPixelFormatGUID pf = GUID_WICPixelFormat8bppIndexed;
        if (FAILED(hr = gpu.wic->CreateBitmapFromMemory(fw, fh, GUID_WICPixelFormat32bppBGR, fw * 4, UINT(pix.size()),
                                                        pix.data(), &bmp)) ||
            FAILED(hr = gpu.wic->CreateBitmapClipper(&clip)) || FAILED(hr = clip->Initialize(bmp.Get(), &wr)) ||
            FAILED(hr = gpu.wic->CreateBitmapFlipRotator(&turn)) || FAILED(hr = turn->Initialize(clip.Get(), turnOpt)) ||
            FAILED(hr = gpu.wic->CreatePalette(&pal)) || FAILED(hr = pal->InitializeFromBitmap(turn.Get(), 256, FALSE)) ||
            FAILED(hr = gpu.wic->CreateFormatConverter(&conv)) ||
            FAILED(hr = conv->Initialize(turn.Get(), pf, WICBitmapDitherTypeErrorDiffusion, pal.Get(), 0,
                                         WICBitmapPaletteTypeCustom)) ||
            FAILED(hr = enc->CreateNewFrame(&frame, nullptr)) || FAILED(hr = frame->Initialize(nullptr)) ||
            FAILED(hr = frame->SetSize(ow, oh)) || FAILED(hr = frame->SetPixelFormat(&pf)) ||
            FAILED(hr = frame->SetPalette(pal.Get())))
            return hr;
        ComPtr<IWICMetadataQueryWriter> meta;
        if (SUCCEEDED(frame->GetMetadataQueryWriter(&meta))) {
            PROPVARIANT v;
            PropVariantInit(&v);
            v.vt = VT_UI2;
            v.uiVal = delay;  // Em 1/100 s.
            meta->SetMetadataByName(L"/grctlext/Delay", &v);
        }
        if (FAILED(hr = frame->WriteSource(conv.Get(), nullptr)) || FAILED(hr = frame->Commit())) return hr;
        frames++;
        return S_OK;
    };
    for (;;) {
        if (g.cancel) return fail(E_ABORT);
        DWORD si = 0, flags = 0;
        LONGLONG ts = 0, dur = 0;
        ComPtr<IMFSample> sample;
        if (FAILED(hr = reader->ReadSample(vs, 0, &si, &flags, &ts, &sample))) return fail(hr);
        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) break;
        if (ts >= until) {
            lastEnd = until;
            break;
        }
        if (!sample) continue;
        sample->GetSampleDuration(&dur);
        lastEnd = std::min(until, ts + std::max<LONGLONG>(dur, 0));
        if (ts < next || !CopyFrame(sample.Get(), fw, fh, incoming)) continue;
        next += kStep;
        if (next <= ts) next = ts + kStep;
        if (!pix.empty()) {
            if (FAILED(hr = write(ts))) return fail(hr);
            shownAt = ts;
        } else if (from <= 0) {
            shownAt = ts;  // O vídeo todo: o primeiro quadro pode não estar no tempo zero.
        }
        pix.swap(incoming);
        g.progress = (double(index) + std::clamp(double(ts - from) / double(until - from), 0.0, 1.0)) / double(total);
    }
    if (!pix.empty() && FAILED(hr = write(std::max(lastEnd, shownAt)))) return fail(hr);
    if (!frames) {
        err = L"Nenhum quadro lido";
        return fail(E_FAIL);
    }
    if (FAILED(hr = enc->Commit())) return fail(hr);
    Log(L"gif: %d quadros %ux%u (giro %u, recorte %d), %.1f a %.1f s", frames, ow, oh, turnDeg, !crop.Full(), from / 1e7,
        until / 1e7);
    return true;
}

// Reserva do archive.inc (archiveint.dll): tar.exe (bsdtar, já vem no Windows) lê .zip, .7z, .rar, .tar.*, .cab e .iso, e grava .zip. O progresso
// vem da lista de itens que ele escreve (-v), comparada ao total.
bool RunTar(const std::wstring& args, const std::wstring& cwd, size_t expected, size_t index, size_t total,
            std::vector<std::string>* listing, std::wstring& err) {
    wchar_t exe[MAX_PATH];
    GetSystemDirectoryW(exe, MAX_PATH);
    wcscat_s(exe, L"\\tar.exe");
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) {
        err = L"Não deu para abrir o tar";
        return false;
    }
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = si.hStdError = wr;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    PROCESS_INFORMATION pi{};
    std::wstring cmd = L"\"" + std::wstring(exe) + L"\" " + args;
    const BOOL ok = CreateProcessW(exe, cmd.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr,
                                   cwd.empty() ? nullptr : cwd.c_str(), &si, &pi);
    CloseHandle(wr);
    if (!ok) {
        CloseHandle(rd);
        err = L"tar.exe não encontrado";
        return false;
    }
    CloseHandle(pi.hThread);
    std::string pending, lastLine;
    size_t lines = 0;
    char buf[4096];
    DWORD n = 0;
    while (ReadFile(rd, buf, sizeof(buf), &n, nullptr) && n) {
        if (g.cancel) {
            TerminateProcess(pi.hProcess, 1);
            break;
        }
        pending.append(buf, n);
        for (size_t nl; (nl = pending.find('\n')) != std::string::npos;) {
            std::string line = pending.substr(0, nl);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            pending.erase(0, nl + 1);
            if (line.empty()) continue;
            lines++;
            lastLine = line;
            if (listing) listing->push_back(line);
            if (expected) g.progress = (double(index) + std::min(1.0, double(lines) / double(expected))) / double(total);
        }
    }
    CloseHandle(rd);
    WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hProcess);
    if (g.cancel) return false;
    if (code != 0) {
        err = L"O tar recusou o arquivo";
        if (!lastLine.empty()) {
            int len = MultiByteToWideChar(CP_OEMCP, 0, lastLine.data(), int(lastLine.size()), nullptr, 0);
            std::wstring w(len, L'\0');
            MultiByteToWideChar(CP_OEMCP, 0, lastLine.data(), int(lastLine.size()), w.data(), len);
            err += L": " + w;
        }
        return false;
    }
    return true;
}

#include "tools/archive.inc"

// "Extrair aqui": numa pasta com o nome do arquivo; se dentro houver uma pasta só, ela sobe no lugar.
bool Unzip(const std::wstring& in, size_t index, size_t total, std::vector<std::wstring>& select, std::wstring& err) {
    const ArcLib& lib = ArcLib::Get();
    std::vector<std::string> entries;
    if (!lib.ok && !RunTar(L"-tf \"" + in + L"\"", L"", 0, index, total, &entries, err)) return false;
    std::wstring stem = StemOf(in);
    if (Lower(ExtOf(stem)) == L".tar") stem = StemOf(stem);  // nome.tar.gz
    const std::wstring folder = Unique(OutDir(in), stem, L"");
    if (!CreateDirectoryW(folder.c_str(), nullptr)) {
        err = L"Não deu para criar a pasta";
        return false;
    }
    g.creep = false;
    size_t saved = 0, lost = 0;
    if (!(lib.ok ? ArcUnzip(lib, in, folder, index, total, saved, lost, err)
                 : RunTar(L"-xvf \"" + in + L"\" -C \"" + folder + L"\"", L"", entries.size(), index, total, nullptr, err))) {
        if (g.cancel || (lib.ok && !saved)) {
            RemoveTree(folder);  // Nada saiu: não deixa uma pasta vazia para trás.
        } else if (saved) {
            err = L"Saíram " + std::to_wstring(saved) + L" de " + std::to_wstring(saved + lost) + L" arquivos: " + err;
            select.push_back(folder);
        }
        return false;
    }
    // Uma pasta só lá dentro (o caso comum): ela vira o resultado, sem pasta dentro de pasta.
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW((folder + L"\\*").c_str(), &fd);
    std::vector<std::wstring> items;
    bool onlyDir = true;
    if (f != INVALID_HANDLE_VALUE) {
        do {
            if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
            items.push_back(fd.cFileName);
            onlyDir = onlyDir && (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY);
        } while (FindNextFileW(f, &fd));
        FindClose(f);
    }
    if (items.size() == 1 && onlyDir) {
        const std::wstring inner = folder + L"\\" + items[0];
        const std::wstring target = Unique(OutDir(in), items[0], L"");
        const std::wstring temp = folder + L".lv-tmp";
        if (MoveFileW(inner.c_str(), temp.c_str()) && RemoveDirectoryW(folder.c_str()) &&
            MoveFileW(temp.c_str(), target.c_str())) {
            select.push_back(target);
            return true;
        }
        if (Exists(temp)) MoveFileW(temp.c_str(), inner.c_str());
    }
    select.push_back(folder);
    return true;
}

size_t CountFiles(const std::wstring& path) {
    const DWORD a = GetFileAttributesW(path.c_str());
    if (a == INVALID_FILE_ATTRIBUTES || !(a & FILE_ATTRIBUTE_DIRECTORY)) return 1;
    size_t n = 1;
    WIN32_FIND_DATAW fd;
    HANDLE f = FindFirstFileW((path + L"\\*").c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return n;
    do {
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
        n += CountFiles(path + L"\\" + fd.cFileName);
    } while (FindNextFileW(f, &fd));
    FindClose(f);
    return n;
}

// "Compactar em .zip": um item vira <nome>.zip; vários, <pasta>.zip, ao lado deles.
bool ZipFiles(const std::vector<std::wstring>& files, std::vector<std::wstring>& select, std::wstring& err) {
    if (files.empty()) return false;
    const std::wstring dir = DirOf(files[0]);
    std::wstring name;
    if (files.size() == 1) {
        const DWORD a = GetFileAttributesW(files[0].c_str());
        name = (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY)) ? NameOf(files[0]) : StemOf(files[0]);
    } else {
        name = NameOf(dir).empty() ? L"Arquivos" : NameOf(dir);
    }
    for (const auto& f : files)
        if (DirOf(f) != dir) {
            err = L"Os itens precisam estar na mesma pasta";
            return false;
        }
    const std::wstring out = Unique(OutDir(files[0]), name, L".zip");
    SetText(L"", files.size() == 1 ? NameOf(files[0]) : std::to_wstring(files.size()) + L" itens");
    const ArcLib& lib = ArcLib::Get();
    bool ok = false;
    if (lib.ok) {
        g.creep = false;
        ok = ArcZip(lib, files, out, err);
    } else {
        std::wstring args = L"-a -cvf \"" + out + L"\"";
        size_t expected = 0;
        for (const auto& f : files) {
            args += L" \"./" + NameOf(f) + L"\"";  // "./": um nome com @ ou - no começo não vira opção.
            expected += CountFiles(f);
        }
        if (args.size() > 32000) err = L"Arquivos demais de uma vez";
        else ok = RunTar(args, dir, expected, 0, 1, nullptr, err);
    }
    if (!ok) {
        DeleteFileW(out.c_str());
        return false;
    }
    select.push_back(out);
    return true;
}

#include "tools/work.inc"

const wchar_t* ExtFor(const std::wstring& t) {
    if (t == L"png") return L".png";
    if (t == L"jpg") return L".jpg";
    if (t == L"bmp") return L".bmp";
    if (t == L"tiff") return L".tiff";
    if (t == L"heic") return L".heic";
    if (t == L"gif") return L".gif";
    if (t == L"pdfsmall") return L".pdf";
    if (t == L"ico") return L".ico";
    if (t == L"pdf" || t == L"pdfmerge") return L".pdf";
    if (t == L"docx") return L".docx";
    if (t == L"txt") return L".txt";
    if (t == L"mp4" || t == L"mp4size25" || t == L"mp4size10" || t == L"vidmerge") return L".mp4";
    if (t == L"mp3") return L".mp3";
    if (t == L"m4a") return L".m4a";
    if (t == L"wav") return L".wav";
    return nullptr;
}

std::vector<UINT64> g_overGoal;  // "Caber em 10 MB": os que não couberam (vídeos longos demais), com o tamanho que ficou.
std::wstring SizeText(ULONGLONG bytes);

bool ConvertOne(Gpu& gpu, const std::wstring& in, const std::wstring& target, size_t index, size_t total,
                std::vector<std::wstring>& select, std::wstring& err) {
    const Kind kind = KindOf(in);
    if (kind == kArchive && target == L"unzip") return Unzip(in, index, total, select, err);
    if (kind == kImage && target.starts_with(L"fit")) return FitImage(gpu, in, target == L"fit1280" ? 1280 : 1920,
                                                                      select, err);
    if (kind == kImage && target == L"strip") return StripImage(gpu, in, select, err);
    if (kind == kImage && target == L"mark") return MarkImage(gpu, in, g_opt.mark, select, err);
    if (kind == kVideo && target == L"trim") {
        g.creep = false;
        TrimEdit e = g_opt.edit;
        MediaInfo mi;
        ProbeMedia(in, mi);
        if (e.ranges.empty()) {
            if (mi.duration <= 0) {
                err = L"O Windows não lê este vídeo";
                return false;
            }
            e.ranges.push_back({0, mi.duration});
        }
        if (e.separate && e.ranges.size() > 1) {
            // Um arquivo por trecho: "nome (corte 1).mp4", "nome (corte 2).mp4"…
            const size_t n = e.ranges.size();
            for (size_t i = 0; i < n; i++) {
                TrimEdit one = e;
                one.ranges = {e.ranges[i]};
                const std::wstring out = Unique(OutDir(in), StemOf(in) + L" (corte " + std::to_wstring(i + 1) + L")", L".mp4");
                if (!TrimVideo(in, out, one, index * n + i, total * n, err)) return false;
                select.push_back(out);
            }
            return true;
        }
        // Só girar ou tirar o som (o vídeo todo): "(editado)"; com trechos, "(corte)".
        const bool whole = e.ranges.size() == 1 && e.ranges[0].first <= 0 && e.ranges[0].second >= mi.duration - 1000000;
        const std::wstring out = Unique(OutDir(in), StemOf(in) + (whole ? L" (editado)" : L" (corte)"), L".mp4");
        if (!TrimVideo(in, out, e, index, total, err)) return false;
        select.push_back(out);
        return true;
    }
    const wchar_t* ext = ExtFor(target);
    if (!ext) {
        err = L"Destino desconhecido";
        return false;
    }
    const std::wstring dir = OutDir(in), stem = StemOf(in);
    auto needGpu = [&] {
        if (gpu.Init()) return true;
        err = L"Não deu para usar a placa de vídeo";
        return false;
    };
    g.creep = true;
    if (kind == kImage) {
        if (!gpu.InitWic()) {
            err = L"WIC indisponível";
            return false;
        }
        if (target == L"pdf") {
            PdfOut pdf;
            int catalog = pdf.New(), pages = pdf.New();
            std::vector<int> kids;
            std::wstring out = Unique(dir, stem, ext);
            if (!AddImagePage(gpu, pdf, kids, pages, in, err) || !FinishPdf(pdf, catalog, pages, kids, out, err))
                return false;
            select.push_back(out);
            return true;
        }
        Source s;
        if (!LoadImageFile(gpu, in, s, err)) return false;
        std::wstring out = Unique(dir, stem, ext);
        if (target == L"ico") {
            if (!WriteIco(gpu, s, out, err)) return false;
        } else {
            const bool keepsAlpha = target == L"png" || target == L"tiff";
            Pixels px;
            UINT ow, oh;
            FitMax(s.ow(), s.oh(), ow, oh);
            if (!RenderSource(gpu, s, ow, oh, D2D1::RectF(0, 0, float(ow), float(oh)), !keepsAlpha, px,
                              err))
                return false;
            const GUID& c = target == L"png"    ? GUID_ContainerFormatPng
                            : target == L"jpg"  ? GUID_ContainerFormatJpeg
                            : target == L"bmp"  ? GUID_ContainerFormatBmp
                            : target == L"heic" ? GUID_ContainerFormatHeif
                                                : GUID_ContainerFormatTiff;
            if (!EncodeToFile(gpu, px, c, out, keepsAlpha && px.HasAlpha(), err)) return false;
        }
        select.push_back(out);
        return true;
    }
    if (kind == kPdf && target == L"pdfsmall") {
        g.creep = false;
        return needGpu() && PdfCompress(gpu, in, index, total, select, err);
    }
    if (kind == kVideo && target == L"gif") {
        g.creep = false;
        std::wstring out = Unique(dir, stem, ext);
        if (!VideoToGif(gpu, in, out, index, total, err, g_opt.edit.gif ? &g_opt.edit : nullptr)) return false;
        select.push_back(out);
        return true;
    }
    if (kind == kPdf && (target == L"png" || target == L"jpg")) {
        g.creep = false;
        return needGpu() && PdfToImages(gpu, in, target, index, total, select, err);
    }
    if ((kind == kPdf || kind == kWord) && (target == L"pdf" || target == L"docx" || target == L"txt")) {
        std::wstring out = Unique(dir, stem, ext);
        if (!OfficeConvert(kWord, in, target, out, err)) return false;
        select.push_back(out);
        return true;
    }
    if ((kind == kExcel || kind == kSlides) && target == L"pdf") {
        std::wstring out = Unique(dir, stem, ext);
        if (!OfficeConvert(kind, in, target, out, err)) return false;
        select.push_back(out);
        return true;
    }
    if (kind == kWeb && target == L"pdf") {
        std::wstring out = Unique(dir, stem, ext);
        if (!HtmlToPdf(in, out, err)) return false;
        select.push_back(out);
        return true;
    }
    if (kind == kVideo && (target == L"mp4size25" || target == L"mp4size10")) {
        // Caber em 25/10 MB: se passar do alvo, de novo com 85% da taxa (uma vez).
        g.creep = false;
        SizeGoal goal;
        goal.bytes = target == L"mp4size25" ? 25000000ull : 10000000ull;
        const std::wstring out = Unique(dir, stem + (target == L"mp4size25" ? L" (25 MB)" : L" (10 MB)"), L".mp4");
        for (int pass = 0; pass < 2; pass++) {
            err.clear();
            Media r = Transcode(in, L"mp4", out, true, index, total, err, nullptr, &goal);
            if (r == Media::Retry && !g.cancel) {
                err.clear();
                r = Transcode(in, L"mp4", out, false, index, total, err, nullptr, &goal);
            }
            if (r != Media::Ok) return false;
            WIN32_FILE_ATTRIBUTE_DATA fa{};
            const UINT64 size = GetFileAttributesExW(out.c_str(), GetFileExInfoStandard, &fa)
                                    ? (UINT64(fa.nFileSizeHigh) << 32 | fa.nFileSizeLow) : 0;
            Log(L"tamanho: %.2f MB (alvo %.0f MB)", size / 1e6, goal.bytes / 1e6);
            if (size <= goal.bytes) break;
            if (pass == 1 || goal.least) {
                // O Explorer conta 10 MB como 10 × 1024 × 1024: só é "passou" quando ele também diz.
                if (size > goal.bytes / 1000000 * (1 << 20)) g_overGoal.push_back(size);
                break;
            }
            goal.squeeze = 0.85;
            DeleteFileW(out.c_str());
        }
        select.push_back(out);
        return true;
    }
    if ((kind == kVideo || kind == kAudio) &&
        (target == L"mp4" || target == L"mp3" || target == L"m4a" || target == L"wav")) {
        g.creep = false;
        std::wstring out = Unique(dir, stem, ext);
        Media r = Transcode(in, target, out, true, index, total, err);
        if (r == Media::Retry && !g.cancel) {
            // A GPU recusou (tamanho ou formato): de novo, só com software.
            Log(L"gpu recusou (%ls), tentando software", err.c_str());
            err.clear();
            r = Transcode(in, target, out, false, index, total, err);
        }
        if (r != Media::Ok) return false;
        select.push_back(out);
        return true;
    }
    err = L"Este arquivo não converte para " + TargetLabel(target);
    return false;
}

// Uma exceção num arquivo (falta de memória, um arquivo estragado) vira o erro dele: o resto do lote continua.
template <class F>
bool Guarded(std::wstring& err, F f) {
    try {
        return f();
    } catch (...) {
        const HRESULT hr = winrt::to_hresult();
        err = hr == E_OUTOFMEMORY ? L"Faltou memória" : L"Erro inesperado: " + HrText(hr);
        Log(L"trabalho: exceção 0x%08lX", static_cast<unsigned long>(hr));
        return false;
    }
}

void Work(std::wstring target, std::vector<std::wstring> files) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    MFStartup(MF_VERSION);
    Gpu gpu;
    const size_t n = files.size();
    const std::wstring label = TargetLabel(target);
    const bool unzip = target == L"unzip", zip = target == L"zip", fit = target.starts_with(L"fit");
    const bool strip = target == L"strip", trim = target == L"trim", merge = target == L"vidmerge";
    const bool squeeze = target.starts_with(L"mp4size"), mark = target == L"mark";
    SetText(unzip ? L"Extraindo" : zip ? L"Compactando" : fit ? L"Reduzindo para " + label
            : strip ? L"Limpando os dados" : trim ? L"Cortando" : merge ? L"Juntando os vídeos"
            : mark ? (g_opt.mark.text.empty() ? L"Pondo a borda" : L"Pondo a marca d'água")
            : squeeze ? L"Comprimindo para " + label : L"Convertendo para " + label,
            n ? NameOf(files[0]) : L"");
    std::vector<std::wstring> select;
    size_t okCount = 0, failed = 0;
    std::wstring firstErr;
    if (target == L"zip") {
        std::wstring err;
        g.creep = true;
        if (Guarded(err, [&] { return ZipFiles(files, select, err); })) okCount = 1;
        else if (!g.cancel) {
            failed = 1;
            firstErr = err;
        }
    } else if (merge) {
        std::wstring err, out;
        if (Guarded(err, [&] { return MergeVideos(files, out, err); })) {
            okCount = 1;
            select.push_back(out);
        } else if (!g.cancel) {
            failed = 1;
            firstErr = err;
        }
    } else if (target == L"pdfmerge") {
        std::wstring err;
        PdfOut pdf;
        int catalog = pdf.New(), pages = pdf.New();
        std::vector<int> kids;
        bool ok = gpu.InitWic();
        if (!ok) err = L"WIC indisponível";
        for (size_t i = 0; ok && i < n; i++) {
            if (g.cancel) {
                ok = false;
                break;
            }
            SetText(L"", NameOf(files[i]) + L" · " + std::to_wstring(i + 1) + L" de " + std::to_wstring(n));
            g.progress = double(i) / n;
            g.stepEnd = double(i + 1) / n;
            g.creep = true;
            ok = Guarded(err, [&] { return AddImagePage(gpu, pdf, kids, pages, files[i], err); });
            if (!ok) err = NameOf(files[i]) + L": " + err;
        }
        if (ok) {
            std::wstring out = Unique(OutDir(files[0]), StemOf(files[0]), L".pdf");
            ok = FinishPdf(pdf, catalog, pages, kids, out, err);
            if (ok) select.push_back(out);
        }
        if (ok) okCount = 1;
        else if (!g.cancel) {
            failed = 1;
            firstErr = err;
        }
    } else {
        for (size_t i = 0; i < n; i++) {
            if (g.cancel) break;
            g.progress = double(i) / n;
            g.stepEnd = double(i + 1) / n;
            SetText(L"", n > 1 ? NameOf(files[i]) + L" · " + std::to_wstring(i + 1) + L" de " + std::to_wstring(n)
                               : NameOf(files[i]));
            std::wstring err;
            DWORD t0 = GetTickCount();
            const bool ok = Guarded(err, [&] { return ConvertOne(gpu, files[i], target, i, n, select, err); });
            Log(L"%ls -> %ls: %ls (%lu ms) %ls", files[i].c_str(), target.c_str(), ok ? L"ok" : L"falhou",
                GetTickCount() - t0, err.c_str());
            if (ok) okCount++;
            else if (!g.cancel) {
                failed++;
                if (firstErr.empty()) firstErr = (n > 1 ? NameOf(files[i]) + L": " : L"") + err;
            }
        }
    }
    g.creep = false;
    g.progress = 1.0;
    {
        std::lock_guard lock(g.m);
        g.select = select;
        if (g.cancel) {
            g.state = State::Cancelled;
            g.title = L"Cancelado";
            g.detail = okCount ? std::to_wstring(okCount) + L" já convertido(s) ficaram" : L"";
        } else if (!failed) {
            g.state = State::Done;
            g.title = unzip ? L"Extraído" : zip ? L"Compactado" : strip ? L"Dados removidos" : trim ? L"Cortado"
                      : merge ? L"Vídeos juntados" : squeeze ? L"Comprimido para " + label
                      : mark ? (g_opt.mark.text.empty() ? L"Borda posta" : L"Marca d'água posta")
                      : fit ? L"Reduzido para " + label
                                                                      : L"Convertido para " + label;
            g.detail = (select.size() == 1 ? NameOf(select[0]) : std::to_wstring(select.size()) + L" arquivos") +
                       L" · clique para mostrar";
            if (!g_overGoal.empty()) {
                // Não diz que coube quando não coube.
                if (n == 1) {
                    g.title = L"Ficou com " + SizeText(g_overGoal[0]);
                    g.detail = L"Vídeo longo demais para " + label + L" · clique para mostrar";
                } else {
                    g.detail = std::to_wstring(g_overGoal.size()) + L" de " + std::to_wstring(n) + L" longos demais: passaram de " + label;
                }
            }
        } else if (okCount) {
            g.state = State::Done;
            g.title = std::to_wstring(okCount) + L" de " + std::to_wstring(okCount + failed) + L" convertidos";
            g.detail = firstErr;
        } else {
            g.state = State::Failed;
            g.title = L"Não foi possível converter";
            g.detail = firstErr;
        }
    }
    g.failedCount = static_cast<int>(failed);
    g.finished = true;
    for (const auto& s : select) SHChangeNotify(SHCNE_CREATE, SHCNF_PATHW | SHCNF_FLUSHNOWAIT, s.c_str(), nullptr);
    SelectInOpenWindows(select);
    g.selected = true;
    MFShutdown();
    winrt::uninit_apartment();
}

////////////////////////////////////////////////////////////////////////////////
// Janelas: o cartão de progresso e a janela "Mais opções…". As duas são um
// cartão de vidro ao vivo (Windows Graphics Capture + blur D2D, como o menu)
// numa swap chain de composição com latência 1: um quadro por vsync.

static constexpr GUID kIID_IGraphicsCaptureItemInterop{
    0x3628E81B, 0x3CAC, 0x4C60, {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
static constexpr GUID kIID_IGraphicsCaptureItem{
    0x79C3F95B, 0x31F7, 0x4EC2, {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};
static constexpr GUID kIID_IDirect3DDxgiInterfaceAccess{
    0xA9B3D012, 0x3DF2, 0x4EE3, {0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1}};
struct IGraphicsCaptureItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND window, REFIID riid, void** result) = 0;
    virtual HRESULT __stdcall CreateForMonitor(HMONITOR monitor, REFIID riid, void** result) = 0;
};
struct IDirect3DDxgiInterfaceAccess : ::IUnknown {
    virtual HRESULT __stdcall GetInterface(REFIID iid, void** p) = 0;
};
extern "C" HRESULT __stdcall CreateDirect3D11DeviceFromDXGIDevice(IDXGIDevice* dxgiDevice,
                                                                  ::IInspectable** graphicsDevice);

constexpr wchar_t kToastClass[] = L"LvConvertToast";
constexpr wchar_t kOptionsClass[] = L"LvConvertOptions";
constexpr double kOpenMs = 140, kCloseMs = 80, kGlassMs = 200, kIconMs = 120, kListMs = 120, kResizeMs = 140;

D2D1_COLOR_F Rgba(UINT32 rgb, float a = 1.0f) {
    return {((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f, a};
}

// Devagar, rápido, devagar. Sem mola.
double EaseInOut(double t) {
    t = std::clamp(t, 0.0, 1.0);
    return t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2;
}

double NowMs() {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return double(c.QuadPart) * 1000.0 / double(freq.QuadPart);
}

std::atomic<int> g_borderless{0};  // 0 perguntando, 2 permitido, 3 negado.

std::atomic<HWND> g_cardWnd{nullptr};

// Linha de execução solta. Na DLL ela segura o módulo até acabar (o Explorer pode descarregar a DLL
// assim que o palco fecha). No fim, acorda o cartão: ele pode estar descansando (RunLoop).
template <class F>
struct DetachedCall {
    F f;
    HMODULE m;
    static DWORD WINAPI Run(void* a) {
        auto* c = static_cast<DetachedCall*>(a);
        HMODULE m = c->m;
        try {
            c->f();
        } catch (...) {
            // Dentro do Explorer, uma exceção solta numa linha destas derrubaria a barra e as pastas.
            Log(L"linha solta: exceção 0x%08lX", static_cast<unsigned long>(winrt::to_hresult()));
        }
        delete c;
        if (HWND h = g_cardWnd) PostMessageW(h, WM_NULL, 0, 0);
        if (m) FreeLibraryAndExitThread(m, 0);
        return 0;
    }
};
template <class F>
void Detached(F f) {
    HMODULE m = nullptr;
#ifdef LV_STAGE_DLL
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&NowMs), &m);
#endif
    auto* c = new DetachedCall<F>{std::move(f), m};
    if (HANDLE h = CreateThread(nullptr, 0, &DetachedCall<F>::Run, c, 0, nullptr)) {
        CloseHandle(h);
    } else {
        delete c;
        if (m) FreeLibrary(m);
    }
}

struct Win {
    HWND hwnd = nullptr;
    float s = 1;
    int winW = 0, winH = 0;
    D2D1_RECT_F card{};
    POINT origin{};
    UINT32 accent = 0x9B5DE5;
    UINT32 glassTint = 0x161616;  // Tema (lv): o mesmo vidro do menu.
    float glassVeil = 0.74f, glassBlur = 40.0f;
    ComPtr<ID3D11Device> d3d;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<ID2D1Factory1> factory;
    ComPtr<ID2D1Device> d2d;
    ComPtr<ID2D1DeviceContext> dc;
    // Superfície do DirectComposition (padrão): sem Present, então o limite de quadros do driver para
    // processos em segundo plano não se aplica; o ritmo vem do relógio do compositor.
    ComPtr<IDCompositionSurface> surf;
    ComPtr<IDXGISurface> drawing;
    POINT surfOff{};
    bool surfOk = false;
    D2D1::Matrix3x2F base = D2D1::Matrix3x2F::Identity();
    ComPtr<ID2D1Bitmap1> back, shadow, shapeBmp;
    ComPtr<ID2D1Effect> shadowWide, shadowNear;
    ComPtr<IDCompositionDevice> dcomp;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual> visual;
    ComPtr<IDWriteFactory> dw;
    ComPtr<IDWriteTextFormat> fTitle, fDetail, fGlyph, fClose, fHead, fBody, fBodyCenter, fBold, fHint, fChevron;
    ComPtr<IDWriteTextFormat> fTitleC, fDetailC, fBadge, fBadgeGlyph;
    ComPtr<ID2D1StrokeStyle> round;
    ComPtr<ID2D1Effect> bgBlur, itemShadow;
    ComPtr<IWICImagingFactory> wic;
    bool inputOn = false;
    ComPtr<IDWriteInlineObject> ellipsis;
    ComPtr<ID2D1Effect> crop, blur, saturate;
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<ID2D1RoundedRectangleGeometry> shape;
    ComPtr<ID2D1LinearGradientBrush> edge;
    // Vidro.
    HMONITOR monitor = nullptr;
    RECT monRect{};
    capture::Direct3D11CaptureFramePool pool{nullptr};
    capture::GraphicsCaptureSession session{nullptr};
    ComPtr<ID3D11Texture2D> last;
    ComPtr<ID2D1Bitmap1> lastBmp;
    bool captureTried = false, capValid = false;
    // Animação (ms).
    double now = 0, openT0 = 0, closeT0 = -1, glassT0 = -1;
    bool hover = false, hoverX = false, tracking = false;
    float cardAlpha = 1;  // O `power`: o cartão some enquanto o efeito toma a tela.
    // O descanso (RunLoop): o último quadro conferido.
    std::vector<BYTE> seen;
    ComPtr<ID3D11Texture2D> probe;
    bool rests = true;   // Falso no palco: ele se mexe até acabar.
    bool alive = false;  // Este quadro mexeu em algo fora do cartão, ou há um vídeo ou som tocando.
    bool check = false, same = false, resting = false;
    // Arrastando pelo cabeçalho (DragCard).
    bool dragging = false;
    POINT dragFrom{};

    D2D1_RECT_F CloseRect() const {
        return {card.right - 8 * s - 28 * s, card.top + 8 * s, card.right - 8 * s, card.top + 36 * s};
    }
};
Win t;
ComPtr<ID3D11Device> g_gpu;  // A última a sair: LetGpuGo.

bool InCard(POINT p) {
    return p.x >= t.card.left && p.x < t.card.right && p.y >= t.card.top && p.y < t.card.bottom;
}
bool InRect(POINT p, D2D1_RECT_F r) { return p.x >= r.left && p.x < r.right && p.y >= r.top && p.y < r.bottom; }

void StartClose() {
    if (t.closeT0 < 0) t.closeT0 = t.now;
}

// Tela apagada: não há vblank, e com a captura aberta e um cartão animando (uma conversão longa) o compositor
// gira sem ritmo (medido em 21/12: 6.865 quadros/s, um núcleo inteiro). Até ela acender, o RunLoop fecha a
// captura e cai para 10 passos por segundo. O aviso chega numa linha do sistema.
std::atomic<bool> g_screenOff{false};
std::atomic<int> g_screenCalls{0};
HPOWERNOTIFY g_screenNotify = nullptr;

ULONG CALLBACK OnScreen(PVOID, ULONG type, PVOID data) {
    g_screenCalls++;
    const auto* setting = static_cast<const POWERBROADCAST_SETTING*>(data);
    if (type == PBT_POWERSETTINGCHANGE && setting && setting->DataLength >= sizeof(DWORD))
        g_screenOff = *reinterpret_cast<const DWORD*>(setting->Data) == 0;
    g_screenCalls--;
    return 0;
}

void WatchScreen(bool on) {
    static constexpr GUID kDisplayState{0x6FE69556, 0x704A, 0x47A0, {0x8F, 0x24, 0xC2, 0x8D, 0x93, 0x6F, 0xDA, 0x47}};
    if (on && !g_screenNotify) {
        struct {  // DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS (falta no mingw).
            ULONG(CALLBACK* call)(PVOID, ULONG, PVOID);
            PVOID context;
        } call{OnScreen, nullptr};
        PowerSettingRegisterNotification(&kDisplayState, 2 /*DEVICE_NOTIFY_CALLBACK*/, &call, &g_screenNotify);
    } else if (!on && g_screenNotify) {
        PowerSettingUnregisterNotification(std::exchange(g_screenNotify, nullptr));
        while (g_screenCalls > 0) Sleep(1);  // A DLL sai do Explorer logo depois do cartão.
        g_screenOff = false;
    }
}

bool StartCapture() {
    t.captureTried = true;
    try {
        auto factory = winrt::get_activation_factory<capture::GraphicsCaptureItem>();
        winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
        winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                                 ->QueryInterface(kIID_IGraphicsCaptureItemInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateForMonitor(t.monitor, kIID_IGraphicsCaptureItem, &raw));
        capture::GraphicsCaptureItem item{raw, winrt::take_ownership_from_abi};
        auto size = item.Size();
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(t.d3d.As(&dxgi));
        winrt::com_ptr<::IInspectable> inspectable;
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(dxgi.Get(), inspectable.put()));
        auto device = inspectable.as<direct3d11::IDirect3DDevice>();
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = static_cast<UINT>(size.Width);
        desc.Height = static_cast<UINT>(size.Height);
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        winrt::check_hresult(t.d3d->CreateTexture2D(&desc, nullptr, &t.last));
        ComPtr<IDXGISurface> surface;
        winrt::check_hresult(t.last.As(&surface));
        auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                             D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        winrt::check_hresult(t.dc->CreateBitmapFromDxgiSurface(surface.Get(), &props, &t.lastBmp));
        t.pool = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            device, directx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, size);
        t.session = t.pool.CreateCaptureSession(item);
        try { t.session.IsBorderRequired(false); } catch (...) {}
        try { t.session.IsCursorCaptureEnabled(false); } catch (...) {}
        // Sem isto a captura entrega no máximo 60 quadros/s (o intervalo padrão é de 16 ms).
        try { t.session.MinUpdateInterval(std::chrono::milliseconds(1)); } catch (...) {}
        try { t.session.DirtyRegionMode(capture::GraphicsCaptureDirtyRegionMode::ReportOnly); } catch (...) {}
        t.session.StartCapture();
        return true;
    } catch (...) {
        Log(L"vidro: captura falhou");
    }
    t.session = nullptr;
    t.pool = nullptr;
    t.last.Reset();
    t.lastBmp.Reset();
    return false;
}

void StopCapture() {
    try { if (t.session) t.session.Close(); } catch (...) {}
    try { if (t.pool) t.pool.Close(); } catch (...) {}
    t.session = nullptr;
    t.pool = nullptr;
    t.last.Reset();
    t.lastBmp.Reset();
    t.capValid = false;
}

// Verdadeiro (só conferido no descanso): algo mudou no pedaço da tela que o vidro lê.
bool PollCapture() {
    if (g_screenOff) {
        if (t.pool) StopCapture();
        t.captureTried = false;  // Volta quando a tela acender.
        return false;
    }
    bool touched = false;
    // A janela de opções pode ser arrastada: o vidro segue a posição e o monitor.
    RECT wr;
    if (GetWindowRect(t.hwnd, &wr)) t.origin = {wr.left, wr.top};
    HMONITOR mon = MonitorFromWindow(t.hwnd, MONITOR_DEFAULTTONEAREST);
    if (mon != t.monitor) {
        StopCapture();
        t.monitor = mon;
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(mon, &mi);
        t.monRect = mi.rcMonitor;
        t.captureTried = false;
    }
    if (!t.captureTried && g_borderless == 2 && t.crop) StartCapture();
    if (!t.pool) return false;
    try {
        for (;;) {
            auto frame = t.pool.TryGetNextFrame();
            if (!frame) break;
            if (t.resting && !touched) {
                const float reach = 3 * t.glassBlur * t.s;
                const int x = t.origin.x - t.monRect.left, y = t.origin.y - t.monRect.top;
                const RECT source{x + LONG(t.card.left - reach), y + LONG(t.card.top - reach),
                                  x + LONG(t.card.right + reach), y + LONG(t.card.bottom + reach)};
                auto dirty = frame.DirtyRegions();
                touched = !t.capValid || !dirty.Size();
                for (auto const& d : dirty) {
                    const RECT r{d.X, d.Y, d.X + d.Width, d.Y + d.Height};
                    RECT hit;
                    if (IntersectRect(&hit, &r, &source)) touched = true;
                }
            }
            auto surface = frame.Surface();
            winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
            reinterpret_cast<::IUnknown*>(winrt::get_abi(surface))
                ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess, access.put_void());
            ComPtr<ID3D11Texture2D> tex;
            if (access && SUCCEEDED(access->GetInterface(__uuidof(ID3D11Texture2D),
                                                         reinterpret_cast<void**>(tex.GetAddressOf())))) {
                D3D11_TEXTURE2D_DESC a{}, b{};
                tex->GetDesc(&a);
                t.last->GetDesc(&b);
                if (a.Width == b.Width && a.Height == b.Height) {
                    t.ctx->CopyResource(t.last.Get(), tex.Get());
                    if (!t.capValid) t.glassT0 = t.now;
                    t.capValid = true;
                }
            }
            frame.Close();
        }
    } catch (...) {
    }
    return touched;
}

// Arrastar o cartão pelo cabeçalho, sem o laço modal do Windows: ele prenderia esta linha, e o vidro (e um vídeo
// tocando) ficaria congelado até soltar.
bool DragCard(HWND hwnd, UINT msg, WPARAM wp) {
    POINT p;
    RECT r;
    switch (msg) {
        case WM_NCLBUTTONDOWN:
            if (wp != HTCAPTION || !GetCursorPos(&p) || !GetWindowRect(hwnd, &r)) return false;
            t.dragFrom = {p.x - r.left, p.y - r.top};
            t.dragging = true;
            SetCapture(hwnd);
            return true;
        case WM_MOUSEMOVE:
            if (!t.dragging) return false;
            if (GetCursorPos(&p))
                SetWindowPos(hwnd, nullptr, p.x - t.dragFrom.x, p.y - t.dragFrom.y, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE);
            return true;
        case WM_LBUTTONUP:
            if (!t.dragging) return false;
            ReleaseCapture();
            return true;
        case WM_CAPTURECHANGED:
            return std::exchange(t.dragging, false);
    }
    return false;
}

ComPtr<IDWriteTextFormat> MakeFormat(const wchar_t* family, DWRITE_FONT_WEIGHT weight, float size,
                                     DWRITE_TEXT_ALIGNMENT align) {
    ComPtr<IDWriteTextFormat> f;
    if (FAILED(t.dw->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                      size, L"", &f)))
        return nullptr;
    f->SetTextAlignment(align);
    f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    return f;
}

bool FamilyExists(const wchar_t* name) {
    ComPtr<IDWriteFontCollection> fonts;
    if (FAILED(t.dw->GetSystemFontCollection(&fonts, FALSE))) return false;
    UINT32 index;
    BOOL exists = FALSE;
    fonts->FindFamilyName(name, &index, &exists);
    return exists;
}

// O cartão muda de tamanho (a janela de opções, ao trocar de formato; o Espiar, ao trocar de arquivo):
// a forma, a borda e a sombra acompanham.
void SetCardRect(D2D1_RECT_F r) {
    const float s = t.s, radius = 8 * s;
    t.card = {std::round(r.left), std::round(r.top), std::round(r.right), std::round(r.bottom)};
    t.shape.Reset();
    t.edge.Reset();
    t.factory->CreateRoundedRectangleGeometry({t.card, radius, radius}, &t.shape);
    D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.15f)}, {0.35f, Rgba(0xFFFFFF, 0.07f)},
                                  {1.0f, Rgba(0xFFFFFF, 0.045f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    t.dc->CreateGradientStopCollection(stops, 3, &collection);
    if (collection)
        t.dc->CreateLinearGradientBrush({{0, t.card.top}, {0, t.card.bottom}}, collection.Get(), &t.edge);
    if (!t.shapeBmp || !t.shadow || !t.shadowWide || !t.shadowNear) return;
    // Sombra em duas camadas, como a do menu.
    t.dc->SetTarget(t.shapeBmp.Get());
    t.dc->BeginDraw();
    t.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    t.brush->SetColor(Rgba(0));
    t.dc->FillRoundedRectangle({t.card, radius, radius}, t.brush.Get());
    t.dc->EndDraw();
    t.shadowWide->SetInput(0, t.shapeBmp.Get());
    t.shadowNear->SetInput(0, t.shapeBmp.Get());
    t.dc->SetTarget(t.shadow.Get());
    t.dc->BeginDraw();
    t.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    t.dc->DrawImage(t.shadowWide.Get(), D2D1::Point2F(0, 6 * s));
    t.dc->DrawImage(t.shadowNear.Get(), D2D1::Point2F(0, 1 * s));
    t.dc->EndDraw();
    t.dc->SetTarget(nullptr);
    t.shadowWide->SetInput(0, nullptr);
    t.shadowNear->SetInput(0, nullptr);
}

void SetCardHeight(float h) { SetCardRect({t.card.left, t.card.top, t.card.right, t.card.top + std::round(h)}); }

// Cria a janela: `center` para a de opções (no meio da tela, ativa), senão o
// canto inferior direito, acima de outros cartões, sem roubar o foco.
// Testes: LVCONVERT_SLOWLOG=1 escreve cada quadro lento no log (sem ele, só o resumo "quadros: …").
bool g_slowLog = false;
// Testes: LVCONVERT_SNAP="ms,ms,…" salva esses quadros do palco em %TEMP%\lv-snap-<ms>.png.
std::vector<double> g_snaps;
double g_snapT0 = 0;
double g_prof[6] = {};  // Perfil do quadro (testes).
bool g_visibleDebug = false;  // LVCONVERT_VISIBLE: aparece em capturas de tela (sem vidro), para testes.

bool InitWin(HINSTANCE inst, float cardWdip, float maxHdip, float hdip, bool center, WNDPROC proc,
             const wchar_t* cls, bool stage = false) {
    POINT cursor;
    GetCursorPos(&cursor);
    RECT beside{};
    const bool hasBeside = center && !stage && g_beside && IsWindow(g_beside) &&
                           (SUCCEEDED(DwmGetWindowAttribute(g_beside, DWMWA_EXTENDED_FRAME_BOUNDS, &beside, sizeof(beside))) ||
                            GetWindowRect(g_beside, &beside));
    const bool hasNear = center && !stage && !hasBeside && g_hasNear;
    t.monitor = hasBeside ? MonitorFromRect(&beside, MONITOR_DEFAULTTONEAREST)
                          : MonitorFromPoint(hasNear ? g_near : cursor, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(t.monitor, &mi);
    t.monRect = mi.rcMonitor;
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(t.monitor, MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    t.s = dpiX / 96.0f;
    const float s = t.s;
    const int margin = static_cast<int>(std::ceil(28 * s));
    const int cardW = static_cast<int>(std::lround(cardWdip * s)), maxH = static_cast<int>(std::lround(maxHdip * s));
    const int cardH = static_cast<int>(std::lround(hdip * s));
    t.winW = cardW + 2 * margin;
    t.winH = maxH + 2 * margin;
    t.card = {float(margin), float(margin), float(margin + cardW), float(margin + cardH)};
    if (center && hasBeside) {
        // Ao lado da janela (à direita; sem espaço, à esquerda; sem nenhum, no meio), com o topo alinhado.
        const int gap = static_cast<int>(16 * s);
        int x = beside.right + gap - margin;
        if (x + margin + cardW > mi.rcWork.right) x = beside.left - gap - cardW - margin;
        if (x + margin < mi.rcWork.left) x = (mi.rcWork.left + mi.rcWork.right) / 2 - t.winW / 2;
        const int y = std::clamp<int>(beside.top - margin, mi.rcWork.top - margin, mi.rcWork.bottom - cardH - margin);
        t.origin = {x, y};
    } else if (hasNear) {
        // Logo abaixo do cursor de texto, alinhado à esquerda dele; sem espaço embaixo, em cima (pela altura
        // máxima, para o cartão crescer sem passar por cima do texto).
        const int gap = static_cast<int>(8 * s), edge = static_cast<int>(8 * s);
        const int x = std::clamp<int>(g_near.x - margin, mi.rcWork.left + edge - margin, mi.rcWork.right - edge - cardW - margin);
        int y = g_near.y + gap - margin;
        if (y + margin + maxH > mi.rcWork.bottom - edge) y = g_nearTop - gap - maxH - margin;
        y = std::clamp<int>(y, mi.rcWork.top + edge - margin, mi.rcWork.bottom - edge - maxH - margin);
        t.origin = {x, y};
    } else if (center) {
        t.origin = {(mi.rcWork.left + mi.rcWork.right) / 2 - t.winW / 2,
                    (mi.rcWork.top + mi.rcWork.bottom) / 2 - (cardH + 2 * margin) / 2};
    } else {
        int bottom = mi.rcWork.bottom - static_cast<int>(12 * s);
        for (HWND other = nullptr; (other = FindWindowExW(nullptr, other, kToastClass, nullptr));) {
            RECT r;
            if (GetWindowRect(other, &r) && MonitorFromWindow(other, MONITOR_DEFAULTTONEAREST) == t.monitor)
                bottom = std::min<int>(bottom, r.top + margin - static_cast<int>(8 * s));
        }
        t.origin = {mi.rcWork.right - static_cast<int>(12 * s) - cardW - margin, bottom - cardH - margin};
    }
    if (stage) {
        // O palco cobre o monitor; o cartão fica no canto, acima de outros palcos.
        int slot = 0;
        for (HWND other = nullptr; (other = FindWindowExW(nullptr, other, cls, nullptr));)
            if (MonitorFromWindow(other, MONITOR_DEFAULTTONEAREST) == t.monitor) slot++;
        t.origin = {mi.rcMonitor.left, mi.rcMonitor.top};
        t.winW = mi.rcMonitor.right - mi.rcMonitor.left;
        t.winH = mi.rcMonitor.bottom - mi.rcMonitor.top;
        const float right = float(mi.rcWork.right - t.origin.x) - std::round(12 * s);
        const float bottom = float(mi.rcWork.bottom - t.origin.y) - std::round(12 * s) - slot * (cardH + std::round(8 * s));
        t.card = {right - cardW, bottom - cardH, right, bottom};
    }
    DWORD color = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) t.accent = color & 0xFFFFFF;
    if (const DWORD theme = LvThemeValue(L"Accent", 0xFFFFFFFF); theme != 0xFFFFFFFF) t.accent = theme & 0xFFFFFF;
    t.glassTint = LvThemeValue(L"GlassTint", 0x161616) & 0xFFFFFF;
    t.glassVeil = std::min<DWORD>(LvThemeValue(L"GlassVeil", 74), 100) / 100.0f;
    t.glassBlur = float(std::min<DWORD>(LvThemeValue(L"GlassBlur", 40), 120));

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = proc;
    wc.hInstance = inst;
    wc.lpszClassName = cls;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    DWORD ex = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOREDIRECTIONBITMAP | (center ? 0 : WS_EX_NOACTIVATE);
    // O palco deixa os cliques passarem (só o cartão do canto os recebe).
    if (stage) ex |= WS_EX_LAYERED | WS_EX_TRANSPARENT;
    t.hwnd = CreateWindowExW(ex, cls, L"Conversor", WS_POPUP, t.origin.x, t.origin.y, t.winW, t.winH, nullptr,
                             nullptr, inst, nullptr);
    if (!t.hwnd) return false;
    // O palco cobre o monitor inteiro e o Windows o tomava por um jogo em tela cheia: a barra de tarefas saía de cima e
    // os avisos calavam até a conversão acabar. A marca, posta antes de mostrar, é a que o Windows pede para isso.
    SetPropW(t.hwnd, L"NonRudeHWND", reinterpret_cast<HANDLE>(TRUE));
    if (ex & WS_EX_LAYERED) SetLayeredWindowAttributes(t.hwnd, 0, 255, LWA_ALPHA);
    if (!g_visibleDebug) SetWindowDisplayAffinity(t.hwnd, WDA_EXCLUDEFROMCAPTURE);
    WatchScreen(true);
    t.rests = !stage;
    g_cardWnd = t.hwnd;
    BOOL noTransitions = TRUE;
    DwmSetWindowAttribute(t.hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTransitions, sizeof(noTransitions));

    const double tm0 = NowMs();
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0};
    ComPtr<IDXGIDevice> dxgi;
    D2D1_FACTORY_OPTIONS options{};
    // A GPU dedicada (a RTX), mesmo que exista outra.
    ComPtr<IDXGIAdapter1> fast;
    {
        ComPtr<IDXGIFactory6> f6;
        if (SUCCEEDED(CreateDXGIFactory2(0, IID_PPV_ARGS(&f6))))
            f6->EnumAdapterByGpuPreference(0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, IID_PPV_ARGS(&fast));
    }
    if (FAILED(D3D11CreateDevice(fast.Get(), fast ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE, nullptr,
                                 D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels, 2, D3D11_SDK_VERSION, &t.d3d, nullptr,
                                 &t.ctx)) ||
        FAILED(t.d3d.As(&dxgi)) || FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory1), &options,
                                 reinterpret_cast<void**>(t.factory.GetAddressOf()))) ||
        FAILED(t.factory->CreateDevice(dxgi.Get(), &t.d2d)) ||
        FAILED(t.d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &t.dc)) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(t.dw.GetAddressOf()))))
        return false;
    t.dc->SetDpi(96, 96);
    // Animação em primeiro plano mesmo sem o foco: prioridade de GPU alta.
    dxgi->SetGPUThreadPriority(7);
    g_gpu = t.d3d;
    const double tm1 = NowMs();

    // Uma superfície do DirectComposition, sem swap chain: o ritmo vem do relógio do compositor.
    if (FAILED(DCompositionCreateDevice(dxgi.Get(), __uuidof(IDCompositionDevice),
                                        reinterpret_cast<void**>(t.dcomp.GetAddressOf()))) ||
        FAILED(t.dcomp->CreateTargetForHwnd(t.hwnd, TRUE, &t.target)) || FAILED(t.dcomp->CreateVisual(&t.visual)) ||
        FAILED(t.dcomp->CreateSurface(t.winW, t.winH, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                      &t.surf)) ||
        FAILED(t.visual->SetContent(t.surf.Get())) || FAILED(t.target->SetRoot(t.visual.Get())))
        return false;
    t.dcomp->Commit();
    const double tm2 = NowMs();

    const wchar_t* text = FamilyExists(L"Segoe UI Variable Text") ? L"Segoe UI Variable Text" : L"Segoe UI";
    const wchar_t* icons = FamilyExists(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";
    t.fTitle = MakeFormat(text, DWRITE_FONT_WEIGHT_SEMI_BOLD, 14 * s, DWRITE_TEXT_ALIGNMENT_LEADING);
    t.fDetail = MakeFormat(text, DWRITE_FONT_WEIGHT_NORMAL, 12 * s, DWRITE_TEXT_ALIGNMENT_LEADING);
    t.fGlyph = MakeFormat(icons, DWRITE_FONT_WEIGHT_NORMAL, 20 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    t.fClose = MakeFormat(icons, DWRITE_FONT_WEIGHT_NORMAL, 10 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    t.fHead = MakeFormat(text, DWRITE_FONT_WEIGHT_SEMI_BOLD, 16 * s, DWRITE_TEXT_ALIGNMENT_LEADING);
    t.fBody = MakeFormat(text, DWRITE_FONT_WEIGHT_NORMAL, 14 * s, DWRITE_TEXT_ALIGNMENT_LEADING);
    t.fBodyCenter = MakeFormat(text, DWRITE_FONT_WEIGHT_NORMAL, 14 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    t.fBold = MakeFormat(text, DWRITE_FONT_WEIGHT_SEMI_BOLD, 14 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    t.fHint = MakeFormat(text, DWRITE_FONT_WEIGHT_NORMAL, 12 * s, DWRITE_TEXT_ALIGNMENT_TRAILING);
    t.fChevron = MakeFormat(icons, DWRITE_FONT_WEIGHT_NORMAL, 12 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    if (!t.fTitle || !t.fDetail || !t.fGlyph || !t.fClose || !t.fHead || !t.fBody || !t.fBodyCenter || !t.fBold ||
        !t.fHint || !t.fChevron)
        return false;
    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    t.fTitleC = MakeFormat(text, DWRITE_FONT_WEIGHT_SEMI_BOLD, 14 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    t.fDetailC = MakeFormat(text, DWRITE_FONT_WEIGHT_NORMAL, 12 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    t.fBadge = MakeFormat(text, DWRITE_FONT_WEIGHT_SEMI_BOLD, 11 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    t.fBadgeGlyph = MakeFormat(icons, DWRITE_FONT_WEIGHT_NORMAL, 12 * s, DWRITE_TEXT_ALIGNMENT_CENTER);
    if (!t.fTitleC || !t.fDetailC || !t.fBadge || !t.fBadgeGlyph) return false;
    t.dw->CreateEllipsisTrimmingSign(t.fDetail.Get(), &t.ellipsis);
    for (auto* f : {t.fTitle.Get(), t.fDetail.Get(), t.fHead.Get(), t.fBody.Get(), t.fHint.Get(), t.fTitleC.Get(),
                    t.fDetailC.Get()})
        f->SetTrimming(&trim, t.ellipsis.Get());
    D2D1_STROKE_STYLE_PROPERTIES1 sp{D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND};
    ComPtr<ID2D1StrokeStyle1> round;
    if (SUCCEEDED(t.factory->CreateStrokeStyle(sp, nullptr, 0, &round))) t.round = round;
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&t.wic));
    if (stage) {
        if (SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1GaussianBlur, &t.bgBlur))) {
            t.bgBlur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
            t.bgBlur->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, static_cast<UINT32>(1) /* balanced */);
            t.bgBlur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, 6.0f * s);
        }
        if (SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1Shadow, &t.itemShadow)))
            t.itemShadow->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION, static_cast<UINT32>(2) /* quality */);
    }

    t.dc->CreateSolidColorBrush(Rgba(0), &t.brush);
    if (SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1Crop, &t.crop)) &&
        SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1GaussianBlur, &t.blur)) &&
        SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1Saturation, &t.saturate))) {
        t.crop->SetValue(D2D1_CROP_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        t.blur->SetInputEffect(0, t.crop.Get());
        t.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        t.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, static_cast<UINT32>(2) /* quality */);
        t.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, t.glassBlur * s);
        t.saturate->SetInputEffect(0, t.blur.Get());
        t.saturate->SetValue(0u, 1.15f);
    } else {
        t.crop.Reset();
    }
    auto tprops = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_TARGET,
                                          D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
                                          96, 96);
    if (SUCCEEDED(t.dc->CreateBitmap(D2D1::SizeU(t.winW, t.winH), nullptr, 0, tprops, &t.shapeBmp)) &&
        SUCCEEDED(t.dc->CreateBitmap(D2D1::SizeU(t.winW, t.winH), nullptr, 0, tprops, &t.shadow)) &&
        SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1Shadow, &t.shadowWide)) &&
        SUCCEEDED(t.dc->CreateEffect(CLSID_D2D1Shadow, &t.shadowNear))) {
        t.shadowWide->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION, static_cast<UINT32>(2) /* quality */);
        t.shadowNear->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION, static_cast<UINT32>(2) /* quality */);
        t.shadowWide->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 9.0f * s);
        t.shadowWide->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.46f));
        t.shadowNear->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 1.5f * s);
        t.shadowNear->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.30f));
    }
    const double tm3 = NowMs();
    SetCardHeight(float(cardH));
    if (fast) {
        DXGI_ADAPTER_DESC1 ad{};
        fast->GetDesc1(&ad);
        Log(L"janela: GPU %ls", ad.Description);
    }
    if (!g_snaps.empty())
        Log(L"janela: d3d/d2d %.0f, swap/dcomp %.0f, fontes/efeitos %.0f, sombra %.0f ms", tm1 - tm0, tm2 - tm1,
            tm3 - tm2, NowMs() - tm3);
    return true;
}

// A placa nunca pode morrer dentro do FreeLibrary: o driver espera as linhas dele acabarem, elas esperam a trava do carregador, que é nossa, e o
// Explorer inteiro para (P-048). Por isso a última referência sai daqui, no fim do LvStageRun; se algum global ainda segura a placa, ela fica viva
// de propósito e o log avisa.
void LetGpuGo() {
    ID3D11Device* gpu = g_gpu.Detach();
    if (!gpu) return;
    gpu->AddRef();
    if (const ULONG left = gpu->Release(); left > 1) Log(L"gpu: erro, %lu referência(s) esquecida(s); a placa fica viva", left - 1);
    else gpu->Release();
}

void ReleaseWin() {
    g_cardWnd = nullptr;
    WatchScreen(false);
    StopCapture();
    if (t.hwnd) DestroyWindow(t.hwnd);
    // As remoções do DirectComposition esperam o próximo Commit; sem ele a placa de vídeo inteira fica viva (P-043, P-047).
    const ComPtr<IDCompositionDevice> dcomp = t.dcomp;
    t = Win{};
    if (dcomp) dcomp->Commit();
}

void BeginFrame() {
    {
        t.drawing.Reset();
        t.back.Reset();
        t.surfOk = SUCCEEDED(t.surf->BeginDraw(nullptr, IID_PPV_ARGS(&t.drawing), &t.surfOff));
        if (t.surfOk) {
            auto props = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
            if (FAILED(t.dc->CreateBitmapFromDxgiSurface(t.drawing.Get(), &props, &t.back))) {
                t.surf->EndDraw();
                t.surfOk = false;
            }
        }
        // Se a superfície não abriu, o quadro é desenhado num rascunho e descartado.
        t.dc->SetTarget(t.surfOk ? static_cast<ID2D1Image*>(t.back.Get()) : t.shapeBmp.Get());
        const POINT off = t.surfOk ? t.surfOff : POINT{0, 0};
        t.base = D2D1::Matrix3x2F::Translation(float(off.x), float(off.y));
        t.dc->BeginDraw();
        t.dc->SetTransform(D2D1::Matrix3x2F::Identity());
        t.dc->PushAxisAlignedClip({float(off.x), float(off.y), float(off.x + t.winW), float(off.y + t.winH)},
                                  D2D1_ANTIALIAS_MODE_ALIASED);
        t.dc->Clear(D2D1::ColorF(0, 0, 0, 0));
        t.dc->SetTransform(t.base);
    }
}

void PushCard(float opacity, float scale, float dy) {
    const D2D1_POINT_2F pivot{(t.card.left + t.card.right) / 2, t.card.bottom};
    t.dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale, pivot) * D2D1::Matrix3x2F::Translation(0, dy) * t.base);
    t.dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                           D2D1::IdentityMatrix(), opacity),
                    nullptr);
}

void PopCard() {
    t.dc->PopLayer();
    t.dc->SetTransform(t.base);
}


void SaveTexture(const std::wstring& path, ID3D11Texture2D* buf, POINT off, int w, int h) {
    ComPtr<ID3D11Texture2D> staging;
    if (!t.wic) return;
    D3D11_TEXTURE2D_DESC d{};
    buf->GetDesc(&d);
    d.Width = w;
    d.Height = h;
    d.Usage = D3D11_USAGE_STAGING;
    d.BindFlags = 0;
    d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    d.MiscFlags = 0;
    if (FAILED(t.d3d->CreateTexture2D(&d, nullptr, &staging))) return;
    const D3D11_BOX box{UINT(off.x), UINT(off.y), 0, UINT(off.x + w), UINT(off.y + h), 1};
    t.ctx->CopySubresourceRegion(staging.Get(), 0, 0, 0, 0, buf, 0, &box);
    D3D11_MAPPED_SUBRESOURCE m{};
    if (FAILED(t.ctx->Map(staging.Get(), 0, D3D11_MAP_READ, 0, &m))) return;
    std::vector<BYTE> px(size_t(d.Width) * d.Height * 4);
    for (UINT y = 0; y < d.Height; y++) {
        const BYTE* src = static_cast<const BYTE*>(m.pData) + size_t(y) * m.RowPitch;
        BYTE* dst = px.data() + size_t(y) * d.Width * 4;
        for (UINT x = 0; x < d.Width; x++) {
            // Sobre um cinza médio, para ver o que é transparente.
            const float a = src[x * 4 + 3] / 255.0f;
            for (int c = 0; c < 3; c++) dst[x * 4 + c] = BYTE(std::min(255.0f, src[x * 4 + c] + 0x50 * (1 - a)));
            dst[x * 4 + 3] = 255;
        }
    }
    t.ctx->Unmap(staging.Get(), 0);
    ComPtr<IWICBitmap> bmp;
    ComPtr<IWICStream> stream;
    ComPtr<IWICBitmapEncoder> enc;
    ComPtr<IWICBitmapFrameEncode> frame;
    if (FAILED(t.wic->CreateBitmapFromMemory(d.Width, d.Height, GUID_WICPixelFormat32bppBGRA, d.Width * 4,
                                             UINT(px.size()), px.data(), &bmp)) ||
        FAILED(t.wic->CreateStream(&stream)) || FAILED(stream->InitializeFromFilename(path.c_str(), GENERIC_WRITE)) ||
        FAILED(t.wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) ||
        FAILED(enc->Initialize(stream.Get(), WICBitmapEncoderNoCache)) || FAILED(enc->CreateNewFrame(&frame, nullptr)) ||
        FAILED(frame->Initialize(nullptr)) || FAILED(frame->WriteSource(bmp.Get(), nullptr)))
        return;
    frame->Commit();
    enc->Commit();
}

void SaveBackBuffer(const std::wstring& path) {
    ComPtr<ID3D11Texture2D> buf;
    if (t.surfOk && SUCCEEDED(t.drawing.As(&buf))) SaveTexture(path, buf.Get(), t.surfOff, t.winW, t.winH);
}

// O quadro desenhado agora é igual ao último conferido? Até 2 em 255 conta como igual: a superfície alterna entre
// dois buffers, e o desfoque arredonda diferente em cada um. O conferido só troca quando difere: uma mudança
// lenta soma até passar disso.
bool SameAsSeen() {
    ComPtr<ID3D11Texture2D> buf;
    if (!t.surfOk || FAILED(t.drawing.As(&buf))) return false;
    if (!t.probe) {
        D3D11_TEXTURE2D_DESC d{};
        buf->GetDesc(&d);
        d.Width = t.winW;
        d.Height = t.winH;
        d.Usage = D3D11_USAGE_STAGING;
        d.BindFlags = d.MiscFlags = 0;
        d.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(t.d3d->CreateTexture2D(&d, nullptr, &t.probe))) return false;
    }
    const D3D11_BOX box{UINT(t.surfOff.x), UINT(t.surfOff.y), 0, UINT(t.surfOff.x + t.winW), UINT(t.surfOff.y + t.winH), 1};
    t.ctx->CopySubresourceRegion(t.probe.Get(), 0, 0, 0, 0, buf.Get(), 0, &box);
    D3D11_MAPPED_SUBRESOURCE m{};
    if (FAILED(t.ctx->Map(t.probe.Get(), 0, D3D11_MAP_READ, 0, &m))) return false;
    const size_t row = size_t(t.winW) * 4;
    bool same = t.seen.size() == row * t.winH;
    t.seen.resize(row * t.winH);
    for (int y = 0; y < t.winH; y++) {
        const BYTE* now = static_cast<const BYTE*>(m.pData) + size_t(y) * m.RowPitch;
        BYTE* before = t.seen.data() + size_t(y) * row;
        if (same) {
            if (!memcmp(before, now, row)) continue;
            int worst = 0;
            for (size_t i = 0; i < row; i++) worst = std::max(worst, std::abs(int(before[i]) - int(now[i])));
            if (worst <= 2) continue;
            same = false;
        }
        memcpy(before, now, row);
    }
    t.ctx->Unmap(t.probe.Get(), 0);
    return same;
}

void EndFrame() {
    double p0 = NowMs();
    t.dc->PopAxisAlignedClip();
    t.dc->EndDraw();
    g_prof[2] += NowMs() - p0;
    t.dc->SetTarget(nullptr);
    if (!g_snaps.empty() && t.now - g_snapT0 >= g_snaps.front()) {
        wchar_t temp[MAX_PATH];
        GetTempPathW(MAX_PATH, temp);
        SaveBackBuffer(std::wstring(temp) + L"lv-snap-" + std::to_wstring(int(g_snaps.front())) + L".png");
        g_snaps.erase(g_snaps.begin());
    }
    p0 = NowMs();
    t.back.Reset();
    t.same = t.check && SameAsSeen();
    if (t.surfOk) t.surf->EndDraw();
    t.drawing.Reset();
    t.surfOk = false;
    // Descansando, um quadro igual nem vai para a tela (o Commit faria o dwm compor à toa).
    if (!(t.resting && t.same && !t.alive)) t.dcomp->Commit();
    g_prof[3] += NowMs() - p0;
}

// Sombra, vidro, véu e bordas do cartão.
void DrawCardBody() {
    auto& dc = t.dc;
    const float s = t.s, radius = 8 * s;
    if (t.shadow) dc->DrawImage(t.shadow.Get());

    // Vidro: blur do que está atrás, entrando em 200 ms.
    float glass = 0;
    if (t.capValid && t.lastBmp && t.shape) {
        glass = static_cast<float>(EaseInOut((t.now - t.glassT0) / kGlassMs));
        const float sigma = 40.0f * s, pad = 3 * sigma;
        const float left = t.origin.x + t.card.left - t.monRect.left, top = t.origin.y + t.card.top - t.monRect.top;
        const float monW = float(t.monRect.right - t.monRect.left), monH = float(t.monRect.bottom - t.monRect.top);
        const float cw = t.card.right - t.card.left, ch = t.card.bottom - t.card.top;
        t.crop->SetInput(0, t.lastBmp.Get());
        t.crop->SetValue(D2D1_CROP_PROP_RECT,
                         D2D1::RectF(std::max(0.0f, left - pad), std::max(0.0f, top - pad),
                                     std::min(monW, left + cw + pad), std::min(monH, top + ch + pad)));
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), t.shape.Get(), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                             D2D1::IdentityMatrix(), glass),
                      nullptr);
        t.brush->SetColor(Rgba(0x121212));
        dc->FillRectangle(t.card, t.brush.Get());
        dc->DrawImage(t.saturate.Get(), D2D1::Point2F(t.card.left - left, t.card.top - top));
        dc->PopLayer();
        t.crop->SetInput(0, nullptr);
    }
    // Véu grafite liso: opaco sem vidro, o do tema (74%) com ele.
    t.brush->SetColor(Rgba(glass > 0.5f ? t.glassTint : 0x1C1C1C, 0.97f + (t.glassVeil - 0.97f) * glass));
    dc->FillRoundedRectangle({t.card, radius, radius}, t.brush.Get());
    t.brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{t.card.left + 0.5f, t.card.top + 0.5f, t.card.right - 0.5f, t.card.bottom - 0.5f},
                              radius, radius},
                             t.brush.Get(), 1.0f);
    if (t.edge)
        dc->DrawRoundedRectangle({{t.card.left + 1.5f, t.card.top + 1.5f, t.card.right - 1.5f, t.card.bottom - 1.5f},
                                  radius - 1, radius - 1},
                                 t.edge.Get(), 1.0f);
}

// Começa o quadro de uma janela-cartão: abrir/fechar e o corpo do cartão.
void BeginCard() {
    const double open = EaseInOut((t.now - t.openT0) / kOpenMs);
    const double close = t.closeT0 >= 0 ? EaseInOut((t.now - t.closeT0) / kCloseMs) : 0.0;
    BeginFrame();
    PushCard(static_cast<float>(open * (1 - close)) * t.cardAlpha, static_cast<float>((0.96 + 0.04 * open) * (1 - 0.02 * close)),
             static_cast<float>((1 - open) * 6 * t.s));
    DrawCardBody();
}

void EndCard() {
    PopCard();
    EndFrame();
}

void Text(const std::wstring& text, IDWriteTextFormat* format, D2D1_RECT_F r, D2D1_COLOR_F color) {
    if (text.empty()) return;
    t.brush->SetColor(color);
    t.dc->DrawText(text.c_str(), static_cast<UINT32>(text.size()), format, r, t.brush.Get());
}

void DrawCloseButton() {
    const D2D1_RECT_F x = t.CloseRect();
    if (t.hoverX) {
        t.brush->SetColor(Rgba(0xFFFFFF, 0.09f));
        t.dc->FillRoundedRectangle({x, 4 * t.s, 4 * t.s}, t.brush.Get());
    }
    Text(std::wstring(1, wchar_t(0xE8BB)), t.fClose.Get(), x, Rgba(0xFFFFFF, t.hoverX ? 0.95f : 0.7f));
}

// Um quadro por vsync: espera a swap chain aceitar o próximo, atende a fila
// de mensagens no meio. `step(dt)` desenha e devolve false para encerrar.
template <class F>
void RunLoop(F step) {
    double last = NowMs();
    // Ritmo dos quadros: intervalo médio e o pior, para conferir os 180 Hz sem travadas.
    int frames = 0, slow = 0;
    double sum = 0, worst = 0, work = 0, workWorst = 0;
    std::array<int, 1000> paces{};  // Em passos de 0,05 ms: o ritmo típico (a mediana), sem o peso da abertura.
    struct Report {
        int& frames; int& slow; double& sum; double& worst; double& work; double& workWorst; std::array<int, 1000>& paces;
        ~Report() {
            size_t mid = 0;
            for (int left = frames / 2; mid + 1 < paces.size() && (left -= paces[mid]) > 0;) mid++;
            if (frames > 1)
                Log(L"quadros: %d, média %.2f ms (%.0f fps), típico %.0f fps, pior %.2f ms, %d acima de 1,5 quadro; "
                    L"trabalho por quadro %.2f ms (pior %.2f)",
                    frames, sum / (frames - 1), 1000.0 * (frames - 1) / sum, 1000.0 / ((mid + 0.5) * 0.05), worst, slow,
                    work / frames, workWorst);
            if (frames > 1)
                Log(L"perfil/quadro: captura %.2f, cursor+lógica %.2f, EndDraw %.2f, entrega %.2f ms",
                    g_prof[0] / frames, g_prof[1] / frames, g_prof[2] / frames, g_prof[3] / frames);
        }
    } report{frames, slow, sum, worst, work, workWorst, paces};
    using WaitClockFn = DWORD(WINAPI*)(UINT, const HANDLE*, DWORD);
    static const auto waitClock = reinterpret_cast<WaitClockFn>(
        GetProcAddress(GetModuleHandleW(L"dcomp.dll"), "DCompositionWaitForCompositorClock"));
    // Em alguns processos (um Explorer aberto por um processo elevado, por exemplo) a espera pelo
    // relógio do compositor volta na hora: o laço giraria a milhares de quadros por segundo. Se isso
    // se repete, a espera passa a ser o DwmFlush (a próxima composição, o vsync); se nem ele espera,
    // um timer de alta resolução no ritmo do monitor.
    int pacing = waitClock ? 0 : 1;  // 0 relógio, 1 DwmFlush, 2 timer.
    int instant = 0;
    HANDLE timer = nullptr;
    double period = 1000.0 / 179.961, due = 0;
    struct TimerGuard {
        HANDLE& h;
        ~TimerGuard() {
            if (h) CloseHandle(h);
        }
    } timerGuard{timer};
    // O descanso: um cartão parado refazia 180 quadros iguais por segundo (medido em 21/12: 28 a 43% de um núcleo no
    // cartão e 13 a 20% no dwm). Meio segundo depois da última entrada, um quadro ou outro é conferido; seis iguais
    // seguidos e o laço descansa: a entrada acorda na hora, o vidro em até 16 ms, e o resto (um trabalho que andou,
    // o cursor de texto piscando) é conferido a cada 50 ms, sem mostrar o quadro se nada mudou.
    double wokeAt = NowMs();
    int nextCheck = 0, every = 3, equal = 0;
    for (;;) {
        const bool dark = g_screenOff;
        if (dark) t.resting = false;
        const bool rested = t.resting;
        if (rested) {
            for (const double until = t.now + 50; NowMs() < until;) {
                if (MsgWaitForMultipleObjectsEx(0, nullptr, 16, QS_ALLINPUT, MWMO_INPUTAVAILABLE) != WAIT_TIMEOUT) {
                    t.resting = false;
                    equal = 0;
                    break;
                }
                if (PollCapture()) break;
            }
            t.now = NowMs();
            last = t.now - period;
        }
        // Um quadro por batida do compositor (180 Hz), atendendo as mensagens entre elas.
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            wokeAt = NowMs();
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (rested) {
            // Já esperou: o primeiro quadro depois do descanso sai na hora.
        } else if (dark) {
            // Ninguém vendo e sem vblank para esperar: só o passo do trabalho. Acesa, volta ao relógio.
            MsgWaitForMultipleObjectsEx(0, nullptr, 100, QS_ALLINPUT, 0);
            pacing = waitClock ? 0 : 1;
            instant = 0;
        } else if (pacing == 0 && waitClock(0, nullptr, 100) == WAIT_FAILED) {
            pacing = 1;
        }
        if (!dark && !rested && pacing == 1) DwmFlush();
        if (!dark && !rested && pacing == 2) {
            // Até o próximo quadro no ritmo do monitor, sem acumular atraso.
            due = std::max(due + period, NowMs());
            const double wait = due - NowMs();
            if (timer && wait > 0) {
                LARGE_INTEGER when;
                when.QuadPart = -static_cast<LONGLONG>(wait * 10000.0);
                SetWaitableTimer(timer, &when, 0, nullptr, nullptr, FALSE);
                WaitForSingleObject(timer, 100);
            }
        }
        t.now = NowMs();
        const double raw = t.now - last;
        if (!dark && pacing < 2 && frames > 0 && (raw < 1.5 ? ++instant : (instant = 0)) >= 8) {
            instant = 0;
            if (++pacing == 2) {
                timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
                DWM_TIMING_INFO ti{sizeof(ti)};
                if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &ti)) && ti.rateRefresh.uiNumerator &&
                    ti.rateRefresh.uiDenominator)
                    period = 1000.0 * ti.rateRefresh.uiDenominator / ti.rateRefresh.uiNumerator;
                due = t.now;
            }
            Log(L"espera do quadro volta na hora aqui: %ls", pacing == 1 ? L"DwmFlush" : L"timer no ritmo do monitor");
        }
        double dt = std::min(raw, 100.0);
        last = t.now;
        if (dark || rested) {
            // Fora da conta do ritmo.
        } else if (frames++ > 0) {
            sum += raw;
            paces[std::min(paces.size() - 1, size_t(raw / 0.05))]++;
            worst = std::max(worst, raw);
            if (raw > 1.5 * 1000.0 / 179.961) slow++;
        } else {
            frames = 1;
        }
        if (t.closeT0 >= 0 && t.now - t.closeT0 >= kCloseMs) break;
        double before[4];
        std::copy(g_prof, g_prof + 4, before);
        double p0 = NowMs();
        PollCapture();
        g_prof[0] += NowMs() - p0;
        t.alive = false;
        t.check = t.rests && !dark && (t.resting || (t.now - wokeAt > 500 && --nextCheck <= 0));
        const bool more = step(dt);
        if (t.check) {
            const bool same = t.same && !t.alive && t.closeT0 < 0;
            every = same || t.resting ? 3 : std::min(every * 2, 45);
            nextCheck = every;
            equal = same ? equal + 1 : 0;
            t.resting = equal >= 6;
        }
        const double spent = NowMs() - t.now;
        if (!dark && !rested) {
            work += spent;
            workWorst = std::max(workWorst, spent);
        }
        if (g_slowLog && (spent > 6 || raw > 9))
            Log(L"quadro lento: trabalho %.1f ms (captura %.1f, lógica %.1f, EndDraw %.1f, entrega %.1f), intervalo %.1f "
                L"ms, em %.0f ms",
                spent, g_prof[0] - before[0], g_prof[1] - before[1], g_prof[2] - before[2], g_prof[3] - before[3], raw,
                t.now - g_snapT0);
        if (!more) break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// "Mais opções…": formato e ajustes em listas suspensas, no mesmo vidro.

// Os destinos que servem para todos os arquivos (a mesma regra do menu).
std::vector<std::wstring> TargetsFor(const std::vector<std::wstring>& files) {
    std::vector<std::wstring> out;
    bool allImages = true;
    for (size_t i = 0; i < files.size(); i++) {
        const std::wstring ext = ExtOf(files[i]);
        std::vector<std::wstring> all;
        switch (KindOf(files[i])) {
            case kImage: all = {L"png", L"jpg", L"heic", L"bmp", L"tiff", L"ico", L"pdf"}; break;
            case kPdf: all = {L"png", L"jpg", L"docx", L"txt", L"pdfsmall"}; break;
            case kWord: all = {L"pdf", L"docx", L"txt"}; break;
            case kExcel:
            case kSlides:
            case kWeb: all = {L"pdf"}; break;
            case kVideo: all = {L"mp4", L"gif", L"mp3", L"m4a"}; break;
            case kAudio: all = {L"mp3", L"m4a", L"wav"}; break;
            default: break;
        }
        allImages = allImages && KindOf(files[i]) == kImage;
        std::erase_if(all, [&](const std::wstring& t) {
            if (t == L"jpg") return ext == L".jpg" || ext == L".jpeg" || ext == L".jpe" || ext == L".jfif";
            if (t == L"tiff") return ext == L".tif" || ext == L".tiff";
            if (t == L"bmp") return ext == L".bmp" || ext == L".dib";
            return ext == L"." + t;
        });
        if (i == 0) out = all;
        else std::erase_if(out, [&](const std::wstring& t) { return std::find(all.begin(), all.end(), t) == all.end(); });
    }
    if (allImages && files.size() > 1) out.push_back(L"pdfmerge");
    return out;
}

enum RowId { RFormat, RSize, RQuality, RPage, RDpi, RVQuality, RVRes, RABitrate, RFolder, RCount };

struct Row {
    RowId id;
    std::wstring label;
    std::vector<std::wstring> items, hints;
};

struct OptionsState {
    std::vector<std::wstring> files, targets;
    Kind first = kOther;
    bool allImages = false;
    std::vector<Row> rows;
    int sel[RCount] = {0, 0, 1, 0, 2, 0, 0, 0, 0};  // Padrões: JPG 95, 300 DPI.
    std::wstring folder;     // Pasta escolhida em "Salvar em".
    int hoverRow = -1, hoverItem = -1, hoverBtn = 0, open = -1;
    bool keyboardItem = false;
    double listT0 = 0, listCloseT0 = -1;
    int closingList = -1;
    float cardH = 0, fromH = 0, toH = 0;
    double resizeT0 = -1e9;
    bool convert = false;
} os;

constexpr float kOptW = 440, kRowH = 44, kItemH = 32;

float OptHeight(size_t rows) { return 142 + kRowH * rows; }

std::wstring TargetText(const std::wstring& t, std::wstring* hint) {
    const bool pdfIn = os.first == kPdf;
    const size_t n = os.files.size();
    std::wstring h;
    std::wstring text;
    if (t == L"png") text = L"PNG", h = pdfIn ? L"uma por página" : L"sem perdas";
    else if (t == L"jpg") text = L"JPG", h = pdfIn ? L"uma por página" : L"menor";
    else if (t == L"bmp") text = L"BMP";
    else if (t == L"tiff") text = L"TIFF", h = L"sem perdas";
    else if (t == L"ico") text = L"ICO", h = L"ícone";
    else if (t == L"pdf") text = L"PDF", h = os.allImages && n > 1 ? L"um por imagem" : L"";
    else if (t == L"pdfmerge") text = L"Juntar em um PDF", h = std::to_wstring(n) + L" páginas";
    else if (t == L"docx") text = L"Word (DOCX)";
    else if (t == L"txt") text = L"Texto (TXT)";
    else if (t == L"mp4") text = L"MP4", h = L"H.264 · GPU";
    else if (t == L"mp3") text = L"MP3", h = L"áudio";
    else if (t == L"m4a") text = L"M4A", h = L"áudio AAC";
    else if (t == L"wav") text = L"WAV", h = L"sem perdas";
    else if (t == L"heic") text = L"HEIC", h = L"metade do tamanho";
    else if (t == L"pdfsmall") text = L"Compactar PDF", h = L"páginas como imagem";
    else if (t == L"gif") text = L"GIF", h = L"até 10 s";
    else if (t == L"fit1920" || t == L"fit1280") text = L"Reduzir para " + t.substr(3) + L" px", h = L"mesmo formato";
    else text = TargetLabel(t);  // Nunca uma linha em branco, mesmo para um destino novo.
    if (hint) *hint = h;
    return text;
}

std::wstring Target() { return os.targets[std::clamp(os.sel[RFormat], 0, int(os.targets.size()) - 1)]; }

void BuildRows() {
    os.rows.clear();
    Row f{RFormat, L"Formato", {}, {}};
    for (auto& target : os.targets) {
        std::wstring hint;
        f.items.push_back(TargetText(target, &hint));
        f.hints.push_back(hint);
    }
    os.rows.push_back(f);
    const std::wstring tg = Target();
    const bool imageOut = os.first == kImage && tg != L"ico";
    if (imageOut)
        os.rows.push_back({RSize, L"Tamanho",
                           {L"Original", L"Até 3840 px", L"Até 2560 px", L"Até 1920 px", L"Até 1280 px", L"Até 800 px"},
                           {L"", L"lado maior", L"lado maior", L"lado maior", L"lado maior", L"lado maior"}});
    if (tg == L"jpg")
        os.rows.push_back({RQuality, L"Qualidade",
                           {L"Máxima", L"Alta", L"Boa", L"Compacta"},
                           {L"100", L"95", L"85", L"75"}});
    if (os.first == kImage && (tg == L"pdf" || tg == L"pdfmerge"))
        os.rows.push_back({RPage, L"Página", {L"Do tamanho da imagem", L"A4", L"Carta"}, {L"", L"210 × 297 mm", L"8,5 × 11 pol"}});
    if (os.first == kPdf && (tg == L"png" || tg == L"jpg"))
        os.rows.push_back({RDpi, L"Resolução",
                           {L"72 DPI", L"150 DPI", L"300 DPI", L"600 DPI"},
                           {L"tela", L"", L"impressão", L"arquivos grandes"}});
    if (tg == L"mp4") {
        os.rows.push_back({RVQuality, L"Qualidade",
                           {L"Alta", L"Equilibrada", L"Arquivo menor"},
                           {L"como a original", L"", L""}});
        os.rows.push_back({RVRes, L"Resolução", {L"Original", L"1080p", L"720p", L"480p"}, {L"", L"", L"", L""}});
    }
    if (tg == L"mp3" || tg == L"m4a")
        os.rows.push_back({RABitrate, L"Qualidade",
                           {L"Máxima", L"192 kbps", L"128 kbps", L"96 kbps"},
                           {tg == L"mp3" ? L"320 kbps" : L"192 kbps", L"", L"", L""}});
    Row folder{RFolder, L"Salvar em", {L"Mesma pasta"}, {L""}};
    if (!os.folder.empty()) {
        folder.items.push_back(NameOf(os.folder).empty() ? os.folder : NameOf(os.folder));
        folder.hints.push_back(L"");
    }
    folder.items.push_back(L"Escolher pasta…");
    folder.hints.push_back(L"");
    os.rows.push_back(folder);
    for (auto& r : os.rows) os.sel[r.id] = std::clamp(os.sel[r.id], 0, int(r.items.size()) - 1);
    float h = OptHeight(os.rows.size()) * t.s;
    if (os.cardH == 0) {
        os.cardH = os.fromH = os.toH = h;
    } else if (h != os.toH) {
        os.fromH = os.cardH;
        os.toH = h;
        os.resizeT0 = t.now;
    }
}

void ApplyOptions(std::wstring& target) {
    target = Target();
    static const int sides[] = {0, 3840, 2560, 1920, 1280, 800};
    static const float qualities[] = {1.0f, 0.95f, 0.85f, 0.75f};
    static const double dpis[] = {72, 150, 300, 600};
    static const UINT32 heights[] = {0, 1080, 720, 480};
    static const UINT32 audio[] = {0, 24000, 16000, 12000};
    for (auto& r : os.rows) {
        const int v = os.sel[r.id];
        switch (r.id) {
            case RSize: g_opt.maxSide = sides[v]; break;
            case RQuality: g_opt.jpgQuality = qualities[v]; break;
            case RPage: g_opt.pageSize = v; break;
            case RDpi: g_opt.pdfDpi = dpis[v]; break;
            case RVQuality:
                g_opt.videoFactor = v == 0 ? 0.12 : v == 1 ? 0.07 : 0.04;
                g_opt.videoKeepSource = v == 0;
                break;
            case RVRes: g_opt.videoHeight = heights[v]; break;
            case RABitrate: g_opt.audioBps = audio[v]; break;
            case RFolder: g_opt.outDir = !os.folder.empty() && v == 1 ? os.folder : L""; break;
            default: break;
        }
    }
}

// Geometria (pixels da janela).
D2D1_RECT_F FieldRect(size_t i) {
    const float s = t.s, top = t.card.top + (78 + kRowH * i + 6) * s;
    return {t.card.left + 150 * s, top, t.card.right - 20 * s, top + kItemH * s};
}
D2D1_RECT_F ButtonRect(int which) {  // 1 Cancelar, 2 Converter.
    const float s = t.s, bottom = t.card.bottom - 20 * s, top = bottom - 32 * s;
    const float right = t.card.right - 20 * s;
    if (which == 2) return {right - 120 * s, top, right, bottom};
    return {right - 120 * s - 8 * s - 100 * s, top, right - 128 * s, bottom};
}
D2D1_RECT_F ListRect(int row) {
    const float s = t.s;
    D2D1_RECT_F f = FieldRect(row);
    const float h = (os.rows[row].items.size() * kItemH + 8) * s;
    D2D1_RECT_F r{f.left, f.bottom + 4 * s, f.right, f.bottom + 4 * s + h};
    if (r.bottom > t.card.bottom - 8 * s) r = {f.left, f.top - 4 * s - h, f.right, f.top - 4 * s};
    if (r.top < t.card.top + 8 * s) r = {f.left, t.card.top + 8 * s, f.right, t.card.top + 8 * s + h};
    return r;
}
D2D1_RECT_F ItemRect(int row, size_t i) {
    D2D1_RECT_F l = ListRect(row);
    const float s = t.s, top = l.top + (4 + kItemH * i) * s;
    return {l.left + 4 * s, top, l.right - 4 * s, top + kItemH * s};
}

void PickFolder() {
    ComPtr<IFileOpenDialog> dlg;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dlg)))) return;
    FILEOPENDIALOGOPTIONS o = 0;
    dlg->GetOptions(&o);
    dlg->SetOptions(o | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
    dlg->SetTitle(L"Salvar as conversões em");
    ComPtr<IShellItem> start;
    std::wstring from = os.folder.empty() ? DirOf(os.files[0]) : os.folder;
    if (SUCCEEDED(SHCreateItemFromParsingName(from.c_str(), nullptr, IID_PPV_ARGS(&start)))) dlg->SetFolder(start.Get());
    ComPtr<IShellItem> item;
    PWSTR path = nullptr;
    if (SUCCEEDED(dlg->Show(t.hwnd)) && SUCCEEDED(dlg->GetResult(&item)) &&
        SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
        os.folder = path;
        CoTaskMemFree(path);
        os.sel[RFolder] = 1;
    }
    BuildRows();
}

void CloseList() {
    if (os.open < 0) return;
    os.closingList = os.open;
    os.listCloseT0 = t.now;
    os.open = -1;
    os.hoverItem = -1;
}

void Choose(int row, int item) {
    const Row& r = os.rows[row];
    const bool pick = r.id == RFolder && item == int(r.items.size()) - 1;
    CloseList();
    if (pick) {
        PickFolder();
        return;
    }
    os.sel[r.id] = item;
    if (r.id == RFormat) BuildRows();
}

void Finish(bool convert) {
    os.convert = convert;
    CloseList();
    StartClose();
}

void UpdateHover(POINT p) {
    os.hoverRow = -1;
    os.hoverBtn = 0;
    if (os.open >= 0) {
        if (!os.keyboardItem || InRect(p, ListRect(os.open))) {
            os.hoverItem = -1;
            for (size_t i = 0; i < os.rows[os.open].items.size(); i++)
                if (InRect(p, ItemRect(os.open, i))) os.hoverItem = int(i);
            os.keyboardItem = false;
        }
        return;
    }
    for (size_t i = 0; i < os.rows.size(); i++)
        if (InRect(p, FieldRect(i))) os.hoverRow = int(i);
    if (InRect(p, ButtonRect(1))) os.hoverBtn = 1;
    if (InRect(p, ButtonRect(2))) os.hoverBtn = 2;
}

LRESULT CALLBACK OptionsProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (DragCard(hwnd, msg, wp)) return 0;
    switch (msg) {
        case WM_NCHITTEST: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(hwnd, &p);
            if (!InCard(p)) return HTTRANSPARENT;
            // O cabeçalho arrasta a janela.
            if (os.open < 0 && p.y < t.card.top + 70 * t.s && !InRect(p, t.CloseRect())) return HTCAPTION;
            return HTCLIENT;
        }
        case WM_MOUSEMOVE: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            t.hoverX = InRect(p, t.CloseRect());
            UpdateHover(p);
            if (!t.tracking) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                t.tracking = TrackMouseEvent(&tme);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            t.hoverX = t.tracking = false;
            os.hoverRow = -1;
            os.hoverBtn = 0;
            if (!os.keyboardItem) os.hoverItem = -1;
            return 0;
        case WM_LBUTTONDOWN: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            if (os.open >= 0) {
                const int row = os.open;
                if (InRect(p, ListRect(row))) {
                    for (size_t i = 0; i < os.rows[row].items.size(); i++)
                        if (InRect(p, ItemRect(row, i))) Choose(row, int(i));
                } else {
                    CloseList();  // Clique fora só fecha a lista.
                }
                return 0;
            }
            for (size_t i = 0; i < os.rows.size(); i++) {
                if (InRect(p, FieldRect(i))) {
                    os.open = int(i);
                    os.hoverItem = os.sel[os.rows[i].id];
                    os.keyboardItem = true;
                    os.listT0 = t.now;
                    return 0;
                }
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            if (os.open >= 0) return 0;
            if (InRect(p, t.CloseRect()) || InRect(p, ButtonRect(1))) Finish(false);
            else if (InRect(p, ButtonRect(2))) Finish(true);
            return 0;
        }
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) {
                if (os.open >= 0) CloseList();
                else Finish(false);
            } else if (wp == VK_RETURN) {
                if (os.open >= 0 && os.hoverItem >= 0) Choose(os.open, os.hoverItem);
                else if (os.open >= 0) CloseList();
                else Finish(true);
            } else if ((wp == VK_DOWN || wp == VK_UP) && os.open >= 0) {
                const int n = int(os.rows[os.open].items.size());
                int i = os.hoverItem < 0 ? os.sel[os.rows[os.open].id] : os.hoverItem;
                os.hoverItem = (i + (wp == VK_DOWN ? 1 : n - 1)) % n;
                os.keyboardItem = true;
            }
            return 0;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_ARROW));
            return TRUE;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void DrawList(int row, float k) {
    if (row < 0 || row >= int(os.rows.size())) return;
    auto& dc = t.dc;
    const float s = t.s, r4 = 4 * s, r8 = 8 * s;
    const Row& r = os.rows[row];
    D2D1_RECT_F l = ListRect(row);
    const bool below = l.top > FieldRect(row).top;
    const float slide = (1 - k) * 4 * s * (below ? -1 : 1);
    dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                         D2D1::IdentityMatrix(), k),
                  nullptr);
    D2D1::Matrix3x2F base;
    dc->GetTransform(&base);
    dc->SetTransform(D2D1::Matrix3x2F::Translation(0, slide) * base);
    // Sombra simples em camadas e painel quase opaco.
    for (int i = 3; i >= 1; i--) {
        t.brush->SetColor(Rgba(0, 0.10f));
        dc->FillRoundedRectangle({{l.left - i * s, l.top - i * s + 2 * s, l.right + i * s, l.bottom + i * s + 3 * s},
                                  r8 + i * s, r8 + i * s},
                                 t.brush.Get());
    }
    t.brush->SetColor(Rgba(0x262626, 0.98f));
    dc->FillRoundedRectangle({l, r8, r8}, t.brush.Get());
    t.brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{l.left + 0.5f, l.top + 0.5f, l.right - 0.5f, l.bottom - 0.5f}, r8, r8}, t.brush.Get());
    t.brush->SetColor(Rgba(0xFFFFFF, 0.08f));
    dc->DrawRoundedRectangle({{l.left + 1.5f, l.top + 1.5f, l.right - 1.5f, l.bottom - 1.5f}, r8 - 1, r8 - 1},
                             t.brush.Get());
    for (size_t i = 0; i < r.items.size(); i++) {
        D2D1_RECT_F it = ItemRect(row, i);
        const bool hot = int(i) == (row == os.open ? os.hoverItem : -1);
        const bool chosen = int(i) == os.sel[r.id] && !(r.id == RFolder && i + 1 == r.items.size());
        if (hot) {
            t.brush->SetColor(Rgba(t.accent));
            dc->FillRoundedRectangle({it, r4, r4}, t.brush.Get());
        }
        if (chosen)
            Text(std::wstring(1, wchar_t(0xE73E)), t.fChevron.Get(), {it.left, it.top, it.left + 28 * s, it.bottom},
                     hot ? Rgba(0xFFFFFF) : Rgba(t.accent));
        Text(r.items[i], t.fBody.Get(), {it.left + 28 * s, it.top, it.right - 10 * s, it.bottom},
                 Rgba(0xFFFFFF, 0.95f));
        if (i < r.hints.size())
            Text(r.hints[i], t.fHint.Get(), {it.left + 120 * s, it.top, it.right - 10 * s, it.bottom},
                     Rgba(0xFFFFFF, hot ? 0.85f : 0.5f));
    }
    dc->SetTransform(base);
    dc->PopLayer();
}

bool OptionsStep(double) {
    // Altura do cartão acompanha o número de linhas, devagar-rápido-devagar.
    const double k = EaseInOut((t.now - os.resizeT0) / kResizeMs);
    const float h = os.fromH + float(k) * (os.toH - os.fromH);
    if (std::abs(h - os.cardH) > 0.25f || (k >= 1 && os.cardH != os.toH)) {
        os.cardH = k >= 1 ? os.toH : h;
        SetCardHeight(os.cardH);
    }
    auto& dc = t.dc;
    const float s = t.s, r4 = 4 * s;
    BeginCard();
    Text(L"Converter", t.fHead.Get(), {t.card.left + 20 * s, t.card.top + 20 * s, t.card.right - 48 * s, t.card.top + 44 * s},
             Rgba(0xFFFFFF, 0.95f));
    std::wstring sub = os.files.size() == 1 ? NameOf(os.files[0]) : std::to_wstring(os.files.size()) + L" arquivos";
    Text(sub, t.fDetail.Get(), {t.card.left + 20 * s, t.card.top + 44 * s, t.card.right - 20 * s, t.card.top + 62 * s},
             Rgba(0xFFFFFF, 0.62f));
    DrawCloseButton();
    // As linhas que sobram enquanto o cartão encolhe ficam recortadas.
    dc->PushAxisAlignedClip(t.card, D2D1_ANTIALIAS_MODE_ALIASED);
    for (size_t i = 0; i < os.rows.size(); i++) {
        const Row& r = os.rows[i];
        D2D1_RECT_F f = FieldRect(i);
        Text(r.label, t.fBody.Get(), {t.card.left + 20 * s, f.top, f.left - 8 * s, f.bottom}, Rgba(0xFFFFFF, 0.82f));
        const bool hot = int(i) == os.hoverRow, isOpen = int(i) == os.open;
        t.brush->SetColor(Rgba(0xFFFFFF, isOpen ? 0.11f : hot ? 0.09f : 0.06f));
        dc->FillRoundedRectangle({f, r4, r4}, t.brush.Get());
        t.brush->SetColor(Rgba(0xFFFFFF, isOpen ? 0.16f : 0.09f));
        dc->DrawRoundedRectangle({{f.left + 0.5f, f.top + 0.5f, f.right - 0.5f, f.bottom - 0.5f}, r4, r4}, t.brush.Get());
        const int v = os.sel[r.id];
        Text(r.items[v], t.fBody.Get(), {f.left + 12 * s, f.top, f.right - 36 * s, f.bottom}, Rgba(0xFFFFFF, 0.95f));
        if (v < int(r.hints.size()))
            Text(r.hints[v], t.fHint.Get(), {f.left + 110 * s, f.top, f.right - 34 * s, f.bottom},
                     Rgba(0xFFFFFF, 0.5f));
        Text(std::wstring(1, wchar_t(0xE70D)), t.fChevron.Get(), {f.right - 32 * s, f.top, f.right - 8 * s, f.bottom},
                 Rgba(0xFFFFFF, 0.7f));
    }
    dc->PopAxisAlignedClip();
    // Botões.
    D2D1_RECT_F c = ButtonRect(1), v = ButtonRect(2);
    t.brush->SetColor(Rgba(0xFFFFFF, os.hoverBtn == 1 ? 0.12f : 0.07f));
    dc->FillRoundedRectangle({c, r4, r4}, t.brush.Get());
    Text(L"Cancelar", t.fBodyCenter.Get(), c, Rgba(0xFFFFFF, 0.92f));
    t.brush->SetColor(Rgba(t.accent));
    dc->FillRoundedRectangle({v, r4, r4}, t.brush.Get());
    if (os.hoverBtn == 2) {
        t.brush->SetColor(Rgba(0xFFFFFF, 0.10f));
        dc->FillRoundedRectangle({v, r4, r4}, t.brush.Get());
    }
    Text(L"Converter", t.fBold.Get(), v, Rgba(0xFFFFFF));
    // Lista aberta por cima de tudo; a que fecha some em 80 ms.
    if (os.closingList >= 0) {
        double kc = (t.now - os.listCloseT0) / kCloseMs;
        if (kc >= 1) os.closingList = -1;
        else DrawList(os.closingList, float(1 - EaseInOut(kc)));
    }
    if (os.open >= 0) DrawList(os.open, float(EaseInOut((t.now - os.listT0) / kListMs)));
    EndCard();
    return true;
}

// Devolve true se o usuário escolheu Converter (com `target` e g_opt prontos).
bool RunOptions(HINSTANCE inst, const std::vector<std::wstring>& files, std::wstring& target) {
    os.files = files;
    os.targets = TargetsFor(files);
    if (os.targets.empty()) {
        MessageBoxW(nullptr, L"Estes arquivos não têm um formato em comum para converter.", L"Converter",
                    MB_ICONINFORMATION);
        return false;
    }
    os.first = KindOf(files[0]);
    os.allImages = std::all_of(files.begin(), files.end(), [](auto& f) { return KindOf(f) == kImage; });
    // A janela nasce com a altura máxima possível; o cartão tem a da escolha atual.
    size_t maxRows = 5;
    os.rows.clear();
    t.s = 1;  // BuildRows precisa da escala: provisória até a janela existir.
    BuildRows();
    const size_t rows = os.rows.size();
    os.cardH = 0;
    if (!InitWin(inst, kOptW, OptHeight(maxRows), OptHeight(rows), true, OptionsProc, kOptionsClass)) {
        ReleaseWin();
        return false;
    }
    BuildRows();  // Agora com a escala do monitor.
    t.now = NowMs();
    t.openT0 = t.now;
    ShowWindow(t.hwnd, SW_SHOW);
    SetForegroundWindow(t.hwnd);
    SetFocus(t.hwnd);
    RunLoop(OptionsStep);
    const bool convert = os.convert;
    if (convert) ApplyOptions(target);
    ReleaseWin();
    return convert;
}

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// O palco. Os arquivos saem do lugar deles na pasta e voam até o meio da tela
// (a tela esmaece e desfoca de leve), um anel gira em volta enquanto
// convertem, eles viram o arquivo novo e ele voa de volta para a pasta, onde
// aparece selecionado. Se demora, tudo encolhe para um cartão no canto. Se o
// destino é outra pasta que não está aberta, o arquivo entra no ícone dela.
// Uma janela só, do tamanho do monitor, que não pega cliques (só o cartão).

constexpr wchar_t kStageClass[] = L"LvConvertStage";
constexpr double kDimMs = 220, kFlyMs = 400, kStaggerMs = 18, kRingInMs = 220, kDockAfterMs = 2000, kDockMs = 420,
                 kCloseRingMs = 260, kSwapMs = 260, kBadgeMs = 200, kDecideMs = 680, kFlyOutMs = 440,
                 kFolderMs = 300, kIntoFolderMs = 380, kBreathMs = 260, kCardOutMs = 180, kSpinMs = 1800,
                 kTextMs = 160, kThumbMs = 200;
constexpr size_t kMaxFly = 16, kMaxPile = 6;
constexpr float kPi = 3.14159265f;

HWND g_fgAtStart = nullptr;
POINT g_at{};  // Onde o menu foi aberto (o item clicado), em pixels da tela.
bool g_hasAt = false;

float Lerp(float a, float b, float k) { return a + (b - a) * k; }
D2D1_POINT_2F Lerp(D2D1_POINT_2F a, D2D1_POINT_2F b, float k) { return {Lerp(a.x, b.x, k), Lerp(a.y, b.y, k)}; }
float Phase(double t0, double ms) { return t0 < 0 ? 0.0f : static_cast<float>(EaseInOut((t.now - t0) / ms)); }
float Smooth(float a, float b, float x) {
    x = std::clamp((x - a) / (b - a), 0.0f, 1.0f);
    return x * x * (3 - 2 * x);
}

// Uma curva suave (levemente para cima) em vez de uma linha reta.
D2D1_POINT_2F Arc(D2D1_POINT_2F a, D2D1_POINT_2F b, float u) {
    const float dx = b.x - a.x, dy = b.y - a.y, len = std::sqrt(dx * dx + dy * dy);
    D2D1_POINT_2F mid{(a.x + b.x) / 2, (a.y + b.y) / 2};
    if (len > 1) {
        float px = -dy / len, py = dx / len;
        if (py > 0) px = -px, py = -py;
        mid.x += px * len * 0.14f;
        mid.y += py * len * 0.14f;
    }
    const float v = 1 - u;
    return {v * v * a.x + 2 * u * v * mid.x + u * u * b.x, v * v * a.y + 2 * u * v * mid.y + u * u * b.y};
}

// Miniatura (ou ícone) do Shell, como o Explorer mostra.
ComPtr<IWICBitmap> ShellImage(IWICImagingFactory* wic, const std::wstring& path, int size, SIIGBF flags) {
    ComPtr<IShellItemImageFactory> factory;
    if (!wic || FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&factory)))) return nullptr;
    HBITMAP hb = nullptr;
    if (FAILED(factory->GetImage({size, size}, flags, &hb)) || !hb) return nullptr;
    bool alpha = false;
    DIBSECTION ds{};
    if (GetObjectW(hb, sizeof(ds), &ds) == sizeof(ds) && ds.dsBm.bmBitsPixel == 32 && ds.dsBm.bmBits) {
        const BYTE* p = static_cast<const BYTE*>(ds.dsBm.bmBits);
        const size_t n = size_t(ds.dsBm.bmWidthBytes) * ds.dsBm.bmHeight;
        for (size_t i = 3; i < n && !alpha; i += 4) alpha = p[i] != 0;
    }
    ComPtr<IWICBitmap> bmp;
    wic->CreateBitmapFromHBITMAP(hb, nullptr, alpha ? WICBitmapUsePremultipliedAlpha : WICBitmapIgnoreAlpha, &bmp);
    DeleteObject(hb);
    return bmp;
}

void OpenResult() {
    std::vector<std::wstring> items;
    {
        std::lock_guard lock(g.m);
        items = g.select;
    }
    if (items.empty()) return;
    PIDLIST_ABSOLUTE folder = ILCreateFromPathW(DirOf(items[0]).c_str());
    std::vector<PIDLIST_ABSOLUTE> full;
    std::vector<PCUITEMID_CHILD> children;
    for (auto& i : items) {
        if (PIDLIST_ABSOLUTE p = ILCreateFromPathW(i.c_str())) {
            full.push_back(p);
            children.push_back(ILFindLastID(p));
        }
    }
    if (folder) SHOpenFolderAndSelectItems(folder, static_cast<UINT>(children.size()), children.data(), 0);
    for (auto p : full) ILFree(p);
    if (folder) ILFree(folder);
}

wchar_t IconFor(State st) {
    switch (st) {
        case State::Done: return 0xE73E;       // CheckMark
        case State::Failed: return 0xE783;     // Error
        case State::Cancelled: return 0xE711;  // Cancel
        default: return 0xE8AB;                // Switch
    }
}

struct ThumbBatch {
    std::mutex m;
    std::vector<ComPtr<IWICBitmap>> images;
    std::atomic<bool> done{false};
};

// Miniaturas que o Explorer ainda não tem prontas, sem travar a animação.
std::shared_ptr<ThumbBatch> FetchAsync(std::vector<std::wstring> paths, int size) {
    auto batch = std::make_shared<ThumbBatch>();
    batch->images.resize(paths.size());
    Detached([batch, paths, size] {
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        {
            ComPtr<IWICImagingFactory> wic;
            CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
            for (size_t i = 0; i < paths.size(); i++) {
                auto img = ShellImage(wic.Get(), paths[i], size, SIIGBF_RESIZETOFIT);
                std::lock_guard lock(batch->m);
                batch->images[i] = img;
            }
        }
        batch->done = true;
        CoUninitialize();
    });
    return batch;
}

ComPtr<ID2D1Bitmap1> ToD2D(IWICBitmapSource* src) {
    ComPtr<IWICFormatConverter> conv;
    ComPtr<ID2D1Bitmap1> out;
    if (!src || !t.wic) return out;
    auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                                         D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
                                         96, 96);
    if (SUCCEEDED(t.wic->CreateFormatConverter(&conv)) &&
        SUCCEEDED(conv->Initialize(src, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                   WICBitmapPaletteTypeCustom)))
        t.dc->CreateBitmapFromWicBitmap(conv.Get(), &props, &out);
    return out;
}

// As pastas abertas no Explorer (e a área de trabalho), vistas de fora.
struct View {
    ComPtr<IFolderView> fv;
    ComPtr<IFolderView2> fv2;
    HWND view = nullptr, list = nullptr, root = nullptr;
    std::wstring folder;  // Normalizada.
};

std::wstring NormDir(std::wstring d) {
    d = Lower(d);
    while (d.size() > 3 && (d.back() == L'\\' || d.back() == L'/')) d.pop_back();
    return d;
}

// A aba ativa de uma janela visível (a própria vista pode estar oculta: alguns
// mods do Explorer desenham a lista por conta própria).
bool TabVisible(HWND view) {
    HWND root = GetAncestor(view, GA_ROOT);
    if (!root || !IsWindowVisible(root) || IsIconic(root)) return false;
    for (HWND w = view; w && w != root; w = GetParent(w)) {
        wchar_t cls[64] = {};
        GetClassNameW(w, cls, 64);
        if (wcscmp(cls, L"ShellTabWindowClass") == 0) return IsWindowVisible(w) != FALSE;
    }
    return true;
}

std::vector<View> OpenViews() {
    std::vector<View> out;
    ComPtr<IShellWindows> windows;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(&windows)))) return out;
    auto add = [&](IDispatch* disp) {
        ComPtr<IServiceProvider> sp;
        ComPtr<IShellBrowser> browser;
        ComPtr<IShellView> sv;
        View v;
        HRESULT h1 = E_FAIL, h2 = E_FAIL, h3 = E_FAIL;
        if (!disp || FAILED(h1 = disp->QueryInterface(IID_PPV_ARGS(&sp))) ||
            FAILED(h2 = sp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&browser))) ||
            FAILED(h3 = browser->QueryActiveShellView(&sv)) || FAILED(sv.As(&v.fv))) {
            if (!g_snaps.empty()) Log(L"vista falhou: %08X %08X %08X", unsigned(h1), unsigned(h2), unsigned(h3));
            return;
        }
        sv.As(&v.fv2);
        if (FAILED(sv->GetWindow(&v.view)) || !v.view || !TabVisible(v.view)) {
            if (!g_snaps.empty()) Log(L"vista invisível: %p", (void*)v.view);
            return;
        }
        v.list = FindWindowExW(v.view, nullptr, L"SysListView32", nullptr);
        if (!v.list) v.list = FindWindowExW(v.view, nullptr, L"DirectUIHWND", nullptr);
        if (!v.list) v.list = v.view;
        v.root = GetAncestor(v.view, GA_ROOT);
        ComPtr<IPersistFolder2> pf;
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (SUCCEEDED(v.fv->GetFolder(IID_PPV_ARGS(&pf))) && SUCCEEDED(pf->GetCurFolder(&pidl)) && pidl) {
            wchar_t path[4096];
            if (SHGetPathFromIDListEx(pidl, path, ARRAYSIZE(path), GPFIDL_DEFAULT)) v.folder = NormDir(path);
            CoTaskMemFree(pidl);
        }
        if (!v.folder.empty()) out.push_back(std::move(v));
    };
    {
        VARIANT loc, empty;
        VariantInit(&loc);
        VariantInit(&empty);
        loc.vt = VT_I4;
        loc.lVal = CSIDL_DESKTOP;
        long hwnd = 0;
        ComPtr<IDispatch> disp;
        if (windows->FindWindowSW(&loc, &empty, SWC_DESKTOP, &hwnd, SWFO_NEEDDISPATCH, &disp) == S_OK) add(disp.Get());
    }
    long count = 0;
    windows->get_Count(&count);
    for (long i = 0; i < count; i++) {
        VARIANT at;
        VariantInit(&at);
        at.vt = VT_I4;
        at.lVal = i;
        ComPtr<IDispatch> disp;
        if (SUCCEEDED(windows->Item(at, &disp))) add(disp.Get());
    }
    return out;
}

// O retângulo do ícone de um item na vista, em pixels do palco. A área de
// trabalho responde a GetItemPosition; as janelas do Explorer não (E_NOTIMPL),
// então o item é achado pela UI Automation, pelo nome que a lista mostra.
constexpr GUID kClsidCUIAutomation = {0xff48dba4, 0x60ef, 0x4201, {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};
constexpr GUID kIidIUIAutomation = {0x30cbe57d, 0xd9d0, 0x452a, {0xab, 0x13, 0x7a, 0xc5, 0xac, 0x48, 0x25, 0xee}};
ComPtr<IUIAutomation> g_uia;

bool UiaItemRect(const View& v, const std::wstring& path, RECT& out) {
    if (!g_uia && FAILED(CoCreateInstance(kClsidCUIAutomation, nullptr, CLSCTX_INPROC_SERVER, kIidIUIAutomation,
                                          reinterpret_cast<void**>(g_uia.GetAddressOf()))))
        return false;
    ComPtr<IShellItem> item;
    PWSTR shown = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item))) ||
        FAILED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &shown)))
        return false;
    ComPtr<IUIAutomationElement> root, found;
    ComPtr<IUIAutomationCondition> byName, byType, both;
    VARIANT name, type;
    VariantInit(&name);
    VariantInit(&type);
    name.vt = VT_BSTR;
    name.bstrVal = SysAllocString(shown);
    CoTaskMemFree(shown);
    type.vt = VT_I4;
    type.lVal = 50007;  // UIA_ListItemControlTypeId
    bool ok = SUCCEEDED(g_uia->ElementFromHandle(v.list, &root)) && root &&
              SUCCEEDED(g_uia->CreatePropertyCondition(30005 /* UIA_NamePropertyId */, name, &byName)) &&
              SUCCEEDED(g_uia->CreatePropertyCondition(30003 /* UIA_ControlTypePropertyId */, type, &byType)) &&
              SUCCEEDED(g_uia->CreateAndCondition(byName.Get(), byType.Get(), &both)) &&
              SUCCEEDED(root->FindFirst(TreeScope_Descendants, both.Get(), &found)) && found &&
              SUCCEEDED(found->get_CurrentBoundingRectangle(&out)) && out.right > out.left;
    VariantClear(&name);
    return ok;
}

// Explorer GPU (lv) desenha a lista por conta própria: a posição nativa não vale. O palco pergunta à janela do
// mod onde o ícone está; a pergunta e a resposta vão numa memória compartilhada pequena.
bool GpuItemRect(const View& v, const std::wstring& path, RECT& icon, RECT& shown) {
    static const UINT msg = RegisterWindowMessageW(L"lv-explorer-gpu-item-rect");
    if (!msg || !v.root || !v.list || path.size() >= 1024) return false;
    RECT list;
    GetWindowRect(v.list, &list);
    const POINT mid{(list.left + list.right) / 2, (list.top + list.bottom) / 2};
    struct Query {
        DWORD size;
        RECT icon, cell;
        wchar_t path[1024];
    };
    static std::atomic<unsigned> serial{0};
    const unsigned cookie = (GetCurrentProcessId() << 12) ^ ++serial;
    wchar_t name[64];
    swprintf_s(name, L"Local\\lv-explorer-gpu-item-rect-%u", cookie);
    HANDLE map = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(Query), name);
    if (!map) return false;
    auto* q = static_cast<Query*>(MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Query)));
    bool ok = false;
    if (q) {
        q->size = sizeof(Query);
        wcscpy_s(q->path, path.c_str());
        for (HWND w = FindWindowExW(v.root, nullptr, nullptr, nullptr); w && !ok;
             w = FindWindowExW(v.root, w, nullptr, nullptr)) {
            wchar_t cls[96] = {};
            GetClassNameW(w, cls, 96);
            const size_t n = wcslen(cls);
            if (n < 8 || wcscmp(cls + n - 8, L"-overlay") || !wcsstr(cls, L"explorer-gpu") || !IsWindowVisible(w))
                continue;
            RECT r;
            GetWindowRect(w, &r);
            if (!PtInRect(&r, mid)) continue;
            DWORD_PTR found = 0;
            ok = SendMessageTimeoutW(w, msg, 0, cookie, SMTO_ABORTIFHUNG, 250, &found) && found &&
                 q->icon.right > q->icon.left && q->icon.bottom > q->icon.top;
            if (ok) {
                icon = q->icon;
                shown = r;  // A lista nativa fica escondida; o que se vê é a janela do mod.
            }
        }
        UnmapViewOfFile(q);
    }
    CloseHandle(map);
    return ok;
}

bool ItemRectOn(const View& v, const std::wstring& path, const RECT& mon, POINT origin, D2D1_RECT_F& out,
                POINT* screenCenter) {
    RECT gpu{}, visible{};
    if (GpuItemRect(v, path, gpu, visible)) {
        // O retângulo do ícone como a lista da GPU o desenha (miniaturas mantêm a caixa quadrada do slot).
        const int side = std::min(gpu.right - gpu.left, gpu.bottom - gpu.top);
        const int left = (gpu.left + gpu.right - side) / 2, top = (gpu.top + gpu.bottom - side) / 2;
        const POINT c{left + side / 2, top + side / 2};
        if (!g_snaps.empty())
            Log(L"posição %ls (gpu): (%d,%d) %d px", NameOf(path).c_str(), left, top, side);
        if (!PtInRect(&visible, c) || !PtInRect(&mon, c)) return false;
        if (screenCenter) *screenCenter = c;
        out = {float(left - origin.x), float(top - origin.y), float(left + side - origin.x), float(top + side - origin.y)};
        return true;
    }
    const float scale = GetDpiForWindow(v.list) / 96.0f;
    int iconSize = 48;
    FOLDERVIEWMODE mode = FVM_ICON;
    if (v.fv2) v.fv2->GetViewModeAndIconSize(&mode, &iconSize);
    const int size = std::clamp<int>(static_cast<int>(std::lround(iconSize * scale)), 16, 256);
    const bool iconsOnTop = mode == FVM_ICON || mode == FVM_THUMBNAIL || mode == FVM_THUMBSTRIP;
    int left = 0, top = 0;
    PIDLIST_ABSOLUTE pidl = nullptr;
    POINT at{};
    HRESULT hr = E_FAIL;
    if (SUCCEEDED(SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) {
        hr = v.fv->GetItemPosition(ILFindLastID(pidl), &at);
        CoTaskMemFree(pidl);
    }
    RECT cell{};
    if (SUCCEEDED(hr)) {
        ClientToScreen(v.list, &at);
        left = at.x;
        top = at.y + static_cast<int>(std::lround(2 * scale));
        if (iconsOnTop) {
            POINT spacing{};
            if (FAILED(v.fv->GetSpacing(&spacing)) || spacing.x <= 0) spacing.x = size + static_cast<int>(28 * scale);
            left += std::max(0, static_cast<int>(spacing.x - size) / 2);
        } else {
            left += static_cast<int>(std::lround(4 * scale));
        }
    } else if (UiaItemRect(v, path, cell)) {
        // Ícones grandes: o ícone fica no alto da célula, centrado. Os outros modos: à esquerda, no meio da linha.
        if (iconsOnTop) {
            left = (cell.left + cell.right) / 2 - size / 2;
            top = cell.top + static_cast<int>(std::lround(4 * scale));
        } else {
            left = cell.left + static_cast<int>(std::lround(6 * scale));
            top = (cell.top + cell.bottom) / 2 - size / 2;
        }
    } else {
        if (!g_snaps.empty()) Log(L"posição: não achada (%08X) %ls", unsigned(hr), path.c_str());
        return false;
    }
    visible = {};
    GetWindowRect(v.list, &visible);
    const POINT c{left + size / 2, top + size / 2};
    if (!g_snaps.empty())
        Log(L"posição %ls: (%d,%d) %d px, modo %d, célula (%ld,%ld)-(%ld,%ld)", NameOf(path).c_str(), left, top, size,
            int(mode), cell.left, cell.top, cell.right, cell.bottom);
    if (!PtInRect(&visible, c) || !PtInRect(&mon, c)) return false;
    if (screenCenter) *screenCenter = c;
    out = {float(left - origin.x), float(top - origin.y), float(left + size - origin.x), float(top + size - origin.y)};
    return true;
}

bool ItemRect(const View& v, const std::wstring& path, D2D1_RECT_F& out, POINT* screenCenter = nullptr) {
    return ItemRectOn(v, path, t.monRect, t.origin, out, screenCenter);
}

// Há outra janela por cima desse ponto da vista?
bool Occluded(HWND root, POINT p) {
    for (HWND w = GetWindow(root, GW_HWNDPREV); w; w = GetWindow(w, GW_HWNDPREV)) {
        if (!IsWindowVisible(w) || IsIconic(w) || (GetWindowLongPtrW(w, GWL_EXSTYLE) & WS_EX_TRANSPARENT)) continue;
        BOOL cloaked = FALSE;
        DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (cloaked) continue;
        wchar_t cls[64] = {};
        GetClassNameW(w, cls, 64);
        if (wcsncmp(cls, L"LvConvert", 9) == 0) continue;
        RECT r;
        if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof(r)))) GetWindowRect(w, &r);
        if (PtInRect(&r, p)) {
            if (!g_snaps.empty()) Log(L"coberto por %ls (%ld,%ld)-(%ld,%ld)", cls, r.left, r.top, r.right, r.bottom);
            return true;
        }
    }
    return false;
}

const View* PickView(const std::vector<View>& views, const std::wstring& dir) {
    const HWND fg = g_fgAtStart ? GetAncestor(g_fgAtStart, GA_ROOT) : nullptr;
    const View* best = nullptr;
    for (auto& v : views)
        if (v.folder == dir && (!best || v.root == fg)) best = &v;
    return best;
}

struct Thumb {
    std::wstring path;
    ComPtr<ID2D1Bitmap1> bmp, prev;
    double swapT0 = -1;
    bool hasRect = false;
    D2D1_RECT_F rect{};
    D2D1_POINT_2F Center() const { return {(rect.left + rect.right) / 2, (rect.top + rect.bottom) / 2}; }
    float Size() const { return rect.right - rect.left; }
    void Set(ComPtr<ID2D1Bitmap1> b) {
        if (!b) return;
        prev = bmp;
        bmp = b;
        swapT0 = t.now;
    }
};

struct FadeText {
    std::wstring cur, prev;
    double t0 = -1;
    void Set(const std::wstring& s) {
        if (s == cur) return;
        prev = cur;
        cur = s;
        t0 = t.now;
    }
};

struct Stage {
    std::vector<Thumb> in, out;
    Thumb folder;
    std::wstring folderName;
    size_t total = 0;
    std::shared_ptr<ThumbBatch> inBatch, outBatch;
    std::vector<size_t> inBatchIndex;
    D2D1_POINT_2F center{}, dockC{};
    float S = 0, dockS = 0;
    double t0 = 0, flyEnd = 0, dockT0 = -1, finishSeen = -1, finishT0 = -1, decided = -1, landT0 = -1,
           landEnd = 0, folderT0 = -1, cardInT0 = -1, cardOutT0 = -1, endT = -1;
    double spin = 0, shown = 0, lastP = -1, stepT0 = 0;
    float sweep = 70, sweepAtFinish = 70, cardA = 0;
    State st = State::Running;
    bool failedAny = false, needCard = false;
    FadeText title, detail, cardTitle, cardDetail;
    std::wstring runTitle, runDetail;  // O texto de "convertendo" até o anel fechar.
    UINT32 light = 0;                  // O acento clareado, legível sobre a tela escurecida.
    struct Located {
        std::vector<char> has;
        std::vector<D2D1_RECT_F> rects;
        std::atomic<bool> done{false};
    };
    std::shared_ptr<Located> locate;  // Onde os arquivos novos estão, buscado fora do quadro.
} sg;

UINT32 Mix(UINT32 a, UINT32 b, float k) {
    auto ch = [&](int sh) { return UINT32(std::lround(Lerp(float((a >> sh) & 0xFF), float((b >> sh) & 0xFF), k))) << sh; };
    return ch(16) | ch(8) | ch(0);
}

// O tamanho com que a miniatura aparece dentro da caixa quadrada.
D2D1_SIZE_F FitIn(const Thumb& th, float box) {
    if (!th.bmp) return {box, box};
    const auto sz = th.bmp->GetPixelSize();
    const float k = box / float(std::max(1u, std::max(sz.width, sz.height)));
    return {sz.width * k, sz.height * k};
}

struct Geo {
    D2D1_POINT_2F c;
    float S, off, R, stroke;
};

Geo PileGeo(size_t m, float d, float shiftX = 0) {
    const float s = t.s;
    Geo g;
    g.c = Lerp({sg.center.x + shiftX, sg.center.y}, sg.dockC, d);
    g.S = Lerp(sg.S, sg.dockS, d);
    g.off = Lerp(8 * s, 3 * s, d);
    const float extent = g.S + g.off * float(std::max<size_t>(m, 1) - 1);
    g.R = extent * 0.6f + Lerp(14 * s, 5 * s, d);
    g.stroke = Lerp(3 * s, 2.5f * s, d);
    return g;
}

D2D1_POINT_2F Slot(const Geo& g, size_t i, size_t m) {
    const float j = float(std::min(i, std::max<size_t>(m, 1) - 1)), o = (j - (float(m) - 1) / 2) * g.off;
    return {g.c.x + o, g.c.y + o * 0.7f};
}

void DrawBitmapFit(ID2D1Bitmap1* bmp, D2D1_POINT_2F c, float box, float alpha, float shadow) {
    if (!bmp || alpha <= 0.003f || box < 1) return;
    const auto sz = bmp->GetPixelSize();
    const float k = box / float(std::max(1u, std::max(sz.width, sz.height)));
    const float w = sz.width * k, h = sz.height * k;
    const D2D1_RECT_F r{c.x - w / 2, c.y - h / 2, c.x + w / 2, c.y + h / 2};
    if (shadow > 0.01f && t.itemShadow) {
        D2D1::Matrix3x2F base;
        t.dc->GetTransform(&base);
        t.itemShadow->SetInput(0, bmp);
        t.itemShadow->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, std::min(250.0f, 7.0f * t.s / k));
        t.itemShadow->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.42f * shadow * alpha));
        t.dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k) *
                           D2D1::Matrix3x2F::Translation(r.left, r.top + 4 * t.s * shadow) * base);
        t.dc->DrawImage(t.itemShadow.Get());
        t.dc->SetTransform(base);
        t.itemShadow->SetInput(0, nullptr);
    }
    t.dc->DrawBitmap(bmp, r, alpha, D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC, nullptr, nullptr);
}

void DrawThumb(const Thumb& th, D2D1_POINT_2F c, float box, float alpha, float shadow) {
    const float k = th.prev ? Phase(th.swapT0, kThumbMs) : 1.0f;
    if (k < 1) DrawBitmapFit(th.prev.Get(), c, box, alpha * (1 - k), shadow * (1 - k));
    DrawBitmapFit(th.bmp.Get(), c, box, alpha * k, shadow * k);
}

void DrawRing(D2D1_POINT_2F c, float r, float stroke, float startDeg, float sweepDeg, D2D1_COLOR_F color,
              float alpha) {
    if (alpha <= 0.003f) return;
    t.brush->SetColor(Rgba(0xFFFFFF, 0.13f * alpha));
    t.dc->DrawEllipse({c, r, r}, t.brush.Get(), stroke);
    color.a *= alpha;
    t.brush->SetColor(color);
    if (sweepDeg >= 359.5f) {
        t.dc->DrawEllipse({c, r, r}, t.brush.Get(), stroke);
        return;
    }
    if (sweepDeg < 0.5f) return;
    auto at = [&](float deg) {
        const float a = deg * kPi / 180;
        return D2D1::Point2F(c.x + r * std::sin(a), c.y - r * std::cos(a));
    };
    ComPtr<ID2D1PathGeometry> path;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(t.factory->CreatePathGeometry(&path)) || FAILED(path->Open(&sink))) return;
    sink->BeginFigure(at(startDeg), D2D1_FIGURE_BEGIN_HOLLOW);
    sink->AddArc({at(startDeg + sweepDeg), {r, r}, 0, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                  sweepDeg > 180 ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL});
    sink->EndFigure(D2D1_FIGURE_END_OPEN);
    sink->Close();
    t.dc->DrawGeometry(path.Get(), t.brush.Get(), stroke, t.round.Get());
}

void DrawBadge(D2D1_POINT_2F c, float r, UINT32 color, wchar_t glyph, float alpha, float scale) {
    if (alpha <= 0.003f) return;
    D2D1::Matrix3x2F base;
    t.dc->GetTransform(&base);
    t.dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale, c) * base);
    t.brush->SetColor(Rgba(0, 0.35f * alpha));
    t.dc->FillEllipse({c, r + 1.5f * t.s, r + 1.5f * t.s}, t.brush.Get());
    t.brush->SetColor(Rgba(color, alpha));
    t.dc->FillEllipse({c, r, r}, t.brush.Get());
    const float k = r / (13 * t.s);
    t.dc->SetTransform(D2D1::Matrix3x2F::Scale(k, k, c) * D2D1::Matrix3x2F::Scale(scale, scale, c) * base);
    Text(std::wstring(1, glyph), t.fBadgeGlyph.Get(), {c.x - r, c.y - r, c.x + r, c.y + r}, Rgba(0xFFFFFF, alpha));
    t.dc->SetTransform(base);
}

void DrawCount(D2D1_POINT_2F c, size_t n, float alpha, float scale) {
    if (alpha <= 0.003f || n < 2) return;
    const std::wstring text = std::to_wstring(n);
    const float s = t.s, h = 20 * s, w = std::max(h, (10 + 7 * float(text.size())) * s);
    D2D1::Matrix3x2F base;
    t.dc->GetTransform(&base);
    t.dc->SetTransform(D2D1::Matrix3x2F::Scale(scale, scale, c) * base);
    const D2D1_RECT_F r{c.x - w / 2, c.y - h / 2, c.x + w / 2, c.y + h / 2};
    t.brush->SetColor(Rgba(0, 0.35f * alpha));
    t.dc->FillRoundedRectangle({{r.left - 1.5f * s, r.top - 1.5f * s, r.right + 1.5f * s, r.bottom + 1.5f * s},
                                h / 2 + 1.5f * s, h / 2 + 1.5f * s},
                               t.brush.Get());
    t.brush->SetColor(Rgba(sg.light, alpha));
    t.dc->FillRoundedRectangle({r, h / 2, h / 2}, t.brush.Get());
    Text(text, t.fBadge.Get(), r, Rgba(0xFFFFFF, alpha));
    t.dc->SetTransform(base);
}

void DrawFadeText(const FadeText& f, IDWriteTextFormat* format, D2D1_RECT_F r, float alpha, float a, bool shadow) {
    const float k = Phase(f.t0, kTextMs);
    auto one = [&](const std::wstring& s, float x) {
        if (s.empty() || x * alpha <= 0.003f) return;
        if (shadow)
            Text(s, format, {r.left, r.top + 1 * t.s, r.right, r.bottom + 1 * t.s}, Rgba(0, 0.55f * x * alpha));
        Text(s, format, r, Rgba(0xFFFFFF, a * x * alpha));
    };
    if (k < 1) one(f.prev, 1 - k);
    one(f.cur, k);
}

void ApplyBatch(std::shared_ptr<ThumbBatch>& batch, std::vector<Thumb>& items, const std::vector<size_t>& index) {
    if (!batch || !batch->done) return;
    std::lock_guard lock(batch->m);
    for (size_t i = 0; i < index.size() && i < batch->images.size(); i++)
        if (index[i] < items.size() && batch->images[i]) items[index[i]].Set(ToD2D(batch->images[i].Get()));
    batch.reset();
}

LRESULT CALLBACK StageProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_NCHITTEST: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            ScreenToClient(hwnd, &p);
            return InCard(p) && sg.cardA > 0.5f ? HTCLIENT : HTTRANSPARENT;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, sg.st == State::Done && sg.finishT0 >= 0 && t.hover && !t.hoverX
                                               ? IDC_HAND
                                               : IDC_ARROW));
            return TRUE;
        case WM_LBUTTONUP: {
            POINT p{GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            if (sg.cardA < 0.5f) return 0;
            if (InRect(p, t.CloseRect())) {
                if (!g.finished) {
                    g.cancel = true;
                    SetText(L"Cancelando…", L"");
                } else if (sg.cardOutT0 < 0) {
                    sg.cardOutT0 = t.now;
                }
            } else if (InCard(p) && g.finished && sg.st == State::Done && sg.finishT0 >= 0) {
                OpenResult();
                if (sg.cardOutT0 < 0) sg.cardOutT0 = t.now;
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Prepara as miniaturas dos arquivos novos (e da pasta de destino).
void StartOutputs(const std::vector<std::wstring>& select) {
    std::vector<std::wstring> paths;
    std::vector<size_t> index;
    for (size_t i = 0; i < select.size() && i < kMaxFly; i++) {
        Thumb th;
        th.path = select[i];
        sg.out.push_back(th);
        paths.push_back(select[i]);
    }
    if (!select.empty()) {
        const std::wstring dir = DirOf(select[0]);
        sg.folder.path = dir;
        sg.folderName = NameOf(dir).empty() ? dir : NameOf(dir);
        paths.push_back(dir);
    }
    sg.outBatch = FetchAsync(paths, 256);
}

void FinishOutputs() {
    // O que a busca em segundo plano trouxe; o resto fica com o ícone.
    std::vector<ComPtr<IWICBitmap>> images;
    if (sg.outBatch) {
        std::lock_guard lock(sg.outBatch->m);
        images = sg.outBatch->images;
    }
    sg.outBatch.reset();
    for (size_t i = 0; i < sg.out.size(); i++) {
        ComPtr<IWICBitmap> img = i < images.size() ? images[i] : nullptr;
        if (!img) img = ShellImage(t.wic.Get(), sg.out[i].path, 256, SIIGBF_ICONONLY);
        sg.out[i].bmp = ToD2D(img.Get());
    }
    if (!sg.folder.path.empty()) {
        ComPtr<IWICBitmap> img = images.size() > sg.out.size() ? images[sg.out.size()] : nullptr;
        if (!img) img = ShellImage(t.wic.Get(), sg.folder.path, 256, SIIGBF_ICONONLY);
        sg.folder.bmp = ToD2D(img.Get());
    }
}

// Onde os arquivos novos aparecem nas pastas abertas (visíveis, sem nada por cima). Roda em segundo
// plano: perguntar ao Explorer leva até dezenas de ms, o que travaria a animação.
void StartLocate() {
    auto job = std::make_shared<Stage::Located>();
    sg.locate = job;
    std::vector<std::wstring> paths;
    for (const auto& o : sg.out) paths.push_back(o.path);
    const std::wstring fromDir = sg.in.empty() ? L"" : NormDir(DirOf(sg.in[0].path));
    const HWND fromRoot = g_fgAtStart ? GetAncestor(g_fgAtStart, GA_ROOT) : nullptr;
    const RECT mon = t.monRect;
    const POINT origin = t.origin;
    const float s = t.s;
    Detached([job, paths, fromDir, fromRoot, mon, origin, s] {
        CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        {
            auto views = OpenViews();
            job->has.assign(paths.size(), 0);
            job->rects.assign(paths.size(), {});
            for (size_t i = 0; i < paths.size(); i++) {
                const std::wstring dir = NormDir(DirOf(paths[i]));
                const View* v = PickView(views, dir);
                POINT c{};
                if (v && ItemRect(*v, paths[i], job->rects[i], &c) && !Occluded(v->root, c)) {
                    job->has[i] = 1;
                } else if (v && g_hasAt && dir == fromDir && v->root == fromRoot && PtInRect(&mon, g_at) &&
                           !Occluded(v->root, g_at)) {
                    // Sem a posição exata: volta para onde o clique foi, na mesma janela (o novo aparece
                    // selecionado ali).
                    const float half = 12 * s, x = float(g_at.x - origin.x),
                                y = float(g_at.y - origin.y) + 4 * s * float(std::min<size_t>(i, 3));
                    job->rects[i] = {x - half, y - half, x + half, y + half};
                    job->has[i] = 1;
                }
            }
            g_uia.Reset();
        }
        CoUninitialize();
        job->done = true;
    });
}

bool ApplyLocate() {
    bool any = false;
    if (sg.locate && sg.locate->done)
        for (size_t i = 0; i < sg.out.size() && i < sg.locate->has.size(); i++)
            if (sg.locate->has[i]) {
                sg.out[i].rect = sg.locate->rects[i];
                sg.out[i].hasRect = any = true;
            }
    return any;
}

bool StageStep(double dt) {
    const float s = t.s;
    State st;
    std::wstring title, detail;
    std::vector<std::wstring> select;
    {
        std::lock_guard lock(g.m);
        st = g.state;
        title = g.title;
        detail = g.detail;
        select = g.select;
    }
    const double now = t.now;
    ApplyBatch(sg.inBatch, sg.in, sg.inBatchIndex);

    // Progresso: o anel cresce com ele; passos sem medida avançam devagar.
    double p = g.progress, e = g.stepEnd;
    if (p != sg.lastP) {
        sg.lastP = p;
        sg.stepT0 = now;
    }
    double target = p;
    if (g.creep && e > p) target = p + (e - p) * 0.92 * (1 - std::exp(-(now - sg.stepT0) / 1600.0));
    if (g.finished && st == State::Done) target = 1.0;
    sg.shown += (target - sg.shown) * (1 - std::exp(-dt / 90.0));
    sg.spin = std::fmod(sg.spin + dt * 360.0 / kSpinMs, 360.0);

    // Terminou: busca as miniaturas novas; o fechamento do anel espera por elas (até 600 ms).
    if (g.finished && sg.finishSeen < 0) {
        sg.finishSeen = now;
        sg.st = st;
        sg.failedAny = g.failedCount > 0;
        if (st == State::Done) StartOutputs(select);
    }
    if (sg.finishSeen >= 0 && sg.finishT0 < 0 && now >= sg.flyEnd &&
        (!sg.outBatch || sg.outBatch->done || now - sg.finishSeen > 600)) {
        if (sg.st == State::Done) FinishOutputs();
        sg.finishT0 = now;
        sg.sweepAtFinish = sg.sweep;
    }
    if (sg.finishT0 >= 0 && sg.st == State::Done && !sg.locate && (g.selected || now - sg.finishT0 > 2500))
        StartLocate();
    // Demorando: vai para o canto.
    if (sg.finishT0 < 0 && sg.dockT0 < 0 && now - sg.t0 > kDockAfterMs) sg.dockT0 = now;

    // Depois do ✓: pousar na pasta, entrar na pasta de destino, ou ficar no cartão.
    if (sg.finishT0 >= 0 && sg.decided < 0 && now >= sg.finishT0 + kDecideMs) {
        const bool docked = sg.dockT0 >= 0;
        if (sg.st == State::Cancelled) {
            sg.decided = now;
            sg.endT = now + 1400;
        } else if (sg.st == State::Failed) {
            sg.decided = now;
            if (!docked) sg.dockT0 = now;
            sg.endT = now + kDockMs + 8000;
        } else if (sg.locate && (sg.locate->done || now - sg.finishT0 > 3500)) {
            sg.decided = now;
            if (ApplyLocate()) {
                sg.landT0 = now;
                sg.landEnd = now + kFlyOutMs + kStaggerMs * double(sg.out.size()) + 20;
                sg.needCard = sg.failedAny;
                if (docked && !sg.needCard) sg.cardOutT0 = now + 120;
                if (docked && sg.needCard) sg.endT = now + 8000;
            } else if (!docked) {
                sg.folderT0 = now;
            } else {
                sg.endT = now + 4000;
            }
        }
    }
    const double folderEnd = kFolderMs + kIntoFolderMs + 140;
    if (sg.folderT0 >= 0 && sg.dockT0 < 0 && now >= sg.folderT0 + folderEnd) {
        sg.dockT0 = now;
        sg.endT = now + kDockMs + 4000;
    }
    if (sg.landT0 >= 0 && now >= sg.landEnd) {
        if (!sg.needCard) return false;
        if (sg.dockT0 < 0 && sg.cardInT0 < 0) {
            sg.cardInT0 = now;
            sg.endT = now + 8000;
        }
    }
    // Cursor: o cartão pausa o fechamento e é o único lugar que recebe cliques.
    const double pl0 = NowMs();
    POINT cur;
    GetCursorPos(&cur);
    cur.x -= t.origin.x;
    cur.y -= t.origin.y;
    t.hover = sg.cardA > 0.5f && InCard(cur);
    t.hoverX = t.hover && InRect(cur, t.CloseRect());
    if (t.hover != t.inputOn) {
        t.inputOn = t.hover;
        LONG_PTR ex = GetWindowLongPtrW(t.hwnd, GWL_EXSTYLE);
        SetWindowLongPtrW(t.hwnd, GWL_EXSTYLE, t.inputOn ? ex & ~WS_EX_TRANSPARENT : ex | WS_EX_TRANSPARENT);
    }
    if (sg.endT >= 0 && sg.cardOutT0 < 0) {
        if (t.hover) sg.endT = std::max(sg.endT, now + 1500);
        else if (now >= sg.endT) sg.cardOutT0 = now;
    }
    if (sg.cardOutT0 >= 0 && now >= sg.cardOutT0 + kCardOutMs && (sg.landT0 < 0 || now >= sg.landEnd)) return false;
    g_prof[1] += NowMs() - pl0;

    // Fases.
    const float d = Phase(sg.dockT0, kDockMs);
    const float landFade = Phase(sg.landT0, 200), landDim = Phase(sg.landT0, kFlyOutMs + 60);
    const float outA = Phase(sg.cardOutT0, kCardOutMs);
    const float glyphA = sg.dockT0 < 0 ? Phase(sg.cardInT0, kOpenMs) : (sg.needCard ? Phase(sg.landT0 + 200, 200) : 0);
    const float cardRaw = std::max(d, sg.dockT0 < 0 ? glyphA : 0.0f);
    sg.cardA = cardRaw * (1 - outA);
    const float stageA = (1 - d) * (1 - landFade);
    const float dim = Phase(sg.t0, kDimMs) * (1 - d) * (1 - landDim);
    const bool done = sg.st == State::Done && sg.finishT0 >= 0;
    const float k = done ? Phase(sg.finishT0 + 120, kSwapMs) : 0.0f;
    const float pulse = 1 - 0.05f * std::sin(kPi * k);
    const float fa = Phase(sg.folderT0, kFolderMs);
    const float iconA = 1 - outA;

    // Anel.
    float ringA = Phase(sg.t0 + 200, kRingInMs);
    if (sg.finishT0 >= 0 && sg.st == State::Done) ringA *= 1 - Phase(sg.finishT0 + kCloseRingMs, 180);
    if (sg.finishT0 >= 0 && sg.st == State::Cancelled) ringA *= 1 - Phase(sg.finishT0, 200);
    ringA *= (1 - landFade) * iconA * (1 - fa);
    if (sg.finishT0 < 0) sg.sweep = 70 + 290 * float(std::clamp(sg.shown, 0.0, 1.0));
    else if (sg.st == State::Done) sg.sweep = Lerp(sg.sweepAtFinish, 360, Phase(sg.finishT0, kCloseRingMs));
    const D2D1_COLOR_F ringColor = sg.st == State::Failed && sg.finishT0 >= 0 ? Rgba(0xFF99A4) : Rgba(sg.light);

    // Textos: "convertendo" continua até o anel fechar.
    if (!g.finished) {
        sg.runTitle = title;
        sg.runDetail = detail;
    } else if (sg.finishT0 < 0) {
        title = sg.runTitle;
        detail = sg.runDetail;
    }
    const bool folderPhase = sg.folderT0 >= 0;
    std::wstring outName = select.size() == 1 ? NameOf(select[0]) : std::to_wstring(select.size()) + L" arquivos";
    if (folderPhase) {
        sg.title.Set(L"Salvo em " + sg.folderName);
        sg.detail.Set(outName);
    } else {
        sg.title.Set(title);
        sg.detail.Set(done ? outName : detail);
    }
    sg.cardTitle.Set(title);
    sg.cardDetail.Set(done && (folderPhase || (sg.dockT0 >= 0 && sg.decided >= 0 && sg.landT0 < 0 && !sg.failedAny))
                          ? L"Em " + sg.folderName + L" · clique para mostrar"
                          : detail);

    BeginFrame();
    auto& dc = t.dc;
    // Fundo: a tela desfocada de leve e um pouco mais escura.
    if (dim > 0.003f) {
        if (t.capValid && t.lastBmp && t.bgBlur) {
            t.bgBlur->SetInput(0, t.lastBmp.Get());
            const float in = Phase(t.glassT0, kGlassMs);
            dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                                 D2D1::IdentityMatrix(), dim * in),
                          nullptr);
            dc->DrawImage(t.bgBlur.Get(), D2D1::Point2F(float(t.monRect.left - t.origin.x),
                                                        float(t.monRect.top - t.origin.y)));
            dc->PopLayer();
            t.bgBlur->SetInput(0, nullptr);
        }
        t.brush->SetColor(Rgba(0, 0.30f * dim));
        dc->FillRectangle({0, 0, float(t.winW), float(t.winH)}, t.brush.Get());
    }
    // O cartão do canto.
    if (sg.cardA > 0.003f) {
        PushCard(sg.cardA, 0.96f + 0.04f * cardRaw, (1 - cardRaw) * 6 * s);
        DrawCardBody();
        const float textL = t.card.left + 76 * s, mid = (t.card.top + t.card.bottom) / 2;
        DrawFadeText(sg.cardTitle, t.fTitle.Get(), {textL, mid - 19 * s, t.card.right - 44 * s, mid + 1 * s}, 1, 0.95f,
                     false);
        DrawFadeText(sg.cardDetail, t.fDetail.Get(), {textL, mid + 1 * s, t.card.right - 16 * s, mid + 19 * s}, 1,
                     0.66f, false);
        DrawCloseButton();
        PopCard();
    }

    const size_t mIn = std::min(sg.in.size(), kMaxPile), mOut = std::min(sg.out.size(), kMaxPile);
    const float shiftX = -80 * s * fa;
    const Geo gIn = PileGeo(mIn, d, shiftX);
    const Geo gOut = PileGeo(std::max<size_t>(mOut, 1), d, shiftX);
    const Geo& gRing = k > 0.5f ? gOut : gIn;
    DrawRing(gRing.c, gRing.R, gRing.stroke, float(sg.spin), sg.sweep, ringColor, ringA);

    // Os arquivos de entrada: voo de ida e pilha.
    if (k < 1 && !folderPhase) {
        for (size_t n = sg.in.size(); n-- > 0;) {
            const Thumb& th = sg.in[n];
            const float u = Phase(sg.t0 + n * kStaggerMs, kFlyMs);
            const D2D1_POINT_2F slot = Slot(gIn, n, mIn);
            const float S = gIn.S * pulse;
            const float shadow = Lerp(1.0f, 0.5f, d);
            if (th.hasRect) {
                DrawThumb(th, Arc(th.Center(), slot, u), Lerp(th.Size(), S, u), (1 - k) * iconA, shadow * u);
            } else {
                DrawThumb(th, slot, S * (0.85f + 0.15f * u), u * (1 - k) * iconA, shadow * u);
            }
        }
    }
    // Os arquivos novos: aparecem no lugar, voam para a pasta ou entram na pasta de destino.
    const D2D1_POINT_2F folderStage{sg.center.x + 80 * s, sg.center.y};
    const D2D1_POINT_2F folderC = Lerp(folderStage, sg.dockC, d);
    if (k > 0) {
        for (size_t n = sg.out.size(); n-- > 0;) {
            const Thumb& th = sg.out[n];
            const D2D1_POINT_2F slot = Slot(gOut, n, mOut);
            const float S = gOut.S * pulse, shadow = Lerp(1.0f, 0.5f, d);
            if (sg.landT0 >= 0) {
                const float v = Phase(sg.landT0 + n * kStaggerMs, kFlyOutMs);
                if (th.hasRect)
                    DrawThumb(th, Arc(slot, th.Center(), v), Lerp(S, th.Size(), v), 1 - Smooth(0.72f, 1, v),
                              shadow * (1 - v));
                else
                    DrawThumb(th, slot, S * (1 - 0.1f * v), 1 - v, shadow * (1 - v));
            } else if (folderPhase) {
                const float w = Phase(sg.folderT0 + kFolderMs + n * kStaggerMs, kIntoFolderMs);
                DrawThumb(th, Arc(slot, folderStage, w), Lerp(S, 0.3f * S, w), k * (1 - Smooth(0.6f, 1, w)),
                          shadow * (1 - w));
            } else {
                DrawThumb(th, slot, S, k * iconA, shadow);
            }
        }
    }
    // A pasta de destino (que depois vira o ícone do cartão).
    if (folderPhase) {
        const float b = std::clamp(float((now - sg.folderT0 - kFolderMs - kIntoFolderMs * 0.7) / kBreathMs), 0.0f, 1.0f);
        const float breath = 1 + 0.06f * std::sin(kPi * float(EaseInOut(b)));
        DrawThumb(sg.folder, folderC, Lerp(112 * s, sg.dockS * 1.15f, d) * (0.85f + 0.15f * fa) * breath, fa * iconA,
                  Lerp(1.0f, 0.5f, d));
    }
    // O ícone do cartão quando os arquivos já voaram (aviso de falhas parciais).
    if (glyphA > 0.003f && sg.landT0 >= 0 && sg.needCard) {
        const D2D1_RECT_F icon{sg.dockC.x - 14 * s, sg.dockC.y - 14 * s, sg.dockC.x + 14 * s, sg.dockC.y + 14 * s};
        Text(std::wstring(1, wchar_t(0xE7BA)), t.fGlyph.Get(), icon, Rgba(0xFFD27A, glyphA * iconA));
    }
    // Selo ✓ (ou erro) e a contagem.
    {
        const Geo& gb = k > 0.5f ? gOut : gIn;
        const float S = gb.S * pulse;
        const D2D1_POINT_2F front = Slot(gb, 0, k > 0.5f ? mOut : mIn);
        const float ba = (sg.finishT0 >= 0 && sg.st != State::Cancelled ? Phase(sg.finishT0 + 200, kBadgeMs) : 0.0f) *
                         (1 - landFade) * iconA * (1 - fa);
        const float r = Lerp(13 * s, 7 * s, d);
        const auto& fth = k > 0.5f ? (sg.out.empty() ? Thumb{} : sg.out[0]) : (sg.in.empty() ? Thumb{} : sg.in[0]);
        const D2D1_SIZE_F fs = FitIn(fth, S);
        const D2D1_POINT_2F corner{front.x + fs.width / 2 - 2 * s, front.y + fs.height / 2 - 2 * s};
        DrawBadge(corner, r, sg.st == State::Failed ? 0xE0525F : sg.light,
                  sg.st == State::Failed ? wchar_t(0xE711) : wchar_t(0xE73E), ba, 0.7f + 0.3f * ba);
        const size_t count = k > 0.5f ? select.size() : sg.total;
        const float ca = Phase(sg.t0 + 260, 200) * (1 - landFade) * iconA * (1 - fa);
        DrawCount({front.x + fs.width / 2 - 2 * s, front.y - fs.height / 2 + 2 * s}, count, ca, Lerp(1.0f, 0.75f, d));
    }
    // Texto do palco.
    if (stageA > 0.003f) {
        const float y = sg.center.y + gIn.R + 18 * s;
        const float textA = stageA * Phase(sg.t0 + 160, 200);
        DrawFadeText(sg.title, t.fTitleC.Get(), {sg.center.x - 240 * s, y, sg.center.x + 240 * s, y + 22 * s}, textA,
                     0.96f, true);
        DrawFadeText(sg.detail, t.fDetailC.Get(), {sg.center.x - 240 * s, y + 22 * s, sg.center.x + 240 * s, y + 40 * s},
                     textA, 0.72f, true);
    }
    EndFrame();
    return true;
}

// O que o palco precisa saber antes do primeiro quadro, buscado em paralelo
// com a criação da janela: onde estão os ícones e as miniaturas prontas.
struct Prep {
    std::vector<char> has;
    std::vector<D2D1_RECT_F> rects;
    std::vector<ComPtr<IWICBitmap>> images;
    std::vector<char> slow;
};

Prep PrepareInputs(const std::vector<std::wstring>& files) {
    Prep p;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        POINT cursor;
        GetCursorPos(&cursor);
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST), &mi);
        const POINT origin{mi.rcMonitor.left, mi.rcMonitor.top};
        ComPtr<IWICImagingFactory> wic;
        CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
        auto views = OpenViews();
        const size_t n = std::min(files.size(), kMaxFly);
        p.has.assign(n, 0);
        p.rects.assign(n, {});
        p.images.resize(n);
        p.slow.assign(n, 0);
        for (size_t i = 0; i < n; i++) {
            if (const View* v = PickView(views, NormDir(DirOf(files[i]))))
                p.has[i] = ItemRectOn(*v, files[i], mi.rcMonitor, origin, p.rects[i], nullptr);
            p.images[i] = ShellImage(wic.Get(), files[i], 256, SIIGBF_INCACHEONLY);
            if (!p.images[i]) {
                p.images[i] = ShellImage(wic.Get(), files[i], 256, SIIGBF_ICONONLY);
                p.slow[i] = 1;
            }
        }
        g_uia.Reset();
    }
    CoUninitialize();
    return p;
}

void RunStage(HINSTANCE inst, const std::vector<std::wstring>& files) {
    const double t0 = NowMs();
    std::thread prepThread;
    Prep prep;
    prepThread = std::thread([&] {
        try {
            prep = PrepareInputs(files);
        } catch (...) {
            Log(L"entradas: exceção 0x%08lX", static_cast<unsigned long>(winrt::to_hresult()));
        }
    });
    t.now = NowMs();
    const bool ok = InitWin(inst, 360, 72, 72, false, StageProc, kStageClass, true);
    const double tWin = NowMs() - t0;
    prepThread.join();
    if (!ok) {
        Log(L"palco: falhou ao iniciar");
        ReleaseWin();
        while (!g.finished) {
            PullWire();
            Sleep(50);
        }
        return;
    }
    const float s = t.s;
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(t.monitor, &mi);
    sg.total = files.size();
    sg.center = {float((mi.rcWork.left + mi.rcWork.right) / 2 - t.origin.x),
                 float((mi.rcWork.top + mi.rcWork.bottom) / 2 - t.origin.y) - 24 * s};
    sg.S = (files.size() == 1 ? 128 : 112) * s;
    sg.dockC = {t.card.left + 38 * s, (t.card.top + t.card.bottom) / 2};
    sg.dockS = 34 * s;
    sg.light = Mix(t.accent, 0xFFFFFF, 0.38f);
    // De onde cada arquivo sai: o ícone dele na pasta onde o menu foi aberto.
    std::vector<std::wstring> slow;
    for (size_t i = 0; i < prep.has.size(); i++) {
        Thumb th;
        th.path = files[i];
        th.hasRect = prep.has[i];
        th.rect = prep.rects[i];
        if (!th.hasRect && g_hasAt && PtInRect(&t.monRect, g_at)) {
            // A vista não diz onde está o ícone (explorer-gpu-lv desenha a lista por conta própria):
            // todos saem do ponto do clique.
            const float half = 12 * s, x = float(g_at.x - t.origin.x), y = float(g_at.y - t.origin.y);
            th.rect = {x - half, y - half, x + half, y + half};
            th.hasRect = true;
        }
        th.bmp = ToD2D(prep.images[i].Get());
        if (prep.slow[i]) {
            slow.push_back(files[i]);
            sg.inBatchIndex.push_back(i);
        }
        sg.in.push_back(std::move(th));
    }
    if (!slow.empty()) sg.inBatch = FetchAsync(slow, 256);
    Log(L"palco: janela %.0f ms, pronto em %.0f ms; %u origem(ns), %u miniatura(s) em segundo plano", tWin,
        NowMs() - t0, unsigned(std::count_if(sg.in.begin(), sg.in.end(), [](auto& th) { return th.hasRect; })),
        unsigned(slow.size()));
    t.now = NowMs();
    sg.t0 = g_snapT0 = t.now;
    sg.flyEnd = sg.t0 + kFlyMs + kStaggerMs * double(sg.in.empty() ? 0 : sg.in.size() - 1);
    // Um quadro antes de aparecer: a GPU prepara os efeitos (desfoque, sombra) fora da tela.
    PollCapture();
    StageStep(0);
    t.now = NowMs();
    sg.t0 = g_snapT0 = t.now;
    sg.flyEnd = sg.t0 + kFlyMs + kStaggerMs * double(sg.in.empty() ? 0 : sg.in.size() - 1);
    ShowWindow(t.hwnd, SW_SHOWNOACTIVATE);
    RunLoop([](double dt) {
        PullWire();
        return StageStep(dt);
    });
    sg = {};  // As miniaturas são da placa: antes dela (P-048).
    ReleaseWin();
    UnregisterClassW(kStageClass, inst);
}

std::vector<std::wstring> ReadList(const std::wstring& path) {
    std::vector<std::wstring> out;
    std::string raw;
    if (!ReadAll(path, raw)) return out;
    std::wstring text;
    if (raw.size() >= 2 && uint8_t(raw[0]) == 0xFF && uint8_t(raw[1]) == 0xFE) {
        text.assign(reinterpret_cast<const wchar_t*>(raw.data() + 2), (raw.size() - 2) / 2);
    } else {
        size_t skip = raw.size() >= 3 && raw.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0;
        int n = MultiByteToWideChar(CP_UTF8, 0, raw.data() + skip, int(raw.size() - skip), nullptr, 0);
        text.resize(n);
        MultiByteToWideChar(CP_UTF8, 0, raw.data() + skip, int(raw.size() - skip), text.data(), n);
    }
    size_t at = 0;
    while (at <= text.size()) {
        size_t nl = text.find(L'\n', at);
        std::wstring line = text.substr(at, nl == std::wstring::npos ? std::wstring::npos : nl - at);
        while (!line.empty() && (line.back() == L'\r' || line.back() == L' ')) line.pop_back();
        if (!line.empty()) out.push_back(line);
        if (nl == std::wstring::npos) break;
        at = nl + 1;
    }
    DeleteFileW(path.c_str());
    return out;
}

std::wstring Quote(const std::wstring& a) { return L"\"" + a + L"\""; }

std::wstring TempDir() {
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    return temp;
}

bool WriteLines(const std::wstring& path, const std::vector<std::wstring>& lines) {
    std::wstring text = L"\xFEFF";
    for (const auto& l : lines) text += l + L"\r\n";
    return WriteAll(path, text.data(), text.size() * sizeof(wchar_t));
}

// Os ajustes de "Mais opções…" passados ao conversor.
std::wstring OptsText() {
    wchar_t b[256];
    swprintf(b, 256, L"%d,%.4f,%.2f,%d,%.4f,%d,%u,%u", g_opt.maxSide, g_opt.jpgQuality, g_opt.pdfDpi, g_opt.pageSize,
             g_opt.videoFactor, g_opt.videoKeepSource ? 1 : 0, g_opt.videoHeight, g_opt.audioBps);
    const std::wstring edit = EditText(g_opt.edit), mark = MarkText(g_opt.mark);
    if (!mark.empty()) return std::wstring(b) + L"|" + edit + L"|" + mark;
    return edit.empty() ? std::wstring(b) : std::wstring(b) + L"|" + edit;
}

void ParseOpts(const std::wstring& text) {
    int keep = 1;
    swscanf(text.c_str(), L"%d,%f,%lf,%d,%lf,%d,%u,%u", &g_opt.maxSide, &g_opt.jpgQuality, &g_opt.pdfDpi, &g_opt.pageSize,
            &g_opt.videoFactor, &keep, &g_opt.videoHeight, &g_opt.audioBps);
    g_opt.videoKeepSource = keep != 0;
    if (const size_t bar = text.find(L'|'); bar != std::wstring::npos) {
        const size_t bar2 = text.find(L'|', bar + 1);
        ParseEdit(text.substr(bar + 1, bar2 == std::wstring::npos ? std::wstring::npos : bar2 - bar - 1), g_opt.edit);
        if (bar2 != std::wstring::npos) ParseMark(text.substr(bar2 + 1), g_opt.mark);
    }
}

// Palco: o conversor em espera (aberto pelo mod quando o submenu apareceu) recebe a ordem; sem ele,
// um processo novo. Devolve o processo, para o palco notar se ele parar.
struct Handoff {
    std::wstring name;
    HANDLE event = nullptr, process = nullptr;
    void Release() {
        if (event) {
            SetEvent(event);  // Sem arquivo de ordem, o processo em espera só termina.
            CloseHandle(event);
            event = nullptr;
        }
        if (process) {
            CloseHandle(process);
            process = nullptr;
        }
    }
    ~Handoff() { Release(); }
};

HANDLE StartWorker(Handoff& ho, const std::wstring& wire, const std::wstring& target,
                   const std::vector<std::wstring>& files) {
    const std::wstring stamp = std::to_wstring(GetCurrentProcessId()) + L"-" + std::to_wstring(GetTickCount64());
    const std::wstring list = TempDir() + L"lv-convert-" + stamp + L".txt";
    if (!WriteLines(list, files)) return nullptr;
    std::vector<std::wstring> order = {L"--worker", wire, L"--opts", OptsText()};
    if (!g_opt.outDir.empty()) order.insert(order.end(), {L"--out", g_opt.outDir});
    order.insert(order.end(), {target, L"@" + list});
    if (ho.event && ho.process && WaitForSingleObject(ho.process, 0) == WAIT_TIMEOUT &&
        WriteLines(TempDir() + ho.name + L".args", order)) {
        HANDLE proc = ho.process;
        ho.process = nullptr;
        ho.Release();
        return proc;
    }
    ho.Release();
    wchar_t exe[MAX_PATH];
    ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-convert.exe", exe, MAX_PATH);
    std::wstring cmd = Quote(exe);
    for (const auto& a : order) cmd += L" " + Quote(a);
    STARTUPINFOW si{sizeof(si)};
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) {
        Log(L"palco: não abriu o conversor (%lu)", GetLastError());
        DeleteFileW(list.c_str());
        return nullptr;
    }
    CloseHandle(pi.hThread);
    return pi.hProcess;
}

////////////////////////////////////////////////////////////////////////////////
// Auxiliares do Espiar (tools/peek.inc) e das ferramentas.

std::wstring SizeText(ULONGLONG bytes) {
    const wchar_t* units[] = {L"bytes", L"KB", L"MB", L"GB", L"TB"};
    double v = double(bytes);
    int u = 0;
    while (v >= 1024 && u < 4) {
        v /= 1024;
        u++;
    }
    wchar_t buf[64];
    if (u == 0) swprintf_s(buf, L"%llu bytes", bytes);
    else swprintf_s(buf, v < 10 ? L"%.1f %ls" : L"%.0f %ls", v, units[u]);
    for (wchar_t* p = buf; *p; p++)
        if (*p == L'.') *p = L',';
    return buf;
}

std::wstring DurationText(ULONGLONG ticks100ns) {
    const ULONGLONG sec = ticks100ns / 10000000ULL;
    wchar_t buf[32];
    if (sec >= 3600) swprintf_s(buf, L"%llu:%02llu:%02llu", sec / 3600, sec / 60 % 60, sec % 60);
    else swprintf_s(buf, L"%llu:%02llu", sec / 60, sec % 60);
    return buf;
}

bool IsTextFile(const std::wstring& path) {
    static const wchar_t* const exts[] = {
        L".txt", L".md", L".log", L".json", L".xml", L".csv", L".ini", L".cfg", L".conf", L".yaml", L".yml",
        L".toml", L".c", L".cc", L".cpp", L".cxx", L".h", L".hpp", L".cs", L".py", L".js", L".mjs", L".ts",
        L".tsx", L".jsx", L".css", L".scss", L".bat", L".cmd", L".ps1", L".psm1", L".sh", L".reg", L".sql",
        L".java", L".kt", L".go", L".rs", L".lua", L".rb", L".php", L".gitignore", L".editorconfig", L".srt",
        L".vtt", L".tex", L".nfo", L".props", L".targets", L".sln", L".vcxproj", L".gradle", L".env"};
    const std::wstring e = ExtOf(path);
    for (auto x : exts)
        if (e == x) return true;
    if (KindOf(path) != kOther || !e.empty() && e.size() > 6) return false;
    // Sem extensão conhecida: texto se o começo não tem bytes nulos.
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    char buf[4096];
    DWORD n = 0;
    ReadFile(f, buf, sizeof(buf), &n, nullptr);
    CloseHandle(f);
    if (n == 0) return true;
    if (n >= 2 && BYTE(buf[0]) == 0xFF && BYTE(buf[1]) == 0xFE) return true;
    return std::find(buf, buf + n, '\0') == buf + n;
}

// O começo do arquivo como texto (UTF-16 com BOM, UTF-8 ou a página de código do Windows).
std::wstring ReadTextStart(const std::wstring& path, int maxLines, int& lines) {
    std::wstring out;
    lines = 0;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return out;
    std::string raw(64 * 1024, '\0');
    DWORD n = 0;
    ReadFile(f, raw.data(), DWORD(raw.size()), &n, nullptr);
    CloseHandle(f);
    raw.resize(n);
    if (raw.size() >= 2 && BYTE(raw[0]) == 0xFF && BYTE(raw[1]) == 0xFE) {
        out.assign(reinterpret_cast<const wchar_t*>(raw.data() + 2), (raw.size() - 2) / 2);
    } else {
        size_t skip = raw.size() >= 3 && BYTE(raw[0]) == 0xEF && BYTE(raw[1]) == 0xBB && BYTE(raw[2]) == 0xBF ? 3 : 0;
        // Um caractere UTF-8 cortado no fim do bloco não invalida o resto.
        size_t len = raw.size() - skip;
        for (int back = 0; back < 3 && len > 0 && (BYTE(raw[skip + len - 1]) & 0xC0) == 0x80; back++) len--;
        if (len > 0 && BYTE(raw[skip + len - 1]) >= 0xC0) len--;
        int w = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, raw.data() + skip, int(len), nullptr, 0);
        UINT cp = w > 0 ? CP_UTF8 : CP_ACP;
        DWORD flags = w > 0 ? MB_ERR_INVALID_CHARS : 0;
        if (w <= 0) w = MultiByteToWideChar(cp, 0, raw.data() + skip, int(len), nullptr, 0);
        out.resize(std::max(0, w));
        if (w > 0) MultiByteToWideChar(cp, flags, raw.data() + skip, int(len), out.data(), w);
    }
    // Linhas, tabs em 4 espaços, sem os \r; no máximo maxLines e 400 colunas.
    std::wstring clean;
    int col = 0;
    for (wchar_t c : out) {
        if (c == L'\r') continue;
        if (c == L'\n') {
            if (++lines >= maxLines) break;
            clean += L'\n';
            col = 0;
            continue;
        }
        if (col >= 400) continue;
        if (c == L'\t') {
            const int spaces = 4 - col % 4;
            clean.append(spaces, L' ');
            col += spaces;
        } else if (c >= 0x20 || c == 0) {
            clean += c ? c : L' ';
            col++;
        }
    }
    if (!clean.empty() && clean.back() != L'\n') lines++;
    return clean;
}

#include "tools/ui.inc"
#include "tools/locks.inc"
#include "tools/rename.inc"
#include "tools/organize.inc"
#include "tools/dupes.inc"
#include "tools/trim.inc"
#include "tools/mark.inc"
#include "tools/peek.inc"
#include "tools/clip.inc"
#include "tools/power-tela.inc"
#include "tools/power.inc"

int Main(HINSTANCE inst, std::vector<std::wstring> args, bool dll) {
    // Fora do modo de eficiência (EcoQoS): o Windows desacelera processos sem janela em foco.
    if (!dll) {
        PROCESS_POWER_THROTTLING_STATE pt{PROCESS_POWER_THROTTLING_CURRENT_VERSION,
                                          PROCESS_POWER_THROTTLING_EXECUTION_SPEED |
                                              PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION,
                                          0};
        SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &pt, sizeof(pt));
    }
    if (!dll && args.size() >= 3 && args[1] == L"--handles") return HandleHelper(args[2][0]);  // Quem usa um disco.
    g_fgAtStart = GetForegroundWindow();  // A janela onde o menu foi aberto.
    if (dll) SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    else SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wchar_t env[256];
    if (GetEnvironmentVariableW(L"LVCONVERT_VISIBLE", env, 256)) g_visibleDebug = true;
    if (GetEnvironmentVariableW(L"LVCONVERT_SLOWLOG", env, 256)) g_slowLog = true;
    if (DWORD n = GetEnvironmentVariableW(L"LVCONVERT_SNAP", env, 256); n && n < 256) {
        for (wchar_t* p = env; *p;) {
            wchar_t* end = nullptr;
            double v = wcstod(p, &end);
            if (end == p) break;
            g_snaps.push_back(v);
            p = *end ? end + 1 : end;
        }
        std::sort(g_snaps.begin(), g_snaps.end());
    }
    if (!dll && args.size() >= 4 && args[1] == L"--warm") {
        // Em espera: o mod abre o processo quando o submenu "Converter para" aparece, para o driver
        // da GPU já estar carregado no clique. A ordem chega num arquivo, sinalizada por um evento.
        static ComPtr<ID3D11Device> warmDevice;
        std::thread warm([] {
            D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                              D3D11_SDK_VERSION, &warmDevice, nullptr, nullptr);
        });
        const std::wstring name = args[2];
        HANDLE ev = OpenEventW(SYNCHRONIZE, FALSE, (L"Local\\" + name).c_str());
        HANDLE parent = OpenProcess(SYNCHRONIZE, FALSE, static_cast<DWORD>(_wtoi(args[3].c_str())));
        HANDLE waits[2] = {ev, parent};
        DWORD r = ev && parent ? WaitForMultipleObjects(2, waits, FALSE, 10 * 60 * 1000) : WAIT_FAILED;
        if (ev) CloseHandle(ev);
        if (parent) CloseHandle(parent);
        wchar_t temp[MAX_PATH];
        GetTempPathW(MAX_PATH, temp);
        const std::wstring file = std::wstring(temp) + name + L".args";
        std::vector<std::wstring> order = r == WAIT_OBJECT_0 ? ReadList(file) : std::vector<std::wstring>{};
        DeleteFileW(file.c_str());
        warm.join();
        if (order.empty()) return 0;  // Menu fechado sem converter.
        args.resize(1);
        args.insert(args.end(), order.begin(), order.end());
        g_fgAtStart = GetForegroundWindow();
    }
    const int argc = static_cast<int>(args.size());
    auto& argv = args;
    int a = 1;
    bool gui = true, options = false, peek = false;
    std::wstring workerWire;
    Handoff handoff;
    for (; a < argc; a++) {
        std::wstring flag = argv[a];
        if (flag == L"--nogui") gui = false;
        else if (flag == L"--options") options = true;
        else if (flag == L"--peek") peek = true;
        else if (flag == L"--out" && a + 1 < argc) g_opt.outDir = argv[++a];
        else if (flag == L"--opts" && a + 1 < argc) ParseOpts(argv[++a]);
        else if (flag == L"--worker" && a + 1 < argc) {
            workerWire = argv[++a];
            gui = false;
        } else if (flag == L"--handoff" && a + 3 < argc) {
            // Palco: o mod passa o conversor em espera (alças válidas neste processo, o Explorer).
            handoff.name = argv[++a];
            handoff.event = reinterpret_cast<HANDLE>(_wcstoui64(argv[++a].c_str(), nullptr, 10));
            handoff.process = reinterpret_cast<HANDLE>(_wcstoui64(argv[++a].c_str(), nullptr, 10));
        }
        else if (flag == L"--at" && a + 1 < argc) {
            g_at.x = wcstol(argv[++a].c_str(), nullptr, 10);
            const wchar_t* comma = wcschr(argv[a].c_str(), L',');
            g_at.y = comma ? wcstol(comma + 1, nullptr, 10) : 0;
            g_hasAt = comma != nullptr;
        } else if (flag == L"--index" && a + 1 < argc) {
            g_peekIndex = size_t(_wtoi(argv[++a].c_str()));
        } else if (flag == L"--view" && a + 1 < argc) {
            HWND w = reinterpret_cast<HWND>(static_cast<UINT_PTR>(_wcstoui64(argv[++a].c_str(), nullptr, 10)));
            if (IsWindow(w)) g_peekView = w;
        } else if (flag == L"--near" && a + 1 < argc) {
            const std::wstring v = argv[++a];
            const wchar_t* c1 = wcschr(v.c_str(), L',');
            const wchar_t* c2 = c1 ? wcschr(c1 + 1, L',') : nullptr;
            if (c1) {
                g_near = {wcstol(v.c_str(), nullptr, 10), wcstol(c1 + 1, nullptr, 10)};
                g_nearTop = c2 ? wcstol(c2 + 1, nullptr, 10) : g_near.y;
                g_hasNear = true;
            }
        } else if (flag == L"--beside" && a + 1 < argc) {
            HWND w = reinterpret_cast<HWND>(static_cast<UINT_PTR>(_wcstoui64(argv[++a].c_str(), nullptr, 10)));
            if (IsWindow(w)) g_beside = w;
        } else if (flag == L"--from" && a + 1 < argc) {
            HWND from = reinterpret_cast<HWND>(static_cast<UINT_PTR>(_wcstoui64(argv[++a].c_str(), nullptr, 10)));
            if (IsWindow(from)) g_fgAtStart = from;
        }
        else break;
    }
    if (argc - a < (options || peek ? 1 : 2)) {
        if (dll) return 2;
        MessageBoxW(nullptr, L"Uso: lv-convert.exe [--options] <destino> <arquivos…>", L"Conversor", MB_ICONINFORMATION);
        return 2;
    }
    std::wstring target = options || peek ? L"" : Lower(argv[a++]);
    std::vector<std::wstring> files;
    for (; a < argc; a++) {
        std::wstring arg = argv[a];
        if (!arg.empty() && arg[0] == L'@') {
            for (auto& f : ReadList(arg.substr(1))) files.push_back(f);
        } else {
            wchar_t full[32768];
            DWORD n = GetFullPathNameW(arg.c_str(), ARRAYSIZE(full), full, nullptr);
            files.push_back(n ? std::wstring(full, n) : arg);
        }
    }
    if (files.empty()) return 2;

    winrt::init_apartment(winrt::apartment_type::single_threaded);
    if (gui && !g_visibleDebug) {
        Detached([] {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            bool allowed = false;
            try {
                auto op = capture::GraphicsCaptureAccess::RequestAccessAsync(
                    capture::GraphicsCaptureAccessKind::Borderless);
                if (op.wait_for(std::chrono::seconds(3)) == winrt::Windows::Foundation::AsyncStatus::Completed)
                    allowed = op.GetResults() == winrt::Windows::Security::Authorization::AppCapabilityAccess::
                                                     AppCapabilityAccessStatus::Allowed;
                else op.Cancel();
            } catch (...) {
            }
            g_borderless = allowed ? 2 : 3;
            Log(L"vidro: captura sem borda %ls", allowed ? L"permitida" : L"negada");
            winrt::uninit_apartment();
        });
    }
    if (peek) {
        const int r = RunPeek(inst, files, g_peekIndex, g_peekView);
        winrt::uninit_apartment();
        return r;
    }
    // Ferramentas: um cartão no meio da tela; nada vai para o conversor.
    if (target == L"power") {  // Alt+F4 na área de trabalho (Context Menu (lv)); o arquivo é só um marcador.
        Log(L"ferramenta: power");
        handoff.Release();
        const int r = RunPower(inst);
        winrt::uninit_apartment();
        return r;
    }
    if (target == L"locks" || target == L"rename" || target == L"organize" || target == L"dupes" || target == L"clip") {
        Log(L"ferramenta: %ls, %zu item(ns)", target.c_str(), files.size());
        handoff.Release();  // O conversor aquecido pelo menu não é preciso: termina já.
        const int r = target == L"locks"      ? RunLocks(inst, files)
                      : target == L"rename"   ? RunRename(inst, files)
                      : target == L"organize" ? RunOrganize(inst, files)
                      : target == L"clip"     ? RunClip(inst, files)
                                              : RunDupes(inst, files);
        winrt::uninit_apartment();
        return r;
    }
    // "Cortar vídeo" (e o GIF de um vídeo só): primeiro o cartão com o trecho; depois o palco e o conversor,
    // como "Mais opções…".
    const bool gifCard = target == L"gif" && files.size() == 1 && KindOf(files[0]) == kVideo && !options;
    if ((target == L"trim" || gifCard) && workerWire.empty() && gui && !RunTrim(inst, files, gifCard)) {
        winrt::uninit_apartment();
        return 0;
    }
    if (target == L"mark" && workerWire.empty() && gui && !RunMark(inst, files)) {
        winrt::uninit_apartment();
        return 0;
    }
    if (options && !RunOptions(inst, files, target)) {
        if (dll) winrt::uninit_apartment();
        return 0;
    }
    Log(L"início: %ls, %u arquivo(s), lado %d, jpg %.2f, dpi %.0f, página %d, vídeo %.2f/%u, áudio %u, pasta %ls",
        target.c_str(), static_cast<unsigned>(files.size()), g_opt.maxSide, g_opt.jpgQuality, g_opt.pdfDpi,
        g_opt.pageSize, g_opt.videoFactor, g_opt.videoHeight, g_opt.audioBps,
        g_opt.outDir.empty() ? L"(mesma)" : g_opt.outDir.c_str());
    if (g_opt.edit.Any()) Log(L"edição: %ls", EditText(g_opt.edit).c_str());
    if (g_opt.mark.Any()) Log(L"marca: %ls", MarkText(g_opt.mark).c_str());
    if (dll) {
        // Palco no Explorer; a conversão em outro processo.
        const std::wstring wireName = L"lv-convert-wire-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                                      std::to_wstring(GetTickCount64());
        HANDLE map = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(Wire),
                                        (L"Local\\" + wireName).c_str());
        g_wire = map ? static_cast<Wire*>(MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Wire))) : nullptr;
        g_workerProcess = g_wire ? StartWorker(handoff, wireName, target, files) : nullptr;
        if (g_workerProcess) RunStage(inst, files);
        else Log(L"palco: sem conversor");
        if (g_workerProcess) CloseHandle(g_workerProcess);
        g_workerProcess = nullptr;
        if (g_wire) UnmapViewOfFile(g_wire);
        g_wire = nullptr;
        if (map) CloseHandle(map);
        winrt::uninit_apartment();
        return 0;
    }
    HANDLE map = nullptr;
    if (!workerWire.empty()) {
        // A animação vem primeiro: a conversão usa a GPU (NVENC, decodificação, D2D) com prioridade abaixo
        // do normal, para o palco no Explorer não perder batidas do monitor enquanto um vídeo codifica.
        using SetClassFn = LONG(APIENTRY*)(HANDLE, int);
        if (auto setClass = reinterpret_cast<SetClassFn>(
                GetProcAddress(GetModuleHandleW(L"gdi32.dll"), "D3DKMTSetProcessSchedulingPriorityClass"))) {
            const LONG r = setClass(GetCurrentProcess(), 1 /* D3DKMT_SCHEDULINGPRIORITYCLASS_BELOW_NORMAL */);
            Log(L"conversor: prioridade de GPU abaixo do normal (%ld)", r);
        }
        SetPriorityClass(GetCurrentProcess(), BELOW_NORMAL_PRIORITY_CLASS);
    }
    if (!workerWire.empty()) {
        map = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, (L"Local\\" + workerWire).c_str());
        g_wire = map ? static_cast<Wire*>(MapViewOfFile(map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(Wire))) : nullptr;
        if (!g_wire) Log(L"conversor: memória do palco ausente");
    }
    if (g_wire || gui) ClaimProgressSlot();  // Só conversões que a pessoa vê.
    std::thread worker(Work, target, files);
    std::atomic<bool> workDone{false};
    std::thread pusher;
    if (g_wire || g_progressSlot)
        pusher = std::thread([&] {
            for (int tick = 0; !workDone; tick++) {
                PushWire();
                if (tick % 6 == 0) PushProgress();  // ~50 ms basta para a ilha.
                Sleep(8);
            }
        });
    if (gui) RunStage(inst, files);
    worker.join();
    workDone = true;
    if (pusher.joinable()) pusher.join();
    ReleaseProgressSlot();
    PushWire();  // O estado final (terminado, selecionado).
    if (g_wire) UnmapViewOfFile(g_wire);
    if (map) CloseHandle(map);
    bool ok;
    {
        std::lock_guard lock(g.m);
        ok = g.state == State::Done;
        if (!gui) Log(L"fim: %ls | %ls", g.title.c_str(), g.detail.c_str());
    }
    return ok ? 0 : 1;
}

#ifdef LV_STAGE_DLL
// Chamado pelo mod Context Menu (lv) numa linha de execução própria dentro do Explorer.
extern "C" __declspec(dllexport) int LvStageRun(const wchar_t* cmdLine) {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&LvStageRun), &self);
    int n = 0;
    LPWSTR* raw = CommandLineToArgvW((std::wstring(L"lv-stage ") + cmdLine).c_str(), &n);
    std::vector<std::wstring> args(raw, raw + n);
    LocalFree(raw);
    int r = 1;
    try {
        r = Main(self, std::move(args), true);
    } catch (...) {
        Log(L"palco: exceção");
    }
    LetGpuGo();
    return r;
}
#else
int WINAPI wWinMain(HINSTANCE inst, HINSTANCE, PWSTR, int) {
    int n = 0;
    LPWSTR* raw = CommandLineToArgvW(GetCommandLineW(), &n);
    std::vector<std::wstring> args(raw, raw + n);
    LocalFree(raw);
    return Main(inst, std::move(args), false);
}
#endif
