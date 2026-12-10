class_name RagdollShapes
extends RefCounted
## The original collision shapes of a fighter: the 27 Havok rigid bodies of
## game_x sys/ragd (tools/export_ragdoll.py), 55 capsules in the frame of their
## bone. Parts are numbered as in the game's body table 0x83333f18, which is
## what the collision groups of clip events 253/254 name (ContactPairs).
## Example:
##   var depth: float = RagdollShapes.overlap_m(
##       RagdollShapes.world_capsules(first), RagdollShapes.world_capsules(second),
##       ContactPairs.free_parts(first, second))

const BODIES_PATH: String = "res://assets/fighters/ragdoll_bodies.json"
const PART_COUNT: int = 27
## Bone of each part, in the order of table 0x83333f18 (Ankle and Wrist bodies
## sit on the CalfTwist and ForeTwist bones of sys/ragd's own Bip skeleton).
const PART_BONES: PackedStringArray = [
	"Bip", "Bip Pelvis", "Bip L Thigh", "Bip R Thigh", "Bip L Calf", "Bip R Calf",
	"Bip L Foot", "Bip R Foot", "Bip L Toe0", "Bip R Toe0", "Bip Spine", "Bip Spine1",
	"Bip Spine2", "Bip Neck", "Bip Head", "Bip L Clavicle", "Bip R Clavicle",
	"Bip L UpperArm", "Bip R UpperArm", "Bip L Forearm", "Bip R Forearm", "Bip L Hand",
	"Bip R Hand", "Bip L CalfTwist", "Bip R CalfTwist", "Bip L ForeTwist", "Bip R ForeTwist",
]

## The simulated bodies are these capsules grown towards the drawn skin
## (operator 08/12/2026: "corrija os atravessamentos"). The base human's skin
## (10/12/2026) lies on the original capsules, median -0.9 to +0.5 cm and up
## to 3 cm outside at the 90th percentile; the generated body before it lay up
## to 4.4 cm outside and took 2 cm. Over the 31 holds
## (tools/measure_skin_crossing.gd), vertices of one body inside the other:
## 14868 with the file's size, 9024 with 1 cm, 7450 with 2 cm. Each cm also
## pushes the bodies off the clip (measure_ragdoll_tracking.gd few=1: hand
## 3.7 cm with 1, 5.3 cm with 2), and at 2 cm the capsules rest 2 cm into the
## mat the skin lies on. world_capsules() keeps the file's
## sizes: the overlap tables stay comparable with the original's.
const SKIN_MARGIN_M: float = 0.01

static var _capsules: Array = []  # [part, from, to, radius] in the bone frame


static func skin_margin_m() -> float:
	## Radius added to every simulated capsule.
	## Example: capsule.radius = file_radius + RagdollShapes.skin_margin_m()
	if OS.has_environment("SKIN_MARGIN_M"):  # measuring tools: SKIN_MARGIN_M=0 is the file's size
		return float(OS.get_environment("SKIN_MARGIN_M"))
	return SKIN_MARGIN_M


static func local_capsules() -> Array:
	## Every capsule as [part, from, to, radius], bone frame, metres.
	if not _capsules.is_empty():
		return _capsules
	var bodies: Array = JSON.parse_string(FileAccess.get_file_as_string(BODIES_PATH))
	for body: Dictionary in bodies:
		var part: int = PART_BONES.find(str(body["bone"]))
		for c: Array in body["capsules"]:
			_capsules.append([part, Vector3(c[0], c[1], c[2]), Vector3(c[3], c[4], c[5]), float(c[6])])
	return _capsules


static func world_capsules(rig: FighterRig) -> Array:
	## Every capsule of the posed rig as [part, from, to, radius] in world space.
	var skeleton: Skeleton3D = rig.skeleton
	var scale: float = skeleton.global_basis.get_scale().x
	var poses: Dictionary = {}
	var placed: Array = []
	for capsule: Array in local_capsules():
		var part: int = capsule[0]
		if not poses.has(part):
			var bone: int = skeleton.find_bone(PART_BONES[part])
			poses[part] = skeleton.global_transform * skeleton.get_bone_global_pose(bone)
		var pose: Transform3D = poses[part]
		placed.append([part, pose * (capsule[1] as Vector3), pose * (capsule[2] as Vector3), float(capsule[3]) * scale])
	return placed


static func capsules_at(parts: PackedInt32Array, poses: Array[Transform3D], scale: float) -> Array:
	## Every capsule as [part, from, to, radius] in world space, with part
	## `parts[i]` at the unscaled pose `poses[i]` (ragdoll bodies or their targets).
	var placed: Array = []
	for capsule: Array in local_capsules():
		var at: int = parts.find(int(capsule[0]))
		if at < 0:
			continue
		var pose: Transform3D = poses[at]
		placed.append([capsule[0], pose * ((capsule[1] as Vector3) * scale), pose * ((capsule[2] as Vector3) * scale), float(capsule[3]) * scale])
	return placed


static func depth_m(first: Array, second: Array) -> float:
	## How far two world capsules sink into each other; 0 when apart.
	## Example: two 0.1 m spheres 0.15 m apart -> 0.05.
	var nearest: PackedVector3Array = Geometry3D.get_closest_points_between_segments(
		first[1], first[2], second[1], second[2]
	)
	return maxf(float(first[3]) + float(second[3]) - nearest[0].distance_to(nearest[1]), 0.0)


static func overlap_m(first: Array, second: Array, free: PackedByteArray) -> float:
	## Deepest sink of each pair of parts that must collide, summed.
	## `free[first part * 27 + second part]` is 1 for pairs the clip lets touch.
	var deepest: Dictionary = {}
	for a: Array in first:
		for b: Array in second:
			var pair: int = int(a[0]) * PART_COUNT + int(b[0])
			if free[pair] == 0:
				deepest[pair] = maxf(float(deepest.get(pair, 0.0)), depth_m(a, b))
	var total: float = 0.0
	for depth: float in deepest.values():
		total += depth
	return total
