"""Vigia: rede de segurança contra laços de quedas do Explorer, e amostras de memória para achar vazamentos.

Roda sozinho pela tarefa agendada "lv-vigia" (tools/vigia.py --instalar cria a tarefa), sem janela:
a cada queda de programa (evento 1000), no logon e a cada 30 min.

Cada vez:
  1. guarda um retrato das configurações se mudaram (tools/config.py) e uma amostra do Explorer (memória, alças, objetos GDI/USER) em %LOCALAPPDATA%\\lv-saude.csv
     (python tools/saude.py mostra a tendência: um vazamento aparece como subida constante);
  Uma vez por dia, também uma cópia de tudo para outro disco (tools/copia.py).
  2. se o Explorer caiu 2+ vezes nos últimos 3 min (um laço), escolhe um suspeito:
       a) um mod (local@...) na pilha do dump mais novo, ignorando ganchos que só repassam (PASSA);
       b) senão, um mod instalado há menos de 30 min (tools/versoes.py): "instalei e quebrou";
     e volta esse mod para a versão anterior (ou o desliga, se não houver anterior). Age no máximo uma vez
     a cada 10 min, e avisa com uma notificação. Sem suspeito, só registra. Durante um teste meu que troca DLLs
     (TESTE, que o tools/test/ilha.py mexe), também só registra.
Tudo o que faz vai para C:\\ProgramData\\Windhawk\\lv-versoes\\vigia.log.

  python tools/vigia.py              uma rodada (o que a tarefa faz)
  python tools/vigia.py --instalar   cria/atualiza a tarefa agendada (pede shell elevado)
  python tools/vigia.py --remover    remove a tarefa
  python tools/vigia.py --teste      mostra o que faria agora, sem agir
"""
import ctypes, datetime, glob, os, re, struct, subprocess, sys
from ctypes import wintypes

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import versoes  # noqa: E402

LOG = os.path.join(versoes.BASE, 'vigia.log')
CSV = os.path.join(os.environ.get('LOCALAPPDATA', r'C:\Users\Public'), 'lv-saude.csv')
DUMPS = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'CrashDumps')
TASK = 'lv-vigia'
WINDOW_S, LOOP_N, COOLDOWN_MIN, RECENT_MIN = 180, 2, 10, 30
# Ganchos que aparecem em toda pilha porque só repassam a chamada (não são culpados por estar ali).
PASSA = {'HookedRealDefWindowProcWorker', 'SetTimer_Hook'}
# O dumpstack varre a pilha inteira e acha também restos de chamadas antigas, mais fundo: só os primeiros contam
# (21/12: um gancho de passagem na 70ª posição fez o vigia voltar o Taskbar Autohide, que não tinha nada com a queda).
PERTO = 45
TESTE = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-teste-em-curso')
NOWIN = 0x08000000  # CREATE_NO_WINDOW


def now():
    return datetime.datetime.now()


def log(msg):
    os.makedirs(versoes.BASE, exist_ok=True)
    with open(LOG, 'a', encoding='utf-8') as f:
        f.write(f'{now():%Y-%m-%d %H:%M:%S} {msg}\n')


# ---------------------------------------------------------------- amostra (vazamentos)

def shell_pid():
    u = ctypes.windll.user32
    h = u.GetShellWindow()
    pid = wintypes.DWORD()
    if h:
        u.GetWindowThreadProcessId(h, ctypes.byref(pid))
    return pid.value


class PMC(ctypes.Structure):
    _fields_ = [('cb', wintypes.DWORD), ('PageFaultCount', wintypes.DWORD)] + \
               [(n, ctypes.c_size_t) for n in ('PeakWorkingSetSize', 'WorkingSetSize', 'QuotaPeakPagedPoolUsage',
                                               'QuotaPagedPoolUsage', 'QuotaPeakNonPagedPoolUsage',
                                               'QuotaNonPagedPoolUsage', 'PagefileUsage', 'PeakPagefileUsage',
                                               'PrivateUsage')]


def sample():
    pid = shell_pid()
    if not pid:
        return None
    k = ctypes.windll.kernel32
    h = k.OpenProcess(0x1000 | 0x0010, False, pid)  # QUERY_LIMITED_INFORMATION | VM_READ
    if not h:
        return None
    try:
        pmc = PMC(); pmc.cb = ctypes.sizeof(PMC)
        ctypes.windll.psapi.GetProcessMemoryInfo(h, ctypes.byref(pmc), pmc.cb)
        handles = wintypes.DWORD()
        k.GetProcessHandleCount(h, ctypes.byref(handles))
        gdi = ctypes.windll.user32.GetGuiResources(h, 0)
        user = ctypes.windll.user32.GetGuiResources(h, 1)
        ft = [wintypes.FILETIME() for _ in range(4)]
        k.GetProcessTimes(h, *[ctypes.byref(x) for x in ft])
        start = (ft[0].dwHighDateTime << 32 | ft[0].dwLowDateTime) / 1e7 - 11644473600
        return dict(pid=pid, inicio=datetime.datetime.fromtimestamp(start).strftime('%Y-%m-%d %H:%M:%S'),
                    privada_mb=round(pmc.PrivateUsage / 2**20, 1), ws_mb=round(pmc.WorkingSetSize / 2**20, 1),
                    alcas=handles.value, gdi=gdi, user=user)
    finally:
        k.CloseHandle(h)


def record_sample():
    s = sample()
    if not s:
        return
    new = not os.path.exists(CSV)
    with open(CSV, 'a', encoding='utf-8') as f:
        if new:
            f.write('hora,pid,inicio,privada_mb,ws_mb,alcas,gdi,user\n')
        f.write(f'{now():%Y-%m-%d %H:%M:%S},{s["pid"]},{s["inicio"]},{s["privada_mb"]},{s["ws_mb"]},'
                f'{s["alcas"]},{s["gdi"]},{s["user"]}\n')


# ---------------------------------------------------------------- quedas

def recent_crashes():
    """Horas das quedas do explorer.exe nos últimos WINDOW_S segundos (evento 1000)."""
    q = f"*[System[(EventID=1000) and TimeCreated[timediff(@SystemTime) <= {WINDOW_S * 1000}]]]"
    try:
        out = subprocess.run(['wevtutil', 'qe', 'Application', f'/q:{q}', '/f:xml', '/c:50'],
                             capture_output=True, timeout=30, creationflags=NOWIN).stdout.decode('utf-8', 'replace')
    except Exception:  # noqa: BLE001
        return []
    times = []
    for ev in re.findall(r'<Event .*?</Event>', out, re.S):
        if re.search(r"<Data(?: Name='AppName')?>explorer\.exe</Data>", ev, re.I):  # o Windows escreve <Data Name='AppName'>
            m = re.search(r"SystemTime='([^']+)'", ev)
            times.append(m.group(1) if m else '?')
    return times


def exports(dll):
    """Tabela de exportação de uma DLL (as dos mods saem com --export-all-symbols): [(rva, nome)]."""
    try:
        d = open(dll, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3c)[0]
        nsec = struct.unpack_from('<H', d, pe + 6)[0]
        osz = struct.unpack_from('<H', d, pe + 20)[0]
        opt = pe + 24
        secs = [struct.unpack_from('<8sIIII', d, opt + osz + i * 40) for i in range(nsec)]

        def off(rva):
            for _, vs, va, rs, rp in secs:
                if va <= rva < va + max(vs, rs):
                    return rva - va + rp
        magic = struct.unpack_from('<H', d, opt)[0]
        erva = struct.unpack_from('<I', d, opt + (112 if magic == 0x20b else 96))[0]
        e = off(erva)
        nf, nn, af, an, ao = struct.unpack_from('<IIIII', d, e + 20)
        funcs = [struct.unpack_from('<I', d, off(af) + 4 * i)[0] for i in range(nf)]
        out = []
        for i in range(nn):
            nr = struct.unpack_from('<I', d, off(an) + 4 * i)[0]
            o = struct.unpack_from('<H', d, off(ao) + 2 * i)[0]
            out.append((funcs[o], d[off(nr):d.index(b'\0', off(nr))].decode('ascii', 'replace')))
        return sorted(out)
    except Exception:  # noqa: BLE001
        return []


def func_at(dll, rva):
    best = None
    for r, n in exports(dll):
        if r <= rva:
            best = n
        else:
            break
    return best or '?'


def suspect_from_dump():
    dumps = sorted(glob.glob(os.path.join(DUMPS, 'explorer.exe.*.dmp')), key=os.path.getmtime)
    if not dumps or now().timestamp() - os.path.getmtime(dumps[-1]) > WINDOW_S + 60:
        return None, ''
    try:
        out = subprocess.run([sys.executable, os.path.join(HERE, 'test', 'dumpstack.py'), dumps[-1]],
                             capture_output=True, timeout=120, creationflags=NOWIN).stdout.decode('utf-8', 'replace')
    except Exception:  # noqa: BLE001
        return None, ''
    near = '\n'.join(out.split('módulos de mods')[0].splitlines()[:PERTO])
    for m in re.finditer(r'^\s+(local@[^\s+]+?\.dll)\+0x([0-9a-f]+)', near, re.M):
        dll, rva = m.group(1), int(m.group(2), 16)
        path = next((os.path.join(versoes.MODS, s, dll) for s in ('64', '32')
                     if os.path.exists(os.path.join(versoes.MODS, s, dll))), None)
        fn = func_at(path, rva) if path else '?'
        if any(p in fn for p in PASSA):
            continue
        mid = dll.rsplit('_', 2)[0]
        return mid, f'na pilha do dump ({dll}+0x{rva:x}, {fn})'
    return None, ''


def acted_on(hours=2):
    """Mods em que o vigia já mexeu nas últimas horas (não repetir o mesmo)."""
    if not os.path.exists(LOG):
        return set(), 0
    lim = (now() - datetime.timedelta(hours=hours)).strftime('%Y-%m-%d %H:%M:%S')
    rows = [ln for ln in open(LOG, encoding='utf-8') if ln[:19] >= lim and ' AGIU ' in ln]
    return {m.group(1) for ln in rows for m in [re.search(r'→ (local@\S+)', ln)] if m}, len(rows)


def suspect_from_install():
    done, _ = acted_on()
    # Só um mod instalado pouco antes do laço ("instalei e quebrou"): uma queda sem mod na pilha horas
    # depois (ex.: 14/12, estilo do XAML) não é culpa do último instalado.
    for row in versoes.ultimos(RECENT_MIN / 60):
        if row[2] not in done:
            return row[2], f'instalado por último ({row[0]}, {row[3]})'
    return None, ''


def acted_recently():
    if not os.path.exists(LOG):
        return False
    lim = (now() - datetime.timedelta(minutes=COOLDOWN_MIN)).strftime('%Y-%m-%d %H:%M:%S')
    return any(ln[:19] >= lim and ' AGIU ' in ln for ln in open(LOG, encoding='utf-8'))


def notify(text):
    ps = ("[Windows.UI.Notifications.ToastNotificationManager,Windows.UI.Notifications,ContentType=WindowsRuntime]>$null;"
          "$x=[Windows.UI.Notifications.ToastNotificationManager]::GetTemplateContent([Windows.UI.Notifications.ToastTemplateType]::ToastText02);"
          "$t=$x.GetElementsByTagName('text');$t.Item(0).AppendChild($x.CreateTextNode('Vigia dos mods (lv)'))>$null;"
          f"$t.Item(1).AppendChild($x.CreateTextNode('{text.replace(chr(39), '')}'))>$null;"
          "[Windows.UI.Notifications.ToastNotificationManager]::CreateToastNotifier("
          "'{1AC14E77-02E7-4E5D-B744-2EB1AE5198B7}\\WindowsPowerShell\\v1.0\\powershell.exe').Show("
          "[Windows.UI.Notifications.ToastNotification]::new($x))")
    try:
        subprocess.run(['powershell', '-NoProfile', '-WindowStyle', 'Hidden', '-Command', ps],
                       timeout=30, creationflags=NOWIN, capture_output=True)
    except Exception:  # noqa: BLE001
        pass


def check_loop(dry=False):
    crashes = recent_crashes()
    if len(crashes) < LOOP_N:
        if dry:
            print(f'quedas do Explorer nos últimos {WINDOW_S}s: {len(crashes)} (laço = {LOOP_N}+): nada a fazer')
        return
    if os.path.exists(TESTE) and now().timestamp() - os.path.getmtime(TESTE) < 300 and not dry:
        log(f'laço ({len(crashes)} quedas) durante um teste (lv-teste-em-curso): só registro')
        return
    if acted_recently() and not dry:
        log(f'laço ({len(crashes)} quedas), mas já agi há menos de {COOLDOWN_MIN} min: só registro')
        return
    done, acts = acted_on(1)
    if acts >= 3 and not dry:
        log(f'laço ({len(crashes)} quedas) depois de {acts} ações na última hora: paro de mexer')
        notify('O Explorer continua caindo depois de 3 correções. Parei de mexer; veja python tools/saude.py.')
        return
    mid, why = suspect_from_dump()
    if mid in done:
        mid = None
    if not mid:
        mid, why = suspect_from_install()
    if not mid:
        msg = f'laço ({len(crashes)} quedas em {WINDOW_S}s) sem suspeito (nenhum mod na pilha nem instalado há menos de {RECENT_MIN} min)'
        print(msg) if dry else (log(msg), notify('O Explorer caiu várias vezes seguidas. Nenhum mod suspeito; veja python tools/saude.py.'))
        return
    if dry:
        print(f'agiria: {mid}, {why}')
        return
    import io, contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        rc = versoes.voltar(mid)
        if rc != 0:
            versoes.desligar(mid, why='vigia: ' + why)
    log(f'AGIU laço ({len(crashes)} quedas) → {mid} {why}: {buf.getvalue().strip()}')
    notify(f'O Explorer caiu {len(crashes)} vezes seguidas. {mid.replace("local@", "")} foi '
           f'{"voltado para a versão anterior" if rc == 0 else "desligado"}. Detalhes: python tools/saude.py')


# ---------------------------------------------------------------- manutenção

def trim_logs():
    """Os registros não crescem sem fim: guarda os últimos 90 dias (amostras) ou 2000 linhas (os outros)."""
    lim = (now() - datetime.timedelta(days=90)).strftime('%Y-%m-%d')
    for p, keep in ((CSV, None), (LOG, 2000), (versoes.os.path.join(versoes.BASE, 'instalados.tsv'), 5000),
                    (os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-erros.log'), 2000),
                    (os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-quadros.log'), 6000),
                    (os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-fundo.log'), 2000)):
        if not os.path.exists(p) or os.path.getsize(p) < 200_000:
            continue
        rows = open(p, encoding='utf-8', errors='replace').read().splitlines()
        if keep is None:
            rows = rows[:1] + [r for r in rows[1:] if r[:10] >= lim]
        else:
            if len(rows) <= keep:
                continue
            rows = rows[-keep:]
        open(p, 'w', encoding='utf-8').write('\n'.join(rows) + '\n')


UPSTREAM = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-originais.txt')


def upstream_daily():
    """Uma vez por dia: os mods originais (de onde os forks saíram) têm versão nova? saude.py mostra."""
    if os.path.exists(UPSTREAM) and now().timestamp() - os.path.getmtime(UPSTREAM) < 86400:
        return
    r = subprocess.run([sys.executable, os.path.join(HERE, 'upstream-check.py')], capture_output=True,
                       timeout=120, creationflags=NOWIN, env={**os.environ, 'PYTHONIOENCODING': 'utf-8'})
    out = r.stdout.decode('utf-8', 'replace')
    if 'NOVA VERSÃO' in out or 'em dia' in out:
        open(UPSTREAM, 'w', encoding='utf-8').write(out)


# ---------------------------------------------------------------- tarefa agendada

def install_task():
    pyw = os.path.join(os.path.dirname(sys.executable), 'pythonw.exe')
    if not os.path.exists(pyw):
        pyw = sys.executable
    me = os.path.abspath(__file__)
    user = os.environ.get('USERDOMAIN', '') + '\\' + os.environ.get('USERNAME', '')
    xml = f'''<?xml version="1.0" encoding="UTF-16"?>
<Task version="1.4" xmlns="http://schemas.microsoft.com/windows/2004/02/mit/task">
  <RegistrationInfo><Description>Vigia dos mods (lv): amostras do Explorer e rede de segurança contra laços de quedas. WH_MODS/tools/vigia.py</Description></RegistrationInfo>
  <Triggers>
    <EventTrigger><Enabled>true</Enabled><Subscription>&lt;QueryList&gt;&lt;Query Id="0" Path="Application"&gt;&lt;Select Path="Application"&gt;*[System[(EventID=1000)]]&lt;/Select&gt;&lt;/Query&gt;&lt;/QueryList&gt;</Subscription><Delay>PT5S</Delay></EventTrigger>
    <LogonTrigger><Enabled>true</Enabled><UserId>{user}</UserId><Delay>PT2M</Delay>
      <Repetition><Interval>PT30M</Interval><StopAtDurationEnd>false</StopAtDurationEnd></Repetition></LogonTrigger>
  </Triggers>
  <Principals><Principal id="Author"><UserId>{user}</UserId><LogonType>InteractiveToken</LogonType><RunLevel>HighestAvailable</RunLevel></Principal></Principals>
  <Settings>
    <MultipleInstancesPolicy>IgnoreNew</MultipleInstancesPolicy>
    <DisallowStartIfOnBatteries>false</DisallowStartIfOnBatteries><StopIfGoingOnBatteries>false</StopIfGoingOnBatteries>
    <ExecutionTimeLimit>PT5M</ExecutionTimeLimit><Priority>7</Priority>
  </Settings>
  <Actions Context="Author"><Exec><Command>{pyw}</Command><Arguments>"{me}"</Arguments></Exec></Actions>
</Task>'''
    path = os.path.join(os.environ.get('TEMP', '.'), 'lv-vigia-task.xml')
    open(path, 'w', encoding='utf-16').write(xml)
    r = subprocess.run(['schtasks', '/create', '/tn', TASK, '/xml', path, '/f'], capture_output=True)
    os.remove(path)
    print(r.stdout.decode('cp850', 'replace').strip() or r.stderr.decode('cp850', 'replace').strip())
    return r.returncode


def main(argv):
    if '--instalar' in argv:
        return install_task()
    if '--remover' in argv:
        return subprocess.run(['schtasks', '/delete', '/tn', TASK, '/f']).returncode
    if '--teste' in argv:
        print('amostra:', sample())
        check_loop(dry=True)
        return 0
    try:
        record_sample()
    except Exception as e:  # noqa: BLE001
        log(f'amostra falhou: {e}')
    try:
        trim_logs()
    except Exception as e:  # noqa: BLE001
        log(f'limpeza falhou: {e}')
    try:
        upstream_daily()
    except Exception as e:  # noqa: BLE001
        log(f'originais falhou: {e}')
    try:
        import config
        config.retrato(quiet=True)  # as configurações dos mods mudaram? (tools/config.py)
    except Exception as e:  # noqa: BLE001
        log(f'retrato falhou: {e}')
    try:
        check_loop()
    except Exception as e:  # noqa: BLE001
        log(f'checagem falhou: {e}')
    try:
        import copia
        copia.daily()  # tudo para outro disco, uma vez por dia (tools/copia.py)
    except Exception as e:  # noqa: BLE001
        log(f'checagem falhou: {e}')
    return 0


if __name__ == '__main__':
    if sys.stdout:
        sys.stdout.reconfigure(encoding='utf-8')
    sys.exit(main(sys.argv[1:]))
