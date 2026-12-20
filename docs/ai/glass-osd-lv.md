# Avisos de vidro (lv) (`glass-osd-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/glass-osd/glass-osd-lv.wh.cpp` (1771 linhas) · versão 1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume), Ctrl + roda sobre um app (volume só dele) e Shift + roda na barra (brilho, passo de 1%)
- **Configurações** (6): `volumeStep`, `brightnessStep`, `volumeKeys`, `taskbarWheel`, `appWheel`, `holdMs`
- **Ganchos e escutas** (3):
  - 1641: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
  - 1703: `WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook, &InputSiteWindowProc_Original);`
  - 1738: `WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);`
- **Mapa** (64 funções): 104 LvHandlerFailed · 131 LvThreadJob · 137 LvThreadStart · 153 LvThread · 166 capture · 167 directx · 168 direct3d11 · 180 LoadSettings · 221 LvFrameMeter · 318 IGraphicsCaptureItemInterop · 322 IDirect3DDxgiInterfaceAccess · 328 Gfx · 342 FamilyExists · 353 EnsureGfx · 405 Rgba · 410 LvThemeValue · 418 ThemeGlass · 423 RefreshTheme · 436 Capture · 457 RequestBorderless · 480 OnFrame · 518 StopCapture · 543 StartCapture · 610 NowMs · 621 SinceMs · 632 EaseInOut · 639 Ease · 650 TargetBitmap · 659 Present · 684 WithEndpointVolume · 700 ChangeVolume · 734 BrightnessThread · 803 Kind · 804 Phase · 810 Card · 845 SetTimerStage · 853 IconFor · 862 Glass · 864 RenderChrome · 952 RenderFill · 972 RenderBack · 1005 ReleaseVisuals · 1014 BuildVisuals · 1110 CurrentOpacity · 1116 AnimateOpacity · 1130 AnimateBar · 1146 PlaceWindow · 1164 Show · 1208 OnTimer · 1238 KnownFolder · 1239 KnownFolders · 1265 SameId · 1267 ProcessPath · 1278 ProcessHasId · 1316 AppAudio · 1321 FindAppAudio · 1384 AppIconBitmap · 1422 AppIdAt · 1464 OnAppVolume · 1493 OnVolume · 1499 OnBrightness · 1513 OsdWndProc · 1561 OsdThread · 1623 KeyboardProc · 1637 KeysThread · 1654 IsTaskbarWindow · 1661 InputSiteWindowProc_Hook · 1691 HookInputSite · 1708 HookExistingTaskbar · 1720 CreateWindowInBand_Hook · 1734 Wh_ModInit · 1750 Wh_ModAfterInit · 1754 Wh_ModUninit · 1769 Wh_ModSettingsChanged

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
- **1.1 (20/12): volume por app (ideia 36).** Ctrl + roda sobre o botão de um app na barra muda só o volume
  dele; o cartão mostra o ícone do app no lugar do alto-falante ("—" se o app não tem sessão de áudio agora).
  - O gancho do InputSite só posta `WM_OSD_APPWHEEL` (ponto da tela); a linha do cartão acha o app por UI
    Automation: o botão tem `AutomationId` = "Appid: <AUMID>" (andando para cima a partir do elemento sob o
    cursor; guardado 1 s para a mesma roda).
  - Sessões: todos os dispositivos de saída ativos (`IAudioSessionManager2`). Uma sessão é do app se o
    processo (ou um pai com o **mesmo exe**: Chrome, Discord; nunca o lançador) tem o AUMID: do pacote
    (`GetApplicationUserModelId`), de uma janela (`SHGetPropertyStoreForWindow`, PKEY_AppUserModel_ID) ou o
    caminho do exe, também na forma "{pasta conhecida}\resto" que a barra usa para apps sem id.
  - Ícone: `SHDefExtractIconW` 16 px → DIB de 32 bits pelo GDI → pré-multiplicado → `ID2D1Bitmap1`.
  - Testado com Ctrl + roda de verdade (SendInput) sobre o Media Player: achou o app e 1 sessão. Configuração
    `appWheel` (ligada). Falta o dono ver o cartão com o ícone e testar com Chrome/Discord/Spotify.
