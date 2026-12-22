#!/usr/bin/env bash
# Compila as ferramentas de teste (src/*.cpp) em tools/test/bin com o Clang do Windhawk.
# Uso: tools/test/build.sh [nome...]   (sem nome: todas)
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
compiler="/c/Program Files/Windhawk/Compiler"
mkdir -p "$here/bin"
[[ $# -gt 0 ]] || set -- "$here"/src/*.cpp
for item in "$@"; do
    name="$(basename "$item" .cpp)"
    src="$here/src/$name.cpp"
    (cd "$compiler" && ./bin/clang++.exe -std=c++23 -O2 -static -municode -DUNICODE -D_UNICODE \
        -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DNTDDI_VERSION=0x0A000008 -I include \
        -target x86_64-w64-mingw32 "$(cygpath -w "$src")" -o "$(cygpath -w "$here/bin/$name.exe")" \
        -luser32 -lkernel32 -ld3d11 -ldxgi -lwinmm -ld2d1 -ldwrite -ldcomp -ldwmapi -lole32 -loleaut32 -luuid -lgdi32 \
        -lruntimeobject -lwindowsapp -lshell32 -lshlwapi -ld3dcompiler -lpsapi)
    echo "ok $name"
done
