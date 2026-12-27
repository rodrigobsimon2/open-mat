# Open Mat — sistema visual

Direção **Mesa de arbitragem** (operador, 07/12/2026): a mesa do juiz do HUD
de luta levada a todas as telas fora da luta. Fonte única no código:
`godot/arena/ui_tokens.gd` (`UiTokens`) e as peças em `godot/arena/ui_kit.gd`
(`UiKit`). `CareerFifa` e `CareerStyle` são adaptadores antigos que só
apontam para os tokens; código novo usa `UiTokens`/`UiKit` direto.

## Cor

| Papel | Token | Valor | Uso |
| --- | --- | --- | --- |
| Mesa | `PAPER` | `#0f191f` | fundo de tela |
| Painel | `PAPER_2` | `#16232a` | painéis, cabeçalho |
| Painel elevado | `PAPER_3` | `#1f2f37` | linhas, células, botões em repouso |
| Filete | `RULE` | `#31434b` | borda de 1 px, separador de linhas |
| Tinta | `INK` | `#eef2ef` | texto principal (15,8:1) |
| Tinta 2 | `INK_2` | `#c2d2d3` | texto secundário (11,4:1) |
| Apagado | `MUTED` | `#8ea3aa` | legendas (6,8:1) |
| Súmula | `ACCENT` | `#f1e7cd` | foco do direcional, seleção, ação principal |
| Tinta da súmula | `ACCENT_INK` | `#1a292e` | texto sobre `ACCENT` (12,2:1) |
| Cantos | `CORNER_RED`, `CORNER_BLUE` | `#ff766d`, `#7ccaef` | só os dois lutadores |
| Estado | `SUCCESS`, `WARNING`, `ERROR` | `#8bd170`, `#f0b45a`, `#ff766d` | ganho, custo, falta |

- Vermelho e azul são dos cantos; nunca enfeite nem categoria.
- O creme marca **uma** coisa por vez: o item sob o direcional ou a ação
  principal da tela.
- Foto ou arte de fundo sempre sob o véu da mesa (`UiKit.scrim`,
  `CareerFifa.backdrop`); o texto nunca fica direto sobre a foto nem sobre as letras
  da capa. MEU LUTADOR usa a mesa lisa, sem imagem.

## Tipo

- Barlow Condensed 700 para títulos de tela e números de placar;
  Inter 500–700 para rótulos e corpo (`assets/career/fonts`, SIL OFL).
- Números que mudam no lugar ou se alinham em coluna usam numerais tabulares
  (`UiTokens.figure_font`).
- Escala para TV a 1080p: 18 legenda, 22 corpo, 26 destaque, 32 título,
  40 seção, 56 tela, 80 herói.
- **Caixa alta** (operador, 07/12/2026, revogando a caixa de frase do
  redesenho): rótulos, botões, abas, títulos, prompts e nomes em MAIÚSCULAS
  por `LocalText.label` (também dentro de `UiTokens.text/head` e `UiKit`).
  Só a prosa (frase com ponto ou mais de 60 letras, e todo texto que quebra
  linha) mantém a caixa em que foi escrita.
- Ponto médio não junta metadados: vira vírgula (`LocalText.undot`).

## Forma e espaço

- Cantos retos em tudo (`UiTokens.box`); painel = preenchimento + filete de
  1 px. Nada de cartão dentro de cartão.
- Listas são linhas tipográficas separadas por filete (`UiKit.menu_list`),
  não caixas por item.
- Espaçamento em 8 pt (`SPACE_*`); margem segura 64 × 40.
- Foco: placa creme com borda de 4 px, instantânea; sem brilho nem escala.

## Movimento

Só estado: opacidade e posição em até 0,22 s; nada decorativo. Com
**Reduzir movimento** (Options) tudo troca na hora (`UiTokens.reduce_motion`).

## Ícones

`tools/build_career_icons.py` → `godot/assets/career/icons/*.svg`: placa
quadrada `PAPER_3` com filete `RULE`, desenho em `INK` com traço 6/96 e a cor
da categoria só num filete curto embaixo. Medalhas, troféu e cinturão mantêm
as cores do objeto. Logo escuro fica numa placa branca (`UiTokens.LOGO_PLATE`).

## Prompts

Só glifos desenhados (`PadGlyphs`), escritos no código com os símbolos do
DualSense e trocados pelo conjunto do aparelho em uso. Rodapé sem placa
(`UiKit.prompt_bar`), rótulo em caixa alta depois do glifo.

## Aviso (toast)

`UpdateToast` no rodapé do menu principal, centralizado acima dos comandos:
painel `PAPER_2` com filete, título, versão à direita e uma linha (o quanto
baixou ou o botão □). Barra de progresso de 4 px em `INK` na borda de baixo.
Entra subindo 16 px em 0,22 s, não pega o foco e fica até a ação.

## Conferir

- Captura offscreen dos estados: `godot/tools/capture_ui_audit.gd` (grupos
  `title`, `caf`, `career`, `arena`, `practice`).
- Revisão no Impeccable: `tools/ui_bridge/audit` (comando no `AGENTS.md`).
