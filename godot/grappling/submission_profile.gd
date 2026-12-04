class_name SubmissionProfile
extends RefCounted
## What one fighter brings to the submission chase beyond his level (operator
## 03/12/2026: "leve em conta os atributos, a energia atual, as abilities,
## tudo"). Four multipliers around 1.0 for the playable chase (SubmissionContest;
## BoutSim keeps the original math):
## - cursor: how fast his arc turns (explosion, fight IQ, long-term fatigue);
## - power: how fast the meter moves his way while he is winning (strength
##   against the rival's, the position, the gas left);
## - effort: how much stamina each second of the chase costs him (a stronger
##   rival, how hard he pushes RS, how long the hold has lasted);
## - grip: how fast the attacker's arc narrows (strength and gas keep the lock).
## Traits add to them: the specialist of the hold (CHOKE ARTIST, ARM HUNTER,
## LEG LOCKER) or IRON DEFENSE on cursor and power, FINISHER on grip, CLUTCH on
## everything while it is active.
## Example: SubmissionProfile.build(blue, red, blue_pool, true, "sub_choke", "GROUND_BACKMOUNTNORMAL")

const CURSOR_EXPLOSION: float = 0.18
const CURSOR_FIGHT_IQ: float = 0.12
## Arc speed kept with the stamina ceiling at its floor (a long, hard bout).
const CURSOR_WORN_OUT: float = 0.78
const POWER_STRENGTH_GAP: float = 0.40
const POWER_FIGHT_IQ: float = 0.12
## Meter speed kept with no short-term stamina left.
const POWER_EMPTY: float = 0.65
const EFFORT_STRENGTH_GAP: float = 0.50
## Share of the effort paid with RS at rest and the extra at a full push.
const EFFORT_IDLE: float = 0.55
const EFFORT_FULL_PUSH: float = 0.75
## Every second of the hold costs this much more, up to EFFORT_HOLD_CAP.
const EFFORT_PER_SECOND: float = 0.025
const EFFORT_HOLD_CAP: float = 0.60
const GRIP_WEAK: float = 1.20
const GRIP_STRONG: float = 0.80
const GRIP_EMPTY: float = 1.30
const TRAIT_CURSOR: float = 0.08
const TRAIT_POWER: float = 0.10
const TRAIT_GRIP: float = 0.15
const CLUTCH_EDGE: float = 0.05
## Attacker's power by the position the hold was locked from: the back and the mount leave the
## defender the least room; a leg entanglement the most (both can attack).
const POSITION_POWER: Dictionary = {
	"back": 0.10, "mount": 0.08, "side": 0.04, "turtle": 0.03,
	"front_headlock": 0.02, "closed_guard": 0.0, "open_guard": 0.0, "half_guard": 0.0,
}
const SPECIALISTS: Dictionary = {
	RouteTags.SUB_CHOKE: "choke_artist", RouteTags.SUB_ARM: "arm_hunter", RouteTags.SUB_LEG: "leg_locker",
}

var cursor: float = 1.0
var power: float = 1.0
var effort: float = 1.0
var grip: float = 1.0


static func centred(rating: float) -> float:
	## -1 at 0, 0 at 50, +1 at 100. centred(75.0) -> 0.5
	return clampf((rating - 50.0) / 50.0, -1.0, 1.0)


static func specialist_share(own: GrapplingAttributes, attacking: bool, kind: String) -> float:
	## 0, .4, .7 or 1: the level of the trait that fits this hold and role.
	var trait_id: String = str(SPECIALISTS.get(kind, "")) if attacking else "iron_defense"
	return FighterTraits.strength(own, trait_id)


static func build(
	own: GrapplingAttributes,
	rival: GrapplingAttributes,
	pool: StaminaPool,
	attacking: bool,
	kind: String = RouteTags.SUB_ARM,
	from_state: String = ""
) -> SubmissionProfile:
	var profile: SubmissionProfile = SubmissionProfile.new()
	var gas: float = pool.ratio()
	var ceiling: float = clampf(pool.current_max / pool.base_max, 0.0, 1.0)
	var worn: float = inverse_lerp(pool.min_ceiling_ratio, 1.0, ceiling)
	var strength_gap: float = clampf((own.strength - rival.strength) / 100.0, -1.0, 1.0)
	var special: float = specialist_share(own, attacking, kind)
	var clutch: float = CLUTCH_EDGE * FighterTraits.strength(own, "clutch") if own.clutch_active else 0.0
	profile.cursor = (
		(1.0 + CURSOR_EXPLOSION * centred(own.explosion()) + CURSOR_FIGHT_IQ * centred(own.fight_iq))
		* lerpf(CURSOR_WORN_OUT, 1.0, clampf(worn, 0.0, 1.0))
		* (1.0 + TRAIT_CURSOR * special + clutch)
	)
	var position: float = (
		0.0 if from_state.is_empty() else float(POSITION_POWER.get(RouteTags.position(from_state), 0.0))
	)
	var technique: float = (position if attacking else POWER_FIGHT_IQ * centred(own.fight_iq))
	profile.power = (
		(1.0 + POWER_STRENGTH_GAP * strength_gap + technique)
		* lerpf(POWER_EMPTY, 1.0, gas)
		* (1.0 + TRAIT_POWER * special + clutch)
	)
	profile.effort = 1.0 + EFFORT_STRENGTH_GAP * maxf(0.0, -strength_gap)
	profile.grip = (
		lerpf(GRIP_WEAK, GRIP_STRONG, own.strength / 100.0)
		* lerpf(GRIP_EMPTY, 1.0, gas)
		* (1.0 - TRAIT_GRIP * FighterTraits.strength(own, "finisher"))
	)
	return profile


static func push_cost(tilt: float, hold_seconds: float) -> float:
	## Effort multiplier of this instant: a full push costs more than holding
	## still and a long hold tires. push_cost(1.0, 0.0) -> 1.3; push_cost(0.0, 0.0) -> 0.55
	var held: float = minf(EFFORT_HOLD_CAP, maxf(hold_seconds, 0.0) * EFFORT_PER_SECOND)
	return (EFFORT_IDLE + EFFORT_FULL_PUSH * clampf(tilt, 0.0, 1.0)) * (1.0 + held)
