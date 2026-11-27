# Grafo de técnicas original — cobertura do protótipo

Gerado por `python3 -m tools.technique_coverage` a partir de
`analysis/motion_assets/grappling_catalog.json` (arestas únicas variante/início/fim) e das rotas em `godot/arena/grappling_routes.gd`.
Não edite à mão. ✅ = clipe usado em alguma rota jogável.

**229 de 423 arestas jogáveis** em 52 estados de origem.
Fora do escopo (grade, grogue/caído; decisão do operador 24/11/2026): 220 arestas.

| Estado de origem | Jogáveis | Total |
|---|---|---|
| `CLINCH_OVERUNDER` | 8 | 26 |
| `GROUND_OPENGUARD` | 17 | 26 |
| `CLINCH_D_UNDER` | 9 | 24 |
| `GROUND_MOUNT` | 12 | 22 |
| `CLINCH_BODYLOCK` | 7 | 21 |
| `NEUTRAL` | 5 | 20 |
| `GROUND_HALFGUARD` | 10 | 19 |
| `GROUND_SIDECTRL` | 9 | 19 |
| `GROUND_MOUNTCLINCH` | 13 | 18 |
| `GROUND_OPENGUARDCLINCH` | 13 | 17 |
| `GROUND_BACKSIDECTRL` | 10 | 15 |
| `CLINCH_BACK` | 5 | 13 |
| `GROUND_SPRAWLNORMAL` | 8 | 13 |
| `CLINCH_MUE` | 7 | 12 |
| `GROUND_BUTTERFLYGUARDCLINCH` | 10 | 12 |
| `GROUND_NORTHSOUTHNORMAL` | 11 | 12 |
| `CLINCH_L_SCT` | 7 | 11 |
| `GROUND_BACKMOUNTNORMAL` | 8 | 11 |
| `GROUND_HALFGUARDCLINCH` | 8 | 11 |
| `GROUND_BACKMOUNTFACEUP` | 7 | 10 |
| `GROUND_RUBBERGUARDCLINCH` | 6 | 10 |
| `GROUND_BACKMOUNTFACEUPBODYTRIANGLE` | 6 | 9 |
| `GROUND_SALLAVERYCLINCH` | 4 | 6 |
| `SUBMIT_LINEAR_ARMBAR_FROM_B` | 2 | 4 |
| `SUBMIT_LINEAR_TRIANGLECHOKE` | 2 | 4 |
| `SUBMIT_LINEAR_AMERICANA_FROM_HALFGUARD_A` | 1 | 3 |
| `SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A` | 1 | 3 |
| `SUBMIT_LINEAR_GUILLOTINECHOKE` | 1 | 3 |
| `SUBMIT_LINEAR_HOLD_ARM_TRIANGLECHOKE` | 1 | 3 |
| `SUBMIT_LINEAR_HOLD_KIMURA_FROM_HALF_GUALD` | 1 | 3 |
| `SUBMIT_LINEAR_KIMURA_FROM_HALF_GUALD_B` | 1 | 3 |
| `SUBMIT_LINEAR_KIMURA_FROM_SIDE_CONTROL_A` | 1 | 3 |
| `SUBMIT_LINEAR_OMOPLATA` | 1 | 3 |
| `SUBMIT_LINEAR_PIGGYBACKCHOKE` | 1 | 3 |
| `SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD` | 2 | 3 |
| `GROUND_CRUCIFIX` | 2 | 2 |
| `SUBMIT_LINEAR_ANACONDACHOKE` | 1 | 2 |
| `SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE` | 1 | 2 |
| `SUBMIT_LINEAR_DARCECHORKE` | 0 | 2 |
| `SUBMIT_LINEAR_GOGOPLATA_FROM_A` | 0 | 2 |
| `SUBMIT_LINEAR_GOGOPLATA_FROM_B` | 1 | 2 |
| `SUBMIT_LINEAR_HOLD_REA_NAKEDCHOKE_FACING_DOWNWARD` | 1 | 2 |
| `SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE` | 1 | 2 |
| `SUBMIT_LINEAR_KIMURA_FROM_OPEN_GUALD_B` | 1 | 2 |
| `SUBMIT_LINEAR_NORTHSOUTHCHOKE` | 1 | 2 |
| `SUBMIT_LINEAR_PERUVIANNECKTIE` | 0 | 2 |
| `SUBMIT_LINEAR_ACHILLESLOCK` | 1 | 1 |
| `SUBMIT_LINEAR_HEELHOOK` | 1 | 1 |
| `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | 0 | 1 |
| `SUBMIT_LINEAR_HOLD_KNEEBAR` | 1 | 1 |
| `SUBMIT_LINEAR_INSIDE_HEELHOOK` | 1 | 1 |
| `SUBMIT_LINEAR_TOEHOLD` | 1 | 1 |

## `CLINCH_BACK`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `13160_00` | `CLINCH_BACK` | clinch_shift |  |
|  | `CH210_01` | `CLINCH_BACK` | clinch_shift |  |
| ✅ | `CH501_00` | `CLINCH_D_UNDER` | clinch_shift |  |
| ✅ | `CH510_00` | `CLINCH_D_UNDER` | clinch_shift |  |
| ✅ | `CH511_01` | `CLINCH_BACK` | clinch_shift |  |
|  | `13131_00` | `SUBMIT_LINEAR_HOLD_KNEEBAR` | submission_linear | sim |
| ✅ | `CH750_00` | `SUBMIT_LINEAR_PIGGYBACKCHOKE` | submission_linear |  |
|  | `13100_00` | `GROUND_BACKSIDECTRL` | takedown |  |
|  | `13101_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `13102_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `13130_00` | `GROUND_MOUNTCLINCH` | takedown | sim |
|  | `13132_00` | `GROUND_SIDECTRL` | takedown | sim |
| ✅ | `CH502_00` | `GROUND_BACKSIDECTRL` | takedown |  |

## `CLINCH_BODYLOCK`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `14160_00` | `CLINCH_BODYLOCK` | clinch_shift |  |
|  | `14161_00` | `CLINCH_BODYLOCK` | clinch_shift |  |
|  | `14162_00` | `CLINCH_BODYLOCK` | clinch_shift |  |
|  | `14260_00` | `CLINCH_BODYLOCK` | clinch_shift |  |
|  | `14261_00` | `CLINCH_BODYLOCK` | clinch_shift |  |
| ✅ | `CG510_00` | `CLINCH_OVERUNDER` | clinch_shift | sim |
| ✅ | `CG511_00` | `CLINCH_OVERUNDER` | clinch_shift | sim |
| ✅ | `CG513_00` | `CLINCH_L_SCT` | clinch_shift | sim |
| ✅ | `CG514_00` | `CLINCH_L_SCT` | clinch_shift | sim |
|  | `14100_00` | `GROUND_OPENGUARDCLINCH` | takedown | sim |
| ✅ | `14101_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `14102_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `14103_00` | `GROUND_HALFGUARDCLINCH` | takedown |  |
|  | `14104_00` | `GROUND_HALFGUARDCLINCH` | takedown |  |
|  | `14131_00` | `GROUND_MOUNT` | takedown | sim |
|  | `14132_00` | `GROUND_MOUNT` | takedown | sim |
|  | `14200_00` | `GROUND_SIDECTRL` | takedown | sim |
|  | `14201_00` | `GROUND_SIDECTRL` | takedown | sim |
| ✅ | `14230_00` | `GROUND_BACKSIDECTRL` | takedown |  |
|  | `14231_00` | `GROUND_BACKSIDECTRL` | takedown |  |
| ✅ | `CG501_00` | `GROUND_OPENGUARD` | takedown |  |

## `CLINCH_D_UNDER`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `11661_00` | `CLINCH_D_UNDER` | clinch_shift |  |
|  | `11663_00` | `CLINCH_D_UNDER` | clinch_shift |  |
|  | `11664_00` | `CLINCH_D_UNDER` | clinch_shift |  |
|  | `11760_00` | `CLINCH_D_UNDER` | clinch_shift |  |
|  | `11761_00` | `CLINCH_D_UNDER` | clinch_shift |  |
|  | `11762_00` | `CLINCH_D_UNDER` | clinch_shift |  |
| ✅ | `CD501_00` | `CLINCH_BODYLOCK` | clinch_shift |  |
| ✅ | `CD502_00` | `CLINCH_BACK` | clinch_shift |  |
| ✅ | `CD510_00` | `CLINCH_OVERUNDER` | clinch_shift | sim |
| ✅ | `CD511_00` | `CLINCH_OVERUNDER` | clinch_shift | sim |
| ✅ | `CD512_00` | `CLINCH_D_UNDER` | clinch_shift | sim |
| ✅ | `CD513_00` | `CLINCH_L_SCT` | clinch_shift | sim |
| ✅ | `CD514_00` | `CLINCH_L_SCT` | clinch_shift | sim |
| ✅ | `11601_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `11603_00` | `GROUND_SIDECTRL` | takedown |  |
| ✅ | `11604_00` | `GROUND_OPENGUARDCLINCH` | takedown | sim |
|  | `11631_00` | `GROUND_MOUNT` | takedown | sim |
|  | `11633_00` | `GROUND_MOUNT` | takedown | sim |
|  | `11700_00` | `GROUND_SIDECTRL` | takedown | sim |
|  | `11701_00` | `GROUND_SIDECTRL` | takedown | sim |
|  | `11702_00` | `GROUND_SIDECTRL` | takedown | sim |
|  | `11730_00` | `GROUND_BACKSIDECTRL` | takedown |  |
|  | `11731_00` | `GROUND_BACKSIDECTRL` | takedown |  |
|  | `11732_00` | `GROUND_SIDECTRL` | takedown |  |

## `CLINCH_L_SCT`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `10660_00` | `CLINCH_L_SCT` | clinch_shift |  |
|  | `10661_00` | `CLINCH_L_SCT` | clinch_shift |  |
| ✅ | `CB501_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
| ✅ | `CB502_00` | `CLINCH_MUE` | clinch_shift |  |
| ✅ | `CB511_00` | `CLINCH_OVERUNDER` | clinch_shift | sim |
| ✅ | `CB512_00` | `CLINCH_MUE` | clinch_shift | sim |
| ✅ | `CB800_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `CB810_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `10600_00` | `GROUND_OPENGUARDCLINCH` | takedown | sim |
|  | `10601_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `10631_00` | `GROUND_BACKSIDECTRL` | takedown | sim |

## `CLINCH_MUE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `10300_00` | `CLINCH_MUE` | clinch_shift |  |
|  | `10301_00` | `CLINCH_MUE` | clinch_shift |  |
|  | `10360_00` | `CLINCH_MUE` | clinch_shift |  |
|  | `10361_00` | `CLINCH_MUE` | clinch_shift |  |
|  | `10362_00` | `CLINCH_MUE` | clinch_shift |  |
| ✅ | `CA510_00` | `CLINCH_L_SCT` | clinch_shift | sim |
| ✅ | `CA511_00` | `CLINCH_L_SCT` | clinch_shift | sim |
| ✅ | `CA512_00` | `CLINCH_MUE` | clinch_shift | sim |
| ✅ | `CA513_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
| ✅ | `CA514_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
| ✅ | `CA750_00` | `SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE` | submission_linear |  |
| ✅ | `10302_00` | `GROUND_OPENGUARDCLINCH` | takedown | sim |

## `CLINCH_OVERUNDER`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `12161_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
|  | `12163_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
|  | `12165_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
|  | `12166_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
|  | `12167_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
|  | `12168_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
|  | `12169_00` | `CLINCH_OVERUNDER` | clinch_shift |  |
| ✅ | `CE501_00` | `CLINCH_L_SCT` | clinch_shift |  |
| ✅ | `CE502_00` | `CLINCH_D_UNDER` | clinch_shift |  |
| ✅ | `CE511_00` | `CLINCH_L_SCT` | clinch_shift | sim |
| ✅ | `CE512_00` | `CLINCH_D_UNDER` | clinch_shift | sim |
| ✅ | `CE800_00` | `SUBMIT_LINEAR_INSIDE_HEELHOOK` | submission_linear |  |
| ✅ | `CE810_00` | `SUBMIT_LINEAR_INSIDE_HEELHOOK` | submission_linear |  |
| ✅ | `12101_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `12103_00` | `GROUND_SIDECTRL` | takedown |  |
| ✅ | `12105_00` | `GROUND_OPENGUARDCLINCH` | takedown | sim |
|  | `12110_00` | `GROUND_HALFGUARD` | takedown |  |
|  | `12111_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `12112_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `12113_00` | `GROUND_SIDECTRL` | takedown |  |
|  | `12131_00` | `GROUND_BACKSIDECTRL` | takedown | sim |
|  | `12133_00` | `GROUND_BACKSIDECTRL` | takedown | sim |
|  | `12137_00` | `GROUND_SIDECTRL` | takedown | sim |
|  | `12138_00` | `GROUND_MOUNT` | takedown | sim |
|  | `12139_00` | `GROUND_BACKSIDECTRL` | takedown | sim |
|  | `12140_00` | `GROUND_BACKSIDECTRL` | takedown | sim |

## `GROUND_BACKMOUNTFACEUP`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HP201_00` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
| ✅ | `HP202_00` | `GROUND_MOUNT` | ground_transition |  |
| ✅ | `HP203_00` | `GROUND_BACKMOUNTFACEUPBODYTRIANGLE` | ground_transition |  |
| ✅ | `HP220_00` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
|  | `HP222_01` | `GROUND_BACKMOUNTFACEUP` | ground_transition |  |
| ✅ | `HP223_00` | `GROUND_OPENGUARD` | ground_transition | sim |
|  | `34600_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `HP250_00` | `SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD` | submission_linear |  |
|  | `HP251_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
| ✅ | `HP252_00` | `SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE` | submission_linear |  |

## `GROUND_BACKMOUNTFACEUPBODYTRIANGLE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HZ201_00` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
| ✅ | `HZ202_00` | `GROUND_MOUNT` | ground_transition |  |
| ✅ | `HZ220_00` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
|  | `HZ222_01` | `GROUND_BACKMOUNTFACEUPBODYTRIANGLE` | ground_transition |  |
| ✅ | `HZ223_00` | `GROUND_OPENGUARD` | ground_transition | sim |
|  | `39100_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `HZ250_00` | `SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD` | submission_linear |  |
|  | `HZ251_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
| ✅ | `HZ252_00` | `SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE` | submission_linear |  |

## `GROUND_BACKMOUNTNORMAL`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HM200_00` | `GROUND_BACKSIDECTRL` | ground_transition |  |
| ✅ | `HM201_00` | `GROUND_BACKSIDECTRL` | ground_transition |  |
| ✅ | `HM222_01` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
| ✅ | `HM223_00` | `GROUND_OPENGUARD` | ground_transition | sim |
| ✅ | `HM220_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
| ✅ | `HM221_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
|  | `33700_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
|  | `33701_00` | `SUBMIT_LINEAR_PIGGYBACKCHOKE` | submission_linear |  |
| ✅ | `HM250_00` | `SUBMIT_LINEAR_HOLD_REA_NAKEDCHOKE_FACING_DOWNWARD` | submission_linear |  |
|  | `HM251_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
| ✅ | `HM252_00` | `SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE` | submission_linear |  |

## `GROUND_BACKSIDECTRL`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HT200_00` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
| ✅ | `HT201_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HT202_00` | `GROUND_BACKMOUNTFACEUP` | ground_transition |  |
| ✅ | `HT203_00` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
| ✅ | `HT205_00` | `GROUND_CRUCIFIX` | ground_transition |  |
|  | `HT220_00` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
| ✅ | `HT221_00` | `GROUND_OPENGUARD` | ground_transition |  |
| ✅ | `HT222_01` | `GROUND_BACKSIDECTRL` | ground_transition |  |
| ✅ | `HT224_00` | `GROUND_SIDECTRL` | ground_transition | sim |
|  | `36700_00` | `SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD` | submission_linear |  |
|  | `36701_00` | `SUBMIT_LINEAR_PIGGYBACKCHOKE` | submission_linear |  |
| ✅ | `HT250_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `HT251_00` | `SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD` | submission_linear |  |
|  | `HT252_00` | `SUBMIT_LINEAR_PERUVIANNECKTIE` | submission_linear |  |
|  | `HT253_00` | `SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE` | submission_linear |  |

## `GROUND_BUTTERFLYGUARDCLINCH`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HV201_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HV202_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HV205_01` | `GROUND_BUTTERFLYGUARDCLINCH` | ground_transition |  |
|  | `HV220_00` | `GROUND_OPENGUARDCLINCH` | ground_transition |  |
|  | `HV221_00` | `GROUND_OPENGUARDCLINCH` | ground_transition |  |
| ✅ | `HV222_01` | `GROUND_BUTTERFLYGUARDCLINCH` | ground_transition |  |
| ✅ | `HV223_01` | `GROUND_BUTTERFLYGUARDCLINCH` | ground_transition |  |
| ✅ | `HV200_00` | `GROUND_OPENGUARD` | posture_change |  |
| ✅ | `HV203_00` | `GROUND_SIDECTRL` | posture_change |  |
| ✅ | `HV204_00` | `GROUND_SIDECTRL` | posture_change |  |
| ✅ | `HV260_00` | `SUBMIT_LINEAR_TRIANGLECHOKE` | submission_linear |  |
| ✅ | `HV261_00` | `SUBMIT_LINEAR_GOGOPLATA_FROM_B` | submission_linear |  |

## `GROUND_CRUCIFIX`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `GC220_00` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
| ✅ | `GC222_00` | `GROUND_SIDECTRL` | ground_transition | sim |

## `GROUND_HALFGUARD`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HD201_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HD203_00` | `GROUND_MOUNT` | ground_transition |  |
|  | `HD221_01` | `GROUND_HALFGUARD` | ground_transition |  |
| ✅ | `HD222_00` | `GROUND_OPENGUARD` | ground_transition |  |
|  | `HD223_00` | `GROUND_SIDECTRL` | ground_transition | sim |
| ✅ | `HD224_00` | `GROUND_HALFGUARD` | ground_transition | sim |
|  | `HD500_00` | `GROUND_HALFGUARD` | ground_transition |  |
|  | `HD510_00` | `GROUND_HALFGUARD` | ground_transition |  |
| ✅ | `HD202_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
| ✅ | `HD220_00` | `GROUND_HALFGUARDCLINCH` | posture_change |  |
|  | `HD262_00` | `GROUND_HALFGUARDCLINCH` | posture_change | sim |
| ✅ | `HD263_00` | `GROUND_HALFGUARDCLINCH` | posture_change | sim |
|  | `29700_00` | `SUBMIT_LINEAR_ACHILLESLOCK` | submission_linear |  |
| ✅ | `HD250_00` | `SUBMIT_LINEAR_HOLD_KIMURA_FROM_HALF_GUALD` | submission_linear |  |
|  | `HD251_00` | `SUBMIT_LINEAR_HOLD_KNEEBAR` | submission_linear |  |
| ✅ | `HD252_00` | `SUBMIT_LINEAR_AMERICANA_FROM_HALFGUARD_A` | submission_linear |  |
|  | `HD253_00` | `SUBMIT_LINEAR_TOEHOLD` | submission_linear |  |
|  | `HD260_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `HD261_00` | `SUBMIT_LINEAR_KIMURA_FROM_HALF_GUALD_B` | submission_linear |  |

## `GROUND_HALFGUARDCLINCH`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HE202_00` | `GROUND_MOUNTCLINCH` | ground_transition |  |
|  | `HE221_01` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HE222_00` | `GROUND_OPENGUARDCLINCH` | ground_transition |  |
| ✅ | `HE223_00` | `GROUND_BUTTERFLYGUARDCLINCH` | ground_transition |  |
|  | `HE224_00` | `GROUND_HALFGUARDCLINCH` | ground_transition | sim |
| ✅ | `HE200_00` | `GROUND_HALFGUARD` | posture_change |  |
| ✅ | `HE201_00` | `GROUND_SIDECTRL` | posture_change |  |
|  | `HE220_00` | `GROUND_HALFGUARD` | posture_change |  |
| ✅ | `HE250_00` | `SUBMIT_LINEAR_HOLD_KIMURA_FROM_HALF_GUALD` | submission_linear |  |
| ✅ | `HE251_00` | `SUBMIT_LINEAR_AMERICANA_FROM_HALFGUARD_A` | submission_linear |  |
| ✅ | `HE260_00` | `SUBMIT_LINEAR_KIMURA_FROM_HALF_GUALD_B` | submission_linear |  |

## `GROUND_MOUNT`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `HJ226_00` | `NEUTRAL` | escape | sim |
| ✅ | `HJ201_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HJ202_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HJ221_00` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
| ✅ | `HJ222_00` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
| ✅ | `HJ223_00` | `GROUND_HALFGUARD` | ground_transition |  |
| ✅ | `HJ224_00` | `GROUND_HALFGUARD` | ground_transition |  |
|  | `HJ227_01` | `GROUND_MOUNT` | ground_transition |  |
|  | `HJ228_00` | `GROUND_OPENGUARD` | ground_transition | sim |
|  | `HJ500_00` | `GROUND_MOUNT` | ground_transition |  |
|  | `HJ510_00` | `GROUND_MOUNT` | ground_transition |  |
| ✅ | `HJ204_00` | `GROUND_SALLAVERYCLINCH` | posture_change |  |
| ✅ | `HJ205_00` | `GROUND_SALLAVERYCLINCH` | posture_change |  |
| ✅ | `HJ220_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
|  | `HJ225_00` | `GROUND_BUTTERFLYGUARDCLINCH` | posture_change |  |
|  | `HJ229_00` | `GROUND_OPENGUARDCLINCH` | posture_change | sim |
| ✅ | `HJ260_00` | `GROUND_MOUNTCLINCH` | posture_change | sim |
|  | `32200_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
|  | `32201_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
| ✅ | `HJ250_00` | `SUBMIT_LINEAR_HOLD_ARM_TRIANGLECHOKE` | submission_linear |  |
| ✅ | `HJ251_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
|  | `HJ252_00` | `SUBMIT_LINEAR_GOGOPLATA_FROM_A` | submission_linear |  |

## `GROUND_MOUNTCLINCH`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HK203_01` | `GROUND_MOUNTCLINCH` | ground_transition |  |
| ✅ | `HK220_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HK221_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HK224_00` | `GROUND_OPENGUARDCLINCH` | ground_transition | sim |
| ✅ | `HK225_00` | `GROUND_OPENGUARDCLINCH` | ground_transition | sim |
|  | `HK226_00` | `GROUND_OPENGUARDCLINCH` | ground_transition | sim |
|  | `HK227_00` | `GROUND_OPENGUARDCLINCH` | ground_transition | sim |
|  | `HK228_00` | `GROUND_OPENGUARDCLINCH` | ground_transition | sim |
| ✅ | `HK200_00` | `GROUND_MOUNT` | posture_change |  |
| ✅ | `HK201_00` | `GROUND_SIDECTRL` | posture_change |  |
| ✅ | `HK202_00` | `GROUND_SIDECTRL` | posture_change |  |
| ✅ | `HK204_00` | `GROUND_MOUNT` | posture_change |  |
| ✅ | `HK222_00` | `GROUND_BACKMOUNTNORMAL` | posture_change |  |
| ✅ | `HK223_00` | `GROUND_BACKMOUNTNORMAL` | posture_change |  |
|  | `32600_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
|  | `32601_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `HK250_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
| ✅ | `HK251_00` | `SUBMIT_LINEAR_HOLD_ARM_TRIANGLECHOKE` | submission_linear |  |

## `GROUND_NORTHSOUTHNORMAL`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HQ200_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HQ201_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HQ220_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HQ221_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HQ222_00` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
| ✅ | `HQ223_00` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
| ✅ | `HQ224_00` | `GROUND_SIDECTRL` | ground_transition | sim |
| ✅ | `HQ225_00` | `GROUND_SIDECTRL` | ground_transition | sim |
| ✅ | `HQ202_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
| ✅ | `HQ203_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
| ✅ | `HQ250_00` | `SUBMIT_LINEAR_NORTHSOUTHCHOKE` | submission_linear |  |
|  | `HQ251_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |

## `GROUND_OPENGUARD`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HA224_00` | `NEUTRAL` | escape | sim |
| ✅ | `HA200_00` | `GROUND_HALFGUARD` | ground_transition |  |
| ✅ | `HA201_00` | `GROUND_HALFGUARD` | ground_transition |  |
| ✅ | `HA202_00` | `GROUND_SIDECTRL` | ground_transition |  |
|  | `HA203_00` | `GROUND_SIDECTRL` | ground_transition |  |
|  | `HA222_01` | `GROUND_OPENGUARD` | ground_transition |  |
|  | `HA223_01` | `GROUND_OPENGUARD` | ground_transition |  |
|  | `HA500_00` | `GROUND_OPENGUARD` | ground_transition |  |
|  | `HA510_00` | `GROUND_OPENGUARD` | ground_transition |  |
| ✅ | `HA206_00` | `GROUND_HALFGUARDCLINCH` | posture_change |  |
| ✅ | `HA207_00` | `GROUND_HALFGUARDCLINCH` | posture_change |  |
| ✅ | `HA220_00` | `GROUND_OPENGUARDCLINCH` | posture_change |  |
| ✅ | `HA221_00` | `GROUND_OPENGUARDCLINCH` | posture_change |  |
| ✅ | `HA264_00` | `GROUND_OPENGUARDCLINCH` | posture_change | sim |
|  | `28200_00` | `SUBMIT_LINEAR_ACHILLESLOCK` | submission_linear |  |
|  | `28201_00` | `SUBMIT_LINEAR_ACHILLESLOCK` | submission_linear |  |
| ✅ | `HA250_00` | `SUBMIT_LINEAR_HOLD_KNEEBAR` | submission_linear |  |
| ✅ | `HA253_00` | `SUBMIT_LINEAR_HEELHOOK` | submission_linear |  |
| ✅ | `HA254_00` | `SUBMIT_LINEAR_ACHILLESLOCK` | submission_linear |  |
| ✅ | `HA255_00` | `SUBMIT_LINEAR_TOEHOLD` | submission_linear |  |
| ✅ | `HA260_00` | `SUBMIT_LINEAR_KIMURA_FROM_OPEN_GUALD_B` | submission_linear |  |
| ✅ | `HA261_00` | `SUBMIT_LINEAR_OMOPLATA` | submission_linear |  |
| ✅ | `HA262_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
| ✅ | `HA263_00` | `SUBMIT_LINEAR_TRIANGLECHOKE` | submission_linear |  |
|  | `HA265_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
|  | `HA266_00` | `SUBMIT_LINEAR_TRIANGLECHOKE` | submission_linear |  |

## `GROUND_OPENGUARDCLINCH`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HB200_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HB201_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HB203_01` | `GROUND_OPENGUARDCLINCH` | ground_transition |  |
| ✅ | `HB220_00` | `GROUND_RUBBERGUARDCLINCH` | ground_transition |  |
| ✅ | `HB221_00` | `GROUND_RUBBERGUARDCLINCH` | ground_transition |  |
|  | `HB224_01` | `GROUND_OPENGUARDCLINCH` | ground_transition |  |
|  | `HB225_01` | `GROUND_OPENGUARDCLINCH` | ground_transition |  |
| ✅ | `HB202_00` | `GROUND_OPENGUARD` | posture_change |  |
| ✅ | `HB204_00` | `GROUND_SIDECTRL` | posture_change |  |
| ✅ | `HB205_00` | `GROUND_SIDECTRL` | posture_change |  |
|  | `HB222_00` | `GROUND_OPENGUARD` | posture_change |  |
|  | `HB223_00` | `GROUND_OPENGUARD` | posture_change |  |
| ✅ | `HB226_00` | `GROUND_SIDECTRL` | posture_change | sim |
| ✅ | `HB227_00` | `GROUND_SIDECTRL` | posture_change | sim |
| ✅ | `HB260_00` | `SUBMIT_LINEAR_KIMURA_FROM_OPEN_GUALD_B` | submission_linear |  |
| ✅ | `HB261_00` | `SUBMIT_LINEAR_TRIANGLECHOKE` | submission_linear |  |
| ✅ | `HB262_00` | `SUBMIT_LINEAR_OMOPLATA` | submission_linear |  |

## `GROUND_RUBBERGUARDCLINCH`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HW201_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
| ✅ | `HW202_00` | `GROUND_HALFGUARDCLINCH` | ground_transition |  |
|  | `HW220_00` | `GROUND_OPENGUARDCLINCH` | ground_transition |  |
|  | `HW221_01` | `GROUND_RUBBERGUARDCLINCH` | ground_transition |  |
| ✅ | `HW200_00` | `GROUND_OPENGUARD` | posture_change |  |
| ✅ | `HW222_00` | `GROUND_BACKSIDECTRL` | posture_change | sim |
|  | `HW223_00` | `GROUND_MOUNT` | posture_change | sim |
| ✅ | `HW260_00` | `SUBMIT_LINEAR_TRIANGLECHOKE` | submission_linear |  |
| ✅ | `HW261_00` | `SUBMIT_LINEAR_OMOPLATA` | submission_linear |  |
|  | `HW262_00` | `SUBMIT_LINEAR_GOGOPLATA_FROM_B` | submission_linear |  |

## `GROUND_SALLAVERYCLINCH`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `HX220_01` | `GROUND_SALLAVERYCLINCH` | ground_transition |  |
| ✅ | `HX201_00` | `GROUND_MOUNT` | posture_change |  |
| ✅ | `HX221_00` | `GROUND_SIDECTRL` | posture_change |  |
|  | `HX222_00` | `GROUND_BACKSIDECTRL` | posture_change | sim |
| ✅ | `HX250_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
| ✅ | `HX251_00` | `SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A` | submission_linear |  |

## `GROUND_SIDECTRL`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `HG226_00` | `NEUTRAL` | escape | sim |
| ✅ | `HG200_00` | `GROUND_NORTHSOUTHNORMAL` | ground_transition |  |
| ✅ | `HG203_00` | `GROUND_MOUNT` | ground_transition |  |
|  | `HG220_00` | `GROUND_NORTHSOUTHNORMAL` | ground_transition |  |
|  | `HG222_01` | `GROUND_SIDECTRL` | ground_transition |  |
|  | `HG225_00` | `GROUND_SIDECTRL` | ground_transition | sim |
|  | `HG500_00` | `GROUND_SIDECTRL` | ground_transition |  |
|  | `HG510_00` | `GROUND_SIDECTRL` | ground_transition |  |
| ✅ | `HG201_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
|  | `HG205_00` | `GROUND_MOUNTCLINCH` | posture_change |  |
| ✅ | `HG206_00` | `GROUND_SALLAVERYCLINCH` | posture_change |  |
| ✅ | `HG221_00` | `GROUND_HALFGUARDCLINCH` | posture_change |  |
| ✅ | `HG223_00` | `GROUND_OPENGUARDCLINCH` | posture_change |  |
| ✅ | `HG224_00` | `GROUND_BUTTERFLYGUARDCLINCH` | posture_change |  |
|  | `31200_00` | `SUBMIT_LINEAR_GUILLOTINECHOKE` | submission_linear |  |
|  | `31201_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |
| ✅ | `HG250_00` | `SUBMIT_LINEAR_KIMURA_FROM_SIDE_CONTROL_A` | submission_linear |  |
|  | `HG251_00` | `SUBMIT_LINEAR_HOLD_ARM_TRIANGLECHOKE` | submission_linear |  |
| ✅ | `HG252_00` | `SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A` | submission_linear |  |

## `GROUND_SPRAWLNORMAL`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `HR200_00` | `GROUND_BACKSIDECTRL` | ground_transition |  |
| ✅ | `HR201_00` | `GROUND_BACKSIDECTRL` | ground_transition |  |
| ✅ | `HR202_00` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
| ✅ | `HR203_00` | `GROUND_BACKMOUNTNORMAL` | ground_transition |  |
|  | `HR221_01` | `GROUND_SPRAWLNORMAL` | ground_transition |  |
| ✅ | `HR222_00` | `GROUND_OPENGUARD` | ground_transition | sim |
|  | `HR223_00` | `GROUND_SIDECTRL` | ground_transition | sim |
| ✅ | `HR220_00` | `GROUND_OPENGUARDCLINCH` | posture_change |  |
|  | `35700_00` | `SUBMIT_LINEAR_GUILLOTINECHOKE` | submission_linear |  |
|  | `35701_00` | `SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE` | submission_linear |  |
| ✅ | `HR250_00` | `SUBMIT_LINEAR_GUILLOTINECHOKE` | submission_linear |  |
| ✅ | `HR251_00` | `SUBMIT_LINEAR_ANACONDACHOKE` | submission_linear |  |
|  | `HR252_00` | `SUBMIT_LINEAR_PERUVIANNECKTIE` | submission_linear |  |

## `NEUTRAL`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `ED530_00` | `CLINCH_L_SCT` | stand_to_clinch |  |
|  | `ED531_00` | `CLINCH_L_SCT` | stand_to_clinch |  |
|  | `ED540_00` | `CLINCH_L_SCT` | stand_to_clinch |  |
|  | `ED541_00` | `CLINCH_L_SCT` | stand_to_clinch |  |
|  | `EE551_00` | `CLINCH_MUE` | stand_to_clinch |  |
|  | `EE561_00` | `CLINCH_MUE` | stand_to_clinch |  |
|  | `FB002_00` | `CLINCH_OVERUNDER` | stand_to_clinch |  |
|  | `FB005_00` | `CLINCH_L_SCT` | stand_to_clinch |  |
| ✅ | `FB052_00` | `CLINCH_OVERUNDER` | stand_to_clinch |  |
| ✅ | `FB055_00` | `CLINCH_L_SCT` | stand_to_clinch |  |
|  | `MC103_00` | `CLINCH_BACK` | stand_to_clinch |  |
| ✅ | `59000_00` | `SUBMIT_LINEAR_INSIDE_HEELHOOK` | submission_linear |  |
|  | `59001_00` | `SUBMIT_LINEAR_HEELHOOK` | submission_linear |  |
|  | `DB250_00` | `SUBMIT_LINEAR_ACHILLESLOCK` | submission_linear |  |
|  | `DB251_00` | `SUBMIT_LINEAR_HOLD_KNEEBAR` | submission_linear |  |
|  | `DB252_00` | `SUBMIT_LINEAR_HEELHOOK` | submission_linear |  |
|  | `DB253_00` | `SUBMIT_LINEAR_TOEHOLD` | submission_linear |  |
|  | `MC102_00` | `SUBMIT_LINEAR_GUILLOTINECHOKE` | submission_linear |  |
| ✅ | `MC101_00` | `GROUND_SPRAWLNORMAL` | takedown |  |
| ✅ | `MD100_00` | `GROUND_SIDECTRL` | takedown |  |

## `SUBMIT_LINEAR_ACHILLESLOCK`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `LQ060_00` | `SUBMIT_LINEAR_HEELHOOK` | submission_linear |  |

## `SUBMIT_LINEAR_AMERICANA_FROM_HALFGUARD_A`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LW031_00` | `GROUND_HALFGUARD` | submission_linear | sim |
| ✅ | `LW040_00` | `GROUND_HALFGUARDCLINCH` | submission_linear |  |
|  | `LW070_00` | `GROUND_SIDECTRL` | submission_linear |  |

## `SUBMIT_LINEAR_AMERICANA_FROM_SIDECONTROL_A`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LX031_00` | `GROUND_HALFGUARD` | submission_linear | sim |
| ✅ | `LX040_00` | `GROUND_SIDECTRL` | submission_linear |  |
|  | `LX070_00` | `GROUND_MOUNT` | submission_linear |  |

## `SUBMIT_LINEAR_ANACONDACHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LT031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
| ✅ | `LT040_00` | `GROUND_SPRAWLNORMAL` | submission_linear |  |

## `SUBMIT_LINEAR_ARMBAR_FROM_B`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LH031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
|  | `LH032_00` | `GROUND_SIDECTRL` | submission_linear | sim |
| ✅ | `LH040_00` | `GROUND_OPENGUARD` | submission_linear | sim |
| ✅ | `LH060_00` | `SUBMIT_LINEAR_TRIANGLECHOKE` | submission_linear |  |

## `SUBMIT_LINEAR_ARMTRAPREARNAKEDCHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `KE031_00` | `GROUND_OPENGUARDCLINCH` | submission_linear | sim |
| ✅ | `KE040_00` | `GROUND_BACKMOUNTFACEUP` | submission_linear |  |

## `SUBMIT_LINEAR_DARCECHORKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LU031_00` | `GROUND_HALFGUARD` | submission_linear | sim |
|  | `LU040_00` | `GROUND_HALFGUARD` | submission_linear |  |

## `SUBMIT_LINEAR_GOGOPLATA_FROM_A`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `KH031_00` | `GROUND_OPENGUARDCLINCH` | submission_linear | sim |
|  | `KH040_00` | `GROUND_MOUNTCLINCH` | submission_linear |  |

## `SUBMIT_LINEAR_GOGOPLATA_FROM_B`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LV031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
| ✅ | `LV040_00` | `GROUND_OPENGUARD` | submission_linear | sim |

## `SUBMIT_LINEAR_GUILLOTINECHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LJ031_00` | `GROUND_OPENGUARDCLINCH` | submission_linear | sim |
|  | `LJ032_00` | `GROUND_OPENGUARD` | submission_linear | sim |
| ✅ | `LJ040_00` | `GROUND_OPENGUARD` | submission_linear | sim |

## `SUBMIT_LINEAR_HEELHOOK`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `LP060_00` | `SUBMIT_LINEAR_ACHILLESLOCK` | submission_linear |  |

## `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LD031_00` | `GROUND_SIDECTRL` | submission_linear | sim |

## `SUBMIT_LINEAR_HOLD_ARM_TRIANGLECHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LC031_00` | `GROUND_HALFGUARD` | submission_linear |  |
|  | `LC040_00` | `GROUND_SIDECTRL` | submission_linear |  |
| ✅ | `LC070_00` | `GROUND_MOUNT` | submission_linear |  |

## `SUBMIT_LINEAR_HOLD_KIMURA_FROM_HALF_GUALD`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LB031_00` | `GROUND_HALFGUARD` | submission_linear | sim |
|  | `LB040_00` | `GROUND_HALFGUARDCLINCH` | submission_linear |  |
| ✅ | `LB070_00` | `GROUND_SIDECTRL` | submission_linear |  |

## `SUBMIT_LINEAR_HOLD_KNEEBAR`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `LA060_00` | `SUBMIT_LINEAR_TOEHOLD` | submission_linear |  |

## `SUBMIT_LINEAR_HOLD_REA_NAKEDCHOKE_FACING_DOWNWARD`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LE031_00` | `GROUND_OPENGUARD` | submission_linear | sim |
| ✅ | `LE040_00` | `GROUND_BACKMOUNTNORMAL` | submission_linear |  |

## `SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `KG031_00` | `GROUND_OPENGUARD` | submission_linear | sim |
| ✅ | `KG040_00` | `CLINCH_OVERUNDER` | submission_linear |  |

## `SUBMIT_LINEAR_INSIDE_HEELHOOK`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `KJ060_00` | `SUBMIT_LINEAR_HOLD_KNEEBAR` | submission_linear |  |

## `SUBMIT_LINEAR_KIMURA_FROM_HALF_GUALD_B`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LG031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
| ✅ | `LG040_00` | `GROUND_HALFGUARD` | submission_linear | sim |
|  | `LG070_00` | `GROUND_HALFGUARD` | submission_linear |  |

## `SUBMIT_LINEAR_KIMURA_FROM_OPEN_GUALD_B`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LK031_00` | `GROUND_HALFGUARD` | submission_linear | sim |
| ✅ | `LK040_00` | `GROUND_OPENGUARD` | submission_linear | sim |

## `SUBMIT_LINEAR_KIMURA_FROM_SIDE_CONTROL_A`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LL031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
| ✅ | `LL040_00` | `GROUND_SIDECTRL` | submission_linear |  |
|  | `LL060_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |

## `SUBMIT_LINEAR_NORTHSOUTHCHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LN031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
| ✅ | `LN040_00` | `GROUND_NORTHSOUTHNORMAL` | submission_linear |  |

## `SUBMIT_LINEAR_OMOPLATA`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LS031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
| ✅ | `LS060_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
|  | `LS070_00` | `GROUND_BACKSIDECTRL` | submission_linear |  |

## `SUBMIT_LINEAR_PERUVIANNECKTIE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LZ031_00` | `GROUND_OPENGUARD` | submission_linear | sim |
|  | `LZ040_00` | `GROUND_OPENGUARD` | submission_linear | sim |

## `SUBMIT_LINEAR_PIGGYBACKCHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `KF030_00` | `CLINCH_D_UNDER` | submission_linear | sim |
|  | `KF031_00` | `GROUND_OPENGUARD` | submission_linear | sim |
| ✅ | `KF040_00` | `CLINCH_BACK` | submission_linear |  |

## `SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LM031_00` | `GROUND_OPENGUARDCLINCH` | submission_linear | sim |
| ✅ | `LM040_00` | `GROUND_BACKMOUNTFACEUP` | submission_linear |  |
| ✅ | `LM060_00` | `SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` | submission_linear |  |

## `SUBMIT_LINEAR_TOEHOLD`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
| ✅ | `LR060_00` | `SUBMIT_LINEAR_HOLD_KNEEBAR` | submission_linear |  |

## `SUBMIT_LINEAR_TRIANGLECHOKE`

| | Variante | Destino | Categoria | Inverte papel |
|---|---|---|---|---|
|  | `LF031_00` | `GROUND_SIDECTRL` | submission_linear | sim |
|  | `LF032_00` | `GROUND_OPENGUARD` | submission_linear | sim |
| ✅ | `LF040_00` | `GROUND_OPENGUARD` | submission_linear | sim |
| ✅ | `LF060_00` | `SUBMIT_LINEAR_ARMBAR_FROM_B` | submission_linear |  |
