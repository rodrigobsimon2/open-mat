class_name CareerHub
extends Control
## Career mode shell (operator specs "UX e fluxo de telas" and "composicao de
## telas e UI", 29/11/2026): persistent header (tabs + resources), the active
## screen, contextual DualSense prompts in the footer, modals and the
## fight-day flow. Controller only (AGENTS.md):
##   D-pad / LS navigate · L1 / R1 tabs · L2 / R2 months · ✕ confirm · ○ back
##   △ ADVANCE WEEK / FIGHT DAY · □ context action · OPTIONS save & main menu.
## No cutscenes: the story is told by screens, invites and headlines.
## Example: get_tree().root.add_child(CareerHub.create(CareerSession.current))

const CONTENT_RECT: Rect2 = Rect2(48.0, 156.0, 1824.0, 846.0)
const ARENA_SCENE_PATH: String = "res://arena/grappling_arena.tscn"
const TITLE_SCENE_PATH: String = "res://arena/title_presentation.tscn"
const TAB_PREV: StringName = &"career_tab_prev"
const TAB_NEXT: StringName = &"career_tab_next"
const MONTH_PREV: StringName = &"career_month_prev"
const MONTH_NEXT: StringName = &"career_month_next"
const PRIMARY: StringName = &"career_primary"
const SECONDARY: StringName = &"career_secondary"
const LOADING_SECONDS: float = 1.8
## Track name docked at the right end of the resources row (CareerHeader).
const NOW_PLAYING_WIDTH: float = 330.0
const NOW_PLAYING_ORIGIN: Vector2 = Vector2(
	CareerStyle.WIDTH - CareerStyle.MARGIN_X - NOW_PLAYING_WIDTH - 4.0, CareerHeader.ROW2_Y + 4.0
)

var session: CareerSession
var header: CareerHeader
var tabs: Array[CareerTab] = []
var active_tab: int = 0
var fight_day: CareerFightDayView
var modals: Array[CareerModal] = []
var footer_label: Label
var toast_label: Label
var content: Control
var loading: Control = null
## Shows the post-fight summary first (returning from the arena).
var show_summary_on_ready: bool = false
var _toast_time: float = 0.0
var _loading_time: float = -1.0


static func create(career: CareerSession, after_bout: bool = false) -> CareerHub:
	var hub: CareerHub = CareerHub.new()
	hub.name = "CareerHub"
	hub.session = career
	hub.show_summary_on_ready = after_bout
	return hub


static func ensure_pad_actions() -> void:
	## Pad-only bindings (no keyboard, AGENTS.md).
	PauseMenu.ensure_pad_buttons()
	var buttons: Array = [
		[TAB_PREV, JOY_BUTTON_LEFT_SHOULDER], [TAB_NEXT, JOY_BUTTON_RIGHT_SHOULDER],
		[PRIMARY, JOY_BUTTON_Y], [SECONDARY, JOY_BUTTON_X],
	]
	for pair: Array in buttons:
		_ensure_action(pair[0])
		var pad: InputEventJoypadButton = InputEventJoypadButton.new()
		pad.button_index = pair[1]
		pad.device = -1
		_add_once(pair[0], pad)
	for pair: Array in [[MONTH_PREV, JOY_AXIS_TRIGGER_LEFT], [MONTH_NEXT, JOY_AXIS_TRIGGER_RIGHT]]:
		_ensure_action(pair[0])
		var trigger: InputEventJoypadMotion = InputEventJoypadMotion.new()
		trigger.axis = pair[1]
		trigger.axis_value = 1.0
		trigger.device = -1
		_add_once(pair[0], trigger)


static func _ensure_action(action: StringName) -> void:
	if not InputMap.has_action(action):
		InputMap.add_action(action, 0.5)


static func _add_once(action: StringName, event: InputEvent) -> void:
	for existing: InputEvent in InputMap.action_get_events(action):
		if existing.is_match(event):
			return
	InputMap.action_add_event(action, event)


func _ready() -> void:
	ensure_pad_actions()
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	_build_backdrop()
	content = Control.new()
	content.name = "Content"
	content.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	content.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(content)
	header = CareerHeader.new()
	add_child(header)
	for script: GDScript in [CareerHubTab, CareerCalendarTab, CareerGymTab, CareerBusinessTab, CareerFeedTab]:
		var tab: CareerTab = script.new() as CareerTab
		content.add_child(tab)
		tab.setup(self)
		tabs.append(tab)
	fight_day = CareerFightDayView.new()
	content.add_child(fight_day)
	fight_day.setup(self)
	_build_footer()
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.ensure(get_tree())
	soundtrack.dock_card(NOW_PLAYING_ORIGIN, NOW_PLAYING_WIDTH)  # header row, not over the prompts
	soundtrack.play_context(SoundtrackPlayer.CONTEXT_MENU)
	if show_summary_on_ready and session.last_summary != null:
		open_fight_day(true)
	else:
		switch_tab(0)


func _exit_tree() -> void:
	if is_inside_tree():
		SoundtrackPlayer.ensure(get_tree()).undock_card()


func _build_backdrop() -> void:
	var canvas: ColorRect = ColorRect.new()
	canvas.color = CareerStyle.CANVAS
	canvas.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(canvas)
	var art: TextureRect = TextureRect.new()
	art.texture = load(TitlePresentation.COVER_SCREEN_PATH) as Texture2D
	art.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	art.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	art.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	art.modulate = Color(0.2, 0.22, 0.28, 0.35)  # dark blur-like wash over the art
	add_child(art)


func _build_footer() -> void:
	var strip: ColorRect = ColorRect.new()
	strip.color = Color(0.055, 0.067, 0.086, 0.95)
	strip.position = Vector2(CareerStyle.MARGIN_X, CareerStyle.HEIGHT - CareerStyle.MARGIN_Y - 42.0)
	strip.size = Vector2(CareerStyle.WIDTH - CareerStyle.MARGIN_X * 2.0, 42.0)
	add_child(strip)
	footer_label = CareerStyle.label("", 18, CareerStyle.MUTED, true)
	footer_label.position = Vector2(20.0, 0.0)
	footer_label.size = Vector2(strip.size.x - 40.0, 42.0)
	strip.add_child(footer_label)
	var right: Label = CareerStyle.label("[L1 / R1] SWITCH TAB    OPTIONS  SAVE & MENU", 18, CareerStyle.MUTED, true)
	right.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	right.position = Vector2(strip.size.x - 620.0, 0.0)
	right.size = Vector2(600.0, 42.0)
	strip.add_child(right)
	toast_label = BroadcastStyle.label("", 24, Color.WHITE, true)
	toast_label.position = Vector2(0.0, CareerStyle.HEIGHT - 140.0)
	toast_label.size = Vector2(CareerStyle.WIDTH, 40.0)
	toast_label.add_theme_color_override("font_outline_color", Color.BLACK)
	toast_label.add_theme_constant_override("outline_size", 6)
	add_child(toast_label)


func current_view() -> CareerTab:
	return fight_day if fight_day.visible else tabs[active_tab]


func switch_tab(index: int) -> void:
	active_tab = posmod(index, tabs.size())
	fight_day.visible = false
	for tab_index: int in range(tabs.size()):
		tabs[tab_index].visible = tab_index == active_tab
	if active_tab == 4:
		session.state.unread_feed = 0
	refresh_all()
	tabs[active_tab].focus_default()


func refresh_all() -> void:
	header.refresh(session.state, active_tab if not fight_day.visible else -1)
	header.clear_preview()
	current_view().refresh()
	footer_label.text = current_view().prompts()


func _unhandled_input(event: InputEvent) -> void:
	if loading != null:
		return
	if not modals.is_empty():
		_modal_input(event)
		return
	if event.is_action_pressed(PauseMenu.ACTION):
		save_and_quit()
	elif event.is_action_pressed(TAB_PREV) and not fight_day.visible:
		switch_tab(active_tab - 1)
	elif event.is_action_pressed(TAB_NEXT) and not fight_day.visible:
		switch_tab(active_tab + 1)
	elif event.is_action_pressed(PRIMARY):
		current_view().primary()
	elif event.is_action_pressed(SECONDARY):
		current_view().secondary()
	elif event.is_action_pressed(MONTH_PREV):
		current_view().month_step(-1)
	elif event.is_action_pressed(MONTH_NEXT):
		current_view().month_step(1)
	else:
		return
	get_viewport().set_input_as_handled()


func _modal_input(event: InputEvent) -> void:
	var top: CareerModal = modals[modals.size() - 1]
	if event.is_action_pressed(&"ui_cancel") and top.closable:
		top.close()
	elif event.is_action_pressed(SECONDARY):
		top.secondary()
	else:
		return
	get_viewport().set_input_as_handled()


func open_modal(modal: CareerModal) -> CareerModal:
	content.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_DISABLED
	for open: CareerModal in modals:
		open.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_DISABLED
	modals.append(modal)
	add_child(modal)
	move_child(toast_label, -1)
	modal.focus_default()
	return modal


func close_modal(modal: CareerModal) -> void:
	modals.erase(modal)
	header.clear_preview()
	modal.queue_free()
	if modals.is_empty():
		content.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_INHERITED
		refresh_all()
		current_view().focus_default()
		return
	var top: CareerModal = modals[modals.size() - 1]
	top.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_INHERITED
	top.focus_default()


func toast(text: String) -> void:
	toast_label.text = text
	_toast_time = 2.4


func _process(delta: float) -> void:
	if _toast_time > 0.0:
		_toast_time -= delta
		toast_label.modulate.a = clampf(_toast_time / 0.4, 0.0, 1.0)
	if _loading_time >= 0.0:
		_loading_time += delta
		if _loading_time >= LOADING_SECONDS:
			launch_bout()


func advance_or_fight() -> void:
	## △: FIGHT DAY in an event week, else run the three blocks and move on.
	if session.fight_event() != null:
		open_fight_day(false)
		return
	var report: CareerWeek.MonthReport = session.advance_week()
	switch_tab(active_tab)
	toast("WEEK ADVANCED · %s" % session.state.date_text())
	if report != null:
		open_modal(CareerMonthReport.create(self, report))


func open_fight_day(summary: bool) -> void:
	if not summary:
		session.begin_fight_day()
	for tab: CareerTab in tabs:
		tab.visible = false
	fight_day.visible = true
	fight_day.show_summary = summary
	refresh_all()
	fight_day.focus_default()


func close_fight_day() -> void:
	session.last_summary = null
	if session.fight_event() == null:
		session.cup = null
	switch_tab(0)


func step_on_the_mat() -> void:
	## Loading screen, then the arena (CareerBoutExit brings the result back).
	loading = CareerLoading.create(session)
	add_child(loading)
	_loading_time = 0.0
	SoundtrackPlayer.ensure(get_tree()).play_context(SoundtrackPlayer.CONTEXT_LOADING)


func launch_bout() -> GrapplingArena:
	_loading_time = -1.0
	var arena: GrapplingArena = (load(ARENA_SCENE_PATH) as PackedScene).instantiate() as GrapplingArena
	session.setup_arena(arena)
	arena.play_pre_fight_intro = true
	CareerBoutExit.install(arena, session)
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.find(get_tree())
	if soundtrack != null:
		soundtrack.fade_out()
	get_tree().root.add_child(arena)
	get_tree().current_scene = arena
	queue_free()
	return arena


func save_and_quit() -> TitlePresentation:
	session.save()
	var title: TitlePresentation = (load(TITLE_SCENE_PATH) as PackedScene).instantiate() as TitlePresentation
	title.skip_to_main_menu = true
	get_tree().root.add_child(title)
	get_tree().current_scene = title
	queue_free()
	return title
