"""Versões instaladas de cada mod, para voltar atrás num comando.

  python tools/versoes.py lista <id>          as versões guardadas (a atual marcada com *)
  python tools/versoes.py voltar <id>         reinstala a versão anterior (o código e a DLL guardados)
  python tools/versoes.py desligar <id>       desliga o mod no Windhawk (Disabled=1), sem apagar nada
  python tools/versoes.py ligar <id>          liga de novo
  python tools/versoes.py ultimos [horas]     os mods instalados nas últimas horas (padrão 24), mais novo primeiro

O install.sh chama "registrar" e "manter" sozinho. Tudo fica em C:\\ProgramData\\Windhawk\\lv-versoes:
<mod>\\historico.tsv (data, versão, DLL), <mod>\\<dll>.wh.cpp (o código daquela DLL) e instalados.tsv
(todas as instalações, voltas e desligamentos, de todos os mods; o vigia lê este). As 3 últimas DLLs de cada mod
não são apagadas. <id> pode ser com ou sem "local@".
"""
import datetime, os, shutil, sys, winreg

BASE = r'C:\ProgramData\Windhawk\lv-versoes'
MODS = r'C:\ProgramData\Windhawk\Engine\Mods'
SRC = r'C:\ProgramData\Windhawk\ModsSource'
KEY = r'SOFTWARE\Windhawk\Engine\Mods'
KEEP = 3


def mod_id(x):
    if x.startswith('local@'):
        return x
    # Um mod oficial (sem local@) que existe no Windhawk fica com o próprio nome.
    import winreg
    for name in ('local@' + x, x):
        try:
            winreg.CloseKey(winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, KEY + '\\' + name))
            return name
        except OSError:
            pass
    return 'local@' + x


def now():
    return datetime.datetime.now().strftime('%Y-%m-%d %H:%M:%S')


def reg_get(mid, name):
    try:
        with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, KEY + '\\' + mid) as k:
            return winreg.QueryValueEx(k, name)[0]
    except OSError:
        return None


def reg_set(mid, name, value):
    with winreg.CreateKeyEx(winreg.HKEY_LOCAL_MACHINE, KEY + '\\' + mid, 0, winreg.KEY_SET_VALUE) as k:
        if isinstance(value, int):
            winreg.SetValueEx(k, name, 0, winreg.REG_DWORD, value)
        else:
            winreg.SetValueEx(k, name, 0, winreg.REG_SZ, value)


def history(mid):
    p = os.path.join(BASE, mid, 'historico.tsv')
    if not os.path.exists(p):
        return []
    return [ln.rstrip('\n').split('\t') for ln in open(p, encoding='utf-8') if ln.count('\t') >= 2]


def log(what, mid, version, dll, extra=''):
    os.makedirs(BASE, exist_ok=True)
    with open(os.path.join(BASE, 'instalados.tsv'), 'a', encoding='utf-8') as f:
        f.write(f'{now()}\t{what}\t{mid}\t{version}\t{dll}\t{extra}\n')


def dll_exists(dll):
    return any(os.path.exists(os.path.join(MODS, s, dll)) for s in ('32', '64'))


def registrar(src, dll):
    """Depois de instalar: guarda o código desta DLL e a linha no histórico."""
    text = open(src, encoding='utf-8', errors='replace').read()
    mid = mod_id(next(ln.split()[2] for ln in text.splitlines() if ln.startswith('// @id')))
    version = next(ln.split()[2] for ln in text.splitlines() if ln.startswith('// @version'))
    d = os.path.join(BASE, mid)
    os.makedirs(d, exist_ok=True)
    shutil.copyfile(src, os.path.join(d, dll + '.wh.cpp'))
    prev = history(mid)
    with open(os.path.join(d, 'historico.tsv'), 'a', encoding='utf-8') as f:
        f.write(f'{now()}\t{version}\t{dll}\n')
    log('instalou', mid, version, dll, prev[-1][2] if prev else '')


def manter(mid):
    """As DLLs que não podem ser apagadas: as das 3 últimas instalações."""
    for row in history(mod_id(mid))[-KEEP:]:
        print(row[2])


def lista(mid):
    mid = mod_id(mid)
    cur = reg_get(mid, 'LibraryFileName')
    for t, v, dll in history(mid):
        mark = '*' if dll == cur else ' '
        ok = '' if dll_exists(dll) else '  (DLL apagada)'
        print(f'{mark} {t}  {v:24} {dll}{ok}')


def voltar(mid):
    mid = mod_id(mid)
    cur = reg_get(mid, 'LibraryFileName')
    rows = [r for r in history(mid) if dll_exists(r[2])]
    idx = next((i for i, r in enumerate(rows) if r[2] == cur), len(rows))
    older = rows[:idx]
    if not older:
        print(f'{mid}: não há versão anterior guardada com a DLL ainda no disco')
        return 1
    t, version, dll = older[-1]
    code = os.path.join(BASE, mid, dll + '.wh.cpp')
    if os.path.exists(code):
        shutil.copyfile(code, os.path.join(SRC, mid + '.wh.cpp'))
    reg_set(mid, 'Version', version)
    reg_set(mid, 'LibraryFileName', dll)  # por último: o Windhawk recarrega o mod com a DLL nova
    log('voltou', mid, version, dll, cur or '')
    print(f'{mid}: voltou para {version} ({dll}); o repositório continua com a versão nova')
    return 0


def desligar(mid, on=False, why=''):
    mid = mod_id(mid)
    reg_set(mid, 'Disabled', 0 if on else 1)
    log('ligou' if on else 'desligou', mid, reg_get(mid, 'Version') or '', reg_get(mid, 'LibraryFileName') or '', why)
    print(f'{mid}: {"ligado" if on else "desligado"}')
    return 0


def ultimos(hours=24.0):
    p = os.path.join(BASE, 'instalados.tsv')
    if not os.path.exists(p):
        return []
    lim = (datetime.datetime.now() - datetime.timedelta(hours=hours)).strftime('%Y-%m-%d %H:%M:%S')
    rows = [ln.rstrip('\n').split('\t') for ln in open(p, encoding='utf-8')]
    rows = [r for r in rows if len(r) >= 5 and r[0] >= lim and r[1] == 'instalou']
    return list(reversed(rows))


STAGE = os.path.join(BASE, 'lv-stage')


def pe_timestamp(path):
    import struct
    d = open(path, 'rb').read(4096)
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    return struct.unpack_from('<I', d, pe + 8)[0], struct.unpack_from('<Q', d, pe + 24 + 24)[0]


def guardar_stage(dll, mapfile):
    """build-converter.sh: guarda o lv-stage.dll e o mapa pela data do PE (a que o evento de queda informa)."""
    import glob as _g
    ts, _ = pe_timestamp(dll)
    os.makedirs(STAGE, exist_ok=True)
    shutil.copyfile(dll, os.path.join(STAGE, f'{ts:08x}.dll'))
    shutil.copyfile(mapfile, os.path.join(STAGE, f'{ts:08x}.map'))
    for old in sorted(_g.glob(os.path.join(STAGE, '*.map')), key=os.path.getmtime)[:-10]:  # os 10 últimos
        for ext in ('.map', '.dll'):
            p = old[:-4] + ext
            if os.path.exists(p):
                os.remove(p)
    print(f'lv-stage guardado: {ts:08x}')


def stage_func(ts, off):
    """A função do lv-stage num endereço (data do PE e deslocamento, como no evento 1000)."""
    ts = f'{int(str(ts), 16):08x}'  # o evento 1000 dá os dois em hexadecimal
    mp, dl = os.path.join(STAGE, ts + '.map'), os.path.join(STAGE, ts + '.dll')
    if not os.path.exists(mp):
        return None
    rva = int(str(off), 16)
    best = None
    for ln in open(mp, encoding='utf-8', errors='replace'):
        # mapa do lld: "endereço tamanho alinhamento  símbolo"; endereços já relativos (RVA);
        # as linhas de símbolo têm alinhamento 0, e o nome pode ter espaços.
        parts = ln.split(None, 3)
        if len(parts) < 4 or parts[2] != '0' or not all(c in '0123456789abcdefABCDEF' for c in parts[0]):
            continue
        a = int(parts[0], 16)
        if a <= rva and (best is None or a >= best[0]):
            best = (a, parts[3].strip().split('(')[0])
    return f'{best[1]}+0x{rva - best[0]:x}' if best else None


def main(argv):
    if not argv or argv[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    cmd = argv[0]
    if cmd == 'registrar':
        registrar(argv[1], argv[2])
    elif cmd == 'guardar-stage':
        guardar_stage(argv[1], argv[2])
    elif cmd == 'funcao-stage':
        print(stage_func(argv[1], argv[2]) or 'sem o mapa desse build')
    elif cmd == 'manter':
        manter(argv[1])
    elif cmd == 'lista':
        lista(argv[1])
    elif cmd == 'voltar':
        return voltar(argv[1])
    elif cmd == 'desligar':
        return desligar(argv[1])
    elif cmd == 'ligar':
        return desligar(argv[1], on=True)
    elif cmd == 'ultimos':
        for r in ultimos(float(argv[1]) if len(argv) > 1 else 24):
            print('\t'.join(r[:4]))
    else:
        print(__doc__)
        return 1
    return 0


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
