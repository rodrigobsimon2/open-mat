class_name PracticeCard
extends PanelContainer
## The Learn to Play card in the top-right corner: the concept and how far he is, what the move is,
## the little pad playing the gesture (PadDemo) over its words, what the body does, and the three
## repetitions; in the complete course, every command of the position with the done ones ticked.
## ▼ turns it into the lesson browser (PracticeMenu).
## Example: card.show_lesson(entry, rows, 1); card.say("Too far: step closer")

const WIDTH_PX: float = 484.0
const INNER_PX: float = WIDTH_PX - 32.0
const MARGIN_PX: float = 24.0
const PAD_PX: Vector2 = Vector2(INNER_PX, 214.0)
## A command of another position of the lesson.
const DIM_ALPHA: float = 0.35
## A command of a position already done.
const DONE_ALPHA: float = 0.5
const LIST_FONT_PX: int = 16
const TICK_PX: float = 18.0
const CHASE_GAP_PX: float = 12.0
const ACCENT: Color = Color(0.55, 0.78, 1.0)
const DONE: Color = Color(0.45, 0.90, 0.55)
const WARN: Color = Color(1.0, 0.82, 0.35)

var header: HBoxContainer
var title: Label
var idea: Label
var pad: PadDemo
var words: RichTextLabel
var cue: VBoxContainer
var pips: TrainingPips
var reps_line: HBoxContainer
var reps_label: Label
var status: RichTextLabel
var footer: HBoxContainer
var menu: PracticeMenu
var _lesson_parts: Array[Control] = []
var _said: String = ""
var _chasing: bool = false
var _in_list: bool = false


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_theme_stylebox_override("panel", style())
	set_anchors_preset(Control.PRESET_TOP_RIGHT)
	grow_horizontal = Control.GROW_DIRECTION_BEGIN
	custom_minimum_size.x = WIDTH_PX
	offset_right = -MARGIN_PX
	offset_left = -MARGIN_PX - WIDTH_PX
	offset_top = MARGIN_PX
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 8)
	add_child(rows)
	_build(rows)


static func covered_share() -> float:
	## How much of the picture's width the card and its margins take (GrapplingCamera.covered_right).
	return (
		(WIDTH_PX + MARGIN_PX * 2.0)
		/ float(ProjectSettings.get_setting("display/window/size/viewport_width"))
	)


static func style() -> StyleBoxFlat:
	var box: StyleBoxFlat = HudRows.box(BroadcastStyle.PANEL, 8, 16.0, 12.0)
	box.border_color = BroadcastStyle.BLUE
	box.border_width_left = 4
	return box


func _build(rows: VBoxContainer) -> void:
	header = HBoxContainer.new()
	header.add_theme_constant_override("separation", 8)
	title = HudRows.text("", 28, Color.WHITE, true)
	idea = HudRows.text("", 18, HudRows.TEXT)
	pad = PadDemo.new()
	pad.custom_minimum_size = PAD_PX
	words = _rich(20, Color.WHITE)
	words.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	cue = VBoxContainer.new()
	cue.add_theme_constant_override("separation", 6)
	reps_line = _build_reps()
	_lesson_parts = [header, title, idea, pad, words, cue, reps_line]
	for part: Control in _lesson_parts:
		rows.add_child(part)
	menu = PracticeMenu.new()
	menu.visible = false
	rows.add_child(menu)
	status = _rich(18, WARN)
	rows.add_child(status)
	footer = HBoxContainer.new()
	rows.add_child(footer)


func _build_reps() -> HBoxContainer:
	var line: HBoxContainer = HBoxContainer.new()
	line.add_theme_constant_override("separation", 12)
	pips = TrainingPips.new()
	pips.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	line.add_child(pips)
	reps_label = HudRows.text("", 17, HudRows.MUTED, true)
	line.add_child(reps_label)
	return line


func show_reps(count: int) -> void:
	_count(count, PracticeLessons.REPS, "%d of %d repetitions")


func _count(count: int, total: int, words_of_it: String) -> void:
	pips.total = total
	pips.custom_minimum_size.x = (TrainingPips.MARK_PX + TrainingPips.GAP_PX) * total
	pips.show_done(count)
	reps_label.text = LocalText.message(words_of_it) % [count, total]


func show_moves(checklist: PracticeChecklist) -> void:
	## The position's commands: the done ones ticked, and the first one missing on the pad.
	var next: String = str(checklist.next().get("keys", ""))
	for line: Node in cue.get_children():
		var keys: String = str(line.get_meta(&"keys"))
		var made: bool = keys in checklist.made
		(line as CanvasItem).modulate.a = DONE_ALPHA if made else 1.0
		(line.get_node(^"Tick") as Label).text = "✓" if made else ""
		(line.get_child(1) as Label).add_theme_color_override("font_color", UiFocus.COLOR if keys == next else HudRows.TEXT)
	pad.visible = not next.is_empty()
	pad.show_inputs(PackedStringArray([next]) if pad.visible else PackedStringArray())
	_count(checklist.made.size(), checklist.rows.size(), "%d of %d moves")


static func _rich(font_size: int, color: Color) -> RichTextLabel:
	var result: RichTextLabel = PadGlyphs.rich("", font_size, color, BroadcastStyle.font(false))
	result.fit_content = true
	result.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	result.custom_minimum_size.x = INNER_PX
	return result


func show_lesson(entry: Dictionary, commands: Array[Dictionary], done: Dictionary) -> void:
	_in_list = entry.has("every")
	_show_header(entry, done)
	title.text = ("✓  " if done.has(entry["id"]) else "") + PracticeLessons.title(entry)
	idea.text = LocalText.message(str(entry["idea"]))
	HudRows.clear(cue)
	for row: Dictionary in commands:
		cue.add_child(_command(row, _in_list))
	reps_line.visible = entry["id"] != PracticeLessons.FREE
	_set_footer([["◀ ▶", "Lesson"], ["▲", "Repeat"], ["▼", "All lessons"]])


static func _command(row: Dictionary, in_list: bool) -> Control:
	var font_px: int = LIST_FONT_PX if in_list else HudRows.FONT_PX
	var line: Control = HudRows.command(str(row["keys"]), str(row["do"]), INNER_PX, font_px)
	line.set_meta(&"at", row["at"])
	line.set_meta(&"keys", row["keys"])
	if in_list:
		var tick: Label = BroadcastStyle.label("", font_px, HudRows.DONE, true)
		tick.name = "Tick"
		tick.custom_minimum_size.x = TICK_PX
		line.add_child(tick)
	return line


func _show_header(entry: Dictionary, done: Dictionary) -> void:
	## The concept, this lesson's place in it and the progress in the course.
	HudRows.clear(header)
	var group: int = int(entry["group"])
	header.add_child(HudRows.tab(str(PracticeLessons.groups()[group]["title"]), false, 14))
	var lessons: Array[int] = PracticeLessons.in_group(group)
	header.add_child(
		HudRows.text(
			"%d / %d" % [lessons.find(PracticeLessons.index(entry["id"])) + 1, lessons.size()],
			15,
			HudRows.MUTED,
			true
		)
	)
	var course: PracticeLessons.Course = PracticeLessons.course_of(group)
	var total: Label = HudRows.text(
		(
			LocalText.message("%d of %d done")
			% [
				PracticeLessons.finished(course, done), PracticeLessons.in_course(course).size()
			]
		),
		15,
		HudRows.DONE
	)
	total.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	header.add_child(total)


func light(state: String) -> void:
	## Only the commands of the position he is in stay lit (operator 17/12/2026: the card offered the
	## turtle drag in double underhooks), and those are the ones the little pad plays.
	var here: Array = cue.get_children().filter(
		func(line: Node) -> bool: return str(line.get_meta(&"at")) == state
	)
	var shown: PackedStringArray = []
	for line: Node in cue.get_children():
		var on: bool = here.is_empty() or line in here
		(line as CanvasItem).modulate.a = 1.0 if on else DIM_ALPHA
		if on and line.get_meta(&"keys") != "OPTIONS":
			shown.append(line.get_meta(&"keys"))
	pad.visible = not shown.is_empty()
	pad.show_inputs(shown)


func _notification(what: int) -> void:
	if what == NOTIFICATION_TRANSLATION_CHANGED:
		_said = ""  # the gesture is written once, in the language of that moment


func _process(_delta: float) -> void:
	words.visible = pad.visible
	if pad.visible and pad.playing() != _said:
		_said = pad.playing()
		PadGlyphs.set_text(words, PadDemo.says(_said))


func say(text: String, color: Color = WARN) -> void:
	status.visible = not text.is_empty()
	status.add_theme_color_override("default_color", color)
	PadGlyphs.set_text(status, text)


func chase(on: bool) -> void:
	## The submission has its own card in this corner: this one goes under it, with only the gesture
	## and its words (it used to cover the octagon he has to watch).
	if on == _chasing:
		return
	_chasing = on
	offset_top = SubmissionHud.TOP_PX + SubmissionHud.PANEL.y + CHASE_GAP_PX if on else MARGIN_PX
	for part: Control in [header, title, idea, reps_line, footer]:
		part.visible = not on
	cue.visible = not on or not _in_list


func open_menu(lesson: int, progress: PracticeProgress) -> void:
	chase(false)
	for part: Control in _lesson_parts:
		part.visible = false
	set_process(false)
	menu.visible = true
	menu.open(lesson, progress)
	_set_footer([["◀ ▶", "Concept"], ["▲▼", "Lesson"], ["✕", "Start"], ["○", "Close"]])
	say("")


func close_menu() -> void:
	for part: Control in _lesson_parts:
		part.visible = true
	set_process(true)
	menu.visible = false


func _set_footer(pairs: Array) -> void:
	HudRows.clear(footer)
	footer.add_child(HudRows.hints(pairs))
