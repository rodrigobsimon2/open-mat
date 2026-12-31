class_name CareerHub
extends Control
## Career mode shell, UI v2 (operator specs "UI, Design System e Mapeamento de
## Assets v2" and "UX e Fluxo de Telas v2 — FIFA 20/21 Style", 29/11/2026):
## the persistent header (athlete and resource plates, five tabs), the active
## screen, the DualSense prompts in the footer, modals and the fight-day flow.
## Controller, or keyboard and mouse through KeyboardPad (AGENTS.md):
##   D-pad / LS navigate · L1 / R1 tabs · L2 / R2 months (CALENDAR) · ✕ select
##   ○ back to CENTRAL / close · □ ADVANCE WEEK / FIGHT DAY (the second
##   answer inside a modal) · △ MESSAGES (on CENTRAL: skip to the event) ·
##   OPTIONS save & main menu. Nothing holds the week (operator 16/12/2026).
## No cutscenes: the story is told by tiles, the messages and the interviews.
## Example: get_tree().root.add_child(CareerHub.create(CareerSession.current))

const CONTENT_RECT: Rect2 = CareerFifa.CONTENT
## Footer prompt size (glyphs scale with it: PadGlyphs.SCALE).
const FOOTER_PX: int = 19
const BACKGROUND: String = CareerFifa.PHOTO_DIR + "bjj-mat-bg_blurred.jpg"
const ARENA_SCENE_PATH: String = "res://arena/grappling_arena.tscn"
const TITLE_SCENE_PATH: String = "res://arena/title_presentation.tscn"
const TAB_PREV: StringName = &"career_tab_prev"
const TAB_NEXT: StringName = &"career_tab_next"
const MONTH_PREV: StringName = &"career_month_prev"
const MONTH_NEXT: StringName = &"career_month_next"
## L2 / R2 are analog: one pull crossed the 0.5 deadzone several times and
## flew through the months (operator, 30/11/2026: "vai pra 2036 rápido
## demais"). A trigger steps once when pulled past TRIGGER_PRESS and re-arms
## only below TRIGGER_RELEASE, at most one step per MONTH_COOLDOWN_MS.
const TRIGGER_PRESS: float = 0.6
const TRIGGER_RELEASE: float = 0.25
const MONTH_COOLDOWN_MS: int = 220
const PRIMARY: StringName = &"career_primary"
const SECONDARY: StringName = &"career_secondary"
const LOADING_SECONDS: float = 1.8
## Track name docked between the two header plates.
const NOW_PLAYING_WIDTH: float = 330.0
const NOW_PLAYING_ORIGIN: Vector2 = Vector2(
	CareerFifa.LEFT + (CareerFifa.SAFE_WIDTH - NOW_PLAYING_WIDTH) * 0.5, CareerFifa.HEADER_Y + 9.0
)

var session: CareerSession
var header: CareerHeader
var tabs: Array[CareerTab] = []
var active_tab: int = 0
var fight_day: CareerFightDayView
var modals: Array[CareerModal] = []
var footer_label: RichTextLabel
var _trigger_held: Dictionary = {}
var _last_month_ms: int = -100000
var content: Control
var loading: Control = null
## Shows the post-fight summary first (returning from the arena).
var show_summary_on_ready: bool = false
signal store_closed
var venue_store := false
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
		[PRIMARY, JOY_BUTTON_X], [SECONDARY, JOY_BUTTON_Y],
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
	header.session = session
	add_child(header)
	var sections: Array = [CareerStoreTab] if venue_store else [CareerCentralTab, CareerTrainingTab, CareerCalendarTab, CareerOfficeTab, CareerRankingTab, CareerStoreTab]
	for script: GDScript in sections:
		var tab: CareerTab = script.new() as CareerTab
		content.add_child(tab)
		tab.setup(self)
		tabs.append(tab)
	fight_day = CareerFightDayView.new()
	content.add_child(fight_day)
	fight_day.setup(self)
	_build_footer()
	if venue_store:
		switch_tab(0)
		return
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.ensure(get_tree())
	soundtrack.set_muffled(false)  # back from a training room
	soundtrack.dock_card(NOW_PLAYING_ORIGIN, NOW_PLAYING_WIDTH)  # header row, not over the prompts
	soundtrack.play_context(SoundtrackPlayer.CONTEXT_MENU)
	if show_summary_on_ready and session.last_summary != null:
		open_fight_day(true)
	else:
		switch_tab(0)
		announce_injury.call_deferred()


func _exit_tree() -> void:
	if is_inside_tree() and not venue_store:
		SoundtrackPlayer.ensure(get_tree()).undock_card()


func _build_backdrop() -> void:
	## The gym photo, blurred, desaturated, darkened and vignetted offline
	## (spec §4 #1: blur 5 px, saturation 0.75, brightness 0.72): no GPU cost.
	var canvas: ColorRect = ColorRect.new()
	canvas.color = UiTokens.PAPER
	canvas.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(canvas)
	var art: TextureRect = TextureRect.new()
	art.texture = load(BACKGROUND) as Texture2D
	art.modulate = Color(UiTokens.PHOTO_TINT, 0.35)  # a quiet ground under the desk
	art.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	art.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	art.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	art.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(art)


func _build_footer() -> void:
	## Clean transparent prompt bar over the background (spec §2).
	footer_label = CareerFifa.pad_prompt(PackedStringArray(), FOOTER_PX)
	footer_label.position = Vector2(CareerFifa.LEFT, CareerFifa.FOOTER_Y)
	footer_label.size = Vector2(CareerFifa.SAFE_WIDTH * 0.65, 32.0)
	add_child(footer_label)
	if venue_store:
		return
	var right: RichTextLabel = CareerFifa.pad_prompt(PackedStringArray(), FOOTER_PX)
	right.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	right.text = CareerFifa.format_pad_prompts(PackedStringArray(["L1 R1 TABS", "OPTIONS SAVE & EXIT"]), FOOTER_PX)
	right.position = Vector2(CareerFifa.LEFT + CareerFifa.SAFE_WIDTH * 0.6, CareerFifa.FOOTER_Y)
	right.size = Vector2(CareerFifa.SAFE_WIDTH * 0.4, 32.0)
	add_child(right)


static func pad_prompts(action: String, select: String = "✕ SELECT", extra: String = "", triangle: String = "△ MESSAGES") -> String:
	## The footer line with the DualSense glyphs (PadGlyphs), e.g.
	## "✕ SELECT   ○ BACK   □ ADVANCE WEEK   △ INBOX". action: CareerSession.advance_action().
	# Fight week reads "GO TO THE ARENA" (operator 13/12/2026), not FIGHT DAY.
	var shown: String = "GO TO THE ARENA" if action == "FIGHT DAY" else action
	var parts: PackedStringArray = [select, "○ BACK", "□ %s" % shown, triangle]
	if not extra.is_empty():
		parts.append(extra)
	return CareerFifa.format_pad_prompts(parts, FOOTER_PX)


func current_view() -> CareerTab:
	return fight_day if fight_day.visible else tabs[active_tab]


func switch_tab(index: int) -> void:
	var next_tab: int = posmod(index, tabs.size())
	if next_tab != active_tab:
		UiAudio.cue(UiAudio.Cue.SWITCH)
	active_tab = next_tab
	fight_day.visible = false
	for tab_index: int in range(tabs.size()):
		tabs[tab_index].visible = tab_index == active_tab
	tabs[active_tab].entered()
	refresh_all()
	tabs[active_tab].focus_default()


func refresh_all() -> void:
	CareerMedia.prune_invites(session.state)
	if venue_store:
		var store := CareerHeader.TABS.find("STORE")
		header.refresh(session.state, store)
		header.office_badge.hide()
		for i in header.tab_plates.size():
			header.tab_plates[i].visible = i == store
		header.tab_plates[store].position.x = CareerFifa.LEFT
	else:
		header.refresh(session.state, active_tab if not fight_day.visible else -1)
	header.clear_preview()
	current_view().refresh()
	footer_label.text = CareerFifa.format_pad_prompts(["✕ BUY / WEAR", "L2 R2 PAGE", "○ BACK"], FOOTER_PX) if venue_store else current_view().prompts()


func _unhandled_input(event: InputEvent) -> void:
	if loading != null or not visible:
		return
	if not modals.is_empty():
		_modal_input(event)
		return
	var month: int = month_input(event)
	if month != 0 or _is_trigger(event):
		if month != 0:
			current_view().month_step(month)
		get_viewport().set_input_as_handled()
		return
	if venue_store:
		get_viewport().set_input_as_handled()
		if event.is_action_pressed(&"ui_cancel"):
			UiAudio.cue(UiAudio.Cue.BACK)
			store_closed.emit()
		return
	if event.is_action_pressed(PauseMenu.ACTION):
		save_and_quit()
	elif event.is_action_pressed(TAB_PREV) and not fight_day.visible:
		switch_tab(active_tab - 1)
	elif event.is_action_pressed(TAB_NEXT) and not fight_day.visible:
		switch_tab(active_tab + 1)
	elif event.is_action_pressed(PRIMARY):
		# □: ADVANCE WEEK / FIGHT DAY on the tabs, the second answer on fight day.
		if fight_day.visible:
			fight_day.secondary()
		else:
			current_view().primary()
	elif event.is_action_pressed(SECONDARY) and not fight_day.visible:
		current_view().tertiary()  # △: the messages, or the skip on CENTRAL
	elif event.is_action_pressed(&"ui_cancel") and not fight_day.visible and active_tab != 0:
		UiAudio.cue(UiAudio.Cue.BACK)
		switch_tab(0)  # ○: back to CENTRAL
	else:
		return
	get_viewport().set_input_as_handled()


static func _is_trigger(event: InputEvent) -> bool:
	return event is InputEventJoypadMotion and (event as InputEventJoypadMotion).axis in [JOY_AXIS_TRIGGER_LEFT, JOY_AXIS_TRIGGER_RIGHT]


func month_input(event: InputEvent) -> int:
	## -1 / +1 for one L2 / R2 pull (latched, see TRIGGER_PRESS), 0 otherwise.
	## Keyboard or action events (tests) step on each press.
	var step: int = 0
	if _is_trigger(event):
		var motion: InputEventJoypadMotion = event as InputEventJoypadMotion
		var held: bool = bool(_trigger_held.get(motion.axis, false))
		if held and motion.axis_value < TRIGGER_RELEASE:
			_trigger_held[motion.axis] = false
		elif not held and motion.axis_value > TRIGGER_PRESS:
			_trigger_held[motion.axis] = true
			step = -1 if motion.axis == JOY_AXIS_TRIGGER_LEFT else 1
	elif event.is_action_pressed(MONTH_PREV):
		step = -1
	elif event.is_action_pressed(MONTH_NEXT):
		step = 1
	if step == 0:
		return 0
	var now: int = Time.get_ticks_msec()
	if now - _last_month_ms < MONTH_COOLDOWN_MS:
		return 0
	_last_month_ms = now
	return step


func _modal_input(event: InputEvent) -> void:
	var top: CareerModal = modals[modals.size() - 1]
	if event.is_action_pressed(&"ui_cancel") and top.closable:
		UiAudio.cue(UiAudio.Cue.BACK)
		top.close()
	elif event.is_action_pressed(PRIMARY):
		top.secondary()  # □: the second answer
	else:
		return
	get_viewport().set_input_as_handled()


func open_modal(modal: CareerModal) -> CareerModal:
	content.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_DISABLED
	for open: CareerModal in modals:
		open.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_DISABLED
	modals.append(modal)
	add_child(modal)
	SoundtrackPlayer.ensure(get_tree()).set_covered(true)
	modal.focus_default()
	return modal


func close_modal(modal: CareerModal) -> void:
	modals.erase(modal)
	header.clear_preview()
	modal.queue_free()
	if modals.is_empty():
		SoundtrackPlayer.ensure(get_tree()).set_covered(false)
		content.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_INHERITED
		refresh_all()
		current_view().focus_default()
		announce_injury.call_deferred()  # after what the window closing opens next
		return
	var top: CareerModal = modals[modals.size() - 1]
	top.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_INHERITED
	top.focus_default()


func _process(delta: float) -> void:
	if _loading_time >= 0.0:
		_loading_time += delta
		if _loading_time >= LOADING_SECONDS:
			launch_bout()


func advance_or_fight() -> void:
	## □ / ADVANCE tile. In an event week the camp runs first (operator
	## 30/11/2026: "devo ser capaz de realizar o camp, tá indo direto para as
	## lutas"): the sim plays the camp and its CONTINUE opens FIGHT DAY; once the
	## camp ran, □ goes to FIGHT DAY. Free blocks and unanswered messages do not
	## hold the week (operator 16/12/2026).
	if session.fight_ready():
		open_fight_day(false)
		return
	if CampPlay.pending(session.state) >= 0:
		open_modal(CareerCampChoiceModal.create(self))
		return
	run_week()


func run_week() -> void:
	## The camp simulated, with what was played in it (CampPlay) already graded.
	if session.fight_event() != null:
		var snapshot: CareerWeekSim.Snapshot = CareerWeekSim.Snapshot.take(session)
		session.run_camp()
		switch_tab(active_tab)
		open_modal(CareerWeekSim.create(self, snapshot, null, true))
		return
	# The week is applied at once and played back by the sim screen
	# (CareerWeekSim), which opens the month-end report when it closes.
	var before: CareerWeekSim.Snapshot = CareerWeekSim.Snapshot.take(session)
	var report: CareerWeek.MonthReport = session.advance_week()
	switch_tab(active_tab)
	open_modal(CareerWeekSim.create(self, before, report))


func skip_to_event() -> void:
	## △ on CENTRAL: the weeks until the registered event, played back as one.
	if not session.skip_stop_reason().is_empty():
		return
	var before: CareerWeekSim.Snapshot = CareerWeekSim.Snapshot.take(session)
	var skip: CareerSession.Skip = session.skip_to_event()
	switch_tab(active_tab)
	var sim: CareerWeekSim = CareerWeekSim.create(self, before, skip.report)
	sim.skipped = skip
	open_modal(sim)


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
	var report: CareerWeek.MonthReport = null
	if session.last_summary != null and session.last_summary.event_over:
		report = session.finish_event_week()
		session.cup = null
		session.event_id = ""
	session.last_summary = null
	switch_tab(0)
	if report != null:
		open_modal(CareerMonthReport.create(self, report))
	announce_injury()


func announce_injury() -> void:
	## A new injury opens its window as soon as no other is up and no event is going on.
	if modals.is_empty() and session.cup == null and session.state.injured and not bool(session.state.injury.get("seen", false)):
		open_modal(CareerInjuryModal.create(self))


func step_on_the_mat() -> void:
	## Loading screen, then the arena (CareerBoutExit brings the result back).
	## The STEP ON THE MAT button loses focus: kept, it framed the FocusRing over
	## the loading screen and every ✕ restarted the bar (operator, 30/11/2026).
	if loading != null:
		return
	get_viewport().gui_release_focus()
	content.focus_behavior_recursive = Control.FOCUS_BEHAVIOR_DISABLED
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
