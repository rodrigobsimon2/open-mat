class_name ShadowBudget
extends RefCounted
## Keeps the arena's one shadow map cheap: only the fighters and the referee
## cast shadows. The key light covers the whole bowl, so by default the crowd,
## the corner teams and every piece of the venue were drawn a second time into
## the shadow map each frame (operator 29/11/2026: FPS drops, lags, stutters).
## Example: ShadowBudget.stop_casting(arena.get_node("Crowd"))


static func stop_casting(root: Node) -> int:
	## Turns shadow casting off for every mesh under `root`; returns how many.
	if root == null:
		return 0
	var changed: int = 0
	if root is GeometryInstance3D:
		(root as GeometryInstance3D).cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		changed = 1
	for child: Node in root.get_children():
		changed += stop_casting(child)
	return changed
