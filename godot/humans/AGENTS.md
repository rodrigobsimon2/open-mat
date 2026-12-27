# Gente, roupa e Create A Fighter

Lutador, árbitro, coach, equipe e vendedor são uma malha só, a base MakeHuman com morphs no
esqueleto do CAF. Nenhuma pessoa tem malha própria.

- `HumanAppearance`: corpo, rosto, pele, cabelo e roupa de uma pessoa.
- `HumanLooks`: pessoas genéricas pelos nomes que os saves usam (`face_00`…) e as escolhas do CAF
  por cima. `HumanStaff` e `HumanOutfits`: equipe e roupas de rua CC0.
- `HumanAssembler.dress(rig, look)`: troca as malhas do rig, com os morphs misturados uma vez na
  CPU, e não desenha a pele que a roupa cobre.
- `HumanPart` (`assets/humans/parts/*.res`): peça sem blend shapes, com cada morph só nos vértices
  que move.
- `RivalBody` (em `godot/arena/`) veste o rival pelo nome; o `look` do roster troca rosto, cabelo
  e barba.

## Refazer a base

```sh
BLENDER_USER_RESOURCES=~/tools/mpfb/user HUMAN_SHAPES_CACHE=$PWD/analysis/cache/human_shapes.npz \
  ~/tools/blender/blender --background --python tools/blender/build_human_base.py -- \
  godot/assets/caf/characters/fighter_blue.glb analysis/cache/humans/base_body.glb
godot --headless --path godot -s tools/build_human_parts.gd
```

Copie `base_body.json` para `godot/assets/humans/`. Sem o cache das formas leva cerca de 25 min. O
MPFB (GPL) e os assets CC0 ficam fora do repositório (`tools/setup_mpfb.sh`).

- `human_fit.py` encaixa a base nas juntas do CAF; os morphs mudam volume, nunca as juntas.
- Rash guard e short são pedaços da malha do corpo (`human_garments.py`) e herdam pesos e morphs.
  Cabelo se prende aos vértices do slot `head`: mudar esse slot solta todos os cortes.
- `CafPhysique` dá só a escala por altura; o volume vem de `HumanLooks.build_for`.
- Uma `Skin` lida em execução só tem índices de osso: sem os nomes, o corpo inteiro fica preso à
  cabeça. Antes do primeiro quadro, `pose_clip_at` não move o esqueleto.
- Mudou a base ou uma roupa: refaça kits, relevo, medalhas e a malha do processador do Face Scan
  (`tools/export_processor_head.sh`).

## Cabelo e barba (`HumanStrands`, `Haircuts`)

- Só as curvas são guardadas; `strand.gdshader` desenha cada fio voltado para a câmera, e a pele
  escurece pela densidade do corte. O cabelo comprido é rígido.
- O save guarda o **nome** do corte, então a lista pode mudar de ordem. A barba ainda é um
  **número**: barba nova entra no fim.
- No Forward+ `PROJECTION_MATRIX[1][1]` é negativo, e no OpenGL não: confira fio nos dois.
- Fonte: `tools/strands/` (cortes gerados, `fashion.py` para os de barbearia, `pack.py` para os
  convertidos do pacote do QuadDubs, que fica fora do git) e as barbas da biblioteca do MPFB. O
  `.venv-face` tem numpy e scipy. Ordem: `tools/blender/human_strands.py` →
  `tools/build_strands.gd -- head <cache>` → `python -m tools.strands.styles <cache> [estilo…]` →
  `tools/build_strands.gd -- build <cache>`, com `<cache>` em `analysis/cache/strands`.

## Create A Fighter

- Telas em `godot/arena/` (`create_a_fighter.gd`, `caf_*.gd`); save em
  `user://open_mat/caf_fighter.json` (`CafProfile`).
- MY FIGHTER fica no menu principal. Atributos, divisão, overall, cartel e Mat Coins só aparecem na
  montagem da carreira (`CreateAFighter.build_setup`).
- Montagem: notas em colunas (`CafRatingColumns`), nada de tabela miúda; peso e altura pelo pad de
  composição; a divisão segue o peso; trait com ícone. O build é o `CafBuild`
  (`godot/grappling/AGENTS.md`).
- BODY e FACE são sliders de −100 a 100 sobre o preset (`CafShapeRows`, `CafSliderTrack`), com ponta
  descrita, valor assinado e △ para voltar. ○ com mudança não salva pergunta uma vez.
- Kit não se escolhe no CAF: só se compra e veste na STORE.

## Roupas

- **Uniforme padrão** (`CafStandardUniform`): quatro tecidos feitos em HTML por
  `tools/uniform_textures/` (`render.sh`). O adversário veste o da academia dele, nunca o mesmo do
  jogador. No bowl do UFC BJJ os dois vestem o kit do evento (`EventKits`).
- **Kits:** procedimento e armadilhas na skill `kit-adaptation`. `tools/rashguard_kit` (Rust) pinta
  sobre `inputs/kit_garments.glb`. Se a roupa mudar de forma, remeça os pontos em `src/fit.rs` e
  `src/shorts.rs` e reasse todos.
- **Relevo do tecido:** esculturas do Tripo em `inputs/garment_models/` viram normal e cavidade:
  `tools/blender/garment_relief.py -- <fbx> REL.png [0.55 no short]` e depois `rashguard_kit relief`
  (`--garment shorts` no short) com o `*_points.txt`.
- **Por baixo e por cima:** `CompressionShorts` é a bermuda sob o short e também a legging, que
  segue as cores permitidas pela IBJJF. Sem camisa: `HumanClothes.SHIRTLESS`, só no ADCC.
- **Kimono** (`GiWear`): wagi, calça e faixa preta do Tripo (`inputs/gi_models/gi_full.fbx`),
  assentados por `tools/blender/human_gi.py` e pintados por `gi_textures.py`. O rival nunca veste a
  cor do jogador. O pano não tem simulação. Refazer: `human_gi.py` sobre
  `analysis/cache/humans/base.blend` → `tools/build_human_parts.gd -- <gi.glb>` →
  `tools/build_under_gi.gd`.
- **A pele que o pano cobre afunda** (`human_under_gi.res`, morph `under_gi`, que
  `HumanAppearance.morph_weights` soma a quem está de kimono): o pano e a pele não dobram iguais, e o
  peito e o pescoço furavam a lapela. Refaça quando o corpo ou o wagi mudar.

## Óculos, tênis e medalhas

- `CareerGear` (`assets/caf/gear/gear.json`) e `PodiumGear`: só existem no pódio, na entrevista e na
  área solta, e vestido o atleta não pisa em tatame. Vão ao Tripo por multivista; a frente sai em +X
  (`heading` −π/2). O tênis é um pé só, espelhado, e esconde a pele abaixo do cano.
- `GlassesFit` decide a frente só pelo rosto e depois dobra as hastes até a orelha; uma peça rígida
  não atende os três apoios. `PodiumGear.glasses_report` mede, e o teste cobre os 12 rostos.
- **Medalha** (`PodiumMedal`, `MedalLace`): cada ponto da fita é preso a um triângulo do corpo. Refaça
  com `tools/build_medal_laces.gd` (`-- gi` para o kimono) quando a camisa ou o wagi mudar.

Testes: `run_human_tests`, `run_caf_tests`, `run_body_tests`, `run_compression_tests`,
`run_gi_tests`, e `tests/test_strands*.py` no `.venv-face`.
