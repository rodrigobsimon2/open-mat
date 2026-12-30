class_name ArenaHud
extends RefCounted
## Scoreboards, stamina bars, range cue and the broadcast round cut of
## GrapplingArena. Split from grappling_arena.gd (05/12/2026).

const ROUND_CUT_HOLD_SEC: float = 0.8
const ROUND_CUT_FADE_SEC: float = 0.6


static func install(arena: GrapplingArena) -> void:
	## Submission, stamina, range, scoreboard and corner advice overlays.
	var layer: Node = arena.get_node("CanvasLayer")
	arena.submission_hud = SubmissionHud.new()
	layer.add_child(arena.submission_hud)
	arena.submission_hud.configure(arena.submission_minigame)
	arena.range_letters = RangeLetters.new()
	layer.add_child(arena.range_letters)
	arena.stamina_hud = StaminaHud.new()
	layer.add_child(arena.stamina_hud)
	arena.stamina_hud.refresh(arena.state_machine.stamina_a, arena.state_machine.stamina_b)
	install_scoreboard(arena)
	if PerformanceBar.wanted(arena):
		arena.performance_bar = PerformanceBar.new()
		layer.add_child(arena.performance_bar)
	arena.corner_advice_hud = CornerAdviceHud.new()
	layer.add_child(arena.corner_advice_hud)


static func install_scoreboard(arena: GrapplingArena) -> void:
	## UFC BJJ broadcast graphic, or the IBJJF points board for points rulesets.
	var layer: Node = arena.get_node("CanvasLayer")
	var rules: BoutRules = arena.event_rules()
	if rules.is_adcc():
		arena.adcc_scoreboard = AdccScoreboardHud.new()
		layer.add_child(arena.adcc_scoreboard)
		arena.adcc_scoreboard.set_fighters(
			arena.red_name, arena.red_country, arena.blue_name, arena.blue_country
		)
		arena.stamina_hud.place(AdccScoreboardHud.red_rect(), AdccScoreboardHud.blue_rect(), true)
		return
	if not rules.uses_points():
		arena.scoreboard = ScoreboardHud.new()
		layer.add_child(arena.scoreboard)
		arena.stamina_hud.place(ScoreboardHud.name_panel_rect(true), ScoreboardHud.name_panel_rect(false), true)
		return
	arena.ibjjf_scoreboard = IbjjfScoreboardHud.new()
	layer.add_child(arena.ibjjf_scoreboard)
	arena.ibjjf_scoreboard.configure(rules.broadcast, rules.event_title, rules.mat_label)
	if rules.is_opens():
		arena.ibjjf_scoreboard.use_opens_columns()
	arena.stamina_hud.place(
		IbjjfScoreboardHud.stamina_rect(false), IbjjfScoreboardHud.stamina_rect(true), true
	)


static func refresh(arena: GrapplingArena) -> void:
	var in_intro: bool = arena.intro != null and arena.intro.active()
	var on_scene: bool = arena.ceremony != null and arena.ceremony.plays_scene()
	var shown: bool = not in_intro and not arena.practice and not on_scene
	var step: float = arena.get_physics_process_delta_time()
	if arena.range_letters != null and arena.stamina_hud != null:
		refresh_range(arena, in_intro)
	if arena.stamina_hud != null:
		arena.stamina_hud.visible = not in_intro and not on_scene
		arena.stamina_hud.refresh(arena.state_machine.stamina_a, arena.state_machine.stamina_b)
	if arena.scoreboard != null:
		arena.scoreboard.visible = shown
		arena.scoreboard.refresh(arena.bout)
	if arena.ibjjf_scoreboard != null:
		arena.ibjjf_scoreboard.visible = shown
		arena.ibjjf_scoreboard.refresh(arena.bout, step)
	if arena.adcc_scoreboard != null:
		arena.adcc_scoreboard.visible = shown
		arena.adcc_scoreboard.refresh(arena.bout, step)
	if arena.performance_bar != null:
		arena.performance_bar.visible = shown
		arena.performance_bar.refresh(arena.bout_stats, arena.bout_finished, arena.bout_finished and not arena.winner_red and arena.finish_method != "draw", arena.finish_method)
	if arena.corner_advice_hud != null and not arena.practice:
		arena.corner_advice_hud.refresh(arena.bout)


static func refresh_range(arena: GrapplingArena, in_intro: bool) -> void:
	## A C T over Blue's stamina bar: only while both stand apart and may attack.
	var standing: bool = (
		arena.state_machine.current_state == "NEUTRAL"
		and not arena.is_transitioning
		and not arena.bout_finished
		and not arena.interval
		and not in_intro
	)
	arena.range_letters.refresh(standing, arena.stamina_hud.blue_bar.get_global_rect(), arena._fighter_distance_m(), arena.routes_for("NEUTRAL") if standing else {})


static func round_cut(arena: GrapplingArena, caption: String) -> void:
	## Broadcast cut between rounds: the fighters change places (centre <-> corners)
	## behind black, then the picture fades back in under the round caption.
	if arena.round_cut == null:
		arena.round_cut = _build_round_cut()
		arena.add_child(arena.round_cut)
	var black_rect: ColorRect = arena.round_cut.get_node("Black")
	var caption_label: Label = arena.round_cut.get_node("Caption")
	caption_label.text = caption
	black_rect.modulate.a = 1.0
	caption_label.modulate.a = 1.0
	if arena.round_cut_tween != null:
		arena.round_cut_tween.kill()
	arena.round_cut_tween = arena.create_tween()
	arena.round_cut_tween.tween_interval(ROUND_CUT_HOLD_SEC)
	arena.round_cut_tween.tween_property(black_rect, "modulate:a", 0.0, ROUND_CUT_FADE_SEC)
	arena.round_cut_tween.tween_property(caption_label, "modulate:a", 0.0, ROUND_CUT_FADE_SEC)


static func _build_round_cut() -> CanvasLayer:
	var layer: CanvasLayer = CanvasLayer.new()
	layer.layer = 40
	layer.name = "RoundCut"
	var black: ColorRect = ColorRect.new()
	black.name = "Black"
	black.color = Color.BLACK
	black.mouse_filter = Control.MOUSE_FILTER_IGNORE
	black.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	layer.add_child(black)
	var label: Label = BroadcastStyle.label("", 64, Color.WHITE, true)
	label.name = "Caption"
	label.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	layer.add_child(label)
	return layer
