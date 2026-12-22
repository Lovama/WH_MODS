"""O mod Som da partida toca na hora certa? Um jogo de mentira pisca o botão na barra, como o World of Tanks faz.

  python tools/test/som.py

~1 min 20 s, em segundo plano: nada toma a frente nem mexe no mouse, mas dá para ouvir o som duas vezes e a barra
escondida aparece enquanto o botão pisca. Confere:
  1. outro programa piscando: silêncio;
  2. o jogo piscando logo depois de abrir (o Windows segurou a janela dele): silêncio;
  3. o jogo aberto há mais de 45 s: um som só, por mais que pisque;
  4. a partida seguinte: toca de novo.
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    sys.stdout.reconfigure(encoding='utf-8')
    blink = os.path.join(HERE, 'bin', 'pisca.exe')
    folder = tempfile.mkdtemp(prefix='lv-som-')
    game = os.path.join(folder, 'WorldOfTanks.exe')
    shutil.copy(blink, game)
    try:
        # A janela fica aberta 3 s depois de cada pisca: some isso às esperas.
        fake = subprocess.Popen([game, '2', '6', '37', '9', '7', '4'], stdout=subprocess.PIPE, text=True)
        other = subprocess.run([blink, '12', '3'], stdout=subprocess.PIPE, text=True).stdout.split('\n')
        lines = [other[0]] + fake.communicate()[0].split('\n')
    finally:
        shutil.rmtree(folder, ignore_errors=True)
    wanted = [('outro programa piscando', 0), ('jogo recém-aberto', 0), ('a partida vai começar', 1), ('a partida seguinte', 1)]
    bad = 0
    for (what, plays), line in zip(wanted, lines):
        got = int(m[1]) if (m := re.search(r'tocou (\d+) vez', line)) else 0 if 'nao tocou' in line and 'rodando' not in line else -1
        delay = float(m[1]) if (m := re.search(r'(\d+) ms depois', line)) else 0
        ok = got == plays and delay < 400
        bad += not ok
        print(f'{what:26} {line.strip():70} → {"OK" if ok else "RUIM"}')
    print('som da partida: ' + ('OK' if not bad else 'RUIM'))
    return bool(bad)


if __name__ == '__main__':
    sys.exit(main())
