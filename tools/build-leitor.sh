#!/usr/bin/env bash
# Compila leitor/lv-leitor.cpp com o Clang do Windhawk e instala o Leitor (lv) em %LOCALAPPDATA%\Programs\lv-leitor.
# Uso: tools/build-leitor.sh            compila e instala (um Leitor aberto continua com a versão velha até fechar)
#      tools/build-leitor.sh <pasta>    compila para essa pasta (testes)
# Associar aos .md: python tools/leitor_registro.py
# O SDK do WebView2 fica em leitor/sdk (fora do git); se faltar, é baixado do nuget.org e conferido pelo SHA-256.
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
sdk="$root/leitor/sdk"
version=1.0.4402.50
sha=ce932a5fc2e49a050839434eec3d31f8ff0b7cb8e2ffcc79cb541b256f4b1f2b
if [[ ! -e "$sdk/WebView2.h" || ! -e "$sdk/WebView2Loader.dll" ]]; then
    tmp="$(mktemp -d)"
    curl -sfL -o "$tmp/sdk.zip" "https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/$version/microsoft.web.webview2.$version.nupkg"
    echo "$sha  $tmp/sdk.zip" | sha256sum -c - >/dev/null || { echo "SDK do WebView2 diferente do esperado: nada foi usado"; exit 1; }
    mkdir -p "$sdk"
    unzip -qoj "$tmp/sdk.zip" build/native/include/WebView2.h build/native/x64/WebView2Loader.dll LICENSE.txt -d "$sdk"
fi
# O Clang do Windhawk (MinGW) não lê os identificadores do MIDL_INTERFACE: viram um cabeçalho.
[[ -e "$sdk/iids.h" ]] || python "$root/tools/leitor_registro.py" --iids "$sdk/WebView2.h" "$sdk/iids.h"

python "$root/tools/regras.py" "$root/leitor/lv-leitor.cpp"
dest="${1:-$(cygpath -u "$LOCALAPPDATA")/Programs/lv-leitor}"
mkdir -p "$dest/ui/lib"
dest="$(cd "$dest" && pwd)"
(cd "/c/Program Files/Windhawk/Compiler" && ./bin/clang++.exe -std=c++23 -O2 -static -municode -mwindows -Wall -Wno-unknown-pragmas \
    -DUNICODE -D_UNICODE -D__USE_MINGW_ANSI_STDIO=0 -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -DNTDDI_VERSION=0x0A000008 \
    -target x86_64-w64-mingw32 "$(cygpath -w "$root/leitor/lv-leitor.cpp")" -o "$(cygpath -w "$dest/lv-leitor.new.exe")" \
    -ldwmapi -ldwrite -lpathcch -lshlwapi -lshell32 -lole32 -luuid -luser32 -lgdi32 -ladvapi32 -lkernel32)
python "$root/tools/leitor_registro.py" --icone "$root/leitor/lv-leitor.ico" "$(cygpath -w "$dest/lv-leitor.new.exe")"
# Um Leitor aberto segura o .exe e a DLL: renomear um arquivo em uso pode; as sobras saem na próxima vez.
rm -f "${dest:?}"/*.old.* 2>/dev/null || true
for f in lv-leitor.exe WebView2Loader.dll; do
    if [[ -e "$dest/$f" ]]; then mv -f "$dest/$f" "$dest/$f.old.$RANDOM"; fi
done
mv -f "$dest/lv-leitor.new.exe" "$dest/lv-leitor.exe"
cp "$sdk/WebView2Loader.dll" "$dest/"
cp "$root"/leitor/ui/*.* "$dest/ui/"
cp "$root"/leitor/ui/lib/* "$dest/ui/lib/"
rm -f "${dest:?}"/*.old.* 2>/dev/null || true
echo "instalado $(cygpath -w "$dest/lv-leitor.exe")"
