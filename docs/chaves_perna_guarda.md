# Double leg, puxada para guarda e chaves de perna — 24/11/2026

Pedido do operador: "Não consigo entrar em double leg", "Não tem puxada pra
guarda", "Como atacar chaves de pé/perna?".

## Double leg (L2 + RS)

A rota já existia (`NEUTRAL/takedown` → `MD100_00`, NEUTRAL → cem-quilos no
catálogo original). Era inalcançável na prática: `StickGesture` desarmava o RS
enquanto o LS se movia (medida contra collar tie involuntário), e o alcance era
o do clinch (1,28 m). Um shot se faz avançando.

- Com **L2 segurado**, o flick do RS vale mesmo andando; RS sem modificador
  continua bloqueado durante a caminhada.
- Alcance do shot: `SHOT_RANGE_M = 1,80 m` (adaptação; o alinhamento do par
  `MD100` fecha a distância durante a entrada). Collar tie continua 1,28 m.

## Chaves de perna (L1 + X/△/○/□)

Fontes: `analysis/motion_assets/technique_graph.json` e `grappling_catalog.json`.
Cada botão nomeia sempre a mesma chave:

| Botão | Chave | Entrada da guarda aberta (por cima) | Hold | Tapout | Soltar (L3) |
|---|---|---|---|---|---|
| L1+X | Kneebar (S00) | HA250 | LA000 | LA020 | LA040 |
| L1+△ | Heel hook (S13) | HA253 | LP000 | LP020 | LP040 |
| L1+○ | Achilles (S14) | HA254 | LQ000 | LQ020 | LQ040 |
| L1+□ | Toe hold (S15) | HA255 | LR000 | LR020 | LR040 |

Encadeamentos originais (`*060`): kneebar ↔ toe hold, heel hook ↔ achilles,
inside heel hook → kneebar. Cada troca inicia um novo minigame (só RS).

**Em pé:** L1+△ em NEUTRAL → `59000` (rolamento para inside heel hook, S27;
hold `KJ000`, tapout `KJ020`, troca `KJ060`). Medido: os dois começam em pé.
Os `DB250–253` e `59001` foram descartados para NEUTRAL: começam com um dos
lutadores já no chão (pelve a 0,21 m / 0,17 m).

Adaptações: `L?040` termina em Z99 no original; o protótipo volta à guarda
aberta (pose final próxima do idle HA000). `KJ030` termina com o defensor em pé
e o atacante sentado; sem estado equivalente, vai para NEUTRAL e a mistura
levanta o azul.

## Puxada para guarda (L1 + L2 + RS no clinch)

Clips originais com `inverts_role=True` para `GROUND_OPENGUARDCLINCH`:
collar tie `10600`, MUE `10302`, over-under `12105`, dupla esgrima `11604`
(`14100` bodylock exportado, sem estado no protótipo).

Medição das pelves (rig real, início/fim): nas cinco puxadas o track A termina
por baixo (0,12 m) e o B por cima (0,40 m) — a pose do idle `HB000_02` com
papéis trocados. Coerente com a leitura REA de `0x82ba8618` (quem inicia é o
condutor, papel A) e do evento `0x92` (inversão), em `grappling.md`.

Implementação: `GrapplingArena.blue_track` ("A"/"B") diz qual track o azul toca
no idle atual; cada rota pode declarar `blue` (track durante o clip) e `then`
(track no destino). Com o azul por baixo valem só `BOTTOM_TRANSITIONS`:

| Comando | Ação | Clip | Track do azul | Destino |
|---|---|---|---|---|
| RS | Raspagem | HB226 | B (termina por cima) | cem-quilos, azul A |
| L1+RS | Raspagem pelo outro lado | HB227 | B | cem-quilos, azul A |
| L1+X | Triângulo | HB261 → LF000 | A | SUBMIT_TRIANGLE_GUARD |
| L1+△ | Kimura da guarda | HB260 → LK000 | A | SUBMIT_KIMURA_GUARD |
| L1+○ | Omoplata | HB262 → LS000 | A | SUBMIT_OMOPLATA |

Medido: nas raspagens o lutador de baixo é o track B; nas finalizações de baixo
é o A. O fim de HB26x coincide com o início dos holds L?000. Soltar a
finalização reproduz a entrada ao contrário e devolve à guarda (azul B).

Não implementado: guarda aberta por baixo, reações do vermelho por cima, armlock
da guarda (`LF060`/`LS060` → S02). Sem execução do Xbox 360.

## Assets e reprodução

`tools/export_paired_motion_library.py` (presets `leg_locks`, `guard_pull`)
gera `godot/assets/motion_extra/*.res` + manifesto com proveniência (MPC,
folha, sha256) e eventos YATR. `ExtraMotion.install` adiciona os clips aos dois
rigs e registra os eventos no `AnimationCycle` (janelas de repetição nativas).
O GLB do lutador não foi reexportado.

Testes: `run_arena_tests.gd` percorre todas as rotas (inclusive por baixo),
puxada com pelve do azul abaixo, raspagem de volta por cima, shot andando e
alcance; `run_finish_tests.gd` confere os tapouts contra a duração de origem;
`tests/test_paired_motion_library.py`. Validação visual com o operador.

## Correções após validação do operador (24/11/2026)

**Raspagem pelo outro lado cortava de lado.** Medido: `HB227` é o `HB226`
espelhado (X invertido). Só o `HB226` termina do lado do idle `HG000`; o
encaixe rígido do par não espelha poses, então o `HB227` "cortava" para o outro
lado. Agora a rota declara `side` (HB226 = 1, HB227 = −1), e o espelhamento
anatômico do turtle passou a cobrir o cluster do cem-quilos: `HG000`, `HG200`,
`HG203`, `HG250`, `LL000`, `LL020`, `LL040` (`TurtleSide.REFLECTED_CLIPS`,
biblioteca `assets/turtle/turtle_mirrored.res`, 26 folhas originais no
manifesto). O lado persiste em `ORIENTED_STATES` (turtle, front headlock,
cem-quilos, kimura do cem-quilos) e volta ao canônico ao entrar em qualquer
outro estado (`settle`). Isso também corrige o mesmo corte latente em
`mirror/HT201` (turtle → cem-quilos pelo lado esquerdo). Teste
`_test_mirrored_sweep_keeps_side`: mesmo sinal de lado no fim do HB227 e no
idle, kimura/tapout espelhados, montada volta ao canônico.

**Imanari roll precisa de espaço.** No `59000` os lutadores já começam a
0,62 m com o atacante mergulhando; perto do clinch não há espaço para o
rolamento. A rota agora exige 1,0–1,8 m (`min_range_m`/`max_range_m`),
com aviso "Perto demais" no HUD. Teste `_test_imanari_roll_needs_space`.

**Entrada do rolamento (03/12/2026).** O `59000_00` sozinho começava com o
atacante já no ar ("animação cortada"). O original tem a folha solo
`59000_10_A`: o quadro 20 dela é igual ao quadro 0 do `59000_00`, deslocado
0,52 m. O jogo toca os 20 quadros do `59000_10` e depois o `59000_00`
(`StandingEntry`); a faixa passou a 1,2–1,9 m, em torno do 1,52 m do clip.

## Flying armbar e armlock da guarda (24/11/2026)

**Observações** (`grappling_catalog.json`, alturas de pélvis medidas no rig real):

- `CB800` (`CLINCH_L_SCT → SUBMIT_LINEAR_ARMBAR_FROM_B`, não inverte) é o
  flying armbar original. Fim A 0,55 m / B 0,64 m = início de `LH000`
  (segurando o armlock). `CB810` tem poses idênticas nos quadros amostrados
  (0; 0,7; 2,0 s) e não é usado.
- Família `LH` (armlock da guarda): `LH020` tapout, `LH040` solta para
  `GROUND_OPENGUARD` invertendo papéis (atacante termina por baixo, 0,11 m),
  `LH060` → triângulo. `LF060` (triângulo) e `LS060` (omoplata) → armlock.
- `HA260–263` (guarda aberta): A começa por baixo (0,11 m), então é o
  ataque de quem está por baixo; cada fim é igual ao início do `L?000`.
  `HA264` fecha a guarda (inverte).
- `LF040`/`LK040` são as solturas originais de triângulo/kimura para a guarda
  aberta (inverte). `LS040` não aparece no grafo; a omoplata continua
  desfazendo `HB262` de trás para frente.
- `CE800`: inside heel hook pulando do over-under (S27).

**Comandos novos:**

| Onde | Comando | Técnica |
|---|---|---|
| Clinch: Single Collar Tie | L1+X | Flying armbar (`CB800 → LH000`) |
| Clinch: Over-Under | L1+X | Pular para inside heel hook (`CE800`) |
| Armlock da guarda | L1+X | Trocar para triângulo (`LH060`) |
| Triângulo / Omoplata | L1+□ | Trocar para armlock (`LF060`/`LS060`) |
| Guarda aberta por baixo | L1+X/△/○/□ | Triângulo/kimura/omoplata/armlock (`HA263/260/261/262`) |
| Guarda aberta por baixo | RS | Fechar a guarda (`HA264`) |

Soltar armlock, triângulo ou kimura agora leva à guarda aberta **por baixo**.
Clipes extras em `godot/assets/motion_extra/guard_attacks.res`
(`python3 -m tools.export_paired_motion_library guard_attacks`).
Testes: `godot/tests/run_guard_attack_tests.gd` (39 verificações).
