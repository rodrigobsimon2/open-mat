class_name CareerMeter
extends Control
## Resource bar of the career header (ENERGY, FATIGUE, loyalty, stamina
## ceiling): track, fill, and a blinking ghost segment that previews the
## focused action's change before it is confirmed (spec "Delta Preview em
## Tempo Real"). `pulse_from`: at or above it the fill turns alert red and
## pulses (FATIGUE >= 75 overtraining warning).
## Example: meter.set_value(80); meter.preview(-25)

var value: float = 0.0
var max_value: float = 100.0
var fill: Color = CareerStyle.BLUE
var pulse_from: float = INF
var ghost: float = 0.0
var _time: float = 0.0


static func create(color: Color, size_px: Vector2, limit: float = 100.0) -> CareerMeter:
	var meter: CareerMeter = CareerMeter.new()
	meter.fill = color
	meter.max_value = limit
	meter.custom_minimum_size = size_px
	meter.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return meter


func set_value(amount: float) -> void:
	value = clampf(amount, 0.0, max_value)
	queue_redraw()


func preview(change: float) -> void:
	ghost = change
	queue_redraw()


func pulsing() -> bool:
	return value >= pulse_from


func _process(delta: float) -> void:
	if not is_zero_approx(ghost) or pulsing():
		_time += delta
		queue_redraw()


func _draw() -> void:
	var rect: Rect2 = Rect2(Vector2.ZERO, size)
	draw_rect(rect, Color(UiTokens.PAPER, 0.55))
	draw_rect(rect, CareerStyle.BORDER, false, 1.0)
	var share: float = value / max_value
	var color: Color = fill
	if pulsing():
		color = CareerStyle.ALERT.lerp(CareerStyle.ALERT.lightened(0.35), 0.5 + 0.5 * sin(_time * 6.0))
	draw_rect(Rect2(1, 1, (size.x - 2) * share, size.y - 2), color)
	if is_zero_approx(ghost):
		return
	var after: float = clampf(value + ghost, 0.0, max_value) / max_value
	var start: float = minf(share, after)
	var width: float = absf(after - share)
	var blink: float = 0.55 + 0.45 * sin(_time * 7.0)
	var ghost_color: Color = Color(1.0, 1.0, 1.0, 0.75 * blink) if ghost > 0.0 else Color(0.0, 0.0, 0.0, 0.6 * blink)
	draw_rect(Rect2(1 + (size.x - 2) * start, 1, (size.x - 2) * width, size.y - 2), ghost_color)
