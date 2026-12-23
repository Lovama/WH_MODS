"""Renomear com um arquivo preso no meio de uma troca de nomes: ninguém pode ficar com o nome provisório (~lv-...).
Numera a pasta a partir do 2 ("foto 01" vira o nome da "foto 02", e assim por diante: duas fases), com a "foto 04" aberta por
outro programa, e fecha o aviso do Windows com Esc. Depois, sem nada preso, confere a troca.

    python tools/test/renomear.py        toma o primeiro plano (LV_STAGE=<lv-stage.dll> testa uma DLL não instalada)
"""
import ctypes
import os
import shutil
import subprocess
import sys
import tempfile
import time
from ctypes import wintypes as w

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tela

sys.stdout.reconfigure(encoding="utf-8")
tela.livre()
HOST = os.path.join(os.path.dirname(os.path.abspath(__file__)), "bin", "stagehost.exe")
LOG = os.path.join(os.environ["TEMP"], "lv-convert.log")
u, k = ctypes.WinDLL("user32"), ctypes.WinDLL("kernel32")
k.CreateFileW.restype = w.HANDLE
PROC = ctypes.WINFUNCTYPE(w.BOOL, w.HWND, w.LPARAM)


def windows(pid):
    out = []

    def each(h, _):
        p = w.DWORD()
        u.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value == pid and u.IsWindowVisible(h):
            b = ctypes.create_unicode_buffer(256)
            u.GetClassNameW(h, b, 256)
            out.append((h, b.value))
        return True
    u.EnumWindows(PROC(each), 0)
    return out


def rename(folder, hold=None):
    files = [os.path.join(folder, n) for n in os.listdir(folder)]
    lst = os.path.join(tempfile.gettempdir(), "lv-renomear.txt")
    with open(lst, "w", encoding="utf-16") as f:
        f.write("\n".join(files))
    p = subprocess.Popen([HOST, f"rename @{lst}", "fg"], stdout=subprocess.DEVNULL)
    card = None
    for _ in range(100):
        card = next((h for h, c in windows(p.pid) if c == "LvConvertTool"), None)
        if card:
            break
        time.sleep(.05)
    time.sleep(1.2)
    h = None
    if hold:
        h = w.HANDLE(k.CreateFileW(os.path.join(folder, hold), 0x80000000, 1, None, 3, 0, None))
    for msg, v in ((0x100, 9), (0x102, ord("2")), (0x100, 13)):  # Tab, "2", Enter
        u.PostMessageW(card, msg, v, 0)
        time.sleep(.15)
    end = time.time() + 12
    seen = set()
    while time.time() < end and p.poll() is None:
        for other, c in windows(p.pid):
            if c in ("OperationStatusWindow", "#32770"):
                seen.add(c)
                u.PostMessageW(other, 0x100, 27, 0)
                u.PostMessageW(other, 0x10, 0, 0)
        time.sleep(.3)
        if time.time() > end - 9 and not seen:
            break
    time.sleep(.5)
    if h:
        k.CloseHandle(h)
    u.PostMessageW(card, 0x100, 27, 0)
    try:
        p.wait(6)
    except subprocess.TimeoutExpired:
        p.kill()
    return seen


bad = 0
base = tempfile.mkdtemp(prefix="lv-renomear-")
for hold in ("foto 04.txt", None):
    d = os.path.join(base, "preso" if hold else "livre")
    os.makedirs(d)
    for i in range(1, 7):
        with open(os.path.join(d, f"foto {i:02d}.txt"), "w") as f:
            f.write(str(i))
    seen = rename(d, hold)
    now = {n: open(os.path.join(d, n)).read() for n in sorted(os.listdir(d))}
    temp = [n for n in now if n.startswith("~lv-")]
    ok = len(now) == 6 and not temp and (hold is not None or not any(v == "1" and "01" in n for n, v in now.items()))
    bad += not ok
    print(("OK   " if ok else "RUIM ") + (f"com {hold} preso" if hold else "nada preso") + f": {now} (avisos do Windows: {sorted(seen)})")
shutil.rmtree(base, ignore_errors=True)
sys.exit(bad != 0)
