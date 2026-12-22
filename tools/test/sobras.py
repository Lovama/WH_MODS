"""Um cartão do conversor devolve a placa de vídeo ao fechar? Abre cada um 3 vezes no hospedeiro e conta as linhas do driver que ficam.

  python tools/test/sobras.py [power clip peek ...]      ~8 s por cartão, PC livre (toma o primeiro plano). Antes: build.sh stagehost

  python tools/test/sobras.py explorer                   o Win+V de verdade 3 vezes, e as linhas do driver no Explorer

Bom: 0 depois de cada vez (P-047; antes do conserto, ~20). O `power` roda sempre com LVCONVERT_POWER_DRY=1 (P-018).
"""
import ctypes, ctypes.wintypes as w, os, subprocess, sys, tempfile, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

sys.stdout.reconfigure(encoding='utf-8')
u = ctypes.WinDLL('user32')
HERE = os.path.dirname(os.path.abspath(__file__))
SHOW = os.path.join(os.path.dirname(os.path.dirname(HERE)), 'README.md')
PROC = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)
CARDS = {'power': ('power', 'LvConvertTool'), 'clip': ('clip', 'LvConvertTool'), 'peek': ('--peek', 'LvPeek'), 'locks': ('locks', 'LvConvertTool')}


def window(pid, cls):
    found = []

    def one(h, _):
        name, owner = ctypes.create_unicode_buffer(64), w.DWORD()
        u.GetClassNameW(h, name, 64)
        u.GetWindowThreadProcessId(h, ctypes.byref(owner))
        if owner.value == pid and name.value == cls and u.IsWindowVisible(h):
            found.append(h)
        return True
    u.EnumWindows(PROC(one), 0)
    return found[0] if found else None


def explorer():
    """O cartão do Win+V no Explorer: as linhas do driver não podem crescer de uma vez para a outra."""
    def lines():
        out = subprocess.run([sys.executable, os.path.join(HERE, 'alcas.py'), '--linhas'], capture_output=True, text=True, encoding='utf-8', errors='replace').stdout
        return sum(int(l.split()[0]) for l in out.splitlines() if 'nvwgf2umx' in l)
    pid = w.DWORD()
    u.GetWindowThreadProcessId(u.FindWindowW('Shell_TrayWnd', None), ctypes.byref(pid))
    seen, opened = [lines()], 0
    for _ in range(3):
        for key, up in ((0x5B, 0), (0x56, 0), (0x56, 2), (0x5B, 2)):
            u.keybd_event(key, 0, up, 0)
        end, h = time.time() + 3, None
        while not h and time.time() < end:
            h = window(pid.value, 'LvConvertTool')
            time.sleep(.05)
        if h:
            opened += 1
            time.sleep(.9)
            u.PostMessageW(h, 0x100, 27, 0)
        time.sleep(1.5)
        seen.append(lines())
    ok = opened == 3 and seen[-1] <= seen[0]
    print(f'{"ok  " if ok else "RUIM"} Win+V no Explorer: abriu {opened} de 3; linhas do driver: {seen}')
    return not ok


def main():
    tela.acordar(), tela.livre()
    if 'explorer' in sys.argv:
        return explorer()
    bad = 0
    env = dict(os.environ, LVCONVERT_POWER_DRY='1')
    for name in [a for a in sys.argv[1:] if not a.startswith('--')] or list(CARDS):
        target, cls = CARDS.get(name, (name, 'LvConvertTool'))
        files = os.path.join(tempfile.gettempdir(), 'lv-sobras.txt')
        with open(files, 'w', encoding='utf-16') as f:
            f.write((os.path.expandvars(r'%LOCALAPPDATA%\lv-clipboard') if name == 'clip' else SHOW) + '\n')
        host = subprocess.Popen([os.path.join(HERE, 'bin', 'stagehost.exe'), f'{target} @{files}', 'fg', '3'], stdout=subprocess.PIPE, env=env)
        end, seen = time.time() + 25, None
        while host.poll() is None and time.time() < end:
            h = window(host.pid, cls)
            if h and h != seen:
                seen = h
                time.sleep(.9)
                u.PostMessageW(h, 0x100, 27, 0)
            time.sleep(.05)
        if host.poll() is None:
            host.kill()
        left = [int(l.split()[-1]) for l in host.stdout.read().decode('utf-8', 'replace').splitlines() if l.startswith('sobraram')]
        ok = left == [0, 0, 0]
        bad += not ok
        print(f'{"ok  " if ok else "RUIM"} {name}: linhas do driver depois de cada vez: {left}')
    print('sobras →', 'OK' if not bad else f'RUIM ({bad})')
    return bad


if __name__ == '__main__':
    sys.exit(main())
