# Área de transferência (lv) (`clipboard-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/clipboard/clipboard-lv.wh.cpp` (2337 linhas) · versão 1.1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Histórico da área de transferência em vidro: Win+V abre perto do cursor de texto, com busca, imagens, arquivos e itens fixados
- **Configurações** (5): `winV`, `maxItems`, `images`, `files`, `shelf`
- **Ganchos e escutas** (3):
  - 1152: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyHook, self, 0);`
  - 1188: `if (g_listener && !AddClipboardFormatListener(g_listener)) Wh_Log(L"AddClipboardFormatListener falho`
  - 2310: `Wh_SetFunctionHook(doDragDrop, reinterpret_cast<void*>(DoDragDrop_Hook),`
- **Mapa** (91 funções): 108 capture · 109 directx · 110 direct3d11 · 116 LvHandlerFailed · 143 LvThreadJob · 149 LvThreadStart · 165 LvThread · 196 IGraphicsCaptureItemInterop · 200 IDirect3DDxgiInterfaceAccess · 206 Gfx · 220 FamilyExists · 231 EnsureGfx · 283 Rgba · 288 LvThemeValue · 296 ThemeGlass · 301 RefreshTheme · 314 Capture · 336 RequestBorderless · 361 LvGlassJoinAccess · 368 OnFrame · 406 StopCapture · 431 StartCapture · 498 NowMs · 509 SinceMs · 520 EaseInOut · 527 Ease · 538 TargetBitmap · 547 Present · 568 Expand · 579 Item · 586 Utf8 · 594 Wide · 602 ReadAll · 618 WriteAll · 632 IndexLock · 645 Split · 653 LoadIndex · 680 SaveIndex · 689 Ext · 691 DropPayload · 693 NowUnixMs · 701 BootUnixMs · 704 MyHeader · 706 SameBoot · 714 StartupCleanup · 744 HashOf · 753 PreviewOf · 770 DibToPng · 825 PngSize · 839 ClipCapture · 848 ClipBytes · 860 ReadClipboard · 903 Store · 987 CardJob · 992 CardThread · 1008 OpenCard · 1028 ShowCard · 1093 KeyHook · 1116 ListenerProc · 1146 UpdateKeyHook · 1163 ListenerThread · 1231 ShelfMode · 1237 ShelfItem · 1243 Shelf · 1281 DoDragDrop_Hook · 1289 SetShelfStage · 1296 ShelfGlass · 1298 LoadItemIcon · 1343 PruneShelf · 1351 DrawShelfText · 1365 DrawCardBase · 1421 ShelfRowRect · 1427 ShelfClearRect · 1433 Layout · 1444 RenderTab · 1474 RenderPanel · 1536 RenderShelfBack · 1569 SetBackClip · 1589 ReleaseShelfVisuals · 1599 BuildShelfVisuals · 1678 UpdateRegion · 1699 ShelfFullScreenBusy · 1716 EnsureShelfShown · 1737 HideShelf · 1748 OpenPanel · 1772 ClosePanel · 1794 RefreshShelf · 1811 AddShelfItems · 1841 HasFiles · 1854 SetDropLabel · 1873 ShelfDropTarget · 1961 ShelfHit · 1972 InPanel · 1977 InTab · 1982 ShowInFolder · 1990 DragOut · 2019 ShelfWndProc · 2144 OnShelfTimer · 2167 OnShelfTick · 2189 ShelfThread · 2257 StartShelf · 2271 StopShelf · 2287 LoadSettings · 2295 Wh_ModInit · 2315 Wh_ModAfterInit · 2319 Wh_ModUninit · 2332 Wh_ModSettingsChanged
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
- **20/12:** a peça `lv-vidro` guarda a linha da permissão "sem borda" e o `Wh_ModUninit` espera por ela (`LvGlassJoinAccess`): descarregar o mod nos 5 s da primeira pergunta deixava a linha rodando código que já tinha saído.
