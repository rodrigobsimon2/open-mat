# Valências e esforço no grappling

Os modelos `godot/grappling/grappling_attributes.gd` e
`godot/grappling/grappling_effort.gd` usam a estrutura recuperada de estamina
e escores, com pesos explícitos de adaptação para no-gi. Os perfis padrão
são neutros, com todas as notas em 50. A arena usa recursos de demonstração
distintos em `godot/grappling/profiles/`, editáveis no inspector; nenhum deles
representa as notas oficiais do lutador cujo modelo visual foi extraído.

## Observações estáticas reutilizadas

- `analysis/motion_assets/sub_math_probe/functions/functions/0x82cf3ff8.c`,
  Evidence `ev_b626d3fc09057a391fa91ae15ef7a6baa58c175a99f81b9d5eb197db922e927c`:
  dois escores de finalização recebem contribuições multiplicadas por
  `lutador+0xf20 / lutador+0xf1c`. O código consulta
  `0x82eddc80(..., 4, 0x1c, ..., papel, lutador, ...)` e depois `papel+2`,
  além de parâmetros por IDs `0x277..0x2b0`, nível em `+0xdc4`, fadiga,
  classe de técnica e outros fatores. **O recorte não estabelece que
  os campos se chamem força, QI, ataque ou defesa de finalizações.**
- `analysis/motion_assets/stand_clinch_stamina_probe/functions/functions/0x82c79db8.c`,
  Evidence `ev_0ca95446642151bdd17177530962c507f7be979af9b8f0b0042ae3974c95a56f`:
  `+0xf20` é a reserva atual, limitada pelo teto `+0xf1c`. O esforço que
  realmente consumiu reserva pode diminuir o teto com fator dependente da
  razão de estamina e de parâmetros adicionais. Fadiga temporária é
  suprimida quando `wdms+2 == 0xe` (`SUBMIT_LINEAR`).
- `0x82c7b748.c`, da mesma Evidence: o teto sofre ajustes separados,
  limitado por um piso obtido via `0x82ede500` e por um máximo; a reserva
  atual é reduzida ao teto quando necessário. Não se deve interpretar
  essa função como recuperação simples da reserva curta.
- Os consumidores `0x82dc7138.c` e `0x82db7ef0.c` conectam custos às
  técnicas de chão/clinch. O catálogo já fornece razões de erosão
  `max_stamina_drain_ground` e `max_stamina_drain_clinch` por técnica.

Essas conclusões vêm de pseudocódigo Ghidra 12.1.3 produzido pelo REA,
com as limitações registradas nos arquivos de Evidence. Não houve execução
do jogo nem nova sessão Ghidra durante esta subtarefa.

## Escolhas de adaptação

Todas as notas ficam em `[0, 100]`. Os setters limitam valores fora da faixa;
NaN e infinito viram 50 para não contaminar a simulação. Os nomes são
campos do protótipo, sem fingir um mapeamento para IDs originais.

| Campo | Uso no protótipo |
| --- | --- |
| `strength` | Controle físico, contribuição menor nas finalizações e eficiência defensiva |
| `fight_iq` | Leitura técnica e eficiência de gasto |
| `submission_offense` | Técnica de ataque de finalizações |
| `submission_defense` | Técnica de defesa de finalizações |
| `grappling_offense` | Passagem, quedas e avanço de posição |
| `grappling_defense` | Retenção, enquadramentos e resistência posicional |
| `cardio` | Capacidade, recuperação e eficiência de esforço |

Escores retornados em `[0, 1]`:

- Ataque de finalização = `(0,65 × técnica + 0,20 × QI + 0,15 × força) / 100`,
  multiplicado pela fração atual/teto de estamina.
- Defesa de finalização = `(0,65 × técnica + 0,25 × QI + 0,10 × força) / 100`,
  multiplicado pela mesma fração do defensor.
- Ataque e defesa posicionais = `(0,60 × técnica correspondente + 0,25 × força
  + 0,15 × QI) / 100`.

Pesos, escala e identidade desses campos são escolhas de balanceamento;
somente o vínculo dos escores de finalização com a fração de estamina
está corroborado pelo recorte estático acima.

Na arena, a janela de bloqueio abre no quadro 4. Seu último quadro é
`18 + 40 × (defesa efetiva − ataque efetivo)`, arredondado e limitado a
7..32. Cada escore posicional é multiplicado pela fração de estamina do
respectivo lutador. Com ambos descansados, ataque 70 contra defesa 50
fecha a janela no quadro 10. Na situação inversa, ela fecha no quadro 26.
A IA também multiplica a chance de bloqueio por `2^((defesa − ataque)/40)`
com as notas posicionais em 0..100, limita o resultado a 100% e aplica a fadiga.

Estamina e esforço:

- Capacidade inicial = `80 + cardio × 0,4`: 80..120 pontos, 100 no perfil neutro.
- Divisor de esforço contínuo = `0,75 + cardio × 0,005`.
- Custo de transição = custo-base × interpolação `1,6..0,4`, por eficiência
  `30% cardio + 20% QI + 50% ataque de grappling`.
- Custo de defesa = custo-base × interpolação `1,6..0,4`, por eficiência
  `30% cardio + 50% defesa de grappling + 20% força`.
- Recuperação em descanso = `4 + cardio × 0,08` pontos/s; durante esforço
  ativo a taxa é zero. Isso evita regeneração gratuita cancelar o gasto.
- Esforço de finalização = 1,8 pontos/s para atacante e 1,4 para defensor,
  multiplicados pela interpolação `1,6..0,4` segundo o escore técnico do
  papel (avaliado com estamina cheia) e divididos pelo fator de resistência.
- Erosão do teto = razão-base da técnica × interpolação `1,25..0,75` por cardio.

Exemplo de integração:

```gdscript
var attributes: GrapplingAttributes = GrapplingAttributes.new()
attributes.submission_offense = 80.0
attributes.cardio = 70.0
var pool: StaminaPool = StaminaPool.new(attributes.stamina_capacity())
pool.apply_drain(
    GrapplingEffort.transition_cost(attributes, 5.0),
    GrapplingEffort.max_stamina_drain_ratio(attributes, 0.008)
)
var attack_score: float = attributes.submission_attack_score(pool.ratio())
```

O minigame e a arena devem injetar as notas dos dois lutadores, em vez de
ler os perfis visuais ou deduzir força do modelo 3D. Os custos/recuperação
não incluem dano por golpes porque o escopo atual é grappling sem kimono.

## Validação

`godot --headless --path godot -s tests/run_attribute_tests.gd` executa
verificações de normalização de todas as notas, finitude, pontuação por
ataque/defesa, efeito da estamina, capacidade e resistência, custos,
recuperação bloqueada durante esforço e integração com os dois níveis
de `StaminaPool`. Nenhuma verificação implica aprovação visual humana.

## Notas por área e etiquetas (01/12/2026)

Os 7 campos agregados continuam valendo para o que não tem etiqueta.
Cada golpe da arena, porém, tem uma etiqueta (`RouteTags`), e a disputa usa:

- `attack_score(tag)` / `defense_score(tag)`: a nota da área do golpe
  misturada com força, Fight IQ e explosão (`TAG_WEIGHTS` /
  `DEFENSE_WEIGHTS`);
- **traits** (`FighterTraits`, em pontos de nota);
- **peso da posição** (`RouteTags.position_edge`: escapar das costas −15, da
  montada −12, passar a guarda fechada −6).

Custos: `transition_cost(attrs, base, tag, oponente)` e
`defense_cost(attrs, base, tag)` usam a nota da área. Os golpes dinâmicos
custam até 12% mais com cardio baixo. Sem perfil CAF (perfis de demonstração,
testes) as áreas caem nas médias antigas, então nada muda para eles. Tabela
completa em [traits.md](traits.md).
