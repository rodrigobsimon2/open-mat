# Pós-luta, corners e HUD de transmissão (27/11/2026)

Pedido do operador:
- depois da finalização, o juiz separa os lutadores;
- o vencedor comemora;
- passa o replay da finalização;
- no fim, o juiz levanta a mão do vencedor;
- cada lutador tem equipe e corner (cutman) na beira do bowl;
- o HUD segue o da transmissão do UFC BJJ;
- a torcida fica menor e mais baixa (ver [torcida.md](torcida.md));
- o juiz veste camiseta, calça e meia pretas (ver [sfx_juiz.md](sfx_juiz.md)).

## Clipes originais (REA nas tabelas e render)

- `common_9.mpc` `J/B` (só a trilha A), ações `sys/acno` 900–919:
  - **acms 104:** `JB000`/`JB001` (sai da guarda e baixa as mãos), `JB05x` e
    `JB15x` (comemorações: braços para cima; `JB054–056` e `JB153–155` andam
    até 3 m para trás);
  - **acms 105:** `JB10x` (caminhadas: `JB101` recua 1,55 m, a volta ao canto;
    `JB103` recua 0,87 m).
- O conteúdo foi conferido renderizando os clipes no rig do lutador.
- Exportação: `python3 -m tools.export_paired_motion_library ceremony` gera
  `godot/assets/motion_extra/ceremony.res`, com 20 clipes.
- `Z/A000–A007` (`common_c.mpc`) também foram renderizados. São poses em pé
  longas, sem comemoração, e não foram usados.
- Não foi decodificado:
  - qual clipe o jogo escolhe para cada resultado (palpite: `JB05x` depois de
    finalização, `JB15x` depois de decisão);
  - o sistema de replay original (há só as vinhetas `DAT/bik/replay_in/out.bik`);
  - as câmeras da cerimônia.

## Sequência (`BoutCeremony`, `godot/arena/bout_ceremony.gd`)

1. **STOPPAGE:** a batida toca até o fim e o juiz corre para a parada (`JA417`
   etc.). A separação espera pelo menos 1,8 s e o momento em que o juiz entra
   nos lutadores: evento YATR 212, cerca de 0,72 s do gesto
   (`Referee.stoppage_signalled`), com limite de 6 s. Depois de decisão, a
   espera é de 0,6 s.
2. **SEPARATE:** cada lutador fica de pé onde está, de frente para o outro, e
   toca `JB101` (recua 1,55 m), com mistura de 0,9 s a partir da pose no chão.
   O juiz vai para o ponto médio (`Referee.Phase.STAND`).
3. **CELEBRATE:** o vencedor toca uma comemoração sorteada entre as que o mantêm
   dentro do centro plano (margem de 0,8 m) e longe do perdedor. O deslocamento
   final de cada clipe foi medido no rig (`CELEBRATION_TRAVEL`). Duração máxima
   de 7 s.
4. **REPLAY** (só em finalização): `ReplayRecorder` grava as poses do juiz e dos
   lutadores a cada quadro, numa janela de 8 s, e congela 1,5 s depois da batida.
   O replay mostra de 4 s antes a 1,5 s depois da batida, a 0,6× de velocidade,
   com câmera baixa orbitando a partir do lado oposto ao juiz e a faixa `REPLAY`.
5. **ANNOUNCE:**
   - O juiz fica no centro, de frente para a câmera, com o vencedor à esquerda
     dele (+X, então `JA408`) e o perdedor à direita.
   - Os lutadores tocam `JB001`. Câmera fixa a 4,4 m.
   - Um `TwoBoneIK3D` sobe o braço do vencedor (mão 0,58 m acima do ombro), e
     outro leva a mão do juiz ao pulso dele, 0,1 m abaixo da mão.
   - A força do IK acompanha a janela do gesto (`JA408` 0,8–3,6 s, `JA409`
     0,4–3,6 s), medida pela altura da mão do juiz.
6. **DONE:** o placar mostra o resultado.

Em decisão não há replay. Em empate não há comemoração nem mão levantada.
`restart_bout` limpa tudo e volta à câmera da luta.

## Corners (`CornerTeam`, `godot/arena/corner_team.gd`)

- Três pessoas por lutador (técnico, segundo e cutman), em pé no piso do estúdio
  logo atrás da borda do bowl (apótema 6,73 m), atrás do lado de cada um,
  olhando para o centro.
- A borda fica 1,43 m acima desse piso. Eles sobem num degrau de 30 cm para
  apoiar o peito na borda. Antes ficavam em cima da borda; o operador corrigiu.
- Malha do lutador vestida por `RefereeOutfit` com a camisa do corner
  (vermelha ou azul), calça preta e tons de pele variados.
- Durante a luta tocam `JA000` (em pé) e `JA020` (o cutman agachado). No fim, o
  corner vencedor comemora com os `JB05x` que ficam no lugar, e o perdedor toca
  `JB000`.
- É protótipo: o jogo original não tem equipe de corner para este local.

## HUD de transmissão (`ScoreboardHud`, `godot/arena/scoreboard_hud.gd`)

Fica na **parte de baixo da tela** (pedido do operador). A estamina é uma faixa
fina logo acima de cada painel.

- Segue a referência do operador:
  - painel vermelho à esquerda (bandeira + nome);
  - no centro, logo UFC BJJ, relógio e caixa do round, com um traço por round
    que falta;
  - painel azul à direita;
  - etiqueta vermelha da categoria sob o relógio, que mostra o resultado no fim.
- Painéis inclinados (`BroadcastPanel`) e estilo em `BroadcastStyle`.
- A estamina virou uma faixa fina sob o painel de cada lutador (`StaminaHud`).
- Os nomes, países e a categoria são `@export` em `GrapplingArena`, com valores
  fictícios.
- **Logo:** arte enviada pelo operador, recortada sem "OPENS" e com o fundo preto
  convertido em transparência: `assets/hud/broadcast/ufc_bjj_logo.png`.
- **Fonte:** Barlow Semi Condensed (SIL OFL, `assets/hud/broadcast/fonts/`).
  Substitui a fonte da transmissão, que é proprietária do UFC e não está no
  disco do jogo. Para trocar, basta mudar `BroadcastStyle.FONT_*`.
- **Minigame de finalização e menu Start** no mesmo estilo:
  - faixa inclinada com título e etiqueta vermelha de estado;
  - painel grafite;
  - arcos e medidor nas cores do corner de quem ataca e de quem defende;
  - botões inclinados que ficam vermelhos no foco;
  - fonte Barlow.
- **Bandeiras:** flag-icons (MIT, `assets/hud/broadcast/flags/`): br, ca, us, jp, gb.

## Testes

`godot/tests/run_ceremony_tests.gd` (64) cobre:
- as partes da roupa;
- a escolha da comemoração;
- a janela do braço;
- os corners na borda;
- o público pequeno;
- o HUD;
- a sequência completa da finalização, com mão acima da cabeça;
- decisão, empate e restart.

## Pendências para o operador

- Ver a sequência: a mistura do chão para o de pé na separação (não há clipe de
  levantar ligado) e a janela do replay.
- Conferir se a pose do braço levantado convence.
- Avaliar se a fonte livre basta ou se há o arquivo da fonte original.
