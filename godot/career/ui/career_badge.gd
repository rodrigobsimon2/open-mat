class_name CareerBadge
extends Control
## Flat 2D marks of the career screens. Icons, medals, the neighbourhood gym
## crest and the local sponsors are pictures (CareerIcons, operator
## 29/11/2026: "ajuste também badges e logos geradas genericamente"); the
## slanted tag is drawn. The lettered shield / square / disc remain only as a
## fallback for an id without a picture.
## Example: add_child(CareerBadge.icon("drill", 54.0))

enum Shape { SHIELD, TAG, ICON, MEDAL, PICTURE }

const ICON_LETTERS: Dictionary = {
	"drill": "DR", "sparring": "SP", "private_class": "PC", "referee": "RF", "seminar": "SM",
	"recovery": "RC", "podcast": "PD", "instructional": "IN", "teaching": "TC",
}
## Category hues; red and blue stay with the corners (DESIGN.md).
const ICON_COLORS: Dictionary = {
	"drill": Color("#8fb3a2"), "sparring": Color("#d8b46a"), "private_class": Color("#22c55e"),
	"referee": Color("#f59e0b"), "seminar": Color("#a855f7"), "recovery": Color("#14b8a6"),
	"podcast": Color("#ec4899"), "instructional": Color("#d8b46a"), "teaching": Color("#64748b"),
}
const MEDAL_COLORS: Array[Color] = [Color("#e6b422"), Color("#c0c6cf"), Color("#b06d3b")]

var shape: Shape = Shape.TAG
var text: String = ""
var tint: Color = UiTokens.INK
var picture: Texture2D = null
var _font: Font


static func _make(kind: Shape, caption: String, color: Color, size_px: Vector2) -> CareerBadge:
	var badge: CareerBadge = CareerBadge.new()
	badge.shape = kind
	badge.text = caption
	badge.tint = color
	badge.custom_minimum_size = size_px
	badge.size = size_px
	badge.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return badge


static func shield(abbr: String, color: Color, size_px: float) -> CareerBadge:
	return _make(Shape.SHIELD, abbr, color, Vector2(size_px, size_px))


static func tag(caption: String, color: Color, size_px: Vector2) -> CareerBadge:
	return _make(Shape.TAG, caption, color, size_px)


static func picture_of(icon_name: String, size_px: float) -> CareerBadge:
	## The named CareerIcons picture, or null when there is none.
	var texture: Texture2D = CareerIcons.texture(icon_name, size_px)
	if texture == null:
		return null
	var badge: CareerBadge = _make(Shape.PICTURE, "", UiTokens.INK, Vector2(size_px, size_px))
	badge.picture = texture
	return badge


static func icon(icon_id: String, size_px: float) -> CareerBadge:
	var badge: CareerBadge = picture_of("act_" + icon_id, size_px)
	if badge != null:
		return badge
	return _make(Shape.ICON, str(ICON_LETTERS.get(icon_id, "··")), ICON_COLORS.get(icon_id, Color("#334155")), Vector2(size_px, size_px))


static func medal(placement: int, size_px: float) -> CareerBadge:
	var badge: CareerBadge = picture_of(CareerIcons.medal(placement), size_px)
	if badge != null:
		return badge
	var color: Color = MEDAL_COLORS[clampi(placement - 1, 0, 2)]
	return _make(Shape.MEDAL, str(placement), color, Vector2(size_px, size_px))


static func crest(icon_name: String, abbr: String, color: Color, size_px: float) -> CareerBadge:
	## Gym or local sponsor mark: its picture, else the lettered shield.
	var badge: CareerBadge = picture_of(icon_name, size_px)
	return badge if badge != null else shield(abbr, color, size_px)


func _ready() -> void:
	_font = BroadcastStyle.font(true)
	resized.connect(queue_redraw)


func _draw() -> void:
	match shape:
		Shape.PICTURE:
			var side: float = minf(size.x, size.y)  # square, centred: never stretched
			draw_texture_rect(picture, Rect2((size - Vector2(side, side)) * 0.5, Vector2(side, side)), false)
		Shape.SHIELD:
			_draw_shield()
		Shape.TAG:
			var slant: float = size.y * 0.2
			draw_colored_polygon(PackedVector2Array([Vector2(slant, 0), Vector2(size.x, 0), Vector2(size.x - slant, size.y), Vector2(0, size.y)]), tint)
		Shape.ICON:
			draw_style_box(_rounded(tint), Rect2(Vector2.ZERO, size))
		Shape.MEDAL:
			draw_circle(size * 0.5, size.x * 0.5, tint.darkened(0.25))
			draw_circle(size * 0.5, size.x * 0.4, tint)
	_draw_caption()


func _draw_shield() -> void:
	var w: float = size.x
	var h: float = size.y
	var points: PackedVector2Array = PackedVector2Array([
		Vector2(w * 0.5, h * 0.04), Vector2(w * 0.9, h * 0.18), Vector2(w * 0.9, h * 0.5),
		Vector2(w * 0.72, h * 0.82), Vector2(w * 0.5, h * 0.96), Vector2(w * 0.28, h * 0.82),
		Vector2(w * 0.1, h * 0.5), Vector2(w * 0.1, h * 0.18),
	])
	draw_colored_polygon(points, Color("#11151d"))
	points.append(points[0])
	draw_polyline(points, tint, maxf(2.0, w * 0.05), true)


func _rounded(color: Color) -> StyleBoxFlat:
	var style: StyleBoxFlat = StyleBoxFlat.new()
	style.bg_color = color
	style.set_corner_radius_all(int(size.x * 0.18))
	return style


func _draw_caption() -> void:
	if _font == null or text.is_empty():
		return
	var font_size: int = int(minf(size.y * 0.5, size.x * 0.9 / maxf(text.length() * 0.55, 1.0)))
	var color: Color = UiTokens.PAPER if shape == Shape.MEDAL else UiTokens.INK
	var width: float = _font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size).x
	var baseline: float = size.y * 0.5 + font_size * 0.36
	draw_string(_font, Vector2((size.x - width) * 0.5, baseline), text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size, color)
