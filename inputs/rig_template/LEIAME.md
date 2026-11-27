# Gabarito de rig para lutadores novos (Tripo3D → Godot)

Use `bjj_biped_template.glb` ou `.fbx` como referência de esqueleto,
proporção e pose. Os dois arquivos foram gerados de `fighter_001.glb` por
`tools/export_rig_template.py` (Blender 4.2).

## Por que só 24 ossos

Todas as animações originais (transições, finalizações, footwork) movem
**só estes 23 ossos mais a raiz**. A medição foi feita em 27/11/2026, em
`original_graph.res`, `guard_pull.res` e `turtle_mirrored.res`. Ossos extras
são aceitos, mas ficam parados.

```
null                      (raiz)
  Bip
    Bip Pelvis
      Bip L Thigh > Bip L Calf > Bip L Foot > Bip L Toe0
      Bip R Thigh > Bip R Calf > Bip R Foot > Bip R Toe0
    Bip Spine > Bip Spine1 > Bip Spine2
          Bip Neck > Bip Head
          Bip L Clavicle > Bip L UpperArm > Bip L Forearm > Bip L Hand
          Bip R Clavicle > Bip R UpperArm > Bip R Forearm > Bip R Hand
```

Atenção: `Bip Pelvis` é filho de `Bip`, e `Bip Spine` também é filho de
`Bip`, não da pelve.

## Requisitos

- **Nomes dos ossos:** exatamente como acima, com o espaço, `L`/`R` e
  maiúsculas. O pé firme, o espelhamento e o encaixe entre os lutadores
  procuram esses nomes.
- **Pose de repouso:** a mesma do gabarito, com braços em A (cerca de 45°) e
  pés na largura do quadril. A pose de repouso precisa coincidir, porque as
  animações gravam rotações locais a partir dela.
- **Escala e altura:** metros, cerca de 1,80 m. Corpos muito diferentes
  atravessam o oponente ou não alcançam as pegadas nas animações em dupla.
- **Orientação:** a mesma do gabarito, de frente para o mesmo eixo.
- **Pesos:** cada vértice influenciado pelos 23 ossos.
  - Dedos rígidos acompanham `Hand`.
  - Torção do antebraço e da coxa acompanha `Forearm`/`Thigh`.
- **Malha e texturas:** uma malha basta, com as texturas embutidas no `.glb`.
- **Roupa:** bermuda/rash guard (no-gi).

## Entrega

Coloque o modelo exportado (`.glb` de preferência) em `inputs/modelos/`. A
integração no Godot e a prévia lado a lado com o lutador original ficam por
conta do Claude.
