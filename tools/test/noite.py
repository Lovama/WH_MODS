"""Testa o limite de volume do Noite (lv) sem ninguém ouvir: compila o mod num programa à parte e toca tons a −50 dB (e o
som do botão no máximo de 1%), medindo o que sai com uma escuta (loopback).

  python tools/test/noite.py           o limite de volume, ~20 s
  python tools/test/noite.py escuro    apagar e acender, com um monitor falso e um preto de 200x150 no canto, ~25 s; conta
                                       também as placas de vídeo que ficam para trás (P-056)

Em segundo plano. Não muda o volume do Windows. As contas: o limite com números; o tom segurado no máximo e solto
depois; quanto tempo passa até segurar; um programa que fechou enquanto era segurado volta ao normal; o som do botão sai
exatamente no máximo. O painel: `cartao_mod.py night`. Apagar a tela de verdade precisa do ok do dono.
"""
import os, re, subprocess, sys

sys.stdout.reconfigure(encoding='utf-8')
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WH = r'C:\Program Files\Windhawk'
MOD = os.path.join(ROOT, r'mods\night\night-lv.wh.cpp')
TEMP = os.path.join(os.environ['TEMP'], 'lv-noite')

SOURCE = r'''
#include <windows.h>
#include <cstdio>
#include <cstdarg>
#include <map>
#include <string>
#define WH_MOD_ID L"teste"
#define WH_MOD_VERSION L"0"
static std::map<std::wstring, int> g_values;
static void Wh_Log(const wchar_t* f, ...) { va_list a; va_start(a, f); vwprintf(f, a); va_end(a); putwchar(10); }
static PCWSTR Wh_GetStringSetting(const wchar_t*, ...) { return _wcsdup(L"none"); }
static int Wh_GetIntSetting(const wchar_t*, ...) { return 0; }
static void Wh_FreeStringSetting(PCWSTR s) { free((void*)s); }
static BOOL Wh_SetFunctionHook(void*, void*, void**) { return TRUE; }
static int Wh_GetIntValue(PCWSTR n, int d) { return g_values.contains(n) ? g_values[n] : d; }
static BOOL Wh_SetIntValue(PCWSTR n, int v) { g_values[n] = v; return TRUE; }
#include "@MOD@"

int g_bad = 0;
void Check(bool ok, const char* what) { printf("%s %s\n", ok ? "ok  " : "RUIM", what); g_bad += !ok; }

// Another program that plays: `amp` for the first half, 4 times that after 1.5 s.
int Play(double seconds, double amp, bool jump) {
    ComPtr<IMMDeviceEnumerator> e; ComPtr<IMMDevice> d; ComPtr<IAudioClient> c; ComPtr<IAudioRenderClient> r;
    WAVEFORMATEX* f; UINT32 n;
    CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&e));
    e->GetDefaultAudioEndpoint(eRender, eConsole, &d);
    d->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, &c);
    c->GetMixFormat(&f);
    c->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, 500000, 0, f, nullptr);
    c->GetService(IID_PPV_ARGS(&r));
    c->GetBufferSize(&n);
    c->Start();
    size_t at = 0;
    while (at < seconds * f->nSamplesPerSec) {
        UINT32 pad; BYTE* b;
        c->GetCurrentPadding(&pad);
        if (SUCCEEDED(r->GetBuffer(n - pad, &b))) {
            float* p = (float*)b;
            for (UINT32 i = 0; i < n - pad; i++, at++) {
                const double t = double(at) / f->nSamplesPerSec, a = jump && t >= 1.5 && t < 2.5 ? amp * 8 : amp;
                for (int k = 0; k < f->nChannels; k++) *p++ = float(a * std::sin(2 * 3.14159265 * 440 * t));
            }
            r->ReleaseBuffer(n - pad, 0);
        }
        Sleep(20);
    }
    return 0;
}

struct Ear {
    ComPtr<IMMDeviceEnumerator> e; ComPtr<IMMDevice> d; ComPtr<IAudioClient> c; ComPtr<IAudioCaptureClient> k;
    HANDLE ev = CreateEventW(0, 0, 0, 0);
    int ch = 2;
    Ear() {
        WAVEFORMATEX* f;
        CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&e));
        e->GetDefaultAudioEndpoint(eRender, eConsole, &d);
        d->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, &c);
        c->GetMixFormat(&f);
        ch = f->nChannels;
        c->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK | AUDCLNT_STREAMFLAGS_EVENTCALLBACK, 0, 0, f, nullptr);
        c->SetEventHandle(ev);
        c->GetService(IID_PPV_ARGS(&k));
        c->Start();
    }
    // The peak of each packet, for `ms`.
    std::vector<float> Hear(double ms) {
        std::vector<float> out;
        const double t0 = NowMs();
        while (NowMs() - t0 < ms) {
            WaitForSingleObject(ev, 50);
            UINT32 n, fr; DWORD fl; BYTE* b;
            while (SUCCEEDED(k->GetNextPacketSize(&n)) && n) {
                k->GetBuffer(&b, &fr, &fl, nullptr, nullptr);
                float p = 0;
                if (!(fl & 2)) for (UINT32 i = 0; i < fr * ch; i++) p = std::max(p, std::abs(((float*)b)[i]));
                out.push_back(p);
                k->ReleaseBuffer(fr);
            }
        }
        return out;
    }
    float Peak(double ms) { float p = 0; for (float x : Hear(ms)) p = std::max(p, x); return p; }
};

PROCESS_INFORMATION Start(const char* args) {
    char me[300], cmd[600];
    GetModuleFileNameA(nullptr, me, 300);
    sprintf(cmd, "\"%s\" %s", me, args);
    STARTUPINFOA si{sizeof si};
    PROCESS_INFORMATION pi{};
    CreateProcessA(nullptr, cmd, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi);
    return pi;
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (argc > 3) return Play(atof(argv[1]), atof(argv[2]), atoi(argv[3]));

    // The numbers alone: what passes the maximum after the first packets, and the way back.
    {
        Limiter l;
        double t = 0, worst = 0, over = 0, g = 1, gains[2] = {1, 1};
        for (int i = 0; i < 600; i++, t += 10) {
            const double raw = i >= 100 && i < 200 ? 0.9 : 0.04, heard = raw * gains[1];  // The gain is heard 2 packets late.
            if (heard > 0.0501) over++, worst = std::max(worst, heard);
            g = l.Next(heard, 1, 0.05, t, 10);
            gains[1] = gains[0];
            gains[0] = g;
            if (i == 199) Check(std::abs(raw * g - 0.05) < 0.003, "numeros: segura no maximo");
        }
        printf("     pacotes acima do maximo: %.0f de 10 ms, pior %.2f, maximo 0.05 (sem segurar: 0.90)\n", over, worst);
        Check(over <= 3 && worst <= 0.5001, "numeros: so o primeiro instante passa, e no maximo 20 dB");
        const double most = std::min(1.0, 0.05 * g_burst);
        Check(std::abs(g - most) < 0.001, "numeros: volta ao normal depois");
    }

    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_soundWake = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    g_testStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    Ear ear;
    if (float p = ear.Peak(300); p > 0.00001) { printf("ha som tocando (%.5f): pare e rode de novo\n", p); return 77; }
    HANDLE sound = LvThread(L"som", [] { SoundWork(); });
    Sleep(300);
    const double master = g_master;
    printf("     volume do Windows: %.1f dB\n", 20 * std::log10(master));

    g_burst = 1e9;  // At 1% it would lower the quiet tone too.
    // 1% = −66 dB. A tone at −62 dB that jumps to −44 dB and comes back.
    g_max = 1;
    const float cap = float(AmpOf(1) / master);
    auto quiet = Start("5 0.0004 1");
    ear.Hear(700);
    float p = ear.Peak(400);
    Check(std::abs(p - 0.0004f) < 0.00002f, "desligado: nao mexe no som");
    WaitForSingleObject(quiet.hProcess, 9000);
    g_limit = true;
    SetEvent(g_soundWake);
    Sleep(200);
    auto loud = Start("6 0.0004 1");
    auto packets = ear.Hear(6300);
    size_t start = 0, jump = 0;
    while (start < packets.size() && packets[start] < 0.0002) start++;
    for (jump = start; jump < packets.size() && packets[jump] < cap * 1.05f; jump++) {}
    int over = 0;
    float worst = 0, steady = 0;
    for (size_t i = jump; i < packets.size(); i++) if (packets[i] > cap * 1.05f) over++, worst = std::max(worst, packets[i]);
    for (size_t i = jump + 20; i < jump + 80 && i < packets.size(); i++) steady = std::max(steady, packets[i]);
    printf("     maximo %.5f, tom de 0.00320: %d pacotes de 10 ms acima, pior %.5f, depois %.5f\n", cap, over, worst, steady);
    Check(steady > cap * 0.9 && steady <= cap * 1.03, "segura o tom alto exatamente no maximo");
    Check(over >= 1 && over <= 4, "so os primeiros centesimos passam");
    float before = 0, after = 0;
    for (size_t i = start + 40; i < start + 100 && i < packets.size(); i++) before = std::max(before, packets[i]);
    for (size_t i = start + 440; i < start + 540 && i < packets.size(); i++) after = std::max(after, packets[i]);
    printf("     tom baixo: %.5f antes, %.5f 2 s depois do alto\n", before, after);
    Check(std::abs(before - 0.0004f) < 0.00002f, "o som baixo passa inteiro");
    WaitForSingleObject(loud.hProcess, 9000);
    Sleep(400);

    // Closed (killed) while held, and opened again with the limit off.
    auto dies = Start("6 0.0032 0");
    ear.Hear(900);
    Check(ear.Peak(300) <= cap * 1.03, "segura outro programa");
    TerminateProcess(dies.hProcess, 0);
    Sleep(600);
    g_limit = false;
    SetEvent(g_soundWake);
    Sleep(300);
    auto again = Start("3 0.0032 0");
    ear.Hear(900);
    p = ear.Peak(300);
    printf("     fechado enquanto era segurado, aberto de novo: %.5f (certo 0.00320)\n", p);
    Check(std::abs(p - 0.0032f) < 0.0001f, "programa fechado enquanto era segurado volta ao normal");
    TerminateProcess(again.hProcess, 0);
    Sleep(500);

    // The button.
    ear.Hear(300);
    StartTest();
    p = ear.Peak(2900);
    printf("     Ouvir o maximo: pico %.5f (maximo %.5f)\n", p, cap);
    Check(std::abs(p - cap) < cap * 0.02, "o som do botao sai exatamente no maximo");
    Check(!g_testing, "o som do botao termina sozinho");
    StartTest();
    Sleep(500);
    const double t = NowMs();
    StopTest();
    Check(!g_testing && NowMs() - t < 300, "o botao para o som");
    SetEvent(g_stop);
    Check(WaitForSingleObject(sound, 3000) == WAIT_OBJECT_0, "a linha do som sai");
    printf("%d ruins\n", g_bad);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_bad);
}
'''


DARK = r'''
#include <tlhelp32.h>
// As linhas do driver da NVIDIA neste processo: cada placa viva tem de 20 a 42 (P-043, P-047, P-056).
int DriverThreads() {
    using Query = LONG(WINAPI*)(HANDLE, int, void*, ULONG, ULONG*);
    static auto query = reinterpret_cast<Query>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationThread"));
    int n = 0;
    THREADENTRY32 t{sizeof(t)};
    HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    for (BOOL more = Thread32First(all, &t); more; more = Thread32Next(all, &t)) {
        if (t.th32OwnerProcessID != GetCurrentProcessId()) continue;
        HANDLE h = OpenThread(THREAD_QUERY_INFORMATION, FALSE, t.th32ThreadID);
        void* start = nullptr;
        HMODULE of = nullptr;
        wchar_t name[MAX_PATH] = L"";
        if (h && !query(h, 9, &start, sizeof(start), nullptr) &&
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, static_cast<PCWSTR>(start), &of))
            GetModuleFileNameW(of, name, MAX_PATH);
        n += wcsstr(name, L"nvwgf2um") != nullptr;
        if (h) CloseHandle(h);
    }
    CloseHandle(all);
    return n;
}
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc; wc.lpszClassName = L"LvNightHostTest"; RegisterClassW(&wc);
    WNDCLASSW dark{};
    dark.lpfnWndProc = DefWindowProcW; dark.lpszClassName = kDarkClass; RegisterClassW(&dark);
    g_host = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, wc.lpszClassName, L"", WS_POPUP, 0, 0, 0, 0, 0, 0, 0, 0);
    g_dim = true;
    g_again = 2;
    auto run = [](double ms) {
        for (const double t = NowMs(); NowMs() - t < ms;) {
            MSG m;
            while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 20, QS_ALLINPUT);
        }
    };
    auto pixel = [](int x, int y) { HDC dc = GetDC(nullptr); const COLORREF c = GetPixel(dc, x, y); ReleaseDC(nullptr, dc); return c; };
    Check(pixel(2, 2) || pixel(100, 75) || pixel(197, 147) || pixel(2, 147), "antes nao era preto");
    GoDark();
    run(900);
    Check(g_vcp[0x10] == 0 && g_vcp[0xD6] == 1, "apaga: brilho 0, e o monitor nunca e desligado");
    Check(g_values[L"brightness0"] == 70, "guarda o brilho de antes");
    Check(!pixel(2, 2) && !pixel(100, 75) && !pixel(197, 147) && !pixel(2, 147), "preto ate as bordas");
    Check(WindowFromPoint({100, 75}) != g_darks[0].hwnd, "os cliques passam");
    OnTouch(false, 5); OnTouch(false, 10);
    Check(g_dark, "mesa balancando nao acende");
    run(6000);  // The panel's card frees the GPU 5 s after closing.
    Check(!pixel(100, 75), "continua preto depois de a GPU ser solta");
    OnTouch(false, 60);
    Check(!g_dark && g_night && !g_panel.open == false, "mexer acende e abre o painel");
    run(400);
    Check(g_vcp[0x10] == 70 && g_vcp[0xD6] == 1 && g_values[L"brightness0"] == -1, "o brilho volta");
    run(2000);
    Check(g_dark && !g_panel.open, "apaga de novo depois do esbarrao");
    OnTouch(true, 0);
    g_wokeAt -= 21'000;
    OnTouch(true, 0);
    Check(!g_dark && !g_night, "usar o PC encerra a noite");
    run(2500);
    Check(!g_dark, "e a tela fica acesa");
    // Dark again, the screen changes in the middle, and light: no graphics device stays behind, and the black never opens.
    // (The panel is open first: its card lets the device go 5 s after closing, with the black still up.)
    g_again = 0;
    OpenPanel();
    run(500);
    GoDark();
    run(5800);
    const HWND black = g_darks.empty() ? nullptr : g_darks[0].hwnd;
    SendMessageW(g_host, WM_DISPLAYCHANGE, 32, 0);
    Check(!g_darks.empty() && g_darks[0].hwnd == black && IsWindowVisible(black), "a tela muda e nada muda de lugar: o preto e o mesmo");
    // Another size: the new black is on the screen before the old one goes.
    std::atomic<int> looks{0}, lit{0};
    std::atomic<bool> look{true};
    const HANDLE eye = LvThread(L"olho", [&] { while (look) { looks++; lit += pixel(100, 75) != 0; Sleep(1); } });
    Sleep(50);
    for (int wide : {260, 200, 260, 200}) {
        g_fakeScreen.right = wide;
        SendMessageW(g_host, WM_DISPLAYCHANGE, 32, 0);
        run(150);
    }
    look = false;
    WaitForSingleObject(eye, 1000);
    printf("     %d olhadas, %d com luz\n", int(looks), int(lit));
    Check(looks > 50 && !lit && g_darks[0].hwnd != black, "outro tamanho de tela: sem clarao na troca");
    const int during = DriverThreads();
    Light(false);
    run(1500);
    const int left = DriverThreads();
    printf("     linhas do driver: %d no escuro, %d depois de acender\n", during, left);
    Check(left == 0, "nenhuma placa fica para tras");
    // Stopped in the dark (a crash, the power button): the next start gives the brightness back.
    g_values[L"brightness0"] = 55; g_vcp[0x10] = 0;
    MonitorBack();
    Check(g_vcp[0x10] == 55 && g_vcp[0xD6] == 1 && g_values[L"brightness0"] == -1, "queda no escuro: o brilho volta ao abrir");
    // A monitor that has just come back ignores the first commands.
    g_values[L"brightness0"] = 45; g_vcp[0x10] = 0; g_deaf = 5;
    if (HANDLE t = Monitor(false)) CloseHandle(t);
    run(600);
    Check(g_vcp[0x10] == 0 && g_values[L"brightness0"] == 45, "monitor surdo: o valor continua guardado");
    run(1500);
    Check(g_vcp[0x10] == 45 && g_values[L"brightness0"] == -1, "e o brilho volta quando ele responde");
    printf("%d ruins\n", g_bad);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_bad);
}
'''
FAKE = r'''
std::map<int, DWORD> g_vcp{{0x10, 70}, {0xD6, 1}};
std::atomic<int> g_deaf{0};
RECT g_fakeScreen{0, 0, 200, 150};
BOOL TestVcp(HANDLE, BYTE code, DWORD value) { if (g_deaf > 0) { g_deaf--; return FALSE; } g_vcp[code] = value; return TRUE; }
BOOL TestVcpRead(HANDLE, BYTE code, MC_VCP_CODE_TYPE*, DWORD* now, DWORD* most) { *now = g_vcp[code]; *most = 100; return TRUE; }
BOOL TestCount(HMONITOR, DWORD* n) { *n = 1; return TRUE; }
BOOL TestGet(HMONITOR, DWORD, PHYSICAL_MONITOR* p) { p->hPhysicalMonitor = nullptr; return TRUE; }
BOOL TestCursor(int, int) { return TRUE; }
'''


def escuro(text):
    """O mod com o monitor, o ponteiro e o tamanho da tela trocados."""
    for old, new in (('SetVCPFeature(', 'TestVcp('), ('GetVCPFeatureAndVCPFeatureReply(', 'TestVcpRead('), ('SetCursorPos(', 'TestCursor('),
                     ('GetNumberOfPhysicalMonitorsFromHMONITOR(', 'TestCount('), ('GetPhysicalMonitorsFromHMONITOR(', 'TestGet('),
                     ('    return all;\n}\n\n// Every monitor', '    all.resize(1);\n    all[0].r = g_fakeScreen;\n    return all;\n}\n\n// Every monitor'),
                     ('SetWindowDisplayAffinity(d.hwnd, WDA_EXCLUDEFROMCAPTURE);', ''),
                     # Sem vidro ao vivo: este programa não tem o primeiro plano nem a exceção do windhawk.exe, cada quadro do
                     # vidro levaria 33 ms, e a fila cheia atrasava os timers (o painel parecia travado, 23/12).
                     ('if ((kLvCaptureWithFrame ? g_borderless < 2 : g_borderless != 2) ||', 'if (true ||'),
                     ('enum class Role {', FAKE + 'enum class Role {')):
        assert old in text, old
        text = text.replace(old, new)
    return text


def main():
    text = open(MOD, encoding='utf-8').read()
    global TEMP
    source, mod, dark = SOURCE, MOD, 'escuro' in sys.argv
    if dark:
        import tela
        tela.acordar()
        TEMP += '-escuro'
        mod = TEMP + '-mod.cpp'
        open(mod, 'w', encoding='utf-8').write(escuro(text))
        source = SOURCE[:SOURCE.index('// Another program that plays')] + DARK
    options = re.search(r'^// @compilerOptions\s+(.*?)\s*$', text, re.M)[1].split()
    open(TEMP + '.cpp', 'w', encoding='utf-8').write(source.replace('@MOD@', mod.replace('\\', '/')))
    subprocess.run([WH + r'\Compiler\bin\clang++.exe', '-std=c++23', '-O1', '-static', '-DUNICODE', '-D_UNICODE',
                    '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00', '-DNTDDI_VERSION=0x0A000008', '-D__USE_MINGW_ANSI_STDIO=0',
                    '-I', 'include', '-target', 'i686-w64-mingw32', TEMP + '.cpp', '-o', TEMP + '.exe'] + options,
                   cwd=WH + r'\Compiler', check=True)
    code = subprocess.run([TEMP + '.exe'], timeout=60).returncode
    print('apagar a tela →' if dark else 'limite de volume →', 'OK' if code == 0 else 'havia som tocando' if code == 77 else f'RUIM ({code})')
    return code


if __name__ == '__main__':
    sys.exit(main())
