class_name StaminaHud
extends Control
## Exactly two fighter stamina bars. Ratings remain gameplay-only resources.

var blue_bar: StaminaBar
var red_bar: StaminaBar


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	blue_bar = _make_bar(false, Color(0.2, 0.55, 1.0), "left_S_barSub.dds")
	red_bar = _make_bar(true, Color(1.0, 0.24, 0.2), "right_S_barSub.dds")
	_make_name("AZUL", false, blue_bar.fighter_color)
	_make_name("VERMELHO", true, red_bar.fighter_color)


func refresh(blue_pool: StaminaPool, red_pool: StaminaPool) -> void:
	blue_bar.show_pool(blue_pool)
	red_bar.show_pool(red_pool)


func _make_bar(right_side: bool, tint: Color, filename: String) -> StaminaBar:
	var bar: StaminaBar = StaminaBar.new()
	add_child(bar)
	bar.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT if right_side else Control.PRESET_TOP_LEFT)
	bar.offset_left = -392.0 if right_side else 32.0
	bar.offset_right = -32.0 if right_side else 392.0
	bar.offset_top = 56.0
	bar.offset_bottom = 70.0
	bar.configure(load("res://assets/hud/stamina_original/" + filename) as Texture2D, tint, right_side)
	return bar


func _make_name(text: String, right_side: bool, tint: Color) -> void:
	var label: Label = Label.new()
	add_child(label)
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	label.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT if right_side else Control.PRESET_TOP_LEFT)
	label.offset_left = -392.0 if right_side else 32.0
	label.offset_right = -32.0 if right_side else 392.0
	label.offset_top = 26.0
	label.offset_bottom = 52.0
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT if right_side else HORIZONTAL_ALIGNMENT_LEFT
	label.text = text
	label.modulate = tint
