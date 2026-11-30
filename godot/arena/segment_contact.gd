class_name SegmentContact
extends RefCounted
## Pushes that take a limb segment (thigh, calf, upper arm, forearm) out of the
## other fighter's segments, trunk and limbs alike.
## Measured 29/11/2026 on the arena holds: joints are rarely inside the other
## trunk, but whole segments cross each other. In the omoplata the trapped
## forearm runs through the attacker's calf (axes under 1 cm apart), in the
## triangle the calf passes 2 cm from the neck axis.
## Prototype, not read from the original: its per-part Havok shapes (sys/ragd)
## are not decoded. Radii are round numbers for the dressed arena bodies, and a
## pair may sink SQUEEZE into each other (flesh gives, holds are tight).
## Example:
##   var pushes: Array[Vector3] = SegmentContact.limb_pushes(
##       root, middle, end, true, SegmentContact.capsules_of(other))  # [middle, end]

## Limb segments: [from bone, to bone, radius at the start, radius at the end].
## Radii are the median distance from the dressed mesh to the bone axis,
## measured 29/11/2026 on the arena fighters (thigh 0.109 m near the hip and
## 0.079 near the knee, calf 0.065 to 0.039, upper arm 0.082 to 0.059, forearm
## 0.056 to 0.031). The first version used 0.075/0.045/0.045/0.035 throughout
## and did not see overlaps the eye does.
const SEGMENTS: Array = [
	["Bip L UpperArm", "Bip L Forearm", 0.078, 0.06],
	["Bip L Forearm", "Bip L Hand", 0.054, 0.034],
	["Bip R UpperArm", "Bip R Forearm", 0.078, 0.06],
	["Bip R Forearm", "Bip R Hand", 0.054, 0.034],
	["Bip L Thigh", "Bip L Calf", 0.105, 0.08],
	["Bip L Calf", "Bip L Foot", 0.065, 0.04],
	["Bip R Thigh", "Bip R Calf", 0.105, 0.08],
	["Bip R Calf", "Bip R Foot", 0.065, 0.04],
]
const ARM_RADII: PackedFloat32Array = [0.078, 0.06, 0.054, 0.034]
const LEG_RADII: PackedFloat32Array = [0.105, 0.08, 0.065, 0.04]
## Share of the two radii that must stay between the axes.
## 0.8 left 4 cm of thigh inside thigh, which the eye reads as clipping; above
## 0.9 the feet start to step at loop seams (over 5 cm in a frame).
const SQUEEZE: float = 0.9
const PASSES: int = 1
## Against another limb each side takes half; a trunk does not give way.
const LIMB_SHARE: float = 0.5
## A contact nearer the fixed joint than this share of the segment is treated
## as being there: the lever would otherwise swing the far joint wildly.
const MIN_LEVER: float = 0.4
const MAX_PUSH_M: float = 0.12


static func radius_scale(rig: FighterRig, bone: String) -> float:
	## How much thicker this fighter's `bone` is than the body the radii were
	## measured on (CafPhysique.contact_scales; 1.0 without a CAF build).
	if rig == null or not rig.has_meta(CafPhysique.CONTACT_SCALE_META):
		return 1.0
	return float((rig.get_meta(CafPhysique.CONTACT_SCALE_META) as Dictionary).get(bone, 1.0))


static func capsules_of(rig: FighterRig) -> Array:
	## [from, to, radius at from, is a limb, radius at to] of every body part,
	## in world space: the trunk as the spheres of TrunkContact (it is 0.21 to
	## 0.25 m half wide; a single 0.11 m capsule let thighs sink into the
	## other's hips) and the limb segments as tapered capsules.
	var capsules: Array = []
	for sphere: Vector4 in TrunkContact.spheres_of(rig):
		var centre: Vector3 = Vector3(sphere.x, sphere.y, sphere.z)
		capsules.append([centre, centre + Vector3(0.0, 0.001, 0.0), sphere.w, false, sphere.w])
	for part: Array in SEGMENTS:
		capsules.append(
			[
				rig.get_bone_world_position(part[0]),
				rig.get_bone_world_position(part[1]),
				float(part[2]) * radius_scale(rig, part[0]),
				true,
				float(part[3]) * radius_scale(rig, part[0])
			]
		)
	return capsules


static func segment_push(
	from: Vector3, to: Vector3, radius_from: float, radius_to: float, capsule: Array
) -> Array:
	## [push, where]: the move that frees the segment from one capsule and the
	## place of the contact along it (0 at `from`, 1 at `to`). Zero when apart.
	## Both parts taper: each radius is read where the two axes come closest.
	## Example: a forearm crossing a calf 2 cm from its axis is pushed straight
	## away from that axis by half of what is missing (the calf takes the rest).
	var nearest: PackedVector3Array = Geometry3D.get_closest_points_between_segments(
		from, to, capsule[0], capsule[1]
	)
	var away: Vector3 = nearest[0] - nearest[1]
	var where: float = from.distance_to(nearest[0]) / maxf(from.distance_to(to), 0.0001)
	var along: float = (
		(capsule[0] as Vector3).distance_to(nearest[1])
		/ maxf((capsule[0] as Vector3).distance_to(capsule[1]), 0.0001)
	)
	var own: float = lerpf(radius_from, radius_to, clampf(where, 0.0, 1.0))
	var other: float = lerpf(float(capsule[2]), float(capsule[4]), clampf(along, 0.0, 1.0))
	var depth: float = (own + other) * SQUEEZE - away.length()
	if depth <= 0.0 or away.length() < 0.0001:
		return [Vector3.ZERO, 0.0]
	var share: float = LIMB_SHARE if bool(capsule[3]) else 1.0
	return [away.normalized() * depth * share, where]


static func limb_pushes(
	root: Vector3, middle: Vector3, end: Vector3, is_arm: bool, capsules: Array,
	scale: float = 1.0
) -> Array[Vector3]:
	## [middle joint push, end joint push] that free both segments of one limb.
	## The root joint (shoulder, hip) stays: only the elbow/knee and wrist/ankle move.
	## PASSES rounds over the capsules. Measured 29/11/2026 on the 30 holds: two
	## or three rounds remove 2% more overlap than one and make the feet step
	## 6 cm in a frame at loop seams, so one round is used.
	var radii: PackedFloat32Array = (ARM_RADII if is_arm else LEG_RADII).duplicate()
	for index: int in range(radii.size()):
		radii[index] *= scale
	var pushes: Array[Vector3] = [Vector3.ZERO, Vector3.ZERO]
	for _pass: int in range(PASSES):
		for capsule: Array in capsules:
			_push_from(capsule, root, middle, end, radii, pushes)
	return [pushes[0].limit_length(MAX_PUSH_M), pushes[1].limit_length(MAX_PUSH_M)]


static func _push_from(
	capsule: Array,
	root: Vector3,
	middle: Vector3,
	end: Vector3,
	radii: PackedFloat32Array,
	pushes: Array[Vector3]
) -> void:
	## Add to `pushes` what frees both segments, as already pushed, from one capsule.
	var upper: Array = segment_push(root, middle + pushes[0], radii[0], radii[1], capsule)
	pushes[0] += (upper[0] as Vector3) / maxf(float(upper[1]), MIN_LEVER)
	var lower: Array = segment_push(
		middle + pushes[0], end + pushes[1], radii[2], radii[3], capsule
	)
	var where: float = float(lower[1])
	var spread: float = (1.0 - where) * (1.0 - where) + where * where
	pushes[0] += (lower[0] as Vector3) * (1.0 - where) / spread
	pushes[1] += (lower[0] as Vector3) * where / spread
