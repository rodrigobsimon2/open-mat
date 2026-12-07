class_name AdccScoreboardHud
extends Control
## Broadcast strip from the operator's ADCC reference. Red sits left and blue
## right. Small stacked cells show warnings (green) and deductions (red).
## Referee calls and the result sit on a plate above the strip, led by the
## fighter's name and a bar in their corner colour; the stage reads on a tab
## over the clock (operator, 30/11/2026: the bare text over the mat was messy).

const LEFT: float = 185.0
const TOP: float = 976.0
const HEIGHT: float = 62.0
const NAME_WIDTH: float = 506.0
const CORNER_WIDTH: float = 600.0
const CLOCK_WIDTH: float = 324.0
const GAP: float = 8.0
const RED: Color = Color("#bf1730")
const BLUE: Color = Color("#1551ac")
const PLATE: Color = BroadcastStyle.DESK
const LOGO: String = "res://assets/presentation/adcc-logo.png"
const STAGE_TEXT: PackedStringArray = [
	"NO POINTS", "NEGATIVE POINTS ONLY", "POINTS ACTIVE", "OVERTIME"
]
const TAB_HEIGHT: float = 30.0
const CALL_HEIGHT: float = 46.0
const CALL_FONT: int = 24
const CALL_PAD: float = 28.0
const CALL_ACCENT: float = 7.0
const CALL_SECONDS: float = 2.5
const NEUTRAL_ACCENT: Color = Color(1, 1, 1, 0.55)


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
var call_plate: Panel
var call_accent: ColorRect
var count_bar: ProgressBar
## Upper-case names by fighter index (0 blue, 1 red) for calls and the result.
var names: PackedStringArray = ["BLUE", "RED"]
var _call_serial: int = 0
var _call_time: float = 0.0
var _call_center_x: float = 960.0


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
	_texture(load(LOGO) as Texture2D, Rect2(middle.position + Vector2(30, 8), Vector2(112, 46)))
	var dial: ColorRect = BroadcastStyle.plate(self, Rect2(middle.position + Vector2(162, 0), Vector2(162, HEIGHT)), BroadcastStyle.CLOCK_PAPER)
	BroadcastStyle.mark(dial, BroadcastStyle.Mark.CLOCK, Vector2(13, 19), BroadcastStyle.CLOCK_INK)
	clock_label = _text(Rect2(dial.position + Vector2(36, 0), Vector2(122, HEIGHT)), 40, BroadcastStyle.CLOCK_INK)
	var tab: Rect2 = Rect2(
		middle.position - Vector2(0, TAB_HEIGHT + 4.0), Vector2(CLOCK_WIDTH, TAB_HEIGHT)
	)
	_plate(tab, BroadcastStyle.DESK_RIM)
	phase_label = _text(tab, 19, BroadcastStyle.READOUT)
	_build_call(middle.get_center().x, tab.position.y - 10.0 - CALL_HEIGHT)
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
	names = PackedStringArray([blue_name.to_upper(), red_name.to_upper()])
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
	var over: bool = bout.phase == BoutDirector.Phase.OVER
	phase_label.text = "FINAL" if over else LocalText.message(STAGE_TEXT[match_state.stage])
	if match_state.call_serial != _call_serial:
		_call_serial = match_state.call_serial
		_call_time = CALL_SECONDS if _call_serial > 0 else 0.0
	_call_time = maxf(0.0, _call_time - delta)
	if over:
		show_call(result_line(bout, names), int(bout.result.get("winner", -1)))
	elif _call_time > 0.0:
		var who: int = match_state.last_call_fighter
		var text: String = match_state.last_call
		show_call(text if who < 0 else "%s   %s" % [names[who], text], who)
	else:
		show_call("", -1)
	count_bar.visible = match_state.pending_fighter >= 0 and bout.phase != BoutDirector.Phase.OVER
	count_bar.position.x = LEFT if match_state.pending_fighter == 1 else 1920.0 - LEFT - CORNER_WIDTH
	count_bar.value = match_state.pending_seconds


## "LINDQVIST WINS BY SUBMISSION  ·  0:31": names, not corners, and no round
## number (ADCC has one regulation period; overtimes are counted).
static func result_line(bout: BoutDirector, fighter_names: PackedStringArray) -> String:
	if bout.result.is_empty():
		return ""
	var winner: int = int(bout.result["winner"])
	if winner < 0:
		return "DRAW"
	var line: String = LocalText.message("%s WINS") % fighter_names[winner]
	match str(bout.result["kind"]):
		"submission":
			var at: int = int(bout.result.get("time", 0.0))
			var overtime: int = int(bout.result["round"]) - bout.rules.rounds
			var period: String = LocalText.message("OVERTIME %d  ") % overtime if overtime > 0 else ""
			return LocalText.message("%s BY SUBMISSION  ·  %s%d:%02d") % [line, period, at / 60, at % 60]
		"points":
			var cards: Array[AdccMatch.Card] = bout.adcc.cards
			return LocalText.message("%s ON POINTS  ·  %d–%d") % [line, cards[winner].net(), cards[1 - winner].net()]
		"referee":
			return LocalText.message("%s BY REFEREE DECISION") % line
		"dq":
			return LocalText.message("%s BY DISQUALIFICATION") % line
	return LocalText.message("%s BY %s") % [line, str(bout.result["kind"]).to_upper()]


func show_call(text: String, who: int) -> void:
	## Plate sized to the text, centred over the clock; hidden when empty.
	call_plate.visible = not text.is_empty()
	if text.is_empty():
		return
	call_label.text = text
	var font: Font = call_label.get_theme_font("font")
	var width: float = font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, CALL_FONT).x
	width = minf(width + CALL_PAD * 2.0 + CALL_ACCENT, 1500.0)
	call_plate.position.x = _call_center_x - width * 0.5
	call_plate.size.x = width
	call_label.size.x = width - CALL_ACCENT
	var accent: Color = BLUE if who == 0 else (RED if who == 1 else NEUTRAL_ACCENT)
	call_accent.color = accent.lightened(0.15) if who >= 0 else accent


func _build_call(center_x: float, top: float) -> void:
	call_plate = _plate(Rect2(center_x - 200.0, top, 400.0, CALL_HEIGHT), Color(PLATE, 0.94))
	_call_center_x = center_x
	call_accent = ColorRect.new()
	call_accent.size = Vector2(CALL_ACCENT, CALL_HEIGHT)
	call_accent.mouse_filter = Control.MOUSE_FILTER_IGNORE
	call_plate.add_child(call_accent)
	call_label = BroadcastStyle.label("", CALL_FONT, Color.WHITE, true)
	call_label.position = Vector2(CALL_ACCENT, 0.0)
	call_label.size = Vector2(400.0 - CALL_ACCENT, CALL_HEIGHT)
	call_plate.add_child(call_label)
	call_plate.hide()


func _corner(rect: Rect2, accent: Color, left: bool) -> CornerDisplay:
	var corner: CornerDisplay = CornerDisplay.new()
	var x: float = rect.position.x
	var y: float = rect.position.y
	_plate(rect, PLATE)
	_plate(Rect2(x if left else rect.end.x - 7.0, y, 7, HEIGHT), accent)
	var name_x: float = x + 96.0
	corner.flag = _texture(null, Rect2(x + 37.0, y + 15.0, 48, 32))
	corner.name_label = _text(Rect2(name_x, y, NAME_WIDTH - 115.0, HEIGHT), 27)
	corner.name_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	corner.name_label.text_overrun_behavior = TextServer.OVERRUN_TRIM_ELLIPSIS
	var score_x: float = rect.end.x + 28.0 if left else x - 94.0
	var small_x: float = rect.end.x if left else x - 28.0
	_plate(Rect2(score_x, y, 66, HEIGHT), BroadcastStyle.DESK_RIM)
	_plate(Rect2(small_x, y, 28, HEIGHT), PLATE)
	corner.score = _text(Rect2(score_x, y, 66, HEIGHT), 42)
	corner.warnings = _text(Rect2(small_x, y, 28, HEIGHT * 0.5), 18, Color("#8bd170"))
	corner.penalties = _text(Rect2(small_x, y + HEIGHT * 0.5, 28, HEIGHT * 0.5), 18, Color("#f36367"))
	return corner


static func _show_card(corner: CornerDisplay, card: AdccMatch.Card) -> void:
	corner.score.text = str(card.net())
	corner.warnings.text = str(card.warnings)
	corner.penalties.text = str(card.penalties)


func _plate(rect: Rect2, tint: Color) -> Panel:
	var panel: Panel = Panel.new()
	panel.position = rect.position
	panel.size = rect.size
	panel.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = tint
	style.set_corner_radius_all(5)
	panel.add_theme_stylebox_override("panel", style)
	add_child(panel)
	return panel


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
