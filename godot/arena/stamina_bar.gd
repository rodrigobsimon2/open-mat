class_name StaminaBar
extends Control
## Original S_barSub artwork; current and ceiling use the original base capacity.

var fill_texture: Texture2D
var fighter_color: Color = Color.WHITE
var reversed: bool = false
var current_fraction: float = 1.0
var ceiling_fraction: float = 1.0
## Square bar without the slanted original artwork (IBJJF scoreboard).
var flat: bool = false


func configure(texture: Texture2D, tint: Color, right_side: bool) -> void:
	fill_texture = texture
	fighter_color = tint
	reversed = right_side
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	queue_redraw()


func show_pool(pool: StaminaPool) -> void:
	## Original 0x82d372f8 uses current/base and ceiling/base, not current/ceiling.
	current_fraction = clampf(pool.current / pool.base_max, 0.0, 1.0)
	ceiling_fraction = clampf(pool.current_max / pool.base_max, 0.0, 1.0)
	queue_redraw()


func _draw() -> void:
	if flat:
		_draw_flat()
		return
	if fill_texture == null:
		return
	draw_texture_rect(fill_texture, Rect2(Vector2.ZERO, size), false, Color(0.025, 0.03, 0.04, 0.95))
	_draw_fraction(ceiling_fraction, Color(fighter_color * 0.28, 1.0))
	_draw_fraction(current_fraction, fighter_color)
	if ceiling_fraction < 0.999:
		var marker: float = size.x * (1.0 - ceiling_fraction if reversed else ceiling_fraction)
		draw_line(Vector2(marker, 5.0), Vector2(marker, size.y - 5.0), Color(0.9, 0.92, 0.95, 0.8), 2.0)


func _draw_flat() -> void:
	draw_rect(Rect2(Vector2.ZERO, size), Color(0.025, 0.03, 0.04, 0.95))
	for pair: Array in [[ceiling_fraction, Color(fighter_color * 0.28, 1.0)], [current_fraction, fighter_color]]:
		var fraction: float = float(pair[0])
		if fraction <= 0.0:
			continue
		var width: float = size.x * fraction
		draw_rect(Rect2(size.x - width if reversed else 0.0, 0.0, width, size.y), pair[1])
	if ceiling_fraction < 0.999:
		var marker: float = size.x * (1.0 - ceiling_fraction if reversed else ceiling_fraction)
		draw_line(Vector2(marker, 0.0), Vector2(marker, size.y), Color(0.9, 0.92, 0.95, 0.8), 2.0)


func _draw_fraction(fraction: float, tint: Color) -> void:
	if fraction <= 0.0:
		return
	var pixels: Vector2 = fill_texture.get_size()
	var origin: float = 1.0 - fraction if reversed else 0.0
	var destination: Rect2 = Rect2(Vector2(size.x * origin, 0.0), Vector2(size.x * fraction, size.y))
	var source: Rect2 = Rect2(Vector2(pixels.x * origin, 0.0), Vector2(pixels.x * fraction, pixels.y))
	draw_texture_rect_region(fill_texture, destination, source, tint)
