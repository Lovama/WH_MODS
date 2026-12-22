"""O brilho dos Avisos de vidro (Shift + roda) com um monitor falso, sem tocar no de verdade: ~20 s, em segundo plano.

  python tools/test/brilho.py

Tira a linha do brilho do mod e a compila à parte. Casos: a roda normal; o monitor que apagou e voltou (a alça velha morre,
e ora recusa a ordem, ora diz que obedeceu e não faz nada); o que volta surdo por uns segundos; o brilho mudado no botão do
monitor; o monitor desligado que nunca responde. No PC de verdade: tools/test/avisos.py brilho.
"""
import os, re, subprocess, sys

sys.stdout.reconfigure(encoding='utf-8')
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WH = r'C:\Program Files\Windhawk'
text = open(os.path.join(ROOT, r'mods\glass-osd\glass-osd-lv.wh.cpp'), encoding='utf-8').read()
thread = text[text.index('void BrightnessThread() {'):]
thread = thread[:thread.index('\n}\n') + 3]
wheel = text[text.index('void OnBrightness(int steps) {'):]
wheel = wheel[:wheel.index('\n}\n') + 3]
for name in ('GetMonitorBrightness', 'SetMonitorBrightness', 'GetNumberOfPhysicalMonitorsFromHMONITOR',
             'GetPhysicalMonitorsFromHMONITOR', 'DestroyPhysicalMonitors'):
    assert name in thread, name
    thread = thread.replace(name + '(', 'Test' + name + '(')

SOURCE = r'''
#include <windows.h>
#include <physicalmonitorenumerationapi.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <thread>
#include <vector>
struct { int brightnessStep = 1; } g_settings;
HANDLE g_quit, g_brightWake;
std::atomic<HWND> g_osdWnd{(HWND)1};
constexpr UINT WM_OSD_BRIGHT = 1;
std::atomic<int> g_brightTarget{-1}, g_brightApplied{-1}, g_brightPendingSteps{0}, g_shown{-9};
std::atomic<bool> g_brightOk{false};
enum class Kind { Brightness };
void Show(Kind, int v, bool) { g_shown = v; }
BOOL TestPost(HWND, UINT, WPARAM unknown, LPARAM) { g_shown = unknown ? -1 : g_brightTarget.load(); return TRUE; }

// The monitor: its handles die when it goes off; it may refuse orders for a while, or say yes and do nothing.
std::atomic<int> g_level{40}, g_life{1}, g_orders{0};
std::atomic<bool> g_liar{false};
std::atomic<ULONGLONG> g_deafUntil{0};
bool Alive(HANDLE h) { return (int)(INT_PTR)h == g_life && GetTickCount64() >= g_deafUntil; }
BOOL TestGetNumberOfPhysicalMonitorsFromHMONITOR(HMONITOR, DWORD* n) { *n = 1; return TRUE; }
BOOL TestGetPhysicalMonitorsFromHMONITOR(HMONITOR, DWORD, PHYSICAL_MONITOR* m) { m->hPhysicalMonitor = (HANDLE)(INT_PTR)g_life.load(); return TRUE; }
BOOL TestDestroyPhysicalMonitors(DWORD, PHYSICAL_MONITOR*) { return TRUE; }
BOOL TestGetMonitorBrightness(HANDLE h, DWORD* a, DWORD* b, DWORD* c) { *a = 0, *b = g_level, *c = 100; return Alive(h); }
BOOL TestSetMonitorBrightness(HANDLE h, DWORD v) { g_orders++; if (!Alive(h)) return g_liar; g_level = v; return TRUE; }
#define PostMessageW TestPost
@THREAD@
@WHEEL@
int g_bad = 0;
void Check(int want, const char* what) {
    const bool ok = g_level == want && g_shown == want;
    printf("%s %s: monitor em %d, cartao em %d (certo %d), %d ordens\n", ok ? "ok  " : "RUIM", what, g_level.load(), g_shown.load(), want, g_orders.exchange(0));
    g_bad += !ok;
}
int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    g_quit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_brightWake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    std::thread t(BrightnessThread);
    Sleep(200);
    OnBrightness(1); Sleep(100); Check(41, "primeira volta da roda");
    for (int i = 0; i < 10; i++) { OnBrightness(1); Sleep(15); }
    Sleep(200); Check(51, "roda rapida");
    g_life++; OnBrightness(-1); Sleep(300); Check(50, "monitor voltou, a alca velha recusa a ordem");
    g_life++; g_liar = true; OnBrightness(-1); Sleep(2600); Check(49, "a alca velha diz que sim e nao faz: confere e repete");
    g_life++; g_deafUntil = GetTickCount64() + 2500; Sleep(0); OnBrightness(1); Sleep(6500); g_liar = false; Check(50, "monitor surdo por 2,5 s: insiste ate obedecer");
    Sleep(1500); g_level = 80; Sleep(1700); OnBrightness(1); Sleep(300); Check(81, "mudado no botao do monitor: parte de la");
    g_life++; Sleep(3200); OnBrightness(-2); Sleep(300); Check(79, "voltou depois de uma pausa");
    g_orders = 0; Sleep(1500);
    printf("%s parado: %d ordens\n", g_orders ? "RUIM" : "ok  ", g_orders.load()); g_bad += g_orders != 0;
    g_deafUntil = ~0ull; Sleep(1700); OnBrightness(1); Sleep(400);
    printf("%s monitor desligado: o cartao mostra %d (certo -1, o traco)\n", g_shown == -1 ? "ok  " : "RUIM", g_shown.load()); g_bad += g_shown != -1;
    const ULONGLONG a = GetTickCount64(); SetEvent(g_quit); t.join();
    printf("%s sai em %llu ms\n", GetTickCount64() - a < 300 ? "ok  " : "RUIM", GetTickCount64() - a);
    return g_bad;
}
'''


def main():
    base = os.path.join(os.environ['TEMP'], 'lv-brilho')
    open(base + '.cpp', 'w', encoding='utf-8').write(SOURCE.replace('@THREAD@', thread).replace('@WHEEL@', wheel))
    subprocess.run([WH + r'\Compiler\bin\clang++.exe', '-std=c++23', '-O1', '-static', '-DUNICODE', '-D_UNICODE', '-DWINVER=0x0A00',
                    '-D_WIN32_WINNT=0x0A00', '-I', 'include', '-target', 'x86_64-w64-mingw32', base + '.cpp', '-o', base + '.exe', '-luser32'],
                   cwd=WH + r'\Compiler', check=True)
    code = subprocess.run([base + '.exe'], timeout=60).returncode
    print('brilho com monitor falso →', 'OK' if code == 0 else f'RUIM ({code})')
    return code


if __name__ == '__main__':
    sys.exit(main())
