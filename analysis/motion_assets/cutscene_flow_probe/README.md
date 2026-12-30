# Cenas do pós-luta no original (sonda `cutscene_flow`)

Pedido do operador (29/12/2026): as comemorações que não usam a grade, os cortes de câmera quando a
luta acaba e o clipe em que a mão é levantada. Análise estática: 117 funções de
`0x822bc000`–`0x822c7000` (`functions/functions/0x….c`), a tabela `sys/cutscene` e os arquivos
`DAT/pms/pb` do disco. Nada foi visto rodando no original. O começo da leitura (fluxos de
`sys/pmflw` e formato do registro) está em `../belt_ceremony_probe/README.md`.

## Observado

### Quem escolhe a cena

| Endereço | O que faz |
| --- | --- |
| `0x822c4bf0` | Para cada passo do fluxo, chama o seletor do grupo. |
| `0x822c5050` | Do número sorteado para a cena de `pms/pb`. |
| `0x822bdbc8` | Lê o registro de uma cena. |
| `0x822c2230` | Grupo 410, comemoração: duas por lutador, com probabilidade. |
| `0x822c3b40` | Grupo 420, quem perdeu. |
| `0x822c3c20` | Grupo 430, os dois com o árbitro. Por lado do vencedor; decisão clara (200, 201) ou apertada (202, 203); empate a partir de 400; título soma 100. |
| `0x822c3e48` | Grupo 440, o braço erguido. |
| `0x822c38f8` | Grupo 411, no fim do tempo: 0 abatido, 1 em dúvida, 2 braço erguido, 3 de joelhos com os braços para cima. Pela diferença de pontos, e 70/30 no sorteio quando é pequena. |

Finalização: 410 → 420 → 430 → 440. No tempo: 411, 411 → 430 → 440. `450` é o 440 do outro lado;
`431`, `441` e `451` são as versões sem locutor.

### Arquivo da cena (`DAT/pms/pb/<id/100>_<id%100>.ypc.yz`)

- `YZLI` → tabela de nós (`cast(N)`, `Camera(0)`), cada um com um `YANM` do corpo e outro de onde ele
  fica na cena. **30 quadros por segundo**: os pulos caem como a gravidade pede a essa taxa (28,8 a 31,2
  quadros por segundo, mediana 30, `pms_scene leaps`); a 60, a queda seria de 4 g.
- `cast(0)` e `cast(1)` são os lutadores, `cast(2)` o árbitro, `cast(3)` em diante os córners e o
  locutor.
- A câmera tem três trilhas: posição, alvo (com um giro cujo uso não foi lido) e lente. A terceira
  componente da lente é o ângulo vertical em radianos.
- **O canal `0x0100` guarda passos, não posições:** cada chave soma na anterior, como no `0x8000`. Lido
  como posição, ninguém saía de um raio de 8 cm, e quem se ajoelhava ficava na altura de quem está em pé.
  Somado, 302400 desce 56 cm ao ajoelhar, 306400 corre num círculo de 3 m com a câmera atrás, e quem
  venceu anda de 5 a 13 m por cena.
- Os cortes estão na própria câmera: a posição salta de um quadro para o outro. Das comemorações sem
  grade, só 310500 e 316700 têm corte interno; nas outras, o corte é a passagem de uma cena para outra.
- Os dedos vêm chaveados no clipe, diferente dos clipes de luta.
- **O árbitro sai de cena por cima:** depois de soltar o punho e já fora do quadro, a posição dele salta
  de 30 a 1.000 m para o alto (quadro 171 em 360100). Ele não some à vista, mas o lugar dele aparece vazio
  depois: tocadas por 10 s (16 s com cinturão), 19 das 29 cenas de braço erguido e as 4 de cinturão o tiram
  antes do fim, e a câmera volta àquele ponto em 360000, 360100, 360200, 361800, 362100, 362700, 363500 e
  nas 4 de cinturão. O jogo o mantém em idle (`godot/arena/referee_rest.gd`).

### O que cada cena mostra

- **410:** 115 comemorações, 25 delas na grade. Elas trazem dois pontos de apoio das mãos (`dmy(0)` e
  `dmy(1)`) ou acabam a mais de 4,3 m do meio, onde a grade ficava: 300600, 300601, 300700, 300701,
  301000, 302000, 302001, 304500, 305200, 305900, 306000, 306300, 306700, 307700, 307800, 308000, 310600,
  311200, 311800, 316800, 316900, 317100, 317200, 317300 e 317500. Conferidas em imagem.
- **420:** 340400 é o perdedor sentado; 340000, 340200 e 340600 dependem dos córners em volta.
- **430:** três em linha, o árbitro no meio segurando os dois punhos, câmera a 3,3 m.
- **440:** 31 cenas de 12 a 38 s, `cast(1)` e o árbitro, câmera a cerca de 1 m do rosto de quem venceu. O
  árbitro solta entre 3 e 5,3 s, e depois quem venceu anda. 362900 é a do outro lado, e em 362800 o braço
  não sobe.
- **440 com cinturão:** 3650 a 3674, em `../belt_ceremony_probe/README.md`.
- **Empate:** 369500 (o árbitro ergue os dois braços) e 369501 (os dois se cumprimentam).

## No jogo

`tools/pms_scene` lê e exporta, `godot/tools/build_cutscenes.gd` monta `godot/assets/cutscenes/`, e
`PostBoutScenes` diz o que entra, com o motivo de cada cena de fora. O comando está no cabeçalho do
gerador.
