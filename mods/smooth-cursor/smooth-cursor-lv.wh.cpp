// ==WindhawkMod==
// @id              smooth-cursor-lv
// @name            Bolinha suave (lv)
// @description     A bolinha de carregar dos seus ponteiros gira no ritmo do monitor (180 Hz) em vez de 10 quadros por segundo, com o mesmo desenho
// @version         1.2.1
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -ldwmapi -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Bolinha suave (lv)

Os ponteiros animados de "ocupado" e "trabalhando em segundo plano" (a
bolinha que gira) são arquivos `.ani`, e o Windows os toca a no máximo 60
quadros por segundo; os seus têm 21–22 quadros a 10 por segundo.

Este mod lê os **seus** `.ani` (os do esquema de ponteiros instalado), mede em
cada quadro onde começa e onde termina o arco colorido, e enquanto a bolinha
está na tela redesenha o anel a cada quadro do monitor, com o arco andando
entre um quadro e o outro (sem passar do ponto). As cores, o contorno, a
seta e o tamanho vêm do próprio arquivo: o desenho fica igual, só mais suave.

- Nada é gravado: os arquivos e o registro ficam como estão. Desligar o mod
  devolve os ponteiros originais na hora.
- Parado, o mod não gasta nada: acorda quando o ponteiro muda.
- Um `.ani` que não for uma bolinha (arco colorido num anel) fica como está.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- wait: true
  $name: Ocupado
  $description: O ponteiro de "ocupado" (só a bolinha)
- appStarting: true
  $name: Trabalhando em segundo plano
  $description: O ponteiro de "trabalhando em segundo plano" (a seta com a bolinha)
*/
// ==/WindhawkModSettings==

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
// ==lv-shared lv-relogio== (tools/shared.py copia shared/lv-relogio.h; editar lá, não aqui)
// lv: the 180 Hz clock. Wait() returns once per compositor frame (the monitor's
// rate, vsync), for animation loops that run on a thread of their own.
// DCompositionWaitForCompositorClock can return at once (seen in windhawk.exe and
// in Smooth Cursor: 1939 "fps"): a frame that comes back under 3 ms after the
// previous one waits for the composition with DwmFlush instead. The 3 ms are
// counted from the previous frame, not from the start of the wait, so a frame
// with long work and a legitimately short wait is not held back.
// Never call Wait() on a thread that owns windows or hooks that must stay
// responsive (Explorer's STA, a low-level mouse hook): it blocks.
#include <dwmapi.h>

struct LvFrameClock {
    LARGE_INTEGER last{};

    // Waits for the next frame. false: stop was signalled (stop may be null).
    bool Wait(HANDLE stop = nullptr, DWORD timeoutMs = 100) {
        using WaitClock = DWORD(WINAPI*)(UINT, const HANDLE*, DWORD);
        static const WaitClock waitClock = [] {
            HMODULE dcomp = GetModuleHandleW(L"dcomp.dll");
            if (!dcomp) dcomp = LoadLibraryExW(L"dcomp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
            return dcomp ? reinterpret_cast<WaitClock>(GetProcAddress(dcomp, "DCompositionWaitForCompositorClock"))
                         : nullptr;
        }();
        static const LONGLONG freq = [] {
            LARGE_INTEGER f;
            QueryPerformanceFrequency(&f);
            return f.QuadPart;
        }();
        bool flush = !waitClock;
        if (waitClock) {
            const DWORD r = stop ? waitClock(1, &stop, timeoutMs) : waitClock(0, nullptr, timeoutMs);
            if (stop && r == WAIT_OBJECT_0) return false;
            LARGE_INTEGER now;
            QueryPerformanceCounter(&now);
            flush = last.QuadPart && (now.QuadPart - last.QuadPart) * 1000 < 3 * freq;
        }
        if (flush) {
            DwmFlush();
            if (stop && WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) return false;
        }
        QueryPerformanceCounter(&last);
        return true;
    }
    // After an idle stretch (optional: a frame long after the last one never flushes).
    void Reset() { last.QuadPart = 0; }
};
// ==/lv-shared lv-relogio==
#include <dwmapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace {

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;
HANDLE g_stop = nullptr, g_change = nullptr, g_worker = nullptr;

}  // namespace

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

// ==lv-shared lv-quadros== (tools/shared.py copia shared/lv-quadros.h; editar lá, não aqui)
// lv: frame meter. Begin() when a frame's work starts, End() after its
// Commit/Present, Report() when the animation or the card ends. Report writes
// one line to %LOCALAPPDATA%\lv-quadros.log (tools/verify.sh and saude.py show it):
//   <date> <time> <mod> <what>: N quadros, ritmo X ms (Y fps), pior Z ms, K acima de 1,5 quadro;
//   trabalho X ms, pior Z ms
// The pace counts only frames that follow one another (a gap under 100 ms): a
// glass card redraws when the screen behind it changes, not on a fixed clock
// (a live wallpaper at 50 fps gives 50 fps), so for glass the number that says
// "180 Hz safe" is the work: under one frame (5.6 ms).
// "acima de 1,5 quadro" are the drops; "trabalho" is what the frame cost the
// thread (a slow Commit shows here: the DWM takes 30 frames/s from a process
// without the foreground window).
struct LvFrameMeter {
    LARGE_INTEGER freq{}, last{}, begin{};
    int frames = 0, paced = 0, slow = 0;
    double sumGap = 0, worstGap = 0, sumWork = 0, worstWork = 0;

    static double Now(LARGE_INTEGER f) {
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t);
        return t.QuadPart * 1000.0 / f.QuadPart;
    }
    void Begin() {
        if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&begin);
    }
    void End() {
        if (!begin.QuadPart) return;
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        const double work = (now.QuadPart - begin.QuadPart) * 1000.0 / freq.QuadPart;
        sumWork += work;
        if (work > worstWork) worstWork = work;
        if (last.QuadPart) {
            const double gap = (begin.QuadPart - last.QuadPart) * 1000.0 / freq.QuadPart;
            if (gap < 100.0) {
                paced++;
                sumGap += gap;
                if (gap > worstGap) worstGap = gap;
                if (gap > 1.5 * Period()) slow++;
            }
        }
        last = begin;
        begin.QuadPart = 0;
        frames++;
    }
    static double Period() {
        static double period = [] {
            DWM_TIMING_INFO info{sizeof(info)};
            LARGE_INTEGER f;
            QueryPerformanceFrequency(&f);
            if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &info)) && info.qpcRefreshPeriod)
                return info.qpcRefreshPeriod * 1000.0 / f.QuadPart;
            return 1000.0 / 180.0;
        }();
        return period;
    }
    void Report(const wchar_t* what) {
        if (frames >= 10) {
            wchar_t path[MAX_PATH];
            if (ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\lv-quadros.log", path, MAX_PATH)) {
                HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                          OPEN_ALWAYS, 0, nullptr);
                if (file != INVALID_HANDLE_VALUE) {
                    SYSTEMTIME t;
                    GetLocalTime(&t);
                    const double gap = paced ? sumGap / paced : 0, work = sumWork / frames;
                    wchar_t text[400];
                    int n = swprintf(text, 400,
                                     L"%04u-%02u-%02u %02u:%02u:%02u %s %s: %d quadros, ritmo %.2f ms (%.0f fps), "
                                     L"pior %.2f ms, %d acima de 1,5 quadro; trabalho %.2f ms, pior %.2f ms\r\n",
                                     t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, WH_MOD_ID, what,
                                     frames, gap, gap > 0 ? 1000.0 / gap : 0.0, worstGap, slow, work, worstWork);
                    char utf8[1200];
                    int bytes = n > 0 ? WideCharToMultiByte(CP_UTF8, 0, text, n, utf8, sizeof(utf8), nullptr, nullptr)
                                      : 0;
                    DWORD written;
                    if (bytes > 0) WriteFile(file, utf8, bytes, &written, nullptr);
                    CloseHandle(file);
                }
            }
            Wh_Log(L"%s: %d quadros, pior ritmo %.2f ms, %d acima de 1,5 quadro, pior trabalho %.2f ms", what, frames,
                   worstGap, slow, worstWork);
        }
        *this = LvFrameMeter{};
    }
};
// ==/lv-shared lv-quadros==

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kJiffyMs = 50.0 / 3.0;  // The .ani time unit (a sixtieth of a second).

// One animated cursor, measured: the ring's pixels, the colors each takes with
// the arc on it and off it, and the arc (start, end, in degrees) per frame.
struct Spinner {
    std::wstring file;
    FILETIME written{};
    bool ok = false;
    int w = 0, h = 0, hotX = 0, hotY = 0;
    std::vector<uint32_t> base;              // Frame 0 (BGRA, straight alpha, top-down).
    std::vector<int> ring;                   // Pixels the arc passes over.
    std::vector<uint32_t> off, on;           // Their color without and with the arc.
    double cx = 0, cy = 0, rm = 0, hw = 0;   // Ring center, middle radius, half width.
    std::vector<double> start, end;          // Unwrapped, n + 1 values (the last closes the loop).
    std::vector<double> slopeS, slopeE;      // Monotone cubic tangents (no overshoot).
    std::vector<double> at;                  // Frame start times (ms), n + 1 values.
    // Sixteen samples per ring pixel: angle (degrees) and radius.
    std::vector<float> sampleA, sampleR, sampleX, sampleY;
    HBITMAP color = nullptr, mask = nullptr;
    uint32_t* bits = nullptr;
};

Spinner g_spin[2];  // 0: OCR_WAIT, 1: OCR_APPSTARTING.
constexpr UINT kOcr[2] = {32514 /*OCR_WAIT*/, 32650 /*OCR_APPSTARTING*/};
constexpr const wchar_t* kValue[2] = {L"Wait", L"AppStarting"};
std::atomic<bool> g_enabled[2] = {true, true};

int Saturation(uint32_t c) {
    if ((c >> 24) < 128) return 0;
    int b = c & 0xFF, g = (c >> 8) & 0xFF, r = (c >> 16) & 0xFF;
    return std::max({r, g, b}) - std::min({r, g, b});
}

std::wstring CursorFile(int which) {
    wchar_t value[MAX_PATH] = {}, path[MAX_PATH] = {};
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Cursors", kValue[which], RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ,
                     nullptr, value, &size) != ERROR_SUCCESS)
        return {};
    if (!ExpandEnvironmentStringsW(value, path, MAX_PATH)) return {};
    return path;
}

bool ReadFileBytes(const std::wstring& path, std::vector<uint8_t>& out, FILETIME& written) {
    HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(f, &size) && size.QuadPart > 12 && size.QuadPart < (16 << 20) &&
              GetFileTime(f, nullptr, nullptr, &written);
    if (ok) {
        out.resize(static_cast<size_t>(size.QuadPart));
        DWORD got = 0;
        ok = ReadFile(f, out.data(), static_cast<DWORD>(out.size()), &got, nullptr) && got == out.size();
    }
    CloseHandle(f);
    return ok;
}

uint32_t U32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (uint32_t(p[3]) << 24); }
uint16_t U16(const uint8_t* p) { return static_cast<uint16_t>(p[0] | (p[1] << 8)); }

struct AniFrames {
    std::vector<std::vector<uint32_t>> images;
    int w = 0, h = 0, hotX = 0, hotY = 0;
    uint32_t defaultRate = 6;
    std::vector<uint32_t> rate, seq;
};

// One .cur image with a 32-bit DIB (the usual case); anything else is refused.
bool ReadCur(const uint8_t* p, size_t size, AniFrames& ani) {
    if (size < 22 || U16(p + 4) < 1) return false;
    // The largest image of the frame.
    int best = -1, bestW = 0;
    for (int i = 0; i < U16(p + 4); i++) {
        if (6 + 16 * (i + 1) > static_cast<int>(size)) return false;
        int w = p[6 + 16 * i] ? p[6 + 16 * i] : 256;
        if (w > bestW) bestW = w, best = i;
    }
    const uint8_t* e = p + 6 + 16 * best;
    const int hotX = U16(e + 4), hotY = U16(e + 6);
    const uint32_t len = U32(e + 8), off = U32(e + 12);
    if (off + 40 > size || off + len > size) return false;
    const uint8_t* dib = p + off;
    const int w = static_cast<int>(U32(dib + 4)), h2 = static_cast<int>(U32(dib + 8));
    const int bpp = U16(dib + 14);
    if (U32(dib) < 40 || bpp != 32 || U32(dib + 16) != 0 || w <= 0 || w > 256 || h2 != 2 * w) return false;
    const int h = w;
    const size_t need = U32(dib) + size_t(w) * h * 4;
    if (need > len) return false;
    if (ani.images.empty()) {
        ani.w = w, ani.h = h, ani.hotX = hotX, ani.hotY = hotY;
    } else if (w != ani.w) {
        return false;
    }
    std::vector<uint32_t> img(size_t(w) * h);
    const uint8_t* px = dib + U32(dib);
    for (int y = 0; y < h; y++)  // Bottom-up.
        for (int x = 0; x < w; x++) img[size_t(y) * w + x] = U32(px + (size_t(h - 1 - y) * w + x) * 4);
    ani.images.push_back(std::move(img));
    return true;
}

bool WalkRiff(const uint8_t* d, size_t begin, size_t end, AniFrames& ani) {
    size_t i = begin;
    while (i + 8 <= end) {
        const uint32_t id = U32(d + i), sz = U32(d + i + 4);
        if (i + 8 + sz > end) return false;
        const uint8_t* body = d + i + 8;
        if (id == 0x5453494C /*LIST*/ && sz >= 4) {
            if (!WalkRiff(d, i + 12, i + 8 + sz, ani)) return false;
        } else if (id == 0x6E6F6369 /*icon*/) {
            if (!ReadCur(body, sz, ani)) return false;
        } else if (id == 0x68696E61 /*anih*/ && sz >= 36) {
            ani.defaultRate = U32(body + 28);
        } else if (id == 0x65746172 /*rate*/) {
            for (uint32_t k = 0; k + 4 <= sz; k += 4) ani.rate.push_back(U32(body + k));
        } else if (id == 0x20716573 /*seq */) {
            for (uint32_t k = 0; k + 4 <= sz; k += 4) ani.seq.push_back(U32(body + k));
        }
        i += 8 + sz + (sz & 1);
    }
    return true;
}

// Monotone cubic (Fritsch-Carlson) tangents for a looping sequence.
std::vector<double> Tangents(const std::vector<double>& y) {
    const size_t n = y.size() - 1;
    std::vector<double> d(n), m(n);
    for (size_t i = 0; i < n; i++) d[i] = y[i + 1] - y[i];
    for (size_t i = 0; i < n; i++) {
        double a = d[(i + n - 1) % n], b = d[i];
        m[i] = a * b <= 0 ? 0 : 2 / (1 / a + 1 / b);
    }
    return m;
}

bool Measure(Spinner& s, const std::wstring& file) {
    std::vector<uint8_t> data;
    FILETIME written{};
    s = Spinner{};
    s.file = file;
    if (file.empty() || !ReadFileBytes(file, data, written)) return false;
    s.written = written;
    AniFrames ani;
    if (U32(data.data()) != 0x46464952 /*RIFF*/ || U32(data.data() + 8) != 0x4E4F4341 /*ACON*/ ||
        !WalkRiff(data.data(), 12, std::min<size_t>(data.size(), 8 + U32(data.data() + 4)), ani) ||
        ani.images.size() < 3) {
        Wh_Log(L"%s: não é uma bolinha que eu saiba ler", file.c_str());
        return false;
    }
    // The steps, in order, with their durations.
    std::vector<int> steps;
    std::vector<double> ms;
    const size_t count = ani.seq.empty() ? ani.images.size() : ani.seq.size();
    for (size_t i = 0; i < count; i++) {
        size_t img = ani.seq.empty() ? i : ani.seq[i];
        if (img >= ani.images.size()) return false;
        steps.push_back(static_cast<int>(img));
        uint32_t jiffies = i < ani.rate.size() ? ani.rate[i] : ani.defaultRate;
        ms.push_back(std::max<uint32_t>(1, jiffies) * kJiffyMs);
    }
    const int W = ani.w, H = ani.h, n = static_cast<int>(steps.size());
    const auto& imgs = ani.images;

    // The ring: pixels that change between frames.
    double sx = 0, sy = 0;
    for (int k = 0; k < W * H; k++) {
        bool change = false;
        for (auto& im : imgs) change |= im[k] != imgs[0][k];
        if (!change) continue;
        s.ring.push_back(k);
        sx += k % W + 0.5, sy += k / W + 0.5;
    }
    if (s.ring.size() < 20) return false;
    s.cx = sx / s.ring.size(), s.cy = sy / s.ring.size();
    double rin = 1e9, rout = 0;
    for (int k : s.ring) {
        uint32_t lo = imgs[0][k], hi = imgs[0][k];
        for (auto& im : imgs) {
            if (Saturation(im[k]) < Saturation(lo)) lo = im[k];
            if (Saturation(im[k]) > Saturation(hi)) hi = im[k];
        }
        s.off.push_back(lo), s.on.push_back(hi);
        if (Saturation(hi) > 80) {
            double r = std::hypot(k % W + 0.5 - s.cx, k / W + 0.5 - s.cy);
            rin = std::min(rin, r), rout = std::max(rout, r);
        }
    }
    if (rout <= rin) return false;
    rin -= 0.25, rout += 0.25;
    s.rm = (rin + rout) / 2, s.hw = (rout - rin) / 2;
    const double cap = 0.8 * s.hw / s.rm * 180 / kPi;  // The round ends, measured from the arc.

    // The arc of each step: the colored pixels' angles, around the largest gap.
    std::vector<double> st, en;
    for (int f = 0; f < n; f++) {
        bool bins[360] = {};
        int lit = 0;
        for (int k : s.ring) {
            if (Saturation(imgs[steps[f]][k]) <= 80) continue;
            double x = k % W + 0.5 - s.cx, y = k / W + 0.5 - s.cy, r = std::hypot(x, y);
            double a = std::atan2(y, x) * 180 / kPi, half = r > 0 ? std::atan(0.5 / r) * 180 / kPi : 180;
            for (int b = static_cast<int>(std::floor(a - half)); b <= static_cast<int>(std::floor(a + half)); b++)
                lit += !bins[(b % 360 + 360) % 360], bins[(b % 360 + 360) % 360] = true;
        }
        if (lit == 0) {  // An empty step keeps the previous arc.
            if (f == 0) return false;
            st.push_back(st.back()), en.push_back(st.back());
            continue;
        }
        int gapAt = 0, gapLen = 0;
        for (int b = 0; b < 360 && lit < 360; b++) {
            if (bins[b] || !bins[(b + 359) % 360]) continue;
            int l = 0;
            while (!bins[(b + l) % 360]) l++;
            if (l > gapLen) gapLen = l, gapAt = b;
        }
        double a0 = gapAt + gapLen, len = 360 - gapLen;
        a0 += std::min(cap, len / 2), len = std::max(0.0, len - 2 * cap);
        st.push_back(a0), en.push_back(a0 + len);
    }
    auto unwrap = [](std::vector<double> v) {
        std::vector<double> out{v[0]};
        v.push_back(v[0]);
        for (size_t i = 1; i < v.size(); i++) {
            double d = std::fmod(v[i] - out.back(), 360.0);
            if (d < 0) d += 360;
            if (d >= 180) d -= 360;
            out.push_back(out.back() + d);
        }
        return out;
    };
    s.start = unwrap(st), s.end = unwrap(en);
    for (size_t i = 0; i < s.end.size(); i++)  // The end never runs behind the start.
        if (s.end[i] < s.start[i]) s.end[i] += 360 * std::ceil((s.start[i] - s.end[i]) / 360);
    s.slopeS = Tangents(s.start), s.slopeE = Tangents(s.end);
    s.at.push_back(0);
    for (double m : ms) s.at.push_back(s.at.back() + m);

    // Sixteen samples per ring pixel, fixed.
    for (int k : s.ring)
        for (int q = 0; q < 16; q++) {
            float x = static_cast<float>(k % W + ((q % 4) + 0.5) / 4 - s.cx);
            float y = static_cast<float>(k / W + ((q / 4) + 0.5) / 4 - s.cy);
            s.sampleX.push_back(x), s.sampleY.push_back(y);
            s.sampleA.push_back(static_cast<float>(std::atan2(y, x) * 180 / kPi));
            s.sampleR.push_back(std::hypot(x, y));
        }

    s.w = W, s.h = H, s.hotX = ani.hotX, s.hotY = ani.hotY;
    s.base = imgs[steps[0]];
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof(BITMAPINFOHEADER), W, -H, 1, 32, BI_RGB};
    void* bits = nullptr;
    s.color = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    s.mask = CreateBitmap(W, H, 1, 1, nullptr);
    if (!s.color || !s.mask) return false;
    s.bits = static_cast<uint32_t*>(bits);
    s.ok = true;
    Wh_Log(L"%s: %d quadros, %.0f ms por volta, anel %.1f–%.1f px", file.c_str(), n, s.at.back(), rin, rout);
    return true;
}

void Release(Spinner& s) {
    if (s.color) DeleteObject(s.color);
    if (s.mask) DeleteObject(s.mask);
    s.color = s.mask = nullptr;
    s.ok = false;
}

double Hermite(const std::vector<double>& y, const std::vector<double>& m, size_t i, double u) {
    const size_t n = y.size() - 1;
    const double d = y[i + 1] - y[i], m0 = m[i], m1 = m[(i + 1) % n];
    const double u2 = u * u, u3 = u2 * u;
    return (2 * u3 - 3 * u2 + 1) * y[i] + (u3 - 2 * u2 + u) * m0 + (-2 * u3 + 3 * u2) * (y[i] + d) + (u3 - u2) * m1;
}

uint32_t Mix(uint32_t a, uint32_t b, int t /*0..16*/) {
    uint32_t out = 0;
    for (int sh = 0; sh < 32; sh += 8) {
        int ca = (a >> sh) & 0xFF, cb = (b >> sh) & 0xFF;
        out |= uint32_t((ca * (16 - t) + cb * t + 8) / 16) << sh;
    }
    return out;
}

// Draws the spinner at time t (ms) and hands it to Windows.
void Show(int which, double t) {
    Spinner& s = g_spin[which];
    const double loop = s.at.back();
    t = std::fmod(t, loop);
    size_t i = std::upper_bound(s.at.begin(), s.at.end(), t) - s.at.begin() - 1;
    i = std::min(i, s.at.size() - 2);
    const double u = (t - s.at[i]) / (s.at[i + 1] - s.at[i]);
    const double a0 = Hermite(s.start, s.slopeS, i, u), a1 = std::max(a0, Hermite(s.end, s.slopeE, i, u));
    const double len = a1 - a0;
    const float ex[2] = {static_cast<float>(s.rm * std::cos(a0 * kPi / 180)),
                         static_cast<float>(s.rm * std::cos(a1 * kPi / 180))};
    const float ey[2] = {static_cast<float>(s.rm * std::sin(a0 * kPi / 180)),
                         static_cast<float>(s.rm * std::sin(a1 * kPi / 180))};
    const float hw2 = static_cast<float>(s.hw * s.hw), rm = static_cast<float>(s.rm), hw = static_cast<float>(s.hw);

    GdiFlush();
    std::copy(s.base.begin(), s.base.end(), s.bits);
    for (size_t r = 0; r < s.ring.size(); r++) {
        int cover = 0;
        for (int q = 0; q < 16; q++) {
            const size_t j = r * 16 + q;
            double rel = std::fmod(s.sampleA[j] - a0, 360.0);
            if (rel < 0) rel += 360;
            bool in;
            if (rel <= len) {
                in = std::fabs(s.sampleR[j] - rm) <= hw;
            } else {
                float dx0 = s.sampleX[j] - ex[0], dy0 = s.sampleY[j] - ey[0];
                float dx1 = s.sampleX[j] - ex[1], dy1 = s.sampleY[j] - ey[1];
                in = dx0 * dx0 + dy0 * dy0 <= hw2 || dx1 * dx1 + dy1 * dy1 <= hw2;
            }
            cover += in;
        }
        s.bits[s.ring[r]] = Mix(s.off[r], s.on[r], cover);
    }
    ICONINFO info{FALSE, static_cast<DWORD>(s.hotX), static_cast<DWORD>(s.hotY), s.mask, s.color};
    HCURSOR cursor = CreateIconIndirect(&info);
    if (cursor && !SetSystemCursor(cursor, kOcr[which])) DestroyCursor(cursor);  // On success Windows owns it.
}


std::atomic<bool> g_cursorChanged{false};

void CALLBACK OnCursorEvent(HWINEVENTHOOK, DWORD, HWND, LONG object, LONG, DWORD, DWORD) {
    if (object == OBJID_CURSOR) g_cursorChanged = true;
}

void LoadSettings() {
    g_enabled[0] = Wh_GetIntSetting(L"wait") != 0;
    g_enabled[1] = Wh_GetIntSetting(L"appStarting") != 0;
}

// Which spinner is on screen now (-1: none), measuring its file again if the
// scheme changed.
int Showing(HCURSOR system[2]) {
    CURSORINFO ci{sizeof(ci)};
    if (!GetCursorInfo(&ci) || !(ci.flags & CURSOR_SHOWING)) return -1;
    for (int w = 0; w < 2; w++) {
        if (ci.hCursor != system[w] || !g_enabled[w]) continue;
        return w;
    }
    return -1;
}

void Refresh(int w) {
    std::wstring file = CursorFile(w);
    FILETIME written{};
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (!file.empty() && GetFileAttributesExW(file.c_str(), GetFileExInfoStandard, &fa)) written = fa.ftLastWriteTime;
    Spinner& s = g_spin[w];
    if (file == s.file && CompareFileTime(&written, &s.written) == 0) return;
    Release(s);
    Measure(s, file);
}

void Work() {
    LvFrameClock clock;  // The shared 180 Hz clock (shared/lv-relogio.h).
    HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, OnCursorEvent, 0,
                                         0, WINEVENT_OUTOFCONTEXT);
    HCURSOR system[2] = {LoadCursorW(nullptr, IDC_WAIT), LoadCursorW(nullptr, IDC_APPSTARTING)};
    for (int w = 0; w < 2; w++) Refresh(w);
    bool touched = false;  // Our frames are in the system cursors (restore on the way out).
    LARGE_INTEGER freq, now;
    QueryPerformanceFrequency(&freq);
    LvFrameMeter meter;
    int active = -1, lost = 0;
    for (;;) {
        if (active < 0) {
            // Idle: sleep until the pointer changes (or once a second, in case an event is missed).
            HANDLE wait[2] = {g_stop, g_change};
            DWORD r = MsgWaitForMultipleObjects(2, wait, FALSE, 1000, QS_ALLINPUT);
            if (r == WAIT_OBJECT_0) break;
            if (r == WAIT_OBJECT_0 + 1) {
                ResetEvent(g_change);
                LoadSettings();
                if (touched) SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0), touched = false;
                for (int w = 0; w < 2; w++) g_spin[w].file.clear();
            }
        } else if (!clock.Wait(g_stop)) {
            break;
        }
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        g_cursorChanged = false;

        int w = Showing(system);
        if (w >= 0 && w != active) {
            Refresh(w);
            if (!g_spin[w].ok) w = -1;
        }
        if (w < 0) {
            // A few frames of grace: the pointer blinks between shapes while an app loads.
            if (active >= 0 && ++lost < 18) continue;
            if (active >= 0) meter.Report(active == 0 ? L"ocupado" : L"segundo plano");
            active = -1, lost = 0;
            continue;
        }
        active = w, lost = 0;
        meter.Begin();
        QueryPerformanceCounter(&now);
        Show(w, now.QuadPart * 1000.0 / freq.QuadPart);
        touched = true;
        meter.End();
    }
    if (active >= 0) meter.Report(active == 0 ? L"ocupado" : L"segundo plano");
    if (hook) UnhookWinEvent(hook);
    if (touched) SystemParametersInfoW(SPI_SETCURSORS, 0, nullptr, 0);  // The scheme's own cursors back.
    for (auto& s : g_spin) Release(s);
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
    if (!LvToolAlone()) ExitProcess(1);  // shared/lv-processo.h: waits for the old one to close.
    g_role = Role::Tool;
    LoadSettings();
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_change = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_worker = LvThread(L"Bolinha suave", [] { Work(); });
    if (HANDLE keep = CreateThread(nullptr, 0, KeepAlive, nullptr, 0, nullptr)) CloseHandle(keep);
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
    if (g_role == Role::Tool) SetEvent(g_change);
}

void Wh_ModUninit() {
    if (g_role != Role::Tool) return;
    if (g_stop) SetEvent(g_stop);
    if (g_worker) WaitForSingleObject(g_worker, 5000);
    ExitProcess(0);
}
