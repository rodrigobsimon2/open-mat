class_name PracticeMenu
extends VBoxContainer
## Learn to Play lesson browser, opened from the card with ▼ (05/12/2026,
## operator: "categorize, put in sub menus, more UX and UI friendly"). One
## category at a time: ◀ ▶ switch category (the dots show where you are),
## ▲ ▼ move through its lessons, ✕ starts one, ○ closes. Each row shows a
## check when done and where the lesson starts.
## Example: menu.open(PracticeCoach.SHOT, coach.done); menu.chosen() -> 2

const WIDTH_PX: float = 452.0

var group: int = 0
var cursor: int = 0
var done: Dictionary = {}
## The course listed (PracticeLessons.course).
var lessons: Array[Dictionary] = PracticeLessons.TABLE
var header: HBoxContainer
var dots: HBoxContainer
var rows_box: VBoxContainer


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_theme_constant_override("separation", 8)
	header = HBoxContainer.new()
	header.add_theme_constant_override("separation", 8)
	add_child(header)
	dots = HBoxContainer.new()
	dots.add_theme_constant_override("separation", 6)
	add_child(dots)
	rows_box = VBoxContainer.new()
	rows_box.add_theme_constant_override("separation", 4)
	add_child(rows_box)


func open(lesson: int, completed: Dictionary) -> void:
	## Opens on the category and row of `lesson`.
	done = completed
	group = int(lessons[lesson]["group"])
	cursor = maxi(0, PracticeLessons.in_group(group, lessons).find(lesson))
	refresh()


func chosen() -> int:
	return PracticeLessons.in_group(group, lessons)[cursor]


func move(step: int) -> void:
	cursor = wrapi(cursor + step, 0, PracticeLessons.in_group(group, lessons).size())
	refresh()


func switch_group(step: int) -> void:
	group = wrapi(group + step, 0, PracticeLessons.GROUPS.size())
	cursor = 0
	refresh()


func group_progress(index: int) -> String:
	## "3/8": completed lessons of a category.
	var listed: Array[int] = PracticeLessons.in_group(index, lessons)
	return "%d/%d" % [listed.filter(func(lesson: int) -> bool: return done.has(lesson)).size(), listed.size()]


func refresh() -> void:
	if header == null:
		return
	_refresh_header()
	_refresh_dots()
	HudRows.clear(rows_box)
	var listed: Array[int] = PracticeLessons.in_group(group, lessons)
	for row: int in range(listed.size()):
		var lesson: int = listed[row]
		rows_box.add_child(HudRows.list_row(PracticeCoach.title_of(lesson, lessons), where(lessons[lesson]), row == cursor, done.has(lesson), WIDTH_PX))


func _refresh_header() -> void:
	HudRows.clear(header)
	header.add_child(PadGlyphs.rich("◀", 18, Color.WHITE))
	header.add_child(HudRows.tab(PracticeLessons.GROUPS[group], true, 18))
	header.add_child(PadGlyphs.rich("▶", 18, Color.WHITE))
	var progress: Label = HudRows.text(group_progress(group) + "  ✓", 16, HudRows.DONE, true)
	progress.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	header.add_child(progress)


func _refresh_dots() -> void:
	HudRows.clear(dots)
	for index: int in range(PracticeLessons.GROUPS.size()):
		var dot: ColorRect = ColorRect.new()
		dot.custom_minimum_size = Vector2(22.0 if index == group else 10.0, 4.0)
		dot.color = UiFocus.COLOR if index == group else HudRows.CHIP_FILL
		dots.add_child(dot)


static func where(entry: Dictionary) -> String:
	## Where the lesson starts, e.g. "Side Control · bottom".
	var state: String = PracticeLessons.start_state(entry)
	if state == "NEUTRAL":
		return "Standing"
	var name: String = LocalText.message(OriginalRoutes.title(state))
	return name + (LocalText.message(" · bottom") if entry.get("bottom", false) else "")
