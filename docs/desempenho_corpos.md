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
