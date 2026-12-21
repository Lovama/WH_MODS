"""Perfil de uma linha de execução de outro processo: onde o tempo vai, por função, sem instrumentar nada.

  python tools/test/amostra.py <pid> <tid|barra> <segundos> [--fundo N] [--so <texto>] [--tudo]

"barra" = a linha da barra de tarefas do Explorer. Tira a pilha ~500 vezes por segundo (pausa a linha por
~50 us), desenrola com o pilha.py e mostra: quanto do tempo a linha esteve ocupada, os trechos ocupados mais
longos (cada um é um engasgo) e, dentro deles, as funções por tempo inclusivo. --so: só amostras que passam por
uma função ou DLL com esse texto. --tudo: soma todas as amostras ocupadas (para animação, em que cada quadro é
curto) e diz também qual função de mod está mais perto do topo. Usado também por ilha.py --perfil.
"""
import collections
import ctypes
import os
import struct
import sys
import time
from ctypes import wintypes as w

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pilha

k, u, ps = ctypes.WinDLL('kernel32', use_last_error=True), ctypes.windll.user32, ctypes.windll.psapi
k.OpenProcess.restype = k.OpenThread.restype = w.HANDLE
u.FindWindowW.restype = w.HWND
STACK = 48 * 1024


def taskbar():
    pid = w.DWORD()
    tid = u.GetWindowThreadProcessId(w.HWND(u.FindWindowW('Shell_TrayWnd', None)), ctypes.byref(pid))
    return pid.value, tid


def module_list(proc):
    arr, need, name = (ctypes.c_void_p * 4096)(), w.DWORD(), ctypes.create_unicode_buffer(1024)

    class INFO(ctypes.Structure):
        _fields_ = [('base', ctypes.c_void_p), ('size', w.DWORD), ('entry', ctypes.c_void_p)]
    ps.EnumProcessModulesEx(proc, arr, ctypes.sizeof(arr), ctypes.byref(need), 3)
    out = []
    for i in range(need.value // 8):
        info = INFO()
        ps.GetModuleInformation(proc, ctypes.c_void_p(arr[i]), ctypes.byref(info), ctypes.sizeof(info))
        ps.GetModuleFileNameExW(proc, ctypes.c_void_p(arr[i]), name, 1024)
        out.append((info.base, info.size, name.value))
    return sorted(out)


def sample(pid, tid, seconds, stop=None):
    """[(time, regs, rip, rsp, stack bytes)] and the process's modules."""
    proc = w.HANDLE(k.OpenProcess(0x0410, False, pid))
    th = w.HANDLE(k.OpenThread(0x0002 | 0x0008 | 0x0040, False, tid))
    if not proc or not th:
        sys.exit('não consegui abrir o processo ou a linha')
    raw = ctypes.create_string_buffer(1232 + 16)
    ctx = ctypes.addressof(raw) + 15 & ~15
    buf, got = ctypes.create_string_buffer(STACK), ctypes.c_size_t()
    out, end = [], time.perf_counter() + seconds
    ctypes.windll.winmm.timeBeginPeriod(1)
    while time.perf_counter() < end and not (stop and stop()):
        ctypes.c_uint32.from_address(ctx + 0x30).value = 0x10000B  # CONTROL | INTEGER | FLOATING_POINT
        if k.SuspendThread(th) == 0xFFFFFFFF:
            break
        try:
            ok = k.GetThreadContext(th, ctypes.c_void_p(ctx))
            t = time.perf_counter()
            rsp = ctypes.c_uint64.from_address(ctx + 0x98).value
            n = STACK
            while ok and n >= 512 and not k.ReadProcessMemory(proc, ctypes.c_void_p(rsp), buf, n, ctypes.byref(got)):
                n //= 2
        finally:
            k.ResumeThread(th)
        if ok:
            regs = struct.unpack('<16Q', ctypes.string_at(ctx + 0x78, 128))
            out.append((t, regs, ctypes.c_uint64.from_address(ctx + 0xF8).value, rsp, buf.raw[:n]))
        time.sleep(.001)
    ctypes.windll.winmm.timeEndPeriod(1)
    mods = module_list(proc)
    k.CloseHandle(proc), k.CloseHandle(th)
    return out, mods


# Waiting for work, as opposed to waiting inside some work.
IDLE = ('NtUserMsgWaitForMultipleObjectsEx', 'NtUserGetMessage', 'NtUserWaitMessage', 'NtRemoveIoCompletion', 'NtWaitForWorkViaWorkerFactory')


def stacks(samples, mods):
    names, seen = pilha.Names(mods), {}

    def name(addr):
        if addr not in seen:
            at = pilha.where(mods, addr) or hex(addr)
            n = names.of(addr)
            seen[addr] = (at.split('+')[0], n.rsplit('+', 1)[0] if n else at)
        return seen[addr]
    for t, regs, rip, rsp, mem in samples:
        q = lambda a: struct.unpack_from('<Q', mem, a - rsp)[0] if 0 <= a - rsp <= len(mem) - 8 else None  # noqa: E731,B023
        frames, _ = pilha.unwind(mods, q, list(regs), rip)
        yield t, [name(a) for a in frames]




def whole(rows, depth, only):
    """Todas as amostras ocupadas juntas: para uma animação, em que cada quadro é um trechinho."""
    use = [st for st in rows if not only or any(only.lower() in f'{d}!{f}'.lower() for d, f in st)]
    print(f'\n== tudo junto: {len(use)} amostras')
    count, near, top = collections.Counter(), collections.Counter(), collections.Counter()
    for st in use:
        count.update(set(st))
        top[st[0]] += 1
        near[next(((d, f) for d, f in st if '@' in d), ('', '(sem mod na pilha)'))] += 1
    for title, c, n in (('por função (inclusivo)', count, depth), ('a função de mod mais perto do topo', near, depth), ('no topo da pilha', top, 12)):
        print(f'  {title}:')
        for (d, f), v in c.most_common(n):
            print(f'   {v * 100 / len(use):5.1f}%  {d.split("_")[0]}!{f}'[:170])


def report(samples, mods, depth=28, only='', t0=None, top=3):
    rows = list(stacks(samples, mods))
    if not rows:
        print('nenhuma amostra')
        return
    t0 = t0 if t0 is not None else rows[0][0]

    def busy(st):  # The main loop's own wait has a short stack that ends in a system call.
        return not (st[0][0].lower() in ('win32u.dll', 'ntdll.dll') and len(st) < 14)
    runs, cur = [], []
    for t, st in rows:
        if busy(st):
            cur.append((t, st))
        elif cur:
            runs.append(cur)
            cur = []
    if cur:
        runs.append(cur)
    span = rows[-1][0] - rows[0][0]
    n_busy = sum(len(r) for r in runs)
    print(f'{len(rows)} amostras em {span:.2f} s ({len(rows) / span:.0f}/s); ocupada em {n_busy * 100 / len(rows):.0f}% delas')
    if '--tudo' in sys.argv:
        return whole([st for r in runs for _, st in r], depth, only)
    runs = [r for r in runs if len(r) > 1]
    for r in sorted(runs, key=lambda r: r[0][0] - r[-1][0])[:top]:
        ms = (r[-1][0] - r[0][0]) * 1000
        use = [st for _, st in r if not only or any(only.lower() in f'{d}!{f}'.lower() for d, f in st)]
        print(f'\n== {ms:.0f} ms seguidos, a partir de {(r[0][0] - t0) * 1000:.0f} ms ({len(use)} amostras)')
        count, self_time = collections.Counter(), collections.Counter()
        for st in use:
            count.update(set(st))
            self_time[st[0]] += 1
        print('  por função (inclusivo):')
        for (d, f), c in count.most_common(depth):
            print(f'   {c * 100 / len(use):4.0f}%  {d}!{f}'[:190])
        print('  no topo da pilha:')
        for (d, f), c in self_time.most_common(6):
            print(f'   {c * 100 / len(use):4.0f}%  {d}!{f}'[:190])
        mods_only = collections.Counter(d for st in use for d in {d for d, _ in st if '@' in d or 'windhawk' in d.lower() or d.count('_') >= 2 and d.endswith('.dll')})
        print('  mods na pilha:', ', '.join(f'{d} {c * 100 / len(use):.0f}%' for d, c in mods_only.most_common(8)) or 'nenhum')


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    if len(args) < 3:
        sys.exit(__doc__)
    pid, tid = taskbar() if args[1] == 'barra' else (int(args[0]), int(args[1]))
    opt = lambda n, d: sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d  # noqa: E731
    samples, mods = sample(pid, tid, float(args[2]))
    report(samples, mods, int(opt('--fundo', 28)), opt('--so', ''))


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main()
