# UFC BJJ Opens: regras, placar e arena (03/12/2026)

Fonte: pasta do operador `Downloads/ufc-open-bjj` — "UFC BJJ Opens Rulebook"
(`UFC RULES V4.pdf`) e quatro fotos do evento (`ufc-bjj-open-1..4.jpg`).
Aprovação visual pendente do operador.

## Conjuntos de regras (`BoutRules`)

| id | Luta | Formato |
| --- | --- | --- |
| `ufc_bjj_opens` | Chave, faixa preta adulto | 1 × 6:00 com pontos positivos e negativos |
| `ufc_bjj_opens_final` | Final de ouro, faixa preta | 6:00 só finalização (apenas pontos negativos), 1:00 de descanso, 4:00 de prorrogação com pontos |

No EVENTS SHOWCASE é o quinto cartão; △ alterna entre luta de chave e final.
Relógio de jogo 4× como nos outros eventos. Transmissão: UFC Fight Pass.

## Placar (`OpensMatch`, estende `IbjjfMatch`)

| Regra do livro | No jogo |
| --- | --- |
| Pontos após 3 s de controle: queda 2, raspagem 2, passagem 2, montada 4, costas 4, cumulativos (queda direto na montada = 6) | Igual. A passagem vale 2 (no IBJJF, 3). |
| Joelho na barriga 2; por cima após puxada dupla 2 | Sem posição no jogo. |
| Sem vantagens | Quase-ponto e tentativa de finalização não aparecem no placar; a tentativa conta para a decisão do árbitro. |
| Ponto negativo desconta do placar; aviso antes; 5 = desclassificação | Igual. O placar pode ficar negativo. |
| Amarração: 10 s sem progredir, em qualquer posição, inclusive montada e costas | "STALLING WARNING" aos 10 s e ponto negativo aos 16 s, em segundos reais. Quem está por baixo de passagem, montada ou costas está defendendo. Os dois parados = um ponto negativo cada. |
| Puxada de guarda ilegal: aviso, depois ponto negativo | Quem puxa e não inicia ação em 4 s: aviso na primeira vez, ponto negativo depois. |
| Empate: vence quem marcou o último ponto; 0 a 0 = decisão do árbitro (tentativas de finalização, ação, controle) | Igual. |
| Os dois com pontos negativos: perde quem recebeu o mais recente | Aplicado quando o placar está empatado. |
| Final de ouro: regulamentar só finalização; pontos negativos passam para a prorrogação | Igual; a faixa do placar mostra o período. |
| Sem slams; traje 90% preto | Não implementado: os atletas usam o próprio kit. |

Escolhas de protótipo: os 16 s do ponto negativo, os 4 s da puxada e o empate
perfeito na decisão do árbitro indo para o canto azul.

## Fora da área

A área de luta é o octógono desenhado no tatame. O jogo usa apótema de 4 m
(8 m de largura), lido das fotos, não do livro. `IbjjfAreaExit` passou a medir
também em octógono: em pé, reinício em pé no centro; no chão com posição
estabilizada (3 s), mesma posição no centro; scramble, em pé; finalização que
sai da área, 2 pontos para o atacante (fora do período só-finalização) e
reinício em pé. O limite físico fica a 5,2 m.

## Arena (`UfcOpensVenue`, `UfcOpensProps`, `UfcOpensStands`, `UfcOpensLighting`)

Piso de arena com as luzes da casa apagadas e os tatames acesos:

- campo de tatame branco de 36 × 24 m com seis octógonos de linha vermelha
  (3 × 2), numerados; a luta acontece no OCTAGON 2 (fila da frente, meio);
- barricadas pretas na frente e nas laterais com faixas "UFC BJJ OPENS", sete
  tendas pretas atrás, uma mesa de pontuação com monitor por octógono;
- quatro arquibancadas escuras com público esparso, parede e teto quase pretos
  e o telão da arena no fundo com a marca UFC BJJ e o nome do evento;
- luz: uma principal com sombra sobre o OCTAGON 2, contraluz fria, dois
  preenchimentos, uma poça de luz por octógono vizinho e duas lavagens azuis
  fracas nas arquibancadas; ambiente a 0,26.
- lutas simuladas em três octógonos vizinhos (fora do modo headless).

O placar reaproveita a faixa do IBJJF sem a coluna ADV e com PEN escrito NEG;
um HUD próprio do evento fica para depois (decisão do operador sobre HUDs).

## Limites

- O evento não entra no calendário da carreira; só no EVENTS SHOWCASE.
- Sem imagem do local no cartão do showcase (falta captura no Windows).
- Divisões de peso, chave com disputa de 3º lugar e painel de três árbitros da
  final não foram modelados.

Testes: `godot/tests/run_ufc_opens_tests.gd` (81).

## Carreira (03/12/2026)

- **UFC BJJ Opens** entram no calendário nos meses ímpares, semana 3, com
  inscrição aberta (US$ 120), regras `ufc_bjj_opens` e final `ufc_bjj_opens_final`
  (`CareerCalendar._ufc_open`, `CareerSession`).
- **Convite para o UFC BJJ Fight Night** (meses pares, antes só com contrato):
  `CareerUfcInvite` confere toda semana três marcas e, com as três, o convite do
  próximo card chega à caixa de entrada: **3 vitórias por finalização na
  carreira, 3 eventos disputados e 1000 de hype**. Aceitar libera só aquele card
  (+250 hype); a bolsa de convidado é US$ 2.000 + US$ 2.000 pela vitória. O card
  bloqueado mostra o progresso: `INVITE ONLY · 3 SUB WINS (1) · …`.
- As três marcas e as bolsas são valores de protótipo. O contrato (2500 de hype,
  4 vitórias) continua existindo e paga mais.
