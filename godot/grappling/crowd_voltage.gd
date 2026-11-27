class_name CrowdVoltage
extends RefCounted
## The crowd's excitement meter ("voltage", director 0x82bdf430, docs/torcida.md)
## and the seated-crowd state it selects (14 states, 0x82d5f280).
## Decoded: reaction types 0..9 from sys/voltage; types 0/1 set the meter to the
## per-type value, 8/9 start a hold (900/1000 frames in the code), the others add
## the per-type value (sys/voltage table at 0xec: 0, 1000, -5, -10, -15, 2, 10,
## 20, 30, 30). Prototype (not decoded): the 0..100 scale, the decay, the meter ->
## idle-state bands and which state each reaction plays.
## Example: var v := CrowdVoltage.new(); v.react(CrowdVoltage.BIG); v.idle_state()

enum { RESET = 0, MAX = 1, SMALL = 5, MEDIUM = 6, BIG = 7, FINISH = 9 }

const TYPE_VALUES: PackedInt32Array = [0, 1000, -5, -10, -15, 2, 10, 20, 30, 30]
const HOLD_SECONDS: Dictionary = {8: 15.0, 9: 1000.0 / 60.0}
const TOP: float = 100.0
const BASELINE: float = 10.0
const DECAY_PER_SECOND: float = 1.5
## Seated idle states from calm to excited (measured motion: x001 < x041 < x011 < x021 < x031).
const IDLE_LADDER: PackedInt32Array = [1, 0, 2, 3, 4]
const IDLE_BANDS: PackedFloat32Array = [15.0, 35.0, 55.0, 75.0]
## Short one-shot reactions (cols 6/10/11, ~2 s) and the finish states
## (6/8 mix standing X clips; 13 = x071, the strongest seated clip).
const REACTION_STATES: Dictionary = {SMALL: 7, MEDIUM: 10, BIG: 11}
const FINISH_STATES: PackedInt32Array = [6, 8, 13]

var value: float = BASELINE
var hold_left: float = 0.0


func react(kind: int) -> void:
	if kind == RESET or kind == MAX:
		value = clampf(TYPE_VALUES[kind], 0.0, TOP)
		hold_left = 0.0
	elif HOLD_SECONDS.has(kind):
		value = TOP
		hold_left = float(HOLD_SECONDS[kind])
	elif kind >= 0 and kind < TYPE_VALUES.size():
		value = clampf(value + TYPE_VALUES[kind], 0.0, TOP)


func advance(delta: float) -> void:
	if hold_left > 0.0:
		hold_left = maxf(0.0, hold_left - delta)
		return
	value = move_toward(value, BASELINE, DECAY_PER_SECOND * delta)


func celebrating() -> bool:
	return hold_left > 0.0


func idle_state() -> int:
	var band: int = 0
	while band < IDLE_BANDS.size() and value >= IDLE_BANDS[band]:
		band += 1
	return IDLE_LADDER[band]


static func reaction_state(kind: int) -> int:
	return int(REACTION_STATES.get(kind, -1))


static func kind_for_transition(previous: String, current: String) -> int:
	## Arena state change -> reaction type (prototype: the 9001..9059 ids are not decoded).
	if current.begins_with("SUBMIT_"):
		return BIG
	var was_standing: bool = (
		not previous.begins_with("GROUND_") and not previous.begins_with("SUBMIT_")
	)
	if was_standing and current.begins_with("GROUND_"):
		return MEDIUM
	return SMALL
