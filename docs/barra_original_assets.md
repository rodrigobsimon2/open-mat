# Barras de stamina — 24/11/2026

Há duas barras visuais, agora com 18 px de altura (antes 36): azul à esquerda
e vermelha à direita. Atributos e
stamina numérica saíram do HUD; os atributos continuam influenciando o grappling.
O preenchimento acompanha stamina atual e o fundo intermediário mostra o teto
reduzido por fadiga, ambos divididos pela capacidade inicial. Reiniciar a luta
atualiza as barras a partir dos novos pools.

## Evidência original

REA 6.8.0 / Ghidra 12.1.3 / Java 21.0.13+9, linguagem Xenon. Sonda:
`analysis/motion_assets/original_stamina_hud_probe/`.
Capture `ev_23536b2a110a9edd7689d94e8f273424fdfc0247aa40b56c25b1d803666cfd25`;
decompile_all `ev_1cc70c8ec32e625af4bfa45797eb4c7ae22aeda8dd8aa9e707c8d615d46cf3f6`.
20 exports, zero falhas de exportação, processo finalizado com código zero e
cleanup verificado. O carrier SHA-256 é
`7fddf1a0f4a02342623ad474470d31f6a91dedc97001d0fe27fb4e949de209bb`.

Em 0x82d372f8 e 0x82d37538, as tracks `bar_g` e `bar_y` recebem razões derivadas
de current (+0xf20) e ceiling (+0xf1c), divididas por base (+0xf10).
As strings ficam em 0x8214db14/1c/24. `bar_r` usa também +0xfe8; essa terceira
track e as animações de adrenalina não foram reproduzidas. A seleção left/right
em 0x82d37188 foi lida nas instruções e confirmada pelos assets: seu pseudocódigo
termina em halt_baddata por tailcall fora do recorte. Não confundir exports sem
falhas com decompilação completa de toda função. Não houve execução do original.

Origem gráfica: `DAT/hud/exh_ppv.pac`, SHA-256
`6cc3f5bd05de499e87c2ac63d0369a0258c8ed936bafcddfddc958b341d72316`.
Os PACs `S_bar1_left` e `S_bar1_right` contêm MAD/POF0 e arquivos TEX.
Cada TEX oferece o atlas lateral e a máscara `S_barSub`, 256×32.
As entradas DDS têm wrapper `360`, blocos DXT5 tiled e endian 8in16.
O exportador desfaz o layout e troca os bytes; não desenha elementos novos.
Referência do endereço tiled: [Xenia texture_address.h](https://github.com/xenia-project/xenia/blob/master/src/xenia/gpu/texture_address.h).

Reprodução: `python3 -m tools.export_stamina_hud_assets`.
DDS e hashes individuais em `godot/assets/hud/stamina_original/manifest.json`.
`StaminaBar` usa a máscara original com tintas azul/vermelha; posicionamento,
camadas e marcador de fadiga são adaptações. Não é reprodução integral das
animações MAD nem de todos os elementos do atlas.

Testes cobrem endereços tiled, formatos, endian, truncamento, PACs aninhados,
proveniência, dois lados, razões current/base e ceiling/base e reinício.
Validação visual de contraste, proporção e sobreposição pendente com o operador.
