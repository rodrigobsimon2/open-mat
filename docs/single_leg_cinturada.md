# Single leg e cinturada (body lock) — 24/11/2026

> **30/11/2026: single leg removido** a pedido do operador ("tem causado bastante
> bug"): saem a entrada em pé (`EL000`), o estado `CLINCH_SINGLELEG` e as quedas
> `63100`/`63102`/`EL402`/`EL700`. A cinturada fica, vinda da dupla esgrima
> (`CD501`, original). Testes: `godot/tests/run_body_lock_tests.gd`. O texto
> abaixo é histórico.

Pedido do operador: single leg sem grade; no single leg, R1+RS vai para a
cinturada.

## Observações (grafo original e medições)

- No original o single leg só existe **na grade** (`CLINCH_SINGLELEG_CAGE`),
  alcançado do double leg na grade (`EC401`). Em pé (`NEUTRAL`) só há o double
  leg `MD100`.
- Postura do defensor no `EL010` (single leg parado): cabeça 0,06 m à frente
  dos pés, ou seja, ereto, **sem apoio na grade**. Por isso a adaptação ao
  centro do octógono é visualmente plausível.
- Encaixes (RMS de 8 ossos por lutador, quadro do par normalizado):
  - `EL010` é loop (início = fim); `EL700` termina a 0,09 m do `AA000` (em pé);
  - `63100` → `HB000` 0,07 m (guarda fechada, atacante por cima);
  - `63102` → `HG000` **espelhado** 0,01 m (direto: 0,90 m); o mesmo vale
    para `14102`/`14231` (espelhos de `14101`/`14230`);
  - `EL402` (original: single leg → dupla esgrima na grade) termina a
    0,16 m do `CG010` (cinturada) — mais perto que da dupla esgrima (0,20 m);
  - `CD501` (dupla esgrima → cinturada) → `CG010` exato;
  - `14101` → `HG000` exato; `14230` → `HT000` exato; `CG501` → `HA000` 0,01 m.
- Nenhuma transição single leg → cinturada existe no original; `EL402` é a
  aproximação (inferência de adequação visual, a validar pelo operador).
- `EL000` (entrada) já começa agachado (0,55 m do `AA000`); a mistura de
  0,16 s cobre a troca de nível. `EL600` (preparação antes de `631xx`) não é
  usado: as quedas começam a 0,26 m do `EL010` e a mistura cobre.

## Comandos

| Onde | Comando | Técnica |
|---|---|---|
| Em pé (até 1,8 m) | L1+L2+RS | Entrada de single leg (`EL000 → EL010`) |
| Single leg | RS | Queda → cem-quilos pelo outro lado (`63102`) |
| Single leg | L1+RS | Queda → dentro da guarda fechada (`63100`) |
| Single leg | **R1+RS** | Subir pela perna → cinturada (`EL402`) |
| Single leg | L3 | Soltar a perna e voltar em pé (`EL700`) |
| Dupla esgrima | **R1+RS** | Trancar as mãos → cinturada (`CD501`, original) |
| Cinturada | RS | Queda → cem-quilos (`14101`) |
| Cinturada | L1+RS | Queda → por cima do turtle (`14230`) |
| Cinturada | L2+RS | Rasteira → guarda aberta por cima (`CG501`) |

R1 é a ação `grapple_r1_mod` (botão 10 do controle); a leitura de L1/L2/R1
fica em `godot/arena/pad_modifiers.gd`.

Clipes: `godot/assets/motion_extra/single_leg.res`
(`python3 -m tools.export_paired_motion_library single_leg`).
Testes: `godot/tests/run_single_leg_tests.gd` (27). O teste do lado espelhado
foi verificado contra a regressão: sem `"side": -1` o quadril salta 0,40 m.

Fora do escopo agora: contra-ataque sprawl do defensor (`63130`, inverte
papéis), queda para meia-guarda (`EL660`, termina na grade), escapes da
cinturada pelo defensor (`CG510`/`CG513`).
