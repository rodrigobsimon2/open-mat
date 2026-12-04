class_name PracticeCoach
extends PanelContainer
## Learn to Play: guided drills on the arena's normal movement, routes and
## contest. Compact card in the top-right corner (operator 03/12/2026): lesson
## title, one command per line with the drawn DualSense glyphs, live status and
## a lesson list with a check mark on every completed drill.
## D-pad: ◀ ▶ change lesson, ▲ repeats, ▼ opens the list (▲ ▼ move, ✕ start,
## ○ close). Example: coach.select(PracticeCoach.SHOT)
enum {
	WALK,
	GRIP,
	SHOT,
	PASS,
	EXIT,
	BLOCK,
	SUBMIT,
	SURVIVE,
	CHOOSE,
	PULL,
	STANDING_LEG,
	BACK,
	SWEEP,
	RECOVER,
	POSTURE,
	CHAIN,
	FREE
}
const TITLES: PackedStringArray = [
	"Footwork",
	"First grip",
	"Double leg",
	"Side control to north-south",
	"Break the grip",
	"Sprawl",
	"Finish a submission",
	"Escape a submission",
	"Choose a submission",
	"Pull guard",
	"Standing leg entry",
	"Take the back standing",
	"Sweep from guard",
	"Escape side control",
	"Break the posture",
	"Chain two submissions",
	"Free practice",
]
## One command per line: glyphs first, then what the body does.
const CUES: PackedStringArray = [
	"LS   Step around the mat.\nThe camera sets the direction.",
	"LS   Close the distance to Red.\n□   Take a collar tie: one hand behind the neck.",
	"LS   Step in to 1.8 m or closer.\nL2 + RS ↑   Shoot: drop your level, drive through both legs.\nYou land on top, inside Red's closed guard.",
	"You are on top in side control, chest across Red.\nRS ↑   Walk your hips around Red's head.\nYou settle in north-south: chest on chest, facing the hips.\nLet RS return to center after each flick.",
	"You hold a collar tie.\n○   Push off and break the grip.\nYou are back on your feet, out of reach.",
	"Red shoots every few seconds.\nR2   Squeeze as the shot starts: you sprawl and stay up.",
	"✕   Isolate the arm for the kimura.\nRS   Push fully to chase Red's arc with yours.\nEase off to stay centered on it until Red taps.",
	"Red has a kimura locked.\nRS   Steer your blue arc away from Red's arc.\nA full push runs, a light push adjusts. Stay clear.",
	"Mount offers two finishes:\n✕   Arm triangle\nL1 + △   Armbar",
	"You hold a collar tie.\nL1 + L2 + RS ↑   Sit down and pull closed guard.\nYou finish underneath with your legs locked.",
	"LS   Set the distance to 1.0–1.8 m.\nL1 + △   Imanari roll into the inside heel hook.",
	"You hold a collar tie.\n□   Pummel inside for double underhooks.\nRS ↙ or RS ↘   Circle behind Red.",
	"You are underneath in closed guard.\n□   Off-balance Red and sweep.\nYou come up on top in side control.",
	"Red holds side control on top of you.\nRS ↙ or RS ↘   Shrimp away and recover closed guard.",
	"Red is in your closed guard and will sit up to open it.\nR2   Squeeze as Red starts: you pull the head down\nand the guard stays closed.",
	"You are underneath in closed guard.\n✕   Lock the triangle.\nL1 + □   Once it is locked, switch to the armbar.",
	"Play freely with your partner.\nOPTIONS   Moves lists this position's commands.",
]
## Choose a submission: what the drill asks for, in order.
const CHOOSE_TARGETS: Array[Dictionary] = [
	{"state": "SUBMIT_ARMBAR_MOUNT", "name": "ARMBAR", "keys": "L1 + △"},
	{"state": "SUBMIT_KATAGATAME_MOUNT", "name": "ARM TRIANGLE", "keys": "✕"},
]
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


## Start any lesson with fresh positions and stamina, e.g. select(lesson).
func select(index: int) -> void:
	lesson = wrapi(index, WALK, FREE + 1)
	arena.reset_bout()
	arena.blue_track = "B" if lesson in [SURVIVE, SWEEP, RECOVER, POSTURE, CHAIN] else "A"
	match lesson:
		PASS, SUBMIT, RECOVER:
			arena._enter_idle_state("GROUND_SIDECTRL")
		EXIT, BACK, PULL:
			arena._enter_idle_state("CLINCH_L_SCT")
		CHOOSE:
			arena._enter_idle_state("GROUND_MOUNT")
		SWEEP, POSTURE, CHAIN:
			arena._enter_idle_state("GROUND_OPENGUARDCLINCH")
		SURVIVE:
			arena._enter_idle_state("SUBMIT_KIMURA_SIDE")
			arena._begin_contest(true)
	if lesson != CHOOSE:
		choose_step = 0
	_choose_wait = -1.0
	start_position = arena.fighter_a.global_position
	elapsed = 0.0
	complete = false
	_refresh_text()
	_set_status("")


func _refresh_text() -> void:
	header.text = "LEARN TO PLAY   %d / %d   ·   %d done" % [lesson + 1, TITLES.size(), done.size()]
	title.text = ("✓  " if done.has(lesson) else "") + TITLES[lesson]
	var text: String = CUES[lesson]
	if lesson == CHOOSE:
		var target: Dictionary = CHOOSE_TARGETS[choose_step]
		text += "\nThe drill asks for: %s   (%s)" % [target["name"], target["keys"]]
	PadGlyphs.set_text(cue, text)
	PadGlyphs.set_text(footer, "◀ ▶  Lesson     ▲  Repeat     ▼  All lessons")


func _set_status(text: String, color: Color = WARN) -> void:
	status.visible = not text.is_empty()
	status.add_theme_color_override("default_color", color)
	PadGlyphs.set_text(status, text)


## Lesson list ------------------------------------------------------------


func open_list() -> void:
	list_open = true
	list_cursor = lesson
	get_tree().paused = true
	cue.visible = false
	list_box.visible = true
	_refresh_list()
	PadGlyphs.set_text(footer, "▲▼  Move     ✕  Start     ○  Close")
	_set_status("")


func close_list() -> void:
	list_open = false
	get_tree().paused = false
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
	for index: int in range(TITLES.size()):
		var row: Label = _label(17, Color.WHITE, index == list_cursor)
		row.autowrap_mode = TextServer.AUTOWRAP_OFF
		var mark: String = "✓" if done.has(index) else "·"
		row.text = "%s   %2d   %s" % [mark, index + 1, TITLES[index]]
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
	file.set_value("learn_to_play", "done", done.keys())
	file.save(save_path)


func _load_done() -> void:
	if save_path.is_empty():
		return
	var file: ConfigFile = ConfigFile.new()
	if file.load(save_path) != OK:
		return
	for index: Variant in file.get_value("learn_to_play", "done", []):
		if int(index) >= WALK and int(index) <= FREE:
			done[int(index)] = true


func _physics_process(delta: float) -> void:
	if list_open or get_tree().paused:
		return
	# The submission card sits below in the same corner: keep only the status.
	var chase: bool = arena.submission_minigame.active
	for part: Control in [header, title, cue, footer]:
		part.visible = not chase
	visible = not chase or status.visible
	if complete or lesson == FREE:
		return
	elapsed += delta
	var state: String = arena.state_machine.current_state
	match lesson:
		WALK:
			complete = (
				state == "NEUTRAL"
				and not arena.is_transitioning
				and arena.fighter_a.global_position.distance_to(start_position) > 0.25
			)
		GRIP:
			complete = state == "CLINCH_L_SCT"
		SHOT:
			complete = arena.bout_stats.count(0, "takedown_far") > 0
			if state == "NEUTRAL" and not arena.is_transitioning:
				var near: bool = arena.stand_dist_m <= GrapplingArena.SHOT_RANGE_M
				_set_status(
					(
						"Distance %.1f m   %s"
						% [arena.stand_dist_m, "Shoot now!" if near else "Step closer"]
					),
					DONE if near else WARN
				)
		PASS:
			complete = state == "GROUND_NORTHSOUTHNORMAL"
		EXIT:
			complete = state == "NEUTRAL"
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
		PULL, RECOVER:
			complete = state == "GROUND_OPENGUARDCLINCH" and arena.blue_track == "B"
		STANDING_LEG:
			complete = state == "SUBMIT_INSIDE_HEELHOOK"
			if state == "NEUTRAL" and not arena.is_transitioning:
				var ready: bool = arena.stand_dist_m >= 1.0 and arena.stand_dist_m <= 1.8
				_set_status(
					(
						"Distance %.1f m   %s"
						% [arena.stand_dist_m, "In range!" if ready else "Adjust with LS"]
					),
					DONE if ready else WARN
				)
		BACK:
			complete = state == "CLINCH_BACK" and arena.blue_track == "A"
		SWEEP:
			complete = state == "GROUND_SIDECTRL" and arena.blue_track == "A"
		CHAIN:
			complete = (
				state == "SUBMIT_ARMBAR_GUARD" and arena.pending_from == "SUBMIT_TRIANGLE_GUARD"
			)
		POSTURE:
			complete = state == "GROUND_OPENGUARDCLINCH" and arena.bout_stats.count(0, "blocks") > 0
			if not complete:
				_practice_block(state)
	if complete:
		mark_done(lesson)
		_refresh_text()
		_set_status("✓  Complete!     ▶  Next lesson", DONE)
		return
	if arena.bout_finished:
		_set_status(("You tapped." if arena.winner_red else "Bout over.") + "     ▲  Try again")
	elif (
		lesson in [SUBMIT, CHAIN, STANDING_LEG]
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
		_set_status("Correct: %s.   Next one coming…" % target["name"], DONE)
	else:
		_set_status("That one is not the %s.   Use %s." % [target["name"], target["keys"]])
	_choose_wait = 1.6


func _practice_block(state: String) -> void:
	if arena.is_transitioning:
		if arena.transition_by_red:
			_set_status("R2   Now!")
		return
	var posture: bool = lesson == POSTURE
	if state != ("GROUND_OPENGUARDCLINCH" if posture else "NEUTRAL"):
		if elapsed > 3.5:
			select(lesson)
		else:
			_set_status("Red got through. Watch for the next attempt.")
	elif elapsed >= 2.0:
		_set_status("Get ready…")
		arena.trigger_red_action("minor" if posture else "takedown")
		elapsed = 0.0
