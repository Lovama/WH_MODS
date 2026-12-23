# console.py [vezes] [programa...]: um programa de console num terminal moderno (ConPTY) cai ao abrir? (P-054)
# Não toma a tela. A janela do pseudoterminal é do conhost, mas o Windows a dá como do programa: um mod que mexe
# nela por dentro do programa lê memória de outro processo e o derruba.
"""Starts a console program N times inside a pseudoconsole and counts the ones that die at start."""
import ctypes, sys, time
from ctypes import wintypes as w

k = ctypes.WinDLL('kernel32', use_last_error=True)


class COORD(ctypes.Structure):
    _fields_ = [('X', ctypes.c_short), ('Y', ctypes.c_short)]


class SI(ctypes.Structure):
    _fields_ = [('cb', w.DWORD), ('r', w.LPWSTR), ('d', w.LPWSTR), ('t', w.LPWSTR)] + \
               [(n, w.DWORD) for n in 'x y xs ys xc yc fa flags'.split()] + \
               [('show', w.WORD), ('cb2', w.WORD), ('r2', ctypes.c_void_p), ('i', w.HANDLE), ('o', w.HANDLE),
                ('e', w.HANDLE), ('attrs', ctypes.c_void_p)]


class PI(ctypes.Structure):
    _fields_ = [('p', w.HANDLE), ('t', w.HANDLE), ('pid', w.DWORD), ('tid', w.DWORD)]


k.CreatePseudoConsole.argtypes = [COORD, w.HANDLE, w.HANDLE, w.DWORD, ctypes.POINTER(w.HANDLE)]
k.ClosePseudoConsole.argtypes = [w.HANDLE]
k.InitializeProcThreadAttributeList.argtypes = [ctypes.c_void_p, w.DWORD, w.DWORD, ctypes.POINTER(ctypes.c_size_t)]
k.UpdateProcThreadAttribute.argtypes = [ctypes.c_void_p, w.DWORD, ctypes.c_size_t, ctypes.c_void_p, ctypes.c_size_t,
                                        ctypes.c_void_p, ctypes.c_void_p]
k.CreateProcessW.argtypes = [w.LPCWSTR, w.LPWSTR, ctypes.c_void_p, ctypes.c_void_p, w.BOOL, w.DWORD, ctypes.c_void_p,
                             w.LPCWSTR, ctypes.c_void_p, ctypes.POINTER(PI)]
k.CreatePipe.argtypes = [ctypes.POINTER(w.HANDLE), ctypes.POINTER(w.HANDLE), ctypes.c_void_p, w.DWORD]
k.PeekNamedPipe.argtypes = [w.HANDLE, ctypes.c_void_p, w.DWORD, ctypes.c_void_p, ctypes.POINTER(w.DWORD), ctypes.c_void_p]
k.ReadFile.argtypes = [w.HANDLE, ctypes.c_void_p, w.DWORD, ctypes.POINTER(w.DWORD), ctypes.c_void_p]
k.WaitForSingleObject.argtypes = [w.HANDLE, w.DWORD]
k.GetExitCodeProcess.argtypes = [w.HANDLE, ctypes.POINTER(w.DWORD)]
k.TerminateProcess.argtypes = [w.HANDLE, w.UINT]
k.CloseHandle.argtypes = [w.HANDLE]


def once(command, wait_before):
    in_r, in_w, out_r, out_w = w.HANDLE(), w.HANDLE(), w.HANDLE(), w.HANDLE()
    k.CreatePipe(ctypes.byref(in_r), ctypes.byref(in_w), None, 0)
    k.CreatePipe(ctypes.byref(out_r), ctypes.byref(out_w), None, 1 << 20)
    console = w.HANDLE()
    if k.CreatePseudoConsole(COORD(120, 30), in_r, out_w, 0, ctypes.byref(console)):
        raise SystemExit('RUIM: CreatePseudoConsole falhou')
    time.sleep(wait_before)  # o conhost já está de pé e com a janela dele presa pelos mods
    size = ctypes.c_size_t()
    k.InitializeProcThreadAttributeList(None, 1, 0, ctypes.byref(size))
    attrs = ctypes.create_string_buffer(size.value)
    k.InitializeProcThreadAttributeList(attrs, 1, 0, ctypes.byref(size))
    k.UpdateProcThreadAttribute(attrs, 0, 0x20016, console, ctypes.sizeof(w.HANDLE), None, None)
    si = SI(); si.cb = ctypes.sizeof(SI); si.attrs = ctypes.addressof(attrs); si.flags = 0x100
    pi = PI()
    if not k.CreateProcessW(None, ctypes.create_unicode_buffer(command), None, None, False, 0x80000, None, None,
                            ctypes.byref(si), ctypes.byref(pi)):
        raise SystemExit(f'RUIM: não abriu {command} ({ctypes.get_last_error()})')
    end = time.time() + 20
    while k.WaitForSingleObject(pi.p, 20) and time.time() < end:
        n = w.DWORD()  # esvazia a saída, senão o programa pode parar esperando
        if k.PeekNamedPipe(out_r, None, 0, None, ctypes.byref(n), None) and n.value:
            buf = ctypes.create_string_buffer(n.value)
            k.ReadFile(out_r, buf, n.value, ctypes.byref(n), None)
    code = w.DWORD()
    k.GetExitCodeProcess(pi.p, ctypes.byref(code))
    if code.value == 259:
        k.TerminateProcess(pi.p, 1)
    for h in (pi.p, pi.t, in_w, out_w, in_r):
        k.CloseHandle(h)
    k.CloseHandle(out_r)
    k.ClosePseudoConsole(console)
    return code.value


if __name__ == '__main__':
    times = int(sys.argv[1]) if len(sys.argv) > 1 else 20
    command = ' '.join(sys.argv[2:]) or 'pwsh.exe -NoProfile -NonInteractive -Command exit'
    codes = [once(command, 0.6 * (i % 3)) for i in range(times)]
    bad = [f'0x{c:08X}' for c in codes if c]
    print(f'{"RUIM" if bad or not times else "OK"}: {times - len(bad)} de {times} abriram e fecharam sem cair'
          + (f'; códigos: {", ".join(bad)}' if bad else ''))
    sys.exit(1 if bad or not times else 0)
