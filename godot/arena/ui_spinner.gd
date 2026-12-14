class_name UiSpinner
extends Control
## A turning arc while something loads (operator 13/12/2026: "step on the mat, pode por uma
## animação de loading tipo um spinning"). With Reduce motion the arc stands still.
## Example: row.add_child(UiSpinner.new(36.0))

const TURNS_PER_SEC: float = 1.1
const STROKE: float = 4.0
const ARC_SHARE: float = 0.3

## 0..1 of a turn.
var turn: float = 0.0


func _init(side: float = 36.0) -> void:
	custom_minimum_size = Vector2(side, side)
	mouse_filter = Control.MOUSE_FILTER_IGNORE


func _process(delta: float) -> void:
	if UiTokens.reduce_motion():
		return
	turn = fmod(turn + delta * TURNS_PER_SEC, 1.0)
	queue_redraw()


func _draw() -> void:
	var centre: Vector2 = size * 0.5
	var radius: float = minf(size.x, size.y) * 0.5 - STROKE
	draw_arc(centre, radius, 0.0, TAU, 48, UiTokens.RULE, STROKE, true)
	draw_arc(centre, radius, turn * TAU, (turn + ARC_SHARE) * TAU, 24, UiTokens.ACCENT, STROKE, true)
