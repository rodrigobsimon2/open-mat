class_name AdccScoreboardHud
extends Control
## Broadcast strip from the operator's ADCC reference. Red sits left and blue
## right. Small stacked cells show warnings (green) and deductions (red).

const LEFT: float = 185.0
const TOP: float = 976.0
const HEIGHT: float = 62.0
const NAME_WIDTH: float = 506.0
const CORNER_WIDTH: float = 600.0
const CLOCK_WIDTH: float = 324.0
const GAP: float = 8.0
const RED: Color = Color("#bf1730")
const BLUE: Color = Color("#1551ac")
const PLATE: Color = Color("#111214")
const LOGO: String = "res://assets/presentation/adcc-logo.png"


class CornerDisplay:
	var name_label: Label
	var flag: TextureRect
	var score: Label
	var warnings: Label
	var penalties: Label


var red: CornerDisplay
var blue: CornerDisplay
var clock_label: Label
var phase_label: Label
var call_label: Label
var count_bar: ProgressBar
var _call_serial: int = 0
var _call_time: float = 0.0


static func red_rect() -> Rect2:
	return Rect2(LEFT, TOP, NAME_WIDTH, HEIGHT)


static func blue_rect() -> Rect2:
	return Rect2(1920.0 - LEFT - NAME_WIDTH, TOP, NAME_WIDTH, HEIGHT)


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	red = _corner(red_rect(), RED, true)
	blue = _corner(blue_rect(), BLUE, false)
	var middle: Rect2 = Rect2(LEFT + CORNER_WIDTH + GAP, TOP, CLOCK_WIDTH, HEIGHT)
	_plate(middle, PLATE)
	_texture(load(LOGO) as Texture2D, Rect2(middle.position + Vector2(51, 8), Vector2(112, 46)))
	clock_label = _text(Rect2(middle.position + Vector2(168, 0), Vector2(140, HEIGHT)), 36)
	phase_label = _text(Rect2(middle.position - Vector2(0, 34), Vector2(CLOCK_WIDTH, 30)), 21)
	call_label = _text(Rect2(380, TOP - 79, 1160, 35), 24)
	count_bar = ProgressBar.new()
	count_bar.position = Vector2(LEFT, TOP + HEIGHT + 4.0)
	count_bar.size = Vector2(CORNER_WIDTH, 5.0)
	count_bar.max_value = AdccScoring.HOLD_SECONDS
	count_bar.show_percentage = false
	count_bar.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(count_bar)
	count_bar.hide()


func set_fighters(red_name: String, red_country: String, blue_name: String, blue_country: String) -> void:
	red.name_label.text = red_name.to_upper()
	blue.name_label.text = blue_name.to_upper()
	red.flag.texture = BroadcastStyle.flag(red_country)
	blue.flag.texture = BroadcastStyle.flag(blue_country)


func refresh(bout: BoutDirector, delta: float) -> void:
	if bout == null or bout.adcc == null:
		return
	var match_state: AdccMatch = bout.adcc
	_show_card(red, match_state.cards[1])
	_show_card(blue, match_state.cards[0])
	var remaining: int = ceili(bout.time_left)
	clock_label.text = "%02d:%02d" % [remaining / 60, remaining % 60]
	phase_label.text = ["NO POINTS", "NEGATIVE POINTS ONLY", "POINTS ACTIVE", "OVERTIME"][match_state.stage]
	if match_state.call_serial != _call_serial:
		_call_serial = match_state.call_serial
		_call_time = 2.5 if _call_serial > 0 else 0.0
	_call_time = maxf(0.0, _call_time - delta)
	call_label.text = match_state.last_call if _call_time > 0.0 else ""
	if bout.phase == BoutDirector.Phase.OVER:
		call_label.text = bout.result_text()
	count_bar.visible = match_state.pending_fighter >= 0 and bout.phase != BoutDirector.Phase.OVER
	count_bar.position.x = LEFT if match_state.pending_fighter == 1 else 1920.0 - LEFT - CORNER_WIDTH
	count_bar.value = match_state.pending_seconds


func _corner(rect: Rect2, accent: Color, left: bool) -> CornerDisplay:
	var corner: CornerDisplay = CornerDisplay.new()
	var x: float = rect.position.x
	var y: float = rect.position.y
	_plate(rect, accent.darkened(0.77).lerp(PLATE, 0.35))
	_plate(Rect2(x if left else rect.end.x - 7.0, y, 7, HEIGHT), accent)
	var name_x: float = x + 96.0
	corner.flag = _texture(null, Rect2(x + 37.0, y + 15.0, 48, 32))
	corner.name_label = _text(Rect2(name_x, y, NAME_WIDTH - 115.0, HEIGHT), 27)
	corner.name_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	corner.name_label.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	var score_x: float = rect.end.x + 28.0 if left else x - 94.0
	var small_x: float = rect.end.x if left else x - 28.0
	_plate(Rect2(score_x, y, 66, HEIGHT), accent)
	_plate(Rect2(small_x, y, 28, HEIGHT), PLATE)
	corner.score = _text(Rect2(score_x, y, 66, HEIGHT), 42)
	corner.warnings = _text(Rect2(small_x, y, 28, HEIGHT * 0.5), 18, Color("#8bd170"))
	corner.penalties = _text(Rect2(small_x, y + HEIGHT * 0.5, 28, HEIGHT * 0.5), 18, Color("#f36367"))
	return corner


static func _show_card(corner: CornerDisplay, card: AdccMatch.Card) -> void:
	corner.score.text = str(card.net())
	corner.warnings.text = str(card.warnings)
	corner.penalties.text = str(card.penalties)


func _plate(rect: Rect2, tint: Color) -> void:
	var panel: Panel = Panel.new()
	panel.position = rect.position
	panel.size = rect.size
	panel.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = tint
	style.set_corner_radius_all(5)
	panel.add_theme_stylebox_override("panel", style)
	add_child(panel)


func _text(rect: Rect2, size_px: int, tint: Color = Color.WHITE) -> Label:
	var label: Label = BroadcastStyle.label("", size_px, tint)
	label.position = rect.position
	label.size = rect.size
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(label)
	return label


func _texture(texture: Texture2D, rect: Rect2) -> TextureRect:
	var sprite: TextureRect = TextureRect.new()
	sprite.texture = texture
	sprite.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	sprite.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	sprite.position = rect.position
	sprite.size = rect.size
	sprite.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(sprite)
	return sprite
