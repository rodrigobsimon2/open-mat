class_name PairedMotionMirror
extends RefCounted
## Reflect sampled skeletal poses, swapping anatomical sides; node scales stay positive.


## Names truncated to 15 chars in 001.ymx break the plain L/R swap.
const IRREGULAR_PAIRS: Dictionary = {"Bip L Finger0Nu": "Bip R FingerNub", "Bip R FingerNub": "Bip L Finger0Nu"}


static func opposite_bone(name: String) -> String:
	## "Bip L Hand" <-> "Bip R Hand"; helper bones use "l_"/"r_" prefixes.
	if IRREGULAR_PAIRS.has(name):
		return IRREGULAR_PAIRS[name]
	if " L " in name:
		return name.replace(" L ", " R ")
	if " R " in name:
		return name.replace(" R ", " L ")
	if name.begins_with("l_"):
		return "r_" + name.substr(2)
	if name.begins_with("r_"):
		return "l_" + name.substr(2)
	return name


static func apply(skeleton: Skeleton3D) -> void:
	var original: Array[Transform3D] = []
	for index: int in range(skeleton.get_bone_count()):
		original.append(skeleton.get_bone_global_pose(index))
	var reflection: Transform3D = Transform3D(Basis(Vector3(-1, 0, 0), Vector3.UP, Vector3.BACK), Vector3.ZERO)
	for index: int in range(skeleton.get_bone_count()):
		var source: int = skeleton.find_bone(opposite_bone(skeleton.get_bone_name(index)))
		source = source if source >= 0 else index
		var source_rest: Transform3D = skeleton.get_bone_global_rest(source)
		var target_rest: Transform3D = skeleton.get_bone_global_rest(index)
		# Bone axes are not symmetric (some differ by PI). Reflect deformation,
		# then restore target bind axes, instead of reflecting the raw bone basis.
		var mirrored: Transform3D = reflection * original[source] * source_rest.affine_inverse() * reflection * target_rest
		skeleton.set_bone_global_pose(index, mirrored)
