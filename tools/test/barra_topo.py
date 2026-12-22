"""A barra que se esconde ainda sobe com o mouse depois de passar pela área de trabalho? (P-031)

  python tools/test/barra_topo.py               os caminhos do dia a dia, com os mods de animação que estão ligados
  python tools/test/barra_topo.py --isolar      o mesmo com cada combinação deles (sem os de animação, só o nosso, só o
                                                oficial): diz de quem é a culpa sem desligar mod nenhum

Com a área de trabalho na frente o Windows tira a barra do topo e só a devolve quando reavalia a próxima janela que ganha a
frente. Uma janela escondida (cloak) nessa hora não conta, ele não olha de novo, e uma janela maximizada passa a cobrir a
linha da barra: o mouse no pé da tela não a chama mais. Usa a bin/moldura.exe (janela maximizada sem moldura, como as do
Electron). Toma o mouse, o teclado e a tela por ~20 s por combinação.
"""
import ctypes
import os
import shutil
import subprocess
import sys
import tempfile
import time
from ctypes import wintypes as w

sys.stdout.reconfigure(encoding='utf-8', line_buffering=True)
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ilha
import tela

u = ctypes.windll.user32
u.FindWindowW.restype = u.GetForegroundWindow.restype = ctypes.c_void_p
WIN, SHIFT, ALT, TAB = 0x5B, 0x10, 0x12, 9
# O nome do programa escolhe os mods: cada um deles está na lista de exclusões de um dos dois (ou dos dois).
NAMES = {'git.exe': 'sem os mods de animação', 'NVIDIA Web Helper.exe': 'só o Window Motion',
         'node.exe': 'só o Windows Animations', 'moldura.exe': 'como está'}


def key(*vks):
    for v in vks:
        u.keybd_event(v, 0, 0, 0)
        time.sleep(.02)
    for v in reversed(vks):
        u.keybd_event(v, 0, 2, 0)
        time.sleep(.02)


def nudge():
    u.keybd_event(0xE8, 0, 0, 0)  # Tecla sem função: sem uma entrada própria o Windows não deixa trocar a janela da frente.
    u.keybd_event(0xE8, 0, 2, 0)


def bar():
    return ctypes.c_void_p(u.FindWindowW('Shell_TrayWnd', None))


def rises():
    """O mouse no pé da tela chama a barra?"""
    x, y, r = u.GetSystemMetrics(0) // 2, u.GetSystemMetrics(1), w.RECT()
    for point in (y // 2, y - 1):
        u.SetCursorPos(x, point)
        u.mouse_event(1, 0, 0, 0, 0)
        time.sleep(.9)
    u.GetWindowRect(bar(), ctypes.byref(r))
    u.SetCursorPos(x, y // 2)
    u.mouse_event(1, 0, 0, 0, 0)
    return r.top < y - 10


def start(path):
    game = subprocess.Popen([path, '30'])
    for _ in range(150):
        hwnd = u.FindWindowW('LvMolduraTeste', None)
        if hwnd:
            break
        time.sleep(.02)
    return game, ctypes.c_void_p(hwnd)


def stop(game):
    game.kill()
    game.wait()
    time.sleep(.4)


def case(path, what):
    """Cada caminho: sai para a área de trabalho e volta. Devolve quantos deixaram a barra presa."""
    bad = []

    def judge(way, hwnd):
        front, top, up = u.GetForegroundWindow() == hwnd.value, bool(u.GetWindowLongW(bar(), -20) & 8), rises()
        if not (front and up):
            bad.append(way + ('' if front else ' (a janela não veio para a frente: não vale)'))
        elif not top:
            bad.append(way + ' (a barra subiu, mas sem o topo)')

    for way, away in (('Win+D', (WIN, 0x44)), ('Win+M', (WIN, 0x4D))):
        game, hwnd = start(path)
        time.sleep(1)
        nudge()
        u.SetForegroundWindow(hwnd)
        time.sleep(.6)
        key(*away)
        time.sleep(1.2)
        nudge()
        u.SwitchToThisWindow(hwnd, True)  # O que a barra faz ao clicar no botão.
        time.sleep(1.2)
        judge(f'{way} e volta pela barra', hwnd)
        if way == 'Win+D':
            key(*away)
            time.sleep(1.2)
            for vk, up in ((ALT, 0), (TAB, 0), (TAB, 2), (ALT, 2)):  # Rápido: volta para onde se estava.
                u.keybd_event(vk, 0, up, 0)
                time.sleep(.03)
            time.sleep(1.5)
            judge(f'{way} e volta pelo Alt+Tab', hwnd)
        stop(game)
        key(*away)
        time.sleep(1.2)
        nudge()
        game, hwnd = start(path)
        nudge()
        u.SetForegroundWindow(hwnd)
        time.sleep(1.3)
        judge(f'{way} e abre uma janela maximizada', hwnd)
        stop(game)
        key(*(away if way == 'Win+D' else (WIN, SHIFT, 0x4D)))  # As janelas do dono de volta.
        time.sleep(1)
        cover = ilha.Cover(front=True)
        time.sleep(.5)
        cover.end = True
        time.sleep(.6)
    print(f'{what}: ' + ('a barra sobe com o mouse em todos → OK' if not bad else 'PRESA em: ' + '; '.join(bad) + ' → RUIM'))
    return len(bad)


def main(argv):
    source, folder = os.path.join(HERE, 'bin', 'moldura.exe'), tempfile.mkdtemp()
    if not os.path.exists(source):
        print('falta compilar: tools/test/build.sh moldura')
        return 1
    names = list(NAMES) if '--isolar' in argv else ['moldura.exe']
    try:
        return min(1, sum(case(shutil.copy(source, os.path.join(folder, n)), NAMES[n]) for n in names))
    finally:
        shutil.rmtree(folder, ignore_errors=True)


if __name__ == '__main__':
    tela.livre()
    sys.exit(main(sys.argv[1:]))
