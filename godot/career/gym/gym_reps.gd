class_name GymReps
extends RefCounted
## The repetitions of one exercise of the strength gym, by rhythm (operator 17/12/2026,
## third pass: "o usuário fica congelado nos movimentos", then "ritmo, como na 2K"). The
## body does its repetitions on its own and never stops; the mark runs along the bar with
## the clip and the exercise's one command is pressed as it crosses the zone around the
## repetition's peak. The nearer the peak, the better the repetition; one press a
## repetition (a press out of the zone is the miss). Only a repetition pressed in the zone
## counts (operator 18/12/2026: "os comandos não contam como nada": every repetition
## filled its mark, pressed or not); a missed one counts nothing and the next goes at
## MISS_PACE. The exercise ends with REPS counted or after ATTEMPTS. Good and bad ones are
## both kept, in order (`marks`), and a bad one costs grade (operator 18/12/2026, third
## batch: "tem que contabilizar execuções boas e execuções ruins para os comandos valerem
## de fato": four misses were free). REPS, ATTEMPTS, the windows, the pace and the cost of
## a miss are calibration.
##   STICK    RS ↓ (squat)        TRIGGER  R2 (push-up)
##   BOTH     L2 + R2 (snatch, high pull)   CROSS    ✕ (kettlebell swing)
## Example:
##   var reps: GymReps = GymReps.new(GymReps.TRIGGER, 1.53, 0.5)
##   reps.step(1.0 / 60.0, {"r2": true})
##   rig.anim_player.seek(reps.clip_position(), true)

const STICK: String = "stick"
const TRIGGER: String = "trigger"
const BOTH: String = "both"
const CROSS: String = "cross"
const REPS: int = 6
const ATTEMPTS: int = 10
## The bar shows a press for this long (GymHud).
const FLASH_SEC: float = 0.35
## A press this near the peak is a full repetition; WINDOW_SEC away it is worth nothing.
const PERFECT_SEC: float = 0.06
const WINDOW_SEC: float = 0.26
## The window is never more than this share of the clip (the push-up is 1.5 s long).
const WINDOW_SHARE: float = 0.11
const MISS_PACE: float = 0.8
const STICK_DOWN: float = 0.5

var kind: String
var length_sec: float
## Where in the clip the repetition peaks, 0..1 (CareerTraining.EXERCISES).
var peak: float
## The repetitions that counted, each 0..1, and the ones tried.
var scores: PackedFloat32Array = []
var attempts: int = 0
## Every repetition so far, in order: 1 counted, -1 missed (not pressed, or out of the zone).
var marks: PackedInt32Array = []
## Seconds left of the last press's flash, and whether it counted.
var flash_sec: float = 0.0
var flash_hit: bool = false
## What the bar shows: the mark and the zone it should be pressed in ([middle, half width]).
var marker: float = 0.0
var zone: Vector2 = Vector2(0.5, 0.1)
var _time: float = 0.0
## The press of the repetition under way (-1 = not pressed yet).
var _hit: float = -1.0
var _was_down: bool = false
var _slow: bool = false


func _init(command: String, clip_length_sec: float, peak_share: float) -> void:
	kind = command
	length_sec = clip_length_sec
	peak = peak_share
	zone = Vector2(peak, window_sec() / length_sec)


func window_sec() -> float:
	return minf(WINDOW_SEC, length_sec * WINDOW_SHARE)


func step(delta: float, pad: Dictionary) -> void:
	## One tick: {"stick": RS down 0..1, "l2": bool, "r2": bool, "cross": bool}.
	if finished():
		return
	var down: bool = pressed(pad)
	flash_sec = maxf(flash_sec - delta, 0.0)
	if down and not _was_down and _hit < 0.0:
		_press()
	_was_down = down
	_time += delta * pace()
	if _time >= length_sec:
		_time -= length_sec
		attempts += 1
		_slow = _hit <= 0.0
		if _hit < 0.0:
			flash_hit = false
			flash_sec = FLASH_SEC
			marks.append(-1)
		_hit = -1.0
	marker = _time / length_sec


func _press() -> void:
	## The repetition's one press: in the zone it counts at once, out of it it is the miss.
	_hit = score_at(_time)
	flash_hit = _hit > 0.0
	flash_sec = FLASH_SEC
	if flash_hit:
		scores.append(_hit)
		marks.append(1)
	else:
		marks.append(-1)


func pressed(pad: Dictionary) -> bool:
	## The exercise's command is down.
	match kind:
		STICK:
			return float(pad.get("stick", 0.0)) >= STICK_DOWN
		TRIGGER:
			return bool(pad.get("r2", false))
		BOTH:
			return bool(pad.get("l2", false)) and bool(pad.get("r2", false))
	return bool(pad.get("cross", false))


func score_at(time_sec: float) -> float:
	## 1 at the peak, 0 from the edge of the window on. Example: score_at(peak) -> 1.0
	var off: float = absf(time_sec - peak * length_sec)
	var perfect: float = minf(PERFECT_SEC, window_sec() * 0.25)
	return 1.0 - clampf((off - perfect) / (window_sec() - perfect), 0.0, 1.0)


func pace() -> float:
	## How fast the clip runs: slower after a missed repetition.
	return MISS_PACE if _slow else 1.0


func clip_position() -> float:
	## Where the exercise's clip stands now, in seconds.
	return minf(_time, length_sec - 0.01)


func finished() -> bool:
	return (scores.size() >= REPS and _hit < 0.0) or attempts >= ATTEMPTS


func grade() -> float:
	## Mean of the exercise's REPS, 0..1; one that did not count is 0, and every miss is
	## one more to divide by. Example: 6 perfect with 3 misses -> 0.67
	var total: float = 0.0
	for score: float in scores:
		total += score
	return total / maxi(REPS, marks.size())
