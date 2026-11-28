class_name GrapplingEffort
extends RefCounted
## Explicit prototype balance around the recovered two-tier stamina structure.
## Formula weights/rates are configurable design choices; see atributos_grappling.md.


static func transition_cost(attributes: GrapplingAttributes, base_cost: float = 5.0) -> float:
	## Scale a technique's positive cost by conditioning and technical efficiency.
	var efficiency: float = (
		(
			attributes.cardio * 0.55
			+ attributes.fight_iq * 0.30
			+ attributes.grappling_offense * 0.15
		)
		* 0.01
	)
	return _positive_amount(base_cost) * lerpf(1.25, 0.75, efficiency)


static func defense_cost(attributes: GrapplingAttributes, base_cost: float = 4.0) -> float:
	## Apply conditioning, framing strength and defense technique to defensive effort.
	var efficiency: float = (
		(
			attributes.cardio * 0.50
			+ attributes.grappling_defense * 0.30
			+ attributes.strength * 0.20
		)
		* 0.01
	)
	return _positive_amount(base_cost) * lerpf(1.25, 0.75, efficiency)


## Share of the resting recovery kept while in contact (clinch or ground) but
## not moving: holding a position is still work (prototype, 27/11/2026).
const CONTACT_RECOVERY_SHARE: float = 0.3


static func regeneration_rate(
	attributes: GrapplingAttributes, engaged: bool = false, contact: bool = false
) -> float:
	## Recover 4..12 points/s standing apart, 30% of that in contact; active
	## grappling (transitions, holds) recovers none.
	if engaged:
		return 0.0
	var rate: float = 4.0 + attributes.cardio * 0.08
	return rate * CONTACT_RECOVERY_SHARE if contact else rate


static func submission_drain_rate(attributes: GrapplingAttributes, attacking: bool) -> float:
	## Continuous effort points/s; e.g. neutral attacker spends 1.8 per second.
	var base_rate: float = 1.8 if attacking else 1.4
	return base_rate / attributes.endurance_factor()


static func max_stamina_drain_ratio(
	attributes: GrapplingAttributes, base_ratio: float = StaminaErosion.DEFAULT_RATIO
) -> float:
	## Reduce ceiling erosion with cardio; pass the result to StaminaPool.apply_drain.
	var conditioning: float = attributes.cardio * 0.01
	return clampf(_positive_amount(base_ratio), 0.0, 1.0) * lerpf(1.25, 0.75, conditioning)


static func _positive_amount(value: float) -> float:
	if not is_finite(value):
		return 0.0
	return maxf(value, 0.0)
