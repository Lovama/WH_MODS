// Janela maximizada sem moldura, como a do Electron: a área útil cobre o monitor menos 2 px embaixo. Fecha sozinha.
#include <windows.h>
#include <cstdlib>
LRESULT CALLBACK P(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_NCCALCSIZE && w) {
        auto* p = reinterpret_cast<NCCALCSIZE_PARAMS*>(l);
        if (IsZoomed(h)) { MONITORINFO i{sizeof(i)}; GetMonitorInfoW(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &i); p->rgrc[0] = i.rcMonitor; p->rgrc[0].bottom -= 2; }
        return 0;
    }
    if (m == WM_TIMER || m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(h, m, w, l);
}
int WINAPI wWinMain(HINSTANCE a, HINSTANCE, PWSTR c, int) {
    WNDCLASSW k{}; k.lpfnWndProc = P; k.hInstance = a; k.lpszClassName = L"LvMolduraTeste"; k.hbrBackground = CreateSolidBrush(0x402020); RegisterClassW(&k);
    HWND h = CreateWindowExW(0, k.lpszClassName, L"moldura (teste)", 0x05C70000, 100, 100, 900, 600, nullptr, nullptr, a, nullptr);
    ShowWindow(h, SW_SHOWMAXIMIZED); SetTimer(h, 1, (UINT)_wtoi(c) * 1000, nullptr);
    MSG m; while (GetMessageW(&m, nullptr, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
}
