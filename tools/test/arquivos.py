"""Compactar em .zip e Extrair aqui, com arquivos difíceis: nomes com emoji, japonês, @ e - no começo, 600 arquivos, pasta dentro
de pasta, arquivo vazio, em uso, .zip com senha, cortado no meio, com "..", .tar.gz e .7z. Não abre janela.

    python tools/test/arquivos.py [lv-convert.exe]     (padrão: o instalado)
"""
import hashlib
import io
import os
import shutil
import subprocess
import sys
import tarfile
import tempfile
import time
import zipfile

sys.stdout.reconfigure(encoding="utf-8")
EXE = sys.argv[1] if len(sys.argv) > 1 else os.environ.get("LV_EXE") or os.path.expandvars(r"%LOCALAPPDATA%\Programs\lv-convert\lv-convert.exe")
base = tempfile.mkdtemp(prefix="lv-arquivos-")
bad = 0


def run(target, files):
    lst = os.path.join(base, "lista.txt")
    with open(lst, "w", encoding="utf-16") as f:
        f.write("\n".join(files))
    t = time.time()
    p = subprocess.run([EXE, "--nogui", target, "@" + lst], timeout=300)
    return p.returncode, time.time() - t


def say(ok, text):
    global bad
    bad += not ok
    print(("OK   " if ok else "RUIM ") + text)


def tree(root):
    out = {}
    for r, _, fs in os.walk(root):
        for f in fs:
            p = os.path.join(r, f)
            out[os.path.relpath(p, root).replace("\\", "/")] = hashlib.md5(open(p, "rb").read()).hexdigest()
    return out


def put(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(data)


# 1. Ida e volta.
src = os.path.join(base, "origem")
names = ["normal.txt", "ação çã.txt", "emoji 😀.txt", "日本.txt", "@arroba.txt", "-traço.txt", "-C", "vazio.bin", "foto.jpg",
         "Pasta é/日本 dentro.txt", "Pasta é/sub/fundo.bin", "Pasta é/😀/x.txt"]
for i, n in enumerate(names):
    put(os.path.join(src, n), b"" if n == "vazio.bin" else (n.encode() * (1 + i * 5000)) + os.urandom(i * 3000))
os.makedirs(os.path.join(src, "pasta vazia"))
top = [os.path.join(src, n) for n in sorted(os.listdir(src))]
code, sec = run("zip", top)
out = os.path.join(src, "origem.zip")
want = tree(src)
want.pop("origem.zip", None)
try:
    z = zipfile.ZipFile(out)
    got = {i.filename: hashlib.md5(z.read(i)).hexdigest() for i in z.infolist() if not i.is_dir()}
    dirs = {i.filename for i in z.infolist() if i.is_dir()}
    say(got == want and "pasta vazia/" in dirs, f"compactar nomes difíceis: {len(got)} de {len(want)} arquivos, saída {code}, {sec:.1f} s")
except Exception as e:
    say(False, f"compactar nomes difíceis: {e!r}, saída {code}")
    z = zipfile.ZipFile(out, "w")
    for n in names:
        z.write(os.path.join(src, n), n)
    z.close()
os.makedirs(os.path.join(base, "volta"))
shutil.copy(out, os.path.join(base, "volta", "origem.zip"))
code, sec = run("unzip", [os.path.join(base, "volta", "origem.zip")])
say(tree(os.path.join(base, "volta", "origem")) == want, f"extrair de volta, igual byte a byte: saída {code}, {sec:.1f} s")

# 2. 600 arquivos escolhidos de uma vez, com nomes compridos.
many = os.path.join(base, "muitos")
for i in range(600):
    put(os.path.join(many, f"arquivo com um nome bem comprido para estourar a linha de comando {i:04d}.txt"), b"x" * i)
code, sec = run("zip", [os.path.join(many, n) for n in sorted(os.listdir(many))])
try:
    n = len(zipfile.ZipFile(os.path.join(many, "muitos.zip")).infolist())
except Exception as e:
    n = repr(e)
say(n == 600, f"600 arquivos de uma vez: {n}, saída {code}, {sec:.1f} s")

# 3. O que não pode dar certo: falha dita, sem lixo para trás.
use = os.path.join(base, "em uso")
put(os.path.join(use, "a.txt"), b"a")
put(os.path.join(use, "preso.txt"), b"b")
import ctypes
k = ctypes.windll.kernel32
k.CreateFileW.restype = ctypes.c_void_p
h = ctypes.c_void_p(k.CreateFileW(os.path.join(use, "preso.txt"), 0x80000000, 0, None, 3, 0, None))
code, _ = run("zip", [os.path.join(use, "a.txt"), os.path.join(use, "preso.txt")])
try:
    ok = zipfile.ZipFile(os.path.join(use, "em uso.zip")).read("preso.txt") == b"b"
except Exception:
    ok = False
say(ok, f"um arquivo aberto por outro programa entra assim mesmo (saída {code})")
if ok:
    os.remove(os.path.join(use, "em uso.zip"))
k.LockFile(h, 0, 0, 100, 0)
code, _ = run("zip", [os.path.join(use, "a.txt"), os.path.join(use, "preso.txt")])
k.UnlockFile(h, 0, 0, 100, 0)
k.CloseHandle(h)
say(code != 0 and not os.path.exists(os.path.join(use, "em uso.zip")), f"um arquivo trancado: falha e não deixa um .zip pela metade (saída {code})")

d = os.path.join(base, "ruins")
os.makedirs(d)
good = open(out, "rb").read()
put(os.path.join(d, "lixo.zip"), b"isto nao e um zip" * 50)
code, _ = run("unzip", [os.path.join(d, "lixo.zip")])
say(code != 0 and sorted(os.listdir(d)) == ["lixo.zip"], f"não é um .zip: falha sem deixar pasta (saída {code})")
z = zipfile.ZipFile(os.path.join(d, "fora.zip"), "w")
z.writestr("../../escapou.txt", "x")
z.writestr("dentro.txt", "y")
z.close()
code, _ = run("unzip", [os.path.join(d, "fora.zip")])
say(not os.path.exists(os.path.join(base, "escapou.txt")) and not os.path.exists(os.path.join(os.path.dirname(base), "escapou.txt"))
    and os.path.exists(os.path.join(d, "fora", "dentro.txt")), f'caminho com "..": não sai da pasta (saída {code})')
seven = r"C:\Program Files\7-Zip\7z.exe"
if os.path.exists(seven):
    subprocess.run([seven, "a", "-psegredo", os.path.join(d, "senha.zip"), os.path.join(src, "normal.txt")], stdout=subprocess.DEVNULL)
    code, _ = run("unzip", [os.path.join(d, "senha.zip")])
    say(code != 0 and not os.path.exists(os.path.join(d, "senha")), f"com senha: falha sem deixar pasta (saída {code})")
    subprocess.run([seven, "a", os.path.join(d, "sete.7z"), src], stdout=subprocess.DEVNULL)
    code, sec = run("unzip", [os.path.join(d, "sete.7z")])
    r = tree(os.path.join(d, "origem"))
    r.pop("origem.zip", None)
    say(r == want, f".7z com nomes difíceis e uma pasta só dentro: saída {code}, {sec:.1f} s")

# 4. .tar.gz com uma pasta só dentro: sai a pasta, sem pasta dentro de pasta.
t = os.path.join(base, "tar")
os.makedirs(t)
with tarfile.open(os.path.join(t, "pacote.tar.gz"), "w:gz") as tf:
    tf.add(os.path.join(src, "Pasta é"), "Pasta é")
code, sec = run("unzip", [os.path.join(t, "pacote.tar.gz")])
say(tree(os.path.join(t, "Pasta é")) == tree(os.path.join(src, "Pasta é")), f".tar.gz: saída {code}, {sec:.1f} s")

log = os.path.join(os.environ["TEMP"], "lv-convert.log")
print("últimas linhas do log:")
for line in open(log, encoding="utf-8", errors="replace").read().splitlines()[-14:]:
    print("  " + line[:200])
shutil.rmtree(base, ignore_errors=True)
print("OK" if not bad else f"RUIM: {bad}")
sys.exit(bad != 0)
