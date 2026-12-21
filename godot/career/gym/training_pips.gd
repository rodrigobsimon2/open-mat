class_name TrainingPips
extends Control
## A row of marks, the first `done` of them filled: the repetitions of a drill or the
## exercises of a strength session, with no text (operator 17/12/2026: "muita poluição
## visual").
## Example: var pips: TrainingPips = TrainingPips.new(); pips.total = 3; pips.show_done(1)

const MARK_PX: float = 14.0
const GAP_PX: float = 8.0

var total: int = 3
var done: int = 0
## With marks, each one drawn is its own: 1 good (green), -1 bad (red with a slash); the rest
## of `total` stay empty. Example: pips.show_marks([1, -1, 1])
var marks: PackedInt32Array = []


func _init() -> void:
	custom_minimum_size = Vector2(0.0, MARK_PX)
	mouse_filter = Control.MOUSE_FILTER_IGNORE


func show_done(count: int) -> void:
	done = count
	queue_redraw()


func show_marks(list: PackedInt32Array) -> void:
	marks = list
	done = list.size()
	queue_redraw()


func _draw() -> void:
	for index: int in total:
		var box: Rect2 = Rect2(Vector2(index * (MARK_PX + GAP_PX), 0.0), Vector2(MARK_PX, MARK_PX))
		if index < marks.size() and marks[index] < 0:
			draw_rect(box, UiTokens.ERROR)
			draw_line(box.position, box.end, Color.BLACK, 2.0)
		elif index < done:
			draw_rect(box, UiTokens.SUCCESS if index < marks.size() else UiTokens.ACCENT)
		else:
			draw_rect(box, UiTokens.ACCENT_MUTED, false, 2.0)
