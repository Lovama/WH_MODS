"""Quanto gasta um cartão aberto e parado, e se ele acorda na hora quando o mouse volta (P-022).

  python tools/test/cartao_parado.py                       renomear, foto no Espiar, organizar e a Área de transferência
  python tools/test/cartao_parado.py organize <arquivos>   só este (o destino e os arquivos dele)
  python tools/test/cartao_parado.py --acorda              com o mouse de verdade: o cartão descansando acorda quando ele
                                                           passa no X, segue o arrasto e o vidro mostra o que há atrás

Abre pelo hospedeiro da DLL com uma janela parada atrás, espera o cartão descansar e mede 3 s. Uma linha por cartão:
RUIM acima de 10% de um núcleo ou com o compositor a mais de 60 quadros/s (algo redesenha sozinho).
"""
import ctypes
import os
import subprocess
import sys
import time
from ctypes import wintypes as w

import ilha
import tela

HERE, TEMP = os.path.dirname(os.path.abspath(__file__)), os.environ['TEMP']
SAMPLES = os.path.join(os.environ['LOCALAPPDATA'], 'lv-amostras')
u, d = ctypes.windll.user32, ctypes.windll.dwmapi
CARDS = [('renomear', 'rename', [rf'{SAMPLES}\lote\{n}.txt' for n in 'abc']), ('foto no Espiar', '--peek', [rf'{SAMPLES}\foto.jpg']),
         ('organizar', 'organize', [rf'{SAMPLES}\bagunca']),
         ('Área de transferência', '--near 700,400,380 clip', [os.path.join(os.environ['LOCALAPPDATA'], 'lv-clipboard')])]


def frames():
    """Quadros que o compositor já fez (DWM_TIMING_INFO.cFrame)."""
    info = ctypes.create_string_buffer(400)
    ctypes.cast(info, ctypes.POINTER(w.UINT))[0] = 292
    d.DwmGetCompositionTimingInfo(None, info)
    return ctypes.c_ulonglong.from_buffer(info, 56).value


def card(tool, files, snaps=()):
    """Abre o cartão e devolve o processo e a janela dele."""
    cls = 'LvPeek' if '--peek' in tool else 'LvConvertOptions' if '--options' in tool else 'LvConvertTool'
    names = os.path.join(TEMP, f'lv-cartao-parado-{os.getpid()}.txt')
    with open(names, 'w', encoding='utf-16') as fh:
        fh.write(''.join(f + '\n' for f in files))
    env = dict(os.environ, LVCONVERT_SNAP=','.join(map(str, snaps))) if snaps else None
    p = subprocess.Popen([os.path.join(HERE, 'bin', 'stagehost.exe'), f'{tool} @{names}', 'fg'], stdout=subprocess.DEVNULL, env=env)
    found = []

    def each(h, _):
        name, pid = ctypes.create_unicode_buffer(80), w.DWORD()
        u.GetClassNameW(h, name, 80)
        u.GetWindowThreadProcessId(h, ctypes.byref(pid))
        if name.value == cls and pid.value == p.pid and u.IsWindowVisible(h):
            found.append(h)
        return True
    end = time.time() + 6
    while not found and time.time() < end:
        time.sleep(.01)
        u.EnumWindows(ilha.WNDENUM(each), 0)
    if not found:
        p.kill()
    return p, found[0] if found else None


def close(p, hwnd):
    u.PostMessageW(hwnd, 0x100, 27, 0)
    try:
        return p.wait(8) == 0
    except subprocess.TimeoutExpired:
        p.kill()
        return False


def rest(name, tool, files):
    p, hwnd = card(tool, files)
    if not hwnd:
        print(f'{name}: o cartão não abriu → RUIM')
        return False
    time.sleep(2.5)
    dwm = ilha.pid_of('dwm.exe')
    a, b, f, t = ilha.cpu(p.pid), ilha.cpu(dwm), frames(), time.perf_counter()
    time.sleep(3)
    s = time.perf_counter() - t
    mine, his, drawn = (ilha.cpu(p.pid) - a) / s * 100, (ilha.cpu(dwm) - b) / s * 100, (frames() - f) / s
    closed = close(p, hwnd)
    ok = closed and mine < 10 and drawn < 60
    print(f'{name}: {mine:.1f}% de um núcleo, dwm {his:.1f}%, compositor {drawn:.0f} quadros/s'
          + ('' if closed else ', não fechou') + (' → OK' if ok else ' → RUIM'))
    return ok


def wake():
    """O cartão Organizar sobre um fundo escuro com uma faixa branca à esquerda: passa no X, arrasta para lá e olha as fotos."""
    from PIL import Image, ImageChops
    snaps = [1900, 2700, 3500]
    shots = [os.path.join(TEMP, f'lv-snap-{s}.png') for s in snaps]
    for f in shots:
        if os.path.exists(f):
            os.remove(f)
    p, hwnd = card('organize', [rf'{SAMPLES}\bagunca'], snaps)
    start, old = time.perf_counter(), w.POINT()
    if not hwnd:
        print('acordar: o cartão não abriu → RUIM')
        return False
    u.GetCursorPos(ctypes.byref(old))

    def at(ms):
        time.sleep(max(0, ms / 1000 - (time.perf_counter() - start)))

    def place():
        r = w.RECT()
        u.GetWindowRect(hwnd, ctypes.byref(r))
        return r.left, r.top

    def move(x, y):
        u.SetCursorPos(x, y)
        u.mouse_event(1, 0, 0, 0, 0)
    x, y = place()
    at(2300)
    move(x + 466, y + 50)  # O X.
    at(3000)
    move(x + 150, y + 60)  # O cabeçalho.
    at(3100)
    u.mouse_event(2, 0, 0, 0, 0)
    for i in range(60):  # 300 px em 0,4 s.
        at(3150 + i * 6.7)
        u.SetCursorPos(x + 150 - i * 5, y + 60 + i * 2)
    at(3700)
    moved = tuple(b - a for a, b in zip((x, y), place()))
    u.mouse_event(4, 0, 0, 0, 0)
    u.SetCursorPos(old.x, old.y)
    at(4300)
    closed = close(p, hwnd)
    still, hover, drag = (Image.open(f).convert('RGB') for f in shots)
    lit = ImageChops.difference(still, hover).convert('L').point(lambda v: 255 if v > 5 else 0).getbbox()
    glass = max(abs(a - b) for a, b in zip(still.getpixel((38, 200)), drag.getpixel((38, 200))))
    ok = closed and lit and lit[0] > 400 and abs(moved[0] + 295) < 12 and abs(moved[1] - 118) < 12 and glass > 5
    print(f'acordar: o X acendeu em {lit}, a janela andou {moved} (o mouse, -295, 118), o vidro mudou {glass} tons no arrasto'
          + ('' if closed else ', não fechou') + (' → OK' if ok else ' → RUIM'))
    return ok


def main(argv):
    u.SetProcessDPIAware()
    if not os.path.isdir(SAMPLES):
        subprocess.run([sys.executable, os.path.join(HERE, 'amostras.py')], check=True)
    cover = ilha.Cover(strip=660 if '--acorda' in argv else 0)
    try:
        if '--acorda' in argv:
            return 0 if wake() else 1
        return 0 if all([rest(*c) for c in ([(argv[0], argv[0], argv[1:])] if argv else CARDS)]) else 1
    finally:
        cover.end = True
        time.sleep(.3)


if __name__ == '__main__':
    tela.livre()
    sys.exit(main(sys.argv[1:]))
