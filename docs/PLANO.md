# Painel do projeto

Atualizado em 20/12/2026, fim da tarde. **Primeiro arquivo de toda sessão.** Mostra só o que está vivo; cabe numa
tela. Quem mantém é a IA, ao terminar cada coisa (regras no `CLAUDE.md`, "Gerente do projeto").

| Arquivo | Para quê |
|---|---|
| `docs/DECISOES.md` | o que o dono decidiu, escolheu e recusou; como ele quer que eu trabalhe. **Ler antes de sugerir.** |
| `docs/PROBLEMAS.md` | cada problema: sintoma, causa, solução, resultado medido, lição |
| `docs/HISTORICO.md` | diário das sessões (pedido, o que foi feito, commits) |
| `docs/TESTES.md` | o que só o dono confere na tela |
| `docs/IDEIAS.md` | ideias numeradas (o dono escolhe) |
| `docs/CONEXOES.md` | contratos entre os mods |
| `docs/ai/<id>.md` | ficha de cada mod: código, ganchos, notas, armadilhas |

Antes de sugerir ou investigar qualquer coisa: `python tools/jafeito.py <palavras>`.

## Estado

28 mods do Windhawk (um deles liga o fundo animado) + o conversor (`lv-convert`), todos instalados e no GitHub. Explorer sem
quedas há 3 dias. Todos os laços de animação no relógio de 180 Hz e medidos (`lv-quadros.log`). Nada meu pela
metade.

## Em andamento: lote 3 (20/12 noite; o dono escolheu, fazer todos; parado com o limite semanal em 97%)

- [x] **58 Desligar de vidro:** Context Menu lv.21 + cartão `power` (falta o dono ver o Alt+F4 de verdade).
- [x] **52 Win+D como uma cortina:** Window Motion lv.11 (falta o dono ver).
- [ ] **56 Dicas de vidro na barra.** Ainda não começado. Ponto de partida: as dicas da barra do Windows 11 são
  `ToolTip` do XAML num `Popup` (bandeja, Iniciar, pesquisa; os apps já têm a miniatura na hora). Ver primeiro se o
  Taskbar Styler (lv) alcança o `ToolTip` (vidro por estilo, sem código); o atraso não tem propriedade pública no
  XAML do sistema: investigar antes de prometer "na hora".
- [ ] **57 Menu Iniciar a 180 fps pela GPU.** Ainda não começado. Manter o tema LiquidGlass do Start Menu Styler
  oficial; o mod novo (ou fork) anima só a entrada/saída (StartMenuExperienceHost, composição XAML), medir com
  `lv-quadros`.
- [ ] **53 Bateria dos aparelhos no Island.** Ainda não começado. Visto rodando: `BudsManager.exe` (fones Samsung
  Galaxy Buds): conferir se o Windows expõe a bateria deles (propriedade de bateria do dispositivo Bluetooth) antes
  de fazer; o mouse/teclado sem fio também.

## Monitorando

- **P-016 Flip 3D:** o processo de ferramenta sumiu depois de instalar a vsync.9 (Alt+Tab caiu no nativo);
  reinstalado e funcionando. Se sumir de novo depois de um Ctrl+Alt+Tab: desligar `sameAppCtrlAltTab` e
  investigar.

## Espera o dono

- **Release v1.6 do conversor** (`release/lv-convert-1.6-win-x64.zip`): aprovada; falta o "pronto" para conferir
  a página no GitHub e publicar (receita `publicar-release`). Ainda não publicada.
- **15. Coluna com o tamanho das pastas:** o oficial `explorer-details-better-file-sizes` 1.6 está ligado; falta ele
  dizer se basta (fork só se faltar algo).

## Espera algo de fora

- **File Explorer Styler: voltar ao oficial** quando o Windhawk ou o `upstream-check` mostrar uma versão acima de
  1.7.2: `python tools/versoes.py ligar windows-11-file-explorer-styler`, desligar o `local@`, medir com
  `python tools/test/janelas.py 10` três vezes (deve ficar < 1 MB por janela). Contexto em P-008.

## Falta o dono ver

57 itens sem `[x]` em `docs/TESTES.md`. Os do lote mais novo (fim do arquivo): ações por app no Magic Pointer,
Ctrl+Alt+Tab do mesmo app, Explorer GPU lv.17, Window Motion lv.10. Antigos ainda sem resposta: microfone no Island,
atalhos por segurar Win, cartão de cópia, rolagem suave, avisos de volume e brilho, barra de captura, Shift+roda =
brilho, Window Motion (ainda pisca?), Shift+X na miniatura, barra de downloads, prateleira da Área de
transferência. **Ele não quer rodada guiada** (DECISOES): só lembrar se ele perguntar o que falta testar.

## Técnico (posso propor, uma linha cada)

- Vidro que só redesenha quando o fundo atrás do cartão muda (`DirtyRegionMode` do Island) nos 7 mods de vidro:
  menos trabalho de GPU. Não feito.
- Medir o Media Island abrindo o painel com o mouse de verdade (o mouse simulado não abre).

## Não sugerir de novo

Feito, recusado ou decidido; detalhes em `PROBLEMAS.md` e `DECISOES.md`.
- Memória/vazamento do Explorer → feito (P-008).
- 180 fps e GPU nos mods → feito (P-009 a P-014); o resto do Magic Pointer na GPU → não vale.
- Hash no menu, renomear em lote, PDF, texto da imagem, mapa de espaço, remover fundo, favoritos → recusados.
- Cor de destaque tirada do fundo → testada e recusada (o roxo fica).
- Mover o Windhawk de disco → já está no NVMe.
- Rodada de testes guiada → só se ele pedir.

## Últimas sessões (detalhes no HISTORICO)

- **20/12 fim da tarde:** tremida dos ícones da barra resolvida (Taskbar Smooth Motion lv.6, P-017).
- **20/12 tarde:** lote 2 (Explorer GPU lv.17, Window Motion lv.10, Magic Pointer lv.9 e lv.10, Flip 3D vsync.9,
  Tema 1.1 desligado) e este painel.
- **20/12 manhã:** volume por app, Shift+X na miniatura, aviso de desfazer, medidor de quadros em todos os laços,
  peças `lv-relogio` e `lv-vidro`, Explorer GPU lv.16.
- **19–20/12:** pedidos 39–47, molas tiradas, original 1.2.3 do Explorer GPU, vazamento por janela (P-008).
