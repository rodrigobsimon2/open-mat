# Arena IBJJF: pavilhão de convenções (29/11/2026)

Fonte: `planta_e_blockout_3d_arena_ibjjf.md`, planta 2D e corte isométrico do
operador. Construída em tempo de execução por `IbjjfPavilion` e
`IbjjfPavilionProps` (sem cena gerada no repositório); instalada por
`EventVenue` quando `BoutRules.venue == "ibjjf_mat"`.

- Pavilhão de 61 × 32 m (1 m a mais que a planta para caber mesas e
  corredor), 9,5 m até as treliças, concreto `#B8BDC4` (rugosidade 0,65),
  paredes em dois tons (faixa escura até 3,2 m), pilares a cada 8 m.
- 10 tatames em 2 fileiras de 5, módulo de 10 m: miolo azul royal 7 × 7 m,
  faixa amarela de 1 m, margem azul; placas de 1 m com junta discreta.
- Origem no centro do MAT 08 (fileira da frente, meio). Os outros nove são
  cenário.
- Mesas de arbitragem (5, com 2 cadeiras, notebook e TV em tripé) e cortina
  preta de 2,2 m à esquerda; aquecimento em U atrás do MAT 02/03; 4 tendas
  pretas 3 × 3 m atrás do MAT 04/05 com logos Tier 2 (Shoyoroll, Venum, Kingz,
  Tatami) sobre placa clara; barricadas amarelas de 1,1 m na frente e à
  direita; grades metálicas na borda do corredor.
- Torcida: arquibancada baixa de 3 × 16 assentos no corredor da frente, com os
  nomes `Assento*` que a `Crowd` já ocupa (a planta mostra público em pé; as
  animações originais disponíveis são sentadas).
- Luz: fileiras de LED nas treliças (5500 K, sem custo de luz), uma
  direcional suave com sombra só dos lutadores e do juiz (`ShadowBudget`),
  ambiente claro 0,6, tone mapping filmic e glow leve.
- Repetidos em `MultiMeshInstance3D`: faixas amarelas, barricadas, grades,
  cadeiras, pilares, treliças e luminárias.
- Sem corners (`CornerTeam`) no IBJJF: a luta tem um round só.

**Lacunas:** limites da `GrapplingCamera` (não atravessar barricadas/cortina)
não foram aplicados; reinício no centro por saída de área; número de quadro e
GPU não medidos no Windows.

## Segunda versão (29/11/2026, pedido do operador)

"Mais detalhes na arena", logos da Zebra e da IBJJF em todo tatame, mais
pessoas e lutas simuladas, iluminação como no UFC BJJ, malha no tatame e
grades amarelas vazadas.

- **Tatame (`IbjjfMatPrint`):** placa de 1 m assada em tempo de execução com a
  trama original da lona (`mat_noize.dds`, a mesma do bowl, 3 repetições por
  metro), junta das placas e mapa de normal da mesma altura.
- **Logos:** Zebra (arquivo do operador, `assets/venues/ibjjf/zebra_logo.png`)
  e IBJJF (SVG rasterizado a 4×) impressos em branco na ponta de trás da área
  de luta de todos os 10 tatames; número do tatame na margem da frente.
- **Grades amarelas vazadas:** trilhos, postes, 7 barras verticais e pés por
  segmento (MultiMesh por peça).
- **Iluminação (`IbjjfLighting`), receita do bowl:** salão escuro, ambiente
  0,3, spot principal com sombra borrada sobre o MAT 08, dois preenchimentos
  sem sombra e três spots largos sobre os outros tatames; glow e contraste.
  Rig quadrado de treliça com 8 refletores sobre o tatame principal.
- **Pessoas:** lutas simuladas em 4 tatames (MAT 07, 09, 03 e 04,
  `IbjjfBackgroundBouts`): dois lutadores CAF genéricos que encadeiam golpes
  reais da tabela de rotas, com alinhamento do par igual ao da arena, e um
  juiz de preto que assiste em pé ou agachado. Um mesário em cada mesa,
  técnicos sentados nos cantos dos tatames com luta (assentos `AssentoFixo*`,
  sempre ocupados e virados para o seu tatame) e uma segunda arquibancada no
  corredor da direita.
- **Detalhes:** monitor de placar em poste no canto de cada tatame, câmera de
  transmissão em tripé no canto do MAT 08, faixas IBJJF / FloGrappling nas
  paredes.

**Medido no Windows (Iris Xe):** luta a 58,6–60 fps (GPU 9,5 ms), plano aberto
60 fps (7,9 ms). Carregamento a frio: UFC BJJ 10,1 s, IBJJF 14,1 s. As lutas
de fundo eram 6,7 s do carregamento por instalarem bibliotecas extras em cada
rig (custo crescente); o rig base já tem os 91 clipes das rotas.

**Lacunas:** lutas de fundo sem bibliotecas espelhadas (menos variedade),
sem rotas do lutador de baixo e sem estamina; reinício em pé com um corte
suave; o público continua sentado.
