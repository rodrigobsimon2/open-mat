class_name ScoreboardHud
extends Control
## UFC BJJ score desk: corner identity on the outside, then the clock and
## round on their own faces. Official scoring stays closed during the bout.

const TOP: float = 960.0
const HEIGHT: float = 58.0
const NAME_WIDTH: float = 424.0
const CENTER_WIDTH: float = 340.0
const GAP: float = 4.0
const TAG_WIDTH: float = 300.0
## Height of the clock digits' row; the phase word takes the rest of the plate.
const CLOCK_ROW: float = 40.0
## A 14 px line of the broadcast font is 23 px tall.
const WORD_ROW: float = 24.0
const TAG_HEIGHT: float = 34.0
const CANVAS_WIDTH: float = 1920.0

## Clock digits use a separate label from the phase and round.
var headline: Label
var phase_label: Label
## Judges' cards line (open scoring only).
var detail: Label
var tag: Label
var round_label: Label
var red_name: Label
var blue_name: Label
var red_flag: TextureRect
var blue_flag: TextureRect
var round_pips: Control
var _rounds: int = 3
var _round: int = 1
var _tag_panel: ColorRect
var _weight_class: String = ""


static func left_edge() -> float:
	return (CANVAS_WIDTH - (NAME_WIDTH * 2.0 + CENTER_WIDTH + GAP * 2.0)) * 0.5


static func name_panel_rect(red_side: bool) -> Rect2:
	## Red corner on the left, blue on the right (broadcast convention).
	var x: float = left_edge() if red_side else left_edge() + NAME_WIDTH + CENTER_WIDTH + GAP * 2.0
	return Rect2(x, TOP, NAME_WIDTH, HEIGHT)


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	_build_name_panel(true)
	_build_name_panel(false)
	_build_center()
	_build_tag()
	detail = BroadcastStyle.label("", 18, Color.WHITE)
	detail.position = Vector2(left_edge(), TOP - 52.0)
	detail.size = Vector2(CANVAS_WIDTH - left_edge() * 2.0, 26.0)
	detail.add_theme_color_override("font_outline_color", Color.BLACK)
	detail.add_theme_constant_override("outline_size", 5)
	add_child(detail)
	set_fighters("RED CORNER", "", "BLUE CORNER", "", "")


func _build_name_panel(red_side: bool) -> void:
	var rect: Rect2 = name_panel_rect(red_side)
	var panel: ColorRect = BroadcastStyle.plate(self, rect, BroadcastStyle.DESK)
	var accent: Color = BroadcastStyle.EDGE_RED if red_side else BroadcastStyle.EDGE_BLUE
	var edge: float = 0.0 if red_side else rect.size.x - 6.0
	BroadcastStyle.plate(panel, Rect2(edge, 0, 6, HEIGHT), accent)
	BroadcastStyle.plate(panel, Rect2(0, HEIGHT - 2, rect.size.x, 2), BroadcastStyle.DESK_RIM)
	var flag: TextureRect = TextureRect.new()
	flag.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	flag.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	flag.size = Vector2(34.0, 24.0)
	flag.position = Vector2(34.0 if red_side else rect.size.x - 34.0 - 34.0, (HEIGHT - 24.0) * 0.5)
	panel.add_child(flag)
	var name: Label = BroadcastStyle.label("", 30, Color.WHITE)
	name.horizontal_alignment = (
		HORIZONTAL_ALIGNMENT_RIGHT if red_side else HORIZONTAL_ALIGNMENT_LEFT
	)
	name.position = Vector2(84.0 if red_side else 36.0, 0.0)
	name.size = Vector2(rect.size.x - 84.0 - 36.0, HEIGHT)
	name.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	panel.add_child(name)
	if red_side:
		red_flag = flag
		red_name = name
	else:
		blue_flag = flag
		blue_name = name


func _build_center() -> void:
	var rect: Rect2 = Rect2(left_edge() + NAME_WIDTH + GAP, TOP, CENTER_WIDTH, HEIGHT)
	var panel: ColorRect = BroadcastStyle.plate(self, rect, BroadcastStyle.DESK)
	var logo: TextureRect = TextureRect.new()
	logo.texture = load(BroadcastStyle.LOGO) as Texture2D
	logo.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	logo.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	logo.position = Vector2(11, 11)
	logo.size = Vector2(88, 36)
	panel.add_child(logo)
	_build_clock(panel)
	var box: ColorRect = BroadcastStyle.plate(panel, Rect2(240, 0, 100, HEIGHT), BroadcastStyle.DESK)
	BroadcastStyle.plate(box, Rect2(16, 42, 68, 2), BroadcastStyle.DESK_RIM)
	round_label = BroadcastStyle.label("R1", 25, BroadcastStyle.READOUT, true)
	round_label.size = Vector2(box.size.x, 41)
	box.add_child(round_label)
	round_pips = Control.new()
	round_pips.position = Vector2(16, 48)
	round_pips.size = Vector2(68, 4)
	round_pips.draw.connect(_draw_pips)
	box.add_child(round_pips)


func _build_clock(parent: Control) -> void:
	var dial: ColorRect = BroadcastStyle.plate(parent, Rect2(100, 0, 140, HEIGHT), BroadcastStyle.CLOCK_PAPER)
	var rule: ColorRect = BroadcastStyle.plate(dial, Rect2(0, 0, 4, HEIGHT), BroadcastStyle.DESK_RIM)
	rule.name = "ClockEdge"
	# The word under the clock stays inside the plate (operator 13/12/2026: "no 'final' o
	# texto fica lá pra baixo": a 17 px line in a 17 px box at y 40 hung out of the 58 px
	# plate). At the end the plate reads FINAL alone, in the middle.
	headline = BroadcastStyle.label("5:00", 36, BroadcastStyle.CLOCK_INK, true)
	headline.position = Vector2(4, -2)
	headline.size = Vector2(132, CLOCK_ROW)
	dial.add_child(headline)
	phase_label = BroadcastStyle.label("", 14, BroadcastStyle.CLOCK_INK)
	phase_label.position = Vector2(4, HEIGHT - WORD_ROW)
	phase_label.size = Vector2(132, WORD_ROW)
	dial.add_child(phase_label)


func _draw_pips() -> void:
	var step: float = round_pips.size.x / maxi(_rounds, 1)
	for index: int in range(_rounds):
		var ink: Color = BroadcastStyle.READOUT if index < _round else BroadcastStyle.DESK_RIM
		round_pips.draw_rect(Rect2(index * step, 0, step - 3.0, round_pips.size.y), ink)


func _build_tag() -> void:
	var rect: Rect2 = Rect2((CANVAS_WIDTH - TAG_WIDTH) * 0.5, TOP + HEIGHT + 4, TAG_WIDTH, TAG_HEIGHT)
	_tag_panel = BroadcastStyle.plate(self, rect, BroadcastStyle.DESK)
	tag = BroadcastStyle.label("", 20, BroadcastStyle.READOUT)
	tag.size = rect.size
	_tag_panel.add_child(tag)


func set_fighters(
	red: String, red_country: String, blue: String, blue_country: String, weight_class: String
) -> void:
	red_name.text = red.to_upper()
	blue_name.text = blue.to_upper()
	red_flag.texture = BroadcastStyle.flag(red_country)
	blue_flag.texture = BroadcastStyle.flag(blue_country)
	_weight_class = LocalText.division(weight_class)
	tag.text = _weight_class


func refresh(director: BoutDirector) -> void:
	if director == null or headline == null:
		return
	var arena: GrapplingArena = director.arena
	if arena != null and red_name.text != arena.red_name.to_upper():
		set_fighters(
			arena.red_name,
			arena.red_country,
			arena.blue_name,
			arena.blue_country,
			arena.weight_class
		)
	_rounds = director.rules.rounds
	_round = director.round_number
	round_pips.queue_redraw()
	headline.text = director.clock_text()
	phase_label.text = LocalText.message("Round")
	match director.phase:
		BoutDirector.Phase.ROUND:
			round_label.text = "R%d" % director.round_number
		BoutDirector.Phase.CHAMPIONSHIP:
			phase_label.text = LocalText.message("Overtime")
			round_label.text = "CR"
		BoutDirector.Phase.REST, BoutDirector.Phase.CHAMPIONSHIP_REST:
			phase_label.text = LocalText.message("Interval")
		BoutDirector.Phase.OVER:
			headline.text = LocalText.message("Final").to_upper()
			phase_label.text = ""
	headline.size.y = HEIGHT + 2.0 if director.phase == BoutDirector.Phase.OVER else CLOCK_ROW
	tag.text = result_tag(director) if director.phase == BoutDirector.Phase.OVER else _weight_class
	_tag_panel.size.x = maxf(TAG_WIDTH, tag.get_minimum_size().x + 40.0)
	_tag_panel.position.x = (
		left_edge() + NAME_WIDTH + GAP + CENTER_WIDTH * 0.5 - _tag_panel.size.x * 0.5
	)
	tag.size = _tag_panel.size
	## Closed scoring: no cards on screen during the bout; the result tag reads
	## the totals at the end (BoutDirector.result_text).
	var resting: bool = (
		director.phase == BoutDirector.Phase.REST
		or director.phase == BoutDirector.Phase.CHAMPIONSHIP_REST
	)
	detail.text = director.last_cards_text() if resting and director.rules.open_scoring else ""


func result_tag(director: BoutDirector) -> String:
	## Result line with the fighters' names instead of BLUE/RED.
	var text: String = director.result_text()
	var arena: GrapplingArena = director.arena
	if arena == null:
		return text
	text = text.replace("BLUE", "\u0001").replace("RED", "\u0002")
	return text.replace("\u0001", arena.blue_name.to_upper()).replace(
		"\u0002", arena.red_name.to_upper()
	)
