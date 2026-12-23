# Avisos de vidro (lv) (`glass-osd-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/glass-osd/glass-osd-lv.wh.cpp` (2839 linhas) · versão 1.5.1 · roda em `explorer.exe` · x86-64
- **O que faz:** Volume e brilho num cartão de vidro ao vivo embaixo da tela: teclas de volume, roda do mouse na barra (volume), Ctrl + roda sobre um app (volume só dele), Ctrl + clique do meio (cala só ele) e Shift + roda na barra (brilho, passo de 1%); bateria dos fones sem fio ao conectar e quando acaba; disco quase cheio, GPU quente e programa pesado esquecido
- **Configurações** (12): `volumeStep`, `brightnessStep`, `volumeKeys`, `taskbarWheel`, `appWheel`, `appMute`, `heavyCpu`, `heavyMinutes`, `battery`, `diskLow`, `gpuHot`, `holdMs`
- **Ganchos e escutas** (3):
  - 2693: `g_keyHook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, self, 0);`
  - 2768: `WindhawkUtils::SetFunctionHook(wndProc, InputSiteWindowProc_Hook, &InputSiteWindowProc_Original);`
  - 2803: `WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook, &CreateWindowInBand_Original);`
- **Mapa** (96 funções) (só Wh_*, ganchos e Run*/Lv*; o resto: `python tools/where.py -f mods/glass-osd/glass-osd-lv.wh.cpp`): 93 LvFullScreen · 181 LvHandlerFailed · 214 LvThreadStart · 230 LvThread · 445 LvGfxNew · 519 LvThemeValue · 579 LvGlassUse · 634 LvGlassScreen · 647 LvGlassWatchScreen · 677 LvGlassJoinAccess · 693 LvGlassLook · 727 LvGlassProbe · 761 LvGlassDiffers · 944 LvGlassFrame · 2713 InputSiteWindowProc_Hook · 2756 HookInputSite · 2773 HookExistingTaskbar · 2785 CreateWindowInBand_Hook · 2799 Wh_ModInit · 2817 Wh_ModAfterInit · 2821 Wh_ModUninit · 2837 Wh_ModSettingsChanged
- **Citado em:** `docs/CONEXOES.md`: 266 (Quem é o único — vários `explorer.exe` ()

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
- **1.3.1 (21/12): o vidro novo** (peça `lv-vidro`): até 180 quadros/s (a captura parava em 60) e só redesenha quando algo
  muda atrás do cartão; antes o próprio cartão contava como mudança e ele se redesenhava sem parar. Com a tela apagada a
  captura fecha; se o driver de vídeo reinicia, os visuais são refeitos.
  - Bateria, disco e GPU: só um Explorer vigia (`LvOnlyOne`, travas `Local\lv-glass-osd-battery` e `-system`); com dois
    `explorer.exe` cada aviso saía em dobro.
  - Ctrl + roda: a procura do app (processos, sessões, janelas) vale por 1,5 s, não a cada dente da roda. O ícone do app
    sobrevive ao cartão ser refeito.
  - Tela cheia pela peça `lv-tela-cheia`: o Windows às vezes conta uma janela maximizada como tela cheia (P-031) e isso
    segurava os avisos.
  - **Conferido e deixado como está:** a varredura da bateria a cada 30 s olha todos os aparelhos, mas é rápida.
- **1.4 (22/12): o brilho que parava de obedecer (P-039).** A linha `BrightnessThread` abria o monitor uma vez só. Quando ele apaga e volta
  (5 min parado, botão, Noite), a alça morre e as ordens somem. Agora: reabre e relê depois de 3 s sem uso, numa ordem que falha e
  quando a confirmação não vem; o passo parte do brilho que o monitor tem de verdade (se mudou no botão dele, vale o de lá); confere ~0,3 s
  depois da última ordem; um monitor que acabou de voltar ignora tudo por até 20 s, e a linha insiste (cartão com "—" enquanto isso).
  Parado, não faz nada. Testes: `brilho.py` (monitor falso, 9 casos) e `avisos.py brilho` (o de verdade).
- **1.4: Ctrl + roda no Opera e em quem ainda não tocou (P-040).** `ShortcutTarget` traduz o nome do botão pelo atalho
  (`shell:AppsFolder`), `FromShortcut` aceita também o programa que mora abaixo do lançador (Discord, Claude) e o som de um WebView2 é do
  programa que o mostra. Sem sessão de áudio o Windows não tem volume para mudar: o pedido fica em `g_waiting` e é dado quando o som
  começa (`IAudioSessionNotification`; registrada só enquanto alguém espera). O último volume de cada app fica guardado no mod
  (`Wh_SetIntValue` com o nome do botão), porque o Windows não conta o que lembra.
- **1.4: o cartão de um app fica acima da miniatura.** Ela vive numa janela do tamanho do monitor numa faixa (band 7) acima das janelas
  comuns: nenhum `HWND_TOPMOST` passa. `ThumbnailTop` lê a propriedade `LvThumbTop` (ver CONEXOES) ou usa a altura padrão.
- **1.5 (22/12): calar um programa pela barra (ideia 86).** Ctrl + clique do meio num botão cala ou devolve o som do programa (`appMute`). O
  gancho do InputSite engole o clique e posta `WM_OSD_APPMUTE`; `OnAppMute` usa as mesmas sessões do Ctrl + roda. Quem ainda não tocou fica em
  `g_waiting` com `mute` e já começa calado. O cartão mostra o alto-falante riscado em vermelho no lugar do número. Teste: `avisos.py calar`.
- **1.5: aviso de programa pesado (ideia 90).** `HeavyWatch::Round`, na linha "Avisos: sistema" (a cada 30 s, uma chamada só:
  `NtQuerySystemInformation`): um programa com `heavyCpu`% ou mais do processador inteiro (padrão 8, um núcleo cheio dos 12) por `heavyMinutes`
  (padrão 5) sem ser o da frente. Um aviso por hora por programa; o `lv-convert.exe` não conta; com tela cheia na frente, espera. Medido com os 5
  minutos de verdade: cartão aos 347 s, "Python: 17% do processador". Teste: `avisos.py pesado`.
- **1.5:** achar o programa de um botão virou a peça `lv-som-app` (também na Taskbar Smooth Motion). Ao descarregar, um `Commit` antes de soltar a
  GPU (P-047): reinstalar não deixa mais ~20 linhas do driver no Explorer.
- **1.5.1 (22/12): o volume de um app em cima da miniatura dele.** A pedido do dono: antes ficava acima dela, mas no meio da tela. `AppIdAt` guarda o
  meio do botão (`g_card.appX`) e `PlaceWindow` centra o cartão nele, sem sair da tela (14 px da borda). Mudar de botão com o cartão aberto o move e
  refaz o vidro. Os outros avisos seguem no meio. Vale também para o TIDAL (P-050). Teste: `avisos.py app tidal` (meio do cartão = meio do botão).
