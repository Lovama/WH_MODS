# Revisão geral de 23/12: o mapa

Pedido do dono (23/12, 0 h): "Quero achar tudo de bug... rode cada coisinha e veja o que podemos melhorar, deixar mais eficiente. Monte um mapa do que
melhorar e rode tudo... vou deixar a noite inteira rodando." Depois: "Vou ficar longe do PC, não me peça nada, faça tudo sozinho, audite tudo."

**Estado: terminada em 23/12, de manhã.** 19 defeitos registrados (P-054 a P-072), 23 mods com versão nova, mais o conversor, o fundo e o Leitor. Nada foi publicado. O dia a dia está
no HISTORICO; cada defeito, no PROBLEMAS.

## 1. Achados e consertados

| P | Onde | O que acontecia | Antes → depois |
|---|---|---|---|
| 054 | Window Motion | Programas de console caíam ao abrir num pseudoterminal | 0 de 33 → 36 de 36 abrem |
| 055 | Barra de captura | Captura com rolagem saía cortada ou repetida | 1 de 3 com defeito → 4 de 4 certas |
| 056 | Noite | Cada tela apagada deixava uma placa de vídeo viva | 82 linhas do driver → 0. **Instalar: ver a seção 4** |
| 057 | Window Motion | Escrevia na memória de outro quando a janela sumia no meio de um aviso | 40 de 60 → 0 de 60 |
| 058 | Explorer GPU | Arquivo fantasma ou dobrado depois de filtrar digitando | 5 de 12 → 0 de 12 |
| 059 | Área de transferência | Os itens fixados podiam se perder; Win+V colava o item errado | quem não lê o índice não grava |
| 060 | Cartão de cópia | "Movido para a Lixeira" ao apagar num pendrive | o aviso só aparece com Lixeira |
| 061 | 10 mods de ferramenta | Dois processos do mesmo mod ao mesmo tempo | um só (`dobro.py`) |
| 062 | 8 mods | Trocar ou desligar o mod no meio de algo deixava código apontando para o nada | esperado ou preso na saída |
| 063 | Explorer GPU | Tirar o mouse de um vídeo travava a janela | até 270 ms → 2,7 ms |
| 064 | Ilha, Taskbar Styler | 16 tratadores sem rede: um erro derrubaria o Explorer | todos com rede; o fiscal agora os vê |
| 065 | Conversor | Zip e extrair falhavam com emoji, japonês ou senha | funcionam; senha avisa |
| 066 | Conversor | Renomear deixava nomes provisórios se um arquivo estivesse em uso | tudo volta ao nome certo |
| 067 | Conversor | "Caber em 10 MB" mentia; GIF de gravação acelerado | diz o tamanho real; tempo certo |
| 068 | Fundo animado | Caía na troca do driver; sumia num desligamento cancelado | aguenta (parte só revista no código) |
| 069 | Conversor | **Defeito meu, desta noite:** um .zip malicioso gravava fora da pasta | recusado (`zip_fora.py`) |
| 070 | Cartão de cópia | Desfazer não fazia nada com outra janela na frente | 0 de 3 → 3 de 3 arquivos |
| 071 | Flip 3D, Window Motion | O serviço de captura do Windows travou e levou o Alt+Tab junto | o processo se troca sozinho |
| 072 | Explorer GPU | Voltando a uma pasta, Ctrl+A e Ctrl+Z não faziam nada | 1 de 4 → 4 de 4 |

Também: o `saude.py` conta as quedas dos outros programas e só acusa vazamento que continua subindo; o fiscal (`regras.py`) lê os tratadores com `auto_revoke`.

## 2. O que foi olhado, e como

- **Código:** os 30 mods; nos forks, as nossas linhas contra o original (`upstream/`), não o original inteiro. O conversor com as ferramentas, o fundo, o Leitor e `shared/`.
  No fim, tudo o que mudou na noite foi relido (foi assim que apareceram o P-069 e o P-070).
- **Bateria de `tools/test`:** 31 testes, 16 cartões, 20 conversões. Os dois que falharam eram defeitos de verdade (P-055, P-056).
- **Quedas dos últimos 10 dias**, analisador estático do Clang, e o medidor de quadros.
- **Não rodado:** o que toca som (`partida`, `voltar`, `sons`, `som_barra`, `avisos app`, `ilha --abre`), por ser madrugada, e o que reinicia o Explorer (`clique-barra`).
- **Testes novos:** `console`, `janela-some`, `abas`, `menu`, `dobro`, `executar`, `arquivos`, `renomear`, `zip_fora`, `desfazer`, `foco_pasta`, `captura_presa`, `captura`.

## 3. Visto e deixado como está

- **Quadros atrasados:** painel da ilha ~11% (P-021, já trabalhado), Magic Pointer 4,1%; o vidro do Executar abre a 169 a 176 fps.
- **Num PC sem a exceção da NVIDIA**, um cartão de vidro com algo mexendo atrás pode atrasar mouse e timers. No do dono não acontece.
- **Vidro dos cartões (`lv-vidro`):** o fechamento da captura do monitor tem em teoria o risco do P-071; nunca aconteceu, nem com o serviço travado. A linha que pede a
  permissão da captura não prende a DLL se passar de 6 s.
- **Captura:** imagens fixadas na tela não sobrevivem à troca da placa de vídeo. **Executar:** com o fundo opaco, a captura ainda roda.
- **Conversor:** um cartão parado acorda a cada 16 ms sem desenhar. **Magic Pointer:** guarda ~32 MB de vídeo.
- **Leitor:** pasta de rede que some deixa de ser acompanhada; imagens `https:` de um `.md` são baixadas.
- **Mod descarregado no meio de um arrasto** no Explorer: não coberto. **Flip 3D:** se o processo morrer aberto, a animação do Windows fica desligada até sair da sessão.
- **Código sem uso** em Explorer GPU, ilha, Window Motion, miniaturas e Executar: não atrapalha; sai quando se mexer ali.
- **`dwm.exe` caiu em 13/12 e 16/12** dentro de `DispBroker.Desktop.dll`, do Windows: sem sinal de mod nosso.

## 4. Espera o dono

- **Noite 1.0.4:** a tela estava apagada pelo próprio Noite a noite inteira; instalar a acenderia. Depois: `tools/install.sh mods/night/night-lv.wh.cpp`.
- **Extrair aqui:** passar aos arquivos extraídos a marca "veio da internet", como o Windows faz? Mais seguro, com um aviso a mais ao abrir programas.
