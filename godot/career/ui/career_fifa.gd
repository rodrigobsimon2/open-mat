class_name CareerFifa
extends RefCounted
## Design tokens and builders of the career UI v2 (operator specs "UI, Design
## System e Mapeamento de Assets v2 — FIFA 20/21 Style" and "UX e Fluxo de
## Telas v2", prototype open_mat_career_fifa_ui_v2, 29/11/2026):
## - square corners everywhere, 8 px between tiles, safe zone 94% of 1920;
## - Barlow Condensed 700/800 for titles, tabs, plates and numbers, Inter
##   500-700 for metadata (assets/career/fonts, SIL OFL);
## - cyan focus (UiFocus: 6 px inner frame + wash, solid cyan on rows; cyan
##   is never a fill or border at rest), light tiles #E6E8EC with
##   graphite text and crimson titles, red TRAINING banner, navy / graphite
##   dark tiles, IBJJF royal blue, FIFA 21 neon green for rest days;
## - the 13 photos of assets/career/backgrounds, framed like the prototype's
##   object-position (CareerFifa.photo).
## Example: var tile: Button = CareerFifa.tile(Vector2(400, 200), CareerFifa.LIGHT)

const CYAN: Color = Color("#00D4FF")
const CYAN_TEXT: Color = Color("#091018")
const LIGHT: Color = Color(0.925, 0.935, 0.953, 0.965)  # #ECEDF3 at 96.5%
const PLATE: Color = Color("#F0F2F6")
const GRAPHITE: Color = Color("#141923")
const CRIMSON: Color = Color("#B50E27")
const RED: Color = Color("#D41935")
const RED_DARK: Color = Color("#B8112A")
const NAVY: Color = Color("#12264E")
const DARK: Color = Color("#131E36")
const BLACK: Color = Color("#10172A")
const ROYAL: Color = Color("#0043A4")
const NEON: Color = Color("#00F08C")
const OVR_GREY: Color = Color("#566070")
const MUTED_DARK: Color = Color("#525B6C")
const MUTED_LIGHT: Color = Color("#C4CDDC")
const WHITE: Color = Color("#F5F7FA")
const GAP: float = 8.0
const SCREEN: Vector2 = Vector2(1920.0, 1080.0)
const SAFE_WIDTH: float = 1920.0 * 0.94
const LEFT: float = (1920.0 - SAFE_WIDTH) * 0.5
const HEADER_Y: float = 36.0
const PLATE_HEIGHT: float = 58.0
const TABS_Y: float = HEADER_Y + PLATE_HEIGHT + 14.0
const TAB_HEIGHT: float = 40.0
const CONTENT_Y: float = TABS_Y + TAB_HEIGHT + GAP
const FOOTER_Y: float = 1080.0 - 58.0
const CONTENT: Rect2 = Rect2(LEFT, CONTENT_Y, SAFE_WIDTH, FOOTER_Y - 10.0 - CONTENT_Y)
const FOCUS_BORDER: int = UiFocus.BORDER
const FONT_DIR: String = "res://assets/career/fonts/"
const PHOTO_DIR: String = "res://assets/career/backgrounds/"

static var _fonts: Dictionary = {}


static func title_font(weight: int = 800) -> Font:
	## Barlow Condensed 600 / 700 / 800.
	var file: String = {600: "SemiBold", 700: "Bold"}.get(weight, "ExtraBold")
	return _cached("barlow_%d" % weight, FONT_DIR + "BarlowCondensed-%s.ttf" % file, 0)


static func body_font(weight: int = 600) -> Font:
	## Inter (variable) at 500 / 600 / 700.
	return _cached("inter_%d" % weight, FONT_DIR + "Inter-Variable.ttf", weight)


static func _cached(key: String, path: String, weight: int) -> Font:
	if _fonts.has(key):
		return _fonts[key]
	var base: Font = load(path) as Font
	var font: Font = base
	if weight > 0 and base != null:
		var variation: FontVariation = FontVariation.new()
		variation.base_font = base
		variation.variation_opentype = {TextServerManager.get_primary_interface().name_to_tag("wght"): weight}
		font = variation
	_fonts[key] = font
	return font


static func title(text: String, size: int, color: Color, weight: int = 800, upper: bool = true) -> Label:
	## Barlow Condensed, upper case unless `upper` is false (the tiles' subtitles).
	var label: Label = _label(text, size, color, title_font(weight))
	label.uppercase = upper
	return label


static func body(text: String, size: int, color: Color, weight: int = 600) -> Label:
	return _label(text, size, color, body_font(weight))


static func _label(text: String, size: int, color: Color, font: Font) -> Label:
	var label: Label = Label.new()
	label.text = text
	label.mouse_filter = Control.MOUSE_FILTER_IGNORE
	label.add_theme_font_override("font", font)
	label.add_theme_font_size_override("font_size", size)
	label.add_theme_color_override("font_color", color)
	label.add_theme_constant_override("line_spacing", -int(size * 0.08))
	return label


static func flat(fill: Color, border: Color = Color.TRANSPARENT, width: int = 0) -> StyleBoxFlat:
	## Square box (corner_radius 0 everywhere).
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = fill
	style.border_color = border
	style.set_border_width_all(width)
	style.set_corner_radius_all(0)
	style.anti_aliasing = false
	return style


static func tile(tile_size: Vector2, fill: Color) -> Button:
	## A focusable tile: flat fill, 6 px cyan inner frame + cyan wash on focus.
	var button: Button = Button.new()
	button.custom_minimum_size = tile_size
	button.size = tile_size
	button.focus_mode = Control.FOCUS_ALL
	button.clip_contents = true
	button.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var rest: StyleBoxFlat = flat(fill)
	for state: String in ["normal", "hover", "pressed", "disabled"]:
		button.add_theme_stylebox_override(state, rest)
	var focused_fill: Color = Color(CYAN, 0.34) if fill.v > 0.5 else Color(CYAN, 0.26)
	focus_frame(button, focused_fill)
	return button


static func focus_frame(button: Button, wash: Color) -> void:
	## The focus look drawn ABOVE the tile's photos and labels: Godot draws the
	## "focus" stylebox under the children, so a photo covering half a tile
	## showed the wash on one half only (operator 30/11/2026: "tá focando na
	## metade"). A frame child moves to the top when the button takes focus.
	button.add_theme_stylebox_override("focus", StyleBoxEmpty.new())
	var frame: Panel = Panel.new()
	frame.name = "FocusFrame"
	frame.mouse_filter = Control.MOUSE_FILTER_IGNORE
	frame.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	frame.add_theme_stylebox_override("panel", flat(wash, CYAN, FOCUS_BORDER))
	frame.visible = false
	button.add_child(frame)
	button.focus_entered.connect(func() -> void:
		button.move_child(frame, -1)
		frame.visible = true)
	button.focus_exited.connect(func() -> void: frame.visible = false)


static func panel(panel_size: Vector2, fill: Color) -> Panel:
	## Non-focusable surface.
	var surface: Panel = Panel.new()
	surface.size = panel_size
	surface.custom_minimum_size = panel_size
	surface.clip_contents = true
	surface.mouse_filter = Control.MOUSE_FILTER_IGNORE
	surface.add_theme_stylebox_override("panel", flat(fill))
	return surface


static func photo(parent: Control, file: String, rect: Rect2, focal: Vector2) -> TextureRect:
	## The picture covering `rect` of `parent` (CSS object-fit: cover) and
	## aligned like object-position: focal (0..1, 0..1). Example: "58% 14%"
	## -> Vector2(0.58, 0.14). The holder clips what spills out.
	var holder: Control = Control.new()
	holder.position = rect.position
	holder.size = rect.size
	holder.clip_contents = true
	holder.mouse_filter = Control.MOUSE_FILTER_IGNORE
	parent.add_child(holder)
	var picture: TextureRect = TextureRect.new()
	picture.texture = CareerStyle.cached_texture(PHOTO_DIR + file)
	picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_SCALE
	holder.add_child(picture)
	if picture.texture == null:
		return picture
	var native: Vector2 = picture.texture.get_size()
	var scale: float = maxf(rect.size.x / native.x, rect.size.y / native.y)
	picture.size = native * scale
	picture.position = (rect.size - picture.size) * focal
	return picture


static func gradient(parent: Control, rect: Rect2, from: Color, to: Color, angle_deg: float) -> TextureRect:
	## Linear gradient like CSS linear-gradient(angle, from, to): 90 = left to
	## right, 180 = top to bottom, 135 = top-left to bottom-right.
	var ramp: Gradient = Gradient.new()
	ramp.set_color(0, from)
	ramp.set_color(1, to)
	var texture: GradientTexture2D = GradientTexture2D.new()
	texture.gradient = ramp
	texture.width = 64
	texture.height = 64
	var direction: Vector2 = Vector2.from_angle(deg_to_rad(angle_deg - 90.0))
	texture.fill_from = Vector2(0.5, 0.5) - direction * 0.5
	texture.fill_to = Vector2(0.5, 0.5) + direction * 0.5
	var shade: TextureRect = TextureRect.new()
	shade.texture = texture
	shade.position = rect.position
	shade.size = rect.size
	shade.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	shade.stretch_mode = TextureRect.STRETCH_SCALE
	shade.mouse_filter = Control.MOUSE_FILTER_IGNORE
	parent.add_child(shade)
	return shade


static func tag(text: String, fill: Color, ink: Color, size: int = 18) -> PanelContainer:
	## Sharp tag such as "4★ GRAND SLAM" or "REGISTERED".
	var box: PanelContainer = PanelContainer.new()
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var style: StyleBoxFlat = flat(fill)
	style.content_margin_left = 10.0
	style.content_margin_right = 10.0
	style.content_margin_top = 3.0
	style.content_margin_bottom = 3.0
	box.add_theme_stylebox_override("panel", style)
	box.add_child(glyph_text(text, size, ink, 700) if PadGlyphs.has_token(text) else title(text, size, ink, 700))
	return box


static func bar(bar_size: Vector2, ratio: float, fill: Color, track: Color) -> Control:
	var back: ColorRect = ColorRect.new()
	back.color = track
	back.size = bar_size
	back.custom_minimum_size = bar_size
	back.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var front: ColorRect = ColorRect.new()
	front.color = fill
	front.size = Vector2(bar_size.x * clampf(ratio, 0.0, 1.0), bar_size.y)
	front.mouse_filter = Control.MOUSE_FILTER_IGNORE
	back.add_child(front)
	return back


static func place(parent: Control, child: Control, at: Vector2, child_size: Vector2 = Vector2.ZERO) -> Control:
	parent.add_child(child)
	child.position = at
	if child_size != Vector2.ZERO:
		child.size = child_size
	return child


static func column(separation: int = 6) -> VBoxContainer:
	var box: VBoxContainer = VBoxContainer.new()
	box.add_theme_constant_override("separation", separation)
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return box


static func row(separation: int = 10) -> HBoxContainer:
	var box: HBoxContainer = HBoxContainer.new()
	box.add_theme_constant_override("separation", separation)
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return box


static func split(total: float, shares: Array) -> PackedFloat32Array:
	## Widths (or heights) of tiles sharing `total` with GAP between them.
	## Example: split(1000, [0.48, 0.52]) -> [476.16, 515.84]
	var usable: float = total - GAP * (shares.size() - 1)
	var sizes: PackedFloat32Array = PackedFloat32Array()
	for share: float in shares:
		sizes.append(usable * share)
	return sizes


# --- v2 counterparts of the CareerStyle builders (same arguments), for the
# modals, fight day, career entry and loading screens. CareerStyle itself stays
# as it is: the main menu's EVENTS SHOWCASE also uses it.


static func text(content: String, size: int, color: Color = WHITE, bold: bool = false) -> Label:
	## Barlow Condensed 700 when bold, Inter 500 otherwise, at TV-readable sizes
	## (CareerStyle.readable). The text keeps its own case.
	var px: int = CareerStyle.readable(size)
	var label: Label = title(content, px, color, 700, false) if bold else body(content, px, color, 500)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	return label


static func fine(content: String, size: int, color: Color, width: float, heading: bool = false) -> Label:
	## Compact wrapped text for dense modal cards (gym directory, travel):
	## exact sizes, without CareerStyle.readable's TV bump, so the lines fit
	## the card (operator 30/11/2026: "ajuste o tamanho das fontes nos modais").
	var label: Label = title(content, size, color, 700, false) if heading else body(content, size, color, 500)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	label.custom_minimum_size = Vector2(width, 0.0)
	return label


static func wrap(content: String, size: int, color: Color, width: float) -> Label:
	var label: Label = text(content, size, color)
	label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	label.custom_minimum_size = Vector2(width, 0.0)
	label.vertical_alignment = VERTICAL_ALIGNMENT_TOP
	return label


static func box(min_size: Vector2 = Vector2.ZERO, fill: Color = Color(0.051, 0.075, 0.125, 0.94)) -> PanelContainer:
	## Square panel with the content margins of CareerStyle.box_style.
	var panel_box: PanelContainer = PanelContainer.new()
	panel_box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	panel_box.custom_minimum_size = min_size
	var style: StyleBoxFlat = flat(fill)
	style.content_margin_left = 22.0
	style.content_margin_right = 22.0
	style.content_margin_top = 18.0
	style.content_margin_bottom = 18.0
	panel_box.add_theme_stylebox_override("panel", style)
	return panel_box


static func section(content: String, accent: Color = CYAN, width: float = 0.0) -> Control:
	## Section title: a 5 px accent bar and the title in Barlow Condensed 800.
	var line: HBoxContainer = row(12)
	line.custom_minimum_size = Vector2(width, 44.0)
	var bar_mark: ColorRect = ColorRect.new()
	bar_mark.color = accent
	bar_mark.custom_minimum_size = Vector2(5.0, 34.0)
	bar_mark.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	bar_mark.mouse_filter = Control.MOUSE_FILTER_IGNORE
	line.add_child(bar_mark)
	var caption: Label = title(content, 30, Color.WHITE, 800)
	caption.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	caption.clip_text = true
	caption.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	line.add_child(caption)
	return line


static func option(content: String, accent: Color = CYAN, width: float = 320.0) -> Button:
	## Call to action: graphite with an accent edge at rest, cyan with dark
	## text under the cursor (spec: cyan focus), grey when disabled.
	var button: Button = Button.new()
	button.text = content
	button.custom_minimum_size = Vector2(width, 58.0)
	button.focus_mode = Control.FOCUS_ALL
	button.alignment = HORIZONTAL_ALIGNMENT_LEFT
	button.mouse_filter = Control.MOUSE_FILTER_IGNORE
	button.add_theme_font_override("font", title_font(700))
	button.add_theme_font_size_override("font_size", 24)
	for state: String in ["font_color", "font_hover_color", "font_pressed_color"]:
		button.add_theme_color_override(state, Color.WHITE)
	button.add_theme_color_override("font_focus_color", CYAN_TEXT)
	button.add_theme_color_override("font_disabled_color", MUTED_LIGHT)
	var rest: StyleBoxFlat = flat(Color(0.11, 0.16, 0.27, 0.96))
	rest.border_width_left = 5
	rest.border_color = accent
	rest.content_margin_left = 24.0
	rest.content_margin_right = 24.0
	for state: String in ["normal", "hover", "pressed"]:
		button.add_theme_stylebox_override(state, rest)
	var focused: StyleBoxFlat = flat(CYAN)
	focused.content_margin_left = 24.0
	focused.content_margin_right = 24.0
	button.add_theme_stylebox_override("focus", focused)
	var disabled_box: StyleBoxFlat = flat(Color(0.22, 0.24, 0.28, 0.9))
	disabled_box.content_margin_left = 24.0
	disabled_box.content_margin_right = 24.0
	button.add_theme_stylebox_override("disabled", disabled_box)
	PadGlyphs.decorate_button(button, 24)
	return button


static func card(min_size: Vector2) -> Button:
	## Focusable card: dark at rest, 4 px cyan inner border + bright fill under the cursor.
	var button: Button = Button.new()
	button.custom_minimum_size = min_size
	button.size = min_size
	button.focus_mode = Control.FOCUS_ALL
	button.alignment = HORIZONTAL_ALIGNMENT_LEFT
	button.clip_contents = true
	button.mouse_filter = Control.MOUSE_FILTER_IGNORE
	var rest: StyleBoxFlat = flat(Color(0.10, 0.14, 0.24, 0.96))
	for state: String in ["normal", "hover", "pressed", "disabled"]:
		button.add_theme_stylebox_override(state, rest)
	focus_frame(button, Color(CYAN, 0.30))
	button.add_theme_font_override("font", title_font(700))
	button.add_theme_font_size_override("font_size", CareerStyle.readable(20))
	return button


static func pad_prompt(parts: PackedStringArray, size: int = 17) -> RichTextLabel:
	## DualSense prompt bar with the button glyphs (PadGlyphs).
	## Example: CareerFifa.pad_prompt(["✕ CONFIRM", "○ CANCEL"])
	var label: RichTextLabel = PadGlyphs.rich("", size, WHITE, body_font(700))
	label.text = format_pad_prompts(parts, size)
	return label


static func format_pad_prompts(parts: PackedStringArray, size: int = 17) -> String:
	## BBCode of a prompt line, glyphs inline: "✕ SELECT      ○ BACK".
	var localized: PackedStringArray = []
	for part: String in parts:
		localized.append(LocalText.message(part))
	return PadGlyphs.bbcode("      ".join(localized), size)


static func glyph_text(text: String, size: int, color: Color, weight: int = 700, title_face: bool = true) -> RichTextLabel:
	## A tile caption that mentions a button ("✕ PICK A DRILL") with the glyph drawn.
	return PadGlyphs.rich(text, size, color, title_font(weight) if title_face else body_font(weight))


static func backdrop(parent: Control, file: String, focal: Vector2, shade: Color, angle_deg: float = 90.0) -> void:
	## A full-screen photo under a gradient from `shade` to its transparent
	## version (the career screens' backgrounds).
	var screen: Rect2 = Rect2(Vector2.ZERO, SCREEN)
	var canvas: ColorRect = ColorRect.new()
	canvas.color = CareerStyle.CANVAS
	canvas.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	canvas.mouse_filter = Control.MOUSE_FILTER_IGNORE
	parent.add_child(canvas)
	photo(parent, file, screen, focal)
	gradient(parent, screen, shade, Color(shade, shade.a * 0.35), angle_deg)
