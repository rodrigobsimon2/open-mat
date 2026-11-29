# Movimentação livre em pé — base firme com passos procedurais (24/11/2026)

## Histórico e causas (medidas)

1. **Primeira versão**: loops "no lugar" a 1,35 m/s constantes, tronco da
   guarda do idle congelado → "enrijecido".
2. **Segunda versão (descartada)**: passos originais `AA7xx` com deslocamento
   real. Rastreio: são **giros com troca de base** (pé da frente vai para
   trás, quadril gira 20–180°), não o andar do LS — as tabelas `wazatbl`
   ligam `AA2xx/AA6xx` só a comandos do RS (finta, investida, entrada de
   queda). Resultado: "abrindo o passo".
3. **Colapso de ossos/malha** (capturas do operador): 143 dos 167 ossos nunca
   são animados (gordura `l_/r_fat_*`, torção, dedos, rosto). O espelhamento
   em tempo real gravava chaves para eles refletidas no lado errado (pares
   `l_`/`r_` e `FingerNub`/`Finger0Nu` não reconhecidos) e nada os corrigia
   depois — afetando inclusive clipes normais (vermelho no turtle).
   Correções: `MirrorBaker` só grava os ossos que o clipe anima; pares
   `l_/r_` e irregulares mapeados; todo quadro os ossos voltam ao repouso
   antes da amostragem; biblioteca espelhada do turtle regenerada. Depois:
   desvio máximo de comprimento de osso 3,7 cm (variação normal), antes 1,2 m.

## Caminhada original em oito direções (28/11/2026)

Reclamação do operador: a locomoção e a fluidez são o que mais incomoda. O
deslizamento do idle com passos procedurais (seção "Solução anterior") saiu.

**Do original** ([locomocao_papeis_xenon.md](locomocao_papeis_xenon.md)):
- os ciclos `AK100_00..07` de `navigation.mpc` (ações 1012–1019, estado `WALK`),
  janela de laço nos quadros 0–45;
- a escolha do par: setor `i = int(ângulo × 4/π) & 7`, clipes `i` e `i + 1`,
  fração dentro do setor (`0x82d7b590`, `0x82d7ab48`);
- a curva cúbica da fração (`0x82e47bf8`).

**Medido no rig:** `_00` anda para a frente (+Z), `_02` para −X, `_04` para
trás e `_06` para +X, em passos exatos de 45°, a 1,33–1,54 m/s. O protótipo
andava a 1,0 m/s (0,7 para trás).

**Implementação:**
- `tools/export_paired_motion_library.py navigation` gera
  `godot/assets/motion_extra/navigation.res` (8 clipes).
- `DirectionalWalk` (`godot/arena/directional_walk.gd`) mistura os dois ciclos
  vizinhos sobre o idle `AA000`. O deslocamento vem da trilha `Bip` de cada
  ciclo: o corpo anda pela velocidade média do ciclo e a pose guarda só a
  oscilação em torno dela.
- `StandingLocomotion` usa isso para os dois lutadores (o vermelho pelo mesmo
  caminho da IA). `FootLock` só age parado.
- Se o corpo do oponente segura o passo, o ciclo some em vez de marchar no
  lugar (`traction`).

**Protótipo, não decodificado:** a transição entre idle e caminhada (0,2 s; os
pesos de grupo de `0x82b9d1e0` não foram rastreados), a escala do ciclo pela
inclinação do analógico, e o giro em direção ao oponente.

**Defeito achado e corrigido no caminho:** a emenda do laço do idle ativa uma
mistura de pose por um instante; a camada da caminhada zerava nesse momento,
o que daria um tranco a cada 2,4 s.

**Pé de apoio (29/11/2026):** o escorregão do pé de apoio vinha do
decodificador, que descartava a camada de refinamento da rotação de todos os
clipes do jogo. Corrigido e regenerado: de 8–24 mm para 1–11 mm por quadro,
ainda com picos sem causa identificada. Ver
[fisica_animacao_3d.md](fisica_animacao_3d.md#camadas-de-refinamento-da-rotação-29112026).

**Conferido:** `./tools/test` e tiras de capturas andando em três direções
(renderização por software). Não foi jogado com controle.

## Solução anterior (até 28/11/2026)

- `StandingLocomotion`: corpo desliza com aceleração suave (1,0 m/s para a
  frente, 0,85 para os lados, 0,70 para trás) e o idle original `AA000`
  continua tocando (guarda, respiração, tronco vivo).
- `FootLock` (passos procedurais de base fixa, step-drag):
  - cada pé fica plantado no mundo (travado só em X/Z; a altura vem da
    animação, para não brigar com o apoio no chão);
  - quando o corpo o leva 18 cm do ponto de base (5 cm parado), o pé passa em
    arco (0,14–0,20 s, 5 cm de altura) até onde o ponto de base estará no
    pouso; os pés alternam; **nunca os dois no ar** (com os dois no ar o
    apoio afundava o corpo — agachamento medido 0,33 m);
  - passo urgente se a perna de apoio passar de 3% além do idle ou de 99% do
    alcance; se a perna de apoio está esticada (98%) enquanto o outro pé está
    no ar, o corpo espera o pouso;
  - IK analítico de dois ossos (comprimentos e plano do joelho preservados).
- Desativado em mistura de pose e em qualquer clipe que não seja o idle em pé.

## Medidas (90 quadros por direção)

Pé apoiado: pior quadro 2,2 mm (antes ~400 mm em reposicionamento); nunca
dois pés no ar; pélvis a no máximo 6 cm do idle; pé esquerdo sempre à frente
(base nunca troca). Capturas renderizadas conferidas andando e parado.
Validação da sensação com o operador.

## Saltos e quadros quebrados (24/11/2026, 2ª validação)

Relato: "há saltos e quebra de quadros" (braços abertos, cabeça torta, os dois
lutadores sobrepostos). Causa: a correção do colapso passou a voltar **todos**
os ossos ao repouso a cada quadro; quando um clipe de passada única termina, ou
na emenda do loop do idle, o `AnimationPlayer` não reaplica a pose — o
esqueleto ficava em repouso naquele quadro (em repouso os dois corpos estão na
origem, daí a sobreposição). Agora só os ossos de ajuda nunca animados voltam
ao repouso (`FighterRig.helper_bones`); os animados mantêm a última pose.

Teste `godot/tests/run_frame_continuity_tests.gd`: sequência real (andar,
clinch, transições, finalizações, saídas) com no máximo 0,30 m por quadro por
osso; pior caso medido 0,18 m (pulo autoral do flying armbar). Com o reset
total reintroduzido, o teste mede saltos de 0,5–1,3 m na emenda do idle.

## Troca de direção sem salto (29/11/2026)

**Medido** (24 s de movimentação livre com trocas de direção a cada 1,8 s, sem
janela): ao passar de "para trás" para uma diagonal, os dois pés do lutador
saltavam 61 cm num único quadro e a mão 24 cm. O par de clipes da caminhada
(`sector_mix`) trocava de uma vez quando a direção do analógico mudava.

**Aplicado:** a direção da caminhada gira até a pedida pelo caminho mais curto,
a 360° por segundo (`DirectionalWalk.turned_sector`, `AIM_SECTORS_PER_SEC`);
saindo do parado ela começa direto na direção pedida. Depois: pés a no máximo
12,6 cm por quadro (o próprio passo), mão 8,8 cm.

**Protótipo:** a taxa de giro. Como o original suaviza a direção não foi lido;
`0x82e47bf8` só dá a curva dentro de um setor.

