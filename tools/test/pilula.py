"""A pílula da Barra de downloads e o Cartão de cópia não se repetem nem se cobrem. Em segundo plano, ~8 s.

Uso: python tools/test/pilula.py
Escreve linhas de mentira na tabela de progresso: uma cópia do Explorer (a pílula NÃO pode aparecer) e um download (aparece;
com o cartão de cópia de mentira na tela, fica acima dele). A pílula aparece no canto por uns segundos.
"""
import ctypes, os, sys, time
from ctypes import wintypes

k, u = ctypes.WinDLL('kernel32'), ctypes.WinDLL('user32')
k.CreateFileMappingW.restype = wintypes.HANDLE
k.CreateFileMappingW.argtypes = [wintypes.HANDLE, ctypes.c_void_p] + [wintypes.DWORD] * 3 + [wintypes.LPCWSTR]
k.MapViewOfFile.restype = ctypes.c_void_p
k.MapViewOfFile.argtypes = [wintypes.HANDLE] + [wintypes.DWORD] * 3 + [ctypes.c_size_t]
k.CreateEventW.restype = wintypes.HANDLE
u.FindWindowExW.restype = u.GetPropW.restype = wintypes.HANDLE
u.FindWindowExW.argtypes = [wintypes.HWND, wintypes.HWND, wintypes.LPCWSTR, wintypes.LPCWSTR]
u.GetPropW.argtypes = u.RemovePropW.argtypes = [wintypes.HWND, wintypes.LPCWSTR]
u.SetPropW.argtypes = [wintypes.HWND, wintypes.LPCWSTR, wintypes.HANDLE]
SLOT = 656
view = k.MapViewOfFile(k.CreateFileMappingW(wintypes.HANDLE(-1), None, 4, 0, 8 + 8 * SLOT, 'Local\\lv-convert-progress'),
                       0xF001F, 0, 0, 0)
base = view + 8 + 7 * SLOT
event = k.CreateEventW(None, False, False, 'Local\\lv-convert-progress-changed')


def write(progress, title, detail):
    seq = ctypes.c_long.from_address(base + 4)
    seq.value += 1
    ctypes.c_double.from_address(base + 8).value = progress
    for at, text in ((16, title), (272, detail)):
        data = (text + '\0').encode('utf-16-le')
        ctypes.memmove(base + at, data, len(data))
    seq.value += 1
    ctypes.c_long.from_address(base).value = os.getpid()
    k.SetEvent(wintypes.HANDLE(event))


def pill():
    """(visível, topo, base da janela)"""
    h = None
    while h := u.FindWindowExW(None, h, 'LvDownloadBar', None):
        if u.IsWindowVisible(wintypes.HWND(h)):
            r = wintypes.RECT()
            u.GetWindowRect(wintypes.HWND(h), ctypes.byref(r))
            return True, r.top, r.bottom
    return False, 0, 0


def row(app):
    return f'50% · faltam 2 min\x1fs=0\x1fv=12,4 MB/s\x1fl=faltam 2 min\x1fa={app}'


bad = []
cards = []
h = None
while h := u.FindWindowExW(None, h, 'CopyCardLv', None):
    cards.append(h)
if not any(u.GetPropW(c, 'LvCopyCard') for c in cards):
    sys.exit('RUIM: o Cartão de cópia não se anunciou (LvCopyCard)')
if any(u.GetPropW(c, 'LvCopyCardTop') for c in cards):
    sys.exit('há uma cópia de verdade na tela: repetir depois')
try:
    write(0.5, 'Copiando arquivos', row('Explorer'))
    time.sleep(1.5)
    if pill()[0]: bad.append('a pílula apareceu numa cópia')
    write(0.5, 'teste.exe', row('Opera'))
    time.sleep(1.2)
    on, low, _ = pill()
    if not on: bad.append('a pílula não apareceu num download')
    card = u.GetSystemMetrics(1) - 300
    u.SetPropW(cards[0], 'LvCopyCardTop', card + 0x10000)
    time.sleep(1.6)
    on, _, bottom = pill()
    # A janela tem 28 px de margem para a sombra embaixo; o cartão dela acaba 12 px acima do cartão de cópia.
    if not on or not card - 12 <= bottom - 28 <= card + 1 and bottom - 28 > card: bad.append(f'cobre o cartão: {bottom} x {card}')
    above = bottom - 28
    u.RemovePropW(cards[0], 'LvCopyCardTop')
    time.sleep(1.6)
    on, back, _ = pill()
    if not on or back != low: bad.append(f'não voltou para baixo: {back} x {low}')
    print(f'download em y={low}; com o cartão em {card}, a pílula acaba em {above}')
finally:
    u.RemovePropW(cards[0], 'LvCopyCardTop')
    ctypes.c_long.from_address(base).value = 0
print('OK' if not bad else 'RUIM: ' + '; '.join(bad))
