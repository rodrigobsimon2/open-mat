class_name LockBadge
extends Control
## Padlock drawn over an item the athlete cannot use yet (operator 07/12/2026:
## a trait that cannot be bought or equipped is "apagado e/ou com cadeado").
## Desk plate with an ink padlock, scaled to the control's size.
## Example: icon.add_child(LockBadge.create(28.0))


static func create(side: float) -> LockBadge:
	var badge: LockBadge = LockBadge.new()
	badge.name = "Lock"
	badge.custom_minimum_size = Vector2(side, side)
	badge.size = badge.custom_minimum_size
	badge.mouse_filter = Control.MOUSE_FILTER_IGNORE
	return badge


func _draw() -> void:
	var side: float = minf(size.x, size.y)
	draw_circle(Vector2(side, side) * 0.5, side * 0.5, UiTokens.PAPER)
	draw_arc(Vector2(side, side) * 0.5, side * 0.5 - 1.0, 0.0, TAU, 24, UiTokens.RULE, 1.0, true)
	var body: Rect2 = Rect2(side * 0.28, side * 0.46, side * 0.44, side * 0.32)
	draw_arc(Vector2(side * 0.5, side * 0.46), side * 0.15, PI, TAU, 12, UiTokens.INK, maxf(2.0, side * 0.08), true)
	draw_rect(body, UiTokens.INK)
