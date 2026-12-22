"""Fiscal de animação na tela: grava cada quadro composto pelo DWM numa região (bin/quadros.exe, Duplicação
da Área de Trabalho, no ritmo do monitor), dispara a animação e julga a curva numa linha, OK ou RUIM.

  python tools/test/animacao.py <x0,y0,x1,y1> [--ms 1500] [--antes 300] -- <comando que dispara>
  python tools/test/animacao.py <x0,y0,x1,y1> --arquivo <gravação.bin>        (só julga uma gravação)

Exemplo (o Aviso de vidro num build de teste sem WDA_EXCLUDEFROMCAPTURE):
  python tools/test/animacao.py 760,880,1160,1000 --ms 900 -- python -c "import ctypes;..."

O que confere (as regras do dono):
  fps        quadros novos por segundo durante a animação (o monitor é de 180 Hz; tolera 170)
  perdidos   intervalos acima de 1,5 quadro no meio dela
  mola       passou do ponto final (> 3%) ou voltou depois de chegar (bounce)
  curva      devagar-rápido-devagar: o terço do meio anda mais que cada ponta (EaseInOut)
  duração    do primeiro 1% ao último 99% do caminho
Janelas com WDA_EXCLUDEFROMCAPTURE (os cartões de vidro) não aparecem na duplicação: para medi-los, um build
de teste sem isso. O progresso é a projeção de cada quadro no caminho do primeiro ao último (32×32 em cinza):
vale para fade e deslize. A região deve pegar só a animação (o resto parado).
"""
import os
import subprocess
import sys
import time

import numpy as np

import tela

HERE = os.path.dirname(os.path.abspath(__file__))
EXE = os.path.join(HERE, 'bin', 'quadros.exe')
PERIOD = 1000.0 / 179.961  # o monitor do dono


def load(path):
    raw = np.fromfile(path, dtype=np.uint8)
    rec = 8 + 1024
    n = len(raw) // rec
    raw = raw[:n * rec].reshape(n, rec)
    t = raw[:, :8].copy().view(np.float64).ravel()
    f = raw[:, 8:].astype(np.float64)
    return t, f


def judge(t, f):
    if len(t) < 3:
        return False, f'só {len(t)} quadros gravados (nada mudou na região?)'
    f0 = f[0]
    tail = f[t >= t[-1] - max(80.0, (t[-1] - t[0]) * 0.1)]
    fe = np.median(tail, axis=0)
    d = fe - f0
    dd = float(d @ d)
    if dd < 50.0:
        return False, 'a região quase não mudou do começo ao fim (a animação está nela? voltou ao início?)'
    p = (f - f0) @ d / dd
    try:
        s = int(np.argmax(p > 0.01))
        e = int(np.argmax(p > 0.99))
    except ValueError:
        return False, 'não achei o começo e o fim'
    if e <= s:
        e = int(np.argmax(p >= p.max() - 1e-9))
    dur = t[e] - t[s]
    if dur <= 0:
        return False, 'a animação foi instantânea (um quadro)'
    span = t[s:e + 1]
    gaps = np.diff(span)
    fps = (len(span) - 1) / dur * 1000.0 if len(span) > 1 else 0
    drops = int((gaps > 1.5 * PERIOD).sum())
    over = float(p[s:].max())
    after = p[e:]
    bounce = bool(len(after) and after.min() < 0.95 and over > 0.99)
    # Curva: progresso ao longo do tempo normalizado, em terços.
    u = (t - t[s]) / dur

    def at(x):
        return float(np.interp(x, u[s:e + 1], p[s:e + 1]))
    a, b = at(1 / 3), at(2 / 3)
    first, mid, last = a - p[s], b - a, p[e] - b
    ease = mid > 1.3 * first and mid > 1.3 * last
    ok = fps >= 170 and drops == 0 and over <= 1.03 and not bounce and ease
    parts = [f'{fps:.0f} fps', f'{drops} perdidos', f'duração {dur:.0f} ms',
             f'terços {first:.2f}/{mid:.2f}/{last:.2f} ({"devagar-rápido-devagar" if ease else "NÃO é EaseInOut"})',
             f'pico {over:.2f}' + (' (passou do ponto)' if over > 1.03 else '') + (' (voltou: mola)' if bounce else '')]
    return ok, ' · '.join(parts)


def main(argv):
    if not argv or argv[0].startswith('-'):
        print(__doc__)
        return 2
    region = argv[0]
    ms, before, path = 1500, 300, None
    cmd = []
    if '--' in argv:
        cmd = argv[argv.index('--') + 1:]
        argv = argv[:argv.index('--')]
    if '--ms' in argv:
        ms = int(argv[argv.index('--ms') + 1])
    if '--antes' in argv:
        before = int(argv[argv.index('--antes') + 1])
    if '--arquivo' in argv:
        path = argv[argv.index('--arquivo') + 1]
    else:
        path = os.path.join(os.environ.get('TEMP', '.'), 'lv-animacao.bin')
        x0, y0, x1, y1 = region.split(',')
        rec = subprocess.Popen([EXE, x0, y0, x1, y1, str(ms + before), path], stdout=subprocess.PIPE, text=True)
        time.sleep(before / 1000.0)
        if cmd:
            subprocess.run(cmd)
        rec.wait(ms / 1000.0 + 10)
    t, f = load(path)
    ok, text = judge(t, f)
    print(f'animação: {text} → {"OK" if ok else "RUIM"}')
    return 0 if ok else 1


if __name__ == '__main__':
    tela.acordar()
    sys.exit(main(sys.argv[1:]))
