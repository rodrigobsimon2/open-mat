class_name ResultCard
extends CanvasLayer
## The winner's name and how he won, low on the picture while the referee lifts his arm; and the
## prompt that skips the scenes after the bout.
## Example: ResultCard.create(ceremony).announce("ANA SOUZA", "BR", "BY SUBMISSION  ·  1:12", true)

const FADE_SEC: float = 0.35
const PLACE: Rect2 = Rect2(120.0, 820.0, 760.0, 118.0)
const NAME_PX: int = 40
const DETAIL_PX: int = 20
const SKIP_PX: int = 17
## The prompt has a dark plate: it was lost on the light mat of the bowl.
const SKIP_PLACE: Rect2 = Rect2(1690.0, 1008.0, 150.0, 48.0)

var panel: BroadcastPanel
var skip: BroadcastPanel
var _name: Label
var _detail: Label
var _flag: TextureRect


static func create(parent: Node) -> ResultCard:
	var card: ResultCard = ResultCard.new()
	card.name = "ResultCard"
	card.layer = 6
	parent.add_child(card)
	return card


func _ready() -> void:
	panel = BroadcastPanel.new()
	panel.position = PLACE.position
	panel.size = PLACE.size
	add_child(panel)
	_flag = TextureRect.new()
	_flag.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	_flag.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	_flag.position = Vector2(36.0, 24.0)
	_flag.size = Vector2(54.0, 38.0)
	panel.add_child(_flag)
	_name = _line(NAME_PX, Rect2(108.0, 14.0, 620.0, 52.0), Color.WHITE)
	_detail = _line(DETAIL_PX, Rect2(36.0, 70.0, 690.0, 34.0), UiTokens.INK)
	skip = BroadcastPanel.new()
	skip.position = SKIP_PLACE.position
	skip.size = SKIP_PLACE.size
	add_child(skip)
	var prompt: RichTextLabel = PadGlyphs.rich(
		"✕  SKIP", SKIP_PX, UiTokens.INK, BroadcastStyle.font(true)
	)
	prompt.position = Vector2(26.0, 10.0)
	prompt.size = SKIP_PLACE.size - Vector2(30.0, 16.0)
	skip.add_child(prompt)
	clear()


func _line(size_px: int, place: Rect2, ink: Color) -> Label:
	var line: Label = BroadcastStyle.label("", size_px, ink, true)
	line.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	line.position = place.position
	line.size = place.size
	panel.add_child(line)
	return line


func announce(winner_name: String, country: String, how: String, red: bool) -> void:
	_name.text = winner_name.to_upper()
	_detail.text = how
	_flag.texture = BroadcastStyle.flag(country)
	panel.stripe = BroadcastStyle.RED if red else BroadcastStyle.BLUE
	panel.shade = BroadcastStyle.RED_SHADE if red else BroadcastStyle.BLUE_SHADE
	panel.queue_redraw()
	panel.modulate.a = 0.0
	panel.show()
	create_tween().tween_property(panel, "modulate:a", 1.0, FADE_SEC)


func clear() -> void:
	panel.hide()
	skip.hide()
