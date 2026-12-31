# Luta e apresentação

Entrada: `GrapplingArena`, montada por `ArenaSetup`, com `ArenaControls` (entrada),
`ArenaActions` (o que uma rota faz), `ArenaBoutFlow` (rounds e resultado) e `ArenaHud`.
As regras puras ficam em `godot/grappling/`. Locais, caminhada e pódio: `ARENAS.md`.
Gráficos e FPS: `DESEMPENHO.md`. As telas do CAF também moram nesta pasta e estão em
`godot/humans/AGENTS.md`; os builds, em `godot/grappling/AGENTS.md`.

## Controles (`MoveTable`, `ControlScheme`)

Slots como no 2K: até nove comandos por posição, três gestos (RS ↑, RS ↓, R3) em três camadas
(nada, L1, L2), e o R1 só para os especiais comprados. A tabela `MoveTable.COMMANDS` diz aonde
cada comando leva; todo clipe do jogo que faz aquilo, para a esquerda ou a direita, é um golpe só,
e o jogo escolhe o lado. A mesma tabela serve à entrada, à lista Moves (OPTIONS) e ao Learn to Play.

| Intenção | Comando |
| --- | --- |
| Em pé | RS ↑ over-under; L1 + RS ↑ collar tie; L2 + RS ↑ double leg; L2 + RS ↓ single leg |
| Puxar guarda, só com pegada | RS ↓ guarda fechada; L1 + RS ↓ De La Riva no collar tie e meia guarda no over-under; R1 + RS ↓ meia profunda no over-under |
| Por cima no chão | RS ↑ e RS ↓ avançam; L1 abre o outro caminho |
| Por baixo no chão | RS repõe a guarda; L1 raspa; L2 vai às costas; na De La Riva o RS também raspa |
| Finalizar ou trocar de chave | R3, L1 + R3, L2 + R3 |
| Especial comprado | R1 + RS ou R1 + R3 |
| Disputa de finalização | RS |
| Soltar / sair | ○ |
| Levantar do chão onde houver saída | L3 ou ○ |
| Andar | LS (`DirectionalWalk`; no clinch, `ClinchWalk`) |
| Defender transição | R2 (clipe `_01`) |
| Reverter transição | R2 + RS na primeira metade da janela, até 0,1 s um do outro (`BlockPress`; clipe `_02`, custo dobrado) |
| Segurar a posição no chão | R2 segurado (`PositionHold`) |

- **Animação de cada slot** (`MoveLoadout`, `MoveCatalog`, `MoveOption`): sem escolha, o comando
  sorteia entre as que o atleta tem. Fora da carreira tudo está aberto e a escolha feita no pause
  fica em `user://moves.cfg`; na carreira vale o que foi comprado (`godot/career/AGENTS.md`). CPU e
  `BoutSim` não passam por aqui: um golpe novo do jogador não muda o equilíbrio das simuladas.
- **O que o evento proíbe** sai por `IbjjfScoring.prohibited`, pelo clipe, também do que foi
  comprado. `run_moves_tests` varre todas as posições com tudo comprado.
- **Sprawl:** toque em R2 defende a queda e os dois ficam em pé (`BJ_24`); R2 segurado leva ao
  controle da cabeça.
- **Segurar** bloqueia as transições do adversário ao abrir a janela, gasta estamina por
  segundo e por bloqueio e não inicia movimento. Só quem segura toca o clipe. Se o par esperava no UFC Mobile ou
  BeJJ, `PositionHold` primeiro realinha ambos na espera original da posição.
- **Encadear:** comando dado até 20 quadros antes do fim começa no evento `0xf4` do clipe
  (`ChainWindow`).
- **Distância em pé** (`StandingRange`, `RangeLetters`): A C T sobre a barra de energia do
  jogador. Cinza fora, âmbar no alcance, verde na distância ideal, que tira tempo de
  defesa. Nada é desenhado no tatame nem ao lado dos lutadores.
- **Menus:** direcional navega, ✕ confirma, ○ volta, L1/R1 trocam aba, L2/R2 mudam o mês.
- **Teclado e mouse** (`KeyboardPad`, aparelho virtual 14): traduz tudo em eventos de
  controle, e o resto do jogo só lê controle. Remapeamento em OPTIONS → TECLAS
  (`KeyBindingsPanel`), salvo em `user://options.cfg`. Esc é sempre OPTIONS.
- **Glifos** (`PadGlyphs`): `GamePreferences` segue o último aparelho usado e redesenha na
  hora. PlayStation e Xbox são SVGs de `tools/build_pad_glyphs.py`; teclas e mouse saem de
  `KeyGlyphs` com os mesmos nomes de arquivo.
- **Celular** (`PhonePad`, `PhoneQr`, aparelho virtual 15): página
  `godot/assets/phone/controller.html` servida em HTTP e WebSocket sem criptografia num
  IPv4 privado, com chave por sessão no QR. O atalho usa a porta 41357 e um código de
  seis dígitos. Tela que precisa de botões e analógicos juntos entra no grupo
  `PhonePad.FULL_CONTROLS`. Resposta em aparelho físico não medida.

Teclado e celular foram conferidos por teste e captura; ninguém jogou uma luta com eles.

## Rotas e posições

- As rotas originais (`OriginalRoutes`, `original_routes.json`) ficam à frente; as
  curadas (`grappling_routes.gd`) completam. O encaixe no início vai até 0,50 m, com
  mistura proporcional ao erro.
- Refazer: `python3 -m tools.original_commands` → `python3 -m
  tools.export_paired_motion_library original_graph` → `godot --headless --path godot -s
  tools/measure_original_routes.gd`. Grafo legível: `tools/dump_position_graph.gd`.
- `MirrorBaker` gera `mirror/<clipe>` no primeiro uso; o lado persiste (`TurtleSide`).
- Bloqueio e reversão: preset `transition_defense`, medido por
  `tools/measure_transition_defense.gd`.
- Quando o defensor vence uma finalização toca o escape dele
  (`ArenaActions.defender_escapes`); o ○ do atacante só onde não há escape.
- Não existe snapdown no original, e o crucifixo não tem entrada
  (`OriginalRoutes.REMOVED_STATES`). Posições com poucas saídas são assim no original.
- Double leg: `40000_00` → `FC000_00` → final por `DoubleLegFinish`.

### Técnicas do BeJJ (`BejjMoves`)

- Só as sem pegada de lapela que o operador aprovou, escolhidas em `tools/bejj_table.gd`; clipes
  `BJ_*`. O encaixe com as posições do jogo é medido por `tools/measure_bejj_motion.gd`, com limite
  próprio para o que termina longe (`FAR_ENDS`).
- **Onde cada uma cai** se decide pelas pernas do último quadro, não só pela pose mais próxima: as duas
  de quem está por cima entre as do outro é guarda, uma é meia, nenhuma é 100kg; quadril em cima de
  quadril é montada, estejam as pernas onde estiverem.
  `run_move_landings_tests` confere. Ao mudar o destino, mude `MoveTable` junto; o golpe escolhido numa
  carreira vai com ele para o comando novo (`MoveLoadout._follow_moved`), e o que era de graça
  continua (`MoveCatalog.FREE`).
- Trazem duas posições: a meia guarda profunda (`GROUND_DEEPHALFGUARD`) e a **De La Riva**
  (`GROUND_DELARIVAGUARD`), com quem passa de pé, que é a guarda aberta padrão: a puxada do collar tie e
  abrir a guarda fechada levam a ela. A guarda aberta de joelhos (`GROUND_OPENGUARD`) continua, com as
  chaves de perna, e dela se levanta com L2 + RS ↑.
- **Nenhuma guarda é puxada sem pegada.** A De La Riva sai do collar tie, a meia e a meia profunda, da
  esgrima (over-under). Nos clipes do BeJJ a mão ia na lapela: o comando `pull` do leitor aproxima quem
  puxa e põe os quatro braços do clinch do jogo, até o quadril chegar no chão.
- As simples são de todos; as outras são versões ou especiais da STORE (`MoveCatalog`).
- A CPU joga as duas posições em todo nível, com os especiais a partir de
  `OpponentBrain.SPECIALS_LEVEL`, e levanta na guarda por `BejjMoves.with_rival_moves`. O `BoutSim`
  não: o equilíbrio dele não muda com clipe novo.
- Refazer: `tools/build_bejj_motion.gd`, com a linha de comando no cabeçalho e os pares em
  `analysis/cache/bejj/nogi`, fora do git. `tools/capture_move_stills.gd` refaz as miniaturas da
  STORE.

### Chão do UFC Mobile 1 (`UfcGround`)

- Os clipes vêm em rajadas: a conversão estica todos (`LEAST_STRETCH`) e, trecho a trecho, não deixa
  as juntas passarem de `TOP_SPEED`. Só as esperas ficam como vieram. O `BoutSim` fica com as
  durações de antes (`clip_lengths.json`).
- Tabela `Ufc1GroundTable`, clipes `UG_*`. Quase todo clipe é outra versão de um movimento
  existente: comando, custo, janela e regra são os do movimento, e o clipe é sorteado. Seis
  comandos são novos.
- **Finalizações em estágios** (`StagedHold`): cinco estágios conforme o medidor. Escapar
  cedo devolve à posição; do terceiro em diante a pegada quebra e os dois ficam em pé, ou
  sai a fuga do original. No treino livre, `PracticeCoach.TAP_REST_SEC` tem de ser maior que
  a soltura mais longa.
- **Sair de uma finalização em estágios** (`HoldExit`): a tentativa negada só encaixa nos primeiros
  estágios; a quebra, a batida e os clipes do jogo, nos últimos. Tocados de qualquer outro, um corpo
  vira de ponta-cabeça na mistura. Antes deles o par anda, pelos `ENTER` da própria pegada, até o
  estágio que `tools/hold_leaves.gd` mediu para aquele clipe (`leaves` no JSON), e um clipe do jogo
  pode sair espelhado (`turned`). O erro do `PoseFit` em metros não vê um corpo rolado: meça também o
  giro do tronco e do quadril. O resultado da disputa é decidido antes, então o `BoutSim` não muda.
  `run_hold_exit_tests` sai de todas as pegadas, por todos os estágios e caminhos.
- **Sem ragdoll nesses clipes** (`UfcGround.needs_ragdoll`): já saem separados, e as
  cápsulas apertavam os corpos de volta. A conversão usa porte médio; em corpo pesado
  alguns clipes voltam a se atravessar.
- As câmeras do original são levadas ao lugar equivalente (`UfcGround.camera_space`).
- O `BoutSim` sai das finalizações pelos mesmos caminhos (`follow`, `escape_entry`).
- Uma biblioteca entra no `AnimationPlayer` com os sinais presos e um aviso só no fim
  (`ExtraMotion._merge`, `MirrorBaker.alias_all`): um aviso por clipe dobra a abertura da luta.
- Refazer: `tools/ant_bank pairs` → `tools/build_ufc1_ground.gd` →
  `tools/measure_ufc1_ground.gd`. Não regrave `clip_lengths.json` inteiro: faltam 68 clipes
  do original nele, e preenchê-los muda o equilíbrio.
- `tools/measure_ufc1_crossing.gd` mede o atravessamento na arena e
  `tools/capture_pair_clip.gd` fotografa um par.

## Corpos: o ragdoll do original

O original mostra um ragdoll Havok que persegue o clipe e colide com o do outro; a pose
final é a dele. Aqui é o mesmo sobre o Jolt: `RagdollBodies`, `RagdollAssembly` e
`RagdollShapes`, 27 corpos por lutador, com formas, massas, juntas e a **inércia em
execução** (não a do arquivo), de `tools/export_ragdoll.py`.

- Eixos: vetor Havok `(x, y, z)` = `(x, z, −y)` no osso do Godot. Grupos de colisão em
  `0x83334158`; isenções por parte em `ContactPairs`.
- **Membro preso** do lado errado atravessa até voltar ao alvo
  (`RagdollBodies.CAUGHT_M`): adaptação nossa. Quando volta a colidir ainda há saltos de 2
  a 7 cm em algumas chaves.
- As mãos são desenhadas com o punho do clipe (`CLIP_ROTATION_BONES`).
- Juntas como rótulas, porque os cones do arquivo pioram a medição; mão com torção travada.
- Cápsulas com `RagdollShapes.SKIN_MARGIN_M` a mais que as do arquivo, e folga por porte em
  `HumanColliders`.
- **Tatame** (`MatContact`): engajado, o par desce até o segundo lutador tocar, e o corpo
  deitado cede em rampa. O ajuste visual não realimenta o alvo. Um pé invisível conta para
  o apoio de quem usa tênis. `ContactShade` desenha as manchas de contato.
- IK das pegadas (`LimbDepenetration`) fica fora do caminho engajado, como no original. Em
  pé e soltos vale o cilindro de `0x82d6bc68` (`FighterSeparation`).
- **Separação visual desligada na luta** (`GrapplingArena.separate_skin`): `SkinSeparation`
  tirava atravessamentos, mas custava saltos de quadro e metade do tick. `SKIN_SEPARATION=1`
  liga nas ferramentas. Sem solução com ela: gogoplata, piggyback, heel hook e
  estrangulamentos. Detalhes na skill `hold-captures`.
- Medir: `tools/measure_ragdoll_tracking.gd`, `measure_body_overlap.gd`,
  `measure_skin_crossing.gd` e `measure_pose_smoothness.gd` (salto por tick; só posições
  paradas foram medidas, não transições).

## Finalizações (`SubmissionOctagon`, `SubmissionContest`)

- Matemática `SUBMIT_LINEAR` do original. O jogador é sempre o arco azul: no ataque alcança
  o vermelho, na defesa foge. O atacante esgota a reserva em cerca de 10 s no arco mínimo e
  a disputa acaba em fuga; o HUD mostra a reserva sob o progresso.
- `SubmissionProfile` pesa atributos, energia e traits só na disputa jogável; o `BoutSim`
  usa a conta original.
- HUD: cabeçalho, octógono, barra, reserva e uma linha de glifos. Sem texto de estágio.
- `SubmissionCue` toca um som ao começar, inclusive quando o outro ataca.
- `SubmissionHighlight` guarda sete segundos de pose e câmera de cada vitória por
  finalização: replay na hora e, na carreira, em `user://highlights/`, aberto pelo
  histórico.

## Câmera

- `GrapplingCamera`: mesmo perfil de transmissão em todo evento, com o limite físico de cada
  arena. No chão usa as câmeras autorais (`OriginalCameraShots`).
- Nas posições de chão a lente deixa espaço para o topo da cabeça de quem está de pé
  (`GrapplingCamera.crown_m`); em pé valem as margens do original.
- `GrapplingCamera.breath` fecha a lente na finalização e abre na transição em pé; a lente
  sempre abre se um membro sair do quadro, e Reduzir movimento a deixa parada.
- `BroadcastFocus` desfoca só o fundo distante. `OPEN_MAT_FOCUS=0` abre sem ele.

## HUD e pausa

- Placares: `ScoreboardHud`, `IbjjfScoreboardHud`, `AdccScoreboardHud`, no estilo
  `BroadcastStyle`. A `PerformanceBar`, só na carreira, mostra a nota do
  `PerformanceMeter` (ver `godot/grappling/AGENTS.md`).
- `PauseMenu`: RESUME, MOVES e a saída que quem monta a arena define
  (`PauseMenu.set_leave`). Luta da carreira sai por desistência, com confirmação. QUIT TO
  MAIN MENU só fora da carreira. Quem pede a saída pede de novo depois do `_ready` da arena,
  porque o menu nasce ali.

## Pós-luta (`BoutCeremony`)

- **As cenas são do original, com as câmeras e os cortes dele.** Finalização: batida, replay,
  comemoração, volta pelo tatame, anúncio, braço erguido e outra volta. No tempo: a luta que acaba, com
  quem se acha vencedor, e daí em diante igual. No empate o árbitro ergue os dois braços. Desclassificação
  não tem comemoração. `PostBoutScenes` tem as listas; `CutsceneStage` toca; ✕ pula para a próxima.
- **IBJJF e ADCC não têm comemoração** (`PostBoutScenes.closes_plainly`): da batida ou do tempo vai ao
  anúncio, ao braço erguido e aos gestos opcionais. O braço é visto da beira do tatame (`FarRaiseView`),
  com quem perdeu ainda na fila, e só com as cenas de `FAR_RAISES`.
- **Regras do operador:** nada de grade (as cenas de fora e como reconhecê-las estão no cabeçalho de
  `PostBoutScenes`), nenhuma tomada só de quem perdeu, e quem vence atravessa o tatame
  (`PostBoutScenes.ROAMS`).
- Uma cena leva cada um ao lugar pelo próprio clipe, a 30 quadros por segundo: durante ela não há
  separação dos corpos, limite da área, placar nem árbitro translúcido (`BoutCeremony.plays_scene`). A
  tomada cresce com a altura do lutador.
- **O árbitro nunca some (`RefereeRest`):** o original o tira de cena para o alto quando ele sai do quadro;
  aqui, nesse ponto, ele passa ao idle onde está. Numa cena só de quem venceu, espera em idle no lugar
  mais perto que não atrapalha o caminho nem a câmera.
- **Mão no punho (`WristGrip`):** o clipe diz de que lado a mão vem e quando solta
  (`CutsceneShot.grips`); o antebraço do nosso lutador diz onde a palma encosta, e cada dedo dobra até a
  pele. Os dois braços dividem a diferença de altura.
- Depois das cenas os dois esperam lado a lado, com o árbitro atrás, a câmera nossa e o prompt.
- Refazer: `cargo run --release --manifest-path tools/pms_scene/Cargo.toml -- export <json> <cena>…` →
  `tools/build_cutscenes.gd`. Filmar: `tools/capture_post_bout.gd`, um final inteiro ou uma lista de
  cenas. Leitura em `analysis/motion_assets/cutscene_flow_probe/README.md`.
- Um gesto opcional por luta: □ cumprimentar (`PostBoutHandshake`), △ aplaudir, ○ chamar a
  torcida. Na carreira ele muda seguidores e relação, ditos na hora por `GestureToast`.
- **Título do UFC BJJ:** no lugar do braço erguido vem uma das cenas de cinturão do original
  (`PostBoutScenes.BELTS`). `BeltHandover` traz quem entrega e o cinturão do Tripo cortado numa tira
  (`BeltStrap`, `tools/build_belt_strap.gd`): nas duas mãos até a entrega, que o original não mostra, e na
  cintura dali até a pessoa sair da arena. As formas da tira saem de `pms_scene belt
  godot/assets/belt_ceremony/belt_shapes.json 367200`. Leitura em
  `analysis/motion_assets/belt_ceremony_probe/README.md`.
- `run_cutscene_tests` mede a mão no punho em três alturas de lutador, o caminho e a ordem das
  cenas; `run_closing_view_tests`, a câmera afastada, o árbitro no tatame e o cinturão;
  `run_ceremony_tests`, a luta que acaba, a espera e os gestos.

## Juiz, som e torcida

- `RefereeGestures` e `RefereePositioning` vêm do original. `HumanStaff.official` sorteia o
  árbitro por evento.
- `FightSfx` toca os pacotes Wwise pelas trilhas YATR (tabela `0x82cf25b0`), num barramento
  mais baixo e sem agudos, com reverberação por local. Os sons de treino do original não
  estão ligados (`analysis/audio/training_games/README.md`).
- `MenuSounds` toca os sons de interface; em menu de cursor próprio, `UiAudio.cue` dá
  prioridade ao bloqueio sobre o clique.
- `Crowd` e `CrowdVoltage`: modelos, animações e diretor do original.

## Clipes de fora

Mixamo e Universal Animation Library (CC0) são convertidos por
`tools/build_mixamo_motion.gd` a partir de `inputs/mixamo` e `inputs/quaternius`. Tronco e
cabeça copiam só o movimento a partir do repouso, a direção de um membro vai até o próximo
osso mapeado, e o osso `null` fica no repouso. Sem isso saem corpos tortos.

## Abertura e menu

- Capa e logo vêm de `inputs/cover/`. `cargo run --release --manifest-path
  tools/cover_art/Cargo.toml -- inputs/cover/open-mat-cover.jpg godot/assets/presentation
  godot/assets/career/backgrounds` separa a parede, a logo, que some quando o menu entra, e o atleta da
  capa para a aba TREINO. Numa capa nova, meça de novo
  `LOGO` (Rust) e `COVER_LOGO_RECT`, e mantenha o texto à esquerda de `LETTERING_LEFT`.
- MEU LUTADOR e a montagem da carreira usam fundo neutro, sem a capa.
- `TitlePresentation.version_text` mostra a versão e a palavra BETA.

## Learn to Play (`PracticeLessons`, `PracticeCoach`)

- **Curso básico**, para quem nunca lutou: `PracticeLessons.TABLE`, em sete conceitos (`GROUPS`), do
  andar ao especial. Cada aula tem uma ideia em uma frase e pede o mesmo movimento três vezes
  (`REPS`); a regra de cada uma está em `PracticeRules`.
- **Curso completo** (`PracticePositions`), depois do básico: uma aula por posição e por lado, com
  todos os comandos dela em `PracticeChecklist`, uma vez cada, em qualquer ordem. A finalização conta
  ao encaixar. Os comandos saem de `MoveTable`, então comando novo entra sozinho; posição nova precisa
  de um grupo e de uma frase em `IDEAS`. O jogador escolhe a próxima posição na lista.
- Progresso em `user://learn_to_play.cfg` (`PracticeProgress`), pelo nome da aula. O Learn to Play abre
  na primeira aula que falta.
- **Aula de reverter:** a janela da luta fecha 0,2 s depois que o golpe começa, menos que a reação de
  uma pessoa. Só nessa aula o golpe roda em câmera lenta (`PracticeCoach.SLOW`) enquanto dá para
  reverter. Os quadros da janela são os do golpe, não os do relógio (`GrapplingArena._count_frame`).
  `run_reversal_tests` joga a aula em tempo real, com reações de 0,25 a 0,7 s.
- `PracticeCard` mostra só os comandos da posição atual (`light`), e `PadDemo` repete o gesto no
  desenho do controle em uso, ou nas teclas. Os desenhos são do gamepad-viewer (`NOTICE.md`). Na
  disputa de finalização o cartão desce para baixo do octógono (`PracticeCard.chase`).
- As aulas usam o clipe do original e todos os golpes abertos. A câmera abre espaço para o cartão
  (`GrapplingCamera.covered_right`).
- `run_learn_to_play_tests` e `run_learn_positions_tests` fazem cada aula no controle; aula nova entra
  na tabela e o teste a pega.
