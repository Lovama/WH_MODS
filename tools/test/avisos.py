"""Os Avisos de vidro instalados, no PC de verdade.

  python tools/test/avisos.py brilho        +1, +1, −2 no brilho e o que o monitor diz; em segundo plano, ~10 s
  python tools/test/avisos.py app [nome]    Ctrl + roda sobre um app (padrão Opera, que precisa estar aberto) e sobre um
                                            programa que ainda não tocou nada; o cartão fica acima da miniatura? ~15 s, PC livre

  python tools/test/avisos.py calar         Ctrl + clique do meio sobre um programa de teste, calado e tocando; ~15 s, PC livre
  python tools/test/avisos.py pesado [min]  um programa gasta 2 núcleos em segundo plano: o cartão aparece? (padrão 6 min, o mod avisa em 5)

Tudo volta ao que era. O brilho com monitor falso (que apaga e volta): brilho.py.
"""
import ctypes, ctypes.wintypes as w, os, re, subprocess, sys, tempfile, time, wave

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.stdout.reconfigure(encoding='utf-8')
import tela

u, dx = ctypes.WinDLL('user32'), ctypes.WinDLL('dxva2')
u.FindWindowW.restype = u.GetPropW.restype = ctypes.c_void_p
u.MonitorFromPoint.restype = ctypes.c_void_p
u.PostMessageW.argtypes = [w.HWND, w.UINT, w.WPARAM, w.LPARAM]
bad = 0


def check(ok, what):
    global bad
    bad += not ok
    print('ok  ' if ok else 'RUIM', what, flush=True)


def card():
    return w.HWND(u.FindWindowW('GlassOsdLv', None))


def wheel(message, notches, where):
    u.PostMessageW(card(), 0x8000 + message, (120 * notches) & 0xffffffffffffffff, where)


class PHYSICAL(ctypes.Structure):
    _fields_ = [('h', ctypes.c_void_p), ('name', w.WCHAR * 128)]


def brightness():
    m = PHYSICAL()
    if not dx.GetPhysicalMonitorsFromHMONITOR(ctypes.c_void_p(u.MonitorFromPoint(w.POINT(0, 0), 1)), 1, ctypes.byref(m)):
        return None
    a, b, c = w.DWORD(), w.DWORD(), w.DWORD()
    value = None
    for _ in range(12):
        if dx.GetMonitorBrightness(ctypes.c_void_p(m.h), ctypes.byref(a), ctypes.byref(b), ctypes.byref(c)):
            value = b.value
            break
        time.sleep(.2)
    dx.DestroyPhysicalMonitor(ctypes.c_void_p(m.h))
    return value


def brilho():
    first = brightness()
    for step, want in ((1, 1), (1, 2), (-2, 0)):
        wheel(0x502, step, 1)
        time.sleep(1.2)
        now = brightness()
        check(now == first + want, f'brilho {step:+d}: o monitor diz {now} (certo {first + want})')


def powershell(name):
    return subprocess.run(['powershell', '-NoProfile', '-File', os.path.join(HERE, name)], capture_output=True, text=True).stdout


def volumes(pid=None, name=None):
    out = []
    for line in powershell('sons.ps1').splitlines():
        m = re.match(r'saida \d+ estado \d pid (\d+) (.*) (\d+) mudo \d$', line)
        if m and (int(m[1]) == pid or name and m[2].lower().startswith(name.lower())):
            out.append(int(m[3]))
    return out


# A window that plays (silence) only when told, with a taskbar button of its own.
CHILD = r'''
import sys, tkinter, threading, winsound
t = tkinter.Tk(); t.title('lv teste'); t.geometry('260x80+60+60')
def go():
    sys.stdin.readline(); winsound.PlaySound(sys.argv[1], winsound.SND_FILENAME | winsound.SND_ASYNC | winsound.SND_LOOP)
    sys.stdin.readline(); t.after(0, t.destroy)
threading.Thread(target=go, daemon=True).start(); print('ok', flush=True); t.mainloop()
'''


def silence():
    wav = os.path.join(tempfile.gettempdir(), 'lv-silencio.wav')
    with wave.open(wav, 'wb') as f:
        f.setparams((1, 2, 48000, 48000, 'NONE', ''))
        f.writeframes(bytes(96000))
    return wav


def find_buttons():
    bottom = u.GetSystemMetrics(1)
    u.SetCursorPos(300, bottom - 1)
    for step in (1, -1):
        u.mouse_event(1, ctypes.c_ulong(step), 0, 0, 0)
    time.sleep(.8)
    ask = subprocess.Popen(['powershell', '-NoProfile', '-File', os.path.join(HERE, 'botoes.ps1')], stdout=subprocess.PIPE, text=True)
    while ask.poll() is None:
        u.SetCursorPos(300, bottom - 2)
        time.sleep(.1)
    return {m[1]: [int(float(v)) for v in re.split('[,;]', m[2])] for m in re.finditer(r'Appid: (.*?) *\| ([-\d.,;]+)', ask.stdout.read())}


def muted(pid):
    return [m[1] == '1' for m in re.finditer(rf'pid {pid} .* mudo ([01])', powershell('sons.ps1'))]


def calar():
    tela.acordar()
    tela.livre()
    old = w.POINT()
    u.GetCursorPos(ctypes.byref(old))
    child = subprocess.Popen([sys.executable, '-c', CHILD, silence()], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
    child.stdout.readline()
    count = ctypes.WINFUNCTYPE(ctypes.c_bool, w.HWND, w.LPARAM)

    def windows():
        n = []
        u.EnumWindows(count(lambda h, _: n.append(h) or True if u.IsWindowVisible(h) else True), 0)
        return len(n)
    try:
        time.sleep(.5)
        x, y, width, height = next(b for i, b in find_buttons().items() if 'python' in i.lower())
        x, y = x + width // 2, y + height // 2

        def middle():
            u.SetCursorPos(x, y)
            time.sleep(.4)
            u.keybd_event(0x11, 0, 0, 0)
            time.sleep(.05)
            u.mouse_event(0x20, 0, 0, 0, 0), u.mouse_event(0x40, 0, 0, 0, 0)
            time.sleep(.05)
            u.keybd_event(0x11, 0, 2, 0)
            time.sleep(.8)
        middle()
        check(bool(u.IsWindowVisible(card())), 'o cartão aparece')
        child.stdin.write('\n')
        child.stdin.flush()
        time.sleep(1.2)
        check(muted(child.pid) == [True], f'calado antes de tocar: começou mudo {muted(child.pid)}')
        middle()
        check(muted(child.pid) == [False], f'de novo: o som volta {muted(child.pid)}')
        middle()
        if '--foto' in sys.argv:
            from PIL import ImageGrab
            r = w.RECT()
            u.GetWindowRect(card(), ctypes.byref(r))
            ImageGrab.grab((r.left, r.top, r.right, r.bottom)).save(os.path.join(tempfile.gettempdir(), 'calar.png'))
        check(muted(child.pid) == [True], f'tocando: cala {muted(child.pid)}')
        middle()
        check(muted(child.pid) == [False], f'e devolve {muted(child.pid)}')
        same = subprocess.run(['tasklist', '/FI', 'IMAGENAME eq python.exe', '/NH'], capture_output=True, text=True).stdout.count('python.exe')
        print('     processos python:', same)
    finally:
        u.keybd_event(0x11, 0, 2, 0)
        u.SetCursorPos(old.x, old.y)
        if child.poll() is None:
            child.stdin.write('\n\n')
            child.stdin.flush()
        try:
            child.wait(3)
        except subprocess.TimeoutExpired:
            child.kill()


def pesado(minutes):
    burn = [subprocess.Popen([sys.executable, '-c', 'while True: pass']) for _ in range(2)]
    try:
        end, seen = time.time() + minutes * 60, None
        start = time.time()
        while time.time() < end and not seen:
            r = w.RECT()
            u.GetWindowRect(card(), ctypes.byref(r))
            if u.IsWindowVisible(card()) and r.right - r.left > 270 * u.GetDpiForSystem() / 96:  # Largo: um aviso com texto.
                seen = time.time() - start
                if '--foto' in sys.argv:
                    from PIL import ImageGrab
                    time.sleep(.5)
                    ImageGrab.grab((r.left, r.top, r.right, r.bottom)).save(os.path.join(tempfile.gettempdir(), 'pesado.png'))
            time.sleep(.2)
        check(bool(seen), f'o cartão apareceu depois de {seen or 0:.0f} s')
        time.sleep(.5)
        if seen:
            r = w.RECT()
            u.GetWindowRect(card(), ctypes.byref(r))
            print('     tamanho da janela:', r.right - r.left, '×', r.bottom - r.top)
    finally:
        for b in burn:
            b.kill()


def app(name):
    tela.acordar()
    tela.livre()
    wav = silence()
    old = w.POINT()
    u.GetCursorPos(ctypes.byref(old))
    child = subprocess.Popen([sys.executable, '-c', CHILD, wav], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
    child.stdout.readline()
    before = volumes(name=name)
    try:
        time.sleep(.5)
        buttons = find_buttons()

        def over(part):
            """Pointer on the button, long enough for its thumbnail; the point as the message wants it."""
            x, y, width, height = next(b for i, b in buttons.items() if part.lower() in i.lower())
            x, y = x + width // 2, y + height // 2
            for i in range(8):
                u.SetCursorPos(x - 4 + i, y)
                u.mouse_event(1, 1, 0, 0, 0)
                time.sleep(.06)
            time.sleep(.3)
            return y << 16 | x

        point = over(name)
        wheel(0x505, -1, point)
        time.sleep(.4)
        r, top = w.RECT(), (u.GetPropW(w.HWND(u.FindWindowW('Shell_TrayWnd', None)), 'LvThumbTop') or 0) - 0x10000
        u.GetWindowRect(card(), ctypes.byref(r))
        edge = r.bottom - 28 * u.GetDpiForWindow(card()) // 96
        check(bool(u.IsWindowVisible(card())) and top - 80 < edge <= top, f'o cartão acaba em y={edge}, a miniatura começa em y={top}')
        middle, button = (r.left + r.right) // 2, point & 0xffff
        gap = 14 * u.GetDpiForWindow(card()) // 96 + (r.right - r.left - 56 * u.GetDpiForWindow(card()) // 96) // 2  # Perto da borda da tela ele para nela.
        want = min(max(button, gap), u.GetSystemMetrics(0) - gap)
        check(abs(middle - want) <= 3, f'e fica em cima do botão: o meio em x={middle}, o do botão em x={button}')
        if '--foto' in sys.argv:
            from PIL import ImageGrab
            ImageGrab.grab((max(0, button - 400), top - 90, button + 400, u.GetSystemMetrics(1))).save(os.path.join(tempfile.gettempdir(), 'lv-volume-app.png'))
        after = volumes(name=name)
        if before:
            check(after == [max(0, v - 2) for v in before], f'{name}: {before} → {after}')
        else:
            print('    ', name, 'não tem som no Windows agora: só o cartão foi conferido')
        wheel(0x505, 1, over(name))
        time.sleep(.3)
        if before:
            check(volumes(name=name) == [min(100, max(0, v - 2) + 2) for v in before], f'{name}: de volta')

        wheel(0x505, -5, over('python'))
        time.sleep(.3)
        check(not volumes(pid=child.pid), 'o programa de teste ainda não tem som no Windows')
        child.stdin.write('\n')
        child.stdin.flush()
        time.sleep(1)
        now = volumes(pid=child.pid)
        check(now == [90], f'começou a tocar já no volume pedido: {now} (certo [90])')
        wheel(0x505, 5, over('python'))  # Windows remembers it: back to 100.
        time.sleep(.3)
        check(volumes(pid=child.pid) == [100], 'de volta a 100')
    finally:
        u.SetCursorPos(old.x, old.y)
        if child.poll() is None:
            child.stdin.write('\n\n')
            child.stdin.flush()
        try:
            child.wait(3)
        except subprocess.TimeoutExpired:
            child.kill()


if __name__ == '__main__':
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what not in ('brilho', 'app', 'calar', 'pesado'):
        sys.exit(__doc__)
    more = sys.argv[2] if len(sys.argv) > 2 else None
    {'brilho': brilho, 'calar': calar, 'pesado': lambda: pesado(float(more or 6)), 'app': lambda: app(more or 'opera')}[what]()
    print('avisos →', 'OK' if not bad else f'RUIM ({bad})')
    sys.exit(bad)
