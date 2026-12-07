class_name UiFocus
extends RefCounted
## One focus language for every menu (operator, 30/11/2026: "não sei onde
## estou clicando"; Hallmark redesign 07/12/2026): the item under the D-pad
## becomes the cream scorecard (UiTokens.ACCENT) with dark ink, and the
## FocusRing autoload frames it. Nothing at rest is cream-filled, so the
## selected row is the only light plate on a graphite desk. The desk has no
## slants: `skew` is accepted for old callers and ignored.
## Example: UiFocus.style_list_button(button, UiTokens.PAPER_2, UiTokens.INK)

const COLOR: Color = UiTokens.ACCENT
const TEXT: Color = UiTokens.ACCENT_INK
const BORDER: int = UiTokens.FOCUS_WIDTH


static func focus_box(_skew: float = 0.0, margin_left: float = 0.0) -> StyleBoxFlat:
	var box: StyleBoxFlat = UiTokens.box(COLOR)
	box.content_margin_left = margin_left
	return box


static func style_list_button(button: Button, rest_fill: Color, rest_text: Color, accent: Color = Color.TRANSPARENT, _skew: float = 0.0, margin_left: float = 0.0) -> void:
	## Menu row: `rest_fill` with `rest_text` and an optional accent edge at
	## rest, the cream plate with dark ink under the D-pad. Hover (mouse)
	## looks like rest, so a pointer resting on a row never fakes a second
	## focus; disabled rows keep their text at 55 % so the reason stays legible.
	var rest: StyleBoxFlat = UiTokens.box(rest_fill)
	rest.content_margin_left = margin_left
	if accent.a > 0.0:
		rest.border_width_left = 4
		rest.border_color = accent
	for state: String in ["normal", "hover", "disabled"]:
		button.add_theme_stylebox_override(state, rest)
	var focused: StyleBoxFlat = focus_box(0.0, margin_left)
	for state: String in ["focus", "pressed", "hover_pressed"]:
		button.add_theme_stylebox_override(state, focused)
	for state: String in ["font_color", "font_hover_color"]:
		button.add_theme_color_override(state, rest_text)
	button.add_theme_color_override("font_disabled_color", Color(rest_text, 0.55))
	for state: String in ["font_focus_color", "font_pressed_color", "font_hover_pressed_color"]:
		button.add_theme_color_override(state, TEXT)
