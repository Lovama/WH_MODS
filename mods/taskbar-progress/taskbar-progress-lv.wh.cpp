// ==WindhawkMod==
// @id              taskbar-progress-lv
// @name            Barra de downloads (lv)
// @description     Downloads do navegador, cópias do Explorer e conversões numa pílula de vidro flutuando acima da barra de tarefas: porcentagem, velocidade e tempo que falta
// @version         1.4.1
// @author          Lovama
// @github          https://github.com/Lovama
// @include         explorer.exe
// @include         chrome.exe
// @include         msedge.exe
// @include         firefox.exe
// @include         brave.exe
// @include         opera.exe
// @include         vivaldi.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -luser32 -lshell32 -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lgdi32 -loleaut32 -lruntimeobject -lwindowsapp
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Barra de downloads (lv)

Uma pílula pequena de **vidro ao vivo** flutua logo acima da barra de tarefas,
no canto direito, enquanto um download, uma cópia ou uma conversão anda:

**[ícone do app]  55%  |  12,4 MB/s / faltam 2 min**

- **Navegadores** (Chrome, Edge, Firefox, Brave, Opera, Vivaldi): o nome do
  arquivo e a velocidade vêm do arquivo parcial que cresce na pasta Downloads.
- **Explorer**: cópias, movimentações e exclusões grandes, só sem o mod Cartão
  de cópia (lv): com ele ligado, quem mostra as cópias é o cartão.
- **Conversor (lv-convert)**: as conversões.

Aparece e some com fade e um deslize curto (devagar-rápido-devagar). Ao
terminar, ✓ "Pronto" por 4 s; um erro mostra "Falhou" por 6 s. Com dois ou
mais ao mesmo tempo, mostra o mais recente e "+1". Com o Cartão de cópia na
tela, a pílula fica logo acima dele. Não aparece por cima de um
jogo ou apresentação em tela cheia. Não tem janela expandida.

- **Clique esquerdo**: abre a pasta Downloads com o arquivo selecionado; depois
  de "Pronto", abre o arquivo.
- **Clique do meio**: esconde até a próxima tarefa.

A Media Island não mostra mais downloads (só música).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- copies: true
  $name: Cópias do Explorer
  $description: Copiar, mover ou excluir arquivos aparece na pílula, se o mod Cartão de cópia (lv) estiver desligado
- downloads: true
  $name: Downloads do navegador
  $description: Downloads do Chrome, Edge, Firefox, Brave, Opera e Vivaldi aparecem na pílula
*/
// ==/WindhawkModSettings==

#include <windows.h>
// ==lv-shared lv-tela-cheia== (tools/shared.py copia shared/lv-tela-cheia.h; editar lá, não aqui)
// lv: há um jogo, um vídeo ou uma apresentação em tela cheia na frente? Avisos e cartões esperam. O estado é o do
// Windows, menos um engano dele: com a barra de tarefas que se esconde, uma janela só maximizada cobre o monitor
// inteiro e pode contar como "ocupado" (aconteceu em 19/12; em 21/12 não). Uma chamada custa ~0,1 ms.
#include <windows.h>
#include <shellapi.h>
bool LvFullScreen() {
    QUERY_USER_NOTIFICATION_STATE state{};
    if (FAILED(SHQueryUserNotificationState(&state))) return false;
    if (state == QUNS_RUNNING_D3D_FULL_SCREEN || state == QUNS_PRESENTATION_MODE) return true;
    if (state != QUNS_BUSY) return false;
    const HWND front = GetForegroundWindow();
    return !front || !IsZoomed(front) || (GetWindowLongW(front, GWL_STYLE) & WS_CAPTION) != WS_CAPTION;
}
// ==/lv-shared lv-tela-cheia==
// ==lv-shared lv-um-so== (tools/shared.py copia shared/lv-um-so.h; editar lá, não aqui)
// lv: um Explorer só. Pastas em processo separado, ou um Explorer aberto como administrador, carregam o mod
// outra vez, e dois cartões iguais apareceriam um sobre o outro. A linha do cartão começa com
//   LvOnlyOne one;
//   if (!one.Wait(L"Local\\lv-<nome>", g_quit)) return;
// e só segue no processo dono; se ele sair (ou cair), o próximo assume. Enquanto espera, o mod não tem janela
// (g_osdWnd nulo) e os ganchos têm de deixar as teclas passar.
struct LvOnlyOne {
    HANDLE mutex = nullptr;

    bool Wait(const wchar_t* name, HANDLE quit) {
        mutex = CreateMutexW(nullptr, FALSE, name);
        if (!mutex) mutex = OpenMutexW(SYNCHRONIZE, FALSE, name);  // Criado por um Explorer de administrador.
        if (!mutex) return true;
        const HANDLE waits[2] = {quit, mutex};
        if (WaitForMultipleObjects(2, waits, FALSE, INFINITE) != WAIT_OBJECT_0) return true;
        CloseHandle(mutex);
        mutex = nullptr;
        return false;
    }
    ~LvOnlyOne() {
        if (!mutex) return;
        ReleaseMutex(mutex);
        CloseHandle(mutex);
    }
};
// ==/lv-shared lv-um-so==
// ==lv-shared lv-base== (tools/shared.py copia shared/lv-base.h; editar lá, não aqui)
// lv: an exception that would reach XAML (and make it end Explorer with
// 0xc000027b) is caught and written here instead: the Windhawk log and
// %LOCALAPPDATA%\lv-erros.log (tools/saude.py shows that file).
static void LvHandlerFailed(const wchar_t* name, int line, unsigned hr) {
    Wh_Log(L"lv: %s falhou (linha %d): 0x%08X", name, line, hr);
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-erros.log", path, MAX_PATH)) return;
    HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              nullptr, OPEN_ALWAYS, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t text[400];
    int n = wsprintfW(text, L"%04u-%02u-%02u %02u:%02u:%02u %s %s linha %d 0x%08X\r\n",
                       t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond,
                       WH_MOD_ID, name, line, hr);
    if (n > 0) {
        char utf8[1200];
        int bytes = WideCharToMultiByte(CP_UTF8, 0, text, n, utf8, sizeof(utf8), nullptr, nullptr);
        DWORD written;
        if (bytes > 0) WriteFile(file, utf8, bytes, &written, nullptr);
    }
    CloseHandle(file);
}

// lv: a thread of the mod's own that can't end the process. An exception
// escaping a thread is std::terminate (0x40000015 in libc++.whl); here it is
// written by LvHandlerFailed instead. Use for every new thread:
//   HANDLE h = LvThread(L"Busca", [] { ... });   // close or wait on h as usual
template <class Fn>
struct LvThreadJob {
    const wchar_t* name;
    Fn fn;
};

template <class Fn>
static DWORD WINAPI LvThreadStart(LPVOID param) {
    LvThreadJob<Fn>* job = static_cast<LvThreadJob<Fn>*>(param);
    try {
        job->fn();
    } catch (...) {
#ifdef WINRT_BASE_H
        LvHandlerFailed(job->name, __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
#else
        LvHandlerFailed(job->name, __LINE__, 0xE06D7363u);  // C++ exception
#endif
    }
    delete job;
    return 0;
}

template <class Fn>
static HANDLE LvThread(const wchar_t* name, Fn fn, DWORD* threadId = nullptr) {
    auto* job = new LvThreadJob<Fn>{name, static_cast<Fn&&>(fn)};
    HANDLE thread = CreateThread(nullptr, 0, LvThreadStart<Fn>, job, 0, threadId);
    if (!thread) delete job;
    return thread;
}
// ==/lv-shared lv-base==
#include <windowsx.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <shellapi.h>
#include <knownfolders.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dwrite.h>
#include <dxgi.h>
#include <inspectable.h>
#include <wrl/client.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <chrono>
#include <cmath>
#include <map>
#include <mutex>
#include <string>
#include <vector>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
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

// Quem mostra o progresso no botão da barra chama ITaskbarList3::SetProgressState/SetProgressValue
// (a classe TaskbarList mora no ExplorerFrame.dll). Os dois métodos são pegos aqui; o progresso vai para a
// tabela pública que a Media Island já lê (docs/CONEXOES.md), numa linha deste processo.

struct ProgressSlot {
    volatile LONG pid;  // 0: livre.
    volatile LONG seq;  // Ímpar enquanto escreve.
    double progress;    // 0..1.
    wchar_t title[128];
    wchar_t detail[192];
};
struct ProgressTable {
    DWORD size;
    DWORD version;
    ProgressSlot slots[8];
};

struct Job {
    HWND hwnd = nullptr;
    TBPFLAG state = TBPF_NOPROGRESS;
    double progress = 0;
    bool hasValue = false;
    ULONGLONG updated = 0;              // GetTickCount64 da última notícia.
    ULONGLONG rateT0 = 0;               // Para o tempo que falta: quando e onde a conta começou.
    double rateP0 = 0;
    bool done = false;                  // Terminou: "Pronto" até doneUntil.
    ULONGLONG doneUntil = 0;
    ULONGLONG errorSince = 0;           // Entrou em erro: "Falhou" por 6 s.
};

constexpr ULONGLONG kDoneMs = 4000, kErrorMs = 6000;

bool g_explorer = false, g_enabled = true;
std::wstring g_app;  // "Chrome", "Edge"…
std::mutex g_m;
std::vector<Job> g_jobs;
HANDLE g_map = nullptr;
ProgressTable* g_table = nullptr;
ProgressSlot* g_slot = nullptr;
std::wstring g_lastTitle, g_lastDetail;
double g_lastProgress = -1;
HANDLE g_stop = nullptr, g_watch = nullptr;
HANDLE g_wake = nullptr;     // Uma tarefa começou: o WatchThread sai do sono.
HANDLE g_changed = nullptr;  // Com nome: a tabela mudou, a barra (no Explorer) lê. O conversor também avisa.
HMODULE g_frame = nullptr;
std::wstring g_fileName, g_speed;  // Navegador: o download que cresce na pasta Downloads (sob g_m).

bool PidAlive(DWORD pid) {
    HANDLE p = OpenProcess(SYNCHRONIZE, FALSE, pid);
    if (!p) return false;
    const bool alive = WaitForSingleObject(p, 0) == WAIT_TIMEOUT;
    CloseHandle(p);
    return alive;
}

// Sob g_m.
bool ClaimSlot() {
    if (g_slot) return true;
    if (!g_map) {
        g_map = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(ProgressTable),
                                   L"Local\\lv-convert-progress");
        if (!g_map) return false;
        g_table = static_cast<ProgressTable*>(MapViewOfFile(g_map, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(ProgressTable)));
        if (!g_table) {
            CloseHandle(g_map);
            g_map = nullptr;
            return false;
        }
        g_table->size = sizeof(ProgressTable);
        g_table->version = 1;
    }
    const LONG self = LONG(GetCurrentProcessId());
    for (auto& slot : g_table->slots) {
        const LONG owner = slot.pid;
        if (owner && owner != self && PidAlive(DWORD(owner))) continue;
        if (InterlockedCompareExchange(&slot.pid, self, owner) == owner) {
            g_slot = &slot;
            g_lastProgress = -1;
            g_lastTitle.clear();
            g_lastDetail.clear();
            return true;
        }
    }
    return false;
}

// Sob g_m.
void ReleaseSlot() {
    if (g_slot) InterlockedExchange(&g_slot->pid, 0);
    g_slot = nullptr;
}

void Copy(wchar_t* to, size_t cap, const std::wstring& from) {
    const size_t n = std::min(from.size(), cap - 1);
    wmemcpy(to, from.data(), n);
    to[n] = 0;
}

std::wstring Remaining(const Job& j, ULONGLONG now) {
    if (j.state != TBPF_NORMAL || !j.hasValue || !j.rateT0) return {};
    const double done = j.progress - j.rateP0, elapsed = double(now - j.rateT0) / 1000.0;
    if (done < 0.02 || elapsed < 2) return {};
    const double left = elapsed * (1 - j.progress) / done;
    if (left < 60) return L" · faltam " + std::to_wstring(std::max(5, int(std::ceil(left / 5)) * 5)) + L" s";
    const int minutes = int(std::lround(left / 60));
    if (minutes < 60) return L" · faltam " + std::to_wstring(minutes) + L" min";
    return L" · faltam " + std::to_wstring(minutes / 60) + L" h " + std::to_wstring(minutes % 60) + L" min";
}

bool Visible(const Job& j, ULONGLONG now) {
    if (j.done) return now < j.doneUntil;
    if (j.state == TBPF_ERROR) return now - j.errorSince < kErrorMs;
    return j.state != TBPF_NOPROGRESS;
}

// Sob g_m: a tarefa mais recente vai para a linha; nenhuma, a linha é devolvida.
// title: o nome do arquivo (ou "Baixando · Chrome", "Copiando arquivos"). detail: o texto para ler, depois
// campos para a ilha separados por U+001F: s=estado (0 andando, 1 começando, 2 pausado, 3 falhou,
// 4 pronto), v=velocidade, l=tempo que falta, a=app.
void Publish() {
    const ULONGLONG now = GetTickCount64();
    const Job* show = nullptr;
    for (const auto& j : g_jobs)
        if (Visible(j, now) && (!show || j.updated > show->updated)) show = &j;
    if (!show || !g_enabled) {
        ReleaseSlot();
        return;
    }
    if (!ClaimSlot()) return;
    const std::wstring name = g_explorer ? std::wstring() : g_fileName;
    const std::wstring title = !name.empty() ? name : g_explorer ? std::wstring(L"Copiando arquivos")
                                                                 : L"Baixando · " + g_app;
    const int percent = int(std::floor(show->progress * 100 + 1e-6));
    std::wstring detail, left;
    int status = 0;
    if (show->done) {
        status = 4;
        detail = L"Pronto";
    } else {
        switch (show->state) {
            case TBPF_INDETERMINATE:
                status = 1;
                detail = g_explorer ? L"Calculando…" : L"Começando…";
                break;
            case TBPF_PAUSED:
                status = 2;
                detail = L"Pausado · " + std::to_wstring(percent) + L"%";
                break;
            case TBPF_ERROR:
                status = 3;
                detail = L"Falhou · " + std::to_wstring(percent) + L"%";
                break;
            default: {
                const std::wstring r = Remaining(*show, now);
                left = r.size() > 3 ? r.substr(3) : std::wstring();
                detail = std::to_wstring(percent) + L"%" + r;
            }
        }
    }
    const std::wstring speed = status == 0 && !g_explorer ? g_speed : std::wstring();
    detail += L"\x1Fs=" + std::to_wstring(status) + L"\x1Fv=" + speed + L"\x1Fl=" + left + L"\x1F" L"a=" +
              (g_explorer ? std::wstring(L"Explorer") : g_app);
    const double progress = status == 1 ? 0.0 : status == 4 ? 1.0 : show->progress;
    if (progress == g_lastProgress && title == g_lastTitle && detail == g_lastDetail) return;
    g_lastProgress = progress;
    g_lastTitle = title;
    g_lastDetail = detail;
    InterlockedIncrement(&g_slot->seq);
    g_slot->progress = progress;
    Copy(g_slot->title, std::size(g_slot->title), title);
    Copy(g_slot->detail, std::size(g_slot->detail), detail);
    InterlockedIncrement(&g_slot->seq);
    if (g_changed) SetEvent(g_changed);
}

Job& JobFor(HWND hwnd) {
    for (auto& j : g_jobs)
        if (j.hwnd == hwnd) return j;
    if (g_wake) SetEvent(g_wake);
    g_jobs.push_back(Job{hwnd});
    return g_jobs.back();
}

void OnState(HWND hwnd, TBPFLAG flags) {
    std::lock_guard l(g_m);
    Job& j = JobFor(hwnd);
    const TBPFLAG before = j.state;
    const ULONGLONG now = GetTickCount64();
    j.state = flags;
    j.updated = now;
    if (flags == TBPF_NOPROGRESS) {
        // Terminou perto do fim (não cancelado nem com erro): "Pronto" por alguns segundos.
        if (!j.done && j.hasValue && j.progress >= 0.9 && before != TBPF_ERROR && before != TBPF_PAUSED) {
            j.done = true;
            j.doneUntil = now + kDoneMs;
        } else if (!j.done) {
            g_jobs.erase(std::remove_if(g_jobs.begin(), g_jobs.end(), [&](const Job& x) { return x.hwnd == hwnd; }),
                         g_jobs.end());
        }
    } else if (flags == TBPF_ERROR && j.hasValue && j.progress >= 0.99) {
        // O Opera pinta o botão de vermelho (erro) ao chegar a 100%: é o fim, não uma falha.
        if (!j.done) {
            j.done = true;
            j.doneUntil = now + kDoneMs;
        }
    } else {
        j.done = false;
        if (flags == TBPF_ERROR && before != TBPF_ERROR) j.errorSince = now;
    }
    if (flags != TBPF_NOPROGRESS && (flags != TBPF_NORMAL || before != TBPF_NORMAL)) {
        j.rateT0 = 0;  // Pausou, voltou ou começou: a conta do tempo recomeça.
    }
    Publish();
}

void OnValue(HWND hwnd, ULONGLONG done, ULONGLONG total) {
    std::lock_guard l(g_m);
    Job& j = JobFor(hwnd);
    const ULONGLONG now = GetTickCount64();
    j.progress = total ? std::clamp(double(done) / double(total), 0.0, 1.0) : 0.0;
    j.hasValue = true;
    j.updated = now;
    if (!(j.done && j.progress >= 0.99)) j.done = false;  // 100% de novo depois do fim: continua "Pronto".
    // Mandar um valor sem estado põe o botão em "normal".
    if (j.state == TBPF_NOPROGRESS || j.state == TBPF_INDETERMINATE) j.state = TBPF_NORMAL;
    if (!j.rateT0 || j.progress < j.rateP0) {
        j.rateT0 = now;
        j.rateP0 = j.progress;
    }
    Publish();
}

using SetProgressValue_t = HRESULT(STDMETHODCALLTYPE*)(ITaskbarList3*, HWND, ULONGLONG, ULONGLONG);
using SetProgressState_t = HRESULT(STDMETHODCALLTYPE*)(ITaskbarList3*, HWND, TBPFLAG);
SetProgressValue_t SetProgressValue_Original;
SetProgressState_t SetProgressState_Original;

HRESULT STDMETHODCALLTYPE SetProgressValue_Hook(ITaskbarList3* self, HWND hwnd, ULONGLONG done, ULONGLONG total) {
    const HRESULT hr = SetProgressValue_Original(self, hwnd, done, total);
    if (SUCCEEDED(hr) && hwnd) OnValue(hwnd, done, total);
    return hr;
}

HRESULT STDMETHODCALLTYPE SetProgressState_Hook(ITaskbarList3* self, HWND hwnd, TBPFLAG flags) {
    const HRESULT hr = SetProgressState_Original(self, hwnd, flags);
    if (SUCCEEDED(hr) && hwnd) OnState(hwnd, flags);
    return hr;
}

// O download que cresce na pasta Downloads: o arquivo parcial escrito por último.
bool ScanDownloads(std::wstring& name, ULONGLONG& size) {
    static std::wstring dir;
    if (dir.empty()) {
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &path)) && path) dir = path;
        CoTaskMemFree(path);
        if (dir.empty()) return false;
    }
    static const wchar_t* const kPartial[] = {L".crdownload", L".opdownload", L".part", L".partial"};
    WIN32_FIND_DATAW fd;
    HANDLE find = FindFirstFileExW((dir + L"\\*").c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                   FIND_FIRST_EX_LARGE_FETCH);
    if (find == INVALID_HANDLE_VALUE) return false;
    FILETIME newest{};
    bool found = false;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        std::wstring file = fd.cFileName, lower = file;
        for (auto& c : lower) c = wchar_t(towlower(c));
        for (const wchar_t* ext : kPartial) {
            const size_t n = wcslen(ext);
            if (lower.size() <= n || lower.compare(lower.size() - n, n, ext) != 0) continue;
            if (!found || CompareFileTime(&fd.ftLastWriteTime, &newest) > 0) {
                newest = fd.ftLastWriteTime;
                found = true;
                // "Unconfirmed 123.crdownload": o Chrome ainda não deu o nome.
                name = lower.rfind(L"unconfirmed ", 0) == 0 ? std::wstring() : file.substr(0, file.size() - n);
                size = (ULONGLONG(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;
            }
            break;
        }
    } while (FindNextFileW(find, &fd));
    FindClose(find);
    return found;
}

std::wstring FormatSpeed(double bytesPerSecond) {
    wchar_t text[32];
    const double mb = bytesPerSecond / (1024.0 * 1024.0);
    if (mb >= 100) swprintf_s(text, L"%d MB/s", int(std::lround(mb)));
    else if (mb >= 1) swprintf_s(text, L"%.1f MB/s", mb);
    else swprintf_s(text, L"%d KB/s", std::max(1, int(std::lround(bytesPerSecond / 1024.0))));
    for (wchar_t* c = text; *c; ++c)
        if (*c == L'.') *c = L',';
    return text;
}

// Uma janela que fechou sem limpar o progresso: some da ilha. O tempo que falta também anda sem notícia nova;
// "Pronto" e "Falhou" somem no tempo deles. No navegador, mede o arquivo que está baixando.
DWORD WINAPI WatchThread(void*) {
    ULONGLONG lastSize = 0, lastTick = 0;
    double rate = 0;
    const HANDLE waits[2] = {g_stop, g_wake};
    for (;;) {
        bool idle;
        {
            std::lock_guard l(g_m);
            idle = g_jobs.empty() && !g_slot;
        }
        if (idle) lastSize = lastTick = 0, rate = 0;
        // Sem tarefa, dorme até a próxima; com tarefa, uma volta por segundo.
        const DWORD got = WaitForMultipleObjects(2, waits, FALSE, idle ? INFINITE : 1000);
        if (got == WAIT_OBJECT_0 + 1) continue;
        if (got != WAIT_TIMEOUT) break;
        bool active = false;
        {
            std::lock_guard l(g_m);
            for (const auto& j : g_jobs)
                if (!j.done && j.state != TBPF_NOPROGRESS) active = true;
        }
        std::wstring name;
        ULONGLONG size = 0;
        const bool found = active && !g_explorer && ScanDownloads(name, size);
        const ULONGLONG now = GetTickCount64();
        if (found) {
            if (lastTick && size >= lastSize && now > lastTick) {
                const double instant = double(size - lastSize) * 1000.0 / double(now - lastTick);
                rate = rate > 0 ? rate * 0.65 + instant * 0.35 : instant;
            } else {
                rate = 0;
            }
            lastSize = size;
            lastTick = now;
        } else if (!active) {
            lastSize = lastTick = 0;
            rate = 0;
        }
        std::lock_guard l(g_m);
        if (found) {
            if (!name.empty()) g_fileName = name;
            g_speed = rate > 0 ? FormatSpeed(rate) : std::wstring();
        }
        const size_t before = g_jobs.size();
        g_jobs.erase(std::remove_if(g_jobs.begin(), g_jobs.end(),
                                    [now](const Job& j) { return !IsWindow(j.hwnd) || (j.done && now >= j.doneUntil); }),
                     g_jobs.end());
        if (g_jobs.empty()) g_fileName.clear(), g_speed.clear();
        if (before || g_slot) Publish();
    }
    return 0;
}

// Os endereços de SetProgressValue e SetProgressState: a tabela de métodos de um TaskbarList criado direto
// pelo ExplorerFrame (sem COM: DllGetClassObject).
bool FindMethods(void*& value, void*& state) {
    g_frame = LoadLibraryExW(L"explorerframe.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_frame) return false;
    using GetClassObject_t = HRESULT(WINAPI*)(REFCLSID, REFIID, void**);
    auto get = reinterpret_cast<GetClassObject_t>(GetProcAddress(g_frame, "DllGetClassObject"));
    IClassFactory* factory = nullptr;
    ITaskbarList3* list = nullptr;
    if (get && SUCCEEDED(get(CLSID_TaskbarList, IID_IClassFactory, reinterpret_cast<void**>(&factory))) && factory) {
        factory->CreateInstance(nullptr, IID_ITaskbarList3, reinterpret_cast<void**>(&list));
        factory->Release();
    }
    if (!list) return false;
    void** vtable = *reinterpret_cast<void***>(list);
    value = vtable[9];   // ITaskbarList3::SetProgressValue
    state = vtable[10];  // ITaskbarList3::SetProgressState
    list->Release();
    return value && state;
}

void LoadSettings() {
    g_enabled = Wh_GetIntSetting(g_explorer ? L"copies" : L"downloads") != 0;
}

////////////////////////////////////////////////////////////////////////////////
// A barra de downloads (só no explorer.exe): uma pílula de vidro ao vivo flutuando acima da barra de
// tarefas, no canto direito, que mostra a tarefa da tabela (downloads, cópias, conversões):
//   [ícone] 55% | 12,4 MB/s / faltam 2 min      ou      [ícone] ✓ | Pronto / arquivo.exe
// Sem janela expandida. Esquerdo: abre a pasta (com o arquivo selecionado) ou, pronto, o arquivo; do meio:
// esconde até a próxima tarefa. Com uma tarefa a tabela é lida 5 vezes por segundo (dados, não animação); sem
// nenhuma, a barra dorme até quem escreve avisar (g_changed), e confere a cada 3 s por garantia (um conversor
// antigo não avisa). Entrada e saída rodam no relógio do DWM (Ease cúbico, devagar-rápido-devagar).

constexpr UINT WM_LV_FRAME = WM_APP + 0x601;  // A peça lv-vidro: um quadro novo da captura.
constexpr wchar_t kBarClass[] = L"LvDownloadBar";
std::atomic<HWND> g_osdWnd{nullptr};  // A janela da barra (nome pedido pela peça lv-vidro).
HANDLE g_barQuit = nullptr, g_barThread = nullptr;

constexpr wchar_t kLvGlassThread[] = L"Barra de downloads: acesso";
constexpr wchar_t kLvGlassLog[] = L"Barra de downloads: captura falhou";
constexpr bool kLvCaptureWithFrame = false;  // Sem a permissão "sem borda", sem vidro (cor sólida).

// ==lv-shared lv-vidro== (tools/shared.py copia shared/lv-vidro.h; editar lá, não aqui)
// Vidro ao vivo: D3D11 + D2D + DirectComposition e a captura WGC do monitor, desfocada pelo D2D.
// O mod define antes: g_osdWnd (std::atomic<HWND>, a janela que recebe WM_LV_FRAME a cada quadro),
// WM_LV_FRAME, kLvGlassThread e kLvGlassLog (nomes), kLvCaptureWithFrame (capturar sem a permissão
// "sem borda"). Precisa de <vector>, <dxgi1_2.h> e <winrt/Windows.Foundation.Collections.h>.
// No mod: o desenho do vidro chama LvGlassUse(janela, crop) ao lado do SetValue do recorte, e o WM_LV_FRAME
// começa com `if (!LvGlassFrame(wParam, visivel)) return 0;`. Teste: tools/test/build.sh vidro e bin/vidro.exe.
// Travas: sempre g_cap.mutex antes do ID2D1Multithread, nunca o contrário.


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

struct Gfx {
    ComPtr<ID3D11Device> d3d;
    ComPtr<ID2D1Factory1> d2dFactory;
    ComPtr<ID2D1Device> d2d;
    ComPtr<ID2D1DeviceContext> res;
    ComPtr<IDCompositionDesktopDevice> dcomp;
    ComPtr<IDWriteFactory> dwrite;
    ComPtr<ID2D1Effect> crop, blur, saturate, shadowWide, shadowNear;
    std::wstring textFamily = L"Segoe UI";
    std::wstring iconFamily = L"Segoe Fluent Icons";
    bool ok = false;
};
[[clang::no_destroy]] Gfx g_gfx;
// Sobe a cada dispositivo novo (o primeiro, ou depois de um driver trocado ou reiniciado): o que o mod guardou
// do anterior (visuais, superfícies, bitmaps) morreu com ele e tem de ser refeito.
int g_lvGfxMade = 0;

// Verdadeiro uma vez por dispositivo novo: o mod refaz o que guardou (um só lugar por mod, depois do EnsureGfx).
bool LvGfxNew() {
    static int seen = 0;
    return std::exchange(seen, g_lvGfxMade) != g_lvGfxMade;
}

bool FamilyExists(const wchar_t* name) {
    ComPtr<IDWriteFontCollection> fonts;
    if (FAILED(g_gfx.dwrite->GetSystemFontCollection(&fonts, FALSE))) return false;
    UINT32 index;
    BOOL exists = FALSE;
    fonts->FindFamilyName(name, &index, &exists);
    return exists;
}

void StopCapture();

bool EnsureGfx() {
    if (g_gfx.ok) {
        if (g_gfx.d3d && g_gfx.d3d->GetDeviceRemovedReason() == S_OK) return true;
        StopCapture();
        g_gfx = Gfx{};
    }
    const D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0,
                                        D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
    if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                                 levels, 4, D3D11_SDK_VERSION, &g_gfx.d3d, nullptr, nullptr))) {
        return false;
    }
    ComPtr<IDXGIDevice> dxgi;
    if (FAILED(g_gfx.d3d.As(&dxgi))) return false;
    D2D1_FACTORY_OPTIONS options{};
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, __uuidof(ID2D1Factory1), &options,
                                 reinterpret_cast<void**>(g_gfx.d2dFactory.GetAddressOf()))) ||
        FAILED(g_gfx.d2dFactory->CreateDevice(dxgi.Get(), &g_gfx.d2d)) ||
        FAILED(g_gfx.d2d->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &g_gfx.res)) ||
        FAILED(DCompositionCreateDevice2(g_gfx.d2d.Get(), __uuidof(IDCompositionDesktopDevice),
                                         reinterpret_cast<void**>(g_gfx.dcomp.GetAddressOf()))) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(g_gfx.dwrite.GetAddressOf())))) {
        g_gfx = Gfx{};
        return false;
    }
    g_gfx.textFamily = FamilyExists(L"Segoe UI Variable Text") ? L"Segoe UI Variable Text" : L"Segoe UI";
    g_gfx.iconFamily = FamilyExists(L"Segoe Fluent Icons") ? L"Segoe Fluent Icons" : L"Segoe MDL2 Assets";
    auto& r = g_gfx.res;
    if (SUCCEEDED(r->CreateEffect(CLSID_D2D1Crop, &g_gfx.crop)) &&
        SUCCEEDED(r->CreateEffect(CLSID_D2D1GaussianBlur, &g_gfx.blur)) &&
        SUCCEEDED(r->CreateEffect(CLSID_D2D1Saturation, &g_gfx.saturate))) {
        g_gfx.crop->SetValue(D2D1_CROP_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        g_gfx.blur->SetInputEffect(0, g_gfx.crop.Get());
        g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
        g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, static_cast<UINT32>(2));  // Quality.
        g_gfx.saturate->SetInputEffect(0, g_gfx.blur.Get());
        g_gfx.saturate->SetValue(0u, 1.15f);
    } else {
        g_gfx.crop.Reset();
        g_gfx.blur.Reset();
        g_gfx.saturate.Reset();
    }
    for (ComPtr<ID2D1Effect>* fx : {std::addressof(g_gfx.shadowWide), std::addressof(g_gfx.shadowNear)}) {
        if (SUCCEEDED(r->CreateEffect(CLSID_D2D1Shadow, fx->GetAddressOf()))) {
            (*fx)->SetValue(D2D1_SHADOW_PROP_OPTIMIZATION, static_cast<UINT32>(2));
        }
    }
    g_gfx.ok = true;
    g_lvGfxMade++;
    return true;
}

D2D1_COLOR_F Rgba(UINT32 rgb, float a = 1.0f) {
    return {((rgb >> 16) & 0xFF) / 255.0f, ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f, a};
}

// Tema (lv): HKCU\Software\Lovama\Tema (docs/CONEXOES.md).
DWORD LvThemeValue(const wchar_t* name, DWORD fallback) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Lovama\\Tema", name, RRF_RT_REG_DWORD, nullptr, &value,
                        &size) == ERROR_SUCCESS
               ? value
               : fallback;
}

struct ThemeGlass {
    UINT32 tint = 0x161616, accent = 0x680081;
    float veil = 0.74f, blur = 40.0f;
} g_glass;

void RefreshTheme() {
    if (const DWORD theme = LvThemeValue(L"Accent", 0xFFFFFFFF); theme != 0xFFFFFFFF) {
        g_glass.accent = theme & 0xFFFFFF;
    } else {
        DWORD color = 0;
        BOOL opaque = FALSE;
        g_glass.accent = SUCCEEDED(DwmGetColorizationColor(&color, &opaque)) ? color & 0xFFFFFF : 0x680081;
    }
    g_glass.tint = LvThemeValue(L"GlassTint", 0x161616) & 0xFFFFFF;
    g_glass.veil = std::min<DWORD>(LvThemeValue(L"GlassVeil", 74), 100) / 100.0f;
    g_glass.blur = float(std::min<DWORD>(LvThemeValue(L"GlassBlur", 40), 120));
}

// O que o vidro lê da tela (o cartão mais o alcance do blur) e a janela dele, em coordenadas do monitor.
struct LvGlassArea {
    RECT source, window;
    int part;  // Uma janela pode ter mais de um vidro (a barra e a lupa da Barra de captura).
};

struct Capture {
    std::mutex mutex;
    capture::GraphicsCaptureItem item{nullptr};
    capture::Direct3D11CaptureFramePool pool{nullptr};
    capture::GraphicsCaptureSession session{nullptr};
    winrt::event_token token{};
    HMONITOR monitor = nullptr;
    RECT monRect{};
    ComPtr<ID3D11Texture2D> last;
    ComPtr<ID2D1Bitmap1> lastBitmap;
    bool running = false;
    std::atomic<bool> valid{false};
    std::atomic<bool> pending{false};
    std::atomic<int> inFlight{0};
    // Onde há vidro agora (LvGlassUse). `areasOld`: outro desenho começou, o próximo LvGlassUse refaz a lista.
    // `idle`: cartão escondido com a captura ainda quente: ninguém é avisado.
    std::mutex areaMutex;
    std::vector<LvGlassArea> areas;
    bool areasOld = false, idle = false;
    // A conferência dos pixels (só na captura, com `mutex`).
    ComPtr<ID3D11Texture2D> probe;
    HANDLE probeReady = nullptr;
    bool still = false;
    int unchecked = 0;
    HMONITOR resume = nullptr;  // A tela apagou com a captura ligada: volta aqui.
};
[[clang::no_destroy]] Capture g_cap;

void LvGlassUse(HWND window, const D2D1_RECT_F& source, int part = 0) {
    LvGlassArea a{{LONG(std::floor(source.left)), LONG(std::floor(source.top)), LONG(std::ceil(source.right)),
                   LONG(std::ceil(source.bottom))},
                  {},
                  part};
    GetWindowRect(window, &a.window);
    OffsetRect(&a.window, -g_cap.monRect.left, -g_cap.monRect.top);
    std::lock_guard lock(g_cap.areaMutex);
    if (g_cap.areasOld) g_cap.areas.clear();
    g_cap.areasOld = g_cap.idle = false;
    for (auto& b : g_cap.areas) {
        if (b.part == part && EqualRect(&b.window, &a.window)) {
            b = a;
            return;
        }
    }
    g_cap.areas.push_back(a);
}

// 0 not asked, 1 asking, 2 allowed, 3 denied (without it Windows draws a
// yellow frame around the captured monitor, so then there is no glass).
std::atomic<int> g_borderless{0};
std::atomic<bool> g_lvGlassDone{false};  // LvGlassJoinAccess ran: the mod is unloading.
HANDLE g_lvAccessThread = nullptr;  // The access request's thread (Wh_ModUninit waits: LvGlassJoinAccess).

void RequestBorderless() {
    int expected = 0;
    if (g_lvGlassDone || !g_borderless.compare_exchange_strong(expected, 1)) return;
    HANDLE thread = LvThread(kLvGlassThread, [] {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        bool allowed = false;
        try {
            auto op = capture::GraphicsCaptureAccess::RequestAccessAsync(capture::GraphicsCaptureAccessKind::Borderless);
            if (op.wait_for(std::chrono::seconds(5)) == winrt::Windows::Foundation::AsyncStatus::Completed) {
                allowed = op.GetResults() ==
                          winrt::Windows::Security::Authorization::AppCapabilityAccess::AppCapabilityAccessStatus::Allowed;
            } else {
                op.Cancel();
            }
        } catch (...) {
        }
        g_borderless = allowed ? 2 : 3;
        winrt::uninit_apartment();
    });
    if (thread) g_lvAccessThread = thread;
    else g_borderless = 3;
}

// Tela apagada: não há vblank, e com uma captura aberta e algo se mexendo (o progresso de uma cópia longa) o
// compositor gira sem ritmo (medido em 21/12: 6.865 quadros/s, um núcleo inteiro). O aviso de energia chega
// numa linha do sistema; o WM_LV_FRAME com wParam 1 leva para a linha do cartão, que para e religa a captura.
std::atomic<bool> g_lvScreenOff{false};
HANDLE g_lvScreenNotify = nullptr;
std::atomic<int> g_lvScreenCalls{0};

ULONG CALLBACK LvGlassScreen(PVOID, ULONG type, PVOID data) {
    g_lvScreenCalls++;
    const auto* setting = static_cast<const POWERBROADCAST_SETTING*>(data);
    if (type == PBT_POWERSETTINGCHANGE && setting && setting->DataLength >= sizeof(DWORD)) {
        const bool off = *reinterpret_cast<const DWORD*>(setting->Data) == 0;
        if (g_lvScreenOff.exchange(off) != off) {
            if (HWND h = g_osdWnd) PostMessageW(h, WM_LV_FRAME, 1, 0);
        }
    }
    g_lvScreenCalls--;
    return 0;
}

void LvGlassWatchScreen(bool on) {
    using RegisterFn = DWORD(WINAPI*)(LPCGUID, DWORD, HANDLE, HANDLE*);
    using UnregisterFn = DWORD(WINAPI*)(HANDLE);
    if (on == (g_lvScreenNotify != nullptr) || (on && g_lvGlassDone)) return;
    HMODULE power = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!power) return;
    if (on) {
        static constexpr GUID kDisplayState{
            0x6FE69556, 0x704A, 0x47A0, {0x8F, 0x24, 0xC2, 0x8D, 0x93, 0x6F, 0xDA, 0x47}};
        struct {
            ULONG(CALLBACK* call)(PVOID, ULONG, PVOID);
            PVOID context;
        } params{LvGlassScreen, nullptr};
        auto subscribe = reinterpret_cast<RegisterFn>(GetProcAddress(power, "PowerSettingRegisterNotification"));
        HANDLE handle = nullptr;
        if (subscribe && subscribe(&kDisplayState, 2 /*DEVICE_NOTIFY_CALLBACK*/, &params, &handle) == ERROR_SUCCESS)
            g_lvScreenNotify = handle;  // Fica com a powrprof.dll carregada.
        else FreeLibrary(power);
        return;
    }
    if (auto stop = reinterpret_cast<UnregisterFn>(GetProcAddress(power, "PowerSettingUnregisterNotification")))
        stop(g_lvScreenNotify);
    g_lvScreenNotify = nullptr;
    while (g_lvScreenCalls > 0) Sleep(1);
    FreeLibrary(power);
}

// Wh_ModUninit, after the card's thread ended: the access request can still be
// waiting (up to 5 s); unloading the mod under it would leave the thread running
// code that is gone. The same for the screen notice.
void LvGlassJoinAccess() {
    g_lvGlassDone = true;
    LvGlassWatchScreen(false);
    if (!g_lvAccessThread) return;
    WaitForSingleObject(g_lvAccessThread, 6000);
    CloseHandle(g_lvAccessThread);
    g_lvAccessThread = nullptr;
}

// O que fazer com um quadro novo da tela. O compositor entrega um quadro também quando só a janela do cartão
// muda, e ela nem aparece na captura: desenhar nesse caso provocaria o próximo quadro, para sempre (medido em
// 21/12: 180 desenhos/s com a tela parada). Fora do que o vidro lê, nada; dentro, desenhar; e conferir os
// pixels quando a mudança pode ser só nossa (cabe na janela de um cartão) ou a cada 8 quadros sem conferir
// (dois cartões lado a lado, de mods diferentes, se provocariam).
enum class LvLook { Nothing, Check, Draw };

LvLook LvGlassLook(capture::Direct3D11CaptureFrame const& frame, std::vector<RECT>& parts) {
    if (!g_cap.valid) return LvLook::Draw;  // O primeiro quadro: o cartão estava esperando o vidro.
    std::vector<LvGlassArea> areas;
    {
        std::lock_guard lock(g_cap.areaMutex);
        if (g_cap.idle) return LvLook::Nothing;
        areas = g_cap.areas;
    }
    if (areas.empty()) return LvLook::Draw;
    std::vector<RECT> dirty;  // Vazio (Windows sem a lista): conferir tudo o que o vidro lê.
    try {
        for (auto const& r : frame.DirtyRegions()) dirty.push_back({r.X, r.Y, r.X + r.Width, r.Y + r.Height});
    } catch (...) {
    }
    bool ours = true;
    for (const auto& a : areas) {
        RECT part = dirty.empty() ? a.source : RECT{};
        for (const RECT& d : dirty) {
            RECT hit;
            if (!IntersectRect(&hit, &d, &a.source)) continue;
            UnionRect(&part, &part, &hit);
            bool inside = false;
            for (const auto& b : areas) {
                if (RECT in; IntersectRect(&in, &d, &b.window) && EqualRect(&in, &d)) inside = true;
            }
            if (!inside) ours = false;
        }
        if (!IsRectEmpty(&part)) parts.push_back(part);
    }
    if (parts.empty()) return LvLook::Nothing;
    return ours || g_cap.still || ++g_cap.unchecked >= 8 ? LvLook::Check : LvLook::Draw;
}

// Os pedaços do quadro anterior (g_cap.last) e os do novo, um embaixo do outro, para a memória.
bool LvGlassProbe(ID3D11DeviceContext* ctx, ID3D11Texture2D* fresh, const std::vector<RECT>& parts) {
    UINT w = 0, h = 0;
    for (const RECT& r : parts) {
        w = std::max(w, UINT(r.right - r.left));
        h += 2 * UINT(r.bottom - r.top);
    }
    D3D11_TEXTURE2D_DESC have{};
    if (g_cap.probe) g_cap.probe->GetDesc(&have);
    if (have.Width < w || have.Height < h) {
        g_cap.probe.Reset();
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = (std::max(w, have.Width) + 63) & ~63u;
        desc.Height = (std::max(h, have.Height) + 63) & ~63u;
        desc.MipLevels = desc.ArraySize = 1;
        desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.Usage = D3D11_USAGE_STAGING;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        if (FAILED(g_gfx.d3d->CreateTexture2D(&desc, nullptr, &g_cap.probe))) return false;
    }
    if (!g_cap.probeReady) g_cap.probeReady = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    ComPtr<IDXGIDevice2> dxgi;
    if (!g_cap.probeReady || FAILED(g_gfx.d3d.As(&dxgi))) return false;
    UINT y = 0;
    for (const RECT& r : parts) {
        const D3D11_BOX box{UINT(r.left), UINT(r.top), 0, UINT(r.right), UINT(r.bottom), 1};
        const UINT height = UINT(r.bottom - r.top);
        ctx->CopySubresourceRegion(g_cap.probe.Get(), 0, 0, y, 0, g_cap.last.Get(), 0, &box);
        ctx->CopySubresourceRegion(g_cap.probe.Get(), 0, 0, y + height, 0, fresh, 0, &box);
        y += 2 * height;
    }
    return SUCCEEDED(dxgi->EnqueueSetEvent(g_cap.probeReady));  // Avisa quando a GPU acabar, sem prender ninguém.
}

bool LvGlassDiffers(ID3D11DeviceContext* ctx, ID2D1Multithread* mt, const std::vector<RECT>& parts) {
    // Uma GPU ocupada demais (um jogo): na dúvida, mudou.
    if (WaitForSingleObject(g_cap.probeReady, 20) != WAIT_OBJECT_0) return true;
    D3D11_MAPPED_SUBRESOURCE m{};
    if (mt) mt->Enter();
    const HRESULT hr = ctx->Map(g_cap.probe.Get(), 0, D3D11_MAP_READ, 0, &m);
    if (mt) mt->Leave();
    if (FAILED(hr)) return true;
    bool differs = false;
    const BYTE* row = static_cast<const BYTE*>(m.pData);
    for (const RECT& r : parts) {
        const size_t bytes = size_t(r.right - r.left) * 4, height = size_t(r.bottom - r.top);
        for (size_t i = 0; i < height && !differs; i++)
            differs = memcmp(row + i * m.RowPitch, row + (height + i) * m.RowPitch, bytes) != 0;
        if (differs) break;
        row += 2 * height * m.RowPitch;
    }
    if (mt) mt->Enter();
    ctx->Unmap(g_cap.probe.Get(), 0);
    if (mt) mt->Leave();
    return differs;
}

void OnFrame(capture::Direct3D11CaptureFramePool const& sender, winrt::Windows::Foundation::IInspectable const&) {
    g_cap.inFlight++;
    try {
        auto frame = sender.TryGetNextFrame();
        if (frame) {
            auto surface = frame.Surface();
            winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
            reinterpret_cast<::IUnknown*>(winrt::get_abi(surface))
                ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess, access.put_void());
            ComPtr<ID3D11Texture2D> tex;
            if (access && SUCCEEDED(access->GetInterface(__uuidof(ID3D11Texture2D),
                                                         reinterpret_cast<void**>(tex.GetAddressOf())))) {
                std::lock_guard lock(g_cap.mutex);
                if (g_cap.running && g_cap.last && g_gfx.d3d) {
                    D3D11_TEXTURE2D_DESC a{}, b{};
                    tex->GetDesc(&a);
                    g_cap.last->GetDesc(&b);
                    if (a.Width == b.Width && a.Height == b.Height && a.Format == b.Format) {
                        ComPtr<ID2D1Multithread> mt;
                        g_gfx.d2dFactory.As(&mt);
                        ComPtr<ID3D11DeviceContext> ctx;
                        g_gfx.d3d->GetImmediateContext(&ctx);
                        std::vector<RECT> parts;
                        const LvLook look = LvGlassLook(frame, parts);
                        if (mt) mt->Enter();
                        const bool probed = look == LvLook::Check && LvGlassProbe(ctx.Get(), tex.Get(), parts);
                        ctx->CopyResource(g_cap.last.Get(), tex.Get());
                        if (mt) mt->Leave();
                        g_cap.valid = true;
                        bool draw = look == LvLook::Draw;
                        if (look == LvLook::Check) {
                            draw = !probed || LvGlassDiffers(ctx.Get(), mt.Get(), parts);
                            g_cap.still = !draw;
                            g_cap.unchecked = 0;
                        }
                        HWND h = g_osdWnd;
                        if (draw && h && !g_cap.pending.exchange(true)) PostMessageW(h, WM_LV_FRAME, 0, 0);
                    }
                }
            }
            frame.Close();
        }
    } catch (...) {
    }
    g_cap.inFlight--;
}

void StopCapture() {
    capture::GraphicsCaptureSession session{nullptr};
    capture::Direct3D11CaptureFramePool pool{nullptr};
    winrt::event_token token{};
    {
        std::lock_guard lock(g_cap.mutex);
        g_cap.running = false;
        g_cap.valid = false;
        session = std::move(g_cap.session);
        pool = std::move(g_cap.pool);
        token = g_cap.token;
        g_cap.session = nullptr;
        g_cap.pool = nullptr;
        g_cap.token = {};
        g_cap.resume = nullptr;
    }
    try { if (pool) pool.FrameArrived(token); } catch (...) {}
    try { if (session) session.Close(); } catch (...) {}
    try { if (pool) pool.Close(); } catch (...) {}
    while (g_cap.inFlight > 0) Sleep(1);
    g_cap.last.Reset();
    g_cap.lastBitmap.Reset();
    g_cap.probe.Reset();
    g_cap.item = nullptr;
    g_cap.monitor = nullptr;
}

bool StartCapture(HMONITOR monitor) {
    // Sem a permissão "sem borda" o Windows desenha uma moldura amarela: sem vidro, a não ser
    // num mod que precisa da captura mesmo assim (kLvCaptureWithFrame).
    if ((kLvCaptureWithFrame ? g_borderless < 2 : g_borderless != 2) || !monitor || !g_gfx.ok) return false;
    if (g_cap.running && g_cap.monitor == monitor) return true;
    StopCapture();
    LvGlassWatchScreen(true);
    if (g_lvScreenOff) {  // Ninguém vendo: a captura começa quando a tela acender (LvGlassFrame).
        g_cap.resume = monitor;
        return true;
    }
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(monitor, &mi)) return false;
    try {
        auto factory = winrt::get_activation_factory<capture::GraphicsCaptureItem>();
        winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
        winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(factory))
                                 ->QueryInterface(kIID_IGraphicsCaptureItemInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(interop->CreateForMonitor(monitor, kIID_IGraphicsCaptureItem, &raw));
        capture::GraphicsCaptureItem item{raw, winrt::take_ownership_from_abi};
        auto size = item.Size();
        if (size.Width <= 0 || size.Height <= 0) return false;
        ComPtr<IDXGIDevice> dxgi;
        winrt::check_hresult(g_gfx.d3d.As(&dxgi));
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
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        ComPtr<ID3D11Texture2D> last;
        winrt::check_hresult(g_gfx.d3d->CreateTexture2D(&desc, nullptr, &last));
        ComPtr<IDXGISurface> lastSurface;
        winrt::check_hresult(last.As(&lastSurface));
        ComPtr<ID2D1Bitmap1> lastBitmap;
        D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        winrt::check_hresult(g_gfx.res->CreateBitmapFromDxgiSurface(lastSurface.Get(), &props, &lastBitmap));
        auto pool = capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
            device, directx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, size);
        auto session = pool.CreateCaptureSession(item);
        try { session.IsBorderRequired(false); } catch (...) {}
        try { session.IsCursorCaptureEnabled(false); } catch (...) {}
        // Sem isto a captura entrega no máximo 60 quadros/s (o intervalo padrão é de 16 ms). E a lista do que
        // mudou em cada quadro (LvGlassLook).
        try { session.MinUpdateInterval(std::chrono::milliseconds(1)); } catch (...) {}
        try { session.DirtyRegionMode(capture::GraphicsCaptureDirtyRegionMode::ReportOnly); } catch (...) {}
        {
            std::lock_guard lock(g_cap.areaMutex);
            g_cap.areas.clear();
            g_cap.areasOld = g_cap.idle = false;
        }
        {
            std::lock_guard lock(g_cap.mutex);
            g_cap.still = false;
            g_cap.unchecked = 0;
            g_cap.pending = false;
            g_cap.item = item;
            g_cap.pool = pool;
            g_cap.session = session;
            g_cap.monitor = monitor;
            g_cap.monRect = mi.rcMonitor;
            g_cap.last = last;
            g_cap.lastBitmap = lastBitmap;
            g_cap.valid = false;
            g_cap.running = true;
            g_cap.token = pool.FrameArrived(OnFrame);
        }
        session.StartCapture();
        return true;
    } catch (...) {
        Wh_Log(L"%s", kLvGlassLog);
    }
    StopCapture();
    return false;
}

// O começo do WM_LV_FRAME, na linha do cartão. Falso: não há o que desenhar. wParam 1: a tela apagou (a captura
// para) ou acendeu (volta).
bool LvGlassFrame(WPARAM screen, bool visible) {
    if (screen) {
        if (g_lvScreenOff) {
            if (HMONITOR monitor = g_cap.running ? g_cap.monitor : nullptr) {
                StopCapture();
                g_cap.resume = monitor;
            }
        } else if (HMONITOR monitor = std::exchange(g_cap.resume, nullptr)) {
            StartCapture(monitor);
        }
        return false;
    }
    g_cap.pending = false;
    std::lock_guard lock(g_cap.areaMutex);
    g_cap.areasOld = true;
    g_cap.idle = !visible;
    return visible;
}

double NowMs() {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return t.QuadPart * 1000.0 / freq.QuadPart;
}

double SinceMs(LARGE_INTEGER start) {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return (t.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
}

double EaseInOut(double t) {
    t = std::clamp(t, 0.0, 1.0);
    return t < 0.5 ? 4 * t * t * t : 1 - std::pow(-2 * t + 2, 3) / 2;
}

// Cubic ease in-out (slow-fast-slow, no overshoot) as a compositor animation:
// it runs on the DWM's clock, at the monitor's rate.
ComPtr<IDCompositionAnimation> Ease(double from, double to, double ms) {
    ComPtr<IDCompositionAnimation> a;
    if (FAILED(g_gfx.dcomp->CreateAnimation(&a))) return nullptr;
    const double d = std::max(ms, 1.0) / 1000.0, h = d / 2, delta = to - from;
    a->AddCubic(0.0, float(from), 0.0f, 0.0f, float(4 * delta / (d * d * d)));
    a->AddCubic(h, float(from + delta * 0.5), float(delta * 3 / d), float(-delta * 6 / (d * d)),
                float(delta * 4 / (d * d * d)));
    a->End(d, float(to));
    return a;
}

ComPtr<ID2D1Bitmap1> TargetBitmap(int w, int h) {
    ComPtr<ID2D1Bitmap1> b;
    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_TARGET, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    g_gfx.res->CreateBitmap({static_cast<UINT32>(std::max(w, 1)), static_cast<UINT32>(std::max(h, 1))}, nullptr, 0,
                            props, &b);
    return b;
}

void Present(IDCompositionSurface* surface, ID2D1Bitmap1* bitmap) {
    if (!surface || !bitmap) return;
    ComPtr<ID2D1DeviceContext> dc;
    POINT off{};
    if (FAILED(surface->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), reinterpret_cast<void**>(dc.GetAddressOf()),
                                  &off))) {
        return;
    }
    dc->SetDpi(96, 96);
    dc->SetTransform(D2D1::Matrix3x2F::Translation(float(off.x), float(off.y)));
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->DrawBitmap(bitmap, nullptr, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
    surface->EndDraw();
}
// ==/lv-shared lv-vidro==

enum class Phase { Hidden, Shown, Closing };
constexpr double kInMs = 200.0, kOutMs = 240.0, kGlassMs = 160.0, kPollMs = 200.0, kIdleMs = 3000.0;
constexpr float kCardW = 240.0f, kCardH = 40.0f, kMargin = 28.0f, kGap = 12.0f;

struct BarJob {
    bool any = false;
    LONG pid = 0;
    double progress = 0;
    int status = 0;  // 0 andando, 1 começando, 2 pausado, 3 falhou, 4 pronto.
    bool fields = false;
    std::wstring title, human, speed, left, app;
    int others = 0;
};

struct IconPixels {
    UINT w = 0, h = 0;
    std::vector<BYTE> pixels;  // BGRA pré-multiplicado.
};

struct Bar {
    HWND hwnd = nullptr;
    float s = 1.0f;
    int w = 0, h = 0;
    D2D1_RECT_F card{};
    HMONITOR monitor = nullptr;
    Phase phase = Phase::Hidden;
    bool backShown = false, hover = false, dismissed = false;
    int above = 0;  // Onde começa o cartão de cópia por baixo dela (0: nenhum).
    double opFrom = 0, opTo = 0, opMs = 1;
    LARGE_INTEGER opStart{};
    BarJob job;
    std::wstring drawnKey;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, chrome, hoverVisual;
    ComPtr<IDCompositionEffectGroup> rootFx, backFx, hoverFx;
    ComPtr<IDCompositionTranslateTransform> slide;
    ComPtr<IDCompositionRectangleClip> backClip;
    ComPtr<IDCompositionSurface> backSurface, chromeSurface, hoverSurface;
    ComPtr<ID2D1Bitmap1> blurTarget;
    ComPtr<IDWriteTextFormat> percent, glyph, line, more;
    HANDLE timer = nullptr;  // Etapas: 2 a saída acabou -> esconder; 3 parado -> parar a captura.
    HANDLE poll = nullptr;   // Periódico: ler a tabela (kPollMs com tarefa, kIdleMs sem).
    int timerStage = 0;
};
[[clang::no_destroy]] Bar g_bar;

HANDLE g_barMap = nullptr;
ProgressTable* g_barTable = nullptr;
bool g_barActive = false;  // Havia tarefa na última leitura.
int g_barRows = 0;         // Linhas ocupadas na tabela, mostradas ou não.

void SetBarStage(int stage, double ms) {
    g_bar.timerStage = stage;
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(ms * 10000.0);
    SetWaitableTimer(g_bar.timer, &due, 0, nullptr, nullptr, FALSE);
}

void SetBarPoll(double ms) {
    static double now = 0;
    if (ms == now) return;
    now = ms;
    LARGE_INTEGER due;
    due.QuadPart = -static_cast<LONGLONG>(ms * 10000.0);
    SetWaitableTimerEx(g_bar.poll, &due, LONG(ms), nullptr, nullptr, nullptr, ms == kIdleMs ? 1000 : 0);
}

// O Cartão de cópia (lv) mostra as cópias? E onde ele começa na tela (0: não está à mostra). docs/CONEXOES.md.
bool CopyCard(int& top) {
    bool on = false;
    top = 0;
    for (HWND h = nullptr; (h = FindWindowExW(nullptr, h, L"CopyCardLv", nullptr));) {
        if (GetPropW(h, L"LvCopyCard")) on = true;
        if (const INT_PTR at = reinterpret_cast<INT_PTR>(GetPropW(h, L"LvCopyCardTop"))) top = int(at - 0x10000);
    }
    return on;
}

// Avisa o Som da partida (lv) que uma tarefa acabou: o que era (0 conversão, 1 cópia, 2 download) e quantos segundos
// levou. Ele decide se toca.
void TellFinished(int kind, ULONGLONG ms) {
    if (HWND h = FindWindowW(L"LvBattleSound", nullptr)) PostMessageW(h, WM_APP + 0x701, kind, LPARAM(ms / 1000));
}

// Acompanha cada linha da tabela, para saber quando a tarefa dela termina bem.
struct Track {
    ULONGLONG since = 0;  // 0: nada andando.
    double progress = 0;
    int status = 0, kind = 0;
};
Track g_tracks[8];

void Follow(int i, const BarJob* j) {
    Track& t = g_tracks[i];
    const ULONGLONG now = GetTickCount64();
    const bool over = !j || j->status == 4;
    if (over) {
        // Pronto; ou a linha sumiu perto do fim (o conversor só devolve a linha). Pausado e com falha não contam.
        if (t.since && (j || (t.progress >= 0.9 && t.status == 0))) TellFinished(t.kind, now - t.since);
        t = Track{};
        return;
    }
    if (!t.since) t.since = now;
    t.progress = j->progress;
    t.status = j->status;
    t.kind = !j->fields ? 0 : j->app == L"Explorer" ? 1 : 2;
}

// A tarefa mais recente da tabela (a linha que mudou por último) e quantas outras há.
BarJob ReadBarJob() {
    static LONG lastSeq[8] = {}, lastPid[8] = {};
    static ULONGLONG changed[8] = {};
    BarJob best;
    if (!g_barTable) {
        if (!g_barMap)
            g_barMap = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(ProgressTable),
                                          L"Local\\lv-convert-progress");
        if (g_barMap) g_barTable = static_cast<ProgressTable*>(MapViewOfFile(g_barMap, FILE_MAP_READ, 0, 0, 0));
        if (!g_barTable) return best;
    }
    const ULONGLONG now = GetTickCount64();
    g_barRows = 0;
    ULONGLONG bestChanged = 0;
    int count = 0, cardTop = 0;
    const bool copyCard = CopyCard(cardTop);
    for (int i = 0; i < 8; i++) {
        auto& slot = g_barTable->slots[i];
        const LONG pid = slot.pid;
        if (!pid || !PidAlive(DWORD(pid))) {
            Follow(i, nullptr);
            continue;
        }
        BarJob read;
        bool ok = false;
        for (int attempt = 0; attempt < 4 && !ok; attempt++) {
            const LONG before = slot.seq;
            if (before & 1) {
                Sleep(0);
                continue;
            }
            MemoryBarrier();
            read = BarJob{};
            read.pid = pid;
            read.progress = std::clamp(slot.progress, 0.0, 1.0);
            read.title.assign(slot.title, wcsnlen(slot.title, std::size(slot.title)));
            const std::wstring detail(slot.detail, wcsnlen(slot.detail, std::size(slot.detail)));
            MemoryBarrier();
            if (slot.seq != before || slot.pid != pid) continue;
            ok = true;
            if (before != lastSeq[i] || pid != lastPid[i]) {
                changed[i] = now;
                lastSeq[i] = before;
                lastPid[i] = pid;
            }
            const size_t mark = detail.find(L'\x1F');
            read.human = detail.substr(0, mark);
            read.fields = mark != std::wstring::npos;
            for (size_t at = mark; at != std::wstring::npos;) {
                const size_t next = detail.find(L'\x1F', at + 1);
                const std::wstring f =
                    detail.substr(at + 1, next == std::wstring::npos ? std::wstring::npos : next - at - 1);
                if (f.size() >= 2 && f[1] == L'=') {
                    const std::wstring v = f.substr(2);
                    if (f[0] == L's') read.status = std::clamp(_wtoi(v.c_str()), 0, 4);
                    else if (f[0] == L'v') read.speed = v;
                    else if (f[0] == L'l') read.left = v;
                    else if (f[0] == L'a') read.app = v;
                }
                at = next;
            }
        }
        if (!ok) continue;
        Follow(i, &read);
        g_barRows++;
        if (copyCard && read.fields && read.app == L"Explorer") continue;  // O cartão de cópia já mostra.
        count++;
        if (!best.any || changed[i] > bestChanged) {
            best = std::move(read);
            best.any = true;
            bestChanged = changed[i];
        }
    }
    best.others = std::max(0, count - 1);
    return best;
}

// O ícone do programa dono da linha (navegador, Explorer, conversor), pelo pid. Guardado por executável.
const IconPixels* JobIcon(LONG pid) {
    static std::map<std::wstring, IconPixels> cache;
    std::wstring path;
    if (HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, DWORD(pid))) {
        wchar_t buffer[MAX_PATH];
        DWORD size = MAX_PATH;
        if (QueryFullProcessImageNameW(process, 0, buffer, &size)) path.assign(buffer, size);
        CloseHandle(process);
    }
    if (path.empty()) return nullptr;
    if (auto it = cache.find(path); it != cache.end()) return it->second.pixels.empty() ? nullptr : &it->second;
    IconPixels& icon = cache[path];
    ComPtr<IShellItem> item;
    ComPtr<IShellItemImageFactory> factory;
    HBITMAP hbitmap = nullptr;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&item))) || !item ||
        FAILED(item.As(&factory)) || FAILED(factory->GetImage({48, 48}, SIIGBF_ICONONLY, &hbitmap)) || !hbitmap)
        return nullptr;
    BITMAP info{};
    GetObjectW(hbitmap, sizeof(info), &info);
    const int width = info.bmWidth, height = std::abs(info.bmHeight);
    std::vector<BYTE> pixels(size_t(std::max(width, 0)) * std::max(height, 0) * 4);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = width;
    bi.bmiHeader.biHeight = -height;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC dc = GetDC(nullptr);
    const int rows = width > 0 ? GetDIBits(dc, hbitmap, 0, height, pixels.data(), &bi, DIB_RGB_COLORS) : 0;
    ReleaseDC(nullptr, dc);
    DeleteObject(hbitmap);
    if (rows != height || width <= 0) return nullptr;
    // Os ícones do shell vêm retos ou pré-multiplicados; o D2D quer pré-multiplicado.
    bool anyAlpha = false, straight = false;
    for (size_t i = 0; i < pixels.size(); i += 4) {
        if (pixels[i + 3]) anyAlpha = true;
        if (pixels[i] > pixels[i + 3] || pixels[i + 1] > pixels[i + 3] || pixels[i + 2] > pixels[i + 3])
            straight = true;
    }
    for (size_t i = 0; i < pixels.size(); i += 4) {
        if (!anyAlpha) {
            pixels[i + 3] = 255;
            continue;
        }
        if (straight)
            for (int c = 0; c < 3; ++c) pixels[i + c] = BYTE(pixels[i + c] * pixels[i + 3] / 255);
    }
    icon.w = UINT(width);
    icon.h = UINT(height);
    icon.pixels = std::move(pixels);
    return &icon;
}

bool Glass() { return g_borderless == 2 && g_gfx.blur; }

// As duas linhas ao lado da porcentagem.
void JobLines(const BarJob& j, std::wstring& line1, std::wstring& line2) {
    switch (j.status) {
        case 1: line1 = L"Começando…"; line2 = j.title; return;
        case 2: line1 = L"Pausado"; line2 = j.title; return;
        case 3: line1 = L"Falhou"; line2 = j.title; return;
        case 4: line1 = L"Pronto"; line2 = j.title; return;
    }
    line1 = !j.speed.empty() ? j.speed : j.title;
    line2 = !j.left.empty() ? j.left : !j.speed.empty() ? j.title : j.human;
}

void DrawTextIn(ID2D1DeviceContext* dc, const std::wstring& text, IDWriteTextFormat* format, D2D1_RECT_F r,
                ID2D1Brush* brush, bool tabular) {
    ComPtr<IDWriteTextLayout> layout;
    if (text.empty() ||
        FAILED(g_gfx.dwrite->CreateTextLayout(text.c_str(), UINT32(text.size()), format, r.right - r.left,
                                              r.bottom - r.top, &layout)))
        return;
    if (tabular) {
        ComPtr<IDWriteTypography> typography;
        if (SUCCEEDED(g_gfx.dwrite->CreateTypography(&typography))) {
            typography->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1});
            layout->SetTypography(typography.Get(), {0, UINT32(text.size())});
        }
    }
    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    ComPtr<IDWriteInlineObject> ellipsis;
    g_gfx.dwrite->CreateEllipsisTrimmingSign(format, &ellipsis);
    layout->SetTrimming(&trim, ellipsis.Get());
    dc->DrawTextLayout({r.left, r.top}, layout.Get(), brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

void RenderChrome() {
    auto& dc = g_gfx.res;
    const float s = g_bar.s, radius = (g_bar.card.bottom - g_bar.card.top) / 2;
    D2D1_ROUNDED_RECT shape = {g_bar.card, radius, radius};
    auto shapeBmp = TargetBitmap(g_bar.w, g_bar.h), chrome = TargetBitmap(g_bar.w, g_bar.h);
    if (!shapeBmp || !chrome) return;
    ComPtr<ID2D1SolidColorBrush> brush;
    dc->SetTarget(shapeBmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0), &brush);
    dc->FillRoundedRectangle(shape, brush.Get());
    dc->EndDraw();

    ComPtr<ID2D1RectangleGeometry> whole;
    ComPtr<ID2D1RoundedRectangleGeometry> inner;
    ComPtr<ID2D1PathGeometry> outside;
    ComPtr<ID2D1GeometrySink> sink;
    g_gfx.d2dFactory->CreateRectangleGeometry({0, 0, float(g_bar.w), float(g_bar.h)}, &whole);
    g_gfx.d2dFactory->CreateRoundedRectangleGeometry(shape, &inner);
    g_gfx.d2dFactory->CreatePathGeometry(&outside);
    if (whole && inner && outside && SUCCEEDED(outside->Open(&sink))) {
        whole->CombineWithGeometry(inner.Get(), D2D1_COMBINE_MODE_EXCLUDE, nullptr, sink.Get());
        sink->Close();
    }

    dc->SetTarget(chrome.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    if (outside && g_gfx.shadowWide && g_gfx.shadowNear) {
        dc->PushLayer(D2D1::LayerParameters1(D2D1::InfiniteRect(), outside.Get()), nullptr);
        g_gfx.shadowWide->SetInput(0, shapeBmp.Get());
        g_gfx.shadowWide->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 9.0f * s);
        g_gfx.shadowWide->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.46f));
        dc->DrawImage(g_gfx.shadowWide.Get(), D2D1::Point2F(0, 6 * s));
        g_gfx.shadowNear->SetInput(0, shapeBmp.Get());
        g_gfx.shadowNear->SetValue(D2D1_SHADOW_PROP_BLUR_STANDARD_DEVIATION, 1.5f * s);
        g_gfx.shadowNear->SetValue(D2D1_SHADOW_PROP_COLOR, D2D1::Vector4F(0, 0, 0, 0.30f));
        dc->DrawImage(g_gfx.shadowNear.Get(), D2D1::Point2F(0, 1 * s));
        dc->PopLayer();
        g_gfx.shadowWide->SetInput(0, nullptr);
        g_gfx.shadowNear->SetInput(0, nullptr);
    }
    brush->SetColor(Glass() ? Rgba(g_glass.tint, g_glass.veil) : Rgba(0x1C1C1C, 0.97f));
    dc->FillRoundedRectangle(shape, brush.Get());
    const auto& c = g_bar.card;
    brush->SetColor(Rgba(0, 0.55f));
    dc->DrawRoundedRectangle({{c.left + 0.5f, c.top + 0.5f, c.right - 0.5f, c.bottom - 0.5f}, radius, radius},
                             brush.Get(), 1.0f);
    D2D1_GRADIENT_STOP stops[] = {{0.0f, Rgba(0xFFFFFF, 0.15f)}, {0.35f, Rgba(0xFFFFFF, 0.07f)},
                                  {1.0f, Rgba(0xFFFFFF, 0.045f)}};
    ComPtr<ID2D1GradientStopCollection> collection;
    ComPtr<ID2D1LinearGradientBrush> edge;
    dc->CreateGradientStopCollection(stops, 3, &collection);
    if (collection) dc->CreateLinearGradientBrush({{0, c.top}, {0, c.bottom}}, collection.Get(), &edge);
    if (edge)
        dc->DrawRoundedRectangle(
            {{c.left + 1.5f, c.top + 1.5f, c.right - 1.5f, c.bottom - 1.5f}, radius - 1, radius - 1}, edge.Get(),
            1.0f);

    // [ícone] 55% | linha 1 / linha 2.
    const BarJob& j = g_bar.job;
    const float cy = (c.top + c.bottom) / 2, x0 = c.left + 12 * s, icon = std::round(20 * s);
    if (const IconPixels* px = JobIcon(j.pid)) {
        ComPtr<ID2D1Bitmap1> bmp;
        D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
            D2D1_BITMAP_OPTIONS_NONE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (SUCCEEDED(dc->CreateBitmap({px->w, px->h}, px->pixels.data(), px->w * 4, props, &bmp))) {
            const float top = std::round(cy - icon / 2);
            dc->DrawBitmap(bmp.Get(), {x0, top, x0 + icon, top + icon}, 1.0f,
                           D2D1_INTERPOLATION_MODE_HIGH_QUALITY_CUBIC);
        }
    }
    const float px0 = c.left + 42 * s, divX = c.left + 94 * s, lx = c.left + 104 * s, rx = c.right - 16 * s;
    if (j.status == 3 || j.status == 4) {
        brush->SetColor(j.status == 4 ? Rgba(g_glass.accent) : Rgba(0xFF8A8A));
        const wchar_t* glyph = j.status == 4 ? L"\xE73E" : L"\xE783";  // CheckMark / Error
        dc->DrawText(glyph, 1, g_bar.glyph.Get(), {px0, cy - 12 * s, px0 + 24 * s, cy + 12 * s}, brush.Get());
    } else {
        brush->SetColor(Rgba(0xFFFFFF, 0.95f));
        const int pct = int(std::floor(j.progress * 100 + 1e-6));
        DrawTextIn(dc.Get(), j.status == 1 ? std::wstring(L"…") : std::to_wstring(pct) + L"%", g_bar.percent.Get(),
                   {px0, cy - 12 * s, divX - 6 * s, cy + 12 * s}, brush.Get(), true);
    }
    brush->SetColor(Rgba(0xFFFFFF, 0.18f));
    dc->FillRectangle({std::round(divX), cy - 9 * s, std::round(divX) + std::max(1.0f, std::round(s)), cy + 9 * s},
                      brush.Get());
    std::wstring line1, line2;
    JobLines(j, line1, line2);
    float right1 = rx;
    if (j.others > 0) {
        brush->SetColor(Rgba(0xFFFFFF, 0.55f));
        DrawTextIn(dc.Get(), L"+" + std::to_wstring(j.others), g_bar.more.Get(), {rx - 28 * s, cy - 16 * s, rx, cy},
                   brush.Get(), true);
        right1 = rx - 30 * s;
    }
    brush->SetColor(Rgba(0xFFFFFF, 0.72f));
    DrawTextIn(dc.Get(), line1, g_bar.line.Get(), {lx, cy - 16 * s, right1, cy}, brush.Get(), true);
    DrawTextIn(dc.Get(), line2, g_bar.line.Get(), {lx, cy, rx, cy + 16 * s}, brush.Get(), true);
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_bar.chromeSurface.Get(), chrome.Get());
}

// O destaque do ponteiro: a forma da pílula num branco bem fraco (aparece e some no mesmo quadro).
void RenderHover() {
    auto bmp = TargetBitmap(g_bar.w, g_bar.h);
    if (!bmp) return;
    auto& dc = g_gfx.res;
    ComPtr<ID2D1SolidColorBrush> brush;
    const float radius = (g_bar.card.bottom - g_bar.card.top) / 2;
    dc->SetTarget(bmp.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0, 0, 0, 0));
    dc->CreateSolidColorBrush(Rgba(0xFFFFFF, 0.06f), &brush);
    dc->FillRoundedRectangle({g_bar.card, radius, radius}, brush.Get());
    dc->EndDraw();
    dc->SetTarget(nullptr);
    Present(g_bar.hoverSurface.Get(), bmp.Get());
}

void RenderBack() {
    if (!Glass() || !g_bar.backSurface || !g_cap.valid || !g_cap.lastBitmap) return;
    const auto& c = g_bar.card;
    const int cw = static_cast<int>(c.right - c.left), ch = static_cast<int>(c.bottom - c.top);
    if (!g_bar.blurTarget) g_bar.blurTarget = TargetBitmap(cw, ch);
    if (!g_bar.blurTarget) return;
    RECT wr{};
    GetWindowRect(g_bar.hwnd, &wr);
    const RECT& mon = g_cap.monRect;
    const float sigma = g_glass.blur * g_bar.s, pad = 3 * sigma;
    float left = float(wr.left + c.left - mon.left), top = float(wr.top + c.top - mon.top);
    float monW = float(mon.right - mon.left), monH = float(mon.bottom - mon.top);
    D2D1_RECT_F crop = {std::max(0.0f, left - pad), std::max(0.0f, top - pad), std::min(monW, left + cw + pad),
                        std::min(monH, top + ch + pad)};
    auto& dc = g_gfx.res;
    g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
    g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
    LvGlassUse(g_bar.hwnd, crop);
    g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
    dc->SetTarget(g_bar.blurTarget.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0x121212));
    dc->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
    dc->EndDraw();
    dc->SetTarget(nullptr);
    g_gfx.crop->SetInput(0, nullptr);
    Present(g_bar.backSurface.Get(), g_bar.blurTarget.Get());
    if (!g_bar.backShown) {
        g_bar.backShown = true;
        if (auto a = Ease(0, 1, kGlassMs)) g_bar.backFx->SetOpacity(a.Get());
    }
}

void ReleaseVisuals() {
    Bar fresh;
    fresh.hwnd = g_bar.hwnd;
    fresh.timer = g_bar.timer;
    fresh.poll = g_bar.poll;
    fresh.dismissed = g_bar.dismissed;
    fresh.job = g_bar.job;
    g_bar = std::move(fresh);
}

bool BuildVisuals(HMONITOR monitor) {
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi = reinterpret_cast<GetDpiForMonitor_t>(
        GetProcAddress(LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32), "GetDpiForMonitor"));
    if (getDpi) getDpi(monitor, 0, &dpiX, &dpiY);
    const float s = dpiX / 96.0f;
    if (g_bar.root && g_bar.monitor == monitor && std::abs(g_bar.s - s) < 0.001f) return true;
    ReleaseVisuals();
    g_bar.s = s;
    g_bar.monitor = monitor;
    const float m = kMargin * s, cw = std::round(kCardW * s), ch = std::round(kCardH * s);
    g_bar.w = static_cast<int>(cw + 2 * m);
    g_bar.h = static_cast<int>(ch + 2 * m);
    g_bar.card = {m, m, m + cw, m + ch};
    auto& dcomp = g_gfx.dcomp;
    if (FAILED(dcomp->CreateTargetForHwnd(g_bar.hwnd, TRUE, &g_bar.target)) ||
        FAILED(dcomp->CreateVisual(&g_bar.root)) || FAILED(dcomp->CreateVisual(&g_bar.back)) ||
        FAILED(dcomp->CreateVisual(&g_bar.chrome)) || FAILED(dcomp->CreateVisual(&g_bar.hoverVisual)) ||
        FAILED(dcomp->CreateEffectGroup(&g_bar.rootFx)) || FAILED(dcomp->CreateEffectGroup(&g_bar.backFx)) ||
        FAILED(dcomp->CreateEffectGroup(&g_bar.hoverFx)) || FAILED(dcomp->CreateTranslateTransform(&g_bar.slide)) ||
        FAILED(dcomp->CreateRectangleClip(&g_bar.backClip)) ||
        FAILED(dcomp->CreateSurface(g_bar.w, g_bar.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                    &g_bar.chromeSurface)) ||
        FAILED(dcomp->CreateSurface(g_bar.w, g_bar.h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                    &g_bar.hoverSurface)) ||
        FAILED(dcomp->CreateSurface(UINT(cw), UINT(ch), DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED,
                                    &g_bar.backSurface))) {
        ReleaseVisuals();
        return false;
    }
    auto make = [&](const wchar_t* family, DWRITE_FONT_WEIGHT weight, float size, DWRITE_TEXT_ALIGNMENT align,
                    ComPtr<IDWriteTextFormat>& out) {
        if (FAILED(g_gfx.dwrite->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                                  DWRITE_FONT_STRETCH_NORMAL, size, L"", &out)))
            return false;
        out->SetTextAlignment(align);
        out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        out->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        return true;
    };
    if (!make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_SEMI_BOLD, 14.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_bar.percent) ||
        !make(g_gfx.iconFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 16.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_bar.glyph) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_LEADING,
              g_bar.line) ||
        !make(g_gfx.textFamily.c_str(), DWRITE_FONT_WEIGHT_NORMAL, 12.0f * s, DWRITE_TEXT_ALIGNMENT_TRAILING,
              g_bar.more)) {
        ReleaseVisuals();
        return false;
    }
    const auto& c = g_bar.card;
    const float radius = ch / 2;
    auto* clip = g_bar.backClip.Get();
    clip->SetLeft(0.0f);
    clip->SetTop(0.0f);
    clip->SetRight(cw);
    clip->SetBottom(ch);
    clip->SetTopLeftRadiusX(radius);
    clip->SetTopLeftRadiusY(radius);
    clip->SetTopRightRadiusX(radius);
    clip->SetTopRightRadiusY(radius);
    clip->SetBottomLeftRadiusX(radius);
    clip->SetBottomLeftRadiusY(radius);
    clip->SetBottomRightRadiusX(radius);
    clip->SetBottomRightRadiusY(radius);
    g_bar.back->SetOffsetX(c.left);
    g_bar.back->SetOffsetY(c.top);
    g_bar.back->SetContent(g_bar.backSurface.Get());
    g_bar.back->SetClip(clip);
    g_bar.backFx->SetOpacity(0.0f);
    g_bar.back->SetEffect(g_bar.backFx.Get());
    g_bar.chrome->SetContent(g_bar.chromeSurface.Get());
    g_bar.hoverVisual->SetContent(g_bar.hoverSurface.Get());
    g_bar.hoverFx->SetOpacity(0.0f);
    g_bar.hoverVisual->SetEffect(g_bar.hoverFx.Get());
    g_bar.rootFx->SetOpacity(0.0f);
    g_bar.root->SetEffect(g_bar.rootFx.Get());
    g_bar.root->SetTransform(g_bar.slide.Get());
    g_bar.root->AddVisual(g_bar.back.Get(), FALSE, nullptr);
    g_bar.root->AddVisual(g_bar.chrome.Get(), TRUE, g_bar.back.Get());
    g_bar.root->AddVisual(g_bar.hoverVisual.Get(), TRUE, g_bar.chrome.Get());
    g_bar.target->SetRoot(g_bar.root.Get());
    RenderHover();
    return true;
}

double CurrentOpacity() {
    if (g_bar.phase == Phase::Hidden) return 0;
    const double t = SinceMs(g_bar.opStart) / g_bar.opMs;
    return g_bar.opFrom + (g_bar.opTo - g_bar.opFrom) * EaseInOut(t);
}

// Opacidade e um deslize de 8 px para cima, juntos (devagar-rápido-devagar, sem passar do ponto).
void AnimateOpacity(double to, double ms) {
    const double from = CurrentOpacity();
    g_bar.opFrom = from;
    g_bar.opTo = to;
    g_bar.opMs = ms * std::max(0.25, std::abs(to - from));
    QueryPerformanceCounter(&g_bar.opStart);
    if (auto a = Ease(from, to, g_bar.opMs)) g_bar.rootFx->SetOpacity(a.Get());
    const double rise = 8.0 * g_bar.s;
    if (auto a = Ease(rise * (1 - from), rise * (1 - to), g_bar.opMs)) g_bar.slide->SetOffsetY(a.Get());
}

HMONITOR TaskbarMonitor() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    return tray ? MonitorFromWindow(tray, MONITOR_DEFAULTTOPRIMARY)
                : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

// Canto direito, logo acima da barra de tarefas (a altura dela mesmo escondida).
void PlaceWindow(HMONITOR monitor) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(monitor, &mi);
    float taskbar = 48 * g_bar.s;
    if (HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr)) {
        RECT tr{};
        if (GetWindowRect(tray, &tr) && tr.right - tr.left > tr.bottom - tr.top) taskbar = float(tr.bottom - tr.top);
    }
    const int x = static_cast<int>(mi.rcMonitor.right - kGap * g_bar.s - g_bar.card.right);
    int y = static_cast<int>(mi.rcMonitor.bottom - taskbar - kGap * g_bar.s - g_bar.card.bottom);
    int cardTop = 0;
    CopyCard(cardTop);
    if (cardTop) y = std::min(y, static_cast<int>(cardTop - kGap * g_bar.s - g_bar.card.bottom));
    g_bar.above = cardTop;
    SetWindowPos(g_bar.hwnd, HWND_TOPMOST, x, y, g_bar.w, g_bar.h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_NOOWNERZORDER);
}

std::wstring JobKey(const BarJob& j) {
    std::wstring l1, l2;
    JobLines(j, l1, l2);
    return std::to_wstring(j.pid) + L"|" + std::to_wstring(j.status) + L"|" +
           std::to_wstring(int(std::floor(j.progress * 100 + 1e-6))) + L"|" + l1 + L"|" + l2 + L"|" +
           std::to_wstring(j.others);
}

void Show() {
    if (!EnsureGfx()) return;
    if (LvGfxNew()) ReleaseVisuals();  // Driver trocado ou reiniciado: o que era do dispositivo antigo morreu.
    RequestBorderless();
    const HMONITOR monitor = TaskbarMonitor();
    if (g_bar.phase == Phase::Hidden || g_bar.monitor != monitor || !g_bar.root) {
        RefreshTheme();
        if (!BuildVisuals(monitor)) return;
        g_bar.backShown = false;
        g_bar.backFx->SetOpacity(0.0f);
        g_bar.blurTarget.Reset();
        g_bar.phase = Phase::Hidden;
        g_bar.opFrom = g_bar.opTo = 0;
        g_bar.opMs = 1;
        RenderChrome();
        g_bar.drawnKey = JobKey(g_bar.job);
        PlaceWindow(monitor);
        StartCapture(monitor);
        RenderBack();
    } else if (const std::wstring key = JobKey(g_bar.job); key != g_bar.drawnKey) {
        g_bar.drawnKey = key;
        RenderChrome();
    }
    g_bar.phase = Phase::Shown;
    g_bar.timerStage = 0;
    AnimateOpacity(1.0, kInMs);
    g_gfx.dcomp->Commit();
}

void Close() {
    if (g_bar.phase != Phase::Shown) return;
    g_bar.phase = Phase::Closing;
    if (g_bar.hover && g_bar.hoverFx) {
        g_bar.hover = false;
        g_bar.hoverFx->SetOpacity(0.0f);
    }
    AnimateOpacity(0.0, kOutMs);
    g_gfx.dcomp->Commit();
    SetBarStage(2, g_bar.opMs + 20);
}

void Poll() {
    BarJob job = ReadBarJob();
    g_barActive = g_barRows > 0;
    SetBarPoll(g_barActive ? kPollMs : kIdleMs);
    if (!job.any) {
        g_bar.dismissed = false;
        Close();
        return;
    }
    g_bar.job = std::move(job);
    if (g_bar.dismissed || LvFullScreen()) {
        Close();
        return;
    }
    // O cartão de cópia apareceu, saiu ou mudou de altura: a pílula some e volta no lugar novo.
    int cardTop = 0;
    CopyCard(cardTop);
    if (g_bar.phase != Phase::Hidden && cardTop != g_bar.above) {
        Close();
        return;
    }
    if (g_bar.phase != Phase::Shown) {
        Show();
        return;
    }
    if (const std::wstring key = JobKey(g_bar.job); key != g_bar.drawnKey) {
        g_bar.drawnKey = key;
        RenderChrome();
        g_gfx.dcomp->Commit();
    }
}

void OnBarTimer() {
    switch (g_bar.timerStage) {
        case 2:  // A saída acabou: esconder; a captura fica uns segundos para a próxima tarefa.
            if (g_bar.phase != Phase::Closing) break;
            ShowWindow(g_bar.hwnd, SW_HIDE);
            g_bar.phase = Phase::Hidden;
            SetBarStage(3, 5000);
            break;
        case 3:
            if (g_bar.phase == Phase::Hidden) StopCapture();
            g_bar.timerStage = 0;
            break;
    }
}

// Clique esquerdo: o download na pasta Downloads (o arquivo, quando pronto; senão a pasta com ele selecionado).
void OpenJob(const BarJob& j) {
    if (!j.fields || j.app.empty() || j.app == L"Explorer" || j.title.empty() ||
        j.title.rfind(L"Baixando · ", 0) == 0)
        return;
    const std::wstring name = j.title;
    const bool done = j.status == 4;
    HANDLE t = LvThread(L"Barra de downloads: abrir", [name, done] {
        const HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
        PWSTR folder = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &folder)) && folder) {
            const std::wstring dir = folder, file = dir + L"\\" + name;
            if (done && GetFileAttributesW(file.c_str()) != INVALID_FILE_ATTRIBUTES) {
                ShellExecuteW(nullptr, nullptr, file.c_str(), nullptr, dir.c_str(), SW_SHOWNORMAL);
            } else {
                std::wstring select;
                for (const wchar_t* ext : {L"", L".crdownload", L".opdownload", L".part", L".partial"}) {
                    if (GetFileAttributesW((file + ext).c_str()) != INVALID_FILE_ATTRIBUTES) {
                        select = file + ext;
                        break;
                    }
                }
                if (PIDLIST_ABSOLUTE pidl = select.empty() ? nullptr : ILCreateFromPathW(select.c_str())) {
                    SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
                    ILFree(pidl);
                } else {
                    ShellExecuteW(nullptr, nullptr, dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                }
            }
        }
        CoTaskMemFree(folder);
        if (SUCCEEDED(co)) CoUninitialize();
    });
    if (t) CloseHandle(t);
}

bool InCard(LPARAM lParam, bool screen) {
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    if (screen) ScreenToClient(g_bar.hwnd, &pt);
    const auto& c = g_bar.card;
    return pt.x >= c.left && pt.x < c.right && pt.y >= c.top && pt.y < c.bottom;
}

LRESULT CALLBACK BarWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    try {
        switch (msg) {
            case WM_LV_FRAME:
                if (!LvGlassFrame(wParam, g_bar.phase != Phase::Hidden)) return 0;
                RenderBack();
                g_gfx.dcomp->Commit();
                return 0;
            case WM_NCHITTEST:
                return g_bar.phase == Phase::Shown && InCard(lParam, true) ? HTCLIENT : HTTRANSPARENT;
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_MOUSEMOVE:
                if (!g_bar.hover && g_bar.phase == Phase::Shown && g_bar.hoverFx) {
                    g_bar.hover = true;
                    g_bar.hoverFx->SetOpacity(1.0f);  // Instantâneo: nada de fade no ponteiro.
                    g_gfx.dcomp->Commit();
                    TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                    TrackMouseEvent(&tme);
                }
                return 0;
            case WM_MOUSELEAVE:
                if (g_bar.hover && g_bar.hoverFx) {
                    g_bar.hover = false;
                    g_bar.hoverFx->SetOpacity(0.0f);
                    g_gfx.dcomp->Commit();
                }
                return 0;
            case WM_LBUTTONUP:
                if (g_bar.phase == Phase::Shown && InCard(lParam, false)) OpenJob(g_bar.job);
                return 0;
            case WM_MBUTTONUP:
                if (g_bar.phase == Phase::Shown && InCard(lParam, false)) {
                    g_bar.dismissed = true;  // Até a tabela ficar vazia: a próxima tarefa aparece.
                    Close();
                }
                return 0;
            case WM_DISPLAYCHANGE:
            case WM_DPICHANGED:
                // Monitor ligado, desligado ou trocado: tudo é refeito na próxima leitura.
                StopCapture();
                ShowWindow(hwnd, SW_HIDE);
                ReleaseVisuals();
                return 0;
        }
    } catch (...) {
        LvHandlerFailed(L"Barra de downloads: janela", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void BarThread() {
    LvOnlyOne one;
    if (!one.Wait(L"Local\\lv-taskbar-progress-bar", g_barQuit)) return;
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = BarWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kBarClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_LAYERED |
                                    WS_EX_NOREDIRECTIONBITMAP,
                                kBarClass, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
        winrt::uninit_apartment();
        return;
    }
    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    SetPropW(hwnd, L"LvOwnGlass", reinterpret_cast<HANDLE>(1));
    SetPropW(hwnd, L"LvMotionSkip", reinterpret_cast<HANDLE>(1));
    BOOL noTransitions = TRUE;
    DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &noTransitions, sizeof(noTransitions));
    g_bar.hwnd = hwnd;
    g_bar.timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    g_bar.poll = CreateWaitableTimerW(nullptr, FALSE, nullptr);
    SetBarPoll(kPollMs);
    g_osdWnd = hwnd;
    HANDLE waits[4] = {g_barQuit, g_bar.timer, g_bar.poll, g_changed};
    for (;;) {
        // Com uma tarefa quem manda é o relógio; o aviso (até 20 por segundo) só conta com a barra parada.
        const DWORD n = g_changed && !g_barActive ? 4 : 3;
        const DWORD r = MsgWaitForMultipleObjectsEx(n, waits, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (r == WAIT_OBJECT_0) break;
        try {
            if (r == WAIT_OBJECT_0 + 1) OnBarTimer();
            else if (r == WAIT_OBJECT_0 + 2 || (n == 4 && r == WAIT_OBJECT_0 + 3)) Poll();
        } catch (...) {
            LvHandlerFailed(L"Barra de downloads: tempo", __LINE__, static_cast<unsigned>(winrt::to_hresult().value));
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    g_osdWnd = nullptr;
    StopCapture();
    ReleaseVisuals();
    // Without the Commit the removals wait in the compositor, and the whole graphics device stays alive (P-047). If something
    // still holds the device it stays, on purpose: dying inside FreeLibrary would hang Explorer (P-048).
    if (g_gfx.dcomp) g_gfx.dcomp->Commit();
    ID3D11Device* gpu = g_gfx.d3d.Get();
    if (gpu) gpu->AddRef();
    g_gfx = Gfx{};
    if (gpu && (gpu->AddRef(), gpu->Release()) == 1) gpu->Release();
    DestroyWindow(hwnd);
    CloseHandle(g_bar.timer);
    CloseHandle(g_bar.poll);
    g_bar.timer = g_bar.poll = nullptr;
    UnregisterClassW(kBarClass, wc.hInstance);
    if (g_barTable) UnmapViewOfFile(g_barTable);
    if (g_barMap) CloseHandle(g_barMap);
    g_barTable = nullptr;
    g_barMap = nullptr;
    winrt::uninit_apartment();
}

BOOL Wh_ModInit() {
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring name = exe;
    name = name.substr(name.find_last_of(L'\\') + 1);
    for (auto& c : name) c = wchar_t(towlower(c));
    g_explorer = name == L"explorer.exe";
    // Só a janela principal do navegador mostra progresso: os processos filhos ficam de fora.
    const std::wstring cmd = GetCommandLineW();
    if (!g_explorer && (cmd.find(L" --type=") != std::wstring::npos || cmd.find(L"-contentproc") != std::wstring::npos))
        return FALSE;
    g_app = name == L"chrome.exe"    ? L"Chrome"
            : name == L"msedge.exe"  ? L"Edge"
            : name == L"firefox.exe" ? L"Firefox"
            : name == L"brave.exe"   ? L"Brave"
            : name == L"opera.exe"   ? L"Opera"
            : name == L"vivaldi.exe" ? L"Vivaldi"
                                     : L"navegador";
    LoadSettings();
    void *value = nullptr, *state = nullptr;
    if (!FindMethods(value, state)) {
        Wh_Log(L"progresso: não achei o TaskbarList");
        return FALSE;
    }
    if (!Wh_SetFunctionHook(value, reinterpret_cast<void*>(SetProgressValue_Hook),
                            reinterpret_cast<void**>(&SetProgressValue_Original)) ||
        !Wh_SetFunctionHook(state, reinterpret_cast<void*>(SetProgressState_Hook),
                            reinterpret_cast<void**>(&SetProgressState_Original))) {
        Wh_Log(L"progresso: gancho falhou");
        return FALSE;
    }
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_changed = CreateEventW(nullptr, FALSE, FALSE, L"Local\\lv-convert-progress-changed");
    g_watch = CreateThread(nullptr, 0, WatchThread, nullptr, 0, nullptr);
    if (g_explorer) {
        g_barQuit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_barThread = LvThread(L"Barra de downloads", [] { BarThread(); });
    }
    return TRUE;
}

void Wh_ModUninit() {
    if (g_barQuit) SetEvent(g_barQuit);
    if (g_barThread) {
        WaitForSingleObject(g_barThread, 5000);
        CloseHandle(g_barThread);
        g_barThread = nullptr;
    }
    LvGlassJoinAccess();  // The shared glass's access request may still be waiting (shared/lv-vidro.h).
    if (g_barQuit) CloseHandle(g_barQuit);
    g_barQuit = nullptr;
    if (g_stop) SetEvent(g_stop);
    if (g_watch) {
        WaitForSingleObject(g_watch, INFINITE);
        CloseHandle(g_watch);
    }
    std::lock_guard l(g_m);
    if (g_stop) CloseHandle(g_stop);
    if (g_wake) CloseHandle(g_wake);
    if (g_changed) CloseHandle(g_changed);
    g_stop = g_wake = g_changed = nullptr;
    g_jobs.clear();
    ReleaseSlot();
    if (g_table) UnmapViewOfFile(g_table);
    if (g_map) CloseHandle(g_map);
    g_table = nullptr;
    g_map = nullptr;
    if (g_frame) FreeLibrary(g_frame);
}

void Wh_ModSettingsChanged() {
    std::lock_guard l(g_m);
    LoadSettings();
    Publish();
}
