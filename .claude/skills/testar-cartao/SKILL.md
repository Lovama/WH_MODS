---
name: testar-cartao
description: Testar um cartão ou o palco do lv-convert/lv-stage (ferramentas, Espiar, clip, conversões) sem derrubar o Explorer e medindo fps. Usar antes de instalar qualquer mudança em converter/.
---

# Testar um cartão do conversor

1. Compilar: `tools/build-converter.sh` (no Bash; gera `lv-convert.exe` e `lv-stage.dll` em
   `%LOCALAPPDATA%\Programs\lv-convert`). Ferramentas de teste: `tools/test/build.sh` uma vez
   (gera `tools/test/bin/`). **Não recriar ferramentas no scratchpad**: o README de `tools/test/` lista todas.
2. **Todos de uma vez** (depois de mexer em `ui.inc` ou antes de uma release, com o PC livre):
   `powershell -NoProfile -File tools/test/cartoes.ps1 [-Only peek,trim]`, com as amostras de
   `tools/test/amostras.py`. **Um só, num comando:** `powershell -NoProfile -File tools/test/card.ps1 -Tool <destino> -Files <arquivo>`
   (ações com `-Actions "key:40","key:13"`, fotos com `-Snap "600,1800"`). Responde numa linha:
   `cartão trim · 177 fps · 1 lentos (pior 62 ms) · saída 0 · 0 erros no log → OK`. Um único quadro lento
   na abertura é normal. Só desça aos passos abaixo se der RUIM ou se precisar de mais detalhe.
3. Abrir pelo **hospedeiro da DLL**, nunca direto no Explorer (um erro numa ferramenta derruba o Explorer):
   - `tools/test/bin/stagehost.exe "<flags> <destino> @lista" fg` (a `@lista` é um arquivo UTF-16 com um
     caminho por linha); `fg` pega o primeiro plano como o Explorer faz.
   - ou `powershell -File tools/test/tooltest.ps1 ...`, que abre, manda teclas/cliques por mensagem e
     mostra o log.
4. Medir: o log é `%TEMP%\lv-convert.log`. A linha `quadros: N … X fps, K acima de 1,5 quadro` é o
   resultado: 170–180 fps e poucos quadros lentos = bom. Detalhe de cada quadro lento só com
   `LVCONVERT_SLOWLOG=1`.
5. Ver: `LVCONVERT_SNAP=600,1800` grava `%TEMP%\lv-snap-<ms>.png` nesses tempos (abrir com Read).
   As fotos atrasam quadros: medir fps sem elas.
6. Sem cartão: `lv-convert.exe --nogui --opts <OptsText> <destino> <arquivo>` roda só o trabalho
   (o trim precisa do trecho nos dois últimos campos, em 100 ns). Conferir vídeo com o ffmpeg do WinGet
   (só para conferir; o produto não usa ffmpeg).

7. Uma versão ainda não instalada: `LV_EXE` e `LV_STAGE` apontam os testes para outro `lv-convert.exe` e `lv-stage.dll`.
   Mexeu em zip ou extrair: `arquivos.py` e `zip_fora.py` (um .zip malicioso não pode gravar fora da pasta, P-069). Renomear: `renomear.py`.

Armadilhas:
- **Toma a tela e o teclado:** com o dono no PC, avisar e esperar o ok (a trava recusa; com o ok, `LV_TESTE_JA=1`).
- **`power` desliga o PC de verdade:** só no hospedeiro, com `LVCONVERT_POWER_DRY=1` e `-Files 'C:\Windows'` (P-018).
- Cartão que se mexe sozinho sem entrada (vídeo, som, contagem): pôr `t.alive = true`, senão ele descansa e congela. O gasto de um
  cartão parado: `python tools/test/cartao_parado.py <destino> <arquivos>`.
- Janela do tamanho do monitor: marca `NonRudeHWND`, e conferir com `python tools/test/tela_cheia.py -- <comando>` (P-032).
- 30 fps = a janela não tem o primeiro plano (o DWM limita). Use `fg` no hospedeiro, não conclua que o
  código está lento.
- Um Explorer aberto pelo shell elevado (`explorer.exe <arquivo>`) é outro processo, com todos os mods,
  e a espera pelo compositor volta na hora (fps falsos). Não abrir janelas assim; se abriu, pare só
  esse PID.
- Teclas para um app elevado não chegam (UIPI). Para colar/digitar, a janela de teste não pode ser elevada.
- O que só se confirma vendo a tela vai para `docs/TESTES.md` (o dono testa).

Depois de passar: instalar já foi feito pelo build; atualizar as notas de `docs/ai/lv-convert.md` se algo
importante mudou.
