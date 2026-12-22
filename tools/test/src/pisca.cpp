// Pisca o próprio botão na barra de tarefas, como o World of Tanks faz quando a partida vai começar, e escuta se o mod
// Som da partida tocou (o medidor de volume do processo dele, sem gravar nada).
//   pisca.exe <espera s> <pisca s> [<espera s> <pisca s> ...]
// A janela nasce minimizada e nunca toma a frente. Uma linha por vez: quanto depois do pisca o som começou, quanto
// durou e quantas vezes tocou. Copiar com o nome WorldOfTanks.exe para o mod reconhecer (tools/test/som.py faz isso).
#include <windows.h>
#include <audiopolicy.h>
#include <mmdeviceapi.h>
#include <wrl/client.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>

using Microsoft::WRL::ComPtr;

// Falta nos cabeçalhos do Windhawk (só o nome).
static const GUID kMeter{0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
struct Meter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMeteringChannelCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetChannelsPeakValues(UINT32 count, float* peaks) = 0;
    virtual HRESULT STDMETHODCALLTYPE QueryHardwareSupport(DWORD* mask) = 0;
};

static float PeakOf(IAudioSessionManager2* manager, DWORD pid) {
    ComPtr<IAudioSessionEnumerator> all;
    int count = 0;
    if (FAILED(manager->GetSessionEnumerator(&all)) || FAILED(all->GetCount(&count))) return 0;
    float best = 0;
    for (int i = 0; i < count; i++) {
        ComPtr<IAudioSessionControl> one;
        ComPtr<IAudioSessionControl2> two;
        ComPtr<Meter> meter;
        DWORD owner = 0;
        float peak = 0;
        if (SUCCEEDED(all->GetSession(i, &one)) && SUCCEEDED(one.As(&two)) && SUCCEEDED(two->GetProcessId(&owner)) &&
            owner == pid &&
            SUCCEEDED(one->QueryInterface(kMeter, reinterpret_cast<void**>(meter.GetAddressOf()))) && SUCCEEDED(meter->GetPeakValue(&peak))) {
            best = std::max(best, peak);
        }
    }
    return best;
}

int wmain(int argc, wchar_t** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ComPtr<IMMDeviceEnumerator> devices;
    ComPtr<IMMDevice> device;
    ComPtr<IAudioSessionManager2> manager;
    CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&devices));
    if (!devices || FAILED(devices->GetDefaultAudioEndpoint(eRender, eConsole, &device)) ||
        FAILED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr,
                                reinterpret_cast<void**>(manager.GetAddressOf())))) {
        puts("sem saida de som");
        return 2;
    }
    WNDCLASSW wc{};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvPiscaTeste";
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"LV teste: botao que pisca", WS_OVERLAPPEDWINDOW, 200, 200, 400,
                                200, nullptr, nullptr, wc.hInstance, nullptr);
    ShowWindow(hwnd, SW_SHOWMINNOACTIVE);
    const auto pump = [] {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
    };
    timeBeginPeriod(1);
    for (int i = 1; i + 1 < argc; i += 2) {
        for (const ULONGLONG end = GetTickCount64() + ULONGLONG(_wtof(argv[i]) * 1000); GetTickCount64() < end;) {
            pump();
            Sleep(10);
        }
        DWORD mod = 0;  // O processo do mod (o dono da janela escondida dele).
        if (HWND listener = FindWindowW(L"LvBattleSound", nullptr)) GetWindowThreadProcessId(listener, &mod);
        const double seconds = _wtof(argv[i + 1]);
        FLASHWINFO flash{sizeof(flash), hwnd, FLASHW_TRAY | FLASHW_TIMERNOFG, 0, 0};
        LARGE_INTEGER freq, start, now;
        QueryPerformanceFrequency(&freq);
        QueryPerformanceCounter(&start);
        FlashWindowEx(&flash);
        double first = -1, last = -1, quiet = -1, t = 0;
        int plays = 0;
        float top = 0;
        while (t < seconds + 3) {  // Três segundos a mais: o som termina depois do pisca.
            pump();
            if (t > seconds && flash.dwFlags) {
                flash.dwFlags = FLASHW_STOP;
                FlashWindowEx(&flash);
            }
            const float peak = mod ? PeakOf(manager.Get(), mod) : 0;
            QueryPerformanceCounter(&now);
            t = double(now.QuadPart - start.QuadPart) / freq.QuadPart;
            if (peak > 0.002f) {
                if (first < 0) first = t;
                if (last < 0 || t - last > 0.7) plays++;
                last = t;
                top = std::max(top, peak);
            }
            Sleep(3);
        }
        flash.dwFlags = FLASHW_STOP;
        FlashWindowEx(&flash);
        if (plays) printf("pisca %.1f s: tocou %d vez(es), %.0f ms depois, por %.2f s, pico %.3f\n", seconds, plays, first * 1000, last - first, top);
        else printf("pisca %.1f s: nao tocou%s\n", seconds, mod ? "" : " (o mod nao esta rodando)");
    }
    DestroyWindow(hwnd);
    return 0;
}
