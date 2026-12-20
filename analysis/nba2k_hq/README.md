# NBA 2K HQ 1.1.59: como o MyPLAYER Builder decide

Pedido do operador (19/12/2026): ler por REA a lógica de criação do MyPLAYER e aplicar ao
Open Mat. Daqui só sai a **forma das regras**. Nenhum número, nome, texto ou asset da 2K
entra no jogo; os arquivos extraídos ficam em `analysis/cache/nba2k_hq/` (fora do git).

## Alvo

- `NBA+2K+HQ_1.1.59_APKPure.xapk`, SHA-256 `43616c8c934c3da14d7c7f8cb107cf32283e5764dc337f31a49ab23d21891ce9`,
  pacote `com.VisualConcepts.MyNBASherpa`, Unity IL2CPP.
- Lógica: `config.arm64_v8a.apk → lib/arm64-v8a/libcsharplib_mobile_CLEAN_OPT.so`, SHA-256
  `8a3b700f4884eadebeb94427ccc0a81adff931c1257dfd589b209eeb1df2f12f` (ELF arm64, 106
  funções exportadas, todas atalhos de um salto). Ghidra 12.1.3 pelo REA; os endereços
  abaixo são os do Ghidra (endereço do arquivo + `0x100000`).
- Tabelas: `UnityDataAssetPack.apk → assets/bin/Data/c16226dcc40357e49b7345f11c1a8afc`,
  SHA-256 `e3472c7db17528896f827bc6e21455475bf749a1e8d9144f4529f97f7c4bf3b0`. É texto
  `chave,valor` com os comentários dos designers (`FranchiseTuning_PostRelease.CareerMode.
  Progression.Attributes`, 16.098 linhas). A biblioteca as recebe por `LoadIntoLiveTuning`
  e guarda num bloco apontado por `DAT_009c0078`.

## Observado

| Regra | Onde | O que faz |
| --- | --- | --- |
| Teto pelo corpo | `ATTRIBUTES_GetMaxValue` → `0x37b8e4` → `0x37ac9c` | 21 atributos. `teto = clamp(25 + (preset − 25) · altura[h][a] · peso(h, kg)[a] · envergadura(h, cm)[a], 25, 99)`. O preset do builder é 99 em tudo. `altura` é uma linha por polegada (31 alturas). `peso` e `envergadura` são tabelas com nós (altura, valor), interpoladas nos dois eixos. O piso de todo atributo é 25. |
| Atributos amarrados | `0x37c008`, `0x37c12c` | Cada atributo tem até 6 pares `(outro atributo, MaxDelta)` por altura. Se o outro ficar mais de `MaxDelta` abaixo, ele é puxado para `meu − MaxDelta`. |
| Overall | `0x37d678`, `0x37dc60` | Os 21 atributos viram 38 atributos de jogo (`0x37c734`). Para cada um de 15 tipos de jogador: média ponderada, peso = `HeightBasedAttributeWeight[altura][tipo][atributo] × AttributeRatingWeightScale[atributo][nota]`. A escala pela nota vale 1 até 79 e cresce até 3,5 em 99: nota alta pesa mais. Cada média (mínimo 25) passa por uma reta por altura, e **o overall é a maior das 15**. A função devolve também qual tipo venceu. |
| Overall dentro do build | `0x37d678` (`param_5`) | `overall = 25 + 74 · (bruto − 25) / (bruto nos tetos − 25)`. Todo build chega a 99 quando enche os tetos. `0x37ef54`: só mostra 99 com todos os atributos no teto. |
| Preço | comentários e `AttributePriceCapOverMaxRatioToMultiplierLerp` | O total para encher o atleta é fixo (soma de três faixas de VC). A parte de cada atributo segue a importância dele para a posição, vezes uma curva pela razão `teto escolhido / teto máximo do corpo`: teto baixo sai muito mais barato. |
| Pontos fortes e fracos | `AttributeGradeMinValueRequired`, `AttributeImportance`, `AttributeWeaknessPriority`, `StrengthsAndWeaknessesTieBreakerRank` | Cada atributo recebe nota BAD, AVERAGE ou GOOD por posição, e importância HIGH, MED ou LOW. Fraqueza sai na ordem (importância alta e nota ruim primeiro); empate por uma ordem fixa por posição. |
| Nome do build | `BuildSpecAttributeRequirement`, `DataPerArchetype` (12 archetypes) | Cada disciplina tem requisitos mínimos com E / OU, e cada archetype uma faixa mínimo-máximo por atributo. |
| Jogador parecido | `ATTRIBUTES_FindClosestMatches` → `0x3803e4` | `distância = |Δaltura| + |Δpeso · 0,2| + Σ |Δatributo| · k`. Os atributos são ordenados pelos valores do próprio build: os 5 maiores valem ×6, os 5 últimos ×1 e os do meio não entram. Menor distância primeiro, sem repetir a mesma pessoa. |

## Inferência

- Não há orçamento de pontos nesta versão: o limite do build é o overall dos tetos não
  passar de 99, e é a escala pela nota (3,5 em 99) que encarece o teto alto.
- "O overall é o melhor dos 15 tipos" faz o especialista não ser punido pelas notas que o
  jogo dele não usa.

## Lacuna

- **Tendências.** Só existem como campos (`PLAYERDATA_ATTRIBUTE_*Tendency`, 0 a 100 por
  ação). O algoritmo que a 2K usa para preenchê-las não está no app. No Open Mat a fórmula
  é própria.
- Requisitos de badge (`BADGES_GetMinAttributeRequirements`, `0x384fd4`) e de takeover:
  vistos só pelo nome, não decompilados.
- A reta por altura do overall (`0x36028c`) e o mapa de 21 para 38 atributos não foram
  lidos por dentro.
- A página do lockercodes citada pelo operador não foi consultada: as tabelas estavam no
  pacote.

## Aplicação no Open Mat (`CafBuild`, `Tendencies`)

Teto pelo corpo com multiplicadores sobre `(99 − piso)`; orçamento em que cada ponto de
teto acima de 79 custa mais; notas amarradas por `MaxDelta`; overall normalizado pelos
tetos (todo build chega a 99); pontos fortes e fracos por faixa; "luta como" pela distância
ponderada nas maiores notas. Os valores são calibração do Open Mat, ajustada por
`godot/tools/sim_matchups.gd`.
