"""Quanto um programa demora para fechar? Abre, espera, clica no X (SC_CLOSE) e mede a janela sumir e o processo sair.

  python tools/test/fecha_app.py [voltas] [caminho do .exe] [segundos aberto]      padrão: 4 Taskmgr.exe 3

Com --perfil, na 2ª volta mostra onde a linha da janela passou o tempo do fechamento (amostra.py).
PC livre: a janela toma a frente. Não começa se o programa já está aberto (só fecha o que abriu).
"""
import ctypes, ctypes.wintypes as w, os, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

sys.stdout.reconfigure(encoding='utf-8')
u, k = ctypes.WinDLL('user32'), ctypes.WinDLL('kernel32')
ENUM = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)


def windows(pid):
    out = []

    def one(h, _):
        p, r = w.DWORD(), w.RECT()
        u.GetWindowThreadProcessId(w.HWND(h), ctypes.byref(p))
        u.GetWindowRect(w.HWND(h), ctypes.byref(r))
        if p.value == pid and u.IsWindowVisible(w.HWND(h)) and r.right - r.left > 300 and not u.GetWindow(w.HWND(h), 4):
            out.append(h)
        return True
    u.EnumWindows(ENUM(one), 0)
    return out


def main(argv):
    profile = '--perfil' in argv
    argv = [a for a in argv if a != '--perfil']
    turns, exe = int(argv[0]) if argv else 4, argv[1] if len(argv) > 1 else r'C:\Windows\System32\Taskmgr.exe'
    stay = float(argv[2]) if len(argv) > 2 else 3
    name = os.path.basename(exe)
    if name.lower().encode() in subprocess.run(['tasklist', '/fi', f'imagename eq {name}'], capture_output=True).stdout.lower():
        print(name, 'já está aberto: não mexo nele')
        return 1
    tela.acordar()
    tela.livre()
    for n in range(turns):
        t, run, win = time.perf_counter(), subprocess.Popen([exe]), []
        while not win and time.perf_counter() - t < 15:
            win = windows(run.pid)
            time.sleep(.01)
        if not win:
            print('a janela não abriu')
            run.kill()
            return 1
        opened = time.perf_counter() - t
        time.sleep(stay)
        h = w.HWND(win[0])
        spy = None
        if profile and n == 1:
            spy = subprocess.Popen([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'amostra.py'), str(run.pid),
                                    str(u.GetWindowThreadProcessId(h, None)), '2.2', '--fundo', '40', '--tudo'], stdout=subprocess.PIPE)
            time.sleep(.7)
        t, stuck, gone, dead, answer = time.perf_counter(), 0, None, None, ctypes.c_size_t()
        u.PostMessageW(h, 0x112, 0xF060, 0)
        while time.perf_counter() - t < 20 and dead is None:
            now = time.perf_counter() - t
            if gone is None and not (u.IsWindow(h) and u.IsWindowVisible(h)):
                gone = now
            if gone is None and not u.SendMessageTimeoutW(h, 0, 0, 0, 2, 50, ctypes.byref(answer)):
                stuck = time.perf_counter() - t
            if run.poll() is not None:
                dead = now
            time.sleep(.003)
        ms = lambda v: 'nunca' if v is None else f'{v * 1000:.0f} ms'  # noqa: E731
        print(f'{n + 1}: abriu em {ms(opened)} · a janela some em {ms(gone)} (sem responder até {ms(stuck)}) · o processo sai em {ms(dead)}', flush=True)
        if spy:
            print(spy.communicate(timeout=60)[0].decode('utf-8', 'replace'))
        time.sleep(1)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
