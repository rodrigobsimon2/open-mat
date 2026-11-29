# Modo carreira (29/11/2026)

Fontes: especificações do operador em `Downloads/specs`
(`especifica_o_do_modo_carreira_v1_5.md`, `ux_e_fluxo_de_telas_modo_carreira.md`,
`composi_o_de_telas_e_ui_modo_carreira.md`, mockup
`open_mat_career_mode_ui_mockup.html`) e o checklist de logos.

## Fluxo

`MAIN MENU → CAREER MODE → (CONTINUE | NEW CAREER → CREATE A FIGHTER se não
houver lutador → ORIGIN GYM SELECT) → CAREER HUB`. Dia de evento:
`△ FIGHT DAY → TOURNAMENT BRACKET → LOADING → GrapplingArena → ✕ CONTINUE →
POST-FIGHT SUMMARY (+ PUSH PRESS BJJ no fim do evento) → próxima luta ou HUB`.

Só controle: D-pad/LS navegam, L1/R1 abas (e categorias no modal de ações),
L2/R2 meses, ✕ confirma, ○ volta, △ avança a semana / dia de luta, □ ação de
contexto, OPTIONS salva e volta ao menu. Nenhum atalho de teclado.

## Código

| Camada | Arquivos (`godot/career/`) |
| --- | --- |
| Dados fixos | `career_catalog.gd` (13 academias, 10 ações, 18 patrocinadores, veículos, streamings) |
| Estado salvo | `career_state.gd` → `user://open_mat/career_save.json` |
| Regras | `career_week.gd` (semana, mês, fadiga, teto de estamina), `career_loyalty.gd` (Creonte), `career_calendar.gd`, `career_tournament.gd`, `career_results.gd`, `career_media.gd`, `ibjjf_ranking.gd` |
| Sessão entre cenas | `career_session.gd` (`CareerSession.current`) |
| Telas (`ui/`) | `career_hub.gd` (moldura), `career_header.gd`, abas `career_*_tab.gd`, modais `career_*_modal.gd`, `career_fight_day_view.gd`, `career_bracket_view.gd`, `career_loading.gd`, `career_entry.gd`, `career_bout_exit.gd` (na arena) |

Nome, notas, pontos de habilidade e cartel continuam no `CafProfile`: GYM &
SKILLS gasta os mesmos pontos do Create a Fighter, e a arena já os credita
(3 + 2 vitória + 1 finalização).

## Implementado conforme a especificação

- Data, caixa ($600), energia semanal, fadiga mensal, hype; 3 blocos por
  semana com prévia-fantasma nas barras antes de confirmar.
- Fechamento do mês: custo fixo + mensalidade (zerada dando aula, que trava o
  slot 1), patrocínios e royalties; saldo negativo vira dívida e bloqueia
  inscrições; fadiga acima de 60 passa para o mês seguinte; mês 12 paga o
  ranking IBJJF.
- Fadiga no teto de estamina da luta: 50–79 −10%, 80+ −25%; viagem econômica
  −15%; desgaste por luta no mesmo dia (`StaminaPool.start_at_ceiling`).
- Calendário: Open IBJJF e Open UFC BJJ todo mês; Grand Slams nos meses 2, 5,
  9 e 12; ADCC Trials nos anos ímpares (3, 6, 9, 11) e Worlds no mês 8 dos
  pares; cards ONE / UFC BJJ só por convite ou contrato.
- Contratos UFC BJJ (exclusivo: bloqueia ADCC e ONE) e ONE (bloqueia UFC BJJ).
- Academias, lealdade verbal e selo Creonte (gatilhos, punições, limpeza).
- Mídia: entrevista Push Press BJJ (humilde × callout), podcasts, capa da
  GracieMag, Joe Rogan, instrucionais BJJ Fanatics, posts dos portais.
- Logos do operador em `godot/assets/career/{gyms,sponsors,media}` com os
  nomes do checklist; logos escuros ganham placa clara.

## Escolhas de protótipo

- Valores sem número na especificação: custo de vida $850, bolsas dos Opens
  UFC BJJ ($300 + $300), bônus de patrocinador por vitória, hype por
  resultado, limiar de lesão (fadiga 90), cachê do seminário (800 + hype/4).
- Podcast respondido custa 10 de energia e 5 de fadiga em vez de 1 bloco.
- Adversários e rivais do ranking são fictícios; o chaveamento é semeado pelo
  id do evento e as outras lutas são decididas pelo overall.
- ADCC e ONE aparecem no calendário como `RULESET IN DEVELOPMENT` (as regras
  deles não existem ainda no jogo); o teste de hidratação e o cartão amarelo
  ficam para quando o ONE for implementado.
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
