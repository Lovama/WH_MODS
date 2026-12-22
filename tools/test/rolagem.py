"""A captura com rolagem da Captura (lv) instalada: abre uma página de verdade no Edge (perfil descartável), captura e
compara a imagem com a página, linha por linha.

  python tools/test/rolagem.py [--fica]

~40 s. PC livre: toma a tela, o mouse e a roda. A página tem faixas numeradas em binário na esquerda, um cabeçalho preso e
rolagem suave: cada faixa tem de aparecer uma vez só, na ordem e na altura certa. A foto fica em %TEMP%\\lv-captura.
"""
import ctypes, ctypes.wintypes as w, os, shutil, subprocess, sys, tempfile, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import captura as c
import tela
from PIL import Image

u = c.u
BANDS, BAND, HEAD = 120, 60, 50


def page(fixed):
    rows = ''.join(
        f'<div class=r><i>{"".join(f"<b class=v{i >> k & 1}></b>" for k in range(8))}</i>Linha {i}: {"lorem ipsum dolor sit amet " * (i % 4 + 1)}</div>'
        for i in range(BANDS))
    head = '<header>Cabeçalho preso</header>' if fixed else ''
    return f'''<meta charset=utf-8><title>LV rolagem</title><style>
html{{scroll-behavior:smooth}}body{{margin:0;background:#202020;color:#ddd;font:14px Segoe UI;padding-top:{HEAD if fixed else 0}px}}
header{{z-index:9;position:fixed;top:0;left:0;right:0;height:{HEAD}px;background:#264;line-height:{HEAD}px;padding-left:200px}}
.r{{height:{BAND}px;box-sizing:border-box;border-bottom:1px solid #444;line-height:{BAND}px;padding-left:200px;position:relative;overflow:hidden}}
i{{position:absolute;left:0;top:10px}}b{{display:inline-block;width:16px;height:40px}}.v0{{background:#00f}}.v1{{background:#f00}}</style>{head}{rows}'''


def click(index, seps):
    s, sw = u.GetDpiForSystem() / 96, u.GetSystemMetrics(0)
    u.SetCursorPos(round(sw / 2 + (-278 + 6 + index * 38 + seps * 13 + 18) * s), round(46 * s))
    time.sleep(.15)
    u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
    time.sleep(.2)


def bands(im, x0):
    """Os números das faixas, de cima para baixo, com a altura em que começam."""
    out, y = [], 0
    def bit(x, y):
        r, g, b = im.getpixel((x, y))[:3]
        return 1 if r > 150 and b < 100 else 0 if b > 150 and r < 100 else None
    while y < im.height:
        v = [bit(x0 + 8 + 16 * k, y) for k in range(8)]
        if None in v:
            y += 1
            continue
        top = y
        while y < im.height and [bit(x0 + 8 + 16 * k, y) for k in range(8)] == v:
            y += 1
        if y - top >= 30:
            out.append((sum(b << k for k, b in enumerate(v)), top))
    return out


def run(name, fixed, stop_early=False):
    folder = tempfile.mkdtemp(prefix='lv-rolagem')
    html = os.path.join(folder, 'p.html')
    open(html, 'w', encoding='utf-8').write(page(fixed))
    edge = os.path.expandvars(r'%ProgramFiles(x86)%\Microsoft\Edge\Application\msedge.exe')
    proc = subprocess.Popen([edge, f'--user-data-dir={folder}\\perfil', '--no-first-run', '--no-default-browser-check', '--disable-sync',
                             '--do-not-de-elevate', f'--app=file:///{html}'.replace('\\', '/'), '--window-size=1000,900', '--window-position=300,80'])
    old = c.photos()
    try:
        hwnd = c.wait(lambda: u.FindWindowW(None, 'LV rolagem'), 15)
        c.check(bool(hwnd), f'{name}: a página abriu')
        if not hwnd:
            return
        time.sleep(2)
        u.ShowWindow(hwnd, 9)
        u.SetWindowPos(hwnd, w.HWND(-1), 300, 80, 1000, 900, 0x10)  # Por cima: um teste não pode tomar a frente sozinho.
        time.sleep(.8)
        r = w.RECT()
        u.GetClientRect(hwnd, ctypes.byref(r))
        p = w.POINT(0, 0)
        u.ClientToScreen(hwnd, ctypes.byref(p))
        u.WindowFromPoint.restype, u.GetAncestor.restype = w.HWND, w.HWND
        if u.GetAncestor(w.HWND(u.WindowFromPoint(w.POINT(p.x + r.right // 2, p.y + r.bottom // 2))), 2) != hwnd:
            return c.check(False, f'{name}: a página ficou coberta; não rolei nada')
        c.bar()
        click(3, 0)   # Rolagem.
        t = time.time()
        if stop_early:
            click(4, 1)  # Recorte: só o miolo da página.
            c.drag(p.x + 4, p.y + 120, p.x + r.right - 40, p.y + r.bottom - 30)
            time.sleep(3)
            u.SetCursorPos(p.x + 60, p.y + 60)  # O dono mexeu o mouse.
        else:
            u.SetCursorPos(p.x + r.right // 2, p.y + r.bottom // 2)
            time.sleep(.2)
            u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
        new = c.wait(lambda: c.photos() - old, 60)
        took = time.time() - t
        c.check(bool(new), f'{name}: salvou')
        if not new:
            return
        time.sleep(1.2)
        path = os.path.join(c.OUT, f'rolagem-{name.replace(" ", "-")}.png')
        shutil.move(next(iter(new)), path)
        im = Image.open(path).convert('RGB')
        # Onde as faixas começam na imagem.
        x0 = next((x for x in range(0, 40) for y in range(0, min(im.height, 400), 7) if (q := im.getpixel((x, y)))[2] > 200 and q[0] < 60 or q[0] > 200 and q[2] < 60), None)
        got = bands(im, x0) if x0 is not None else []
        ids = [i for i, _ in got]
        steps = {b - a for (_, a), (_, b) in zip(got, got[1:])}
        print(f'     {im.width} × {im.height}, {len(ids)} faixas ({ids[0] if ids else "-"} a {ids[-1] if ids else "-"}), distâncias {sorted(steps)}, {took:.1f} s')
        c.check(ids == list(range(ids[0], ids[0] + len(ids))) if ids else False, f'{name}: cada faixa uma vez, na ordem')
        c.check(all(BAND - 1 <= d <= BAND + 1 for d in steps) and len(ids) > 3, f'{name}: sem salto nem repetição na emenda')
        if stop_early:
            c.check(len(ids) < BANDS, f'{name}: parou quando o mouse mexeu')
        else:
            c.check(ids[:1] == [0] and ids[-1:] == [BANDS - 1], f'{name}: do começo ao fim')
    finally:
        if '--fica' not in sys.argv:
            subprocess.run(['taskkill', '/PID', str(proc.pid), '/T', '/F'], capture_output=True)
            time.sleep(.8)
            shutil.rmtree(folder, ignore_errors=True)


def main():
    tela.acordar()
    tela.livre()
    os.makedirs(c.OUT, exist_ok=True)
    kept, at = c.clip_save(), w.POINT()
    u.GetCursorPos(ctypes.byref(at))
    try:
        run('janela', False)
        run('cabeçalho preso', True)
        run('recorte interrompido', False, True)
    finally:
        c.clip_put(kept)
        u.SetCursorPos(at.x, at.y)
    print('rolagem →', 'OK' if not c.bad else f'RUIM ({c.bad})')
    return c.bad


if __name__ == '__main__':
    sys.exit(main())
