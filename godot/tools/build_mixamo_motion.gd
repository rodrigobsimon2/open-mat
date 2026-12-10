extends SceneTree
## Retargets Mixamo clips (inputs/mixamo, operator 09/12/2026: "para animações
## pode utilizar as do mixamo") onto the CAF skeleton of FighterRig and saves
## them as an ExtraMotion library (res://assets/motion_extra/mixamo.res + .json).
##
## Each mapped CAF bone takes the world rotation of its Mixamo bone measured
## from a reference pose: C(t) = M(t) * M_rest^-1 * A^-1 * C_rest, where A
## turns the Mixamo rest frame of the bone onto the CAF rest frame (bone
## direction, plus a side axis on pelvis, chest and hands). Mixamo stands in
## T-pose and the CAF rest is different, so A is what keeps the arms from
## inheriting the rest difference. The Bip root takes the hip translation
## scaled by hip height; walking clips lose their forward travel (the walker
## moves the body) and the manifest records their speed.
## Example: godot --headless --path godot -s tools/build_mixamo_motion.gd

const SOURCE_DIR: String = "../inputs/mixamo/"
const OUTPUT: String = "res://assets/motion_extra/mixamo.res"
## Clip name in the library -> [Mixamo file, loops, strips travel, frozen at
## this second (optional: a one-frame pose taken from the clip)].
const CLIPS: Dictionary = {
	"MX_WALK": ["Walking.fbx", true, true],
	"MX_IDLE": ["Idle.fbx", true, false],
	"MX_HAPPY_IDLE": ["Happy Idle.fbx", true, false],
	# Corner coaches in their chairs (operator 09/12/2026: they cheered like the crowd).
	# "Male Sitting Pose" and "Standing Up" sit on the floor: the chair pose is
	# the calm lean of Sitting Angry (hand on the knee, 0.5 s).
	"MX_SIT": ["Sitting Angry.fbx", true, false, 0.5],
	"MX_SIT_YELL": ["Sitting Yell.fbx", false, false],
	"MX_SIT_ANGRY": ["Sitting Angry.fbx", false, false],
	# On the mat (operator 09/12/2026): the bow before stepping on the mat and
	# the handshake at the end of the bout.
	"MX_BOW_FORMAL": ["Quick Formal Bow.fbx", false, false],
	"MX_BOW_INFORMAL": ["Quick Informal Bow.fbx", false, false],
	"MX_SHAKE_HANDS_1": ["Shaking Hands 1.fbx", false, false],
	"MX_SHAKE_HANDS_2": ["Shaking Hands 2.fbx", false, false],
}
const FPS: float = 30.0
const SIDES: Dictionary = {"Left": "L", "Right": "R"}
const FINGERS: Dictionary = {"Thumb": "0", "Index": "1", "Middle": "2", "Ring": "3", "Pinky": "4"}

var _map: Dictionary = {}


func _initialize() -> void:
	_map = bone_map()
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, "face_01", {})
	var caf: Skeleton3D = rig.find_children("*", "Skeleton3D", true, false)[0]
	var library: AnimationLibrary = AnimationLibrary.new()
	var manifest: Dictionary = {"events": {}, "speeds": {}}
	for clip: String in CLIPS:
		var spec: Array = CLIPS[clip]
		var frozen: float = float(spec[3]) if spec.size() > 3 else -1.0
		var result: Dictionary = _retarget(caf, SOURCE_DIR + str(spec[0]), bool(spec[1]), bool(spec[2]), frozen)
		if result.is_empty():
			quit(1)
			return
		library.add_animation(clip, result["animation"])
		manifest["speeds"][clip] = result["speed"]
		print("%s: %.2f s, %.2f m/s" % [clip, (result["animation"] as Animation).length, result["speed"]])
	ResourceSaver.save(library, OUTPUT)
	var file: FileAccess = FileAccess.open(OUTPUT.get_basename() + ".json", FileAccess.WRITE)
	file.store_string(JSON.stringify(manifest, "\t"))
	quit()


## Mixamo bone suffix -> CAF bone name (CAF names are cut at 15 letters).
static func bone_map() -> Dictionary:
	var map: Dictionary = {
		"Hips": "Bip Pelvis", "Spine": "Bip Spine", "Spine1": "Bip Spine1", "Spine2": "Bip Spine2",
		"Neck": "Bip Neck", "Head": "Bip Head",
	}
	for side: String in SIDES:
		var s: String = SIDES[side]
		map[side + "Shoulder"] = "Bip %s Clavicle" % s
		map[side + "Arm"] = "Bip %s UpperArm" % s
		map[side + "ForeArm"] = "Bip %s Forearm" % s
		map[side + "Hand"] = "Bip %s Hand" % s
		map[side + "UpLeg"] = "Bip %s Thigh" % s
		map[side + "Leg"] = "Bip %s Calf" % s
		map[side + "Foot"] = "Bip %s Foot" % s
		map[side + "ToeBase"] = "Bip %s Toe0" % s
		for finger: String in FINGERS:
			var digit: String = FINGERS[finger]
			map["%sHand%s1" % [side, finger]] = "Bip %s Finger%s" % [s, digit]
			map["%sHand%s2" % [side, finger]] = "Bip %s Finger%s1" % [s, digit]
			map["%sHand%s3" % [side, finger]] = "Bip %s Finger%s2" % [s, digit]
	return map


func _retarget(caf: Skeleton3D, path: String, loops: bool, strip_travel: bool, frozen: float = -1.0) -> Dictionary:
	var source: Node = _load_fbx(path)
	if source == null:
		return {}
	var mix: Skeleton3D = source.find_children("*", "Skeleton3D", true, false)[0]
	var player: AnimationPlayer = source.find_children("*", "AnimationPlayer", true, false)[0]
	var take: StringName = player.get_animation_list()[0]
	var length: float = player.get_animation(take).length
	var pairs: Dictionary = _pairs(mix, caf)
	var align: Dictionary = _alignments(mix, caf, pairs)
	var frames: int = 1 if frozen >= 0.0 else int(round(length * FPS))
	var hip_scale: float = _hip_height(caf, "Bip Pelvis") / _hip_height(mix, _mix_name(mix, "Hips"))
	var animation: Animation = Animation.new()
	animation.length = frames / FPS
	animation.loop_mode = Animation.LOOP_LINEAR if loops else Animation.LOOP_NONE
	var tracks: Dictionary = _add_tracks(animation, caf, pairs)
	var hips: Array[Vector3] = []
	var feet: Array[float] = []
	var foot: int = mix.find_bone(_mix_name(mix, "LeftFoot"))
	root.add_child(source)
	for frame: int in range(frames + 1):
		player.play(take)
		player.seek(frozen if frozen >= 0.0 else frame / FPS, true)
		# Headless, get_bone_global_pose stays at the first frame: compose the
		# local poses instead.
		var posed: Array[Transform3D] = _global_poses(mix)
		hips.append(posed[mix.find_bone(_mix_name(mix, "Hips"))].origin)
		feet.append(posed[foot].origin.z - hips[hips.size() - 1].z)
		_key_frame(animation, tracks, posed, mix, caf, pairs, align, frame / FPS)
	var hips_rest: Vector3 = mix.get_bone_global_rest(mix.find_bone(_mix_name(mix, "Hips"))).origin
	var speed: float = _key_root(animation, caf, hips, hips_rest, hip_scale, strip_travel)
	if strip_travel and speed < 0.05:
		speed = _in_place_speed(feet, hip_scale, animation.length)
	source.queue_free()
	return {"animation": animation, "speed": speed}


func _load_fbx(path: String) -> Node:
	var document: FBXDocument = FBXDocument.new()
	var state: FBXState = FBXState.new()
	var absolute: String = ProjectSettings.globalize_path("res://").path_join(path).simplify_path()
	if document.append_from_file(absolute, state) != OK:
		push_error("Unreadable Mixamo FBX %s; expected an FBX with a mixamorig skeleton" % absolute)
		return null
	return document.generate_scene(state)


static func _mix_name(mix: Skeleton3D, suffix: String) -> String:
	for bone: int in mix.get_bone_count():
		var name: String = mix.get_bone_name(bone)
		if name.ends_with(":" + suffix) or name.ends_with("_" + suffix) or name == suffix:
			return name
	return ""


## Mixamo bone index -> CAF bone index for every mapped pair present in both.
func _pairs(mix: Skeleton3D, caf: Skeleton3D) -> Dictionary:
	var pairs: Dictionary = {}
	for suffix: String in _map:
		var m: int = mix.find_bone(_mix_name(mix, suffix))
		var c: int = caf.find_bone(_map[suffix])
		if m >= 0 and c >= 0:
			pairs[c] = m
	return pairs


## Upright in both rests (Mixamo T-pose, CAF rest): these copy the motion
## from rest, not the bone direction. Operator 09/12/2026 ("bonecos
## infláveis" walking and waiting): Mixamo's neck -> head and head -> skull
## top already lean ~16 degrees forward at rest while the CAF's are
## vertical, so copying their direction dropped the head 30 degrees in the
## Idle (13.5 in the source) and slumped the shoulders.
const AXIAL: PackedStringArray = ["Hips", "Spine", "Spine1", "Spine2", "Neck", "Head"]


## A per CAF bone: the rotation taking the Mixamo rest frame onto the CAF one.
func _alignments(mix: Skeleton3D, caf: Skeleton3D, pairs: Dictionary) -> Dictionary:
	var align: Dictionary = {}
	for c: int in pairs:
		var m: int = pairs[c]
		if _axial(mix.get_bone_name(m)):
			align[c] = Basis()
			continue
		var mix_frame: Array[Vector3] = _rest_frame(mix, m)
		var caf_frame: Array[Vector3] = _rest_frame(caf, c)
		align[c] = _frame_rotation(mix_frame, caf_frame)
	return align


static func _axial(mix_name: String) -> bool:
	for suffix: String in AXIAL:
		if mix_name.ends_with(":" + suffix) or mix_name.ends_with("_" + suffix) or mix_name == suffix:
			return true
	return false


## [direction to the first mapped child, side axis or ZERO] in skeleton space.
func _rest_frame(skeleton: Skeleton3D, bone: int) -> Array[Vector3]:
	var head: Vector3 = skeleton.get_bone_global_rest(bone).origin
	var tip: Vector3 = _tip(skeleton, bone)
	var side: Vector3 = Vector3.ZERO
	var name: String = skeleton.get_bone_name(bone)
	var pair: Array[String] = _side_pair(name)
	if not pair.is_empty():
		var a: int = _find_suffix(skeleton, pair[0])
		var b: int = _find_suffix(skeleton, pair[1])
		if a >= 0 and b >= 0:
			side = skeleton.get_bone_global_rest(a).origin - skeleton.get_bone_global_rest(b).origin
	return [(tip - head).normalized(), side.normalized()]


## Bones whose roll matters: [suffix or name toward +side, toward -side].
static func _side_pair(name: String) -> Array[String]:
	var mixamo: bool = name.contains("mixamorig")
	var pair: Array[String] = []
	if name.ends_with("Hips") or name == "Bip Pelvis":
		pair.assign(["LeftUpLeg", "RightUpLeg"] if mixamo else ["Bip L Thigh", "Bip R Thigh"])
	elif name.ends_with("Spine2"):
		pair.assign(["LeftArm", "RightArm"] if mixamo else ["Bip L UpperArm", "Bip R UpperArm"])
	elif mixamo and (name.ends_with("LeftHand") or name.ends_with("RightHand")):
		var side: String = "Left" if name.ends_with("LeftHand") else "Right"
		pair.assign([side + "HandIndex1", side + "HandPinky1"])
	elif name == "Bip L Hand" or name == "Bip R Hand":
		var s: String = name.substr(4, 1)
		pair.assign(["Bip %s Finger1" % s, "Bip %s Finger4" % s])
	return pair


static func _find_suffix(skeleton: Skeleton3D, name: String) -> int:
	var exact: int = skeleton.find_bone(name)
	if exact >= 0:
		return exact
	for bone: int in skeleton.get_bone_count():
		var bone_name: String = skeleton.get_bone_name(bone)
		if bone_name.ends_with(":" + name) or bone_name.ends_with("_" + name):
			return bone
	return -1


## Head of the child that continues the chain (middle finger for hands).
static func _tip(skeleton: Skeleton3D, bone: int) -> Vector3:
	var children: PackedInt32Array = skeleton.get_bone_children(bone)
	var best: int = -1
	var name: String = skeleton.get_bone_name(bone)
	for child: int in children:
		var child_name: String = skeleton.get_bone_name(child)
		if child_name.contains("Middle1") or child_name.ends_with("Finger2") or child_name.contains("Spine") or child_name.ends_with("Neck"):
			best = child
			break
		var is_chain: bool = child_name.begins_with("Bip") or child_name.contains("mixamorig")
		if best < 0 and is_chain and not child_name.contains("Twis") and not child_name.contains("Thigh") and not child_name.contains("Clavicle") and not child_name.contains("Shoulder") and not child_name.contains("UpLeg"):
			best = child
	if best < 0 and not children.is_empty():
		best = children[0]
	if best < 0:
		# A leaf: extend along the parent direction.
		var parent: int = skeleton.get_bone_parent(bone)
		var origin: Vector3 = skeleton.get_bone_global_rest(bone).origin
		return origin + (origin - skeleton.get_bone_global_rest(parent).origin)
	if name.ends_with("Hips") or name == "Bip Pelvis":
		return skeleton.get_bone_global_rest(bone).origin + Vector3.UP
	return skeleton.get_bone_global_rest(best).origin


static func _frame_rotation(from: Array[Vector3], to: Array[Vector3]) -> Basis:
	if from[1] == Vector3.ZERO or to[1] == Vector3.ZERO:
		return _arc(from[0], to[0])
	return _frame(to[0], to[1]) * _frame(from[0], from[1]).inverse()


static func _frame(primary: Vector3, side: Vector3) -> Basis:
	var x: Vector3 = primary.normalized()
	var z: Vector3 = x.cross(side).normalized()
	return Basis(x, z.cross(x), z)


static func _arc(from: Vector3, to: Vector3) -> Basis:
	var axis: Vector3 = from.cross(to)
	if axis.length() < 1e-6:
		return Basis()
	return Basis(axis.normalized(), from.signed_angle_to(to, axis.normalized()))


func _add_tracks(animation: Animation, caf: Skeleton3D, pairs: Dictionary) -> Dictionary:
	var tracks: Dictionary = {}
	for c: int in pairs:
		var track: int = animation.add_track(Animation.TYPE_ROTATION_3D)
		animation.track_set_path(track, NodePath("Skeleton3D:" + caf.get_bone_name(c)))
		tracks[c] = track
	return tracks


static func _global_poses(skeleton: Skeleton3D) -> Array[Transform3D]:
	var posed: Array[Transform3D] = []
	for bone: int in skeleton.get_bone_count():
		var parent: int = skeleton.get_bone_parent(bone)
		var local: Transform3D = skeleton.get_bone_pose(bone)
		posed.append(posed[parent] * local if parent >= 0 else local)
	return posed


func _key_frame(animation: Animation, tracks: Dictionary, posed: Array[Transform3D], mix: Skeleton3D, caf: Skeleton3D, pairs: Dictionary, align: Dictionary, time: float) -> void:
	var globals: Dictionary = {}
	for c: int in caf.get_bone_count():
		var parent: int = caf.get_bone_parent(c)
		var parent_basis: Basis = globals.get(parent, Basis()) if parent >= 0 else Basis()
		if pairs.has(c):
			var m: int = pairs[c]
			var moved: Basis = posed[m].basis.orthonormalized()
			var rest: Basis = mix.get_bone_global_rest(m).basis.orthonormalized()
			var target: Basis = moved * rest.inverse() * (align[c] as Basis).inverse() * caf.get_bone_global_rest(c).basis.orthonormalized()
			globals[c] = target
			var local: Quaternion = (parent_basis.inverse() * target).orthonormalized().get_rotation_quaternion()
			animation.rotation_track_insert_key(tracks[c], time, local)
		else:
			globals[c] = parent_basis * caf.get_bone_rest(c).basis.orthonormalized()


static func _hip_height(skeleton: Skeleton3D, name: String) -> float:
	return maxf(skeleton.get_bone_global_rest(skeleton.find_bone(name)).origin.y, 0.01)


## The hips move from the Mixamo rest (standing), so a seated clip lowers the
## CAF root by the scaled drop; horizontal drift is kept from the first frame.
func _key_root(animation: Animation, caf: Skeleton3D, hips: Array[Vector3], hips_rest: Vector3, scale: float, strip_travel: bool) -> float:
	var travel: Vector3 = hips[hips.size() - 1] - hips[0]
	travel.y = 0.0
	var track: int = animation.add_track(Animation.TYPE_POSITION_3D)
	animation.track_set_path(track, NodePath("Skeleton3D:Bip"))
	var rest: Vector3 = caf.get_bone_rest(caf.find_bone("Bip")).origin
	for frame: int in range(hips.size()):
		var share: float = float(frame) / maxf(1.0, hips.size() - 1)
		var offset: Vector3 = hips[frame] - hips[0] - (travel * share if strip_travel else Vector3.ZERO)
		offset.y = hips[frame].y - hips_rest.y
		animation.position_track_insert_key(track, frame / FPS, rest + offset * scale)
	_key_null_rest(animation, caf)
	return travel.length() * scale / maxf(animation.length, 0.01) if strip_travel else 0.0


## The paired clips move the root bone "null" (Red stands 1 m away, turned);
## a Mixamo clip keys it at rest so it plays in place on either fighter.
static func _key_null_rest(animation: Animation, caf: Skeleton3D) -> void:
	var rest: Transform3D = caf.get_bone_rest(caf.find_bone("null"))
	var position: int = animation.add_track(Animation.TYPE_POSITION_3D)
	animation.track_set_path(position, NodePath("Skeleton3D:null"))
	animation.position_track_insert_key(position, 0.0, rest.origin)
	var rotation: int = animation.add_track(Animation.TYPE_ROTATION_3D)
	animation.track_set_path(rotation, NodePath("Skeleton3D:null"))
	animation.rotation_track_insert_key(rotation, 0.0, rest.basis.get_rotation_quaternion())


## An in-place walk (Mixamo "In Place"): each of the two steps of the cycle
## carries the body by the foot's forward-back range under the hips.
static func _in_place_speed(feet: Array[float], scale: float, length: float) -> float:
	var reach: float = feet.max() - feet.min()
	return 2.0 * reach * scale / maxf(length, 0.01)
