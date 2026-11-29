class_name LimbDepenetration
extends RefCounted
## Keeps arms and legs out of the other fighter's trunk.
## What the original does (REA penetration_probe, ik_point_probe, 29/11/2026):
## each fighter carries 27 Havok rigid bodies (sys/ragd, "HAVOK_Fighter"), they
## collide with the other fighter's by default, and clip events 253/254 switch
## collision off and on between part groups that are meant to touch
## (0x82c1d560 -> 0x82bf3a58 -> filter update in 0x82bf3910; group table
## 0x83334158: 28/29 the arms, 30/31 the legs, 27 the trunk, 1-26 single parts).
## Prototype stand-in for that physics: a kinematic push. The elbow/knee and the
## wrist/ankle of each limb are moved out of the other trunk's capsules, whole
## limb segments out of the other fighter's segments (SegmentContact), and the
## limb is re-solved with two-bone IK, eased over a few frames. Radii are
## calibrated on the original holds, not read from the Havok shapes; which arm group is the left one is not decoded, so an
## exemption for one arm (or leg) exempts both.
## Example:
##   var contact: LimbDepenetration = LimbDepenetration.new()
##   contact.restore()  # before the rigs sample their clips
##   contact.apply(fighter_a, fighter_b, delta)  # after both rigs were posed

const EXEMPT_EVENT: int = 253
const RESTORE_EVENT: int = 254
const ARM_GROUPS: PackedInt32Array = [17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 28, 29]
const LEG_GROUPS: PackedInt32Array = [7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 30, 31]
## [upper bone, lower bone, end bone, is an arm].
const LIMBS: Array = [
	["Bip L UpperArm", "Bip L Forearm", "Bip L Hand", true],
	["Bip R UpperArm", "Bip R Forearm", "Bip R Hand", true],
	["Bip L Thigh", "Bip L Calf", "Bip L Foot", false],
	["Bip R Thigh", "Bip R Calf", "Bip R Foot", false],
]
## [from bone, to bone, radius in metres]. Calibrated 29/11/2026 on the 31 arena
## holds: the largest radii that leave the original poses almost untouched (7 of
## 496 joints move more than 1 cm; 15% larger and 16 do, 18% smaller and only
## the guard armbar does).
const TRUNK: Array = [
	["Bip Pelvis", "Bip Spine1", 0.11],
	["Bip Spine1", "Bip Neck", 0.12],
	["Bip Neck", "Bip Head", 0.075],
]
const JOINT_RADIUS_M: float = 0.038
const MIN_PUSH_M: float = 0.002
const ROOT_BONE: String = "Bip"
## Deepest correction of one joint: beyond it the clip itself is off.
const MAX_PUSH_M: float = 0.2
## Share of the remaining correction taken per 60 Hz frame.
const EASE_PER_FRAME: float = 0.35

var _pushes: Dictionary = {}
## [skeleton, bone, rotation] of every bone turned this frame. A held pose is
## not sampled again, so the push has to be undone before the next frame or it
## would pile up (and the twist bones would read it as the clip's own pose).
var _turned: Array = []
## [skeleton, bone, position] of every root bone moved this frame.
var _moved: Array = []
## Separation of the two trunks in use (eased), first fighter relative to the second.
var trunk_push: Vector3 = Vector3.ZERO


static func exempt_limbs(events: Array, frame: float) -> Vector2i:
	## (arms, legs) exempt at `frame`: 1 when an exemption for that kind of limb
	## is on and not yet restored. Example: [{kind = 253, frame = 0, a = 30}] at
	## frame 5 -> (0, 1).
	var active: Dictionary = {}
	for event: Dictionary in events:
		if float(event["frame"]) > frame:
			continue
		if int(event["kind"]) == EXEMPT_EVENT:
			active[int(event["a"])] = true
		elif int(event["kind"]) == RESTORE_EVENT:
			active.erase(int(event["a"]))
	var arms: int = 0
	var legs: int = 0
	for group: int in active:
		arms = maxi(arms, int(group in ARM_GROUPS))
		legs = maxi(legs, int(group in LEG_GROUPS))
	return Vector2i(arms, legs)


static func push_out(point: Vector3, radius: float, capsules: Array) -> Vector3:
	## Displacement that takes a sphere out of every capsule [a, b, radius].
	## Example: push_out(Vector3(0.1, 0, 0), 0.05, [[Vector3.ZERO, Vector3.UP, 0.2]]) -> (0.15, 0, 0)
	var push: Vector3 = Vector3.ZERO
	for capsule: Array in capsules:
		var moved: Vector3 = point + push
		var nearest: Vector3 = Geometry3D.get_closest_point_to_segment(
			moved, capsule[0], capsule[1]
		)
		var away: Vector3 = moved - nearest
		var depth: float = float(capsule[2]) + radius - away.length()
		if depth <= 0.0:
			continue
		if away.length() < 0.0001:  # dead on the axis: any way out across it
			away = ((capsule[1] as Vector3) - (capsule[0] as Vector3)).cross(Vector3.UP)
			away = away if away.length() > 0.0001 else Vector3.RIGHT
		push += away.normalized() * depth
	return push.limit_length(MAX_PUSH_M)


static func bend(
	root: Vector3, hint: Vector3, target: Vector3, upper_m: float, lower_m: float
) -> Vector3:
	## Middle joint of a two-bone chain reaching `target`, bent towards `hint`.
	## Example: bend(Vector3.ZERO, Vector3(0.3, 0.1, 0), Vector3(0.5, 0, 0), 0.3, 0.3) -> (0.25, 0.166, 0)
	var reach: Vector3 = target - root
	var distance: float = clampf(reach.length(), 0.001, upper_m + lower_m - 0.0005)
	var along: Vector3 = reach.normalized() if reach.length() > 0.0001 else Vector3.RIGHT
	var foot: float = (
		(upper_m * upper_m - lower_m * lower_m + distance * distance) / (2.0 * distance)
	)
	var height: float = sqrt(maxf(upper_m * upper_m - foot * foot, 0.0))
	var side: Vector3 = (hint - root) - along * (hint - root).dot(along)
	side = side.normalized() if side.length() > 0.0001 else along.cross(Vector3.UP).normalized()
	return root + along * foot + side * height


func restore() -> void:
	# Newest first: a bone turned twice in a frame (pinned, then pushed) must end
	# on the rotation it had before the first turn. In the other order the loop
	# seam captured a half-restored pose and the hand jumped 33 cm (29/11/2026).
	for at: int in range(_turned.size() - 1, -1, -1):
		var entry: Array = _turned[at]
		if is_instance_valid(entry[0]):
			(entry[0] as Skeleton3D).set_bone_pose_rotation(entry[1], entry[2])
	_turned.clear()
	for entry: Array in _moved:
		if is_instance_valid(entry[0]):
			(entry[0] as Skeleton3D).set_bone_pose_position(entry[1], entry[2])
	_moved.clear()


func apply(first: FighterRig, second: FighterRig, delta: float) -> void:
	# Both bodies are read before either is moved: two crossing limbs then give
	# way by the same half each.
	_separate_trunks(first, second, delta)
	var first_body: Array = SegmentContact.capsules_of(first)
	var second_body: Array = SegmentContact.capsules_of(second)
	_free_limbs(first, second, second_body, delta)
	_free_limbs(second, first, first_body, delta)


func _separate_trunks(first: FighterRig, second: FighterRig, delta: float) -> void:
	## Move both trunks out of each other (TrunkContact) and keep every hand and
	## foot where the clip had it, so grips and feet on the mat do not slide.
	var wanted: Vector3 = TrunkContact.separation(
		TrunkContact.with_limb_roots(first), TrunkContact.with_limb_roots(second)
	)
	var ease: float = 1.0 - pow(1.0 - EASE_PER_FRAME, maxf(delta, 0.0) * 60.0)
	trunk_push = trunk_push.lerp(wanted, ease)
	if trunk_push.length() < MIN_PUSH_M:
		return
	var parts: Array[Vector3] = TrunkContact.shares(
		trunk_push, first.get_pelvis_world_position().y, second.get_pelvis_world_position().y
	)
	_shift_trunk(first, parts[0])
	_shift_trunk(second, parts[1])


func _shift_trunk(rig: FighterRig, offset: Vector3) -> void:
	if offset.length() < 0.0005:
		return
	var ends: Array[Vector3] = []
	for names: Array in LIMBS:
		ends.append(rig.get_bone_world_position(names[2]))
	var skeleton: Skeleton3D = rig.skeleton
	var root: int = skeleton.find_bone(ROOT_BONE)
	var parent: int = skeleton.get_bone_parent(root)
	var frame: Basis = skeleton.global_basis
	if parent >= 0:
		frame *= skeleton.get_bone_global_pose(parent).basis
	_moved.append([skeleton, root, skeleton.get_bone_pose_position(root)])
	skeleton.set_bone_pose_position(
		root, skeleton.get_bone_pose_position(root) + frame.inverse() * offset
	)
	for index: int in range(LIMBS.size()):
		_pin_limb(rig, LIMBS[index], ends[index], offset)


func _pin_limb(rig: FighterRig, names: Array, target: Vector3, offset: Vector3) -> void:
	## After the trunk moved by `offset`, bend the limb so its end is back on `target`.
	var root: Vector3 = rig.get_bone_world_position(names[0])
	var middle: Vector3 = rig.get_bone_world_position(names[1])
	var end: Vector3 = rig.get_bone_world_position(names[2])
	var joint: Vector3 = bend(
		root, middle - offset * 0.5, target, root.distance_to(middle), middle.distance_to(end)
	)
	_turn(rig, names[0], middle - root, joint - root)
	_turn(rig, names[1], rig.get_bone_world_position(names[2]) - joint, target - joint)


func _free_limbs(mover: FighterRig, other: FighterRig, body: Array, delta: float) -> void:
	## The exemption events sit on the other fighter's clip and name the
	## partner's (the mover's) part groups.
	var exempt: Vector2i = exempt_limbs(
		AnimationCycle.events_for(other.current_clip()), other.current_position() * 60.0
	)
	var own: Vector2i = exempt_limbs(
		AnimationCycle.events_for(mover.current_clip()), mover.current_position() * 60.0
	)
	var trunk: Array = _trunk_capsules(other)
	var ease: float = 1.0 - pow(1.0 - EASE_PER_FRAME, maxf(delta, 0.0) * 60.0)
	for index: int in range(LIMBS.size()):
		var is_arm: bool = LIMBS[index][3]
		var free: bool = (exempt.x + own.x > 0) if is_arm else (exempt.y + own.y > 0)
		_free_limb(mover, index, [] if free else trunk, body, ease)


func _free_limb(rig: FighterRig, index: int, trunk: Array, body: Array, ease: float) -> void:
	var names: Array = LIMBS[index]
	var root: Vector3 = rig.get_bone_world_position(names[0])
	var middle: Vector3 = rig.get_bone_world_position(names[1])
	var end: Vector3 = rig.get_bone_world_position(names[2])
	var whole: Array[Vector3] = SegmentContact.limb_pushes(root, middle, end, names[3], body)
	var wanted: Array[Vector3] = [
		(push_out(middle, JOINT_RADIUS_M, trunk) + whole[0]).limit_length(MAX_PUSH_M),
		(push_out(end, JOINT_RADIUS_M, trunk) + whole[1]).limit_length(MAX_PUSH_M)
	]
	var key: Array = [rig.get_instance_id(), index]
	var shown: Array = _pushes.get(key, [Vector3.ZERO, Vector3.ZERO])
	shown = [
		(shown[0] as Vector3).lerp(wanted[0], ease), (shown[1] as Vector3).lerp(wanted[1], ease)
	]
	_pushes[key] = shown
	if (shown[0] as Vector3).length() + (shown[1] as Vector3).length() < MIN_PUSH_M:
		return
	var upper_m: float = root.distance_to(middle)
	var lower_m: float = middle.distance_to(end)
	var target: Vector3 = end + shown[1]
	var elbow: Vector3 = bend(root, middle + shown[0], target, upper_m, lower_m)
	_turn(rig, names[0], middle - root, elbow - root)
	_turn(rig, names[1], rig.get_bone_world_position(names[2]) - elbow, target - elbow)


func _turn(rig: FighterRig, bone: String, from: Vector3, to: Vector3) -> void:
	## Rotate a bone about its own origin so that `from` points along `to` (world).
	if from.length() < 0.0001 or to.length() < 0.0001:
		return
	var skeleton: Skeleton3D = rig.skeleton
	var index: int = skeleton.find_bone(bone)
	var to_local: Basis = skeleton.global_basis.orthonormalized().inverse()
	var swing: Quaternion = Quaternion(to_local * from.normalized(), to_local * to.normalized())
	_turned.append([skeleton, index, skeleton.get_bone_pose_rotation(index)])
	var pose: Transform3D = skeleton.get_bone_global_pose(index)
	pose.basis = Basis(swing) * pose.basis
	skeleton.set_bone_global_pose(index, pose)


static func _trunk_capsules(rig: FighterRig) -> Array:
	var capsules: Array = []
	for part: Array in TRUNK:
		capsules.append(
			[rig.get_bone_world_position(part[0]), rig.get_bone_world_position(part[1]), part[2]]
		)
	return capsules
