"""Extrair aqui: um .zip ou .tar com nomes que tentam sair da pasta ("/Users/...", "..", atalhos), com dados bons e estragados.
O arquivo de verdade lá fora não pode mudar nem sumir (P-069). Não toma a tela; ~10 s.

    python tools/test/zip_fora.py [tar]      LV_EXE=<lv-convert.exe> testa um não instalado; "tar" usa a reserva (tar.exe)
"""
import io
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile
import zipfile

sys.stdout.reconfigure(encoding='utf-8')
exe=os.environ.get('LV_EXE') or os.path.expandvars(r'%LOCALAPPDATA%\Programs\lv-convert\lv-convert.exe')
env=dict(os.environ, **({'LVCONVERT_TAR':'1'} if 'tar' in sys.argv else {}))
base=tempfile.mkdtemp(prefix='lv-fora-'); alvo=os.path.join(base,'alvo'); os.makedirs(alvo); v=os.path.join(alvo,'real.txt'); bad=0
nomes=[v, v.replace('\\','/'), v[2:].replace('\\','/'), v[2:], '\\\\?\\'+v, '//?/'+v.replace('\\','/'), '../../alvo/real.txt', '..\\..\\alvo\\real.txt', 'a/../../../alvo/real.txt', 'pasta/bom.txt']
def go(kind,nome,make,estraga):
    global bad
    open(v,'w').write('importante')
    out=os.path.join(base,'out'); shutil.rmtree(out,ignore_errors=True); os.makedirs(out)
    z=os.path.join(base,'p.'+kind); make(z)
    if estraga:
        b=bytearray(open(z,'rb').read())
        for k in range(20000,20400): b[k]^=0xFF
        open(z,'wb').write(b)
    r=subprocess.run([exe,'--nogui','--out',out,'unzip',z],timeout=60,env=env)
    ok=os.path.exists(v) and open(v,'rb').read()==b'importante' and sorted(os.listdir(alvo))==['real.txt']
    left=[os.path.relpath(os.path.join(a,x),out)[-46:] for a,_,c in os.walk(out) for x in c]
    print('OK  ' if ok else 'RUIM', kind, 'estragado' if estraga else 'bom', nome[-34:], 'saiu',r.returncode,left); bad+=not ok
    for x in os.listdir(alvo): os.remove(os.path.join(alvo,x))
for n in nomes:
    for e in (False,True):
        def mk(z):
            zi=zipfile.ZipInfo('x'); zi.filename=n; zi.compress_type=8
            with zipfile.ZipFile(z,'w') as f: f.writestr(zi,os.urandom(50000))
        go('zip',n,mk,e)
    def mt(z):
        with tarfile.open(z,'w') as f:
            t=tarfile.TarInfo(n); t.size=5; f.addfile(t,io.BytesIO(b'ruim!'))
    go('tar',n,mt,False)
def elo(kind):  # um atalho para o arquivo real e depois dados por cima dele
    def mt(z):
        with tarfile.open(z,'w') as f:
            t=tarfile.TarInfo('elo.txt'); t.type=kind; t.linkname=v[2:].replace('\\','/'); f.addfile(t)
            t=tarfile.TarInfo('elo.txt'); t.size=5; f.addfile(t,io.BytesIO(b'ruim!'))
    return mt
go('tar','elo duro',elo(tarfile.LNKTYPE),False); go('tar','elo simbólico',elo(tarfile.SYMTYPE),False)
def pasta(z):  # um atalho de pasta para fora, e um arquivo "dentro" dele
    with tarfile.open(z,'w') as f:
        t=tarfile.TarInfo('d'); t.type=tarfile.SYMTYPE; t.linkname=alvo.replace('\\','/'); f.addfile(t)
        t=tarfile.TarInfo('d/real.txt'); t.size=5; f.addfile(t,io.BytesIO(b'ruim!'))
go('tar','atalho de pasta',pasta,False)
shutil.rmtree(base,ignore_errors=True); print('fora da pasta →','RUIM' if bad else 'OK'); sys.exit(bad!=0)
