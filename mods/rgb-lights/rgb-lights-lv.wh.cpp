// ==WindhawkMod==
// @id              rgb-lights-lv
// @name            Luzes RGB (lv)
// @description     Apaga as luzes das memórias e da placa de vídeo ao ligar o PC; os modos ficam aqui, sem abrir o OpenRGB
// @version         1.0.2
// @author          Lovama
// @github          https://github.com/Lovama
// @include         windhawk.exe
// @compilerOptions -lws2_32 -luser32 -ladvapi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Luzes RGB (lv)

Controla as luzes das memórias RAM e da placa de vídeo sem abrir o OpenRGB.
Ao ligar o PC (e ao voltar da suspensão) aplica o modo escolhido aqui; o
padrão é **Desligado**.

Modos: Desligado, Cor fixa, Respirar, Arco-íris e Escurecido (a cor, bem
fraca).

- Usa o motor do OpenRGB portátil em `%LOCALAPPDATA%\Programs\OpenRGB`,
  escondido, sem janela, numa porta só dele (6743): não mexe no OpenRGB nem
  no Skydimo de ninguém. A pasta `config` ao lado guarda quais aparelhos ele
  procura (só as memórias e a placa de vídeo).
- As memórias fazem os efeitos sozinhas. A placa de vídeo só aceita uma cor
  por vez: em Respirar e Arco-íris o mod muda a cor dela pelo tempo, e o motor
  fica aberto enquanto isso.
- Desligar o mod não muda as luzes: elas ficam como estão.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mode: off
  $name: Modo
  $name:pt-BR: Modo
  $options:
  - off: Off
  - static: Solid color
  - breathing: Breathing
  - rainbow: Rainbow
  - dim: Dimmed
  $options:pt-BR:
  - off: Desligado
  - static: Cor fixa
  - breathing: Respirar
  - rainbow: Arco-íris
  - dim: Escurecido
- color: "#FFFFFF"
  $name: Color
  $name:pt-BR: Cor
  $description: Hex, like #FF0000 (Solid color, Breathing and Dimmed)
  $description:pt-BR: Em hexadecimal, como #FF0000 (Cor fixa, Respirar e Escurecido)
- dim: 10
  $name: Dimmed brightness (%)
  $name:pt-BR: Brilho do Escurecido (%)
- speed: slow
  $name: Speed
  $name:pt-BR: Velocidade
  $description: Breathing and Rainbow
  $description:pt-BR: Do Respirar e do Arco-íris
  $options:
  - slow: Slow
  - medium: Medium
  - fast: Fast
  $options:pt-BR:
  - slow: Devagar
  - medium: Médio
  - fast: Rápido
- ram: true
  $name: RAM
  $name:pt-BR: Memórias RAM
- gpu: true
  $name: Graphics card
  $name:pt-BR: Placa de vídeo
*/
// ==/WindhawkModSettings==

// This mod draws nothing. It runs in its own windhawk.exe process (a "tool mod", like Fundo animado (lv)).
// To apply a mode it starts %LOCALAPPDATA%\Programs\OpenRGB\OpenRGB.exe as a hidden SDK server on port 6743
// (--noautoconnect, --config <that folder>\config) and talks the OpenRGB SDK protocol to it, version 3:
// only controllers of type DRAM (1) and GPU (2) are touched. Hardware effects (the RAM) need no server once
// set, so the server is closed; the GPU here (Palit RTX 3060 via NvAPI Illumination) has only Off and Direct,
// so Breathing and Rainbow are drawn on it from the clock, with the server kept open. Applied again when the
// settings change and after resume from sleep.

#include <winsock2.h>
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
#include <ws2tcpip.h>
#include <windows.h>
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

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace {

constexpr u_short kPort = 6743;
constexpr uint32_t kProtocol = 3;
constexpr int kTypeDram = 1, kTypeGpu = 2;

enum class Mode { Off, Static, Breathing, Rainbow, Dim };

struct Settings {
    Mode mode = Mode::Off;
    uint32_t color = 0xFFFFFF;  // OpenRGB order: 0x00BBGGRR
    int dim = 10;
    int speed = 0;  // 0 slow, 1 medium, 2 fast
    bool ram = true, gpu = true;
};

enum class Role { None, Launcher, Tool };
Role g_role = Role::None;
HANDLE g_stop, g_change, g_worker;
HPOWERNOTIFY g_power;

std::wstring GetString(PCWSTR name) {
    std::wstring s;
    if (PCWSTR v = Wh_GetStringSetting(name)) {
        s = v;
        Wh_FreeStringSetting(v);
    }
    return s;
}

Settings ReadSettings() {
    Settings s;
    const std::wstring mode = GetString(L"mode");
    if (mode == L"static") s.mode = Mode::Static;
    else if (mode == L"breathing") s.mode = Mode::Breathing;
    else if (mode == L"rainbow") s.mode = Mode::Rainbow;
    else if (mode == L"dim") s.mode = Mode::Dim;
    std::wstring color = GetString(L"color");
    color.erase(std::remove_if(color.begin(), color.end(), [](wchar_t c) { return c == L'#' || iswspace(c); }),
                color.end());
    if (color.size() == 6) {
        wchar_t* end = nullptr;
        const unsigned long rgb = wcstoul(color.c_str(), &end, 16);
        if (end && !*end)
            s.color = ((rgb >> 16) & 0xFF) | (rgb & 0xFF00) | ((rgb & 0xFF) << 16);
    }
    s.dim = std::clamp(Wh_GetIntSetting(L"dim"), 1, 100);
    const std::wstring speed = GetString(L"speed");
    s.speed = speed == L"fast" ? 2 : speed == L"medium" ? 1 : 0;
    s.ram = Wh_GetIntSetting(L"ram") != 0;
    s.gpu = Wh_GetIntSetting(L"gpu") != 0;
    return s;
}

uint32_t Scale(uint32_t c, double k) {
    auto ch = [&](int shift) {
        return static_cast<uint32_t>(std::lround(((c >> shift) & 0xFF) * std::clamp(k, 0.0, 1.0))) << shift;
    };
    return ch(0) | ch(8) | ch(16);
}

uint32_t Hue(double h) {  // h in [0,1): full saturation, full value
    h = (h - std::floor(h)) * 6.0;
    const int i = static_cast<int>(h);
    const double f = h - i;
    double r = 0, g = 0, b = 0;
    switch (i % 6) {
        case 0: r = 1, g = f; break;
        case 1: r = 1 - f, g = 1; break;
        case 2: g = 1, b = f; break;
        case 3: g = 1 - f, b = 1; break;
        case 4: r = f, b = 1; break;
        default: r = 1, b = 1 - f; break;
    }
    auto v = [](double x) { return static_cast<uint32_t>(std::lround(x * 255)); };
    return v(r) | v(g) << 8 | v(b) << 16;
}

// ---- OpenRGB SDK -------------------------------------------------------------------------------------

struct ModeInfo {
    std::string name;
    int32_t value;
    uint32_t flags, speedMin, speedMax, brightMin, brightMax, colorsMin, colorsMax, speed, bright, direction,
        colorMode;
    std::vector<uint32_t> colors;
};

struct Controller {
    uint32_t index;
    int32_t type;
    std::string name;
    std::vector<ModeInfo> modes;
    uint16_t leds = 0;
};

class Reader {
public:
    explicit Reader(const std::vector<char>& d) : d_(d) {}
    template <class T>
    T Get() {
        T v{};
        if (o_ + sizeof(T) > d_.size()) throw 1;
        memcpy(&v, d_.data() + o_, sizeof(T));
        o_ += sizeof(T);
        return v;
    }
    std::string Str() {
        const uint16_t n = Get<uint16_t>();
        if (o_ + n > d_.size()) throw 1;
        std::string s(d_.data() + o_, n ? n - 1 : 0);
        o_ += n;
        return s;
    }
    void Skip(size_t n) {
        if (o_ + n > d_.size()) throw 1;
        o_ += n;
    }

private:
    const std::vector<char>& d_;
    size_t o_ = 0;
};

class Writer {
public:
    template <class T>
    void Put(T v) {
        const char* p = reinterpret_cast<const char*>(&v);
        d.insert(d.end(), p, p + sizeof(T));
    }
    void Str(const std::string& s) {
        Put<uint16_t>(static_cast<uint16_t>(s.size() + 1));
        d.insert(d.end(), s.begin(), s.end());
        d.push_back(0);
    }
    std::vector<char> d;
};

class Sdk {
public:
    ~Sdk() { Close(); }

    bool Connect(DWORD timeoutMs) {
        const DWORD start = GetTickCount();
        while (GetTickCount() - start < timeoutMs) {
            s_ = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
            if (s_ == INVALID_SOCKET) return false;
            sockaddr_in a{};
            a.sin_family = AF_INET;
            a.sin_port = htons(kPort);
            a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            if (connect(s_, reinterpret_cast<sockaddr*>(&a), sizeof(a)) == 0) {
                DWORD t = 5000;
                setsockopt(s_, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&t), sizeof(t));
                return true;
            }
            closesocket(s_);
            s_ = INVALID_SOCKET;
            if (WaitForSingleObject(g_stop, 100) == WAIT_OBJECT_0) return false;
        }
        return false;
    }

    void Close() {
        if (s_ != INVALID_SOCKET) closesocket(s_);
        s_ = INVALID_SOCKET;
    }

    bool Send(uint32_t dev, uint32_t id, const std::vector<char>& data = {}) {
        Writer w;
        w.d = {'O', 'R', 'G', 'B'};
        w.Put(dev);
        w.Put(id);
        w.Put(static_cast<uint32_t>(data.size()));
        w.d.insert(w.d.end(), data.begin(), data.end());
        return SendAll(w.d.data(), w.d.size());
    }

    // The reply to `id`; packets the server sends on its own (100: the device list changed) are skipped.
    bool Receive(uint32_t id, std::vector<char>& data) {
        for (;;) {
            char h[16];
            if (!RecvAll(h, 16) || memcmp(h, "ORGB", 4) != 0) return false;
            uint32_t pid, size;
            memcpy(&pid, h + 8, 4);
            memcpy(&size, h + 12, 4);
            if (size > (16u << 20)) return false;
            data.resize(size);
            if (size && !RecvAll(data.data(), size)) return false;
            if (pid == id) return true;
        }
    }

    bool Hello() {
        Writer w;
        w.Put(kProtocol);
        std::vector<char> r;
        if (!Send(0, 40, w.d) || !Receive(40, r) || r.size() < 4) return false;
        Writer n;
        const char name[] = "Luzes RGB (lv)";
        n.d.assign(name, name + sizeof(name));
        return Send(0, 50, n.d);
    }

    int Count() {
        std::vector<char> r;
        if (!Send(0, 0) || !Receive(0, r) || r.size() < 4) return -1;
        uint32_t n;
        memcpy(&n, r.data(), 4);
        return static_cast<int>(n);
    }

    bool Describe(uint32_t index, Controller& c) {
        Writer w;
        w.Put(kProtocol);
        std::vector<char> r;
        if (!Send(index, 1, w.d) || !Receive(1, r)) return false;
        try {
            Reader rd(r);
            rd.Get<uint32_t>();
            c.index = index;
            c.type = rd.Get<int32_t>();
            c.name = rd.Str();
            for (int i = 0; i < 5; i++) rd.Str();  // vendor, description, version, serial, location
            const uint16_t modes = rd.Get<uint16_t>();
            rd.Get<int32_t>();  // active mode
            c.modes.clear();
            for (uint16_t i = 0; i < modes; i++) {
                ModeInfo m;
                m.name = rd.Str();
                m.value = rd.Get<int32_t>();
                m.flags = rd.Get<uint32_t>();
                m.speedMin = rd.Get<uint32_t>();
                m.speedMax = rd.Get<uint32_t>();
                m.brightMin = rd.Get<uint32_t>();
                m.brightMax = rd.Get<uint32_t>();
                m.colorsMin = rd.Get<uint32_t>();
                m.colorsMax = rd.Get<uint32_t>();
                m.speed = rd.Get<uint32_t>();
                m.bright = rd.Get<uint32_t>();
                m.direction = rd.Get<uint32_t>();
                m.colorMode = rd.Get<uint32_t>();
                const uint16_t n = rd.Get<uint16_t>();
                for (uint16_t k = 0; k < n; k++) m.colors.push_back(rd.Get<uint32_t>());
                c.modes.push_back(std::move(m));
            }
            const uint16_t zones = rd.Get<uint16_t>();
            for (uint16_t i = 0; i < zones; i++) {
                rd.Str();
                rd.Get<int32_t>();
                rd.Skip(12);  // leds min, max, count
                const uint16_t matrix = rd.Get<uint16_t>();
                rd.Skip(matrix);
            }
            const uint16_t leds = rd.Get<uint16_t>();
            for (uint16_t i = 0; i < leds; i++) {
                rd.Str();
                rd.Get<uint32_t>();
            }
            c.leds = rd.Get<uint16_t>();  // the color count: one per LED
        } catch (...) {
            Wh_Log(L"Resposta do controlador %u não deu para ler", index);
            return false;
        }
        return true;
    }

    bool SetMode(const Controller& c, int index, const ModeInfo& m) {
        Writer w;
        w.Put<uint32_t>(0);  // size, filled below
        w.Put<int32_t>(index);
        w.Str(m.name);
        w.Put(m.value);
        w.Put(m.flags);
        w.Put(m.speedMin);
        w.Put(m.speedMax);
        w.Put(m.brightMin);
        w.Put(m.brightMax);
        w.Put(m.colorsMin);
        w.Put(m.colorsMax);
        w.Put(m.speed);
        w.Put(m.bright);
        w.Put(m.direction);
        w.Put(m.colorMode);
        w.Put<uint16_t>(static_cast<uint16_t>(m.colors.size()));
        for (uint32_t col : m.colors) w.Put(col);
        const uint32_t size = static_cast<uint32_t>(w.d.size());
        memcpy(w.d.data(), &size, 4);
        return Send(c.index, 1101, w.d);
    }

    bool SetLeds(const Controller& c, uint32_t color) {
        if (!c.leds) return true;
        Writer w;
        w.Put<uint32_t>(static_cast<uint32_t>(4 + 2 + 4 * c.leds));
        w.Put<uint16_t>(c.leds);
        for (uint16_t i = 0; i < c.leds; i++) w.Put(color);
        return Send(c.index, 1050, w.d);
    }

private:
    bool SendAll(const char* p, size_t n) {
        while (n) {
            const int k = send(s_, p, static_cast<int>(std::min<size_t>(n, 1 << 20)), 0);
            if (k <= 0) return false;
            p += k;
            n -= k;
        }
        return true;
    }
    bool RecvAll(char* p, size_t n) {
        while (n) {
            const int k = recv(s_, p, static_cast<int>(n), 0);
            if (k <= 0) return false;
            p += k;
            n -= k;
        }
        return true;
    }
    SOCKET s_ = INVALID_SOCKET;
};

// ---- The server process ------------------------------------------------------------------------------

HANDLE g_server;

std::wstring OpenRgbDir() {
    wchar_t path[MAX_PATH];
    if (!ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Programs\\OpenRGB", path, MAX_PATH)) return L"";
    return path;
}

void StopServer() {
    if (!g_server) return;
    TerminateProcess(g_server, 0);
    WaitForSingleObject(g_server, 3000);
    CloseHandle(g_server);
    g_server = nullptr;
}

bool StartServer() {
    if (g_server && WaitForSingleObject(g_server, 0) == WAIT_TIMEOUT) return true;
    StopServer();
    const std::wstring dir = OpenRgbDir();
    const std::wstring exe = dir + L"\\OpenRGB.exe";
    if (dir.empty() || GetFileAttributesW(exe.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"Sem %s: baixe o OpenRGB portátil para essa pasta", exe.c_str());
        return false;
    }
    std::wstring cmd = L"\"" + exe + L"\" --server --server-port " + std::to_wstring(kPort) +
                       L" --noautoconnect --config \"" + dir + L"\\config\"";
    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_FORCEOFFFEEDBACK | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS,
                        nullptr, dir.c_str(), &si, &pi)) {
        LvHandlerFailed(L"Abrir OpenRGB.exe", __LINE__, HRESULT_FROM_WIN32(GetLastError()));
        return false;
    }
    CloseHandle(pi.hThread);
    g_server = pi.hProcess;
    Wh_Log(L"Motor do OpenRGB ligado (pid %lu)", pi.dwProcessId);
    return true;
}

// ---- Applying a mode ---------------------------------------------------------------------------------

int FindMode(const Controller& c, const char* name) {
    for (size_t i = 0; i < c.modes.size(); i++)
        if (_stricmp(c.modes[i].name.c_str(), name) == 0) return static_cast<int>(i);
    return -1;
}

// RAM speed: OpenRGB lists ENE's as min 4 (slow) .. max 0 (fast); works either way round.
uint32_t PickSpeed(const ModeInfo& m, int speed) {
    const double k = speed / 2.0;
    return static_cast<uint32_t>(std::lround(m.speedMin + (static_cast<double>(m.speedMax) - m.speedMin) * k));
}

bool UseMode(Sdk& sdk, const Controller& c, const char* name, int speed, uint32_t color, bool setColor) {
    const int i = FindMode(c, name);
    if (i < 0) return false;
    ModeInfo m = c.modes[i];
    if (m.flags & 1) m.speed = PickSpeed(m, speed);  // MODE_FLAG_HAS_SPEED
    if (m.brightMax > m.brightMin) m.bright = m.brightMax;
    if (!sdk.SetMode(c, i, m)) return false;
    return !setColor || sdk.SetLeds(c, color);
}

// Sets one controller; true if it needs the clock (a GPU in Breathing or Rainbow).
bool ApplyTo(Sdk& sdk, const Controller& c, const Settings& s) {
    const bool gpu = c.type == kTypeGpu;
    switch (s.mode) {
        case Mode::Off:
            if (UseMode(sdk, c, "Off", 0, 0, false)) return false;
            if (!UseMode(sdk, c, "Static", 0, 0, true)) UseMode(sdk, c, "Direct", 0, 0, true);
            return false;
        case Mode::Static:
        case Mode::Dim: {
            const uint32_t color = s.mode == Mode::Dim ? Scale(s.color, s.dim / 100.0) : s.color;
            if (!UseMode(sdk, c, "Static", 0, color, true)) UseMode(sdk, c, "Direct", 0, color, true);
            return false;
        }
        case Mode::Breathing:
            if (!gpu && UseMode(sdk, c, "Breathing", s.speed, s.color, true)) return false;
            UseMode(sdk, c, "Direct", 0, s.color, true);
            return true;
        case Mode::Rainbow:
            if (!gpu && UseMode(sdk, c, "Spectrum Cycle", s.speed, 0, false)) return false;
            UseMode(sdk, c, "Direct", 0, Hue(0), true);
            return true;
    }
    return false;
}

// Breathing and Rainbow on a controller that has only Direct: the color comes from the clock. The card
// takes a new color over I2C, so it is updated ~30 times a second; the time, not the step, moves it.
void Animate(Sdk& sdk, const std::vector<Controller>& live, const Settings& s) {
    static const double breathe[] = {6.0, 4.0, 2.5}, cycle[] = {24.0, 12.0, 6.0};
    LARGE_INTEGER f, t0, t;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&t0);
    HANDLE waits[2] = {g_stop, g_change};
    while (WaitForMultipleObjects(2, waits, FALSE, 33) == WAIT_TIMEOUT) {
        QueryPerformanceCounter(&t);
        const double sec = static_cast<double>(t.QuadPart - t0.QuadPart) / f.QuadPart;
        uint32_t color;
        if (s.mode == Mode::Rainbow) {
            color = Hue(sec / cycle[s.speed]);
        } else {
            // Slow-fast-slow up and down, never fully dark (like the RAM's own breathing).
            const double p = std::fmod(sec / breathe[s.speed], 1.0);
            const double x = p < 0.5 ? p * 2 : (1 - p) * 2;
            const double e = x < 0.5 ? 4 * x * x * x : 1 - std::pow(-2 * x + 2, 3) / 2;
            color = Scale(s.color, 0.05 + 0.95 * e);
        }
        for (const Controller& c : live)
            if (!sdk.SetLeds(c, color)) return;
    }
}

void ApplyOnce() {
    const Settings s = ReadSettings();
    if (!s.ram && !s.gpu) {
        StopServer();  // A settings change in the middle of an animation leaves it open for the next mode.
        return;
    }
    if (!StartServer()) return;
    Sdk sdk;
    if (!sdk.Connect(15000) || !sdk.Hello()) {
        Wh_Log(L"Não conectou ao motor do OpenRGB");
        StopServer();
        return;
    }
    // The server finds devices after it starts listening: wait until the count holds for 2 s (max 20 s).
    int count = -1;
    DWORD steady = GetTickCount();
    const DWORD start = steady;
    for (;;) {
        const int n = sdk.Count();
        if (n < 0) {
            StopServer();
            return;
        }
        if (n != count) {
            count = n;
            steady = GetTickCount();
        }
        const DWORD now = GetTickCount();
        if ((count > 0 && now - steady >= 2000) || now - start >= 20000) break;
        if (WaitForSingleObject(g_stop, 250) == WAIT_OBJECT_0) return;
    }
    std::vector<Controller> clocked;
    int touched = 0;
    for (int i = 0; i < count; i++) {
        Controller c;
        if (!sdk.Describe(i, c)) continue;
        if (!((c.type == kTypeDram && s.ram) || (c.type == kTypeGpu && s.gpu))) continue;
        touched++;
        Wh_Log(L"%S: modo %d", c.name.c_str(), static_cast<int>(s.mode));
        if (ApplyTo(sdk, c, s)) clocked.push_back(c);
    }
    Wh_Log(L"Aplicado em %d aparelho(s) de %d", touched, count);
    if (!clocked.empty()) Animate(sdk, clocked, s);
    // The server answers in order, so this reply means it has read every change above; the LED writes
    // go out on the controllers' own threads, so give them a moment before the server is closed.
    sdk.Count();
    WaitForSingleObject(g_stop, 1000);
    sdk.Close();
    if (WaitForSingleObject(g_change, 0) != WAIT_OBJECT_0) StopServer();
}

void Work() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return;
    HANDLE waits[2] = {g_stop, g_change};
    SetEvent(g_change);
    while (WaitForMultipleObjects(2, waits, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
        ResetEvent(g_change);
        ApplyOnce();
    }
    StopServer();
    WSACleanup();
}

// From powrprof.h (not in Windhawk's headers): the callback form of RegisterSuspendResumeNotification.
struct LvPowerSubscribe {
    ULONG(CALLBACK* callback)(PVOID context, ULONG type, PVOID setting);
    PVOID context;
};
constexpr DWORD kDeviceNotifyCallback = 2;

ULONG CALLBACK OnPower(PVOID, ULONG type, PVOID) {
    if (type == PBT_APMRESUMEAUTOMATIC || type == PBT_APMRESUMESUSPEND) SetEvent(g_change);
    return 0;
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
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_change = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    static LvPowerSubscribe power{OnPower, nullptr};  // must outlive the registration
    g_power = RegisterSuspendResumeNotification(&power, kDeviceNotifyCallback);
    g_worker = LvThread(L"Luzes RGB", [] { Work(); });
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
    if (g_power) UnregisterSuspendResumeNotification(g_power);
    if (g_stop) SetEvent(g_stop);
    if (g_worker) WaitForSingleObject(g_worker, 5000);
    StopServer();
    ExitProcess(0);
}
