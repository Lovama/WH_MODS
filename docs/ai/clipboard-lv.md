# Área de transferência (lv) (`clipboard-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/clipboard/clipboard-lv.wh.cpp` (2326 linhas) · versão 1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Histórico da área de transferência em vidro: Win+V abre perto do cursor de texto, com busca, imagens, arquivos e itens fixados
- **Configurações** (5): `winV`, `maxItems`, `images`, `files`, `shelf`
- **Ganchos e escutas** (3):
  - 1142: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, self, 0);`
  - 1178: `if (g_listener && !AddClipboardFormatListener(g_listener)) Wh_Log(L"AddClipboardFormatListener falho`
  - 2300: `Wh_SetFunctionHook(doDragDrop, reinterpret_cast<void*>(DoDragDrop_Hook),`
- **Mapa** (90 funções): 108 capture · 109 directx · 110 direct3d11 · 116 LvHandlerFailed · 143 LvThreadJob · 149 LvThreadStart · 165 LvThread · 196 IGraphicsCaptureItemInterop · 200 IDirect3DDxgiInterfaceAccess · 206 Gfx · 220 FamilyExists · 231 EnsureGfx · 283 Rgba · 288 LvThemeValue · 296 ThemeGlass · 301 RefreshTheme · 314 Capture · 335 RequestBorderless · 358 OnFrame · 396 StopCapture · 421 StartCapture · 488 NowMs · 499 SinceMs · 510 EaseInOut · 517 Ease · 528 TargetBitmap · 537 Present · 558 Expand · 569 Item · 576 Utf8 · 584 Wide · 592 ReadAll · 608 WriteAll · 622 IndexLock · 635 Split · 643 LoadIndex · 670 SaveIndex · 679 Ext · 681 DropPayload · 683 NowUnixMs · 691 BootUnixMs · 694 MyHeader · 696 SameBoot · 704 StartupCleanup · 734 HashOf · 743 PreviewOf · 760 DibToPng · 815 PngSize · 829 ClipCapture · 838 ClipBytes · 850 ReadClipboard · 893 Store · 977 CardJob · 982 CardThread · 998 OpenCard · 1018 ShowCard · 1083 KeyHook · 1106 ListenerProc · 1136 UpdateKeyHook · 1153 ListenerThread · 1221 ShelfMode · 1227 ShelfItem · 1233 Shelf · 1271 DoDragDrop_Hook · 1279 SetShelfStage · 1286 ShelfGlass · 1288 LoadItemIcon · 1333 PruneShelf · 1341 DrawShelfText · 1355 DrawCardBase · 1411 ShelfRowRect · 1417 ShelfClearRect · 1423 Layout · 1434 RenderTab · 1464 RenderPanel · 1526 RenderShelfBack · 1559 SetBackClip · 1579 ReleaseShelfVisuals · 1589 BuildShelfVisuals · 1668 UpdateRegion · 1689 ShelfFullScreenBusy · 1706 EnsureShelfShown · 1727 HideShelf · 1738 OpenPanel · 1762 ClosePanel · 1784 RefreshShelf · 1801 AddShelfItems · 1831 HasFiles · 1844 SetDropLabel · 1863 ShelfDropTarget · 1951 ShelfHit · 1962 InPanel · 1967 InTab · 1972 ShowInFolder · 1980 DragOut · 2009 ShelfWndProc · 2134 OnShelfTimer · 2157 OnShelfTick · 2179 ShelfThread · 2247 StartShelf · 2261 StopShelf · 2277 LoadSettings · 2285 Wh_ModInit · 2305 Wh_ModAfterInit · 2309 Wh_ModUninit · 2321 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 184 (Área de transferência — o mod guarda, o ), 239 (Prateleira — arrasto do Explorador) · `docs/TESTES.md`: 409 (Área de transferência (lv) 1.0 + cartão ), 622 (Área de transferência (lv) 1.1: pratelei) · `docs/HISTORICO.md`: 213 (Grupo H: Área de transferência em vidro )

<!-- /auto -->

## Notas

- **Divisão:** o mod guarda (escuta a área de transferência e grava `%LOCALAPPDATA%\lv-clipboard`); o cartão `clip` (`converter/tools/clip.inc`, ficha [lv-convert](lv-convert.md)) mostra e cola. O contrato está em `docs/CONEXOES.md`.
- **Um só ouvinte:** o mutex `Local\lv-clipboard-listener`. Pode haver vários `explorer.exe` (pastas em processo separado, ou um aberto pelo shell elevado, que tem todos os mods). Sem o mutex, um deles apagava o histórico e brigava pelo Win+V.
- **Histórico:** o cabeçalho guarda a hora em que o Windows ligou (±60 s). Os não fixados só somem quando o **Windows** reinicia, não numa queda do Explorer.
- **Win+V:** gancho `WH_KEYBOARD_LL`. Engole o V (descida, repetição e subida) e injeta a tecla vazia 0xE8 para o Iniciar não abrir. Só pega com o Win apertado, sem Alt, Ctrl ou Shift (o Flip 3D também tem gancho de teclado; `conflicts.py` conhece os dois).
- **Ignora:** `ExcludeClipboardContentFromMonitorProcessing`, `Clipboard Viewer Ignore` e `CanIncludeInClipboardHistory`=0 (senhas). Um item com `LvClipboardOwn` (vindo do próprio cartão) só sobe para o topo.
- **Armadilha:** colar num app elevado não funciona (o UIPI bloqueia as teclas do Explorer); o log diz isso.
- **Testar:** abrir o cartão pelo hospedeiro (`tools/test/tooltest.ps1`). No Explorer de verdade, nunca abrir janelas pelo `explorer.exe` do shell elevado: isso cria outro Explorer, com os mods.
- **Prateleira (1.1, 19/12, ideia 43).** Decisões do dono: **borda direita**, **sempre mover** ao arrastar para
  fora, **some ao reiniciar**. Bloco `// ==== Prateleira` (antes do `LoadSettings`); usa as peças lv-base e
  lv-vidro (a `struct Capture` do histórico virou `ClipCapture` por causa da peça).
  - Gancho em `ole32!DoDragDrop` em todo Explorer: posta `WM_LV_DRAG` (1/0) na janela `LvShelf` (FindWindow,
    vale entre processos do Explorer). Só arrastos que saem do Explorador (pastas, área de trabalho) mostram a
    prateleira; os de outros apps não.
  - Janela única (mutex `Local\lv-shelf`), linha de execução STA (`OleInitialize`, `RegisterDragDrop`), região
    da janela = aba + faixa de 6 px da altura da tela (só arrastando) + painel aberto.
  - Soltar na prateleira: efeito LINK (ou COPY) e rótulo "Guardar na prateleira": a origem não mexe no
    arquivo; guarda só o caminho (até 12). Arrastar para fora: `SHDoDragDrop` só com `DROPEFFECT_MOVE`
    (o Explorador move, Ctrl+Z desfaz); o item sai da lista quando o arquivo some do caminho (tique de 1 s).
  - A aba não tem vidro ao vivo (cor sólida), para não capturar a tela enquanto houver itens; o painel tem
    (a captura roda com ele aberto e mais 5 s).
  - Tela cheia: **não usar `QUNS_BUSY`**: com a barra que se esconde, toda janela maximizada conta como
    ocupada e a aba sumia (medido). Vale D3D exclusivo, apresentação ou janela sem título cobrindo o monitor.
  - Testado com arrastos de verdade (`scratchpad/shelf/shelftest.ps1`, roda em integridade média por
    `runas /trustlevel:0x20000`; a posição do ícone vem do contrato item-rect do Explorer GPU): arquivo
    guardado sem sair do lugar; aba → painel; arrastado para outra pasta = movido.
  - Armadilha: descarregar o mod no meio de um arrasto do Explorer volta para o gancho já descarregado.
