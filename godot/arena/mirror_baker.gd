class_name MirrorBaker
extends RefCounted
## Provides "mirror/<clip>" for any paired clip. The original mirrors any
## animation by side (0x82e98138/0x82d70ff8); a rigid pair fit cannot.
## At run time the mirror is an alias: the canonical Animation registered under
## the mirror name, whose sampled pose FighterRig mirrors live (LiveMirror).
## bake() keeps the exact per-frame reflection for the offline library
## (tools/build_turtle_side_library.gd) and as the reference in tests; baking
## during the fight cost 203 ms for a 2.4 s clip (measured 29/11/2026).
## Example: MirrorBaker.ensure([fighter_a, fighter_b], "mirror/HG206_00")

const PREFIX: String = "mirror/"
const FPS: float = 60.0
static var _helper: FighterRig


static func ensure(rigs: Array[FighterRig], base: String) -> void:
	if not base.begins_with(PREFIX) or rigs.is_empty():
		return
	for role: String in ["A", "B"]:
		ensure_role(rigs, base, role)


static func ensure_role(rigs: Array[FighterRig], base: String, role: String) -> bool:
	## Bake one track of "mirror/<clip>"; true only when work was done.
	var canonical: String = base.trim_prefix(PREFIX)
	if (
		rigs.is_empty()
		or not base.begins_with(PREFIX)
		or rigs[0].has_clip(base + "_" + role)
		or not rigs[0].has_clip(canonical + "_" + role)
	):
		return false
	for rig: FighterRig in rigs:
		alias(rig, canonical + "_" + role)
	return true


static func alias(rig: FighterRig, clip: String) -> void:
	## Register the canonical clip itself as "mirror/<clip>".
	_library(rig).add_animation(clip, rig.anim_player.get_animation(clip))


static func is_alias(rig: FighterRig, clip: String) -> bool:
	## True for a "mirror/<clip>" that is the canonical Animation, not a baked one.
	## Example: is_alias(rig, "mirror/HG206_00_A") -> true after ensure()
	if not clip.begins_with(PREFIX) or not rig.has_clip(clip):
		return false
	var canonical: String = clip.trim_prefix(PREFIX)
	return (
		rig.has_clip(canonical)
		and rig.anim_player.get_animation(clip) == rig.anim_player.get_animation(canonical)
	)


static func alias_all(rig: FighterRig) -> int:
	## Alias every paired clip the mirror library does not hold yet, in one go
	## at load time: each later addition would make the player rebuild its
	## track cache mid-fight. The player hears of it once, at the end (see ExtraMotion._merge).
	## Returns how many were added.
	var library: AnimationLibrary = _library(rig)
	var last: String = ""
	var added: int = 0
	library.set_block_signals(true)
	for clip: String in rig.list_clip_names():
		var paired: bool = clip.ends_with("_A") or clip.ends_with("_B")
		if paired and not ("/" in clip) and not rig.has_clip(PREFIX + clip):
			alias(rig, clip)
			added += 1
			last = clip
	library.set_block_signals(false)
	if added > 0:
		library.animation_added.emit(last)
	return added


static func bake(source_rig: FighterRig, clip: String) -> Animation:
	## clip may name a library ("footwork/AA700_00_A"); the helper keys it flat.
	var helper: FighterRig = _helper_for(source_rig)
	var library: AnimationLibrary = helper.anim_player.get_animation_library("")
	var source: Animation = source_rig.anim_player.get_animation(clip)
	var key: String = clip.replace("/", "__")
	if library.has_animation(key):
		library.remove_animation(key)
	library.add_animation(key, source)
	# Only bones the original animates are keyed: the ~143 helper bones (fat,
	# twist, fingers, face) stay at their symmetric rest. Keying them mirrored
	# left them on the wrong side forever ("collapsed" mesh, operator 24/11/2026).
	var bones: PackedInt32Array = animated_bones(helper.skeleton, source)
	var result: Animation = _empty_clip(helper.skeleton, source.length, bones)
	for frame: int in range(roundi(source.length * FPS) + 1):
		var time: float = minf(frame / FPS, source.length)
		helper.skeleton.reset_bone_poses()
		helper.pose_clip_at(key, false, time)
		PairedMotionMirror.apply(helper.skeleton)
		_insert_pose(result, helper.skeleton, time, bones)
	return result


static func animated_bones(skeleton: Skeleton3D, animation: Animation) -> PackedInt32Array:
	## Bones with a track in the clip, plus their mirror partners.
	var bones: Dictionary = {}
	for track: int in range(animation.get_track_count()):
		var path: NodePath = animation.track_get_path(track)
		var bone: int = (
			skeleton.find_bone(String(path.get_subname(0))) if path.get_subname_count() else -1
		)
		if bone >= 0:
			bones[bone] = true
			bones[maxi(skeleton.find_bone(PairedMotionMirror.opposite_bone(skeleton.get_bone_name(bone))), bone)] = true
	var sorted: PackedInt32Array = PackedInt32Array(bones.keys())
	sorted.sort()
	return sorted


static func _helper_for(rig: FighterRig) -> FighterRig:
	if _helper == null or not is_instance_valid(_helper):
		_helper = FighterRig.new()
		_helper.visible = false
		rig.get_tree().root.add_child(_helper)
		_helper.setup(Color.WHITE)
	return _helper


static func _library(rig: FighterRig) -> AnimationLibrary:
	if not rig.anim_player.has_animation_library("mirror"):
		rig.anim_player.add_animation_library("mirror", AnimationLibrary.new())
	return rig.anim_player.get_animation_library("mirror")


static func _empty_clip(skeleton: Skeleton3D, length: float, bones: PackedInt32Array) -> Animation:
	var result: Animation = Animation.new()
	result.length = length
	for bone: int in bones:
		var path: NodePath = NodePath("Skeleton3D:" + skeleton.get_bone_name(bone))
		result.track_set_path(result.add_track(Animation.TYPE_POSITION_3D), path)
		result.track_set_path(result.add_track(Animation.TYPE_ROTATION_3D), path)
	return result


static func _insert_pose(
	animation: Animation, skeleton: Skeleton3D, time: float, bones: PackedInt32Array
) -> void:
	for index: int in range(bones.size()):
		animation.position_track_insert_key(
			index * 2, time, skeleton.get_bone_pose_position(bones[index])
		)
		animation.rotation_track_insert_key(
			index * 2 + 1, time, skeleton.get_bone_pose_rotation(bones[index])
		)
