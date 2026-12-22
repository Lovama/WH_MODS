// Um World of Tanks de mentira, para o Som da partida: abre minimizado (sem tomar a frente), escreve o diário e pisca o
// botão com as mesmas opções do jogo (FLASHW_TRAY | FLASHW_TIMER até mandar parar). Quem usa: tools/test/partida.py.
//   WorldOfTanks.exe <passo> <passo> ...
//     3.5          espera 3,5 s
//     =BattleLoadingSpace   escreve no ..\game.log a linha "Space is changed: ... -> BattleLoadingSpace()"
//     pisca        pisca como o jogo; para: manda parar
//     preso        pede a frente sem ter direito: o Windows acende o botão e a piscada seguinte vira só "redesenhou"
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <string>

int wmain(int argc, wchar_t** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    wchar_t exe[MAX_PATH];
    GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring log = exe;
    log.resize(log.find_last_of(L'\\'));
    log.resize(log.find_last_of(L'\\'));
    log += L"\\game.log";
    HANDLE file = CreateFileW(log.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    WNDCLASSW wc{};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"LvPartidaTeste";
    RegisterClassW(&wc);
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, L"LV teste: jogo de mentira", WS_OVERLAPPEDWINDOW, 200, 200, 400, 200, nullptr, nullptr,
                                wc.hInstance, nullptr);
    ShowWindow(hwnd, SW_SHOWMINNOACTIVE);
    const auto flash = [&](DWORD flags) {
        FLASHWINFO f{sizeof(f), hwnd, flags, 0, 0};
        FlashWindowEx(&f);
    };
    for (int i = 1; i < argc; i++) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        const std::wstring step = argv[i];
        if (step != L"pisca" && step != L"para" && step != L"preso" && step[0] != L'=') {
            for (const ULONGLONG end = GetTickCount64() + ULONGLONG(_wtof(argv[i]) * 1000); GetTickCount64() < end;) {
                MSG msg;
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
                MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
            }
            continue;
        }
        printf("%02d:%02d:%02d.%03d %ls\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, step.c_str());
        if (step == L"pisca") flash(FLASHW_TRAY | FLASHW_TIMER);
        else if (step == L"para") flash(FLASHW_STOP);
        else if (step == L"preso") {
            LockSetForegroundWindow(LSFW_LOCK);
            SetForegroundWindow(hwnd);
            LockSetForegroundWindow(LSFW_UNLOCK);
        } else if (file != INVALID_HANDLE_VALUE) {
            char line[200];
            const int n = snprintf(line, sizeof(line), "[teste] [INFO] [Main] [SCRIPT] [gui.app_loader.loader] Space is changed: WaitingSpace() -> %ls()\n", step.c_str() + 1);
            DWORD done;
            WriteFile(file, line, n, &done, nullptr);
        }
    }
    DestroyWindow(hwnd);
    return 0;
}
