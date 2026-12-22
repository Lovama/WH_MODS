# Som da partida (lv) (`battle-sound-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/battle-sound/battle-sound-lv.wh.cpp` (2028 linhas) · versão 1.1 · roda em `windhawk.exe`
- **O que faz:** Um som curto e um cartão para voltar quando a partida do World of Tanks vai começar e você está fora do jogo; e um som ao terminar uma conversão, cópia ou download longo
- **Configurações** (47): `sound`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `volume`, `file`, `games`, `card`, `autoReturn`, `doneSound`, `none`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `none`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `doneSeconds`, `doneConvert`, `doneCopy`, `doneDownload`
- **Ganchos e escutas** (1):
  - 1990: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (75 funções): 140 LvHandlerFailed · 167 LvThreadJob · 173 LvThreadStart · 189 LvThread · 241 capture · 242 directx · 243 direct3d11 · 268 IGraphicsCaptureItemInterop · 272 IDirect3DDxgiInterfaceAccess · 278 Gfx · 296 LvGfxNew · 301 FamilyExists · 312 EnsureGfx · 365 Rgba · 370 LvThemeValue · 378 ThemeGlass · 383 RefreshTheme · 397 LvGlassArea · 402 Capture · 430 LvGlassUse · 455 RequestBorderless · 485 LvGlassScreen · 498 LvGlassWatchScreen · 528 LvGlassJoinAccess · 542 LvLook · 544 LvGlassLook · 578 LvGlassProbe · 612 LvGlassDiffers · 635 OnFrame · 682 StopCapture · 709 StartCapture · 795 LvGlassFrame · 814 NowMs · 825 SinceMs · 836 EaseInOut · 843 Ease · 854 TargetBitmap · 863 Present · 886 LvCard · 1358 LvFullScreen · 1370 Role · 1380 Sound · 1391 Partial · 1395 Smooth · 1402 Strike · 1425 Harmonics · 1433 Room · 1475 Loudness · 1505 Level · 1531 Make · 1605 Wav · 1636 ReadFileSound · 1690 Lower · 1696 LoadSettings · 1743 Play · 1767 HideCard · 1774 GoToGame · 1786 DrawCard · 1795 ShowCard · 1830 Blink · 1837 IsGameWaiting · 1863 OnBlink · 1878 OnDone · 1884 WindowProc · 1904 Work · 1946 KeepAlive · 1951 EntryPoint_Hook · 1955 IsWindhawkProcess · 1965 Wh_ModInit · 1995 Wh_ModAfterInit · 2019 Wh_ModSettingsChanged · 2023 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 36 (21/12: revisão geral (o que só dá para v) · `docs/HISTORICO.md`: 547 (21/12 noite, fim: World of Tanks, deslig)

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
- **Testar:** `python tools/test/sons.py` (mede cada som; `--pagina` faz uma página para ouvir) e `python tools/test/som.py`
  (jogo de mentira que pisca; escuta o medidor de áudio do mod, 1 min 20 s, em segundo plano, com som).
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
