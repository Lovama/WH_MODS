"""Win+E abre sempre maximizado? Abre N janelas do Explorer com pausas diferentes e diz o estado de cada uma.

  python tools/test/wine.py [pausas em s]      padrão: 0.3 0.3 0.3 1 1 1 3 3 3 8 8 8

PC livre: toma o teclado. Só fecha as janelas que abriu.
"""
import ctypes, ctypes.wintypes as w, os, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

sys.stdout.reconfigure(encoding='utf-8')
u = ctypes.WinDLL('user32')
u.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
u.GetForegroundWindow.restype = w.HWND
ENUM = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)


class PLACE(ctypes.Structure):
    _fields_ = [('n', w.UINT), ('f', w.UINT), ('show', w.UINT), ('a', w.POINT), ('b', w.POINT), ('r', w.RECT)]


def folders(all_=False):
    out = set()

    def one(h, _):
        b = ctypes.create_unicode_buffer(32)
        u.GetClassNameW(w.HWND(h), b, 32)
        if b.value == 'CabinetWClass' and (all_ or u.IsWindowVisible(w.HWND(h))):
            out.add(h)
        return True
    u.EnumWindows(ENUM(one), 0)
    return out


def main(gaps):
    tela.acordar()
    tela.livre()
    bad = 0
    for n, gap in enumerate(gaps, 1):
        time.sleep(gap)
        old, hidden = folders(), folders(True) - folders()
        for c, f in ((0x5B, 0), (0x45, 0), (0x45, 2), (0x5B, 2)):
            u.keybd_event(c, 0, f, 0)
        t, new = time.perf_counter(), set()
        while not new and time.perf_counter() - t < 5:
            new = folders() - old
            time.sleep(.004)
        if not new:
            print(f'{n}: a janela não abriu')
            bad += 1
            continue
        h, seen, at = w.HWND(new.pop()), [], time.perf_counter()
        while time.perf_counter() - at < 1.2:
            p, r = PLACE(ctypes.sizeof(PLACE)), w.RECT()
            u.GetWindowPlacement(h, ctypes.byref(p))
            u.GetWindowRect(h, ctypes.byref(r))
            s = (p.show, r.left, r.top, r.right, r.bottom)
            if not seen or seen[-1][1] != s:
                seen.append((round((time.perf_counter() - at) * 1000), s))
            time.sleep(.004)
        ok = bool(u.IsZoomed(h))
        bad += not ok
        pre = 'já existia escondida' if h.value in hidden else 'nova'
        print(f'{n}: pausa {gap} s, {pre}, aberta em {(at - t) * 1000:.0f} ms, {"OK" if ok else "RUIM " + str(seen)}', flush=True)
        u.PostMessageW(h, 0x10, 0, 0)
        t = time.perf_counter()
        while u.IsWindow(h) and u.IsWindowVisible(h) and time.perf_counter() - t < 2:
            time.sleep(.02)
    print('Win+E maximizado →', 'OK' if not bad else f'RUIM ({bad} de {len(gaps)})')
    return bad


if __name__ == '__main__':
    sys.exit(main([float(a) for a in sys.argv[1:]] or [.3, .3, .3, 1, 1, 1, 3, 3, 3, 8, 8, 8]))
