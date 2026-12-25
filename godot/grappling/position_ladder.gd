class_name PositionLadder
extends RefCounted
## The hierarchy of grappling positions as one ladder, from the back taken (-5) to on
## the back (5), for whoever is asked about (operator 24/12/2026, on the grade bar: "o
## cara me capotar na montada e cair na minha guarda não é uma raspagem pra ele nem
## recuperação pra mim [...] pra mim é perder uma boa posição", "o que faz uma luta de
## grappling ser ganha ou não"). What a move is worth is how many rungs it climbs, not
## the name of its route. The order is the one the scoring rules pay by (back and mount 4,
## pass 3) with the guard one rung from even; the numbers are prototype calibration.
## Example: PositionLadder.rung("GROUND_MOUNT", "B") -> -4

const BACK: int = 5
const MOUNT: int = 4
const SIDE: int = 3
const HALF: int = 2
const GUARD: int = 1
## From this rung up the fighter is controlling the other one.
const DOMINANT: int = 3


static func rung(state: String, track: String) -> int:
	## Where the fighter playing `track` stands in `state`: A is on top on the ground and
	## holds the grip in the clinch. Example: rung("GROUND_OPENGUARD", "A") -> 1
	var top: int = _top_rung(state)
	return top if track == "A" else -top


static func _top_rung(state: String) -> int:
	if state.begins_with("CLINCH_"):
		return 2 if state == "CLINCH_BACK" else int(state in ["CLINCH_BODYLOCK", "CLINCH_D_UNDER"])
	if not state.begins_with("GROUND_"):
		return 0
	if state.begins_with("GROUND_BACKMOUNT"):
		return BACK
	if IbjjfScoring.is_mount(state):
		return MOUNT
	if "SIDECTRL" in state or "NORTHSOUTH" in state or "CRUCIFIX" in state:
		return SIDE
	return HALF if "HALFGUARD" in state or "SPRAWL" in state else GUARD


static func on_ground(state: String) -> bool:
	return state.begins_with("GROUND_")


static func title(state: String, track: String) -> String:
	## What the bar calls where he is. Example: title("GROUND_MOUNT", "B") -> "MOUNTED"
	var at: int = rung(state, track)
	if not on_ground(state):
		return "ON THE FEET"
	match absi(at):
		BACK:
			return "ON THE BACK" if at > 0 else "BACK TAKEN"
		MOUNT:
			return "MOUNT" if at > 0 else "MOUNTED"
		SIDE:
			var side: bool = state in ["GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL"]
			if "BACKSIDECTRL" in state:
				return "ON THE TURTLE" if at > 0 else "TURTLED"
			return ("SIDE CONTROL" if side else "IN CONTROL") if at > 0 else "PINNED"
		HALF:
			if "HALFGUARD" in state:
				return "HALF GUARD TOP" if at > 0 else "HALF GUARD BOTTOM"
			return "FRONT HEADLOCK" if at > 0 else "HEAD CAUGHT"
	return "IN HIS GUARD" if at > 0 else "PLAYING GUARD"
