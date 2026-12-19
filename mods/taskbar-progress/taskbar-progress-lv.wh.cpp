// ==WindhawkMod==
// @id              taskbar-progress-lv
// @name            Progresso na ilha (lv)
// @description     Cópias do Explorer e downloads do navegador aparecem na Media Island, com a barra e o tempo que falta
// @version         1.1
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
// @compilerOptions -lole32 -luuid -luser32 -lshell32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Progresso na ilha (lv)

O progresso verde que aparece no botão da barra de tarefas (copiando
arquivos, baixando um arquivo) também vai para a **Media Island (lv)**:
quando nada está tocando, a ilha mostra a tarefa como uma faixa, com a barra
de progresso, a porcentagem e quanto tempo falta.

- **Explorer**: cópias, movimentações e exclusões grandes ("Copiando
  arquivos").
- **Navegadores** (Chrome, Edge, Firefox, Brave, Opera, Vivaldi): downloads
  ("Baixando · Chrome").

A ilha mostra a porcentagem grande e, ao lado, a velocidade e o tempo que
falta. O nome do arquivo e a velocidade vêm do arquivo parcial que cresce na
pasta Downloads (`.crdownload`, `.opdownload`, `.part`). Pausado aparece no
texto; um erro mostra "Falhou" por 6 s e some; ao terminar, "Pronto" por 4 s.

Precisa da Media Island (lv) (`island-media-controls-lv`): é ela que mostra.
Usa a mesma tabela do Conversor (lv-convert), `Local\lv-convert-progress`.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- copies: true
  $name: Cópias do Explorer
  $description: Copiar, mover ou excluir arquivos aparece na ilha
- downloads: true
  $name: Downloads do navegador
  $description: Downloads do Chrome, Edge, Firefox, Brave, Opera e Vivaldi aparecem na ilha
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <knownfolders.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <mutex>
#include <string>
#include <vector>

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
}

Job& JobFor(HWND hwnd) {
    for (auto& j : g_jobs)
        if (j.hwnd == hwnd) return j;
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
    j.done = false;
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
    while (WaitForSingleObject(g_stop, 1000) == WAIT_TIMEOUT) {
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
    g_watch = CreateThread(nullptr, 0, WatchThread, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModUninit() {
    if (g_stop) SetEvent(g_stop);
    if (g_watch) {
        WaitForSingleObject(g_watch, INFINITE);
        CloseHandle(g_watch);
    }
    if (g_stop) CloseHandle(g_stop);
    std::lock_guard l(g_m);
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
