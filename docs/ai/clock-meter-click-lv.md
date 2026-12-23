# Clique no medidor (lv) (`clock-meter-click-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/clock-meter-click/clock-meter-click-lv.wh.cpp` (518 linhas) · versão 1.3.2 · roda em `explorer.exe` · x86-64
- **O que faz:** Clicar nos números de CPU, GPU e RAM ao lado do relógio, ou no cantinho da barra, abre o Gerenciador de Tarefas (clique direito no cantinho: Luz noturna)
- **Ganchos e escutas** (6):
  - 414: `HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, CornerMouseProc, GetModuleHandleW(nullptr), 0);`
  - 440: `public: void __cdecl winrt::SystemTray::implementation::OmniButton::HandlePointerPressed(struct winr`
  - 442: `protected: bool __cdecl winrt::SystemTray::implementation::IconView::OnClicked(struct winrt::Windows`
  - 445: `if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {`
  - 446: `Wh_Log(L"HookSymbols falhou (o cantinho continua)");`
  - 479: `if (!load || !Wh_SetFunctionHook(reinterpret_cast<void*>(load), reinterpret_cast<void*>(LoadLibraryE`
- **Mapa** (25 funções): 52 LvFullScreen · 70 LvHandlerFailed · 97 LvThreadJob · 103 LvThreadStart · 119 LvThread · 155 TmSettingsPath · 162 ReadAll · 180 WriteAll · 197 SetStartPage · 225 RestoreStartPage · 237 FindTaskManager · 242 WaitAndRestore · 257 OpenTaskManager · 297 FindByName · 309 PressIsOnMeter · 322 HandlePointerPressed_Hook · 335 IconView_OnClicked_Hook · 360 InCorner · 368 CornerMouseProc · 412 StartCornerHook · 425 StopCornerHook · 438 HookTray · 455 LoadLibraryExW_Hook · 468 Wh_ModInit · 485 Wh_ModAfterInit · 504 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 226 (Medidor na barra — relógio oficial + Sty) · `docs/TESTES.md`: 199 (Clique no medidor (lv) 1.3 (2026-12-19)) · `docs/TESTES-antigos.md`: 461 (Medidor na barra (2026-12-14): Taskbar C), 531 (Clique no medidor (lv) 1.1 (2026-12-15):) · `docs/HISTORICO.md`: 296 (Ideia 1: Medidor do sistema na barra (20)

<!-- /auto -->

## Notas

- **Para que serve:** item 1 do `docs/IDEIAS.md` (Medidor do sistema na barra, 14/12).
  O medidor são três peças:
  1. **Taskbar Clock Customization 1.8.1** (oficial, m417z, instalado com
     `tools/install.sh --oficial <arquivo>`, recebe as atualizações do autor). Configurações
     (registro `HKLM\SOFTWARE\Windhawk\Engine\Mods\taskbar-clock-customization\Settings`):
     `TopLine` = `CPU %cpu%%  GPU %gpu%%%newline%RAM %ram%%  MOB %gpu_temp%` (15/12: o dono quer grade fixa, 3 letras + espaço + valor + 2 espaços; por isso `TimeStyle.FontFamily` = `Cascadia Mono` só nessa coluna e `DataCollection.PercentageFormat` = `singleSpacePadding`, com o `%` escrito à mão: um `%` solto que não forma marcador passa como texto. O oficial só reserva 2 dígitos: 100% empurra a coluna da direita em 1),
     `BottomLine` = `%time%%newline%%date%`, `ShowSeconds` 0, `TimeFormat`/`DateFormat` vazios
     (formato do Windows), `TooltipLine` vazio, `TextSpacing` 12 (vira o vão entre as colunas),
     `TimeStyle.TextAlignment` Left, `DateStyle.TextAlignment` Right.
     Hierarquia (15/12): números menores e mais leves que a hora: `TimeStyle.FontSize` 12,
     `FontWeight` SemiLight, `TextColor` `#B3FFFFFF`.
  2. **Taskbar Styler (lv)**, `controlStyles` 0–2: o `StackPanel` do relógio com
     `Orientation=Horizontal` (duas colunas); `TimeInnerTextBlock` (números) com `MinWidth=130` (Cascadia Mono 12)
     e `TextAlignment=Left`; `DateInnerTextBlock` (hora e data) com `TextAlignment=Right` e
     `HorizontalAlignment=Right`. As duas com `VerticalAlignment=Center`,
     `LineStackingStrategy=BlockLineHeight`, `LineHeight=16` (15/12: fontes diferentes tinham alturas de
     linha diferentes e a hora ficava mais baixa). Backup da chave em `backups/` antes da mudança.
  3. **Este mod:** o clique nos números abre o Gerenciador de Tarefas na aba Desempenho.
- **Decisões do dono:** cantinho com três cliques (esquerdo Processos, meio Detalhes; direito: Luz noturna em `ms-settings:nightlight` desde a 1.3, 19/12); o dono pediu para não mexer no medidor (os números do Taskbar Clock Customization); sem cor de alerta (15/12: recusou os números em vermelho acima de um limite); o oficial no relógio (não um mod próprio nem a ilha); números em duas
  linhas à esquerda da hora e da data; a coluna dos números alinhada à esquerda e a da hora e
  data à direita (com a hora centralizada ficava um buraco); clicar só nos números abre o
  Gerenciador (hora e data continuam no calendário); Desempenho só quando vem do medidor
  (Ctrl+Shift+Esc continua em Processos).
- **Como o clique funciona:** `OmniButton::HandlePointerPressed` marca se o botão esquerdo
  apertou na coluna dos números (x até o meio do vão entre as colunas, e só com o relógio em
  duas colunas); `IconView::OnClicked(ponto, …)`, que abriria o calendário, abre o Gerenciador
  no lugar. A marca vale 1,5 s, porque o `IconView::OnClicked` é de todos os ícones da bandeja.
- **Aba Desempenho:** o `Taskmgr.exe` só aceita `startup` na linha de comando. Ele lê
  `DefaultStartPage` (0 Processos, 1 Desempenho…) de
  `%LOCALAPPDATA%\Microsoft\Windows\TaskManager\settings.json` ao abrir e grava o arquivo ao
  fechar. O mod grava 1, abre, espera o processo fechar e devolve o valor de antes (guardado em
  `Wh_SetIntValue("restore")`, para sobreviver a um reinício do Explorer; `Wh_ModAfterInit`
  termina o serviço). O arquivo anterior fica em `settings.json.lv-anterior`; a troca é atômica
  (`.lv-novo` + `MoveFileEx`). Com o Gerenciador já aberto, só o traz para a frente.
- **O cantinho (1.1, 15/12):** os últimos 8 px (×DPI) da barra no canto direito, na altura da
  `Shell_TrayWnd`: esquerdo → Processos (0), direito → Desempenho (1), meio → Detalhes (5) (o 5 conferido
  numa foto do Gerenciador). Um `WH_MOUSE_LL` numa linha de execução própria (`Cantinho`) segura a descida
  e a subida do botão no canto e, na subida, chama `OpenTaskManager(page)`; fora do canto só compara
  números. O `TaskbarSd` do dono continua 0 (o "Mostrar área de trabalho" do Windows desligado), como
  antes. Teste: `canto.py` (no scratchpad desta sessão; cliques simulados com `mouse_event` no pixel
  W-1,H-1 e leitura de `DefaultStartPage`): os três abriram em 0,1 s e a página voltou a 0 ao fechar.
- **Caminhos que não funcionaram para o cantinho** (não repetir): ganchos XAML em
  `IconView::OnPointerPressed/Released`, `IconView::OnContextRequested` e
  `SystemTrayFrame::OnPointerPressed` não recebem nada do cantinho, nem com `TaskbarSd`=1 (aí ele vira o
  `SystemTray.ShowDesktopButton` de 7 px na automação); uma subclasse da `TrayNotifyWnd` (que o
  `WindowFromPoint` devolve ali) também não recebe mensagens de mouse: a entrada da barra vem pelo
  `InputSite` do XAML.
- **Armadilhas:**
  - O Gerenciador roda elevado: o Explorer não consegue trocar a aba por automação nem por
    teclas (UIPI). Por isso o `settings.json`.
  - O Windhawk não guardou o `SystemTray.pdb` enquanto só o oficial enganchava o
    `SystemTray.dll` (ele usa o cache on-line de símbolos); um mod local baixa o PDB e aí
    `tools/test/simbolos.py` funciona. Nesta versão do Windows os tipos `SystemTray` saíram do
    `Taskbar.View.dll` para o `SystemTray.dll`.
  - Nos testes com clique simulado, o primeiro clique na barra depois de fechar o Gerenciador às
    vezes se perdeu, também na hora e com o Gerenciador aberto por fora (não é do mod).
  - Com o app Claude maximizado, `WindowFromPoint` na barra pode dar a janela do Claude (a barra
    escondida pelo Instant Reveal): para testar, levar o mouse à borda de baixo antes de clicar.
  - `MinWidth=118` cobre `CPU 100%  GPU 100%`: sem ele a bandeja anda quando a GPU chega a 100%.
  - O alinhamento do oficial às vezes não pegava (hora centralizada); o Styler garante.
- **Como testar:** `docs/TESTES-antigos.md`, seção "Medidor na barra".
- **1.2 (16/12): não carregava depois de reiniciar o Explorer.** O mod ligava antes da bandeja
  (`SystemTray.dll`), o `Wh_ModInit` devolvia `FALSE` e o Windhawk o deixava de fora (nem o cantinho
  funcionava). Agora o cantinho liga sempre; sem o `SystemTray.dll`, um gancho no `LoadLibraryExW`
  (kernelbase) liga o clique nos números quando ele carrega (`Wh_ApplyHookOperations`); o
  `Wh_ModAfterInit` confere de novo (ele pode ter carregado no meio). O cantinho é o **direito** (o dono
  confirmou, 16/12).
- **1.3.1 (21/12):** o cantinho não rouba mais o clique de um jogo em tela cheia (peça `lv-tela-cheia`).
- **1.3.2 (23/12):** o descarregamento espera também a linha que abre a Luz noturna (P-062).
