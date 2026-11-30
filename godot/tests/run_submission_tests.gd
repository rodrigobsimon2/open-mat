extends SceneTree
## Deterministic tests for recovered chase structure and prototype adaptations.

var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	_test_overlap_fraction()
	_test_deadzone_and_angles()
	_test_meter_and_stages()
	_test_time_and_shrink()
	_test_attributes_and_effort()
	_test_training_opponent()
	_test_playable_outcomes()
	_test_ring_geometry()
	print("Godot submission tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, description: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % description)


func _test_overlap_fraction() -> void:
	var model: SubmissionOctagon = SubmissionOctagon.new()
	model.attacker_bar_width_deg = 60.0
	model.defender_bar_width_deg = 60.0
	model.attacker_angle_deg = 0.0
	model.defender_angle_deg = 30.0
	_expect(is_equal_approx(model.overlap_fraction(), 0.5), "half shared arc gives half gain")
	model.defender_angle_deg = 60.0
	_expect(not model.is_overlapping(), "touching endpoints has no positive overlap")
	model.attacker_angle_deg = 350.0
	model.defender_angle_deg = 10.0
	_expect(is_equal_approx(model.overlap_fraction(), 2.0 / 3.0), "overlap wraps across zero degrees")
	model.attacker_bar_width_deg = 0.0
	_expect(model.overlap_fraction() == 0.0, "zero-width bars never divide by zero")


func _test_deadzone_and_angles() -> void:
	_expect(SubmissionOctagon._stick_to_angle_deg(Vector2(0.69, 0), 125.0) == 125.0, "below 0.7 keeps angle")
	_expect(SubmissionOctagon._stick_to_angle_deg(Vector2(0.7, 0), 125.0) == 0.0, "at 0.7 updates angle")
	_expect(SubmissionOctagon._stick_to_angle_deg(Vector2.UP, 0.0) == 270.0, "negative angle normalizes")
	var model: SubmissionOctagon = SubmissionOctagon.new()
	model.start(1.0, 1.0)
	model.step(Vector2.ZERO, Vector2.ZERO, 0.1)
	_expect(model.attacker_angle_deg == SubmissionOctagon.ATTACKER_START_DEG and model.defender_angle_deg == SubmissionOctagon.DEFENDER_START_DEG, "neutral sticks preserve both positions (N418: 270 / 90 deg)")
	var meter: float = model.meter
	for invalid: float in [0.0, -0.1, NAN, INF]:
		model.step(Vector2.RIGHT, Vector2.RIGHT, invalid)
	_expect(model.meter == meter, "invalid delta never advances meter")


func _test_meter_and_stages() -> void:
	var model: SubmissionOctagon = SubmissionOctagon.new()
	model.start(1.0, 1.0)
	_expect(model.linear_stage_index() == 10, "neutral maps to stage 10")
	var result: String = "active"
	for _frame: int in range(1200):
		result = model.step(Vector2.RIGHT, Vector2.RIGHT, 1.0 / 60.0)
		if result == "tapout":
			break
	_expect(result == "tapout" and model.meter == 100.0, "capture reaches tapout endpoint")
	_expect(model.step(Vector2.RIGHT, Vector2.RIGHT, 1.0) == "inactive", "terminal state cannot score again")
	model.start(1.0, 1.0)
	for _frame: int in range(1200):
		result = model.step(Vector2.RIGHT, Vector2.LEFT, 1.0 / 60.0)
		if result == "escape":
			break
	_expect(result == "escape" and model.meter == -100.0, "separation reaches escape endpoint")
	model.smoothed_progress = 1.0
	_expect(model.linear_stage_index() == 19, "upper endpoint clamps stage to 19")
	model.smoothed_progress = -1.0
	_expect(model.linear_stage_index() == 0, "lower endpoint maps stage 00")


func _test_time_and_shrink() -> void:
	var slow: SubmissionOctagon = SubmissionOctagon.new()
	var fast: SubmissionOctagon = SubmissionOctagon.new()
	slow.start(1.0, 1.0)
	fast.start(1.0, 1.0)
	for _frame: int in range(30):
		slow.step(Vector2.RIGHT, Vector2.RIGHT, 1.0 / 30.0)
	for _frame: int in range(120):
		fast.step(Vector2.RIGHT, Vector2.RIGHT, 1.0 / 120.0)
	_expect(absf(slow.meter - fast.meter) < 0.001, "meter is based on elapsed seconds")
	_expect(absf(slow.attacker_bar_width_deg - fast.attacker_bar_width_deg) < 0.001, "arc shrink independent of tick rate")
	_expect(slow.attacker_bar_width_deg < 80.0, "attack arc shrinks during contest")
	slow.attacker_bar_width_deg = 20.1
	slow.step(Vector2.RIGHT, Vector2.LEFT, 1.0)
	_expect(slow.attacker_bar_width_deg == slow.MIN_ATTACK_WIDTH_DEG, "shrinking arc respects floor")


func _contest() -> SubmissionContest:
	return SubmissionContest.new(SubmissionOctagon.new(), GrapplingAttributes.new(), GrapplingAttributes.new(), StaminaPool.new(), StaminaPool.new())


func _test_attributes_and_effort() -> void:
	var contest: SubmissionContest = _contest()
	contest.attacker.submission_offense = 90.0
	contest.begin()
	var strong_speed: float = contest.octagon.attacker_speed()
	contest.attacker_stamina.current = 10.0
	contest.advance(Vector2.RIGHT, 0.1)
	_expect(contest.octagon.attacker_speed() < strong_speed, "fatigue slows the attacking arc (N419[1])")
	_expect(contest.attacker_stamina.current < 10.0, "attacker spends ongoing stamina")
	_expect(contest.defender_stamina.current < 100.0, "defender spends ongoing stamina")
	_expect(contest.attacker_stamina.current_max < 100.0, "continuous effort erodes ceiling")
	var spent: float = contest.attacker_stamina.current
	contest.advance(Vector2.RIGHT, -1.0)
	_expect(contest.attacker_stamina.current == spent, "invalid time cannot drain stamina")
	contest.cancel()
	_expect(not contest.octagon.active and contest.outcome == "cancelled", "release cancels contest")
	_expect(contest.advance(Vector2.RIGHT, 1.0) == "cancelled", "cancelled contest stays stopped")


func _test_training_opponent() -> void:
	var first: SubmissionContest = _contest()
	var second: SubmissionContest = _contest()
	first.begin()
	second.begin()
	_expect(first.opponent_stick(0.1).is_equal_approx(second.opponent_stick(0.1)), "training opponent deterministic")
	_expect(is_equal_approx(first.opponent_stick(0.1).length(), 1.0), "AI returns unit stick")
	first.begin(false)
	first.advance(Vector2.LEFT, 0.1)
	_expect(first.octagon.defender_angle_deg > SubmissionOctagon.DEFENDER_START_DEG, "defensive training moves the defender towards the stick")
	_expect(first.octagon.attacker_angle_deg != SubmissionOctagon.ATTACKER_START_DEG, "AI attacker turns toward defender")
	var before: float = first.attacker_stamina.current
	first.advance(Vector2.LEFT, NAN)
	_expect(first.attacker_stamina.current == before, "NaN time cannot corrupt contest")


func _test_ring_geometry() -> void:
	for degrees: float in [0.0, 45.0, 90.0, 180.0, 315.0, 360.0]:
		_expect(SubmissionHud.ring_point(degrees, 100.0).is_finite(), "octagon point finite")
	_expect(SubmissionHud.ring_point(0.0, 100.0).is_equal_approx(SubmissionHud.ring_point(360.0, 100.0)), "octagon ring wraps")


func _chase_outcome(chase: SubmissionContest) -> String:
	## Player attacks, pointing RS straight at the CPU's arc every frame.
	chase.begin()
	for _frame: int in range(1800):
		var stick: Vector2 = Vector2.from_angle(deg_to_rad(chase.octagon.defender_angle_deg))
		chase.advance(stick, 1.0 / 60.0)
		if chase.outcome != "active":
			break
	return chase.outcome


func _test_playable_outcomes() -> void:
	var weak: SubmissionContest = _contest()
	weak.attacker.submission_offense = 90.0
	weak.defender.submission_defense = 20.0
	weak.defender.fight_iq = 0.0
	weak.defender_stamina.current = 10.0
	_expect(_chase_outcome(weak) == "tapout", "a slow, spent CPU defender gets finished")
	# Regression (operator 30/11/2026: "finalizo sempre"): with the original
	# speeds (defender 2.15 deg/frame vs attacker 1.75) a fresh CPU that reacts
	# in ReactSway time escapes even a perfect chase.
	var fresh: SubmissionContest = _contest()
	fresh.defender.fight_iq = 80.0
	fresh.defender.submission_defense = 80.0
	_expect(_chase_outcome(fresh) == "escape", "a fresh, skilled CPU defender escapes a perfect chase")
	var evade: SubmissionContest = _contest()
	evade.begin(false)
	for _frame: int in range(1800):
		var stick: Vector2 = Vector2.from_angle(deg_to_rad(evade.octagon.attacker_angle_deg + 180.0))
		evade.advance(stick, 1.0 / 60.0)
		if evade.outcome != "active":
			break
	_expect(evade.outcome == "escape", "evasive defensive training can escape")
	_expect(fresh.reaction_frames() == 5, "ReactSway(4) at fight IQ 80 is 5 frames")
