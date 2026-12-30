class_name FarRaiseView
extends RefCounted
## The arm raise of the IBJJF and of the ADCC, filmed from the edge of the mat: the three of the line from
## head to foot, a little from the winner's side. Ours (operator 30/12/2026: "o braço erguido da ibjjf e
## adcc tem que ter a câmera mais afastada"): the original films it a metre from the winner's face.
## Example: FarRaiseView.at(0.0, Vector3(0.4, 0, 0), 1.0) -> [position, target, lens in degrees]

## It closes in as slowly as the original's own announcement does (group 430: 3.4 to 3.0 m in 10 s).
const FROM_M: float = 5.0
const TO_M: float = 4.6
const CLOSING_SEC: float = 10.0
const SIDE_DEG: float = 24.0
const HEIGHT_M: float = 1.5
const AIM_HEIGHT_M: float = 1.2
const LENS_DEG: float = 38.0
## The picture follows the middle of the two this fast.
const AIM_RESPONSE: float = 1.5


static func at(sec: float, middle: Vector3, height: float) -> Array:
	## As CutsceneShot.camera_at, around a spot on the floor, for a winner `height` times as tall as the
	## original's body.
	var far: float = lerpf(FROM_M, TO_M, clampf(sec / CLOSING_SEC, 0.0, 1.0)) * height
	var from: Vector3 = Vector3(0.0, HEIGHT_M * height, far).rotated(
		Vector3.UP, deg_to_rad(SIDE_DEG)
	)
	return [middle + from, middle + Vector3(0.0, AIM_HEIGHT_M * height, 0.0), LENS_DEG]


static func followed(middle: Vector3, winner: Vector3, referee: Vector3, delta: float) -> Vector3:
	## Where the picture is centred next. Example: followed(Vector3.ZERO, right, right, INF) -> right
	var goal: Vector3 = (winner + referee) * 0.5
	return middle.lerp(Vector3(goal.x, 0.0, goal.z), 1.0 - exp(-AIM_RESPONSE * delta))
