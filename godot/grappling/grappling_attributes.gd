class_name GrapplingAttributes
extends Resource
## Editable no-gi ratings. Names/weights are prototype design choices, not
## recovered XEX attribute IDs. Stamina weighting follows REA 0x82cf3ff8.

## The CAF ratings by key (clinch_offense .. submission_defense, strength,
## cardio, explosion; CafArchetype.attributes_from). Each exchange uses the
## ratings of its area (RouteTags, operator 01/12/2026: a wrestler's takedown
## must not help a sweep). Empty for fighters without a CAF build: the areas
## then fall back to the grappling_offense / grappling_defense averages.
var ratings: Dictionary = {}
## Equipped career traits: id -> level 1..3 (FighterTraits).
var traits: Dictionary = {}
## A roster athlete's own way of fighting (FightStyle); empty = the archetype's.
var style: Dictionary = {}
## True while behind on the scoreboard in the last minute (CLUTCH); the arena
## and BoutSim set it every tick.
var clutch_active: bool = false

## Rating areas of each tag: [attacker key, defender key].
const TAG_AREAS: Dictionary = {
	"grip": ["clinch_offense", "clinch_defense"],
	"takedown": ["takedown_offense", "takedown_defense"],
	"guard_pull": ["bottom_offense", "clinch_defense"],
	"pass": ["top_offense", "bottom_defense"],
	"advance": ["top_offense", "bottom_defense"],
	"back_take": ["top_offense", "bottom_defense"],
	"sweep": ["bottom_offense", "top_defense"],
	"guard_recovery": ["bottom_offense", "top_defense"],
	"escape": ["bottom_offense", "top_defense"],
	"entry": ["submission_offense", "takedown_defense"],
	"sub_arm": ["submission_offense", "submission_defense"],
	"sub_choke": ["submission_offense", "submission_defense"],
	"sub_leg": ["submission_offense", "submission_defense"],
	"sub_chain": ["submission_offense", "submission_defense"],
}
## Weights of [area, strength, fight IQ, explosion] in each tag's score (sum 1).
## Strength decides grips and pressure passing, fight IQ chains and escapes,
## explosion the scrambles (RouteTags.DYNAMIC).
const TAG_WEIGHTS: Dictionary = {
	"grip": [0.55, 0.30, 0.15, 0.0],
	"takedown": [0.55, 0.15, 0.10, 0.20],
	"guard_pull": [0.70, 0.0, 0.30, 0.0],
	"pass": [0.60, 0.25, 0.15, 0.0],
	"advance": [0.60, 0.25, 0.15, 0.0],
	"back_take": [0.55, 0.10, 0.20, 0.15],
	"sweep": [0.55, 0.10, 0.15, 0.20],
	"guard_recovery": [0.60, 0.0, 0.25, 0.15],
	"escape": [0.55, 0.15, 0.10, 0.20],
	"entry": [0.60, 0.0, 0.15, 0.25],
	"sub_chain": [0.65, 0.0, 0.35, 0.0],
}
const DEFENSE_WEIGHTS: Dictionary = {
	"grip": [0.55, 0.30, 0.15, 0.0],
	"takedown": [0.60, 0.20, 0.10, 0.10],
	"guard_pull": [0.70, 0.15, 0.15, 0.0],
	"pass": [0.60, 0.15, 0.25, 0.0],
	"advance": [0.60, 0.20, 0.20, 0.0],
	"back_take": [0.60, 0.10, 0.30, 0.0],
	"sweep": [0.60, 0.25, 0.15, 0.0],
	"guard_recovery": [0.60, 0.25, 0.15, 0.0],
	"escape": [0.60, 0.25, 0.15, 0.0],
	"entry": [0.60, 0.0, 0.30, 0.10],
	"sub_chain": [0.65, 0.0, 0.35, 0.0],
}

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


func rating(key: String) -> float:
	## One CAF rating; without a CAF build the seven simulation fields stand in.
	## Example: rating("takedown_offense") -> 85.0 for a wrestler.
	if ratings.has(key):
		return float(ratings[key])
	match key:
		"strength":
			return strength
		"cardio":
			return cardio
		"submission_offense":
			return submission_offense
		"submission_defense":
			return submission_defense
		"fight_iq":
			return fight_iq
	if key.ends_with("_offense"):
		return grappling_offense
	if key.ends_with("_defense"):
		return grappling_defense
	return 50.0  # explosion without a CAF build


func explosion() -> float:
	return rating("explosion")


func attack_score(tag: String, from_state: String = "") -> float:
	## The actor's ability in one tagged exchange, in [0, 1.2]: its area rating
	## mixed with strength, fight IQ and explosion (TAG_WEIGHTS), plus traits
	## (FighterTraits.attack_bonus, rating points). Example: a 50-rated fighter
	## without traits scores 0.5 in every tag.
	if not TAG_WEIGHTS.has(tag) and not TAG_AREAS.has(tag):
		return transition_attack_score()
	var area: String = str(TAG_AREAS.get(tag, ["grappling_offense"])[0])
	var weights: Array = TAG_WEIGHTS.get(tag, [0.65, 0.20, 0.15, 0.0])
	var points: float = (
		_mix(area, weights)
		+ FighterTraits.attack_bonus(self, tag, from_state)
		+ RouteTags.position_edge(tag, from_state)
	)
	return clampf(points, 0.0, 120.0) * 0.01


func defense_score(tag: String, from_state: String = "") -> float:
	## The defender's resistance to one tagged exchange, in [0, 1.2].
	if not DEFENSE_WEIGHTS.has(tag) and not TAG_AREAS.has(tag):
		return transition_defense_score()
	var area: String = str(TAG_AREAS.get(tag, ["", "grappling_defense"])[1])
	var weights: Array = DEFENSE_WEIGHTS.get(tag, [0.65, 0.15, 0.20, 0.0])
	var points: float = _mix(area, weights) + FighterTraits.defense_bonus(self, tag, from_state)
	return clampf(points, 0.0, 120.0) * 0.01


func contest_attack_level(kind: String) -> float:
	## Submission chase level (SubmissionOctagon, 0..100) of this attacker for
	## a hold of `kind` (RouteTags.SUB_*), with CHOKE / ARM / LEG traits.
	return clampf(submission_offense + FighterTraits.attack_bonus(self, kind, ""), 0.0, 100.0)


func contest_defense_level(kind: String) -> float:
	## Defender level in the chase, with IRON DEFENSE.
	return clampf(submission_defense + FighterTraits.defense_bonus(self, kind, ""), 0.0, 100.0)


func _mix(area: String, weights: Array) -> float:
	return (
		rating(area) * float(weights[0])
		+ strength * float(weights[1])
		+ fight_iq * float(weights[2])
		+ explosion() * float(weights[3])
	)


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
