class_name GymBalance
extends RefCounted
## The plank: the body sways and LS brings it back to the middle for HOLD_SEC; the grade
## is the share of the time spent inside SAFE. The numbers are calibration.
## Example:
##   var plank: GymBalance = GymBalance.new(7)
##   plank.step(1.0 / 60.0, stick.x)

const HOLD_SEC: float = 12.0
const SAFE: float = 0.26
## How fast the sway builds, and how fast the stick answers it (units a second).
const SWAY: float = 0.9
const CONTROL: float = 1.4
const TURN_SEC: float = 1.3
## The hold is read in stretches this long, each good (mostly inside SAFE) or bad (`marks`).
const MARK_SEC: float = 2.0

var offset: float = 0.0
var elapsed: float = 0.0
var _inside: float = 0.0
## 1 or -1 for each MARK_SEC held so far, as GymReps.marks.
var marks: PackedInt32Array = []
var _stretch_inside: float = 0.0
var _push: float = 0.0
var _until_turn: float = 0.0
var _rng: RandomNumberGenerator = RandomNumberGenerator.new()


func _init(seed_value: int) -> void:
	_rng.seed = seed_value


func step(delta: float, stick_x: float) -> void:
	if finished():
		return
	_until_turn -= delta
	if _until_turn <= 0.0:
		_until_turn = TURN_SEC
		_push = _rng.randf_range(0.4, 1.0) * (1.0 if _rng.randf() < 0.5 else -1.0)
	offset = clampf(offset + (_push * SWAY + clampf(stick_x, -1.0, 1.0) * CONTROL) * delta, -1.0, 1.0)
	elapsed += delta
	var inside: float = delta if absf(offset) <= SAFE else 0.0
	_inside += inside
	_stretch_inside += inside
	if elapsed >= (marks.size() + 1) * MARK_SEC:
		marks.append(1 if _stretch_inside >= MARK_SEC * 0.5 else -1)
		_stretch_inside = 0.0


func finished() -> bool:
	return elapsed >= HOLD_SEC


func grade() -> float:
	return _inside / maxf(elapsed, 0.001)
