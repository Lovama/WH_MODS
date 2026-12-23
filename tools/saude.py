"""Saúde do sistema e do repositório em poucas linhas (roda sozinho no começo de cada sessão do Claude Code).

  python tools/saude.py          resumo
  python tools/saude.py --dias 7 quedas dos últimos 7 dias (padrão 3)

Mostra: o Windhawk está rodando? quedas do Explorer (e laços de quedas), tratadores que falharam
(%LOCALAPPDATA%\\lv-erros.log), mods instalados diferentes do repositório, fichas velhas, casos novos
do fiscal de regras, mudanças sem commit e itens abertos no PLANO. Só lê; não muda nada.
"""
import datetime, json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = r'C:\ProgramData\Windhawk\ModsSource'
sys.path.insert(0, os.path.join(ROOT, 'tools'))


def run(cmd, timeout=40):
    try:
        r = subprocess.run(cmd, capture_output=True, timeout=timeout, cwd=ROOT)
        out = r.stdout or b''
        for enc in ('utf-8', 'cp850', 'cp1252'):
            try:
                return out.decode(enc), r.returncode
            except UnicodeDecodeError:
                pass
        return out.decode('utf-8', 'replace'), r.returncode
    except Exception as e:  # noqa: BLE001
        return f'({e})', -1


def windhawk():
    out, _ = run(['sc', 'query', 'windhawk'])
    return 'RUNNING' in out


def crashes(days):
    ps = (f"$s=(Get-Date).AddDays(-{days}); Get-WinEvent -FilterHashtable @{{LogName='Application';Id=1000;StartTime=$s}} "
          "-ErrorAction SilentlyContinue | ForEach-Object { $m=$_.Message; "
          "$mod = if ($m -match '(?:Faulting module name|Nome do m\\S+dulo com falha): ([^,\\r\\n]+)') { $Matches[1] } else { '?' }; "
          "$c = if ($m -match '(?:Exception code|C\\S+digo de exce\\S+o): (0x[0-9a-f]+)') { $Matches[1] } else { '?' }; "
          "$p=$_.Properties; [pscustomobject]@{exe=[string]$p[0].Value; t=$_.TimeCreated.ToString('s'); c=$c; m=$mod; "
          "ts=[string]$p[5].Value; off=[string]$p[7].Value} } | ConvertTo-Json -Compress")
    out, _ = run(['powershell', '-NoProfile', '-Command', '[Console]::OutputEncoding=[Text.Encoding]::UTF8;' + ps], 60)
    out = out.strip()
    if not out:
        return []
    try:
        data = json.loads(out)
    except ValueError:
        return []
    data = data if isinstance(data, list) else [data]
    global STAGE_FAULTS, OTHERS
    # Mods com "@include *" entram em todo programa: 21 quedas do pwsh passaram sem ninguém ver (P-054).
    OTHERS = {}
    for d in data:
        if d['exe'].lower() != 'explorer.exe' and d['exe'].lower() not in NOT_OURS:
            OTHERS[d['exe']] = OTHERS.get(d['exe'], 0) + 1
    data = [d for d in data if d['exe'].lower() == 'explorer.exe']
    STAGE_FAULTS = [(d['t'], d.get('ts', ''), d.get('off', '')) for d in data if d['m'].lower().startswith('lv-stage')]
    return sorted((datetime.datetime.fromisoformat(d['t']), d['c'], d['m']) for d in data)


STAGE_FAULTS = []
OTHERS = {}
# Cai sem nenhum mod nosso: o serviço da conta Samsung (exceção .NET ao ligar, FileNotFound no diário dele).
NOT_OURS = {'saservice.exe'}


def loops(events):
    """Grupos de 3+ quedas com menos de 5 min entre uma e outra."""
    groups, cur = [], []
    for e in events:
        if cur and (e[0] - cur[-1][0]).total_seconds() > 300:
            if len(cur) >= 3:
                groups.append(cur)
            cur = []
        cur.append(e)
    if len(cur) >= 3:
        groups.append(cur)
    return groups


def handler_errors(days):
    p = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-erros.log')
    if not os.path.exists(p):
        return []
    lim = (datetime.datetime.now() - datetime.timedelta(days=days)).strftime('%Y-%m-%d %H:%M:%S')
    rows = [ln.strip() for ln in open(p, encoding='utf-8', errors='replace') if ln[:19] >= lim]
    return rows


# Só desenham quando algo muda (o mouse anda, o fundo do vidro se mexe): o ritmo é o de quem muda, e o que vale é o
# trabalho de cada quadro, que tem de caber em um ciclo da tela (5,6 ms).
ON_DEMAND = {('capture-bar-lv', 'barra'), ('glass-osd-lv', 'aviso'), ('modern-run-dialog-ui-lv', 'vidro'),
             ('copy-card-lv', 'cartão'), ('win-hold-shortcuts-lv', 'cartão')}


def frames(days):
    """Os laços de animação (peça lv-quadros) fora do normal, só da versão instalada de cada mod, um por linha.
    Solto: mais de 200 fps (laço sem esperar a tela: gasta à toa). Lento: a mediana abaixo de 165 fps ou, em metade
    das vezes, mais de 1 em 10 quadros atrasados. O "trabalho" só conta nos ON_DEMAND: em alguns laços inclui a espera."""
    p = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-quadros.log')
    if not os.path.exists(p):
        return []
    lim = (datetime.datetime.now() - datetime.timedelta(days=days)).strftime('%Y-%m-%d %H:%M:%S')
    since = {}  # Quando a versão de hoje foi instalada: as medidas de antes não dizem nada sobre ela.
    try:
        import versoes
        for row in reversed(versoes.ultimos(days * 24)):
            since[row[2]] = row[0]
    except Exception:  # noqa: BLE001
        pass
    loops, total = {}, 0
    for ln in open(p, encoding='utf-8', errors='replace'):
        m = re.match(r'(\S+ \S+) (\S+) (.+?): (\d+) quadros, ritmo [\d.]+ ms \((\d+) fps\), pior [\d.]+ ms, '
                     r'(\d+) acima de 1,5 quadro; trabalho ([\d.]+)', ln)
        if m and m[1] >= max(lim, since.get(m[2], '')) and int(m[4]) >= 30:
            loops.setdefault((m[2].replace('local@', ''), m[3]), []).append((int(m[5]), int(m[6]) / int(m[4]), float(m[7])))
            total += 1
    out = []
    for (mod, what), runs in sorted(loops.items()):
        fast = sum(r[0] > 200 for r in runs)
        fps, late, work = (sorted(r[i] for r in runs)[len(runs) // 2] for i in range(3))
        if fast:
            out.append(f'{mod} "{what}": {fast} de {len(runs)} vezes acima de 200 fps (laço sem esperar a tela)')
        if (mod, what) in ON_DEMAND:
            if work > 5.6:
                out.append(f'{mod} "{what}": {work:.1f} ms de trabalho por quadro (cabem 5,6)')
        elif fps < 165 or late > .1:
            out.append(f'{mod} "{what}": {fps} fps na mediana de {len(runs)} vezes, {late:.0%} dos quadros atrasados')
    return [f'Quadros ({days} dias, {total} animações): ' + ('fora do ritmo:' if out else 'todas no ritmo da tela')] + \
        ['  ' + r for r in out] if total else []


def drift():
    """Mods cujo código instalado (ModsSource) difere do repositório."""
    out = []
    for d in sorted(os.listdir(os.path.join(ROOT, 'mods'))):
        for f in os.listdir(os.path.join(ROOT, 'mods', d)):
            if not f.endswith('.wh.cpp'):
                continue
            repo = open(os.path.join(ROOT, 'mods', d, f), encoding='utf-8', errors='replace').read()
            m = re.search(r'^// @id\s+(\S+)', repo, re.M)
            if not m:
                continue
            inst = os.path.join(SRC, f'local@{m.group(1)}.wh.cpp')
            if not os.path.exists(inst):
                out.append(f'{m.group(1)} (não instalado)')
                continue
            a = repo.replace('\r\n', '\n').strip()
            b = open(inst, encoding='utf-8', errors='replace').read().replace('\r\n', '\n').strip()
            if a != b:
                va = re.search(r'^// @version\s+(\S+)', a, re.M)
                vb = re.search(r'^// @version\s+(\S+)', b, re.M)
                out.append(f'{m.group(1)} (repo {va.group(1) if va else "?"}, instalado {vb.group(1) if vb else "?"})')
    return out


def leaks():
    """Tendência do Explorer atual (amostras do vigia em %LOCALAPPDATA%\\lv-saude.csv)."""
    p = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-saude.csv')
    if not os.path.exists(p):
        return ['Vazamentos: sem amostras ainda (a tarefa lv-vigia grava a cada 30 min)']
    rows = [ln.strip().split(',') for ln in open(p, encoding='utf-8')][1:]
    rows = [r for r in rows if len(r) == 8]
    if not rows:
        return []
    cur = [r for r in rows if r[1] == rows[-1][1] and r[2] == rows[-1][2]]  # mesmo processo
    a, b = cur[0], cur[-1]
    t0 = datetime.datetime.fromisoformat(a[0]); t1 = datetime.datetime.fromisoformat(b[0])
    hours = (t1 - t0).total_seconds() / 3600
    line = (f'Explorer agora: {b[3]} MB privados, {b[5]} alças, {b[6]} GDI, {b[7]} USER '
            f'(ligado desde {b[2][5:16]}, {len(cur)} amostras)')
    out = [line]
    if hours >= 2 and len(cur) >= 4:
        def rates(first):
            span = (t1 - datetime.datetime.fromisoformat(first[0])).total_seconds() / 3600
            return [(float(b[i]) - float(first[i])) / span for i in (3, 5, 6, 7)]

        def over(r):
            return [f'+{v:.0f} {name}/h' for v, top, name in zip(r, (20, 200, 30, 30), ('MB', 'alças', 'GDI', 'USER')) if v > top]
        # Um dia de testes ou de muitas janelas sobe e para (P-033: cada pasta deixa um pouco); um vazamento de verdade continua
        # subindo. Por isso a última meia hora (ou mais) decide.
        late = [r for r in cur if (t1 - datetime.datetime.fromisoformat(r[0])).total_seconds() >= 1500][-1]
        all_day, now = rates(a), rates(late)
        if over(all_day) and over(now):
            out.append(f'  POSSÍVEL VAZAMENTO em {hours:.0f} h: {", ".join(over(all_day))} (ainda subindo: {", ".join(over(now))})')
        elif over(all_day):
            out.append(f'  subiu em {hours:.0f} h ({", ".join(over(all_day))}) e parou: uso ou testes, não vazamento')
        else:
            out.append(f'  estável em {hours:.0f} h ({all_day[0]:+.1f} MB/h, {all_day[1]:+.0f} alças/h)')
    return out


def vigia_actions(days):
    """O que o vigia fez, menos a volta de versão de um mod que já foi instalado de novo depois dela."""
    p = r'C:\ProgramData\Windhawk\lv-versoes\vigia.log'
    if not os.path.exists(p):
        return []
    lim = (datetime.datetime.now() - datetime.timedelta(days=days)).strftime('%Y-%m-%d %H:%M:%S')
    rows = [ln.strip() for ln in open(p, encoding='utf-8') if ln[:19] >= lim]
    rows = [r for r in rows if ' AGIU ' in r or 'sem suspeito' in r or 'paro de mexer' in r]
    try:
        import versoes
        again = [(row[2], row[0]) for row in versoes.ultimos(days * 24) if row[1] == 'instalou']
        rows = [r for r in rows if not any(f'→ {mod} ' in r and when > r[:19] for mod, when in again)]
    except Exception:  # noqa: BLE001
        pass
    return ['Vigia agiu: ' + r for r in rows[-3:]]


def task_ok():
    out, rc = run(['schtasks', '/query', '/tn', 'lv-vigia'])
    return rc == 0


def shutdown(slow=30):
    """O último desligamento foi lento? Do pedido (Kernel-Power 109) ao fim (Kernel-General 13). P-029."""
    at = []
    for provider, code in (('Kernel-Power', 109), ('Kernel-General', 13)):
        out, _ = run(['wevtutil', 'qe', 'System', '/c:1', '/rd:true', '/f:xml',
                      f"/q:*[System[Provider[@Name='Microsoft-Windows-{provider}'] and EventID={code}]]"])
        m = re.search(r"SystemTime=['\"]([\d-]+T[\d:]+)", out)
        if not m:
            return []
        at.append(datetime.datetime.fromisoformat(m.group(1)).replace(tzinfo=datetime.timezone.utc).astimezone())
    took = (at[1] - at[0]).total_seconds()
    if took < 0:
        return [f'Desligamento de {at[0]:%d/%m %H:%M}: não terminou (cortado na torre ou na tomada?)']
    return [f'Último desligamento ({at[1]:%d/%m %H:%M}): {took:.0f} s' + (', LENTO (P-029)' if took > slow else '')]


def main(argv):
    days = int(argv[argv.index('--dias') + 1]) if '--dias' in argv else 3
    lines = []
    # As conferências do repositório são as demoradas (~3 s): rodam juntas, enquanto o resto é lido.
    pool = ThreadPoolExecutor()
    ficha, regras, conflicts, git = (pool.submit(run, cmd) for cmd in (
        [sys.executable, os.path.join(ROOT, 'tools', 'ficha.py'), '--check'],
        [sys.executable, os.path.join(ROOT, 'tools', 'regras.py')],
        [sys.executable, os.path.join(ROOT, 'tools', 'conflicts.py')],
        ['git', 'status', '--porcelain']))
    wh = windhawk()
    lines.append('Windhawk: rodando' if wh else 'Windhawk: PARADO (serviço windhawk) — nenhum mod está carregado')
    ev = crashes(days)
    if ev:
        last = ev[-1]
        kinds = {}
        for t, c, m in ev:
            kinds[f'{c} em {m}'] = kinds.get(f'{c} em {m}', 0) + 1
        lines.append(f'Quedas do Explorer em {days} dias: {len(ev)} (última {last[0]:%d/%m %H:%M}); '
                     + '; '.join(f'{n}× {k}' for k, n in sorted(kinds.items(), key=lambda x: -x[1])[:3]))
        for g in loops(ev)[-2:]:
            lines.append(f'  laço de quedas: {len(g)} entre {g[0][0]:%d/%m %H:%M} e {g[-1][0]:%H:%M} '
                         f'(ler os dumps: python tools/test/dumpstack.py; receita queda-explorer)')
        for t, ts, off in STAGE_FAULTS[:3]:  # o conversor dentro do Explorer: qual função? (mapa guardado no build)
            try:
                import versoes
                fn = versoes.stage_func(ts, off)
            except Exception:  # noqa: BLE001
                fn = None
            lines.append(f'  lv-stage caiu {t[8:10]}/{t[5:7]} {t[11:16]} em +0x{int(off or "0", 16):x}: '
                         + (fn or 'sem o mapa desse build (só os builds depois de 14/12 têm)'))
    else:
        lines.append(f'Quedas do Explorer em {days} dias: nenhuma')
    if OTHERS:
        lines.append('Quedas de outros programas (ver a pilha com tools/test/dumpstack.py): '
                     + ', '.join(f'{n}× {e}' for e, n in sorted(OTHERS.items(), key=lambda x: -x[1])))
    lines += vigia_actions(days)
    if not task_ok():
        lines.append('Vigia: a tarefa lv-vigia não existe (python tools/vigia.py --instalar)')
    lines += leaks()
    lines += shutdown()
    up = os.path.join(os.environ.get('LOCALAPPDATA', ''), 'lv-originais.txt')
    if os.path.exists(up):
        news = [ln.split()[0] for ln in open(up, encoding='utf-8') if 'NOVA VERSÃO' in ln]
        if news:
            lines.append('Originais com versão nova (python tools/upstream-check.py --diff <id>): ' + ', '.join(news))
    lines += frames(days)
    he = handler_errors(days)
    if he:
        lines.append(f'Tratadores que falharam (lv-erros.log): {len(he)}; últimos:')
        lines += ['  ' + r for r in he[-3:]]
    try:
        import config
        ch = config.mudou(days)
        if ch:
            lines.append(f'Configurações mudadas em {days} dias ({len(ch)}; python tools/config.py mudou):')
            lines += ['  ' + c for c in ch[-4:]]
    except Exception:  # noqa: BLE001
        pass
    dr = drift()
    if dr:
        lines.append('Instalado ≠ repositório: ' + ', '.join(dr))
    out, rc = ficha.result()
    if rc == 1:
        lines.append('Fichas: ' + out.strip() + ' (python tools/ficha.py)')
    out, rc = regras.result()
    if rc == 1:
        lines.append('Regras: ' + out.strip().splitlines()[-1] + ' (python tools/regras.py)')
    out, _ = conflicts.result()
    lines += ['Conflito entre mods (python tools/conflicts.py): ' + x[6:] for x in out.splitlines() if x[:5] in ('NOVO ', 'AVISO')]
    out, _ = git.result()
    n = len([x for x in out.splitlines() if x.strip()])
    if n:
        lines.append(f'Git: {n} arquivo(s) sem commit')
    lines += painel()
    print('\n'.join(lines))


def painel():
    """O painel do projeto (docs/PLANO.md), os problemas vivos (docs/PROBLEMAS.md) e os testes pendentes."""
    out = []
    plano = os.path.join(ROOT, 'docs', 'PLANO.md')
    if os.path.exists(plano):
        section, groups = None, {}
        for ln in open(plano, encoding='utf-8'):
            if ln.startswith('## '):
                section = ln[3:].strip()
            elif section in ('Monitorando', 'Espera o dono', 'Espera algo de fora') and ln.startswith('- **'):
                groups.setdefault(section, []).append(ln.split('**')[1].rstrip(':').strip())
        for name, items in groups.items():
            out.append(f'Painel, {name.lower()}: ' + ' · '.join(items))
    probs = os.path.join(ROOT, 'docs', 'PROBLEMAS.md')
    if os.path.exists(probs):
        live = [ln.split('|')[1].strip() + ' ' + ln.split('|')[4].strip()
                for ln in open(probs, encoding='utf-8')
                if ln.startswith('| P-') and ('aberto' in ln.split('|')[5] or 'monitorando' in ln.split('|')[5])]
        if live:
            out.append('Problemas vivos: ' + ' · '.join(live))
    testes = os.path.join(ROOT, 'docs', 'TESTES.md')
    if os.path.exists(testes):
        n = sum(1 for ln in open(testes, encoding='utf-8') if ln.lstrip().startswith('- [ ]'))
        if n:
            out.append(f'Falta o dono ver: {n} itens em docs/TESTES.md (não oferecer rodada guiada; ver DECISOES)')
    # Painel velho: um mod mudou depois da última vez que o PLANO mudou.
    last_mod, _ = run(['git', 'log', '-1', '--format=%ct', '--', 'mods', 'converter', 'fundo', 'leitor'])
    last_plan, _ = run(['git', 'log', '-1', '--format=%ct', '--', 'docs/PLANO.md'])
    if last_mod.strip() and last_plan.strip() and int(last_mod) > int(last_plan):
        out.append('PAINEL VELHO: um mod mudou depois do último commit do docs/PLANO.md; atualize o painel')
    try:
        import copia
        out.append(copia.summary())
    except Exception as e:  # noqa: BLE001
        out.append(f'Cópia de segurança: não deu para ler ({e})')
    out.append('Antes de sugerir: python tools/jafeito.py <palavras> · decisões do dono: docs/DECISOES.md')
    return out


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main(sys.argv[1:])
