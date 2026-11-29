# SFX de luta e juiz (27/11/2026)

Alvo: o mesmo `default.xex` (SHA-256 `39fb34cb…d8e8`), REA 6.8.0, Ghidra
12.1.3, linguagem `PowerPC:BE:64:Xenon`. Recortes feitos com a receita de
[proxima_sessao.md](proxima_sessao.md#como-rodar-um-recorte-receita-usada-em-todas-as-sondas).

| Recorte | Captura REA | Conteúdo |
| --- | --- | --- |
| `analysis/motion_assets/sfx_referee_probe` | `ev_0dd84dab…` | 114 funções: quem posta eventos Wwise, despachante YATR, construtor do juiz |
| `analysis/motion_assets/referee_ai_probe` | `ev_fdd12536…` | métodos do juiz `0x82cb6000–0x82cc1200` e estados `REF_*` |
| `analysis/motion_assets/referee_brain_probe` | `ev_85268ff2…` | subobjeto de posicionamento `0x82e80400–0x82e82400` |
| `analysis/motion_assets/yanm_flag2000_probe` | `ev_abd6a457…` | canal de rotação `0x2000` do YANM |
| `analysis/motion_assets/referee_gesture_probe` | `ev_d83f6919…` | escolha das ações-evento do juiz `0x82e8f000–0x82e96200` |
| `analysis/motion_assets/referee_result_probe` | `ev_f3b22be8…` | tipo de parada (`0x82cb61e0`, `0x82cb6010`, `0x82cb6c28`, `0x82cb64d0`) |

## Áudio: pacotes Wwise

**Dados (confirmado).** `DAT/sound/sound.pck` (1,54 GB) e
`events_structures.pck` são *File Packages* `AKPK` v1 big-endian: cabeçalho de
28 bytes, mapa de idiomas (`english(us)` = 1, `sfx` = 0) e tabelas
`{id, bloco, tamanho, bloco inicial, idioma}`. São 34 bancos e 19.320 streams.
Os streams são `RIFX` com codec `0xFFFF` (Wwise Vorbis); os bancos são v62.
Os nomes vêm do `STID`: `UFC_AUDIO` (SFX principal), `UFC_FE` (menus),
`UFC_TRAINING_GAMES`, `UFC_HECKLES_OVERLAYS_1/2`, `UFC_ARENA_ANNOUNCER_MEDIA`.
Os bancos sem `HIRC` de eventos são diálogo/narração.

- `tools/wwise_pck.py`: extrai tudo para `extracted/sound/<idioma>/`.
- `tools/wwise_hirc.py`: liga Evento → Ação → hierarquia → `.wem` e gera
  `analysis/audio/wwise_events.json`. Resolve 173 dos 227 eventos; os demais
  só param sons, tocam música ou tocam nós de feedback.
  - Layout decodificado: Evento `{u32 n, ids}`; Ação `{u16 tipo, u32 alvo}`
    (`0x0403` Play, `0x0103` Stop); Som `{plugin, streamType, sourceId, fileId}`.
  - `NodeBaseParams`: `u8 overrideFx, u8 numFx, [u8 + numFx×7], u32 bus, u32 pai`.
  - Switch: `grupo, padrão, u8, filhos, pacotes`. Sem pacote padrão, a
    ferramenta une todos os pacotes; o valor real é definido em tempo de
    execução e não foi rastreado.
- Decodificação dos `.wem`: vgmstream r2168 (binário oficial Linux,
  `~/tools/_dl/vgmstream`, zip SHA-256 `2dfdfddd…7c84`).

**Só 5 eventos têm nome em texto no executável** (`PLAY_SELECT` etc., hash
FNV-1). Os demais são chamados por id: 127 aparecem como `lis/ori` no código.
Os wrappers são:

- `0x827d68e0(_, evento, gameObject)`, que chama `AK::SoundEngine::PostEvent`
  em `0x82f19390`;
- `0x827d26f8(entidade, evento)`, que posta no gameObject de `entidade+0x48`.

### Conferência com o wwiser (v20260808)

O wwiser (`~/tools/_dl/wwiser/wwiser.pyz`, SHA-256 `f4ba1368…9411`), executado
com autorização do operador, gerou o dump XML de todos os bancos em
`analysis/audio/wwiser/banks.xml` (222 MB, fora do git). O parser dele reporta
536 erros no `UFC_AUDIO` (v62 é uma versão antiga do Wwise), e a geração de
TXTP aborta no nó 231300121 (`unknown ranseq mode`). Mesmo assim, a
comparação objeto a objeto resultou em:

- 20.390/20.390 `sourceID` iguais aos de `tools/wwise_hirc.py`;
- todos os `DirectParentID` de sons e contêineres iguais, depois de uma
  correção. Os sons de **plugin de fonte** (`0x770002`/`0x780002`, tipo 2 =
  gerador) trazem `u32 tamanho + parâmetros` antes do nó base, e o leitor
  passou a tratá-los, sem `.wem`. O índice 15 da tabela (`0xd3b465f3`) usa
  só esses geradores; por isso não tem mídia;
- só divergem faixas de música (tipo 11) e nós de feedback (tipo 17), que
  não entram no SFX. O catálogo do Godot não mudou.

```sh
python3 -I ~/tools/_dl/wwiser/wwiser.pyz -d xml -dn analysis/audio/wwiser/banks \
    "extracted/sound/english(us)/*.bnk" "extracted/sound/sfx/*.bnk"
```

## SFX de luta (confirmado no código)

- **Despachante YATR** `0x82c28058` (`switch` no tipo do evento, 16 bytes):
  - `kind 0x33` chama `0x82cf25b0(a)`, que posta o evento `a` de uma
    **tabela local de 29 ids** (`a < 0x1d`), sempre no gameObject 3;
  - `kind 0x32` chama `0x827d90d8/9140/91a8` para `a = 0/1/2`. Esses postam
    `0xf685ba38/39/3a`, cujos alvos são **FeedbackBus/FeedbackNode** (HIRC
    tipos 16/17). Ou seja, é **vibração do controle**, não som;
  - outro ramo ajusta o switch `0x57d8982` e posta `0xc5f9ec18` (índice 25 da
    tabela).
- **Impacto físico** `0x82b7d290` (por lutador, contatos Havok):
  - tronco no chão: (1,5–1,7] m/s → `0x4bd70b03` (índice 6), (1,7–2,0] →
    `0x21d48adb` (7), > 2,0 → `0x0b324057` (8);
  - membros: (1–2] → `0x2b12b567` (3), (2–3] → `0x11104def` (4), > 3 →
    `0x834c83a3` (5). Também chama a vibração.
- A animação, portanto, carrega o som: 77 clipes do GLB têm `kind 0x33`.
  O índice mais comum é o 0 (84 vezes): sons curtos de 0,04–0,2 s, com
  camada comum de switch `0x236c1d20`.

**Inferência.** Os índices 6/7/8 são quedas leves, médias e pesadas, pois o
mesmo evento serve ao contato físico. Os demais índices não têm nome.
A semântica não é necessária: o protótipo reproduz a ligação original
(quadro → índice → evento).

**Implementação.** `tools/export_fight_audio.py` gera
`godot/assets/audio/fight_sfx.json` e 75 WAVs (73 da tabela `yatr_sound` — o índice 15 não tem mídia nos
pacotes — mais 2 em `round_sound` para início e fim de round). `FightSfx` (`godot/arena/fight_sfx.gd`) lê o tempo do clipe de cada
rig e toca os eventos `0x33` cruzados no quadro. Toca todas as camadas e
sorteia uma variação por camada. O original posta no gameObject global 3;
o protótipo toca em 3D na pelve de quem anima (adaptação). Clipes tocados ao contrário (soltar
finalização) não repetem sons. A vibração `0x32` e a física de contato ainda
não foram ligadas: não há contatos Havok no protótipo.

## Corneta e gongo de início/fim de round (confirmado no código, 27/11/2026)

Recortes REA `analysis/motion_assets/round_rest_probe` (carrier SHA-256
`41c0a067b7088045ae4a084ce7016c74bf213688e0a0a789650208a08f2a0d59`, 45 funções,
`ev_ae3653c71498bf8c6d642264df1baa7b5dc4148d2c6752454bcccc6b2ec49e32`),
`round_rest2_probe` (carrier SHA-256
`ab0607829bf4e204d23f4672ae4adf28e2b9fea8ff70d1e73d6bda7cbea96332`, 61 funções,
`ev_bc2166a5138509c4184e94ac80d0e690f1a09c80a7830603dce92fb7601e23b2`) e
`round_rest3_probe` (carrier SHA-256
`d0615d07e855cde22d07fcda289445f0e2392e063af04ac05cd0ca80b540c16c`, 91 funções,
`ev_358830568e18644ea894a0acbeffbcc9f3dc7afe2c8f3635f29066009aefe207`):

- **`0x82b86080` (expiração do relógio do round):** compara os quadros decorridos
  `(int)*(float *)(luta + 0x3dd8)` com a duração do round devolvida por
  `0x82eda660(0x83574900, *(luta + 0x2dc))`. Ao esgotar o tempo:
  1. Chama **`0x82c35498()`**, que seleciona o switch group `0xbee5d8a2` no
     `gameObject` 3 (`0x451e2ec1` em fim de round intermediário no UFC/WFA,
     `0x8e8615aa`/`0x540fbcf0` no último round, `0x2a8cfd2e` no Pride) e posta o
     evento Wwise **`0xdbc20dfe`** (`english(us)/1829070060.bnk`).
  2. Se ainda restam rounds (`*(luta + 0x2dc) + 1 < DAT_83574904`), entra na
     máquina de estados de intervalo **`100..116` (`0x64..0x74`)** em
     `*(luta + 0x3d10) = 100` (`0x82cf1a18` → `0x82cf1420`), incrementa
     `*(luta + 0x2dc)` e grava `*(juiz + 0x74e0) = 2` (tempo esgotado sem vencedor).
  3. Se todos os rounds terminaram, chama `0x82b31be8(_, 0x19)` → `0x7bae2ef8`
     e entra na máquina de decisão **`300..319` (`0x12c..0x13f`)**.
- **Resolução HIRC de `0xdbc20dfe` (`english(us)/1829070060.bnk`):** a primeira
  camada (`0x12cf4146` → switch `0x06e90be7` no grupo `0xbee5d8a2`) seleciona
  **`799891222.wem`** (2,60 s, 32 kHz: corneta/buzina de fim de round do UFC,
  switch `0x451e2ec1`) e **`560117136.wem`** (3,20 s, 32 kHz: gongo metálico,
  switch `0x2a8cfd2e`). Na máquina `0x82cf1420`, o estado `0x6a` (`0x82cec888`)
  posta `0x93cc9587` (entrada do corner) e `0x70` (`0x82cf0b00`) posta `0x4b159b7a`
  (retorno do corner); `0x82b6bca8` → `0x82c35588` posta `0xe7e1ec93` na abertura
  do banner de round.
- **No protótipo (`FightSfx.play_round_cue`):** `"round_start"` toca o gongo
  `560117136.wav` no início/reinício de cada round e `"round_end"` toca a corneta
  `799891222.wav` ao encerrar cada round (`begin_interval` e `end_by_decision`).

## Juiz

**Dados e código (confirmado).**

- Estados `REF_NEUTRAL/WALK/STEP/RUN/WATCH` = 600–604. `0x82dbebf0` converte a
  locomoção 0/1/2/6/7 nesses estados.
- `sys/acms` (ações `JA*`, números 500000+ em `sys/acno`):
  - `JA000–004` e `JA052–064`: NEUTRAL;
  - `JA020/030`: WATCH;
  - `JA040–050`: WALK;
  - `JA076–078`: STEP em 8 direções;
  - `JA110/200/40x`: estado 7 (eventos de luta).
- `referee.mpc`: 253 folhas, todas **in-place** (raiz parada). `JA050_00…07`
  são ciclos de 50 quadros com janela YATR 0/1. O deslocamento é do código.
- Construtor `0x82cc0e80`: carrega `sys/refd_pride` quando `DAT_835748fc` é
  2 ou 3, senão `sys/refd_ufc`.
  - O registro corrente vai para `juiz+0x74f8`; os padrões
    `250/50/300` ficam em `+0x7504`.
  - Cria o subobjeto de posicionamento `0x82e80570`.
- `refd`: `u16 n` + `n × {char[4] código pptb, s16 campos[16]}`, com 82
  registros (S23/S24 repetidos).
- `0x82e808c0` monta **10 candidatos** relativos ao eixo entre os lutadores.
  Os ângulos vêm das constantes IEEE `0x40307cda`, `0x3fdf66f3`, `0x3ec49809`,
  `0x3fae40f1`, `0x3fc90fdb`:
  - ±158° e ±100° em volta do lutador 0, ±22° e ±78° em volta do lutador 1:
    raio = campo 2, valor auxiliar = campo 3;
  - ±90° do ponto médio: raio = campo 0, auxiliar = campo 1;
  - em certos estados (`lutador+0x2c94/0x2c98`), o fator `juiz+0x7798`
    multiplica os raios.

  Cada candidato recebe dois testes: `0x82cbbcd8` (sinal de um produto
  escalar) e `0x82e80770` (área).
- `0x82e80f68`: variante com N candidatos em anel (`i·2π/N`, raio = campo 2).
- Valores: em pé, `A00` = 350/130/280/80 cm. No chão, campos 0 e 1 = 0 e
  raio 160–250. Nas finalizações (`S*`), raio 200, campo 5 = 1 e campo 14 =
  0/1.

**Inferências (a validar).**

- Campo 1/3 é folga mínima até os lutadores.
- O teste `0x82cbbcd8` evita ficar entre a câmera e os lutadores: as entradas
  são registradores VMX sem origem no pseudocódigo.
- A escolha final é o candidato válido mais próximo. O avaliador não foi
  identificado.
- Ordem das direções de `JA050`: a mesma medida nos `AK100` dos lutadores
  (`_00` frente, `_02` −X, `_04` trás, `_06` +X).

**Canal YANM `0x2000` (confirmado).** Rotação de 3 eixos em chaves de 8 bytes
`{s16 rx, ry, rz, u16 Δquadro}`, com `s16 × π/32768`.
- Conversor: o mesmo `0x8223ee48`; interpolação linear em `0x82244c78`.
- O descritor fica logo após o do `0x4000` e substitui esse canal
  (`0x822458f8`).
- Sem ele, 19 dos 23 ossos do juiz ficavam na pose de repouso. Os quadros
  finais agora batem com as durações (170/50/45).

**Implementação.**

- `tools/export_referee_assets.py` → `godot/assets/referee/refd.json`: UFC e
  Pride, mais o mapa estado → código `pptb`.
- Preset `referee` em `tools/export_paired_motion_library.py` →
  `referee.res` (10 clipes).
- `RefereePositioning` (`godot/grappling/`): candidatos originais, consulta
  do registro com fallback por família (`SUBMIT_` → `S00`, `GROUND_` → `C05`,
  `CLINCH_` → `B04`; escolha do protótipo) e índice de direção.
- `Referee` (`godot/arena/referee.gd`):
  - recalcula o alvo a cada 0,5 s e anda a 1,2 m/s (valores do protótipo);
  - encara o ponto médio e fica dentro do bowl com 0,4 m de margem;
  - toca `JA000` parado, `JA020` com a luta no chão e `JA050_xx` andando.
- `MatchPresence.install(arena)` liga o juiz e o SFX à arena (uma linha).

**Modelo.** `chara/998` é o cinegrafista; `970/971` são corpos-base nus.
Os juízes parecem ser personagens paramétricos (`990/991.prm` + acessórios
de `figacce.mpc`), ainda não montados. Por ora, o juiz usa a malha do
lutador vestida por `RefereeOutfit` (27/11/2026, pedido do operador): camiseta
preta de manga curta, calça preta e meia preta. A roupa é pintada por vértice a
partir dos pesos dos ossos e afastada 1–3 cm na normal; a cintura é a malha do
short, pintada de preto. Depois da correção do operador ("é uma calça"):
- a espessura da calça segue os pesos dos ossos (coxa 4,8 cm, joelho 4 cm,
  panturrilha 3,2 cm);
- a malha do short entra 2,5 cm para dentro, e a barra dela fica escondida.

## Gestos do juiz (confirmado no código)

Ids de ação `0x7a1xx` = `500000 + n` (`sys/acno`, nomes `JA*`).
`0x82e952c0` escolhe a ação por fase:

- fases 0–4: `0x82e8fe38`;
- **fase 6 (início): `JA400`** se o modo `juiz+0x775c` é 0/1/5/6, senão
  `JA401`;
- fase 7: tabela `0x82159788`;
- **fase 9 (fim): `0x82e93fb8`**;
- **fase 10 (anúncio): `0x82e94378`**;
- `0x15`/`0x19`: `JA110`/`JA114`.

`0x82cbd150` fixa o tipo de fim em `juiz+0x76e0`, a partir do motivo em
`juiz+0x74e0` e da classe da ação do lutador. A classe vem da coluna 1 de
`sys/acms`: 6/7 clinch, 8/9 chão, 14/15 finalização.

- **Sem vencedor** (2/5/7, tempo esgotado): 6 no chão, 9/10 em finalização
  (10 com `S25`), 4 no clinch, 1 em pé, 13 se alguém está em `DAMAGE`/`0xd`.
- **Com vencedor** (3/4), pela ação do perdedor:
  - finalização: `0x82cb61e0`. Devolve **15 para todo código `S00–S27`**
    quando `0x82cb64d0` achou um lugar de parada (candidatos modo 6 do
    subobjeto); senão 11, ou 12 para `S26`. `lutador+0x5638` guarda o código
    `pptb` em texto;
  - chão: `0x82cb6010`;
  - clinch: 5;
  - em pé: 2/3.

`0x82e93fb8`, pelo tipo:

| Tipo | Gesto |
| --- | --- |
| 1, 4, 10 | `JA403` |
| 2, 12 | `JA416`, ou `JA418` se `+0x7708` = 2 |
| 3, 5, 7, 8, 11 | `JA404`; `JA412` se o juiz estava agachado (`JA002/003/JA02001/02002`); depois `JA410`/`JA411` |
| 6, 9 | `JA414` |
| 14 | `JA415` |
| 15, 16 | `JA417` |

`0x82e94378`, pelo tipo em `+0x76a8`:

| Tipo | Gesto |
| --- | --- |
| 1 | `JA406` |
| 2 | `JA408`/`JA409`, conforme `0x82cb7468` |
| 3 | `JA407` |
| 5 | `JA413` |

**Implementação.** `RefereeGestures` (`godot/grappling/referee_gestures.gd`)
e as fases do `Referee`:

- `START` toca `JA400`;
- `FOLLOW` acompanha a luta;
- `STOPPAGE` começa no tapout (`bout_finished`): o juiz corre ao lugar
  escolhido e toca `JA417`, ou `JA404/JA412` → `JA410` sem lugar
  (`JA416` em `S26`);
- depois da parada (`STAND`) ele espera ao lado dos lutadores; o anúncio
  `JA408/JA409` vem da cerimônia ([cerimonia_pos_luta.md](cerimonia_pos_luta.md));
- `reset_bout()` volta a `FOLLOW`.

**Passo (28/11/2026, reclamação "peru tonto" no início e no fim).** As regras de
passo são as mesmas em `FOLLOW`, `STOPPAGE` e `STAND` (`_walk_towards`, `_rest`,
`_play_walk`):
- só parte para distância de pelo menos 0,5 m (`START_WALK_M`);
- o clipe `JA050_xx` segue a direção percorrida, não a direção do alvo;
- a direção só troca depois de 0,35 s e os clipes misturam em 0,3 s;
- no `STAND`, se um lutador está em cima do ponto, ele espera na distância de
  folga em vez de circular.

O empurrão para fora dos cilindros dos lutadores só vale em `FOLLOW` e `STAND`.
Durante um gesto (`START`, parada, anúncio) ele deslizava sem passo.
`begin_start_at` põe o juiz fora do par antes do `JA400` da apresentação, e
`take_position` o coloca no ponto da posição atual quando o round começa.
São valores de protótipo: as velocidades e limiares originais não foram
decodificados.

**Causa real do "peru tonto" (29/11/2026).** O operador ainda via o juiz
cambalear durante a luta. Medido nos oito `JA050_0k`: os clipes **não** são no
lugar. A trilha `Bip` leva o corpo a 1,80 m/s nas direções retas (1,52 m/s nas
diagonais de trás) e o pé de apoio fica parado no mundo. O código tocava esses
clipes como estavam e ainda movia o nó a 1,2 m/s: o corpo corria 1,5 m à frente
do juiz e voltava de tranco a cada volta do ciclo. A nota antiga "os clipes são
no lugar" estava errada.

**Juiz e a câmera baixa (29/11/2026).** Com a câmera de luta a 3,2 m e 1,35 m
de altura (a do jogo original), o juiz às vezes ficava entre ela e a luta; numa
captura o ombro dele cobria meia tela. Regras de protótipo: os materiais dele
somem em pontilhado abaixo de 1,5 m da câmera e voltam inteiros a 2,6 m
(`CameraFade`); enquanto está do lado da câmera (`Referee.in_the_shot`) ele
procura outro ponto a cada 0,4 s e anda no ritmo de corrida.

Agora ele usa `DirectionalWalk` (o mesmo dos lutadores, com os clipes `JA050` e
janela de 50 quadros): o corpo anda pela velocidade do clipe e a pose guarda só
a oscilação. A ordem das direções foi conferida pela medição: `_00` frente,
`_02` −X, `_04` trás, `_06` +X. Protótipo: ele anda a 75% do ritmo do ciclo e
corre para a parada a 130%; gira devagar (quase nada enquanto anda) e ignora
mudanças de direção menores que 0,2 rad.

São 10 clipes novos no preset `referee`, 20 no total.

**Inferências.**
- Qual lado é `JA408` e qual é `JA409`: `0x82cb7468` não foi decodificada.
  Medido no rig em 27/11/2026: `JA408` levanta a mão **esquerda** do juiz para +X
  local (mão a 1,55 m, 0,6 m ao lado, 1,0 m à frente) e `JA409` a direita para −X.
  O vencedor em +X recebe `JA408`; o mapeamento anterior estava invertido.
- O critério de "lugar achado": o `choose` do protótipo achou candidato
  válido.
- A velocidade de corrida até a parada, 2,4 m/s, é do protótipo.

## Lacunas

- Escolha final entre candidatos, velocidades e uso de RUN/STEP; campos 4–15
  do `refd` (campo 14 nas finalizações talvez seja o lado observado).
- Gestos dos outros finais (tempo esgotado, chão/clinch com vencedor),
  `JA401/JA403/JA414/JA415` e o significado exato de `+0x7640`/`+0x76bc`.
- Vibração (`0x32`), física de contato e os switches definidos em tempo de
  execução (superfície/peso?).
- Formatadores instalados em `.venv` (`black` 25.1.0, `gdtoolkit` 4.5.0,
  conforme `tools/requirements-dev.txt`). Os arquivos novos passam por
  `black`, `gdformat` e `gdlint`. Arquivos antigos que já estavam fora do
  padrão no HEAD não foram reformatados: `export_paired_motion_library.py`,
  `yanm_decoder.py`, `grappling_arena.gd`, `fighter_rig.gd`…
- **Validação pelo operador:** ouvir os sons nas transições e ver o juiz
  andando, a ordem das 8 direções de `JA050` e a pose sobre o rig do
  lutador; a sequência `JA400` → parada `JA417` → anúncio `JA408/409` e se
  o braço levantado aponta para o vencedor.

## Reprodução

```sh
python3 tools/wwise_pck.py extracted/DAT/sound/events_structures.pck --out extracted/sound
python3 tools/wwise_pck.py extracted/DAT/sound/sound.pck --out extracted/sound
python3 tools/wwise_hirc.py extracted/sound --out analysis/audio/wwise_events.json
python3 tools/export_fight_audio.py --vgmstream ~/tools/_dl/vgmstream/bin/vgmstream-cli
python3 tools/export_referee_assets.py
PYTHONPATH=. python3 -m tools.export_paired_motion_library referee --output-dir godot/assets/referee
./tools/test
```

`extracted/DAT/sound/*` e `referee.mpc` saem da ISO pelos deslocamentos de
`analysis/xdvdfs_inventory.json`.
