# Testes

Log: DbgViewMini (ou **Mostrar Log de saída** no editor do Windhawk).

## island-media-controls-lv (1.0.15-lv.10, Entregas 1 e 2)

Antes: no Windhawk, desative o **Island Media Controls** original. Crie um mod
novo, cole `island-media-controls/island-media-controls-lv.wh.cpp`, compile e
ative. As configurações começam iguais às suas.

| # | Cenário | Esperado |
|---|---|---|
| 1 | Tocar música e pausar/fechar o player até não haver mídia | O espaço ao lado da bandeja fecha suave (~0,3 s); a bandeja desliza para a direita, sem pulo |
| 2 | Voltar a tocar | O espaço abre suave e a ilha aparece quando ele termina de abrir |
| 3 | Clicar na ilha para expandir e fechar o card | O espaço da ilha encolhe junto com a abertura e volta ao fechar; o **relógio fica parado** e só a borda esquerda da pílula desliza |
| 4 | Abrir e fechar o card várias vezes | Movimento liso; assenta sem quicar (elasticidade 20%, ajustável) |
| 5 | Trocar de música | Título e artista trocam com um fade no lugar, **sem deslizar** |
| 6 | Fechar o card devagar sobre um fundo que muda (vídeo tocando atrás) | O vidro mostra o que está atrás ao vivo até sumir, sem recorte de papel de parede nem imagem parada |
| 7 | Reiniciar o explorer com música tocando e sem música | A ilha volta certa nos dois casos |
| 8 | Com música tocando, abrir uma janela nova maximizada (navegador, Explorer) e mostrar a barra | A ilha já está lá, com capa e texto, sem atraso |
| 9 | Abrir e fechar o card várias vezes, com e sem música trocando | Abre na hora, sem engasgo no primeiro quadro; vidro desenhado pela GPU |
| 10 | Passar o mouse na ilha pequena | Ela **não cresce**; um brilho de vidro aparece suave e segue o mouse; some suave ao sair |
| 11 | Tocar algo no YouTube (Opera) e no Spotify ao mesmo tempo e abrir o card | Pílula no canto da capa com os dois ícones; o app controlado tem um anel |
| 12 | Clicar no ícone do outro app | Título, capa e controles passam para esse app; a ilha também |
| 13 | Clicar no ícone do app atual | O app vem para frente (restaurado se minimizado) e o card fecha |
| 14 | Depois de escolher um app, dar play num terceiro | A ilha volta a seguir quem começou a tocar |
| 15 | Card aberto: clicar na capa, depois (reabrindo) no título ou artista | O app que está tocando vem para frente e o card fecha |
| 16 | Abrir o card várias vezes | Abre na hora; no log, `Card open` com `show` bem menor que 50 ms e `overlay WGC reusing` em vez de `CreateForMonitor` |

Mande do log as linhas `Animation:` (FPS e maior intervalo entre quadros),
`popup animation timing`, `Card open:` (tempo do clique) e `Card backdrop:`
(deve dizer "GPU image kept"; se aparecer "frames, average", o vidro caiu no
modo CPU de reserva). A última linha `Animation:` só é escrita quando a
próxima animação começa, então passe o mouse na ilha no final do teste.

Esperado no log: cerca de 180 FPS e maior intervalo de ~5,6 ms.
