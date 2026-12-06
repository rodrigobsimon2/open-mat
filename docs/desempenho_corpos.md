# Desempenho (60 FPS) e corpos que não se atravessam (27/11/2026)

Pedido do operador: o jogo tinha perdas de quadro e engasgos, e os lutadores às
vezes se atravessavam.

## Medição

Em modo headless com `--fixed-fps 60`, foram 2.400 quadros de luta entre IA e IA,
com a física de cada seção instrumentada temporariamente.

| | Antes | Depois |
| --- | --- | --- |
| Física da arena (média) | 3,15 ms | 1,41 ms |
| Pior quadro | 198 ms | 18 ms |
| Quadros acima de 6 ms | centenas | ~26 (troca de clipe) |

A placa de vídeo do operador não foi medida aqui (o render no WSL é llvmpipe).

## Causas e correções

- **Mistura de pose** (`FighterPoseBlend`): relia e regravava a pose global dos ~170
  ossos a cada quadro, e cada gravação invalida os filhos (7–11 ms nas misturas).
  Agora mistura só os 24 ossos que algum clipe anima, de pai para filho
  (`FighterRig.keyed_bones`). Os outros seguem os pais.
- **Sensores por osso:** cada rig criava 16 `BoneAttachment3D` + `Area3D` que
  ninguém consultava. Toda mudança de pose ia ao servidor de física, inclusive
  nos 6 corners e no juiz. O contato com o piso e a parede já usava os dados das
  esferas, que continuam como dados em espaço de osso.
- **Leituras de disco no meio da luta:**
  - o catálogo de 700 KB (`StaminaErosion`) era lido na primeira transição; agora é
    lido no `_ready` da arena;
  - os sons das reações da torcida eram carregados a cada reação; agora ficam em
    cache.
- O alinhamento na troca de clipe (~5 ms) continua: é a amostragem do primeiro
  quadro do clipe novo.

## Corpos (`FighterSeparation`)

- Usa o casco **`detailed_42`** do YCX original (42 esferas por lutador em
  `colliders.json`; as 16 principais continuam no piso e na parede).
- **Em pé** (`NEUTRAL` sem transição, ou na cerimônia): todas contra todas, sem
  tolerância. Os dois são afastados no plano, metade cada um.
- **Engajados:** só o núcleo (tronco, pescoço e cabeça) contra o núcleo, além de
  3 cm. Assim as pegadas e as pernas entrelaçadas dos clipes originais continuam
  intactas. Sobreposições quase verticais (um corpo sobre o outro) ficam com o
  clipe pareado.
- **Reinício** (menu e intervalo): os lutadores passam direto para a posição de
  pé. A mistura de 0,3 s a partir de uma pose no chão arrastava um corpo através
  do outro.
- **Resultado:** em pé, os dois chegavam a ficar com a raiz a 10 cm um do outro;
  agora isso não ocorre mais em 2 min de luta. Engajado, o pior núcleo contra
  núcleo é ~6 cm em clipes espelhados.
- Testes: `godot/tests/run_body_tests.gd`.

## Segunda rodada (27/11/2026): membros, juiz e REA

O operador relatou que os lutadores ainda se atravessavam e que o juiz passava
através deles.

**Medição** ("centro do membro além da metade do raio do núcleo do outro"):

| Momento | Antes | Depois |
| --- | --- | --- |
| Transições | 12,6% dos quadros | 2,0% |
| Parados | 1,7% | 0,3% |
| Misturas | 5,6% | 4,0% (sobras quase verticais, deixadas para o clipe) |

**Corpos engajados:** núcleo contra núcleo continua com 3 cm de tolerância. Além
disso, o centro de qualquer esfera de membro do casco `detailed_42` não pode passar
da metade do raio do tronco, pescoço ou cabeça do outro (`LIMB_DEPTH_SHARE`). Mão
na nuca e canela no peito continuam como contato; antebraço dentro da cabeça, não.

**REA do juiz** (recortes `ycx_loader_probe`, `ev_eec63b47…`, e `referee_path_probe`,
`ev_3c7054bd…`):

- `0x82bd0370` carrega `sys/col` e os `0.ycx`, `1.ycx` e `a–e.ycx` num objeto de
  recursos (`+0x280`; YCX em `+0x3ac..+0x3c4`). Os consumidores não foram isolados:
  os offsets são genéricos demais.
- O juiz original não tem desvio de caminho explícito nas funções lidas. Ele escolhe
  candidatos em volta dos lutadores (`0x82e808c0`) e os filtra com dois testes de
  sinal: `0x82cbbcd8` (produto escalar < 0) e `0x82e80770` (área orientada > 0).
- Leitura (os operandos ficam em registradores VMX): os testes mantêm o juiz do seu
  lado do eixo dos lutadores, então ele circula em vez de cruzar.
- `0x82cbeee0` monta o posicionamento do anúncio: 150 cm e 100 cm do vencedor,
  conforme o tipo em `juiz+0x76a8`.

**Juiz no protótipo:**

- **Escolha do ponto:** candidato do outro lado do eixo custa +50
  (`RefereePositioning.crosses_axis`).
- **Caminho:** desvia de pelve e cabeça dos dois lutadores com 0,75 m de folga
  (`RefereePositioning.steer`).
- **Contato:** o casco do juiz é empurrado para fora do casco de cada lutador,
  inclusive sobre quem está no chão (`FighterSeparation.deepest_any`); só o juiz se
  move. Não vale durante o gesto de interrupção e o anúncio, em que tocar é o
  gesto. Sobreposição máxima medida em 2,5 min: 3 mm.

**Calça do juiz:**

- O corpo do lutador não tem malha na parte de cima da coxa: ali só existe o short.
- Então o short vira a parte de cima da calça: cada vértice preso à coxa é puxado
  até o raio real da coxa (medido em 10 faixas no corpo) mais o tecido.
- O tecido afina de 3 cm no quadril para 2,2 cm no joelho e 2 cm na canela.
- Testes: `run_body_tests` (12).

## Terceira rodada (27/11/2026): bermudas, transições e juiz parado

- **Bermudas:** o operador viu que o que atravessava eram as bermudas largas dos
  lutadores (no original, o short é tecido Havok: `trunks_col_0.hkx`).
  - `RefereeOutfit.fit_trunks` ajusta as pernas do short ao raio máximo medido da
    coxa, com folga de 4,5 cm no quadril e 4 cm no joelho e recuo máximo de 4 cm.
    Mantém a cor de cada corner.
  - O resultado lembra um short de grappling sem kimono.
- **Transições** (UX):
  - mistura em espaço de mundo de 0,45 s (era 0,30 s);
  - clipes pareados a 85% da velocidade (`TRANSITION_TIME_SCALE`).
  - A mistura ainda estica os membros enquanto dura. Restaurar o comprimento do
    osso causou saltos (clipes animam posições locais), então ficou como estava.
- **Juiz:** só sai do lugar quando o ponto atual deixa de servir. Precisa de cada
  corpo a pelo menos 1,0 m e do meio da luta a no máximo 3,6 m, sem tapar a
  câmera. Ele reavalia a cada 1 s (antes ia ao candidato mais próximo a cada
  0,5 s).

## Quarta rodada (27/11/2026 — revertida em 28/11/2026): heurística de 42 esferas

Tentativa heurística expandindo `FighterSeparation.CORE_BONES` (12 esferas), `PASSES = 4`,
frações de raio membro-núcleo/membro-membro e `FighterPoseBlend.translate`. Na validação
humana, o custo de 15 avaliações de casco × 42 esferas + 7.056 testes por quadro causou
travamentos severos e afastou os lutadores nos clipes pareados ("quase não se encostam,
ficam distantes"). Tudo o que foi feito de forma heurística para atravessamentos
(`detailed_42` em `FighterSeparation`, `RefereeOutfit.fit_trunks` nos lutadores,
`FighterPoseBlend.translate`, `TRANSITION_BLEND_SEC = 0.45` e
`TRANSITION_TIME_SCALE = 0.85`) foi **integralmente removido**.

## Quinta rodada (28/11/2026): mecanismo real do jogo original via REA

Três sondas REA/Ghidra 12.1.3 (`PowerPC:BE:64:Xenon` sobre `extracted/default.xex`)
isolaram como o executável original trata colisão entre corpos e vínculo em animações
pareadas:

- `analysis/motion_assets/body_link_collision_probe`: carrier SHA-256
  `9e43fb0ed5122d7716843f29e5a266cb5557e3b44205709e82c0ca1d1873df42`, evidência
  `ev_4e0bbb3c575f463d4a7f7bbdb1d295eb9b3ffd472ef6055c747afa6de61055d4`.
- `analysis/motion_assets/body_collision_tick_probe`: carrier SHA-256
  `8602620e16f58857bbd7368c41ac7ac36fdcf896d4eb40cc099d14885dd38cc7`, evidência
  `ev_1f8765c99870bf036b562ebe69e0c132e7389b840a05fa940f52b13efe2c6bfb`.
- `analysis/motion_assets/body_cylinder_helpers_probe`: carrier SHA-256
  `b00dd3a5ccdb76336c7aed096a6d6d86d60a4f46c5250f975d608fd59b24938d`, evidência
  `ev_eff1756cf3a44fa8f353b32635d1655f8cd8c6d8413e146a4e1e7a23e91cbb85`.

### Observações estáticas no executável

1. **Desligamento da colisão em golpes pareados (`0x82ba8618` → `0x82754e60` e `0x82ba15d0`):**
   - Ao iniciar uma ação, `0x82ba8618` consulta a contagem de participantes em
     `vtable+0x18(anim_db, clip_id, sub_id)`.
   - Quando `count == 1` (ação individual / em pé solto), chama
     `0x82754e60(lutador->0xbf4, 1, ...)`, gravando `modelo+0xd4 = 1` (colisão ativa).
   - Quando `count >= 2` (qualquer animação pareada de clinch, queda, chão ou
     finalização), chama `0x82754e60(alvo->0xbf4, 0, ...)` e
     `0x82754e60(iniciador->0xbf4, 0, ...)`, gravando `modelo+0xd4 = 0` nos dois
     lutadores, ativa o vínculo em `0x82ba15d0` (`lutador+0x6c38 = 1`,
     `lutador+0x3dc8 = parceiro`, mesmo grupo `lutador+0x6c6c`) e carrega a janela de
     convergência `lutador+0x6c40 = 16.0f` (`0x41800000`, **16 quadros a 60 Hz =
     0,2667 s**). `0x82c64bf0` trava o relógio da animação do alvo ao iniciador em
     velocidade `1,0×`.
2. **Papel real dos YCX (`0x82d6b688`):**
   - `1.ycx` (`param_2+0x3b0`, 42 esferas) alimenta `lutador+0x722c` (`0x82d51758`) para
     detecção de impacto de golpes, e `0.ycx` (`param_2+0x3ac`, 16 esferas) alimenta
     `lutador+0x7228` para contato de ambiente. O jogo original **nunca** executa
     colisão 42×42 entre esferas para afastar os corpos.
3. **Cilindro único 2D no plano e janela de 16 quadros (`0x82d6bc68`):**
   - Nos quadros vinculados, `0x82d6bc68` (linhas 269–281 e 588–649) reduz
     `lutador+0x6c40` de `16.0` até `0.0`, fechando `1 / quadros_restantes` da diferença
     de posição/rotação até travar as duas raízes no sistema canônico compartilhado.
   - Na separação entre personagens (`0x82d6bc68`, linhas 763–872), pares vinculados com
     `lutador+0x6c38 != 0` e mesmo `lutador+0x6c6c` são **ignorados** (linha 798).
   - Para personagens não vinculados entre si (lutadores em pé soltos ou juiz × lutador),
     `0x82d6bc68` resolve **um único cilindro horizontal 2D** entre os centros
     `0x82d68ef0` (raiz/pelve), com raio `vtable+0x1c8` (`0x82d691a8`, padrão em pé
     `DAT_8333aa0c = 40,0 cm` = `0,40 m`), corte vertical `100,0 cm` (`1,0 m`, linha 850)
     e partilha por prioridade `0x82d671b0`: `0,5` para prioridade igual (lutador ×
     lutador) e `1,0` para prioridade menor (juiz × lutador, movendo apenas o juiz).

### Implementação em Godot e limitações

- `FighterSeparation` foi reescrito apenas com o cilindro 2D original (`BODY_RADIUS_M =
  0,40 m`, `VERTICAL_LIMIT_M = 1,00 m`, partilha `0,5` quando desvinculados, `0,0`
  quando engajados em animação pareada, e partilha `1,0` para o juiz em
  `FighterSeparation.push_referee`).
- `GrapplingArena` usa `TRANSITION_BLEND_SEC = 16.0 / 60.0` (`0,2667 s`) e velocidade
  `1,0×` nos clipes pareados, sem `fit_trunks` nos lutadores.
- **Limitação documentada:** no original, os shorts dos lutadores usam simulação de
  tecido Havok (`trunks_col_0.hkx`), ainda não reproduzida no Godot, e `0x82ba0b60` →
  `0x82b9d410` → `0x827566d8` aplica IK analítico de 2 ossos nos 4 membros quando há alvo
  ativo em `lutador+0x3f74` (eventos de contato ainda não decodificados).
- Testes: `godot/tests/run_body_tests.gd` e `godot/tests/run_presentation_tests.gd`.

## Sexta rodada (29/11/2026): medição com a malha real e ossos de torção

O operador: os corpos se atravessam "nas posições mesmo, nas finalizações".

**Medição** (cápsulas por segmento, com o raio tirado da malha de cada lutador:
60º percentil da distância dos vértices ao osso; 31 estados da arena, pose
parada de cada um; soma das sobreposições acima de 2 cm):

| Caso | Média por estado |
| --- | --- |
| Clipe original cru, corpo original 001 | 49,8 cm |
| Pose da arena, raios do corpo 001 | 49,5 cm |
| Pose da arena, corpos vestidos da arena | 45,0 cm |

- **Observado:** a arena não sobrepõe os corpos mais do que os clipes originais
  crus. O alinhamento do par não é a causa. Quatro estados ficam piores que o
  clipe cru (`SUBMIT_CHOKENORTHSOUTH`, `GROUND_BACKSIDECTRL`,
  `SUBMIT_ARMBAR_GUARD`, `SUBMIT_KIMURA_GUARD`), em 2 a 4 cm.
- **Limite da medição:** cápsulas redondas exageram o tronco e não veem mãos,
  pés nem cabeça. O número serve para comparar casos, não como valor absoluto.
  Só mede a pose parada, não as transições.

**Causa encontrada na malha:** os ossos de torção nunca eram animados. Os clipes
só têm chaves para 24 ossos; `Bip ? UpArmTwis`, `ForeTwist`, `ThighTwis`,
`CalfTwist` e `NeckTwist` ficavam em repouso. Eles carregam metade da pele dos
membros (peso de pele somado: `ForeTwist` 165 contra `Forearm` 139; `CalfTwist`
185 contra `Calf` 170). Toda a rotação do membro ficava concentrada no ombro e
no punho.

**Aplicado:** `TwistBones` (`godot/arena/twist_bones.gd`), chamado no fim de
`FighterRig.advance_pose`. Metade do giro de cada membro vai para o osso de
torção, sem mover no mundo nenhum osso com chave (testado: mão e antebraço ficam
onde o clipe põe, mesmo com a pose parada por vários quadros).

**Inferência:** a regra de metade do giro é a dos elos de torção do Biped. O
código do original que move esses ossos auxiliares não foi decodificado.

**Lacunas:**
- os dedos também nunca se movem (mãos sempre abertas). Os clipes trazem o
  evento YATR 52 com `a` = 0 ou 1, um segundo valor e um tempo: candidato a
  "pose da mão por lado", ainda não decodificado;
- os ossos `*_fat_*` (gordura/músculo) e `Knee*` continuam em repouso;
- transições entre posições não foram medidas.

## Sétima rodada (29/11/2026): poses de mão do original

**Observado no código** (recorte `analysis/motion_assets/hand_pose_probe`, carrier
`04d4c7fc…`; despachante de eventos `0x82c2d700` no recorte
`pending_action_owner_probe`):
- o evento YATR 52 chama `0x82c1f6a8`, que guarda por mão o número da pose
  (`b`) e o tempo de mistura (`c`); `a` = 0 ou 1 escolhe a mão, invertida quando
  o clipe está espelhado (`+0x4c`); `a` = 2 é o rosto (ids 302–313);
- ao começar um clipe, `0x82c24420` limpa as duas mãos antes de ler os eventos.

**Observado nos dados:**
- `static_x.mpc` `sys/anim` é um PAC com 248 clipes `YANM`: `l_hand001…035` e
  `100…103`, os mesmos para `r_hand`, e 170 `face_NNN`. Cada pose de mão tem
  chaves para os 15 ossos de dedo daquela mão;
- 826 eventos 52 nos clipes do lutador; as poses usadas são 1, 2, 4, 5, 8, 9,
  10, 20, 21, 23, 25, 28 e 33;
- no `JA408` do juiz, a pose 25 entra com `a` = 1 no quadro 25 e sai no 192,
  enquanto a mão esquerda está estendida: `a` = 1 é a mão esquerda, e a pose 25
  é a pegada. Isso também confirma que no original o juiz segura o pulso.

**Aplicado:** `tools/export_hand_poses.py` gera
`godot/assets/fighters/hand_poses.json` (39 poses por mão); `HandPoses`
(`godot/arena/hand_poses.gd`) lê o evento do clipe em curso e mistura os dedos
no tempo do evento, chamado no fim de `FighterRig.advance_pose`.

**Adaptação pedida pelo operador (29/11/2026, "é grappling e não striking; as
mãos estão sempre fechadas"):** a mão padrão do original é o punho de trocação,
pose 2 (dedos fechados 101°, nomeada por 878 eventos). O Open Mat mostra no
lugar a mão aberta relaxada, pose 1 (21°). As pegadas (20, 21, 25…) não mudam.

**Protótipo:** mistura linear; volta à mão de repouso em 0,15 s quando o clipe
não nomeia pose. `sys/fpat` ("finger pattern") só tem quatro registros de teste
e não é usado.

**Conferido:** teste no rig (armlock: mão esquerda na pose 21, direita na 2) e
captura no Windows do kimura, com a mão fechando no pulso do adversário.

**Lacunas:** as expressões de rosto (`face_NNN`, evento 52 com `a` = 2) não
estão ligadas; as poses animadas 100–103 só usam a primeira chave.

**Tabelas vistas e não abertas** (candidatas ao que ainda falta nas posições):
`sys/ikpt` e `sys/sikpt` (50 e 52 "pontos de IK" com hash de osso e
deslocamento), `sys/hkpenet` (76 registros por código de posição, nome sugere
penetração Havok), `sys/pcam_v2`/`pcam_v3` (câmeras por posição),
`sys/shdw`, `sys/shdlig`, `sys/chrslig` (sombras e luzes).

## Oitava rodada (29/11/2026): colisão por parte do corpo, como no original

**Observado no código** (recortes `ik_point_probe` `051fb717…`, `ik_point2_probe`
`8af31b7e…`, `penetration_probe` `22171b59…`; despachante `0x82c2d700`):

- cada lutador tem **27 corpos rígidos Havok** (`sys/ragd`, "HAVOK_Fighter":
  `Ragdoll_Bip`, pelve, três espinhas, pescoço, cabeça e, de cada lado,
  clavícula, braço, antebraço, pulso, mão, coxa, canela, tornozelo, pé e dedo),
  com cadeias motorizadas (`hkpPoweredChainMapper`);
- **eventos 253 e 254** dos clipes (477 e 312 ocorrências) chamam
  `0x82c1d560(parceiro + 0xbbfc, grupo, liga/desliga, grupo2)` →
  `0x82bf3a58`, que marca as partes do grupo; `0x82bf3910` aplica a marca no
  filtro de colisão de cada corpo e manda o mundo físico reavaliar
  (`0x8259a468`);
- tabela de grupos `0x83334158`: 1–26 são partes isoladas, 27 = pelve e
  espinhas, 28 e 29 = os dois braços, 30 e 31 = as duas pernas. A tabela
  `0x821502c0` troca os grupos de lado em clipe espelhado;
- `sys/hkpenet`: `0x82be2240` procura o registro pelo código da posição e pega
  um bloco de 20 bytes por índice.

**Observado nos dados:** 88 dos 100 clipes de posição parada não têm evento 253.
No mata-leão (`LE000_00_A`) há dez: espinhas contra o tronco do parceiro, uma
perna contra tronco e partes isoladas, e quatro partes de braço contra tudo.

**Inferência:** por padrão todas as partes dos dois corpos colidem fisicamente,
e os clipes só isentam os pares que precisam encostar. É isso que tira membros
de dentro do corpo do outro no original. `sys/hkpenet` seria a força dessa
correção por posição.

**Hipótese descartada no caminho:** que 253/254 fossem pegadas presas por IK.

**Aplicado, como aproximação cinemática:** `LimbDepenetration`
(`godot/arena/limb_depenetration.gd`). A cada quadro, cotovelo/joelho e
pulso/tornozelo de cada lutador são empurrados para fora das cápsulas do tronco
do outro (pelve–espinha, espinha–pescoço, pescoço–cabeça) e o membro é
resolvido de novo por IK de dois ossos, com entrada suave. As isenções vêm dos
eventos 253/254 do clipe em curso. O empurrão é desfeito antes do quadro
seguinte, para não acumular em pose parada.

**Calibração dos raios** (não lidos das formas Havok): nos 31 estados da arena,
com os raios escolhidos, 7 de 496 juntas se movem mais de 1 cm na pose
original; 15% maiores, 16 juntas; 18% menores, só o armlock da guarda (5,5 cm).
Ou seja, são os maiores raios que deixam as poses originais quase intactas.

**Finalizações "atravessando" e com "posição estranha" (operador, 29/11/2026:
triângulo, omoplata, mata-leão, gogoplata).** Três defeitos medidos, nenhum
deles no clipe original:

1. **Torção retirada duas vezes.** `TwistBones` deixava a pose já torcida no
   esqueleto. Na emenda de cada loop a mistura de poses partia dessa pose e a
   torção saía de novo: a coxa girava e o pé saltava 30 cm num quadro, voltando
   em uns 10 quadros (medido no mata-leão a cada 75 quadros e no triângulo a
   cada 90). Agora `TwistBones.restore()` devolve a rotação do clipe antes de
   amostrar, misturar ou capturar a pose (`FighterRig.advance_pose` e
   `snapshot_world_pose`). Depois: 1 cm por quadro no máximo.
2. **Par fora de sincronia.** Em 14 dos 26 pares com janela de loop só o papel
   A traz os eventos 0/1 (`LE000_00_A`: quadros 0 a 75 de 117; `LE000_00_B` não
   traz nada, mas tem a mesma pose em 0 e 75). O papel B repetia no fim do
   clipe e o par saía de fase depois do primeiro loop.
   `AnimationCycle.window_events` usa a janela do parceiro. **Inferência:** o
   original aplica a janela ao par; não foi lido no código.
3. **Segmentos cruzados.** As juntas quase nunca estão dentro do outro tronco
   (por isso o empurrão antigo aplicava 0 cm), mas segmentos inteiros se
   cruzam: na omoplata o antebraço preso passa pela canela do atacante (eixos a
   menos de 1 cm), na gogoplata o braço passa pela coxa (4 cm).
   `SegmentContact` (`godot/arena/segment_contact.gd`) empurra cada segmento de
   membro para fora dos segmentos do outro lutador (tronco e membros); dois
   membros cedem metade cada um. Raios de protótipo: coxa 7,5 cm, canela e
   braço 4,5 cm, antebraço 3,5 cm, com 20% de aperto permitido. Vale também
   nas transições e ignora as isenções dos eventos 253/254 (que continuam
   valendo para o empurrão de juntas).

| Medida (rotas reais, sem janela) | Antes | Depois |
| --- | --- | --- |
| Maior salto de junta no mata-leão segurado | 31 cm/quadro | 1 cm/quadro |
| Maior salto de junta no triângulo segurado | 30 cm/quadro | 1 cm/quadro |
| Sobreposição máxima no mata-leão segurado | 11 cm | 1 cm |
| Entrada da omoplata, quadros com mais de 7 cm | 85 de 190 | 40 de 190 |
| Entrada do triângulo, quadros com mais de 7 cm | 35 de 140 | 29 de 140 |

**Saltos depois da finalização e no lado espelhado (mesmo dia, depois):**

| Defeito medido | Causa | Correção |
| --- | --- | --- |
| Lado espelhado: salto de 84 cm na emenda do loop | A captura da pose pegava o marcador interno do espelhamento ao vivo | `LiveMirror.suspend/resume` em `FighterRig.snapshot_world_pose` |
| Vencedor empurrado 28 cm num quadro ao se levantar | Ele se levanta dentro do cilindro de colisão do outro e a separação resolvia tudo de uma vez | Passo máximo de 2 cm por quadro na separação do pós-luta (protótipo) |
| Pé do vencedor salta 28 cm no meio da mistura | A mistura de poses escolhia o caminho mais curto da rotação a cada quadro e trocava de lado quando o alvo cruzava 180° | `FighterPoseBlend` escolhe o lado uma vez e o mantém (`continuous`, `mix`) |

Maior deslocamento de junta por quadro no fim das finalizações: de 15–37 cm
para 6–12 cm (lado canônico e espelhado).

**Revisto depois do terceiro teste do operador (29/11/2026: mata-leão,
triângulos e cem quilos "ainda atravessam"; "não poupe GPU ou CPU").**

Medido na malha vestida dos lutadores da arena (pose de repouso):

| Parte | Tamanho real | O que o resolvedor usava |
| --- | --- | --- |
| Tronco na altura do quadril | 0,21 m de meia largura, 0,13–0,15 m de profundidade | cápsula de 0,11 m no eixo |
| Tronco no peito | 0,25 m de meia largura | cápsula de 0,12 m |
| Coxa | 0,109 m de raio perto do quadril, 0,079 perto do joelho | 0,075 m |
| Canela | 0,065 a 0,039 m | 0,045 m |
| Braço | 0,082 a 0,059 m | 0,045 m |
| Antebraço | 0,056 a 0,031 m | 0,035 m |

Com os tamanhos antigos o resolvedor não via o que o olho vê: no mata-leão as
coxas do atacante entravam no quadril do outro com sobreposição "zero".

**Aplicado:**
- `TrunkContact` (`godot/arena/trunk_contact.gd`): o tronco é uma fileira de 12
  esferas ajustada à malha (quadris, cintura, peito, ombros, pescoço e
  cabeça). Quando as duas fileiras se sobrepõem além de 20%, os dois troncos se
  afastam metade cada um (o que está deitado não é empurrado para dentro do
  tatame) e os braços e pernas são refeitos para que mãos e pés fiquem onde o
  clipe os pôs: as pegadas e os pés no tatame não escorregam;
- `SegmentContact`: os membros desviam dessas esferas e têm o raio medido,
  afinando do começo ao fim de cada segmento;
- `LimbDepenetration.restore` desfaz as rotações na ordem inversa (com o tronco
  e o membro girando o mesmo osso, a emenda do loop pegava uma pose meio
  restaurada: salto de 33 cm na mão, medido e coberto por teste).

| Posição segurada | Sobreposição dos troncos antes | Depois | Mãos e pés fora do lugar do clipe |
| --- | --- | --- | --- |
| Estrangulamento norte-sul | 10,3 cm | 4,4 cm | até 5,5 cm |
| Katagatame da montada | 9,3 cm | 4,1 cm | até 3,4 cm |
| Kimura da meia-guarda | 8,4 cm | 4,3 cm | até 2,9 cm |
| Kimura do cem quilos | 8,2 cm | 4,0 cm | até 1,9 cm |

Varredura depois da mudança: 31 posições × 2 lados com no máximo 2,6 cm por
quadro; 476 rotas sem salto novo.

**Protótipo, não o original:** o original desliga a colisão de corpo em ações
em par (parágrafo seguinte). Isto vai além dele a pedido do operador.

**Tronco contra tronco: decisão anterior (substituída pelo parágrafo acima).** Medido nas entradas: o que
resta é o quadril do atacante dentro do peito do outro (omoplata: 15 cm por
26 quadros; coxa contra peito 14 cm por 29 quadros, consequência do mesmo
quadril). Separar isso exige deslocar um lutador inteiro ou dobrar a coluna, e
as pegadas saem do lugar. O original não separa: durante ações em par ele
desliga a colisão de corpo dos dois lutadores (`0x82ba8618` →
`0x82754e60(modelo, 0)`, já documentado em `FighterSeparation`). O protótipo
fica igual ao original nesse ponto.

**Varredura de fluidez (29/11/2026, por script, sem janela):**
- 476 rotas (todas as posições seguradas, os dois papéis, ações do azul e do
  vermelho), no lado canônico e no espelhado: os únicos quadros acima de
  20 cm por junta estão nos arremessos, e existem iguais no clipe original cru
  (`12101_00`, `11601_00`, `63102_00`: 20 a 27 cm por quadro durante vários
  quadros seguidos);
- 31 posições seguradas × 2 lados, 420 quadros cada: no máximo 2,4 cm por
  quadro e os dois papéis sempre no mesmo instante do clipe;
- juiz em 32 s de movimentação em pé: 1 início de caminhada, 2,9 m andados,
  70° girados, nunca a menos de 1,6 m de um lutador.

**Lacuna:** o resultado em movimento precisa do olho do operador.

**Limites:**
- tronco contra tronco não é tratado (membro contra membro passou a ser, com
  `SegmentContact`);
- não se sabe qual grupo de braço é o esquerdo: uma isenção de braço (ou de
  perna) isenta os dois;
- as formas e os motores do ragdoll original não foram lidos; `sys/hkpenet`
  não é usado; `sys/ikpt` e `sys/sikpt` continuam sem consumidor identificado;
- não foi visto em movimento: o efeito aparece nas transições e misturas, que
  só o jogo rodando mostra.

**Outros eventos frequentes ainda sem significado decodificado:** 91 (1.549
ocorrências, `0x82c25c10`), 51 (718), 18 (676), 236 (614), 225 (563), 244 (382),
226 (308), 196 (233), 128 (231). Eventos 115–118 (`0x82c1f7f0`, `0x82c1f8a0`)
guardam um valor por lado numa tabela vizinha à das poses de mão.

## Nona rodada (29/11/2026): quedas de FPS medidas no Windows

Reclamação do operador depois de jogar: "ainda tem quedas de FPS, alguns lags e
travamentos".

**Medido** (Godot 4.7.2 no Windows do operador, Intel Iris Xe, 1920×1080, luta
com IA e caminhada, script de captura):

| Estado do projeto | Média | Pior quadro | Quadros acima de 20 ms |
| --- | --- | --- | --- |
| Sombra só de lutadores e juiz, MSAA 2×, espalhamento e brilho | 23,5 ms (43 fps) | 118,7 ms | 405 de 597 |
| Sem MSAA (FXAA), sem espalhamento, sem brilho, sombra com filtro baixo | 16,1 ms (62 fps, limite do vsync) | 75,5 ms | 33 de 559 |

**Custo de script** (headless, por quadro de física): arena inteira cerca de
2,0 ms; `TwistBones` 0,013 ms, `HandPoses` 0,03 ms, `LimbDepenetration`
0,07 ms, câmera 0,02 ms. O que pesa em script já existia: apoio no tatame e
separação (1,3 a 1,5 ms) e os corners (0,6 ms). A queda era de renderização.

**Aplicado:**
- `ShadowBudget`: plateia, corners e cenário não entram no mapa de sombra
  (antes a luz principal redesenhava todos; agora 48 malhas: lutadores e juiz);
- `project.godot`: FXAA no lugar do MSAA, filtro de sombra suave baixo;
- sem espalhamento sob a pele e sem brilho (bloom). A luz com sombra, o tone
  mapping e a profundidade de campo das câmeras de apresentação ficaram.

A causa dos quadros lentos isolados que restavam está na subseção seguinte.

### Depois do segundo teste (29/11/2026, mesma máquina)

**Travada em toda troca de clipe.** `AnimationCycle.configure` escrevia
`loop_mode` no `Animation` a cada troca. Qualquer escrita num `Animation` faz o
`AnimationPlayer` refazer o cache de trilhas dos 744 clipes: 13 a 20 ms no
início e no fim de cada transição, que somados à renderização davam os quadros
de 35 a 50 ms. Agora só escreve quando o valor muda.

| Custo de script (headless, luta com IA, 2.400 quadros) | Antes | Depois |
| --- | --- | --- |
| Média por quadro | 6,88 ms | 2,69 ms |
| Quadros acima de 6 ms | 971 | 9 |
| Início de transição (gatilho + quadro) | cerca de 24 ms | cerca de 3,5 ms |

**Onde a GPU gasta** (tempo de GPU medido pelo próprio Godot, configurações
intercaladas na mesma execução para não sofrer com o aquecimento):

| Configuração | GPU por quadro |
| --- | --- |
| Base (Forward+) | 15,1 a 17,8 ms |
| Sem plateia, sem corners, sem HUD, sem sombra, sem FXAA | sem diferença mensurável |
| Cenário sem iluminação (materiais sem sombreamento) | 8,6 ms |
| Sem o cenário | 3,5 ms |
| 70% da resolução 3D | 10,9 ms |
| Renderizador Mobile, resolução cheia | 11,9 ms |
| Renderizador Mobile, 70% da resolução | 7,0 ms |

- **Observado:** o custo é o sombreamento iluminado de tela cheia do Forward+
  nessa GPU integrada, não a contagem de objetos.
- **Aplicado:** renderizador **Mobile** (`project.godot`). As capturas lado a
  lado das mesmas cenas não mostram diferença visível. Luz principal sem
  tamanho (sem busca de penumbra), luzes pontuais de 12 para 6.
- **Cadência:** o monitor do operador é de 120 Hz. Com quadros de 14 ms cada
  atraso esperava um terceiro refresh (quadro de 25 ms). `RenderBudget`
  (`godot/arena/render_budget.gd`) limita a taxa ao refresh dividido por um
  inteiro (60 fps em 120 Hz) e baixa a resolução 3D em passos de 10% (piso de
  60%) quando o desenho não cabe no intervalo; sobe de novo quando cabe.
  Política de protótipo.

**Travada no meio das transições (causa isolada depois).** `FightSfx` carregava
cada som do disco na primeira vez que ele tocava. Medido no Windows, a mesma
rota tocada duas vezes, pior quadro de cada trecho:

| Trecho | Primeira vez | Segunda vez | Com os sons pré-carregados |
| --- | --- | --- | --- |
| Em pé → clinch | 39 ms | 18 ms | 19 ms |
| Cinturada → queda | 57 ms | 32 ms | 18 ms |
| Montada → transição | 29 ms | 17 ms | 18 ms |
| Cem quilos → finalização | 33 ms | 17 ms | 17 ms |
| Guarda aberta → passagem | 39 ms | 31 ms | 17 ms |

Agora os 75 sons do catálogo são pedidos em segundo plano quando a arena abre
(`FightSfx._request_all`, `ResourceLoader.load_threaded_request`).

**Posição espelhada: fim do "assar" na hora.** Com a posição do lado
espelhado, `MirrorBaker` gerava uma cópia espelhada do clipe no primeiro uso:
203 ms para um clipe de 2,4 s (os dois papéis), com 189 clipes de rota nessa
situação (317 s de animação por papel); a pré-geração fazia um papel por
quadro, ou seja, vários quadros seguidos de ~100 ms. Agora `mirror/<clipe>` é o
próprio clipe canônico registrado com esse nome (`MirrorBaker.alias_all`, na
carga da arena) e `LiveMirror` (`godot/arena/live_mirror.gd`) espelha a pose
amostrada a cada quadro, só nos ossos com chave. A pose ao vivo difere da
assada em menos de 5 mm (teste). `MirrorPrebake` saiu; `MirrorBaker.bake` ficou
para a biblioteca offline e como referência nos testes.

**AnimationPlayer parado.** Avançar um `AnimationPlayer` cujo clipe já terminou
custa 1,3 a 1,8 ms por lutador a cada quadro. Depois de uma finalização os
cornermen e os lutadores ficam nesse estado: o script passava de 17 ms por
quadro. `AnimationCycle.advance` agora não avança um player parado.

| Fase depois da finalização (script por quadro, headless) | Antes | Depois |
| --- | --- | --- |
| Separação | 12,4 ms | 3,1 ms |
| Comemoração | 21,2 ms | 2,4 ms |
| Replay | 19,2 ms | 1,8 ms |

**Lacunas:** as medições no Windows variam muito entre execuções (o notebook
esquenta: 14 ms viram 22 ms); o espelhamento ao vivo foi conferido em capturas
paradas (montada e meia-guarda) e pelos testes, não em movimento.

### Aperto do contato depois do terceiro teste (29/11/2026)

Operador: mata-leão, triângulos e side control "ainda atravessam". Medida nova
(scratch `cap_depth.gd`): sobreposição real, sem tolerância, entre as cápsulas
ajustadas à malha dos dois lutadores, na pose mostrada, pior quadro de cada uma
das 30 posições seguradas; soma dos pares acima de 3 cm.

| Configuração | Soma nas 30 posições | Maior passo de junta nas posições seguradas |
| --- | --- | --- |
| Aperto 0,8, uma passada (antes) | cerca de 746 cm | 2,6 cm/quadro |
| Aperto 0,92, três passadas | cerca de 500 cm | 6,3 cm/quadro |
| Aperto 0,92, duas passadas | 509 cm | 6,3 cm/quadro |
| Aperto 0,92, uma passada | 520 cm | 5,1 cm/quadro |
| **Aperto 0,9, uma passada (aplicado)** | 533 cm | 5,0 cm/quadro |
| Aperto 0,92, três passadas, empurrão até 18 cm | sem ganho (triângulo piora de 13 para 30 cm) | não medido |

- Mata-leão: 27 para 16 cm; triângulo: 17 para 13 cm; montada: 46 para 28 cm; side
  control: 0 cm nos dois casos (o que o operador vê ali não aparece nesta
  medida: pode ser mão/pé, que não têm cápsula, ou as transições).
- **O que sobra** são coxas e braços presos junto à raiz (quadril, ombro) do
  outro corpo: montada pelas costas 62 cm (era 94), armlock da guarda 56 cm
  (igual a antes). A raiz do
  membro não se move e o empurrão do joelho/cotovelo é limitado a 12 cm.
- **Observado no original:** ele desliga a colisão entre os corpos nas ações em
  par (`0x82ba8618`), então esses clipes já se sobrepõem lá. **Lacuna:** não
  comparei quadro a quadro com o vídeo do disco.
- **Limite:** medida por cápsulas, não pela malha; mãos, pés e cabeça contra
  membros ficam de fora. Validação visual do operador pendente.
- Sweep das 476 rotas depois da mudança: 29 marcadas acima de 20 cm/quadro
  (eram 38); as maiores são o corte para a cena em pé no fim da luta (de
  propósito) e os arremessos do original.
- **Começo das coxas na separação dos troncos** (`TrunkContact.with_limb_roots`):
  o terço da coxa junto ao quadril não sai do outro corpo girando o joelho,
  só movendo os troncos. Soma nas 30 posições: 533 para 485 cm; montada pelas
  costas 62 para 50 cm; armlock da guarda igual (56 cm). Maior passo de junta
  nas posições seguradas: 4,5 cm/quadro.

## Décima rodada (30/11/2026): isenção de colisão por membro

Operador: "muita posição atravessando ainda e escorregando".

**Observado no XEX:** a tabela `0x83334158` lista as partes de cada grupo dos
eventos 253/254 (registros de 6 palavras terminados em −1): 27 = {1,10,11,12}
(tronco), 28 = {2,4,23,6,8} e 29 = {3,5,24,7,9} (braços), 30 =
{15,17,19,25,21} e 31 = {16,18,20,26,22} (pernas), 1–26 uma parte cada. A
tabela de espelho `0x821502c0` troca 28↔29, 30↔31, 7–11↔12–16 e 17–21↔22–26.

**Inferência:** `sys/ragd` lista todo par esquerdo antes do direito, então o
primeiro grupo de cada par é o membro esquerdo.

**Aplicado:** `LimbDepenetration.exempt_mask` isenta só o membro nomeado
(trocado em clipes `mirror/`). Antes, a isenção de um braço liberava os dois,
e o outro braço atravessava o tronco do adversário.

Configurações de renderização não foram mexidas: as últimas medições na Iris
Xe do operador (Mobile, MSAA 2×) estão no limite do orçamento de GPU.

## Décima primeira rodada (30/11/2026): pegadas presas como no original

Operador: "quando estão entrelaçados sempre atravessa alguma coisa ou
escorrega".

**Observado no XEX** (recorte `limb_ik_probe`, `ev_7ae011a3…`; despachante
`0x82c2d700`):
- eventos de clipe **225** e **250** `{a = membro, b = ponto próprio, c = ponto
  alvo}` chamam `0x82d81370(…, lutador, parceiro, membro, liga = 1, {b, c})`;
  **226** e **251** chamam com `liga = 0`. O 250 usa o próprio corpo como alvo;
- `0x82d81370` guarda por membro (0 a 4, 0xb0 bytes em `+0xd30`) o alvo, o
  índice do parceiro e a mistura de **15 quadros** (`DAT_8333ab78`);
- em clipe espelhado troca o membro (0↔1, 2↔3) e o último dígito dos IDs
  (`0x82e16eb0`: 0↔1).

**Observado nos dados:** `static_x sys/cost` tem 175 pontos (registros de 64
bytes: hash do osso do ragdoll, ID, deslocamento em cm, quatérnio, escala):
mãos 0–61, antebraços 130–231, braços 210–291, pés 300–391, pernas 340–531,
tronco 600–741, cabeça e pescoço 802–931. `sys/ikpt`/`sikpt` repetem parte
deles. 2.984 eventos 225 nos clipes de clinch, chão e finalização
(`analysis/grappling_tables/ikpt/`).

**Medido no rig:** com o deslocamento lido como (x, −y, −z) no osso `Bip` (a
mesma troca de base `diag(1,−1,−1)` do `CafPhysique`), o ponto próprio fica a
2–9 cm do alvo nas posições paradas (mata-leão, armlock da guarda, clinch,
norte-sul); nenhuma outra ordem de eixos chega perto nos 69 eventos. As
folgas restantes, de até ~25 cm nas transições, são a diferença entre o corpo
do clipe e o do lutador, que o IK do original corrige.

**Aplicado:**
- `tools/export_grip_points.py` → `godot/assets/fighters/grip_points.json`;
- `GripPoints` lê os eventos do clipe em curso (espelho incluído) e
  `LimbDepenetration.hold_grips` leva o ponto do membro ao ponto do parceiro
  por IK de dois ossos, com entrada e saída de 15 quadros, depois do
  empurrão (a pegada ganha). Duas passadas por quadro para mão sobre mão.
  Folga acima de 30 cm é ignorada (o clipe não alcança nesse corpo);
- cápsulas proporcionais ao corpo: `CafPhysique.contact_scales` (escala Y/Z do
  slot de `0x827eb6a8` × escala de altura `0x827e85b8`, relativa ao corpo
  padrão 50/50 de 185 cm) multiplica os raios dos membros e do tronco. A
  variação pela grade de físico é de ±5 a 12 % por osso; a altura soma até
  ±13 %.

**Testes:** `run_grip_tests.gd` (pontos, espelho, mistura e, em seis posições,
o ponto da mão a menos de 4 cm do alvo); `run_body_tests.gd` (escalas).
Custo medido: contato inteiro 0,55–0,64 ms por quadro, as pegadas ~0,07 ms.

### As quatro lacunas da pegada (30/11/2026)

Recortes `grip_ik_probe` (`ev_0eb3d196…`), `grip_solver_probe`
(`ev_d2473f71…`) e `grip_solver2_probe` (`ev_fdf876a8…`).

1. **Dosagem:** `0x82d7dea8` liga o IK com peso `lerp(0, 1, t)` em 15 quadros
   (`DAT_8333ab78/7c/80` = 15, 0, 1, copiados para `+0x6778…`), vezes o peso
   fixo da cadeia (`0x82e16fb8`). A soltura (`0x82d76a68`) usa os mesmos 15
   quadros. É o que o protótipo faz (mistura linear de 15 quadros na entrada e
   na saída).
2. **Distância:** nenhum limite no caminho evento → slot → solucionador
   (`0x82d81370`, `0x82d7dea8`, `0x82e16f48`). O corte de 30 cm do protótipo
   era invenção e saiu: agora só o comprimento do membro limita o alcance
   (`bend()` estica o membro rumo a um alvo fora do alcance). Fica uma trava
   de 1,5 m contra ponto quebrado.
3. **Membro 4:** o código aceita membros 0–4, mas nenhum evento 225/250 dos
   clipes usa `a = 4` (só 0–3 e dois valores inválidos, 29 e 391). Não há o
   que tratar.
4. **Rotação da mão:** `0x82e18120` devolve o registro do ponto (64 bytes, com
   o quatérnio em `+0x20`) já transformado; os solucionadores são três objetos
   de comportamento do Havok criados em `0x82e17998` (0x60/0x50/0x100 bytes), e
   o executável tem os campos `enforceEndPosition`/`enforceEndRotation`. Não
   consegui ligar esses campos às pegadas, então a rotação da mão **não** é
   aplicada (só a posição).

Também observado: quando o alvo está na perna do parceiro (partes 15–26),
`0x82d77d00` pode cancelar o IK conforme o estado das pernas dele; a regra
não foi decodificada e não está no protótipo.

### Isenção por par de grupos (30/11/2026)

O evento 253 é `{a = grupo, b = segundo grupo}` (`0x82c2d700` →
`0x82c1d560(parceiro + 0xbbfc, a, liga, b)`), com `b = 0` para "contra
tudo"; o 254 `{a}` restaura os pares desse `a`. Nos 137 eventos 253 dos clipes,
74 têm `b ≠ 0`. Exemplo, mata-leão `LE000_00_A`: `a = 4, 3, 2` contra
`b = 27` (tronco), `a = 31` contra `b = 5, 12, 27`, e `a = 17, 18, 22, 23`
contra tudo.

Antes o protótipo lia só o `a` e liberava o membro contra o corpo inteiro do
outro. Agora `ContactPairs` libera cada membro só contra as partes do par
(tronco ou o membro nomeado), e as cápsulas restantes continuam valendo.
Leitura mantida: `a` é grupo do parceiro de quem toca o clipe e `b` do próprio
dono; o par vale nos dois sentidos. As partes isoladas (1–26) contam pelo
membro a que pertencem; qual parte é qual osso dentro do membro não foi
decodificado.

**Não implementado:** a regra de `0x82d77d00` (pegada na perna do parceiro).
Ela percorre 17 objetos pelo método virtual `+0x120` e testa estados 1/3/4 num
vetor indexado pelo lado; não deu para dizer com segurança de quem é esse
estado, então ficou fora para não inventar.

## Décima segunda rodada (05/12/2026): o ragdoll do original, simulado

Operador: "muitas posições ainda geram atravessamento, no game original nada
disso acontece" e "não quero me aproximar do original, quero que seja o
original".

Recortes: `ragdoll_drive_probe` (carrier `71f048c6…`, `ev_cbb41293…`) e
`keyframe_controller_probe` (carrier `f0f695fd…`, `ev_feebe7d6…`).

**Observado no código e nos dados:**
- `0x82ca64b0`, por quadro: amostra o clipe, aplica o IK das pegadas, conduz o
  ragdoll (`0x82bf1100` → `0x82bedf60` → `0x82648fe8`) e `0x82bec6e0` copia a
  pose do ragdoll para todo osso mapeado, **sem peso de mistura**. O que se vê
  no original é o ragdoll, não o clipe.
- O ragdoll é dinâmico: `0x82be1e48` preenche os ganhos padrão do controlador
  de corpos rígidos do Havok (`hkaKeyFrameHierarchyUtility`: hierarquia 0,17,
  aceleração 1, velocidade 0,6, posição 0,05, máx. 1,4 m/s e 1,8 rad/s, snap
  0,1, máx. 0,3 / 0,3, distâncias 0,03 m / 0,1 rad).
- `0x82648fe8`, lido das instruções: conduz o centro de massa; `v = v·(1 −
  amortecimento)`; `v += ganhoAcel·(vClipe − vClipeAnterior)`; `v +=
  ganhoVel·(vClipe − v)`; `p = ganhoPos·(erro/dt − v)`, limitado; `s =
  ganhoSnap·(erroAnimado/dt − v)`, limitado a 0,3 e, além de
  `distMáx·ganhoSnap/dt`, caindo com 1/comprimento. O erro de rotação é
  `2·sen(θ/2)`. O alvo da posição mistura 17 % da pose levada pelo corpo real
  do pai (`0x82648c10`); o snap usa a pose animada pura.
- `sys/ragd` (Havok 2010.1): 27 corpos com 65 cápsulas/esferas, massa e
  inércia, 26 juntas com limites. `tools/export_ragdoll.py` →
  `godot/assets/fighters/ragdoll_bodies.json`. Eixos: vetor do corpo Havok
  `(x, y, z)` = `(x, z, −y)` no osso do Godot (conferido na pose de repouso).
- Tabela de corpos `0x83333f18` e de grupos `0x83334158`: grupo 27 = pelve e
  espinhas; **28/29 = pernas esquerda/direita; 30/31 = braços**; 1–6 tronco,
  pescoço, cabeça; 7–11 e 12–16 as partes dos braços; 17–21 e 22–26 as das
  pernas. **O protótipo tinha braços e pernas trocados** desde a décima
  rodada: quando o clipe liberava uma perna contra o tronco, liberávamos um
  braço.
- Alívio (`0x82be4080`, `sys/hkpenet` 7000/4000): soma, por grupo, a saída do
  controlador (`|snap|²/0,3²`, suavizada a 10 %); acima do limite por mais de 4
  quadros, mexe no filtro de colisão do grupo. Pelas contas, só erros da ordem
  de um metro chegam a 4000: na prática não dispara (inferência).

**Aplicado:**
- `RagdollBodies`: 27 `RigidBody3D` por lutador com as formas, massas e
  inércia do arquivo, conduzidos pela fórmula acima com os ganhos do original;
  o esqueleto mostra os corpos. Motor de física: Jolt (`project.godot`).
  Isenções 253/254 por parte do corpo (`ContactPairs.free_parts`).
- Removidos: `TrunkContact`, `SegmentContact` e os empurrões de
  `LimbDepenetration` (raios calibrados à mão). `LimbDepenetration` ficou só
  com o IK das pegadas.
- `RagdollShapes` + `godot/tools/measure_body_overlap.gd`: soma, por par de
  partes que deve colidir, de quanto as formas originais afundam.

**Medido** (31 posições paradas, 90 quadros, soma em cm): clipes crus 1.524;
com o IK das pegadas 1.771; com o ragdoll **456**. O contato antigo, medido
antes de sair (com as isenções ainda trocadas), dava 1.478. Exemplos: montada
120 → 25; guarda aberta 75 → 5; cem quilos 11 → 1; omoplata 113 → 12.

**Diferenças conhecidas em relação ao original (lacunas):**
- o solucionador é o Jolt, não o Havok; sobra de 456 cm é o que ele deixa em
  contato apertado (folga de penetração) mais os pares em que o controlador e
  o contato se equilibram;
- juntas como rótulas simples: os limites angulares do arquivo estão no JSON
  e ainda não são aplicados;
- sem colisão do corpo consigo mesmo e sem gravidade nos corpos (o filtro em
  execução e a gravidade do mundo não foram lidos);
- o alívio de `0x82be4080` e a troca de ganhos por grupo (`0x82be1818`,
  predefinição 27) não estão implementados;
- a condição `0x82b97648` que liga o ragdoll (float em `+0x3f60`) não foi
  decodificada: aqui ele roda só com o par engajado; em pé, soltos, continua
  o cilindro de `0x82d6bc68`;
- corpos de tamanho diferente: as formas escalam só com a altura do modelo;
- bermudas continuam sem tecido.

**Não validado:** nada foi visto rodando. Só medição e testes headless
(`run_body_tests.gd`: formas, grupos, controlador, montada com o ragdoll).
Falta ver no Windows transições rápidas (o ragdoll segue o clipe com atraso,
como no original, mas o quanto não foi comparado) e o custo de CPU.

### Segunda passada (05/12/2026, noite): giro de membros e pescoço

Operador, vendo no Windows: "ficou mais estranho, ainda tem atravessamento,
giro de membros, pescoço numa posição super estranha".

**Medido** (erro de rotação de cada corpo contra o clipe, 6 posições): sem
colisão entre os lutadores 1–3°; com colisão, mãos, pés e antebraços a
80–180°, presos. O defeito era o contato, não o controlador.

**Observado** (`ragdoll_gate_probe`, carrier `56b9a76d…`):
- `0x82b97648`: temporizador em `+0x3f60` > 0 → SNAP (`0x82649688`, corpos no
  clipe, velocidade zero, clipe mostrado); ≤ 0 → DRIVE. O único valor não nulo
  vem de `0x82e7744c`: técnica em dupla (ação ≥ 900098) arma `5·dt`. Ou seja:
  **5 quadros de clipe puro no começo de cada técnica**, que também desfazem
  qualquer corpo preso; no resto do tempo vale o ragdoll dinâmico.
- `0x82bedf60`: máscara 1, só o corpo 0 (raiz) é levado por keyframe rígido
  (`0x82605398`); os outros 26 perseguem pelo controlador.
- As juntas entram no mundo (`0x82649750`, inferido pelo layout do Havok).
- Dobradiças do arquivo (joelho, cotovelo, torção de canela e antebraço,
  dedos): os clipes ficam dentro dos eixos e limites (desvio de eixo 0–1°).
  Juntas de cone: os clipes passam dos limites (quadril 1,58 rad contra 0,79;
  cabeça 0,76 contra 0,17). A mão tem torção 0 sobre o corpo do punho, cuja
  dobradiça vai a ±90°: é assim que o antebraço divide o giro da mão.

**Aplicado:** dobradiças e cones/torção do arquivo (`HingeJoint3D`,
`ConeTwistJoint3D`); raiz por keyframe rígido; 5 quadros de snap a cada
`transition_serial`; alívio `relieve()` (limites 7000/4000, > 4 quadros);
torção dos ossos auxiliares desfeita antes do ragdoll e refeita depois;
atrito 0 nos corpos (**não lido do original**: com o padrão 1 do Godot o
movimento de respiração rolava mãos e pés).

**Medido depois:** sobreposição total 570 cm (era 456 sem limites, 1.524 nos
clipes). Mãos ainda ficam a 50–90° do clipe em contato; parte disso é o
limite da junta segurando (o clipe pede 82° de punho, o arquivo dá 45°).

**Lacunas novas:** limites de plano das juntas de cone; atrito e
restituição do arquivo; se o filtro do original liga colisão entre os dois
lutadores (`isCollisionEnabled` não achado); se o original realmente segura a
pose abaixo do clipe nas juntas de cone ou relaxa os limites ao conduzir.
**Não validado visualmente.**

### Terceira passada (05/12/2026): os clipes puros não encaixam

Operador, no Windows: sem giro de membros, mas atravessamento em todas as
posições e travas que não fecham (triângulo de corpo, triângulo, armlock,
kimura).

**Medido** (clipes crus, sem IK nem ragdoll):
- Descartados: esqueleto (26 pivôs do `sys/ragd` iguais aos nossos a 0,01 mm),
  importação (≤ 0,56° contra `tools/yanm_decoder.py`), posição relativa (trilha
  `root_B` do próprio clipe), sincronia (0,0000 s), espelho (≤ 1,3 cm) e um
  deslocamento rígido único (ajuste de 6 graus não melhora de forma coerente).
- Os clipes crus se atravessam em toda posição (mata-leão 44 cm, montada 108,
  triângulo 74) e **as pegadas do próprio lutador ficam abertas** (mãos da
  cinturada a 24 cm, figura-quatro da kimura a 18 cm). Troncos deitados
  afundam 2,5–6 cm no chão; pés em pé a 0,0–0,1 cm.
- O ragdoll desfaz as pegadas que o IK fecha (mata-leão 0,1–1,1 cm → 5–13 cm)
  e, mesmo sem colisão, deixa corpos a 2–20 cm do clipe.
- Alturas diferentes (185 × 170 cm) abrem as pegadas para 11–15 cm
  (`caf_physique.gd:114`).
- Emendas de rota: mediana 12 cm, p90 28 cm (`original_routes.json`).

**Lacuna decisiva:** não se sabe se os clipes são assim no original (e o
jogo fecha tudo em execução com IK + ragdoll) ou se sobra erro de
decodificação nos canais de braço/coluna. Só uma pose capturada do original
rodando resolve.

### Quarta passada (06/12/2026): o original rodando no Xenia

Captura e método em `docs/proxima_sessao.md` e
`analysis/motion_assets/xenia_runtime/` (scripts em `forensics/`).

**Medido em execução:**
- **O decodificador está certo.** Os corpos do árbitro batem com
  `referee.mpc:J/A400/00A` q.130 a ≤ 0,3° em 18 de 20 ossos. Nos lutadores,
  em 35 de 126 amostras os dois lados escolhem sozinhos os dois papéis do
  mesmo clipe, a 0–2 quadros um do outro.
- **O original se afasta do clipe em execução:** resíduo mediano de 6,4°;
  canela/antebraço 2,6–3,4°, coluna/mão/pé/cabeça 4–6°, coxa 6–7°, clavícula
  8°, braço 9–10° (p90 20–28°). Sem deslocamento constante por osso: é
  correção em execução (IK, atraso do ragdoll, contato), não erro de canal.
- **Mundo Havok:** gravidade (0, −9,81, 0); os dois lutadores no mesmo mundo e
  na mesma ilha de 54 corpos dinâmicos; o árbitro fora. Palavra de filtro
  `(lutador<<16)|(corpo<<4)|8`, raiz com bit 31. 110 pares de agentes A–B
  contra 7 A–A e 7 B–B: colisão entre lutadores ligada, autocolisão quase
  toda desligada (inferido dos agentes; a regra do filtro `0x8200395c` não
  foi lida).
- Sobreposição recalculada com os grupos certos: mediana 14,9 cm, p90 29,
  máx. 56; par mais fundo mediana 3,7 cm, máx. 10.

**Estruturas para o coletor** (endereços desta sessão; achar pelo vtable):
objeto ragdoll vtable `0x82136e54` (`+0x0c` instância Havok, vtable
`0x820db57c`, `+8` = 27 ponteiros de corpo; `+0xf4/+0xf8/+0xfc` poses 28×32 B,
quat xyzw + pos em cm, espaço do modelo; `+0xbb6c` esforço por corpo); pose
animada do núcleo 23×0x50 B na ordem das trilhas; matrizes 4×4 de 168 ossos
(local e mundo); `hkpWorld` com gravidade e filtro em `+0x7c`; filtro do
corpo em `+0x2c`.

**Lacuna:** o retrato de memória pegou os lutadores ainda em pose de
repouso, então alvo × resultado no mesmo quadro não foi medido. Falta uma
captura com núcleo, `+0xf8` e corpos juntos para separar IK de ragdoll.

**Consequência para o protótipo:** o ragdoll conduzido com colisão entre os
lutadores é o caminho do original; faltam nele a gravidade, o chão e a etapa
de IK completa. Corrigir o decodificador não é o trabalho.

### Quinta passada (06/12/2026): alvo × ragdoll medidos no original

Captura `session3` (versão nativa, free practice, 128 amostras, 14 retratos),
scripts `forensics/s3e.py`, `s3f.py`, `s3g.py`.

**Medido:**
- `+0xfc` do objeto ragdoll = **alvo animado** (mundo, cm); é igual à pose do
  núcleo (23×0x50) a 0,0° de mediana. `+0xf8` = ragdoll lido de volta (mundo),
  `+0xf4` = o mesmo em local. Corrige a rotulagem da quarta passada.
- **Não há etapa de IK separada** entre o clipe e o alvo. Clipe decodificado
  × núcleo, com um clipe só tocando: 0,5–1,2° de média (`H/E000/00`,
  `H/Q201/00`, `H/J250/10A`, `F/C114/00A`). Decodificador certo.
- **O alvo se atravessa como os nossos clipes crus; o ragdoll separa:**

  | Pose | Sobreposição somada (mediana / p90 / máx.) | Par mais fundo (mediana / máx.) |
  |---|---|---|
  | Alvo `+0xfc` | 44,8 / 77 / 167 cm | 7,7 / 14,7 cm |
  | Corpos do ragdoll | 9,3 / 22 / 35 cm | 4,8 / 11,4 cm |

- **Quanto o ragdoll sai do alvo** (212 amostras engajadas, mediana / p90,
  alinhado pela raiz): tronco 1,2 / 3,2 cm e 5° / 9°; coxa 0,5 cm; canela 2,9;
  pé 3,4; cabeça 3,1 cm e 4,6° / 13°; braço 3,3 cm e 7,4° / 15°; antebraço
  3,8; mão 4,4 / 8,9 cm e 3,9° / 20°. Raiz 3,0 / 5,9 cm no mundo.
- Mãos do mesmo lutador: alvo 7,3 cm → ragdoll 8,8 cm. O ragdoll abre um
  pouco as pegadas, não fecha.
- Esforço (`+0xbb6c` é ponteiro para os 27 floats): tronco 8–11 de mediana,
  mãos até 176; muito abaixo de 4000/7000. O bit 30 muda entre amostras (42
  vezes); base: pescoço + uma espinha em cada lutador.
- Objeto lutador vtable `0x8213c2b8`, ragdoll em `+0xbb4`. Nenhuma palavra
  limpa de ação achada; identificar o clipe pela pose do núcleo.

**Conclusão:** os nossos clipes estão certos e o desenho (ragdoll conduzido
com colisão entre lutadores) é o do original. O defeito é a qualidade da
nossa simulação: o original fica a 3–4 cm e 5–7° do alvo e reduz a
sobreposição a 1/5; o nosso fica a 2–20 cm e reduz a 1/3. As rotações do
original contra o alvo (cabeça p90 13°) mostram que os limites de cone do
arquivo não estão segurando a pose: **tirar os cones que apliquei na segunda
passada** e calibrar contra esta tabela (gravidade ligada, chão).

### Sexta passada (06/12/2026, tarde): régua espelhada, gravidade, chão, ossos no lugar dos corpos

Ferramenta nova `godot/tools/measure_ragdoll_tracking.gd` (laço real da
arena; `--fixed-fps 60`; opções `ik= gravity= floor= hz= few= quiet=`) e
`RagdollTracking`: mesma tabela tirada do original. `measure_body_overlap.gd`
roda um laço próprio e sempre com IK (por isso o teste "sem IK" da manhã deu
números idênticos).

**Aplicado e medido** (31 posições, mediana por quadro, cm):
- **Esqueleto desenhado = corpos.** `show_bodies` só girava os ossos; o
  desenho tinha o dobro da sobreposição dos corpos (817 contra 413 somados).
  Agora cada osso mapeado toma lugar e rotação do corpo, como o `+0xf8` do
  original: sobreposição desenhada 13,4 contra 9,1 dos corpos; corpo a 0,2 cm
  (p90 0,7) do osso.
- **Gravidade e chão** (`GRAVITY_SCALE`, `_lay_floor` na altura do tatame):
  sem ceder (nenhum grupo move mais de 1,5 cm só com gravidade).
- **Jolt:** `speculative_contact_distance = 0`. Razão corpos/alvo 0,20–0,21,
  igual à do original (alvo 46,7 → corpos 9,1–9,9). Rejeitados com números:
  slop menor, Baumgarte, mais iterações, 120 Hz (todos separam *mais* que o
  original, razão 0,03–0,12).
- **IK de pegadas mantido** (`LimbDepenetration.enabled`): sem ele as pegadas
  ficam 2 cm mais abertas depois do ragdoll (13,6 contra 11,4 cm).

| grupo | original cm / ° | protótipo cm / ° (mediana) | protótipo p90 |
|---|---|---|---|
| tronco | 1,2 / 5,0 | 0,9 / 6,4 | 4,5 / 26 |
| coxa | 0,5 / 4,9 | 0,9 / 5,0 | 5,7 / 28 |
| canela | 2,9 / 4,1 | 1,7 / 4,8 | 11,4 / 26 |
| pé | 3,4 / 2,7 | 1,8 / 8,2 | 8,7 / 37 |
| cabeça | 3,1 / 4,6 | 2,2 / 5,8 | 7,5 / 35 |
| braço | 3,3 / 7,4 | 2,1 / 8,9 | 7,2 / 38 |
| antebraço | 3,8 / 6,0 | 2,8 / 8,8 | 11,5 / 43 |
| mão | 4,4 / 3,9 | 3,8 / 26,6 | 14,9 / 98 |

**O que ainda separa:** as medianas batem, as caudas não (p90 do original:
3–9 cm e 9–20°); a mão gira 27° de mediana contra 3,9°; as pegadas abrem para
10–11 cm (o original abre ~1,5 cm); `SUBMIT_KATAGATAME_MOUNT` tem o IK
empurrando uma cápsula 39 cm abaixo do tatame; atrito ainda 0.

### Sétima passada (06/12/2026, noite): caudas, atrito, pegadas sem IK, transições

Régua: `measure_ragdoll_tracking.gd` (agora espera a mistura, faz o snap,
assenta e só então amostra; opções novas `parts= friction= cut= transitions=`).

- **As caudas eram em boa parte da própria régua:** ela pulava entre posições
  sem relação com 16 quadros de mistura e sem snap, arrastando corpos por
  dentro do parceiro. `RagdollBodies.settle_for()` segura o snap de início de
  técnica enquanto dura a mistura de pose dessa técnica.
- **Atrito lido do `sys/ragd`:** `hkpMaterial` no corpo `+0x8c`, atrito
  `+0x90` = 0,3 nos 27, restituição `+0x94` = 0 (Spine2 0,8). Atrito
  aplicado; restituição não (Godot soma pares, Havok tira raiz).
- **Cones de novo rejeitados, com números** (só mãos, mãos + pés, todos):
  pioram antebraço, pé ou cabeça. Rótulas ficam (`RagdollAssembly.join`).
- **IK de pegadas fora do caminho engajado**
  (`LimbDepenetration.before_ragdoll = false`), como no original. Sem IK o
  ragdoll não abre as pegadas próprias (9,3 → 9,3 cm; original 7,3 → 8,8);
  pegadas no parceiro ficam ~3,5 cm mais frouxas que com IK (10,0 contra
  6,5). Katagatame: cápsula mais baixa de −39 para −4 cm.
- **Posições paradas, mediana / p90** (original entre parênteses): tronco
  0,7/2,9 cm 4,5/16° (1,2/3,2, 5/9°); coxa 0,6/2,4 3,7/10° (0,5/1,2,
  4,9/11°); canela 1,5/3,7 3,7/11°; pé 1,5/3,5 6,3/18° (3,4/7,8, 2,7/8°);
  cabeça 1,5/3,3 4,5/16°; braço 1,6/3,6 3,8/11° (3,3/6,1, 7,4/15°);
  antebraço 1,6/3,9 4,6/15°; mão 2,1/4,3 11,9/27° (4,4/8,9, 3,9/20°).
  Sobreposição alvo → corpos 42,1 → 13,1 (original 44,8 → 9,3).
- **Transições (44 rotas, primeira medição):** braço 1,5/3,7 cm 4,2/13°;
  antebraço 1,7/4,6 4,7/20°; mão 2,1/5,5 16,5/73°; sobreposição dos corpos
  4,5 / 16,5 cm (mediana / p90), desenhada 5,1 / 20,1.

**O que ainda separa:** rotação da mão (12°/27° parado, 16°/73° em
transição, contra 3,9°/20°): resolvemos o contato girando, o original
transladando. Candidatos não testados: regra do filtro `0x8200395c` (mãos
colidem?) e o que os corpos de punho/tornozelo sem trilha perseguem (23
trilhas para 27 corpos). Ficamos mais perto em cm e sobrepomos mais (13,1
contra 9,3). A raiz é presa com mais força que a do original (3,0/5,9 cm de
deriva lá).


### Oitava passada (06/12/2026, noite): torção das mãos — inércia em execução e punho

Operador, no Windows: "melhorou mas percebi torções nas mãos".

**Observado no original** (session3, alvo `+0xfc`, 768 membros; 14 dumps):
- Ordem do buffer conferida por comprimentos (Forearm→Wrist→Hand 13,2 + 13,2 cm).
- O punho (Wrist) é dobradiça pura em torno do antebraço e carrega **100 %**
  do rolamento da mão (mão × punho: no máximo 0,9° de torção); tornozelo idem.
- Nos corpos, mão × punho: torção 0,0 / 0,9–1,6° (mediana / p90), dobra
  5–6 / 19–25°, até 97° contra um cone de 45° no arquivo: a torção é presa,
  o cone não.
- Mãos, punhos, pés e tornozelos **colidem** com o adversário (109 de 114
  pares A–B penetrantes têm agente; os 5 sem agente levam o bit 30). Igual às
  nossas camadas: nada mudou aí.
- Inércia dos corpos em execução (`+0x1a0`) é 2–140× a do arquivo: mão 10×,
  punho 19–71×, antebraço 10–37×, raiz 20000×.

**Nosso, antes:** alvo do punho com 0 % do rolamento (mão torcida 43/61°
contra ele já no alvo); com os tensores do arquivo, o contato girava a mão 11°.

**Mudanças:** `RUNNING_INERTIA` em `tools/export_ragdoll.py` (JSON regenerado;
`file_inertia` preservado); `TwistBones.BODY_SHARE = 1.0` para
ForeTwist/CalfTwist, rolados antes do passo do ragdoll; junta da mão com
torção travada e balanço livre (efeito marginal, mantida por fidelidade).

| mediana/p90 | parado antes | parado depois | transição antes | transição depois |
|---|---|---|---|---|
| mão | 2,1/4,3 cm 11,9/27,4° | 2,3/4,6 5,7/17,6° | 2,1/5,5 16,5/73,4° | 2,5/6,9 8,6/27,3° |
| antebraço | 1,6/3,9 4,6/14,9° | 1,9/4,2 3,1/9,4° | 1,7/4,6 4,7/19,9° | 2,0/5,7 3,5/12,3° |
| pé | 6,3/17,5° | 2,3/9,6° | 6,4/26,1° | 2,5/12,4° |
| tronco | 4,5/15,6° | 2,8/9,9° | 4,6/15,5° | 2,6/10,3° |
| cabeça | 4,5/16,3° | 1,6/9,9° | 5,3/18,7° | 1,6/9,7° |
| sobreposição dos corpos | 13,1/25,0 cm | 13,9/26,5 | 4,5/16,5 | 4,4/17,2 |

**Lacunas:** mão 5,7° contra 3,9°; sobreposição 13,9 contra 9,3 cm (subiu
0,8); cedemos menos em posição (0,3–2,3 cm contra 0,5–4,4). O código que
calcula a inércia em execução não foi lido (inferência: fator do Havok ou
ajuste do jogo). Próximo teste: folga de penetração e Baumgarte do Jolt,
rejeitados antes sob a inércia errada. A mudança do punho também altera o
skinning de antebraço e panturrilha em pé. Validação visual pendente.

### Gráficos, primeiro lote (06/12/2026)

Comparação e propostas em `analysis/graphics_gap/README.md`. Só no bowl:
luz principal inclinada ~25° (sombra visível), preenchimentos baixos
frio/quente, ambiente quente, saturação 1,1, pele mais brilhante e com mais
relevo. GPU 10,1 → 10,7 ms (Iris Xe, montada, variantes intercaladas).
Validação visual pendente.
