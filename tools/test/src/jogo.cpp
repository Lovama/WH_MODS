// Um jogo de mentira em tela cheia exclusiva, para provar o P-028 sem abrir um jogo de verdade.
//
// Faz como o World of Tanks: ao perder a frente, sai da tela exclusiva e se minimiza; ao voltar, toma a tela de novo;
// e se perde a tela exclusiva sem ter pedido, se minimiza. Um mod que esconde a janela dele (cloak) na volta causa isso.
//
// Uso: tools/test/build.sh jogo && python tools/test/foco.py --teste (abre, sai e volta pela barra e pelo Alt+Tab)
// Sozinho: tools/test/bin/jogo.exe [segundos, padrão 120]. Escreve o que ele viu, com a hora em milésimos, e fecha
// sozinho no fim.
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>
#include <cmath>
#include <cstdio>
#include <cwchar>

using Microsoft::WRL::ComPtr;

ComPtr<ID3D11Device> g_device;
ComPtr<ID3D11DeviceContext> g_context;
ComPtr<IDXGISwapChain> g_chain;
ComPtr<ID3D11RenderTargetView> g_target;
bool g_active, g_full, g_quit;  // g_full: ele pediu a tela exclusiva e conta com ela.
int g_lost;

void Say(const char* what) {
    SYSTEMTIME t;
    GetLocalTime(&t);
    printf("%02d:%02d:%02d.%03d %s\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, what);
    fflush(stdout);
}

void Resize() {
    g_target.Reset();
    g_context->ClearState();
    g_chain->ResizeBuffers(0, 0, 0, DXGI_FORMAT_UNKNOWN, DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH);
    ComPtr<ID3D11Texture2D> buffer;
    if (SUCCEEDED(g_chain->GetBuffer(0, IID_PPV_ARGS(&buffer))))
        g_device->CreateRenderTargetView(buffer.Get(), nullptr, &g_target);
}

void TakeScreen(HWND hwnd) {
    if (g_full || !g_active || IsIconic(hwnd) || !g_chain) return;
    const HRESULT hr = g_chain->SetFullscreenState(TRUE, nullptr);
    g_full = SUCCEEDED(hr);
    Say(g_full ? "tomou a tela exclusiva" : "nao conseguiu a tela exclusiva");
    Resize();
}

void LeaveScreen(HWND hwnd, const char* why) {
    if (!g_full) return;
    g_full = false;
    Say(why);
    g_chain->SetFullscreenState(FALSE, nullptr);
    Resize();
    ShowWindow(hwnd, SW_MINIMIZE);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ACTIVATEAPP:
            g_active = wParam;
            if (!wParam) LeaveScreen(hwnd, "perdeu a frente: sai da tela e se minimiza");
            break;
        case WM_CLOSE:
            g_quit = true;
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int wmain(int argc, wchar_t** argv) {
    const double seconds = argc > 1 ? _wtof(argv[1]) : 120;
    SetProcessDPIAware();
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvJogo";
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassW(&wc);
    const int width = GetSystemMetrics(SM_CXSCREEN), height = GetSystemMetrics(SM_CYSCREEN);
    const HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"Jogo de teste", WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                      0, 0, width, height, nullptr, nullptr, wc.hInstance, nullptr);
    DXGI_SWAP_CHAIN_DESC desc{};
    desc.BufferDesc = {(UINT)width, (UINT)height, {0, 0}, DXGI_FORMAT_R8G8B8A8_UNORM};
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.OutputWindow = hwnd;
    desc.Windowed = TRUE;
    desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &desc,
                                             &g_chain, &g_device, nullptr, &g_context))) {
        Say("sem D3D11");
        return 2;
    }
    Resize();
    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
    const ULONGLONG begin = GetTickCount64();
    ULONGLONG frames = 0;
    MSG msg;
    while (!g_quit && GetTickCount64() - begin < seconds * 1000) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_full) {
            BOOL full = FALSE;
            g_chain->GetFullscreenState(&full, nullptr);
            if (!full) {
                g_lost++;
                LeaveScreen(hwnd, "PERDEU A TELA EXCLUSIVA sem pedir: se minimiza");
            }
        }
        TakeScreen(hwnd);
        if (IsIconic(hwnd) || !g_target) {
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 50, QS_ALLINPUT);
            continue;
        }
        // Um degradê escuro e lento: só para haver quadro novo.
        const float phase = (float)(GetTickCount64() - begin) / 4000;
        const float color[4] = {.05f, .08f + .04f * std::sin(phase), .14f + .05f * std::cos(phase), 1};
        g_context->OMSetRenderTargets(1, g_target.GetAddressOf(), nullptr);
        g_context->ClearRenderTargetView(g_target.Get(), color);
        if (g_chain->Present(1, 0) == DXGI_STATUS_OCCLUDED) MsgWaitForMultipleObjects(0, nullptr, FALSE, 50, QS_ALLINPUT);
        frames++;
    }
    g_chain->SetFullscreenState(FALSE, nullptr);
    DestroyWindow(hwnd);
    printf("%llu quadros, perdeu a tela %d vez(es)\n", frames, g_lost);
    return g_lost ? 1 : 0;
}
