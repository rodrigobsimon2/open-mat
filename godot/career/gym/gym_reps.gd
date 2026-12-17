class_name GymReps
extends RefCounted
## The repetitions of one exercise of the strength gym, each kind with its own command
## (operator 17/12/2026: "sempre R2 e mesmo assim não funciona", then "um comando por
## exercício"). The body only moves with the pad; a repetition counts when it is done:
##   STICK     RS ↓ lowers him and RS ↑ brings him up (squat); the grade is not rushing.
##   TRIGGERS  L2 lowers, R2 raises, one after the other (push-up); the grade is not
##             resting at either end.
##   BOTH      L2 + R2 together as the mark crosses the middle (snatch, high pull).
##   BEAT      ✕ at the top of every swing keeps it going (kettlebell swing).
## REPS, the windows and the paces are calibration.
## Example:
##   var reps: GymReps = GymReps.new(GymReps.STICK, 2.27, 0.95)
##   reps.step(1.0 / 60.0, {"stick": 1.0})  # he goes down
##   rig.anim_player.seek(reps.clip_position(), true)

const STICK: String = "stick"
const TRIGGERS: String = "triggers"
const BOTH: String = "both"
const BEAT: String = "beat"
const REPS: int = 6
const WINDOW_SEC: float = 0.6
## STICK: a repetition quicker than this loses grade in proportion.
const STEADY_SEC: float = 1.6
## TRIGGERS: rest at the two ends that costs nothing, and the rest that costs it all.
const REST_FREE_SEC: float = 0.4
const REST_WORST_SEC: float = 2.0
## BOTH: the mark goes across in this long, and the two triggers come this close.
const SWEEP_SEC: float = 0.9
const TOGETHER_SEC: float = 0.15
const SWEEP_ZONE: float = 0.22

var kind: String
var length_sec: float
## Where in the clip the repetition peaks, 0..1 (CareerTraining.EXERCISES).
var peak: float
var scores: PackedFloat32Array = []
## What the bar shows: the mark and the zone it should be in ([middle, half width]).
var marker: float = 0.0
var zone: Vector2 = Vector2(0.5, 0.1)
## STICK and TRIGGERS: 0 at the top, 0.5 at the bottom, 1 at the top again.
var _phase: float = 0.0
var _bottomed: bool = false
var _rep_sec: float = 0.0
var _rest_sec: float = 0.0
var _goal: float = 0.0
## BOTH and BEAT: the clip's own time, 0 at rest.
var _time: float = 0.0
var _playing: bool = false
var _pending: float = -1.0
var _sweep: float = 0.0
var _lone_sec: float = 0.0
var _armed: bool = true
var _cross_was: bool = false


func _init(command: String, clip_length_sec: float, peak_share: float) -> void:
	kind = command
	length_sec = clip_length_sec
	peak = peak_share


func step(delta: float, pad: Dictionary) -> void:
	## One tick of the pad: {"stick": RS down 0..1, "l2": bool, "r2": bool, "cross": bool}.
	if finished():
		return
	match kind:
		STICK:
			_stick(delta, clampf(float(pad.get("stick", 0.0)), 0.0, 1.0))
		TRIGGERS:
			_triggers(delta, bool(pad.get("l2", false)), bool(pad.get("r2", false)))
		BOTH:
			_both(delta, bool(pad.get("l2", false)), bool(pad.get("r2", false)))
		BEAT:
			var cross: bool = bool(pad.get("cross", false))
			_beat(delta, cross and not _cross_was)
			_cross_was = cross


func clip_position() -> float:
	## Where the exercise's clip stands now, in seconds.
	if kind in [BOTH, BEAT]:
		return minf(_time, length_sec - 0.01)
	return fposmod(peak + _phase, 1.0) * length_sec


func finished() -> bool:
	return scores.size() >= REPS


func grade() -> float:
	## Mean of the repetitions, 0..1 (0 before the first).
	var total: float = 0.0
	for score: float in scores:
		total += score
	return total / maxi(scores.size(), 1)


func _stick(delta: float, depth: float) -> void:
	if _bottomed or depth > 0.05:
		_rep_sec += delta
	marker = depth
	zone = Vector2(0.05, 0.05) if _bottomed else Vector2(0.95, 0.05)
	if not _bottomed:
		_phase = 0.5 * depth
		_bottomed = depth >= 0.9
		return
	_phase = 1.0 - 0.5 * depth
	if depth <= 0.1:
		scores.append(clampf(_rep_sec / STEADY_SEC, 0.0, 1.0))
		_bottomed = false
		_rep_sec = 0.0
		_phase = 0.0


func _triggers(delta: float, l2: bool, r2: bool) -> void:
	var at_top: bool = is_zero_approx(_phase)
	var at_bottom: bool = is_equal_approx(_phase, 0.5)
	marker = 1.0 - absf(_phase - 0.5) * 2.0
	zone = Vector2(0.95, 0.05) if _phase < 0.5 else Vector2(0.05, 0.05)
	if at_top and _goal <= 0.0:
		if l2 and not r2:
			_goal = 0.5
		return
	if at_bottom and _goal <= 0.5:
		_rest_sec += delta
		if r2 and not l2:
			_goal = 1.0
		return
	_phase = minf(_phase + delta / length_sec, _goal)
	if _phase >= 1.0:
		scores.append(1.0 - clampf((_rest_sec - REST_FREE_SEC) / (REST_WORST_SEC - REST_FREE_SEC), 0.0, 1.0))
		_phase = 0.0
		_goal = 0.0
		_rest_sec = 0.0


func _both(delta: float, l2: bool, r2: bool) -> void:
	zone = Vector2(0.5, SWEEP_ZONE)
	if _playing:
		_play_through(delta)
		return
	_sweep += delta
	marker = pingpong(_sweep / SWEEP_SEC, 1.0)
	if not l2 and not r2:
		_armed = true
		_lone_sec = 0.0
	elif l2 != r2:
		_lone_sec += delta
	elif _armed:
		_armed = false
		var aim: float = 1.0 - clampf((absf(marker - 0.5) - SWEEP_ZONE * 0.5) / (0.5 - SWEEP_ZONE * 0.5), 0.0, 1.0)
		_pending = aim * (1.0 if _lone_sec <= TOGETHER_SEC else 0.5)
		_playing = true


func _beat(delta: float, pressed: bool) -> void:
	marker = _time / length_sec
	zone = Vector2(peak, WINDOW_SEC / length_sec)
	if not _playing:
		_playing = pressed  # the first ✕ only starts the swing
		_pending = -1.0
		return
	if pressed and _pending < 0.0:
		_pending = 1.0 - clampf((absf(_time - peak * length_sec) - 0.1) / WINDOW_SEC, 0.0, 1.0)
	_time += delta
	if _time < length_sec:
		return
	_time = 0.0
	if _pending < 0.0:
		_playing = false  # nobody fed it: the swing dies
		return
	scores.append(_pending)
	_pending = -1.0


func _play_through(delta: float) -> void:
	_time += delta
	if _time < length_sec:
		return
	_time = 0.0
	_playing = false
	_sweep = 0.0
	scores.append(_pending)
