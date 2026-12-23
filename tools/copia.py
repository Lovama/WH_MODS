"""Cópia de tudo o que é dos mods para outro disco, com um restaurar que funciona num Windows limpo.

  python tools/copia.py              faz uma cópia se algo mudou desde a última
  python tools/copia.py --forcar     faz mesmo sem mudança
  python tools/copia.py --estado     onde está, quando foi a última e se o arquivo está inteiro

O vigia chama isto uma vez por dia. Vai para "<outro disco>:\\Backup WH_MODS" (a pasta é procurada em todos os discos; se
não existir, nasce no E:). Nunca no disco do Windows. Ficam as 10 cópias mais novas.
Entra: mods instalados (código e DLL em uso), todas as configurações do Windhawk, conversor, fundo e Leitor, as preferências
deles, as fotos e sons que as configurações citam, o repositório inteiro (com o que falta no GitHub) e backups/.
Não entra: valores com nome de segredo (chave, token, senha), o histórico da Área de transferência, versões velhas de DLL.
Restaurar: Restaurar.cmd, ao lado das cópias (tools/copia/).
"""
import ctypes
import datetime
import glob
import hashlib
import json
import os
import re
import shutil
import string
import subprocess
import sys
import tempfile
import time
import winreg
import zipfile
from ctypes import wintypes

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
NAME = 'Backup WH_MODS'
KEEP = 10
WH = r'C:\ProgramData\Windhawk'
LOCAL = os.environ['LOCALAPPDATA']
HOME = os.environ['USERPROFILE']
NOWIN = 0x08000000
SECRET = re.compile(r'(?i)api.?key|token|secret|segredo|senha|password')
MEDIA = re.compile(r'(?i)\.(jpe?g|png|bmp|webp|gif|ico|svg|wav|mp3|m4a|ogg|flac|cur|ani|ttf|otf)$')
HKLM, HKCU = winreg.HKEY_LOCAL_MACHINE, winreg.HKEY_CURRENT_USER


def disk_of(letter):
    """O número do disco físico de uma letra (None: não há, ou é de rede)."""
    k = ctypes.WinDLL('kernel32')
    k.CreateFileW.restype = wintypes.HANDLE
    h = wintypes.HANDLE(k.CreateFileW(f'\\\\.\\{letter}:', 0, 3, None, 3, 0, None))
    if h.value == wintypes.HANDLE(-1).value:
        return None
    out, n = (wintypes.DWORD * 3)(), wintypes.DWORD()
    ok = k.DeviceIoControl(h, 0x2D1080, None, 0, out, 12, ctypes.byref(n), None)  # IOCTL_STORAGE_GET_DEVICE_NUMBER
    k.CloseHandle(h)
    return out[1] if ok else None


def destination():
    system = disk_of(os.environ.get('SystemDrive', 'C:')[0])
    others = [x for x in string.ascii_uppercase if (d := disk_of(x)) is not None and d != system]
    for x in others:
        if os.path.isdir(f'{x}:\\{NAME}'):
            return f'{x}:\\{NAME}'
    return f'E:\\{NAME}' if 'E' in others else None


def copies(dest):
    return sorted(glob.glob(os.path.join(glob.escape(dest), 'wh-mods-20??-??-??_??????.zip')))


# ---------------------------------------------------------------- registro

def reg_text(root, path, skip=()):
    """Uma chave inteira no formato .reg, sem segredos e sem as subchaves de `skip`."""
    try:
        k = winreg.OpenKey(root, path)
    except OSError:
        return ''
    q = lambda s: s.replace('\\', '\\\\').replace('"', '\\"')
    out = [f"[{'HKEY_LOCAL_MACHINE' if root == HKLM else 'HKEY_CURRENT_USER'}\\{path}]"]
    with k:
        keys, count, _ = winreg.QueryInfoKey(k)
        for i in range(count):
            name, value, kind = winreg.EnumValue(k, i)
            if SECRET.search(name) and value:
                continue
            left = f'"{q(name)}"=' if name else '@='
            if kind == winreg.REG_SZ:
                out.append(f'{left}"{q(value)}"')
            elif kind == winreg.REG_DWORD:
                out.append(f'{left}dword:{value:08x}')
            else:
                raw = value
                if kind == winreg.REG_EXPAND_SZ:
                    raw = (value + '\0').encode('utf-16-le')
                elif kind == winreg.REG_MULTI_SZ:
                    raw = (''.join(x + '\0' for x in value) + '\0').encode('utf-16-le')
                elif kind == winreg.REG_QWORD:
                    raw = value.to_bytes(8, 'little')
                out.append(f'{left}hex({kind:x}):' + ','.join(f'{b:02x}' for b in raw or b''))
        subs = [winreg.EnumKey(k, i) for i in range(keys)]
    text = '\r\n'.join(out) + '\r\n\r\n'
    return text + ''.join(reg_text(root, path + '\\' + s, skip) for s in subs if s not in skip)


def strings(root, path):
    try:
        k = winreg.OpenKey(root, path)
    except OSError:
        return
    with k:
        keys, count, _ = winreg.QueryInfoKey(k)
        for i in range(count):
            value = winreg.EnumValue(k, i)[1]
            if isinstance(value, str):
                yield value
        for i in range(keys):
            yield from strings(root, path + '\\' + winreg.EnumKey(k, i))


# ---------------------------------------------------------------- o que entra

def git(*args):
    return subprocess.run(['git', '-C', ROOT, *args], capture_output=True, creationflags=NOWIN, check=True).stdout


def tree(base):
    for d, _, names in os.walk(base):
        for n in names:
            yield os.path.join(d, n)


def leaks(path):
    """Um arquivo de backups/ com um segredo preenchido fica de fora."""
    raw = open(path, 'rb').read()
    text = raw.decode('utf-16' if raw[:2] == b'\xff\xfe' else 'utf-8', 'ignore')
    return any(SECRET.search(m[1]) and 'não gravado' not in m[2]
               for m in re.finditer(r'"([^"\n]{1,120})"\s*[=:]\s*"([^"\n]+)"', text))


def files():
    """{nome no zip: arquivo}. A primeira pasta diz para onde volta: Windhawk, Local, Perfil ou Repo."""
    out = {}
    def add(prefix, base, paths):
        for p in paths:
            out[prefix + '/' + os.path.relpath(p, base).replace('\\', '/')] = p

    in_use = set()
    with winreg.OpenKey(HKLM, r'SOFTWARE\Windhawk\Engine\Mods') as k:
        for i in range(winreg.QueryInfoKey(k)[0]):
            with winreg.OpenKey(k, winreg.EnumKey(k, i)) as m:
                try:
                    in_use.add(winreg.QueryValueEx(m, 'LibraryFileName')[0].lower())
                except OSError:
                    pass
    dlls = [p for p in tree(WH + r'\Engine\Mods') if os.path.basename(p).lower() in in_use
            or (not re.search(r'_\d+\.dll$', p) and '_temp' not in p)]
    add('Windhawk', WH, dlls)
    add('Windhawk', WH, tree(WH + r'\ModsSource'))
    add('Windhawk', WH, tree(WH + r'\Engine\ModsWritable\mod-storage'))
    add('Windhawk', WH, [WH + r'\userprofile.json'])
    for d in (r'Programs\lv-convert', r'Programs\lv-fundo', r'Programs\lv-leitor', 'lv-pastas', 'lv-config'):
        add('Local', LOCAL, (p for p in tree(os.path.join(LOCAL, d)) if '.old.' not in p))
    add('Local', LOCAL, [os.path.join(LOCAL, r'lv-leitor\config.json')])
    cited = {s.strip('"') for r, p in ((HKLM, r'SOFTWARE\Windhawk\Engine\Mods'), (HKCU, r'Software\Lovama')) for s in strings(r, p)}
    add('Perfil', HOME, (s for s in cited if MEDIA.search(s) and s.lower().startswith(HOME.lower() + '\\')
                         and os.path.isfile(s) and os.path.getsize(s) < 100e6))
    loose = git('ls-files', '-mo', '--exclude-standard', '-z').decode('utf-8').split('\0')
    add('Repo', ROOT, (os.path.join(ROOT, f) for f in loose if f and not f.startswith('.claude/worktrees')))
    add('Repo', ROOT, (p for p in tree(os.path.join(ROOT, 'backups')) if not leaks(p)))
    return {k: v for k, v in out.items() if os.path.isfile(v)}


def installed_version():
    ini = open(r'C:\Program Files\Windhawk\windhawk.ini', 'rb').read().decode('utf-16', 'ignore')
    m = re.search(r'EnginePath=Engine\\([\d.]+)', ini)
    return m[1] if m else ''


# ---------------------------------------------------------------- a cópia

def sha(path):
    with open(path, 'rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def helpers(dest):
    """O Restaurar fica ao lado das cópias, sempre o do repositório."""
    for n in ('Restaurar.cmd', 'Restaurar.ps1', 'LEIA-ME.txt'):
        a, b = os.path.join(HERE, 'copia', n), os.path.join(dest, n)
        if not os.path.exists(b) or open(a, 'rb').read() != open(b, 'rb').read():
            shutil.copyfile(a, b)


def make(force=False):
    dest = destination()
    if not dest:
        raise RuntimeError('nenhum outro disco para a cópia (o E: não apareceu)')
    os.makedirs(dest, exist_ok=True)
    helpers(dest)
    regs = {
        'registro/windhawk.reg': [(HKLM, r'SOFTWARE\Windhawk\Settings', ()), (HKLM, r'SOFTWARE\Windhawk\Engine\Settings', ()),
                                  (HKLM, r'SOFTWARE\Windhawk\Engine\Mods', ())],
        'registro/guardado.reg': [(HKLM, r'SOFTWARE\Windhawk\Engine\ModsWritable', ('SymbolCache',))],
        'registro/lovama.reg': [(HKCU, r'Software\Lovama', ('Leitor',))],
    }
    text = {n: ''.join(reg_text(*x) for x in parts) for n, parts in regs.items()}
    inside = files()
    # Mudou algo? O que os mods gravam sozinhos (guardado, mod-storage) não conta.
    seal = hashlib.sha256()
    for n in sorted(inside):
        if 'mod-storage' not in n and 'userprofile' not in n:
            s = os.stat(inside[n])
            seal.update(f'{n}|{s.st_size}|{s.st_mtime_ns}\n'.encode())
    seal.update((text['registro/windhawk.reg'] + text['registro/lovama.reg']).encode('utf-8', 'surrogatepass'))
    seal.update(git('for-each-ref'))
    seal = seal.hexdigest()
    old = copies(dest)
    if old and not force:
        with zipfile.ZipFile(old[-1]) as z:
            if json.loads(z.read('copia.json'))['selo'] == seal:
                return None

    path = os.path.join(dest, datetime.datetime.now().strftime('wh-mods-%Y-%m-%d_%H%M%S.zip'))
    tmp = tempfile.mkdtemp(prefix='lv-copia-')
    try:
        bundle = os.path.join(tmp, 'repo.bundle')
        git('bundle', 'create', bundle, '--all')
        inside['repo.bundle'] = bundle
        for n, t in text.items():
            p = os.path.join(tmp, os.path.basename(n))
            with open(p, 'w', encoding='utf-16', newline='') as f:
                f.write('Windows Registry Editor Version 5.00\r\n\r\n' + t)
            inside[n] = p
        sums = []
        with zipfile.ZipFile(path + '.tmp', 'w', zipfile.ZIP_DEFLATED, compresslevel=6) as z:
            for n in sorted(inside):
                sums.append(f'{sha(inside[n])}\t{n}')
                z.write(inside[n], n)
            z.writestr('conferir.tsv', '\n'.join(sums))
            cfg = {n: git('config', '--get', n).decode('utf-8').strip() for n in ('user.name', 'user.email', 'remote.origin.url')}
            z.writestr('copia.json', json.dumps({
                'selo': seal, 'data': datetime.datetime.now().isoformat(timespec='seconds'), 'perfil': HOME,
                'repo': os.path.relpath(ROOT, HOME), 'windhawk': installed_version(),
                'python': f'{sys.version_info.major}.{sys.version_info.minor}', 'git': cfg}, ensure_ascii=False, indent=1))
        bad = check(path + '.tmp')
        if bad:
            raise RuntimeError('a cópia não conferiu: ' + bad)
        for wait in (.5, 1, 2, 4, 8, 0):  # O antivírus pode segurar o arquivo novo por um instante.
            try:
                os.replace(path + '.tmp', path)
                break
            except PermissionError:
                if not wait:
                    raise
                time.sleep(wait)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    for p in glob.glob(os.path.join(glob.escape(dest), 'wh-mods-*.zip.tmp')):  # Restos de uma cópia que falhou.
        try:
            os.remove(p)
        except OSError:
            pass
    for p in copies(dest)[:-KEEP]:
        os.remove(p)
    return path


def check(path):
    """Lê a cópia inteira de volta e compara cada arquivo. '' = inteira."""
    with zipfile.ZipFile(path) as z:
        for line in z.read('conferir.tsv').decode('utf-8').split('\n'):
            want, name = line.split('\t')
            with z.open(name) as f:
                if hashlib.file_digest(f, 'sha256').hexdigest() != want:
                    return name
    return ''


STAMP = os.path.join(LOCAL, 'lv-copia.txt')  # A última vez que o vigia conferiu: "data<TAB>resultado".


def daily():
    """Para o vigia: no máximo uma vez a cada 20 h (depois de um erro, tenta de novo em 3 h)."""
    try:
        when, result = open(STAMP, encoding='utf-8').read().split('\t', 1)
        hours = (datetime.datetime.now() - datetime.datetime.fromisoformat(when)).total_seconds() / 3600
        if 0 <= hours < (3 if result.startswith('ERRO') else 20):
            return
    except (OSError, ValueError):
        pass
    run()


def run(force=False):
    try:
        path = make(force)
        result = f'cópia nova: {path}' if path else 'nada mudou desde a última cópia'
    except Exception as e:  # noqa: BLE001
        result = f'ERRO: {e}'
    with open(STAMP, 'w', encoding='utf-8') as f:
        f.write(datetime.datetime.now().isoformat(timespec='seconds') + '\t' + result)
    return result


def summary():
    """Uma linha para o saude.py."""
    try:
        when, result = open(STAMP, encoding='utf-8').read().split('\t', 1)
    except (OSError, ValueError):
        return 'Cópia de segurança: NUNCA FEITA (python tools/copia.py)'
    days = (datetime.datetime.now() - datetime.datetime.fromisoformat(when)).days
    if result.startswith('ERRO') or days > 3:
        return f'Cópia de segurança: PROBLEMA, conferida há {days} dia(s): {result}'
    return f'Cópia de segurança: em dia (conferida há {days} dia(s))'


def main(argv):
    if '-h' in argv or '--help' in argv:
        print(__doc__)
        return 0
    if '--estado' in argv:
        print(summary())
        dest = destination()
        all_ = copies(dest) if dest else []
        for p in all_:
            print(f'  {p}  {os.path.getsize(p) / 1e6:.0f} MB')
        if all_:
            bad = check(all_[-1])
            print('a mais nova: ' + ('RUIM em ' + bad if bad else 'inteira'))
        return 0
    result = run('--forcar' in argv)
    print(result)
    return 1 if result.startswith('ERRO') else 0


if __name__ == '__main__':
    if sys.stdout:
        sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
