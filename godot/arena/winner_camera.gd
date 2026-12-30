class_name WinnerCamera
extends Camera3D
## The camera of the wait after the original's scenes: it stands to the side of the winner,
## a little towards the other fighter, and keeps the winner in the middle.
## Ours: the original's cameras belong to its scenes (CutsceneStage).
## Example:
##   var camera: WinnerCamera = WinnerCamera.create(ceremony)
##   camera.frame(winner, loser)

## 3.9 m and aimed between the two: at 3.4 m on the winner alone the other
## fighter stood outside the frame (capture 29/11/2026).
const DISTANCE_M: float = 3.9
const TOWARDS_OTHER_AIM: float = 0.35
const TOWARDS_OTHER_M: float = 1.3
const HEIGHT_M: float = 1.45
const AIM_HEIGHT_M: float = 1.15
const LENS_DEG: float = 40.0
const AIM_RESPONSE: float = 4.0

var _winner: FighterRig
var _other: FighterRig
var _aim: Vector3 = Vector3.ZERO


static func create(parent: Node) -> WinnerCamera:
	var camera: WinnerCamera = WinnerCamera.new()
	camera.name = "WinnerCamera"
	camera.fov = LENS_DEG
	parent.add_child(camera)
	camera.set_physics_process(false)
	return camera


static func spot(winner: Vector3, other: Vector3, avoid: Vector3) -> Vector3:
	## Beside the line between the two, towards the other fighter, on the side
	## away from `avoid` (the referee, who stood in front of the lens).
	## Example: spot(Vector3.ZERO, Vector3(2, 0, 0), Vector3(1, 0, -1)) -> (1.3, 1.45, 3.9)
	var along: Vector3 = Vector3(other.x - winner.x, 0.0, other.z - winner.z)
	along = along.normalized() if along.length() > 0.05 else Vector3.RIGHT
	var beside: Vector3 = Vector3(-along.z, 0.0, along.x)
	if (avoid - winner).dot(beside) > 0.0:
		beside = -beside
	var floor_spot: Vector3 = Vector3(winner.x, 0.0, winner.z) + beside * DISTANCE_M
	return floor_spot + along * TOWARDS_OTHER_M + Vector3(0.0, HEIGHT_M, 0.0)


func frame(winner: FighterRig, other: FighterRig, avoid: Vector3) -> void:
	_winner = winner
	_other = other
	global_position = spot(
		winner.get_pelvis_world_position(), other.get_pelvis_world_position(), avoid
	)
	_aim = _target()
	look_at(_aim)
	current = true
	set_physics_process(true)


func release() -> void:
	_winner = null
	set_physics_process(false)


func _physics_process(delta: float) -> void:
	if _winner == null or not is_instance_valid(_winner):
		return
	_aim = _aim.lerp(_target(), 1.0 - exp(-AIM_RESPONSE * delta))
	look_at(_aim)


func _target() -> Vector3:
	var pelvis: Vector3 = _winner.get_pelvis_world_position()
	if _other != null and is_instance_valid(_other):
		pelvis = pelvis.lerp(_other.get_pelvis_world_position(), TOWARDS_OTHER_AIM)
	return Vector3(pelvis.x, AIM_HEIGHT_M, pelvis.z)
