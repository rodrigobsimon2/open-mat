# Comandos originais: posição + papel + direção do RS → técnica (24/11/2026)

Decisão do operador (24/11/2026): grogue/caído (`*ROCKED*`, `DOWN`) sai do
escopo (não há golpes); a grade (`*_CAGE`) não existe no jogo-alvo (tatame
quadrado, ringue do Pride, bowl estilo UFC BJJ) e fica para estudo. O resto
do grafo original é implementado.

## Evidências

**Dados (observação):**
- `wazatbl000` (`waza_tables.json`): linha `{chave[8], campo_b[8], campo_c[6]}`.
  `chave[:4]` = código `posTbl` + papel (4º caractere `0` = A/por cima,
  `1` = B/por baixo); `chave[4:6]` = ação (`T*`/`U*` transições, `S*`
  finalização, `E*` saída, `V*` clinch). Os 86 códigos mapeiam 1:1 para
  estados (ex.: `J050`/`J051` = `GROUND_SIDECTRL` A/B, `C051` = guarda aberta
  por baixo).
- `campo_b[:6]` = ID de técnica; `????????` é preenchido por lutador a partir
  de `static_x:sys/tmlist` (1.693 registros `{u32 id, u32 nível, char[8]
  técnica, char[8] ação}`). Escolha: ID da tabela-base; senão o ID mais
  frequente no `tmlist` (alternativas guardadas em `alternatives`).
- ID → registro `wdat`: cada dígito base 36 vira um nibble hex (`J05400` →
  `1305400`, conforme `0x82ef1268`) → motion (`HG200`).
- `campo_c` = `{condição, camada, código[2], extra[2]}`. Condição `0` =
  sempre. Desde 05/12/2026 entram também `K` (lado/simetria) e `N`..`R`
  (base/lado no clinch), com o campo `condition`; ficam de fora a grade
  (`F`..`I`) e o rocked (`L`, `M`, `S`) — evidências em
  `docs/movimentos_faltantes_rea.md` 2.1. A linha `0` vence a condicional no
  mesmo comando, e a condicional que repete o clipe de uma linha `0` é
  descartada. O protótipo ainda não avalia a condição. Camada `1` = L1 (+10), `2` = L2 (+20). Códigos usados por
  `T`/`U`: `01`, `05`, `06`, `08`; `E` = `90` (L3).
- Tabela do controle em `0x821504e8` (147 × `{cmd, máscara, gatilho}`, lida
  da imagem): gatilho `0x10+k` (direção `k` do RS) → `1001, 1005, 1004, 1006,
  1002, 1008, 1003, 1007`; máscaras L1 `+10`, L2 `+20`, R1 `+30`, R2 `+40`,
  L1+L2 `+50`; R3 = `1000`, L3 = `2000`.

**REA/Ghidra (Xenon, recorte `analysis/motion_assets/rs_direction_probe`,
carrier `1fce91ec…`):** `0x82bc3f20` quantiza 4 direções com
`((ângulo + π/4) · 2/π) & 3` (o chamador `0x82d83358` dobra o índice para a
escala de 8). `0x82bc3fb0` (8 direções) não foi decompilado neste recorte.

**Inferência:** o ângulo é medido a partir de +Y do stick (cima no XInput),
em sentido horário: só assim a direção 2 = `1004` = direita e 6 = `1003` =
esquerda, como nos rótulos já registrados. Logo `T0` = RS ↑, `U0` = ↗,
`T2` = ↙, `U2` = ↘; com L1 a camada maior. Validação pelo operador.

## Pipeline

1. `python3 -m tools.original_commands` → `godot/assets/original_commands.json`
   (385 comandos desde 05/12/2026, 14 deles `K`; estados novos com idle `XY000`, finalizações novas com
   `L?000`/`L?020`, solturas `L?040` no L3 e trocas `L?060`). O campo `blue`
   vem de `wdat` → `wdms` para as classes de chão 606/607.
2. `python3 -m tools.export_paired_motion_library original_graph` → 556 clipes.
3. `godot --headless --path godot -s tools/measure_original_routes.gd` →
   `godot/assets/original_routes.json`. Para cada clipe, por ajuste rígido de
   giro vertical (8 ossos × 2), mede o encaixe no início e resolve a trilha
   quando `blue` está ausente. Mede também a trilha e o lado no fim (vs. idle
   de destino, direto ou espelhado). Medianas: início 0,105 m (fase do idle; a mistura cobre), fim
   0,009 m. Conferido contra medições manuais anteriores (`HB260` A→A,
   `HA264` A→B, `HG200` A→A).
4. `OriginalRoutes` (`godot/arena/original_routes.gd`): rotas curadas têm
   prioridade; as originais preenchem as direções do RS (`cmd1001`…), botões
   L1+face livres e o L3. O flick usa 8 direções como o original.

## Espelhamento em tempo de execução (24/11/2026)

Relato do operador: a Sallaverry, entrando pelo cem-quilos espelhado,
"muda pro outro lado". Causa: o lado era descartado fora de turtle/front
headlock/cem-quilos, e só alguns clipes tinham versão espelhada pré-gerada.
Medido: corte de 0,50 m na pélvis.

- `MirrorBaker` (`godot/arena/mirror_baker.gd`) gera `mirror/<clipe>` na
  primeira vez que é pedido, para qualquer clipe, com a mesma reflexão
  anatômica quadro a quadro de `build_turtle_side_library.gd`, num rig
  auxiliar oculto (a pose visível não é tocada). Custo medido: ≈ 25 ms por
  segundo de animação (`HJ000`, 6,3 s: 150 ms) — uma vez por clipe.
- O lado agora persiste em todas as posições de chão/clinch/finalização;
  só `NEUTRAL` (footwork canônico) volta ao padrão. O lado de cada rota é
  relativo (`side`/`side_rel` multiplicam), inclusive a saída das costas
  `HM200/HM201`.
- Resultado: as 25 rotas antes retidas por terminarem espelhadas entram no
  jogo; as trocas de pegada de clinch curadas (`CB501`, `CE501`) deixam de
  saltar ≈ 0,31 m.

## Variantes de clipe e idle de clinch (24/11/2026)

As 24 rotas retidas por "terminar em outra variante de idle" eram dois erros
da ferramenta, não variantes de pose:
- **Variante do clipe:** o nome de motion do `wdat` tem 5 caracteres; a
  variante (`HA222_01`, `HB224_01`, `CH511_01`…) vem do catálogo, cuja
  `technique_key` é exatamente a chave do `wdat` (`c05c05` → `HA222_01`).
  A ferramenta usava sempre `_00`, outra animação.
- **Idle de clinch:** posições de clinch usam `XX010` (como `CB010`,
  `CD010`); a ferramenta escolhia `CH000` para o clinch pelas costas.
  Com `CH010`, `CD502` (dupla esgrima → costas) encaixa a 0,015 m.

Resultado: 253 de 255 rotas jogáveis.

## Condições `K` e `N`..`R` (05/12/2026)

`python3 -m tools.original_commands` passou de 255 para 271 comandos: 16
finalizações `K` (kneebar, toe hold e Achilles por cima, gogoplata da
montada, Peruvian necktie, katagatame do 100 kg, armbars das costas, do
norte-sul, da meia-guarda e da guarda aberta por baixo). `N`..`R` não resolvem
técnica sem grade no catálogo e não geram comando. Medidas: 257 rotas de 271
(antes 255 de 255); entram `HJ251_00` (armbar da montada) e `HA262_00`
(armbar por baixo da guarda aberta). As outras 14 esperam a exportação dos
clipes `L?*` da Fase 2.

## Catálogo, escapes e segunda página (05/12/2026)

- `catalog_commands()` importa as arestas `wdat` do catálogo que nenhuma
  linha do `wazatbl` cobre:
  - tipo `S` quando vão para `SUBMIT_`; senão `T`, com cmd sintético 1100+;
  - papel por `catalog_role` (famílias `H`) ou medido (`?`);
  - de fora: entradas de `NEUTRAL`, saídas de `SUBMIT_` e contra-quedas de
    clinch com `inverts_role`.
- `submission_exits()` emite, para cada finalização:
  - `R` (soltura `L?040`);
  - `C` (troca `L?060`);
  - `D` (escape do defensor `L?031`/`030`/`032`/`070`/`072`, papel `B`, cmd
    3000+).

  `D` não vira botão: `OriginalRoutes.counter()` o toca quando o defensor
  vence a disputa (`0x82e32af8`).
- Totais:
  - 385 comandos (14 `K`);
  - 556 clipes em `original_graph`;
  - 385 rotas, 355 jogáveis.
- `SUB_SLOTS` tem 8 slots: L1 + face e L1 + L2 + face.
- Bloqueio e reversão:
  - `python3 -m tools.export_paired_motion_library transition_defense`
    exporta `X_01`/`X_02` das transições jogáveis;
  - `godot/tools/measure_transition_defense.gd` mede onde terminam;
  - resultado em `godot/assets/transition_defense.json`.

## Retida

- `HA224_00` (por baixo na guarda aberta → levantar, papel B): termina a
  0,41 m do idle em pé `AA000` (distância/postura diferentes).

## Decodificador: canal YANM `0x0004` (T-pose do flying armbar)

Relato do operador: após o flying armbar os dois ficam em T-pose e o
minigame fica inutilizável. Causa: `LH000` (segurar o armlock da guarda) usa
o canal de rotação `0x0004`, que nosso decodificador ignorava; o GLB ficou
com a pose de repouso na maioria dos ossos. REA/Ghidra (Xenon):
`0x822458f8` despacha os canais; `0x822455d8` amostra chaves de 20 B
`{s16 Δquadro, s16 rx, ry, rz, 12 B tangentes}`; `0x8223ee48` converte com
`s16 × π/32768` e a mesma ordem ZYX (`0x827a46c8`). Recortes
`analysis/motion_assets/yanm_flag4_probe`, `yanm_quat18_probe`,
`yanm_dispatch_probe`. Afeta 43 de 9.045 folhas; das que usamos, `LH000` e
`GC000` (crucifixo). `LH000` agora vem de `guard_attacks.res` e as
bibliotecas substituem cópias antigas do GLB. Encaixe `CB800` → `LH000`:
0,742 m → 0,007 m. Ainda não decodificados (nenhum clipe usado):
canal `0x2000` e flag `0x20` (descritores largos).

## Testes

- `tests/test_original_commands.py` (7).
- `godot/tests/run_original_routes_tests.gd`: 8 direções e modificadores,
  prioridade das curadas, idles/tapouts das posições novas, HUD, e **cada
  rota** disparada no estado/papel dela: chega ao destino, trilha medida,
  emenda < 0,25 m (226 emendas, inclusive espelhadas). Retidas não aparecem. Mutação conferida:
  inverter a trilha final derruba 366 verificações.
