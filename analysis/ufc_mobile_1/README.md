# EA Sports UFC (celular, 1.9.3786573): o chão que virou clipe do jogo

Pedido do operador (26/12/2026): "extrair as animações de grappling", "Sim, comece, baby steps"
e, depois de ver os primeiros pares, "podemos continuar a implementar tudo de chão do ufc mobile 1,
inclusive sem atravessamentos visiveis". Os arquivos da EA ficam em `analysis/cache/ufc_mobile_1/`
(fora do git). No jogo entram só os clipes já convertidos para o nosso esqueleto
(`godot/assets/motion_extra/ufc1_ground.res`).

## Alvo

- APK, SHA-256 `52a19c384618fccf078e922404e227e43e5a708e301d591fd278a5e677ba16dc`, e OBB,
  SHA-256 `07398cbc08f7424d1b2c6b65dec75bb27141179817dee89e74b94e9e615dce9f`, do XAPK que o
  operador trouxe.
- As animações estão no OBB: `ufcf2p/data/common/anim/ufc_f2p.cba` (e
  `ufc_f2p_fighters_common.cba`, os mesmos formatos em big endian). São do ANT, o motor de animação da
  EA, com um esqueleto do tipo HumanIK, medido em pés, a 60 quadros por segundo.
- O descompressor está em `libufcandroidzf.so` (x86), aberto no REA (evidências
  `ev_538206c2…`, `ev_61d79b17…` e `ev_dd1ead08…`).

## Como foi lido

`tools/ant_bank` (Rust, `check`, `list`, `glb` e `pairs`):

1. `bank.rs`: o arquivo descreve a si mesmo (`GD.STRM` com os tipos em `GD.REFL` e os objetos em
   `GD.DATA`), então os campos são lidos pelo nome.
2. `dct.rs`: `DctAnimationAsset` guarda blocos de oito quadros de uma DCT-II, quantizados e
   empacotados bit a bit. Quantização em `fn_d97340`, larguras em `fn_d94ef0`, ordem dos bits em
   `fn_d96a70` e `fn_d8f600`, matriz em `0x287d9b0`.
3. `rig.rs`: `ChannelToDofAsset`, `RigAsset` e `LayoutAsset` dizem que junta cada canal move.

`check` confere o banco inteiro pelo comprimento dos quatérnios, que tem de dar 1, e pelo
enchimento no fim de cada clipe.

## Como foi convertido

- `fit.rs` leva cada osso ao nosso esqueleto e mantém mãos e pés onde o clipe os põe. Os dois
  lutadores dividem a mesma escala e o mesmo espaço.
- `separate.rs` tira um corpo de dentro do outro. O clipe inteiro é um problema só de mínimos
  quadrados: cada junta gira um pouco, quem se tocava continua se tocando, nada entra no tatame e
  a correção de um quadro é presa à do seguinte. As cápsulas são as do ragdoll mais fatias tiradas da
  pele (`limbs.rs`).
- `room.rs` corrige o que as cápsulas não veem: onde a pele ainda aparece dentro do outro corpo, o
  par de partes ganha a folga que faltou e o clipe é resolvido de novo, até oito vezes.
- A tabela `ufc1_ground.tsv` diz que clipes entram e como se chamam no projeto.

## Observado

- 238 pares de chão: 5 posições de espera, transições entre guarda, meia, montada e cem
  quilos, saídas para em pé, 12 finalizações completas e 16 tentativas que o banco só tem negadas.
- Cada finalização completa tem entrada, cinco estágios em laço com a passagem entre eles, uma ou
  duas batidas (com o atacante se levantando depois), a tentativa negada e a quebra do último estágio.
- Depois da conversão, no pior quadro de cada clipe: 219 clipes sem nenhum ponto de pele a mais de
  1 cm dentro do outro corpo, 17 com até 6 pontos, e dois acima disso (`UG_OMOPLATA_GUARD_STAGE_1`,
  15 pontos a 1,4 cm, e `UG_TRIANGLE_GUARD_ATTEMPT_01`, 7 a 1,2 cm). Antes eram de 89 a 7.033 por
  clipe, a até 15 cm. Mãos e pés ficam em média a 4 cm de onde o clipe os punha (no pior clipe, 11).
- Os dedos são animados clipe a clipe, ao contrário dos do original.

## Inferência

- `DOM` e `SUB` são quem está por cima e quem está por baixo, e o sufixo `_01` é a mesma transição
  defendida. Bate com as poses vistas, não foi lido no código.
- Os cinco estágios são os da disputa de finalização (o UFC Mobile 2 tem
  `submission_stage_stage_1` a `5`). A regra não foi lida: no Open Mat quem escolhe o estágio é o
  medidor da nossa disputa.

## Lacuna

- A conversão tira o atravessamento entre lutadores do nosso porte médio. Num porte
  pesado, cinco clipes medidos na arena voltaram a se atravessar de 1,3 a 4,0 cm.
- Nada do jogo da EA foi executado, e os sons dele não foram lidos: os toques no tatame dos clipes
  novos são eventos nossos, tirados da altura de mãos, pés, joelhos e quadril.
