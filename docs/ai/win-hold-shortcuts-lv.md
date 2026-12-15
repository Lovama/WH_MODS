# Atalhos ao segurar Win (lv) (`win-hold-shortcuts-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/win-hold-shortcuts/win-hold-shortcuts-lv.wh.cpp` (1513 linhas) · versão 1.0 · roda em `explorer.exe` · x86-64
- **O que faz:** Segurar a tecla Windows mostra um cartão de vidro ao vivo com os atalhos do Windows, do Explorador e dos mods; soltando o Win, dá para pesquisar e usar um atalho
- **Configurações** (1): `holdMs`
- **Ganchos e escutas** (1):
  - 1482: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
- **Mapa** (52 funções): 74 LvHandlerFailed · 101 LvThreadJob · 107 LvThreadStart · 123 LvThread · 136 capture · 137 directx · 138 direct3d11 · 145 LoadSettings · 177 LvFrameMeter · 274 IGraphicsCaptureItemInterop · 278 IDirect3DDxgiInterfaceAccess · 284 Gfx · 298 FamilyExists · 309 EnsureGfx · 361 Rgba · 366 LvThemeValue · 374 ThemeGlass · 379 RefreshTheme · 392 Capture · 413 RequestBorderless · 436 OnFrame · 474 StopCapture · 499 StartCapture · 566 NowMs · 577 SinceMs · 588 EaseInOut · 595 Ease · 606 TargetBitmap · 615 Present · 641 Shortcut · 705 Fold · 718 KeysOf · 751 PressKeys · 774 Phase · 779 Line · 785 Card · 812 SetWaitable · 818 Glass · 821 Layout · 873 DrawKeys · 906 RenderContent · 1034 RenderBack · 1067 ReleaseVisuals · 1075 BuildVisuals · 1162 CurrentOpacity · 1168 AnimateOpacity · 1181 Redraw · 1187 Open · 1218 Close · 1228 Run · 1241 HitLine · 1251 CardWndProc · 1348 OnHoldTimer · 1353 OnCloseTimer · 1361 UiThread · 1423 ReleaseWinQuietly · 1434 KeyboardProc · 1478 KeysThread · 1489 Wh_ModInit · 1497 Wh_ModUninit · 1511 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- **Por que existe:** ideia 5 (14/12). O PowerToys tem o Shortcut Guide (desligado no PC do
  dono); este vale por ser de vidro ao vivo e ter os atalhos dos mods.
- **Decisões do dono:** cartão de vidro com os atalhos do Windows, do Explorador e dos mods,
  **com uma barra de pesquisa** (ele pediu; "gostei muito dessa ideia"). Tempo de segurar: 1 s
  (padrão; ele não escolheu outro).
- **Tecla Win** (gancho `WH_KEYBOARD_LL` numa linha só dele): Win desce → o cartão arma um timer
  de 1 s; outra tecla com o Win (Win+E...) cancela. Win sobe com o cartão aberto → o gancho
  engole a soltura, toca a tecla vk `E8` (sem uso) e solta o Win de novo (injetado): o Iniciar só
  abre quando o Win sobe sem nada no meio. Depois disso o cartão pega o foco e a busca recebe
  o que se digita (`WM_CHAR`). Win de novo, Esc ou clique fora fecham.
- **Busca:** sem acento e sem maiúsculas (`Fold`), no nome, nas teclas, nas palavras extras
  (`tags`) e no grupo. Enter/clique usam o atalho (`PressKeys`) quando todas as partes são teclas
  de verdade; "Roda na barra" etc. só mostram.
- **Atalhos dos mods:** a lista `kShortcuts` é escrita à mão. Mod novo com atalho → pôr lá.
- **Teste:** a ferramenta de teste não aperta teclas no Explorer; o dono testa com o teclado.
  A janela é `WinHoldShortcutsLv` (excluída das capturas, como todo vidro).
- **Vidro compartilhado (15/12):** o núcleo de vidro (D3D11/D2D/DComp, captura WGC, `OnFrame`,
  `Ease`, `Present`) vem da peça `shared/lv-vidro.h`, igual nos 4 mods de vidro novos. Corrigir lá
  (`tools/shared.py` copia); o mod só define antes os nomes e `kLvCaptureWithFrame`.
- **Quadros (15/12):** peça `shared/lv-quadros.h`; cada aparição grava uma linha em
  `%LOCALAPPDATA%\lv-quadros.log` (o `verify.sh` mostra a última).
