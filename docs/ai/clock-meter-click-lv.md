# Clique no medidor (lv) (`clock-meter-click-lv`)

<!-- auto: python tools/ficha.py refaz este bloco; não editar à mão -->

- **Arquivo:** `mods/clock-meter-click/clock-meter-click-lv.wh.cpp` (369 linhas) · versão 1.0 · roda em `explorer.exe` · x86-64
- **O que faz:** Clicar nos números de CPU, GPU e RAM ao lado do relógio abre o Gerenciador de Tarefas na aba Desempenho
- **Ganchos e escutas** (4):
  - 331: `public: void __cdecl winrt::SystemTray::implementation::OmniButton::HandlePointerPressed(struct winr`
  - 333: `protected: bool __cdecl winrt::SystemTray::implementation::IconView::OnClicked(struct winrt::Windows`
  - 336: `if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) {`
  - 337: `Wh_Log(L"HookSymbols falhou");`
- **Mapa** (18 funções): 50 LvHandlerFailed · 77 LvThreadJob · 83 LvThreadStart · 99 LvThread · 134 TmSettingsPath · 141 ReadAll · 159 WriteAll · 176 SetStartPage · 204 RestoreStartPage · 216 FindTaskManager · 221 WaitAndRestore · 235 OpenTaskManagerOnPerformance · 275 FindByName · 287 PressIsOnMeter · 300 HandlePointerPressed_Hook · 313 IconView_OnClicked_Hook · 324 Wh_ModInit · 344 Wh_ModAfterInit · 358 Wh_ModUninit
- **Citado em:** `docs/CONEXOES.md`: 213 (Medidor na barra — relógio oficial + Sty) · `docs/TESTES.md`: 458 (Medidor na barra (2026-12-14): Taskbar C) · `docs/HISTORICO.md`: 284 (Ideia 1: Medidor do sistema na barra (20)

<!-- /auto -->

## Notas

- **Para que serve:** item 1 do `docs/IDEIAS.md` (Medidor do sistema na barra, 14/12).
  O medidor são três peças:
  1. **Taskbar Clock Customization 1.8.1** (oficial, m417z, instalado com
     `tools/install.sh --oficial <arquivo>`, recebe as atualizações do autor). Configurações
     (registro `HKLM\SOFTWARE\Windhawk\Engine\Mods\taskbar-clock-customization\Settings`):
     `TopLine` = `CPU %cpu%  GPU %gpu%%newline%RAM %ram%  %gpu_temp%`,
     `BottomLine` = `%time%%newline%%date%`, `ShowSeconds` 0, `TimeFormat`/`DateFormat` vazios
     (formato do Windows), `TooltipLine` vazio, `TextSpacing` 12 (vira o vão entre as colunas),
     `TimeStyle.TextAlignment` Left, `DateStyle.TextAlignment` Right.
  2. **Taskbar Styler (lv)**, `controlStyles` 0–2: o `StackPanel` do relógio com
     `Orientation=Horizontal` (duas colunas); `TimeInnerTextBlock` (números) com `MinWidth=118`
     e `TextAlignment=Left`; `DateInnerTextBlock` (hora e data) com `TextAlignment=Right` e
     `HorizontalAlignment=Right`. Backup da chave em `backups/` antes da mudança.
  3. **Este mod:** o clique nos números abre o Gerenciador de Tarefas na aba Desempenho.
- **Decisões do dono:** o oficial no relógio (não um mod próprio nem a ilha); números em duas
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
- **Como testar:** `docs/TESTES.md`, seção "Medidor na barra".
