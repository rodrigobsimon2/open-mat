# Traits, etiquetas dos golpes e IA por archetype (01/12/2026)

Pedido do operador: "3 [traits] somente são muito pobres, vamos adicionar mais
e eles ficam disponíveis por compra, e aumentam o nível fazendo certas ações".
Decisões dele no planejamento:

- sai o trait escolhido na montagem do New Career;
- o nível I é comprado com **skill points**;
- **3 níveis**; o valor antigo (25%) é o nível III;
- os níveis II e III só sobem em **luta oficial** da carreira;
- adversários da IA também têm traits;
- **cap de 5** traits equipados;
- **requisito de nota** para comprar e para subir de nível;
- nada de posições ou golpes novos (sem DLR, X-guard, ashi, single leg):
  "vamos focar em simular real mesmo, levando em conta os archetypes,
  desenvolver a IA de combate".

## Etiquetas dos golpes (`godot/grappling/route_tags.gd`)

Antes, as 13 notas do CAF viravam 7 números na luta: clinch, takedown, top e
bottom de ataque eram somados numa média só (`grappling_offense`). O takedown
85 do Wrestler ajudava uma raspagem tanto quanto uma queda, e por isso os
archetypes jogavam igual.

Agora cada golpe recebe uma etiqueta, calculada pela posição e pelo papel (não
por uma lista manual). Isso cobre as rotas curadas e as originais (`cmd10xx`).
Todas as 336 rotas jogáveis têm etiqueta (teste em `run_traits_tests.gd`).

| Etiqueta | O que é | Ataque × defesa (`GrapplingAttributes.TAG_AREAS`) |
| --- | --- | --- |
| `grip` | troca de pegada em pé / no clinch, soltar o clinch | Clinch Off × Clinch Def |
| `takedown` | queda (de longe ou do clinch), snapdown | Takedown Off × Takedown Def |
| `guard_pull` | puxar guarda | Bottom Off × Clinch Def |
| `pass` | por cima saindo de guarda (abrir a fechada, knee slice, toreando, meia → 100 kg / montada) | Top Off × Bottom Def |
| `advance` | por cima fora da guarda (100 kg ↔ montada, crucifixo…) | Top Off × Bottom Def |
| `back_take` | pegar as costas | Top Off × Bottom Def |
| `sweep` | por baixo e termina por cima | Bottom Off × Top Def |
| `guard_recovery` | por baixo, volta ou troca de guarda | Bottom Off × Top Def |
| `escape` | sair da montada, costas, 100 kg sem guarda | Bottom Off × Top Def |
| `sub_arm` / `sub_choke` / `sub_leg` | entrar numa finalização (família pelo nome do estado) | Sub Off × Sub Def |
| `sub_chain` | trocar de finalização (triângulo ↔ armlock, roda de pernas) | Sub Off × Sub Def |
| `entry` | entrada direta em pé (armlock voador, rolamento, pulo no heel hook) | Sub Off × Takedown Def |
| `release` / `reset` | soltar a finalização; regrip, troca de lado, levantar da guarda | — |

- **Peso das outras notas** (`TAG_WEIGHTS` / `DEFENSE_WEIGHTS`): força pesa na
  pegada e na passagem de pressão; Fight IQ nas trocas de finalização e nas
  fugas; **EXPLOSION** (antes só contava no overall) pesa nas etiquetas
  dinâmicas (`takedown`, `sweep`, `escape`, `back_take`, `entry`,
  `guard_recovery`).
- **Custo:** esses golpes dinâmicos custam até 12% mais estamina com cardio
  baixo e 4% menos com cardio alto (`GrapplingEffort`).
- **A ação e a posição importam** (`RouteTags.position_edge`), em pontos de
  nota no ataque:
  - dificuldade da ação contra um defensor competente (`TAG_DIFFICULTY`):
    passar −7, montar / avançar −12, pegar as costas −6, queda −1,
    raspagem +3;
  - por baixo (`BOTTOM_EDGE`): costas −10, montada −8, 100 kg e turtle −5,
    front headlock −4;
  - passar: guarda fechada mais −6, meia-guarda mais −2.

  Vale para a luta jogada e para a simulação. Calibrado para placares
  apertados de nível profissional ([ia_oponente.md](ia_oponente.md)).
- Disputas que usam a etiqueta:
  - janela de defesa do jogador (`GrapplingArena.defense_window_for`);
  - bloqueio e contra-ataque da IA (`OpponentBrain.block_chance` /
    `reversal_chance`);
  - custos de estamina;
  - nível no minigame de finalização (`contest_attack_level` /
    `contest_defense_level`).

**Proficiência por estilo descartada.** A tabela original de níveis de técnica
de cada estilo (`TecTemp.bin`) vem do jogo de MMA e contradiz o BJJ: o Freestyle
Wrestling tem mais jogo por baixo (2,17) que o Jiu-Jitsu (1,83). Por isso o
"quanto cada estilo conhece" saiu do plano de luta (`GamePlan`), não dela.

## Traits (`godot/grappling/fighter_traits.gd`)

27 traits em 5 grupos. Nenhum trait muda notas; cada um soma pontos dentro de
uma disputa, desconta estamina ou mexe numa regra. O nível I vale 40% do
efeito de ouro, o II 70% e o III 100%.

| Grupo | Trait | Efeito no ouro (III) | Sobe com (contador `BoutStats`) | Nota | II / III |
| --- | --- | --- | --- | --- | --- |
| Em pé | PUMMELER | +10 nas trocas de pegada, atacando e defendendo | `grip_won` | Clinch Off | 25 / 80 |
| | SHOT SPECIALIST | +10 em queda de longe (`NEUTRAL`) | `takedown_far` | Takedown Off | 6 / 18 |
| | CLINCH THROWER | +10 em queda do clinch / body lock | `takedown_clinch` | Clinch Off | 8 / 25 |
| | SPRAWL WALL | +10 defendendo queda e entrada direta; sprawl 25% mais barato | `takedown_stuffed` | Takedown Def | 6 / 18 |
| | GUARD PULLER | +10 puxando guarda, 25% mais barato | `guard_pull` | Bottom Off | 8 / 25 |
| Topo | PRESSURE PASSER | +10 passando guarda fechada e meia | `pass_pressure` | Top Off | 12 / 40 |
| | SPEED PASSER | +10 passando guarda aberta | `pass_speed` | Top Off | 12 / 40 |
| | HEAVY TOP | +10 segurando por cima; fugas e raspagens embaixo dele custam 25% mais | `escape_blocked` | Top Def | 10 / 30 |
| | BACK TAKER | +10 pegando as costas | `back_take` | Top Off | 5 / 15 |
| | QUICK STABILIZER | estabiliza em 2 s em vez de 3 (IBJJF) | `positions_scored` | Top Off | 12 / 40 |
| Guarda e defesa | SWEEPER | +10 raspando | `sweep` | Bottom Off | 8 / 25 |
| | GUARD RETENTION | +10 recuperando guarda e defendendo passagem | `guard_retained` | Bottom Def | 12 / 40 |
| | FRAMER | bloqueios 25% mais baratos | `blocks` | Bottom Def | 20 / 60 |
| | ESCAPE ARTIST | +10 escapando | `escape` | Bottom Def | 8 / 25 |
| | IRON DEFENSE | +10 defendendo no minigame | `sub_escaped` | Sub Def | 5 / 15 |
| Finalização | FINISHER | 25% menos desgaste segurando a finalização | `hold_seconds` | Sub Off | 90 / 300 s |
| | CHOKE ARTIST | +10 no minigame dos estrangulamentos | `choke_scored` | Sub Off | 6 / 18 |
| | ARM HUNTER | +10 nas chaves de braço | `arm_scored` | Sub Off | 6 / 18 |
| | LEG LOCKER | +10 nas chaves de perna | `leg_scored` | Sub Off | 6 / 18 |
| | CHAIN ATTACKER | troca de finalização guarda 30% do medidor e custa 25% menos | `sub_chain` | Sub Off | 5 / 15 |
| | ROLLING ENTRY | +10 nas entradas diretas, 25% mais baratas | `entry` | Sub Off | 4 / 12 |
| Físico e mental | SCRAMBLER | 25% menos estamina nas transições que inicia | `transitions_done` | Cardio | 60 / 200 |
| | SECOND WIND | recupera estamina 25% mais rápido | `full_time_bouts` | Cardio | 5 / 15 |
| | CLUTCH | +10 em tudo quando perde nos pontos no último minuto | `comeback_wins` | Fight IQ | 2 / 6 |
| | POINT FIGHTER | o juiz demora 25% mais para punir por amarrar | `points_wins` | Fight IQ | 5 / 15 |
| | TOURNAMENT GRINDER | 25% menos fadiga mensal por luta (10 → 7) | `same_day_bouts` | Cardio | 5 / 15 |
| | CROWD FAVORITE | 25% mais hype por vitória | `sub_wins` | — | 3 / 10 |

- **Fight IQ** como requisito é a média das 10 notas de técnica, a mesma conta
  da simulação (`CafProfile.fight_iq`).
- **Contadores de finalização:** uma tentativa de verdade (medidor ≥ 20% sem
  tap, o mesmo critério da vantagem IBJJF) vale 1; a finalização vale 3.
- **Ícones:** `trait_<id>.svg`. O escudo tem a cor do grupo (azul em pé,
  vermelho topo, verde-água guarda, roxo finalização, âmbar físico) e o nível
  aparece pela faixa bronze / prata / ouro na tela. Gerados por
  `tools/build_career_icons.py`.

### Compra, níveis e vagas

- **Preço** (`CafProfile.trait_price`): 15 SP mais 5 por trait que já possui.
  Os traits naturais do archetype custam 2/3. Para comparar, +1 numa nota custa
  3–10 SP.
- **Requisito de nota:** 65 para comprar, 72 para o II, 80 para o III.
  - As ações continuam contando mesmo sem a nota; o nível sobe quando a nota
    chega (`refresh_trait_levels`, chamado ao comprar nota).
  - O teto do archetype trava o ouro onde faz sentido: o Wrestler para em
    69 de Sub Off.
- **Progresso** (`CafProfile.add_trait_progress`): só em luta oficial
  (`CareerResults.apply_trait_progress`, chamado por
  `CareerSession.record_bout` com o `BoutStats` da arena). Conta para todos
  os traits que o lutador possui, equipados ou não. Os níveis nunca caem.
- **Vagas** (`CareerState.trait_slots`): 2 no início e +1 por marco, até 5:
  - `first_podium` (primeiro pódio);
  - `ibjjf_top10` (top 10 do ranking IBJJF);
  - `grand_slam_podium` (pódio em Grand Slam / ADCC).

  Os marcos ficam salvos em `CareerState.milestones`.
- **Traits naturais** (custam 2/3):

  | Archetype | Traits naturais |
  | --- | --- |
  | Wrestler | SHOT SPECIALIST, SPRAWL WALL, HEAVY TOP, BACK TAKER, SCRAMBLER |
  | Clinch Fighter | PUMMELER, CLINCH THROWER, SPRAWL WALL, HEAVY TOP |
  | Judoka | PUMMELER, CLINCH THROWER, QUICK STABILIZER, ARM HUNTER |
  | Guard Player | GUARD PULLER, SWEEPER, GUARD RETENTION, CHOKE ARTIST, CHAIN ATTACKER |
  | Pressure Passer | PRESSURE PASSER, HEAVY TOP, QUICK STABILIZER, ARM HUNTER |
  | Leg Locker | GUARD PULLER, LEG LOCKER, CHAIN ATTACKER, ROLLING ENTRY |
- **Só na carreira:** o perfil avulso não leva traits para a luta
  (`build_attributes` só os aplica com `career_build`).
- **Save antigo:** quem tinha o badge de antes (1–3) fica com
  SCRAMBLER / FRAMER / FINISHER no nível I, equipado.

### Telas

- **Montagem do New Career** (`caf_build_view.gd`): saiu a linha TRAIT; as
  linhas são STYLE, BODY e CONTINUE. No lugar entrou o painel GAME PLAN, com
  uma linha sobre como o estilo luta (`GamePlan.summary`) e os traits naturais.
- **TRAINING:** um tile TRAITS (equipados / vagas / possuídos) entre FIGHTER
  HYPE e DRILL FOCUS. ✕ abre `CareerTraitsModal`:
  - grade dos 27 por grupo; a faixa sob o ícone mostra o nível;
  - a barra de progresso aponta para o próximo nível;
  - no topo, as 5 vagas (as trancadas dizem o marco que falta);
  - a barra de baixo mostra o efeito agora e no ouro, o que sobe o trait, o
    requisito e o que ✕ faz (comprar, equipar, desequipar ou por que não dá).
- **ALL RATINGS:** o canto mostra "TRAITS a / b EQUIPPED".
- **Dia de luta:**
  - ao lado da chave, o scouting do adversário: estilo, linha do plano de luta
    e traits com nível;
  - no pós-luta, "THIS BOUT · DONE / TRIED" (as ações por etiqueta), "TRAIT
    PROGRESS" e "NEW TRAIT SLOT".

## Adversários e IA (ver também [ia_oponente.md](ia_oponente.md))

- **Rivais** (`CareerTournament.Entrant`):
  - **archetype de verdade** (ids do CAF), sorteado numa mistura plausível
    (`ARCHETYPE_MIX`): IBJJF puxa guard players e passadores; UFC BJJ, leg
    lockers e wrestlers;
  - **notas** do archetype deslocadas para o overall do rival;
  - **traits:** Open 0–1 bronze, Grand Slam 1–2 até prata, card por convite
    2–3 até ouro; sempre naturais e respeitando o requisito de nota;
  - antes, o vermelho lutava com todas as notas em 50 e o overall só mudava
    o nível da IA. Agora `CareerSession.setup_arena` passa
    `rival.attributes()` e `opponent_archetype`.
- **Lutas entre rivais na chave:** simuladas por `BoutSim` (antes, um sorteio
  pelo overall). A semente vem do evento e do par, então recarregar repete o
  resultado. Regras de juízes (UFC BJJ) são decididas pelo placar IBJJF na
  simulação, uma aproximação.

## Arquivos

| Peça | Arquivo |
| --- | --- |
| Etiquetas, família da finalização, peso da posição | `godot/grappling/route_tags.gd` |
| Notas por etiqueta, níveis do minigame | `godot/grappling/grappling_attributes.gd` |
| Custos por etiqueta e traits | `godot/grappling/grappling_effort.gd` |
| Catálogo, efeitos, preço, progressão | `godot/grappling/fighter_traits.gd` |
| O que cada lutador fez | `godot/grappling/bout_stats.gd` |
| Estabilização / amarração por lutador, posições pontuadas | `godot/grappling/ibjjf_match.gd` |
| Plano de luta por archetype | `godot/grappling/game_plan.gd` |
| Luta IA × IA sem janela | `godot/grappling/bout_sim.gd` |
| Compra, equipamento, progresso, migração | `godot/arena/caf_profile.gd` |
| Vagas e marcos | `godot/career/career_state.gd` |
| Progresso pós-luta, GRINDER, CROWD FAVORITE | `godot/career/career_results.gd` |
| Rivais com archetype, notas e traits; chave simulada | `godot/career/career_tournament.gd` |
| Telas | `career_traits_modal.gd`, `career_training_tab.gd`, `career_fight_day_view.gd`, `caf_build_view.gd` |
| Testes | `godot/tests/run_traits_tests.gd` (177), mais casos em `run_career_tests.gd`, `run_attribute_tests.gd`, `run_opponent_ai_tests.gd` |
