# Arenas, caminhada e pódio

Cinco locais: bowl do UFC BJJ (`BowlArenaVenue`, gerado por
`tools/build_bowl_arena.gd`), pavilhão da IBJJF (`IbjjfPavilion` e módulos), UFC BJJ
Opens (`UfcOpensVenue`), ADCC Open e Trials (`AdccArenaVenue`) e ADCC Worlds
(`AdccWorldsVenue`). Não há octógono de grade: tatame quadrado, bowl e o octógono pintado
no chão dos Opens. `EventVenue` monta o local, a treliça de luz e o `FullQualityLook`.

## O tatame da luta

- A luta é sempre montada na origem; quem anda é o salão
  (`EventVenue.play_on`, `EventVenue.mat_center`). Os números pintados não mudam, e o
  tatame sorteado vale até a final (`CareerTournament.mat_label`). `VenueWalkway.for_rules`
  já devolve o caminho deslocado; `for_hall` é o do salão, de onde a mobília é posta.
- `IbjjfBackgroundBouts` posa sempre, mais devagar quando o quadro pesa. Par nunca posado
  fica em pose A.
- Limites dos lutadores: `CageContact`, `OctagonBoundary` e as saídas de área em
  `godot/grappling/`. No ADCC o limite corta os cantos, por causa das cadeiras de corner.

## Caminhada (`VenueStroll`, `VenueWalkway`)

- IBJJF, UFC BJJ Opens, ADCC e Worlds são caminháveis; o bowl não. LS anda, RS gira a
  câmera, e nada é desenhado no chão. `BoutWalkIn` leva o atleta ao canto, com a reverência
  na borda.
- Anda-se em todo piso sem nada em cima, fora da área de luta dos outros tatames. O mapa de
  obstáculos é assado em `assets/venues/walkway/`. **Mudou a geometria de uma arena, asse de
  novo**, com janela offscreen, porque em headless o MultiMesh não tem instâncias:
  `xvfb-run -a godot --path godot --rendering-driver opengl3 -s tools/build_walkway_obstacles.gd`.
  `tools/measure_walkway_gaps.gd -- <pasta>` desenha o mapa.
- As áreas traçadas em `VenueWalkwayLayouts` continuam valendo, e a mobília se posiciona por
  elas. Toda peça e pessoa entra em `VenueWalkway.blocked`. Quem acaba dentro de um bloqueio
  pode dar o passo que o afasta do meio.
- `ArenaQuests` é o quadro de objetivos no alto à direita: ▲▼ marca, a seta aponta, ▶ faz na
  hora, L3 recolhe. Toda linha tem atalho (`act`); a que custa alguma coisa pergunta antes (`ask`) e
  só age no segundo ▶. O prompt de cada coisa só aparece onde ela se faz.
- `WarmupArea`: tatames, bancos, bolsa e hidratação. O fluxo entre lutas é da carreira
  (`CareerWarmupLobby`, em `godot/career/AGENTS.md`).
- Duas saídas por arena, uma em cada ponta (`VenueExitDoor`, `VenueLife.EXITS`).

## Gente

- `HumanStaff` define árbitros, coaches, registradoras, equipe, imprensa e vendedores.
  `VenueStaff` os posa em `_process`, no máximo 30 vezes por segundo, fora do tick da
  física, com o que levam na mão em `VenueStaff.CARRIED`. `VenueLife` espalha gente e
  objetos pelo salão (`PEOPLE`, `PROPS`).
- `CornerCoaches` senta seis coaches nas cadeiras de técnico, a pelo menos `MIN_SPACING_M`;
  a `Crowd` deixa essas cadeiras livres. Os do vencedor se levantam no fim.
- IBJJF: `IbjjfTechnicalArea` é o corredor dos coaches e da mídia atrás da grade amarela.
  Ninguém além dos atletas e do árbitro fica no tatame.
- `VendorStalls` põe os vendedores. A tenda LOJA da IBJJF abre a STORE
  (`VenueWalkway.shop_mark`). `PushPressReporter` faz a entrevista ao lado do pódio.
- Arquibancadas: `Crowd`, `AdccGrandstand`, `UfcOpensStands` e o bowl do Worlds, com a
  densidade por nível de gráficos. Os assentos do bowl do UFC BJJ são assados.
  `tools/build_seated_audience.gd` refina os modelos e guarda a malha leve como LOD.

## Móveis e letreiros

- `VenueProps.SPEC` é a tabela dos GLBs do Tripo (tamanho real e frente), em
  `assets/venues/tripo/props/`, com fontes em `inputs/arena_models/`. `put` põe um,
  `scatter` um lote. `TripoVenueModel` guarda a cena lida, e repetição vai em lote.
- Peça nova sai do Tripo por `tools/blender/tripo_prop_glb.py`. Seguem em código pisos,
  paredes, telões, faixas e dutos. A cadeira dobrável tem a frente em +X
  (`FoldingChairs.MODEL_HEADING`).
- Todo `Label3D` de arena escreve profundidade (`AdccHallProps.venue_label`), senão troca de
  ordem com as logos. O número do tatame fica só no chão, abaixo de `ContactShade.TOP_M`: acima
  dela fica aceso embaixo do atleta.
- **Tatame do ADCC Open:** o relevo da trama é baixo (`AdccArenaVenue.WEAVE_RELIEF`) e só gente faz
  sombra (`ShadowBudget.stop_casting`). Relevo alto cintila de longe, e as treliças do teto riscavam
  o tatame de preto.

## Pódio

- `AwardsPodium` é o mesmo modelo em todo evento; `awards_podium.gdshader` pinta as cores de
  cada família sobre a textura neutra (`tools/blender/podium_glb.py`). Números são `Label3D`.
- `AwardsBackdrop` usa as texturas de `tools/awards_backdrops/` (HTML, `render.sh` no Chrome
  do Windows). O título do evento é escrito pelo jogo na faixa vazia.
- Cada arena deixa o palco livre até a câmera; `run_awards_podium_tests.gd` confere, contando
  as instâncias que `IbjjfPavilion.multi` copia num metadado.
- `CareerPodiumCeremony` abre depois de salvar o resultado. Todos esperam no Idle, ninguém
  comemora. Depois o atleta fica solto no salão.

## Fotos

- Saídas e medalhas: `tools/capture_arena_views.gd -- <pasta> <ruleset>` com xvfb e OpenGL.
- Salão: `tools/capture_hall_views.gd`. Vitrine: `tools/capture_venue_art.gd -- <ruleset>
  <saída.png>`.

Testes: `run_venue_walkway_tests`, `run_venue_props_tests`, `run_awards_podium_tests`,
`run_corner_coaches_tests`, `run_ibjjf_tests`. Quase tudo aqui foi conferido por teste e por
captura offscreen, não com o controle na mão.
