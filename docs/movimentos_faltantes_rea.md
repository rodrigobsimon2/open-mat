# Auditoria REA de Movimentos e Conexões de Grappling Sem Grade Faltantes

Data da auditoria: 05/12/2026.

## 1. Identidade do Alvo, Ferramentas e Evidências REA

- **ISO de origem:** `UFC Undisputed 3 (USA, Europe) (En,Fr,De,Es,It,Pt).iso` (`7.838.695.424` bytes)
  - SHA-256: `227cf4fe6c2a36857fe654d3c8413dd20a83eb1493d53f2e8a4ef469f56812dd`
- **Executável Xenon:** `default.xex` (`VEGAS3Xenon_Master.exe`, base `0x82000000` em `extracted/default.memory.bin`)
  - SHA-256 (`default.xex`): `39fb34cb7c42526469e85e2a1068a34eeddcb82abcd85e0937fc35b8b363d8e8`
- **Ferramentas utilizadas:**
  - REA CLI `6.8.0` (`rea.mjs`)
  - Ghidra `12.1.3` (`GhidraXenon`, `PowerPC:BE:64:Xenon`)
  - OpenJDK Temurin `21.0.13+9`
- **Sondas REA executadas nesta auditoria (0 falhas):**
  1. `analysis/motion_assets/grappling_gap_probe`
     - Carrier ELF SHA-256: `6c75d98a025315724d88624224dca71d1134d7b83bc57deb87530fdd4cb46458` (`64` seeds, `88` funções exportadas, `0` falhas)
     - REA Evidence ID: `ev_ef3722f8f9c82aeb0c226734f0046d16a6d997ef892056e72d3f7e3a45c6f0c6`
     - `analysis_profile_digest`: `ddc08e6a9e13c1874852d4013591ecde2a0dfd6e3dca5edc8f48ef43c3b178b2`
  2. `analysis/motion_assets/grappling_cond2_probe`
     - Carrier ELF SHA-256: `0728416a144f7059361d7ea72fdf63c11b6d8711bf7bc0e4e043bb2d11eda771` (`8` seeds, `42` funções exportadas, `0` falhas)
     - REA Evidence ID: `ev_68f4cd19e4d101a838edfe443fd189660f12eec47fb965d12eb9e73385a38e16`
     - `analysis_profile_digest`: `cbd60f5649f6c469191a9c7a691f627da6f6edf8b02aabd95b37a8d1029af878`

> **Nota metodológica:** todo pseudocódigo citado abaixo é saída estática do decompilador Ghidra via REA; não equivale ao código-fonte original nem demonstra execução em tempo de execução por si só. Movimentos que dependem da grade (`*_CAGE` e condições de grade `'F'..'I'`) e estados puramente de trocação/atordoamento (`*STRIKE*`, `*ROCKED*`, `DOWN`, `PIYORI`, `DAMAGE`) foram excluídos do escopo.

---

## 2. Observações Diretas no Binário (REA + Tabelas `wazatbl` / `wdat` / `posMv`)

### 2.1. Condições `campo_c[0]` em `wazatbl` (`0x82d83d48`, `0x82db1918`, `0x82db0a28`, `0x82dc8048`, `0x82dc21c8`)
- `0x82d83d48` converte `param_4` (`0..35`) no caractere base-36 `campo_c[0]` (`'0'..'9'`, `'A'..'Z'`) ao consultar `wazatbl`. O extrator `tools/original_commands.py` filtrava apenas `campo_c[0] == '0'`.
- **Condições de grade (excluídas do escopo):** `0x82db1918` comprova que **`0x0f='F'`, `0x10='G'`, `0x11='H'` e `0x12='I'`** exigem `*(fighter + 0x3cbc) != 0` (lutador encostado na grade), variando pelo lado `*(fighter + 0x3c7c)`.
- **Condições de atordoamento/rocked (excluídas do escopo):** `0x82db0a28` comprova que **`0x15='L'`, `0x16='M'` e `0x1c='S'`** exigem `*(opponent + 0x3c90) != 0 && *(float *)(opponent + 0x3c94) > 0.0`.
- **Condições sem grade e sem striking antes omitidas pelo extrator:**
  - **`0x14='K'`:** em `0x82db0a28` (clinch), `*(fighter + 0x3c7c) == 1` seleciona `0x14` (`'K'`). Em `wazatbl000` (lutador 0, sem grade), `'K'` habilita **20 linhas resolvidas de chão/finalização** que não existem em `'0'`, incluindo:
    - `G050S1S0` -> `HD251_00` (`GROUND_HALFGUARD` topo -> `SUBMIT_LINEAR_HOLD_KNEEBAR`)
    - `G050S4S3` -> `HD253_00` (`GROUND_HALFGUARD` topo -> `SUBMIT_LINEAR_TOEHOLD`)
    - `G051S4S3` -> `HD260_00` (`GROUND_HALFGUARD` baixo -> `SUBMIT_LINEAR_ARMBAR_FROM_B`)
    - `G051S1S0` -> `HD262_00` (`GROUND_HALFGUARD` baixo -> `GROUND_HALFGUARDCLINCH`, `inverts_role`)
    - `I050S4S3` -> `HJ252_00` (`GROUND_MOUNT` topo -> `SUBMIT_LINEAR_GOGOPLATA_FROM_A`)
    - `I050S1S0` -> `HJ251_00` (`GROUND_MOUNT` topo -> `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A`, hoje só por rota curada)
  - **`0x17='N'`, `0x18='O'`, `0x19='P'`, `0x1a='Q'`, `0x1b='R'`:** `0x82dc8048` chama `0x82dc21c8`, que calcula `0x17..0x1b` a partir de `*(fighter + 0x72f0)` e `*(fighter + 0x72f4)` (combinação de base/lado dos dois lutadores) e do estado `0x1f5`. Em `wazatbl000`, `'N'..'Q'` habilitam entradas condicionais de finalização no clinch (`B020S2..S9`, etc.).
  - **`0x0e='E'` e `'3'` em pé (`A000` / `NEUTRAL`):** `0x82d83d48` usa `0x82e3d8b8` (ângulo relativo `'A'..'H'`) e `0x82e3d1d8` para entradas/contra-entradas em pé (`A000U*`, `A000V*`, `A000E*`).

### 2.2. Defesa Animada (`_01`) e Reversão Ativa de Transições (`_02`) (`0x82dc9680`, `0x82db7ef0`, `0x82dcf808`, `0x82e62378`, `0x82e61fa8`)
- `0x82dc9680` (chão, recuperada integralmente nesta sonda após truncamento de 8 bytes no export genérico) e `0x82db7ef0` (clinch) avaliam a janela de defesa via `0x82dcf808`:
  - **Resultado `1` (bloqueio de transição):** `0x82dc9680` grava `*(puVar7 + 0x4c) = 1`, tocando o clipe pareado variante **`_01`** da transição (ex.: `HA200_01`, `HD201_01`, `HG203_01`), que em `posMv` anima a disputa bloqueada e retorna à posição de origem. No Open Mat (`godot/arena/grappling_arena.gd`, `_defend_active_transition`), o bloqueio fora de queda corta direto para o idle da posição sem tocar `_01`.
  - **Resultado `2` ou `3` (reversão ativa / contra-raspagem):** `0x82e62378` -> `0x82e61fa8` traduz o flick do RS do defensor em `cmd_id` `1003/1004` (`0x3eb/0x3ec`), `1008/1006` (`0x3f0/0x3ee`) ou `1013/1014` (`0x3f5/0x3f6`), consulta `vtable+0x5c` (`0x82dc2960` no chão / `0x82db2068` no clinch) e despacha por `0x82dc7138 -> 0x82dc7d20` ou `0x82db60f8 -> 0x82db3680`. Em `posMv`, quase toda transição de chão/clinch possui variante **`_02`** de reversão (ex.: `HA200_02`, `HA202_02`, `HD201_02`, `HD203_02`, `HG200_02`, `HG201_02`, `HJ201_02`, `HJ228_02`, `HK220_02`, `CB501_02`, `CG501_02`) que inverte o iniciador. **Nenhuma reversão ativa de transição (`_02` ou contra-raspagem na janela de defesa) está implementada no Open Mat.**

### 2.3. Ramificações de Double-Leg / Quedas e Sprawl (`0x82e59f60`, `0x82e47318`, `0x82c5ef00`, `0x82c8ad30`, `0x82dbff70`)
- `0x82dbff70` seleciona entre `action_obj + 8` (`wdat+0x4c`/`+0x2c`, sucesso) e `action_obj + 0xc` (`wdat+0x50`/`+0x30`, defesa/sprawl).
- `0x82c8ad30` e `0x82e47318` ramificam entradas nas pernas (`FC*`, `acno` `0x2b02..0x2b71`) em múltiplos destinos conforme reação/timing:
  - Guarda fechada/aberta (`FC010_00`),
  - Meia-guarda colada (`FC011_00`, `FC300_00`, `FC301_00` -> `GROUND_HALFGUARDCLINCH`),
  - Cem-quilos (`FC013_00`, `FC015_00`, `FC320_00` -> `GROUND_SIDECTRL`),
  - Norte-sul (`FC322_00` -> `GROUND_NORTHSOUTHNORMAL`),
  - Tartaruga / sprawl (`FC302_00`, `FC340_00`),
  - Pegada pelas costas em pé (`CH000_00`, `CH002_00` -> `CLINCH_BACK`),
  - Sprawl dedicado da entrada (`FC030_00`, `FC130_00`, `FA200_00` -> `GROUND_SPRAWLNORMAL` / estado `SPRAWL` `10`).
- No Open Mat, a entrada em pé usa sempre `40000_00 -> FC000_00 -> FC010_00` (caindo na guarda) e o bloqueio de queda (`_defend_active_transition`) usa um único clipe fixo (`MC101_00 -> GROUND_SPRAWLNORMAL`), sem os desfechos alternativos de `FC*` nem o estado em pé `SPRAWL` (`10`).

### 2.4. Sistema de Isolamento (`SUBMIT_ISOLATION_*`) e Saídas de Finalização (`0x82ea22d8`, `0x82e32af8`)
- `0x82ea22d8` implementa os **27 estados `SUBMIT_ISOLATION_*` (`400..453`)**, uma disputa intermediária de isolamento de membro/pescoço (`S0/S1`, transições `T0/T1`, quebra de pegada `D0/D1/D2`) anterior ao minigame octogonal. O Open Mat entra diretamente nos estados `SUBMIT_LINEAR_*` / `SUBMIT_*`.
- `0x82e32af8` diferencia no fim do minigame:
  - **Soltura voluntária do atacante (`L?040_00`):** preserva a posição dominante (ou repõe guarda sem inverter quem atacava).
  - **Escape vencedor do defensor (`L?030_00`, `L?031_00`, `L?032_00`, `L?070_00`, `L?072_00`):** frequentemente **inverte o papel** (ex.: escapar do armlock/triângulo/omoplata da guarda passando direto para `GROUND_SIDECTRL` via `LH031_00`/`LF031_00`/`LS031_00`; escapar do armlock da montada caindo por cima via `LD030_00`/`LD031_00`; raspar de omoplata para `GROUND_BACKSIDECTRL` via `LS070_00`; avançar da americana para `GROUND_SIDECTRL`/`GROUND_MOUNT` via `LW070_00`/`LX070_00`).
- No Open Mat (`grappling_arena.gd`, `_advance_submission`), quando o defensor vence (`result == "escape"`), o jogo chama `_trigger_action("escape", ..., submission_by_red)` — reutilizando a mesma rota `escape` de soltura voluntária do atacante, sem as saídas de inversão/passagem `L?031`/`L?032`/`L?070`.

---

## 3. Cobertura Quantitativa (Sem Grade e Sem Striking)

| Métrica | Original (sem grade/striking) | Alcançável no controle (Open Mat) | Diferença |
| --- | ---: | ---: | ---: |
| Estados base em `0x83334570` | 88 | 48 | **40 estados ausentes** (27 `SUBMIT_ISOLATION_*`, 8 clinches/sprawl, 5 `SUBMIT_LINEAR_*` distintos) |
| Arestas `wdat` únicas `(origem, clipe, destino)` | 423 | 187 | **236 arestas ausentes** (42 mescladas mas descartadas pelo `ControlScheme`, 194 fora das rotas Godot) |
| Conexões distintas `(estado_origem -> estado_destino)` | 206 | 121 | **85 conexões entre estados ausentes** |

---

## 4. Inventário Completo do que Falta Implementar (Excluindo Grade)

### 4.1. Posições de Clinch e Sprawl em Pé Ausentes
1. **`CLINCH_D_OVER` (`B05`, Double Overhooks, clipes `ED*`)** — clinch de esgrima dupla por cima, com quedas e puxadas.
2. **`CLINCH_L_OVER` / `CLINCH_R_OVER` (`B07`, Overhook / Whizzer, clipes `EE*`)** — clinch de whizzer/overhook no centro do tatame, contendo arremessos de quadril/judô (Uchi Mata / Harai), puxadas e **Flying Armbar (`EE800_00`)** / transições para `CLINCH_MUE` (`EE551_00`, `EE561_00`).
3. **`CLINCH_DOUBLELEG` (`120/121`)** — posição intermediária de double-leg travado em pé (cadeia `FC000` antes da definição).
4. **`CLINCH_L_UNDER` / `CLINCH_R_UNDER` (`103..106`)** e **`CLINCH_R_SCT` (`101/102`)** — variantes explícitas de underhook unilateral e collar tie direito na máquina de estados original (o Open Mat espelha `CLINCH_L_SCT` via `MirrorBaker`, mas não expõe estados `UNDER` unilaterais).
5. **`SPRAWL` em pé (`10`, `A03`)** — sprawl inclinado antes de consolidar `GROUND_SPRAWLNORMAL` (`HR000_00`).
*(Observação: `CLINCH_SINGLELEG` `EL*` e `GROUND_CRUCIFIX` `GC*` também existem sem grade no binário, mas foram removidos anteriormente por decisão explícita de escopo documentada em `docs/comandos_originais.md` e `original_routes.gd`.)*

### 4.2. Finalizações Sem Grade Ausentes (ou Fundidas em Outra Chave)
1. **D'Arce Choke (`SUBMIT_LINEAR_DARCECHORKE`, `LU*`):**
   - `HD252_00` (`GROUND_HALFGUARD` topo -> D'Arce) e `HE251_00` (`GROUND_HALFGUARDCLINCH` topo -> D'Arce), com saída `LU040_00` / escape `LU031_00`.
2. **Anaconda Choke (`SUBMIT_LINEAR_ANACONDACHOKE`, `LT*`) vs Peruvian Necktie (`SUBMIT_LINEAR_PERUVIANNECKTIE`, `LZ*`) vs Guilhotina (`LJ*`):**
   - Do front headlock (`GROUND_SPRAWLNORMAL`), o original separa **Guilhotina** (`HR250_00` / `35700_00` -> `LJ*`), **Arm-In / Hugging Guillotine** (`35701_00` -> `KG*`), **Peruvian Necktie** (`HR251_00` / `HR252_00` -> `LZ*`, além de `HT252_00` do `GROUND_BACKSIDECTRL`) e **Anaconda Choke** (`LT*`, escape `LT031_00 -> GROUND_SIDECTRL`). No Open Mat, `HR250_00` aponta para um único estado genérico `SUBMIT_GUILLOTINE_SPRAWL` (que usa `LT020_00`/`LT040_00`), `HR251_00` cai por colisão de destino no `ControlScheme`, e `HR252_00` / `HT252_00` / `35701_00` não entram.
3. **Gogoplata da Montada (`SUBMIT_LINEAR_GOGOPLATA_FROM_A`, `KH*`):**
   - `HJ252_00` (`GROUND_MOUNT` topo, condição `'K'` -> `KH*`, com `KH040_00` e escape `KH031_00 -> GROUND_OPENGUARDCLINCH`). Hoje só existe Gogoplata por baixo na rubber guard (`HW260_00` / `HW262_00` -> `SUBMIT_LINEAR_GOGOPLATA_FROM_B`).
4. **Kneebar e Toe Hold por Cima na Meia-Guarda (condição `'K'`):**
   - `HD251_00` (`GROUND_HALFGUARD` topo -> `SUBMIT_LINEAR_HOLD_KNEEBAR`)
   - `HD253_00` (`GROUND_HALFGUARD` topo -> `SUBMIT_LINEAR_TOEHOLD`)
   - `29700_00` (`GROUND_HALFGUARD` -> `SUBMIT_LINEAR_ACHILLESLOCK`)
5. **Armbar por Baixo na Meia-Guarda e nas Costas:**
   - `HD260_00` (`GROUND_HALFGUARD` baixo, condição `'K'` -> `SUBMIT_LINEAR_ARMBAR_FROM_B`)
   - `32600_00`, `32601_00` (`GROUND_MOUNTCLINCH` -> `SUBMIT_LINEAR_ARMBAR_FROM_B`)
   - `33700_00` (`GROUND_BACKMOUNTNORMAL`), `34600_00` (`GROUND_BACKMOUNTFACEUP`), `39100_00` (`GROUND_BACKMOUNTFACEUPBODYTRIANGLE`) -> `SUBMIT_LINEAR_ARMBAR_FROM_B`
6. **Armbar por Cima nas Costas, Norte-Sul, Cem-Quilos e Montada Colada:**
   - `HM251_00` (`GROUND_BACKMOUNTNORMAL` topo -> `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A`)
   - `HP251_00` (`GROUND_BACKMOUNTFACEUP` topo -> `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A`)
   - `HZ251_00` (`GROUND_BACKMOUNTFACEUPBODYTRIANGLE` topo -> `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A`)
   - `HQ251_00` (`GROUND_NORTHSOUTHNORMAL` topo -> `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A`)
   - `31201_00` (`GROUND_SIDECTRL` -> `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A`)
   - `HK251_00` (`GROUND_MOUNTCLINCH` topo -> Armbar) e `HK250_00` (Kimura da montada colada)
7. **Katagatame (Arm Triangle) e Guilhotina do Cem-Quilos:**
   - `HG251_00` (`GROUND_SIDECTRL` topo -> `SUBMIT_LINEAR_HOLD_ARM_TRIANGLECHOKE`)
   - `31200_00` (`GROUND_SIDECTRL` -> `SUBMIT_LINEAR_GUILLOTINECHOKE`)
8. **Mata-Leão / Arm-Trap RNC / Piggyback adicionais das Costas e Tartaruga:**
   - `HT253_00` (`GROUND_BACKSIDECTRL` -> `SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE`)
   - `36701_00` (`GROUND_BACKSIDECTRL` -> `SUBMIT_LINEAR_PIGGYBACKCHOKE`)
   - `33701_00` (`GROUND_BACKMOUNTNORMAL` -> `SUBMIT_LINEAR_PIGGYBACKCHOKE`)
9. **Encadeamento de Finalização Faltante (`L?060_00`):**
   - `LL060_00`: `SUBMIT_LINEAR_KIMURA_FROM_SIDE_CONTROL_A` (`SUBMIT_KIMURA_SIDE`) -> `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` (`SUBMIT_ARMBAR_MOUNT` / Armbar por cima).
10. **Botes de Chave de Perna / Guilhotina / Costas em Pé (`NEUTRAL`):**
    - `MC102_00` (`NEUTRAL -> SUBMIT_LINEAR_GUILLOTINECHOKE`, puxada/bote na guilhotina em pé)
    - `MC103_00` (`NEUTRAL -> CLINCH_BACK`)
    - `MD100_00` (`NEUTRAL -> GROUND_SIDECTRL`)
    - `59001_00` (`NEUTRAL -> SUBMIT_LINEAR_HEELHOOK`; `DB250..253` têm `start_error_m > 0.30` por partirem de oponente caído).

### 4.3. Conexões de Posição (Quedas, Raspagens, Passagens e Levantadas) Sem Grade Ausentes no Controle

#### A. Quedas e contra-quedas do clinch ausentes (`takedown`, muitas com `inverts_role`)
- `CLINCH_BACK -> GROUND_MOUNTCLINCH` (`13130_00`, `inverts_role`)
- `CLINCH_BODYLOCK -> GROUND_HALFGUARDCLINCH` (`14103_00`, `14104_00`)
- `CLINCH_BODYLOCK -> GROUND_MOUNT` (`14131_00`, `14132_00`, `inverts_role`)
- `CLINCH_BODYLOCK -> GROUND_OPENGUARDCLINCH` (`14100_00`, `inverts_role`)
- `CLINCH_D_UNDER -> GROUND_BACKSIDECTRL` (`11730_00`, `11731_00`)
- `CLINCH_D_UNDER -> GROUND_MOUNT` (`11631_00`, `11633_00`, `inverts_role`)
- `CLINCH_L_SCT -> GROUND_BACKSIDECTRL` (`10631_00`, `inverts_role`)
- `CLINCH_OVERUNDER -> GROUND_BACKSIDECTRL` (`12131_00`, `12133_00`, `12139_00`, `12140_00`, `inverts_role`)
- `CLINCH_OVERUNDER -> GROUND_MOUNT` (`12138_00`, `inverts_role`)

#### B. Transições, raspagens e levantadas no chão ausentes entre estados existentes
- **Da Montada (`GROUND_MOUNT`, papel B por baixo):**
  - `HJ225_00` -> `GROUND_BUTTERFLYGUARDCLINCH` (reposição de guarda borboleta)
  - `HJ228_00` -> `GROUND_OPENGUARD` (`inverts_role`, raspagem upa/ponte caindo por cima na guarda!)
  - `HJ229_00` -> `GROUND_OPENGUARDCLINCH` (`inverts_role`, raspagem da montada caindo na guarda fechada!)
  - `HJ226_00` -> `NEUTRAL` (`inverts_role`, levantada/escape direto da montada para em pé)
- **Da Guarda Borboleta (`GROUND_BUTTERFLYGUARDCLINCH`):**
  - `HV220_00`, `HV221_00` -> `GROUND_OPENGUARDCLINCH` (fechar guarda a partir da borboleta)
- **Da Rubber Guard (`GROUND_RUBBERGUARDCLINCH`):**
  - `HW223_00` -> `GROUND_MOUNT` (`inverts_role`, raspagem da rubber guard direto para a montada!)
  - `HW220_00` -> `GROUND_OPENGUARDCLINCH` (voltar da rubber guard para guarda fechada)
- **Do S-Mount / Salaverry (`GROUND_SALLAVERYCLINCH`):**
  - `HX222_00` -> `GROUND_BACKSIDECTRL` (`inverts_role`, escape por baixo indo às costas/tartaruga)
- **Do Cem-Quilos (`GROUND_SIDECTRL`):**
  - `HG226_00` -> `NEUTRAL` (`inverts_role`, levantada técnica do 100 kg para em pé)
- **Do Front Headlock (`GROUND_SPRAWLNORMAL`):**
  - `HR223_00` -> `GROUND_SIDECTRL` (`inverts_role`, raspagem/giro por baixo no sprawl caindo por cima no 100 kg)
- **Da Guarda Aberta (`GROUND_OPENGUARD`, retida por erro de pose `0,407 m` > `0,30 m`):**
  - `HA224_00` -> `NEUTRAL` (levantada técnica por baixo na guarda aberta).

#### C. Rotas já mescladas em `OriginalRoutes.merge()`, mas descartadas por `ControlScheme.layout()` (42 arestas!)
Em `godot/arena/control_scheme.gd`, o agrupamento deduplica movimentos pelo estado de destino (`duplicate_dest_in_group`) ou por colisão com `escape` (`duplicates_escape`), descartando **42 clipes** mesmo quando um deles **inverte o papel (`then` diferente)** ou é uma chave distinta:
- **Inversões de papel / raspagens engolidas pela deduplicação de destino:**
  - `CLINCH_MUE` (B): `CA512_00 -> CLINCH_MUE (then=A)` (virar o pummeling do plum para ficar em vantagem!) e `CA511_00 -> CLINCH_L_SCT (then=A)`
  - `CLINCH_D_UNDER` (B): `CD512_00 -> CLINCH_D_UNDER (then=A)` e `CD514_00 -> CLINCH_L_SCT (then=A)`
  - `CLINCH_L_SCT` (B): `CB511_00 -> CLINCH_OVERUNDER (then=A)`
  - `CLINCH_BODYLOCK` (B): `CG510_00 -> CLINCH_OVERUNDER (then=A)`
  - `GROUND_HALFGUARD` (B): `HD224_00 -> GROUND_HALFGUARD (then=A)` (raspagem de meia-guarda caindo por cima na meia!)
  - `GROUND_SIDECTRL` (B): `HG221_00 -> GROUND_HALFGUARDCLINCH`, `HG223_00 -> GROUND_OPENGUARDCLINCH`, `HG224_00 -> GROUND_BUTTERFLYGUARDCLINCH`
  - `GROUND_NORTHSOUTHNORMAL` (B): `HQ225_00 -> GROUND_SIDECTRL (then=A)` (inversão por baixo no norte-sul!)
  - `GROUND_MOUNTCLINCH` (B): `HK225_00 -> GROUND_OPENGUARDCLINCH (then=A)` (raspagem da montada colada caindo por cima na guarda fechada!)
  - `GROUND_SPRAWLNORMAL` (B): `HR222_00 -> GROUND_OPENGUARD (then=A)` (puxada/raspagem do sprawl caindo por cima na guarda!)
  - `GROUND_RUBBERGUARDCLINCH` (B): `HW222_00 -> GROUND_BACKSIDECTRL (then=A)`
  - `GROUND_BACKSIDECTRL` (B): `HT224_00 -> GROUND_SIDECTRL (then=A)`
  - `GROUND_BACKMOUNTNORMAL` / `FACEUP` / `BODYTRIANGLE` (B): `HM223_00`, `HP223_00`, `HZ223_00 -> GROUND_OPENGUARD (then=A)` (girar dentro dos ganchos caindo por cima na guarda!)
- **Finalizações descartadas por colisão de estado no `ControlScheme`:**
  - `CLINCH_L_SCT` (A): `CB800_00` (Flying Armbar — colide em `duplicate_dest_in_group` ou slot)
  - `CLINCH_OVERUNDER` (A): `CE800_00` (Kani Basami / Inside Heel Hook)
  - `GROUND_SPRAWLNORMAL` (A): `HR251_00` (Peruvian Necktie — colide com `HR250_00` por ambos apontarem para `SUBMIT_GUILLOTINE_SPRAWL`).

---

## 5. Inferências vs. Lacunas em Aberto

- **Inferências apoiadas por múltiplas observações:**
  - A condição `'K'` (`0x14`) representa variante de lado/simetria: em `0x82db0a28` ela é produzida diretamente por `*(fighter + 0x3c7c) == 1`, e as 20 linhas `'K'` de chão em `wazatbl000` preenchem exatamente chaves assimétricas de perna/braço (`HD251_00`, `HD253_00`, `HD260_00`, `HJ252_00`).
  - A família `L?031_00` / `L?032_00` / `L?070_00` em `wdat` corresponde às saídas de escape/passagem acionadas pelo desfecho do minigame em `0x82e32af8`, distintas da soltura voluntária `L?040_00`.
- **Lacunas não fechadas estaticamente:**
  - A função exata da vtable de chão (`0x82dc17e8` / `0x82dc0f98`) que escreve `param_4 = 0x14` (`'K'`) antes de `0x82d83d48` não foi decompilada nesta rodada (apenas a equivalente de clinch `0x82db0a28` e a consulta `0x82dc8048 -> 0x82dc21c8` para `'N'..'R'`).
  - Clipes com `start_error_m > 0.30` ou `end_error_m > 0.30` (como `HA224_00` e `DB250..253`) exigem validação visual no Godot para confirmar se precisam de variante de idle espelhada ou estado intermediário (oponente caído em `DOWN`).
