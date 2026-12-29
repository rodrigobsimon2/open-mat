class_name DoubleLegFinish
extends RefCounted
## Outcome of a landed double leg (0x82c8ad30 tabulates FC010-013 after the
## shot; AGENTS.md). Seams measured 05/12/2026 from
## FC000's last frame: FC010 0.11 m -> closed guard, FC011 0.03 m -> half
## guard, FC013 0.07 m -> side control (all end with the shooter on track A).
## The original's selection reads the defender's reaction; here the attack and
## defense scores of the takedown stand in for it.
## Example: DoubleLegFinish.pick(0.8, 0.3) -> ["FC013_00", "GROUND_SIDECTRL"]

const DEFAULT_FINISH: String = "FC010_00"
## ponytail: fixed margins, not read from the original; tune with the operator.
const CLEAN_MARGIN: float = 0.25
const SCRAMBLE_MARGIN: float = -0.10


static func pick(attack: float, defense: float) -> Array[String]:
	## [clip, end state] for an attack/defense score pair (0..1, stamina applied).
	var margin: float = attack - defense
	if margin >= CLEAN_MARGIN:
		return ["FC013_00", "GROUND_SIDECTRL"]
	if margin <= SCRAMBLE_MARGIN:
		return ["FC011_00", "GROUND_HALFGUARDCLINCH"]
	return [DEFAULT_FINISH, "GROUND_OPENGUARDCLINCH"]


static func choose(arena: GrapplingArena) -> String:
	## Swaps the chained FC010 for the outcome the scores give; returns the clip.
	var outcome: Array[String] = outcome_of(arena, arena.transition_by_red)
	arena.pending_state = outcome[1]
	return outcome[0]


static func outcome_of(arena: GrapplingArena, by_red: bool) -> Array[String]:
	var machine: GrappleStateMachine = arena.state_machine
	var attacker: GrapplingAttributes = arena.attributes_b if by_red else arena.attributes_a
	var defender: GrapplingAttributes = arena.attributes_a if by_red else arena.attributes_b
	var attack: float = attacker.attack_score("takedown", "NEUTRAL") * (machine.stamina_b if by_red else machine.stamina_a).ratio()
	var defense: float = defender.defense_score("takedown", "NEUTRAL") * (machine.stamina_a if by_red else machine.stamina_b).ratio()
	return pick(attack, defense)


static func opening(arena: GrapplingArena, entry: Dictionary) -> Dictionary:
	## The player's other double leg (MoveCatalog.POWER_DOUBLE) runs from the shot to side control in
	## one clip: it takes the place of ours when the scores give the clean finish, so nothing else changes.
	if not entry.has("clean"):
		return entry
	var clean: Dictionary = entry["clean"]
	return clean if outcome_of(arena, false)[1] == clean["next"] else entry
