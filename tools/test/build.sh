#!/usr/bin/env bash
# Compila as ferramentas de teste (src/*.cpp) em tools/test/bin com o Clang do Windhawk.
# Uso: tools/test/build.sh
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
compiler="/c/Program Files/Windhawk/Compiler"
mkdir -p "$here/bin"
for src in "$here"/src/*.cpp; do
    name="$(basename "$src" .cpp)"
    (cd "$compiler" && ./bin/clang++.exe -std=c++23 -O2 -static -municode -DUNICODE -D_UNICODE \
        -target x86_64-w64-mingw32 "$(cygpath -w "$src")" -o "$(cygpath -w "$here/bin/$name.exe")" -luser32 -lkernel32 -ld3d11 -ldxgi -lwinmm)
    echo "ok $name"
done
