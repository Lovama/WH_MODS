"""A Captura (lv) instalada, do começo ao fim, com o mouse e o teclado simulados: recorta, desenha, copia, salva e fixa.

  python tools/test/captura.py

~15 s. PC livre: toma a tela, o mouse e o teclado. O atalho não entra (o mod ignora teclas simuladas: a barra abre por
mensagem). A área de transferência é guardada e devolvida; as fotos do teste saem de Imagens\\Capturas para o %TEMP%.
"""
import ctypes, ctypes.wintypes as w, glob, os, shutil, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela
from PIL import Image, ImageGrab

sys.stdout.reconfigure(encoding='utf-8')
u, k = ctypes.WinDLL('user32', use_last_error=True), ctypes.WinDLL('kernel32')
u.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
for f, r, a in ((u.GetClipboardData, w.HANDLE, [w.UINT]), (u.SetClipboardData, w.HANDLE, [w.UINT, w.HANDLE]), (k.GlobalLock, ctypes.c_void_p, [w.HANDLE]),
                (k.GlobalUnlock, w.BOOL, [w.HANDLE]), (k.GlobalSize, ctypes.c_size_t, [w.HANDLE]), (k.GlobalAlloc, w.HANDLE, [w.UINT, ctypes.c_size_t]),
                (u.FindWindowW, w.HWND, [w.LPCWSTR, w.LPCWSTR]), (u.GetForegroundWindow, w.HWND, [])):
    f.restype, f.argtypes = r, a
GDI = {2, 3, 9, 14, 0x80, 0x82, 0x83, 0x8E}  # Alças que não são memória: o Windows refaz as de imagem a partir do DIB.
OUT = os.path.join(os.environ['TEMP'], 'lv-captura')
bad = 0


def check(ok, what):
    global bad
    bad += not ok
    print('ok  ' if ok else 'RUIM', what, flush=True)


def clip_open():
    for _ in range(20):
        if u.OpenClipboard(None):
            return True
        time.sleep(.05)


def clip_save():
    out, f = [], 0
    if clip_open():
        while f := u.EnumClipboardFormats(f):
            if f in GDI or 0x200 <= f <= 0x3FF:
                continue
            h = u.GetClipboardData(f)
            p = h and k.GlobalLock(h)
            if p:
                out.append((f, ctypes.string_at(p, k.GlobalSize(h))))
                k.GlobalUnlock(h)
        u.CloseClipboard()
    return out


def clip_put(data):
    if not clip_open():
        return False
    u.EmptyClipboard()
    for f, b in data:
        h = k.GlobalAlloc(2, len(b))
        ctypes.memmove(k.GlobalLock(h), b, len(b))
        k.GlobalUnlock(h)
        u.SetClipboardData(f, h)
    u.CloseClipboard()
    return True


def drag(x0, y0, x1, y1, n=30):
    u.SetCursorPos(x0, y0)
    time.sleep(.03)
    u.mouse_event(2, 0, 0, 0, 0)
    for i in range(1, n + 1):
        u.SetCursorPos(x0 + (x1 - x0) * i // n, y0 + (y1 - y0) * i // n)
        time.sleep(.006)
    u.mouse_event(4, 0, 0, 0, 0)
    time.sleep(.15)


def key(*codes):
    # Uma tecla que cai em outro programa faz estrago (o Esc interrompe o Claude): só com a barra na frente.
    if u.GetForegroundWindow() != u.FindWindowW('CaptureBarLv', None):
        raise SystemExit('RUIM: a barra perdeu a frente; o teste parou')
    for c in codes:
        u.keybd_event(c, 0, 0, 0)
    for c in reversed(codes):
        u.keybd_event(c, 0, 2, 0)
    time.sleep(.12)


def visible(cls):
    h = u.FindWindowW(cls, None)
    return h if h and u.IsWindowVisible(h) else None


def wait(what, s=2.5):
    t = time.time()
    while time.time() - t < s:
        if r := what():
            return r
        time.sleep(.03)


def photos():
    return {p for b in (os.path.expanduser('~\\Pictures'), os.path.expanduser('~\\Imagens'), os.path.expandvars('%OneDrive%\\Imagens'),
                        os.path.expandvars('%OneDrive%\\Pictures')) for p in glob.glob(b + '\\Capturas\\*.png')}


def bar():
    u.PostMessageW(u.FindWindowW('CaptureBarLv', None), 0x8000 + 0x801, 0, 0)
    ok = wait(lambda: visible('CaptureBarLv'))
    time.sleep(.3)
    return ok


def main():
    tela.acordar()
    tela.livre()
    os.makedirs(OUT, exist_ok=True)
    kept, front, at = clip_save(), u.GetForegroundWindow(), w.POINT()
    u.GetCursorPos(ctypes.byref(at))
    old = photos()
    area = (500, 300, 1100, 700)
    try:
        plain = ImageGrab.grab(area).convert('RGB')
        check(bar() and u.GetForegroundWindow() == u.FindWindowW('CaptureBarLv', None), 'a barra abre com a frente')
        drag(*area)
        check(visible('CaptureBarLv'), 'o recorte abre o editor')
        key(ord('R'))
        drag(600, 380, 800, 520)
        key(0x1B)
        key(ord('T'))
        u.SetCursorPos(900, 600)
        u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
        time.sleep(.1)
        for c in 'TESTE':
            key(ord(c))
        key(0x1B), key(0x1B)
        key(0x0D)
        check(wait(lambda: not visible('CaptureBarLv')), 'Enter fecha')
        time.sleep(.8)
        check(u.GetForegroundWindow() == front, 'a janela de antes volta para a frente')
        new = photos() - old
        check(len(new) == 1, 'salva um arquivo')
        im = Image.open(next(iter(new))).convert('RGB') if new else plain
        im.load()
        for p in new:
            shutil.move(p, os.path.join(OUT, 'desenho.png'))
        check(abs(im.width - 600) <= 1 and abs(im.height - 400) <= 1, f'no tamanho do recorte {im.size}')
        ink = [max(p) - min(p) > 80 for p in (im.getpixel(q) for q in ((200, 80), (200, 220), (100, 150), (300, 150)))]
        check(all(ink), 'o retângulo está na foto, no lugar certo')
        text = im.crop((400, 285, 460, 320)).get_flattened_data()
        check(sum(max(p) - min(p) > 80 for p in text) > 60, 'o texto também')
        got = ImageGrab.grabclipboard()
        check(got is not None and got.size == im.size, 'a mesma foto está na área de transferência')
        # Ctrl+F: fixada na tela, exatamente onde estava.
        bar()
        drag(*area)
        key(0x11, ord('F'))
        pin = wait(lambda: visible('CaptureBarLv.Pin'))
        time.sleep(.6)
        check(bool(pin), 'Ctrl+F fixa a foto')
        if pin:
            r = w.RECT()
            u.GetWindowRect(pin, ctypes.byref(r))
            check(abs(r.left - 500) <= 1 and abs(r.top - 300) <= 1, 'no mesmo lugar da tela')
            drag(800, 500, 900, 560)
            u.GetWindowRect(pin, ctypes.byref(r))
            check(abs(r.left - 600) <= 4 and abs(r.top - 360) <= 4, f'arrasta ({r.left}, {r.top})')
            u.mouse_event(0x800, 0, 0, 120, 0)
            time.sleep(.2)
            u.GetWindowRect(pin, ctypes.byref(r))
            check(r.right - r.left > 640, f'a roda aumenta ({r.right - r.left})')
            u.mouse_event(8, 0, 0, 0, 0), u.mouse_event(0x10, 0, 0, 0, 0)
            check(wait(lambda: not u.IsWindow(pin)), 'o botão direito fecha')
        for p in photos() - old:
            shutil.move(p, os.path.join(OUT, 'fixada.png'))
        # Ctrl ao soltar: direto, sem editor.
        bar()
        u.keybd_event(0x11, 0, 0, 0)
        drag(*area)
        u.keybd_event(0x11, 0, 2, 0)
        check(wait(lambda: photos() - old) and wait(lambda: not visible('CaptureBarLv')), 'Ctrl ao soltar salva direto')
        time.sleep(.3)
        for p in photos() - old:
            shutil.move(p, os.path.join(OUT, 'direta.png'))
        # Conta-gotas: o 11º botão (LayoutBar). A cor do pixel do meio da tela vira texto; antes, 300 movimentos.
        bar()
        s, sw = u.GetDpiForSystem() / 96, u.GetSystemMetrics(0)
        u.SetCursorPos(round(sw / 2 + (-278 + 6 + 10 * 38 + 3 * 13 + 18) * s), round(46 * s))
        time.sleep(.1)
        u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
        for i in range(300):
            u.SetCursorPos(600 + i, 300 + i // 2)
            time.sleep(.001)
        time.sleep(.3)
        x, y = 900, 450
        u.SetCursorPos(x, y)
        want = '#%02X%02X%02X' % ImageGrab.grab((x, y, x + 1, y + 1)).convert('RGB').getpixel((0, 0))
        time.sleep(.2)
        u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)

        def text():
            t = ''
            if clip_open():
                if h := u.GetClipboardData(13):
                    t = ctypes.wstring_at(k.GlobalLock(h))
                    k.GlobalUnlock(h)
                u.CloseClipboard()
            return t.upper()
        check(wait(lambda: text() == want), f'o conta-gotas copia a cor ({want}, copiou {text()[:9]!r})')
        if visible('CaptureBarLv'):
            u.PostMessageW(u.FindWindowW('CaptureBarLv', None), 0x8000 + 0x802, 0, 0)
        wait(lambda: not visible('CaptureBarLv'))
        time.sleep(.3)
        # Esc.
        bar()
        drag(*area)
        key(0x1B)
        check(wait(lambda: not visible('CaptureBarLv')), 'Esc descarta')
        time.sleep(.3)
        check(not photos() - old, 'e nada é salvo')
    finally:
        u.keybd_event(0x11, 0, 2, 0)
        for _ in range(4):
            if visible('CaptureBarLv'):
                u.PostMessageW(u.FindWindowW('CaptureBarLv', None), 0x8000 + 0x802, 0, 0)
                time.sleep(.2)
        check(clip_put(kept), f'área de transferência devolvida ({len(kept)} formatos)')
        u.SetCursorPos(at.x, at.y)
    print('captura →', 'OK' if not bad else f'RUIM ({bad})')
    return bad


if __name__ == '__main__':
    sys.exit(main())
