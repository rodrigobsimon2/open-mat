extends SceneTree
## Lists every position and role with the pad input of each route, so dead
## ends, one-sided moves and routes without an input can be reviewed at once.
## Columns: state, role, input, slot, clip, next, then, end side, clip side,
## start error, end error. An empty input means the route has no gesture.
## Run with: godot --headless --path godot -s tools/dump_position_graph.gd


func _init() -> void:
	for state: String in _states():
		for role: String in ["A", "B"]:
			_print_position(state, role)
	quit()


func _states() -> PackedStringArray:
	var states: Dictionary[String, bool] = {}
	for state: String in GrapplingArena.ROUTES.STATE_TRANSITIONS:
		states[state] = true
	for state: String in GrapplingArena.ROUTES.BOTTOM_TRANSITIONS:
		states[state] = true
	for route: Dictionary in OriginalRoutes.data().get("routes", []):
		states[str(route["state"])] = true
		states[str(route["next"])] = true
	return PackedStringArray(states.keys())


func _print_position(state: String, role: String) -> void:
	var routes: Dictionary = GrapplingArena._routes_for_track(state, role)
	var inputs: Dictionary[String, String] = {}
	for binding: ControlScheme.Binding in ControlScheme.layout(routes, state):
		inputs[binding.slot] = binding.input
	if routes.is_empty():
		print("\t".join(PackedStringArray([state, role, "", "(no routes)"])))
	for slot: String in routes:
		var route: Dictionary = routes[slot]
		print("\t".join(PackedStringArray([
			state, role, inputs.get(slot, ""), slot, str(route.get("clip", "")),
			str(route.get("next", "")), str(route.get("then", "A")),
			str(ControlScheme.end_side(route)), str(route.get("clip_side", 1)),
			str(route.get("start_error_m", "")), str(route.get("end_error_m", "")),
			str(route.get("label", "")),
		])))
