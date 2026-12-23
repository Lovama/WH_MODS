"""O Executar (Win+R) abre, desenha e fecha sem deixar nada no Explorer? Toma o teclado por ~2 s a cada volta.

  python tools/test/executar.py [voltas=6] [--ja]

Bom: abre em todas, menos de 200 ms até a janela aparecer, some em menos de 400 ms depois do Esc, e as linhas do driver, a memória e
as alças do Explorer param de subir depois da primeira volta. O próprio Windows deixa 3 objetos GDI por abertura (medido em 23/12 num processo sem
o nosso mod): só conta o que passar disso. O ritmo da abertura sai no lv-quadros.log (rótulo "vidro").
"""
import ctypes
import ctypes.wintypes as w
import os
import subprocess
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela  # noqa: E402

sys.stdout.reconfigure(encoding='utf-8')
u = ctypes.WinDLL('user32')
HERE = os.path.dirname(os.path.abspath(__file__))
PROC = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)


def shell_pid():
    pid = w.DWORD()
    u.GetWindowThreadProcessId(u.GetShellWindow(), ctypes.byref(pid))
    return pid.value


def dialog(pid):
    """A janela do Executar: um #32770 visível do Explorer com a caixa de texto."""
    found = []

    def one(h, _):
        cls, owner = ctypes.create_unicode_buffer(64), w.DWORD()
        u.GetClassNameW(h, cls, 64)
        u.GetWindowThreadProcessId(h, ctypes.byref(owner))
        if cls.value == '#32770' and owner.value == pid and u.IsWindowVisible(h) and u.FindWindowExW(h, None, 'ComboBox', None):
            found.append(h)
        return True
    u.EnumWindows(PROC(one), 0)
    return found[0] if found else None


def key(*codes):
    for c in codes:
        u.keybd_event(c, 0, 0, 0)
    for c in reversed(codes):
        u.keybd_event(c, 0, 2, 0)


def wait(test, limit):
    t = time.perf_counter()
    while time.perf_counter() - t < limit:
        if test():
            return (time.perf_counter() - t) * 1000
        time.sleep(.004)
    return None


def state(pid):
    out = subprocess.run([sys.executable, os.path.join(HERE, 'alcas.py')], capture_output=True, text=True, encoding='utf-8').stdout
    lines = subprocess.run([sys.executable, os.path.join(HERE, 'alcas.py'), '--linhas'], capture_output=True, text=True, encoding='utf-8').stdout
    get = lambda text, name: sum(int(ln.split()[0]) for ln in text.splitlines() if name in ln)  # noqa: E731
    return {'MB': get(out, 'privada'), 'eventos': get(out, 'Event'), 'GDI': get(out, '(GDI)'), 'driver': get(lines, 'nvwgf')}


tela.acordar()
tela.livre()
turns = next((int(a) for a in sys.argv[1:] if a.isdigit()), 6)
pid, bad, seen = shell_pid(), 0, []
if dialog(pid):
    sys.exit('executar: já há um Executar aberto; feche antes')
for i in range(turns):
    key(0x5B, 0x52)  # Win+R
    opened = wait(lambda: dialog(pid), 3)
    time.sleep(.6)
    h = dialog(pid)
    if not h:
        bad += 1
        print(f'RUIM volta {i + 1}: não abriu')
        continue
    key(0x1B)
    closed = wait(lambda: not u.IsWindowVisible(h), 3)
    time.sleep(.5)
    s = state(pid)
    seen.append(s)
    good = opened is not None and opened < 200 and closed is not None and closed < 400
    bad += not good
    print(f'{"ok  " if good else "RUIM"} volta {i + 1}: abriu em {opened or -1:.0f} ms, sumiu em {closed or -1:.0f} ms; {s}')
if len(seen) > 2 and (seen[-1]['driver'] > seen[1]['driver'] or seen[-1]['GDI'] > seen[1]['GDI'] + 3 * (len(seen) - 2)):
    bad += 1
    print(f'RUIM: o Explorer continua subindo: {seen[1]} → {seen[-1]}')
print('executar →', 'RUIM' if bad else 'OK')
sys.exit(1 if bad else 0)
