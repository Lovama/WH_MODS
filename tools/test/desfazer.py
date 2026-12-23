"""O aviso "Movido para a Lixeira" do Cartão de cópia e o botão Desfazer, no Explorador de verdade. Toma o mouse e a tela por ~1 min.

  python tools/test/desfazer.py [voltas=3] [--ja]

Apaga arquivos de teste pela pasta (o mesmo comando do Delete) e clica no botão: com a pasta na frente e com outra janela na frente
(o Ctrl+Z tem de ir para a pasta). Depois apaga por \\\\localhost, onde não há Lixeira: o Windows pergunta e o aviso não pode aparecer.
"""
import ctypes
import ctypes.wintypes as w
import os
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tela  # noqa: E402

sys.stdout.reconfigure(encoding='utf-8')
u = ctypes.WinDLL('user32')
u.FindWindowW.restype = u.FindWindowExW.restype = u.GetForegroundWindow.restype = u.GetParent.restype = w.HWND
PROC = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)
DELETE = 0x7011
SELECT = ('$s = New-Object -ComObject Shell.Application; foreach ($w in $s.Windows()) { if ($w.HWND -eq %d) { '
          'foreach ($i in $w.Document.Folder.Items()) { $w.Document.SelectItem($i, 1) } } }')
bad = 0


def ok(what, good, detail=''):
    global bad
    bad += not good
    print('  OK  ' if good else '  RUIM', what, detail)
    return good


def wait(test, limit):
    end = time.perf_counter() + limit
    while time.perf_counter() < end:
        if test():
            return True
        time.sleep(.02)
    return False


def windows(cls, parent=None):
    found = []

    def one(h, _):
        name = ctypes.create_unicode_buffer(64)
        u.GetClassNameW(h, name, 64)
        if name.value == cls and (parent or u.IsWindowVisible(h)):  # O Explorer GPU cobre a lista.
            found.append(h)
        return True
    u.EnumChildWindows(parent, PROC(one), 0) if parent else u.EnumWindows(PROC(one), 0)
    return found


def open_folder(path):
    before = set(windows('CabinetWClass'))
    subprocess.run(['powershell.exe', '-NoProfile', '-Command',  # Pela área de trabalho: abre no Explorer principal.
                    "(New-Object -ComObject Shell.Application).Windows().Item([uint32]8).Document.Application."
                    f"ShellExecute('{path}', '', '', 'explore', 1)"], capture_output=True)
    if not wait(lambda: set(windows('CabinetWClass')) - before, 10):
        return None, None
    frame = (set(windows('CabinetWClass')) - before).pop()
    wait(lambda: windows('SHELLDLL_DefView', frame), 8)
    time.sleep(1.5)
    return frame, (windows('SHELLDLL_DefView', frame) or [None])[0]


def card():
    h = u.FindWindowW('CopyCardLv', None)
    return h if h and u.IsWindowVisible(h) else None


def erase(frame, view):
    """Só nesta janela, sem teclas: um Delete de verdade poderia cair em outro lugar."""
    subprocess.run(['powershell.exe', '-NoProfile', '-Command', SELECT % frame], capture_output=True)
    u.PostMessageW(view, 0x111, DELETE, 0)


def fill(folder):
    for i in range(3):
        with open(os.path.join(folder, f'arquivo {i}.txt'), 'w') as f:
            f.write('x')
    time.sleep(1)


def click(x, y):
    u.SetCursorPos(x, y)
    time.sleep(.05)
    u.mouse_event(2, 0, 0, 0, 0)
    u.mouse_event(4, 0, 0, 0, 0)


def to_front(h, x, y):
    """Um clique num ponto vazio da janela, com ela por cima só neste instante."""
    r = w.RECT()
    u.SetWindowPos(h, w.HWND(-1), 0, 0, 0, 0, 0x13)
    u.GetWindowRect(h, ctypes.byref(r))
    click(r.left + x, r.top + y)
    u.SetWindowPos(h, w.HWND(-2), 0, 0, 0, 0, 0x13)
    return wait(lambda: u.GetForegroundWindow() == h, 1)


def click_undo(h):
    r, s = w.RECT(), u.GetDpiForWindow(h) / 96
    u.GetWindowRect(h, ctypes.byref(r))
    click(int(r.right - (28 + 10 + 14) * s), int(r.top + (28 + 8 + 14) * s))  # kMargin e ButtonRect(0, 2)


def question():
    """A pergunta "excluir permanentemente?" do Explorer."""
    pid = w.DWORD()
    u.GetWindowThreadProcessId(u.GetShellWindow(), ctypes.byref(pid))
    for h in windows('#32770'):
        owner = w.DWORD()
        u.GetWindowThreadProcessId(h, ctypes.byref(owner))
        if owner.value == pid.value:
            return h
    return None


def main():
    turns = next((int(a) for a in sys.argv[1:] if a.isdigit()), 3)
    tela.livre()
    folder = tempfile.mkdtemp(prefix='lv-desfazer-')
    other = subprocess.Popen([sys.executable, '-c', 'import tkinter as t; r=t.Tk(); r.title("lv-outra-janela"); r.geometry("500x300+80+80"); '
                                                    'r.lift(); r.mainloop()'])
    wait(lambda: u.FindWindowW(None, 'lv-outra-janela'), 8)
    front = u.FindWindowW(None, 'lv-outra-janela')
    frame, view = open_folder(folder)
    try:
        if not ok('a pasta abre', bool(view)):
            return
        for turn in range(turns):
            for elsewhere in (False, True):
                name = 'outra janela na frente' if elsewhere else 'a pasta na frente'
                fill(folder)
                ok(f'{turn + 1}: a pasta na frente', to_front(frame, 300, 12))
                erase(frame, view)
                if not ok(f'{turn + 1}: apagou ({name})', wait(lambda: not os.listdir(folder), 5)):
                    continue
                if not ok('   o aviso aparece', wait(card, 2)):
                    continue
                time.sleep(.4)
                if elsewhere:
                    ok('   a outra janela veio para a frente', to_front(front, 200, 150))
                h = card()
                if h:
                    click_undo(h)
                ok('   o botão desfaz', wait(lambda: len(os.listdir(folder)) == 3, 3), f'{len(os.listdir(folder))} de 3')
                ok('   o aviso some', wait(lambda: not card(), 1.5))
        u.PostMessageW(frame, 0x10, 0, 0)
        time.sleep(1)
        frame, view = open_folder('\\\\localhost\\' + folder[0] + '$' + folder[2:])
        if not view:
            print('  (sem a pasta de rede deste PC: a parte sem Lixeira ficou de fora)')
            return
        erase(frame, view)
        if ok('sem Lixeira: o Windows pergunta', wait(question, 5)):
            u.PostMessageW(question(), 0x111, 6, 0)  # Sim
            ok('   apagou', wait(lambda: not os.listdir(folder), 6))
            ok('   e não há aviso', not wait(card, 2))
    finally:
        other.kill()
        if frame:
            u.PostMessageW(frame, 0x10, 0, 0)
        time.sleep(1)
        for f in os.listdir(folder):
            if f.startswith('arquivo '):
                os.remove(os.path.join(folder, f))
        try:
            os.rmdir(folder)
        except OSError:
            print('  a pasta de teste ficou:', folder)
    print('→', 'RUIM' if bad else 'OK')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
