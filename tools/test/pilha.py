"""A pilha de verdade de uma linha de execução: desenrola pelas tabelas das DLLs do disco (.pdata) e dá nome às
funções com os símbolos que o Windhawk já tem (nunca baixa nada) e com as exportações das nossas DLLs.

Usado por dumpstack.py (um dump) e amostra.py (um processo vivo).
"""
import bisect
import ctypes
import os
import struct
import sys


class Image:
    """A DLL on disk: sections and unwind tables, enough to walk a stack through it."""
    cache = {}

    def __init__(self, file):
        self.d = d = open(file, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        count, opt_size = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]
        opt = pe + 24
        self.secs = [struct.unpack_from('<IIII', d, opt + opt_size + i * 40 + 8) for i in range(count)]
        rva, size = struct.unpack_from('<II', d, opt + 112 + 3 * 8)
        off = self.off(rva)
        self.funcs = sorted(struct.iter_unpack('<III', d[off:off + size // 12 * 12])) if size else []
        self.starts = [f[0] for f in self.funcs]

    @classmethod
    def of(cls, file):
        if file not in cls.cache:
            try:
                cls.cache[file] = cls(file)
            except (OSError, struct.error, TypeError):
                cls.cache[file] = None
        return cls.cache[file]

    def off(self, rva):
        for vsize, va, rsize, raw in self.secs:
            if va <= rva < va + max(vsize, rsize):
                return rva - va + raw
        return None

    def func(self, rva):
        i = bisect.bisect_right(self.starts, rva) - 1
        return self.funcs[i] if i >= 0 and rva < self.funcs[i][1] else None


def module(modules, addr):
    i = bisect.bisect_right(modules, (addr, 1 << 60)) - 1
    return modules[i] if i >= 0 and addr < modules[i][0] + modules[i][1] else None


def where(modules, addr):
    m = module(modules, addr)
    return '%s+0x%x' % (m[2].split('\\')[-1], addr - m[0]) if m else None


REGS = ('Rax', 'Rcx', 'Rdx', 'Rbx', 'Rsp', 'Rbp', 'Rsi', 'Rdi', 'R8', 'R9', 'R10', 'R11', 'R12', 'R13', 'R14', 'R15')


def unwind(modules, q, regs, rip, limit=200):
    """The callers of rip, following the DLLs' unwind codes. Returns ([address], why it stopped).

    modules: [(base, size, path)] sorted; q(address): the 8 bytes there, or None; regs: the 16 registers (see REGS)."""
    out = []
    for step in range(limit):
        out.append(rip)
        mod = module(modules, rip)
        if not mod:
            return out, 'endereço fora de qualquer módulo'
        img = Image.of(mod[2])
        if not img:
            return out, 'sem a DLL no disco: ' + mod[2].split('\\')[-1]
        rva = rip - mod[0]
        fn = img.func(rva if step == 0 else rva - 1)
        machine = False
        inside = rva - fn[0] if fn and step == 0 else None  # Only the innermost one may be in its prologue.
        while fn:
            u = img.off(fn[2])
            flags, prolog, n, frame = img.d[u] >> 3, img.d[u + 1], img.d[u + 2], img.d[u + 3]
            codes = struct.unpack_from('<%dH' % n, img.d, u + 4)
            if frame & 15 and (inside is None or inside >= prolog):
                regs[4] = regs[frame & 15] - (frame >> 4) * 16
            i = 0
            while i < n:
                at, op, info = codes[i] & 255, codes[i] >> 8 & 15, codes[i] >> 12
                run = inside is None or at <= inside
                used = 1
                if op == 0:
                    if run:
                        regs[info] = q(regs[4]) or 0
                        regs[4] += 8
                elif op == 1:
                    used = 3 if info else 2
                    if run:
                        regs[4] += codes[i + 1] | codes[i + 2] << 16 if info else codes[i + 1] * 8
                elif op == 2:
                    regs[4] += info * 8 + 8 if run else 0
                elif op == 4:
                    used = 2
                    if run:
                        regs[info] = q(regs[4] + codes[i + 1] * 8) or 0
                elif op == 5:
                    used = 3
                    if run:
                        regs[info] = q(regs[4] + (codes[i + 1] | codes[i + 2] << 16)) or 0
                elif op == 8:
                    used = 2
                elif op == 9:
                    used = 3
                elif op == 10:  # Interrupted by an exception: the full state is on the stack.
                    regs[4] += 8 if info else 0
                    rip, regs[4] = q(regs[4]) or 0, q(regs[4] + 24) or 0
                    machine = True
                i += used
            inside = None
            fn = struct.unpack_from('<III', img.d, u + 4 + (n + 1 & ~1) * 2) if flags & 4 else None
        if not machine:
            rip = q(regs[4])
            regs[4] += 8
        if not rip:
            return out, 'fim da pilha' if step > 3 else 'a memória da pilha não está no dump'
    return out, 'limite'


class Names:
    """Function names: the PDBs Windhawk already has (never downloads), and the exports of our DLLs."""

    def __init__(self, modules):
        self.modules = modules
        self.dbg = self.sym = None
        self.done = {}
        try:
            sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
            import simbolos
            from ctypes import wintypes as w
            self.sym, self.w = simbolos, w
            self.dbg = dbg = ctypes.WinDLL(r'C:\Windows\System32\dbghelp.dll')
            self.proc = w.HANDLE(0x1235)
            dbg.SymSetOptions(0x2 | 0x10 | 0x80000 | 0x200)
            dbg.SymInitializeW.argtypes = [w.HANDLE, w.LPCWSTR, w.BOOL]
            dbg.SymInitializeW(self.proc, '', False)
            dbg.SymSetSearchPathW.argtypes = [w.HANDLE, w.LPCWSTR]
            dbg.SymLoadModuleExW.restype = ctypes.c_uint64
            dbg.SymLoadModuleExW.argtypes = [w.HANDLE, w.HANDLE, w.LPCWSTR, w.LPCWSTR, ctypes.c_uint64, w.DWORD,
                                             ctypes.c_void_p, w.DWORD]
            dbg.SymFromAddrW.argtypes = [w.HANDLE, ctypes.c_uint64, ctypes.POINTER(ctypes.c_uint64),
                                         ctypes.POINTER(simbolos.SymbolInfo)]
        except Exception:  # noqa: BLE001
            self.dbg = None

    def of(self, addr):
        mod = module(self.modules, addr)
        if not mod or not self.dbg:
            return ''
        if mod[2] not in self.done:
            ok = 'local@' in mod[2]
            try:
                # Os nossos: só têm PDB (e os nomes das funções internas) na DLL de teste do ilha.py --perfil.
                self.dbg.SymSetSearchPathW(self.proc, os.environ['TEMP'] if ok else self.sym.pdb_dir(mod[2]))
                ok = True
            except (SystemExit, OSError, ValueError):
                pass
            if ok:
                self.dbg.SymLoadModuleExW(self.proc, None, mod[2], None, mod[0], mod[1], None, 0)
            self.done[mod[2]] = ok
        if not self.done[mod[2]]:
            return ''
        info = self.sym.SymbolInfo()
        info.SizeOfStruct, info.MaxNameLen = 88, 2000
        disp = ctypes.c_uint64()
        if not self.dbg.SymFromAddrW(self.proc, addr, ctypes.byref(disp), ctypes.byref(info)):
            return ''
        return short(info.Name) + '+0x%x' % disp.value


def short(name):
    """Without the endless winrt templates: winrt::impl::produce<A,B>::F -> produce<A>::F."""
    out, depth = [], 0
    for c in name:
        depth += c == '<'
        if depth < 1 or (depth == 1 and c not in ','):
            out.append(c)
        elif depth == 1:
            depth += 100  # The first argument is enough.
        if c == '>':
            depth -= 1
            if depth % 100 == 0 and depth >= 100:
                depth = 0
                out.append('>')
    return ''.join(out).replace('winrt::impl::', '').replace('winrt::', '')[:170]
