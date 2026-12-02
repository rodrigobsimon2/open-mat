# Regras IBJJF No-Gi, ranking e placar (29/11/2026)

Fonte: especificação do operador `regras_ranking_e_hud_ibjjf_no_gi.md` (faixa
preta adulto No-Gi, versão de gameplay, sem absoluto) e o mockup
`ibjjf_broadcast_hud_ranking_mockup.html`.

## Conjuntos de regras (`BoutRules`)

| id | Evento | Transmissão | Faixa do placar |
| --- | --- | --- | --- |
| `ibjjf_open` | IBJJF Open regional | YouTube (`▶ YOUTUBE LIVE`) | `IBJJF RIO NO-GI OPEN \| MAT 08` |
| `ibjjf_grand_slam` | Euros, Brasileiro, Pan, Worlds | FloGrappling (`FLO \| GRAPPLING`) | `IBJJF PAN NO-GI CHAMPIONSHIP \| MAT 08` |

Uma luta de 10 min (`rounds = 1`, sem juízes), `clock_scale = GAME_CLOCK_SCALE` (4×,
2:30 reais; era 2,5× até 01/12/2026), placar aberto, `venue = ibjjf_mat`. `BoutRules.uses_points()` troca o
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
dos dois terços do corpo do livro. A exceção de amarração foi conferida em
01/12/2026 no livro oficial (6.2.1 D e E, abaixo).

**Lacunas:** fuga da área para evitar queda ou raspagem (punição + 2 pontos ao
oponente) não existe; o reinício não mostra a volta ao centro (é um corte);
joelho na barriga continua fora.

## Escolhas minhas (a especificação não dá números)

- Estabilização e falta de combatividade correm em segundos reais, não no
  relógio 4×.
- A punição vai para quem iniciou menos ações na janela de 20 s; empate pune os
  dois (comum em pé). Qualquer mudança de posição ou ataque real reinicia a janela.
- Raspagem só conta saindo de uma guarda; inverter por baixo do side control
  para a montada vale a montada (4), sem raspagem.
- Raspagem que cai direto no 100 kg ou no norte-sul vale só os 2 da raspagem.
  Quem raspa não passou guarda nenhuma. Antes somava a passagem (2 + 3).
  Raspar para a montada continua somando a montada (2 + 4). Leitura do livro
  de regras feita em 01/12/2026, a confirmar pelo operador.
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

## Revisão pelo livro de regras oficial (01/12/2026)

Operador: "revise todas as regras da IBJJF, ADCC e UFC BJJ, acho que tem
muita coisa errada". Fonte: **IBJJF Rules Book v6.1 (junho de 2024)**, o PDF
`2024JUN_IBJJF_Rules_EN.pdf` da página oficial
[ibjjf.com/books-videos](https://ibjjf.com/books-videos). As mudanças de 2027
([ibjjf.com/rule-changes-2027](https://ibjjf.com/rule-changes-2027)) só valem
a partir de 1º/01/2027 e não entraram.

**Já estava certo (conferido no livro):**
- Faixa preta adulto: 10 min.
- Pontos: montada e costas 4, passagem 3, queda / raspagem / joelho na
  barriga 2, com 3 s de estabilização (3.1).
- Pontos cumulativos na progressão (3.4: passagem + montada = 7). Montada ↔
  costas pontuam de novo, por serem posições distintas (4.4).
- Vantagens: quase-ponto e finalização com perigo real (5.1–5.3).
- Escada de punições (7.2.1): 1ª só marcada, 2ª vantagem ao adversário, 3ª
  2 pontos ao adversário, 4ª desclassificação. Faltas graves e falta de
  combatividade somam na mesma escada.
- Falta de combatividade: contagem de 20 s (7.3.1). Ninguém é punido na
  montada ou nas costas (6.2.1 E), nem quem só defende embaixo da montada,
  costas, 100 kg ou norte-sul (6.2.1 D).
- Desempate (2.5–2.6): pontos, vantagens, menos punições, e então o árbitro
  (quem atacou mais e chegou mais perto de pontuar ou finalizar).
- Sem kimono: heel hook e knee reaping liberados para marrom e preta adulto;
  slam é falta gravíssima (desclassifica) para todos.

**Corrigido no código:**

| Regra (artigo) | Antes | Agora |
| --- | --- | --- |
| Costas com triângulo de corpo (4.5, 5.6.5) | 4 pontos | só vantagem: precisa dos dois calcanhares por dentro das coxas; trocar triângulo ↔ ganchos não pontua de novo |
| Queda que deixa o adversário de quatro (4.1.2) | snapdown ou queda para o front headlock valia 2 | só vale quando passa a controlar as costas (turtle por trás, crucifixo, costas), e aí soma os 2 |
| Posição largada de propósito (3.2) | sair da montada para o 100 kg e voltar rendia mais 4 | posição largada pelo próprio lutador não pontua de novo até a progressão recomeçar (nova guarda ou troca de quem está por cima) |
| Finalização do adversário durante a contagem (3.3.2) | a contagem só pausava | a contagem para e vira uma vantagem por posição alcançada |
| Saída de área no chão sem posição estabilizada (1.3.7) | reiniciava na mesma posição | reinicia em pé; a mesma posição só com 3 s estabilizados |
| Fuga de finalização para fora da área (1.3.7, 3.1.1) | nunca interrompia | dentro da faixa de segurança continua; passou dela, reinício em pé e 2 pontos para quem atacava |
| "Lute!" (7.3.1) | aviso aos 12 s | o "Lute!" acompanha a punição; aos 12 s o placar só mostra a contagem de amarração |
| Os dois na 3ª punição por amarração (nota do 7.2.1) | — | reinício em pé |
| Posição "Sallavery" (montada alta / S-mount) | tratada como guarda, o que gerava uma passagem fantasma (3 + 4) ao voltar para a montada | é montada |
| Raspagem que cai no 100 kg | 2 + 3 | 2. O livro define a passagem como superar as pernas de quem está embaixo (4.2), e quem raspa não fez isso; raspar para a montada soma a montada (2 + 4) |

**Não modelado (não existe no jogo ou não há como detectar):**
- joelho na barriga (sem a posição);
- fugir da área para evitar posição inferior (6.2.2 M: punição + 2 pontos);
- puxada de guarda dupla (20 s e punição aos dois, 6.2.1 C);
- puxar guarda sem pegada (6.2.2 A: todas as puxadas do jogo saem do clinch,
  com pegada);
- quem iniciou a fuga de finalização para fora: o jogo dá os 2 pontos ao
  atacante.
