class_name CafMenuList
extends PanelContainer
## Left column of the Create A Fighter screen: the CAF TOP categories, or the
## rows of one category with their values (original layout, DAT/mov/mode_car.wmv
## at 0 s: a column of rows on the left, the fighter in the middle).
## Hallmark redesign (07/12/2026): a desk panel with hairlines between rows,
## ink text at rest and the cream plate (UiFocus) under the D-pad; names in
## sentence case through LocalText.label.
## Shows at most VISIBLE_ROWS rows and scrolls with the cursor.
## Example: list.show_rows("GEAR", ["HUE"], ["218"], 0, true)

const WIDTH: float = 590.0
const ROW_HEIGHT: float = 56.0
const VISIBLE_ROWS: int = 12
## The value column takes the width of its text up to this, so short values
## ("Kit", "78") leave the row name room.
const VALUE_MAX_WIDTH: float = 280.0
## Value font size, and the smallest a long value shrinks to.
const VALUE_FONT: int = UiTokens.BODY
const VALUE_MIN_FONT: int = 16
const SELECTED_FILL: Color = UiFocus.COLOR
const IDLE_TEXT: Color = UiTokens.INK
const VALUE_TEXT: Color = UiTokens.INK_2

var title_label: Label
var hint_label: Label
var _stack: VBoxContainer
var _bars: Array[PanelContainer] = []
var _rules: Array[ColorRect] = []
var _names: Array[Label] = []
var _values: Array[Label] = []


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, 0.0)
	add_theme_stylebox_override("panel", UiTokens.box(Color(UiTokens.PAPER_2, 0.92), UiTokens.RULE, UiTokens.RULE_WIDTH, UiTokens.SPACE_LG))
	_stack = VBoxContainer.new()
	_stack.add_theme_constant_override("separation", 0)
	add_child(_stack)
	title_label = UiTokens.head("", UiTokens.TITLE, UiTokens.INK, 700)
	title_label.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
	title_label.custom_minimum_size.y = 52.0
	_stack.add_child(title_label)
	for _i: int in range(VISIBLE_ROWS):
		_add_bar()
	hint_label = UiTokens.text("", UiTokens.CAPTION, UiTokens.MUTED)
	hint_label.custom_minimum_size.y = 36.0
	hint_label.vertical_alignment = VERTICAL_ALIGNMENT_BOTTOM
	_stack.add_child(hint_label)


func _add_bar() -> void:
	var rule: ColorRect = UiTokens.rule(WIDTH - UiTokens.SPACE_LG * 2.0)
	_stack.add_child(rule)
	_rules.append(rule)
	var bar: PanelContainer = PanelContainer.new()
	bar.custom_minimum_size = Vector2(WIDTH - UiTokens.SPACE_LG * 2.0, ROW_HEIGHT)
	var line: HBoxContainer = HBoxContainer.new()
	line.add_theme_constant_override("separation", int(UiTokens.SPACE_SM))
	bar.add_child(line)
	var name_label: Label = UiTokens.text("", UiTokens.BODY, IDLE_TEXT, 600)
	name_label.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
	name_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	name_label.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	name_label.clip_text = true
	line.add_child(name_label)
	var value_label: Label = UiTokens.text("", VALUE_FONT, VALUE_TEXT, 500)
	value_label.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
	value_label.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	value_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	value_label.custom_minimum_size = Vector2(VALUE_MAX_WIDTH, 0.0)
	value_label.clip_text = true
	# A name too long even at the smallest font ends in an ellipsis
	# (operator 10/12/2026: kit names ran over the card).
	value_label.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	line.add_child(value_label)
	_stack.add_child(bar)
	_bars.append(bar)
	_names.append(name_label)
	_values.append(value_label)


func show_rows(
	title: String, names: PackedStringArray, values: PackedStringArray, selected: int, steps: bool
) -> void:
	## Fill the rows; `steps` puts ◀ ▶ round the selected value.
	title_label.text = LocalText.label(title)
	var first: int = clampi(selected - VISIBLE_ROWS / 2, 0, maxi(names.size() - VISIBLE_ROWS, 0))
	for slot: int in range(VISIBLE_ROWS):
		var index: int = first + slot
		var shown: bool = index < names.size()
		_bars[slot].visible = shown
		_rules[slot].visible = shown and slot > 0
		if not shown:
			continue
		var on: bool = index == selected
		var text: String = LocalText.label(values[index]) if index < values.size() else ""
		if on and steps and not text.is_empty():
			text = "◀  %s  ▶" % text
		_names[slot].text = LocalText.label(names[index])
		_values[slot].text = text
		_fit_value(_values[slot])
		_paint(slot, on)
	hint_label.text = "%d / %d" % [selected + 1, names.size()] if names.size() > VISIBLE_ROWS else ""
	hint_label.visible = not hint_label.text.is_empty()


static func _fit_value(label: Label) -> void:
	## Long values (kit product names) shrink their font to fit the column
	## instead of losing their start.
	var font: Font = label.get_theme_font("font")
	var size: int = VALUE_FONT
	label.add_theme_font_size_override("font_size", size)
	var width: float = font.get_string_size(label.text, HORIZONTAL_ALIGNMENT_LEFT, -1, size).x + 6.0
	if width > VALUE_MAX_WIDTH:
		var smaller: int = maxi(floori(size * VALUE_MAX_WIDTH / width), VALUE_MIN_FONT)
		label.add_theme_font_size_override("font_size", smaller)
		width = font.get_string_size(label.text, HORIZONTAL_ALIGNMENT_LEFT, -1, smaller).x + 6.0
	label.custom_minimum_size.x = minf(width, VALUE_MAX_WIDTH)


func _paint(slot: int, on: bool) -> void:
	## The cream plate with a dark edge under the cursor; bare desk otherwise.
	var style: StyleBoxFlat = UiTokens.box(SELECTED_FILL if on else Color.TRANSPARENT)
	style.content_margin_left = UiTokens.SPACE_MD
	style.content_margin_right = UiTokens.SPACE_MD
	if on:
		style.set_border_width_all(UiTokens.FOCUS_WIDTH)
		style.border_color = UiTokens.ACCENT_INK
		style.expand_margin_left = UiTokens.SPACE_XS
		style.expand_margin_right = UiTokens.SPACE_XS
	_bars[slot].add_theme_stylebox_override("panel", style)
	_names[slot].add_theme_color_override("font_color", UiFocus.TEXT if on else IDLE_TEXT)
	_values[slot].add_theme_color_override("font_color", UiFocus.TEXT if on else VALUE_TEXT)
