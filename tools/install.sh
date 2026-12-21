#!/usr/bin/env bash
# Compiles a local mod exactly like Windhawk's editor does and installs it
# (same flags, same DLL naming, same registry fields), so it doesn't have to be
# pasted into the editor. Windhawk's engine sees the new LibraryFileName and
# reloads the mod in the running processes.
# Usage: tools/install.sh path/to/mod.wh.cpp
#        tools/install.sh --oficial path/to/<id>.wh.cpp   (an official mod from
#        the Windhawk repository, installed under its own id, without local@,
#        like the Windhawk app does: it keeps getting the author's updates)
# Needs an elevated shell (writes HKLM and ProgramData).
set -euo pipefail
oficial=0
if [[ "${1:-}" == "--oficial" ]]; then oficial=1; shift; fi

src="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
wh="/c/Program Files/Windhawk"
engine_ver=$(tr -d '\0\r' < "$wh/windhawk.ini" | sed -n 's/^EnginePath=Engine\\//p')
compiler="$wh/Compiler"
engine="$wh/Engine/$engine_ver"
mods="/c/ProgramData/Windhawk/Engine/Mods"

field() { grep -m1 -E "^// @$1 " "$src" | sed -E "s#^// @$1 +##" | tr -d '\r' || true; }
id=$(field id)
version=$(field version)
options=$(field compilerOptions)
arch=$(field architecture)
include=$(grep -E '^// @include ' "$src" | sed -E 's#^// @include +##' | tr -d '\r' | paste -sd'|')
exclude=$(grep -E '^// @exclude ' "$src" | sed -E 's#^// @exclude +##' | tr -d '\r' | paste -sd'|' || true)
[[ -n "$id" && -n "$version" ]] || { echo "no @id/@version"; exit 1; }
mod_id="local@$id"
[[ $oficial == 1 ]] && mod_id="$id"

targets=()
case "$arch" in
    "") targets=(i686-w64-mingw32 x86_64-w64-mingw32) ;;
    x86-64) targets=(x86_64-w64-mingw32) ;;
    x86) targets=(i686-w64-mingw32) ;;
    *) echo "unsupported @architecture: $arch"; exit 1 ;;
esac
sub() { [[ "$1" == i686* ]] && echo 32 || echo 64; }

dll="${mod_id}_${version}_$((RANDOM % 900 + 100))$((RANDOM % 900 + 100)).dll"
echo "== $mod_id $version -> $dll"
# A failed build stops here, before the registry: the version that was running stays.
trap 'echo "NÃO INSTALADO: $mod_id $version não compilou; continua a versão de antes"; rm -f "$mods"/{32,64}/"$dll"' ERR
for t in "${targets[@]}"; do
    s=$(sub "$t")
    mkdir -p "$mods/$s"
    (cd "$compiler" && ./bin/clang++.exe -std=c++23 -O2 -shared -DUNICODE -D_UNICODE \
        -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -D_WIN32_IE=0x0A00 -DNTDDI_VERSION=0x0A000008 \
        -D__USE_MINGW_ANSI_STDIO=0 -DWH_MOD -DWH_MOD_ID="L\"$mod_id\"" \
        -DWH_MOD_VERSION="L\"$version\"" "$engine/$s/windhawk.lib" -x c++ - \
        -include windhawk_api.h -target "$t" -Wl,--export-all-symbols \
        -o "$mods/$s/$dll" $options < "$src")
    echo "built $s"
done
trap - ERR

cp "$src" "/c/ProgramData/Windhawk/ModsSource/$mod_id.wh.cpp"
key="HKLM\\SOFTWARE\\Windhawk\\Engine\\Mods\\$mod_id"
MSYS_NO_PATHCONV=1 reg add "$key" /v Version /t REG_SZ /d "$version" /f >/dev/null
MSYS_NO_PATHCONV=1 reg add "$key" /v Include /t REG_SZ /d "$include" /f >/dev/null
MSYS_NO_PATHCONV=1 reg add "$key" /v Exclude /t REG_SZ /d "$exclude" /f >/dev/null
MSYS_NO_PATHCONV=1 reg add "$key" /v Architecture /t REG_SZ /d "$arch" /f >/dev/null
# Settings the mod has never had get their defaults, like the editor does on
# install (without this a new mod reads 0 and "" for everything). Values
# already there (the user's choices) are kept.
while IFS=$'\t' read -r name type value; do
    [[ -z "$name" ]] && continue
    MSYS_NO_PATHCONV=1 reg query "$key\\Settings" /v "$name" >/dev/null 2>&1 && continue
    MSYS_NO_PATHCONV=1 reg add "$key\\Settings" /v "$name" /t "$type" /d "$value" /f >/dev/null
    echo "setting $name = $value"
done < <(python "$(dirname "$0")/seed_settings.py" "$src" | tr -d '\r')
# Last: the engine reloads the mod when the library changes.
MSYS_NO_PATHCONV=1 reg add "$key" /v LibraryFileName /t REG_SZ /d "$dll" /f >/dev/null
echo "installed"

# Version history (tools/versoes.py): the code of this DLL is kept, so
# "python tools/versoes.py voltar <id>" can go back, and the crash watcher
# knows what was installed last.
keep="$dll"
if [[ $oficial == 0 ]]; then
    python "$(dirname "$0")/versoes.py" registrar "$src" "$dll"
    keep=$(python "$(dirname "$0")/versoes.py" manter "$mod_id" | tr -d '\r')
fi

# Old builds of this mod: removed when no process holds them any more,
# except the last 3 installs (kept for going back).
for s in 32 64; do
    for old in "$mods/$s/${mod_id}_"*.dll; do
        b=$(basename "$old")
        [[ -e "$old" && "$b" != "$dll" ]] || continue
        grep -qxF "$b" <<<"$keep" && continue
        rm -f "$old" 2>/dev/null || true
    done
done

# The AI notes (docs/ai/<id>.md): refresh the automatic block for this mod.
[[ $oficial == 0 ]] && { python "$(dirname "$0")/ficha.py" "$id" >/dev/null 2>&1 || echo "ficha: falhou (python tools/ficha.py $id)"; }

# Did it load, did anything crash, did a handler fail? One line (tools/verify.sh).
LV_MOD_PREFIX="$([[ $oficial == 1 ]] || echo local@)" "$(dirname "$0")/verify.sh" "$src" 20 || true
