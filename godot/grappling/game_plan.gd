class_name GamePlan
extends RefCounted
## How one CPU athlete wants to fight (operator 01/12/2026 and 19/12/2026, AGENTS.md):
## his Tendencies turned into what OpponentBrain reads. A weight per RouteTags tag
## multiplies the roulette, the pace scales the think time, and the moves he likes are
## always in his repertoire. Equipped traits push their own tags further (B9).
## Example: GamePlan.for_archetype("guard_player").weight("guard_pull") -> 2.9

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
	"wrestler": "Shoots from distance or throws from the clinch, stays heavy on top and takes the back. Never pulls guard.",
	"judoka": "Grips first, throws from the clinch and jumps to the back or the arm the moment you land.",
	"guard_player": "Pulls guard, sweeps and chains triangle, armbar and omoplata from the bottom.",
	"pressure_passer": "Grinds through closed and half guard, stabilizes every position, kimuras and arm triangles.",
	"leg_locker": "Pulls guard or rolls in, dives on the legs and switches between heel hook, kneebar and toe hold.",
}
var archetype_id: String = ""
## Tendencies.of: 0..100 per move and manner.
var tendencies: Dictionary = {}
var weights: Dictionary = {}
var pace: float = 1.0


static func for_archetype(id: String, traits: Dictionary = {}, style: Dictionary = {}) -> GamePlan:
	## Unknown ids give the neutral plan (every tag 1.0), the old CPU. `style` is the
	## roster's, with what was read of the athlete (Tendencies.of).
	var plan: GamePlan = GamePlan.new()
	plan.archetype_id = id
	plan.tendencies = Tendencies.of(id, style)
	for tag: String in Tendencies.MOVES:
		plan.weights[tag] = Tendencies.weight(float(plan.tendencies[tag]))
	plan.pace = Tendencies.pace(float(plan.tendencies["pace"]))
	for trait_id: String in traits:
		for tag: String in TRAIT_TAGS.get(trait_id, []):
			var push: float = 1.0 + TRAIT_PUSH * FighterTraits.share(int(traits[trait_id]))
			plan.weights[tag] = float(plan.weights.get(tag, 1.0)) * push
	return plan


static func summary(id: String) -> String:
	return str(SUMMARIES.get(id, "Balanced: takes what the exchange gives."))


func weight(tag: String) -> float:
	return float(weights.get(tag, 1.0))


func is_core(tag: String) -> bool:
	return int(tendencies.get(tag, Tendencies.NEUTRAL)) >= Tendencies.CORE


func lean(manner: String) -> float:
	## Multiplier of a manner's rule ("hold", "risk", "lead"): 0.5 to 2.
	return Tendencies.lean(float(tendencies.get(manner, Tendencies.NEUTRAL)))
