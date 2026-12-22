"""O cartão "Voltar para a partida": um jogo de mentira (WorldOfTanks.exe, minimizado) diz no diário
que a partida está carregando, e um clique no cartão traz ele e cala o som.

  python tools/test/voltar.py

~5 s. PC livre: clica no cartão. Faz um som.
"""
import ctypes, ctypes.wintypes as w, os, shutil, subprocess, sys, tempfile, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

sys.stdout.reconfigure(encoding='utf-8')
u = ctypes.WinDLL('user32')
u.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
for f in (u.FindWindowW, u.GetForegroundWindow):
    f.restype = w.HWND
u.FindWindowW.argtypes = [w.LPCWSTR, w.LPCWSTR]


def pid_of(h):
    p = w.DWORD()
    u.GetWindowThreadProcessId(w.HWND(h), ctypes.byref(p))
    return p.value


def main():
    tela.acordar()
    tela.livre()
    if tela.jogo_aberto():
        sys.exit('o World of Tanks está aberto: não testar agora (P-044)')
    folder = tempfile.mkdtemp(prefix='lv-voltar-')
    game = os.path.join(folder, 'win64', 'WorldOfTanks.exe')
    os.mkdir(os.path.dirname(game))
    open(os.path.join(folder, 'game.log'), 'w').close()
    shutil.copy(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'bin', 'partida.exe'), game)
    front, at = u.GetForegroundWindow(), w.POINT()
    u.GetCursorPos(ctypes.byref(at))
    fake, ok = subprocess.Popen([game, '1', '=BattleLoadingSpace', '20'], stdout=subprocess.DEVNULL), False
    try:
        t, card = time.time(), None
        while time.time() - t < 8 and not card:
            h = u.FindWindowW('LvBattleCard', None)
            card = h if h and u.IsWindowVisible(h) else None
            time.sleep(.05)
        print('ok   o cartão apareceu' if card else 'RUIM o cartão não apareceu')
        if card:
            print('ok   sem tomar a frente' if u.GetForegroundWindow() == front else 'RUIM tomou a frente')
            time.sleep(.5)
            r = w.RECT()
            u.GetWindowRect(w.HWND(card), ctypes.byref(r))
            u.SetCursorPos((r.left + r.right) // 2, (r.top + r.bottom) // 2)
            time.sleep(.1)
            u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
            t = time.time()
            while time.time() - t < 2 and (pid_of(h := u.GetForegroundWindow()) != fake.pid or u.IsIconic(w.HWND(h))):
                time.sleep(.01)
            h = u.GetForegroundWindow()
            ok = pid_of(h) == fake.pid and not u.IsIconic(w.HWND(h))
            print(f'ok   o clique trouxe o jogo em {(time.time() - t) * 1000:.0f} ms' if ok else 'RUIM o clique não trouxe o jogo')
            time.sleep(.6)
            gone = not u.IsWindowVisible(w.HWND(card))
            print('ok   o cartão sumiu' if gone else 'RUIM o cartão ficou')
            ok = ok and gone
    finally:
        fake.kill()
        fake.wait()
        u.SetCursorPos(at.x, at.y)
        time.sleep(.3)
        shutil.rmtree(folder, ignore_errors=True)
    print('voltar para a partida →', 'OK' if ok else 'RUIM')
    return not ok


if __name__ == '__main__':
    sys.exit(main())
