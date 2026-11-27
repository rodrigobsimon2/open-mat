# Lados do turtle e retorno do front headlock — 24/11/2026

O problema de direção não era apenas o yaw do par: HM200 e HM201 têm finais
em lados opostos do defensor, mas ambos eram seguidos pelo mesmo HT000, que
recolocava o atacante à direita. Girar o anchor inteiro não altera o lado
relativo ao defensor; por isso o ajuste anterior de alinhamento não resolvia.

## Observações do original

Reutilizadas as sondas REA/Ghidra `motion_to_action_probe` (Evidence
`ev_c2e09d6b845e742dbaf627dd203e05fce3966737d0ffb3aac9c6d74276a02312`)
e `action_start_probe`
(`ev_c90c1a7dae75279a5a0eb62c98664575236b2c35d1b737ee7fcca59a2540ed52`).
Ghidra 12.1.3, linguagem Xenon. A cadeia documentada em `grappling.md` é:
0x82c644b0 busca o último YATR 0xdf; 0x82c63b10 escolhe o campo a/b conforme
o papel e resolve jatb → acno → acms → pptb. Não houve execução do Xbox 360.

Nos bytes de `common_e.mpc`:

- HM200_00 termina no frame 60 com chaves 2090/2091 → M10/M10.
- HM201_00 termina no frame 60 com chaves 2091/2090 → M10/M10.

Ambos chegam a BackSideControl/turtle, mantendo o atacante A por cima. No rig,
a pelve de A termina em X +0,312 m (HM200) ou −0,341 m (HM201), contra B
aproximadamente X zero. A cabeça de A está em Y 0,471 m contra 0,143 m de B,
em ambos. A inversão das chaves não representa uma reversão de topo/base.

Em `common_f.mpc`, HR200_00 e HR201_00 também terminam em M10/M10 no frame 89,
com os mesmos pares invertidos. A rota HR201 → cem-quilos estava incorreta.
HT200_00 termina em M05/M05 (front headlock), chaves 1200/1201, frame 76.
Os três variantes HT000_00/01/02 começam no mesmo lado; trocar o variante não
produz um idle esquerdo.

## Correção e adaptação

`TurtleSide` persiste o lado independentemente do yaw. RS para a esquerda
seleciona o par nativo HM201; para a direita, HM200. Na ausência de direção
explícita permanecem as escolhas curadas minor/major existentes. O lado segue
no idle de turtle, na ida para headlock e nos retornos por RS ou L3.

A biblioteca `turtle_mirrored.res` contém reflexos anatômicos derivados de seis
pares originais: HT000, HT200, HT201, HT203, HR000 e HR201. O conversor amostra
as poses a 60 Hz, troca ossos L/R e reflete a deformação relativa ao repouso em X:
`T'_i = S × T_j × Rest_j⁻¹ × S × Rest_i`, antes de converter para poses locais.
Os eixos de repouso do modelo não são simétricos: refletir diretamente a base
do osso poderia torcer membros/cabeça em 180 graus. A correção preserva o
repouso e a deformação da pele. As bases permanecem com determinante
positivo. Não há scale negativo em nós, inversão de câmera ou troca A/B.
Esses recursos são adaptações explícitas de animações originais, não variantes
nativas que tenham sido encontradas no jogo.

O retorno L3 de front headlock usa HT200 ao contrário e volta a turtle;
RS usa HR201 e também volta a turtle, conforme o destino estático original.
A escolha de L3 é uma adaptação de navegação do protótipo.

Os canais de posição fixos devem ser restaurados ao trocar de clip: os
espelhados têm posições explícitas em todos os ossos; os originais podem omitir
canais constantes. `FighterRig.pose_clip_at` agora limpa poses antes de amostrar,
impedindo que uma posição espelhada residual contamine o clip nativo seguinte.

Reprodução: `python3 -m tools.export_turtle_side_assets`. JSON adjacente contém
hashes do GLB, MPC, leaves originais e biblioteca derivada. A cadeia dos eventos
pode ser conferida com `analysis/motion_assets/motion_end_positions.py`.

## Regressão e limite

`godot/tests/run_turtle_side_tests.gd`: 1578 verificações. Compara geometria dos
reflexos no início/meio/fim, determinantes, reversão dupla de todos os ossos e de vértices de meshes reais deformados,
incluindo o mesh ocular; preservação de eixos de repouso,
trajetórias nativas esquerda/direita, rotas L3/RS e arena real nos dois lados.
Após cada retorno são amostrados mais 200 frames, evitando que o blend inicial
esconda um retorno tardio ao lado canônico. Rejeição por falta de stamina ou
clip indisponível não confirma uma mudança de lado.

A aparência e o contato de mãos/joelhos nos reflexos permanecem para validação
visual humana. O histórico de lado é específico às rotas turtle/headlock deste
protótipo; não reproduz todas as variantes de posição do original.
