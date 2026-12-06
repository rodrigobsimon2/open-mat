class_name RagdollTracking
extends RefCounted
## How far simulated ragdoll bodies sit from the clip pose they chase, measured
## as on the running original (docs/desempenho_corpos.md, "Quinta passada":
## +0xf8 bodies against +0xfc target, both taken relative to the root body).
## Reference medians there: trunk 1.2 cm / 5 deg, thigh 0.5 cm, calf 2.9, foot
## 3.4, head 3.1 cm / 4.6 deg, upper arm 3.3 cm / 7.4 deg, forearm 3.8, hand
## 4.4 cm / 3.9 deg; p90 about double.
## Example:
##   var tracking: RagdollTracking = RagdollTracking.new()
##   tracking.sample(ragdoll)  # after a physics step, before the next drive
##   print(tracking.row(RagdollTracking.GROUP_NAMES.find("hand")))

const GROUP_NAMES: PackedStringArray = [
	"trunk", "thigh", "calf", "foot", "head", "clavicle", "upper_arm", "forearm", "hand",
]
## Group of each part (RagdollShapes.PART_BONES order); -1 is the root, which
## the alignment pins at zero. Ankle and wrist bodies count with calf and forearm.
const PART_GROUPS: PackedInt32Array = [
	-1, 0, 1, 1, 2, 2, 3, 3, 3, 3, 0, 0, 0, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 2, 2, 7, 7,
]

var _position_cm: Array[PackedFloat32Array] = []
var _rotation_deg: Array[PackedFloat32Array] = []


func _init() -> void:
	_position_cm.resize(GROUP_NAMES.size())
	_rotation_deg.resize(GROUP_NAMES.size())


static func offset(
	root_target: Transform3D, target: Transform3D, root_body: Transform3D, body: Transform3D
) -> Vector2:
	## (centimetres, degrees) between a body and its target, each seen from its own root.
	## Example: a body 3 cm off a target that shares its root -> (3, 0).
	var wanted: Transform3D = root_target.affine_inverse() * target
	var found: Transform3D = root_body.affine_inverse() * body
	var turn: Quaternion = wanted.basis.get_rotation_quaternion().inverse() * found.basis.get_rotation_quaternion()
	var angle: float = 2.0 * acos(clampf(absf(turn.normalized().w), 0.0, 1.0))
	return Vector2(wanted.origin.distance_to(found.origin) * 100.0, rad_to_deg(angle))


static func percentile(values: PackedFloat32Array, fraction: float) -> float:
	## Nearest-rank percentile; 0 for no values. Example: percentile([1, 2, 3], 0.5) -> 2.
	if values.is_empty():
		return 0.0
	var sorted: PackedFloat32Array = values.duplicate()
	sorted.sort()
	return sorted[clampi(int(round(fraction * (sorted.size() - 1))), 0, sorted.size() - 1)]


func add(parts: PackedInt32Array, targets: Array[Transform3D], bodies: Array[Transform3D]) -> void:
	## Record one frame: `targets[i]` and `bodies[i]` are the world poses of
	## part `parts[i]`; the root (part 0) must be among them.
	var root: int = parts.find(0)
	if root < 0:
		push_error("RagdollTracking.add: parts %s have no root; expected part 0 (Bip)" % [parts])
		return
	for index: int in range(parts.size()):
		var group: int = PART_GROUPS[parts[index]]
		if group < 0:
			continue
		var off: Vector2 = offset(targets[root], targets[index], bodies[root], bodies[index])
		_position_cm[group].append(off.x)
		_rotation_deg[group].append(off.y)


func sample(ragdoll: RagdollBodies) -> void:
	## Record the ragdoll's bodies against the poses its last drive() chased.
	if ragdoll.poses.size() == ragdoll.bodies.size():
		add(ragdoll.parts(), ragdoll.poses, ragdoll.body_poses())


func row(group: int) -> PackedFloat32Array:
	## [median cm, p90 cm, median deg, p90 deg] of a group so far.
	return PackedFloat32Array([
		percentile(_position_cm[group], 0.5), percentile(_position_cm[group], 0.9),
		percentile(_rotation_deg[group], 0.5), percentile(_rotation_deg[group], 0.9),
	])
