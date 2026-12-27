extends SceneTree
## OpponentBrain rules (recovered from ai_script.pac / default.xex) and the
## red CPU acting, submitting and defending in the real arena scene.

var _arena: GrapplingArena
var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_level_mask()
	_test_think_frames()
	_test_block_chance()
	_test_dominant_hold()
	_test_fatigue()
	_test_reversal_chance()
	_test_slot_choice()
	_test_repertoire_grows_with_level()
	_test_submission_risk()
	_test_chain_limit()
	_test_scramble_builds()
	_test_sim_block_timing()
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.ground.enabled = false  # this suite names the original's clips
	_arena.set_physics_process(false)
	_test_positional_matchup()
	_test_red_standing_action()
	_test_red_submission_and_escape()
	_test_red_lets_go()
	_test_player_defends_red_transition()
	_test_red_takedown_sprawled_by_player()
	_test_cpu_blocks_blue_transition()
	_test_cpu_acts_alone()
	_test_cpu_hold_choice()
	_test_cpu_holds_position()
	_test_steer_dead_band()
	_test_cpu_closes_distance()
	_arena.free()
	print("Godot opponent AI tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


func _seeded_brain(level: int, seed_value: int = 7) -> OpponentBrain:
	var random: RandomNumberGenerator = RandomNumberGenerator.new()
	random.seed = seed_value
	return OpponentBrain.new(level, random)


func _ratings(value: float) -> GrapplingAttributes:
	var attributes: GrapplingAttributes = GrapplingAttributes.new()
	for property: String in [
		"strength",
		"fight_iq",
		"submission_offense",
		"submission_defense",
		"grappling_offense",
		"grappling_defense",
		"cardio"
	]:
		attributes.set(property, value)
	return attributes


func _test_level_mask() -> void:
	_expect(
		OpponentBrain.level_enabled(0x3f, 0) and OpponentBrain.level_enabled(0x3f, 4),
		"0x3f enables every level"
	)
	_expect(
		not OpponentBrain.level_enabled(0x07, 2) and OpponentBrain.level_enabled(0x07, 3),
		"0x07 starts at level 3"
	)
	_expect(
		not OpponentBrain.level_enabled(0x03, 3) and OpponentBrain.level_enabled(0x03, 4),
		"0x03 only at levels 4-5"
	)
	_expect(
		OpponentBrain.level_enabled(0x39, 0) and not OpponentBrain.level_enabled(0x39, 3),
		"0x39 skips levels 3-4"
	)


func _test_think_frames() -> void:
	var easy: OpponentBrain = _seeded_brain(0)
	var hard: OpponentBrain = _seeded_brain(4)
	for _i: int in range(50):
		_expect(easy.think_frames() >= 30, "level 0 adds DifficultyWait 30 frames")
		_expect(
			hard.think_frames() == roundi(OpponentBrain.MIN_THINK_FRAMES * OpponentBrain.read_pace),
			"level 4 skips WaitAttack (then reads READ_PACE x longer)"
		)


func _test_block_chance() -> void:
	var strong: GrapplingAttributes = _ratings(90.0)
	var weak: GrapplingAttributes = _ratings(20.0)
	var hard: OpponentBrain = _seeded_brain(4)
	var easy: OpponentBrain = _seeded_brain(0)
	_expect(
		is_equal_approx(hard.block_chance(_ratings(100.0), _ratings(0.0), 1.0, 4), 1.0),
		"dominant fresh defender always blocks at level 4"
	)
	_expect(
		hard.block_chance(weak, strong, 1.0, 12) < hard.block_chance(strong, weak, 1.0, 12),
		"better defender blocks more"
	)
	_expect(
		easy.block_chance(weak, strong, 1.0, 4) < hard.block_chance(weak, strong, 1.0, 4),
		"low level blocks less"
	)
	_expect(
		hard.block_chance(strong, weak, 0.0, 12) < hard.block_chance(strong, weak, 1.0, 12),
		"tired defender blocks less"
	)
	_expect(
		hard.block_chance(strong, weak, 0.0, 12) <= hard.block_chance(strong, weak, 1.0, 12) * 0.06,
		"spent defender almost never blocks"
	)


func _test_positional_matchup() -> void:
	_reset_position("GROUND_SIDECTRL")
	var original_blue: GrapplingAttributes = _arena.attributes_a
	var original_red: GrapplingAttributes = _arena.attributes_b
	_arena.attributes_a = _ratings(70.0)
	_arena.attributes_b = _ratings(50.0)
	_arena.transition_by_red = false
	_expect(TransitionDefense.window_frames(_arena) == 10, "20-point attack edge closes at frame 10")
	_arena.transition_by_red = true
	_expect(TransitionDefense.window_frames(_arena) == 26, "20-point defense edge closes at frame 26")
	var cpu: OpponentBrain = _seeded_brain(2)
	var defender: GrapplingAttributes = _ratings(60.0)
	var vs_expert: float = cpu.block_chance(defender, _ratings(80.0), 1.0, 12)
	var vs_novice: float = cpu.block_chance(defender, _ratings(40.0), 1.0, 12)
	_expect(vs_novice >= vs_expert * 1.5, "same defender blocks a weaker attacker more often")
	_arena.attributes_a = original_blue
	_arena.attributes_b = original_red
	_arena.transition_by_red = false


func _test_dominant_hold() -> void:
	## Operator 30/11/2026: on top the CPU kept switching positions and burned out.
	var side: Dictionary = {
		"sub": {"clip": "x", "next": "SUBMIT_KIMURA_SIDE"},
		"major": {"clip": "y", "next": "GROUND_MOUNT"},
		"minor": {"clip": "z", "next": "GROUND_HALFGUARD"},
		"escape": {"clip": "w", "next": "NEUTRAL"},
	}
	var kept: Dictionary = OpponentBrain.dominant_routes(side, "GROUND_SIDECTRL")
	_expect(kept.has("sub") and kept.has("major"), "side control keeps the submission and the mount")
	_expect(not kept.has("minor") and not kept.has("escape"), "side control drops moves to worse spots")
	var mount: Dictionary = {"minor": {"clip": "a", "next": "GROUND_SIDECTRL"}}
	_expect(OpponentBrain.dominant_routes(mount, "GROUND_MOUNT").is_empty(), "nothing better than mount: hold")
	var guard: Dictionary = {"minor": {"clip": "a", "next": "NEUTRAL"}}
	_expect(OpponentBrain.dominant_routes(guard, "GROUND_OPENGUARD").size() == 1, "inside the guard it still works")


func _test_fatigue() -> void:
	## Operator 27/11/2026: a CPU without energy must not keep doing everything.
	_expect(OpponentBrain.act_chance(0.0) < 0.01, "spent CPU rests instead of acting")
	_expect(OpponentBrain.act_chance(0.25) < 0.6, "tired CPU acts less often")
	_expect(is_equal_approx(OpponentBrain.act_chance(0.8), 1.0), "fresh CPU acts every tick")
	var brain: OpponentBrain = _seeded_brain(4)
	_expect(
		brain.think_frames(0.0) >= OpponentBrain.MIN_THINK_FRAMES * 3,
		"spent CPU thinks three times slower"
	)
	var ratings: GrapplingAttributes = _ratings(50.0)
	_expect(
		(
			GrapplingEffort.regeneration_rate(ratings, false, true)
			< GrapplingEffort.regeneration_rate(ratings) * 0.5
		),
		"holding a position recovers far less than standing apart"
	)


func _test_reversal_chance() -> void:
	var brain: OpponentBrain = _seeded_brain(2)
	for _i: int in range(30):
		var chance: float = brain.reversal_chance(_ratings(60.0), _ratings(60.0))
		_expect(
			is_zero_approx(chance) or is_equal_approx(chance, 0.18),
			"level 2 TRR is 0 or 30%% of sweep: %f" % chance
		)


func _test_slot_choice() -> void:
	var brain: OpponentBrain = _seeded_brain(2)
	var stats := BoutStats.new()
	stats.blocked(0, RouteTags.PASS, "GROUND_OPENGUARD", "A", "pass")
	_expect(stats.just_denied(1, "GROUND_OPENGUARD", "A", "pass"), "the attacker remembers the blocked route")
	_expect(not stats.just_denied(1, "GROUND_OPENGUARD", "B", "pass"), "a different role has different routes")
	_expect(not stats.just_denied(0, "GROUND_OPENGUARD", "A", "pass"), "a block does not penalize the defender")
	stats.attempted(1, RouteTags.ADVANCE)
	_expect(not stats.just_denied(1, "GROUND_OPENGUARD", "A", "pass"), "the next attempt clears the memory")
	var hold: Dictionary = {"escape": {}}
	_expect(
		brain.choose_slot(hold, "SUBMIT_RNC", _ratings(50.0), 0.9, 0.5) == "",
		"fresh attacker never releases its hold"
	)
	_expect(
		brain.choose_slot(hold, "SUBMIT_RNC", _ratings(50.0), 0.1, 0.5) == "escape",
		"spent attacker releases"
	)
	_expect(
		brain.choose_slot({}, "GROUND_MOUNT", _ratings(50.0), 1.0, 1.0) == "",
		"no routes, no action"
	)
	var fresh: float = brain.submission_weight(_ratings(50.0), 0.8, 0.8)
	_expect(
		is_equal_approx(
			brain.submission_weight(_ratings(50.0), 0.8, 0.2), (fresh + 30.0 * 0.75) * 2.0
		),
		"tired target doubles submit weight"
	)


func _test_repertoire_grows_with_level() -> void:
	var routes: Dictionary = {}
	for index: int in range(40):
		routes["cmd%d" % (1001 + index)] = {}
	var easy: int = _seeded_brain(0).known_slots(routes, "GROUND_MOUNT").size()
	var hard: int = _seeded_brain(3).known_slots(routes, "GROUND_MOUNT").size()
	_expect(
		easy < hard and hard <= 40,
		"level 3 knows more techniques (%d) than level 0 (%d)" % [hard, easy]
	)
	_expect(
		_seeded_brain(0).known_slots({"minor": {}}, "NEUTRAL").size() == 1,
		"a lone technique is always available"
	)
	_expect(
		(
			_seeded_brain(0).known_slots(routes, "GROUND_MOUNT")
			== _seeded_brain(0, 99).known_slots(routes, "GROUND_MOUNT")
		),
		"repertoire is stable across bouts"
	)


func _reset_position(state: String, blue: String = "A") -> void:
	_arena.turtle_side.side = 1
	_arena.blue_track = blue
	_arena.bout_finished = false
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena.pending_state = ""
	_arena.pending_slot = ""
	_arena.transition_by_red = false
	_arena.submission_by_red = false
	_arena.state_machine.stamina_a = StaminaPool.new()
	_arena.state_machine.stamina_b = StaminaPool.new()
	_arena.submission_minigame.active = false
	_arena._enter_idle_state(state)


func _finish_clip() -> void:
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	_arena.fighter_b.advance_pose(duration + 0.01)
	_arena.fighter_a.advance_pose(duration + 0.01)


func _test_red_standing_action() -> void:
	_reset_position("NEUTRAL")
	_arena.trigger_red_action("major")
	_expect(_arena.is_transitioning and _arena.transition_by_red, "red starts its own transition")
	_expect(_arena.fighter_b.current_clip() == "FB052_00_A", "red plays the initiator track")
	_expect(_arena.fighter_a.current_clip() == "FB052_00_B", "blue plays the reaction track")
	_finish_clip()
	_expect(
		_arena.state_machine.current_state == "CLINCH_OVERUNDER", "red entry reaches the clinch"
	)
	_expect(_arena.blue_track == "B", "blue takes the other track after red acts")
	_expect(
		_arena.state_machine.stamina_a.current == 100.0, "red's action costs only red's stamina"
	)


func _test_red_submission_and_escape() -> void:
	_reset_position("GROUND_MOUNT", "B")
	_arena.trigger_red_action("sub")
	_expect(
		_arena.submission_by_red and not _arena.contest.player_is_attacker,
		"player defends red's submission"
	)
	_finish_clip()
	_expect(
		_arena.state_machine.current_state == "SUBMIT_KATAGATAME_MOUNT", "red locks the submission"
	)
	_expect(_arena.fighter_b.current_clip() == "LC000_00_A", "red holds the attacker track")
	_expect(
		not _arena.routes_for(_arena.state_machine.current_state).has("escape"),
		"caught player cannot release red's hold"
	)
	_arena._trigger_action("escape")
	_expect(not _arena.is_transitioning, "player escape button does nothing in red's hold")
	_arena._trigger_action("escape", true)
	_expect(
		_arena.is_transitioning and _arena.active_clip == "LC070_00",
		"contest escape releases red's hold"
	)
	_finish_clip()
	_expect(
		_arena.state_machine.current_state == "GROUND_MOUNT" and _arena.blue_track == "B",
		"red keeps the mount after release"
	)


func _test_red_lets_go() -> void:
	_reset_position("GROUND_MOUNT", "B")
	_arena.trigger_red_action("sub")
	_finish_clip()
	_arena.submission_minigame.elapsed_seconds = 2.0
	_arena.submission_minigame.meter = -92.0
	_arena.opponent.defend_only = true
	_arena.opponent.tick(1.0 / 60.0)
	_expect(not _arena.is_transitioning, "a defensive drill never starts a move")
	_arena.opponent.defend_only = false
	_arena.opponent.tick(1.0 / 60.0)
	_expect(_arena.pending_slot == "escape" and not _arena.submission_minigame.active,
		"red voluntarily abandons a failing arm triangle")
	_finish_clip()
	_expect(_arena.state_machine.current_state == "GROUND_MOUNT" and _arena.blue_track == "B",
		"letting go in time keeps mount")


func _test_submission_risk() -> void:
	var brain: OpponentBrain = _seeded_brain(3)
	var chase: SubmissionOctagon = SubmissionOctagon.new()
	var view: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	var own: GrapplingAttributes = _ratings(70.0)
	chase.start(0.8, 0.8, 70.0, 70.0)
	brain.start_hold(true)
	chase.meter = -50.0
	_expect(not brain.review_due(chase), "no reaction before the reading delay")
	chase.elapsed_seconds = 2.0
	_expect(brain.hold_choice("SUBMIT_TRIANGLE_GUARD", chase, own, view, "ibjjf_open") == "escape",
		"protect guard when the defender could pass")
	brain.start_hold(true)
	_expect(brain.hold_choice("SUBMIT_KNEEBAR", chase, own, view, "ibjjf_open") == "",
		"no invented positional threat without a counter")
	view.points_rules = true
	view.time_left_share = 0.1
	view.score_diff = -30
	brain.start_hold(true)
	_expect(brain.hold_choice("SUBMIT_TRIANGLE_GUARD", chase, own, view, "ibjjf_open") == "",
		"behind late, accept the same risk")
	view.score_diff = 30
	brain.start_hold(true)
	_expect(brain.hold_choice("SUBMIT_TRIANGLE_GUARD", chase, own, view, "ibjjf_open") == "escape",
		"ahead late, keep the guard")
	chase.meter = 85.0
	chase.attacker_stamina = 0.05
	brain.start_hold(false)
	_expect(brain.hold_choice("SUBMIT_TRIANGLE_GUARD", chase, own, view, "ibjjf_open") == "",
		"keep a nearly finished hold even when tired")
	var sim: BoutSim = BoutSim.new()
	sim.setup(own, "", _ratings(70.0), "", 77)
	sim.state = "SUBMIT_TRIANGLE_GUARD"
	sim._begin_chase(0, RouteTags.SUB_CHOKE, 0.0)
	sim.octagon.defense_total = 120.0
	sim.step()
	_expect(sim.actor == 1 and sim.slot == OriginalRoutes.COUNTER_SLOT and sim.next_state == "GROUND_SIDECTRL",
		"successful defender passes in simulation too")


func _test_chain_limit() -> void:
	var brain: OpponentBrain = _seeded_brain(3)
	brain.plan = GamePlan.for_archetype("guard_player", {"chain_attacker": 3})
	var chase: SubmissionOctagon = SubmissionOctagon.new()
	var view: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	var own: GrapplingAttributes = _ratings(70.0)
	chase.start(0.9, 0.9, 70.0, 70.0)
	chase.elapsed_seconds = 4.0
	var switches: int = 0
	for attempt: int in range(20):
		brain.start_hold(false)
		var choice: String = brain.hold_choice("SUBMIT_TRIANGLE_GUARD", chase, own, view, "ibjjf_open")
		if choice == "sub_fourth":
			switches += 1
			brain.start_hold(true)
			_expect(brain.hold_choice("SUBMIT_ARMBAR_GUARD", chase, own, view, "ibjjf_open") not in OpponentBrain.SUB_SLOTS,
				"an armbar cannot restart the triangle chase forever")
	_expect(switches > 0, "a chain attacker switches a stalled triangle to an armbar")


func _test_scramble_builds() -> void:
	var view: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	view.own_track = "B"
	var brain: OpponentBrain = _seeded_brain(3)
	var own: GrapplingAttributes = _ratings(70.0)
	var bursts: Array[int] = []
	for explosion: int in [40, 95]:
		own.ratings["explosion"] = explosion
		brain.rng.seed = 33
		var fast: int = 0
		for i: int in range(200):
			var delay: int = brain.settle_frames("GROUND_OPENGUARD", RouteTags.SWEEP, own, 0.9, view)
			fast += int(delay < 60)
		bursts.append(fast)
	_expect(bursts[1] > bursts[0] and bursts[0] > 0, "explosion changes the scramble rate within one style")
	_expect(brain.settle_frames("GROUND_OPENGUARD", RouteTags.SWEEP, own, 0.05, view) >= 60,
		"no burst on an empty tank")
	view.own_track = "A"
	view.stabilizing = true
	_expect(brain.settle_frames("GROUND_MOUNT", RouteTags.SWEEP, own, 0.9, view) >= 60,
		"bank the points first")


func _test_sim_block_timing() -> void:
	var sim: BoutSim = BoutSim.new()
	sim.setup(_ratings(70.0), "", _ratings(70.0), "", 51)
	sim.state = "GROUND_SIDECTRL"
	var route: Dictionary = sim._routes(0)["major"]
	var answer: Dictionary = TransitionDefense.answer_for(sim.state, "A", route["clip"])
	_expect(answer.has("block"), "the tested advance has a measured paired block")
	if not answer.has("block"):
		return
	sim.trigger(0, "major", route)
	sim._block_decided = true
	sim._block(1)
	var duration: int = roundi(BoutSim.clip_seconds(answer["block"]) * 60.0)
	for frame: int in range(duration - 1):
		sim.step()
	_expect(sim.moving and sim.slot == TransitionDefense.BLOCK_SLOT, "the block takes its full clip")
	sim.step()
	_expect(not sim.moving and sim.state == "GROUND_SIDECTRL" and sim.stats.done[0].is_empty(),
		"a blocked move never completes or changes position")


func _test_player_defends_red_transition() -> void:
	_reset_position("GROUND_SIDECTRL", "B")
	var routes: Dictionary = _arena.routes_for_red("GROUND_SIDECTRL")
	_arena.trigger_red_action("major")
	_expect(routes.has("major") and _arena.transition_by_red, "red attacks from side control")
	_arena.transition_frames = 6
	_expect(_arena.defense_window_open(), "player's defense window opens on red's transition")
	TransitionDefense.defend(_arena)
	_expect(
		_arena.pending_slot == TransitionDefense.BLOCK_SLOT and _arena.pending_state == "GROUND_SIDECTRL",
		"player block keeps side control"
	)
	_expect(_arena.state_machine.stamina_a.current < 100.0, "blocking costs blue's stamina")


func _test_red_takedown_sprawled_by_player() -> void:
	_reset_position("NEUTRAL")
	_arena.bout_stats = BoutStats.new()
	# The shot measures the real distance between the bodies (StandingRange):
	# pose the standing idle, without the blend from the previous test's
	# ground position, before asking for it.
	PracticeDrills.cut_pose(_arena)
	_arena.trigger_red_action("takedown")
	_expect(_arena.pending_tag == RouteTags.TAKEDOWN, "red's shot is tagged a takedown (distance %.3f m: %s)" % [_arena._fighter_distance_m(), _arena.last_defense_msg])
	TransitionDefense.defend(_arena)
	_expect(
		_arena.bout_stats.count(0, "takedown_stuffed") == 1 and _arena.bout_stats.attempts[1].get("takedown", 0) == 1,
		"the sprawl counts a stuffed takedown for blue (SPRAWL WALL) and an attempt for red"
	)
	_expect(
		_arena.active_clip == "MC101_00" and _arena.fighter_a.current_clip() == "MC101_00_A",
		"blue sprawls on top of red's shot"
	)
	_finish_clip()
	_expect(
		_arena.state_machine.current_state == "GROUND_SPRAWLNORMAL" and _arena.blue_track == "A",
		"blue controls the front headlock"
	)
	_expect(_arena.bout_stats.done[1].is_empty(), "a sprawled shot is not a completed takedown")


func _test_cpu_blocks_blue_transition() -> void:
	_reset_position("GROUND_SIDECTRL")
	var driver: OpponentDriver = OpponentDriver.new(_arena, _seeded_brain(4))
	_arena.attributes_b = _ratings(100.0)
	_arena.attributes_a = _ratings(0.0)
	_arena._trigger_action("major")
	for frame: int in range(30):
		_arena.transition_frames = frame
		driver.tick(1.0 / 60.0)
		if _arena.pending_slot in [TransitionDefense.BLOCK_SLOT, TransitionDefense.REVERSAL_SLOT]:
			break
	_expect(
		_arena.pending_slot in [TransitionDefense.BLOCK_SLOT, TransitionDefense.REVERSAL_SLOT],
		"dominant CPU blocks blue's pass (%s)" % _arena.pending_slot
	)
	_expect(_arena.state_machine.stamina_b.current < 100.0, "CPU block costs red's stamina")
	_arena.attributes_a = GrapplingAttributes.new()
	_arena.attributes_b = GrapplingAttributes.new()


func _test_cpu_acts_alone() -> void:
	_reset_position("GROUND_SIDECTRL", "B")
	var driver: OpponentDriver = OpponentDriver.new(_arena, _seeded_brain(4))
	for _frame: int in range(360):
		driver.tick(1.0 / 60.0)
		if _arena.is_transitioning:
			break
	_expect(
		_arena.is_transitioning and _arena.transition_by_red, "CPU starts an action after thinking"
	)


func _test_steer_dead_band() -> void:
	# Regression (operator 29/11/2026): a few cm off range made the CPU shuffle.
	_expect(OpponentDriver.steer_radial(1.05, 1.0) == 0.0, "a few cm off range: no step")
	_expect(OpponentDriver.steer_radial(0.95, 1.0) == 0.0, "a few cm too close: no step")
	_expect(OpponentDriver.steer_radial(2.0, 1.0) > 0.5, "far: walks in")
	_expect(OpponentDriver.steer_radial(0.5, 1.0) < -0.3, "too close: backs off")


func _test_cpu_closes_distance() -> void:
	_reset_position("NEUTRAL")
	var driver: OpponentDriver = OpponentDriver.new(_arena, _seeded_brain(2))
	_arena.fighter_a.global_position += Vector3(0.0, 0.0, -2.5)
	var before: float = _arena._fighter_distance_m()
	for _frame: int in range(90):
		driver.tick(1.0 / 60.0)
		_arena.fighter_b.advance_pose(1.0 / 60.0)
	_expect(
		_arena._fighter_distance_m() < before - 0.5,
		(
			"CPU walks toward a distant player (%.2f -> %.2f m)"
			% [before, _arena._fighter_distance_m()]
		)
	)


func _test_cpu_hold_choice() -> void:
	## Operator 06/12/2026: the CPU holds too, and holding costs energy.
	var cpu: OpponentBrain = _seeded_brain(2)
	var under: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	under.own_track = "B"
	var holds: int = 0
	for _turn: int in range(400):
		holds += int(cpu.wants_position_hold("GROUND_SIDECTRL", under, 1.0, 50.0))
	_expect(holds > 60 and holds < 140, "underneath it holds on about a quarter of its turns (%d of 400)" % holds)
	_expect(not cpu.wants_position_hold("GROUND_SIDECTRL", under, OpponentBrain.HOLD_MIN_RATIO - 0.01, 50.0), "never without the stamina for it")
	_expect(not cpu.wants_position_hold("NEUTRAL", under, 1.0, 50.0), "never standing")
	var top: OpponentBrain.BoutView = OpponentBrain.BoutView.new()
	top.own_track = "A"
	_expect(not cpu.wants_position_hold("GROUND_SIDECTRL", top, 1.0, 50.0), "on top only while banking or riding a lead")
	top.stabilizing = true
	_expect(cpu.wants_position_hold("GROUND_SIDECTRL", top, 1.0, 50.0), "on top it holds to bank the position")


func _test_cpu_holds_position() -> void:
	_reset_position("GROUND_SIDECTRL")  # Blue on top, Red underneath
	var driver: OpponentDriver = OpponentDriver.new(_arena, _seeded_brain(4))
	driver.hold_frames = 0
	_arena.attributes_b = _ratings(0.0)  # a weak defender: the hold, not the rating, blocks
	_arena.attributes_a = _ratings(100.0)
	driver.tick(1.0 / 60.0)  # settles on the position
	driver.holding_frames = 120
	var before: float = _arena.state_machine.stamina_b.current
	for _frame: int in range(30):
		driver.tick(1.0 / 60.0)
	_expect(_arena.fighter_b.current_clip() == "HG080_00_A", "Red underneath plays the captured hold (%s)" % _arena.fighter_b.current_clip())
	_expect(_arena.state_machine.stamina_b.current < before, "holding spends Red's stamina")
	_arena._trigger_action("major")
	for frame: int in range(4, 12):
		_arena.transition_frames = frame
		driver.tick(1.0 / 60.0)
		if _arena.pending_slot == TransitionDefense.BLOCK_SLOT:
			break
	_expect(_arena.pending_slot == TransitionDefense.BLOCK_SLOT, "a holding CPU blocks Blue's pass as the window opens (%s)" % _arena.pending_slot)
	_reset_position("GROUND_SIDECTRL")
	driver.tick(1.0 / 60.0)
	driver.holding_frames = 120
	driver.tick(1.0 / 60.0)
	_arena.state_machine.stamina_b.current = _arena.state_machine.stamina_b.current_max * (OpponentBrain.HOLD_STOP_RATIO - 0.05)
	driver.tick(1.0 / 60.0)
	_expect(driver.holding_frames == 0 and _arena.fighter_b.current_clip() == "HG000_00_B", "spent, it lets go (%s)" % _arena.fighter_b.current_clip())
	_arena.attributes_a = GrapplingAttributes.new()
	_arena.attributes_b = GrapplingAttributes.new()
