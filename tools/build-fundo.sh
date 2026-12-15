#!/usr/bin/env bash
# Compila fundo/lv-fundo.cpp com o Clang do Windhawk e instala em %LOCALAPPDATA%\Programs\lv-fundo\lv-fundo.exe,
# onde o mod "Fundo animado (lv)" (lv-fundo) procura. Uma cópia rodando é trocada: a nova entra no lugar e a
# velha recebe --sair; o mod liga a nova em seguida (sem o mod, ligue com: lv-fundo.exe).
# Uso: tools/build-fundo.sh
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
python "$root/tools/regras.py" "$root/fundo/lv-fundo.cpp"
src="$(cygpath -w "$root/fundo/lv-fundo.cpp")"
compiler="/c/Program Files/Windhawk/Compiler"
dest="$(cygpath -u "$LOCALAPPDATA")/Programs/lv-fundo"
mkdir -p "$dest"
out="$(cygpath -w "$dest/lv-fundo.new.exe")"
(cd "$compiler" && ./bin/clang++.exe -std=c++23 -O2 -static -municode -mwindows \
    -DUNICODE -D_UNICODE -D__USE_MINGW_ANSI_STDIO=0 -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DNTDDI_VERSION=0x0A000008 \
    -target x86_64-w64-mingw32 "$src" -o "$out" \
    -ld3d11 -ldxgi -ldwmapi -lwtsapi32 -lwindowscodecs -lole32 -luuid -luser32 -lgdi32 -ladvapi32 -lkernel32)

# Uma cópia rodando não pode ser sobrescrita: sai do caminho (renomear um .exe em uso pode).
running=0
if [[ -e "$dest/lv-fundo.exe" ]]; then
    mv -f "$dest/lv-fundo.exe" "$dest/lv-fundo.old.$RANDOM.exe" 2>/dev/null || true
fi
mv -f "$dest/lv-fundo.new.exe" "$dest/lv-fundo.exe"
# Compila os shaders para o cache antes de ligar (senão o primeiro início leva ~5 s).
"$dest/lv-fundo.exe" --preparar || echo "aviso: --preparar falhou (ver %LOCALAPPDATA%\lv-fundo.log)"
if "$dest/lv-fundo.exe" --sair; then running=1; fi
sleep 1
rm -f "$dest"/lv-fundo.old.*.exe 2>/dev/null || true
echo "instalado $(cygpath -w "$dest/lv-fundo.exe")$([[ $running == 1 ]] && echo ' (a cópia que rodava recebeu --sair; o mod liga a nova)')"
