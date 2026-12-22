// As cores de uma foto da tela, com o HDR do monitor ligado: a captura de 8 bits do Windows contra a peça lv-hdr.
// Duas janelas pequenas, sem foco, por ~1 s: uma comum (tem de sair idêntica) e uma em HDR (não pode estourar para branco).
//   tools/test/build.sh cores && tools/test/bin/cores.exe     sai com 1 se algo ficou ruim
//   cores.exe mostra <s>    só mostra as janelas, para gravar por cima (captura.py)
#include <windows.h>
#include <unknwn.h>
#include <inspectable.h>
#include <d3d11_1.h>
#include <dxgi1_6.h>
#include <d2d1_1.h>
#include <d2d1_3.h>
#include <d2d1effects.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <wrl/client.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.Security.Authorization.AppCapabilityAccess.h>

#define WH_MOD_ID L"teste-cores"
#define Wh_Log(...) ((void)0)
#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif
using Microsoft::WRL::ComPtr;
namespace capture = winrt::Windows::Graphics::Capture;
namespace directx = winrt::Windows::Graphics::DirectX;
namespace direct3d11 = winrt::Windows::Graphics::DirectX::Direct3D11;
#include "../../../shared/lv-base.h"
constexpr UINT WM_LV_FRAME = WM_APP + 0x703;
constexpr wchar_t kLvGlassThread[] = L"CoresTeste";
constexpr wchar_t kLvGlassLog[] = L"captura";
constexpr bool kLvCaptureWithFrame = true;
std::atomic<HWND> g_osdWnd{nullptr};
#include "../../../shared/lv-vidro.h"
#include "../../../shared/lv-hdr.h"

constexpr int kPatch = 56, kX = 200, kY = 200;
const COLORREF kPlain[] = {RGB(0, 0, 0), RGB(16, 16, 16), RGB(32, 32, 32), RGB(64, 64, 64), RGB(128, 128, 128), RGB(192, 192, 192),
                           RGB(250, 250, 250), RGB(255, 255, 255), RGB(255, 0, 0), RGB(0, 255, 0), RGB(120, 60, 200)};
// Em múltiplos do branco comum.
const float kHdr[][3] = {{.1f, .1f, .1f}, {.5f, .5f, .5f}, {1, 1, 1}, {1.5f, 1.5f, 1.5f}, {2.5f, 2.5f, 2.5f}, {2.5f, 1, .2f}, {1.8f, 1.4f, 1.1f}, {.3f, 1.2f, 2.5f}};

LRESULT CALLBACK Proc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_PAINT && !GetWindowLongPtrW(h, GWLP_USERDATA)) {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        for (int i = 0; i < int(std::size(kPlain)); i++) {
            RECT r{i * kPatch, 0, (i + 1) * kPatch, 100};
            HBRUSH b = CreateSolidBrush(kPlain[i]);
            FillRect(dc, &r, b);
            DeleteObject(b);
        }
        EndPaint(h, &ps);
        return 0;
    }
    return DefWindowProcW(h, m, w, l);
}
void Pump(DWORD ms) {
    for (const DWORD t = GetTickCount(); GetTickCount() - t < ms;) {
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
        DwmFlush();
    }
}
HWND Window(int y, int count, bool hdr) {
    HWND h = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | (hdr ? WS_EX_NOREDIRECTIONBITMAP : 0), L"LvCores", L"", WS_POPUP,
                             kX, y, count * kPatch, 100, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    SetWindowLongPtrW(h, GWLP_USERDATA, hdr);
    return h;
}
int wmain(int argc, wchar_t** argv) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    WNDCLASSW wc{};
    wc.lpfnWndProc = Proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvCores";
    RegisterClassW(&wc);
    HWND plain = Window(kY, std::size(kPlain), false), hdr = Window(kY + 110, std::size(kHdr), true);
    float white = 1;
    const HMONITOR monitor = MonitorFromWindow(plain, MONITOR_DEFAULTTONEAREST);
    const bool on = LvHdrMonitor(monitor, &white);
    printf("monitor em HDR: %s, branco comum %.0f nits\n", on ? "sim" : "não", white * 80);
    ComPtr<ID3D11Device> d3d;
    ComPtr<ID3D11DeviceContext> ctx;
    D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, &d3d, nullptr, &ctx);
    ComPtr<IDXGIFactory2> factory;
    CreateDXGIFactory1(IID_PPV_ARGS(&factory));
    DXGI_SWAP_CHAIN_DESC1 sd{};
    sd.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = 2;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    ComPtr<IDXGISwapChain1> chain;
    ComPtr<IDXGISwapChain3> chain3;
    if (FAILED(factory->CreateSwapChainForHwnd(d3d.Get(), hdr, &sd, nullptr, nullptr, &chain))) return printf("sem swap chain\n"), 1;
    chain.As(&chain3);
    chain3->SetColorSpace1(DXGI_COLOR_SPACE_RGB_FULL_G10_NONE_P709);
    ComPtr<ID3D11Texture2D> back;
    chain->GetBuffer(0, IID_PPV_ARGS(&back));
    ComPtr<ID3D11RenderTargetView> rtv;
    d3d->CreateRenderTargetView(back.Get(), nullptr, &rtv);
    ComPtr<ID3D11DeviceContext1> ctx1;
    ctx.As(&ctx1);
    for (int i = 0; i < int(std::size(kHdr)); i++) {
        const float c[4] = {kHdr[i][0] * white, kHdr[i][1] * white, kHdr[i][2] * white, 1};
        const RECT r{i * kPatch, 0, (i + 1) * kPatch, 100};
        ctx1->ClearView(rtv.Get(), c, &r, 1);
    }
    chain->Present(1, 0);
    ShowWindow(plain, SW_SHOWNOACTIVATE);
    ShowWindow(hdr, SW_SHOWNOACTIVATE);
    if (argc > 2 && !wcscmp(argv[1], L"mostra")) return Pump(DWORD(_wtof(argv[2]) * 1000)), 0;
    Pump(400);
    if (!on) return printf("sem HDR não há o que conferir\n"), 0;
    int bad = 0;
    auto at = [&](const std::vector<BYTE>& p, int w, int x, int y) { return p.data() + (size_t(y) * w + x) * 4; };
    // Só a parte comum: idêntica. As duas juntas: a comum pode escurecer um pouco nos claros, a HDR não estoura.
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(monitor, &mi);
    const int width = int(std::size(kPlain)) * kPatch;
    std::vector<BYTE> pixels;
    const RECT one{kX - mi.rcMonitor.left, kY - mi.rcMonitor.top, kX - mi.rcMonitor.left + width, kY - mi.rcMonitor.top + 100};
    LvHdrShot(monitor, white, one, one, pixels);  // Aquece.
    LARGE_INTEGER f, t0, t1;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&t0);
    if (!LvHdrShot(monitor, white, one, one, pixels)) return printf("RUIM a foto falhou\n"), 1;
    QueryPerformanceCounter(&t1);
    int worst = 0;
    for (int i = 0; i < int(std::size(kPlain)); i++) {
        const BYTE* p = at(pixels, width, i * kPatch + 28, 50);
        worst = std::max({worst, std::abs(p[2] - GetRValue(kPlain[i])), std::abs(p[1] - GetGValue(kPlain[i])), std::abs(p[0] - GetBValue(kPlain[i]))});
    }
    bad += worst > 0;
    printf("%s janela comum: maior diferença %d (%.0f ms)\n", worst ? "RUIM" : "ok  ", worst, (t1.QuadPart - t0.QuadPart) * 1000.0 / f.QuadPart);
    const RECT both{one.left, one.top, one.right, one.bottom + 110};
    if (!LvHdrShot(monitor, white, both, both, pixels)) return printf("RUIM a foto falhou\n"), 1;
    printf("vezes o branco       8 bits cortado    lv-hdr\n");
    int clipped = 0;
    float before = -1;
    for (int i = 0; i < int(std::size(kHdr)); i++) {
        const BYTE* p = at(pixels, width, i * kPatch + 28, 160);
        auto srgb = [](float v) { v = std::min(v, 1.0f); return int(std::lround(255 * (v <= .0031308f ? v * 12.92f : 1.055f * std::pow(v, 1 / 2.4f) - .055f))); };
        printf("%.1f %.1f %.1f          %3d %3d %3d       %3d %3d %3d\n", kHdr[i][0], kHdr[i][1], kHdr[i][2], srgb(kHdr[i][0]), srgb(kHdr[i][1]),
               srgb(kHdr[i][2]), p[2], p[1], p[0]);
        if (i < 5) {  // Os cinzas: cada um mais claro que o anterior.
            clipped += p[1] <= before;
            before = p[1];
        }
    }
    bad += clipped > 0;
    printf("%s os tons acima do branco continuam separados\n", clipped ? "RUIM" : "ok  ");
    const BYTE* orange = at(pixels, width, 5 * kPatch + 28, 160);
    const bool hue = orange[2] - orange[1] > 60;
    bad += !hue;
    printf("%s o laranja HDR continua laranja\n", hue ? "ok  " : "RUIM");
    return bad > 0;
}
