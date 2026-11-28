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


static func snapshot(skeleton: Skeleton3D) -> Array[Transform3D]:
	var poses: Array[Transform3D] = []
	for index: int in range(skeleton.get_bone_count()):
		poses.append(skeleton.global_transform * skeleton.get_bone_global_pose(index))
	return poses


func start(poses: Array[Transform3D], seconds: float) -> void:
	previous = poses
	elapsed = 0.0
	duration = seconds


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
	for slot: int in range(order.size()):
		var index: int = order[slot]
		var mixed: Transform3D = previous[index].interpolate_with(targets[slot], weight)
		skeleton.set_bone_global_pose(index, inverse * mixed)
