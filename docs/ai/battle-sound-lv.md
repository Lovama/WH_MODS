# Som da partida (lv) (`battle-sound-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/battle-sound/battle-sound-lv.wh.cpp` (2397 linhas) · versão 1.2.3 · roda em `windhawk.exe`
- **O que faz:** Um som curto e um cartão para voltar quando a partida do World of Tanks vai começar e você está fora do jogo; e um som ao terminar uma conversão, cópia ou download longo
- **Configurações** (50): `sound`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `volume`, `file`, `games`, `early`, `insist`, `everywhere`, `card`, `autoReturn`, `doneSound`, `none`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `none`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `doneSeconds`, `doneConvert`, `doneCopy`, `doneDownload`
- **Ganchos e escutas** (1):
  - 2359: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (95 funções): 160 LvToolAlone · 176 LvHandlerFailed · 203 LvThreadJob · 209 LvThreadStart · 225 LvThread · 282 capture · 283 directx · 284 direct3d11 · 309 IGraphicsCaptureItemInterop · 313 IDirect3DDxgiInterfaceAccess · 319 Gfx · 337 LvGfxNew · 342 FamilyExists · 353 EnsureGfx · 406 Rgba · 411 LvThemeValue · 419 ThemeGlass · 424 RefreshTheme · 438 LvGlassArea · 443 Capture · 471 LvGlassUse · 496 RequestBorderless · 526 LvGlassScreen · 539 LvGlassWatchScreen · 569 LvGlassJoinAccess · 583 LvLook · 585 LvGlassLook · 619 LvGlassProbe · 653 LvGlassDiffers · 676 OnFrame · 723 StopCapture · 750 StartCapture · 836 LvGlassFrame · 855 NowMs · 866 SinceMs · 877 EaseInOut · 884 Ease · 895 TargetBitmap · 904 Present · 927 LvCard · 1405 LvFullScreen · 1417 Role · 1427 Sound · 1438 Partial · 1442 Smooth · 1449 Strike · 1472 Harmonics · 1480 Room · 1522 Loudness · 1552 Level · 1578 Make · 1652 Wav · 1683 ReadFileSound · 1738 Note · 1773 PlayOnAll · 1841 Quiet · 1850 Lower · 1856 LoadSettings · 1906 Play · 1912 Ring · 1935 Call · 1947 Front · 1953 EndCall · 1963 GoToGame · 1974 DrawCard · 1986 ShowCard · 2028 StartCall · 2039 AlertSecond · 2055 GameLog · 2115 Program · 2121 ProgramOf · 2142 TitleOf · 2147 StopWatching · 2154 Watch · 2166 FrontChanged · 2181 FindGameIn · 2189 FindGame · 2191 WatchSecond · 2202 OnBlink · 2233 OnDone · 2239 WindowProc · 2274 Work · 2320 KeepAlive · 2325 EntryPoint_Hook · 2329 IsWindhawkProcess · 2339 Wh_ModInit · 2364 Wh_ModAfterInit · 2388 Wh_ModSettingsChanged · 2392 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 83 (21/12: revisão geral (o que só dá para v) · `docs/HISTORICO.md`: 547 (21/12 noite, fim: World of Tanks, deslig)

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
- **1.2.3 (23/12):** a trava de um processo só passou a valer (peça `lv-processo`, P-061): antes o velho e o novo podiam ficar juntos.
