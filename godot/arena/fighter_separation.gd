class_name FighterSeparation
extends RefCounted
## Keeps the two fighters' bodies from passing through each other using the
## original detailed YCX volume (colliders.json "detailed_42": 42 bone spheres
## per fighter, the fuller body hull next to the 16 used for the floor).
## - Standing apart: every sphere against every sphere, pushed apart on the
##   floor plane until they only touch.
## - Engaged (paired clips): core against core (torso, neck, head) beyond a
##   tolerance, and any limb sphere whose centre goes deeper than half the
##   radius of the other's core sphere (a hand on the neck or a shin across the
##   chest is contact; a forearm inside the head is not). Grips stay intact.
## The push is horizontal (the floor/bowl contact owns the height) and split
## between the two fighters. Measured 27/11/2026 with AI-vs-AI bouts.
## Example: FighterSeparation.resolve(arena.fighter_a, arena.fighter_b, true)

const COLLIDERS_PATH: String = "res://assets/fighters/001/colliders.json"
const CORE_BONES: PackedStringArray = ["Bip Spine", "Bip Spine1", "Bip Neck", "Bip Head"]
const STANDING_TOLERANCE_M: float = 0.0
const ENGAGED_TOLERANCE_M: float = 0.03
const PASSES: int = 2
## A limb centre may sink this share of a core sphere's radius (contact, grips).
const LIMB_DEPTH_SHARE: float = 0.5
## Ignore mostly vertical overlaps (one body on top of the other): a sideways
## push would slide the pair instead of separating it.
const MIN_HORIZONTAL_SHARE: float = 0.35

static var _bones: PackedStringArray = PackedStringArray()
static var _offsets: PackedVector3Array = PackedVector3Array()
static var _radii: PackedFloat32Array = PackedFloat32Array()
static var _core: Array[bool] = []


static func _load() -> void:
	if not _bones.is_empty():
		return
	var parsed: Dictionary = (
		JSON.parse_string(FileAccess.get_file_as_string(COLLIDERS_PATH)) as Dictionary
	)
	if parsed == null:
		push_error("FighterSeparation: unreadable %s" % COLLIDERS_PATH)
		return
	for item: Dictionary in parsed.get("detailed_42", []):
		var pos: Array = item["position_m"]
		_bones.append(str(item["bone_name"]))
		_offsets.append(Vector3(float(pos[0]), float(pos[1]), float(pos[2])))
		_radii.append(maxf(float(item["size_m"][0]), 0.02))
		_core.append(str(item["bone_name"]) in CORE_BONES)


static func spheres(rig: FighterRig, core_only: bool) -> Array[Vector4]:
	## World spheres (x, y, z, radius) of the detailed hull.
	_load()
	var result: Array[Vector4] = []
	var skeleton: Skeleton3D = rig.skeleton
	var world: Transform3D = skeleton.global_transform
	var cache: Dictionary = {}
	for index: int in range(_bones.size()):
		if core_only and not _core[index]:
			continue
		var bone_name: String = _bones[index]
		if not cache.has(bone_name):
			var bone: int = skeleton.find_bone(bone_name)
			cache[bone_name] = world * skeleton.get_bone_global_pose(bone) if bone >= 0 else world
		var center: Vector3 = (cache[bone_name] as Transform3D) * _offsets[index]
		result.append(Vector4(center.x, center.y, center.z, _radii[index]))
	return result


static func deepest_any(first: Array[Vector4], second: Array[Vector4], away: Vector2) -> Vector3:
	## Like deepest() with no tolerance, but vertical overlaps count too (someone
	## standing over a fighter on the mat): they are pushed along `away`.
	var best: float = 0.0
	var push: Vector3 = Vector3.ZERO
	for a: Vector4 in first:
		for b: Vector4 in second:
			var offset: Vector3 = Vector3(a.x - b.x, a.y - b.y, a.z - b.z)
			var depth: float = a.w + b.w - offset.length()
			if depth <= best:
				continue
			var flat: Vector2 = Vector2(offset.x, offset.z)
			if flat.length() < 0.3 * offset.length() or flat.length() < 0.001:
				flat = away
			best = depth
			var direction: Vector2 = flat.normalized()
			push = Vector3(direction.x, 0.0, direction.y) * depth
	return push


static func deepest(first: Array[Vector4], second: Array[Vector4], tolerance: float) -> Vector3:
	## Horizontal push for `first` (second gets the opposite) that clears the
	## deepest overlap beyond `tolerance`; zero when nothing overlaps.
	var best: float = 0.0
	var push: Vector3 = Vector3.ZERO
	for a: Vector4 in first:
		for b: Vector4 in second:
			var offset: Vector3 = Vector3(a.x - b.x, a.y - b.y, a.z - b.z)
			var depth: float = a.w + b.w - offset.length() - tolerance
			if depth <= best:
				continue
			var flat: Vector3 = Vector3(offset.x, 0.0, offset.z)
			if flat.length() < offset.length() * MIN_HORIZONTAL_SHARE or flat.length() < 0.001:
				continue
			best = depth
			push = flat.normalized() * depth
	return push


static func engaged_push(first: Array[Vector4], second: Array[Vector4]) -> Vector3:
	## Deepest engaged violation over the full hulls (see the class notes).
	var best: float = 0.0
	var push: Vector3 = Vector3.ZERO
	for i: int in range(first.size()):
		for j: int in range(second.size()):
			var core_i: bool = _core[i]
			var core_j: bool = _core[j]
			if not core_i and not core_j:
				continue
			var a: Vector4 = first[i]
			var b: Vector4 = second[j]
			var offset: Vector3 = Vector3(a.x - b.x, a.y - b.y, a.z - b.z)
			var distance: float = offset.length()
			var depth: float
			if core_i and core_j:
				depth = a.w + b.w - distance - ENGAGED_TOLERANCE_M
			elif core_j:
				depth = b.w * LIMB_DEPTH_SHARE - distance  # limb of first inside core of second
			else:
				depth = a.w * LIMB_DEPTH_SHARE - distance
			if depth <= best:
				continue
			var flat: Vector3 = Vector3(offset.x, 0.0, offset.z)
			if flat.length() < distance * MIN_HORIZONTAL_SHARE or flat.length() < 0.001:
				continue
			best = depth
			push = flat.normalized() * depth
	return push


static func resolve(first: FighterRig, second: FighterRig, standing: bool) -> float:
	## Push the fighters apart; returns the total distance moved (m).
	var moved: float = 0.0
	for _pass: int in range(PASSES):
		var push: Vector3 = (
			deepest(spheres(first, false), spheres(second, false), STANDING_TOLERANCE_M)
			if standing
			else engaged_push(spheres(first, false), spheres(second, false))
		)
		if push == Vector3.ZERO:
			break
		first.global_position += push * 0.5
		second.global_position -= push * 0.5
		moved += push.length()
	return moved
