"""O Som da partida avisa mesmo? Um World of Tanks de mentira carrega a partida e pisca, como o de verdade.

  python tools/test/partida.py

~1 min, em segundo plano: nada toma a frente nem mexe no mouse, mas dá para ouvir os sons e ver o cartão. Confere:
  1. a partida começa a carregar (o diário do jogo): som e cartão em até 1,5 s, e o som se repete;
  2. o botão já estava aceso (P-042) e o jogo pisca: o Windows só diz "redesenhou", e o mod avisa assim mesmo;
  3. um jogo recém-aberto pisca: silêncio; outro programa pisca: silêncio;
  4. um jogo sem diário, aberto há 45 s, pisca: som e cartão na hora;
  5. o som saiu em todas as saídas ativas (saidas.exe).
O que o mod fez vem do %LOCALAPPDATA%\\lv-partida.log dele. Com o jogo de verdade aberto ele se recusa (P-044).
"""
import datetime, os, re, shutil, subprocess, sys, tempfile, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

HERE = os.path.dirname(os.path.abspath(__file__))
LOG = os.path.expandvars(r'%LOCALAPPDATA%\lv-partida.log')
sys.stdout.reconfigure(encoding='utf-8')


def clock(text):
    return datetime.datetime.strptime(text, '%H:%M:%S.%f')


def main():
    if tela.jogo_aberto():
        sys.exit('o World of Tanks está aberto: não testar agora (P-044)')
    folder = tempfile.mkdtemp(prefix='lv-partida-')
    exe = lambda *p: os.path.join(HERE, 'bin', *p)  # noqa: E731
    start = os.path.getsize(LOG) if os.path.exists(LOG) else 0
    run = lambda path, steps: subprocess.Popen([path] + steps.split(), stdout=subprocess.PIPE, text=True)  # noqa: E731
    try:
        for name in ('com', 'sem'):
            os.makedirs(os.path.join(folder, name, 'win64'))
            shutil.copy(exe('partida.exe'), os.path.join(folder, name, 'win64', 'WorldOfTanks.exe'))
        shutil.copy(exe('partida.exe'), os.path.join(folder, 'Outro.exe'))
        open(os.path.join(folder, 'com', 'game.log'), 'w').close()
        ears = run(exe('saidas.exe'), '56 LvBattleSound')
        time.sleep(1)
        old = run(os.path.join(folder, 'sem', 'win64', 'WorldOfTanks.exe'), '1 pisca 1 para 45 pisca 4.6 para')
        other = run(os.path.join(folder, 'Outro.exe'), '2 pisca 1 para')
        time.sleep(3)
        game = run(os.path.join(folder, 'com', 'win64', 'WorldOfTanks.exe'),
                   '1 =LobbySpace 1.5 preso 5 =BattleLoadingSpace 9 pisca 6 para 0.3')
        did = {n: p.communicate()[0].splitlines() for n, p in (('com', game), ('outro', other), ('sem', old))}
        heard = ears.communicate()[0]
        time.sleep(0.5)
    finally:
        shutil.rmtree(folder, ignore_errors=True)
    with open(LOG, 'rb') as f:
        f.seek(start)
        lines = [x.split(' ', 2)[1:] for x in f.read().decode('utf-8').splitlines()]
    for at, text in lines:
        print('  ', at, text[:150])
    bad = 0

    def after(when, pattern, limit):
        """Milissegundos entre `when` e a primeira linha do mod com `pattern`, ou None."""
        for at, text in lines:
            ms = (clock(at) - when).total_seconds() * 1000
            if -20 <= ms <= limit and re.search(pattern, text):
                return round(ms)

    def check(what, ok, value=''):
        nonlocal bad
        bad += not ok
        print(f'{what:54} {value}  → {"OK" if ok else "RUIM"}')

    when = lambda who, step, n=0: clock([x for x in did[who] if x.endswith(step)][n].split()[0])  # noqa: E731
    load, blink, late, early = when('com', '=BattleLoadingSpace'), when('com', 'pisca'), when('sem', 'pisca', 1), when('sem', 'pisca')
    ms = after(load, 'está carregando', 1500)
    check('a partida carrega: aviso', ms is not None and after(load, 'cartão: apareceu', 2500) is not None, f'{ms} ms')
    rings = [t for t, x in lines if x.startswith('som em') and 5000 < (clock(t) - load).total_seconds() * 1000 < 9000]
    check('... e o som se repete', len(rings) == 1, f'{len(rings)} vez(es) entre 5 e 9 s')
    ms = after(blink, 'redesenhou o botão: a partida vai começar', 500)
    check('o botão já aceso, e o jogo pisca', ms is not None, f'{ms} ms')
    check('jogo recém-aberto: silêncio', after(early, 'não é partida', 500) is not None and after(early, 'som em', 1500) is None)
    check('outro programa: silêncio', after(when('outro', 'pisca'), 'som em', 1500) is None)
    ms = after(late, 'piscou: a partida vai começar', 500)
    check('jogo sem diário pisca', ms is not None and after(late, 'cartão: apareceu', 1500) is not None, f'{ms} ms')
    # São 8 toques em 3 grupos: um toque comprido (Sonar) emenda no seguinte, e o ouvinte conta o grupo como um só.
    outs = re.findall(r'total (.*): (\d+) vez', heard)
    check('som em todas as saídas', bool(outs) and all(int(n) >= 3 for _, n in outs), ', '.join(f'{o} {n}×' for o, n in outs))
    print('som da partida:', 'RUIM' if bad else 'OK')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
