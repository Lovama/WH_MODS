// Mostra a tabela Local\lv-convert-progress enquanto muda, por N ms.
#include <windows.h>
#include <cstdio>
#include <cwchar>
#include <string>
struct Slot { volatile LONG pid, seq; double progress; wchar_t title[128]; wchar_t detail[192]; };
struct Table { DWORD size, version; Slot slots[8]; };
int wmain(int argc, wchar_t** argv) {
    const int ms = argc > 1 ? _wtoi(argv[1]) : 10000;
    HANDLE m = OpenFileMappingW(FILE_MAP_READ, FALSE, L"Local\\lv-convert-progress");
    if (!m) { printf("sem tabela\n"); return 1; }
    auto* t = (Table*)MapViewOfFile(m, FILE_MAP_READ, 0, 0, sizeof(Table));
    std::wstring last;
    const DWORD end = GetTickCount() + ms, t0 = GetTickCount();
    while (GetTickCount() < end) {
        std::wstring now;
        for (int i = 0; i < 8; i++) {
            const Slot& s = t->slots[i];
            if (!s.pid) continue;
            wchar_t line[512];
            swprintf(line, 512, L"[%d] pid %ld %.2f | %ls | %ls  ", i, s.pid, s.progress, s.title, s.detail);
            now += line;
        }
        if (now != last) {
            last = now;
            char out[2048];
            WideCharToMultiByte(CP_UTF8, 0, (std::to_wstring(GetTickCount() - t0) + L" ms: " + (now.empty() ? L"(vazia)" : now)).c_str(), -1, out, sizeof(out), nullptr, nullptr);
            printf("%s\n", out);
            fflush(stdout);
        }
        Sleep(20);
    }
    return 0;
}
