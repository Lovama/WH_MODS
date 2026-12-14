# dumpstack.py <arquivo .dmp>: exceção, exceções guardadas (0xC000027B), pilha da linha que caiu e mods carregados.
# Os dumps do Explorer ficam em %LOCALAPPDATA%\CrashDumps.
"""Minidump reader: exception, stowed exceptions (0xC000027B) and the crashing thread's stack, as module+offset."""
import struct, sys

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
    for base, msize, name in modules:
        if base <= addr < base + msize:
            return '%s+0x%x' % (name.split('\\')[-1], addr - base)
    return None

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

# The crashing thread: scan its stack for return addresses inside modules.
size, rva = streams[3]
n = struct.unpack_from('<I', data, rva)[0]
for i in range(n):
    off = rva + 4 + i * 48
    t_id, _, _, _, teb, st_start, st_size, st_rva = struct.unpack_from('<IIIIQQII', data, off)
    if t_id != tid:
        continue
    stack = data[st_rva: st_rva + st_size]
    print('pilha da thread %d (varredura, %d bytes):' % (t_id, st_size))
    seen = 0
    for k in range(0, len(stack) - 7, 8):
        v = struct.unpack_from('<Q', stack, k)[0]
        w = where(v)
        if w and not w.lower().startswith(('ntdll', 'kernel', 'ucrtbase', 'msvcp', 'vcruntime')) or (w and seen < 6):
            print('   ', w)
            seen += 1
            if seen > 70:
                break
mods = [m for m in modules if 'windhawk' in m[2].lower() or 'local@' in m[2].lower() or 'lv-' in m[2].lower()]
print('módulos de mods carregados:')
for base, msize, name in mods:
    print('   %x %s' % (base, name.split('\\')[-1]))
