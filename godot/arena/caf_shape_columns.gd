class_name CafShapeColumns
extends Control
## The sliders of one part of the body or face as vertical columns, the one
## under the cursor in cream (operator 30/11/2026: columns, not tables of
## small print). The middle line is the face preset as it is.
## Example: columns.show_group(profile, "shape:nose_width")

const BAR_WIDTH: float = 26.0
const TOP: float = 62.0
const BARS: float = 230.0
const FOOT: float = 86.0

var _title: String = ""
var _sliders: PackedStringArray = []
var _amounts: PackedFloat32Array = []
## Where each column is drawn: it glides to its amount like the row's track.
var _shown: PackedFloat32Array = []
var _selected: String = ""
var _drawn_title: String = ""
var _value: String = ""
var _ends: PackedStringArray = []


func _ready() -> void:
	custom_minimum_size.y = TOP + BARS + FOOT


func show_group(profile: CafProfile, row: String) -> void:
	var group: Array = CafShapeRows.group_of(row)
	if group.is_empty():
		return
	_title = String(group[0])
	_sliders = PackedStringArray(group[1])
	_selected = CafShapeRows.slider_of(row)
	var same_group: bool = _shown.size() == _sliders.size() and _title == _drawn_title
	_drawn_title = _title
	_amounts = PackedFloat32Array()
	for slider: String in _sliders:
		_amounts.append(CafShapeRows.amount(profile, slider))
	if not same_group or UiTokens.reduce_motion():
		_shown = _amounts.duplicate()
	_value = CafShapeRows.value(profile, row)
	_ends = CafShapeRows.ends(row)
	queue_redraw()


func _process(delta: float) -> void:
	for index: int in range(mini(_shown.size(), _amounts.size())):
		if not is_equal_approx(_shown[index], _amounts[index]):
			_shown[index] = CafSliderTrack.glide(_shown[index], _amounts[index], delta)
			queue_redraw()


func bar(index: int) -> Rect2:
	## The filled part of a column, from its middle (or foot) to its value.
	var one_sided: bool = _sliders[index] in CafShapeRows.ONE_SIDED
	var zero: float = TOP + (BARS if one_sided else BARS * 0.5)
	var reach: float = _shown[index] * (BARS if one_sided else BARS * 0.5)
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
		draw_rect(Rect2(x - BAR_WIDTH * 0.5, TOP, BAR_WIDTH, BARS), UiTokens.RULE)
		draw_rect(bar(index), UiFocus.COLOR if on else UiTokens.INK_2)
		if not _sliders[index] in CafShapeRows.ONE_SIDED:
			draw_rect(Rect2(x - BAR_WIDTH * 0.5 - 5.0, TOP + BARS * 0.5 - 1.0, BAR_WIDTH + 10.0, 2.0), UiTokens.INK_2)
		if on:
			draw_rect(Rect2(x - BAR_WIDTH * 0.5 - 4.0, TOP - 4.0, BAR_WIDTH + 8.0, BARS + 8.0), UiFocus.COLOR, false, 3.0)
			_centred(font, "%s  %s" % [LocalText.label(CafShapeRows.LABELS[_selected]), _value], size.x * 0.5, TOP + BARS + 40.0, UiTokens.BODY)
	if _ends.size() == 2:
		# What the bottom and the top of the selected column mean (review F14).
		var caption: Font = UiTokens.body_font(500)
		var high: String = "▲ " + LocalText.label(_ends[1])
		draw_string(caption, Vector2(0.0, TOP + BARS + 74.0), "▼ " + LocalText.label(_ends[0]), HORIZONTAL_ALIGNMENT_LEFT, -1, UiTokens.CAPTION, UiTokens.MUTED)
		draw_string(caption, Vector2(size.x - caption.get_string_size(high, HORIZONTAL_ALIGNMENT_LEFT, -1, UiTokens.CAPTION).x, TOP + BARS + 74.0), high, HORIZONTAL_ALIGNMENT_LEFT, -1, UiTokens.CAPTION, UiTokens.MUTED)


func _centred(font: Font, text: String, x: float, y: float, font_size: int) -> void:
	var width: float = font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size).x
	draw_string(font, Vector2(x - width * 0.5, y), text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size, UiTokens.INK)
