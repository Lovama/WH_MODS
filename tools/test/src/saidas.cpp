// Em qual saída de som um programa toca? Vigia todas as saídas ativas ao mesmo tempo (o medidor de volume de cada
// sessão, sem gravar nada) e a troca da saída padrão.
//   saidas.exe <segundos> <janela|pid>     janela: a classe da janela do programa (LvBattleSound); 0: só as saídas
// Primeiro as saídas (* = a padrão). Depois, uma linha por acontecimento, com os ms desde o começo.
#include <windows.h>
#include <audiopolicy.h>
#include <functiondiscoverykeys_devpkey.h>
#include <mmdeviceapi.h>
#include <wrl/client.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;

static const GUID kMeter{0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};
struct Meter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float* peak) = 0;
};
static const PROPERTYKEY kName{{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

struct Out {
    std::wstring id, name;
    ComPtr<IAudioSessionManager2> manager;
    double start = -1, last = -1;
    float top = 0;
    int plays = 0;
};

static std::wstring DefaultId(IMMDeviceEnumerator* all) {
    ComPtr<IMMDevice> d;
    wchar_t* id = nullptr;
    if (FAILED(all->GetDefaultAudioEndpoint(eRender, eConsole, &d)) || FAILED(d->GetId(&id))) return L"";
    std::wstring s = id;
    CoTaskMemFree(id);
    return s;
}

static void Refresh(IMMDeviceEnumerator* all, std::vector<Out>& outs) {
    ComPtr<IMMDeviceCollection> list;
    UINT n = 0;
    if (FAILED(all->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &list))) return;
    list->GetCount(&n);
    for (UINT i = 0; i < n; i++) {
        ComPtr<IMMDevice> d;
        ComPtr<IPropertyStore> props;
        wchar_t* id = nullptr;
        if (FAILED(list->Item(i, &d)) || FAILED(d->GetId(&id))) continue;
        Out o;
        o.id = id;
        CoTaskMemFree(id);
        if (std::any_of(outs.begin(), outs.end(), [&](const Out& x) { return x.id == o.id; })) continue;
        PROPVARIANT v{};
        if (SUCCEEDED(d->OpenPropertyStore(STGM_READ, &props)) && SUCCEEDED(props->GetValue(kName, &v)) && v.vt == VT_LPWSTR) o.name = v.pwszVal;
        PropVariantClear(&v);
        d->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(o.manager.GetAddressOf()));
        outs.push_back(o);
    }
}

static float PeakOf(IAudioSessionManager2* manager, DWORD pid) {
    ComPtr<IAudioSessionEnumerator> all;
    int count = 0;
    float best = 0;
    if (!manager || FAILED(manager->GetSessionEnumerator(&all)) || FAILED(all->GetCount(&count))) return 0;
    for (int i = 0; i < count; i++) {
        ComPtr<IAudioSessionControl> one;
        ComPtr<IAudioSessionControl2> two;
        ComPtr<Meter> meter;
        DWORD owner = 0;
        float peak = 0;
        if (SUCCEEDED(all->GetSession(i, &one)) && SUCCEEDED(one.As(&two)) && SUCCEEDED(two->GetProcessId(&owner)) && owner == pid &&
            SUCCEEDED(one->QueryInterface(kMeter, reinterpret_cast<void**>(meter.GetAddressOf()))) && SUCCEEDED(meter->GetPeakValue(&peak)))
            best = std::max(best, peak);
    }
    return best;
}

int wmain(int argc, wchar_t** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    SetConsoleOutputCP(CP_UTF8);
    const auto say = [](const std::wstring& s) {
        char out[1024];
        const int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), int(s.size()), out, sizeof(out), nullptr, nullptr);
        fwrite(out, 1, n, stdout);
        putchar('\n');
    };
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ComPtr<IMMDeviceEnumerator> all;
    CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&all));
    if (!all) return 2;
    const double seconds = argc > 1 ? _wtof(argv[1]) : 0;
    DWORD pid = argc > 2 ? wcstoul(argv[2], nullptr, 10) : 0;
    if (argc > 2 && !pid)
        if (HWND h = FindWindowW(argv[2], nullptr)) GetWindowThreadProcessId(h, &pid);
    std::vector<Out> outs;
    Refresh(all.Get(), outs);
    std::wstring now = DefaultId(all.Get());
    for (const Out& o : outs) say((o.id == now ? L"* " : L"  ") + o.name);
    LARGE_INTEGER freq, start, t;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    timeBeginPeriod(1);
    for (int turn = 1;; turn++) {
        QueryPerformanceCounter(&t);
        const double at = double(t.QuadPart - start.QuadPart) / freq.QuadPart;
        if (at > seconds) break;
        if (turn % 40 == 0) {
            Refresh(all.Get(), outs);
            if (const std::wstring id = DefaultId(all.Get()); id != now) {
                now = id;
                for (const Out& o : outs)
                    if (o.id == id) say(std::to_wstring(int(at * 1000)) + L" ms a padrão agora é " + o.name);
            }
        }
        for (Out& o : outs) {
            const float peak = pid ? PeakOf(o.manager.Get(), pid) : 0;
            if (peak > 0.002f) {
                if (o.last < 0 || at - o.last > 0.7) {
                    o.plays++;
                    say(std::to_wstring(int(at * 1000)) + L" ms começa a tocar em " + o.name);
                }
                o.last = at;
                o.top = std::max(o.top, peak);
            }
        }
        Sleep(5);
    }
    for (const Out& o : outs) {
        wchar_t line[512];
        swprintf(line, 512, L"total %ls: %d vez(es), pico %.3f", o.name.c_str(), o.plays, o.top);
        if (pid) say(line);
    }
    return 0;
}
