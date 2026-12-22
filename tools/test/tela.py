"""A tela está ligada, e o PC está livre? Toda ferramenta de teste passa por aqui antes de medir ou de tomar o mouse.

  python tools/test/tela.py             diz se a tela está ligada e há quanto tempo ninguém mexe no PC
  python tools/test/tela.py acordar     liga a tela se estiver apagada (mexe o mouse 1 px e volta)
  python tools/test/tela.py livre       sai com 1 se alguém usou o PC há menos de 1 minuto (os .ps1 usam o livre.ps1)
  python tools/test/tela.py fim         a entrada mais recente foi do teste, não do dono

Nas ferramentas em Python, uma linha no começo:
  tela.acordar()   as que só leem e medem. Com a tela apagada não há vsync, e toda medida é falsa (P-019)
  tela.livre()     as que mexem o mouse, apertam teclas ou tomam o primeiro plano. Com o dono no PC, o teste não começa:
                   em 21/12 um teste da barra ficou puxando o mouse dele para o pé da tela. Só com o ok dele (ou se ele
                   disse que saiu): "--ja" no comando ou LV_TESTE_JA=1. Se ele voltar no meio, o teste seguinte não começa
"""
import atexit
import ctypes
import os
import sys
import threading
import time
import uuid
from ctypes import wintypes as w

u, k, p = ctypes.WinDLL('user32'), ctypes.WinDLL('kernel32'), ctypes.WinDLL('powrprof')
u.CreateWindowExW.restype = w.HWND
CALLBACK = ctypes.WINFUNCTYPE(ctypes.c_ulong, ctypes.c_void_p, ctypes.c_ulong, ctypes.c_void_p)
MARK = os.path.join(os.environ['LOCALAPPDATA'], 'lv-teste-entrada')  # O instante da última entrada feita por um teste.


class SUBSCRIBE(ctypes.Structure):
    _fields_ = [('callback', CALLBACK), ('context', ctypes.c_void_p)]


class DEVICE(ctypes.Structure):
    _fields_ = [('page', w.USHORT), ('usage', w.USHORT), ('flags', w.DWORD), ('hwnd', w.HWND)]


class HEADER(ctypes.Structure):
    _fields_ = [('type', w.DWORD), ('size', w.DWORD), ('device', w.HANDLE), ('param', w.WPARAM)]


def ligada():
    """True com a tela ligada (ou escurecida), False apagada. O Windows responde na hora em que se registra."""
    state = []

    def changed(_, __, setting):
        if setting:
            state.append(ctypes.cast(setting + 20, ctypes.POINTER(ctypes.c_ulong))[0])
        return 0
    cb, handle = CALLBACK(changed), ctypes.c_void_p()
    guid = (ctypes.c_ubyte * 16).from_buffer_copy(uuid.UUID('6fe69556-704a-47a0-8f24-c28d936fda47').bytes_le)
    sub = SUBSCRIBE(cb, None)
    if p.PowerSettingRegisterNotification(ctypes.byref(guid), 2, ctypes.byref(sub), ctypes.byref(handle)):
        return True
    for _ in range(50):
        if state:
            break
        time.sleep(.01)
    p.PowerSettingUnregisterNotification(handle)
    return not state or state[-1] != 0


def ultima():
    """O instante (GetTickCount) da última tecla ou movimento do mouse, de verdade ou simulado."""
    class INFO(ctypes.Structure):
        _fields_ = [('size', w.UINT), ('time', w.DWORD)]
    info = INFO(8, 0)
    u.GetLastInputInfo(ctypes.byref(info))
    return info.time


def parado():
    """Segundos desde a última tecla ou movimento do mouse."""
    return ((k.GetTickCount() - ultima()) & 0xFFFFFFFF) / 1000


def acordar():
    """Liga a tela e a mantém ligada enquanto este processo viver. Devolve True se ela estava apagada."""
    k.SetThreadExecutionState(0x80000003)  # CONTINUOUS | SYSTEM_REQUIRED | DISPLAY_REQUIRED
    k.SetThreadExecutionState(2)  # Zera o relógio de apagar a tela: vale também depois que este processo sair.
    if ligada():
        return False
    for _ in range(3):
        u.mouse_event(1, 1, 0, 0, 0)
        time.sleep(.05)
        u.mouse_event(1, ctypes.c_ulong(-1), 0, 0, 0)
        for _ in range(30):
            time.sleep(.1)
            if ligada():
                time.sleep(2)  # O monitor e o compositor levam um instante para voltar a 180 Hz.
                return True
    raise SystemExit('a tela está apagada e não acordou: nada do que se medir agora vale')


def ocupado(limit=60):
    """Segundos desde que alguém mexeu no PC, se foi há pouco; None se está livre. A entrada dos nossos testes não conta."""
    try:
        ours = int(open(MARK).read()) == ultima()
    except (OSError, ValueError):
        ours = False
    return None if ours or parado() >= limit else parado()


class Dono(threading.Thread):
    """Ouve o mouse e o teclado de verdade enquanto o teste roda: a entrada simulada chega sem aparelho."""

    def __init__(self):
        super().__init__(daemon=True)
        self.back = False
        self.start()

    def run(self):
        hwnd = u.CreateWindowExW(0, 'Message', None, 0, 0, 0, 0, 0, w.HWND(-3), None, None, None)
        devices = (DEVICE * 2)(*[DEVICE(1, usage, 0x100, hwnd) for usage in (2, 6)])  # INPUTSINK: mouse e teclado.
        u.RegisterRawInputDevices(devices, 2, ctypes.sizeof(DEVICE))
        m, head = w.MSG(), HEADER()
        while not self.back and u.GetMessageW(ctypes.byref(m), None, 0, 0) > 0:
            size = w.UINT(ctypes.sizeof(head))
            if m.message == 0xFF and u.GetRawInputData(ctypes.c_void_p(m.lParam), 0x10000005, ctypes.byref(head),
                                                       ctypes.byref(size), size.value) != 0xFFFFFFFF:
                self.back = bool(head.device)
            u.DefWindowProcW(m.hWnd, m.message, w.WPARAM(m.wParam), w.LPARAM(m.lParam))


def fim(owner=None, mouse=None):
    """No fim do teste: a última entrada foi dele. Se o dono voltou no meio, não marca, e o próximo teste não começa."""
    if owner and owner.back:
        print('alguém mexeu no PC durante o teste: o resultado pode estar errado')
        return
    if mouse:  # De volta aonde estava: esquecido sobre a barra, ele não a deixa se esconder.
        u.SetCursorPos(mouse.x, mouse.y)
        u.mouse_event(1, 0, 0, 0, 0)
        time.sleep(.05)
    with open(MARK, 'w') as fh:
        fh.write(str(ultima()))


def livre(watch=True):
    """Não deixa o teste começar se há alguém no PC; senão liga a tela e segue, de olho na volta do dono."""
    if '--ja' in sys.argv:
        sys.argv.remove('--ja')
        os.environ['LV_TESTE_JA'] = '1'
    busy = None if os.environ.get('LV_TESTE_JA') else ocupado()
    if busy is not None:
        print(f'não começou: alguém usou o PC há {busy:.0f} s, e este teste toma o mouse, o teclado ou a tela. Avisar o dono e '
              'esperar o ok dele (depois: --ja no comando, ou LV_TESTE_JA=1)')
        sys.exit(1)
    acordar()
    if watch and not any(isinstance(t, Dono) for t in threading.enumerate()):
        os.environ['LV_TESTE_JA'] = '1'  # Os testes que este chamar não tomam a entrada dele pela do dono.
        mouse = w.POINT()
        u.GetCursorPos(ctypes.byref(mouse))
        atexit.register(fim, Dono(), mouse)


def jogo_aberto():
    """O World of Tanks de verdade está rodando? Um teste com o jogo de mentira tomaria o lugar dele no mod, e um cartão por
    cima da tela cheia tira o dono da partida (P-044)."""
    import subprocess
    out = subprocess.run(['powershell', '-NoProfile', '-Command', '(Get-Process WorldOfTanks -EA SilentlyContinue).Path'],
                         capture_output=True, text=True).stdout
    return any(line.strip() and 'lv-' not in line for line in out.splitlines())


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    what = next((a for a in sys.argv[1:] if not a.startswith('-')), '')
    if what == 'acordar':
        print('a tela estava apagada: acordei' if acordar() else 'a tela já estava ligada')
    elif what == 'fim':
        fim()
    elif what == 'livre':
        livre(watch=False)
    else:
        busy = ocupado()
        print('tela', 'ligada' if ligada() else 'APAGADA', f'· ninguém mexe há {parado():.0f} s ·',
              'livre para testes' if busy is None else 'EM USO: não testar com mouse, teclado ou tela')
