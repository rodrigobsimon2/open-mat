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
  `godot/assets/motion_extra/ceremony.res`, com 23 clipes.
- `Z/A000–A007` (`common_c.mpc`) também foram renderizados. São poses em pé
  longas, sem comemoração.
- Não foi decodificado:
  - qual clipe o jogo escolhe para cada resultado (palpite: `JB05x` depois de
    finalização, `JB15x` depois de decisão);
  - o sistema de replay original (há só as vinhetas `DAT/bik/replay_in/out.bik`);
  - as câmeras da cerimônia.

### Medições no rig (28/11/2026)

Feitas tocando cada clipe no rig do lutador e lendo pelve, cabeça, ombros e mãos.

**Observado:**

| Clipe | Duração | O que o corpo faz |
| --- | --- | --- |
| `JB050_00` | 3,4 s | só baixa a guarda (mãos na altura do quadril) |
| `JB051_00` | 8,5 s | dois braços para cima (mãos a 1,9 m) |
| `JB052_00` | 6,6 s | um braço sobe no fim (mão 0,9 m acima da pelve) |
| `JB053_00`, `JB151_00` | 8,7 s | anda 1,1 m para o lado e ergue os braços |
| `JB150_00` | 9,2 s | dois braços para cima e giro |
| `JB054–056`, `JB153–155` | 7–10 s | anda de 1,5 a 3 m para trás com os braços baixos |
| `IA000_01` (`common_9.mpc`) | 3,3 s | leva as duas mãos à cabeça (0,14 m), agacha (pelve a 0,50 m) e volta à guarda |
| `IA011_00` (`common_9.mpc`) | 2,7 s | em pé, abaixa a cabeça (de 1,62 para 1,28 m) e segura |
| `ZA005_00` (`common_c.mpc`) | 11,3 s | em pé, balançando, cabeça baixa |
| `JA408_00` (juiz) | 4,8 s | dá um passo de 0,52 m à frente; mão esquerda estendida a 1,55 m de altura (0,62 m à esquerda, 1,02 m à frente) e mão direita baixa a 1,05 m (0,40 m à direita, 0,90 m à frente), de 1,2 a 3,0 s |
| `JA409_00` (juiz) | 5,3 s | espelho do `JA408`, mas o passo também vai 0,36 m para a direita |

**Inferência:** as duas mãos do `JA408` terminam perto dos pulsos de lutadores
parados a cerca de 0,72 m de cada lado e 0,8 m à frente do ponto de partida do
juiz. Isso sugere que no original ele segura os dois pelo pulso. A formação do
anúncio foi montada a partir disso.

**Lacunas:**
- nenhuma entrada de `sys/acno` cita `I/A` ou `Z/A` pelo nome (todas aparecem
  como `IA00200`), então o papel desses clipes no jogo original não está
  decodificado. Eles são usados aqui pelo que o corpo faz, não por evidência de
  que o original os toca na derrota;
- não se sabe qual clipe o lutador toca no original enquanto o juiz o segura.
  `common_9.mpc` tem folhas pareadas A/B em `I/A001/11–16` e `I/B` (183 folhas)
  ainda não renderizadas, candidatas a essa cena.

## Fluxo original do fim da luta (REA, 28/11/2026)

Pedido do operador depois de ver o protótipo: "super mecânico; vasculhe o game
original". Recorte `analysis/motion_assets/post_bout_probe` (Ghidra 12.1.3 pelo
REA, linguagem `PowerPC:BE:64:Xenon`, evidência `ev_817d7a5e…`, carrier
`dab488ce…`). Alvo: `extracted/default.analysis.elf`. É análise estática de
pseudocódigo: não demonstra execução.

**Observado no código:**

- **Sorteio de comemoração.**
  - `0x82b96d70(lutador, restrito)`: sorteia entre as ações 908–913
    (`JB051`–`JB056`); com `restrito != 0`, só 908–910 (`JB051`–`JB053`).
  - `0x82b96cc8(lutador, restrito)`: sorteia entre 914, 915, 917, 918 e 919
    (`JB150`, `JB151`, `JB153`, `JB154`, `JB155`); com `restrito != 0`, só
    914–915. A ação 916 (`JB152`) não entra.
  - `restrito` vem de `0x82d68000(lutador)`, que compara um ângulo com um
    limite (`fRam8333b718`, em graus).
- **A comemoração é encadeada pelo próprio clipe.** `0x82c63b10` resolve a
  "próxima ação" de um evento de clipe. Para os códigos 3000/3001 ela chama
  `0x82b96d70` quando o lutador ou o parceiro tem alguma marca de resultado
  (`0x82b96218`: campos `+0xef0`, `+0xef8`, `+0xf00`, `+0xf04`, `+0xf08`,
  `+0xf0c`); sem marca, e com `+0x39ec` ligado, chama `0x82b9e800`.
  Os clipes `JB000`, `JB001`, `JB100`, `JB101` e `JB103` carregam exatamente
  o evento YATR 223 com `a = 3000`, `b = 3001` no último quadro.
- **Estado em pé depois do fim** (`0x82e41f80`, modo em `lutador+0x39d0`):
  - modo 1: ação 904 (`JB100`), ou 905 (`JB101`) / 906 (`JB103`) conforme o
    parceiro já tenha saído (`+0x39d8`);
  - modo 2: um sorteio (`0x82ecf7e8(0xe, 0)`) dá 0 a um lutador e 1 ao outro em
    `+0x39dc`. Quem não tem `+0xefc` e cujo parceiro tem recebe a comemoração
    de `0x82b96cc8` (`JB15x`); o outro recebe 904 (`JB100`);
  - grupo 20 de `sys/acms` (os `JB0xx`): quem está em 902/903 continua em
    `JB050_00` ou `JB050_01` conforme `+0x39dc`. No modo 1, se o juiz existe e
    o tipo de anúncio dele (`juiz+0x76a8`) é 0, o lutador recebe a ação 907
    (`JB102`) com um parâmetro de lado, seguido de `0x82c5ec60(lutador, 0)`.
- **Anúncio do juiz** (`0x82e94378`): tipo 1 → `JA406`, tipo 2 → `JA408` ou
  `JA409`, tipo 3 → `JA407`, tipo 5 → `JA413`, tipo 4 → nada. O lado no tipo 2
  vem de `0x82cb7468`: olha o registro do lutador vencedor
  (`0x822c2840(id) + 2 == 5`) e inverte com `juiz+0x7724`. Não é geometria.
- **Eventos dos clipes `JB102_00/01`** (0,60 s e 0,85 s): 26 no quadro 0, 243 e
  244 no quadro 21/30, e 223 com códigos 20/21 no fim.

**Inferência:**

- A ordem do vencedor no original é uma corrente de clipes, não fases com
  cortes: `JB000`/`JB001` (baixa a guarda) → no último quadro, comemoração
  sorteada `JB051`–`JB056` → caminhada `JB10x` → espera `JB050_00/01` → `JB102`
  quando o juiz vai anunciar. É isso que dá a fluidez que o protótipo não tem:
  hoje os dois são postos de pé e tocam `JB101` antes de qualquer comemoração.
- As listas "restritas" tiram justamente os clipes que andam de 1,5 a 3 m para
  trás (`JB054`–`JB056`, `JB153`–`JB155`): o teste de ângulo parece ser "há
  espaço atrás".
- Os modos 1 e 2 parecem ser fim por interrupção e fim por decisão, e `+0xefc`
  a marca de derrota por decisão. No modo 2 os dois esperam em `JB050` e só o
  vencedor comemora com `JB15x`.
- `JB102` é o candidato ao momento em que o lutador se junta ao juiz para a mão
  levantada (eventos 243/244 = vínculo?).

**Lacunas:**

- `0x82b9e800` (o que o lutador sem marca de resultado faz, provável perdedor)
  e `0x82c5ec60` não estão em nenhum recorte.
- O que os eventos 26, 243 e 244 fazem, e os códigos 20/21 de "próxima ação".
- O que o perdedor faz depois de uma finalização. Nada lido aqui o põe de pé.
- Os dois chamadores de `0x82b96cc8` em `0x82ea3dd8` e `0x82ea4da8` são de
  outro estado (`acms+8 == 0x515`), ainda não identificado.
- A apresentação antes da luta (entrada, câmeras, gráficos) não foi olhada.

**Estado do protótipo frente a isso:** a cerimônia atual (seção seguinte) ainda
não segue essa corrente. É o próximo trabalho.

## Sequência (`BoutCeremony`, `godot/arena/bout_ceremony.gd`)

1. **STOPPAGE:** a batida toca até o fim e o juiz corre para a parada (`JA417`
   etc.). A separação espera pelo menos 2,1 s e o momento em que o juiz entra
   nos lutadores: evento YATR 212, cerca de 0,72 s do gesto
   (`Referee.stoppage_signalled`), com limite de 6 s. Depois de decisão, a
   espera é de 0,6 s.
2. **SEPARATE:** cada lutador fica de pé onde está, de frente para o outro, e
   toca `JB101` (recua 1,55 m), com mistura de 0,9 s a partir da pose no chão.
   O juiz espera a 1,15 m da linha entre os dois, do lado em que já estava
   (`BoutCeremony.aside_spot`), para não cruzar entre eles.
3. **CELEBRATE:**
   - O vencedor toca uma comemoração sorteada entre as que o mantêm dentro do
     centro plano (margem de 0,8 m) e longe do perdedor. Só entram os clipes
     que de fato erguem os braços: `JB051/052/053` depois de finalização e
     `JB150/151/051/053` depois de decisão. Duração máxima de 7 s.
   - O perdedor reage: `IA000_01` (mãos na cabeça) depois de finalização e, ao
     fim dele, o laço `ZA005`; `IA011_00` (cabeça baixa) depois de decisão.
4. **REPLAY** (só em finalização): `ReplayRecorder` grava as poses do juiz e dos
   lutadores a cada quadro, numa janela de 8 s, e congela 1,5 s depois da batida.
   O replay mostra de 4 s antes a 1,5 s depois da batida, a 0,6× de velocidade,
   com câmera baixa orbitando a partir do lado oposto ao juiz e a faixa `REPLAY`.
5. **ANNOUNCE** (`WinnerHandRaise`, `godot/arena/winner_hand_raise.gd`):
   - O juiz começa 0,25 m atrás do centro, de frente para a câmera. Os lutadores
     ficam 0,55 m à frente do centro: o vencedor 0,72 m à esquerda do juiz (+X,
     então `JA408`) e o perdedor 0,64 m à direita (o `ZA005` balança até 0,17 m
     para fora). Câmera fixa a 4,4 m.
   - O juiz toca o `JA408` original inteiro, com o passo à frente.
   - O pulso de cada lutador segue a palma do juiz por `TwoBoneIK3D`: a palma é
     lida depois dos modificadores do esqueleto do juiz e usada no quadro
     seguinte.
   - Um segundo IK ergue a mão esquerda do juiz, da altura do clipe (1,55 m)
     até 0,40 m acima do ombro mais alto, no meio entre o ombro dele e o do
     vencedor. O braço do perdedor fica baixo, seguro pela outra mão.
   - Tempos pelo relógio do clipe: ele pega os pulsos 0,3 s antes da janela
     (`JA408` 0,8–3,6 s, `JA409` 0,4–3,6 s), sobe em 0,45 s e solta enquanto
     desce. Os dedos do juiz fecham junto com a pegada.
   - Vencedor em `JB001`; perdedor em `ZA005`.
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

`godot/tests/run_ceremony_tests.gd` (81) cobre:
- as partes da roupa;
- a escolha da comemoração;
- as janelas do braço e da pegada, e o ponto da pegada no alto;
- o ponto de espera do juiz na separação;
- os corners na borda;
- o público pequeno;
- o HUD;
- a sequência completa da finalização. Com o braço no alto, medindo cada rig
  dentro da própria atualização de esqueleto: pulso do vencedor mais de 0,2 m
  acima da cabeça, pulsos do vencedor e do perdedor a menos de 0,08 m das
  palmas do juiz, e pelves do juiz e do vencedor a mais de 0,5 m;
- a reação do perdedor;
- decisão, empate e restart.

`godot/tests/run_referee_sfx_tests.gd` (70) cobre o passo do juiz:
- nenhum empurrão durante o `JA400`;
- `take_position` no começo do round;
- no STAND, nenhum passo para distância menor que 0,5 m e nenhuma troca de
  clipe de caminhada quadro a quadro.

## Pendências para o operador

- Ver a sequência: a mistura do chão para o de pé na separação (não há clipe de
  levantar ligado) e a janela do replay.
- Ver o anúncio no Windows: a pegada nos dois pulsos, a subida do braço e os
  dedos do juiz. Conferido aqui só por capturas com renderização por software
  (WSLg, 28/11/2026).
- Dizer se `IA000_01`, `IA011_00` e `ZA005` convencem como derrota.
- `JA409` (vencedor à direita do juiz) nunca toca: o anúncio sempre põe o
  vencedor à esquerda. Se for usado, a distância lateral precisa de outro
  valor, porque o passo dele vai 0,36 m para a direita.
- Avaliar se a fonte livre basta ou se há o arquivo da fonte original.

## Fim por finalização: corte para a cena em pé (29/11/2026)

Reclamação do operador: a interrupção do juiz "ainda é mecânica", o perdedor
"fica no chão jogado" e o braço erguido do vencedor sai "torto".

**Observado no original** (REA `analysis/motion_assets/post_bout3_probe`,
imagem base 0x82000000):

- `0x82b9e800(lutador, param)`: com `param == 0` sorteia entre as ações
  0x38f/0x390/0x391 (911 a 913 = `JB054`/`JB055`/`JB056`, recuar de braços
  baixos), repetindo o sorteio enquanto coincidir com a do parceiro; com
  `param != 0` usa 0x386/0x387 (902/903 = `JB050_00`/`JB050_01`).
- `0x82b96218`: teste "tem marca de resultado" (campos +0xef0, +0xef8, +0xf00,
  +0xf04, +0xf08, +0xf0c). `0x82c5ec60(lutador, modo)` grava `lutador+0x39d0`.
- Os clipes de batida (`L?020`) duram de 1,5 a 4,5 s, terminam com os dois no
  chão dentro da pegada e não têm cadeia de evento 223.
- A família "I" de `common_9.mpc` (IA/IB/IC, 242 folhas) é toda em pé
  (encarada, toque de luvas, tocos de 0,2 s).

**Inferência:** o original não anima ninguém se levantando depois da
finalização; ele corta da pegada no chão para uma cena em pé. A câmera dessa
cena não foi decodificada.

**Aplicado no protótipo:**

| Antes | Agora |
| --- | --- |
| Batida segurada por 2,1 s fixos; o último quadro congelava | `BoutCeremony.stop_seconds`: dura o clipe de batida (1,5 a 4,5 s) |
| Vencedor "derretia" do chão até ficar em pé em 0,9 s; perdedor ficava deitado | `SceneCut` (preto e volta em 0,35 s); os dois em pé, sem mistura de pose |
| Perdedor sem clipe | `JB054`/`JB055`/`JB056` (ou `JB050_01` sem espaço), nunca o mesmo do vencedor (`PostBoutClips.without`) |
| Câmera de luta | `WinnerCamera` ao lado do par, do lado oposto ao juiz (protótipo) |
| Pulso erguido no meio dos dois ombros: cotovelo dobrado para o lado | Pulso 0,5 m acima do próprio ombro do vencedor, que fica a 0,56 m do juiz (`raised_grip_point`, `WINNER_SIDE_M`) |

**Lacunas:** posições e câmera da cena em pé são de protótipo; o que o lutador
executa enquanto o juiz segura o pulso não foi decodificado; o fim por tempo
ainda usa a mistura de poses (`_stand_up`); validação visual do operador
pendente.
