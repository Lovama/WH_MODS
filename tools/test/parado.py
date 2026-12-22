"""O que trabalha com o PC parado: linhas de execução que acordam e gastam CPU sem ninguém mexer em nada.

  python tools/test/parado.py            10 s: explorer, windhawk, lv-fundo, dwm e o Menu Iniciar
  python tools/test/parado.py 20         20 s
  python tools/test/parado.py 10 opera   também os processos com "opera" no nome

Para cada linha: acordadas por segundo (trocas de contexto), CPU em % de um núcleo, o módulo onde ela começou (a DLL
do mod, com a função) e o nome dela. Serve para achar timer curto, laço que não dorme e consulta sem necessidade:
com a tela parada, um mod não deveria acordar mais que algumas vezes por segundo. Precisa do shell elevado.
"""
import ctypes, os, sys, time
from ctypes import wintypes as w

import tela

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
nt = ctypes.WinDLL('ntdll')
k = ctypes.WinDLL('kernel32', use_last_error=True)
ps = ctypes.WinDLL('psapi')
NOMES = {'explorer.exe', 'windhawk.exe', 'lv-fundo.exe', 'dwm.exe', 'startmenuexperiencehost.exe', 'shellhost.exe',
         'lv-convert.exe'}

k.OpenProcess.restype = k.OpenThread.restype = w.HANDLE
k.CloseHandle.argtypes = [w.HANDLE]
nt.NtQueryInformationThread.argtypes = [w.HANDLE, ctypes.c_int, ctypes.c_void_p, w.ULONG, ctypes.c_void_p]
k.GetThreadDescription.argtypes = [w.HANDLE, ctypes.POINTER(ctypes.c_void_p)]
k.LocalFree.argtypes = [ctypes.c_void_p]
ps.EnumProcessModulesEx.argtypes = [w.HANDLE, ctypes.c_void_p, w.DWORD, ctypes.c_void_p, w.DWORD]
ps.GetModuleBaseNameW.argtypes = [w.HANDLE, ctypes.c_void_p, w.LPWSTR, w.DWORD]
ps.GetModuleInformation.argtypes = [w.HANDLE, ctypes.c_void_p, ctypes.c_void_p, w.DWORD]


class USTR(ctypes.Structure):
    _fields_ = [('Length', w.USHORT), ('Max', w.USHORT), ('Buffer', ctypes.c_void_p)]


class THREAD(ctypes.Structure):
    _fields_ = [('KernelTime', ctypes.c_longlong), ('UserTime', ctypes.c_longlong), ('CreateTime', ctypes.c_longlong),
                ('WaitTime', w.ULONG), ('StartAddress', ctypes.c_void_p), ('Pid', ctypes.c_void_p),
                ('Tid', ctypes.c_void_p), ('Priority', ctypes.c_long), ('BasePriority', ctypes.c_long),
                ('ContextSwitches', w.ULONG), ('State', w.ULONG), ('WaitReason', w.ULONG)]


class PROC(ctypes.Structure):
    _fields_ = [('Next', w.ULONG), ('Threads', w.ULONG), ('Reserved', ctypes.c_longlong * 3),
                ('CreateTime', ctypes.c_longlong), ('UserTime', ctypes.c_longlong), ('KernelTime', ctypes.c_longlong),
                ('Image', USTR), ('BasePriority', ctypes.c_long), ('Pid', ctypes.c_void_p), ('Parent', ctypes.c_void_p),
                ('Handles', w.ULONG), ('Session', w.ULONG), ('UniqueKey', ctypes.c_void_p),
                ('Mem', ctypes.c_size_t * 12), ('Io', ctypes.c_longlong * 6)]


def retrato(quer):
    """{(pid, tid): (processo, trocas, tempo de CPU em s)} dos processos escolhidos."""
    size = 4 << 20
    while True:
        buf = ctypes.create_string_buffer(size)
        n = w.ULONG()
        st = nt.NtQuerySystemInformation(5, buf, size, ctypes.byref(n)) & 0xFFFFFFFF
        if st == 0xC0000004:
            size *= 2
            continue
        break
    out, base, off = {}, ctypes.addressof(buf), 0
    while True:
        p = PROC.from_address(base + off)
        nome = ctypes.wstring_at(p.Image.Buffer, p.Image.Length // 2) if p.Image.Buffer else ''
        if quer(nome.lower()):
            for i in range(p.Threads):
                t = THREAD.from_address(base + off + ctypes.sizeof(PROC) + i * ctypes.sizeof(THREAD))
                out[(p.Pid or 0, t.Tid or 0)] = (nome, t.ContextSwitches, (t.KernelTime + t.UserTime) / 1e7)
        if not p.Next:
            return out
        off += p.Next


class MODINFO(ctypes.Structure):
    _fields_ = [('Base', ctypes.c_void_p), ('Size', w.DWORD), ('Entry', ctypes.c_void_p)]


def modulos(pid):
    h = k.OpenProcess(0x0410, False, pid)
    if not h:
        return []
    arr = (ctypes.c_void_p * 4096)()
    need = w.DWORD()
    out = []
    if ps.EnumProcessModulesEx(h, arr, ctypes.sizeof(arr), ctypes.byref(need), 3):
        for i in range(need.value // ctypes.sizeof(ctypes.c_void_p)):
            name = ctypes.create_unicode_buffer(260)
            mi = MODINFO()
            ps.GetModuleBaseNameW(h, arr[i], name, 260)
            ps.GetModuleInformation(h, arr[i], ctypes.byref(mi), ctypes.sizeof(mi))
            out.append((mi.Base or 0, mi.Size, name.value))
    k.CloseHandle(h)
    return out


def origem(tid, mods, cache={}):
    h = k.OpenThread(0x0040, False, tid) or k.OpenThread(0x0800, False, tid)
    if not h:
        return '?', ''
    addr = ctypes.c_void_p()
    nt.NtQueryInformationThread(h, 9, ctypes.byref(addr), ctypes.sizeof(addr), None)
    desc = ctypes.c_void_p()
    nome = ''
    if k.GetThreadDescription(h, ctypes.byref(desc)) >= 0 and desc.value:
        nome = ctypes.wstring_at(desc.value)
        k.LocalFree(desc)
    k.CloseHandle(h)
    a = addr.value or 0
    for b, s, n in mods:
        if b <= a < b + s:
            fn = ''
            if n.startswith('local@'):
                try:
                    import vigia
                    path = next(p for p in (os.path.join(vigia.versoes.MODS, d, n) for d in ('64', '32')) if os.path.exists(p))
                    if path not in cache:
                        cache[path] = vigia.exports(path)
                    fn = next((x for r, x in reversed(cache[path]) if r <= a - b), '')
                except Exception:  # noqa: BLE001
                    pass
                n = n.rsplit('_', 2)[0].replace('local@', '')
            return n + (f' › {demangle(fn)}' if fn else f'+0x{a - b:x}'), nome
    return f'0x{a:x}', nome


def demangle(s):
    """_ZL9FrameLoopPv → FrameLoop (o bastante para reconhecer)."""
    import re
    m = re.match(r'_ZN?L?(\d+)', s)
    if not m:
        return s
    n = int(m.group(1))
    return s[m.end():m.end() + n]


def main(argv):
    secs = float(argv[0]) if argv and argv[0].replace('.', '').isdigit() else 10
    extra = [a.lower() for a in argv if not a.replace('.', '').isdigit()]
    quer = lambda n: n in NOMES or any(e in n for e in extra)  # noqa: E731
    a, t0 = retrato(quer), time.perf_counter()
    time.sleep(secs)
    b, dt = retrato(quer), time.perf_counter() - t0
    mods, linhas, por = {}, [], {}
    for key, (nome, cs, cpu) in b.items():
        cs0, cpu0 = a[key][1:] if key in a else (0, 0.0)
        wake, use = (cs - cs0) / dt, 100 * (cpu - cpu0) / dt
        p = por.setdefault((key[0], nome), [0.0, 0.0, 0])
        p[0] += wake; p[1] += use; p[2] += 1
        if wake >= 1 or use >= 0.05:
            linhas.append((wake, use, key, nome))
    print(f'{dt:.1f} s parado. Processos (acordadas/s, CPU em % de um núcleo):')
    for (pid, nome), (wake, use, n) in sorted(por.items(), key=lambda x: -x[1][0]):
        print(f'  {nome} {pid}: {wake:.0f}/s, {use:.2f}%, {n} linhas')
    print('\nLinhas que mais acordam:')
    for wake, use, (pid, tid), nome in sorted(linhas, reverse=True)[:45]:
        if pid not in mods:
            mods[pid] = modulos(pid)
        onde, desc = origem(tid, mods[pid])
        print(f'  {wake:7.1f}/s {use:6.2f}%  {nome} {pid}/{tid}  {onde}' + (f'  «{desc}»' if desc else ''))


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    tela.acordar()
    main(sys.argv[1:])
