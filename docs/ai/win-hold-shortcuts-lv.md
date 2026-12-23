# Atalhos ao segurar Win (lv) (`win-hold-shortcuts-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/win-hold-shortcuts/win-hold-shortcuts-lv.wh.cpp` (1821 linhas) · versão 1.0.5 · roda em `explorer.exe` · x86-64
- **O que faz:** Segurar a tecla Windows mostra um cartão de vidro ao vivo com os atalhos do Windows, do Explorador e dos mods; soltando o Win, dá para pesquisar e usar um atalho
- **Configurações** (1): `holdMs`
- **Ganchos e escutas** (1):
  - 1789: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
- **Mapa** (62 funções): 45 LvOnlyOne · 103 LvHandlerFailed · 130 LvThreadJob · 136 LvThreadStart · 152 LvThread · 165 capture · 166 directx · 167 direct3d11 · 174 LoadSettings · 206 LvFrameMeter · 306 IGraphicsCaptureItemInterop · 310 IDirect3DDxgiInterfaceAccess · 316 Gfx · 334 LvGfxNew · 339 FamilyExists · 350 EnsureGfx · 403 Rgba · 408 LvThemeValue · 416 ThemeGlass · 421 RefreshTheme · 435 LvGlassArea · 440 Capture · 468 LvGlassUse · 493 RequestBorderless · 523 LvGlassScreen · 536 LvGlassWatchScreen · 566 LvGlassJoinAccess · 580 LvLook · 582 LvGlassLook · 616 LvGlassProbe · 650 LvGlassDiffers · 673 OnFrame · 720 StopCapture · 747 StartCapture · 833 LvGlassFrame · 852 NowMs · 863 SinceMs · 874 EaseInOut · 881 Ease · 892 TargetBitmap · 901 Present · 927 Shortcut · 998 Fold · 1011 KeysOf · 1045 PressKeys · 1068 Phase · 1073 Line · 1079 Card · 1106 SetWaitable · 1112 Glass · 1115 Layout · 1167 DrawKeys · 1200 RenderContent · 1328 RenderBack · 1362 ReleaseVisuals · 1370 BuildVisuals · 1457 CurrentOpacity · 1463 AnimateOpacity · 1476 Redraw · 1482 Open · 1514 Close · 1524 Run · 1537 HitLine · 1547 CardWndProc · 1642 OnHoldTimer · 1647 OnCloseTimer · 1655 UiThread · 1726 ReleaseWinQuietly · 1737 KeyboardProc · 1785 KeysThread · 1796 Wh_ModInit · 1804 Wh_ModUninit · 1819 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 269 (Quem é o único — vários `explorer.exe` ()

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
- **1.0.3 (21/12): o vidro novo** (peça `lv-vidro`): até 180 quadros/s (a captura parava em 60) e só redesenha quando algo
  muda atrás do cartão; antes o próprio cartão contava como mudança e ele se redesenhava sem parar. Com a tela apagada a
  captura fecha; se o driver de vídeo reinicia, os visuais são refeitos.
  - **Depois de Win+L o cartão não abria:** a soltura do Win acontece com o PC bloqueado e não chega ao gancho, e a
    próxima descida parecia repetição. Só é repetição se a última descida foi há menos de 1,5 s.
  - Só um Explorer tem o cartão (`LvOnlyOne`, `Local\lv-win-hold-shortcuts`).
- **1.0.4 (22/12):** a linha do Win+Alt+N (Noite) e "desenhar, editar" na busca da Barra de captura.
- **1.0.5 (23/12): devolve a placa de vídeo ao ser desligado ou trocado (P-047).** Faltava aqui o `Commit` depois de soltar os visuais: cada versão nova
  deixava uma placa viva no Explorer até ele reiniciar. Se algo ainda a segura, ela fica de propósito (P-048). Medido: 210 linhas do driver antes e
  depois de instalar.
