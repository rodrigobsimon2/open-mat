class_name CafShapeColumns
extends Control
## The sliders of one part of the body or face as vertical columns, the one
## under the cursor in cream (operator 30/11/2026: columns, not tables of
## small print). The middle line is the face preset as it is.
## Example: columns.show_group(profile, "shape:nose_width")

const BAR_WIDTH: float = 26.0
const TOP: float = 62.0
const BARS: float = 230.0
const FOOT: float = 54.0

var _title: String = ""
var _sliders: PackedStringArray = []
var _amounts: PackedFloat32Array = []
var _selected: String = ""


func _ready() -> void:
	custom_minimum_size.y = TOP + BARS + FOOT


func show_group(profile: CafProfile, row: String) -> void:
	var group: Array = CafShapeRows.group_of(row)
	if group.is_empty():
		return
	_title = String(group[0])
	_sliders = PackedStringArray(group[1])
	_selected = CafShapeRows.slider_of(row)
	_amounts = PackedFloat32Array()
	for slider: String in _sliders:
		_amounts.append(CafShapeRows.amount(profile, slider))
	queue_redraw()


func bar(index: int) -> Rect2:
	## The filled part of a column, from its middle (or foot) to its value.
	var one_sided: bool = _sliders[index] in CafShapeRows.ONE_SIDED
	var zero: float = TOP + (BARS if one_sided else BARS * 0.5)
	var reach: float = _amounts[index] * (BARS if one_sided else BARS * 0.5)
	return Rect2(_centre(index) - BAR_WIDTH * 0.5, zero - maxf(reach, 0.0), BAR_WIDTH, maxf(absf(reach), 2.0))


func _centre(index: int) -> float:
	return size.x * (index + 0.5) / _sliders.size()


func _draw() -> void:
	if _sliders.is_empty():
		return
	var font: Font = UiTokens.body_font(600)
	draw_string(UiTokens.display_font(700), Vector2(0.0, 28.0), LocalText.label(_title), HORIZONTAL_ALIGNMENT_LEFT, -1, UiTokens.TITLE, UiTokens.INK)
	for index: int in _sliders.size():
		var on: bool = _sliders[index] == _selected
		var x: float = _centre(index)
		draw_rect(Rect2(x - BAR_WIDTH * 0.5, TOP, BAR_WIDTH, BARS), Color(UiTokens.INK, 0.08))
		draw_rect(bar(index), UiFocus.COLOR if on else UiTokens.INK_2)
		if not _sliders[index] in CafShapeRows.ONE_SIDED:
			draw_rect(Rect2(x - BAR_WIDTH * 0.5 - 5.0, TOP + BARS * 0.5 - 1.0, BAR_WIDTH + 10.0, 2.0), UiTokens.RULE)
		if on:
			draw_rect(Rect2(x - BAR_WIDTH * 0.5 - 4.0, TOP - 4.0, BAR_WIDTH + 8.0, BARS + 8.0), UiFocus.COLOR, false, 3.0)
			_centred(font, LocalText.label(CafShapeRows.LABELS[_selected]), size.x * 0.5, TOP + BARS + 40.0, UiTokens.BODY)


func _centred(font: Font, text: String, x: float, y: float, font_size: int) -> void:
	var width: float = font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size).x
	draw_string(font, Vector2(x - width * 0.5, y), text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size, UiTokens.INK)
