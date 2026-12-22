"""Quem anima o minimizar e o restaurar de uma janela? Abre uma janela própria e anota as sobreposições que aparecem.

  python tools/test/quem_anima.py            uma janela comum
  python tools/test/quem_anima.py --max      maximizada (com a barra escondida ela também cobre o monitor inteiro)
  python tools/test/quem_anima.py --jogo     sem borda e do tamanho do monitor, como um jogo: ninguém pode mexer nela
  python tools/test/quem_anima.py --tudo     cada quadro diferente, com a hora (para entender uma animação)

Uma linha por movimento: a sobreposição de cada mod, quanto durou e por quanto tempo a janela ficou escondida (cloak).
Sai com 1 se dois mods animaram o mesmo movimento (P-026) ou se alguém mexeu na janela do jogo (P-028).
"""
import ctypes
import os
import sys
import threading
import time
from ctypes import wintypes as w

sys.stdout.reconfigure(encoding='utf-8')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

u, d, g = ctypes.windll.user32, ctypes.windll.dwmapi, ctypes.windll.gdi32
u.CreateWindowExW.restype, g.CreateSolidBrush.restype = w.HWND, w.HANDLE
u.DefWindowProcW.argtypes, u.DefWindowProcW.restype = [w.HWND, w.UINT, w.WPARAM, w.LPARAM], ctypes.c_ssize_t
PROC = ctypes.WINFUNCTYPE(ctypes.c_ssize_t, w.HWND, w.UINT, w.WPARAM, w.LPARAM)
ENUM = ctypes.WINFUNCTYPE(ctypes.c_bool, w.HWND, w.LPARAM)
CLASS, MINE = 'LvTesteAnima', 'WindowMotionLv.Overlay'


class WndClass(ctypes.Structure):
    _fields_ = [('style', w.UINT), ('proc', PROC), ('a', ctypes.c_int), ('b', ctypes.c_int), ('inst', w.HINSTANCE),
                ('icon', w.HANDLE), ('cur', w.HANDLE), ('bg', w.HANDLE), ('menu', w.LPCWSTR), ('name', w.LPCWSTR)]


def pump(seconds):
    m, end = w.MSG(), time.perf_counter() + seconds
    while time.perf_counter() < end:
        while u.PeekMessageW(ctypes.byref(m), None, 0, 0, 1):
            u.TranslateMessage(ctypes.byref(m))
            u.DispatchMessageW(ctypes.byref(m))
        time.sleep(.001)


def windows():
    """As janelas à mostra: classe, escondida (cloak) e tamanho de cada uma."""
    out = {}

    def each(h, _):
        if u.IsWindowVisible(h):
            name, cloaked, r = ctypes.create_unicode_buffer(80), w.DWORD(), w.RECT()
            u.GetClassNameW(h, name, 80)
            d.DwmGetWindowAttribute(h, 14, ctypes.byref(cloaked), 4)
            u.GetWindowRect(h, ctypes.byref(r))
            out[h] = (name.value, cloaked.value, r.right - r.left, r.bottom - r.top)
        return True
    u.EnumWindows(ENUM(each), 0)
    return out


def main(argv):
    game, bad = '--jogo' in argv, 0
    u.SetProcessDPIAware()
    proc = PROC(lambda h, m, a, b: u.DefWindowProcW(h, m, a, b))
    wc = WndClass(proc=proc, name=CLASS, bg=g.CreateSolidBrush(0x00A06030))
    u.RegisterClassW(ctypes.byref(wc))
    if game:
        hwnd = u.CreateWindowExW(0, CLASS, 'teste', 0x80000000, 0, 0, u.GetSystemMetrics(0), u.GetSystemMetrics(1), *[None] * 4)
    else:
        hwnd = u.CreateWindowExW(0, CLASS, 'teste', 0x00CF0000, 500, 250, 800, 520, *[None] * 4)
    u.ShowWindow(hwnd, 3 if '--max' in argv else 5)
    u.SetForegroundWindow(hwnd)
    pump(1.2)
    base = windows()

    def watch(seconds, log):
        start, last = time.perf_counter(), None
        while (t := time.perf_counter() - start) < seconds:
            now = {h: v for h, v in windows().items()
                   if (h not in base or h == hwnd or v[0] == MINE) and not v[0].startswith('EdgeUi')}  # Do Windows, na tela cheia.
            if (state := sorted(now.values())) != last:
                log.append((t * 1000, state))
                last = state
            time.sleep(.002)
        log.append((seconds * 1000, []))
    for what, command in (('minimizar', 0xF020), ('restaurar', 0xF120)):
        log = []
        t = threading.Thread(target=watch, args=(.9, log))
        t.start()
        u.PostMessageW(hwnd, 0x0112, command, 0)
        pump(1)
        t.join()
        shown = {}
        for (at, state), (then, _) in zip(log, log[1:]):
            for name in {('escondida (cloak)' if c else None) if n == CLASS else n for n, c, *_ in state} - {None}:
                shown[name] = shown.get(name, 0) + then - at
            if '--tudo' in argv:
                print(f'  {at:4.0f} ms', ', '.join(f'{n} {x}x{y}' + (' cloak' if c else '') for n, c, x, y in state) or '(nada)')
        movers = [n for n in shown if n != 'escondida (cloak)']
        wrong = bool(shown) if game else len(movers) > 1
        bad += wrong
        print(f'{what}: ' + (', '.join(f'{n} {t:.0f} ms' for n, t in sorted(shown.items())) or 'ninguém mexeu') +
              (' → ERRO: mexeram na janela do jogo' if game and wrong else ' → DOIS mods animando' if wrong else ''))
        pump(.4)
    u.DestroyWindow(hwnd)
    return 1 if bad else 0


if __name__ == '__main__':
    tela.livre()
    sys.exit(main(sys.argv[1:]))
