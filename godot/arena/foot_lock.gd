class_name FootLock
extends RefCounted
## Procedural stance footwork for the standing idle: each foot stays planted in
## the world and, when the body has carried it STEP_TRIGGER_M away from its
## stance spot, steps there in a short arc, one foot at a time (boxing
## step-drag), so the stance never crosses or switches. Legs use analytic
## two-bone IK (thigh/calf lengths kept, knee in its animated bend plane).
## Only active while the standing idle plays; grappling clips are untouched.
## Replaces the AA7xx pivot steps, which switch stance and opened the legs
## (operator, 24/11/2026). Example: rig.foot_lock = FootLock.new(rig, "AA000_00_A")

const LEGS: Array = [
	["Bip L Thigh", "Bip L Calf", "Bip L Foot"],
	["Bip R Thigh", "Bip R Calf", "Bip R Foot"],
]
const STEP_TRIGGER_M: float = 0.18  # moving: about 2 steps/s per foot at 1 m/s
const SETTLE_TRIGGER_M: float = 0.04
const MIN_STEP_S: float = 0.14
const MAX_STEP_S: float = 0.20
const LIFT_M: float = 0.05
const LEAD_S: float = 0.18  # land the foot ahead of the body's motion
const RESET_DISTANCE_M: float = 0.90
const EXTRA_REACH: float = 0.03  # step before the leg straightens this much past the idle
const MAX_REACH: float = 0.99  # and always before it is fully straight (it would drag)
const STRAIN_REACH: float = 0.98
var rig: FighterRig
var idle_clip: String
var planted: Array[Vector3] = []
var _from: Array[Vector3] = [Vector3.ZERO, Vector3.ZERO]
var _to: Array[Vector3] = [Vector3.ZERO, Vector3.ZERO]
var _elapsed: Array[float] = [-1.0, -1.0]  # < 0: planted
var _duration: Array[float] = [MIN_STEP_S, MIN_STEP_S]
var _last_origin: Vector3 = Vector3.INF
var _last_leg: int = -1
var velocity: Vector3 = Vector3.ZERO


func _init(owner: FighterRig, idle: String) -> void:
	## idle: this rig's standing clip ("AA000_00_A" for Blue, "AA000_00_B" for Red).
	rig = owner
	idle_clip = idle


func active() -> bool:
	return rig.current_clip() == idle_clip


func stepping(leg: int) -> bool:
	return _elapsed[leg] >= 0.0


func apply(delta: float) -> void:
	# A world-space pose blend (entering the idle) would fight the IK: restart clean.
	if not active() or delta <= 0.0 or rig.pose_blend.active():
		planted.clear()
		_elapsed = [-1.0, -1.0]
		_last_origin = Vector3.INF
		return
	_track_velocity(delta)
	# The idle's own feet (this frame) are the stance spots: they follow turns and sway.
	# Locks are horizontal only; height comes from the animation, so the arena's
	# floor support (which rests the lowest contact on the mat) cannot feed back.
	var wanted: Array[Vector3] = [_animated(0) + velocity * LEAD_S, _animated(1) + velocity * LEAD_S]
	if planted.is_empty() or _flat(planted[0] - wanted[0]) > RESET_DISTANCE_M or _flat(planted[1] - wanted[1]) > RESET_DISTANCE_M:
		planted = [wanted[0], wanted[1]]
		_elapsed = [-1.0, -1.0]
	for leg: int in [0, 1]:
		_advance(leg, delta)
	_maybe_step(wanted)
	for leg: int in [0, 1]:
		solve(rig.skeleton, LEGS[leg], rig.skeleton.global_transform.affine_inverse() * foot_target(leg))


func foot_target(leg: int) -> Vector3:
	## World position the foot bone goes to this frame (planted or mid-arc).
	var height: float = _animated(leg).y
	if not stepping(leg):
		return Vector3(planted[leg].x, height, planted[leg].z)
	var s: float = smoothstep(0.0, 1.0, _elapsed[leg] / _duration[leg])
	var flat: Vector3 = _from[leg].lerp(_to[leg], s)
	return Vector3(flat.x, height + LIFT_M * sin(PI * s), flat.z)


func _advance(leg: int, delta: float) -> void:
	if not stepping(leg):
		return
	_elapsed[leg] += delta
	if _elapsed[leg] >= _duration[leg]:
		planted[leg] = _to[leg]
		_elapsed[leg] = -1.0


func _maybe_step(wanted: Array[Vector3]) -> void:
	## Worst foot first, one foot in the air at a time: with both feet up the
	## arena's floor support would sink the body each frame (crouch).
	if stepping(0) or stepping(1):
		return
	var trigger: float = STEP_TRIGGER_M if velocity.length() > 0.05 else SETTLE_TRIGGER_M
	var errors: Array[float] = [_flat(wanted[0] - planted[0]), _flat(wanted[1] - planted[1])]
	for leg: int in [0, 1]:
		if reach_ratio(leg) > minf(reach_ratio(leg, _animated(leg)) + EXTRA_REACH, MAX_REACH):
			errors[leg] += 1.0  # urgent: about to leave the leg's reach
	var leg: int = 0 if errors[0] >= errors[1] else 1
	var other: int = 1 - leg
	# Alternate: after a step the other foot goes next unless this one is twice as far off.
	if leg == _last_leg and errors[other] > SETTLE_TRIGGER_M and errors[leg] < 2.0 * errors[other]:
		leg = other
	if errors[leg] <= trigger:
		return
	_duration[leg] = clampf(MIN_STEP_S + _flat(wanted[leg] - planted[leg]) * 0.3, MIN_STEP_S, MAX_STEP_S)
	_from[leg] = planted[leg]
	_to[leg] = wanted[leg] + velocity * _duration[leg]  # where the stance spot will be on landing
	_elapsed[leg] = 0.0
	_last_leg = leg


func strained() -> bool:
	## A planted leg near full reach while the other foot is in the air: the body
	## must wait for the landing instead of dragging the planted foot.
	if planted.is_empty() or not (stepping(0) or stepping(1)):
		return false
	var leg: int = 1 if stepping(0) else 0
	return reach_ratio(leg) > STRAIN_REACH


func reach_ratio(leg: int, foot: Vector3 = Vector3.INF) -> float:
	## Hip-to-foot distance over the leg's length (1.0 = straight leg); the
	## planted foot by default. The idle's front leg is already near 0.97.
	var bones: Array = LEGS[leg]
	var hip: Vector3 = rig.get_bone_world_position(bones[0])
	var knee: Vector3 = rig.get_bone_world_position(bones[1])
	var length: float = hip.distance_to(knee) + knee.distance_to(_animated(leg))
	var point: Vector3 = foot if foot != Vector3.INF else Vector3(planted[leg].x, _animated(leg).y, planted[leg].z)
	return hip.distance_to(point) / maxf(length, 0.001)


func _animated(leg: int) -> Vector3:
	return rig.get_bone_world_position(LEGS[leg][2])


func _track_velocity(delta: float) -> void:
	var origin: Vector3 = rig.global_position
	var measured: Vector3 = Vector3.ZERO if _last_origin == Vector3.INF else (origin - _last_origin) / delta
	measured.y = 0.0
	velocity = velocity.lerp(measured, 1.0 - exp(-12.0 * delta))
	_last_origin = origin


static func _flat(offset: Vector3) -> float:
	return Vector2(offset.x, offset.z).length()


static func solve(skeleton: Skeleton3D, leg: Array, target: Vector3) -> void:
	## Two-bone IK in skeleton space; target is where the foot bone origin goes.
	var thigh: int = skeleton.find_bone(leg[0])
	var calf: int = skeleton.find_bone(leg[1])
	var foot: int = skeleton.find_bone(leg[2])
	var hip_pose: Transform3D = skeleton.get_bone_global_pose(thigh)
	var knee_pose: Transform3D = skeleton.get_bone_global_pose(calf)
	var foot_pose: Transform3D = skeleton.get_bone_global_pose(foot)
	var knee: Vector3 = knee_position(hip_pose.origin, knee_pose.origin, foot_pose.origin, target)
	skeleton.set_bone_global_pose(thigh, _aim(hip_pose, knee_pose.origin, knee))
	var calf_now: Transform3D = skeleton.get_bone_global_pose(calf)
	# Aim from where the foot is NOW (the thigh turn already carried the calf).
	skeleton.set_bone_global_pose(calf, _aim(calf_now, skeleton.get_bone_global_pose(foot).origin, target))
	var reached: Vector3 = knee + (target - knee).normalized() * knee_pose.origin.distance_to(foot_pose.origin)
	skeleton.set_bone_global_pose(foot, Transform3D(foot_pose.basis, reached))  # never stretch the calf


static func knee_position(hip: Vector3, knee: Vector3, ankle: Vector3, target: Vector3) -> Vector3:
	## Law of cosines with the animated knee bend as the pole direction.
	var upper: float = hip.distance_to(knee)
	var lower: float = knee.distance_to(ankle)
	var reach: Vector3 = target - hip
	var distance: float = clampf(reach.length(), absf(upper - lower) + 0.001, upper + lower - 0.001)
	var axis: Vector3 = reach.normalized()
	var bend: Vector3 = (knee - hip) - axis * (knee - hip).dot(axis)
	bend = bend.normalized() if bend.length() > 0.0001 else axis.cross(Vector3.RIGHT).normalized()
	var cosine: float = clampf((upper * upper + distance * distance - lower * lower) / (2.0 * upper * distance), -1.0, 1.0)
	return hip + axis * upper * cosine + bend * upper * sqrt(1.0 - cosine * cosine)


static func _aim(pose: Transform3D, from_point: Vector3, to_point: Vector3) -> Transform3D:
	## Rotate pose about its origin so the direction to from_point points at to_point.
	var current: Vector3 = (from_point - pose.origin).normalized()
	var wanted: Vector3 = (to_point - pose.origin).normalized()
	if current.is_zero_approx() or wanted.is_zero_approx() or current.is_equal_approx(wanted):
		return pose
	var turn: Quaternion = Quaternion(current, wanted)
	return Transform3D(Basis(turn) * pose.basis, pose.origin)
