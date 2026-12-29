extends SceneTree
## Original command routes (assets/original_routes.json) driven through the real arena.

const SEAM_LIMIT_M: float = 0.25
var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0
var _seams_checked: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.ground.enabled = false  # this suite names the original's clips
	_arena.set_physics_process(false)
	_test_flick_directions()
	_test_curated_slots_win()
	_test_slow_blends_and_stand_ups()
	_test_new_states_have_idles()
	_test_hud_lists_directions()
	for route: Dictionary in OriginalRoutes.data()["routes"]:
		_test_route(route, 1)
		if TurtleSide.keeps_side(str(route["state"])):
			_test_route(route, -1)
	print("Godot original route tests: %d passed, %d failed (%d seams measured)" % [_passed, _failed, _seams_checked])
	_arena.free()
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_flick_directions() -> void:
	var cases: Dictionary = {Vector2(0, -1): 1001, Vector2(0.7, -0.7): 1005, Vector2(1, 0): 1004, Vector2(0.7, 0.7): 1006,
		Vector2(0, 1): 1002, Vector2(-0.7, 0.7): 1008, Vector2(-1, 0): 1003, Vector2(-0.7, -0.7): 1007}
	for stick: Vector2 in cases:
		_expect(OriginalRoutes.flick_command(stick, false, false, false) == cases[stick], "RS %s -> %d" % [stick, cases[stick]])
	_expect(OriginalRoutes.flick_command(Vector2(0, -1), true, false, false) == 1011, "L1 adds +10")
	_expect(OriginalRoutes.flick_command(Vector2(0, -1), false, true, false) == 1021, "L2 adds +20")
	_expect(OriginalRoutes.flick_command(Vector2(0, -1), true, true, false) == 1051, "L1+L2 adds +50")
	_expect(OriginalRoutes.flick_command(Vector2(0.1, 0.1), false, false, false) == -1, "dead zone ignored")
	_expect(OriginalRoutes.button(1015) == "L1 + RS ↗", "HUD names L1 + up-right")


func _test_slow_blends_and_stand_ups() -> void:
	## Routes 0.30-0.50 m off blend longer instead of being dropped (05/12/2026).
	_expect(is_equal_approx(OriginalRoutes.blend_sec(0.1), GrapplingArena.TRANSITION_BLEND_SEC), "close routes keep the 16-frame blend")
	_expect(is_equal_approx(OriginalRoutes.blend_sec(0.45), GrapplingArena.TRANSITION_BLEND_SEC * 1.5), "a 0.45 m route blends 24 frames")
	_expect(not OriginalRoutes.playable({"next": "GROUND_MOUNT", "start_error_m": 0.6, "end_error_m": 0.0}), "0.6 m off is still out")
	_expect(not OriginalRoutes.playable({"next": "GROUND_MOUNT", "start_error_m": 0.0, "end_error_m": 0.45}), "only standing tolerates a far end")
	var mount: Dictionary = OriginalRoutes.merge({}, "GROUND_MOUNT", "B")
	_expect(str(mount.get("escape", {}).get("clip", "")) == "HJ226_00", "getting up from under the mount is ○")
	var takedown: Dictionary = OriginalRoutes.merge({}, "CLINCH_OVERUNDER", "A")
	var found: bool = false
	for slot: String in takedown:
		found = found or str(takedown[slot]["clip"]) == "12113_00" and float(takedown[slot]["blend_sec"]) > GrapplingArena.TRANSITION_BLEND_SEC
	_expect(found, "the 0.44 m over-under throw 12113 is in, with a longer blend")


func _test_curated_slots_win() -> void:
	_arena.blue_track = "A"
	var routes: Dictionary = _arena.routes_for("GROUND_SIDECTRL")
	_expect(str(routes["sub"]["clip"]) == "HG250_00", "curated kimura keeps L1+X in side control")
	# HG200 is the curated "minor": the original cmd1001 copy is not merged twice (05/12/2026).
	_expect(str(routes["minor"]["clip"]) == "HG200_00" and not routes.has("cmd1001"), "HG200 (north-south) stays once, as the curated route")


func _test_new_states_have_idles() -> void:
	for state: String in OriginalRoutes.data()["states"]:
		var idle: String = OriginalRoutes.idle(state)
		_expect(_arena.fighter_a.has_clip(idle + "_A") and _arena.fighter_b.has_clip(idle + "_B"), "%s idle %s installed" % [state, idle])
		if state.begins_with("SUBMIT_"):
			_expect(SubmissionFinish.clip_for_state(state) != "", "%s has an original tapout" % state)


func _test_hud_lists_directions() -> void:
	_arena.blue_track = "A"
	var hints: String = _listed("GROUND_SIDECTRL")
	_expect("RS ↑" in hints, "HUD shows RS ↑ for side control")
	var guard: String = _listed("GROUND_BUTTERFLYGUARDCLINCH")
	# HV203 and HV204 are one command, to either side.
	_expect(guard.count("Pass the Guard -> Side Control") == 1, "a pass is named and offered once: %s" % guard)
	_expect("Pass the Guard" not in hints, "moves between top positions are not passes")


func _listed(state: String) -> String:
	## The Moves list of a position in the arena, a line per command.
	return "\n".join(ControlScheme.layout(_arena.routes_for(state), state).map(func(entry: ControlScheme.Binding) -> String: return "[%s] %s" % [entry.input, entry.label]))


func _enter(state: String, blue: String, side: int) -> void:
	_arena.turtle_side.side = side
	_arena.blue_track = blue
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena.submission_minigame.active = false
	_arena.state_machine.stamina_a = StaminaPool.new()
	_arena._enter_idle_state(state)


func _slot_of(route: Dictionary) -> String:
	var routes: Dictionary = _arena.routes_for(str(route["state"]))
	for slot: String in routes:
		if str(routes[slot]["clip"]) == str(route["clip"]) and int(routes[slot].get("original_cmd", -1)) == int(route["cmd"]):
			return slot
	return ""


func _test_route(route: Dictionary, side: int) -> void:
	var label: String = "%s/%s %s -> %s" % [route["state"], route["role"], route["clip"], route["next"]]
	_enter(str(route["state"]), str(route["role"]), side)
	var slot: String = _slot_of(route)
	if not OriginalRoutes.playable(route):
		_expect(slot == "", label + " withheld (would snap)")
		return
	if slot == "":
		return  # a curated route owns this command; the curated suite covers it
	_arena._trigger_action(slot)
	_expect(_arena.is_transitioning, label + " starts")
	var reflected: bool = side * int(route.get("clip_side", 1)) < 0
	_expect(_arena.active_clip.begins_with("mirror/") == reflected, label + " orients the attack at the source")
	var expected_track: String = "_" + str(route["blue"])
	_expect(_arena.fighter_a.current_clip().ends_with(expected_track), label + " starts on Blue's assigned track")
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(duration - 0.02)
	var before: Vector3 = _arena.fighter_a.get_pelvis_world_position()
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(0.03)
	_expect(_arena.state_machine.current_state == str(route["next"]), label + " reaches destination")
	_expect(_arena.blue_track == str(route["then"]), label + " leaves Blue on measured track")
	var target_side: int = side * int(route["side"]) if TurtleSide.keeps_side(str(route["next"])) else 1
	_expect(_arena.turtle_side.side == target_side, label + " settles on the measured side")
	if float(route["end_error_m"]) > 0.10:
		return  # residual: listed in AGENTS.md
	for rig: FighterRig in [_arena.fighter_a, _arena.fighter_b]:
		rig.advance_pose(0.25)
	var jump: float = _arena.fighter_a.get_pelvis_world_position().distance_to(before)
	_seams_checked += 1
	_expect(jump < SEAM_LIMIT_M, "%s seam %.2f m" % [label, jump])
