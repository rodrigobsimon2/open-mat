class_name PostBoutHandshake
extends RefCounted
## The end of the bout (operator, 09/12/2026: "só ao final da luta eles se
## cumprimentam"): once the celebration is over the two fighters meet face
## to face and shake hands (Mixamo Shaking Hands 1 and 2), then wait, the
## winner in Happy Idle and the other in Idle. Nobody sits on the mat.
## Example: var shake := PostBoutHandshake.begin(winner, loser, false)

## The winner plays the first clip, the other the second. Each steps 0.23 m in and
## reaches 0.43 m past his pelvis, so their right hands meet 1.5-2.1 s in
## when they start 1.31 m apart, face to face (measured on the CAF rig).
const CLIPS: PackedStringArray = ["MX_SHAKE_HANDS_1", "MX_SHAKE_HANDS_2"]
const OFFSET_M: float = 0.655
const BLEND_SEC: float = 0.6

var winner: FighterRig
var loser: FighterRig
var draw: bool = false
var shaking: bool = true


static func begin(won: FighterRig, other: FighterRig, is_draw: bool) -> PostBoutHandshake:
	var shake: PostBoutHandshake = PostBoutHandshake.new()
	shake.winner = won
	shake.loser = other
	shake.draw = is_draw
	var a: Vector3 = won.get_pelvis_world_position()
	var b: Vector3 = other.get_pelvis_world_position()
	var middle: Vector2 = Vector2(a.x + b.x, a.z + b.z) * 0.5
	var axis: Vector2 = Vector2(b.x - a.x, b.z - a.z).normalized() if Vector2(b.x - a.x, b.z - a.z).length() > 0.1 else Vector2.RIGHT
	_meet(won, middle - axis * OFFSET_M, axis, CLIPS[0])
	_meet(other, middle + axis * OFFSET_M, -axis, CLIPS[1])
	return shake


func advance() -> void:
	## Into the wait when both have finished the handshake.
	if not shaking:
		return
	for rig: FighterRig in [winner, loser]:
		if rig.current_position() < rig.anim_player.current_animation_length - 0.05:
			return
	shaking = false
	PostBoutClips.settle(winner, draw)
	PostBoutClips.settle(loser, true)


static func _meet(rig: FighterRig, spot: Vector2, facing: Vector2, clip: String) -> void:
	## Walk-free cut to the meeting spot, blended from the pose on screen.
	MixamoMotion.install(rig)
	var visible: Array[Transform3D] = rig.snapshot_world_pose()
	rig.global_transform = Transform3D(Basis(Vector3.UP, atan2(facing.x, facing.y)), Vector3(spot.x, rig.global_position.y, spot.y))
	rig.crossfade_to(clip, false, 0.0)
	rig.anim_player.seek(0.0, true)
	var bip: Vector3 = rig.get_bip_world_position()
	rig.global_position += Vector3(spot.x - bip.x, 0.0, spot.y - bip.z)
	rig.blend_from_world(visible, BLEND_SEC)
