# Tema (lv) (`lv-theme`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/lv-theme/lv-theme.wh.cpp` (202 linhas) · versão 1.0.3 · roda em `windhawk.exe`
- **O que faz:** Uma cor de destaque e um vidro para todos os mods (lv), ajustados num lugar só
- **Configurações** (4): `accent`, `glassTint`, `glassVeil`, `glassBlur`
- **Ganchos e escutas** (1):
  - 165: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (12 funções): 63 Role · 67 ParseHex · 79 StringSetting · 86 Broadcast · 91 WriteTheme · 112 ClearTheme · 117 KeepAlive · 122 EntryPoint_Hook · 126 IsWindhawkProcess · 136 Wh_ModInit · 170 Wh_ModAfterInit · 194 Wh_ModSettingsChanged · 198 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 11 (Tema único — `Tema (lv)`) · `docs/TESTES.md`: 220 (Conexões (2026-12-12): Tema, Espiar com ), 407 (Miniaturas da barra (lv) 1.2.1-lv.1 (202)

<!-- /auto -->

## Notas

- **Tool mod** (`windhawk.exe`, 32 bits): sem `@architecture x86-64`, senão não carrega. Precisa de uma linha de execução própria, senão o processo fecha. Ao recarregar, o processo novo espera o mutex do velho.
- Publica a cor de destaque e o vidro (tom, véu, desfoque) para os outros mods. O contrato e a mensagem de mudança estão em `docs/CONEXOES.md`. Sem ele, cada mod usa os próprios padrões.
