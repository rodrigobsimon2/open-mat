class_name GamePlan
extends RefCounted
## How a CPU archetype wants to fight (operator 01/12/2026, AGENTS.md):
## a weight per RouteTags tag multiplies the roulette of OpponentBrain, the
## pace scales its think time, and the tags it likes are always in its
## repertoire. Equipped traits push their own tags further (B9). Values are
## Open Mat design choices, set so the archetypes play their real no-gi game:
## the wrestler shoots and rides (and stands up out of a guard to shoot
## again: "reset"), the guard player pulls and sweeps, the
## pressure passer grinds through half guard to kimuras and arm triangles, the
## leg locker pulls guard and dives on the legs, the judoka and the clinch
## fighter win the tie-ups and throw.
## Example: GamePlan.for_archetype("guard_player").weight("guard_pull") -> 3.0

const WEIGHTS: Dictionary = {
	"wrestler": {
		"grip": 1.0, "takedown": 3.0, "guard_pull": 0.05, "pass": 1.3, "advance": 1.3,
		"back_take": 1.8, "sweep": 0.8, "guard_recovery": 1.2, "escape": 1.8, "sub_arm": 0.6,
		"sub_choke": 1.0, "sub_leg": 0.2, "sub_chain": 0.5, "entry": 0.1, "reset": 1.6,
	},
	"clinch": {
		"grip": 2.0, "takedown": 2.4, "guard_pull": 0.1, "pass": 1.3, "advance": 1.4,
		"back_take": 1.0, "sweep": 0.8, "guard_recovery": 1.0, "escape": 1.5, "sub_arm": 0.8,
		"sub_choke": 1.0, "sub_leg": 0.2, "sub_chain": 0.5, "entry": 0.2, "reset": 1.4,
	},
	"judoka": {
		"grip": 1.6, "takedown": 2.6, "guard_pull": 0.2, "pass": 1.1, "advance": 1.2,
		"back_take": 2.0, "sweep": 0.9, "guard_recovery": 1.0, "escape": 1.3, "sub_arm": 1.6,
		"sub_choke": 1.0, "sub_leg": 0.3, "sub_chain": 0.8, "entry": 0.4, "reset": 1.6,
	},
	"guard_player": {
		"grip": 0.8, "takedown": 0.3, "guard_pull": 3.0, "pass": 0.8, "advance": 0.9,
		"back_take": 1.2, "sweep": 2.4, "guard_recovery": 2.0, "escape": 1.2, "sub_arm": 1.8,
		"sub_choke": 1.8, "sub_leg": 0.5, "sub_chain": 2.0, "entry": 0.6, "reset": 0.1,
	},
	"pressure_passer": {
		"grip": 1.0, "takedown": 1.2, "guard_pull": 0.3, "pass": 2.6, "advance": 2.0,
		"back_take": 1.2, "sweep": 0.8, "guard_recovery": 0.9, "escape": 1.3, "sub_arm": 1.6,
		"sub_choke": 1.6, "sub_leg": 0.2, "sub_chain": 0.7, "entry": 0.1, "reset": 0.3,
	},
	"leg_locker": {
		"grip": 0.8, "takedown": 0.4, "guard_pull": 2.6, "pass": 0.7, "advance": 0.8,
		"back_take": 0.8, "sweep": 1.2, "guard_recovery": 1.5, "escape": 1.2, "sub_arm": 0.8,
		"sub_choke": 0.8, "sub_leg": 3.0, "sub_chain": 2.0, "entry": 2.5, "reset": 0.2,
	},
}
## Think-time multiplier: below 1 acts more often (wrestlers push the pace).
const PACE: Dictionary = {
	"wrestler": 0.85, "clinch": 0.95, "judoka": 1.0, "guard_player": 1.05,
	"pressure_passer": 1.1, "leg_locker": 1.0,
}
## Tags each trait pushes (B9: a CPU with LEG LOCKER gold dives on legs more).
const TRAIT_TAGS: Dictionary = {
	"pummeler": ["grip"], "shot_specialist": ["takedown"], "clinch_thrower": ["takedown"],
	"guard_puller": ["guard_pull"], "pressure_passer": ["pass"], "speed_passer": ["pass"],
	"back_taker": ["back_take"], "sweeper": ["sweep"], "guard_retention": ["guard_recovery"],
	"escape_artist": ["escape"], "choke_artist": ["sub_choke"], "arm_hunter": ["sub_arm"],
	"leg_locker": ["sub_leg"], "chain_attacker": ["sub_chain"], "rolling_entry": ["entry"],
}
const TRAIT_PUSH: float = 0.5
## One line per archetype for the build screen and the scouting card.
const SUMMARIES: Dictionary = {
	"wrestler": "Shoots from distance, rides the top, takes the back. Never pulls guard; escapes fast from the bottom.",
	"clinch": "Wins the tie-ups, throws from the clinch and the body lock, then holds heavy on top.",
	"judoka": "Grips first, throws from the clinch and jumps to the back or the arm the moment you land.",
	"guard_player": "Pulls guard, sweeps and chains triangle, armbar and omoplata from the bottom.",
	"pressure_passer": "Grinds through closed and half guard, stabilizes every position, kimuras and arm triangles.",
	"leg_locker": "Pulls guard or rolls in, dives on the legs and switches between heel hook, kneebar and toe hold.",
}
## A tag at or above this weight is always in the repertoire.
const CORE_WEIGHT: float = 1.5

var archetype_id: String = ""
var weights: Dictionary = {}
var pace: float = 1.0


static func for_archetype(id: String, traits: Dictionary = {}, style: Dictionary = {}) -> GamePlan:
	## Unknown ids give the neutral plan (every tag 1.0), the old CPU.
	var plan: GamePlan = GamePlan.new()
	plan.archetype_id = id
	plan.weights = (WEIGHTS.get(id, {}) as Dictionary).duplicate()
	plan.pace = float(PACE.get(id, 1.0))
	for trait_id: String in traits:
		for tag: String in TRAIT_TAGS.get(trait_id, []):
			var push: float = 1.0 + TRAIT_PUSH * FighterTraits.share(int(traits[trait_id]))
			plan.weights[tag] = float(plan.weights.get(tag, 1.0)) * push
	return FightStyle.plan(plan, style)


static func summary(id: String) -> String:
	return str(SUMMARIES.get(id, "Balanced: takes what the exchange gives."))


func weight(tag: String) -> float:
	return float(weights.get(tag, 1.0))


func is_core(tag: String) -> bool:
	return weight(tag) >= CORE_WEIGHT
