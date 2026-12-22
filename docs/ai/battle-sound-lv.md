# Som da partida (lv) (`battle-sound-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/battle-sound/battle-sound-lv.wh.cpp` (699 linhas) · versão 1.0 · roda em `windhawk.exe`
- **O que faz:** Toca um som curto quando a partida do World of Tanks vai começar e você está fora do jogo
- **Configurações** (22): `sound`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `drop`, `glass`, `pulse`, `rise`, `marimba`, `sonar`, `chord`, `call`, `file`, `volume`, `file`, `games`
- **Ganchos e escutas** (1):
  - 661: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (27 funções): 87 LvHandlerFailed · 114 LvThreadJob · 120 LvThreadStart · 136 LvThread · 160 Role · 170 Sound · 181 Partial · 185 Smooth · 192 Strike · 215 Harmonics · 223 Room · 265 Loudness · 295 Level · 321 Make · 395 Wav · 426 ReadFileSound · 477 Lower · 482 LoadSettings · 514 Play · 526 Blink · 533 IsGameWaiting · 556 OnBlink · 567 WindowProc · 580 Work · 617 KeepAlive · 622 EntryPoint_Hook · 626 IsWindhawkProcess · 636 Wh_ModInit · 666 Wh_ModAfterInit · 690 Wh_ModSettingsChanged · 694 Wh_ModUninit
- **Citado em:** `docs/TESTES.md`: 18 (21/12: revisão geral (o que só dá para v) · `docs/HISTORICO.md`: 547 (21/12 noite, fim: World of Tanks, deslig)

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
