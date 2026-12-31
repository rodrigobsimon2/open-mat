# Open Mat — guia do repositório

**Open Mat** (antes `bjj-decomp`) é um projeto pessoal, educacional e não
comercial: um jogo de jiu-jitsu sem kimono em Godot, sobre as animações,
os dados e as regras recuperados do UFC Undisputed 3 (Xbox 360) por engenharia
reversa com REA e Ghidra. O operador valida imagem e jogabilidade no Windows e
num Mac M4, com DualSense.

## Guias por pasta

Este arquivo entra em toda sessão. Os outros ficam ao lado do código e são lidos
só quando a tarefa passa por ali: abra o da linha antes de mexer.

| Assunto | Guia |
| --- | --- |
| Luta: controles, rotas, corpos, finalizações, câmera, HUD, pós-luta, som, Learn to Play | `godot/arena/AGENTS.md` |
| Arenas, caminhada, pódio, público, equipe e móveis | `godot/arena/ARENAS.md` |
| Gráficos, FPS, medições e latência | `godot/arena/DESEMPENHO.md` |
| Regras, placares, atributos, estamina, builds, CPU e simulação | `godot/grappling/AGENTS.md` |
| Carreira: semana, calendário, chaves, dinheiro, mensagens, rankings, treinos jogáveis | `godot/career/AGENTS.md` |
| Corpo, rosto, cabelo, roupas, kits, óculos, tênis e medalhas; telas do CAF | `godot/humans/AGENTS.md` |
| Conta, Face Scan e os dois serviços | `godot/account/AGENTS.md` |
| Atletas do roster e os rostos deles | `tools/roster_scrape/AGENTS.md` |
| Build, release, atualização automática, versão e página | `tools/AGENTS.md` |
| Jogo original, REA, formatos e captura de memória | `analysis/AGENTS.md` |
| Sistema visual das telas | `DESIGN.md` |
| Avisos, licenças e créditos de terceiros | `NOTICE.md` |

**Como manter os guias.** Um guia por pasta de código, e cada regra num lugar só.
Quando uma regra muda, reescreva o parágrafo dela; não acrescente um item que
contradiz o anterior. O guia diz a regra em vigor, a armadilha e o comando para
refazer. Citação do operador, data, motivo e número de calibração ficam no
cabeçalho do script que os usa, e a história fica no git. Não crie pasta de docs,
checkpoint nem lista de próximos passos.

## Decisões do operador (valem até ele mudar)

- **Só grappling.** Sem golpes, sem ROCKED ou DOWN e sem grade. Arestas `*_CAGE`
  nunca entram como estão.
- **Sem posições ou animações autorais** (ashi, knee on belly, single leg…). O realismo vem
  de simulação, builds, CPU e dos clipes que existem: os do original, os do chão do UFC
  Mobile 1 e os do BeJJ que o operador aprovou, como os da De La Riva, que é a guarda
  aberta padrão. Mecânica que o jogo lançado não usa
  (`SUBMIT_ISOLATION_*`) não entra sem pedido.
- **Fidelidade ao original.** Use animações e dados lidos por REA em vez de
  aproximações. O gabarito é o original rodando.
- **Sem kimono.** O kimono saiu do jogo em 27/12/2026, e o projeto à parte foi cancelado e
  apagado em 28/12/2026. Do BeJJ, só entram os clipes sem pegada de lapela que o operador
  aprovar.
- **A carreira é o foco.** Uma decisão e um preço por tela; competir custa energia e
  fadiga, e o custo aparece antes de confirmar.
- **Realismo de nível pro.** Maioria das lutas por pontos, placar apertado, e nenhum
  build dominante.
- **Roster com nomes, academias e países reais**, com rosto aproximado por foto. O
  jogador, os árbitros, os coaches e os estreantes são genéricos. O operador aceitou o
  risco; README, `NOTICE.md` e as duas páginas dizem como pedir a retirada. Nunca
  citar o técnico Melqui Galvão em nada do projeto.
- **CAF.** Rash guard e short; sem kimono, luvas, caneleiras nem tatuagens. O CAF avulso
  edita só identidade e aparência: atributos, divisão, overall e cartel só existem na
  carreira.
- **Controles.** DualSense, Xbox, teclado, teclado com mouse e celular. No código e nos
  textos o prompt usa os símbolos do DualSense, desenhados por `PadGlyphs`.
- **Modelo 3D novo sai do MCP do Tripo**, nunca de primitivas montadas em código. Gente
  sai da base humana (`HumanAppearance`), nunca do Tripo. A torcida é a do original.
- **Português do tatame**: CHÃO (não solo), DESVANTAGEM, ACADEMIA, e nomes curtos. Todo
  texto novo existe em inglês e em `pt_BR.po`.
- **Alvo:** Mac M4 a 1080p e 60 FPS com gráficos completos; Windows com chip integrado
  roda no nível BAIXO.
- **Qualidade acima de tamanho.** Teste passando não é jogabilidade validada.
- **Publicar só a pedido**, num lote: um commit, um push e uma release no fim.
- **Responder só ao que foi pedido.** Sem planos nem próximos passos não pedidos;
  pergunte só quando a decisão é do operador e bloqueia o trabalho.

## Como trabalhar

1. Ache a entrada real do recurso, os testes e os geradores dos assets. Se o
   comportamento vem do original, consulte o recorte em `analysis/`.
2. Altere pela fonte: código, cena ou gerador versionado. Cena gerada se refaz pelo
   gerador, não à mão.
3. Rode a suíte afetada e a medição do subsistema. Em tela, confira o foco pelo
   controle e os dois idiomas.
4. Diga o que foi conferido por teste, por medição ou por imagem, e o que só o operador
   pode validar jogando.

- Separe observação, inferência e lacuna. Pseudocódigo não é o código original, e
  análise estática não prova execução. Regra vinda do original leva endereço, recorte e
  ID de evidência.
- Número escolhido por nós é marcado como calibração no script.
- Ferramenta `.gd` mora em `godot/tools/` e roda com `godot --headless --path godot -s
  tools/<x>.gd`; as de Python, Rust e shell moram em `tools/`, na raiz.
- Ferramenta nova, leitor de formato e análise pesada são em Rust desde o rascunho;
  Python só para o que já existe.

### Ver sem incomodar o operador

- **Telas e HUD:** captura offscreen no Linux, sem abrir janela no Windows dele, com um
  script no scratchpad que monta a tela e salva `root.get_texture().get_image()`:
  `xvfb-run -a -s "-screen 0 1920x1080x24" godot --path godot --rendering-driver opengl3 --resolution 1920x1080 -s <script>.gd`.
  `godot/tools/capture_ui_audit.gd` monta os estados prontos.
- **Revisão no Impeccable:** `OPEN_MAT_IMPECCABLE=/caminho/impeccable
  tools/ui_bridge/audit <pasta vazia>`. HTML editado volta com `cargo run
  --manifest-path tools/ui_bridge/Cargo.toml -- to-godot tela.html
  godot/ui/nova.tscn res://ui/nova.gd`. `_draw()` e o 3D só se veem na captura.
- **Luz e aparência 3D** só no Windows, e pergunte antes. `VkResult -2` é Windows sem
  memória porque o WSL segura cache: peça `wsl --shutdown` ou `drop_caches`.
- Mudança de aparência vai com as fotos em `/mnt/c/Users/rodrigosimon/Downloads`.

### Ferramentas

- **Godot 4.7.2** (`godot/ENGINE_VERSION`), Forward+, física Jolt. Editar:
  `godot --path godot --editor`. Rodar: `godot --path godot`. Cena inicial:
  `res://arena/title_presentation.tscn`.
- **Blender só headless:** `~/tools/blender/blender --background --python <script>`
  (4.2.23 LTS). O script fica em `tools/blender/`. O MCP do Blender serve para
  inspecionar numa sessão gráfica já autorizada.
- **MCP do Godot:** inspeção de cena, projeto e UID. O que abre janela pede autorização.
- **Tripo:** uma chave de idempotência por intenção, e a fonte em `inputs/`. O GLB dele
  usa `EXT_meshopt_compression`, que nem o Blender nem o Godot leem: exporte FBX com
  texturas embutidas e converta com `tools/blender/tripo_prop_glb.py`.
- **Addons** (`godot/addons/`): Debug Drawer (formas em cena de diagnóstico, fora do
  build), RunSheet e Camera Composition Tools (editor), `raw_files` (arquivos lidos como
  bytes no export). Avalie um addon novo numa cópia isolada, com licença e versão.
- **Armadilhas do Godot 4.7.2:** constante `Array[PackedInt32Array]` devolve lixo ao ser
  lida (`ContactPairs.GROUP_PARTS`); `class_name` novo só entra no cache depois de um
  import, que `./tools/godot_test` faz.

### Skills

As do projeto ficam em `.claude/skills/` e `.agents/skills/` (mesmas pastas, por link):
`roster-athlete` (atletas, fotos e encaixe), `career-events` (eventos e calendário),
`kit-adaptation` (arte de rash guard ou short até a STORE), `hold-captures` (fotos e
atravessamentos de uma posição) e as `godot-*` por subsistema. As do Blender ficam no
diretório do usuário; `blender-godot-export` é a que exporta GLB, e `godot-export` gera
builds. Os padrões deste guia valem sobre os exemplos delas.

## Organização

| Pasta | Conteúdo |
| --- | --- |
| `godot/` | O jogo: `arena/` (luta, apresentação e telas do CAF), `grappling/` (regras puras), `career/`, `humans/`, `account/`, `updates/`, `tools/` (medições e geradores headless), `tests/`, `assets/` (gerado; muito é carregado por nome montado). |
| `tools/` | Exportadores, leitores de formato, build e setup. |
| `tests/` | Testes Python das ferramentas. |
| `inputs/` | Fontes de arte: kits, roupas, modelos do Tripo, Mixamo, capa. |
| `analysis/` | Evidências do original. Preservar. |
| `site/` | A página do projeto. |
| `extracted/`, `UFC Undisputed 3 (…)/` | Dados e ISO do original, fora do git. Não modificar. |
| `web/`, `processor/` | Clones dos serviços do Face Scan, fora do git (`tools/services.sh`). |

O remoto `rodrigobsimon2/open-mat` é **público**. Nada do rosto do operador, de segredo
nem de e-mail pessoal entra num commit; os commits usam o endereço noreply do GitHub.
Material novo de terceiros entra na tabela do `NOTICE.md`.

## Código

- Uma responsabilidade por módulo, funções de 4 a 20 linhas, arquivos abaixo de 500.
- Tipos explícitos em parâmetros, retornos e variáveis. Nomes específicos e fáceis de
  achar com `rg`; evite `data`, `handler` e `Manager`.
- Retorno antecipado, até dois níveis de aninhamento. Extraia o que se repete.
- Erro diz o valor inválido e o formato esperado.
- Dependência entra por construtor ou parâmetro; em cena, o pai inicializa.
- GDScript com tabulação e `gdformat`; Python com Black; web com Prettier.
- O comentário guarda intenção e proveniência: endereço, recorte, pedido do operador com
  data. Função pública documenta intenção e um exemplo.
- Tela nova usa `UiTokens`, `UiKit`, `PadGlyphs` e `LocalText`, sem cor, fonte ou
  tamanho literal.

## Testes e commits

- `./tools/test` roda Python, Rust e as suítes do Godot que a mudança alcança desde
  `origin/main` (`tools/test_select`, até dois saltos de citação). `--all` roda todas,
  `--python-only` pula o Godot, `TEST_JOBS=1` roda uma por vez. Uma suíte:
  `./tools/godot_test run_<nome>_tests`.
- `project.godot`, o runner, arquivo removido e asset que ninguém cita rodam tudo.
- Função nova tem teste; correção exige regressão. I/O externo usa fakes nomeados. Suíte
  nova entra na lista de `tools/test`.
- Commits em `main` como `godot: …` ou `analysis: …`, com mudança, evidência, testes e
  limitações. Artefato volumoso fica fora do git.
