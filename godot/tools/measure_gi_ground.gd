extends "res://tools/measure_ufc1_ground.gd"
## The same for the techniques of the gi (tools/gi_ground_table.gd): which moves of the game each can
## stand in for in a gi bout, and the holds only the gi has. In BeJJ's clips track A is always who
## does the technique, on top or underneath. In a gi bout the pair waits in BeJJ's own waits
## (GiWaits), so the clips are measured from those. Writes assets/gi_ground.json, read by UfcGround.
## godot --headless --path godot -s tools/measure_gi_ground.gd

## The bank's guards and backs are its own: the blend grows with the distance (OriginalRoutes.blend_sec).
const MAX_START_M: float = 0.45
const MAX_STANDING_START_M: float = OriginalRoutes.MAX_START_ERROR_M
const MAX_END_M: float = 0.52
## A throw may end with the thrower on his feet: he comes down with the blend, up to half a second.
const MAX_THROW_END_M: float = 0.70
## A hold this far from the pose of the game's own cannot be left by the game's clips.
const MAX_HOLD_OFF_M: float = 0.36

## Position -> {clip, side: the side of the clip that is the game's own}.
var _waits: Dictionary = {}


func _init() -> void:
	_data_path = UfcGround.GI_DATA_PATH
	_libraries = ExtraMotion.LIBRARY_PATHS + ExtraMotion.GI_LIBRARY_PATHS
	_first_command = 1951
	_action = "gi"
	super()


func _measure() -> Dictionary:
	for state: String in GiGroundTable.WAITS:
		_waits[state] = _wait_of(state)
	for card: String in GiGroundTable.MOVES:
		_match_move(GiGroundTable.clip(card), GiGroundTable.MOVES[card])
	for card: String in GiGroundTable.BACKWARDS:
		_match_move(GiGroundTable.backwards(card), GiGroundTable.BACKWARDS[card])
	_match_grips()
	var holds: Dictionary = {}
	for card: String in GiGroundTable.HOLDS:
		var hold: String = GiGroundTable.clip(card)
		holds[hold] = _match_hold(hold, GiGroundTable.HOLDS[card])
	_add_ways_out()
	_add_stand_ups()
	return {
		"takes": _takes, "routes": _routes, "holds": holds, "states": _states(), "waits": _waits, "blocks": _blocks(),
		"answers": _answers(), "like": GiGroundTable.POSITIONS, "cameras": _cameras(),
	}


## The side of the wait that looks like the game's own idle; a position only the gi has is its own.
func _wait_of(state: String) -> Dictionary:
	var clip: String = GiGroundTable.wait(state)
	var found: Dictionary = {"clip": clip, "busy": Array(GiGroundTable.busy(state)), "side": 1, "error_m": 0.0}
	if GiGroundTable.POSITIONS.has(state):
		return found
	var game: PackedVector3Array = _pose(GrapplingArena.idle_clip(state), "A", 0.0, 1)
	found["error_m"] = INF
	for side: int in [1, -1]:
		var error: float = snappedf(PoseFit.distance(_pose(clip, "A", 0.0, side), game), 0.001)
		if error < float(found["error_m"]):
			found.merge({"side": side, "error_m": error}, true)
	print("wait\t%s\t%s" % [state, found])
	return found


## The pair as it waits in a position of a gi bout, seen by the fighter on `role`.
func _waiting_pose(state: String, role: String, side: int) -> PackedVector3Array:
	if not _waits.has(state):
		return _pose(GrapplingArena.idle_clip(state), role, 0.0, side)
	return _pose(str(_waits[state]["clip"]), role, 0.0, side * int(_waits[state]["side"]))


func _error(clip: String, track: String, time: float, clip_side: int, state: String, role: String, side: int) -> float:
	return snappedf(PoseFit.distance(_pose(clip, track, time, clip_side), _waiting_pose(state, role, side)), 0.001)


## Changes of guard: the one underneath takes the next, the one on top strips the grips.
func _match_grips() -> void:
	for state: String in GiGroundTable.GRIP_ENTRIES:
		_match_move(GiGroundTable.entry(state), ["A", GiGroundTable.STANDING, PackedStringArray([state]), "A"])
	for regrip: Array in GiGroundTable.REGRIPS:
		_match_move(GiGroundTable.regrip(regrip[1]), ["B", [regrip[0]], [regrip[1]], "B"])
	for state: String in GiGroundTable.GRIP_BREAKS:
		_match_move(GiGroundTable.clip(GiGroundTable.GRIP_BREAKS[state]), ["A", [state], ["GROUND_OPENGUARD"], "A"])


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
	if hold.trim_prefix(GiGroundTable.PREFIX) in GiGroundTable.OWN_WAYS_OUT:
		return {"track": "A", "wins": 1, "breaks_back": true, "games_escape": false, "denied": _fit_back(hold, row)}
	var off: float = _fit_hold(hold, row, row[1][0], {"next": row[2], "side_rel": 1})["end_error_m"]
	if off > MAX_HOLD_OFF_M:
		push_error("%s ends %.2f m from the game's hold: expected it in OWN_WAYS_OUT" % [hold, off])
	return {"track": "A", "wins": 1, "games_escape": true}


func _add_route(route: Dictionary, fit: Dictionary) -> void:
	super(route, fit)
	if not route.has("playable"):
		return  # a further take of a trade already there
	var fits: bool = float(fit["start_error_m"]) <= _start_limit(str(route["state"]))
	route["playable"] = fits and (fit.has("hold") or float(fit["end_error_m"]) <= _end_limit(str(route["state"]), str(route["next"])))
	if not route["playable"]:
		_routes.erase(route)
		print("no place\t%s %s -> %s\t%s\t%.2f\t%.2f" % [route["state"], route["role"], route["next"], route["clip"], fit["start_error_m"], fit["end_error_m"]])
		_takes.erase(TransitionDefense.key(str(route["state"]), str(route["role"]), str(route["clip"])))


## The hold's clips are placed by its own first pose, whichever side the first clip of it had.
func _matching(route: Dictionary, fit: Dictionary, known: Dictionary) -> Dictionary:
	if fit.has("hold") or int(route["side"]) == int(known["side"]):
		return fit
	var row: Array = [route["role"], [], [], route["then"]]
	return _fit_move(str(fit["clip"]), row, str(route["state"]), {"next": route["next"], "side_rel": known["side"]})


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


## Getting up from a position only the gi has is getting up from the one it is like.
func _add_stand_ups() -> void:
	for state: String in GiGroundTable.POSITIONS:
		for role: String in ["A", "B"]:
			for known: Dictionary in _game_routes(GiGroundTable.POSITIONS[state], role, PackedStringArray(["NEUTRAL"]), "A").slice(0, 1):
				var route: Dictionary = _new_route(state, role, "NEUTRAL", "A", str(known["clip"]), "U")
				var blue: String = str(known.get("blue", role))
				var errors: Array = [1, -1].map(func(side: int) -> float: return _error(str(known["clip"]), blue, 0.0, side, state, role, 1))
				var way: int = 1 if float(errors[0]) <= float(errors[1]) else -1
				route.merge({"blue": blue, "clip_side": way, "start_error_m": errors.min(), "end_error_m": float(known.get("settle_sec", 0.0)), "playable": true, "side": 1}, true)
				_routes.append(route)


## Position -> who defends (A on top) -> [{clip, side}].
func _blocks() -> Dictionary:
	var found: Dictionary = {}
	for state: String in GiGroundTable.BLOCKS:
		found[state] = {}
		for role: String in GiGroundTable.BLOCKS[state]:
			found[state][role] = (GiGroundTable.BLOCKS[state][role] as Array).map(func(card: String) -> Dictionary: return _block_of(state, card))
	return found


func _block_of(state: String, card: String) -> Dictionary:
	var clip: String = GiGroundTable.block(card)
	var errors: Array = [1, -1].map(func(side: int) -> float: return _error(clip, "A", 0.0, side, state, "A", 1))
	var way: int = 1 if float(errors[0]) <= float(errors[1]) else -1
	var ends: float = _error(clip, "A", _length(clip), way, state, "A", 1)
	print("block\t%s\t%s\t%.2f\t%.2f" % [state, clip, errors.min(), ends])
	return {"clip": clip, "side": way, "start_error_m": errors.min(), "end_error_m": ends}


## What the one attacked in a grip plays when he turns a throw of the gi around (TransitionDefense): one
## of BeJJ's counter cards, taking turns, by the throw's key.
func _answers() -> Dictionary:
	var found: Dictionary = {}
	var counters: Array = GiGroundTable.COUNTERS.keys().map(func(card: String) -> Dictionary: return _counter_of(card))
	for route: Dictionary in _routes:
		if RouteTags.is_standing(str(route["state"])) and str(route["then"]) == "A" and str(route["next"]).begins_with("GROUND_"):
			found[TransitionDefense.key(route["state"], route["role"], route["clip"])] = counters[found.size() % counters.size()]
	return found


func _counter_of(card: String) -> Dictionary:
	var from: String = GiGroundTable.GRIPS[0]
	var clip: String = GiGroundTable.clip(card)
	var next: String = GiGroundTable.COUNTERS[card]
	var fits: Array = [1, -1].map(func(side: int) -> Dictionary: return _fit_move(clip, ["A", [from], [next], "A"], from, {"next": next, "side_rel": side}))
	var at: int = 0 if _total(fits[0]) <= _total(fits[1]) else 1
	print("counter\t%s\t%s" % [next, fits[at]])
	return {"reverse": clip, "counter_side": fits[at]["clip_side"], "reverse_side": [1, -1][at], "reverse_then": "B", "reverse_next": next}


## Where the game's cameras of a position sit in the space of the gi's wait: "game's|wait's".
func _cameras() -> Dictionary:
	var found: Dictionary = {}
	for state: String in _waits:
		var game: String = GrapplingArena.idle_clip(str(GiGroundTable.POSITIONS.get(state, state)))
		var side: int = _waits[state]["side"]
		var fit: Transform3D = PairedPoseAlignment.fit(_pose(game, "A", 0.0, 1), _pose(str(_waits[state]["clip"]), "A", 0.0, side))
		found["%s|%s" % [game, UfcGround.oriented(str(_waits[state]["clip"]), side < 0)]] = [snappedf(fit.origin.x, 0.001), snappedf(fit.origin.z, 0.001), snappedf(rad_to_deg(fit.basis.get_euler().y), 0.1)]
	return found


func _states() -> Dictionary:
	var states: Dictionary = {}
	for state: String in GiGroundTable.POSITIONS:
		states[state] = {"idle": GiGroundTable.wait(state), "finish": ""}
	for card: String in GiGroundTable.HOLDS:
		var state: String = GiGroundTable.HOLDS[card][2]
		if _is_new_hold(state) and not states.has(state):
			var hold: String = GiGroundTable.clip(card)
			states[state] = {"idle": "%s_STAGE_%d" % [hold, STAGES], "finish": hold + "_WIN_1"}
	return states
