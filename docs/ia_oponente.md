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

## IA por archetype e simulação sem janela (01/12/2026)

Operador: "vamos focar em simular real mesmo, levando em conta os archetypes,
desenvolver a IA de combate". Etiquetas dos golpes e traits em
[traits.md](traits.md).

### O que a IA passou a fazer

- **Plano de luta** (`godot/grappling/game_plan.gd`): um peso por etiqueta
  multiplica a roleta (`OpponentBrain._situation`).
  - Wrestler: queda ×3, costas ×1,8, nunca puxa guarda, levanta da guarda
    para derrubar de novo (`reset` ×1,6).
  - Guard player: puxar ×3, raspar ×2,4, trocar finalização ×2.
  - Pressure passer: passar ×2,6, avançar ×2.
  - Leg locker: pernas ×3, entrada direta ×2,5.
  - Judoka e clinch: pegada e queda do clinch.

  O ritmo também muda por estilo (`PACE`: o wrestler pensa 15% mais rápido).
  Uma etiqueta com peso ≥ 1,5 está sempre no repertório
  (`known_slots`); antes o repertório era um sorteio por hash. Traits
  equipados empurram a etiqueta deles (+50% no ouro).
- **Leitura da luta** (`OpponentBrain.BoutView`, preenchida por
  `OpponentDriver.view` e `BoutSim._view`):
  - por cima com pontos pendentes, **espera os 3 s** para garantir os pontos
    (`should_hold`);
  - **ganhando no fim** (último quarto), segura a posição até a metade do
    relógio de amarração, guarda mais fôlego e evita entradas arriscadas;
  - **perdendo no fim**, arrisca: finalizações, raspagens e costas ×2, e
    gasta o tanque inteiro;
  - **por baixo de posição ruim** (montada, costas, 100 kg, turtle, front
    headlock), escapar, recuperar guarda e raspar pesam ×2,5;
  - **adaptação:** cada golpe que o adversário parou (ou finalização de que
    escapou) além dos que deram certo multiplica o peso dele por 0,75, até
    0,3. Depois de três sprawls, o wrestler muda o plano.
- **Defesa por etiqueta:** bloqueio e contra-ataque usam as notas da área do
  golpe. O contra-ataque usa o ataque de resposta do defensor: raspagem depois
  de parar uma passagem, queda depois de parar um shot.
- **Reserva de fôlego** (`OpponentBrain.reserve` / `act_chance`): a IA não
  inicia golpes abaixo de 35% (45% ganhando no fim; 8% perdendo no fim). Assim
  ela sempre consegue bloquear. Responde à queixa de 30/11 ("gasta toda
  energia").
- **Bloqueio cansado:** a chance só cai abaixo de 35% de fôlego
  (`TIRED_BLOCK_FULL`). A escala linear antiga cortava pela metade os
  bloqueios com meio tanque.
- **Tempo de leitura** (`OpponentBrain.read_pace` = 14): no nível 3+ o
  original pensava de novo a cada 12 quadros (0,2 s). Agora soma um tempo de
  leitura fixo, igual em todos os níveis: ~2,8 s reais entre decisões, cerca
  de 7 s do relógio IBJJF (2,5×). É o ritmo em que as lutas terminam com
  placar apertado, como no profissional. É uma mudança grande de sensação na
  luta jogada: a IA ataca bem menos vezes e escolhe a hora. Se ficar passiva
  demais, é o primeiro número a ajustar. As defesas da IA continuam
  instantâneas.
- **Não entrega posição:** por baixo, a IA não "foge" para uma rota que
  termina com as costas tomadas ou ainda por baixo da montada
  (`destination_factor`, peso 0,05). Essas viradas davam 4 pontos ao
  adversário e eram a maior fonte de pontos do simulador.
- **Finalizações:** entrar numa finalização pesa 45% do `StandardSubmittion`
  original (`SUBMISSION_SHARE`). O original de MMA tentava finalizar em quase
  metade das ações no chão. O peso continua dobrando com o adversário cansado.

### BoutSim (`godot/grappling/bout_sim.gd`)

Luta IA × IA sem janela, com as mesmas regras da arena: rotas, etiquetas,
notas, traits, estamina, janela de defesa, cérebro, minigame e placar IBJJF.
Faltam corpos, câmera e movimentação em pé (após cada reset há 1,5 s para
encurtar a distância). Cada golpe dura o tamanho do seu clipe
(`assets/clip_lengths.json`, gerado por `tools/dump_clip_lengths.gd`). Uma
luta de 10 min (IBJJF, relógio 2,5×) leva ~0,15 s.

Diferenças em relação à IA contra o jogador (calibração):

- **Minigame:** duas IAs perfeitas nunca se encontram, porque a barra de
  defesa é mais rápida. Cada stick erra o ângulo por um passeio aleatório
  suave (`aim_noise` = 8°/quadro). O erro diminui com o **Fight IQ** e cresce
  30% sem fôlego. O atacante antecipa o movimento da barra.
  - Até 01/12 o erro dependia da nota de finalização, que já age no próprio
    minigame: a diferença de nota contava duas vezes, e o especialista
    finalizava quase toda tentativa.
- **Bloqueio:** `block_scale` = 1,0, a chance da própria IA.

Ferramentas:
- `godot --headless --path godot -s tools/sim_matchups.gd -- 12 70`: matriz
  de confrontos, finais, de onde vêm os pontos, margem e taxas de sucesso;
- `tools/sim_detail.gd -- judoka guard_player 16`: um confronto em detalhe.

### Equilíbrio entre archetypes (01/12/2026)

Operador: "temos que fechar esse equilíbrio entre os archetypes" e "muitas
lutas a nível pro terminam em pontos mesmo, finalizações acontecem em menos
quantidades, e os placares são apertados também".

**O que estava errado:**

1. **Notas pesadas igualmente, usadas desigualmente.** A tabela iguala a soma
   das 13 notas, mas a luta usa as áreas em proporções muito diferentes. Por
   luta (as duas equipes juntas): por baixo × defesa por cima ~31 trocas,
   finalização ~12 tentativas, por cima ~14, quedas ~1,3, clinch ~3. Quem
   punha pontos em clinch e queda (clinch fighter, judoka) era ~8 pontos mais
   fraco na conta ponderada pelo uso.
2. **Diferença de finalização contada duas vezes** (acima).
3. **Fugas que entregavam posição** (acima).
4. **Regra:** a raspagem que caía no 100 kg somava passagem (2 + 3). Ver
   [regras_ibjjf.md](regras_ibjjf.md).
5. **Volume de ações e dificuldade igual para tudo:** placares de ~19 pontos
   e margem de ~10.

**O que mudou:**

- **Dificuldade por ação** (`RouteTags.TAG_DIFFICULTY`, em pontos de nota no
  ataque): passar −7, montar / avançar −12, pegar as costas −6, queda −1,
  raspagem +3 (ajustado depois do pedido de "aumentar só um pouco a
  quantidade de pontos": 4,4 → 5,3 por luta).
- **Posição por baixo** (`BOTTOM_EDGE`): costas −10, montada −8, 100 kg e
  turtle −5, front headlock −4.
- **Ritmo:** tempo de leitura 14.
- **Tabela de archetypes redistribuída** ([criar_lutador.md](criar_lutador.md)):
  cada estilo mantém a especialidade como nota mais alta, mas as notas de
  pouco uso que não são a especialidade cederam pontos às de muito uso.
  Wrestler, clinch fighter e judoka ganharam defesa por cima (controle,
  imobilização) e defesa de finalização; o judoka ganhou ataque de
  finalização (juji-gatame, estrangulamentos).

**Resultado** (360 lutas, overall 70, linha vence coluna). Depois do
fechamento, o operador pediu cerca de **45% de finalizações**: `aim_noise`
6 → 8, e o leg locker cedeu 2 pontos por baixo e 2 na defesa de finalização.

| | wrestler | clinch | judoka | guard | pressure | leg | TOTAL |
| --- | --- | --- | --- | --- | --- | --- | --- |
| wrestler | - | 42% | 67% | 25% | 46% | 58% | 48% |
| clinch | 58% | - | 42% | 42% | 38% | 67% | 49% |
| judoka | 33% | 58% | - | 50% | 58% | 67% | 53% |
| guard player | 75% | 58% | 50% | - | 75% | 29% | 58% |
| pressure passer | 54% | 63% | 42% | 25% | - | 46% | 46% |
| leg locker | 42% | 33% | 33% | 71% | 54% | - | 47% |

- **Totais:** 46–58%. Cada estilo tem confrontos bons e ruins.
- **Finais:** 48% por pontos, 47% por finalização, o resto por vantagem,
  árbitro ou punição. Com 7,8–7,9 a amostra deu 40–41%: nessa faixa o
  resultado oscila uns ±4 pontos com as sementes, e 8 fica perto de 45% em
  média.
- **Placar** de quem não é finalizado: ~4,3 pontos por luta, margem mediana
  de 5, 26% por 2 pontos ou menos, 8% sem pontos.
- **De onde vêm os pontos (por luta):** montada 1,3, costas 1,3, passagem
  0,8, queda 0,6, raspagem 0,2.
- **Taxa de sucesso por tentativa:** pegada ~31%, queda ~24%, costas ~15%,
  avanço ~16%, recuperação de guarda ~10%, raspagem ~8%, passagem ~7%.
- **Regressão:** `run_traits_tests.gd` exige que todo estilo vença o campo
  entre 35% e 65%, de 30% a 60% de finalizações e menos de 9 pontos por luta.

**Lacunas:**

- A IA contra o jogador não recebeu o erro de mira do minigame: continua
  lendo o stick do jogador com o atraso do Fight IQ.
- As taxas de raspagem e passagem estão baixas por tentativa: o placar
  apertado vem disso e da IA paciente. Se as lutas parecerem travadas no
  controle, os números a mexer são `TAG_DIFFICULTY` e `read_pace`.


### Mais pontos e revisão das regras (01/12/2026)

- **Correções de regra** ([regras_ibjjf.md](regras_ibjjf.md)): o triângulo de
  corpo, a queda para o front headlock e as posições largadas e retomadas
  deixaram de pontuar. Com isso o placar caiu para 4,4 pontos por luta.
- **Dificuldade suavizada** para subir os pontos: passar −7, avançar −12,
  costas −6, queda −1, raspagem +3.
- **Resultado** (360 lutas): 5,3 pontos por luta (montada 1,7, costas 1,4,
  passagem 0,8, passagem + montada 0,5, queda 0,7, raspagem 0,3); 54% por
  pontos e 41% por finalização; margem mediana de 6.
- **Totais dos estilos:** 43–53%. Wrestler 53, clinch fighter 50, judoka
  50, guard player 53, pressure passer 51, leg locker 43.
