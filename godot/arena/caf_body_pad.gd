class_name CafBodyPad
extends Control
## BODY composition of the New Career build (operator 30/11/2026): the left
## stick moves a marker where X is weight (135..300 lb) and Y is height
## (165..228 cm). The division bands are drawn across X, so moving right shows
## the weight class changing; the current band is lit.
## Example: pad.show_body(profile, true)

const BAND_TINTS: Array[Color] = [Color(UiTokens.INK, 0.03), Color(UiTokens.INK, 0.07)]
const CURRENT_BAND: Color = Color(UiTokens.ACCENT, 0.18)

var point: Vector2 = Vector2(0.5, 0.5)
var division: int = 0
var active: bool = false


func show_body(profile: CafProfile, selected: bool) -> void:
	point = profile.body_point()
	division = profile.weight_class_index()
	active = selected
	queue_redraw()


static func weight_x(lbs: float, width: float) -> float:
	return inverse_lerp(CafProfile.WEIGHT_MIN_LBS, CafProfile.WEIGHT_MAX_LBS, lbs) * width


func _draw() -> void:
	var area: Rect2 = Rect2(Vector2.ZERO, size)
	draw_rect(area, UiTokens.PAPER)
	for index: int in range(CafProfile.WEIGHT_CLASSES.size()):
		var limits: Vector2i = CafProfile.class_range(index)
		var left: float = weight_x(limits.x - (0 if index == 0 else 1), size.x)
		var right: float = weight_x(limits.y, size.x)
		var tint: Color = CURRENT_BAND if index == division else BAND_TINTS[index % 2]
		draw_rect(Rect2(left, 0.0, right - left, size.y), tint)
	for cm: int in range(170, CafProfile.HEIGHT_MAX_CM + 1, 10):
		var y: float = size.y * (1.0 - inverse_lerp(CafProfile.HEIGHT_MIN_CM, CafProfile.HEIGHT_MAX_CM, cm))
		draw_line(Vector2(0.0, y), Vector2(size.x, y), Color(UiTokens.INK, 0.08))
	var marker: Vector2 = Vector2(point.x * size.x, (1.0 - point.y) * size.y)
	var guide: Color = Color(UiTokens.INK, 0.35 if active else 0.18)
	draw_line(Vector2(marker.x, 0.0), Vector2(marker.x, size.y), guide)
	draw_line(Vector2(0.0, marker.y), Vector2(size.x, marker.y), guide)
	draw_circle(marker, 9.0, UiTokens.INK)
	draw_arc(marker, 13.0, 0.0, TAU, 24, UiFocus.COLOR if active else UiTokens.MUTED, 2.5)
	draw_rect(area, UiTokens.RULE, false, 1.0)
