extends SceneTree
## Numeric framing tests; visual approval remains with the human operator.


class FakeFighterRig:
	extends FighterRig
	var ground_pose: bool = false

	func get_bone_world_position(bone_name: String) -> Vector3:
		var height: float = 0.45 if ground_pose else 1.75
		var offsets: Dictionary = {
			"Bip Head": Vector3(0.0, height, -0.5 if ground_pose else 0.0),
			"Bip Pelvis": Vector3(0.0, height * 0.55, 0.0),
			"Bip L Foot": Vector3(-0.12, 0.05, 0.65 if ground_pose else 0.1),
			"Bip R Foot": Vector3(0.12, 0.05, 0.65 if ground_pose else -0.1),
			"Bip L Hand": Vector3(-0.45, height * 0.65, -0.1),
			"Bip R Hand": Vector3(0.45, height * 0.65, -0.1),
		}
		return global_position + (offsets.get(bone_name, Vector3.ZERO) as Vector3)


var _passed: int = 0
var _failures: int = 0
var _world: Node3D
var _first: FakeFighterRig
var _second: FakeFighterRig


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_world = Node3D.new()
	root.add_child(_world)
	_first = FakeFighterRig.new()
	_second = FakeFighterRig.new()
	_world.add_child(_first)
	_world.add_child(_second)
	_test_setup_and_framing()
	_test_modes()
	_test_camera_clearance()
	_test_subject_tracking()
	_test_temporal_continuity()
	_test_time_independence()
	_test_orbit_speed()
	_test_original_lens()
	_test_lost_side_view_recovers()
	_test_invalid_time()
	_test_original_shot_table()
	_test_body_axis()
	_test_ground_side_on()
	_test_camera_room()
	_world.free()
	await _test_original_ground_camera()
	print("Godot camera tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _test_body_axis() -> void:
	var head_to_feet: Vector2 = GrapplingCamera.body_axis([Vector2(1.0, 0.0), Vector2(-0.8, 0.0)])
	_expect(absf(head_to_feet.y) < 0.01 and absf(head_to_feet.x) > 0.99, "a pair lying head to feet shares one axis")
	_expect(GrapplingCamera.body_axis([Vector2(0.05, 0.0), Vector2(0.0, 0.1)]) == Vector2.ZERO, "standing bodies give no floor axis")
	var crossed: Vector2 = GrapplingCamera.body_axis([Vector2(1.0, 0.0), Vector2(0.0, 1.0)])
	_expect(absf(absf(crossed.x) - absf(crossed.y)) < 0.01, "side control (crossed bodies) is framed from the diagonal")


func _test_ground_side_on() -> void:
	# Regression (capture 29/11/2026): on the ground without an authored camera
	# the view stayed wherever it was and looked down the top fighter's back.
	var camera: GrapplingCamera = _camera()
	_first.position = Vector3.ZERO
	_second.position = Vector3(0.0, 0.0, 0.05)
	_first.ground_pose = true
	_second.ground_pose = true
	camera.setup(_first, _second)
	camera.view_yaw = 0.0  # behind the feet, looking up the spine (+Z)
	for _i: int in range(240):
		camera.advance(1.0 / 60.0, "GROUND_SIDECTRL", false, false)
	var view: Vector3 = (camera.focus_world - camera.global_position) * Vector3(1, 0, 1)
	var across: float = absf(view.normalized().cross(Vector3(0.0, 0.0, 1.0)).y)
	_expect(across > 0.9, "ground camera turns side-on to the bodies (%.2f)" % across)
	_first.ground_pose = false
	_second.ground_pose = false
	camera.free()


func _test_camera_room() -> void:
	# The bowl camera rides over the ramps instead of climbing over the pair.
	var room: float = OctagonBoundary.camera_room_m
	var ramps: bool = OctagonBoundary.camera_over_ramps
	OctagonBoundary.camera_room_m = 1.4
	OctagonBoundary.camera_over_ramps = true
	var camera: GrapplingCamera = _camera()
	var far: Vector3 = camera.safe_position(Vector3(5.6, 1.35, 0.0))
	_expect(far.x > 5.5, "the camera may stand over the ramp (%.2f m)" % far.x)
	_expect(far.y >= BowlGeometry.floor_height(Vector2(far.x, far.z)) + 0.4, "and stays above the ramp surface")
	var past_rim: Vector3 = camera.safe_position(Vector3(9.0, 1.35, 0.0))
	_expect(past_rim.x < BowlGeometry.HALF_WIDTH_M, "never past the rim")
	OctagonBoundary.camera_room_m = room
	OctagonBoundary.camera_over_ramps = ramps
	camera.free()


func _test_original_shot_table() -> void:
	var shots: OriginalCameraShots = OriginalCameraShots.load_default()
	for family: String in ["HA", "HD", "HJ", "HQ", "HS"]:
		_expect(shots.has_family(family), "original ground cameras for family " + family)
	_expect(not shots.has_family("AA"), "standing has no authored ground camera")
	_expect(OriginalCameraShots.family_of("HJ000_00") == "HJ", "family of a clip")
	_expect(
		is_equal_approx(OriginalCameraShots.widescreen_fov_deg([0.9599, 1.2135, 0.7892]), rad_to_deg(0.7892)),
		"third lens value is the widescreen field of view"
	)
	var near_left: OriginalCameraShots.Shot = shots.nearest("HA", Transform3D.IDENTITY, Vector3(-3.0, 1.5, 1.0))
	var near_right: OriginalCameraShots.Shot = shots.nearest("HA", Transform3D.IDENTITY, Vector3(3.0, 1.5, 1.0))
	_expect(near_left.position.x < 0.0 and near_right.position.x > 0.0, "the alternative on the camera's own side is picked")
	_expect(shots.nearest("ZZ", Transform3D.IDENTITY, Vector3.ZERO) == null, "unknown family: no shot")
	_expect(shots.for_clip("LE020_00") != null and shots.for_clip("ZZ999_00") == null, "finish cameras are found by clip")


func _test_original_ground_camera() -> void:
	# In the arena the fight camera settles on an authored camera of the position.
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	arena.opponent_ai = false
	root.add_child(arena)
	for _i: int in range(60):
		await physics_frame
	for state: String in ["GROUND_OPENGUARD", "GROUND_MOUNT", "GROUND_HALFGUARD"]:
		arena._enter_idle_state(state)
		for _i: int in range(240):
			await physics_frame
		var camera: GrapplingCamera = arena.fight_camera
		var shot: OriginalCameraShots.Shot = camera.original_shots.nearest(
			camera.shot_family, arena.grapple_anchor.global_transform, camera.global_position
		)
		_expect(shot != null, "%s: an authored camera exists (%s)" % [state, camera.shot_family])
		if shot == null:
			continue
		var wanted: Vector3 = arena.grapple_anchor.global_transform * shot.position
		_expect(camera.global_position.distance_to(wanted) < 0.1, "%s: camera on the authored spot %s (%.2f m away)" % [state, shot.name, camera.global_position.distance_to(wanted)])
		_expect(camera.global_position.y < 2.3, "%s: close ground camera, not the 3 m overview (%.2f m)" % [state, camera.global_position.y])
		_expect(camera.fov >= shot.fov_deg - 1.0, "%s: at least the authored lens (%.1f deg)" % [state, camera.fov])
		_expect(camera.fov <= GrapplingCamera.MAX_FOV_DEG, "%s: lens opens no further than the limit" % state)
		for point: Vector3 in camera.framing_points():
			var seen: Vector3 = camera.global_transform.affine_inverse() * point
			var off: float = rad_to_deg(atan2(absf(seen.y), -seen.z))
			_expect(seen.z < 0.0 and off <= camera.fov * 0.5 + 0.5, "%s: every head, hand and foot is inside the frame (%.0f deg up/down)" % [state, off])
		for rig: FighterRig in [arena.fighter_a, arena.fighter_b]:
			var local: Vector3 = camera.global_transform.affine_inverse() * rig.get_pelvis_world_position()
			var off_axis: float = rad_to_deg(atan2(Vector2(local.x, local.y).length(), -local.z))
			_expect(local.z < 0.0 and off_axis < camera.fov * 0.5 + 12.0, "%s: %s is in the shot (%.0f deg off axis)" % [state, rig.name, off_axis])
	# Regression (29/11/2026): when a ground transition began the camera jumped
	# up to 1.6 m in a single frame and then travelled back.
	arena._enter_idle_state("GROUND_MOUNT")
	for _i: int in range(200):
		await physics_frame
	arena.state_machine.stamina_a.current = 100.0
	arena._trigger_action("minor")
	_expect(arena.is_transitioning, "mount -> side control starts")
	var widest_step: float = 0.0
	var before_step: Vector3 = arena.fight_camera.global_position
	for _i: int in range(90):
		await physics_frame
		widest_step = maxf(widest_step, arena.fight_camera.global_position.distance_to(before_step))
		before_step = arena.fight_camera.global_position
	_expect(widest_step < 0.1, "the camera never jumps during a ground transition (%.2f m in one frame)" % widest_step)
	_expect(arena.fight_camera.shot_kind == "ground", "a move between ground positions keeps the ground shot")
	# A submission finish uses the camera authored for its finish clip.
	arena._enter_idle_state("GROUND_MOUNT")
	for _i: int in range(20):
		await physics_frame
	arena._enter_idle_state("SUBMIT_ARMBAR_MOUNT")
	arena.submission_by_red = false
	for _i: int in range(30):
		await physics_frame
	ArenaBoutFlow.finish_submission(arena)
	for _i: int in range(62):
		await physics_frame
	var finish: OriginalCameraShots.Shot = arena.fight_camera.original_shots.for_clip("LD020_00")
	_expect(finish != null and finish.name == "LD020_00A", "armbar finish has an authored camera")
	_expect(arena.fight_camera.finish_clip == "LD020_00", "the arena names the finish clip (%s)" % arena.fight_camera.finish_clip)
	var finish_spot: Vector3 = arena.grapple_anchor.global_transform * finish.position
	_expect(
		arena.fight_camera.global_position.distance_to(finish_spot) < 0.9,
		"the camera moves to the authored finish camera (%.2f m away)" % arena.fight_camera.global_position.distance_to(finish_spot)
	)
	# Then the shot opens on the referee rushing in to stop the bout.
	for _i: int in range(150):
		await physics_frame
	var ref_rig: FighterRig = arena.fight_camera.referee_rig
	_expect(ref_rig != null, "the ceremony hands the referee to the fight camera")
	if ref_rig != null and arena.ceremony.phase == BoutCeremony.Phase.STOPPAGE:
		var seen: Vector3 = arena.fight_camera.global_transform.affine_inverse() * ref_rig.get_pelvis_world_position()
		var off: float = rad_to_deg(atan2(Vector2(seen.x, seen.y).length(), -seen.z))
		_expect(seen.z < 0.0 and off < arena.fight_camera.fov * 0.5 + 10.0, "the stoppage shot shows the referee (%.0f deg off axis)" % off)
	arena.restart_bout()
	for _i: int in range(10):
		await physics_frame
	_expect(arena.fight_camera.finish_clip == "", "restart clears the finish camera")
	_expect(arena.fight_camera.shot_kind == "standing", "standing goes back to the prototype framing")
	arena.queue_free()
	await physics_frame


func _expect(condition: bool, description: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % description)


func _camera() -> GrapplingCamera:
	var camera: GrapplingCamera = GrapplingCamera.new()
	_world.add_child(camera)
	_first.position = Vector3(0.0, 0.0, -0.5)
	_second.position = Vector3(0.0, 0.0, 0.5)
	_first.ground_pose = false
	_second.ground_pose = false
	camera.setup(_first, _second)
	return camera


func _test_setup_and_framing() -> void:
	var camera: GrapplingCamera = _camera()
	_expect(camera.near > 0.0 and camera.far > 100.0, "valid near/far include venue")
	_expect(camera.framing_points().size() == 12, "sample both subjects' extremities")
	_expect(camera.focus_world.y > 0.5, "look target is body center rather than mat")
	_check_frustum(camera)
	_first.position.x = -1.3
	_second.position.x = 1.3
	camera.setup(_first, _second)
	_check_frustum(camera)
	camera.free()


func _check_frustum(camera: GrapplingCamera) -> void:
	var inverse: Transform3D = camera.global_transform.affine_inverse()
	var tangent: float = tan(deg_to_rad(camera.fov * 0.5))
	var aspect: float = camera.get_viewport().get_visible_rect().size.aspect()
	for point: Vector3 in camera.framing_points():
		var local: Vector3 = inverse * point
		var depth: float = -local.z
		_expect(depth > camera.near, "body point remains in front of camera")
		_expect(absf(local.y) < depth * tangent, "both bodies fit vertical framing")
		_expect(absf(local.x) < depth * tangent * aspect, "both bodies fit horizontal framing")


func _test_modes() -> void:
	var camera: GrapplingCamera = _camera()
	var states: PackedStringArray = [
		"NEUTRAL", "CLINCH_L_SCT", "GROUND_SIDECTRL", "SUBMIT_ARMBAR_MOUNT"
	]
	var modes: PackedStringArray = ["standing", "clinch", "ground", "submission"]
	for index: int in range(states.size()):
		camera.advance(0.1, states[index], false, false)
		_expect(camera.shot_kind == modes[index], "shot follows %s" % states[index])
	camera.advance(0.1, "NEUTRAL", true, false)
	_expect(camera.shot_kind == "transition", "takedown/transition opens view")
	camera.advance(0.1, "SUBMIT_ARMBAR_MOUNT", false, true)
	_expect(camera.shot_kind == "finish", "tapout gets wider finishing shot")
	camera.free()


func _test_camera_clearance() -> void:
	var camera: GrapplingCamera = _camera()
	for normal: Vector2 in OctagonBoundary.WALL_NORMALS:
		_first.position = Vector3(normal.x * 3.9, 0.0, normal.y * 3.9)
		_second.position = _first.position + Vector3(0.1, 0.0, 0.1)
		camera.setup(_first, _second)
		_expect(
			OctagonBoundary.distance_to_nearest_wall(camera.global_position) >= 0.44,
			"camera stays clear of every cage wall"
		)
		_expect(camera.global_position.y >= GrapplingCamera.MIN_CAMERA_HEIGHT_M, "camera never enters the ground")
		_check_frustum(camera)
	camera.free()


func _test_subject_tracking() -> void:
	var camera: GrapplingCamera = _camera()
	var before: Vector3 = camera.global_position
	for frame: int in range(120):
		_first.position.z = -0.5 + float(frame) * 0.005
		_second.position.z = 0.5 + float(frame) * 0.005
		camera.advance(1.0 / 60.0, "NEUTRAL", false, false)
	_expect(camera.focus_world.z > 0.3, "focus tracks translated pair")
	_expect(camera.global_position.distance_to(before) > 0.2, "camera travels with action")
	_expect(
		camera.filtered_velocity.length() <= camera.MAX_LEAD_SPEED_MPS + 0.001,
		"anticipation speed bounded"
	)
	camera.free()


func _test_temporal_continuity() -> void:
	var camera: GrapplingCamera = _camera()
	var before: Vector3 = camera.global_position
	var before_yaw: float = camera.view_yaw
	_first.ground_pose = true
	_second.ground_pose = true
	camera.advance(1.0 / 60.0, "GROUND_MOUNT", false, false)
	_expect(camera.global_position.distance_to(before) < 0.3, "ground change moves smoothly")
	_expect(
		absf(wrapf(camera.view_yaw - before_yaw, -PI, PI)) < 0.1,
		"shot change cannot flip viewing side"
	)
	var stored: Vector3 = _first.position
	_first.position = _second.position
	_second.position = stored
	camera.advance(1.0 / 60.0, "GROUND_MOUNT", false, false)
	_expect(
		absf(wrapf(camera.view_yaw - before_yaw, -PI, PI)) < 0.1,
		"swapping A/B cannot produce 180-degree cut"
	)
	camera.free()


func _test_time_independence() -> void:
	var slow: GrapplingCamera = _camera()
	var fast: GrapplingCamera = _camera()
	_first.ground_pose = true
	_second.ground_pose = true
	for _frame: int in range(90):
		slow.advance(1.0 / 30.0, "GROUND_MOUNT", false, false)
	for _frame: int in range(360):
		fast.advance(1.0 / 120.0, "GROUND_MOUNT", false, false)
	_expect(
		slow.global_position.distance_to(fast.global_position) < 0.02,
		"position convergence agrees across frame rates"
	)
	_expect(absf(slow.fov - fast.fov) < 0.05, "FOV convergence agrees across frame rates")
	var weight: float = GrapplingCamera.blend_weight(3.0, 1.0 / 60.0)
	_expect(
		is_equal_approx(
			1.0 - (1.0 - weight) * (1.0 - weight), GrapplingCamera.blend_weight(3.0, 1.0 / 30.0)
		),
		"exponential smoothing composes over elapsed time"
	)
	slow.free()
	fast.free()


func _test_invalid_time() -> void:
	var camera: GrapplingCamera = _camera()
	var before: Transform3D = camera.global_transform
	for delta: float in [0.0, -0.1, NAN, INF]:
		camera.advance(delta, "GROUND_MOUNT", false, false)
	_expect(
		camera.global_transform.is_equal_approx(before), "invalid delta cannot corrupt transform"
	)
	_expect(camera.global_transform.is_finite(), "camera transform finite")
	camera.free()


func _test_original_lens() -> void:
	# The fight camera starts from the original 36 degree lens (sys/pcam_v3) in
	# every prototype shot; only the finish keeps its wider cut.
	var camera: GrapplingCamera = GrapplingCamera.new()
	root.add_child(camera)
	for state: String in ["NEUTRAL", "CLINCH_BODYLOCK", "GROUND_MOUNT", "SUBMIT_RNC"]:
		_expect(
			is_equal_approx(camera._shot_for(state, false, false).fov_deg, GrapplingCamera.ORIGINAL_LENS_DEG),
			"%s: the shot asks for the original lens" % state
		)
	_expect(
		is_equal_approx(camera._shot_for("GROUND_MOUNT", true, false).fov_deg, GrapplingCamera.ORIGINAL_LENS_DEG),
		"transitions keep the original lens"
	)
	var standing: GrapplingCamera.ShotParameters = camera._shot_for("NEUTRAL", false, false)
	_expect(
		is_equal_approx(standing.distance_m, GrapplingCamera.STANDING_DISTANCE_M)
		and is_equal_approx(standing.height_m, GrapplingCamera.STANDING_HEIGHT_M),
		"the standing shot uses the distance and height measured on the original footage"
	)
	_expect(is_equal_approx(GrapplingCamera.ORIGINAL_LENS_DEG, 36.0), "the lens is the 36 degrees of the camera table")
	_expect(standing.height_m < 1.6 and standing.distance_m < 3.6, "the standing camera is low and close, as in the original gameplay")
	var opened: float = GrapplingCamera.eased_lens(36.0, 60.0, 1.0 / 60.0)
	_expect(opened > 36.0 and opened < 39.0, "the lens opens over several frames, never in one step (%.1f deg after one)" % opened)
	var closed: float = GrapplingCamera.eased_lens(60.0, 36.0, 1.0 / 60.0)
	_expect(60.0 - closed < opened - 36.0, "it closes more slowly than it opens")
	_expect(is_equal_approx(GrapplingCamera.eased_lens(36.0, 36.0, 1.0 / 60.0), 36.0), "a lens on target stays there")
	var pressed: Vector3 = GrapplingCamera.lifted(Vector3(1.0, 1.0, 0.0), Vector3.ZERO, 3.0)
	_expect(absf(pressed.y - sqrt(8.0)) < 0.001 and is_equal_approx(pressed.x, 1.0), "a camera held too near by the walls rises to keep its distance")
	_expect(is_equal_approx(GrapplingCamera.lifted(Vector3(3.2, 1.35, 0.0), Vector3(0.0, 1.0, 0.0), 3.2).y, 1.35), "a camera at its distance keeps its height")
	camera.free()


func _test_lost_side_view_recovers() -> void:
	# Regression (operator 29/11/2026): after a single leg entry turned the pair,
	# the camera sat behind the opponent for many seconds.
	_expect(is_equal_approx(GrapplingCamera.orbit_limit(0.3), GrapplingCamera.MAX_ORBIT_RAD_PER_SEC), "slow orbit while the side view holds")
	_expect(is_equal_approx(GrapplingCamera.orbit_limit(1.3), GrapplingCamera.CATCH_UP_ORBIT_RAD_PER_SEC), "fast orbit once the view is blocked")
	_expect(GrapplingCamera.orbit_limit(0.9) > GrapplingCamera.MAX_ORBIT_RAD_PER_SEC, "it ramps in between")
	var camera: GrapplingCamera = _camera()
	_first.position = Vector3(0.0, 0.0, -0.4)
	_second.position = Vector3(0.0, 0.0, 0.4)
	for _i: int in range(240):
		camera.advance(1.0 / 60.0, "CLINCH_SINGLELEG", false, false)
	# The pair now turns a quarter: the camera would look along it.
	_first.position = Vector3(-0.4, 0.0, 0.0)
	_second.position = Vector3(0.4, 0.0, 0.0)
	for _i: int in range(120):
		camera.advance(1.0 / 60.0, "CLINCH_SINGLELEG", false, false)
	var view: Vector3 = camera.global_position - camera.focus_world
	view.y = 0.0
	var along: float = absf(view.normalized().dot(Vector3.RIGHT))
	_expect(along < 0.65, "two seconds later the camera is back towards the side view (%.2f along the pair)" % along)
	camera.free()
	_first.position = Vector3.ZERO
	_second.position = Vector3.ZERO


func _test_orbit_speed() -> void:
	var camera: GrapplingCamera = _camera()
	var previous_yaw: float = camera.view_yaw
	_first.position = Vector3(-0.04, 0.0, -0.5)
	_second.position = Vector3(0.04, 0.0, 0.5)
	camera.advance(1.0 / 60.0, "CLINCH_OVERUNDER", false, false)
	_expect(
		is_equal_approx(camera.view_yaw, previous_yaw),
		"small yaw sway inside deadzone does not orbit camera"
	)
	_first.position = Vector3(-0.5, 0.0, 0.0)
	_second.position = Vector3(0.5, 0.0, 0.0)
	camera.advance(1.0 / 60.0, "CLINCH_OVERUNDER", false, false)
	var difference: float = absf(wrapf(camera.view_yaw - previous_yaw, -PI, PI))
	_expect(
		difference <= GrapplingCamera.CATCH_UP_ORBIT_RAD_PER_SEC / 60.0 + 0.00001,
		"pair rotation obeys orbit speed cap"
	)
	_expect(difference > 0.0, "camera adapts to pair orientation")
	camera.free()
