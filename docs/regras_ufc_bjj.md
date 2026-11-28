# Regras de luta: UFC BJJ, rounds e juízes (27/11/2026)

Fonte: "UFC BJJ Rules and Scoring", ufc.com.br (23/06/2025). Cada federação ou
evento de jiu-jitsu tem regras próprias, por isso o formato vem de um conjunto de
regras escolhido por id (`GrapplingArena.ruleset`, `BoutRules.RULESETS`). Só o
UFC BJJ está implementado.

## O que a página define (implementado)

- **Rounds:** 3 de 5 min, com 1 min de descanso depois de cada round, menos o último.
- **Pontuação:** cada round é julgado por 3 juízes no sistema 10-Point Must:
  - 10-9 para vitória por margem pequena;
  - 10-8 quando o atleta é dominante de forma esmagadora;
  - 10-7 quando o domínio é completo, incluindo técnicas que quase encerram a luta.
- **Critérios, em ordem:**
  1. finalizações efetivas que exigem defesa real;
  2. iniciativa de ação (quedas, passagens de guarda, raspagens);
  3. tempo de controle.
- **Disputa de cinturão** (`ufc_bjj_title`): se os 3 rounds terminarem empatados, há
  2 min de descanso e um round de campeonato de 3 min. Os juízes decidem só por esse
  round, e uma finalização nele encerra a luta na hora.
- **Placar fechado:** os cartões dos juízes não aparecem durante a luta. A página não
  trata disso; segue o uso do 10-Point Must e foi indicado pelo operador. O placar
  mostra só round e relógio (e o relógio do intervalo); os totais aparecem com a decisão.
  Para outras federações há a opção `open_scoring`.

## Relógio de jogo (27/11/2026)

O placar mostra os 5:00 oficiais, mas o relógio corre 2,5× mais rápido
(`BoutRules.clock_scale`): um round dura 2 min reais e o intervalo, 24 s. O operador
pediu um ritmo de videogame. O tempo de controle dos juízes continua em tempo real.

## O que é escolha minha (a página não dá números)

- **Leitura dos critérios:**
  - entrar num estado `SUBMIT_` conta como tentativa de finalização; vale mais quanto
    mais o medidor da disputa avançou (≥ 20% = exigiu defesa real; ≥ 75% = quase
    terminou a luta);
  - de pé para o chão com quem iniciou por cima é queda (puxar guarda não conta);
  - de baixo para cima é raspagem;
  - de cima para outra posição por cima é passagem;
  - quem está por cima, ou quem ataca na finalização, acumula tempo de controle.
- **Margens:** a diferença que decide cada critério, os limiares de 10-8 e 10-7, e
  pequenas diferenças entre os 3 juízes, para que haja decisões divididas.
- **10-10 num round sem nada que separe os lutadores:** adaptação, porque a página
  exige 10 para o vencedor.
- **Tipos de decisão:** unânime (3-0), dividida (2-1), majoritária (2 votos e um
  cartão empatado) ou empate. A página cita só dividida e unânime.
- **Intervalo:** os lutadores voltam ao centro em pé e ficam parados. A estamina não é
  restaurada; ela se recupera normalmente durante o descanso.

## REA

Recorte `judge_probe` (captura `ev_4a25b842…`): `0x82d54bd8` carrega `sys/judl`,
`sys/liki`, `sys/fjud` e `sys/sjud` (static_x) num objeto de juízes (vtable em
`0x8214f50c`).
- `fjud`/`sjud` são tabelas de placar 10-9/10-8 do MMA, como
  `{u16 condição, u16 limiar, u16 10, u16 9}`.
- `judl` é uma lista de juízes com pesos.

Os critérios desses arquivos dependem de golpes, e o código que os consome não foi
localizado. Por isso a pontuação do BJJ segue a página, não esses arquivos.

## Código e testes

- `godot/grappling/bout_rules.gd` (`BoutRules`): conjuntos de regras.
- `godot/grappling/round_judging.gd` (`RoundJudging`): critérios, cartões e decisão.
- `godot/arena/bout_director.gd` (`BoutDirector`): relógio, intervalos, estatísticas,
  round de campeonato e fim por decisão (`GrapplingArena.end_by_decision`). O juiz
  anuncia o vencedor (`JA408/JA409`) sem gesto de interrupção.
- `godot/arena/scoreboard_hud.gd`: placar no topo.
- `godot/arena/pause_menu.gd` (`PauseMenu`), aberto pelo **Start** (ação `pause_menu`):
  - Resume;
  - Restart (`restart_bout`);
  - Moves: lista de golpes da posição atual (`ArenaStatusText.moves`).

  O texto de comandos que ficava na tela (`HudLabel`) foi removido.
- Testes: `godot/tests/run_rules_tests.gd`.

## Idioma da interface

Todo o texto do jogo está em inglês (27/11/2026, pedido do operador): menu, placar,
mensagens, HUD de finalização, nomes das posições e rótulos dos golpes
(`grappling_routes.gd`). A documentação continua em português.
