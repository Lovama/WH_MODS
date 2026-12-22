"""O cartão Desligar mostra quem segura o desligamento? Três programas de mentira (um pede para esperar, um trava, um tem algo
sem salvar) e o cartão aberto NO HOSPEDEIRO, sempre com LVCONVERT_POWER_DRY=1: nada desliga (P-018).

  python tools/test/desligar.py      ~25 s, PC livre. Foto: %TEMP%\\lv-snap-900.png
"""
import ctypes, os, subprocess, sys, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

os.environ['LVCONVERT_POWER_DRY'] = '1'
HERE = os.path.dirname(os.path.abspath(__file__))
LOG = os.path.join(os.environ['TEMP'], 'lv-convert.log')
u = ctypes.WinDLL('user32')
KID = r'''
import ctypes, sys, time, tkinter
kind = sys.argv[1]
t = tkinter.Tk(); t.title({'espera': 'lv teste espera', 'trava': 'lv teste trava', 'salvar': '*lv teste.txt'}[kind])
t.geometry('260x120+%d+80' % {'espera': 60, 'trava': 360, 'salvar': 660}[kind]); t.update()
u = ctypes.WinDLL('user32'); u.GetAncestor.restype = ctypes.c_void_p
h = u.GetAncestor(ctypes.c_void_p(t.winfo_id()), 2)
if kind == 'espera': u.ShutdownBlockReasonCreate(ctypes.c_void_p(h), 'Gravando o teste do lv')
print(h, flush=True)
if kind == 'trava': time.sleep(60)
t.after(60000, t.destroy); t.mainloop()
'''
bad = 0


def check(ok, text):
    global bad
    bad += not ok
    print('ok  ' if ok else 'RUIM', text)


def card(*extra):
    size = os.path.getsize(LOG) if os.path.exists(LOG) else 0
    out = subprocess.run(['powershell', '-NoProfile', '-Command', f"& '{HERE}\\card.ps1' -Tool power -Files '{os.path.abspath(__file__)}' " + ' '.join(extra)],
                         capture_output=True, text=True, encoding='utf-8', errors='replace', timeout=60).stdout
    raw = open(LOG, 'rb').read()[size:]
    text = raw.decode('utf-16-le' if raw[1:2] == b'\0' else 'utf-8', 'replace')
    return out.strip(), text


def main():
    tela.acordar(), tela.livre()
    kids = {k: subprocess.Popen([sys.executable, '-c', KID, k], stdout=subprocess.PIPE, text=True) for k in ('espera', 'trava', 'salvar')}
    try:
        hwnd = {k: int(c.stdout.readline()) for k, c in kids.items()}
        u.PostMessageW(ctypes.c_void_p(hwnd['trava']), 0x100, 0x20, 0)  # Uma tecla sem resposta: em 5 s o Windows o dá por travado.
        time.sleep(6)
        out, log = card('-Snap 900')
        print(out)
        lines = [l for l in log.splitlines() if 'segurar' in l or 'Gravando' in l or 'respondendo' in l or 'sem salvar' in l]
        print('\n'.join('     ' + l for l in lines))
        for what, word in (('pediu para esperar', 'Gravando o teste do lv'), ('travado', 'não está respondendo'), ('sem salvar', 'tem algo sem salvar')):
            check(word in log, what)
        out, log = card('-Actions "sleep:900","click:240,256","sleep:600"')
        front = ctypes.c_void_p(u.GetForegroundWindow()).value
        pid = ctypes.c_ulong()
        u.GetWindowThreadProcessId(ctypes.c_void_p(front), ctypes.byref(pid))
        check('podem segurar' in log and pid.value == kids['espera'].pid, 'clicar na primeira linha traz o programa para a frente')
        check('podem segurar' in log and 'teste, nada feito' not in log, 'o clique não pediu para desligar')
    finally:
        for c in kids.values():
            c.kill()
    time.sleep(.5)
    out, log = card()
    print(out)
    print("     " + next((l for l in log.splitlines() if "podem segurar" in l), "?"))
    check('Gravando o teste' not in log and 'OK' in out, 'sem eles: a lista fica sem os três, e o ritmo é bom')
    print('desligar →', 'OK' if not bad else f'RUIM ({bad})')
    return bad


if __name__ == '__main__':
    sys.exit(main())
