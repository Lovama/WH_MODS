"""O Flip 3D e o Window Motion sobrevivem ao serviço de captura do Windows travado (P-071)? Toma a tela por ~25 s.

  python tools/test/captura_presa.py [--ja]

Com o evento "lv-captura-presa" existindo, todo fechamento de captura dos dois mods fica preso para sempre (peça lv-captura), como no defeito
real. Bom: o Alt+Tab fecha mesmo assim, um processo novo toma o lugar do preso em poucos segundos, e tudo volta a funcionar.
"""
import atexit
import ctypes
import ctypes.wintypes as w
import os
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import desfazer as d  # noqa: E402
import flip3d  # noqa: E402
import tela  # noqa: E402

u, k = d.u, ctypes.WinDLL('kernel32')
u.RegisterWindowMessageW.restype = w.UINT
k.CreateEventW.restype = k.OpenEventW.restype = w.HANDLE


def owner(hwnd):
    pid = w.DWORD()
    u.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
    return pid.value


def flip():
    return u.FindWindowW('WindhawkFlip3DSwitcherOverlay', None)


def motion():
    return u.FindWindowExW(w.HWND(-3), None, 'WindowMotionLv.Central', None)


def open_flip():
    """Abre com Win+Ctrl+Tab e fecha com Esc; devolve se abriu e em quanto tempo sumiu."""
    h = flip()
    u.PostMessageW(h, u.RegisterWindowMessageW('WindhawkFlip3DSwitcher_Hotkey'), flip3d.WIN_CTRL_TAB << 8, 0)
    opened = d.wait(lambda: u.IsWindowVisible(h), 2)
    time.sleep(.6)
    flip3d.escape()
    start = time.perf_counter()
    closed = d.wait(lambda: not u.IsWindow(h) or not u.IsWindowVisible(h), 4)
    return opened and closed, (time.perf_counter() - start) * 1000


def window():
    """Uma janela que abre e se fecha: o Window Motion fotografa a janela que fecha."""
    p = subprocess.Popen([sys.executable, '-c', 'import tkinter as t; r=t.Tk(); r.title("lv-fecha"); r.geometry("400x250+200+200"); '
                                                'r.after(900, r.destroy); r.mainloop()'])
    p.wait(8)
    time.sleep(.6)


def still():
    """O aviso de trava ainda existe? Um processo preso o segura até ser trocado."""
    h = k.OpenEventW(0x100000, False, 'lv-captura-presa')
    if h:
        k.CloseHandle(w.HANDLE(h))
    return bool(h)


def forget(start):
    """As linhas que este teste fez os mods escreverem não são erros: saem do lv-erros.log."""
    path = os.path.join(os.environ['LOCALAPPDATA'], 'lv-erros.log')
    with open(path, 'rb') as f:
        data = f.read()
    new = b''.join(line for line in data[start:].splitlines(True) if b'captura presa' not in line)
    with open(path, 'wb') as f:
        f.write(data[:start] + new)


def main():
    tela.livre()
    log = os.path.join(os.environ['LOCALAPPDATA'], 'lv-erros.log')
    atexit.register(forget, os.path.getsize(log) if os.path.exists(log) else 0)
    if not (d.ok('os dois processos estão no ar', bool(flip() and motion()))):
        sys.exit(1)
    fine, ms = open_flip()
    d.ok('sem trava: o Flip 3D abre e fecha', fine, f'{ms:.0f} ms')
    window()
    old = owner(flip()), owner(motion())
    event = w.HANDLE(k.CreateEventW(None, True, False, 'lv-captura-presa'))
    print('  serviço de captura "travado"')
    try:
        fine, ms = open_flip()
        d.ok('o Flip 3D some da tela mesmo assim', fine, f'{ms:.0f} ms')
        window()
        time.sleep(2.2)
    finally:
        k.CloseHandle(event)
    for _ in range(4):
        if still():
            window()  # O Window Motion percebe na janela seguinte.
            time.sleep(1.2)
    d.ok('ninguém mais está preso', not still())
    d.ok('processo novo do Flip 3D', d.wait(lambda: flip() and owner(flip()) != old[0], 12), f'{old[0]} → {owner(flip()) if flip() else None}')
    d.ok('processo novo do Window Motion', d.wait(lambda: motion() and owner(motion()) != old[1], 12),
         f'{old[1]} → {owner(motion()) if motion() else None}')
    time.sleep(1.5)
    fine, ms = open_flip()
    d.ok('o Flip 3D abre e fecha de novo', fine, f'{ms:.0f} ms')
    now = owner(flip()), owner(motion())
    window()
    time.sleep(2.2)
    window()
    d.ok('e ninguém renasce à toa', now == (owner(flip()), owner(motion())), str(now))
    print('→', 'RUIM' if d.bad else 'OK')
    sys.exit(1 if d.bad else 0)


if __name__ == '__main__':
    main()
