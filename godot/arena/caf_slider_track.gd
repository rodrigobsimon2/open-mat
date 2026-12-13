class_name CafSliderTrack
extends Control
## One slider of the fighter editor drawn in its row: a track with the preset
## marked in the middle, filled from there to the value, and a thumb that
## glides to where the value went instead of jumping (operator 13/12/2026:
## "como a barra escorre"). Reduce motion snaps it (DESIGN.md, Movimento).
## Example: track.show_amount(0.35, true, true)  # +35, under the cursor

## Narrow enough for the longest Portuguese row name beside it ("INCLINAÇÃO DOS OLHOS").
const WIDTH: float = 128.0
const TRACK_HEIGHT: float = 6.0
const THUMB: Vector2 = Vector2(6.0, 22.0)
## Settles in about 0.2 s, the longest a state change may take.
const RESPONSE: float = 22.0
const SNAP: float = 0.004

## -1..1, where the thumb is going and where it is drawn.
var target: float = 0.0
var shown: float = 0.0
var selected: bool = false


func _ready() -> void:
	custom_minimum_size = Vector2(WIDTH, THUMB.y)
	size_flags_vertical = Control.SIZE_SHRINK_CENTER
	mouse_filter = Control.MOUSE_FILTER_IGNORE


func show_amount(amount: float, on: bool, glides: bool) -> void:
	## `glides` false when the row now shows another slider (the list scrolled).
	target = clampf(amount, -1.0, 1.0)
	selected = on
	if not glides or UiTokens.reduce_motion():
		shown = target
	queue_redraw()


static func glide(from: float, to: float, delta: float) -> float:
	## One frame of the thumb's way to its value. Example: glide(0.0, 1.0, 0.016) -> 0.30
	var next: float = lerpf(from, to, 1.0 - exp(-RESPONSE * maxf(delta, 0.0)))
	return to if absf(to - next) < SNAP else next


func _process(delta: float) -> void:
	if is_equal_approx(shown, target):
		return
	shown = glide(shown, target, delta)
	queue_redraw()


func _draw() -> void:
	var ink: Color = UiFocus.TEXT if selected else UiTokens.INK_2
	var middle: Vector2 = size * 0.5
	var half: float = (size.x - THUMB.x) * 0.5
	draw_rect(Rect2(middle.x - half, middle.y - TRACK_HEIGHT * 0.5, half * 2.0, TRACK_HEIGHT), Color(ink, 0.22))
	var reach: float = shown * half
	draw_rect(Rect2(middle.x + minf(reach, 0.0), middle.y - TRACK_HEIGHT * 0.5, absf(reach), TRACK_HEIGHT), ink)
	draw_rect(Rect2(middle.x - 1.0, middle.y - THUMB.y * 0.5 + 3.0, 2.0, THUMB.y - 6.0), Color(ink, 0.55))
	draw_rect(Rect2(Vector2(middle.x + reach - THUMB.x * 0.5, middle.y - THUMB.y * 0.5), THUMB), UiFocus.TEXT if selected else UiTokens.INK)
