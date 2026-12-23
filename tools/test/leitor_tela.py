"""Leitor (lv) na tela de verdade: clarão ao abrir, vidro sobre um fundo branco, gasto parado. PC livre (~20 s).

  python tools/test/leitor_tela.py [--exe <exe>] [--fotos <pasta>]
  python tools/test/leitor_tela.py --roda <pid>    só gira a roda sobre a janela (o leitor.mjs usa e mede)

Usa um perfil próprio. O que é da página está em leitor.mjs.
"""
import ctypes
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
import tkinter as tk
from ctypes import wintypes

from PIL import ImageGrab

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.stdout.reconfigure(encoding='utf-8')
u = ctypes.windll.user32
u.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))


def opt(name, default):
    return sys.argv[sys.argv.index(name) + 1] if name in sys.argv else default


def window(pid):
    out = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(h, _):
        p = wintypes.DWORD()
        u.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value == pid and u.IsWindowVisible(h):
            out.append(h)
        return True
    u.EnumWindows(each, 0)
    return out[0] if out else None


def rect(h):
    r = wintypes.RECT()
    ctypes.windll.dwmapi.DwmGetWindowAttribute(h, 9, ctypes.byref(r), ctypes.sizeof(r))
    return r.left, r.top, r.right, r.bottom


def light(pixel):
    c = [x / 255 for x in pixel[:3]]
    c = [x / 12.92 if x <= .04045 else ((x + .055) / 1.055) ** 2.4 for x in c]
    return .2126 * c[0] + .7152 * c[1] + .0722 * c[2]


def cpu(pids):
    """Segundos de processador somados."""
    k, total = ctypes.windll.kernel32, 0
    k.OpenProcess.restype = ctypes.c_void_p
    for pid in pids:
        h = ctypes.c_void_p(k.OpenProcess(0x1000, False, pid))
        t = [ctypes.c_uint64() for _ in range(4)]
        if h and k.GetProcessTimes(h, *[ctypes.byref(x) for x in t]):
            total += t[2].value + t[3].value
        k.CloseHandle(h)
    return total / 1e7


def family(pid):
    """O processo e os do motor dele, com a memória privada em MB."""
    ps = ('$a=Get-CimInstance Win32_Process|Select ProcessId,ParentProcessId,PrivatePageCount;$ids=@(%d);'
          'do{$n=$ids.Count;$ids=@($a|?{$ids -contains $_.ProcessId -or $ids -contains $_.ParentProcessId}|%%{$_.ProcessId})}while($ids.Count -ne $n);'
          '$a|?{$ids -contains $_.ProcessId}|%%{"$($_.ProcessId) $($_.PrivatePageCount)"}' % pid)
    rows = [r.split() for r in subprocess.run(['pwsh', '-NoProfile', '-c', ps], capture_output=True, text=True).stdout.split('\n') if r.strip()]
    return [int(r[0]) for r in rows], sum(int(r[1]) for r in rows) / 1e6


if '--roda' in sys.argv:
    # A mensagem da roda direto na janela do motor: o caminho de uma roda de verdade (com a rolagem suave dele), sem
    # mover o ponteiro. O evento de roda da depuração não serve: ele pula sem animar.
    top, views = window(int(opt('--roda', 0))), []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def child(h, _):
        name = ctypes.create_unicode_buffer(80)
        u.GetClassNameW(h, name, 80)
        if name.value == 'Chrome_RenderWidgetHostHWND':
            views.append(h)
        return True
    u.EnumChildWindows(top, child, 0)
    l, t, r, b = rect(top)
    where = ((t + b) // 2) << 16 | ((l + r) // 2 & 0xFFFF)
    for i in range(16):
        u.PostMessageW(views[0], 0x20A, ctypes.c_size_t(((-120 if i < 12 else 120) & 0xFFFF) << 16), where)
        time.sleep(.15)
    sys.exit(0)

if not os.environ.get('LV_TESTE_JA'):
    state = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/test/tela.py')], capture_output=True, text=True,
                           encoding='utf-8', env={**os.environ, 'PYTHONIOENCODING': 'utf-8'}).stdout
    if 'livre para testes' not in state:
        sys.exit('O dono está no PC: ' + state.strip())

exe = os.path.abspath(opt('--exe', os.path.expandvars(r'%LOCALAPPDATA%\Programs\lv-leitor\lv-leitor.exe')))
shots = opt('--fotos', None)
doc = os.path.join(ROOT, 'docs', 'PLANO.md')
bad = 0


def check(name, ok, extra):
    global bad
    bad += not ok
    print(f"{'OK  ' if ok else 'RUIM'} {name}: {extra}")


# Um fundo branco de propósito atrás da janela.
tkroot = tk.Tk()
tkroot.configure(bg='white')
tkroot.overrideredirect(True)
tkroot.geometry(f'{tkroot.winfo_screenwidth()}x{tkroot.winfo_screenheight() - 60}+0+0')
tkroot.update()

for theme in ('sepia', 'vidro'):
    profile = tempfile.mkdtemp(prefix='lv-leitor-')
    with open(os.path.join(profile, 'config.json'), 'w', encoding='utf-8') as f:
        json.dump({'theme': theme, 'files': True}, f)
    p = subprocess.Popen([exe, '--perfil', profile, doc])
    # O clarão: a parte de dentro da janela, foto atrás de foto, do primeiro instante até o texto.
    start, worst, count, h = time.perf_counter(), 0, 0, None
    while time.perf_counter() - start < 2.5:
        h = h or window(p.pid)
        if not h:
            time.sleep(.002)
            continue
        l, t, r, b = rect(h)
        if r - l < 100 or l < -100:
            continue
        w, hh = r - l, b - t
        im = ImageGrab.grab((l + w // 4, t + hh // 4, r - w // 4, b - hh // 4)).resize((24, 24))
        count += 1
        # A animação de abrir (Window Motion) mistura a janela com o branco de trás por ~250 ms: fora da conta.
        if time.perf_counter() - start > .45:
            worst = max(worst, light(im.resize((1, 1)).getpixel((0, 0))))
    if theme == 'sepia':
        check('sem clarão ao abrir', worst < .03, f'{count} fotos, a mais clara tem {worst * 100:.1f}% da luz do branco')
    tkroot.update()
    l, t, r, b = rect(h)
    for state in ('na frente', 'sem o foco'):
        if state == 'sem o foco':
            tkroot.focus_force()
            tkroot.update()
            u.SetWindowPos(h, wintypes.HWND(0), 0, 0, 0, 0, 0x13)
            time.sleep(.7)
            tkroot.update()
        im = ImageGrab.grab((l, t, r, b))
        if shots:
            os.makedirs(shots, exist_ok=True)
            im.save(os.path.join(shots, f"tela-{theme}-{state.replace(' ', '-')}.png"))
        # O fundo do texto: a cor mais comum no meio; o texto é #d4d2cd no vidro.
        mid = im.crop((im.width // 3, im.height // 4, im.width * 2 // 3, im.height * 3 // 4)).convert('RGB')
        back = max(mid.getcolors(1 << 24))[1]
        text = (0xd4, 0xd2, 0xcd) if theme == 'vidro' else (0xd6, 0xc4, 0xa1)
        ratio = (light(text) + .05) / (light(back) + .05)
        cap = im.convert('RGB').getpixel((im.width // 2, 6))
        check(f'{theme}, {state}, branco atrás', ratio >= 7, f'fundo #{bytes(back).hex()}, contraste {ratio:.1f}, título #{bytes(cap).hex()}')
    if theme == 'sepia':
        pids, mb = family(p.pid)
        # O motor se arruma por alguns segundos depois de abrir: espera ele sossegar, e aí mede 3 s.
        for _ in range(5):
            c0 = cpu(pids)
            time.sleep(1.5)
            if cpu(pids) == c0:
                break
        # A menor de duas medidas: o motor faz uma limpeza de 15 a 30 ms de vez em quando; um gasto constante aparece nas duas.
        used = 100.0
        for _ in range(2):
            c0 = cpu(pids)
            time.sleep(3)
            used = min(used, (cpu(pids) - c0) / 3 * 100)
        check('parado não gasta', used < 1, f'{used:.2f}% de um núcleo, {mb:.0f} MB em {len(pids)} processos')
    u.PostMessageW(h, 0x10, 0, 0)
    try:
        p.wait(5)
    except subprocess.TimeoutExpired:
        check('fecha', False, 'preso')
        p.kill()
    time.sleep(.8)  # O motor solta os arquivos um instante depois.
    shutil.rmtree(profile, ignore_errors=True)
tkroot.destroy()
print(f'RUIM: {bad}' if bad else 'OK: tudo')
sys.exit(bool(bad))
