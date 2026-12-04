# Minigame de finalizações e estamina de grappling

O protótipo agora executa a disputa de finalização durante a posição encaixada,
com octógono, barras de ataque/defesa, progresso, fuga e tapout. O escopo jogável
é o modelo **SUBMIT_LINEAR** das finalizações já disponíveis na arena.

## Controles e uso

O jogo é exclusivo para controle. Não há atalhos de teclado.

- ✕ inicia a técnica principal com um toque. L1 + ✕ também inicia essa técnica; L1 + △ inicia a alternativa quando
  disponível. Na montada: katagatame e armlock, respectivamente.
- Após terminar a animação de entrada, use somente RS. O arco do jogador é
  sempre azul, no ataque e na defesa. No ataque, leve o arco azul até o vermelho;
  a sobreposição aumenta a pressão. Na defesa, afaste o arco azul do vermelho;
  a separação favorece a fuga. O arco de ataque diminui progressivamente.
- L3 ou ○ solta voluntariamente a finalização no ataque. Também funciona com estamina zerada.

### Velocidade e ajuste do cursor (adaptação de 03/12/2026)

O operador relatou que não conseguia finalizar nem escapar. Pediu um equilíbrio
entre a velocidade do cursor e o ajuste fino, como no arremesso do NBA 2K, com
base no ataque ou na defesa de finalização e na energia. As regras abaixo valem
apenas para a disputa jogável (`player_feel`). O BoutSim mantém a matemática
original e a calibração de cerca de 45% de finalizações.

- A inclinação do RS define a velocidade do arco. Abaixo de 0,3 o arco não se
  move. Com o RS todo inclinado, o arco anda na velocidade cheia; com toque leve,
  a velocidade cai até 40%. O empurrão completo serve para alcançar o outro arco,
  e o toque leve para ficar centrado nele.
- Enquanto os arcos se tocam, o arco do jogador recebe ajuda de mira de até
  0,6° por quadro. No ataque, ele é puxado para o centro do arco rival; na defesa,
  é empurrado para longe. A ajuda é proporcional ao atributo de ataque ou de
  defesa de finalização e à estamina atual.
- A CPU inclina o RS conforme o próprio nível e a estamina. Na defesa, a
  inclinação vai de 0,55 a 0,90; no ataque, de 0,65 a 1,0. A CPU também erra a
  leitura do arco do jogador em até 40° × (1 − QI de luta / 100). Nas aulas do
  Learn to Play, a CPU empurra 20% mais fraco e erra mais 25°.
- Resultados de referência (`run_submission_tests.gd`), com o jogador reagindo
  12 quadros atrasado e atributos 50: com o RS todo inclinado, finaliza e escapa
  de uma CPU de nível 50. Contra nível 80, o mesmo ataque não finaliza, e a defesa
  com 75% de inclinação é finalizada.
- Tapout reproduz a desistência do oponente uma vez e encerra a luta.
  A pose terminal permanece até Menu/Start reiniciar posições e estamina.
  Clips e evidências: [desistencia_animada.md](desistencia_animada.md).
- No editor, `GrapplingArena.train_submission_defense = true` habilita treino
  defensivo: o jogador controla a barra vermelha e a IA persegue com a azul.

### Perfil da disputa (03/12/2026)

O operador pediu um algoritmo que leve em conta "os atributos, a energia atual,
as abilities, tudo", porque isso muda a velocidade do cursor, o gasto e a
velocidade da barra. `SubmissionProfile` calcula, a cada quadro e para cada
lado, quatro multiplicadores em torno de 1,0. Dois lutadores de nota 50,
descansados e sem traits ficam exatamente em 1,0, isto é, na disputa de antes.
Vale só para a disputa jogável; o BoutSim continua na matemática original.

| Fator | O que muda | De onde vem |
| --- | --- | --- |
| **SPEED** (cursor) | Velocidade do arco | Explosão (±18%) e QI de luta (±12%); cai até 78% com o teto de estamina no piso (luta longa e dura), mesmo com a barra cheia |
| **POWER** (barra) | Ganho da barra do atacante / recuperação do defensor | Força contra a força do rival (±40% por 100 pontos de diferença); posição de origem para o atacante (costas +10%, montada +8%, lateral +4%, tartaruga +3%, front headlock +2%); QI de luta para o defensor (±12%); cai até 65% sem estamina de curto prazo |
| **EFFORT** (gasto) | Estamina por segundo | Gasto base de `GrapplingEffort` × rival mais forte (até +50%) × inclinação do RS (55% parado, 130% com o RS todo inclinado) × tempo de pegada (+2,5% por segundo, até +60%) |
| **GRIP** (pegada) | Ritmo em que o arco do atacante encolhe | Força (encolhe 20% mais devagar com 100, 20% mais rápido com 0) e estamina atual (até 30% mais rápido sem estamina) |

Traits: o especialista da pegada (CHOKE ARTIST, ARM HUNTER ou LEG LOCKER,
conforme o tipo) e IRON DEFENSE na defesa somam até +8% em SPEED e +10% em
POWER no nível III (40% e 70% disso nos níveis I e II). FINISHER reduz o
encolhimento do arco em até 15%. CLUTCH, enquanto ativo, soma até +5% nos dois.
CHAIN ATTACKER continua levando parte da barra para a pegada seguinte, e a
posição de origem da primeira pegada vale para a cadeia inteira.

Leitura prática: empurrar o RS até o fim alcança o arco, mas custa mais que o
dobro de ficar parado; segurar uma pegada por muito tempo cansa; um atacante
cansado vê o arco encolher e a barra andar devagar; atacar das costas ou da
montada rende mais que da meia-guarda. O HUD mostra SPEED e POWER em
porcentagem e EFFORT em pontos de estamina por segundo.

Os valores são de protótipo (sem equivalente medido no original) e ficam em
constantes nomeadas em `submission_profile.gd`. Testes: `_test_profile`,
`_test_profile_traits` e `_test_profile_in_the_chase` em
`run_submission_tests.gd`; os resultados de referência acima (50 × 50 e
50 × 80) continuam valendo.

O oponente automático usa movimento determinístico e reação limitada pelo QI
do perfil; essa IA é uma adaptação de treino. O cronômetro começa no encaixe,
nunca durante a animação de entrada. A fuga executa a saída animada da posição
e a luta continua. Nenhum esforço ativo recebe regeneração simultânea.

## Evidência REA/Ghidra

Análise nova em `analysis/motion_assets/submission_playable_probe/`:

- REA 6.8.0, Ghidra 12.1.3, Java 21.0.13+9, linguagem
  `PowerPC:BE:64:Xenon`. Reutilizada a instalação principal.
- Capture `ev_55b7e5435df6cf0cbf94e88f78205980c991c64341c304aa498f4a58a12ca8e3`;
  decompilação `ev_7c438e36e826ced14cf75257a58d2ef2d234595d276d9a1d0390e8900306fd28`.
- Carrier SHA-256
  `4f8d22c22fc13b8784adf4751aaba8c0eb07fcbe0360094a7b4c846ba9170d36`;
  9 funções solicitadas como sementes, 34 funções exportadas, zero falhas
  de exportação. Isso não implica ausência de limitações no pseudocódigo.
- Processo finalizado com código 0, grupo verificado e diretório temporário
  removido. O CLI fechou seus recursos; não ficou análise em execução.
- Identidade do XEX, imagem, carrier, endereços, constantes e lacunas em
  `findings.json`. Capture completo em `capture.json`; export da sessão MCP
  em `analysis/evidence/submission_playable.session.bundle.json`.

Observações estáticas confirmadas:

| Endereço | Observação usada no protótipo |
| --- | --- |
| `0x82cf5420` | Lê magnitude e ângulo dos dois RS e preserva ângulo na zona morta |
| `0x82cf5d50` | Divide interseção angular pela largura da menor barra; sobreposição parcial conta |
| `0x82cf3450` | Medidor termina em -100 ou +100 |
| `0x82cf35d8` | Coeficientes por finalização S00..S27 e papel A/B |
| `0x82eddc80` | Consulta genérica de parâmetros; não comprova enum de força/QI |

Também reutilizadas as sondas `sub_octagon_math_probe`, `sub_math_probe` e
`stand_clinch_stamina_probe`: barra atacante decrescente (`0x82cf5b58`),
20 estágios e suavização (`0x82e32408`/`0x82e31d98`), escores ponderados pela
fração atual/teto (`0x82cf3ff8`) e estamina de dois níveis (`0x82c79db8`).
IDs de Evidence dessas sondas estão no novo `findings.json`.

## Adaptação e limites

A constante de deadzone em `0x8333b824` contém aproximadamente 0,7. As
constantes de larguras/velocidades consultadas em `0x8333b7xx/0x8333b9xx`
estão zeradas na imagem estática: recebem parâmetros em execução. Por isso,
as taxas, larguras, redução de barra, IA e pesos de atributos são valores
de balanceamento explícitos em `SubmissionOctagon`/`GrapplingEffort`, não
uma alegação de equivalência numérica com o jogo original.

Os sete atributos são força, QI de luta, ataque/defesa de grappling,
ataque/defesa de finalizações e cardio. Perfis de demonstração distintos em
`godot/grappling/profiles/blue_grappler.tres` e `red_grappler.tres`; não são
notas oficiais do lutador cujo modelo visual foi usado. O inspector permite
editar os recursos. Cardio altera capacidade, recuperação e custos; os
escores de transição e estamina também alteram a janela de defesa.
Fórmulas e proveniência detalhadas em [atributos_grappling.md](atributos_grappling.md).

O octógono mostra estágios 00..19, enquanto os lutadores mantêm os clipes de
hold pareados já existentes. Não foi implementado o blend esquelético original
dos 20 estágios nem o sistema de escolhas `SUBMIT_ISOLATION`. Não foi executado
o jogo Xbox 360. Testes headless não substituem a validação visual do operador.

### Ajuste de jogabilidade do operador (01/12/2026)

"Estou sendo finalizado muito fácil mesmo sendo guard player, a barrinha gira
muito devagar, se estiver na ponta o tempo deve correr mais devagar." Na
simulação (CPU atacando com o atraso ReactSway × defensor com 170–250 ms de
reação) a defesa quase não pesava: 80×80 finalizava tanto quanto 60×60, e
qualquer contato acima de 5% cortava a velocidade do defensor pela metade por
~3 s. Só no minigame jogável (`SubmissionOctagon.player_feel`, ligado pelo
`SubmissionContest`):

- a lentidão de "pego" cresce com a profundidade da sobreposição (zero na
  ponta, total a partir de 60%) e a vantagem de defesa pode reduzi-la até
  −1,1°/quadro (o original trava em −1,7);
- o ganho do medidor cresce com o quadrado da sobreposição e o termo de tempo
  decorrido só conta na proporção dela: contato na ponta quase não enche a
  barra.

Defensor 70 contra ataque 60 caiu de 18% para 0% de finalizações na simulação
(reação de 250 ms); níveis iguais, de 36% para 33%. O BoutSim continua com a
matemática original: com os ajustes ligados ele caía de 42% para 18% de
finalizações (`tools/sim_matchups.gd`) e perdia a calibração de realismo.

## Verificação

`./tools/test` inclui regras, atributos, matemática do minigame e integração
com a cena real. Testa zona morta, wrap angular, sobreposição parcial, redução
da barra, limites de medidor, invariância de tempo, escores sob fadiga, consumo
sem recuperação simultânea, entrada suspensa, fuga sem estamina, tapout,
reinício, bloqueio de teclado, HUD, treino defensivo e resultados atingíveis contra a IA.

Validação humana pendente: visibilidade do octógono, leitura das barras,
controle DualSense, ritmo da disputa e adequação dos pesos para no-gi.

## Matemática original do minigame (30/11/2026)

Reclamação do operador: finalizações, passagens e gasto de energia "muito
fáceis"; "chego no final e finalizo sempre".

**Achado:** as constantes que este documento dava como "zeradas, carregadas em
execução" (`0x8333b7xx`/`0x8333b9xx`) são parâmetros de `sys/prtb` copiados
pelo carregador `0x82edc01c`. Tabela decodificada e scripts em
`analysis/grappling_tables/prtb_params/`. Recortes REA (Xenon):
`sub_meter_announce_probe` (`ev_0b295fd6…`) e `sub_meter2_probe`
(`ev_47219e1a…`), mais os já existentes `sub_octagon_math_probe` e
`submission_octagon_probe`.

| Função | O que faz (valores de `sys/prtb`) |
| --- | --- |
| `0x82cf4810` | início: atacante a 270°, defensor a 90° (`N418`); barra do defensor 75° (`N415`); barra do atacante = 10·rank + 70·fôlego próprio + 60·(1 − fôlego do alvo) + 1,5·(nível − nível do alvo), presa em 80–130° (`N425`) |
| `0x82e341e8` | por quadro: encolhe a barra do atacante 0,123°/quadro (0,12 com o alvo sem fôlego, `N426`) até 13° |
| `0x82cf5b58` | velocidade do atacante = 1,75 + 0,6·fôlego + 0,006·nível + 0,55 (barra ≤ 80°) a −0,1 (130°) °/quadro (`N419`) |
| `0x82cf7bd8` | velocidade do defensor = 2,15 + 0,65·fôlego + 0,008·nível (`N420`); pego (sobreposição > 5 %), −1,7 a −1,85 °/quadro, recuperando 0,0125/quadro depois de 40 quadros (`N433`) |
| `0x82cf55f0`/`0x82cf58c0` | a barra persegue o ângulo do RS (zona morta 0,7); inverter o sentido desacelera em 30·(largura−16)/114 quadros (atacante) ou 10 (defensor) |
| `0x82cf7898` | sobrepostas: ganho 0,01→0,17 por quadro conforme a sobreposição, × (1,05 + 0,012·nível) + 0,0002 × quadros decorridos (`N416`, `N405`) |
| `0x82cf79f8` | separadas: o defensor recupera 0,175→0,21 por quadro (rampa de 40 quadros) × (1 + 0,012·nível) (`N417`, `N405`) |
| `0x82cf45c0` | medidor = int(soma do atacante − soma do defensor), ±100 encerra |

**Aplicado:** `SubmissionOctagon` reescrito com esses valores, quadro a quadro
a 60 Hz (acumulador; o resultado não depende da taxa de quadros). Nível do
atacante = `submission_offense`, do defensor = `submission_defense` (bytes
`+0xdc4`/`+0xdc5` no original; leitura). O adversário de treino vê a barra do
jogador com o atraso `ReactSway(4)` do `GrdAction.lua` (4–8 quadros) e foge
dela ou a persegue: só o atraso é original.

Simulado (atacante perseguindo perfeitamente): defensor descansado que reage
em 0–10 quadros escapa em 4–5 s; defensor com 10 % de fôlego e reação de 20
quadros é finalizado em 10–13 s. Antes, a IA era finalizada sempre em ~7 s.

**Lacunas:** coeficientes por técnica da tabela `0x83576fd8` (campo 0x1f,
`0x82cf35d8`), viés de abertura de `0x82cf3ff8` e os bônus por tipo de
finalização (`N421`–`N428`) não entram (0). O gasto de estamina durante a
chave continua o do protótipo. Como a CPU original move o RS no minigame não
foi decodificado.

## Roçar não conta (04/12/2026)

Relato do operador: "mesmo ele pegando na pontinha continua vivo". Confirmado no
código: qualquer sobreposição, mesmo de 1%, zerava a recuperação do defensor, e
com alvo de 75° e arco do atacante de até 130° havia contato em mais da metade
do círculo.

Na disputa jogável (`player_feel`), abaixo de **20% de sobreposição do arco
menor** (`GRAZE_OVERLAP`) o contato é um roçar: o atacante não ganha barra e o
defensor recupera a **50% da taxa** de arco livre (`GRAZE_REGAIN`), com a rampa
de recuperação crescendo na mesma proporção. Acima de 20% nada muda. A simulação
CPU × CPU mantém a regra do original (qualquer contato conta). Os dois valores
são de protótipo.

Ficou para depois, por decisão do operador: o alvo encolher ao longo da disputa.
