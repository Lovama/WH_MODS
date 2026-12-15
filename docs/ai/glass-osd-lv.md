# Avisos de vidro (lv) (`glass-osd-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/glass-osd/glass-osd-lv.wh.cpp` (1467 linhas) · versão 1.0 · roda em `explorer.exe` · x86-64
- **O que faz:** Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume) e Shift + roda na barra (brilho, passo de 1%)
- **Configurações** (5): `volumeStep`, `brightnessStep`, `volumeKeys`, `taskbarWheel`, `holdMs`
- **Ganchos e escutas** (3):
  - 1349: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
  - 1399: `WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook, &InputSiteWindowProc_Original);`
  - 1434: `WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);`
- **Mapa** (56 funções): 92 LvHandlerFailed · 119 LvThreadJob · 125 LvThreadStart · 141 LvThread · 154 capture · 155 directx · 156 direct3d11 · 167 LoadSettings · 206 LvFrameMeter · 303 IGraphicsCaptureItemInterop · 307 IDirect3DDxgiInterfaceAccess · 313 Gfx · 327 FamilyExists · 338 EnsureGfx · 390 Rgba · 395 LvThemeValue · 403 ThemeGlass · 408 RefreshTheme · 421 Capture · 442 RequestBorderless · 465 OnFrame · 503 StopCapture · 528 StartCapture · 595 NowMs · 606 SinceMs · 617 EaseInOut · 624 Ease · 635 TargetBitmap · 644 Present · 669 WithEndpointVolume · 685 ChangeVolume · 719 BrightnessThread · 788 Kind · 789 Phase · 795 Card · 828 SetTimerStage · 836 IconFor · 845 Glass · 847 RenderChrome · 930 RenderFill · 950 RenderBack · 983 ReleaseVisuals · 992 BuildVisuals · 1088 CurrentOpacity · 1094 AnimateOpacity · 1108 AnimateBar · 1124 PlaceWindow · 1142 Show · 1186 OnTimer · 1209 OnVolume · 1215 OnBrightness · 1229 OsdWndProc · 1269 OsdThread · 1331 KeyboardProc · 1345 KeysThread · 1362 IsTaskbarWindow · 1369 InputSiteWindowProc_Hook · 1387 HookInputSite · 1404 HookExistingTaskbar · 1416 CreateWindowInBand_Hook · 1430 Wh_ModInit · 1446 Wh_ModAfterInit · 1450 Wh_ModUninit · 1465 Wh_ModSettingsChanged

<!-- /auto -->

## Notas

- **Por que existe:** ideias 24 e 35 (14/12). Substitui o aviso de volume do Windows por um
  cartão de vidro ao vivo e põe o brilho no Shift + roda da barra. **Substitui o mod oficial
  `taskbar-volume-control`**, que ficou desligado (backup da chave em `backups/`).
- **Decisões do dono:** cartão embaixo no centro, acima da barra (onde o Windows mostra); volume
  e brilho; o aviso do Windows some (teclas, roda na barra, Shift + roda). Volume com passo 2
  (como o oficial); brilho passo 1% (ele usa o brilho perto de 5-10%).
- **Partes:** linha "Avisos" (janela + DirectComposition; a animação roda no relógio do DWM
  com `Ease` cúbico in-out; sem laço de quadros), "Avisos: teclas" (só o gancho
  `WH_KEYBOARD_LL`, nada mais, para a digitação nunca esperar), "Avisos: brilho" (DDC/CI é lento,
  dezenas de ms; aplica sempre o alvo mais novo). A roda é o gancho do wndproc do InputSite
  da barra (como o oficial faz; subclassificar derruba o inputsite.dll).
- **Teclas de volume:** o gancho engole `VK_VOLUME_UP/DOWN/MUTE` (o Windows não vê, então não
  mostra o aviso dele) e o mod muda o volume pelo `IAudioEndpointVolume`. A roda da ilha (Media
  Island) manda essas teclas e por isso também cai aqui.
- **Armadilhas:** a janela tem `WDA_EXCLUDEFROMCAPTURE` (o vidro não se vê a si mesmo), então
  **nenhuma foto de tela mostra o cartão**: conferir pela janela `GlassOsdLv` (visível/rect) ou
  pelos olhos do dono. O DDC/CI recusa às vezes uma leitura logo depois de outra: até 4
  tentativas. O Shift da ferramenta de teste (computer-use) não chega segurado: a roda vira
  volume. Testar o brilho com `PostMessage(GlassOsdLv, WM_APP+0x502, 120, 1)`.
- **Vidro compartilhado (15/12):** o núcleo de vidro (D3D11/D2D/DComp, captura WGC, `OnFrame`,
  `Ease`, `Present`) vem da peça `shared/lv-vidro.h`, igual nos 4 mods de vidro novos. Corrigir lá
  (`tools/shared.py` copia); o mod só define antes os nomes e `kLvCaptureWithFrame`.
- **Quadros (15/12):** peça `shared/lv-quadros.h`; cada aparição grava uma linha em
  `%LOCALAPPDATA%\lv-quadros.log` (o `verify.sh` mostra a última).
