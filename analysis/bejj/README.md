# BeJJ (jogo de cartas de jiu-jitsu de kimono): os clipes separados

Pedido do operador (26/12/2026): "faça um full rea tente extrair as animações" e "pode começar a
separar os clipes e ver o que conseguimos explorar deles". Decisão dele em 27/12/2026: "as animações
do BEJJ eu queria deixar pro kimono mesmo, jogar kimono no game, meia temporada de kimono e meia
temporada sem kimono". Os clipes são só das lutas de kimono, inclusive os que serviriam sem ele. Depois
de jogar: "Temos que usar todas as animações do BEJJ". Das 156 cartas com clipe, 153 estão no jogo, com
as esperas (`godot/tools/gi_ground_table.gd`; ver `godot/arena/AGENTS.md`); ficam fora só a 169, a 170 e
a 171, que repetem as defesas 59, 93 e 112, e as esperas em pé. Os arquivos ficam em
`analysis/cache/bejj/`, fora do git.

## Alvo

- `uptodown-com.SmashMountainStudio.BeJJ.apk` (um XAPK), SHA-256
  `ac131d87ca65141188686af503aded2ec74b6bd5b2c1935c7c9ea9ba0a713fdf`. Unity 6000.0.62f1 com IL2CPP.
- O pacote traz só parte dos clipes. O resto é conteúdo Addressables que o próprio jogo baixa de
  `https://storage.googleapis.com/bejjstoragebr/addressablebr/4.132/Android/`, na lista do catálogo
  remoto.

## Como foi lido

`tools/unity_clips` (Rust): `list`, `glb`, `pairs`, `apart`, `calm`, `links` e `dump`.

- Cada bundle de personagem dá o esqueleto (`BONES`, com 50 ossos animados), e cada `AnimationClip`
  as curvas compiladas: contínuas (pedaços cúbicos), densas (tabela a 30 quadros por segundo) e
  constantes. O osso é o CRC-32 do caminho dele.
- Os clipes vêm em dois: `<carta>_Win` e `<carta>_Lose`, e nas esperas `_A_`/`_B_`, `_T_`/`_D_` e
  `_L_`/`_R_`.
- **Cada lutador é animado no próprio espaço**, olhando para o meio do tatame, que fica 2 m à frente.
  O segundo entra girado 180° e a 4 m do primeiro (`skeleton::facing`). O 4 foi medido: em 245
  pares (todos menos as esperas em pé) a mão mais próxima do outro corpo termina a 9 cm (mediana), contra 28 cm com os dois
  no mesmo espaço.
- `pairs` leva os dois ao nosso esqueleto pela conversão do `tools/ant_bank`, sem a passada que tira
  um corpo de dentro do outro.
- `apart` faz o mesmo só com os clipes de uma lista, um nome por linha, e tira um corpo de dentro do
  outro, pela passada do `tools/ant_bank`. Os 251 levam perto de duas horas em 12 núcleos. Nos 151 da
  última leva o ponto mais fundo foi de 11,7 para 0,5 cm (média); a coluna `visible after` diz quantos
  pontos da pele ainda aparecem.
- `calm` tira do resultado os saltos que a separação criou: compara com `pairs` e suaviza no tempo só a
  diferença, só onde ela pula mais de 8 cm. De 1966 quadros com salto sobram 24 nos 236 clipes
  corrigidos, com o ponto mais fundo em 1,5 cm na média. Os 15 que voltariam a mostrar pele demais ficam
  como estavam.
- O jogo é montado do resultado de `calm`:

  ```
  unity_clips pairs <hr_ma_lean.prefab.bundle> analysis/cache/caf_body.json analysis/cache/bejj/pairs <clip*.bundle…>
  unity_clips apart <hr_ma_lean.prefab.bundle> analysis/cache/caf_body.json analysis/cache/bejj/gi_apart <nomes.txt> <clip*.bundle…>
  unity_clips calm analysis/cache/caf_body.json analysis/cache/bejj/{pairs,gi_apart,gi_calm}
  godot --headless --path godot -s tools/build_gi_ground.gd -- $PWD/analysis/cache/bejj/gi_calm
  ```
- `links` compara o primeiro e o último quadro de cada técnica com as 27 esperas (quadril, peito, cabeça,
  cotovelos, mãos, joelhos e pés dos dois), depois do melhor deslize e giro no tatame, e diz qual dos
  dois lutadores da espera faz a técnica. Resultado em `links.tsv`.

## Observado

- 502 clipes, 251 pares, 14,7 minutos: 218 de técnica (153 e 65 variantes `E`), 6 `B`/`C` e 27 esperas.
- Nove posições de espera, de A a I: em pé, meia guarda, meia profunda, guarda aberta, guarda
  fechada, cem quilos, quatro apoios, costas e montada.
- **De que posição cada técnica sai** (`links.tsv`): o primeiro quadro cai em cima de uma espera, a 1,5 cm
  na mediana. Das 224 técnicas (com as `E`, `B` e `C`), 189 ficam a até 10 cm e só as duas do
  arm-lock pulando (57) passam de 25. Sem contar as `E`, por posição e por quem faz:

  | Posição | O primeiro lutador da espera | O segundo |
  | --- | --- | --- |
  | Em pé | 2 | 20 |
  | Meia guarda | 12 | 8 |
  | Meia profunda | 6 | 6 |
  | Guarda aberta | 11 | 22 |
  | Guarda fechada | 4 | 17 |
  | Cem quilos | 12 | 2 |
  | Quatro apoios | 11 | 3 |
  | Costas | 9 | 2 |
  | Montada | 10 | 2 |

  No chão, o primeiro é quem está por cima (nas costas, quem as tem) e o segundo quem está por baixo.
- Os nomes das 175 cartas estão na tradução em português do próprio jogo. 19 cartas não têm clipe
  com o seu número: 6, 22, 34, 35, 58, 82, 83, 91, 96, 103, 104, 105, 114, 139, 159 e 172 a 175.
- A mão é uma luva: indicador e mindinho levam os outros dois dedos.

## O que dá para explorar

Pelo nome da carta e pelas fotos dos 251 pares (quatro momentos de cada um, vistos em folha, não em
movimento). A lista é leitura minha. Pela decisão de 27/12/2026 tudo isto é do modo com kimono; a
separação diz só o que depende do pano.

- **Serve sem kimono e o jogo não tem:** passagens leg drag (50), emborcando (49) e da De La Riva
  (47); raspagens De La Riva (28 e 29), tripé (32), X-guard (54 e 55) e berimbolo (53); a meia
  profunda inteira, com puxada (18), raspagens (81, 84 e 85), ida às costas (92) e passagens (86, 88
  e 89); cadeira elétrica (90), banana split (109), crucifixo (130) e triângulo nas costas (160).
- **Serve como outra versão do que o jogo já tem:** double leg (1), single leg (2), quedas de judô
  (3 a 15), toreando (48), joelho cruzado (51 e 108), triângulo, arm-lock, omoplata, kimura,
  americana, katagatame, brabo choke (102 e 123), guilhotina (136), mata-leão (156) e as chaves de
  pé e de joelho.
- **Depende do kimono:** pegadas de gola, lapela, manga e calça: aranha (25 a 27), estrangulamentos
  tradicionais (68, 99, 113, 144 e 157), Ezequiel (75, 100, 120, 132 e 147), relógio (129, 134 e
  135), baseball choke (124 e 168), mão na gola (87), segurando a calça (97) e arco e flecha (158).

## Inferência

- As 65 variantes `E` são de finalizações: a mesma técnica até a chave e, no fim, quem atacou solta e o
  outro fica deitado (visto em 144E e 158E e nas seis fotografadas no jogo). O jogo usa esse final depois
  da batida. Não achei no código a regra que as escolhe.
- O agrupamento por posição segue a ordem dos números das cartas e a pose do primeiro quadro.

## Lacuna

- A tabela do jogo que diz de que posição cada carta sai e aonde chega não foi achada nos objetos
  extraídos. A saída foi medida pelas poses. A chegada não fecha: o último quadro fica a 27 cm (mediana)
  da espera mais parecida, e `links.tsv` traz as duas mais próximas.
- Nenhum clipe tem a batida de quem desiste: a do jogo é nossa (`godot/tools/build_gi_ground.gd`).
