class_name GrapplingEffort
extends RefCounted
## Explicit prototype balance around the recovered two-tier stamina structure.
## Formula weights/rates are configurable design choices; see atributos_grappling.md.
## Since 01/12/2026 the efficiency uses the rating of the exchange's area
## (RouteTags / GrapplingAttributes.TAG_AREAS) and traits scale the costs
## (FighterTraits). Explosive scrambles (RouteTags.DYNAMIC) cost up to 12% more
## for a low-cardio fighter and 4% less for a high-cardio one.

const DYNAMIC_COST_LOW_CARDIO: float = 1.12
const DYNAMIC_COST_HIGH_CARDIO: float = 0.96


static func transition_cost(
	attributes: GrapplingAttributes,
	base_cost: float = 5.0,
	tag: String = "",
	opponent: GrapplingAttributes = null
) -> float:
	## Scale a technique's positive cost by conditioning and technical efficiency.
	var area: String = str(GrapplingAttributes.TAG_AREAS.get(tag, ["grappling_offense"])[0])
	var efficiency: float = (
		(attributes.cardio * 0.30 + attributes.fight_iq * 0.20 + attributes.rating(area) * 0.50)
		* 0.01
	)
	var cost: float = _positive_amount(base_cost) * lerpf(1.6, 0.4, efficiency)
	if tag in RouteTags.DYNAMIC:
		cost *= lerpf(DYNAMIC_COST_LOW_CARDIO, DYNAMIC_COST_HIGH_CARDIO, attributes.cardio * 0.01)
	return cost * FighterTraits.start_cost_factor(attributes, tag, opponent)


static func defense_cost(attributes: GrapplingAttributes, base_cost: float = 4.0, tag: String = "") -> float:
	## Apply conditioning, framing strength and defense technique to defensive effort.
	var area: String = str(GrapplingAttributes.TAG_AREAS.get(tag, ["", "grappling_defense"])[1])
	var efficiency: float = (
		(attributes.cardio * 0.30 + attributes.rating(area) * 0.50 + attributes.strength * 0.20)
		* 0.01
	)
	var cost: float = _positive_amount(base_cost) * lerpf(1.6, 0.4, efficiency)
	return cost * FighterTraits.block_cost_factor(attributes, tag)


## Share of the resting recovery kept while in contact (clinch or ground) but
## not moving: holding a position is still work (prototype, 27/11/2026).
const CONTACT_RECOVERY_SHARE: float = 0.3


static func regeneration_rate(
	attributes: GrapplingAttributes, engaged: bool = false, contact: bool = false
) -> float:
	## Recover 4..12 points/s standing apart, 30% of that in contact; active
	## grappling (transitions, holds) recovers none. SECOND WIND speeds it up.
	if engaged:
		return 0.0
	var rate: float = (4.0 + attributes.cardio * 0.08) * FighterTraits.recovery_factor(attributes)
	return rate * CONTACT_RECOVERY_SHARE if contact else rate


static func submission_drain_rate(attributes: GrapplingAttributes, attacking: bool) -> float:
	## Continuous effort points/s; e.g. neutral attacker spends 1.8 per second.
	var base_rate: float = 1.8 if attacking else 1.4
	var technique: float = (
		attributes.submission_attack_score(1.0)
		if attacking
		else attributes.submission_defense_score(1.0)
	)
	if attacking:
		base_rate *= FighterTraits.hold_drain_factor(attributes)
	return base_rate * lerpf(1.6, 0.4, technique) / attributes.endurance_factor()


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
