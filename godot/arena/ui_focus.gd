class_name UiFocus
extends RefCounted
## One focus language for every menu (operator, 30/11/2026: "não sei onde
## estou clicando"): the item under the D-pad is solid cyan with dark text
## (or, for big cards and tiles, a thick cyan frame with a cyan wash) and the
## FocusRing autoload frames it; nothing else on screen is cyan-filled or
## cyan-bordered at rest. Red stays for headers and brand bars, never focus,
## so a red title is not mistaken for the selected row.
## Example: UiFocus.style_list_button(button, Color(0.91, 0.92, 0.95), Color("#141923"))

const COLOR: Color = Color("#00D4FF")
const TEXT: Color = Color("#091018")
const BORDER: int = 6


static func focus_box(skew: float = 0.0, margin_left: float = 0.0) -> StyleBoxFlat:
	var box: StyleBoxFlat = StyleBoxFlat.new()
	box.bg_color = COLOR
	box.skew = Vector2(skew, 0.0)
	box.border_color = Color.WHITE
	box.border_width_left = 6
	box.content_margin_left = margin_left
	return box


static func style_list_button(button: Button, rest_fill: Color, rest_text: Color, accent: Color = Color.TRANSPARENT, skew: float = 0.0, margin_left: float = 0.0) -> void:
	## Menu row: `rest_fill` with `rest_text` and an optional accent edge at
	## rest, solid cyan with dark text under the D-pad. Hover (mouse) looks
	## like rest, so a pointer resting on a row never fakes a second focus.
	var rest: StyleBoxFlat = StyleBoxFlat.new()
	rest.bg_color = rest_fill
	rest.skew = Vector2(skew, 0.0)
	rest.content_margin_left = margin_left
	if accent.a > 0.0:
		rest.border_width_left = 6
		rest.border_color = accent
	for state: String in ["normal", "hover", "disabled"]:
		button.add_theme_stylebox_override(state, rest)
	var focused: StyleBoxFlat = focus_box(skew, margin_left)
	for state: String in ["focus", "pressed", "hover_pressed"]:
		button.add_theme_stylebox_override(state, focused)
	for state: String in ["font_color", "font_hover_color"]:
		button.add_theme_color_override(state, rest_text)
	for state: String in ["font_focus_color", "font_pressed_color", "font_hover_pressed_color"]:
		button.add_theme_color_override(state, TEXT)
