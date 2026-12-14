class_name UiTokens
extends RefCounted
## The one design system of every screen outside the bout (Hallmark redesign,
## operator 07/12/2026, DESIGN.md): the referee's desk of the fight HUD
## carried to the menus. Graphite desk, cream scorecard paper for what the
## D-pad selects and for the one primary action, red and blue only for the
## corners and the athletes. Barlow Condensed for display heads and figures,
## Inter for labels and body, both from assets/career/fonts (SIL OFL).
## Labels, buttons, tabs and heads are in CAPITALS (operator 07/12/2026,
## overriding the redesign's sentence case); wrapped prose keeps its case.
## Example: UiTokens.text("Modo carreira", UiTokens.LEAD, UiTokens.INK)

# --- colour roles (contrast on PAPER: INK 15.8, INK_2 11.4, MUTED 6.8) ---
const PAPER: Color = Color("#0f191f")
const PAPER_2: Color = Color("#16232a")
const PAPER_3: Color = Color("#1f2f37")
const RULE: Color = Color("#31434b")
const INK: Color = Color("#eef2ef")
const INK_2: Color = Color("#c2d2d3")
const MUTED: Color = Color("#8ea3aa")
## The scorecard: focus, selection and the primary action (ACCENT_INK 12.2:1).
const ACCENT: Color = Color("#f1e7cd")
const ACCENT_INK: Color = Color("#1a292e")
## The round plate behind a dark logo: white, as the marks are drawn for (operator 13/12/2026:
## the YouTube grey on cream; "branco ou envolto numa div round branca, não creme").
const LOGO_PLATE: Color = Color("#ffffff")
const LOGO_PLATE_RADIUS: int = 12
const ACCENT_MUTED: Color = Color("#5b6a6c")
const CORNER_RED: Color = Color("#ff766d")
const CORNER_BLUE: Color = Color("#7ccaef")
const SUCCESS: Color = Color("#8bd170")
const WARNING: Color = Color("#f0b45a")
const ERROR: Color = Color("#ff766d")
## Brand colours of the Open Mat logo: the logo and the corner bars only.
const BRAND_RED: Color = Color("#d92332")
const BRAND_BLUE: Color = Color("#1e62d0")
const SCRIM: Color = Color(0.059, 0.098, 0.122, 0.86)
const PHOTO_TINT: Color = Color("#b9c6cc")

# --- type scale for a TV at 1080p (base 22 px, ratio 1.2) ---
const CAPTION: int = 18
const BODY: int = 22
const LEAD: int = 26
const TITLE: int = 32
const SECTION: int = 40
const DISPLAY: int = 56
const HERO: int = 80

# --- spacing (8 pt) and sizes ---
const SPACE_XS: float = 8.0
const SPACE_SM: float = 12.0
const SPACE_MD: float = 16.0
const SPACE_LG: float = 24.0
const SPACE_XL: float = 40.0
const SPACE_2XL: float = 64.0
const SAFE_X: float = 64.0
const SAFE_Y: float = 40.0
const CONTROL_HEIGHT: float = 56.0
const RULE_WIDTH: int = 1
const FOCUS_WIDTH: int = 4

# --- motion: state only, never decoration ---
const DUR_MICRO: float = 0.12
const DUR_SHORT: float = 0.22

const FONT_DIR: String = "res://assets/career/fonts/"

static var _fonts: Dictionary = {}


static func display_font(weight: int = 700) -> Font:
	## Barlow Condensed 600 / 700 / 800.
	var file: String = {600: "SemiBold", 800: "ExtraBold"}.get(weight, "Bold")
	return _cached("display_%d" % weight, FONT_DIR + "BarlowCondensed-%s.ttf" % file, 0)


static func body_font(weight: int = 500) -> Font:
	## Inter (variable) at 400 to 700.
	return _cached("body_%d" % weight, FONT_DIR + "Inter-Variable.ttf", weight)


static func figure_font(weight: int = 500) -> Font:
	## Inter with tabular numerals, for values that change in place or line up
	## down a column (Hallmark F6, "tabular numerals on every numeric surface"):
	## a sliding number keeps its width. Example: label.add_theme_font_override("font", UiTokens.figure_font(600))
	var key: String = "figure_%d" % weight
	if not _fonts.has(key):
		var variation: FontVariation = FontVariation.new()
		variation.base_font = body_font(weight)
		variation.opentype_features = {TextServerManager.get_primary_interface().name_to_tag("tnum"): 1}
		_fonts[key] = variation
	return _fonts[key]


static func _cached(key: String, path: String, weight: int) -> Font:
	if _fonts.has(key):
		return _fonts[key]
	var base: Font = load(path) as Font
	var font: Font = base
	if weight > 0 and base != null:
		var variation: FontVariation = FontVariation.new()
		variation.base_font = base
		var tag: int = TextServerManager.get_primary_interface().name_to_tag("wght")
		variation.variation_opentype = {tag: weight}
		font = variation
	_fonts[key] = font
	return font


static func text(content: String, size: int = BODY, color: Color = INK, weight: int = 500) -> Label:
	## A label in the body face, in capitals (LocalText.label; prose keeps its case).
	return _label(LocalText.label(content), size, color, body_font(weight))


static func head(content: String, size: int = TITLE, color: Color = INK, weight: int = 700) -> Label:
	## A display head in Barlow Condensed, in capitals (operator 07/12/2026).
	return _label(LocalText.label(content), size, color, display_font(weight))


static func wrapped(content: String, size: int, color: Color, width: float) -> Label:
	var label: Label = text(content, size, color)
	label.text = LocalText.undot(LocalText.message(content))  # wrapped prose keeps its case
	label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	label.custom_minimum_size = Vector2(width, 0.0)
	label.vertical_alignment = VERTICAL_ALIGNMENT_TOP
	open_leading(label, size)
	return label


static func open_leading(label: Label, size: int) -> void:
	## Wrapped text breathes: Inter's 1.21 line box plus 15 % of the size
	## (about 1.36x), above the 1.3x floor of the Impeccable review.
	label.add_theme_constant_override("line_spacing", roundi(size * 0.15))


static func _label(content: String, size: int, color: Color, font: Font) -> Label:
	var label: Label = Label.new()
	label.text = content
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	label.add_theme_font_override("font", font)
	label.add_theme_font_size_override("font_size", size)
	label.add_theme_color_override("font_color", color)
	return label


static func box(fill: Color, border: Color = Color.TRANSPARENT, width: int = 0, pad: float = 0.0) -> StyleBoxFlat:
	## Square box: the desk has no rounded corners.
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = fill
	style.border_color = border
	style.set_border_width_all(width)
	style.set_content_margin_all(pad)
	style.anti_aliasing = false
	return style


static func surface(fill: Color = PAPER_2, pad: float = SPACE_LG) -> PanelContainer:
	## A plain panel of the desk (one recipe for every container).
	var panel: PanelContainer = PanelContainer.new()
	panel.mouse_filter = Control.MOUSE_FILTER_IGNORE
	panel.add_theme_stylebox_override("panel", box(fill, RULE, RULE_WIDTH, pad))
	return panel


static func rule(width: float, color: Color = RULE) -> ColorRect:
	## A hairline: separates rows instead of a box around each one.
	var line: ColorRect = ColorRect.new()
	line.color = color
	line.custom_minimum_size = Vector2(width, RULE_WIDTH)
	line.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return line


static func reduce_motion() -> bool:
	## Options → Reduce motion: focus snaps and nothing glides or fades.
	return GamePreferences.reduce_motion
