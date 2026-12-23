---
name: mod-novo
description: Criar um mod novo ou fazer fork de um mod do Windhawk no WH_MODS (originais em upstream/, check, install, configurações, conflitos, ficha, docs, commit). Usar também para mudar a versão de um mod existente.
---

# Mod novo ou fork

**Antes de escrever:** `python tools/jafeito.py <assunto>`; perguntar ao dono o que ele quer mudar (com opções), menos quando
ele já escolheu e disse para fazer; e aplicar as regras do `CLAUDE.md` (180 Hz pelo tempo do quadro, GPU, sem mola, hover
instantâneo, tamanhos nativos, vidro ao vivo). **Coisa nova entra no mod que já cobre a área**; mod novo só a pedido dele.

## Fork

1. Guardar o original: `upstream/<id-original>.wh.cpp` (o `.wh.cpp` oficial de
   `raw.githubusercontent.com/ramensoftware/windhawk-mods/main/mods/<id>.wh.cpp`).
   Pôr no mapa `FORKS` de `tools/upstream-check.py` e de `tools/ficha.py`.
2. Copiar para `mods/<pasta>/<id>-lv.wh.cpp`: `@id <id>-lv`, `@version <original>-lv.1`,
   `@name "<Nome> (lv)"`, `@author Lovama`, `@github https://github.com/Lovama`, `@license` só se o original
   tinha. Página em pt-BR, curta, com "Baseado no X, de <autor>" no fim. Configurações só em pt-BR e inglês.
3. Marcar cada mudança com comentário `// lv:`: a ficha acha os trechos pelo diff com o original.
4. O fork instalado começa com configurações padrão e armazenamento vazio. Copiar as do original só com o
   OK do dono (`reg copy`, sem ler segredos como chaves de API). Desligar o original se os dois mexem nas
   mesmas funções.

## Mod novo

- Arquivo `mods/<pasta>/<id>-lv.wh.cpp`, versão `1.0`, `@license MIT`.
- Tool mod (`@include windhawk.exe`): **sem** `@architecture x86-64` (o windhawk.exe é 32 bits), com uma
  linha de execução própria que segura o processo, e a peça `lv-processo` (`if (!LvToolAlone()) ExitProcess(1);`): espera o processo velho sair e não deixa dois (P-016, P-061).
  Provar depois de instalar: `python tools/test/dobro.py`. Fecha capturas de janelas? Peça `lv-captura` (P-071).
  O mais novo e curto para copiar o esqueleto: `mods/battle-sound/`.
- Mod do `explorer.exe`: ele carrega em **todo** Explorer (pastas em processo separado). O que deve existir uma vez só usa a peça
  `lv-um-so`.
- Mexe em janelas dos outros (esconder, animar, trazer de volta)? Peça `lv-jogo` antes, e ler "Jogo em tela cheia" e "Barra de
  tarefas por cima" na `CONEXOES.md`. Cria uma janela do tamanho do monitor? Marca `NonRudeHWND`.
- Animação: peças `lv-relogio` (o quadro) e `lv-quadros` (a medida). Sem laço nem timer eterno: dormir até um evento.
- Nunca tratador de evento XAML (`SizeChanged` etc.) num mod que recarrega: ao descarregar, ele aponta
  para código que sumiu e o Explorer cai. Só ganchos e objetos de composição.
- Logo depois de criar o arquivo: `python tools/shared.py inserir mods/<pasta>/<arquivo> lv-base` (traz
  `LvHandlerFailed` e `LvThread`; nunca copiar à mão nem editar a peça dentro do mod).
- Todo tratador de evento XAML (e `TryEnqueue`) com o corpo em `try { … } catch (...) { LvHandlerFailed(L"Nome", __LINE__, (unsigned)winrt::to_hresult().value); }`.
- Linha de execução própria: `LvThread(L"Nome", [..] { ... })` (devolve o `HANDLE`), não `CreateThread`/
  `std::thread` cru: uma exceção que escapa vira `std::terminate` e derruba o processo inteiro.
- Versão nova do original de um fork (o resumo de saúde avisa): `python tools/upstream-merge.py <id>`.
- Nunca `BrushTransition` num elemento que um tema do styler possa pintar com `AcrylicBrush`.

## Compilar, instalar, conferir

0. Antes de editar um mod existente, ver se a cópia instalada é mais nova que a do repositório: comparar
   `C:\ProgramData\Windhawk\ModsSource\local@<id>.wh.cpp` (sem os CR) com o arquivo do repo.

1. `tools/check.sh mods/<pasta>/<arquivo>` (fiscal das regras, YAML das configurações: `: ` dentro de texto sem aspas quebra
   o Windhawk) e compilação completa.
2. Exportar a chave do registro antes de mexer nela:
   `MSYS_NO_PATHCONV=1 reg export "HKLM\SOFTWARE\Windhawk\Engine\Mods\local@<id>" backups/<id>-<data>.reg`.
3. `tools/install.sh mods/<pasta>/<arquivo>`: instala, confere com o `verify.sh` (carregou? caiu?), grava os padrões das configurações novas e
   refaz a ficha `docs/ai/<id>.md`. Uma lista de textos com um item só também é gravada; lista vazia ou maior, não: o mod trata a
   lista vazia. Mudar o padrão no YAML não muda um mod já instalado (o Windhawk guarda
   os valores): configurações novas o install grava; trocar o valor de uma existente é no registro, com backup.
4. `python tools/conflicts.py` (ganchos iguais em dois mods).
5. Log do mod: `python tools/test/dbwin.py 20 <filtro>`.

## Documentar e enviar

- Escrever/atualizar as **Notas** da ficha `docs/ai/<id>.md`: para que serve, decisões do dono, armadilhas,
  como testar. Mod novo: `python tools/ficha.py` cria a ficha e o índice.
- `docs/TESTES.md` (o que o dono precisa ver), `docs/CONEXOES.md` (se ligar a outro mod), `README.md`
  (a tabela de mods), `docs/PLANO.md` (marcar o item).
- Os registros do "Gerente do projeto" (CLAUDE.md): ficha, HISTORICO, PROBLEMAS, DECISOES, PLANO, IDEIAS.
- Commit como Lovama, terminando com a linha `Co-Authored-By` do Claude. **Push só com o sim do dono** (repositório público).
  Nunca `backups/` nem o e-mail real.
