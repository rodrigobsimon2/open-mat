# Arena Bowl (UFC BJJ) no lugar do octógono — 24/11/2026

Pedido do operador: importar `arena-bowl-godot.zip` no lugar da arena em uso.
Contexto de escopo: o jogo-alvo não tem grade; locais previstos são tatame
quadrado, ringue do Pride e o bowl.

## Origem e o que entrou

Pacote do operador (`arena-bowl/`: `arena.tscn` gerado, `ferramentas/gerar_arena.gd`,
`explorar.gd`, `LEIA-ME.md`), lido por inteiro antes da importação.

- O gerador foi portado para `godot/tools/build_bowl_arena.gd` (GDScript
  tipado); dimensões em `godot/arena/bowl_geometry.gd` (`BowlGeometry`):
  centro plano 6,42 m entre faces (apótema 3,21 m), 8 rampas até 4,30 m com
  altura `0,72 · t^1,85`, borda até 4,57 m (9,14 m entre faces externas).
  Normais das faces iguais às do octógono original (múltiplos de 45°).
- Cena gerada: `godot/assets/venues/bowl/bowl_arena.tscn` — mesmos nós e
  geometria do `arena.tscn` do pacote (conferido por lista de nós), exceto:
- **Não importados**: `explorar.gd` / nó `Explorar` (teclado WASD + mouse —
  o jogo é só controle) e a `CameraGeral` (a arena tem câmera própria).
- Iluminação e ambiente passam a ser os do pacote (luz branca no tatame,
  vermelha ao fundo); saíram `WorldEnvironment`, `SunLight`, `RingKeyLight`,
  `RingFillLight` da cena da arena, e o estádio original (`EmptyStadium`) e o
  octógono (`OctagonArena`) deixaram de ser instanciados. Os scripts/assets
  deles continuam no projeto (podem servir ao ringue do Pride).

## Comportamento

- `BowlArenaVenue.install` instancia o bowl e define o limite dos lutadores
  no topo das rampas (`OctagonBoundary.apothem_m` = 4,30 + 0,10 m; antes a
  grade a 4,63 m). A câmera continua dentro desse limite.
- Apoio no chão: primeiro o limite horizontal, depois a altura do bowl sob
  as esferas de contato (`BowlGeometry.lift_for`). Par engajado: uma única
  elevação (mantém o contato; o parceiro mais baixo pode flutuar um pouco numa
  rampa). Em pé: cada lutador pisa na própria altura.

## Testes

`godot/tests/run_bowl_tests.gd` (perfil, 8 rampas iguais, elevação, par no
centro e na rampa); arena (bowl instalado, um só ambiente, explorador
ausente, limite nas rampas); locomoção (deslizar no limite mantém os dois
sobre o bowl). Captura renderizada (Xvfb/OpenGL3) conferida: lutadores em pé
no centro, rampas, estúdio e arquibancadas. Validação visual pendente com o
operador, em especial o comportamento nas rampas.

## Ampliação (24/11/2026)

Pesquisa: o UFC BJJ não publica medidas do Bowl; é um fosso rebaixado com
paredes curvas graduadas que devolvem a ação ao centro (atletas usam a
inclinação para ataques). Adaptação: centro plano = área do octógono do jogo
original (apótema 4,63 m, ≈ 30 pés como o cage do UFC; +44%), paredes de
1,5 m subindo 0,90 m, borda até 6,43 m; estúdio, luzes e arquibancadas
escalados (×1,44, 9 assentos por fileira, 4 fileiras). **Os lutadores ficam
no centro plano** (não sobem as paredes): limite no pé da parede.

## Visual do UFC BJJ (27/11/2026)

Referência: foto do Bowl real enviada pelo operador. Os logos também vêm dele, em
`godot/assets/venues/bowl/logos/`:
- recortados e com o fundo transparente;
- o xadrez desenhado no Hayabusa e no UFC BJJ foi removido pela cor;
- o Fight Pass ganhou "FIGHT PASS" branco, como no tatame da foto;
- há uma variante branca do UFC BJJ para o telão.

Mudanças em `tools/build_bowl_arena.gd`:

- **Cores:** tatame e rampas azul-claros (`#c6d8d9`/`#cfdfe0`), borda clara e face
  externa escura.
- **Centro:**
  - octógono vermelho (apótema 3,0 m, faixa de 0,24 m);
  - logo UFC Fight Pass com 3,4 m de largura, lido do lado da câmera da luta (+X);
  - saíram a linha central e as marcas de início.
- **Rampas:** um logo por face, curvado com o perfil da rampa e mapeado pelo
  comprimento de arco. A base fica voltada para o centro, como na foto. Ordem
  `RAMP_LOGOS`, a partir de +X:

  | Face | Logo |
  | --- | --- |
  | +X | Hayabusa |
  | +X+Z | UFC BJJ |
  | +Z | Monster |
  | −X+Z | Fuji Mats |
  | −X | Hayabusa |
  | −X−Z | UFC BJJ |
  | −Z (entrada) | Anthropic |
  | +X−Z | Monster |
- **Estúdio:**
  - paredes de cortina preta;
  - colunas de luzes pontuais (um MultiMesh);
  - telão com o UFC BJJ sobre o túnel;
  - faixas vermelhas no túnel.
- As cadeiras em volta continuam.
