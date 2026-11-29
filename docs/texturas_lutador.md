# Texturas originais do lutador

Até 28/11/2026 o `FighterRig` trocava todos os materiais por cores chapadas
(pele bege, short azul/vermelho): a malha, o esqueleto e as animações eram
originais, as texturas não. Agora a pele usa as texturas do próprio
`DAT/chara/001/001.pac` (`all.tex`).

## Decodificação

- Todas as texturas são MCT2: dois componentes BC1 (cor e alfa no canal verde),
  cada um com planos de endpoints e seletores comprimidos em LZX.
- Texturas pequenas (olhos, cílios, protetor) trazem um único quadro
  XMemCompress `FF u16 u16`. As grandes (`001_skin` 2048², normais 1024²)
  trazem um **fluxo LZX em vários quadros**: quadros de 32 KiB com só
  `u16 tamanho_comprimido`, um quadro final `FF` e terminador `0000`. Árvores
  de Huffman, offsets repetidos, histórico e o restante do bloco atravessam os
  quadros (semântica do `lzxd` do libmspack). `tools/lzx_texture.py`
  (`LzxFrameStream`, `decode_xmem_packet`) implementa isso com leitura por
  tabela; o caminho antigo de quadro único continua igual (testes dos olhos).
- `tools/export_fighter_textures.py` gera em
  `godot/assets/fighters/001/textures/`:
  - `skin_diffuse.png`: atlas RGB (corpo, rosto, orelhas, mãos, pés, dentes);
  - `skin_roughness.png`: `0,92 − 0,55 × especular`, com a máscara especular
    tirada do alfa do atlas (o Godot não inverte canal);
  - `skin_normal.png` e `trunks_normal.png`: DXT5nm (X no alfa, Y no verde,
    sem sinal), Z reconstruído e Y invertido de DirectX para OpenGL.

## Materiais no Godot

- Malhas `yVFighterSkin`: atlas, rugosidade e normal com `normal_scale 0,25`.
  O normal original tem poros e pelos muito marcados, e o shader de pele do
  jogo (`yvfighterskin`, parâmetros `g_fNormalFx*`) o atenua. O valor foi
  escolhido comparando lado a lado 1,0 / 0,25 / 0,1 / sem normal; em 1,0
  apareciam faixas escuras.
- Short: cor do corner com o normal original do tecido em `0,1`. As estampas
  `001_trunks_c*` ("ICE MAN", patrocinadores) não são usadas, e o relevo
  delas fica quase invisível nessa intensidade.
- Olhos e cílios mantêm os materiais de `docs/olhos_lutadores.md`.

## Pendências

- Shader de pele original (`yvfighterskin`: brilho/suor, `wrinkles_n`, marcas
  de sangue/hematoma de `etcData.pac`) e a iluminação da arena original.
- Árbitro ainda com material chapado.
- O modelo 001 é um lutador real do roster; um corpo genérico pode vir das
  peças do CAF (`cafdata_yz.mpc`: `mb0` corpo base, `th*` cabeças).

## Cabeça e rosto: linhas e manchas (29/11/2026)

Reclamações do operador: "ainda tem linhas na cabeça" e "manchas no rosto dos
modelos". Tudo vinha da composição do atlas de pele (`tools/caf_skin.py`), não
de importação antiga.

| Defeito visto | Causa medida | Correção |
| --- | --- | --- |
| Traços claros no alto da cabeça | A malha do couro cabeludo (`ha`, `yVFighterSkin`) lê texels fora da máscara de cabelo: cantos arredondados e coluna direita do remendo do topo, reentrâncias entre os lóbulos e a ponta direita da faixa | `tools/caf_scalp.py`: por ilha de UV da malha, continua o cabelo espelhado para cima e até as bordas esquerda/direita da ilha; a ilha que é toda cabelo (o topo) é preenchida em todos os lados; cada ilha ganha 12 texels de margem, porque a filtragem e os mipmaps leem fora dos UVs |
| Riscos escuros sobre cabeça mais clara | O cabelo pintado cobria só 75% da pele (`BEARD_STRENGTH` valia para todo cabelo) e os cartões de cabelo (`ha_t`) são mais escuros | `hair_strength`: 100% no couro cabeludo, 75% só nas sobrancelhas (`BROW_ZONE`) |
| Testa mais clara que as bochechas, com borda reta | Um nível de alfa para todas as camadas de detalhe: a testa saía 23% mais clara | `local_levels`: cada texel é comparado com a média da sua vizinhança (caixa de 24 texels) |
| Pele granulada, nariz e olhos escuros | Contraste total do detalhe | `DETAIL_STRENGTH = 0,5` |
| Linha reta sob os olhos e ao lado das orelhas | Zona "sem barba" com borda dura | `clean_face` cobre o rosto todo e entra em 70 texels |
| Quadrados escuros perto das orelhas | Costeletas da camada de barba acima da zona | `BEARD_ZONE` sobe até a altura dos olhos |

**Inferência:** o alfa das camadas `th*` é tratado como multiplicador de tom.
O shader original (`yVFighterSkin`) não foi decodificado; no original os
cartões de cabelo e a filtragem escondem as bordas da máscara.

**Tentativas descartadas:** estender o cabelo por linha do atlas (sem olhar a
malha) pintou faixas sobre os olhos e as bochechas; repetir um único texel na
borda desenhou listras na nuca.

**Nuca (depois):** a linha do cabelo na nuca saía em degraus. O preenchimento
de fim de linha ia até 76 texels e, onde a linha do cabelo corre junto à ponta
da faixa (o centro da nuca), desenhava barras. O fim de linha agora tem limite
próprio (`SCALP_ROW_GAP_PX = 28`, mais a margem) e a máscara de cabelo é lida
com interpolação (`mask_cover`). Resta um degrau pequeno no centro da nuca e
uma faixa de pele mais clara logo abaixo do cabelo, que não vem do atlas (o tom
ali é o da pele lisa): é a borda da malha do couro cabeludo sob a luz.

**Lacuna:** conferido em capturas paradas dos dois lutadores da arena; os
outros 16 personagens (juízes, corners, rostos do criador) usam a mesma regra
e não foram olhados um a um.
