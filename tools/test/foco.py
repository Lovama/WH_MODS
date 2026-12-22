"""Quem tira a tela de um jogo? Observa, sem tocar em nada, o que acontece com a janela dele e com o primeiro plano.

  python tools/test/foco.py                      World of Tanks, até o jogo fechar (no máximo 60 min)
  python tools/test/foco.py jogo.exe --min 5     outro programa, por 5 minutos
  python tools/test/foco.py --volta 3            três voltas pelo botão da barra: clica nele com o mouse de verdade,
                                                 observa 6 s, sai do jogo e repete; diz se ele ficou em tela cheia ou
                                                 caiu. O jogo tem de estar aberto e minimizado, fora de partida
  python tools/test/foco.py --volta 3 --flip     as voltas pelo Alt+Tab (Flip 3D) em vez da barra
  python tools/test/foco.py --volta 3 --rapido   sai do jogo por um Alt+Tab e volta com outro, rápido
  python tools/test/foco.py --volta 3 --area     sai do jogo pelo Win+D e volta com um Alt+Tab rápido
  python tools/test/foco.py --volta 3 --agito    pela barra, com uma janela de teste abrindo e fechando sem parar (as
                                                 animações dela não podem derrubar o jogo nem passar por cima dele)
  python tools/test/foco.py --teste              sem jogo nenhum aberto: abre o jogo de mentira (bin/jogo.exe), faz três
                                                 voltas de cada tipo e fecha. Só com os nossos mods; com --oficial,
                                                 também com o Windows Animations dentro dele

Só lê (eventos de janela do Windows e o estado da janela do jogo a cada ~15 ms): pode rodar com o dono jogando. Escreve,
com a hora em milésimos: troca do primeiro plano, janelas que aparecem, somem ou são escondidas (cloak) e cada mudança da
janela do jogo (minimizada, escondida, estilo, tamanho, tela exclusiva). Das janelas dos outros programas sai só a classe
e o programa, nunca o título. Usado para o P-028: o jogo perdia a tela exclusiva ao voltar.
"""
import ctypes
import os
import shutil
import subprocess
import sys
import tempfile
import threading
import time
from ctypes import wintypes as w

sys.stdout.reconfigure(encoding='utf-8', line_buffering=True)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

u, k, d, s = ctypes.windll.user32, ctypes.windll.kernel32, ctypes.windll.dwmapi, ctypes.windll.shell32
k.OpenProcess.restype = w.HANDLE
u.GetForegroundWindow.restype = u.GetAncestor.restype = u.GetPropW.restype = ctypes.c_void_p
u.GetPropW.argtypes = [ctypes.c_void_p, w.LPCWSTR]
u.GetWindowLongPtrW.restype = ctypes.c_ssize_t
WINEVENT = ctypes.WINFUNCTYPE(None, w.HANDLE, w.DWORD, w.HWND, w.LONG, w.LONG, w.DWORD, w.DWORD)
WNDENUM = ctypes.WINFUNCTYPE(ctypes.c_bool, w.HWND, w.LPARAM)
NAMES = {0x3: 'PRIMEIRO PLANO', 0x16: 'minimizando', 0x17: 'restaurando', 0x8002: 'apareceu', 0x8003: 'sumiu',
         0x8017: 'escondida (cloak)', 0x8018: 'à mostra (uncloak)'}
QUNS = {1: 'ausente', 2: 'ocupado', 3: 'D3D em tela cheia', 4: 'apresentação', 5: 'normal', 6: 'hora calma', 7: 'app'}


def exe(pid, cache={}):
    if pid not in cache:
        h, name, n = k.OpenProcess(0x1000, False, pid), ctypes.create_unicode_buffer(512), w.DWORD(512)
        ok = h and k.QueryFullProcessImageNameW(ctypes.c_void_p(h), 0, name, ctypes.byref(n))
        cache[pid] = os.path.basename(name.value) if ok else str(pid)
        if h:
            k.CloseHandle(ctypes.c_void_p(h))
    return cache[pid]


def who(hwnd):
    name, pid = ctypes.create_unicode_buffer(128), w.DWORD()
    u.GetClassNameW(w.HWND(hwnd), name, 128)
    u.GetWindowThreadProcessId(w.HWND(hwnd), ctypes.byref(pid))
    r = w.RECT()
    u.GetWindowRect(w.HWND(hwnd), ctypes.byref(r))
    return f'{name.value or "?"} ({exe(pid.value)}) {r.right - r.left}x{r.bottom - r.top} em {r.left},{r.top}'


def now():
    t = time.time()
    return time.strftime('%H:%M:%S', time.localtime(t)) + f'.{int(t * 1000) % 1000:03d}'


def state(hwnd):
    r, cloaked, q = w.RECT(), w.DWORD(), ctypes.c_int()
    u.GetWindowRect(hwnd, ctypes.byref(r))
    d.DwmGetWindowAttribute(hwnd, 14, ctypes.byref(cloaked), 4)
    s.SHQueryUserNotificationState(ctypes.byref(q))
    return {'minimizado': bool(u.IsIconic(hwnd)), 'maximizado': bool(u.IsZoomed(hwnd)), 'escondido': cloaked.value,
            'estilo': f'{u.GetWindowLongPtrW(hwnd, -16) & 0xffffffff:08x}/{u.GetWindowLongPtrW(hwnd, -20) & 0xffffffff:08x}',
            'lugar': (r.left, r.top, r.right, r.bottom),
            'marca D3D': bool(u.GetPropW(hwnd, '_D3DFullscreenWindowProp_')),
            'na frente': u.GetForegroundWindow() == hwnd.value, 'Windows diz': QUNS.get(q.value, q.value)}


def game_window(name):
    best = []

    def each(h, _):
        pid, r = w.DWORD(), w.RECT()
        u.GetWindowThreadProcessId(h, ctypes.byref(pid))
        if u.IsWindowVisible(h) and exe(pid.value).lower() == name.lower():
            u.GetWindowRect(h, ctypes.byref(r))
            best.append(((r.right - r.left) * (r.bottom - r.top), h))
        return True
    u.EnumWindows(WNDENUM(each), 0)
    return w.HWND(max(best)[1]) if best else None


def show_bar(x):
    """Chama a barra com o mouse na borda de baixo (ela fica à mostra enquanto ele estiver lá)."""
    move(x, u.GetSystemMetrics(1) - 1)
    for _ in range(40):
        time.sleep(.05)
        if bar_top() < u.GetSystemMetrics(1) - 46:
            return True
    return False


def button_x(name):
    """O meio do botão do jogo na barra. Só com ela à mostra: escondida, a UI Automation não acha botão nenhum."""
    show_bar(u.GetSystemMetrics(0) // 2)
    out = subprocess.run(['powershell', '-NoProfile', '-Command', """
Add-Type -AssemblyName UIAutomationClient,UIAutomationTypes; $A=[System.Windows.Automation.AutomationElement]
$P={param($k,$v) New-Object System.Windows.Automation.PropertyCondition($k,$v)}
$bar=$A::RootElement.FindFirst('Children',(& $P $A::ClassNameProperty 'Shell_TrayWnd'))
$bar.FindAll('Descendants',(& $P $A::ClassNameProperty 'Taskbar.TaskListButtonAutomationPeer')) | ForEach-Object {
  if ($_.Current.AutomationId -like '*%s*') { $r=$_.Current.BoundingRectangle; [int]($r.X+$r.Width/2) } }""" % name.replace("'", "''")],
                         capture_output=True, text=True).stdout.split()
    return int(out[0]) if out else None


def bar_top():
    r = w.RECT()
    u.GetWindowRect(w.HWND(u.FindWindowW('Shell_TrayWnd', None)), ctypes.byref(r))
    return r.top


def move(x, y):
    u.SetCursorPos(x, y)
    u.mouse_event(1, 1, 0, 0, 0)
    u.mouse_event(1, ctypes.c_ulong(-1), 0, 0, 0)


class Away(threading.Thread):
    """Uma janelinha própria: ir para ela tira o jogo da frente (ele se minimiza), sem mexer nas janelas do dono.
    Com o agito, outra abre e fecha sem parar, e o Window Motion anima cada vez."""

    def __init__(self, stir=False):
        super().__init__(daemon=True)
        self.hwnd, self.go, self.stir = None, threading.Event(), stir
        self.start()

    def run(self):
        u.CreateWindowExW.restype = w.HWND

        def window(title, x, visible):
            return u.CreateWindowExW(0, 'Static', title, 0xCF0000 | visible, x, 400, 420, 160, None, None, None, None)
        self.hwnd, other, shown, turn = window('fora do jogo (teste)', 700, 0x10000000), None, False, 0
        if self.stir:
            other = window('agito (teste)', 200, 0)
        m = w.MSG()
        while True:
            while u.PeekMessageW(ctypes.byref(m), None, 0, 0, 1):
                u.DispatchMessageW(ctypes.byref(m))
            if self.go.is_set():
                self.go.clear()
                u.keybd_event(0xE8, 0, 0, 0)  # Uma tecla sem função: o Windows só deixa ir para a frente depois de uma entrada.
                u.keybd_event(0xE8, 0, 2, 0)
                u.ShowWindow(w.HWND(self.hwnd), 9)
                u.SetForegroundWindow(w.HWND(self.hwnd))
            if other and time.time() > turn:
                shown, turn = not shown, time.time() + .35
                u.ShowWindow(w.HWND(other), 4 if shown else 0)  # Abre sem pegar a frente.
            time.sleep(.01)


def back(hwnd, name, times, flip, quick, desk, stir, watch, over):
    """Volta ao jogo e julga: em tela cheia no fim dos 6 s, sem ter caído no meio."""
    away, ok, i, other, was = Away(stir), 0, 0, 0, u.IsIconic(hwnd)
    time.sleep(.5)
    x = None if flip else button_x(name)
    if not flip and not x:
        print('não achei o botão do jogo na barra')
        return 1

    def tab(hold):
        for vk, up in ((0x12, 0), (9, 0), (9, 2)):
            u.keybd_event(vk, 0, up, 0)
            watch(.03)
        watch(hold)
        u.keybd_event(0x12, 0, 2, 0)

    def click():
        show_bar(x)
        watch(.3)
        move(x, u.GetSystemMetrics(1) - 24)
        watch(.25)
        u.mouse_event(2, 0, 0, 0, 0)
        watch(.05)
        u.mouse_event(4, 0, 0, 0, 0)
    while i < times:
        away.go.set()
        watch(1 if u.IsIconic(hwnd) else 3)
        print(now(), f'== volta {i + 1}:', 'Alt+Tab' if flip else 'Alt+Tab rápido' if quick else 'Win+D e Alt+Tab' if desk else f'botão da barra em x={x}')
        if flip:
            # O jogo logo abaixo da janela da frente: um Tab o escolhe.
            u.SetWindowPos(hwnd, w.HWND(away.hwnd), 0, 0, 0, 0, 0x13)
            tab(.7)
        elif quick or desk:
            click()
            watch(3.5)
            if quick:
                tab(1)
            else:
                for vk, up in ((0x5B, 0), (0x44, 0), (0x44, 2), (0x5B, 2)):
                    u.keybd_event(vk, 0, up, 0)
                    watch(.03)
            watch(2.5)
            tab(0)
        else:
            click()
        falls = watch(.8)
        if flip and other < 5 and u.IsIconic(hwnd) and not falls and u.GetForegroundWindow() != hwnd.value:
            other += 1
            print(now(), '   o Alt+Tab escolheu outra janela: de novo')
            continue
        over.clear()
        falls += watch(5)
        end = state(hwnd)
        good = not end['minimizado'] and end['na frente'] and not falls
        ok += good
        print(now(), f'== volta {i + 1}:', 'ficou no jogo' if good else f'CAIU ({falls} vez(es) de volta à barra)',
              f'· {len(over)} animações por cima dele' if stir else '', end)
        i, other = i + 1, 0
    if was:  # Devolve o jogo como estava.
        away.go.set()
        watch(1.5)
    print(f'{ok} de {times} voltas deram certo')
    return 0 if ok == times else 1


def fake_game(argv):
    """O jogo de mentira, do começo ao fim. O nome do programa escolhe os mods: o Windows Animations oficial exclui o
    "NVIDIA Web Helper.exe", e o Window Motion não."""
    source, folder = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'bin', 'jogo.exe'), tempfile.mkdtemp()
    if not os.path.exists(source):
        print('falta compilar: tools/test/build.sh jogo')
        return 1
    copy = shutil.copy(source, os.path.join(folder, 'jogo.exe' if '--oficial' in argv else 'NVIDIA Web Helper.exe'))
    game = subprocess.Popen([copy, '180'], stdout=subprocess.DEVNULL)
    try:
        time.sleep(4)
        codes = [main([os.path.basename(copy), '--volta', '3', *more]) for more in (['--agito'], ['--flip'], ['--rapido'], ['--area'])]
    finally:
        game.kill()
        game.wait()
        shutil.rmtree(folder, ignore_errors=True)
    return max(codes)


def main(argv):
    if '--teste' in argv:
        return fake_game(argv)
    minutes = float(argv[argv.index('--min') + 1]) if '--min' in argv else 60
    name = argv[0] if argv and not argv[0].startswith('--') else 'WorldOfTanks.exe'
    u.SetProcessDPIAware()
    hwnd = game_window(name)
    if not hwnd:
        print(name, 'não está com janela aberta')
        return 1

    def event(_, code, h, obj, child, tid, ms):
        # Só janelas de primeiro nível; os eventos de cursor e de partes de janela não interessam.
        if h and obj == 0 and child == 0 and code in NAMES and (code == 3 or u.GetAncestor(w.HWND(h), 1) == u.GetDesktopWindow()):
            print(now(), f'  {NAMES[code]}: {who(h)}')
            if code == 0x8002 and 'WindowMotionLv.Overlay' in who(h):
                over.append(h)
    u.GetDesktopWindow.restype, over = ctypes.c_void_p, []
    proc = WINEVENT(event)
    hooks = [u.SetWinEventHook(a, b, None, proc, 0, 0, 2) for a, b in ((3, 3), (0x16, 0x17), (0x8002, 0x8003), (0x8017, 0x8018))]
    print(now(), 'observando', name, f'{hwnd.value:x}', state(hwnd))
    last, m = [state(hwnd)], w.MSG()

    def watch(seconds):
        """Observa por um tempo; devolve quantas vezes o jogo se minimizou."""
        end, falls = time.time() + seconds, 0
        while time.time() < end and u.IsWindow(hwnd):
            u.MsgWaitForMultipleObjects(0, None, False, 15, 0x4FF)
            while u.PeekMessageW(ctypes.byref(m), None, 0, 0, 1):
                u.DispatchMessageW(ctypes.byref(m))
            cur, old = state(hwnd), last[0]
            if cur != old:
                print(now(), 'JOGO:', ', '.join(f'{key} {old[key]} → {cur[key]}' for key in cur if cur[key] != old[key]))
                falls += cur['minimizado'] and not old['minimizado']
                last[0] = cur
        return falls
    code = 0
    if '--volta' in argv:
        code = back(hwnd, name, int(argv[argv.index('--volta') + 1]), '--flip' in argv, '--rapido' in argv, '--area' in argv, '--agito' in argv, watch, over)
    else:
        watch(minutes * 60)
    for h in hooks:
        u.UnhookWinEvent(h)
    print(now(), 'fim:', 'o jogo fechou' if not u.IsWindow(hwnd) else 'tempo')
    return code


if __name__ == '__main__':
    if '--volta' in sys.argv or '--teste' in sys.argv:
        tela.livre()
    sys.exit(main(sys.argv[1:]))
