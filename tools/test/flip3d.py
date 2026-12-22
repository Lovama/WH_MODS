"""Abre o Alt+Tab 3D sem o teclado (a tecla simulada não o abre), passa as janelas e fecha sem trocar; mede.

  python tools/test/flip3d.py [voltas] [passos]     padrão: 2 voltas de 6 passos

Usa a mensagem com que o Explorer entrega o atalho ao mod, com Win+Ctrl+Tab: ele fica aberto sem tecla segurada.
Depois passa de janela em janela e cancela com um Esc de verdade: aberto, o gancho de teclado do mod engole todas as
teclas até ele mesmo encerrar a troca, então cancelar por mensagem deixaria o teclado preso. Toma a tela por ~3 s por
volta: rodar com o PC livre.
"""
import ctypes, ctypes.wintypes as w, os, sys, time

import tela

sys.stdout.reconfigure(encoding='utf-8')
u = ctypes.windll.user32
u.FindWindowW.restype = w.HWND
APP, WIN_CTRL_TAB = 0x8000, 3


def escape():
    for up in (0, 2):
        u.keybd_event(27, 1, up, 0)
        time.sleep(.03)


def main(argv):
    turns, steps = (int(argv[i]) if len(argv) > i else d for i, d in ((0, 2), (1, 6)))
    log = os.path.join(os.environ['LOCALAPPDATA'], 'lv-quadros.log')
    start = os.path.getsize(log)
    overlay = u.FindWindowW('WindhawkFlip3DSwitcherOverlay', None)
    if not overlay:
        print('o Flip 3D não está rodando')
        return 1
    hotkey = u.RegisterWindowMessageW('WindhawkFlip3DSwitcher_Hotkey')
    for turn in range(turns):
        u.PostMessageW(overlay, hotkey, WIN_CTRL_TAB << 8, 0)
        time.sleep(1.1)
        if not u.IsWindowVisible(overlay):
            print(f'volta {turn + 1}: não abriu')
        for _ in range(steps):
            u.PostMessageW(overlay, APP + 2, 1, 0)
            time.sleep(.22)
        time.sleep(.5)
        escape()
        time.sleep(1.2)
        if u.IsWindowVisible(overlay):
            print(f'volta {turn + 1}: não fechou')
    with open(log, encoding='utf-8', errors='replace') as f:
        f.seek(start)
        print(''.join(line for line in f if 'Flip 3D' in line) or 'nenhuma linha do Flip 3D no lv-quadros.log')
    return 0


if __name__ == '__main__':
    tela.livre()
    sys.exit(main(sys.argv[1:]))
