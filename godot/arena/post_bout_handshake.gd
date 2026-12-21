class_name PostBoutHandshake
extends RefCounted
## The end of the bout (operator, 09/12/2026: "só ao final da luta eles se
## cumprimentam"): after the announcement the two fighters walk to each
## other (Mixamo Walking; they were cut to the meeting spot and blended, which
## dragged them over the mat, operator 13/12/2026: "ao invés deles irem
## caminhando um até o outro eles são simplesmente arrastados"), shake hands
## face to face (Mixamo Shaking Hands 1 and 2), then wait, the winner in Happy
## Idle and the other in Idle. Nobody sits on the mat.
## Example:
##   var shake := PostBoutHandshake.begin(winner, loser, false)
##   shake.advance(delta)  # every physics frame

## At contact the two right palms drift about 8 cm sideways in total.
## Offset the feet first and close the remaining gap with the elbows.
const CLIPS: PackedStringArray = ["MX_SHAKE_HANDS_1", "MX_SHAKE_HANDS_2"]
const OFFSET_M: float = 0.685
const RIGHT_STEP_M: float = 0.06
const BLEND_SEC: float = 0.3
const WALK_CLIP: String = "MX_WALK"
const IDLE_CLIP: String = "MX_IDLE"
const TURN_RAD_PER_SEC: float = 6.0
## Close enough to the spot, and turned enough to the other, to start the handshake.
const ARRIVED_M: float = 0.03
const FACING_RAD: float = 0.05
const WALK_TIMEOUT_SEC: float = 6.0

var winner: FighterRig
var loser: FighterRig
var draw: bool = false
var shaking: bool = true
## They are still walking to each other.
var walking: bool = true
## Seconds walking: past WALK_TIMEOUT_SEC they shake hands from where they are (operator
## 20/12/2026: "as vezes os bonecos travam").
var _grip := GymGrip.new()
var _walked_sec: float = 0.0
var _spots: Array[Vector2] = []
var _facings: Array[Vector2] = []


static func begin(won: FighterRig, other: FighterRig, is_draw: bool) -> PostBoutHandshake:
	var shake: PostBoutHandshake = PostBoutHandshake.new()
	shake.winner = won
	shake.loser = other
	shake.draw = is_draw
	var a: Vector3 = won.get_pelvis_world_position()
	var b: Vector3 = other.get_pelvis_world_position()
	var middle: Vector2 = Vector2(a.x + b.x, a.z + b.z) * 0.5
	var axis: Vector2 = Vector2(b.x - a.x, b.z - a.z).normalized() if Vector2(b.x - a.x, b.z - a.z).length() > 0.1 else Vector2.RIGHT
	var side: Vector2 = Vector2(-axis.y, axis.x) * RIGHT_STEP_M  # the winner's right
	shake._spots = [middle - axis * OFFSET_M + side, middle + axis * OFFSET_M - side]
	shake._facings = [axis, -axis]
	for rig: FighterRig in [won, other]:
		MixamoMotion.install(rig)
		rig.crossfade_to(WALK_CLIP, true, BLEND_SEC)
	return shake


func advance(delta: float = 1.0 / 60.0) -> void:
	## One frame: the walk to each other, the handshake when both are there, and the wait
	## when both have finished it.
	if walking:
		var winner_there: bool = _walk(winner, _spots[0], _facings[0], delta)
		var loser_there: bool = _walk(loser, _spots[1], _facings[1], delta)
		_walked_sec += delta
		if (winner_there and loser_there) or _walked_sec >= WALK_TIMEOUT_SEC:
			walking = false
			_meet(winner, _spots[0], _facings[0], CLIPS[0])
			_meet(loser, _spots[1], _facings[1], CLIPS[1])
		return
	if not shaking:
		return
	_align_palms()
	for rig: FighterRig in [winner, loser]:
		if rig.current_position() < rig.anim_player.current_animation_length - 0.05:
			return
	shaking = false
	PostBoutClips.settle(winner, draw)
	PostBoutClips.settle(loser, true)


static func _walk(rig: FighterRig, spot: Vector2, facing: Vector2, delta: float, wait_clip: String = IDLE_CLIP) -> bool:
	## A step toward his spot, then the turn to the other; true once he stands there, turned.
	var bip: Vector3 = rig.get_bip_world_position()
	var gap: Vector2 = spot - Vector2(bip.x, bip.z)
	var there: bool = gap.length() < ARRIVED_M
	var wanted: float = atan2(facing.x, facing.y) if there else atan2(gap.x, gap.y)
	var yaw: float = rotate_toward(rig.global_rotation.y, wanted, TURN_RAD_PER_SEC * delta)
	rig.global_rotation = Vector3(0.0, yaw, 0.0)
	rig.play_clip(wait_clip if there else WALK_CLIP, true, BLEND_SEC)
	if there:
		return absf(angle_difference(yaw, wanted)) < FACING_RAD
	var step: Vector2 = gap.limit_length(MixamoMotion.WALK_SPEED_M_S * delta)
	rig.global_position += Vector3(step.x, 0.0, step.y)
	return false


static func _meet(rig: FighterRig, spot: Vector2, facing: Vector2, clip: String) -> void:
	## The handshake from his spot, blended from the pose on screen.
	MixamoMotion.install(rig)
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	rig.global_transform = Transform3D(Basis(Vector3.UP, atan2(facing.x, facing.y)), Vector3(spot.x, rig.global_position.y, spot.y))
	rig.crossfade_to(clip, false, 0.0)
	rig.anim_player.seek(0.0, true)
	var bip: Vector3 = rig.get_bip_world_position()
	rig.global_position += Vector3(spot.x - bip.x, 0.0, spot.y - bip.z)
	rig.blend_from_world(visible, BLEND_SEC)


func _align_palms() -> void:
	# The rigs resample their arms every frame. Ease into contact only while
	# both clips extend the hand, leaving approach and release untouched.
	_grip._limbs._turned.clear()
	var t := winner.current_position()
	var weight := smoothstep(1.2, 1.5, t) * (1.0 - smoothstep(2.1, 2.45, t))
	if weight <= 0.0:
		return
	var right := winner.global_basis * Vector3.LEFT
	var delta := palm(loser) - palm(winner) + right * 0.035
	var offset := delta.limit_length(0.24) * (0.5 * weight)
	_grip._reach(winner, GymGrip.ARM_CHAINS["R"], offset)
	_grip._reach(loser, GymGrip.ARM_CHAINS["R"], -offset)


static func palm(rig: FighterRig) -> Vector3:
	# An open hand grips between the wrist and the middle knuckle.
	return rig.get_bone_world_position("Bip R Hand").lerp(rig.get_bone_world_position("Bip R Finger2"), 0.65)
