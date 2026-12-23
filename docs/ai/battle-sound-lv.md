# Som da partida (lv) (`battle-sound-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/battle-sound/battle-sound-lv.wh.cpp` (2384 linhas) · versão 1.2.2 · roda em `windhawk.exe`
- **O que faz:** Um som curto e um cartão para voltar quando a partida do World of Tanks vai começar e você está fora do jogo; e um som ao terminar uma conversão, cópia ou download longo
- **Configurações** (50): `sound`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `volume`, `file`, `games`, `early`, `insist`, `everywhere`, `card`, `autoReturn`, `doneSound`, `none`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `none`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `doneSeconds`, `doneConvert`, `doneCopy`, `doneDownload`
- **Ganchos e escutas** (1):
  - 2346: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (94 funções): 158 LvHandlerFailed · 185 LvThreadJob · 191 LvThreadStart · 207 LvThread · 264 capture · 265 directx · 266 direct3d11 · 291 IGraphicsCaptureItemInterop · 295 IDirect3DDxgiInterfaceAccess · 301 Gfx · 319 LvGfxNew · 324 FamilyExists · 335 EnsureGfx · 388 Rgba · 393 LvThemeValue · 401 ThemeGlass · 406 RefreshTheme · 420 LvGlassArea · 425 Capture · 453 LvGlassUse · 478 RequestBorderless · 508 LvGlassScreen · 521 LvGlassWatchScreen · 551 LvGlassJoinAccess · 565 LvLook · 567 LvGlassLook · 601 LvGlassProbe · 635 LvGlassDiffers · 658 OnFrame · 705 StopCapture · 732 StartCapture · 818 LvGlassFrame · 837 NowMs · 848 SinceMs · 859 EaseInOut · 866 Ease · 877 TargetBitmap · 886 Present · 909 LvCard · 1387 LvFullScreen · 1399 Role · 1409 Sound · 1420 Partial · 1424 Smooth · 1431 Strike · 1454 Harmonics · 1462 Room · 1504 Loudness · 1534 Level · 1560 Make · 1634 Wav · 1665 ReadFileSound · 1720 Note · 1755 PlayOnAll · 1823 Quiet · 1832 Lower · 1838 LoadSettings · 1888 Play · 1894 Ring · 1917 Call · 1929 Front · 1935 EndCall · 1945 GoToGame · 1956 DrawCard · 1968 ShowCard · 2010 StartCall · 2021 AlertSecond · 2037 GameLog · 2097 Program · 2103 ProgramOf · 2124 TitleOf · 2129 StopWatching · 2136 Watch · 2148 FrontChanged · 2163 FindGameIn · 2171 FindGame · 2173 WatchSecond · 2184 OnBlink · 2215 OnDone · 2221 WindowProc · 2256 Work · 2302 KeepAlive · 2307 EntryPoint_Hook · 2311 IsWindhawkProcess · 2321 Wh_ModInit · 2351 Wh_ModAfterInit · 2375 Wh_ModSettingsChanged · 2379 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 73 (21/12: revisão geral (o que só dá para v) · `docs/HISTORICO.md`: 547 (21/12 noite, fim: World of Tanks, deslig)

<!-- /auto -->

## Notas

- **1.0 (21/12), por que existe:** pedido do dono: "um mod que fizesse um sonzinho moderno quando uma partida world of tanks
  começasse, o próprio jogo faz a thumbnail da taskbar piscar vermelho laranja quando começa, esse deve ser o trigger, quero
  ser capaz de escolher o som, mas crie simples modernos para mim".
- **O gatilho:** um processo de ferramenta com uma janela escondida de topo (`LvBattleSound`) e `RegisterShellHookWindow`:
  o Windows manda `HSHELL_FLASH` (0x8006) quando um botão da barra pisca. **Nada toca no jogo:** só o nome do programa da
  janela que piscou é lido e comparado com a lista `games`.
- **O que o jogo faz (lido nos scripts dele, sem mudar nada):** `period_ctrl.ArenaPeriodController` pisca uma vez por
  partida, quando faltam 5 s ou menos para começar (`_START_NOTIFICATION_TIME = 5.0`). O mesmo aviso serve para **convite de
  pelotão** e para o **alerta de ausência (AFK)**: nesses casos o som também toca. Com o jogo na frente ele não pisca, e o mod
  não toca.
- **Contra som à toa:** um som por série de piscadas (`kSeriesMs` 4 s, por janela); nada nos primeiros 45 s do programa
  (`kStartSeconds`: ao abrir, o jogo pisca para chamar a atenção).
- **Os sons (entre `// ==sons==` e `// ==/sons==`):** sintetizados em C++ puro, sem arquivo: Gota (padrão), Vidro, Pulso,
  Subida, Marimba, Sonar, Acorde, Clarim. Todos nivelados pela norma BS.1770 em −16 LUFS (trocar de som não muda a altura),
  0,5 a 1,3 s. O volume é o do mod vezes o do Windows. "Meu arquivo" aceita o que o Windows toca (mp3, wav, m4a…), só os
  primeiros 20 s, com o mesmo nivelamento; se o arquivo sumir, toca a Gota.
- **Escolher:** Windhawk → Som da partida (lv) → Configurações. Ao salvar, o som escolhido toca uma vez.
- **Outros jogos:** acrescentar o `.exe` na lista. Serve a qualquer programa que pisque o botão da barra.
- **Testar:** `python tools/test/sons.py` (mede cada som; `--pagina` faz uma página para ouvir) e `python tools/test/partida.py`
  (jogo de mentira que carrega a partida e pisca, ~1 min, em segundo plano, com som; o `som.py` antigo saiu).
- **Medido (21/12):** 340 e 78 ms entre a piscada e o som; outro programa piscando e jogo recém-aberto: silêncio; parado,
  0,0 ms de CPU em 10 s e 5 MB. Numa partida de verdade: em TESTES.
- **1.1 (22/12): Voltar para a partida e Som ao terminar (ideias 66 e 67, escolhidas pelo dono).**
  - Cartão de vidro (268×60, embaixo no meio, sem tomar a frente) com 5, 4, 3, 2, 1 e uma faixa que anda pelo compositor. Clicar volta
    para o jogo (`GoToGame`: a tecla sem função 0xE8 dá o direito à frente, depois `SwitchToThisWindow`), botão direito dispensa; some
    sozinho quando o jogo vem para a frente ou ~12 s depois. `card` (ligado) e `autoReturn` (desligado: volta sozinho).
  - Som ao terminar: `doneSound` (Marimba), só no que durou `doneSeconds` (20) ou mais; conversões, cópias e downloads
    separados. Calado com um jogo em tela cheia. Quem avisa é a Barra de downloads.
  - O cartão é a peça nova `lv-cartao`. Na primeira abertura de um processo o vidro vinha vazio (a permissão de captura chega
    depois): `kAskTimer` recomeça a captura quando ela chega.
  - **Medido:** `som.py` 4 de 4 (63 a 144 ms depois da piscada); cartão a 180 quadros/s ao abrir e fechar. Falta ver o clique com
    o jogo de verdade.
- **1.1, conferido na tela (22/12):** `python tools/test/voltar.py`: o cartão aparece sem tomar a frente, o clique traz o jogo (de mentira) em
  21 ms e o cartão some. Falta com o World of Tanks em tela cheia exclusiva.
- **1.2 (22/12): refeito depois de uma partida perdida (P-042).** O dono: "o mod não me avisou quando a thumbnailzinha começou a piscar".
  - **Três gatilhos:** o diário do jogo (`GameLog`: "Space is changed: … -> BattleLoadingSpace()", ~30 s antes; opção `early`), a piscada (0x8006) e
    o "redesenhou" (6) com a partida carregada, longe da frente há 3 s e o mesmo título. O jogo pisca com `FLASHW_TRAY | FLASHW_TIMER`; se o
    botão já estava aceso, o Windows só manda o 6.
  - **O diário é só lido,** aberto deixando o jogo escrever e apagar, uma vez por segundo e **só** com o jogo aberto e fora da frente
    (~0,1% de um núcleo). O jogo escreve com o arquivo sempre aberto, e nesse caso o Windows não garante o aviso de mudança de pasta: por isso
    olhar o tamanho. O diário também separa partida de convite de pelotão ("está chamando").
  - **`Ring` toca em todas as saídas ativas** (WASAPI, `everywhere`): a padrão do Windows muda sozinha quando um jogo troca o modo da tela. "Som ao
    terminar" segue só na padrão.
  - **Insiste** (`insist`, `kRings`): 7, 14, 21… s ao carregar; 2, 4, 7, 11… s ao piscar; para ao voltar, no botão direito, ou em 60 a 90 s.
  - **Registro:** `%LOCALAPPDATA%\lv-partida.log` (cada aviso, o motivo de um silêncio, saídas e volumes). **Primeiro lugar a olhar se falhar.**
  - O cartão fica acima de onde a miniatura abre (`LvThumbTop`): embaixo, ela o cobria. Janela minimizada não conta como "na frente" (`Front`).
  - **Medido:** `partida.py` 7 de 7 (carregar → 0,5 s; já aceso → 0 ms; 4 de 4 saídas); clique traz o jogo em 62 ms; 10 linhas e 11 MB depois de
    três cartões (antes, 218 linhas: P-043). **Falta uma partida de verdade.**
- **1.2.1 (22/12, P-044):** ao voltar para o jogo o mod às vezes seguia achando que ele estava fora: agora vale a janela que o Windows anunciou
  (`FrontChanged(activated)`), e `WatchSecond` confere de novo. Sem cartão com uma tela cheia na frente (`LvFullScreen`): ele tiraria o jogo da tela.
  **Primeira partida de verdade avisada (1.2, 16:34:36): 34 ms depois de começar a carregar.** A 1.2.1 ainda não passou pelo `partida.py` (o jogo estava aberto).
- **1.2.1 numa partida de verdade (22/12, 16:49:56), combinada com o dono:** som 0,9 s e cartão 1,2 s depois de ela começar a carregar (o diário é olhado
  uma vez por segundo); o clique trouxe o jogo em 72 ms, com ~30 s de folga. "Deu certo, sensacional". Não apareceram ainda, de verdade: a
  repetição (ele clicou antes dos 7 s) e a contagem ao piscar.
- **1.2.2 (23/12):** a peça `lv-cartao` devolve a placa 5 s depois de uma mudança de tela também (antes só depois de fechar o cartão).
