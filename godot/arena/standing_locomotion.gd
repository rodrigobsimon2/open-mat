class_name StandingLocomotion
extends RefCounted
## Camera-relative standing footwork. Each fighter walks with the original
## eight-direction cycles blended by direction (DirectionalWalk: AK100_00..07,
## 1.33-1.54 m/s, as the original picks them) over the original stance idle
## (AA000); FootLock keeps the feet planted while standing still and turning.
## History: in-place loops at constant speed looked stiff (24/11/2026); the
## AA7xx steps are stance-switching pivots bound to RS, not LS walking; gliding
## the idle with procedural steps (24-28/11/2026) was firm but not the
## original's movement (operator 28/11/2026: locomotion and fluidity are what
## bother him most).
## Example: locomotion.advance(left_stick, delta, camera.global_basis)

const IDLE_CLIP: String = "AA000_00_A"
const SECOND_IDLE_CLIP: String = "AA000_00_B"
const BODY_DISTANCE_M: float = 0.84
const DEADZONE: float = 0.20
var first: FighterRig
var second: FighterRig
var first_walk: DirectionalWalk
var second_walk: DirectionalWalk


func setup(blue: FighterRig, red: FighterRig) -> void:
	first = blue
	second = red
	for rig: FighterRig in [first, second]:
		ExtraMotion.install(rig, ExtraMotion.NAVIGATION_PATH)
	first.foot_lock = FootLock.new(first, IDLE_CLIP)
	second.foot_lock = FootLock.new(second, SECOND_IDLE_CLIP)
	first_walk = DirectionalWalk.new(first, [IDLE_CLIP])
	second_walk = DirectionalWalk.new(second, [SECOND_IDLE_CLIP])
	first.walk_layer = first_walk
	second.walk_layer = second_walk


func advance(stick: Vector2, delta: float, camera_basis: Basis) -> void:
	var desired: Vector3 = _camera_direction(stick, camera_basis)
	_walk(first_walk, first, second, desired, delta)
	_face_opponent(first, second, false, delta)
	_face_opponent(second, first, true, delta)
	first.play_clip(IDLE_CLIP, true, 0.18)


func advance_second(desired_world: Vector3, delta: float) -> void:
	## CPU footwork for Fighter B with the same cycles as the player.
	## Example: locomotion.advance_second(direction_to_blue, delta)
	var desired: Vector3 = desired_world.limit_length(1.0)
	_walk(second_walk, second, first, desired, delta)


static func _walk(
	walk: DirectionalWalk, mover: FighterRig, other: FighterRig, desired: Vector3, delta: float
) -> void:
	## Move by the cycle's own travel and tell it how much of the step the
	## opponent's body let through.
	var intended: Vector3 = walk.advance(desired, desired.length(), delta)
	var before: Vector3 = mover.global_position
	_move_fighter(mover, other, intended)
	if intended.length() > 0.0001:
		walk.traction = clampf(
			(mover.global_position - before).length() / intended.length(), 0.0, 1.0
		)
	elif desired == Vector3.ZERO:
		walk.traction = 1.0


func move_world(displacement: Vector3) -> void:
	## Sweep the moving body against the opponent, preserving tangential movement.
	_move_fighter(first, second, displacement)


static func _move_fighter(
	mover: FighterRig, other_fighter: FighterRig, displacement: Vector3
) -> void:
	var origin: Vector3 = mover.get_bip_world_position()
	var other: Vector3 = other_fighter.get_bip_world_position()
	var start: Vector2 = Vector2(origin.x - other.x, origin.z - other.z)
	var corrected: Vector2 = _body_slide(start, Vector2(displacement.x, displacement.z))
	mover.global_position += Vector3(corrected.x, 0.0, corrected.y)


static func _camera_direction(stick: Vector2, camera_basis: Basis) -> Vector3:
	if stick.length() <= DEADZONE:
		return Vector3.ZERO
	var forward: Vector3 = -camera_basis.z
	forward.y = 0.0
	var right: Vector3 = camera_basis.x
	right.y = 0.0
	var strength: float = minf(1.0, (stick.length() - DEADZONE) / (1.0 - DEADZONE))
	return (right.normalized() * stick.x - forward.normalized() * stick.y).normalized() * strength


static func _body_slide(start: Vector2, motion: Vector2) -> Vector2:
	if motion.is_zero_approx():
		return Vector2.ZERO
	var closest_time: float = clampf(-start.dot(motion) / motion.length_squared(), 0.0, 1.0)
	var closest: Vector2 = start + motion * closest_time
	if closest.length() >= BODY_DISTANCE_M:
		return motion
	var normal: Vector2 = start.normalized() if start.length() > 0.001 else Vector2.DOWN
	var tangent: Vector2 = motion - normal * minf(0.0, motion.dot(normal))
	var target: Vector2 = start + tangent
	if target.length() < BODY_DISTANCE_M:
		target = normal * BODY_DISTANCE_M
	return target - start


static func _face_opponent(
	fighter: FighterRig, opponent: FighterRig, mirrored: bool, delta: float
) -> void:
	var pivot: Vector3 = fighter.get_bip_world_position()
	var direction: Vector3 = opponent.get_bip_world_position() - pivot
	if Vector2(direction.x, direction.z).length() < 0.01:
		return
	var yaw: float = atan2(direction.x, direction.z) + (PI if mirrored else 0.0)
	var target: Quaternion = Basis(Vector3.UP, yaw).get_rotation_quaternion()
	fighter.global_basis = Basis(
		fighter.global_basis.get_rotation_quaternion().slerp(
			target, 1.0 - exp(-10.0 * maxf(delta, 0.0))
		)
	)
	fighter.global_position += pivot - fighter.get_bip_world_position()
