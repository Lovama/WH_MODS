// Imita o mod: copia lv-stage.dll, carrega e chama LvStageRun. "fg" põe este processo em primeiro plano.
#include <windows.h>
#include <cstdio>
#include <string>
int wmain(int argc, wchar_t** argv) {
  wchar_t src[MAX_PATH]; ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll", src, MAX_PATH);
  wchar_t tmp[MAX_PATH]; GetTempPathW(MAX_PATH, tmp);
  std::wstring copy = std::wstring(tmp) + L"lv-stage-host-" + std::to_wstring(GetTickCount64()) + L".dll";
  CopyFileW(src, copy.c_str(), FALSE);
  HWND h = nullptr;
  if (argc > 2 && !wcscmp(argv[2], L"fg")) {
    WNDCLASSW wc{0, DefWindowProcW, 0, 0, GetModuleHandleW(0), 0, 0, 0, 0, L"sh"}; RegisterClassW(&wc);
    h = CreateWindowExW(WS_EX_TOOLWINDOW, L"sh", L"host", WS_POPUP | WS_VISIBLE, -50, -50, 10, 10, 0, 0, 0, 0);
    keybd_event(VK_MENU, 0, 0, 0); keybd_event(VK_MENU, 0, KEYEVENTF_KEYUP, 0); SetForegroundWindow(h);
    printf("primeiro plano: %s\n", GetForegroundWindow() == h ? "sim" : "não");
  }
  HMODULE m = LoadLibraryW(copy.c_str());
  if (!m) { printf("LoadLibrary %lu\n", GetLastError()); return 1; }
  auto run = (int (*)(const wchar_t*))GetProcAddress(m, "LvStageRun");
  if (!run) { puts("sem LvStageRun"); return 1; }
  int r = run(argv[1]);
  FreeLibrary(m);
  Sleep(300);
  printf("retorno %d, cópia apagada %d\n", r, DeleteFileW(copy.c_str()));
  return r;
}
