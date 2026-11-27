# Estádio vazio: recursos originais e reconstrução estática

O bundle em `godot/assets/stadium/` usa arquitetura do arquivo original
`DAT/stage/0000.pac`, separado do `octagon_00.pac` já usado pelo protótipo.
Nenhum arquivo de entrada foi alterado. Não houve aprovação visual humana.

## Reprodução e arquivos

```sh
python3 -m tools.export_stadium_assets godot/assets/stadium
```

O comando lê somente o membro selecionado através de
`analysis/xdvdfs_inventory.json`. Aceita `--inventory` e `--stage`; o estágio
0000 é o padrão estudado. Outros estágios só funcionam quando compartilham a
mesma organização de partes/tabela de texturas, validada pelo exportador.

Saída:

- `stadium.glb`: 72 malhas estáticas, sem esqueleto ou animações; 921.940 bytes.
- `stadium_materials.json`: mapa `Mesh_N` → nome DDS, com 72/72 malhas mapeadas.
- `textures/`: 68 DDS originais, processados pelo normalizador existente.
- `manifest.json`: hash de entrada/saída, limites, partes incluídas e omitidas,
  nomes de malhas alpha e limitações.
- `source_inventory.json`: nomes, offsets, tamanhos e SHA-256 de todos os
  membros originais, inclusive os omitidos.

Cópias compactas dos dois relatórios ficam em `analysis/stadium_assets/`.

## Observações do artefato

- PAC original: SHA-256
  `75e17a4d31beba0a13a3398c3ca6c24fc1767b6c6e61cb78e7bf51a56e15c058`.
- Membro no ISO: offset 666.195.968, tamanho 3.387.488 bytes. A identidade e o
  caminho do ISO são os registrados no inventário existente do repositório.
- GLB exportado: SHA-256
  `fbee9353fbff75b3aeaa737f439e996a9bbaa265c346081dea4a5aee73d1e64e`.
- O PAC contém modelos `0000.ymx`, `_a`, `_t`, `_m`, `_m_t` e partes adicionais
  de FX, monitores e luzes. Também contém pools separados `_aud.ydp`,
  `_osp.ydp` e `_spr.ydp`.
- As malhas selecionadas usam shaders `yVBackground` e `yVBackgroundA`.
  Os materiais de arquibancada fazem referência a `chair_02`, `vip_02`,
  `vip_03`, escadas e elementos arquitetônicos. Não há shader de lutador
  nem criação de instâncias de público pelo bundle.
- A parte `_m` contém 19 malhas com X aproximadamente em `[0, 59,27]` metros:
  uma metade da arquibancada. As partes principais têm geometria simétrica
  de piso, placas e portas em ambos os lados.
- A tabela global de nomes de textura ocupa `[header[11]+8, header[12]+8)`,
  com 16 bytes por nome; `header[9]` declara 59 entradas no modelo 0000.
  `header[13]` vale 4 e truncava a lista no parser compartilhado. O novo
  wrapper valida contagem/intervalo e substitui apenas essa lista, mantendo
  o decodificador geométrico existente. O parser compartilhado não foi alterado.
- O modelo final preserva a conversão usada pelo exportador GLB:
  `(x, y, z)` em cm → `(x, -y, -z) / 100` em metros. Bounds:
  X ±59,2726 m, Y de -1,2249 a 36,6703 m, Z aproximadamente ±77,7475 m.
  O piso do estádio fica abaixo do piso do octógono elevado, sem reposicionar
  lutadores ou colisão de gameplay.

## Escolhas de reconstrução e limites

Foram incluídas `0000.ymx`, `0000_a.ymx`, `0000_t.ymx`, `0000_m.ymx` e
`0000_m_t.ymx`. Os dois últimos recebem cópias refletidas em X, com normais e
winding corrigidos, para completar a tigela. Esse espelhamento é uma adaptação
explícita: a análise estática dos recursos não demonstra como o jogo original
instancia ou anima a metade oposta.

Não são carregados pools YDP, personagens, feeds de monitores, FX ou estados de
iluminação originais. Isso estabelece ausência estrutural de instâncias de
público nesse export; não constitui auditoria visual de cada textura original.
O nome `yVBackgroundA` é usado para listar `alpha_meshes` no manifesto, como
inferência de tratamento alpha a ser verificada pelo operador.

A geometria usa posições estáticas autoradas. Animações LA2, transformações de
runtime e luzes proprietárias não são reproduzidas aqui. O comportamento do
jogo não foi observado executando; a engenharia reversa REA/Ghidra da sessão
principal documenta seu próprio escopo e suas evidências separadamente.

Na nova análise REA/Ghidra, `0x82cc71d8` carrega `stage/%04d.pac` separado
do octógono (Evidence
`ev_f51aa656b33b53f6f1e9e6ddbda281f6eacae3752ccc0722c5683bc0d9df467e`).
O follow-up `0x82cc63f8` percorre 59 modelos de nome na tabela `0x83335e70`,
com entradas distintas para malhas arquitetônicas e pools de público
(Evidence `ev_ea3caa651be6930979b960697a489a2868ccabeb9e78f048fafed7e83568bf13`).
Esses recortes confirmam a separação dos recursos; não estabelecem o
espelhamento escolhido para completar as arquibancadas deste protótipo.

## Verificação

`tests/test_export_stadium_assets.py`: 10 testes independentes, com PAC/JBOY
sintéticos e decodificador fake nomeado. Cobrem tabela global, reflexão,
seleção sem público, material por nome, unidades/eixos, proveniência, leitura
exata de membro no ISO, entrada ausente/truncada e CLI. O exportador e os testes
foram formatados com Black 25.1.0.

Pendências humanas: confirmar arquibancada completa, transparência correta,
texturas sem figuras de público e ausência de costuras no plano de espelho.
