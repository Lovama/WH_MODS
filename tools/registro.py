"""Trava do registro (chamada pelo pre-commit): versão nova de um mod sem nota não entra.

Para cada mod com a linha `// @version` mudada no commit:
  - a ficha (docs/ai/<id>.md), fora do bloco automático, cita a versão nova (o sufixo: lv.10, vsync.9, 1.1);
  - o docs/HISTORICO.md entra no mesmo commit (a sessão do dia registra o que mudou).
Assim a próxima sessão sabe o que mudou e por quê. Uso manual: python tools/registro.py
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def git(*args):
    return subprocess.run(['git', *args], cwd=ROOT, capture_output=True, text=True, encoding='utf-8',
                          errors='replace').stdout


def main():
    staged = git('diff', '--cached', '--name-only', '--diff-filter=ACMR').split()
    mods = [f for f in staged if re.match(r'mods/[^/]+/[^/]+\.wh\.cpp$', f)]
    bad = []
    bumped = []
    for f in mods:
        diff = git('diff', '--cached', '-U0', '--', f)
        m = re.search(r'^\+// @version\s+(\S+)', diff, re.M)
        if not m:
            continue
        version = m.group(1)
        src = open(os.path.join(ROOT, f), encoding='utf-8', errors='replace').read()
        mid = re.search(r'^// @id\s+(\S+)', src, re.M).group(1)
        suffix = version.rsplit('-', 1)[-1] if '-' in version else version
        ficha = os.path.join(ROOT, 'docs', 'ai', mid + '.md')
        text = open(ficha, encoding='utf-8').read() if os.path.exists(ficha) else ''
        text = re.sub(r'<!-- auto.*?<!-- /auto -->', '', text, flags=re.S)
        if suffix not in text:
            bad.append(f'{mid} {version}: a ficha docs/ai/{mid}.md não tem uma nota sobre "{suffix}" (nas Notas)')
        bumped.append(f'{mid} {version}')
    if bumped and 'docs/HISTORICO.md' not in staged:
        bad.append('versão nova (' + ', '.join(bumped) + ') sem o docs/HISTORICO.md no commit (a sessão do dia)')
    if bad:
        print('registro: falta anotar antes do commit:')
        for b in bad:
            print('  ' + b)
        return 1
    return 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main())
