# Regras, atributos, CPU e simulação

Código puro, sem cena nem rig. A arena e o `BoutSim` leem as mesmas regras.

## Regulamentos (`BoutRules.RULESETS`)

Relógio de jogo 4× (`GAME_CLOCK_SCALE`); a contagem de 3 s para pontuar corre em segundos
reais.

- **UFC BJJ** (`ufc_bjj`, `ufc_bjj_title`): 3 × 5 min, três juízes no 10-Point Must
  (`RoundJudging`), placar fechado. Título empatado vai a um round de campeonato.
- **IBJJF** (`IbjjfMatch`, `IbjjfScoring`): `ibjjf_open` e `ibjjf_grand_slam`. 10 min; montada
  e costas 4, passagem 3, queda e raspagem 2; vantagem e punição por falta de progressão
  (`can_stall`: nunca em quem está montado ou nas costas). A cadeia de posições pontua tudo ao
  estabilizar a última.
- **Guarda aberta parada** (operador, 29/12/2026): na guarda aberta de joelhos, se quem está por
  baixo não segura (R2) e quem está por cima não passa nem levanta, só o de cima é punido, com o
  aviso `IbjjfMatch.PASS_CALL` antes. Vale na IBJJF, no Opens e na ADCC; o UFC BJJ não tem punição
  por falta de combatividade. `PositionHold.leaves_guard_open` avisa o placar; o `BoutSim` não usa.
  Levantar na guarda não é passagem (`RouteTags.RESET`).
- **UFC BJJ Opens** (`OpensMatch`): 6 min, pontos positivos e negativos, sem vantagens; a
  final de ouro só acaba por finalização, com prorrogação.
- **ADCC** (`AdccMatch`, `AdccScoring`): primeira metade sem pontos, ou só negativos na
  final; prorrogação e decisão do árbitro. Puxar guarda custa um ponto a partir da segunda
  metade.
- **Academia** (`academy_roll`): placar da IBJJF, 5 min, para os treinos.

Regras que já deram errado:

- **Queda depois do sprawl** (`StuffedShot`): quem teve a entrada defendida e, do controle da cabeça,
  termina por cima leva os pontos da queda, nos três placares e na conta dos juízes. A dívida acaba
  quando alguém sai do controle da cabeça.
- Cair por cima ao defender uma finalização em pé não é queda (`IbjjfMatch._standing_attacker`; a
  ADCC já não pontuava).
- **Raspagem é inverter de dentro da guarda ou da meia.** Virar a montada, o cem quilos ou
  as costas é fuga e não pontua, em nenhum regulamento (`RouteTags`, `AdccScoring.classify`,
  `IbjjfMatch._is_sweep`). No ADCC isso é mais estrito que a regra oficial, por decisão do
  operador.
- **Pontos do ADCC** continuam pendentes enquanto a posição os sustenta
  (`AdccScoring.holds`), e a passagem fica guardada e é paga junto com a montada
  (`pending_banked`). Só o próximo movimento de quem pontua recomeça a contagem.
- **Golpes proibidos na IBJJF** saem das rotas antes de distribuir os comandos, na luta, na
  simulação e na defesa (`IbjjfScoring.prohibited`, `PROHIBITED_MOTIONS`): bate-estaca,
  tesoura de longe e do clinch, projeções altas, e as saídas da guilhotina e do mata-leão em
  pé que terminam em slam.
- Saída de área: `IbjjfAreaExit`, `AdccAreaExit`, `OctagonBoundary`.
- `WeightEdge`: a diferença de peso dá força e jogo por cima ao pesado, e cardio e jogo por
  baixo ao leve. É inferência nossa.

## Atributos e estamina

- `GrapplingAttributes`: 13 notas do CAF. Cada rota tem uma etiqueta (`RouteTags`), que
  escolhe a nota da área, os traits que valem e o que o `BoutStats` conta. Ataque e defesa são
  ponderados por técnica, QI e força, vezes a fração de estamina.
- Janela de bloqueio: abre no quadro 4 e fecha conforme defesa menos ataque.
- `StaminaPool`, `StaminaErosion`: reserva e teto do original (`0x82c79db8`, `0x82c7b748`,
  `0x82c7b668`), com parâmetros de `sys/prtb`.
- `FighterTraits`: nenhum na montagem; o nível I se compra e os outros sobem só com a ação em
  luta oficial; no máximo 5 equipados, com nota mínima. A CPU também tem.

## Builds e tendências

- `CafBuild` (em `godot/arena/`): o jogador escolhe o teto de cada nota, entre o piso e o
  máximo do corpo, pagando de um orçamento com preço que sobe. Ataque e defesa da mesma área
  não se afastam demais. Cinco prontos (`SHAPES`): `wrestler`, `judoka`, `guard_player`,
  `pressure_passer`, `leg_locker`; em português WRESTLER, JUDOCA, GUARDEIRO, PASSADOR,
  SAPATEIRO. Os próprios podem se chamar BIGORNA ou BORRACHA. O archetype é o pronto mais
  parecido (`closest`).
- `Tendencies`: 0 a 100 por etiqueta e por modo, 50 neutro. A base é a do build, e as lutas
  lidas do atleta a movem conforme a confiança. O estilo (`FightStyle`) não mexe nas notas: o
  rival é o build dele no overall dele (`CafBuild.at_overall`).
- A forma veio do MyPLAYER do NBA 2K (`analysis/nba2k_hq/README.md`); nenhum número dela
  entrou.
- **Equilíbrio.** Alvo do operador: cada pronto entre 45% e 55% contra o campo, com
  desvantagem direta permitida (`BAD_MATCHUP`). O passador fica perto da borda no overall 70 e
  o sapateiro no teto. A regressão exige 35% a 65% (`run_traits_tests.gd`) e que nenhum build
  passe de 70% numa amostra fixa (`run_build_tests.gd`). Ajuste redistribuindo pontos dentro
  do estilo.
- **Realismo:** a maioria das lutas por pontos, placar apertado. A última matriz (overall 75) deu
  34% de finalizações, 7 pontos por luta e margem 5, e o operador não quis subir a tendência de
  finalizar.
- Depois de mexer em orçamento, notas, tendências, etiquetas ou duração de clipe, meça de
  novo: `tools/sim_matchups.gd -- 20 75` (matriz), `tools/sim_build_space.sh [lutas]
  [sorteados]` (caça build dominante) e `tools/sim_detail.gd`. A matriz não foi repetida desde
  que inversão fora da guarda deixou de ser raspagem.

## CPU e simulação

- `OpponentBrain` e `OpponentDriver` (em `godot/arena/`) decidem pelo `GamePlan`. Cansada, a
  CPU age menos, pensa mais devagar e bloqueia menos. Ela também segura posição e evita
  repetir a rota que acabou de ser bloqueada. `OpponentDriver.defend_only` é o parceiro do
  treino técnico.
- `BoutSim` decide as outras lutas da chave: mesmas regras, sem janela, sem o segurar posição,
  com relógio próprio (`SIM_CLOCK_SCALE`) e duração dos clipes em `clip_lengths.json`.
- A referência do original são scripts Lua e árvores binárias (`tools/ai_tree.py`).

## Avaliação da luta

- `BoutStats` guarda ações, caminho de posições, tempo de controle e punições.
- `PositionLadder` põe toda posição numa escada de −5 a 5. `PerformanceMeter` julga cada
  mudança pelos degraus e por quem a causou, **nunca pelo nome da rota**: o que o lutador
  entrega não vale para o outro, e ser virado é perder a posição. É a mesma nota que aparece na
  barra e que paga. Só a luta jogada é avaliada.
