"""Já fizemos isso? Procura palavras em todos os registros do projeto antes de sugerir ou investigar algo.

Uso: python tools/jafeito.py <palavra> [palavra ...]   (todas na mesma linha; sem acento e sem caixa)
     python tools/jafeito.py -q <palavra> ...          (só a contagem por arquivo)

Lê: docs/PLANO, DECISOES, PROBLEMAS, HISTORICO, IDEIAS, TESTES, CONEXOES, as fichas (docs/ai), CLAUDE.md e os
assuntos dos commits. A ordem da saída é a de importância: decisões e problemas primeiro.
"""
import os
import subprocess
import sys
import unicodedata

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORDER = ['docs/DECISOES.md', 'docs/PROBLEMAS.md', 'docs/PLANO.md', 'docs/HISTORICO.md', 'docs/IDEIAS.md',
         'docs/TESTES.md', 'docs/CONEXOES.md', 'CLAUDE.md']


def plain(text):
    text = unicodedata.normalize('NFKD', text.lower())
    return ''.join(c for c in text if not unicodedata.combining(c))


def main(args):
    quiet = '-q' in args
    words = [plain(a) for a in args if a != '-q']
    if not words:
        print(__doc__)
        return 2
    files = ORDER + sorted('docs/ai/' + f for f in os.listdir(os.path.join(ROOT, 'docs', 'ai'))
                           if f.endswith('.md') and f != 'README.md')
    total = 0
    for rel in files:
        path = os.path.join(ROOT, rel)
        if not os.path.exists(path):
            continue
        hits = []
        auto = False
        for n, line in enumerate(open(path, encoding='utf-8'), 1):
            if '<!-- auto' in line:
                auto = True
            if '<!-- /auto' in line:
                auto = False
                continue
            if auto:  # o bloco automático das fichas só repete o código
                continue
            low = plain(line)
            if all(w in low for w in words):
                hits.append((n, line.strip()))
        if hits:
            total += len(hits)
            print(f'{rel}: {len(hits)}')
            if not quiet:
                for n, text in hits[:6]:
                    print(f'  {n}: {text[:150]}')
                if len(hits) > 6:
                    print(f'  ... mais {len(hits) - 6}')
    log = subprocess.run(['git', 'log', '--format=%h %ad %s', '--date=short'], cwd=ROOT, capture_output=True,
                         text=True, encoding='utf-8', errors='replace').stdout.splitlines()
    commits = [c for c in log if all(w in plain(c) for w in words)]
    if commits:
        total += len(commits)
        print(f'commits: {len(commits)}')
        if not quiet:
            for c in commits[:8]:
                print(f'  {c[:150]}')
    if not total:
        print('nada encontrado: assunto novo (confira com outras palavras antes de afirmar)')
    return 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
