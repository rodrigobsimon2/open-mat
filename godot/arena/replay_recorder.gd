class_name ReplayRecorder
extends RefCounted
## Rolling recording of the visible pose of a set of rigs (fighters and the
## referee) for the finish replay: each physics frame keeps every rig's world
## transform and all bone poses (position + rotation). freeze() stops the
## recording so the finish stays in the buffer while the ceremony runs.
## Example: recorder.record([a, b, ref]); recorder.freeze(); recorder.apply(rigs, 0.5)

const SECONDS: float = 8.0
const RATE: float = 60.0


class Frame:
	var transforms: Array[Transform3D] = []
	var positions: Array[PackedVector3Array] = []
	var rotations: Array[PackedFloat32Array] = []


var frames: Array[Frame] = []
var frozen: bool = false
## Index of the frame recorded at the moment the bout ended (tapout).
var finish_index: int = -1


func clear() -> void:
	frames.clear()
	frozen = false
	finish_index = -1


func capacity() -> int:
	return int(SECONDS * RATE)


func record(rigs: Array[FighterRig]) -> void:
	if frozen:
		return
	var frame: Frame = Frame.new()
	for rig: FighterRig in rigs:
		frame.transforms.append(rig.global_transform)
		var skeleton: Skeleton3D = rig.skeleton
		var positions: PackedVector3Array = PackedVector3Array()
		var rotations: PackedFloat32Array = PackedFloat32Array()
		positions.resize(skeleton.get_bone_count())
		rotations.resize(skeleton.get_bone_count() * 4)
		for bone: int in range(skeleton.get_bone_count()):
			positions[bone] = skeleton.get_bone_pose_position(bone)
			var rotation: Quaternion = skeleton.get_bone_pose_rotation(bone)
			rotations[bone * 4] = rotation.x
			rotations[bone * 4 + 1] = rotation.y
			rotations[bone * 4 + 2] = rotation.z
			rotations[bone * 4 + 3] = rotation.w
		frame.positions.append(positions)
		frame.rotations.append(rotations)
	frames.append(frame)
	if frames.size() > capacity():
		frames.remove_at(0)
		finish_index -= 1


func mark_finish() -> void:
	finish_index = frames.size() - 1


func freeze() -> void:
	frozen = true


func window(before_s: float, after_s: float) -> Vector2i:
	## Frame range [start, end] around the finish (clamped to what was recorded).
	if frames.is_empty():
		return Vector2i(0, -1)
	var finish: int = finish_index if finish_index >= 0 else frames.size() - 1
	var start: int = maxi(0, finish - int(before_s * RATE))
	var end: int = mini(frames.size() - 1, finish + int(after_s * RATE))
	return Vector2i(start, end)


func apply(rigs: Array[FighterRig], frame_position: float) -> void:
	## Pose the rigs at a fractional frame index (linear/slerp between frames).
	if frames.is_empty():
		return
	var index: int = clampi(int(floor(frame_position)), 0, frames.size() - 1)
	var next: int = mini(index + 1, frames.size() - 1)
	var weight: float = clampf(frame_position - float(index), 0.0, 1.0)
	var first: Frame = frames[index]
	var second: Frame = frames[next]
	for slot: int in range(mini(rigs.size(), first.transforms.size())):
		var rig: FighterRig = rigs[slot]
		rig.global_transform = first.transforms[slot].interpolate_with(
			second.transforms[slot], weight
		)
		var skeleton: Skeleton3D = rig.skeleton
		for bone: int in range(skeleton.get_bone_count()):
			skeleton.set_bone_pose_position(
				bone, first.positions[slot][bone].lerp(second.positions[slot][bone], weight)
			)
			skeleton.set_bone_pose_rotation(
				bone,
				_quat(first.rotations[slot], bone).slerp(
					_quat(second.rotations[slot], bone), weight
				)
			)


static func _quat(values: PackedFloat32Array, bone: int) -> Quaternion:
	var base: int = bone * 4
	var rotation: Quaternion = Quaternion(
		values[base], values[base + 1], values[base + 2], values[base + 3]
	)
	return rotation.normalized()
