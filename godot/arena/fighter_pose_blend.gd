class_name FighterPoseBlend
extends RefCounted
## Blend world-space bone poses after rebasing an imported paired clip.
## Interpolating the anchor and local bones separately causes large arcs when
## the next clip changes its canonical origin (notably north-south).

var previous: Array[Transform3D] = []
var elapsed: float = 0.0
var duration: float = 0.0
## Bones to blend, parents first (the clip-keyed ones; empty = all). The other
## bones are unkeyed helpers that follow their parents: blending all ~170
## re-wrote every global pose and cost up to ~10 ms per frame (27/11/2026).
var bones: PackedInt32Array = PackedInt32Array()
## Target rotation of each blended bone as used last frame (side kept).
var _turns: Array[Quaternion] = []


static func snapshot(skeleton: Skeleton3D) -> Array[Transform3D]:
	var poses: Array[Transform3D] = []
	for index: int in range(skeleton.get_bone_count()):
		poses.append(skeleton.global_transform * skeleton.get_bone_global_pose(index))
	return poses


static func continuous(target: Quaternion, reference: Quaternion) -> Quaternion:
	## The same rotation as `target`, written on the side of `reference`.
	## Example: continuous(Quaternion(0, 0, 0, -1), Quaternion.IDENTITY) -> (0, 0, 0, 1)
	return -target if target.dot(reference) < 0.0 else target


static func mix(from: Transform3D, to: Transform3D, turn: Quaternion, weight: float) -> Transform3D:
	## `from` towards `to`, turning to `turn` (the target rotation with its side
	## already chosen) without ever picking the shorter way again.
	var start_turn: Quaternion = from.basis.get_rotation_quaternion()
	var size: Vector3 = from.basis.get_scale().lerp(to.basis.get_scale(), weight)
	return Transform3D(
		Basis(start_turn.slerpni(turn, weight)).scaled_local(size),
		from.origin.lerp(to.origin, weight)
	)


func start(poses: Array[Transform3D], seconds: float) -> void:
	previous = poses
	elapsed = 0.0
	duration = seconds
	_turns.clear()


func active() -> bool:
	return elapsed < duration and not previous.is_empty()


func apply(skeleton: Skeleton3D, delta: float) -> void:
	if not active():
		return
	elapsed = minf(elapsed + delta, duration)
	var weight: float = smoothstep(0.0, 1.0, elapsed / duration)
	var inverse: Transform3D = skeleton.global_transform.affine_inverse()
	var world: Transform3D = skeleton.global_transform
	var order: PackedInt32Array = bones
	if order.is_empty():
		order = PackedInt32Array(range(skeleton.get_bone_count()))
	# Read every target first: writing a parent changes its children's globals.
	var targets: Array[Transform3D] = []
	targets.resize(order.size())
	for slot: int in range(order.size()):
		targets[slot] = world * skeleton.get_bone_global_pose(order[slot])
	var first_frame: bool = _turns.size() != order.size()
	if first_frame:
		_turns.clear()
	for slot: int in range(order.size()):
		var index: int = order[slot]
		var turn: Quaternion = targets[slot].basis.get_rotation_quaternion()
		# The side is chosen once, against the starting pose, and then kept from
		# frame to frame. Choosing the shorter way every frame swapped sides
		# when the target crossed 180 degrees: the winner's foot jumped 28 cm
		# while he stood up after the bout (measured 29/11/2026).
		if first_frame:
			_turns.append(continuous(turn, previous[index].basis.get_rotation_quaternion()))
		else:
			_turns[slot] = continuous(turn, _turns[slot])
		var mixed: Transform3D = mix(previous[index], targets[slot], _turns[slot], weight)
		skeleton.set_bone_global_pose(index, inverse * mixed)
