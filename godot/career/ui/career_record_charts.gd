class_name CareerRecordCharts
extends RefCounted
## The marks of the fight record (CareerRecordModal), drawn for its own numbers: a stacked
## bar for the parts of a whole and a strip of the last bouts. One hue: the series are steps
## of the desk's ink, told apart by a swatch beside each label, never by coloured words.

## Shades of a stacked bar, from its largest part down.
const RAMP: Array[Color] = [UiTokens.INK, UiTokens.INK_2, UiTokens.MUTED, UiTokens.ACCENT_MUTED]
const GAP_PX: float = 3.0
const SWATCH_PX: float = 12.0


static func shade(index: int) -> Color:
	return RAMP[mini(index, RAMP.size() - 1)]


static func swatch(color: Color, hollow: bool = false) -> Panel:
	## The square that names a series beside its label.
	var square: Panel = Panel.new()
	square.custom_minimum_size = Vector2(SWATCH_PX, SWATCH_PX)
	square.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	square.mouse_filter = Control.MOUSE_FILTER_IGNORE
	square.add_theme_stylebox_override("panel", UiTokens.box(Color.TRANSPARENT if hollow else color, color, 2))
	return square


## Parts of a whole on one line, the largest first, starting at zero.
class ShareBar:
	extends Control
	var parts: PackedInt32Array = []

	func _init(bar_parts: PackedInt32Array, bar_size: Vector2) -> void:
		parts = bar_parts
		custom_minimum_size = bar_size
		mouse_filter = Control.MOUSE_FILTER_IGNORE

	func _draw() -> void:
		var total: int = 0
		for part: int in parts:
			total += part
		if total == 0:
			draw_rect(Rect2(Vector2.ZERO, size), UiTokens.RULE, false, 1.0)
			return
		var x: float = 0.0
		for index: int in parts.size():
			var width: float = size.x * parts[index] / total
			draw_rect(Rect2(x, 0.0, maxf(width - CareerRecordCharts.GAP_PX, 1.0), size.y), CareerRecordCharts.shade(index))
			x += width


## The last bouts, the oldest on the left: a filled square is a win, an outline a loss.
class FormStrip:
	extends Control
	const SQUARE_PX: float = 22.0
	## Newest first, as CareerRecordStats.form gives it.
	var form: Array[bool] = []

	func _init(bouts: Array[bool]) -> void:
		form = bouts
		custom_minimum_size = Vector2((SQUARE_PX + 6.0) * CareerRecordStats.FORM_BOUTS, SQUARE_PX)
		mouse_filter = Control.MOUSE_FILTER_IGNORE

	func _draw() -> void:
		for index: int in form.size():
			var won: bool = form[form.size() - 1 - index]
			var square: Rect2 = Rect2(index * (SQUARE_PX + 6.0), 0.0, SQUARE_PX, SQUARE_PX)
			if won:
				draw_rect(square, UiTokens.INK)
			else:
				draw_rect(square.grow(-1.0), UiTokens.MUTED, false, 2.0)
