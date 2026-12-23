"""Teste das conversões: cada destino do conversor com as amostras, pelo lv-convert.exe --nogui (sem janela,
sem palco), conferindo que a saída existe, abre e tem o formato e o tamanho esperados. Uma linha por caso.

  python tools/test/conversoes.py              todos (menos os que abrem o Office)
  python tools/test/conversoes.py png mp4      só esses destinos
  python tools/test/conversoes.py --office     inclui PDF → Word/texto (abre o Word escondido)
  LV_EXE=<caminho> python ...                  um lv-convert.exe ainda não instalado

As amostras vêm de tools/test/amostras.py (%LOCALAPPDATA%\\lv-amostras, nada do dono). As saídas vão para
%TEMP%\\lv-conversoes\\<caso> (--out do conversor) e a pasta vai para a Lixeira no fim. Usa a GPU (vídeo pela
NVENC): rodar com o PC livre. O log do conversor (%LOCALAPPDATA%\\lv-convert.log) tem os detalhes.
"""
import ctypes
import ctypes.wintypes as wt
import os
import shutil
import subprocess
import sys
import time
import zipfile

LOCAL = os.environ['LOCALAPPDATA']
EXE = os.environ.get('LV_EXE') or os.path.join(LOCAL, 'Programs', 'lv-convert', 'lv-convert.exe')
SAMPLES = os.path.join(LOCAL, 'lv-amostras')
OUT = os.path.join(os.environ['TEMP'], 'lv-conversoes')


def s(name):
    return os.path.join(SAMPLES, name)


def head(path, n=16):
    with open(path, 'rb') as f:
        return f.read(n)


def image(size_check=None):
    def check(path):
        from PIL import Image
        with Image.open(path) as im:
            im.load()
            if size_check and not size_check(im.size):
                return f'tamanho {im.size}'
            return None
    return check


def magic(*sigs, offset=0):
    def check(path):
        h = head(path, 32)
        return None if any(h[offset:offset + len(x)] == x for x in sigs) else f'começo {h[:12]!r}'
    return check


def media(path):
    """Duração por Media Foundation não é preciso: o cabeçalho e um tamanho razoável bastam aqui."""
    return None if os.path.getsize(path) > 1000 else 'arquivo pequeno demais'


def both(*checks):
    def check(path):
        for c in checks:
            r = c(path)
            if r:
                return r
        return None
    return check


MP4 = magic(b'ftyp', offset=4)
# destino, entradas, extensão esperada da saída, conferência
CASES = [
    ('png', [s('foto.jpg')], '.png', both(magic(b'\x89PNG'), image(lambda z: z == (1600, 1000)))),
    ('jpg', [s('foto.png')], '.jpg', both(magic(b'\xff\xd8\xff'), image())),
    ('bmp', [s('foto.jpg')], '.bmp', both(magic(b'BM'), image())),
    ('tiff', [s('foto.jpg')], '.tiff', both(magic(b'II*\x00', b'MM\x00*'), image())),
    ('ico', [s('foto.png')], '.ico', magic(b'\x00\x00\x01\x00')),
    ('heic', [s('foto.jpg')], '.heic', magic(b'ftyp', offset=4)),
    ('pdf', [s('foto.jpg')], '.pdf', magic(b'%PDF')),
    ('fit1280', [s('foto.jpg')], '.jpg', image(lambda z: max(z) == 1280)),
    ('fit1920', [s('grande.png')], '.png', image(lambda z: z == (1920, 1200))),
    ('fit1920', [s('foto.png')], 'recusa', None, 'já cabe'),  # 1600 px: nada é gravado
    ('strip', [s('foto.jpg')], '.jpg', image()),
    ('png', [s('doc.pdf')], '.png', both(magic(b'\x89PNG'), image()), 'pdf→png'),
    # Compactar precisa de um PDF pesado: o da foto, feito pelo caso 'pdf' acima (a amostra tem 585 bytes
    # e o conversor responde, com razão, "O PDF já está compacto").
    ('pdfsmall', ['@saida:pdf'], '.pdf', magic(b'%PDF')),
    ('pdfmerge', [s('foto.jpg'), s('foto.png')], '.pdf', magic(b'%PDF'), 'pdfmerge'),  # imagens → um PDF
    ('mp4', [s('video.mp4')], '.mp4', both(MP4, media)),
    ('gif', [s('video.mp4')], '.gif', both(magic(b'GIF8'), image())),
    ('mp3', [s('video.mp4')], '.mp3', both(magic(b'ID3', b'\xff\xfb', b'\xff\xf3', b'\xff\xf2'), media)),
    ('m4a', [s('musica.mp3')], '.m4a', both(MP4, media)),
    ('wav', [s('musica.mp3')], '.wav', both(magic(b'RIFF'), media)),
    ('zip', [s('lote')], '.zip', lambda p: None if zipfile.is_zipfile(p) and len(zipfile.ZipFile(p).namelist()) >= 3
     else 'zip sem os 3 arquivos'),
    ('unzip', [s('pacote.zip')], None, None),
]
OFFICE = [('docx', [s('doc.pdf')], '.docx', lambda p: None if zipfile.is_zipfile(p) else 'não é um docx'),
          ('txt', [s('doc.pdf')], '.txt', lambda p: None if os.path.getsize(p) > 0 else 'texto vazio')]


class SHFILEOPSTRUCTW(ctypes.Structure):
    _fields_ = [('hwnd', wt.HWND), ('wFunc', wt.UINT), ('pFrom', wt.LPCWSTR), ('pTo', wt.LPCWSTR),
                ('fFlags', ctypes.c_ushort), ('fAnyOperationsAborted', wt.BOOL), ('hNameMappings', ctypes.c_void_p),
                ('lpszProgressTitle', wt.LPCWSTR)]


def to_recycle_bin(path):
    op = SHFILEOPSTRUCTW(wFunc=3, pFrom=path + '\0\0', fFlags=0x40 | 0x10 | 0x400 | 0x4)
    return ctypes.windll.shell32.SHFileOperationW(ctypes.byref(op)) == 0


OUTPUTS = {}  # destino → a saída dele nesta rodada ('@saida:<destino>' a usa como entrada)


def run(case, i):
    target, inputs, ext, check = case[:4]
    inputs = [OUTPUTS.get(x[7:], x) if x.startswith('@saida:') else x for x in inputs]
    if any(x.startswith('@saida:') for x in inputs):
        return case[4] if len(case) > 4 else target, False, 'a entrada vem de um caso que não rodou'
    label = case[4] if len(case) > 4 else target
    out = os.path.join(OUT, f'{i:02d}-{label.replace("→", "-")}')
    os.makedirs(out, exist_ok=True)
    t0 = time.time()
    try:
        r = subprocess.run([EXE, '--nogui', '--out', out, target] + inputs, timeout=180)
        code = r.returncode
    except subprocess.TimeoutExpired:
        return label, False, 'passou de 180 s'
    secs = time.time() - t0
    made = []
    for root, _, files in os.walk(out):
        made += [os.path.join(root, f) for f in files]
    if ext == 'recusa':
        return label, code != 0 and not made, f'saiu com {code}, {len(made)} arquivo(s) gravado(s)'
    if code != 0:
        return label, False, f'saiu com {code} em {secs:.1f} s'
    if target == 'unzip':
        names = zipfile.ZipFile(inputs[0]).namelist()
        want = len([n for n in names if not n.endswith('/')])
        ok = len(made) >= want
        return label, ok, f'{len(made)} de {want} arquivos em {secs:.1f} s'
    outs = [p for p in made if p.lower().endswith(ext)]
    if not outs:
        return label, False, f'sem saída {ext} ({len(made)} arquivo(s)) em {secs:.1f} s'
    OUTPUTS.setdefault(target, outs[0])
    problem = check(outs[0]) if check else None
    size = os.path.getsize(outs[0])
    return label, problem is None, (problem or 'ok') + f' · {size // 1024} KB em {secs:.1f} s'


def main(argv):
    if not os.path.exists(EXE):
        print(f'sem o conversor em {EXE} (tools/build-converter.sh)')
        return 2
    if not os.path.exists(s('grande.png')):
        subprocess.run([sys.executable, os.path.join(os.path.dirname(__file__), 'amostras.py')])
    if os.path.isdir(OUT):
        to_recycle_bin(OUT)  # a rodada anterior, se sobrou
    cases = CASES + (OFFICE if '--office' in argv else [])
    only = [a for a in argv if not a.startswith('--')]
    if only:
        cases = [c for c in cases if c[0] in only or (len(c) > 4 and c[4] in only)]
    bad = []
    for i, case in enumerate(cases):
        label, ok, text = run(case, i)
        print(f'  {"ok  " if ok else "RUIM"} {label:10s} {text}')
        if not ok:
            bad.append(label)
    print(f'\n{len(cases) - len(bad)}/{len(cases)} ok' + (f' · RUIM: {", ".join(bad)}' if bad else ''))
    if '--manter' not in argv and os.path.isdir(OUT):
        to_recycle_bin(OUT)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
