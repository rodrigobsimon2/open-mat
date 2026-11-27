class_name StandingLocomotion
extends RefCounted
## Camera-relative standing footwork. The body glides with eased acceleration
## while the original stance idle (AA000: guard, breathing) keeps playing, and
## FootLock plants and steps each foot procedurally so the stance stays firm.
## History (24/11/2026): in-place loops at constant speed looked stiff; the
## original AA7xx steps are stance-switching pivots (not LS walking: the waza
## tables bind AA2xx/AA6xx only to RS feints/lunges) and opened the legs.
## Example: locomotion.advance(left_stick, delta, camera.global_basis)

const IDLE_CLIP: String = "AA000_00_A"
const SPEED_MPS: float = 1.00  # forward; original AA steps travel ~0.9 m/s
const BACKWARD_SCALE: float = 0.70  # fighters retreat slower; the straight front leg must keep up
const LATERAL_SCALE: float = 0.85
const STRAINED_SCALE: float = 0.25
const ACCELERATION: float = 9.0  # exponential approach rate (1/s)
const BODY_DISTANCE_M: float = 0.84
const DEADZONE: float = 0.20
const MAX_TICK_S: float = 1.0 / 30.0
var first: FighterRig
var second: FighterRig
var velocity: Vector3 = Vector3.ZERO
var second_velocity: Vector3 = Vector3.ZERO


func setup(blue: FighterRig, red: FighterRig) -> void:
	first = blue
	second = red
	first.foot_lock = FootLock.new(first, IDLE_CLIP)
	second.foot_lock = FootLock.new(second, "AA000_00_B")


func advance(stick: Vector2, delta: float, camera_basis: Basis) -> void:
	var desired: Vector3 = _camera_direction(stick, camera_basis)
	desired *= SPEED_MPS * direction_scale(desired, first.global_basis.z)
	if first.foot_lock != null and first.foot_lock.strained():
		desired *= STRAINED_SCALE  # wait for the swinging foot to land
	var remaining: float = maxf(delta, 0.0) if is_finite(delta) else 0.0
	while remaining > 0.0:
		var tick: float = minf(remaining, MAX_TICK_S)
		velocity = velocity.lerp(desired, 1.0 - exp(-ACCELERATION * tick))
		move_world(velocity * tick)
		remaining -= tick
	if desired == Vector3.ZERO and velocity.length() < 0.02:
		velocity = Vector3.ZERO
	_face_opponent(first, second, false, delta)
	_face_opponent(second, first, true, delta)
	first.play_clip(IDLE_CLIP, true, 0.18)


static func direction_scale(direction: Vector3, facing: Vector3) -> float:
	## 1.0 toward the opponent, LATERAL_SCALE sideways, BACKWARD_SCALE away.
	if direction.is_zero_approx():
		return 1.0
	var along: float = Vector2(direction.x, direction.z).normalized().dot(Vector2(facing.x, facing.z).normalized())
	return lerpf(LATERAL_SCALE, 1.0, along) if along >= 0.0 else lerpf(LATERAL_SCALE, BACKWARD_SCALE, -along)


func advance_second(desired_world: Vector3, delta: float) -> void:
	## CPU footwork for Fighter B with the same speeds and easing as the player.
	## Example: locomotion.advance_second(direction_to_blue, delta)
	var toward: Vector3 = first.get_bip_world_position() - second.get_bip_world_position()
	var desired: Vector3 = desired_world.limit_length(1.0) * SPEED_MPS * direction_scale(desired_world, toward)
	if second.foot_lock != null and second.foot_lock.strained():
		desired *= STRAINED_SCALE
	var remaining: float = maxf(delta, 0.0) if is_finite(delta) else 0.0
	while remaining > 0.0:
		var tick: float = minf(remaining, MAX_TICK_S)
		second_velocity = second_velocity.lerp(desired, 1.0 - exp(-ACCELERATION * tick))
		_move_fighter(second, first, second_velocity * tick)
		remaining -= tick
	if desired == Vector3.ZERO and second_velocity.length() < 0.02:
		second_velocity = Vector3.ZERO


func move_world(displacement: Vector3) -> void:
	## Sweep the moving body against the opponent, preserving tangential movement.
	_move_fighter(first, second, displacement)


static func _move_fighter(mover: FighterRig, other_fighter: FighterRig, displacement: Vector3) -> void:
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


static func _face_opponent(fighter: FighterRig, opponent: FighterRig, mirrored: bool, delta: float) -> void:
	var pivot: Vector3 = fighter.get_bip_world_position()
	var direction: Vector3 = opponent.get_bip_world_position() - pivot
	if Vector2(direction.x, direction.z).length() < 0.01:
		return
	var yaw: float = atan2(direction.x, direction.z) + (PI if mirrored else 0.0)
	var target: Quaternion = Basis(Vector3.UP, yaw).get_rotation_quaternion()
	fighter.global_basis = Basis(fighter.global_basis.get_rotation_quaternion().slerp(target, 1.0 - exp(-10.0 * maxf(delta, 0.0))))
	fighter.global_position += pivot - fighter.get_bip_world_position()
