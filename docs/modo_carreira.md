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
