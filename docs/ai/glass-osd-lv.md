# Avisos de vidro (lv) (`glass-osd-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/glass-osd/glass-osd-lv.wh.cpp` (2045 linhas) · versão 1.3 · roda em `explorer.exe` · x86-64
- **O que faz:** Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume), Ctrl + roda sobre um app (volume só dele) e Shift + roda na barra (brilho, passo de 1%); bateria dos fones sem fio ao conectar e quando acaba; disco quase cheio e GPU quente
- **Configurações** (9): `volumeStep`, `brightnessStep`, `volumeKeys`, `taskbarWheel`, `appWheel`, `battery`, `diskLow`, `gpuHot`, `holdMs`
- **Ganchos e escutas** (3):
  - 1912: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
  - 1974: `WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook, &InputSiteWindowProc_Original);`
  - 2009: `WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);`
- **Mapa** (73 funções): 121 LvHandlerFailed · 148 LvThreadJob · 154 LvThreadStart · 170 LvThread · 183 capture · 184 directx · 185 direct3d11 · 200 LoadSettings · 248 LvFrameMeter · 345 IGraphicsCaptureItemInterop · 349 IDirect3DDxgiInterfaceAccess · 355 Gfx · 369 FamilyExists · 380 EnsureGfx · 432 Rgba · 437 LvThemeValue · 445 ThemeGlass · 450 RefreshTheme · 463 Capture · 485 RequestBorderless · 510 LvGlassJoinAccess · 517 OnFrame · 555 StopCapture · 580 StartCapture · 647 NowMs · 658 SinceMs · 669 EaseInOut · 676 Ease · 687 TargetBitmap · 696 Present · 721 WithEndpointVolume · 737 ChangeVolume · 771 BrightnessThread · 840 Kind · 842 IsAlert · 844 Phase · 850 Card · 885 SetTimerStage · 893 IconFor · 909 Glass · 911 RenderChrome · 1009 RenderFill · 1036 RenderBack · 1069 ReleaseVisuals · 1078 BuildVisuals · 1176 CurrentOpacity · 1182 AnimateOpacity · 1196 AnimateBar · 1212 PlaceWindow · 1230 Show · 1274 OnTimer · 1304 KnownFolder · 1305 KnownFolders · 1331 SameId · 1333 ProcessPath · 1344 ProcessHasId · 1382 AppAudio · 1387 FindAppAudio · 1450 AppIconBitmap · 1488 AppIdAt · 1530 OnAppVolume · 1559 OnVolume · 1565 OnBrightness · 1590 BatteryDevice · 1595 ReadBatteries · 1624 BatteryThread · 1666 FullScreenInFront · 1672 Nvml · 1703 SystemThread · 1768 OsdWndProc · 1832 OsdThread · 1894 KeyboardProc · 1908 KeysThread · 1925 IsTaskbarWindow · 1932 InputSiteWindowProc_Hook · 1962 HookInputSite · 1979 HookExistingTaskbar · 1991 CreateWindowInBand_Hook · 2005 Wh_ModInit · 2023 Wh_ModAfterInit · 2027 Wh_ModUninit · 2043 Wh_ModSettingsChanged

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
- **1.3 (21/12): disco quase cheio e GPU quente (pedido do dono, ideia 62).** Linha nova "Avisos: sistema", a cada
  30 s. Disco: cada disco fixo (C: em diante); avisa ao cair abaixo de `diskLow`% livre (padrão 10) e de novo abaixo
  da metade (5%), com 1 ponto de folga para não repetir em volta da linha; **ao ligar, só abaixo da metade**: o C:
  do dono já está com 6,1% livre (29 GB de 476) e avisaria a cada Explorer. GPU: `nvml.dll` do driver NVIDIA
  (`LoadLibraryEx` só com o aviso ligado; `nvmlInit_v2`, aparelho 0, `nvmlDeviceGetTemperature`); avisa a partir de
  `gpuHot` °C (padrão 80) e só de novo depois de esfriar 5 °C. **Com app em tela cheia na frente**
  (`SHQueryUserNotificationState`: ocupado, D3D em tela cheia, apresentação) nada aparece: o disco espera; a GPU
  guarda o pico e mostra "GPU chegou a N °C" quando o jogo fecha. O cartão: ícone vermelho (HardDrive EDA2 /
  Warning E7BA) e um texto no lugar da barra e do número (`g_alertText`, Segoe 13 px), 5 s na tela;
  `WM_OSD_ALERT` (wParam 0 disco, 1 GPU, 2 pico). Medido: NVML leu 57 °C; mensagens falsas (C: 29 GB, 84 °C,
  pico 86 °C) abriram os três cartões, trabalho 0,45 ms, sem erros. O texto na tela: TESTES (o cartão fica fora
  das capturas).
