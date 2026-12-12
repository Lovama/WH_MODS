#!/usr/bin/env bash
# Compiles tools/nv-profile.cpp (NVIDIA driver profile for lv-convert.exe) with
# Windhawk's Clang into tools/nv-profile.exe. Run the exe from an elevated prompt:
#   tools/nv-profile.exe backup <file.nip> | create | delete | show
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
src="$(cygpath -w "$root/tools/nv-profile.cpp")"
out="$(cygpath -w "$root/tools/nv-profile.exe")"
(cd "/c/Program Files/Windhawk/Compiler" && ./bin/clang++.exe -std=c++23 -O2 -static -municode \
    -target x86_64-w64-mingw32 "$src" -o "$out")
echo "built $out"
