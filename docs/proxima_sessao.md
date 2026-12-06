# Checkpoint de 06/12/2026 (noite) — ler primeiro

Operador depois do teste com o segundo bloco do ragdoll: "melhorou mas
percebi torções nas mãos, e os gráficos ainda parecem de PS2".
- **Mãos:** causa medida (inércia em execução 2–140× a do arquivo; punho
  carrega 100 % do rolamento da mão). Corrigido: mão 11,9°/27° → 5,7°/18°
  parado, 16,5°/73° → 8,6°/27° em transição (original 3,9°/20°). Detalhe em
  `docs/desempenho_corpos.md`, oitava passada. Não visto no Windows.
- **Gráficos:** primeiro lote só no bowl (luz inclinada com sombra,
  preenchimentos baixos, pele); propostas e decisões pendentes em
  `analysis/graphics_gap/README.md`. Não visto pelo operador.
- **Aberto no ragdoll:** sobreposição 13,9 contra 9,3 cm (testar folga de
  penetração/Baumgarte do Jolt sob a inércia nova); ler o código que calcula
  a inércia em execução.
- **Fila que resta:** posições/transições (cruzar as 36 de
  `analysis/original_action_list/positions.json` com o grafo), fluidez,
  conteúdo gráfico (uniformes com arte, cabelo, ginásio claro), receita de
  luz nas outras arenas.
- Nada commitado desde `38d6bea`.

# Fila do operador depois do teste de 06/12/2026 (tarde)

Teste no Windows com os ossos seguindo os corpos: **"não percebi
atravessamentos agora"**, mas "longe do original ainda". O que ele apontou,
nas palavras dele, em ordem de menção:
1. Não tem todas as transições e posições mapeadas junto às animações
   ("melhorou mas ainda não tem").
2. Falta a fluidez do original.
3. Gráficos "parecem de PS2".
4. Shorts vazados: por baixo do short é tudo transparente; pôr uma bermuda de
   compressão por baixo.
Referências novas: 36 posições do Position Change do original em
`analysis/original_action_list/positions.json`; 463 capturas do original em
resolução cheia em `C:\Users\rodrigosimon\vigem\rec1` (fora do git).
Em andamento: segundo bloco do ragdoll (mãos/pés, atrito, caudas, pegadas,
medição de transições).

# Onde paramos (06/12/2026, tarde) — ler primeiro

Operador: jogabilidade 4/10; atravessamento e travas que não fecham em todas
as posições; quer o resultado do original e aceita trocar qualquer abordagem.

**Fatos medidos no original rodando** (detalhe em `docs/desempenho_corpos.md`,
quarta e quinta passadas): clipes e decodificador certos; sem IK separado
(pose do núcleo = alvo do ragdoll); o alvo se atravessa (45 cm) e o ragdoll
com colisão entre lutadores reduz a 9 cm, ficando a 3–4 cm / 5–7° do alvo;
gravidade −9,81 no mundo Havok.

**Estado do protótipo:** ragdoll com dobradiças do arquivo, rótulas no resto
(cones removidos hoje: contradiziam a medição), raiz por keyframe, 5 quadros
de snap por técnica, alívio, atrito 0. Sobreposição 467 cm contra 1.524 dos
clipes (razão 0,31; original 0,21). Suíte de corpo passa; nada validado no
Windows desde a troca; nada commitado.

**Próximos passos, em ordem:**
1. Tirar o IK das pegadas (`LimbDepenetration.hold_grips`): o original não
   tem essa etapa e ela aumenta a sobreposição (1.524 → 1.771). Medir com e
   sem (a ferramenta `measure_body_overlap.gd` aplica o IK por conta própria,
   linha 57: parametrizar).
2. Gravidade e chão nos corpos; atrito lido do `sys/ragd`.
3. Medir no protótipo a mesma tabela do original (desvio por grupo de corpo
   contra o alvo) e calibrar o Jolt até bater: 3–4 cm, 5–7°, razão 0,21.
4. Só depois: grafo de posições (aperto com RS, raspagens, desfechos de
   finalização) com a captura dirigida no original.
- `analysis/original_action_list/`: transcrição parcial dos menus do original
  (posições de chão do Position Change); utilidade secundária.

# Original jogável e legível: versão nativa (06/12/2026, manhã)

- **`360recomper/UFC3ReX` v1.2.2** (recompilação estática do jogo, não
  emulação; zip sha256 `0de06225…476e56`) em
  `C:\Users\rodrigosimon\UFC3-Recomp\UFC3-Recomp-v1.2.2`. Roda em velocidade
  cheia na máquina do operador. Memória do jogo no mesmo lugar do Xenia
  (hóspede + `0x100000000`, processo `ufc3.exe`).
- Captura: `XENIA_DIR=<pasta> XENIA_PROC=ufc3 python3 -m
  tools.xenia.sample_fighters analysis/motion_assets/xenia_runtime/session3 570`
  (alvo do ragdoll, corpos, esforço e filtros a cada ~5 s + retratos da
  memória com os lutadores engajados). `session3` tem 10 min de free practice.
- **Observado pelo operador jogando o original** (a conferir com dados):
  segurar RS → ou ← fecha o cadeado da guarda fechada e da meia guarda, e dá
  mão com mão nas posições de domínio; raspagens de meia guarda; single leg
  sem grade; toda finalização que falha termina em reposição de guarda,
  inversão ou raspagem do oponente; nenhum atravessamento nem giro.
  Avaliação dele: o protótipo está "muito longe" disso.
- **Eu dirijo o jogo** (autorizado pelo operador em 06/12): driver ViGEmBus
  1.22.0 instalado; `tools/xenia/pad.ps1` cria um controle de Xbox virtual e
  executa passos escritos em `C:\Users\rodrigosimon\vigem\pad_cmd.txt`
  (formato no cabeçalho do script; cliente .NET em `vigem\client`);
  `tools/xenia/shot.ps1` salva um PNG só da janela do jogo (PrintWindow).
  **Funciona (06/12, confirmado sozinho até o free practice):** iniciar o
  alimentador (`powershell -File pad.ps1 -Dll …\Nefarius.ViGEm.Client.dll
  -Commands …\pad_cmd.txt`), abrir `ufc3.exe`, e usar
  `tools/xenia/act.sh "<passos>" [espera] [png]`. Armadilhas: o jogo só lê o
  controle com a janela em foco (`focus.ps1`, toque de ALT antes); o DualSense
  do operador precisa estar desligado (vira jogador 2 e mistura entradas); na
  biblioteca os métodos são `SetButtonState`/`SetAxisValue`/`SetSliderValue`
  da interface `IXbox360Controller` e nada sai sem `SubmitReport`. Caminho:
  Start → A → A → menu principal, ↑↑ = Tutorial → Practice → A×5 (padrões).
  Pausa do free practice: **Action List** (comandos por posição, "1/86"),
  **Position Table**, **Position Change** (põe os dois em qualquer posição). Com o coletor de memória fecha o ciclo
  comando → tela → poses sem o operador jogar.
- **Próximo:** terminar a análise alvo × ragdoll de `session3`; depois
  registrar, com o jogo rodando, qual ação/clipe cada comando dispara
  (despacho `0x82e74ee0`) para montar a lista do que falta no protótipo.

# Referência em execução: Xenia (06/12/2026)

O operador vê atravessamento e travas que não fecham em todas as posições.
Medições e hipóteses em `docs/desempenho_corpos.md` ("Terceira passada"): os
clipes crus não encaixam sozinhos; falta saber se é decodificação ou se o
original fecha tudo em execução.

- **Xenia Canary** (`02d2cb5`, sha256 do zip `1adbb2c1…`) em
  `C:\Users\rodrigosimon\xenia-canary` (portátil) abre a ISO e chega à luta
  na Iris Xe, muito lento mas jogável.
- Memória do jogo: endereço do hóspede + `0x100000000` no processo
  `xenia_canary.exe`. `tools/xenia/dump.ps1 -Ranges "82000000:40,…" -Out f`
  lê faixas; `scan.ps1` copia as páginas existentes de um intervalo (o heap
  físico fica em `0xA0000000–0xC0000000`).
- **Observado em execução:** `0x8333a0dc` = 1 (a chave global do ragdoll).
  Corpos `hkpRigidBody` achados pelo ponteiro de nome em `+120`
  ("Ragdoll_Bip …"), rotação em `+0xf0`, posição em `+0x120`, como no arquivo.
- **Capturado (06/12, 00:09–00:15):** 5 min do free practice do original,
  corpos dos dois lutadores ~1 vez por segundo
  (`analysis/motion_assets/xenia_runtime/poses.jsonl`, coletor
  `python3 -m tools.xenia.sample_ragdolls`, análise `overlap_of_capture.py`).
  O operador confirmou a leitura (clinch em pé, terceiro corpo = árbitro).
  Com as cápsulas do `sys/ragd`, **sem isenções**: sobreposição somada
  mediana 12,7 cm, p90 25 cm; par mais fundo mediana 3,8 cm, máx. 10 cm,
  quase sempre mão sobre tronco/cabeça. Mãos do mesmo lutador chegam a
  6–10 cm (origens dos corpos, ou seja, mãos fechadas). Deitado, a origem da
  pelve fica a 0,10 m do chão. Os nossos clipes crus dão 44–108 cm por
  posição e pegadas próprias abertas a 18–24 cm: **o que o original mostra
  não é o que nós mostramos.** Falta separar decodificação de correção em
  execução: ler também a pose-alvo (antes do ragdoll) no mesmo instante.
- **Antes disso, não capturado:** nenhuma pose em luta. O primeiro retrato pegou só os
  moldes em pose de repouso e o coletor por varredura completa era lento
  demais (uma amostra em minutos); o emulador foi fechado antes.
- **Próximo passo:** abrir o Xenia, achar os corpos uma vez durante a luta e
  depois ler só esses endereços (milissegundos) enquanto o operador joga uma
  luta; comparar com os nossos clipes osso a osso; achar também as matrizes de
  osso mostradas. Plano B: executar a rotina de amostragem do jogo isolada.
- O ragdoll simulado continua ligado no protótipo e desfaz pegadas que o IK
  fecha; decidir depois da captura se fica.

# Ragdoll do original simulado (05/12/2026, segunda parte)

Pedido do operador: acabar com o atravessamento, "quero que seja o original".

- O original mostra um ragdoll Havok dinâmico que persegue o clipe e colide
  com o do outro lutador. Agora o protótipo faz o mesmo sobre o Jolt:
  `RagdollBodies` + `RagdollShapes`, dados de `sys/ragd`
  (`tools/export_ragdoll.py`). Evidência, fórmula, números e lacunas em
  `docs/desempenho_corpos.md` ("Décima segunda rodada").
- Corrigido: grupos de isenção 253/254 com braços e pernas trocados.
- Removidos `TrunkContact`, `SegmentContact` e os empurrões calibrados.
- Medição: `godot --headless --path godot -s tools/measure_body_overlap.gd`.
- **Pendente:** validação visual no Windows (nada foi visto rodando); limites
  angulares das juntas; alívio `0x82be4080`; condição `0x82b97648`;
  autocolisão e gravidade; `CafPhysique.contact_scales` ficou sem uso.
- Armadilha do Godot 4.7.2: constante `Array[PackedInt32Array]` devolveu lixo
  ao ser lida (ver `ContactPairs.GROUP_PARTS`).

# Conexões, lados e encadeamento revisados (05/12/2026)

Pedido do operador: conexões mais fluidas, sem parar no idle entre uma técnica
e outra; espelhamento coerente; passagens de guarda e posições sem saída.

- **Encadeamento:** o original libera o lutador no evento `0xf4` do clipe,
  antes do fim. `ChainWindow` usa esse quadro: um comando guardado durante a
  transição começa ali. Evidência e lacunas em `docs/grappling.md` ("Árvore de
  decisão e janela de encadeamento"); recorte `chain_window_probe`.
- **Lados:** pares espelhados em RS → / RS ←; as setas trocam quando a posição
  está espelhada. `docs/controles.md`.
- **Passagens:** as rotas originais de quem está por cima de uma guarda agora
  aparecem como "Pass the Guard -> …", para os dois lados.
- **Grafo:** `godot --headless --path godot -s tools/dump_position_graph.gd`
  lista posição, papel, entrada, clipe, destino e lado.
- **Conferido:** as rotas curadas batem com o lado e o papel medidos em
  `original_routes.json`. O catálogo do original (sem grade e sem golpes) não
  tem aresta `_00` de chão que falte no jogo.
- **Posições com poucas saídas são assim no original:** S-mount por cima (só
  volta à montada), borboleta por baixo (só fecha a guarda), costas em pé por
  baixo (só gira para a dupla esgrima), costas por cima (só solta para a
  tartaruga, um clipe por lado). Dar mais saídas a elas é design próprio.
- **Ficam de fora:** `MC103` (em pé → costas em pé), `MD100` (em pé → 100 kg)
  e `MC102` (guilhotina em pé) começam com os dois já agarrados e precisam de
  entrada solo; as contra-quedas de clinch são resposta do defensor.
- **Falta validar no Windows:** a emenda no `0xf4` (mistura de 16 quadros a
  partir da pose do corte) e as setas trocadas na posição espelhada.

# Aulas e HUD do tutorial refeitos (05/12/2026)

- **Aulas:**
  - 5 novas: bloquear passagem, reverter movimento, levantar, chaves de perna
    com a segunda página e estrangulamentos da gravata.
  - Nova categoria Defesa.
  - Textos atualizados para as mecânicas das Fases 3 a 5.
- **HUD:** cartão com chips de comando, navegador de aulas por categoria (◀ ▶) e
  Moves da pausa em abas.
- Detalhes em `docs/controles.md` ("Aulas e HUD refeitos").
- **Falta validar no Windows pelo operador:** legibilidade e tamanho do cartão.

# Progresso — Fases 0 a 7 do plano abaixo (05/12/2026)

Implementado sem commit; `./tools/test` (Python + suítes headless) no fim desta sessão.
**Falta validar no Windows**: bloqueio `_01`, reversão `_02`, escapes do defensor e os
desfechos do double leg só foram vistos em teste headless.

- **Fase 0 (modularização):** `godot/arena/grappling_arena.gd` caiu de 1.237 para 488 linhas sem
  mudar o comportamento. Os módulos novos ficam em `godot/arena/`:
  `arena_bout_flow.gd`, `arena_hud.gd`, `arena_setup.gd`, `transition_defense.gd`,
  `arena_controls.gd` e `arena_actions.gd`.
- **Fase 1 (alcance e condições):**
  - `ControlScheme`: `_goes_nowhere()` compara `then`; a chave usa `end_side()`.
  - Quedas ganharam a segunda página **L1 + L2 + RS**.
  - `tools/original_commands.py` mantém `K` e `N`..`R` no campo `condition`; `N`..`R` não geram
    técnica sem grade.
  - **Para o operador:** com `side_rel` na chave, a montada passa a ter dois movimentos para o
    mesmo destino, um por lado. Se confundir, volte a chave a ignorar o lado.
- **Fase 2 (finalizações):**
  - O importador lê também as arestas do catálogo `wdat` que nenhuma linha do `wazatbl` cobre
    (`catalog_commands`).
  - Ficam de fora:
    - linhas que não são `_00`;
    - laços;
    - saídas de `SUBMIT_`;
    - entradas de `NEUTRAL`, que precisam de entrada solo;
    - contra-quedas de clinch com `inverts_role`, que respondem ao ataque do outro e não são
      botão.
  - Resultado:
    - **385 comandos** (14 `K`);
    - `original_graph` com **556 clipes**;
    - **385 rotas, 355 jogáveis**.
  - Finalizações novas com nome e `pt_BR`: D'Arce, gogoplata da montada, Peruvian necktie,
    kneebar, heel hooks, Achilles e toe hold.
  - **Segunda página de finalização: L1 + L2 + ✕ △ ○ □** (`ControlScheme.SUB_SLOTS` com 8 slots).
    Com ela, nenhuma finalização jogável fica sem botão.
  - Clipe que a rota curada já toca não entra duas vezes (`_repeats_clip`; ex.: `HG200`,
    `10601`).
- **Fase 3 (double leg):** `DoubleLegFinish` escolhe o fim que segue o `FC000`. Encaixes medidos a
  partir do último quadro do `FC000`:

  | Qualidade (ataque − defesa, com stamina) | Clipe | Encaixe | Destino |
  | --- | --- | ---: | --- |
  | ≥ 0,25 (limpa) | `FC013` | 0,07 m | 100 kg |
  | ≤ −0,10 (disputada) | `FC011` | 0,03 m | meia colada |
  | entre os dois | `FC010` | 0,11 m | guarda fechada |

  Os limiares são de protótipo: o original lê a reação do defensor, e a regra exata não foi
  recuperada.
  - `FC030` (sprawl do original) começa a 0,30 m do `FC000`. O `MC101` continua.
  - `FC300`/`FC301` começam a 0,27–0,32 m e ficam de fora.
  - `FC302`/`FC32x`/`FC34x` não têm destino medido.
- **Fase 4 (saídas de finalização):**
  - Quando o defensor vence a disputa, toca o **escape dele** (`L?031`/`030`/`032`/`070`/`072`,
    tipo `D`, `OriginalRoutes.counter()`).
  - Exemplos: `LC031` → meia-guarda; `LH031`/`LF031` → 100 kg.
  - O ○ do atacante (`L?040`) só toca quando a posição não tem escape. Hoje isso acontece nas
    chaves de perna (kneebar, heel hooks, Achilles, toe hold).
  - Código: `ArenaActions.defender_escapes`.
- **Fase 5 (bloqueio e reversão):**
  - O preset `transition_defense` exporta `X_01`/`X_02` (600 clipes).
  - `godot/tools/measure_transition_defense.gd` grava `godot/assets/transition_defense.json`:
    151 transições, 147 bloqueios e 151 reversões, fim ≤ 0,30 m do idle. A ferramenta
    reaproveita `godot/tools/pose_fit.gd`.
  - O R2 toca o `_01` pareado e volta à posição.
  - **R2 com o RS inclinado** na primeira metade da janela toca o `_02` (custo dobrado). O
    defensor passa a ser o autor da transição e termina onde a medição indica.
  - A CPU reverte quando sorteia `reversal_chance`.
  - Sem `_01` medido, corta para o idle como antes.
  - Para o operador: o RS na reversão não escolhe a direção. Basta inclinar.
- **Fase 6 (posições de clinch):** não implementada; os dados contradizem a premissa.
  - Os `ED*`/`EE*` (Double Overhooks/Whizzer) começam em `CLINCH_MUE_CAGE` e
    `CLINCH_SINGLECOLLARTIE_CAGE`, ou seja, só existem na grade.
  - As linhas `B05`/`B07` do `wazatbl` não são de grappling.
  - Fora da grade, o catálogo não tem outro estado faltante além das finalizações da Fase 2.
- **Fase 7 (`SUBMIT_ISOLATION_*`):** o operador aprovou, mas não foi implementada porque os
  dados do original mostram que a fase não é usada. Verificado em 05/12/2026:
  - **`technique_graph.json`** (3.640 técnicas): nenhuma começa ou termina nos estados
    `400..453`. Por isso `grappling_catalog.json` tem 0 técnicas `submission_isolation`.
  - **`motion_leaves.json`**: nenhum clipe de animação da família `R`.
  - **`wazatbl000`**: há 364 linhas `R??` (`B0`/`S0`/`S1`/`T0`/`T1`/`D0`/`D1`/`D2`).
    - 355 delas não apontam para técnica alguma (`????????`).
    - As outras 9 são do `R03` (kimura da meia-guarda) e apontam para códigos `R0350000..R0350600`,
      que não são chaves de técnica do `wdat`.
    - As tabelas por lutador (`wazatbl001..999`) não têm nenhuma linha `R`.
  - **Leitura:** o código (`0x82ea22d8`, `0x82ea1d78`) existe, mas o jogo lançado nunca entra
    nesses estados; as finalizações vão direto para `SUBMIT_LINEAR` / octógono.
  - Implementar seria inventar mecânica e animação, contra a regra de fidelidade. Só faz
    sentido como design próprio, se o operador quiser.
- **Rotas retidas recuperadas** (pedido do operador, 05/12/2026): 383 das 385 rotas originais
  estão jogáveis.
  - O limite de encaixe no início passou de 0,30 m para 0,50 m. Acima de 0,30 m, a mistura é
    proporcional ao erro (`OriginalRoutes.blend_sec`: 16 quadros até 0,30 m; 0,45 m dá 24).
    Entraram:
    - quedas de clinch `11601`/`11603`/`11730`/`11731`/`12101`/`12113`/`14230`;
    - chaves de perna `HD251`/`HD253`/`28200`/`28201`/`29700`;
    - armbars das costas `34600`/`39100`;
    - `HK226`/`HK227`;
    - `HA222_01`/`HA223_01`/`HB224_01`/`HB225_01`/`HR221_01`/`HW221_01`. São comandos reais do
      original que ficam na mesma posição, não bloqueios.
  - Levantar do chão (`HA224`/`HG226`/`HJ226`) aceita até 0,50 m no fim, porque termina em pé e a
    movimentação absorve a diferença. A mistura para o idle também fica mais longa
    (`settle_sec`).
  - Levantar passou a ser **○** ("sair") por baixo, quando o ○ está livre
    (`OriginalRoutes.stands_up`). Por baixo da montada havia 9 movimentos para 8 direções.
    Efeito colateral: como outras saídas, o levantar não pode ser bloqueado pelo R2.
  - `run_original_routes_tests`: as 269 emendas medidas continuam abaixo de 0,25 m.
  - Ficam de fora duas rotas:
    - `59000_00`: já está no jogo pela rota curada com a entrada solo `59000_10`.
    - `DB250_00`: no primeiro quadro, o defensor já está caído (0,82 m da base em pé). É ataque a
      adversário derrubado (striking), fora do escopo.
  - **Validar no Windows:** a mistura mais longa dessas rotas.

---

# Retomada — auditoria REA e plano de implementação dos movimentos e conexões sem grade (05/12/2026)

Auditoria estática no binário Xenon (`default.xex`, SHA-256 `39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8`, ISO SHA-256 `227cf4fe6c2a36857fe654d3c8413dd20a83eb1493d53f2e8a4ef469f56812dd`) com **REA 6.8.0 + Ghidra 12.1.3** (`PowerPC:BE:64:Xenon`), excluindo grade (`*_CAGE` e condições `'F'..'I'` em `0x82db1918`) e striking/atordoamento (`*STRIKE*`, `*ROCKED*`, `DOWN`, `PIYORI`, `DAMAGE`, condições `'L'`, `'M'`, `'S'` em `0x82db0a28`). Evidências completas em [movimentos_faltantes_rea.md](movimentos_faltantes_rea.md) e nas sondas `analysis/motion_assets/grappling_gap_probe` (`ev_ef3722f8f9c82aeb0c226734f0046d16a6d997ef892056e72d3f7e3a45c6f0c6`) e `analysis/motion_assets/grappling_cond2_probe` (`ev_68f4cd19e4d101a838edfe443fd189660f12eec47fb965d12eb9e73385a38e16`).

## Diagnóstico consolidado (sem grade e sem striking)

- **Estados base (`0x83334570`):** **48 de 88** alcançáveis no controle (**40 ausentes**: 27 `SUBMIT_ISOLATION_*`, 8 posições de clinch/sprawl em pé e 5 estados `SUBMIT_LINEAR_*` distintos).
- **Arestas `wdat` únicas `(origem, clipe, destino)`:** **187 de 423** alcançáveis no controle (**236 ausentes**: **42** já entram em `OriginalRoutes.merge()` mas caem em `ControlScheme.layout()`, e **194** ainda não estão nas rotas Godot).
- **Conexões distintas `estado_origem -> estado_destino`:** **121 de 206** presentes (**85 ausentes**).

### O que falta implementar

1. **Mecânicas sistêmicas de conexão identificadas no REA:**
   - **Bloqueio pareado (`_01`) e reversão ativa de transição (`_02`)** (`0x82dc9680`, `0x82db7ef0`, `0x82dcf808`, `0x82e62378 -> 0x82e61fa8`): hoje `_defend_active_transition` corta para o idle sem tocar `_01` (`HA200_01`, `HD201_01`, `HG203_01`…) e não implementa contra-raspagens/reversões `_02` (`HA200_02`, `HA202_02`, `HD201_02`, `HG200_02`, `HJ228_02`, `CB501_02`, `CG501_02`…).
   - **Condições `wazatbl` sem grade omitidas por `tools/original_commands.py`** (`0x82d83d48`, `0x82db0a28`, `0x82dc8048 -> 0x82dc21c8`): `'K'` (`0x14`, lado/simetria `*(+0x3c7c) == 1`, que habilita 20 linhas de chão/finalização em `wazatbl000`) e `'N'..'R'` (`0x17..0x1b`, postura/base `0x72f0`/`0x72f4` no clinch).
   - **Desfechos ramificados do Double-Leg e Sprawl dedicado** (`0x82c8ad30`, `0x82e47318`, `0x82dbff70`): variações `FC011`/`FC300`/`FC301` (meia colada), `FC013`/`FC015`/`FC320` (100 kg), `FC322` (norte-sul), `FC302`/`FC340` (tartaruga), `CH000_00`/`CH002_00` (costas em pé) e sprawls `FC030_00`/`FC130_00`/`FA200_00`.
   - **Saídas de escape/inversão pós-minigame de finalização** (`0x82e32af8`): separar soltura voluntária do atacante (`L?040_00`) da vitória do defensor (`L?030`/`L?031`/`L?032`/`L?070`, ex.: escapar de armlock/triângulo/omoplata passando para 100 kg via `LH031`/`LF031`/`LS031`, virar por cima do armlock da montada via `LD031`, raspar de omoplata para as costas via `LS070`, avançar da americana via `LW070`/`LX070`).
   - **Fase `SUBMIT_ISOLATION_*` (`400..453`, `0x82ea22d8`):** 27 estados pré-minigame de isolamento de membro/pescoço (avaliar conveniência de design).

2. **Posições sem grade ausentes:**
   - `CLINCH_D_OVER` (`B05`, Double Overhooks, `ED*`), `CLINCH_L_OVER` / `CLINCH_R_OVER` (`B07`, Overhook / Whizzer, `EE*` com quedas de quadril e Flying Armbar `EE800_00`), `CLINCH_DOUBLELEG` (`120/121`), `CLINCH_L_UNDER` / `CLINCH_R_UNDER`, `CLINCH_R_SCT` e `SPRAWL` em pé (`10`, `A03`). *(Crucifixo `GC*` e single-leg `EL*` permanecem fora por decisão anterior do operador.)*

3. **Finalizações e encadeamentos sem grade ausentes ou fundidos:**
   - **D'Arce Choke** (`SUBMIT_LINEAR_DARCECHORKE`, `LU*`: `HD252_00` da meia-guarda, `HE251_00` da meia colada);
   - **Separação do Front Headlock (`GROUND_SPRAWLNORMAL`):** **Anaconda Choke** (`LT*`), **Peruvian Necktie** (`HR251_00`, `HR252_00`, e `HT252_00` da tartaruga -> `LZ*`), **Arm-In Guillotine** (`35701_00` -> `KG*`) e **Guilhotina** (`HR250_00`/`35700_00` -> `LJ*`);
   - **Gogoplata da Montada** (`SUBMIT_LINEAR_GOGOPLATA_FROM_A`, `KH*`: `HJ252_00`, condição `'K'`);
   - **Chaves de perna por cima na meia-guarda (condição `'K'`):** **Kneebar** (`HD251_00`), **Toe Hold** (`HD253_00`) e **Achilles Lock** (`29700_00`);
   - **Armbars faltantes:** por baixo na meia-guarda (`HD260_00`, `'K'`), na montada colada (`32600_00`/`32601_00`) e nas 3 variantes de costas (`33700_00`, `34600_00`, `39100_00`); por cima nas 3 variantes de costas (`HM251_00`, `HP251_00`, `HZ251_00`), norte-sul (`HQ251_00`), 100 kg (`31201_00`) e montada colada (`HK251_00`, mais Kimura `HK250_00`);
   - **100 kg / Costas / Tartaruga / Em pé:** Katagatame do 100 kg (`HG251_00`), Guilhotina do 100 kg (`31200_00`), Arm-Trap RNC da tartaruga (`HT253_00`), Piggyback Choke no chão (`33701_00`, `36701_00`), entradas em pé (`MC102_00` Guilhotina, `59001_00` Heel Hook);
   - **Encadeamento (`L?060_00`):** Kimura do 100 kg -> Armbar (`LL060_00`).

4. **Conexões de posição (quedas, raspagens e levantadas) ausentes ou descartadas:**
   - **Quedas e contra-quedas do clinch:** `CLINCH_OVERUNDER` (`12131/33/38/39/40_00`), `CLINCH_D_UNDER` (`11631/33_00`, `11730/31_00`), `CLINCH_BODYLOCK` (`14100/03/04/31/32_00`), `CLINCH_BACK` (`13130_00`), `CLINCH_L_SCT` (`10631_00`), e em pé `MC103_00` (`NEUTRAL -> CLINCH_BACK`) / `MD100_00` (`NEUTRAL -> GROUND_SIDECTRL`).
   - **Raspagens, reposições e levantadas de chão:** `GROUND_MOUNT` baixo (`HJ225_00` borboleta, `HJ226_00` levantada, `HJ228_00` raspagem guarda aberta, `HJ229_00` raspagem guarda fechada), `GROUND_RUBBERGUARDCLINCH` (`HW223_00` raspagem montada, `HW220_00` guarda fechada), `GROUND_BUTTERFLYGUARDCLINCH` (`HV220/221_00`), `GROUND_SALLAVERYCLINCH` (`HX222_00`), `GROUND_SIDECTRL` (`HG226_00` levantada), `GROUND_SPRAWLNORMAL` (`HR223_00` inversão 100 kg) e `GROUND_OPENGUARD` (`HA224_00` levantada, erro atual `0,407 m`).
   - **42 rotas descartadas em `ControlScheme.layout()`:** inversões onde muda `then` para o mesmo `next` ou colidem com `escape` (`HD224_00`, `HQ225_00`, `HK225_00`, `HM223/HP223/HZ223_00`, `HR222_00`, `HT224_00`, `HW222_00`, `CA511/512_00`, `CD512/514_00`, `CB511_00`, `CG510_00`, `HG221/223/224_00`) e slots secundários (`CB800_00`, `CE800_00`, `HR251_00`).

---

## Plano de Implementação para as Próximas Sessões

Regras transversais: **exclusivo para controle DualSense** (zero atalhos de teclado), cada arquivo novo ou editado **abaixo de 500 linhas** (`AGENTS.md`), testes unitários/headless escritos junto com cada fase e validação visual no Windows registrada ao final.

### Fase 0 — Modularização de `grappling_arena.gd` (< 500 linhas)
- **Objetivo:** quitar o débito de tamanho de `godot/arena/grappling_arena.gd` (1.237 linhas) antes de plugar novos fluxos de defesa, reversão e finalização.
- **Entregas:**
  - Extrair de `grappling_arena.gd` módulos focados (4–20 linhas por função): ciclo de rounds/cortes e saída de área, alinhamento/execução de clipes pareados e despacho de defesa/finalização.
  - Garantir zero mudança comportamental com as suítes existentes (`python3 -m unittest discover -s tests` e suítes headless do Godot).

### Fase 1 — Destravamento do `ControlScheme` + Extração das Condições `'K'` e `'N'..'R'`
- **Objetivo:** recuperar imediatamente as **42 rotas já mescladas** e as **20+ rotas de chão/clinch** ocultas pelas condições sem grade em `wazatbl`.
- **Entregas:**
  1. Em `godot/arena/control_scheme.gd` e `godot/arena/grappling_arena.gd`:
     - Comparar `then` em `_goes_nowhere()` para que uma raspagem/inversão (`then = "A"`) não seja suprimida pelo `escape` (`then = "B"`) que leva ao mesmo estado;
     - Unificar `side` / `side_rel` na chave `seen` de `layout()`;
     - Habilitar a 2ª página de quedas (`L1 + L2 + RS`) em `_place()` e `_flick_move()` (hoje `and not l2` bloqueia `page = 1` de `TAKEDOWN`).
  2. Em `tools/original_commands.py`:
     - Incluir `campo_c[0]` em `{'0', 'K', 'N', 'O', 'P', 'Q', 'R'}` (mantendo `'F'..'I'` de grade e `'L'`, `'M'`, `'S'` de rocked excluídos) com metadado de condição;
     - Rodar `tools/measure_original_routes.gd` para atualizar `godot/assets/original_routes.json` e regenerar `docs/comandos_originais.md`.
  3. **Testes:** regressões em `tests/` para o filtro de condições de `original_commands.py` e testes GDScript para `ControlScheme.layout()` garantindo que inversões (`HD224`, `HQ225`, `HK225`, `HM223`…) e `L1 + L2 + RS` fiquem alcançáveis no controle.

### Fase 2 — Finalizações Sem Grade Faltantes, Separação do Front Headlock e `LL060_00`
- **Objetivo:** fechar todo o catálogo de finalizações sem grade e suas regras por federação.
- **Entregas:**
  1. Exportar por `tools/export_paired_motion_library.py` uma biblioteca `res://assets/motion_extra/missing_submissions.res` (registrada em `ExtraMotion` e `SubmissionFinish`) contendo idles `L?000_00`, entradas, finalizações `L?020_00`, solturas `L?040_00` e `LL060_00`.
  2. Criar/conectar estados distintos em `grappling_routes.gd`, `original_routes.gd`, `submission_finish.gd` e `RouteTags`:
     - `SUBMIT_LINEAR_DARCECHORKE` (`HD252_00`, `HE251_00` -> `LU000`/`LU020`/`LU040`);
     - Separar em `GROUND_SPRAWLNORMAL`: Guilhotina (`HR250_00`/`35700_00` -> `LJ*`), Arm-In Guillotine (`35701_00` -> `KG*`), Peruvian Necktie (`HR251_00`/`HR252_00` + `HT252_00` -> `LZ*`) e Anaconda (`LT*`);
     - `SUBMIT_LINEAR_GOGOPLATA_FROM_A` (`HJ252_00` -> `KH*`), `SUBMIT_LINEAR_HOLD_ARM_TRIANGLECHOKE` do 100 kg (`HG251_00` -> `LC*`), Kneebar/Toe Hold/Achilles da meia-guarda (`HD251_00`, `HD253_00`, `29700_00`), Armbar por baixo na meia (`HD260_00`), Armbars das costas/norte-sul/100 kg/montada colada, Arm-Trap RNC (`HT253_00`), Piggyback (`33701_00`, `36701_00`), entradas em pé (`MC102_00`, `59001_00`) e encadeamento `LL060_00` (`SUBMIT_KIMURA_SIDE -> SUBMIT_ARMBAR_MOUNT`).
  3. Atualizar legalidade/faltas em `IbjjfScoring` / `AdccScoring` (ex.: heel hook/toe hold/kneebar conforme regulamento), pesos da IA (`OpponentBrain`, `BoutSim`) e traduções em `pt_BR.po`.
  4. **Testes:** cobertura de cada entrada -> idle -> tap (`L?020_00`) -> release (`L?040_00`) e regras de falta IBJJF/ADCC.

### Fase 3 — Raspagens, Levantadas, Quedas/Contra-Quedas do Clinch e Ramificações de Double-Leg
- **Objetivo:** completar as 85 conexões `estado -> estado` ausentes entre posições já existentes.
- **Entregas:**
  1. Exportar `res://assets/motion_extra/missing_transitions.res` via `tools/export_paired_motion_library.py`.
  2. Conectar e medir erro de pose (`<= 0,30 m`, usando `MirrorBaker` onde necessário) para:
     - Chão: `HJ225_00`, `HJ226_00`, `HJ228_00`, `HJ229_00` (`GROUND_MOUNT` B), `HW220_00`, `HW223_00` (`GROUND_RUBBERGUARDCLINCH`), `HV220_00`, `HV221_00` (`GROUND_BUTTERFLYGUARDCLINCH`), `HX222_00` (`GROUND_SALLAVERYCLINCH`), `HG226_00` (`GROUND_SIDECTRL`), `HR223_00` (`GROUND_SPRAWLNORMAL`) e ajuste de `HA224_00` (`GROUND_OPENGUARD -> NEUTRAL`);
     - Clinch e em pé: `13130_00`, `14100/03/04/31/32_00`, `11631/33_00`, `11730/31_00`, `10631_00`, `12131/33/38/39/40_00`, `MC103_00`, `MD100_00`;
     - Ramificações de Double-Leg (`FC011`/`FC300` meia colada, `FC013`/`FC320` 100 kg, `FC322` norte-sul, `FC302` tartaruga e sprawl dedicado `FC030_00`) selecionadas por direção/qualidade da entrada (`StandingRange` / atributos).
  3. **Testes:** verificação automática de continuidade de pose (`start_error_m` / `end_error_m`), inversão de papel (`blue_track`) e pontuação IBJJF/ADCC/UFC BJJ (quedas, raspagens e levantadas).

### Fase 4 — Saídas Diferenciadas de Finalização (`0x82e32af8`: Soltura vs. Escape com Inversão)
- **Objetivo:** reproduzir a diferença entre o atacante largar a posição (`○` -> `L?040_00`) e o defensor vencer a disputa (`meter <= -100` -> `L?030`/`L?031`/`L?032`/`L?070`).
- **Entregas:**
  - Novo módulo `godot/arena/submission_exit.gd` mapeando por estado `SUBMIT_*` o clipe e `then` do **escape do defensor** (`LH031_00`/`LF031_00`/`LS031_00 -> GROUND_SIDECTRL`, `LD031_00 -> GROUND_SIDECTRL`, `LS070_00 -> GROUND_BACKSIDECTRL`, `LJ031_00`/`LM031_00 -> GROUND_OPENGUARDCLINCH`, `LW031_00`/`LX031_00 -> GROUND_HALFGUARD`, etc.), separado do slot `escape` (`○`) do atacante.
  - Exportar os clipes `L?031`/`L?032`/`L?070` correspondentes e pontuar inversão/fuga conforme regulamento ativo.
  - **Testes:** simulação de `result == "escape"` vs. botão `○` para atacante Azul e Vermelho verificando estado final e `blue_track`.

### Fase 5 — Bloqueio Animado (`_01`) e Reversão Ativa de Transições (`_02`) (`0x82dc9680` / `0x82e62378`)
- **Objetivo:** substituir o corte seco de bloqueio pela animação pareada `_01` e implementar contra-raspagens/inversões de timing `_02`.
- **Entregas:**
  - Exportar variantes `_01` (bloqueio) e `_02` (reversão) das transições principais de chão e clinch (`HA200`, `HA202`, `HD201`, `HD203`, `HG200`, `HG201`, `HG203`, `HJ201`, `HJ228`, `HK220`, `CB501`, `CG501`…).
  - Novo módulo `godot/arena/transition_defense.gd`:
    - `R2` simples na janela de defesa toca `<clip>_01` (retornando ao estado de origem ao fim do clipe, ou fallback limpo caso `_01` não exista);
    - `R2 + flick RS` na subjanela de reversão (dependente de atributos/estamina e trait `SCRAMBLER`/`SWEEPER`) dispara `<clip>_02` ou a contra-rota mapeada em `0x82e61fa8`, invertendo a posição.
  - Atualizar `OpponentDriver` para defender com `_01` e tentar reversões ocasionais em níveis altos, mais nova aula em `PracticeCoach` (Learn to Play).
  - **Testes:** testes determinísticos de janela de bloqueio vs. janela de reversão, consumo de estamina e troca de `blue_track`.

### Fase 6 — Novas Posições de Clinch Sem Grade (`CLINCH_D_OVER`, `CLINCH_L_OVER`/`R_OVER`, `CLINCH_DOUBLELEG`, `UNDER`, `SPRAWL`)
- **Objetivo:** incorporar as famílias `ED*` (Double Overhooks) e `EE*` (Overhook / Whizzer) e estados intermediários em pé.
- **Entregas:**
  - Exportar idles (`ED010`, `EE010`, etc.), passos pareados em `ClinchWalk` (`x020`–`x033`), pummeling para/de `CLINCH_OVERUNDER`, `CLINCH_MUE` (`EE551_00`, `EE561_00`) e `CLINCH_L_SCT` (`ED530/531/540/541_00`), quedas de quadril/whizzer e `EE800_00` (Flying Armbar).
  - Integrar em `OriginalCameraShots`, `ControlScheme`, `OpponentBrain`, `BoutSim` e aulas de clinch/judô do `PracticeCoach`.
  - **Testes:** alcançabilidade a partir de `NEUTRAL`/clinches vizinhos, caminhada com LS, quedas e simulação da IA.

### Fase 7 (Decisão de Design com o Operador) — Isolamento Pré-Minigame (`SUBMIT_ISOLATION_*`)
- **Objetivo:** validar com o operador se vale introduzir um estágio curto dos 27 estados `SUBMIT_ISOLATION_*` (`0x82ea22d8`: quebrar pegada vs. avançar para o minigame ou encadear `T0/T1`) ou manter a entrada direta em `SubmissionOctagon` calibrada por `SubmissionProfile`.

---

# Retomada — carreira: fadiga contínua, caixa de entrada, My Fighter e contratos UFC BJJ (05/12/2026)

Continuação da sessão do Codex `01a243f0-05cf-70b0-9562-9dfed08079e8` (pós-commit `823ec1b`).
Passou nas suítes headless e **falta validar no Windows**:

- **Fadiga:** não zera no fim do mês; fica entre **1 e 100** e causa lesão ao
  atingir **100** (`CareerWeek`, `CareerState`).
- **Notícias e caixa de entrada (`Office`):** o feed exibe apenas patrocínios,
  convites e resultados de competições (limpando mensagens pessoais/lesões/compras
  em saves antigos). Lista com rolagem por ↑/↓; **✕** expande a notícia inteira
  no painel superior mantendo o foco; cartão da Central renomeado para
  **News & Invites**. Convites vencidos ou duplicados expiram pelo calendário;
  convites do UFC BJJ usam a logo do UFC BJJ e os de patrocínio usam a marca do
  patrocinador.
- **My Fighter:** abre direto no editor de lutador, e **Gear** tem apenas
  **Rash Guard** e **Shorts** (◀/▶ alterna entre o padrão e os kits comprados).
- **UFC BJJ Fight Night e elenco:** convite avulso (contrato de **1 luta**,
  mantendo status de agente livre) exige **ouro classificatório** (UFC BJJ Open,
  Grand Slam IBJJF ou ADCC Trials/Mundial) + 3 finalizações + 3 eventos + 1.000
  de hype. Aceitar já confirma a luta no calendário (`FIGHT CONFIRMED`), estorna
  inscrições futuras e bloqueia qualquer Open (IBJJF, ADCC e UFC BJJ) e eventos
  do ADCC até o evento terminar. O contrato exclusivo de elenco (4 lutas) exige
  ouro classificatório + **2 vitórias em Fight Nights** + 2.500 de hype + 4
  vitórias, reserva os cards automaticamente e bloqueia Opens e ADCC.
  [modo_carreira.md](modo_carreira.md) · [regras_ufc_bjj_opens.md](regras_ufc_bjj_opens.md#carreira-0305122026).

---

# Retomada — terceira rodada: passos no clinch, double leg em três clips, meia-lua (04/12/2026)

Retorno do operador sobre a rodada de 03/12: controles "super intuitivos" e
quedas de judô "perfeitas". Corrigido nesta rodada, **falta validar no Windows**:

- **Clinch:** LS toca os passos em dupla do original (`x020`–`x033`), os pés
  andam. Conferir os quatro sentidos e o encadeamento.
- **Double leg:** `40000_00` (até o quadro 28) → `FC000_00` → `FC010_00`, na
  guarda fechada. Conferir se lê como entrada nas pernas e o recuo quando o
  tiro sai de perto.
- **Distância:** meia-lua de três segmentos sob os pés do jogador
  (clinch · double leg · kani basami). Prompts de comando na tela removidos.
- **Kani basami:** novo nome da entrada antes chamada Imanari roll.
- **Lista de aulas:** não pausa mais o jogo.
- **Finalização:** roçar não conta mais (menos de 20% de sobreposição: sem
  barra para o atacante, defensor recupera a 50%). Conferir se finalizar não
  ficou difícil demais. O alvo encolher ficou para depois, por decisão do
  operador. [finalizacoes.md](finalizacoes.md#roçar-não-conta-04122026).
  [controles.md](controles.md).

---

# Retomada — controles refeitos, double leg pelas pernas, judô, aulas e convite do UFC BJJ (03/12/2026, noite)

Segunda rodada do dia, sobre o retorno do operador. Tudo passou nos testes
headless e **falta validação visual no Windows**:

- **Controles:** um esquema só (`ControlScheme`): RS muda de posição, L2 + RS
  derruba, L1 + botão finaliza, ○ solta, RS ↓ puxa guarda, □ / △ pegam em pé.
  Prompts sempre na tela (`MovePromptHud`). Conferir se quatro direções bastam e
  se os prompts não poluem. [controles.md](controles.md#esquema-de-controles-refeito-em-03122026).
- **Double leg:** `40000_00` → `FC300_00` (pelas pernas, termina na meia-guarda
  com a cabeça controlada). Conferir a emenda do tiro solo com o `FC300`.
- **Judô:** o-goshi e ouchi gari no over-under, osoto gari no collar tie, tani
  otoshi pelas costas. Nomes vindos da cinemática: conferir se parecem o que o
  rótulo diz. Sobram exportados sem rota: `12103`, `12111`, `13100`, `13101`,
  `11700`, `11701`, `FD002`.
- **Snapdown:** não existe no original; rota e aula removidas.
- **Clinch:** LS anda com a dupla. Os pés não andam (sem clip original de
  passada em clinch identificado).
- **Distância:** três barrinhas sob os pés de Red no lugar do painel e do arco.
- **Learn to Play:** 27 aulas em quatro blocos, com raspagem de meia, fuga da
  montada, inversão da tartaruga e fuga das costas. Crucifixo fora do jogo.
- **Carreira:** UFC BJJ Opens nos meses ímpares; convite para o Fight Night com
  3 finalizações, 3 eventos e 1000 de hype (protótipo).
  [regras_ufc_bjj_opens.md](regras_ufc_bjj_opens.md#carreira-03122026).
- Pendências: `grappling_arena.gd` está com 1.200 linhas (limite do guia: 500);
  a suíte completa `./tools/test` ainda não rodou de uma vez só.

---

# Retomada — entradas em pé, medidor, perfil de finalização, UFC BJJ Opens e Learn to Play (03/12/2026)

Tudo abaixo passou nos testes headless e **falta validação visual no Windows**:

- **Double leg e Imanari roll:** agora tocam a entrada solo original antes do
  clip em dupla (`40000_00` → `61200_00`; `59000_10` → `59000_00`). Conferir se
  o tiro sai em pé sem corte e se a emenda no quadro 22 / 20 não dá tranco.
  [controles.md](controles.md#medidor-de-distância-03122026).
- **Medidor de distância:** três faixas no canto inferior esquerdo e arco no
  tatame. Conferir leitura, posição e se o bônus de 4 quadros se sente.
- **Finalização:** `SubmissionProfile` (SPEED, POWER, EFFORT, GRIP) sobre a
  disputa de antes. Conferir se cansaço, força e posição se sentem sem tornar
  impossível. [finalizacoes.md](finalizacoes.md#perfil-da-disputa-03122026).
- **UFC BJJ Opens:** quinto cartão do EVENTS SHOWCASE (△ = final de ouro).
  Conferir cenário, luz e o octógono de 8 m. Falta: imagem do cartão, HUD
  próprio, carreira. [regras_ufc_bjj_opens.md](regras_ufc_bjj_opens.md).
- **Learn to Play:** 28 aulas (11 novas), cada uma abre com corte em tela preta
  no centro da arena. Conferir os botões escritos nas aulas novas. Quedas de
  judô: não identifiquei quais clips do original são arremessos de quadril;
  candidatos ainda não exportados: `12110`–`12113` (over-under) e
  `13100`–`13102`, `13130` (pelas costas).

---

# Retomada — Learn to Play, queda e finalização (03/12/2026)

Abrir Learn to Play e validar no DualSense: o cartão compacto no canto superior
direito, ◀ ▶ entre aulas e ▼ para a lista com ✓; a double leg com L2 + RS ↑
(clip `61200`, os dois começam em pé); a aula de norte-sul; e a disputa de
finalização, que agora depende da inclinação do RS, dos atributos e da estamina.
Conferir se finalizar e escapar ficaram possíveis sem ficarem fáceis contra uma
CPU melhor. Em pé, o RS só dispara a queda. [Mapa de controles](controles.md),
[ajuste do cursor](finalizacoes.md#velocidade-e-ajuste-do-cursor-adaptação-de-03122026).

---

# Retomada — camp e semana de competição

A agenda de competição tem três blocos de atividades e uma quarta entrada para
o evento. Continuar no resumo final abre a próxima semana. Validar esse retorno
no controle após eliminação e pódio.

---

# Retomada — patrocínios, resultados e camp (01/12/2026)

O Office ganhou painéis de acordos e histórico de lutas. Em Training, ✕ abre
o seletor do bloco com pesos e requisitos para trabalhos externos. Validar
no controle a navegação entre os blocos, os acordos e as páginas de resultados.
[Regras e valores da carreira](modo_carreira.md#patrocínios-resultados-e-atividades-do-camp).

---

# Retomada — traits, notas por área e IA por archetype (01/12/2026)

- **Traits:** 27, comprados com SP em TRAINING → TRAITS. Sobem a II e III com
  ações em luta oficial e nota 72 / 80. Até 5 equipados (2 + marcos). Saiu a
  escolha de trait da montagem.
- **Etiquetas:** cada golpe tem uma (queda, passagem, raspagem…), e a disputa
  usa a nota daquela área, com explosão e peso da posição.
- **IA:**
  - plano por archetype;
  - espera os 3 s para garantir pontos;
  - lê placar e relógio, adapta-se ao que falhou;
  - guarda fôlego para defender;
  - pensa ~1 s entre decisões.
- **Rivais da carreira:** archetype, notas e traits de verdade; as lutas entre
  eles na chave são simuladas por `BoutSim`.
- **Equilíbrio fechado:** os seis estilos vencem o campo entre 46% e 58%;
  cerca de 45% das lutas terminam por finalização (pedido do operador) e as
  outras por pontos, com placar apertado. Para
  isso: tabela de archetypes redistribuída, dificuldade por ação, IA que não
  entrega posição, raspagem para o 100 kg valendo só a raspagem, e IA lendo
  ~2,8 s entre decisões.
- **Pendente:**
  - o operador validar no controle a IA paciente (`OpponentBrain.read_pace`
    = 14) e as passagens mais difíceis;
  - confirmar a leitura da regra da raspagem para o 100 kg.
- **Regras revisadas:**
  - **IBJJF**, pelo livro v6.1: triângulo de corpo, queda para o front
    headlock, posição largada, saída de área, fuga de finalização, "Lute!";
  - **ADCC**, pelo guia secundário (o site oficial bloqueou a leitura);
  - **UFC BJJ**, pela página oficial: passagem, controle, puxada de guarda
    ilegal.

  Ver os três `docs/regras_*` / `adcc_*`. Pontos por luta: 4,4 → 5,3.

[traits.md](traits.md) · [ia_oponente.md](ia_oponente.md)

---

# Retomada — comparação de builds e badges

Fighter Build mostra os ganhos e perdas de peso, altura e distribuição e a
diferença nas 13 notas e tetos contra o mesmo estilo de físico neutro.
A escolha de um badge afeta a estamina nas lutas e acompanha o save.
[Efeitos dos badges](criar_lutador.md). Validação visual no controle pendente.

---

# Retomada — configuração física em New Career (30/11/2026)

CAF edita identidade, aparência e equipamento. New Career abre a configuração
do lutador antes da academia de origem, com prévia de notas, tetos e SP.
START CAREER confirma as escolhas. Continue preserva o físico anterior.
[Influência das medidas](criar_lutador.md). Validação visual no controle pendente.

---

# Retomada — progressão e tetos do CAF (30/11/2026)

O preço de cada +1 cresce com o investimento no atributo. Os seis arquétipos
têm tetos próprios nas 13 notas, usados no treino, no editor e na luta.
Os perfis antigos conservam os investimentos e passam a usar os novos tetos.
[Custos e exemplos por estilo](criar_lutador.md).

---

# Retomada — peso dos atributos nas ações (30/11/2026)

A vantagem posicional agora pesa mais no prazo para bloquear e na chance
de bloqueio da IA. A técnica específica reduz o gasto de estamina nas
transições, nos bloqueios e durante a disputa de finalização. As fórmulas
e um exemplo com 20 pontos de diferença estão em
[atributos de grappling](atributos_grappling.md). Falta avaliar o ritmo no controle.

---

# Retomada — vermelho de costas no em pé, dinheiro e nome do CAF (30/11/2026, noite, 3)

- **Vermelho de costas antes de atacar em pé (achado e corrigido).** Um ataque
  em pé do vermelho toca o vermelho na trilha A e o azul na B. Quando o golpe
  voltava ao em pé com as trilhas trocadas (saída da chave de pé `KJ030`;
  antes, soltar o single leg `EL700`), `StandingLocomotion._face_opponent`,
  que soma 180° ao vermelho por supor que ele está na trilha B, girava o
  vermelho de costas em 1,5 s (de 1,00 para −0,90). `_enter_idle_state("NEUTRAL")`
  agora volta o par para azul A / vermelho B. Teste em
  `run_body_lock_tests.gd`. O print do card do UFC BJJ no Showcase mostra esse
  estado e deve ser recapturado.
- **Dinheiro da carreira:** renda das aulas (`CLASSES YOU TEACH` = custo de
  vida + academia + $200), saldo nunca abaixo de zero, sem dívida.
- **"Free Agent" → nome do CAF** em notícias, manchetes e status.
- Chave de pé a partir do clinch: `CE800`/`CE810` testados; `13131` (costas em
  pé → kneebar, `inverts_role`) exportado em `leg_locks` e ligado como `sub_alt`
  de quem está na frente (`BOTTOM_TRANSITIONS["CLINCH_BACK"]`): a trilha B do
  clipe termina exatamente na trilha A do `LA000` (0,00 m).
- Card do UFC BJJ no Showcase recapturado offscreen (Xvfb, renderizador de
  compatibilidade), com os dois de perfil se encarando.

---

# Retomada — pegadas presas e cápsulas por corpo (30/11/2026, noite, 2)

O operador descartou o modo 30 FPS e pediu para melhorar o que der nos corpos
entrelaçados. Feito: IK de pegada do original (eventos 225/226 + pontos de
`sys/cost`) e raios de contato proporcionais ao físico/altura do CAF. Depois: sem corte de
distância na pegada (o original não tem), e isenção de colisão por par de
grupos (evento 253 `{a, b}`, `ContactPairs`).
[desempenho_corpos.md](desempenho_corpos.md#décima-primeira-rodada-30112026-pegadas-presas-como-no-original).
**Falta o operador ver no Windows.**

---

# Retomada — single leg fora, minigame e IA pelo original, anúncio pela pegada (30/11/2026, noite)

Checkpoint mais recente; as seções abaixo são históricas. Pedidos do operador
(com "não invente nada, descubra via REA"):

1. **Single leg removido** (entrada, estado e quedas). Cinturada continua pela
   dupla esgrima. [single_leg_cinturada.md](single_leg_cinturada.md).
2. **Dificuldade:** as constantes do minigame vêm de `sys/prtb` pelo
   carregador `0x82edc01c` (antes tidas como desconhecidas). `SubmissionOctagon`
   usa a matemática original (barras, velocidades, medidor).
   [finalizacoes.md](finalizacoes.md#matemática-original-do-minigame-30112026).
   IA: sem a escala de bloqueio por nível que não existe no `TRB_Ctr`; por cima
   em posição dominante só finaliza ou avança (adaptação, documentada).
   [ia_oponente.md](ia_oponente.md#dificuldade-30112026).
3. **Anúncio:** lutadores no `JB050_00` (braços soltos), cada um onde o pulso
   pendente encontra a palma do juiz na pegada do `JA408`; Events Showcase volta
   ao menu sozinho. Lacuna: como o original ergue o braço do vencedor.
   [cerimonia_pos_luta.md](cerimonia_pos_luta.md#espaçamento-pela-pegada-do-ja408-e-volta-ao-menu-30112026).
4. **Contatos:** isenção de colisão por membro pela tabela `0x83334158`.
   [desempenho_corpos.md](desempenho_corpos.md).

**Falta o operador ver no Windows.**

---

# Retomada — ADCC World Championship (30/11/2026)

Checkpoint mais recente; as seções abaixo são históricas. Continua a sessão
do Codex `01a22cd2`, interrompida pelo limite de uso no meio do Worlds.

O Events Showcase tem quatro cartões em 2 × 2. No cartão do Worlds, △
percorre superluta, eliminatória, final, final do absoluto e terceiro
lugar. Na carreira, o Worlds de agosto dos anos pares exige a
classificação nos Trials, que vale só para esse Worlds, e tem disputa de
bronze. O Events Showcase tem fundo preto. A eliminatória dura
10:00 com uma prorrogação, e a final ou superluta dura 20:00 com até
duas. A saída de área considera 5 m.

O estádio tem plataforma preta de 18 × 44 m, três tatames brancos de 10 m,
selo do campeonato no Mat 02, corners nas pontas diagonais, dois anéis de
arquibancada lotados em penumbra vermelha, telão, rampa de walkout,
jumbotron octogonal e feixes de luz falsos sobre os tatames. Na final, os
tatames laterais ficam a 25 %. O cartão mostra uma captura do Mat 02.

[Regras, arena, iluminação e limitações](adcc_worlds.md).
**Falta o operador ver no Windows** (visual, desempenho da arquibancada e
feixes transparentes).

---

# Retomada — ADCC Opens e Trials (30/11/2026)

O Events Showcase oferece o ADCC Open. A carreira inclui Open e Trials.
Use △ no Showcase para alternar entre eliminatória e final. Mat 03 em
ginásio próprio de 12 tatames, câmera panorâmica e tarja ADCC. Regras com
duas fases, pontos líquidos, prorrogação, decisão e reinício preservando
a posição. A vitória em Trials grava a classificação no save.

Os tatames usam placas chanfradas com vinil em relevo. A luz cruzada
incide no Mat 03. O carregamento tem fundo preto e o cartão do Open
mostra uma captura de luta no ginásio lotado, com os corners nas pontas.
A marca Fuji é branca. As fotos de carreira aparecem no cartão de próximo
evento ADCC e no calendário, nos dias de ADCC e de treino. A abertura e o
aviso de marcas usam texto claro sobre preto.

[Regras, arena, fontes e validação](adcc_opens_trials.md).

---

# Retomada — alinhamento do juiz no anúncio (30/11/2026)

O trabalho local posterior ao checkpoint abaixo já separava os atletas a
0,85 m de cada lado, animava a espera no trecho de idle de `JB050` e usava
polo, calça e mãos sem luvas para o juiz.

A regressão da cerimônia mediu até 17,6 cm de desvio lateral do juiz durante
a pegada. O anúncio agora compensa a translação horizontal do clipe e alinha
o juiz ao ponto médio entre as raízes animadas dos atletas. A distância de
8 cm atrás da linha da luta é a posição planejada para o juiz.

O teste mede os pulsos nas palmas antes da subida e o desvio lateral do juiz
em `skeleton_updated`, com as poses efetivas após o IK. `./tools/test` passou
com 261 testes Python e 27 suítes Godot (114 verificações na cerimônia).
A validação visual no Windows segue com o operador.

---

# Retomada — juiz de polo e anúncio como no original (30/11/2026)

Checkpoint mais recente; as seções abaixo são históricas.

Pedido: juízes de polo e calça "como o Herb Dean" do original, o juiz
segurando os dois atletas e o braço erguido (duas fotos do operador).
Feito: uniforme do árbitro 501 (só roupa e luvas, textura mascarada) sobre a
cabeça genérica 990; pegada dos dois pulsos por 2,5 s no quadro do evento
212 do `JA408`/`JA409`, com os braços do juiz abertos; braço do vencedor a
35° da vertical. Detalhes e medições:
[cerimonia_pos_luta.md](cerimonia_pos_luta.md#juiz-segurando-os-dois-e-braço-erguido-como-no-original-30112026).
Visto em captura offscreen (pegada e braço no alto). **Falta o operador ver
no Windows.**

---

# Retomada — roster de atletas reais estruturado (30/11/2026)

Checkpoint mais recente; as seções abaixo são históricas.

Pedido: estruturar os 66 atletas do plano do operador e as categorias para
os modelos 3D entrarem plug and play. Feito: fonte em `docs/roster/`,
`tools/build_roster.py` → `godot/data/roster/athletes.json` (7 divisões
Nogipedia ligadas às classes do CAF e às divisões IBJJF; campos de design
preservados ao regerar), `RosterAthlete` / `AthleteRoster` / `AthleteAssets`
em `godot/career/roster/`, `CafCharacter` aceitando caminho completo e
`keep_materials`, `GrapplingArena.red_athlete_id`. Contrato dos modelos e
pendências (chaves e ranking da carreira ainda fictícios, bandeiras novas):
[roster.md](roster.md). Testes: `tests/run_roster_tests.gd` (Godot) e
`tests/test_build_roster.py`.

Depois, a pedido do operador: retratos fora do contrato (só `model.glb` e,
opcional, `card.png`); pacote `flag-icons` 7.6.0 inteiro (271 bandeiras, MIT)
em `assets/hud/broadcast/flags`, Inglaterra e Escócia com bandeira própria;
HUD IBJJF quadrado (o painel inclinado deixava pontas além das bordas azul e
branca) com barras de estamina retas alinhadas à tarja; L2/R2 do calendário
com histerese (aperta > 0,6, rearma < 0,25, 220 ms entre passos) e limite de
12 meses à frente.

---

# Retomada — ajustes do operador: foco, glifos, banners e SP (30/11/2026)

Checkpoint mais recente; as seções abaixo são históricas.

**Sessão anterior (agy, 29/11 à noite), sem registro aqui até agora:** capa
nova e paleta mais clara, enquadramento do menu principal, troca de estilo e
categorias de peso no Create a Fighter, margem nas opções da carreira,
ícones nos modais, banners no calendário, logos certas nas ofertas de
patrocínio, alerta ao avançar com blocos livres (`CareerFreeBlocksModal`) e
Jocko Fuel como patrocinador Tier 3.

**Esta sessão (`ajustes.txt`):**

| Pedido | Feito | Onde ler |
| --- | --- | --- |
| Tirar os banners do calendário (só nas arenas) | Logo da organização no CALENDAR e no NEXT EVENT | [modo_carreira.md](modo_carreira.md#ajustes-de-30112026-ajustestxt-do-operador) |
| Contraste e lógica do foco nos menus | Foco ciano único em todos os menus + autoload `FocusRing` (contorno pulsante que segue o foco); nada em repouso usa ciano | idem |
| Botões PlayStation: oficiais ou desenhados | Glifos SVG próprios no visual DualSense, usados em todos os prompts (`PadGlyphs`) | idem |
| Subir de overall está fácil | Menos SP por treino e por luta, custo de nota crescente, camp com fadiga 75+ rende metade | idem |

**Testes:** `./tools/test` verde (todas as suítes Godot; carreira 252, CAF 130, apresentação 89). **Visto em capturas offscreen** (Xvfb +
llvmpipe no Linux, nada abre no Windows): as cinco abas, modal de blocos
livres, menu principal, CAF, showcase, entrada da carreira e a folha de
glifos. **Falta o operador jogar** com o DualSense: o deslize do anel de
foco e o ritmo da nova progressão de SP.

Capturas offscreen: `xvfb-run -a -s "-screen 0 1920x1080x24" godot --path
godot --rendering-driver opengl3 --resolution 1920x1080 -s <script>.gd`
(script fora do repositório que monta a tela e salva
`root.get_texture().get_image()`).

---

# Retomada — QoL: trilha e modo carreira v2 (29/11/2026, madrugada)

Checkpoint mais recente; as seções abaixo são históricas.

| Pedido | Feito | Onde ler |
| --- | --- | --- |
| +3 músicas na playlist (`~/om-soundtrack`) | Copiadas para `assets/music/tracks` (fora do git) e no CSV: Glass Animals "Take A Slice" (2016, das tags), Saint Motel "My Type" (2014, das tags), 509-E "Oitavo Anjo" (2000, dado pelo operador). Estilos do CSV em inglês (o cartão NOW PLAYING os mostra) | `assets/music/trilha_sonora_open_mat-v2.csv` |
| UI e UX da carreira v2 (FIFA style) | Cinco abas novas, cabeçalho e rodapé do spec; modais, dia de luta (chave e resumo pós-luta), entrada da carreira e carregamento atualizados para o visual v2 com 7 fotos novas; Rival / Champion trocados por dados do jogo; ADCC, ONE e Opens do UFC BJJ fora | [modo_carreira.md](modo_carreira.md#ui-e-ux-v2--fifa-2021-style-29112026-madrugada) |
| Jogo em inglês | Texto de tela já em inglês; só sobravam os estilos do CSV | — |

**Testes:** `./tools/test` verde (255 Python; todas as 26 suítes Godot passando, carreira 246).
**Visto em capturas do Windows:** as cinco abas. **Falta o operador validar**
no Windows com o DualSense (entrada, modais, dia de luta, carregamento, foco do D-pad entre os tiles e □/△/○ novos).

---

# Retomada — luta, câmera, luz e anúncio do vencedor (29/11/2026, madrugada)

Checkpoint mais recente; as seções abaixo são históricas.

Pedido do operador: foco total em jogabilidade, fluidez, câmeras e
iluminação da luta, pós-luta com o juiz interrompendo e levantando o braço do
vencedor, e o Create a Fighter ("tá tudo muito embolado"). No meio: trocar a
capa, "os lutadores não ficam parados em idle", "o braço sobe todo torto",
"ainda atravessa tudo" e REA do anúncio.

| Ponto | Feito | Onde ler |
| --- | --- | --- |
| Capa | `assets/presentation/open-mat-26-presentation-screen.jpg` substituída pela arte nova (2752×1536) | — |
| Luz da luta | Lona do bowl com mediana de luminância 190–208 contra 160–165 no original (`mode_hlr.wmv`): ganho da trama 2,0 → 1,6, luz principal com cone de 40° e borda mais suave | `tools/build_bowl_arena.gd` |
| Câmera de chão | Nas posições sem câmera autoral (100 kg, variantes com pegada, costas, guarda fechada) ela olhava pelas costas de quem está por cima: agora fica de lado para o eixo dos corpos (`GrapplingCamera.body_axis`) e um pouco mais alta | `godot/arena/grappling_camera.gd` |
| Câmera presa na parede | Podia subir até olhar de cima; agora passa por cima das rampas do bowl (e da faixa no IBJJF) | `OctagonBoundary.camera_room_m` |
| CPU parado | Sem zona morta, o CPU dava passinhos a cada 2–3 cm de erro de distância: zona morta de 12 cm e empurrão mínimo | `OpponentDriver.steer_radial` |
| Pós-luta | REA do anúncio, espaçamento do original, braço reto, juiz visível na interrupção, luz nas câmeras da cerimônia, comemoração depois do anúncio | [cerimonia_pos_luta.md](cerimonia_pos_luta.md#anúncio-do-vencedor-no-original-e-correções-29112026-noite) |

**Testes:** `./tools/test` verde (252 Python; câmera 500, cerimônia 107, IA 178).
**Visto em capturas do Windows** (script temporário de captura com IA nos dois
lados, fora do repositório): chão, interrupção, corte, replay e anúncio.
**Falta o operador jogar.**

| Create a Fighter | Tela no formato do original (categorias do `caf.ytx` à esquerda, lutador no centro sem giro automático, ficha no canto), cores de rash guard e short em HUE / SATURATION / BRIGHTNESS, 12 penteados (registro do rosto com o item de cabelo trocado, mesmo compositor; o próprio cabelo sai idêntico ao atlas atual nos 12 rostos) | [criar_lutador.md](criar_lutador.md#tela-no-formato-do-original-e-customização-29112026-madrugada) |

**Testes depois do CAF:** `./tools/test` verde (255 Python; CAF 129).

**Não alterado de propósito:** o juiz sai cortado no alto em algumas tomadas
de chão. A posição dele vem de `sys/refd_ufc` e a câmera é a autoral inclinada
45–53°, e a regra de escolha entre os candidatos não está decodificada.

**Lacunas do CAF:** cor do cabelo pintado no couro cabeludo segue a do
registro do rosto (as paletas tingem só os fios); barba, sobrancelha e HSV da
pele; PERFORMANCE e AI FIGHT STYLE sem equivalente.

---

# Retomada — ajustes do operador sobre IBJJF e carreira (29/11/2026, noite)

Checkpoint mais recente; as seções abaixo são históricas.

| Pedido | O que foi feito | Onde ler |
| --- | --- | --- |
| Resolução; lutas de fundo com menos qualidade | A queda para 60% vinha da profundidade de campo do replay e do anúncio (nos dois eventos): desligada. Lutas de fundo com material barato | [arena_ibjjf.md](arena_ibjjf.md) |
| EVENTS SHOWCASE com dois eventos | UFC BJJ Fight Night e IBJJF Rio No-Gi Open | [modo_carreira.md](modo_carreira.md#segunda-passada-29112026-pedido-do-operador) |
| Regras que faltam | O operador considerou resolvido (sem animação de joelho na barriga; com colisão é difícil sair da área) | — |
| Telas do dia de luta; banners da IBJJF | Chave, resumo, carregamento e balanço refeitos; banners nos eventos e cartazes no pavilhão | idem |
| Tirar ADCC e ONE da carreira | Filtrados do calendário, dos contratos e dos textos | idem |
| Create a Fighter | Nove categorias; sobrenome e apelido alcançáveis (`NEXT FIELD`) | [modo_carreira.md](modo_carreira.md#create-a-fighter-29112026) |

**Testes:** `./tools/test` verde (252 Python; IBJJF 173, carreira 260, CAF 111). **Falta o operador jogar**: telas com
o DualSense, o pós-luta sem desfoque e a troca de campo no teclado.

**Lacunas:** sequência completa pós-luta só medida no bowl depois da mudança;
limites das divisões IBJJF escritos de memória; `grappling_arena.gd` acima de
500 linhas.

---

# Retomada — IBJJF e carreira "a finco" (29/11/2026, fim da tarde)

Checkpoint mais recente; as seções abaixo são históricas.

Pedido do operador: analisar o gohorse do modo carreira e dos eventos IBJJF e
implementar a finco: menus, enquadramentos, fontes, arena, tatames (logos,
faixa da FloGrappling), mais detalhe e luzes, malha dos tatames, regras; e, no
meio da rodada, ícones gerados genericamente, marcas nas faixas laterais e só a
Zebra nos cantos do tatame.

| Entrega | Onde ler |
| --- | --- |
| Tatame em painéis de 1 × 2 m com relevo, Zebra nos cantos da frente, sem logo da IBJJF no tatame | [arena_ibjjf.md](arena_ibjjf.md#terceira-versão-29112026-pedido-do-operador) |
| Sem FloGrappling no salão; faixas IBJJF / título / Zebra, oito marcas nas laterais, telão, placas, pódio, saídas | idem |
| Poça de luz por tatame, contraluz, lavagem das paredes; teto, piso e objetos | idem |
| Saída de área com reinício no centro, área quadrada, passagem direta 3 + 4, exceções de amarração, aviso `LUTE!` | [regras_ibjjf.md](regras_ibjjf.md#adaptações-da-segunda-revisão-29112026-regras-tem-que-ser-melhor-adaptadas) |
| 27 ícones próprios, fontes maiores, HUB / CALENDAR / BUSINESS preenchidos, trilha fora do rodapé, EVENTS SHOWCASE com imagem da arena | [modo_carreira.md](modo_carreira.md#acabamento-das-telas-29112026-pedido-do-operador) |

**Testes:** `./tools/test` verde (252 Python; IBJJF 164, carreira 193).
**Visto nas capturas do Windows:** pavilhão, faixas, tatame de perto e de cima,
todas as telas da carreira, menu e showcase. **Falta o operador jogar.**

**Desempenho:** IBJJF a 58,9 fps com a resolução 3D em 70% (`RenderBudget`); a
100% o salão não cabe em 60 fps nessa placa, com ou sem os acréscimos. Causa
não identificada (ver lacunas de `arena_ibjjf.md`).

**Lacunas:** as de cada documento acima; regras ADCC e ONE; `grappling_arena.gd`
segue acima de 500 linhas (843 antes, mais o reinício no centro).

---

# Retomada — IBJJF detalhado, pontuação corrigida e EVENTS SHOWCASE (29/11/2026, noite)

Checkpoint mais recente; as seções abaixo são históricas.

Pedido do operador depois de ver o IBJJF: mais detalhes na arena, pontos não
sendo marcados, logos Zebra + IBJJF em todo tatame, mais pessoas e lutas
simuladas, iluminação como no UFC BJJ, malha no tatame, grades amarelas
vazadas e escolher o evento no menu principal pelo EVENTS SHOWCASE.

| Entrega | Onde ler |
| --- | --- |
| Pontuação progressiva (cadeia de posições vale tudo ao estabilizar a última), contagem de 3 s que não congela durante tentativas, barra `3-SECOND COUNT` no placar | [regras_ibjjf.md](regras_ibjjf.md#pontuação-progressiva-e-contagem-de-3-s-29112026-depois-do-teste-do-operador) |
| Tatame com trama e relevo, logos Zebra/IBJJF e número em todos os tatames, grades vazadas, iluminação de evento, rig de luz, monitores, câmera, 4 lutas simuladas com juízes, mesários, técnicos, segunda arquibancada | [arena_ibjjf.md](arena_ibjjf.md#segunda-versão-29112026-pedido-do-operador) |
| EVENTS SHOWCASE abre a escolha do evento (UFC BJJ, UFC BJJ Title, IBJJF Open, IBJJF Grand Slam; ADCC e ONE "COMING SOON"); ✕ carrega a luta; PLAY MATCH repete o último escolhido | `arena/event_showcase.gd` |

**Visto nas capturas do Windows:** tudo acima; luta a 58,6–60 fps, GPU 9,5 ms.
Carregamento a frio do IBJJF 14,1 s contra 10,1 s do UFC BJJ.
**Falta o operador jogar** um IBJJF e conferir se os pontos aparecem como espera.

---

# Retomada — evento IBJJF e HUD do modo carreira (29/11/2026, noite)

Checkpoint mais recente; as seções abaixo são históricas.

Pedido do operador: "implementar outro evento e todo HUD do modo carreira",
com as especificações e os logos em `C:\Users\rodrigosimon\Downloads\specs` e
`...\Downloads\logos` (logos já tratados em `logos/logo_out`).

| Entrega | Onde ler |
| --- | --- |
| Evento IBJJF No-Gi jogável: `ibjjf_open` (YouTube) e `ibjjf_grand_slam` (FloGrappling), pontos com 3 s de estabilização, vantagens, escada de punições, DQ, desempate | [regras_ibjjf.md](regras_ibjjf.md) |
| Placar de transmissão IBJJF (`IbjjfScoreboardHud`) e estamina reposicionada | idem |
| Pavilhão de convenções com 10 tatames (origem no MAT 08), mesas, cortina, aquecimento, tendas com logos, barricadas, arquibancada para a torcida original, LEDs | [arena_ibjjf.md](arena_ibjjf.md) |
| Modo carreira completo: entrada, academia de origem, HUB, CALENDAR, GYM & SKILLS, BUSINESS, MATFEED, modais, chaveamento, resumo pós-luta, entrevista Push Press BJJ, balanço do mês, ranking IBJJF; ida e volta da arena | [modo_carreira.md](modo_carreira.md) |
| Menu principal: `CAREER MODE`; `PLAY MATCH` joga o IBJJF quando ele está em destaque no EVENTS SHOWCASE | `arena/title_presentation.gd` |
| `./tools/test` agora falha quando uma suíte não imprime o resumo | `tools/test` |

**Testes:** `./tools/test` verde (247 Python + todas as suítes Godot; novas:
`run_ibjjf_tests.gd` 52, `run_career_tests.gd` 137).

**Capturas no Windows (depois de liberar memória com `drop_caches`):** IBJJF
na luta e em plano aberto, mesas, tendas e todas as telas da carreira. Pavilhão a
60 fps; telas da carreira a 60 fps estáveis (quedas só no segundo em que a tela é
reconstruída). Corrigido a partir delas: logos escuros (Hayabusa, 10th Planet)
sumindo no foco vermelho, "IN -1 WEEKS" para inscrição passada, "$3000" sem
separador, custo fixo sem o desconto do patrocínio Tier 1, prompts duplicados no
dia de luta, faixas IBJJF / FloGrappling nas paredes (antes vazias, depois na
frente dos pilares) e cache de logos (eram relidos do disco a cada tela).
**Falta o operador jogar** com o DualSense: navegação por foco, ritmo da
semana e valores de protótipo. O cartão "NOW PLAYING" da trilha cobre o canto
direito do rodapé por ~5 s a cada faixa.

**Lacunas:** regras ADCC e ONE (aparecem como `RULESET IN DEVELOPMENT`),
reinício no centro por saída de área no IBJJF, limites da câmera no pavilhão,
teste de hidratação / cartão amarelo do ONE, torcida em pé (as animações
originais disponíveis são sentadas), ícones do checklist ainda sem arquivo
(desenhados em código), valores de protótipo listados em `modo_carreira.md`.

---

# Retomada — depois do terceiro teste do operador (29/11/2026, fim da sessão)

Checkpoint mais recente; as seções abaixo são históricas.

**Terceiro teste do operador:** jogabilidade "melhorou muito", sem queda de
FPS. Pediu: menos atravessamento (mata-leão, triângulos, side control), fim de
luta natural como no original, braço erguido sem ficar torto, e não poupar
GPU/CPU ("preserve a jogabilidade e gráficos acima de tudo").

| Ponto | Feito | Commit | Onde ler |
| --- | --- | --- | --- |
| Interrupção do juiz / perdedor no chão | REA: o original só tem ações em pé depois do fim. Batida dura o clipe, corte (`SceneCut`) para os dois em pé, perdedor em `JB054`-`JB056` | `971f457` | [cerimonia_pos_luta.md](cerimonia_pos_luta.md) |
| Braço torto no anúncio | Pulso sobe acima do ombro do próprio vencedor, que fica a 0,56 m do juiz | `971f457` | idem |
| Gráficos | MSAA 4x, glow e sombra suave média; 60 fps e GPU 11,5 ms na Iris Xe | `841234f` | [render_original.md](render_original.md) |
| Atravessamento | Aperto 0,9 e começo das coxas na separação dos troncos: soma nas 30 posições de cerca de 746 para 485 cm | `48dae4d`, `fdff49a` | [desempenho_corpos.md](desempenho_corpos.md) |

**Pendente de validação visual do operador:** tudo acima (visto só em capturas
do agente no Windows).

**Lacunas e próximos passos:**

- Atravessamento que sobra: armlock da guarda (56 cm somados), montada pelas
  costas (50 cm), coxa ou braço junto ao quadril/ombro do outro. Side control
  mede 0 cm por cápsulas: o que o operador vê ali deve ser mão, pé ou
  transição, que a medida não cobre. Falta comparar com o vídeo do disco.
- Câmera e posições da cena em pé depois do corte são de protótipo; o fim por
  tempo ainda mistura poses (`_stand_up`); o que o lutador faz enquanto o juiz
  segura o pulso não foi decodificado.
- Sombra alta e penumbra não cabem em 60 fps nessa GPU.
- **Cuidado com a suíte:** entre `48dae4d` e o commit seguinte a `fdff49a` o
  `run_body_tests.gd` não carregava (o `gdformat` quebrou um lambda de várias
  linhas) e `./tools/test` terminou com saída 0 mesmo assim. Corrigido; falta
  fazer `./tools/test` falhar quando uma suíte não imprime o resumo.
- Antigos: fundo do estúdio quase preto com a câmera baixa, degrau na nuca,
  suor (`liquid.pac`), eventos de pé, luzes por arena, expressões.

---

# Retomada — juiz no início e no fim, pulso no anúncio e derrota (28/11/2026)

Itens 1 a 3 das reclamações abaixo foram implementados, e o operador viu o
resultado no mesmo dia: **não aprovou**.

- "Não atravessa mas ergue o braço todo torto."
- "Na interrupção os dois ficam em pé e após isso tem a comemoração, super
  mecânico."
- Nem a fluidez dos movimentos nem os gráficos estão alinhados com o jogo
  original. Ele pediu para vasculhar o original (apresentação da luta e
  comportamento do juiz) e indicou uma gameplay:
  `https://www.youtube.com/watch?v=VJFxlJxrwUo` (vídeo não assistido: o agente
  só lê texto).

Depois disso o operador definiu a prioridade: **o que mais incomoda é a
locomoção dos lutadores, a fluidez e os gráficos**, e mandou começar pelos
gráficos e pela apresentação do original.

- Feito no mesmo dia: levantamento do pipeline gráfico do original e primeiro
  passo de iluminação (sombra projetada, salão escuro, tone mapping, brilho,
  MSAA, pele com espalhamento). Ver [render_original.md](render_original.md).
  Falta o operador ver no Windows e conferir o FPS.
- Referência visual do original sem depender do YouTube: `DAT/mov/mode_hlr.wmv`
  no ISO (extrair quadros com `ffmpeg`).

- Em seguida o operador mandou **parar com comemoração e apresentação** ("no
  final das contas o presentation é fácil de arrumar") e manteve o HUD no estilo
  UFC BJJ (cada evento terá o seu). Foco: gráficos, fluidez e locomoção.
- **Locomoção (29/11/2026):** a caminhada em pé passou a usar os ciclos
  originais em oito direções, misturados como o original. Ver
  [movimentacao_livre.md](movimentacao_livre.md#caminhada-original-em-oito-direções-28112026).
- **A cerimônia ficou a meio caminho:** `BoutCeremony` foi reescrita na ordem do
  original (só o vencedor levanta depois de finalização; em decisão os dois saem
  andando e a comemoração vem depois do anúncio). Os testes passam, mas a
  sequência não foi conferida em captura e o operador não quer esforço nisso
  agora.

- **Fluidez (29/11/2026):** o decodificador de animação descartava a camada de
  refinamento da rotação de quase todo clipe do jogo (erro de até 0,7° por eixo
  em cada junta). Corrigido; lutador e todas as bibliotecas regenerados. Ver
  [fisica_animacao_3d.md](fisica_animacao_3d.md#camadas-de-refinamento-da-rotação-29112026).
- **Regra do operador (29/11/2026):** não abrir o jogo no Linux. Para ver o jogo
  rodando, abrir no Windows. Testes headless continuam no Linux.

- **Ossos de torção (29/11/2026):** antebraço, braço, coxa, canela e pescoço
  recebem metade do giro do membro (`TwistBones`). Ver
  [desempenho_corpos.md](desempenho_corpos.md#sexta-rodada-29112026-medição-com-a-malha-real-e-ossos-de-torção).
- **Câmeras originais (29/11/2026):** 658 câmeras autorais exportadas; as de
  chão já são usadas pela câmera da luta. Ver
  [cameras_grappling.md](cameras_grappling.md#câmeras-autorais-do-original-29112026).
- **Como abrir no Windows** (PowerShell 7, a partir do WSL):
  `pwsh.exe -NoProfile -Command "& \"$env:LOCALAPPDATA\Programs\Godot\Godot_v4.7.2-stable_win64.exe\" --path '\\wsl.localhost\Ubuntu\home\rodrigosimon\open-mat\godot' res://arena/grappling_arena.tscn"`.
  Para capturas automáticas, a versão `_console.exe` com `-s <script.gd>`.

**Teste do operador no Windows (29/11/2026, depois de `4020767`):** "no geral
o jogo está melhorando bastante a experiência". Reclamações e o que foi feito:

| Reclamação | Estado |
| --- | --- |
| Quedas de FPS, lags e travamentos | Três causas medidas e tratadas: cada troca de clipe refazia o cache de animação (13 a 20 ms por transição); o Forward+ gastava 15 a 17 ms de GPU por quadro na Iris Xe (agora renderizador Mobile, 11,9 ms); monitor de 120 Hz sem cadência fixa (agora `RenderBudget`); e cada som carregado do disco na primeira vez que tocava (30 a 57 ms no meio da transição; agora pré-carregados). Também: clipes espelhados deixaram de ser gerados na hora (até 203 ms por clipe; agora espelhamento ao vivo, `LiveMirror`) e um `AnimationPlayer` parado não é mais avançado (o pós-luta passava de 17 ms de script por quadro). Ver [desempenho_corpos.md](desempenho_corpos.md#depois-do-segundo-teste-29112026-mesma-máquina) |
| No single leg o oponente fica de costas | Era a câmera atrás do adversário; ela agora gira rápido quando perde a vista lateral |
| Linhas na cabeça e manchas no rosto | Composição do atlas de pele corrigida ([texturas_lutador.md](texturas_lutador.md#cabeça-e-rosto-linhas-e-manchas-29112026)); personagens reexportados |
| Câmeras sem zoom adaptado | A lente das câmeras autorais abre quando alguém sairia do quadro, e a câmera de luta foi refeita pela câmera de jogo do original, medida no vídeo de carreira do disco: 3,2 m de distância, 1,35 m de altura, lente de 36° (antes 4,8 m, 3 m de altura, 45–48°, que era o enquadramento do replay). Formato e consumidor de `sys/pcam_v3` lidos ([cameras_grappling.md](cameras_grappling.md#syspcam_v3-a-câmera-de-luta-do-original-29112026)). **Pendente:** margens de tela, conjunto por posição e o fundo do estúdio, que agora aparece mais |
| Triângulo, omoplata, mata-leão e gogoplata atravessam e ficam estranhos | Três defeitos corrigidos: salto de 30 cm do pé a cada loop (torção retirada duas vezes), par A/B fora de sincronia em 14 pares e segmentos cruzados (`SegmentContact`). Falta tronco contra tronco e o olho do operador em movimento |
| Mãos sempre fechadas | O punho de trocação (pose 2) virou mão aberta (pose 1); pegadas continuam |
| Juiz ainda é um peru tonto | Os clipes de caminhada dele levam deslocamento próprio e o código movia o nó por cima. Agora anda pelo ritmo do clipe |

**Fechado depois (mesmo dia):** saltos no pós-luta e no lado espelhado
(mistura de poses, separação, marcador do espelhamento), degraus do cabelo na
nuca. **Decidido não tratar:** tronco contra tronco nas entradas de
finalização: o original desliga a colisão de corpo em ações em par
([desempenho_corpos.md](desempenho_corpos.md)).

**Próximos passos sugeridos:** conjunto de câmera por posição e margens de
tela do recuo (`sys/pcam_v3`); eventos de pé da caminhada (115–118, 185, 186);
luzes e sombras por arena; expressões de rosto (`face_NNN`); validação em
movimento pelo operador de tudo o que foi medido só por script.

**Mandato do operador (29/11/2026):** continuar até a experiência de partida
ficar igual à do original. Sem gastar esforço com comemoração, apresentação ou
HUD.

**Visto nas capturas do Windows e ainda não corrigido:**
- ~~mãos sempre abertas~~ resolvido em 29/11/2026 com as poses de mão do
  original (ver [desempenho_corpos.md](desempenho_corpos.md#sétima-rodada-29112026-poses-de-mão-do-original));
- membros ainda entram no corpo do outro em algumas posições;
- o cabelo mostra recortes pretos serrilhados e há uma linha clara no couro
  cabeludo do lutador azul;
- a trama da lona ficou marcada demais de perto.

**Próximo trabalho, por ordem de impacto estimado na partida:**
1. ~~Interruptor por parte do corpo~~ feito em 29/11/2026: é a colisão física
   por parte do original; entrou uma aproximação cinemática
   ([desempenho_corpos.md](desempenho_corpos.md#oitava-rodada-29112026-colisão-por-parte-do-corpo-como-no-original)).
   Falta ler as formas do ragdoll (`sys/ragd`) e tratar membro contra membro.
2. Eventos 115–118 e 185/186 da caminhada, e giro em direção ao oponente como
   no original.
3. Câmeras autorais de clinch, quedas e chaves de perna; segunda câmera e
   cortes das finalizações; tabela `sys/pcam_v3`.
4. Luzes e sombras por arena (`sys/shdw`, `sys/shdlig`, `sys/chrslig`) e
   expressões de rosto (`face_NNN`).

**Próximo passo em locomoção e fluidez (detalhe):**
1. Interpolação da rotação grossa como no original (`0x827a44d0`) e os canais
   `0x0200`/`0x0100`; achar a causa dos picos no pé de apoio.
2. Giro em direção ao oponente e transição idle ↔ caminhada como no original.
3. As outras séries: `AM100`, `AG100`, `AJ100` (caminhadas) e `AE000` (corrida).
4. Fluidez das transições de grappling: usar os eventos de encadeamento dos
   clipes (como o 223 visto no fim da luta) em vez de fases com cortes.

**Lista antiga (cerimônia e apresentação, suspensa pelo operador):**
1. Refazer o fim da luta como a corrente de clipes do original, já lida no
   código ([cerimonia_pos_luta.md](cerimonia_pos_luta.md#fluxo-original-do-fim-da-luta-rea-28112026)):
   `JB000/JB001` → comemoração no último quadro → `JB10x` → espera `JB050` →
   `JB102` no anúncio. Sem pôr os dois de pé com `JB101` antes.
2. Decompilar `0x82b9e800` e `0x82c5ec60` e os eventos 26/243/244 para saber o
   que o perdedor faz e como o lutador se liga ao juiz na mão levantada. Só
   então refazer `WinnerHandRaise`, que hoje é IK de protótipo.
3. Apresentação antes da luta e gráficos do original: ainda não investigados.
4. Itens 4 a 7 abaixo.

- **Juiz no início e no fim** (`godot/arena/referee.gd`, [sfx_juiz.md](sfx_juiz.md)):
  - o STAND usa as mesmas regras de passo do FOLLOW (`_walk_towards`, `_rest`,
    `_play_walk`): nenhum passo para menos de 0,5 m, direção mantida por 0,35 s
    e clipe pela direção percorrida;
  - nenhum empurrão para fora dos lutadores enquanto um gesto toca (START,
    parada e anúncio);
  - `begin_start_at`: a apresentação põe o juiz a 1,35 m do par antes do `JA400`;
  - `take_position`: no começo do round ele já aparece no ponto da posição
    atual, de frente para a luta, em vez de entrar andando.
- **Pulso no anúncio** (`godot/arena/winner_hand_raise.gd`,
  [cerimonia_pos_luta.md](cerimonia_pos_luta.md#medições-no-rig-28112026)):
  - medido no rig: o `JA408` dá um passo de 0,52 m à frente e as mãos dele
    terminam perto dos pulsos de lutadores a 0,72 m de cada lado. A formação do
    anúncio foi refeita a partir disso (antes o vencedor ficava a 0,45 m e os
    corpos se atravessavam);
  - o juiz toca o clipe original; o pulso de cada lutador segue a palma dele e
    só a mão do lado do vencedor é erguida acima da cabeça;
  - não foi feito por REA: os clipes pareados do original para essa cena
    continuam sem decodificar (candidatos: `I/A001/11–16` e `I/B` de
    `common_9.mpc`).
- **Comemoração e derrota** (`godot/arena/bout_ceremony.gd`):
  - a finalização segura 2,1 s antes da separação (era 1,8 s);
  - o juiz espera ao lado, sem cruzar entre os dois;
  - só comemorações que erguem os braços;
  - o perdedor reage com `IA000_01` (mãos na cabeça), `IA011_00` (cabeça baixa)
    e `ZA005` (espera). O papel desses clipes no original não está
    decodificado: foram escolhidos pelo que o corpo faz.
- **Conferido aqui:** `./tools/test` e capturas da cerimônia e do início da luta
  com renderização por software (WSLg). O jogo não foi jogado com controle.
- **Visto nas capturas e não corrigido:** no TALE OF THE TAPE a câmera passa por
  trás do lutador vermelho, que cobre o azul e o juiz.

---

# Próxima sessão — reclamações do operador no teste Windows (28/11/2026, depois de `25fa501`)

Teste no Windows depois do commit `25fa501`. Diretriz do operador: "o jogo está com um
presentation padrão mas a jogabilidade lixo, então não casa". Ele não liga para o tamanho
do jogo: o que importa é qualidade e ser jogável. Ele quer **full customization**.
Os itens 1 a 3 foram implementados depois (ver a retomada acima) e esperam
validação no Windows; os itens 4 a 7 não foram corrigidos.

## 1. Juiz "peru tonto" no início e no fim da luta

- **Reclamação:** no início ("tá pronto, tá pronto, luta") o juiz ainda anda
  cambaleando, e no fim também.
- **Pista (código lido, não alterado):**
  - A histerese de passo (`_play_walk`, `START_WALK_M`, `WALK_SWITCH_SEC`) só vale na
    fase FOLLOW (`_step`).
  - `Referee._stand()` ainda troca o clipe de passo a cada quadro, usa a direção do
    alvo em vez da direção percorrida e não tem blend nem limiar de partida.
    `_stand()` roda na fase STAND (depois da interrupção e na cerimônia).
  - Na fase START, `_push_out_of_fighters()` empurra o juiz durante o gesto JA400,
    e ele desliza sem animação de passo.
- **Fazer:**
  - Mesma lógica de passo em `_stand()`.
  - Nada de empurrão enquanto um gesto toca.
  - Posição inicial fixa, fora dos cilindros dos lutadores, antes do JA400.
  - Conferir rodando o jogo (não só os testes).

## 2. Anúncio do vencedor: o juiz tem que pegar no pulso

- **Reclamação:** a intervenção do juiz depois da vitória está mecânica. Ao anunciar,
  ele tem que segurar o pulso do vencedor de verdade.
- **Hoje:** `Referee.announce()` toca JA408/JA409 (`RefereeGestures.announce`), mas o
  vencedor não é posicionado junto da mão do juiz, e os clipes não são pareados.
- **Fazer:**
  - Investigar no REA a cerimônia original: clipes pareados juiz+vencedor ou IK de
    mão, e o evento de contato.
  - Alinhar o pulso do vencedor à mão do juiz durante o gesto (pareado ou IK de
    braço).

## 3. Fim da luta: comemoração e derrota originais

- **Reclamação:** depois da vitória os lutadores se separam logo de cara. O vencedor
  tem que comemorar e o perdedor ficar abatido, com animações do jogo original.
- **Fazer:**
  - Mapear no REA a sequência pós-luta original (finalização → juiz separa →
    comemoração JB05x / derrota → anúncio).
  - Achar os clipes de derrota (sentado, mãos na cabeça, etc.) no banco de motion.
  - Ritmo: não separar no mesmo instante; segurar a finalização e o tap, depois o
    juiz entra.
  - Arquivos: `bout_ceremony.gd`, `referee.gd`, `corner_team.gd` (corners já usam
    JB05x/JB000).

## 4. Create A Fighter

- **Sobrenome e apelido não editáveis:** no teclado da tela a troca de campo era
  L1/R1 (`OnScreenKeyboard.switch_field`), e o operador não conseguiu.
  - Abas visíveis FIRST / LAST / NICK no teclado.
  - O DONE avança para o próximo campo.
  - Abrir o teclado direto no campo escolhido pelo D-pad.
- **A prévia gira sem parar:** `create_a_fighter.gd` `_process` faz
  `preview_rig.rotation.y += delta * 0.35`. Trocar por rotação no RS horizontal, ou
  parar a rotação automática.
- **Full customization** (como o CAF original, peça por peça, não presets):
  - Cabelo (todos os itens `mh0` curtos e as variantes que funcionarem), cor de
    cabelo de verdade (hoje só tinge as mechas; o raspado vem pintado no atlas).
  - Formato do rosto e camadas da pele: o registro tem as categorias de rosto e as
    cores HSV por camada (`rec+(índice+0x60)*4`).
  - Olhos, sobrancelhas, nariz, boca: os morphs/sliders do CAF original ainda não
    foram decodificados.
  - Tom de pele por HSV (não só multiplicador).
  - Short e rash guard: cor e modelo.
- **Implicação:** compor o atlas de pele em tempo de execução (Godot) ou exportar
  todas as camadas. O operador aceita aumentar o tamanho do jogo.

## 5. Rostos e cabelo

- **Reclamação:** ainda há manchas no rosto e, às vezes, riscos no cabelo.
- **Pistas:**
  - Manchas: sobras da composição aproximada (o shader Xenos `0x82800dc8` não foi
    reproduzido). Investigar o shader de composição no REA em vez de estimar.
    Camadas suspeitas: `te0/te1` (45/48) e o próprio `th0`.
  - Riscos no cabelo: cards `ha_t` com recorte de alfa 0,35, ou mechas
    estiradas/presas na cabeça depois de mover `kami_*` para `Bip Head`. Testar com
    a luta em movimento, não só na pose parada.
  - Avaliar animar os ossos `kami_*` (física simples) em vez de prender na cabeça.

## 6. Jogabilidade (prioridade do operador)

- **Reclamação:** a apresentação é boa, mas a jogabilidade não está à altura.
- **Já visto (`28/11`):**
  - Os lutadores param, ficam de costas e "entram no single leg": era o intervalo
    entre rounds, com teleporte para os corners. Já entrou um corte para preto e a
    IA espera 1,5 s, mas falta revalidar no Windows.
- **Fazer:**
  - Jogar partidas completas no Windows e listar cada momento estranho
    (transições, alinhamento de pares, ritmo da IA, controles).
  - Comparar com o fluxo do UFC Undisputed 3 original via REA.

## 7. Categorias de peso

- **Reclamação:** "só tem duas categorias de peso, isso é horrível".
- **Hoje:** `CafProfile.WEIGHT_CLASSES` tem 5 divisões (155/170/185/205/265), mas o
  operador só viu duas. Verificar no Windows:
  - L2/R2 como eixo de gatilho (`caf_class_prev/next`, deadzone 0,5) pode disparar
    uma vez só, ou alternar entre duas categorias;
  - o card da luta e o preview mostram mesmo a categoria escolhida?
- **Fazer:**
  - Levantar as divisões do jogo original no REA (o CAF guarda o peso em 8 bits +
    135 lbs, de 135 a 390).
  - Incluir todas as divisões de grappling (pena, galo, mosca, peso aberto/absoluto,
    se fizer sentido).
  - O adversário e o card da luta devem seguir a categoria do lutador criado.

## Ordem sugerida

1. Juiz: passo no START/STAND, pulso no anúncio.
2. Pós-luta: comemoração e derrota originais, ritmo da cerimônia.
3. CAF: campos de nome, rotação da prévia, categorias de peso, depois full customization.
4. Rosto e cabelo: shader de composição original.
5. Rodada de jogabilidade no Windows.

---

# Retomada — colisão e link originais via REA, intervalo nos corners, buzina/gongo, câmera, Monster e painel Moves (28/11/2026)

- **Colisão e vínculo pareado originais** ([desempenho_corpos.md](desempenho_corpos.md#quinta-rodada-28112026-mecanismo-real-do-jogo-original-via-rea)):
  - removida toda a separação heurística de 42 esferas (`detailed_42`), `fit_trunks` nos
    lutadores, `FighterPoseBlend.translate`, `0,45 s` de blend e escala `0,85×`, que
    causavam travamentos e afastavam o par engajado;
  - REA (`body_link_collision_probe` `ev_4e0bbb3c…`, `body_collision_tick_probe`
    `ev_1f8765c9…`, `body_cylinder_helpers_probe` `ev_eff1756c…`): `0x82ba8618` desliga
    a colisão (`0x82754e60(..., 0)` → `modelo+0xd4 = 0`) em todo golpe pareado, vincula
    o par (`0x82ba15d0`, `lutador+0x6c38 = 1`) com janela de **16 quadros** (`+0x6c40 =
    16.0f` = `0,2667 s` a `1,0×`) e `0x82d6bc68` usa apenas **um cilindro horizontal 2D**
    por personagem (`0x82d691a8`, `DAT_8333aa0c = 40 cm`, corte vertical `100 cm`,
    partilha `0,5` entre lutadores soltos e `1,0` no juiz);
  - implementado em `FighterSeparation`, `GrapplingArena` e `Referee`.
- **Intervalo entre rounds, orientação nos corners, leitura do corner e áudio** ([regras_ufc_bjj.md](regras_ufc_bjj.md), [sfx_juiz.md](sfx_juiz.md)):
  - REA (`round_rest_probe`, `round_rest2_probe`, `round_rest3_probe`): `0x82b86080` →
    `0x82c35498` dispara o evento Wwise `0xdbc20dfe` (`1829070060.bnk`, grupo `0xbee5d8a2`:
    buzina UFC `799891222.wav` no fim do round e gongo `560117136.wav` no início);
  - no `REST`, os lutadores vão para seus respectivos corners virados para a própria equipe
    (`blue_direction` para o Azul, `-blue_direction` para o Vermelho) no loop neutro de pé
    `JA000_00_A` (em vez de ficarem de costas repetindo a transição one-shot `JB000_00_A`),
    recebendo instruções do treinador inclinado na borda (`JA020_00_A`) enquanto o juiz
    aguarda no centro;
  - REA (`interval_advice_probe`, evidência `ev_a232cf8a…`): `0x82ed60a0` carrega
    `game_x.mpc:sys/IAdvTbl` no singleton `0x83574988` (`0x82c36860` / `0x82c36ac8`),
    `0x82c37368` separa observações positivas (`flags & 4 != 0`, `0x82c368d8`) e pontos a
    melhorar com instrução de comando (`flags & 4 == 0`, `0x82c368b0`) por prioridade
    (`0x82c36e30`), e `0x82d222c8` monta o painel com `generic.ytx` (`POSITIVE:` /
    `NEGATIVE:`) e `in_game.ytx` (`IA000_ALL..IA176_ALL`); implementado em
    `CornerAdviceHud` no estilo broadcast.
- **Apresentação, menu inicial, loading screen, apresentação pré-luta e Quit to Main Menu** ([regras_ufc_bjj.md](regras_ufc_bjj.md)):
  - importadas e recortadas com fundo transparente (RGBA PNG via
    `godot/tools/prepare_presentation_logos.gd`) as logos em `godot/assets/presentation/`:
    `ufc-bjj-logo.png`, `adcc-logo.png`, `ibjjf-logo.svg` (corrigido o vão superior da letra
    `B` removendo o `<path fill="#fff"/>` residual), `one-championship-logo.png`,
    `open-mat-logo.png` e a arte de capa `open-mat-26-presentation-screen.jpg`;
  - implementado `TitlePresentation` (`godot/arena/title_presentation.gd` +
    `godot/arena/title_presentation.tscn`, configurado como `run/main_scene` em
    `godot/project.godot`) com transições suaves (`smoothstep` de `1,15 s`, cortina de
    *crossfade* de `0,65 s`, zoom sutil no logo e *slide + fade* no menu) em 5 fases
    controladas pelo DualSense:
    1. `EVENTS_DISCLAIMER`: grade com os 4 logos de eventos (UFC BJJ, ADCC, IBJJF e ONE
       Championship) e aviso legal de marcas registradas e finalidade estritamente
       educacional e sem fins lucrativos;
    2. `STUDIO_LOGO`: splash do logo `open-mat-logo.png` com fundo transparente;
    3. `PRESS_START`: capa *Open Mat 26* (`open-mat-26-presentation-screen.jpg`) com prompt
       pulsante do controle;
    4. `MAIN_MENU`: menu principal estilo NBA 2K sobre a arte de capa, com cartão de
       pré-visualização dos eventos (`PLAY NOW — UFC BJJ`, `TITLE BOUT — UFC BJJ`,
       `SUBMISSION DEFENSE`, `EVENTS SHOWCASE` e `QUIT`);
    5. `LOADING`: tela de carregamento broadcast com confronto, barra de progresso animada e
       dicas táticas de controle antes de entrar na arena;
  - implementado `BoutIntro` (`godot/arena/bout_intro.gd`): apresentação pré-luta dos
    lutadores antes do Round 1 (`RED_CORNER` → `BLUE_CORNER` → `TALE_OF_THE_TAPE` com
    encaração no centro e gesto `JA400_00_A` do árbitro, pulável com `✕`);
  - adicionada a opção `QUIT TO MAIN MENU` no `PauseMenu` (`godot/arena/pause_menu.gd`) para
    voltar da luta diretamente ao menu principal.
- **Câmera, Bowl e menu Start:**
  - `GrapplingCamera` estabilizada (foco só em pelve/cabeça, zona morta de guinada
    `0,22 rad`, órbita máxima `0,12 rad/s` e amortecimento suave);
  - logo da Monster ampliado nas rampas do bowl (`MONSTER_RAMP_FILL = 0.92` em
    `build_bowl_arena.gd` / `bowl_arena.tscn`);
  - painel `MOVES` do `PauseMenu` alinhado (`MOVES_WIDTH = 800`, cabeçalho com largura
    correspondente e cartão retangular sem cisalhamento proporcional à altura).
- **Validação visual pendente com o operador:** contato próximo nos golpes pareados sem
  engasgos, som de buzina/gongo e ida aos corners no intervalo, câmera estabilizada,
  tamanho do logo Monster e alinhamento do painel `MOVES`.

# Retomada — bowl UFC BJJ, bermudas, transições, relógio e juiz parado (27/11/2026)

- **Bowl** ([arena_bowl.md](arena_bowl.md#visual-do-ufc-bjj-27112026)): visual da foto de
  referência, com tatame azul-claro, octógono vermelho, Fight Pass no centro, 8 logos de
  patrocinadores nas rampas, cortinas pretas, colunas de luz e telão UFC BJJ.
- **Bermudas:** ajustadas à coxa (`RefereeOutfit.fit_trunks`), para não atravessarem o outro.
- **Transições:** mistura de 0,45 s e clipes a 85% da velocidade.
- **Relógio:** 5:00 mostrados correm 2,5× mais rápido (`clock_scale`).
- **Juiz:** fica parado enquanto o ponto atual serve.

# Retomada — corpos e juiz sem atravessar, calça reta (27/11/2026)

- **Detalhes:** [desempenho_corpos.md](desempenho_corpos.md), seção "Segunda rodada".
- **Corpos:** membros não entram além de metade do raio do núcleo do outro. Penetração
  funda em transições: de 12,6% para 2% dos quadros.
- **Juiz:**
  - REA: candidatos filtrados por lado (`0x82cbbcd8`/`0x82e80770`) e YCX carregados por
    `0x82bd0370`;
  - prefere não cruzar o eixo, desvia dos corpos e é empurrado para fora deles
    (≤ 3 mm medidos).
- **Calça:** o short vira a parte de cima da calça, encaixado ao raio medido da coxa.

# Retomada — 60 FPS, corpos, calça do juiz, arena em volta e estilo único (27/11/2026)

- **Desempenho** ([desempenho_corpos.md](desempenho_corpos.md)):
  - mistura de pose só nos 24 ossos animados;
  - sem `Area3D` por osso;
  - catálogo e sons pré-carregados;
  - física da arena de 3,15 para 1,41 ms; pior quadro de 198 para 18 ms.
- **Corpos:** `FighterSeparation` com o casco `detailed_42` do YCX (em pé: todas as
  esferas; engajados: núcleo, com 3 cm de tolerância). O reinício encaixa direto,
  sem mistura.
- **Juiz:** calça afinando por osso, com o short escondido por dentro.
- **Arena:** 7 blocos de cadeiras em volta do bowl (105). Torcida quase muda:
  −42 dB, reações só nos lances grandes.
- **Estilo:** minigame de finalização e menu Start no visual do HUD.
- **Testes:** `run_body_tests` (7) no `./tools/test`.

# Retomada — estamina original por round, IA cansada, menu e ajustes de cena (27/11/2026)

- **Estamina** ([estamina_rounds.md](estamina_rounds.md)):
  - o teto se gasta com a erosão original (`0x82c79db8`, `C007` 0,2, razão por técnica
    do catálogo);
  - gastar além de zero tira do teto, com piso de 30% (`C005`);
  - entre rounds volta só parte (`0x82c7b668`: 50% do perdido + 1,3·A·B·C);
  - parâmetros em `static_x:sys/prtb` → `0x83576fd0`.
- **IA:** descansa quando cansada, pensa mais devagar e quase não defende vazia. Em
  contato a recuperação é de 30%.
- **Menu Start:** Cross/A no `ui_accept` e Circle/B no `ui_cancel`. O Godot 4 não tem
  botões de controle nessas ações por padrão.
- **Cena:**
  - corners de pé num degrau atrás da borda do bowl;
  - 90 cadeiras espaçadas;
  - torcida a −34 dB;
  - HUD de transmissão embaixo.

# Retomada — pós-luta, corners, HUD de transmissão e torcida menor (27/11/2026)

- **Detalhes:** [cerimonia_pos_luta.md](cerimonia_pos_luta.md).
- **Pós-luta (`BoutCeremony`):** parada, separação (`JB101`), comemoração (`JB05x`/`JB15x`),
  replay da finalização (`ReplayRecorder`, 0,6×) e o juiz levantando a mão do vencedor
  (`JA408`/`JA409` + `TwoBoneIK3D`). Clipes originais `common_9.mpc` `J/B`
  (preset `ceremony`).
- **Juiz:** camiseta, calça e meia pretas (`RefereeOutfit`). `JA408` levanta a mão esquerda
  (+X), medido; o mapeamento anterior estava invertido.
- **Corners (`CornerTeam`):** 3 por lutador na borda do bowl, com camisa da cor do corner.
- **HUD (`ScoreboardHud`):** layout da transmissão UFC BJJ, com o logo do operador, a fonte
  Barlow Semi Condensed (OFL) e as bandeiras do flag-icons.
- **Torcida:** cerca de 20% das cadeiras (frente 45% → fundo 6%), leito a −27 dB.
- **Testes:** `run_ceremony_tests` (64) no `./tools/test`.

# Retomada — regras UFC BJJ, rounds e menu Start (27/11/2026)

- **Detalhes:** [regras_ufc_bjj.md](regras_ufc_bjj.md).
- **Regras:** `BoutRules` por federação/evento (UFC BJJ e UFC BJJ com disputa de cinturão).
  São 3 rounds de 5 min, com juízes em 10-Point Must e placar fechado; a disputa de
  cinturão tem round de campeonato se houver empate.
- **Menu Start:** Resume, Restart e Moves. O texto de comandos saiu da tela.
- **Interface em inglês:** todos os textos do jogo (posições, golpes, menu, placar, mensagens).
- **REA:** o recorte `judge_probe` achou as tabelas de juízes do MMA (`fjud`/`sjud`/`judl`),
  que não foram usadas.
- **Testes:** `run_rules_tests` no `./tools/test`.

# Retomada — torcida original no Bowl (27/11/2026)

- **Detalhes:** [torcida.md](torcida.md). Recortes `crowd_probe`, `crowd_module_probe`,
  `crowd_anim_probe`, `crowd_motion_probe`, `crowd_comp_probe`, `crowd_euler_probe`.
- **Formato comp decodificado** (`tools/audience_motion.py`, amostrador `0x82236550`):
  os 321 clipes de `audience_comp.mpc`; texturas `MCT1` decodificadas.
- **`Crowd`**: 12 pessoas originais nas cadeiras do Bowl, linhas/estados do
  `sys/aud_config`, medidor "voltagem" do `sys/voltage`, leito `CROWD_BED` e reações.
  Exportação: `python3 -m tools.export_crowd_assets --vgmstream …`.
- **Testes:** 188 Python e `run_crowd_tests` (30); a suíte completa passou.
- **Pendências para o operador:** ver e ouvir a torcida; a escala/decaimento do medidor,
  o mapeamento evento → reação e os estados de reação são protótipo.

# Retomada — SFX de luta e juiz por decomp REA (27/11/2026)

- **Detalhes, endereços e lacunas:** [sfx_juiz.md](sfx_juiz.md). Recortes
  `sfx_referee_probe`, `referee_ai_probe`, `referee_brain_probe` e
  `yanm_flag2000_probe` (capturas `ev_0dd84dab…`, `ev_fdd12536…`,
  `ev_85268ff2…`, `ev_abd6a457…`).
- **Áudio:** os pacotes Wwise `AKPK` estão extraídos em `extracted/sound/`
  (`tools/wwise_pck.py`). `tools/wwise_hirc.py` resolve os eventos até os
  `.wem`, decodificados com vgmstream (`~/tools/_dl/vgmstream`).
- **SFX:** o despachante YATR `0x82c28058` liga o `kind 0x33` a uma tabela de
  29 eventos (`0x82cf25b0`); o `kind 0x32` é vibração. `FightSfx` reproduz
  isso no Godot com 73 WAVs.
- **Juiz:**
  - posicionamento original `0x82e808c0`: 10 candidatos com os raios do
    `sys/refd_ufc` por posição;
  - estados `REF_*`, clipes `JA*` e canal YANM `0x2000`, agora decodificado;
  - `Referee` anda até o candidato válido mais próximo e encara os lutadores.
- **Integração:** `MatchPresence.install` liga juiz e SFX à arena.
- **Gestos** (recortes `referee_gesture_probe`, `referee_result_probe`):
  - `JA400` no início;
  - no tapout, o juiz vai ao lugar de parada e faz `JA417` (tipo 15, todo
    código `S`), ou `JA404/JA412` → `JA410` sem lugar;
  - depois anuncia o vencedor com `JA408/JA409`.
- **wwiser:** o dump confere com `tools/wwise_hirc.py`, e a conferência
  corrigiu os sons de plugin de fonte.
- **Formatadores:** `black`/`gdformat`/`gdlint` ficam em `.venv`.
- **Testes:** 180 Python e `run_referee_sfx_tests` (57) no `./tools/test`;
  a suíte completa passou.
- **Pendências para o operador:**
  - ouvir os sons;
  - ver o juiz em jogo: direções de `JA050`, pose e escolha de lugar.
- **Próximos passos:**
  - modelo paramétrico do juiz (`990/991.prm` + `figacce.mpc`);
  - gestos dos demais finais e lado de `JA408/JA409` (`0x82cb7468`);
  - avaliador final dos candidatos;
  - vibração `0x32`.

---

# Retomada — projeto renomeado para Open Mat (27/11/2026)

- **Novo nome:** *Open Mat* (antes `bjj-decomp`).
- **Onde mudou:**
  - `godot/project.godot` (`config/name`);
  - o título do HUD;
  - `AGENTS.md`;
  - o gerador do `tools/jboy_to_glb.py`.
- **Diretório:** agora `~/open-mat`. Deixei um link simbólico `~/bjj-decomp`
  para que os caminhos absolutos gravados nas evidências antigas
  (`analysis/**/capture.json` etc.) continuem válidos. Esses registros
  históricos não foram reescritos.

---

# Retomada — gabarito de rig para modelos do Tripo3D e repositório git (27/11/2026)

- **Gabarito de rig.** O operador gera modelos rigados no Tripo3D.
  - As animações originais movem só **23 ossos mais a raiz `null`**,
    medidos em todas as bibliotecas `.res`.
  - Gabarito: `inputs/rig_template/bjj_biped_template.{glb,fbx}`.
  - Especificação (nomes, hierarquia, pose A, cerca de 1,80 m):
    `inputs/rig_template/LEIAME.md`.
  - Gerador: `tools/export_rig_template.py`. Ele funde os pesos dos ossos de
    ajuda no ancestral mantido.
- **Blender.** Só em modo headless (`--background --python`), com
  `~/rea-work/tools/blender/blender` (4.2.3). O atalho `~/.local/bin/blender`
  aponta para um Blender do Windows que não existe mais.
- **Próximo passo de modelos.** Com o primeiro modelo em `inputs/modelos/`:
  1. conferir nomes e pose de repouso;
  2. exportar o `.glb`;
  3. integrar no `FighterRig`;
  4. renderizar a prévia lado a lado com o `001`.
- **SFX.** Existem em `DAT/sound/sound.pck` (cerca de 1,5 GB) e
  `events_structures.pck`, ambos pacotes Wwise `AKPK`. O índice ainda não foi
  lido. Plano: extrair os `.wem`, converter com vgmstream e ligar aos eventos
  `YATR`.
- **Git.** O diretório virou repositório. O `.gitignore` exclui:
  - ISO, XEX, ELF, `extracted/` e `analysis/decompiled/`;
  - os dumps de seção, o cache `.godot/` e o bundle duplicado.

---

# Retomada — oponente com IA a partir do ai_script.pac original (27/11/2026)

- **Fonte da IA.** `DAT/ai/ai_script.pac` traz a IA original em Lua de texto
  puro: `GrdAction`, `C1_BJJ` etc.
  - `ai.pac` traz a árvore de decisão: 1.305 nós em `GrdAction`, com peso e
    máscara de nível, e as condições em `_If.bin`.
  - O REA (recorte `ai_tree_probe`) confirmou a regra de nível
    `(1 << (5 − nível)) & máscara` em `0x82d9a6d0` e a roleta proporcional
    em `0x82d938f0`.
  - Leitor: `tools/ai_tree.py`. Relatório: `analysis/ai/grd_action_tree.json`.
- **Oponente.** O vermelho agora luta (`OpponentBrain` e `OpponentDriver`):
  - em pé, anda até a distância de luta e pressiona ou circula;
  - em qualquer posição, faz transições, quedas e finalizações;
  - bloqueia as suas transições pelas fórmulas `TRB`/`TRR` e contra-ataca;
  - o repertório cresce com o nível.
- **Mudanças de controle e correções.**
  - O R2 do jogador defende só os ataques do vermelho.
  - Nas finalizações do vermelho, você defende pelo RS.
  - O sprawl passou a deixar por cima quem defendeu a queda.
  - Pré-geração de espelhos implementada (`MirrorPrebake`, um papel por
    quadro com a posição estável).
- **Detalhes e lacunas:** [ia_oponente.md](ia_oponente.md).
- **Para a próxima sessão:**
  - decodificar os operandos de `_If.bin` e os IDs de `Player.Act` para usar
    a árvore original diretamente;
  - variantes de idle `_01`;
  - locomoção original (ver abaixo).

---

# Retomada — sincronização dos clipes e variantes de C071T4T0 (24/11/2026)

- As misturas direcionais ocupam as entradas 5 e 6 da tabela de 16
  registros em `lutador+0x5f34`. O laço em `0x82d7b2b8` sincroniza
  reprodutores a partir dos índices da tabela. O método `+0x50` da
  vtable `0x82139950` sincroniza tempos e copia canais de pose.
  O laço pula a fração angular no campo `+4`. Seguir a combinação de
  canais e a atualização `0x82ca74d8` → `0x82c9bcf0` até a translação
  por quadro.
- `0x82c27d58` aplica um ajuste angular à raiz. Para os estados 4–6 de
  `lutador+0x668c`, o alvo vem de `lutador+0x66c0`. Rastrear a origem
  desse ângulo e quando esse caminho é ativado em `WALK`/`RUN`.
- Entre as 30 tabelas com `C071T4T0`, 11 especificam `HB226`, 18
  especificam `HB220` e a linha-base depende da substituição por lutador.
  `0x82ef2718` monta o descritor de consulta com `+0x14 = 0`.
  Seguir a escrita desse campo após a consulta e o ramo paralelo que
  consome o descritor em `lutador+0x3ad0`.
- [Relatório e recortes REA](locomocao_papeis_xenon.md). `./tools/test`
  passou com 159 testes Python e 6.702 verificações Godot.

---

# Retomada — mistura direcional e despacho de HB226 (24/11/2026)

- `0x82e47bf8` aplica uma curva cúbica ao ângulo dentro de cada setor de
  45°. `0x82d7ab48` grava a fração do ângulo processado para os dois
  clipes vizinhos em `lutador+0x5f74` e, com o segundo par ativo, em
  `+0x5f80`. Seguir os registros de mistura e o vínculo de grupo via
  `0x82b98c68` até a translação por quadro e determinar a regra de giro.
- `C07c12` (`HB226`) tem `wdms+4 = 601`, fora do ramo
  `0x82dc7138` → `0x82dc3888`. Os campos de ação parceira de seu
  registro `wdat` são vazios. `0x82dcb1e8` pode reaproveitar um
  descritor ativo do oponente via `0x82dc3d60`. Falta identificar o
  ramo que liga a técnica ao executor no fluxo nativo.
- A sessão registrou análise estática e seis recortes no
  [relatório](locomocao_papeis_xenon.md). `./tools/test` passou com 159
  testes Python e 6.702 verificações Godot. Idles alternativos e pré-geração
  de espelhos seguem pendentes.

---

# Retomada — A/B gerado para as classes de chão 606/607 (24/11/2026)

- `tools/original_commands.py` emite `blue` para 191 comandos de chão a
  partir de `wdat+0x34` → `wdms+0xa`. Classe 606 (`T/U/E`) mantém o papel
  inicial. Classe 607 (`S`) usa A. O medidor verifica o encaixe e resolve
  a trilha de entrada por pose nos 64 comandos restantes.
- `original_routes.json` ficou idêntico após regeneração, com 243 rotas
  jogáveis, das quais 181 têm atribuição gerada a partir das tabelas.
  A suíte de rotas agora verifica a trilha efetivamente reproduzida.
  `./tools/test` passou com 159 testes Python e 6.702 verificações Godot.
- `0x82dc3888` enfileira uma consulta diretamente no `+0x65a0` do oponente.
  Verificar `0x82dc7138` → `0x82dc3888` e `0x82dcb1e8` → `0x82dc3d60`
  para ligar `HB226` ao fluxo de execução. Para locomoção, seguir os pesos
  dos clipes vizinhos e a aplicação do deslocamento em `0x82d7b590`.
  Os idles alternativos e a pré-geração de espelhos seguem pendentes.
  [Relatório](locomocao_papeis_xenon.md)

---

# Retomada — YANM de navegação e letra da folha A/B (24/11/2026)

- `tools/yanm_decoder.py` lê os cabeçalhos compactos `0x02NN` e os
  descritores com bit `0x20`. Decodificação sequencial passou nas 501
  folhas de `navigation.mpc`. As amostras de `Bip` mostram vetores de
  deslocamento das séries direcionais e velocidades entre 1,33–1,54 m/s
  (`AK100`) e 2,88–5,85 m/s (`AE000`) a 60 quadros/s. A rotação residual
  fina, o peso final entre direções, a aplicação do deslocamento e o giro
  no executável continuam abertos.
- `0x8223c920` forma a letra da folha como `'A' + papel`. No caminho
  `0x82ba8618` → `0x82c238a8` → `0x8223dde0`, o valor vem de
  `lutador+0x6c64`. O seguidor usa o mesmo campo em `0x82c64bf0`.
  O campo `lutador+0x5668` sinaliza despacho ao oponente na ação pendente.
  Nas 221 rotas jogáveis com encaixe A/B distinguível, `wdms+0xa == 607`
  coincide com trilha A e as classes 606/−1 com o papel inicial. Para
  trocar a heurística, confirmar a origem de `+0x5668` e o caso `HB226`.
- Provas, métricas e recortes em [locomocao_papeis_xenon.md](locomocao_papeis_xenon.md).
  O protótipo segue com 243 de 255 rotas e footwork procedural. Idles
  alternativos e pré-geração de espelhos continuam pendentes.
  `./tools/test` passou com 157 testes Python e 6.464 verificações Godot.

---

# Retomada — navegação em pé e trilhas A/B no Xenon (24/11/2026)

- `acno` + `acms` identificam as séries de `WALK`, `STEP` e `RUN` em
  `navigation.mpc`. `0x82e60470` liga os campos do controle aos seletores
  `0x82e48918` (andar) e `0x82e3c7c0` (correr). `0x82d7b590` carrega as duas
  direções vizinhas a partir do ângulo contínuo. Continuar pelo consumo dos
  dois descritores para recuperar pesos, velocidade e giro, e pelo leitor
  YANM para entender os descritores largos e o cabeçalho `0x0218`.
- As linhas `S` aparecem também no papel `1`. `59000` corresponde a
  `A000S2S1` com `010900` (L1+R3 no despacho observado). `DB250` está em
  `A06`/`A07`, ambos agrupados indevidamente sob `NEUTRAL` pelo gerador.
  O vínculo de condutor e o evento `0x92` estão confirmados em código.
  Falta resolver a letra da folha que chega ao player para substituir a
  heurística de pose. Continuar pelo método virtual `+0x74` de `0x82c238a8`.
- `HB000_01` e `HW000_01` não aparecem no inventário. A primeira pose de
  `HA000_01`/`HR000_01` tem os mesmos erros angulares que `_00` para os
  laços retidos. Medir fases dos idles e o encaixe no rig antes de habilitar
  as rotas. Pré-geração de espelhos ainda pendente.
- Evidências, endereços e limites em [locomocao_papeis_xenon.md](locomocao_papeis_xenon.md).
  O protótipo segue com 243 de 255 rotas originais e footwork procedural.
  `./tools/test` passou com 155 testes Python e 6.464 verificações Godot.

---

# PRÓXIMA SESSÃO — novo decomp: locomoção original e dono de cada golpe (24/11/2026)

Pedido do operador: "fazer um novo decomp pra descobrir de fato como fazer a
locomoção perfeita e quais golpes vão em cima ou não" (ex.: "L1+○ submit
inside heel hook que o vermelho pega").

## Estado ao fechar esta sessão

- Erro `Could not find script for class "PairedMotionMirror"` ao rodar um
  teste direto: cache de classes do Godot desatualizado (classes novas só são
  registradas na importação). O código está correto (cópia limpa importada:
  2126/2126). Use `./tools/test` ou `./tools/godot_test <nome_do_teste>`
  (importa antes de rodar).
- Correção parcial já aplicada: em posições simétricas (em pé e clinch) a
  medição de trilha por pose é **cega** — trocar A/B equivale a girar o par
  180° (diferença medida 0,0 m em 39 rotas). Agora, se a diferença < 2 cm,
  vale a regra REA "quem inicia joga a trilha A" (`0x82ba8618`). Rotas que não
  começam na pose da posição (erro de início > 0,30 m) ficam fora: `59000`
  original (o L1+○ do vermelho) e `DB250` em pé. 243 de 255 rotas jogáveis.

## 1. Dono de cada ação (quem é A no clipe) — decomp

Hoje a trilha do azul vem de medição de pose; isso falha em pares simétricos
e não diz **quem executa** a ação (atacante × reação do oponente). Fazer:
- REA em `0x82ba8618` (executa a ação; evento YATR `0x92` inverte papéis) e
  em `0x82e74ee0` (comando → ação): como a técnica decide qual lutador toca a
  trilha A — iniciador sempre A? e o caractere de papel da posição (`J050` vs
  `J051`)?
- `wdat` tipo 2: campo de "ator" e `inverts_role` (já no catálogo) — cruzar
  com os casos medidos: `HB226` (iniciador por baixo toca **B**), `HB26x`
  (por baixo toca **A**), `HA264` (A → B).
- Ações `S` da tabela de posição: confirmar se `S0/S1/S3…` são de quem está na
  posição (papel 0/1) e qual botão (código `09`; R3 = 1000).
- Resultado esperado: substituir a heurística de pose por dado original em
  `tools/original_commands.py` (campo `blue` direto), mantendo a medição só
  como verificação.

## 2. Locomoção em pé original — decomp

Hoje: footwork procedural (idle `AA000` + passos de base fixa com IK), firme
mas inventado. Os `AA7xx` são giros de reposicionamento com troca de base, e
as tabelas `wazatbl` só ligam `AA2xx/AA6xx` a comandos do RS (fintas,
investidas, `AA101` entrada de queda). Fazer:
- Achar o controlador dos estados `WALK`(1)/`STEP`(2)/`RUN`(6)
  (`state_names.json`): quem lê os comandos LS `2001..2008` / flicks
  `2060..2067` (`0x82d83358` quantiza LS; `0x82d834e8` tabela física) fora do
  chão. Ponto de partida: vtables de pé/clinch `0x82153190..0x82153a90`
  (`+0x7c = 0x82db9048`, `+0x5c = 0x82db2068` → `0x82d87218` → `0x82d86ed0`).
- Quais motions esses estados tocam (IDs numéricos no código, não em `wazatbl`),
  velocidade (constante? deslocamento do clipe?), mistura por direção, troca
  de base e giro para o oponente.
- Verificar se há ciclos de andar por direção em outro MPC (`common_1`/
  `move.mpc`) ligados por esse código.

## 3. Outros pendentes desta sessão

- Laços de mesma posição com variante `_01` (`HA222/223_01`, `HB224/225_01`,
  `HW221_01`, `HR221_01`) começam numa variante de idle (`XY000_01`): exportar
  as variantes e deixar a rota escolher o idle de origem/destino.
- Custo do espelhamento sob demanda (≈ 25 ms por segundo de animação na
  primeira vez): pré-gerar ao entrar num lado espelhado.

---

# Retomada — colapso de malha corrigido e footwork de base firme (24/11/2026)

- Colapso (dedos/gordura/torção esticados): espelhamento gravava ossos de
  ajuda no lado errado; corrigido (só ossos animados, pares `l_/r_`, reset
  por quadro, turtle regenerado).
- Movimentação: passos procedurais de base fixa (step-drag) com IK sobre o
  idle original; sem os passos de giro `AA7xx`. [movimentacao_livre.md](movimentacao_livre.md).

---

# Retomada — Bowl ampliado e movimentação livre definitiva (24/11/2026)

- Bowl: centro = área do octógono original (+44%), paredes 1,5 m × 0,9 m,
  estúdio ×1,44; lutadores não sobem as paredes. [arena_bowl.md](arena_bowl.md).
- Movimentação: passos originais com deslocamento real, base (pé da frente)
  rastreada com passos espelhados e escolha por pose, trava de pé com IK.
  Escorregamento médio 1,14 → 0,48 m/s. [movimentacao_livre.md](movimentacao_livre.md).

---

# Retomada — arena Bowl no lugar do octógono (24/11/2026)

- Bowl do operador importado (gerador portado, sem o explorador de
  teclado/mouse); lutadores limitados ao topo das rampas e apoiados na
  altura da rampa. Octógono e estádio original não são mais instanciados.
  Detalhes: [arena_bowl.md](arena_bowl.md).

---

# Retomada — clinch pelas costas pela dupla esgrima; variantes de clipe (24/11/2026)

- `CD502` (dupla esgrima → clinch pelas costas, RS ↙/↘) entrou no jogo:
  o idle do clinch pelas costas é `CH010`, não `CH000`. Os laços de mesma
  posição usam a variante `_01` do catálogo. 253 de 255 rotas originais
  jogáveis (resta `HA224` por baixo). Single leg inalterado (pedido do
  operador). Detalhes: [comandos_originais.md](comandos_originais.md).

---

# Retomada — espelhamento em tempo real, T-pose do flying armbar, costas (24/11/2026)

- **Sallaverry trocava de lado**: o lado agora persiste em todas as posições
  (só em pé volta ao padrão) e qualquer clipe é espelhado sob demanda
  (`MirrorBaker`). Corte medido antes: 0,50 m. 231 rotas originais jogáveis.
- **Flying armbar em T-pose**: canal YANM `0x0004` não era decodificado;
  `LH000` corrigido (REA `0x822455d8`/`0x8223ee48`).
- **Body lock pelas costas**: existe (`CLINCH_BACK`, com piggyback choke e
  quedas para turtle/cem-quilos), mas no original não há entrada a partir do
  bodylock nem do single leg; entradas: dupla esgrima `CD502` (retida: cai
  numa variante de idle) e em pé `MC103`.
- Detalhes: [comandos_originais.md](comandos_originais.md).

---

# Retomada — comandos originais (RS direcional) e posições novas (24/11/2026)

- **Escopo** (operador): sem grogue/caído; sem grade (tatame, ringue Pride,
  bowl UFC BJJ a desenhar). Grafo: [grafo_tecnicas.md](grafo_tecnicas.md).
- **RS direcional como o original**: tabela posição + papel + direção →
  técnica recuperada de `wazatbl`/`tmlist`/`wdat` + tabela do controle
  `0x821504e8`; trilhas/lados medidos por pose. 201 rotas originais
  jogáveis (as curadas têm prioridade); cobertura do grafo no escopo:
  198 de 423 (antes 81 de 643, contando grade/grogue). Posições novas: montada com clinch,
  meia-guarda fechada, borboleta, rubber guard, crucifixo, Sallaverry,
  costas por cima (face up / body triangle), clinch pelas costas; 9
  finalizações novas (americanas, guilhotina, gogoplata, mata-leões…).
  Detalhes: [comandos_originais.md](comandos_originais.md).
- **Próximo**: espelhamento em tempo de execução no `FighterRig` (libera 25
  rotas e corrige o salto de ≈ 0,31 m das curadas `CB501`/`CE501`); variantes
  de idle `_01/_02` (libera 29); reações do Vermelho; alternativas por lutador
  do `tmlist`.

`./tools/test`: 153 Python; Godot arena 1933, rotas originais 868 (novo),
demais inalterados; zero falhas. Validação visual pendente.

---

# Retomada — single leg e cinturada (24/11/2026)

- Single leg em pé com L1+L2+RS (adaptação: no original só existe na grade);
  quedas para cem-quilos (lado espelhado) e guarda fechada, soltar com L3.
- **R1+RS** novo modificador: single leg → cinturada (`EL402`) e dupla
  esgrima → cinturada (`CD501`). Cinturada com três quedas.
- Detalhes e medições: [single_leg_cinturada.md](single_leg_cinturada.md).
  Grafo regenerado: [grafo_tecnicas.md](grafo_tecnicas.md).

---

# Retomada — flying armbar e grafo completo de técnicas (24/11/2026)

- **Flying armbar**: L1+X no Single Collar Tie (`CB800` original) → armlock
  da guarda (`LH000`), com tapout `LH020`, troca para triângulo e volta.
  Também L1+X no over-under = pular para inside heel hook (`CE800`).
- **Guarda aberta por baixo** passou a ter ataques (triângulo, kimura,
  omoplata, armlock) e fechar a guarda; soltar uma finalização da guarda leva
  para lá. Detalhes: [chaves_perna_guarda.md](chaves_perna_guarda.md#flying-armbar-e-armlock-da-guarda-24112026).
- **Grafo completo**: [grafo_tecnicas.md](grafo_tecnicas.md), gerado por
  `python3 -m tools.technique_coverage`. 643 arestas originais únicas em 71
  estados de origem; 74 jogáveis. Fora de grade/rocked (dano por golpe): 443.
- **Próximos blocos, por ordem de retorno**: (1) reações do Vermelho/defesa
  (`T`/`U`, `E`, escapes `L?031/032`); (2) estados ainda sem rota:
  `GROUND_MOUNTCLINCH`, `GROUND_HALFGUARDCLINCH`, `GROUND_BUTTERFLYGUARDCLINCH`,
  `GROUND_RUBBERGUARDCLINCH`, `GROUND_CRUCIFIX`, `GROUND_SALLAVERYCLINCH`,
  `GROUND_BACKMOUNTFACEUP(BODYTRIANGLE)`, `CLINCH_BODYLOCK`, `CLINCH_BACK`,
  `DOWN`; (3) variantes de grade (`*_CAGE`); (4) `ROCKED` depende de golpes,
  fora do escopo sem trocação.

`./tools/test`: 143 Python; Godot arena 1804, conclusão 232, ataques da
guarda 39 (novo), demais inalterados; zero falhas. Validação visual pendente.

---

# Retomada — lado da raspagem e espaço do Imanari roll (24/11/2026)

- Raspagem pelo outro lado (`HB227`, espelho de `HB226`) mantém o lado: o
  cem-quilos, a kimura e o tapout dele agora têm versões espelhadas; o lado
  volta ao padrão em montada/costas/guarda.
- Imanari roll só sai entre 1,0 e 1,8 m de distância.
- Detalhes: [chaves_perna_guarda.md](chaves_perna_guarda.md#correções-após-validação-do-operador-24112026).

`./tools/test`: 138 Python; Godot arena 1688, turtle/lados 2124, demais
inalterados; zero falhas. Validação visual pendente com o operador.

---

# Retomada — olhos (cílios), double leg, puxada para guarda e chaves de perna (24/11/2026)

- **Olhos brancos — causa real**: `001_t.ymx` ("teeth" no exportador) é o
  cartão de cílios; era pintado de branco opaco. Agora usa o
  `001_eyelash.dds` original com alfa. Confirmado por captura renderizada
  (Xvfb/OpenGL3). [olhos_lutadores.md](olhos_lutadores.md).
- **Double leg**: L2+RS agora funciona andando; alcance do shot 1,80 m.
- **Chaves de perna**: da guarda aberta (por cima) L1+X/△/○/□ = kneebar/heel
  hook/achilles/toe hold; em pé L1+△ = rolamento para inside heel hook;
  trocas entre chaves e tapouts originais.
- **Puxada para guarda**: L1+L2+RS nos quatro clinches; azul fica por baixo
  (`blue_track`), com raspagens (RS, L1+RS) e triângulo/kimura/omoplata.
  [chaves_perna_guarda.md](chaves_perna_guarda.md).

`./tools/test`: 138 testes Python; Godot: regras 16, arena 1662, atributos 67,
minigame 40, câmera 398, apresentação 53, locomoção 367, olhos 134,
conclusão 218, turtle 1578, ciclos 15 — zero falhas, log sem erros.
Validação visual pendente: olhos/cílios no jogo, shot andando, entradas e
holds das chaves de perna, puxada e raspagens.

---

# Retomada — turtle por lado, ciclos de animação e pupilas (24/11/2026)

Continuação (Claude Code) da sessão Codex `01a20b00-…`, interrompida por limite
de uso com três subtarefas abertas.

- **Turtle**: concluído pela sessão anterior. HM200/HM201 preservam o lado;
  HR201 volta a turtle; L3 volta por HT200 invertido; `TurtleSide` mantém o
  lado nos idles. [turtle_lados.md](turtle_lados.md).
- **Ciclos**: `AnimationCycle` respeita janelas YATR 0/1 e mistura a emenda.
  Corrigido bug: fim arredondado parava o player e o clip reiniciava no quadro
  0 sem mistura (o "salto" relatado). Novo `run_animation_cycle_tests.gd`.
  [ciclos_animacao.md](ciclos_animacao.md).
- **Olhos**: causa demonstrada — LODs gerados pelo Godot removiam os vértices
  das pupilas. `generate_lods=false` no GLB; regressão de zero LODs.
  [olhos_lutadores.md](olhos_lutadores.md).
- Barras de stamina em 14 px (antes 18).

`./tools/test`: 133 testes Python; Godot: regras 16, arena 1144, atributos 67,
minigame 40, câmera 398, apresentação 53, locomoção 367, olhos 126,
conclusão 106, turtle 1578, ciclos 15 — zero falhas. Validação visual com o
operador: lado do turtle, retorno L3, idles/passos sem salto, pupilas perto e
longe. Sonda `motion_cycle_bounds_probe` sem captura registrada.

---

# Retomada — grade, movimentação livre e desistência (24/11/2026)

Corrigidos os cinco pontos relatados pelo operador:

- `CageContact` bloqueia os volumes YCX de ambos os lutadores contra os oito
  planos internos da grade após cada pose; em pares move o anchor compartilhado.
  As Area3D existentes eram sensores e não bloqueavam movimento por transform.
- `StandingLocomotion`: LS move no plano da câmera, sem órbita obrigatória,
  limite de distância ao oponente ou empurrão automático. Passos originais usam
  guarda do idle no tronco/braços para não parecerem busca de collar tie.
- Clinch continua no RS, **sem R1**, conforme esclarecimento do operador.
  Reutilizadas evidências REA/Ghidra da ponte física de comandos. LS não inicia
  pegadas; RS precisa gesto novo a partir do centro. Minigame continua só RS.
- Barras azul/vermelha afinadas de 36 para 18 px; gráfico original preservado.
- Olhos usam diffuse original com material unshaded e sem especular branco.
  Geometria, UV e winding conferidos; reflexo PBR é hipótese, não causa visual
  demonstrada. A aparência ainda precisa conferência humana.
- Sucesso no minigame toca o par original de desistência para cada uma das sete
  técnicas, uma vez; preserva pose final até Menu reiniciar. Nova biblioteca
  separada, sem reexportar o GLB. Três sondas novas REA/Ghidra e comparação de
  trajetórias distinguem clips de batida, fuga e levantar.

Documentação: [locomocao_grade.md](locomocao_grade.md),
[desistencia_animada.md](desistencia_animada.md),
[olhos_lutadores.md](olhos_lutadores.md). Evidências de tapout em
`analysis/evidence/submission_finish_findings.json`; diagnóstico ocular em
`analysis/eye_assets/material_diagnostics.json`.

`./tools/test`: 132 testes Python; verificações Godot: regras 16, arena 1135,
atributos 67, minigame 40, câmera 398, apresentação 53, locomoção/grade 367,
olhos 124, conclusão 106. Total Godot: 2306, zero falhas e sem erros no log.
Validação visual permanece com o operador: passos/guarda, bloqueio na grade,
leitura das pupilas e contato das batidas nas sete técnicas. Não executado o
jogo Xbox 360. Estádio/câmeras e suporte exclusivo para controle preservados.

---

# Retomada — olhos originais e stamina visual (24/11/2026)

Descomprimida a textura original `all.tex/001_eye.dds`, MCT2 com componentes
BC1/LZX. Não usa mais íris procedural. Os quatro mipmaps originais estão em
`analysis/eye_assets/eye_diffuse_original.dds`, fora de `res://`. Ambos os DDS
`eye_diffuse.dds` e `eye_diffuse_runtime.dds` têm cadeia completa: acrescentam
os quatro níveis menores exigidos pelo Godot sem alterar os originais.
Corrigido carregamento da prévia/editor pelo caminho canônico, que ainda
apontava ao DDS parcial na primeira correção. Material `yVFighterEye` dedicado
nos dois rigs; pele das pálpebras separada. Comando de reprodução:
`python3 -m tools.export_fighter_eye_assets`. [Detalhes](olhos_lutadores.md).

Duas barras visuais, azul/vermelha, substituem stamina numérica e atributos no
HUD. Os atributos continuam ativos nas regras. Recuperado o gráfico original
`S_barSub` em `DAT/hud/exh_ppv.pac`: Xenos tiled DXT5 com endian 8in16.
Nova sonda REA/Ghidra em `analysis/motion_assets/original_stamina_hud_probe/`
confirma current/base e ceiling/base. Layout e tintas são adaptações.
Reprodução: `python3 -m tools.export_stamina_hud_assets`.
[Documentação e IDs de evidência](barra_original_assets.md).

`./tools/test`: 130 testes Python e verificações Godot: regras 16, arena 1135,
atributos 67, finalizações 40, câmera 398, apresentação 53; zero falhas e sem
erros de carregamento. Regressões incluem fixture comprimido, hashes do DDS,
LZX, cadeia de mipmaps, materiais reais dos dois rigs e barras/fadiga/reinício.
Resumo: `analysis/evidence/eyes_stamina_findings.json`.

Validação visual pendente com o operador: orientação e cor dos olhos, contraste
e proporção das barras, sobreposição do HUD de finalizações. Controle continua
exclusivo para gamepad; nenhuma tecla adicionada. Estádio e câmera preservados.

---

# Retomada — estádio vazio e câmera dinâmica (23/11/2026)

Adicionado estádio original `DAT/stage/0000.pac` ao redor do octógono.
`godot/assets/stadium/` contém 72 malhas estáticas, 68 DDS e mapa de materiais
completo. `EmptyStadium` instancia arquitetura e assentos, sem carregar pools
de público, personagens, FX ou monitores. A meia arquibancada foi espelhada
em X como escolha documentada de reconstrução. A cena recebeu luzes de apoio
para o interior. Entradas originais preservadas.

`GrapplingCamera` substitui a câmera fixa e recebe os dois rigs pelo pai.
Depois das poses e apoio no tatame, acompanha cabeça/pelve/mãos/pés de ambos,
com foco antecipado, giro limitado e ajustes suaves de distância/altura/FOV
por estado: em pé, clinch, chão, finalização, transição e fim de luta.
Mantém altura >= 3 m, margem de grade de 0,45 m e far de 240 m.
Não adiciona teclado; o código principal continua abaixo de 500 linhas.

Duas novas sondas REA/Ghidra via instalação principal, linguagem Xenon:

- `analysis/motion_assets/stadium_camera_probe/`: Evidence
  `ev_f51aa656b33b53f6f1e9e6ddbda281f6eacae3752ccc0722c5683bc0d9df467e`,
  17 funções exportadas, zero falhas de exportação.
- `analysis/motion_assets/stadium_camera_followup_probe/`: Evidence
  `ev_ea3caa651be6930979b960697a489a2868ccabeb9e78f048fafed7e83568bf13`,
  25 funções exportadas, zero falhas de exportação. Auxiliares podem se repetir;
  essas contagens não representam funções distintas somáveis.

Captures terminaram com código 0 e cleanup verificado. Evidências, hashes,
endereços e escolhas em `analysis/evidence/stadium_camera_findings.json`;
bundle MCP em `stadium_camera.session.bundle.json`, no mesmo diretório.
O original separa PAC do estádio/octógono, listas de arquitetura/público,
tracks `Camera(%d)`/`fov.Camera(%d)` e conjuntos CURCamera por motion.
Perfis e suavização do protótipo são adaptações, não cópia exata da direção
original. Não foi executado o jogo Xbox 360.

Reprodução: `python3 -m tools.export_stadium_assets godot/assets/stadium`.
Documentação: [estadio_assets.md](estadio_assets.md) e
[cameras_grappling.md](cameras_grappling.md).
`./tools/test`: 115 testes Python; 16 verificações das regras, 1135 da arena,
67 de atributos, 40 de finalizações e 398 da câmera; todas passaram.
Inclui enquadramento com rigs reais nas posições disponíveis, as oito
paredes, taxa de quadros, continuidade e materiais do estádio.

Validação visual pendente com o operador: arquibancadas vazias completas,
costura do espelho, transparências, iluminação interior, leitura dos corpos,
ritmo dos enquadramentos e oclusões. Não há raycast contra o estádio; a
segurança da câmera cobre chão e limites da cage.

---

# Retomada — jogo exclusivo para controle (23/11/2026)

O operador definiu que não existe suporte a teclado. Removidos todos os
`InputEventKey` das ações do projeto e todas as leituras diretas de teclado
da arena. LS movimenta; RS controla a disputa de finalizações; L1+botões
frontais seleciona a técnica; L3 solta; Menu reinicia. HUD e documentação
atual não mostram mais setas, WASD, Ctrl, Shift, E ou Enter.

Regressões verificam que teclado não movimenta nem altera o octógono, Ctrl
não substitui L2 e as ações de jogo aceitam apenas eventos de controle.
`./tools/test`: 105 testes Python, 16 verificações das regras, 602 da arena,
67 de atributos e 40 do minigame; todas passaram.
As referências a teclado abaixo são checkpoints históricos substituídos.

---

# Retomada — minigame e atributos de grappling jogáveis (23/11/2026)

Estado atual: disputa **SUBMIT_LINEAR** conectada à arena, octógono no HUD,
RS/setas, IA determinística, sobreposição fracionária, barra decrescente,
fuga animada e tapout com fim de luta. Enter/Menu reinicia; L3/E solta mesmo
sem estamina. A disputa começa somente após a animação de encaixe.
`train_submission_defense` no inspector permite controlar a barra vermelha.

Nova análise REA/Ghidra em `analysis/motion_assets/submission_playable_probe/`:
Evidence de decompilação `ev_7c438e36e826ced14cf75257a58d2ef2d234595d276d9a1d0390e8900306fd28`;
34 funções exportadas, zero falhas de exportação. Capture concluído normalmente
e recursos encerrados. Não iniciar exportação em massa. Ver
[finalizacoes.md](finalizacoes.md) para endereços, hashes, decisões e limites.

Sete notas tipadas 0..100 em `GrapplingAttributes`: força, QI, ataque/defesa
de grappling, ataque/defesa de finalizações e cardio. `GrapplingEffort` adapta
custos, consumo contínuo e regeneração; cardio define capacidade e erosão.
`SubmissionContest` injeta os dois perfis e pools e atualiza escores com fadiga.
A arena usa os dois recursos em `godot/grappling/profiles/`; o HUD mostra
notas e estamina atual/teto/base. Transições sem fôlego são recusadas; estamina
e técnica afetam a janela defensiva. Não há recuperação durante esforço ativo.

Os nomes/pesos das notas são uma adaptação explícita: não há mapeamento
comprovado aos IDs originais. Os parâmetros de velocidade/largura carregados
em execução continuam desconhecidos, zerados na imagem estática. Somente a
estrutura recuperada está corroborada. Não foi implementado SUBMIT_ISOLATION
nem o blend esquelético original dos 20 estágios. Ver também
[atributos_grappling.md](atributos_grappling.md).

Suíte: 105 testes Python; 16 verificações das regras, 589 da arena, 67 de
atributos e 40 do minigame. `./tools/test` executa todas. Validação visual e
DualSense continua com o operador. A pendência antiga de `gdformat` permanece:
versão fixada, mas ferramenta não disponível no ambiente restrito.

---

# Retomada — finalizações em L1 + botões frontais (23/11/2026)

Novo mapa solicitado pelo operador: **L1+X** seleciona `sub`, **L1+Triângulo**
seleciona `sub_alt`, **L1+Círculo** seleciona `sub_third` e **L1+Quadrado**
seleciona `sub_fourth`. Os dois últimos ficam reservados até haver rotas
configuradas na posição; não consomem estamina nem iniciam uma técnica
substituta. Na montada: L1+X = katagatame, L1+Triângulo = armlock.
R3 deixou de iniciar finalizações. O HUD mostra apenas as opções disponíveis.
Teclado: Shift+J/I/L/K corresponde a X/Triângulo/Círculo/Quadrado; L3/E
continua desfazendo uma finalização.

A seleção exige uma nova pressão do botão frontal com L1 já pressionado;
manter o botão não repete a ação. Pressões durante uma transição são
consumidas sem deixar uma finalização enfileirada para depois.
`./tools/test`: 105 testes Python, 16 verificações das regras e 543 da arena.
As regressões cobrem os quatro vínculos, exigência de L1, ausência de repetição,
rotas da montada e HUD. Validação física no DualSense permanece com o operador.

---

# Retomada — correções visuais relatadas pelo operador (23/11/2026)

Esta seção é o estado atual e substitui os checkpoints operacionais abaixo.
O operador relatou caminhada tentando collar tie, transições cem-quilos ↔
norte-sul com defeito, lutadores flutuando, saída dos ganchos com destino
incorreto e falta de armlock da montada.

- **Entrada:** LS movimenta sem armar gesto de clinch. Para clinch em pé,
  solte LS, centralize RS e faça um novo flick. O gesto não se repete mantendo
  RS inclinado. A leitura usa o primeiro controle com mapeamento conhecido
  pelo Godot, evitando interfaces desconhecidas com gatilhos nos eixos de RS.
  Diagonais completas são normalizadas. Teclado mantém WASD.
- **Cem-quilos ↔ norte-sul:** mantidos HG200/HQ201, cujos destinos já eram
  compatíveis no catálogo. O alinhamento agora ajusta os dois torsos por
  mínimos quadrados no plano, e a mistura interpola as poses dos ossos em
  coordenadas globais. A combinação anterior de tween da âncora com mistura
  dos ossos locais criava arcos grandes ao mudar a origem canônica do clipe.
  Animações A/B são amostradas manualmente no mesmo tick de física a 60 Hz;
  sinais de término são entregues depois de aplicar a pose.
- **Tatame:** uma correção vertical comum usa as superfícies das 16 esferas
  YCX de cada lutador, com margem de 2 mm. Permite descer o par e preserva
  a altura relativa entre os lutadores. Substitui a elevação independente
  baseada apenas nas origens dos ossos. YCX é uma aproximação da pele.
- **Ganchos:** HM200/HM201 agora terminam em `GROUND_BACKSIDECTRL`, idle
  HT000: adversário em turtle, controle por cima sem ganchos. Dali, RS usa
  HT201 para cem-quilos, L1+RS usa HT203 para recolocar ganchos e L3 usa
  HT200 para front headlock.
- **Montada:** R3 mantém katagatame (HJ250 → LC000); **L1+R3** ataca armlock
  (HJ251 → LD000). L3 desfaz o armlock reproduzindo a entrada ao contrário
  e volta à montada. Esta saída reversa é uma escolha de apresentação do
  protótipo, não uma ação original estabelecida por engenharia reversa.
- **Recursos:** reexportado apenas o lutador para as duas cópias do bundle;
  182 clipes, 28 malhas, 167 ossos. Grade e texturas preservadas. Hashes,
  fontes e limites em `analysis/evidence/arena_corrections_20261123.json`.
- **Testes:** `./tools/test`: 105 testes Python, 16 verificações das regras
  GDScript e 520 verificações de integração. Incluem as 53 rotas, início
  contínuo da pose global, três ciclos cem-quilos ↔ norte-sul amostrados a
  60 Hz, apoio estável em todas as posições e WASD sem entrada de clinch.
  O teste de continuidade limita deslocamento por tick de pelvis/torso/cabeça;
  não exige que uma sequência retorne à mesma coordenada, pois os clipes
  originais deslocam e giram os lutadores durante a técnica.

**Validação humana pendente:** abrir `godot --path godot` e conferir caminhada
com DualSense, contato da malha com o tatame, ida/volta de norte-sul, remoção e
recolocação de ganchos e as duas finalizações da montada. Headless verifica
estados e continuidade numérica, sem aprovação visual. O minijogo de
finalizações continua sem simulação interativa conectada à arena.

---

# Retomada — continuação de 23/11/2026 (arena e testes)

Esta seção substitui o estado operacional dos checkpoints abaixo. Não há histórico
Git disponível: `.git` é um diretório vazio; as últimas alterações foram lidas
pelos arquivos e pelas datas de modificação.

- **Motor:** Godot `4.7.2.stable.official.ed1daf0bf`, disponível no `PATH` e
  fixado em `godot/ENGINE_VERSION`. O projeto já declarava `4.7`; a referência
  antiga a 4.3 e a ausência de Godot estavam desatualizadas.
- **Validação:** `./tools/test` executa 105 testes Python, 16 verificações das
  regras GDScript e 358 verificações da arena, todas passando. A integração
  instancia a cena e percorre as 48 rotas com `AnimationPlayer.advance`,
  sem esperar tempo real. `./tools/test --python-only` executa apenas Python.
  O runner importa os recursos e usa diretórios XDG temporários, sem gravar
  configurações no diretório pessoal do operador.
- **Correção de recursos:** o GLB continha 122 clipes, enquanto 20 rotas já
  referenciavam clipes ausentes. Reexportado com `tools/export_godot_assets.py`
  para `/tmp/bjj-bundle-continuation`; sincronizados somente GLB e eventos
  YATR do lutador em `godot/assets` e `analysis/motion_assets/godot_bundle`.
  Agora há 172 clipes, inclusive os passos em pé. A geometria da grade e as
  texturas existentes foram preservadas. Manifestos tiveram contagens do
  lutador e tamanho/contagem de malhas da grade corrigidos pelo GLB real.
- **Correção de transições:** a arena verifica ambos os clipes A/B da ação
  e da posição de destino antes de gastar estamina ou iniciar finalização.
  Comandos durante uma transição são ignorados; um término que não corresponde
  ao clipe ativo não conclui a ação. Regressões cobrem também defesa com sprawl
  e cancelamento de passagem no chão.
- **Organização:** tabelas de posições, títulos e rotas em
  `godot/arena/grappling_routes.gd`; a arena ficou abaixo de 500 linhas.
- **Proveniência local:** hashes anterior/atual e diferenças de clipes em
  `analysis/evidence/arena_continuation_20261123.json`. Nenhuma nova análise
  de binário foi necessária; foram reutilizados os decodificadores existentes.
- **Formatação:** `gdtoolkit==4.5.0` fixado em `tools/requirements-dev.txt`.
  `gdformat` não estava instalado; a instalação falhou por indisponibilidade
  de DNS no sandbox. Formatação automática permanece pendente.

**Limites e próximo passo:** abrir `godot --path godot` e validar visualmente
as animações A/B, continuidade das transições, contato com tatame/grade e
controle DualSense. Headless confirma execução e estados, não a correção
visual nem a correspondência biomecânica dos nomes escolhidos nas rotas.
O minijogo de finalização ainda é iniciado pela arena, mas não recebe passos
de simulação/entradas nela; a defesa R2 é uma simplificação do protótipo.
Não declarar engenharia reversa globalmente concluída: as evidências são
estáticas e existem lacunas registradas nas análises anteriores.

Documentação oficial consultada: [AnimationPlayer](https://docs.godotengine.org/en/stable/classes/class_animationplayer.html),
[organização de cenas](https://docs.godotengine.org/en/stable/tutorials/best_practices/scene_organization.html),
[boas práticas](https://docs.godotengine.org/en/stable/tutorials/best_practices/index.html),
[tipagem](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/static_typing.html) e
[estilo GDScript](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/gdscript_styleguide.html).

---

# Retomada — checkpoint de 23/11/2026 (fim da sessão longa)

**Para o próximo agente: leia esta seção primeiro.** Depois AGENTS.md e
`docs/grappling.md` (fonte detalhada de tudo abaixo). Não reiniciar a
exportação em massa. Suíte atual: **77 testes** (`./tools/test`), todos OK.

## Estado em uma página

Cadeia de grappling estabelecida (código + dados, estática):

1. **Estados/posições**: enum em `0x83334570` (`tools/state_names.py` →
   `analysis/motion_assets/state_names.json`): 0–15 em pé, 50–54 grade,
   100–141 clinch, 200–253 chão, 300–357/400–453 finalizações LINEAR/ISOLATION.
   Par = papel A, ímpar = B. `sys/pptb` (`tools/position_numbers.py`) dá o
   código de 3 letras (`I05` = GROUND_MOUNT…); painel `0x821561c0`
   (`tools/position_names.py`).
2. **Técnica → posição**: `wdat` (`tools/wdat_table.py`) → índice em
   `sys/wdms` (`tools/ms_table.py`); `wdms+0` = posição durante a ação, gravada
   no lutador por `0x82c5f948` (`+0x563c/+0x563e`, código em `+0x5638`).
3. **Fim da motion**: último evento YATR `0xdf` (campos a/b por lutador) →
   `sys/jatb` → número de ação → `sys/acno` (`tools/action_numbers.py`) →
   `acms[+0]` → nova posição; 84% coerente com `posMv`
   (`motion_end_positions.py`).
4. **Papel A/B**: não está nas tabelas; `0x82b9a478` = `lutador+0x6c60 != -1`
   (conduzido = B); só `0x82ba8618` liga (alvo.+0x6c60 = quem inicia → A);
   eventos `0x92` (todos com a=1) invertem o papel (raspagens).
5. **Vantagem**: `sys/psbb` tabela 0 (pares somando 100;
   `tools/position_params.py`); `0x82dd1760` classifica transições em 13
   categorias → contadores/estatísticas.
6. **Catálogo por posição**: `static_x:sys/alist` (`tools/action_list.py`):
   `char[3]` = papel (`0` = A, `1` = B); `T`/`U` = pares de direções de
   transição (não Top/Under; 328 `T` e 328 `U` em 1:1); `S` = finalização;
   `E` = saída/levantar; `V` = clinch break/queda; `char[6]='F'` = grade;
   `char[7]='0'/'1'` = menor/maior. `posTbl+5` separa em pé(0)/clinch(1)/chão(2)/sub(3).
   `0x82ef9098` remapeia `I/J/K/L` via `psbb` tabela 2 (`pid 16/17`, tabela
   de offsets em `0x8215f6a0`).
7. **Ponte completa controle → comando → técnica**:
   - `0x82c1d0d0` → `0x82d83ad0` → `0x82d83358`/`0x82d834e8` (tabela de 147
     entradas em `0x821504e8..0x82150bcc`) converte controle físico em
     `cmd_id` decimal: `0..299` golpes (`dir_LS*60 + mod + btn`),
     `1000..1129` grappling/RS (`1000` = R3 finalização; `1001..1008` = 8
     direções RS com remap amador `0x82dcf668` + `psbb` tabela 2;
     `1060..1067` = gestos/arcos RS, `+10` com L1/LB = maior), `2000..2119`
     LS (`2000` = L3 saída/levantar no chão). Modificadores `+0x1b4`:
     L1/LB `+10`, L2/LT `+20`, R1/RB `+30`, R2/RT `+40`, L1+L2 `+50`.
   - `0x82e74ee0` → `0x82e97840` lê o buffer `lutador+0x524c`, checa `YATR`
     `0xdd`/`0xec(a=1)` (abertura) e `0x10` (âncora), consulta `game_x:sys/comb`
     (`0x82efbe48` → `0x82efb798`, tolerância `20.0` quadros em `0x8333a518`),
     resolve `cmd_id` em `0x82dbf348` (em pé/clinch `0x82db9048`/`0x82db2068`;
     chão `0x82dcd918`/`0x82dc2960`) e dispara `0x82ba8618`.
8. **Defesa de transição e reversões** (`sub_and_reversal_probe` `ev_74436371…`):
   - `0x82dcf808` compara o quadro atual da transição com `wdat(kind=2)+0x60 >> 25`
     (7 bits c/ sinal; **524 técnicas de grappling** com janela de **13–25 quadros**
     a 60 fps; `-1` → fallback `YATR 0`): retorna `3` = Reversal, `1` = Block,
     `2` = direção errada, `4` = antecipado. `0x82e62108` espelha flicks RS
     (`1003↔1004`, `1008↔1006`, `1013↔1014`, `1018↔1016`).
9. **Sistema completo de finalizações (`SUBMIT_LINEAR` + `SUBMIT_ISOLATION`)**
   (`submission_core_probe` `ev_68f1bf72…`, `submission_octagon_probe`
   `ev_5473cecb…`, `sub_math_probe` `ev_b626d3fc…`, `sub_octagon_math_probe`
   `ev_9bd5d604…`):
   - `wdms/acms+2`: `14 (0xe)` = `SUBMIT_LINEAR` (300–357; RS 4-way em
     `0x82d83ad0`), `15 (0xf)` = `SUBMIT_ISOLATION` (400–453).
   - `sub_state` (`0x82ea1808`, ctor `0x82cf6c10`, vtable `0x82143e28`, início
     `0x82cf9508`): `0x82cf3ff8` calcula escores com estamina
     (`+0xf20/+0xf1c`) e atributos; `0x82cf63d0` carrega os 28 parâmetros
     `S00..S27` (atacante/defensor).
   - **Octógono (`sub_state+0xa8`)**: `0x82cf4810` define ângulos `[0°, 360°)`
     e larguras de barra (atacante/defensor) com deadzone RS `0.7f`
     (`DAT_8333b824`); `0x82cf5420` lê o ângulo contínuo do RS; `0x82cf5b58`
     decai a barra do atacante e recalcula taxa; medidor inteiro
     `sub_state+0x94 ∈ [-100, +100]` (`0x82cf3450` / `0x82cf3490`) →
     `0x82e31d98` suaviza (10 quadros) para `sub_state+0x210 ∈ [-1.0, +1.0]` →
     20 estágios `"00".."19"` (`0x82e32408`) + blend (`0x82e33848`) → tapout
     ou escape `"70"`/`"72"` (`0x82e32af8`).
   - **`SUBMIT_ISOLATION`**: timer `sub_state+0x23c` + escolhas simultâneas em
     `+0x240/+0x244` (`0x82ea1a08`/`0x82ea1bc8`: `0`=hold `S0/D0`, `2`=RS
     esq/dir `T0/D2`, `3`=L1+RS `T1`, `4`=break `B0`, `6`=nenhuma) resolvidas
     por `0x82ea22d8` → `0x82cf3d40` → `S0/S1/T0/T1/B0` ou `D0/D1/D2`.
10. **Quedas agarradas, clinch, postura e estamina** (`stand_clinch_stamina_probe` `ev_0ca95446…`):
    - **Clinch e grade**: 21 posições (`100..141`, 8 na grade `*_CAGE_*`); 13 técnicas `Stand→Clinch`, 3 `Stand→Ground/Sprawl`, **197 técnicas** `Clinch→Ground` (quedas/puxadas), 53 `Clinch↔Clinch`. `0x82db7ef0` reutiliza `0x82dcf808` para defesa/reversão no clinch e na grade.
    - **Postura no chão**: **94 técnicas** alternam `Clinched ↔ Postured` e `*_CAGE` (`0x82dc7138`).
    - **Estamina de 2 níveis** (`0x82c79db8` / `0x82c7b748`): curto prazo (`+0xf20`) + teto máximo (`+0xf1c`), custos por técnica via `0x82ef2470` (atacante), `0x82ef2560` (defensor) e perda de teto máximo em `wdat+0x28` (`>>9 & 0x7f` e `& 0x7f`, `×0.01`); flags de fadiga `+0x2c8c` (temporária) e `+0x2c90` (permanente).
11. **Física, colisão, modelos 3D e animações** ([`docs/fisica_animacao_3d.md`](fisica_animacao_3d.md), `cage_and_yanm_probe` `ev_f35e3c4b…`):
    - **Cage (`DAT/stage/octagon_00.pac` → `octagon.ycx`, 592 B + `0x82df1870`)**: 9 boxes de 64 B (1 chão `1200×1200×100 cm` em `Y=0` + 8 paredes `420×20×200 cm`, apótema **`463 cm = 4,63 m`**, diâmetro **`9,26 m`**, `Y` negativo = para cima); `0x82df1870` instancia os 8 sensores de parede em `0x82154e58` (`R = 460 cm`, margem `450 cm` em `0x833338e0`) + `octagon_60.hkx` (Havok) + malhas `oct*.ymx` (`JBOY`).
    - **Colisão dos lutadores (`001.pac → col.pac`)**: mesmo formato `YCX` — `1.ycx` (16 esferas principais) e `0.ycx` (42 esferas detalhadas) presas aos ossos via `bone_hash` + `ragdoll_60.hkx` (Havok 60 ossos, rig 3ds Max Biped).
    - **Modelos 3D e texturas (`001.ymx`, `oct*.ymx`, `*.tex`)**: `YZLI` (16 B + zlib) → **`JBOY`** (`YOBJ` BE), 167 ossos (`80 B` cada), descritores de malha `0xb8` B (`+0x68` vértices 28 B `{pos, normal, rgba}`, `+0x6c` skinning 32 B `{4×(u8 bone_idx, f32 weight)}`, `+0x70` UVs 8 B, `+0x9c` triangle strip `u16`); texturas `*.tex` → `YZLI` → **`.dds` padrão (DXT1/DXT5, sem swizzle)**.
    - **Animações (`YANM`, `0x8223edc8` / `0x827a46c8` / `0x8223f780` / `0x8223fbc0` / `0x82240080`, `yanm_rot_probe` `ev_18f1551b…`)**: hash **`rol32(h, 7) ^ byte`** (23/23 ossos `Bip*`); ordem Euler **`q = qZ * qY * qX`** (`0x827a46c8`); quantização em 2 camadas (base `π/128` + resíduo fino `π/4608` ou `π/11520`, spline cúbica ou linear); translação `0x8000` `[scale, ox, oy, oz]`; sincronização **A+B** embutida no root (`A` `0x3e8b9726` em `(0,0,0) 0°`, `B` `0x3e8b97a6` em `(0,0,-100 cm) -180°`).
12. **Grafo**: `analysis/motion_assets/technique_graph.py` → `technique_graph.json`
    (+ `inverts_role`), nomes em `named_technique_edges.json`
    (rodar com `PYTHONPATH=.:analysis/motion_assets`).

## Onde paramos (exatamente)

**Engenharia reversa estática 100% fechada + exportador Python (`tools/`) + projeto Godot 4.3 inicializado em `godot/`** (`./tools/test` = **98/98 OK** em 0.33s):
- `tools/grappling_catalog.py`, `tools/ycx_reader.py`, `tools/yanm_decoder.py`, `tools/jboy_to_glb.py`, `tools/export_godot_assets.py` (+ testes em `tests/`).
- `godot/` (versão fixada: **Godot 4.3**, Forward Plus, 60 Hz):
  - `godot/assets/`: bundle completo (`grappling_catalog.json`, `cage/octagon.glb` + 43 `.dds` + 9 boxes, `fighters/001/fighter_001.glb` com 167 ossos e 48 clipes A/B + 11 `.dds` + colisores + `yatr_events.json`).
  - `godot/grappling/`: regras puras tipadas (`stamina_pool.gd`, `input_ring_buffer.gd`, `submission_octagon.gd`, `octagon_boundary.gd`, `grapple_state_machine.gd`).
  - `godot/arena/`: `octagon_arena.gd`, `fighter_rig.gd`, `grappling_arena.gd`, `grappling_arena.tscn`.
  - `godot/tests/run_grappling_tests.gd`: suíte headless GDScript (`godot --headless --path godot -s tests/run_grappling_tests.gd`).
- **Pendência para o operador humano:** abrir `godot --path godot --editor` (ou rodar `godot --path godot` e a suíte headless) para validação visual do cage, lutadores, animações pareadas A+B e entradas do controle PS5 DualSense (`godot` não estava no `PATH` deste ambiente).

## Como rodar um recorte (receita usada em todas as sondas)

```sh
PYTHONPATH=. python3 analysis/motion_assets/prepare_probe.py <nome> --functions 0x...
```
Depois `mcp__rea__capture_process_scenario` com `executable: sh`,
`arguments: ["analysis/motion_assets/<nome>/run.sh"]`, `working_directory`
= raiz do repo, `timeout_ms`=`idle_timeout_ms`=420000, `finalization_ms` 5000 e
env: `REA_CLI_ENTRY` (ver abaixo), `GHIDRA_INSTALL_DIR`, `JAVA_HOME`,
`REA_ANALYSIS_PROVIDER=ghidra`, `REA_GHIDRA_LANGUAGE_ID=PowerPC:BE:64:Xenon`,
`REA_GHIDRA_DISABLED_ANALYZERS=Stack,PowerPC Constant Reference Analyzer,Function ID,Apply Data Archives,Decompiler Switch Analysis,Call Convention ID`,
`REA_GHIDRA_SEED_FILE=<repo>/analysis/motion_assets/<nome>/seeds.tsv`,
`REA_GHIDRA_STARTUP_TIMEOUT_MS=300000`. Saída em
`<nome>/functions/functions/0x….c`. `halt_baddata` costuma ser desvio de
cauda para fora do recorte: conferir bytes antes de culpar o decodificador.
Varreduras estáticas úteis: `scan_table_lookup_callers.py <alvos>` (chamadores
via `bl`), `prepare_probe.global_users` (lis+addi), deslocamentos com
`lwz/stw` (script ad hoc). Prefixar comandos com `export _ZO_DOCTOR=0` (aviso
do zoxide). Recortes `prepare_*` recusam diretórios existentes.

---

# Retomada — checkpoint de 23/11/2026

Leia este arquivo primeiro na próxima sessão. O operador pediu para registrar
o trabalho e montar um plano antes do limite de contexto. Não retomar a
exportação em massa como ação padrão.

**Atualização (continuação de 23/11/2026):** passos 1 e 2 do plano concluídos.
VMX128 resolvido no controle: veja "Controle VMX128 com a linguagem Xenon"
abaixo. O próximo passo pendente é o 3 (ou o 4, se o 3 não for necessário
à pergunta escolhida).

## Objetivo e decisões vigentes

- Estudo pessoal, educacional e não comercial das mecânicas de grappling
  sem kimono para um futuro protótipo Godot.
- Engenharia reversa nativa via REA, com Ghidra como provedor. Usar a
  instalação principal, sem cópias paralelas. Validação visual é humana.
- Priorizar perguntas específicas e conhecimento público já existente para
  o mesmo jogo. Separar metadados, inferências e observações de execução.
- A contagem de arquivos `.c` não é uma medida de compreensão do jogo.
  Não foi criado projeto Godot e não foi executado nenhum port do jogo.

## Ponto de parada e processos

O experimento mais recente terminou normalmente: capture REA com exit code 0,
`owned_process_group=verified` e `temporary_root=removed`. Depois,
`close_binary` concluiu com `result:null`. Não há análise intencionalmente
deixada em execução. Checkpoint em `analysis/preparation_audit/stop_status.json`.

O repositório não tinha `.git` nesta sessão. Não há commits novos. O texto
antigo de AGENTS.md dizendo que só existe o guia está desatualizado: há
ferramentas, testes, arquivos extraídos e análises que precisam ser preservados.

Última suíte executada: **29 testes passaram** em `./tools/test`. Os seis
testes novos são de `tests/test_reference_hints.py`. Não houve mudanças em
funções das ferramentas depois dessa execução; só scripts de experimento,
extrações de Evidence e documentação foram acrescentados.

Mensagem sugerida para iniciar a próxima sessão:
"Leia AGENTS.md e docs/proxima_sessao.md. Retome pelo primeiro passo pendente,
preservando as evidências e sem reiniciar a exportação em massa."

## Identidade da entrada e preparação já verificada

| Artefato | SHA-256 |
| --- | --- |
| ISO | `227cf4fe6c2a36857fe654d3c8413dd20a83eb1493d53f2e8a4ef469f56812dd` |
| `extracted/default.xex` (20.856.832 bytes) | `39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8` |
| `extracted/default.memory.bin` | `bdd3456c797eea197305f4181a8de2f7ebbdbf988817f58475cc05f8eaae3a98` |
| `extracted/default.analysis.elf` | `46c1cfeca5078048e0a9652e6a6d7e8aaa24fb61b4dd3a9e35742b33dfda61b5` |

O XEX já foi decifrado antes do Ghidra. Não repetir tentativas de decifragem
como explicação para instruções VMX128 não reconhecidas.

- O descritor deste XEX usa AES e compressão básica por blocos/zeros;
  não requer LZX. Base `0x82000000`, entrada `0x823c7e68`.
- A imagem expandida tem `0x1638000` bytes. A cauda explícita de 32 KiB de
  zeros completa `0x1640000`, o tamanho declarado na segurança.
- **356/356 hashes encadeados de páginas e 2/2 de tabelas de imports passam**.
  A última página também passa com a cauda de zeros. Isso confere consistência
  com digests embutidos; assinatura RSA não foi validada.
- `SizeOfImage` PE declara `0x1858600`; isso ainda não justifica preencher
  os intervalos adicionais. `.reloc` não está integralmente presente.
- O ELF transporta bytes/endereço de 11 seções; não é o PE original nem um
  loader XEX completo. As cópias das seções foram comparadas por RVA.
- Há 557 registros de imports em `xam.xex` e `xboxkrnl.exe`; eles não são
  557 funções distintas. O inventário diferencia registros de ponteiro/thunk.

Resultados: `analysis/preparation_audit/audit.json`, `integrity_verified.json`.
Reprodução offline, escolhendo relatório ainda inexistente:

```sh
python3 -m tools.xex_integrity extracted/default.xex extracted/default.memory.bin /tmp/ufc-integrity-next.json
```

## Cobertura antiga: preservar, sem interpretar como total

- 26.382 arquivos de funções foram conferidos por SHA-256, sem divergências
  e sem arquivos fora do journal. Nenhum lote geral novo foi iniciado depois
  da pausa pedida pelo operador.
- 36.081 é a detecção histórica do carregamento genérico, não o número
  estabelecido de funções do jogo. Os 9.699 restantes desse inventário não
  definem a quantidade real de trabalho restante.
- `.pdata` tem 47.145 entradas distintas, com comprimentos não nulos e
  intervalos em seções executáveis. Inclui tipos diferentes e não contém
  necessariamente todas as funções pequenas sem frame de pilha.
- Há funções truncadas, chamadas com retorno inferido incorretamente e
  instruções não suportadas. Consulte as limitações por função no journal.

Checkpoint: `analysis/evidence/decompilation_status.json`.
Não editar os `.c`, índices e journals de exportação para "corrigir" resultados.

## Referências externas baixadas em commits fixos

Em `analysis/references/ufc_projects/manifest.json` estão os 13 arquivos,
URLs, commits e SHA-256 locais. Árvores dos repositórios também foram salvas.
Nenhum código dessas fontes foi executado; são snapshots para leitura.

| Projeto | Commit |
| --- | --- |
| `360recomper/UFC3ReX` | `bd1b09b19355e532dd28ba5f6e1988c6501731e6` |
| `automoto/Unchallenged3` | `47921ade7678b4b5def6cd6935b9ade3f161841d` |
| `MrJeff20/ufc_undisputed_recomp` | `0ec312915dc2e11eb05d4d00d3e865fad1ea361e` |

**Descoberta mais importante desta sessão:** o `docs/STATUS.md` do MrJeff20
documenta exatamente o mesmo tamanho e SHA-256 do nosso XEX. Sua configuração
também coincide com os oito auxiliares que localizamos. Isso é correspondência
com a identidade documentada pelo autor, não reprodução de seus testes ou
observação de sua entrada binária remota.

O STATUS é um histórico longo. Há correções posteriores às primeiras seções;
não interpretar os avisos antigos como estado final. O relato de "zero
instruções desconhecidas" e compilação sem erros não demonstra equivalência
semântica. Há discussões posteriores de CR6, vetores, packing e aliasing.

Outras referências pesquisadas: `emoose/xbox-reversing`, `emoose/idaxex`,
`hedge-dev/XenonRecomp`, documentação oficial ReXGlue, XEO3 Recomp Kit e
UFC3MONS. Ler `docs/ferramentas_xenon.md`. O kit XEO3 exige outro ambiente;
um port completo não foi estabelecido como próximo marco.

## Comparação ampliada dos hints

Resultado: `analysis/preparation_audit/reference_comparison/comparison.json`.

| Snapshot | Hints de funções | Ponteiros anotados/conferidos | Hooks excluídos |
| --- | --- | --- | --- |
| UFC3ReX | 81 | **61/61 coincidem** | 19 |
| Unchallenged3 | 21 | Não anotados nesse arquivo | 0 |

Os 21 hints do Unchallenged3 estão contidos nos 81 do UFC3ReX. Todos os 81
ficam fora dos intervalos da `.pdata` local. Só um deles aparece entre os
exports antigos existentes. Isso não prova que os demais estejam ausentes de
todo o inventário histórico, pois a exportação foi parcial.

Também foram localizados 11 registros de switch tables no snapshot do MrJeff20.
As tabelas foram contadas, mas sua semântica não foi validada ou importada.

Ferramenta nova: `tools/reference_hints.py`, com testes sintéticos para as
duas formas de TOML, exclusão de hooks, endereços inválidos, ponteiros e `.pdata`.
Runner reproduzível (somente arquivos locais, sem rede):

```sh
PYTHONPATH=. python3 analysis/preparation_audit/compare_reference_hints.py --output /tmp/ufc-reference-next
```

Os arquivos `all_hints.review.tsv` e `pointer_hints.review.tsv` são candidatos
para revisão, não uma lista inteira de funções já validadas pelo Ghidra.
Não os aplicar automaticamente ao executável completo. Nenhum hook de mod,
patch de gameplay ou patch de runtime foi aplicado ao jogo.

## Evidências focadas concluídas

### Controle anterior: `0x82e0a610`

O export geral antigo reconheceu só oito bytes. `.pdata` descreve 384 bytes.
Dois recortes controlados reconheceram os 384; o recorte sem auxiliares termina
em `halt_baddata`, e o recorte com auxiliares não apresenta esse truncamento.
Isso não prova que acrescentar auxiliares, isoladamente, conserta a análise
geral: o contexto dos recortes também é diferente. Há 11 chamadas não resolvidas
na variante com auxiliares. Não executar novamente sem uma pergunta nova.

Arquivos: `analysis/preparation_audit/control_probe/`, especialmente
`comparison.json`, `.evidence.json`, `.asm` e `.c`.

### Nova amostra: dois hints externos e um controle VMX128

Preparação: `analysis/preparation_audit/prepare_reference_probe.py`.
Execução: `analysis/preparation_audit/run_reference_probe.sh`, via capturador REA.
Resultados completos: `analysis/preparation_audit/reference_probe/results.json`.
Carrier SHA-256: `12b85778ae5c3df1f9314303fb860de8128a900854a8730b08111ade6bdde59d`.
Seeds e intervalos do recorte são escolhas explícitas do analista. A maioria
do código do jogo foi omitida; isso limita chamadas e contexto disponíveis.

| Entrada | Resultado observado no REA/Ghidra |
| --- | --- |
| `0x82220ca8` | 16 bytes, termina em `blr`; grava `r4` em `r3 + 0x1a080`. Significado do objeto/campo desconhecido. |
| `0x82de5c18` | 8 bytes: `addi r5,r3,0x12c` e branch a `0x82de5910`; wrapper curto, sem significado de gameplay estabelecido. |
| `0x82efd4c4` | Só decodifica `li r11,-0x400` (4 bytes); para em `halt_baddata` antes da instrução VMX128 seguinte em `0x82efd4c8`. |

Evidence IDs, respectivamente:

- `ev_2ddb691577d9afc9b65037656ac06a2247fa02e3b80c194cb215d5e1e104181f`
- `ev_5527e72338504785efc47f90fc9ec67dec4e773cfa8f70b74605b957f6234706`
- `ev_14a06c8a6c05e69f662b3c8485a8af14ab93c78c67430ba8158c0738954821fc`

Os dois primeiros confirmam corpos pequenos decodificáveis nas entradas
selecionadas. Não são observações de execução. O terceiro é uma reprodução
concreta da limitação da linguagem PowerPC genérica para esta instrução.

### Controle VMX128 com a linguagem Xenon (concluído)

Com aprovação do operador, a extensão GhidraXenon (freeqaz, commit
`3db42fe`) foi copiada para a **instalação principal**, em
`Ghidra/Extensions/GhidraXenon`. Não é uma cópia do Ghidra. Motivo: o REA
só admite linguagens de `<install>/Ghidra/Processors` e
`<install>/Ghidra/Extensions` (`dist/ghidra/GhidraLanguageCatalog.js`);
diretórios de usuário não servem. Hashes dos 26 arquivos e o rollback
(`rm -r` do diretório) estão em `analysis/evidence/xenon_extension_install.json`.

O mesmo carrier (`12b85778…`) foi reanalisado só com
`REA_GHIDRA_LANGUAGE_ID=PowerPC:BE:64:Xenon`; os analyzers desativados são
os mesmos. Seeds: `savevmx_64` e `restvmx_64`. A expectativa vem de bytes
brutos, sem decodificador (`expected.json`). Scripts:
`prepare_xenon_probe.py`, `run_xenon_probe.sh` e `summarize_xenon_probe.py`.
O resultado está em `analysis/preparation_audit/xenon_probe/results.json`.

| Entrada | Corpo REA/Ghidra | Esperado | Assembly |
| --- | --- | --- | --- |
| `0x82efd4c4` | `0x82efd4c4–0x82efd6c7`, 516 B, sem `halt_baddata` | 516 B | `li r11,-0x400` / `stvx128 vr64,r11,r12` … `stvx128 vr127` / `blr` |
| `0x82efd75c` | `0x82efd75c–0x82efd95f`, 516 B, sem `halt_baddata` | 516 B | `li r11,-0x400` / `lvx128 vr64,r11,r12` … `lvx128 vr127` / `blr` |

Evidence IDs: `ev_89b769acddf0b42b7e994aca52c21fc235d7b074fbf5371c3dbdc459eab0708e`
e `ev_e4177d8fd4b74178d6f84758494b9cc80636eaed0fbb99d4b5e3e9f98e0450b1`.
Captura: `ev_4769f942…`, com exit 0, `owned_process_group=verified` e
`temporary_root=removed`.

Limites: esse resultado demonstra decodificação **estática** de
`stvx128`/`lvx128` nesses auxiliares. A semântica P-code das 77 opcodes
VMX128 da extensão não foi validada contra hardware ou emulador. As funções
vetoriais do jogo ainda devem ser conferidas caso a caso. O export geral
antigo foi feito com `64-32addr` e **não** foi refeito.

Armadilhas desta rodada:

- O `capture_process_scenario` tem `idle_timeout_ms` padrão de 30 s, e o
  script não escreve no terminal. A primeira tentativa foi morta por
  ociosidade e deixou um Java órfão, que foi encerrado manualmente com o
  temp root removido. Use `idle_timeout_ms` ≈ `timeout_ms`.
- Há dois Java/Ghidra antigos fora do REA (PIDs 173613 e 7858, um deles com
  o JDK 25 de `.local-tools`). Não são desta rodada e foram deixados intactos.
- Comandos de shell que começam com `cd` às vezes travam no hook do zoxide.
  Prefira caminhos absolutos ou `cd` dentro de `&&` com `timeout`.

## Ambiente e armadilhas operacionais

- REA 6.8.0; Ghidra 12.1.3; JDK 21.0.13+9. Reutilizados, sem instalação nova.
- CLI REA: `/home/rodrigosimon/.npm/_npx/da7caeae9db9c589/node_modules/rea-agents/scripts/rea.mjs`.
- Ghidra: `/home/rodrigosimon/tools/ghidra_12.1.3_PUBLIC`.
- JDK: `/home/rodrigosimon/tools/jdk-21.0.13+9`.
- Linguagem usada nos controles antigos e no export geral: `PowerPC:BE:64:64-32addr`.
  Para recortes novos, usar `PowerPC:BE:64:Xenon` (instalada; ver acima).
- Analyzers desativados nos controles: `Stack`, `PowerPC Constant Reference Analyzer`,
  `Function ID`, `Apply Data Archives`, `Decompiler Switch Analysis`, `Call Convention ID`.
- O shell restrito pode iniciar Java, mas bloqueia o bind do socket do bridge.
  As análises que concluíram usaram o CLI dentro de `capture_process_scenario`
  do REA. Não interpretar início de Java como análise concluída.
- O cliente MCP tem timeout de 450 s; aumentar só o timeout do comando não
  contorna esse limite. Manter experimentos pequenos. Se houver timeout sem
  resultado REA, verificar o estado antes de repetir qualquer análise.
- A instalação principal do Ghidra estava sem permissão de escrita na sessão
  anterior. Nesta continuação, ela tinha permissão, e a única alteração
  aprovada foi `Ghidra/Extensions/GhidraXenon`. Não modificar a configuração
  global nem instalar outro motor.
- `/tmp/bjj-xenon-extension` é a origem preparada (identidade em
  `analysis/evidence/xenon_extension.json`). A extensão **ativa** é a cópia em
  `Ghidra/Extensions/GhidraXenon`. Não reinstalar: confira primeiro os hashes
  em `xenon_extension_install.json`.
- Black 25.1.0 fixado em `tools/requirements-dev.txt`. A sessão usou
  `/tmp/bjj-format-env/bin/black`. Esse ambiente pode não existir na próxima.
  Com o sandbox atual, formatar um arquivo por chamada evita o forkserver
  que tenta criar outro socket.
- Os scripts `prepare_*_probe.py` recusam recriar diretórios existentes;
  os `run_*_probe.sh` redirecionam saídas para nomes fixos. Preservar as
  evidências atuais e mudar a saída para uma nova rodada antes de repetir.

## Plano da próxima sessão, por ordem

Passos 1 e 2 estão **concluídos** (o hash do XEX confere; o controle VMX128
decodifica com a linguagem Xenon). O passo 4 teve o primeiro marco: o
carregador, o dono e os formatos de `posTbl`/`posMv` foram confirmados e a
consulta `0x82c87670` foi lida. Veja a última seção de `docs/grappling.md`.
A chave de `posMv` foi decodificada: é um ID `XXddd_dd` empacotado por
`0x8223a618`, não um hash. Suíte: **36 testes**. Os dois Java/Ghidra órfãos
antigos foram encerrados com autorização do operador. `DAT/motion/` foi extraído e
catalogado (`tools/motion_mpc.py`). As chaves de `posMv` correspondem a
motions reais: 2.496/2.496 no lado 0 e 445/446 no lado 1. As folhas são blocos
`YANM`/`YATR`; a linha do tempo de eventos `YATR` foi lida em todas as
folhas (`tools/yanm_chunks.py`). `sys/wtbp` é uma tabela de técnicas
(`wazatbl`, 65.834 linhas, `tools/waza_table.py`) ligada ao banco de
motions `0x83577768`. Suíte: **47 testes**. Para recortes novos, use
`analysis/motion_assets/prepare_probe.py`. Cada lutador recebe uma tabela própria:
a base `wazatbl` + `static_x:sys/tmlist`/`careermove`, ligada a registros
de `wdat` (`0x82ef3920`). `wdat` foi decodificado estruturalmente
(árvore B + cadeias; 3.640 registros de 156/104 B, `tools/wdat_table.py`).
Suíte: **51 testes**. Os consumidores de `entrada + 0x1c` foram lidos
(recorte `analysis/motion_assets/wdat_consumer_probe`, captura `ev_d646c5db…`;
ver "Consumidores do registro `wdat`" em `docs/grappling.md`): só
`0x82904738` lê campos internos (`+0x18` bits 5–7 nos golpes, `+0x24` em
grupos 1–3/10–13 nas técnicas `AA1xx`); `entrada + 0x18` é um segundo
ponteiro com precedência. Continuação: `wdat` aponta (u16 `+0x54`/`+0x34`)
para `sys/wdms` (1.121 registros de 20 B, `tools/ms_table.py`); objetos de
ação em `lutador + 0x6644` usam `sys/acms`; `0x822c1278` é a consulta
genérica (recortes `motion_query_probe`, `wdms_probe`). Suíte: **55 testes**.
O `param_3` de `0x82904738` vem de `static_x:sys/alist` ("ActionListData",
13.734 ações, `tools/action_list.py`): o laço `0x82905408` lista as ações de
cada posição (111 dos 116 códigos de `posTbl` têm ações com flag 4).
Suíte: **60 testes**. Correção (recorte `alist_flow_probe`, `ev_15912977…`):
esse laço monta um cache usado pela **tela** `NOW_LIST`/`FROM_LIST`/`TO_LIST`
(`0x82981910`) e por `0x822fae50`; não está provado que decida ações em
combate. Depois (recorte `fight_position_probe`, `ev_a31c1e22…`):
`sys/pptb` mapeia número → código de posição (bit baixo = lado;
`tools/position_numbers.py`); `wdms+0` é número de posição (usado com
`sys/setting_pos`), e `wdms+12/+14/+16` coincidem com os destinos de `posMv`
em ~73–76%. Recorte `position_consumer_probe` (`ev_123e9e92…`): `0x82c5f948`
grava `wdms+0` como **posição atual do lutador** (`+0x563c/+0x563e`, código em
`+0x5638`, anterior em `+0x6640`); `0x82dd1760` classifica transições pela
tabela 0 de `sys/psbb` (vantagem por posição, pares que somam 100;
`tools/position_params.py`). Suíte: **67 testes**. Recortes
`action_start_probe` (`ev_ca65cb3d…`) e `transition_stats_probe`
(`ev_6b4ce45f…`): a posição muda quando a motion atual vira ação
(`0x82c644b0/0x82c645e0/0x82c658a8` → `0x82c5f948`); a categoria de transição
alimenta eventos e contadores por lutador (`0x8344ac80`, `0x8344ac98`),
compatíveis com estatísticas (`Transition_Performed`…), sem ligação provada.
Recorte `motion_to_action_probe` (`ev_77c81ab4…`): o último evento `YATR`
`0xdf` da motion → `sys/jatb` → número de ação → `sys/acno` (18.665 ações,
`tools/action_numbers.py`) → `acms[+0]` → posição; bate com `posMv` em 84%
(família) / 66% (exato); fora chaves especiais e `Z99`, só 16 de 1.640 sem
explicação. Grafo estático de técnicas em `technique_graph.json` (início →
técnica → motion → fim; 978/1.213 fins do tipo 2 iguais a `posMv`).
Nomes das posições: tabela de 65 registros em `0x821561c0`
(`0x82e08928`; `tools/position_names.py` → `position_names.json`), por exemplo
`I05` Mount, `J05` SideControl, `G05` HalfGuard, `C05` OpenGuard, `L05`
BackMount; grafo nomeado em `named_technique_edges.json`. Suíte: **74 testes**.
Papel A/B (recortes `role_flag_probe`/`role_writer_probe`): não está nas
tabelas (os dois lutadores chegam ao mesmo número par); em execução,
`0x82b9a478` devolve `lutador+0x6c60 != -1` (conduzido = B), com inversão
por eventos `0x92`. Recorte `driver_writer_probe` (`ev_8ab9c821…`): só
`0x82ba8618` liga os lutadores (alvo.`+0x6c60` = quem inicia → quem inicia é
A); todos os 250 eventos `0x92` têm `a = 1`; `technique_graph.json` ganhou
`inverts_role` (225 técnicas, ex.: `Mount_Clinch→OpenGuard_Clinch`).
Modos 2–6 de `0x82ba8618` são modos de reprodução da animação, não tipos de
vínculo (`link_mode_probe`, `ev_b8688851…`). **Enum de estados** em
`0x83334570` (`tools/state_names.py` → `state_names.json`): nomeia todos os
números de posição (clinch 100–141, chão 200–253, finalizações 300–453);
grafo nomeado em `named_technique_edges.json`. Suíte: **77 testes**.
Próximo: confirmar `T`/`U`/`S`/`E` de `alist`; `0x83127250`; **entrada → técnica**
(caracteres 4–7 da chave de `wazatbl`, pares `T`/`U` de `alist`,
`0x82e74ee0`); nomear `B*`/`N*`/`O*`/`S*`;
casos 200/210/3000; método dos eventos `0x92`; leitor de
`+0x45ac`; tabelas 1–16 de `psbb`; `sys/setting_pos`; exportar o catálogo posição →
ação → motion → posição; pares `T`/`U`; depois, os campos de
`wazatbl`; depois, achar o
consumidor de `YATR`, para dar significado aos tipos de evento, e a origem
dos nomes (`func_0x82ef17a8` e `DAT_83577768`) e os campos de
`posTbl`. O passo 3 continua sob
demanda.

1. ~~**Reabrir o contexto sem refazer trabalho.**~~ Ler AGENTS.md, skill REA,
   este checkpoint e `reference_probe/results.json`. Conferir hashes do XEX
   e do manifesto de referências. Rodar `./tools/test` se houver mudanças.
   A última execução passou **29 testes**; não depende de bytes do jogo.
2. ~~**Resolver ou delimitar VMX128 antes de analisar funções vetoriais.**~~
   Inspecionar o catálogo/configuração da instalação principal e verificar
   se há uma linguagem Xenon já disponível. Se houver, repetir apenas o
   controle `0x82efd4c4` em novo diretório, preservando bytes e origem.
   Critério: decodificar a instrução em `0x82efd4c8` e o caminho de retorno
   esperado do auxiliar, com assembly e limitações registrados. Se a solução
   exigir escrita fora do permitido, preparar os arquivos e instruções
   concretos no workspace e relatar a restrição; não fazer cópias de Ghidra.
3. **Consolidar o carregamento baseado em metadados.** Usar os auxiliares e
   configurações do snapshot de mesma identidade como referências. Manter
   imports, entradas internas, `.pdata` e chamadas de restauração separados.
   Validar os poucos casos que respondam à pergunta atual; não importar os
   81 hints e exportar tudo por padrão. Tabelas de switch exigem validação
   própria. O C++ do recompilador não é o código-fonte original.
4. **Voltar à pergunta de grappling.** Ler `docs/grappling.md`. Selecionar
   consumidores de `posTbl`/`posMv` ou leitor de `SUB_TABL` para um recorte
   focado. Produzir evidência de uma relação tabela → função → campo/condição
   antes de propor mecânica Godot. O global `0x835331a0` está ligado a um
   contexto/painel; não foi provado como dono dos estados principais do jogo.
   Os índices do painel (65 nomes) não equivalem ao campo 116 de `posTbl`.
5. **Execução instrumentada só se necessária à pergunta.** Avaliar os projetos
   existentes, especialmente as configurações do mesmo XEX, para uma base de
   pesquisa. Primeiro definir uma observação verificável de entrada, transição
   ou tempo. A validação visual e de gameplay continua com o operador.

Próximo marco recomendado: controle VMX128 válido ou limitação precisamente
registrada, seguido de uma descoberta focada sobre uma tabela de grappling.
Não há necessidade de recompilar ou portar o jogo inteiro para cumprir esse marco.

## Atualização 27/11/2026 — Intervalo nos corners, corneta/gongo de round (REA), câmera estável e separação de corpos

### 1. Engenharia reversa de fim/início de round e intervalo (`default.xex`)
- Alvo: `extracted/default.xex` (SHA-256 `39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8`), Ghidra `PowerPC:BE:64:Xenon` via REA.
- Recortes executados:
  - `analysis/motion_assets/round_rest_probe` (carrier SHA-256 `41c0a067b7088045ae4a084ce7016c74bf213688e0a0a789650208a08f2a0d59`, 28 seeds, 45 funções, `evidence_id`: `ev_ae3653c71498bf8c6d642264df1baa7b5dc4148d2c6752454bcccc6b2ec49e32`).
  - `analysis/motion_assets/round_rest2_probe` (carrier SHA-256 `ab0607829bf4e204d23f4672ae4adf28e2b9fea8ff70d1e73d6bda7cbea96332`, 25 seeds, 61 funções, `evidence_id`: `ev_bc2166a5138509c4184e94ac80d0e690f1a09c80a7830603dce92fb7601e23b2`).
  - `analysis/motion_assets/round_rest3_probe` (carrier SHA-256 `d0615d07e855cde22d07fcda289445f0e2392e063af04ac05cd0ca80b540c16c`, 27 seeds, 91 funções, `evidence_id`: `ev_358830568e18644ea894a0acbeffbcc9f3dc7afe2c8f3635f29066009aefe207`).
- **Observações confirmadas:**
  - `0x82b86080` compara o relógio do round `(int)*(float *)(luta + 0x3dd8)` com a duração `0x82eda660(0x83574900, *(luta + 0x2dc))`. Ao esgotar o tempo, chama `0x82c35498()`, que seleciona o switch group `0xbee5d8a2` (`0x451e2ec1` em round intermediário do UFC/WFA, `0x8e8615aa`/`0x540fbcf0` no round final, `0x2a8cfd2e` no Pride) e posta o evento Wwise **`0xdbc20dfe`** (`english(us)/1829070060.bnk`).
  - Se ainda restam rounds (`*(luta + 0x2dc) + 1 < DAT_83574904`), entra na máquina de intervalo **`100..116` (`0x64..0x74`)** em `*(luta + 0x3d10) = 100` (`0x82cf1a18` → `0x82cf1420`), incrementa `*(luta + 0x2dc)` e grava `*(juiz + 0x74e0) = 2` (tempo esgotado sem vencedor → `0x82cbd150` → `0x82e93fb8` `JA403`/`JA414`). Se a luta terminou por tempo, posta `0x82b31be8(_, 0x19)` → `0x7bae2ef8` e entra na máquina de decisão **`300..319` (`0x12c..0x13f`)**.
  - Na máquina `0x82cf1420` (`0x64..0x74`): `0x67` (`0x82ceff88`) aguarda a parada do juiz e chama `0x82b7de60` (`0x82c7c128` → `0x82c7b668` para recuperar o teto parcial de estamina entre rounds); `0x6a` (`0x82cec888`) posta **`0x93cc9587`** (`sfx/2132243170.bnk`) e inicia o áudio de corner; `0x6b..0x6f` rodam até 3 replays/cenas de corner; `0x70` (`0x82cf0b00`) posta **`0x4b159b7a`** (`sfx/2132243170.bnk`) no retorno do corner para o próximo round.
  - Na abertura do banner de round (`0x82b6bca8` casos 1, 2 e 3), `0x82c35588()` seleciona o switch group `0x52f776b2` (`0x3b7751c1` UFC, `0x6b772515` Pride, `0x47661b1b` WFA) e posta `0xe7e1ec93` e `0x06f2ab7a`/`0x6227d289`.
  - No banco `english(us)/1829070060.bnk`, a primeira camada de `0xdbc20dfe` (`0x12cf4146` → switch `0x06e90be7` no grupo `0xbee5d8a2`) resolve para `799891222.wem` (2,60 s, corneta/buzina de fim de round do UFC, switch `0x451e2ec1`) e `560117136.wem` (3,20 s, gongo metálico, switch `0x2a8cfd2e`).

### 2. Implementação no Godot e ferramentas
- **Áudio de round (`tools/export_fight_audio.py`, `godot/arena/fight_sfx.gd`):** exportados `560117136.wav` e `799891222.wav` na chave `"round_sound"` de `fight_sfx.json` (75 WAVs no total). `FightSfx.play_round_cue` toca `"round_start"` no início/reinício de cada round e `"round_end"` ao entrar no intervalo (`begin_interval`) ou encerrar por decisão (`end_by_decision`).
- **Lutadores nos corners durante o `REST` (`godot/arena/corner_team.gd`, `godot/arena/grappling_arena.gd`):** `CornerTeam.send_fighters_to_corners()` posiciona cada lutador no seu respectivo corner (`REST_APOTHEM_M = 3,88 m` diante de sua equipe, `7,76 m` entre si) tocando o idle de descanso `JB000_00_A` sem arrasto de mistura (`pose_blend.duration = 0.0`), enquanto o juiz aguarda no centro (`Referee.stand_at(Vector2.ZERO)`). Em `start_round()`, ambos voltam ao centro em `AA000_00` e o juiz retoma `FOLLOW`.
- **Estabilização da câmera (`godot/arena/grappling_camera.gd`):** `_subject_center` passou a usar apenas as pelves e cabeças dos dois lutadores (ignorando o balanço de mãos e pés, que continuam em `framing_points()` para garantir o FOV); reduzidos `LEAD_SECONDS` (`0,02 s`), `POSITION_RESPONSE` (`1,8`), `FOCUS_RESPONSE` (`2,8`), `FOV_RESPONSE` (`1,5`) e `MAX_ORBIT_RAD_PER_SEC` (`0,12 rad/s` com zona morta `YAW_DEADZONE_RAD = 0,22 rad`), e aproximados os parâmetros de `_shot_for` (especialmente `"transition"`).
- **Separação de corpos e mistura (`godot/arena/fighter_separation.gd`, `godot/arena/fighter_pose_blend.gd`):** incluídos `Bip Pelvis`, `Bip L Clavicle` e `Bip R Clavicle` em `CORE_BONES` (12 esferas de núcleo por lutador), `PASSES = 4`, `ENGAGED_TOLERANCE_M = 0,015 m`, raios combinados em `engaged_push` (`LIMB_DEPTH_SHARE = 0,65`, `LIMB_LIMB_SHARE = 0,55`) e `FighterPoseBlend.translate()` para deslocar as poses globais armazenadas junto com o empurrão de `FighterSeparation.resolve()`.
- **Logo da Monster no Bowl (`godot/tools/build_bowl_arena.gd`, `godot/assets/venues/bowl/bowl_arena.tscn`):** por ser vertical (`512×717`, proporção `0,71`), o preenchimento padrão da rampa (`RAMP_LOGO_FILL = 0,55`) deixava o logo da Monster com apenas `0,69 m × 0,97 m`; aumentado para `MONSTER_RAMP_FILL = 0,92` (`~1,16 m × 1,63 m` nas rampas 2 e 7) e cena `bowl_arena.tscn` regenerada.

## Trilha sonora (2K Beats) — 28/11/2026

- `godot/arena/soundtrack_player.gd` (`SoundtrackPlayer`): lê
  `godot/assets/music/trilha_sonora_open_mat-v2.csv` e toca os arquivos que o
  operador colocar em `godot/assets/music/tracks/` (`.mp3`/`.ogg`/`.wav`,
  fora do git e com `.gdignore`, carregados em tempo de execução).
- Casamento arquivo ↔ CSV por título normalizado (sem acentos/pontuação) e
  artista, compatível com o padrão `Artista - Faixa.mp3`; arquivos fora do CSV
  entram como faixas extras.
- Toca na apresentação, menu (prioriza "Resenha" e "Clássicos") e loading
  (prioriza "Pressão de Campeonato"); card "NOW PLAYING" broadcast no canto
  superior direito; R3 pula faixa; fade-out ao iniciar a luta.
- Os áudios não são baixados pelo agente: o operador fornece os arquivos.
