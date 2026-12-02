# ADCC Opens e Trials

O Events Showcase oferece o ADCC Open. No cartão do Open, △
alterna entre eliminatória e final, ✕ inicia a luta e ○ volta. Na carreira,
a fase da chave escolhe o formato automaticamente. O calendário simulado
tem um Open mensal e Trials no ciclo já previsto pela carreira. Ganhar
Trials grava a classificação no save, exigida pelo
[ADCC World Championship](adcc_worlds.md). A carreira usa a divisão masculina
adulta avançada nos Opens e os limites próprios dos Trials.

## Regras jogáveis

| Fase | Eliminatória | Final |
| --- | --- | --- |
| 1ª metade | 3:00 sem pontuação | 4:00 só com pontos negativos |
| 2ª metade | 3:00 com positivos e negativos | 4:00 com positivos e negativos |
| Empate | Uma prorrogação de 3:00 | Uma prorrogação de 4:00 |
| Novo empate | Decisão do árbitro | Decisão do árbitro |

O placar utiliza pontos líquidos e exibe avisos e deduções acumulados.
As finalizações usam o sistema existente. O árbitro decide empates após a
prorrogação por tentativas efetivas de finalização, iniciativa e tempo de
controle, nessa ordem. A pontuação exige três segundos de estabilidade
fora de uma finalização. Queda ou reversão dá 2 na guarda ou meia-guarda
e 4 ao estabilizar em controle limpo fora da guarda. Queda terminando em
turtle fica sem pontos. Passagem e costas valem 3, montada e joelho na
barriga valem 2. Passar direto para a montada ou joelho dá 3 no total.
Costas e joelho podem pontuar de novo depois de três segundos fora da
posição.

Passividade recebe dois avisos em janelas de 15 segundos de jogo e depois
deduções de um ponto por janela. A fase sem pontos pode acumular a primeira
dedução para o início da segunda metade. Puxada voluntária e ajoelhar em pé
são aferidas após três segundos. Uma tentativa sustentada de single leg antes
da puxada isenta o atacante na adaptação atual. O relógio usa a escala 4×
(`BoutRules.GAME_CLOCK_SCALE`) dos outros eventos e as contagens de controle usam tempo de jogo.

O árbitro pausa por 0,75 s quando a luta cruza a borda do quadrado de 8 m.
Em pé sem contato, a saída é individual e os atletas voltam em guarda no
centro. Durante o combate pareado, a detecção usa o centro dos lutadores.
Uma posição pareada, incluindo um clinche ou uma finalização ativa, é
transladada para lá com seu estado preservado. O motor identifica saídas
deliberadas repetidas em pé quando um atleta está claramente fora e o outro
permanece dentro. No chão compartilhado, a pose é preservada e o árbitro
só pode atribuir a penalidade se houver autoria identificada.

As rotas disponíveis de chaves de pé e perna permanecem habilitadas. Uma
rota marcada com `adcc_foul` produz desclassificação quando proibida. O
bate-estaca só passa pela regra quando usado pelo defensor em uma
finalização encaixada. O jogo ainda depende do catálogo de animações
disponíveis. Não há posição jogável de joelho na barriga nem comandos
dedicados para faltas sem animação ou para fugir de propósito durante o
minigame com RS.

## Arena e transmissão

A cena `godot/scenes/arenas/arena_adcc_trials.tscn` serve aos dois eventos.
A quadra interior mede 46 × 72 m, com mureta azul chanfrada e corrimão. As
arquibancadas têm oito fileiras inferiores de cadeiras vermelhas e doze
patamares superiores de concreto com escadas amarelas. As treliças ficam
entre 16 e 18 m. O cenário tem acessos, galeria no fundo, mesas pretas com
identificação e monitores dos dois lados, telão ao norte e pódio ao sul.

A especificação escrita define 12 tatames em 2 × 6. Essa contagem prevalece
sobre os dez quadrados ilustrados nas plantas. A ilha mede 22,8 × 62,4 m e
tem 5 cm de altura, vinil chumbo com albedo, relevo e rugosidade, borda branca
de 0,60 m e corredor entre colunas de 2 m. As margens externas têm 1,2 m
e a faixa entre áreas da mesma coluna é compartilhada para caber na ilha.
Cada quadrado interno tem 36 placas chanfradas de vinil em fiadas desencontradas. As marcas ADCC e Fuji preservam a proporção da arte original. Cada mesa recebe um oficial sentado de frente para seu tatame. Dois corners ocupam cadeiras em pontas diagonais de cada área, além da faixa branca. A plateia ocupa os dois níveis de arquibancada e três fileiras laterais junto à quadra, com os corredores de acesso livres. As malhas sentadas são poses dos modelos de público do jogo, com oito silhuetas, 16 combinações de roupa e níveis de detalhe para a distância. A arbitragem ativa é no Mat 03.

As quatro paredes têm janelas altas com caixilhos. Placas junto à grade e bandeiras nos fundos identificam o evento. A iluminação usa 15 luminárias em 3 × 5, com seis difusores LED por luminária, uma luz direcional a 48° e uma luz cruzada fria no Mat 03 para destacar os atletas e o relevo das placas. O projeto usa o renderizador Mobile,
que não oferece SDFGI, e a arena procedural usa luz direta e ambiente no
lugar de lightmaps baked. Cadeiras, público distante, mesas e travessas
das treliças usam MultiMesh. Três lutas vizinhas usam os rigs existentes,
com materiais simplificados e frequência de pose reduzida quando o
orçamento de renderização baixa.

A introdução tem plano elevado da ilha. A câmera da luta acompanha de
lado, com inclinação de 35°. A tarja de transmissão segue a referência
enviada com vermelho à esquerda, azul à direita, bandeiras e nomes, aviso
e dedução junto de cada placar, logo e relógio ao centro. A faixa acima
mostra a fase e as chamadas do árbitro.
O cartão do ADCC Open usa uma captura em 1280 × 720 do renderizador Mobile, junto ao Mat 03. O enquadramento mostra o clinch, o árbitro, as lutas vizinhas e a arquibancada.

## Referências e validação

- Material do operador em `Downloads/adcc-opens-trials`, com os dois
  documentos Markdown, as plantas `adcc-2d-level*.webp` e
  `adcc-open-hud.png`.
- [ADCC Championship Rules & Regulations](https://adcombat.com/adcc-rules-regulations/)
  e [ADCC Weight Classes](https://adcombat.com/adcc-weight-classes/). O
  jogo segue a especificação do operador para o quadrado interno de 8 m.
- [Suporte do Godot a SDFGI](https://docs.godotengine.org/en/stable/tutorials/3d/global_illumination/using_sdfgi.html).
- `./tools/test` passou com 261 testes Python e 28 suítes Godot. As 185
  verificações de ADCC cobrem pontuação, estabilidade, fases, advertências,
  penalidades, prorrogação, saídas, seletor com controle, HUD e classificação
  na carreira. As capturas offscreen em Linux confirmaram o plano da arena,
  a tarja durante a luta e as três lutas de fundo. A validação visual e de
  desempenho no Windows com DualSense fica com o operador.

## Revisão das regras (01/12/2026)

A página oficial ([adcombat.com/adcc-rules-regulations](https://adcombat.com/adcc-rules-regulations/))
recusou a leitura automática (HTTP 403). A comparação foi feita com o guia
secundário [GrapplerHQ, "ADCC Rules 2026"](https://www.grapplerhq.com/grappling/adcc-rules/),
que diz ter sido conferido com as páginas oficiais.

**Batem com o guia:**
- **Tempos:** Trials / Opens 6 min (3 sem pontos + 3) e final 8 min (4 só
  negativos + 4); Worlds 10 min (5 + 5) e finais / superluta 20 min
  (10 + 10).
- **Prorrogações:** 3, 4, 5 e 10 min, uma só (duas nas finais do Worlds).
- **Pontos:** queda e raspagem 2 para a guarda e 4 para fora dela; passagem
  3; costas 3; montada 2; joelho na barriga 2; 3 s de estabilização; cadeia
  vale só a última posição (passagem → montada = 3).
- **Negativos:** puxar guarda (com a exceção do shot de mais de 3 s),
  passividade (dois avisos e depois −1), fugir do tatame repetidamente.
- **Finais:** slam só para escapar de finalização encaixada; empate sem
  pontos decidido pelo árbitro.

**Ajustado:**
- **Costas:** contam com ganchos **ou** triângulo de corpo (`AdccScoring.is_back`).
  Isso precisou de definição própria, porque na IBJJF o triângulo virou só
  vantagem.
- **"Sallavery" (montada alta):** conta como montada, não como guarda.

**A conferir no texto oficial:**
- se a prorrogação é morte súbita;
- os critérios exatos do árbitro;
- a regra de ajoelhar para evitar a troca em pé (vem da especificação do
  operador; o guia não a cita).
