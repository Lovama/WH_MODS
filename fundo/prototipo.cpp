// lv-fundo: protótipo de ritmo (passo 1). Prova que um processo à parte, com a janela atrás dos ícones e
// SEM o primeiro plano, consegue entregar 180 quadros/s ao DWM.
//
//   prototipo.exe [--modo hwnd|dcomp] [--ritmo relogio|vsync] [--segundos N] [--semeco] [--topo]
//
// Janela: filha do Progman (Windows 11 24H2+: o WorkerW do papel de parede é filho do Progman, abaixo do
// SHELLDLL_DefView), posta logo abaixo do DefView: os ícones por cima, o papel de parede estático embaixo.
// Desenho: D3D11, triângulo girando pelo tempo do quadro + um quadradinho no centro que muda de cinza a cada
// quadro (para a medida pela Duplicação da Área de Trabalho ver cada quadro novo).
// Medida própria no fim (%TEMP%\lv-fundo-proto.log e stdout): intervalos, piores, e as estatísticas do DXGI
// (quantos presents chegaram à tela).
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <d3d11_1.h>
#include <d3dcompiler.h>
#include <dcomp.h>
#include <dwmapi.h>
#include <dxgi1_3.h>
#include <cmath>
#include <cstdio>
#include <cwchar>
#include <vector>
#include <algorithm>

template <class T> struct Ptr {
    T* p = nullptr;
    ~Ptr() { if (p) p->Release(); }
    T** operator&() { return &p; }
    T* operator->() { return p; }
    operator T*() { return p; }
};

static FILE* g_log;
static void Log(const wchar_t* fmt, ...) {
    va_list a;
    va_start(a, fmt);
    wchar_t buf[1024];
    vswprintf(buf, 1024, fmt, a);
    va_end(a);
    fwprintf(stdout, L"%ls\n", buf);
    fflush(stdout);
    if (g_log) {
        fwprintf(g_log, L"%ls\n", buf);
        fflush(g_log);
    }
}

static double NowMs() {
    static LARGE_INTEGER f = [] { LARGE_INTEGER x; QueryPerformanceFrequency(&x); return x; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return c.QuadPart * 1000.0 / f.QuadPart;
}

static const char kShader[] = R"(
cbuffer C : register(b0) { float2 res; float ang; float frame; float2 off; float2 pad; };
float4 vs(uint id : SV_VertexID) : SV_Position {
    float2 p = float2((id << 1) & 2, id & 2);
    return float4(p * float2(2, -2) + float2(-1, 1), 0, 1);
}
float4 ps(float4 pos : SV_Position) : SV_Target {
    pos.xy -= off;
    float2 uv = (pos.xy - 0.5 * res) / res.y;
    float c = cos(ang), s = sin(ang);
    float2 p = float2(c * uv.x - s * uv.y, s * uv.x + c * uv.y);
    const float k = 1.7320508;
    float r = 0.16;
    p.x = abs(p.x) - r;
    p.y = p.y + r / k;
    if (p.x + k * p.y > 0.0) p = float2(p.x - k * p.y, -k * p.x - p.y) / 2.0;
    p.x -= clamp(p.x, -2.0 * r, 0.0);
    float d = -length(p) * sign(p.y);
    float edge = exp(-abs(d) * 220.0);
    float glow = exp(-max(d, 0.0) * 14.0) * 0.22;
    float3 bg = float3(0.018, 0.022, 0.032) * (1.0 - 0.5 * length(uv));
    float3 col = bg + float3(0.55, 0.72, 1.0) * (edge + glow) + (d < 0 ? 0.04 : 0.0);
    // Marcador de medida: um quadrado de 24 px no centro, cinza que muda a cada quadro.
    float2 q = abs(pos.xy - 0.5 * res);
    if (max(q.x, q.y) < 12.0) col = (fmod(frame, 32.0) * 6.0 + 40.0) / 255.0;
    return float4(col, 1);
}
)";

struct Cb {
    float res[2];
    float ang;
    float frame;
    float off[2];
    float pad[2];
};

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_CLOSE) {
        DestroyWindow(h);
        return 0;
    }
    if (m == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    return DefWindowProcW(h, m, w, l);
}

int wmain(int argc, wchar_t** argv) {
    bool dcompMode = false, surfaceMode = false, clockPacing = true, noEco = false, top = false, warp = false, clockOnly = false;
    double seconds = 6;
    int gpuPrio = 0, kmtPrio = -1;
    bool hybrid = false, sequential = false, front = false;
    int buffers = 2, latency = 1, topW = 400, topH = 400;
    for (int i = 1; i < argc; i++) {
        if (!wcscmp(argv[i], L"--modo") && i + 1 < argc) {
            i++;
            dcompMode = !wcscmp(argv[i], L"dcomp") || !wcscmp(argv[i], L"superficie");
            surfaceMode = !wcscmp(argv[i], L"superficie");
        }
        else if (!wcscmp(argv[i], L"--ritmo") && i + 1 < argc) clockPacing = !wcscmp(argv[++i], L"relogio");
        else if (!wcscmp(argv[i], L"--segundos") && i + 1 < argc) seconds = _wtof(argv[++i]);
        else if (!wcscmp(argv[i], L"--semeco")) noEco = true;
        else if (!wcscmp(argv[i], L"--topo")) top = true;
        else if (!wcscmp(argv[i], L"--warp")) warp = true;
        else if (!wcscmp(argv[i], L"--hibrido")) hybrid = true;
        else if (!wcscmp(argv[i], L"--sequencial")) sequential = true;
        else if (!wcscmp(argv[i], L"--frente")) front = true;
        else if (!wcscmp(argv[i], L"--tamanho") && i + 1 < argc) swscanf(argv[++i], L"%dx%d", &topW, &topH);
        else if (!wcscmp(argv[i], L"--buffers") && i + 1 < argc) buffers = _wtoi(argv[++i]);
        else if (!wcscmp(argv[i], L"--latencia") && i + 1 < argc) latency = _wtoi(argv[++i]);
        else if (!wcscmp(argv[i], L"--gpuprio") && i + 1 < argc) gpuPrio = _wtoi(argv[++i]);
        else if (!wcscmp(argv[i], L"--kmtprio") && i + 1 < argc) kmtPrio = _wtoi(argv[++i]);
        else if (!wcscmp(argv[i], L"--alta")) SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);
        else if (!wcscmp(argv[i], L"--sorelogio")) clockOnly = true;
    }
    wchar_t path[MAX_PATH];
    GetTempPathW(MAX_PATH, path);
    wcscat(path, L"lv-fundo-proto.log");
    g_log = _wfopen(path, L"a, ccs=UTF-8");
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (noEco) {
        PROCESS_POWER_THROTTLING_STATE st{PROCESS_POWER_THROTTLING_CURRENT_VERSION,
                                          PROCESS_POWER_THROTTLING_EXECUTION_SPEED |
                                              PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION,
                                          0};
        SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &st, sizeof(st));
    }

    HWND progman = FindWindowW(L"Progman", nullptr);
    if (!progman) {
        Log(L"sem Progman");
        return 1;
    }
    // Garante o WorkerW (no 24H2+ ele já nasce filho do Progman; a mensagem não faz mal).
    DWORD_PTR res = 0;
    SendMessageTimeoutW(progman, 0x052C, 0xD, 0x1, SMTO_NORMAL, 1000, &res);
    HWND defView = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
    RECT pr;
    GetClientRect(progman, &pr);
    int w = pr.right - pr.left, h = pr.bottom - pr.top;

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvFundo";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);
    HWND hwnd = CreateWindowExW(WS_EX_NOACTIVATE | (dcompMode ? WS_EX_NOREDIRECTIONBITMAP : 0), L"LvFundo",
                                L"lv-fundo", WS_POPUP, 0, 0, w, h, nullptr, nullptr, wc.hInstance, nullptr);
    if (!top) {
        if (!defView) {
            Log(L"sem SHELLDLL_DefView no Progman (Windows antigo?): parando");
            return 1;
        }
        SetWindowLongPtrW(hwnd, GWL_STYLE, WS_CHILD | WS_CLIPSIBLINGS | WS_DISABLED);
        SetParent(hwnd, progman);
        // Logo abaixo do DefView: entre os ícones e o WorkerW.
        SetWindowPos(hwnd, defView, 0, 0, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
    } else {
        SetWindowPos(hwnd, HWND_TOPMOST, (w - topW) / 2, (h - topH) / 2, topW, topH, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        if (front) {
            // Só para medir: pega o primeiro plano (o Alt simulado libera o SetForegroundWindow).
            SetWindowLongPtrW(hwnd, GWL_EXSTYLE, GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & ~WS_EX_NOACTIVATE);
            keybd_event(VK_MENU, 0, 0, 0);
            keybd_event(VK_MENU, 0, KEYEVENTF_KEYUP, 0);
            SetForegroundWindow(hwnd);
        }
        w = topW;
        h = topH;
    }

    Ptr<ID3D11Device> dev;
    Ptr<ID3D11DeviceContext> ctx;
    if (FAILED(D3D11CreateDevice(nullptr, warp ? D3D_DRIVER_TYPE_WARP : D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr,
                                 0, D3D11_SDK_VERSION, &dev, nullptr, &ctx))) {
        Log(L"sem D3D11");
        return 1;
    }
    Ptr<IDXGIDevice> dxgiDev;
    dev->QueryInterface(__uuidof(IDXGIDevice), reinterpret_cast<void**>(&dxgiDev));
    if (gpuPrio) Log(L"SetGPUThreadPriority(%d): 0x%08lX", gpuPrio, dxgiDev->SetGPUThreadPriority(gpuPrio));
    if (kmtPrio >= 0) {
        // D3DKMT_SCHEDULINGPRIORITYCLASS: 0 ociosa, 1 abaixo, 2 normal, 3 acima, 4 alta, 5 tempo real.
        using SetClassFn = LONG(WINAPI*)(HANDLE, int);
        auto f = reinterpret_cast<SetClassFn>(GetProcAddress(GetModuleHandleW(L"gdi32.dll"),
                                                             "D3DKMTSetProcessSchedulingPriorityClass"));
        Log(L"D3DKMTSetProcessSchedulingPriorityClass(%d): 0x%08lX", kmtPrio, f ? f(GetCurrentProcess(), kmtPrio) : -1);
    }
    Ptr<IDXGIAdapter> adapter;
    dxgiDev->GetAdapter(&adapter);
    Ptr<IDXGIFactory2> factory;
    adapter->GetParent(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(&factory));

    DXGI_SWAP_CHAIN_DESC1 sd{};
    sd.Width = w;
    sd.Height = h;
    sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    sd.SampleDesc.Count = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.BufferCount = buffers;
    sd.SwapEffect = sequential ? DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL : DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.AlphaMode = DXGI_ALPHA_MODE_IGNORE;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT;
    Ptr<IDXGISwapChain1> sc;
    Ptr<IDCompositionDevice> dcomp;
    Ptr<IDCompositionTarget> target;
    Ptr<IDCompositionVisual> visual;
    HRESULT hr;
    Ptr<IDCompositionSurface> surf;
    Ptr<ID3D11Device> wdev;
    Ptr<ID3D11DeviceContext> wctx;
    if (surfaceMode) {
        // Sem swap chain: uma superfície do DirectComposition, entregue por Commit (não passa pelo Present).
        hr = DCompositionCreateDevice(dxgiDev, __uuidof(IDCompositionDevice), reinterpret_cast<void**>(&dcomp));
        if (SUCCEEDED(hr)) hr = dcomp->CreateTargetForHwnd(hwnd, TRUE, &target);
        if (SUCCEEDED(hr)) hr = dcomp->CreateVisual(&visual);
        if (SUCCEEDED(hr)) hr = dcomp->CreateSurface(w, h, DXGI_FORMAT_B8G8R8A8_UNORM, DXGI_ALPHA_MODE_IGNORE, &surf);
        if (SUCCEEDED(hr)) hr = visual->SetContent(surf);
        if (SUCCEEDED(hr)) hr = target->SetRoot(visual);
    } else if (dcompMode && !hybrid) {
        hr = factory->CreateSwapChainForComposition(dev, &sd, nullptr, &sc);
        if (SUCCEEDED(hr)) hr = DCompositionCreateDevice(dxgiDev, __uuidof(IDCompositionDevice),
                                                         reinterpret_cast<void**>(&dcomp));
        if (SUCCEEDED(hr)) hr = dcomp->CreateTargetForHwnd(hwnd, TRUE, &target);
        if (SUCCEEDED(hr)) hr = dcomp->CreateVisual(&visual);
        if (SUCCEEDED(hr)) hr = visual->SetContent(sc);
        if (SUCCEEDED(hr)) hr = target->SetRoot(visual);
        if (SUCCEEDED(hr)) hr = dcomp->Commit();
    } else if (hybrid) {
        // Desenha na NVIDIA numa textura, copia o quadro pronto pela memória e entrega pela swap chain do WARP.
        hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                               D3D11_SDK_VERSION, &wdev, nullptr, &wctx);
        Ptr<IDXGIDevice> wd;
        Ptr<IDXGIAdapter> wa;
        Ptr<IDXGIFactory2> wf;
        if (SUCCEEDED(hr)) hr = wdev->QueryInterface(__uuidof(IDXGIDevice), reinterpret_cast<void**>(&wd));
        if (SUCCEEDED(hr)) hr = wd->GetAdapter(&wa);
        if (SUCCEEDED(hr)) hr = wa->GetParent(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(&wf));
        if (SUCCEEDED(hr) && !dcompMode) hr = wf->CreateSwapChainForHwnd(wdev, hwnd, &sd, nullptr, nullptr, &sc);
        if (SUCCEEDED(hr) && dcompMode) {
            hr = wf->CreateSwapChainForComposition(wdev, &sd, nullptr, &sc);
            if (SUCCEEDED(hr)) hr = DCompositionCreateDevice(wd, __uuidof(IDCompositionDevice), reinterpret_cast<void**>(&dcomp));
            if (SUCCEEDED(hr)) hr = dcomp->CreateTargetForHwnd(hwnd, TRUE, &target);
            if (SUCCEEDED(hr)) hr = dcomp->CreateVisual(&visual);
            if (SUCCEEDED(hr)) hr = visual->SetContent(sc);
            if (SUCCEEDED(hr)) hr = target->SetRoot(visual);
            if (SUCCEEDED(hr)) hr = dcomp->Commit();
        }
    } else {
        hr = factory->CreateSwapChainForHwnd(dev, hwnd, &sd, nullptr, nullptr, &sc);
    }
    if (FAILED(hr)) {
        Log(L"swap chain (%ls) falhou: 0x%08lX", dcompMode ? L"dcomp" : L"hwnd", hr);
        return 1;
    }
    HANDLE waitable = nullptr;
    if (sc) {
        Ptr<IDXGISwapChain2> sc2;
        sc->QueryInterface(__uuidof(IDXGISwapChain2), reinterpret_cast<void**>(&sc2));
        sc2->SetMaximumFrameLatency(latency);
        waitable = sc2->GetFrameLatencyWaitableObject();
    }

    Ptr<ID3DBlob> vsb, psb, err;
    using CompileFn = HRESULT(WINAPI*)(LPCVOID, SIZE_T, LPCSTR, const D3D_SHADER_MACRO*, ID3DInclude*, LPCSTR, LPCSTR,
                                       UINT, UINT, ID3DBlob**, ID3DBlob**);
    auto compile = reinterpret_cast<CompileFn>(GetProcAddress(LoadLibraryW(L"d3dcompiler_47.dll"), "D3DCompile"));
    if (!compile || FAILED(compile(kShader, sizeof(kShader) - 1, "s", nullptr, nullptr, "vs", "vs_5_0",
                                   D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &vsb, &err)) ||
        FAILED(compile(kShader, sizeof(kShader) - 1, "s", nullptr, nullptr, "ps", "ps_5_0",
                       D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &psb, &err))) {
        Log(L"shader: %hs", err ? static_cast<const char*>(err->GetBufferPointer()) : "sem d3dcompiler_47");
        return 1;
    }
    Ptr<ID3D11VertexShader> vs;
    Ptr<ID3D11PixelShader> ps;
    dev->CreateVertexShader(vsb->GetBufferPointer(), vsb->GetBufferSize(), nullptr, &vs);
    dev->CreatePixelShader(psb->GetBufferPointer(), psb->GetBufferSize(), nullptr, &ps);
    D3D11_BUFFER_DESC bd{sizeof(Cb), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER};
    Ptr<ID3D11Buffer> cb;
    dev->CreateBuffer(&bd, nullptr, &cb);
    Ptr<ID3D11RenderTargetView> rtv;
    Ptr<ID3D11Texture2D> offTex, wback;
    Ptr<ID3D11Texture2D> staging[3];
    if (hybrid) {
        D3D11_TEXTURE2D_DESC td{};
        td.Width = w;
        td.Height = h;
        td.MipLevels = td.ArraySize = 1;
        td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        td.SampleDesc.Count = 1;
        td.BindFlags = D3D11_BIND_RENDER_TARGET;
        dev->CreateTexture2D(&td, nullptr, &offTex);
        dev->CreateRenderTargetView(offTex, nullptr, &rtv);
        td.BindFlags = 0;
        td.Usage = D3D11_USAGE_STAGING;
        td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        for (auto& st : staging) dev->CreateTexture2D(&td, nullptr, &st);
        sc->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&wback));
    } else if (sc) {
        Ptr<ID3D11Texture2D> back;
        sc->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&back));
        dev->CreateRenderTargetView(back, nullptr, &rtv);
    }

    using WaitClockFn = DWORD(WINAPI*)(UINT, const HANDLE*, DWORD);
    auto waitClock = reinterpret_cast<WaitClockFn>(
        GetProcAddress(LoadLibraryW(L"dcomp.dll"), "DCompositionWaitForCompositorClock"));
    if (!waitClock) clockPacing = false;
    if (surfaceMode && !waitClock) {
        Log(L"sem DCompositionWaitForCompositorClock");
        return 1;
    }

    if (clockOnly) {
        // Só o relógio do compositor, sem desenhar: ele bate a 180 Hz para um processo sem primeiro plano?
        std::vector<double> g;
        double l = NowMs(), t = l;
        while (t - l < seconds * 1000 && g.size() < 100000) {
            waitClock(0, nullptr, 100);
            double n = NowMs();
            g.push_back(n - t);
            t = n;
        }
        double sum = 0;
        for (double x : g) sum += x;
        Log(L"só o relógio: %zu batidas, média %.2f ms (%.1f Hz)", g.size(), sum / g.size(), 1000.0 * g.size() / sum);
        g.clear();
        l = t = NowMs();
        while (t - l < seconds * 1000 && g.size() < 100000) {
            DwmFlush();
            double n = NowMs();
            g.push_back(n - t);
            t = n;
        }
        sum = 0;
        for (double x : g) sum += x;
        Log(L"só DwmFlush: %zu batidas, média %.2f ms (%.1f Hz)", g.size(), sum / g.size(), 1000.0 * g.size() / sum);
        return 0;
    }
    HWND fg = GetForegroundWindow();
    DWORD fgPid = 0;
    GetWindowThreadProcessId(fg, &fgPid);
    wchar_t fgClass[128] = L"";
    GetClassNameW(fg, fgClass, 128);
    Log(L"--- protótipo: modo %ls%ls, ritmo %ls, %ls%ls; %dx%d; primeiro plano: %ls (pid %lu, o nosso é %lu)",
        surfaceMode ? L"superfície" : hybrid ? L"híbrido" : dcompMode ? L"dcomp" : L"hwnd", warp ? L" (WARP)" : L"", clockPacing ? L"relógio do compositor" : L"vsync da swap chain",
        top ? L"janela de topo" : L"atrás dos ícones", noEco ? L", sem EcoQoS" : L"", w, h, fgClass, fgPid,
        GetCurrentProcessId());

    std::vector<double> gaps;
    gaps.reserve(4096);
    DWM_TIMING_INFO ti0{sizeof(ti0)};
    DwmGetCompositionTimingInfo(nullptr, &ti0);
    const double t0 = NowMs();
    double last = t0, angle = 0;
    float frame = 0;
    int fgChanges = 0, copyN = 0;
    double copyMs = 0;
    bool weFg = false;
    for (;;) {
        MSG msg;
        bool quit = false;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) quit = true;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) break;
        // Espera a próxima batida (nunca gira sem esperar).
        if (surfaceMode) {
            waitClock(0, nullptr, 100);
        } else if (clockPacing) {
            WaitForSingleObject(waitable, 100);
            waitClock(0, nullptr, 100);
        } else {
            WaitForSingleObject(waitable, 100);
        }
        const double now = NowMs();
        const double dt = std::min(now - last, 100.0);
        if (frame > 0) gaps.push_back(now - last);
        last = now;
        if (now - t0 > seconds * 1000) break;
        angle += dt / 1000.0 * (2 * 3.14159265358979 / 4.0);  // uma volta a cada 4 s, pelo tempo
        HWND f = GetForegroundWindow();
        DWORD pid = 0;
        GetWindowThreadProcessId(f, &pid);
        if ((pid == GetCurrentProcessId()) != weFg) {
            weFg = !weFg;
            fgChanges++;
        }
        Ptr<ID3D11Texture2D> stex;
        Ptr<ID3D11RenderTargetView> srtv;
        POINT off{};
        if (surf) {
            if (FAILED(surf->BeginDraw(nullptr, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&stex), &off))) break;
            dev->CreateRenderTargetView(stex, nullptr, &srtv);
        }
        Cb c{{float(w), float(h)}, float(angle), frame, {float(off.x), float(off.y)}, {0, 0}};
        ctx->UpdateSubresource(cb, 0, nullptr, &c, 0, 0);
        ID3D11RenderTargetView* r = surf ? srtv.p : rtv.p;
        ctx->OMSetRenderTargets(1, &r, nullptr);
        D3D11_VIEWPORT vp{float(off.x), float(off.y), float(w), float(h), 0, 1};
        ctx->RSSetViewports(1, &vp);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->VSSetShader(vs, nullptr, 0);
        ctx->PSSetShader(ps, nullptr, 0);
        ID3D11Buffer* b = cb;
        ctx->PSSetConstantBuffers(0, 1, &b);
        ctx->Draw(3, 0);
        if (surf) {
            surf->EndDraw();
            dcomp->Commit();
        } else if (hybrid) {
            const int i = int(frame);
            ctx->CopyResource(staging[i % 3], offTex);
            ctx->Flush();
            if (i >= 2) {
                const double c0 = NowMs();
                D3D11_MAPPED_SUBRESOURCE m{};
                if (SUCCEEDED(ctx->Map(staging[(i + 1) % 3], 0, D3D11_MAP_READ, 0, &m))) {
                    wctx->UpdateSubresource(wback, 0, nullptr, m.pData, m.RowPitch, 0);
                    ctx->Unmap(staging[(i + 1) % 3], 0);
                }
                copyMs += NowMs() - c0;
                copyN++;
            }
            sc->Present(1, 0);
        } else {
            sc->Present(1, 0);
        }
        frame += 1;
    }
    DWM_TIMING_INFO ti1{sizeof(ti1)};
    DwmGetCompositionTimingInfo(nullptr, &ti1);
    Log(L"DWM: %llu composições, %llu batidas do monitor, %llu descartadas, %llu perdidas",
        ti1.cFrame - ti0.cFrame, ti1.cRefresh - ti0.cRefresh, ti1.cFramesDropped - ti0.cFramesDropped,
        ti1.cFramesMissed - ti0.cFramesMissed);
    DXGI_FRAME_STATISTICS fs{};
    HRESULT fsr = sc ? sc->GetFrameStatistics(&fs) : E_NOTIMPL;
    UINT lastPresent = 0;
    if (sc) sc->GetLastPresentCount(&lastPresent);
    if (!gaps.empty()) {
        std::vector<double> s = gaps;
        std::sort(s.begin(), s.end());
        double sum = 0;
        int slow = 0;
        for (double g : gaps) {
            sum += g;
            if (g > 1.5 * 1000.0 / 179.961) slow++;
        }
        Log(L"quadros: %zu, média %.2f ms (%.1f fps), mediana %.2f, p99 %.2f, pior %.2f ms, %d acima de 1,5 quadro",
            gaps.size() + 1, sum / gaps.size(), 1000.0 * gaps.size() / sum, s[s.size() / 2],
            s[size_t(s.size() * 0.99)], s.back(), slow);
    }
    if (SUCCEEDED(fsr))
        Log(L"DXGI: presents %u, na tela (PresentCount) %u, batidas do monitor %u (sync refresh %u)", lastPresent,
            fs.PresentCount, fs.PresentRefreshCount, fs.SyncRefreshCount);
    else
        Log(L"DXGI: sem estatísticas (0x%08lX), presents %u", fsr, lastPresent);
    if (copyN) Log(L"cópia NVIDIA→WARP: %.2f ms por quadro (CPU)", copyMs / copyN);
    Log(L"nosso processo teve o primeiro plano: %ls", fgChanges ? L"SIM (a medida não vale)" : L"não");
    DestroyWindow(hwnd);
    if (g_log) fclose(g_log);
    return 0;
}
