class_name PracticeCoach
extends PanelContainer
## Learn to Play: guided drills on the arena's normal movement, routes and
## contest. Compact card in the top-right corner (operator 03/12/2026); since
## 05/12/2026 the card shows a category tag and progress, each command as an
## input chip beside what the body does (HudRows), and ▼ opens PracticeMenu,
## the lessons grouped by category.
## D-pad: ◀ ▶ change lesson, ▲ repeats, ▼ opens the browser (◀ ▶ category,
## ▲ ▼ lesson, ✕ start, ○ close). Every lesson starts as a cut at the centre of the arena
## (PracticeDrills.stage). What a lesson asks and what completes it live in
## PracticeLessons.TABLE, in this enum's order; the inputs on the card come
## from ControlScheme. In an arena of the gi it teaches the gi course (GiLessons,
## operator 27/12/2026), whose lessons say in the table all that completes them:
## the enum and the rules of their own below belong to the no-gi course.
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
	FREE,
	GUARD_BLOCK,
	REVERSE,
	STAND_UP,
	LEG_LOCKS,
	FRONT_HEADLOCK,
	RANGE,
}
## Choose a submission: what the drill asks for, in order.
const CHOOSE_TARGETS: Array[Dictionary] = [
	{"state": "SUBMIT_ARMBAR_MOUNT", "name": "ARMBAR", "slot": "sub_alt"},
	{"state": "SUBMIT_KATAGATAME_MOUNT", "name": "ARM TRIANGLE", "slot": "sub"},
]
## v2: the lesson list changed on 03/12/2026, so older progress is not read.
const SAVE_KEY: String = "done_v2"
const GI_SAVE_KEY: String = "done_gi"
const SAVE_PATH: String = "user://learn_to_play.cfg"
## A command of another position of the lesson, on the card.
const DIM_ALPHA: float = 0.35
const WIDTH_PX: float = 484.0
const INNER_PX: float = WIDTH_PX - 32.0
const MARGIN_PX: float = 24.0
## Free practice after a tap: the longest one with the letting go has 4.1 s (GI_90_WIN_1), then they
## stand up again. Nothing asked
## for the next roll and the mat stayed frozen (operator 27/12/2026: "A finalização trava/buga o game").
const TAP_REST_SEC: float = 5.0
const ACCENT: Color = Color(0.55, 0.78, 1.0)
const DONE: Color = Color(0.45, 0.90, 0.55)
const WARN: Color = Color(1.0, 0.82, 0.35)

var arena: GrapplingArena
var in_gi: bool = false
var course: Array[Dictionary] = PracticeLessons.TABLE
var lesson: int = WALK
var start_position: Vector3
var elapsed: float
var complete: bool
## Completed lessons (index -> true), kept in SAVE_PATH; "" disables saving.
var done: Dictionary = {}
var save_path: String = SAVE_PATH
var list_open: bool = false
var choose_step: int = 0
var _choose_wait: float = -1.0
## Positions the pair went through in this lesson (a lesson's "via").
var visited: Dictionary = {}
var header: HBoxContainer
var title: Label
var cue: VBoxContainer
var status: RichTextLabel
var footer: HBoxContainer
var list_box: PracticeMenu


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_theme_stylebox_override("panel", _card_style())
	set_anchors_preset(Control.PRESET_TOP_RIGHT)
	grow_horizontal = Control.GROW_DIRECTION_BEGIN
	custom_minimum_size.x = WIDTH_PX
	offset_right = -MARGIN_PX
	offset_left = -MARGIN_PX - WIDTH_PX
	offset_top = MARGIN_PX
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 8)
	add_child(rows)
	header = HBoxContainer.new()
	header.add_theme_constant_override("separation", 8)
	rows.add_child(header)
	title = HudRows.text("", 26, Color.WHITE, true)
	rows.add_child(title)
	cue = VBoxContainer.new()
	cue.add_theme_constant_override("separation", 6)
	rows.add_child(cue)
	list_box = PracticeMenu.new()
	list_box.visible = false
	rows.add_child(list_box)
	status = _rich(18, WARN)
	rows.add_child(status)
	footer = HBoxContainer.new()
	rows.add_child(footer)
	in_gi = BoutRules.is_gi(arena.ruleset)
	course = PracticeLessons.course(in_gi)
	list_box.lessons = course
	done = saved_progress(in_gi, save_path)
	select(WALK)


static func _card_style() -> StyleBoxFlat:
	var style: StyleBoxFlat = HudRows.box(BroadcastStyle.PANEL, 8, 16.0, 12.0)
	style.border_color = BroadcastStyle.BLUE
	style.border_width_left = 4
	return style


func _rich(font_size: int, color: Color) -> RichTextLabel:
	var result: RichTextLabel = PadGlyphs.rich("", font_size, color, BroadcastStyle.font(false))
	result.fit_content = true
	result.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	result.custom_minimum_size.x = INNER_PX
	return result


static func title_of(index: int, lessons: Array[Dictionary] = PracticeLessons.TABLE) -> String:
	return LocalText.message(str(lessons[index]["title"]))


func is_free() -> bool:
	return course[lesson].get("free", _on(FREE))


func _on(own_rule: int) -> bool:
	## Whether the lesson of the no-gi course `own_rule` is running.
	return not in_gi and lesson == own_rule


## Start any lesson with fresh positions and stamina, e.g. select(lesson).
func select(index: int) -> void:
	lesson = wrapi(index, 0, course.size())
	var entry: Dictionary = course[lesson]
	arena.ground.enabled = is_free()  # a lesson shows the one clip it talks about
	arena.ground.taught = PracticeLessons.shown_clips(entry, arena.ruleset)
	PracticeDrills.stage(
		arena,
		PracticeLessons.start_state(entry),
		bool(entry.get("bottom", false)),
		float(entry.get("distance", StandingEntry.DEFENDER_IDLE_GAP_M)),
		title_of(lesson, course)
	)
	if _on(SURVIVE):
		arena._begin_contest(true)
	if not _on(CHOOSE):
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
	return PracticeLessons.reached(course[lesson], state, arena.blue_track, visited)


func range_status(slot: String) -> void:
	## Live reading of the range meter for the standing attack `slot`.
	var route: Dictionary = arena.routes_for("NEUTRAL").get(slot, {})
	var measure: StandingRange.Quality = StandingRange.quality(slot, route, arena.stand_dist_m)
	var advice: String = LocalText.message("Go now!")
	match measure:
		StandingRange.Quality.TOO_FAR:
			advice = LocalText.message("Step closer")
		StandingRange.Quality.TOO_CLOSE:
			advice = LocalText.message("Too close: step back")
		StandingRange.Quality.EDGE:
			advice = LocalText.message("In reach, not ideal yet")
	_set_status(
		LocalText.message("Distance %.1f m   %s") % [arena.stand_dist_m, advice],
		DONE if measure == StandingRange.Quality.GOOD else WARN
	)


func _refresh_text() -> void:
	var entry: Dictionary = course[lesson]
	_refresh_header(entry)
	title.text = ("✓  " if done.has(lesson) else "") + title_of(lesson, course)
	HudRows.clear(cue)
	if entry.has("intro"):
		cue.add_child(HudRows.text(str(entry["intro"]), 17, HudRows.MUTED))
	var shown_or: bool = false
	for row: Dictionary in PracticeLessons.rows(entry, arena.ruleset if in_gi else ""):
		if row["alt"] and not shown_or:
			cue.add_child(HudRows.caption("or"))
			shown_or = true
		var line: Control = HudRows.command(str(row["keys"]), str(row["do"]), INNER_PX)
		line.set_meta(&"at", row["at"])
		cue.add_child(line)
	light_rows(cue, entry, arena.state_machine.current_state if arena != null and arena.state_machine != null else "")
	if _on(CHOOSE):
		var target: String = LocalText.message(str(CHOOSE_TARGETS[choose_step]["name"]))
		cue.add_child(HudRows.text(LocalText.message("The drill asks for: %s") % target, 17, ACCENT, true))
	if entry.has("outro"):
		cue.add_child(HudRows.text(str(entry["outro"]), 17, HudRows.MUTED))
	_set_footer([["◀ ▶", "Lesson"], ["▲", "Repeat"], ["▼", "All lessons"]])


static func light_rows(rows: Control, entry: Dictionary, state: String) -> void:
	## In a lesson of several positions only the commands of the one he is in stay lit
	## (operator 17/12/2026: the card offered the turtle drag in double underhooks).
	var places: Dictionary = {}
	for step: Dictionary in entry["steps"]:
		places[str(step.get("at", PracticeLessons.start_state(entry)))] = true
	for line: Node in rows.get_children():
		if line.has_meta(&"at"):
			var on: bool = places.size() < 2 or not places.has(state) or str(line.get_meta(&"at")) == state
			(line as CanvasItem).modulate.a = 1.0 if on else DIM_ALPHA


func _refresh_header(entry: Dictionary) -> void:
	## Category tag, then this lesson's place in it and the overall progress.
	HudRows.clear(header)
	var group: int = int(entry["group"])
	header.add_child(HudRows.tab(PracticeLessons.GROUPS[group], false, 14))
	var lessons: Array[int] = PracticeLessons.in_group(group, course)
	var place: Label = HudRows.text("%d / %d" % [lessons.find(lesson) + 1, lessons.size()], 15, HudRows.MUTED, true)
	header.add_child(place)
	var total: Label = HudRows.text(LocalText.message("%d of %d done") % [done.size(), course.size()], 15, HudRows.DONE)
	total.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	header.add_child(total)


func _set_footer(pairs: Array) -> void:
	HudRows.clear(footer)
	footer.add_child(HudRows.hints(pairs))


func _set_status(text: String, color: Color = WARN) -> void:
	status.visible = not text.is_empty()
	status.add_theme_color_override("default_color", color)
	PadGlyphs.set_text(status, text)


## Lesson list ------------------------------------------------------------


func open_list() -> void:
	## The drill keeps running behind the list (operator 04/12/2026: "não
	## deveria travar o game"); the D-pad is not used by the fight.
	list_open = true
	for part: Control in [header, cue, title]:
		part.visible = false
	list_box.visible = true
	list_box.open(lesson, done)
	_set_footer([["◀ ▶", "Category"], ["▲▼", "Lesson"], ["✕", "Start"], ["○", "Close"]])
	_set_status("")


func close_list() -> void:
	list_open = false
	for part: Control in [header, cue, title]:
		part.visible = true
	list_box.visible = false
	_refresh_text()


func move_list(step: int) -> void:
	list_box.move(step)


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
			JOY_BUTTON_DPAD_LEFT:
				list_box.switch_group(-1)
			JOY_BUTTON_DPAD_RIGHT:
				list_box.switch_group(1)
			JOY_BUTTON_A:
				var picked: int = list_box.chosen()
				close_list()
				select(picked)
			JOY_BUTTON_B:
				close_list()
			_:
				handled = false
	elif get_tree().paused:
		return
	else:
		match button:
			JOY_BUTTON_DPAD_LEFT:
				select(neighbour(-1))
			JOY_BUTTON_DPAD_RIGHT:
				select(neighbour(1))
			JOY_BUTTON_DPAD_UP:
				select(lesson)
			JOY_BUTTON_DPAD_DOWN:
				open_list()
			_:
				handled = false
	if handled:
		get_viewport().set_input_as_handled()


func neighbour(step: int) -> int:
	## Previous / next lesson in the browser's order (category by category).
	var order: Array[int] = PracticeLessons.order(course)
	return order[wrapi(order.find(lesson) + step, 0, order.size())]


## Progress ---------------------------------------------------------------


func mark_done(index: int) -> void:
	if done.has(index):
		return
	done[index] = true
	if save_path.is_empty():
		return
	var file: ConfigFile = ConfigFile.new()
	file.load(save_path)  # the other course's progress stays
	file.set_value("learn_to_play", GI_SAVE_KEY if in_gi else SAVE_KEY, done.keys())
	file.save(save_path)


static func saved_progress(of_gi: bool, path: String = SAVE_PATH) -> Dictionary:
	## Completed lessons of a course, {index: true}. saved_progress(true).size() -> 4
	var out: Dictionary = {}
	var file: ConfigFile = ConfigFile.new()
	if path.is_empty() or file.load(path) != OK:
		return out
	for index: Variant in file.get_value("learn_to_play", GI_SAVE_KEY if of_gi else SAVE_KEY, []):
		if int(index) >= 0 and int(index) < PracticeLessons.course(of_gi).size():
			out[int(index)] = true
	return out


func _physics_process(delta: float) -> void:
	if list_open or get_tree().paused:
		return  # the list replaces the cue text; the arena itself keeps running
	# The submission card sits below in the same corner: keep only the status.
	var chase: bool = arena.submission_minigame.active
	for part: Control in [header, title, cue, footer]:
		part.visible = not chase
	visible = not chase or status.visible
	if is_free():
		_roll_again(delta)
	if complete or is_free():
		return
	elapsed += delta
	var entry: Dictionary = course[lesson]
	var state: String = arena.state_machine.current_state
	if not arena.is_transitioning:
		visited[state] = true
		light_rows(cue, entry, state)
	complete = reached_goal(state)
	if not in_gi:
		_own_rule(state, delta)
	if entry.get("tap", false):
		complete = arena.bout_finished and not arena.winner_red
	if entry.has("defense"):
		complete = arena.bout_stats.count(0, "blocks") > 0 or (entry["defense"] == "survive" and _slipped_away())
	if not complete and entry.has("red_slot"):
		_practice_defense(state, entry)
	if complete:
		mark_done(lesson)
		_refresh_text()
		_set_status("✓  Complete!     ▶  Next lesson", DONE)
		return
	if arena.bout_finished:
		_set_status(("You tapped." if arena.winner_red else "Bout over.") + "     ▲  Try again")
	elif _slipped_away() and (entry.get("tap", false) or (not in_gi and lesson in [SUBMIT, CHAIN, STANDING_LEG, FLYING_ARMBAR])):
		_set_status("Red slipped away.     ▲  Try again")


func _roll_again(delta: float) -> void:
	elapsed = elapsed + delta if arena.bout_finished else 0.0
	if elapsed >= TAP_REST_SEC:
		select(lesson)


func _slipped_away() -> bool:
	return arena.contest != null and arena.contest.outcome == "escape"


func _own_rule(state: String, delta: float) -> void:
	## No-gi lessons that end some other way than in a position of the table.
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
		RANGE:
			# Any of the three entries landed: the letters were read.
			complete = state != "NEUTRAL" and not arena.is_transitioning
		SURVIVE:
			complete = _slipped_away()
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


func _practice_defense(state: String, entry: Dictionary) -> void:
	## Red attacks from the lesson's start every two seconds; R2 drills.
	if state.begins_with("SUBMIT_"):
		return  # Red's hold is on: the chase decides
	if arena.is_transitioning:
		if arena.transition_by_red:
			_set_status(str(entry["steps"][0]["keys"]) + "   " + LocalText.message("Now!"))
		return
	if state != PracticeLessons.start_state(entry) or arena.blue_track != ("B" if entry.get("bottom", false) else "A"):
		if elapsed > 3.5:
			select(lesson)
		else:
			_set_status("Red got through. Watch for the next attempt.")
	elif elapsed >= 2.0:
		_set_status("Get ready…")
		arena.trigger_red_action(str(entry["red_slot"]))
		elapsed = 0.0
