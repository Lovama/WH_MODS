"""Retrato das alças de um processo por tipo (Event, Thread, Section...), mais
GDI, USER, linhas de execução e memória privada. Serve para achar vazamentos:
dois retratos com um intervalo e a diferença mostra o tipo que cresce.

  python tools/test/alcas.py                 um retrato do Explorer
  python tools/test/alcas.py --vigiar 120 15 um retrato a cada 120 s, 15 vezes,
                                             com a diferença para o primeiro
  python tools/test/alcas.py --pid 1234      outro processo
  python tools/test/alcas.py --linhas        linhas de execução por módulo de início
  python tools/test/alcas.py --alvos         para que processos e linhas de execução apontam as alças desses tipos (as
                                             de quem já fechou são as esquecidas)
"""
import ctypes
import ctypes.wintypes as w
import sys
import time
from collections import Counter

ntdll = ctypes.WinDLL("ntdll")
kernel32 = ctypes.WinDLL("kernel32")
user32 = ctypes.WinDLL("user32")
psapi = ctypes.WinDLL("psapi")


class HandleEntry(ctypes.Structure):  # SYSTEM_HANDLE_TABLE_ENTRY_INFO_EX
    _fields_ = [
        ("Object", ctypes.c_void_p),
        ("UniqueProcessId", ctypes.c_size_t),
        ("HandleValue", ctypes.c_size_t),
        ("GrantedAccess", ctypes.c_ulong),
        ("CreatorBackTraceIndex", ctypes.c_ushort),
        ("ObjectTypeIndex", ctypes.c_ushort),
        ("HandleAttributes", ctypes.c_ulong),
        ("Reserved", ctypes.c_ulong),
    ]


def type_names():
    """ObjectTypeIndex → nome (ObjectTypesInformation)."""
    size = 1 << 16
    while True:
        buf = ctypes.create_string_buffer(size)
        need = ctypes.c_ulong()
        st = ntdll.NtQueryObject(None, 3, buf, size, ctypes.byref(need))
        if st == 0:
            break
        size *= 2
        if size > 1 << 24:
            return {}
    count = ctypes.c_ulong.from_buffer(buf, 0).value
    names = {}
    off = ctypes.sizeof(ctypes.c_void_p)  # Aligned after the count.
    for _ in range(count):
        length = ctypes.c_ushort.from_buffer(buf, off).value
        ptr = ctypes.c_void_p.from_buffer(buf, off + 8).value
        name = ctypes.wstring_at(ptr, length // 2) if ptr else "?"
        index = ctypes.c_ubyte.from_buffer(buf, off + 0x5A).value  # TypeIndex
        names[index] = name
        # OBJECT_TYPE_INFORMATION is 0x68 bytes; the name follows, aligned.
        name_bytes = ctypes.c_ushort.from_buffer(buf, off + 2).value  # MaximumLength
        off += 0x68 + ((name_bytes + 7) & ~7)
    return names


def handles_of(pid):
    size = 1 << 22
    while True:
        buf = ctypes.create_string_buffer(size)
        need = ctypes.c_ulong()
        st = ntdll.NtQuerySystemInformation(64, buf, size, ctypes.byref(need))
        if st == 0:
            break
        size = max(size * 2, need.value + (1 << 20))
    count = ctypes.c_size_t.from_buffer(buf, 0).value
    entries = (HandleEntry * count).from_buffer(buf, 2 * ctypes.sizeof(ctypes.c_size_t))
    return Counter(e.ObjectTypeIndex for e in entries if e.UniqueProcessId == pid)


def modules_of(pid):
    """(começo, fim, nome) de cada DLL do processo."""
    proc = ctypes.c_void_p(kernel32.OpenProcess(0x0410, False, pid))
    mods = (ctypes.c_void_p * 2048)()
    need = w.DWORD()
    psapi.EnumProcessModulesEx(proc, mods, ctypes.sizeof(mods), ctypes.byref(need), 3)
    ranges = []
    for m in mods[: need.value // ctypes.sizeof(ctypes.c_void_p)]:
        name = ctypes.create_unicode_buffer(260)
        psapi.GetModuleBaseNameW(proc, ctypes.c_void_p(m), name, 260)

        class ModInfo(ctypes.Structure):
            _fields_ = [("base", ctypes.c_void_p), ("size", w.DWORD), ("entry", ctypes.c_void_p)]

        info = ModInfo()
        psapi.GetModuleInformation(proc, ctypes.c_void_p(m), ctypes.byref(info), ctypes.sizeof(info))
        ranges.append((info.base or 0, (info.base or 0) + info.size, name.value))
    kernel32.CloseHandle(proc)
    return ranges


def targets(pid, names):
    """Para quem apontam as alças de processo e de linha de execução: "programa (vivo/morto)" → quantas."""
    kernel32.OpenProcess.restype = kernel32.GetCurrentProcess.restype = ctypes.c_void_p
    size = 1 << 22
    while True:
        buf = ctypes.create_string_buffer(size)
        need = ctypes.c_ulong()
        if ntdll.NtQuerySystemInformation(64, buf, size, ctypes.byref(need)) == 0:
            break
        size = max(size * 2, need.value + (1 << 20))
    count = ctypes.c_size_t.from_buffer(buf, 0).value
    entries = (HandleEntry * count).from_buffer(buf, 2 * ctypes.sizeof(ctypes.c_size_t))
    source = ctypes.c_void_p(kernel32.OpenProcess(0x0040, False, pid))  # PROCESS_DUP_HANDLE
    me, out = ctypes.c_void_p(kernel32.GetCurrentProcess()), {"Process": Counter(), "Thread": Counter()}
    ranges = modules_of(pid)

    def program(target):
        h = ctypes.c_void_p(kernel32.OpenProcess(0x1000, False, target))
        name, n = ctypes.create_unicode_buffer(512), w.DWORD(512)
        ok = h and kernel32.QueryFullProcessImageNameW(h, 0, name, ctypes.byref(n))
        if h:
            kernel32.CloseHandle(h)
        return name.value.rsplit("\\", 1)[-1] if ok else "já fechado"
    for e in entries:
        kind = names.get(e.ObjectTypeIndex)
        if e.UniqueProcessId != pid or kind not in out:
            continue
        copy, code, start = ctypes.c_void_p(), w.DWORD(), ctypes.c_void_p()
        if not kernel32.DuplicateHandle(source, ctypes.c_void_p(e.HandleValue), me, ctypes.byref(copy), 0, False, 2):
            out[kind]["?"] += 1
            continue
        read = kernel32.GetExitCodeProcess if kind == "Process" else kernel32.GetExitCodeThread
        state = "?" if not read(copy, ctypes.byref(code)) else "viva" if code.value == 259 else "MORTA"
        target = kernel32.GetProcessId(copy) if kind == "Process" else kernel32.GetProcessIdOfThread(copy)
        where = ""
        if kind == "Thread" and target == pid and not ntdll.NtQueryInformationThread(copy, 9, ctypes.byref(start), 8, None):
            where = " de " + next((n for b, t, n in ranges if b <= (start.value or 0) < t), "módulo descarregado")
        out[kind][f"{program(target)}{where} {state} acesso {e.GrantedAccess:#x}"] += 1
        kernel32.CloseHandle(copy)
    return out


def explorer_pid():
    hwnd = user32.FindWindowW("Shell_TrayWnd", None)
    pid = w.DWORD()
    user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
    return pid.value


class Counters(ctypes.Structure):  # PROCESS_MEMORY_COUNTERS_EX
    _fields_ = [("cb", w.DWORD), ("PageFaultCount", w.DWORD)] + [
        (n, ctypes.c_size_t)
        for n in ("PeakWorkingSetSize", "WorkingSetSize", "QuotaPeakPagedPoolUsage", "QuotaPagedPoolUsage",
                  "QuotaPeakNonPagedPoolUsage", "QuotaNonPagedPoolUsage", "PagefileUsage", "PeakPagefileUsage",
                  "PrivateUsage")
    ]


def snapshot(pid, names):
    h = kernel32.OpenProcess(0x1000 | 0x0400 | 0x0010, False, pid)
    c = Counters()
    c.cb = ctypes.sizeof(c)
    psapi.GetProcessMemoryInfo(h, ctypes.byref(c), c.cb)
    gdi = user32.GetGuiResources(h, 0)
    usr = user32.GetGuiResources(h, 1)
    kernel32.CloseHandle(h)
    by_type = handles_of(pid)
    named = Counter({names.get(k, str(k)): v for k, v in by_type.items()})
    named["(memória privada MB)"] = round(c.PrivateUsage / 1048576)
    named["(GDI)"] = gdi
    named["(USER)"] = usr
    return named


def main(argv):
    pid = explorer_pid()
    if "--pid" in argv:
        pid = int(argv[argv.index("--pid") + 1])
    names = type_names()
    if "--alvos" in argv:
        for kind, found in targets(pid, names).items():
            print(kind)
            for k, v in found.most_common(14):
                print(f"{v:8} {k}")
        return
    first = snapshot(pid, names)
    if "--vigiar" not in argv:
        for k, v in first.most_common():
            print(f"{v:8} {k}")
        return
    i = argv.index("--vigiar")
    every, times = int(argv[i + 1]), int(argv[i + 2])
    t0 = time.time()
    for n in range(times):
        time.sleep(every)
        if explorer_pid() != pid:
            print("o Explorer reiniciou: parei")
            return
        now = snapshot(pid, names)
        diff = {k: now[k] - first.get(k, 0) for k in set(now) | set(first)}
        grow = sorted(((v, k) for k, v in diff.items() if v), reverse=True)
        mins = (time.time() - t0) / 60
        print(f"{mins:5.1f} min: " + ", ".join(f"{k} {v:+}" for v, k in grow[:8]), flush=True)


if __name__ == "__main__" and "--linhas" not in sys.argv:
    main(sys.argv[1:])


def threads_by_module(pid):
    """Linhas de execução do processo agrupadas pelo módulo onde começam."""
    TH32CS_SNAPTHREAD = 4

    class ThreadEntry(ctypes.Structure):
        _fields_ = [("dwSize", w.DWORD), ("cntUsage", w.DWORD), ("th32ThreadID", w.DWORD),
                    ("th32OwnerProcessID", w.DWORD), ("tpBasePri", w.LONG), ("tpDeltaPri", w.LONG),
                    ("dwFlags", w.DWORD)]

    ranges = modules_of(pid)
    snap = kernel32.CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0)
    e = ThreadEntry()
    e.dwSize = ctypes.sizeof(e)
    counts = Counter()
    ok = kernel32.Thread32First(snap, ctypes.byref(e))
    while ok:
        if e.th32OwnerProcessID == pid:
            th = kernel32.OpenThread(0x0040, False, e.th32ThreadID)
            start = ctypes.c_void_p()
            ntdll.NtQueryInformationThread(th, 9, ctypes.byref(start), ctypes.sizeof(start), None)
            kernel32.CloseHandle(th)
            addr = start.value or 0
            mod = next((n for b, t, n in ranges if b <= addr < t), hex(addr))
            counts[mod] += 1
        ok = kernel32.Thread32Next(snap, ctypes.byref(e))
    kernel32.CloseHandle(snap)
    return counts


if __name__ == "__main__" and "--linhas" in sys.argv:
    for k, v in threads_by_module(explorer_pid()).most_common(25):
        print(f"{v:6} {k}")
