"""Grava a tela inteira por 5 s com uma página que se mexe sem parar e conta os quadros do vídeo (Captura lv instalada).

  python tools/test/ritmo_video.py      PC livre. Bom: perto dos quadros por segundo da configuração (60) e nenhum buraco > 50 ms
"""
import os, shutil, subprocess, sys, tempfile, time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import captura as c
import gravacao as g
import tela

u = c.u
tela.acordar(), tela.livre()
os.makedirs(c.OUT, exist_ok=True)
folder = tempfile.mkdtemp(prefix='lv-ritmo')
open(folder + '\\p.html', 'w').write('<title>LV ritmo</title><style>body{background:#111}div{width:200px;height:200px;background:#48f;animation:a 1s linear infinite alternate}@keyframes a{to{transform:translateX(700px)}}</style><div></div>')
edge = subprocess.Popen([os.path.expandvars(r'%ProgramFiles(x86)%\Microsoft\Edge\Application\msedge.exe'), f'--user-data-dir={folder}\\perfil', '--no-first-run',
                         '--do-not-de-elevate', '--app=file:///' + (folder + '\\p.html').replace('\\', '/'), '--window-size=1000,700'])
kept, old = c.clip_save(), g.files()
try:
    h = c.wait(lambda: u.FindWindowW(None, 'LV ritmo'), 15)
    time.sleep(1.5)
    u.SetWindowPos(h, c.w.HWND(-1), 300, 150, 1000, 700, 0x10)
    time.sleep(.5)
    c.bar()
    g.click(1)
    s, sw = u.GetDpiForSystem() / 96, u.GetSystemMetrics(0)
    u.SetCursorPos(round(sw / 2 + (-278 + 6 + 6 * 38 + 13 + 18) * s), round(46 * s))
    time.sleep(.15)
    u.mouse_event(2, 0, 0, 0, 0), u.mouse_event(4, 0, 0, 0, 0)
    time.sleep(5.5)
    u.PostMessageW(u.FindWindowW('CaptureBarLv', None), 0x8000 + 0x801, 0, 0)
    new = c.wait(lambda: g.files() - old, 10)
    time.sleep(2)
    path = os.path.join(c.OUT, 'ritmo.mp4')
    shutil.move(next(iter(new)), path)
    out = subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'v', '-show_entries', 'packet=pts_time', '-of', 'csv=p=0', path], capture_output=True, text=True).stdout
    t = sorted(float(x.strip(',')) for x in out.split() if x.strip(','))
    gaps = sorted(b - a for a, b in zip(t[5:], t[6:-1]))
    fps = (len(gaps)) / sum(gaps)
    c.check(fps > 55 and gaps[-1] < .05, f'{len(t)} quadros, {fps:.1f} por segundo, maior buraco {gaps[-1] * 1000:.0f} ms')
finally:
    subprocess.run(['taskkill', '/PID', str(edge.pid), '/T', '/F'], capture_output=True)
    c.clip_put(kept)
    time.sleep(.8)
    shutil.rmtree(folder, ignore_errors=True)
sys.exit(c.bad)
