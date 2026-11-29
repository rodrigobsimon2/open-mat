# Renderização do original e alinhamento do protótipo (28/11/2026)

Reclamação do operador: "os gráficos estão completamente desalinhados com o
original". Pergunta dele: o Godot é o limite? Resposta curta: não. O que faltava
era o protótipo usar as mesmas etapas de renderização do original.

## Fontes

- `DAT/shader/fxl.pac` (2,78 MB, 65 entradas), `DAT/shader/fxp.pac` e
  `DAT/shader/fx.tex`, lidos do ISO pelo inventário
  `analysis/xdvdfs_inventory.json`. São efeitos compilados (FXL, microcódigo
  Xenos): não há código-fonte HLSL dentro. O que se lê são os nomes das
  entradas, das técnicas e das constantes.
- `DAT/mov/mode_hlr.wmv` (720p, 45 s): vídeo do próprio jogo com trechos de
  luta. Serve de referência visual. O link do YouTube indicado pelo operador não
  foi assistido (o agente só lê texto).

## Observado nos shaders

Entradas de `fxl.pac`, por função:

| Etapa | Entradas |
| --- | --- |
| Lutador | `yVFighterSkin`, `yVFighterSkinM`, `yVFighterTrunks`, `yVFighterHair`, `yVFighterEye`, `yVFighterGlove`, `yVFighterEasy`, `yVFighterTrans`, `yVMouthpiece`, `yVFighterCAFSkn/Tks/Fur` |
| Cenário | `yVBackground`, `yVBackgroundA/M/Q`, `yVOctagon`, `yVEquipment`, `yInstance` |
| Pessoas | `yVHumanSkin`, `yVHumanSkinEasy` |
| Luz prévia | `yPreLight` (`T_PreLightCubeMap_SSS`, `_SPECPOWRGBA`, `_LIGHTDOT`, `_RGB_SSA`), `ySpotLight`, `yVSpotLight`, `yCrossLight` |
| Sombras | `yShadowMap` (`T_ShadowMap`, `T_ShadowMapBlurVariance4`, `T_ShadowMapBlurHorizontal5`), `yPlaneShadowMap` (`T_PlaneShadowBlurH/W`, `T_DrawPShadow`) |
| Pós-processo | `yToneMap`, `yGlareEtc` (`T_HighPass`, `T_Bloom`), `yBlur`, `yGaussFilter`, `yDownScale`, `yVEBAA`, `yAfterImage`, `yPixelBlur`, `yMonotone`, `yColorMask` |
| Efeitos | `yVStainEffect`, `yLiquidMap`, `yVParticleMap`, `yVParticleVsc` |

Constantes que mostram o modelo de luz:

- **Pele:** `g_f4SSS1`–`g_f4SSS6` e `g_f3SSSSinCol2` (espalhamento sob a pele),
  `g_cookTorranceParam` (especular Cook-Torrance), `g_mSampSweat` e técnica
  `T_Sweat` (suor), `g_mSampNormalWrinkles` e `g_fWklLv0`–`9` (rugas por
  nível), `g_fBruiseLv` (hematoma), `g_mSampStain`.
- **Luz ambiente:** `g_f3SkyCol`, `g_f3GroundCol`, `g_f3SkyDir` (hemisfério
  céu/chão), `g_mSampCubeLight`, `g_mSampCubeSpecLight`, `g_mSampSphereLight`
  (luz por mapa de cubo).
- **Luz direta:** `g_f4DifLghVec`/`g_f4DifLghCol` (direcional),
  `g_f4PointLghPos`/`Col` com `g_b4PointLgh1/2` (quatro pontuais),
  `g_sampSpotLight0/1` e `g_spotLightVPM` (spots com textura projetada).
- **Sombra:** `g_fm44ViewProjLight`, `g_fm44Trapezoidal`,
  `g_ShadowBlurSampControl`, `g_f4ShadowColor`.
- **Pós:** `g_f4HDRA`, `g_f4HiPass`, `g_f4DOFParam`, `g_f4ColorBias1/2`,
  `g_f4FogColor`, `g_f4Noise`, `g_fEBAA_Level`.
- **Chão:** `g_planeReflectionMapSampler` (reflexo plano).

## Observado nos quadros de `mode_hlr.wmv`

- Luz forte de cima no centro do octógono; o público e o fundo ficam quase
  pretos.
- Sombra suave dos lutadores projetada na lona.
- Pele com brilho especular marcado (peito, ombros) e sombreamento macio.
- Lona cinza neutra com textura de tecido.
- Contraste alto e brilho leve nos pontos claros.

## O que o protótipo tinha

`godot/tools/build_bowl_arena.gd` criava só uma cor de ambiente fixa (energia
0,46) e quatro luzes pontuais sem sombra. Não havia sombra projetada, tone
mapping, brilho nem antialiasing. A pele era `StandardMaterial3D` sem
espalhamento.

## Primeiro passo aplicado

- `build_bowl_arena.gd` (`_build_environment`, `_build_key_light`,
  `_build_fill_lights`), cena regenerada em
  `godot/assets/venues/bowl/bowl_arena.tscn`:
  - spot principal de cima (`LuzPrincipal`, 9 m, 44°) com sombra borrada;
  - ambiente escuro (energia 0,22) e fundo quase preto;
  - quatro luzes de preenchimento fracas, sem sombra;
  - tone mapping fílmico, brilho e ajuste leve de contraste.
- `godot/project.godot`: filtro de sombra suave em qualidade alta, atlas de
  4096 e MSAA 4×.
- `FighterRig.add_skin_response`: espalhamento sob a pele e borda no material
  de pele, tanto do lutador 001 quanto dos personagens do Create A Fighter
  (`godot/arena/caf_character.gd`).

**São valores de protótipo**, ajustados contra os quadros do vídeo. Os valores
originais por arena não foram decodificados. Conferido só por capturas com
renderização por software (WSLg); falta ver no Windows e medir o FPS.

## Segundo passo aplicado (28/11/2026)

- **Lona:** a trama de tecido original do octógono
  (`godot/assets/cage/textures/mat_noize.dds`, 128 px, cinza médio) cobre o
  tatame do bowl por posição no mundo, 3 repetições por metro, com mipmaps
  gerados na construção da cena (sem eles dava moiré à distância). A cor é
  multiplicada por 2 porque a textura é cinza médio.
- **Profundidade de campo:** `CinematicLens` (`godot/arena/cinematic_lens.gd`)
  desfoca o fundo nas câmeras de introdução, replay e anúncio. A câmera da luta
  continua nítida.
- **Luz de preenchimento** mais forte (0,8) e ambiente 0,3: com a luz só de
  cima os rostos ficavam escuros na câmera do anúncio.
- **Espalhamento sob a pele:** comparado ligado e desligado na mesma cena.
  Ligado suaviza as manchas do rosto e não escurece o tom; ficou ligado.
- **Reflexo do chão:** não foi feito. O original tem a amostra
  `g_planeReflectionMapSampler`, mas nos quadros de `mode_hlr.wmv` a lona não
  mostra reflexo visível.

## Shader de pele: o que dá para afirmar

Lido de `yVFighterSkin` (109 KB, com blocos `vs_3_0`/`ps_3_0` e tabelas de
constantes):

- Amostras: `g_mSampDiffuse`, `g_mSampNormalFx`, `g_mSampNormalWrinkles`,
  `g_mSampSweat`, `g_mSampBSS`, `g_mSampCubeLight`, `g_mSampCubeSpecLight`,
  `sampShadowMap`, `sampLightMap`. Não há amostra de mapa especular separado.
- Técnicas por região do corpo: `Face`, `Upper`, `Lower`, `HandsFeet`, `Mouth`.
- A luz difusa e a especular da pele vêm de **mapas de cubo** gerados por
  `yPreLight` (`T_PreLightCubeMap_SSS`, `T_PreLightCubeMap_SPECPOWRGBA`), mais
  céu/chão, uma direcional e pontuais.

**Lacuna:** o microcódigo não foi desmontado e os valores das constantes são
postos em tempo de execução. Não há ferramenta de desmontagem Xenos instalada
aqui. O que o protótipo faz é equivalente em estrutura (luz da cena +
espalhamento + borda), não em números.

Os personagens do Create A Fighter não têm máscara especular: no atlas deles o
alfa guarda luminância da pele (`tools/caf_skin.py`), diferente do lutador 001,
cujo alfa é a máscara especular. Por isso a rugosidade deles é fixa (0,6).

## Apresentação antes da luta: o que há no disco

Pacotes abertos (PAC dentro de PAC; cada um tem um `.pac` de layout MAD e um
`.tex` de texturas):

| Pacote | Conteúdo |
| --- | --- |
| `DAT/hud/Entrance_ppv.pac` → `PPV_FigInt` | layout de 15 KB + `parts_f_int` (1024×128), `ball_light`, `white_flare` |
| `DAT/hud/Entrance_ppv.pac` → `PPV_npc_Call` | `P_np_parts`, `P_np_logo`, `P_np_ball_light`, `P_np_bar_light` |
| `DAT/hud/hud_stage_ppv.pac` → `PPV_winner` | layout de 5 KB + `parts` (1024×128), `ball_light`, `bar_light` |
| `DAT/hud/event_Introduction_ppv.pac` | `EVE_anc_ppv`, `EVE_bar_pv` |
| `DAT/hud/event_Result_ppv.pac` | `EVE_AWD_PPV`, `EVE_FN_PPV`, `EVE_KS_PPV`, `EVE_rcp_ppv` |

**Observado nas texturas decodificadas** (`tools.export_stamina_hud_assets.convert_texture`):
a faixa do lutador e a do vencedor são feitas das mesmas peças: uma barra preta
com filete dourado, uma placa branca inclinada para o nome, o logo metálico e
clarões de luz (`ball_light`, `white_flare`, `bar_light`).

**Lacuna:** os layouts MAD (posições, animação de entrada, tempos) não foram
decodificados, então a apresentação do protótipo ainda não os segue. O HUD do
protótipo usa o estilo da transmissão do UFC BJJ, pedido antes pelo operador;
trocar pelo estilo do original é decisão dele.

## Renderizador e custo (29/11/2026)

O projeto passou do Forward+ para o renderizador **Mobile** do Godot: na GPU
integrada do operador o sombreamento iluminado de tela cheia custava 15 a 17 ms
por quadro, contra 11,9 ms no Mobile, sem diferença visível nas capturas lado a
lado. Saíram por custo: MSAA (ficou FXAA), espalhamento sob a pele, brilho
(bloom) e o tamanho da luz principal (penumbra). Ficaram: sombra da luz
principal, tone mapping e a profundidade de campo das câmeras de apresentação.
Medições em [desempenho_corpos.md](desempenho_corpos.md#depois-do-segundo-teste-29112026-mesma-máquina).

## Lacunas e próximos passos

1. Valores de luz por arena: procurar em `DAT/stage/*.pac` e
   `DAT/viewer/model/viewer_lig.mpc` (o nome sugere luzes).
2. Suor, rugas e hematoma (`yVFighterSkin`). **Localizado (29/11/2026):**
   `DAT/chara/fighter_cmn.pac` traz `liquid.pac` (com `sweat_tex.pac` e
   `sweat_yda.pac`: 230 texturas pequenas `NN_sweat_aNN.dds` e 230 animações
   `.yda` correspondentes, mais `blood_tex.pac`/`blood_yda.pac`), `scar.tex`,
   `shadow.ymx` e `fig_cmn.tex` (26 texturas: luvas, bandagem, fitas,
   `sweat_bump`, `sphere`, `shd`/`shn`). O executável nomeia os parâmetros
   `g_fSweatLevel`, `g_fSweatSpeLv`, `g_f4SweatSpePw`, `g_fBSSSwtMin/Max` e os
   arquivos `sweat.map`, `blood.map`, `scar.map`. **Inferência:** o suor é um
   sistema de gotas animadas por região do corpo mais um ganho de brilho que
   cresce com o nível de suor. Formato `.yda` e valores não lidos; nada disso
   está no protótipo.
3. Decodificar os layouts MAD de `PPV_FigInt` e `PPV_winner`.
4. Mapas de cubo de luz (`yPreLight`): equivalente no Godot ainda não feito.
5. Reproduzir o shader de pele de verdade exige desmontar o microcódigo Xenos
   de `yVFighterSkin` (109 KB). Não foi feito.
6. Vídeos de apresentação `DAT/bik/*_RandR.bik`, `*_evettl.bik` e
   `*_mtchup_rp.bik`: não foram abertos.
7. Fluidez e locomoção: ver o fluxo de clipes encadeados em
   [cerimonia_pos_luta.md](cerimonia_pos_luta.md#fluxo-original-do-fim-da-luta-rea-28112026)
   e [locomocao_papeis_xenon.md](locomocao_papeis_xenon.md).

## Qualidade devolvida (29/11/2026)

Pedido do operador depois do terceiro teste: "não poupe gpu ou cpu, preserve a
jogabilidade e gráficos". Custo de GPU medido na máquina dele (Iris Xe,
1920x1080, renderizador Mobile, configurações intercaladas na mesma execução,
montada parada):

| Configuração | GPU por quadro |
| --- | --- |
| Base (FXAA, sombra suave baixa) | 9,7 ms |
| MSAA 4x sem FXAA | 9,2 ms |
| Glow | 8,2 ms |
| Sombra suave média | 10,8 ms |
| Sombra suave alta | 16,3 ms |
| Penumbra (`light_size` 0,35) com sombra média | 14,4 ms |
| MSAA 4x + glow + sombra alta + penumbra | 21,1 ms |

- **Aplicado:** MSAA 4x no lugar do FXAA, glow de volta, sombra suave média.
  Luta com IA depois disso: 60 fps, GPU 11,5 ms, 2 quadros acima de 20 ms em
  541, resolução 3D em 100%.
- **Fora:** sombra alta e penumbra não cabem nos 16,7 ms. Espalhamento na pele
  não existe no renderizador Mobile.
- **Limite:** diferenças abaixo de 1 ms estão dentro do ruído da medição.
