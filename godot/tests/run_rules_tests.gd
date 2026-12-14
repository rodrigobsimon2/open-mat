extends SceneTree
## UFC BJJ rules (BoutRules, RoundJudging, BoutDirector) and the Start menu.
## Source: "UFC BJJ Rules and Scoring" (ufc.com.br); AGENTS.md.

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
	_test_corner_advice()
	_test_ufc_review()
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


func _test_ufc_review() -> void:
	## UFC BJJ rules page (ufc.com.br, 23/06/2025), reviewed 01/12/2026.
	var blue: RoundJudging.FighterRound = RoundJudging.FighterRound.new()
	var red: RoundJudging.FighterRound = RoundJudging.FighterRound.new()
	blue.takedowns = 1
	_expect(RoundJudging.score_round(blue, red, RoundJudging.JUDGES[0]) == PackedInt32Array([10, 9]), "a takedown wins a quiet round 10-9")
	blue.deductions = 1
	_expect(RoundJudging.score_round(blue, red, RoundJudging.JUDGES[0]) == PackedInt32Array([9, 9]), "a referee's point deduction comes off that round's card")
	var mount: RoundJudging.FighterRound = RoundJudging.FighterRound.new()
	mount.advances = 1
	_expect(mount.actions() == 1, "mount and back taken count as offense toward a finish")
	_expect(not BoutDirector.dominant_control("GROUND_OPENGUARDCLINCH") and BoutDirector.dominant_control("GROUND_SIDECTRL"), "sitting in a guard is not control; side control is")


func _test_corner_advice() -> void:
	var blue: RoundJudging.FighterRound = _fighter([0.85], 2, 45.0)
	blue.sweeps = 1
	blue.passes = 1
	var red: RoundJudging.FighterRound = _fighter([0.4], 1, 10.0)
	red.passes = 1
	var pool: StaminaPool = StaminaPool.new(100.0)
	pool.current_max = 68.0
	var pos: String = CornerAdviceHud.positive_feedback(blue, red)
	var imp: String = CornerAdviceHud.improvement_feedback(blue, red, pool)
	_expect("almost finished the submission" in pos, "positive feedback highlights near-finish sub")
	_expect("takedown" in pos, "positive feedback highlights takedowns landed")
	_expect(
		"RS" in imp and "R2" in imp,
		"improvement feedback gives controller-only RS/R2 coaching prompts"
	)
	var quiet_pos: String = CornerAdviceHud.positive_feedback(_fighter(), _fighter())
	_expect("Stay patient" in quiet_pos, "empty round falls back to original IA174 patience line")
	var clean_blue: RoundJudging.FighterRound = _fighter([0.5], 1, 30.0)
	var clean_imp: String = CornerAdviceHud.improvement_feedback(
		clean_blue, _fighter(), StaminaPool.new(100.0)
	)
	_expect(
		"Keep the pressure on" in clean_imp and "R3" in clean_imp, "flawless round tells him to keep the pressure and finish with R3 (Amateur controls, a248b41)"
	)
	_test_corner_advice_portuguese(blue, red, pool)


func _test_corner_advice_portuguese(
	blue: RoundJudging.FighterRound, red: RoundJudging.FighterRound, pool: StaminaPool
) -> void:
	## Regression (07/12/2026 audit): the round report stayed in English in pt_BR.
	var prior_locale: String = TranslationServer.get_locale()
	TranslationServer.set_locale("pt_BR")
	var quiet: String = CornerAdviceHud.positive_feedback(_fighter(), _fighter())
	var stats: String = CornerAdviceHud.round_stats_text(blue, pool)
	var tips: String = CornerAdviceHud.improvement_feedback(blue, red, pool)
	TranslationServer.set_locale(prior_locale)
	_expect(quiet.begins_with("Tenha paciência"), "pt_BR patience line: %s" % quiet)
	_expect("RASPAGENS 1" in stats and "QUEDAS 2" in stats, "pt_BR round stats: %s" % stats)
	_expect("R2" in tips and not ("block his" in tips), "pt_BR coaching tips: %s" % tips)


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
	var rest_blue: Vector3 = arena.fighter_a.get_bip_world_position()
	var rest_red: Vector3 = arena.fighter_b.get_bip_world_position()
	var corners: CornerTeam = arena.get_node("Corners") as CornerTeam
	var blue_coach: Vector3 = corners.blue_members[1].rig.global_position
	var red_coach: Vector3 = corners.red_members[1].rig.global_position
	_expect(
		(
			rest_blue.distance_to(rest_red) > 6.0
			and rest_blue.distance_to(blue_coach) < rest_blue.distance_to(red_coach)
			and rest_red.distance_to(red_coach) < rest_red.distance_to(blue_coach)
		),
		(
			"fighters wait in their respective corners during rest (%.2f m apart)"
			% rest_blue.distance_to(rest_red)
		)
	)
	var blue_to_coach: Vector2 = (
		Vector2(blue_coach.x - rest_blue.x, blue_coach.z - rest_blue.z).normalized()
	)
	var red_to_coach: Vector2 = (
		Vector2(red_coach.x - rest_red.x, red_coach.z - rest_red.z).normalized()
	)
	var blue_forward: Vector2 = (
		Vector2(arena.fighter_a.global_basis.z.x, arena.fighter_a.global_basis.z.z).normalized()
	)
	var red_forward: Vector2 = (
		Vector2(arena.fighter_b.global_basis.z.x, arena.fighter_b.global_basis.z.z).normalized()
	)
	_expect(
		blue_forward.dot(blue_to_coach) > 0.95 and red_forward.dot(red_to_coach) > 0.95,
		"fighters face their own corner coaches to receive instructions"
	)
	_expect(
		(
			arena.fighter_a.current_clip() == CornerTeam.STAND_CLIP
			and arena.fighter_b.current_clip() == CornerTeam.STAND_CLIP
		),
		"fighters play calm looping corner idle (JA000_00_A) instead of one-shot guard drop"
	)
	_expect(
		(
			arena.corner_advice_hud != null
			and arena.corner_advice_hud.visible
			and "YOU TOOK THE ROUND" in arena.corner_advice_hud.reading_label.text
			and arena.corner_advice_hud.positive_label.text != ""
			and arena.corner_advice_hud.improve_label.text != ""
		),
		"corner advice HUD displays round reading, strengths and points to improve during rest"
	)
	var sfx: FightSfx = arena.get_node("FightSfx") as FightSfx
	_expect(sfx.last_round_cue == FightSfx.ROUND_END_CUE, "round end horn plays at start of rest")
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
	_expect(not arena.corner_advice_hud.visible, "corner advice HUD hides when round 2 starts")
	_expect(
		(
			arena.fighter_a.get_bip_world_position().distance_to(
				arena.fighter_b.get_bip_world_position()
			)
			< 1.5
		),
		"fighters return from corners to center fighting distance for round 2"
	)
	_expect(
		sfx.last_round_cue == FightSfx.ROUND_START_CUE, "round start bell plays when round 2 starts"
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
	ArenaBoutFlow.finish_submission(arena)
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
	_expect(
		(
			menu.buttons.size() == 4
			and menu.buttons[0].text == "RESUME"
			and menu.buttons[3].text == "QUIT TO MAIN MENU"
		),
		"Resume, Restart, Moves, Quit to Main Menu"
	)
	menu.choose(2)
	_expect(
		menu.moves_page.get_parent().visible and menu.moves_sheet.rows_box.get_child_count() > 0,
		"Moves lists the moves"
	)
	var first_tab: String = menu.moves_sheet.tab_title()
	menu.moves_sheet.switch_tab(1)
	_expect(menu.moves_sheet.sections.size() < 2 or menu.moves_sheet.tab_title() != first_tab, "◀ ▶ switch the Moves category (%s)" % first_tab)
	var moves_header: Control = menu.moves_page.get_child(0) as Control
	for header: Node in [menu.main_page.get_child(0), moves_header]:
		var logo: TextureRect = header.get_node_or_null("OpenMatLogo") as TextureRect
		_expect(logo != null and logo.texture != null and logo.texture.resource_path == "res://assets/presentation/open-mat-pause-logo.png", "Pause and Moves headers use the Open Mat logo")
	var moves_panel: PanelContainer = menu.moves_page.get_child(1) as PanelContainer
	var panel_style: StyleBoxFlat = moves_panel.get_theme_stylebox("panel") as StyleBoxFlat
	_expect(
		(
			is_equal_approx(moves_header.custom_minimum_size.x, PauseMenu.MOVES_WIDTH)
			and is_equal_approx(moves_panel.custom_minimum_size.x, PauseMenu.MOVES_WIDTH)
			and panel_style.skew == Vector2.ZERO
		),
		"Moves header and panel share exact width without vertical skew distortion"
	)
	menu.show_main()
	menu.choose(0)
	_expect(not paused and not menu.visible, "Resume resumes")
	arena.bout_finished = true
	menu.open()
	menu.choose(1)
	_expect(not paused and not arena.bout_finished, "Restart restarts the bout")
	menu.open()
	var title: TitlePresentation = menu.quit_to_main_menu()
	await process_frame
	_expect(
		(
			title != null
			and title.phase == TitlePresentation.Phase.MAIN_MENU
			and title.main_menu_layer.visible
			and not paused
		),
		"Quit to Main Menu unpauses and returns to TitlePresentation in MAIN_MENU"
	)
	if title != null:
		title.queue_free()
	await process_frame
