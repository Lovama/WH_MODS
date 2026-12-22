"""O vídeo e o GIF da Captura (lv) instalada saem com as cores certas? Grava as janelas do cores.exe e confere os pontos.

  python tools/test/gravacao.py          (antes: tools/test/build.sh cores)

~20 s. PC livre: toma a tela e o mouse. Os arquivos do teste saem de Vídeos\\Capturas para o %TEMP%\\lv-captura. ffmpeg do WinGet só
para ler o vídeo.
"""
import ctypes, ctypes.wintypes as w, glob, json, os, shutil, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import captura as c
import tela
from PIL import Image

u = c.u
PLAIN = [(0,) * 3, (16,) * 3, (32,) * 3, (64,) * 3, (128,) * 3, (192,) * 3, (250,) * 3, (255,) * 3, (255, 0, 0), (0, 255, 0), (120, 60, 200)]


def files():
    return {p for b in (os.path.expanduser('~\\Videos'), os.path.expandvars('%OneDrive%\\Videos'), os.path.expandvars('%OneDrive%\\Vídeos'))
            for e in ('mp4', 'gif') for p in glob.glob(f'{b}\\Capturas\\*.{e}')}


def click(index):
    s, sw = u.GetDpiForSystem() / 96, u.GetSystemMetrics(0)
    u.SetCursorPos(round(sw / 2 + (-278 + 6 + index * 38 + 18) * s), round(46 * s))
    time.sleep(.15)
    u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
    time.sleep(.2)


def run(kind, index, hdr):
    """Só a janela comum (tem de sair idêntica) ou as duas (a HDR não pode estourar)."""
    show = subprocess.Popen([os.path.join(os.path.dirname(os.path.abspath(__file__)), 'bin', 'cores.exe'), 'mostra', '9'], stdout=subprocess.DEVNULL)
    old = files()
    try:
        time.sleep(1.2)
        c.bar()
        click(index)
        c.drag(200, 200, 200 + 11 * 56, 200 + (210 if hdr else 100))
        u.SetCursorPos(1500, 800)
        time.sleep(3)
        u.PostMessageW(u.FindWindowW('CaptureBarLv', None), 0x8000 + 0x801, 0, 0)  # O atalho de novo: para.
        new = c.wait(lambda: files() - old, 10)
        c.wait(lambda: not (h := c.visible('CaptureBarLv.Pill')) or False, 1)
        time.sleep(1.5)
        c.check(bool(new), f'{kind}: salvou')
        if not new:
            return
        path = os.path.join(c.OUT, f'cores{"-hdr" if hdr else ""}.{kind}')
        shutil.move(next(iter(new)), path)
        if kind == 'mp4' and not hdr:
            s = json.loads(subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'v', '-show_streams', '-of', 'json', path], capture_output=True, text=True).stdout)['streams'][0]
            tags = [s.get(k) for k in ('color_range', 'color_space', 'color_transfer', 'color_primaries')]
            c.check(tags == ['tv', 'bt709', 'bt709', 'bt709'], f'mp4: diz de que cores se trata {tags}')
        png = path + '.png'
        subprocess.run(['ffmpeg', '-y', '-v', 'error', '-ss', '1.5', '-i', path, '-frames:v', '1', '-update', '1', png])
        im = Image.open(png).convert('RGB')
        got = [im.getpixel((i * 56 + 28, 50)) for i in range(11)]
        worst = max(abs(a - b) for p, q in zip(got, PLAIN) for a, b in zip(p, q))
        print('     comum:', got)
        if not hdr:
            c.check(worst <= (6 if kind == 'mp4' else 40), f'{kind}: a janela comum sai igual (maior diferença {worst})')
        else:
            tone = [im.getpixel((i * 56 + 28, 160)) for i in range(8)]
            print('     HDR:  ', tone)
            c.check(tone[2][1] < tone[3][1] < tone[4][1] or kind == 'gif', f'{kind}: tons acima do branco separados')
            c.check(tone[5][0] - tone[5][1] > 50, f'{kind}: o laranja HDR continua laranja')
    finally:
        show.terminate()
        time.sleep(.3)


def main():
    tela.acordar()
    tela.livre()
    os.makedirs(c.OUT, exist_ok=True)
    kept, at = c.clip_save(), w.POINT()
    u.GetCursorPos(ctypes.byref(at))
    try:
        for kind, index in (('mp4', 1), ('gif', 2)):
            for hdr in (False, True):
                run(kind, index, hdr)
    finally:
        c.clip_put(kept)
        u.SetCursorPos(at.x, at.y)
    print('gravação →', 'OK' if not c.bad else f'RUIM ({c.bad})')
    return c.bad


if __name__ == '__main__':
    sys.exit(main())
