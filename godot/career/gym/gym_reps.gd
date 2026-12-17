class_name GymReps
extends RefCounted
## The repetitions of one exercise of the strength gym (operator 16/12/2026: "uma
## dinâmica parecida com a 2K"): the clip repeats and the athlete lets R2 go at the top
## of each repetition. A release is worth 1 at the top and 0 from WINDOW_SEC away; a
## repetition with no release is worth 0. REPS and WINDOW_SEC are calibration.
## Example:
##   var reps: GymReps = GymReps.new(2.27, 0.95)
##   reps.release(2.10)  # -> 0.83
##   reps.rep_done()

const REPS: int = 8
const WINDOW_SEC: float = 0.35

var length_sec: float
## Where in the clip the repetition peaks, 0..1 (CareerTraining.EXERCISES).
var peak: float
var scores: PackedFloat32Array = []
var _released: bool = false


func _init(clip_length_sec: float, peak_share: float) -> void:
	length_sec = clip_length_sec
	peak = peak_share


func release(position_sec: float) -> float:
	## R2 let go at this moment of the clip: scores the repetition once.
	if _released or finished():
		return 0.0
	_released = true
	var away: float = absf(fposmod(position_sec / length_sec - peak + 0.5, 1.0) - 0.5) * length_sec
	scores.append(clampf(1.0 - away / WINDOW_SEC, 0.0, 1.0))
	return scores[-1]


func rep_done() -> void:
	## The clip came round: a repetition nobody released counts as missed.
	if finished():
		return
	if not _released:
		scores.append(0.0)
	_released = false


func finished() -> bool:
	return scores.size() >= REPS and not _released


func grade() -> float:
	## Mean of the repetitions, 0..1 (0 before the first).
	var total: float = 0.0
	for score: float in scores:
		total += score
	return total / maxi(scores.size(), 1)
