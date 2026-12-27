extends "res://tools/measure_ufc1_ground.gd"
## The same for the techniques of the gi (tools/gi_ground_table.gd): which moves of the game each can
## stand in for in a gi bout, and the holds only the gi has. In BeJJ's clips track A is always who
## does the technique, on top or underneath. Writes assets/gi_ground.json, read by UfcGround.
## godot --headless --path godot -s tools/measure_gi_ground.gd

## The bank's guards and backs are its own: the blend grows with the distance (OriginalRoutes.blend_sec).
const MAX_START_M: float = 0.45
const MAX_STANDING_START_M: float = OriginalRoutes.MAX_START_ERROR_M
const MAX_END_M: float = 0.35
const MAX_THROW_END_M: float = 0.40


func _init() -> void:
	_data_path = UfcGround.GI_DATA_PATH
	_libraries = ExtraMotion.LIBRARY_PATHS + ExtraMotion.GI_LIBRARY_PATHS
	_first_command = 1951
	_action = "gi"
	super()


func _measure() -> Dictionary:
	for card: String in GiGroundTable.MOVES:
		_match_move(GiGroundTable.clip(card), GiGroundTable.MOVES[card])
	var holds: Dictionary = {}
	for card: String in GiGroundTable.HOLDS:
		var hold: String = GiGroundTable.clip(card)
		holds[hold] = _match_hold(hold, GiGroundTable.HOLDS[card])
	_add_ways_out()
	return {"takes": _takes, "routes": _routes, "holds": holds, "states": _states()}


func _clip_track(_row: Array) -> String:
	return "A"


## The trades UFC Mobile 1 brought are routes of the game by now.
func _is_model(clip: String) -> bool:
	return not clip.begins_with(UfcGround.GI_PREFIX)


func _is_new_hold(hold: String) -> bool:
	return GiGroundTable.own(hold)


func _start_limit(state: String) -> float:
	return MAX_STANDING_START_M if RouteTags.is_standing(state) else MAX_START_M


func _end_limit(state: String, _next: String) -> float:
	return MAX_THROW_END_M if RouteTags.is_standing(state) else MAX_END_M


func _match_hold(hold: String, row: Array) -> Dictionary:
	if _is_new_hold(row[2]):
		for state: String in row[1]:
			_add_hold_route(hold, [row[0], [state], row[2]], hold + "_ATTEMPT_00")
		return {"track": "A", "wins": 1, "breaks_back": true, "games_escape": false, "denied": _fit_back(hold, row)}
	for state: String in row[1]:
		for route: Dictionary in _game_routes(state, row[0], PackedStringArray([row[2]]), "A"):
			_add_take(state, row[0], route, _fit_hold(hold, row, state, route))
	if not _takes.values().any(func(takes: Array) -> bool: return takes.any(func(take: Dictionary) -> bool: return take.get("hold", "") == hold)):
		_add_hold_route(hold, row, hold + "_ATTEMPT_00")
	return {"track": "A", "wins": 1, "games_escape": true}


func _add_route(route: Dictionary, fit: Dictionary) -> void:
	super(route, fit)
	if not route.has("playable"):
		return  # a further take of a trade already there
	var fits: bool = float(fit["start_error_m"]) <= _start_limit(str(route["state"]))
	route["playable"] = fits and float(fit["end_error_m"]) <= _end_limit(str(route["state"]), str(route["next"]))
	if not route["playable"]:
		_routes.erase(route)
		print("no place\t%s %s -> %s\t%s\t%.2f\t%.2f" % [route["state"], route["role"], route["next"], route["clip"], fit["start_error_m"], fit["end_error_m"]])
		_takes.erase(TransitionDefense.key(str(route["state"]), str(route["role"]), str(route["clip"])))


## The hold's clips are placed by its own first pose, whichever side the first clip of it had.
func _matching(route: Dictionary, fit: Dictionary, known: Dictionary) -> Dictionary:
	if fit.has("hold") or int(route["side"]) == int(known["side"]):
		return fit
	var card: String = str(fit["clip"]).trim_prefix(GiGroundTable.PREFIX)
	return _fit_move(str(fit["clip"]), GiGroundTable.MOVES[card], str(route["state"]), {"next": route["next"], "side_rel": known["side"]})


func _idle_near(_clip: String, _time: float, _state: String) -> Dictionary:
	return {}


## In the gi's own holds the attacker lets go and the defender gets out to where it came from.
func _add_ways_out() -> void:
	var done: PackedStringArray = []
	for entered: Dictionary in _routes.filter(func(route: Dictionary) -> bool: return _is_new_hold(str(route["next"]))):
		if entered["next"] in done:
			continue
		done.append(entered["next"])
		var hold: String = str(entered["clip"]).trim_suffix("_ATTEMPT_00")
		for row: Array in [["A", "R", "_ATTEMPT_01"], ["B", "D", "_BREAK"]]:
			var attacker: String = str(entered["role"])
			var then: String = attacker if row[0] == "A" else GrapplingArena._other_track(attacker)
			var route: Dictionary = _new_route(str(entered["next"]), row[0], str(entered["state"]), then, hold + row[2], row[1])
			route.merge({"blue": row[0], "clip_side": 1, "start_error_m": 0.0, "end_error_m": entered["start_error_m"], "playable": true, "side": entered["side"]}, true)
			_routes.append(route)


func _states() -> Dictionary:
	var states: Dictionary = {}
	for card: String in GiGroundTable.HOLDS:
		var state: String = GiGroundTable.HOLDS[card][2]
		if _is_new_hold(state) and not states.has(state):
			var hold: String = GiGroundTable.clip(card)
			states[state] = {"idle": "%s_STAGE_%d" % [hold, STAGES], "finish": hold + "_WIN_1"}
	return states
