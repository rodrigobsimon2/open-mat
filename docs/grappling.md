# Primeiras evidências de grappling

## Proveniência e limites

Todos os arquivos `.c` referenciados abaixo foram produzidos pelo **REA 6.8.0
com Ghidra 12.1.3**. São pseudocódigo, não código-fonte original. As buscas
locais por strings e padrões `lis/addi` serviram apenas para selecionar trechos.
Essas buscas não são xrefs do REA e não demonstram execução.

Os recortes conservam os endereços originais, mas omitem a maioria dos
callees. Seus pontos de entrada e seeds são escolhas explícitas do analista.
Não equivalem à análise do executável completo.

## Resultados confirmados no pseudocódigo

### `0x82e02588`: nomes de resultados de ações

Arquivo: `analysis/positions_with_runtime/functions/0x82e02588.c`.
A função monta uma sequência de nomes e retorna um elemento indexado.
A ordem abaixo deriva da disposição das variáveis na pilha; o significado
exato do argumento ainda precisa ser recuperado, pois o decompilador o
associa à chamada de um auxiliar de registradores.

| Índice observado na sequência | Texto original |
| --- | --- |
| 0 | `None` |
| 1 | `ProhibitionAction` |
| 2 | `Failed_Gurd` |
| 3 | `Failed_CounterGrapple` |
| 4 | `Failed_Takedown` |
| 5 | `CounterGrapple_CatchToClince` |
| 6 | `CounterGrapple_KickCatch` |
| 7 | `CounterGrapple_KickCatchToInput` |
| 8 | `CounterGrapple_KickCut` |
| 9 | `RotAttackCatch` |
| 10 | `MajorCounterTakedown` |
| 11 | `TimeUp` |

As grafias foram preservadas. A função nomeia resultados; ela não prova
quais condições produzem cada resultado.

### `0x82e09798`: nomes de posições e apresentação

Arquivo: `analysis/positions_with_runtime/functions/0x82e09798.c`.
Contém nomes de meia-guarda, montada, costas, sprawl, butterfly e rubber guard,
incluindo variantes `Clinch`, `L`, `R`, `LR`, `A` e `B`.
O corpo combina esses nomes com formatação, coordenadas e chamadas de
apresentação. **Inferência:** trata-se de diagnóstico/apresentação das posições,
e não da implementação principal das transições.

A/B são sufixos observados; seus papéis e a simetria entre lutadores ainda
precisam de confirmação. O significado de `FU` e `BT` não foi estabelecido.

### Falso positivo descartado: `UpdateSubmission`

`analysis/submission_bootstrap/functions/0x82ad92f0.c` agrupa esse nome com
`UpdateTotalWins`, `StartDLRanking` e downloads de rankings. É uma pista de
estatística/interface, insuficiente para identificar a mecânica de finalização.

## Recursos separados para investigação

- `DAT/game_x.mpc`: contém nomes como `posTbl`, `special_pos`, `EposMv`,
  `posBackUp`, `tg_sub`, `ragd_ref` e `strike_cancel`. A leitura estruturada
  corrigiu duas strings coladas aos bytes de tamanho: os nomes reais são
  `posMv` e `IAdvTbl`, não `EposMv` e `QIAdvTbl`.
- `DAT/static_x.mpc`: contém referências textuais a restrições de pernas e
  braços em guardas e montada, incluindo `ArmCatch` e `CrossLeg`.
- `DAT/modecommon/SimulationSubmissionTable.bin`: 1.136 bytes, assinatura
  `SUB_TABL`; campos e unidades ainda desconhecidos.
- `DAT/ai/ai.pac`, `DAT/ai/ai_script.pac`, `DAT/motion/`, `DAT/eff/` e
  `DAT/sound/`: inventariados, sem conversão validada.

## Próximas verificações necessárias

Localizar os chamadores dos resultados, os consumidores de `posTbl` e
`posMv` e os leitores de `SUB_TABL`. Recuperar condições, estados, transições,
janelas de entrada e unidades de tempo antes de definir regras em Godot.
Separar regras de animações, VFX e SFX. A validação visual permanece humana.

Nos primeiros recortes, a omissão de auxiliares MSVC provocava truncamento.
A inclusão dos bytes em `0x82efc800–0x82efe7ff` eliminou esse truncamento nos
dois arquivos principais. Essa correção não resolve a ausência de VMX128 na
linguagem PowerPC padrão; avisos no restante da exportação continuam relevantes.

Evidência do recorte corrigido: `analysis/evidence/positions_runtime_export.stdout.json`.
Mapeamento e hash: `analysis/evidence/positions_runtime_carrier_mapping.json`.

## Índices de posições e contexto de transição

`analysis/evidence/grappling_position_labels.derived.json` registra 65 nomes,
os índices derivados da disposição na pilha e as linhas de origem. Exemplos:
`0 = OpenGuard_A`, `22 = Mount_A`, `26 = BackMount_A`, `42 = Sprawl_A`,
`64 = Stand`. São índices usados pelo painel, não declarações de enums originais.

No recorte, a variável base vem do global `0x835331a0`. O código de formatação
associa os seguintes offsets relativos a essa base:

| Offset | Observação no pseudocódigo |
| --- | --- |
| `+0x64` | Índice exibido como `Target Position` |
| `+0x68` | Índice exibido como `Now Position` |
| `+0x08` | Seleciona apresentação de transição/defesa |
| `+0x38` | Valor 3 seleciona `Reversal Success!` |
| `+0x3c` | Valor formatado em segundos como `Attainment` |
| `+0x40` | Valor formatado em segundos junto a pontos |
| `+0x44` | Inteiro exibido como pontos nesse caminho |

A função `0x82748e70`, no export geral, escreve `0x42700000` em `0x833c80f8`.
Interpretado como IEEE-754 float32, é `60.0`. O painel divide os valores de tempo
por esse global. **Inferência:** uma base nominal de 60 unidades por segundo.
O valor no arquivo de memória é zero antes da inicialização; não foi observada
execução e ainda precisamos procurar outras escritas antes de fixar a unidade.

## Catálogo reproduzível de recursos MPC

O leitor `tools/mpc_catalog.py` valida registros de 40 bytes, offsets relativos,
unidades de alocação de 32 bytes, limites físicos e ciclos no diretório.
O formato foi confrontado com o script [UFC3 de Luigi Auriemma](https://aluigi.altervista.org/bms/ufc3.bms).
Os nomes terminam no primeiro NUL: há preenchimento não nulo no nome da raiz.

```sh
python3 -m tools.mpc_catalog extracted/DAT/game_x.mpc novo_diretorio
```

Resultados desta sessão em `extracted/mpc_catalogs/`: 69 folhas de `game_x`
e 88 de `static_x`, com hashes conferidos. Folhas são recursos brutos; wrappers
`YZLI` e `MCT2` são preservados e não declarados como conteúdo decodificado.
`posTbl` tem 960 bytes, `posMv` 59.552, `posBackUp` 1.536 e `tg_sub` 480.
Os campos dessas tabelas ainda não foram interpretados. Os 116 do primeiro
word de `posTbl` não devem ser confundidos com os 65 nomes do painel.

## Continuação: criação e uso do contexto do painel

A exportação geral retomada trouxe novos vínculos estáticos para o global
`0x835331a0`, usado pelo painel de posições. Observações no pseudocódigo em
`analysis/decompiled/functions/`:

| Função | Observação |
| --- | --- |
| `0x82bdc558` | Consulta `0x8279d3b0`; conforme o resultado, chama `0x8279dd90(0xd, 1)` ou `0x8279cf88(0xd0)`. Se o resultado é não nulo, grava o retorno de `0x82e0a790` no global; caso contrário, grava zero. |
| `0x82bdc5c8` | Quando o global é zero, chama `0x82bdc558` e escreve o ponteiro recebido em `contexto + 0xc4`. A assinatura recuperada dos auxiliares ainda precisa ser conferida em assembly. |
| `0x82bdc348` | Condiciona a chamada de `0x82e0b398` ao global não nulo e a outras verificações. |
| `0x82bdc408` | Chama `0x82e0aec8` quando o global é não nulo. |
| `0x82bdc630` | Se o global é não nulo, faz chamada indireta pelo primeiro ponteiro da estrutura. |

**Inferência:** esses vínculos apontam para criação, associação e uso de um
objeto ligado ao contexto exibido. Não estabelecem que ele contenha as regras
principais de grappling. O valor `0xd0` é argumento observado, ainda sem uma
unidade ou papel confirmados. Nenhuma execução foi observada nessa continuação.

A leitura dos três destinos acrescenta observações específicas:

- `0x82e0a790` inicializa o objeto recebido, escreve `0x821565d4` no primeiro
  campo e cria estruturas nos offsets `+0xc8` e `+0xcc`. O retorno é o próprio
  ponteiro recebido, compatível com um construtor; a chamada sem parâmetro no
  chamador demonstra uma lacuna na recuperação de assinaturas.
- `0x82e0aec8` lê o ponteiro em `+0xcc` e chama `0x82e0a610` e o painel
  `0x82e09798` quando ele é não nulo. Isso liga explicitamente o objeto ao
  painel identificado anteriormente.
- `0x82e0b398` consulta o campo `+0xc`, faz escritas com valores de 0 a 4 e
  usa o objeto associado em `+0xc4`. Essa sequência pertence ao contexto do
  painel; não foi identificada como enum de posições de grappling.

O export geral de `0x82e0a610` está truncado por uma chamada marcada como
sem retorno a `0x82efc908`. Portanto, o corpo dessa função e os efeitos sobre
os campos ainda são desconhecidos. Os próximos passos são conferir os
registradores dos chamadores e repetir a leitura focada com os auxiliares
MSVC corrigidos, como no recorte `positions_with_runtime`.

## Tabelas de posição: carregador, dono e consulta (Xenon, 23/11/2026)

Todos os recortes abaixo usam REA 6.8.0 + Ghidra 12.1.3 com a linguagem
`PowerPC:BE:64:Xenon` e os mesmos analyzers desativados. Os candidatos foram
selecionados por varredura de bytes (`lis` + `addi/lwz`), que **não** é xref
do REA: `analysis/grappling_tables/scan_name_refs.py` → `name_refs.json` e
`scan_global_refs.py` → `global_refs.json`. Nenhuma execução foi observada.

### Carregador `0x82ed4f28` (recorte `loader_probe`)

Uma única função (5.024 B pela `.pdata`, ausente do export antigo) procura
cada nome `sys/*` em `game_x.mpc` (gerenciador no global `0x835749f0`, aberto
por `0x82ecf540`) e entrega o bloco a um setter:

| Recurso | Destino | Setter |
| --- | --- | --- |
| `sys/posTbl` | objeto em `0x8357498c` (0x4c B, construtor `0x82c87610`) | `0x82c87d50` |
| `sys/special_pos` | mesmo objeto | `0x82c87e18` |
| `sys/posMv` | mesmo objeto | `0x82c87fb0` |
| `sys/posBackUp` | mesmo objeto | `0x82c87ed0` |
| `sys/IAdvTbl` | objeto em `0x83574988`, condicionado a `0x82ecea88` | `0x82c36ac8` |
| `sys/tg_sub` | objeto em `0x83576ff4` | `0x82edb6b8` |

`0x82eeb758` monta duas requisições assíncronas, `modecommon/mode_common.bin`
e `modecommon/SimulationSubmissionTable.bin`, e guarda os handles em `+0xac`
e `+0xb4` de um objeto. O leitor do conteúdo `SUB_TABL` ainda não foi achado.

Evidence: `ev_b9e2561dda3ad22ccae4bc88ccd9631b94f8e687d3bd8aedcf5f832461ecbe50`
(carregador), `ev_4012ebc06c4b5e83d777e9f81708b523a1a505cd2e7882247e5aa6a17248deae`
(`game_x.mpc`) e `ev_1f35f4950306308b2c9642028ce1688049b04591774dd35310823565a232e4a9`
(`SimulationSubmissionTable`).

### Layout do dono `0x8357498c` e formatos confirmados nos arquivos

Os setters (recorte `consumers_probe`, `decompile-all`, evidence
`ev_d9054e60d484610e701a040f028b25eeb8386fb6d14677a41f2504802ae1234a`, 104 funções,
nenhum `halt_baddata`) definem os offsets do objeto e o tamanho dos registros.
As fórmulas reproduzem **exatamente** o tamanho de cada folha extraída, já
considerando o preenchimento até múltiplos de 32 B do MPC:

| Tabela | Objeto | Formato | Arquivo |
| --- | --- | --- | --- |
| `posTbl` | `+4` contagem, `+8` ponteiro | cabeçalho 0x20 (u32 contagem) + N×8 B | N=116 → 960 B ✓ |
| `special_pos` | `+0xc`, `+0x10` | u32 contagem + N×32 B | N=13 → 448 B ✓ |
| `posBackUp` | `+0x14`, `+0x18` | cabeçalho 0x20 + N×18 B | N=83 → 1536 B ✓ |
| `posMv` | `+0x1c..+0x48` | cabeçalho 0x20 (u32 nas words 1–6) + 2 lados × {16 B, 8 B, 4 B} | 2496/446, 73/10, 2496/446 → 59552 B ✓ |

Os registros de 16 B de `posMv` são `{s32 chave, char[4] código, s32, s32}`.
Os de 8 B são um índice `{char[4] código, s32 contagem}`. Para **os dois
lados**, as contagens do índice batem código a código com os registros de
16 B. `posTbl` tem 116 estados: 77 códigos de 3 caracteres (`A02`, `B06`,
`N00`, `S00`–`S27`, …) seguidos de um dígito de variante. Só 7 códigos de
`posMv` não estão em `posTbl`: `A00`, `A01`, `N06`, `O00`–`O02`, `Z99`.

Ferramenta: `tools/position_tables.py`, com testes sintéticos em
`tests/test_position_tables.py`. A saída para os dados reais está em
`analysis/grappling_tables/position_tables.json`.

### Consulta `0x82c87670` sobre `posMv`

Assinatura observada: `(dono, lado, p3, p4, chave, saída_códigos,
saída_flags, máximo)`. O lado 2 repete a consulta para 0 e 1. Os consumidores
em `0x82904738` usam o máximo 0x80. Para o lado pedido, a função:

1. percorre os registros de 16 B, ignorando os de código vazio, e seleciona
   aqueles cujo primeiro `s32` é igual à `chave`;
2. se o campo `+0xc` é zero, procura a mesma chave no **outro** lado. Se o
   registro de lá tem código `N00` ou `N01`, o resultado passa a ser `A06`;
   se tem `N02`, passa a ser `A07`; nos demais casos o código original é
   mantido. Um resultado `N00`–`N02` recebe flag 0, e qualquer outro, flag 1.
   Quando não há correspondência, o flag depende de `p3`/`p4` e do campo
   `+8`;
3. força o flag 1 para `A00–A03`, `B06`, `B10` e `S00–S27`, e normaliza
   `N00–N02` para `N01`;
4. acrescenta `(código, flag)` às saídas, sem duplicatas e até o máximo.

**Inferência (não confirmada):** a função devolve os códigos de posição
alcançáveis a partir de uma chave de estado. Isso é coerente com o painel
`Now Position` / `Target Position`. A `chave` é um ID empacotado (ver a seção seguinte). O significado dos lados 0/1 também é
desconhecido (atacante/defensor é apenas hipótese), assim como o dos campos
`+8`/`+0xc` e o das seções de 4 B.

Outros consumidores do dono (28 candidatos pela varredura) leem `posTbl` como
`registro = *(dono+8) + i*8`, com checagem de limite contra `*(dono+4)`. Por
exemplo `0x82902f30`, `0x829030a8`, `0x82903898` e `0x829041c8`. Os arquivos
estão em `analysis/grappling_tables/consumers_probe/functions/functions/`.

### Chave de `posMv`: ID empacotado, não hash

`0x8223a618` empacota uma string de 8 caracteres num `u32`. O pseudocódigo
vem do export antigo (`analysis/decompiled/functions/0x8223a618.c`,
linguagem genérica); é uma função folha, sem VMX128 e sem truncamento.

| Bits | Origem na string |
| --- | --- |
| 0–5, 6–11 | chars 0 e 1, base 36 (`0-9`, `A-Z`) |
| 12–15, 16–19, 20–23 | chars 2, 3, 4 (`& 0xf`) |
| 24–27, 28–31 | chars 6 e 7 (o char 5 não é armazenado) |

No ponto de chamada `0x82904738 → 0x82c87670`, a string é montada byte a
byte como `<5 chars do campo +0x10 de um registro>` + `"_10"`. As **2.942
chaves** de `posMv` desempacotam, sem exceção, no formato `XXddd_dd`
(ex.: `AA141_00 → A02`, `CA561_00 → N01`). Isso é tratado pelo
`unpack_key` em `tools/position_tables.py`, com testes. As linhas
decodificadas ficam em `position_tables.json` (`rows`).

Sufixos observados: no lado 0, `_00` 1.565, `_01` 443, `_02` 273, `_10` 59,
e outros 156; no lado 1, `_00` 368 e outros 78. No lado 0, 290 dos 1.554 IDs
apontam para mais de um código, dependendo do sufixo.

Origem do ID no jogo (pseudocódigo de `0x82904738`): o registro vem de uma
tabela de entradas de 0x20 B em `lutador + 0x7248`, localizada por nome via
`func_0x82ef17a8(DAT_83577768, nome, …)`. O nome tem marcadores nos chars
8–9 (`T2`, `U2`) e no char 10 (`'1'..'4'`, comparado com um campo de 3 bits
em `+0x18 >> 5`). **Inferência:** o ID identifica uma ação ou motion, e o
código de `posMv` é a posição resultante. Ainda não está confirmado.

`sys/wdat` contém strings com esses IDs (por exemplo `AA141`, 25 vezes),
mas a sobreposição é parcial: 789 dos 1.554 IDs do lado 0 e 131 dos 374 do
lado 1. A tabela de IDs de 5 caracteres no executável (`0x8213964c`, 91
entradas) não tem referência direta encontrada. O `DAT/motion/` não foi
extraído neste workspace.

### `posMv` liga motions a posições (`DAT/motion/`)

`DAT/motion/` foi extraído da ISO verificada por cópia de bytes, usando os
offsets de `analysis/xdvdfs_inventory.json`: 49 arquivos, 42.782.016 B.
Script: `analysis/motion_assets/extract_motion.py`; SHA-256 de cada arquivo
em `motion_manifest.json`. Nada foi modificado na ISO.

Os contêineres de motion usam uma variante de MPC com **entradas de 12 B**
(`u16 tipo, u16 contagem, char[4] nome, u32 valor`), lida por
`tools/motion_mpc.py` (testes em `tests/test_motion_mpc.py`). Os dois
`*_comp.mpc` usam o layout de 40 B do `tools/mpc_catalog.py`. Foram lidos 30
contêineres principais, com 9.712 folhas (`motion_leaves.json`); os 17 de
`CURCamera/` ficaram de fora. Os caminhos têm a forma `A/A141/00A`: ID
`AA141`, variante `00`, trilha `A`.

Cruzamento com as chaves decodificadas de `posMv` (feito localmente, sem
execução):

| Lado | IDs com motion | Chaves cuja variante existe como folha |
| --- | --- | --- |
| 0 | **1.554 / 1.554** | **2.496 / 2.496** |
| 1 | 373 / 374 (falta `8L093`) | 445 / 446 |

**Conclusão estática:** cada registro de `posMv` associa uma motion
específica (`ID_variante`) a um código de posição. Quase todas as variantes
têm folhas `A` e `B`: 1.737 das 2.496 no lado 0 e 345 das 446 no lado 1.
Algumas têm também `C`/`D`. **Hipótese:** `A`/`B` são as trilhas de cada
lutador numa animação a dois; o conteúdo das folhas ainda não foi
decodificado. Os contêineres com mais motions referenciadas são
`common_4.mpc`, `move.mpc`, `common_h.mpc` e `common_d.mpc`.

A leitura natural, ainda não confirmada em execução: ao terminar (ou
iniciar) uma motion, o jogo consulta `posMv` para saber em que posição os
lutadores ficam. Isso corresponde ao par `Now Position` / `Target Position`
do painel.

### Próximas verificações

- Ler o consumidor real da linha do tempo `YATR` (ver a seção seguinte).

## Estrutura das folhas de motion: blocos `YANM`/`YATR` (23/11/2026)

**Confirmado no código** (recorte `analysis/motion_assets/chunk_probe`,
Xenon, captura `ev_af5dcd6a…`): a tabela em `0x83322428` associa tags a ids,
`DATA 0, POF0 1, YOBJ 2, YANM 3, YATR 4, "BPE " 5, YMPC 6, POFF 7, DUMY -1`.
O leitor genérico `0x827a4b28` percorre blocos `{char[4] tag, u32 tamanho}`,
identifica a tag (`0x827a4860`), aplica a correção de ponteiros
(`0x827a48d0`) e devolve o ponteiro para os dados.

**Confirmado nos dados:** toda folha de motion é `YANM` + `POF0` + `YATR` +
`POF0`. `YATR` tem cabeçalho `{0x100, N, 0x10, 0}` e N eventos de 16 B,
`{u8 tipo, u24 quadro, s32 a, s32 b, s32 c}`. Todas as 9.712 folhas são
lidas por `tools/yanm_chunks.py` (testes em `tests/test_yanm_chunks.py`),
somando 108.237 eventos; em 9.705 os quadros estão em ordem. Contagem por
tipo em `analysis/motion_assets/yatr_summary.json`. Os mais comuns são
`0x34` (33.134), `0x12` (8.185), `0x5b`, `0x33`, `0xf4`, `0xec`, `0xe1`/`0xe2`
e `0xdf`.

**Hipótese parcial (não confirmada):** `0xfd`/`0xfe` com o mesmo `a` formam
intervalos. Nas 2.478 trilhas `A` ligadas ao `posMv` houve 613 pares (mediana
de 15 quadros, mínimo 2, máximo 143), mas também 338 `fd` sem fechamento e
53 `fe` sem abertura. Isso não basta para chamá-los de janelas de entrada.
`0xdf` aparece em 2.113 dessas trilhas, em geral no último quadro
(candidato a marcador de fim).

**Pistas descartadas:** a tabela de 257 ponteiros em `0x821044d8` é uma
vtable (construtor `0x82980508`, destrutor `0x829805a8`), não um despacho
por tipo de evento. Entre os 43 chamadores do leitor de blocos (recorte
`callers_probe`), o principal candidato `0x82ed7eb0` é um carregador de
recursos comuns, não o leitor de motions.

## Tabela de técnicas `sys/wtbp` ("waza", 23/11/2026)

**Origem no código** (recorte `analysis/motion_assets/motiondb_probe`, Xenon,
captura `ev_bbd1cb2e…`): o banco `0x83577768`, usado na busca do ID de motion
em `0x82904738`, é criado no carregador `0x82ed4f28` a partir de `sys/wtbp`
(string `0x8215ea44`, leitor `0x827a8198`). `sys/wdat` vai cru para
`0x8357776c`, e `sys/wtbrp` para `0x83577be0`. As buscas `0x82ef17a8` e
`0x82ef1738` são **buscas binárias** sobre `{u32 contagem}` + entradas de
0x20 B, com chave de 6 caracteres (`u32` + `u16`).

Outras funções do mesmo recorte (`analysis/motion_assets/wazatbl_probe`,
captura `ev_34923e1f…`):
- `0x82ef1a10` resolve entradas com `?` copiando campos de outra entrada,
  uma espécie de herança;
- `0x82ef1818` procura essa entrada vizinha;
- `0x82ef1268` converte trincas de caracteres alfanuméricos em números.

**Formato nos dados** (`tools/waza_table.py`, testes em
`tests/test_waza_table.py`): `wtbp` indexa 201 arquivos `wazatblNNN.bin`
("waza" 技 = técnica, em japonês). Cada arquivo é `YZLI` + tamanho em
little-endian + zlib; os 201 descomprimem no tamanho declarado. A tabela
descomprimida tem `u32 N` e N linhas ASCII de 24 B, `{chave[8], campo_b[8],
campo_c[6], 2×NUL}`, com `?` como curinga. Ao todo são 65.834 linhas, em
`analysis/motion_assets/waza_tables.json`; 5 arquivos estão vazios.

Em `wazatbl000` (13.734 linhas, chaves ordenadas):
- `chave[:4]` é um código de `posTbl` em 8.642 linhas (ex.: `A070`, `C070`).
  Os 4 caracteres seguintes (`d493`, `f0??`) têm significado desconhecido;
  podem ser comando ou condição;
- `campo_b` é `????????` em 10.634 linhas; quando preenchido, começa com
  códigos no estilo de `posTbl` (`A020…`);
- `campo_c[:5]` existe como motion em 3.116 linhas (ex.: `D0704`); as outras
  são numéricas (`010010`…) ou `000000`.

**Hipótese:** é a tabela que liga "estado de posição + entrada/condição" a uma
técnica ou motion. O significado dos campos ainda **não** está estabelecido.
A conversão de 24 B para as entradas de 0x20 B consultadas em tempo de
execução não foi localizada.

### Montagem da tabela de técnicas de cada lutador

Recortes `analysis/motion_assets/convert_probe` (captura `ev_266a0423…`) e
`motiondb_probe`, ambos com a linguagem Xenon:

- `0x82b9f448` grava `lutador + 0x7248` com o retorno de
  `0x82ef3920(banco 0x83577768, &lutador[0x7248], 0x83408e60 + i*0x2c0)`;
- `0x82ef3920` percorre **0x200 posições de técnica** do registro do lutador
  (um byte de nível por posição; a área `0x83408e60` é zerada no executável e
  preenchida em tempo de execução). Para cada posição ativa, consulta
  `0x83577bac` e `0x83577ba8` e sobrescreve uma entrada de 0x20 B da tabela:
  `+0` chave de 6 caracteres, `+8` ID de motion de 6 caracteres, `+0xe` `'0'`,
  `+0xf` nível em ASCII e `+0x1c` ponteiro para o registro de `wdat` do ID
  (`0x82ef2aa8`);
- `0x82b9f320` chama depois `0x82ef1a10`, que resolve os curingas `?`.

As tabelas auxiliares vêm de `static_x.mpc`, carregadas por `0x82ed7eb0`:
`sys/careermove` → `0x83577bac` e `sys/tmlist` → `0x83577ba8`; há também
`sys/p_act_tbl`.

- `careermove` (18.784 B): cabeçalho `"Move"`, 0x197 = 407 registros. Os
  nomes estão em hash; há valores `100/200/300`, possivelmente custos por
  nível (hipótese).
- `tmlist` (40.640 B): 0x69D = 1.693 registros de 0x18 B,
  `{u32 id, u32 nível, char[8], char[8]}`, por exemplo
  `1, 3, "A02030", "A02002"`. Pelo uso em `0x82ef3920`, a cadeia em `+0x10`
  é a chave procurada na tabela-base e a de `+8` é copiada como ID de motion
  da entrada.

**Leitura atual:** a tabela consultada em combate é a tabela-base de
`wazatbl`, sobrescrita pelas técnicas que o lutador possui (via `tmlist`) e
ligada aos registros de `wdat`. `wdat` é, portanto, um bom candidato para os
dados de cada técnica (custo, dano, quadros?). Ainda não foi decodificado.

### Registros de técnica `sys/wdat`

Recortes `convert_probe` e `wdat_probe` (captura `ev_5e839b69…`), ambos com
a linguagem Xenon:

- `0x82ef2aa8(wdat, ID)` converte o ID de 6 caracteres com `0x82ef1268`
  (cada caractere vale seu valor em base 36, com pesos `0x100000 … 1`; por
  exemplo `"A02030" → 0xA02030`);
- `0x82ef1d48` busca `chave >> 8` numa **árvore B** (raiz em `*(wdat+0)`;
  nó interno `{1, n, filhos…}`, folha `{tipo, prefixo, offset}`);
- o registro fica em `*(wdat+4) + offset`, e os registros de mesmo prefixo
  são encadeados pelo campo `próximo` (-1 encerra).

`tools/wdat_table.py` (testes em `tests/test_wdat_table.py`) percorre a
árvore: 1.102 folhas e **3.640 registros**, todos com o prefixo coerente.
O tamanho medido entre registros consecutivos depende do campo `+8`:
**tipo 1 = 156 B** (1.535 registros) e **tipo 2 = 104 B** (2.105). O início
é `{u32 chave, s32 próximo, u32 tipo, u32 flag, char[8] motion}`. Exportação
em `analysis/motion_assets/wdat_records.json`, com os bytes brutos de cada
registro. Os 1.693 IDs de motion de `tmlist` aparecem todos como chave.

Cruzamento com `posMv`: 1.290 dos 2.105 registros do tipo 2 usam uma motion
de `posMv`, contra 115 dos 1.535 do tipo 1. **Hipótese:** tipo 1 = golpes e
tipo 2 = técnicas de grappling. Os demais campos numéricos não têm
significado estabelecido; é preciso ler os consumidores do ponteiro
`entrada + 0x1c` da tabela do lutador.

### Consumidores do registro `wdat` (recorte `wdat_consumer_probe`)

Seleção: varredura estática dos `bl` para `0x82ef17a8`, `0x82ef1738` e
`0x82ef2aa8` (`analysis/motion_assets/scan_table_lookup_callers.py`, saída em
`wdat_consumer_probe/lookup_callers.txt`; dica de seleção, não xrefs do REA).
Recorte Xenon com 20 seeds, carrier `0740af49…`, 43 funções decompiladas sem
falhas; captura `ev_d646c5db…` (exit 0, `owned_process_group=verified`,
`temporary_root=removed`).

**Correção de leitura do índice:** as entradas começam em `tabela + 4`; logo
`i*0x20 + tabela + 0x1c` é `entrada + 0x18` e `+ 0x20` é `entrada + 0x1c`.

**Confirmado no pseudocódigo:**
- `entrada + 0x18` é um segundo ponteiro, gravado por `0x82ef2d80` com um
  objeto cujo byte `+0x1c` vale 1 (após `0x82ef0e48(objeto, registro wdat)`).
  Em `0x82903b88` e `0x82904738` ele tem **precedência**: usa-se
  `*(objeto + 0x14)` (um registro com o mesmo layout de `wdat`); só se for nulo
  usa-se `entrada + 0x1c`. Que objeto é esse (técnica criada/customizada?) é
  desconhecido.
- A maioria dos consumidores (`0x82906e40`, `0x82ccbcf0`, `0x82d86270`,
  `0x82d88278`, `0x82d9d840`) lê só o primeiro `u32` do registro (a chave) e o
  converte em ID com `0x82ef13d8`; `0x82907f10` e `0x82ad5270` só testam a
  presença e comparam 5 caracteres da motion (`registro + 0x10`).
- `0x82904738` (busca do ID de motion) é o único que lê campos internos:
  `+8` tipo; `+0x10` motion, usada para montar o ID pedido a `0x82c87670`;
  **`+0x18` bits 5–7**, comparados com os caracteres `'1'..'4'` de
  `param_3 + 10` **apenas quando o tipo é 1** (outro valor descarta a técnica);
  e **`+0x24` 6 bits baixos com sinal**: 10..13 passa o modo 2 a `0x82c8ad30`.
  Também consulta um objeto devolvido por `0x82b99578(lutador, registro)`
  (`short +4`, `+6` = `0x1d/0x1e`, `+8` = `0x201..0x209`); significado
  desconhecido.

**Nos dados** (`analysis/motion_assets/wdat_field_summary.py` →
`wdat_field_summary.json`):
- tipo 1: `+0x18` bits 5–7 valem 1 (470), 2 (461), 3 (299), 4 (270),
  5 (33), 0 (2). **Hipótese:** membro/lado do golpe (1/2 mais frequentes que
  3/4, como socos vs. chutes). Não confirmado; o que `param_3 + 10` contém em
  execução não foi lido.
- tipo 2: `+0x24` vale 0 em 1.871 registros; os demais formam grupos 1–3,
  10–13, 20–21 e 30, alinhados ao último dígito da chave (`…611–613` → 1–3 e
  motions `AA10x`; `…615–618` → 10–13 e `AA11x`; `…620/621` → 20/21 e
  `AA13x`). **Hipótese:** variante/direção de uma família de técnicas `AA1xx`.

### Objetos de ação e tabelas `sys/wdms`/`sys/acms`

Recortes `motion_query_probe` (captura `ev_cca9db14…`, carrier `08dc42e1…`)
e `wdms_probe` (captura `ev_c2eba5af…`, carrier `e59e5619…`), ambos Xenon,
sem falhas de decompilação. Os `halt_baddata` de `0x82b994e8`/`0x82b97330`
no primeiro recorte vêm de desvios de cauda para fora do carrier
(`0x82efad68` e `0x82ef14c8`), não de instruções; foram conferidos nos bytes
e o segundo recorte decompila `0x82b97330` inteiro.

**Confirmado no pseudocódigo/bytes:**
- **Objeto de ação** do lutador: `0x82b994e8(lutador, consulta)` toma o ID
  da consulta (`consulta+0` quando `consulta+4 == 2`, ou `consulta+0x3c`) e o
  lutador-alvo (`consulta+0xc`, -1 = o próprio) e busca o objeto no contêiner
  `lutador + 0x6644` (`0x82efad68`). As consultas em `0x82904738` usam IDs
  numéricos como `0x50fb`, `0x54f0` e `0x54f1`.
- Esse objeto é o mesmo tipo gravado em `entrada + 0x18`. `0x82ef0e48(objeto,
  registro wdat)` copia campos do registro: tipo 1 `+0x4c → objeto+8`,
  `+0x50 → +0xc`, um byte de `+0x48 → +0x1d`; tipo 2 `+0x2c → +8`,
  `+0x30 → +0xc`, `+0x38 → +0x1d` (-1 = não sobrescrever) e um bit
  (tipo 1 `+0x48` bits 2–3; tipo 2 `+0x38` bit 22) → bit 9 de `+0x1c`. Grava
  `objeto+0x14 = registro`. Em `0x82904738`, `objeto+8` substitui o valor de
  `wdat+0x2c` lido quando não há objeto.
- `0x822c1278(lutador, consulta)` (≈330 chamadas) devolve o **registro de
  20 B** da ação: com `consulta+4 == 3`, via `0x82b9c7e8` + `0x82b97330`;
  caso contrário, objeto (`0x82b994e8`) + `0x82b99578`. Este usa
  `sys/wdms[u16 wdat+0x54 (tipo 1) | +0x34 (tipo 2)]` quando o objeto tem
  `+0x14`, ou `sys/acms[u16 objeto+0x10]` quando não tem.
- Carga em `0x82ed4f28`: `sys/wdms` → `0x83577770`, `sys/acms` → `0x83577bdc`,
  por `0x82b79ec0` (`{dados = blob+4, contagem = u32 blob+0}`); o índice em
  `0x82ef14c8` é `dados + i*20` se `i < contagem`.
- Consumidores leem o registro como `s16`: `+4` é comparado com 3, 4, 10 e
  0x195; `+6` com 0x1d/0x1e; `+8` com 0x201–0x204 e 0x209.
- `0x829033d0`: registros do tipo 1 cuja motion começa com `06300`, `06350`,
  `40000`, `40100`, `40107` ou `40110` seguem um caminho especial em
  `0x82904738`.

**Nos dados** (`tools/ms_table.py`, testes em `tests/test_ms_table.py`;
`wdms_records.json`, `acms_records.json`):
- `wdms` tem 1.121 registros e `acms` 831, de dez `s16` big-endian, seguidos
  de zeros. **A contagem só bate com o tamanho do arquivo lida em
  little-endian**; em big-endian ela é enorme, e a verificação de limite do
  jogo passa sempre. Observação, não explicação.
- Os 3.640 registros de `wdat` apontam para índices válidos de `wdms`
  (`analysis/motion_assets/wdat_wdms_link.py` → `wdat_wdms_link.json`).
  `wdms+4` agrupa as técnicas: 500/501 (motions `1xx`, `6xx` e `CA/CB…`),
  600/601 (`2xx`–`3xx`, `DG/GA…`), 1100/1101 (`5xx`, `K*/L*`), 4 (`AA1`,
  `MA0`, `MB0`), 12 e 407 (`DA/DB/MD`). Os valores parecem códigos decimais
  de categoria (centenas) e variante (unidades). **Hipótese:** classe de
  ação/reação; o significado de cada classe não foi estabelecido.

## Lista de ações por posição: `sys/alist` (23/11/2026)

**Confirmado no pseudocódigo** (recorte `motion_query_probe`; carga em
`callers_probe/…/0x82ed7eb0.c`): o `param_3` de `0x82904738` é um registro da
lista global `0x83577bb4` (`+8` contagem, `+0xc` vetor de ponteiros), criada
a partir de `static_x:sys/alist` (string `0x8215eb14`, leitor `0x827a8198`,
depois `0x82ef8b18`). `0x82905c48` repete, para os dois lutadores, o laço de
`0x82905408`, que:
1. compara os 4 primeiros caracteres de cada registro com o código de
   posição do estado do lutador (`estado + 0x10`) e vai ao primeiro igual;
2. para cada registro seguinte com o mesmo prefixo e `(u32 +0xc) & 0xc`,
   chama `0x82904738` (que procura a técnica/motion, ver acima);
3. faz um segundo passe com os registros de prefixo `ZZZ0` (`0x820f9fa0`).

`0x82904738` compara o caractere 10 do registro (`'1'..'4'`) com
`wdat+0x18` bits 5–7 nos registros do tipo 1. Os caracteres 4–5 da chave
da entrada do lutador são testados como `T2`/`U2`. `0x82903b88` decompõe o
`u32` em `u32 / 0x640` e `(u32 >> 4) % 100`.

**Nos dados** (`tools/action_list.py`, testes em `tests/test_action_list.py`;
`analysis/motion_assets/alist_actions.json`):
- cabeçalho com `"ActionListData"`, `"bin"`, tamanho e offset da carga útil;
  a carga é `{u32 N = 13.734, N × {char[12] ação, u32 empacotado}}`;
- `empacotado = a*1600 + b*16 + flags` vale para todos os registros; flags
  observados 0 (10.066), 1 (2.422, só prefixos `A…`) e 4 (1.246);
- os 116 códigos de `posTbl` aparecem como prefixo; **111 deles têm ações
  com flag 4** (selecionáveis pelo filtro `& 0xc`), além de `A022`, `A062`,
  `B061`, `B101` e `ZZZ0`. Ex.: `B060` tem 17 ações, `M050` tem 19;
- os caracteres 4–5 das ações formam pares `T*`/`U*` (`B060T0000I01` /
  `B060U0000J01`), com `S*` e `V*` em outras;
- 11.043 registros são exatamente `chave[:6] + campo_c` de uma linha de
  `wazatbl000`, ligando as duas tabelas;
- 24 registros têm os bytes `0x82 0x61` (Ｂ em Shift-JIS, largura total) nos
  caracteres 4–5; parece erro de digitação nos dados. O leitor os preserva
  como latin-1.

**Leitura atual (inferência):** `alist` é o catálogo de ações disponíveis em
cada posição, e o laço `0x82905408` monta, por lutador, a lista de ações
possíveis no estado atual. Cada ação é resolvida para uma técnica da tabela
do lutador (`wazatbl` + `wdat`), e daí para uma motion e um registro `wdms`.
O significado de `a`, `b`, dos pares `T`/`U` e dos caracteres 6–11 não foi
estabelecido. Também não foi observado em execução quando esse laço roda.

### Quem usa o laço de `alist` (recorte `alist_flow_probe`)

Recorte Xenon com 15 seeds, carrier `4c539ee6…`, captura `ev_15912977…`
(exit 0, `owned_process_group=verified`, `temporary_root=removed`).

**Confirmado no pseudocódigo:**
- `0x82ef8aa0` zera o objeto da lista; `0x82ef8b18` guarda o recurso e
  obtém o ponteiro dos dados por chamada virtual (`+0x14`); `0x82ef8b68`
  faz busca linear (registros de 0x10 B, comparação `0x82ef0df8`).
- `0x82905c48` monta um cache **para os dois lutadores**: `0x82902c08` zera
  2 × 0x80 entradas de 0x354 B; `0x82902f30` preenche uma entrada por código
  de `posTbl` (dono `0x8357498c`; código de 4 caracteres em `entrada+0x10`,
  índice em `+0xc`), filtrando por `0x8296b1f8`/`0x82909370`. Para cada
  entrada, `0x82905408` acrescenta as ações de `alist` (ver acima).
- Chamadores de `0x82905c48`:
  - `0x82981910`, inicialização de uma **tela de interface**, que procura
    elementos por nome: `FIGHTER_LIST`, `NOW_LIST`, `NOW_LIST_LEFT/RIGHT(_E)`,
    `FROM_LIST`, `TO_LIST`, `DETAIL_HEADER(_PRE/_AFTER)`, `DETAIL_LIST`,
    `DETAIL_POSIT` (strings em `0x821048dc…0x82104994`);
  - `0x822fae50`, que cria o cache sob demanda (0x36e30 B, guardado em
    `+0x490`), lê as posições dos dois lutadores (`0x822fa910`,
    `0x822faa10`), busca as entradas (`0x829032b8`) e devolve um booleano;
  - `0x82905cf8`, que reconstrói o cache e realoca vetores do tamanho de
    `posTbl`.

**Correção de leitura:** a cadeia `alist` → `0x82905408` → `0x82904738` é
usada por uma tela de lista de posições e golpes (agora / de / para,
detalhe). Não está provado que ela decida as ações em combate; `0x822fae50`
é o único chamador ligado ao estado dos lutadores, e seu papel é desconhecido.
Mesmo assim, esses dados são o catálogo que o próprio jogo usa para
apresentar as ações de cada posição.

### Números de posição: `sys/pptb` e `sys/setting_pos` (recorte `fight_position_probe`)

Recorte Xenon com 13 seeds, carrier `080e0281…`, captura `ev_a31c1e22…`
(exit 0, `owned_process_group=verified`, `temporary_root=removed`).

**Confirmado no pseudocódigo:**
- `0x822fa910(contexto, lutador)` pega um registro de `0x83577bb0`
  (`static_x:sys/setting_pos`, string `0x8215eb5c`) pelo índice
  `contexto+0x2c`. Usa o ID de ação em `+4` (lutador 0) ou `+0x1c` (lutador
  1), busca o objeto de ação (`0x82b994e8`) e o registro `wdms`
  (`0x82b99578`), e **devolve `wdms+0`**. `0x822faa10` é o par.
- `0x822fb968` converte esse número e a posição atual do lutador
  (`0x82c5d3e8`) com `0x82edafa0(DAT_83576fe8, …)`. Se forem iguais, grava 1
  nos indicadores `contexto + (0x11f/0x121 + lutador)*4`. É chamado por
  `0x82df9038` para os dois lutadores.
- `0x822fae50` faz a mesma conversão e, para números 100–141 e 200–253,
  grava `'0' + (número & 1)` como 4º caractere do código.
- `0x822fb618` escolhe entre `contexto+0x2c` e `+0x30` conforme
  `0x822fae50` e aplica a configuração com `0x82ef5118(DAT_83577bb0, …)`.
  **Inferência:** é um modo que coloca os lutadores numa posição inicial e
  verifica se uma posição-alvo foi atingida (treino ou desafio); não foi
  confirmado qual modo.

**`static_x:sys/pptb`** (→ `0x83576fe8`, `tools/position_numbers.py`, testes
em `tests/test_position_numbers.py`, `pptb_entries.json`): `u16` contagem
(286) e registros `{u32 número, char[4] código}`. Os códigos seguem o
esquema de 3 caracteres de `posMv` (`A00`, `B04`, `M10`…), e 99 dos 107
códigos têm um par de números par/ímpar (`B04` = 100/101, `B05` = 122/123).
Ou seja, **o bit baixo do número é o lado/variante** e o resto identifica a
posição.

**Colunas de posição em `wdms`** (`wdms_position_columns.py` →
`wdms_position_columns.json`): convertendo cada slot por `pptb` e comparando
com os destinos de `posMv` da motion do registro `wdat`:
- `+12`: 1.043 de 1.374 coincidem; `+14`: 391/544; `+16`: 346/475;
- `+0`: 512/1.402. Nos poucos casos comparáveis com a posição-chave de
  `wazatbl`, 43/62 coincidem;
- as demais colunas não coincidem (`+2` tem valores pequenos que caem em
  `A00`, sem significado).

**Hipótese (não confirmada):** `wdms+0` é a posição de origem da ação e
`+12/+14/+16` são posições resultantes alternativas (por exemplo, sucesso ou
variações). A concordância parcial impede tratar isso como regra.

### Posição atual do lutador e classificação de transições (recorte `position_consumer_probe`)

Recorte Xenon com 8 seeds, carrier `6c493795…`, captura `ev_123e9e92…`
(exit 0, `owned_process_group=verified`, `temporary_root=removed`; dois PIDs
alheios sem permissão de leitura foram deixados intactos pelo REA).

**Confirmado no pseudocódigo:**
- **Início de ação muda a posição do lutador.** `0x82c5f948(lutador,
  consulta)` obtém o registro `wdms`/`acms` da ação (`0x82b97330` ou
  `0x82b994e8` + `0x82b99578`), guarda a posição atual em `lutador+0x6640`
  e grava **`registro+0` em `lutador+0x563c` e `+0x563e`**. Depois converte
  o número em código de 3 caracteres em `lutador+0x5638` (`0x82edafa0` sobre
  `pptb`). `0x82c5f358` faz só a parte de gravação e conversão.
  Portanto **`wdms+0` é a posição em que o lutador fica ao executar a ação**.
- `0x82c5d3e8(lutador)` devolve `lutador+0x563e` e soma 1 (bit de lado)
  quando `0x82b9a478(lutador, 1)` é verdadeiro, nas faixas 100–141,
  200–253, 300–399, 400–499 e 1000–1001.
- `0x82edafa0(tabela, saída, número)` percorre `pptb` (`u16` contagem,
  registros de 8 B) e copia os 3 caracteres do código.
- `0x82cf9508` inicia uma ação de dois lutadores (zera e preenche estados
  dos dois, chama `0x82cf88c8`, `0x82cf3ff8`, `0x82cf4810`…) **só quando
  `registro+12` não está em 200–253**; caso contrário, apenas envia 3 ou 4 a
  `DAT_8344ac98` conforme o lado. Único leitor direto de `+12` encontrado
  (`scan_ms_position_loads.py` → `ms_position_loads.txt`).
- `0x82dd1760` **classifica uma transição**: converte a posição atual
  (`0x82c5d3e8`) e a anterior/alvo (`0x82c5f3a8`) em códigos (`0x82edb008`),
  ajusta o código pelo registro `wdms` da ação (`+0`; e `+2` = 6/7; `+10` =
  0x25f/0x26b), lê um valor de cada código em `sys/psbb` (`0x82edaa48`,
  tabela 0, lado `0x82b9a478`) e compara os dois com **50** para escolher uma
  de 13 categorias (melhorou, piorou, igual, cruzou o neutro…). Os códigos
  `A05`, `A06` e `A07` forçam a categoria 0. Também testa `wdms+2 == 8/9`.

**`game_x:sys/psbb`** (→ `0x83576fd8`, `tools/position_params.py`, testes
em `tests/test_position_params.py`, `psbb_tables.json`): 17 tabelas de 85
posições, registros `{código, offset, contagem}`. **Tabela 0: dois valores
por posição que sempre somam 100** — por exemplo `A00` 50/50, `B15` 54/46,
`I06` 56/44, `D05` 40/60, `H05` 45/55, `N00/N01/N02/N06` 0/100, e todos os
`S*` 50/50. As outras 16 tabelas têm vetores de 1 a 65 palavras (inteiros e
floats como 1.0, 0.5, 0.3, 0.2), sem significado estabelecido.

**Inferência:** a tabela 0 é uma divisão de vantagem entre os dois lados de
cada posição, com 50 como neutro; `0x82dd1760` a usa para avaliar se uma
transição melhorou ou piorou a situação. Para que essa avaliação serve
(pontuação, comentário, estatística ou IA) ainda não foi lido.

### Quem inicia ações e quem usa a classificação (recortes `action_start_probe`, `transition_stats_probe`)

Recortes Xenon: `action_start_probe` (9 seeds, carrier `7bdbe830…`, captura
`ev_ca65cb3d…`) e `transition_stats_probe` (7 seeds, carrier `a7670609…`,
captura `ev_6b4ce45f…`), ambos com exit 0 e limpeza verificada. Os
`halt_baddata` de `0x82b6f008…0x82b6f038` são desvios de cauda para fora do
carrier, conferidos nos bytes.

**Confirmado no pseudocódigo/bytes:**
- `0x82c644b0`, `0x82c645e0` e `0x82c658a8` chamam `0x82c5f948` (que grava a
  posição do lutador). Os três partem da motion atual do lutador
  (`*(lutador+0x6ee4)+0x24`, convertida por `0x8223a410` e `0x82c63b10` numa
  consulta de ação, validada por `0x82904660`). `0x82c644b0` e `0x82c658a8`
  antes chamam `0x82c5f870(lutador, 0x92, …)`. **Inferência:** a posição é
  atualizada quando uma motion/ação começa; o significado do estado `0x92`
  é desconhecido. Outros chamadores: `0x82e41b60`, `0x82e579c8` e `0x82e9ba58`
  (não analisados).
- `0x82edaa48(tabelas, i, a, código, lado, b)` procura o código de 3
  caracteres na tabela `i` de `psbb` e devolve `valores[índice + lado]`, com o
  índice vindo de `0x82eda9a0(i, a, b)`. Isso confirma o leitor
  `tools/position_params.py`.
- `0x82dd2d48` chama `0x82dd1760` em dois pontos e ramifica pela categoria:
  - {0, 5, 6, 7, 10}: eventos 11 e 9 de `DAT_8344ac80` (wrappers
    `0x82b6f038`/`0x82b6f028` → `0x82b6edb8(…, id, 1.0)`) e, em
    `DAT_8344ac98`, `0x82b8a938`, que liga um indicador e **incrementa o
    contador** `+0x45ac + lutador*0x90`; em 5 e 6 também `0x82b8ab80`
    (indicador `+0x4578`);
  - {2, 3, 4, 9, 11}: `0x82b8a9d0` (indicador `+0x456c + lutador*0x90`).
  Também pula o processamento quando o código atual é `B31` ou `B33`.
- O executável tem uma tabela de nomes de estatísticas (ponteiros em
  `0x83324604…0x83324668`): `Transition_Attempted`, `Transition_Performed`,
  `Transition_Reversals`, `Advantageous_Positions_Gained`,
  `Takedown_Attempted/Gained`, `Punch/Kick_Thrown/Landed`,
  `Submission_Attempted`… **Não foi provado** que os contadores de
  `0x8344ac98` alimentem esses nomes; a ligação é só uma hipótese.

**Leitura atual (inferência):** a classificação de `0x82dd1760` separa
transições que melhoram a situação (ou a mantêm) das que a pioram,
contando-as por lutador. Isso é compatível com estatísticas como
"transições realizadas" e "posições vantajosas conquistadas", mas não com
regras de quem pode fazer qual transição.

### Fim da motion → próxima ação → posição (recorte `motion_to_action_probe`)

Recorte Xenon com 4 seeds, carrier `85812c5b…`, captura `ev_77c81ab4…`
(exit 0, `owned_process_group=verified`, `temporary_root=removed`).

**Confirmado no pseudocódigo:**
- `*(motion_atual + 0x24)` (`lutador+0x6ee4`) é a linha do tempo `YATR`:
  `+4` contagem, `+8` eventos de 16 B com o tipo no primeiro byte.
- `0x8223a410(lista, início, tipo)` procura **de trás para frente** o último
  evento do tipo pedido; `0x82c644b0`, `0x82c645e0` e `0x82c658a8` pedem o
  tipo **`0xdf`**.
- `0x82c5f870(lutador, tipo, motion, quadro_mín, limite)` percorre os eventos
  de um tipo com quadro (`u16 +2`) ≥ `quadro_mín` e chama o método virtual 0
  da motion para cada um (até `limite`); é chamado com o tipo `0x92`.
- `0x82c63b10(saída, lutador, evento)` lê o campo **`a` (+4) ou `b` (+8)**
  do evento conforme o lado do lutador (`vtable+0x17c`), converte-o
  (`0x82c1e4f8`) e trata casos especiais (200–201 e 210–211; 3000–3001),
  ou resolve o valor em `0x82efae98(DAT_83577bd8 = sys/jatb, string
  0x8215eadc)`, montando uma consulta de ação. `0x82904660` valida a
  consulta, e `0x82c5f948` aplica a posição da ação ao lutador.
- `0x82904660`: consulta válida se tipo 1 e ID diferente do sentinela, tipo 2
  com ID ≠ -1, ou tipo 3 com ID ≠ 0.

**Nos dados** (`tools/action_numbers.py`, testes em
`tests/test_action_numbers.py`; `action_numbers.json`):
- `sys/jatb`: 350 pares `{chave, valor}`; chaves em pares 20/21, 200/201,
  500/501…; o valor sem o bit alto é um **número de ação**, e o bit alto
  marca a variante do outro lutador (`0x7fffffff`/`0xffffffff` = nenhuma).
- `sys/acno`: 525 grupos `{base, quantidade, offset}` e **18.665 registros de
  32 B**, um por número de ação. Em todos, `+0x18` repete o número da ação.
  `+0x10` é um `u16` cujo máximo é 830 — exatamente o último índice de
  `acms` (831 registros). Isso é compatível com o objeto de ação visto em
  `0x82b99578` (`acms[objeto+0x10]`).
- Os 2.420 eventos `0xdf` das folhas de motion têm `c = 0`; `a`/`b` vêm em
  pares (20/21, 200/201, 3000/3001) e são chaves de `jatb` em 99,8%/98,6%.

**Cadeia completa** (`analysis/motion_assets/motion_end_positions.py` →
`motion_end_positions.json`): evento `0xdf` → `jatb` → número de ação →
`acno` → `acms[+0]` → `pptb` → código de posição. Resolvida em 2.384 dos
2.420 eventos pelo campo `a`. Comparada com o destino de `posMv` da mesma
variante (trilha A, lado 0): **1.374 de 2.079 iguais e mais 380 na mesma
família** (mesmos 2 primeiros caracteres), ou seja, 84%. As diferenças do 3º
caractere (`A00`×`A02`, `N00`×`N01`) não foram explicadas.

**Leitura atual:** ao fim de uma motion, o último evento `0xdf` aponta, para
cada lutador, a ação seguinte (geralmente a postura parada da nova posição);
o início dessa ação grava a nova posição do lutador. É uma cadeia estática
coerente com o código e com `posMv`; a ordem de execução não foi observada.

**Divergências explicadas** (classificação em `motion_end_positions.json`,
chaves `explained.*`, campo `a`, trilha A, lado 0): das 2.079 comparações,
331 usam chaves especiais (200/201, 210/211, 3000/3001, que `0x82c63b10`
trata por outro caminho) e 108 têm `Z99` em `posMv`. Das 1.640 restantes,
**1.366 são exatas**, 258 são da família de pé (`pptb` dá `A00` a vários
números 0–15, enquanto `posMv` distingue `A01/A02/A03`) e só **16** ficam sem
explicação — todas na série `S` com deslocamento de um (`S24`→`S23`…).

### Grafo estático de técnicas (`technique_graph.py`)

`PYTHONPATH=.:analysis/motion_assets python3
analysis/motion_assets/technique_graph.py analysis/motion_assets/technique_graph.json`
une, para cada registro de `wdat`: posição de início (`wdms+0` via `pptb`),
motion (variante `_00` quando `wdat` traz só 5 caracteres; a variante real é
escolhida em execução) e posição final pela cadeia `0xdf`, conferida com
`posMv`.

- Tipo 2 (técnicas de grappling, hipótese anterior): 2.102 com início, 1.239
  com fim; sem chaves especiais, **978 de 1.213 fins coincidem com `posMv`**.
  São 71 posições de início, 70 de fim e 415 arestas distintas; 213 técnicas
  terminam na mesma posição (por exemplo, golpes ou ajustes no lugar).
- Arestas mais frequentes: `B10→J05` (32), `N00→A00` (26), `B15→J05` (18),
  `B02→J05` (16), `I07→C07` (15), `C05→S14` (9), `I05→S01` (9).
- Tipo 1: só 103 de 1.535 resolvem o fim; a maioria das motions de golpe não
  tem `0xdf` na trilha A ou não está nas folhas extraídas.

**Limites:** é uma junção estática de dados. Não diz quando a técnica está
disponível (entrada, condição, nível do lutador), nem se a variante `_00` é a
usada. O prefixo do ID da técnica coincide com a posição de início em só
932 de 3.637 casos, então não é usado como regra. Os nomes humanos das
posições (`B10`, `J05`…) ainda não foram ligados aos 65 nomes do painel.

### Nomes das posições (recortes `panel_index_probe`, `panel_position_probe`, `panel_map_probe`)

Capturas `ev_c8e574f7…`, `ev_d94f87ae…` e `ev_6d2e6096…` (Xenon, exit 0,
limpeza verificada; em uma delas, dois PIDs alheios sem permissão foram
deixados intactos).

**Confirmado no pseudocódigo:**
- `0x82eb6540` lê a posição atual do lutador (`0x82c5d3e8`) e o lado
  (`vtable+0x17c`) e chama `0x82e08dd0(DAT_835331a0, registro, posição,
  lado)`, que grava o índice do painel em **`contexto+0x68` ("Now
  Position")**. O registro `wdms/acms` com `+10` = 0x25e/0x26e é ignorado.
- `0x82e08928(registro, número, lado)` devolve 0x40 (Stand) quando
  `registro+2` não é 6–9 ou 0xe–0xf. Caso contrário, percorre **65
  registros de 16 B em `0x821561c0`**, `{s16 número, …, u8 +7, s32 lado em
  +8 (-1 = qualquer, 0 = L, 1 = R), u32 +0xc}`, e devolve o primeiro índice
  compatível. `0x82e089f8` compara dois índices pelo número.

**Tabela extraída** (`tools/position_names.py`, testes em
`tests/test_position_names.py`, `analysis/motion_assets/position_names.json`):
os sufixos `_A`/`_B` são o número par/ímpar (o bit de lado/papel), `_L`/`_R`
o campo de lado e `_LR` o "qualquer". Códigos `pptb`:

| Código | Nome | Números |
| --- | --- | --- |
| `A00` | Stand | 0 |
| `C05` | OpenGuard | 200/201 |
| `C07` | OpenGuard_Clinch | 202/203 |
| `G05` | HalfGuard (L/R/LR) | 208/209 |
| `G07` | HalfGuard_Clinch | 210/211 |
| `J05` | SideControl | 216/217 |
| `I05` | Mount | 220/221 |
| `I07` | Mount_Clinch | 222/223 |
| `L05` | BackMount | 226/227 |
| `L15` | BackMount_FU | 230/231 |
| `L20` | BackMount_FU_BT | 232/233 |
| `K05` | NorthSouth | 234/235 |
| `M05` | Sprawl | 236/237 |
| `M10` | BackSideControl | 240/241 |
| `H05` | ButterflyGuard_Clinch | 244/245 |
| `D05` | RubberGuard_Clinch | 246/247 |
| `J10` | Sallavery (grafia original) | 248/249 |

As faixas 100–141 (códigos `B*`, provavelmente clinch em pé), `N*`, `O*` e
`S*` não têm nome nessa tabela. A soma "200 + índice", testada antes, estava
errada e foi abandonada.

**Grafo com nomes** (`named_technique_edges.py` →
`named_technique_edges.json`): das 355 arestas sem laço do tipo 2, 81 ligam
duas posições nomeadas. Exemplos: `Mount_Clinch→OpenGuard_Clinch` (15),
`OpenGuard_Clinch→SideControl` (12), `NorthSouth→SideControl` (10),
`OpenGuard→HalfGuard` (6), `OpenGuard→SideControl` (6), `Mount→HalfGuard`
(6), `HalfGuard→SideControl` (4), `SideControl→Mount` (3),
`HalfGuard→Mount` (3), `BackMount→OpenGuard` (3), `Sprawl→OpenGuard` (3).
O código de 3 caracteres **não diz quem está por cima**: `Mount→HalfGuard`
pode ser fuga de quem está embaixo. O papel A/B (bit baixo) ainda precisa
entrar no grafo.

### Papel A/B: estado de execução, não dado de tabela (recortes `role_flag_probe`, `role_writer_probe`)

Capturas `ev_fcd47a54…` e `ev_31f7200c…` (Xenon, exit 0, limpeza
verificada; dois PIDs alheios sem permissão foram deixados intactos).

**Nos dados:** com os números (e não só os códigos) no grafo
(`technique_graph.json` ganhou `start_number`, `end_number_a`,
`end_number_b`), 1.180 de 1.213 técnicas do tipo 2 têm início par e **os dois
lutadores chegam ao mesmo número par**. Logo as tabelas guardam a posição sem
o papel; o `_A`/`_B` do painel é somado em execução.

**Confirmado no pseudocódigo/assembly:**
- `0x82c5d3e8` soma 1 ao número quando `0x82b9a478(lutador, 1)` é verdadeiro.
- `0x82b9a478`, caminho comum (assembly `0x82b9a598…`): devolve
  **`lutador+0x6c60 != -1`**. Caminho especial (`lutador+0x6c38 != 0` ou byte
  `+0x4d1` da motion, e `+0x580` não nulo): procura eventos `0x92`, `0xdf` e
  `2` na `YATR` da motion (`0x82235cb0`); se o evento `0x92` encontrado tiver
  `a == 1`, o resultado é invertido.
- `0x82ba15d0` inicia uma ação a dois: marca `+0x6c38 = 1` no executor, guarda
  o próprio índice (`+0x664`) em `+0x6c6c` e o do oponente (`+0x2ee4`) em
  `+0x6c74`, e distribui `+0x6c3c` (um recebe o índice do outro, o outro -1)
  conforme `registro+2` (6–9, 0x10–0x11) e outros campos.
- `0x82c64728` percorre os outros lutadores cujo `+0x6c60` é o índice do
  executor e os faz seguir a ação (`0x82c644b0`).
- `0x82efae98` (leitor de `jatb`) devolve `valor & 0x7fffffff` e entrega o bit
  alto à parte; `0x82c63b10` o põe em `consulta+0x18`, que `0x82c5f948` copia
  para `lutador+0x41dc`.

**Leitura atual (inferência):** `lutador+0x6c60` aponta o lutador que
"conduz" este (−1 = nenhum). O conduzido fica no papel B (número ímpar);
o condutor, no A. Os eventos `0x92` podem inverter o papel durante uma
motion. Os gravadores definitivos de `+0x6c60` (`0x82b9a838`, `0x82ba8618`,
`0x82c78700`, `0x82ca13f8`, `0x82ca3520`) ainda não foram lidos. Também não
foi provado que o bit alto de `jatb` (`+0x41dc`) seja o papel.

**Gravadores de `+0x6c60`** (recorte `driver_writer_probe`, captura
`ev_8ab9c821…`): `0x82b9a838` (inicialização), `0x82c78700`, `0x82ca13f8`
e `0x82ca3520` só gravam -1. **`0x82ba8618` é o único que liga dois
lutadores:** grava no alvo `+0x6c60 = índice de quem inicia` (`+0x664`),
`+0x6c64 = 1`, `+0x6c38 = 1`, zera bytes `+0x4d0/+0x4d1` da motion e chama
`0x82b961a8` com uma consulta de ação nova; um terceiro lutador opcional
recebe `+0x6c64 = 2`. Os modos `param_6` = 2–5 desviam para
`0x82c23a38…0x82c24280` (não lidos). **Confirmado:** quem inicia a ação a
dois é o condutor (papel A), e o alvo fica conduzido (papel B), até que um
dos zeradores desfaça o vínculo.

**Modos de `0x82ba8618`** (recorte `link_mode_probe`, captura
`ev_b8688851…`): os destinos `0x82c23a38`, `0x82c23bd0`, `0x82c23d78`,
`0x82c23f28`, `0x82c240d8` e `0x82c24280` são variantes da mesma rotina.
Cada uma espelha a direção do controlador quando necessário, resolve a
consulta em motion (`0x82b9cb50`), toca-a (`0x8223df28`, ou `0x8223dde0`
com tempo de mistura) e grava `controlador+0x2ac` = 2, 3, 4, 5 ou 6
(nos modos 3 e 4 também zera `+0x2b0`). Ou seja, **os modos são formas de
reprodução da animação, não tipos de vínculo**. Pela varredura de `li r8`
antes de cada `bl`, 24 das 34 chamadas a `0x82ba8618` usam o modo 0 e as
demais têm o registrador calculado. Os chamadores ficam em ~14 funções
(`0x82c2d700`, `0x82c64bf0`, `0x82c8e628…0x82c8ee98`, `0x82ca0628`,
`0x82ce3f58`, `0x82cedb40`, `0x82d7a6b0`, `0x82dcb678`, `0x82e5c860`,
`0x82e74ee0` com 12 chamadas…), não analisadas uma a uma.
`lutador+0x41dc` (bit alto de `jatb`) só aparece testado como `<= 0` em
`0x82c658a8`; seu papel continua desconhecido.

**Inversão nos dados:** todos os 250 eventos `0x92` das trilhas A têm
`a = 1, b = 0, c = 0`; logo a simples presença do evento inverte o papel
(`0x82b9a478`). O grafo ganhou `inverts_role`: 225 técnicas do tipo 2 usam
motions com inversão, 210 delas mudando de posição. Exemplos:
`Mount_Clinch→OpenGuard_Clinch` (15, todas com inversão — quem estava
embaixo termina por cima, dentro da guarda do outro; leitura compatível com
uma raspagem), `OpenGuard_Clinch→SideControl` (6), `NorthSouth→SideControl`
(6), `B02→SideControl` (9), `B10→BackSideControl` (8).
`named_technique_edges.json` agora lista `[início, fim, inverte, contagem]`.

**Consequência para o protótipo:** o grafo estático dá posição de início e
fim por técnica, mas **quem fica por cima** depende de quem conduz a ação,
estado que só existe em execução. No Godot, isso vira um campo explícito
"condutor" na transição, em vez de ser lido das tabelas.

## Enum de estados do lutador (`0x83334570`) e ações por papel em `alist`

**Confirmado na imagem:** a tabela `{u32 id, char* nome}` em `0x83334570`
(236 registros, encerrada por `{0xffffffff, "INVALID_PROC_NO"}`) nomeia os
**mesmos números de posição** usados por `pptb`, `wdms/acms+0`, pelo painel
(`0x821561c0`) e por `lutador+0x563c/+0x563e`. Extrator:
`tools/state_names.py` (testes em `tests/test_state_names.py`) →
`analysis/motion_assets/state_names.json`. Faixas:

| Ids | Estados | Códigos `pptb` |
| --- | --- | --- |
| 0–15 | em pé: `NEUTRAL`, `WALK`, `STEP`, `DAMAGE`, `DOWN`, `STRIKE`, `SPRAWL`, `DOWN_PIYORI`… | `A00`, `N00`, `N06` |
| 50–54 | grade: `CAGE_STAND`, `CAGE_GROGGY_STAND`, `CAGE_DOWN`… | `O00`, `O02` |
| 100–141 | clinch: `MUE`, `L/R_SCT`, `D_UNDER`, `OVERUNDER`, `D/L/R_OVER`, `DOUBLELEG`, `BODYLOCK`, `BACK`, variantes `_CAGE` | `B00`–`B33` |
| 200–253 | chão: guarda aberta, meia-guarda, 100 kg, montada, costas (`FACEUP`, `BODYTRIANGLE`), norte-sul, sprawl, costas-100 kg, borboleta, rubber guard, `SALLAVERY`, `CRUCIFIX`, `UPDOWNROCKED`, com variantes `ROCKED`/`CAGE`/`CLINCH` | `C*`–`N11` |
| 300–357 | finalização `SUBMIT_LINEAR_*` (28: kimura, armlock, triângulo, guilhotina, mata-leão, norte-sul, heel hook, achilles, toe hold, omoplata, anaconda, d'arce, gogoplata, americana, gravata peruana, piggyback…) | `S00`–`S27` |
| 400–453 | finalização `SUBMIT_ISOLATION_*` (as mesmas, outra fase) | `R00`–`R26` |
| 600–604 | árbitro | — |

Ids pares terminam em `_A`, ímpares em `_B` (o papel). O prefixo `PROC_`
aparece em parte dos estados; significado desconhecido. Grafias originais
(`GUALD`, `CHORKE`, `REA_NAKED`) preservadas.

`named_technique_edges.py` agora nomeia cada código pelo enum (sem `PROC_` e
sem `_A/_B`). Exemplos (início → fim, inverte papel, nº de técnicas):
`CLINCH_OVERUNDER→GROUND_SIDECTRL` (30), `DOWN→NEUTRAL` (26),
`CLINCH_BODYLOCKCAGE→GROUND_SIDECTRL` (18),
`GROUND_MOUNTCLINCH→GROUND_OPENGUARDCLINCH`, inverte (15),
`GROUND_MOUNT→SUBMIT_LINEAR_HOLD_ARMBAR_FROM_A` (9),
`GROUND_OPENGUARD→SUBMIT_LINEAR_TRIANGLECHOKE` (6),
`GROUND_SPRAWLNORMAL→SUBMIT_LINEAR_GUILLOTINECHOKE` (6),
`GROUND_BACKSIDECTRL→SUBMIT_LINEAR_REA_NAKEDCHOKE_FACING_UPWARD` (6).
Os destinos `S*` herdam a dúvida do deslocamento de um na série `S` (16
casos), então finalizações individuais devem ser conferidas.

**Ações por papel em `alist`** (dados): cada posição de chão de 4
caracteres tem 6 ações `T`, 6 `U`, 4–6 `S` e 1 `E` (caractere 4); clinch
(`B*`) tem `T`, `U`, `S` e `V`; os estados `S00`–`S27` têm só `5` e `6`.
Na montada (`I050`): `T0/U0`, `T2/U2`…`TA/UA`, caractere 9 = `I`/`K` para
`T` e `J`/`L` para `U`. **Hipótese:** `T` = ação de quem está por cima
(top), `U` = de quem está por baixo (under), `S` = início de finalização,
`E` = saída/levantar; `5`/`6` nos estados de finalização = desfechos.
Não confirmado em código.

**Sistema de finalização** (recorte `command_probe`, captura
`ev_97bc8e27…`): `0x83128d70` busca a ação de `alist` (`0x82ef8dd0` →
`a = u32/1600`, `0x82ef8e20` → `b = (u32>>4)%100`), lê a técnica do lutador
(`+0x7248`) e o registro `wdat` (tipo 1: `+0x94 & 0x700`; tipo 2:
`+0x60 & 0xe`), monta um contexto em um objeto global (`+0x3f70…0x3fac`) e
chama `0x83127250(…, a, b, …)`; se o resultado for `0xd`, segue para
`0x83125d08`. Strings vizinhas: `C051`, `G051`, `I051`, `N011`, `A020`,
`R_KIMURA_FROM_OPEN_GUALD_B_A`. **Inferência:** `a`/`b` de `alist`
parametrizam a finalização (por exemplo, tipo e dificuldade).

### Ação seguinte em `alist`, `psbb` tabela 2 e correção sobre `T`/`U` (concluído)

**Confirmado nos bytes/assembly de `0x82ef9098`, `0x82ef8e80`, `0x82ef8fc8`, `0x82eda9a0` e nos dados:**
- **`posTbl` byte `+5`** particiona os 116 estados em 4 grupos exatos: `0` = em pé (2: `A020`, `A030`), `1` = clinch (26: `B*`), `2` = chão (60: `C*`–`N*`), `3` = finalizações (28: `S000`–`S270`).
- **`0x82ef8e80`** (chamado por `0x82ef9638` em `0x82903b88` e `0x82904738`) inicializa o contexto de remapeamento: guarda `posTbl[idx].byte5` em `+0x10`, `side_flag` (`char[3] == '1'`, papel A=0 / B=1) em `+0xc` e só habilita o remapeamento (`+0 == 0`) quando `byte5 ∈ {1, 2}`, `alist.group_a == 5` (transições) e `ação[9] ∈ {'I','J','K','L'}`.
- **`0x82eda9a0`** mapeia `(tabela_psbb, param_id)` via a tabela estática em `0x8215f6a0` (32 pares `{s32 id, s32 offset}` por tabela, sentinela `103`). Na tabela 2 de `psbb`, `param_id 16` (`side_flag == 0`, papel A) fica no offset `23` e `param_id 17` (`side_flag == 1`, papel B) no offset `27` (4 inteiros em `1..4` correspondentes às colunas `I, J, K, L`).
- **`0x82ef9098`** lê `val = psbb[2][pos][offset + col]` (`col = 0..3` para `I..L`), soma `4` quando `ação[7] == '1'` e indexa (base 1) uma das três tabelas montadas na pilha a partir das strings em `0x82151928…0x8215195c`, `0x8215b2f8/fc`, `0x821620f4…fc` e `0x8201cfd8` (`"U"`, não `0x8202cfd8`):
  - `byte5 == 2` (chão) e `ação[6] == 'F'`: `["T","U","T","U","T","U","T","U"]`, preservando `ação[5]`;
  - `byte5 == 2` e `ação[6] != 'F'`: `["T0","U0","T2","U2","T4","U4","T6","U6"]`;
  - `byte5 == 1` (clinch): `["T0","U0","T1","U1","T2","U2","T2","U2"]`.
  Em `0x82ef8fc8`, quando `I` e `J` (ou `K` e `L`) têm o mesmo valor em `psbb` (ex.: `J05` SideControl `pid16 = [1, 1, 2, 2]`), o par duplicado é descartado. **Inferência:** remapeamento de esquema de controle simplificado/amador (`*piVar6 == 2`) que colapsa 4 direções em 2 em posições específicas.
- **Correção sobre `T`/`U`/`S`/`E`/`V` em `alist`** (cruzamento `alist` → `wazatbl001..200` → `wdat` codificado em base 36 → `technique_graph`):
  - A hipótese anterior (`T = Top`, `U = Under`) foi **refutada**: o papel A/B já está no **caractere 3** (`'0'` = papel A / condutor / por cima, `'1'` = papel B / conduzido / por baixo), e ambos têm pares `T`/`U` em contagem exata 1:1 (328 `T` e 328 `U` com `group_a == 5, flags == 4`).
  - **`T`/`U`** são **pares de direções opostas/espelhadas de transição** (ex.: em `J050` SideControl A, `T0` → `K05` North-South e `U0` → `I07` Mount Clinch; `T4` → `J10` Salaverry e `U4` → `I05` Mount; em `I051` Mount B, `T4`/`U4` → `G05` Half Guard esquerda/direita).
  - **`char[7] = '0'/'1'`** separa camadas de transição (ex.: menor `T0/U0/T2/U2` vs. maior `T4/U4/T6/U6`, deslocamento `+4` em `0x82ef9098`).
  - **`char[6] = 'F'`** marca transições de grade/fence (ex.: `C051TA` → `C08 GROUND_OPENGUARDCAGE`).
  - **`S`** = finalização (`group_a = 6` chão, `7` clinch; ex.: `I050S0` → Arm Triangle, `I050S1` → Armbar, `C051S3` → Kimura/Omoplata, `C051S4` → Armbar/Triangle).
  - **`E`** = saída/levantar (`...600`, ex.: `I050E0`, `C050E0`, `J050E0`).
  - **`V`** = ação exclusiva de clinch (`B*`, `group_a = 5, group_b = 2`, ex.: `B060V0` → `B06610` / `AA140`, queda ou quebra de clinch).

### Prática/tutorial (`0x83127250`) vs. despacho de combate e janelas `YATR` (recortes `sub_combat_probe` e `input_cmd_probe`)

Recortes Xenon: `sub_combat_probe` (6 seeds, carrier `88d14c65…`, 24 funções sem falhas, evidence `ev_bd117b27be3fc40552f6a5d0633d275c3161c14328b126df86ac5144e9081b4c`) e `input_cmd_probe` (4 seeds, carrier `d2d96d39…`, 17 funções sem falhas, evidence `ev_d96e0d048b7f9ceb03baac7a13a8d132ebea16786809f5872a38a50645508f71`). Nenhuma execução foi observada.

**Confirmado no pseudocódigo:**
- **`0x83127250` e `0x83128d70` pertencem ao modo de treino/tutorial**, não ao minigame de finalização em combate: `0x83127250` classifica `(group_a, group_b)` pela tabela de 7 pares em `0x821ab854` (`1..4 → 2`, `5 → 3`, `6 → 9`, `8 → 13`, com desvios para `5/2`, `6/3`, `7`), e `0x83128d70` grava índices de `sys/setting_pos` em `contexto+0x2c`. (`setting_pos` tem 251 registros com posições `(x,y,z)`, ângulo e ação inicial dos dois lutadores.)
- **`0x829079a0` / `0x82907c08`** (recorte `motiondb_probe`) apenas consultam quais categorias `group_a` (`1..8`) existem para um lutador em cada posição de `posTbl` (lista de golpes / UI).
- **Cadeia real de entrada → técnica em combate (`0x82e74ee0`):**
  1. `0x82b9bae0(lutador)` testa se o lutador aceita comando (`*(motion+0x550)`).
  2. Três buffers de entrada (`lutador+0x5220`, `+0x524c`, `+0x5278`, 0x2c B cada; limpos por `0x82c1cbc0`) guardam comandos `{s32 cmd_id, float quadro_entrada}`.
  3. **`0x82e97840(lutador, saída)`** casa o buffer `+0x524c` com a motion atual (`lutador+0x6ee4`, quadro atual em `+0x30`):
     - lê o quadro de abertura do buffer pelo evento **`YATR 0xdd`** (ou primeiro **`0xec` com `a == 1`** se `0xdd < 0`);
     - lê o quadro-âncora de cancelamento/transição pelo evento **`YATR 0x10`**;
     - para cada comando com `quadro_entrada >= abertura`, obtém a consulta candidata (`0x82dbf258` via `lutador+0x5528`) e consulta **`0x82efbe48(DAT_83577c0c = game_x:sys/comb, ação_atual, ação_candidata, ...)`**, que devolve a janela `{início, fim}` relativa ao evento `0x10` (`0x7f` = desabilitado/aberto);
     - aceita o comando quando `quadro_atual >= âncora + início`, `quadro_entrada <= âncora + fim` e `(âncora + início) - quadro_entrada <= tolerância` (`DAT_8333a518 = 20.0` quadros, ampliada pela duração do evento `0x10` via `0x82242810`).
  4. Quando `0x82e97840` devolve `cmd_id != -1`, **`0x82e74ee0`** converte o `cmd_id` em consulta de ação via **`0x82dbf348(saída, lutador+0x5528, cmd_id)`** (chamada virtual `+0x7c` no objeto `*(lutador+0x5528)+0x1c`), valida (`0x82904660`), atualiza estado (`0x82c5dce0`) e executa via **`0x82ba8618`**.

### Ponte completa: controle físico → `cmd_id` → ação e `sys/comb` (recortes `controller_bridge_probe`, `grappling_cmd_probe`, `cmd_map_final_probe`)

Recortes Xenon concluídos sem falhas:
- `controller_bridge_probe` (9 seeds, carrier `09a349c9…`, 25 funções, evidence `ev_f21460b94aa31a79bf241dec0cd76bf53136e9e2bd0d421fd3506fbbfc979129`);
- `grappling_cmd_probe` (6 seeds, carrier `2d6fb91a…`, 20 funções, evidence `ev_8fa4dffa496d6e06bed4efdf0af663e7937775eb9522365fb93af6c3e2169f7b`);
- `cmd_map_final_probe` (5 seeds, carrier `bfd42751…`, 21 funções, evidence `ev_ebf67abf30e3d94bce948ca5fb564b573e5c59fc9dfd5f6d0ea25ca74448b942`).

**Confirmado no pseudocódigo e em `.rdata`:**
- **Gravador do buffer (`0x82c1d0d0`):** lê o controle em `lutador+0x426c`, chama o reconhecedor **`0x82d83ad0(lutador+0x4280, controle)`**, pega o `cmd_id` em **`lutador+0x429c`**, valida em `vtable+0x10` de `*(lutador+0x5528)+0x1c` e grava `{cmd_id, quadro, flag}` nos três buffers circulares (`+0x5220/+0x524c/+0x5278`) via `0x82c1cdf0`.
- **Reconhecedor e tabela física (`0x82d83ad0` → `0x82d83358` → `0x82d834e8`):**
  - `0x82d83358` quantiza a alavanca esquerda (`stick 0`) e a direita (`stick 1`) em 4 ou 8 direções (`0..7` LS, `8..15` flick LS, `16..23` RS, `24..31` gesto/arco RS).
  - `0x82d834e8` percorre a **tabela estática de 147 entradas em `0x821504e8..0x82150bcc`** (`{u32 cmd_id, u32 mascara_modificador (+0x1b4), u32 gatilho}`), combinando modificadores mantidos (`+0x1b4`) e bordas de botão (`+0x1bc`):
    - **Modificadores (`+0x1b4`)**: nenhum `+0`, **LB/L1** (`0x800000`) `+10`, **LT/L2** (`0x400000`) `+20`, **RB/R1** (`0x100000`) `+30`, **RT/R2** (`0x80000`) `+40`, **LB+LT / L1+L2** (`0xc00000`) `+50` (RB+RT = `0x180000`).
    - **Golpes / botões de face (`cmd_id` `0..299` = `dir_LS*60 + mod + btn`)**: `0` = `0x02000000` (soco esq / Quadrado), `1` = `0x01000000` (soco dir / Triângulo), `2` = `0x08000000` (chute esq / X), `3` = `0x04000000` (chute dir / Círculo), `4..7` = `0x10/40/20/80000000`; `0x82d721d8` soma `+60/+120/+180/+240` para as 4 direções da alavanca esquerda.
    - **Grappling / alavanca direita (`cmd_id` `1000..1129`)**:
      - **`1000` (`+mod`)** = clique **R3** (`0x00040000`) → **finalização** (testado explicitamente como `1000`/`1010` em `0x82dc2960` e `0x82db2068`);
      - **`1001..1008` (`+mod`)** = **8 direções/toques da alavanca direita** (`RS_DIR_0..7` → `1,5,4,6,2,8,3,7`); no modo simplificado/amador (`0x82b9eba8`), **`0x82dcf668`** remapeia `1003..1008` usando **`psbb` tabela 2 (`pid 16` papel A / `pid 17` papel B)**;
      - **`1060..1067` (`+mod`: `1070..1117`)** = **gestos/arcos da alavanca direita** (`RS_GESTURE_0..7`: sem modificador = transição menor, com **LB/L1** = transição maior `+10`);
      - **`1120..1129`** = remap `0x82d73110` quando a alavanca esquerda está inclinada (`+0x2b8 != -1`).
    - **Alavanca esquerda (`cmd_id` `2000..2119`)**:
      - **`2000` (`+mod`)** = clique **L3** (`0x00200000`) → **único comando `2xxx` aceito pelo controlador de chão `0x82d72c00`** (saída/levantar);
      - **`2001..2008`** = 8 direções LS; **`2060..2067` (`+mod`)** = flicks LS.
  - **Espelhamento de lado/papel:** `0x82e98138` (`vtable+0x04`) e `0x82d70ff8` espelham automaticamente esquerda/direita nos golpes (`0↔1`, `2↔3`, `LS 1↔3`) e nos comandos de alavanca (`3↔4, 5↔7, 6↔8` em 9-way; `1↔7, 2↔6, 3↔5` em 8-way).
- **Resolução `cmd_id → ação` por estado (`*(lutador+0x5528)+0x1c`):**
  - 7 vtables (`0x82153190..0x82153a90`) compartilham `vtable+0x7c = 0x82db9048` / `+0x5c = 0x82db2068` (em pé/clinch → `0x82d87218` → `0x82d86ed0`).
  - A vtable de chão (`0x82153db0`) usa `vtable+0x7c = 0x82dcd918` → `0x82dccbd0` / `0x82dccd88` → `+0x5c = 0x82dc2960` (e `0x82dcf668` no modo simplificado).
- **Formato de `game_x:sys/comb` (`0x82efbe48` → `0x82efb798`):**
  - 5 subtabelas (`b000` base + `p000..p003` por estilo/lutador); cada subtabela tem `u16 num_nos`, `N × 24 B` nós de origem (com herança `parent_id` até 100 saltos) e arestas de `12 B` `{match_val, variant, match_type, flags, s8 inicio, s8 fim, pad}`. `match_type`: `1` = grupo de combo em `wdat` (`+0x84 & 0x3f` tipo 1, `+0x58 & 0x3f` tipo 2), `2` = chave exata `wdat`, `3` = motion de 5 chars.

## Árvore de decisão e janela de encadeamento (05/12/2026)

Pergunta do operador: como o original decide o que acontece no grappling, e
por que nele uma técnica emenda na outra sem parar no idle.

Recorte `analysis/motion_assets/chain_window_probe` (REA 6.8.0 + Ghidra
12.1.3, `PowerPC:BE:64:Xenon`, 10 seeds, 51 funções, carrier `f180f81f5658…`,
evidence `ev_3c86413bfa75341630cbb3cc21a0c49778682b210cbfe8c1ea59b03d59b99183`).
Reaproveita `announce_link_probe` (`0x82c26120`), `input_cmd_probe`,
`cmd_map_final_probe`, `grappling_gap_probe` e `grappling_cond2_probe`.
Análise estática; nenhuma execução foi observada.

### A árvore, na ordem em que o jogo decide

1. **Controle → comando.** `0x82d83ad0` → `0x82d83358` → tabela `0x821504e8`:
   RS em 8 direções = `1001..1008`, L1 `+10`, L2 `+20`, R3 = `1000`
   (finalização), L3 = `2000` (sair). Esquerda e direita trocam conforme o lado
   do lutador (`0x82e98138`, `0x82d70ff8`).
2. **Buffer.** `0x82c1d0d0` grava `{comando, quadro}` em três buffers
   (`lutador+0x5220/+0x524c/+0x5278`). O comando não é executado na hora.
3. **A animação atual diz quando o comando vale** (eventos `YATR` do clipe):
   - `0xdd`, ou o primeiro `0xec` com `a = 1`: abertura do buffer. Nas
     transições de chão e clinch fica no quadro 0;
   - `0xec` com `a = 2`: fim da janela de defesa (quadro 29 nas transições);
   - `0xf4`: a técnica está resolvida e o lutador pode encadear;
   - `0xdf`: último quadro; entrega ao idle da posição (`jatb` → `acno`).
4. **Comando → técnica.** O controlador do estado (chão `0x82dc2960`, clinch e
   em pé `0x82db2068`) monta a chave do `wazatbl`: posição + papel + ação.
   `0x82d83d48` acrescenta a condição: `0` sempre, `K` lado, `N`..`R` base no
   clinch, `F`..`I` grade, `L`/`M`/`S` atordoado. A linha vem da tabela do
   lutador (`tmlist`) ou da base, e aponta o registro `wdat` e o clipe `_00`.
5. **Resposta do defensor.** `0x82dcf808`: dentro da janela, `1` = bloqueio
   (clipe `_01`), `2`/`3` = reversão (clipe `_02`).
6. **Fim da técnica.** Posição nova, ou finalização (`SUBMIT_LINEAR_*`), em que
   `0x82e32af8` escolhe entre a soltura do atacante (`L?040`) e o escape do
   defensor (`L?03x`/`L?07x`).

### Observado nesta sessão

- `0x82c26120` (despachante de eventos do lutador), no evento `0xf4`: procura
  o quadro do `0xdf` da motion atual (`lutador+0x6ee4`). Se o `0xdf` já passou,
  retorna. Se ainda está à frente, chama o método virtual `+0x7c` (ou `+0x88`
  em um ramo condicional) e marca `objeto+0xbc4 = 1`.
- `0x82dc8fb8` (controlador de chão): procura o `0xec` com `a = 2` e o último
  `0xf4` da motion e grava a diferença em `motion+0xbb0`.
- Nos clipes (lidos com `tools/yanm_chunks.py`), o `0xf4` vem antes do `0xdf`:

  | Clipe (trilha A) | `0xec` a=2 | `0xf4` | `0xdf` (fim) |
  | --- | ---: | ---: | ---: |
  | `HA200_00` (guarda aberta → meia) | 29 | 50 | 60 |
  | `HG203_00` (100 kg → montada) | 29 | 60 | 75 |
  | `HT203_00` (tartaruga → costas) | 29 | 50 | 65 |
  | `HJ221_00` (montada → costas) | 29 | 55 | 70 |
  | `CE502_00` (troca de pegada) | 29 | 55 | 60 |
  | `LC031_00` (escape do katagatame) | — | 90 | 103 |
  | `LH040_00` (soltura do armlock) | — | 75 | 76 |

- Os idles não têm `0xf4`. Eles têm `0x00`/`0x01` (janela de repetição).

### Inferido

- Do `0xf4` ao `0xdf` o clipe só acomoda o corpo para o idle. Um comando no
  buffer assume no `0xf4`, e o idle não chega a tocar. Isso explica a emenda
  contínua do original.
- A tolerância do buffer nesse caminho é a mesma de `0x82e97840` (20 quadros).

### Lacunas

- O alvo de `+0x7c` não foi identificado com segurança. A vtable `0x82139924`
  tem `0x8223d2b8` nesse slot, que copia poses e não parece um tratador de
  evento; `docs/cerimonia_pos_luta.md` aponta `0x82c2d700` (961 linhas). O
  início real da vtable do objeto fica por conferir.
- O evento `0x12` no quadro 0 traz um valor por clipe (5 a 16). Pode ser a
  duração da mistura de entrada. Não foi rastreado; o protótipo segue com 16
  quadros fixos.

### No protótipo

`ChainWindow` (`godot/arena/chain_window.gd`) lê o `0xf4` do clipe que o Azul
toca. `ArenaControls.poll` conclui a transição nesse quadro quando há um
comando guardado e válido (`can_link`), e o comando começa a partir da pose
atual. Sem comando, o clipe toca até o fim como antes. Clipes tocados de trás
para a frente e quedas com segundo clipe (`FC000` → `FC01x`) não cortam.

## Defesa de transição, reversões e sistema de finalizações (23/11/2026)

Recortes Xenon (todos com `exit 0` e `0` falhas; escopo estrito de **grappling puro / BJJ sem kimono**, excluindo golpes/striking):
- `analysis/motion_assets/sub_and_reversal_probe` (carrier `e4739b9f…`, `ev_74436371…`);
- `analysis/motion_assets/submission_core_probe` (carrier `4ad5dd9b…`, `ev_68f1bf72…`);
- `analysis/motion_assets/submission_octagon_probe` (carrier `bf882c33…`, `ev_5473cecb…`);
- `analysis/motion_assets/sub_math_probe` (carrier `56715c9f…`, `ev_b626d3fc…`);
- `analysis/motion_assets/sub_octagon_math_probe` (carrier `99ab9687…`, `ev_9bd5d604…`).

### Defesa e reversão de transições (`0x82dcf808`, `0x82e62108`)

- **Janela por técnica (`wdat` tipo 2):** `0x82dcf808` compara o quadro atual da transição (`*(lutador+0x6f14)+0x30`) contra o limiar em **`wdat(kind=2)+0x60 >> 25`** (inteiro assinado de 7 bits). Nos dados estáticos de `sys/wdat`, **524 técnicas de grappling** carregam limiares entre **13 e 25 quadros** (a 60 fps ≈ 217–417 ms), enquanto 1.581 têm `-1` (fallback para o evento `YATR 0`).
- **Códigos de resultado de `0x82dcf808`:** `3` = **Reversão (Reversal)** (direção correta dentro da janela rápida), `1` = **Bloqueio/Defesa (Block)**, `2` = direção errada (`0x82e61e20` vs `0x82e62378`), `4` = defesa antecipada/bloqueada.
- **Espelhamento de reversão (`0x82e62108`):** usa a tabela `DAT_82158550` para espelhar os flicks da alavanca direita conforme o lado (`1003↔1004`, `1008↔1006`, `1013↔1014`, `1018↔1016`).
- **Pista descartada:** `game_x:sys/tg_sub` (`0x82d8af28` → `0x82d905f0`) é sistema de colisão/dano de impactos, sem relação com finalizações.

### Sistema de finalizações (`SUBMIT_LINEAR` e `SUBMIT_ISOLATION`)

- **Grupos de estado em `wdms/acms+2`:** `6, 7` = clinch (`100..199`), `8, 9` = chão (`200..299`), **`14 (0xe)` = `SUBMIT_LINEAR`** (`300..357`), **`15 (0xf)` = `SUBMIT_ISOLATION`** (`400..453`). Em `0x82d83ad0`, quando `wdms+2 == 0xe`, a quantização da alavanca direita troca de 8 direções para 4 direções. `0x82d86578` valida `SUBMIT_LINEAR`, `0x82d866a0` valida `SUBMIT_ISOLATION` e `0x82ef48a0` → `0x82ef4728` dispara a entrada na finalização.
- **Objeto de estado de finalização (`sub_state`):** obtido por `0x82ea1808(lutador)`, construído por `0x82cf6c10` (vtable `0x82143e28`), iniciado por **`0x82cf9508`**:
  - Marca `sub_state+0x130 = 1` no atacante e `0` no defensor;
  - Lê metadados de `wdat`: `+0x14c = ((wdat+0x28 >> 9) & 0x7f) * 0.01`, `+0x148 = ((wdat+0x28 >> 16) & 0x7f) * 0.01`, e classe `+0x220 = 1` se `((wdat+0x3c >> 20) & 0x3f)` for `0` ou `14..16` (senão `0`);
  - `0x82cf3ff8` calcula os escores iniciais (`+0x0c..+0x24`, `+0x60/+0x64`) usando a razão de estamina `*(lutador+0xf20) / *(lutador+0xf1c)`, atributos de luta (`0x82eddc80`/`0x82eddc18`, `*(atacante+0xdc4)`, `0x82ee6308`) e parâmetros `uRam83576fd0` (`0x277..0x2b0`);
  - `0x82cf63d0` carrega os 28 parâmetros **`S00..S27`** (colunas `0` = atacante e `1` = defensor, correspondendo aos 28 estados de finalização em `posTbl+5 == 3`) a partir de `uRam83576fd8` (tabela 4, seção `0x29`).
- **Minigame do Octógono (`sub_state+0xa8`, `SUBMIT_LINEAR`):**
  - **`0x82cf4810`** inicializa o subobjeto do octógono: ângulos iniciais `[0°, 360°)` do atacante (`+0x00`) e defensor (`+0x34`) com deslocamento aleatório; larguras de barra (`+0x0c/+0x04` atacante em função de nível da técnica, estamina do atacante, fadiga do defensor e diferença de atributos; `+0x38..+0x40` defensor em função da diferença de atributos e estamina do defensor); velocidades angulares e taxas; define o deadzone do analógico direito como **`DAT_8333b824 = 0.7f`**. (Observação: os demais pesos `DAT_8333b79c..DAT_8333b990` ficam zerados na imagem estática e são preenchidos em runtime pelos arquivos de parâmetros.)
  - **`0x82cf5420`** lê o ângulo contínuo da alavanca direita (`*(pad+0x180) * 57.295776`, rad → graus em `[0°, 360°)`) sempre que a magnitude `*(pad+0x184) >= 0.7f`, atualizando `+0x00` (atacante) e `+0x34` (defensor).
  - **`0x82cf5b58`** reduz progressivamente a largura da barra do atacante (`+0x04`) até o piso (`+0x08`) e recalcula a taxa dinâmica (`+0x20`) conforme estamina, atributos e fração restante da barra.
  - **Medidor, interpolação e resolução:**
    - **`sub_state+0x94`** é o medidor inteiro em **`[-100, +100]`**. `0x82cf3450` retorna `1` (concluído) quando `+0x94 >= 100` ou `+0x94 <= -100`; `0x82cf3490` distingue vitória do atacante (tapout/finalização) vs escape do defensor.
    - **`0x82e31d98`** converte `+0x94` (com suavização de `10.0` quadros) no float **`sub_state+0x210` ∈ `[-1.0, +1.0]`**.
    - **`0x82e32408`** mapeia `clamp(progress * 10 + 10, 0, 19)` para os **20 estágios lineares `"00".."19"`**; **`0x82e33848`** mescla as animações pelo sinal e `ABS(progress)`.
    - **`0x82e32af8`** encerra a finalização: no tapout chama `0x82d855c8` + `vtable+0xc0(lutador, 8, …)`; no escape dispara sufixos `"70"` (escape com reversão) ou `"72"` (escape padrão) e aplica dreno de estamina (`0x82c79db8`).
- **Estágio interativo `SUBMIT_ISOLATION` (`400..453`):**
  - Controlado pelo temporizador `sub_state+0x23c` (`0x82ea2120` / `0x82ea22d8`) e pelas escolhas simultâneas gravadas em `sub_state+0x240` (atacante) e `sub_state+0x244` (defensor) via `0x82ea1a08` e `0x82ea1bc8`:
    - `0` = botão/hold `0x40000` (`S0` / `D0`);
    - `2` = flick RS esq/dir (`1003, 1004, 1023, 1024, 1033, 1034, 1043, 1044` → `T0` / `D2`, troca/transição de finalização);
    - `3` = L1 + flick RS esq/dir (`1013, 1014` → `T1`, transição maior / cadeia de finalização);
    - `4` = quebra/escape (`B0`, quando `0x82ea1910 != 0`);
    - `6` = sem escolha.
  - Quando `sub_state+0x23c <= 0`, `0x82ea22d8` consulta `0x82cf3d40(sub_state)` e `0x82ea1d78`/`0x82ea2030` para despachar os sufixos de ataque (`S0, S1, T0, T1, B0`) ou defesa (`D0, D1, D2`).

### Quedas agarradas, clinch, postura e estamina (`stand_clinch_stamina_probe`, `ev_0ca95446…`)

Recorte Xenon `analysis/motion_assets/stand_clinch_stamina_probe` (carrier `036f3553…`, `ev_0ca95446…`, 26 funções, 0 falhas):

- **Quedas agarradas, clinch e grade (`0x82db9db8`, `0x82dbaff8`, `0x82db7ef0`, `named_technique_edges.json`):**
  - Estados em pé/grade/clinch em `state_names.json`: em pé (`0 NEUTRAL`, `10 SPRAWL`), grade em pé (`50..54`: `CAGE_STAND`, `CAGE_STAND_STOP`, `CAGE_DOWN*`), e **21 posições de clinch** (`100..141`, pares A/B), incluindo 8 posições dedicadas à **grade** (`CLINCH_MUE_CAGE`, `CLINCH_DOUBLELEG_CAGE`, `CLINCH_SINGLECOLLARTIE_CAGE`, `CLINCH_OVERUNDERHOOK_CAGE`, `CLINCH_DOUBLEUNDERHOOK_CAGE`, `CLINCH_SINGLELEG_CAGE`, `PROC_CLINCH_BODYLOCKCAGE`, `PROC_CLINCH_BACKCAGE`).
  - No grafo estático (`named_technique_edges.json`): **13 técnicas** `Stand → Clinch`, **3** `Stand → Ground/Sprawl` (quedas diretas), **197 técnicas** (54 pares) `Clinch (centro/grade) → Ground` (quedas agarradas e puxadas), e **53 técnicas** (35 pares) `Clinch ↔ Clinch` (disputa de pegadas e saída/entrada da grade).
  - **`0x82db7ef0`** confirma que a **defesa e reversão de transições no clinch/grade** reutiliza exatamente **`0x82dcf808`** (`1` = bloqueio, `2/3` = reversão via `0x82e62378`/`0x8293bb20`), com temporizador de janela `*(float*)(lutador+0x3094)` contra `uRam83576fd0[0x3fb]`.
  - **`0x82db9db8`** despacha comandos de clinch/queda (`cmd_id 0x424 = 1060` para arcos RS; `1000..1129` com espelhamento `0x82e62108` e remap amador `0x82dcf668`).
- **Postura no chão (`0x82dc7138`, `named_technique_edges.json`):**
  - **94 técnicas** (42 pares) alternam entre posições **posturadas** (`GROUND_OPENGUARD`, `GROUND_HALFGUARD`, `GROUND_MOUNT`) e **coladas/clinched** (`GROUND_OPENGUARDCLINCH`, `GROUND_HALFGUARDCLINCH`, `GROUND_MOUNTCLINCH`, `BUTTERFLYGUARDCLINCH`, `RUBBERGUARDCLINCH`, `SALLAVERYCLINCH`) e **na grade** (`GROUND_OPENGUARDCAGE`, `GROUND_HALFGUARDCAGE`).
  - `0x82dc7138` ramifica por `wdms+8` (`0x1f5/0x1f6`, `0x1fa`, `0x1fc/0x1fd`, `0x201..0x204`, `0x206`, `0x208`, `0x209`, `0x20b`, `0x20c`), aplicando dreno de estamina via `0x82c79db8` em ações de postura/escape (`0x20c`).
- **Modelo de estamina de dois níveis (`0x82c79db8` e `0x82c7b748`):**
  - **`lutador+0xf20`** = **estamina atual (curto prazo)**, clampada em `[0, lutador+0xf1c]`.
  - **`lutador+0xf1c`** = **estamina máxima atual (teto de longo prazo)**, que cai permanentemente quando o dreno recebe `param_2 > 0` (`*(wdat+0x28 >> 9) & 0x7f * 0.01` em clinch/finalizações; `*(wdat+0x28) & 0x7f * 0.01` em chão/postura), reduzindo `+0xf1c` até o piso `0x82ede500(+0xf10)`.
  - **`0x82ef2470(wdat)`** e **`0x82ef2560(wdat)`** fornecem, respectivamente, o custo de estamina do **atacante** e do **defensor** (usados em `0x82db7ef0`, `0x82dc7138` e `0x82cf9508`).
  - **Estados de fadiga:** `lutador+0x2c8c` = fadiga temporária (`gassed`, checada por `0x82ee0ec0`, suprimida durante `SUBMIT_LINEAR` `wdms+2 == 0xe`); `lutador+0x2c90` = exaustão permanente do teto máximo (`0x82ee0fe8`).

Falsos positivos da varredura `scan_role_letters.py` (`role_letters.txt`,
recorte `role_letter_probe`, `ev_570448ca…`): `0x82338608` e `0x83061d48`
são tabelas de alfabeto; `0x82c78290` mapeia enum → caractere.

**Pista descartada:** `campo_b` de `wazatbl000` não é a posição de destino:
só 352 dos 3.100 valores preenchidos começam com um código de `posTbl`. O
destino conhecido continua sendo `posMv` (motion → posição).

Varredura auxiliar: `analysis/motion_assets/scan_ms_field_compares.py` →
`ms_field_compares.txt` (constantes comparadas após `bl 0x822c1278`; dica
de seleção). Os campos mais testados são `+2` (5–14), `+8` e `+10` (5xx/6xx/13xx).
O valor de `wdms+2` acompanha famílias de motion (por exemplo 8 → `28…36`,
`HA/HD/HJ`; 14 → `51–53`, `L*`), sem nome estabelecido.

### Próximas verificações (atualizadas)

- Confirmar em código `T`/`U`/`S`/`E` de `alist` e ler `0x83127250`
  (finalização com `a`/`b`).
- **Entrada → técnica:** como o comando do jogador escolhe a ação. Pistas:
  caracteres 4–7 da chave de `wazatbl` (`d493`, `f0??`), pares `T`/`U` de
  `alist`, `alist` caractere 10 = `'1'..'4'` (membro?), e o chamador
  `0x82e74ee0` (12 chamadas a `0x82ba8618`).
- Verificar se o bit alto de `jatb` (`lutador+0x41dc`) é o papel ou o lado L/R.
- Nomear as faixas sem nome (`B*` 100–141, `N*`, `O*`, `S*`).
- Ler os casos especiais 200/210/3000 de `0x82c63b10` (`0x82ba3240`).
- Ler o método virtual chamado para eventos `0x92` (`0x82c5f870`).
- Ligar os contadores de `0x8344ac98` aos nomes de estatística (ler quem lê
  `+0x45ac`).
- Ler `0x82edaa48` e o significado das tabelas 1–16 de `psbb`.
- Decodificar `sys/setting_pos`.
- Exportar, a partir dos dados, o catálogo posição → ações → motion →
  posição (`posMv`), como referência de design para o protótipo.
- Relacionar os pares `T`/`U` de `alist` com o lado/lutador.
- Ler um consumidor de `0x822c1278` que ramifique por `wdms+4` (por
  exemplo `0x82906e40`, `0x82c5f040`, ou os chamadores em `0x82ba0a80…`)
  para dar nome às classes 500/600/1100 e aos códigos 0x201–0x209.
- Ler o chamador `0x82905c48 → 0x82905408 → 0x82904738` para saber o que
  é `param_3 + 10` (fecha `wdat+0x18` bits 5–7).
- Identificar quem cria os objetos de `lutador + 0x6644` e os IDs `0x50fb`,
  `0x54f0`, `0x54f1`.

- Localizar a conversão das linhas de `wazatbl` (24 B) para a tabela-base
  de 0x20 B, provavelmente no leitor de arquivo genérico (`0x827a7aa0`), e
  decodificar os caracteres 4–7 da chave (comando?) e o `campo_c`.
- Achar o consumidor real de `YATR` em tempo de execução, para dar significado
  aos tipos de evento (`0x34`, `0xfd`/`0xfe`, `0xdf`…) e às unidades de quadro.
- Achar os consumidores de `entrada + 0x1c` (registro `wdat`) para dar
  significado aos campos dos tipos 1 e 2.
- Localizar no `YANM` o campo de duração.
- Interpretar os 4 bytes finais de `posTbl` e o papel dos lados 0/1, dos
  flags e das trilhas A/B antes de modelar no Godot.
