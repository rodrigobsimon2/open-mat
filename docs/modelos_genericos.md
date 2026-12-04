# Modelos genéricos (lutadores, árbitro e corners)

Decisão do operador (28/11/2026): nada de lutador real do roster em cena
(o 001 é o Chuck Liddell). Lutadores, árbitro e corners vêm das peças
genéricas do Create A Fighter, como o jogo faz com os 212 personagens
`chara/NNN/NNN.prm` (990/991 árbitros UFC/Pride, 900–909 corners, 7xx/8xx
adversários genéricos). A torcida fica como está.

## Registro → peças (REA: caf_parts*_probe)

- Registro `.prm` (22.488 B, mesmo layout do save do CAF): 18 categorias ×
  3 slots de 4 bytes a partir de `+8`: `{u16 item, u8 variante, u8}`.
- `0x827f8d50` percorre os slots. O catálogo `static_x.mpc:sys/cafdata`
  (`DATA`, 15 registros de 9 u32 a partir de `+8`: 3 contagens, 3 trios de tipo de
  malha, 3 listas de itens) dá os tipos de malha (1-based) de cada slot; as
  categorias 8/10/15 ficam com a malha esquerda e as 9/11/16 com a direita.
- Item (0x28 B): `u16 id, u16, u16 textura, u16 modelo, nome` (`0x827f2640`;
  (4,1) usa a lista de (4,0); (17,1)/(17,2) usam (4,0)/(5,0)).
- Caminho `model/<dir>/<modelo %05d>/<variante %02d>/<arquivo>[sufixo].dat`
  (`0x827f8b28`). 25 tipos: `ha mh0, bo mb0, pa mp0, sh ms0/ms2, le/re me0,
  lk/rk mk0, lf/rf mf1, mo mm0, gl mg0, ca mc0, be mb1, mu mm1, sg ms1, rg mr0`…
  `ms1 sg` é caneleira (`yVFighterGlove`); `ms2 sh_b` é a parte de baixo da
  camisa; `mr0 rg` é o rash guard.
- Toda peça usa o esqueleto CAF de 146 ossos; os ossos do corpo coincidem com o
  rig do roster, só `D_Mouth` é exclusivo (vai para `Bip Head`).

## Atlas de pele (REA: caf_parts_probe, caf_compose_probe)

- `static_x.mpc:sys/caftexlist`: 27 regiões do atlas 2048² (`face` 2048×704 em
  0,0; `body`, `arm_l/r`, `hand_l/r`, `leg_l/r`, `foot_l/r`…), cada uma com até 11
  camadas `{0, 0, slot<<8, 0, w, h, x, y}` em coordenadas absolutas; flags por slot
  em `+0x178c` (bit0 difusa, bit1 máscara, bit2 normal).
- Slot → pasta de textura em `0x833226a0`; pasta do item = `+4` do item.
- Camadas: DDS DXT1/DXT5 comuns dentro de YZLI; máscaras `*m.dds` têm cabeçalho
  `DUMY` + DDS embutida. Cores por camada vêm do registro em HSV
  (`rec + (índice + 0x60)×4`: matiz `s32>>22`, sat/valor bytes com sinal ×0,01).
- O shader de composição (Xenos) não foi reproduzido. Regra observada e usada:
  o alfa da difusa é luminância de pele (rosto `th0`, olhos `th1`, queixo `th2`…,
  a camada seguinte substitui no seu retângulo; normalizada pela mediana do `th0`),
  o RGB é pelo (cabelo raspado, sobrancelha, barba) tingido pela cor de cabelo do
  registro (índice 2) sob a máscara. Camadas no tamanho nativo a partir da origem
  do retângulo (esticar desalinhava os traços).

## Implementação

- `tools/caf_parts.py`: registro → peças. `tools/caf_skin.py`: atlas de pele.
- `tools/export_caf_characters.py` → `godot/assets/caf/characters/<nome>.glb`,
  `<nome>_skin.png` (1024²) e `<nome>.json`: `fighter_blue` (700),
  `fighter_red` (703), `referee_ufc` (990), `referee_pride` (991),
  `corner_a` (900), `corner_b` (905). Lutadores: corpo, orelhas, pés, joelhos,
  cabelo, short e rash guard (sem luvas). Oficiais: camisa, spats LL no lugar do
  short (o CAF não tem calça comprida), sem caneleira.
- `godot/arena/caf_character.gd`: troca a malha do roster pelas peças CAF no
  esqueleto animado do `FighterRig` (bind = repouso do esqueleto do rig). Material
  pelo shader: malhas `yVFighterSkin` dentro das roupas (coxas do short, mãos do
  rash guard) são pele; nos oficiais a pele da perna e o pé viram calça e meia
  pretas (sem expansão, que abria frestas).
- `FighterRig.setup(tint, character)`, árbitro e corners usam os personagens;
  o CREATE A FIGHTER usa `fighter_blue` na prévia.

## Roupas

- Texturas por peça (slot do registro → pasta): rash guard `rg` → `tr0`
  (slot 2), short `pa_s` → `tt0` (15), camisa `sh_u`/`sh_b` → `ts1` (12). A
  difusa é cinza (sombreado, costuras e painéis); exportada em 512 com o fundo
  neutro e contraste 0,82–1,05 em torno da cor, que o Godot multiplica pela cor do
  corner ou do registro. Normal do tecido (DXT5nm) com `normal_scale 0,3`.
- `sh_b` (`ms2`) é a metade de baixo da camisa e usa a cor da camisa.

## Cabelo e relevo

- Cabelo: `th0/<textura do item de cabelo>/had.dds` (fios no RGB, recorte no
  alfa), exportado como `<nome>_hair_d.png`, tingido pela cor de cabelo do registro;
  os cards `ha_t` usam recorte por alfa (0,35) e duas faces.
- Relevo da pele: atlas de normais `<nome>_skin_n.png` com os normais de músculo do
  `tf0` do slot 3 por região (`bo` corpo, `al/ar` braços, `hl/hr` mãos, `ll/lr`
  pernas, `fl/fr` pés) e os `fan` do rosto (`th0`, `th1`) no tamanho nativo;
  `normal_scale 0,2` (0,5 e depois 0,35 manchavam as pernas de escuro sob a luz principal; no jogo original a pele das pernas é lisa, conferido nos quadros de `DAT/mov/mode_car.wmv`, 29/11/2026).

## Ajustes finais

- Bordas das camadas de pele com transição de 32 px (a camada do queixo deixava
  uma faixa no pescoço do árbitro).
- Cabelo com o sombreado natural da textura (cor × cinza, como no jogo); o
  castanho-oliva do 990 vem do próprio registro e fica escuro como no original.
- Desempenho: o exportador junta as malhas de mesmo material (peça + shader) numa
  só: 44–50 → 16–18 malhas por personagem, um terço das chamadas de desenho, mesma
  pele/esqueleto. Texturas: pele e relevo 1024², roupa e cabelo 512 (14 MB no total).
- O lutador vermelho (703) usa o cabelo 54 variante 01 do registro: calvície no
  topo com mechas longas laterais.

## Correções do teste no Windows (28/11/2026)

- 14 mil erros `bs > sbs` (AABB do skin por quadro): caixa de visibilidade fixa por
  malha (`BODY_AABB`); dono do nó zerado antes de mover as malhas.
- Corners brancos: com atlas de relevo e cor de pele fixa, o albedo nunca era aplicado.
  Corners usam agora rosto/pele do registro, calça e meia pretas.
- Barriga por cima da blusa: o exportador tira do `bo.dat` os pedaços cobertos pelo
  rash guard (`COVERED_BODY`), e a barriga sob camisa.
- Cabeça cortada: variantes de cabelo ≠ 00 têm só parte da capa (`mh0/00046/01`: metade
  de trás); todo personagem usa a variante 00. A capa (`ha` com shader de pele) usa o
  atlas de pele (raspados com textura, não touca lisa).
- Cabelo até a cintura: ossos `kami_*` das mechas vão para `Bip Head`; presets só com
  cabelo curto.
- Rosto limpo: sem barba/bigode (`BEARD_ZONE`, sem `be`/`mu`), sem camadas de
  marcas `th4/th5` e sem relevo do rosto.
- Equipamento padrão: todo lutador usa o short `08001` (bermudas largas tinham barra
  desfiada e manchas de patrocínio).
- Create A Fighter: 12 rostos (`face_00..11`, registros genéricos `FACE_RECORDS`), tom de
  pele e cor de cabelo nas linhas do D-pad; categoria de peso no L2/R2 (L1/R1 dentro da
  categoria); teclado QWERTY na tela no □ (`OnScreenKeyboard`).

## Pendências

- Cor de cabelo do CAF só tinge as mechas; o cabelo raspado vem pintado no atlas.
- Emenda fina no joelho da calça dos oficiais (malhas `pa`/`lk` separadas).

## Uniforme padrão (04/12/2026)

O CAF começa com rash guard preta de manga curta e bermuda de luta preta
`3001 Middle`. Em **Gear → Standard Uniform**, o controle alterna o conjunto
entre preto e branco. O símbolo do Open Mat vai no peito esquerdo e na perna
direita. Nas lutas da carreira, o escudo da academia atual vai no centro das
costas e na perna esquerda. No CAF, o conjunto leva só os símbolos do Open Mat.
O adversário genérico usa a cor de contraste. Kits comprados e uniformes
emitidos em lutas oficiais por convite têm prioridade.

A máscara `short_sleeve_mask.png` usa o canal alfa do kit
`kingz_brasil_short.png` e RGB branco, com o mesmo corte exportado para os
braços (`ba`). A validação visual em jogo está pendente.
