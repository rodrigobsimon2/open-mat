class_name ScoreboardHud
extends Control
## Bottom-of-screen bout graphic in the UFC BJJ broadcast layout (operator
## reference, 27/11/2026): red corner panel (flag + name) on the left, the
## UFC BJJ logo, clock and round box in the middle, blue corner on the right,
## and the red weight-class tag under the clock, which reads the result at the
## end. Judges' cards appear (detail line) only during rests with open scoring;
## UFC BJJ scoring is closed. Layout in the 1920x1080 canvas (stretch mode
## canvas_items). Stamina bars sit just above the name panels (StaminaHud).
## Example: hud.refresh(director)

## Bottom of the screen (operator 27/11/2026): panels, then the tag below them.
const TOP: float = 1080.0 - 46.0 - 34.0 - 8.0 - 26.0
const HEIGHT: float = 46.0
const NAME_WIDTH: float = 490.0
const CENTER_WIDTH: float = 410.0
const GAP: float = 16.0
const TAG_WIDTH: float = 300.0
const TAG_HEIGHT: float = 34.0
const CANVAS_WIDTH: float = 1920.0

## Clock text ("04:56", "REST 0:45" or the result headline).
var headline: Label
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
var _tag_panel: BroadcastPanel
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
	var panel: BroadcastPanel = BroadcastPanel.new()
	panel.stripe = BroadcastStyle.RED if red_side else BroadcastStyle.BLUE
	panel.shade = BroadcastStyle.RED_SHADE if red_side else BroadcastStyle.BLUE_SHADE
	panel.stripe_left = red_side
	panel.position = rect.position
	panel.size = rect.size
	add_child(panel)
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
	name.clip_text = true
	panel.add_child(name)
	if red_side:
		red_flag = flag
		red_name = name
	else:
		blue_flag = flag
		blue_name = name


func _build_center() -> void:
	var panel: BroadcastPanel = BroadcastPanel.new()
	panel.position = Vector2(left_edge() + NAME_WIDTH + GAP, TOP)
	panel.size = Vector2(CENTER_WIDTH, HEIGHT)
	add_child(panel)
	var logo: TextureRect = TextureRect.new()
	logo.texture = load(BroadcastStyle.LOGO) as Texture2D
	logo.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	logo.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	logo.position = Vector2(26.0, 9.0)
	logo.size = Vector2(130.0, HEIGHT - 18.0)
	panel.add_child(logo)
	headline = BroadcastStyle.label("", 32, Color.WHITE, true)
	headline.position = Vector2(166.0, 0.0)
	headline.size = Vector2(150.0, HEIGHT)
	panel.add_child(headline)
	var box: ColorRect = ColorRect.new()
	box.color = BroadcastStyle.ROUND_BOX
	box.position = Vector2(326.0, 8.0)
	box.size = Vector2(40.0, HEIGHT - 16.0)
	panel.add_child(box)
	round_label = BroadcastStyle.label("R1", 20, BroadcastStyle.ROUND_TEXT, true)
	round_label.size = box.size
	box.add_child(round_label)
	round_pips = Control.new()
	round_pips.position = Vector2(372.0, 8.0)
	round_pips.size = Vector2(24.0, HEIGHT - 16.0)
	round_pips.draw.connect(_draw_pips)
	panel.add_child(round_pips)


func _draw_pips() -> void:
	## One thin bar per round still to come.
	for index: int in range(maxi(0, _rounds - _round)):
		round_pips.draw_rect(
			Rect2(index * 8.0, 0.0, 4.0, round_pips.size.y), BroadcastStyle.ROUND_PIP
		)


func _build_tag() -> void:
	var panel: BroadcastPanel = BroadcastPanel.new()
	panel.fill = Color(BroadcastStyle.RED, 0.92)
	var center_x: float = left_edge() + NAME_WIDTH + GAP + CENTER_WIDTH * 0.5
	panel.position = Vector2(center_x - TAG_WIDTH * 0.5, TOP + HEIGHT + 8.0)
	panel.size = Vector2(TAG_WIDTH, TAG_HEIGHT)
	add_child(panel)
	tag = BroadcastStyle.label("", 18, Color.WHITE)
	tag.size = panel.size
	panel.add_child(tag)
	_tag_panel = panel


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
	match director.phase:
		BoutDirector.Phase.ROUND:
			headline.text = director.clock_text()
			round_label.text = "R%d" % director.round_number
		BoutDirector.Phase.CHAMPIONSHIP:
			headline.text = director.clock_text()
			round_label.text = "CR"
		BoutDirector.Phase.REST, BoutDirector.Phase.CHAMPIONSHIP_REST:
			headline.text = LocalText.message("REST %s") % director.clock_text()
		BoutDirector.Phase.OVER:
			headline.text = "FINAL"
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
