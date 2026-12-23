"""Fichas dos mods para a IA (docs/ai/<id>.md): ler a ficha antes de abrir o código.

  python tools/ficha.py            refaz o bloco automático de todas as fichas (e o índice docs/ai/README.md)
  python tools/ficha.py <id|pasta> só a ficha desse mod
  python tools/ficha.py --check    diz quais fichas estão velhas (sem gravar); sai com 1 se alguma estiver

Cada ficha tem um bloco automático (entre <!-- auto --> e <!-- /auto -->: arquivo, versão,
onde roda, configurações, ganchos, mapa do código com linhas, regiões mudadas em relação ao
original em upstream/, onde os docs citam o mod) e notas escritas à mão fora dele, que o
script nunca toca. Rodar depois de mudar um mod (o install.sh já roda).
"""
import os, re, subprocess, sys, tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import where  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'docs', 'ai')
DOCS = ['docs/CONEXOES.md', 'docs/TESTES.md', 'docs/TESTES-antigos.md', 'docs/HISTORICO.md']
BEGIN, END = '<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->', '<!-- /auto -->'

# Originais (upstream/) de cada fork; o mesmo mapa do upstream-check.py, mas só os que têm cópia.
FORKS = {
    'center-new-windows-lv': ['center-new-windows'],
    'alt-tab-flip-3d-vsync': ['alt-tab-flip-3d'],
    'desktop-marquee-fade-lv': ['desktop-marquee-fade'],
    'explorer-gpu-lv': ['gpu-accelerated-explorer-view', 'file-explorer-content-animation-pro',
                        'confirm-closing-multiple-explorer-tabs'],
    'island-media-controls-lv': ['island-media-controls'],
    'magic-pointer-lv': ['magic-pointer'],
    'instant-taskbar-thumbnail-previews-lv': ['instant-taskbar-thumbnail-previews'],
    'translucent-windows-lv': ['translucent-windows'],
}
HOOK_CALL = re.compile(r'Wh_SetFunctionHook|HookSymbols|SetWindowsHookEx|WindhawkUtils::SetFunctionHook'
                       r'|SetWinEventHook|AddClipboardFormatListener|RegisterHotKey')
SYMBOL = re.compile(r'L?R?"\(?([^"()]*\b\w+::\w+[^"()]*\(.*?\)[^"()]*)\)?"')


def read(p):
    return open(p, encoding='utf-8', errors='replace').read().splitlines()


def meta(lines):
    m, settings, block = {}, [], None
    for ln in lines[:400]:
        s = ln.strip()
        if s.startswith('// @') and ' ' in s[4:]:
            k, v = s[4:].split(None, 1)
            m.setdefault(k, v.strip())
        if s.startswith('// ==WindhawkModSettings=='):
            block = 'set'
        elif s.startswith('// ==/WindhawkModSettings=='):
            block = None
        elif block == 'set':
            mm = re.match(r'^(\s*)- (\w+)\s*:', ln)
            if mm and len(mm.group(1)) <= 2:
                settings.append(mm.group(2))
    return m, settings


def lv_regions(ours, originals):
    """Trechos do nosso arquivo que não existem no original, juntando os vizinhos (até 12 linhas)."""
    base = []
    for o in originals:
        p = os.path.join(ROOT, 'upstream', o + '.wh.cpp')
        if os.path.exists(p):
            base += read(p)
    if not base:
        return None, 0
    # O git compara em milésimos; o difflib levava 10 s para as 8 fichas, em todo começo de sessão.
    with tempfile.TemporaryDirectory() as tmp:
        pair = [os.path.join(tmp, n) for n in ('original', 'nosso')]
        for name, text in zip(pair, (base, ours)):
            with open(name, 'w', encoding='utf-8', newline='\n') as fh:
                fh.write('\n'.join(x.strip() for x in text) + '\n')
        diff = subprocess.run(['git', 'diff', '--no-index', '--no-ext-diff', '-U0', '--histogram', *pair], capture_output=True).stdout
    spans = []
    for start, count in re.findall(rb'^@@ -\S+ \+(\d+)(?:,(\d+))? @@', diff, re.M):
        if (n := int(count or 1)):
            spans.append((int(start) - 1, int(start) - 1 + n))
    merged = []
    for a, b in spans:
        if merged and a - merged[-1][1] <= 12:
            merged[-1] = (merged[-1][0], b)
        else:
            merged.append((a, b))
    changed = sum(b - a for a, b in spans)
    return merged, changed


def label(lines, a, b):
    """Um nome para o trecho: a primeira definição, comentário ou linha com conteúdo."""
    for i in range(a, min(b, a + 40)):
        s = lines[i].strip()
        m = re.match(r'^(?:[\w:<>*&~\s]+?\s)?([A-Za-z_][\w:]*)\s*\(', s)
        if m and not s.startswith(('if', 'for', 'while', 'return', 'switch', '//')) and s.endswith(('{', ')')):
            return m.group(1) + '()'
        if s.startswith(('struct ', 'class ', 'enum ')):
            return ' '.join(s.split()[:2])
    for i in range(a, min(b, a + 40)):
        s = lines[i].strip()
        if s.startswith('//') and len(s) > 6:
            return s.lstrip('/ ').rstrip('-=─ ')[:60]
    for i in range(a, b):
        if lines[i].strip():
            return lines[i].strip()[:60]
    return ''


def mentions(mid, name):
    out = []
    # "foo-lv" também casa "foo" (o original); "lv-convert" não vira "lv", que está em todo lugar.
    base, _, suffix = mid.rpartition('-')
    keys = {mid} | ({base} if suffix in ('lv', 'vsync') and len(base) > 3 else set()) | ({name} if name else set())
    for d in DOCS:
        p = os.path.join(ROOT, d)
        if not os.path.exists(p):
            continue
        hits, head = [], ''
        for i, ln in enumerate(read(p), 1):
            if ln.startswith('#'):
                head = ln.lstrip('# ').strip()
            if any(k and k in ln for k in keys):
                hits.append((i, head))
        if hits:
            seen, parts = set(), []
            for i, h in hits:
                if h not in seen:
                    seen.add(h)
                    parts.append(f'{i} ({h[:40]})' if h else str(i))
            out.append(f'`{d}`: ' + ', '.join(parts[:8]) + (f' e mais {len(parts) - 8}' if len(parts) > 8 else ''))
    return out


def outline(path, lines):
    items = list(where.defs(path))
    n = len(lines)
    big = n > 2500
    rows, fns = [], 0
    for i, kind, name, line in items:
        if kind in ('fn', 'method'):
            fns += 1
        if (kind in ('struct', 'class', 'enum', 'namespace') and not big) or (kind == 'fn' and not big) or \
                (kind == 'fn' and big and (name.startswith('Wh_') or 'Hook' in name or name.startswith(('Run', 'Lv')))):
            rows.append(f'{i} {name}')
    return rows, fns


def hooks(lines):
    out = []
    for i, ln in enumerate(lines, 1):
        s = ln.strip()
        if s.startswith('//'):
            continue
        if HOOK_CALL.search(s):
            out.append(f'{i}: `{s[:100]}`')
        else:
            m = SYMBOL.search(s)
            sym = m.group(1) if m else ''
            # Símbolos de ganchos por nome; a variante de 32 bits (__thiscall/__stdcall) repete a de 64.
            if m and '::' in sym and '+' not in sym and '__thiscall' not in sym and '__stdcall' not in sym:
                out.append(f'{i}: `{m.group(1).strip()[:100]}`')
    return out


def auto_block(path):
    lines = read(path)
    rel = where.rel(path)
    m, settings = meta(lines)
    mid = m.get('id', os.path.basename(path).split('.')[0])
    L = [BEGIN, '']
    L.append(f'- **Arquivo:** `{rel}` ({len(lines)} linhas) · versão {m.get("version", "?")}'
             f' · roda em `{m.get("include", "?")}`' + (f' · {m["architecture"]}' if 'architecture' in m else ''))
    if m.get('description'):
        L.append(f'- **O que faz:** {m["description"]}')
    if settings:
        L.append(f'- **Configurações** ({len(settings)}): ' + ', '.join(f'`{s}`' for s in settings))
    hk = hooks(lines)
    if hk:
        L.append(f'- **Ganchos e escutas** ({len(hk)}):')
        L += [f'  - {h}' for h in hk[:30]]
        if len(hk) > 30:
            L.append(f'  - … e mais {len(hk) - 30} (`grep -n "Wh_SetFunctionHook\\|::" {rel}`)')
    rows, fns = outline(path, lines)
    if rows:
        extra = ' (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f ' + rel + '`)' if len(lines) > 2500 else ''
        L.append(f'- **Mapa** ({fns} funções){extra}: ' + ' · '.join(rows[:120])
                 + (f' · … e mais {len(rows) - 120}' if len(rows) > 120 else ''))
    if mid in FORKS:
        regs, changed = lv_regions(lines, FORKS[mid])
        if regs is not None:
            L.append(f'- **Mudanças em relação ao original** (`upstream/{", ".join(FORKS[mid])}`): '
                     f'{changed} linhas novas ou trocadas, em {len(regs)} trechos. Os maiores:')
            for a, b in sorted(regs, key=lambda r: r[0] - r[1])[:25]:
                L.append(f'  - {a + 1}–{b} ({b - a}): {label(lines, a, b)}')
    ms = mentions(mid, m.get('name', ''))
    if ms:
        L.append('- **Citado em:** ' + ' · '.join(ms))
    L += ['', END]
    return mid, m, '\n'.join(L)


def targets():
    for d in sorted(os.listdir(os.path.join(ROOT, 'mods'))):
        for f in os.listdir(os.path.join(ROOT, 'mods', d)):
            if f.endswith('.wh.cpp'):
                yield os.path.join(ROOT, 'mods', d, f)


def converter_block():
    conv = os.path.join(ROOT, 'converter')
    L = [BEGIN, '']
    for f in ['lv-convert.cpp'] + sorted('tools/' + x for x in os.listdir(os.path.join(conv, 'tools'))):
        p = os.path.join(conv, f)
        lines = read(p)
        rows, fns = outline(p, lines)
        L.append(f'- **`converter/{f}`** ({len(lines)} linhas, {fns} funções): ' + ' · '.join(rows[:60])
                 + (f' · … e mais {len(rows) - 60}' if len(rows) > 60 else ''))
    ms = mentions('lv-convert', 'lv-stage')
    if ms:
        L.append('- **Citado em:** ' + ' · '.join(ms))
    L += ['', END]
    return '\n'.join(L)


def merge(path, title, block, check):
    old = open(path, encoding='utf-8').read() if os.path.exists(path) else None
    if old and BEGIN in old and END in old:
        new = old[:old.index(BEGIN)] + block + old[old.index(END) + len(END):]
    elif old:
        new = old.rstrip() + '\n\n' + block + '\n'
    else:
        new = (f'# {title}\n\n{block}\n\n## Notas\n\n'
               '(escritas à mão: para que serve cada parte, decisões do dono, armadilhas, como testar)\n')
    if new == old:
        return False
    if not check:
        with open(path, 'w', encoding='utf-8', newline='\n') as fh:
            fh.write(new)
    return True


def main(argv):
    check = '--check' in argv
    argv = [a for a in argv if a != '--check']
    if argv and argv[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    os.makedirs(OUT, exist_ok=True)
    stale, index = [], []
    for path in targets():
        mid, m, block = auto_block(path)
        folder = os.path.basename(os.path.dirname(path))
        if argv and argv[0] not in (mid, folder):
            continue
        out = os.path.join(OUT, mid + '.md')
        if merge(out, f'{m.get("name", mid)} (`{mid}`)', block, check):
            stale.append(mid)
        index.append(f'| [{m.get("name", mid)}]({mid}.md) | `{mid}` {m.get("version", "")} | {m.get("description", "")} |')
    if not argv or argv[0] in ('lv-convert', 'converter'):
        if merge(os.path.join(OUT, 'lv-convert.md'), 'Conversor e ferramentas (`lv-convert`, `lv-stage.dll`)',
                 converter_block(), check):
            stale.append('lv-convert')
        index.append('| [Conversor e ferramentas](lv-convert.md) | `lv-convert` | conversões, palco, cartões das ferramentas, Espiar, cartão do Win+V |')
    if not argv:
        index.append('| [Leitor de .md](lv-leitor.md) | `lv-leitor` | programa à parte: lê .md com temas escuros (ficha toda à mão) |')
    if not argv:
        readme = os.path.join(OUT, 'README.md')
        body = ('# Fichas para a IA\n\nUma por mod. **Leia a ficha antes de abrir o código**: diz o arquivo, os ganchos, '
                'o mapa com linhas, o que mudou em relação ao original e as notas (decisões do dono, armadilhas, '
                'como testar). O bloco automático é refeito por `python tools/ficha.py` (o `install.sh` já roda); '
                'as notas, fora dele, são escritas à mão e devem ser atualizadas quando algo importante mudar.\n\n'
                '| Ficha | Id e versão | O que faz |\n|---|---|---|\n' + '\n'.join(index) + '\n')
        old = open(readme, encoding='utf-8').read() if os.path.exists(readme) else None
        if old != body:
            stale.append('README')
            if not check:
                with open(readme, 'w', encoding='utf-8', newline='\n') as fh:
                    fh.write(body)
    if check:
        print('velhas: ' + ', '.join(stale) if stale else 'todas em dia')
        return 1 if stale else 0
    print('atualizadas: ' + (', '.join(stale) if stale else 'nenhuma (já em dia)'))
    return 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
