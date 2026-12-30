extends "res://tools/measure_ufc1_ground.gd"
## The same for the techniques of BeJJ (tools/bejj_table.gd): which moves of the game each can stand in
## for, the moves the game did not have, and the holds and the position only they lead to.
## Writes assets/bejj_moves.json, read by BejjMoves.
## godot --headless --path godot -s tools/measure_bejj_motion.gd

## BeJJ's guards and backs are its own: the blend grows with the distance (OriginalRoutes.blend_sec).
const MAX_START_M: float = 0.44
const MAX_END_M: float = 0.46
## A clip that lands this much further off when turned the way of the first one of its trade keeps its
## own way, as a route apart.
const TURNED_M: float = 0.05
## Two that settle further off, looked at on 29/12/2026: from the leg drag he drops onto the side, and
## rolled over by the omoplata the other lies the other way round, head to feet (operator 29/12/2026:
## "tem que cair nos 100kg não no turtle"). The leg hug and the pendulum sweeps end in the mount with
## the legs underneath still open.
const FAR_ENDS: Dictionary = {
	"GROUND_DELARIVAGUARD>GROUND_SIDECTRL": 0.50,
	"GROUND_DELARIVAGUARD>NEUTRAL": OriginalRoutes.MAX_STANDING_END_ERROR_M,
	"GROUND_OPENGUARDCLINCH>GROUND_SIDECTRL": 0.56,
	"GROUND_OPENGUARDCLINCH>GROUND_MOUNT": 0.48
}


func _init() -> void:
	_data_path = BejjMoves.DATA_PATH
	_first_command = 2001
	_action = "bejj"
	super()


func _measure() -> Dictionary:
	var holds: Dictionary = {}
	for card: String in BejjTable.MOVES:
		_match_move(BejjTable.clip(card), (BejjTable.MOVES[card] as Array).slice(2))
	for card: String in BejjTable.HOLDS:
		holds[BejjTable.clip(card)] = _match_hold(BejjTable.clip(card), BejjTable.HOLDS[card])
	_add_ways_out()
	var sprawl: float = _standing_error(BejjTable.clip(BejjTable.SPRAWL))
	return {
		"takes": _takes,
		"routes": _routes,
		"holds": holds,
		"states": _states(),
		"cameras": _cameras(),
		"sprawl": {"end_error_m": sprawl}
	}


## In BeJJ's clips track A is who does the technique, on top or underneath.
func _clip_track(row: Array) -> String:
	return row[4] if row.size() > 4 else "A"


## The trades UFC Mobile 1 brought are moves of the game by now.
func _is_model(clip: String) -> bool:
	return not BejjMoves.is_own(clip)


func _is_new_hold(hold: String) -> bool:
	return hold in BejjTable.NEW_HOLDS


func _start_limit(_state: String) -> float:
	return MAX_START_M


func _end_limit(state: String, next: String) -> float:
	return FAR_ENDS.get("%s>%s" % [state, next], MAX_END_M)


## The new positions wait in clips of this bank, which the game only knows once this has run.
func _error(
	clip: String, track: String, time: float, clip_side: int, state: String, role: String, side: int
) -> float:
	if not BejjTable.PLACES.has(state):
		return super(clip, track, time, clip_side, state, role, side)
	return snappedf(
		PoseFit.distance(
			_pose(clip, track, time, clip_side),
			_pose(BejjTable.PLACES[state]["idle"], role, 0.0, side)
		),
		0.001
	)


func _idle_near(_clip: String, _time: float, _state: String) -> Dictionary:
	return {}


## A new move goes from the first of its positions to the nearest of the ones it may end in.
func _match_move(clip: String, row: Array) -> void:
	var matched: bool = false
	for state: String in row[1]:
		for route: Dictionary in _game_routes(state, row[0], PackedStringArray(row[2]), row[3]):
			matched = _add_take(state, row[0], route, _fit_move(clip, row, state, route)) or matched
	if matched:
		return
	var best: Dictionary = {}
	var route: Dictionary = {}
	for next: String in row[2]:
		for side: int in [1, -1]:
			var fit: Dictionary = _fit_move(clip, row, row[1][0], {"next": next, "side_rel": side})
			if best.is_empty() or _total(fit) < _total(best):
				best = fit
				route = _new_route(row[1][0], row[0], next, row[3], clip, "U")
				route["side"] = side
	_add_route(route, best)


func _match_hold(hold: String, row: Array) -> Dictionary:
	for state: String in row[1]:
		_add_hold_route(hold, [row[0], [state], row[2]], hold + "_ATTEMPT_00")
	return {"track": "A", "wins": 1, "breaks_back": true, "denied": _fit_back(hold, row)}


## A second clip of the same trade is a take of the first, or a route of its own when it only fits
## with the pair turned the other way.
func _add_route(route: Dictionary, fit: Dictionary) -> void:
	for known: Dictionary in _routes:
		if str(known["clip"]).trim_prefix(BejjTable.PREFIX) in BejjTable.ALONE:
			continue
		if ["state", "role", "next", "then"].all(
			func(field: String) -> bool: return known[field] == route[field]
		):
			var turned: Dictionary = _matching(route, fit, known)
			if float(turned["end_error_m"]) > float(fit["end_error_m"]) + TURNED_M:
				continue
			if _add_take(str(route["state"]), str(route["role"]), known, turned):
				return
	route.merge(
		{
			"clip_side": fit["clip_side"],
			"start_error_m": fit["start_error_m"],
			"end_error_m": fit["end_error_m"]
		}
	)
	route["playable"] = (
		fit.has("hold")
		or float(fit["end_error_m"]) <= _end_limit(str(route["state"]), str(route["next"]))
	)
	_routes.append(route)
	_takes[TransitionDefense.key(str(route["state"]), str(route["role"]), str(route["clip"]))] = [
		fit
	]
	if float(fit["start_error_m"]) > _start_limit(str(route["state"])):
		_routes.erase(route)
		_takes.erase(
			TransitionDefense.key(str(route["state"]), str(route["role"]), str(route["clip"]))
		)
		print(
			(
				"no place\t%s %s -> %s\t%s\t%.2f"
				% [
					route["state"],
					route["role"],
					route["next"],
					route["clip"],
					fit["start_error_m"]
				]
			)
		)


func _matching(route: Dictionary, fit: Dictionary, known: Dictionary) -> Dictionary:
	if fit.has("hold") or int(route["side"]) == int(known["side"]):
		return fit
	var row: Array = [route["role"], [], [], route["then"]]
	return _fit_move(
		str(fit["clip"]),
		row,
		str(route["state"]),
		{"next": route["next"], "side_rel": known["side"]}
	)


## In BeJJ's own holds the attacker lets go and the defender gets out to where it came from.
func _add_ways_out() -> void:
	var done: Array[String] = []
	for entered: Dictionary in _routes.filter(
		func(route: Dictionary) -> bool: return _is_new_hold(str(route["next"]))
	):
		if str(entered["next"]) in done:
			continue
		done.append(str(entered["next"]))
		var hold: String = str(entered["clip"]).trim_suffix("_ATTEMPT_00")
		for row: Array in [["A", "R", "_ATTEMPT_01"], ["B", "D", "_BREAK"]]:
			var attacker: String = str(entered["role"])
			var then: String = attacker if row[0] == "A" else GrapplingArena._other_track(attacker)
			var route: Dictionary = _new_route(
				str(entered["next"]), row[0], str(entered["state"]), then, hold + row[2], row[1]
			)
			route.merge(
				{
					"blue": row[0],
					"clip_side": 1,
					"start_error_m": 0.0,
					"end_error_m": entered["start_error_m"],
					"playable": true,
					"side": entered["side"]
				},
				true
			)
			_routes.append(route)


func _states() -> Dictionary:
	var states: Dictionary = {}
	for state: String in BejjTable.PLACES:
		var place: Dictionary = BejjTable.PLACES[state]
		states[state] = {"idle": place["idle"], "finish": "", "like": place["like"]}
	for card: String in BejjTable.HOLDS:
		var row: Array = BejjTable.HOLDS[card]
		if _is_new_hold(row[2]):
			states[row[2]] = {
				"idle": "%s_STAGE_%d" % [BejjTable.clip(card), STAGES],
				"finish": BejjTable.clip(card) + "_WIN_1"
			}
	return states


## Where the cameras of the position each new one is like sit in the space of its wait: "game's|wait's".
func _cameras() -> Dictionary:
	var found: Dictionary = {}
	for place: Dictionary in BejjTable.PLACES.values():
		var game: String = GrapplingArena.idle_clip(place["like"])
		for side: int in [1, -1]:
			var key: String = "%s|%s" % [game, UfcGround.oriented(place["idle"], side < 0)]
			found[key] = _camera_place(game, place["idle"], side)
	return found


func _camera_place(game: String, wait: String, side: int) -> Array:
	var fit: Transform3D = PairedPoseAlignment.fit(
		_pose(game, "A", 0.0, 1), _pose(wait, "A", 0.0, side)
	)
	return [
		snappedf(fit.origin.x, 0.001),
		snappedf(fit.origin.z, 0.001),
		snappedf(rad_to_deg(fit.basis.get_euler().y), 0.1)
	]
