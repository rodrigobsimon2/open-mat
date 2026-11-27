class_name ArenaStatusText
extends RefCounted
## Controller-only HUD text for the arena; shared by presentation tests.
## Example: hud_label.text = ArenaStatusText.compose(arena)


static func compose(arena: GrapplingArena) -> String:
	var cur: String = arena.state_machine.current_state
	var hints: PackedStringArray = PackedStringArray()
	if cur == "NEUTRAL":
		var distance: float = arena._fighter_distance_m()
		var range_tag: String = " [ALCANCE DE CLINCH OK]" if distance <= GrapplingArena.CLINCH_RANGE_M else " [APROXIME-SE < 1.28m]"
		hints.append("  • [Analógico Esq. (LS)] Movimentação livre pela arena (Distância: %.2f m)%s" % [distance, range_tag])
	hints.append_array(ArenaHints.for_state(arena.routes_for(cur)))
	hints.append("  • [R2 na transição do vermelho] Defender Passagem / Fazer Sprawl em Queda")
	var status_line: String = ("\nStatus: " + arena.last_defense_msg) if arena.last_defense_msg != "" else ""
	return (
		"Open Mat — No-Gi Grappling (PS5 DualSense) — %s\n" % header(arena)
		+ "Posição: %s  |  Clip: %s [%s]\n" % [role_title(cur, arena.blue_track), arena.active_clip, mode(arena)]
		+ status_line + "\n"
		+ "Comandos disponíveis (DualSense):\n" + "\n".join(hints)
	)


static func header(arena: GrapplingArena) -> String:
	var in_hold: bool = arena.state_machine.current_state.begins_with("SUBMIT_")
	if in_hold and (arena.submission_by_red or arena.train_submission_defense):
		return "Defenda a finalização com o RS!"
	var cpu: String = " vs. CPU nível %d" % arena.opponent_level if arena.opponent_ai else ""
	return "Você controla o Lutador AZUL" + cpu


static func mode(arena: GrapplingArena) -> String:
	if not arena.is_transitioning:
		return "ESTABILIZADO"
	if arena.transition_by_red and arena.defense_window_open():
		return "VERMELHO ATACA (%d f) -> Aperte R2 p/ Defender!" % (arena._defense_window_frames() - arena.transition_frames)
	return "TRANSIÇÃO DO VERMELHO" if arena.transition_by_red else "EM TRANSIÇÃO"


static func role_title(state: String, blue_track: String) -> String:
	## Blue on track B is underneath (or caught) unless the position is standing.
	if blue_track != "B":
		return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
	if GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES.has(state):
		return str(GrapplingArena.ROUTES.BOTTOM_ROLE_TITLES[state])
	if state.begins_with("SUBMIT_"):
		return "Defendendo: %s" % OriginalRoutes.title(state)
	if state.begins_with("GROUND_"):
		return "Por Baixo: %s" % OriginalRoutes.title(state)
	return str(GrapplingArena.STATE_ROLE_TITLES.get(state, OriginalRoutes.title(state)))
