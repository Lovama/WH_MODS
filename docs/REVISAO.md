# Revisão geral de 23/12: o mapa

Pedido do dono (23/12, 0 h): "Quero achar tudo de bug... rode cada coisinha e veja o que podemos melhorar, deixar mais eficiente. Monte um mapa do que
melhorar e rode tudo... vou deixar a noite inteira rodando, quando acabar os créditos de 5 horas espere reiniciar e faça de novo." Depois: "Vou ficar
longe do PC, não me peça nada, faça tudo sozinho, audite tudo."

**Retomando:** `git log`, `git status`, e o primeiro item em aberto daqui. Testes de tela liberados até ele voltar (`LV_TESTE_JA=1`); de madrugada, nada
que toque som. Não publicar (push, release), não desligar mods, não reiniciar o Explorer de propósito.

Marcas: `[x]` feito · `[~]` no meio · `[ ]` em aberto · `[-]` visto, não vale mexer (com o porquê).

## 1. Achados

| | Onde | O quê | Prova | Estado |
|---|---|---|---|---|
| A1 | Window Motion | Todo programa de console caía ao abrir num pseudoterminal | 0 de 33 → 36 de 36 | [x] lv.15, P-054 |
| A2 | `saude.py` | Só via quedas do Explorer: 21 quedas do pwsh passaram em branco | registro de eventos | [x] |

## 2. O que foi olhado

| Meio | Resultado |
|---|---|
| Quedas e travamentos de 10 dias (eventos do Windows) | A1. As 6 do XAML são de 21/12 (P-020, já resolvido); `userinit` "travado" é o Explorer reiniciando |
| Analisador estático do Clang nos 30 mods | nada sério; o resto é ruído dos cabeçalhos do WinRT |
| Bateria de `tools/test` | [~] rodando desde 0h36; a saída fica no scratchpad da sessão, pasta `bat`. Fora dela: o que toca som (`partida`, `sons`, `voltar`, `som_barra`, `avisos app`, `ilha --abre`) e o que reinicia o Explorer (`clique-barra`) |
| Medidor de quadros (6 mil animações) | a conferir: painel da ilha (10,6% de quadros atrasados), barra da Captura (13%), avisos de vidro (15%), cartão de Segurar Win (23%, só 7 vezes) |

## 3. Leitura do código, mod por mod

Lidos inteiros, sem defeito: `smooth-scroll`, `in-use`, `center-new-windows`, `space-peek`, `clock-meter-click`. `night`: som, monitor e tela apagada lidos;
falta o painel (linha 1980 em diante).

Falta ler: `translucent-windows` (o que é nosso), `window-motion`, `battle-sound`, `clipboard`, `win-hold-shortcuts`, `copy-card`,
`taskbar-progress`, `rgb-lights`, `smooth-cursor`, `lv-theme`, `lv-fundo`, `glass-osd`, `capture-bar`,
`taskbar-smooth-motion`, `taskbar-autohide`, `instant-thumbnails`, `context-menu`, `desktop-marquee`; as mudanças nossas (contra `upstream/`) em
`explorer-gpu`, `island`, `magic-pointer`, `modern-run`, `flip-3d`, `taskbar-styler`; o conversor, o fundo e o Leitor; `shared/`.
