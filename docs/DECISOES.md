# Decisões do dono

O que o dono decidiu, escolheu ou recusou, com a data e, quando ajuda, as palavras dele. **Ler antes de sugerir
qualquer coisa.** As regras técnicas de sempre (180 Hz, GPU, sem mola, mouse instantâneo, tamanhos nativos, vidro
ao vivo, nada apagado sem volta) estão no `CLAUDE.md` e não se repetem aqui. A decisão sobre um detalhe de um mod
também fica na ficha dele (`docs/ai/<id>.md`).

Decisão nova: na seção certa, com a data. Se ela troca uma antiga, riscar a antiga (`~~assim~~`) e dizer o que
mudou, sem apagar.

## Como eu trabalho aqui

- **Sou o gerente do projeto e o agente do dono (20/12):** "você é meu agente, deve enriquecer os .md ou criar o
  que quiser para ser o melhor criador de mods do Windhawk, sem se esquecer". Isso quer dizer: manter os .md em dia
  sozinho, registrar cada problema (`PROBLEMAS.md`), cada decisão (aqui) e cada sessão (`HISTORICO.md`), e
  **nunca sugerir de novo** o que já foi feito, recusado ou decidido.
- **Autonomia (20/12):** quando ele escolhe uma lista e diz para fazer tudo ("sem ficar perguntando"), seguir até
  o fim. Perguntar só o que for irreversível, publicar (push, release) ou decisão só dele.
- **Sugestões:** num widget, com uma caixa por item e um campo de texto por item.
- **Instalo eu mesmo** depois de cada mudança (`tools/install.sh`), e confiro "installed" + verify OK.
- **Coisa nova entra no mod que já cobre a área** (Explorer → Explorer GPU). Mod novo só se ele pedir.
- **Testes:** o que eu consigo testar, testo sozinho (`tools/test/`). O resto vai para `docs/TESTES.md`. A
  **rodada de testes guiada** ele recusou duas vezes (20/12: "deixe para depois", e "Não" no widget): não oferecer
  de novo; ele pede quando quiser.
- **Teste que toma o PC (21/12):** "Quando precisar que eu pare de usar o computador, me avise e espere meu ok." Mouse,
  teclado, tela ou janela da frente: avisar, esperar o ok, e dizer quando acabou. Se ele disser que saiu ("me afastei do PC, não
  precisa mais pedir permissão"), vale até ele voltar ou eu devolver o PC. Os testes têm trava (`tools/test/livre.ps1`).
- **Desligar um mod, até por um minuto para isolar um defeito, precisa do ok dele** (21/12: desliguei o Windows Animations por
  9 min sem pedir). Antes disso, procurar outra prova: repetir num lugar onde o mod não age.
- **Push:** pergunto antes (o repositório é público). 20/12: "Pode mandar".

## Recusado (não sugerir)

| O quê | Quando | Por quê / palavras dele |
|---|---|---|
| Copiar texto da imagem | 13/12 | o Magic Pointer já faz |
| PDF (extrair, dividir) | 13/12 | — |
| Mapa de espaço em disco | 13/12 | usa o TreeSize |
| Remover fundo com IA | 13/12 | — |
| Favoritos no menu (17) | 13/12 | — |
| Copiar conteúdo (18) | 13/12 | (o "Terminal aqui" ele pediu depois, em 16/12: feito no Context Menu lv.18) |
| Renomear em lote (14) | 20/12 | já tem |
| Ideia 47 | 19/12 | não vale |
| Hash SHA-256/MD5 no menu | 20/12 | "não vi utilidade" (expliquei para que serve; continua não) |
| Passar o resto do Magic Pointer para a GPU | 20/12 | ele perguntou "vale a pena?"; não vale: ~177 fps já |
| Cor de destaque tirada do fundo | 20/12 | testou: "gosto mais do roxo padrão" (Tema 1.1, opção desligada) |
| Comparar duas imagens (ideia 73) | 22/12 | "Já tenho iCAT nvidia para isso" |
| Brilho, glow, névoa, granulado que clareia | — | usa modo escuro em tudo; nada que levante os pretos |
| Investigar a memória do Explorer de novo | 20/12 | "você já não fez isso?": feito em P-008 |
| Mover o Windhawk para outro disco | 20/12 | já está no NVMe (C:) |
| Câmera em uso no Island (ideia 54) | 20/12 | "não" |
| Trocar a curva do Menu Iniciar (já 180 fps) | 21/12 | "pode mandar" à pergunta "deixo a curva como está?" |

Oferecidas num widget e **não escolhidas** (IDEIAS, 19/12: "não sugerir de novo tão cedo"): reabrir pastas depois
de reiniciar, pastas grandes no Explorer GPU (33), busca de arquivos e contas no Win+R (30), colar sem formatação,
saída de áudio na ilha (3), letra e fila no Island (28), modo jogo (23), snap animado (11; o Window Motion deixa o
snap com o Windows por escolha dele), aviso de Caps Lock (26), notificações com vidro (25). Em 20/12 ele também
pulou o campo "o que ainda te irrita no Windows".

PowerToys: Shortcut Guide, Always On Top e Alt Window Cycle estão desligados no PC dele (por isso os mods do
mesmo tipo valem só no estilo de vidro).

## Lote 3 (20/12, noite): sugestões novas, o dono escolheu

Das 10 sugestões novas (ideias 51–60 nas IDEIAS): **2** Win+D mais bonito ("já tenho mais ou menos isso, mas deixe
mais bonito"), **3** bateria dos aparelhos no Island ("pode"), **6** dicas de vidro na barra ("pode"), **7** Menu
Iniciar "a 180fps, acelere com GPU obviamente", **8** Desligar/Reiniciar de vidro ("por favor também"). **4**
câmera em uso: **não**. 1 (Alt+arrastar), 5 (cronômetro), 9 (lupa), 10 (Lixeira na barra): não escolhidas.
O Menu Iniciar já tem o oficial Start Menu Styler (tema LiquidGlass): a 7 é só o movimento, sem trocar o tema.

## Lista de 21/12 (formulário)

"Atualizar e desligar" no cartão de desligar: **fazer**. Avisos de disco quase cheio e GPU quente: **fazer** (os
limites 10% e 80 °C foram os da sugestão). Velocidade da internet no medidor: **não**. Áreas de trabalho virtuais:
**"não uso"**. Medir o Explorer por janela: **medir**. Release v1.6 do conversor: **"pronto, publicar"**. E: "após
atualize github, cheque tudo e veja se os mods estão ok".

## Revisão geral (21/12, noite)

Pedido: tudo "em harmonia, sem bugs, 180fps máximo nem menos para não gastar recursos", vsync, GPU no lugar da CPU no que
ela faz melhor, e os `.md` servindo de guia. **"Não quero te apressar, quero garantir excelência."** Ele notou o mouse
"teleportando para o mesmo ponto": era um teste meu da barra. **Teste que mexe no mouse, no teclado ou na janela da frente:
só com ele longe do PC** (`python tools/test/tela.py` diz há quanto tempo ninguém mexe).

No meio da revisão ele pediu mais três coisas (o resultado está no HISTORICO): World of Tanks que não voltava da área de
trabalho, desligar lento, e o **Som da partida**: "o próprio jogo faz a thumbnail da taskbar piscar vermelho laranja quando
começa, esse deve ser o trigger, quero ser capaz de escolher o som, mas crie simples modernos para mim (novo mod)".

## Lista de 22/12, noite (ideias 77 a 83)

Marcou só a **82 Captura com rolagem**, e pediu mais sugestões antes de começar. Não marcou o teto de brilho (77 e 78), que foi pergunta dele:
expliquei, mas não fazer sem ele pedir. Também não marcou 79, 80, 81 e 83.
Da segunda lista (84 a 91) escolheu 86, 87, 90 e 91; não marcou 84, 85, 88 e 89. Palavras dele:
- **HDR:** "arrume problemas de capturas pois uso HDR no monitor e sempre sai meio estranho na tela, tudo meio esbranquiçado".
- **87 Som na barra:** "um simbolozinho como a risca que temos hoje de apps abertos, mas adicione alguma coisa do lado"; o risco muda de tamanho e cor quando
  o app está na frente, "faça animações também para o tamanho mudando".
- **Testes:** "Estou longe do PC, pode assumir o controle".

## Cinco pontos de 22/12 (fim da noite)

- **Ilha:** "ao clicar em qualquer lugar eu quero que abra o app respectivo e não a capa... abrir capa é inútil". A capa ampliada saiu; não sugerir de volta.
- **App aberto pela ilha:** "quero tela cheia (não F11)" = maximizado, sempre.
- **Volume de um app:** o cartão fica em cima da miniatura do app, não no meio da tela.
- **Fundo animado:** mais vivo, "não quero que seja muito rápido para não me dar tontura, mas parece estático". Vida pela luz e sombra, nunca balançando a foto.

## Lote de 22/12 (do widget das ideias 66 a 74)

Escolheu 66, 67, 69, 70, 71 e 72, "faça o que achar melhor". Não marcou 68, 73 (**"já tenho iCAT nvidia para isso"**: não sugerir), 74 e 15.
- **69 Filtrar digitando:** "já não tenho isso?".
- **72 Captura:** "quero deixar a captura top, com desenhos, círculos, quadrados (formas), mudar cores, tintas, bloco de texto,
  recrie ela, deixe cheia de funcionalidades".
- **Ilha:** "quando eu fecho a island e a taskbar encolhe antes da island fechar, a island fica meia bugada pois não tem para onde ir".
- **Noite:** "gosto de deixar o Claude trabalhando enquanto eu durmo, gostaria de um mod que desligasse a tela se possível (se não
  atrapalhar você), desligar somente o brilho do monitor... cuidado pois tenho desligar automático em 5 minutos, altere se precisar".
- **Filme à noite:** "um threshold de volume máximo, para nunca passar daquilo, ter um botão que teste o volume máximo para eu ouvir".
- **Cópia:** "tenho dois popups, o menor é inútil" (a pílula da Barra de downloads em cima do Cartão de cópia).
- **Windows Animations:** perguntou "para que isso?" (desligar). Só explicar; não desligar sem o sim dele.
- **Push (22/12):** "faça todos testes e termine subindo para o GitHub tudo, por favor". Vale para este lote; os próximos, perguntar.

## Sete pontos de 22/12 (tarde)

- **Cor da pasta** fica **dentro de Ferramentas**: "para não poluir".
- **Volume de um app** muda na hora, "right away", mesmo sem nada tocando ("não queria ter que dar play").
- O cartão do volume de um app nunca fica atrás da miniatura.
- Perguntou se precisa mesmo dos arquivos de paginação: a P-029 pode voltar à conversa.
- **"Pode fazer os três"** (fim da tarde): desligar o Windows Animations, devolver a permissão do Windows e reduzir a paginação para 4 GB. Feito.
- **Aviso da partida:** "refazer... eu perdi uma partida". Um aviso perdido custa a partida: melhor avisar demais (cedo, em todas as saídas, repetindo)
  do que de menos. Cada parte se desliga nas configurações.

## Leitor de .md (22/12, formulário)

- **Programa próprio, só para ler:** "editar uso VSCode". Não quer pagar o Typora.
- **Saúde ocular em primeiro lugar:** "odeio aquele branco, meu quarto nunca fica tão claro". Sépia escura "seria o mais saudável para os meus olhos"; também
  Preto OLED, Cinza-escuro, Azul-noite e Vidro ao vivo.
- **Quis:** cores de cada parte, fontes, medidas, salvar temas; atualizar sozinho, índice, lista da pasta, Ctrl+F, voltar onde parou.
- **Não marcou (não fazer sem ele pedir):** Mermaid e fórmulas, abas, busca na pasta inteira, copiar código, tarefas clicáveis, imagem de fundo, tema por
  pasta, Espiar formatado.
- **Prioridade:** "mostrar tudo perfeitamente... mas obviamente deixe em 180fps, vsync".
- **À espera dele:** o vidro do Leitor é o acrílico do Windows, para a janela aparecer nas capturas (o vidro da casa a esconderia).

## Cópia de segurança (22/12)

- "Criar, em outro disco": o E: (HDD de 1 TB, separado do C:). O D: tem pouco espaço. Fora da cópia, por escolha minha: segredos e o histórico da Área de
  transferência.
- **Leitor, vidro:** "Não pedi nenhum fundo transparente de vidro". É só um dos temas (marcado no formulário); ofereci tirar, ele não respondeu ainda.

## Escolhas por mod

- **Desktop Marquee:** atraso 50, fade 150, velocidade 100, ajustados por ele (19/12). **Não mexer.**
- **Tema (lv):** cor de destaque = a do Windows (o roxo). `accentFromWallpaper` desligada por padrão (20/12).
- **Flip 3D:** alternar entre janelas do mesmo app pelo **Ctrl+Alt+Tab**, não Alt+` (20/12).
- **Magic Pointer:** sem API (`typeToAsk` desligado); escreve no rascunho do Claude ou do Gemini, **nunca aperta
  Enter**; só en e pt-BR; dois ícones de assistente. Nunca ler o valor `apiKey`. Ações conforme o app ligadas
  (20/12).
- **Media Island:** o vidro do cartão é ao vivo (WGC); ele nunca tira print com o cartão aberto, então não precisa
  aparecer em capturas.
- **Explorer GPU:** cor de destaque do DWM (não a da `UISettings`, rosada); seleção instantânea (19/12).
- **File Explorer Styler:** roda a versão corrigida do autor como `local@` até sair o oficial novo (ele deu o
  "sim", 20/12).
- **Coluna com o tamanho das pastas (15):** ainda sem escolha dele. O oficial `explorer-details-better-file-sizes` **não está
  instalado** (conferido em 21/12; os registros diziam "ligado" por engano).
- **Release v1.6 do conversor:** já publicada em 13/12 (Lovama, tag v1.6, zip com SHA-256 2489d05d…). O registro
  dizia "espera o pronto" por engano até 21/12. A v1.7: o dono disse "Publicar a v1.7" (21/12); publicada no mesmo dia.
- **Cartão Desligar (21/12):** "não quero que tenha o X para fechar e não quero que possa ser mexido na tela": sem X, fixo; Esc fecha.
- **Cartão Desligar, visual (21/12):** "não gosto do vermelho... desligar em roxo e os outros em branco, elegante e moderno", menos opaco; e "a tela inteira aplicar um efeito, escolha qual para cada botão" (escolhas da IA: ver a ficha do lv-convert). Os efeitos são no **monitor inteiro**, "como se fosse um organismo vivo", ficando preto ao desligar.
- **Ideias de 14/12 (IDEIAS.md):** ele escolhe; a lista de 50 ainda tem itens não escolhidos.
- **Ilha na barra (22/12):** cantos iguais aos da barra (8 px), não pílula; nenhuma cor vazando da ilha para a barra ("feio, parece um efeito vidro bugado").
