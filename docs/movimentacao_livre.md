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

## Solução atual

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
