---
name: career-events
description: Adicionar, retirar ou reagendar Opens, Grand Slams e eventos especiais da carreira do Open Mat. Usar para calendário, formato, inscrição, convites, cartaz e compatibilidade de IDs. Para criar uma arena 3D consulte ARENAS.md.
---

# Eventos da carreira

Leia `godot/career/AGENTS.md` e abra `godot/career/career_calendar.gd`.
Procure pelo prefixo e pelo ruleset em godot antes de mudar a agenda.
Exemplo na raiz do projeto

```sh
rg 'ibjjfopen2|ibjjf_open' godot -g '*.gd'
```

## Escolher a entrada

- Open recorrente com regras existentes entra em OPEN_SERIES. Copie uma entrada de formato
  compatível, reutilize o formato se só mudar a rotação e use prefixo único e estável.
  offset desloca a lista de cidades. odd, even e december são semanas de 1 a 4, ou 0 para
  omitir. slam opcional substitui a semana nos meses de Grand Slam. Confira os dois anos
  do ciclo do ADCC. A ordem em ENABLED_ORGS desempata a semana.
- Grand Slam entra em GRAND_SLAMS com mês, nome, cidade e arte. Confira WORLDS_MONTH,
  o fechamento do ano, as estrelas e o tamanho da chave. Evite colisões da IBJJF.
- Para convites, cinturões, superlutas ou classificação, siga o construtor específico e o
  módulo de regras correspondente. Confira entrada, absoluto, premiação, fadiga,
  transmissão e saída do evento. Não introduza uma regra de luta no calendário.
- Para uniforme de evento, consulte kit-adaptation e EventKits. Confira textos novos em
  inglês e pt_BR.po, foco e custo antes da confirmação.

## Provar a mudança

Em run_career_tests, compare events_in nos 12 meses de um ano par e um ímpar, incluindo
a ordem dos eventos na mesma semana. Para cada ID, event_by_id deve reconstruir o mesmo
evento. Na remoção confira CareerSession.drop_lost_entries e o reembolso da inscrição
antiga. Preserve prefixos históricos. Teste inscrição, chave e avanço da semana.

```sh
./tools/godot_test run_career_tests
./tools/godot_test run_bracket_tests
./tools/godot_test run_sponsor_kit_tests
```

Se mudar telas, confira o calendário e a inscrição nos dois idiomas pelo procedimento da raiz.
