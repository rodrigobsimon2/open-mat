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
	_test_tip_contact()
	_test_tilt_and_balance()
	_test_profile()
	_test_profile_traits()
	_test_profile_in_the_chase()
	_test_graze_does_not_hold()
	_test_chaser_runs_out()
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


func _test_tip_contact() -> void:
	## Operator 01/12/2026: a tip contact barely slows the defender's arc nor
	## feeds the meter; better defenders are slowed less once caught deep.
	_expect(SubmissionOctagon.caught_depth(SubmissionOctagon.CAUGHT_OVERLAP) == 0.0, "no slowdown at the tip")
	_expect(SubmissionOctagon.caught_depth(1.0) == 1.0, "full slowdown on a deep overlap")
	_expect(is_equal_approx(SubmissionOctagon.overlap_gain(1.0), SubmissionOctagon.GAIN_MAX), "full overlap keeps the original gain")
	_expect(SubmissionOctagon.overlap_gain(0.2) < SubmissionOctagon.GAIN_MIN + (SubmissionOctagon.GAIN_MAX - SubmissionOctagon.GAIN_MIN) * 0.2 * 0.5, "a tip contact gains less than half the linear rate")
	var slows: Array[float] = []
	for defense: float in [50.0, 80.0]:
		var model: SubmissionOctagon = SubmissionOctagon.new()
		model.player_feel = true
		model.start(1.0, 1.0, 60.0, defense)
		model.attacker_angle_deg = model.defender_angle_deg
		model.step(Vector2.ZERO, Vector2.ZERO, 1.0 / 60.0)
		slows.append(model._slow)
	_expect(slows[0] < slows[1] and slows[1] < 0.0, "a better defender is slowed less when caught")
	var tip: SubmissionOctagon = SubmissionOctagon.new()
	tip.player_feel = true
	tip.start(1.0, 1.0, 60.0, 60.0)
	tip.attacker_angle_deg = tip.defender_angle_deg + (tip.attacker_bar_width_deg + tip.defender_bar_width_deg) * 0.5 - 4.0
	tip.step(Vector2.ZERO, Vector2.ZERO, 1.0 / 60.0)
	_expect(tip.is_overlapping() and tip._slow > -0.3, "the tip of the arcs barely slows the defender")
	var original: SubmissionOctagon = SubmissionOctagon.new()
	original.start(1.0, 1.0, 60.0, 60.0)
	original.attacker_angle_deg = tip.attacker_angle_deg
	original.step(Vector2.ZERO, Vector2.ZERO, 1.0 / 60.0)
	_expect(original._slow <= SubmissionOctagon.CAUGHT_SLOW, "BoutSim keeps the original full slowdown even at the tip")
	var contest: SubmissionContest = SubmissionContest.new(SubmissionOctagon.new(), GrapplingAttributes.new(), GrapplingAttributes.new(), StaminaPool.new(), StaminaPool.new())
	_expect(contest.octagon.player_feel, "the playable chase turns the adaptations on")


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
	_expect(is_equal_approx(first.opponent_stick(0.1).length(), first.cpu_tilt()), "AI pushes RS as hard as its rating allows")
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


func _chase(attack: bool, guided: bool, tilt: float, cpu_level: float) -> String:
	## A player who reads the other arc 12 frames late, at a fixed RS tilt.
	var cpu: GrapplingAttributes = GrapplingAttributes.new()
	cpu.submission_offense = cpu_level
	cpu.submission_defense = cpu_level
	cpu.fight_iq = cpu_level
	var me: GrapplingAttributes = GrapplingAttributes.new()
	var contest: SubmissionContest = SubmissionContest.new(
		SubmissionOctagon.new(), me if attack else cpu, cpu if attack else me, StaminaPool.new(), StaminaPool.new()
	)
	contest.guided = guided
	contest.begin(attack)
	var seen: Array[float] = []
	var result: String = "active"
	for _frame: int in range(3600):
		var model: SubmissionOctagon = contest.octagon
		seen.append(model.defender_angle_deg if attack else model.attacker_angle_deg + 180.0)
		if seen.size() > 13:
			seen.remove_at(0)
		result = contest.advance(Vector2.from_angle(deg_to_rad(seen[0])) * tilt, 1.0 / 60.0)
		if result != "active":
			break
	return result


func _rated(strength: float = 50.0, explosion: float = 50.0, fight_iq: float = 50.0) -> GrapplingAttributes:
	var result: GrapplingAttributes = GrapplingAttributes.new()
	result.strength = strength
	result.fight_iq = fight_iq
	result.ratings = {"explosion": explosion}
	return result


func _test_profile() -> void:
	## Operator 03/12/2026: attributes, current energy and abilities change the
	## cursor speed, the cost and the speed of the progress bar.
	var even: GrapplingAttributes = _rated()
	var fresh: StaminaPool = StaminaPool.new()
	var neutral: SubmissionProfile = SubmissionProfile.build(even, even, fresh, true)
	for value: float in [neutral.cursor, neutral.power, neutral.effort, neutral.grip]:
		_expect(is_equal_approx(value, 1.0), "even ratings at full stamina keep the original chase, got %.3f" % value)
	_expect(SubmissionProfile.build(_rated(50.0, 90.0), even, fresh, true).cursor > 1.1, "explosion turns the arc faster")
	_expect(SubmissionProfile.build(_rated(50.0, 50.0, 90.0), even, fresh, false).cursor > 1.05, "fight IQ turns the arc faster")
	var worn: StaminaPool = StaminaPool.new()
	worn.apply_drain(100.0, 0.6)
	worn.current = worn.current_max
	_expect(worn.current_max < 60.0 and SubmissionProfile.build(even, even, worn, true).cursor < 0.92, "a worn-out ceiling slows the arc even with the bar refilled")
	var strong: SubmissionProfile = SubmissionProfile.build(_rated(90.0), even, fresh, true)
	var weak: SubmissionProfile = SubmissionProfile.build(even, _rated(90.0), fresh, false)
	_expect(strong.power > 1.1 and weak.power < 0.9, "the stronger fighter moves the meter faster, the weaker one slower")
	_expect(is_equal_approx(strong.effort, 1.0) and weak.effort > 1.15, "fighting a stronger rival costs more stamina")
	_expect(strong.grip < 1.0 and SubmissionProfile.build(_rated(10.0), even, fresh, true).grip > 1.0, "strength keeps the lock from narrowing")
	var empty: StaminaPool = StaminaPool.new()
	empty.current = 5.0
	var spent: SubmissionProfile = SubmissionProfile.build(even, even, empty, true)
	_expect(spent.power < 0.7 and spent.grip > 1.2, "with no gas the squeeze is weak and the lock slips")
	var back: SubmissionProfile = SubmissionProfile.build(even, even, fresh, true, RouteTags.SUB_CHOKE, "GROUND_BACKMOUNTNORMAL")
	var half: SubmissionProfile = SubmissionProfile.build(even, even, fresh, true, RouteTags.SUB_ARM, "GROUND_HALFGUARD")
	_expect(back.power > half.power and is_equal_approx(half.power, 1.0), "a hold from the back squeezes harder than one from half guard")
	_expect(is_equal_approx(SubmissionProfile.build(even, even, fresh, false, RouteTags.SUB_CHOKE, "GROUND_BACKMOUNTNORMAL").power, 1.0), "the position only helps the attacker")
	_expect(SubmissionProfile.push_cost(0.0, 0.0) < SubmissionProfile.push_cost(1.0, 0.0), "a full push costs more than holding still")
	_expect(SubmissionProfile.push_cost(1.0, 10.0) > SubmissionProfile.push_cost(1.0, 0.0), "a long hold tires")
	_expect(is_equal_approx(SubmissionProfile.push_cost(1.0, 60.0), SubmissionProfile.push_cost(1.0, 600.0)), "the hold fatigue is capped")


func _test_profile_traits() -> void:
	var even: GrapplingAttributes = _rated()
	var fresh: StaminaPool = StaminaPool.new()
	var hunter: GrapplingAttributes = _rated()
	hunter.traits = {"arm_hunter": 3, "finisher": 3}
	var on_arm: SubmissionProfile = SubmissionProfile.build(hunter, even, fresh, true, RouteTags.SUB_ARM)
	var on_leg: SubmissionProfile = SubmissionProfile.build(hunter, even, fresh, true, RouteTags.SUB_LEG)
	_expect(on_arm.cursor > 1.05 and on_arm.power > 1.05, "ARM HUNTER speeds the arc and the meter on arm locks")
	_expect(is_equal_approx(on_leg.cursor, 1.0) and is_equal_approx(on_leg.power, 1.0), "ARM HUNTER does nothing on a leg lock")
	_expect(on_arm.grip < 0.9 and on_leg.grip < 0.9, "FINISHER keeps any lock from narrowing")
	var iron: GrapplingAttributes = _rated()
	iron.traits = {"iron_defense": 1}
	var gold: GrapplingAttributes = _rated()
	gold.traits = {"iron_defense": 3}
	var bronze: SubmissionProfile = SubmissionProfile.build(iron, even, fresh, false, RouteTags.SUB_CHOKE)
	var best: SubmissionProfile = SubmissionProfile.build(gold, even, fresh, false, RouteTags.SUB_CHOKE)
	_expect(bronze.power > 1.0 and best.power > bronze.power, "IRON DEFENSE grows with its level")
	_expect(is_equal_approx(SubmissionProfile.build(gold, even, fresh, true, RouteTags.SUB_CHOKE).power, 1.0), "IRON DEFENSE does not help attacking")
	var clutch: GrapplingAttributes = _rated()
	clutch.traits = {"clutch": 3}
	_expect(is_equal_approx(SubmissionProfile.build(clutch, even, fresh, true).cursor, 1.0), "CLUTCH waits for the last minute behind")
	clutch.clutch_active = true
	_expect(SubmissionProfile.build(clutch, even, fresh, true).cursor > 1.04, "CLUTCH lifts the chase while active")


func _frames_until(chase: SubmissionContest, attack: bool, tilt: float) -> int:
	## Frames the same 12-frame-late player needs to end the chase his way
	## (9999 when the chase ends the other way or not at all).
	chase.begin(attack)
	var seen: Array[float] = []
	for frame: int in range(3600):
		var model: SubmissionOctagon = chase.octagon
		seen.append(model.defender_angle_deg if attack else model.attacker_angle_deg + 180.0)
		if seen.size() > 13:
			seen.remove_at(0)
		var result: String = chase.advance(Vector2.from_angle(deg_to_rad(seen[0])) * tilt, 1.0 / 60.0)
		if result != "active":
			return frame if result == ("tapout" if attack else "escape") else 9999
	return 9999


func _test_profile_in_the_chase() -> void:
	var contest: SubmissionContest = _contest()
	contest.attacker.strength = 90.0
	contest.from_state = "GROUND_MOUNT"
	contest.begin()
	_expect(contest.octagon.attacker_power > 1.2 and contest.octagon.defender_power < 0.9, "the chase applies both profiles")
	contest.advance(Vector2.ZERO, 1.0 / 60.0)
	var resting: float = contest.player_cost()
	contest.advance(Vector2.RIGHT, 1.0 / 60.0)
	_expect(contest.player_cost() > resting * 1.8, "pushing RS fully costs far more than waiting (%.2f vs %.2f /s)" % [contest.player_cost(), resting])
	_expect(contest.defense_cost > GrapplingEffort.submission_drain_rate(contest.defender, false) * 0.9, "the weaker defender pays for the strength gap")
	var hud: SubmissionHud = SubmissionHud.new()
	root.add_child(hud)
	hud.configure(contest.octagon)
	hud.show_factors(contest.player_profile(), contest.player_cost())
	_expect(hud.factors[1].text.begins_with("POWER 1") and "/s" in hud.factors[2].text, "the HUD shows what the ratings are doing to the chase: %s" % hud.factors[1].text)
	_expect(SubmissionHud.factor_color(1.2, true) == SubmissionHud.BETTER and SubmissionHud.factor_color(1.2, false) == SubmissionHud.WORSE, "green helps the player, red hurts")
	_expect(SubmissionHud.factor_color(1.01, true) == SubmissionHud.EVEN, "an even factor stays neutral")
	hud.free()
	var plain: SubmissionOctagon = SubmissionOctagon.new()
	plain.attacker_power = 2.0
	plain.start(1.0, 1.0)
	_expect(plain.attacker_power == 1.0 and plain.attacker_cursor == 1.0 and plain.attacker_grip == 1.0, "a chase without profiles keeps the original math (BoutSim)")
	var even: int = _frames_until(_contest(), true, 1.0)
	var strong: SubmissionContest = _contest()
	strong.attacker.strength = 85.0
	var quick: int = _frames_until(strong, true, 1.0)
	_expect(quick < even, "a stronger attacker finishes sooner (%d vs %d frames)" % [quick, even])
	var tired: SubmissionContest = _contest()
	tired.attacker_stamina.apply_drain(100.0, 0.6)
	tired.attacker_stamina.current = tired.attacker_stamina.current_max * 0.4
	_expect(_frames_until(tired, true, 1.0) > even, "a tired attacker takes longer or loses the hold")
	var slippery: SubmissionContest = _contest()
	slippery.defender.ratings = {"explosion": 90.0}
	slippery.defender.fight_iq = 85.0
	var escape_even: int = _frames_until(_contest(), false, 1.0)
	_expect(_frames_until(slippery, false, 1.0) < escape_even, "an explosive, smart defender escapes sooner")


func _test_tilt_and_balance() -> void:
	var model: SubmissionOctagon = SubmissionOctagon.new()
	_expect(model.tilt_scale(Vector2(0.5, 0)) == 1.0, "BoutSim keeps full speed at any tilt")
	model.player_feel = true
	_expect(is_equal_approx(model.tilt_scale(Vector2.RIGHT), 1.0), "full tilt chases at full speed")
	_expect(model.tilt_scale(Vector2(0.5, 0)) < 0.7, "a light push fine-tunes the arc")
	_expect(SubmissionOctagon.assist_for(100.0, 0.5) < SubmissionOctagon.assist_for(100.0, 1.0), "fatigue weakens the aim help")
	_expect(_chase(true, false, 1.0, 50.0) == "tapout", "even player can finish an even CPU at full tilt")
	_expect(_chase(false, false, 1.0, 50.0) == "escape", "even player can escape an even CPU")
	_expect(_chase(true, false, 1.0, 80.0) == "escape", "a better defender survives the same chase")
	_expect(_chase(false, false, 0.75, 80.0) == "tapout", "a half-hearted defense loses to a better attacker")
	_expect(_chase(true, true, 0.75, 50.0) == "tapout", "drills let a lighter push finish")


func _grazing(player_feel: bool, distance_deg: float) -> SubmissionOctagon:
	## A chase one frame into an overlap set by the distance between the arcs.
	var octagon: SubmissionOctagon = SubmissionOctagon.new()
	octagon.start(1.0, 1.0)
	octagon.player_feel = player_feel
	octagon.attacker_bar_width_deg = 80.0
	octagon.defender_bar_width_deg = 75.0
	octagon.attacker_angle_deg = 0.0
	octagon.defender_angle_deg = distance_deg
	octagon._accumulate(octagon.overlap_fraction())
	return octagon


func _test_graze_does_not_hold() -> void:
	## Regression (operator 04/12/2026: "mesmo ele pegando na pontinha continua
	## vivo"): in the playable chase a tip contact no longer counts as a hold.
	var graze: SubmissionOctagon = _grazing(true, 70.0)
	var fraction: float = graze.overlap_fraction()
	_expect(fraction > 0.0 and fraction < SubmissionOctagon.GRAZE_OVERLAP, "fixture: the arcs touch by %.0f%%" % (fraction * 100.0))
	_expect(graze.attack_total == 0.0, "a graze feeds no meter")
	_expect(graze.defense_total > 0.0, "the defender recovers through a graze")
	var free: SubmissionOctagon = _grazing(true, 120.0)
	_expect(free.overlap_fraction() == 0.0 and is_equal_approx(graze.defense_total, free.defense_total * SubmissionOctagon.GRAZE_REGAIN), "at half the rate of a free arc (%.3f vs %.3f)" % [graze.defense_total, free.defense_total])
	_expect(is_equal_approx(graze._free_frames, SubmissionOctagon.GRAZE_REGAIN) and is_equal_approx(free._free_frames, 1.0), "and the recovery ramp builds slower")
	var held: SubmissionOctagon = _grazing(true, 40.0)
	_expect(held.overlap_fraction() > SubmissionOctagon.GRAZE_OVERLAP and held.attack_total > 0.0 and held.defense_total == 0.0, "past the threshold the hold counts as before")
	var original: SubmissionOctagon = _grazing(false, 70.0)
	_expect(original.attack_total > 0.0 and original.defense_total == 0.0, "the original math (CPU vs CPU) still counts any contact")


func _test_chaser_runs_out() -> void:
	## Operator 06/12/2026 and the original (0x82cf5b58, 0x82cf35b8, N426[4]):
	## at its narrowest the attacker's arc has 10 s left, even on the target.
	var octagon: SubmissionOctagon = SubmissionOctagon.new()
	octagon.start(1.0, 1.0)
	_expect(is_equal_approx(octagon.attacker_reserve(), 1.0), "a full reserve at the start")
	octagon.attacker_power = 0.0  # the meter stays put: only time can end it
	octagon.defender_power = 0.0
	octagon.attacker_bar_width_deg = SubmissionOctagon.MIN_ATTACK_WIDTH_DEG
	octagon.defender_angle_deg = octagon.attacker_angle_deg
	_expect(is_equal_approx(octagon.attacker_reserve(), 0.5), "half the reserve once the arc is at its minimum")
	var result: String = "active"
	for _frame: int in range(9 * 60):
		result = octagon.step(Vector2.ZERO, Vector2.ZERO, 1.0 / 60.0)
	_expect(result == "active" and octagon.is_overlapping(), "on the target, 9 s at the minimum still hold")
	for _frame: int in range(2 * 60):
		if result == "active":
			result = octagon.step(Vector2.ZERO, Vector2.ZERO, 1.0 / 60.0)
	_expect(result == "escape", "after 10 s at the minimum the hold ends, on the target or not (%s)" % result)
	_expect(octagon.attacker_reserve() == 0.0, "and the reserve is empty")
