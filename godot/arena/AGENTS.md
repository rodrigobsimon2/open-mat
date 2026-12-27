# Luta e apresentação

Entrada: `GrapplingArena`, montada por `ArenaSetup`, com `ArenaControls` (entrada),
`ArenaActions` (o que uma rota faz), `ArenaBoutFlow` (rounds e resultado) e `ArenaHud`.
As regras puras ficam em `godot/grappling/`. Locais, caminhada e pódio: `ARENAS.md`.
Gráficos e FPS: `DESEMPENHO.md`. As telas do CAF também moram nesta pasta e estão em
`godot/humans/AGENTS.md`; os builds, em `godot/grappling/AGENTS.md`.

## Controles (`ControlScheme`)

Uma tabela só, lida pela entrada, pela lista Moves (OPTIONS) e pelo Learn to Play. Segue
o modo Amateur do original, com gesto vertical: menor ↑, maior ↓.

| Intenção | Comando |
| --- | --- |
| Movimentos da posição | RS ↑ menor, RS ↓ maior; L1 e L2 abrem variações |
| Derrubar em pé | L2 + RS ↑ |
| Pegadas em pé | RS ↑ over-under; L1 + RS ↑ collar tie |
| Puxar guarda | RS ↓ no clinch, quando há rota |
| Finalizar ou trocar de chave | R3; L1, L2 e RS → segurado abrem alternativas |
| Disputa de finalização | RS |
| Soltar / sair | ○ |
| Levantar do chão onde houver saída | L3 ou ○ |
| Andar | LS (`DirectionalWalk`; no clinch, `ClinchWalk`) |
| Defender transição | R2 (clipe `_01`) |
| Reverter transição | R2 + RS na primeira metade da janela (clipe `_02`, custo dobrado) |
| Segurar a posição no chão | R2 segurado (`PositionHold`) |

- **Segurar** bloqueia as transições do adversário ao abrir a janela, gasta estamina por
  segundo e por bloqueio e não inicia movimento. Só quem segura toca o clipe.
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

### Chão do UFC Mobile 1 e técnicas de kimono (`UfcGround`)

- Tabelas `Ufc1GroundTable` (clipes `UG_*`) e `GiGroundTable` (BeJJ, só em luta de
  kimono). Quase todo clipe é outra versão de um movimento existente: comando, custo,
  janela e regra são os do movimento, e o clipe é sorteado. Seis comandos do UFC Mobile 1,
  as `SUBMIT_GI_*` e o que só o kimono tem (abaixo) são novos.
- **Finalizações em estágios** (`StagedHold`): cinco estágios conforme o medidor. Escapar
  cedo devolve à posição; do terceiro em diante a pegada quebra e os dois ficam em pé, ou
  sai a fuga do original. No kimono o fim é a batida (nossa) e a soltura, que é o final do
  card `E` do BeJJ (`tools/build_gi_ground.gd`, `_let_go`). Sem ela a dupla fica parada na
  chave, e no treino livre `PracticeCoach.TAP_REST_SEC` tem de ser maior que a soltura mais
  longa.
- **Sem ragdoll nesses clipes** (`UfcGround.needs_ragdoll`): já saem separados, e as
  cápsulas apertavam os corpos de volta. A conversão usa porte médio; em corpo pesado
  alguns clipes voltam a se atravessar. O pano não tem simulação.
- As câmeras do original são levadas ao lugar equivalente (`UfcGround.camera_space`).
- O `BoutSim` sai das finalizações pelos mesmos caminhos (`follow`, `escape_entry`).
- Uma biblioteca entra no `AnimationPlayer` com os sinais presos e um aviso só no fim
  (`ExtraMotion._merge`, `MirrorBaker.alias_all`): um aviso por clipe dobra a abertura da luta.
- Refazer: `tools/ant_bank pairs` → `tools/build_ufc1_ground.gd` →
  `tools/measure_ufc1_ground.gd`; no kimono, `tools/unity_clips` `pairs`, `apart` e `calm`
  (comandos em `analysis/bejj/README.md`) → `tools/build_gi_ground.gd` →
  `tools/measure_gi_ground.gd` → `tools/dump_clip_lengths.gd -- gi`. Não regrave
  `clip_lengths.json` inteiro: faltam 68 clipes do original nele, e preenchê-los muda o
  equilíbrio.
- `tools/measure_ufc1_crossing.gd` mede o atravessamento na arena (`GI=1` para o kimono) e
  `tools/capture_pair_clip.gd` fotografa um par.

### Só na luta de kimono

- **Os mesmos comandos do jogo sem kimono.** O que o pano acrescenta entra nas entradas que
  a posição deixou livres, sempre RS ↑/↓ com L1 e L2. Nada usa R3 com RS.
- **Finalizações** (`GiSubmissions.PLAN`): R3, L1 + R3, L2 + R3 (sempre a gola) e L1 + L2 +
  R3. Chaves do mesmo tipo dividem o botão e são sorteadas (`"variants"`), e o rótulo mostra
  até dois nomes. Finalização nova tem de entrar no `PLAN`.
- **Pegadas:** L1 + RS ↑ em pé é gola e manga (`CLINCH_L_SCT`), não o collar tie; de lá se
  vai à gola dupla (`CLINCH_MUE`). Nomes em `GiNames`.
- **Guardas:** a aberta é a De La Riva. Aranha, aranha com De La Riva e meia profunda são
  posições novas (`GROUND_SPIDERGUARD`, `GROUND_RIVASPIDERGUARD`, `GROUND_DEEPHALFGUARD`). Quem
  está por baixo troca de uma para outra pela pegada; quem está por cima estoura a pegada e
  volta à aberta.
- **Esperas** (`GiWaits`): cada posição espera na pose do BeJJ, com variações sorteadas nos
  dois lados; sem kimono valem as do original.
- **R2** tem clipe do BeJJ por posição e papel (`GiGroundTable.BLOCKS`): estourar pegada,
  tirar a mão da gola, segurar o joelho. A reversão toca `COUNTERS`.
- Os números `cmd19xx` das rotas do BeJJ mudam quando a biblioteca é refeita: ache a rota
  pelo clipe (`PracticeLessons.slot_of`), nunca pelo número.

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

- Ordem: separação em pé, linha de frente para a câmera, braço erguido
  (`WinnerArmRaise`, gestos JA408 e JA409 do original em `Referee.announce`) e o prompt.
  Empate não tem braço erguido. A mão do árbitro segura o pulso.
- Um gesto opcional por luta: □ cumprimentar (`PostBoutHandshake`), △ aplaudir, ○ chamar a
  torcida. Na carreira ele muda seguidores e relação, ditos na hora por `GestureToast`.
- **Título do UFC BJJ:** `BeltHandover` toca a cena 3651 do original (`python3 -m
  tools.export_belt_scene 3651`), com o cinturão do Tripo cortado numa tira
  (`BeltStrap`, `tools/build_belt_strap.gd`). O trajeto até a cintura é nosso e atravessa o
  tronco por um instante. Leitura em
  `analysis/motion_assets/belt_ceremony_probe/README.md`.
- Clipe de lutador para o braço erguido não existe no original: os braços são nossos.
  `run_ceremony_tests.gd` mede contato e torção.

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
  tools/cover_art/Cargo.toml -- inputs/cover/open-mat-cover.jpg godot/assets/presentation`
  separa a parede e a logo, que some quando o menu entra. Numa capa nova, meça de novo
  `LOGO` (Rust) e `COVER_LOGO_RECT`, e mantenha o texto à esquerda de `LETTERING_LEFT`.
- MEU LUTADOR e a montagem da carreira usam fundo neutro, sem a capa.
- `TitlePresentation.version_text` mostra a versão e a palavra BETA.

## Learn to Play

- `CourseMenu` abre dois cursos: sem kimono (`PracticeLessons.TABLE`, no bowl do UFC BJJ) e
  de kimono (`GiLessons.TABLE`, no pavilhão da IBJJF), com progresso separado em
  `user://learn_to_play.cfg`.
- O curso sem kimono usa sempre o clipe do original. No de kimono o que completa a aula vem
  da tabela (`goal`, `tap`, `defense`, `free`), e a aula mostra a técnica que descreve
  (`UfcGround.taught`). Passo com `"clip"` e sem `"slot"` acha o comando pela técnica. As
  regras do `enum` do `PracticeCoach` valem só no primeiro.
- O cartão acende só os comandos da posição atual (`PracticeCoach.light_rows`).
