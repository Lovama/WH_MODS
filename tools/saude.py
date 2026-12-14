"""Saúde do sistema e do repositório em poucas linhas (roda sozinho no começo de cada sessão do Claude Code).

  python tools/saude.py          resumo
  python tools/saude.py --dias 7 quedas dos últimos 7 dias (padrão 3)

Mostra: o Windhawk está rodando? quedas do Explorer (e laços de quedas), tratadores que falharam
(%LOCALAPPDATA%\\lv-erros.log), mods instalados diferentes do repositório, fichas velhas, casos novos
do fiscal de regras, mudanças sem commit e itens abertos no PLANO. Só lê; não muda nada.
"""
import datetime, json, os, re, subprocess, sys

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
          "-ErrorAction SilentlyContinue | Where-Object { $_.Message -match 'explorer.exe' } | ForEach-Object { $m=$_.Message; "
          "$mod = if ($m -match '(?:Faulting module name|Nome do m\\S+dulo com falha): ([^,\\r\\n]+)') { $Matches[1] } else { '?' }; "
          "$c = if ($m -match '(?:Exception code|C\\S+digo de exce\\S+o): (0x[0-9a-f]+)') { $Matches[1] } else { '?' }; "
          "[pscustomobject]@{t=$_.TimeCreated.ToString('s'); c=$c; m=$mod} } | ConvertTo-Json -Compress")
    out, _ = run(['powershell', '-NoProfile', '-Command', '[Console]::OutputEncoding=[Text.Encoding]::UTF8;' + ps], 60)
    out = out.strip()
    if not out:
        return []
    try:
        data = json.loads(out)
    except ValueError:
        return []
    data = data if isinstance(data, list) else [data]
    return sorted((datetime.datetime.fromisoformat(d['t']), d['c'], d['m']) for d in data)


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


def main(argv):
    days = int(argv[argv.index('--dias') + 1]) if '--dias' in argv else 3
    lines = []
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
    else:
        lines.append(f'Quedas do Explorer em {days} dias: nenhuma')
    he = handler_errors(days)
    if he:
        lines.append(f'Tratadores que falharam (lv-erros.log): {len(he)}; últimos:')
        lines += ['  ' + r for r in he[-3:]]
    dr = drift()
    if dr:
        lines.append('Instalado ≠ repositório: ' + ', '.join(dr))
    out, rc = run([sys.executable, os.path.join(ROOT, 'tools', 'ficha.py'), '--check'])
    if rc == 1:
        lines.append('Fichas: ' + out.strip() + ' (python tools/ficha.py)')
    out, rc = run([sys.executable, os.path.join(ROOT, 'tools', 'regras.py')])
    if rc == 1:
        lines.append('Regras: ' + out.strip().splitlines()[-1] + ' (python tools/regras.py)')
    out, _ = run(['git', 'status', '--porcelain'])
    n = len([x for x in out.splitlines() if x.strip()])
    if n:
        lines.append(f'Git: {n} arquivo(s) sem commit')
    plano = os.path.join(ROOT, 'docs', 'PLANO.md')
    if os.path.exists(plano):
        items = [ln.strip()[6:].split('**')[1] if '**' in ln else ln.strip()[6:60]
                 for ln in open(plano, encoding='utf-8') if ln.lstrip().startswith('- [ ]')]
        if items:
            lines.append('PLANO, em aberto: ' + ' · '.join(i.rstrip('.') for i in items))
    print('\n'.join(lines))


if __name__ == '__main__':
    sys.stdout.reconfigure(encoding='utf-8')
    main(sys.argv[1:])
