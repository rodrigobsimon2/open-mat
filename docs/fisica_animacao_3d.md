# Física, Colisão, Modelos 3D e Animações (`YANM` / `JBOY` / `YCX` / `Havok`)

Documento de achados estáticos (23/11/2026) obtidos por inspeção direta da ISO verificada (`analysis/xdvdfs_inventory.json`), de `extracted/DAT/motion/` e de `extracted/default.memory.bin`. Nenhum arquivo da ISO foi modificado; nada foi criado em `godot/`.

---

## 1. Sistema de coordenadas e geometria do Cage / Octógono (`DAT/stage/octagon_00.pac`)

Container `.pac` (cabeçalho de 16 B `{u32 count, u32 ver=0x10000, u32 pad, u32 hdr_off=0x10}` + `N` entradas de 32 B `{char[16] nome, char[4] ext, u32 size, u32 offset, u32 flags}`).

`DAT/stage/octagon_00.pac` (3.974.016 B, 32 entradas) contém:
- **Malhas 3D (`JBOY` / `YOBJ`):** `oct.ymx` (estrutura principal), `oct_cag0..7.ymx` (8 painéis de grade), `oct_pad0..9.ymx` (almofadas/postes), `oct_top0..7.ymx` (bordas superiores), `oct_i.ymx`, `oct_t.ymx`, texturas `oct.tex`.
- **Física Havok do octógono:** `octagon_60.hkx` (35.488 B, Havok packfile `0x57e0e057 0x10c0c010`).
- **Colisão lógica do octógono (`octagon.ycx`, 592 B = 16 B cabeçalho + 9 × 64 B):**
  - **Unidades observadas:** centímetros (`1 unidade = 1 cm`), eixo **`Y` negativo = para cima**.
  - **`[0]` Chão (Canvas):** `shape_type=1` (Box), `pos=(0, +50, 0)`, `rot=(0.707, 0, 0, 0.707)`, `size=(1200, 1200, 100)` → superfície do tatame em **`Y = 0.0`**.
  - **`[1..8]` 8 Paredes da Grade:** `shape_type=1` (Box), cada painel com `size=(420.0, 20.0, 200.0)` cm (**4,20 m de largura × 20 cm de espessura × 2,00 m de altura**), centradas em `Y = -100.0` (`0` a `2,00 m` de altura), dispostas a cada `45°` com **apótema de `463.0 cm` (`4,63 m`)** (`(±463, -100, 0)`, `(0, -100, ±463)`, `(±327, -100, ±327)` → diâmetro face-a-face **`9,26 m` ≈ 30 pés**).
- **Inicialização dos 8 sensores/colisores da grade em combate (`cage_and_yanm_probe`, `ev_f35e3c4b…`):**
  - `0x82df1870` percorre a tabela estática de 8 centros de parede em `0x82154e58..0x82154e94` (`(±460, 0)`, `(0, ±460)`, `(±325, ±325)` cm, `Y = -100.0`), instanciando 8 objetos de parede (`0x82ead1c8` + `0x82ead308(parede, &pos)`) e inicializando o sistema de grade (`0x82c44330`).
  - `0x82bc43c0` / `0x833338e0` mantém limites auxiliares de `450.0 cm` (margem interna de 10–13 cm em relação à parede física em `460–463 cm`).

---

## 2. Colisão corporal dos lutadores (`YCX` + `Havok`)

Em `DAT/chara/001/001.pac` (6.434.624 B, 16 entradas) e `DAT/chara/ragdoll_60.hkx`:
- **`col.pac`** (3.824 B) guarda dois arquivos no **mesmo formato `YCX` de 64 B/registro** usado pelo cage:
  - **`1.ycx` (16 esferas, `shape_type=0`):** colisão/hit-volume principal acoplada por `bone_hash` aos 16 ossos-chave (cabeça raio `8,87 cm`, peito `10,36 cm`, coluna/pelve `8,27–9,09 cm`, mãos/pés `2,39–3,41 cm`, braços/pernas `3,32–4,65 cm`).
  - **`0.ycx` (42 esferas, `shape_type=0`):** aproximação detalhada do corpo inteiro (várias esferas em sequência ao longo de cada osso longo, ex.: 3 esferas ao longo da coxa/canela em `x = 6,57 / 16,03 / 24,72 cm`).
- **Layout confirmado de `YCX`:**
  - Cabeçalho (16 B): `{u32 count, 12 B zero}`
  - Registro (64 B): `{u32 bone_hash (0 = mundo/cage), u32 group_id, u32 pad, u32 shape_type (0 = esfera, 1 = box), vec4 pos, quat rot, vec4 size_or_radius}`
- **Havok Physics / Behavior / Cloth (`hkp` 891 refs, `hkb`, `hcl`):**
  - `DAT/chara/ragdoll_60.hkx` (59.984 B): `RagdollInstance` + `SkeletonMapper` para rig **3ds Max Biped** (`HAVOK_RIG`, `Bip`, `Pelvis`, `Thigh`, `Calf`, `CalfTwist`, `Foot`, `Toe0`, `Spine..Spine2`, `Clavicle`, `UpperArm`, `Forearm`, `ForeTwist`, `Hand`, `Neck`, `Head`).
  - `trunks_col_0.hkx` / `trunks.hkx` / `trunks.yhc` (`Y2HC`): colisão/tecido Havok dos shorts.

---

## 3. Modelos 3D, esqueleto e texturas (`001.ymx` / `oct*.ymx` → `JBOY`, `*.tex` → `DDS`)

- Em `DAT/chara/001/001.pac`, as malhas (`001.ymx` corpo, `001_t.ymx`, `001_e.ymx`, `001_s.ymx`, `001_g.ymx`) são comprimidas com **`YZLI`** (16 B cabeçalho + zlib `0x78 0x9c`). Em `octagon_00.pac`, os `oct*.ymx` já vêm descomprimidos em `JBOY`.
- **Layout completo confirmado de `JBOY`** (`YOBJ` Big-Endian, ex.: `001.ymx` = 1.494.996 B, `oct_cag0.ymx` = 24.188 B):
  - **Cabeçalho:** `hdr[6]` = `mesh_count` (`16` em `001.ymx`, `5` em `oct_cag0.ymx`), `hdr[7]+8` = `mesh_table_offset` (`0x50`), `hdr[8]` = `bone_count` (`167` em `001.ymx`), `hdr[10]+8` = `bone_table_offset` (`0x1692c8`), `hdr[11]+8` = tabela de nomes de textura (`16 B` ASCII cada, ex.: `001_skin`, `cage_00`).
  - **Tabela de ossos (`80 B` por osso):** `{char[16] nome, vec4 pos, vec4 rot_euler_rad, s32 parent_index, …}`. Raiz `null` (0) → `Bip` (1) → `Bip Pelvis` (4) → pernas / coluna / braços (93 ossos `Bip*` + auxiliares).
  - **Descritor de malha (`0xb8 = 184 B` por submesh, confirmado via `POF0`):**
    - `+0x00`: `u32 vertex_count`; `+0x08`: `u32 bone_palette_count` (`≤ 20`); `+0x0c..+0x5b`: `u32 bone_palette[20]`.
    - `+0x68` (**vértices**): `u32 data_offset` (4 B) + **`N × 28 B`** `{vec3 pos (12 B), vec3 normal (12 B), u32 rgba (4 B)}`.
    - `+0x6c` (**skinning**): **`N × 32 B`** = **4 influências de 8 B** `{u8 palette_idx (0xff = vazio), 3 B pad, f32 weight}` (soma dos pesos = `1.0`).
    - `+0x70` (**UVs**): **`N × 8 B`** `{f32 u, f32 v}`.
    - `+0x74` (**tangentes**): `vec3 tangent` por vértice.
    - `+0x7c`: nome ASCII do shader (`"yVFighterSkin"`, `"yVOctagon"`).
    - `+0x98`: tabela de parâmetros de material/drawcall (`0x000f0018` = índice de textura: `g_mDiffusePrm` → `0`, `g_mNormalFxPrm` → `1`, `g_mOcclusionPrm` → `2`; `0x000a0018` = escalar float: `g_fSpecLev`, `g_fSpecPow`); **`+0x9c` (índices)**: cabeçalho 12 B `{u32 prim_type=6 (Triangle Strip), u32 index_count, u32 data_offset}` + **`index_count × u16`** (tiras de triângulos com índices degenerados).
    - `+0xa8..+0xb7`: esfera delimitadora `(cx, cy, cz, radius)`.
  - **Espaço dos ossos:** confirmado como **transformações locais** relativas ao osso pai (ex.: `Bip` em `y=-91,61 cm` sob `null`; `Bip L Calf` em `x=20,43 cm` sob `ThighTwist`), diretamente utilizáveis em glTF 2.0.
- **Texturas (`oct.tex`, `all.tex`):** container `.pac` de 32 B/entrada contendo arquivos `.dds` comprimidos com `YZLI` (16 B + zlib) → **`.dds` padrão (DXT1/DXT5, sem swizzle)**, compatível nativamente com Godot 4.x.
- **Áudio (`DAT/sound/`):** pacotes Wwise (`sound.pck` 1,54 GB, `events_structures.pck` 3,20 MB) + metadados de eventos (`DialogueEventData.dat`, `ImtPlayEvent.dat`).

---

## 4. Formato das animações (`YANM` em `extracted/DAT/motion/*.mpc`)

Cada folha de animação (`A`/`B` pareadas) contém `YANM` + `POF0` + `YATR` + `POF0`.
Estrutura binária confirmada diretamente nos dados (`E/D352/00A`, `E/K001/00A`, `D/B252/20A`, `F/B340/10B`):

- **Cabeçalho `YANM` (8 B):** `{u16 version=0x0400, u16 num_tracks (24 no rig base), u32 first_track_offset (0x08)}`.
- **Lista de trilhas de tamanho variável** (caminha perfeitamente de `0x08` até o início dos dados de keyframes, ex.: `0x238` em `E/D352/00A`):
  - Cada trilha começa com `{u16 flags, u16 record_size, u32 bone_hash}` (os mesmos `bone_hash` usados em `0.ycx` e `1.ycx`!).
  - **`flags` define os canais presentes na trilha:**
    - `0x8000` (24 B): canal de **translação 3D** (`{u32 ptr, u32 count, f32[4] origin_or_scale}` — presente no root `0x3e8b9726` e na pelve `0x0010b4f0`).
    - `0x4000` (8 B): canal de **rotação 3 eixos** (`{u32 ptr, u32 count}`; keyframes de 4 B `{s8 x, s8 y, s8 z, u8 delta_frame}`).
    - `0x1000` (8 B): segundo canal de **rotação 3 eixos** (`{u32 ptr, u32 count}`).
    - `0x0800` / `0x0400` (8 B): canal de **rotação 1 eixo (dobradiça)** — observado exatamente nos pares simétricos de **cotovelos e joelhos** (`0x6198f425`/`0x6198f4d5` e `0x64d45e02`/`0x7ad45e02`)!
- **Duração em quadros:** a soma dos `delta_frame` de uma trilha bate exatamente com o último quadro de `YATR` (ex.: `0 + 20 = 20` em `E/D352/00A`, `0 + 30 = 30` em `E/K001/00A`, `0 + 186 + 162 = 348` em `F/B340/10B`).
- **Algoritmo de hash de osso confirmado (`rol32(h, 7) ^ byte`):**
  - Verificado com **23/23 correspondências exatas** entre os nomes de ossos de `001.ymx` (`JBOY`) e os `bone_hash` de `YANM` e `YCX`:
    - `Bip` (`0x0010b4f0`), `Bip Pelvis` (`0x347d3654`),
    - Perna E/D: `Bip L/R Thigh` (`0xbd5b5259`/`0xbd5b2a59`), `Bip L/R Calf` (`0x6198f425`/`0x6198f4d5`), `Bip L/R Foot` (`0x613b75b7`/`0x613b7547`), `Bip L/R Toe0` (`0x637b70f3`/`0x637b7003`),
    - Tronco/Cabeça: `Bip Spine` (`0x7cc9b660`), `Bip Spine1` (`0x64db300f`), `Bip Spine2` (`0x64db300c`), `Bip Neck` (`0x095cd669`), `Bip Head` (`0x099cd766`),
    - Braço E/D: `Bip L/R Clavicle` (`0x5b214d4e`/`0x5b214d41`), `Bip L/R UpperArm` (`0x6865b2cf`/`0x6865b2c0`), `Bip L/R Forearm` (`0x64d45e02`/`0x7ad45e02`), `Bip L/R Hand` (`0x60f8f527`/`0x60f8f5d7`).
    - *(Trilha `[0]` `0x3e8b9726` é o canal de root motion do personagem; nome textual exato ainda não encontrado.)*
- **Desquantização, ordem Euler e interpolação confirmadas no código (`0x8223edc8`, `0x827a46c8`, `0x8223f780`, `0x8223fbc0`, `0x82240080`; sonda Xenon `yanm_rot_probe`, `ev_18f1551b…`):**
  - **Ordem Euler → Quaternion (`0x827a46c8`):** **`q = qZ * qY * qX`** (intrínseca ZYX / extrínseca XYZ).
  - **Quantização em duas camadas (base grossa + resíduo fino):**
    - **Rotação 3 eixos (`0x4000` base + `0x1000` refinamento, `0x8223edc8`):** base usa `s8 × (π / 128)` (`0.024543693` rad = `1,40625°/passo`) → `0x827a46c8(rx, ry, rz)`; canal fino elimina o erro residual de 8 bits.
    - **Rotação 1 eixo / dobradiça (`0x0800` base + `0x0400` refinamento, joelhos/cotovelos):** descritor `{u32 ptr, u16 count, u16 axis}` (`0`=X, `1`=Y, `2`=Z), keyframes de 2 B `{s8 val, u8 delta_frame}`, três escalas exatas confirmadas: **`0x8223f780` = `π / 128` (`0.024543693`)**, **`0x8223fbc0` = `π / 4608` (`0.0006817693`, = base/36)**, **`0x82240080` = `π / 11520` (`0.0002727077`, = base/90)**, com interpolação **spline cúbica** (`*(obj+0x14) == 1`) ou linear → quaternion via `0x827a3e88`.
  - **Translação 3D (`0x8000`, `Bip` / root motion):** cabeçalho `f32[4] = [scale, ox, oy, oz]` (ex.: `oy ≈ 80,6 cm` em pé) + keyframes de 4 B `{s8 dx, s8 dy, s8 dz, u8 delta_frame}` → `(ox + dx * scale, oy + dy * scale, oz + dz * scale)`.
- **Sincronização espacial pareada A + B confirmada nos dados (`common_4.mpc`, pares `D/B210/00`, `D/B210/01`, `D/B250/00`, `D/B250/20`):**
  - **Trilha `A` (iniciador):** root `0x3e8b9726` começa em **`pos = (0, 0, 0)`**, **`rot = (0, 0, 0)` (0°)**.
  - **Trilha `B` (alvo/conduzido):** root `0x3e8b97a6` (`0x3e8b9726 ^ 0x80`) começa em **`pos = (0, 0, -100.0 cm)`**, **`rot = (0, -128, 0)` (`-π = -180°` em Y)** — ambos compartilham a mesma âncora de mundo e o próprio `YANM` já carrega o alinhamento frente-a-frente de 1,00 m!

---

## Camadas de refinamento da rotação (29/11/2026)

Motivo: o operador reclama da fluidez. Medindo a caminhada original no rig, o
pé de apoio escorregava de 8 a 24 mm por quadro no clipe cru.

**Observado no código** (recorte `analysis/motion_assets/yanm_refine_probe`,
Ghidra 12.1.3 pelo REA, `PowerPC:BE:64:Xenon`, carrier `8bb9425e…`; despacho
`0x822458f8` nos recortes `yanm_dispatch_probe` e `navigation_yanm_probe`):

- A rotação grossa tem passos de 1,40625° (`s8 × π/128`). Depois de amostrá-la,
  o despacho multiplica (`0x827a43c0`) por **no máximo um resíduo**, amostrado
  nos tempos de chave do próprio resíduo:
  - 3 eixos: canal `0x1000`, chaves `{s8 rx, ry, rz, u8 delta}` × `π/4608`
    (`0x8223eec8`, amostrador `0x82244f58`); se ausente, canal `0x0010` com as
    mesmas chaves × `π/11520` (`0x8223ef48`, amostrador `0x82245298`);
  - dobradiça: canal `0x0400` × `π/4608` (`0x8223fbc0`); se ausente, canal
    `0x0008` × `π/11520` (`0x82240080`).
- Ordem dos descritores depois do cabeçalho de 8 B da trilha (acessores
  `0x8223f070`, `0x8223f0d0`, `0x8223f138`, `0x8223f2a0`, `0x8223f330`,
  `0x8223f3c8`): `0x8000`, `0x4000`, `0x2000`, `0x1000`, `0x0800`, `0x0400`,
  `0x0200`, `0x0100` (16 B a mais), `0x0010`, `0x0008`, `0x0004`.

**O que estava errado em `tools/yanm_decoder.py`:** o canal `0x1000` era pulado,
o `0x0400` era lido com a escala `π/11520` e só quando não havia rotação grossa,
e os descritores `0x0200`/`0x0100` não entravam na conta dos deslocamentos.

**Alcance** (todas as 9.712 folhas com `YANM`, sem erro de leitura): 123.565 das
175.891 trilhas de 3 eixos têm o resíduo `0x1000` e 17.450 das 36.036 de
dobradiça têm o `0x0400`. Os canais `0x0010` e `0x0008` não aparecem em nenhuma
folha. Ou seja: quase todo clipe do jogo estava sendo tocado com erro de até
0,7° por eixo em cada junta.

**Inferência:** a ordem da multiplicação é grossa × resíduo. A rotina VMX não
deixa ler a ordem; ela foi escolhida pelo efeito medido na caminhada `AK100`:

| Dedo do pé de apoio, por quadro | Só grossa | Grossa × resíduo | Resíduo × grossa |
| --- | --- | --- | --- |
| `AK100_00`, esquerdo (quadros 13–45) | 8–24 mm | 1–11 mm, picos de 30 mm | 2–59 mm |
| `AK100_00`, direito (quadros 0–12) | 1–8 mm | 1–9 mm | 4–24 mm |

**Consequência medida num clipe conhecido:** na desistência `LD020_00_B`, as
"três batidas" de 6 cm medidas em 24/11/2026 eram os degraus da rotação grossa.
Com o resíduo, a mão dá um tapa nítido no quadro 36 (de 57,7 para 26,7 cm) e
depois só pequenos toques. O teste foi ajustado para o movimento real.

**Aplicado:** `descriptor_offsets`, `refine_rotations` e `sample_rotation` no
decodificador; o GLB do lutador e todas as bibliotecas de movimento foram
regenerados; `godot/assets/original_routes.json` foi medido de novo (255 rotas,
243 jogáveis, como antes).

**Lacunas:**
- os canais `0x0200` e `0x0100` (4.466 trilhas) não são decodificados;
- o amostrador da rotação grossa (`0x822448b8`) usa uma interpolação de quatro
  quatérnions (`0x827a44d0`) quando há cache; o exportador interpola linear;
- os picos de 30 mm que restam no pé de apoio não têm causa identificada.

---

## Status: pronto para o exportador Python (`tools/`)

Todos os formatos necessários para o protótipo de **grappling puro / BJJ sem kimono** no Godot 4.x estão decodificados em nível de byte:
1. Catálogo de mecânicas (`posTbl`, `posMv`, `wdat`, `wdms`, `alist`, `psbb`, `comb`) + mapa PS5 DualSense (`0x821504e8`).
2. Cage e colisores (`octagon.ycx`, `0.ycx`/`1.ycx`).
3. Malhas 3D rigadas e texturas (`JBOY`/`YMX` + `.tex` → `.dds`).
4. Animações pareadas A+B (`YANM` + `YATR` + hash `rol32(h, 7) ^ byte`).
