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

## Terceira versão (29/11/2026, pedido do operador)

"Logo zebra e ibjjf estão muito colados", "tem banner da flograppling colado, a
flo grappling não patrocina diretamente eventos da ibjjf", "quero mais
detalhismo e luzes, tatames com malhas melhores"; depois, no meio da rodada:
"nos banners laterais, coloque as marcas, push press bjj, kingz, etc" e
"remova a logo da ibjjf dos tatames, deixa somente a da zebra e tem que ser num
canto inferior nas pontas".

- **Tatame em painéis (`IbjjfMatPanels`):** o plano pintado deu lugar a painéis
  de 1 × 2 m (peças de 1 m onde sobra, fileiras desencontradas) com chanfro de
  8 mm: a junta é geometria. Cor por célula de 1 m (faixa amarela, miolo e
  margem azuis), com variação de ±3,5% por painel. A grade passa meio metro do
  bloco de 50 × 20 m para as bordas da faixa caírem em juntas. Um MultiMesh por
  tatame e por comprimento (20 chamadas de desenho).
- **Acabamento (`IbjjfTatamiSurface`):** relevo "tatami" (nervuras de palha a
  cada 8 mm cortadas por nós desencontrados), assado uma vez em 512 px para
  0,5 m, com normal map da mesma altura; a trama original (`mat_noize.dds`)
  ficou como irregularidade de baixo contraste.
- **Marcas no tatame:** só a Zebra, pequena (1 m), nos dois cantos da frente da
  área de luta de cada tatame. A logo da IBJJF saiu do tatame.
- **Sinalização (`IbjjfHallSignage`):** sem FloGrappling no salão (é a
  transmissora; continua no placar e na marca d'água do HUD). Parede do fundo
  e da frente: IBJJF, título do evento e Zebra; paredes laterais: oito faixas
  de marca (Push Press BJJ, Kingz, Shoyoroll, Venum | Tatami, Albino & Preto,
  Level Black, BJJ Fanatics), fundo claro para logo escuro. Telão de LED com o
  título no fundo, placas baixas atrás dos tatames (fundo da câmera da luta,
  com vão na entrada do aquecimento), pódio com backdrop, portas com `EXIT`.
  Texto em `Label3D` com fonte própria com mipmaps.
- **Luzes (`IbjjfLighting`):** uma poça de luz por tatame (9 spots), contraluz
  fria atrás do tatame principal, lavagem das paredes (4 frias no fundo, 2
  quentes nas laterais) e 2 spots no público. Só a principal faz sombra. O
  piso de concreto virou quatro faixas para caber no limite de luzes por malha
  do renderizador Mobile.
- **Detalhes (`IbjjfHallDressing`):** terças e dutos no teto, caixas de som
  penduradas, juntas de dilatação e rampas de cabo no piso, refletor com lente
  acesa sobre cada tatame, mochilas no aquecimento, pilhas de tatame reserva,
  mesa de água. Treliças em alumínio.
- **Área de luta quadrada:** ver [regras_ibjjf.md](regras_ibjjf.md).

**Desempenho (medido no Windows, Iris Xe, 1920×1080; corrige a leitura da
primeira medição desta versão):** com a câmera fixa no enquadramento da luta o
salão custa 9,6 ms de GPU a 100% de resolução (tatame em painéis 2,0 ms,
MSAA 1,9 ms, sombra 1,0 ms; luzes novas sem diferença mensurável); num plano
aberto fixo, 9,8 ms (lutas de fundo 1,0 ms, torcida sem diferença). Numa luta
inteira contra a IA a resolução ficou em 95–100% com 8–9 ms.

O que derrubava a resolução para 60% era a profundidade de campo das câmeras
de replay e de anúncio (`CinematicLens`), nos dois eventos: 19–26 ms no anúncio
contra 9,8 ms sem ela, na mesma sequência no bowl. Era escolha de protótipo
(valores do original não decodificados) e foi desligada
(`CinematicLens.ENABLED`). Por isso o desfoque sugerido para as lutas de fundo
não entrou: desfoque é justamente o que custa caro nessa placa.

**Lutas de fundo mais baratas (pedido do operador, 29/11/2026):**
`IbjjfBackgroundBouts.simplify` troca os materiais dos 12 bonecos por cópias
com luz por vértice, sem normal map, rim nem subsurface, e usa LODs mais
grossos.

**Cartazes do evento:** os banners da IBJJF do operador
(`assets/career/events`: Open, Europeu, Brasileiro, Pan, Mundial) ficam em três
cartazes no salão (dois ao lado do telão, um na parede da frente) conforme o
evento da luta.

**Lacunas:** depois de desligar a profundidade de campo só medi a sequência
completa no bowl (anúncio a 95% de resolução, replay a 87%); no pavilhão medi
os planos fixos. Faixas, cartazes e placas não foram conferidos pelo operador;
o pódio e o telão são composição minha (a planta não os traz).
