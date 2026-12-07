class_name CafMenuList
extends PanelContainer
## Left column of the Create A Fighter screen: the CAF TOP categories, or the
## rows of one category with their values (original layout, DAT/mov/mode_car.wmv
## at 0 s: a column of red/white bars on the left, the fighter in the middle).
## Shows at most VISIBLE_ROWS rows and scrolls with the cursor.
## Example: list.show_rows("GEAR", ["HUE"], ["218"], 0, true)

const WIDTH: float = 590.0
const ROW_HEIGHT: float = 50.0
const VISIBLE_ROWS: int = 13
## The value column takes the width of its text up to this, so short values
## ("KIT", "78") leave the row name room ("RASH GUARD  ·  SATURATION").
const VALUE_MAX_WIDTH: float = 280.0
## Value font size, and the smallest a long value shrinks to.
const VALUE_FONT: int = 20
const VALUE_MIN_FONT: int = 14
## The selected row uses the shared focus language (UiFocus): solid cyan,
## dark text and a white edge; red stays for the title only.
const SELECTED_FILL: Color = UiFocus.COLOR
const IDLE_FILL: Color = Color(0.92, 0.92, 0.93, 0.94)
const IDLE_TEXT: Color = Color(0.10, 0.10, 0.12)
const DIM_FILL: Color = Color(0.20, 0.20, 0.23, 0.9)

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
	var value_label: Label = BroadcastStyle.label("", VALUE_FONT, IDLE_TEXT, true)
	value_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	value_label.custom_minimum_size = Vector2(VALUE_MAX_WIDTH, 0.0)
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
		_fit_value(_values[slot])
		_paint(slot, on)
	hint_label.text = "▲ ▼  %d / %d" % [selected + 1, names.size()] if names.size() > VISIBLE_ROWS else ""

	hint_label.visible = not hint_label.text.is_empty()


static func _fit_value(label: Label) -> void:
	## Long values (kit product names) shrink their font to fit the column
	## instead of losing their start.
	var font: Font = label.get_theme_font("font")
	var display_text: String = label.tr(label.text) if label.is_auto_translating() else label.text
	var size: int = VALUE_FONT
	label.add_theme_font_size_override("font_size", size)
	var width: float = font.get_string_size(display_text, HORIZONTAL_ALIGNMENT_LEFT, -1, size).x + 6.0
	if width > VALUE_MAX_WIDTH:
		var smaller: int = maxi(floori(size * VALUE_MAX_WIDTH / width), VALUE_MIN_FONT)
		label.add_theme_font_size_override("font_size", smaller)
		width = font.get_string_size(display_text, HORIZONTAL_ALIGNMENT_LEFT, -1, smaller).x + 6.0
	label.custom_minimum_size.x = minf(width, VALUE_MAX_WIDTH)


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
