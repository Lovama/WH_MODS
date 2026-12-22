"""Alguma janela nossa faz o Windows achar que há um jogo em tela cheia? (P-032)

  python tools/test/tela_cheia.py <segundos>             só observa: diz cada mudança
  python tools/test/tela_cheia.py -- <comando>           observa enquanto o comando roda e julga numa linha

Uma janela que cobre o monitor inteiro, mesmo transparente e sem o foco, vira "tela cheia" para o Windows: a barra de
tarefas sai de cima e os avisos calam. Quem precisa de uma janela assim põe a propriedade NonRudeHWND antes de mostrá-la.
RUIM = o estado saiu do normal sem um jogo na frente. Não mexe em nada; o comando é que pode tomar a tela.
Duas janelas nossas ficam de fora de propósito (FINE): enquanto estão abertas elas são mesmo a tela inteira, e calar os
avisos ajuda (um aviso apareceria na foto da Barra de captura).
"""
import ctypes
import subprocess
import sys
import time
from ctypes import wintypes as w

u, k = ctypes.windll.user32, ctypes.windll.kernel32
u.GetForegroundWindow.restype = u.FindWindowW.restype = u.GetPropW.restype = ctypes.c_void_p
u.GetPropW.argtypes = [ctypes.c_void_p, w.LPCWSTR]
FINE = ('WindhawkFlip3DSwitcherOverlay', 'CaptureBarLv')
WNDENUM = ctypes.WINFUNCTYPE(w.BOOL, ctypes.c_void_p, w.LPARAM)
STATES = {1: 'ausente', 2: 'ocupado (tela cheia)', 3: 'D3D em tela cheia', 4: 'apresentação', 5: 'normal', 6: 'silêncio', 7: 'app'}


def class_of(hwnd):
    name = ctypes.create_unicode_buffer(100)
    u.GetClassNameW(ctypes.c_void_p(hwnd), name, 100)
    return name.value


def covering():
    """As janelas visíveis que cobrem o monitor principal, menos a área de trabalho e as maximizadas comuns."""
    width, height, found = u.GetSystemMetrics(0), u.GetSystemMetrics(1), []

    def each(hwnd, _):
        r, cloaked = w.RECT(), w.DWORD()
        if u.IsWindowVisible(ctypes.c_void_p(hwnd)) and u.GetWindowRect(ctypes.c_void_p(hwnd), ctypes.byref(r)) and \
                r.left <= 0 and r.top <= 0 and r.right >= width and r.bottom >= height:
            ctypes.windll.dwmapi.DwmGetWindowAttribute(ctypes.c_void_p(hwnd), 14, ctypes.byref(cloaked), 4)
            name = class_of(hwnd)
            if not cloaked.value and name not in ('Progman', 'WorkerW'):
                found.append(name + ('' if u.GetPropW(hwnd, 'NonRudeHWND') else ' (sem a marca)'))
        return True
    u.EnumWindows(WNDENUM(each), 0)
    return tuple(sorted(found))


def look():
    state = ctypes.c_int()
    ctypes.windll.shell32.SHQueryUserNotificationState(ctypes.byref(state))
    bar = u.FindWindowW('Shell_TrayWnd', None)
    top = bool(u.GetWindowLongW(ctypes.c_void_p(bar), -20) & 8)
    return STATES.get(state.value, str(state.value)), 'barra em cima' if top else 'BARRA FORA DE CIMA', covering()


def main(argv):
    sys.stdout.reconfigure(encoding='utf-8', line_buffering=True)
    command = argv[argv.index('--') + 1:] if '--' in argv else None
    child = subprocess.Popen(command, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL) if command else None
    end = time.time() + (float(argv[0]) if not command else 600)
    start, last, bad = time.time(), None, set()
    while time.time() < end and (not child or child.poll() is None):
        now = look()
        if now != last:
            print(f'{time.time() - start:7.2f}s  {now[0]:22} {now[1]:20} frente {class_of(u.GetForegroundWindow()):28} cobrem: '
                  + (', '.join(now[2]) or 'nenhuma'))
            last = now
        if now[0] == STATES[2] and not any(name.startswith(FINE) for name in now[2]):
            bad.update(now[2] or [class_of(u.GetForegroundWindow())])
        time.sleep(.01)
    print('tela cheia só de jogo → OK' if not bad else f'o Windows viu tela cheia com: {", ".join(sorted(bad))} → RUIM')
    return bool(bad)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
