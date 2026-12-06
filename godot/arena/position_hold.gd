class_name PositionHold
extends RefCounted
## Holding the position on the ground: ✕ held locks the guard, the half
## guard or the top grip (operator 06/12/2026 on the Mac: "segure a posição,
## por exemplo fechar o cadeado na guarda fechada ou na meia guarda, mão com
## mão no 100kg por cima, se proteja contra passagens e progressões, assim
## como acontece no original").
## Prototype rule, not read from the original: while ✕ is held, Red's
## transitions are blocked as soon as the R2 window opens (TransitionDefense,
## the original's paired _01 block where one was measured), each block paid
## as an R2 block, and holding itself costs stamina every second; the holder
## starts no move of his own. With the stamina gone the block fails as R2's does.
## Example (each frame, ArenaControls.poll):
##   if PositionHold.blocks(PositionHold.pressed(), arena.pending_from, arena.transition_by_red, arena.defense_window_open()):
##       TransitionDefense.defend(arena)

const BUTTON_ACTION: String = "submission_cross"
## Stamina per second while holding, before GrapplingEffort.defense_cost
## scales it by conditioning and defense (1.6x for a 0 rating, 0.4x for 100).
const COST_PER_SECOND: float = 1.5


static func pressed() -> bool:
	## ✕ alone: L1 + ✕ stays the submission.
	return Input.is_action_pressed(BUTTON_ACTION) and not PadModifiers.l1_held()


static func applies_to(state: String) -> bool:
	## Ground positions only; standing, clinch and submissions have their own buttons.
	## Example: applies_to("GROUND_HALFGUARD") -> true
	return state.begins_with("GROUND_")


static func holding(held: bool, state: String, submission_active: bool) -> bool:
	## The blue fighter holds while ✕ is down in a ground position outside a submission.
	return held and applies_to(state) and not submission_active


static func blocks(held: bool, from_state: String, by_red: bool, window_open: bool) -> bool:
	## A running transition of Red's from a ground position the holder still holds.
	## Example: blocks(true, "GROUND_OPENGUARD", true, true) -> true
	return held and by_red and window_open and applies_to(from_state)


static func cost(attributes: GrapplingAttributes, delta: float) -> float:
	## Stamina spent holding for `delta` seconds.
	return GrapplingEffort.defense_cost(attributes, COST_PER_SECOND) * delta
