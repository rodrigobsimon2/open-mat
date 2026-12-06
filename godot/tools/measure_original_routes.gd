extends SceneTree
## Resolves original commands (assets/original_commands.json) into playable routes.
## For each clip it picks, by pose distance after a yaw-only rigid fit (8 bones per
## fighter, like the arena's pair alignment). The start pose checks the declared
## track from the command table and resolves unknown tracks. The end pose finds
## the destination track and side. Residuals are kept for review.
## godot --headless --path godot -s tools/measure_original_routes.gd

const COMMANDS_PATH: String = "res://assets/original_commands.json"
const OUTPUT_PATH: String = "res://assets/original_routes.json"
const AMBIGUOUS_TRACK_M: float = 0.02
## Symmetric guards support authored left/right variants. Preserve their native
## choice unless reflection saves at least 5 cm and 20% of the residual.
## For example, reflecting 14230 would duplicate the opposite throw 14231.
const START_SIDE_MARGIN_M: float = 0.05
const START_SIDE_RATIO: float = 0.8
var _rig: FighterRig


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_rig = FighterRig.new()
	root.add_child(_rig)
	_rig.setup(Color.WHITE)
	SubmissionFinish.install(_rig)
	for library: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(_rig, library)
	var data: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(COMMANDS_PATH)) as Dictionary
	var states: Dictionary = data["states"]
	var routes: Array[Dictionary] = []
	for command: Dictionary in data["commands"]:
		var route: Dictionary = _measure(command, states)
		if not route.is_empty():
			route["playable"] = OriginalRoutes.playable(route)
			routes.append(route)
	var file: FileAccess = FileAccess.open(OUTPUT_PATH, FileAccess.WRITE)
	file.store_string(JSON.stringify({"source": COMMANDS_PATH, "routes": routes, "states": _state_idles(states)}, " ") + "\n")
	print("original routes: %d of %d commands" % [routes.size(), (data["commands"] as Array).size()])
	quit()


static func game_state(name: String, states: Dictionary) -> String:
	## Original state name -> prototype name (aliases keep curated idles).
	return str((states.get(name, {}) as Dictionary).get("alias", name))


func _state_idles(states: Dictionary) -> Dictionary:
	var idles: Dictionary = {}
	for name: String in states:
		var entry: Dictionary = states[name]
		if entry.has("idle") and _rig.has_clip(str(entry["idle"]) + "_A"):
			idles[name] = {"idle": entry["idle"], "finish": entry.get("finish", "")}
	return idles


func _idle_of(name: String, states: Dictionary) -> String:
	var alias: String = game_state(name, states)
	if GrapplingArena.STATE_IDLE_CLIPS.has(alias):
		return str(GrapplingArena.STATE_IDLE_CLIPS[alias])
	return str((states.get(name, {}) as Dictionary).get("idle", ""))


func _measure(command: Dictionary, states: Dictionary) -> Dictionary:
	var clip: String = str(command["motion"])
	var source: String = _idle_of(str(command["state"]), states)
	var target: String = _idle_of(str(command["next_state"]), states)
	if not (_pair(clip) and _pair(source) and _pair(target)):
		return {}
	var role: String = str(command["role"])
	if role == "?":
		role = _executor_role(clip, source)
	var idle_pose: PackedVector3Array = _pose(source, role, 0.0, false)
	var error_a: float = _dist(_pose(clip, "A", 0.0, false), idle_pose)
	var error_b: float = _dist(_pose(clip, "B", 0.0, false), idle_pose)
	# Symmetric pairs can fit equally after a 180° yaw. The pose fallback
	# prefers the executor's track A in that case (0x82ba8618, 0x8223c920).
	var pose_blue: String = "A" if error_a <= error_b + AMBIGUOUS_TRACK_M else "B"
	var blue: String = str(command.get("blue", pose_blue))
	if blue != pose_blue and absf(error_a - error_b) >= AMBIGUOUS_TRACK_M:
		push_warning("%s %s %s declares track %s, pose prefers %s" % [source, role, clip, blue, pose_blue])
	var start: PackedVector3Array = _pose(clip, blue, 0.0, false)
	var direct_start: float = error_a if blue == "A" else error_b
	var reflected_start: float = _dist(PoseFit.mirror(start), idle_pose)
	var clip_side: int = -1 if reflected_start < minf(direct_start - START_SIDE_MARGIN_M, direct_start * START_SIDE_RATIO) else 1
	var end_pose: PackedVector3Array = _pose(clip, blue, _length(clip), false)
	var best: Array = [INF, "A", 1]
	var direct: float = INF
	for then: String in ["A", "B"]:
		for side: int in [1, -1]:
			var error: float = _dist(end_pose, _pose(target, then, 0.0, side == -1))
			if side == 1:
				direct = minf(direct, error)
			if error < float(best[0]):
				best = [error, then, side]
	return {
		"state": game_state(str(command["state"]), states), "role": role, "kind": command["kind"],
		"cmd": int(command["cmd"]), "action": command["action"], "clip": clip,
		"next": game_state(str(command["next_state"]), states), "blue": blue, "then": best[1], "side": int(best[2]) * clip_side,
		"clip_side": clip_side, "start_error_m": snappedf(reflected_start if clip_side < 0 else direct_start, 0.001), "end_error_m": snappedf(float(best[0]), 0.001), "end_error_direct_m": snappedf(direct, 0.001),
		"start_track_margin_m": snappedf(absf(error_a - error_b), 0.001),
	}


func _executor_role(clip: String, source: String) -> String:
	## Catalog edges without a command row: the executor plays track A, so the
	## role is the idle track the clip's A starts from (0x82ba8618, 0x8223c920).
	var start: PackedVector3Array = _pose(clip, "A", 0.0, false)
	var from_a: float = _dist(start, _pose(source, "A", 0.0, false))
	return "A" if from_a <= _dist(start, _pose(source, "B", 0.0, false)) else "B"


func _pair(base: String) -> bool:
	return base != "" and _rig.has_clip(base + "_A") and _rig.has_clip(base + "_B")


func _length(base: String) -> float:
	return _rig.anim_player.get_animation(base + "_A").length


func _pose(base: String, blue: String, time: float, mirrored: bool) -> PackedVector3Array:
	return PoseFit.pose(_rig, base, blue, time, mirrored)


func _dist(p: PackedVector3Array, q: PackedVector3Array) -> float:
	return PoseFit.distance(p, q)
