class_name GestureToast
extends Control
## What the gesture chosen after the bout was worth, said the moment it is chosen: a
## desk plate with the gesture's icon, its name and the followers and rapport it moved,
## which fades in under the prompt and out by itself (operator 24/12/2026: "remova ele
## coloque um fade com ícone na hora no final da luta do que eu escolho fazer, e tá só um
## texto branco"; it was a white line left in the corner of the warm-up).
## Example: GestureToast.show_on(layer, "clap", 50, 10, true)

const TOAST_SIZE: Vector2 = Vector2(520.0, 76.0)
const TOP: float = 188.0
const ICON_PX: float = 56.0
const ICONS: Dictionary = {"shake": "gesture_shake", "clap": "gesture_clap", "rally": "gesture_rally"}
const TITLES: Dictionary = {"shake": "HANDSHAKE", "clap": "APPLAUSE", "rally": "CROWD RALLY"}
const IN_SEC: float = 0.25
const HOLD_SEC: float = 2.8
const OUT_SEC: float = 0.6
const RISE_PX: float = 14.0
const UP: Color = Color("#8bd170")

var title: Label
var worth: Label
var rapport: Label


static func show_on(layer: Node, gesture: String, fans: int, warmth: int, with_rival: bool) -> GestureToast:
	## `with_rival`: the opponent is someone of the circuit, so the rapport is said too.
	if not TITLES.has(gesture):
		return null
	var toast := GestureToast.new()
	layer.add_child(toast)
	toast._fill(gesture, fans, warmth, with_rival)
	toast._play()
	return toast


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	size = TOAST_SIZE
	position = Vector2((1920.0 - TOAST_SIZE.x) * 0.5, TOP)
	BroadcastStyle.plate(self, Rect2(Vector2.ZERO, TOAST_SIZE), Color(BroadcastStyle.DESK, 0.94))
	BroadcastStyle.plate(self, Rect2(0.0, 0.0, 4.0, TOAST_SIZE.y), BroadcastStyle.CLOCK_PAPER)
	BroadcastStyle.plate(self, Rect2(0.0, TOAST_SIZE.y - 2.0, TOAST_SIZE.x, 2.0), BroadcastStyle.DESK_RIM)
	title = _line(22, BroadcastStyle.CLOCK_PAPER, Vector2(88.0, 9.0), TOAST_SIZE.x - 100.0)
	worth = _line(20, UP, Vector2(88.0, 40.0), 200.0)
	rapport = _line(20, UP, Vector2(292.0, 40.0), 216.0)


func _line(font_px: int, tint: Color, at: Vector2, width: float) -> Label:
	var label: Label = BroadcastStyle.label("", font_px, tint, true)
	label.position = at
	label.size = Vector2(width, 28.0)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	label.clip_text = true
	add_child(label)
	return label


func _fill(gesture: String, fans: int, warmth: int, with_rival: bool) -> void:
	var icon := TextureRect.new()
	icon.texture = CareerIcons.texture(str(ICONS[gesture]), ICON_PX)
	icon.position = Vector2(18.0, (TOAST_SIZE.y - ICON_PX) * 0.5)
	icon.size = Vector2(ICON_PX, ICON_PX)
	add_child(icon)
	title.text = LocalText.label(str(TITLES[gesture]))
	worth.text = LocalText.label("%s FOLLOWERS") % CareerStyle.signed(fans)
	rapport.visible = with_rival
	rapport.text = LocalText.label("%s RAPPORT") % CareerStyle.signed(warmth)
	rapport.add_theme_color_override("font_color", UP if warmth >= 0 else BroadcastStyle.EDGE_RED)


func _play() -> void:
	var still: bool = GamePreferences.reduce_motion
	var tween: Tween = create_tween()
	if not still:
		modulate.a = 0.0
		position.y = TOP + RISE_PX
		tween.set_parallel().tween_property(self, "modulate:a", 1.0, IN_SEC)
		tween.tween_property(self, "position:y", TOP, IN_SEC).set_trans(Tween.TRANS_CUBIC).set_ease(Tween.EASE_OUT)
		tween.set_parallel(false)
	tween.tween_interval(HOLD_SEC)
	tween.tween_property(self, "modulate:a", 0.0, 0.0 if still else OUT_SEC)
	tween.tween_callback(queue_free)
