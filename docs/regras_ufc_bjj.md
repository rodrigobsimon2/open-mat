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

O placar mostra os 5:00 oficiais, mas o relógio corre 4× mais rápido
(`BoutRules.GAME_CLOCK_SCALE`, 2,5× até 01/12/2026, quando o operador pediu
"acelere mais o relógio"): um round dura 1:15 real e o intervalo, 15 s. O
operador pediu um ritmo de videogame. O BoutSim (CPU × CPU) segue em 2,5×,
ritmo em que a calibração de realismo foi feita (`BoutSim.SIM_CLOCK_SCALE`). O tempo de controle dos juízes continua em tempo real.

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
- **Intervalo (`REST` / `CHAMPIONSHIP_REST`):** ao fim do round toca a corneta
  original (`0xdbc20dfe` switch `0x451e2ec1`, `799891222.wav`), o juiz aguarda no
  centro do tatame (`Referee.stand_at(Vector2.ZERO)`) e cada lutador vai para o seu
  respectivo corner (`CornerTeam.send_fighters_to_corners`, a `REST_APOTHEM_M = 3,88 m`),
  virado diretamente para a sua equipe na borda do Bowl (`blue_direction` para o Azul e
  `-blue_direction` para o Vermelho) e no loop de pé neutro com braços relaxados
  `JA000_00_A` (170 quadros = 2,83 s, `kind 0..1`), recebendo instruções do treinador
  inclinado na borda (`JA020_00_A`). Durante o descanso, `CornerAdviceHud` exibe no
  estilo broadcast a leitura do round concluído, o resumo estatístico, os pontos fortes
  (`WHAT WENT WELL (POSITIVE)`) e as instruções do corner (`POINTS TO IMPROVE (CORNER
  ADVICE)`). Quando o próximo round começa (`GrapplingArena.start_round`), ambos
  retornam ao centro em guarda em pé (`AA000_00`), aplicam a recuperação parcial de teto
  de estamina entre rounds (`0x82b7de60` → `0x82c7c128` → `0x82c7b668`), o painel de
  leitura do corner se oculta e soa o gongo de início de round (`0xdbc20dfe` switch
  `0x2a8cfd2e`, `560117136.wav`).

## REA

Recorte `judge_probe` (captura `ev_4a25b842…`): `0x82d54bd8` carrega `sys/judl`,
`sys/liki`, `sys/fjud` e `sys/sjud` (static_x) num objeto de juízes (vtable em
`0x8214f50c`).
- `fjud`/`sjud` são tabelas de placar 10-9/10-8 do MMA, como
  `{u16 condição, u16 limiar, u16 10, u16 9}`.
- `judl` é uma lista de juízes com pesos.

Os critérios desses arquivos dependem de golpes, e o código que os consome não foi
localizado. Por isso a pontuação do BJJ segue a página, não esses arquivos.

Recorte `interval_advice_probe` (carrier SHA-256
`723efafeb5407c360a21c03c4fab5030a109aa29656cb668e4d7dae7d3861246`, evidência
`ev_a232cf8a30c9968128e2197f7fadfa339a536ec54fa3abc9da29148b59e73a45`):
- `0x82ed4f28` (`0x82ed60a0`) carrega `game_x.mpc:sys/IAdvTbl` (168 registros de 64 bytes)
  no singleton `0x83574988` (`0x82c36860` / `0x82c36ac8`), enquanto `0x8222b7b8`
  (`0x8222b978`) carrega `DAT/giwy/giwy_interval_advice.bin` e `0x82b4f530` (`0x82b4faf4`)
  registra `DAT/hud/cornermanAd.pac` e `DAT/hud/pmov_intv_ppv.pac`.
- Ao fim do round, `0x82c37368` avalia cada regra (`0x82c5b868`) e divide as linhas
  ativas pelo bit 2 de `registro+0x24` (`flags & 4`):
  - `flags & 4 != 0` (`0x82c368d8`, slot `+0xe`): avaliação positiva (o que funcionou no
    round), ordenada por prioridade decrescente (`registro+0x20` em `0x82c36e30`), com
    fallback `IA174_ALL` (*"Stay patient. Opportunity will come."*);
  - `flags & 4 == 0` (`0x82c368b0`, slot `+0x10`): ponto a melhorar acompanhado da
    instrução detalhada de comando (`IAxxx_A_ALL`), com fallback `IA176_ALL` (*"I don't
    see any bad areas."*).
- `0x82d222c8` monta o painel de intervalo buscando os prefixos `0x67070d07`
  (`"POSITIVE: "`) e `0x67070d04` (`"NEGATIVE: "`) no banco `0x687720ac`
  (`DAT/ytx/EN/generic.ytx`) e as strings `IA000_ALL..IA176_ALL` no banco `0x687720a3`
  (`DAT/ytx/EN/in_game.ytx`).

## Código e testes

- `godot/arena/title_presentation.gd` (`TitlePresentation` / `title_presentation.tscn`, cena
  principal do projeto): abertura, menu principal e *loading screen* no estilo NBA 2K,
  iniciando pela tela de logos das organizações com fundo transparente (`ufc-bjj-logo.png`,
  `adcc-logo.png`, `ibjjf-logo.svg` com o vão do `B` vazado, `one-championship-logo.png`) e
  disclaimer legal de marcas registradas e projeto educacional sem fins lucrativos, seguida
  pelo splash do logo transparente (`open-mat-logo.png`), tela de capa *Open Mat 26*
  (`open-mat-26-presentation-screen.jpg`), menu principal e tela de carregamento broadcast
  (`Phase.LOADING`) com barra de progresso e dicas táticas de controle.
- `godot/arena/bout_intro.gd` (`BoutIntro`): apresentação pré-luta dos lutadores no estilo
  broadcast antes do Round 1 (`RED_CORNER` com câmera no corner vermelho + cartão do lutador,
  `BLUE_CORNER` com câmera no corner azul + cartão do lutador, e `TALE_OF_THE_TAPE` com
  encaração no centro do tatame, gesto inicial `JA400_00_A` do árbitro e painel comparativo
  *Tale of the Tape*).
- `godot/grappling/bout_rules.gd` (`BoutRules`): conjuntos de regras.
- `godot/grappling/round_judging.gd` (`RoundJudging`): critérios, cartões e decisão.
- `godot/arena/bout_director.gd` (`BoutDirector`): relógio, intervalos, estatísticas,
  round de campeonato e fim por decisão (`GrapplingArena.end_by_decision`). O juiz
  anuncia o vencedor (`JA408/JA409`) sem gesto de interrupção.
- `godot/arena/scoreboard_hud.gd`: placar no rodapé.
- `godot/arena/corner_advice_hud.gd` (`CornerAdviceHud`): leitura do corner entre rounds
  no estilo do HUD broadcast.
- `godot/arena/pause_menu.gd` (`PauseMenu`), aberto pelo **Start** (ação `pause_menu`):
  - Resume;
  - Restart (`restart_bout`);
  - Moves: lista de golpes da posição atual (`ArenaStatusText.moves`);
  - Quit to Main Menu (`quit_to_main_menu`, retorna direto para o `MAIN_MENU` do
    `TitlePresentation`).

  O texto de comandos que ficava na tela (`HudLabel`) foi removido.
- Testes: `godot/tests/run_rules_tests.gd`.

## Idioma da interface

Todo o texto do jogo está em inglês (27/11/2026, pedido do operador): menu, placar,
mensagens, HUD de finalização, nomes das posições e rótulos dos golpes
(`grappling_routes.gd`). A documentação continua em português.

## Revisão das regras (01/12/2026)

Reconferido na página oficial [UFC BJJ Rules and Scoring](https://www.ufc.com.br/news/ufc-bjj-rules-and-scoring)
(23/06/2025).

**Bate com a página:** 3 rounds de 5 min com 1 min de descanso; round de
campeonato de 3 min (2 min de descanso) só em empate de disputa de cinturão,
julgado só por ele; 10-Point Must (10-9 / 10-8 / 10-7) e os três critérios na
ordem.

**Corrigido:**
- **Passagem:** só conta quem sai da guarda do adversário para fora dela.
  Antes, qualquer movimento por cima contava como passagem, até descer da
  montada para o 100 kg.
- **Montada e costas** passam a contar como ação ofensiva ("progression
  towards bout ending techniques"), como queda, passagem e raspagem.
- **Tempo de controle:** só conta por cima fora da guarda (100 kg, norte-sul,
  montada, costas, turtle, front headlock), ou quem ataca a finalização.
  Ficar dentro da guarda do adversário não é "controlar a posição e o ritmo".
- **Puxada de guarda ilegal** ("pulling of the guard position that does not
  result in immediate initiation of action"): quem puxa tem 4 s reais para
  iniciar uma ação. A primeira vez é advertência; as seguintes tiram 1 ponto
  daquele round em todos os cartões. A página deixa advertências e pontos
  negativos a critério do árbitro, então os valores são escolha minha
  (`BoutDirector.PULL_ACTION_SECONDS`, `FighterRound.deductions`).

**A página não diz** (continua como estava): empate em luta sem cinturão
(fica empate), legalidade de heel hook, regras de amarração e de saída de
área. O slam é ilegal, menos para escapar de finalização encaixada; não há
rota de slam no catálogo do tatame aberto.
