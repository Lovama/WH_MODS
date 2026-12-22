r"""Teste do lv-fundo (papel de parede animado) na tela de verdade: mostra a área de trabalho (minimiza as
janelas), mede pela Duplicação da Área de Trabalho (bin/quadros.exe) o ritmo do marcador, a CPU do processo e
tira uma foto da tela; depois devolve as janelas. Usa a tela por ~8 s.

  python tools/test/fundo.py [--segundos 3] [--sem-minimizar]

O marcador (o número do quadro em 8 quadrados pretos/brancos, embaixo no meio): com o mod "Fundo animado (lv)"
ligado, a cópia dele o mostra durante o teste (valor "Marcador" em HKCU\Software\Lovama\Fundo); sem o mod, o
teste roda uma cópia própria com LVFUNDO_MARCADOR=1 e no fim a fecha.
Uma linha no fim: fps na tela, perdidos, CPU, foto → OK/RUIM.
"""
import ctypes
import os
import subprocess
import sys
import time

import numpy as np

import tela

HERE = os.path.dirname(os.path.abspath(__file__))
QUADROS = os.path.join(HERE, 'bin', 'quadros.exe')
EXE = os.path.expandvars(r'%LOCALAPPDATA%\Programs\lv-fundo\lv-fundo.exe')
PERIOD = 1000.0 / 179.961
user32 = ctypes.windll.user32


def msg_window():
    return user32.FindWindowW('LvFundoMsg', None)


def stop_running():
    if msg_window():
        subprocess.run([EXE, '--sair'])
        for _ in range(40):
            if not msg_window():
                return
            time.sleep(0.1)


def shell_call(method):
    subprocess.run(['powershell', '-NoProfile', '-Command', f'(New-Object -ComObject Shell.Application).{method}()'])


def cpu_ms(pid):
    k = ctypes.windll.kernel32
    h = k.OpenProcess(0x1000, False, pid)
    if not h:
        return None
    c, e, kt, ut = (ctypes.c_ulonglong() for _ in range(4))
    k.GetProcessTimes(h, ctypes.byref(c), ctypes.byref(e), ctypes.byref(kt), ctypes.byref(ut))
    k.CloseHandle(h)
    return (kt.value + ut.value) / 10000.0


def analyze(path):
    """O marcador traz o número do quadro (mod 256) em 8 quadrados pretos/brancos. Para cada quadro gravado,
    quantos quadros do fundo passaram: se a gravação perde quadros (ela também é um processo sem primeiro
    plano), o número salta junto com o tempo e não conta como perda do fundo."""
    raw = np.fromfile(path, dtype=np.uint8)
    rec = 8 + 1024
    n = len(raw) // rec
    if n < 3:
        return None
    raw = raw[:n * rec].reshape(n, rec)
    t = raw[:, :8].copy().view(np.float64).ravel()
    grid = raw[:, 8:].reshape(n, 32, 32)
    cols = [int((15 + 10 * i) / 100 * 32) for i in range(8)]
    bits = grid[:, 16, cols] > 128
    k = (bits * (1 << np.arange(7, -1, -1))).sum(axis=1)
    keep = [0] + [i for i in range(1, n) if k[i] != k[i - 1]]
    t, k = t[keep], k[keep]
    if len(t) < 3:
        return None
    dt = np.diff(t)
    dk = np.diff(k) % 256
    expected = np.maximum(1, np.round(dt / PERIOD)).astype(int)
    span = t[-1] - t[0]
    lost = int(np.maximum(0, expected - dk).sum())  # batidas do monitor sem quadro novo do fundo
    return dk.sum() / span * 1000.0, lost, int((np.round(dt / PERIOD) > 1).sum())


KEY = r'Software\Lovama\Fundo'


def set_marker(on):
    """Liga/desliga o marcador na cópia que já roda (a do mod): valor "Marcador" + a mensagem LvFundoChanged."""
    import winreg
    with winreg.CreateKey(winreg.HKEY_CURRENT_USER, KEY) as k:
        winreg.SetValueEx(k, 'Marcador', 0, winreg.REG_DWORD, 1 if on else 0)
    w = msg_window()
    if w:
        user32.PostMessageW(w, user32.RegisterWindowMessageW('LvFundoChanged'), 0, 0)


def main(argv):
    seconds = float(argv[argv.index('--segundos') + 1]) if '--segundos' in argv else 3.0
    minimize = '--sem-minimizar' not in argv
    # Com o mod ligado, mede a cópia dele (sem fechar nem abrir outra: o vigia do mod não entra na conta).
    # Sem o mod, roda uma cópia própria e a fecha no fim.
    own = None
    if msg_window():
        set_marker(True)
    else:
        own = subprocess.Popen([EXE], env=dict(os.environ, LVFUNDO_MARCADOR='1'))
        for _ in range(50):
            if msg_window():
                break
            time.sleep(0.1)
    pid = ctypes.c_ulong()
    user32.GetWindowThreadProcessId(msg_window(), ctypes.byref(pid))
    pid = pid.value
    time.sleep(1.0)
    shell = False
    try:
        if minimize:
            shell_call('MinimizeAll')
            shell = True
        time.sleep(1.5)
        w, h = user32.GetSystemMetrics(0), user32.GetSystemMetrics(1)
        cx, cy = w // 2, h - 90
        rec = os.path.join(os.environ.get('TEMP', '.'), 'lv-fundo-quadros.bin')
        c0 = cpu_ms(pid)
        subprocess.run([QUADROS, str(cx - 50), str(cy - 20), str(cx + 50), str(cy + 20), str(int(seconds * 1000)), rec],
                       stdout=subprocess.DEVNULL)
        c1 = cpu_ms(pid)
        shot = os.path.join(os.environ.get('TEMP', '.'), 'lv-fundo-tela.png')
        try:
            from PIL import ImageGrab
            ImageGrab.grab().save(shot)
        except Exception as e:  # noqa: BLE001
            shot = f'sem foto ({e})'
    finally:
        if shell:
            shell_call('UndoMinimizeALL')
        set_marker(False)
        if own:
            subprocess.run([EXE, '--sair'])
            own.wait(5)
    time.sleep(1.0)
    log = os.path.expandvars(r'%LOCALAPPDATA%\lv-fundo.log')
    tail = open(log, encoding='utf-8', errors='replace').read().splitlines()[-6:] if os.path.exists(log) else []
    r = analyze(rec)
    cpu = (c1 - c0) / seconds / 10.0 if c0 is not None and c1 is not None else None  # % de um núcleo
    for line in tail:
        print('  log:', line)
    if not r:
        print(f'fundo: nenhum quadro do marcador na tela (a área de trabalho apareceu?) · foto {shot} → RUIM')
        return 1
    fps, lost, recgaps = r
    ok = fps >= 170 and lost == 0
    print(f'fundo: {fps:.1f} fps na tela, {lost} batidas sem quadro novo (a gravação perdeu {recgaps} vezes, não conta), '
          f'CPU {cpu:.1f}% de um núcleo · '
          f'foto {shot} → {"OK" if ok else "RUIM"}')
    return 0 if ok else 1


if __name__ == '__main__':
    tela.livre()
    sys.exit(main(sys.argv[1:]))
