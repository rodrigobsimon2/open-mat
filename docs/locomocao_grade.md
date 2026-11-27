# Movimentação livre e contato com a grade — 24/11/2026

LS move o lutador azul no plano da câmera, com zona morta radial de 0,20.
Não há vínculo de distância máxima ao oponente nem órbita imposta ao inclinar
para os lados. Os lutadores se orientam suavemente um para o outro. A projeção
do deslocamento contra o corpo adversário preserva movimento tangencial e
impede cruzar o oponente. O vermelho não é empurrado pelo simples avanço do LS.

Os passos usam as pernas dos clips originais AA220/354/700/702, com tracks do
tronco/braços substituídas pela guarda do idle AA000. Essa camada é adaptação:
as animações de passo não devem parecer tentativas de pegada. As animações
originais não foram sobrescritas. O módulo recebe os dois rigs pelo pai.

A entrada do clinch continua pelo **RS**, sem requisito de R1. O gesto deve
partir do centro e atingir magnitude 0,75. RS mantido não repete a ação;
andar com LS desarma o gesto, evitando uma tentativa enfileirada ao soltar LS.
Exceção (24/11/2026): com L2 segurado o shot (double leg) vale andando; ver
[chaves_perna_guarda.md](chaves_perna_guarda.md).
L1+RS e L2+RS continuam selecionando as ações modificadas.

## Evidência e limites

Reutilizadas as análises REA/Ghidra do original registradas em `grappling.md`:
`controller_bridge_probe` (`ev_f21460b94aa31a79bf241dec0cd76bf53136e9e2bd0d421fd3506fbbfc979129`),
`grappling_cmd_probe` (`ev_8fa4dffa496d6e06bed4efdf0af663e7937775eb9522365fb93af6c3e2169f7b`)
e `cmd_map_final_probe`
(`ev_ebf67abf30e3d94bce948ca5fb564b573e5c59fc9dfd5f6d0ea25ca74448b942`).
O original quantiza LS e RS separadamente em 0x82d83358; a tabela física em
0x821504e8 gera comandos RS 1001..1008 e gestos 1060..1067, com modificadores
em 0x82d834e8. Isso sustenta manter o clinch no RS. O protótipo continua usando
rotas curadas e um reconhecedor simplificado; não replica a tabela inteira
nem a leitura de arcos. Não foi executado o jogo Xbox 360.

A grade já possuía StaticBody3D e caixas, mas os lutadores tinham Area3D
sensores movidos pela animação. Sensores não bloqueiam transformações.
`CageContact` agora projeta as esferas YCX reais contra os oito planos internos
(4,63 m de apótema, descontando meia espessura de parede 0,10 m e folga 0,015 m).
A correção acontece depois de amostrar poses e apoiar no tatame, incluindo
transições e fim da luta. Em pé cada rig desliza separadamente; em pares move-se
o anchor compartilhado, preservando os contatos entre os lutadores.

É resposta cinemática lateral, não ragdoll nem simulação de deformação da grade.
Não adiciona as posições específicas de grappling encostado na grade do original.
Testes usam rigs reais, as oito paredes, chão, armlock, pegada independente dos
passos e volume completo dos dois lutadores. A validação de aparência, ritmo dos
passos e contato visual com a grade continua com o operador.
