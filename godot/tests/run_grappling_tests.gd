extends SceneTree
## Headless GDScript test suite for pure grappling rules.
## Run with: godot --headless --path godot -s tests/run_grappling_tests.gd

var _failures: int = 0
var _passed: int = 0


func _init() -> void:
	_test_stamina_two_tier()
	_test_input_buffer_and_dualsense()
	_test_submission_octagon()
	_test_octagon_boundary()
	_test_grapple_state_machine()
	print("Godot grappling tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(cond: bool, msg: String) -> void:
	if cond:
		_passed += 1
	else:
		_failures += 1
		push_error("FAIL: %s" % msg)


func _test_stamina_two_tier() -> void:
	var pool: StaminaPool = StaminaPool.new(100.0, 0.25, 0.20, 0.35)
	pool.apply_drain(30.0, 0.20)
	_expect(is_equal_approx(pool.current, 70.0), "short-term drain")
	_expect(pool.current_max < 100.0, "max ceiling eroded")
	pool.apply_drain(60.0, 0.0)
	_expect(pool.is_gassed(false), "gassed when low stamina")
	_expect(not pool.is_gassed(true), "gassed suppressed in SUBMIT_LINEAR")


func _test_input_buffer_and_dualsense() -> void:
	var buf: InputRingBuffer = InputRingBuffer.new(20)
	buf.push_command(1060, 10)
	_expect(buf.consume_latest(25) == 1060, "within 20-frame buffer")
	buf.push_command(1000, 10)
	_expect(buf.consume_latest(35) == -1, "expired past 20 frames")
	_expect(InputRingBuffer.mirror_defense_cmd(1003) == 1004, "mirror 1003->1004")
	_expect(InputRingBuffer.map_dualsense_flick(Vector2(1.0, 0.0), true, false) == 1014, "L1+RS right -> 1014")


func _test_submission_octagon() -> void:
	var sub: SubmissionOctagon = SubmissionOctagon.new()
	sub.start(1.0, 0.5)
	_expect(sub.linear_stage_index() == 10, "neutral progress maps to stage 10")
	var outcome: String = "active"
	for _i: int in range(1200):
		outcome = sub.step(Vector2(1.0, 0.0), Vector2(1.0, 0.0), 1.0 / 60.0)
		if outcome != "active":
			break
	_expect(outcome == "tapout", "overlapping chase finishes in tapout")


func _test_octagon_boundary() -> void:
	_expect(is_equal_approx(OctagonBoundary.distance_to_nearest_wall(Vector3.ZERO), 4.63), "center dist 4.63 m")
	_expect(OctagonBoundary.is_against_cage(Vector3(4.2, 0.0, 0.0)), "against wall triggers cage")
	var clamped: Vector3 = OctagonBoundary.clamp_inside(Vector3(6.0, 0.0, 0.0), 0.3)
	_expect(clamped.x <= 4.34, "clamped inside octagon wall")


func _test_grapple_state_machine() -> void:
	var sm: GrappleStateMachine = GrappleStateMachine.new()
	var tech: Dictionary = {
		"start_state": "NEUTRAL",
		"end_state": "GROUND_MOUNT",
		"inverts_role": true,
		"reversal_window_frames": 18,
		"max_stamina_drain_ground": 0.15,
	}
	_expect(sm.begin_transition(tech, 0), "begin transition from NEUTRAL")
	for _f: int in range(10):
		sm.step_frame(40)
	_expect(sm.evaluate_defense(true, 40) == GrappleStateMachine.DefenseOutcome.REVERSAL, "reversal within 18f")
	_expect(sm.role_a_fighter_id == 1, "reversal swaps role A")
