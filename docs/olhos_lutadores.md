# Textura original dos olhos — 24/11/2026

O material de depuração pintava de branco qualquer mesh com `eyes_`, incluindo
pele e pálpebras. `FighterRig` agora seleciona somente `yVFighterEye` para o
material ocular, usando o diffuse original recuperado. Pele, boca, dentes e
cores dos shorts têm materiais separados. O shader provisório foi removido.

## Recurso e descompressão

Alvo: `DAT/chara/001/001.pac`, modelo `001_e.ymx`, textura
`all.tex/001_eye.dds`. O diffuse index 5 aponta para `001_eye` na tabela global
de 33 nomes. Identidades completas em
`analysis/eye_assets/source_identity.json` e no JSON junto ao DDS exportado.

Apesar da extensão, a entrada de 8.970 bytes é MCT2. O DDS embutido em 0x1c
identifica 128×128, DXT5 e quatro níveis. As duas regiões de componentes ficam
em 0xa0 (7.970 bytes) e 0x1fe0 (810 bytes). Cada região começa com 24 bytes de
metadados e contém dois pacotes LZX independentes, janela de 19 bits, com
5.440 bytes descomprimidos por pacote. São endpoints e seletores para 1.360
blocos BC1: 128², 64², 32² e 16². A recomposição usa RGB do primeiro componente
e canal verde do segundo como alfa. Essa interpretação decorre dos bytes e
da recomposição; não houve execução do jogo Xbox 360.

`tools/lzx_texture.py` implementa a decodificação limitada a esses pacotes,
sem dependências nativas. Os quatro fluxos foram comparados byte a byte com
[libmspack lzxd.c](https://github.com/kyz/libmspack/blob/master/libmspack/mspack/lzxd.c)
compilado temporariamente: resultados iguais. Isso valida os fluxos LZX;
a interpretação dos componentes e a aparência têm validação separada.
Os campos restantes do cabeçalho de componente não foram identificados.

Reprodução: `python3 -m tools.export_fighter_eye_assets`.

- `analysis/eye_assets/eye_diffuse_original.dds`: RGBA8, quatro níveis originais,
  87.168 bytes, SHA-256
  `22607971c82a29f19122a3d89a9b2ce192bd5e9aee3b5e87da01ef50b1bb031a`.
  Preservado fora da árvore Godot, pois a cadeia parcial não carrega no motor.
- `godot/assets/fighters/001/eyes/eye_diffuse.dds`: os quatro níveis originais,
  sem alteração, acrescidos de 8², 4², 2² e 1² por média 2×2. Cadeia completa,
  87.508 bytes com cabeçalho; payload 87.380 bytes. Aplicado nos dois rigs.
- `eye_diffuse_runtime.dds`: cópia idêntica mantida para referências anteriores.

A correção inicial separava o material runtime, mas deixava um DDS incompatível
em `res://`. A prévia do editor ou outras referências ainda podiam carregá-lo.
A regressão agora carrega explicitamente ambos os caminhos públicos no Godot.

A cadeia original permanece preservada. Nenhuma íris foi redesenhada.
O fixture comprimido permite regressão independente da ISO, inclusive hashes,
pupila escura, dimensões, mipmaps e tratamento de entradas inválidas.
`run_presentation_tests.gd` verifica o material real dos dois lutadores.
A validação visual de orientação, cor e leitura dos olhos pertence ao operador.

## Contraste do material ocular (24/11/2026)

Após o relato de olhos ainda brancos, foi conferida a cadeia real: o material
ativo da superfície recebe o DDS correto; os dois vértices centrais frontais
(UV próximo de 0,5/0,5) amostram pupilas escuras. Os 32 triângulos ao redor
dessas pupilas têm winding horário do Godot e normais de vértice voltadas para
fora. Raios sobre os vértices deformados da pose `AA000_00_A` atingem a
superfície ocular antes da pele. Essas verificações não indicaram uma falha
de UV, descarte de faces frontais ou oclusão da pupila nessa pose.

O material ocular agora usa `SHADING_MODE_UNSHADED` e `SPECULAR_DISABLED` com
o diffuse original. Isso retira da pequena superfície ocular o reflexo branco
PBR, que independe da cor da pupila, e conserva a leitura do mapa em iluminação
forte. É uma escolha de apresentação: os olhos deixam de reagir à iluminação
da arena. Não houve alteração no DDS ou desenho de íris nova.

O reflexo PBR é uma hipótese para o relato, não uma causa visual demonstrada.
O render GPU não pôde ser exercitado no ambiente restrito (X11/Wayland
indisponíveis); a aparência continua pendente com o operador. A regressão
`tests/run_eye_material_tests.gd` confere material ativo, caminho do diffuse,
pupilas/UVs, winding e esferas de contato transformadas, nos dois rigs.

## LOD gerado removia as pupilas (24/11/2026)

Causa demonstrada: `fighter_001.glb.import` tinha `meshes/generate_lods=true`.
Os cinco LODs que o Godot gerou para a superfície ocular eliminam os dois
vértices centrais das pupilas (UV ≈ 0,5/0,5); a câmera normal de jogo, a
alguns metros, seleciona esses LODs e o olho fica todo branco. Os testes
anteriores examinavam apenas a malha detalhada.

Correção: `meshes/generate_lods=false` no import do GLB (afeta o corpo todo;
custo desprezível para dois lutadores). Regressão em
`tests/run_eye_material_tests.gd`: cada superfície ocular deve ter zero LODs
(`RenderingServer.mesh_get_surface(...)["lods"]`); falhava com 5 antes da
correção. A ferramenta de exportação não gera o `.import`; preserve esse valor
ao reimportar. Validação visual (perto e longe) pendente com o operador.

## Causa real dos olhos brancos: cartão de cílios opaco (24/11/2026)

A correção de LOD acima era real, mas **não** era a causa visível. Uma captura
renderizada (Xvfb + OpenGL3, câmera a 0,25 m e 6 m do rosto) mostrou íris e
pupila corretas e **meias-luas brancas opacas** nas pálpebras inferiores e uma
linha branca nas superiores. De longe elas dominam o olho.

Varredura: escondendo cada uma das 28 malhas e contando pixels brancos na
região dos olhos, só a malha 27 zera a contagem (268 → 0). Ela vem de
`001_t.ymx`, que o exportador rotulou "teeth": shader `yVFighterEasy`,
diffuse global 13, UV 0..1, na mesma altura dos globos oculares
(y −169..−167 cm; o protetor bucal `yVMouthpiece` fica a −163 cm). O pacote
traz `all.tex/001_eyelash.dds` (256×128, RGB escuro, fios só no alfa). Logo,
`001_t.ymx` é o **cartão de cílios**; o protótipo o pintava com o material
branco de dentes.

Correção: `tools/export_fighter_eye_assets.py` também exporta
`godot/assets/fighters/001/eyes/eyelash_diffuse.dds` (original preservado em
`analysis/eye_assets/eyelash_diffuse_original.dds`); `FighterRig` aplica a ele
material `TRANSPARENCY_ALPHA`, sem culling e sem especular
(`EYELASH_MESH_TAG`). O GLB não foi reexportado; o rótulo "teeth" permanece no
nome da malha e está documentado no código. Após a correção a contagem de
pixels brancos é 0 e, de perto, aparecem cílios escuros. Regressão:
`_test_eyelash_card` em `run_eye_material_tests.gd`.

Inferência: a ligação índice global 13 ↔ `001_eyelash.dds` não foi lida de uma
tabela; apoia-se em geometria, UV e conteúdo da textura. O material ocular
continua unshaded (decisão anterior); validação visual com o operador.
