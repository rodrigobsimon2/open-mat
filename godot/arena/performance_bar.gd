class_name PerformanceBar
extends Control
## The player's grade while he fights, in the corner where the stream's watermark was
## (operator 24/12/2026: "aquele tooltip de performance pode sair e virar um resumo tipo
## no 2K"). Rebuilt around what a grappling bout is (operator 24/12/2026: "não está
## fluido", "eu não entendi também 'POS SUB DEF %'", "como deixar isso único para o
## grappling estamos imitando o basquete"): the letter, the grade's meter with the last
## thing that moved it, the position ladder with a marker on the rung he is on (from the
## back taken on the left to on the back on the right), and three numbers written out:
## control time, submission attacks that got close, defenses. PerformanceMeter gives every number; this
## only shows them. Everything glides every drawn frame; with Reduce motion it just
## changes. Career bouts only. After the bout the warm-up shows it once more with what the
## grade paid (settle), and it fades by itself.
## Example: bar.refresh(arena.bout_stats, false, false, "")

const BAR_SIZE: Vector2 = Vector2(640.0, 68.0)
const CORNER: Vector2 = Vector2(1920.0 - 48.0 - 640.0, 32.0)
const PLATE: Rect2 = Rect2(8.0, 6.0, 56.0, 56.0)
const METER: Rect2 = Rect2(76.0, 30.0, 160.0, 8.0)
## The ladder: one pip a rung, -5 on the left.
const LADDER_X: float = 256.0
const PIP: Vector2 = Vector2(10.0, 8.0)
const PIP_STEP: float = 14.0
const RUNGS: int = 11
const FIGURE_X: float = 428.0
const FIGURE_WIDTH: float = 66.0
const CAPTIONS: PackedStringArray = ["CONTROL", "ATTACKS", "DEFENSES"]
## How fast the meter and the marker close on where they should be (1 / s).
const GLIDE: float = 7.0
## The line under the meter: in, held, out.
const MOVE_IN_SEC: float = 0.18
const MOVE_SEC: float = 2.2
const MOVE_OUT_SEC: float = 0.45
const FLASH_SEC: float = 0.5
const PULSE_SEC: float = 0.25
const SETTLED_SEC: float = 8.0
const FADE_SEC: float = 0.6
const UP: Color = Color("#8bd170")
const DOWN: Color = BroadcastStyle.EDGE_RED

var value: float = PerformanceMeter.START
var rung: int = 0
var letter: String = ""
var fill: ColorRect
var marker: ColorRect
var letter_label: Label
var move_label: Label
var rung_label: Label
var figure_labels: Array[Label] = []
var _plate: ColorRect
var _shown: float = PerformanceMeter.START
var _marker_at: float = 0.0
var _named: Dictionary = {}
var _move_age: float = INF
var _flash: PackedFloat32Array = [0.0, 0.0, 0.0]
var _pinned: bool = false


static func wanted(arena: GrapplingArena) -> bool:
	## An official career bout: not the academy, not a lesson.
	return not arena.career_profile_path.is_empty() and not arena.training and not arena.practice


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	position = CORNER
	size = BAR_SIZE
	BroadcastStyle.plate(self, Rect2(Vector2.ZERO, BAR_SIZE), Color(BroadcastStyle.DESK, 0.92))
	BroadcastStyle.plate(self, Rect2(0.0, BAR_SIZE.y - 2.0, BAR_SIZE.x, 2.0), BroadcastStyle.DESK_RIM)
	_build_plate()
	_caption(LocalText.label("PERFORMANCE"), Rect2(METER.position.x, 8.0, METER.size.x, 18.0), HORIZONTAL_ALIGNMENT_LEFT)
	BroadcastStyle.plate(self, METER, BroadcastStyle.DESK_RIM)
	fill = BroadcastStyle.plate(self, Rect2(METER.position, Vector2(_width(value), METER.size.y)), BroadcastStyle.CLOCK_PAPER)
	move_label = _caption("", Rect2(METER.position.x, 44.0, METER.size.x + 12.0, 18.0), HORIZONTAL_ALIGNMENT_LEFT)
	move_label.modulate.a = 0.0
	_build_ladder()
	for index: int in CAPTIONS.size():
		var x: float = FIGURE_X + FIGURE_WIDTH * index
		var figure: Label = BroadcastStyle.label("0", 22, Color.WHITE, true)
		figure.position = Vector2(x, 10.0)
		figure.size = Vector2(FIGURE_WIDTH, 28.0)
		add_child(figure)
		figure_labels.append(figure)
		_caption(LocalText.label(CAPTIONS[index]), Rect2(x, 44.0, FIGURE_WIDTH, 18.0), HORIZONTAL_ALIGNMENT_CENTER)
	_show_letter(PerformanceMeter.letter(value), false)
	_show_rung("NEUTRAL", "A")


func _build_plate() -> void:
	_plate = BroadcastStyle.plate(self, PLATE, BroadcastStyle.CLOCK_PAPER)
	_plate.pivot_offset = _plate.size * 0.5
	letter_label = BroadcastStyle.label("", 32, BroadcastStyle.CLOCK_INK, true)
	letter_label.size = _plate.size
	_plate.add_child(letter_label)


func _build_ladder() -> void:
	## Eleven pips, the middle one taller (even), and the marker over the rung he is on.
	var width: float = PIP_STEP * (RUNGS - 1) + PIP.x
	rung_label = _caption("", Rect2(METER.end.x + 6.0, 8.0, FIGURE_X - METER.end.x - 12.0, 18.0), HORIZONTAL_ALIGNMENT_CENTER)
	for index: int in RUNGS:
		var middle: bool = index == RUNGS >> 1
		var pip: Rect2 = Rect2(LADDER_X + PIP_STEP * index, METER.position.y - (2.0 if middle else 0.0), PIP.x, PIP.y + (4.0 if middle else 0.0))
		BroadcastStyle.plate(self, pip, BroadcastStyle.DESK_RIM)
	marker = BroadcastStyle.plate(self, Rect2(_marker_x(0.0), METER.position.y - 3.0, PIP.x, PIP.y + 6.0), BroadcastStyle.CLOCK_PAPER)
	_caption(LocalText.label("ON BOTTOM"), Rect2(LADDER_X, 44.0, width * 0.5, 18.0), HORIZONTAL_ALIGNMENT_LEFT).modulate.a = 0.7
	_caption(LocalText.label("ON TOP"), Rect2(LADDER_X + width * 0.5, 44.0, width * 0.5, 18.0), HORIZONTAL_ALIGNMENT_RIGHT).modulate.a = 0.7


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


static func _marker_x(at: float) -> float:
	return LADDER_X + PIP_STEP * (clampf(at, -5.0, 5.0) + 5.0)


static func clock_text(seconds: float) -> String:
	## Example: clock_text(84.4) -> "1:24"
	var whole: int = int(seconds)
	@warning_ignore("integer_division")
	return "%d:%02d" % [whole / 60, whole % 60]


func refresh(stats: BoutStats, finished: bool, won: bool, method: String) -> void:
	## Once a tick: where the grade, the ladder and the numbers should be. _process takes
	## them there.
	if _pinned:
		return
	var ledger: Array[Dictionary] = PerformanceMeter.ledger(stats, 0)
	value = PerformanceMeter.total(ledger, stats, 0)
	if finished:
		value = PerformanceMeter.with_result(value, won, method)
	_name_news(ledger)
	_show_letter(PerformanceMeter.letter(value), true)
	if not stats.path.is_empty():
		_show_rung(str(stats.path[-1]["state"]), str(stats.path[-1]["track"]))
	var figures: PackedStringArray = [
		clock_text(stats.control[0]), str(PerformanceMeter.threats(stats, 0)), str(PerformanceMeter.defenses(ledger)),
	]
	for index: int in figure_labels.size():
		if figure_labels[index].text != figures[index]:
			# The control clock runs all the time; only a count flashes when it changes.
			_flash[index] = FLASH_SEC if index > 0 else 0.0
			figure_labels[index].text = figures[index]
	if GamePreferences.reduce_motion or not is_inside_tree():
		_snap()


func _process(delta: float) -> void:
	if GamePreferences.reduce_motion:
		_snap()
		return
	var close: float = 1.0 - exp(-GLIDE * delta)
	_shown = lerpf(_shown, value, close)
	_marker_at = lerpf(_marker_at, float(rung), close)
	fill.size.x = _width(_shown)
	marker.position.x = _marker_x(_marker_at)
	_move_age += delta
	move_label.modulate.a = move_alpha(_move_age)
	move_label.position.x = METER.position.x + 10.0 * (1.0 - clampf(_move_age / MOVE_IN_SEC, 0.0, 1.0))
	for index: int in figure_labels.size():
		_flash[index] = maxf(0.0, _flash[index] - delta)
		figure_labels[index].modulate = Color.WHITE.lerp(BroadcastStyle.CLOCK_PAPER, _flash[index] / FLASH_SEC)


func _snap() -> void:
	_shown = value
	_marker_at = float(rung)
	fill.size.x = _width(value)
	marker.position.x = _marker_x(_marker_at)
	move_label.position.x = METER.position.x
	move_label.modulate.a = 1.0 if _move_age < MOVE_SEC else 0.0


static func move_alpha(age: float) -> float:
	## The line fades in, holds and fades out. Example: move_alpha(1.0) -> 1.0
	if age >= MOVE_SEC:
		return 0.0
	return minf(clampf(age / MOVE_IN_SEC, 0.0, 1.0), clampf((MOVE_SEC - age) / MOVE_OUT_SEC, 0.0, 1.0))


func _name_news(ledger: Array[Dictionary]) -> void:
	## Names the newest thing on the ledger that was not there a tick ago.
	var counts: Dictionary = {}
	var news: Dictionary = {}
	for entry: Dictionary in ledger:
		var name: String = entry["name"]
		counts[name] = int(counts.get(name, 0)) + 1
		if int(counts[name]) > int(_named.get(name, 0)):
			news = entry
	_named = counts
	if news.is_empty():
		return
	var up: bool = float(news["worth"]) > 0.0
	move_label.text = ("+ %s" if up else "- %s") % LocalText.label(str(news["name"]))
	move_label.add_theme_color_override("font_color", UP if up else DOWN)
	_move_age = 0.0


func _show_rung(state: String, blue_track: String) -> void:
	rung = PositionLadder.rung(state, blue_track)
	rung_label.text = LocalText.label(PositionLadder.title(state, blue_track))
	marker.color = UP if rung >= PositionLadder.DOMINANT else DOWN if rung <= -PositionLadder.DOMINANT else BroadcastStyle.CLOCK_PAPER


func _show_letter(next: String, pulse: bool) -> void:
	if next == letter:
		return
	letter = next
	letter_label.text = next
	if pulse and not GamePreferences.reduce_motion and is_inside_tree():
		_plate.scale = Vector2(1.2, 1.2)
		create_tween().set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_OUT).tween_property(_plate, "scale", Vector2.ONE, PULSE_SEC)


func settle(stats: BoutStats, score: float, paid: String) -> void:
	## The bout over, in the warm-up: the grade that paid and what it paid, then it fades.
	## Example: bar.settle(arena.bout_stats, 72.0, "+700 MC")
	refresh(stats, false, false, "")
	_pinned = true
	value = score
	_show_letter(PerformanceMeter.letter(score), false)
	move_label.text = paid
	move_label.add_theme_color_override("font_color", UP)
	_move_age = MOVE_IN_SEC
	set_process(false)
	_snap()
	var fade: Tween = create_tween()
	fade.tween_interval(SETTLED_SEC)
	fade.tween_property(self, "modulate:a", 0.0, 0.0 if GamePreferences.reduce_motion else FADE_SEC)
