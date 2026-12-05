extends SceneTree
## Where the paired block (X_01) and active reversal (X_02) of each transition
## X_00 end (0x82dc9680 grava +0x4c = 1 -> _01; 0x82e62378 -> 0x82e61fa8 -> _02;
## docs/movimentos_faltantes_rea.md 2.2). Neither variant is a wdat edge, so the
## end pose is matched against every state's idle (both tracks, both sides).
## godot --headless --path godot -s tools/measure_transition_defense.gd

const OUTPUT_PATH: String = "res://assets/transition_defense.json"
const MAX_ERROR_M: float = 0.30
var _rig: FighterRig
var _idles: Dictionary = {}


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_rig = FighterRig.new()
	root.add_child(_rig)
	_rig.setup(Color.WHITE)
	SubmissionFinish.install(_rig)
	for library: String in ExtraMotion.LIBRARY_PATHS:
		ExtraMotion.install(_rig, library)
	var states: Array[String] = _states()
	for state: String in states:
		var idle: String = GrapplingArena.idle_clip(state)
		if _pair(idle):
			_idles[state] = idle
	var out: Dictionary = {}
	for state: String in states:
		for track: String in ["A", "B"]:
			_measure_state(state, track, out)
	var file: FileAccess = FileAccess.open(OUTPUT_PATH, FileAccess.WRITE)
	file.store_string(JSON.stringify({"source": "tools/measure_transition_defense.gd", "routes": out}, " ", true) + "\n")
	print("transition defense: %d routes measured" % out.size())
	quit()


func _states() -> Array[String]:
	var found: Dictionary = {}
	for table: Dictionary in [GrapplingArena.STATE_TRANSITIONS, GrapplingArena.BOTTOM_TRANSITIONS]:
		for state: String in table:
			found[state] = true
	for route: Dictionary in OriginalRoutes.data()["routes"]:
		found[str(route["state"])] = true
		found[str(route["next"])] = true
	var out: Array[String] = []
	for state: String in found:
		if not state.begins_with("SUBMIT_"):
			out.append(state)
	out.sort()
	return out


func _measure_state(state: String, track: String, out: Dictionary) -> void:
	if not _idles.has(state):
		return
	var routes: Dictionary = GrapplingArena._routes_for_track(state, track)
	for slot: String in routes:
		var entry: Dictionary = routes[slot]
		var clip: String = str(entry.get("clip", ""))
		if slot in TransitionDefense.HOLD_SLOTS or not clip.ends_with("_00") or entry.has("entry"):
			continue
		var found: Dictionary = _measure_clip(state, track, clip, str(entry.get("blue", "A")))
		if not found.is_empty():
			out[TransitionDefense.key(state, track, clip)] = found


func _measure_clip(state: String, track: String, clip: String, blue: String) -> Dictionary:
	## blue: track Blue (the attacker, on `track` in the idle) plays in the clip.
	var found: Dictionary = {}
	var block: String = clip.trim_suffix("_00") + "_01"
	if _pair(block):
		var fit: Array = _best_end(block, blue, [state])
		if float(fit[0]) <= MAX_ERROR_M and str(fit[2]) == track:
			found["block"] = block
			found["block_side"] = fit[3]
			found["block_error_m"] = snappedf(float(fit[0]), 0.001)
	var reverse: String = clip.trim_suffix("_00") + "_02"
	if _pair(reverse):
		var fit: Array = _best_end(reverse, blue, _idles.keys())
		if float(fit[0]) <= MAX_ERROR_M:
			found["reverse"] = reverse
			found["reverse_next"] = fit[1]
			found["reverse_then"] = fit[2]
			found["reverse_side"] = fit[3]
			found["reverse_error_m"] = snappedf(float(fit[0]), 0.001)
	return found


func _best_end(clip: String, blue: String, candidates: Array) -> Array:
	## [error, state, Blue's track there, side] of the closest idle to the clip's end.
	var end_pose: PackedVector3Array = PoseFit.pose(_rig, clip, blue, _length(clip), false)
	var best: Array = [INF, "", "A", 1]
	for state: String in candidates:
		for then: String in ["A", "B"]:
			for side: int in [1, -1]:
				var error: float = PoseFit.distance(end_pose, PoseFit.pose(_rig, _idles[state], then, 0.0, side == -1))
				if error < float(best[0]):
					best = [error, state, then, side]
	return best


func _pair(base: String) -> bool:
	return base != "" and _rig.has_clip(base + "_A") and _rig.has_clip(base + "_B")


func _length(base: String) -> float:
	return _rig.anim_player.get_animation(base + "_A").length
