"""Fiscal das regras do dono: procura no código o que ele já proibiu.

  python tools/regras.py                 todos os mods e o conversor
  python tools/regras.py <arquivo>...    só esses arquivos (o check.sh passa o mod)
  python tools/regras.py --todos         mostra também os casos já aceitos (tools/regras-ok.txt)

Regras (as do CLAUDE.md e as armadilhas que já derrubaram o Explorer):
  timer     SetTimer/Sleep de 1–40 ms ou 1000/60: animação presa a timer em vez do vsync
  mola      spring, overshoot, bounce, damping, elastic, back-ease
  hover     fade/transição/duração ligada a hover (o hover é instantâneo)
  pincel    BrushTransition (derrubou o Explorer: DockLike pinta com AcrylicBrush)
  xaml      tratador de evento XAML sem revogação automática (fica preso ao descarregar o mod), ou com ela mas sem try
            (a exceção escapa e derruba o Explorer)
  arch      mod de ferramenta (windhawk.exe) com @architecture x86-64 (não carrega)
  fonte     texto maior que 14 px em DWrite/XAML (tamanhos nativos)
  linha     linha de execução própria (CreateThread/std::thread) que usa WinRT sem try: a exceção vira
            std::terminate (0x40000015 em libc++.whl) e derruba o processo
  congela   fundo congelado (BitBlt/PrintWindow da tela para vidro) em vez de WGC ao vivo
  config    texto de configuração com ": " sem aspas: o Windhawk recusa a página de configurações inteira
  processo  mod de ferramenta sem a peça lv-processo (LvToolAlone): ou não sobra processo nenhum depois de reinstalar
            (P-016), ou ficam dois (P-061)
  jogo      esconde (cloak) ou restaura (SW_RESTORE) janelas sem perguntar à peça lv-jogo (LvIsGameWindow): derruba jogos
            em tela cheia ao voltar (P-028). Aceito quando a janela é nossa ou nunca é a de um jogo

Um caso conferido e aceito vai para tools/regras-ok.txt como "<arquivo>|<regra>|<trecho do código>"
(o trecho é comparado sem espaços nas pontas; o número da linha não importa). Sai com 1 se houver caso novo.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OK_FILE = os.path.join(ROOT, 'tools', 'regras-ok.txt')

RULES = [
    ('timer', re.compile(r'\bSetTimer\s*\([^;]*?,\s*(?:[1-9]|[1-3]\d|40)\s*,|\bSleep\s*\(\s*(?:1[0-9]|[1-3][0-9]|40)\s*\)'
                         r'|1000(?:\.0f?)?\s*/\s*60\b|\b1\.0f?\s*/\s*60(?:\.0f?)?\b')),
    ('mola', re.compile(r'(?i)spring|overshoot|(?<!de)bounce|damping|elastic|BackEase|EaseOutBack|EaseInBack')),
    ('hover', re.compile(r'(?i)hover\w*(?:fade|transition|duration|anim)|(?:fade|transition|duration|anim)\w*hover')),
    ('pincel', re.compile(r'\bBrushTransition\b')),
    ('xaml', re.compile(r'\.\s*(?:SizeChanged|Loaded|Unloaded|LayoutUpdated|PointerEntered|PointerExited|PointerPressed'
                        r'|PointerReleased|PointerMoved|PointerCanceled|PointerCaptureLost|PointerWheelChanged|Tapped|Click|PropertyChanged'
                        r'|ActualThemeChanged|TryEnqueue|ColorValuesChanged)\s*\(\s*(?!winrt::auto_revoke|auto_revoke)'
                        r'(?![\w:>\-.]*[Tt]oken\s*\))[^)\s]'
                        r'|\.\s*(?:Tick|Completed)\s*\(\s*\[')),
    ('fonte', re.compile(r'(?:CreateTextFormat\s*\([^;]*?,\s*|FontSize\s*\(\s*|FontSize\s*=\s*|fontSize\s*=\s*)(1[5-9]|[2-9]\d)(?:\.\d+)?f?\b')),
    ('congela', re.compile(r'\b(?:BitBlt|PrintWindow)\s*\([^;]*(?:GetDC\s*\(\s*(?:nullptr|NULL|0)\s*\)|hdcScreen|screenDC)')),
]


GAME = re.compile(r'\bDwmSetWindowAttribute\s*\([^;]*\bDWMWA_CLOAK\b|\bShowWindow\w*\s*\([^;]*\bSW_RESTORE\b')
CONFIG = re.compile(r'\s+\$[^:]+(?::[\w-]+)?: (?!["\']).*: ')


def files(argv):
    if argv:
        for a in argv:
            yield a if os.path.isabs(a) else os.path.join(ROOT, a)
        return
    for d, _, names in os.walk(os.path.join(ROOT, 'mods')):
        for n in sorted(names):
            if n.endswith('.wh.cpp'):
                yield os.path.join(d, n)
    conv = os.path.join(ROOT, 'converter')
    yield os.path.join(conv, 'lv-convert.cpp')
    for n in sorted(os.listdir(os.path.join(conv, 'tools'))):
        yield os.path.join(conv, 'tools', n)


SPECIAL = re.compile(r'"|//|/\*')


def code_part(line, state):
    """Tira comentários (// e /* */) e strings de uma linha; state = dentro de /* */."""
    out, i = [], 0
    while True:
        if state[0]:
            j = line.find('*/', i)
            if j < 0:
                return ''.join(out)
            state[0], i = False, j + 2
        m = SPECIAL.search(line, i)
        if not m:
            return ''.join(out) + line[i:]
        out.append(line[i:m.start()])
        i = m.end()
        if m.group() == '//':
            return ''.join(out)
        if m.group() == '/*':
            state[0] = True
            continue
        while i < len(line) and line[i] != '"':
            i += 2 if line[i] == '\\' else 1
        out.append('""')
        i += 1


def check(path):
    rel = os.path.relpath(path, ROOT).replace('\\', '/')
    lines = open(path, encoding='utf-8', errors='replace').read().splitlines()
    hits = []
    head = '\n'.join(lines[:40])
    if re.search(r'^// @include\s+windhawk\.exe', head, re.M) and re.search(r'^// @architecture\s+x86-64', head, re.M):
        hits.append((rel, 1, 'arch', '@architecture x86-64 num mod de windhawk.exe'))
    in_settings, state = False, [False]
    asks = any('LvIsGameWindow(' in ln for ln in lines)
    for i, ln in enumerate(lines, 1):
        if re.search(r'==/?WindhawkMod(?:Settings|Readme)==', ln):
            in_settings = '==/' not in ln
            continue
        if in_settings:
            if CONFIG.match(ln):
                hits.append((rel, i, 'config', ln.strip()))
            continue
        code = code_part(ln, state)
        if not code.strip():
            continue
        if not asks and GAME.search(code):
            hits.append((rel, i, 'jogo', ln.strip()))
        for name, rx in RULES:
            if rx.search(code):
                # Um tratador cujo corpo começa com try (nenhuma exceção escapa para o XAML) está certo.
                if name == 'xaml' and re.search(r'\{\s*try\b', ' '.join(lines[i - 1:i + 4])):
                    continue
                hits.append((rel, i, name, ln.strip()))
    src = '\n'.join(lines)
    hits += thread_hits(rel, src)
    hits += handler_hits(rel, src)
    own = re.sub(r'(?ms)^// ==lv-shared lv-processo==.*?^// ==/lv-shared lv-processo==', '', src)
    for m in re.finditer(r'CreateMutex\w*\([^;]*windhawk-tool-mod_', own):
        hits.append((rel, own[:m.end()].count('\n') + 1, 'processo', 'trava windhawk-tool-mod_ própria: usar a peça lv-processo'))
    if '-tool-mod' in own and 'LvToolAlone()' not in own:
        hits.append((rel, 1, 'processo', 'mod de ferramenta sem LvToolAlone (peça lv-processo)'))
    return hits


HANDLER = re.compile(r'\.\s*(\w+)\(\s*(?:winrt::)?auto_revoke\s*,\s*\[[^\]]*\]\s*\([^{;]*?\)\s*(?:mutable\s*)?(?:noexcept\s*)?\{')


def handler_hits(rel, src):
    """Tratador com auto_revoke cujo corpo chama alguma coisa e não começa com try: revogar sozinho não segura a exceção."""
    for m in HANDLER.finditer(src):
        body = re.sub(r'//[^\n]*', '', _body(src, m.end() - 1))
        if '(' in body and not re.match(r'\{\s*try\b', body):
            line = src[:m.start()].count('\n') + 1
            yield (rel, line, 'xaml', src[m.start():m.end()].split('\n')[0].strip())


THROWS = re.compile(r'winrt::(?!event_token|com_ptr|hstring|guid|weak_ref|handle|apartment_type)|check_hresult|co_await|std::sto[ilfd]\b|\.at\(')


def _body(src, i):
    depth = 0
    for j in range(i, len(src)):
        if src[j] == '{':
            depth += 1
        elif src[j] == '}':
            depth -= 1
            if depth == 0:
                return src[i:j + 1]
    return src[i:]


def thread_hits(rel, src):
    """Corpo de linha de execução que chama WinRT e não tem nenhum try (só olha o próprio corpo)."""
    out = []
    names = set(re.findall(r'CreateThread\(\s*\w+\s*,\s*0\s*,\s*(\w+)', src)) | \
        set(re.findall(r'std::thread\(\s*(\w+)\s*[,)]', src)) | set(re.findall(r'\.emplace\(\s*(\w+Proc)\b', src))
    starts = []
    for n in names:
        m = re.search(r'(?:^|\n)[^\n;]*\b' + n + r'\s*\([^;{]*\)\s*\{', src)
        if m:
            starts.append((m.end() - 1, m.group(0).strip()))
    for m in re.finditer(r'(?:std::thread|\.emplace)\(\s*\[[^\]]*\]\s*(?:\([^)]*\))?\s*(?:->\s*\w+\s*)?\{', src):
        starts.append((m.end() - 1, m.group(0).strip()))
    for pos, head in starts:
        b = _body(src, pos)
        if THROWS.search(b) and not re.search(r'\btry\s*\{', b):
            out.append((rel, src[:pos].count('\n') + 1, 'linha', head.splitlines()[0][:120]))
    return out


def load_ok():
    ok = set()
    if os.path.exists(OK_FILE):
        for ln in open(OK_FILE, encoding='utf-8'):
            ln = ln.rstrip('\r\n')
            if ln and not ln.startswith('#') and ln.count('|') >= 2:
                f, r, t = ln.split('|', 2)
                ok.add((f.strip(), r.strip(), t.strip()))
    return ok


def main(argv):
    show_all = '--todos' in argv
    accept = '--aceitar' in argv  # grava todos os casos atuais como aceitos (usar só depois de conferir um por um)
    argv = [a for a in argv if not a.startswith('--')]
    if argv[:1] in (['-h'], ['--help']):
        print(__doc__)
        return 0
    ok = load_ok()
    new, known = [], 0
    for p in files(argv):
        for rel, i, rule, text in check(p):
            if (rel, rule, text) in ok:
                known += 1
                if show_all:
                    print(f'{rel}:{i} [{rule}] (aceito) {text[:110]}')
            else:
                new.append((rel, i, rule, text))
    for rel, i, rule, text in new:
        print(f'{rel}:{i} [{rule}] {text[:120]}')
    if accept and new:
        with open(OK_FILE, 'a', encoding='utf-8', newline='\n') as fh:
            for rel, i, rule, text in new:
                fh.write(f'{rel}|{rule}|{text}\n')
        print(f'{len(new)} casos gravados em tools/regras-ok.txt')
        return 0
    print(f'regras: {len(new)} caso(s) novo(s), {known} aceito(s)' if new else f'regras: ok ({known} aceitos)')
    return 1 if new else 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
