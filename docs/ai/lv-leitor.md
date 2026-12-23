# Leitor (lv) (`lv-leitor`)

Programa próprio (não é mod) para **ler** `.md` com o olho descansado. Só leitura: editar é no VS Code. 1.0, 22/12/2026.

| Arquivo | O que é |
|---|---|
| `leitor/lv-leitor.cpp` | a janela, a leitura do arquivo, o vigia da pasta, as fotos, a conversa com a página |
| `leitor/ui/index.html`, `app.css` | a página e o visual |
| `leitor/ui/themes.js` | os seis temas, os padrões, a conta do contraste |
| `leitor/ui/markdown.js` | `.md` → HTML limpo (tarefas, avisos do GitHub, notas, dados do começo, âncoras) |
| `leitor/ui/app.js` | a interface: índice, lista, busca, aparência, lugar da leitura, pausa, teclas |
| `leitor/ui/lib/` | markdown-it, DOMPurify, highlight.js, sem mudança (`LICENCAS.txt`) |
| `tools/build-leitor.sh [pasta]` | compila (~5 s) e instala em `%LOCALAPPDATA%\Programs\lv-leitor`; baixa o SDK do WebView2 e confere o SHA-256 |
| `tools/leitor_registro.py [--tirar]` | "Abrir com" dos `.md` (só HKCU) e o atalho do Menu Iniciar |

## Notas

- **Decisões do dono:** em `DECISOES.md`, "Leitor de .md". Padrão: Sépia escura.
- **Olhos:** texto com contraste perto de 10 (forte o bastante para ler, sem o brilho do branco puro); o teto é escolha nossa, não medida de estudo.
  Pesquisa: tema escuro tem resultado misto (PMC12027292); texto amarelado cansou menos e vermelho mais, e um pouco de luz no quarto ajuda
  (PMC11175232); lente contra luz azul provavelmente não ajuda (Cochrane CD013244). Não achei estudo só de sépia. Não prometer saúde ao dono.
- **Teclas:** Ctrl+F busca (F3, Shift+F3), Ctrl+B lista, Ctrl+I índice, Ctrl+vírgula aparência, Ctrl+O abrir, Ctrl + e − (ou a roda) tamanho, Ctrl+0
  volta, Alt+← e → (ou os botões do mouse) andam entre arquivos, Ctrl+W fecha.
- **Motor:** WebView2, a interface em `https://leitor.example/` (nome que só existe dentro do programa). A página fala por texto (`comando\nargumentos`), o
  programa responde em JSON. Um processo só, uma janela por arquivo.
- **Segurança:** o `.md` é tratado como estranho: HTML limpo pelo DOMPurify, CSP sem script de fora, `style`, `class` e `id` do arquivo não valem. Link
  para algo que não é `.md` só mostra no Explorer, nunca executa. Imagem de rede (`\\servidor`) só se o `.md` já estiver lá.
- **Atualizar sozinho:** `ReadDirectoryChangesW` (dorme até mudar); só os blocos diferentes são trocados e a leitura fica no lugar (~125 ms).
- **O vidro daqui é o acrílico do Windows, não o da casa (WGC).** O da casa precisa de `WDA_EXCLUDEFROMCAPTURE`, e uma janela de leitura sumiria das
  capturas do dono. É ao vivo do mesmo jeito. Exceção à regra do CLAUDE.md, a confirmar com ele.
- **`LvOwnGlass` no `WM_NCCREATE`** (P-053): depois do `CreateWindowEx` é tarde, o Translucent Windows já pôs o vidro dele.
- **Barra de título e faixa da rolagem** têm a cor do tema também no Vidro: elas ficam fora do véu da página e clareavam com algo branco atrás.
- **Fonte do código:** Consolas. A Cascadia deste PC sai em negrito no motor, mesmo pedindo peso normal.
- **Onde guarda:** `%LOCALAPPDATA%\lv-leitor\config.json` (preferências e temas), `motor\` (o motor; também onde parou em cada arquivo),
  `HKCU\Software\Lovama\Leitor` (cor e lugar da janela, para abrir sem clarão). Erros no `lv-erros.log`.
- **Medido (22/12):** rolagem com a roda a 180 fps em Sépia e Vidro, pior quadro 5,7 ms (uma vez, 1 quadro de 486 levou 16,7 ms); painel desliza em
  189 ms; abre em ~0,5 s; parado 0,00% de CPU, ~290 MB (é o motor; 7 processos). Os 49 `.md` do projeto: até 48 ms cada, nenhum passa da largura.
- **23/12 (revisão):** fechar ou subir de pasta não espera mais a lista de uma pasta grande ou de rede terminar; abrir um `.md` no instante em que outro
  Leitor fecha não espera até 4 s (0,04 a 0,07 s em 7 de 7) nem perde o arquivo; um arquivo que não abre não deixa uma entrada morta no Voltar.
  Conhecidos, sem conserto: se a pasta vigiada some (rede), ele para de acompanhar até reabrir; imagens `https:` de um `.md` são baixadas.
- **Como testar:** `node tools/test/leitor.mjs` (tudo da página, 15 s) e `python tools/test/leitor_tela.py` (clarão, vidro sobre branco, gasto parado),
  um depois do outro. `--exe` testa outra cópia. Os dois usam perfil próprio: as preferências do dono não são tocadas.
- **Armadilhas:** a foto pela depuração mostra a barra de rolagem do Vidro branca (na tela é escura); o evento de roda da depuração pula sem animar e
  daria 180 fps de uma página parada: por isso o `--roda`. A porta de depuração só abre com `--perfil`.
- **Fora por escolha dele:** Mermaid, fórmulas, abas, busca na pasta inteira, botão de copiar código, tarefas clicáveis.
