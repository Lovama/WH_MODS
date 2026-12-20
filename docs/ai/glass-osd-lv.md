# Avisos de vidro (lv) (`glass-osd-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/glass-osd/glass-osd-lv.wh.cpp` (1782 linhas) · versão 1.1.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume), Ctrl + roda sobre um app (volume só dele) e Shift + roda na barra (brilho, passo de 1%)
- **Configurações** (6): `volumeStep`, `brightnessStep`, `volumeKeys`, `taskbarWheel`, `appWheel`, `holdMs`
- **Ganchos e escutas** (3):
  - 1651: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
  - 1713: `WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook, &InputSiteWindowProc_Original);`
  - 1748: `WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);`
- **Mapa** (65 funções): 104 LvHandlerFailed · 131 LvThreadJob · 137 LvThreadStart · 153 LvThread · 166 capture · 167 directx · 168 direct3d11 · 180 LoadSettings · 221 LvFrameMeter · 318 IGraphicsCaptureItemInterop · 322 IDirect3DDxgiInterfaceAccess · 328 Gfx · 342 FamilyExists · 353 EnsureGfx · 405 Rgba · 410 LvThemeValue · 418 ThemeGlass · 423 RefreshTheme · 436 Capture · 458 RequestBorderless · 483 LvGlassJoinAccess · 490 OnFrame · 528 StopCapture · 553 StartCapture · 620 NowMs · 631 SinceMs · 642 EaseInOut · 649 Ease · 660 TargetBitmap · 669 Present · 694 WithEndpointVolume · 710 ChangeVolume · 744 BrightnessThread · 813 Kind · 814 Phase · 820 Card · 855 SetTimerStage · 863 IconFor · 872 Glass · 874 RenderChrome · 962 RenderFill · 982 RenderBack · 1015 ReleaseVisuals · 1024 BuildVisuals · 1120 CurrentOpacity · 1126 AnimateOpacity · 1140 AnimateBar · 1156 PlaceWindow · 1174 Show · 1218 OnTimer · 1248 KnownFolder · 1249 KnownFolders · 1275 SameId · 1277 ProcessPath · 1288 ProcessHasId · 1326 AppAudio · 1331 FindAppAudio · 1394 AppIconBitmap · 1432 AppIdAt · 1474 OnAppVolume · 1503 OnVolume · 1509 OnBrightness · 1523 OsdWndProc · 1571 OsdThread · 1633 KeyboardProc · 1647 KeysThread · 1664 IsTaskbarWindow · 1671 InputSiteWindowProc_Hook · 1701 HookInputSite · 1718 HookExistingTaskbar · 1730 CreateWindowInBand_Hook · 1744 Wh_ModInit · 1760 Wh_ModAfterInit · 1764 Wh_ModUninit · 1780 Wh_ModSettingsChanged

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
- **20/12:** a peça `lv-vidro` guarda a linha da permissão "sem borda" e o `Wh_ModUninit` espera por ela (`LvGlassJoinAccess`): descarregar o mod nos 5 s da primeira pergunta deixava a linha rodando código que já tinha saído.
