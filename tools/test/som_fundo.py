"""O sinal de som continua aparecendo quando o Windows recicla os botões da barra? (P-049) Não usa mouse, teclado nem primeiro plano.

  python tools/test/som_fundo.py [vezes]      ~5 s por vez (padrão 8). A barra precisa estar à vista (não escondida)

Cada vez: um programa novo, minimizado, toca um som quase mudo; o sinal tem de aparecer ao lado do risco dele e sumir com ele.
"""
import ctypes, math, os, struct, subprocess, sys, tempfile, time, wave

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela
from PIL import Image, ImageChops, ImageGrab

sys.stdout.reconfigure(encoding='utf-8')
KID = r'''
import sys, time, tkinter, winsound
t = tkinter.Tk(); t.withdraw(); t.title('lv teste'); t.iconify(); t.update()
def play(): winsound.PlaySound(sys.argv[1], 9 | 131072)
t.after(1200, lambda: print('mudo', flush=True)); t.after(1500, play); t.after(3300, t.destroy); t.mainloop()
'''


def main():
    tela.acordar()
    ctypes.WinDLL('user32').SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
    wav = os.path.join(tempfile.gettempdir(), 'lv-quase-silencio.wav')
    with wave.open(wav, 'wb') as f:
        f.setparams((1, 2, 48000, 48000, 'NONE', ''))
        f.writeframes(b''.join(struct.pack('<h', round(24 * math.sin(i * .05))) for i in range(48000)))
    screen = ImageGrab.grab()
    box = (screen.width // 4, screen.height - 12, screen.width * 3 // 4, screen.height - 4)
    grab = lambda: ImageGrab.grab(box).convert('L')  # noqa: E731
    info = subprocess.STARTUPINFO(dwFlags=1, wShowWindow=7)  # Minimizado, sem tomar a frente.
    bad, strips = 0, []
    for i in range(int(sys.argv[1]) if len(sys.argv) > 1 else 8):
        kid = subprocess.Popen([sys.executable, '-c', KID, wav], stdout=subprocess.PIPE, startupinfo=info)
        kid.stdout.readline()
        before = grab()
        time.sleep(1.5)
        after = grab()
        kid.wait(8)
        # Só dentro da barra: ao lado dela o fundo animado também muda.
        bar = [x for x in range(before.width) if before.crop((x, 0, x + 1, before.height)).getextrema()[0] >= 16]
        change = ImageChops.difference(before, after).point(lambda v: 255 * (v > 40))
        change.paste(0, (0, 0, bar[0], change.height))
        change.paste(0, (bar[-1] + 1, 0, change.width, change.height))
        found = change.getbbox()
        ok = bool(found) and 5 <= found[2] - found[0] <= 12
        bad += not ok
        strips += [before, after]
        print(f'{"ok  " if ok else "RUIM"} {i + 1}: o que mudou na faixa do risco: {found}')
        time.sleep(1)
    out = Image.new('L', (strips[0].width, len(strips) * 10))
    for i, s in enumerate(strips):
        out.paste(s, (0, i * 10))
    out.save(os.path.join(tempfile.gettempdir(), 'lv-som-fundo.png'))
    print('som na barra, botões reciclados →', 'OK' if not bad else f'RUIM ({bad})')
    return bad


if __name__ == '__main__':
    sys.exit(main())
