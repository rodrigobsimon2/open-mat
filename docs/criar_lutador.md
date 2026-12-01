# Criar lutador (Create A Fighter) — físico, altura e peso

Primeira etapa do modo carreira: a criação do lutador (CAF) como o jogo
original faz. Investigação por REA (Ghidra 12.1.3, linguagem
`PowerPC:BE:64:Xenon`, recortes estáticos — não o executável completo) em
`analysis/motion_assets/caf_figure*_probe`, mais leitura direta dos dados de
`DAT/caf/`.

## Dados no disco

- `DAT/caf/cafdata_yz.mpc` (387 MB, 2.948 folhas): peças modulares do CAF.
  `model/mb0` corpo base (`bo.dat`), `mh0` 450 cabelos, `mp0` shorts,
  `mg*` luvas, `mk0`/`mf1`/`me0` joelheiras, caneleiras e orelhas,
  `texture/th*` cabeça/rosto, `tb*` corpo, `tt0` 181 estampas de shorts,
  `to2` 485 tatuagens, `cloth/` simulação Havok dos shorts. Todas as malhas
  usam o mesmo esqueleto de 146 ossos `Bip …` e são lidas pelo
  `tools/jboy_to_glb.py` existente (verificado em `bo.dat`, `ha.dat`, `pa.dat`).
- `DAT/caf/etcData.pac`: `c_p_b.cpb` (tabela de físico, abaixo),
  `c_c_s.ccs`/`c_c_t.cct`, `hairConfig.txt` (física dos fios `kami_*`), mapas
  de suor/sangue/hematoma.
- `DAT/caf/editmenu.pac:figpreset.pac`: 22 presets `.fgp` (YZLI de 160 bytes).
  Os bytes de X/Y do físico ficam em 50 e os pesos em 0 em todos; pelos nomes
  (`01_Chuck_`, `09_obama`, `07_Ronaldinho`, `15_thai_S`…) são **presets de
  rosto**, não de corpo. Ficam para a etapa de rosto.

## Fluxo original do físico (confirmado no código)

| Endereço | Papel |
| --- | --- |
| `0x82a3eb50` | Script `UpdateFigure` da tela HEIGHT/PHYSIQUE: célula da grade `0..40` em cada eixo; `X = col·2,5`, `Y = (40 − lin)·2,5`, limitados a `0..100`; chama `0x827dd978(X, Y)` e `0x827dedf8(caf, 1)` (pede reconstrução). |
| `0x827dd8d0` | Grava X em `+0x177` (e `+0xe0`/`+0xe2`) e Y em `+0x178` do registro CAF; deriva 4 bytes em `+0x172..+0x175`. |
| `0x827eb5b8` | Pesos de canto: `[clamp((X−50)+(Y−50)), clamp((X−50)+(50−Y)), clamp((50−X)+(Y−50)), clamp((50−X)+(50−Y))]`, cada um em `0..100`. |
| `0x82b60480` | No modelo, lê `+0x172..+0x175` e chama `0x827eb6a8(pesos, tabela, saída)`; copia 27 transformações (translação + escala) para o lutador. |
| `0x827eb6a8` | Tabela de 3.024 bytes (`c_p_b.cpb`) = 4 cantos × 27 slots × 7 floats. Saída = média dos 4 cantos + Σ `peso·0,01` (constante `0.01` em `0x827ebeb4`) × (canto − média). |
| `0x82d4f948` | Faz hash dos 27 nomes `Ragdoll_Bip …` de `0x83333f18` (`0x6c/4 = 27`) e converte cada entrada em índice de slot: **slot i = osso i dessa lista**. |
| `0x82d4fcd0` | Lutadores do roster: `sys/proportion` (`game_x.mpc`) aplica os mesmos 27 slots (translação `short·0,01`, escala `byte·0,01`) por tipo de corpo; nunca zera o slot 14 (cabeça). |
| `0x827e85b8` | Registro CAF → lutador em jogo: nomes de 25/25/32 caracteres; altura `(rec[4] >> 26) + 165` cm; escala do modelo `altura·0,0054054055` (= altura/185); peso `((rec[4] >> 18) & 0xFF) + 135` lb. |

Cada registro de 7 floats é `translação xyz (cm, eixos do osso)` +
`escala (w, x, y, z)`; `w` é 1 em todos os slots, exceto no slot 14.

Ordem dos 27 slots (`0x83333f18`): Bip, Pelvis, Thigh E/D, Calf E/D, Foot E/D,
Toe0 E/D, Spine, Spine1, Spine2, Neck, Head, Clavicle E/D, UpperArm E/D,
Forearm E/D, Hand E/D, Ankle E/D, Wrist E/D. A tabela respeita os pares
esquerda/direita nessa ordem. Os slots 6–9 e 21–26 ficam na identidade, como
no `sys/proportion`. O slot 14 (cabeça, `t = (−0,5, −1,5, 0)`,
`s = 1,07·(1,2, 1, 1)`) é idêntico nos 4 cantos: é o alinhamento da cabeça
modular do CAF, não faz parte do físico.

Cantos (escala de `c_p_b.cpb`): os cantos 0 e 1 (X alto) engrossam
pelve (1,2), coxas (1,05), tronco (1,1–1,2), clavículas (1,05), braços e
antebraços (1,1). O Y troca detalhes: canto 0 alonga o pescoço (+0,5 cm);
canto 1 engrossa panturrilhas e pescoço. Os cantos 2 e 3 (X baixo) ficam na
identidade. O centro da grade (50, 50) é a média.

## Implementação no Godot

- `tools/export_caf_physique.py` → `godot/assets/caf/caf_physique.json`
  (tabela, ordem dos slots, faixas originais, SHA-256 da fonte).
- `godot/arena/caf_physique.gd` (`CafPhysique`): porte de `0x827eb5b8` e
  `0x827eb6a8`. A escala do jogo afeta só os vértices do próprio osso (senão
  Pelvis ×1,2 aumentaria o corpo inteiro), então o resultado é gravado na pose
  de bind da `Skin`: `bind' = M_slot × bind`. Não custa nada por quadro e não
  interfere nas animações. A troca de base do exportador `diag(1, −1, −1)`
  mantém a escala e leva a translação `(x, y, z)` cm para `(x, −y, −z)` m.
  Altura: `ModelRoot.scale = altura·0,0054054055`. O slot 14 não é aplicado,
  porque o rig usa a cabeça do lutador 001, não a cabeça modular do CAF.
- `godot/arena/caf_profile.gd` (`CafProfile`): nome, sobrenome, apelido,
  país, altura 165–228 cm, peso 135–300 lb, célula da grade; salvo em
  `user://open_mat/caf_fighter.json`. A categoria vem do peso (divisões
  do UFC BJJ).
- `godot/arena/create_a_fighter.gd` (`CreateAFighter`): tela do menu
  principal (**CREATE A FIGHTER**) com prévia 3D para editar identidade e aparência.
  New Career reutiliza a prévia para escolher arquétipo, divisão, peso,
  altura e distribuição corporal antes da academia de origem.
- O lutador salvo vira o corner azul: físico, altura, nome, bandeira e
  categoria na arena, no cartão de destaque e na tela de loading.

Testes: `godot/tests/run_caf_tests.gd`, `tests/test_export_caf_physique.py`
e `tests/test_export_caf_archetypes.py`.

## Evidências REA

| Recorte | Carrier (SHA-256) | Seeds | `evidence_id` |
| --- | --- | --- | --- |
| `caf_figure_probe` | `4cc55373f5e6…` | 14 | `ev_20a132f5e6782d8b8ee1a35b67c23e20ec65ba9945cabd85e189ad56f0fbc74f` |
| `caf_figure2_probe` | `4eff24d5c47e…` | 9 | `ev_3c1de29dcbfc85096f971c34cc923dde125ff7e7b97e041440ba94c0f01f7691` |
| `caf_figure3_probe` | `2755cef98781…` | 8 | `ev_6138924c13871b8390fc730acf398b36f114c270e17e43aec4727035b1474846` |
| `caf_figure4_probe` | `61e2e99b5a66…` | 4 | `ev_325cd59a102c4c4e412748b8c41e620cec542b380738d517a63e03efc6dfc260` |
| `caf_figure5_probe` | `751eed018cbc…` | 2 | `ev_fc21f37025ae04e8cb5e6680c8aca032e1e4f6680ff5ddbb27b5ce156d9b8d0c` |
| `caf_figure6_probe` | `e14bc1d3ef22…` | 7 | `ev_525cc467d04fe6565cf9cc89c2108b4172584a634512c162b7a6d408f03aee6f` |
| `caf_figure7_probe` | `64906dc92bd3…` | 1 | `ev_63eb248132e6e5ba19e8d6ea25b7c18b20e8812a4c56f8337d6e1c6204ef19f6` |
| `caf_figure8_probe` | `9d39c60f253c…` | 5 | `ev_fff95a19cdaa09d288bb841b280dc0f7911cd3fd9ec4f926faf51126d091953d` |
| `caf_figure9_probe` | `06ada9cacc9a…` | 3 | `ev_3ebd93f9e52f081ff19aad907fafa26b6e0ae9976db0f87685604c193e654dbd` |

## Archetypes, técnicas e progressão

Escopo do operador (28/11/2026): equipamento fixo (short + rash guard), sem
luvas nem tatuagens; o "estilo" do CAF vira **archetype de grappling**; o
lutador criado começa com **overall 60** e ganha **skill points por luta**.

### O que o jogo original faz (REA, recorte `caf_tec_probe`)

| Endereço / dado | Papel |
| --- | --- |
| `0x82ed7eb0` | Carrega `static_x.mpc:sys/careermove` em `DAT_83577bac` (tabela mestre de técnicas; consulta `0x82ef45b8`). |
| `sys/careermove` | Cabeçalho `Move` (0x14 B, contagem em `+0x0c` = 407) + registros de 0x2c B: id, 4 hashes de texto (nome, posição, comando…), custo por nível 100/200/300, grupo de skill 1–11, categoria (centena = família: 0 em pé, 1 clinch, 2 clinch na grade, 3 chão por cima, 4 por baixo, 5 cadeias), id de finalização, flags (byte baixo 1 = editável no CAF). No código o registro aparece com +4 (`+0x1a/+0x1c/+0x1e`, `+0x22`, `+0x24`, `+0x29`). |
| `0x82a0f128` | Tela CAF_TEC_EDIT: soma os custos dos níveis escolhidos (`caf+0xb0+id` = nível 1..3), mostra usado/máximo e a pizza por categoria. |
| `editmenu.pac:TecTemp.bin` / `0x82a10928` | 10 templates de estilo (cabeçalho 0x18 + 0x208 B cada: hash do nome, contagem, 128 ids, 128 níveis): BOXING ×2, KICKBOXING, MUAY THAI, KARATE, FREESTYLE WRESTLING, GRECO-ROMAN WRESTLING, BRAZILIAN JIU-JITSU, SAMBO, JUDO. |
| `0x82a12fe8` | Selo da nota por faixa: <75, 75, 80, 85, 90+. |
| `caf.ytx` | Banco de textos (`tools/ytx_reader.py`): skills originais Clinch Grapple, Takedown, Ground Grapple Top/Bottom, Submission (ataque/defesa), Strength, Cardio. |

Evidence: `ev_4bbcc73b8e06b1ed8387b5a6cc36742066f52940f51a3c83358b92e3dd332a21`.

### Implementação

- `tools/export_caf_archetypes.py` → `godot/assets/caf/caf_techniques.json`:
  158 técnicas de grappling editáveis (grupos 5 arremessos, 6 quedas,
  9 clinch, 10 transições de chão, 11 finalizações; golpes descartados) e os 5
  templates de grappling filtrados.
- `godot/arena/caf_archetype.gd` (`CafArchetype`), seis archetypes:
  Wrestler (Freestyle), Clinch Fighter (Greco-Roman), Judoka (Judo),
  Guard Player e Pressure Passer (BJJ, deslocando ±1 os níveis das técnicas por
  baixo/por cima) e Leg Locker (Sambo). Os **níveis de técnica (habilidades)
  vêm do template original**; as **notas** (3 físicas: força, cardio,
  explosão — adaptação do Speed — e 10 skills) são tabela de design do Open
  Mat com o formato do archetype, deslocada para **média 60**. O físico troca
  força por cardio/explosão com soma zero (±5).
- O CAF começa com overall 60. O teto de cada nota preserva a distância
  até a especialidade no arquétipo de físico neutro. A melhor nota chega a
  99. No Wrestler, ataque de queda chega a 99 e ataque de finalização a 69.
  No Guard Player, o ataque por baixo chega a 99 e o ataque de queda a 66.
- Cada +1 custa o preço da faixa da nota atual mais 1 SP por melhoria
  anterior naquele atributo. Para uma nota inicial de 60, as compras
  até 65 custam 3, 4, 5, 6 e 7 SP. A compra de 65 para 66 custa 9 SP.
  Cada luta rende 1 SP, com mais 2 pela vitória e 1 pela vitória por finalização.
- O perfil guarda os níveis comprados ao mudar de estilo ou carregar um
  save anterior. A nota usada na luta respeita o teto do arquétipo ativo.
- O CAF avulso não exibe notas. New Career exibe as 13 notas e tetos em
  colunas enquanto o jogador ajusta o corpo e o arquétipo (ver "Montagem do
  New Career" abaixo). Preços em SP e compras ficam no treino da carreira.
- No balanceamento do Open Mat, o peso desloca força e cardio em sentidos
  opostos (1 ponto por 20 lb a partir de 155, arredondado, até +5 de força).
  A altura desloca ataque por baixo e defesa de queda em sentidos opostos
  (1 ponto por 8 cm a partir de 185). O formato do corpo vem do IMC (peso
  para a altura): 155 lb / 185 cm é o centro da grade original e cada ponto de
  IMC soma 5 no X, que troca cardio/explosão por força. Peso e altura ajustam
  também os tetos das notas correspondentes. Só a
  especialidade do arquétipo pode chegar a 99. Carreiras antigas conservam
  seu balanceamento ao continuar.
- Em New Career, cada coluna mostra em verde o que o corpo soma e em vermelho
  o que tira, em relação ao mesmo arquétipo com 155 lb, 185 cm e os mesmos
  pontos investidos.
- **Traits (01/12/2026):** não se escolhem mais na montagem. São 27,
  comprados com skill points na carreira (TRAINING → TRAITS) e sobem de nível
  em luta oficial. Detalhes em [traits.md](traits.md). Quem tinha o badge
  antigo fica com ele no nível I.
- Arena: `attributes_a` do corner azul vem do perfil. Desde 01/12/2026 as 13
  notas seguem por chave (`GrapplingAttributes.ratings`), e cada disputa usa a
  nota da área do golpe (queda usa TAKEDOWN, raspagem usa BOTTOM). A
  **explosão** entra nos golpes dinâmicos. Continuam também os 7 campos
  agregados (força, cardio, finalização, médias posicionais, QI = média das
  skills) para o que não tem etiqueta. Ao fim da luta (finalização ou
  decisão) os pontos são creditados uma vez e o perfil é salvo.
- **Tabela de archetypes redistribuída (01/12/2026, equilíbrio pelo
  `BoutSim`):** a soma continua igual (overall 60 na criação), mas as notas
  passaram a respeitar o quanto cada área é usada numa luta de BJJ. A
  especialidade continua sendo a nota mais alta de cada estilo. Notas de
  desenho (antes do deslocamento para a média 60):

  | Estilo | Clinch | Takedown | Top | Bottom | Submission | Força / Cardio / Explosão |
  | --- | --- | --- | --- | --- | --- | --- |
  | Wrestler | 64 / 62 | **86** / 68 | 76 / 76 | 58 / 66 | 58 / 68 | 66 / 70 / 64 |
  | Clinch Fighter | **86** / 66 | 74 / 64 | 76 / 80 | 58 / 66 | 62 / 72 | 76 / 66 / 58 |
  | Judoka | 76 / 66 | **84** / 68 | 74 / 82 | 60 / 68 | 78 / 74 | 64 / 64 / 66 |
  | Guard Player | 64 / 66 | 58 / 66 | 64 / 62 | **85** / 74 | 80 / 70 | 58 / 66 / 62 |
  | Pressure Passer | 64 / 66 | 62 / 66 | **85** / 76 | 60 / 66 | 70 / 68 | 70 / 62 / 58 |
  | Leg Locker | 62 / 64 | 66 / 70 | 64 / 64 | 70 / 66 | **84** / 68 | 60 / 62 / 72 |

  Resultado e motivos em [ia_oponente.md](ia_oponente.md#equilíbrio-entre-archetypes-01122026).
  Carreiras em andamento passam a usar a nova tabela (as compras de nota
  ficam por cima).

## Próximas etapas do CAF

1. **Rosto**: `figpreset.pac` (22 presets × 30 grupos de 3 sliders) e os
   ossos faciais (`mayu`, `hoho`, `hana`, `lip`…); consumidor a partir de
   `CAF_FACE_DETAIL` (`0x82a33598`).
2. **Cabelo, short e rash guard**: exportar `mh0`/`mp0` com `jboy_to_glb` e
   vincular ao esqueleto pelos nomes dos ossos; cores em `CAF_COLOR`. Sem luvas
   nem tatuagens por decisão do operador.
3. **Níveis de técnica na luta**: ligar o nível 1–3 das técnicas do archetype
   às chances/custos das transições e finalizações, e permitir comprar níveis.
4. **Carreira**: `DAT/careermode/*.bin` (agenda, treinos, ranking, patrocínios).

## Tela no formato do original e customização (29/11/2026, madrugada)

Reclamação do operador: "tá tudo muito embolado" (uma tela só com tudo).

**Referências do original (dados, não suposição):**
- quadro de `DAT/mov/mode_car.wmv` em 0 s: coluna de barras à esquerda (BASIC
  INFORMATION, PHYSICAL APPEARANCE, HAIR, TATTOO/SCAR, AI FIGHT STYLE, SAVE AND
  CONTINUE), lutador grande no centro, ficha no canto superior direito
  (categoria em amarelo, nome, bandeira, cidade, OVERALL);
- `DAT/ytx/EN/caf.ytx` (`tools/ytx_reader.py`): CAF TOP = BASIC INFORMATION,
  PERFORMANCE, FIGHTER ABILITIES, PHYSICAL APPEARANCE, HAIR, TATTOO/SCAR, GEAR,
  AI FIGHT STYLE, FINISHED; linhas FIRST NAME, WEIGHT CLASS, STYLE, STATS,
  TECHNIQUE, HEIGHT/PHYSIQUE, FACE TYPE PRESET, SKIN TONE, HAIR STYLE, HAIR
  COLOR, TRUNKS COLOR, SHIRT COLOR, e a edição de cor em HUE / SATURATION /
  BRIGHTNESS.

**Implementação:**

| Peça | Arquivo |
| --- | --- |
| Categorias e linhas (nomes do `caf.ytx`; sem TATTOO/SCAR, PERFORMANCE e AI FIGHT STYLE pelo escopo) | `godot/arena/caf_edit_rows.gd` |
| Coluna da esquerda com rolagem | `caf_menu_list.gd` |
| Ficha do lutador | `caf_fighter_card.gd` |
| Painel do que se edita: notas, tetos, preços em SP e amostras de cor | `caf_detail_panel.gd` |
| Lutador no centro: sem giro automático, RS ◀▶ gira, plano fechado no rosto em FACE / SKIN / HAIR | `caf_preview.gd` |
| Tela | `create_a_fighter.gd` |

**Só na carreira (operador, 30/11/2026):** divisão de peso, OVERALL e as notas
aparecem apenas na montagem do New Career (`build_setup`). O Create a Fighter
avulso mostra só identidade e aparência: a ficha fica com nome, apelido e país,
e o painel da direita só aparece em GEAR, com as amostras de cor.

## Montagem do New Career (30/11/2026)

Pedido do operador: atributos "tipo nba2k em colunas", adaptando a tela de
archetype do NBA 2K "pro nosso estilo de game e hud"; sem a coluna NEXT SP,
sem a tabela BODY CHOICE, sem cartel; peso e altura pela composição, não por
◀▶; fight badge vira trait, com ícone e o que melhora ou não.

| Peça | Arquivo |
| --- | --- |
| Tela: estilo grande com anterior/próximo, legenda, colunas, BODY, GAME PLAN, CONTINUE, lutador com OVR e divisão | `godot/arena/caf_build_view.gd` |
| 13 colunas segmentadas (3 pontos por segmento, preenchimento exato): amarelo até a nota, verde/vermelho do corpo, cinza até o teto, linha branca no teto; grupos PHYSICAL, CLINCH, TAKEDOWN, GROUND TOP, GROUND BOTTOM, SUBMISSION | `caf_rating_columns.gd` |
| Composição: LS X = peso (135–300 lb), Y = altura (165–228 cm); faixas das divisões, a atual acesa | `caf_body_pad.gd` |
| GAME PLAN: como o estilo luta e os traits naturais (1/3 mais baratos na carreira) | `GamePlan.summary`, `FighterTraits.naturals` |

Linhas da montagem: STYLE (◀▶), BODY (só LS) e CONTINUE. A linha TRAIT
saiu em 01/12/2026 (operador: "remova trait escolhido na montagem"). A
divisão segue o peso. O OVERALL é o da nova montagem: New Career zera SP,
compras e cartel herdados de uma carreira anterior
(`CafProfile.reset_progression`); o save só muda em START CAREER.

Controles: D-pad ▲▼ escolhe, ◀▶ muda (segurar repete), ✕ abre / edita, ○
volta; em HEIGHT/PHYSIQUE o LS move a grade e o RS ▲▼ a altura, como no texto
original. Nomes pelo teclado da tela (✕ na linha ou □).

**GEAR:** cores da rash guard e do short em HUE / SATURATION / BRIGHTNESS
(`CafProfile.rashguard_hsv` / `trunks_hsv`). Os padrões são exatamente o azul
que o lutador sempre vestiu (217,5° / 78% / 82% e 45%). Só há um modelo de
cada (`rashguard_01`, `08001_LL_spats`, decisão de escopo).

**HAIR STYLE:** no original o cabelo é o item da categoria 3 do registro; ele
traz as malhas (`mh0/<item>/00`: `ha` e `ha_t`) e a camada `th0` que é composta
no atlas da pele junto com o rosto. `tools/export_caf_hair_styles.py` refaz isso:
o registro de cada rosto com só o item de cabelo trocado (`override_items`),
composto pelo mesmo compositor (`tools/caf_skin.py`). Conferido: `face_00` com o
próprio cabelo sai idêntico pixel a pixel ao `face_00_skin.png` atual. São 12
cortes curtos (os dos registros já usados, mais o do corner 905), mostrados
como STYLE 01..12; 0 = o do próprio rosto (caminho antigo, sem mudança).
`CafHairStyles` + `CafCharacter.dress` (`hair_style` nas cores) trocam malhas,
fios e atlas.

**Lacunas:** PERFORMANCE e AI FIGHT STYLE não têm equivalente; barba, sobrancelha
e cor por HSV da pele e do cabelo (o original tinge cada camada por HSV) ainda
são paletas; outros modelos de short.
