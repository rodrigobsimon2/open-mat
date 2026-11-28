extends SceneTree
## Actual imported rigs: free LS, independent RS, guarded steps and eight walls.

var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_arena = load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_free_movement()
	_test_stick_separation()
	_test_firm_stance_footwork()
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
	_expect(is_equal_approx(StandingLocomotion.direction_scale(Vector3.BACK, Vector3.BACK), 1.0), "full speed toward the opponent")
	_expect(is_equal_approx(StandingLocomotion.direction_scale(Vector3.FORWARD, Vector3.BACK), StandingLocomotion.BACKWARD_SCALE), "slower retreat")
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
	_arena._apply_footwork_motion(stick, 1.0 / 60.0)
	_arena.fighter_b.advance_pose(1.0 / 60.0)
	_arena.fighter_a.advance_pose(1.0 / 60.0)
	_arena._clamp_fighters_above_tatame()


func _test_firm_stance_footwork() -> void:
	## Planted feet stay put, one foot in the air at most, stance kept, no crouch.
	var lock: FootLock = _arena.fighter_a.foot_lock
	_expect(lock != null and _arena.fighter_b.foot_lock != null, "both standing fighters plant their feet")
	for stick: Vector2 in [Vector2.UP, Vector2.RIGHT, Vector2.DOWN, Vector2.LEFT]:
		_reset()
		for _frame: int in range(30):
			_step(Vector2.ZERO)
		var idle_pelvis: float = _arena.fighter_a.get_pelvis_world_position().y
		var previous: Array[Vector3] = []
		var was_planted: Array[bool] = [true, true]
		var slide: float = 0.0
		var lowest: float = INF
		var airborne_both: int = 0
		for _frame: int in range(90):
			_step(stick)
			var feet: Array[Vector3] = [_arena.fighter_a.get_bone_world_position("Bip L Foot"), _arena.fighter_a.get_bone_world_position("Bip R Foot")]
			for leg: int in [0, 1]:
				if not previous.is_empty() and was_planted[leg] and not lock.stepping(leg):
					slide = maxf(slide, Vector2(feet[leg].x - previous[leg].x, feet[leg].z - previous[leg].z).length())
				was_planted[leg] = not lock.stepping(leg)
			airborne_both += int(lock.stepping(0) and lock.stepping(1))
			lowest = minf(lowest, _arena.fighter_a.get_pelvis_world_position().y)
			previous = feet
		# Measured 24/11/2026: worst single frame 2.2 mm (eased braking); was ~400 mm.
		_expect(slide < 0.003, "LS %s: planted feet do not slide (%.4f m/frame)" % [stick, slide])
		_expect(airborne_both == 0, "LS %s: never both feet in the air" % stick)
		_expect(lowest > idle_pelvis - 0.06, "LS %s: no crouch (pelvis %.2f vs idle %.2f)" % [stick, lowest, idle_pelvis])
		var local: Vector3 = _arena.fighter_a.global_basis.inverse() * (_arena.fighter_a.get_bone_world_position("Bip L Foot") - _arena.fighter_a.get_bone_world_position("Bip R Foot"))
		_expect(local.z > 0.2, "LS %s: lead (left) foot stays in front (%.2f m)" % [stick, local.z])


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
			_expect(_rests_on_bowl(_arena.fighter_a, state) and _rests_on_bowl(_arena.fighter_b, state), "wall slide keeps both fighters on the bowl surface")


func _rests_on_bowl(fighter: FighterRig, state: String) -> bool:
	## No contact sphere below the bowl; standing fighters also touch it (paired
	## fighters share one lift, so the lower partner may hover on a ramp).
	var lift: float = BowlGeometry.lift_for(fighter.get_contact_world_spheres())
	return lift <= -0.001 and (state != "NEUTRAL" or lift >= -0.003)


func _inside_walls(fighter: FighterRig) -> bool:
	for sphere: Vector4 in fighter.get_contact_world_spheres():
		for normal: Vector2 in OctagonBoundary.WALL_NORMALS:
			if Vector2(sphere.x, sphere.z).dot(normal) + sphere.w > CageContact.inner_face_m() + 0.001:
				return false
	return true


func _test_thin_bars() -> void:
	for bar: StaminaBar in [_arena.stamina_hud.blue_bar, _arena.stamina_hud.red_bar]:
		_expect(is_equal_approx(bar.size.y, StaminaHud.BAR_HEIGHT), "thin stamina strip under the name panel")
