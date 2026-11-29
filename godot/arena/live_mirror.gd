class_name LiveMirror
extends RefCounted
## Mirrors the pose the AnimationPlayer has just sampled, bone side for bone
## side, so "mirror/<clip>" can be the canonical clip itself played mirrored.
## The original mirrors any animation by side (0x82e98138/0x82d70ff8). The
## prototype used to bake a mirrored copy of each clip on first use: 203 ms for
## a 2.4 s clip, with 189 route clips in that situation, which stalled the fight
## whenever the position was on the mirrored side (measured 29/11/2026).
## Same reflection as PairedMotionMirror.apply (the offline baker's rule),
## limited to the bones the clips key.
## Example:
##   var mirror: LiveMirror = LiveMirror.new(rig.skeleton, rig.keyed_bones())
##   mirror.mark()                    # before the player advances
##   if mirror.was_sampled():         # the player wrote a fresh pose
##       mirror.apply()

const SENTINEL_BONE: String = "Bip Pelvis"
## A rotation no clip holds: the player overwrites it when it samples.
const SENTINEL: Quaternion = Quaternion(0.5377, -0.2262, 0.6113, 0.5347)

var skeleton: Skeleton3D
## Bones written back (keyed bones and their opposite sides), parents first.
var written: PackedInt32Array = PackedInt32Array()
var _sources: PackedInt32Array = PackedInt32Array()
var _parents: PackedInt32Array = PackedInt32Array()
var _post: Array[Transform3D] = []
var _order: PackedInt32Array = PackedInt32Array()
var _slot_of: Dictionary = {}
var _sentinel: int = -1
var _held: Quaternion = Quaternion.IDENTITY
var _marked: bool = false


func _init(target: Skeleton3D, keyed: PackedInt32Array) -> void:
	skeleton = target
	_sentinel = skeleton.find_bone(SENTINEL_BONE)
	var wanted: Dictionary = {}
	for bone: int in keyed:
		wanted[bone] = true
		wanted[_opposite(bone)] = true
	var needed: Dictionary = wanted.duplicate()
	for bone: int in wanted:
		var parent: int = skeleton.get_bone_parent(bone)
		while parent >= 0 and not needed.has(parent):
			needed[parent] = true
			parent = skeleton.get_bone_parent(parent)
	for bone: int in range(skeleton.get_bone_count()):  # index order: parents first
		if needed.has(bone):
			_add(bone, wanted.has(bone))


static func reflection() -> Transform3D:
	## Mirror across the fighter's sagittal plane (x -> -x).
	return Transform3D(Basis(Vector3(-1, 0, 0), Vector3.UP, Vector3.BACK), Vector3.ZERO)


func mark() -> void:
	## Leave a sentinel on a keyed bone; a player that samples replaces it.
	if _sentinel < 0:
		return
	_held = skeleton.get_bone_pose_rotation(_sentinel)
	skeleton.set_bone_pose_rotation(_sentinel, SENTINEL)
	_marked = true


func suspend() -> void:
	## Take the sentinel off while somebody reads the pose (a snapshot taken at a
	## loop seam caught it and the blend started 84 cm away, 29/11/2026).
	if _marked:
		skeleton.set_bone_pose_rotation(_sentinel, _held)


func resume() -> void:
	if _marked:
		skeleton.set_bone_pose_rotation(_sentinel, SENTINEL)


func was_sampled() -> bool:
	## True when the player wrote a pose since mark(); otherwise the pose of the
	## last frame (already mirrored) is put back untouched.
	if not _marked:
		return true
	_marked = false
	if not skeleton.get_bone_pose_rotation(_sentinel).is_equal_approx(SENTINEL):
		return true
	skeleton.set_bone_pose_rotation(_sentinel, _held)
	return false


func apply() -> void:
	## Replace the sampled pose of every written bone with its mirror image.
	var mirror: Transform3D = reflection()
	var globals: Array[Transform3D] = []
	for slot: int in range(_order.size()):
		globals.append(mirror * skeleton.get_bone_global_pose(_sources[slot]) * _post[slot])
	for slot: int in range(_order.size()):
		var bone: int = _order[slot]
		if bone not in written:
			continue
		var parent_slot: int = _slot_of.get(_parents[slot], -1)
		var local: Transform3D = (
			globals[slot]
			if parent_slot < 0
			else globals[parent_slot].affine_inverse() * globals[slot]
		)
		skeleton.set_bone_pose_position(bone, local.origin)
		skeleton.set_bone_pose_rotation(bone, local.basis.get_rotation_quaternion())


func _opposite(bone: int) -> int:
	var other: int = skeleton.find_bone(
		PairedMotionMirror.opposite_bone(skeleton.get_bone_name(bone))
	)
	return other if other >= 0 else bone


func _add(bone: int, is_written: bool) -> void:
	var source: int = _opposite(bone)
	_slot_of[bone] = _order.size()
	_order.append(bone)
	_sources.append(source)
	_parents.append(skeleton.get_bone_parent(bone))
	# Bone axes are not symmetric: reflect the deformation and restore the
	# target's bind axes (PairedMotionMirror.apply).
	_post.append(
		(
			skeleton.get_bone_global_rest(source).affine_inverse()
			* reflection()
			* skeleton.get_bone_global_rest(bone)
		)
	)
	if is_written:
		written.append(bone)
