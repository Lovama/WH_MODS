# dumpstack.py <arquivo .dmp> [--varredura] [--todas]: exceção, exceções guardadas (0xC000027B), pilha da linha que
# caiu (com nomes, quando o Windhawk tem os símbolos) e mods carregados. --todas: as pilhas de todas as linhas.
# Os dumps do Explorer ficam em %LOCALAPPDATA%\CrashDumps.
"""Minidump reader: exception, stowed exceptions (0xC000027B) and the crashing thread's stack, as module+offset.

The stack is really unwound (the .pdata tables of the DLLs on disk), so every line is a caller that was running.
--varredura scans the raw stack memory instead: it also shows leftovers of calls that had already returned.
"""
import os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pilha

path = sys.argv[1]
data = open(path, 'rb').read()
sig, ver, nstreams, dir_rva = struct.unpack_from('<4sIII', data, 0)
assert sig == b'MDMP'
streams = {}
for i in range(nstreams):
    t, size, rva = struct.unpack_from('<III', data, dir_rva + i * 12)
    streams.setdefault(t, (size, rva))

def mdstr(rva):
    n = struct.unpack_from('<I', data, rva)[0]
    return data[rva + 4: rva + 4 + n].decode('utf-16-le', 'replace')

modules = []
size, rva = streams[4]
n = struct.unpack_from('<I', data, rva)[0]
for i in range(n):
    off = rva + 4 + i * 108
    base, msize, _, ts, name_rva = struct.unpack_from('<QIIII', data, off)
    modules.append((base, msize, mdstr(name_rva)))
modules.sort()

def where(addr):
    return pilha.where(modules, addr)

ranges = []
if 9 in streams:
    size, rva = streams[9]
    cnt, base_rva = struct.unpack_from('<QQ', data, rva)
    cur = base_rva
    for i in range(cnt):
        start, dsize = struct.unpack_from('<QQ', data, rva + 16 + i * 16)
        ranges.append((start, dsize, cur))
        cur += dsize
if 5 in streams:
    size, rva = streams[5]
    cnt = struct.unpack_from('<I', data, rva)[0]
    for i in range(cnt):
        start, dsize, mrva = struct.unpack_from('<QII', data, rva + 4 + i * 16)
        ranges.append((start, dsize, mrva))

def read(addr, n):
    for start, dsize, frva in ranges:
        if start <= addr and addr + n <= start + dsize:
            return data[frva + addr - start: frva + addr - start + n]
    return None

def q(addr):
    b = read(addr, 8)
    return struct.unpack('<Q', b)[0] if b else None

tid = code = None  # Sem exceção: um retrato tirado de um programa vivo (use --todas).
if 6 in streams:
    size, rva = streams[6]
    tid = struct.unpack_from('<I', data, rva)[0]
    code, flags, rec, addr, nparams = struct.unpack_from('<IIQQI', data, rva + 8)
    params = struct.unpack_from('<15Q', data, rva + 8 + 32)
    print('exceção 0x%08x em %s, thread %d' % (code, where(addr), tid))
if code == 0xC000027B:
    arr, count = params[0], params[1]
    for i in range(count):
        p = q(arr + i * 8)
        hdr = read(p, 48) if p else None
        if not hdr:
            print('  guardada %d: sem memória' % i)
            continue
        hsize, hsig, hr, form_tid = struct.unpack_from('<IIiI', hdr, 0)
        form = form_tid & 3
        print('  guardada %d: assinatura %r, HRESULT 0x%08x, forma %d, thread %d' % (i, struct.pack('<I', hsig), hr & 0xffffffff, form, form_tid >> 2))
        if form == 1:
            exaddr, wsize, words, stack = struct.unpack_from('<QIIQ', hdr, 16)
            print('    endereço %s, %d quadros' % (where(exaddr), words))
            for k in range(min(words, 40)):
                ra = q(stack + k * 8)
                print('    ', where(ra) if ra else '?', '' if ra else '')
        elif form == 2:
            text_ptr = struct.unpack_from('<Q', hdr, 16)[0]
            raw = read(text_ptr, 512) or b''
            print('    texto:', raw.decode('utf-16-le', 'replace').split('\x00')[0])

def threads():
    size, rva = streams[3]
    for i in range(struct.unpack_from('<I', data, rva)[0]):
        t_id, _, _, _, teb, start, ssize, srva, csize, crva = struct.unpack_from('<IIIIQQIIII', data, rva + 4 + i * 48)
        ranges.append((start, ssize, srva))
        yield t_id, crva, data[srva: srva + ssize]


def show(t_id, ctx, names):
    regs = list(struct.unpack_from('<16Q', data, ctx + 0x78))
    frames, why = pilha.unwind(modules, q, regs, struct.unpack_from('<Q', data, ctx + 0xF8)[0])
    print('pilha da linha %d (%d chamadas, %s):' % (t_id, len(frames), why))
    for a in frames:
        print('   ', where(a) or '0x%x' % a, '', names.of(a))
    return len(frames)


def scan(t_id, stack):
    print('pilha da thread %d (varredura, %d bytes: inclui restos de chamadas que já voltaram):' % (t_id, len(stack)))
    seen = 0
    for k in range(0, len(stack) - 7, 8):
        w = where(struct.unpack_from('<Q', stack, k)[0])
        if w and (seen < 6 or not w.lower().startswith(('ntdll', 'kernel', 'ucrtbase', 'msvcp', 'vcruntime'))):
            print('   ', w)
            seen += 1
            if seen > 70:
                break


names = pilha.Names(modules)
all_threads = list(threads())
ex_ctx = struct.unpack_from('<II', data, streams[6][1] + 8 + 152)[1] if tid else 0
for t_id, ctx, stack in all_threads:
    if t_id == tid:
        if '--varredura' in sys.argv or show(t_id, ex_ctx, names) < 4:
            scan(t_id, stack)
if '--todas' in sys.argv:
    for t_id, ctx, stack in all_threads:
        if t_id != tid:
            show(t_id, ctx, names)
mods = [m for m in modules if 'windhawk' in m[2].lower() or 'local@' in m[2].lower() or 'lv-' in m[2].lower()]
print('módulos de mods carregados:')
for base, msize, name in mods:
    print('   %x %s' % (base, name.split('\\')[-1]))
