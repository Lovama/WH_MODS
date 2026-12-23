// Imita o mod: copia lv-stage.dll, carrega e chama LvStageRun. "fg" põe este processo em primeiro plano.
// Um número depois do "fg": abre o cartão tantas vezes e diz quantas linhas do driver de vídeo sobraram depois de cada uma (sobras.py).
#include <windows.h>
#include <objbase.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <cstdio>
#include <string>
static int DriverThreads() {
  using Query = LONG(WINAPI*)(HANDLE, int, void*, ULONG, ULONG*);
  static auto query = (Query)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryInformationThread");
  HMODULE m = GetModuleHandleW(L"nvwgf2umx.dll");
  MODULEINFO info{};
  if (!m || !GetModuleInformation(GetCurrentProcess(), m, &info, sizeof(info))) return 0;
  int n = 0;
  THREADENTRY32 e{sizeof(e)};
  HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  for (BOOL ok = Thread32First(all, &e); ok; ok = Thread32Next(all, &e)) {
    if (e.th32OwnerProcessID != GetCurrentProcessId()) continue;
    BYTE* start = nullptr;
    if (HANDLE h = OpenThread(THREAD_QUERY_INFORMATION, FALSE, e.th32ThreadID)) {
      query(h, 9, &start, sizeof(start), nullptr);
      CloseHandle(h);
    }
    n += start >= (BYTE*)m && start < (BYTE*)m + info.SizeOfImage;
  }
  CloseHandle(all);
  return n;
}
int wmain(int argc, wchar_t** argv) {
  wchar_t src[MAX_PATH]; ExpandEnvironmentStringsW(L"%LOCALAPPDATA%\\Programs\\lv-convert\\lv-stage.dll", src, MAX_PATH);
  GetEnvironmentVariableW(L"LV_STAGE", src, MAX_PATH);  // Uma DLL ainda não instalada (cartoes.ps1, card.ps1).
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
  int r = 0;
  const int times = argc > 3 ? _wtoi(argv[3]) : 1;
  for (int i = 0; i < times; i++) {
    if (i) SetForegroundWindow(h);
    if (times < 2) {
      r = run(argv[1]);
      break;
    }
    // Como o Context Menu (lv): cada cartão numa linha de execução nova, com uma cópia nova da DLL.
    const std::wstring mine = copy + std::to_wstring(i) + L".dll";
    CopyFileW(src, mine.c_str(), FALSE);
    struct Job { const wchar_t *dll, *what; int r; } job{mine.c_str(), argv[1], 0};
    HANDLE line = CreateThread(nullptr, 0, [](void* p) -> DWORD {
      Job* j = (Job*)p;
      HMODULE m = LoadLibraryW(j->dll);
      j->r = ((int (*)(const wchar_t*))GetProcAddress(m, "LvStageRun"))(j->what);
      FreeLibrary(m);
      DeleteFileW(j->dll);
      return 0;
    }, &job, 0, nullptr);
    while (MsgWaitForMultipleObjects(1, &line, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
      MSG msg;
      while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
    }
    CloseHandle(line);
    r = job.r;
    Sleep(1000);  // As linhas do driver saem sozinhas, um pouco depois.
    printf("sobraram %d\n", DriverThreads());
    fflush(stdout);
  }
  FreeLibrary(m);
  Sleep(300);
  printf("retorno %d, cópia apagada %d\n", r, DeleteFileW(copy.c_str()));
  return r;
}
