class_name WeightEdge
extends RefCounted
## What a weight difference does in a bout (operator, 13/12/2026: "sistema de peso
## absoluto e como é o impacto do embate entre pesos"). Divisions keep the weights
## close; the ABSOLUTE bracket (open weight, as the IBJJF Absolute and the ADCC
## Absolute) puts any weight against any other. Inference, not read from the original:
## the heavier fighter has pressure, grips, takedown defence and top control, and
## tires sooner; the lighter one has speed and cardio, a more mobile guard and the
## sweeps. The edge is the log of the weight ratio, so 20 kg on a 70 kg man means
## far more than on a 110 kg one, and it saturates when one weighs 41% more.
## Example: WeightEdge.edge(100.0, 70.0) -> 1.0 (the first is much heavier)

## One edge unit is a 41% heavier fighter (log2 1.41 = 0.5).
const SATURATION_LOG2: float = 0.5
## Rating points at full edge: positive for the heavier fighter, negative for the lighter.
const SHIFTS: Dictionary = {
	"strength": 12.0,
	"clinch_offense": 4.0,
	"clinch_defense": 5.0,
	"takedown_defense": 6.0,
	"top_offense": 6.0,
	"top_defense": 4.0,
	"bottom_defense": 3.0,
	"bottom_offense": -4.0,
	"explosion": -8.0,
	"cardio": -8.0,
}
## Extra stamina the heavier fighter spends at full edge (share of the pool).
const STAMINA_COST: float = 0.10


static func edge(own_kg: float, other_kg: float) -> float:
	## -1..1: positive when `own_kg` is the heavier. Unknown weights (0) give no edge.
	if own_kg <= 0.0 or other_kg <= 0.0:
		return 0.0
	return clampf(log(own_kg / other_kg) / log(2.0) / SATURATION_LOG2, -1.0, 1.0)


static func apply(attributes: GrapplingAttributes, own_kg: float, other_kg: float) -> float:
	## Moves the ratings of `attributes` by the edge and returns it. The shift is
	## applied once per bout, on attributes built for that bout.
	var amount: float = edge(own_kg, other_kg)
	if is_zero_approx(amount):
		return 0.0
	for key: String in SHIFTS:
		_shift(attributes, key, float(SHIFTS[key]) * amount)
	return amount


static func stamina_scale(own_kg: float, other_kg: float) -> float:
	## Multiplier of the stamina this fighter spends: the heavier pays more, the
	## lighter less. Example: stamina_scale(100.0, 70.0) -> 1.1
	return 1.0 + STAMINA_COST * edge(own_kg, other_kg)


static func _shift(attributes: GrapplingAttributes, key: String, points: float) -> void:
	if attributes.ratings.has(key):
		attributes.ratings[key] = clampf(float(attributes.ratings[key]) + points, 1.0, float(CafArchetype.RATING_MAX))
	match key:
		"strength":
			attributes.strength += points
		"cardio":
			attributes.cardio += points
