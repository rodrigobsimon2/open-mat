extends SceneTree
## UFC BJJ rules (BoutRules, RoundJudging, BoutDirector) and the Start menu.
## Source: "UFC BJJ Rules and Scoring" (ufc.com.br); docs/regras_ufc_bjj.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_rulesets()
	_test_criteria_order()
	_test_margins()
	_test_decisions()
	await _test_bout_in_arena()
	await _test_championship_round()
	await _test_pause_menu()
	print("Godot rules/menu tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _fighter(
	attempts: Array = [], actions: int = 0, control: float = 0.0
) -> RoundJudging.FighterRound:
	var fighter: RoundJudging.FighterRound = RoundJudging.FighterRound.new()
	for progress: float in attempts:
		fighter.attempts.append(progress)
	fighter.takedowns = actions
	fighter.control_seconds = control
	return fighter


func _test_rulesets() -> void:
	var regular: BoutRules = BoutRules.named("ufc_bjj")
	_expect(regular.rounds == 3 and regular.round_seconds == 300.0, "UFC BJJ: 3 rounds of 5 min")
	_expect(regular.rest_seconds == 60.0 and not regular.championship, "1 min rest, no extra round")
	var title: BoutRules = BoutRules.named("ufc_bjj_title")
	_expect(
		title.championship and title.championship_seconds == 180.0,
		"title: 3-min championship round"
	)
	_expect(title.championship_rest_seconds == 120.0, "2-min rest before the championship round")
	_expect(not regular.open_scoring and not title.open_scoring, "UFC BJJ scoring is closed")
	_expect(BoutRules.named("unknown").id == "ufc_bjj", "unknown ruleset falls back to UFC BJJ")
	_expect(regular.clock_scale > 1.0, "game clock runs faster than real time")


func _test_criteria_order() -> void:
	var judge: Dictionary = RoundJudging.JUDGES[1]
	var submitter: RoundJudging.FighterRound = _fighter([0.5])
	var controller: RoundJudging.FighterRound = _fighter([], 2, 200.0)
	_expect(
		RoundJudging.round_winner(submitter, controller, judge) == 0,
		"a meaningful submission attempt beats actions and control"
	)
	_expect(
		RoundJudging.round_winner(_fighter([], 1, 0.0), _fighter([], 0, 120.0), judge) == 0,
		"initiation of action beats duration of control"
	)
	_expect(
		RoundJudging.round_winner(_fighter([], 0, 10.0), _fighter([], 0, 60.0), judge) == 1,
		"control decides when nothing else does"
	)
	_expect(
		RoundJudging.round_winner(_fighter(), _fighter(), judge) == -1,
		"nothing separates an empty round"
	)
	_expect(
		RoundJudging.round_winner(_fighter([0.05]), _fighter([], 0, 30.0), judge) == 1,
		"an attempt without meaningful defense is not a decisive criterion"
	)


func _test_margins() -> void:
	var judge: Dictionary = RoundJudging.JUDGES[0]
	_expect(
		RoundJudging.score_round(_fighter([], 1), _fighter(), judge) == PackedInt32Array([10, 9]),
		"close round is 10-9"
	)
	_expect(
		(
			RoundJudging.score_round(_fighter([0.5, 0.6], 1, 60.0), _fighter(), judge)
			== PackedInt32Array([10, 8])
		),
		"overwhelmingly dominant round is 10-8"
	)
	_expect(
		(
			RoundJudging.score_round(_fighter(), _fighter([0.9], 2, 200.0), judge)
			== PackedInt32Array([7, 10])
		),
		"completely dominant with a near finish is 10-7"
	)
	_expect(
		RoundJudging.score_round(_fighter(), _fighter(), judge) == PackedInt32Array([10, 10]),
		"empty round is 10-10 (adaptation)"
	)


func _test_decisions() -> void:
	var unanimous: Array[PackedInt32Array] = [[30, 27], [29, 28], [29, 28]]
	_expect(RoundJudging.decision(unanimous) == {"winner": 0, "kind": "unanimous"}, "3-0 unanimous")
	var split: Array[PackedInt32Array] = [[29, 28], [28, 29], [28, 29]]
	_expect(RoundJudging.decision(split) == {"winner": 1, "kind": "split"}, "2-1 split")
	var majority: Array[PackedInt32Array] = [[29, 28], [29, 28], [28, 28]]
	_expect(RoundJudging.decision(majority)["kind"] == "majority", "2 + even card is majority")
	var draw: Array[PackedInt32Array] = [[29, 28], [28, 29], [28, 28]]
	_expect(RoundJudging.decision(draw)["winner"] == -1, "1-1-even is a draw")


func _short_rules(title: bool) -> BoutRules:
	var rules: BoutRules = BoutRules.named("ufc_bjj_title" if title else "ufc_bjj")
	rules.round_seconds = 2.0
	rules.rest_seconds = 1.0
	rules.championship_seconds = 2.0
	rules.championship_rest_seconds = 1.0
	rules.clock_scale = 1.0
	return rules


func _make_arena() -> GrapplingArena:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.opponent_ai = false
	root.add_child(arena)
	return arena


func _test_bout_in_arena() -> void:
	var arena: GrapplingArena = _make_arena()
	await process_frame
	_expect(
		arena.get_node_or_null("CanvasLayer/HudLabel") == null, "the on-screen command text is gone"
	)
	_expect(arena.bout != null and arena.bout.rules.id == "ufc_bjj", "arena runs a UFC BJJ bout")
	_expect(arena.scoreboard != null, "scoreboard on screen")
	var bout: BoutDirector = arena.bout
	bout.rules = _short_rules(false)
	bout.reset()
	arena.state_machine.current_state = "GROUND_MOUNT"
	arena.blue_track = "A"
	bout._previous_state = "GROUND_MOUNT"
	bout.advance(1.0)
	_expect(is_equal_approx(bout.stats[0].control_seconds, 1.0), "top fighter accrues control")
	_expect("ROUND 1/3" in bout.headline(), "headline shows the round")
	bout.advance(1.5)
	_expect(bout.phase == BoutDirector.Phase.REST and arena.interval, "round end starts the rest")
	_expect(arena.state_machine.current_state == "NEUTRAL", "rest separates the fighters")
	_expect(
		bout.round_cards.size() == 1 and bout.round_cards[0][0] == PackedInt32Array([10, 9]),
		"blue wins round 1 10-9"
	)
	arena.scoreboard.refresh(bout)
	_expect(
		arena.scoreboard.detail.text == "", "closed scoring: no cards on screen during the rest"
	)
	_expect(not "10-" in arena.scoreboard.headline.text, "headline shows only the rest clock")
	bout.advance(1.5)
	_expect(
		bout.phase == BoutDirector.Phase.ROUND and bout.round_number == 2 and not arena.interval,
		"round 2 starts"
	)
	bout.advance(2.5)
	bout.advance(1.5)
	bout.advance(2.5)
	_expect(bout.phase == BoutDirector.Phase.OVER, "decision after 3 rounds")
	_expect(
		arena.bout_finished and arena.finish_method == "decision" and not arena.winner_red,
		"blue wins on the cards"
	)
	_expect(
		bout.result["kind"] == "unanimous",
		"all judges gave blue round 1 (got %s)" % str(bout.result)
	)
	_expect(
		"UNANIMOUS DECISION" in bout.result_text() and "30-29" in bout.result_text(),
		"result text with totals"
	)
	arena.restart_bout()
	_expect(
		(
			bout.phase == BoutDirector.Phase.ROUND
			and bout.round_number == 1
			and not arena.bout_finished
		),
		"restart resets the bout"
	)
	arena.state_machine.current_state = "SUBMIT_ARMBAR_A"
	arena.submission_by_red = true
	arena.submission_minigame.meter = 80.0
	bout._previous_state = "GROUND_MOUNT"
	bout.advance(0.5)
	_expect(
		bout.stats[1].attempts.size() == 1 and bout.stats[1].near_finish(),
		"hold is a near-finish attempt for red"
	)
	arena._finish_submission()
	bout.advance(0.1)
	_expect(
		bout.result["kind"] == "submission" and bout.result["winner"] == 1,
		"tapout ends the bout for red"
	)
	arena.queue_free()
	await process_frame


func _test_championship_round() -> void:
	var arena: GrapplingArena = _make_arena()
	await process_frame
	var bout: BoutDirector = arena.bout
	bout.rules = _short_rules(true)
	bout.reset()
	for step: int in range(5):  # 3 empty rounds + 2 rests: all 10-10 -> draw
		bout.advance(2.5)
	_expect(
		bout.phase == BoutDirector.Phase.CHAMPIONSHIP_REST,
		"title draw goes to the championship round"
	)
	bout.advance(1.5)
	_expect(bout.phase == BoutDirector.Phase.CHAMPIONSHIP, "championship round runs")
	_expect("CHAMPIONSHIP ROUND" in bout.headline(), "headline names the championship round")
	bout.stats[1].takedowns = 1
	bout.advance(2.5)
	_expect(
		bout.result["kind"] == "championship" and bout.result["winner"] == 1,
		"judged solely on that round"
	)
	arena.queue_free()
	await process_frame


func _test_pause_menu() -> void:
	var arena: GrapplingArena = _make_arena()
	await process_frame
	var menu: PauseMenu = arena.get_node_or_null("PauseMenu") as PauseMenu
	_expect(menu != null and not menu.visible, "menu installed and hidden")
	_expect(InputMap.has_action(PauseMenu.ACTION), "Start is mapped to pause_menu")
	var start: InputEventJoypadButton = InputEventJoypadButton.new()
	start.button_index = JOY_BUTTON_START
	start.pressed = true
	_expect(start.is_action(PauseMenu.ACTION), "Start button opens the menu")
	var cross: InputEventJoypadButton = InputEventJoypadButton.new()
	cross.button_index = JOY_BUTTON_A
	var circle: InputEventJoypadButton = InputEventJoypadButton.new()
	circle.button_index = JOY_BUTTON_B
	_expect(cross.is_action(&"ui_accept"), "Cross/A presses the focused menu button")
	_expect(circle.is_action(&"ui_cancel"), "Circle/B goes back in the menu")
	menu.open()
	_expect(paused and menu.visible, "menu pauses the bout")
	_expect(menu.buttons.size() == 3 and menu.buttons[0].text == "RESUME", "Resume, Restart, Moves")
	menu.choose(2)
	_expect(
		menu.moves_page.get_parent().visible and "Available moves" in menu.moves_label.text,
		"Moves lists the moves"
	)
	menu.show_main()
	menu.choose(0)
	_expect(not paused and not menu.visible, "Resume resumes")
	arena.bout_finished = true
	menu.open()
	menu.choose(1)
	_expect(not paused and not arena.bout_finished, "Restart restarts the bout")
	arena.queue_free()
	await process_frame
