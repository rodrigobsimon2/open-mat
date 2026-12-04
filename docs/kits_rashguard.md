# Kits de rash guard

Pedido do operador (01/12/2026): kits de rash guard desenhados por um gerador
de imagem e aplicados ao rash guard do CAF (`rashguard_01`, manga longa, pose A,
malha `rg` = mesh 4 de `face_04.glb`).

## Por que uma folha frente | costas

O UV dessa malha divide as costas em duas metades espelhadas nas bordas da
textura, com a frente no centro da metade de baixo e as mangas na metade de
cima. Um gerador de imagem não acerta esse molde. Por isso o artista desenha
uma **folha 2:1** (2048×1024): **frente** na metade esquerda e **costas vistas
por trás** na direita, sobre a silhueta exata do modelo
(`inputs/rashguard_kits/kit_sheet_template.png`). A ferramenta
`tools/rashguard_kit` (Rust: `gltf` 1.4.1 e `image` 0.25.10) projeta as duas
vistas ortográficas na malha e grava a textura UV 1024×1024.

## Arte com os braços para baixo (`fit`)

O gerador entrega a foto de produto de costume: frente e costas lado a lado,
braços para baixo (ex.: `inputs/rashguard_kits/kingz_brasil_art.png`, a rash
guard Kingz Brasil enviada pelo operador). O gabarito tem os braços abertos
(pose A). `fit` leva essa arte para a folha:

- 22 pontos com nome (gola, ombros, axilas, cintura, barra, centro do peito
  e da cintura; cotovelo e punho de cada manga, borda de cima `_up` = lado
  externo do braço e borda de baixo `_lo` = lado interno). As posições no
  gabarito estão em `src/fit.rs` (`LANDMARKS`); as da arte vão num arquivo
  de texto por kit (`kingz_brasil_points.txt`), medidos na arte com grade.
- Cada triângulo do gabarito vai por transformação afim para o mesmo
  triângulo da arte: o tronco mantém a estampa, e as mangas giram sem rasgar
  nas arestas comuns. Pixel fora de todos os triângulos (contorno curvo)
  usa o triângulo mais próximo.
- Na arte, o papel, o contorno e as bordas serrilhadas saem (4 px para dentro
  do tecido), e a cor do tecido é espalhada 48 px para fora.
- Manga: o lado externo do braço caído (onde fica o texto "KINGZ") fica
  virado para cima na pose A, de perfil para as duas vistas, e ali a frente
  e as costas se misturavam (texto virava borrão). A borda externa da arte
  entra 12% da largura da manga para dentro da borda de cima do gabarito
  (`SLEEVE_WRAP`). O ombro da manga é uma cópia do ponto do ombro, para o
  deslocamento não entortar o peito (bandeira e coroa).
- Curvatura da manga (02/12/2026, operador: letras do KINGZ largas e
  achatadas): a arte é um desenho chapado (a largura da manga é a largura do
  tecido), mas a vista do gabarito vê um braço redondo, comprimido perto das
  bordas. Cada manga é uma faixa de quadriláteros com cinco colunas por corte
  (borda externa, 1/4, 1/2, 3/4, borda interna da arte); no gabarito as
  colunas seguem um cilindro visto de lado, `(1 - cos(pi * s)) / 2`. A
  estampa fica com a proporção da arte em volta do braço.
- Gola: os pontos da gola na frente ficam na faixa verde da frente, não no
  topo do anel de trás. Assim a gola sai como uma faixa verde, sem o
  interior da gola da arte.

## Mangas em volta do braço e estampas (`kit`, 02/12/2026)

Operador: as estampas da manga ainda não estavam boas. Na arte, tanto o
"KINGZ" (braço esquerdo) quanto a coroa (braço direito) estão desenhados
sobre a linha lateral do braço: cada vista mostra metade, cortada pelo
contorno. Na pose A essa linha fica virada para cima, de perfil para as duas
vistas do gabarito. Por isso `kit` faz as mangas direto da arte, em 3D
(`src/sleeve.rs`):

- Eixo de cada braço: centros da raiz, do cotovelo e do punho (pontos do
  gabarito; a profundidade é a média dos vértices da malha naquele ponto).
- Cada texel da manga ganha `along` (0 raiz, 1 cotovelo, 2 punho) e o
  ângulo `phi` em volta do braço: 0 na linha lateral (para cima na pose A),
  +90 na frente, ±180 na linha de dentro. A manga da frente da arte cobre
  `phi` 0..180 e a de trás 0..-180, com a largura da manga da arte sendo a
  largura do tecido. As duas metades se encontram exatamente na lateral, e a
  faixa verde de dentro do braço se fecha embaixo.
- O que é manga e o que é tronco segue a divisão do `fit` (linha
  ombro–axila). O tronco continua vindo da folha.
- O "KINGZ" desenhado não forma letras quando as metades se juntam (cada
  vista mostra a haste das letras na borda), e a coroa perdia o meio no
  contorno. As duas estampas são apagadas da arte (`erase`: a estampa no
  retângulo vira a cor dominante do tecido) e entram como decalques do logo
  da Kingz que já está no jogo (`godot/assets/career/sponsors/kingz.png`):
  - "KiNGZ" no braço esquerdo, de `along` 0,08 a 1,05, lendo do cotovelo
    para o ombro, topo das letras para a frente, azul da estampa
    (28, 64, 104);
  - coroa no alto do braço direito (`along` 0,06 a 0,34), pontas para o
    ombro (`turn`), azul da coroa (28, 82, 140).

  O decalque fica centrado na linha lateral. A largura em volta do braço
  mantém a proporção da imagem, calculada sobre o raio medido do braço.
- Linhas no arquivo de pontos:
  `erase front|back x0 y0 x1 y1` e
  `decal left_arm|right_arm IMAGEM x0 y0 x1 y1 along0 along1 R G B [turn]`
  (caminho da imagem relativo à raiz do repositório).

## Comandos

```sh
K="cargo run --release --manifest-path tools/rashguard_kit/Cargo.toml --"
$K template inputs/rashguard_kits/kit_sheet_template.png   # gabarito
$K kit inputs/rashguard_kits/kingz_brasil_art.png inputs/rashguard_kits/kingz_brasil_points.txt godot/assets/caf/rash_kits/kingz_brasil.png
$K kit inputs/rashguard_kits/kingz_brasil_art.png inputs/rashguard_kits/kingz_brasil_short_points.txt godot/assets/caf/rash_kits/kingz_brasil_short.png   # manga curta (RGBA)
$K fit inputs/rashguard_kits/kingz_brasil_art.png inputs/rashguard_kits/kingz_brasil_points.txt inputs/rashguard_kits/kingz_brasil_sheet.png   # só a folha, para conferir
$K bake inputs/rashguard_kits/<kit>_sheet.png <saida>_rg_d.png
$K preview <saida>_rg_d.png <saida>_preview.png            # conferência
```

- A câmera de cada metade é a mesma no gabarito, na projeção e na prévia
  (`Camera::fit`: quadrado centrado na malha, margem de 8%).
- Antes de projetar, o contorno do gabarito, o fundo e as bordas da arte saem
  (6 px para dentro da silhueta), e a cor do tecido é espalhada 96 px para
  fora. O espalhamento usa a média dos vizinhos já pintados; antes copiava o
  primeiro vizinho e deixava riscos verde e amarelo embaixo das mangas, onde
  a borda alterna de cor. Faces de perfil (axila, lateral da manga) nunca pegam papel nem
  contorno. Fora das ilhas UV, 16 px de margem.
- Frente ou costas por face: peso pela normal (Z do glTF), com transição
  suave nas laterais.
- Folha fora de 2:1 é recusada com a mensagem do tamanho esperado.

## No jogo (02/12/2026)

- Kits ficam em `godot/assets/caf/rash_kits/` (textura 1024×1024 do `bake`)
  e são listados em `rash_kits.json` (`id`, `name`, `texture`). Para incluir
  um kit novo: `bake` da folha para essa pasta e uma entrada no JSON; não
  precisa mexer em código. Entrada com textura ausente é ignorada.
- `CafRashKits` lê o catálogo. `CafProfile.rashguard_kit` guarda o id
  (`""` = cor lisa); vai no save e em `appearance()`. Id desconhecido em um
  save volta para a cor lisa.
- Desde 02/12/2026 o CAF não tem mais as linhas de kit: os kits são
  comprados na aba STORE da carreira (docs/modo_carreira.md, "STORE"). No
  JSON, cada kit leva também `"brand"` (id do patrocinador) e `"price"` ($),
  e a foto da loja fica em `godot/assets/caf/shop/`. Com kit vestido, as
  linhas HUE / SATURATION / BRIGHTNESS da rash guard mostram `KIT`.
- Material (`CafCharacter._wear_kit`): o kit é a difusa, com cor branca, e
  a difusa cinza original (`rg_d`: costuras e sombreamento, a mesma nos 12
  rostos) entra como camada de detalhe multiplicada, nos mesmos UVs. A cor
  lisa usa a mesma difusa cinza, então o tecido tem o mesmo sombreado nos
  dois casos. Na difusa cinza o tronco é um pouco mais escuro que as
  mangas, então o tronco sai um pouco mais escuro que a cor desenhada.
- Kits no catálogo: `kingz_brasil`, `kingz_brasil_short` e, desde
  02/12/2026, `kingz_kore_v2` (manga longa), `kingz_kore_v2_short`,
  `kingz_mik_onca` e `kingz_slide` (as três desenhadas já em manga curta),
  `ap_apex` (manga longa) e `ap_ranked_ss` (manga curta desenhada), da
  Albino & Preto. Os nomes são os dos produtos, em inglês (pedido do
  operador, 02/12/2026), no formato "Produto | Marca", ex.: "Brasil Jersey
  Long Sleeve Rash Guard | Kingz".
- Testes no CAF: catálogo, ciclo, save, linhas cobertas, a prévia vestindo
  o kit com a camada de costura e, na manga curta, os braços do corpo e o
  corte por alpha.

## Manga curta (02/12/2026)

O CAF só tem uma malha de rash guard (`rashguard_01`, manga longa; as `ms0`
são camisetas soltas). A manga curta usa a mesma malha:

- **Corte na textura.** A linha `sleeves short` no arquivo de pontos faz o
  `kit` gravar RGBA: alpha 0 na manga depois da barra. A posição ao longo
  do braço é `t` (0 no ombro, 1 no cotovelo, juntas de
  `godot/assets/caf/rash_kits/sleeves.json`) e a barra fica em `short_t`
  0,55, meio do braço. Na parte de baixo do braço a barra sobe
  (`underside_t` 0,45 × quanto o ponto está abaixo do eixo), como numa manga
  de verdade. No antebraço o `t` segue o segmento cotovelo→pulso (1 + a
  fração dele): na pose de repouso o cotovelo é dobrado, o punho fica 14 cm à
  frente do eixo do braço e, só com a reta ombro→cotovelo, o punho da manga
  escapava do corte e aparecia amarelo no pulso. Fora das ilhas de UV o `t` continua anel a anel até cobrir a
  textura inteira (`src/cut.rs`). Com só 16 px de margem, os texels de
  longe ficavam opacos e o mipmap desenhava uma linha na costura da manga.
- **Braços do corpo.** O exportador (`tools/export_caf_characters.py`)
  exporta como a parte `ba` (a última malha do glb), a partir de 0,12 de `t`
  acima da barra, as regiões do corpo que a rash esconde: 13 e 14 (braços)
  e 1 (calotas dos ombros e a faixa entre antebraço e pulso; os braços
  param 3 a 4 cm antes do pulso). Também entra inteira a região 0 (pulsos).
  Sem a 1 e a 0 ficava um buraco no pulso, entre o antebraço e as mãos da
  rash, que o punho da manga longa cobria.
  Debaixo da manga a pele é puxada 0,8 cm para o eixo do braço, para não
  atravessar o tecido. Ele também grava `sleeves.json`, a mesma regra de
  `t` usada pela ferramenta Rust.
- **No jogo.** O kit com `"sleeves": "short"` no `rash_kits.json` liga a
  parte `ba` (`CafCharacter.ARMS_PART`). O material da rash usa alpha
  scissor 0,5 com as duas faces. Kit de manga longa não mostra `ba`.
- **Ao mudar as juntas ou o corte:** reexportar todos os personagens e
  depois gerar de novo a textura (o `sleeves.json` sai do exportador).
- Logo "KiNGZ" do braço esquerdo: `along` 0,00–0,62, do ombro até perto da
  barra (na manga longa vai até o cotovelo).
- O brilho claro na borda do braço logo abaixo da barra é a mesma luz de
  contorno do resto da silhueta (mão, antebraço), não um defeito do corte.

## Lote Kingz de 02/12/2026 (Kore V2, MI-K, Slide)

- **Pontos da gola.** `neck_c` da frente é a borda de baixo da gola no
  centro (a linha mais baixa do colarinho), e `neck_l`/`neck_r` ficam na
  borda de fora da gola, na metade da altura entre o topo e `neck_c`, uns
  6–10 px para dentro do canto. Com os três no topo da gola o colarinho da
  frente saía em "abas" de gola polo. Nas costas os três ficam no topo.
- **Estampa no contorno.** Quando a estampa da manga encosta ou passa do
  contorno, o `erase` deixa a borda escura das letras como fantasma (ele só
  troca pixels a mais de 30 da cor do tecido; as bordas pretas no tecido
  preto/cinza ficam). Nesses kits a estampa foi pintada fora da própria
  arte, com o contorno da manga redesenhado, e o comentário do arquivo de
  pontos diz o que mudou (a arte original do gerador fica com o operador):
  as costas do "KiNGZ" da Kore V2 longa (o gerador desenhou o wordmark
  inteiro nas duas vistas), o "KiNGZ" e a coroa amarelos da MI-K, o "K" e o
  "HEAVY LIES THE CROWN" da Slide.
- **Decal de letra.** Com `turn` no braço direito a imagem sai de cabeça
  para baixo (a coroa do Brasil é simétrica e não mostra). Para o "K" da
  Slide a fonte é `inputs/rashguard_kits/kingz_k_180.png`, o K do logo
  girado 180°.
- **Manga curta desenhada.** Cotovelo e punho pela regra do SKILL.md; quando
  a manga desenhada abre muito, o punho cai fora da imagem (x negativo ou
  > 1023), o que o `kit` aceita: só guia a parte cortada.

## Limites

- Só o lutador criado veste kit; adversários da carreira e lutas de fundo
  seguem com cor lisa.
- O kit vale para a malha `rashguard_01`; outra malha precisa de outro
  gabarito.
- O "KiNGZ" e a coroa das mangas são o logo da Kingz, não o desenho da
  arte (que só tem metades). O `preview` (frente | costas) não mostra a
  lateral do braço; conferir no jogo, de lado.
- A folha do `fit` ainda traz as mangas pela projeção antiga, só para
  conferência; a textura do jogo sai do `kit`.
- Conferido em captura offscreen (llvmpipe) frente e costas; falta ver no
  Windows com a iluminação da arena.

## Short (02/12/2026)

Operador: o short padrão deixou de ser o spats de compressão (`08001_LL_spats`)
e passou a ser o **`3001_Middle`**, short de luta na metade da coxa, sem
compressão (`FIGHTER_ITEMS` em `tools/export_caf_characters.py`; os 12 rostos
e `fighter_blue` / `fighter_red` foram exportados de novo; juiz e corners
continuam com o spats por baixo da calça). O tecido é a malha `pa_s`
(mesh 9 de `face_04.glb`).

- Arte: o mesmo prompt da rash guard, com a foto do short anexada; o
  gerador redesenha no corte do `3001_Middle`, frente à esquerda e costas à
  direita (ex.: `inputs/trunks_kits/kingz_art.png`).
- `--garment shorts` (`src/shorts.rs`): 11 pontos (cós esquerdo / centro /
  direito, laterais e centro do quadril, gancho, cantos de dentro e de fora
  da barra de cada perna) e 10 triângulos. As pernas do gabarito ficam um
  pouco abertas (pose do modelo); as da arte, retas. Sem mangas, então
  `kit` é a folha encaixada e projetada. `erase` vale; `decal` não.
- Papel (02/12/2026): antes todo pixel quase branco era papel, e o "KINGZ"
  branco do short sumia. Agora papel é só o branco ligado à borda da imagem;
  branco cercado pelo contorno é estampa. Na rash guard isso traria de volta
  uma coroa branca pequena na nuca das costas, que o kit aprovado não tem:
  ela é apagada com `erase back 748 172 776 201`.
- No jogo: `godot/assets/caf/trunks_kits/` + `trunks_kits.json`,
  `CafTrunksKits` (o catálogo comum é `CafKitCatalog`, também usado por
  `CafRashKits`), `CafProfile.trunks_kit` no save e em `appearance()`, à venda
  na STORE da carreira (com kit, as cores do short na GEAR mostram `KIT`), e o material da `pa_s` com o kit + costuras originais
  (`_wear_kit`). Kits no catálogo: `kingz` ("Kore V2 Men's Shorts Blue |
  Kingz") e, desde 02/12/2026, `kingz_kore_v2_preto`, `kingz_mik_roots`,
  `kingz_slide`, `ap_apex` e `ap_nogi_loose` (Albino & Preto).

```sh
K="cargo run --release --manifest-path tools/rashguard_kit/Cargo.toml --"
$K --garment shorts template inputs/trunks_kits/shorts_template.png
$K --garment shorts kit inputs/trunks_kits/kingz_art.png inputs/trunks_kits/kingz_points.txt godot/assets/caf/trunks_kits/kingz.png
$K --garment shorts preview godot/assets/caf/trunks_kits/kingz.png <saida>.png
```

- Limite: o short era pano simulado (Havok) no original; aqui é malha presa
  ao esqueleto. Falta conferir no chão (guarda aberta).

## Lote Albino & Preto de 02/12/2026

Quatro artes do operador (`Downloads/equipments`, .webp convertidos para PNG),
à venda na STORE com `"brand": "albino_and_preto"`:

| Kit | Peça | O que precisou |
| --- | --- | --- |
| `ap_apex` | Rash guard manga longa | "AXPWW" amarelo e "3" do punho na linha lateral, pintados fora da arte; decalque `inputs/rashguard_kits/ap_axpww.png` (letras da etiqueta das costas) no braço esquerdo |
| `ap_ranked_ss` | Rash guard manga curta desenhada | "a&pww" branco na linha lateral da manga direita, pintado fora; decalque `inputs/rashguard_kits/ap_apww_flip.png` (o "a&pww" das costas do NoGi, endireitado e virado de cima para baixo: sem isso saía espelhado no braço direito) de `along` 0 a 0,62 |
| `ap_apex` (short) | Short 3001 Middle | Miolo branco das fendas da frente pintado do verde do painel |
| `ap_nogi_loose` | Short 3001 Middle | Miolo branco das fendas da barra pintado do preto do tecido; o "a&pww" das costas encostava no contorno e o preenchimento da borda esticava as letras em riscos: apagado e recolocado 20 px para dentro |

Pintura das mangas (scripts de rascunho, descritos nos arquivos de pontos):
faixa da manga preenchida com o tecido, grade cinza mantida, contorno
redesenhado sobre um ajuste suave da borda (a estampa passava por cima do
contorno e `erase` deixaria serrilhado). Letra clara em tecido escuro: pixels
claros não ligados ao papel, crescidos 2 px, viram tecido (sem fantasma).

## Lote Tatami Fightwear de 02/12/2026

As seis artes do operador vieram em WebP, com frente e costas na mesma
imagem. Foram convertidas para PNG e ajustadas a uma tela de 1024 × 1024,
mantendo a proporção. A STORE usa a frente fornecida nas miniaturas e o
patrocinador `tatami` para aplicar os descontos.

| Linha e cor | Rash guard de manga curta | Short 3001 Middle |
| --- | ---: | ---: |
| Nomad Pink & Black | $150 | $130 |
| Pro White on Black | $140 | $120 |
| Pro Red | $140 | $120 (Pro V2) |

Os emblemas cortados pela lateral das mangas foram recompostos com decalques
extraídos do peito e das costas. No short Nomad, os grafismos rosas foram
recuados da borda. Nos dois shorts Pro, o logotipo vertical das costas foi
movido para dentro da perna para evitar que as letras se esticassem na
costura. Os arquivos `tatami_*_points.txt` registram as coordenadas e os
ajustes para regenerar as texturas.

Capturas no Godot em cinco ângulos por conjunto. Validação visual no controle
pendente com o operador.

## Lote Braus de 03/12/2026

Seis artes WebP fornecidas pelo operador, adaptadas a uma tela de 1024 × 1024
sem alterar a proporção. A STORE vende as seis peças separadamente, com
miniaturas da frente das artes e desconto pelo patrocínio `braus`.

| Peça | Preço base |
| --- | ---: |
| ADCC Bloody Rash Guard White | $170 |
| Chess No-Gi Short Sleeve Rash Guard | $150 |
| Ranked No-Gi Short Sleeve Rash Guard | $140 |
| ADCC Bloody No-Gi Fight Shorts White | $140 |
| Australian No-Gi Shorts Black | $120 |
| Chess No-Gi Shorts | $130 |

As três rash guards usam o corte de manga curta. Na Ranked, os anéis laranja
foram refeitos como decalques em torno das mangas. Os shorts usam a malha
3001 Middle. As etiquetas que saíam da silhueta foram retiradas da textura,
os logotipos do Australian foram deslocados 16 px para dentro da perna e
a estampa do short ADCC Bloody foi suavizada junto à costura lateral.
Os arquivos `braus_*_points.txt` registram a adaptação.

A validação visual no controle fica com o operador.

### Quadriculado Chess

Os arquivos de pontos da rash guard e do short Chess usam `checkers chess`.
O comando `kit` refaz a grade sobre a curvatura das laterais do tronco e
em torno de cada perna. A projeção frontal e traseira alongava os quadrados
nessas regiões. O ajuste mantém as mangas, os painéis azuis e os logotipos da
rash guard, além do cós e do emblema do short.

## Lote StreetX de 03/12/2026

As seis artes WebP do operador foram adaptadas a uma tela de 1024 × 1024
mantendo a proporção. Cada peça é vendida separadamente na STORE e recebe o
desconto do patrocínio `streetx`.

| Linha | Rash guard de manga curta | Grapple Short |
| --- | ---: | ---: |
| Land of the AD | $160 | $130 |
| StreetXAD Blackout | $140 | $120 |
| StreetXAD Kaizen | $170 | $140 |

Nas peças Land of the AD, o arquivo de pontos usa `surface flag` para
repetir a bandeira inteira seguindo a curvatura do painel lateral e da perna.
O verde na arte marca a área da estampa. A textura final conserva o cós e o
painel azul sob o logotipo traseiro.

Na rash guard Kaizen, `surface torso` usa uma escala comum para a altura e
a largura das estampas do peito e das costas. Os decalques RGBA das mangas
preservam as cores e usam a bandeira japonesa inteira. No short Kaizen, os
dois letreiros das costas foram recuados 20 px.

As miniaturas usam as frentes originais. A validação visual no controle fica
com o operador.

## Uniformes do UFC BJJ (Hayabusa), 03/12/2026

O operador enviou quatro artes do gerador: rash guard manga longa e short em
azul e vermelho (`inputs/rashguard_kits/ufc_bjj_{blue,red}_art.png`,
`inputs/trunks_kits/ufc_bjj_{blue,red}_art.png`). Os pontos foram medidos pelas
linhas da silhueta. No rash guard azul, a abertura entre manga e tronco começa
em y 425 e os punhos ficam em y 750. No vermelho, esses valores são 473 e 770.
Nos shorts, a linha do quadril fica a 40% entre a cintura e a barra. Nenhuma
arte precisou de `erase` nem de `decal`.

Eles não são vendidos na STORE nem escolhidos no CAF: são uniformes do evento.
As entradas dos manifestos levam `"event": "ufc_bjj"` e `"corner": "blue" | "red"`.
`CafKitCatalog.kits()` as deixa de fora, mas `exists()`, `texture()` e
`event_kit()` as encontram. Em toda luta com regra `ufc_bjj` ou `ufc_bjj_title`,
`EventKits.dress` veste o canto azul com o uniforme azul e o vermelho com o
vermelho, por cima do kit que o atleta tenha comprado. Isso vale também para o
Learn to Play, que usa a regra UFC BJJ. IBJJF, ADCC e ONE mantêm o kit próprio.
A regra `one` não existe em `BoutRules.RULESETS` e cai no padrão UFC BJJ, por
isso o teste usa o id cru da regra. Atletas com modelo próprio
(`keep_materials`) não mudam. Testes em `run_caf_tests.gd` (`_test_event_kits`
e a arena padrão).
