"""A tela está ligada? Com ela apagada não há vsync e toda medida de quadros e de CPU é falsa (P-019).

  python tools/test/tela.py             diz se a tela está ligada e há quanto tempo ninguém mexe no PC
  python tools/test/tela.py acordar     liga a tela se estiver apagada (mexe o mouse 1 px e volta)

Nas ferramentas: "import tela; tela.acordar()" no começo do teste; a tela fica ligada enquanto o processo viver.
"""
import ctypes
import sys
import time
import uuid
from ctypes import wintypes as w

u, k, p = ctypes.WinDLL('user32'), ctypes.WinDLL('kernel32'), ctypes.WinDLL('powrprof')
CALLBACK = ctypes.WINFUNCTYPE(ctypes.c_ulong, ctypes.c_void_p, ctypes.c_ulong, ctypes.c_void_p)


class SUBSCRIBE(ctypes.Structure):
    _fields_ = [('callback', CALLBACK), ('context', ctypes.c_void_p)]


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


def parado():
    """Segundos desde a última tecla ou movimento do mouse."""
    class INFO(ctypes.Structure):
        _fields_ = [('size', w.UINT), ('time', w.DWORD)]
    info = INFO(8, 0)
    u.GetLastInputInfo(ctypes.byref(info))
    return ((k.GetTickCount() - info.time) & 0xFFFFFFFF) / 1000


def acordar():
    """Liga a tela e a mantém ligada enquanto este processo viver. Devolve True se ela estava apagada."""
    k.SetThreadExecutionState(0x80000003)  # CONTINUOUS | SYSTEM_REQUIRED | DISPLAY_REQUIRED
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


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    if 'acordar' in sys.argv[1:]:
        print('a tela estava apagada: acordei' if acordar() else 'a tela já estava ligada')
    else:
        print('tela', 'ligada' if ligada() else 'APAGADA', f'· ninguém mexe há {parado():.0f} s')
