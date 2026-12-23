// O serviço de captura do Windows (CaptureService) responde? Abre e fecha uma captura do monitor e diz quanto cada passo levou.
//   captura.exe            uma volta do monitor com "sem borda" (como os mods), uma sem, e uma de uma janela (como o Flip 3D)
//   captura.exe <voltas>   8 capturas de janela abrindo e fechando ao mesmo tempo, sem parar: procura a trava do serviço (P-071). Pode travá-lo!
// Um passo que passa de 3 s sai como PRESO: com o serviço travado, qualquer Close() numa linha de janela congela o programa.
#include <windows.h>
#include <io.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <inspectable.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

#include <atomic>
#include <cstdio>
#include <thread>
#include <vector>
namespace wgc = winrt::Windows::Graphics::Capture;
namespace dx = winrt::Windows::Graphics::DirectX;

struct ItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND, REFIID, void**) = 0;
    virtual HRESULT __stdcall CreateForMonitor(HMONITOR, REFIID, void**) = 0;
};
static constexpr GUID kInterop{0x3628E81B, 0x3CAC, 0x4C60, {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
static constexpr GUID kItem{0x79C3F95B, 0x31F7, 0x4EC2, {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};
extern "C" HRESULT __stdcall CreateDirect3D11DeviceFromDXGIDevice(IDXGIDevice*, ::IInspectable**);

struct Turn {
    std::atomic<const wchar_t*> step{L"começo"};
    std::atomic<ULONGLONG> since{GetTickCount64()};
    std::atomic<bool> done{false};
    bool quiet = false;
    void At(const wchar_t* next) {
        const ULONGLONG now = GetTickCount64();
        if (!quiet) wprintf(L"    %-22ls %5llu ms\n", step.load(), now - since.load());
        step = next;
        since = now;
    }
};

void Run(Turn* t, bool borderless, DWORD hold, HWND window) {
    try {
        t->At(L"dispositivo");
        winrt::com_ptr<ID3D11Device> d3d;
        D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION,
                          d3d.put(), nullptr, nullptr);
        winrt::com_ptr<::IInspectable> inspectable;
        winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(d3d.as<IDXGIDevice>().get(), inspectable.put()));
        t->At(window ? L"CreateForWindow" : L"CreateForMonitor");
        auto factory = winrt::get_activation_factory<wgc::GraphicsCaptureItem>();
        winrt::com_ptr<ItemInterop> interop;
        winrt::check_hresult(winrt::get_unknown(factory)->QueryInterface(kInterop, interop.put_void()));
        void* raw = nullptr;
        winrt::check_hresult(window ? interop->CreateForWindow(window, kItem, &raw)
                                    : interop->CreateForMonitor(MonitorFromPoint({}, MONITOR_DEFAULTTOPRIMARY), kItem, &raw));
        wgc::GraphicsCaptureItem item{raw, winrt::take_ownership_from_abi};
        t->At(L"CreateFreeThreaded");
        auto pool = wgc::Direct3D11CaptureFramePool::CreateFreeThreaded(inspectable.as<dx::Direct3D11::IDirect3DDevice>(),
                                                                       dx::DirectXPixelFormat::B8G8R8A8UIntNormalized, 2, item.Size());
        t->At(L"CreateCaptureSession");
        auto session = pool.CreateCaptureSession(item);
        if (borderless) {
            t->At(L"IsBorderRequired");
            try { session.IsBorderRequired(false); } catch (...) {}
        }
        t->At(L"StartCapture");
        session.StartCapture();
        t->At(L"primeiro quadro");
        for (int i = 0; i < 200 && !pool.TryGetNextFrame(); i++) Sleep(5);
        Sleep(hold);
        t->At(L"session.Close");
        session.Close();
        t->At(L"pool.Close");
        pool.Close();
        t->At(L"fim");
    } catch (const winrt::hresult_error& e) {
        wprintf(L"    %ls falhou: %08X\n", t->step.load(), unsigned(e.code()));
    }
    t->done = true;
}

bool Watch(std::vector<Turn*>& turns) {
    for (;;) {
        bool all = true;
        for (Turn* t : turns) {
            if (t->done) continue;
            all = false;
            if (GetTickCount64() - t->since > 3000) {
                wprintf(L"    PRESO em %ls: o serviço de captura do Windows não responde\n", t->step.load());
                return false;
            }
        }
        if (all) return true;
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
        MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
    }
}

HWND Window(int i) {
    HWND h = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, L"Static", L"lv-captura", WS_POPUP | WS_VISIBLE, 40 + i * 60, 40, 50, 50,
                             nullptr, nullptr, nullptr, nullptr);
    UpdateWindow(h);
    return h;
}

int wmain(int argc, wchar_t** argv) {
    SetConsoleOutputCP(CP_UTF8);
    setvbuf(stdout, nullptr, _IONBF, 0);
    _setmode(1, 0x40000);
    winrt::init_apartment();
    bool good = true;
    const int rounds = argc > 1 ? _wtoi(argv[1]) : 0;
    if (!rounds) {
        for (int kind = 0; kind < 3; kind++) {
            static const wchar_t* const kNames[] = {L"  monitor, sem borda:\n", L"  monitor, com borda:\n", L"  janela, sem borda:\n"};
            wprintf(kNames[kind]);
            auto* t = new Turn;
            std::thread(Run, t, kind != 1, 100, kind == 2 ? Window(0) : nullptr).detach();
            std::vector<Turn*> one{t};
            good &= Watch(one);
        }
    } else {
        HWND windows[8];
        for (int j = 0; j < 8; j++) windows[j] = Window(j);
        for (int i = 0; good && i < rounds; i++) {
            std::vector<Turn*> turns;
            for (int j = 0; j < 8; j++) {
                turns.push_back(new Turn);
                turns.back()->quiet = true;
                std::thread(Run, turns.back(), true, DWORD(j * 7 + i % 50), windows[j]).detach();
            }
            good = Watch(turns);
            if (!good || i % 20 == 19) wprintf(L"  volta %d\n", i + 1);
        }
    }
    wprintf(good ? L"→ OK\n" : L"→ RUIM\n");
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), good ? 0 : 1);  // Uma linha presa no serviço não deixaria sair.
}
