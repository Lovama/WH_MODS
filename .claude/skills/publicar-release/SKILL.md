---
name: publicar-release
description: Empacotar e publicar uma versão do lv-convert no GitHub (Lovama/WH_MODS releases). Publicar só com o "sim" do dono.
---

# Release do conversor

1. Compilar: `tools/build-converter.sh`; conferir um cartão e uma conversão (skill `testar-cartao`).
2. Pacote em `release/` (fora do git): `release/pkg/` com `lv-convert.exe`, `lv-stage.dll` (de
   `%LOCALAPPDATA%\Programs\lv-convert`) e `LEIAME.txt` (atualizar a versão e as novidades). No PowerShell,
   dentro de `release/pkg`:
   `Compress-Archive -Force -Path lv-convert.exe,lv-stage.dll,LEIAME.txt -DestinationPath ..\lv-convert-<versão>-win-x64.zip`.
   Conferir o conteúdo do zip.
3. Texto da release em pt-BR: o que há de novo, como instalar (com os mods Context Menu (lv) etc.),
   requisitos (Windows 11 x64, Windhawk).
4. Publicar (só com o "sim" do dono): com `gh` autenticado, `gh release create v<versão> <zip> --title ... --notes-file ...`;
   senão, o formulário `github.com/Lovama/WH_MODS/releases/new` no navegador do app. O dono faz o login;
   eu preencho, mostro e só clico em Publicar com o OK dele.
5. Atualizar `README.md` (link da versão) e `docs/PLANO.md`.
