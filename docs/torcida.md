# Torcida (público) no jogo original — levantamento REA (27/11/2026)

Pedido: "Adicione torcida também como é o UFC BJJ, veja como é feita no jogo
original". Implementado: `Crowd` (godot/arena/crowd.gd), instalado por
`MatchPresence`, com modelos, animações e sons originais nas cadeiras do Bowl.

## Recortes REA/Ghidra (Xenon)

| Recorte | Captura | Conteúdo |
| --- | --- | --- |
| `crowd_probe` | `ev_a6ffb311…` | `0x82cc8c48` (carrega `audience/aud_%03d.pac`, `osp_%03d.pac`, `audience_comp.mpc`), `0x82b798a8` (lê `sys/aud_config`), `0x82bac5d8` (áudio da torcida) |
| `crowd_module_probe` | `ev_9a1f47df…` | módulo do público `0x82b70000–0x82b7a000`, leitor do `aud_config` `0x82d60000–0x82d62000` |
| `crowd_anim_probe` | `ev_1fe8ec8a…` | máquinas de estado das animações `0x82d5c000–0x82d60000` |
| `crowd_motion_probe` | `ev_59f75191…` | diretor de reações `0x82bdf000–0x82be6000` |
| `crowd_comp_probe` | `ev_ca52221d…` | leitor do cabeçalho comp `0x82237548`, amostrador `0x82236550` |
| `crowd_euler_probe` | `ev_f09ac9d9…` | matriz de Euler `0x82235f58` |

## Arquivos originais

- `DAT/audience/aud_000.pac` e `aud_003.pac`: 12 torcedores cada (`000.pac`…`011.pac`),
  cada um com `model_h.ymx` (≈400 vértices), `model_l.ymx` (≈210) e `texture.tex`.
  Esqueleto reduzido de 17 ossos `Bip` (lido por `tools/jboy_to_glb.parse_jboy`).
  `osp_*.pac` = pessoas especiais (`model.ymx` + textura); `xgp_000.pac` idem.
- `DAT/stage/0000.pac`: `0000_aud.ydp` (posições dos torcedores no estádio, árvore
  de caixas `DUMY`/`POF0`; nomes de grupo `h_aud_000_00`/`l_aud_000_00`),
  `0000_aud.dat`, `0000aud.lig`. Formato do `.ydp` ainda não decodificado.
- `DAT/motion/audience_comp.mpc`: 321 clipes `A…Z` num formato **comprimido próprio**
  (folhas `DUMY` + `POF0`, blocos de 16 bytes) — ver "Formato comp" abaixo.
- `DAT/motion/audienceMove.mpc`: 57 clipes YANM comuns (decodificáveis hoje):
  `K001…K051` (20 trilhas, em pé, sem deslocamento da pélvis) e `P001…P006`
  (1 trilha longa, provavelmente trajetos de pessoas andando).

## `sys/aud_config` (game_x) — confirmado em `0x82d60670`

Cabeçalho: 4 offsets `{0x10, 0x7fa0, 0x80c4, 0x90bc}`.

1. Tabela de animações em `0x10`: `u32 77?`, `u32 linhas = 53`; em `0x7fa0`,
   `u32 colunas = 72` e 72 contagens (2 nas colunas 0–4, 1 nas demais). Os nomes
   (8 bytes cada) vêm em ordem linha → coluna → variantes. Linha = conjunto de
   animações ("personalidade"); coluna = estado da torcida. `0x82d60280(linha,
   coluna)` sorteia uma variante não vazia.
2. Grupos em `0x80c4`: `u32 4, u32 85`, registros `{char[32] nome, s32[4]}`. Nome
   `aud_NNN[_SS]` / `osp_…` / `pad_…` / `rsp_…` → tipo 0–3, id e sub-id; os 4
   inteiros são as linhas permitidas. `0x82d600c0(tipo, id, sub)` sorteia uma
   linha (ex.: `aud_000` → linhas 0–3, famílias `A`/`C`; `aud_003` → linhas 8–9,
   família `E`).
3. Pessoas especiais em `0x90bc`: 7 registros `{char[32], f32 0, f32 500, u32, u32, u32}`.

Máquinas de estado (`crowd_anim_probe`): a classe de 14 estados (vtable
`0x8215001c`, montada em `0x82d5f280`) usa as colunas 0–13; os estados 6 e 8
juntam também as colunas 14/15. A classe de 46 estados (`0x82150024`,
`0x82d5f468`) usa as colunas `0x1f…`. `0x82d5dfb8` resolve o nome do clipe
(`"Q000_00"` → variante 00) no banco de motion.

## Diretor de reações e "voltagem" — `0x82bdfc98` / `0x82bdfae8` / `0x82bdf430`

- `sys/voltage` (game_x): cabeçalho de offsets `{0x14, 0x7c, 0xec, 0x100}`,
  `u32 55` registros de 16 bytes a partir de `0x100`:
  `{u16 id (9001–9059), u8 tipo+1, u8 lado+1, u32 evento Wwise, u8 flags, …}`.
  A cada quadro, `0x82bdfae8` testa se o id está ativo (`0x82c5b868`) e monta o
  pedido para `0x82bdf430`.
- `0x82bdf430`: tipo 3–9 → comando do gerenciador de público `0x82b6fe40`
  (`0x15…0x1b`; tipos 5/6/7 também escolhem `0xb/9/10`, `0xe/0xc/0xd`,
  `0x11/0xf/0x10` conforme o lado favorito, e `0x1c` para o canto 1); posta o
  evento Wwise na torcida (`0x827d26f8(…, evento, 3)`); tipos 0/1 fixam a
  voltagem (`+0x3c`) em `tabela[tipo]`; 8/9 iniciam rampa (mínimo 500, alvos 900/1000);
  os demais somam `tabela[tipo]` multiplicado pelos modificadores do arquivo.
- Os ids 9001–9059 não são números de ação do `sys/acno`; o que cada um
  representa na luta ainda não foi identificado.

## Áudio — `0x82bac5d8`

- Objeto de jogo Wwise `CROWD_BED` (lista de objetos em `0x820f1f38`).
- Leito contínuo: evento `0x9de3b203`, só disparado se ainda não estiver tocando
  (`0x827d6650`): switch `0x51e0587` → `4432648` (17,6 s, loop) e `29224079` (33 s, loop).
- Reações (eventos `0xe25e9e76`, `0x41b07dd5`, `0x6d3a3518`, `0x5cc8abbe`, …): poucos
  `.wem` — `15153738` (6,1 s), `26414004` (3,9 s), `68608300` (3,3 s),
  `54854117` (5,6 s), `7167952` (20,8 s, loop), `972249894` (12 s, estéreo).
- `crowd_reaction_trigger` (variável de depuração) posta `0xe25e9e76`.

## Formato comp (`audience_comp.mpc`) — decodificado

`tools/audience_motion.py` (testes em `tests/test_audience_motion.py`):

- `0x82237548`: após `DUMY` (16 B) e a tag `POF0`, `u16 ossos, u16 segmentos,
  u32 amostras, u32 blocos de rotação, u32 blocos de posição, u32 bytes da tabela,
  f32 taxa (0,5)` e 5 offsets: flags por osso `{u8 rot_estática, u8 pos_estática}`,
  pares `{s16 bloco_rot, s16 bloco_pos}`, blocos de rotação, blocos de posição e a
  tabela `u8 [osso][segmento]`.
- `0x82236550`: `amostra = floor(0,5 · quadro60)` (30 Hz); `segmento = amostra >> 2`,
  `sub = amostra & 3`. Bloco de 16 B = 3 componentes `{s8 base, s8 s[4]}` + `u8 escala`.
  Rotação: bloco fixo ou `bloco_rot + tabela[osso][segmento]`;
  `ângulo = (s[sub]·escala/255 + base)·π/63,5`, envolvido em ±π. Posição: bloco fixo
  ou `bloco_pos + segmento`; `ligação + s[sub]·escala/255·150/127 + base·250/127` (cm).
- `0x82235f58`: `Rx·Ry·Rz` (vetor-linha) = `euler_zyx_to_quat`.

Conferência: nas famílias A/C/E/J a pélvis desce 39 cm (sentado); H/X ficam de pé.
Captura renderizada (Xvfb/OpenGL3) mostrou a torcida sentada, de frente para o tatame,
reagindo durante uma finalização.

Texturas: `texture.tex` traz `MCT1` (um componente LZX BC1 = MCT2 sem alfa), 4
variantes de cor por pessoa; `tools/export_crowd_assets.decode_mct1` reaproveita o
decodificador MCT2 dos olhos.

## Implementação no Godot

- Exportação: `PYTHONPATH=. python3 -m tools.export_crowd_assets --vgmstream
  ~/tools/_dl/vgmstream/bin/vgmstream-cli` → `godot/assets/crowd/` (12 GLB, 48
  texturas, `crowd_male.res`/`crowd_female.res` com 154 clipes, 14 sons,
  `crowd.json` com grupos, linhas, estados, registros do `sys/voltage` e sons).
- `Crowd` ocupa poucas cadeiras `Assento*` do Bowl (escolha de protótipo). Em
  27/11/2026 o operador pediu um público pequeno e silencioso, como numa partida de
  tênis: a ocupação cai de 45% na primeira fileira para 6% na última (cerca de 20% no
  total), o leito toca a −27 dB e as reações a −19 dB (antes eram 85% das cadeiras,
  −12 dB e −5 dB). Depois, ainda barulhenta: o estúdio passou a ter **90 cadeiras**
  (6 setores × 3 fileiras × 5, a 0,78 m; antes eram 216 a 0,44 m,
  `tools/build_bowl_arena.gd`). A ocupação vai de 45% na frente a 20% atrás (~30
  pessoas), o leito toca a −34 dB e as reações a −26 dB. Na terceira rodada:
  - 7 blocos de cadeiras **em volta do bowl**, um por face do octógono menos a da
    entrada: 105 cadeiras;
  - leito a −42 dB (quase só ambiente);
  - reações audíveis só nos lances grandes e na finalização (tipos 7 e 9), a −30 dB. Pessoa e cor sorteadas; linha sorteada no grupo `aud_NNN` (como `0x82d600c0`); clipe = variante
  sorteada de uma coluna do estado (como `0x82d60280`); ao fim do clipe, sorteia outro.
- `CrowdVoltage` (godot/grappling/crowd_voltage.gd): tipos e valores do `sys/voltage`
  (tabela em `0xec`: 0, 1000, −5, −10, −15, 2, 10, 20, 30, 30); tipos 0/1 fixam, 8/9
  seguram (900/1000 quadros), os demais somam.
- Som: leito `CROWD_BED` (`0x9de3b203`, alterna `4432648`/`29224079`) e reações pelos
  eventos dos registros do `sys/voltage`: tipo 5 → `0x3d065f94`, 6 → `0x5973c9ce`,
  7 → `0x33088ed8`, finalização (tipo 4) → `0xe55b7cf6`.
- **Escolhas de protótipo** (não decodificadas): escala 0–100 do medidor, decaimento
  (1,5/s até 10), faixas medidor → estado parado (estados 1, 0, 2, 3, 4, ordenados pela
  quantidade de movimento medida), estados das reações (7/10/11) e da comemoração
  (6/8/13), o mapeamento evento da arena → tipo (tentativa de finalização = 7, queda =
  6, outras transições = 5, fim da luta = 9), ocupação, altura do assento, volumes.
- Testes: `godot/tests/run_crowd_tests.gd` (30), `tests/test_export_crowd_assets.py`.

## Pendências

1. Validação do operador: ver e ouvir a torcida (pose sentada, reações, comemoração,
   volume do leito).
2. Formato `.ydp` (posições originais; para o Bowl, as posições são as cadeiras do operador).
3. Comando do gerenciador `0x82b6fe40` (qual estado cada reação escolhe no original)
   e o decaimento/escala do medidor (`0x82bdde78`, `0x82bddc28`).
4. Significado dos ids 9001–9059 do `sys/voltage` e da tabela de comandos `0x82b6fe40`.
