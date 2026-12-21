"""Retrato das configurações dos mods (o que vive só no registro, fora do repositório).

  python tools/config.py retrato           grava um retrato se algo mudou desde o último (o vigia faz isso sozinho)
  python tools/config.py mudou [dias]      o que mudou nos últimos dias (padrão 7), retrato a retrato
  python tools/config.py ver <mod>         as configurações atuais de um mod
  python tools/config.py restaurar <retrato.json> <mod> [nome]
                                           volta as configurações de um mod (ou só uma) para as do retrato;
                                           antes grava um retrato do estado atual, então dá para desfazer

Retratos em %LOCALAPPDATA%\\lv-config\\<data>.json (só no PC, nunca no GitHub): para cada mod, os oficiais também,
os valores Disabled, Version, LibraryFileName e todas as Settings. Valores que parecem segredo (chave de API,
token, senha) não são gravados, só a indicação de que existem.
"""
import datetime, glob, json, os, re, sys, winreg

DIR = os.path.join(os.environ.get('LOCALAPPDATA', '.'), 'lv-config')
KEY = r'SOFTWARE\Windhawk\Engine\Mods'
SECRET = re.compile(r'(?i)api.?key|token|secret|senha|password|apikey')
TOP = ('Disabled', 'Version', 'LibraryFileName')


def read_key(path):
    out = {}
    try:
        with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, path) as k:
            i = 0
            while True:
                try:
                    name, value, typ = winreg.EnumValue(k, i)
                except OSError:
                    break
                i += 1
                out[name] = '(segredo, não gravado)' if SECRET.search(name) else value
    except OSError:
        pass
    return out


def current():
    mods = {}
    with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, KEY) as k:
        i = 0
        while True:
            try:
                mid = winreg.EnumKey(k, i)
            except OSError:
                break
            i += 1
            top = read_key(KEY + '\\' + mid)
            mods[mid] = {n: top.get(n) for n in TOP}
            mods[mid]['Settings'] = read_key(KEY + '\\' + mid + '\\Settings')
    return mods


def snapshots():
    return sorted(glob.glob(os.path.join(DIR, '*.json')))


def load(p):
    return json.load(open(p, encoding='utf-8'))


def retrato(quiet=False):
    os.makedirs(DIR, exist_ok=True)
    now = current()
    snaps = snapshots()
    if snaps and load(snaps[-1]) == now:
        if not quiet:
            print('nada mudou desde', os.path.basename(snaps[-1]))
        return None
    p = os.path.join(DIR, datetime.datetime.now().strftime('%Y-%m-%d_%H%M%S') + '.json')
    json.dump(now, open(p, 'w', encoding='utf-8'), ensure_ascii=False, indent=1, sort_keys=True)
    if not quiet:
        print('retrato:', p)
    return p


def diff(a, b):
    out = []
    if all(mid.startswith('local@') for mid in a):  # Um retrato de antes de 21/12: ainda sem os oficiais.
        b = {mid: v for mid, v in b.items() if mid.startswith('local@')}
    for mid in sorted(set(a) | set(b)):
        x, y = a.get(mid), b.get(mid)
        short = mid.replace('local@', '')
        if x is None:
            out.append(f'{short}: mod novo ({y.get("Version")})'); continue
        if y is None:
            out.append(f'{short}: removido'); continue
        for n in TOP:
            if x.get(n) != y.get(n) and n != 'LibraryFileName':
                out.append(f'{short}: {n} {x.get(n)} → {y.get(n)}')
        sx, sy = x.get('Settings', {}), y.get('Settings', {})
        for n in sorted(set(sx) | set(sy)):
            if sx.get(n) != sy.get(n):
                out.append(f'{short}: {n} {sx.get(n, "(não havia)")} → {sy.get(n, "(removida)")}')
    return out


def mudou(days=7):
    lim = (datetime.datetime.now() - datetime.timedelta(days=days)).strftime('%Y-%m-%d_%H%M%S')
    snaps = snapshots()
    rows = []
    for prev, cur in zip(snaps, snaps[1:]):
        if os.path.basename(cur) >= lim:
            for d in diff(load(prev), load(cur)):
                rows.append(f'{os.path.basename(cur)[:16].replace("_", " ")}  {d}')
    return rows


def restaurar(path, mid, name=None):
    mid = mid if mid.startswith('local@') else 'local@' + mid
    snap = load(path)
    if mid not in snap:
        print('o retrato não tem', mid); return 1
    retrato(quiet=True)  # o estado atual fica guardado: dá para desfazer
    wanted = snap[mid].get('Settings', {})
    with winreg.CreateKeyEx(winreg.HKEY_LOCAL_MACHINE, KEY + '\\' + mid + '\\Settings', 0,
                            winreg.KEY_SET_VALUE | winreg.KEY_QUERY_VALUE) as k:
        for n, v in wanted.items():
            if (name and n != name) or v == '(segredo, não gravado)':
                continue
            winreg.SetValueEx(k, n, 0, winreg.REG_DWORD if isinstance(v, int) else winreg.REG_SZ, v)
            print(f'{n} = {v}')
    return 0


def main(argv):
    if not argv or argv[0] in ('-h', '--help'):
        print(__doc__); return 0
    if argv[0] == 'retrato':
        retrato(); return 0
    if argv[0] == 'mudou':
        rows = mudou(float(argv[1]) if len(argv) > 1 else 7)
        print('\n'.join(rows) if rows else 'nada mudou'); return 0
    if argv[0] == 'ver':
        mid = argv[1] if argv[1].startswith('local@') else 'local@' + argv[1]
        print(json.dumps(current().get(mid), ensure_ascii=False, indent=1)); return 0
    if argv[0] == 'restaurar':
        return restaurar(argv[1], argv[2], argv[3] if len(argv) > 3 else None)
    print(__doc__); return 1


if __name__ == '__main__':
    if sys.stdout:
        sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
