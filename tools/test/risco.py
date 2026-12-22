"""O risco do app na barra muda de tamanho liso? Minimiza e traz de volta um programa de teste e mede a largura do risco quadro a quadro.

  python tools/test/risco.py      ~10 s, PC livre. Bom: a largura só desce ou só sobe, sem passar do tamanho maior
"""
import ctypes, ctypes.wintypes as w, os, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import avisos as a
import tela
from PIL import ImageGrab

u = a.u
tela.acordar(), tela.livre()
u.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
old = w.POINT()
u.GetCursorPos(ctypes.byref(old))
child = subprocess.Popen([sys.executable, '-c', a.CHILD, a.silence()], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
child.stdout.readline()
try:
    time.sleep(.6)
    x, y, width, height = next(b for i, b in a.find_buttons().items() if 'python' in i.lower())
    for step in ('perde a frente', 'volta', 'perde a frente', 'volta'):
        u.SetCursorPos(x + width // 2, y + height // 2)
        time.sleep(.5)
        u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
        start, seen = time.time(), []
        while time.time() - start < .6:
            im = ImageGrab.grab((x, y + height - 6, x + width, y + height)).convert('RGB')
            row = max((sum(max(abs(p - q) for p, q in zip(im.getpixel((c, r)), im.getpixel((1, r)))) > 60 for c in range(width)), r) for r in range(im.height))[0]
            seen.append((round((time.time() - start) * 1000), row))
        line = [s for i, s in enumerate(seen) if not i or s[1] != seen[i - 1][1]]
        a.check(max(s[1] for s in seen) <= max(seen[0][1], seen[-1][1]) + 1, f'{step}: {len(seen)} fotos; ' + ' '.join(f'{t}ms={n}' for t, n in line))
finally:
    u.SetCursorPos(old.x, old.y)
    child.stdin.write('\n\n')
    child.stdin.flush()
    try:
        child.wait(3)
    except subprocess.TimeoutExpired:
        child.kill()
print('risco →', 'OK' if not a.bad else f'RUIM ({a.bad})')
sys.exit(a.bad)
