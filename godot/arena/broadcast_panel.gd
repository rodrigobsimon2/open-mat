class_name BroadcastPanel
extends Control
## One slanted broadcast panel: a parallelogram (top edge shifted right by
## BroadcastStyle.SKEW_PX), optional corner stripe on the outer edge and a
## shade that fades from the stripe side into the charcoal.
## Example: var p := BroadcastPanel.new(); p.stripe = BroadcastStyle.RED; p.stripe_left = true

const STRIPE_PX: float = 8.0

var fill: Color = BroadcastStyle.PANEL
var stripe: Color = Color(0, 0, 0, 0)
var stripe_left: bool = true
var shade: Color = Color(0, 0, 0, 0)
## Menus (Hallmark redesign 07/12/2026) draw a plain rectangle: the slant
## and the shade stay with the fight broadcast graphics.
var square: bool = false


func _ready() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	resized.connect(queue_redraw)


func corners(left: float, right: float) -> PackedVector2Array:
	var skew: float = 0.0 if square else BroadcastStyle.SKEW_PX
	return PackedVector2Array(
		[
			Vector2(left + skew, 0.0),
			Vector2(right + skew, 0.0),
			Vector2(right - skew, size.y),
			Vector2(left - skew, size.y),
		]
	)


func _draw() -> void:
	draw_colored_polygon(corners(0.0, size.x), fill)
	if shade.a > 0.0 and not square:
		var points: PackedVector2Array = corners(0.0, size.x)
		var clear: Color = Color(shade.r, shade.g, shade.b, 0.0)
		var colors: PackedColorArray = (
			PackedColorArray([shade, clear, clear, shade])
			if stripe_left
			else PackedColorArray([clear, shade, shade, clear])
		)
		draw_polygon(points, colors)
	if stripe.a > 0.0:
		var band: PackedVector2Array = (
			corners(0.0, STRIPE_PX) if stripe_left else corners(size.x - STRIPE_PX, size.x)
		)
		draw_colored_polygon(band, stripe)
