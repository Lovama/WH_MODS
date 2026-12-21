#!/usr/bin/env bash
# Checks a Windhawk mod before it's pasted into Windhawk's editor:
#  1. the settings block (YAML): no "key: value" hidden inside a text, which
#     Windhawk rejects ("bad indentation of a mapping entry");
#  2. a full build with Windhawk's own compiler and the mod's @compilerOptions,
#     so compile and link errors show up here first. Without @architecture,
#     Windhawk builds it for 32 bits too (windhawk.exe is one): so does this,
#     both at the same time.
# Usage: tools/check.sh path/to/mod.wh.cpp [--syntax-only]
set -euo pipefail

mod="$(cd "$(dirname "$1")" && pwd -W 2>/dev/null || pwd)/$(basename "$1")"
compiler="/c/Program Files/Windhawk/Compiler"
out_dir="${TMPDIR:-/tmp}/wh-check"
mkdir -p "$out_dir"

echo "== Settings (YAML)"
start=$(grep -n '^// ==WindhawkModSettings==' "$mod" | cut -d: -f1 || true)
end=$(grep -n '^// ==/WindhawkModSettings==' "$mod" | cut -d: -f1 || true)
if [[ -n "$start" && -n "$end" ]]; then
    # A text value (after "$name:" / "$description:" etc.) that itself
    # contains ": " is read as a new mapping entry, unless it's quoted.
    bad=$(sed -n "$((start + 1)),$((end - 1))p" "$mod" |
        grep -n -P '^\s+\$[^:]+: (?!["'\'']).*: ' || true)
    if [[ -n "$bad" ]]; then
        echo "Text with ': ' inside an unquoted value (Windhawk will reject it):"
        echo "$bad"
        exit 1
    fi
    echo "ok"
else
    echo "no settings block"
fi

id=$(grep -m1 -E '^// @id ' "$mod" | awk '{print $3}')
version=$(grep -m1 -E '^// @version ' "$mod" | awk '{print $3}')
options=$(grep -m1 -E '^// @compilerOptions ' "$mod" | sed 's#^// @compilerOptions *##' || true)
# The owner's rules (no spring, no timer-driven animation, guarded XAML handlers...): new cases stop here.
# Shared pieces (shared/*.h): the mod gets the current copy before it is checked and built.
python "$(dirname "$0")/shared.py" "$mod" | grep -v "em dia" || true
python "$(dirname "$0")/regras.py" "$mod" || { echo "regras: corrija ou, se conferido, aceite em tools/regras-ok.txt"; exit 1; }
# Hooks: does this mod now hook the same function as another one? (0.3 s; --all lists the known ones)
python "$(dirname "$0")/conflicts.py" | tail -1
echo "== Build $id $version"
cd "$compiler"
if [[ "${2:-}" == "--syntax-only" ]]; then
    ./bin/clang++.exe @compile_flags.txt -I include -fsyntax-only "$mod"
else
    build() {  # <target> <bits>
        # shellcheck disable=SC2086
        ./bin/clang++.exe @compile_flags.txt -target "$1" -I include -O2 -shared \
            -DWH_MOD_ID="L\"$id\"" -DWH_MOD_VERSION="L\"$version\"" \
            "$mod" -o "$out_dir/$id.$2.dll" $options -luser32
    }
    pid32=""
    if ! grep -qE '^// @architecture ' "$mod"; then
        build i686-w64-mingw32 32 > "$out_dir/$id.32.txt" 2>&1 &
        pid32=$!
    fi
    build x86_64-w64-mingw32 64
    if [[ -n "$pid32" ]] && ! wait "$pid32"; then
        cat "$out_dir/$id.32.txt"
        echo "32 bits: não compila (o Windhawk instala as duas versões)"
        exit 1
    fi
fi
echo "ok"
