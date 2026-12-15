"""Mistura a versão nova de um mod original com o nosso fork (3 vias), sem tocar no fork até estar limpo.

  python tools/upstream-merge.py <id-do-original>        ex.: magic-pointer

1. baixa o original atual (github.com/ramensoftware/windhawk-mods, só leitura);
2. `git merge-file`: base = upstream/<id>.wh.cpp (a versão em que o fork se baseia), o nosso fork e o novo;
3. grava o resultado em %TEMP%\\lv-merge\\<fork>.wh.cpp e lista os conflitos (marcados com <<<<<<< lv).
   O cabeçalho e o Readme quase sempre conflitam: ficam os nossos (pt-BR, @id -lv), com a @version
   "<nova>-lv.<N+1>". Os conflitos no código se resolvem um a um (ver o que cada lado quis).
4. com os conflitos resolvidos no arquivo do %TEMP%:  python tools/upstream-merge.py <id> --aplicar
   copia para o fork, atualiza a base em upstream/ e lembra: check.sh, install.sh, ficha (Notas), TESTES.
Fins de linha (CRLF/LF) não contam como mudança.
"""
import importlib.util, os, re, shutil, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(os.environ.get('TEMP', '.'), 'lv-merge')
spec = importlib.util.spec_from_file_location('uc', os.path.join(ROOT, 'tools', 'upstream-check.py'))
uc = importlib.util.module_from_spec(spec)
spec.loader.exec_module(uc)


def lf(text):
    return text.replace('\r\n', '\n')


def fork_of(mod_id):
    for fork, originals in uc.FORKS.items():
        if mod_id in originals:
            if len(originals) > 1:
                sys.exit(f'{fork} vem de {len(originals)} originais ({", ".join(originals)}): misturar à mão')
            return os.path.join(ROOT, fork)
    sys.exit(f'{mod_id}: não é original de nenhum fork (tools/upstream-check.py, FORKS)')


def main(argv):
    if not argv or argv[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    mod_id = argv[0]
    fork = fork_of(mod_id)
    base_path = os.path.join(ROOT, 'upstream', mod_id + '.wh.cpp')
    if not os.path.exists(base_path):
        sys.exit(f'sem a base upstream/{mod_id}.wh.cpp: python tools/upstream-check.py --guardar (só funciona se o '
                 'oficial ainda for a versão do fork; senão, pegar a versão antiga no histórico do GitHub)')
    os.makedirs(OUT, exist_ok=True)
    merged = os.path.join(OUT, os.path.basename(fork))
    new_path = os.path.join(OUT, mod_id + '.novo.wh.cpp')

    if '--aplicar' in argv:
        text = open(merged, encoding='utf-8').read()
        if '<<<<<<< ' in text or '>>>>>>> ' in text:
            sys.exit(f'ainda há conflitos em {merged}')
        open(fork, 'w', encoding='utf-8', newline='\n').write(text)
        shutil.copyfile(new_path, base_path)
        print(f'aplicado em {os.path.relpath(fork, ROOT)}; base atualizada em upstream/{mod_id}.wh.cpp')
        # O aviso diário do vigia (lido pelo saude.py) deixa de dizer "versão nova" para este.
        note = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-originais.txt')
        if os.path.exists(note):
            lines = open(note, encoding='utf-8').read().splitlines()
            lines = [re.sub(r'NOVA VERSÃO$', 'em dia (misturado)', ln) if ln.split()[:1] == [mod_id] else ln
                     for ln in lines]
            open(note, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
        print(f'agora: tools/check.sh {os.path.relpath(fork, ROOT)} ; tools/install.sh ... ; Notas da ficha; TESTES')
        return 0

    new = lf(uc.fetch(mod_id))
    base = lf(open(base_path, encoding='utf-8', errors='replace').read())
    ours = lf(open(fork, encoding='utf-8', errors='replace').read())
    vb, vn, vo = uc.field(base, 'version'), uc.field(new, 'version'), uc.field(ours, 'version')
    if vn == vb:
        print(f'{mod_id}: o original continua {vb}; nada a misturar')
        return 0
    open(new_path, 'w', encoding='utf-8', newline='\n').write(new)
    base_tmp = os.path.join(OUT, mod_id + '.base.wh.cpp')
    open(base_tmp, 'w', encoding='utf-8', newline='\n').write(base)
    open(merged, 'w', encoding='utf-8', newline='\n').write(ours)
    r = subprocess.run(['git', 'merge-file', '-L', 'lv', '-L', f'base-{vb}', '-L', f'oficial-{vn}',
                        merged, base_tmp, new_path], capture_output=True)
    # A versão do fork sobe: "<nova>-lv.<N+1>" (ou -vsync.<N+1>), mesmo quando o cabeçalho não conflita.
    m = re.match(r'[^-]+-(\w+)\.(\d+)$', vo)
    if m:
        nv = f'{vn}-{m.group(1)}.{int(m.group(2)) + 1}'
        text = open(merged, encoding='utf-8').read()
        text = re.sub(r'^(// @version\s+)' + re.escape(vo) + r'\s*$', lambda x: x.group(1) + nv, text, count=1,
                      flags=re.M)
        open(merged, 'w', encoding='utf-8', newline='\n').write(text)
        print(f'versão: {vo} → {nv}')
    text = open(merged, encoding='utf-8').read()
    lines = text.split('\n')
    conflicts = [i + 1 for i, ln in enumerate(lines) if ln.startswith('<<<<<<< lv')]
    print(f'{mod_id} {vb} → {vn}: {len(conflicts)} conflito(s) em {merged}')
    def mark(tag):
        return next((i + 1 for i, ln in enumerate(lines) if tag in ln), 0)
    head_end, readme_end = mark('==/WindhawkMod=='), mark('==/WindhawkModReadme==')
    for c in conflicts:
        what = 'cabeçalho' if c < head_end else ('Readme' if c < readme_end else 'código')
        print(f'  linha {c}: {what}')
    if not conflicts and r.returncode == 0:
        print(f'sem conflitos: python tools/upstream-merge.py {mod_id} --aplicar')
    return 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
