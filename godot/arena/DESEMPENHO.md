# Desempenho e sensação de controle

Alvo: 1080p a 60 FPS (16,67 ms) num Mac M4 com o nível ALTO. O operador relatou fluidez no
M4 em todas as arenas; o tempo de GPU em 1080p lá ainda não foi medido.

## O que controla o custo

- **`GraphicsQuality`** (OPTIONS → GRÁFICOS): ALTO é o quadro do M4 (`FullQualityLook`: SSAO,
  SSIL, PCSS, espalhamento na pele, sombra 8192, MSAA 4×). MÉDIO tira SSIL e PCSS. BAIXO tira
  tudo o que amacia a imagem (desfoque, brilho, FXAA, MSAA) e a maior parte da torcida e das
  lutas de fundo, com as malhas inteiras e a resolução 3D nunca abaixo de 70%. AUTOMÁTICO
  põe chip integrado que não é da Apple no BAIXO. Torcida, SSAO, PCSS e desfoque mudam só na
  próxima arena.
- **`RenderBudget`** baixa a resolução 3D quando o quadro atrasa, mesmo que o relógio da GPU
  diga pouco, e no BAIXO aceita 30 FPS depois de várias janelas no piso.
- **Tick de física:** quadro lento roda vários ticks, que encarecem o quadro seguinte. Pose
  decorativa vai em `_process`, em cadência própria e com teto, nunca no tick
  (`VenueStaff`, `CornerCoaches`, `IbjjfBackgroundBouts`).
- **Carregamento:** cena do Tripo, rig, materiais e clipes ficam guardados
  (`TripoVenueModel.scene_of`, `FighterRig`, `HumanMaterials.kept`, `ExtraMotion`).

## Medir

| Pergunta | Ferramenta em `godot/tools/` |
| --- | --- |
| Quanto custa cada efeito na GPU | `measure_quality_cost.gd -- <saída.tsv> [ruleset…]`, em tela cheia no Windows ou no Mac. `QUALITY_ONLY`, `QUALITY_FRAMES` e `QUALITY_ROUNDS` encurtam. |
| Quanto custa o tick | `measure_tick_cost.gd` (headless, `--fixed-fps 60`) |
| Quantos triângulos e chamadas | `measure_arena_draws.gd -- [ruleset…]` |
| Antes e depois da imagem | `capture_full_quality.gd -- <pasta>` |

Render por software serve para imagem; milissegundo só vale em GPU de verdade. Compare
variantes na mesma execução, na mesma arena e na mesma câmera. Tempo de CPU e de GPU se
sobrepõem e não se somam; olhe os percentis altos, não só a mediana.

**Iris Xe, 1080p, IBJJF, 24/12/2026** (GPU / quadro inteiro): ALTO 137 / 209 ms, MÉDIO
74 / 112, BAIXO 50 / 77, BAIXO em meia resolução 24 / 53. O custo é por pixel, e metade do
que sobra é o tick (5 a 9 ms, 3 a 5 por quadro). Tirar arquibancada, lutas de fundo ou brilho
não mudou aquele BAIXO. O BAIXO atual é posterior e não foi medido. O renderizador Mobile
mediu cerca de 30% menos, com ruído, e não entrou.

## Critérios para discutir otimização

Dos quatro livros que o operador indicou (Gregory, *Game Engine Architecture*; Nystrom, *Game
Programming Patterns*; Sellers, *Advanced Game Design*; Swink, *Game Feel*). São hipóteses
até o perfil da arena e da fase confirmar.

- **Localize antes de cortar.** Desenho, pose de fundo e preparação de recurso são gargalos
  diferentes: visibilidade por setor ataca o primeiro, cadência própria o segundo, pré-carga
  na sequência caminhada, luta e pódio o terceiro.
- **Culling e lotes.** Frustum e oclusão descartam o que não aparece, mas sombra e troca de
  câmera ainda podem precisar dele. Um lote grande fica visível por uma parte só. Neblina não
  retira geometria.
- **Dados.** Agrupar o que se percorre junto, recalcular só o que mudou e reusar buffers
  valem em rotina medida. Cache custa memória e invalidação.
- **Fila acrescenta latência.** Serve para arquibancada e interface, não para a decisão da
  luta.
- **Sensação de controle.** O que conta é o ciclo gesto, resposta, imagem: curso do
  analógico, janela de aceitação, início da pose, contato, enquadramento. FPS, regularidade
  entre quadros e latência gesto–imagem são medidas separadas, e a última não foi feita.
- **Equilíbrio se mede com simulação; sensação, com o operador jogando.** Mudança no tick ou
  nas janelas pede as duas.
