# Entrega de cinturão no original (sonda `belt_ceremony`)

Pedido do operador (10/12/2026): ver como o UFC Undisputed 3 apresenta o
cinturão, para emular no pós-luta de `ufc_bjj_title`. Só análise estática
(disco + imagem de memória + pseudocódigo Ghidra). Nada foi visto rodando.

Sondas irmãs, mesma pasta-mãe: `belt_ceremony2_probe` … `belt_ceremony6_probe`
(`seeds.tsv`, `functions/`). Scripts usados em `tools/` desta pasta
(`isoget.sh` copia arquivos da ISO pelo `xdvdfs_inventory.json`; `pacx.pl`
abre `.pac` e infla `YZLI`; `pmflw.pl` decodifica `sys/pmflw`; `actors.pl`
lista atores por grupo de cena; `ypc.sh` lista os nós de um `pms/pb`;
`xref.rs` acha chamadores e ponteiros na imagem de memória).

## Observado

### Modelo do cinturão

| Arquivo | Conteúdo |
| --- | --- |
| `DAT/object/020.pac` | Cinturão UFC. `020.tex` (498.912 B) + `020.ymx` (95.776 B, JBOY, 2 malhas, 10 ossos: `root`, `championbelt`, `l_belt_00..03`, `r_belt_00..03`; texturas `belt`, `belt_n`, `buckle`, `cube_env`; shader `yVEquipment`). `tools/jboy_to_glb.py` converte. |
| `DAT/object/305.pac` | Cinturão WFA (`wfa_belt`). |
| `DAT/object/400.pac`, `410.pac` | Dois cinturões do lado PRIDE (`plate`, `jwel`, `mirror`). |
| `DAT/caf/belt.pac` (6 KB) | 8 entradas de 0x2e0 B: `body00..03.dat`, `shirt00..03.dat`. Blocos `DUMY`+`POF0` com uma transformação por osso do cinturão (segmentos de ~12,96 cm): a forma da tira em volta da cintura, por tipo de corpo, sem e com camisa. |
| `beltp.dat` (736 B) em `DAT/chara/NNN/NNN.pac` | O mesmo, por lutador do elenco. Nome na entrada 29 da tabela `0x83333da0`. |
| `blta.dat` (2048 B) em `chara/NNN/NNN_acce.mpc` → `root/b_cloth/` | Junto de `sbmd.ymx` (camisa vestida com cinturão), `sbhk.hkx`, `sbyh.yhc`. |

Código: `FUN_82c48198(this, flags)` (classe de acessórios, vtable
`0x8213a360`, dona em `+0x3fc` do modelo do lutador): `flags & 0x200` carrega
o cinturão — `DAT_83574910 != 0` → `410`; `DAT_83574902 ∈ {1,2}` → `400`;
`DAT_835748f4 == 4` → `305`; senão `020`. `FUN_82c48270` mapeia `blta` →
slot 0x15, `sbmd` → 3. `FUN_827e7668` (carga do CAF, estado 0xb): `+0x10c & 4`
pede `caf/belt.pac`.

### Fluxo de cenas (`static_x:sys/pmflw`, `PFLW` v1, 41 fluxos)

Passos de 64 B `{u16 grupo, u16 slot, …, 10 × u32 máscaras}`. Pós-luta:

- fluxo 3: `410 · 420 430 440`; fluxo 4: `411 411 · 430 440`
- fluxo 19: `410 · 420 431 441`; fluxo 20: `411 411 · 431 441`
- fluxos 6/25: `500 · 430 440` / `500 · 431 441`

`FUN_822c5a20` troca pelo lado do vencedor (`obj+0x15c == 0`): 440 → 450,
441 → 451, 2440 → 2441. Tabela carregada em `DAT_83575e84` (loader
`0x82ed8fe0`; versão conferida em `FUN_822c49a8`).

### Tabela de cenas (`static_x:sys/cutscene`, 2329 × `eGGG_NNNN.pms`)

Carregada em `DAT_83575e80`; `FUN_822c0d48` monta `"e%02d_%04d.pms"`.
Registro: cabeçalho (u16 em `+0x1a`, id da cena u32 em `+0x2c` = arquivo
`DAT/pms/pb/<id/100>_<id%100>.ypc.yz`) + atores de 16 B
`{u8 tipo, u8 slot, …, u24 conjunto de motion, u8 variante, u32 flags}`.

Nos grupos do vencedor (440/441/450/451) há 21 entradas à parte, as únicas
com o ator tipo `0x0c` (motion 7400) **e** o lutador com flags `0x80000432`
(as comuns têm `0x8000002e`):

| Entradas | Cena `pms/pb` | `+0x1a` |
| --- | --- | --- |
| `0100`–`0115` | `3650`–`3662`, `3664`–`3667` | 450–650 |
| `0130`–`0134` | `3670`–`3674` | 600 |

(comuns: `0000`… → `36xx` menores, `+0x1a` = 450/500; `e2440` tem o par
PRIDE com flags `0x80000c02`.)

### As 22 cenas do cinturão (`DAT/pms/pb/3650…3674_00.ypc.yz`)

`YZLI` → `DUMY`/`POF0` com tabela de nós de 0x30 B (nome, tipo, id, nó pai,
4 offsets) e um `YANM` próprio por nó. Todas têm os mesmos 10 nós:

- `Camera(0)`, `SCENE(0)`
- `cast(1)` vencedor (YANM de 0x5b ossos), `cast(2)` (motion 6700),
  `cast(6)`, `cast(7)` (6900), `cast(11)` (7200)
- **`cast(12)`** (motion 7400, YANM de 0x5b ossos): só existe nestas cenas
- **`OBJ(1020)`**: o cinturão, com YANM próprio de 11 trilhas (os 10 ossos)
- `dmy(11)` preso a `Bip R Forearm` do vencedor

A cena comum de vitória (`3600`) tem 8 nós: sem `cast(12)` e sem `OBJ`.

Em `3650`–`3667` e `3672` o `OBJ(1020)` não tem pai (animado no espaço da
cena). Em **`3670`, `3671`, `3673`, `3674`** o pai é `cast(12)`, osso
**`Bip R Hand`**: o apresentador segura o cinturão na mão direita.

Duração (campo de quadros do YANM da câmera): 3650 651 · 3651 1581 ·
3652 863 · 3653 849 · 3654 889 · 3655 971 · 3656 821 · 3657 805 · 3658 813 ·
3659 681 · 3660 741 · 3661 1007 · 3662 856 · 3664 766 · 3665 1089 ·
3666 711 · 3667 699 · 3670 1122 · 3671 836 · 3672 872 · 3673 600 ·
3674 686 (cena comum 3600: 531).

## Inferido

- A entrega é uma **cena de vitória alternativa**, não um clipe solto: no
  último passo do pós-luta (440/441, ou 450/451 no outro canto) o jogo
  sorteia uma das entradas `01xx` em vez das `00xx`. O `cast(12)` é o
  apresentador que traz o cinturão e faz o gesto de pô-lo no vencedor; o cinturão é um ator
  com animação própria (tira de 8 ossos dobrando), não um acessório vestido.
- Flags `0x400` no lutador = "campeão" (pede o cinturão); `0x200` no
  acessório = carregar `object/0NN`. `caf/belt.pac`/`beltp.dat` dão a forma
  da tira quando ele fica **vestido** (entrada do campeão, camisa `sbmd`).
- `+0x1a` do registro parece peso/prioridade do sorteio (`FUN_822c12e0`
  sorteia 0–9).
- Tipos de ator: 1/0 lutadores, 2 árbitro, 6/7 corners, 11 locutor.

## Cenas decodificadas (20/12/2026)

`tools/export_belt_scene.py` lê o bloco inflado: tabela de nós a partir de `0x3c`
(0x30 B por nó: nome, 8 palavras; a 3ª tem o nó pai nos 16 bits altos, a 4ª aponta o nome
do osso, a 5ª e a 7ª apontam `YANM` do corpo e da colocação, com base `0x28`). O
`yanm_decoder.py` abre todos, lendo o tamanho no cabeçalho do bloco. 60 quadros por
segundo. A raiz `Bip` de cada ator quase não sai do lugar (±5 cm): ninguém anda. O canal
`0x0200` das trilhas de colocação é escala (`{s16 × 3 em 8.8, u16 quadro}`, sempre 1).

**Correção.** A primeira leitura deste arquivo dizia que nenhuma cena põe o cinturão no
campeão. O operador jogou o original e viu o cinturão ir para a cintura ou para o ombro.
Relida quadro a quadro com os bonecos do Open Mat, a `3651` mostra o gesto:

- quadros 0–80: o `cast(12)` está 1,2 m atrás do `cast(1)`, com o cinturão nas duas
  mãos, 21 cm à frente do próprio quadril; o `cast(2)` ergue o braço do campeão;
- 82–218: ele ergue o cinturão até 1,25 m e, por volta do 170, leva as duas mãos à
  frente, na altura da cintura (alcance de 0,55 m), enquanto o campeão, de costas para
  ele, abre os braços e olha para baixo. A trilha do cinturão não acompanha as mãos:
  desce para o quadril do apresentador;
- 219–246: a trilha salta a cada quadro (posições a ±40 cm); depois volta para perto do
  início e fica ali até o fim, enquanto o apresentador aplaude.

A câmera (`6fe9af06` posição, `68a55211` alvo, `69845291` lente) é um plano só, parado, a
~1,3 m do campeão e mirando a cabeça: no campeão ela mostra de 1,26 m para cima, e no
apresentador de 1,10 m para cima. A cintura dos dois fica fora do quadro, e o
apresentador aparece atrás do ombro do campeão. Inferência: a cena conta com isso, e o
cinturão vestido é o acessório do lutador (flag `0x400` nestas 21 entradas, forma em
`caf/belt.pac` ou `beltp.dat`); a trilha do `OBJ(1020)` depois do gesto é sobra.

- Chaves isoladas com o objeto 1,8 m abaixo do piso (quadro 81 em `3651` e `3667`, 24 em
  `3655`, 45 em `3672`) e o `cast(2)` a −50 m por dois quadros (116–117 em `3651`):
  objetos tirados de cena por um instante. O motivo não foi lido.
- Os 10 ossos do cinturão têm 2 chaves de rotação cada em todas as cenas: nas mãos a tira
  é um arco aberto fixo.
- `3670`, `3671`, `3673`, `3674`: o cinturão segue rígido o `Bip R Hand` do `cast(12)`
  (a placa a ~0,3 m da mão), que o ergue a 1,7–2,2 m do campeão. Provável variante do
  ombro; como chega ao ombro não foi lido.

### Cinturão vestido (`DAT/caf/belt.pac`)

`.pac` de 8 entradas de 0x2e0 B. Cada uma: contagem em `0x24`, depois 0x44 B por osso
(nome de 32 B, posição em cm, euler em radianos na ordem dos YANM, escala). `root` fica a
(5,9; 0; 13,9) cm de um osso não identificado; `l_belt_00` e `r_belt_00` a ±12,96 cm do
`root`, os seguintes a 13,44, 11,99 e 12,00 cm do anterior. Encadeados, os ossos fecham
um laço de ~40 × 27 cm (`body00`) a ~43 × 31 cm (`shirt00`), com as pontas cruzando atrás.
`blta.dat` de um lutador (`chara/001/001_acce.mpc`) traz a mesma estrutura.
`b_cloth/sbmd.ymx` e `s_cloth/ssmd.ymx` são malhas de roupa com o esqueleto inteiro do
lutador (a camisa da entrada, com e sem cinturão), e não um cinturão de ombro.

## Sem prova

- Quem liga `0x200`/`0x400` e escolhe as entradas `01xx` (luta de título +
  vencedor): chamador de vtable[2] e o filtro em `0x822bdbc8`/`0x822bd770`
  não lidos. `DAT_83574910`, `DAT_83574902`, `DAT_835748f4` sem nome.
- Diferença entre 440 e 441 (e 430/431): mesmas cenas `pb`; muda a lista de
  atores (431/441 sem locutor).
- Identidade dos `cast` e taxa de quadros das cenas (651 quadros = 10,9 s a
  60 Hz ou 21,7 s a 30 Hz).
- Nenhuma captura do original rodando.
