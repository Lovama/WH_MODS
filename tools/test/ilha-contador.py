"""Simula um download na tabela de progresso (a pílula da Barra de downloads), sem baixar nada.

Uso: python tools/test/ilha-contador.py [segundos por estado, padrão 4]
Mostra na pílula: baixando (55% -> 70%, com velocidade e tempo), pausado, pronto, falhou. (O nome do arquivo é de quando o
contador ficava na ilha; desde 19/12 a ilha é só música.)
"""
import ctypes, os, sys, time
from ctypes import wintypes

k = ctypes.WinDLL('kernel32', use_last_error=True)
k.CreateFileMappingW.restype = wintypes.HANDLE
k.CreateFileMappingW.argtypes = [wintypes.HANDLE, ctypes.c_void_p, wintypes.DWORD, wintypes.DWORD,
                                 wintypes.DWORD, wintypes.LPCWSTR]
k.MapViewOfFile.restype = ctypes.c_void_p
k.MapViewOfFile.argtypes = [wintypes.HANDLE, wintypes.DWORD, wintypes.DWORD, wintypes.DWORD, ctypes.c_size_t]
SLOT = 656  # LvProgressSlot: pid, seq, double, title[128], detail[192]
h = k.CreateFileMappingW(wintypes.HANDLE(-1), None, 4, 0, 8 + 8 * SLOT, "Local\\lv-convert-progress")
view = k.MapViewOfFile(h, 0xF001F, 0, 0, 0)
base = view + 8 + 7 * SLOT  # a última linha
pause = float(sys.argv[1]) if len(sys.argv) > 1 else 4.0
S = '\x1f'


def write(progress, title, detail):
    seq = ctypes.c_long.from_address(base + 4)
    seq.value += 1
    ctypes.c_double.from_address(base + 8).value = progress
    t = (title[:127] + '\0').encode('utf-16-le')
    d = (detail[:191] + '\0').encode('utf-16-le')
    ctypes.memmove(base + 16, t, len(t))
    ctypes.memmove(base + 272, d, len(d))
    seq.value += 1
    ctypes.c_long.from_address(base).value = os.getpid()


def fields(status, speed='', left=''):
    return f'{S}s={status}{S}v={speed}{S}l={left}{S}a=Opera'


name = 'setup-jogo.exe'
try:
    print('baixando')
    for i in range(16):
        p = 0.55 + i * 0.01
        write(p, name, f'{round(p * 100)}% · faltam 2 min' + fields(0, f'{12 + i * 0.3:.1f} MB/s'.replace('.', ','),
                                                                     'faltam 2 min'))
        time.sleep(pause / 4)
    for label, status, p in (('pausado', 2, 0.70), ('pronto', 4, 1.0), ('falhou', 3, 0.4)):
        print(label)
        write(p, name, label.capitalize() + fields(status))
        time.sleep(pause)
finally:
    ctypes.c_long.from_address(base).value = 0
    print('fim (a linha foi devolvida)')
