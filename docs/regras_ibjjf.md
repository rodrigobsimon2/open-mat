# Regras IBJJF No-Gi, ranking e placar (29/11/2026)

Fonte: especificação do operador `regras_ranking_e_hud_ibjjf_no_gi.md` (faixa
preta adulto No-Gi, versão de gameplay, sem absoluto) e o mockup
`ibjjf_broadcast_hud_ranking_mockup.html`.

## Conjuntos de regras (`BoutRules`)

| id | Evento | Transmissão | Faixa do placar |
| --- | --- | --- | --- |
| `ibjjf_open` | IBJJF Open regional | YouTube (`▶ YOUTUBE LIVE`) | `IBJJF RIO NO-GI OPEN \| MAT 08` |
| `ibjjf_grand_slam` | Euros, Brasileiro, Pan, Worlds | FloGrappling (`FLO \| GRAPPLING`) | `IBJJF PAN NO-GI CHAMPIONSHIP \| MAT 08` |

Uma luta de 10 min (`rounds = 1`, sem juízes), `clock_scale = 2.5` (4 min
reais), placar aberto, `venue = ibjjf_mat`. `BoutRules.uses_points()` troca o
caminho dos juízes pelo placar de pontos no `BoutDirector`.

## O que a especificação define (implementado em `IbjjfScoring` / `IbjjfMatch`)

- Pontos com 3 s de estabilização: montada e costas 4; passagem 3 (side
  control ou norte-sul vindo de uma guarda); queda e raspagem 2.
- Vantagem: ataque de finalização real (medidor do minigame passou de 20% sem
  o adversário bater) ou quase-ponto (posição alcançada e perdida antes dos 3 s).
- Punição depois de 20 s sem progressão; escada 1 aviso, 2 = +1 ADV ao
  oponente, 3 = +2 PTS, 4 = desclassificação.
- Ordem do resultado: finalização, DQ, pontos, vantagens, menos punições,
  decisão do árbitro.

## Pontuação progressiva e contagem de 3 s (29/11/2026, depois do teste do operador)

O operador viu "pontos não sendo marcados". A tabela de rotas estava certa
(auditoria de todas as transições: quedas 2, passagens 3, montada e costas 4,
raspagem 2 saindo da guarda). O defeito era a confirmação:

- **Encadeamento:** cada posição segurada por menos de 3 s virava vantagem,
  então queda → passagem → montada dava 4 pontos e 2 vantagens. Agora vale a
  regra da IBJJF: quem passa por várias posições pontuáveis leva todas quando
  estabiliza a última por 3 s (2 + 3 + 4 = 9). Movimento sem pontos de quem
  está por cima (side → norte-sul) mantém a contagem; recuperar a guarda por
  baixo quebra a cadeia e dá a vantagem.
- **Transição em andamento não pausa mais a contagem:** a IA por cima tentando
  golpes congelava os 3 s indefinidamente. A posição só muda no fim da
  transição.
- **Placar:** uma barra `+N · 3-SECOND COUNT` enche sobre o lado de quem está
  estabilizando, e a marcação final nomeia a cadeia (`+9 · TAKEDOWN + GUARD
  PASS + MOUNT`).

## Adaptações da segunda revisão (29/11/2026, "regras tem que ser melhor adaptadas")

- **Saída de área (`IbjjfAreaExit`, especificação 2.5):** a área válida é o
  miolo de 7 × 7 m mais a faixa amarela. Quando o meio da dupla passa da borda
  externa da faixa (4,5 m, distância quadrada), o árbitro reinicia no centro
  atrás de um corte `OUT OF BOUNDS`: mesma posição se estavam no chão, em pé e
  separados se estavam em pé ou no clinch. Espera o golpe em andamento acabar e
  nunca interrompe finalização encaixada. A contagem de 3 s segue valendo.
- **Área quadrada:** o limite físico deixou de ser o octógono
  (`OctagonBoundary.diagonal_scale`); os corpos param a 5,5 m do centro, antes
  do tatame vizinho e das grades.
- **Passagem direta para a montada:** vale 3 + 4 (`GUARD PASS + MOUNT`).
- **Falta de combatividade com as exceções do livro:** ninguém é punido na
  montada ou nas costas; por baixo do side control e do norte-sul só defende
  (só quem está por cima precisa progredir).
- **Aviso antes da punição:** aos 12 s o árbitro chama `LUTE!` para o lutador
  passivo; a punição vem aos 20 s.
- O placar mostra `MAT 08`, o tatame em que a luta acontece no pavilhão.

Escolhas minhas nesta revisão: os 12 s do aviso; "meio da dupla fora" no lugar
dos dois terços do corpo do livro; a exceção de amarração é a que eu lembro do
livro de regras (artigo sobre falta de combatividade) e não foi conferida no
texto oficial.

**Lacunas:** fuga da área para evitar queda ou raspagem (punição + 2 pontos ao
oponente) não existe; o reinício não mostra a volta ao centro (é um corte);
joelho na barriga continua fora.

## Escolhas minhas (a especificação não dá números)

- Estabilização e falta de combatividade correm em segundos reais, não no
  relógio 2,5×.
- A punição vai para quem iniciou menos ações na janela de 20 s; empate pune os
  dois (comum em pé). Qualquer mudança de posição ou ataque real reinicia a janela.
- Raspagem só conta saindo de uma guarda; inverter por baixo do side control
  para a montada vale a montada (4), sem raspagem.
- Ficar numa finalização pausa a contagem de 3 s (não cancela).
- Decisão do árbitro: mais ataques reais, depois mais iniciativa; empate
  total vai para o azul (a IBJJF não tem empate).
- Joelho na barriga vale 2 no livro, mas o jogo não tem essa posição.
- Saída de área: ver a segunda revisão acima.

## Placar de transmissão (`IbjjfScoreboardHud`)

Embaixo, centralizado: selo do streaming, faixa do evento e a tira inclinada
`[azul] NOME | ADV | PEN | PTS | relógio | PTS | ADV | PEN | NOME [branco]`.
Pontos em caixa branca com número preto, ADV dourado, PEN vermelho. O lutador
criado fica à esquerda (filete azul royal); a estamina fica acima da parte
externa de cada nome (`StaminaHud.place`). A última marcação (`+2 · TAKEDOWN`,
`ADVANTAGE`, `PENALTY`) pisca 2,6 s sobre o lado de quem marcou; ao fim, a faixa
lê o resultado. Marca d'água do streaming no canto superior direito.

## Ranking (`IbjjfRanking`)

`pontos = colocação (9/3/1) × estrelas (Worlds 7, Grand Slam 4, Open 1) ×
temporada (×3, ×2, ×1, depois 0)`. Os pontos são do atleta (trocar de academia
não muda nada). Prêmios no fechamento do mês 12: $20.000 / $6.000 / $3.000.
Os rivais do ranking são fictícios, com uma tabela-semente de protótipo.

Testes: `godot/tests/run_ibjjf_tests.gd`.
