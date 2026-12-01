class_name GrapplingAttributes
extends Resource
## Editable no-gi ratings. Names/weights are prototype design choices, not
## recovered XEX attribute IDs. Stamina weighting follows REA 0x82cf3ff8.

## Career picks one specialization. Integer IDs are stable in saved profiles.
enum Badge { NONE = 0, SCRAMBLER = 1, FRAMING = 2, FINISHER = 3 }
const BADGE_SAVING_PERCENT: int = 25
const BADGE_COST_FACTOR: float = 1.0 - BADGE_SAVING_PERCENT / 100.0

var badge: Badge = Badge.NONE

@export_range(0.0, 100.0, 1.0) var strength: float = 50.0:
	set(value):
		strength = bounded_rating(value)
@export_range(0.0, 100.0, 1.0) var fight_iq: float = 50.0:
	set(value):
		fight_iq = bounded_rating(value)
@export_range(0.0, 100.0, 1.0) var submission_offense: float = 50.0:
	set(value):
		submission_offense = bounded_rating(value)
@export_range(0.0, 100.0, 1.0) var submission_defense: float = 50.0:
	set(value):
		submission_defense = bounded_rating(value)
@export_range(0.0, 100.0, 1.0) var grappling_offense: float = 50.0:
	set(value):
		grappling_offense = bounded_rating(value)
@export_range(0.0, 100.0, 1.0) var grappling_defense: float = 50.0:
	set(value):
		grappling_defense = bounded_rating(value)
@export_range(0.0, 100.0, 1.0) var cardio: float = 50.0:
	set(value):
		cardio = bounded_rating(value)


static func bounded_rating(value: float) -> float:
	## Keep imported/editor ratings finite in [0, 100]; NaN/Inf use neutral 50.
	if not is_finite(value):
		return 50.0
	return clampf(value, 0.0, 100.0)


func submission_attack_score(stamina_ratio: float) -> float:
	## Rating score in [0, 1], then stamina weighted; e.g. 50 ratings at 50% => .25.
	var rating: float = submission_offense * 0.65 + fight_iq * 0.20 + strength * 0.15
	return rating * 0.01 * _stamina_fraction(stamina_ratio)


func submission_defense_score(stamina_ratio: float) -> float:
	## Defender score in [0, 1]; technique and reading pressure outweigh strength.
	var rating: float = submission_defense * 0.65 + fight_iq * 0.25 + strength * 0.10
	return rating * 0.01 * _stamina_fraction(stamina_ratio)


func transition_attack_score() -> float:
	## No-gi transition ability in [0, 1]; e.g. equal 50 ratings => .5.
	var rating: float = grappling_offense * 0.60 + strength * 0.25 + fight_iq * 0.15
	return rating * 0.01


func transition_defense_score() -> float:
	## No-gi positional resistance in [0, 1], independent of current stamina.
	var rating: float = grappling_defense * 0.60 + strength * 0.25 + fight_iq * 0.15
	return rating * 0.01


func stamina_capacity() -> float:
	## Prototype maximum pool: 80..120 points; neutral cardio yields 100.
	return 80.0 + cardio * 0.40


func endurance_factor() -> float:
	## Positive effort divisor in [.75, 1.25]; neutral cardio has factor 1.
	return 0.75 + cardio * 0.005


static func _stamina_fraction(value: float) -> float:
	if not is_finite(value):
		return 0.0
	return clampf(value, 0.0, 1.0)
