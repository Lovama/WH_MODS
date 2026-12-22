# Tema (lv) (`lv-theme`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/lv-theme/lv-theme.wh.cpp` (403 linhas) · versão 1.1.1 · roda em `windhawk.exe`
- **O que faz:** Uma cor de destaque e um vidro para todos os mods (lv), ajustados num lugar só
- **Configurações** (5): `accent`, `accentFromWallpaper`, `glassTint`, `glassVeil`, `glassBlur`
- **Ganchos e escutas** (1):
  - 366: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (17 funções): 75 Role · 85 ParseHex · 97 StringSetting · 104 Broadcast · 109 WriteTheme · 135 ClearTheme · 142 WallpaperPath · 162 FileKey · 171 HslToRgb · 190 AccentFromImage · 271 RefreshWallAccent · 293 KeepAlive · 323 EntryPoint_Hook · 327 IsWindhawkProcess · 337 Wh_ModInit · 371 Wh_ModAfterInit · 395 Wh_ModSettingsChanged · 399 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 11 (Tema único — `Tema (lv)`) · `docs/TESTES-antigos.md`: 223 (Conexões (2026-12-12): Tema, Espiar com ), 410 (Miniaturas da barra (lv) 1.2.1-lv.1 (202)

<!-- /auto -->

## Notas

- **Tool mod** (`windhawk.exe`, 32 bits): sem `@architecture x86-64`, senão não carrega. Precisa de uma linha de execução própria, senão o processo fecha. Ao recarregar, o processo novo espera o mutex do velho.
- Publica a cor de destaque e o vidro (tom, véu, desfoque) para os outros mods. O contrato e a mensagem de mudança estão em `docs/CONEXOES.md`. Sem ele, cada mod usa os próprios padrões.
- **1.1 (20/12): cor tirada do fundo**, opção `accentFromWallpaper`. **O dono testou e recusou** ("gosto mais do roxo
  padrão"): desligada no registro e **desligada por padrão** no código. Desligada, vale a cor de `accent` ou a do
  Windows (o roxo). Como funciona, se um dia for religada: a linha que segura o processo vigia
  `HKCU\Control Panel\Desktop`, `HKCU\Software\Lovama` (com subchaves, pega o Fundo animado; a escrita do próprio
  Tema volta sem efeito porque a foto não mudou) e a pasta `Themes` (apresentação de slides); espera 700 ms e
  recalcula só se o caminho ou o arquivo mudou. A foto: `Fundo\Image`, senão `WallPaper`, senão
  `TranscodedWallpaper`. A cor: WIC reduz a 96 px; matizes em 24 faixas com peso saturação × brilho (cinza e preto
  não votam); média da faixa vencedora com as vizinhas; saturação 45–85 %, luminosidade 50–62 %. A galáxia do dono
  é quase toda cinza e dá um âmbar `#B97946`. Não muda a cor do Windows, só a dos mods (lv). Ver DECISOES.
- **1.1.1 (20/12):** só o padrão de `accentFromWallpaper` passou a ser desligado (o dono recusou a cor do fundo).
