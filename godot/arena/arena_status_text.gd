class_name ArenaStatusText
extends RefCounted
## Moves available in the current position, shown by the Start menu (Golpes).
## Example: label.text = ArenaStatusText.moves(arena)


static func moves(arena: GrapplingArena) -> String:
	var cur: String = arena.state_machine.current_state
	var hints: PackedStringArray = PackedStringArray()
	if cur == "NEUTRAL":
		hints.append("  • [Left Stick (LS)] Move freely around the arena")
	hints.append_array(ArenaHints.for_state(arena.routes_for(cur)))
	hints.append("  • [R2 during Red's transition] Defend the Pass / Sprawl on a Takedown")
	return (
		"Position: %s\n\nAvailable moves (DualSense):\n%s"
		% [role_title(cur, arena.blue_track), "\n".join(hints)]
	)


static func role_title(state: String, blue_track: String) -> String:
	## Blue on track B is underneath (or caught) unless the position is standing.
	if blue_track != "B":
		return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
	if GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES.has(state):
		return str(GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES[state])
	if state.begins_with("SUBMIT_"):
		return "Defending: %s" % OriginalRoutes.title(state)
	if state.begins_with("GROUND_"):
		return "Bottom: %s" % OriginalRoutes.title(state)
	return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
