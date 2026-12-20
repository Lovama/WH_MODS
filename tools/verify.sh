#!/usr/bin/env bash
# Confere um mod depois do install.sh e responde numa linha (OK ou o problema):
#   - a DLL da versão nova carregou nos processos do @include?
#   - algum desses processos caiu (evento 1000) desde a instalação?
#   - entrou algo novo em %LOCALAPPDATA%\lv-erros.log (tratadores que falharam) para este mod?
# Uso: tools/verify.sh mods/<pasta>/<arquivo>.wh.cpp [segundos de espera, padrão 20]
# O install.sh chama este script no fim.
set -uo pipefail
src="$1"; secs="${2:-20}"
field() { grep -E "^// @$1 " "$src" | head -1 | sed -E "s#^// @$1 +##" | tr -d '\r'; }
id=$(field id); version=$(field version)
procs=$(grep -E '^// @include ' "$src" | sed -E 's#^// @include +##' | tr -d '\r' | tr '\n' ' ')
mp="${LV_MOD_PREFIX-local@}"   # "" para um mod oficial (install.sh --oficial)
prefix="${mp}${id}_${version}_"
dll=$(ls -t /c/ProgramData/Windhawk/Engine/Mods/{64,32}/"$prefix"*.dll 2>/dev/null | head -1)
[[ -n "$dll" ]] || { echo "verify $id $version: nenhuma DLL instalada com esse nome → RUIM"; exit 1; }
since=$(date -r "$dll" '+%Y-%m-%dT%H:%M:%S')

# 0. Sem o serviço do Windhawk rodando, nenhum mod carrega.
if ! sc query windhawk 2>/dev/null | grep -q RUNNING; then
    echo "verify $id $version: o Windhawk está PARADO (serviço windhawk), nenhum mod carrega → RUIM"
    exit 1
fi

# 1. Carregou? O tasklist /m não enxerga a DLL dentro do windhawk.exe (32 bits, os mods de
# ferramenta): para ele, a lista de módulos do Get-Process do PowerShell 7 (o 5 também não enxerga).
loaded=""
for ((i = 0; i < secs * 2; i++)); do
    loaded=$(MSYS_NO_PATHCONV=1 tasklist /m "$(basename "$dll")" /fo csv /nh 2>/dev/null | grep "^\"" | cut -d, -f1,2 | tr -d '"' | tr '\n' ' ')
    if [[ -z "$loaded" && " $procs " == *" windhawk.exe "* ]]; then
        loaded=$(pwsh -NoProfile -Command "Get-Process windhawk -ErrorAction SilentlyContinue | Where-Object {
            try { \$_.Modules.ModuleName -contains '$(basename "$dll")' } catch { \$false } } |
            ForEach-Object { 'windhawk.exe,' + \$_.Id + ' ' }" 2>/dev/null | tr -d '\r\n')
    fi
    [[ -n "$loaded" ]] && break
    sleep 0.5
done
# Um mod de explorer com @include * ou de processos que não estão abertos não tem como carregar agora.
running=""
for p in $procs; do
    [[ "$p" == *"*"* ]] && continue
    MSYS_NO_PATHCONV=1 tasklist /fi "imagename eq $p" /nh 2>/dev/null | grep -qi "$p" && running+="$p "
done

# 1b. Mod de ferramenta (@include windhawk.exe): o processo próprio dele tem de estar vivo. A DLL achada no
# explorer.exe não prova isso (20/12: o Flip 3D ficou sem o processo e o Alt+Tab caiu no do Windows; P-016).
tool=""
if [[ " $procs " == *" windhawk.exe "* ]]; then
    tool="ausente"
    for ((i = 0; i < 20; i++)); do
        pid=$(powershell -NoProfile -Command "Get-CimInstance Win32_Process -Filter \"Name='windhawk.exe'\" |
            Where-Object { \$_.CommandLine -like '*-tool-mod*${mp}${id}*' } | Select-Object -First 1 -ExpandProperty ProcessId" 2>/dev/null | tr -d '\r\n')
        [[ -n "$pid" ]] && { tool="$pid"; break; }
        sleep 0.5
    done
fi

# 2. Quedas desde a instalação, nos processos do @include.
crashes=$(powershell -NoProfile -Command "
  \$since = [datetime]'$since'
  \$names = '$procs'.Trim().Split(' ') | Where-Object { \$_ }
  Get-WinEvent -FilterHashtable @{LogName='Application';Id=1000;StartTime=\$since} -ErrorAction SilentlyContinue |
    Where-Object { \$m = \$_.Message; \$names | Where-Object { \$m -match [regex]::Escape(\$_) } } |
    ForEach-Object { \$m = \$_.Message
      \$mod = if (\$m -match '(?:Faulting module name|Nome do módulo com falha): ([^,\r\n]+)') { \$Matches[1] } else { '?' }
      \$code = if (\$m -match '(?:Exception code|Código de exceção): (0x[0-9a-f]+)') { \$Matches[1] } else { '?' }
      '{0:HH:mm:ss} {1} em {2}' -f \$_.TimeCreated, \$code, \$mod }" 2>/dev/null | tr -d '\r')

# 3. Tratadores que falharam (gravados pelo LvHandlerFailed dos mods).
errlog="$(cygpath "$LOCALAPPDATA")/lv-erros.log"
errs=""
if [[ -f "$errlog" ]]; then
    errs=$(awk -v s="${since/T/ }" -v id="${mp}$id" '($1 " " $2) >= s && $3 == id' "$errlog" | tail -5)
fi

ok=1; msg=""
if [[ -n "$loaded" ]]; then msg+="carregou em: $loaded· "
elif [[ -n "$running" ]]; then msg+="NÃO carregou em $running(esperei ${secs}s) · "; ok=0
else msg+="nenhum processo do @include aberto agora ($procs) · "; fi
if [[ -n "$crashes" ]]; then msg+="QUEDAS desde a instalação · "; ok=0; else msg+="sem quedas · "; fi
if [[ -n "$errs" ]]; then msg+="tratadores falharam · "; ok=0; fi
if [[ "$tool" == "ausente" ]]; then msg+="processo de ferramenta NÃO está rodando (reinstalar) · "; ok=0
elif [[ -n "$tool" ]]; then msg+="ferramenta viva ($tool) · "; fi
# 4. Quadros (peça lv-quadros): a última medida deste mod, se houver uma desde a instalação.
frames=""
qlog="$(cygpath "$LOCALAPPDATA")/lv-quadros.log"
if [[ -f "$qlog" ]]; then
    frames=$(awk -v s="${since/T/ }" -v id="${mp}$id" '($1 " " $2) >= s && $3 == id' "$qlog" | tail -1 | cut -d' ' -f4-)
fi
echo "verify $id $version: ${msg}→ $([[ $ok == 1 ]] && echo OK || echo RUIM)"
[[ -n "$frames" ]] && echo "  quadros: $frames"
[[ -n "$crashes" ]] && echo "$crashes" | sed 's/^/  queda: /'
[[ -n "$errs" ]] && echo "$errs" | sed 's/^/  erro: /'
[[ $ok == 1 ]]
