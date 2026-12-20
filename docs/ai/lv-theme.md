# Tema (lv) (`lv-theme`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/lv-theme/lv-theme.wh.cpp` (403 linhas) · versão 1.1 · roda em `windhawk.exe`
- **O que faz:** Uma cor de destaque e um vidro para todos os mods (lv), ajustados num lugar só
- **Configurações** (5): `accent`, `accentFromWallpaper`, `glassTint`, `glassVeil`, `glassBlur`
- **Ganchos e escutas** (1):
  - 366: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (17 funções): 75 Role · 85 ParseHex · 97 StringSetting · 104 Broadcast · 109 WriteTheme · 135 ClearTheme · 142 WallpaperPath · 162 FileKey · 171 HslToRgb · 190 AccentFromImage · 271 RefreshWallAccent · 293 KeepAlive · 323 EntryPoint_Hook · 327 IsWindhawkProcess · 337 Wh_ModInit · 371 Wh_ModAfterInit · 395 Wh_ModSettingsChanged · 399 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 11 (Tema único — `Tema (lv)`) · `docs/TESTES.md`: 220 (Conexões (2026-12-12): Tema, Espiar com ), 407 (Miniaturas da barra (lv) 1.2.1-lv.1 (202)

<!-- /auto -->

## Notas

- **Tool mod** (`windhawk.exe`, 32 bits): sem `@architecture x86-64`, senão não carrega. Precisa de uma linha de execução própria, senão o processo fecha. Ao recarregar, o processo novo espera o mutex do velho.
- Publica a cor de destaque e o vidro (tom, véu, desfoque) para os outros mods. O contrato e a mensagem de mudança estão em `docs/CONEXOES.md`. Sem ele, cada mod usa os próprios padrões.
