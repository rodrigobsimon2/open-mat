# Jogar com controle

O jogo usa o DualSense como referência, e todos os prompts mostram os ícones
PlayStation desenhados pelo projeto (`assets/ui/pad`, `tools/build_pad_glyphs.py`).
Por enquanto, nenhum texto menciona outro controle.

## Esquema de controles (refeito em 03/12/2026)

O operador pediu para refazer tudo ("tá tudo muito confuso, controles pra todo
lado"). Havia cinco famílias de gesto (□ e ✕ soltos, RS, L1 + RS, L2 + RS,
L1 + L2 + RS, R1 + RS, L3) e duas tabelas disputando o mesmo gesto: uma
transição curada em L1 + RS perdia para o comando original da mesma direção.
Por isso L1 + RS ↑ na tartaruga ia para o crucifixo, no controle lateral para a
montada em S e na montada para o controle lateral.

Agora há quatro regras, iguais em todas as posições, e uma única tabela
(`ControlScheme`, `godot/arena/control_scheme.gd`) lida pela entrada do jogo,
pelos prompts na tela, pela lista Moves e pelos cartões do Learn to Play:

| Intenção | Comando | Vale onde |
| --- | --- | --- |
| Mudar de posição (transição, troca de pegada, raspagem, fuga) | RS ↑ → ← ↓ | Clinch e chão |
| Derrubar | L2 + RS ↑ → ← | Em pé e no clinch |
| Finalizar | L1 + ✕ △ ○ □ | Qualquer posição |
| Finalização da segunda página | L1 + L2 + ✕ △ ○ □ | Posições com mais de quatro finalizações |
| Soltar / sair | ○ | Clinch, finalização, guarda aberta; por baixo no chão, levantar |
| Puxar guarda | RS ↓ | Todo clinch |
| Pegadas em pé | □ (collar tie), △ (over-under) | Em pé, separados |
| Andar | LS | Em pé e no clinch (no clinch, passos em dupla do original) |
| Defender | R2 | Quando o adversário inicia uma transição |
| Reverter | R2 + RS (qualquer direção) | Primeira metade da janela de defesa, custo dobrado |
| Conduzir a finalização | RS | Durante a disputa |

- **Lados (05/12/2026):** o mesmo movimento para cada lado fica em RS → e
  RS ← da mesma página (ex.: guarda aberta por cima, RS → passa para um lado e
  RS ← para o outro). → termina do lado em que a posição está, ← cruza. Com a
  posição espelhada, → e ← trocam, como o original faz
  (`0x82e98138`, `0x82d70ff8`); a lista Moves mostra a seta já trocada. O
  terceiro par de uma posição, quando não há página livre, entra como
  movimento comum. `TurtleSide.select_clip` perdeu o caso especial das costas:
  `HM200`/`HM201` são um par como os outros.
- **Encadear (05/12/2026):** um comando dado até 20 quadros antes do fim de
  uma transição começa no quadro em que o original libera o lutador (`0xf4`),
  sem passar pelo idle. Vale também ao sair de uma finalização. Detalhes em
  [grappling.md](grappling.md), "Árvore de decisão e janela de encadeamento".
- RS ↑ é o movimento principal da posição (o curado) quando ele não tem par
  de lado; as outras direções seguem a ordem fixa → ← ↓. L1 + RS é a segunda página, só onde a posição tem
  mais de quatro movimentos. Desde 05/12/2026 (Fase 1 de
  `docs/proxima_sessao.md`) várias posições de chão usam: um movimento que
  termina do outro lado (`side_rel`) não é mais fundido com o do mesmo
  destino, e a raspagem que chega por cima onde ○ chega por baixo (`HK224`,
  `HQ225`, `HR222`, `HW222`…) não é mais escondida pelo ○. A mesma regra vale
  para as quedas: L1 + L2 + RS é a segunda página de L2 + RS (hoje nenhuma
  posição tem mais de quatro quedas).
- R2 toca o bloqueio pareado do original (`_01`) e volta à posição. R2 com o
  RS inclinado, cedo, toca a reversão (`_02`): quem defendia termina a
  transição (05/12/2026, `TransitionDefense`).
- Em pé e separados, o RS sozinho não faz nada; só L2 + RS ↑ dispara a queda.
- ✕ sozinho e □ sozinho no chão não fazem mais nada. R1 + RS e L3 saíram do
  jogo; L1 + L2 + RS só existe como segunda página das quedas.
- As 8 direções do original viraram 4 (escolha de protótipo: as diagonais eram a
  maior fonte de golpe errado). Dois comandos que levam ao mesmo lugar ocupam
  uma direção só, e os comandos "acomodar" do original (mesma posição, mesmo
  papel) não aparecem.
- Referências: o original mapeia técnicas a direções do RS com camadas L1/L2
  ([comandos_originais.md](comandos_originais.md)); o EA UFC 5 mostra na tela o
  destino de cada direção; o NBA 2K mantém um gesto por intenção.

### Sem prompts na tela (04/12/2026)

As três linhas de comandos no canto inferior esquerdo (`MovePromptHud`,
03/12) foram removidas a pedido do operador. A lista de comandos da posição
fica só em **OPTIONS → Moves**.

### Andar no clinch (refeito em 04/12/2026)

LS, relativo à câmera, toca um dos passos em dupla do original
(`ClinchWalk`, `motion_extra/clinch_walk.res`, preset `clinch_walk`, 96 clips).
A primeira versão arrastava a dupla com o clip de pegada parado e os pés
deslizavam.

- Observado (medido no rig, nas seis famílias `CA` `CB` `CD` `CE` `CG` `CH`):
  `x020` o lutador da trilha A anda para a frente levando o outro (em `CB`,
  1,42 m em 74 quadros), `x022` recua, `x021` / `x023` gira para a esquerda /
  direita em volta do outro; `x030`–`x033` são os mesmos quatro conduzidos pela
  trilha B. Todos começam e terminam na pose da pegada, por isso encadeiam
  enquanto o LS fica inclinado (salto de pélvis máximo 0,031 m/quadro em três
  passos seguidos).
- Inferido: que estes são os clips que o original toca para o LS no clinch
  (nenhum caminho de código foi rastreado).
- O passo não começa se não houver 1,5 m de tatame à frente. RS e L2 + RS
  funcionam no meio do passo.

### Meia-lua de distância (04/12/2026)

Em pé e separados, uma meia-lua fina no tatame, sob os pés do **seu** lutador e
aberta para o adversário, com três segmentos: esquerda = pegada de clinch,
meio = double leg, direita = kani basami. Vermelho fora de alcance, âmbar fraco
dentro do alcance, verde na distância ideal (`RangeArc`). Sem texto e sem
ícones. É a terceira versão: o painel RANGE e depois as barrinhas com ícones
sob o adversário foram recusados; a referência é o anel de pés do NBA 2K.

A medida vale no jogo: entrada da distância ideal dá 4 quadros a menos para o
adversário defender; esticada ou colada, 3 a mais (`StandingRange`, protótipo).

### Double leg (terceira versão, 04/12/2026)

L2 + RS ↑, de 0,95 m a 1,8 m (ideal 1,47–1,8 m). Três clips do original na
mesma transição: `40000_00` (tiro solo, até o quadro 28), `FC000_00` (pernas
agarradas, mãos a 0,14–0,17 m dos joelhos, Red em pé sendo empurrado para trás,
81 quadros) e `FC010_00` (a finalização da queda, 84 quadros), terminando por
cima na guarda fechada (`HB000_02`, erro 0,06 m).

- Observado: a família `FC` está em `move.mpc` e em `sys/acno` 11000–11021, mas
  não no `wdat`, por isso o catálogo não a listava. `0x82e47318` enfileira
  `FC010` depois do teste de acerto do tiro; `0x82c8ad30` tabula os desfechos
  `FC010`–`013`, `FC030/031`, `FC300/301`. O último quadro de `FC000` é o
  primeiro de `FC010`. No solo, a pélvis está a 0,58 m no quadro 28 e `FC000`
  começa a 0,55 m.
- Inferido: que o original toca `FC000` antes de `FC010` no tatame aberto.
- Histórico: `61200` (até 03/12) é o levantamento da grade, braços na cintura.
  `FC300` sozinho com emenda no quadro 24 (03/12) derrubava Red em 16 quadros
  com a dupla voando 1,7 m ("parece que estamos nos jogando"); salto de pélvis
  máximo 0,113 m/quadro, contra 0,079 agora.
- Lacuna: de perto (menos de 1,67 m) o atacante recua durante o tiro para
  chegar na distância do clip. Validar visualmente.

### Kani basami (04/12/2026)

A entrada em pé para o heel hook interno (`59000_10` → `59000_00`, L1 + △,
1,2–1,9 m) chamava-se Imanari roll. O operador: "claramente não é um imanari
roll, pode até mudar o nome para kanibasami". Só o nome mudou.

### Quedas de judô e do clinch (03/12/2026)

Clips decodificados e medidos no rig; os nomes vêm da cinemática, não dos dados
do jogo. Todos estão em `motion_extra/standing_throws.res`
(`python3 -m tools.export_paired_motion_library standing_throws`, 21 pares).

| Posição | Comando | Clip | O que os corpos fazem |
| --- | --- | --- | --- |
| Over-under | L2 + RS ↑ | `12112_00` | Arremesso de quadril (o-goshi): pélvis de Red sobe a 1,06 m, pés no ar por 13 quadros. Controle lateral. |
| Over-under | L2 + RS → | `12110_00` | Gancho por dentro (ouchi gari): Red afunda no lugar. Meia-guarda por cima. |
| Collar tie | L2 + RS ↑ | `11601_00` | Queda do collar tie (já existia). Controle lateral. |
| Collar tie | L2 + RS → | `10601_00` | Ceifada por fora (osoto gari). Controle lateral. |
| Costas em pé | L2 + RS ↑ | `13102_00` | Valley drop (tani otoshi): o atacante senta e Red cai por cima dele. Controle lateral. |
| Costas em pé | L2 + RS → | `CH502_00` | Arrasta para a tartaruga (já existia). |

Exportados e ainda sem rota: `12103` (quadril rápido), `12111` (sacrifício),
`13100`/`13101` (suplex e levantada), `11700`/`11701` (quem arremessa é a
trilha B), `FD002` (duck-under de pé para as costas), `FC030`.

**Snapdown: não existe no original.** Todo clip em pé que termina no front
headlock começa com o de baixo já dando o tiro (`MC101`: Red de joelhos no
quadro 0, viaja 1,16 m). Por isso a rota "Snapdown" saiu do collar tie e do
clinch duplo, e a aula também. O front headlock continua vindo do sprawl (R2).

### Crucifixo fora do jogo

Do crucifixo não há ataque nem evolução por cima, só as fugas de quem está por
baixo. Nenhuma rota leva mais para lá (`OriginalRoutes.REMOVED_STATES`). A
montada em S (`GROUND_SALLAVERYCLINCH`) fica: tem armlock e americana.

## Disputa de finalização

O jogador controla sempre o arco azul. No ataque, use a inclinação total do RS
para alcançar o arco vermelho e diminua a inclinação para ficar centrado nele.
Na defesa, afaste o arco azul do vermelho. Com o RS todo inclinado o arco corre;
com toque leve ele se ajusta. O atributo de finalização e a estamina dão uma
pequena ajuda de mira. Abaixo da barra, **SPEED**, **POWER** e **EFFORT** mostram
o que atributos, estamina e traits estão fazendo naquela disputa (verde ajuda,
vermelho atrapalha). Detalhes: [finalizacoes.md](finalizacoes.md#perfil-da-disputa-03122026).

## Learn to Play

Abra **Learn to Play** no menu principal. O cartão no canto superior direito
mostra a aula, um comando por linha e o estado atual. Não há relógio, juiz nem
cerimônia, por isso o modo abre mais rápido que uma luta.

| Direcional | Função |
| --- | --- |
| ◀ / ▶ | Aula anterior / próxima |
| ▲ | Repetir a aula |
| ▼ | Navegador de aulas por categoria (◀ ▶ categoria, ▲▼ aula, ✕ começa, ○ fecha) |

A lista de aulas (▼) não pausa mais o jogo (04/12/2026).

As aulas concluídas ficam salvas em `user://learn_to_play.cfg` (chave
`done_v2`; o progresso da lista antiga não é lido).

Cada aula começa com um corte: tela preta com o nome da aula, os dois já na
posição, no centro da arena (`PracticeDrills.stage`).

A lista foi refeita em 03/12/2026 para ensinar conceitos, não cada técnica
(operador: "o intuito não é o cara ficar preso e sim ensinar conceitos"): 27
aulas em quatro blocos, com fugas, raspagens e inversões por baixo. As aulas
estão em `PracticeLessons.TABLE`; cada passo cita uma rota, e o cartão pergunta
o comando ao `ControlScheme`, então o texto não pode divergir do botão. A
tabela abaixo foi gerada dessa mesma fonte.

| # | Bloco | Aula | Começa em | Comandos |
| --- | --- | --- | --- | --- |
| 1 | Em pé | Footwork | Em pé | LS |
| 2 | Em pé | Take a grip | Em pé | LS, □ ou △ |
| 3 | Em pé | Double leg | Em pé, a 2,4 m | LS, L2 + RS ↑ |
| 4 | Em pé | Sprawl | Em pé | R2 quando Red atira |
| 5 | Em pé | Walk and break the clinch | Collar tie | LS, ○ |
| 6 | Em pé | Collar tie takedown | Collar tie | L2 + RS ↑ ou L2 + RS → |
| 7 | Em pé | Judo throws | Over-under | L2 + RS ↑ ou L2 + RS → |
| 8 | Em pé | Take the back standing | Dois underhooks | RS ←, depois L2 + RS → |
| 9 | Em pé | Pull guard | Collar tie | RS ↓ |
| 10 | Por cima | Open and pass the guard | Guarda fechada | RS →, depois RS ↑ |
| 11 | Por cima | Pass the half guard | Meia-guarda | RS → |
| 12 | Por cima | Side control to mount | Controle lateral | RS ↑ |
| 13 | Por cima | Mount to the back | Montada | RS ↑ |
| 14 | Por cima | Take the back from the turtle | Sobre a tartaruga | RS ↑ |
| 15 | Por baixo | Sweep from the guard | Guarda fechada | RS → |
| 16 | Por baixo | Sweep from half guard | Meia-guarda | RS ← |
| 17 | Por baixo | Escape side control | Controle lateral | RS → |
| 18 | Por baixo | Escape the mount | Montada | RS ← |
| 19 | Por baixo | Reverse from the turtle | Tartaruga | RS → (inverte) ou RS ↑ (repõe a guarda) |
| 20 | Por baixo | Escape the back | Costas tomadas | RS → |
| 21 | Finalizações | Finish a submission | Controle lateral | L1 + ✕, RS |
| 22 | Finalizações | Choose a submission | Montada | L1 + ✕ ou L1 + △ |
| 23 | Finalizações | Chain two submissions | Guarda fechada, por baixo | L1 + ✕, depois L1 + □ |
| 24 | Finalizações | Flying armbar | Collar tie | L1 + ✕, RS |
| 25 | Finalizações | Kani basami | Em pé, a 1,5 m | LS, L1 + △ |
| 26 | Finalizações | Escape a submission | Kimura encaixada por Red | RS |
| 27 | — | Free practice | Em pé | OPTIONS → Moves |

### Aulas e HUD refeitos (05/12/2026)

Pedido do operador: "adapt all in the tutorials, and remake the tutorial hud by
categorizing the moves, put in sub menus… now looks a html list".

- **Categorias:** seis blocos, cada um uma aba: Em pé, Por cima, Por baixo,
  **Defesa** (novo), Finalizações e Treino livre.
  - O Sprawl e o Escape de uma finalização foram para Defesa.
  - O ◀ ▶ do cartão segue a ordem das categorias (`PracticeLessons.order()`).
  - As aulas novas entram no fim da tabela, então o progresso salvo (`done_v2`)
    continua valendo.
- **Aulas novas** (agora são 32):

  | Bloco | Aula | Começa em | Comandos |
  | --- | --- | --- | --- |
  | Defesa | Block a pass | Controle lateral, por baixo (Red tenta montar) | R2 |
  | Defesa | Reverse a move | Controle lateral, por baixo | R2 + RS, cedo; termina por cima |
  | Por baixo | Stand back up | Guarda aberta, por baixo | ○ |
  | Finalizações | Leg locks | Meia-guarda, por cima | L1 + △, L1 + □, L1 + L2 + ✕ (segunda página) |
  | Finalizações | Front headlock chokes | Sprawl, por cima | L1 + ○, L1 + ✕, L1 + △, L1 + □ |

  As aulas de R2 usam a mesma rotina: Red ataca da posição inicial a cada 2 s
  (campo `red_slot` da tabela).
- **Textos novos em aulas existentes:**
  - Double leg: onde a queda termina (limpa → 100 kg, disputada → meia-guarda).
  - Escape de uma finalização: vencer a disputa leva à sua própria posição.
- **HUD** (`HudRows`, `PracticeMenu`, `MovesSheet`), no lugar das listas de texto:
  - **Cartão:**
    - etiqueta da categoria, posição na categoria e total feito;
    - cada comando como "chip" com os glifos do DualSense ao lado do texto;
    - alternativas sob um "OU";
    - rodapé com glifos.
  - **Navegador (▼):**
    - uma categoria por vez (◀ ▶), com pontos de posição e progresso "2/4 ✓";
    - linhas com ✓, nome e onde a aula começa;
    - a linha sob o D-pad em ciano (`UiFocus`).
  - **Moves (pausa):**
    - posição no topo;
    - abas Posições / Quedas / Finalizações / Defesa, cada uma com a contagem
      (◀ ▶ troca);
    - comandos em chips;
    - R2 e R2 + RS ficam na aba Defesa.
- Textos traduzidos em `pt_BR.po`. Capturas no Windows conferidas (cartão,
  navegador, Moves, em inglês e português); **falta a validação do operador**.

Saíram: norte-sul, quebra de postura, queda pelo underhook, body lock, e o
snapdown (não existe no original). As três aulas que iam para a posição errada
(tartaruga → crucifixo, controle lateral → montada em S, montada → controle
lateral) têm regressão que joga a aula pelo analógico.

O relato "a aula de snapdown começa no armlock voador" não se reproduziu em
modo headless (troca de aula no meio do salto, depois do tapout e com a
finalização travada: sempre sai limpa). A aula deixou de existir; se o problema
voltar em outra aula, anotar qual e o que foi apertado antes.

## Menus, criação e carreira

Use o direcional para navegar, ✕ para selecionar e ○ para voltar. OPTIONS pausa
a luta e permite reiniciar ou voltar ao menu principal. Na carreira, L1 e R1
trocam de aba; no calendário, L2 e R2 mudam o mês. Os comandos contextuais
aparecem no rodapé. Na criação, ▲ e ▼ selecionam a linha, ◀ e ▶ ajustam o valor,
LS edita o corpo no painel de medidas e RS gira a prévia. □ abre a edição de
nome. No teclado de criação do atleta, navegue até a letra e confirme; □ apaga,
△ insere espaço e os botões superiores alternam o campo.

## Referências de design

O UFC 5 oferece uma camada assistida em que se escolhe o objetivo e uma camada
direcional para selecionar transições. Open Mat aplica essa distinção com
atalhos frontais e rotas no RS.
[Guia de transições da EA](https://www.ea.com/games/ufc/ufc-5/game-objects/tips-and-tricks-hub/game-object/how-to-transition)

As lições curtas seguidas de treino livre tomam como referência o Training
Centre e a Practice Arena do EA Sports FC.
[Modos de treino do EA Sports FC](https://www.ea.com/sports/news/which-fc27-mode-is-right-for-you)

O Learn 2K do NBA 2K25 dá acesso aos exercícios pelo menu principal. Essa é
também a entrada do tutorial no Open Mat. O equilíbrio entre velocidade e ajuste
do cursor de finalização segue a ideia do medidor de arremesso, em que os
atributos alargam a margem de acerto.
[Guia de modos do NBA 2K25](https://support.nba2k.com/hc/en-us/articles/41845263989011-NBA-2K25-Game-Mode-Breakdown)

## Queda: double leg

A double leg antiga (`MD100`) começava com o defensor já quase no chão (quadril
a cerca de 16 cm no primeiro quadro). Parecia que Red puxava guarda sem pegada e
o jogador passava a guarda. A rota agora usa o clip original `61200` do
catálogo de double leg, em que os dois começam em pé, e termina por cima na
guarda fechada (`GROUND_OPENGUARDCLINCH`). No original, esse clip pertence ao
estado `CLINCH_DOUBLELEG_CAGE`. No tatame, a validação visual cabe ao operador.

## Idioma e unidades de medida

No menu principal, abra **Options** e selecione **Português (Brasil)** com
✕ ou com o direcional horizontal. A seleção ativa centímetros e quilos.
Use **Unidades de medida** para escolher outro sistema. As preferências
ficam salvas em `user://options.cfg`.
