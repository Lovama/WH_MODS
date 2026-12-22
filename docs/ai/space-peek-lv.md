# Espiar com Espaço (lv) (`space-peek-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/space-peek/space-peek-lv.wh.cpp` (407 linhas) · versão 1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Espaço numa pasta ou na área de trabalho mostra o arquivo selecionado num cartão de vidro, como o Quick Look
- **Configurações** (1): `desktop`
- **Ganchos e escutas** (1):
  - 393: `if (!WindhawkUtils::SetFunctionHook(TranslateMessage, TranslateMessage_Hook, &TranslateMessage_Origi`
- **Mapa** (18 funções): 73 PeekItems · 84 ClassOf · 92 IsItemList · 103 ModifiersDown · 111 BrowserFor · 128 PeekList · 134 PathOf · 146 BuildPeekList · 222 SelectPeekItem · 240 Expand · 250 PeekJob · 255 PeekThread · 271 StartPeek · 334 HandleSpace · 354 NoteKey · 366 TranslateMessage_Hook · 386 LoadSettings · 390 Wh_ModInit · 400 Wh_ModUninit · 405 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 97 (Espiar com Espaço — lv-stage.dll) · `docs/TESTES-antigos.md`: 223 (Conexões (2026-12-12): Tema, Espiar com ), 361 (Espiar 2: vídeo e som tocando, setas, pa) · `docs/HISTORICO.md`: 146 (Grupo E: Espiar com Espaço (tools/peek.i)

<!-- /auto -->

## Notas

- **Divisão:** o mod só detecta o Espaço numa pasta ou na área de trabalho e passa a lista da pasta na ordem da tela (`IFolderView::Items` com `SVGIO_FLAG_VIEWORDER`) e o índice. O cartão é o `peek` (`converter/tools/peek.inc`, ficha [lv-convert](lv-convert.md)).
- ←/→ trocam o arquivo no mesmo cartão e mudam a seleção na pasta (`IFolderView::SelectItem`). Digitando um nome para achar um arquivo, o Espaço continua sendo espaço.
