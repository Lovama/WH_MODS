# Atalhos ao segurar Win (lv) (`win-hold-shortcuts-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/win-hold-shortcuts/win-hold-shortcuts-lv.wh.cpp` (1531 linhas) · versão 1.0.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Segurar a tecla Windows mostra um cartão de vidro ao vivo com os atalhos do Windows, do Explorador e dos mods; soltando o Win, dá para pesquisar e usar um atalho
- **Configurações** (1): `holdMs`
- **Ganchos e escutas** (1):
  - 1499: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
- **Mapa** (53 funções): 74 LvHandlerFailed · 101 LvThreadJob · 107 LvThreadStart · 123 LvThread · 136 capture · 137 directx · 138 direct3d11 · 145 LoadSettings · 177 LvFrameMeter · 274 IGraphicsCaptureItemInterop · 278 IDirect3DDxgiInterfaceAccess · 284 Gfx · 298 FamilyExists · 309 EnsureGfx · 361 Rgba · 366 LvThemeValue · 374 ThemeGlass · 379 RefreshTheme · 392 Capture · 414 RequestBorderless · 439 LvGlassJoinAccess · 446 OnFrame · 484 StopCapture · 509 StartCapture · 576 NowMs · 587 SinceMs · 598 EaseInOut · 605 Ease · 616 TargetBitmap · 625 Present · 651 Shortcut · 721 Fold · 734 KeysOf · 768 PressKeys · 791 Phase · 796 Line · 802 Card · 829 SetWaitable · 835 Glass · 838 Layout · 890 DrawKeys · 923 RenderContent · 1051 RenderBack · 1084 ReleaseVisuals · 1092 BuildVisuals · 1179 CurrentOpacity · 1185 AnimateOpacity · 1198 Redraw · 1204 Open · 1235 Close · 1245 Run · 1258 HitLine · 1268 CardWndProc · 1365 OnHoldTimer · 1370 OnCloseTimer · 1378 UiThread · 1440 ReleaseWinQuietly · 1451 KeyboardProc · 1495 KeysThread · 1506 Wh_ModInit · 1514 Wh_ModUninit · 1529 Wh_ModSettingsChanged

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
- **20/12:** a peça `lv-vidro` guarda a linha da permissão "sem borda" e o `Wh_ModUninit` espera por ela (`LvGlassJoinAccess`): descarregar o mod nos 5 s da primeira pergunta deixava a linha rodando código que já tinha saído.
- **1.0.2 (21/12): atalhos novos dos mods (o dono perguntou se estava atualizado: não estava).** Seis linhas em
  "Mods (lv)": Ctrl+Alt+Tab (Flip 3D, mesmo app), Alt+F4 (Desligar de vidro), Ctrl+Shift+T (Explorer GPU),
  Ctrl+Roda num app (Glass OSD), Shift+Clique no X (Miniaturas), 2 cliques no X (Window Motion, app travado).
  Eram 56 linhas no limite de 3×19; agora 62 em 3×22 (cartão 84 px mais alto). Ctrl+Alt+Tab e Alt+F4 não são
  apertados pelo cartão (agiriam nele mesmo). **Ao criar um atalho num mod, pôr a linha aqui.** Instalado: verify OK;
  a tela fica com o dono (o cartão sai das capturas).
