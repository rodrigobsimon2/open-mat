# ADCC World Championship

O Worlds tem cartão próprio no Events Showcase e entra na carreira pela
classificação nos Trials (decisão do operador em 30/11/2026: "Carreira e
cartão próprio no Events Showcase, com acesso direto à Superfight"). No
cartão, △ percorre os cinco formatos e ✕ inicia a luta: superluta,
eliminatória, final, final do absoluto e disputa de terceiro lugar.

Fontes do operador: `Downloads/arena_adcc_worlds_especifica_o_de_level_design.md`
e as duas plantas `adcc-worlds-1.webp` (planta 2D) e `adcc-worlds-2.webp`
(render em perspectiva).

## Regras jogáveis

| Formato | Tatame | Tempo | 1ª metade | Prorrogação |
| --- | --- | --- | --- | --- |
| Eliminatória | Mat 01 ou Mat 03 | 10:00 | 5:00 sem pontuação | 1 × 5:00 |
| Terceiro lugar | Mat 02 | 10:00 | 5:00 sem pontuação | 1 × 5:00 |
| Final e final do absoluto | Mat 02 | 20:00 | 10:00 só com pontos negativos | até 2 × 10:00 |
| Superluta | Mat 02 | 20:00 | 10:00 só com pontos negativos | até 2 × 10:00 |

Persistindo o empate após a última prorrogação, o árbitro decide pelos
critérios dos Opens: tentativas efetivas de finalização, iniciativa e tempo
de controle. Pontuação, estabilidade de 3 s, avisos e deduções, puxada de
guarda e faltas seguem [os Opens e Trials](adcc_opens_trials.md#regras-jogáveis).
A saída de área considera o quadrado branco de 10 × 10 m (5 m do centro).
Os Opens usam 4 m. Os parâmetros ficam em `BoutRules`: `max_overtimes`,
`mat_half_m` e `opening_negatives`.

Na carreira, o Worlds aparece em agosto dos anos pares, em Las Vegas, com
chave de 16 e sem inscrição paga. A inscrição exige a classificação gravada
por uma vitória em Trials. A vaga vale só para o Worlds seguinte: ela é
consumida ao disputá-lo e expira no fechamento do mês do Worlds, se o
atleta não lutar, e um contrato exclusivo com o UFC continua
bloqueando a entrada. As eliminatórias alternam Mat 01 e Mat 03 a cada
rodada. A final usa o Mat 02. Quem perde a semifinal disputa o terceiro
lugar contra o outro semifinalista derrotado. O bronze só vale com a
vitória nessa luta. Depois de uma derrota na semifinal, a tela da chave
oferece seguir para a próxima luta, em vez de voltar à central.

## Arena

A cena `godot/scenes/arenas/arena_adcc_worlds.tscn` é montada por
`AdccWorldsVenue` e por cinco módulos de responsabilidade única:
`AdccWorldsBowl` (arquibancada), `AdccWorldsProduction` (palco, rampa,
jumbotron, faixas e posições de transmissão), `AdccWorldsLighting`
(ambiente, spots, feixes e banho vermelho) e `AdccWorldsCorners` (cadeiras
dos corners). O estádio inteiro se desloca sob a luta, de modo que o tatame
ativo fica sempre na origem do mundo.

- **Plataforma**: deck preto fosco de 18 × 44 × 0,45 m e três tatames
  brancos (`#F1F4F8`) de 10 × 10 m e 5 cm, a 12,5 m entre centros (faixa
  escura de 2,5 m). Cada tatame tem placas chanfradas em fiadas
  desencontradas, como na IBJJF e nos Opens. O Mat 02 tem o selo circular
  do campeonato e a marca ADCC ao centro. Nas margens laterais ficam o
  número do tatame e a marca Fuji branca. `ActiveMat_Bounds` mede
  10 × 2 × 10 m.
- **Corners**: dois por tatame, sentados em cadeiras nas pontas diagonais,
  sobre a margem preta e voltados para a luta. São assentos `AssentoFixo*`,
  que a torcida sempre ocupa.
- **Arquibancada**: dois anéis, com 28 fileiras e 32 setores radiais
  separados por corredores. O anel superior é mais inclinado. A extremidade
  norte fica aberta para o palco. Cadeiras `#1A1416`-vinho e público em
  MultiMesh com as silhuetas sentadas dos Opens (96 % de ocupação).
- **Palco norte**: telão de 24 × 8,5 m a 2,5 m do piso, alas pretas e
  rampa de walkout vermelha de 3,2 × 11 m com filetes emissivos até a
  plataforma. O jumbotron octogonal fica em (0; 15,5; 0), com 8 faces
  de LED, cabos de suspensão e passarelas técnicas a 25 m.
- **Telões**: os painéis de LED não recebem sombreamento, para que o
  banho vermelho não os acinzente. A marca ADCC aparece em branco
  (`assets/venues/adcc/adcc_white.png`, gerada da arte vermelha mantendo o
  alfa, sem o contorno branco) para ser lida sobre o vermelho.
- **Flancos e transmissão**: cinco faixas de LED de 1 m com filete vermelho
  em cada lateral. Mesas pretas com monitores e oficial sentado a 3 m do
  deck, uma por tatame e lado. Câmeras em tripé e plataforma de câmeras ao
  sul, voltada para o palco.

### Iluminação

O renderizador Mobile não desenha `VolumetricFog`. Os feixes usam cones
aditivos com Fresnel (`arena/light_beam.gdshader`), conforme a alternativa
de baixo custo da especificação. O cone cobre o núcleo do spot e esmaece
perto da câmera, para não velar a imagem quando ela entra no feixe.

- Ambiente `#B9949C` a 0,15, fundo quase preto, glow 0,45 e bloom 0,15.
- Dois `SpotLight3D` por tatame (`#F1F5FF`, energia 14, abertura 34°). Só um
  spot do tatame ativo projeta sombra.
- Final, terceiro lugar e superluta: Mat 01 e Mat 03 a 25 % (spots, lentes
  e feixes).
- Oito `OmniLight3D` carmesim (`#DC143C`, energia 3,2) recuados para dentro
  da arquibancada, sem sombra. A energia de 4,5 da especificação
  avermelhava demais o piso no Mobile.
- Nas eliminatórias, os outros dois tatames recebem lutas de fundo dos Opens.

Hierarquia: `MatPlatform` e `LightingRig` ficam sob `Geometry_Static`, que
é o nó deslocado. A especificação os coloca na raiz. As câmeras de
introdução e de luta vêm de `bout_intro.gd` e `GrapplingCamera`. Não há
nós `Cameras/*` na cena.

### Cartão do Showcase

`assets/venues/adcc/worlds_stadium.webp`: captura em 1280 × 720 no
renderizador Mobile (lavapipe, Xvfb). A superluta aparece no Mat 02, com os
feixes, o telão, a rampa, o Mat 01 e a plateia. Um corner aparece em
primeiro plano.

## Limitações e validação

- A tela de carregamento e a câmera de introdução do Worlds só foram vistas
  em captura offscreen no Linux.
- `./tools/test` passou com 261 testes Python e 28 suítes Godot (215
  verificações de ADCC). A suíte cobre formatos, tempos, segunda metade, duas prorrogações e
  decisão, tatame por formato, limite de 5 m, chave com terceiro lugar,
  bloqueio por classificação e contrato, seletor do Showcase, dimensões,
  corners, feixes atenuados, telão sem sombreamento e expiração da vaga
  dos Trials.
- A validação visual e de desempenho no Windows, com DualSense, fica com o
  operador. A arquibancada usa milhares de instâncias, e os feixes são
  transparentes.
