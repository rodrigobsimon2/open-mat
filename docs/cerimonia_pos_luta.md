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

## Anúncio do vencedor no original e correções (29/11/2026, noite)

Reclamação do operador: "ainda atravessa tudo" e "o braço sobe todo torto";
pediu para ver no REA como o original faz o anúncio.

**Recortes REA** (Ghidra 12.1.3, linguagem `PowerPC:BE:64:Xenon`, sementes em
`seeds.tsv`):

| Recorte | Carrier | Evidence |
| --- | --- | --- |
| `announce_link_probe` (`0x82d7a9e8`, `0x82dc6ce0`, `0x82dc8fb8`, `0x82c26120`, `0x82bb7838`, `0x82e94378`, `0x82cb7468`) | `def8375ce5d7…` | `ev_f089baecd43b1d9d961edf3f0299cd66529934bd7097fd73d2174abef81fc3c3` |
| `announce_place_probe` (`0x82cb66d8`, `0x82cbe808`, `0x82b7baa8`, `0x82b7fe00`) | `2b4c5dcb06b8…` | `ev_eb6cefbb66cadd7c1e8c34ba2934d508617bd7edf36e1f9823f127777dbd1c10` |
| `referee_event_probe` (`0x82cf0870`, `0x82cf0b00`) | `1eed502aff5b…` | `ev_d7b1fa2ba53d53e71de9c7e199841e9e5ab23d6c1c660b8eca43996b4de18d16` |

Os candidatos saíram de uma varredura estática do executável: chamadas a
`0x8223a410`/`0x82c5f870` com o tipo de evento no registrador e comparações
com 243/212/204.

**Observado:**
- Eventos YATR dos clipes (lidos com `tools/yanm_chunks.py`): `JB102_00`
  tem 26 (`a = 2`) no quadro 0, 243 e 244 no quadro 21 e 223 com as chaves
  20/21 de `sys/jatb`, que dão a **ação 1** (guarda em pé). `JA408` tem 212 no
  quadro 23, 204 no quadro 48 (0,8 s, o começo da subida do braço) e 98 no fim.
- `0x82c26120` (despachante de eventos do lutador para 0xe7/0x10/0x21/0x5c/
  0xf3/0xf4): 243 abre e 244 fecha uma janela de encadeamento (métodos
  virtuais `+0x84`/`+0x7c`, consulta do evento 0xdf). Não liga o lutador ao juiz.
- `0x82d7a9e8` (evento 244 em `0x82c2d700`) conta tentativas e emite uma
  mensagem `0x2a`; `0x82dc8fb8` escolhe a próxima ação depois de um
  reinício. Também não são do anúncio.
- `0x82e94378` (anúncio): `0x82cb66d8` só grava `juiz+0x76a8 = 4` (espera) e
  o juiz toca `JA406`–`JA409`/`JA413`. `0x82cbe808` encerra o modo
  (`+0x76a8 = 0`).
- Medido no rig: `JB102` leva o lutador da espera à guarda (mãos de 0,95 para
  1,28 m, passo de 12 cm).

**Inferência:** o original não tem clipe pareado juiz + vencedor nem vínculo
de corpo no anúncio. O juiz toca o gesto sozinho; os lutadores esperam em
`JB050` (902/903) e `JB102` é a volta à guarda depois de um reinício. O que
mantém os corpos separados é o cilindro de 40 cm por personagem
(`0x82d6bc68`); com as mãos do `JA408`, os lutadores ficam a ~0,72 m do juiz.

**Aplicado:**

| Antes | Agora |
| --- | --- |
| Vencedor a 0,56 m do juiz (corpos um dentro do outro) | 0,72 m dos dois lados, como no original; linha dos lutadores onde o juiz termina o passo do `JA408` (`LINEUP_FRONT_M` 0,3) |
| Pulso do vencedor seguia a palma do juiz, que seguia um ponto acima do ombro do vencedor (atraso de um quadro, braço dobrado para dentro, cotovelo a 135°) | O vencedor conduz: braço reto (99% do comprimento) inclinado 25° para o juiz (`raised_grip_point`); a mão do juiz vai ao pulso dele |
| Mão segurada pelo nome do lado | A mão do lutador mais próxima da do juiz (`nearest_hand`): no rig vermelho o idle tem as mãos invertidas |
| Espera em `JB050` em laço (baixa e sobe a guarda sem parar) | `JB050` uma vez e segura a pose final |
| Depois do braço erguido, todos parados | Vencedor comemora com os braços para cima (`JB150`/`JB051`) e o perdedor sai (`JB100`); depois cada um assenta na espera (`CeremonyFinale`) |
| Câmera de finalização fechada só nos lutadores | Câmera autoral por 1,1 s, depois abre para mostrar o juiz entrando e parando a luta |
| Rostos escuros no anúncio | Luz frontal suave presa às câmeras da cerimônia (sem sombra) |
| Câmera do replay saía do bowl | Presa ao espaço de câmera do local |

Testes novos em `run_ceremony_tests.gd`: braço erguido quase reto (cotovelo
> 150°), pulso perto da vertical do ombro, juiz e vencedor com pelves a mais de
0,5 m, pulsos nas palmas do juiz.

## Juiz segurando os dois e braço erguido como no original (30/11/2026)

Pedido do operador, com duas fotos do original: o juiz segura os dois
atletas pelos pulsos (braços abertos, mãos na altura do quadril deles) e
depois ergue o braço do vencedor esticado na diagonal; "busque a animação
original de como o juiz levanta a mão e fica segurando os dois atletas e
como os atletas ficam também".

**Clipes do juiz** (`referee.mpc`, família `JA4xx`, agora toda exportada em
`assets/referee/referee.res`; medidos no rig, eventos YATR):

| Clipe | 212 (pega) | 204 (sobe) | Mãos |
| --- | --- | --- | --- |
| `JA408` (vencedor à esquerda) | 0,38 s | 0,80 s | sobe a 1,52–1,57 m, 0,6 m para o lado; a outra segura o perdedor a 1,04–1,12 m |
| `JA409` (vencedor à direita) | 0,35 s | 0,37 s | sobe a 1,41–1,44 m, 0,85 m para o lado; a outra a 0,9–1,16 m |
| `JA406` | 0,73 s | 0,88 s | as duas mãos juntas à frente a 1,4 m (empate, provável) |
| `JA407`, `JA407_01`, `JA413` | — | — | curvado ou de lado: não são o anúncio |

**Lutadores:** a família `JB` (`common_9.mpc`) está completa e não tem clipe
de "braço seguro"; o original deixa os dois em `JB050` e o braço do
vencedor é levado pela mão do juiz (sem clipe pareado, como já visto em
29/11).

**Aplicado (`WinnerHandRaise`):**
- **Pegada:** o clipe do juiz pausa logo depois do evento 212
  (`HOLD_AT`: 0,45 s no `JA408`, 0,42 s no `JA409`) por `HOLD_SEC` 2,5 s,
  com a pegada cheia. Um IK abre os dois braços dele para os lados, ~45°
  para baixo (`SPREAD_OUT_M`/`SPREAD_DROP_M` 0,36 m), e os pulsos dos
  lutadores vão às palmas dele.
- **Subida:** braço do vencedor esticado a 35° da vertical em direção ao
  juiz (`RAISE_TILT_DEG`; era 25°, lia como reto para cima com o braço do
  juiz cruzando a cabeça). Mais que isso passaria por cima do ombro do juiz
  no espaçamento original de 0,72 m.
- Teste novo: o juiz segura os dois antes de subir (> 30 quadros).

## Uniforme do juiz (30/11/2026)

O operador mostrou o Herb Dean do original: polo preta, calça com cinto,
sapato e luva cinza de látex. Os árbitros do UFC original são modelos
inteiros em `DAT/chara/500`–`507` (pele `yVHumanSkin`, roupa
`yVFurSurface`); o 501 tem a polo lisa, sem logo, e as luvas cinza. O 507,
de camisa branca, é o do Pride.

- `tools/export_referee_outfit.py` → `assets/referee/outfit/`: só a roupa
  (`501.ymx` malhas 0 e 1: polo, calça, cinto e sapatos) e as mãos com
  luva (`501_g.ymx`). A textura é mascarada aos texels dessas malhas
  (o rosto e a pele dele ficam zerados), então nenhuma semelhança vai para
  o projeto.
- `referee_polo` (`tools/export_caf_characters.py`): a cabeça, as orelhas,
  o cabelo e os braços genéricos do registro 990; o pseudo-item `polo`
  esconde ombros, barriga, peito e mãos do corpo.
- `RefereeOutfit.dress_uniform` veste os dois; `CafCharacter.attach_extra`
  religa a roupa ao rig pelo nome do osso mantendo as poses de ligação
  originais, e o material cresce 1,2 cm ao longo das normais para os braços
  genéricos não furarem a manga. Vale para o juiz da luta e para os juízes
  das lutas de fundo da IBJJF; a camiseta e o juiz pintado ficam como
  reserva se as exportações faltarem.

## Espaçamento pela pegada do `JA408` e volta ao menu (30/11/2026)

Pedido do operador: "ajuste de uma vez por todas" o braço erguido; os lutadores
ficam numa animação que não é a guarda de luta, com um espaçamento que deixa o
juiz segurar os pulsos; e o Events Showcase deve voltar sozinho ao menu.

**REA** (`sub_meter_announce_probe`, `ev_0b295fd6…`):
- `0x82cbe5b8`: tipo de anúncio pelo registro de resultado do lutador
  (`+2`): 5 → tipo 2 (`JA408`/`JA409`), 6/7 → tipo 1 (`JA406`), 8/9 → tipo 3
  (`JA407`).
- `0x82cbeee0`: nos tipos 2 e 5 o juiz vai a um ponto a 150 cm do ponto médio
  dos lutadores, perpendicular à linha entre eles (o lado mais perto dele), e
  para quando chega a 80 cm (limiares em `0x8333abd0…`: 155/80/170/120/120 cm
  por tipo). Os lutadores não são reposicionados pelo juiz.

**Medido no rig (clipes originais):** na pegada do `JA408` (evento 212 no
quadro 23, pose de mão 25 do quadro 25; 0,45 s) as palmas do juiz estão na
altura do quadril, 0,29 m à esquerda/0,27 m à direita e 0,12–0,14 m à frente da
raiz dele. No `JB050_00` as mãos pendem a 0,93 m; no `JB050_01` ficam juntas à
frente, a 1,2 m.

**Aplicado:**
- `BoutCeremony._held_spot`: cada lutador fica onde o pulso pendente (a mão do
  lado do juiz, no `JB050_00` no instante da pegada) coincide com a palma do
  juiz. Antes eram 0,85 m fixos e o IK esticava os braços até lá.
- Os dois esperam no `JB050_00` (braços soltos). O original sorteia
  `JB050_00`/`_01` (`+0x39dc`), mas no `_01` as mãos ficam fora do alcance da
  pegada baixa.
- `WinnerHandRaise._stay_in_line`: o juiz fica onde foi posto (o passo de
  0,52 m e o balanço do clipe não o levam para longe das mãos).
- `ShowcaseBoutExit`: luta do Events Showcase volta ao menu principal 4 s
  depois da cerimônia terminar (limite de 45 s após o fim), sem esperar START.

**Lacunas:** a subida do braço continua a do protótipo (IK do braço do juiz
até acima do ombro, 35° da vertical): no rig, a mão do `JA408` só chega a
1,55 m, 0,5 m à frente, e nenhum clipe de lutador ergue o braço. Como o
original leva o pulso do vencedor até lá não foi decodificado. A formação
"lado a lado de frente para a câmera" segue o pedido anterior do operador; o
código indica o juiz vindo pelo lado da linha dos dois. Validação no Windows
pendente.
