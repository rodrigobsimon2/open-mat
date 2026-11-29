# Câmera dinâmica de grappling

`godot/arena/grappling_camera.gd` substitui o ponto de vista fixo por um
enquadramento contínuo dos dois lutadores. A câmera acompanha o centro dos
corpos, antecipa movimento limitado e muda distância, altura e campo de visão
em pé, clinch, chão, finalização, transição/queda e fim da luta.

## Integração

A classe `GrapplingCamera` estende `Camera3D`. O pai inicializa com
`camera.setup(fighter_a, fighter_b)` depois de criar os rigs. Em cada tick,
depois das animações e do apoio no tatame, chama
`camera.advance(delta, current_state, is_transitioning, bout_finished)`.
Não existe leitura de entrada nem atalho de teclado nesse módulo.

O primeiro enquadramento é imediato; os seguintes usam resposta exponencial
baseada em segundos, sem depender da taxa de quadros. A configuração usa
near 0,08 m e far 240 m para incluir o estádio ao redor da cage. A posição
fica dentro das oito paredes do octógono com margem de 0,45 m e altura mínima
de 3 m, acima do topo da grade de 2 m descrito pelos colisores existentes.
Assim, a câmera não atravessa a grade para alcançar o ponto de vista.

O alvo de enquadramento considera cabeça, pelve, mãos e pés de ambos os
lutadores para o cálculo do FOV (`framing_points`), mas o ponto de foco
(`_subject_center`) é ancorado apenas no núcleo corporal (pelves e cabeças dos
dois lutadores), evitando que o balanço de mãos e pés balance a câmera. A
antecipação de velocidade (`LEAD_SECONDS = 0,02 s`, teto `0,8 m/s`) e as
respostas exponenciais (`POSITION_RESPONSE = 1,8`, `FOCUS_RESPONSE = 2,8`,
`FOV_RESPONSE = 1,5`) foram suavizadas, e os parâmetros de distância/altura
entre estados (`standing`, `clinch`, `transition`, `ground`, `submission`,
`finish`) foram aproximados para eliminar o efeito de aproximação/afastamento
brusco a cada transição (27/11/2026). A largura/altura projetadas ajustam o FOV,
com margem e limite de 78°. Quando é necessário abrir o enquadramento para manter
ambos no quadro, essa abertura tem prioridade sobre o fechamento suave da lente.

A câmera observa o par de lado, preservando o hemisfério atual ao inverter
A/B. Uma zona morta angular (`YAW_DEADZONE_RAD = 0,22 rad`, ~12,6°) ignora
pequenas oscilações de orientação, e o giro acima dela é limitado a
`0,12 rad/s` (`YAW_RESPONSE = 0,25`) para evitar órbitas contínuas quando uma
transição gira os lutadores ou troca os papéis. Não há corte para uma segunda
câmera nem movimento aleatório contínuo.

## Evidência e adaptação

Na nova sonda REA/Ghidra `stadium_camera_probe`, Evidence
`ev_f51aa656b33b53f6f1e9e6ddbda281f6eacae3752ccc0722c5683bc0d9df467e`:

- `functions/functions/0x82c532b0.c` conecta tracks separadas `Camera(%d)` e
  `fov.Camera(%d)`, cujas strings estão em `0x8213a820` e `0x8213a810`.
  Há seleção de formas conforme modos em `+0x6c`, incluindo 3/4/5.
- `functions/functions/0x82ce00e0.c` carrega recursos
  `motion/CURCamera/%s.mpc`, com tabela de nomes em `0x83335f68`.
- `functions/functions/0x82ef7cd0.c` carrega separadamente `motion/camera.mpc`
  e `motion/cameraman.mpc`.

Essas observações estáticas sustentam a existência de conjuntos autorais e
tracks de posição/campo de visão. **Não demonstram os perfis numéricos,
velocidades, classificação por estados ou suavização usados neste protótipo.**
Esses parâmetros, o enquadramento de dois corpos e a política de segurança
da grade são escolhas de apresentação para no-gi, não reprodução exata da
câmera original nem observação de execução do jogo Xbox 360.

O follow-up `stadium_camera_followup_probe`, Evidence
`ev_ea3caa651be6930979b960697a489a2868ccabeb9e78f048fafed7e83568bf13`,
leu `0x82cdfb68`: a seleção de conjunto depende do prefixo da motion, com H
selecionando índice 14 e L índice 16. Isso corrobora conjuntos distintos para
famílias usadas no chão/finalizações, sem estabelecer os perfis numéricos
que escolhemos para Godot. `0x82bc2ce0` apenas grava um campo de modo; não
contém a fórmula de enquadramento.

## Câmeras autorais do original (29/11/2026)

O operador pediu as câmeras do original. Os pacotes `DAT/motion/CURCamera/*.mpc`
(17 arquivos) são clipes `YANM` de câmera e decodificam com o leitor do projeto.

**Observado nos dados:**
- cada folha tem trilhas de vetor livre (canal `0x0100`, descritor de 24 B
  `{ptr, contagem, escala, origem xyz}` e chaves de 8 B `{s16 dx, dy, dz, u16
  delta}`): posição da câmera (`0x6fe9af06`), alvo (`0x68a55211`) e três valores
  de lente (`0x69845291`). As folhas de finalização trazem duas câmeras;
- as folhas levam o nome da família de movimento que filmam: `H/A181/00A..00D`
  são quatro câmeras da guarda aberta, `H/D`, `H/J`, `H/Q` e `H/S` as outras
  posições de chão, `L/?020/00A` uma por finalização, `C/A7xx` e `C/B` clinch,
  `E/*` e `K/*` quedas e chaves de perna, `B/E`, `B/F`, `B/G` séries longas;
- as câmeras de chão ficam de 1,3 a 2,0 m de altura e de 1 a 2,6 m do par, no
  espaço do clipe em par (A na origem, B a 1 m). O protótipo usava no mínimo
  3 m de altura e 4,3 m de distância;
- os três valores de lente obedecem `tan(b/2) = tan(a/2) × 4/3` e
  `tan(c/2) = tan(a/2) / 1,25` (ex.: 55,0°, 69,5°, 45,2°).

**Inferência:** quais trilhas são posição, alvo e lente foi lido dos valores,
não do código. O terceiro valor de lente é tratado como campo de visão vertical
em tela larga.

**Implementação:**
- `tools/export_camera_shots.py` gera `godot/assets/cameras/original_shots.json`
  (658 câmeras, com as chaves afinadas a cada 15 quadros);
- `OriginalCameraShots` (`godot/arena/original_camera_shots.gd`) carrega as
  câmeras de chão (`H?18x`);
- `GrapplingCamera` assenta na câmera autoral quando a posição de chão tem uma
  (`GROUND_OPENGUARD`, `GROUND_HALFGUARD`, `GROUND_MOUNT`, norte-sul e a família
  `HS`); nas outras posições, em pé, no clinch, nas transições e no fim da luta
  continua o enquadramento do protótipo.

**Escolhas de protótipo:** entre as quatro alternativas, usa a mais próxima da
câmera atual; entra com a mesma suavização de antes; só usa a primeira chave de
cada câmera (o balanço de mão das chaves seguintes não é tocado).

**Finalizações:** quando uma finalização termina a luta, a câmera vai para a
primeira câmera autoral do clipe de desistência (`L?020_00A`,
`OriginalCameraShots.for_clip`). A segunda câmera de cada folha (`_cam1`) e o
corte entre as duas não são usados.

**Ajustes depois do teste do operador (29/11/2026):**
- no single leg a câmera ficava atrás do adversário, que cobria a ação com as
  costas (a pose bate com o clipe original; o giro da câmera era limitado a
  0,12 rad/s). `orbit_limit` acelera o giro até 1,4 rad/s quando o erro passa
  de 0,6 rad e volta ao giro lento perto da vista lateral;
- nas câmeras autorais a lente abre além do valor do original quando alguma
  cabeça, mão ou pé sairia do quadro (o operador: "não estão 100% adaptadas
  com zoom");
- a lente das tomadas de protótipo passou de 45–48° para **36°**, a do original
  (seção seguinte).

## `sys/pcam_v3`: a câmera de luta do original (29/11/2026)

**Observado no executável** (sondas `analysis/motion_assets/pcam_probe` e `pcam2_probe`):
- o carregador `0x82ed4f28` abre `sys/pcam_v2` e `sys/pcam_v3` e guarda os
  ponteiros em `0x83576fc0` e `0x83576fc4`; `0x82eda958` escolhe a tabela
  corrente (`0x83576fd4`) e `0x82eda978` a devolve (45 chamadas, todas no
  módulo de câmera em `0x82cd06c0`–`0x82cd87c0`);
- `0x82cd1218` mostra o formato: cabeçalho de `0x6c` bytes com 9 triplas
  `(deslocamento, n, m)`; cada tabela começa em `0x6c + deslocamento`, com
  `m × 8` bytes de índice e depois `n` registros.

**Observado no arquivo** (`game_x.mpc`, `sys/pcam_v3`, 37.408 bytes):

| Tabela | n | m | Registro | Conteúdo |
| --- | --- | --- | --- | --- |
| 0 | 107 | 0 | 16 bytes | número (float), código de posição (`A00`, `O02`, `B06`… `S27`), tipo (0, 1 ou 2) |
| 1 e 2 | 14 | 10 | 104 bytes (26 floats) | conjuntos de parâmetros de câmera |
| 3 | 1 | 1 | 60 bytes | um conjunto de 15 floats |
| 4 e 5 | 142 | 83 | 92 bytes | não lido |
| 6 e 7 | 7 | 4 | 104 bytes | não lido |
| 8 | 31 | 28 | 104 bytes | não lido |

Os 14 conjuntos da tabela 1 (campos 2 a 6 e 11 a 13):

| Conjunto | Campo 2 | Campo 3 | Campo 4 | Campo 5 | Campo 6 | Campo 11 | Campo 12 | Campo 13 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 20 | 350 | 30 | 0 | 36 | 100 | 0 | 1 |
| 1 | 20 | 450 | 10 | 10 | 36 | 100 | −5 | 50 |
| 2 | 20 | 400 | 10 | 10 | 60 | 50 | −5 | 50 |
| 3 | 20 | 300 | 30 | 150 | 36 | 50 | −20 | 50 |
| 5 | 30 | 150 | 30 | 300 | 36 | 100 | −10 | 50 |
| 7 | 50 | 200 | 30 | 350 | 36 | 200 | 0 | 50 |
| 9 | 20 | 300 | 30 | 150 | 36 | 200 | −20 | 50 |
| 12 | 15 | 100 | 30 | 150 | 36 | 250 | −20 | 50 |

Os conjuntos pares 2, 4, 6 e 8 repetem o ímpar anterior com campo 6 = 60 e as
duas primeiras marcas trocadas (1, 0 → 0, 1).

**Observado no consumidor** (`0x82cd6790`, que lê os conjuntos copiados para
`câmera+0x4d8` por `0x82cd16a8`, e `0x82cd61e8`; sondas `pcam3_probe` e
`pcam4_probe`):

| Campo | Uso lido no código |
| --- | --- |
| 4 (30; 10 nos conjuntos 1 e 2) | Ângulo em graus: `câmera+0x1ac` (radianos) vai até `campo4 × π/180`; em `0x82cd61e8` entra como `tan(campo4 × π/360)`. Significado não fechado |
| 5 | Ganho dessa aproximação (0 no conjunto 0: o ângulo não muda) |
| 6 (36; 60 nos conjuntos abertos) | Lente: `câmera+0x680 = campo6 + alargamento` (registros `0x82cd6208`/`0x82cd6270`; ver a medição no vídeo, abaixo) |
| 2 e 3 | Parâmetros do amortecedor do ponto de mira (`câmera+0x300`, via `0x82cd2868`) |
| 7 e 8 | Parâmetros do amortecedor de `câmera+0x280` |
| 11 a 14 | Convertidos para inteiro e usados como índice de nó do lutador |

`0x82cd61e8` projeta cinco pontos de cada lutador (cabeça, as duas mãos e os
dois pés) na tela e, quando algum passa das margens (tabelas em `0x8333a844`),
soma um **alargamento** a `câmera+0x680`, com velocidade limitada
(`0x8333a864`).

**Posição → conjunto (observado no arquivo, depois):**
- tabela 0: cada registro é `(0, número, código, tipo)`. Tipo 1 (em pé: `A00`
  quatro vezes com números 1 a 4, `O02` = 5, `N00`–`N02` = 1 a 3) usa as
  tabelas 1/2; tipo 0 (chão: `B..`, `C..`, `G..` … com números até 82) usa as
  tabelas 4/5;
- o índice de cada tabela (`m` entradas de 8 bytes) é `(primeiro registro,
  quantidade)` por número. Tabela 1: 0 → conjunto 0; 1 → conjuntos 1–2; 2 →
  3–4; 3 → 5–6; 4 → 7–8; 5 a 9 → conjuntos 9 a 13. Ou seja, `A00` carrega
  quatro pares (normal/aberto) e `0x82cd16a8` copia os quatro para a câmera;
- tabela 4 (chão): de 1 a 6 câmeras candidatas por posição, registros de 23
  floats como `(1, 1, 3, 0,24, 10, 40, 0,1, 120, 10, 0,25, 170, 1, 0 | 45 | 20
  | −20, 5, …)`. `0x82cd3c20` escolhe uma delas (sorteio ou índice pedido).

**Medição no vídeo de jogo do disco.** Há dois trechos de luta em pé, e eles
mostram câmeras diferentes:

| Trecho | O que é | Lente vertical | Distância | Altura | Inclinação |
| --- | --- | --- | --- | --- | --- |
| `DAT/mov/mode_car.wmv`, 94–106 s, com o HUD ("STAND UP SPARRING") | **Câmera de jogo** | 36° (da tabela) | cerca de 3,2 m | cerca de 1,35 m | cerca de 6° para baixo |
| `DAT/mov/mode_hlr.wmv`, 0–3 s, sem HUD (editor de melhores momentos) | Câmera de replay | cerca de 40° | cerca de 4,7 m | cerca de 3,5 m | cerca de 23° para baixo |

Como foi medido na câmera de jogo (quadro em 99 s): os lutadores ocupam 82% da
altura do quadro (1,7 m em guarda → quadro de 2,1 m; com 36° isso dá 3,2 m de
distância); as cabeças aparecem cerca de 3,8° acima do topo da grade do fundo
(a uns 8 m), o que põe a câmera a 1,35 m do chão; o horizonte fica um pouco
acima do centro do quadro (6° de inclinação). A câmera fica de lado para a
dupla, e os pés chegam à borda de baixo, atrás do HUD.

**Conclusão sobre a lente:** é o campo 6 de `sys/pcam_v3` (36 nos conjuntos
normais, 60 nos abertos), com alargamento quando alguém sai das margens.
**Correções deste dia:** duas leituras intermediárias foram desfeitas: lente de
30° com recuo da câmera (campo 4 mal lido) e câmera alta a 4,7 m (medida no
replay, não no jogo).

**Aplicado em `GrapplingCamera`:** em pé, no clinch e nas transições a câmera
fica a 3,2 m, a 1,35 m de altura, com lente de 36°; a lente abre quando o par
não cabe, com margens pequenas (6 cm em cima e embaixo, 15 cm dos lados),
porque no original os lutadores vão de uma borda à outra. No chão sem câmera
autoral: 2,8 m e 1,3 m (protótipo, na faixa das câmeras autorais). Quando as
paredes seguram a câmera perto demais do par, ela sobe para manter a distância
(`lifted`, regra de protótipo). Antes: 4,8 m, 3,2 m de altura mínima de 3 m e
lente de 45–48°, que era o enquadramento do replay, não o do jogo.

**Salto da câmera nas transições de chão (medido e corrigido, 29/11/2026).** A
regra de altura (antes o piso de 3 m, depois `lifted`) era aplicada à própria
câmera a cada quadro: quando uma transição de chão começava, ela subia até
1,6 m num único quadro (98 m/s) e depois viajava de volta. Agora o ajuste vale
só para o destino e a câmera chega lá com a mesma suavização de sempre; e uma
troca entre posições de chão mantém a tomada de chão (2,2 m, 1,4 m) em vez de
recuar para a distância de luta em pé.

| Transição | Caminho da câmera antes | Depois | Velocidade máxima antes | Depois |
| --- | --- | --- | --- | --- |
| Montada → cem quilos | 5,8 m | 3,2 m | 98 m/s | 2,6 m/s |
| Meia-guarda → cem quilos | 6,2 m | 4,2 m | 70 m/s | 3,0 m/s |
| Guarda aberta → cem quilos | 6,0 m | 3,4 m | 97 m/s | 2,9 m/s |

**Salto da lente (medido e corrigido, mesmo dia).** A lente abria de uma vez
para nunca cortar um membro: até 24° num único quadro em transições de chão
(varredura das 476 rotas). Agora ela sempre anda aos poucos, mais depressa
para abrir do que para fechar (`eased_lens`); o original também limita a
velocidade do alargamento. Depois: no máximo 3,2° por quadro, câmera a até
12 cm por quadro e giro de até 3,2° por quadro em todas as rotas, com duas
exceções não reproduzidas isoladamente (finalizações a partir da guarda aberta
e do norte-sul, 18–32 cm num quadro).

**Lacunas:** a altura e a inclinação vêm do vídeo, não do código; as margens de
tela e a velocidade do alargamento do original não foram portadas; a relação
entre os 107 códigos de posição e os conjuntos também não; com a câmera baixa o
fundo do estúdio (escuro, com pouca plateia) aparece muito mais, e isso não foi
tratado.


**Lacunas:** qual alternativa o jogo escolhe e quando corta; as câmeras de
clinch e quedas ainda não estão ligadas; `camera.mpc` e
`cameraman.mpc` não foram abertos; o amostrador do canal `0x0100` não foi
decompilado.

**Conferido:** testes (a câmera chega ao ponto autoral e os dois lutadores
ficam no quadro) e capturas no Windows de guarda aberta, montada e meia-guarda.

## Verificação e limites

`godot --headless --path godot -s tests/run_camera_tests.gd` executa testes
geométricos com `FakeFighterRig`: enquadramento de ambos, distância maior,
posições nas oito paredes, estados de apresentação, deslocamento do par,
antecipação limitada, continuidade ao deitar e trocar A/B, frequência de
atualização, limite de órbita e rejeição de tempos inválidos.

Os testes não aprovam a aparência visual. O operador deve conferir a leitura
dos corpos, os enquadramentos nas transições, a presença do estádio no fundo
e possíveis oclusões pelos lutadores/malhas. Não há raycast contra a geometria
visual do estádio; a segurança implementada cobre chão e limites da cage.

Documentação oficial consultada:
[Camera3D](https://docs.godotengine.org/en/stable/classes/class_camera3d.html),
[Node3D](https://docs.godotengine.org/en/stable/classes/class_node3d.html) e
[tipagem estática](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/static_typing.html).
