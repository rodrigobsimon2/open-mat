# Roster: atletas e rostos

O `godot/assets/career/roster.json` sai daqui: 151 atletas de nove categorias, com o nome e a
academia do ranking, e país, nascimento, cartel e estilo quando uma ficha diz. Fotos, medições e
revisão ficam em `analysis/cache/roster/`, fora do git e do jogo. O uso em carreira está em
`godot/career/AGENTS.md`.

## Regras

- **Mesma foto, mesma pessoa.** Dois IDs com a mesma foto se juntam sem perguntar (`SAME_PERSON` em
  `roster.rs`): fica o primeiro, e a vaga vai para o próximo do ranking com **ID novo**
  (`REPLACEMENTS`), para ninguém herdar resultado nem rosto. ID nunca é reaproveitado, porque o save
  guarda por ID.
- **Sem foto, sem vaga.** Quem está no ranking e não tem foto nenhuma passa a vaga para quem tem ficha com
  foto e luta no mesmo peso (`GIVEN`, em `given.rs`), com ID de 30 em diante. A vaga mantém o overall.
- Atleta pedido pelo operador que não está no ranking entra em `EXTRAS`, com ID de 20 em diante.
  `INSTEAD` aponta a ficha certa de um homônimo, e `nogipedia_slug` recusa outro nome do meio.
- Quem o operador tira do jogo entra em `LEFT` (hoje vazia) e continua em `EXTRAS`, para os IDs seguintes não
  mudarem; na carreira em andamento ele some como quem se aposentou.
- Nunca citar o técnico Melqui Galvão. Academia confirmada pelo operador: Fabricio Andrey na Alliance.
- A semente do sorteio de estilo é o nome inventado antigo (`game_name`): trocar o nome mostrado não
  muda estilo nem overall de ninguém. Overall, categoria e país sorteado são calibração.
- **Respeite os sites:** página em cache não se pede de novo; o Nogipedia pede 10 s entre pedidos e
  veta `/api/`; a FloGrappling recusa pedido direto e isso não se contorna (a lista dela é
  `flo.tsv`, preenchido pelo operador).

## Dados

```sh
cargo run --release --manifest-path tools/roster_scrape/Cargo.toml -- \
  analysis/cache/roster godot/assets/career/roster.json
```

`style.rs` lê as lutas uma a uma do BJJ Heroes ou do Nogipedia (nunca somados) e calcula estilo e
tendências. As fichas não trazem quedas, raspagens nem passagens. Quem tem poucas lutas recebe um
estilo sorteado em volta do build. O gerador preserva o rosto se ID e nome coincidirem.

## Rostos

Dois caminhos. **Com imagem neutra** (de frente, sem expressão, fornecida pelo operador; os 151 atletas), a
cabeça, a pele e os olhos saem dela. **Sem imagem neutra**, valem os passos numerados abaixo.

A neutra de cada atleta fica em `analysis/cache/roster/photos/neutras/<id>.png` (ou `.jpg`), e é a foto
dele para tudo: a folha de comparação e o `faces.py` usam ela, e as fotos antigas (`photos/inbox`,
`photos/heroes`…) só valem para quem não tem neutra. Neutra nova entra ali com o ID do roster no nome.

- **Imagem neutra**, com ferramentas fora do repositório: `~/tools/modal/faces.py` roda MICA, FLAME e
  FreeUV numa GPU alugada (`modal run faces.py --photos DIR --out DIR`), e `~/tools/freeuv/bake`
  (`bake iris`, depois `bake mould`) molda a cabeça do jogo na malha. A pele é sempre a SUAVE, decisão
  do operador. Para o jogo: `godot --headless --path godot -s tools/build_roster_faces.gd -- <pastas>`,
  que escreve `<id>.bin`, `<id>.webp` e `<id>_eye.webp`; quem veste é o `RivalBody`.
- Cabelo, barba e cor continuam vindo do `face_overrides.tsv` (passo 5), inclusive para eles.
- Os `.webp` são lidos como bytes (`addons/raw_files`), e `check_exported_pack.gd` confere se foram no
  build.

1. **Fotos:** `python3 tools/roster_scrape/photos.py` lê as das fichas em cache; `cargo run
   --manifest-path tools/roster_scrape/Cargo.toml -- --missing [--offline] [--inbox DIR]` procura as
   que faltam e aceita uma pasta local com o ID no nome. `excluded.tsv` e `rejected.sha256` barram.
2. **Cabeças do jogo:** `godot --headless --path godot -s tools/export_roster_presets.gd --
   "$PWD/analysis/cache/roster"`.
3. **Ajuste:** `.venv-face/bin/python tools/roster_scrape/faces.py`. Os pontos densos do MediaPipe
   escolhem a cabeça e os sliders, o EOS dá só a pose, o CLIP (`grooming.py`) lê origem, barba e tipo
   de cabelo, e a silhueta escolhe o corte.
4. **Forma por vértice (MICA):** `faces.py --mica` escreve as entradas; em `~/tools/MICA` (fora do
   repositório, ambiente próprio, licença de pesquisa não comercial) rode `demo.py`; rodar o
   `faces.py` de novo lê a saída. O que os sliders não reproduzem vira
   `godot/assets/career/faces/<id>.bin`, menos para
   quem tem `<id>.webp`: esse foi moldado da neutra e o `faces.py` não toca nele.
5. **Aplicar:** `apply_faces.py` lê `review.tsv` e, por cima, `face_overrides.tsv` (ID, nome,
   `chave=valor`), onde ficam as correções à mão, inclusive tom de pele e `country=`.
6. **Conferir:** `tools/roster_sheet.gd -- <saída.png> "$PWD/analysis/cache/roster"` com xvfb põe a
   foto ao lado de cada rosto: a neutra ou, sem ela, o recorte da antiga (`crops/`).

- A diferença de cada atleta para a média é exagerada de propósito (`GAIN`): sem isso os rostos saem
  iguais. É caricatura, não medida, e erro de reprojeção não prova semelhança.
- O tom lido confunde luz colorida, sombra ou foto escura com pele escura: confira pela foto de luz
  mais neutra e corrija com `skin_shade`.
- Ainda erram bigode fino, cavanhaque e alguns barbeados. O jogo só tem um bigode.
- MICA e FLAME estão no `NOTICE.md`, no README e nas páginas, com agradecimento. A geometria derivada
  vai no repositório por decisão do operador.
- O operador ainda não avaliou a folha dos 151 rostos novos numa luta.
