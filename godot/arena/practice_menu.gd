class_name PracticeMenu
extends VBoxContainer
## Learn to Play lesson browser, opened from the card with ▼ (05/12/2026,
## operator: "categorize, put in sub menus, more UX and UI friendly"). One
## concept at a time, with a line on what it is about: ◀ ▶ switch category (the dots show where you are),
## ▲ ▼ move through its lessons, ✕ starts one, ○ closes. Each row shows a
## check when done and where the lesson starts.
## Example: menu.open(PracticeLessons.index("double_leg"), coach.done); menu.chosen() -> 5

const WIDTH_PX: float = 452.0

var group: int = 0
var cursor: int = 0
var done: Dictionary = {}
var header: HBoxContainer
var dots: HBoxContainer
var idea: Label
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
	idea = HudRows.text("", 17, HudRows.MUTED)
	add_child(idea)
	rows_box = VBoxContainer.new()
	rows_box.add_theme_constant_override("separation", 4)
	add_child(rows_box)


func open(lesson: int, completed: Dictionary) -> void:
	## Opens on the category and row of `lesson`.
	done = completed
	group = int(PracticeLessons.TABLE[lesson]["group"])
	cursor = maxi(0, PracticeLessons.in_group(group).find(lesson))
	refresh()


func chosen() -> int:
	return PracticeLessons.in_group(group)[cursor]


func move(step: int) -> void:
	cursor = wrapi(cursor + step, 0, PracticeLessons.in_group(group).size())
	refresh()


func switch_group(step: int) -> void:
	group = wrapi(group + step, 0, PracticeLessons.GROUPS.size())
	cursor = 0
	refresh()


func group_progress(index: int) -> String:
	## "3/8": completed lessons of a category.
	var lessons: Array[int] = PracticeLessons.in_group(index)
	return "%d/%d" % [lessons.filter(func(lesson: int) -> bool: return done.has(PracticeLessons.TABLE[lesson]["id"])).size(), lessons.size()]


func refresh() -> void:
	if header == null:
		return
	_refresh_header()
	_refresh_dots()
	idea.text = LocalText.message(str(PracticeLessons.GROUPS[group]["idea"]))
	HudRows.clear(rows_box)
	var lessons: Array[int] = PracticeLessons.in_group(group)
	for row: int in range(lessons.size()):
		var lesson: int = lessons[row]
		rows_box.add_child(HudRows.list_row(PracticeCoach.title_of(lesson), where(lesson), row == cursor, done.has(PracticeLessons.TABLE[lesson]["id"]), WIDTH_PX))


func _refresh_header() -> void:
	HudRows.clear(header)
	header.add_child(PadGlyphs.rich("◀", 18, Color.WHITE))
	header.add_child(HudRows.tab(str(PracticeLessons.GROUPS[group]["title"]), true, 18))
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


static func where(lesson: int) -> String:
	## Where the lesson starts, e.g. "Side Control · bottom".
	var entry: Dictionary = PracticeLessons.TABLE[lesson]
	var state: String = PracticeLessons.start_state(entry)
	if state == "NEUTRAL":
		return "Standing"
	var name: String = LocalText.message(OriginalRoutes.title(state))
	return name + (LocalText.message(" · bottom") if entry.get("bottom", false) else "")
