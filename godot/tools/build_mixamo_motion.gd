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
	"MX_FIST_PUMP": ["Fist Pump.fbx", false, false],
	"MX_DISAPPOINTED": ["Disappointed.fbx", false, false],
	"MX_CLAPPING": ["Clapping.fbx", false, false],
	"MX_RALLYING": ["Rallying.fbx", false, true],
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
	# Athletes loosening up in the warm-up area (operator 13/12/2026: more Mixamo clips).
	"MX_ARM_STRETCH": ["Arm Stretching.fbx", true, false],
	"MX_NECK_STRETCH": ["Neck Stretching.fbx", true, false],
	# The interview at the reporter (ArenaInterview) and the staff with the clipboard, who
	# carries it like a briefcase (operator 13/12/2026, files from his Mixamo downloads).
	"MX_TALK_1": ["Talking.fbx", true, false],
	"MX_TALK_2": ["Talking 2.fbx", true, false],
	"MX_BRIEFCASE_IDLE": ["Standing W_Briefcase Idle.fbx", true, false],
	# Quaternius Universal Animation Library (CC0, operator 13/12/2026: more life for the
	# arena staff): "ual:<take>" reads the take from inputs/quaternius/UAL1_Standard.glb.
	"UA_TALK": ["ual:Idle_Talking_Loop", true, false],
	"UA_SIT_IDLE": ["ual:Sitting_Idle_Loop", true, false],
	"UA_SIT_TALK": ["ual:Sitting_Talking_Loop", true, false],
	"UA_KNEEL_FIX": ["ual:Fixing_Kneeling", true, false],
	"UA_CROUCH_IDLE": ["ual:Crouch_Idle_Loop", true, false],
	# Operator 13/12/2026: "distribua elas tambem entre os npcs eles estao todos parados".
	"UA_IDLE": ["ual:Idle_Loop", true, false],
	"UA_INTERACT": ["ual:Interact", true, false],
	# The free bench of the warm-up area (operator 16/12/2026: "o jogador fica
	# completamente congelado quando senta no banco aí coloquei como chair sit"):
	# MX_SIT_CHAIR only sat him down and held its last frame.
	"MX_CHAIR_IDLE": ["Chair Sitting Idle.fbx", true, false],
	"MX_CHAIR_STAND": ["Chair Sitting to Idle.fbx", false, false],
	"MX_SITUP_START": ["Idle To Situp.fbx", false, false],
	"MX_SITUP": ["Situp Idle.fbx", true, false],
	"MX_SITUP_END": ["Situp To Idle.fbx", false, false],
	# The strength gym (operator 16/12/2026, his Mixamo downloads): each exercise is the
	# way in, the repetition and the way out (GymExercises).
	"MX_SQUAT_START": ["Back Squat Start.fbx", false, false],
	"MX_SQUAT": ["Back Squat.fbx", true, false],
	"MX_SQUAT_END": ["Back Squat End.fbx", false, false],
	"MX_HIGH_PULL_START": ["Sumo High Pull Start.fbx", false, false],
	"MX_HIGH_PULL": ["Sumo High Pull.fbx", true, false],
	"MX_HIGH_PULL_END": ["Sumo High Pull End.fbx", false, false],
	"MX_PLANK_START": ["Start Plank.fbx", false, false],
	"MX_PLANK": ["Plank.fbx", true, false],
	"MX_PLANK_WALK": ["Pike Walk Plank.fbx", true, false],
	"MX_PLANK_END": ["End Plank.fbx", false, false],
	"MX_PUSH_UP_START": ["Idle To Push Up.fbx", false, false],
	"MX_PUSH_UP": ["Push Up.fbx", true, false],
	"MX_PUSH_UP_JUMP": ["Jump Push Up.fbx", true, false],
	"MX_PUSH_UP_END": ["Push Up To Idle.fbx", false, false],
	"MX_SNATCH_START": ["Snatch Start.fbx", false, false],
	"MX_SNATCH": ["Snatch.fbx", true, false],
	"MX_SNATCH_END": ["Snatch End.fbx", false, false],
	"MX_SWING_START": ["Kettlebell Swing Start.fbx", false, false],
	"MX_SWING": ["Kettlebell Swing.fbx", true, false],
	"MX_SWING_END": ["Kettlebell Swing End.fbx", false, false],
}
## The Quaternius library: one GLB with every take, on an Unreal-style skeleton.
const UAL_FILE: String = "../inputs/quaternius/UAL1_Standard.glb"
const UAL_PREFIX: String = "ual:"
const UAL_NEUTRAL_TAKE: String = "Idle_Loop"
## Unreal bone -> the Mixamo suffix the retarget works with (sides and fingers in ual_names).
const UAL_AXIAL: Dictionary = {"pelvis": "Hips", "spine_01": "Spine", "spine_02": "Spine1", "spine_03": "Spine2", "neck_01": "Neck", "Head": "Head"}
const UAL_LIMBS: Dictionary = {"clavicle": "Shoulder", "upperarm": "Arm", "lowerarm": "ForeArm", "hand": "Hand", "thigh": "UpLeg", "calf": "Leg", "foot": "Foot", "ball": "ToeBase"}
const FPS: float = 30.0
const SIDES: Dictionary = {"Left": "L", "Right": "R"}
const FINGERS: Dictionary = {"Thumb": "0", "Index": "1", "Middle": "2", "Ring": "3", "Pinky": "4"}

## Shoulders (operator 10/12/2026: neck, torso and arms "ainda estão ruins,
## eles tem que ficar igual aos modelos de luta"). Mixamo's T-pose holds the
## shoulders high, so its turn from rest left the CAF shoulder joint 3.4 cm
## below its rest and 4.5 cm forward with the arms down (hunched, neck sticking
## out). The clavicle now stays at the CAF rest when the Mixamo shoulder is in
## its own arms-down pose (SHOULDER_NEUTRAL at 0 s) and only adds the turn away
## from it. Starting from the original clips' arms-down clavicle instead
## (CB900_00_A, joint 3 cm above rest) shrugged the hanging arms.
const SHOULDER_NEUTRAL: String = "Idle.fbx"
const SHOULDERS: Dictionary = {"LeftShoulder": "Bip L Clavicle", "RightShoulder": "Bip R Clavicle"}
const CHEST: String = "Bip Spine2"
## Clips whose head loses its average forward tilt and keeps the motion: the
## Mixamo Idle looks 13 degrees down the whole time (Walking 2-5), and the
## operator read the waiting fighters' neck as broken (10/12/2026).
const LEVEL_HEAD: PackedStringArray = ["MX_IDLE"]
const HEAD_BONES: Dictionary = {"Bip Neck": 0.5, "Bip Head": 1.0}

var _map: Dictionary = {}
## Forward tilt taken off the head of the clip being keyed (LEVEL_HEAD).
var _head_tilt: float = 0.0
## CAF clavicle name -> the Mixamo shoulder's local rotation, arms down.
var _shoulder_neutral: Dictionary = {}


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
		var file: String = str(spec[0])
		var from_ual: bool = file.begins_with(UAL_PREFIX)
		if not _read_shoulder_neutral(UAL_FILE if from_ual else SOURCE_DIR + SHOULDER_NEUTRAL, UAL_NEUTRAL_TAKE if from_ual else ""):
			quit(1)
			return
		var result: Dictionary = _retarget(caf, UAL_FILE if from_ual else SOURCE_DIR + file, bool(spec[1]), bool(spec[2]), frozen, clip in LEVEL_HEAD, file.trim_prefix(UAL_PREFIX) if from_ual else "")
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


## Source the neutral was last read from (each library has its own skeleton).
var _neutral_source: String = ""


func _read_shoulder_neutral(path: String, take_name: String) -> bool:
	if path == _neutral_source:
		return true
	var source: Node = _load_fbx(path)
	if source == null:
		return false
	_neutral_source = path
	var mix: Skeleton3D = source.find_children("*", "Skeleton3D", true, false)[0]
	var player: AnimationPlayer = source.find_children("*", "AnimationPlayer", true, false)[0]
	root.add_child(source)
	player.play(_take(player, take_name))
	player.seek(0.0, true)
	for suffix: String in SHOULDERS:
		var shoulder: int = mix.find_bone(_mix_name(mix, suffix))
		_shoulder_neutral[SHOULDERS[suffix]] = mix.get_bone_pose(shoulder).basis.orthonormalized()
	source.queue_free()
	return true


## The clavicle under the CAF chest: its rest plus the turn of the Mixamo
## shoulder from its own arms-down pose, taken in the chest frame.
func _shoulder_local(mix: Skeleton3D, caf: Skeleton3D, m: int, c: int) -> Basis:
	var mix_chest: Basis = mix.get_bone_global_rest(mix.get_bone_parent(m)).basis.orthonormalized()
	var caf_chest: Basis = caf.get_bone_global_rest(caf.find_bone(CHEST)).basis.orthonormalized()
	var neutral: Basis = _shoulder_neutral[caf.get_bone_name(c)]
	var turn: Basis = mix.get_bone_pose(m).basis.orthonormalized() * neutral.inverse()
	var to_caf: Basis = caf_chest.inverse() * mix_chest
	return to_caf * turn * to_caf.inverse() * caf.get_bone_rest(c).basis.orthonormalized()


## Average forward tilt (radians) of the Mixamo head from its rest over a clip.
func _mean_head_tilt(mix: Skeleton3D, player: AnimationPlayer, take: StringName, frames: int) -> float:
	var head: int = mix.find_bone(_mix_name(mix, "Head"))
	var rest: Basis = mix.get_bone_global_rest(head).basis.orthonormalized()
	var total: float = 0.0
	for frame: int in range(frames + 1):
		player.play(take)
		player.seek(frame / FPS, true)
		var up: Vector3 = _global_poses(mix)[head].basis.orthonormalized() * rest.inverse() * Vector3.UP
		total += atan2(up.z, up.y)
	return total / float(frames + 1)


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


func _retarget(caf: Skeleton3D, path: String, loops: bool, strip_travel: bool, frozen: float = -1.0, level_head: bool = false, take_name: String = "") -> Dictionary:
	var source: Node = _load_fbx(path)
	if source == null:
		return {}
	var mix: Skeleton3D = source.find_children("*", "Skeleton3D", true, false)[0]
	var player: AnimationPlayer = source.find_children("*", "AnimationPlayer", true, false)[0]
	var take: StringName = _take(player, take_name)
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
	_head_tilt = _mean_head_tilt(mix, player, take, frames) if level_head else 0.0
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
	if path.get_extension() == "glb":
		return _load_ual(absolute)
	if document.append_from_file(absolute, state) != OK:
		push_error("Unreadable Mixamo FBX %s; expected an FBX with a mixamorig skeleton" % absolute)
		return null
	return document.generate_scene(state)


## The take called `name` (a library prefix before "/" is ignored), or the first one.
static func _take(player: AnimationPlayer, name: String) -> StringName:
	for take: StringName in player.get_animation_list():
		if not name.is_empty() and (str(take) == name or str(take).ends_with("/" + name)):
			return take
	if not name.is_empty():
		push_error("No take %s in the library; expected one of %s" % [name, player.get_animation_list()])
	return player.get_animation_list()[0]


## Unreal bone name -> Mixamo's. Example: ual_names()["upperarm_l"] -> "mixamorig_LeftArm"
static func ual_names() -> Dictionary:
	var names: Dictionary = {}
	for bone: String in UAL_AXIAL:
		names[bone] = "mixamorig_" + str(UAL_AXIAL[bone])
	for side: String in SIDES:
		var tail: String = "_" + str(SIDES[side]).to_lower()
		for bone: String in UAL_LIMBS:
			names[bone + tail] = "mixamorig_%s%s" % [side, UAL_LIMBS[bone]]
		for finger: String in FINGERS:
			for joint: int in range(1, 4):
				names["%s_0%d%s" % [finger.to_lower(), joint, tail]] = "mixamorig_%sHand%s%d" % [side, finger, joint]
	return names


## The Quaternius GLB with its bones (and the tracks that move them) renamed to
## Mixamo's, so one retarget reads both libraries.
func _load_ual(absolute: String) -> Node:
	var document: GLTFDocument = GLTFDocument.new()
	var state: GLTFState = GLTFState.new()
	if document.append_from_file(absolute, state) != OK:
		push_error("Unreadable animation library %s; expected the Quaternius UAL1_Standard.glb" % absolute)
		return null
	var scene: Node = document.generate_scene(state)
	var names: Dictionary = ual_names()
	var skeleton: Skeleton3D = scene.find_children("*", "Skeleton3D", true, false)[0]
	for bone: int in skeleton.get_bone_count():
		if names.has(skeleton.get_bone_name(bone)):
			skeleton.set_bone_name(bone, names[skeleton.get_bone_name(bone)])
	var player: AnimationPlayer = scene.find_children("*", "AnimationPlayer", true, false)[0]
	for take: StringName in player.get_animation_list():
		var animation: Animation = player.get_animation(take)
		for track: int in animation.get_track_count():
			var path: NodePath = animation.track_get_path(track)
			var bone_name: String = path.get_concatenated_subnames()
			if names.has(bone_name):
				animation.track_set_path(track, NodePath("%s:%s" % [path.get_concatenated_names(), names[bone_name]]))
	return scene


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
	var mix_mapped: Dictionary = {}
	for c: int in pairs:
		mix_mapped[pairs[c]] = c
	for c: int in pairs:
		var m: int = pairs[c]
		if _axial(mix.get_bone_name(m)):
			align[c] = Basis()
			continue
		var mix_frame: Array[Vector3] = _rest_frame(mix, m, mix_mapped)
		var caf_frame: Array[Vector3] = _rest_frame(caf, c, pairs)
		align[c] = _frame_rotation(mix_frame, caf_frame)
	return align


static func _axial(mix_name: String) -> bool:
	for suffix: String in AXIAL:
		if mix_name.ends_with(":" + suffix) or mix_name.ends_with("_" + suffix) or mix_name == suffix:
			return true
	return false


## [direction to the next mapped bone, side axis or ZERO] in skeleton space;
## `mapped` has the skeleton's mapped bone indices as keys.
func _rest_frame(skeleton: Skeleton3D, bone: int, mapped: Dictionary) -> Array[Vector3]:
	var head: Vector3 = skeleton.get_bone_global_rest(bone).origin
	var tip: Vector3 = _tip(skeleton, bone, mapped)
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


## Head of the next mapped bone down the chain (middle finger for hands).
## The CAF hangs the calf under a twist bone and lists fat bones first: taking
## the first child aimed every limb at a fat bone, and the walkers came out
## with both legs leaning ~19 degrees to one side (operator 10/12/2026: "estão
## todos tortos").
static func _tip(skeleton: Skeleton3D, bone: int, mapped: Dictionary) -> Vector3:
	var next: PackedInt32Array = _mapped_below(skeleton, bone, mapped)
	var origin: Vector3 = skeleton.get_bone_global_rest(bone).origin
	if next.is_empty():
		# A leaf: extend along the parent direction.
		return origin + (origin - skeleton.get_bone_global_rest(skeleton.get_bone_parent(bone)).origin)
	for child: int in next:
		var child_name: String = skeleton.get_bone_name(child)
		if child_name.contains("Middle1") or child_name.ends_with("Finger2"):
			return skeleton.get_bone_global_rest(child).origin
	return skeleton.get_bone_global_rest(next[0]).origin


## The nearest mapped descendants of a bone, through unmapped ones (twists).
static func _mapped_below(skeleton: Skeleton3D, bone: int, mapped: Dictionary) -> PackedInt32Array:
	var found: PackedInt32Array = []
	for child: int in skeleton.get_bone_children(bone):
		if mapped.has(child):
			found.append(child)
		else:
			found.append_array(_mapped_below(skeleton, child, mapped))
	return found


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
		if _shoulder_neutral.has(caf.get_bone_name(c)) and pairs.has(c):
			var shoulder: Basis = _shoulder_local(mix, caf, pairs[c], c)
			globals[c] = parent_basis * shoulder
			animation.rotation_track_insert_key(tracks[c], time, shoulder.get_rotation_quaternion())
		elif pairs.has(c):
			var m: int = pairs[c]
			var moved: Basis = posed[m].basis.orthonormalized()
			var rest: Basis = mix.get_bone_global_rest(m).basis.orthonormalized()
			var target: Basis = moved * rest.inverse() * (align[c] as Basis).inverse() * caf.get_bone_global_rest(c).basis.orthonormalized()
			# The clips face +Z: a forward tilt turns about +X.
			target = Basis(Vector3.RIGHT, -_head_tilt * float(HEAD_BONES.get(caf.get_bone_name(c), 0.0))) * target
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

