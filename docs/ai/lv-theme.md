# Tema (lv) (`lv-theme`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/lv-theme/lv-theme.wh.cpp` (202 linhas) · versão 1.0.3 · roda em `windhawk.exe`
- **O que faz:** Uma cor de destaque e um vidro para todos os mods (lv), ajustados num lugar só
- **Configurações** (4): `accent`, `glassTint`, `glassVeil`, `glassBlur`
- **Ganchos e escutas** (1):
  - 165: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (12 funções): 63 Role · 67 ParseHex · 79 StringSetting · 86 Broadcast · 91 WriteTheme · 112 ClearTheme · 117 KeepAlive · 122 EntryPoint_Hook · 126 IsWindhawkProcess · 136 Wh_ModInit · 170 Wh_ModAfterInit · 194 Wh_ModSettingsChanged · 198 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 11 (Tema único — `Tema (lv)`), 41 (Posição exata de um item — Explorer GPU), 55 (Progresso do conversor — Media Island), 71 (Uma animação só — `LvMotionSkip`), 86 (Vidro próprio — Translucent Windows), 90 (Espiar com Espaço — lv-stage.dll), 112 (Progresso na ilha — a mesma tabela do co), 122 (Em uso — lv-stage.dll e o modo disco do ) e mais 2 · `docs/TESTES.md`: 5 (island-media-controls-lv (1.0.15-lv.10, ), 38 (explorer-gpu-lv 1.1.1-lv.1 (curvas sem m), 54 (explorer-gpu-lv 1.1.1-lv.4 (tudo de uma ), 78 (modern-run-dialog-ui-lv 7.0.1.0-lv.5 (op), 104 (desktop-marquee-fade-lv 1.0.0-lv.1 (cor ), 114 (magic-pointer-lv 1.0.5-lv.2 (cartão limp), 125 (magic-pointer-lv 1.0.5-lv.3 (voo da sele), 136 (magic-pointer-lv 1.0.5-lv.4 (só pt-BR/in) e mais 14 · `docs/HISTORICO.md`: 23 (Grupo A: Cortar vídeo (converter/tools/t), 41 (Grupo B: Conversor (lv-convert.cpp, cont), 82 (Grupo D: Em uso (mod novo `in-use-lv`, e), 107 (Grupo E: Espiar com Espaço (tools/peek.i), 132 (Grupo F: Media Island — pronto), 161 (Grupo G: Miniaturas da barra em vidro (f), 186 (Grupo H: Área de transferência em vidro )

<!-- /auto -->

## Notas

- **Tool mod** (`windhawk.exe`, 32 bits): sem `@architecture x86-64`, senão não carrega. Precisa de uma linha de execução própria, senão o processo fecha. Ao recarregar, o processo novo espera o mutex do velho.
- Publica a cor de destaque e o vidro (tom, véu, desfoque) para os outros mods. O contrato e a mensagem de mudança estão em `docs/CONEXOES.md`. Sem ele, cada mod usa os próprios padrões.
