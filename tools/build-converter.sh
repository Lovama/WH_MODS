#!/usr/bin/env bash
# Compiles converter/lv-convert.cpp with Windhawk's own Clang and installs it at
# %LOCALAPPDATA%\Programs\lv-convert\lv-convert.exe, where Context Menu (lv)
# looks for it, plus lv-stage.dll (the same source with LV_STAGE_DLL): the animation,
# which the mod loads inside explorer. A running copy keeps working; the next
# conversion uses the new one (the mod loads a fresh copy of the DLL each time).
# Usage: tools/build-converter.sh
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
src="$(cygpath -w "$root/converter/lv-convert.cpp")"
compiler="/c/Program Files/Windhawk/Compiler"
dest="$(cygpath -u "$LOCALAPPDATA")/Programs/lv-convert"
mkdir -p "$dest"
out="$(cygpath -w "$dest/lv-convert.new.exe")"
dll="$(cygpath -w "$dest/lv-stage.new.dll")"
map="$(cygpath -w "${TMPDIR:-/tmp}")\\lv-stage.map"
libs=(-ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lshcore -lwindowscodecs -lmfplat -lmf -lmfreadwrite -lmfuuid
    -lshell32 -lshlwapi -lole32 -loleaut32 -luuid -luser32 -lgdi32 -lruntimeobject -lwindowsapp -lrstrtmgr -lbcrypt -lwevtapi -lpowrprof -lkernel32)
(cd "$compiler" && ./bin/clang++.exe -std=c++23 -O2 -static -shared -DLV_STAGE_DLL \
    -DUNICODE -D_UNICODE -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DNTDDI_VERSION=0x0A000008 \
    -target x86_64-w64-mingw32 "$src" -o "$dll" "${libs[@]}" "-Wl,-Map=$map")
mv -f "$dest/lv-stage.new.dll" "$dest/lv-stage.dll"
# A crash in explorer names lv-stage + offset: keep this build and its map so tools/saude.py can name the function.
python "$(dirname "$0")/versoes.py" guardar-stage "$(cygpath -w "$dest/lv-stage.dll")" "$map" || echo "lv-stage: mapa não guardado"

(cd "$compiler" && ./bin/clang++.exe -std=c++23 -O2 -static -municode -mwindows \
    -DUNICODE -D_UNICODE -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DNTDDI_VERSION=0x0A000008 \
    -target x86_64-w64-mingw32 "$src" -o "$out" \
    -ld2d1 -ldwrite -ldcomp -ld3d11 -ldxgi -ldwmapi -lshcore -lwindowscodecs -lmfplat -lmf -lmfreadwrite -lmfuuid \
    -lshell32 -lshlwapi -lole32 -loleaut32 -luuid -luser32 -lgdi32 -lruntimeobject -lwindowsapp -lrstrtmgr -lbcrypt -lwevtapi -lpowrprof -lkernel32)

# A copy that is still running can't be replaced: it's renamed out of the way.
if [[ -e "$dest/lv-convert.exe" ]]; then
    mv -f "$dest/lv-convert.exe" "$dest/lv-convert.old.$RANDOM.exe" 2>/dev/null || true
fi
mv -f "$dest/lv-convert.new.exe" "$dest/lv-convert.exe"
rm -f "$dest"/lv-convert.old.*.exe 2>/dev/null || true
echo "installed $(cygpath -w "$dest/lv-convert.exe")"

# The AI notes (docs/ai/lv-convert.md): refresh the automatic block.
python "$(dirname "$0")/ficha.py" lv-convert >/dev/null 2>&1 || echo "ficha: falhou (python tools/ficha.py lv-convert)"
