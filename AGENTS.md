# Open Mat — Repository Guidelines

**Open Mat** é o nome do projeto desde 27/11/2026 (antes `bjj-decomp`).

## Objetivo e escopo
Projeto pessoal, educacional e não comercial para estudar jiu-jitsu sem kimono e desenvolver mecânicas de grappling em Godot. Use REA para engenharia reversa dos alvos definidos pelo operador; utilize Ghidra como provedor de análise pelo REA. A validação visual pertence ao operador humano.

## Estado e organização
O repositório contém ferramentas Python, evidências de engenharia reversa, entradas locais e um protótipo Godot. Leia primeiro o checkpoint mais recente em `docs/proxima_sessao.md`; as seções antigas registram estados históricos. A versão atual do motor está fixada em `godot/ENGINE_VERSION`. Preserve entradas e evidências existentes. Organização:
- `docs/`: descobertas, decisões e validações.
- `analysis/`: inventários, evidências e mapeamentos.
- `tools/`: ferramentas reproduzíveis.
- `godot/`: cenas, scripts e recursos do protótipo.
- `tests/`: testes de ferramentas e mecânicas.

## Engenharia reversa e ferramentas
Use uma instalação principal de REA e Ghidra, configurada separadamente do projeto. Confira versões e compatibilidade antes de analisar. Registre identidade do alvo, hashes, endereços, ferramentas e IDs de evidência. Reutilize resultados existentes e investigue questões específicas.

Separe observações, inferências e lacunas. Análise estática não demonstra execução; pseudocódigo não é o código-fonte original. Documente limitações e configurações experimentais. Trabalhe incrementalmente em entradas, estados, transições, temporização, restrições físicas, animações, VFX e SFX.

## Desenvolvimento em Godot
O jogo é exclusivo para controle. Não adicione atalhos ou alternativas de teclado; o minigame de finalizações usa apenas RS. HUD e instruções devem mostrar somente comandos do controle. Testes podem injetar teclado para verificar que ele é ignorado.

Consulte a documentação oficial da versão utilizada:
- [Boas práticas](https://docs.godotengine.org/en/stable/tutorials/best_practices/index.html).
- [Organização de cenas](https://docs.godotengine.org/en/stable/tutorials/best_practices/scene_organization.html).
- [Estilo GDScript](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/gdscript_styleguide.html).
- [Tipagem estática](https://docs.godotengine.org/en/stable/tutorials/scripting/gdscript/static_typing.html).

Fixe a versão do motor ao criar o projeto. Depois, use `godot --path godot --editor` para editar e `godot --path godot` para executar. Separe regras, apresentação e ferramentas; agrupe recursos relacionados por funcionalidade.

## Coding guide
- Uma tarefa por função e uma responsabilidade por módulo. Funções de 4–20 linhas, sem preenchimento artificial; arquivos abaixo de 500 linhas.
- Nomes específicos; evite `data`, `handler` e `Manager`. Prefira nomes fáceis de localizar com `rg` e poucas ocorrências quando viável.
- Tipos explícitos em parâmetros, retornos e variáveis; evite `any`, `Dict` e funções sem tipos. Prefira modelos tipados a estruturas genéricas.
- Extraia lógica compartilhada. Prefira retornos antecipados e até dois níveis de aninhamento.
- Erros devem informar o valor inválido e o formato esperado.
- Injete dependências por construtor/parâmetro; em cenas, inicialize pelo pai. Encapsule bibliotecas externas em interfaces do projeto.
- GDScript: tabulação, `snake_case` para arquivos/funções e `PascalCase` para classes. Use formatadores: `gdformat`, Black ou Prettier conforme a linguagem; fixe suas versões.
- Preserve comentários de intenção e proveniência ao refatorar. Explique o porquê; documente funções públicas com intenção e exemplo. Cite issues, commits ou evidências quando relevantes.
- Logs técnicos em JSON estruturado; texto simples para saída CLI destinada ao usuário.

## Skills do projeto
Procedimentos repetíveis ficam como skills em `.claude/skills/<nome>/SKILL.md`, também visíveis em `.agents/skills/<nome>/` (link para a mesma pasta, padrão aberto de skills lido por Codex e outros agentes) e como doc em `docs/skill_<nome>.md`. Qualquer agente deve ler a skill antes da tarefa que ela cobre e seguir seus passos e armadilhas. Após editar uma skill, regenere a doc com `python3 -m tools.export_skill <nome>` (há teste de sincronia); `--out DIR` gera o pacote `<nome>.skill` (zip) para importar em outro lugar.
- `kit-adaptation`: adaptar a arte de uma rash guard ou de um short (foto do produto -> gerador -> textura) e vendê-la na STORE da carreira.

## Testes e contribuições
Cada função nova deve ter teste; correções exigem regressão. Testes devem ser rápidos, independentes, repetíveis, autoverificáveis e escritos com a implementação. Simule I/O externo com classes fake nomeadas. Disponibilize um comando único, como `./tools/test`, quando a suíte for criada.

Teste estados e transições, entradas, temporização e estabilidade física. Prepare cenas e referências para validação visual humana; registre aprovação ou ajustes pendentes.

O repositório git foi criado em 27/11/2026, em `main`. Prefira commits como `analysis: mapear transições` ou `godot: implementar controle`. Descreva alterações, evidências, testes e limitações nas contribuições. Mantenha artefatos volumosos fora dos commits.
