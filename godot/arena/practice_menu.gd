class_name PracticeMenu
extends VBoxContainer
## Learn to Play lesson browser, opened from the card with ▼ (05/12/2026, operator: "categorize, put
## in sub menus, more UX and UI friendly"). Three courses as tabs, L1 and R1 (the basic one, every
## position, the free practice); inside one, a concept at a time with a line on what it is about:
## ◀ ▶ switch it (the dots show where he is), ▲ ▼ move through its lessons, ✕ starts one, ○ closes.
## Each row shows a check when done and where the lesson starts, or how many of the position's
## commands are done.
## Example: menu.open(PracticeLessons.index("double_leg"), coach.progress); menu.chosen() -> 5

const WIDTH_PX: float = 452.0
const COURSES: PackedStringArray = ["BASICS", "POSITIONS", "FREE PRACTICE"]

var group: int = 0
var cursor: int = 0
var progress: PracticeProgress
var courses: HBoxContainer
var header: HBoxContainer
var dots: HBoxContainer
var idea: Label
var rows_box: VBoxContainer


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_theme_constant_override("separation", 8)
	courses = _line(8)
	header = _line(8)
	dots = _line(6)
	idea = HudRows.text("", 17, HudRows.MUTED)
	add_child(idea)
	rows_box = VBoxContainer.new()
	rows_box.add_theme_constant_override("separation", 4)
	add_child(rows_box)


func _line(gap: int) -> HBoxContainer:
	var line: HBoxContainer = HBoxContainer.new()
	line.add_theme_constant_override("separation", gap)
	add_child(line)
	return line


func open(lesson: int, finished: PracticeProgress) -> void:
	## Opens on the category and row of `lesson`.
	progress = finished
	group = int(PracticeLessons.all()[lesson]["group"])
	cursor = maxi(0, PracticeLessons.in_group(group).find(lesson))
	refresh()


func chosen() -> int:
	return PracticeLessons.in_group(group)[cursor]


func move(step: int) -> void:
	cursor = wrapi(cursor + step, 0, PracticeLessons.in_group(group).size())
	refresh()


func switch_group(step: int) -> void:
	group = wrapi(group + step, 0, PracticeLessons.groups().size())
	cursor = 0
	refresh()


func switch_course(step: int) -> void:
	## The first concept of the next course.
	var course: int = wrapi(PracticeLessons.course_of(group) + step, 0, COURSES.size())
	group = _groups_of(course)[0]
	cursor = 0
	refresh()


static func _groups_of(course: int) -> Array:
	return range(PracticeLessons.groups().size()).filter(
		func(index: int) -> bool: return PracticeLessons.course_of(index) == course
	)


func group_progress(index: int) -> String:
	## "3/8": completed lessons of a category.
	var lessons: Array[int] = PracticeLessons.in_group(index)
	return "%d/%d" % [lessons.filter(_is_done).size(), lessons.size()]


func _is_done(lesson: int) -> bool:
	return progress.done.has(PracticeLessons.all()[lesson]["id"])


func refresh() -> void:
	if header == null:
		return
	_refresh_courses()
	_refresh_header()
	_refresh_dots()
	idea.text = LocalText.message(str(PracticeLessons.groups()[group]["idea"]))
	HudRows.clear(rows_box)
	var lessons: Array[int] = PracticeLessons.in_group(group)
	for row: int in lessons.size():
		var lesson: int = lessons[row]
		rows_box.add_child(
			HudRows.list_row(
				PracticeCoach.title_of(lesson),
				where(lesson),
				row == cursor,
				_is_done(lesson),
				WIDTH_PX
			)
		)


func _refresh_courses() -> void:
	HudRows.clear(courses)
	courses.add_child(PadGlyphs.rich("L1", 18, Color.WHITE))
	courses.add_child(HudRows.tabs(COURSES, PracticeLessons.course_of(group), 15))
	courses.add_child(PadGlyphs.rich("R1", 18, Color.WHITE))


func _refresh_header() -> void:
	HudRows.clear(header)
	header.add_child(PadGlyphs.rich("◀", 18, Color.WHITE))
	header.add_child(HudRows.tab(str(PracticeLessons.groups()[group]["title"]), true, 18))
	header.add_child(PadGlyphs.rich("▶", 18, Color.WHITE))
	var share: Label = HudRows.text(group_progress(group) + "  ✓", 16, HudRows.DONE, true)
	share.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	header.add_child(share)


func _refresh_dots() -> void:
	HudRows.clear(dots)
	for index: int in _groups_of(PracticeLessons.course_of(group)):
		var dot: ColorRect = ColorRect.new()
		dot.custom_minimum_size = Vector2(22.0 if index == group else 10.0, 4.0)
		dot.color = UiFocus.COLOR if index == group else HudRows.CHIP_FILL
		dots.add_child(dot)


func where(lesson: int) -> String:
	## Where the lesson starts, e.g. "Side Control · bottom"; of a position, "3/9" of its commands.
	var entry: Dictionary = PracticeLessons.all()[lesson]
	var state: String = PracticeLessons.start_state(entry)
	if entry.has("every"):
		var total: int = PracticePositions.rows(entry).size()
		var made: int = total if _is_done(lesson) else progress.moves_of(entry["id"]).size()
		return "%d/%d" % [made, total]
	if state == "NEUTRAL":
		return "Standing"
	var name: String = LocalText.message(OriginalRoutes.title(state))
	return name + (LocalText.message(" · bottom") if entry.get("bottom", false) else "")
