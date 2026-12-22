"""Fotografa o cartão de vidro (peça lv-cartao) de um mod de ferramenta, sem instalar: compila o mod num programa à parte,
com as configurações padrão, chama o que abre o cartão e grava a foto.

  python tools/test/cartao_mod.py battle     o cartão "Voltar para a partida" (contagem, clique não é testado)
  python tools/test/cartao_mod.py night      o painel do Noite (lv)

~5 s por foto, em segundo plano: o cartão aparece na tela, não toma a frente nem o mouse. Fotos em %TEMP%\\lv-cartao-*.png.
"""
import os, re, subprocess, sys, time
from PIL import ImageGrab

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

sys.stdout.reconfigure(encoding='utf-8')
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WH = r'C:\Program Files\Windhawk'
CASES = {
    # mod: (arquivo, código que abre o cartão, [segundos das fotos])
    'battle': (r'mods\battle-sound\battle-sound-lv.wh.cpp',
               'LoadSettings(); g_gameName = L"World of Tanks"; g_call = wcsstr(GetCommandLineW(), L"-carrega") ? Call::Loading : Call::Battle; ShowCard(GetDesktopWindow());', [1.2]),
    'night': (r'mods\night\night-lv.wh.cpp', 'LoadSettings(); g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr); g_limit = true; g_held = 6; g_master = 0.9; '
              'g_night = wcsstr(GetCommandLineW(), L"-noite"); OpenPanel();', [1.2]),
}


def settings(text):
    """Os padrões do bloco de configurações (chave: valor), só o primeiro nível e as listas de uma linha."""
    block = re.search(r'==WindhawkModSettings==\s*/\*\n(.*?)\*/', text, re.S)[1]
    out = {}
    for name, value in re.findall(r'^- (\w+): (.*)$', block, re.M):
        value = value.strip()
        if value.startswith('['):
            for i, item in enumerate(value.strip('[]').split(',')):
                out[f'{name}[{i}]'] = item.strip()
        else:
            out[name] = {'true': '1', 'false': '0'}.get(value, value.strip('"'))
    return out


def main(which):
    path, code, times = CASES[which]
    path = os.path.join(ROOT, path)
    text = open(path, encoding='utf-8').read()
    field = lambda n: re.search(rf'^// @{n}\s+(.*?)\s*$', text, re.M)[1]  # noqa: E731
    pairs = ',\n'.join('{L"%s", L"%s"}' % (k, v.replace('\\', '\\\\')) for k, v in settings(text).items())
    source = f'''
#include <windows.h>
#include <cstdio>
#include <cstdarg>
#include <string>
#include <map>
#define WH_MOD_ID L"teste"
#define WH_MOD_VERSION L"0"
static std::map<std::wstring, std::wstring> g_testSettings{{{pairs}}};
static void Wh_Log(const wchar_t* f, ...) {{ va_list a; va_start(a, f); vwprintf(f, a); va_end(a); putwchar(10); }}
static PCWSTR Wh_GetStringSetting(const wchar_t* f, ...) {{ wchar_t n[99]; va_list a; va_start(a, f); vswprintf(n, 99, f, a); va_end(a); return _wcsdup(g_testSettings[n].c_str()); }}
static int Wh_GetIntSetting(const wchar_t* f, ...) {{ wchar_t n[99]; va_list a; va_start(a, f); vswprintf(n, 99, f, a); va_end(a); return _wtoi(g_testSettings[n].c_str()); }}
static void Wh_FreeStringSetting(PCWSTR s) {{ free((void*)s); }}
static BOOL Wh_SetFunctionHook(void*, void*, void**) {{ return TRUE; }}
static int Wh_GetIntValue(PCWSTR, int d) {{ return d; }}
static BOOL Wh_SetIntValue(PCWSTR, int) {{ return TRUE; }}
#define SetWindowDisplayAffinity(h, a) (void)(h)
#include "{path.replace(chr(92), '/')}"
int wmain() {{
    setvbuf(stdout, nullptr, _IONBF, 0);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    {code}
    bool told = false;
    if (wcsstr(GetCommandLineW(), L"-duas")) {{  // A segunda abertura: a permissão já veio.
        for (int i = 0; i < 3; i++) {{
            for (ULONGLONG t = GetTickCount64(); GetTickCount64() - t < 1500;) {{ MSG m; while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m); MsgWaitForMultipleObjects(0, nullptr, FALSE, 20, QS_ALLINPUT); }}
            if (i == 1) {{ {code} }} else g_osdWnd ? (void)ShowWindow(g_osdWnd, SW_HIDE) : (void)0;
        }}
        for (ULONGLONG t = GetTickCount64(); GetTickCount64() - t < 1500;) {{ MSG m; while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m); MsgWaitForMultipleObjects(0, nullptr, FALSE, 20, QS_ALLINPUT); }}
        {code}
    }}
    for (ULONGLONG t0 = GetTickCount64(); GetTickCount64() - t0 < {int(max(times) * 1000 + 800)};) {{
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
        HWND h = g_osdWnd;
        RECT r;
        if (!told && h && IsWindowVisible(h) && GetWindowRect(h, &r)) {{ printf("rect %ld %ld %ld %ld\\n", r.left, r.top, r.right, r.bottom); told = true; }}
        MsgWaitForMultipleObjects(0, nullptr, FALSE, 50, QS_ALLINPUT);
    }}
    g_osdWnd = nullptr;
    TerminateProcess(GetCurrentProcess(), 0);
}}
'''
    temp = os.path.join(os.environ['TEMP'], f'lv-cartao-{which}')
    open(temp + '.cpp', 'w', encoding='utf-8').write(source)
    target = 'x86_64-w64-mingw32' if '--64' in sys.argv else 'i686-w64-mingw32'
    subprocess.run([WH + r'\Compiler\bin\clang++.exe', '-std=c++23', '-O1', '-static', '-municode', '-DUNICODE', '-D_UNICODE',
                    '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00', '-DNTDDI_VERSION=0x0A000008', '-D__USE_MINGW_ANSI_STDIO=0', '-I', 'include',
                    '-target', target, temp + '.cpp', '-o', temp + '.exe'] + field('compilerOptions').split(),
                   cwd=WH + r'\Compiler', check=True)
    tela.acordar()  # Com a tela apagada o compositor para e a foto sai sem o cartão (P-019).
    p = subprocess.Popen([temp + '.exe'] + [a for a in sys.argv[2:] if a in ('-noite', '-carrega')], stdout=subprocess.PIPE, text=True, encoding='utf-8', errors='replace')
    box = None
    for line in p.stdout:
        print(line.rstrip())
        if line.startswith('rect'):
            box = tuple(map(int, line.split()[1:]))
            break
    if not box:
        print('o cartão não abriu → RUIM')
        return 1
    start = time.time()
    for i, t in enumerate(times):
        time.sleep(max(0, t - (time.time() - start)))
        ImageGrab.grab(box, all_screens=True).save(f'{temp}-{i}.png')
        print(f'{temp}-{i}.png')
    p.wait(20)
    return p.returncode


if __name__ == '__main__':
    if len(sys.argv) < 2 or sys.argv[1] not in CASES:
        sys.exit(__doc__)
    sys.exit(main(sys.argv[1]))
