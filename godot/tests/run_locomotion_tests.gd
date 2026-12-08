extends SceneTree
## Actual imported rigs: free LS, independent RS, guarded steps and eight walls.

var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0


## Mean drift of the slower toe per frame at 60 Hz. The decoded AK100 clips
## themselves still slide 3-20 mm per frame on the stance toe (the fine residual
## rotation of the wide navigation descriptors is not decoded yet,
## AGENTS.md): this guards against making it worse.
const MAX_MEAN_TOE_DRIFT_M: float = 0.015


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_arena = load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_free_movement()
	_test_stick_separation()
	_test_sector_mix()
	_test_walk_cycles()
	_test_walk_direction_change()
	_test_foot_lock()
	_test_no_helper_bone_drift()
	_test_wall_contacts()
	_test_thin_bars()
	_arena.free()
	print("Godot locomotion tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _reset(state: String = "NEUTRAL") -> void:
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.transform = Transform3D.IDENTITY
	_arena.fighter_b.transform = Transform3D.IDENTITY
	_arena.pending_state = ""
	_arena.pending_slot = ""
	_arena._enter_idle_state(state)
	_arena.fighter_a.advance_pose(0.35)
	_arena.fighter_b.advance_pose(0.35)
	_arena.grapple_anchor.position.x = 0.0
	_arena.grapple_anchor.position.z = 0.0


func _test_free_movement() -> void:
	_reset()
	var opponent: Vector3 = _arena.fighter_b.get_bip_world_position()
	var before: Vector3 = _arena.fighter_a.get_bip_world_position()
	_arena.locomotion.advance(Vector2.RIGHT, 0.5, Basis.IDENTITY)
	var after: Vector3 = _arena.fighter_a.get_bip_world_position()
	_expect(after.x > before.x + 0.25, "LS right moves sideways (%.2f m)" % (after.x - before.x))
	_expect(absf(after.z - before.z) < 0.01, "lateral movement has no forced forward motion")
	_expect(opponent.distance_to(_arena.fighter_b.get_bip_world_position()) < 0.001, "walking does not push opponent")
	_arena.locomotion.move_world(Vector3(0, 0, -3.0))
	_expect(_arena._fighter_distance_m() > 3.0, "retreat is not tethered to 2.6 m")
	_arena.locomotion.move_world(opponent - _arena.fighter_a.get_bip_world_position())
	_expect(_arena._fighter_distance_m() >= StandingLocomotion.BODY_DISTANCE_M - 0.001, "body sweep prevents crossing opponent")
	_expect(_arena.state_machine.current_state == "NEUTRAL" and not _arena.is_transitioning, "LS never starts clinch")
	_expect(StandingLocomotion._camera_direction(Vector2(0.1, 0), Basis.IDENTITY) == Vector3.ZERO, "left stick drift ignored")
	var rotated: Vector3 = StandingLocomotion._camera_direction(Vector2.UP, Basis(Vector3.UP, PI / 2))
	_expect(rotated.x < -0.99 and absf(rotated.z) < 0.001, "movement follows camera orientation")


func _test_stick_separation() -> void:
	var gesture: StickGesture = StickGesture.new()
	for _frame: int in range(180):
		_expect(not gesture.consume(Vector2.ZERO, Vector2.UP, true), "LS cannot arm a clinch while walking")
	_expect(not gesture.consume(Vector2.RIGHT, Vector2.ZERO, true), "no queued RS after walking")
	gesture.consume(Vector2.ZERO, Vector2.ZERO, true)
	_expect(not gesture.consume(Vector2(0.3, -0.2), Vector2.ZERO, true), "RS drift cannot grapple")
	_expect(gesture.consume(Vector2.RIGHT, Vector2.ZERO, true), "deliberate RS flick enters clinch without R1")
	_expect(not gesture.consume(Vector2.RIGHT, Vector2.ZERO, true), "held RS cannot repeat collar tie")
	_expect(not InputMap.has_action("grapple_engage"), "no new R1 requirement")


func _step(stick: Vector2) -> void:
	ArenaControls.apply_footwork(_arena, stick, 1.0 / 60.0)
	_arena.fighter_b.advance_pose(1.0 / 60.0)
	_arena.fighter_a.advance_pose(1.0 / 60.0)
	_arena._clamp_fighters_above_tatame()


func _test_sector_mix() -> void:
	# Original selection (0x82d7b590 / 0x82d7ab48 / 0x82e47bf8).
	_expect(DirectionalWalk.sector_mix(Vector2(0.0, 1.0)) == Vector3(0, 1, 0), "forward: AK100_00 alone")
	_expect(DirectionalWalk.sector_mix(Vector2(-1.0, 0.0)).x == 2, "to -X: AK100_02")
	_expect(DirectionalWalk.sector_mix(Vector2(0.0, -1.0)).x == 4, "back: AK100_04")
	_expect(DirectionalWalk.sector_mix(Vector2(1.0, 0.0)).x == 6, "to +X: AK100_06")
	var halfway: Vector3 = DirectionalWalk.sector_mix(_heading(-67.5))
	_expect(halfway.x == 1 and halfway.y == 2 and is_equal_approx(halfway.z, 0.5), "mid sector: even mix of the two neighbours (%s)" % halfway)
	var wrapped: Vector3 = DirectionalWalk.sector_mix(_heading(22.5))
	_expect(wrapped.x == 7 and wrapped.y == 0, "the last sector wraps to AK100_00 (%s)" % wrapped)
	_expect(is_equal_approx(DirectionalWalk.ease_fraction(0.25), 0.0625), "cubic ease inside the sector")
	_expect(is_equal_approx(DirectionalWalk.ease_fraction(0.75), 0.9375), "mirrored above one half")


static func _floor_distance(a: Vector3, b: Vector3) -> float:
	return Vector2(a.x - b.x, a.z - b.z).length()


static func _heading(degrees: float) -> Vector2:
	## Unit direction in the fighter's frame, measured from straight ahead towards +X.
	return Vector2(sin(deg_to_rad(degrees)), cos(deg_to_rad(degrees)))


func _test_walk_cycles() -> void:
	## The original AK100 cycles carry the body at their own speed; a planted
	## foot drifts no more than the decoded clip and the stance does not sink.
	var walk: DirectionalWalk = _arena.locomotion.first_walk
	_expect(walk.ready() and _arena.locomotion.second_walk.ready(), "both fighters have the eight walk cycles")
	_expect(_arena.fighter_a.foot_lock != null and _arena.fighter_b.foot_lock != null, "both keep planted feet when standing still")
	# LS left walks into the opponent with this camera (covered by the body sweep test).
	for stick: Vector2 in [Vector2.UP, Vector2.RIGHT, Vector2.DOWN, Vector2(1.0, -1.0).normalized()]:
		_reset()
		for _frame: int in range(30):
			_step(Vector2.ZERO)
		var idle_pelvis: float = _arena.fighter_a.get_pelvis_world_position().y
		for _frame: int in range(30):
			_step(stick)
		var start: Vector3 = _arena.fighter_a.global_position
		var previous: Array[Vector3] = []
		var drift: float = 0.0
		var lowest: float = INF
		var mat_gap: float = 0.0
		for _frame: int in range(45):
			_step(stick)
			var toes: Array[Vector3] = [_arena.fighter_a.get_bone_world_position("Bip L Toe0"), _arena.fighter_a.get_bone_world_position("Bip R Toe0")]
			if not previous.is_empty():
				drift += minf(_floor_distance(toes[0], previous[0]), _floor_distance(toes[1], previous[1])) / 44.0
			lowest = minf(lowest, _arena.fighter_a.get_pelvis_world_position().y)
			mat_gap = maxf(mat_gap, absf(_arena._mat_a.lift()))
			previous = toes
		var speed: float = (_arena.fighter_a.global_position - start).length() / 0.75
		_expect(speed > 1.25 and speed < 1.6, "LS %s: original walk speed (%.2f m/s)" % [stick, speed])
		_expect(mat_gap < 0.005, "LS %s: visible foot stays supported through the stride (%.3f m)" % [stick, mat_gap])
		_expect(drift < MAX_MEAN_TOE_DRIFT_M, "LS %s: the slower toe drifts no more than the decoded clip (%.4f m/frame)" % [stick, drift])
		_expect(lowest > idle_pelvis - 0.08, "LS %s: no crouch (pelvis %.2f vs idle %.2f)" % [stick, lowest, idle_pelvis])
		_expect(walk.moving() and not _arena.fighter_a.foot_lock.stepping(0), "LS %s: the cycle places the feet, not the procedural steps" % stick)
		for _frame: int in range(30):
			_step(Vector2.ZERO)
		_expect(not walk.moving(), "LS released: back to the stance idle")
	# Regression (capture 28/11/2026): walking into the opponent he marched on the spot.
	_reset()
	for _frame: int in range(120):
		_step(Vector2.LEFT)
	_expect(_arena._fighter_distance_m() < StandingLocomotion.BODY_DISTANCE_M + 0.05, "LS into the opponent: stopped at his body")
	_expect(walk.weight < 0.35, "held by the opponent: the walk cycle fades instead of marching in place (%.2f)" % walk.weight)


func _test_walk_direction_change() -> void:
	# Regression (29/11/2026): changing the stick from "back" to a diagonal
	# swapped the walk clips in one frame and both feet jumped 61 cm.
	_expect(is_equal_approx(DirectionalWalk.sector_of(Vector2(0.0, 1.0)), 0.0), "straight ahead is sector 0")
	_expect(is_equal_approx(DirectionalWalk.turned_sector(7.5, 0.5, 0.4), 7.9), "the direction turns the short way round")
	_expect(is_equal_approx(DirectionalWalk.turned_sector(1.0, 1.2, 0.4), 1.2), "and stops on the asked direction")
	_expect(DirectionalWalk.mix_at(3.0) == Vector3(3.0, 4.0, 0.0), "a whole sector is one clip")
	_reset()
	var rig: FighterRig = _arena.fighter_a
	var walk: DirectionalWalk = rig.walk_layer
	var step: float = 1.0 / 60.0
	var directions: Array[Vector3] = [Vector3.BACK, Vector3(1.0, 0.0, -1.0).normalized(), Vector3.LEFT, Vector3.FORWARD]
	var widest: float = 0.0
	var last: Vector3 = Vector3.ZERO
	var frame: int = 0
	for direction: Vector3 in directions:
		for _i: int in range(50):
			rig.global_position += walk.advance(direction, 1.0, step)
			rig.advance_pose(step)
			var foot: Vector3 = rig.get_bone_world_position("Bip L Foot")
			if frame > 0:
				widest = maxf(widest, foot.distance_to(last))
			last = foot
			frame += 1
	_expect(widest < 0.12, "no foot jumps when the walk changes direction (%.2f m in one frame)" % widest)
	for _i: int in range(40):
		rig.global_position += walk.advance(Vector3.ZERO, 0.0, step)
		rig.advance_pose(step)
	_reset()


func _test_foot_lock() -> void:
	var hip: Vector3 = Vector3(0, 0.9, 0)
	var knee: Vector3 = Vector3(0, 0.5, 0.05)
	var ankle: Vector3 = Vector3(0, 0.1, 0)
	var target: Vector3 = Vector3(0.1, 0.12, 0.05)
	var solved: Vector3 = FootLock.knee_position(hip, knee, ankle, target)
	_expect(is_equal_approx(solved.distance_to(hip), hip.distance_to(knee)), "thigh length kept")
	_expect(absf(solved.distance_to(target) - knee.distance_to(ankle)) < 0.001, "calf length kept")
	_expect((solved - hip).dot(Vector3(0, 0, 1)) > 0.0, "knee bends the animated way")
	_reset()
	_arena._enter_idle_state("GROUND_MOUNT")
	_expect(not _arena.fighter_a.foot_lock.active(), "foot lock is off for grappling clips")
	_arena._enter_idle_state("NEUTRAL")


func _test_no_helper_bone_drift() -> void:
	## Regression (operator screenshots 24/11/2026): fingers/fat/twist bones must not
	## drift after mirrored clips or walking.
	_reset()
	for frame: int in range(120):
		_step(Vector2(cos(frame * 0.05), sin(frame * 0.05)))
	_arena.turtle_side.side = -1
	_arena._enter_idle_state("GROUND_BACKSIDECTRL")
	for _frame: int in range(40):  # past the 0.45 s world-space blend
		_step(Vector2.ZERO)
	for rig: FighterRig in [_arena.fighter_a, _arena.fighter_b]:
		var skeleton: Skeleton3D = rig.skeleton
		var worst: float = 0.0
		for bone: int in range(skeleton.get_bone_count()):
			var parent: int = skeleton.get_bone_parent(bone)
			if parent < 1:
				continue
			var rest: float = skeleton.get_bone_global_rest(bone).origin.distance_to(skeleton.get_bone_global_rest(parent).origin)
			var now: float = skeleton.get_bone_global_pose(bone).origin.distance_to(skeleton.get_bone_global_pose(parent).origin)
			worst = maxf(worst, absf(now - rest))
		_expect(worst < 0.05, "%s bones keep their lengths after walking + mirrored turtle (%.3f m)" % [rig.name, worst])
	_arena.turtle_side.side = 1


func _test_wall_contacts() -> void:
	for state: String in ["NEUTRAL", "GROUND_SIDECTRL", "SUBMIT_ARMBAR_MOUNT"]:
		for normal: Vector2 in OctagonBoundary.WALL_NORMALS:
			_reset(state)
			_arena.grapple_anchor.position.x = normal.x * 5.5
			_arena.grapple_anchor.position.z = normal.y * 5.5
			var distance: float = _arena._fighter_distance_m()
			_arena._clamp_fighters_above_tatame()
			_expect(_inside_walls(_arena.fighter_a) and _inside_walls(_arena.fighter_b), "both fighters blocked by every cage wall: " + state)
			if state != "NEUTRAL":
				_expect(absf(_arena._fighter_distance_m() - distance) < 0.001, "wall correction preserves paired contact")
			var lift_a: float = _arena._mat_a.lift()
			var lift_b: float = _arena._mat_b.lift()
			# Engaged, a lying body presses into the mat (MatContact.GIVE_M).
			var rest: float = maxf(lift_a, lift_b) if state == "NEUTRAL" else MatContact.pair_lift(_arena._mat_a, _arena._mat_b)
			_expect(absf(rest) < 0.005, "wall slide leaves the pair in visible contact with the mat")
			if state == "NEUTRAL":
				_expect(absf(minf(lift_a, lift_b)) < 0.005, "both fighters find their own support when free")


func _inside_walls(fighter: FighterRig) -> bool:
	for sphere: Vector4 in fighter.get_contact_world_spheres():
		for normal: Vector2 in OctagonBoundary.WALL_NORMALS:
			if Vector2(sphere.x, sphere.z).dot(normal) + sphere.w > CageContact.inner_face_m() + 0.001:
				return false
	return true


func _test_thin_bars() -> void:
	for bar: StaminaBar in [_arena.stamina_hud.blue_bar, _arena.stamina_hud.red_bar]:
		_expect(is_equal_approx(bar.size.y, StaminaHud.BAR_HEIGHT), "thin stamina strip under the name panel")
