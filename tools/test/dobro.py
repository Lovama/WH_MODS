"""Um mod de ferramenta deixa um segundo processo dele viver? (P-061) Não toma a tela.

  python tools/test/dobro.py <id> [<id>...]     ~10 s para todos: abre um segundo processo de cada um; ele tem de desistir sozinho
"""
import subprocess, sys, time

sys.stdout.reconfigure(encoding='utf-8')
EXE = r'C:\Program Files\Windhawk\windhawk.exe'
start = time.time()
kids = {i: subprocess.Popen([EXE, '-tool-mod', 'local@' + i]) for i in sys.argv[1:]}
gone = {}
while len(gone) < len(kids) and time.time() - start < 14:
    gone |= {i: time.time() - start for i, p in kids.items() if i not in gone and p.poll() is not None}
    time.sleep(.1)
for i, p in kids.items():
    print(f'ok   {i}: o segundo desistiu em {gone[i]:.1f} s' if i in gone else f'RUIM {i}: o segundo processo ficou (pid {p.pid})')
    if i not in gone:
        p.terminate()
print('um processo só →', 'OK' if len(gone) == len(kids) else 'RUIM')
sys.exit(len(gone) != len(kids))
