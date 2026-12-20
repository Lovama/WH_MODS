// latencia [n] [ms]: mede o atraso do mouse do SendInput até a entrada bruta (WM_INPUT) numa janela.
// Os ganchos de baixo nível (WH_MOUSE_LL) de todos os processos rodam nesse caminho, antes do WM_INPUT:
// um gancho lento aparece aqui. Manda n movimentos de 1 px (ida e volta, o ponteiro não sai do lugar),
// um a cada ms milissegundos, e mostra mediana, p99 e o pior caso.
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>

static LARGE_INTEGER g_freq;
static std::vector<double> g_sent, g_got;
static volatile LONG g_index = -1;

static double Now() {
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return t.QuadPart * 1000.0 / g_freq.QuadPart;
}

static LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_INPUT) {
        const double t = Now();
        RAWINPUT raw;
        UINT size = sizeof(raw);
        if (GetRawInputData((HRAWINPUT)lp, RID_INPUT, &raw, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
            raw.header.dwType == RIM_TYPEMOUSE && raw.header.hDevice == nullptr) {  // nullptr: SendInput
            const LONG i = g_index;
            if (i >= 0 && i < (LONG)g_got.size() && g_got[i] == 0) g_got[i] = t;
        }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int wmain(int argc, wchar_t** argv) {
    const int n = argc > 1 ? _wtoi(argv[1]) : 2000;
    const int gapMs = argc > 2 ? _wtoi(argv[2]) : 4;
    QueryPerformanceFrequency(&g_freq);
    timeBeginPeriod(1);
    g_sent.assign(n, 0);
    g_got.assign(n, 0);
    WNDCLASSW wc{};
    wc.lpfnWndProc = Proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"lv-latencia";
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowW(wc.lpszClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    RAWINPUTDEVICE device{1, 2, RIDEV_INPUTSINK, hwnd};  // Mouse, also in the background.
    if (!RegisterRawInputDevices(&device, 1, sizeof(device))) {
        wprintf(L"RegisterRawInputDevices falhou: %lu\n", GetLastError());
        return 1;
    }
    HANDLE sender = CreateThread(nullptr, 0, [](void* p) -> DWORD {
        const int count = (int)(INT_PTR)p >> 8, gap = (int)(INT_PTR)p & 0xff;
        Sleep(200);
        for (int i = 0; i < count; i++) {
            INPUT in{};
            in.type = INPUT_MOUSE;
            in.mi.dx = (i & 1) ? -1 : 1;
            in.mi.dwFlags = MOUSEEVENTF_MOVE;
            InterlockedExchange(&g_index, i);
            g_sent[i] = Now();
            SendInput(1, &in, sizeof(in));
            Sleep(gap);
        }
        Sleep(300);
        InterlockedExchange(&g_index, -1);
        return 0;
    }, (void*)(INT_PTR)((n << 8) | (gapMs & 0xff)), 0, nullptr);
    MSG msg;
    while (WaitForSingleObject(sender, 0) == WAIT_TIMEOUT) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        MsgWaitForMultipleObjects(1, &sender, FALSE, 50, QS_ALLINPUT);
    }
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
    std::vector<double> lat;
    int lost = 0;
    for (int i = 0; i < n; i++) {
        if (g_got[i] > 0) lat.push_back(g_got[i] - g_sent[i]);
        else lost++;
    }
    if (lat.empty()) {
        wprintf(L"nenhum movimento chegou\n");
        return 1;
    }
    std::sort(lat.begin(), lat.end());
    auto at = [&](double q) { return lat[std::min(lat.size() - 1, (size_t)(q * lat.size()))]; };
    int over1 = 0, over4 = 0;
    for (double v : lat) over1 += v > 1.0, over4 += v > 4.0;
    wprintf(L"movimentos %d, chegaram %zu · mediana %.3f ms · p99 %.3f ms · p99.9 %.3f ms · pior %.3f ms · "
            L"acima de 1 ms: %d · acima de 4 ms: %d\n",
            n, lat.size(), at(0.5), at(0.99), at(0.999), lat.back(), over1, over4);
    timeEndPeriod(1);
    return 0;
}
