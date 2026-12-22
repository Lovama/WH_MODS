"""O que o Windows avisa sobre os botões da barra (piscar, ir para a frente, minimizar), ao lado do diário do jogo.

  python tools/test/piscadas.py [minutos=60] [arquivo]

Só escuta: nada é mandado a janela nenhuma. Uma linha por aviso, com a hora, e as linhas do game.log do World of
Tanks que dizem fila, carregar, partida (se o jogo estiver aberto). Serve para saber por que o Som da partida se calou.
"""
import ctypes, ctypes.wintypes as w, datetime, os, re, sys, time

sys.stdout.reconfigure(encoding='utf-8')
u, k = ctypes.WinDLL('user32', use_last_error=True), ctypes.WinDLL('kernel32')
LRESULT = ctypes.c_ssize_t
PROC = ctypes.WINFUNCTYPE(LRESULT, w.HWND, w.UINT, w.WPARAM, w.LPARAM)
u.DefWindowProcW.argtypes = [w.HWND, w.UINT, w.WPARAM, w.LPARAM]
u.DefWindowProcW.restype = LRESULT
u.CreateWindowExW.restype = u.GetForegroundWindow.restype = w.HWND
u.CreateWindowExW.argtypes = [w.DWORD, w.LPCWSTR, w.LPCWSTR, w.DWORD] + [ctypes.c_int] * 4 + [w.HWND, w.HMENU, w.HINSTANCE, w.LPVOID]
u.SetTimer.argtypes = [w.HWND, ctypes.c_size_t, w.UINT, ctypes.c_void_p]
k.OpenProcess.restype = w.HANDLE
k.GetModuleHandleW.restype = w.HMODULE
NAMES = {1: 'nasceu', 2: 'fechou', 4: 'à frente', 0x8004: 'à frente (cheia)', 5: 'minimizou/voltou', 6: 'redesenhou', 0x8006: 'PISCOU'}
LOG = re.compile(r'Space is changed|BattleQueueState|Total space loading|output device change|exclusive full|current period ends')


class WNDCLASS(ctypes.Structure):
    _fields_ = [('style', w.UINT), ('proc', PROC), ('a', ctypes.c_int), ('b', ctypes.c_int), ('inst', w.HINSTANCE),
                ('icon', w.HICON), ('cur', w.HANDLE), ('br', w.HBRUSH), ('menu', w.LPCWSTR), ('name', w.LPCWSTR)]


def path_of(h):
    pid, size, buf = w.DWORD(), w.DWORD(1024), ctypes.create_unicode_buffer(1024)
    u.GetWindowThreadProcessId(w.HWND(h), ctypes.byref(pid))
    p = k.OpenProcess(0x1000, False, pid.value)
    if not p:
        return '?'
    k.QueryFullProcessImageNameW(w.HANDLE(p), 0, buf, ctypes.byref(size))
    k.CloseHandle(w.HANDLE(p))
    return buf.value


def main():
    minutes = float(sys.argv[1]) if len(sys.argv) > 1 else 60
    out = open(sys.argv[2], 'w', encoding='utf-8') if len(sys.argv) > 2 else sys.stdout
    msg_id = u.RegisterWindowMessageW('SHELLHOOK')
    end = time.time() + minutes * 60
    game = {'log': None}

    def say(text):
        print(datetime.datetime.now().strftime('%H:%M:%S.%f')[:-3], text, file=out, flush=True)

    def follow(path):
        full = os.path.join(os.path.dirname(os.path.dirname(path)), 'game.log')
        if not game['log'] and os.path.exists(full):
            game['log'] = open(full, encoding='utf-8', errors='replace')
            game['log'].seek(0, 2)
            say('diário: ' + full)

    def proc(h, m, wp, lp):
        if m == msg_id:
            p = path_of(lp) if lp else ''
            name = os.path.basename(p)
            if name.lower() == 'worldoftanks.exe':
                follow(p)
            if name.lower() == 'worldoftanks.exe' or wp in (4, 0x8004, 0x8006):
                say(f'{NAMES.get(wp, hex(wp))}  {name}  {lp & 0xffffffff:x}')
        elif m == 0x113:
            if game['log']:
                for line in game['log'].read().splitlines():
                    if LOG.search(line):
                        say('   jogo: ' + re.sub(r'\[[A-Z]\w+\] ', '', line)[:150])
            if time.time() > end:
                u.PostQuitMessage(0)
        return u.DefWindowProcW(h, m, wp, lp)

    keep = PROC(proc)
    c = WNDCLASS(proc=keep, inst=k.GetModuleHandleW(None), name='LvPiscadas')
    u.RegisterClassW(ctypes.byref(c))
    h = u.CreateWindowExW(0x08000080, 'LvPiscadas', '', 0x80000000, 0, 0, 0, 0, None, None, c.inst, None)
    say(f'escutando: {bool(u.RegisterShellHookWindow(w.HWND(h)))}')
    found = []
    each = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)(lambda x, _: found.append(x) or True)
    u.EnumWindows(each, 0)
    for x in found:
        if u.IsWindowVisible(w.HWND(x)) and (p := path_of(x)).lower().endswith('worldoftanks.exe'):
            say(f'jogo aberto: {x:x} {p}')
            follow(p)
    u.SetTimer(h, 1, 500, None)
    m = w.MSG()
    while u.GetMessageW(ctypes.byref(m), None, 0, 0) > 0:
        u.DispatchMessageW(ctypes.byref(m))


if __name__ == '__main__':
    main()
