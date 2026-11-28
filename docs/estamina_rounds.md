# Estamina que se gasta: teto, erosão e intervalo entre rounds (27/11/2026)

Pedido do operador: de round para round, ou quando a estamina zera, ela não volta
cheia; fica "meio gasta", como no jogo original.

## REA

Recortes e capturas:

| Recorte | Captura | O que achou |
| --- | --- | --- |
| `stamina_round_probe` | `ev_cb21a98f…` | as funções de estamina |
| `sys_loader_probe` | `ev_5456ccfd…` | o carregador dos `sys/` do `game_x` |
| `sys_loader2_probe` | `ev_3682c4d4…` | o carregador que lê `sys/prtb` |
| `prtb_probe` | `ev_24f5b648…` | a montagem da tabela de parâmetros |
| `stamina_factor_probe` | `ev_91b703f4…` | os fatores da recuperação entre rounds |

Campos do lutador (já conhecidos):
- `+0xf20`: reserva curta;
- `+0xf1c`: teto;
- `+0xf18`: máximo;
- `+0xf10`: base.

Campos novos:
- `+0xfe8`: teto perdido ainda não devolvido;
- `+0xf14`: teto no início do round.

### `0x82c79db8`: gasto

1. A reserva recebe o custo e é presa em `[0, teto]`.
2. Se o gasto passa de zero, chama `0x82c79b98` com o excesso, que **sai do teto**.
   Leitura: os argumentos em registradores ficaram ocultos no pseudocódigo.
3. Erosão: `perda_do_teto = gasto × (1 + C007·razão) × razão_da_técnica`, com
   `C007 = 0,2` e a razão da técnica vinda de `wdat+0x28`. No catálogo, essa razão
   vale 0,08–0,12 no clinch (mediana 0,1) e 0,64 nas entradas de finalização de chão.
4. Toda perda do teto soma em `+0xfe8`.

### `0x82c79b98`: muda o teto

- Prende o teto entre o piso `0x82ede500` = `C005` = **30% da base** e o máximo.
- Marca "exausto" quando o teto fica ≤ `J003` = 1% da base, e "gasto" quando a
  reserva chega a `J001` = 0. O "gasto" é suprimido no `SUBMIT_LINEAR`.

### `0x82c7b668`: início de round

É chamada por `0x82c7c128`, que também limpa os flags "gasto" e "exausto".
`0x82c7c128` é chamada por `0x82b7de60`, que vem de `0x82cec6b0`, `0x82ceff88` e
`0x82cf0870`.

1. `teto += C009 (0,5) × perdido`. Volta metade do acumulado.
2. `teto += (teto_início_round − teto) × C001 (1,3) × A × B × C`, calculado por
   `0x82ee7c20`, onde:
   - A = `(atributo − C002[1] 60) × C002[0] 0,007 + 1` (`0x82ede318`, um byte do
     bloco de atributos `+0xdb0`);
   - B = `razão × C003[1] 0,2 + C003[0] 0,3` (`0x82ede3c0`; a origem da razão não
     foi decodificada);
   - C = `1 − n × C004 0,1` (`0x82ede478`; leitura: n = rounds já lutados).
3. `reserva = teto` e `teto_início_round = teto`. O acumulado perde o que voltou.

O que não volta fica perdido. Em média, cerca de 70% do teto perdido num round
retorna, e menos a cada round.

### Parâmetros: `static_x:sys/prtb`

- `0x82ed7eb0` carrega `sys/prtb` em `0x83576fcc`.
- `0x82ee75c8` monta `0x83576fd0` com dois registros de 0x477 valores:
  - [0] = padrão;
  - [1] = sobreposição usada nos modos 1/2 (`DAT_83574902`).
- Cada índice é um par `{chave, subíndice}` na tabela `0x8333bd00` do XEX.
  - Exemplo: `+0xd0` → `C009`.
- `prtb`:
  - tabela de chaves a partir de `0x860`, com entradas `{char[4], u16 início, u16 contagem}`;
  - valores a partir do mesmo ponto, em `0x860 + 4·(início+sub)`.

## Implementação (`StaminaPool`, `godot/grappling/stamina_pool.gd`)

- `apply_drain`:
  - erosão original `gasto × (1 + 0,2·razão) × razão_da_técnica`;
  - o excesso além de zero sai do teto;
  - piso de 30%;
  - acumulado em `lost_ceiling`.
- `round_break(atributo, rounds_lutados, razão=0,5)`: passos 1–3 acima. Chamado
  em `GrapplingArena.start_round`.
  - O atributo usado é o `cardio` do protótipo, e a razão de B vale 0,5. As duas
    escolhas são leituras.
- `StaminaErosion` (`godot/grappling/stamina_erosion.gd`):
  - devolve a razão original da técnica pelo `variant` do clipe;
  - usa o valor de chão quando a posição é de chão ou finalização;
  - sem registro, usa 0,1;
  - antes o protótipo usava 0,008 para tudo, e por isso o teto quase não caía.
- A barra mostra o teto como a parte apagada da faixa de estamina.

## IA cansada (`OpponentBrain`/`OpponentDriver`)

O operador viu que a IA fazia tudo mesmo sem energia. Mudanças (protótipo):

- **Recuperação:** em contato (chão ou clinch parado), cai para 30% da taxa em pé
  (`GrapplingEffort.CONTACT_RECOVERY_SHARE`).
- **Quando age:**
  - a chance de agir num tique cai de 1 (razão ≥ 0,5) para ~0 (razão ≤ 0,08), e
    nesse tique ela descansa;
  - o tempo de pensar chega a 3× com a barra vazia.
- **Defesa:** a chance de bloquear vai de 100% descansada a 5% vazia; antes, o
  mínimo era 50%.

## Testes

- `run_attribute_tests` cobre erosão, excesso, piso, recuperação parcial, rounds
  tardios e catálogo.
- `run_opponent_ai_tests` cobre o cansaço da IA.
