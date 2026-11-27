class_name StickGesture
extends RefCounted
## A flick must follow rest; walking never arms a plain standing grapple gesture.
## A shot (L2 held) may be thrown while stepping in: a double leg is entered by
## moving forward, and blocking it made the takedown unreachable (24/11/2026).

var armed: bool = false


func consume(right: Vector2, left: Vector2, standing: bool, shot_modifier: bool = false) -> bool:
	if standing and left.length() > 0.22 and not shot_modifier:
		armed = false
		return false
	if right.length() < 0.22:
		armed = true
		return false
	if not armed or right.length() < 0.75:
		return false
	armed = false
	return true
