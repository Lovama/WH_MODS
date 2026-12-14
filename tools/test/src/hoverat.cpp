// hoverat x y ms [x y ms ...]: move o mouse de verdade (SendInput) e espera; no fim volta
#include <windows.h>
#include <cstdlib>
void MoveTo(int x, int y) {
    INPUT in{}; in.type = INPUT_MOUSE;
    in.mi.dx = LONG(x * 65535.0 / (GetSystemMetrics(SM_CXSCREEN) - 1));
    in.mi.dy = LONG(y * 65535.0 / (GetSystemMetrics(SM_CYSCREEN) - 1));
    in.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
    SendInput(1, &in, sizeof in);
}
int wmain(int argc, wchar_t** argv) {
    POINT old; GetCursorPos(&old);
    for (int i = 1; i + 2 < argc; i += 3) {
        int x = _wtoi(argv[i]), y = _wtoi(argv[i + 1]), ms = _wtoi(argv[i + 2]);
        POINT c; GetCursorPos(&c);
        for (int k = 1; k <= 8; k++) { MoveTo(c.x + (x - c.x) * k / 8, c.y + (y - c.y) * k / 8); Sleep(8); }
        Sleep(ms);
    }
    if (argc % 3 == 0) MoveTo(old.x, old.y);
}
