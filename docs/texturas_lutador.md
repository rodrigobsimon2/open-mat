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
