"""Ao voltar para uma pasta (Alt+Tab, clique, minimizar e restaurar), as teclas chegam à lista? Toma o mouse e o teclado por ~40 s.

  python tools/test/foco_pasta.py [--ja]

Abre uma pasta de teste e uma janela qualquer. Bom: o foco volta para a lista (não para a moldura), Ctrl+C, Ctrl+A, F2, Delete e Ctrl+Z
funcionam depois do Alt+Tab. As teclas só saem com a pasta de teste na frente.
"""
import ctypes
import ctypes.wintypes as w
import os
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import desfazer as d  # noqa: E402
import tela  # noqa: E402

u = d.u


class INFO(ctypes.Structure):
    _fields_ = [('size', w.DWORD), ('flags', w.DWORD), ('active', w.HWND), ('focus', w.HWND), ('capture', w.HWND), ('menu', w.HWND),
                ('move', w.HWND), ('caret', w.HWND), ('rect', w.RECT)]


def focus():
    info, name = INFO(), ctypes.create_unicode_buffer(80)
    info.size = ctypes.sizeof(info)
    u.GetGUIThreadInfo(0, ctypes.byref(info))
    u.GetClassNameW(info.focus, name, 80)
    return name.value


def main():
    tela.livre()
    folder = tempfile.mkdtemp(prefix='lv-foco-')
    for i in range(4):
        with open(os.path.join(folder, f'arquivo {i}.txt'), 'w') as f:
            f.write('x')
    other = subprocess.Popen([sys.executable, '-c', 'import tkinter as t; r=t.Tk(); r.title("lv-outra-janela"); r.geometry("400x250+60+60"); '
                                                    'r.lift(); r.mainloop()'])
    d.wait(lambda: u.FindWindowW(None, 'lv-outra-janela'), 8)
    front = u.FindWindowW(None, 'lv-outra-janela')
    frame, _ = d.open_folder(folder)
    r = w.RECT()

    def key(*codes):
        if u.GetForegroundWindow() != frame:
            raise SystemExit('a pasta de teste saiu da frente: parei sem apertar nada')
        for c in codes:
            u.keybd_event(c, 0, 0, 0)
        for c in reversed(codes):
            u.keybd_event(c, 0, 2, 0)
        time.sleep(.35)

    def selected():
        ps = ('$s = New-Object -ComObject Shell.Application; foreach ($w in $s.Windows()) { if ($w.HWND -eq %d) '
              '{ $w.Document.SelectedItems().Count } }') % frame
        return int(subprocess.run(['powershell.exe', '-NoProfile', '-Command', ps], capture_output=True, text=True).stdout or 0)

    def start():
        d.to_front(frame, 300, 12)
        d.click(r.left + 600, r.top + 560)  # Um lugar vazio da lista.
        time.sleep(.2)
        key(0x24)

    def leave():
        if not d.to_front(front, 200, 150):
            raise SystemExit('a outra janela não veio para a frente')
        time.sleep(.2)

    def back():
        d.wait(lambda: u.GetForegroundWindow() == frame, 2)
        time.sleep(.35)

    def alt_tab():
        leave()
        u.keybd_event(0x12, 0, 0, 0)
        time.sleep(.05)
        u.keybd_event(9, 0, 0, 0)
        u.keybd_event(9, 0, 2, 0)
        time.sleep(.45)
        u.keybd_event(0x12, 0, 2, 0)
        back()

    def click():
        leave()
        d.click(r.left + 600, r.top + 15)
        back()

    def minimize():
        u.ShowWindow(frame, 6)
        time.sleep(.6)
        u.ShowWindow(frame, 9)
        u.SetForegroundWindow(frame)
        back()

    def files():
        return len(os.listdir(folder))

    try:
        if not d.ok('a pasta abre', bool(frame)):
            return
        u.SetWindowPos(frame, None, 560, 100, 1000, 700, 0x14)
        time.sleep(.5)
        u.GetWindowRect(frame, ctypes.byref(r))
        for name, go in (('Alt+Tab', alt_tab), ('clique no título', click), ('minimizar e restaurar', minimize)):
            start()
            go()
            now = focus()
            d.ok(f'{name}: o foco volta para a lista', now == 'DirectUIHWND', now + ('' if u.GetForegroundWindow() == frame else ' (não voltou)'))
        start()
        alt_tab()
        before = u.GetClipboardSequenceNumber()
        key(0x11, 0x43)
        d.ok('Alt+Tab e Ctrl+C', u.GetClipboardSequenceNumber() != before)
        key(0x11, 0x41)
        d.ok('         Ctrl+A', selected() == 4, f'{selected()} de 4')
        start()
        key(0x71)
        editing = focus()
        alt_tab()
        d.ok('         F2 abre o nome, e ao sair e voltar o foco é da lista', editing == 'Edit' and focus() == 'DirectUIHWND', f'{editing} → {focus()}')
        key(0x1B)
        start()
        alt_tab()
        key(0x2E)
        d.ok('         Delete', d.wait(lambda: files() == 3, 2), f'{files()} de 4')
        alt_tab()
        key(0x11, 0x5A)
        d.ok('         Ctrl+Z', d.wait(lambda: files() == 4, 2), f'{files()} de 4')
        start()
        key(0x12, 0x44)  # Alt+D: a barra de endereço.
        typing = focus()
        alt_tab()
        print(f'       quem estava no endereço: {typing} → {focus()} (o Windows encerra a edição ao sair da janela; já era assim)')
    finally:
        other.kill()
        if frame:
            u.PostMessageW(frame, 0x10, 0, 0)
        time.sleep(.8)
        for f in os.listdir(folder):
            if f.startswith('arquivo '):
                os.remove(os.path.join(folder, f))
        try:
            os.rmdir(folder)
        except OSError:
            print('  a pasta de teste ficou:', folder)
    print('→', 'RUIM' if d.bad else 'OK')
    sys.exit(1 if d.bad else 0)


if __name__ == '__main__':
    main()
