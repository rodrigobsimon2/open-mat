# Modo carreira (29/11/2026)

Fontes: especificações do operador em `Downloads/specs`
(`especifica_o_do_modo_carreira_v1_5.md`, `ux_e_fluxo_de_telas_modo_carreira.md`,
`composi_o_de_telas_e_ui_modo_carreira.md`, mockup
`open_mat_career_mode_ui_mockup.html`) e o checklist de logos.

## Fluxo

`MAIN MENU → CAREER MODE → (CONTINUE | NEW CAREER → CREATE A FIGHTER se não
houver lutador → FIGHTER BUILD → ORIGIN GYM SELECT) → CAREER HUB`. Dia de evento:
`△ FIGHT DAY → TOURNAMENT BRACKET → LOADING → GrapplingArena → ✕ CONTINUE →
POST-FIGHT SUMMARY (+ PUSH PRESS BJJ no fim do evento) → próxima luta ou HUB`.

Só controle: D-pad/LS navegam, L1/R1 mudam de aba,
L2/R2 mudam o mês, ✕ confirma, ○ volta, □ avança a semana / dia de luta, △ abre o Office, OPTIONS salva e volta ao menu. Nenhum atalho de teclado.

## Patrocínios, resultados e atividades do camp

Em **Office → Sponsors & Partnerships** aparecem só os contratos do lutador
(operador, 01/12/2026: "mostre somente os sponsors que o usuário tem"): tier,
pagamento e bônus, ligações do mês atendidas/perdidas, meses restantes,
strikes e a exclusividade, com as marcas rivais que ela impede. As propostas
chegam na caixa de entrada do Office. Regras em `career_sponsorship.gd`.

**Conflitos por nicho** (operador: "tem de haver conflitos com os sponsors ...
quais são do mesmo nicho"). Cada marca exige exclusividade no nicho dela, e
duas marcas do mesmo nicho nunca assinam juntas:

| Nicho | Marcas |
| --- | --- |
| KIT (o que se veste no tatame) | Shoyoroll, Kingz, Tatami, Albino & Preto, Venum, Hayabusa, Adidas, Reebok, StreetX, Braus |
| BEVERAGE | Monster, Red Bull, Gatorade, Jocko Fuel |
| SUPPLEMENTS | Growth Supplements, Compounding Pharmacy, Jocko Fuel |
| MATS | Fuji Mats |
| EYEWEAR | Oakley |
| FOOD | Local Açaí Bar |
| GROOMING | Corner Barbershop |

Jocko Fuel vende bebida e suplemento e conflita com os dois nichos. Uma
proposta de tier superior substitui a marca rival (a tela da proposta avisa
"CONFLICT: SIGNING ENDS YOUR … DEAL"); de tier igual ou menor, a marca nem
oferece. No máximo 4 contratos ao mesmo tempo. Os três slots antigos (GEAR,
SUPPLEMENT, LOCAL) saíram; saves antigos passam a indexar os contratos pela
marca.

| Tier | Paga | Ligações por mês | Prazo |
| --- | --- | --- | --- |
| 1 · Permuta local | perk: −25% custo de vida (Açaí), −10 fadiga (Farmácia), +40 hype (Barbearia) | 1: post | 6 meses |
| 2 · Marca regional | mensalidade, $150/vitória, $300/pódio, meta única | 2: post, evento | 6 meses |
| 3 · Marca global | mensalidade, $500/vitória, $1.000/pódio, +60 hype/mês, meta única | 3: post, aparição, evento | 12 meses |

Os compromissos chegam como **ligação da marca** na caixa de entrada, em
semanas sorteadas por marca e mês (operador, 01/12/2026: "tem que ser numa
semana aleatória e o sponsor que faz o call"; antes eram contadores mensais
de Content Day e eventos, e ele perdia contratos mesmo cumprindo). A ativação
de evento vem na semana do evento em que o lutador está inscrito; sem evento
no mês, vira aparição. ✕ ACEITAR cumpre na hora: post −10 energia, +3 fadiga,
+40 hype; aparição −15 energia, +6 fadiga, +$150, +50 hype; evento −5 energia,
+60 hype. □ RECUSAR ou deixar vencer (2 semanas) é ligação perdida: strike.
No fechamento do mês, contrato com ligação perdida paga metade (aparece no
relatório do mês); mês limpo tira um strike; dois strikes encerram o acordo
com −150 de hype. Saves anteriores perdem os strikes dados pelo sistema
antigo. No fim do prazo o slot abre e um acordo sem strikes volta como
proposta de renovação. A meta do acordo conta vitórias, finalizações
vitoriosas ou pódios desde a assinatura e paga uma mensalidade extra, uma vez.
Ofertas de tier superior podem substituir uma marca na mesma categoria; a
proposta lista tier, pagamento, bônus, ligações e prazo.

Em **Training → Drill Focus** o ✕ adiciona +1 pendente (ciano), □ remove um
ponto pendente da coluna, △ confirma e salva, ○ sai devolvendo o que não foi
confirmado.
O valor oferecido já inclui a redução por Creonte e vale pelo acordo assinado.
O painel também mostra o número de instrucionais e os royalties do BJJ Fanatics.

**Office → Career Results** mostra o cartel e as lutas oficiais mais recentes
primeiro, com adversário, método, evento, colocação quando houver, SP e ganhos.
Saves anteriores preservam o cartel e passam a registrar os detalhes a partir da próxima luta.

Em **Training → Weekly Camp**, escolha o bloco com ✕, navegue pelas atividades e
confirme com ✕ ou cancele com ○. O treino com pesos custa 20 de energia, soma
14 de fadiga e rende 1 SP. Cada atividade paga no máximo o SP de participação
em uma luta. Para aula particular e seminário, os requisitos são cumulativos:

| Trabalho | Hype | Overall | Vitórias | Título exigido |
| --- | ---: | ---: | ---: | --- |
| Aula particular | 1.500 | 75 | 8 | — |
| Arbitrar Open regional (fim de semana) | — | 62 | — | — |
| Seminário | 4.000 | 79 | 24 | 1 Grand Slam IBJJF |

Ouros de temporadas anteriores contam.

A arbitragem paga $40 por Open regional e ocupa o bloco do fim de semana.

## STORE: equipamento comprado com $ (02/12/2026)

Pedido do operador: os kits de rash guard e short saem do Create a Fighter e
passam a ser vendidos na aba STORE da carreira (6ª aba, depois de RANKING).
No CAF fica só a cor lisa.

- Cabeçalho "PRO SHOP" sobre a foto da loja (`assets/career/backgrounds/fight-shop.jpg`).
  À direita ficam os contratos do atleta com marcas da loja (até 3), com o
  nível e o desconto de cada um.
- Filtros com ✕: BRAND (todas → cada marca) e TYPE (todos → RASH GUARD → SHORTS).
  Grade de 5x2 cards com L2/R2 para mudar de página.
- O card de um item mostra a foto, o tipo, o nome, a marca e o preço. Com
  desconto aparece também "WAS $x".
  - ✕ num item que o atleta não tem abre o card de compra: ✕ BUY & WEAR, □ BUY, ○ BACK.
  - ✕ num item que ele já tem veste o kit ou tira (volta à cor lisa).
- Desconto pelo nível do contrato com a marca (`CareerSponsorship.level`):

| Nível | Desconto | Como chega |
| --- | ---: | --- |
| LVL 1 | -25% | Ao assinar |
| LVL 2 | -50% | 3 meses limpos seguidos (sem chamada perdida) |
| LVL 3 | grátis | Mais 3 meses limpos |

  - Uma chamada perdida zera a contagem, mas o atleta não perde nível.
  - A renovação mantém o nível.
  - O nível aparece em PARTNERS ("DEAL LVL n · STORE: …").
- O que o atleta comprou fica com ele mesmo depois que o contrato acaba
  (`CareerState.gear_owned`).
  - Ao começar ou continuar uma carreira, o lutador tira os kits que não comprou.
- Marcas: vêm dos dados, não de uma lista no código.
  - Toda marca citada em `"brand"` nos manifests de kits entra na loja.
  - Patrocinadores com `"store": true` entram antes de ter kit; no filtro
    aparecem como "COMING SOON". Kingz, Albino & Preto, Tatami Fightwear,
    Braus (vestuário oficial do ADCC) e StreetX têm itens à venda.
  - A remoção da LVL XBLACK aposenta os acordos e convites da marca em
    carreiras salvas. A arena IBJJF usa a faixa da StreetX nesse lugar.
- Kit novo: veja o passo 6 da skill `kit-adaptation`. Ele precisa de
  `"brand"`, `"price"` e da foto em `assets/caf/shop/`.

## Código

| Camada | Arquivos (`godot/career/`) |
| --- | --- |
| Dados fixos | `career_catalog.gd` (12 academias, 11 ações, 21 patrocinadores, veículos, streamings) |
| Estado salvo | `career_state.gd` → `user://open_mat/career_save.json` |
| Regras | `career_week.gd` (semana, mês, fadiga, teto de estamina), `career_loyalty.gd` (Creonte), `career_calendar.gd`, `career_tournament.gd`, `career_results.gd`, `career_media.gd`, `ibjjf_ranking.gd`, `career_sponsorship.gd`, `career_store.gd` (STORE) |
| Sessão entre cenas | `career_session.gd` (`CareerSession.current`) |
| Telas (`ui/`) | `career_hub.gd` (moldura), `career_header.gd`, abas `career_*_tab.gd`, modais `career_*_modal.gd`, `career_fight_day_view.gd`, `career_bracket_view.gd`, `career_loading.gd`, `career_entry.gd`, `career_bout_exit.gd` (na arena) |

Nome, notas, pontos de habilidade e cartel continuam no `CafProfile`: GYM &
SKILLS gasta os mesmos pontos do Create a Fighter, e a arena já os credita
(1 por luta + 2 vitória + 1 finalização; ver "Progressão mais lenta" abaixo).

## Implementado conforme a especificação

- Data, caixa ($600), energia semanal, fadiga acumulada, hype; 3 blocos por
  semana com prévia-fantasma nas barras antes de confirmar.
- Fechamento do mês: custo fixo + mensalidade (zerada dando aula, que trava o
  slot 1), patrocínios e royalties; saldo negativo vira dívida e bloqueia
  inscrições; a fadiga passa para o mês seguinte, com piso de 1 e lesão ao atingir 100; mês 12 paga o
  ranking IBJJF.
- Fadiga no teto de estamina da luta: 50–79 −10%, 80+ −25%; viagem econômica
  −15%; desgaste por luta no mesmo dia (`StaminaPool.start_at_ceiling`).
- Calendário: Open IBJJF e Open UFC BJJ todo mês; Grand Slams nos meses 2, 5,
  9 e 12; ADCC Trials nos anos ímpares (3, 6, 9, 11) e Worlds no mês 8 dos
  pares; Fight Nights do UFC BJJ nos meses pares, só por convite ou contrato.
- Contrato UFC BJJ (exclusivo: bloqueia IBJJF, ADCC e UFC BJJ Opens; reserva automaticamente o próximo Fight Night).
- Academias, lealdade verbal e selo Creonte (gatilhos, punições, limpeza).
- Mídia: entrevista Push Press BJJ (humilde × callout), podcasts, capa da
  GracieMag, Joe Rogan, instrucionais BJJ Fanatics, posts dos portais.
- Logos do operador em `godot/assets/career/{gyms,sponsors,media}` com os
  nomes do checklist; logos escuros ganham placa clara.

## Escolhas de protótipo

- Valores sem número na especificação: custo de vida $850, prêmio de ouro nos Opens
  UFC BJJ ($600), bônus de patrocinador por vitória, hype por
  resultado, lesão ao atingir fadiga 100, cachê do seminário (800 + hype/4).
- Podcast respondido custa 10 de energia e 5 de fadiga em vez de 1 bloco.
- Adversários e rivais do ranking são fictícios; o chaveamento é semeado pelo
  id do evento e as outras lutas são decididas pelo overall.
- Eventos com regra ainda não implementada aparecem no calendário como
  `RULESET IN DEVELOPMENT`.
- Ícones, escudo da academia de bairro, Tier 1 e medalhas desenhados em código
  (`CareerBadge`), já que o checklist ainda não tem esses arquivos.
- Sair pela pausa no meio de uma luta da carreira não registra resultado; o
  evento continua inscrito.

Testes: `godot/tests/run_career_tests.gd`.

## Acabamento das telas (29/11/2026, pedido do operador)

"Ajuste menus, enquadramentos, fontes" e "ajuste também badges e logos geradas
genericamente dentro do game".

- **Ícones (`godot/assets/career/icons`, 27 SVG):** desenhos originais gerados
  por `tools/build_career_icons.py` com os nomes do checklist: ações da semana,
  medalhas, selo Creonte, cadeado, cartão amarelo, hidratação, alertas (oferta,
  convite, contrato, dinheiro), brasão da academia de bairro e os três
  patrocinadores locais. `CareerIcons` rasteriza cada um no tamanho em que
  aparece; `CareerBadge` só desenha o quadrado com letras quando não há arquivo.
- **Fontes:** `CareerStyle.readable` sobe os textos pequenos em 14% com piso
  de 18 px; títulos de 24 px para cima não mudam.
- **HUB:** bloco `SEASON` no cartão do lutador (posição e pontos no ranking
  IBJJF, vitórias, pódios, patrocinadores), totais da semana planejada sob os
  três blocos e alertas com ícone no lugar de `[!]`.
- **CALENDAR:** os eventos ocupam a linha inteira da semana (logo, cidade,
  estrelas, status, transmissão); semana vazia aparece como tal.
- **BUSINESS:** previsão do fechamento do mês linha a linha
  (`CareerWeek.month_forecast`).
- **GYM & SKILLS:** o banner encolheu para as 13 notas caberem no painel.
- **Trilha:** nas telas da carreira o cartão `NOW PLAYING` vira uma linha no
  fim da barra de recursos (cobria os comandos do rodapé).
- **EVENTS SHOWCASE:** cartões com a etiqueta presa embaixo e, no painel, uma
  imagem da arena tirada do próprio jogo (`assets/presentation/venues`).

**Lacunas:** troféu e cinturão desenhados mas ainda sem tela que os use; as
telas de luta do dia, resumo e balanço só ganharam as fontes e os ícones;
navegação com o DualSense continua sem validação do operador.

## Segunda passada (29/11/2026, pedido do operador)

- **Sem ADCC e ONE por enquanto:** `CareerCalendar.ENABLED_ORGS` filtra o
  calendário (os construtores dos eventos ficaram no código), a aba BUSINESS
  mostra só IBJJF e UFC BJJ, a única oferta de contrato é a do UFC BJJ e o
  cabeçalho diz `SEASON 2026`.
- **Banners da IBJJF do operador** (`assets/career/events`, reduzidos de
  `Downloads/logos/logo_out/ibjjf_banners`): cada evento IBJJF usa o seu
  (Open, Europeu, Brasileiro, Pan, Mundial) no calendário, no inspetor, no HUB,
  na chave, no carregamento e no resumo (`CareerCalendar.art_path`,
  `CareerStyle.event_mark`); a arena recebe o nome e o cartaz do evento da
  carreira (`GrapplingArena.event_title` / `event_art`).
- **Dia de luta:** chave com caixas e letras maiores e ligações entre as
  rodadas; faixa do evento (banner, cidade, transmissão, regras) acima do
  adversário; resumo com banner, resultado, divisão e blocos de ganhos;
  carregamento com o banner; balanço do mês com valores maiores.
- **Divisões:** nas telas da IBJJF a divisão é a da federação
  (`CafProfile.ibjjf_weight_class`, limites escritos de memória, não conferidos
  no livro atual).
- **EVENTS SHOWCASE:** só dois eventos, UFC BJJ Fight Night e IBJJF Rio No-Gi
  Open.

## Create a Fighter (29/11/2026)

- **Categorias:** de cinco para nove (Bantamweight 135 a Super Heavyweight
  300 lbs); o piso continua nos 135 lbs do registro original.
- **Sobrenome e apelido:** o teclado na tela já trocava de campo com L1 / R1,
  mas nada na tela indicava isso. Agora ele mostra os três campos com o ativo
  marcado, tem a tecla `NEXT FIELD` e o painel avisa `□ EDIT NAMES`. Não
  reproduzi uma falha de L1 / R1 no controle: se o operador apertava e não
  trocava, isso continua sem explicação.

## UI e UX v2 — FIFA 20/21 style (29/11/2026, madrugada)

Specs do operador: `composi_o_de_telas_ui_e_assets_modo_carreira_v2_fifa_style.md`,
`ux_e_fluxo_de_telas_modo_carreira_v2_fifa_style.md` e o protótipo
`open_mat_career_fifa_ui_v2` (renderizado em 1920×1080 para comparar).

| Peça | Arquivo |
| --- | --- |
| Tokens (cantos retos, gap 8 px, ciano só no foco — ver ajustes de 30/11, paleta), fontes Barlow Condensed + Inter (SIL OFL, `assets/career/fonts`), tiles com foto enquadrada como `object-position` e degradês | `career/ui/career_fifa.gd` |
| Placa do atleta e de recursos com corte diagonal (só caixa, ENERGY, HYPE), 5 abas contíguas com selo de não lidos no OFFICE | `career_header.gd` |
| CENTRAL · TRAINING · CALENDAR · OFFICE · RANKING | `career_central_tab.gd`, `career_training_tab.gd`, `career_calendar_tab.gd`, `career_office_tab.gd`, `career_ranking_tab.gd` |
| Todas as 13 notas (DRILL FOCUS ✕) | `career_ratings_modal.gd` |
| Dar aulas na academia (antes na aba GYM & SKILLS) | `career_gym_modal.gd` |
| Modais v2 (cantos retos, linha superior branca, faixa de foto opcional: aeroporto na viagem, celular nos convites e no relatório mensal) | `career_modal.gd`, `career_travel_modal.gd`, `career_decision_modal.gd`, `career_month_report.gd`, `career_creonte_modal.gd` |
| Dia de luta v2 (ginásio ao fundo da chave redesenhada em azul royal com borda ciano; árbitro erguendo o braço atrás do resumo pós-luta) | `career_fight_day_view.gd`, `career_bracket_view.gd` |
| Entrada da carreira e carregamento v2 (academia vazia atrás do menu, turma alinhada na escolha da academia de origem; encarada no carregamento com placas diagonais e barra ciano) | `career_entry.gd`, `career_loading.gd` |

**Controles (UX §1):** L1/R1 abas, ✕ seleciona, ○ volta à CENTRAL / fecha
modal, □ ADVANCE WEEK / FIGHT DAY (nos modais, a segunda resposta), △ OFFICE,
L2/R2 mês no calendário, OPTIONS salva e volta ao menu.

**Mudanças de comportamento:**
- WEEKLY CAMP: ✕ no bloco abre a lista de atividades com requisitos e prévia; a projeção da semana fica no rodapé do tile.
- CALENDAR: grade 7×4; o evento da semana n fica no sábado dessa semana (o
  jogo avança de semana em semana), domingo é descanso. ✕ registra ou cancela
  (`CareerSession.unregister`: devolve taxa e viagem até a semana anterior).
- OFFICE: cada post tem a própria marca `read`; ✕ marca como lido e atualiza
  o contador (selo e NOTIFICATIONS = posts não lidos + convites).
- RANKING: no lugar de *Division Rival* e *UFC BJJ Champion* (pediriam
  atletas reais), SEASON AWARDS (posição, distância ao próximo e ao pódio,
  prêmio se a temporada fechasse agora) e SEASON RESULTS.
- Fora da carreira (operador): ADCC, ONE e os Opens do UFC BJJ. O UFC BJJ
  fica com as Fight Nights por convite; os construtores ficam no código.
- Removidas as abas antigas HUB, GYM & SKILLS, BUSINESS e MATFEED e os
  modais de ação e de ranking.

**Assets:** `assets/career/backgrounds` (18 fotos do operador: 11 para as cinco
abas + 7 para entrada, academia de origem, chave do torneio, carregamento,
resumo pós-luta e modais; os `.avif` convertidos para JPG; o fundo desfocado,
dessaturado, escurecido e com vinheta já na imagem). As fotos de
`joao-miyao-nogi`, `mikey-ufc-bjj` e a do pódio em retrato não entraram.

**Preservado:** `CareerStyle` permanece intacto para o `EventShowcase` do menu
principal, enquanto a carreira inteira usa os construtores v2 de `CareerFifa`.

## Ajustes de 30/11/2026 (`ajustes.txt` do operador)

| Pedido | Feito | Onde |
| --- | --- | --- |
| "Remova os banners do calendário (deixe só nas arenas)" | Células de evento e inspetor do CALENDAR, e o tile NEXT EVENT da CENTRAL, mostram o logo da organização (`CareerStyle.org_mark`). Os banners IBJJF ficam nas arenas; dia de luta e carregamento ainda usam `event_mark` | `career_calendar_tab.gd`, `career_central_tab.gd` |
| Contraste e lógica do foco ("não sei onde estou clicando") | Uma linguagem só em todos os menus (`UiFocus`): o item focado é ciano sólido com texto escuro (linhas e botões) ou moldura ciana de 6 px com véu (tiles e cards), e o autoload `FocusRing` desenha um contorno ciano e branco pulsante que desliza até o novo item, acima dos modais. O ciano saiu de tudo que fica em repouso: aba ativa (agora grafite), RUN CAMP e REGISTER (escuros; REGISTER nem recebe foco), borda das células de evento, tags, faixa de hoje, linha do jogador no ranking (dourada), borda dos modais. O menu principal, a pausa e o CAF trocaram o foco vermelho (a mesma cor dos títulos) pelo ciano | `arena/ui_focus.gd`, `arena/focus_ring.gd` (autoload em `project.godot`), `career_fifa.gd`, `career_header.gd`, `title_presentation.gd`, `pause_menu.gd`, `caf_menu_list.gd`, `career_style.gd` |
| Botões oficiais do PlayStation ou desenhados em Godot | **Decisão: glifos vetoriais próprios** no visual DualSense (botão grafite, aro claro, símbolo na cor do PlayStation; L1/R1/L2/R2, LS/RS/L3/R3, OPTIONS e D-pad com letras em traço, sem fonte). Os ícones oficiais da Sony têm licença restrita; os SVG gerados escalam sem perder nitidez. Todo prompt passa por `PadGlyphs` (rodapés, botões, tags, legendas dos tiles, modais, menu principal, CAF, pausa e lista de golpes, intro da luta, conselho do córner, teclado, cartão NOW PLAYING). START virou OPTIONS (o DualSense não tem START) e o "X" das dicas virou ✕ | `tools/build_pad_glyphs.py` → `assets/ui/pad/*.svg`, `arena/pad_glyphs.gd` |
| "Está muito fácil subir de overall" | Ver abaixo | `caf_profile.gd`, `career_catalog.gd`, `career_week.gd` |

**Progressão mais lenta.** Antes: ~6 SP por semana de treino, até 6 SP por
luta e 1 SP por ponto de nota abaixo de 70, ou seja, ~3 de overall por mês
(13 notas = 1 de overall). Agora:
- treino técnico, wrestling, sparring e pesos dão 1 SP por bloco, em qualquer
  academia (o bônus de academia saiu em 01/12/2026); a fração do camp
  overtrained sobra em `CareerState.sp_progress` (salvo) e vira ponto inteiro
  nas semanas seguintes;
- com fadiga mensal 75+ o camp rende metade (`OVERTRAINED_SP_SCALE`);
- luta: 1 + 2 vitória + 1 finalização (era 3/2/1);
- o preço de cada +1 soma a faixa da nota atual e o número de melhorias já
  compradas naquele atributo. A tela de treino mostra a nota, o teto do
  arquétipo e o preço da próxima compra. [Progressão do CAF](criar_lutador.md).

## Simulação da semana (30/11/2026)

Operador: "sempre que for avançar uma semana faça meio que uma simulação,
tá saindo só um tooltip na tela branco". `CareerWeekSim`
(`career/ui/career_week_sim.gd`): a semana é aplicada de uma vez
(`CareerSession.advance_week`) e a tela a reproduz em 3,5 s — os sete dias
acendem um a um (blocos SEG–TER, QUA–QUI, SEX–SÁB e o domingo de descanso),
cada bloco terminado entra no CAMP LOG com o que rendeu, e caixa, hype,
fadiga e skill points correm do valor antigo ao novo. No fim, WEEK COMPLETE
com a nova data, posts e convites novos, lesão e fechamento do mês. ✕ pula a
animação e depois continua; o relatório do mês abre em seguida quando a
semana fechou o mês. O aviso de texto do rodapé saiu.

## Camp antes das lutas, desgaste de competir e calendário cheio (30/11/2026)

Pedidos do operador: "se eu me inscrever em um open da ibjjf tem que ter
gasto, mesmo que ela seja na semana que eu estou no momento eu devo ser capaz
de realizar o camp, tá indo direto para as lutas"; "lutar um campeonato gasta
energia também ... na maioria das vezes o atleta tem que escolher qual vai
lutar, seja por desgaste físico, falta de dinheiro"; meses "com até 3 ou 4
... opens em diversos lugares, adcc".

- A academia ativa define as cidades de evento locais por região metropolitana. Para a Checkmat HQ (Signal Hill), Los Angeles e Anaheim são locais. Rio e San Diego exigem viagem. Uma troca de academia vale para novas inscrições.
- **Inscrição sempre mostra o gasto:** evento local também abre
  `CareerTravelModal` (cartão LOCAL EVENT, $0 de viagem, TOTAL WITH ENTRY), com
  a linha de desgaste e aviso de fadiga ≥ 50. Só cards de convite inscrevem
  direto.
- **Camp antes do FIGHT DAY:** na semana do evento, □ é RUN CAMP
  (`CareerSession.advance_action`). O camp roda sem mudar a data
  (`CareerWeek.run_camp`, `CareerState.camp_stamp`), a simulação abre como
  FIGHT CAMP e o CONTINUE vira FIGHT DAY. Depois da última luta, continuar no
  resumo abre a semana seguinte com um novo camp.
- **Desgaste (valores de protótipo em `CareerWeek`):** o evento tem um quarto espaço próprio
  além dos três blocos de atividades e gasta `EVENT_ENERGY` = 40 da semana; cada luta soma
  `BOUT_FATIGUE` = 10 de fadiga no mês (`CareerResults.apply_bout`), que já
  corta o teto de stamina em 50+/80+ e o SP em 75+. Os três blocos continuam planejáveis dentro da energia disponível.
- **Um evento por semana:** `register_block_reason` devolve "ANOTHER EVENT
  THAT WEEK"; o atleta escolhe. Também "CAMP ALREADY RUN" para o evento da
  semana depois que o camp rodou.
- **Calendário:** cada mês ganhou um segundo IBJJF Open em outra cidade
  (`CareerCalendar._second_open`, semana 4 nos meses ímpares e de Grand Slam,
  semana 1 nos outros): 3–5 eventos por mês, com choques como Open × ADCC
  Worlds (agosto) e Open × card do UFC BJJ (fevereiro, dezembro).
- **Gastar skill points:** `CareerRatingsModal` usa as mesmas colunas da
  montagem (`CafRatingColumns`), com verde para o que o treino comprou, ◀▶
  escolhe a coluna (moldura ciano), ✕ compra +1 pelo preço da barra; saíram o
  texto do trait e a lista de signature techniques.

## Traits, rivais de verdade e chave simulada (01/12/2026)

Especificação completa em [traits.md](traits.md); IA em
[ia_oponente.md](ia_oponente.md#ia-por-archetype-e-simulação-sem-janela-01122026).

- **TRAINING → TRAITS:** 27 traits.
  - O nível I custa SP (15 +5 por trait possuído; naturais 2/3) e exige nota
    65.
  - Os níveis II e III sobem fazendo a ação em luta oficial, com nota 72 / 80.
  - Vagas: 2 no início, +1 no primeiro pódio, no top 10 IBJJF e num pódio de
    Grand Slam (máximo 5).
- **Pós-luta:** "THIS BOUT · DONE / TRIED" com as ações por etiqueta,
  "TRAIT PROGRESS" e "NEW TRAIT SLOT".
- **Efeitos dos traits na carreira:**
  - TOURNAMENT GRINDER corta a fadiga por luta (10 → 7 no ouro);
  - CROWD FAVORITE soma hype nas vitórias.
- **Rivais:**
  - **archetype de verdade**, sorteado numa mistura plausível por
    organização;
  - **notas** do archetype no overall do rival;
  - **traits** conforme o porte do evento.

  O vermelho luta com essas notas e o plano do archetype. Antes, todos tinham
  notas 50 e o overall só mudava o nível da IA.
- **Dia de luta:** o scouting mostra o estilo, como ele luta e os traits.
- **Lutas entre rivais:** simuladas por `BoutSim` (IA × IA sem janela, com
  semente por evento e par). Antes, um sorteio pelo overall.

## Academia de origem de verdade, sem bônus, troca por overall e hype (01/12/2026)

Operador: "ao invés de começar numa academia de bairro já deixe a gente
escolher uma academia mesmo", "remova os bonus de academia e não deixe trocar
de academia até atingir um certo overall e hype".

- **Academia de bairro removida.** O catálogo tem as 12 equipes com logo do
  operador. ORIGIN GYM SELECT (`career_entry.gd`) é uma grade 4×3 com logo,
  cidade e mensalidade; ✕ escolhe a equipe (marca "✓ ORIGIN GYM") e leva a
  START CAREER AT <EQUIPE>. A escolha inicial não tem requisito.
- **Sem bônus de academia:** drill, sparring e hype rendem igual em todas
  (`CareerWeek.preview`, `CareerResults._bout_hype`). Equipes diferem por
  mensalidade, prestígio e quem treina lá.
- **Troca exige overall e hype** (`CareerLoyalty.switch_block_reason(state,
  gym, overall)`): cada equipe tem `overall_min` e `hype_min`; o card do
  diretório mostra "REQUIRES OVR x · y HYPE" e, se faltar, "NEEDS OVR x ·
  y HYPE". O hype dobra nas tradicionais com selo Creonte, como antes.
  O topo do diretório mostra o overall e o hype do atleta. Valores (proto):

  | Equipe | OVR | Hype |
  | --- | --- | --- |
  | Gracie Barra HQ (padrão) | 63 | 300 |
  | Checkmat HQ | 63 | 400 |
  | BTT · 10th Planet HQ | 64 | 500 |
  | Fight Sports · Six Blades | 65 | 600 |
  | Unity | 65 | 700 |
  | B-Team | 66 | 800 |
  | Cobrinha BJJ (Alliance) | 67 | 900 |
  | Atos HQ | 67 | 1000 |
  | AOJ | 68 | 1000 |
  | New Wave / Kingsway | 70 | 1500 |

  O CAF começa com overall 60 e hype 150, então ninguém troca de equipe logo
  de cara.
- **Saves antigos** na academia de bairro carregam na Gracie Barra
  (`CareerState.from_dict`).

## ONE Championship removido (03/12/2026)

O operador tirou o ONE do jogo ("não precisamos dela, já temos 3 eventos
incríveis"): UFC BJJ, ADCC e IBJJF. Saíram o logo e o título da abertura e o
aviso legal (`TitlePresentation`), a organização de `CareerCatalog.ORGS`, a
oferta de contrato (`CareerMedia.ONE_OFFER`), o card "ONE FIGHT NIGHT" de
`CareerCalendar._card` (agora só a Fight Night do UFC BJJ, nos meses pares,
como antes, quando o ONE ocupava os ímpares e era filtrado) e o campo
`one_rank` de `CareerState`. Saves antigos carregam normalmente, porque o
campo é simplesmente ignorado. O arquivo `assets/presentation/one-championship-logo.png`
foi apagado. As biografias reais dos atletas no roster continuam citando o
ONE, porque registram a carreira deles.

## Quem dá a notícia (05/12/2026)

Pedido do operador: em eventos da FloGrappling quem noticia é a FloGrappling,
com a logo dela; nas outras notícias, os outros meios (ex.: VF Comunica).
`CareerCatalog.news_outlet(org)` decide:

- **IBJJF e ADCC** (Opens, Grand Slams, Worlds, Trials): FLOGRAPPLING NEWS.
  Inclui o fechamento do ranking IBJJF da temporada.
- **O resto** (`CareerCatalog.GENERAL_NEWS` = VF COMUNICA):
  - resultados do UFC BJJ e convites do UFC BJJ;
  - patrocínios: ofertas, chamadas, metas, subida de nível, dispensa e fim de
    contrato.

Podcasts e capa da GracieMag continuam com o próprio veículo.

Posts gravados em saves antigos mantêm o veículo da época.

## Semana: menos hype fácil, convites e perdas (05/12/2026)

Pedido do operador:

> pra gravar instrucional e dar seminário tem que ser convidado, remova private
> class, content day, wrestling & takedown clinic das opções tá com muita coisa
> pra ganhar hype e faça perder hype também com algumas ações

- **Saíram do planejador:** Private Class, Content Day (Social Media) e
  Wrestling & Takedown Clinic.
  - Saves com essas atividades num bloco carregam com o bloco livre
    (`CareerState._drop_retired_actions`).
- **Só por convite** (`invite_only` em `CareerCatalog.ACTIONS`):
  - **Seminário:** convite a cada 6 semanas para quem tem 4000+ hype e um
    título de Grand Slam. Os requisitos de OVR e vitórias continuam.
  - **Instrucional:** convite da BJJ Fanatics a cada 8 semanas com 1500+ hype.
  - **Aceitar:** libera a atividade por 4 semanas (`CareerState.bookings`). Cada
    convite vale uma vez: rodar a semana consome a reserva.
  - **Sem convite:** o planejador mostra "BY INVITATION ONLY".
- **Ações que tiram hype:**

  | Ação | Hype |
  | --- | --- |
  | Rest at Home (por bloco) | −15 |
  | Recusar convite de seminário ou instrucional | −40 |
  | Recusar a capa da GracieMag | −80 |

  O hype não fica abaixo de zero.
- Valores de protótipo, a ajustar na validação.

## Caixa de entrada segura a semana (05/12/2026)

Pedido do operador:

> não me deixe avançar semana se tiver notificações de convite/compromissos

- Com convite ou ligação de marca sem resposta, □ ADVANCE / RUN CAMP abre a
  OFFICE com o convite mais antigo para responder (`CareerSession.pending_invite`).
- O FIGHT DAY de uma semana com camp já feito não é bloqueado.

## Trava do UFC BJJ sob contrato (05/12/2026)

Relato do operador:

> mesmo após acabar o evento do ufc bjj eu ainda estou locked by ufc bjj fight

- **Causa:** o contrato reserva o próximo Fight Night assim que a luta acaba.
  Com isso, todos os eventos continuavam com "LOCKED BY UFC BJJ FIGHT".
- **Correção:**
  - "LOCKED BY UFC BJJ FIGHT" agora vale só para o convite avulso (agente livre).
  - Sob contrato, os Opens mostram "LOCKED BY CONTRACT", que é a regra de
    exclusividade já descrita acima.
