# Jogar com controle

O jogo usa o DualSense como referência, e todos os prompts mostram os ícones
PlayStation desenhados pelo projeto (`assets/ui/pad`, `tools/build_pad_glyphs.py`).
Por enquanto, nenhum texto menciona outro controle.

## Fundamentos

| Intenção | Botão | Quando usar |
| --- | --- | --- |
| Andar | LS | Em pé, em relação à câmera. Aproxime-se para alcançar o parceiro. |
| Pegada ou transição curta | □ | Em pé, faz o collar tie. No chão, depende da posição. |
| Double leg | L2 + RS ↑ | Em pé, a até 1,8 m. Abaixa o nível, atravessa as duas pernas e termina por cima, dentro da guarda fechada. |
| Finalização principal | ✕ | Por exemplo, a kimura no controle lateral. |
| Sair da posição | ○ ou L3 | Quando houver uma saída. Na finalização, solta a técnica. |
| Defender | R2 | Aperte quando o adversário iniciar a transição. Para outra defesa, solte e aperte de novo. |
| Conduzir a finalização | RS | O seu arco é sempre azul. Inclinação total para alcançar ou fugir; toque leve para ajustar. |

Em pé, o RS sozinho não faz nada: ele só dispara a queda com L2 segurado e o
gesto para cima. O clinch vem apenas do □. △ sozinho não tem função.

## Escolher uma técnica

**OPTIONS → Moves** mostra as técnicas disponíveis para o seu lado na posição
atual. No chão, um toque curto no RS escolhe a direção indicada. Volte o RS ao
centro antes do próximo gesto.

| Família de movimentos | Botões |
| --- | --- |
| Transição maior (no chão e no clinch) | L1 + RS |
| Queda | L2 + RS |
| Puxada de guarda, conforme a posição | L1 + L2 + RS |
| Variação de posição | R1 + RS |
| Escolher entre quatro finalizações ou entradas | L1 + ✕ / △ / ○ / □ |

## Disputa de finalização

O jogador controla sempre o arco azul. No ataque, use a inclinação total do RS
para alcançar o arco vermelho e diminua a inclinação para ficar centrado nele.
Na defesa, afaste o arco azul do vermelho. Com o RS todo inclinado o arco corre;
com toque leve ele se ajusta. O atributo de finalização e a estamina dão uma
pequena ajuda de mira. Detalhes: [finalizacoes.md](finalizacoes.md#velocidade-e-ajuste-do-cursor-adaptação-de-03122026).

## Learn to Play

Abra **Learn to Play** no menu principal. O cartão no canto superior direito
mostra a aula, um comando por linha e o estado atual. Não há relógio, juiz nem
cerimônia, por isso o modo abre mais rápido que uma luta.

| Direcional | Função |
| --- | --- |
| ◀ / ▶ | Aula anterior / próxima |
| ▲ | Repetir a aula |
| ▼ | Lista de aulas, com ✓ nas concluídas (▲▼ move, ✕ começa, ○ fecha) |

As aulas concluídas ficam salvas em `user://learn_to_play.cfg`.

| Aula | Posição inicial e objetivo |
| --- | --- |
| Footwork | Andar com LS. |
| First grip | Aproximar-se e fazer o collar tie com □. |
| Double leg | Chegar a 1,8 m ou menos e usar L2 + RS ↑. O cartão mostra a distância. |
| Side control to north-south | Por cima no controle lateral, RS ↑ leva o quadril em volta da cabeça de Red até o norte-sul, peito com peito, de frente para o quadril dele. |
| Break the grip | No collar tie, ○ empurra e desfaz a pegada. |
| Sprawl | Red tenta a queda a cada poucos segundos. R2 no início da queda faz o sprawl. |
| Finish a submission | ✕ no controle lateral ataca a kimura; o RS conduz até o tapout. |
| Escape a submission | Red encaixa a kimura; afaste o arco azul até escapar. |
| Choose a submission | Na montada, a aula pede primeiro o armlock (L1 + △) e depois o katagatame (✕). Uma escolha errada é explicada e a posição volta à montada. |
| Pull guard | No collar tie, L1 + L2 + RS ↑ puxa a guarda fechada. |
| Standing leg entry | A 1,0–1,8 m, L1 + △ faz o rolamento para o heel hook interno. |
| Take the back standing | No collar tie, □ conquista os dois underhooks; RS ↙ ou ↘ leva às costas. |
| Sweep from guard | Por baixo na guarda fechada, □ raspa e termina por cima no controle lateral. |
| Escape side control | Por baixo no controle lateral, RS ↙ ou ↘ recupera a guarda fechada. |
| Break the posture | Red tenta levantar a postura para abrir a guarda; R2 no início puxa a cabeça e mantém a guarda fechada. |
| Chain two submissions | Por baixo na guarda fechada, ✕ trava o triângulo; depois L1 + □ troca para o armlock. |
| Free practice | Treino livre; OPTIONS → Moves lista os comandos da posição. |

A defesa de postura usa a janela normal de defesa de transição e vale para
aquela tentativa. O jogo não simula uma quebra de postura que bloqueie todos os
ataques por um período.

## Menus, criação e carreira

Use o direcional para navegar, ✕ para selecionar e ○ para voltar. OPTIONS pausa
a luta e permite reiniciar ou voltar ao menu principal. Na carreira, L1 e R1
trocam de aba; no calendário, L2 e R2 mudam o mês. Os comandos contextuais
aparecem no rodapé. Na criação, ▲ e ▼ selecionam a linha, ◀ e ▶ ajustam o valor,
LS edita o corpo no painel de medidas e RS gira a prévia. □ abre a edição de
nome. No teclado de criação do atleta, navegue até a letra e confirme; □ apaga,
△ insere espaço e os botões superiores alternam o campo.

## Referências de design

O UFC 5 oferece uma camada assistida em que se escolhe o objetivo e uma camada
direcional para selecionar transições. Open Mat aplica essa distinção com
atalhos frontais e rotas no RS.
[Guia de transições da EA](https://www.ea.com/games/ufc/ufc-5/game-objects/tips-and-tricks-hub/game-object/how-to-transition)

As lições curtas seguidas de treino livre tomam como referência o Training
Centre e a Practice Arena do EA Sports FC.
[Modos de treino do EA Sports FC](https://www.ea.com/sports/news/which-fc27-mode-is-right-for-you)

O Learn 2K do NBA 2K25 dá acesso aos exercícios pelo menu principal. Essa é
também a entrada do tutorial no Open Mat. O equilíbrio entre velocidade e ajuste
do cursor de finalização segue a ideia do medidor de arremesso, em que os
atributos alargam a margem de acerto.
[Guia de modos do NBA 2K25](https://support.nba2k.com/hc/en-us/articles/41845263989011-NBA-2K25-Game-Mode-Breakdown)

## Queda: double leg

A double leg antiga (`MD100`) começava com o defensor já quase no chão (quadril
a cerca de 16 cm no primeiro quadro). Parecia que Red puxava guarda sem pegada e
o jogador passava a guarda. A rota agora usa o clip original `61200` do
catálogo de double leg, em que os dois começam em pé, e termina por cima na
guarda fechada (`GROUND_OPENGUARDCLINCH`). No original, esse clip pertence ao
estado `CLINCH_DOUBLELEG_CAGE`. No tatame, a validação visual cabe ao operador.
