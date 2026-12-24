class_name PerformanceBar
extends Control
## The player's grade while he fights, in the corner where the stream's watermark was
## (operator 24/12/2026: "aquele tooltip de performance pode sair e virar um resumo tipo
## no 2K, ele vai ficar no lugar de onde fica a logo da transmissão [...] UI/UX friendly
## com transições suaves"): a meter, the letter on a plate and four numbers (positions
## won, submissions tried, defenses, share of his moves that landed). PerformanceMeter
## gives every number; this only shows them. The meter slides, the letter pulses when it
## changes and the last move is named for a moment; with Reduce motion they just change.
## Career bouts only. After the bout the warm-up shows it once more with what the grade
## paid (settle), and it fades by itself.
## Example: bar.refresh(arena.bout_stats, false, false, "")

const BAR_SIZE: Vector2 = Vector2(396.0, 64.0)
const CORNER: Vector2 = Vector2(1920.0 - 48.0 - 396.0, 32.0)
const METER: Rect2 = Rect2(12.0, 30.0, 130.0, 8.0)
const PLATE_X: float = 154.0
const FIGURE_X: float = 222.0
const FIGURE_WIDTH: float = 42.0
const SLIDE_SEC: float = 0.25
const MOVE_SEC: float = 1.6
const SETTLED_SEC: float = 8.0
const FADE_SEC: float = 0.6
const CAPTIONS: PackedStringArray = ["POS", "SUB", "DEF", "%"]
## The move named under the meter, by BoutStats tag ("block" = a move of his stopped).
const MOVES: Dictionary = {
	RouteTags.TAKEDOWN: "TAKEDOWN", RouteTags.PASS: "GUARD PASS", RouteTags.SWEEP: "SWEEP",
	RouteTags.BACK_TAKE: "BACK TAKE", RouteTags.ADVANCE: "TOP ADVANCE", RouteTags.ESCAPE: "ESCAPED",
	RouteTags.GUARD_RECOVERY: "GUARD RECOVERY", RouteTags.GUARD_PULL: "GUARD PULL", "block": "BLOCKED",
}
const UP: Color = Color("#8bd170")
const DOWN: Color = BroadcastStyle.EDGE_RED

var value: float = PerformanceMeter.START
var letter: String = ""
var fill: ColorRect
var letter_label: Label
var move_label: Label
var figure_labels: Array[Label] = []
var _plate: ColorRect
var _seen: Dictionary = {}
var _slide: Tween
var _move_left: float = 0.0


static func wanted(arena: GrapplingArena) -> bool:
	## An official career bout: not the academy, not a lesson.
	return not arena.career_profile_path.is_empty() and not arena.training and not arena.practice


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	position = CORNER
	size = BAR_SIZE
	BroadcastStyle.plate(self, Rect2(Vector2.ZERO, BAR_SIZE), Color(BroadcastStyle.DESK, 0.92))
	BroadcastStyle.plate(self, Rect2(0.0, BAR_SIZE.y - 2.0, BAR_SIZE.x, 2.0), BroadcastStyle.DESK_RIM)
	_caption(LocalText.label("PERFORMANCE"), Rect2(METER.position.x, 8.0, METER.size.x, 18.0), HORIZONTAL_ALIGNMENT_LEFT)
	BroadcastStyle.plate(self, METER, BroadcastStyle.DESK_RIM)
	fill = BroadcastStyle.plate(self, Rect2(METER.position, Vector2(_width(value), METER.size.y)), BroadcastStyle.CLOCK_PAPER)
	move_label = _caption("", Rect2(METER.position.x, 42.0, METER.size.x, 18.0), HORIZONTAL_ALIGNMENT_LEFT)
	_build_plate()
	for index: int in CAPTIONS.size():
		var x: float = FIGURE_X + FIGURE_WIDTH * index
		var figure: Label = BroadcastStyle.label("0", 24, Color.WHITE, true)
		figure.position = Vector2(x, 8.0)
		figure.size = Vector2(FIGURE_WIDTH, 30.0)
		add_child(figure)
		figure_labels.append(figure)
		_caption(LocalText.label(CAPTIONS[index]), Rect2(x, 40.0, FIGURE_WIDTH, 18.0), HORIZONTAL_ALIGNMENT_CENTER)
	_show_letter(PerformanceMeter.letter(value), false)


func _build_plate() -> void:
	_plate = BroadcastStyle.plate(self, Rect2(PLATE_X, 6.0, 56.0, BAR_SIZE.y - 12.0), BroadcastStyle.CLOCK_PAPER)
	_plate.pivot_offset = _plate.size * 0.5
	letter_label = BroadcastStyle.label("", 32, BroadcastStyle.CLOCK_INK, true)
	letter_label.size = _plate.size
	_plate.add_child(letter_label)


func _caption(text: String, rect: Rect2, align: HorizontalAlignment) -> Label:
	var label: Label = BroadcastStyle.label(text, 13, BroadcastStyle.READOUT, true)
	label.position = rect.position
	label.size = rect.size
	label.horizontal_alignment = align
	label.clip_text = true
	add_child(label)
	return label


static func _width(score: float) -> float:
	return METER.size.x * clampf(score / 100.0, 0.0, 1.0)


func refresh(stats: BoutStats, finished: bool, won: bool, method: String) -> void:
	## Once a tick: the running grade, or the final one with the bout over.
	var score: float = PerformanceMeter.final_score(stats, 0, won, method) if finished else PerformanceMeter.score(stats, 0)
	var moved: String = PerformanceMeter.last_move(stats, _seen)
	if not is_equal_approx(score, value):
		_name_move(moved, score > value)
		_slide_to(score)
	var figures: PackedInt32Array = PerformanceMeter.figures(stats, 0)
	for index: int in figure_labels.size():
		figure_labels[index].text = str(figures[index])
	_move_left -= get_physics_process_delta_time()
	move_label.modulate.a = clampf(_move_left / FADE_SEC, 0.0, 1.0)


func _slide_to(score: float) -> void:
	value = score
	if _slide != null:
		_slide.kill()
	if GamePreferences.reduce_motion or not is_inside_tree():
		fill.size.x = _width(score)
	else:
		_slide = create_tween().set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_OUT)
		_slide.tween_property(fill, "size:x", _width(score), SLIDE_SEC)
	_show_letter(PerformanceMeter.letter(score), true)


func _show_letter(next: String, pulse: bool) -> void:
	if next == letter:
		return
	letter = next
	letter_label.text = next
	if pulse and not GamePreferences.reduce_motion and is_inside_tree():
		_plate.scale = Vector2(1.2, 1.2)
		create_tween().tween_property(_plate, "scale", Vector2.ONE, SLIDE_SEC)


func _name_move(tag: String, up: bool) -> void:
	if not MOVES.has(tag):
		return
	move_label.text = ("+ %s" if up else "- %s") % LocalText.label(MOVES[tag])
	move_label.add_theme_color_override("font_color", UP if up else DOWN)
	_move_left = MOVE_SEC


func settle(stats: BoutStats, score: float, paid: String) -> void:
	## The bout over, in the warm-up: the grade that paid and what it paid, then it fades.
	## Example: bar.settle(arena.bout_stats, 72.0, "+700 MC")
	refresh(stats, false, false, "")
	_slide_to(score)
	move_label.text = paid
	move_label.add_theme_color_override("font_color", UP)
	move_label.modulate.a = 1.0
	var fade: Tween = create_tween()
	fade.tween_interval(SETTLED_SEC)
	fade.tween_property(self, "modulate:a", 0.0, 0.0 if GamePreferences.reduce_motion else FADE_SEC)
