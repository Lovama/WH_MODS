"""Amostras pequenas para testar os cartões (nada do dono): gera em %LOCALAPPDATA%\\lv-amostras.

  python tools/test/amostras.py          gera o que faltar (ffmpeg para vídeo, áudio e fotos)
  python tools/test/amostras.py --novo   apaga a pasta das amostras (Lixeira não: são geradas) e gera de novo

Conteúdo: foto.jpg, foto.png (com EXIF de teste), grande.png, video.mp4 (3 s com som), musica.mp3, texto.txt,
doc.pdf (1 página), pacote.zip, lote\\ (3 arquivos para renomear), bagunca\\ (para organizar) e
duplicados\\ (dois iguais e um diferente). cartoes.ps1 usa estes caminhos.
"""
import os, shutil, subprocess, sys, zipfile

DIR = os.path.join(os.environ['LOCALAPPDATA'], 'lv-amostras')
FFMPEG = shutil.which('ffmpeg') or os.path.join(os.environ['LOCALAPPDATA'], r'Microsoft\WinGet\Links\ffmpeg.exe')


def ff(*args):
    subprocess.run([FFMPEG, '-hide_banner', '-loglevel', 'error', '-y', *args], check=True)


def pdf(path):
    objs = ['<< /Type /Catalog /Pages 2 0 R >>', '<< /Type /Pages /Kids [3 0 R] /Count 1 >>',
            '<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] /Contents 4 0 R '
            '/Resources << /Font << /F1 5 0 R >> >> >>', None,
            '<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>']
    text = b'BT /F1 24 Tf 72 760 Td (Amostra lv) Tj ET'
    objs[3] = f'<< /Length {len(text)} >>\nstream\n'.encode() + text + b'\nendstream'
    out = bytearray(b'%PDF-1.4\n')
    offs = []
    for i, o in enumerate(objs, 1):
        offs.append(len(out))
        out += f'{i} 0 obj\n'.encode() + (o if isinstance(o, bytes) else o.encode()) + b'\nendobj\n'
    xref = len(out)
    out += f'xref\n0 {len(objs) + 1}\n0000000000 65535 f \n'.encode()
    out += b''.join(f'{o:010d} 00000 n \n'.encode() for o in offs)
    out += f'trailer\n<< /Size {len(objs) + 1} /Root 1 0 R >>\nstartxref\n{xref}\n%%EOF\n'.encode()
    open(path, 'wb').write(out)


def make():
    os.makedirs(DIR, exist_ok=True)
    p = lambda *n: os.path.join(DIR, *n)  # noqa: E731
    if not os.path.exists(p('video.mp4')):
        ff('-f', 'lavfi', '-i', 'testsrc2=size=1280x720:rate=30:duration=3', '-f', 'lavfi',
           '-i', 'sine=frequency=440:duration=3', '-c:v', 'libx264', '-pix_fmt', 'yuv420p', '-c:a', 'aac',
           '-shortest', p('video.mp4'))
    if not os.path.exists(p('musica.mp3')):
        ff('-f', 'lavfi', '-i', 'sine=frequency=330:duration=4', '-metadata', 'title=Amostra lv', p('musica.mp3'))
    if not os.path.exists(p('foto.png')):
        ff('-f', 'lavfi', '-i', 'testsrc2=size=1600x1000', '-frames:v', '1', p('foto.png'))
    if not os.path.exists(p('grande.png')):
        ff('-f', 'lavfi', '-i', 'testsrc2=size=2400x1500', '-frames:v', '1', p('grande.png'))
    if not os.path.exists(p('foto.jpg')):
        ff('-f', 'lavfi', '-i', 'mandelbrot=size=1600x1000', '-frames:v', '1', '-q:v', '3',
           '-metadata', 'comment=Amostra lv', p('foto.jpg'))
    if not os.path.exists(p('texto.txt')):
        open(p('texto.txt'), 'w', encoding='utf-8').write('Amostra de texto do lv.\nSegunda linha.\n')
    if not os.path.exists(p('doc.pdf')):
        pdf(p('doc.pdf'))
    if not os.path.exists(p('pacote.zip')):
        with zipfile.ZipFile(p('pacote.zip'), 'w') as z:
            z.write(p('texto.txt'), 'texto.txt')
            z.write(p('foto.png'), 'pasta/foto.png')
    for sub, files in (('lote', ['a.txt', 'b.txt', 'c.txt']),
                       ('bagunca', ['nota.txt', 'imagem.png', 'som.mp3', 'planilha.csv']),
                       ('duplicados', ['um.txt', 'um (copia).txt', 'outro.txt'])):
        os.makedirs(p(sub), exist_ok=True)
        for f in files:
            if not os.path.exists(p(sub, f)):
                body = 'outro' if f == 'outro.txt' else ('igual' if sub == 'duplicados' else f)
                open(p(sub, f), 'w', encoding='utf-8').write(body)
    print(DIR)


if __name__ == '__main__':
    if '--novo' in sys.argv and os.path.isdir(DIR) and os.path.basename(DIR) == 'lv-amostras':
        shutil.rmtree(DIR)
    make()
