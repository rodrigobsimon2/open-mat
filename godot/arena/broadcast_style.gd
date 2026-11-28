class_name BroadcastStyle
extends RefCounted
## Look of the UFC BJJ broadcast graphics (operator reference, 27/11/2026):
## charcoal slanted panels, a red/blue corner stripe, white condensed caps and
## a red tag under the clock. Font: Barlow Semi Condensed (SIL OFL, a free
## stand-in for the broadcast's proprietary face); logo: the operator's UFC BJJ
## artwork (assets/hud/broadcast/ufc_bjj_logo.png); flags: flag-icons (MIT).
## Example: BroadcastStyle.label("04:56", 32, Color.WHITE, true)

const ROOT: String = "res://assets/hud/broadcast/"
const FONT_SEMIBOLD: String = ROOT + "fonts/BarlowSemiCondensed-SemiBold.ttf"
const FONT_BOLD: String = ROOT + "fonts/BarlowSemiCondensed-Bold.ttf"
const LOGO: String = ROOT + "ufc_bjj_logo.png"
const PANEL: Color = Color(0.13, 0.13, 0.145, 0.93)
const RED: Color = Color(0.80, 0.13, 0.18)
const BLUE: Color = Color(0.12, 0.30, 0.86)
const RED_SHADE: Color = Color(0.36, 0.07, 0.10, 0.93)
const BLUE_SHADE: Color = Color(0.08, 0.13, 0.36, 0.93)
const ROUND_BOX: Color = Color(0.42, 0.42, 0.44)
const ROUND_TEXT: Color = Color(0.10, 0.10, 0.11)
const ROUND_PIP: Color = Color(0.36, 0.36, 0.38)
const SKEW_PX: float = 14.0


static func font(bold: bool = false) -> Font:
	return load(FONT_BOLD if bold else FONT_SEMIBOLD) as Font


static func label(text: String, size: int, color: Color, bold: bool = false) -> Label:
	var result: Label = Label.new()
	result.text = text
	result.mouse_filter = Control.MOUSE_FILTER_IGNORE
	result.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	result.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	result.add_theme_font_override("font", font(bold))
	result.add_theme_font_size_override("font_size", size)
	result.add_theme_color_override("font_color", color)
	return result


static func panel(color: Color) -> PanelContainer:
	## Plain rectangular box (replay banner, menus).
	var box: PanelContainer = PanelContainer.new()
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = color
	style.skew = Vector2(0.25, 0.0)
	style.content_margin_left = 22.0
	style.content_margin_right = 22.0
	style.content_margin_top = 4.0
	style.content_margin_bottom = 4.0
	box.add_theme_stylebox_override("panel", style)
	return box


static func flag(country: String) -> Texture2D:
	var path: String = ROOT + "flags/%s.svg" % country.to_lower()
	return load(path) as Texture2D if ResourceLoader.exists(path) else null
