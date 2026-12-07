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
## Score desk and corners share the colours of printed mat markings.
const DESK: Color = Color("#142027")
const DESK_RIM: Color = Color("#31434b")
const CLOCK_PAPER: Color = Color("#f1e7cd")
const CLOCK_INK: Color = Color("#1a292e")
const READOUT: Color = Color("#c2d2d3")
const EDGE_RED: Color = Color("#ff766d")
const EDGE_BLUE: Color = Color("#7ccaef")
const SCRIM: Color = Color("#101c24")
const PHOTO_INK: Color = Color("#899faf")
const BOWL_PHOTO: Texture2D = preload("res://assets/presentation/venues/ufc_bjj_bowl.jpg")
const HALL_PHOTO: Texture2D = preload("res://assets/presentation/venues/ibjjf_hall.jpg")
const OPENS_PHOTO: Texture2D = preload("res://assets/presentation/venues/ufc_bjj_opens.jpg")
const TRIALS_PHOTO: Texture2D = preload("res://assets/venues/adcc/adcc_gym.webp")
const WORLDS_PHOTO: Texture2D = preload("res://assets/venues/adcc/worlds_stadium.webp")

enum Mark { CLOCK, PAUSE, PLAY, RESTART, MOVES, EXIT, GRIP, COACH }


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


static func plate(parent: Control, rect: Rect2, tint: Color) -> ColorRect:
	var box: ColorRect = ColorRect.new()
	box.mouse_filter = Control.MOUSE_FILTER_IGNORE
	box.position = rect.position
	box.size = rect.size
	box.color = tint
	parent.add_child(box)
	return box


static func photo(parent: Control, backdrop: Texture2D, rect: Rect2) -> TextureRect:
	var image: TextureRect = TextureRect.new()
	image.texture = backdrop
	image.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	image.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_COVERED
	image.mouse_filter = Control.MOUSE_FILTER_IGNORE
	image.position = rect.position
	image.size = rect.size
	image.modulate = PHOTO_INK
	parent.add_child(image)
	return image


static func venue_photo(ruleset: String) -> Texture2D:
	match ruleset:
		"ufc_bjj", "ufc_bjj_title":
			return BOWL_PHOTO
		"adcc_worlds":
			return WORLDS_PHOTO
		"adcc_open", "adcc_trials":
			return TRIALS_PHOTO
		"ufc_bjj_opens", "ufc_bjj_opens_final":
			return OPENS_PHOTO
	return HALL_PHOTO


static func mark(parent: Control, kind: Mark, origin: Vector2, tint: Color) -> Control:
	## Draw the 24 px sports pictograms in the same coordinate space as the labels.
	var icon: Control = Control.new()
	icon.position = origin
	icon.size = Vector2(24, 24)
	icon.mouse_filter = Control.MOUSE_FILTER_IGNORE
	parent.add_child(icon)
	icon.draw.connect(_draw_mark.bind(icon, kind, tint))
	return icon


static func _draw_mark(icon: Control, kind: Mark, tint: Color) -> void:
	match kind:
		Mark.CLOCK:
			icon.draw_arc(Vector2(12, 13), 8, 0, TAU, 24, tint, 2, true)
			_stroke(icon, [Vector2(9, 2), Vector2(15, 2)], tint)
			_stroke(icon, [Vector2(12, 8), Vector2(12, 13), Vector2(15, 15)], tint)
		Mark.PAUSE:
			icon.draw_rect(Rect2(6, 4, 4, 16), tint)
			icon.draw_rect(Rect2(14, 4, 4, 16), tint)
		Mark.PLAY:
			icon.draw_colored_polygon(PackedVector2Array([Vector2(7, 4), Vector2(20, 12), Vector2(7, 20)]), tint)
		Mark.RESTART:
			icon.draw_arc(Vector2(12, 12), 8, -2.6, 2.9, 22, tint, 2, true)
			_stroke(icon, [Vector2(4, 3), Vector2(4, 9), Vector2(10, 9)], tint)
		_:
			_draw_diagram_mark(icon, kind, tint)


static func _draw_diagram_mark(icon: Control, kind: Mark, tint: Color) -> void:
	match kind:
		Mark.MOVES:
			_stroke(icon, [Vector2(3, 19), Vector2(3, 5), Vector2(14, 5), Vector2(14, 19), Vector2(3, 19)], tint)
			_stroke(icon, [Vector2(9, 12), Vector2(22, 12), Vector2(18, 8)], tint)
		Mark.EXIT:
			_stroke(icon, [Vector2(12, 4), Vector2(4, 4), Vector2(4, 20), Vector2(12, 20)], tint)
			_stroke(icon, [Vector2(9, 12), Vector2(21, 12), Vector2(17, 8), Vector2(21, 12), Vector2(17, 16)], tint)
		Mark.GRIP:
			_stroke(icon, [Vector2(3, 12), Vector2(7, 6), Vector2(12, 6), Vector2(15, 10), Vector2(10, 14)], tint)
			_stroke(icon, [Vector2(21, 12), Vector2(17, 18), Vector2(12, 18), Vector2(9, 14), Vector2(14, 10)], tint)
		Mark.COACH:
			_stroke(icon, [Vector2(3, 5), Vector2(21, 5), Vector2(21, 16), Vector2(11, 16), Vector2(6, 21), Vector2(6, 16), Vector2(3, 16), Vector2(3, 5)], tint)


static func _stroke(icon: Control, points: Array[Vector2], tint: Color) -> void:
	icon.draw_polyline(PackedVector2Array(points), tint, 2.0, true)
