class_name HoldExit
extends RefCounted
## The way out of a staged hold (StagedHold). The clips that end one start from the first stage (the
## attempt denied) or from the last (the break, the tap, the game's own escapes and trades), and were
## played from whichever stage the pair was in: one body in six turned over in the blend, up to 165
## degrees (operator 30/12/2026: "deixando os jogadores de ponta cabeça um pro outro"). Now the pair
## goes first, by the hold's own ways between stages and faster than the chase does, to the nearest
## stage the clip fits (tools/hold_leaves.gd).
## Example: HoldExit.play(arena, hold, "UG_KNEEBAR_HALF_BREAK", func() -> void: _play_take(…))

## The whole way takes about this long, within these paces. Calibration.
const WALK_SEC: float = 1.0
const LEAST_PACE: float = 1.5
const TOP_PACE: float = 3.0

var _hold: StagedHold
var _steps: Array[StagedHold.Step] = []
var _pace: float = LEAST_PACE
var _then: Callable


static func play(arena: GrapplingArena, hold: StagedHold, clip: String, then: Callable) -> void:
	## Calls `then`, which plays `clip`, once the pair is where the clip starts: at once with no hold
	## or where it fits already.
	arena.hold_exit = null
	var steps: Array[StagedHold.Step] = []
	if hold != null:
		steps = hold.way_to(arena, hold.leaves_from(clip))
	if steps.is_empty():
		then.call()
		return
	var out: HoldExit = HoldExit.new()
	out._hold = hold
	out._steps = steps
	out._then = then
	out._pace = pace_for(steps.reduce(func(sum: float, step: StagedHold.Step) -> float: return sum + step.seconds, 0.0))
	arena.hold_exit = out
	out.next(arena)


static func pace_for(seconds: float) -> float:
	## Speed of a way that takes `seconds` at the clips' own. Example: pace_for(2.0) -> 2.0
	return clampf(seconds / WALK_SEC, LEAST_PACE, TOP_PACE)


func next(arena: GrapplingArena) -> void:
	## The clip under way ended: the next stage, or the clip they were going to.
	if not _steps.is_empty():
		_hold.cross(arena, _steps.pop_front(), _pace)
		return
	arena.hold_exit = null
	_then.call()
