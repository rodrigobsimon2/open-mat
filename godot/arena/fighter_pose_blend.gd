class_name FighterPoseBlend
extends RefCounted
## Blend world-space bone poses after rebasing an imported paired clip.
## Interpolating the anchor and local bones separately causes large arcs when
## the next clip changes its canonical origin (notably north-south).

var previous: Array[Transform3D] = []
var elapsed: float = 0.0
var duration: float = 0.0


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
	var target: Array[Transform3D] = snapshot(skeleton)
	var inverse: Transform3D = skeleton.global_transform.affine_inverse()
	for index: int in range(target.size()):
		var mixed: Transform3D = previous[index].interpolate_with(target[index], weight)
		skeleton.set_bone_global_pose(index, inverse * mixed)
