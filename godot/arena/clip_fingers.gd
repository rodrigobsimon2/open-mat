class_name ClipFingers
extends RefCounted
## Finger turns of a clip that keys the fingers itself: the ground clips of EA Sports UFC (mobile,
## 2014), and the original's cutscenes (CutsceneShot). Its other clips key none and name a pose
## instead (HandPoses).
## Example: ClipFingers.new(rig.skeleton).at(animation, ["Bip L Finger1"], 0.5, false)

var _skeleton: Skeleton3D
## Which local axis the mirror turns over, found from the two hands at rest.
var _flipped: Vector3
## Animation -> {bone name: track}.
var _tracks: Dictionary = {}


func _init(skeleton: Skeleton3D) -> void:
	_skeleton = skeleton
	_flipped = _mirror_axis(skeleton)


static func keyed(clip: String) -> bool:
	return UfcGround.is_own(clip.get_file()) or CutsceneShot.is_scene_clip(clip)


func at(animation: Animation, bones: Array[String], time: float, mirrored: bool) -> Array[Quaternion]:
	## The local turn of each bone at `time`; mirrored, the other hand's, turned over.
	var turns: Array[Quaternion] = []
	var tracks: Dictionary = _tracks_of(animation)
	for bone: String in bones:
		var source: String = other_hand(bone) if mirrored else bone
		if not tracks.has(source):
			return []
		var turn: Quaternion = animation.rotation_track_interpolate(tracks[source], time)
		turns.append(mirror(turn, _flipped) if mirrored else turn)
	return turns


static func other_hand(bone: String) -> String:
	## other_hand("Bip L Finger1") -> "Bip R Finger1"
	return bone.replace(" L ", " R ") if " L " in bone else bone.replace(" R ", " L ")


static func mirror(turn: Quaternion, axis: Vector3) -> Quaternion:
	## The turn seen in a mirror across `axis`: only the turn about that axis keeps its sense.
	var sign: Vector3 = axis * 2.0 - Vector3.ONE
	return Quaternion(turn.x * sign.x, turn.y * sign.y, turn.z * sign.z, turn.w)


func _tracks_of(animation: Animation) -> Dictionary:
	if not _tracks.has(animation):
		var found: Dictionary = {}
		for track: int in animation.get_track_count():
			if animation.track_get_type(track) == Animation.TYPE_ROTATION_3D:
				found[String(animation.track_get_path(track).get_subname(0))] = track
		_tracks[animation] = found
	return _tracks[animation]


static func _mirror_axis(skeleton: Skeleton3D) -> Vector3:
	var best: Vector3 = Vector3.RIGHT
	var least: float = INF
	for axis: Vector3 in [Vector3.RIGHT, Vector3.UP, Vector3.BACK]:
		var error: float = 0.0
		for finger: String in HandPoses.FINGER_BONES:
			var left: Quaternion = _rest(skeleton, "Bip L " + finger)
			error += mirror(left, axis).angle_to(_rest(skeleton, "Bip R " + finger))
		if error < least:
			least = error
			best = axis
	return best


static func _rest(skeleton: Skeleton3D, bone: String) -> Quaternion:
	var index: int = skeleton.find_bone(bone)
	return skeleton.get_bone_rest(index).basis.get_rotation_quaternion() if index >= 0 else Quaternion.IDENTITY
