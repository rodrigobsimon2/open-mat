class_name StaffRoutine
extends Node
## Somebody training in a room goes through a routine instead of one clip for ever
## (operator 18/12/2026: "tem um cara fazendo flexões eternamente, faça ele parar,
## levantar e fazer outros exercícios ou alongar", "tem um que só fica alongando também").
## Steps are [clip, seconds]; 0 seconds plays the clip once to its end. From one clip to
## the next the rig moves by the pelvis' difference (GymGrip.shift_to), as the athlete's
## own exercises do, and each round starts again from where he was posted. VenueStaff
## poses him; this only changes the clip. The durations are calibration.
## Example: StaffRoutine.give(room, rig, [["MX_PUSH_UP", 12.0], ["MX_PUSH_UP_END", 0.0]])

const BLEND_SEC: float = 0.4

var rig: FighterRig
var steps: Array = []
var index: int = -1
var left_sec: float = 0.0
var _home: Vector3
var _slide_per_sec: Vector3 = Vector3.ZERO
var _slide_left: float = 0.0


static func give(parent: Node, who: FighterRig, routine: Array, first: int = 0) -> StaffRoutine:
	## `first`: the step he starts on, so two people are not in step.
	var node: StaffRoutine = StaffRoutine.new()
	node.rig = who
	node.steps = routine.filter(func(step: Array) -> bool: return who.has_clip(step[0]))
	node._home = who.position
	node.index = first - 1
	parent.add_child(node)
	return node


func _physics_process(delta: float) -> void:
	advance(delta)


func advance(delta: float) -> void:
	## One tick: the slide of the last change, and the next step when this one is over.
	if steps.is_empty():
		return
	var slid: float = minf(delta, _slide_left)
	_slide_left -= slid
	rig.position += _slide_per_sec * slid
	left_sec -= delta
	if left_sec <= 0.0:
		_next()


func _next() -> void:
	index = (index + 1) % steps.size()
	var clip: String = steps[index][0]
	var seconds: float = steps[index][1]
	var shift: Vector3 = GymGrip.shift_to(rig, clip)
	# A round over, he is back where he was posted: the clips' ways never add up.
	var to: Vector3 = _home if index == 0 else rig.position + Vector3(shift.x, 0.0, shift.z)
	_slide_per_sec = (to - rig.position) / BLEND_SEC
	_slide_left = BLEND_SEC
	rig.play_clip(clip, seconds > 0.0, BLEND_SEC)
	left_sec = seconds if seconds > 0.0 else rig.anim_player.get_animation(clip).length
