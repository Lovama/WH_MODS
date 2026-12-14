"""Índice do código, para achar o lugar certo sem ler arquivos enormes.

  python tools/where.py <nome>            onde <nome> é definido (função, struct, classe, enum, macro), em todo o repo
  python tools/where.py -f <arquivo>      o sumário de um arquivo: cada definição de topo com a linha
  python tools/where.py -f <arquivo> <filtro>   só as definições cujo nome contém <filtro>

Só olha definições no início da linha (o estilo do repo); upstream/ fica de fora.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXTS = ('.cpp', '.inc', '.h', '.py', '.sh')
SKIP = {'upstream', '.git', 'backups', 'release', '.claude', 'bin'}

DEF = re.compile(
    r'^(?:template\s*<[^>]*>\s*)?'
    r'(?:(?P<kind>struct|class|enum(?:\s+class)?|union|namespace)\s+(?P<tname>[A-Za-z_]\w*)(?!\s*;)'
    r'|#define\s+(?P<macro>[A-Za-z_]\w*)'
    r'|(?:def|class)\s+(?P<py>[A-Za-z_]\w*)'
    r'|(?:[\w:<>,*&~\s]+?[\s*&])?(?P<fn>[A-Za-z_~][\w:~]*)\s*\((?P<args>.*)$)')
# Métodos dentro de uma struct/classe (4 espaços), com o tipo de retorno antes do nome.
MEMBER = re.compile(r'^    (?:(?:static|virtual|inline|constexpr|explicit)\s+)*'
                    r'(?P<type>[\w:<>,*&~]+(?:\s*[*&])?)\s+(?P<fn>[A-Za-z_~]\w*)\s*\((?P<args>.*)$')
NOT_TYPE = {'return', 'else', 'new', 'delete', 'co_return', 'case', 'goto', 'throw'}
PROTO = re.compile(r'\)\s*(?:const\s*)?(?:override\s*)?(?:=\s*\w+\s*)?;\s*(?://.*)?$')
NOT_FN = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'else', 'do', 'case', 'catch'}


def files():
    for d, dirs, names in os.walk(ROOT):
        dirs[:] = [x for x in dirs if x not in SKIP]
        for n in names:
            if n.endswith(EXTS):
                yield os.path.join(d, n)


def defs(path):
    try:
        lines = open(path, encoding='utf-8', errors='replace').read().splitlines()
    except OSError:
        return
    for i, line in enumerate(lines, 1):
        if not line:
            continue
        if line.startswith('    ') and not line.startswith('     ') and not path.endswith(('.py', '.sh')):
            m = MEMBER.match(line)
            if m and m.group('type') not in NOT_TYPE and m.group('fn') not in NOT_FN and not PROTO.search(line):
                if '{' in ' '.join(lines[i - 1:i + 3]).split(';')[0]:
                    yield i, 'method', m.group('fn'), line
            continue
        if line[0] in ' \t/}#' and not line.startswith('#define'):
            continue
        m = DEF.match(line)
        if not m:
            continue
        if m.group('tname'):
            yield i, m.group('kind').split()[0], m.group('tname'), line
        elif m.group('macro'):
            yield i, 'macro', m.group('macro'), line
        elif m.group('py') and path.endswith('.py'):
            yield i, 'def', m.group('py'), line
        elif m.group('fn') and not path.endswith(('.py', '.sh')):
            name = m.group('fn')
            if name.split('::')[-1] in NOT_FN or PROTO.search(line):
                continue
            # Uma função de verdade abre "{" nesta linha ou logo depois (protótipos terminam em ";").
            nxt = ' '.join(lines[i - 1:i + 3])
            if '{' not in nxt or re.search(r'\)\s*;', nxt.split('{')[0]):
                continue
            yield i, 'fn', name, line


def rel(p):
    return os.path.relpath(p, ROOT).replace('\\', '/')


def main(argv):
    if not argv or argv[0] in ('-h', '--help'):
        print(__doc__)
        return
    if argv[0] == '-f':
        path = argv[1] if os.path.isabs(argv[1]) else os.path.join(ROOT, argv[1])
        flt = argv[2].lower() if len(argv) > 2 else ''
        for i, kind, name, line in defs(path):
            if flt in name.lower():
                print(f'{i:6} {kind:6} {("  " if kind == "method" else "") + line.strip()[:110]}')
        return
    want = argv[0]
    for p in files():
        for i, kind, name, line in defs(p):
            if name == want or name.endswith('::' + want):
                print(f'{rel(p)}:{i}  {line.strip()[:110]}')


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main(sys.argv[1:])
