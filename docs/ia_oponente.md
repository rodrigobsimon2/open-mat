# IA do oponente (vermelho) — fontes originais e adaptação

O alvo é o mesmo `default.xex` (SHA-256 `39fb34cb…d8e8`). A IA do jogo
original fica em dois pacotes do disco, com o mesmo índice de `wtbp`
(`tools/waza_table.py`, `read_index`):

| Arquivo | ISO (offset / bytes) | SHA-256 |
|---|---|---|
| `DAT/ai/ai_script.pac` | 3.911.571.456 / 591.504 | `2e2b436c…39c4` |
| `DAT/ai/ai.pac` | 3.912.163.328 / 1.482.240 | `2efe5cae…f016` |

Os arquivos ficam em `extracted/DAT/ai/`, e os itens desempacotados em
`extracted/ai/`.

## Observações

- **Scripts em texto puro.** `ai_script.pac` contém 11 scripts num dialeto de
  Lua com chaves: `0`–`4`, `C1_BJJ`, `G1`, `GrdAction`, `MG`, `P1` e
  `StAction`.
  - Os scripts compartilham cerca de 1.060 linhas de funções: `DifficultyWait`,
    `WaitAttack`, `ReactSway`, `TRB_Ctr`, `TRR_Ctr`, `StandardSubmittion`,
    `Ground_Keep`, `OneMore_TR`, `GrappleBrockCHK` etc.
  - Cada script tem também o seu próprio `Action_<nome>`.
- **Laço de decisão.** Cada `Action_*` chama, nesta ordem:
  1. `AI.InsAction2`, que avalia a árvore;
  2. `AI.RouletteAction`, que sorteia;
  3. `AI.IsAction`, que devolve o índice do nó escolhido;
  4. um ramo `IsActionNo==N` que emite `Player.Act(id, …)`.

  O `GrdAction.lua` tem 1.305 ramos, um por nó de `GrdAction.bin`.
- **Ligações nativas** (tabela de nome e função perto de `0x821513e8`):
  - `RouletteAction` → `0x82d97ba0` → `0x82d93768` / `0x82d93878` / `0x82d938f0`;
  - `IsAction` → `0x82d95610`;
  - `InsAction2` → `0x82d9a858` → `0x82d9a6d0`.
- **Recorte REA Xenon** `analysis/motion_assets/ai_tree_probe` (evidência
  `ev_2c9378d0…950c`):
  - `0x82d9a6d0` habilita um nó só se `(1 << (5 − nível)) & máscara ≠ 0`.
    O nível vem de `lutador+0x3bf8`; no Lua, `Player.GetSt(324)`, de 0 a 4.
  - `0x82d938f0` soma quatro componentes de peso por candidato, escala pela
    tabela aleatória (×0,01) e sorteia proporcionalmente.
- **Formato da árvore** (`tools/ai_tree.py`):
  - nós de 48 bytes, no formato `{caminho[32] "50000_1_1_3", peso u16,
    máscara u16}`;
  - condições de 40 bytes em `_If.bin`, ligadas ao nó por `u16` em `+32`.
    Os operandos ficam crus.
  - Relatório: `analysis/ai/grd_action_tree.json`.
- **Repertório por nível.** Das 764 folhas com peso, ficam habilitadas:

  | Nível | 0 | 1 | 2 | 3 | 4 | 5 |
  |---|---|---|---|---|---|---|
  | Folhas | 150 | 266 | 489 | 673 | 647 | 756 |

  Pesos comuns: 50, 75, 100, 200 e 500. Máscaras comuns: `0x0f`, `0x07` e
  `0x1f`.

## Regras usadas no protótipo (`OpponentBrain`)

| Regra | Origem | Protótipo |
|---|---|---|
| Espera antes de agir | `WaitAttack` (`Random(60)`, zerado se ≤ nível×20) + `DifficultyWait` (+30/+12/0) | `think_frames()`, mínimo de 12 quadros (adaptação) |
| Reação à transição | `ReactSway(4)` + `Sway_Waiting` (5 − nível) | `reaction_frames()` |
| Bloqueio de transição | `TRB_Ctr`: disputa `Random(2d−a) ≥ Random(2a−d)`, 100% ou 80% da taxa, ×1,2/×1,5 se rápido | `block_chance()` × fôlego × fator da diferença entre defesa e ataque (adaptação) |
| Contra-ataque | `TRR_Ctr`: bônus d²/250+10, 30% (40% no nível 4) do sweep | `reversal_chance()`; no protótipo vira ação imediata após o bloqueio |
| Finalização | `submit_cons = Param(25) + St(370) − alvo.St(369)`; alvo < 30 de fôlego | `submission_weight()`, dobra com o alvo abaixo de 30% |
| Roleta | `0x82d938f0` | `choose_slot()` com `rand_weighted` |
| Repertório | máscara × nível | `LEVEL_REPERTOIRE`, subconjunto estável por técnica |
| Em pé | `C1_BJJ`: distância `Random(20)+100` cm, `Act 210/211` por 30–120 quadros | `standing_plan()`: pressionar ou circular |

## Integração no jogo

- **O vermelho usa as mesmas rotas que você.** Ele usa as rotas da trilha
  oposta (`routes_for_red`). Em pé (`NEUTRAL`), que é simétrico, usa os
  golpes da trilha A.
- **Custos e alcance iguais.** Paga a mesma estamina e respeita o mesmo
  alcance.
- **Defesa do jogador.** O R2 do jogador defende **só** as transições do
  vermelho. Quando é você quem transiciona, a CPU decide uma vez por
  transição, depois do tempo de reação.
- **Finalização do vermelho.** O jogador defende pelo RS, no minigame com
  papéis trocados. O botão de saída não solta a chave dele. Se você escapa
  no minigame, a saída roda pela rota de soltura do vermelho.
- **Correção no sprawl.** O sprawl agora deixa por cima quem defendeu a
  queda: `MC101` trilha A. Antes, quem atacou ficava por cima.
- **Opções exportadas na arena:** `opponent_level` (0–4, padrão 2) e
  `opponent_ai`.

## Lacunas

- Semântica dos operandos das condições (`_If.bin`) e dos índices de
  `GetSt`. O protótipo não avalia a árvore original: usa as fórmulas do Lua
  sobre as rotas jogáveis.
- Ligação dos IDs de `Player.Act` aos comandos de `wazatbl`.
- Arquivos `tactics.dat`, `Position*.bin`, `SignetureTbl.bin` e `difficulty.dat`.
- A validação visual e de sensação de luta é do operador.

## Cansaço (27/11/2026)

O operador relatou que a IA fazia tudo mesmo sem energia. Detalhes em
[estamina_rounds.md](estamina_rounds.md#ia-cansada-opponentbrainopponentdriver):

- `OpponentBrain.act_chance`: descansa em vez de agir quando a razão está baixa;
- `think_frames(razão)`: pensa até 3× mais devagar;
- a chance de bloqueio vai a 5% com a barra vazia;
- em contato, a recuperação cai para 30%.

## Dificuldade (30/11/2026)

Operador: passagens fáceis; a IA "não estabiliza numa posição boa, não para de
se mexer e gasta toda energia".

- **Bloqueio de transições:** saiu a escala por nível `[.30 .50 .70 .85 1]`, que
  não existe no `TRB_Ctr` original (só o bônus de reação rápida ×1,5/×2 no nível
  ≥ 3). A taxa de bloqueio do Open Mat também leva em conta a diferença entre
  as notas posicionais. [Balanceamento dos atributos](atributos_grappling.md).
- **Segurar posição (adaptação):** por cima de 100 kg, norte-sul, turtle,
  montada ou costas, o vermelho só finaliza ou avança para posição melhor
  (ordem pelos pontos IBJJF); sem isso, segura e recupera fôlego
  (`OpponentBrain.dominant_routes`). As condições da árvore `GrdAction` que
  decidem isso no original não estão decodificadas.
- **Minigame:** ver [finalizacoes.md](finalizacoes.md#matemática-original-do-minigame-30112026).
