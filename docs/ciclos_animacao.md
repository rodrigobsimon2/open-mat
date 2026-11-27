# Ciclos de animação — janelas originais e emenda (24/11/2026)

Relato do operador: as animações "ficam em loop e, quando acabam, dão um salto
para o início", tanto nos idles quanto na movimentação livre do LS.

## Observações (YATR exportado)

Em `godot/assets/fighters/001/yatr_events.json`, os idles marcam a região
repetida com eventos próprios: tipo 0 (início) e tipo 1 (fim). Exemplos:

| Clip | Início (quadro) | Fim (quadro) |
|---|---|---|
| AA000_00_A (idle em pé) | 0 | 146 |
| HA000_00_A | 15 | 215 |
| HT000_00_A (idle de turtle) | 30 | 222 |

Os passos usados pelo LS não têm janela 0/1; terminam em evento 2
(AA220 q.45, AA700 q.20, AA702 q.24) ou 223 (AA354 q.40). São movimentos de
execução única no original.

## Evidências REA/Ghidra

Ghidra 12.1.3, linguagem `PowerPC:BE:64:Xenon`, fixtures estáticas (não o
executável original); nenhuma execução do Xbox 360.

- `analysis/motion_assets/motion_cycle_probe/` —
  `ev_097a9bcc1ab090fc0061785dc576774f88f0e36d613b82d6b077022e20b110ff`.
- `analysis/motion_assets/motion_cycle_events_probe/` (0x8223d8b0, 0x8223bb78,
  0x8223c920, 0x82b9a478) —
  `ev_6be8f289978e6cdbf6ca6dd02aa71bf23aac2f4c703d8bc4924cce2a659e3020`.
- `analysis/motion_assets/motion_cycle_bounds_probe/` (0x82236e80, 0x82236dc0):
  apenas descompilação; sem `capture.json` (a sessão anterior foi interrompida
  por limite de uso antes do registro). Sem conclusões atribuídas a ela.

Inferência (da sessão anterior, não reverificada linha a linha): o player do
original repete apenas dentro da janela 0/1; quadros antes do evento 0 são
entrada única. Pseudocódigo não é o código original.

## Implementação

`godot/arena/animation_cycle.gd` (`AnimationCycle`), chamado por
`FighterRig.advance_pose`:

- Clips repetidos usam a janela 0/1 quando existe; caso contrário, o clip
  inteiro. Todos ficam `LOOP_NONE` no `AnimationPlayer`; a repetição é manual.
- Na emenda, captura a pose visível, busca o início da janela e mistura por
  até 0,16 s (`FighterPoseBlend`), evitando o salto de ~40 cm do pé no passo.
- Repetição de passos é adaptação do protótipo (o original não os repete).

### Correção desta sessão

Somas de deltas em ponto flutuante podiam parar alguns microssegundos antes
do fim. O `AnimationPlayer` então chegava ao último quadro, **parava**, e a
repetição nunca ocorria; a próxima chamada `play_clip` reiniciava o clip no
quadro 0 sem mistura — o salto relatado. Agora a emenda usa tolerância de
0,5 ms (`END_TOLERANCE_SECONDS`). Reproduzido antes da correção com o passo
`footwork/AA220_00_A` (posição presa em 0,75 s, `is_playing() == false`).

## Testes

`godot/tests/run_animation_cycle_tests.gd` (15 verificações, em `./tools/test`):
janela nativa do HA000, clip único, passo sem janela nativa, contagem e destino
da emenda, preservação do progresso em pedidos repetidos, deslocamento do pé
< 8 cm na emenda do passo, player ativo após fim arredondado, delta inválido.

Validação visual pendente com o operador: idles (em pé, turtle) e passos do LS.
