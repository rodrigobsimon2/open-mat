class_name ArenaStatusText
extends RefCounted
## Moves available in the current position, shown by the Start menu (Golpes).
## Example: label.text = ArenaStatusText.moves(arena)


static func moves(arena: GrapplingArena) -> String:
	var cur: String = arena.state_machine.current_state
	var hints: PackedStringArray = PackedStringArray()
	if arena.submission_minigame.active:
		if arena.contest != null and arena.contest.player_is_attacker:
			return LocalText.message("RS: full push catches the red arc, a light push stays on it.\n") + "\n".join(ArenaHints.for_state(arena.routes_for(cur), cur))
		return LocalText.message("Submission defense   •   RS: steer your blue arc away from the red arc.")
	if ControlScheme.upright(cur):
		hints.append(LocalText.message("  • [LS] Walk"))
	hints.append_array(ArenaHints.for_state(arena.routes_for(cur), cur))
	hints.append(LocalText.message("  • [R2] Defend, as Red starts a move"))
	return (
		LocalText.message("Position: %s\n\nAvailable moves (DualSense):\n%s")
		% [LocalText.message(role_title(cur, arena.blue_track)), "\n".join(hints)]
	)


static func role_title(state: String, blue_track: String) -> String:
	## Blue on track B is underneath (or caught) unless the position is standing.
	if blue_track != "B":
		return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
	if GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES.has(state):
		return str(GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES[state])
	if state.begins_with("SUBMIT_"):
		return LocalText.message("Defending: %s") % OriginalRoutes.title(state)
	if state.begins_with("GROUND_"):
		return LocalText.message("Bottom: %s") % OriginalRoutes.title(state)
	return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
