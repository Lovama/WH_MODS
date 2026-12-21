// Testa a peça do vidro ao vivo (shared/lv-vidro.h) fora dos mods: um cartão igual ao deles (janela excluída da
// captura, fundo borrado pelo D2D) e coisas se mexendo na tela em volta dele.
//
// Cada cena diz quantas vezes por segundo o cartão redesenhou o vidro. O certo: 0 com a tela parada, 180 com
// algo se mexendo atrás, 0 com algo se mexendo longe, 0 quando só o próprio cartão muda. E a última cena confere
// a cor: uma mudança única, inteira embaixo do cartão, tem de aparecer no vidro.
//
// Uso: tools/test/build.sh vidro && tools/test/bin/vidro.exe [segundos por cena] [frente]
// `frente`: o driver da NVIDIA segura em 30 quadros/s o que um processo sem o primeiro plano desenha; assim o
// teste toma o primeiro plano (só com o PC parado há 20 s) e devolve no fim. Sem isso, as cenas com movimento
// esperam 30. Com a tela apagada os números não valem (não há vblank): o programa avisa.
//
// tools/test/bin/vidro.exe tela: só com a tela JÁ apagada (o Windows apaga sozinho depois de uns minutos). A
// captura tem de parar; depois o teste mexe o mouse 1 px, a tela acende e a captura tem de voltar.
#include <windows.h>
#include <unknwn.h>
#include <inspectable.h>
#include <d3d11_1.h>
#include <dxgi1_2.h>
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

#define WH_MOD_ID L"teste-vidro"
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
constexpr wchar_t kLvGlassThread[] = L"VidroTeste";
constexpr wchar_t kLvGlassLog[] = L"captura falhou";
constexpr bool kLvCaptureWithFrame = false;
std::atomic<HWND> g_osdWnd{nullptr};

#include "../../../shared/lv-vidro.h"

constexpr int kW = 420, kH = 180;  // O cartão.
struct {
    HWND hwnd = nullptr;
    ComPtr<IDCompositionTarget> target;
    ComPtr<IDCompositionVisual2> root, back, bar;
    ComPtr<IDCompositionSurface> backSurface, barSurface;
    ComPtr<ID2D1Bitmap1> blurTarget;
    int draws = 0;
    double work = 0;  // Desenho + Commit, em ms.
    bool shown = true;
} g_card;

void RenderBack() {
    if (!g_cap.valid || !g_cap.lastBitmap) return;
    if (!g_card.blurTarget) g_card.blurTarget = TargetBitmap(kW, kH);
    RECT wr{};
    GetWindowRect(g_card.hwnd, &wr);
    const RECT& mon = g_cap.monRect;
    const float sigma = 40, pad = 3 * sigma;
    const float left = float(wr.left - mon.left), top = float(wr.top - mon.top);
    const D2D1_RECT_F crop = {std::max(0.0f, left - pad), std::max(0.0f, top - pad),
                              std::min(float(mon.right - mon.left), left + kW + pad),
                              std::min(float(mon.bottom - mon.top), top + kH + pad)};
    auto& dc = g_gfx.res;
    g_gfx.crop->SetInput(0, g_cap.lastBitmap.Get());
    g_gfx.crop->SetValue(D2D1_CROP_PROP_RECT, crop);
    LvGlassUse(g_card.hwnd, crop);
    g_gfx.blur->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, sigma);
    dc->SetTarget(g_card.blurTarget.Get());
    dc->BeginDraw();
    dc->SetTransform(D2D1::Matrix3x2F::Identity());
    dc->Clear(D2D1::ColorF(0x121212));
    dc->DrawImage(g_gfx.saturate.Get(), D2D1::Point2F(-left, -top));
    dc->EndDraw();
    dc->SetTarget(nullptr);
    g_gfx.crop->SetInput(0, nullptr);
    Present(g_card.backSurface.Get(), g_card.blurTarget.Get());
    g_card.draws++;
}

// A cor no meio do vidro (0xRRGGBB).
UINT32 CenterColor() {
    ComPtr<ID2D1Bitmap1> cpu;
    D2D1_BITMAP_PROPERTIES1 props = D2D1::BitmapProperties1(
        D2D1_BITMAP_OPTIONS_CPU_READ | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    if (!g_card.blurTarget || FAILED(g_gfx.res->CreateBitmap({1, 1}, nullptr, 0, props, &cpu))) return 0;
    const D2D1_POINT_2U at{0, 0};
    const D2D1_RECT_U from{kW / 2, kH / 2, kW / 2 + 1, kH / 2 + 1};
    cpu->CopyFromBitmap(&at, g_card.blurTarget.Get(), &from);
    D2D1_MAPPED_RECT m{};
    if (FAILED(cpu->Map(D2D1_MAP_OPTIONS_READ, &m))) return 0;
    const UINT32 c = UINT32(m.bits[2]) << 16 | UINT32(m.bits[1]) << 8 | m.bits[0];
    cpu->Unmap();
    return c;
}

LRESULT CALLBACK CardProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_LV_FRAME) {
        if (!LvGlassFrame(wp, g_card.shown)) return 0;
        const double t0 = NowMs();
        RenderBack();
        g_gfx.dcomp->Commit();
        g_card.work += NowMs() - t0;
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

void Pump(double ms) {
    const double end = NowMs() + ms;
    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        const double left = end - NowMs();
        if (left <= 0) return;
        MsgWaitForMultipleObjectsEx(0, nullptr, DWORD(left) + 1, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
    }
}

// Uma janela comum de uma cor só, numa linha própria. `moving`: o DWM desliza um quadrado dentro dela a cada vsync.
struct Prop {
    std::thread thread;
    std::atomic<HWND> hwnd{nullptr};
    std::atomic<bool> stop{false};
    std::atomic<bool> failed{false};

    Prop(int x, int y, int w, int h, UINT32 rgb, bool moving) {
        thread = std::thread([=, this] {
          try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            HWND win = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT |
                                           WS_EX_TOPMOST,
                                       L"LvVidroProp", L"", WS_POPUP, x, y, w, h, nullptr, nullptr,
                                       GetModuleHandleW(nullptr), nullptr);
            ComPtr<ID3D11Device> d3d;
            ComPtr<ID3D11DeviceContext> ctx;
            D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                              D3D11_SDK_VERSION, &d3d, nullptr, &ctx);
            ComPtr<IDXGIDevice> dxgi;
            d3d.As(&dxgi);
            ComPtr<IDCompositionDevice> dcomp;
            DCompositionCreateDevice(dxgi.Get(), IID_PPV_ARGS(&dcomp));
            ComPtr<IDCompositionTarget> target;
            dcomp->CreateTargetForHwnd(win, TRUE, &target);
            auto fill = [&](int fw, int fh, UINT32 c) {
                ComPtr<IDCompositionSurface> s;
                dcomp->CreateSurface(fw, fh, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_IGNORE, &s);
                ComPtr<ID3D11Texture2D> tex;
                POINT off{};
                if (s && SUCCEEDED(s->BeginDraw(nullptr, IID_PPV_ARGS(&tex), &off))) {
                    ComPtr<ID3D11DeviceContext1> ctx1;
                    ctx.As(&ctx1);
                    ComPtr<ID3D11RenderTargetView> rtv;
                    d3d->CreateRenderTargetView(tex.Get(), nullptr, &rtv);
                    const float color[4]{((c >> 16) & 0xFF) / 255.0f, ((c >> 8) & 0xFF) / 255.0f, (c & 0xFF) / 255.0f, 1};
                    const D3D11_RECT area{off.x, off.y, off.x + fw, off.y + fh};
                    if (ctx1 && rtv) ctx1->ClearView(rtv.Get(), color, &area, 1);
                    s->EndDraw();
                }
                ComPtr<IDCompositionVisual> v;
                dcomp->CreateVisual(&v);
                v->SetContent(s.Get());
                return v;
            };
            auto root = fill(w, h, rgb);
            ComPtr<IDCompositionVisual> dot;
            if (moving) {
                dot = fill(24, h, 0xE0E0E0);
                ComPtr<IDCompositionAnimation> a;
                dcomp->CreateAnimation(&a);
                const float half = (w - 24) / 2.0f;
                a->AddSinusoidal(0.0, half, half, 2.0f, 0.0f);  // Rápido: quase parado (quadros iguais) só nas pontas.
                dot->SetOffsetX(a.Get());
                root->AddVisual(dot.Get(), TRUE, nullptr);
            }
            target->SetRoot(root.Get());
            dcomp->Commit();
            ShowWindow(win, SW_SHOWNOACTIVATE);
            hwnd = win;
            while (!stop) {
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
                MsgWaitForMultipleObjectsEx(0, nullptr, 20, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
            }
            DestroyWindow(win);
            winrt::uninit_apartment();
          } catch (...) {
            failed = true;
          }
        });
        while (!hwnd && !failed) Sleep(2);
    }
    ~Prop() {
        stop = true;
        thread.join();
    }
};

// Quadros por segundo do compositor.
double ComposedRate(double ms) {
    DWM_TIMING_INFO a{}, b{};
    a.cbSize = b.cbSize = sizeof(a);
    DwmGetCompositionTimingInfo(nullptr, &a);
    const double t0 = NowMs();
    Pump(ms);
    DwmGetCompositionTimingInfo(nullptr, &b);
    return double(b.cFrame - a.cFrame) * 1000 / (NowMs() - t0);
}

int TestScreenOff(HWND hwnd, int x, int y) {
    Prop near_(x - 100, y + 40, kW + 200, 40, 0x402010, true);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    Pump(1000);
    if (!g_lvScreenOff) return printf("a tela está ligada: espere o Windows apagar\n"), 2;
    int bad = 0;
    g_card.draws = 0;
    const double off = ComposedRate(3000);
    bool ok = !g_cap.running && !g_card.draws;
    bad += !ok;
    printf("%-4s tela apagada: captura %s, %d desenhos, compositor a %.0f quadros/s\n", ok ? "ok" : "RUIM",
           g_cap.running ? "LIGADA" : "parada", g_card.draws, off);
    StopCapture();
    StartCapture(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST));
    Pump(500);
    ok = !g_cap.running;
    bad += !ok;
    printf("%-4s um cartão que abre com a tela apagada espera ela acender\n", ok ? "ok" : "RUIM");
    for (LONG dx : {1, -1}) {
        INPUT move{};
        move.type = INPUT_MOUSE;
        move.mi.dx = dx;
        move.mi.dwFlags = MOUSEEVENTF_MOVE;
        SendInput(1, &move, sizeof(move));
        Pump(50);
    }
    for (int i = 0; i < 100 && g_lvScreenOff; i++) Pump(100);
    Pump(1500);
    g_card.draws = 0;
    const double on = ComposedRate(2000);
    ok = !g_lvScreenOff && g_cap.running && g_card.draws > 40;
    bad += !ok;
    printf("%-4s tela %s: captura %s, %.0f desenhos/s, compositor a %.0f quadros/s\n", ok ? "ok" : "RUIM",
           g_lvScreenOff ? "ainda APAGADA" : "acesa", g_cap.running ? "ligada" : "PARADA", g_card.draws / 2.0, on);
    g_osdWnd = nullptr;
    StopCapture();
    LvGlassJoinAccess();
    printf("%s\n", bad ? "RUIM" : "OK");
    return bad ? 1 : 0;
}

int wmain(int argc, wchar_t** argv) {
    SetConsoleOutputCP(CP_UTF8);
    setvbuf(stdout, nullptr, _IONBF, 0);
    const double seconds = argc > 1 ? _wtof(argv[1]) : 2;
    const int X = 700, Y = 420;
    const bool front = argc > 2 && !wcscmp(argv[2], L"frente");
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    winrt::init_apartment(winrt::apartment_type::single_threaded);
    WNDCLASSW wc{};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpfnWndProc = DefWindowProcW;
    wc.lpszClassName = L"LvVidroProp";
    RegisterClassW(&wc);
    wc.lpfnWndProc = CardProc;
    wc.lpszClassName = L"LvVidroCard";
    RegisterClassW(&wc);
    HWND previous = GetForegroundWindow(), mine = nullptr;
    if (front) {
        LASTINPUTINFO idle{sizeof(idle)};
        GetLastInputInfo(&idle);
        if (GetTickCount() - idle.dwTime < 20000) return printf("alguém está usando o PC: sem o primeiro plano\n"), 2;
        mine = CreateWindowExW(WS_EX_TOOLWINDOW, L"LvVidroProp", L"", WS_POPUP | WS_VISIBLE, 0, 0, 1, 1, nullptr, nullptr,
                               wc.hInstance, nullptr);
        INPUT none{};
        none.type = INPUT_MOUSE;
        SendInput(1, &none, sizeof(none));
        SetForegroundWindow(mine);
        printf("primeiro plano: %s\n", GetForegroundWindow() == mine ? "sim" : "recusado");
    }
    RequestBorderless();
    for (int i = 0; i < 100 && g_borderless < 2; i++) Sleep(20);
    if (!EnsureGfx() || g_borderless != 2) return printf("sem vidro (gfx %d, sem borda %d)\n", g_gfx.ok, g_borderless.load()), 1;
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT | WS_EX_LAYERED |
                                    WS_EX_NOREDIRECTIONBITMAP,
                                L"LvVidroCard", L"", WS_POPUP, X, Y, kW, kH, nullptr, nullptr, wc.hInstance, nullptr);
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    g_card.hwnd = hwnd;
    g_gfx.dcomp->CreateTargetForHwnd(hwnd, TRUE, &g_card.target);
    g_gfx.dcomp->CreateVisual(&g_card.root);
    g_gfx.dcomp->CreateVisual(&g_card.back);
    g_gfx.dcomp->CreateVisual(&g_card.bar);
    g_gfx.dcomp->CreateSurface(kW, kH, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &g_card.backSurface);
    g_gfx.dcomp->CreateSurface(40, 8, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_PREMULTIPLIED, &g_card.barSurface);
    auto dot = TargetBitmap(40, 8);
    g_gfx.res->SetTarget(dot.Get());
    g_gfx.res->BeginDraw();
    g_gfx.res->Clear(D2D1::ColorF(0x9B5DE5));
    g_gfx.res->EndDraw();
    g_gfx.res->SetTarget(nullptr);
    Present(g_card.barSurface.Get(), dot.Get());
    g_card.back->SetContent(g_card.backSurface.Get());
    g_card.bar->SetContent(g_card.barSurface.Get());
    g_card.bar->SetOffsetY(float(kH - 20));
    g_card.root->AddVisual(g_card.back.Get(), TRUE, nullptr);
    g_card.root->AddVisual(g_card.bar.Get(), TRUE, g_card.back.Get());
    g_card.target->SetRoot(g_card.root.Get());
    g_osdWnd = hwnd;
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    const HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    // Um pano de fundo parado: o que o dono tiver na tela (o fundo animado, uma janela piscando) não entra na conta.
    Prop stage(X - 140, Y - 140, kW + 280, kH + 280, 0x203040, false);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    if (!StartCapture(mon)) return printf("a captura não abriu\n"), 1;
    if (argc > 1 && !wcscmp(argv[1], L"tela")) return TestScreenOff(hwnd, X, Y);
    Pump(700);
    if (g_lvScreenOff) printf("AVISO: a tela está apagada; estes números não valem.\n");
    int bad = 0;
    auto cpuMs = [] {
        FILETIME c, e, k, u;
        GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u);
        return (k.dwLowDateTime + u.dwLowDateTime + 4294967296.0 * (k.dwHighDateTime + u.dwHighDateTime)) / 10000.0;
    };
    auto scene = [&](const char* name, double min, double max) {
        Pump(250);
        g_card.draws = 0;
        g_card.work = 0;
        const double t0 = NowMs(), cpu0 = cpuMs();
        Pump(seconds * 1000);
        const double took = NowMs() - t0, rate = g_card.draws * 1000.0 / took;
        const bool ok = rate >= min && rate <= max;
        bad += !ok;
        printf("%-4s %-40s %6.1f desenhos/s, %.2f ms cada, CPU %.1f%% de um núcleo\n", ok ? "ok" : "RUIM", name, rate,
               g_card.draws ? g_card.work / g_card.draws : 0.0, 100 * (cpuMs() - cpu0) / took);
    };
    const double least = front ? 170 : 28;
    scene("tela parada", 0, 1);
    {
        ComPtr<IDCompositionAnimation> a;
        g_gfx.dcomp->CreateAnimation(&a);
        a->AddSinusoidal(0.0, 180, 180, 0.5f, 0.0f);
        g_card.bar->SetOffsetX(a.Get());
        g_gfx.dcomp->Commit();
        scene("só o próprio cartão se mexe", 0, 1);
        g_card.bar->SetOffsetX(0.0f);
        g_gfx.dcomp->Commit();
    }
    {
        Prop far_(X - 60, Y > 400 ? 40 : Y + kH + 300, 300, 40, 0x402010, true);
        scene("algo se mexe longe", 0, 1);
    }
    {
        Prop near_(X - 100, Y + 40, kW + 200, 40, 0x402010, true);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        scene("algo se mexe atrás e dos lados", least, 190);
    }
    {
        Prop under(X + 60, Y + 40, 260, 60, 0x402010, true);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        scene("algo se mexe só embaixo do cartão", least, 190);
    }
    {
        g_card.shown = false;
        Prop near_(X - 100, Y + 40, kW + 200, 40, 0x402010, true);
        scene("cartão escondido, algo se mexe atrás", 0, 1);
        g_card.shown = true;
        RenderBack();
        g_gfx.dcomp->Commit();
    }
    Pump(300);
    const UINT32 before = CenterColor();
    {
        Prop once(X + 10, Y + 10, kW - 20, kH - 20, 0xC02020, false);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        Pump(300);
        const UINT32 during = CenterColor();
        const bool ok = ((during >> 16) & 0xFF) > ((before >> 16) & 0xFF) + 60;
        bad += !ok;
        printf("%-4s uma mudança única embaixo do cartão aparece        #%06X -> #%06X\n", ok ? "ok" : "RUIM", before, during);
    }
    Pump(300);
    const UINT32 after = CenterColor();
    const bool back = after == before;
    bad += !back;
    printf("%-4s e some quando ela some                             #%06X\n", back ? "ok" : "RUIM", after);
    g_osdWnd = nullptr;
    StopCapture();
    DestroyWindow(hwnd);
    if (mine) {
        SetForegroundWindow(previous);
        DestroyWindow(mine);
    }
    LvGlassJoinAccess();
    printf("%s\n", bad ? "RUIM" : "OK");
    return bad ? 1 : 0;
}
