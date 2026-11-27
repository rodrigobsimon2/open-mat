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
const BONES: Array[String] = ["Bip Pelvis", "Bip Head", "Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot", "Bip L Calf", "Bip R Calf"]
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
	var idle_pose: PackedVector3Array = _pose(source, role, 0.0, false)
	var error_a: float = _dist(_pose(clip, "A", 0.0, false), idle_pose)
	var error_b: float = _dist(_pose(clip, "B", 0.0, false), idle_pose)
	# Symmetric pairs can fit equally after a 180° yaw. The pose fallback
	# prefers the executor's track A in that case (0x82ba8618, 0x8223c920).
	var pose_blue: String = "A" if error_a <= error_b + AMBIGUOUS_TRACK_M else "B"
	var blue: String = str(command.get("blue", pose_blue))
	if blue != pose_blue and absf(error_a - error_b) >= AMBIGUOUS_TRACK_M:
		push_warning("%s %s %s declares track %s, pose prefers %s" % [source, role, clip, blue, pose_blue])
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
		"next": game_state(str(command["next_state"]), states), "blue": blue, "then": best[1], "side": best[2],
		"start_error_m": snappedf(error_a if blue == "A" else error_b, 0.001), "end_error_m": snappedf(float(best[0]), 0.001), "end_error_direct_m": snappedf(direct, 0.001),
		"start_track_margin_m": snappedf(absf(error_a - error_b), 0.001),
	}


func _pair(base: String) -> bool:
	return base != "" and _rig.has_clip(base + "_A") and _rig.has_clip(base + "_B")


func _length(base: String) -> float:
	return _rig.anim_player.get_animation(base + "_A").length


func _pose(base: String, blue: String, time: float, mirrored: bool) -> PackedVector3Array:
	## Blue's bones then Red's in clip space; distances use a yaw-only rigid fit.
	var points: PackedVector3Array = PackedVector3Array()
	for track: String in [blue, "B" if blue == "A" else "A"]:
		_rig.pose_clip_at(base + "_" + track, false, time)
		for bone: String in BONES:
			points.append(_rig.get_bone_world_position(bone))
	return _mirror(points) if mirrored else points


func _mirror(points: PackedVector3Array) -> PackedVector3Array:
	## X-reflection with left/right bones swapped (BONES lists L before R).
	var out: PackedVector3Array = points.duplicate()
	for index: int in range(points.size()):
		var bone: String = BONES[index % BONES.size()]
		var source: int = index + 1 if " L " in bone else (index - 1 if " R " in bone else index)
		out[index] = Vector3(-points[source].x, points[source].y, points[source].z)
	return out


func _dist(p: PackedVector3Array, q: PackedVector3Array) -> float:
	## RMS after the best rotation about Y plus horizontal translation (like PAIR_ALIGNMENT).
	var cp: Vector3 = _centroid(p)
	var cq: Vector3 = _centroid(q)
	var cross: float = 0.0
	var dot: float = 0.0
	for index: int in range(p.size()):
		var a: Vector3 = p[index] - cp
		var b: Vector3 = q[index] - cq
		cross += a.z * b.x - a.x * b.z
		dot += a.x * b.x + a.z * b.z
	var turn: Basis = Basis(Vector3.UP, atan2(cross, dot))
	var total: float = 0.0
	for index: int in range(p.size()):
		total += (turn * (p[index] - cp)).distance_squared_to(q[index] - cq)
	return sqrt(total / p.size())


func _centroid(points: PackedVector3Array) -> Vector3:
	var sum: Vector3 = Vector3.ZERO
	for point: Vector3 in points:
		sum += point
	sum /= points.size()
	return Vector3(sum.x, 0.0, sum.z)
