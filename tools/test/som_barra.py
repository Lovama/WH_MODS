"""O sinal de som ao lado do risco da barra: um programa de teste toca (inaudível), cala, volta, vai para a frente e para.

  python tools/test/som_barra.py      ~20 s, PC livre. Fotos do botão em %TEMP%\\lv-som-barra.png (uma linha por passo, 8x)
"""
import ctypes, ctypes.wintypes as w, math, os, struct, subprocess, sys, tempfile, time, wave

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import avisos as a
import tela
from PIL import Image, ImageGrab

u = a.u
CHILD = a.CHILD.replace("sys.stdin.readline(); t.after(0, t.destroy)", "sys.stdin.readline(); winsound.PlaySound(None, 0); sys.stdin.readline(); winsound.PlaySound(sys.argv[1], 9 | 131072); sys.stdin.readline(); t.after(0, t.destroy)")


def main():
    tela.acordar()
    tela.livre()
    u.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
    wav = os.path.join(tempfile.gettempdir(), 'lv-quase-silencio.wav')
    with wave.open(wav, 'wb') as f:
        f.setparams((1, 2, 48000, 48000, 'NONE', ''))
        f.writeframes(b''.join(struct.pack('<h', round(24 * math.sin(i * .05))) for i in range(48000)))
    old = w.POINT()
    u.GetCursorPos(ctypes.byref(old))
    child = subprocess.Popen([sys.executable, '-c', CHILD, wav], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
    child.stdout.readline()
    rows = []

    def say():
        child.stdin.write('\n')
        child.stdin.flush()
    try:
        time.sleep(.6)
        x, y, width, height = next(b for i, b in a.find_buttons().items() if 'python' in i.lower())
        bottom = u.GetSystemMetrics(1)

        def film(name, seconds=.6, n=8):
            shots, start = [], time.time()
            while time.time() - start < seconds:
                u.SetCursorPos(300, bottom - 2)
                shots.append(ImageGrab.grab((x, y, x + width, y + height)).convert('RGB'))
            rows.append((name, [shots[i * (len(shots) - 1) // (n - 1)] for i in range(n)]))
            return shots[-1]

        def sign(im):
            """Altura de cada coluna acesa à direita do risco, na faixa de baixo do botão."""
            dark = im.getpixel((2, height - 8))
            band = [[max(abs(p - q) for p, q in zip(im.getpixel((c, r)), dark)) > 45 for r in range(height - 12, height)] for c in range(width)]
            low = [c for c in range(width) if any(band[c][-6:])]
            return low, band
        still = film('parado')
        say()
        playing = film('toca', 1.4)
        a.check(len(sign(playing)[0]) > len(sign(still)[0]) + 3, f'tocando: o sinal aparece ({len(sign(still)[0])} → {len(sign(playing)[0])} colunas acesas)')
        middle = (y + height // 2) << 16 | (x + width // 2)
        u.PostMessageW(a.card(), 0x8000 + 0x510, 0, middle)
        muted = film('calado', 1.2)
        a.check(ImageChanged(playing, muted), 'calado: muda para pontos')
        u.PostMessageW(a.card(), 0x8000 + 0x510, 0, middle)
        film('volta', 1.2)
        u.SetCursorPos(x + width // 2, y + height // 2)
        time.sleep(.3)
        u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
        front = film('para a frente', .8)
        say()
        gone = film('para', 3.2)
        a.check(len(sign(gone)[0]) < len(sign(front)[0]) - 3, f'parou: o sinal some ({len(sign(front)[0])} → {len(sign(gone)[0])})')
        say()
        again = film('toca de novo', 1.4)
        a.check(len(sign(again)[0]) > len(sign(gone)[0]) + 3, f'de novo, sem abrir outro programa: volta ({len(sign(gone)[0])} → {len(sign(again)[0])})')
    finally:
        u.SetCursorPos(old.x, old.y)
        for _ in range(4):
            if child.poll() is None:
                say()
        try:
            child.wait(3)
        except subprocess.TimeoutExpired:
            child.kill()
    if rows:
        k = 4
        out = Image.new('RGB', (8 * (width * k + 6), len(rows) * (height * k + 6)))
        for r, (_, shots) in enumerate(rows):
            for c, s in enumerate(shots):
                out.paste(s.resize((width * k, height * k), Image.NEAREST), (c * (width * k + 6), r * (height * k + 6)))
        out.save(os.path.join(tempfile.gettempdir(), 'lv-som-barra.png'))
        print('     linhas da foto:', ', '.join(n for n, _ in rows))
    print('som na barra →', 'OK' if not a.bad else f'RUIM ({a.bad})')
    return a.bad


def ImageChanged(p, q):
    return sum(abs(m - n) for s, t in zip(p.get_flattened_data(), q.get_flattened_data()) for m, n in zip(s, t)) > 600


if __name__ == '__main__':
    sys.exit(main())
