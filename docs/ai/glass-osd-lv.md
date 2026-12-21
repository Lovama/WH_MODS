# Avisos de vidro (lv) (`glass-osd-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/glass-osd/glass-osd-lv.wh.cpp` (1883 linhas) · versão 1.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume), Ctrl + roda sobre um app (volume só dele) e Shift + roda na barra (brilho, passo de 1%); bateria dos fones sem fio ao conectar e quando acaba
- **Configurações** (7): `volumeStep`, `brightnessStep`, `volumeKeys`, `taskbarWheel`, `appWheel`, `battery`, `holdMs`
- **Ganchos e escutas** (3):
  - 1751: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
  - 1813: `WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook, &InputSiteWindowProc_Original);`
  - 1848: `WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);`
- **Mapa** (67 funções): 111 LvHandlerFailed · 138 LvThreadJob · 144 LvThreadStart · 160 LvThread · 173 capture · 174 directx · 175 direct3d11 · 188 LoadSettings · 232 LvFrameMeter · 329 IGraphicsCaptureItemInterop · 333 IDirect3DDxgiInterfaceAccess · 339 Gfx · 353 FamilyExists · 364 EnsureGfx · 416 Rgba · 421 LvThemeValue · 429 ThemeGlass · 434 RefreshTheme · 447 Capture · 469 RequestBorderless · 494 LvGlassJoinAccess · 501 OnFrame · 539 StopCapture · 564 StartCapture · 631 NowMs · 642 SinceMs · 653 EaseInOut · 660 Ease · 671 TargetBitmap · 680 Present · 705 WithEndpointVolume · 721 ChangeVolume · 755 BrightnessThread · 824 Kind · 825 Phase · 831 Card · 866 SetTimerStage · 874 IconFor · 888 Glass · 890 RenderChrome · 979 RenderFill · 1000 RenderBack · 1033 ReleaseVisuals · 1042 BuildVisuals · 1138 CurrentOpacity · 1144 AnimateOpacity · 1158 AnimateBar · 1174 PlaceWindow · 1192 Show · 1236 OnTimer · 1266 KnownFolder · 1267 KnownFolders · 1293 SameId · 1295 ProcessPath · 1306 ProcessHasId · 1344 AppAudio · 1349 FindAppAudio · 1412 AppIconBitmap · 1450 AppIdAt · 1492 OnAppVolume · 1521 OnVolume · 1527 OnBrightness · 1552 BatteryDevice · 1557 ReadBatteries · 1586 BatteryThread · 1620 OsdWndProc · 1671 OsdThread · 1733 KeyboardProc · 1747 KeysThread · 1764 IsTaskbarWindow · 1771 InputSiteWindowProc_Hook · 1801 HookInputSite · 1818 HookExistingTaskbar · 1830 CreateWindowInBand_Hook · 1844 Wh_ModInit · 1861 Wh_ModAfterInit · 1865 Wh_ModUninit · 1881 Wh_ModSettingsChanged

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
- **1.2 (21/12): bateria dos aparelhos sem fio (ideia 53).** O dono escolheu "bateria no Island"; ficou no aviso
  de vidro (mesmo cartão do volume, 26 mil linhas a menos para mexer) e foi dito a ele. Linha "Avisos: bateria":
  a cada 30 s lê `DEVPKEY_Bluetooth_Battery` ({104EA319-…} 2, byte 0–100) de todos os nós presentes e conectados
  (`{83DA6326-…} 15`), agrupa por nome (os fones têm vários nós) e manda `WM_OSD_BATTERY` ao cartão:
  ao conectar (2,5 s na tela) e ao cair abaixo de 15% e de 5% (vermelho, 4 s). Ao ligar o mod só avisa se já
  estiver baixa. Ícone: Battery0–9/Battery10 da Fluent. Chave `battery`. **Só o que o Windows sabe:** os Galaxy
  Buds2 Pro do dono informam (quando conectados); o mouse Logitech (receptor do G HUB) não. Testado com mensagens
  falsas (80% e 9%): os dois cartões abriram, trabalho 0,45 ms, Explorer inteiro. Com os fones reais: TESTES.
