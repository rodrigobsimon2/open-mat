class_name PracticeCoach
extends PanelContainer
## Learn to Play: guided drills on the arena's normal movement, routes and
## contest. Compact card in the top-right corner (operator 03/12/2026): lesson
## title, one command per line with the drawn DualSense glyphs, live status and
## a lesson list with a check mark on every completed drill.
## D-pad: ◀ ▶ change lesson, ▲ repeats, ▼ opens the list (▲ ▼ move, ✕ start,
## ○ close). Every lesson starts as a cut at the centre of the arena
## (PracticeDrills.stage). What a lesson asks and what completes it live in
## PracticeLessons.TABLE, in this enum's order; the inputs on the card come
## from ControlScheme.
## Example: coach.select(PracticeCoach.SHOT)
enum {
	WALK,
	GRIP,
	SHOT,
	BLOCK,
	EXIT,
	COLLAR_TAKEDOWN,
	THROW,
	BACK,
	PULL,
	GUARD_PASS,
	HALF_PASS,
	MOUNT,
	MOUNT_TO_BACK,
	TURTLE_BACK,
	SWEEP,
	HALF_SWEEP,
	RECOVER,
	MOUNT_ESCAPE,
	TURTLE_ESCAPE,
	BACK_ESCAPE,
	SUBMIT,
	CHOOSE,
	CHAIN,
	FLYING_ARMBAR,
	STANDING_LEG,
	SURVIVE,
	FREE
}
## Choose a submission: what the drill asks for, in order.
const CHOOSE_TARGETS: Array[Dictionary] = [
	{"state": "SUBMIT_ARMBAR_MOUNT", "name": "ARMBAR", "slot": "sub_alt"},
	{"state": "SUBMIT_KATAGATAME_MOUNT", "name": "ARM TRIANGLE", "slot": "sub"},
]
## v2: the lesson list changed on 03/12/2026, so older progress is not read.
const SAVE_KEY: String = "done_v2"
const SAVE_PATH: String = "user://learn_to_play.cfg"
const WIDTH_PX: float = 450.0
const MARGIN_PX: float = 24.0
const ACCENT: Color = Color(0.55, 0.78, 1.0)
const DONE: Color = Color(0.45, 0.90, 0.55)
const WARN: Color = Color(1.0, 0.82, 0.35)

var arena: GrapplingArena
var lesson: int = WALK
var start_position: Vector3
var elapsed: float
var complete: bool
## Completed lessons (index -> true), kept in SAVE_PATH; "" disables saving.
var done: Dictionary = {}
var save_path: String = SAVE_PATH
var list_open: bool = false
var list_cursor: int = 0
var choose_step: int = 0
var _choose_wait: float = -1.0
## Positions the pair went through in this lesson (a lesson's "via").
var visited: Dictionary = {}
var header: Label
var title: Label
var cue: RichTextLabel
var status: RichTextLabel
var footer: RichTextLabel
var list_box: VBoxContainer


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = BroadcastStyle.PANEL
	style.border_color = BroadcastStyle.BLUE
	style.border_width_left = 4
	style.content_margin_left = 16.0
	style.content_margin_right = 16.0
	style.content_margin_top = 10.0
	style.content_margin_bottom = 10.0
	add_theme_stylebox_override("panel", style)
	set_anchors_preset(Control.PRESET_TOP_RIGHT)
	grow_horizontal = Control.GROW_DIRECTION_BEGIN
	custom_minimum_size.x = WIDTH_PX
	offset_right = -MARGIN_PX
	offset_left = -MARGIN_PX - WIDTH_PX
	offset_top = MARGIN_PX
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 6)
	add_child(rows)
	header = _label(15, ACCENT, false)
	rows.add_child(header)
	title = _label(24, Color.WHITE, true)
	rows.add_child(title)
	cue = _rich(18, Color(0.92, 0.93, 0.95))
	rows.add_child(cue)
	list_box = VBoxContainer.new()
	list_box.add_theme_constant_override("separation", 1)
	list_box.visible = false
	rows.add_child(list_box)
	status = _rich(18, WARN)
	rows.add_child(status)
	footer = _rich(16, Color(0.70, 0.73, 0.80))
	rows.add_child(footer)
	_load_done()
	select(WALK)


func _label(font_size: int, color: Color, bold: bool) -> Label:
	var result: Label = BroadcastStyle.label("", font_size, color, bold)
	result.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	result.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	return result


func _rich(font_size: int, color: Color) -> RichTextLabel:
	var result: RichTextLabel = PadGlyphs.rich("", font_size, color, BroadcastStyle.font(false))
	result.fit_content = true
	result.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	result.custom_minimum_size.x = WIDTH_PX - 32.0
	return result


static func title_of(index: int) -> String:
	return LocalText.message(str(PracticeLessons.TABLE[index]["title"]))


## Start any lesson with fresh positions and stamina, e.g. select(lesson).
func select(index: int) -> void:
	lesson = wrapi(index, WALK, FREE + 1)
	var entry: Dictionary = PracticeLessons.TABLE[lesson]
	PracticeDrills.stage(
		arena,
		PracticeLessons.start_state(entry),
		bool(entry.get("bottom", false)),
		float(entry.get("distance", StandingEntry.DEFENDER_IDLE_GAP_M)),
		title_of(lesson)
	)
	if lesson == SURVIVE:
		arena._begin_contest(true)
	if lesson != CHOOSE:
		choose_step = 0
	_choose_wait = -1.0
	visited = {}
	start_position = arena.fighter_a.global_position
	elapsed = 0.0
	complete = false
	_refresh_text()
	_set_status("")


func reached_goal(state: String) -> bool:
	## Table lessons: Blue in a goal position, in the lesson's role.
	if arena.is_transitioning or arena.submission_by_red:
		return false
	return PracticeLessons.reached(PracticeLessons.TABLE[lesson], state, arena.blue_track, visited)


func range_status(slot: String) -> void:
	## Live reading of the range meter for the standing attack `slot`.
	var route: Dictionary = arena.routes_for("NEUTRAL").get(slot, {})
	var measure: StandingRange.Quality = StandingRange.quality(slot, route, arena.stand_dist_m)
	var advice: String = "Go now!"
	match measure:
		StandingRange.Quality.TOO_FAR:
			advice = "Step closer"
		StandingRange.Quality.TOO_CLOSE:
			advice = "Too close: step back"
		StandingRange.Quality.EDGE:
			advice = "In reach, not ideal yet"
	_set_status(
		"Distance %.1f m   %s" % [arena.stand_dist_m, advice],
		DONE if measure == StandingRange.Quality.GOOD else WARN
	)


func _refresh_text() -> void:
	var entry: Dictionary = PracticeLessons.TABLE[lesson]
	header.text = LocalText.message("LEARN TO PLAY   %d / %d   ·   %s") % [
		lesson + 1, PracticeLessons.TABLE.size(), LocalText.message(PracticeLessons.GROUPS[int(entry["group"])])
	]
	title.text = ("✓  " if done.has(lesson) else "") + title_of(lesson)
	var text: String = PracticeLessons.cue(entry)
	if lesson == CHOOSE:
		text += "\n" + LocalText.message("The drill asks for: %s") % LocalText.message(str(CHOOSE_TARGETS[choose_step]["name"]))
	PadGlyphs.set_text(cue, text)
	PadGlyphs.set_text(footer, "◀ ▶  Lesson     ▲  Repeat     ▼  All lessons")


func _set_status(text: String, color: Color = WARN) -> void:
	status.visible = not text.is_empty()
	status.add_theme_color_override("default_color", color)
	PadGlyphs.set_text(status, text)


## Lesson list ------------------------------------------------------------


func open_list() -> void:
	## The drill keeps running behind the list (operator 04/12/2026: "não
	## deveria travar o game"); the D-pad is not used by the fight.
	list_open = true
	list_cursor = lesson
	cue.visible = false
	list_box.visible = true
	_refresh_list()
	PadGlyphs.set_text(footer, "▲▼  Move     ✕  Start     ○  Close")
	_set_status("")


func close_list() -> void:
	list_open = false
	cue.visible = true
	list_box.visible = false
	_refresh_text()


func move_list(step: int) -> void:
	list_cursor = wrapi(list_cursor + step, WALK, FREE + 1)
	_refresh_list()


func _refresh_list() -> void:
	for child: Node in list_box.get_children():
		list_box.remove_child(child)
		child.queue_free()
	for index: int in range(PracticeLessons.TABLE.size()):
		var row: Label = _label(16, Color.WHITE, index == list_cursor)
		row.autowrap_mode = TextServer.AUTOWRAP_OFF
		var mark: String = "✓" if done.has(index) else "·"
		row.text = "%s   %2d   %s" % [mark, index + 1, title_of(index)]
		if index == list_cursor:
			row.add_theme_color_override("font_color", ACCENT)
		elif done.has(index):
			row.add_theme_color_override("font_color", DONE)
		list_box.add_child(row)


func _unhandled_input(event: InputEvent) -> void:
	if not (event is InputEventJoypadButton and event.pressed):
		return
	var button: int = event.button_index
	var handled: bool = true
	if list_open:
		match button:
			JOY_BUTTON_DPAD_UP:
				move_list(-1)
			JOY_BUTTON_DPAD_DOWN:
				move_list(1)
			JOY_BUTTON_A:
				close_list()
				select(list_cursor)
			JOY_BUTTON_B:
				close_list()
			_:
				handled = false
	elif get_tree().paused:
		return
	else:
		match button:
			JOY_BUTTON_DPAD_LEFT:
				select(lesson - 1)
			JOY_BUTTON_DPAD_RIGHT:
				select(lesson + 1)
			JOY_BUTTON_DPAD_UP:
				select(lesson)
			JOY_BUTTON_DPAD_DOWN:
				open_list()
			_:
				handled = false
	if handled:
		get_viewport().set_input_as_handled()


## Progress ---------------------------------------------------------------


func mark_done(index: int) -> void:
	if done.has(index):
		return
	done[index] = true
	if save_path.is_empty():
		return
	var file: ConfigFile = ConfigFile.new()
	file.set_value("learn_to_play", SAVE_KEY, done.keys())
	file.save(save_path)


func _load_done() -> void:
	if save_path.is_empty():
		return
	var file: ConfigFile = ConfigFile.new()
	if file.load(save_path) != OK:
		return
	for index: Variant in file.get_value("learn_to_play", SAVE_KEY, []):
		if int(index) >= WALK and int(index) <= FREE:
			done[int(index)] = true


func _physics_process(delta: float) -> void:
	if list_open or get_tree().paused:
		return  # the list replaces the cue text; the arena itself keeps running
	# The submission card sits below in the same corner: keep only the status.
	var chase: bool = arena.submission_minigame.active
	for part: Control in [header, title, cue, footer]:
		part.visible = not chase
	visible = not chase or status.visible
	if complete or lesson == FREE:
		return
	elapsed += delta
	var state: String = arena.state_machine.current_state
	if not arena.is_transitioning:
		visited[state] = true
	complete = reached_goal(state)
	match lesson:
		WALK:
			complete = (
				state == "NEUTRAL"
				and not arena.is_transitioning
				and arena.fighter_a.global_position.distance_to(start_position) > 0.25
			)
		SHOT:
			complete = arena.bout_stats.count(0, "takedown_far") > 0
			if state == "NEUTRAL" and not arena.is_transitioning:
				range_status("takedown")
		SURVIVE:
			complete = arena.contest != null and arena.contest.outcome == "escape"
		BLOCK:
			complete = arena.bout_stats.count(0, "blocks") > 0
			if not complete:
				_practice_block(state)
		SUBMIT:
			complete = arena.bout_finished and not arena.winner_red
		CHOOSE:
			_practice_choose(delta)
		STANDING_LEG:
			complete = state == "SUBMIT_INSIDE_HEELHOOK"
			if state == "NEUTRAL" and not arena.is_transitioning:
				range_status("sub_alt")
		CHAIN:
			complete = (
				state == "SUBMIT_ARMBAR_GUARD" and arena.pending_from == "SUBMIT_TRIANGLE_GUARD"
			)
	if complete:
		mark_done(lesson)
		_refresh_text()
		_set_status("✓  Complete!     ▶  Next lesson", DONE)
		return
	if arena.bout_finished:
		_set_status(("You tapped." if arena.winner_red else "Bout over.") + "     ▲  Try again")
	elif (
		lesson in [SUBMIT, CHAIN, STANDING_LEG, FLYING_ARMBAR]
		and arena.contest != null
		and arena.contest.outcome == "escape"
	):
		_set_status("Red slipped away.     ▲  Try again")


func _practice_choose(delta: float) -> void:
	## Two rounds: armbar, then arm triangle. A wrong pick explains and resets.
	if _choose_wait >= 0.0:
		_choose_wait -= delta
		if _choose_wait < 0.0:
			select(CHOOSE)
		return
	if not arena.is_transitioning and not arena.state_machine.current_state.begins_with("SUBMIT_"):
		return
	var entered: String = (
		arena.pending_state if arena.is_transitioning else arena.state_machine.current_state
	)
	var target: Dictionary = CHOOSE_TARGETS[choose_step]
	if entered == target["state"]:
		choose_step += 1
		if choose_step >= CHOOSE_TARGETS.size():
			choose_step = 0
			complete = true
			return
		_set_status(LocalText.message("Correct: %s.   Next one coming…") % target["name"], DONE)
	else:
		var keys: String = PracticeLessons.keys_for(PracticeLessons.TABLE[CHOOSE], {"slot": target["slot"]})
		_set_status(LocalText.message("That one is not the %s.   Use %s.") % [target["name"], keys])
	_choose_wait = 1.6


func _practice_block(state: String) -> void:
	if arena.is_transitioning:
		if arena.transition_by_red:
			_set_status("R2   Now!")
		return
	if state != "NEUTRAL":
		if elapsed > 3.5:
			select(lesson)
		else:
			_set_status("Red got through. Watch for the next attempt.")
	elif elapsed >= 2.0:
		_set_status("Get ready…")
		arena.trigger_red_action("takedown")
		elapsed = 0.0
