"""Testa os mods novos de 14/12 sem teclado: manda às janelas deles as mesmas mensagens que os
ganchos mandariam e confere o resultado. No fim: o Explorer não caiu e o lv-erros.log não cresceu.

  python tools/test/mods-novos.py              todos (menos a cópia)
  python tools/test/mods-novos.py captura      só um: aviso, atalhos, captura, rolagem, copia
  python tools/test/mods-novos.py --copia      inclui o Cartão de cópia (copia 1 GB dentro de
                                               E:\\lv-teste-copia e manda a pasta para a Lixeira no fim)

O que cada um faz:
  aviso     Aviso de vidro: volume -1 e +1 (volta ao mesmo), o aviso aparece e some sozinho.
  atalhos   Atalhos ao segurar Win: segura a tecla Win (injetada) → o cartão aparece; fechar.
            O que acontece ao soltar a Win não dá para testar assim (o gancho ignora teclas
            injetadas): fica no docs/TESTES.md.
  captura   Barra de captura: abre e pega o primeiro plano, devolve ao fechar; conta-gotas copia a cor
            do pixel (comparada com a tela); 300 movimentos e a janela responde; foto de um recorte
            (o arquivo aparece em Imagens\\Capturas e vai para a Lixeira depois).
  rolagem   Rolagem suave: abre o Editor do Registro, expande HKEY_CLASSES_ROOT e manda 1 dente de
            roda na árvore; a posição tem de passar por valores no meio (suave), não pular.
  copia     Cartão de cópia: uma cópia lenta (para o HDD) faz o cartão aparecer.

A área de transferência (texto) volta ao que era. Usa a tela: rodar com o PC livre.
"""
import ctypes
import ctypes.wintypes as wt
import os
import subprocess
import sys
import time

import tela

u = ctypes.WinDLL('user32', use_last_error=True)
k = ctypes.WinDLL('kernel32', use_last_error=True)
u.FindWindowW.restype = wt.HWND
u.GetForegroundWindow.restype = wt.HWND
u.SendMessageTimeoutW.argtypes = [wt.HWND, wt.UINT, wt.WPARAM, wt.LPARAM, wt.UINT, wt.UINT,
                                  ctypes.POINTER(ctypes.c_size_t)]
u.PostMessageW.argtypes = [wt.HWND, wt.UINT, wt.WPARAM, wt.LPARAM]
u.SendMessageW.argtypes = [wt.HWND, wt.UINT, wt.WPARAM, wt.LPARAM]
u.SendMessageW.restype = ctypes.c_ssize_t
WM_APP = 0x8000
ERRS = os.path.join(os.environ['LOCALAPPDATA'], 'lv-erros.log')
results = []


def ok(name, cond, detail=''):
    results.append((name, bool(cond)))
    print(f'  {"ok  " if cond else "RUIM"} {name}' + (f'  ({detail})' if detail else ''))


def wait_for(pred, timeout, step=0.05):
    end = time.time() + timeout
    while time.time() < end:
        if pred():
            return True
        time.sleep(step)
    return pred()


def responds(hwnd, ms=2000):
    r = ctypes.c_size_t()
    return bool(u.SendMessageTimeoutW(hwnd, 0, 0, 0, 2, ms, ctypes.byref(r)))


def lp(x, y):
    return ((y & 0xFFFF) << 16) | (x & 0xFFFF)


def class_of(hwnd):
    b = ctypes.create_unicode_buffer(128)
    u.GetClassNameW(hwnd, b, 128)
    return b.value


def top_windows(cls):
    found = []

    @ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)
    def each(hwnd, _):
        if class_of(hwnd) == cls and u.IsWindowVisible(hwnd):
            found.append(hwnd)
        return True
    u.EnumWindows(each, 0)
    return found


def find_descendant(parent, cls):
    found = []

    @ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)
    def each(hwnd, _):
        if class_of(hwnd) == cls:
            found.append(hwnd)
            return False
        return True
    u.EnumChildWindows(parent, each, 0)
    return found[0] if found else None


def explorer_pid():
    tray = u.FindWindowW('Shell_TrayWnd', None)
    pid = wt.DWORD()
    u.GetWindowThreadProcessId(tray, ctypes.byref(pid))
    return pid.value


def clip_text():
    r = subprocess.run(['powershell.exe', '-NoProfile', '-Command', 'Get-Clipboard -Format Text -Raw'],
                       capture_output=True, text=True)
    return r.stdout.rstrip('\r\n')


def set_clip(text):
    subprocess.run(['powershell.exe', '-NoProfile', '-Command', 'Set-Clipboard -Value $args[0]', text or ' '],
                   capture_output=True)


class SHFILEOPSTRUCTW(ctypes.Structure):
    _fields_ = [('hwnd', wt.HWND), ('wFunc', wt.UINT), ('pFrom', wt.LPCWSTR), ('pTo', wt.LPCWSTR),
                ('fFlags', ctypes.c_ushort), ('fAnyOperationsAborted', wt.BOOL), ('hNameMappings', ctypes.c_void_p),
                ('lpszProgressTitle', wt.LPCWSTR)]


def to_recycle_bin(*paths):
    """Para a Lixeira (FOF_ALLOWUNDO): nada se apaga sem volta."""
    op = SHFILEOPSTRUCTW(wFunc=3, pFrom='\0'.join(paths) + '\0\0', fFlags=0x40 | 0x10 | 0x400 | 0x4)
    return ctypes.windll.shell32.SHFileOperationW(ctypes.byref(op)) == 0


def foreground_to(hwnd):
    """Põe uma janela nossa na frente (a tecla Alt solta a trava do primeiro plano)."""
    u.keybd_event(0x12, 0, 0, 0)
    u.keybd_event(0x12, 0, 2, 0)
    u.SetForegroundWindow(hwnd)
    return wait_for(lambda: u.GetForegroundWindow() == hwnd, 2)


# ------------------------------------------------------------------------------------------ testes

def test_aviso():
    print('Aviso de vidro (lv)')
    h = u.FindWindowW('GlassOsdLv', None)
    if not h:
        return ok('janela GlassOsdLv existe', False, 'mod desligado?')
    # Primeiro abaixa, depois sobe: com o volume em 100, subir antes não mudaria nada e o fim ficaria
    # em 98. Assim o volume volta ao que era (menos se estava em 0).
    u.PostMessageW(h, WM_APP + 0x501, 0xAE, 0)  # VK_VOLUME_DOWN
    shown = wait_for(lambda: u.IsWindowVisible(h), 2)
    time.sleep(0.4)
    u.PostMessageW(h, WM_APP + 0x501, 0xAF, 0)  # VK_VOLUME_UP
    ok('o aviso aparece', shown)
    ok('a janela responde', responds(h))
    ok('some sozinho', wait_for(lambda: not u.IsWindowVisible(h), 6))


def test_atalhos():
    print('Atalhos ao segurar Win (lv)')
    h = u.FindWindowW('WinHoldShortcutsLv', None)
    if not h:
        return ok('janela WinHoldShortcutsLv existe', False, 'mod desligado?')
    # O gancho ignora teclas injetadas (de propósito: o próprio mod injeta). Então a Win fica
    # segurada (o cartão confere GetAsyncKeyState) e o "Win segurado" vai por mensagem. Antes de
    # soltar, a tecla vazia E8: assim o Iniciar não abre (o mesmo truque do mod).
    u.keybd_event(0x5B, 0, 0, 0)
    try:
        u.PostMessageW(h, WM_APP + 0x601, 1, 0)
        shown = wait_for(lambda: u.IsWindowVisible(h), 3)
    finally:
        u.keybd_event(0xE8, 0, 0, 0)
        u.keybd_event(0xE8, 0, 2, 0)
        u.keybd_event(0x5B, 0, 2, 0)
        u.PostMessageW(h, WM_APP + 0x601, 0, 0)
    ok('segurar Win mostra o cartão', shown)
    ok('a janela responde', responds(h))
    u.PostMessageW(h, WM_APP + 0x604, 0, 0)  # fechar
    ok('fecha', wait_for(lambda: not u.IsWindowVisible(h), 2))
    fg = class_of(u.GetForegroundWindow())
    if 'CoreWindow' in fg:  # o Iniciar abriu mesmo assim: fechar
        u.keybd_event(0x1B, 0, 0, 0)
        u.keybd_event(0x1B, 0, 2, 0)


def test_captura():
    print('Barra de captura (lv)')
    from PIL import ImageGrab
    h = u.FindWindowW('CaptureBarLv', None)
    if not h:
        return ok('janela CaptureBarLv existe', False, 'mod desligado?')
    bar = lambda m, w=0, l=0: u.PostMessageW(h, m, w, l)  # noqa: E731
    if u.IsWindowVisible(h):
        bar(WM_APP + 0x802)
        wait_for(lambda: not u.IsWindowVisible(h), 2)

    # Primeiro plano: pega ao abrir, devolve ao fechar (o DWM dá só 30 quadros/s sem ele).
    note = subprocess.Popen(['notepad.exe'])
    pad = None
    if wait_for(lambda: u.FindWindowW('Notepad', None), 5):
        pad = u.FindWindowW('Notepad', None)
        foreground_to(pad)
    bar(WM_APP + 0x801)
    ok('abre', wait_for(lambda: u.IsWindowVisible(h), 2))
    time.sleep(0.4)
    ok('pega o primeiro plano', u.GetForegroundWindow() == h, class_of(u.GetForegroundWindow()))
    bar(WM_APP + 0x802)
    ok('fecha com Esc', wait_for(lambda: not u.IsWindowVisible(h), 2))
    if pad:
        ok('devolve o primeiro plano ao app de antes', wait_for(lambda: u.GetForegroundWindow() == pad, 1),
           class_of(u.GetForegroundWindow()))
        u.PostMessageW(pad, 0x10, 0, 0)  # o Bloco de notas aberto por este teste, vazio
    note.wait(5)

    # Conta-gotas: o 9º botão (Conta-gotas) fica em x≈1087 na barra de 1920 px; achar pelo clique.
    saved_clip = clip_text()
    set_clip('lv-teste')
    bar(WM_APP + 0x801)
    wait_for(lambda: u.IsWindowVisible(h), 2)
    time.sleep(0.5)
    bar(0x200, 0, lp(1087, 46))
    bar(0x202, 0, lp(1087, 46))
    time.sleep(0.3)
    for i in range(300):
        bar(0x200, 0, lp(600 + i, 300 + i // 2))
    ok('300 movimentos e a janela responde', responds(h, 5000))
    x, y = 1200, 300
    bar(0x200, 0, lp(x, y))
    time.sleep(0.3)
    bar(0x201, 0, lp(x, y))
    bar(0x202, 0, lp(x, y))
    last = ['']

    def copied():
        last[0] = clip_text()
        return last[0] != 'lv-teste'
    wait_for(copied, 4, 0.3)
    got = last[0]
    r, g, b = ImageGrab.grab(all_screens=True).getpixel((x, y))[:3]
    want = f'#{r:02X}{g:02X}{b:02X}'
    ok('conta-gotas copia a cor do pixel', got.upper() == want, f'copiou {got!r}, tela {want}')

    # Foto de um recorte: aparece em Imagens\Capturas.
    folder = os.path.join(os.environ['USERPROFILE'], 'Pictures', 'Capturas')
    before = set(os.listdir(folder)) if os.path.isdir(folder) else set()
    wait_for(lambda: not u.IsWindowVisible(h), 2)
    time.sleep(1.5)  # o aviso "Copiado" some
    bar(WM_APP + 0x801)
    wait_for(lambda: u.IsWindowVisible(h), 2)
    time.sleep(0.5)
    bar(0x201, 0, lp(600, 400))
    for i in range(1, 11):
        bar(0x200, 0, lp(600 + 20 * i, 400 + 15 * i))
    bar(0x202, 0, lp(800, 550))
    new = []
    wait_for(lambda: (new.clear() or new.extend(set(os.listdir(folder)) - before if os.path.isdir(folder) else [])
                      or bool(new)), 5, 0.2)
    ok('a foto do recorte é salva', bool(new), ', '.join(new))
    if new:
        try:
            from PIL import Image
            with Image.open(os.path.join(folder, new[0])) as im:
                ok('a foto tem o tamanho do recorte', im.size == (201, 151), f'{im.size}')  # os dois cantos entram
        except Exception as e:  # noqa: BLE001
            ok('a foto abre', False, str(e))
        time.sleep(0.5)
        to_recycle_bin(*[os.path.join(folder, n) for n in new])
    set_clip(saved_clip)
    time.sleep(3)


def test_rolagem():
    print('Rolagem suave (lv)')
    TVM_GETNEXTITEM, TVM_EXPAND, SB_VERT = 0x110A, 0x1102, 1
    p = subprocess.Popen(['regedit.exe', '-m'])  # -m: outra instância, sem mexer na que estiver aberta
    tree = None

    def find_tree():
        nonlocal tree
        main = None

        @ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)
        def each(hwnd, _):
            nonlocal main
            pid = wt.DWORD()
            u.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
            if class_of(hwnd) == 'RegEdit_RegEdit' and u.IsWindowVisible(hwnd):
                main = hwnd
            return True
        u.EnumWindows(each, 0)
        if main:
            tree = u.FindWindowExW(main, None, 'SysTreeView32', None)
        return bool(tree)
    if not wait_for(find_tree, 8, 0.2):
        ok('Editor do Registro abre', False)
        return
    root = u.SendMessageW(tree, TVM_GETNEXTITEM, 0, 0)               # Computador
    hkcr = u.SendMessageW(tree, TVM_GETNEXTITEM, 4, root)             # TVGN_CHILD
    u.SendMessageW(tree, TVM_EXPAND, 2, root)                         # TVE_EXPAND
    u.SendMessageW(tree, TVM_EXPAND, 2, hkcr)
    time.sleep(1.0)
    start = u.GetScrollPos(tree, SB_VERT)
    rc = wt.RECT()
    u.GetWindowRect(tree, ctypes.byref(rc))
    cx, cy = (rc.left + rc.right) // 2, (rc.top + rc.bottom) // 2
    u.PostMessageW(tree, 0x020A, (-120 & 0xFFFF) << 16, lp(cx, cy))  # um dente para baixo
    seen = []
    t0 = time.perf_counter()
    while time.perf_counter() - t0 < 0.6:
        seen.append(u.GetScrollPos(tree, SB_VERT))
        time.sleep(0.004)
    end = seen[-1]
    steps = sorted(set(seen))
    ok('a árvore rola', end > start, f'{start} → {end}')
    ok('passa por posições no meio (suave)', len(steps) >= 3, f'posições: {steps}')
    ok('a janela responde', responds(tree))
    u.PostMessageW(u.GetAncestor(tree, 2), 0x10, 0, 0)  # fecha o Editor aberto por este teste
    try:
        p.wait(5)
    except subprocess.TimeoutExpired:
        pass


def test_copia():
    print('Cartão de cópia (lv)')
    if not os.path.isdir('E:\\'):
        return ok('disco E: (lento) para a cópia', False)
    root = 'E:\\lv-teste-copia'  # origem e destino no HDD (lento: a cópia leva uns segundos)
    src_dir, dst = os.path.join(root, 'origem'), os.path.join(root, 'destino')
    os.makedirs(src_dir, exist_ok=True)
    os.makedirs(dst, exist_ok=True)
    big = os.path.join(src_dir, 'teste.bin')
    with open(big, 'wb') as f:
        block = os.urandom(1 << 20)
        for _ in range(1024):
            f.write(block)
    # A cópia tem de ser do Explorer (o mod olha só a janela de cópia dele): o arquivo vai para a
    # área de transferência e uma janela da pasta de destino, aberta aqui, recebe "Colar".
    saved_clip = clip_text()
    subprocess.run(['powershell.exe', '-NoProfile', '-Command', 'Set-Clipboard -Path $env:LV_SRC'],
                   env={**os.environ, 'LV_SRC': big}, capture_output=True)
    before = set(top_windows('CabinetWClass'))
    subprocess.Popen(['explorer.exe', dst])
    folder = []
    wait_for(lambda: bool(folder.extend(set(top_windows('CabinetWClass')) - before) or folder), 8, 0.2)
    view = find_descendant(folder[0], 'SHELLDLL_DefView') if folder else None
    if not view:
        set_clip(saved_clip)
        return ok('a janela da pasta de destino abre', False)
    time.sleep(1.0)
    u.PostMessageW(view, 0x0111, 0x701A, 0)  # WM_COMMAND, FCIDM_SHVIEW_PASTE
    card = []

    def visible_card():
        h = u.FindWindowW('CopyCardLv', None)
        if h and u.IsWindowVisible(h):
            card.append(h)
            return True
        return False
    ok('o cartão aparece durante a cópia', wait_for(visible_card, 20, 0.1))
    if card:
        ok('a janela responde', responds(card[0]))
    target = os.path.join(dst, 'teste.bin')
    wait_for(lambda: os.path.exists(target) and os.path.getsize(target) == os.path.getsize(big), 60, 0.5)
    ok('a cópia termina', os.path.exists(target) and os.path.getsize(target) == os.path.getsize(big))
    if card:
        ok('o cartão some depois', wait_for(lambda: not u.IsWindowVisible(card[0]), 8))
    u.PostMessageW(folder[0], 0x10, 0, 0)  # fecha a janela aberta por este teste
    set_clip(saved_clip)
    time.sleep(1)
    to_recycle_bin(root)


TESTS = {'aviso': test_aviso, 'atalhos': test_atalhos, 'captura': test_captura, 'rolagem': test_rolagem,
         'copia': test_copia}


def main(argv):
    names = [a for a in argv if not a.startswith('--')] or [n for n in TESTS if n != 'copia']
    if '--copia' in argv and 'copia' not in names:
        names.append('copia')
    pid = explorer_pid()
    errs = os.path.getsize(ERRS) if os.path.exists(ERRS) else 0
    for n in names:
        try:
            TESTS[n]()
        except Exception as e:  # noqa: BLE001
            ok(f'{n}: o teste rodou', False, repr(e))
    print('No fim')
    ok('o Explorer não caiu', explorer_pid() == pid, f'pid {pid} → {explorer_pid()}')
    now = os.path.getsize(ERRS) if os.path.exists(ERRS) else 0
    ok('nenhum tratador falhou (lv-erros.log)', now == errs,
       '' if now == errs else open(ERRS, encoding='utf-8', errors='replace').read()[errs:].strip()[-300:])
    bad = [n for n, good in results if not good]
    print(f'\n{len(results) - len(bad)}/{len(results)} ok' + (f' · RUIM: {", ".join(bad)}' if bad else ''))
    return 1 if bad else 0


if __name__ == '__main__':
    tela.livre()
    sys.exit(main(sys.argv[1:]))
