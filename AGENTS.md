# Open Mat — guia do repositório

Documentação do projeto, com `DESIGN.md` (sistema visual das telas, pedido
do operador em 07/12/2026). `CLAUDE.md` importa este guia e indica como
encontrar suas ferramentas. Não crie
pastas de docs, checkpoints nem listas de "próximos passos": o conhecimento que
vale fica aqui, e o resto em comentários de intenção no código.

**Open Mat** é o nome do projeto desde 27/11/2026 (antes `bjj-decomp`).

## Objetivo e escopo

Projeto pessoal, educacional e não comercial: um jogo de jiu-jitsu com e sem kimono
em Godot, construído sobre as animações, os dados e as
regras recuperados do UFC Undisputed 3 (Xbox 360) por engenharia reversa com
REA + Ghidra. A validação visual e de jogabilidade é do operador humano, no
Windows, com DualSense.

### Decisões do operador (valem até ele mudar)

- **Sem golpes e sem grade.** Nada de ROCKED/DOWN/striking. Não existe
  octógono: os locais são tatame quadrado (IBJJF, ADCC), o bowl do UFC BJJ e o
  octógono pintado no chão dos UFC BJJ Opens. Arestas `*_CAGE` nunca entram
  como estão.
- **Sem posições ou animações novas** (DLR, X-guard, ashi, knee on belly,
  single leg…). Realismo vem de simulação, archetypes, IA e dos clipes do
  original.
  **Exceção: o chão do UFC Mobile 1** (operador, 26/12/2026, depois de ver os primeiros
  pares: "podemos continuar a implementar tudo de chão do ufc mobile 1, inclusive sem
  atravessamentos visiveis"). Dos 238 pares de chão do EA Sports UFC de celular (2014), 228 têm
  uso na luta, com o nome `UG_*`. Os outros 10 estão na biblioteca sem uso, por falta de posição
  ou de encaixe no jogo (crucifixo, sidesaddle, gravatas, chaves de perna em pé, omoplata da
  rubber guard, kneebar rolando e levantar de baixo da guarda). Leitura, conversão e números em
  `analysis/ufc_mobile_1/README.md`. Os clipes do jogo de kimono (`analysis/bejj/`) não entram na
  luta sem kimono (ver o item **Kimono**).
  - **Onde entram** (`UfcGround`, tabela `Ufc1GroundTable`, medidas em
    `assets/ufc1_ground.json`). A maioria é outra versão de um movimento que já existia: o
    comando, o custo, a janela e a regra são os do movimento, e o clipe é sorteado entre o do
    original e os do banco (62 versões, só com encaixe de até 0,50 m). Seis comandos são novos:
    guarda aberta → montada por cima, raspagem da guarda aberta direto para a montada,
    levantar de baixo da meia, guilhotina de baixo na guarda aberta, katagatame da meia por
    cima e triângulo invertido dos cem quilos. O R2 não bloqueia o levantar da meia, como já era
    com as outras saídas para em pé.
  - **Finalizações em estágios** (`StagedHold`). Doze finalizações andam por cinco estágios
    conforme o medidor da nossa disputa sobe ou desce, e o par com mais de um estágio de atraso
    corre até o dobro da velocidade. Defensor que escapa antes de 25% volta de onde veio
    (tentativa negada); do terceiro estágio em diante ele quebra a pegada e os dois ficam em pé,
    ou, em metade das vezes, sai pela fuga do original quando a pose combina. Os limites são
    calibração minha. Na batida a câmera usa a tomada comum de fim de luta: a autoral do original
    foi feita para o clipe dele e passava por dentro da dupla.
  - **Sem ragdoll nesses clipes** (`UfcGround.needs_ragdoll`). Eles já saem separados da
    conversão, e as cápsulas do ragdoll apertavam os corpos de volta (guarda → montada: 832
    pontos de pele dentro do outro com ele, 0 sem). Os clipes do original seguem como antes.
    A conversão usa o corpo de porte médio: num porte pesado (0,95 e 0,85) cinco clipes medidos na arena
    voltaram a se atravessar de 1,3 a 4,0 cm.
  - **Câmera do chão** (`UfcGround.camera_space`, tabela `cameras` do JSON). As câmeras autorais
    foram postas em volta das esperas do original, e as do banco têm outra origem e olham para o
    lado oposto. O jogo leva a câmera para o lugar equivalente, medido por par de esperas: na
    montada a dupla parava a 42% do centro do quadro e agora para a 28%, como as do original.
  - O `BoutSim` sai das finalizações pelos mesmos caminhos (`follow`, `escape_entry`). Equilíbrio
    medido antes e depois com 160 lutas por build (overall 75): 42% a 55% sem o banco, 44% a 58%
    com ele, dentro do ruído de ±8. `clip_lengths.json` ganhou só os clipes novos; ele já estava
    sem 68 do original, que usam a duração padrão, e regravá-lo inteiro mexeria no equilíbrio.
  - As aulas do Learn to Play continuam com o clipe do original (`ground.enabled`).
  - Para refazer: `tools/ant_bank pairs` (Rust, 14 min nesta máquina) →
    `tools/build_ufc1_ground.gd` → `tools/measure_ufc1_ground.gd`. `measure_ufc1_crossing.gd`
    mede o atravessamento na arena e `capture_pair_clip.gd` fotografa um par.
  Regressão em `run_ufc1_ground_tests.gd` e nos testes do `ant_bank`. Conferido por teste, por
  medição e por imagem; ninguém jogou.
- **Kimono: meia temporada com, meia sem** (operador, 27/12/2026: "as animações do BEJJ eu queria
  deixar pro kimono mesmo, jogar kimono no game, meia temporada de kimono e meia temporada sem
  kimono, aí o jogo fica completo"). Onde este guia diz que a IBJJF do jogo é só sem kimono, vale
  este item. UFC BJJ, UFC BJJ Opens e ADCC seguem sem kimono.
  - **Calendário** (operador: "os opens tem com e sem kimono acontecendo em dias diferentes um
    seguido do outro, os slams são os mesmos terminando em junho"). `CareerCalendar.GRAND_SLAMS`: de
    kimono, Europeu (janeiro), Pan (março), Brasileiro (maio) e Mundial (junho, 7 estrelas); sem
    kimono, os mesmos quatro em julho, setembro, outubro e novembro. Fora junho, os meses são
    escolha minha. Todo Open da IBJJF é um fim de semana na mesma cidade, kimono no sábado e sem
    kimono no domingo, e o atleta pode lutar os dois: a semana só fecha depois do segundo
    (`CareerSession.finish_event_week`). O Grand Prix absoluto continua sem kimono, e só resultado
    sem kimono dá convite.
  - **Regras** (operador: "são as mesmas da IBJJF sem kimono menos chave de calcanhar"):
    `ibjjf_gi_open` e `ibjjf_gi_grand_slam` (`BoutRules.GI_RULESETS`, `is_gi`). O filtro é o
    `IbjjfScoring.prohibited`, que nelas tira também `HEEL_HOOKS`, na luta, na simulação e na CPU.
  - **Rankings e prêmios.** A IBJJF tem duas tabelas, sem kimono e de kimono, e cada uma paga o próprio
    prêmio da temporada (operador: "tem para gi e nogi"). A FloGrappling continua com um ranking e um
    conjunto de prêmios (operador: "não tem divisão por kimono ou sem kimono"): a parte da IBJJF nele é
    a média das duas tabelas (`IbjjfRanking.both`), escolha minha.
  - **Roupa** (operador: "um kimono (wagi e calça) preto, um azul e um branco acompanhado de uma faixa
    preta, pode usar o tripo"). Escultura do Tripo (`inputs/gi_models/gi_full.fbx`) assentada sobre a
    base humana por `tools/blender/human_gi.py`, com os pesos e os morphs do corpo
    (`assets/humans/parts/human_gi.res`), e pintada por `gi_textures.py`. O jogador escolhe a cor na
    inscrição (`CareerState.gi_colour`) e o rival veste sempre outra, sorteada pelo nome (`GiWear`).
    Em evento de kimono também vestem kimono os atletas dos outros tatames, do aquecimento e do salão. A
    fita da medalha tem uma versão assentada sobre o wagi (`gi_lace_*.res`,
    `tools/build_medal_laces.gd -- gi`). O pano não tem simulação. Para refazer a peça:
    `~/tools/blender/blender --background analysis/cache/humans/base.blend --python
    tools/blender/human_gi.py -- $PWD/analysis/cache/humans/gi.glb`, depois `godot --headless --path
    godot -s tools/build_human_parts.gd -- "$PWD/analysis/cache/humans/gi.glb"`.
  - **Técnicas** (tabela `GiGroundTable`, medidas em `assets/gi_ground.json`, clipes em
    `motion_extra/gi_ground.res`, carregados só em luta de kimono). Entraram 93 cartas do BeJJ: 47
    movimentos e 46 finalizações. Um movimento que o jogo já tinha guarda comando, custo e regra, e em
    três de cada quatro vezes mostra o clipe do BeJJ (`UfcGround.GI_SHARE`). São 17 finalizações que só
    existem de kimono (`SUBMIT_GI_*`): gola na guarda, meia, cem quilos, montada e costas, Ezequiel, mão de
    vaca, armlock invertido, baseball, relógio, arco e flecha e triângulo pelas costas. O crucifixo
    ficou de fora. Cada clipe de finalização do BeJJ vai da posição à pegada fechada, e
    `tools/build_gi_ground.gd` o corta nos estágios do `StagedHold`: a tentativa, cinco estágios com
    balanço, a volta (o clipe de trás para a frente, só nas `SUBMIT_GI_*`; nas do jogo a fuga é a do
    jogo) e a batida. **A batida é nossa**: o BeJJ não tem nenhuma, e a mão livre de quem perde bate quatro
    vezes. Os encaixes aceitos são mais frouxos que os do UFC Mobile 1 (até 0,45 m no chão e 0,50 m em pé
    no começo, 0,35 m e 0,40 m no fim), com mistura proporcional. Janelas, tempos e a parcela são
    calibração minha.
  - Para refazer: `tools/unity_clips apart` (Rust, ~40 min nesta máquina) →
    `tools/build_gi_ground.gd` → `tools/measure_gi_ground.gd` → `tools/dump_clip_lengths.gd -- gi`.
  - **Atravessamento e tremor.** A separação tirou os corpos um de dentro do outro (média de 3.428 pontos de
    pele no pior quadro para menos de 1), mas é resolvida a cada dois quadros da fonte. O corte toca os
    clipes 1,25 vez mais rápido (duram o dobro dos do jogo, com os corpos na mesma velocidade) e suaviza
    25 ms, então uma mão rápida ainda passa por dentro por um instante. Na arena, com o porte médio
    (`GI=1 … tools/measure_ufc1_crossing.gd`), 132 de 185 clipes ficam abaixo de 40 pontos no pior momento
    e 34 têm um momento com mais de 100 pontos a mais de 2 cm. O pano não entra nessa conta: ele não tem
    simulação e atravessa mais que a pele.
  - Quadros com mão ou pé tremendo (segunda diferença acima de 4 cm): 8,0% no banco do kimono e 8,6% no do
    UFC Mobile 1, em amostras de 11 e 8 clipes, antes da suavização.
  Regressão em `run_gi_tests.gd`, `run_gi_ground_tests.gd` e `run_career_tests.gd`. Conferido por teste,
  por medição e por captura offscreen; ninguém jogou.
- **Fidelidade ao original:** usar animações e dados originais lidos por REA em
  vez de aproximações. Mecânica que o jogo lançado não usa (ex.:
  `SUBMIT_ISOLATION_*`) não se implementa sem pedido.
- **Roster com nomes e países reais** (operador, 25/12/2026, depois de um plano que
  dizia que isto reverte a regra de 19/12/2026: "modifique o nome e a nacionalidade, aí
  traga os reais", "agora você consegue seguir com os nomes e nacionalidade"). Os rivais
  da carreira do `roster.json` (ver **Roster e rankings**) têm o nome do ranking, a
  academia verdadeira e, quando uma ficha diz, o país. De 19/12 a 25/12/2026 o sobrenome
  era trocado ("não com nomes de atletas reais"); onde o guia ainda fala em nome trocado
  ou em nenhum nome real no repositório, vale este item. Em 25/12/2026 o operador
  aprovou aproximar os rostos pelas fotos adequadas das fichas, sem publicar release.
  O corpo continua sorteado. O jogador, os árbitros, os coaches, os corners, os estreantes e o campo gerado das chaves são
  pessoas genéricas da base humana. Nunca citar o técnico Melqui Galvão em nada do
  projeto. Risco de uso de nome e aparência sem autorização aceito por ele; o `NOTICE.md`, o README
  e as duas páginas dizem como pedir a retirada.
  **Scraper** (`tools/roster_scrape`): `real_name` guarda o primeiro e o último nome do
  ranking (o segundo homônimo fica com o nome inteiro). O país vem da nacionalidade do
  Nogipedia e, sem ela, do primeiro país da frase "was born" da biografia do BJJ Heroes
  (lugar de nascimento, não nacionalidade); 68 dos 135 foram lidos e os outros 67
  continuam com bandeira sorteada. O sorteio de estilo ainda usa o nome inventado como
  semente (`game_name`), então estilo, archetype e overall de ninguém mudaram: no
  arquivo só mudaram `name` (135) e `country` (49). Os ids não mudam, e um save em
  andamento só troca os nomes mostrados (não testado com um save de verdade). Nenhuma
  página nova foi pedida aos sites nessa etapa.
  **Rostos do roster** (25/12/2026). Dos 135, 120 têm `look` com os índices e sliders
  do CAF: 50 da primeira rodada (fichas) e 70 da segunda (ver **Segunda rodada**). Dos
  15 sem ajuste, 7 não têm foto, 4 têm resolução baixa, 2 ângulo ruim e 2 erro de
  ajuste acima de 10 px. O sorteio por nome fornece o que falta. A luta
  e o pódio consultam `CareerRoster.look_for` pelo ID da inscrição. A capa da revista
  usa o jogador. O gerador preserva o ajuste se ID e nome coincidirem.
  As fotos, medições e a revisão ficam em `analysis/cache/roster/`, fora do git.
  O scraper grava `profiles.tsv`. Na raiz, `python3 tools/roster_scrape/photos.py`
  lê só as imagens das fichas em cache. Rode `godot --headless --path godot -s
  tools/export_roster_presets.gd -- "$PWD/analysis/cache/roster"` e
  `.venv-face/bin/python tools/roster_scrape/faces.py` com o processador local.
  O ajuste usa 50 pontos, perspectiva aproximada e regularização de 4000.
  Confira nome completo, enquadramento, tom, barba e corte antes de copiar as escolhas
  de `fits.json` para `review.tsv` no formato de `tools/roster_scrape/apply_faces.py`.
  Esse script atualiza o roster e grava `results.tsv`. A folha sai com Xvfb e
  `-s tools/roster_sheet.gd -- /tmp/roster.png`. Dourado indica ajuste por foto.
  O erro mede o encaixe com a distância entre os cantos externos dos olhos normalizada
  para 130 px. O operador avaliou que os rostos não se parecem com os atletas.
  O controle `jaw` não desloca nenhuma das 50 âncoras. Os presets 4, 7 e 9
  concentram 40 dos 50 ajustes. Não usar erro de reprojeção como prova de semelhança.
  **Fotos faltantes** (25/12/2026). Preferir Rust nas ferramentas novas.
  `cargo run --manifest-path tools/roster_scrape/Cargo.toml -- --missing`
  consulta as fichas da IBJJF pelo ranking em cache e descarta a silhueta padrão.
  Aceita `--offline` e `--inbox DIR` para fotos locais com o ID como nome.
  Em `analysis/cache/roster/`, `search.tsv` opcional traz ID, nome, página e URL
  direta da imagem, separados por tabulação. `rejected.sha256` lista um hash por linha.
  `extra.tsv` alimenta o ajuste local. Rode a busca offline após o ajuste para atualizar
  `open-mat-faltantes.csv`. Foram 14 candidatas e 71 pendentes.
  **Segunda rodada** (operador, 25/12/2026: "pode implementar os que faltam", "procurar
  uma lib que reconhece pontos faciais, mapea-los e tentar adaptar no eos com makehuman").
  Ele trouxe `fotos-fontes.csv` e a pasta `open-mat-fotos` (131 fotos para 66 IDs);
  `--missing --inbox DIR` confere ID e nome, copia para `photos/inbox` e grava
  `inbox.tsv`. `excluded.tsv` (ID, motivo) tira `heavy_06` e `ultraheavy_13`, de
  confiança baixa. O `faces.py` agora tira a pose do EOS (`eos_fit`) e compara os 17
  pontos do contorno da mandíbula com a borda da malha projetada; `jaw` saiu de zero
  nos 70 novos (de −0,23 a 0,61). Os 50 primeiros ficaram como estavam, e o ajuste só
  refaz fotos de `extra` e `inbox`. Nos 70, os presets 7 e 9 ainda somam 49. A folha
  nova não foi avaliada pelo operador: a semelhança continua sem prova.
  **Terceira rodada** (operador, 25/12/2026: "podemos fazer melhor, temos que buscar uma
  lib", "ajustar o cabelo melhor, o tom de pele, e a cor dos olhos"). Onde este item
  contradiz as duas rodadas, vale este: todos os atletas com foto foram refeitos, e o
  `review.tsv` agora é escrito pelo `faces.py` (uma linha corrigida à mão continua
  valendo; a revisão anterior ficou em `review-v1.tsv`, `fits-v1.json` e
  `roster-v1.json` no cache). **Rosto**: os 468 pontos da malha do MediaPipe Face
  Landmarker, cada um preso a um triângulo da cabeça pelo render neutro
  (`dense.npz`, feito como o `anchors.py`), no lugar das 50 âncoras; lábios pesam
  0,3 e a regularização caiu de 220 para 90. O EOS só dá a pose. **Cabelo e pele**: o
  segmentador `selfie_multiclass_256x256` do MediaPipe (em
  `analysis/cache/roster/models/`, endereço no topo do `grooming.py`) separa cabelo e
  pele do rosto. O corte é o de silhueta mais próxima entre cortes retos, degradês,
  cachos e afros (`CUTS`); tranças, twists e dreads só diferem na textura e só entram
  à mão. Couro cabeludo mais escuro que a bochecha conta como cabelo raspado curto. A
  biblioteca de silhuetas estava 1,66 m fora do lugar nas rodadas anteriores (todas as
  máscaras vazias). **Tom**: ITA da bochecha, mediana das fotos do atleta, mais 10 pela
  luz das fotos, comparado ao ITA de cada preset em cada tom medido no render do jogo
  (`roster_sheet.gd -- calibration.png calibration`, depois
  `faces.py --calibrate`); foto sem cor não vota. **Olhos**: cor lida no anel da íris
  (`look.eyes`, chave de `CafProfile.EYE_NAMES`, aceita por `RivalBody`); deu
  castanho nos 117, e os presets de olho azul deixaram de valer para eles. **Barba**: o
  quanto bigode, queixo e o lado mais claro do maxilar são mais escuros que a maçã do
  rosto; bigode e cavanhaque sozinhos só quando inequívocos. Loiro platinado conta como
  loiro, não grisalho. `roster_sheet.gd -- saída.png analysis/cache/roster/crops` põe
  a foto usada ao lado de cada rosto. Limites, pesos e o +10 são calibração minha.
  Fotos repetidas em dois IDs (provável mesmo atleta nas duas listas, não confirmado):
  Lukas Freitas e Lukas Pessoa, Luis Huamani e Gerardo Martin, Chris Tran e Christopher
  Tran, Bernardo Mastrangelo e Bernardo Albuquerque. A foto de Liam White parece ser de
  outra pessoa. MICA (FLAME) reconstrói a forma por identidade a partir de uma foto, mas
  pede cadastro do operador no site do FLAME e não foi usado.
  **Quarta rodada** (operador, 25/12/2026: "alguns sem barba estão saindo com barba,
  claramente alguns negros saindo só com bronzeado", "rosto mais fino e novos sem barba
  como o cole abate que estão saindo como um homem de meia idade", "se precisar buscar
  mais libs"). Onde este item contradiz a terceira rodada, vale este. O `grooming.py`
  ganhou o `Reader`: CLIP ViT-B/16 em ONNX (`Xenova/clip-vit-base-patch16` do Hugging
  Face, em `analysis/cache/roster/models/clip/`; `onnxruntime` e `tokenizers` no
  `.venv-face`) responde sobre o recorte do rosto que barba, que tipo de cabelo e que
  origem (`QUESTIONS`). **Cabeça**: o ajuste deixou de escolher entre os 12 presets
  pelo erro de reprojeção (9 e 7 levavam 110 dos 117). A origem lida escolhe a família
  (`HEADS`: africana 1 e 5, asiática 2 e 6, as demais 0, 7, 9 e 11), e as peles de
  meia-idade (3, 8, 10) só entram com 35 anos ou mais pelo `born` do roster. As peles
  africanas do jogo começam em ITA −25: a cabeça africana só entra com tom abaixo de 0,
  e o atleta negro de pele mais clara fica numa pele clara pintada de marrom
  (`BROWN`). **Sliders**: o ajuste puxava todo mundo para o mesmo lado (cabeça larga,
  maxilar pesado, nariz curto), o que envelhecia os rostos; `level` tira a mediana de
  cada slider, e fica só a diferença de cada atleta para os outros. **Barba**
  (`beard_choice`): o CLIP diz o tipo e as zonas dizem se a pele ali é escura; na
  dúvida fica sem barba, porque a barba rala do jogo já parece barba (65 sem barba, 38
  rala, 13 cheia, 1 cavanhaque). Cabelo loiro em pele morena tira a barba, porque
  cabelo e barba têm uma cor só. **Cabelo**: o CLIP escolhe a família (reto, cacheado,
  comprido, tranças, dreads) e a silhueta o corte dentro dela. Dois IDs podem usar a
  mesma foto (`apply_faces.py` não recusa mais); Emilio Rodriguez e Emilio Hernandez
  entram na lista dos prováveis repetidos. Contra a minha leitura de 60 fotos: barba
  cheia quase sempre certa; ainda erram bigode fino (Lukas Freitas, Wallisson Souza),
  cavanhaque (Kennedy Maciel, Ismael Lima) e alguns barbeados com barba rala. Limites
  são calibração minha; a folha não foi avaliada pelo operador.
  **Quinta rodada** (operador, 25/12/2026, com uma lista de correções atleta por atleta:
  "está ficando melhor, refaça, mas eu não estou sentindo o rosto mudar, você tem que
  encontrar uma ferramenta que mapeie isso em pontos onde o EOS consegue agir juntamente
  ao makehuman assim como uma scan face"). Onde este item contradiz os anteriores, vale
  este. **Mesma pessoa** (confirmado por ele): Lukas Freitas e Lukas Pessoa, Bernardo
  Mastrangelo e Bernardo Albuquerque, Kleber Barbosa e Kleber Alves. O `roster.rs`
  tem a tabela `SAME_PERSON` (com Nico Maglicic) e `REPLACEMENTS`: fica a primeira
  entrada, e a vaga da segunda vai para o próximo do ranking com ID novo
  (`rooster_16` Samuel Marquez, `lightfeather_16` Matheus Machado,
  `lightfeather_17` Takashi Oguro, sem foto), para ninguém herdar resultado nem rosto
  de `rooster_03`, `lightfeather_08` e `lightfeather_12`. Os outros pares de foto
  repetida seguem sem confirmação. Felipe Pena é o Preguiça (olhos castanhos).
  **Forma do rosto**: `faces.py` tira de cada foto os coeficientes de forma do EOS sem a
  expressão (`identity`), e `carried` os leva aos sliders como o Face Scan leva um
  scan: a média do EOS é posta sobre a cabeça-base pelas âncoras iBUG, cada vértice do
  rosto recebe o deslocamento do vértice EOS mais próximo e os morphs do MakeHuman são
  ajustados a esse campo em 3D. De uma foto só o EOS move pouco (sliders de ±0,05) e só
  concorda com o ajuste denso em oito sliders (`AGREED`: largura, altura e volume da
  cabeça, olhos, boca, queixo; correlação de 0,2 a 0,5); nesses os dois votam, nos
  outros vale o denso. `spread` (no lugar do `level`) transforma cada slider em
  desvios-padrão do atleta em relação aos outros vezes `GAIN` 0,35: o rosto mais
  largo do roster fica largo no jogo. É um exagero deliberado, não uma medida. A âncora
  do EOS sobre a cabeça-base erra 12 mm em média, não investigado.
  **Barba de outra cor**: `look.beard_color` (índice de `CafProfile.HAIR_COLORS`,
  `HumanAppearance.beard_color` e `strand_color`), para cabelo descolorido com barba
  preta; a raiz pintada na pele usa a cor da barba. Cabelo loiro em pele morena ganha
  barba preta sozinho. **Correções à mão**: `tools/roster_scrape/face_overrides.tsv`
  (ID, nome, `chave=valor`), aplicado pelo `apply_faces.py` por cima do ajuste e
  também em quem não tem foto; as 16 linhas são o que o operador apontou (as três
  últimas no mesmo dia: Takashi Oguro é japonês, Windson Torres e Jozef Chen têm cabelo).
  `country=` nessa planilha troca a bandeira sorteada da linha do roster. O jogo só tem
  um bigode, grosso: o "bigode fininho" de Kleber Barbosa e de Lukas Freitas sai como
  ele. São 121 com `look`, 114 deles refeitos pela foto nesta rodada. A folha desta rodada não
  foi avaliada pelo operador.
  **Sexta rodada: MICA no lugar do EOS** (operador, 25/12/2026: "para o roster não
  vamos usar o EOS, vamos usar esse MICA"; ele fez o cadastro no FLAME e baixou o FLAME
  2020). Onde este item contradiz a quinta rodada (`identity`, `AGREED`, `spread`),
  vale este. O MICA (github.com/Zielon/MICA, licença de pesquisa não comercial, sem
  redistribuição) fica em `~/tools/MICA`, fora do repositório, com ambiente próprio
  (Python 3.9, torch 1.13 de CPU, `onnxruntime` 1.19) e `demo.py` e
  `micalib/models/mica.py` trocados para CPU (`map_location='cpu'`); os pesos
  `mica.tar` trazem a base de forma do FLAME 2020 (conferido contra o
  `generic_model.pkl`). `faces.py --mica` escreve as fotos aceitas em
  `analysis/cache/roster/mica/in`; no MICA, `python demo.py -i …/mica/in -o …/mica/out
  -a …/mica/arc` (9 s por foto, 166 fotos de 114 atletas). `carried` lê a malha de
  cada foto, tira a mediana por atleta, põe o atleta médio sobre a cabeça-base por um
  mapa afim das âncoras iBUG e ajusta os morphs à diferença de cada um para a média,
  vezes `GAIN`. O ajuste denso segue escolhendo a cabeça e o EOS só dá a pose. Medido:
  fotos do mesmo atleta a 1,25 mm uma da outra (mediana), atletas diferentes a 2,28 mm;
  da diferença de 1,1 mm para a média, os sliders deixam 0,76 mm sem reproduzir.
  **Forma por vértice** (operador, mesmo dia, sobre a folha só com sliders: "todos eles
  ainda estão semelhantes", "pode continuar o desenvolvimento, só agradecer eles e
  colocar no notice"). O que os sliders não reproduzem vira um `FaceResidual` por
  atleta, como o do Face Scan: `godot/assets/career/faces/<id>.bin` (114 arquivos,
  5 MB), alisado, zerado nas pálpebras e onde as duas cabeças não se encontram, com teto
  de 6 mm (`CEILING_M`; sobrancelhas e cílios são peças à parte e não acompanham a
  pele). `look.residual` no roster é o ID; `RivalBody` só o aceita se o arquivo
  existir, e `HumanLooks.for_character` o põe em `residual_file`. A pasta entra no
  executável pelo `RawFiles.FOLDERS`. Com `GAIN` 1,5 o deslocamento médio era de
  0,6 mm e a folha não mudava; com 3,0 os rostos se separam (queixo fino, mandíbula
  larga) sem deformação que eu tenha visto na folha de frente. É uma caricatura de três
  vezes a diferença medida, calibração minha. MICA e FLAME estão no `NOTICE.md`, no
  README e nas duas páginas, com agradecimento; a geometria derivada vai no repositório
  por decisão dele. Conferido pela folha de frente e por teste; de perfil, com as
  sobrancelhas de perto e numa luta não foi visto.
  **Atletas pedidos por nome** (operador, 25/12/2026: "adicione esses atletas ao
  roster", com oito fotos; academias corrigidas por ele: Diogo Reis na AGR Jiu-Jitsu,
  Mica Galvão na Thyago Martins BJJ Academy, Fabricio Andrey na Alliance). Sete não
  estão em nenhum dos dois rankings e entram pela tabela `EXTRAS` do `roster.rs`,
  depois dos quinze da categoria, com IDs de 20 em diante, sem tirar ninguém: Mikey
  Musumeci (`lightfeather_20`), Diogo Reis, Gabriel Sousa e Fabricio Andrey
  (`feather_20` a `22`), Kade Ruotolo e Mica Galvão (`middle_20`, `21`) e Tye
  Ruotolo (`mediumheavy_20`). São 142 atletas, e onde o guia diz 135 ou 15 por
  categoria, quatro categorias têm mais. Categoria, posição equivalente (overall 84 a
  89), academia de Musumeci, Sousa e dos Ruotolo, país e ano de nascimento da tabela são
  escolha minha, de memória; cartel e estilo vêm das fichas do Nogipedia e do BJJ
  Heroes. O Nogipedia dava 2022 como nascimento de Diogo Reis: ano fora de 1970 a 2010
  não vale. Diego Pato já era `feather_06` e só ganhou a foto. As fotos dele entram
  pelo `inbox.tsv`; os oito têm rosto ajustado e forma do MICA (122 arquivos em
  `faces/`). Mikey Musumeci sem barba e Mica Galvão de cabelo preto são correções
  minhas em `face_overrides.tsv`. Um save em andamento não foi testado com o roster
  maior.
  **Mesma foto, mesma pessoa** (operador, 25/12/2026: "vinicius gazola e vinicius
  trator são a mesma pessoa, quem usa a mesma foto é a mesma pessoa lembre-se disso").
  Vale como regra: dois IDs com a mesma foto são juntados sem perguntar. Entraram em
  `SAME_PERSON` os sete pares que dividiam foto (fica o primeiro): Vinicius Gazola e
  Trator, Emilio Rodriguez e Hernandez, Elder Hernandez e Cruz, Luis Huamani e Gerardo
  Martin, Chris e Christopher Tran, PO e Pierre-Olivier Leclerc, Wallisson Souza
  (meio-pesado) e Oliveira (pesado). A vaga vai para o próximo do ranking com ID novo
  (`ultraheavy_16` Lucas Montalvão, `feather_16` Marco Mendes, `superheavy_17`
  Declan Moody, `rooster_17` Weslei Costa, `rooster_18` Osamah Almarwai,
  `light_16` Natan Sap, `heavy_16` Iago Duarte, todos sem foto), e ninguém mais
  mudou de ID. `REPLACEMENTS` agora diz qual dos próximos da fila ocupa cada vaga: o
  pena pula Cole Abate, que é o primeiro do leve. Everton Teixeira e Everton Teixiera
  não dividem foto e seguem separados. Os pares "sem confirmação" dos itens acima estão
  resolvidos por esta regra. São 142 atletas, 115 com forma do MICA.
  Nicholas e Nico Maglicic são o mesmo atleta, confirmado pelo operador.
  Nicholas mantém `superheavy_07`. Andre Faria ocupa a vaga com `superheavy_16`
  para não herdar os resultados do antigo `superheavy_13`.
  **Tom de pele lido errado** (operador, 26/12/2026: "ethan crelinsten é branco e ele está
  como pessoa negra no roster", e "sim" para corrigir mais cinco). O `ita` toma luz
  colorida, sombra ou foto escura por pele escura, e o tom não olha o leitor de origem, que
  dava no máximo 0,07 para africano nos seis. `skin_shade` em `face_overrides.tsv`: Ethan
  Crelinsten, Loris Zanolini e Daniel Schuardt em 2; Marlon Tajik e Bebeto
  Oliveira em 3 (antes 5; para João Rocha, ver o item seguinte). Escolha minha pela foto de luz mais neutra de cada um,
  conferida por captura offscreen da cabeça ao lado da foto, não numa luta.
  **Os dois João** (operador, 26/12/2026: "esse da foto é o João Gabriel mesmo, deixe só
  ele, se existir a foto do João Pedro que não use a do joão gabriel aí sim tem que por o
  joão pedro no roster"). O ranking da IBJJF lista João Pedro Nicolite Rocha, e o scraper
  casava a ficha do Nogipedia só pelo primeiro e último nome: `superheavy_03` misturava os
  dados e as fotos dos dois. Agora `superheavy_03` é João Gabriel Rocha (Soul Fighters, no
  jogo "João Rocha"; tabela `INSTEAD` do `roster.rs`, com a página dele no BJJ Heroes) e
  João Pedro entrou como `superheavy_20` ("João Nicolite", Caio Terra, nascido em 2002, na
  tabela `EXTRAS`), porque o BJJ Heroes tem uma foto só dele. `nogipedia_slug` recusa a
  página de quem tem outro nome do meio; nos 282 nomes dos dois rankings só o João Pedro
  mudou de página. Cada rosto sai da cabeça do MICA (FLAME) da própria foto. A foto do João
  Gabriel no BJJ Heroes ficou de fora (gritando, erro de 11,6 px). O tom 3 que ele tinha era
  da foto do João Pedro; o dele é 2. Cabelo e tom do João Pedro são correção minha pela
  foto, porque o ajuste o deixou ruivo e claro. Nenhum outro atleta mudou. São 143 atletas,
  116 com forma do MICA, e cinco categorias têm mais de 15. Um save em andamento não foi testado.
- **CAF:** só rash guard e short (sem luvas, caneleiras, tatuagens);
  customização peça por peça como o original; o estilo de luta vira
  *archetype* de grappling. O CAF avulso edita só identidade e aparência:
  atributos, divisão, OVERALL e cartel só existem na carreira.
- **Carreira:** calendário cheio (3–4 eventos/mês). Inscrição gratuita desde
  23/12/2026. O desgaste em energia e fadiga aparece antes de confirmar.
  Na semana de evento o camp vem antes do fight day.
- **Traits:** nenhum na montagem; nível I comprado com Mat Coins (era SP até 16/12/2026); II e III sobem só
  fazendo a ação em luta oficial; 3 níveis; no máximo 5 equipados; requisito de
  nota; a IA também tem traits.
- **Realismo de nível pro:** maioria das lutas por pontos, ~45% de
  finalizações, ~5 pontos por luta, margem mediana ~4; todo archetype entre
  35% e 65% contra o campo (`godot/tools/sim_matchups.gd`, regressão em
  `run_traits_tests.gd`). Ajuste a tabela de archetypes redistribuindo pontos
  dentro do estilo (overall fica 60).
- **Montagem da carreira estilo NBA 2K:** notas em colunas verticais
  (`CafRatingColumns`), sem tabelas de texto miúdo; peso e altura pelo pad de
  composição (X = peso, Y = altura); a divisão segue o peso; TRAIT com ícone.
- **Controle, teclado e mouse** (operador, 19/12/2026: "adicione controles para teclado +
  mouse ou só teclado, eu quero que o teclado tenha uma experiência maneira também,
  adicione os glyphs e mais"; até então era só controle, e o teclado era ignorado).
  `KeyboardPad` traduz teclas e mouse em eventos de um controle virtual (aparelho 14), e
  todo o resto do jogo continua lendo controle. Padrão (calibração minha): WASD = LS, IJKL =
  RS, setas = direcional, Espaço ou Enter ✕, Backspace ○, R □, T △, Q L1, U R1, E L2, Shift
  R2, F L3, G R3, Esc OPTIONS. Com mouse: na luta ele fica preso e é a mão direita (mover =
  RS, botão esquerdo R3, direito R2, roda RS ↑ ↓; na disputa de finalização a posição do
  mouse segura o RS); nos menus é ponteiro (passar por cima foca um botão, clique ✕, botão
  direito ○, roda ▲ ▼). Esc é sempre OPTIONS, e não ○, porque a carreira usa OPTIONS para
  salvar e sair. OPTIONS → TECLAS (`KeyBindingsPanel`) troca qualquer tecla ou botão do
  mouse (△ volta ao padrão; tecla repetida troca de lugar com a outra), salvo em
  `options.cfg` (`[keys]`, `[mouse]`). `GamePreferences.device` segue o último aparelho
  usado e troca os glifos na hora; sem controle ligado o jogo abre em teclado + mouse.
  `KeyGlyphs` desenha as teclas e o mouse em SVG na hora (traços, sem fonte) como
  `pad_keyboard/` e `pad_keyboard_mouse/`, com os mesmos nomes de arquivo dos outros
  conjuntos, e acompanha o remapeamento. O teclado de tela aceita digitação. Regressão em
  `run_keyboard_tests.gd`. Conferido por teste e por captura offscreen da tela de teclas e
  dos prompts; ninguém jogou uma luta, uma finalização nem um camp com teclado e mouse.
  Todo prompt continua escrito com os símbolos do DualSense e desenhado pelos glifos do
  projeto (`PadGlyphs`, `tools/build_pad_glyphs.py`),
  nunca com letra de fonte. **Glifos de Xbox** (operador, 17/12/2026: "coloque
  glyphs de xbox também, deixe no options ou reconheça qual joystick está no
  momento"; até então era só PlayStation): `assets/ui/pad_xbox` tem os mesmos
  arquivos com A B X Y, LB RB LT RT e os cliques do analógico como LS e RS num
  aro duplo. `GamePreferences` escolhe o conjunto pelo nome do controle que
  apertou um botão por último (`pad_style`: nome com xbox, xinput ou microsoft)
  e redesenha o que já está na tela (`PadGlyphs.restyle`); OPTIONS → ÍCONES DOS
  BOTÕES fixa AUTOMÁTICO, PLAYSTATION ou XBOX (`display/pad_icons`). No código
  e nos textos o prompt continua com os símbolos do DualSense. Regressão em
  `run_presentation_tests.gd`. Conferido por teste e pela imagem dos glifos;
  nenhum controle de Xbox foi ligado.
- **Controle pelo celular** (24/12/2026). OPÇÕES → CONTROLE PELO CELULAR
  inicia o `PhonePad` em um endereço IPv4 privado do computador. Use uma rede
  de confiança, pois HTTP e WebSocket locais não têm criptografia. O QR é gerado
  no jogo (`PhoneQr`) e leva uma chave aleatória da sessão. Abra no Chrome do Android ou no
  Safari do iPhone na mesma rede, vire o telefone e teste os dois analógicos na tela de pareamento.
  VOLTAR mantém o celular pareado. DESCONECTAR CELULAR fecha as duas portas e
  invalida o QR. O controle é o aparelho virtual 15, com os mesmos comandos do
  DualSense. A página `godot/assets/phone/controller.html` entra pelo addon
  `raw_files`. O curso radial é fixo em pixels CSS. LS tem zona morta de 5 px
  e curso de 45 px. RS usa 4 e 36 px. Considerando a quantização dos eixos, a
  caminhada começa em 13–14 px, R2 + RS reverte em 20–21 px e o gesto de
  transição dispara em 28–29 px. Testes em `run_keyboard_tests.gd` usam a
  interface de loopback. TELA CHEIA usa a API do navegador quando disponível.
  No iPhone, o botão orienta a adicionar o controle à Tela de Início.
  O atalho usa a porta HTTP 41357 e um código de seis dígitos, válido só na
  tela de pareamento. O código muda após cinco erros e expira ao conectar.
  **Controles por tela (26/12/2026).** MENU amplia o direcional e os botões de
  ação. LUTA reserva uma área para cada polegar. O ponto de toque vira o centro
  do analógico até levantar o dedo, mesmo se o arrasto sair da área. ○ fica no
  meio. COMPLETO recupera os centros fixos e todos os botões. As aulas começam
  com o direcional disponível e permitem escolher LUTA. Telas que precisam de
  botões e analógicos juntos entram no grupo `PhonePad.FULL_CONTROLS`.
  A troca de disposição solta os comandos. O servidor envia o contexto e a opção
  de vibração por WebSocket ao parear e quando mudam. Em navegador compatível,
  há toques breves ao pressionar, um pulso no bloqueio e dois na reversão.
  A página nova foi conferida em seis tamanhos no Chromium, em português e
  inglês, com multitoque e vibração simulados. A resposta em aparelhos físicos
  ainda não foi medida.
- **Fidelidade total, alvo Mac M4 (06/12/2026):** gráficos e física
  completos, mirando Apple M4 ou superior (60 FPS estáveis em 1080p, medidos
  pelo operador no Mac); a Iris Xe deixa de ser o limite. O controle segue o modo Amateur do original com os ajustes
  de grappling descritos abaixo. O gabarito de cada sistema é o original rodando (UFC3ReX), capturado
  da memória enquanto o operador joga no Windows.
- **Qualidade acima de tamanho:** o tamanho do jogo não importa. Teste
  passando não é jogabilidade validada.
- **Responder só ao que foi pedido.** Não propor planos ou próximos passos sem
  pedido; perguntar só quando a decisão é do operador e bloqueia o trabalho.

## Como trabalhar

- Separe observação, inferência e lacuna. Pseudocódigo não é o código original;
  análise estática não prova execução. Registre endereço, recorte REA e ID de
  evidência quando a regra vier do original.
- **Validação visual** é do operador no Windows. Para conferir UI sem abrir
  janela na máquina dele, use captura offscreen no Linux:
  `xvfb-run -a -s "-screen 0 1920x1080x24" godot --path godot --rendering-driver opengl3 --resolution 1920x1080 -s <script>.gd`
  (script no scratchpad que monta a tela e salva
  `root.get_texture().get_image()`). Luz e aparência 3D só no Windows, e
  pergunte antes.
- Para revisar as telas e o HUD no Impeccable, rode
  `OPEN_MAT_IMPECCABLE=/caminho/impeccable tools/ui_bridge/audit /tmp/open-mat-audit`
  com um destino vazio. O Godot instancia os estados em inglês e português.
  A ponte Rust gera o índice HTML, a geometria e o relatório do detector.
  Desenhos de `_draw()` e o fundo 3D exigem conferir a imagem nativa.
  Para converter o HTML editado de volta, rode
  `cargo run --manifest-path tools/ui_bridge/Cargo.toml -- to-godot tela.html godot/ui/nova.tscn res://ui/nova.gd`.
  A saída é uma cena com controles, geometria, foco direcional e um sinal
  para as ações declaradas em `data-action`. O formato usa CSS inline e
  preserva a lógica de jogo nos scripts do Godot.
- **Captura no Windows** (`Godot_v4.7.2-stable_win64_console.exe`): `VkResult
  -2` = Windows sem memória porque o WSL segura cache. Confira a memória livre
  e peça ao operador para liberar (`wsl --shutdown` ou `drop_caches`).
- **Blender** só headless: `~/tools/blender/blender --background --python
  <script>` (4.2.23 LTS Linux, SHA-256 oficial conferido em 07/12/2026;
  `~/.local/bin/blender` aponta para um Windows que não existe mais).
- Armadilhas do Godot 4.7.2: constante `Array[PackedInt32Array]` devolve lixo
  ao ser lida (ver `ContactPairs.GROUP_PARTS`); `class_name` novo só entra no
  cache depois de um import (`./tools/godot_test` faz isso).

### Fluxo de desenvolvimento

1. Localize a entrada real do recurso, seus testes e os geradores dos
   assets envolvidos. Quando o comportamento vier do original, consulte o
   recorte em `analysis/` e use a captura em execução para confirmar a regra.
2. Leia as skills que cobrem a tarefa (ver **Skills do projeto**). Prefira
   os MCPs disponíveis para inspecionar o projeto e executar operações que
   eles suportam. Faça alterações persistentes pela fonte do recurso, seja
   código, cena ou gerador versionado. Confira o diff de cenas salvas pelo MCP.
3. Rode a suíte afetada e a medição do subsistema, quando houver. Para
   alterações que cruzam sistemas, use `./tools/test`. Confira a versão em
   `godot/ENGINE_VERSION` também antes da suíte isolada. Verifique o resumo
   da suíte e o log de erros. Em mudanças de interface, confira o foco pelo
   controle e os estados em português e inglês. Registre quais verificações
   foram automatizadas e quais dependem do operador.

**MCP do Tripo** (operador, 09/12/2026). Todo modelo 3D novo é gerado
pelo MCP do Tripo: modelo por texto ou imagem, textura nova sobre um
modelo existente (`tripo_texture_model`), rig e exportação. O mesmo MCP
gera e amplia imagens. Use uma chave de idempotência estável por intenção
e guarde a fonte exportada em `inputs/`. O GLB exportado pelo Tripo usa
`EXT_meshopt_compression`, que nem o Blender fixado nem o Godot 4.7 leem.
Exporte FBX com texturas embutidas e converta com um script de
`tools/blender/`.
**Humanos** (operador, 09/12/2026). Lutador, árbitro, coach e corner saem
todos da base humana (ver **Create A Fighter**), e não do Tripo. A torcida
continua sendo a do original.

**MCP do Godot.** Use `godot/` como diretório do projeto. Prefira
`get_godot_version`, `get_project_info` e `get_uid` para conferir versão,
projeto e referências específicas. As operações de cena servem para cenas
editadas diretamente. Para cenas geradas, execute o gerador correspondente.
`run_project` e `launch_editor` abrem janela. Use-os quando a execução
gráfica estiver autorizada e encerre com `stop_project` a instância de jogo
que o MCP abriu após colher o log. Para testes, simulações e medições, use
os comandos headless deste guia. Corrija UIDs no menor escopo possível.

**MCP do Blender.** Quando houver uma sessão gráfica autorizada e já
conectada, prefira o MCP para inspecionar a cena, a malha e o rig, e para
experimentar em uma cópia de trabalho. O addon exige uma sessão gráfica.
Para o fluxo headless do projeto, faça a alteração reproduzível em
`tools/blender/`, rode o Blender fixado e compare o GLB importado no
Godot. Em corpo, roupa ou cabelo, confira os encaixes, pesos, binds e
deformação nos clipes existentes com as medições do CAF.

### Ferramentas da Godot Asset Store

Debug Drawer 1.0.1, RunSheet 0.1.0 e Camera Composition Tools 1.0.0
estão em `godot/addons/`. O Debug Drawer é uma GDExtension carregada na
importação. Instancie `DebugDrawer` nas cenas de diagnóstico que precisam
desenhar formas. RunSheet e Camera Composition Tools estão habilitados como
plugins do editor. A barra do RunSheet pode criar um plano de exemplo.
O menu de guias do Camera Composition Tools aparece nos controles do
viewport 3D.

Avalie addons em uma cópia isolada quando houver um caso de uso. Confira
licença, versão, arquivos adicionados e compatibilidade com o Godot fixado e
com as plataformas do projeto antes de incorporar uma dependência.

| Ferramenta | Aplicação no Open Mat |
| --- | --- |
| [Debug Drawer](https://store.godotengine.org/asset/flown/debug-drawer/) | Desenhar alvos do ragdoll e pontos de contato sobre a luta em uma cena de diagnóstico. As medições em `godot/tools/` continuam fornecendo os números. |
| [RunSheet](https://store.godotengine.org/asset/tamas7878/runsheet/) | Comparar tempo de quadro, física e draw calls ao variar densidade da torcida ou sombras. O autor testou no Windows com Godot 4.6. O uso no M4 com 4.7.2 precisa de confirmação. |
| [Camera Composition Tools](https://store.godotengine.org/asset/cb-games/camera-composition-tools/) | Conferir guias de enquadramento em 16:9 no editor para fotos de arena e cenas de apresentação. Em luta, mantenha as tomadas autorais do original. |

O [GdUnit4](https://store.godotengine.org/asset/mikeschulze/gdunit4-unit-testing-framework/)
oferece parametrização e relatórios de CI. As suítes atuais já rodam em
headless e são a primeira opção para regressões do jogo.

## Desempenho e sensação de controle

Síntese temática dos quatro livros em `Downloads/books` (26/12/2026).
As aplicações ao Open Mat são hipóteses para discussão.

### Game Engine Architecture — Jason Gregory, 2ª edição

- §§ 2.3 e 9.8. Use perfil hierárquico para localizar trabalho de CPU e compare
  com o tempo de GPU e de apresentação. Tempo do quadro, tempo por tick e número
  de ticks por quadro medem coisas diferentes. A 60 FPS o intervalo é 16,67 ms.
  Mediana descreve o quadro típico. Percentis altos e a sequência de quadros
  expõem travadas, inclusive na entrada, mudança de câmera e pódio. CPU e GPU
  podem trabalhar sobrepostas, então seus tempos não se somam diretamente.
- Cap. 6. Memória tem custo de alocação, fragmentação e acesso. Agrupar dados
  percorridos juntos ajuda o cache. Reusar buffers pode reduzir picos em caminhos
  frequentes. Um cache também tem custo de memória e invalidação.
- Cap. 7 e § 15.4. Carregamento seletivo limita o conjunto residente. Streaming
  distribui leitura e preparação ao longo do tempo, mas o custo de ativação e
  envio à GPU ainda pode aparecer no quadro. No Open Mat, a escolha da arena e
  a sequência caminhada–luta–pódio dão pontos previsíveis para preparar recursos.
  Isso diz respeito a travadas de transição e memória residente.
- Cap. 9. Simulação com passo fixo e apresentação têm cadências próprias.
  Atraso pode acumular ticks, que aumentam o custo do quadro atrasado. O projeto
  já observou isso na IBJJF e deslocou poses de staff e corners para a apresentação.
- § 10.2.8. Culling pelo frustum descarta volumes fora do quadro. Oclusão descarta
  objetos tapados mesmo dentro dele. PVS guarda um conjunto conservador por
  região, e portais restringem a visibilidade através de aberturas. LOD reduz
  detalhe do que ainda aparece. Lotes reduzem chamadas de desenho, mas um lote
  muito grande pode ficar visível por causa de uma única parte. Sombras e reflexos
  podem precisar de objetos que a câmera principal não vê.
- Caps. 11 e 12. Amostragem e mistura de animações, atualização de esqueletos e
  colisão têm custos próprios. A frequência de poses decorativas é uma alavanca
  independente da frequência de contatos e decisões da luta. Reaproveitar
  recursos reduz duplicação, com atenção a estado e pose de cada instância.

### Game Programming Patterns — Robert Nystrom

- Caps. 2–7. Command trata a ação como dado, Flyweight compartilha dados comuns,
  Observer publica mudanças, Prototype produz instâncias de um modelo, e State
  delimita comportamentos por estado. Singleton simplifica acesso global ao
  custo de dependências ocultas. O controle virtual e os recursos compartilhados
  do projeto já ilustram parte dessas ideias.
- Caps. 8–10. Double Buffer publica um estado completo depois da atualização.
  Game Loop separa o ritmo da simulação do desenho e Update Method organiza o
  trabalho por entidade. Entidades decorativas podem ter cadência própria.
- Caps. 11–16. Bytecode e Type Object deslocam comportamento ou tipos para
  dados. Subclass Sandbox restringe as operações disponíveis às subclasses.
  Component compõe capacidades, Event Queue separa produção e consumo no tempo,
  e Service Locator esconde como se obtém um serviço. Uma fila acrescenta
  latência e pode mudar a ordem percebida. A decisão de luta tem dependências de
  tempo diferentes de uma reação de arquibancada ou atualização de interface.
- Caps. 17–20. Data Locality agrupa dados percorridos juntos. Dirty Flag adia
  recomputação até o dado mudar e o resultado ser necessário. Object Pool reutiliza
  um conjunto com capacidade e política de saturação definidas. Spatial Partition
  reduz buscas por vizinhança ao custo de manter o índice. Candidatos no Open Mat
  são buffers temporários em rotinas medidas, aparência derivada do CAF e setores
  de arquibancada. A medição antiga da Iris Xe não mostrou ganho ao tirar a
  arquibancada em lote no BAIXO de então.

### Advanced Game Design — Michael Sellers

- Caps. 1–4. Propriedades do todo emergem das relações entre partes. Estoques,
  fluxos, atrasos e ciclos ajudam a explicar comportamento ao longo do tempo.
  Feedback reforçador amplifica uma mudança, feedback estabilizador a limita.
  O jogador participa desse sistema e usa o que percebe para decidir.
- Caps. 5–8. Definir limites, entradas, saídas, estados e relações entre loops
  facilita prototipar e testar a experiência inteira. No Open Mat, o gesto
  imediato, a troca de posições, o resultado da luta e a progressão da carreira
  operam em escalas diferentes. O ciclo quadro atrasado → ticks acumulados →
  quadro mais caro exemplifica feedback reforçador fora das regras da luta.
- Caps. 9–12. Probabilidade, relações transitivas e intransitivas, curvas de
  progressão e testes com jogadores ajudam a avaliar equilíbrio. As simulações
  de archetypes já medem resultados agregados. Alterações no tick ou nas janelas
  de ação também pedem observar a sequência de eventos e a luta jogada. Teste
  automatizado e avaliação humana respondem a perguntas diferentes.

### Game Feel — Steve Swink

- Caps. 1–5. Controle em tempo real, interação com um espaço simulado e resposta
  audiovisual formam a sensação de controle. O jogador percebe a resposta,
  corrige o comando e fecha o ciclo. Irregularidade e atraso podem alterar esse
  ciclo mesmo com FPS médio semelhante.
- Caps. 6–11. As seis lentes são entrada (dispositivo e gesto), resposta (como
  o jogo traduz o gesto), contexto (espaço e referências), polimento (efeitos que
  comunicam contato e movimento), metáfora (expectativa do que está representado)
  e regras (consequências da ação). No Open Mat, uma reversão envolve curso do
  analógico, janela de aceitação, início da pose, leitura do peso e do contato,
  enquadramento e mudança de posição. Os guias de controle já registram limiares
  e glifos. A resposta do gesto até a imagem visível ainda precisa de medição.
- Caps. 12–19. Os estudos de caso comparam como jogos diferentes combinam essas
  lentes. Para uma luta, preservar leitura de mãos, quadril e pegadas na câmera
  é parte do desempenho percebido. FPS, intervalo entre quadros e latência
  gesto–resposta são medidas complementares.

### Câmera e custo das arenas

- Crash Bandicoot usou câmera em trilhos ramificados e visibilidade do cenário
  pré-calculada. Em Open Mat, o paralelo são famílias de planos da luta, com
  margem para deslocamento, abertura da lente e transições. A caminhada tem
  outros pontos de vista. Um setor aparentemente invisível num plano pode
  contribuir com sombra ou entrar na troca de câmera.
  [Andy Gavin](https://all-things-andy-gavin.com/2011/02/04/making-crash-bandicoot-part-3/)
- The Simpsons: Hit & Run permitia girar a câmera no PS2. O manual de PC
  também descreve controle da direção da câmera pelo mouse. É uma referência
  de exploração com mais pontos de vista, com técnica interna de streaming
  ainda sem confirmação nesta revisão.
  [Controles do PS2](https://gamefaqs.gamespot.com/ps2/914690-the-simpsons-hit-and-run/faqs/26061),
  [manual de PC](https://www.bestoldgames.net/download/games/simpsons-hit-and-run/simpsons-hit-and-run-win-manual.pdf#page=6)
- Silent Hill aproveitou neblina e escuridão para limitar a distância visível
  e construir tensão. O paralelo com Open Mat é usar a composição e a estrutura
  física da arena para definir o fundo visível. Neblina por si só não retira
  geometria do desenho.
  [Entrevista na Game Developer](https://media.gdcvault.com/GD_Mag_Archives/GDM_March_2005.pdf#page=40)
- A medição histórica da IBJJF na Iris Xe aponta custo por pixel e acúmulo de
  ticks. O BAIXO atual mudou resolução mínima, detalhe, torcida e lutas de fundo
  depois dessa medição. O alvo de 1080p a 60 FPS no M4 segue sem medição registrada.
  `measure_quality_cost.gd` e `measure_tick_cost.gd` cobrem custos diferentes.
  Visibilidade por setor é uma hipótese para custo de desenho, poses de fundo para
  custo de CPU e preparação de recursos para travadas na transição. Cada hipótese
  depende do perfil atual da arena e da fase.

### Medições e ajustes de apresentação de 26/12/2026

O operador relatou fluidez no M4 em todas as arenas. A medição de GPU em
1080p continua pendente. No ALTO, `RenderBudget` conserva a escala se os
quadros chegarem até 3% acima do intervalo mesmo com custo estimado alto.
Na ferramenta `measure_quality_cost.gd`, `QUALITY_ONLY="high;scale 4/3;scale 2"`
com saída 1080p compara 1080p, 1440p e 2160p internos. A tabela inclui a
escala solicitada e a mediana dos percentis 95 de tempo de quadro das rodadas.

- A câmera de chão combina o centro dos dois atletas e o alvo da tomada antes
  de amortecer o foco. O desfoque distante começa pelo menos 15 cm depois
  do ponto de enquadramento mais distante da dupla. Em teste headless a 60 Hz,
  o pico de deslocamento do foco ao entrar na guarda aberta, montada e meia
  guarda passou de 51,4 / 8,4 / 6,9 mm para 35,0 / 5,8 / 4,6 mm por tick.
- A pele e os uniformes da dupla recebem filtragem anisotrópica no ALTO.
  Relevo e oclusão do tecido têm mipmaps. O brilho de suor usa a perda
  de teto durante a luta, com rugosidade de 0,60 até 0,50 por atleta.
  A cada duas atualizações de fundo a 30 Hz, cada tatame inteiramente fora
  do enquadramento pode adiar uma pose. A dupla e o árbitro avançam juntos
  pelo tempo acumulado. Os limites são calibração do projeto.
- `MenuSounds` usa o script do Maaack e cinco WAVs adaptados do Kenney.
  O volume do bus UI e a vibração de bloqueios e reversões ficam em OPÇÕES
  (`audio/ui_volume` e `input/vibration` em `options.cfg`). Em menus de cursor
  próprio, `UiAudio.cue` dá prioridade ao bloqueio sobre o clique.
- A CPU considera a última rota bloqueada até a próxima tentativa própria,
  por posição, lado A/B e comando. `sim_detail.gd` conta repetições entre
  tentativas do mesmo atleta e estados distintos por luta. A CPU da arena
  lê o saldo de pontos e penalidades do ADCC, a estabilização, a passividade
  e a duração da prorrogação. O BoutSim da matriz usa a pontuação IBJJF.

## Organização

| Pasta | Conteúdo |
| --- | --- |
| `godot/` | O jogo (Godot 4.7.2, versão fixada em `godot/ENGINE_VERSION`). |
| `tools/` | Ferramentas Python/Rust reproduzíveis (exportadores, leitores de formato, `tools/xenia`). |
| `tests/` | Testes Python das ferramentas. |
| `inputs/` | Arte dos kits (`rashguard_kits/`, `trunks_kits/`), as roupas em que são pintados (`kit_garments.glb`), as peças esculpidas do relevo (`garment_models/`) e fontes do Tripo (`referee_models/`, `arena_models/`; FBX das texturas do pódio em `podium_models/`). |
| `analysis/` | Evidências REA, decompilações, inventários e capturas do original. Preservar. |
| `extracted/` | Dados extraídos da ISO (fora do git). Fonte dos exportadores. |
| `UFC Undisputed 3 (…)/` | A ISO original (fora do git). Não modificar. |
| `.claude/skills/`, `.agents/skills/` | Skills do projeto (mesma pasta). |

Remoto: `rodrigobsimon2/open-mat`, **público** desde 15/12/2026 (operador: "eu
deixei o repositorio publico", "não vou lançar pra comunidade"). Contém assets
extraídos do original, e por isso os avisos ficam em `NOTICE.md`, no README, na
página e na primeira tela do jogo: material novo de terceiros entra na tabela do
`NOTICE.md`. Nada do rosto do operador, de segredo ou de e-mail pessoal entra num
commit; os commits usam o endereço noreply do GitHub. O histórico foi reescrito
em 15/12/2026 para tirar o scan dele. Os serviços do Face Scan têm repositórios
próprios (ver **Face Scan**). O operador testa num Mac M4: `gh repo clone rodrigobsimon2/open-mat
~/open-mat && ~/open-mat/tools/setup_mac.sh` usa o Godot fixado que já
estiver no Mac (só baixa, com SHA-512 conferido, se não houver), cria o
comando `godot`, importa e abre o editor. Para atualizar, rodar o script de
novo: faz `git pull`, reimporta e abre (`PLAY=1` abre o jogo direto).

Editar: `godot --path godot --editor`. Rodar: `godot --path godot`. Cena
inicial: `res://arena/title_presentation.tscn`. Renderizador **Forward+**
(alvo M4 desde 06/12/2026; na Iris Xe custava 15–17 ms); física **Jolt**.

**Build pública** (operador, 15/12/2026: "publique a versão do game", "eu quero a
experiencia real já", para dois amigos testarem). A release `latest` existe e
qualquer pessoa a baixa; é dela que sai a atualização automática. Horas antes ele
tinha pedido para apagá-la, então não rode o workflow sem pedido.

**Executável pronto** (operador, 14/12/2026: "publicar um executável do game
que já tenha isso embutido nele", "gere um pra windows também"). O workflow
`.github/workflows/release.yml` (Actions → Release → Run workflow, ou
`gh workflow run release.yml`) roda `tools/export_game.sh` num Linux do
GitHub. O script gera `OpenMat-macos.zip` (`Open Mat.app` universal, com
assinatura ad-hoc e sem notarização: os templates oficiais só trazem o binário
universal do macOS) e `OpenMat-windows.zip` (`OpenMat.exe` e `OpenMat.pck`),
com o endereço publicado do Face Scan em `account_server.cfg`. Antes de zipar
o Windows, o script roda o `.pck` exportado em headless por 600 quadros e falha
em qualquer erro. A rodada manual troca a release `latest`
(`gh release download latest -R rodrigobsimon2/open-mat -p 'OpenMat-macos.zip'`).
**Beta** (operador, 19/12/2026, depois de jogar uma temporada inteira: "podemos colocar
1.0 e chamar de beta"). A versão é `1.0.0`: o export recusa `1.0.0-beta`. A palavra BETA
só aparece no menu (`TitlePresentation.version_text`) e no título da versão na página.
**Português com jargão** (operador, 19/12/2026: "não é SOLO é CHÃO, tem que pegar jargões
do BJJ", nomes de build "mais curtos e catchy", "LEG LOCKER pode virar SAPATEIRO,
CLINCHEIRO pode virar WRESTLER mesmo", "consolidar essas builds em uma só e chamar de
WRESTLER"). O build `clinch` saiu: o `wrestler` agora derruba de longe e do clinch (forma
e tendências no meio dos dois, traits naturais dos dois), os atletas do roster que eram
clinch viraram wrestler (28 dos 135), e um save com `clinch` abre como wrestler. São
cinco builds prontos, em português WRESTLER, JUDOCA, GUARDEIRO, PASSADOR e SAPATEIRO (o
`leg_locker`). Onde o guia fala em seis archetypes ou seis builds, são cinco. Um build
próprio com a força como maior teto, 92 ou mais, chama BIGORNA, e um com as cinco defesas
4 pontos acima dos ataques chama BORRACHA (`CafBuild.describe`, limites meus). CHÃO, e
não solo; DESVANTAGEM; ACADEMIA. Texto novo em `pt_BR.po` usa a palavra do tatame. Em
inglês os nomes não mudaram.
**Versão** (operador, 14/12/2026: "e a versão"): o `config/version` do
`project.godot` (três números, `0.1.0`), e a build é o número da rodada do
workflow (`OPEN_MAT_BUILD`). Os dois entram no `Info.plist`, nas propriedades do
`.exe` e no título da release. O menu principal mostra a versão acima dos
comandos (`TitlePresentation.version_text`). Uma tag cria uma release permanente
e precisa ser `v` mais o `config/version`, senão o workflow para. Os presets ficam em
`godot/export_presets.cfg`. O `include_filter` leva o `account_server.cfg`. O que o jogo lê como
bytes (os `*.svg` de `CareerIcons` e `IbjjfMatPrint`, a trilha sonora) entra pelo addon
`raw_files` (`RawFiles.FOLDERS`), porque o export do Godot guarda só a textura
importada de um SVG e pula pasta com `.gdignore`, mesmo citados no filtro. Até a 0.4.0
eles ficavam de fora sem aviso, e os ícones de trait e a música faltavam no jogo
baixado. O script agora abre cada um desses arquivos no `.pck` pronto
(`check_raw_files`) e falha se faltar algum. O export do macOS
exige `import_etc2_astc`. O script liga essa opção só na cópia do build, porque o
editor ignora o `override.cfg`, e isso não custa importação: o projeto não tem
textura com compressão de VRAM. O editor empacota em `/tmp`, caminho fixo no
Godot (ignora `TMPDIR`), e precisa de ~2 GB livres ali. Se o `/tmp` for um tmpfs
pequeno, o script recusa com a conta. Nesse caso, use um editor autocontido
(arquivo `._sc_` ao lado do binário, `GODOT=<editor>`), que empacota em
`editor_data/temp`. A trilha sonora está no git e vai no
executável (operador, 15/12/2026: "isso é uma decisão minha e eu estou disposto a
correr os riscos"; são gravações comerciais, sem licença). O processador do Face Scan (`worker.py`) também não vai, porque
exige a chave secreta do Supabase: ele roda no Railway (ver **Face Scan**).
**Imagem de disco do Mac** (operador, 17/12/2026: o zip baixado pelo site "saiu Open
Mat.download e ninguém conseguiu abri-lo"). A etapa `dmg` do workflow, num Mac do
GitHub, extrai o zip, refaz a assinatura ad-hoc, monta `OpenMat-macos.dmg` com o atalho
de Aplicativos, monta a imagem, confere a assinatura e abre o jogo em headless. O site
baixa o `.dmg`; o zip segue na release para o `gh` e o `setup_mac.sh`. A causa (o Safari
descompactando 1 GB) é inferência, e a etapa ainda não rodou.
Baixado pelo navegador, o app do Mac é barrado na primeira abertura
(Ajustes → Privacidade e Segurança → Abrir Mesmo Assim). Baixado pelo `gh`, abre
direto. Para rodar localmente:
`tools/export_game.sh <cópia de godot/> <saída> https://…`. O script altera a
pasta que recebe. Regressão em `tests/test_export_game.py`.

**Ícone e pacote limpo** (operador, 15/12/2026: "mude os icones do executavel
também, temos as imagens no nosso repo, adicione checksums tudo para ficar o mais
clean possivel e passar nas análises dos antivirus"). `tools/build_app_icon.py`
recorta o escudo do logo em `godot/assets/app/` (`icon.png`, `icon.ico`, `icon.icns`).
O escudo da logo de 17/12/2026 é quase duas vezes mais largo que alto: entra inteiro, e
o azul e o vermelho dele continuam até em cima e até embaixo do quadrado.
O export troca o ícone e os dados do `.exe` sem refazer o checksum do cabeçalho, e
`tools/pe_checksum.py` o corrige. O Debug Drawer sai da cópia do build
(`drop_diagnostics`): era uma DLL de terceiros sem assinatura que o jogo não usa, e
o zip do Windows só pode ter o `.exe` e o `.pck`. A release leva `SHA256SUMS.txt`, e
a página ensina a conferir. O workflow tem quatro etapas: `build`, `dmg`, `defender` (o
Microsoft Defender lê todos os arquivos, com uma amostra EICAR que prova que ele
está lendo) e `publish`, que só roda se ele não achar nada. O ícone do arquivo só
muda para quem baixa de novo, porque a atualização não mexe nos arquivos instalados.
Nada disso tira o aviso do SmartScreen nem o do macOS: só uma assinatura paga, que
mostra o nome do titular. No Windows o jogo chama o PowerShell para guardar o login
com DPAPI (`SecretVault`, plano v4), o que um antivírus pode estranhar.

**Atualização automática** (operador, 15/12/2026: "tem que ter um autoupdater,
quem já tem uma versão do game não precisa ficar baixando toda hora um novo").
Vale a partir da 0.2.0; as builds 1 e 2 precisam baixar esta à mão. O workflow
publica também `OpenMat-macos.pck`, `OpenMat-windows.pck` e `update.json` na
release `latest`. O repositório era privado, então o jogo pergunta ao servidor do
Face Scan (`GET /updates/{macos|windows}`, `web/internal/updates`), que lê a
release com um token só de leitura e devolve o link temporário do GitHub. O
pedido leva uma chave que o export grava no `account_server.cfg`
(`OPENMAT_UPDATE_KEY` nos segredos do Actions, `UPDATE_KEY` no Railway; junto,
`UPDATE_REPO` e `UPDATE_TOKEN`). No menu, `Updater` compara a lista de arquivos do
pacote novo com a do seu (MD5 por arquivo), baixa só os trechos que mudaram, remonta
o pacote inteiro em `user://updates/`, confere o SHA-256. Um toast no rodapé (`UpdateToast`; operador: "deixe um inform
embaixo dizendo que tem uma versão nova", "tipo um toast") mostra a versão e o
progresso, e depois □ REINICIAR E ATUALIZAR. Sem apertar, a versão entra na próxima
abertura. OPTIONS tem BUSCAR ATUALIZAÇÕES (operador: "deixe a opção de fetch new data
em options"), que pergunta de novo na hora, diz o resultado na própria linha e dá outra
chance a uma build descartada. Interrompido, o download continua de onde parou. `UpdateBoot`, o primeiro autoload, carrega o pacote por cima do
instalado antes de qualquer outro script, e por isso não pode citar nenhum. Quando
a build muda o que o motor lê antes dele (autoloads, entrada, renderização,
extensões), o jogo reabre com `--main-pack`. Os arquivos instalados nunca mudam, e
o app do Mac mantém a assinatura. Uma build que não chega ao menu em 2 aberturas é
apagada e não volta. Versão nova do Godot exige o download completo, e o menu diz
isso. Desligado no editor, em headless e em export sem a chave. Regressão em
`run_update_tests.gd`, `web/internal/updates` e `test_export_game.py`. Conferido
também com duas builds reais no Linux (15/12/2026): de uma para a outra vieram 0,6 MB
dos 670 MB, e a troca por cima, a reabertura com `--main-pack` e o descarte de uma
build quebrada funcionaram. No Windows e no Mac ainda não.
**Reabrir no Mac** (operador, 17/12/2026: "no mac atualizar e reiniciar não
reabre o jogo"). A causa não foi reproduzida (não há Mac aqui). O reinício
dependia de o motor lançar o app de dentro de um processo que está fechando e,
quando a build pede `--main-pack`, de novo de um que está abrindo. No Mac
agora quem reabre é o `open -n` do sistema, um segundo depois de o jogo sair
(`UpdateBoot.reopen`, `mac_reopen`). Só vale para quem já estiver numa build
com essa mudança.

**Página do projeto** (`site/`, operador, 14/12/2026: "utilize o hallmark e o
impecable"): HTML estático no sistema do `DESIGN.md`, sem
capturas do jogo (operador: "não tem necessidade, isso muda com frequência").
Refeita pelo Hallmark em 17/12/2026 (operador: "tá muito seco e AI slop,
adicione mais informação e um FAQ rápido, a logo do game, isso vale pro repo
também, credite quem tem que ser creditado", "adicione logos do windows e do
mac"): a logo do jogo ao lado dos downloads, o que tem no jogo com quatro
números reais, as quatro regras, como abrir, a versão, perguntas, créditos e
avisos. Os números da página (383 transições, 61 aulas, 88 cortes, 5 arenas)
têm de acompanhar o jogo. No celular a página esconde os downloads e explica como controlar o jogo do computador pelo Android ou iPhone, e abaixo de 40rem os links das seções viram uma segunda linha que rola de lado. As marcas da Apple e do Windows são máscaras
(`apple.svg`, `windows.svg`), porque um caminho SVG no HTML tem números que o
teste da versão lê como versão. O README leva a logo, o resumo, as perguntas e
os créditos.
A versão em inglês fica em `site/en/index.html` (operador, 16/12/2026), com o
mesmo CSS: toda mudança de texto entra nas duas páginas.
**SEO e favicon** (operador, 24/12/2026: "atualize o SEO da página, e troque o fav
icon para a logo que temos"). O favicon é o `icon.ico` do jogo copiado para
`site/favicon.ico`, com `apple-touch-icon.png` (180 px) do mesmo `icon.png`. A imagem
de compartilhamento `og.jpg` (1200 × 630) é a logo sobre o fundo da página, sem a
capa. Cada página tem canonical, hreflang (x-default em inglês), Open Graph, cartão
do Twitter e um JSON-LD `VideoGame` sem número de versão, porque o teste da versão
lê todo `x.y.z` da página. `robots.txt` e `sitemap.xml` listam as duas. Os números da
descrição (383 transições, 5 arenas) acompanham os da página.
Mostra os downloads, como abrir, a versão, o link do código e os
avisos (projeto sem fins lucrativos, sem vínculo, marcas, material do jogo
original, Face Scan e pedido de retirada). A versão escrita na página tem de ser a
do `project.godot` (teste em `test_export_game.py`). Servida em
`https://theopenmatgame.space/` (domínio do operador na Hostinger, de 15/12/2026 a
15/12/2027, com os quatro registros A do GitHub Pages em `@` e em `www`, porque com CNAME no `www` o
certificado não o cobria; o endereço `github.io` redireciona.
O mesmo domínio envia os códigos de login pelo Resend, com o SMTP configurado no
Supabase; não apague `resend._domainkey`, `send`, `rsend` e `_dmarc`), neste
repositório (operador, 15/12/2026: "mova o github pages pra lá"), pelo workflow `pages.yml`, que publica a pasta a cada mudança na
`main`. O repositório antigo `open-mat-site` só redireciona para ela.

### Mapa do código Godot

- `godot/arena/` — a luta e a apresentação (146 scripts). Entrada:
  `GrapplingArena` (`grappling_arena.gd`), montada por `ArenaSetup`, com
  `ArenaControls` (entrada), `ArenaActions` (o que uma rota faz),
  `ArenaBoutFlow` (rounds, resultado, reinício) e `ArenaHud`.
- `godot/grappling/` — regras puras: `GrappleStateMachine`, `BoutRules`,
  placares (`IbjjfMatch`, `OpensMatch`, `AdccMatch`, `RoundJudging`),
  `StaminaPool`, `GrapplingAttributes`, `SubmissionOctagon`, `BoutSim`,
  `RouteTags`, `FighterTraits`, `GamePlan`.
- `godot/career/` (+ `ui/`) — modo carreira: `CareerState` (save),
  `CareerWeek`, `CareerCalendar`, `CareerTournament`, `CareerResults`,
  `CareerSponsorship`, `CareerMedia`, `CareerStore`, `CareerHub` e as abas.
- `godot/tools/` — medições e geradores headless (`measure_*`, `sim_*`,
  `dump_position_graph.gd`, `build_bowl_arena.gd`).
- `godot/tests/` — suítes headless `run_*_tests.gd`.
- `godot/assets/` — tudo gerado pelos exportadores ou pelo operador; carregado
  por caminho (muitos por nome montado: ícones `trait_<id>.svg`, bandeiras
  `flags/<país>.svg`, arquibancada `seated_%03d.res`).

## Sistemas do jogo

### Controles (`ControlScheme`, `godot/arena/control_scheme.gd`)

Uma tabela única lida pela entrada, pela lista Moves e pelo Learn to Play.

| Intenção | Comando |
| --- | --- |
| Movimentos da posição (transição, pegada, raspagem, fuga, queda) | RS ↑ para a transição menor e RS ↓ para a maior; L1 e L2 dão acesso a técnicas e variações |
| Derrubar em pé | L2 + RS ↑ |
| Finalizar ou trocar de chave | R3; L1 e L2 selecionam alternativas na posição |
| Soltar / sair | ○ |
| Levantar do chão onde houver saída para em pé | L3 ou ○ |
| Puxar guarda | RS ↓ no clinch quando há rota de puxada |
| Pegadas em pé | RS ↑ pega o tronco (over-under); L1 + RS ↑ pega a nuca (collar tie) |
| Andar | LS (no clinch, passos em dupla originais, `ClinchWalk`) |
| Defender transição | R2 (toca o bloqueio `_01`) |
| Segurar a posição (chão) | R2 segurado: quem segura toca o clipe de segurar do original e o outro fica no idle (`PositionHold`); bloqueia as transições do adversário ao abrir a janela, gasta estamina por segundo e por bloqueio, não inicia movimento próprio |
| Reverter transição | R2 + RS inclinado na primeira metade da janela (toca `_02`, custo dobrado) |
| Disputa de finalização | RS |

- **Amateur** (operador, 08/12/2026). O manual THQ fornecido pelo operador,
  pp. 15, 18, 22–23, descreve clinch, transições e clique do RS para finalizar.
  O modo Amateur usa gestos verticais (menor ↑, maior ↓), conforme a
  [descrição do modo](https://www.gamespot.com/articles/ufc-undisputed-3-hands-on-preview/1100-6328906/).
  A captura `analysis/original_action_list/README.md`, quadros 00217–00227,
  também mostra a dica de finalização. Os IDs de `wazatbl` continuam como
  evidência das rotas (`0x821504e8`, `0x82bc3fb0`).
- **Adições do Open Mat:** puxar guarda conserva RS ↓ no clinch. L2 agrupa
  as quedas principais em pé e no clinch. Rotas adicionais usam os espaços verticais
  disponíveis com modificadores. Se houver mais de quatro finalizações,
  segure RS → antes de clicar R3 para acessar as alternativas indicadas na
  lista. O Kani Basami em pé usa L1 + R3. O clique também troca a chave
  quando a posição oferece encadeamento. `SubmissionCue` toca um som próprio
  ao iniciar a disputa, inclusive quando o adversário ataca.
- **Encadear:** comando dado até 20 quadros antes do fim de uma transição
  começa no evento `0xf4` do clipe, quando o original libera o lutador
  (`ChainWindow`).
- A lista de comandos fica em OPTIONS → Moves (abas Posições / Quedas / Finalizações / Defesa).
- Guia de distância em pé (`RangeLetters`, `StandingRange`; entrada na
  distância ideal dá 4 quadros a menos de defesa): três letras em quadradinhos
  sobre a barra de energia do jogador, acima do placar, na ordem A C T (attack
  = kani basami, clinch, takedown = double leg). Cinza fora de alcance, âmbar
  dentro do alcance, verde na distância ideal. Nada é desenhado no tatame nem ao
  lado dos lutadores: a meia-lua (de 04/12/2026) e as barrinhas laterais saíram
  (operador, 17/12/2026: "podem ficar só as letras acima do placar", "a meia lua
  não faz sentido, nem a barra elas poluem visualmente o cenario da luta").
  Regressão em `run_standing_range_tests.gd`. Conferido por teste e por captura
  offscreen; não foi visto numa luta jogada.
- Double leg: `40000_00` (tiro solo) → `FC000_00` → final escolhido por
  `DoubleLegFinish` (`FC013` limpa → 100 kg, `FC010` → guarda fechada,
  `FC011` disputada → meia colada).
- Não existe snapdown no original; crucifixo não tem rota de entrada
  (`OriginalRoutes.REMOVED_STATES`).
- Menus: direcional navega, ✕ confirma, ○ volta, L1/R1 trocam aba, L2/R2 mudam
  o mês no calendário. Idioma e unidades em Options (`user://options.cfg`;
  português ativa cm e kg).

### Rotas e grafo de posições

- Rotas originais (`OriginalRoutes`, `godot/assets/original_routes.json`)
  ficam à frente: num destino repetido a original fica com a entrada; as
  curadas (`grappling_routes.gd`) completam (ver Controles). 383 de 385 rotas originais jogáveis. Encaixe aceito no início
  até 0,50 m, com mistura proporcional ao erro (`blend_sec`).
- Pipeline: `python3 -m tools.original_commands` →
  `godot/assets/original_commands.json`;
  `python3 -m tools.export_paired_motion_library original_graph` (clipes);
  `godot --headless --path godot -s tools/measure_original_routes.gd` →
  `original_routes.json`. Grafo legível:
  `godot --headless --path godot -s tools/dump_position_graph.gd`.
- Espelhamento em tempo de execução: `MirrorBaker` gera `mirror/<clipe>` na
  primeira vez (~25 ms por segundo de animação); o lado persiste em todas as
  posições (`TurtleSide`).
- Bloqueio e reversão: preset `transition_defense`;
  `godot/tools/measure_transition_defense.gd` grava
  `godot/assets/transition_defense.json`.
- Saída de finalização: quando o defensor vence, toca o escape dele
  (`L?031/030/032/070/072`, `ArenaActions.defender_escapes`); o ○ do atacante
  (`L?040`) só onde não há escape.
- Posições com poucas saídas (S-mount por cima, borboleta por baixo, costas em
  pé por baixo, costas por cima) são assim no original.
- Referência do original: 36 posições do Position Change em
  `analysis/original_action_list/positions.json`.

### Corpos: o ragdoll do original

- O original mostra um ragdoll Havok dinâmico que persegue o clipe
  (`hkaKeyFrameHierarchyUtility`) e colide com o do outro lutador; a pose
  final é a do ragdoll, sem mistura. O protótipo faz o mesmo sobre o Jolt:
  `RagdollBodies` + `RagdollAssembly` + `RagdollShapes`, 27 corpos por
  lutador com formas, massas, juntas, atrito 0,3 e **inércia em execução**
  (2–140× a do arquivo) de `sys/ragd` (`tools/export_ragdoll.py` →
  `godot/assets/fighters/ragdoll_bodies.json`). Eixos: vetor Havok `(x, y, z)`
  = `(x, z, −y)` no osso do Godot.
- Grupos (`0x83334158`): 27 pelve/espinhas; 28/29 pernas E/D; 30/31 braços.
  Isenções 253/254 por parte (`ContactPairs`).
- Membro preso do lado errado (adaptação, 06/12/2026): corpo a mais de 12 cm
  do alvo por mais de 4 quadros deixa o grupo atravessar o outro lutador até
  todos voltarem a 4 cm (`RagdollBodies.CAUGHT_M`), ou até o membro passar
  20 quadros sem se aproximar (10/12/2026: na montada o tatame o segurava a
  mais de 4 cm, e a perna ficava 9 cm dentro da coxa do outro). A tensão do original
  (`relieve()`) não passava de ~1000 numa perna presa; HG221 (100 kg por
  baixo → meia guarda) deixava a panturrilha a 23–31 cm, agora 1,3 cm.
- Segurar no original (captura `hold1`, 06/12/2026, operador segurando R2):
  cadeado da guarda por baixo HB065, meia guarda com pegada HE065, 100 kg
  por baixo HG080 e por cima HG070 (`02` entra, `00` repete, `01` sai); as
  demais posições usam as mesmas famílias (X070/X080; X060/X065 nas
  posições com pegada), não vistas rodando. A família X010 é a defesa de
  soco e não entra.
- Mãos desenhadas com o punho do clipe (`CLIP_ROTATION_BONES`; o operador
  achou as mãos "soltas e moles"); o corpo da mão segue colidindo. Custo: a
  sobreposição desenhada nas 31 posições sobe de 14,4 para 18,0 cm (mediana).
- Tatame com atrito 1,0 e `rough` (vence o 0,3 dos corpos; o material do
  chão no original não foi lido): corpos deitados deslizam 12–15% menos.
- Cada osso mapeado toma lugar e rotação do corpo (como o `+0xf8` do original).
  O plano físico fica no topo do tatame (Y = 0). `MatContact` usa amostras da
  malha com os pesos dos ossos para assentar cada lutador em pé. Engajados,
  os dois mantêm a altura relativa e o ajuste visual após a física não
  realimenta o alvo do ragdoll. Na passada lateral a sola estava cerca de
  5 cm acima do tatame com o apoio pelas esferas YCX.
  Gravidade e chão ligados; `speculative_contact_distance = 0`. Juntas como
  rótulas (cones do arquivo pioram a medição); mão com torção travada; punho e
  tornozelo carregam 100 % do rolamento (`TwistBones.BODY_SHARE`).
- **Cápsulas até a pele** (operador, 08/12/2026: "corrija os
  atravessamentos"): os corpos simulados usam as cápsulas do arquivo com
  1 cm a mais de raio (`RagdollShapes.SKIN_MARGIN_M`). Eram 2 cm para o corpo
  antigo, cuja pele ficava até 4,4 cm fora delas. A da base humana fica sobre
  elas (mediana de −0,9 a +0,5 cm). Nas 31 posições, vértices de um corpo
  dentro do outro: 17.752 → 9.024; mão a 3,7 cm do clipe (antes 5,4). Medição: `godot --headless --fixed-fps 60 --path
  godot -s tools/measure_skin_crossing.gd -- [POSIÇÃO…]` (`SKIN_MARGIN_M=0`
  no ambiente simula o arquivo).
- **Fluidez das posições** (operador, 13/12/2026: "a maioria delas parece ter
  um gap e travamentos, pulos de quadro", "vamos reverter tudo ao original").
  `tools/measure_pose_smoothness.gd` mede o salto por tick (segunda diferença
  da posição de mãos, pés, cabeça e pelve) nas 31 posições. A separação visual
  abaixo ficou **desligada na luta** (`GrapplingArena.separate_skin`,
  `SKIN_SEPARATION=1` liga nas ferramentas): com ela o salto era de 11,8 mm
  (p95) e 21 cm no pior tick, e o tick custava 8–12 ms; sem ela, 2,4 mm e
  5,5–6,5 ms. O desenhado volta a ser o ragdoll, como no original, e os
  atravessamentos que ela tirava voltam. O apoio no tatame cedia 3 cm inteiros
  de um tick para o outro quando a pelve de quem está por baixo ficava no
  limite de "deitado": agora cede em rampa (`MatContact.lying_share`), e o
  ajuste visual anda no máximo 1,5 mm por tick (`MAT_LIFT_STEP_M`); a montada
  pelas costas foi de 23 para 3,2 mm. Restam saltos isolados de 2–7 cm quando
  um membro preso volta a colidir (`CAUGHT_M`: omoplata, guilhotina, clinch
  pelas costas, body lock). Só as posições paradas foram medidas, não as
  transições, e nada disso foi visto pelo operador.
- **Separação visual** (desligada na luta desde 13/12/2026, ver acima;
  operador, 11/12/2026: "nos 100kg também tem
  atravessamentos e nas finalizações"). `SkinSeparation` roda depois do
  ragdoll e antes do `MatContact`, só no esqueleto desenhado (não realimenta o
  alvo; `restore()` desfaz antes de amostrar o clipe). Inferência, não está no
  original. Cápsulas simuladas mais a margem de `HumanColliders`; onde duas
  afundam mais de 6 mm, o braço ou a perna gira em torno do ombro ou do
  quadril (a mão ou o pé vão no máximo 12 cm, `MAX_END_M`; metade cada um entre
  dois membros; nada para dentro do tatame). Se ainda afundam, o par desliza
  (plano, metade cada, para cima só quem sobe, até 6 cm, em 100%, 50% e 25%) e
  os membros ganham mais uma passada. A etapa dos membros só fica se baixa o
  afundamento ao quadrado; o deslize só fica na fração de menor custo, e o custo
  soma o vão aberto (acima de 1,2 cm) nos pares de partes que se tocavam (operador,
  11/12/2026: piggyback e toe hold "muito longe, dá pra ver gaps": a perna
  girava 34° e o pé ia 40 cm; o deslize deixava o cavaleiro flutuando).
  Os pares do próprio lutador também contam (`OWN_PAIRS`): mãos, mão e antebraço,
  pé e a outra perna. Mãos coladas e pé contra a outra perna (`LOCK_PAIRS`: kimura,
  triângulo, RNC) congelam os braços e as pernas envolvidos (não giram para
  fugir da grade ou do corpo do outro); o afundamento entre eles sai girando só a
  mão ou o pé em torno do cotovelo ou do joelho (até 14°), e um vão de mais de
  2 mm entre eles se fecha (operador, 11/12/2026: "na kimura as mãos não estão
  se encostando, e no triângulo o pé está atravessando o joelho"): triângulo, pé
  contra a canela de +8,3 e +9,2 cm para +3,0 cm; kimura na guarda, mãos de
  −2,2 para +0,5 cm (espelhado −0,7). O fim de curso de 12 cm da ponta, e não o
  congelamento, tirou o total de pele de 2.796 para ~6.200 vértices (9.459 sem a
  passada) ao equilibrar o toe hold e o piggyback.
  Segunda rodada (mesma data: "a kimura ainda não fecha mãos no pulso e o triângulo
  ainda atravessa um pouco o peito do pé"): o braço que a mão presa agarra (o pulso
  do outro) também congela, senão o outro lutador o tirava da pegada (mão
  do atacante a 3 cm do antebraço); só os pares de `LOCK_PAIRS` são dobrados (dobrar
  a mão para fora do próprio antebraço afastava as mãos); eles são resolvidos antes dos
  demais contatos, com a própria guarda (`_settle_own`), em até 6 passadas, e sem o
  limite do tatame acima de 12 cm de altura. Pé contra a canela no triângulo: +0,8
  e +1,9 cm (clipe +8,3 e +9,2); mãos coladas +0,7 a +1,0 cm.
  `tools/measure_separation_balance.gd` mede o equilíbrio por posição e lado:
  afundamento antes e depois, pares abertos, o maior vão e o quanto a junta mais
  móvel andou. Posição parada repete a última avaliação por 3 quadros (custa 2 a
  7 ms por avaliação, ~2 ms na média). Vértices dentro do outro corpo nas
  31 posições, `tools/measure_skin_crossing.gd`: 9.459 → 2.534 (lado normal),
  10.680 → 1.664 (espelhado, `SIDE=-1`); nas 12 finalizações jogáveis
  `SUBMIT_LINEAR_*`: 4.448 → 3.157. Sem solução ainda: gogoplata (cabeça no pé e na
  canela, ~400 vértices a 3,5 cm), piggyback choke (~800, antebraço na cabeça a
  3,7 cm), heel hook (~100, coxa e canela a 2-4 cm) e os estrangulamentos
  (antebraço na cabeça, 2-3 cm). Tentado e descartado: inclinar a cabeça pelo
  pescoço (a cápsula da cabeça não é a pele: a guilhotina foi de 26 para 467
  vértices), engordar as cápsulas em 1 cm pelo tecido (omoplata 24 → 1.246) e
  mais passadas com giro maior (sem ganho no conjunto). O `sink` do
  `capture_bout.gd` é a **soma** do afundamento de todos os pares de partes, não
  uma profundidade (0,29 m eram ~10 pares de 3 cm); a profundidade e o tecido
  (a pele e o short se cruzam antes das cápsulas) só se veem nas fotos. `SKIN_SEPARATION=0` e
  `SKIN_SPREAD=0` desligam a passada e o deslize nas ferramentas de medição.
  Fotos de uma posição: skill `hold-captures` (`./tools/capture_holds`). Uma
  partida inteira com fotos em poucos minutos: `STUDIO=1 … tools/capture_bout.gd`
  (`PlainStudio`, sem a arquibancada; com ela, ~50 s por foto).
- **Apoio no tatame** (operador, 08/12/2026: "parece que estamos
  flutuando"): engajado, o par desce até o segundo lutador tocar, e o corpo
  deitado afunda no máximo 3 cm (`MatContact.pair_lift`, `GIVE_M`); antes o
  par subia até a pele mais funda dos dois sair do tatame e quem estava por
  cima ficava 3–4 cm no ar (no clipe do cem quilos as costas de quem está
  por baixo ficam 5 cm abaixo da mão e do pé do outro). No original as
  cápsulas apoiam em Y = 0 (`stream1`: pé em pé e tronco deitado a ±1 mm),
  sem levantar o clipe. `ContactShade` desenha manchas escuras suaves no
  tatame sob pés, joelhos, mãos, cotovelos, quadril, tronco e cabeça, que
  somem a 18 cm de altura: em pé a sola já estava a 0,8 mm do tatame, mas a
  única luz com sombra é a chave inclinada e nada escurecia o ponto de
  apoio (o original usa `yPlaneShadowMap`). Conferido só por render em
  software (lavapipe).
- IK das pegadas (`LimbDepenetration`) fora do caminho engajado, como no
  original (`before_ragdoll = false`).
- Em pé e soltos: cilindro original de `0x82d6bc68` (`FighterSeparation`).
- Medido no original (Xenia/recompilação): alvo = clipe puro (se atravessa
  ~45 cm); o ragdoll reduz para ~9 cm e fica a 3–4 cm / 5–7° do alvo.
  Protótipo: 42 → 13,9 cm; mão 5,7° parado (original 3,9°).
- Medição: `godot --headless --path godot -s tools/measure_ragdoll_tracking.gd`
  (opções `ik= gravity= floor= hz= few= quiet= parts= friction= cut=
  transitions=`) e `tools/measure_body_overlap.gd`.
- `CompressionShorts`: bermuda de compressão escura por baixo do short.

### Finalizações (`SubmissionOctagon`, `SubmissionContest`)

- O perseguidor esgota (operador, 06/12/2026, jogando o original): no arco
  mínimo do atacante (13°) correm 10 s (`N426[4]`, `0x8333b990`, `+0x74`
  gasto em `0x82cf5b58`, fim em `0x82cf35b8` → `0x82e341e8`) e a disputa
  acaba em fuga mesmo em cima do alvo. O HUD mostra a reserva sob a barra
  de progresso (`attacker_reserve()`).
- Matemática `SUBMIT_LINEAR` do original. O jogador é sempre o arco azul:
  no ataque alcança o vermelho, na defesa foge dele. Inclinação abaixo de 0,3
  não move; toque leve vai a 40% da velocidade; ajuda de mira até 0,6°/quadro
  pelo atributo e pela estamina.
- `SubmissionProfile`: SPEED, POWER, EFFORT por atributos, energia e traits
  (1,0 para dois lutadores 50 descansados). Vale só para a disputa jogável; o
  BoutSim usa a matemática original.
- CPU: inclinação 0,55–0,90 na defesa, 0,65–1,0 no ataque; erro de leitura até
  40° × (1 − QI/100).

### Atributos, esforço e estamina

- `GrapplingAttributes`: notas 0–100; ataque/defesa de finalização e posicional
  ponderados por técnica, QI e força, multiplicados pela fração de estamina.
  Cada rota tem uma etiqueta (`RouteTags`: grip, takedown, guard_pull, pass,
  advance, back_take, sweep, guard_recovery, escape, sub_*, entry, release) e
  usa a nota da área correspondente.
- Janela de bloqueio: abre no quadro 4, fecha em `18 + 40 × (defesa − ataque)`,
  limitada a 7..32.
- `StaminaPool` (`0x82c79db8`, `0x82c7b748`, `0x82c7b668`): reserva e teto; o
  teto se gasta pela erosão da técnica (`StaminaErosion`, `wdat+0x28`), piso de
  30%; no intervalo volta metade do perdido mais um ganho por atributo e
  rounds lutados (parâmetros de `sys/prtb`).
- IA cansada: age menos, pensa até 3× mais devagar, bloqueia de 100% a 5%.
- A CPU também segura a posição (`OpponentBrain.wants_position_hold`,
  `OpponentDriver.holding_frames`): só com mais de 40% de estamina e solta
  abaixo de 25%; por baixo em ~25% dos turnos (QI aumenta), por cima só ao
  firmar pontos ou segurar a vantagem; 1,5–4 s por vez, pagando o mesmo
  custo do jogador e bloqueando as transições dele ao abrir a janela.
  O BoutSim não simula o segurar.

### IA e simulação

- O original tem scripts Lua (`DAT/ai/ai_script.pac`) e árvores binárias
  (`ai.pac`; `tools/ai_tree.py`): nó habilitado se
  `(1 << (5 − nível)) & máscara`; sorteio ponderado (`0x82d938f0`).
- `OpponentBrain`/`OpponentDriver` decidem pelo `GamePlan` do archetype.
- `BoutSim`: CPU × CPU sem janela, mesmas regras; relógio de simulação 2,5×
  (`SIM_CLOCK_SCALE`). Calibração: `godot --headless --path godot -s
  tools/sim_matchups.gd -- 12 70`.

### Regras e placares (`BoutRules.RULESETS`)

Relógio de jogo 4× (`GAME_CLOCK_SCALE`). Estabilização de 3 s para pontuar.

- **UFC BJJ** (`ufc_bjj`, `ufc_bjj_title`): 3 × 5 min, 1 min de intervalo, 3
  juízes 10-Point Must (finalização efetiva > iniciativa > controle), placar
  fechado; cinturão empatado vai a um round de campeonato de 3 min. Cinco categorias
  masculinas próprias (ver **Cinturões do UFC BJJ** na carreira).
- **IBJJF No-Gi** (`ibjjf_open`, `ibjjf_grand_slam`): 10 min; montada e costas
  4, passagem 3, queda e raspagem 2; cadeia de posições pontua tudo ao
  estabilizar a última; vantagem; punição após 20 s sem progressão. Ranking em
  `IbjjfRanking`: como na IBJJF, o ano não começa zerado. Os resultados da
  temporada valem ×3, os da anterior ×2 e os da outra ×1. Os rivais ganham
  os pontos do ano conforme os eventos do calendário passam (até 10/12/2026
  já entravam em janeiro com o ano inteiro).
  Nos dois eventos, `IbjjfScoring.prohibited` filtra as rotas antes de distribuir os comandos, inclusive na simulação e nas defesas de finalização. Bate-estaca e queda-tesoura estão na [tabela de faltas da IBJJF](https://ibjjf.com/books-videos/). A seleção dos clipes é do projeto. Por precaução inclui as projeções altas 12101, 13100, 13101 e HR223. O heel hook no chão continua disponível.
- **UFC BJJ Opens** (`ufc_bjj_opens`, `ufc_bjj_opens_final`): 6 min, pontos
  positivos e negativos, passagem 2, sem vantagens, amarração aos 10 s,
  final de ouro só finalização com prorrogação; área octogonal de 4 m de
  apótema.
- **ADCC** Opens/Trials/Worlds (`AdccMatch`, `AdccScoring`): primeira metade
  sem pontos (ou só negativos na final), prorrogações e decisão do árbitro.
  Puxar guarda é permitido na primeira metade, inclusive na final. A partir da
  segunda metade e na prorrogação, custa um ponto após três segundos no chão.
  Área de 8 × 8 m (Opens) ou 10 × 10 m (Worlds). Worlds exige vaga de Trials.
- Saída de área: `IbjjfAreaExit`, `AdccAreaExit`; limites físicos por
  `CageContact`/`OctagonBoundary`.

### Carreira

A carreira é o foco do projeto até segunda ordem (operador, 10/12/2026). Por
isso o EVENTS SHOWCASE saiu do menu e do código.

Fluxo: `MAIN MENU → CAREER MODE → (CONTINUE | NEW CAREER → CREATE A FIGHTER →
FIGHTER BUILD → ORIGIN GYM) → CAREER HUB`; dia de evento: `FIGHT DAY →
BRACKET → LOADING → GrapplingArena → área de aquecimento → próxima luta, ou
POST-FIGHT → HUB`.

- MY FIGHTER fica no menu principal (operador, 13/12/2026), fora das abas da
  carreira: edita identidade e aparência, com o guarda-roupa da carreira salva.
  Toda carreira começa com 21 anos (`CareerState.START_AGE`, um a mais por
  temporada, no cabeçalho); o editor não tem mais o slider de idade.
- Lutador criado começa com overall 60.
- **Build livre e tendências** (operador, 19/12/2026: "vamos montar nosso proprio
  algoritmo de tendências para o estilo de jogo e tomada de decisões da CPU", "assim como
  a 2K faz", "crie hints de builds para novatos e deixe equilibrado", "não se apegue ao
  que existe hoje"; faixa escolhida por ele: 45% a 55% por build pronto, luta ruim direta
  permitida; sem migração de save, ele começa carreira nova). Onde este item contradiz os
  anteriores (tabela de archetypes, `FightStyle` multiplicando o `GamePlan`,
  `FightStyle.tuned`), vale este. A forma das regras veio do REA do MyPLAYER do NBA 2K HQ
  (`analysis/nba2k_hq/README.md`: teto pelo corpo, notas amarradas, preço que cresce perto
  do teto, pontos fortes e fracos, build mais parecido); nenhum dado, nome ou asset da 2K
  entrou, e os números são calibração minha. As tendências na 2K são só campos de 0 a 100:
  a fórmula é nossa. A página do lockercodes que ele indicou recusa pedido direto (HTTP 403, 19/12/2026) e
  não se contorna: nada dela foi lido.
  - **`CafBuild`** (`godot/arena/caf_build.gd`): o jogador escolhe o teto de cada uma das
    13 notas, de 65 (`FLOOR`) até o máximo do corpo (`body_max`: pesado alcança mais força
    e menos cardio e explosão; alto e leve para o peso mais guarda e finalização, menos
    defesa de queda), pagando de um orçamento de 325 pontos (`BUDGET`) com preço que sobe
    a partir de 80, 85, 90 e 95 (`PRICE_STEPS`). Ataque e defesa da mesma área ficam a no
    máximo 22 pontos (`LINK`). Ele começa em overall 60 com a forma dos tetos
    (`start`), e sobe até eles com MC e treino como antes. Os seis archetypes viraram
    builds prontos (`SHAPES`, ajustados ao corpo por `fitted`); mexer num teto torna o
    build próprio, e o archetype passa a ser o pronto mais parecido (`closest`: tecido,
    traits naturais, plano). Mudar o corpo traz os tetos para dentro dele (`settled`).
  - **Tela** (mock do Hallmark em `tools/ui_mocks/caf_build.html`; linhas ESTILO, TETOS,
    CORPO, CONTINUAR): ◀ ▶ no estilo dá um build pronto; nos tetos ◀ ▶ escolhe a coluna,
    ✕ sobe, □ desce, L1 e R1 andam 5. A barra PONTOS DE BUILD mostra o orçamento, cada
    coluna a nota inicial, o teto escolhido e o máximo do corpo (linha tracejada), e
    LEITURA DO BUILD diz como ele luta, os três pontos fortes e fracos, a DESVANTAGEM
    (`BAD_MATCHUP`, da matriz simulada) e os traits naturais. A placa mostra o POTENCIAL.
    A linha "luta como <atleta do roster>" saiu (operador, 19/12/2026: "ninguém sabe
    quem é", sem nomes reais ela não diz nada).
  - **`Tendencies`** (`godot/grappling/tendencies.gd`): 19 números de 0 a 100 por atleta
    (50 = neutro): um por etiqueta de `RouteTags` e quatro modos (ritmo, segurar, risco na
    frente, administrar). Cada build pronto tem as suas (`TEMPLATES`, que reproduzem os
    pesos antigos do `GamePlan`), e o que foi lido das lutas do atleta move cada uma em
    até 25 pontos, vezes a confiança (`trust` = lutas / (lutas + 8), no lugar do corte
    seco de 8 lutas). Peso na roleta da CPU = 20^((t − 50) / 50). `OpponentBrain` lê
    também os modos (segurar posição, administrar a vantagem, caçar finalização na
    frente). O scraper (`style.rs`) calcula as tendências luta a luta: os últimos dois
    anos valem o dobro e evento grande 1,5; entram finalização e família, costas, como é
    finalizado, vitória apertada e vitória sem pontos. Quedas, raspagens e passagens
    continuam fora das fichas. Sem lutas lidas, 40 a 60 sorteados; estreante do circuito
    também (`Tendencies.drawn`). O estilo não mexe mais nas notas: o rival é o build dele
    no overall dele (`CafBuild.at_overall`). O FIGHT DAY diz as três maiores tendências.
  - **Equilíbrio medido** com os cinco builds (BoutSim, 170 lb, 480 lutas por build, cada
    um contra os outros quatro, ruído de ±2): no teto, sapateiro 56%, passador 52,
    wrestler 49, judoca 49, guardeiro 49; no overall 70, wrestler 55, sapateiro 53, judoca
    52, guardeiro 51, passador 46 (o sapateiro passa 1 ponto da faixa no teto). Passador e guardeiro são uma gangorra: com o passador
    de ritmo 25 ele ficava em 40% no overall 70, e com ritmo 40 o guardeiro caía a 40%; o
    ponto que serve aos dois é ritmo 37, queda 57 e puxada 17 (`TEMPLATES`). Na matriz a 75
    (`sim_matchups.gd -- 20 75`): 34% de finalizações, 7,2 pontos por luta, margem 5
    (antes desta mudança, com seis archetypes: 38%, 7,1 e 5). As desvantagens saem dela:
    wrestler perde do guardeiro (35%), guardeiro e passador do sapateiro (33% e 35%),
    sapateiro do wrestler (33%), judoca do passador (43%). Com seis builds eu tinha
    proposto subir a tendência de finalizar, e o operador não quis ("tá ótimo assim").
  - **Builds OP** (operador: "lembre-se de testar as combinações possíveis para não haver
    nenhum espécie de glitch que faça uma build ficar OP").
    `godot/tools/sim_build_space.sh [lutas] [builds sorteados] [planos] [processos]
    [palavras…]` põe cada candidato no próprio teto contra os seis prontos no mesmo corpo:
    prontos em cinco corpos, cada pronto com uma área ou um físico no piso, especialistas
    de uma a três áreas e builds legais sorteados (`SIM_OVERALL=70` joga todos nesse
    overall). Com piso 50 e orçamento 520 um build largava o clinch e ganhava 67%; com
    piso 65 e orçamento 325 o melhor dessa varredura foi o leg locker de 125 lb e 185 cm,
    65% com 80 lutas (±11), e largar uma área rende no máximo 60%. A varredura com os
    builds sorteados não foi repetida depois do piso novo. Regressão com amostra fixa em
    `run_build_tests.gd` (nenhum passa de 70% em 40 lutas).
  - Save antigo: nada foi migrado nem bloqueado. Pelo código, uma carreira anterior
    abre com o build pronto do archetype dela; isso não foi testado.
  Regressão em `run_build_tests.gd`, `run_caf_tests.gd`, `run_traits_tests.gd` e
  `run_career_tests.gd`. Conferido por teste, pelas simulações e por captura offscreen da
  tela em inglês e português; ninguém montou um build nem lutou contra o roster jogando,
  e que a CPU "pareça" o atleta só se vê jogando.
- **Mat Coins** (operador, 16/12/2026: "unir sp com money também, igual a 2K faz",
  "MAT COINS (MC)"; com dinheiro e SP separados o atleta ficava rico, comprava os kits
  e o dinheiro perdia função). Uma carteira só, `CareerState.cash` (a chave do save não
  mudou), escrita "1,250 MC" por `CareerStyle.money`. Paga inscrição, mensalidade,
  custo de vida, kits, notas e traits. Nota e trait custam o preço antigo em pontos
  vezes `CafProfile.MC_PER_POINT` (250, calibração minha): ponto de nota 60 = 750 MC,
  primeiro trait = 3.750 MC. O `CafProfile` gasta da carteira que a `CareerSession`
  injeta (`purse`, `coins`); sem carreira não há o que gastar. Toda luta paga a linha
  FIGHT BONUS do resumo (250, +500 na vitória, +250 por finalização), no lugar dos SP.
  O SP de um save antigo entra como MC ao carregar (`open_wallet`). Bolsas,
  mensalidades e preços dos kits não mudaram, e o equilíbrio de uma temporada ainda
  não foi medido.
- **Treino rende nota** (operador, 16/12/2026: "eu gostei do 1", "aí o grind fica
  muito fácil, não?" sobre 6 blocos por ponto; `CareerTraining`). Cada bloco de treino
  soma trabalho às notas que treina (`CareerState.training`), metade com fadiga 75 ou
  mais. A nota sobe 1 ponto grátis, dentro do teto do archetype, quando o trabalho chega
  a 4 blocos por ponto do preço antigo (12 blocos numa nota 60, 28 numa 80; calibração
  minha), e o ponto conta como comprado. **Escolhas** (operador, 16/12/2026: "treino
  tecnico deixe escolher entre alguns que vao melhorar certas areas", "deixe escolher 3
  exercícios por sessão de gym", "sparring é tipo um treino livre"): ao planejar TREINO
  TÉCNICO o modal pede 1 de 6 drills (`CareerTraining.DRILLS`: passagem, guarda, quedas,
  clinch, finalizações, fugas; lista minha), e FORÇA pede 3 de 6 exercícios
  (`EXERCISES`: agachamento e flexão dão força, arranco e puxada alta explosão,
  kettlebell swing e prancha cardio). O bloco guarda a escolha no próprio id
  (`drill:guard`, `weights:squat+snatch+plank`; `CareerCatalog.action` lê a atividade).
  Sparring trabalha cardio e as duas áreas mais pesadas do `GamePlan` do archetype.
  FOCO DO TREINO mostra as notas que a semana treina e a barra de cada uma. Jogar a sessão é opcional (item **Gyms jogáveis**).
  `godot --headless --path godot -s tools/sim_career_economy.gd -- 3 2` roda temporadas
  simuladas (sem compras, 2 eventos por mês, ~12 min): em 16/12/2026 sobraram 8.948,
  4.236 e 3.236 MC por temporada (11, 5 e 4 pontos de uma nota 60) e o camp deu 6 a 7
  pontos grátis por temporada.
- **Gyms jogáveis** (operador, 16/12/2026: "dois gyms um da propria academia para
  treinarmos os especificos de jj tipo sparring e treino tecnico, e uma academia para
  força que usará uma dinâmica parecida com a 2K", "isso não deve ser uma trava e sim um
  treat", "as duas gyms tem que ter o máximo de detalhismo"). **Simular ou jogar ao rodar o camp** (operador, 17/12/2026: "agora ficou 'jogar agora', não quero
  isso", "tá parecendo que eu estou mexendo num sistema bancário", "assim que escolhemos o
  camp da semana e vamos simular ele escolhe se vamos simular ou jogar", "assim que eu
  termino ainda fica no dia"). O modal do bloco tem um passo só, com as atividades; drill
  e exercícios se escolhem na sala. Ao rodar o camp com algum bloco jogável,
  `CareerCampChoiceModal` pergunta uma vez: JOGAR O CAMP ou SIMULAR. `CampPlay.next` leva
  de sala em sala pelos blocos jogáveis, na ordem, com a imagem voltando do preto, e
  depois do último roda a semana (`CareerHub.run_week`, com o `CareerWeekSim` de sempre).
  Sair de uma sala sem fazer nada deixa o bloco valendo o simulado. O bloco simulado sem
  escolha treina `CareerTraining.TARGETS`. A sessão jogada vale de 1,0 a 1,5 bloco pela nota (`CareerTraining.grade_block`,
  `PLAYED_BONUS`, `CareerState.session_grades`, guardada até a semana rodar); sem jogar,
  vale 1,0. Nada vai para o cartel. `TrainingRoom` é a sala fechada montada em código
  (piso, paredes com rodapé e filete creme, luminárias, `furnish`, `people`), e `GymRoom`
  e `DojoRoom` dizem o que fica onde. **Força** (`GymSession`, `GymRoom`, 14 × 10 m): o
  atleta anda (`VenueStroll`) até o lugar de cada exercício; ✕ entra pelo clipe `_START`,
  repete o do meio e sai pelo `_END`. **Um comando por exercício** (operador, 17/12/2026:
  "sempre R2 e mesmo assim não funciona"; `GymReps`, 6 repetições): o clipe fica parado
  até o controle mexer. Agachamento, RS ↓ desce e RS ↑ sobe, e a nota é não correr
  (1,6 s por repetição). Flexão, L2 desce e R2 sobe, e a nota é não descansar nas pontas.
  Arranco e puxada alta, L2 + R2 juntos quando a marca cruza o meio. Swing, ✕ no topo de
  cada balanço; sem ✕ o balanço morre. A prancha é manter LS contra o balanço por 12 s
  (`GymBalance`). Janelas e ritmos são calibração minha. O HUD não tem texto: a barra, as
  repetições e os exercícios feitos em marcas (`TrainingPips`). A barra (uma anilha por
  lado, gerada de novo no Tripo: "não monte nenhum modelo 3d no código") e o kettlebell
  ficam na palma (`GymSession.grip`, `palm`), e as mãos fecham com o punho do original
  (`HandPoses.FIST_POSE`, `held_pose`). Feitos os três, ele fica solto na sala e sai pela
  porta; ○ também encerra. **Academia** (`DojoSession`, `DojoRoom`, 16 × 12 m): uma `GrapplingArena` em
  modo `training` (sem árbitro, torcida, corners nem cerimônia; só o `FightSfx`) no venue
  `academy`, regra `academy_roll` (placar da IBJJF, 5 min), contra um parceiro com o
  overall e o archetype do atleta. Ele entra pela porta e anda até o parceiro, que espera
  no tatame (operador, 17/12/2026: "deixe eu chegar até o parceiro de treino";
  `DojoRoom.arena_way`); ✕ junto dele começa. Sparring é um rola: vitória 1,0, derrota por
  pontos 0,5, finalizado 0,25. O treino técnico é um específico, escolhido numa faixa
  embaixo (◀ ▶, o par já posto na posição atrás dela). Cada drill usa a posição e os
  comandos de uma aula do Learn to Play (`DRILL_STAGE`), mostrados num cartão como o do
  `PracticeCoach`, com as repetições em marcas e o tempo numa barra; o corte preto com o
  nome aparece uma vez, e a posição volta sem corte ("não entre em tela preta dizendo rep
  1/3"; `PracticeDrills.stage(..., cut = false)`). 3 repetições em 120 s contra um
  parceiro 8 pontos de overall abaixo ("certa dificuldade mas não tão difícil"). Os
  números são calibração minha. **Som**: o original tem um banco de sons dos minijogos de treino
  (`UFC_TRAINING_GAMES`, 19 eventos; tabela, endereços e lacunas em
  `analysis/audio/training_games/README.md`), mas o minijogo e o momento de cada som não
  foram identificados, e nenhum foi ligado; na academia a campainha não toca, o aviso
  de finalização fica mudo e os sons da luta saem 8 dB mais baixos
  (`FightSfx.TRAINING_DB`). No tatame só há tatame e gente (o espaldar saiu, os bonecos
  foram para a faixa de madeira), e todos nas duas salas vestem roupa de treino,
  descalços ("ninguem pode usar tenis ou estar de calça jeans"). O sparring jogado rende
  as mesmas áreas do simulado, não as do `BoutStats`. Equipamento do Tripo em
  `VenueProps.SPEC` (`gym-*`: barra, kettlebell, rack, halteres, árvore de anilhas,
  caixas de salto, rack de medicine balls, barra fixa, armários, ventilador; `dojo-*`:
  boneco, sapateira, troféus, cronômetro, bebedouro, espaldar, carrinho de limpeza),
  fontes em `inputs/arena_models/`. A plataforma de levantamento, os tatames e as
  proteções de parede são caixas em código: as do Tripo vieram grossas ou amassadas.
  Peça nova nunca mais se monta em código (operador, 17/12/2026).
  Regressão em `run_gym_tests.gd`. Conferido por teste e por captura offscreen em OpenGL;
  os comandos, a dificuldade do drill, o volume e o ritmo do rola não foram jogados por
  ninguém.
- **Gyms, terceira revisão** (operador, 17/12/2026: "tá tudo zuado tanto os movimentos
  quanto as dinamicas"). Onde este item contradiz o anterior, vale este.
  **Entrada**: `CampPlay.go` cobre a tela de preto com LOADING antes de montar a sala
  ("aparece uma tela preta [...] a gente acha que travou o jogo"); a câmera do
  `VenueStroll` começa de frente para o atleta e gira para trás dele (`face_camera`), e
  nunca sai das paredes (`camera_room`, `TrainingRoom.inside`). ○ andando não faz nada nas
  duas salas: só ✕ na porta sai. **Força** por ritmo, como na 2K (decisão dele): o clipe
  da repetição toca sozinho e o comando é apertado quando a marca passa pelo pico
  (`GymReps`: agachamento RS ↓, flexão R2, arranco e puxada L2 + R2, swing ✕; a nota é a
  distância ao pico, repetição sem comando vale 0 e a seguinte sai mais lenta; a prancha
  segue no `GymBalance`). O corpo ficava congelado porque o `AnimationPlayer` ignora
  `seek` com `speed_scale` 0. ○ durante o exercício larga com o clipe `_END` e as
  repetições feitas valem. As barras e os kettlebells já estão no chão de cada estação
  (`GymRoom.RESTS`, onde o próprio clipe os pega; as barras da parede saíram); ✕ junto
  da estação faz o atleta andar até o lugar e virar para o espelho. `GymGrip` leva a
  peça para fora das cápsulas do corpo e as mãos até ela por IK de dois ossos; as mãos
  fecham e abrem nos segundos de `GymSession.GRAB_SEC`. Cada clipe do Mixamo recomeça
  com o quadril na origem (o corpo pulava até 26 cm entre início, repetição e fim):
  `GymSession._switch` desloca o rig pela diferença (`GymGrip.root_at`).
  `godot --headless --path godot -s tools/measure_gym_grip.gd` mede vão e
  atravessamento: com a peça na mão, o vão caiu de até 6,4 cm para 0,2 cm na barra e
  1,9 cm no kettlebell da puxada, e a peça dentro do corpo de até 3,9 cm para 0.
  **Peça na mão** (operador, 17/12/2026: "a barra nem o kettlebell estão nas mãos, tá
  fantasma"). O kettlebell do swing se chamava `kettlebell2` na cena e era tratado como
  barra, com as mãos a 40 cm uma da outra: agora o exercício diz a peça
  (`GymSession.holds_bell`). A pegada é o oco do punho (média de `GRIP_BONES`), não o nó
  dos dedos; o punho gira para os dedos correrem ao longo da barra (`_wrap`); a peça
  fica dentro do alcance dos braços (`within_reach`, `ARM_SHARE` 0,94); o IK repete até
  8 passadas amortecidas. `restore()` devolve posição, rotação e escala dos ossos do
  braço: só a rotação voltava, e o braço esquerdo crescia 8 cm ao longo da sessão.
  Medido na sessão rodando: vão de até 0,3 cm e peça fora do corpo nos quatro exercícios
  com peça. Conferido por teste, pela medição e por fotos de perto das mãos; as
  animações inteiras não foram vistas rodando. O bloco
  passa a treinar os exercícios feitos, não os planejados. **Academia**: ✕ junto do
  parceiro sempre abre a faixa com ROLA LIVRE e os seis específicos, começando no que o
  bloco planejou ("tá indo pro sparring direto"); ○ na faixa devolve o atleta à sala. No
  fim o placar some e um cartão no meio diz o resultado e quanto o bloco vale, com ✕
  CONTINUAR; depois ele fica solto e sai pela porta. Saíram o aro do tatame e a lixeira
  da porta; as estantes de troféu ficam a 0,9 m da logo. Janelas, ritmo e tempos são
  calibração minha. Regressão em `run_gym_tests.gd`. Conferido por teste, pela medição e
  por captura offscreen em OpenGL; nada foi jogado com o controle.
- **Sem trava de energia** (operador, 17/12/2026: "não quero essa trava"). A inscrição
  não pede mais 40 de energia para o evento (`CareerSession.register_block_reason`), e a
  energia planejada só é presa entre 0 e o máximo (`CareerWeek.planned_energy`).
- **Cabeçalho da carreira** (operador, 17/12/2026: "tudo desalinhado e vazando a div"). A
  placa de MC, energia e seguidores mede o conteúdo e cresce para a esquerda
  (`CareerHeader._fit_resource_plate`). Regressão em `run_career_tests.gd`
  (`_test_header_fits`, inglês e português com números de sete dígitos).
- **Ajustes de 18/12/2026** (operador, jogando a 0.8.4: "quanto mais eu jogo mais bugs eu
  encontro"). Onde este item contradiz os anteriores, vale este. Conferido por teste e por
  captura offscreen do camp, do quadro e da chave; nada foi jogado com o controle.
  - **Força**: plataformas e tatames são nível do piso (`VenueWalkway.add_level`), a base
    da peça fica no piso e na mão ela não desce dele (`GymGrip.lowest`). O braço dobrava
    até 65° num clipe de braço reto porque o alcance contava meia palma (`ARM_SHARE` 0,97,
    palma inteira). Só a repetição acertada conta: 6 acertos ou 10 tentativas
    (`GymReps.ATTEMPTS`, calibração minha), a zona acende no acerto e a barra escurece no
    erro; ✕ no swing não reinicia o exercício. Fica por resolver: no fundo do swing o
    kettlebell atravessa o short.
  - **Um bloco por vez** ("ele vai direto para o outro gym, tem que voltar pro career
    menu"). Sair de uma sala volta ao hub na aba de treino (`CampPlay.back`), com o bloco
    marcado "JOGADO ×1,xx" e sem rodar a semana. □ de novo pergunta pelo próximo bloco
    (JOGAR ESTE BLOCO ou SIMULAR O RESTO). `CampPlay.go` solta o foco antes da capa preta.
  - **Academia**: sparring são 2 rolas de 5 min, sem escolha (`DojoSession.ROLLS`; a
    nota é a média). No treino técnico, ✕ junto do parceiro abre um painel lateral
    (`DojoChoicePanel`: EM PÉ, POR CIMA, POR BAIXO; agrupamento meu) com o par parado onde
    está; nada é posado nem congelado antes do ✕. Depois do resultado o atleta fica a
    1,2 m do parceiro, fora do bloqueio dele. A sessão pausa com o jogo e o painel some na
    pausa.
  - **Música nas salas**: abafada (`SoundtrackPlayer.set_muffled`: −26 dB e passa-baixa
    em 900 Hz, calibração minha), sem o cartão da faixa e sem R3 trocar de música.
  - **Idioma**: fechar OPTIONS monta o menu principal de novo
    (`TitlePresentation._close_options`).
  - **HUD de finalização**: cabeçalho, octógono, barra, reserva e uma linha de glifos
    (RS, e L3 SOLTAR no ataque). Saíram a linha de estágio, SPEED / POWER / EFFORT e o
    parágrafo.
  - **Pausa**: RESUME, MOVES e uma saída que quem monta a arena define
    (`PauseMenu.set_leave`). Luta da carreira: LEAVE FIGHT, derrota por desistência, com
    um segundo ✕ para confirmar. Aquecimento: LEAVE THE EVENT. Academia: LEAVE THE ACADEMY.
    QUIT TO MAIN MENU só fora da carreira (Learn to Play). RESTART saiu de todas.
  - **Rodapé do camp**: a projeção (fonte 16, uma linha) à esquerda e o botão à direita,
    medido dentro da árvore (o glifo □ só entra na largura ali). Legendas FAZER O CAMP e
    IR PARA A ARENA.
  - **Letreiros das arenas** ("tem textos no ar", "passando por cima de logos"). Todo
    `Label3D` de arena escreve profundidade (`AdccHallProps.venue_label`,
    `ALPHA_CUT_OPAQUE_PREPASS`): transparente, trocava de ordem com as logos conforme o
    ângulo. Os títulos encolhem para caber na superfície (`BOARD_TITLE_M`,
    `BANNER_TITLE_M`, `BACKDROP_TITLE_M`), e o "MAT 0n" solto sobre a mesa do ADCC saiu.
  - **Torcida do ADCC Open e Trials**: de 98,5% para 55% na primeira fila até 18% na
    última (`AdccGrandstand.FRONT_FILL`, `BACK_FILL`, calibração minha).
  - **Apresentação**: o ADCC abre nos planos de canto como os outros eventos; a câmera
    descendo do alto (`ARENA_PAN`) saiu.
  - **60 FPS** ("tivemos queda de fps", ADCC Open e IBJJF num Mac M4). Não há Mac aqui e
    a causa não foi medida. `godot --headless --path godot -s
    tools/measure_arena_draws.gd -- [ruleset…]` conta o que a cena pede, e com janela
    (xvfb) o que foi desenhado: IBJJF 2,9 M triângulos e 499 chamadas por quadro, ADCC
    3,0 M e 530 (OpenGL, já com a torcida menor). `RenderBudget` agora baixa a resolução
    3D quando os quadros chegam atrasados (`LATE_SHARE`), mesmo que o relógio da GPU diga
    pouco, e só sobe depois de 12 s em dia (inferência: no Metal esse relógio pode vir
    zerado). Cabelo de quem não luta, olhos, cílios e dentes não entram nas sombras
    (`FighterRig.person`). Depende do operador medir no M4.
  - **Braus** nivelada com as outras FIGHTWEAR: nível regional, 2.000 seguidores, 700 MC
    por missão, missão de 1 pódio (valores meus).
  - **Tatame da luta** (24/12/2026). O sorteio por chave vale até a final, inclusive
    no Mundial. O absoluto tem seu próprio sorteio (`CareerTournament.mat_label`).
    A chave, o placar e o caminho usam o mesmo número. O ginásio se desloca para
    colocar o tatame sorteado na origem. O Mundial monta o palco já deslocado.
  - **Replay de finalização** (24/12/2026). `SubmissionHighlight` guarda até sete
    segundos de poses e câmera. Só as vitórias por finalização exibem o replay
    após o tap e, na carreira, salvam o arquivo local em `user://highlights/`.
    A linha da vitória no histórico abre o replay com ✕. O replay imediato usa
    a arena já carregada e esconde os atletas, suas sombras de contato e o árbitro
    ao vivo durante a reprodução. No histórico, `EventVenue` reconstrói o cenário
    pelos dados do evento e do tatame gravados no arquivo. Para arquivos antigos,
    a organização e o nome do evento indicam o cenário provável, com tatame padrão.
    Conferido por captura offscreen em OpenGL no IBJJF Open e no ADCC Open, um quadro
    parado de cada modo. No replay do histórico as cadeiras dos coaches ficam vazias.
  - **Andar menos**: a caminhada antes da luta começa a até 9 m do canto, fora do tatame
    (`VenueWalkway.near_start`; eram 21 a 42 m desde o aquecimento).
  - **Quadro de objetivos** (`ArenaQuests`, escolha dele: quadro com seta). No alto à
    direita na caminhada e no aquecimento: ▲ ▼ marca uma linha, a marcada mostra uma seta
    para o lugar e os metros, L3 recolhe para uma linha. R1 PRÓXIMA LUTA, com o tatame, é
    a primeira linha (o prompt fixo embaixo saiu). Nada no chão.
  - **Desfoque da câmera mais barato** (operador: a queda de FPS "acho que foram as
    modificações que fizemos na camera, mas ficou muito bom e eu não quero abrir mão").
    `BroadcastFocus` pede o desfoque em caixa e qualidade baixa, sem jitter; a lente e as
    quantidades não mudaram. `OPEN_MAT_FOCUS=0` abre o jogo sem a lente, para comparar
    no M4. Em 29/11 o desfoque custava ~10 ms na Iris Xe com MSAA 4× (`CinematicLens`),
    e a qualidade mais baixa não mudava isso lá. Não medido no Mac.
  - **MAT 0n do ADCC**: fica só pintado no tatame, como na IBJJF (operador: "pode ficar
    no tatame mesmo"); o da mesa não volta.
- **Ajustes de 18/12/2026, terceiro lote** (operador, jogando a 0.8.5). Onde este item
  contradiz os anteriores, vale este. Conferido por teste; nada foi jogado com o controle.
  - **Quadro nos gyms**: `ArenaQuests` também na força (uma linha por exercício ainda
    por fazer, com seta até a estação, e a porta) e na academia (parceiro e porta). Some
    durante o exercício e o rola, porque lê ▲▼ e L3. "Eu não vi o do plank disponivel":
    a prancha existia sem nada que dissesse onde; o teste agora anda até ela.
  - **Acertos e erros** ("tem que contabilizar execuções boas e execuções ruins para os
    comandos valerem de fato"). `GymReps.marks` guarda cada repetição (1 acerto, −1
    erro) e as marcas sobre a barra mostram as duas (`TrainingPips.show_marks`). A nota
    é a soma dos acertos dividida por `max(REPS, repetições feitas)`: 6 perfeitas com 3
    erros valem 0,67 (antes 1,0). A prancha é lida em trechos de 2 s
    (`GymBalance.marks`). Calibração minha.
  - **Tatame de verdade** ("o octagon muda mas continua no mesmo lugar", "é só manter
    como está e a luta vai pra aquele espaço"; UFC BJJ Opens, IBJJF e ADCC Open/Trials).
    `EventVenue.renumber` saiu: os números pintados não mudam. A luta é montada na
    origem em todo o jogo, então o salão é que vai para `−EventVenue.mat_center(rules)`
    (`EventVenue.play_on`); treliça, bancos de luz e a luz de luta dos Opens ficam sobre
    a luta, a luta de fundo daquele tatame vai para o tatame padrão
    (`IbjjfBackgroundBouts.in_play`) e as cadeiras de corner olham para o tatame certo.
    `VenueWalkway.for_rules` devolve o caminho já deslocado (`play_on`); `for_hall` é o
    do salão, de onde a mobília é posta. Os mapas assados não mudam. Num tatame de borda
    a câmera pode ter parede ou arquibancada vazia atrás (aceito por ele). Não visto em
    imagem: só os testes de caminhada.
  - **Lutas de fundo congeladas ou em pose A** ("todo mundo ficou congelado", "quando eu
    não foco a câmera numa luta ela congela", "todos os personagens ficam em A POSE").
    Causa lida no código: `IbjjfBackgroundBouts` parava de posar com a resolução 3D em
    0,62 ou menos, e desde 18/12 o `RenderBudget` baixa a resolução com quadros
    atrasados; par que nunca posou fica no repouso. Agora posa sempre, mais devagar
    (`pose_step_sec`). Que isso explica tudo o que ele viu é inferência: não foi
    reproduzido rodando. O teste confere que ninguém do salão fica sem quem o pose numa
    arena parada.
  - **Quadro depois das lutas**: a caminhada ao pódio tem a linha IR AO PÓDIO. No
    aquecimento, ALONGAR e SENTAR viraram ÁREA DE AQUECIMENTO, que só aparece com luta
    pela frente. Com o evento terminado, SAIR DO EVENTO leva ao menu da carreira sem
    desistência e com o resultado guardado (já era assim; agora há teste).
  - **Torcida do UFC BJJ Opens**: 20% → 10% (`UfcOpensStands.OCCUPANCY`, calibração minha).
  - **Representantes** ("invente nomes para os representantes de cada
    marca/podcast/revista"): `CareerCatalog.REPRESENTATIVES`, uma pessoa inventada com
    cargo por marca, veículo e organização; a conversa mostra a logo, o nome da pessoa e
    o cargo. FloGrappling News e VF Comunica seguem sem pessoa. Nenhum nome real.
  - **Instrucional paga uma vez** ("só paga na hora depois acaba"): `CareerMedia
    .course_fee` (1.800 a 9.000 MC, seis vezes o royalty antigo), nada no fechamento do
    mês; cursos de saves antigos deixam de pagar. O convite volta a cada grande ato
    (`instructional_due`): o primeiro com 1.500 seguidores, depois a cada 5.000
    seguidores a mais ou ouro em Grand Slam da IBJJF. Valores meus; ouro no ADCC ainda
    não conta.
  - **RS rola a conversa** (`CareerConversation.roll`), com o glifo RS só quando a
    conversa não cabe.
- **Roster e rankings** (operador, 19/12/2026: "os atletas do pódio não refletem quem
  eu lutei", "15 de cada categoria", "hoje também não temos rating de atletas nem vida
  para eles o ranking é só da minha categoria, faça dois rankings também o da ibjjf e o
  da flograppling"). Onde este item contradiz os anteriores, vale este. Conferido por
  teste; nada foi visto em imagem nem jogado.
  - **Pódio**: `CareerPodiumCeremony` vestia `face_<número da chave>` e ignorava o
    `RivalBody` da luta. Agora os dois usam `ArenaSetup.dress_rival` (rosto, altura,
    porte, cabelo e tecido da academia pelo nome do rival).
  - **Scraper**: `cargo run --release --manifest-path tools/roster_scrape/Cargo.toml --
    analysis/cache/roster godot/assets/career/roster.json`. Lê o ranking sem quimono
    adulto faixa-preta da IBJJF (duas páginas por categoria) e a lista A-Z e a página de
    cada atleta no BJJ Heroes (cartel, finalizações por tipo, posição favorita). Página
    já baixada no cache não é pedida de novo. A FloGrappling recusa pedido direto (HTTP
    406) e não se contorna: a lista dela vem de `analysis/cache/roster/flo.tsv`
    (`categoria em libras<TAB>posição<TAB>nome<TAB>equipe`), que o operador gera com o
    prompt de `Downloads\open-mat-prompts\flograppling-ranking.txt`. As nove classes
    da Flo alimentam as nove categorias da IBJJF na mesma ordem. O cache fica fora do
    git; só o `roster.json` entra. O Nogipedia serve de ficha, como o BJJ Heroes
    (operador, 19/12/2026: "não precisa pegar nada dos rankings"): a página do atleta,
    achada pelo `sitemap.xml`, dá o ano de nascimento e o cartel, que vale antes do
    cartel do BJJ Heroes. O `robots.txt` dele pede 10 s entre pedidos e veta `/api/`.
  - **Regras do scraper** (`roster.rs`): as duas listas se intercalam por posição e a
    mesma pessoa entra uma vez (primeiro e último nome), 15 por categoria, 135 no total.
    O primeiro nome fica e o sobrenome vem de uma lista (`game_name`, o único lugar a
    mexer se os nomes tiverem de se afastar mais). Archetype: chaves de perna em 45% das
    finalizações, depois a posição favorita escrita na página, depois o tipo de
    finalização, senão sorteio. Overall de 86 (primeiro) a 62 (décimo quinto), peso até
    3,5% abaixo do limite, país sorteado. Calibração minha. Com cartel lido em 69 dos
    135; os outros têm cartel gerado pela posição.
  - **No jogo**: `CareerRoster` lê o arquivo. `CareerTournament._from_roster` troca o
    rival sorteado pelo atleta do roster da categoria mais próximo em overall (até 3
    pontos, `ROSTER_REACH`), cada um uma vez; no Absolute, de qualquer categoria. Um
    Open traz poucos deles e o resto do campo segue gerado; Grand Slam e Worlds são
    quase só roster. O `RivalBody` usa o nome para altura e porte e completa o
    que faltar no `look` do rival.
  - **Vida**: ao fechar uma chave, `CareerRoster.record_cup` grava em
    `CareerState.roster_log` as lutas ganhas e perdidas de cada atleta do roster, a
    medalha (ranking da IBJJF) e os pontos da Flo. Eventos sem o jogador não são
    simulados: a temporada dos rivais é ganha ao longo do calendário a partir da posição
    real (`ibjjf_base`, `flo_base`).
  - **Rankings** (`CareerRankingTab`): ▲ ▼ troca IBJJF e FLOGRAPPLING, ◀ ▶ a categoria,
    com PESO POR PESO depois da última na Flo. Cada linha tem cartel e OVR. O atleta só
    aparece na própria categoria e no peso por peso. `FloRanking` é fórmula minha:
    vitória em evento da IBJJF ou do ADCC vale 10 mais o overall do rival acima de 55,
    medalha 40, 20 ou 10 vezes as estrelas, e na virada do ano todos ficam com metade.
    `IbjjfRanking.RIVALS` saiu; o prêmio da temporada é contra o roster da categoria.
  - **Ranking ABSOLUTO da IBJJF** (operador, 19/12/2026: "tem que ter ABS no ibjjf que
    é o equivalente ao P4P na flograppling"): depois da última categoria
    (`IbjjfRanking.ABSOLUTE`). A medalha de um Absolute conta só ali (resultado com
    `absolute`; save antigo é migrado pelo nome do evento) e não mais na categoria. Todo
    o roster está na tabela, e a temporada de cada rival vale a da categoria vezes
    `open_share` (o peso: um galo quase não pontua). O prêmio da temporada segue só o da
    categoria. Calibração minha.
  - **Circuito vivo** (operador, 19/12/2026: "overall descem e sobem conforme a idade",
    "tem um peak age para o potential e depois disso é descendente, a cada ano vão
    surgindo novos lutadores no circuito, alguns se aposentam", "nosso atleta envelhece
    também obvio"). `CareerCircuit`, com tudo em `CareerState.circuit` (`ovr`,
    `retired`, `rookies`) e sorteios com semente do atleta e do ano. O `roster.json` é a
    primeira temporada; `CareerRoster.all(state)` e `in_division(divisão, state)` dão o
    circuito do ano. Idade = ano menos `born` (do Nogipedia, senão sorteado para 22 a
    34 anos). Pico de 27 (leves) a 30 (pesados), um ano antes para wrestler e judoka e
    um depois para guardeiro e passador. Potencial: o overall de quem chegou no pico,
    acima dele quanto mais novo; na tabela vira letra (A+ a D). Na virada do ano
    (`new_year`): +1 a +3 até um ano antes do pico, −1 a +1 em volta dele, depois −1, −2
    e −3. Aposentadoria a partir dos 33, com chance que cresce com a idade e com overall
    abaixo de 70, e certa aos 40. Cada vaga recebe um estreante de 20 a 23 anos,
    overall 58 a 66, potencial 70 a 92, nome gerado, academia e estilo de alguém do
    circuito. As bases de ranking acompanham o overall. A FloGrappling News avisa quem
    saiu e quem chegou. A tabela de RANKING tem IDADE, OVR e POT. **O atleta do
    jogador**: passado o pico (pela categoria e pelo archetype), cada virada de ano tira
    1 ou 2 pontos de força, cardio e explosão e baixa o teto delas junto
    (`CafProfile.age_wear`, até 25 por nota); as técnicas não caem, e ele não é
    aposentado. Todos os números são calibração minha; nenhuma temporada foi jogada.
  - **Estilo individual** (operador, 19/12/2026: "vamos montar um estilo com base
    nisso, tem que ser detalhista nesse ponto"). `style.rs` do scraper lê o histórico
    luta a luta do BJJ Heroes e do Nogipedia (o mais longo dos dois, nunca somados:
    listam as mesmas lutas) e grava em cada atleta `style`: `finish` (vitórias por
    finalização em 100), `attack` e `weak` (braço, estrangulamento, perna, do que ele
    finaliza e do que o finaliza), `subbed`, `back`, `signature` (as duas finalizações
    mais usadas) e `temper`. Com 8 lutas ou mais o estilo é lido (69 dos 135,
    `profiled`); os outros recebem um sorteado em volta do archetype, para dois do mesmo
    archetype não lutarem igual. Forma dos últimos dois anos e vitórias em evento grande
    mexem até ±3 no overall. Quedas, raspagens e passagens não estão nas fichas: só as
    finalizações e o que não é finalização. No jogo, `FightStyle` multiplica o
    `GamePlan` do archetype (de 0,5× a 2× por etiqueta, e o ritmo), troca pontos entre
    notas sem mudar o overall (`tuned`) e põe na frente os traits que as lutas indicam
    (`signs`); vale na luta e no `BoutSim` (`GrapplingAttributes.style`). O FIGHT DAY
    mostra as finalizações e a taxa dele (`FightStyle.scouting`). Medido com 413 lutas
    simuladas entre atletas do roster, todos com overall 75: archetypes de 38% a 58%
    contra o campo, finalizações 55% com os estilos e 52% sem eles. Fatores são
    calibração minha.
  - **Kits de marca** (operador, 19/12/2026: "os que estão em rankings mais altos eles
    não podem usar kits genericos e sim os kits das marcas", "Hayabusa é padrão ufc bjj
    quando a luta é no bowl"). Os 5 melhores de cada categoria no ano
    (`CareerRoster.brand_kits`, `KIT_PLACES`) vestem camisa e short de uma marca da
    STORE, fixa por atleta, nunca Hayabusa; os outros seguem com o tecido da academia.
    Se o kit for o mesmo que o jogador veste, o rival fica com o da academia. Vale na
    luta e no pódio (`Entrant.kits`, `arena.red_kits`). No UFC BJJ do bowl `EventKits`
    segue vestindo todos com o kit da organização. Não visto em imagem.
  - **Relações** (operador, 19/12/2026: "faça eles interagirem entre si e com nosso
    lutador, propondo desafios, ou virando rivais ou virando amigos, isso pode render
    seminarios juntos e oportunidades, mais ou menos seguidores"). `CareerRelations`,
    com `CareerState.relations` de −100 a 100 por atleta: RIVAL até −40, AMIGO a partir
    de 40. Muda pela luta conforme o `temper` dele (respeitoso aproxima, provocador
    afasta, mais ainda se foi finalizado), pela entrevista sobre ele e pelas respostas
    às mensagens dele. O rival desafia para a próxima chave em comum
    (`CareerState.challenge`; aceito, ele entra na chave mesmo num Open): vencer paga
    250 seguidores, perder tira 150, recusar tira 60. Luta contra rival declarado vale
    +150 ou −100. O provocador escreve depois da luta, e a resposta é humilde ou não. O
    amigo convida para um seminário a dois (600 MC mais um quinto dos seguidores, +80
    seguidores) ou para uma semana de camp junto (+0,25 em cada bloco de treino). No
    máximo uma mensagem de atleta a cada 3 semanas, e nenhuma ocupa bloco nem trava a
    semana. Entre eles: na primeira semana de cada mês a FloGrappling News noticia a
    rixa de dois de uma categoria, e quem for mais longe numa chave com os dois leva 20
    pontos no ranking da Flo. RIVAL e AMIGO aparecem ao lado do nome no RANKING e no
    FIGHT DAY. O painel do atleta sob o cursor no RANKING não foi feito. Todos os
    números são calibração minha.
  - **Patrocínio escolhido** (operador, 19/12/2026: "deixar selecionável qual
    patrocínio podemos escolher, baseado nos critérios de aceite de cada marca, igual no
    NBA2K, os representantes das marcas só te mandam mensagem sobre eventos/renovação
    subir o tier, quests"). Em ENDORSEMENTS & DEALS, ✕ numa marca com todos os critérios
    cumpridos pede confirmação e o segundo ✕ assina (`CareerPartnersModal.pick`,
    `CareerSponsorship.choose`); assinar encerra a marca da mesma categoria, de qualquer
    nível. Os contratos de exclusividade também se assinam ali
    (`CareerMedia.choose_contract`). Proposta de marca e de contrato por mensagem não
    existe mais (a espera de 12 semanas saiu); proposta pendente num save antigo some ao
    carregar. Só a renovação ainda chega por mensagem. Os itens anteriores que dizem
    "as propostas chegam por mensagem" e "nada se assina ali" descrevem a regra antiga.
  - **Foto do UFC BJJ**: a que o operador mandou (`inputs/venue_photos/ufc_bjj.png`,
    em pé) no PRÓXIMO EVENTO da CENTRAL, que mostrava a do torneio da IBJJF, e no
    calendário (`CareerCalendarTab.UFC_BJJ_PHOTO`); a antiga `ufc-bjj-event.jpg` saiu.
- **Cinturões do UFC BJJ** (operador, 19/12/2026: "UFC BJJ só tem 4 categorias masculinas
  implemente nas regras, vamos ter que selecionar alguns do roster ou gerar lutadores no
  roster com base nesses para deterem os cinturões"; a tabela que ele mandou lista cinco, e
  são as cinco que entraram). `CareerUfcBjj.DIVISIONS`: BANTAMWEIGHT 135 lb, LIGHTWEIGHT
  155, WELTERWEIGHT 170, MIDDLEWEIGHT 185 e LIGHT HEAVYWEIGHT 205 (limites usuais do UFC,
  não lidos de um regulamento do UFC BJJ). Quem pesa mais luta no LIGHT HEAVYWEIGHT:
  ninguém fica fora da organização pelo peso (escolha minha). Cada categoria é o roster
  naquela faixa de peso (`pool`), e o cinturão começa com o melhor overall dela
  (`CareerState.ufc_belts`); nenhum atleta novo foi gerado e nenhum nome real entrou. No
  Fight Night o rival é um desses atletas, o de overall mais perto do atleta mais 2 por
  vitória seguida, sem repetir os dois últimos. Com 3 vitórias seguidas em Fight Night
  (`RUN_FOR_TITLE`, `ufc_run`) a próxima é pelo cinturão, contra o campeão, na regra
  `ufc_bjj_title` (round de campeonato no empate, entrega do cinturão do `BeltHandover`).
  Campeão, toda luta é defesa contra o melhor desafiante; perder entrega o cinturão a quem
  venceu. Ganhar o cinturão dá 500 seguidores. Cinturão de quem se aposentou vai para o
  melhor da categoria; fora isso os cinturões só mudam em luta com o jogador. O RANKING
  ganhou a tabela UFC BJJ (▲ ▼), com o campeão na primeira linha. Os UFC BJJ Opens seguem
  com as categorias da inscrição. Números são calibração minha. Regressão em
  `run_career_tests.gd` (`_test_ufc_bjj_belts`). Conferido só por teste.
- **Os melhores nos eventos grandes** (operador, 19/12/2026: os tops da IBJJF e da Flo não
  iam aos slams, "no abs desses eventos também está indo pouca gente"). O campo sorteava um
  overall pelo nível do evento (62 a 72 num Grand Slam) e só trocava pelo atleta do roster
  a até 3 pontos: ninguém acima de 75 aparecia. Agora, em Grand Slam, Worlds, ADCC Trials e
  ADCC Worlds, `CareerTournament.attending` chama o roster da categoria do melhor para o
  pior: cada um vem a 80% dos Grand Slams e Trials e a 95% dos Worlds (sorteio fixo por
  evento e atleta), e as vagas que sobram seguem geradas. O Absolute desses eventos tem 8 a
  16 atletas (`MAJOR_ABSOLUTE_FIELD`; nos Opens segue 3 a 8), com 60% do roster acima de
  76 kg. Percentuais são calibração minha. Regressão em `run_bracket_tests.gd`
  (`_test_tops_come_to_the_slams`). A dificuldade de um Grand Slam sobe com isso e não foi
  medida.
- **Seguidores sem teto** (operador, 19/12/2026: "10000 followers é o limite? Eu bati isso
  e não aumento mais"). O teto de 10.000 saiu de todo ganho.
- **Uma marca por categoria de cada vez** (operador, 19/12/2026: "bloqueie o sign de outras
  marcas quando eu estou vigente em uma marca"). Com contrato vigente numa categoria,
  nenhuma outra marca dela assina (`CareerSponsorship.can_sign`); a linha diz BLOQUEADA
  PELO SEU CONTRATO. O item **Patrocínio escolhido**, que diz que assinar encerra a marca
  da mesma categoria, descreve a regra anterior.
- **Ajustes de 19/12/2026 depois da 0.9.0** (operador, jogando). Conferido só por teste.
  - **Inscrições adiantadas sumiam, e cards do UFC BJJ sob contrato da FloGrappling**: a
    cada carregamento `CareerUfcInvite.restore_booking` reservava de novo um convite antigo,
    e `book` devolvia todas as inscrições de quem tinha qualquer contrato. Agora só o
    contrato do UFC BJJ fecha as outras inscrições, e um contrato que fecha o UFC BJJ tira
    o card em vez de reservá-lo.
  - **Cartel do roster vivo** (`CareerRoster.live_week`): só mudava o cartel de quem
    dividia a chave com o jogador. A cada semana, quem foi a um evento da IBJJF ou do ADCC
    da semana anterior (20% do roster num Open, 80% num Grand Slam ou Trials, 95% num
    Worlds) vence lutas pelo overall até perder uma. Só cartel: os pontos de ranking dos
    rivais seguem vindo das bases. Calibração minha.
  - **ADCC Trials com 16** (era 8: "cai direto nas quartas de final").
  - **Coach do vencedor** levanta um passo à frente da cadeira, no chão
    (`CornerCoaches.STAND_AHEAD_M`); levantava dentro dela. Que era isso o "corner
    atravessando cadeiras" é inferência.
  - **Placa da Push Press** também bloqueia na caminhada até o pódio
    (`CareerPodiumCeremony._walk_to_podium`); só bloqueava na área solta depois dele.
  - **De tênis, afundado até a canela** no pódio e no tatame: o `MatContact` assenta o
    corpo na pele desenhada mais baixa, e com o pé escondido pelo tênis era o tornozelo.
    Um pé invisível conta para o apoio (`MatContact.SOLE_META`).
  - **Depois do pódio a câmera fica à frente do atleta**, no salão: atrás dele está o
    painel, e ela entrava nele ("fica tudo preto"). RS gira.
- **Sem camisa no ADCC** (operador, 19/12/2026: "em eventos do adcc deixa a escolha de
  lutar ou não com a rashguard, lá é permitido lutar sem camisa"). A inscrição de todo
  evento do ADCC tem a linha RASH GUARD (`CareerEntryModal`, `CareerState.adcc_shirtless`,
  a escolha vale até ser trocada). Sem camisa o atleta veste só o short
  (`HumanClothes.SHIRTLESS`, `HumanAssembler.BARE_CHEST`); os rivais seguem de camisa. Não
  visto em imagem.
- **Ajustes de 20/12/2026** (operador, jogando a 1.0.0). Onde este item contradiz os
  anteriores, vale este. Conferido por teste e por captura offscreen do braço erguido;
  nada foi jogado com o controle.
  - **Drill técnico sem luta** ("o tempo é corrido e tem contagem de pontos no drill
    tecnico, fora que o CPU ataca, ele tem somente que tentar defender, e quando chega em
    0:00 fica travando e resetando para o meio"). O drill rodava a regra `academy_roll`
    inteira: o relógio de 5 min da luta acabava antes dos 120 s do cartão e a posição era
    posta de novo sem parar. Agora o drill liga `arena.practice` (sem relógio de luta,
    sem pontos e sem placar; ficam o cartão e as barras de energia) e o parceiro é
    `OpponentDriver.defend_only`: bloqueia transições e defende finalizações, não inicia
    nada. O sparring não mudou.
  - **Contrato exclusivo do UFC BJJ** ("se ele é campeão do UFC BJJ ele não pode competir
    IBJJF nem ADCC"; depois de ver a primeira versão, com um terço do roster fora: "acho
    que só o campeão tem contrato exclusivo vamos fazer 3 por categoria terem contrato
    exclusivo assim o roster não fica tão debilitado", "só atletas de ponta recebem esses
    contratos"). `CareerUfcBjj.exclusive`: em cada uma das cinco categorias, o dono do
    cinturão e os melhores por overall até somar 3 (15 no roster). Só esses ficam fora
    das chaves, dos rankings da IBJJF e da Flo, do cartel vivo e dos kits de marca
    (`CareerRoster.circuit`, que `in_division` usa). Todo o resto do roster segue na
    IBJJF e no ADCC e ainda pode ser chamado para um Fight Night. Quem são os 3 acompanha
    as notas a cada ano. A última categoria do UFC BJJ recebe todos acima de 185 lb. As
    relações com atletas dos dois lados continuam. Nenhum atleta do roster tem contrato
    com a FloGrappling.
  - **Pós-luta (21/12/2026).** Depois da interrupção, um corte separa os atletas no centro. Quem está no chão se levanta com `MX_SITUP_END` ou `MX_PUSH_UP_END`, conforme a orientação do peito. Saiu a comemoração solo. O aperto opcional ajusta o contato pelas palmas entre 1,5 e 2,1 s. Regressão em `run_ceremony_tests.gd`.
  - **Braço erguido de volta, aperto de mão opcional** ("as vezes os bonecos travam, as
    mãos não encaixam no aperto de mão, vamos fazer o aperto de mão opcional e voltar com
    a cerimonia de erguer o braço, mas dessa vez sem aqueles erros grotescos de braços
    torcendo"; sobre a primeira foto: "tá tudo torto", "afaste os dois e deixe o juiz
    centralizado no meio"; sobre a segunda: "a mão do juiz tem que estar no pulso do
    lutador, não tem essa animação e mapeamento de ossos no original?"). O corpo do
    árbitro é o gesto de anúncio do original, de volta à biblioteca (`referee.mpc`
    JA408 com a mão esquerda, JA409 com a direita, escolhidos em `0x82e94378` e
    `0x82cb7468`; `Referee.announce`): ele espera atrás da linha, dá o passo, pega um
    pulso em cada mão (YATR 212 no quadro 23) e fecha os dedos (evento 52, pose 25).
    Medido no rig: o quadril avança 0,52 m, a mão que ergue fica a 1,66 a 1,72 m de
    altura e a outra a 1,05 m, as duas 0,5 m à frente do quadril, do segundo 0,9 ao
    3,6. O original não tem clipe de lutador para esse momento (`common_9.mpc` J/B só
    tem as esperas, as comemorações e as caminhadas), então os braços dos lutadores
    são nossos: o do vencedor como descrito abaixo, e o braço do perdedor balança
    inteiro, sem dobrar, na direção da outra
    mão do árbitro, que vem o resto do caminho (`_give_wrist`; dobrado por IK ele
    rolava: "o braço do perdedor tá torcendo também"). Como o original liga o pulso à
    mão não foi lido.
    O parágrafo abaixo descreve a linha; onde fala do árbitro parado no meio, vale este.
    Depois de se levantarem os dois andam até uma linha de frente
    para a câmera, a 1,0 m de cada lado do árbitro (`WinnerArmRaise.SPACING_M`; a 0,85 m
    ele ainda pediu "afaste mais"; o gesto
    original JA408 punha as mãos a 0,72 m de cada lado, medido no rig em 28/11/2026, e
    0,62 m ficou ombro com ombro). O árbitro para com o quadril no meio dos dois
    (`Referee.hold_line`, `LINE_CENTRED_M`: o idle dele fica 9 cm fora do rig). Os três
    esperam no laço mais reto que há (`LINE_CLIP`, `MX_BRIEFCASE_IDLE`: um pé 3 cm à
    frente do outro e ombros a 0°; o Idle do Mixamo 11 cm e 4°, o `UA_IDLE` 40 cm e 13°,
    e as esperas originais JB050 e JA000 são bases de luta). Ele ergue o braço do
    vencedor. Desde 21/12/2026 o árbitro pega os pulsos antes da subida. O braço sobe
    em 0,9 s, fica no alto 1,35 s e desce em 0,9 s. A direção do braço acompanha
    o alcance do árbitro durante o passo inteiro (`WinnerArmRaise._reachable`).
    A torção se distribui depois do ajuste das pegadas. O filtro das rotações do
    árbitro usa a pose global dos ossos, sem acumular atraso a cada articulação.
    `run_ceremony_tests.gd` mede JA408 e JA409 a 60 Hz com três escalas dos
    atletas, incluindo os ossos auxiliares de torção e a distância das duas palmas
    aos pulsos. No teste anterior só se media um árbitro em espera no ensaio
    isolado. Na arena também se confere o árbitro no meio e o contato
    com os pulsos. A mão do árbitro não
    fecha os dedos. Empate não tem braço erguido. Numa luta de título a cena do cinturão
    entra no lugar do braço (ver **Cinturão do UFC BJJ**). Com a
    cerimônia fechada a barra mostra ✕ CONTINUAR e □ CUMPRIMENTAR
    (`BoutCeremony.shake_hands`). Na carreira, desde 21/12/2026, △ APLAUDIR e
    ○ CHAMAR A TORCIDA tocam Clapping e Rallying no atleta azul, ganhando ou
    perdendo. Desde 23/12/2026, só cabe um gesto opcional por luta.
    `CareerRelations.apply_gesture` dá fãs e altera a relação com o atleta do roster.
    Cumprimentar aproxima mais, aplaudir dá mais fãs na derrota e chamar a torcida
    esfria a relação. A entrega do cinturão mantém sua
    cena própria. Quem ainda está andando
    depois de 6 s não segura mais a cena (linha e aperto de mão); a causa do "travam" não
    foi reproduzida. A cena do original para este momento não está decodificada (os
    recortes `announce_*_probe` têm só as funções, sem leitura), e os clipes JA408 e
    JA409 tinham saído da biblioteca em 09/12/2026 e voltaram agora.
    Tempos, distância e ângulos são calibração minha. Visto em fotos de uma arena de
    estúdio com o lutador vestido, o rival e o árbitro de terno (seis quadros da subida),
    não em movimento nem com o controle.
  - **Legging** ("ufc bjj open, e adcc tambem pode usar legging": a linha vale em todo
    evento menos nos cards do UFC BJJ, que vestem o kit da organização; nas outras duas
    as cores seguem as da IBJJF, sem regra lida; "nos eventos de nogi da ibjjf podem usar calça legging ou não
    sempre nas cores permitidas da ibjjf, busque sobre e implemente já"). A página de
    uniforme sem quimono da IBJJF (`ibjjf.com/rule-changes-2027/no-gi-uniform`, lida por
    busca, não o PDF do livro de regras) permite short ou calça de compressão por baixo
    do short nas cores do short: preto, branco, preto com branco ou a cor da faixa. A
    inscrição tem a linha LEGGING: NÃO, PRETA ou BRANCA
    (`CareerEntryModal`, `CareerState.ibjjf_leggings`, vale até ser trocada). A calça é a
    lycra de baixo do short levada até o tornozelo, no lugar da pele da perna
    (`HumanClothes.LEGGINGS`, `CompressionShorts.lycra`), fosca nas duas cores,
    com o reflexo especular desativado. Preto com branco não foi feito
    (pede textura). Um rival em cada três veste a preta, sorteado pelo nome (número
    meu). Na foto a barra para um pouco acima do tornozelo. Visto numa foto parada de
    três bonecos, não na luta.
  - **Treino libera teto** (operador: "faz sentido eles liberarem caps para aumentar
    alguns atributos", "assim passaríamos de 86 no overall"; sobre o que o treino dá:
    "isso ficou muito implicito"; +5 por nota e o dobro de blocos foram proposta minha,
    com o "sim" dele). Com a nota no teto do build, o trabalho do treino enche uma barra
    de teto, com o dobro de blocos de um ponto (`CareerTraining.CAP_BLOCKS`). Cheia, o
    teto daquela nota sobe 1 (`CafProfile.cap_training`, no save), até 5 acima do teto
    escolhido e nunca acima do máximo do corpo (`cap_room`). O ponto liberado ainda se
    treina ou se compra com MC. Sem teto a liberar, a nota não recebe mais trabalho. Em
    FOCO DO TREINO cada nota diz o que os próximos blocos dão (`gain_text`): "+1 EM 8,0
    BLOCOS", "TETO 86 → 87 EM 56,5 BLOCOS" ou "NO MÁXIMO: NADA A GANHAR". O roster não
    mudou: medido em nove temporadas simuladas, o topo do circuito já passa de 86 (89 no
    primeiro ano pela forma, 95 no quarto), ao contrário do que eu tinha dito. O
    equilíbrio com o atleta acima de 86 não foi medido. Conferido por teste e por
    captura offscreen da aba em português.
  - **Pico em 4 a 6 temporadas** (operador: "o pico tem que ser em média 4 a 6
    temporadas, 30 temporadas são demais acho que podemos tirar custo de vida e
    mensalidade, em 1 temporada eu consegui fazer o grind de mais ou menos 50K de MC e
    subi 4 ou 6 pontos de overall o que é muito pouco"). O custo de vida (850 MC por mês)
    e a mensalidade da academia (550 MC) saíram: 16.800 MC a mais por temporada. O que
    travava era o preço da nota: cada ponto já comprado ou treinado naquela nota somava
    250 MC ao seguinte (`CafProfile.next_upgrade_cost`), e levar uma nota de 60 a 85
    custava 106.000 MC, 1,4 milhão para as 13. Agora o ponto custa só a faixa da nota
    (750 MC aos 60, 2.000 MC aos 85): 31.250 MC por nota, uns 400.000 para as 13. Com os
    cerca de 67.000 MC por temporada dele e os pontos do treino, a conta dá perto de 5
    temporadas; é conta minha, nenhuma temporada foi jogada nem simulada depois da
    mudança. Onde os itens anteriores falam em mensalidade, custo de vida ou preço que
    cresce a cada ponto comprado, vale este.
  - **POTENCIAL** (pergunta dele: "é sempre 86?"). Com o orçamento de 325 o teto de
    overall de qualquer build fica em 84 a 86: o preço cresce perto do teto de cada nota,
    então espalhar rende mais overall que concentrar, e os prontos dão 84 ou 85. Notas
    isoladas chegam a 99. O primeiro do roster também é 86. Subir isso é subir `BUDGET`,
    e pede medir o equilíbrio de novo.
- **ADCC Open, cantos e imprensa** (operador, 19/12/2026: "as cadeiras do adcc open estão
  atravessando, a barra do push press bjj (e está atravessável também) está em cima do
  tatame bem como o entrevistador [...] está com tenis pisando em metade do tatame coloque
  mais afastado"). O limite dos lutadores era um quadrado de 5,4 m e as cadeiras de corner
  ficam a 4,86 m em cada eixo: o par levado ao canto atravessava cadeira e coach. Agora o
  limite corta cada canto a 5,9 m do centro na diagonal (`AdccArenaVenue.CORNER_FACE_M`).
  Andando, cada cadeira bloqueia também os joelhos de quem senta (`_adcc_corner_seats`). O
  repórter e o painel da Push Press foram para o concreto a leste do pódio
  (`VenueWalkway.press_mark`), e os dois bloqueiam o passo (`PushPressReporter.footprints`,
  em toda arena). Na IBJJF (mesmo dia: a placa "está atravessando uma pontinha do tatame
  e uma grade amarela") a imprensa foi para trás da linha da grade, na ponta esquerda do
  pódio, e os dois da equipe técnica que conversavam ali recuaram. Que o limite quadrado era o que ele viu nas cadeiras é inferência.
  Regressão em `run_venue_walkway_tests.gd` (`_test_adcc_corners_and_press`). Conferido por
  teste e por captura offscreen do pódio.
- **Ajustes de 18/12/2026, quarto lote** (operador, jogando a 0.8.6). Onde este item
  contradiz os anteriores, vale este. Conferido por teste e por captura offscreen do
  painel; nada foi jogado com o controle.
  - **Preso na barra** ("quando acabou tudo, fiquei preso na barra num quadrado
    invisivel"). Reproduzido em teste: o arranco terminava 27 cm à frente do lugar, na
    borda da faixa que a barra bloqueia, e dali todo passo caía de novo no bloqueio. Ao
    levantar ele desliza de volta ao lugar do exercício (`GymSession._back_on_his_feet`),
    e quem está dentro de uma pegada bloqueada pode dar o passo que o afasta do meio dela
    (`VenueWalkway._leaves_footprint`, vale em toda arena).
  - **Pausa na força** ("não consigo apertar pause menu para sair da sessão"): a
    academia de força não tinha menu de pausa, porque ele só existia dentro de uma
    `GrapplingArena`. `PauseMenu.install` monta um sem arena: RESUME e LEAVE THE GYM, sem
    MOVES. Sair por ali guarda o que foi feito, como a porta.
  - **Quadro da força**: só SAIR DA ACADEMIA ("não precisa falar onde todos os
    exercícios estão", "só passar por cima deles já avisa").
  - **Força (21/12/2026).** A janela de cada lado do pico é o menor valor entre
    0,26 s e 11% da repetição. Cada acerto fica verde, cada erro vermelho com
    um risco. Começa com seis marcas e acrescenta uma por erro até dez. O corpo
    termina a última repetição antes de baixar o peso. Seis acertos ou prancha
    completa com 70% no centro dão Fist Pump. Falha dá Disappointed. ○ pula a
    reação. Cancelar antes de pontuar não gasta a estação. A pegada de `GymGrip`
    orienta o cotovelo para fora e para trás quando os braços esticam. O teste
    `run_gym_tests.gd` mede as rotações das duas cadeias a 60 Hz.
  - **Painel do treino técnico** ("a parte de guarda está na vertical, tem muita
    informação visual", "menu e sub menu, tipo como é na learn to play").
    `DojoChoicePanel` mostra a categoria entre ◀ ▶, um tracinho por categoria e só os
    dois drills dela (▲ ▼); as notas treinadas aparecem numa linha, só do drill marcado.
    O título ficava com uma letra por linha porque as notas dividiam a linha com ele.
  - **Rotina de quem treina na força** ("tem um cara fazendo flexões eternamente", "tem
    um que só fica alongando"). `StaffRoutine` troca o clipe de um rig do `VenueStaff`
    por uma lista de passos em laço (`GymRoom.ROUTINES`): um faz flexão, levanta, alonga,
    faz prancha e volta; o outro alonga, descansa e faz abdominal. O rig acompanha o
    quadril na troca (`GymGrip.shift_to`, o mesmo da `GymSession`) e volta ao lugar a
    cada volta. Durações são calibração minha.
- **Convite não trava** (operador, 16/12/2026: "ser convidado para um evento do ufc
  bjj não trava você, mas aceitar o contrato com uma das duas sim"). Aceitar o convite
  de um card mantém as outras inscrições, menos a da mesma semana do card
  (`CareerUfcInvite.book`). Só o contrato fecha eventos (`CareerMedia.closed_by`).
- Semana/mês em `CareerWeek` (energia, fadiga, camp); cinco blocos de camp
  (seg–ter, qua, qui, sex, sáb–dom), com a competição registrada em uma
  entrada própria. Eventos no `CareerCalendar`; chaves de 8 ou 16.
- **Secundário mais simples** (operador, 16/12/2026: "o primário é sempre o
  grind de lutas e eventos de luta", "quero deixar menos poluído e
  secundário"). O que mudou está nos itens abaixo: seguidores no lugar do
  hype, patrocínio em três categorias com missões, contrato de exclusividade,
  mensagens no lugar da caixa de entrada, capas de revista, academia fixa,
  camp só de treino e recuperação, inscrições, camp repetido e pular
  até o evento. Nada trava a semana: mensagem sem resposta vence sem punição.
  Regressão em `run_career_tests.gd` e `run_career_messages_tests.gd`.
  Conferido por teste, por captura offscreen em inglês e português e pelo
  Impeccable; a digitação e o pular semanas não foram vistos rodando.
- **Seguidores** (operador, 16/12/2026: "troque por fans/followers"). O hype
  virou `followers` no código, no save (a chave antiga `hype` ainda carrega) e
  nas telas (SEGUIDORES). Sobe e desce por luta, pódio, entrevista, provocação
  perdida, podcast e capa. Sparring, descanso e marcas não mexem mais nele. Os
  requisitos que eram de hype mantêm os números.
- **Camp só de treino e recuperação** (operador, 16/12/2026: "no camp só
  recuperação e coisas relacionadas a treino"). Arbitrar, seminário e
  instrucional saíram dos blocos (`CareerCatalog.CATEGORIES`: TRAIN e
  RECOVERY). Custos por bloco, energia / fadiga: treino técnico −25 / +12,
  sparring −30 / +18, força −20 / +10, descanso +15 / −15, fisioterapia (150 MC)
  +25 / −35. Os valores são calibração minha. A semana abre com os blocos da
  anterior até onde a energia dá, sem a recuperação paga
  (`CareerWeek.repeat_camp`).
- **Pular até o evento** (operador, 16/12/2026, △ na CENTRAL,
  `CareerSession.skip_to_event`): roda as semanas com o camp repetido até a
  semana de uma competição inscrita, uma mensagem que pede resposta, lesão,
  fadiga 75 ou mais, ou o fechamento do mês (o relatório aparece). No máximo
  12 semanas por vez. O △ só aparece quando há o que pular
  (`skip_stop_reason`); nas outras abas △ abre as mensagens.
- **Inscrição e desempenho** (23/12/2026). Categoria e absoluto são gratuitos.
  O cancelamento de uma inscrição paga em save antigo mantém o reembolso.
  Além do bônus da luta, `CareerResults.performance` dá D, C, B, A ou A+
  (100, 250, 450, 700 ou 1.000 MC, calibração do jogo). Contam o resultado,
  as posições pontuadas e cedidas, defesas, fugas e ameaças de finalização.
  Desistência e derrota por desclassificação ficam sem bônus de desempenho.
- **Academia fixa** (operador, 16/12/2026: "não me deixe trocar de academia
  também, remova aquela questão de creonte, valor das mensalidades é sempre o
  mesmo"). A academia escolhida na montagem fica até o fim, a mensalidade é
  $550 para todas (`CareerCatalog.GYM_FEE`) e `CareerLoyalty`, o Creonte e os
  requisitos de entrada saíram. `CareerGymModal` só liga e desliga as aulas.
- **Menos escolhas** (operador, 15/12/2026: "remova do jogo o custo da viagem e
  escolher entre viagem normal e de luxo [...] deixe somente o custo do evento,
  remova também o local geografico da academia", "temos que simplificar escolhas").
  `CareerEntryModal` mostra o evento, o desgaste, o
  Absolute (sim ou não) e a confirmação gratuita. Um save antigo recebe de volta a
  viagem que já tinha pago (`CareerSession.refund_old_travel`). A academia é nome
  e logo, sem cidade nem lista de benefícios.
- **Categorias de peso** (operador, 15/12/2026, tabela masculina adulta da IBJJF):
  de GALO (127,0 lb) a PESADÍSSIMO (acima de 222,0 lb), numa tabela só
  (`CafProfile.WEIGHT_CLASSES`) para montagem, calendário, ranking e luta. O peso
  mínimo do lutador desceu de 135 para 115 lb, senão ninguém chegava ao GALO. O ADCC
  segue com as categorias dele (`AdccScoring.division`).
- **Semana estratégica** (`CareerCondition`, operador, 10/12/2026). A fadiga
  acompanha o atleta: acima de 40, cada ponto tira 1 de energia da semana
  seguinte, e no fim da semana saem 6 mais 1 a cada 10 de energia que
  sobrou. Dois treinos seguidos custam +5 de fadiga. Preparação física nesta
  semana ou na anterior tira 3 de fadiga de cada luta. Mais de três semanas
  sem sparring nem luta tiram 5% do teto de estamina. A aba de treino mostra
  como a próxima semana começa.
- **Imagem pública** (`CareerImage`, operador, 10/12/2026): −100 a 100.
  Resposta humilde soma 15 e provocação tira 20. A partir de 30 para um lado
  o atleta é respeitado ou vilão. Cada marca do `CareerCatalog` tem `tone`
  (humilde, provocação ou nenhum), e a resposta muda o humor dela (ver as
  missões abaixo). Marca que prefere o outro lado não procura o atleta, e a
  que combina chama com menos seguidores e paga 15% a mais. Provocar rende o
  dobro de seguidores e motiva o próximo adversário (+1 nível): vitória paga
  +120 seguidores, derrota tira 150. Vilão ganha e perde mais seguidores por
  luta. As telas de entrevista mostram as consequências antes da resposta.
- **Patrocínio em três categorias** (operador, 16/12/2026: "não remova nenhum
  patrocinio só revise", "três categorias diferentes de patrocinio"). Uma marca
  por categoria (`CareerCatalog.SPONSORS`, campo `category`): NUTRITION
  (Growth, Gatorade, Jocko Fuel, Red Bull), FIGHTWEAR (Tatami, Braus, StreetX,
  LevelXBlack, Kingz, Albino & Preto) e SPORTSWEAR (Adidas, Reebok, Oakley). Assinar com
  outra da mesma categoria encerra a anterior. Fuji Mats e Monster patrocinam
  o evento, não o atleta: seguem nas arenas e não fazem proposta (contrato
  delas num save antigo termina ao carregar). O patrocinador não pede nada no
  camp: `CareerSponsorAgenda`, as chamadas e as advertências saíram.
- **Só a missão paga** (operador, 17/12/2026: "você não ganha por mês", "é o evento/quest
  que fizermos por endorsement & deal que dá o dinheiro", senão "vamos ficar ricos muito
  rápido"). Marca não paga mais mensalidade nem bônus por vitória ou pódio: cada missão
  cumprida paga o valor que era a mensalidade (`CareerSponsorship.quest_pay`, ±10% por
  ponto de humor; a chave `monthly` do contrato é esse valor). A FloGrappling também paga
  por missão: 1.500 MC a cada 2 pódios em eventos da IBJJF ou do ADCC, com prazo de 3
  meses (`CareerMedia.flo_quest`, `contract_bout`; missão vencida só traz outra). O UFC
  BJJ segue pagando por luta, e os royalties do instrucional por mês. Os itens abaixo que
  falam em mensalidade ou bônus de marca descrevem a regra anterior. Tamanhos são
  calibração minha; a economia de uma temporada não foi medida de novo.
- **Missões e humor da marca** (operador, 16/12/2026: "humor da marca e
  dinâmica tipo quests para passar de nível ou perder o contrato";
  `CareerSponsorship`). Cada marca manda por mensagem uma missão de luta por
  vez (vitórias, finalizações ou pódios, `goal` e `goal_target` do catálogo,
  um a mais por nível) com prazo de 3 meses. Cumprida: meia mensalidade de
  bônus e humor +1. Com o humor no topo (+2), o contrato sobe de nível (até 3,
  mensalidade ×1,25 e mais desconto na STORE). Vencida: humor −1, e com o
  humor no fundo (−2) a marca encerra o contrato. O humor também muda pelo tom
  das entrevistas e vale 10% da mensalidade por ponto. Os números são
  calibração minha. `CareerPartnersModal` (ver **ENDORSEMENTS & DEALS**) mostra tudo isso.
- **ENDORSEMENTS & DEALS** (operador, 16/12/2026: "uma tela dizendo o que cada
  endorsement precisa e em que tier o atleta está", "separado qual o tipo do
  endorsement por brand", "dentro de cada um as quests o nível da confiança da
  marca"; mock do Hallmark aprovado no mesmo dia). O botão do OFFICE abre
  `CareerPartnersModal`. No alto, o nível do atleta (PROMESSA, REGIONAL, GLOBAL,
  `CareerSponsorMerit.tier`) e o que o próximo tipo de marca quer ver, com "tem /
  precisa" e barra. Abaixo, quatro tipos trocados por L1/R1: EXCLUSIVIDADE
  (FloGrappling e UFC BJJ) e as três categorias. A lista tem as marcas do tipo, a
  assinada primeiro, e o painel diz, da marca sob o cursor, o que ela pede item
  por item (`CareerSponsorMerit.asks`, `CareerMedia.contract_asks`), o que paga e
  a primeira missão; da assinada, a missão com barra, a CONFIANÇA em cinco degraus
  (o humor de −2 a +2), o nível do contrato e o desconto na STORE; do contrato de
  exclusividade, o que continua aberto e o que fecha. Nada se assina ali: as
  propostas chegam por mensagem. Regressão em `run_career_tests.gd`
  (`_test_endorsements_screen`). Conferido por captura offscreen em inglês e
  português; o Impeccable não rodou (não está instalado nesta máquina).
- **Patrocínio por resultado** (operador, 15/12/2026: "remova os patrocinios
  genericos, não precisamos mais deles, e dificulte mais pra conseguir um
  patrocinio, não podemos ganhar um logo de cara"). O açaí, a farmácia e a
  barbearia saíram, com a permuta. `CareerSponsorMerit` pede um histórico antes
  de uma marca escrever: regional com 8 eventos, 15 vitórias, 3 pódios e 1.500
  seguidores ou mais; global com 20 eventos, 40 vitórias, 8 pódios, 5.000
  seguidores ou mais e um ouro em evento grande. Chega no máximo uma proposta a
  cada 12 semanas. Os números são calibração minha. A tela de patrocínios
  mostra o que falta.
- **Aulas fora dos blocos** (operador, 16/12/2026: "as aulas não consomem mais
  um bloco da semana", "consomem o minimo de energia/fadiga mas também dão sp
  e dinheiro"; `CareerTeaching`). Dar aulas é um liga e desliga, começa
  desligado e deixa os cinco blocos livres. Cada semana custa 5 de energia,
  soma 1 de fadiga (o ¼ de SP saiu com os Mat Coins). Quatro semanas rendem
  1.050 MC no fechamento do mês, proporcional às semanas trabalhadas. A
  mensalidade não tem mais desconto.
- STORE: kits comprados com Mat Coins (`CareerStore`); o CAF não escolhe kit. Preços
  dez vezes maiores desde 17/12/2026 (operador: "deixe os kits mais caros"): camisa de
  1.300 a 1.800 MC, short de 1.100 a 1.400 MC, mais que os 600 MC do começo da carreira.
  O fator é calibração minha.
- **Contrato de exclusividade** (operador, 16/12/2026: "um contrato com a
  flograppling só te permite lutar eventos da flograppling (ibjjf e adcc)
  enquanto que um contrato com o UFC BJJ só te permite lutar eventos do UFC
  BJJ, eles são mais um tier de contrato"). Um por vez (`CareerMedia`,
  `blocked_orgs`). O do UFC BJJ pede ouro qualificatório, 2 vitórias em Fight
  Night, 5.000 seguidores e 8 vitórias, e fecha IBJJF e ADCC. O da FloGrappling
  pede 3.000 seguidores, 6 vitórias e um ouro na IBJJF ou no ADCC; paga $1.500
  por mês, $200 por vitória e $600 por pódio nesses eventos por 12 meses, e
  fecha o UFC BJJ e os UFC BJJ Opens (valores meus). A proposta chega por
  mensagem e diz quais eventos fecha; assinar devolve as inscrições dos
  eventos fechados, e o calendário mostra LOCKED BY CONTRACT.
- **Mensagens** (operador, 16/12/2026: "use o hallmark para virar tipo uma rede
  social/mensagens de compromisso com digitação de quem contacta (...) +
  respostas pre prontas nossas"). A aba OFFICE é uma lista de conversas, uma
  por remetente (`CareerThreads`, `CareerCatalog.sender`: veículo, marca,
  organização ou pessoa), com quem espera resposta no topo, e a conversa
  aberta em balões ao lado (`CareerConversation`). Mensagem nova aparece
  depois de "…" por 1 s (some na hora com Reduzir movimento; ✕ pula), e as
  respostas prontas ficam embaixo. Nada novo vai para o save: a conversa é o
  `feed` do remetente mais o convite dele em `invites`, e a resposta dada fica
  no post (`reply`). Podcast e capa só dão seguidores. O instrucional chega
  pela BJJ Fanatics e paga royalties por mês; o seminário chega por donos de
  academia inventados (`CareerCatalog.SEMINAR_HOSTS`) e paga na hora. Nenhum
  ocupa bloco. `CareerDecisionModal` e o leitor de manchetes saíram. As telas
  foram feitas direto em GDScript dentro do `DESIGN.md`, sem passar pelo HTML
  do Hallmark; o Impeccable só apontou a entrelinha de sempre.
- **Capas de revista** (operador, 16/12/2026: "vamos usar o hallmark e o
  impecable para desenvolver as capas das revistas tipo as imagens anexadas").
  Ouro num evento grande traz o convite da GRACIEMAG ou da JIU-JITSU MAGAZINE,
  que se alternam. Aceitar guarda só os dados da capa no save
  (`CareerState.covers`: veículo, edição, data, título e três fatos da
  carreira), e `MagazineCover` a monta na hora: o lutador do jogador num
  `CafPreview`, o logo do veículo, as chamadas e o nome, num layout por
  revista (`LAYOUTS`). A conversa mostra a miniatura e ✕ abre em tela cheia
  (`CareerCoverModal`). Sem foto de arena e sem nome de patrocinador
  (operador, 13/12/2026). Captura offscreen em OpenGL conferida; no Forward+
  ainda não.
- **Chaves variáveis e byes** (operador, 13/12/2026: "são sempre quartas de final"). Os
  eventos abertos (`variable_field`: Opens, Grand Slams, UFC BJJ Opens, ADCC
  Open) sorteiam o campo por evento (`CareerTournament.field_size`: 3 a 16 num
  Open, 6 a 16 num Grand Slam, 12 a 16 no Worlds); os fixos mantêm
  `bracket_size`. Com três atletas, o vencedor de A × B vai à final.
  Quem perdeu enfrenta C pela outra vaga. Quem perde a segunda fica
  com o bronze. Nos eventos ADCC com duas semifinais, os derrotados disputam
  uma única medalha de bronze. Nos demais tamanhos de chave aplica-se a
  potência de dois seguinte, e os melhores
  cabeças-de-chave pulam a primeira fase (bye), como a IBJJF faz pelo ranking.
  Os pontos de cada atleta (`Entrant.points`: o jogador por
  `IbjjfRanking.athlete_points`, os rivais por `points_for(overall)`) ordenam
  o sorteio no layout padrão (1 contra o último, os dois melhores só na
  final). `rounds[0]` tem os slots da chave (-1 = bye) e o jogador fica onde o
  ranking o põe. `bouts_played` conta as lutas dele (um bye não é luta). A
  `CareerBracketView` escreve BYE nos vazios da primeira coluna. Regressão em
  `run_bracket_tests.gd`. Regra oficial para campos ímpares não achada: o
  critério (pontos do ranking) é inferido.
- **Peso absoluto** (operador, 13/12/2026). `WeightEdge`: a vantagem de peso é
  `log2(meu/dele)/0,5` limitada a ±1; o mais pesado ganha força, pegada,
  defesa de queda e jogo por cima, o mais leve explosão, cardio e jogo por
  baixo, e o pesado paga até +10% de estamina (`StaminaPool.drain_scale`).
  Vale na luta jogável (`weight_kg_a/b` da arena) e no `BoutSim`
  (`weights_kg`). O Absolute (`CareerCalendar.absolute_of`, id `abs-…`,
  divisão ABSOLUTE) é uma segunda chave no mesmo dia do evento: junta todas as
  categorias, e os rivais variam de 58 a 135 kg; nas demais, o rival fica a ±6%
  do peso do jogador. **Inscrição** (operador, 13/12/2026, `event.absolute_kind()`):
  Na IBJJF a inscrição abre ao terminar a categoria, mesmo sem medalha, com
  o NPC da prancheta na área de aquecimento (`WarmupArea.add_registrar`).
  ADCC Open e Worlds oferecem o absoluto junto da inscrição do evento.
  ADCC Trials e UFC BJJ não têm. O desgaste do dia segue para o
  Absolute.
- **Convite para o Worlds** (operador, 13/12/2026): o Worlds entra por vaga do Trials
  ou por convite. Ouro no Trials qualifica sempre; ouro ou prata num ADCC Open ou
  Trials qualifica com 1.000 seguidores ou mais (`CareerResults.worlds_invite`, vira
  `adcc_qualified` e uma manchete). O limite de seguidores é calibração minha.
- **Área de aquecimento entre as lutas** (operador, 13/12/2026). Depois do
  aperto de mão (o ✕ CONTINUE só aparece quando ele termina) o atleta vai direto
  para a área de aquecimento, na mesma arena da luta, sem tela de carreira nem
  música de menu: `CareerWarmupLobby` (só onde há `VenueWalkway`; o bowl segue
  para o resumo). Ele sai andando do tatame até o aquecimento. O resumo da luta
  só aparece ao sair do evento; entre lutas, a linha de cima mostra o resultado.
  Todos os comandos valem também andando (antes LS travava □ e L1, e o boneco
  avançava a pose duas vezes por quadro).
  **Uma caminhada e uma câmera só** (operador, 13/12/2026: "tem que ser tudo
  fluido sem troca de cenas ou camera", "tá sempre voltando pro menu do career,
  tem que continuar na arena", "tire todos esses comandos [...] tá sujando a
  tela"). O lobby é um `VenueStroll` que começa na câmera da luta; não há mais
  minuto de espera nem lista de comandos na tela (o prompt de cada coisa só
  aparece onde ela se faz, ver a segunda revisão de 13/12/2026 abaixo). L1 abre a chave por cima da arena (`see_bracket`), onde ✕
  começa a próxima luta direto (`launch_next_bout`, sem `CareerHub`) e ○ fecha.
  □ alonga nos tatames de aquecimento (braço e depois pescoço, sozinho), △
  senta no banco livre quando ele está perto: anda até `SIT_START` e senta
  (`WarmupArea.FREE_BENCH_SIZE`, assento a 0,45 m: o clipe termina 44 cm atrás
  e ele sentava dentro do encosto). Desde 16/12/2026 (operador: "o jogador fica
  completamente congelado quando senta no banco aí coloquei como chair sit") ele
  senta com `MX_CHAIR_STAND` de trás para frente, respira no `MX_CHAIR_IDLE` e levanta
  com o mesmo clipe; o rig fica sobre o assento enquanto ele está sentado
  (`SEAT_TRAVEL_M`). O □ nos tatames segue com braço, pescoço e depois o abdominal
  (`MX_SITUP_*`). Os clipes da academia de força (`MX_SQUAT`, `MX_SNATCH`,
  `MX_SWING`, `MX_HIGH_PULL`, `MX_PUSH_UP`, `MX_PLANK`, com `_START` e `_END`) são os da
  `GymSession`. Conferido só por teste. ✕ junto à equipe da prancheta inscreve no
  Absolute (IBJJF), LS anda e só numa porta de saída ✕ sai
  do evento (operador, 14/12/2026: "a interação para sair do evento é só lá",
  "eu quero ir andando até a saída". Depois de "tem saídas demais" (operador,
  13/12/2026) cada arena ficou com duas, uma em cada ponta. **Portas na
  parede** (operador, 14/12/2026: "gere no tripo as portas nas paredes e não
  blocos"): toda saída é a mesma parede do Tripo com a porta dupla embutida
  (`VenueExitDoor`, fonte `inputs/arena_models/exit-wall.fbx`, cortada numa
  fatia por `tools/blender/exit_wall_glb.py`), pintada na cor de onde encosta
  (`VenueLife.EXITS`, `EXIT_WALLS`): na IBJJF as duas paredes laterais (a da
  esquerda tomou o lugar de uma mesa de arbitragem e abre a cortina preta); no
  ADCC a parede azul do rinque; nos UFC Opens a parede do ginásio nos dois
  cantos do fundo (a arquibancada de trás para antes deles,
  `UfcOpensStands.CORNER_AISLE_M`); no Worlds a base do telão e o fundo sul da
  arquibancada, onde não há parede no local. Com
  lutas pela frente conta como derrota por desistência, `forfeit_rest`). Quem
  perde só tem a saída. O botão de semana de evento diz GO TO THE ARENA. Calibração própria
  (inferência, não está no original): 45 kg de diferença dá vitória nítida
  ao mais pesado.
- **Revisão de 13/12/2026** (operador; conferido só por teste, nada visto
  rodando). Raspagem na IBJJF (`IbjjfMatch._is_sweep`, `pending_sweep`): quem
  inverte por baixo ganha os 2 pontos ao ficar 3 s por cima, mesmo que o outro
  reponha a guarda ou a meia; se o outro voltar para cima antes dos 3 s, os 2
  pontos são dele. Absolute pequeno e pesado: 3 a 8 atletas
  (`ABSOLUTE_FIELD_MAX`), ninguém abaixo de 76 kg, média de 97 kg (calibração
  minha). `RivalBody` dá a cada rival rosto, corte, altura e porte próprios a
  partir do nome ("todos os meus adversários parecem ser iguais"). O `look` da
  ficha substitui apenas as escolhas de rosto, cabelo e barba. Entrevista
  da Push Press na arena (`ArenaInterview`, `InterviewWheel`): as respostas em
  volta de um mostrador com contagem de 8 s, como no NBA 2K; o repórter
  pergunta no `MX_TALK_1`, o atleta responde no `MX_TALK_2`, e o resumo não
  repete a entrevista (`Summary.interview_posted`). Aperto de mão: os dois
  andam até o meio (`MX_WALK`) em vez de serem arrastados, a 1,43 m um do
  outro e 2,5 cm para a direita de cada um (as mãos se atravessavam). No
  pódio e no aquecimento a arena parada mantém vivos equipe, torcida, lutas
  de fundo e `ContactShade` (`CareerWarmupLobby.keep_venue_alive`; as manchas
  de contato ficavam congeladas no tatame). Prancheta e câmera ficam fora do
  corpo (`VenueStaff.CARRIED`, com clipes próprios; a prancheta usa
  `MX_BRIEFCASE_IDLE`). Na IBJJF todo o bloco de tatames é caminhável, menos
  os quadrados com luta (`IbjjfBackgroundBouts.MAT_CENTERS`). UFC BJJ Opens: a
  grade do Tripo vem torta no arquivo e escondia o fim do "UFC BJJ OPENS"
  (`PANEL_HEADING`); torcida em 20% dos assentos (era 49%) com balanço maior
  no `seated_audience.gdshader`; dois coaches e o fotógrafo saíram de cima do
  tatame. A Hayabusa saiu dos patrocínios (já veste o UFC BJJ e não tem kits);
  contrato antigo some ao carregar. Clipes novos do Mixamo: `MX_TALK_1`,
  `MX_TALK_2`, `MX_BRIEFCASE_IDLE`. Caminhada: `VenueWalkway.step` desliza
  nas paredes retas e contorna as inclinadas e os cantos (`SLIDE_ANGLES`); nos
  Opens a área de luta fechada é o octógono, e não o quadrado em volta dele
  (`octagons`). O texto da grade dos Opens fica a 2 cm do painel (a 14 cm
  aparecia solto ao girar a câmera) e a placa do pódio tem verso. HUD do UFC
  BJJ: a palavra sob o relógio cabe na placa e no fim ela mostra só FINAL.
  Economia ("tá muito fácil ganhar dinheiro", "bem fácil ser chamado pra
  lutar o ufc bjj"; valores meus): convite do UFC BJJ com 6 finalizações, 6
  eventos e 2.500 seguidores (eram 3, 3 e 1.000), contrato com 5.000 seguidores e 8
  vitórias (2.500 e 4), bolsas de convidado $1.000 + $1.000 e bônus de
  patrocínio pela metade. O editor MY FIGHTER não tem mais GEAR: kit só se
  veste na STORE da carreira. No pódio ninguém comemora: o campeão também
  espera no Idle ("é um idle mesmo").
- **Segunda revisão de 13/12/2026** (operador; conferido só por teste e por
  captura offscreen das medalhas). `VenueStroll` não desenha mais anel, coluna
  nem facho no chão ("remova esses anéis"), e o aquecimento não tem texto no
  alto da tela. `CareerWarmupLobby` guarda uma lista de lugares (`Spot`) e
  mostra o prompt só onde a ação se faz: △ SIT junto ao banco livre, □ STRETCH
  sobre os tatames de aquecimento (`WarmupArea.mats_rect`), ✕ junto à equipe
  da prancheta, ao repórter e às portas. A chave (L1) abre por cima sem
  congelar o atleta, e ✕ nela mostra `UiSpinner` com LOADING enquanto a arena
  da próxima luta carrega em outra thread. Na IBJJF todo o bloco de tatames
  é chão caminhável (`mat_block`; as faixas azuis entre os tatames eram
  "colisões invisíveis") e o bloqueio dos monitores de placar encolheu para
  0,5 m. A equipe da prancheta são duas mulheres (`HumanStaff.REGISTRARS`), uma
  no aquecimento e outra ao lado do pódio. Os árbitros saem de um sorteio por
  evento com mulheres e mulheres negras (`IBJJF_OFFICIALS`, `ADCC_OFFICIALS`,
  `OPENS_OFFICIALS`, `BOWL_OFFICIALS`). Depois do pódio o atleta fica solto na
  arena (`CareerPodiumCeremony._finish` abre o `CareerWarmupLobby` diante do
  pódio; os outros medalhistas saem, o árbitro da luta fica escondido): anda
  até o repórter da Push Press BJJ, até a prancheta do Absolute ou até uma
  porta, e o resumo só abre ao sair. A entrevista tem três perguntas
  (`CareerInterviewScript`: a primeira segue o resultado, depois o caminho e o
  futuro), cada uma com a frase humilde e a provocadora escritas no mostrador;
  o tom mais escolhido é o que vale para a carreira. Medalhas no pescoço
  (`PodiumMedal`): um modelo do Tripo com fita, e o mesmo modelo texturizado
  de novo em ouro e prata (as três primeiras gerações tinham fitas
  diferentes e duas afundavam no peito); fontes em `inputs/medal_models/`,
  GLBs em `assets/venues/tripo/medals/`. A fita do
  Tripo saiu em 15/12/2026 (ver a revisão desse dia). No pódio do Absolute o atleta usa também
  a da categoria (`CareerSession.division_placement`). IBJJF: raspar e cair
  montado vale 6 (2 + 4; somava a passagem e dava 9), e quem está montado ou
  nas costas não leva contagem de stalling (`IbjjfScoring.can_stall`; nos UFC
  Opens, `OpensMatch.stalling_fighters`). Os logos escuros (YouTube e outros)
  ficam numa placa branca arredondada (`UiTokens.LOGO_PLATE`), não creme.
- **Revisão de 15/12/2026** (operador). **Próxima luta:** "se ela é pra aparecer
  direto pode deixar ela embaixo em todo percurso". `R1 PRÓXIMA LUTA` fica embaixo,
  no centro (à direita o aviso de música o cobria), enquanto houver luta pela frente (`CareerWarmupLobby._show_next_bout`),
  some com a chave aberta e na entrevista, e R1 ou L1 abre e fecha a chave.
  **Medalhas:** "ajuste melhor as medalhas nos bustos dos atletas". A fita rígida do
  Tripo afundava nos peitos maiores e não chegava ao pescoço. `MedalLace` guarda
  cada ponto da fita preso a um triângulo do corpo base
  (`tools/build_medal_laces.gd` escreve `lace_0.res` e `lace_1.res`), e
  `PodiumMedal` a monta sobre os morphs de cada atleta, com o disco do Tripo (88 mm)
  encostado no peito e tudo preso aos ossos. Regressão em `run_human_tests.gd` com
  um corpo leve, um médio e um pesado.
  **Absoluto da IBJJF.** No pódio do absoluto, quem ganhou medalha na
  própria categoria também usa essa medalha
  (`CareerSession.division_medal_of`: a do jogador é a que ele ganhou, a do rival é
  sorteada pelo evento). Nos eventos em que o Absolute entra com a inscrição, só o
  jogador pode ter duas.
- **Histórico de lutas analítico** (operador, 14/12/2026: "o jeito que está
  hoje está embolado, eu quero tipo estatísticas"; redesign pelo Hallmark,
  revisão pelo Impeccable). O botão FIGHT RECORD do Office abre
  `CareerRecordModal` em três faixas: os números da carreira (cartel,
  aproveitamento, vitórias por finalização, sequência atual e a melhor,
  medalhas, bolsas), cinco leituras (últimas 10 lutas, como vieram as
  vitórias e as derrotas em barra empilhada, cartel por organização, médias
  por luta contra as do rival) e a tabela das lutas, que o direcional
  percorre. As contas ficam em `CareerRecordStats` e os desenhos em
  `CareerRecordCharts` (um só tom, sem pizza nem medidor). Cada luta passa a
  guardar `org`, `actions` e `conceded` (`BoutStats.tally`: quedas, passagens,
  raspagens, pegadas de costas, finalizações tentadas); lutas de saves
  anteriores contam só para cartel, métodos, sequência e medalhas, e as
  leituras sem dado dizem isso. O Impeccable só apontou no modal a
  entrelinha de rótulos de uma linha (211 casos iguais no jogo inteiro).
  Conferido por captura offscreen em inglês e português e por
  `run_career_tests.gd`.
- **Chão aberto nas arenas** (operador, 14/12/2026: "revise todas as arenas e
  remova colisões invisíveis"). As faixas traçadas à mão deixavam fechado a
  maior parte do chão que se vê (295 m² na IBJJF, 1.077 nos UFC Opens, 1.379
  no ADCC, 1.494 no Worlds). Agora cada arena tem também `VenueWalkway.floors`
  (o piso inteiro do salão) e um mapa de obstáculos assado da própria
  geometria, com células de 20 cm
  (`assets/venues/walkway/<local>.res`; no Worlds um por tatame em jogo):
  anda-se em todo chão sem nada em cima, fora das áreas de luta dos outros
  tatames. Um desnível acima de 30 cm (`LEDGE_M`, a borda do deck do Worlds)
  barra o passo. As áreas traçadas continuam valendo e é delas que a mobília
  se posiciona (`in_areas`). Depois de mudar a geometria de uma arena, asse de
  novo com janela offscreen (em headless os MultiMesh não têm instâncias):
  `xvfb-run -a godot --path godot --rendering-driver opengl3 -s tools/build_walkway_obstacles.gd`.
  `tools/measure_walkway_gaps.gd -- <pasta>` desenha o mapa de cada arena
  (verde anda, cinza peça, azul área de luta, vermelho chão livre recusado).
  Sem o arquivo assado, vale só o traçado antigo. Regressão em
  `run_venue_walkway_tests.gd` (`_test_open_floor`). Conferido só por teste e
  pelos mapas; nada visto rodando.
- **Resumo do evento e post nas redes** (operador, 24/12/2026: "não tem que ter
  entrevista push press no menu da carreira, vamos substituir isso para postagem nas
  redes sociais, no evento mantenha entrevista push press caso haja resultado de podio",
  "nesse pós eventos do menu da carreira vai ter quanto embolsamos do evento, qual
  performance de cada luta"). Onde este item contradiz os anteriores, vale este. A
  entrevista da Push Press só existe no repórter, na arena, com medalha. O resumo do
  menu (`CareerFightDayView`) mostra o que o evento pagou linha por linha
  (`CareerResults.event_earnings`), os seguidores e uma linha por luta do dia com
  resultado, método, nota e MC (`event_bouts`: categoria e Absolute juntos; cada luta
  guarda `earnings` e `followers` no histórico). Com o evento encerrado, `CareerSocial`
  oferece um post, ou nenhum (SEGUIR SEM POSTAR): AGRADECER (+40 seguidores, imagem +15,
  aproxima o rival), PROVOCAR (o dobro dos seguidores da luta depois de vitória, −100
  depois de derrota, imagem −20, afasta o rival, motiva o próximo adversário) e MARCAR O
  PATROCINADOR (+20 seguidores e um degrau de confiança da marca assinada que menos
  confia, uma vez por mês). Cada opção escreve as consequências antes do ✕. Quem já
  falou no repórter move a imagem pela metade e não mexe de novo no humor das marcas
  (`CareerImage.speak` com `echo`). O post fica na conversa MATFEED, já lido. Números
  são calibração minha. Regressão em `run_career_tests.gd` (`_test_social_posts`).
  Conferido por teste e por captura offscreen em inglês e português; não jogado.
- **Barra de desempenho** (operador, 24/12/2026: "aquele tooltip de performance pode
  sair e virar um resumo tipo no 2K, ele vai ficar no lugar de onde fica a logo da
  transmissão", "transições suaves e crie uma maneira de avaliar a performance baseado
  nas movimentações"). Onde este item contradiz os anteriores, vale este.
  `PerformanceMeter` (`godot/grappling/`) lê o `BoutStats` ao vivo: a nota vai de 0 a 100
  a partir de 30. Sobem queda, passagem e raspagem (8), costas (10), avanço e fuga (6),
  reposição (5), bloqueio (3), fuga de finalização (5) e ameaça real de finalização (7).
  Descem posição cedida (3 a 5), movimento próprio bloqueado (1,5), ameaça sofrida (4) e
  punição (6, `BoutStats.penalties`, copiada dos cartões a cada tick). A enésima
  repetição da mesma coisa vale 60% da anterior, no máximo 2,5 vezes a primeira. No fim
  entra o resultado: vitória +15, por finalização +20 a mais, derrota por pontos −6,
  finalizado −15. Letras: A+ 85, A 65, B 45, C 25, D abaixo. É essa a nota que paga
  (`CareerResults.performance`, mesma tabela de MC). `PerformanceBar` mostra, só em luta
  da carreira, o medidor, a letra e quatro números (POS posições ganhas, FIN tentativas
  de finalização, DEF bloqueios e fugas de finalização, % dos movimentos que entraram) no
  canto superior direito, nos três placares. A marca da transmissão saiu da IBJJF e dos
  UFC BJJ Opens; a pílula com o nome dela e as logos do UFC BJJ e do ADCC dentro do placar
  ficam. O medidor desliza em 0,25 s, a letra pulsa ao mudar e o último movimento aparece
  por 1,6 s; com Reduzir movimento troca na hora. No aquecimento a barra volta embaixo, à
  esquerda, com o MC que a nota pagou, e some em 8 s (o quadro de objetivos ocupa o canto
  de cima); o texto "GRADE B · +450" saiu. Números são calibração minha. Regressão em
  `run_career_tests.gd` (`_test_performance_meter`) e `run_ibjjf_tests.gd`. Conferido por
  teste e por captura offscreen do HUD em português; os movimentos e a calibração das
  notas não foram vistos numa luta jogada.
- **Nota pela escada de posições** (operador, 24/12/2026, jogando a 1.0.8: "a hud de
  grade/performance não está fluido, e tá contabilizando errado muitas coisas, tipo o cara
  me capotar na montada e cair na minha guarda não é uma raspagem pra ele nem recuperação
  pra mim, é uma inversão pra ele/defesa e pra mim é perder uma boa posição", "eu não
  entendi também 'POS SUB DEF %'", "estamos imitando o basquete o que faz uma luta de
  grappling ser ganha ou não quais são bons movimentos ou não?!"). Onde este item
  contradiz **Barra de desempenho**, vale este. `PositionLadder`
  (`godot/grappling/`) põe toda posição numa escada de −5 a 5 para quem se pergunta:
  costas 5, montada 4, controle lateral, norte-sul, tartaruga por cima e crucifixo 3,
  meia por cima e front headlock 2, dentro da guarda 1, em pé 0 (pegada de costas em pé
  2, body lock e double underhooks 1), e o negativo para quem está do outro lado. O
  `BoutStats` guarda o caminho da luta (`path`: cada posição em que os dois assentaram,
  quem fez o movimento e se veio do fim de uma finalização) e o tempo de controle
  (`control`: segundos do relógio da luta do degrau 3 para cima). O `PerformanceMeter`
  julga cada mudança pelos degraus e por quem a causou, nunca pelo nome da rota: quem
  causou e subiu ganha 3 mais 3 por degrau (até 15); quem caiu por obra do outro perde 1
  mais 2 por degrau (até 10); o que o próprio lutador entrega (puxar guarda, soltar) não
  vale para ninguém; em pé um degrau é pegada (2 e −1). O nome sai de onde estava e onde
  chegou: de baixo para cima a partir da guarda é RASPAGEM, a partir de outra posição
  ruim é INVERSÃO, e quem estava por cima lê PERDEU A MONTADA, PERDEU AS COSTAS, RASPADO
  ou INVERTIDO. Sair de baixo sem ficar por cima é REPOSIÇÃO (para a guarda) ou FUGA.
  Finalização que escapa: quem atacava perde a posição que tinha, e quem escapou recebe
  só a fuga da finalização. Reinício do árbitro não conta. Controle: 1 ponto a cada 10 s
  (até 12), e menos 1 a cada 15 s debaixo do controle do outro (até 8). Bloqueio 3, fuga
  de finalização 5, finalização que chegou perto 7, sofrida −4, movimento barrado −1,5,
  punição −6; a repetição do mesmo nome vale 60% da anterior; o resultado e as letras não
  mudaram. A barra (`PerformanceBar`, 640 × 68) mostra a letra, o medidor com o último
  lance escrito (+ PASSAGEM, − PERDEU A MONTADA), a escada com um marcador no degrau em
  que o atleta está e o nome da posição (verde do degrau 3 para cima, vermelho do −3 para
  baixo), e três números com nome: CONTROLE (m:ss), ATAQUES (finalizações que chegaram
  perto) e DEFESAS (bloqueios, fugas de finalização, fugas, reposições e inversões). O
  medidor e o marcador andam a cada quadro desenhado (antes a barra só mudava no tick da
  física), e o lance entra, fica 2,2 s e sai. A escada segue a ordem que as regras pagam
  (costas e montada 4, passagem 3); os degraus e os valores são calibração minha. A
  simulação registra o mesmo caminho, mas só a luta jogada é avaliada. Regressão em
  `run_career_tests.gd` (`_test_performance_meter`). Conferido por teste e por captura
  offscreen da barra em português e inglês; não visto em movimento nem numa luta jogada.
- **Tesoura do clinch fora da IBJJF** (operador, 24/12/2026: "eu estou conseguindo entrar
  em kanibasami na ibjjf quando eu estou no clinch, bloqueie isso"). O salto do
  over-under para o heel hook por dentro (`CE800` de quem pega, `CE810` do outro) entrou
  em `IbjjfScoring.PROHIBITED_MOTIONS`, ao lado do `59000` de longe, que já estava
  bloqueado. Segue nos outros eventos. Regressão em `run_ibjjf_tests.gd`
  (`_test_prohibited_moves`, todas as posições de clinch nos dois papéis). Conferido só
  por teste.
- **Slams em pé fora da IBJJF** (operador, 26/12/2026: "Guilhotina em pé da ibjjf quando o
  oponente sai dela, gera um slam, isso é desclassificação acho que é melhor remover a
  rota"; depois, "sim" para o mata-leão em pé). As saídas do defensor `KG031` (guilhotina) e
  `KF031` (mata-leão) jogam quem ataca de costas no tatame (medido nos clipes: a cabeça
  desce a 8 m/s) e entraram em `IbjjfScoring.PROHIBITED_MOTIONS`. A guilhotina agora acaba
  na `KG040`, que solta e volta ao over-under, e o mata-leão na `KF030`, que vira para os
  double underhooks, os dois em pé, na arena e no `BoutSim`. As entradas continuam, e nos
  outros eventos nada muda. Regressão em `run_ibjjf_tests.gd`. Conferido só por teste.
- **Gesto depois da luta dito na hora** (operador, 24/12/2026: "o tooltip de
  fans/seguidores/rapport pos luta tá ficando lá ainda no canto inferior esquerdo remova
  ele coloque um fade com ícone na hora no final da luta do que eu escolho fazer, e tá só
  um texto branco"). A linha branca saiu do aquecimento. Ao apertar □, △ ou ○ depois da
  luta, `GestureToast` entra debaixo do prompt com o ícone do gesto, o nome (CUMPRIMENTO,
  APLAUSO, TORCIDA CHAMADA), os seguidores em verde e a relação com o adversário em verde
  ou vermelho (só contra atleta do roster), fica 2,8 s e some; com Reduzir movimento
  aparece e some sem deslizar. Os valores são os de `CareerRelations.gesture_worth`, a
  mesma tabela que paga. Ícones novos `gesture_shake`, `gesture_clap` e `gesture_rally`
  em `tools/build_career_icons.py`. A relação mostrada é a nominal: no limite de ±100 a
  aplicada pode ser menor. Regressão em `run_career_tests.gd`. Conferido por teste e por
  captura offscreen em português e inglês; o fade não foi visto rodando.
- **Grappler do Ano da FloGrappling** (operador, 25/12/2026: "ao final de toda temporada
  o prêmio de grappler do ano pela flograppling (equivalente ao mvp da NBA), para isso
  revise e ajuste como funcionam os votos e ranking da flograppling, o ranking da
  flograppling e o prêmio levam em conta também o ranking da ibjjf, lutas no geral,
  eventos e performance, overall"). Onde este item contradiz o `FloRanking` descrito em
  **Roster e rankings**, vale este. **Ranking**: os pontos de uma linha são os resultados
  de antes (vitória 10 mais o overall do rival acima de 55, medalha 40, 20 ou 10 vezes as
  estrelas, metade guardada na virada do ano) mais metade dos pontos do ranking da IBJJF
  do atleta (`IBJJF_SHARE`), 4 pontos por ponto de overall acima de 60 e, para o jogador,
  2 pontos por ponto que a média das notas das lutas dele na temporada passa de 50
  (`FloRanking.season_grade`; a luta guarda `season` e `grade_score`, e num save antigo
  vale a letra). **Prêmio** (`FloAward`): no fechamento do mês 12, 50 votantes leem a
  temporada dos 10 melhores e dão 5, 3 e 1 aos três primeiros, cada um com ±12% de
  leitura própria; o mesmo ano sempre vota igual. A temporada de um rival é a base da Flo
  dele inteira vezes a forma do ano, os pontos que ganhou nas chaves do jogador, metade da
  temporada dele na IBJJF e o overall; a do jogador é o que ganhou no ano
  (`CareerState.flo_season`), metade dos pontos da IBJJF do ano, o overall e as notas.
  Vencer paga 15.000 MC (linha no relatório do mês) e 2.000 seguidores; segundo ou
  terceiro, 500 seguidores. A FloGrappling News diz o vencedor, os votos e os dois
  seguintes, e o resultado fica em `CareerState.awards`. A aba RANKING mostra como a
  votação estaria hoje e o último vencedor. Conferido com a tabela inicial em dezembro:
  com 600 pontos de temporada e overall 72 o jogador fica em 29º e fora dos candidatos,
  com 1.200 e overall 80 fica em segundo (165 votos contra 208), com 2.000 e overall 86
  vence por unanimidade. Painel, pesos e prêmios são calibração minha; quanto um jogador
  soma numa temporada de verdade não foi medido. Os pontos que um rival ganhou nas chaves
  carregam metade dos anos anteriores. Regressão em `run_career_tests.gd`
  (`_test_grappler_of_the_year`). Conferido por teste e por captura offscreen da aba em
  português; nenhuma temporada foi jogada.
- **Indicados, Revelação e Finalização do Ano** (operador, 25/12/2026: "tem que fechar
  uma lista igual no 2K e no site da flo", "Submission of the year e Breakthrough Grappler
  of the Year que equivale ao Rookie of the year", a finalização "tem que levar em conta a
  dificuldade de quem foi finalizado, o tipo de evento onde ocorreu, que minuto ocorreu,
  como foi a luta se foi de virada ou não", a revelação "é qualquer um que chegue no
  circuito 'pro no-gi', independente da idade", "no new career primeira temporada já gere
  alguns para compor o roster"). Onde este item contradiz o anterior, vale este. O post da
  FloGrappling que ele indicou só abriu a legenda (indicados ao Male Grappler of the Year,
  voto pelo link); as imagens e os nomes não foram lidos, e a lista é desenho meu. São três
  prêmios no fechamento do mês 12 (`FloAward.AWARDS`), cada um com 10 indicados e o mesmo
  painel de 50 votantes, e três tabelas a mais na aba RANKING depois da UFC BJJ (▲ ▼):
  GRAPPLER DO ANO, REVELAÇÃO DO ANO e FINALIZAÇÃO DO ANO, com a votação como está hoje.
  **Revelação**: a mesma temporada do Grappler do Ano, só entre quem chegou ao circuito
  naquele ano (`FloAward.arrived`: estreante com id `_r<ano>`), com qualquer idade; o
  jogador concorre na primeira temporada dele. Uma carreira nova já começa com um
  recém-chegado gerado por categoria, ao lado do roster
  (`CareerCircuit.first_season`): são gerados como os estreantes de todo ano, não lidos
  da IBJJF, do Nogipedia nem do BJJ Heroes (ele autorizou a consulta; não foi feita).
  Carreira já salva não ganha esses nove. Quem chegou no ano soma 20 pontos de temporada
  por ponto de potencial acima de 60 (`BREAKOUT_POINTS`: 200 a 640), senão qualquer
  primeira temporada do jogador vencia; com 600 pontos e overall 70 ele fica em segundo.
  Com os nove, cada categoria tem 16 no primeiro ano. Na tabela da finalização a coluna
  mostra a chave e quem bateu, e embaixo o minuto, o evento e a virada. **Finalização**
  (`finish_score`): o overall de quem bateu, mais 0,3 por ponto que ele é finalizado
  abaixo de 50% das derrotas (`style.subbed`), 6 por estrela do evento, até 15 por
  finalizar cedo (3 a menos por minuto) ou 10 no último minuto, e 15 de virada. A luta
  guarda o tempo de relógio e se o vencedor esteve atrás (`BoutStats.elapsed`,
  `came_back`), e toda vitória por finalização do jogador fica no histórico (`finish`);
  concorre a melhor do ano. A família da chave vem da disputa (braço, estrangulamento,
  perna), não o nome da técnica. Cada atleta do roster tem no máximo uma finalização do
  ano, sorteada do estilo dele (taxa de finalização, chave assinatura), contra alguém da
  categoria, num evento da IBJJF ou do ADCC já passado; 20% de virada. Revelação e
  Finalização pagam 5.000 MC e 800 seguidores a quem vence. Com a tabela vazia (janeiro,
  sem evento passado) ela diz isso. Números são calibração minha. Regressão em
  `run_career_tests.gd` (`_test_side_awards`). Conferido por teste e por captura
  offscreen em português; nenhuma temporada foi jogada.
- **Grand Prix Absoluto da IBJJF** (operador, 25/12/2026: "uma nova competição da ibjjf o
  grand prix absolute, chave de 8, somente por convite, quartas, semis e finais, com
  superlutas, busque sobre na internet"). Lido em ibjjf.com e na FloGrappling: o de 2026
  foi em 26/02, em Costa Mesa, com oito convidados numa chave de peso aberto, US$ 50.000
  para o campeão e onze superlutas no card. O tempo de luta e as regras não foram lidos:
  vale a regra do Grand Slam. No jogo (`CareerGrandPrix`, `CareerCalendar._grand_prix`
  e `_superfight`): fevereiro, semana 1, dois eventos no mesmo dia, cada um com
  `by_invitation`. **A chave** (`ibjjfgp_<ano>_2`): absoluto de 8 fixo, 4 estrelas,
  contra os sete melhores do circuito por overall, de qualquer peso; o campeão leva
  20.000 MC (`PRIZE`, linha GRAND PRIX PRIZE) e os outros nada. Entra quem ganhou ouro
  na temporada anterior num Grand Slam ou no Mundial, na categoria ou no absoluto.
  **A superluta** (`ibjjfgpsf_<ano>_2`, `superfight`): uma luta contra o atleta do
  roster da categoria mais próximo em overall, sem pódio, medalha nem pontos de ranking;
  paga 1.500 MC e mais 1.500 MC na vitória. Entra quem não está nos oito e teve pódio em
  Grand Slam na temporada anterior ou tem 3.000 seguidores. Não há mensagem a aceitar: na
  primeira semana de janeiro a FloGrappling News avisa, e a inscrição abre no calendário
  (fora disso a linha diz SÓ POR CONVITE e o que falta). O banner é a arte que ele
  mandou (`assets/career/events/ibjjf_grand_prix.png`). Critérios e valores são
  calibração minha. Fica de fora: o palco de um tatame só (usa o pavilhão da IBJJF), as
  superlutas dos outros atletas e o resultado do evento quando o jogador não vai.
  Regressão em `run_career_tests.gd` (`_test_grand_prix`). Conferido só por teste; o
  calendário, a chave e a luta não foram vistos nem jogados.
- **Calendário sem choque na IBJJF, pause e pontos do ADCC** (operador, 25/12/2026:
  "ajuste o calendário, para os eventos da IBJJF não se baterem, o GP da ibjjf tá caindo
  uma semana antes do europeu", "o grand prix pode ficar após o mundial, não deixe o
  mundial em dezembro"). Onde este item contradiz os anteriores (Grand Prix em fevereiro,
  convite pela temporada anterior, aviso em janeiro, Mundial no mês 12), vale este.
  **Semanas** (`CareerCalendar.events_in`): toda data da IBJJF tem uma semana livre
  antes da seguinte. Mês de Grand Slam (2, 5, 9 e 11) só tem o Grand Slam, na semana 2,
  sem Open; os outros meses têm Opens nas semanas 1 e 3. O ADCC Open fica na semana 2
  (3 em mês de Grand Slam) e os UFC BJJ Opens foram para a semana 4. O Mundial é em
  novembro (`WORLDS_MONTH`). O Grand Prix e a superluta fecham a temporada em dezembro,
  semana 3, no lugar do segundo Open: entra nos oito quem ganhou ouro em Grand Slam ou no
  Mundial na própria temporada, e a FloGrappling News avisa na primeira semana de
  dezembro. São 4 eventos da IBJJF a menos por ano. Um save com inscrição num evento
  que mudou de semana ou de mês não foi testado.
  **Pause numa luta da carreira** ("a opção é leave this event ou forfeit fight, aí dá a
  vitoria pro oponente, o que tá acontecendo agora é que estamos indo direto pro main
  menu"). O `CareerBoutExit` pedia o LEAVE FIGHT antes de a arena criar o menu de
  pausa, e ficava QUIT TO MAIN MENU; o teste instalava depois e não via. Agora ele pede
  de novo depois do `_ready` da arena, e o menu, sem dono, numa luta da carreira,
  desiste em vez de ir ao menu principal.
  **Pontos do ADCC** ("os pontos no adcc não estão sendo contabilizados"). Numa arena de
  verdade em headless a queda pontuou na segunda metade; o que ele viu não foi
  reproduzido. Causa achada lendo: a contagem de 3 s recomeçava a cada troca de guarda de
  quem está por baixo, e uma passagem levada a outra posição por cima era apagada. Agora
  o que foi ganho continua pendente enquanto a posição ainda o sustenta
  (`AdccScoring.holds`), e só o próximo movimento de quem pontua recomeça a contagem. A
  primeira metade segue sem pontos, pela regra. Depois ele disse onde foi ("foi na segunda
  metade, eu passei a guarda e depois montei, não recebi os pontos, nem abriu contagem").
  Contra a CPU, em headless, a contagem abria na passagem, mas a montada tomava o lugar
  da passagem (só 2 pontos) e a contagem parava sempre que a CPU tentava sair por baixo.
  Agora a passagem fica guardada (`pending_banked`) e é paga junto com a montada, 3 + 2,
  ao segurar a montada 3 s, e só o movimento de quem pontua pausa a contagem. Que era
  isso o "nem abriu contagem" é inferência. Regressão em `run_career_tests.gd`
  (`_test_grand_prix`, `_leave_fight_flow`) e `run_adcc_tests.gd`
  (`_test_points_survive_a_change`). Conferido só por teste; nada foi jogado.
- **Raspagem no ADCC só de dentro da guarda** (operador, 26/12/2026: "reversões não são
  raspagens! Raspagens são quando você inverte o nível de dentro da guarda", depois de
  levar 2 pontos ao ser revertido da montada para a guarda). `AdccScoring.classify` só
  dá a raspagem quando quem inverte estava com guarda ou meia; virar a montada, o cem
  quilos ou as costas é fuga e não pontua, como a IBJJF do jogo já fazia
  (`IbjjfMatch._is_sweep`). O aviso do placar diz SWEEP. Regressão em
  `run_adcc_tests.gd`. Conferido só por teste.
  No mesmo dia ("não só ADCC é uma regra universal do BJJ"): `RouteTags` etiquetava como
  raspagem toda inversão de baixo para cima; agora só a que sai da guarda, e as outras são
  fuga (estatísticas, histórico, traits e a nota usada). `run_traits_tests` e
  `run_build_tests` passam; a matriz de builds (`sim_matchups.gd`) não foi medida de novo. Ele também
  disse que a contagem não abriu numa raspagem no ADCC Open: em headless, sem CPU, toda
  raspagem das guardas abriu a contagem e pontuou, menos as que caem por cima da tartaruga
  (não pontuam, como a queda). Na sequência específica de 100 kg → katagatame
  (`HG251_00`) → montada (`LC070_00`), a saída do ataque apagava a contagem.
  Se o atacante continua por cima, a montada inicia três segundos de controle.
  Uma raspagem limpa já confirmada vale 4 e a montada separada mais 2. Se ainda
  faltava estabilizar a raspagem, a montada termina a contagem da raspagem por 4.
  Vale no período de pontos e na prorrogação. A decisão de restringir raspagens
  à guarda no jogo difere da [regra do ADCC](https://adcombat.com/adcc-rules-regulations/),
  que também aceita reversões iniciadas de baixo nos 100 kg ou na montada.
- **Rosto de quem escreve** (operador, 26/12/2026: "para mensagens, ao invés das iniciais
  coloque uma miniatura do rosto do atleta que está falando com a gente"). Na lista de
  conversas e no cabeçalho, mensagem de atleta do roster mostra o rosto dele
  (`AthleteFace`): o corpo da luta (`RivalBody`) num `CafPreview.still` de 192 px,
  fotografado uma vez e guardado por ID. Donos de seminário e outras pessoas inventadas
  seguem com iniciais. A pose é a base de luta, de cabeça baixa. Regressão em
  `run_career_messages_tests.gd`. Conferido por teste e por captura offscreen de cinco
  rostos em OpenGL, não na tela de mensagens.
- **Roster novo em carreira salva**: `CareerCircuit.active` lê o `roster.json` a cada
  vez e aplica por cima o que o save guarda por ID (overall, aposentados, estreantes).
  Então nomes, rostos e atletas novos valem também para uma carreira em andamento; só os
  nove recém-chegados da primeira temporada são de carreira nova. Não testado com um save
  de verdade.
- Sem ONE Championship (removido 03/12/2026).

### Create A Fighter e modelos genéricos

- Físico como o original (`CafPhysique`): pad X/Y 0–100, quatro pesos de
  canto (`0x827eb5b8`) sobre a tabela `c_p_b.cpb` (4 cantos × 27 slots × 7
  floats); altura `(rec[4] >> 26) + 165` cm, escala altura/185; peso
  `((rec[4] >> 18) & 0xFF) + 135` lb.
- Uniforme padrão: rash guard de manga curta + short 3001 Middle
  (`CafStandardUniform`) em quatro tecidos sem logo da Open Mat nem da academia
  (operador, 13/12/2026): preto e branco, xadrez, onça e zebra, texturas de 2048 px
  sobre o atlas inteiro do kit, feitas em HTML pela skill Hallmark em
  `tools/uniform_textures/` e renderizadas pelo Chrome headless do Windows
  (`render.sh`) para `assets/caf/uniform/`. O lutador criado veste
  `CafProfile.uniform_style` (padrão: preto e branco) e o adversário o tecido da
  própria academia, nunca o mesmo. Conferido só por captura offscreen no Linux. No UFC BJJ os dois vestem o uniforme do evento
  (`EventKits`).
- Save: `user://open_mat/caf_fighter.json` (`CafProfile`).
- **Base humana única** (operador, 09/12/2026). O operador rejeitou as malhas
  do Tripo por pessoa ("braços de minhoca", "rosto colado"). Lutadores, árbitros, coaches
  e corners são uma malha MakeHuman com morphs no esqueleto do CAF. Peças:
  - `HumanAppearance` (Resource): corpo, rosto, pele, cabelo e roupa de uma
    pessoa. `morph_weights()` interpola como o MakeHuman.
  - `HumanLooks`: as pessoas genéricas pelos nomes que os saves já usam
    (`face_00`…, `fighter_blue`) e as escolhas do CAF por cima. O save não
    mudou: `face`, `skin_shade`, `hair_color` e `hair_style` apontam para ele.
  - `HumanStaff` e `HumanOutfits`: árbitros, coaches e corners, com as roupas
    e sapatos CC0 do MakeHuman.
  - `HumanAssembler.dress(rig, look)`: troca todas as malhas do rig pelas
    peças, com os morphs misturados uma vez na CPU, e deixa de desenhar a
    pele que a roupa cobre. `reshape()` muda só músculo e peso.
  - `HumanPart` (`assets/humans/parts/*.res`): uma peça sem blend shapes, com
    cada morph guardado só nos vértices que ele move.

  Para gerar: `BLENDER_USER_RESOURCES=~/tools/mpfb/user
  HUMAN_SHAPES_CACHE=$PWD/analysis/cache/human_shapes.npz
  ~/tools/blender/blender --background --python
  tools/blender/build_human_base.py --
  godot/assets/caf/characters/fighter_blue.glb
  analysis/cache/humans/base_body.glb`, depois `godot --headless --path godot
  -s tools/build_human_parts.gd`. Copie `base_body.json` para
  `godot/assets/humans/`. Sem o cache, as 110 amostras levam ~25 min; com
  ele, ~1 min. O MPFB 2.0.18 (GPL) e os assets CC0 ficam fora do repo, num
  perfil isolado do Blender (`tools/setup_mpfb.sh`). As texturas vêm de
  `tools/blender/human_textures.py`; cabelo e sobrancelha viram cinza, senão
  a cor só escurece.
  **Encaixe no CAF** (`human_fit.py`). Nada é copiado da superfície do CAF.
  Cada osso do MPFB ganha um mapa afim até a junta do CAF de mesmo papel: a
  rotação desce pela cadeia, a estatura vai a 1,831 m e cada segmento estica
  ao longo de si. Depois os pesos do próprio MPFB ganham os nomes do CAF, com
  a espinha dividida pela altura e os membros divididos com o osso de torção.
  Os 110 morphs (`human_shapes.py`) são medidos depois do encaixe, então
  mudam volume e nunca as juntas. Nos 210 clipes, em três instantes cada, o
  pior estiramento fica em 4,65× (neutro, magro, magro musculoso e mulher),
  5,4× (musculoso pesado) e 6,0× (gordo extremo). A pele original do CAF
  chega a 6,0×. Suavizar a axila como o quadril piorou a axila.
  **Roupas** (`human_garments.py`). Rash guard longa e curta e short são
  pedaços da própria malha do corpo, cortados por planos, afastados da pele e
  alisados. Por isso herdam pesos e morphs. A barra da rash guard entra no
  short. As roupas de rua (`human_outfits.py`) usam os pesos dos pontos do
  corpo a que o `.mhclo` prende cada vértice. O cabelo e a barba são fios (ver **Cabelo e barba em fios**). `CafPhysique` só dá a escala
  por altura; o volume vem de `HumanLooks.build_for` (peso para a altura).
  Armadilhas: uma `Skin` lida em execução só tem índices de osso, e sem os
  nomes o corpo inteiro fica preso à cabeça; antes do primeiro quadro,
  `pose_clip_at` não move o esqueleto. Regressão em `run_human_tests.gd`.
- **Editor de corpo e rosto** (operador, 09/12/2026: "diferentes corpos,
  assim como é no NBA 2K"). As categorias BODY e FACE do CAF (`CafShapeRows`)
  são 24 sliders de −100 a 100 por cima do preset, mostrados em colunas
  (`CafShapeColumns`). Ficam no save em `shape` e `eyes`; saves antigos
  carregam sem eles.
- **Cabelo e barba em fios** (operador, 15/12/2026: "busque nas bibliotecas
  melhores cabelos e pelos faciais, os que tem disponíveis estão horríveis";
  depois das fotos: "os cabelos e barbas ficaram incriveis"). As malhas com
  textura do MakeHuman saíram. Cada corte (`HumanStrands`,
  `assets/humans/strands/*.res`) guarda só as curvas, numa textura, e
  `strand.gdshader` desenha cada fio como uma fita voltada para a câmera. Cada
  ponto anda com o vértice da cabeça mais próximo, então um corte serve a todo
  rosto, inclusive o escaneado. A pele debaixo escurece pela densidade do corte
  (`HumanStrands.coat_of`, na camada de detalhe da pele). De longe o jogo
  desenha menos fios, pelo LOD da malha e pelo shader, nunca mais finos que 0,6
  pixel, e suaviza a sombra e o brilho de cada um (senão a barba preta parecia
  grisalha). No Forward+ o `PROJECTION_MATRIX[1][1]` é negativo, e no OpenGL não:
  confira fio e fita nos dois. São 88 cortes (contando o raspado) e 16 barbas, todos
  com nome no editor. Os cortes ficam em `Haircuts.GROUPS`, separados por tipo (curtos,
  degradês, médios, longos, presos, cachos e afros, tranças, dreads): ◀ ▶ troca o corte,
  L1/R1 pulam para outro tipo, e o título mostra o tipo. Os cortes de barbearia (mid e low fade,
  penteado para cada lado, burst fade, cortina) ficam em `tools/strands/fashion.py`:
  a pele escurece antes de os fios começarem, e é isso que se vê como degradê. A barba
  italiana tem laterais aparadas e volume no queixo. O save guarda
  o nome do corte (`haircut`), e a lista pode mudar de ordem; os saves até a 0.4.0
  guardavam o número, e `Haircuts.NUMBERED` diz o que cada um era. A barba ainda é um
  número: barba nova entra no fim da lista. Lado raspado não se
  junta em mechas (`Comb.gather` como campo), senão vira estrelinhas. As barbas vêm
  da biblioteca do editor de cabelo do MPFB (CC0, baixada por `setup_mpfb.sh`);
  os cortes são gerados por `tools/strands/`, porque os curtos da biblioteca têm
  entradas fundas e nenhum degradê. O cabelo longo acompanha a cabeça como peça
  rígida, sem física. Para gerar (o `.venv-face` tem o numpy):
  `BLENDER_USER_RESOURCES=~/tools/mpfb/user ~/tools/blender/blender --background --python tools/blender/human_strands.py -- godot/assets/caf/characters/fighter_blue.glb ~/tools/mpfb/user/extensions/.user/user_default/mpfb/data/hair/haireditor/hair.blend analysis/cache/strands/raw`,
  `godot --headless --path godot -s tools/build_strands.gd -- head $PWD/analysis/cache/strands`,
  `.venv-face/bin/python -m tools.strands.styles analysis/cache/strands [estilo…]`
  (~30 s por estilo) e o mesmo `build_strands.gd` com `build`. Os fios da
  biblioteca foram penteados na malha padrão do MakeHuman, e não no homem neutro:
  com a base errada ficavam até 4 cm fora da pele. Conferido por captura offscreen
  (OpenGL e Vulkan por software) e por `run_human_tests.gd`; custo de GPU não
  medido.
- **Cortes do pacote do QuadDubs** (operador, 15/12/2026: "eu quero mais hair styles,
  peguei um pack com 60 do 2k", "se ficar bom pode substituir todos os nossos hairs por
  esses"). 60 dos 64 cortes do "CAP Hairstyle Overhaul" (mod de NBA 2K25; os outros 4 têm
  buracos na malha ou vieram sem textura) entraram convertidos para fios, com a mesma
  cor, sombra e pele dos demais. 12 ficaram no lugar de um nosso, com o mesmo nome no
  jogo; ficaram os nossos que o pacote não tem. O pacote não entra no git:
  `analysis/cache/strands/raw/pack` aponta para a pasta `pcreate` dele. `iff.py` lê os
  arquivos, `fitted.py` encaixa a cabeça do pacote na nossa (couro cabeludo a ±1 mm),
  `cards.py` segue cada fio desenhado na textura e o leva para 3D, `ropes.py` acha o eixo
  e a grossura de cada trança ou dread e enrola ou trança os fios em volta, e a tabela
  `PACK` de `pack.py` diz qual corte virou qual. O degradê é pintado por nós na pele, a
  partir da borda do cabelo. Precisa de `scipy` no `.venv-face`. Cada ponto do fio é
  guardado em 16 bits dentro de `HumanStrands.BOUNDS` (um centésimo de milímetro), o que
  baixou os cortes antigos de 85 para 55 MB. Os testes usam malhas inventadas
  (`tests/test_strands_pack.py`, só no `.venv-face`).
- **O rosto 13 saiu** (operador, 15/12/2026: "minha face está no jogo aquela
  antiga, no rosto 13 pode remove-la também"). O scan do Scaniverse, a pele, o
  morph e as ferramentas dele foram apagados (continuam no histórico do git). São
  12 rostos. Um save que usava o 13 abre no primeiro, sem os ajustes de rosto
  feitos sobre ele. O rosto próprio agora só entra pelo Face Scan.
- **Números e barra do editor** (operador, 13/12/2026: "os números que aparecem
  na tela, e como a barra escorre"; redesign pelo Hallmark, revisão pelo
  Impeccable, 18/40 antes). Cada slider desenha a barra na própria linha
  (`CafSliderTrack`: marca do preset no meio, preenchida dali até o valor), que
  desliza até o valor em até 0,22 s e troca na hora com Reduzir movimento; as
  colunas da direita deslizam igual. O valor é assinado ("+30", "0", "-30") em
  numerais tabulares (`UiTokens.figure_font`), numa coluna de largura fixa. As
  setas ◀ ▶ guardam lugar em toda linha e só acendem na que pode mudar; linha
  de kit sem outro kit não mostra seta nem ALTERAR e diz onde comprar. Sem kit,
  a linha de GEAR diz o tecido que o painel diz. A coluna de categorias resume
  cada uma ("3 ALTERADOS", "PADRÃO"). ○ com alterações não salvas pergunta uma
  vez (✕ salva e sai, ○ descarta) em vez de perder tudo. Num slider, um toque
  vale 5 e segurar repete de 10 em 10 (`TAP_STEP`), △ volta ao preset e L1/R1
  pulam para o grupo anterior ou seguinte (o título diz o grupo: "ROSTO,
  OLHOS"). O painel da direita diz o que significam as pontas do slider
  selecionado ("▼ ESTREITO", "▲ LARGO", `CafShapeRows.ENDS`, lidas dos pares de
  morphs de `human_shapes.py`). As opções com nome mostram a posição ("MORENA
  4 / 6"); olhos e corte no padrão dizem "PADRÃO", e o corte é numerado como o
  rosto. □ só abre o teclado numa linha de nome. Conferido por captura offscreen (inglês e
  português) e `run_caf_tests.gd`; o deslizar não foi visto rodando.

### Kits de rash guard e short

Procedimento completo na skill `kit-adaptation`. Ferramenta
`tools/rashguard_kit` (Rust):

```sh
K="cargo run --release --manifest-path tools/rashguard_kit/Cargo.toml --"
$K kit <arte>.png <pontos>.txt godot/assets/caf/rash_kits/<id>.png
```

- A ferramenta pinta sobre `inputs/kit_garments.glb` (rash guard longa e short
  da base humana, escritos por `build_human_base.py`). O UV é frente e costas
  inteiras: empilhadas na rash guard, lado a lado no short. Se a roupa mudar
  de forma, remeça os pontos do gabarito em `src/fit.rs` e `src/shorts.rs` e
  reasse todos os kits (10/12/2026: os 36 foram reassados).
- A arte é frente | costas (braços para baixo); 22 pontos nomeados por kit
  levam cada triângulo do gabarito para a arte; mangas feitas em 3D em volta
  do eixo do braço (`src/sleeve.rs`); `erase` e `decal` no arquivo de pontos.
  A manga curta é uma peça própria (`human_rash_short`) com o mesmo UV.
- **Gola e estampas como na arte** (operador, 16/12/2026: "a gola fica
  diferente do kit original", "as logos que estão esticadas e algumas
  estampas, implemente as is"). O corte do pescoço da rash guard era largo e
  esticava a gola da arte pelos ombros: `human_garments.py` agora corta em
  `NECK_POINT` z 1,527 (gola rente), e os pontos da gola em `src/fit.rs`
  seguem a borda nova (`rashguard_kit rim` lista as bordas abertas da peça).
  A pele escondida pela camisa continua dividida no corte antigo
  (`SKIN_NECK_POINT`): o cabelo se prende aos vértices do slot `head`, e mudar
  esse slot soltava os 88 cortes. As fitas das medalhas foram refeitas sobre a
  camisa nova (`build_medal_laces.gd`).
  A arte é mais comprida que o tronco da peça, então as estampas saíam ~1,65×
  mais largas que altas: `keep front|back x0 y0 x1 y1` no arquivo de pontos
  (`src/keep.rs`) mantém a proporção desenhada dentro do retângulo e volta ao
  encaixe normal em volta dele. Os 36 kits foram reassados com isso.
- **LevelXBlack de volta** (operador, 16/12/2026; tinha saído em 03/12/2026):
  patrocinador FIGHTWEAR com seis kits de manga curta (`lxb_og`,
  `lxb_pink_python`, `lxb_purple_reign_white`, rash guard e short), a partir
  dos desenhos do operador. O requisito de seguidores é calibração minha.
- Texturas e folha em 2048 px (10/12/2026; antes 1024). O torso passa por um
  drapeado suave (`src/drape.rs`): o leque de triângulos entortava as
  estampas do peito.
- **Relevo do tecido** (operador, 10/12/2026: o uniforme liso parecia uma
  massa só). Costuras, barras, cós e dobras vêm de duas peças esculpidas no
  Tripo (`inputs/garment_models/rash_guard.fbx`, `shorts.fbx`), e a arte
  continua sendo a do kit: pedir ao Tripo para aplicar as artes borrou os
  logos. `tools/blender/garment_relief.py` desenha a altura de cada ponto
  sobre a forma alisada da própria peça (dobras acima de 1,2 cm ficam de
  fora, senão os músculos da escultura entram), e `rashguard_kit relief`
  encaixa esse desenho pelos pontos de `*_points.txt` e grava o mapa de
  normais e o de cavidade:
  `blender … garment_relief.py -- inputs/garment_models/shorts.fbx REL.png 0.55`
  (sem o último número para a camisa), depois
  `$K --garment shorts relief REL.png inputs/garment_models/shorts_points.txt godot/assets/humans/textures/trunks`
  (`…/rashguard` para a camisa). `HumanClothes` aplica o par em toda roupa,
  com ou sem kit. Conferido só por captura offscreen do CAF.
- **Kits de 17/12/2026** (operador). Albino & Preto: WGBR Comp (manga curta) e
  Wu-Tang Killa Bees (manga longa), camisa e short. Adidas: Community e Ranked,
  manga curta, camisa e short. Desenhos de 2048 px. Nos shorts da Adidas as
  listras laterais encostam no contorno e viravam uma mancha branca na costura:
  a arte foi limpa junto à borda, e o arquivo de pontos diz como. As faixas
  laterais dos shorts da A&P ainda borram na costura.
- **Tênis e óculos de pódio** (operador, 17/12/2026: "ao ir pra area do podio,
  podemos trocar de outfit colocando os oculos e tenis pra vender a marca ou sair
  melhor na foto", "só não dá pra entrar no tatame com isso", "os itens se compram
  sim, se não iriam ficar exclusivos"). `CareerGear` lê
  `assets/caf/gear/gear.json` (`id`, `kind` `sneakers` ou `eyewear`, `name`,
  `brand`, `price`, `asset`, `heading`); item sem GLB não entra à venda. À venda:
  Reebok Angel Reese 1 e Shaqnosis Low, Oakley Plantaris SQ e Suture Coat
  (2.600, 2.400, 2.200 e 1.900 MC, preços meus). O operador gera uma imagem por
  produto com quatro vistas numa grade 2 × 2 (prompts em
  `Downloads\open-mat-prompts`: um pé só, o direito; lentes opacas; fontes em
  `inputs/gear_models/*_views.jpg`). As vistas vão ao Tripo por multivista
  (frente, esquerda = frente apontando para a esquerda da imagem, costas,
  direita), o FBX fica em `inputs/gear_models/` e
  `tools/blender/tripo_prop_glb.py --max-faces 20000` escreve
  `assets/venues/tripo/gear/`. Nesses modelos a frente sai em +X, e por isso o
  `heading` é −π/2. A STORE vende os dois tipos com o desconto do contrato, e
  "vestir" ali põe um de cada tipo na bolsa (`CafProfile.podium_gear`).
  `PodiumGear` é a bolsa ao lado do banco livre do aquecimento: □ junto dela
  veste ou guarda, na caminhada até o pódio e na área solta. Vestido, o tatame
  da luta e os de aquecimento recusam o passo. Os modelos são peças rígidas nos
  ossos do pé e da cabeça, em escala uniforme: o tênis tem 1,22 vez o
  comprimento do pé da própria pessoa (`SHOE_LENGTH`) e o esquerdo é o direito
  espelhado. Calçado, a pele do pé não é desenhada abaixo do cano do tênis
  (operador, 17/12/2026: "tem dedos escapando"; `_hide_feet`, `above`); o
  tornozelo acima dele continua. Os óculos têm a largura do rosto na altura dos
  olhos mais 4 mm. `GlassesFit` os assenta em duas partes (operador, 17/12/2026: "os óculos estão
  atravessando/entrando na sobrancelha, e as pernas dos óculos também", "não
  encaixam no nariz nem atrás da orelha", "ou ele fica um pouco mais alto ou
  atravessa a orelha ou fica um pouco mais descolado do rosto"). A frente
  decide só pelo rosto: o meio das lentes na altura dos olhos ou até 6 mm
  abaixo, inclinada até 15°, na pose que deixa a armação mais perto do rosto,
  lido como um relevo de 2,5 mm dos triângulos da cabeça (3 mm de folga, pelos
  pelos da sobrancelha; as plaquetas podem afundar até 8 mm no nariz e são
  moldadas de volta sobre a pele). Depois as hastes são dobradas para a cabeça
  de quem veste (`temple_bend`): abrem, fatia por fatia, até a lateral da cabeça
  sem a orelha, e sobem ou descem em linha reta desde a dobradiça até apoiar na
  orelha que fica debaixo do próprio trilho da haste, com a ponta acompanhando a
  orelha por trás. Uma peça rígida só atendia dois dos três apoios.
  `PodiumGear.glasses_report` mede o resultado, e o teste exige nos 12 rostos e
  num corpo pesado, com os dois óculos: nenhum vértice sob a pele, plaquetas a
  menos de 4 mm do nariz, armação a 0,5–5 mm da sobrancelha e 2–12 mm da maçã,
  hastes a 1–5 mm da cabeça e apoiadas na orelha. Medido: plaquetas de 0,5 a
  3,4 mm, maçã de 3 a 11 mm (o rosto 3 é o pior). As medidas usam a cabeça com os
  morphs e o Face Scan de quem veste. Nada disso existe na luta. No
  pódio rende 10% dos seguidores do pódio, ou 25% e um degrau de confiança (uma
  vez por mês) se for da marca SPORTSWEAR assinada; na entrevista, 10% ou 20%;
  item de concorrente da marca assinada não rende nada (`CareerGear.PODIUM`,
  `INTERVIEW`, calibração minha). Regressão em `run_career_tests.gd`
  (`_test_podium_gear`) e `run_venue_walkway_tests.gd`. Conferido por captura
  offscreen em OpenGL em quatro rostos, parado; num rosto escaneado, com cabelo
  comprido e andando no jogo não foi visto.
- Kits listados em `rash_kits.json` / manifesto do short (`id`, `name`,
  `texture`, `brand`, `price`); foto da loja em `godot/assets/caf/shop/`.

### Sistema visual (`DESIGN.md`)

- Direção **Mesa de arbitragem** (operador, 07/12/2026) em toda tela fora da
  luta: mesa grafite, creme só para foco, seleção e ação principal; vermelho
  e azul só para os cantos. Tokens em `UiTokens`, peças em `UiKit`; não use
  cor, fonte ou tamanho literal fora deles.
- **Caixa alta** (operador, 07/12/2026): rótulos, botões, abas, títulos,
  prompts e nomes em MAIÚSCULAS por `LocalText.label`; a prosa (frase ou
  texto que quebra linha) mantém a caixa. Ao formatar, passe o modelo por
  `LocalText.message`/`label` antes do `%` e traduza cada pedaço inserido;
  texto que vai para o save (manchetes, propostas) sai traduzido na hora em
  que é criado.
- Glifo `START` é botão: não use a palavra em rótulo que passa por `label`.

### Apresentação

- **Capa e logo** (operador, 17/12/2026: "Nova logo", "Nova capa", "atualize tudo onde
  estão as antigas, site, jogo, etc"). As duas imagens vieram dele e ficam em
  `inputs/cover/` (`open-mat-cover.jpg`, 2720 × 1530, e `open-mat-logo.png`, a logo
  "The Open Mat Game" com fundo transparente). A capa de 15/12/2026 era só o mural de
  letras ("não quero o cara na capa"); a nova traz um atleta diante do mural, por
  decisão dele. `tools/cover_art` (Rust) separa a capa na parede sem a logo e no pedaço
  da imagem que tem a logo ("remover ela [a logo] quando o fade do menu aparecer"):
  `cargo run --release --manifest-path tools/cover_art/Cargo.toml --
  inputs/cover/open-mat-cover.jpg godot/assets/presentation`. Um sobre o outro devolvem
  a imagem original. A parede debaixo da logo tem, em cada linha, o tom da parede dos
  dois lados dela, com o grão da parede lisa de baixo: um tom só para o pedaço inteiro
  deixava um retângulo mais claro nesta capa. A logo some enquanto o menu entra e volta
  com ○. **Capa de 18/12/2026** (operador: "tinha muita coisa escrita errada"): mesma
  composição com os escritos refeitos; a logo desceu (`LOGO` 51, 255, 1088 × 510;
  `COVER_LOGO_RECT` 36, 180, 768 × 360). As letras do mural começam em x = 850 e todo texto da tela fica à esquerda de
  x = 830 (`LETTERING_LEFT`). Numa capa nova, meça de novo `LOGO` e `COVER_LOGO_RECT`.
  A logo aparada vira `open-mat-logo.png` (tela do estúdio), `open-mat-pause-logo.png`
  (480 px, pausa e Moves) e `site/logo.png` e `logo.webp` (728 px); o README usa o
  pedaço da capa, porque a logo é branca e sumiria no fundo claro do GitHub. Os ícones
  saem de `tools/build_app_icon.py`. MEU LUTADOR e a montagem da carreira têm fundo
  neutro, sem a capa (operador, 15/12/2026: "meu lutador deveria usar uma tela
  neutra"). Conferido por captura offscreen da primeira tela e do menu.
- **Câmera** (`GrapplingCamera`): mesmo perfil de transmissão em todos os
  eventos, com limites físicos de cada arena. No chão usa as câmeras autorais
  do original (`OriginalCameraShots`,
  `DAT/motion/CURCamera/*.mpc`, `sys/pcam_v3`).
- **Pós-luta** (`BoutCeremony`): separação, comemoração e derrota originais
  (`common_9.mpc`, `sys/acno` 900–919). O braço erguido voltou em 20/12/2026 (`WinnerArmRaise`, ver os ajustes desse dia). Replay e a cerimônia antiga da mão levantada
  foram removidos. Corners (`CornerTeam`), HUD de transmissão (`ScoreboardHud`, `BroadcastStyle`).
- **Juiz e som:** gestos `referee.mpc JA4xx` (`RefereeGestures`), posições
  (`RefereePositioning`), SFX dos pacotes Wwise disparados pelas trilhas YATR
  (`FightSfx`, tabela `0x82cf25b0`). O barramento dos sons da luta é mais
  baixo e corta os agudos em 2,6 kHz (operador, 10/12/2026: "muito alto e
  agudo").
- **Torcida** (`Crowd`, `CrowdVoltage`, diretor `0x82bdf430`): modelos e
  animações originais (`audience_comp.mpc`).
- **Foto da vitrine do UFC BJJ Opens**: a foto que o operador mandou em 17/12/2026
  ("use essa imagem para ufc bjj opens"), fonte em `inputs/venue_photos/ufc_bjj_opens.png`
  (387 × 516, em pé: a tela corta para 16:9). Antes era um print da arena do jogo. Para
  uma arena sem fotografia, `godot --path godot --resolution 1920x1080 -s
  tools/capture_venue_art.gd -- <ruleset> <saída.png>` (no Linux com xvfb e
  lavapipe), salva em `assets/presentation/venues/`.
- **Fotos das saídas e das medalhas** de uma arena caminhável:
  `xvfb-run -a -s "-screen 0 1280x720x24" godot --path godot --rendering-driver opengl3 --resolution 1280x720 -s tools/capture_arena_views.gd -- <pasta> <ruleset>`
  (uma arena por execução, ~2 min em render por software). Cada porta de
  `VenueLife.exit_marks` vista a 7 m, e o lutador azul com ouro sobre bronze e
  depois com a prata.
- **Arenas:** bowl do UFC BJJ (`BowlArenaVenue`, cena gerada por
  `godot/tools/build_bowl_arena.gd`), pavilhão IBJJF (`IbjjfPavilion` e
  módulos), UFC BJJ Opens (`UfcOpensVenue`), ADCC Opens/Trials
  (`AdccArenaVenue`) e Worlds (`AdccWorldsVenue`). Mesas, câmeras de
  transmissão, barreiras e plataformas de corner usam os GLBs do Tripo em
  `assets/venues/tripo/`. O importador do DCC Bridge prepara os
  arquivos numa cópia isolada do projeto. Objetos repetidos na periferia do
  UFC BJJ Opens continuam em MultiMesh.
- **Premiação da carreira:** ao fechar a chave com medalha, o resultado é
  salvo antes de abrir `CareerPodiumCeremony` no pódio da própria arena.
  **Pódio padrão** (operador, 09/12/2026). Todos os eventos usam o mesmo
  modelo (`AwardsPodium`, 4,2 × 0,62 × 1,2 m) e mudam só a pintura. A
  malha e a textura neutra cinza-clara são uma geração do Tripo sem
  números, convertida por `tools/blender/podium_glb.py` para
  `podiums/standard.glb` e `podiums/skins/neutral_*`. Pedidas ao Tripo, as
  texturas por evento saíam desiguais, com degraus de cores diferentes e
  topos pela metade. Por isso `awards_podium.gdshader` pinta a cor da
  lateral e a do topo de cada família (`ibjjf`, `ufc-opens`, `adcc`,
  `adcc-worlds`) sobre a textura neutra, pela normal. Os números dos
  degraus são `Label3D`. Atrás fica o painel padrão `AwardsBackdrop`
  (operador, 09/12/2026: a grade repetida parecia gerada), com o mesmo
  esquema nas quatro famílias. O fundo e um grafismo vêm da arte da
  própria organização: faixas amarelas e aro da IBJJF, octógono pintado do
  UFC BJJ Opens, traço vermelho do ADCC e anéis do selo do Worlds. A marca
  fica no canto superior direito, e a faixa do título no alto à esquerda
  fica vazia na textura. O jogo escreve ali o nome do evento e, abaixo, a
  fase (o título é dividido no " · "). As texturas são HTML desenhado com a
  skill Hallmark em `tools/awards_backdrops/`, renderizado pelo Chrome
  headless do Windows (`render.sh`) para `podiums/backdrops/`. Na IBJJF, o
  selo Black Belt League ocupa o lugar da marca.
  `godot/tools/build_awards_seal.gd` recorta o papel branco ligado à borda
  de `inputs/event_seals/ibjjf_black_belt_league.png` e mantém o branco
  das letras. Os pódios por evento tinham números errados,
  ficavam enterrados no deck do ADCC Worlds e eram tapados pelas faixas de
  borda do tatame IBJJF. Cada arena escolhe um lugar no próprio piso
  com o palco livre até a câmera. Na IBJJF, a grade amarela da frente abre
  uma passagem diante do pódio. `run_awards_podium_tests.gd` confere o
  palco livre em cada evento, contando instâncias de MultiMesh. Em
  headless, o MultiMesh não guarda as instâncias, então
  `IbjjfPavilion.multi` copia as posições num metadado. A chave fornece ouro,
  prata e bronze (dois bronzes na IBJJF). A simulação resolve as colocações
  ainda abertas sem reaplicar desgaste nem reescrever a chave. Depois da comemoração, os atletas usam a parte de espera
  relaxada dos clipes originais. ✕ ou o fim da apresentação abre o resumo
  pós-luta.
- **Arenas caminháveis** (operador, 09/12/2026). IBJJF, UFC BJJ Opens,
  ADCC e ADCC Worlds. O bowl do UFC BJJ fica de fora. Antes da
  apresentação da luta da carreira (`BoutWalkIn`), o atleta sai da área de
  aquecimento e anda com LS até o canto dele no tatame. ✕ dentro do anel
  passa para a apresentação, e ○ pula a caminhada. Depois da chave com
  medalha, ele anda do tatame até a frente do pódio antes da cerimônia.
  `VenueStroll` controla a caminhada: câmera atrás, RS gira a câmera (o anel
  creme que marcava o destino saiu em 13/12/2026). O próprio
  lutador anda: em `FighterRig.Mode.WALK` a arena não o prende no tatame, e
  no pódio sobe o mesmo rig. As áreas permitidas são retângulos por arena em
  `VenueWalkwayLayouts`: aquecimento, corredor até o tatame e corredor até
  o pódio. Elas foram traçadas no mapa de ocupação da geometria. A altura
  do piso vem de níveis e rampas. Na IBJJF, a grade amarela da frente
  ganhou a passagem do aquecimento (`WARMUP_GAP_X`). Nos UFC Opens, a
  barreira da frente abre em `ENTRANCE_X`. No Worlds, a rampa de entrada
  agora desce do vão do palco, no piso da arena, até o deck. Antes ela
  terminava 0,9 m no ar. `WarmupArea` monta o aquecimento com props do
  Tripo (`tools/blender/tripo_prop_glb.py`, fontes FBX em
  `inputs/arena_models/warmup-*`): tatames de aquecimento, bancos (um sim,
  um não livre para sentar, com a bolsa no chão ao lado; operador, 13/12/2026),
  mesa de hidratação, pedestais e uma luz. Bancos e mesa bloqueiam
  o piso (`VenueWalkway.blocked`). A área de combate dos outros tatames
  nunca é caminhável (`VenueWalkway.fight_areas`, operador, 09/12/2026:
  "to conseguindo entrar em alguns tatames que estão havendo lutas"): na
  IBJJF o corredor da frente passava 30 cm dentro dos quadrados da fileira
  da frente, e no ADCC o corredor corria pela borda dos tatames da coluna.
  Agora ele passa entre as duas colunas. As cadeiras de corner ficam nos
  cantos em diagonal e entram nesse corredor, que é cortado em faixas em
  volta delas (`_adcc_column_edge`). Perto de uma cadeira, ele se abre até
  10 cm da área de combate para contorná-la. A caminhada usa o Walking do Mixamo
  (`MixamoMotion`), convertido para o esqueleto do CAF por
  `godot/tools/build_mixamo_motion.gd` a partir de `inputs/mixamo`. A
  conversão casa a rotação de cada osso a partir do repouso e alinha o
  T-pose do Mixamo ao repouso do CAF. Pelve, espinhas, pescoço e cabeça
  copiam só o movimento a partir do repouso (operador, 09/12/2026: "bonecos
  infláveis"). No repouso do Mixamo, o pescoço e a cabeça já pendem ~16° à
  frente, e copiar a direção do osso deixava a cabeça 30° caída no Idle,
  contra 13,5° na fonte. A direção de cada membro vai até o próximo osso
  mapeado, atravessando os ossos de torção (10/12/2026: mirava um osso de
  gordura, e as duas pernas pendiam ~19° para o mesmo lado, "todos tortos").
  A clavícula fica no repouso do CAF quando o ombro do Mixamo está na pose
  de braços baixos do Idle, e só soma o giro a partir dela (operador,
  10/12/2026: pescoço, tronco e braços "tem que ficar igual aos modelos de
  luta"). Com o giro desde o T-pose, o ombro ficava 3,4 cm abaixo do repouso
  e 4,5 cm à frente. Partir da clavícula dos clipes originais de braço baixo
  (CB900, 3 cm acima do repouso) deixava os ombros encolhidos. O Idle perde a
  inclinação média da cabeça (13° para baixo na fonte) e mantém o movimento.
  Os clipes in place guardam a
  velocidade medida pelo pé (1,57 m/s). Regressão em
  `run_venue_walkway_tests.gd`: áreas livres de props entre 6 cm e 2 m,
  aquecimento ligado ao tatame e ao pódio sem degrau acima de 30 cm, e a
  caminhada pelo controle, sem pisar em outro tatame. Conferido só por
  captura offscreen no Linux.
- **Clipes do Mixamo no tatame e na espera** (operador, 09/12/2026: "hoje
  só temos os fighting idles"; revisão do mesmo dia: "o bow pode ser
  antes de entrar no tatame", "só ao final da luta eles se cumprimentam",
  o perdedor não senta). Na caminhada, o atleta para na borda do tatame e
  faz uma reverência (Quick Formal Bow ou Quick Informal Bow,
  `VenueStroll.bow_area`). Nos planos de canto e no Tale of the Tape, os
  dois esperam no Idle. No fim da luta, os dois se encontram no meio e
  apertam as mãos (`PostBoutHandshake`: Shaking Hands 1 e 2, a 1,31 m um
  do outro; as mãos direitas se encontram entre 1,5 e 2,1 s). Depois o
  vencedor espera no Happy Idle e o outro no Idle (`PostBoutClips.settle`),
  de pé. No pódio, todos esperam no Idle, o campeão também (13/12/2026). Três atletas alongam nos tatames de aquecimento (`HumanStaff.WARMUP_ATHLETES`,
  Arm e Neck Stretching do Mixamo, 13/12/2026; só esses dois clipes vieram na
  pasta de exemplo). Os clipes do Mixamo fixam o osso `null` no
  repouso, porque nos clipes em dupla ele põe o vermelho a 1 m e virado.
- **Coaches nas cadeiras** (operador, 09/12/2026: modelos da torcida
  torcendo nas cadeiras de corner "tá estranho"). `CornerCoaches` senta
  coaches nas seis cadeiras de técnico mais próximas da luta
  (`AssentoFixoCorner`, `AssentoFixoTecnico`, `AssentoFixoEquipe`), e a
  `Crowd` deixa essas cadeiras de lado. Cadeiras vizinhas ficam a pelo
  menos 1,1 m (`MIN_SPACING_M`; o banco de equipe dos Opens tinha 0,72 m e
  os coaches se atravessavam). Os coaches ficam sentados (um quadro calmo do
  Sitting Angry do Mixamo), gritam de vez em quando (Sitting Yell,
  Sitting Angry) e, no fim, os do vencedor levantam para o Happy Idle.
  Male Sitting Pose e Standing Up ficaram de fora porque são no chão, não
  na cadeira. A escolha pula cadeiras a menos de 1,1 m de uma já ocupada
  (na IBJJF, os assentos técnicos vizinhos ficavam a 0,5 m, nos cantos dos
  tatames; desde 11/12/2026 os seis ficam na área técnica, a 1,1 m). Os seis
  coaches são de `HumanStaff` (uma mulher, um negro e um asiático).
  Regressão em `run_corner_coaches_tests.gd`.
- **Área técnica e mídia da IBJJF** (operador, 11/12/2026: coaches e quem não é
  torcida saem dos tatames e vão para "uma parte separada para black belts
  certificados pela IBJJF", atrás da grade amarela, "um corredor feito pra
  eles", com a mídia e quem tira foto). `IbjjfTechnicalArea`: um corredor de
  1,65 m, de x −14,6 a 13,3, entre a grade amarela (z 5,8) e uma grade de aço
  (`GradesTecnica`, as mesmas peças do Tripo da torcida) com tapete escuro e
  fita amarela, fechado nas duas pontas; duas placas pretas "TECHNICAL AREA ·
  IBJJF CERTIFIED BLACK BELT COACHES · MEDIA" legíveis dos dois lados. Seis
  cadeiras `AssentoFixoTecnico_*` de frente para o tatame principal (1,1 m
  uma da outra) onde `CornerCoaches` senta os seis coaches; quatro faixas-preta
  em pé junto à grade (`HumanStaff.STANDING_COACHES`, ao lado dos tatames 07
  e 09) e a mídia (`HumanStaff.PRESS`): três fotógrafos com uma câmera DSLR
  de teleobjetiva na mão direita (segue o osso da mão a cada tick, como a
  prancheta; flutuavam diante da barriga, operador 13/12/2026) (Tripo,
  `inputs/arena_models/photographer-camera.fbx` →
  `tools/blender/tripo_prop_glb.py --max-faces 20000` →
  `props/photographer-camera.glb`; `VenueStaff.CARRIED`) e um operador atrás
  de um tripé de câmera de transmissão, inteiro atrás dos pés da grade amarela
  (z 6,1; o tripé estava atravessando os trilhos). A câmera de transmissão que ficava em cima do
  tatame principal foi para a área técnica (x −8,4; operador, 13/12/2026:
  As cadeiras dobráveis ficavam de lado em toda arena: o modelo do Tripo tem a frente em
  +X, e `FoldingChairs.MODEL_HEADING` dizia +Z (operador, 17/12/2026; medido pelo encosto,
  não visto rodando).
  nenhuma câmera no tatame). Não há mais cadeiras de coach nos
  cantos dos tatames (principal e de fundo). A arquibancada da frente
  recuou 1 m e perdeu uma fileira (2 × 16 assentos, z 8,2); a grade de aço
  da torcida segue em z 10,3. O corredor não toca as áreas do
  `VenueWalkway` (aquecimento começa em x 14,2; pódio, em x −22 a −17).
  Os coaches dos tatames de fundo não existem mais (não há acesso à grade
  para a fileira de trás). Fotos do corredor:
  `godot/tools/capture_hall_views.gd` (com o salão desenhado, ~8 min a
  primeira foto em Vulkan por software). Regressão em `run_ibjjf_tests.gd`
  (`_check_technical_area`). Conferido só por captura offscreen no Linux.
- **Peças do Tripo nas arenas, vendedores e repórter** (operador,
  10/12/2026). Tendas, mesas de venda, bolsas, cadeiras dobráveis, grades de
  aço e monitores de placar são GLBs do Tripo em
  `assets/venues/tripo/props/` (fontes em `inputs/arena_models/`), postos
  por `TripoVenueModel.batch`. As cadeiras passam por `FoldingChairs`, e os
  nós `AssentoFixo*` continuam marcando onde alguém senta. `VendorStalls`
  põe uma mesa e um vendedor de `HumanStaff` (`VenueStaff`, parado no Idle)
  nas quatro tendas da IBJJF e na primeira e na última dos UFC Opens. As
  outras cinco tendas dos Opens seguem com dois observadores cada. Depois da
  cerimônia do pódio, o atleta anda até o repórter da Push Press BJJ
  (`PushPressReporter`, ao lado do pódio, diante de um painel com a marca).
  ✕ junto dele começa a entrevista ali mesmo (desde 13/12/2026). Na IBJJF dá para andar
  até as tendas: um corredor entre duas colunas de tatames sai por um vão
  novo nas placas do fundo (`VENDOR_GAP_X`) e segue pela frente das mesas.
  Em 23/12/2026 o pavilhão ganhou 8 m de fundo e outra área técnica entre as
  tendas e os tatames. Só a tenda LOJA abre o catálogo completo da carreira
  (`VenueWalkway.shop_mark`, ✕ no passeio da carreira, ○ volta ao passeio).
  O mapa de obstáculos foi regenerado e o teste de circulação chega à loja.
  Nos UFC Opens as tendas ainda ficam fora do caminho. Vizinhas a 0,5 m, as
  cadeiras de técnico de dois tatames se cruzam nos cantos. Conferido só por
  captura offscreen no Linux, na IBJJF e nos UFC Opens.
- **Mobília do Tripo, vida e chão caminhável** (operador, 13/12/2026: "gere
  modelos 3d para tudo que é montado lá", "aumente as áreas caminháveis, os
  npcs de cada arena"). `VenueProps` é a tabela dos 23 móveis novos
  (`SPEC`: tamanho real e para onde aponta a frente; fontes em
  `inputs/arena_models/`, GLBs em `assets/venues/tripo/props/`): treliça,
  grade amarela, arquibancada de alumínio, assento de estádio (e a cópia de
  180 faces `stadium-seat-far` para as milhares de cadeiras), banco de luz
  LED, moving head, caixa de som suspensa e em tripé, luminária high-bay,
  mesa de arbitragem, passa-cabo, banco de equipe, porta de saída, pilha de
  tatames, TV em pedestal, câmera de estúdio, lixeira, flight case, balança,
  cooler, posto médico e pipe and drape. `put` põe um, `scatter` um lote, e
  `truss`, `bleacher`, `drape` e `seats` cobrem um vão. Eles substituíram as
  caixas montadas em código nas cinco arenas (treliça e bancos de luz de
  `EventVenue`, grades, arquibancadas, cortinas, TVs, portas e refletores da
  IBJJF, cadeiras e luminárias do ADCC, assentos do Worlds e dos Opens, mesas
  de arbitragem, bancos de equipe). Seguem em código: pisos, paredes, telões,
  faixas, dutos e os blocos de assentos do bowl (assados por
  `build_bowl_arena.gd`). Nenhuma imagem de referência foi usada (só texto).
  `VenueLife` põe gente e tralha em volta do chão de cada arena caminhável
  (`PEOPLE` e `PROPS` por local; no Worlds as linhas são relativas ao tatame
  do meio): dois da equipe técnica conversando, um ajoelhado no flight case,
  médica no posto, o oficial da balança com atletas esperando, fotógrafo,
  caixas de som, lixeiras e coolers. As pessoas novas são de `HumanStaff`
  (`crew_1..3`, `medic_1`, `table_1`, `athlete_4..6`). Cada pegada entra em
  `VenueWalkway.blocked`, então quem está no caminho é contornado. As áreas
  de `VenueWalkwayLayouts` cresceram: na IBJJF o aquecimento vai até a grade
  de aço, e dá a volta no bloco de tatames (lateral esquerda, faixa do fundo,
  o cercado atrás das cortinas, a fileira de tendas até o canto); nos UFC
  Opens todo o campo dentro das grades, os vãos do fundo até as tendas e a
  volta por fora até a frente da arquibancada; no ADCC a volta na ilha de
  tatames, o piso sob o telão e à esquerda do pódio; no Worlds todo o deck em
  volta dos três tatames e o piso entre o palco e o pódio. Os mapas de
  ocupação que serviram para traçar saíram de um script de rascunho (não
  versionado). Clipes novos da Universal Animation Library do Quaternius
  (CC0, `inputs/quaternius/UAL1_Standard.glb`), convertidos pelo mesmo
  `build_mixamo_motion.gd` (prefixo `ual:`): `UA_TALK`, `UA_SIT_IDLE`,
  `UA_SIT_TALK`, `UA_KNEEL_FIX`, `UA_CROUCH_IDLE`, `UA_IDLE`, `UA_INTERACT`.
  Quem está em pé sem clipe próprio alterna `VenueStaff.STANDING_CLIPS`
  (operador, 13/12/2026: "eles estão todos parados"), e os vendedores,
  `VendorStalls.SELLING`. Na área de aquecimento a arena da luta fica parada,
  mas a equipe, a torcida e as lutas de fundo seguem animadas
  (`CareerWarmupLobby.LIVE_CLASSES`). Regressão em
  `run_venue_props_tests.gd` e `run_venue_walkway_tests.gd` (`_check_life`:
  ninguém em chão caminhável nem dentro de outra peça). Conferido só por
  captura offscreen no Linux e por teste; desempenho não medido.
- **Cinturão do UFC BJJ** (operador, 13/12/2026; 20/12/2026: "vamos recriar a cerimonia
  de entrega de cinturão do UFC no UFC bjj"; sobre a primeira versão, que tocava a cena
  3670 com o cinturão erguido numa mão: "eu joguei o original e vai sim pra cintura ou vai
  pro ombro, tem essas variantes", "ele tá parecendo um trofeu ou algo do tipo, tá
  esquisito pra caramba"). Numa luta de título (`ufc_bjj_title`, sem empate), com os dois
  em linha, a imagem corta para uma cena de cinturão do próprio original (`BeltHandover`,
  no lugar do braço erguido): a `DAT/pms/pb/3651_00.ypc.yz`, decodificada por
  `python3 -m tools.export_belt_scene 3651` para `assets/belt_ceremony/` (os três corpos
  numa biblioteca de clipes; a câmera, o cinturão e as formas vestidas num JSON). O
  árbitro (cast 2) ergue o braço do campeão (cast 1); o apresentador (cast 12,
  `belt_presenter`) chega por trás com o cinturão nas duas mãos, ergue, e passa os braços
  em volta da cintura do campeão, que abre os braços e olha para baixo; depois aplaude. O
  cinturão segue a trilha do original (`OBJ(1020)`) enquanto está nas mãos dele, e por
  volta do quadro 170 fecha na cintura do campeão, numa das formas do cinturão vestido do
  original (`DAT/caf/belt.pac`, `body00`), e fica ali. A luta espera 12 s
  (`SHOWN_SEC`) e mostra o prompt; a cena tem 26 s e segue atrás dele.
  **A tira** (`BeltStrap`): o cinturão do Tripo
  (`inputs/belt_models/ufc-bjj-champion.fbx`) é um laço fechado, e desenhado rígido era o
  "troféu". `godot --headless --path godot -s tools/build_belt_strap.gd` corta o laço
  atrás e o estende numa tira (`BeltStrapMesh`, `belt_strap.res`) presa aos nove ossos do
  cinturão original (`root`, `l_belt_00..03`, `r_belt_00..03`): as placas mantêm o
  comprimento e o couro atrás delas encurta até o da tira original (1,25 m). Com isso ele
  toma as formas do original: aberto nas mãos, fechado na cintura.
  **Nosso, não lido**: o original enquadra a cena do peito para cima e deixa os dois a
  1,2 m, então a cintura nunca aparece e a troca de mão não é animada (a trilha deixa o
  cinturão no quadril do apresentador e salta dos quadros 219 a 246). Aqui o apresentador
  fica 0,6 m mais perto (`PRESENTER_STEP`), o cinturão vai até a cintura em 0,6 s
  (`WRAP_SEC`) e fica 13 cm acima da pelve. Nesse trajeto ele atravessa o tronco do
  campeão. A variante do ombro não foi feita: em `3670`, `3671`, `3673` e `3674` o
  cinturão vai rígido na mão direita do apresentador, e como ele chega ao ombro não foi
  lido. Que o campeão do original termina com o cinturão vestido é o relato do operador
  mais a tabela `caf/belt.pac` e a flag `0x400` dos atores; não foi visto rodando.
  A câmera original está no JSON e não é usada. Detalhes em
  `analysis/motion_assets/belt_ceremony_probe/README.md`. Regressão em
  `run_ceremony_tests.gd` (`_test_title_belt`, `_test_belt_strap`) e
  `tests/test_export_belt_scene.py`. Conferido por teste e por fotos de uma arena de
  estúdio com campeões de 125, 185 e 265 lb; não visto em movimento nem no bowl.
- **Árbitros por evento** (`HumanStaff.official`): um sorteado por luta entre
  cinco de terno na IBJJF, dois no ADCC, dois no UFC BJJ e dois no UFC BJJ
  Opens, com mulheres em todos os grupos (operador, 13/12/2026).
  `MatContact` assenta as solas enquanto o árbitro toca os clipes originais
  de locomoção e gesto. Nos gestos, a pior peça é o terno com o braço
  erguido (`JA411`): 18 arestas acima de 4,5×, sem rasgo visível. Regressão
  em `run_referee_asset_tests.gd`.
- **Luz no bowl** (06/12/2026): chave inclinada ~25° com sombra, dois
  preenchimentos baixos sem sombra, ambiente quente, saturação 1,1 (+0,6 ms
  de GPU); IBJJF e UFC Opens com a mesma inclinação. Comparação com o
  original em `analysis/graphics_gap/README.md`; a pele voltou a rugosidade
  0,6 e borda 0,2 depois do teste do operador ("cera banhada a óleo"), só o
  relevo ficou em 0,3.
- **Produção das arenas** (07/12/2026): EventVenue instala uma treliça com dois bancos de luz cruzada sobre o tatame ativo. A geometria dos cinco locais pode projetar sombras. As arquibancadas em lote do ADCC e dos UFC Opens têm movimento de tronco no shader seated_audience. FightSfx aplica reverberação por local aos sons dos atletas e à campainha. O ADCC Worlds tem ambiência de público mais alta e reage também a eventos médios. Mesas de arbitragem recebem prancheta, console de tempo e cabos de energia e sinal até a caixa de conexão no chão. As tendas de equipe dos UFC Opens têm dez observadores sentados de frente para os tatames (as de venda estão no item das peças do Tripo). O público dos Opens ocupa cerca de metade dos lugares e o bowl concentra mais gente nas primeiras filas. O gerador headless godot/tools/build_seated_audience.gd refina oito modelos da arquibancada e conserva a malha leve como LOD. Os pisos de vinil usam rugosidade derivada do relevo e os painéis compartilhados têm bordas arredondadas. A lona do bowl usa a trama existente como relevo. Desempenho em 1080p no M4 ainda aguarda medição.
- **Qualidade M4** (`FullQualityLook`, aplicado por `EventVenue` em toda
  arena): SSAO e SSIL, chave com tamanho de luz (sombra PCSS), espalhamento
  na pele, sombras 8192, MSAA 4×, anisotrópico 16×; rash guard com
  rugosidade 0,7 e cabelo 0,6 com anisotropia. Antes/depois:
  `godot --path godot -s tools/capture_full_quality.gd -- <pasta>` (no Linux
  com `VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json` e xvfb, só
  imagem; ms só valem em GPU de verdade). `RenderBudget` ainda baixa a
  resolução 3D se o quadro não couber.
- **Gráficos por nível, e a gente do salão fora do tick** (operador, 24/12/2026: "temos
  que melhorar a performance em windows base como esse que eu estou jogando, tá jogável
  mas bem lento"). Medido no notebook dele (Iris Xe, 1080p, IBJJF) com
  `Godot_v4.7.2-stable_win64_console.exe --path godot --fullscreen -s
  tools/measure_quality_cost.gd -- <saída.tsv> [ruleset…]`, que liga e desliga cada
  efeito na mesma execução (`QUALITY_FRAMES`, `QUALITY_ROUNDS` e `QUALITY_ONLY="high;low"`
  encurtam: a tabela inteira levou 37 min ali). Em ALTO o quadro levava 264 ms e só
  128 ms eram desenho. O resto era o tick: `VenueStaff` e `CornerCoaches` posavam todo
  mundo a cada tick de física, e um quadro lento roda até 8 ticks (acima de 133 ms por
  quadro o jogo anda em câmera lenta). Agora posam em `_process`, no máximo 30 vezes por
  segundo, como as lutas de fundo: o tick da IBJJF caiu de ~14 para ~7 ms
  (`godot --headless --fixed-fps 60 --path godot -s tools/measure_tick_cost.gd`). Isso
  vale em toda máquina e em todo nível.
  OPÇÕES → GRÁFICOS (`GraphicsQuality`, `display/graphics` no `options.cfg`):
  AUTOMÁTICO, ALTO, MÉDIO e BAIXO. ALTO é o quadro do M4, sem mudança. MÉDIO: MSAA 2×,
  sombra 4096 com filtro baixo, sem SSIL nem luz com tamanho (PCSS). BAIXO: FXAA no lugar
  do MSAA, sombra 2048, sem SSAO, SSIL, espalhamento na pele, PCSS nem desfoque de fundo,
  LOD de 4 px, resolução 3D até 50% e, se o quadro seguir atrasado com a resolução no
  piso por 4 janelas, 30 fps (`RenderBudget.FLOORED_WINDOWS`). AUTOMÁTICO: chip integrado
  que não é da Apple começa no BAIXO, o resto no ALTO. Bordas, sombras e LOD mudam na
  hora; SSAO, SSIL, PCSS e o desfoque valem a partir da próxima arena. A janela do
  `RenderBudget` também fecha em 1,5 s (a 5 quadros por segundo cada degrau levava 9 s).
  Medido depois, GPU / quadro inteiro, mediana por quadro, máquina quente: ALTO
  137 / 209 ms, MÉDIO 74 / 112, BAIXO 50 / 77, BAIXO em meia resolução 24 / 53. **Não
  chega a 60 FPS nessa máquina**, nem a 30: no BAIXO o custo é por pixel, e metade do que
  sobra é o tick da luta (5 a 9 ms, 3 a 5 por quadro). O renderizador Mobile mediu cerca
  de 30% abaixo do Forward+ no BAIXO (16 contra 24 ms em meia resolução), com muito
  ruído, e não entrou: pede reabrir o jogo. Tirar a arquibancada em lote, as lutas de
  fundo ou o glow não mudou o BAIXO. Os valores dos níveis são calibração minha.
  Regressão em `run_presentation_tests.gd` (`_test_graphics`) e
  `run_corner_coaches_tests.gd`. Conferido por teste e pelas medições; o jogo no BAIXO e
  no MÉDIO não foi visto nem jogado (FXAA, sombra menor, a equipe a 30 poses por
  segundo), e nada foi medido no Mac.
- **BAIXO sem desfoque, só os modelos** (operador, 25/12/2026: "em low end pcs: remova
  qualquer coisa referente ao blur", "foque na qualidade dos modelos 3d somente",
  "diminua a torcida e outras lutas também"). Onde este item contradiz o BAIXO do item
  anterior, vale este. No BAIXO nada amacia a imagem: sem desfoque de fundo (já era), sem
  brilho (`glow`), sem FXAA e sem MSAA, e a resolução 3D nunca desce de 70% (era 50%). As
  malhas voltam ao detalhe inteiro (`lod` 1, era 4). Em troca, senta 35% da torcida
  (`Crowd`, `AdccGrandstand`, `UfcOpensStands`, o bowl do Worlds) e fica um terço das
  lutas de fundo, as mais próximas do tatame da luta (`IbjjfBackgroundBouts.kept`).
  Sombras 2048, sem SSAO, SSIL nem espalhamento na pele, como antes; se o quadro seguir
  atrasado com a resolução no piso, 30 fps. Torcida e lutas valem a partir da próxima
  arena. Os blocos de assentos assados do bowl do UFC BJJ não mudam. Sem antisserrilhado
  as bordas ficam serrilhadas, e com o piso em 70% o BAIXO pode ficar mais pesado que o
  de ontem: **nada disso foi medido nem visto** na Iris Xe (a medição de 24/12 dizia que
  tirar a arquibancada, as lutas de fundo ou o brilho não mudava o BAIXO de então).
  Números são calibração minha. Regressão em `run_presentation_tests.gd`
  (`_test_graphics`).
- **Lente que respira e fundo desfocado** (operador, 17/12/2026, sobre o motion
  blur de 07/12/2026: "não vejo pq ter, não tem giros de câmera abruptos, acho
  que um FOV e ajustes na câmera seriam melhores"). `MotionBlurLook` e os addons
  `godot-motion-blur` e `easy-compositor` saíram. No lugar, `GrapplingCamera.breath`
  soma graus à lente do plano: −3° na disputa de finalização, −1,5° numa posição
  de chão parada há 1,5 s, +2° numa transição em pé; a lente continua abrindo se
  um membro sair do quadro, e Reduzir movimento a deixa parada. `BroadcastFocus`
  põe na câmera da luta só o desfoque distante: nítido até 1,5 m atrás do foco,
  todo desfocado 6 m depois, mais forte no chão e no fim (0,07 contra 0,04). Os
  números são calibração minha; no original a lente só alarga. Regressão em
  `run_presentation_tests.gd`. Nada disso foi visto no Forward+, e o custo de
  GPU do desfoque não foi medido.
- **Learn to Play:** 33 aulas sem kimono em seis categorias (`PracticeLessons.TABLE`);
  progresso em `user://learn_to_play.cfg` (`done_v2`). Os dois vestem o uniforme do UFC
  BJJ (`arena.event_uniform`, operador, 17/12/2026). Numa aula com mais de uma posição o
  cartão só acende os comandos da posição atual (`PracticeCoach.light_rows`): em EM PÉ
  7/8, L2 + RS ↓ nos double underhooks é a queda de body lock, e só nas costas em pé
  leva à tartaruga. A aula LEIA A DISTÂNCIA: A C T (operador, 19/12/2026: "adicione no
  learn to play como funciona o ACT pois hoje está implícito") explica as três letras
  sobre a barra de energia e termina ao entrar numa pegada ou queda.
  **Curso de kimono** (operador, 27/12/2026: "Tem que ter um aprenda a jogar de kimono
  também"). O menu abre `CourseMenu`: SEM KIMONO (33 aulas, no bowl do UFC BJJ) e COM
  KIMONO (28, no pavilhão da IBJJF, jogador de azul), cada um com o próprio progresso
  (`done_v2` e `done_gi` no mesmo arquivo). As aulas de kimono ficam em
  `GiLessons.TABLE`, nas mesmas seis categorias, e ensinam o que o pano muda: quedas do
  collar tie, passagens, raspagens, fugas, defesa e as finalizações de gola, manga e
  punho. O que completa a aula vem todo da tabela (`goal`, `tap`, `defense`, `free`); as
  regras do `enum` do `PracticeCoach` valem só no curso sem kimono. Na luta a técnica é
  sorteada, mas a aula mostra sempre a que o texto descreve (`clip` do passo →
  `PracticeLessons.shown_clips` → `UfcGround.taught`). Escolha das técnicas e textos são
  meus. Regressão em `run_gi_lessons_tests.gd`, que faz cada aula por todos os caminhos do
  cartão. Conferido por teste e por captura offscreen; ninguém jogou o curso.

## Face Scan (plano v4, pedido do operador em 14/12/2026)

O jogador escaneia o rosto pelo celular e aplica em MY FIGHTER. Partes:
`web/` (Go: páginas `/conta` e `/face` em TypeScript, API e limpeza, com o SQL em
`web/supabase/migrations/`), `processor/` (Python: ajuste e textura, com o
`bake_uv` em Rust em `processor/native/openmat_face`) e `godot/account/`.

**Cada serviço no próprio repositório** (operador, 15/12/2026: "crie repos para
eles também com suas próprias ci/cd"). `web/` é o `rodrigobsimon2/open-mat-web` e
`processor/` é o `rodrigobsimon2/open-mat-processor`, os dois privados. O git do
jogo ignora as duas pastas, e `tools/services.sh` as clona ou atualiza. Cada um
tem README, `NOTICE.md` e um workflow que testa todo push e, na `main`, publica no
Railway com o segredo `RAILWAY_TOKEN` (um token do projeto, criado no painel do
Railway: o login do CLI não tem permissão). Sem o segredo, o workflow só testa e
avisa que não publicou. Para mudar um
serviço, faça o commit e o push dentro da pasta dele.

- **O jogo só mostra conta e Face Scan com um servidor configurado**:
  `godot/account_server.cfg` (fora do git, escrito pelo `setup_mac.sh`;
  ignorado em headless), `OPENMAT_SERVER` ou `[account] server` em
  `options.cfg`. Há três entradas: a primeira tela (`WelcomePanel`: Entrar /
  Criar conta / Jogar offline, plano §1), OPTIONS → Account e MY FIGHTER →
  APARÊNCIA FÍSICA → FACE SCAN, que vincula ali mesmo e segue para o scan
  (operador, 14/12/2026: "o caminho de vincular não está claro"). A aparência
  só muda em **Aplicar**; o scan entra sobre o homem médio e os sliders somam
  por cima (`HumanLooks.for_character`, `colors["scan"]`).
- **Testar num computador só** (Mac com macOS 15+):
  `tools/setup_mac.sh` (operador: "coloque tudo no setup_mac.sh") prepara
  Python 3.12, o processador com EOS, a página e a malha, abre o editor e
  sobe `openmat demo` com banco e Supabase em memória
  (operador: "levante um mock"; código de e-mail 123456). O celular usa o
  endereço HTTPS; o jogo, `OPENMAT_SERVER=http://127.0.0.1:8765`, porque o
  Godot recusa o certificado próprio.
- O servidor de teste roda em segundo plano (`setup_mac.sh stop` encerra) e
  guarda o certificado próprio em `processor/models/certs`. Com
  `OPENMAT_SERVER` em `~/.openmat.env`, o mesmo script só grava o endereço
  publicado para o jogo: nada é instalado nem fica rodando no computador.
- **Publicado** (operador, 14/12/2026): Railway, projeto `openmat` na conta
  pessoal (não a de trabalho), em `https://openmat-web-production.up.railway.app`,
  serviços `openmat-web` e `openmat-cleanup` (cron `*/5`), região US East;
  Supabase em `sa-east-1`, SQL aplicado. Atualizar: push na `main` do `open-mat-web`.
  Segredos em `~/.openmat.env` (fora do git).
  SMTP pelo provedor do operador; modelo do e-mail em `web/supabase/templates/`.
  Uma captura real do operador (25 fotos de um celular) percorreu login,
  envio, fila, processamento, limpeza e Aplicar em 15/12/2026.
- **Processador sempre ligado** (operador, 15/12/2026: "tem que ficar
  processando direto, quem vai baixar o game não vai querer esperar ou colocar
  chaves de ambiente"). O scan dele ficou na fila porque nenhum `worker.py`
  rodava. Agora é o serviço `openmat-processor` no Railway, na região dos
  outros, com as chaves do `openmat-web` por referência. Um push na
  `main` do `open-mat-processor` publica de novo. Se a malha da cabeça mudar, rode
  antes `tools/export_processor_head.sh`, que escreve `processor/head/`. A imagem só sai se processar um scan inteiro de
  fotos sintéticas. O `worker.py` só vigia a fila (19 MB); cada scan roda o
  `pipeline.py` num processo próprio, que devolve a memória ao terminar. Pico
  de 0,87 GB com 25 fotos de 1080 × 1920 (era 1,16 GB), porque o plano trial do
  Railway limita o serviço a 1 GB; por isso as fotos são cortadas no rosto
  antes de pintar (mesmos pixels). O ajuste usa a derivada exata
  (`face_core.Vistas`): mesmo resultado, 25 s por scan em vez de 74 s nesta
  máquina. Ao ligar, o serviço ensaia um scan sintético e registra tempo e
  memória (`railway logs --service openmat-processor`): 47 s e pico de 739 MB
  no Railway com 21 fotos de 1080 × 1440. **O trial acaba** em 30 dias ou
  quando gastar os US$ 5, e aí todos os serviços param; manter exige o plano
  Hobby (US$ 5 por mês).
- **Espera do scan** (operador, 15/12/2026: "melhore a tela de espera do scan do
  jogo colocando uma barra de progresso"). `ScanProgress` mostra as quatro etapas
  (fotos, fila, montagem, download), o relógio da etapa e uma barra. As fotos são
  contadas pelo servidor (`received` em `GET /captures/{id}`). Fila e montagem não
  têm contagem: a barra segue o tempo habitual (8 s e 50 s) e desacelera sem chegar
  ao fim, com o aviso de demora. Ao lado, a cabeça da base em pontos acende com o
  progresso (`ScanHead`). A etapa e a hora ficam no `account.json`, então sair da
  tela não zera. O foco fica em VOLTAR, para um ✕ sem querer não cancelar.
- **Rosto que não aparecia** (operador, 15/12/2026: "a nova face não havia sido
  aplicada"). A falha dele não foi reproduzida. Uma causa existia: sair da conta
  apaga os arquivos baixados, e o lutador continuava marcado com o scan, vestindo
  o rosto do preset sem aviso. Agora a linha FACE SCAN diz NÃO BAIXADO, e
  `FaceRestore` baixa de novo ao abrir o jogo ou a tela do scan. Aplicar também
  devolve os ajustes do rosto ao meio, porque tinham sido feitos sobre outra
  cabeça; os do corpo ficam.
- **Tamanho da cabeça** (operador, 15/12/2026: "a cabeça escaneada está muito
  pequena em relação ao corpo"). Comparado ao scan métrico dele, o rosto saía 12%
  menor (olhos a 75,7 mm em vez de 91,6). O ajuste escolhia a lente pelo EOS, que
  trata a foto como tirada de longe, e numa foto de perto encolhia a cabeça nos
  sliders de tamanho. Além disso, o peso da regularização caía numa foto mais
  nítida. Agora a lente é resolvida junto com o rosto (`fit.through_the_lens`,
  de 0,6 a 2,4) e toda captura é medida como se os olhos ficassem a 130 px
  (`fit.SPAN`). Em 4 rostos sintéticos fotografados a 42 cm, a escala que faltava
  caiu de 8–9% para 0–4%. Um scan novo dele, já com esse ajuste, ainda saiu 5% menor
  ("o rosto escaneado ainda é desproporcional em relação ao corpo, é menor"): foto não
  diz o tamanho de uma cabeça, e o que o ajuste não explica vai para os sliders de
  tamanho. O jogo agora usa de todo scan só a proporção entre largura e altura, na
  cabeça de tamanho normal (`FaceManifest.weights_of`). Contra o scan métrico dele, o
  erro foi de 2,9 para 1,9 mm e a escala que faltava de 3,7% para 0,8%. Vale para scans
  já feitos. Quem quiser outro tamanho usa os sliders de cabeça do editor.
- **Olhos** (operador, 15/12/2026: "meus olhos saíram meio que carne viva").
  A prévia do scan não tinha os globos, e aparecia o forro vermelho da órbita:
  `FaceMesh.eyes()` exporta os olhos junto da malha (fora do `version()`), e
  `pipeline.preview` os desenha. A íris castanha do MakeHuman é vermelha (RGB
  mediano 71, 11, 1): `human_textures.py` a recolore em castanho para todos os
  lutadores.
- **Cores da página** seguem o plano (azul na ação, vermelho em cancelar),
  não o creme do `DESIGN.md`; as telas do jogo seguem o `DESIGN.md`.
- **Seguir o plano** (operador, 14/12/2026: "o EOS é o diferencial", "siga
  o plano sempre"). O jogo roda só em computador (Windows, macOS, Linux):
  não há TV, o vínculo é com o computador.
- **EOS por vista** (`processor/eos_fit.py`, plano §5): ajusta cada foto no
  Surrey Face Model com expressões, alinha os pontos 3D à cabeça do jogo e
  dá a pose por `cv2.solvePnP`; `face_core.ajustar` resolve sliders e poses
  juntos, com duas vistas oblíquas reservadas, e o residual de até 3 mm só
  fica se as melhora (`fit.py`, `residual_mesh.py`, `godot/humans/face_residual.gd`).
- **Python 3.12** (`uv venv -p 3.12`): o `eos-py` não tem pacote para
  versões novas. `python processor/fetch_models.py` baixa o modelo da mesma
  versão, com SHA-256 (fora do git: o SFM é só para uso não comercial).
- **Tabela de pontos por versão da malha** (`FaceMesh.version()`, também o
  `MESH_VERSION` do servidor): 50 pontos iBUG, sem o contorno da mandíbula.
  `godot --headless --path godot -s tools/export_face_mesh.gd -- <malha>`,
  `xvfb-run -a godot --path godot --rendering-driver opengl3 -s tools/render_scan_views.gd -- <renders> targets`,
  `python processor/anchors.py <malha> <renders>/0000.png`
  (tudo junto em `tools/export_processor_head.sh`).
- A malha é exportada pelo Godot (as peças que o jogo veste), e não pelo
  Blender como o plano descreve.
- **Precisão medida só em render sintético** (6 rostos com sliders
  conhecidos, 21 vistas, escala removida): cabeça neutra 2,43 mm, ajuste do
  plano 1,93 mm, com o residual 2,00 mm. Em fotos reais não foi medida. O
  limite é o MediaPipe, que põe os pontos a ~4 px da verdade (com pontos
  exatos o ajuste erra 0,05 mm). Por isso `regularizacao` é 4000, e não o 0,3
  do plano, com o qual o ajuste piorava a cabeça neutra. O residual passa na
  validação por reprojeção do plano mas piora um pouco o erro verdadeiro.
  Um ajuste calibrado pelo próprio detector (fora do plano, não commitado)
  chegava a 1,54 mm.
- `TEXTURE_BACKEND=rust` usa o `openmat_face` (`maturin develop --release` em
  `processor/native/openmat_face`): na textura de 2048 px, 1,1 s contra 24 s do NumPy,
  diferença máxima de 1 nível. Máscaras chegam como bytes: o PIL grava
  `True` como 255, que num `bool` do Rust é comportamento indefinido.

## Engenharia reversa

- **Alvo:** UFC Undisputed 3 (XDVDFS, 7.838.695.424 bytes; ISO SHA-256
  `227cf4fe6c2a36857fe654d3c8413dd20a83eb1493d53f2e8a4ef469f56812dd`).
  `default.xex` SHA-256
  `39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8`
  (`VEGAS3Xenon_Master.exe`). Identidade em `analysis/evidence/`.
- **Ferramentas:** REA 6.8.0 + Ghidra 12.1.3 (JDK 21), uma instalação
  principal fora do projeto. Linguagem `PowerPC:BE:64:Xenon` (extensão
  GhidraXenon em `~/tools/ghidra_12.1.3_PUBLIC/Ghidra/Extensions/`; rollback em
  `analysis/evidence/xenon_extension_install.json`). O REA não abre XEX:
  `python3 tools/xex_image.py extracted/default.xex` gera a imagem de memória
  (base `0x82000000`, entrada `0x823c7e68`). Em
  `capture_process_scenario` use `idle_timeout_ms ≈ timeout_ms` (o padrão de
  30 s mata execuções silenciosas e deixa Java órfão).
- **Recortes:** `analysis/motion_assets/<nome>_probe/` (seeds, mapping,
  funções decompiladas). Reutilize antes de abrir sondas novas; decompilação
  geral em `analysis/decompiled/` (não edite arquivos gerados).
- **Formatos** (leitores em `tools/`): `.pac` (cabeçalho 16 B + entradas de
  32 B), `.mpc` (`mpc_catalog.py`), `JBOY/YOBJ` malhas → GLB
  (`jboy_to_glb.py`), `YANM/YATR` animações (`yanm_decoder.py`,
  `yanm_chunks.py`), `YCX` colisão de 64 B/registro (`ycx_reader.py`),
  texturas LZX (`lzx_texture.py`, `ytx_reader.py`), Wwise (`wwise_pck.py`,
  `wwise_hirc.py`). Unidades do original: cm, Y negativo para cima.
- **EA Sports UFC Mobile 2** (operador, 26/12/2026: "rode um REA nesse APK"): a disputa de
  finalização, os fatores da IA e o que falta no pacote estão em
  `analysis/ufc_mobile_2/README.md`. Nada dele entrou no jogo.
- **EA Sports UFC para celular, 2014** (26/12/2026): o banco de animações ANT e a conversão para o
  nosso esqueleto (`tools/ant_bank`, Rust) estão em `analysis/ufc_mobile_1/README.md`. O chão dele
  está no jogo (ver as decisões do operador).
- **BeJJ** (26/12/2026, jogo de cartas de jiu-jitsu de kimono): os clipes foram extraídos com
  `tools/unity_clips` (Rust) e estão em `analysis/bejj/README.md`. São as técnicas das lutas de
  kimono (ver as decisões do operador).
- **Tabelas de grappling:** `sys/wtbp`/`wdat` (técnicas; `wdat_table.py`),
  `wazatbl` (comandos por posição/papel/direção; `waza_table.py`), `posMv`
  (motion ↔ posição), `sys/alist`, `sys/acno`, `sys/tmlist`, `sys/ragd`
  (ragdoll Havok 2010.1), `sys/prtb` (parâmetros de estamina). Catálogo em
  `godot/assets/grappling_catalog.json` (`tools/grappling_catalog.py`).
- **Endereços úteis:** despacho de comando `0x82e74ee0`; buffer de entrada
  `0x82e97840`; espelhamento `0x82e98138`; por quadro do lutador `0x82ca64b0`
  (clipe → IK → ragdoll `0x82bf1100` → `0x82648fe8` → cópia `0x82bec6e0`);
  chave global do ragdoll `0x8333a0dc`; tabela de corpos `0x83333f18`.
- **Original rodando** (só leitura de memória, ferramentas em `tools/xenia`):
  Xenia Canary em `C:\Users\rodrigosimon\xenia-canary` e a recompilação
  nativa `UFC3ReX` v1.2.2 em `C:\Users\rodrigosimon\UFC3-Recomp\…` (processo
  `ufc3.exe`, velocidade cheia). Memória do jogo = endereço do hóspede +
  `0x100000000`. Corpos `hkpRigidBody` pelo nome em `+120`
  ("Ragdoll_Bip …"), rotação `+0xf0`, posição `+0x120`, inércia `+0x1a0`.
  **Captura contínua** (Rust, `tools/ufc_reader`, só leitura): compilar no
  WSL com `cargo build --release --target x86_64-pc-windows-gnu
  --manifest-path tools/ufc_reader/Cargo.toml` (mingw-w64) e rodar
  `tools/ufc_reader/target/x86_64-pc-windows-gnu/release/ufc_reader.exe
  stream "$(wslpath -w <pasta>)" <segundos> [--hz 30]` com o jogo numa luta ou
  no free practice. Acha os ragdolls (vtable `0x82136e54`) e grava
  `layout.json` + `frames.bin` (carimbo em µs, cabeça do objeto, poses
  `+0xf4/+0xf8/+0xfc` e os 27 corpos por quadro); para no tempo ou ao criar
  `<pasta>/stop`. O coletor antigo em Python/PowerShell
  (`tools.xenia.sample_fighters`) lê ~2 vezes por segundo.
  **Qual clipe tocou** (Rust, `tools/clip_match`): `python3 -m
  tools.clip_library` decodifica uma vez os 9.005 clipes de lutador
  (`analysis/cache/clip_library.bin/.tsv`); `cargo run --release
  --manifest-path tools/clip_match/Cargo.toml -- <captura>
  analysis/cache/clip_library <saída>.tsv` compara cada quadro de cada
  lutador, normal e espelhado, com todos os quadros de todos os clipes
  (rotações locais, sem pelve e espinha; ~1 min para 10 min de captura em 12
  núcleos). Em `stream1` 91% dos quadros ficam abaixo de 9° por osso
  (mediana 5,7°) e metade toca espelhada; linha do tempo em
  `analysis/motion_assets/xenia_runtime/stream1/clips_timeline.txt`.
- **Quem joga o original é o operador**, com o DualSense; eu só leio a
  memória. Não dirigir o jogo por controle virtual (ViGEm, `pad.ps1`,
  `act.sh`): já deu errado e o operador vetou em 06/12/2026. A pausa do free
  practice tem Action List, Position Table e Position Change (põe os dois em
  qualquer posição). O clipe tocado se identifica pela pose capturada contra a
  biblioteca de clipes decodificados.

## Coding guide

- Uma tarefa por função e uma responsabilidade por módulo. Funções de 4–20
  linhas, sem preenchimento artificial; arquivos abaixo de 500 linhas.
- Nomes específicos; evite `data`, `handler` e `Manager`. Prefira nomes fáceis
  de localizar com `rg`.
- Tipos explícitos em parâmetros, retornos e variáveis; prefira modelos
  tipados a estruturas genéricas.
- Extraia lógica compartilhada. Retornos antecipados, até dois níveis de
  aninhamento.
- Erros informam o valor inválido e o formato esperado.
- Injete dependências por construtor/parâmetro; em cenas, inicialize pelo pai.
- GDScript: tabulação, `snake_case` em arquivos/funções, `PascalCase` em
  classes. Formatadores: `gdformat`, Black, Prettier.
- Preserve comentários de intenção e proveniência (endereço, recorte, pedido do
  operador com data). Documente funções públicas com intenção e exemplo.
- Separe regras, apresentação e ferramentas; agrupe recursos por
  funcionalidade. Referências: [boas práticas do Godot](https://docs.godotengine.org/en/stable/tutorials/best_practices/index.html),
  [estilo GDScript](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/gdscript_styleguide.html),
  [tipagem estática](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/static_typing.html).

## Testes e commits

- `./tools/test`: Python (`tests/`), Rust (crates em `tools/`) e as suítes
  Godot headless (exige a versão de `godot/ENGINE_VERSION`). `--python-only`
  pula o Godot e mantém os testes Rust quando o Cargo está instalado. Uma
  suíte pode ser executada com `./tools/godot_test run_<nome>_tests`.
  **Só as suítes alcançadas pela mudança rodam** (operador, 14/12/2026:
  "sempre que precisamos subir alguma coisa toda suite roda, isso é
  inaceitável"). `tools/test_select` (Rust) recebe os arquivos que diferem
  de `origin/main` (`TEST_BASE` troca a base), com ou sem commit, e segue
  quem cita o nome do arquivo, o `class_name` ou o autoload, até dois saltos
  (`TEST_HOPS`): um arquivo comum alcança 5 a 14 das 51 suítes, os centrais
  (`FighterRig`, `StaminaPool`) 27 a 39. O corte em dois saltos é escolha
  minha: seguido até o fim, o projeto inteiro se alcança. Asset que ninguém
  cita, arquivo removido, `project.godot` e o próprio runner rodam tudo;
  docs e ferramentas fora de `godot/` não rodam suíte nenhuma.
  `./tools/test --all` roda as 51.
  As suítes do Godot rodam em paralelo, cada uma com a própria pasta de
  usuário, e o resumo mostra o tempo de cada uma (operador, 14/12/2026:
  "demoram muito"). O paralelismo é uma suíte a cada 2,5 GB de memória, no
  máximo metade dos núcleos (`TEST_JOBS=N`): seis de uma vez numa máquina de
  7 GB esgotavam a memória e travavam o terminal. Com `--all`, 3 por vez
  levam ~10 min (582 s); a soma das suítes é ~29 min de CPU, e as mais
  lentas são traits (177 s), chave (136 s) e carreira (105 s).
- Montar uma arena custava 15 a 45 s porque cada móvel relia o GLB, cada rig
  relia a cena e as texturas do lutador e reinstalava os clipes na biblioteca
  que todos os rigs compartilham. Agora ficam guardados
  (`TripoVenueModel.scene_of`, `FighterRig._packed`, `HumanMaterials.kept`,
  `ExtraMotion._libraries`): 3 a 14 s na primeira montagem e 1 a 5 s nas
  seguintes, medido em headless. Vale também para o carregamento no jogo,
  ainda não medido no Windows nem no Mac.
- Cada função nova tem teste; correção exige regressão. Testes rápidos,
  independentes e autoverificáveis; I/O externo com fakes nomeados.
- Commits em `main` como `godot: …` ou `analysis: …`, descrevendo mudança,
  evidência, testes e limitações. Artefatos volumosos fora do git.

## Skills do projeto

As skills próprias ficam em `.claude/skills/<nome>/SKILL.md` e têm link
em `.agents/skills/<nome>/`. As skills de Godot instaladas no repo ficam
em `.agents/skills/godot-*/SKILL.md`. As skills do Blender ficam no
diretório de skills do usuário do Codex (`~/.codex/skills` nesta máquina)
e podem ser lidas pelo caminho. Leia as skills relevantes antes de aplicar
seus procedimentos. Os padrões do Open Mat valem para os exemplos das
skills externas. `python3 -m tools.export_skill <nome> --out DIR` gera o
pacote `<nome>.skill` de uma skill própria.

- `kit-adaptation`: adaptar a arte de uma rash guard ou de um short e vendê-la
  na STORE da carreira.
- `hold-captures`: fotos de uma posição ou finalização (4 ângulos, os dois
  lados), medição de atravessamentos e correção (`./tools/capture_holds`).
- GDScript e cenas usam `godot-gdscript`, `godot-nodes-scenes`,
  `godot-signals-groups` ou `godot-resources` conforme o código tocado.
  Física, clipes, câmera, materiais e som usam `godot-physics`,
  `godot-animation`, `godot-3d-essentials`, `godot-shaders` e
  `godot-audio` conforme o subsistema.
- Menus e HUD usam `godot-ui-control` com `DESIGN.md`, `UiTokens`,
  `UiKit` e `PadGlyphs`. Suítes e CI usam
  `godot-gdscript-headless-testing` com os runners existentes.
- Em trabalho novo no Blender, `blender-director` ajuda a escolher a
  disciplina. Para ajustes de corpo e deformação, use `character-artist`
  e `rigging`. Para geometria de arena, use `environment-artist`,
  `scene-assembly` ou `prop-artist`. Para conferir um asset, use
  `qa-review` e, quando precisar medir custo de malha, `asset-optimization`.
- Há duas skills `godot-export`. Para gerar builds do jogo, leia
  `.agents/skills/godot-export/SKILL.md`. Para exportar GLB do Blender,
  leia a global em `~/.codex/skills/godot-export/SKILL.md`.
