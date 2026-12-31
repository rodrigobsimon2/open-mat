# Carreira

Foco do projeto. O save é o `CareerState` (o lutador é o `CafProfile`); `CareerSession` é a
carreira em andamento entre cenas. Regra e número de cada sistema estão no cabeçalho do script
dele. As telas ficam em `ui/`, os treinos jogáveis em `gym/`.

Fluxo: menu → nova carreira → CAF → build → academia → `CareerHub`. Dia de evento: chave →
arena → área de aquecimento → próxima luta, ou pódio → resumo → hub.

**Princípios.** O primário é lutar; o resto é secundário, simples e não trava a semana: uma
decisão e um preço por tela, sem listas descritivas. Todo custo aparece antes de confirmar.
Preço, prêmio e limiar são calibração nossa, e a economia de uma temporada não foi medida
depois das últimas mudanças (`tools/sim_career_economy.gd -- 3 2` roda temporadas simuladas).

## Semana e dinheiro

- `CareerWeek`: cinco blocos de camp, só treino ou recuperação, repetidos da semana anterior
  (`repeat_camp`). Na semana de evento o camp vem antes do dia de luta. Pouca energia não
  impede a inscrição.
- `CareerCondition`: a fadiga passa de semana e come a energia da seguinte; treinos seguidos,
  preparação física e falta de ritmo pesam.
- **Lesões** (`CareerInjury`, `CareerInjuryModal`): uma por vez, com parte do corpo, grau e semanas.
  Finalização sofrida pesa mais que luta, e o sparring do camp machuca mais quem está cansado. Grave
  tira das competições e devolve as inscrições do período; PHYSIO e a clínica encurtam. Os rivais
  também param (`CareerLayoffs`, sorteio por semente, nada salvo): faltam nas chaves, e o campeão do
  UFC BJJ parado por muito tempo deixa o cinturão. O cinturão do jogador nunca vaga por lesão.
- △ na CENTRAL pula semanas até algo pedir decisão (`CareerSession.skip_to_event`).
- **Mat Coins** (`CareerState.cash`): carteira única. Pagam notas, traits, kits, óculos e
  tênis. Não há inscrição paga, viagem, custo de vida nem mensalidade de academia.
- Toda luta paga o bônus de luta e o da nota (`CareerResults.performance`). Desistência e
  desclassificação não pagam desempenho.
- A nota sobe comprada (preço só pela faixa da nota, `CafProfile.next_upgrade_cost`) ou por
  treino (`CareerTraining`). No teto do build, o treino libera mais teto, até cinco pontos
  ou o máximo do corpo (`CafProfile.cap_training`). ALL RATINGS diz com que treino, quanto falta, e o
  ✕ marca o bloco já com a escolha feita (`CareerTraining.block_for`): bloco de musculação simulado
  sem escolha treina só força. A intenção é chegar ao pico em 4 a 6 temporadas.
- **Golpes na STORE** (`CareerMoves`, `CareerMovesShelf`): os básicos vêm de graça; versões custam
  2.000 MC e pedem 60 na área, especiais custam 6.000 MC e pedem os atributos da tabela
  `MoveCatalog.SPECIALS`. O vídeo ao lado da lista é o próprio clipe ao vivo (`MoveVideo`).
- Dar aulas é um liga e desliga fora dos blocos (`CareerTeaching`). A academia escolhida na
  montagem fica até o fim.

## Treinos jogáveis (`gym/`)

- Ao rodar o camp, `CareerCampChoiceModal` pergunta JOGAR ou SIMULAR; `CampPlay` leva a uma sala
  por vez e volta ao hub. Jogar é bônus, nunca trava: vale até `PLAYED_BONUS` a mais, e nada
  vai para o cartel.
- **Força** (`GymSession`, `GymRoom`): três exercícios por ritmo (`GymReps`: um comando no pico
  da repetição; acerto e erro contam) e a prancha por equilíbrio (`GymBalance`). O clipe nunca
  para. `GymGrip` prende a peça na mão por IK e `restore()` desfaz antes de amostrar o clipe,
  posição e escala incluídas. O rig acompanha a pelve entre clipes. Medir com
  `tools/measure_gym_grip.gd`. No fundo do swing o kettlebell ainda atravessa o short.
- **Academia** (`DojoSession`, `DojoRoom`): o atleta anda até o parceiro. Sparring são dois
  rolas de 5 min. O treino técnico escolhe o drill no `DojoChoicePanel`, usa a posição de uma
  aula do Learn to Play e liga `arena.practice` (sem relógio, pontos nem placar), com o parceiro
  só defendendo.
- Nas salas todos usam roupa de treino, descalços, e a música fica abafada. `StaffRoutine`
  alterna os exercícios de quem treina ao fundo. `PauseMenu.install` dá a pausa onde não há
  `GrapplingArena`. Quem termina um exercício volta ao lugar dele, fora do bloqueio da peça.

## Calendário e inscrição (`CareerCalendar`)

- `OPEN_SERIES` define os Opens recorrentes e `GRAND_SLAMS` reúne nome, cidade e arte por mês.
  Use a skill `career-events` ao mudar o calendário. O prefixo faz parte do ID salvo.
- Grand Slams da IBJJF nos meses 2, 5, 9 e 11 (Mundial), e o Grand Prix fecha em dezembro.
  Datas da IBJJF nunca se batem: mês de Grand Slam só tem ele.
- Um evento por semana: o atleta escolhe.
- Os saves da 1.0.13 e da 1.0.14 podem ter inscrição em evento de kimono, que não existe mais
  (`CareerSession.drop_lost_entries`).
- Inscrição gratuita (`CareerEntryModal`), com o desgaste à vista. Opções que ficam no save:
  legging na IBJJF, nos Opens e no ADCC, e lutar sem camisa no ADCC.
- **Absoluto:** na IBJJF abre depois da categoria, com a equipe da prancheta; ADCC Open e Worlds
  oferecem na inscrição; Trials e UFC BJJ não têm. O desgaste do dia continua.
- **Worlds do ADCC:** vaga do Trials ou convite por medalha e seguidores.
- **Grand Prix** (`CareerGrandPrix`): só por convite, chave de 8 absoluta e superlutas.
- **UFC BJJ** (`CareerUfcBjj`, `CareerUfcInvite`): cinco categorias próprias; o Fight Night
  chama por marcas, a sequência de vitórias dá a disputa de cinturão. Os campeões do começo são os
  de verdade (`CHAMPIONS`, conferidos pelo operador). O campeão e os melhores de cada categoria têm
  contrato exclusivo e saem do circuito da IBJJF e do ADCC.
- **Cartaz da disputa** (`TitlePoster`, `CareerTitleBoutModal`): abre no CALENDÁRIO e aparece no dia
  da luta, com os dois lutadores montados na hora, o campeão na frente.
- Só contrato fecha eventos (`CareerMedia.closed_by`). Aceitar um convite não.

## Chaves (`CareerTournament`)

- Campo variável nos eventos abertos, fixo nos outros. Byes para os melhores do ranking. Com
  três atletas, quem perde a primeira ainda luta. IBJJF dá dois bronzes; o ADCC disputa um.
- Os rivais vêm do roster por overall próximo; nos eventos grandes vêm os melhores
  (`attending`), e o resto é gerado. O mesmo id de evento recria a mesma chave.
- As outras lutas são do `BoutSim`.

## Na arena

- `CareerWarmupLobby`: depois da luta o atleta sai andando, sem voltar ao menu.
  □ alonga, △ senta. No quadro A FAZER (`ArenaQuests`) ▲ ▼ marcam e ▶ faz na hora qualquer linha: a
  chave, a área de aquecimento, a loja, a entrevista, o absoluto, o pódio e a saída. Só uma porta ou a
  linha de sair encerra o evento; com luta pela frente é desistência, e o ▶ pede confirmação.
- A entrevista da Push Press (`ArenaInterview`, `CareerInterviewScript`) só existe no repórter e
  com medalha. No menu, depois do evento, `CareerSocial` oferece um post.
- O resumo (`CareerFightDayView`) mostra o que o evento pagou, luta a luta.

## Mensagens, marcas e imagem

- OFFICE é uma lista de conversas (`CareerThreads`, `CareerConversation`), com respostas prontas.
  Mensagem sem resposta vence sem punição. Podcast, capa, seminário e instrucional não ocupam
  bloco; o instrucional paga uma vez. Representantes são pessoas inventadas
  (`CareerCatalog.REPRESENTATIVES`), e atleta do roster aparece com o rosto (`AthleteFace`).
- Capa de revista guarda só os dados (`CareerState.covers`); `MagazineCover` monta na hora.
- **Patrocínio** (`CareerSponsorship`, `CareerSponsorMerit`, tela `CareerPartnersModal`): o
  atleta escolhe a marca cujos critérios cumpre, uma por categoria de cada vez; as outras dela
  ficam bloqueadas até o fim. **Só a missão paga.** Missão cumprida sobe a confiança e o nível;
  vencida, desce até encerrar. Fuji Mats e Monster só patrocinam o evento.
- **Open Mat** é a ajuda de custo de quem começa: assinada em toda carreira nova
  (`CareerSponsorship.welcome`), paga bem abaixo das outras, a missão é só competir, não bloqueia
  nenhuma marca e sai quando outra de roupa de luta assina.
- **Contrato de exclusividade** (`CareerMedia`): FloGrappling (só IBJJF e ADCC) ou UFC BJJ, um
  por vez, assinado na mesma tela.
- `CareerImage`: humilde contra provocador muda seguidores, humor das marcas e o próximo rival.
- `CareerRelations`: rivais e amigos do roster, com desafios, seminários e camp junto.
- `CareerStore` vende kits, com desconto pelo nível do contrato; kit só se veste ali. O uniforme da
  Open Mat com que o atleta começa já é dele (`give_uniform`); os outros três se compram.
  `CareerGear` são óculos e tênis de pódio.

## Roster, rankings e prêmios

- `CareerRoster` lê `assets/career/roster.json`, que é a primeira temporada. `CareerCircuit`
  envelhece, aposenta e traz estreantes, com sorteio por semente. O save guarda mudanças por ID,
  então roster novo vale também para carreira em andamento (não testado com um save de verdade).
- O cartel dos rivais anda toda semana (`live_week`); os pontos de ranking vêm das bases e das
  chaves do jogador, porque evento sem ele não é simulado.
- `IbjjfRanking`: uma tabela por modalidade, mais o absoluto; vale a temporada e as duas
  anteriores, com peso decrescente. `FloRanking`: uma só, com peso por peso; soma resultados,
  metade da IBJJF, overall e notas.
- `FloAward`, no fechamento do mês 12: Grappler, Revelação e Finalização do Ano, com painel de 50
  votos, igual para o mesmo ano.
- `CareerRecordModal` é o histórico analítico; luta de save antigo conta só para cartel, métodos,
  sequência e medalhas.
- **Patrocínio dos rivais** (`RivalSponsors`): os 10 primeiros de cada categoria na tabela da
  FloGrappling têm uma marca e vestem o kit dela, com as marcas espalhadas e sem camisa repetida; é
  revisto no fechamento do mês. O contrato dos dez guarda o ID da camisa e ainda lê o índice
  antigo. A camisa pode indicar o short da marca por `trunks` no catálogo. Estreante fora dos dez é da Open Mat por duas temporadas; o resto
  veste o uniforme da academia. Nunca Hayabusa, que é do UFC BJJ do bowl (`EventKits`). O pódio e a
  luta vestem o rival por `ArenaSetup.dress_rival`.

## Saves antigos

- Save sem `moves_owned` fica com todo golpe que já existia (`MoveCatalog.before_the_store`): nenhuma
  carreira perde comando. Só as técnicas do BeJJ são compradas.
Chaves antigas ainda abrem: `hype` vira seguidores, SP vira Mat Coins, `clinch` vira wrestler,
inscrição e viagem pagas são devolvidas. Ao mudar o save, mantenha a leitura do anterior.

Testes: `run_career_tests`, `run_career_messages_tests`, `run_injury_tests`,
`run_sponsor_kit_tests`, `run_bracket_tests`, `run_gym_tests`. Nenhuma temporada foi jogada depois da economia atual.
