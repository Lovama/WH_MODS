# Como instalar

Guia para instalar os mods em outro PC. Dá para seguir sozinho, mas foi
escrito pensando em quem pede ajuda a uma IA (Claude, ChatGPT…): passe este
arquivo para ela.

**Prefere clicar em vez de ler?** Baixe o [INSTALAR.html](INSTALAR.html) e abra no navegador: o mesmo passo a passo,
com um botão que copia o código de cada mod.

## Antes de começar

- **Ponto de restauração:** Iniciar → "Criar ponto de restauração" → **Criar**
  (com a proteção do disco C: ligada em **Configurar**).

- **Windows 11** de 64 bits, atualizado.
- **[Windhawk](https://windhawk.net)** instalado (gratuito). Ele compila e
  carrega os mods.
- Opcional:
  - **Placa NVIDIA**, para o conversor fazer vídeo pela GPU. Sem ela, a
    conversão continua funcionando, só fica mais lenta.
  - **Word, Excel e PowerPoint**, para converter documentos do Office em PDF.

Os mods são independentes: instale só os que quiser.

## Instalar um mod (pelo Windhawk, sem programar)

1. Abra o arquivo do mod no GitHub (pasta `mods/`) e clique em **Raw**.
   Copie tudo (Ctrl+A, Ctrl+C).
2. No Windhawk, clique em **Criar um novo mod** (*Create a New Mod*). Apague
   o exemplo que aparece no editor e cole o arquivo.
3. Clique em **Compilar mod** (*Compile Mod*) e espere terminar sem erros.
   Feche o editor e confira se o mod está **ativado**.
4. Se você já usa o mod original da comunidade, **desative o original**. Os
   dois mexem na mesma coisa e brigam. A coluna "Base" do
   [README](README.md) diz qual é o original de cada um.

As opções de cada mod ficam na aba **Configurações** (*Settings*) dele no
Windhawk. Para desfazer, desative ou remova o mod.

## Context Menu, Espiar com Espaço, Área de transferência e Em uso: instalar também o conversor

O menu funciona sozinho. Para ter **Converter para**, **Extrair aqui**,
**Compactar em .zip** e o submenu **Ferramentas** (Quem está usando?,
Renomear em lote, Limpar dados da foto, Cortar vídeo, Organizar pasta, Achar
duplicados), e para o **Espiar com Espaço**, a **Área de transferência** e o
**Em uso** funcionarem, é preciso instalar o lv-convert, que é compilado com o próprio Windhawk:

1. Instale o **[Git para Windows](https://git-scm.com/download/win)** (ele
   traz o Git Bash).
2. Abra o Git Bash e rode:

   ```bash
   git clone https://github.com/Lovama/WH_MODS.git
   cd WH_MODS
   tools/build-converter.sh
   ```

3. O resultado aparece em `%LOCALAPPDATA%\Programs\lv-convert`, onde o menu
   procura o conversor. Não precisa de administrador nem de reiniciar.

Com o **Explorer GPU** também instalado, os arquivos convertidos pousam
exatamente no ícone novo. Com a **Barra de downloads**, o progresso de uma
conversão aparece numa pílula de vidro acima da barra de tarefas.

## Observações

- **Context Menu:** substitui menus como o Nilesoft Shell. Se você usa um
  deles, desinstale-o antes.
- **Translucent Windows:** muda as cores do sistema. Para voltar ao normal,
  desative o mod.
- **Magic Pointer:** envia o que você selecionar para o Claude ou o Gemini.
  Usa o app instalado ou, se não houver, o site.
- **Tema:** opcional. Uma cor de destaque e um vidro (tinta, véu, desfoque)
  para todos os mods de uma vez. Desligado, cada mod usa a cor do Windows.
- **Espiar com Espaço:** se você usa o QuickLook ou o Peek do PowerToys com
  a mesma tecla, deixe só um deles ligado.
- **Taxa de atualização:** as animações seguem o vsync do monitor. Foram
  afinadas num monitor de 180 Hz, mas funcionam em qualquer taxa.

## Para a IA que estiver ajudando

- Cada arquivo `mods/<pasta>/<id>.wh.cpp` é um mod completo do Windhawk.
  Cole **um arquivo por mod novo** no editor; nunca junte dois.
- Instalação sem o editor (opcional, Git Bash **como administrador**):
  `tools/install.sh mods/<pasta>/<id>.wh.cpp`. Ele compila com o Clang do
  Windhawk, grava a DLL e a chave `HKLM\SOFTWARE\Windhawk\Engine\Mods\local@<id>`
  do mesmo jeito que o editor. Exporte essa chave antes, se ela já existir.
- `tools/check.sh <arquivo>` só confere as configurações e compila, sem
  instalar. Use-o para diagnosticar erros de compilação.
- O conversor precisa estar em
  `%LOCALAPPDATA%\Programs\lv-convert\lv-convert.exe` e `lv-stage.dll`. O
  log fica em `%TEMP%\lv-convert.log`.
- Os logs dos mods aparecem no Windhawk: abra o mod, depois **Mostrar log**.
