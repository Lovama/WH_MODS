"""Peças de código compartilhadas entre os mods (shared/<peça>.h), copiadas para dentro de cada mod.

Um mod do Windhawk é um arquivo só (o Windhawk compila o texto; não há #include de arquivo local), então a
peça é copiada entre marcadores:
    // ==lv-shared <peça>== (tools/shared.py copia shared/<peça>.h; editar lá, não aqui)
    ...
    // ==/lv-shared <peça>==
Corrigir uma vez em shared/ corrige em todos: o check.sh atualiza o mod antes de compilar, e a trava de commit
recusa um mod com a peça diferente da de shared/.

  python tools/shared.py                     atualiza as peças em todos os mods
  python tools/shared.py <mod.wh.cpp>...     só nesses (o check.sh faz isso)
  python tools/shared.py --check [arq...]    só confere; sai com 1 se alguma cópia divergiu (a trava usa)
  python tools/shared.py inserir <mod.wh.cpp> <peça>   põe a peça num mod (depois do primeiro #include)
  python tools/shared.py lista               as peças e onde estão

Peças: lv-base (LvHandlerFailed: tratador que falha não derruba o Explorer; LvThread: linha de execução
protegida); lv-vidro (o vidro ao vivo dos cartões novos: D3D11/D2D/DComp, captura WGC, Ease, Present; o mod
define antes g_osdWnd, WM_LV_FRAME, kLvGlassThread, kLvGlassLog e kLvCaptureWithFrame); lv-quadros (medidor de
quadros); lv-relogio (LvFrameClock: o relógio de 180 Hz, espera do compositor com a trava de < 3 ms); lv-um-so
(LvOnlyOne: com vários explorer.exe, um só faz); lv-processo (LvToolAlone: um processo só por mod de ferramenta); lv-na-linha (LvOnWindowThread: rodar na linha da barra pelo laço
de mensagens dela); lv-cartao (LvCard: um cartão de vidro pronto, usa a lv-vidro); lv-tela-cheia (LvFullScreen: há um jogo na frente?); lv-jogo (LvIsGameWindow: esta janela é de
um jogo?); lv-hdr (LvHdrShot, LvHdrMap: a foto certa de um monitor em HDR); lv-costura (LvStitch: emenda fotos de uma página que rola);
lv-som-app (ProcessOfApp: de qual botão da barra é este processo que toca?); lv-captura (LvCaptureClose: fecha uma captura sem prender quem pediu; LvToolReborn). Peça nova: um arquivo em shared/, uma linha aqui e no mapa do CLAUDE.md, e o contrato na CONEXOES.
"""
import glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHARED = os.path.join(ROOT, 'shared')
BLOCK = re.compile(r'^// ==lv-shared ([\w-]+)==[^\n]*\n(.*?)^// ==/lv-shared \1==[^\n]*\n', re.S | re.M)


def head(name):
    return f'// ==lv-shared {name}== (tools/shared.py copia shared/{name}.h; editar lá, não aqui)\n'


def piece(name):
    p = os.path.join(SHARED, name + '.h')
    if not os.path.exists(p):
        sys.exit(f'peça desconhecida: {name} (não há shared/{name}.h)')
    return open(p, encoding='utf-8').read().replace('\r\n', '\n').rstrip('\n') + '\n'


def mods(argv):
    files = [a for a in argv if a.endswith('.wh.cpp')]
    return files or sorted(glob.glob(os.path.join(ROOT, 'mods', '*', '*.wh.cpp')))


def read(path):
    raw = open(path, 'rb').read().decode('utf-8')
    return raw, '\r\n' in raw


def write(path, text, crlf):
    open(path, 'wb').write((text.replace('\n', '\r\n') if crlf else text).encode('utf-8'))


def sync(path, check=False):
    raw, crlf = read(path)
    text = raw.replace('\r\n', '\n')
    diffs = []

    def fix(m):
        name, body = m.group(1), m.group(2)
        want = piece(name)
        if body != want:
            diffs.append(name)
        return head(name) + want + f'// ==/lv-shared {name}==\n'
    new = BLOCK.sub(fix, text)
    if diffs and not check:
        write(path, new, crlf)
    return diffs


def inserir(path, name):
    raw, crlf = read(path)
    text = raw.replace('\r\n', '\n')
    if f'// ==lv-shared {name}==' in text:
        print(f'{os.path.basename(path)} já tem {name}')
        return 0
    m = re.search(r'^#include[^\n]*\n', text, re.M)
    if not m:
        sys.exit('o mod não tem nenhum #include para pôr a peça depois')
    block = head(name) + piece(name) + f'// ==/lv-shared {name}==\n'
    write(path, text[:m.end()] + block + text[m.end():], crlf)
    print(f'{name} posta em {os.path.basename(path)}')
    return 0


def main(argv):
    if argv and argv[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    if argv and argv[0] == 'inserir':
        return inserir(argv[1], argv[2])
    if argv and argv[0] == 'lista':
        for p in sorted(glob.glob(os.path.join(SHARED, '*.h'))):
            name = os.path.basename(p)[:-2]
            users = [os.path.basename(f) for f in mods([]) if f'// ==lv-shared {name}==' in open(f, encoding='utf-8').read()]
            print(f'{name}: {", ".join(users) or "(nenhum mod)"}')
        return 0
    check = '--check' in argv
    bad = []
    for f in mods([a for a in argv if a != '--check']):
        d = sync(f, check)
        if d:
            bad.append(f'{os.path.relpath(f, ROOT)}: {", ".join(d)}')
    if bad:
        print(('peças diferentes de shared/ (python tools/shared.py atualiza):\n  ' if check else
               'peças atualizadas:\n  ') + '\n  '.join(bad))
        return 1 if check else 0
    print('peças: em dia')
    return 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
