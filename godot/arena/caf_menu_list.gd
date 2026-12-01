class_name CafMenuList
extends PanelContainer
## Left column of the Create A Fighter screen: the CAF TOP categories, or the
## rows of one category with their values (original layout, DAT/mov/mode_car.wmv
## at 0 s: a column of red/white bars on the left, the fighter in the middle).
## Shows at most VISIBLE_ROWS rows and scrolls with the cursor.
## Example: list.show_rows("GEAR", ["HUE"], ["218"], 0, true)

const GRID_PIXELS: float = 176.0
const WIDTH: float = 590.0
const ROW_HEIGHT: float = 50.0
const VISIBLE_ROWS: int = 13
## The selected row uses the shared focus language (UiFocus): solid cyan,
## dark text and a white edge; red stays for the title only.
const SELECTED_FILL: Color = UiFocus.COLOR
const IDLE_FILL: Color = Color(0.92, 0.92, 0.93, 0.94)
const IDLE_TEXT: Color = Color(0.10, 0.10, 0.12)
const DIM_FILL: Color = Color(0.20, 0.20, 0.23, 0.9)

var build_guide: GridContainer
var physique_grid: Control
var _grid_cell: Vector2i
var title_label: Label
var hint_label: Label
var _stack: VBoxContainer
var _bars: Array[PanelContainer] = []
var _names: Array[Label] = []
var _values: Array[Label] = []


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, 0.0)
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = Color(0.03, 0.03, 0.045, 0.78)
	style.set_content_margin_all(18.0)
	add_theme_stylebox_override("panel", style)
	_stack = VBoxContainer.new()
	_stack.add_theme_constant_override("separation", 8)
	add_child(_stack)
	title_label = BroadcastStyle.label("", 26, BroadcastStyle.RED, true)
	title_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	_stack.add_child(title_label)
	for _i: int in range(VISIBLE_ROWS):
		_add_bar()
	hint_label = BroadcastStyle.label("", 16, Color(0.70, 0.72, 0.78), true)
	hint_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	_stack.add_child(hint_label)
	_build_body_guide()
	physique_grid = Control.new()
	physique_grid.custom_minimum_size = Vector2(GRID_PIXELS, GRID_PIXELS)
	physique_grid.size_flags_horizontal = Control.SIZE_SHRINK_CENTER
	physique_grid.draw.connect(_draw_grid)
	_stack.add_child(physique_grid)
	physique_grid.hide()


func _build_body_guide() -> void:
	build_guide = GridContainer.new()
	build_guide.columns = 3
	build_guide.add_theme_constant_override("h_separation", 20)
	_stack.add_child(build_guide)
	for line: PackedStringArray in [
		PackedStringArray(["BODY CHOICE", "GAINS", "GIVES UP"]),
		PackedStringArray(["Heavier", "Strength", "Cardio"]),
		PackedStringArray(["Taller", "Guard attack", "Takedown defense"]),
		PackedStringArray(["Grid right", "Strength", "Cardio & explosion"]),
		PackedStringArray(["Grid up", "Top attack", "Guard defense"]),
	]:
		for column: int in range(line.size()):
			var tint: Color = [Color.WHITE, Color("#84e5a3"), Color("#ff9a88")][column]
			var label: Label = BroadcastStyle.label(line[column], 17, tint, true)
			label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
			build_guide.add_child(label)
	build_guide.hide()


func _add_bar() -> void:
	var bar: PanelContainer = PanelContainer.new()
	bar.custom_minimum_size = Vector2(WIDTH - 36.0, ROW_HEIGHT)
	var line: HBoxContainer = HBoxContainer.new()
	line.add_theme_constant_override("separation", 12)
	bar.add_child(line)
	var name_label: Label = BroadcastStyle.label("", 21, IDLE_TEXT, true)
	name_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	name_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	name_label.clip_text = true
	line.add_child(name_label)
	var value_label: Label = BroadcastStyle.label("", 20, IDLE_TEXT, true)
	value_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	value_label.custom_minimum_size = Vector2(280.0, 0.0)
	value_label.clip_text = true
	line.add_child(value_label)
	_stack.add_child(bar)
	_bars.append(bar)
	_names.append(name_label)
	_values.append(value_label)


func show_rows(
	title: String, names: PackedStringArray, values: PackedStringArray, selected: int, steps: bool
) -> void:
	## Fill the bars; `steps` puts ◀ ▶ round the selected value.
	title_label.text = title
	build_guide.visible = title == "CAREER BUILD"
	var first: int = clampi(selected - VISIBLE_ROWS / 2, 0, maxi(names.size() - VISIBLE_ROWS, 0))
	for slot: int in range(VISIBLE_ROWS):
		var index: int = first + slot
		var shown: bool = index < names.size()
		_bars[slot].visible = shown
		if not shown:
			continue
		var on: bool = index == selected
		var text: String = values[index] if index < values.size() else ""
		if on and steps and not text.is_empty():
			text = "◀  %s  ▶" % text
		_names[slot].text = names[index]
		_values[slot].text = text
		_paint(slot, on)
	hint_label.text = "▲ ▼  %d / %d" % [selected + 1, names.size()] if names.size() > VISIBLE_ROWS else ""

	hint_label.visible = not hint_label.text.is_empty()


func _paint(slot: int, on: bool) -> void:
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = SELECTED_FILL if on else IDLE_FILL
	style.skew = Vector2(-0.18, 0.0)
	style.content_margin_left = 22.0
	style.content_margin_right = 22.0
	if on:
		style.border_width_left = 8
		style.border_color = Color.WHITE
		style.expand_margin_left = 6.0
		style.expand_margin_right = 6.0
	_bars[slot].add_theme_stylebox_override("panel", style)
	var text_color: Color = UiFocus.TEXT if on else IDLE_TEXT
	_names[slot].add_theme_color_override("font_color", text_color)
	_values[slot].add_theme_color_override("font_color", text_color)

func show_distribution(selected: bool, cell: Vector2i) -> void:
	## In New Career the marker follows the same 41 x 41 cells as the body preview.
	_grid_cell = cell
	physique_grid.visible = selected
	if selected:
		physique_grid.queue_redraw()


func _draw_grid() -> void:
	var size_px: float = GRID_PIXELS
	physique_grid.draw_rect(Rect2(Vector2.ZERO, Vector2(size_px, size_px)), Color(0.08, 0.08, 0.1))
	for line: int in range(0, CafPhysique.GRID_CELLS + 1, 5):
		var at: float = size_px * line / CafPhysique.GRID_CELLS
		var tint: Color = Color(1, 1, 1, 0.22 if line == 20 else 0.08)
		physique_grid.draw_line(Vector2(at, 0.0), Vector2(at, size_px), tint)
		physique_grid.draw_line(Vector2(0.0, at), Vector2(size_px, at), tint)
	var cursor: Vector2 = Vector2(_grid_cell) / CafPhysique.GRID_CELLS * size_px
	physique_grid.draw_circle(cursor, 10.0, BroadcastStyle.RED)
	physique_grid.draw_arc(cursor, 14.0, 0.0, TAU, 24, Color.WHITE, 2.0)
