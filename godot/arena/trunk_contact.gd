class_name TrunkContact
extends RefCounted
## Keeps the two trunks from sinking into each other.
## The original leaves paired fighters alone: it turns body collision off for
## both during paired actions (0x82ba8618 -> 0x82754e60(model, 0)), so its clips
## overlap where the dressed bodies are wider than the animators' proxy. The
## operator asked for more than that (29/11/2026: rear naked choke, triangles
## and side control "ainda atravessam").
## Prototype: each trunk is a row of spheres fitted to the dressed mesh (hips
## 0.21 m and chest 0.25 m half wide, 0.13 to 0.17 m deep, measured). When the
## two rows overlap, both trunks move apart by half the overlap each, and
## LimbDepenetration re-solves arms and legs so hands and feet stay where the
## clip put them: grips and feet on the mat do not slide.
## Example:
##   var push: Vector3 = TrunkContact.separation(
##       TrunkContact.spheres_of(first), TrunkContact.spheres_of(second))

## Flesh gives: this share of the two radii must stay between the centres.
## 0.8 left up to 5 cm of one trunk inside the other (operator 29/11/2026:
## "ainda atravessam").
const SQUEEZE: float = 0.9
const MAX_SEPARATION_M: float = 0.12
const PASSES: int = 3
const HIP_RADIUS_M: float = 0.115
const WAIST_RADIUS_M: float = 0.11
const WAIST_HALF_WIDTH_M: float = 0.075
const CHEST_RADIUS_M: float = 0.125
const CHEST_HALF_WIDTH_M: float = 0.11
const SHOULDER_RADIUS_M: float = 0.085
const NECK_RADIUS_M: float = 0.06
const HEAD_RADIUS_M: float = 0.1
const HEAD_RISE_M: float = 0.09
const THIGH_ROOT_SHARE: float = 0.33
const THIGH_ROOT_RADIUS_M: float = 0.095


static func spheres_of(rig: FighterRig) -> Array[Vector4]:
	## The trunk as spheres (x, y, z, radius) in world space: two per level
	## from hips to shoulders, then neck and head.
	var left_hip: Vector3 = rig.get_bone_world_position("Bip L Thigh")
	var right_hip: Vector3 = rig.get_bone_world_position("Bip R Thigh")
	var left_shoulder: Vector3 = rig.get_bone_world_position("Bip L UpperArm")
	var right_shoulder: Vector3 = rig.get_bone_world_position("Bip R UpperArm")
	var hips_across: Vector3 = _direction(left_hip - right_hip)
	var chest_across: Vector3 = _direction(left_shoulder - right_shoulder)
	var neck: Vector3 = rig.get_bone_world_position("Bip Neck")
	var head: Vector3 = rig.get_bone_world_position("Bip Head")
	var spheres: Array[Vector4] = [
		_sphere(left_hip, HIP_RADIUS_M),
		_sphere(right_hip, HIP_RADIUS_M),
		_sphere(left_shoulder, SHOULDER_RADIUS_M),
		_sphere(right_shoulder, SHOULDER_RADIUS_M),
		_sphere(neck, NECK_RADIUS_M),
		_sphere(head + _direction(head - neck) * HEAD_RISE_M, HEAD_RADIUS_M),
	]
	for bone: String in ["Bip Spine", "Bip Spine1"]:
		_add_pair(
			spheres,
			rig.get_bone_world_position(bone),
			hips_across,
			WAIST_HALF_WIDTH_M,
			WAIST_RADIUS_M
		)
	_add_pair(
		spheres,
		rig.get_bone_world_position("Bip Spine2"),
		chest_across,
		CHEST_HALF_WIDTH_M,
		CHEST_RADIUS_M
	)
	# A heavier or taller CAF body has a thicker trunk (CafPhysique.contact_scales).
	var thick: float = SegmentContact.radius_scale(rig, "Bip Spine1")
	if not is_equal_approx(thick, 1.0):
		for index: int in range(spheres.size()):
			spheres[index].w *= thick
	return spheres


static func with_limb_roots(rig: FighterRig) -> Array[Vector4]:
	## The trunk spheres plus the first third of each thigh: that part cannot be
	## swung out of the other body by the knee (the hip does not move), so only
	## moving the trunks frees it (mount and back mount kept 7 to 11 cm there).
	var spheres: Array[Vector4] = spheres_of(rig)
	for side: String in ["L", "R"]:
		var hip: Vector3 = rig.get_bone_world_position("Bip %s Thigh" % side)
		var knee: Vector3 = rig.get_bone_world_position("Bip %s Calf" % side)
		spheres.append(_sphere(hip.lerp(knee, THIGH_ROOT_SHARE), THIGH_ROOT_RADIUS_M))
	return spheres


static func separation(first: Array[Vector4], second: Array[Vector4]) -> Vector3:
	## How far `first` must move away from `second` (world space) so that no
	## pair of spheres overlaps past the allowed squeeze; zero when apart.
	## Example: two 0.1 m spheres 0.1 m apart on X -> (0.08, 0, 0)
	var total: Vector3 = Vector3.ZERO
	for _pass: int in range(PASSES):
		var deepest: float = 0.0
		var push: Vector3 = Vector3.ZERO
		for a: Vector4 in first:
			var centre: Vector3 = Vector3(a.x, a.y, a.z) + total
			for b: Vector4 in second:
				var away: Vector3 = centre - Vector3(b.x, b.y, b.z)
				var depth: float = (a.w + b.w) * SQUEEZE - away.length()
				if depth > deepest and away.length() > 0.0001:
					deepest = depth
					push = away.normalized() * depth
		if deepest <= 0.0:
			break
		total += push
	return total.limit_length(MAX_SEPARATION_M)


static func shares(push: Vector3, first_pelvis_y: float, second_pelvis_y: float) -> Array[Vector3]:
	## Split the separation between the two trunks: half each, except that the
	## lower one (lying on the mat) is never pushed down into it.
	## Example: shares(Vector3(0, 0.1, 0), 0.6, 0.2) -> [(0, 0.1, 0), (0, 0, 0)]
	var first: Vector3 = push * 0.5
	var second: Vector3 = -push * 0.5
	if second.y < 0.0 and second_pelvis_y <= first_pelvis_y:
		first.y -= second.y
		second.y = 0.0
	elif first.y < 0.0 and first_pelvis_y < second_pelvis_y:
		second.y -= first.y
		first.y = 0.0
	return [first, second]


static func _direction(vector: Vector3) -> Vector3:
	return vector.normalized() if vector.length() > 0.0001 else Vector3.UP


static func _sphere(centre: Vector3, radius: float) -> Vector4:
	return Vector4(centre.x, centre.y, centre.z, radius)


static func _add_pair(
	spheres: Array[Vector4], centre: Vector3, across: Vector3, half_width: float, radius: float
) -> void:
	spheres.append(_sphere(centre + across * half_width, radius))
	spheres.append(_sphere(centre - across * half_width, radius))
