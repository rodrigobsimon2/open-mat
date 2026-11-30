# Roster de atletas reais (modo carreira)

Pedido do operador (30/11/2026): estruturar os 66 atletas masculinos de
No-Gi do [plano](roster/plano_de_roster.md) e do
[roster oficial](roster/roster_atletas.md), com as categorias, de forma
que os modelos 3D entrem "plug and play" quando existirem.

## Camadas

| Camada | Arquivo | Quem edita |
| --- | --- | --- |
| Fatos (nome, apelido, país, equipe, estilo, técnicas, background, ordem no ranking) | `docs/roster/roster_atletas.md` | operador (fonte da verdade) |
| Dados do jogo | `godot/data/roster/athletes.json`, gerado por `python3 tools/build_roster.py` | gerador + operador (campos de design) |
| Código | `godot/career/roster/`: `RosterAthlete`, `AthleteRoster`, `AthleteAssets` | — |
| Arquivos de cada atleta (modelo e, opcional, card) | `godot/assets/athletes/<id>/` | operador / artista |

Regerar depois de editar o markdown: `python3 tools/build_roster.py`. O teste
`tests/test_build_roster.py` falha se o JSON commitado não estiver em dia.

## Categorias

As 7 divisões masculinas do Nogipedia, com os limites do jogo (mesmos nomes
de `CafProfile.WEIGHT_CLASSES`). Cada divisão diz quais classes do Create a
Fighter ela cobre, para o lutador criado de qualquer peso encontrar a sua.

| id | Nogipedia | Limite | Classes do CAF | IBJJF No-Gi | Altura padrão | Atletas |
| --- | --- | --- | --- | --- | --- | --- |
| `bantamweight` | Men's Bantamweight | 135 lbs | Bantam | Light Feather | 168 cm | 6 |
| `featherweight` | Men's Featherweight | 145 lbs | Feather | Feather | 171 cm | 10 |
| `lightweight` | Men's Lightweight | 155 lbs | Light | Light | 175 cm | 10 |
| `welterweight` | Men's Welterweight | 170 lbs | Welter | Middle | 178 cm | 10 |
| `middleweight` | Men's Middleweight | 185 lbs | Middle | Medium Heavy | 181 cm | 10 |
| `light_heavyweight` | Men's Light Heavyweight | 205 lbs | Light Heavy | Super Heavy | 185 cm | 10 |
| `heavyweight` | Men's Heavyweight | 265 lbs | Cruiser, Heavy, Super Heavy | Ultra Heavy | 189 cm | 10 |

A ordem dentro da divisão é a do Nogipedia (`division_rank`); `nogipedia_rank`
guarda a posição original (Lightweight vai de #3 a #12, pela regra de não
repetir atleta). Limites, altura padrão e a divisão IBJJF são escolhas de
design, editáveis no `DIVISIONS` do gerador.

## Ficha de um atleta (`athletes.json`)

```json
{
 "id": "gordon_ryan", "name": "Gordon Ryan", "nickname": "The King",
 "country": "us", "nationalities": ["us"],
 "team": "New Wave / Kingsway Jiu-Jitsu", "team_short": "New Wave", "gym_id": "new_wave",
 "styles": ["Positional Controller", "Submission Hunter"],
 "signature": ["Body Lock Pass", "Montada", "Mata-Leão", "Inside Heel Hook", "Armbar"],
 "background": "...",
 "division": "heavyweight", "division_rank": 1, "nogipedia_rank": 1,
 "overall": 93, "archetype": "pressure_passer",
 "height_cm": null, "weight_lbs": null, "appearance": null, "ratings": {}
}
```

- **Fatos** vêm do markdown e são sobrescritos a cada geração.
- **Derivados:** `id` (nome sem acento), país em ISO 3166 (`gb-eng`/`gb-sct`
  para Inglaterra/Escócia, que têm bandeira própria), `gym_id` quando a equipe é uma academia da carreira
  (`CareerCatalog.GYMS`; 38 dos 66), `archetype` do Create a Fighter lido do
  estilo (estilos genéricos como Submission Hunter, Back Taker e Scrambler
  passam a vez ao seguinte; sem nenhum, decide a primeira técnica assinatura).
- **Design** (o gerador preserva o que estiver escrito no JSON):
  `overall` (padrão: #1 da divisão 93, −2 por posição), `archetype`,
  `height_cm`/`weight_lbs` (`null` = padrão da divisão), `appearance`
  (`{"face", "skin_shade", "hair_style"}` do corpo genérico; `null` = escolha
  estável a partir do id) e `ratings` (sobrescreve notas do CAF, ex.
  `{"submission_offense": 97}`).

`RosterAthlete.to_profile()` transforma a ficha num `CafProfile` (nome,
bandeira, peso, altura, estilo, corpo genérico e as 13 notas deslocadas para
o overall pedido; o que bate no teto de 99 é redistribuído). É o que a arena
usa para atributos e físico.

## Modelos 3D plug and play

Para cada atleta, soltar os arquivos em `godot/assets/athletes/<id>/`
(o id está no JSON). Nada mais muda: `AthleteAssets` olha a pasta.

| Arquivo | Uso |
| --- | --- |
| `model.glb` | Corpo do atleta. Sem ele, o atleta luta com um corpo genérico do CAF |
| `model.json` | Opcional: relatório no formato do `CafCharacter` (`skin`, `hair`, `hair_color`...) e `"keep_materials": false` para pintar o modelo como um lutador CAF |
| `card.png` / `.jpg` / `.webp` | Opcional: card de corpo inteiro (dia de luta, carregamento). Retratos ficaram de fora (operador: "detalhe demais") |

**Contrato do `model.glb`** (o mesmo dos lutadores genéricos, que já
funcionam assim):
- meshes com skin no esqueleto do lutador, com os **mesmos nomes de osso**
  (`Bip Pelvis`, `Bip Spine`, `Bip L Thigh`, `Bip R Hand`...). O template é
  `godot/assets/caf/characters/face_00.glb`: abrir no Blender, trocar a malha
  mantendo a armature e exportar glTF binário;
- modelado na **pose de repouso do template**, em metros, Y para cima, de
  frente para o mesmo lado: o `CafCharacter` religa cada mesh ao esqueleto
  animado usando a pose de repouso do rig;
- os materiais do próprio glb são mantidos (`keep_materials`);
- osso com nome desconhecido acompanha a cabeça; antes de colocar um modelo,
  rodar `AthleteAssets.validate_model("res://.../model.glb")`, que lista os
  ossos desconhecidos e os ossos principais sem nenhum vértice
  (`CORE_BONES`: pelve, coluna, pescoço, cabeça, clavículas, braços, mãos,
  coxas, panturrilhas, pés).

Na arena, `GrapplingArena.red_athlete_id = "<id>"` coloca o atleta no canto
vermelho: modelo próprio se existir, senão o corpo genérico com a altura e o
físico dele; nome, bandeira e notas vêm do roster.

## O que ainda não está ligado

- A carreira ainda sorteia nomes fictícios nas chaves e no ranking IBJJF
  (`CareerTournament`, `IbjjfRanking`). O próximo passo natural é usar
  `AthleteRoster.in_division(AthleteRoster.division_for_profile(perfil))`
  nos Grand Slams, no Mundial e nas Fight Nights do UFC BJJ, deixando os
  fictícios para os Opens locais e para completar chaves maiores que a
  divisão (Bantamweight tem 6).
- Bandeiras: o pacote `flag-icons` 7.6.0 inteiro (271, MIT, 4:3) está em
  `assets/hud/broadcast/flags`; todas as nacionalidades do roster têm a sua.
- Ainda não existe preset de exportação; quando existir, incluir
  `data/roster/*.json` no filtro de arquivos não-recurso.
- Nenhum atleta tem modelo ainda (`AthleteAssets.status(id)`).
