class_name AdccScoring
extends RefCounted
## Converts stable gameplay positions into ADCC scoring actions.
## Back control counts with hooks or a body triangle (3); mount 2; takedown /
## sweep 2 into guard, 4 past it; pass 3 (01/12/2026 review).

const HOLD_SECONDS: float = 3.0
const TURTLE: String = "GROUND_BACKSIDECTRL"
const PASS_STATES: PackedStringArray = [
	"GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL", "GROUND_KNEEBELLY", "GROUND_KNEEONBELLY"
]

enum Move { NONE, TAKEDOWN, REVERSAL, PASS, BACK, MOUNT, KNEE }


static func classify(before: String, after: String, changed_top: bool, actor_on_top: bool) -> Move:
	if not actor_on_top or not after.begins_with("GROUND_"):
		return Move.NONE
	if not before.begins_with("GROUND_"):
		return Move.NONE if is_turtle(after) else Move.TAKEDOWN
	if changed_top:
		# Operator 26/12/2026: "reversões não são raspagens! Raspagens são quando você
		# inverte o nível de dentro da guarda". Turning the mount, the side or the back
		# over is an escape and scores nothing, as IbjjfMatch._is_sweep already had it.
		return Move.REVERSAL if IbjjfScoring.is_guard(before) and not is_turtle(after) else Move.NONE
	if is_back(after) and not is_back(before):
		return Move.BACK
	if IbjjfScoring.is_guard(before) and (after in PASS_STATES or IbjjfScoring.is_mount(after)):
		return Move.PASS
	if IbjjfScoring.is_mount(after) and not IbjjfScoring.is_mount(before):
		return Move.MOUNT
	if is_knee(after) and not is_knee(before):
		return Move.KNEE
	return Move.NONE


static func is_back(state: String) -> bool:
	## ADCC back control: hooks OR body triangle (unlike IBJJF, where the
	## triangle is only an advantage).
	return IbjjfScoring.is_back_family(state)


static func is_turtle(state: String) -> bool:
	return state.begins_with(TURTLE) or state.begins_with("GROUND_SPRAWL")


static func is_knee(state: String) -> bool:
	return state in ["GROUND_KNEEBELLY", "GROUND_KNEEONBELLY"]


static func points(move: Move, state: String) -> int:
	match move:
		Move.TAKEDOWN, Move.REVERSAL:
			if IbjjfScoring.is_guard(state):
				return 2
			return 4 if state in PASS_STATES or IbjjfScoring.is_mount(state) else 0
		Move.BACK, Move.PASS:
			return 3
		Move.MOUNT, Move.KNEE:
			return 2
	return 0


static func holds(move: Move, state: String) -> bool:
	## Whether the fighter on top still has what `move` earned him, now in `state`.
	## Example: AdccScoring.holds(AdccScoring.Move.PASS, "GROUND_NORTHSOUTHNORMAL") -> true
	match move:
		Move.TAKEDOWN, Move.REVERSAL:
			return points(move, state) > 0
		Move.PASS:
			return state in PASS_STATES or IbjjfScoring.is_mount(state)
		Move.BACK:
			return is_back(state)
		Move.MOUNT:
			return IbjjfScoring.is_mount(state)
		Move.KNEE:
			return is_knee(state)
	return false


static func caption(move: Move) -> String:
	return ["", "TAKEDOWN", "SWEEP", "GUARD PASS", "BACK CONTROL", "MOUNT", "KNEE ON BELLY"][move]


static func legal(foul: String, escaping_submission: bool) -> bool:
	## Routes can tag an infraction as adcc_foul. Only an escape slam is exempt.
	return foul.is_empty() or (foul == "slam" and escaping_submission)


static func division(weight_lbs: float, trials: bool) -> String:
	## Adult men's limits for Trials and the advanced division at Opens.
	var limits: PackedFloat32Array = [65.9, 76.9, 87.9, 98.9] if trials else [60, 65, 70, 76, 83, 91, 100]
	var kg: float = weight_lbs * 0.45359237
	for limit: float in limits:
		if kg <= limit + 0.0001:
			return "−%.1f KG" % limit
	return "+99 KG" if trials else "+100 KG"
