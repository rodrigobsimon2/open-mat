class_name StaminaHud
extends Control
## Exactly two fighter stamina bars (original S_barSub artwork), drawn as thin
## strips above the broadcast name panels (ScoreboardHud.name_panel_rect): red
## corner on the left, blue on the right. Ratings remain gameplay-only.

const BAR_HEIGHT: float = 9.0
const BAR_GAP: float = 5.0

var blue_bar: StaminaBar
var red_bar: StaminaBar


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	blue_bar = _make_bar(false, BroadcastStyle.BLUE.lightened(0.25), "right_S_barSub.dds")
	red_bar = _make_bar(true, BroadcastStyle.RED.lightened(0.15), "left_S_barSub.dds")


func place(red_rect: Rect2, blue_rect: Rect2, flat: bool = false) -> void:
	## Moves the bars above other name panels (IbjjfScoreboardHud puts blue left).
	## `flat`: square bars filling the rect exactly (the IBJJF strip is square).
	for pair: Array in [[red_bar, red_rect], [blue_bar, blue_rect]]:
		var bar: StaminaBar = pair[0]
		var panel: Rect2 = pair[1]
		var inset: float = 0.0 if flat else 10.0
		bar.flat = flat
		bar.position = Vector2(panel.position.x + inset, panel.position.y - BAR_GAP - BAR_HEIGHT)
		bar.size = Vector2(panel.size.x - inset * 2.0, BAR_HEIGHT)
		bar.reversed = panel.get_center().x > 960.0  # drains toward the centre
		bar.queue_redraw()


func refresh(blue_pool: StaminaPool, red_pool: StaminaPool) -> void:
	blue_bar.show_pool(blue_pool)
	red_bar.show_pool(red_pool)


func _make_bar(red_side: bool, tint: Color, filename: String) -> StaminaBar:
	## The left (red) bar drains toward the centre from the outside, like the
	## original left bar; the right (blue) one is mirrored.
	var bar: StaminaBar = StaminaBar.new()
	add_child(bar)
	var panel: Rect2 = ScoreboardHud.name_panel_rect(red_side)
	bar.position = Vector2(panel.position.x + 10.0, panel.position.y - BAR_GAP - BAR_HEIGHT)
	bar.size = Vector2(panel.size.x - 20.0, BAR_HEIGHT)
	bar.configure(
		load("res://assets/hud/stamina_original/" + filename) as Texture2D, tint, not red_side
	)
	return bar
