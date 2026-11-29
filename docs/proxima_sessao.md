# Próxima sessão: reclamações do operador (28/11/2026)

Teste no Windows depois do commit `25fa501`. Diretriz do operador: "o jogo está com um
presentation padrão mas a jogabilidade lixo, então não casa". Ele não liga para o tamanho
do jogo: o que importa é qualidade e ser jogável. Ele quer **full customization**.
Nada abaixo foi corrigido ainda.

## 1. Juiz "peru tonto" no início e no fim da luta

- **Reclamação:** no início ("tá pronto, tá pronto, luta") o juiz ainda anda
  cambaleando, e no fim também.
- **Pista (código lido, não alterado):**
  - A histerese de passo (`_play_walk`, `START_WALK_M`, `WALK_SWITCH_SEC`) só vale na
    fase FOLLOW (`_step`).
  - `Referee._stand()` ainda troca o clipe de passo a cada quadro, usa a direção do
    alvo em vez da direção percorrida e não tem blend nem limiar de partida.
    `_stand()` roda na fase STAND (depois da interrupção e na cerimônia).
  - Na fase START, `_push_out_of_fighters()` empurra o juiz durante o gesto JA400,
    e ele desliza sem animação de passo.
- **Fazer:**
  - Mesma lógica de passo em `_stand()`.
  - Nada de empurrão enquanto um gesto toca.
  - Posição inicial fixa, fora dos cilindros dos lutadores, antes do JA400.
  - Conferir rodando o jogo (não só os testes).

## 2. Anúncio do vencedor: o juiz tem que pegar no pulso

- **Reclamação:** a intervenção do juiz depois da vitória está mecânica. Ao anunciar,
  ele tem que segurar o pulso do vencedor de verdade.
- **Hoje:** `Referee.announce()` toca JA408/JA409 (`RefereeGestures.announce`), mas o
  vencedor não é posicionado junto da mão do juiz, e os clipes não são pareados.
- **Fazer:**
  - Investigar no REA a cerimônia original: clipes pareados juiz+vencedor ou IK de
    mão, e o evento de contato.
  - Alinhar o pulso do vencedor à mão do juiz durante o gesto (pareado ou IK de
    braço).

## 3. Fim da luta: comemoração e derrota originais

- **Reclamação:** depois da vitória os lutadores se separam logo de cara. O vencedor
  tem que comemorar e o perdedor ficar abatido, com animações do jogo original.
- **Fazer:**
  - Mapear no REA a sequência pós-luta original (finalização → juiz separa →
    comemoração JB05x / derrota → anúncio).
  - Achar os clipes de derrota (sentado, mãos na cabeça, etc.) no banco de motion.
  - Ritmo: não separar no mesmo instante; segurar a finalização e o tap, depois o
    juiz entra.
  - Arquivos: `bout_ceremony.gd`, `referee.gd`, `corner_team.gd` (corners já usam
    JB05x/JB000).

## 4. Create A Fighter

- **Sobrenome e apelido não editáveis:** no teclado da tela a troca de campo era
  L1/R1 (`OnScreenKeyboard.switch_field`), e o operador não conseguiu.
  - Abas visíveis FIRST / LAST / NICK no teclado.
  - O DONE avança para o próximo campo.
  - Abrir o teclado direto no campo escolhido pelo D-pad.
- **A prévia gira sem parar:** `create_a_fighter.gd` `_process` faz
  `preview_rig.rotation.y += delta * 0.35`. Trocar por rotação no RS horizontal, ou
  parar a rotação automática.
- **Full customization** (como o CAF original, peça por peça, não presets):
  - Cabelo (todos os itens `mh0` curtos e as variantes que funcionarem), cor de
    cabelo de verdade (hoje só tinge as mechas; o raspado vem pintado no atlas).
  - Formato do rosto e camadas da pele: o registro tem as categorias de rosto e as
    cores HSV por camada (`rec+(índice+0x60)*4`).
  - Olhos, sobrancelhas, nariz, boca: os morphs/sliders do CAF original ainda não
    foram decodificados.
  - Tom de pele por HSV (não só multiplicador).
  - Short e rash guard: cor e modelo.
- **Implicação:** compor o atlas de pele em tempo de execução (Godot) ou exportar
  todas as camadas. O operador aceita aumentar o tamanho do jogo.

## 5. Rostos e cabelo

- **Reclamação:** ainda há manchas no rosto e, às vezes, riscos no cabelo.
- **Pistas:**
  - Manchas: sobras da composição aproximada (o shader Xenos `0x82800dc8` não foi
    reproduzido). Investigar o shader de composição no REA em vez de estimar.
    Camadas suspeitas: `te0/te1` (45/48) e o próprio `th0`.
  - Riscos no cabelo: cards `ha_t` com recorte de alfa 0,35, ou mechas
    estiradas/presas na cabeça depois de mover `kami_*` para `Bip Head`. Testar com
    a luta em movimento, não só na pose parada.
  - Avaliar animar os ossos `kami_*` (física simples) em vez de prender na cabeça.

## 6. Jogabilidade (prioridade do operador)

- **Reclamação:** a apresentação é boa, mas a jogabilidade não está à altura.
- **Já visto (`28/11`):**
  - Os lutadores param, ficam de costas e "entram no single leg": era o intervalo
    entre rounds, com teleporte para os corners. Já entrou um corte para preto e a
    IA espera 1,5 s, mas falta revalidar no Windows.
- **Fazer:**
  - Jogar partidas completas no Windows e listar cada momento estranho
    (transições, alinhamento de pares, ritmo da IA, controles).
  - Comparar com o fluxo do UFC Undisputed 3 original via REA.

## Ordem sugerida

1. Juiz: passo no START/STAND, pulso no anúncio.
2. Pós-luta: comemoração e derrota originais, ritmo da cerimônia.
3. CAF: campos de nome, rotação da prévia, depois full customization.
4. Rosto e cabelo: shader de composição original.
5. Rodada de jogabilidade no Windows.
