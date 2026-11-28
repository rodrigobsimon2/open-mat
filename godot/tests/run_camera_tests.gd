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
	_test_invalid_time()
	_world.free()
	print("Godot camera tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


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
		_expect(camera.global_position.y >= 3.0, "camera never enters fence or ground")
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
		difference <= GrapplingCamera.MAX_ORBIT_RAD_PER_SEC / 60.0 + 0.00001,
		"pair rotation obeys orbit speed cap"
	)
	_expect(difference > 0.0, "camera adapts to pair orientation")
	camera.free()
