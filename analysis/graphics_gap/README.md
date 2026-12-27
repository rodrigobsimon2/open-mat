# Diferença gráfica: original × Open Mat (06/12/2026)

Reclamação do operador depois de jogar: "os gráficos ainda parecem de PS2", e o
original "tem gráficos bem acima do que estamos fazendo". Máquina alvo: Intel
Iris Xe, 1080p, 120 Hz.

## Como foi comparado

- **Original:** capturas em resolução cheia de `C:\Users\rodrigosimon\vigem\rec1\`
  (1938×1038, modo treino, octógono de academia). Quadros de jogo usados:
  `00104.png` (clinch em pé, médio), `00228.png` (cinturada, médio),
  `00324.png` (guarda, aberto), `00380.png` (costas, de cima), `00420.png`
  (costas com barriga para cima, perto), `00440.png` (minigame, com a academia
  ao fundo), `00452.png` (cem quilos, perto, com a academia ao fundo).
  Vistos em miniatura para conferir que o padrão se repete: `00100`–`00140`,
  `00208`, `00216`, `00236`, `00264`, `00272`–`00288`, `00304`, `00316`,
  `00336`, `00352`–`00372`, `00404`, `00412`, `00432`, `00476`, `00480`.
  Quadros com menu de pausa (`00200`, `00300`, `00590`) foram descartados: a
  imagem está escurecida pelo menu.
- **Nosso:** o jogo rodando no Windows (Godot 4.7.2, Vulkan Mobile, Iris Xe),
  cena `res://arena/grappling_arena.tscn` em modo prática no bowl do UFC BJJ, em
  pé e na montada, capturado pelo próprio viewport em 1920×1080. Antes e depois
  em `antes_depois_em_pe.jpg` e `antes_depois_montada.jpg`.
- **Custo:** `RenderingServer.viewport_get_measured_render_time_gpu`, variantes
  intercaladas na mesma execução (8 rodadas de 45 quadros cada, montada,
  `RenderBudget` desligado, resolução 3D em 100%), script em
  `medir_variantes.gd`. Diferenças abaixo de ~0,5 ms estão no ruído.

**Limites:** só o bowl foi medido e capturado; as outras arenas (IBJJF, ADCC,
UFC Opens) foram lidas no código. A cena do original é uma academia clara e a
nossa é um estúdio escuro: a comparação vale para lutadores, lona, sombra e
pós-processo, não para o fundo. Os valores aplicados são de protótipo, ajustados
contra as capturas; os valores de luz do original continuam não decodificados.
Comparação de 06/12/2026, ainda no renderizador Mobile e na Iris Xe: vale pelo que
descreve do original. O que o jogo faz hoje está em `godot/arena/DESEMPENHO.md`.

## O que o original faz (observado nas capturas)

- **Luz:** chave larga e suave vinda de cima, inclinada (as sombras caem ao lado
  dos corpos, comprimento de um terço a metade da altura do corpo deitado), de
  cor neutra-quente. Preenchimento forte: o lado em sombra da pele nunca passa
  de um marrom médio quente, nunca preto nem azulado. Sem contraluz marcada; a
  borda clara dos ombros vem do brilho da pele.
- **Sombras:** mapa de sombra borrado, bordas macias, bem escuras junto ao
  contato (pés, joelhos, costas na lona) e projetadas também de um lutador
  sobre o outro. É o que mais "cola" os corpos na lona.
- **Pele:** tom quente e saturado; relevo de músculo forte (abdômen, costelas,
  joelhos) vindo do mapa de normais; brilho largo e suave em ombros, costas e
  coxas (não é pele molhada); gotas de suor pequenas; rosto com textura de
  foto. Terminador avermelhado (espalhamento).
- **Tecido:** bermudas com estampa, costura e dobras pintadas na textura mais
  normal de tecido; luvas com brilho de couro.
- **Lona:** quase branca com leve azul, trama de lona visível de perto, logos
  nítidos, sem reflexo.
- **Grade e fundo:** tela preta recortada por alfa, almofadas azuis; academia
  com luz pré-calculada (janelas estouradas, paredes com gradiente).
- **Pós:** brilho leve nos brancos (bermuda, lona), saturação alta, contraste
  médio, sem vinheta, sem profundidade de campo durante a luta.
- **Serrilhado:** bordas pouco suavizadas (silhuetas com degraus visíveis).
- **Câmera:** perto, baixa, campo de visão moderado; os dois corpos ocupam de
  metade a dois terços da altura da tela.

## Achados, em ordem de impacto por custo

### 1. Sombra dos lutadores na lona — aplicado

- **Original:** sombra macia ao lado dos corpos em todo quadro (`00104`,
  `00324`, `00420`).
- **Nosso:** nenhuma sombra visível; os lutadores pareciam flutuar/recortados.
- **Causa:** a luz principal ficava exatamente na vertical
  (`godot/tools/build_bowl_arena.gd`, `_build_key_light`: posição
  `(0, 9, 0)` apontada para baixo), então a sombra caía embaixo do próprio
  corpo; dois preenchimentos de 1,6 no alto lavavam o resto.
- **Correção:** chave deslocada 3,2 m e 2,6 m para o lado (cerca de 25° da
  vertical), ainda mirando o centro; borrão da sombra de 2,0 para 1,2.
- **Custo:** +0,6 ms de GPU (10,1 → 10,7 ms; em outra execução +0,9 ms). Cabe
  nos 16,7 ms. Para compensar, ver proposta A.

### 2. Volume dos corpos e rostos escuros — aplicado

- **Original:** rostos e troncos legíveis de qualquer ângulo, lado em sombra
  quente.
- **Nosso:** tudo iluminado de cima: rostos escuros (o lutador de pele escura
  ficava quase preto), corpo chapado, sombra azulada.
- **Causa:** as duas luzes de preenchimento a 7,2 m de altura
  (`_build_fill_lights`) e ambiente azul `#aab6d6`.
- **Correção:** as mesmas duas luzes sem sombra, agora baixas: uma fria
  (`#dfe8ff`, 1,8) oposta à chave a 3,2 m de altura e uma quente fraca
  (`#ffe9d6`, 0,9) de frente a 3,0 m; ambiente neutro-quente `#d6cdc8`; chave
  de 2,6 para 3,0.
- **Custo:** sem diferença mensurável (mesma contagem de luzes).
- **Efeito colateral:** a lona perdeu um pouco do azul (ficou mais neutra).

### 3. Pele sem brilho nem relevo — aplicado (parcial)

- **Original:** brilho largo em ombros/costas/coxas e músculo bem marcado.
- **Nosso:** pele fosca e lisa.
- **Causa:** `godot/arena/caf_character.gd`: `CAF_SKIN_ROUGHNESS = 0.6`,
  `SKIN_NORMAL_SCALE = 0.2`, `CLOTH_NORMAL_SCALE = 0.15`;
  `godot/arena/fighter_rig.gd`: `SKIN_RIM = 0.2`.
- **Correção:** rugosidade 0,45; normal da pele 0,3; normal do tecido 0,3;
  borda 0,3. **Testado e rejeitado:** normal da pele em 0,75 — o relevo vira
  veias/manchas (o mapa `tf0` é forte demais sem o filtro do shader original).
- **Custo:** sem diferença mensurável.
- **O que falta para chegar no original:** espalhamento sob a pele e suor não
  existem no renderizador Mobile como opção pronta; ver proposta C.

### 4. Cores menos cheias — aplicado

- **Original:** vermelho da lona e pele saturados.
- **Nosso:** levemente lavado.
- **Causa:** `_build_environment` sem ajuste de saturação.
- **Correção:** `adjustment_saturation = 1.1` (o ajuste de cor já estava
  ligado para o contraste).
- **Custo:** sem diferença mensurável.

### 5. Roupa lisa — não aplicado (conteúdo, não renderização)

- **Original:** estampa, costuras e dobras em toda peça.
- **Nosso:** uniforme padrão branco/preto de uma cor só; a rash guard preta
  mostra manchas de brilho sem forma.
- **Causa:** `godot/arena/caf_standard_uniform.gd` gera cor chapada + logo;
  rugosidade 0,55 em `caf_character.gd` (ramo `"rg", "rn"`).
- **Correção proposta:** usar por padrão um kit com arte (skill
  `kit-adaptation`) nos dois lutadores e multiplicar a textura cinza original
  de costuras/dobras também no uniforme padrão; rugosidade da rash guard para
  ~0,7. **Custo:** nenhum de GPU; trabalho de arte.

### 6. Cabelo é um bloco preto — não aplicado

- **Original:** cabelo com fios e brilho anisotrópico leve.
- **Nosso:** volume preto sem detalhe.
- **Causa provável:** `caf_character.gd`, ramo `"ha", "be", "mu"`: rugosidade
  0,85 e cor `HAIR_COLOR` quase preta multiplicando a textura. Não investigado
  a fundo (não conferi qual textura de cabelo cada penteado carrega).
- **Correção proposta:** conferir a textura de fios dos penteados usados,
  clarear a cor que a multiplica e baixar a rugosidade para ~0,6.
  **Custo:** nenhum.

### 7. Fundo preto — decisão do operador

- **Original:** academia inteira visível e iluminada (luz pré-calculada).
- **Nosso (prática no bowl):** estúdio escuro, cadeiras vazias, fundo
  `#05060a`.
- **Causa:** desenho da arena (`_build_environment`, `Estudio`).
- **Correção proposta:** para o modo prática, uma arena de academia clara
  (paredes, pôsteres, janelas com luz pintada na textura, sem luzes novas).
  **Custo estimado:** 0,5–1,5 ms conforme a geometria; não medido.

### 8. Outras arenas com a mesma chave vertical — não aplicado

- **Causa:** `godot/arena/ibjjf_lighting.gd:110` e
  `godot/arena/ufc_opens_lighting.gd` (`_key`) também põem a chave em
  `(0, altura, 0)`. `adcc_hall_lighting.gd:63` já é inclinada.
- **Correção proposta:** repetir os itens 1 e 2 nelas depois que o operador
  aprovar o resultado no bowl. **Custo esperado:** o mesmo do item 1.

## Propostas com custo (não estão no código)

| | Proposta | Ganho visual | Custo de GPU na Iris Xe |
| --- | --- | --- | --- |
| A | Filtro de sombra suave de médio para baixo (`project.godot`) para pagar o item 1 | bordas um pouco mais granuladas | −1,1 ms (medido em 29/11) |
| B | Luz ambiente hemisférica por céu (céu claro em cima, lona embaixo) + reflexo do céu | pele com reflexo largo, como os mapas de cubo do `yPreLight` | **+2,2 ms medido hoje** (10,8 → 13,2); do jeito testado também lavou o contraste. Rejeitado por ora |
| C | Shader de pele próprio: difusa "wrap" com terminador avermelhado + especular de dois lóbulos + máscara de suor | o maior salto restante na pele | não medido; estimativa +0,3–0,8 ms (só nos pixels de pele) |
| D | Sombra de contato barata: mancha escura projetada sob cada corpo (o original tem `yPlaneShadowMap`) | pés e costas mais "colados" | não medido; estimativa < 0,3 ms |
| E | SSAO | contato entre corpos | não existe no Mobile; exige Forward+ (15–17 ms medidos em 29/11). Fora |
| F | SSR / reflexo plano na lona | o original não mostra reflexo nas capturas | fora |
| G | Profundidade de campo na luta | o original não usa na luta | fora |
| H | Penumbra (`light_size`) na chave | sombra que abre com a distância | +3,6 ms (medido em 29/11). Fora |
| I | Anisotropia nas texturas da pele/roupa e nitidez do rosto | rosto menos borrado de perto | não medido; estimativa < 0,2 ms |

## Mudanças aplicadas (resumo)

| Arquivo | Mudança |
| --- | --- |
| `godot/tools/build_bowl_arena.gd` | constantes `KEY_OFFSET_M`, `KEY_SHADOW_BLUR`, `KICKER_*`, `FRONT_FILL_*`, `SATURATION`, `AMBIENT_COLOR`, `KEY_ENERGY`; `_build_key_light`, `_build_fill_lights`, `_fill_light`, `_build_environment` |
| `godot/assets/venues/bowl/bowl_arena.tscn` | os mesmos valores, editados à mão nos nós `Ambiente`, `LuzPrincipal`, `LuzTatame0`, `LuzTatame3` (a cena não foi regenerada para não trocar os 2.500 IDs) |
| `godot/arena/caf_character.gd` | `CAF_SKIN_ROUGHNESS` 0,6 → 0,45; `SKIN_NORMAL_SCALE` 0,2 → 0,3; `CLOTH_NORMAL_SCALE` 0,15 → 0,3 |
| `godot/arena/fighter_rig.gd` | `SKIN_RIM` 0,2 → 0,3 |
| `godot/tests/run_bowl_tests.gd` | regressão: chave fora da vertical e mirando o centro, preenchimentos baixos e sem sombra, saturação |

Medição final, antes × depois de tudo (montada, intercalado): **10,1 ms →
10,7 ms de GPU**.
