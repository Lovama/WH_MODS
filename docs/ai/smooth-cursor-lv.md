# Bolinha suave (lv) (`smooth-cursor-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/smooth-cursor/smooth-cursor-lv.wh.cpp` (765 linhas) · versão 1.2 · roda em `windhawk.exe`
- **O que faz:** A bolinha de carregar dos seus ponteiros gira no ritmo do monitor (180 Hz) em vez de 10 quadros por segundo, com o mesmo desenho
- **Configurações** (2): `wait`, `appStarting`
- **Ganchos e escutas** (2):
  - 629: `HWINEVENTHOOK hook = SetWinEventHook(EVENT_OBJECT_NAMECHANGE, EVENT_OBJECT_NAMECHANGE, nullptr, OnCu`
  - 727: `Wh_SetFunctionHook(reinterpret_cast<BYTE*>(dos) + nt->OptionalHeader.AddressOfEntryPoint,`
- **Mapa** (35 funções): 58 LvFrameClock · 105 Role · 115 LvHandlerFailed · 142 LvThreadJob · 148 LvThreadStart · 164 LvThread · 185 LvFrameMeter · 269 Spinner · 292 Saturation · 298 CursorFile · 308 ReadFileBytes · 323 U32 · 324 U16 · 326 AniFrames · 334 ReadCur · 367 WalkRiff · 390 Tangents · 401 Measure · 528 Release · 535 Hermite · 542 Mix · 552 Show · 595 OnCursorEvent · 599 LoadSettings · 606 Showing · 616 Refresh · 627 Work · 682 KeepAlive · 687 EntryPoint_Hook · 691 IsWindhawkProcess · 701 Wh_ModInit · 732 Wh_ModAfterInit · 756 Wh_ModSettingsChanged · 760 Wh_ModUninit
- **Citado em:** `docs/TESTES-antigos.md`: 550 (Context Menu (lv) 1.0-lv.18 e Bolinha su) · `docs/HISTORICO.md`: 327 (15–16/12: queda ao ligar, vazamento anti)

<!-- /auto -->

## Notas

- **Por que existe (pedido do dono, 16/12):** os ponteiros dele são um esquema baixado (`C:\Windows\Cursors\busy.ani` e `working.ani`, 21–22 quadros de 32 px a 6 jiffies = 10 quadros/s). O Windows não toca um `.ani` acima de 60 quadros/s (1 jiffy). O dono escolheu "mod novo a 180 Hz" em vez de refazer os `.ani` a 60, e quer o desenho **igual** ao dele.
- **Como funciona:** `Measure` lê o `.ani` do esquema (registro `HKCU\Control Panel\Cursors`, `Wait` e `AppStarting`): os pixels que mudam entre quadros são o anel; de cada pixel guarda a cor sem o arco (a menos saturada) e com ele (a mais saturada); o arco de cada quadro (início, fim) sai do maior vão nos ângulos dos pixels coloridos, menos as pontas redondas (`cap`, 0,8 × meia largura / raio). `Show` desenha o arco como um traço com pontas redondas (16 amostras por pixel), interpolando início e fim com Hermite monotônico (Fritsch-Carlson: sem passar do ponto), e entrega com `CreateIconIndirect` + `SetSystemCursor` a cada quadro do compositor (`DCompositionWaitForCompositorClock`). O resto do ponteiro (seta, sombra suave, alfa) vem do quadro 0 do arquivo, pixel a pixel.
- **CPU, não GPU:** é um ícone de 32×32 (~5 mil amostras por quadro, 0,4 ms); ler de volta da GPU custaria mais que desenhar.
- **Parado não gasta:** `SetWinEventHook(EVENT_OBJECT_NAMECHANGE)` com `OBJID_CURSOR` acorda quando o ponteiro muda (e uma checagem por segundo, se um evento se perder). Só anima enquanto `GetCursorInfo` mostra o ponteiro de ocupado/segundo plano; 18 quadros de folga antes de parar (o ponteiro pisca entre formas enquanto um app abre).
- **Nada gravado:** desligar o mod (ou mudar uma configuração) chama `SPI_SETCURSORS`, que recarrega o esquema do registro. Trocar de esquema: na próxima vez, o arquivo é medido de novo (nome ou data mudou).
- **Armadilha:** a "borda preta" do anel é uma sombra translúcida (alfa 3–12) no arquivo; um leitor que ignora o alfa (o PIL) mostra preto opaco. O mod copia o alfa do arquivo.
- **Só lê `.ani` com quadros DIB de 32 bits** (o comum); PNG ou outra profundidade: o ponteiro fica como está (log).
- **Medido (16/12):** processo escondido com `STARTF_FORCEONFEEDBACK` (o ponteiro de segundo plano por ~4 s): 736 quadros, 180 fps, 0 acima de 1,5 quadro, trabalho 0,38 ms (pior 0,87). A imagem do ponteiro muda entre amostras de 11 ms. O de "ocupado" (`Wait`) usa o mesmo caminho e não foi disparado no teste.
- **1.1 (20/12): laço sem esperar corrigido.** O `lv-quadros.log` mostrava 1939 "fps" (ritmo 0,52 ms): no
  processo do `windhawk.exe` o `DCompositionWaitForCompositorClock` volta na hora. Agora um quadro que volta
  em menos de 3 ms espera o vsync (`DwmFlush`). Medido: 995 quadros, ritmo 5,56 ms (180 fps), trabalho 0,5 ms.
- **1.2 (20/12):** a espera do quadro é a peça `lv-relogio` (`LvFrameClock`); a trava de < 3 ms, que nasceu aqui, mora lá agora.
