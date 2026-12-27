class_name ArenaStatusText
extends RefCounted
## Moves available in the current position, shown by the Start menu (Golpes).
## Example: label.text = ArenaStatusText.moves(arena)


## Tabs of the pause menu's Moves sheet (MovesSheet), in this order.
const TAB_GROUPS: Array[Array] = [
	["POSITIONS", [ControlScheme.GRIP, ControlScheme.MOVE]],
	["TAKEDOWNS", [ControlScheme.TAKEDOWN]],
	["SUBMISSIONS", [ControlScheme.SUBMISSION]],
	["DEFENSE", [ControlScheme.RELEASE]],
]


static func moves(arena: GrapplingArena) -> String:
	## Plain-text version of sections(): "Position: …" then "[input] what".
	var lines: PackedStringArray = PackedStringArray([LocalText.message("Position: %s") % position_title(arena)])
	for section: Dictionary in sections(arena):
		lines.append("\n" + LocalText.message(str(section["title"])))
		for row: Array in section["rows"]:
			lines.append("  • [%s] %s" % [row[0], LocalText.message(str(row[1]))])
	return "\n".join(lines)


static func position_title(arena: GrapplingArena) -> String:
	return LocalText.message(role_title(arena.state_machine.current_state, arena.blue_track, arena.ground.gi))


static func sections(arena: GrapplingArena) -> Array[Dictionary]:
	## [{"title", "rows": [[input, label], …]}], empty tabs left out.
	var cur: String = arena.state_machine.current_state
	if arena.submission_minigame.active:
		return [_hold_section(arena, cur)]
	var bindings: Array[ControlScheme.Binding] = ControlScheme.layout(arena.routes_for(cur), cur, arena.turtle_side.side)
	var out: Array[Dictionary] = []
	for tab: Array in TAB_GROUPS:
		var rows: Array = []
		if tab[0] == "POSITIONS" and ControlScheme.upright(cur):
			rows.append(["LS", "Walk"])
		for entry: ControlScheme.Binding in bindings:
			if entry.group in (tab[1] as Array) and entry.input != "":
				rows.append([entry.input, entry.label])
		if tab[0] == "DEFENSE":
			rows.push_front(["R2 + RS", "Reverse it, early in the move"])
			rows.push_front(["R2", "Block, as Red starts a move"])
			if PositionHold.applies_to(cur):
				rows.push_front(["R2", "Hold down to hold the position: blocks Red's moves, costs stamina"])
		if not rows.is_empty():
			out.append({"title": tab[0], "rows": rows})
	return out


static func _hold_section(arena: GrapplingArena, cur: String) -> Dictionary:
	if arena.contest == null or not arena.contest.player_is_attacker:
		return {"title": "SUBMISSION", "rows": [["RS", "Steer your blue arc away from the red arc"]]}
	var rows: Array = [["RS", "Full push catches the red arc, a light push stays on it"]]
	for entry: ControlScheme.Binding in ControlScheme.layout(arena.routes_for(cur), cur, arena.turtle_side.side):
		if entry.input != "":
			rows.append([entry.input, entry.label])
	return {"title": "SUBMISSION", "rows": rows}


static func role_title(state: String, blue_track: String, in_gi: bool = false) -> String:
	## Blue on track B is underneath (or caught) unless the position is standing.
	if in_gi and (GiNames.TITLES.has(state) or GiWaits.like(state) != state):
		var under: bool = blue_track == "B" and state.begins_with("GROUND_")
		return (LocalText.message("Bottom: %s") if under else "%s") % LocalText.message(GiNames.title(state))
	if blue_track != "B":
		return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
	if GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES.has(state):
		return str(GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES[state])
	if state.begins_with("SUBMIT_"):
		return LocalText.message("Defending: %s") % LocalText.message(OriginalRoutes.title(state))
	if state.begins_with("GROUND_"):
		return LocalText.message("Bottom: %s") % LocalText.message(OriginalRoutes.title(state))
	return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
