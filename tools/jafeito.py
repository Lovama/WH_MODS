"""Já fizemos isso? Procura palavras em todos os registros do projeto antes de sugerir ou investigar algo.

Uso: python tools/jafeito.py <palavra> [palavra ...]   (sem acento e sem caixa; basta o começo da palavra)
     python tools/jafeito.py -q <palavra> ...          (só a contagem por arquivo)

Procura todas as palavras no mesmo parágrafo ou item (os textos quebram a linha no meio da frase). Se nenhum tem
todas, mostra os que têm mais delas, e diz quais faltaram: com 4 palavras, uma que não aparece não esconde o assunto.

Lê: docs/PLANO, DECISOES, PROBLEMAS, HISTORICO, IDEIAS, TESTES, CONEXOES, as fichas (docs/ai), as medidas do fundo,
CLAUDE.md e os assuntos dos commits. A ordem da saída é a de importância: decisões e problemas primeiro.
"""
import os
import re
import subprocess
import sys
import unicodedata

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ORDER = ['docs/DECISOES.md', 'docs/PROBLEMAS.md', 'docs/PLANO.md', 'docs/HISTORICO.md', 'docs/IDEIAS.md',
         'docs/TESTES.md', 'docs/TESTES-antigos.md', 'docs/CONEXOES.md', 'fundo/MEDIDAS.md', 'CLAUDE.md']


def plain(text):
    text = unicodedata.normalize('NFKD', text.lower())
    return ''.join(c for c in text if not unicodedata.combining(c))


def paragraphs(path):
    """(linha, texto) de cada item ou parágrafo; o bloco automático das fichas fica de fora (só repete o código)."""
    auto, start, text = False, 0, []
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        if '<!-- auto' in line:
            auto = True
        if '<!-- /auto' in line:
            auto = False
            continue
        if auto:
            continue
        new = not line.strip() or re.match(r'\s*([-*|#>]|\d+\.)\s?', line)
        if new and text:
            yield start, ' '.join(text)
            text = []
        if line.strip():
            if not text:
                start = n
            text.append(line.strip())
    if text:
        yield start, ' '.join(text)


def excerpt(text, words):
    """O pedaço do texto em volta da primeira palavra achada."""
    low = plain(text)
    at = min((low.find(w) for w in words if w in low), default=0) if len(low) == len(text) else 0
    a = max(0, at - 40)
    return ('…' if a else '') + text[a:a + 170]


def main(args):
    quiet = '-q' in args
    words = [plain(a) for a in args if a != '-q']
    if not words:
        print(__doc__)
        return 2
    files = ORDER + sorted('docs/ai/' + f for f in os.listdir(os.path.join(ROOT, 'docs', 'ai'))
                           if f.endswith('.md') and f != 'README.md')
    found = []  # (arquivo, linha, texto, quantas palavras)
    for rel in files:
        path = os.path.join(ROOT, rel)
        if os.path.exists(path):
            for n, text in paragraphs(path):
                low = plain(text)
                hit = sum(w in low for w in words)
                if hit:
                    found.append((rel, n, text, hit))
    log = subprocess.run(['git', 'log', '--format=%h %ad %s', '--date=short'], cwd=ROOT, capture_output=True,
                         text=True, encoding='utf-8', errors='replace').stdout.splitlines()
    found += [('commits', '', c, hit) for c in log if (hit := sum(w in plain(c) for w in words))]
    if not found:
        print('nada encontrado: assunto novo (confira com outras palavras antes de afirmar)')
        return 0
    best = max(f[3] for f in found)
    if best < len(words):
        seen = {w for f in found if f[3] == best for w in words if w in plain(f[2])}
        print(f'nenhum item tem todas as palavras; estes têm {best} de {len(words)} '
              f'(sem: {", ".join(w for w in words if w not in seen) or "varia"})')
    for rel in files + ['commits']:
        hits = [f for f in found if f[0] == rel and f[3] == best]
        if hits:
            print(f'{rel}: {len(hits)}')
            if not quiet:
                for _, n, text, _ in hits[:6]:
                    print(f'  {n}: {excerpt(text, words)}' if n else f'  {text[:150]}')
                if len(hits) > 6:
                    print(f'  ... mais {len(hits) - 6}')
    return 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
