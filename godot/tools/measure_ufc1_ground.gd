extends SceneTree
## Finds, for every ground clip of EA Sports UFC (tools/ufc1_ground_table.gd), the moves of the game
## it can stand in for: same position, same fighter, same outcome, and a start and end close to our
## idles (PoseFit, as measure_original_routes.gd). A trade the game does not have becomes a route.
## Writes assets/ufc1_ground.json, read by UfcGround and StagedHold.
## godot --headless --path godot -s tools/measure_ufc1_ground.gd

const MAX_ERROR_M: float = 0.30
const MAX_DENIED_START_M: float = 0.40
## The bank's idle follows a clip only where the clip really ends in it.
const MAX_IDLE_ERROR_M: float = 0.12
## Getting up, one of the two still rises when the clip ends: the blend into the stance goes on with it.
const MAX_RISING_ERROR_M: float = 0.75
## Commands of the new routes: outside the original's tables, so ControlScheme gives them a free input.
const FIRST_COMMAND: int = 1901
const STAGES: int = 5
## A break that ends with a head lower than this ends on the mat: the pair needs time to stand up.
const STANDING_HEAD_M: float = 1.2
## A head that falls this fast from above this height is thrown at the mat.
const SLAM_SPEED: float = 4.0
const SLAM_HEIGHT_M: float = 0.9
## What tools/measure_gi_ground.gd sets for the other bank.
var _data_path: String = UfcGround.DATA_PATH
var _libraries: Array[String] = ExtraMotion.LIBRARY_PATHS
var _first_command: int = FIRST_COMMAND
var _action: String = "ufc1"
var _rig: FighterRig
var _poses: Dictionary = {}
var _takes: Dictionary = {}
var _routes: Array[Dictionary] = []
## Hold -> the side the game's own hold is on, seen from the clip's.
var _hold_sides: Dictionary = {}


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_rig = FighterRig.new()
	root.add_child(_rig)
	_rig.setup(Color.WHITE)
	SubmissionFinish.install(_rig)
	for library: String in _libraries:
		ExtraMotion.install(_rig, library)
	var found: Dictionary = _measure()
	FileAccess.open(_data_path, FileAccess.WRITE).store_string(JSON.stringify(found, " ", true) + "\n")
	_tell(found)
	quit()


func _measure() -> Dictionary:
	for clip: String in Ufc1GroundTable.MOVES:
		_match_move(clip, Ufc1GroundTable.MOVES[clip])
	var holds: Dictionary = {}
	for hold: String in Ufc1GroundTable.HOLDS:
		holds[hold] = _match_hold(hold, Ufc1GroundTable.HOLDS[hold])
		holds[hold]["leaves"] = HoldLeaves.new(_rig, hold, holds[hold]["track"], _hold_sides[hold]).measure(Ufc1GroundTable.HOLDS[hold][2])
		holds[hold]["break_error_m"] = _break_error(hold, Ufc1GroundTable.HOLDS[hold])
	_add_inverted_triangle()
	return {"takes": _takes, "routes": _routes, "holds": holds, "denied": _denied(), "states": _states(), "cameras": _cameras()}


## Whether a route already in the game can lend its command to a clip of the bank.
func _is_model(clip: String) -> bool:
	return not clip.begins_with(UfcGround.PREFIX)


## The track of the bank's clip played by who acts: here, the one he has in the position.
func _clip_track(row: Array) -> String:
	return row[0]


## A hold the game did not have: the bank's own pose is where it ends.
func _is_new_hold(hold: String) -> bool:
	return hold == Ufc1GroundTable.INVERTED_TRIANGLE


func _start_limit(_state: String) -> float:
	return MAX_ERROR_M


func _end_limit(_state: String, next: String) -> float:
	return MAX_RISING_ERROR_M if next == "NEUTRAL" else MAX_ERROR_M


func _tell(found: Dictionary) -> void:
	for key: String in found["takes"]:
		for take: Dictionary in found["takes"][key]:
			print("take\t%s\t%s\t%.2f\t%.2f\t%s" % [key, take["clip"], take["start_error_m"], take["end_error_m"], take.get("idle", "")])
	for route: Dictionary in found["routes"]:
		print("route\t%s %s -> %s %s\t%s\t%.2f\t%.2f" % [route["state"], route["role"], route["next"], route["then"], route["clip"], route["start_error_m"], route["end_error_m"]])
	for hold: String in found["holds"]:
		print("hold\t%s\t%s" % [hold, found["holds"][hold]])
	for state: String in found.get("denied", {}):
		print("denied\t%s\t%s" % [state, found["denied"][state]])


## The takes of one move, and a new route where no move of the game does the same.
func _match_move(clip: String, row: Array) -> void:
	var matched: bool = false
	for state: String in row[1]:
		for route: Dictionary in _game_routes(state, row[0], row[2], row[3]):
			matched = _add_take(state, row[0], route, _fit_move(clip, row, state, route)) or matched
	if matched:
		return
	var route: Dictionary = _new_route(row[1][0], row[0], row[2][0], row[3], clip, "U")
	var best: Dictionary = {}
	for side: int in [1, -1]:
		var fit: Dictionary = _fit_move(clip, row, row[1][0], {"next": row[2][0], "side_rel": side})
		if best.is_empty() or _total(fit) < _total(best):
			best = fit
			route["side"] = side
	_add_route(route, best)


func _fit_move(clip: String, row: Array, state: String, route: Dictionary) -> Dictionary:
	var best: Dictionary = {}
	for clip_side: int in [1, -1]:
		var fit: Dictionary = {
			"clip": clip, "clip_side": clip_side, "blue": _clip_track(row),
			"start_error_m": _error(clip, _clip_track(row), 0.0, clip_side, state, row[0], 1),
			"end_error_m": _end_error(clip, _clip_track(row), clip_side, str(route["next"]), row[3], ControlScheme.end_side(route)),
		}
		if best.is_empty() or _total(fit) < _total(best) - 0.01:
			best = fit
	best.merge(_idle_near(clip, _length(clip), str(route["next"])))
	var block: String = clip.trim_suffix("_00") + "_01"
	if _rig.has_clip(block + "_A"):
		best["block"] = block
		var back: Dictionary = _idle_near(block, _length(block), state)
		best["block_idle"] = back.get("idle", "")
		best["block_idle_side"] = back.get("idle_side", 1)
	return best


## A hold starts as one move and ends, stage by stage, in the pose the game's own hold keeps.
func _match_hold(hold: String, row: Array) -> Dictionary:
	var clip: String = hold + "_ATTEMPT_00"
	var matched: bool = false
	for state: String in row[1]:
		for route: Dictionary in _game_routes(state, row[0], PackedStringArray([row[2]]), "A"):
			var fit: Dictionary = _fit_hold(hold, row, state, route)
			matched = _add_take(state, row[0], route, fit) or matched
	if not matched:
		_add_hold_route(hold, row, clip)
	var wins: int = 2 if _rig.has_clip(hold + "_WIN_2_A") else 1
	return {"track": _clip_track(row), "wins": wins, "slam": _throws(hold + "_BREAK"), "denied": _fit_back(hold, row)}


func _add_hold_route(hold: String, row: Array, clip: String) -> void:
	var route: Dictionary = _new_route(row[1][0], row[0], row[2], "A", clip, "S")
	var best: Dictionary = {}
	for side: int in [1, -1]:
		var fit: Dictionary = _fit_hold(hold, row, row[1][0], {"next": row[2], "side_rel": side})
		if best.is_empty() or _total(fit) < _total(best):
			best = fit
			route["side"] = side
	if _is_new_hold(row[2]):
		route["side"] = best["clip_side"]  # the hold's own clips are its canonical side
	_add_route(route, best)


## The attempt denied: how far from the position it came from it ends, and in which of the bank's idles.
func _fit_back(hold: String, row: Array) -> Dictionary:
	var clip: String = hold + "_ATTEMPT_01"
	var error: float = INF
	for state: String in row[1]:
		for side: int in [1, -1]:
			error = minf(error, _error(clip, _clip_track(row), _length(clip), side, state, row[0], 1))
	var back: Dictionary = _idle_near(clip, _length(clip), row[1][0])
	back["end_error_m"] = error
	return back


## The hold broken: how far from the stance a pair that is still on the mat ends, 0 for one on its feet.
func _break_error(hold: String, row: Array) -> float:
	var clip: String = hold + "_BREAK"
	var lowest: float = INF
	for who: String in ["A", "B"]:
		_rig.pose_clip_at(clip + "_" + who, false, _length(clip))
		lowest = minf(lowest, _rig.get_bone_world_position("Bip Head").y)
	if lowest >= STANDING_HEAD_M:
		return 0.0
	var stance: PackedVector3Array = _pose(GrapplingArena.idle_clip("NEUTRAL"), "A", 0.0, 1)
	return snappedf(PoseFit.distance(_pose(clip, _clip_track(row), _length(clip), 1), stance), 0.001)


func _fit_hold(hold: String, row: Array, state: String, route: Dictionary) -> Dictionary:
	var best: Dictionary = {}
	for clip_side: int in [1, -1]:
		var end: float = 0.0
		if not _is_new_hold(row[2]):
			end = _error("%s_STAGE_%d" % [hold, STAGES], _clip_track(row), 0.0, clip_side, row[2], "A", ControlScheme.end_side(route))
		var fit: Dictionary = {
			"clip": hold + "_ATTEMPT_00", "clip_side": clip_side, "blue": _clip_track(row), "hold": hold,
			"start_error_m": _error(hold + "_ATTEMPT_00", _clip_track(row), 0.0, clip_side, state, row[0], 1), "end_error_m": snappedf(end, 0.001),
		}
		if best.is_empty() or _total(fit) < _total(best) - 0.01:
			best = fit
	_hold_sides[hold] = int(best["clip_side"]) * ControlScheme.end_side(route)
	return best


## Routes the game plays from a position that end where the clip ends.
func _game_routes(state: String, role: String, next: PackedStringArray, then: String) -> Array[Dictionary]:
	var found: Array[Dictionary] = []
	var table: Dictionary = GrapplingArena._routes_for_track(state, role)
	for slot: String in table:
		var route: Dictionary = table[slot]
		var lands: bool = str(route.get("then", "A")) == then or str(route.get("next", "")) == "NEUTRAL"
		if str(route.get("next", "")) in next and lands and _is_model(str(route["clip"])):
			found.append(route)
	return found


func _add_take(state: String, role: String, route: Dictionary, fit: Dictionary) -> bool:
	var limit: float = INF if fit.has("hold") else _end_limit(state, str(route["next"]))
	if float(fit["start_error_m"]) > _start_limit(state) or float(fit["end_error_m"]) > limit:
		return false
	var key: String = TransitionDefense.key(state, role, str(route["clip"]))
	var takes: Array = _takes.get_or_add(key, [])
	if not takes.any(func(take: Dictionary) -> bool: return take["clip"] == fit["clip"]):
		takes.append(fit)
	return true


func _new_route(state: String, role: String, next: String, then: String, clip: String, kind: String) -> Dictionary:
	var command: int = _first_command + _routes.size()
	return {"state": state, "role": role, "kind": kind, "cmd": command, "action": _action, "clip": clip, "next": next, "then": then, "blue": role, "side": 1}


## A second clip of the same new trade is a take of the first.
func _add_route(route: Dictionary, fit: Dictionary) -> void:
	for known: Dictionary in _routes:
		if ["state", "role", "next", "then"].all(func(field: String) -> bool: return known[field] == route[field]):
			_add_take(str(route["state"]), str(route["role"]), known, _matching(route, fit, known))
			return
	route.merge({"clip_side": fit["clip_side"], "start_error_m": fit["start_error_m"], "end_error_m": fit["end_error_m"]})
	route["playable"] = fit.has("hold") or float(fit["end_error_m"]) <= _end_limit(str(route["state"]), str(route["next"]))
	_routes.append(route)
	_takes[TransitionDefense.key(str(route["state"]), str(route["role"]), str(route["clip"]))] = [fit]


func _matching(route: Dictionary, fit: Dictionary, known: Dictionary) -> Dictionary:
	if int(route["side"]) == int(known["side"]):
		return fit
	return _fit_move(str(fit["clip"]), Ufc1GroundTable.MOVES[fit["clip"]], str(route["state"]), {"next": route["next"], "side_rel": known["side"]})


## The inverted triangle is a hold of its own: how its attacker lets go and its defender gets out.
func _add_inverted_triangle() -> void:
	var state: String = Ufc1GroundTable.INVERTED_TRIANGLE
	var entered: Dictionary = _routes.filter(func(route: Dictionary) -> bool: return route["next"] == state)[0]
	for row: Array in [["A", "R", "GROUND_SIDECTRL", "_ATTEMPT_01"], ["B", "D", "NEUTRAL", "_BREAK"]]:
		var route: Dictionary = _new_route(state, row[0], row[2], "A", "UG_INVERTED_TRIANGLE_SIDE" + row[3], row[1])
		route.merge({"clip_side": 1, "start_error_m": 0.0, "end_error_m": 0.0, "playable": true, "side": entered["side"]}, true)
		_routes.append(route)


func _states() -> Dictionary:
	return {Ufc1GroundTable.INVERTED_TRIANGLE: {"idle": "UG_INVERTED_TRIANGLE_SIDE_STAGE_5", "finish": "UG_INVERTED_TRIANGLE_SIDE_WIN_1"}}


## "game's idle|bank's idle" -> [x, z, degrees]: the space of the first, where the original's ground
## cameras were placed, seen from the space of the second.
func _cameras() -> Dictionary:
	var found: Dictionary = {}
	for state: String in OriginalRoutes.TITLES.keys() + GrapplingArena.STATE_IDLE_CLIPS.keys():
		if not state.begins_with("GROUND_"):
			continue
		var game: String = GrapplingArena.idle_clip(state)
		for idle: String in Ufc1GroundTable.IDLES:
			for side: int in [1, -1]:
				if PoseFit.distance(_pose(game, "A", 0.0, 1), _pose(idle, "A", 0.0, side)) <= MAX_ERROR_M:
					var fit: Transform3D = PairedPoseAlignment.fit(_pose(game, "A", 0.0, 1), _pose(idle, "A", 0.0, side))
					found["%s|%s" % [game, UfcGround.oriented(idle, side < 0)]] = [snappedf(fit.origin.x, 0.001), snappedf(fit.origin.z, 0.001), snappedf(rad_to_deg(fit.basis.get_euler().y), 0.1)]
	return found


## Hold -> position it came from -> clips of the attempt denied.
func _denied() -> Dictionary:
	var found: Dictionary = {}
	for clip: String in Ufc1GroundTable.DENIED:
		var row: Array = Ufc1GroundTable.DENIED[clip]
		for hold: String in row[1]:
			for origin: String in _origins(hold, row[0]):
				var fit: Dictionary = _fit_denied(clip, row[0], hold, origin)
				if float(fit["start_error_m"]) <= MAX_DENIED_START_M and float(fit["end_error_m"]) <= MAX_ERROR_M:
					fit.merge(_idle_near(clip, _length(clip), origin))
					(found.get_or_add(hold, {}) as Dictionary).get_or_add(origin, []).append(fit)
	return found


func _fit_denied(clip: String, track: String, hold: String, origin: String) -> Dictionary:
	var best: Dictionary = {}
	for clip_side: int in [1, -1]:
		for side: int in [1, -1]:
			var fit: Dictionary = {
				"clip": clip, "clip_side": clip_side, "side": side, "blue": track,
				"start_error_m": _error(clip, track, 0.0, clip_side, hold, "A", 1),
				"end_error_m": _error(clip, track, _length(clip), clip_side, origin, track, side),
			}
			if best.is_empty() or _total(fit) < _total(best) - 0.01:
				best = fit
	return best


func _origins(hold: String, role: String) -> PackedStringArray:
	var origins: PackedStringArray = []
	for state: String in OriginalRoutes.TITLES.keys() + GrapplingArena.STATE_IDLE_CLIPS.keys():
		if state.begins_with("GROUND_") and state not in origins and not _game_routes(state, role, PackedStringArray([hold]), "A").is_empty():
			origins.append(state)
	return origins


## The bank's own idle the clip ends in, and the side it is on seen from the clip.
func _idle_near(clip: String, time: float, state: String) -> Dictionary:
	if not state.begins_with("GROUND_"):
		return {}
	var end: PackedVector3Array = _pose(clip, "A", time, 1)
	var best: Array = [MAX_IDLE_ERROR_M, "", 1]
	for idle: String in Ufc1GroundTable.IDLES:
		for track: String in ["A", "B"]:
			for side: int in [1, -1]:
				var error: float = PoseFit.distance(end, _pose(idle, track, 0.0, side))
				if error < float(best[0]):
					best = [error, idle, side, track]
	return {} if best[1] == "" else {"idle": best[1], "idle_side": best[2], "idle_swaps": best[3] == "B"}


func _error(clip: String, track: String, time: float, clip_side: int, state: String, role: String, side: int) -> float:
	var idle: PackedVector3Array = _pose(GrapplingArena.idle_clip(state), role, 0.0, side)
	return snappedf(PoseFit.distance(_pose(clip, track, time, clip_side), idle), 0.001)


func _end_error(clip: String, track: String, clip_side: int, next: String, then: String, side: int) -> float:
	if next == "NEUTRAL":
		return _standing_error(clip)
	return _error(clip, track, _length(clip), clip_side, next, then, side)


## Standing, the distance between the two is the footwork's: each is compared alone.
func _standing_error(clip: String) -> float:
	var end: PackedVector3Array = _pose(clip, "A", _length(clip), 1)
	var idle: PackedVector3Array = _pose(GrapplingArena.idle_clip("NEUTRAL"), "A", 0.0, 1)
	var half: int = PoseFit.BONES.size()
	var alone: Callable = func(from: int) -> float: return PoseFit.distance(end.slice(from, from + half), idle.slice(from, from + half))
	return snappedf(maxf(alone.call(0), alone.call(half)), 0.001)


## Does somebody's head go to the mat at speed from high up? (IBJJF: a slam is a disqualification.)
func _throws(clip: String) -> bool:
	var step: float = 1.0 / 15.0
	var head: int = PoseFit.BONES.find("Bip Head")
	for frame: int in int(_length(clip) / step):
		var before: PackedVector3Array = _pose(clip, "A", frame * step, 1)
		var after: PackedVector3Array = _pose(clip, "A", (frame + 1) * step, 1)
		for at: int in [head, head + PoseFit.BONES.size()]:
			if before[at].y > SLAM_HEIGHT_M and (before[at].y - after[at].y) / step > SLAM_SPEED:
				return true
	return false


func _length(clip: String) -> float:
	return _rig.anim_player.get_animation(clip + "_A").length


func _pose(clip: String, track: String, time: float, side: int) -> PackedVector3Array:
	var key: String = "%s|%s|%.3f|%d" % [clip, track, time, side]
	if not _poses.has(key):
		_poses[key] = PoseFit.pose(_rig, clip, track, time, side < 0)
	return _poses[key]


static func _total(fit: Dictionary) -> float:
	return float(fit["start_error_m"]) + float(fit["end_error_m"])
