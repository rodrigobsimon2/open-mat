extends SceneTree
## One control scheme for every position (operator 03/12/2026: "revise, crie
## novamente todos os controles"): layout rules, the arena's stick input, the
## on-screen prompts and walking in the clinch.
## Run with: ./tools/godot_test run_control_scheme_tests

var _arena: GrapplingArena
var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_rules()
	_test_recovered_layout()
	_test_every_position_fits()
	_test_position_paths()
	_test_prompts()
	_test_position_hold_rules()
	_test_clinch_walk_step()
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_stick_input()
	_test_recovered_sweeps()
	_test_face_buttons()
	_test_position_hold()
	_test_mirrored_hold_does_not_jump()
	_test_clinch_walk_in_arena()
	_test_keyboard_ignored()
	_arena.free()
	print("Godot control scheme tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: " + message)


func _routes(state: String, track: String = "A") -> Dictionary:
	return GrapplingArena._routes_for_track(state, track)


func _test_rules() -> void:
	_expect(ControlScheme.quantize(Vector2.UP) == 0 and ControlScheme.quantize(Vector2.RIGHT) == 2, "up and right")
	_expect(ControlScheme.quantize(Vector2.LEFT) == 6 and ControlScheme.quantize(Vector2.DOWN) == 4, "left and down")
	_expect(ControlScheme.quantize(Vector2(0.6, -0.7)) == 1 and ControlScheme.quantize(Vector2(-0.7, 0.7)) == 5, "diagonals are their own direction, as in the original")
	_expect(ControlScheme.quantize(Vector2(0.2, -0.9)) == 0, "within 22.5° of an axis is that axis")
	for k: int in range(8):
		var stick: Vector2 = Vector2.UP.rotated(k * TAU / 8.0)
		var command: int = OriginalRoutes.flick_command(stick, false, false, false)
		_expect(ControlScheme.original_spot({"original_cmd": command}) == ControlScheme.quantize(stick), "direction %d reads like the original's 0x82bc3fb0 (%d)" % [k, command])
	var side: Dictionary = _routes("GROUND_SIDECTRL")
	_expect(ControlScheme.glyph(side, "GROUND_SIDECTRL", "major") == "L1 + RS ↗", "the knee slide to mount is on the original's command (HG203 = 1015)")
	_expect(int(side["major"].get("original_cmd", 0)) == 1015, "the curated twin of an original clip takes its command")
	_expect(ControlScheme.glyph(side, "GROUND_SIDECTRL", "sub") == "L1 + ✕", "submissions are L1 + face")
	var tie: Dictionary = _routes("CLINCH_L_SCT")
	_expect(ControlScheme.glyph(tie, "CLINCH_L_SCT", "pull") == "RS ↓", "pulling guard is RS ↓ in the clinch")
	_expect(ControlScheme.glyph(_routes("CLINCH_OVERUNDER"), "CLINCH_OVERUNDER", "pull") == "RS ↓", "and in every clinch")
	_expect(ControlScheme.glyph(tie, "CLINCH_L_SCT", "takedown").begins_with("L2 + RS"), "takedowns are L2 + RS")
	_expect(ControlScheme.glyph(tie, "CLINCH_L_SCT", "escape") == "○", "○ lets go")
	var standing: Dictionary = _routes("NEUTRAL")
	_expect(ControlScheme.glyph(standing, "NEUTRAL", "minor") == "□" and ControlScheme.glyph(standing, "NEUTRAL", "major") == "△", "standing apart, □ and △ take the grips")
	_expect(ControlScheme.glyph(standing, "NEUTRAL", "takedown") == "L2 + RS ↑", "the shot is L2 + RS ↑")
	_expect(ControlScheme.group_of("CLINCH_OVERUNDER", "trip", _routes("CLINCH_OVERUNDER")["trip"]) == ControlScheme.TAKEDOWN, "a clinch move that lands on top is a takedown")
	_expect(ControlScheme.group_of("CLINCH_L_SCT", "pull", tie["pull"]) == ControlScheme.MOVE, "pulling guard is not")
	_expect(ControlScheme.upright("CLINCH_BACK") and not ControlScheme.upright("GROUND_MOUNT"), "upright positions")
	var order: PackedStringArray = ControlScheme.ordered_slots({"cmd1100": {"original_cmd": 1100}, "cmd1005": {"original_cmd": 1005}, "minor": {}, "major": {}})
	_expect(order == PackedStringArray(["cmd1005", "major", "minor", "cmd1100"]), "original commands first, then curated, then catalog fill (%s)" % order)
	_expect(ControlScheme.original_spot({"original_cmd": 1015}) == 9 and ControlScheme.original_spot({"original_cmd": 1056}) == 27, "L1 + RS ↗ and L1 + L2 + RS ↘")
	_expect(ControlScheme.original_spot({"original_cmd": 1100}) == -1 and ControlScheme.original_spot({"original_cmd": 1031}) == -1, "synthetic and R1 commands have no spot")
	var mapped: Dictionary = _inputs(ControlScheme.layout({"cmd1015": {"next": "GROUND_MOUNT", "original_cmd": 1015}, "major": {"next": "GROUND_SIDECTRL"}}, "GROUND_HALFGUARD"))
	_expect(mapped.get("cmd1015", "") == "L1 + RS ↗" and mapped.get("major", "") == "RS ↑", "an original route keeps its command, a curated one takes the first free axis")
	mapped = _inputs(ControlScheme.layout({"cmd1015": {"next": "GROUND_MOUNT", "original_cmd": 1015}}, "GROUND_HALFGUARD", -1))
	_expect(mapped.get("cmd1015", "") == "L1 + RS ↖", "a mirrored position mirrors the original command")


func _all_states() -> PackedStringArray:
	var states: Dictionary = {}
	for state: String in GrapplingArena.ROUTES.STATE_TRANSITIONS:
		states[state] = true
	for state: String in GrapplingArena.ROUTES.BOTTOM_TRANSITIONS:
		states[state] = true
	for route: Dictionary in OriginalRoutes.data().get("routes", []):
		states[str(route["state"])] = true
	return PackedStringArray(states.keys())


func _test_every_position_fits() -> void:
	var checked: int = 0
	for state: String in _all_states():
		for track: String in ["A", "B"]:
			var bindings: Array[ControlScheme.Binding] = ControlScheme.layout(_routes(state, track), state)
			var inputs: Dictionary = {}
			for entry: ControlScheme.Binding in bindings:
				if entry.input == "":
					_expect(state == "NEUTRAL", "%s/%s: %s has an input" % [state, track, entry.slot])
					continue
				_expect(not inputs.has(entry.input), "%s/%s: %s is one move only (%s, %s)" % [state, track, entry.input, entry.slot, inputs.get(entry.input, "")])
				inputs[entry.input] = entry.slot
				_expect("R1" not in entry.input and "L3" not in entry.input, "%s/%s: no R1 or L3 (%s)" % [state, track, entry.input])
			checked += 1
	_expect(checked > 80, "every position and role was laid out (%d)" % checked)
	for state: String in _all_states():
		for track: String in ["A", "B"]:
			for slot: String in _routes(state, track):
				_expect(str(_routes(state, track)[slot]["next"]) != "GROUND_CRUCIFIX", "%s/%s %s: the crucifix is out of the game" % [state, track, slot])


func _test_position_paths() -> void:
	# A position can be entered by either fighter. For B in a hold the
	# contest resolves the escape, while the holder can release or chain.
	var forward: Dictionary[String, PackedStringArray] = {}
	var backward: Dictionary[String, PackedStringArray] = {}
	for state: String in _all_states():
		if state in OriginalRoutes.REMOVED_STATES:
			continue
		for actor: String in ["A", "B"]:
			var routes: Dictionary = _routes(state, actor)
			for binding: ControlScheme.Binding in ControlScheme.layout(routes, state):
				if binding.input.is_empty():
					continue
				var entry: Dictionary = routes[binding.slot]
				for red: bool in [false, true]:
					var source: String = _position_key(state, actor, red)
					var target: String = _position_key(entry.next, entry.get("then", "A"), red)
					forward.get_or_add(source, PackedStringArray()).append(target)
					backward.get_or_add(target, PackedStringArray()).append(source)
	var reached: Dictionary = _reachable(forward)
	var exits: Dictionary = _reachable(backward)
	for state: String in _all_states():
		# HF251 starts in the rocked half guard outside the open-mat graph.
		if state in OriginalRoutes.REMOVED_STATES or state == "SUBMIT_LINEAR_DARCECHORKE":
			continue
		for track: String in ["A", "B"]:
			var key: String = _position_key(state, track, false)
			_expect(reached.has(key), "%s can be reached from standing by the pad" % key)
			_expect(exits.has(key), "%s has a playable path back to standing" % key)


func _position_key(state: String, actor: String, red: bool) -> String:
	if state == "NEUTRAL":
		return state
	return state + "/" + (GrapplingArena._other_track(actor) if red else actor)


func _reachable(graph: Dictionary[String, PackedStringArray]) -> Dictionary:
	var frontier: Array[String] = ["NEUTRAL"]
	var visited: Dictionary[String, bool] = {"NEUTRAL": true}
	while not frontier.is_empty():
		var state: String = frontier.pop_back()
		for target: String in graph.get(state, PackedStringArray()):
			if not visited.has(target):
				visited[target] = true
				frontier.append(target)
	return visited


func _test_prompts() -> void:
	## The Start menu's Moves list is the only prompt (the on-screen lines of
	## 03/12/2026 were removed at the operator's request the next day).
	var side: String = "\n".join(ControlScheme.lines(ControlScheme.layout(_routes("GROUND_SIDECTRL"), "GROUND_SIDECTRL")))
	_expect("[L1 + RS ↗] Slide the Knee -> Full Mount" in side and "[L1 + ✕]" in side, "side control list: %s" % side)
	var tie: String = "\n".join(ControlScheme.lines(ControlScheme.layout(_routes("CLINCH_L_SCT"), "CLINCH_L_SCT")))
	_expect("[L2 + RS ↑] Outside Reap" in tie and "Outside Reap" in tie, "clinch takedowns are listed: %s" % tie)
	_expect("[RS ↓] Pull Closed Guard" in tie and "[○] Break the Clinch" in tie, "guard pull and release are named")
	_expect("Snapdown" not in tie, "the false snapdown is gone")
	var standing: String = "\n".join(ControlScheme.lines(ControlScheme.layout(_routes("NEUTRAL"), "NEUTRAL")))
	_expect("Kani Basami" in standing and "Imanari" not in standing, "the standing leg entry is called kani basami: %s" % standing)
	for word: String in ["Shift", "Space", "Enter", "WASD", "Key"]:
		_expect(word not in side + tie + standing, "no keyboard word '%s' in the list" % word)
	_expect(not ResourceLoader.exists("res://arena/move_prompt_hud.gd"), "no always-on prompt lines")


func _test_clinch_walk_step() -> void:
	_expect(ClinchWalk.allowed("CLINCH_L_SCT", false) and not ClinchWalk.allowed("CLINCH_L_SCT", true), "walking needs a settled grip")
	_expect(not ClinchWalk.allowed("GROUND_MOUNT", false) and not ClinchWalk.allowed("NEUTRAL", false), "only in the clinch")
	_expect(ClinchWalk.heading(Vector2(0.1, 0.1), Basis.IDENTITY) == Vector3.ZERO, "stick drift starts no step")
	_expect(ClinchWalk.heading(Vector2.UP, Basis.IDENTITY).is_equal_approx(Vector3(0, 0, -1)), "LS up walks away from the camera")
	var turned: Vector3 = ClinchWalk.heading(Vector2.UP, Basis(Vector3.UP, PI * 0.5))
	_expect(absf(turned.x) > 0.99 and is_zero_approx(turned.y), "the camera sets the direction: %s" % turned)
	for case: Array in [
		["CB010_00", "A", Vector3(0, 0, 1), "CB020_00", "A drives forward"],
		["CB010_00", "A", Vector3(0, 0, -1), "CB022_00", "A backs up"],
		["CB010_00", "A", Vector3(-1, 0, 0.2), "CB021_00", "A circles to -X"],
		["CE010_02", "A", Vector3(1, 0, 0), "CE023_00", "A circles to +X, over-under family"],
		["CB010_00", "B", Vector3(0, 0, -1), "CB030_00", "B drives forward (his forward is -Z)"],
		["CB010_00", "B", Vector3(0, 0, 1), "CB032_00", "B backs up"],
		["CH010_00", "B", Vector3(0, 0, 1), "CH030_00", "in the back clinch B's forward is +Z"],
	]:
		_expect(ClinchWalk.clip_for(case[0], case[1], case[2]) == case[3], "%s -> %s" % [case[4], case[3]])


func _flick(direction: Vector2, actions: PackedStringArray = PackedStringArray()) -> void:
	for action: String in actions:
		_press(action)
	ArenaControls.flick_move(_arena, direction, _arena.state_machine.current_state == "NEUTRAL")
	for action: String in actions:
		_press(action, false)


func _press(action: String, pressed: bool = true) -> void:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = pressed
	Input.parse_input_event(event)
	Input.flush_buffered_events()


func _test_recovered_layout() -> void:
	## Phase 1 (AGENTS.md, 05/12/2026): routes the layout used to drop.
	var guard: Dictionary = {
		"escape": {"next": "GROUND_OPENGUARD", "then": "B"},
		"cmd1001": {"next": "GROUND_OPENGUARD", "then": "A", "label": "Sweep"},
		"cmd1002": {"next": "GROUND_OPENGUARD", "then": "B", "label": "Same as ○"},
		"cmd1003": {"next": "GROUND_OPENGUARD", "then": "B", "side_rel": -1},
	}
	var inputs: Dictionary = _inputs(ControlScheme.layout(guard, "GROUND_MOUNTCLINCH"))
	_expect(inputs.get("cmd1001", "") == "RS ↑", "a sweep to where ○ escapes underneath keeps its input")
	_expect(inputs.has("cmd1003"), "an escape to the opposite side keeps its own input")
	_expect(ControlScheme.glyph(guard, "GROUND_MOUNTCLINCH", "cmd1002") == "", "the hidden escape never advertises a sweep input")
	_expect(not inputs.has("cmd1002"), "a move that only repeats ○ stays hidden")
	var sides: Dictionary = {
		"major": {"next": "GROUND_SIDECTRL", "side": 1},
		"cmd1001": {"next": "GROUND_SIDECTRL", "side_rel": 1},
		"cmd1005": {"next": "GROUND_SIDECTRL", "side_rel": -1},
	}
	inputs = _inputs(ControlScheme.layout(sides, "GROUND_MOUNT"))
	_expect(not inputs.has("cmd1001"), "curated side and original side_rel on the same side share one input")
	_expect(inputs.get("major", "") == "RS →" and inputs.get("cmd1005", "") == "RS ←", "the same move to either side is RS → and RS ←")
	inputs = _inputs(ControlScheme.layout(sides, "GROUND_MOUNT", -1))
	_expect(inputs.get("major", "") == "RS ←" and inputs.get("cmd1005", "") == "RS →", "on a mirrored position the two trade places")
	_expect(ControlScheme.glyph(sides, "GROUND_MOUNT", "major", -1) == "RS ←", "and the prompt follows")
	var guard_top: Dictionary = _routes("GROUND_OPENGUARD")
	_expect(ControlScheme.glyph(guard_top, "GROUND_OPENGUARD", "major") == "RS →", "the toreando passes to this side on RS →")
	_expect(_inputs(ControlScheme.layout(guard_top, "GROUND_OPENGUARD")).find_key("RS ←") != "major", "and RS ← is its twin")
	for state: String in _all_states():
		for track: String in ["A", "B"]:
			_test_twins_face_each_other(state, track)
	var throws: Dictionary = {}
	for index: int in range(9):
		throws["cmd10%d" % (21 + index)] = {"next": "GROUND_STATE_%d" % index, "label": str(index)}
	var holds: Dictionary = {}
	for index: int in range(5):
		holds[ControlScheme.SUB_SLOTS[index]] = {"next": "SUBMIT_HOLD_%d" % index}
	inputs = _inputs(ControlScheme.layout(holds, "GROUND_MOUNT"))
	_expect(inputs.get("sub_fourth", "") == "L1 + □" and inputs.get("sub_page2", "") == "L1 + L2 + ✕", "the fifth hold is L1 + L2 + ✕")
	_press("grapple_major_mod")
	_press("grapple_takedown_mod")
	_press("submission_triangle")
	var held: Array[bool] = [false, false, false, false]
	_expect(PadModifiers.submission_slot(held) == "sub_page2_alt", "L1 + L2 + △ picks the second page")
	for action: String in ["submission_triangle", "grapple_takedown_mod", "grapple_major_mod"]:
		_press(action, false)
	var bindings: Array[ControlScheme.Binding] = ControlScheme.layout(throws, "CLINCH_L_SCT")
	_expect(_inputs(bindings).get("cmd1025", "") == "L2 + RS ↗", "the fifth takedown takes the first diagonal")
	_expect(_inputs(bindings).get("cmd1029", "") == "L1 + L2 + RS ↑", "the ninth spills to L1 + L2 + RS ↑")
	_expect(ControlScheme.slot_for(bindings, ControlScheme.layer_of(true, true), ControlScheme.UP) == "cmd1029", "and the stick reaches it there")


func _test_twins_face_each_other(state: String, track: String) -> void:
	## Whatever sits on → and ← of one page either mirrors the other (same
	## destination, opposite side) or is unrelated; never the same side twice.
	var routes: Dictionary = _routes(state, track)
	var by_spot: Dictionary = {}
	for entry: ControlScheme.Binding in ControlScheme.layout(routes, state):
		if entry.direction in [ControlScheme.RIGHT, ControlScheme.LEFT]:
			by_spot["%s|%d|%d" % [entry.group, entry.layer, entry.direction]] = routes[entry.slot]
	for spot: String in by_spot:
		if not spot.ends_with("|%d" % ControlScheme.RIGHT):
			continue
		var right: Dictionary = by_spot[spot]
		var left: Dictionary = by_spot.get(spot.left(-1) + str(ControlScheme.LEFT), {})
		if left.get("next") != right.get("next") or left.get("then", "A") != right.get("then", "A"):
			continue
		_expect(ControlScheme.end_side(right) == 1 and ControlScheme.end_side(left) == -1, "%s/%s: → keeps the side and ← crosses (%s)" % [state, track, spot])


func _inputs(bindings: Array[ControlScheme.Binding]) -> Dictionary:
	var out: Dictionary = {}
	for entry: ControlScheme.Binding in bindings:
		if entry.input != "":
			out[entry.slot] = entry.input
	return out


func _test_recovered_sweeps() -> void:
	## Original reversals that ○ used to hide (HK224 = HK225, HR222): Blue underneath.
	for case: Array in [
		["GROUND_MOUNTCLINCH", Vector2.UP, "HK224_00", "GROUND_OPENGUARDCLINCH"],
		["GROUND_SPRAWLNORMAL", Vector2.UP, "HR222_00", "GROUND_OPENGUARD"],
	]:
		# Both on L1 + RS ↑ in the original (wazatbl cmd 1011).
		_stage(case[0], true)
		_flick(case[1], PackedStringArray(["grapple_major_mod"]))
		_expect(_arena.active_clip == case[2] and _arena.pending_state == case[3], "%s from below plays %s (%s)" % [case[0], case[2], _arena.active_clip])
		_expect(_arena._pending_track == "A", "%s ends with Blue on top" % case[2])


func _stage(state: String, bottom: bool = false) -> void:
	PracticeDrills.stage(_arena, state, bottom, 1.0, "test")


func _test_stick_input() -> void:
	for case: Array in [
		["GROUND_BACKSIDECTRL", Vector2(0.7, 0.7), [], "GROUND_BACKMOUNTNORMAL", "RS ↘ on the turtle takes the back (HT203, original 1006)"],
		["GROUND_BACKSIDECTRL", Vector2.UP, ["grapple_major_mod"], "", "L1 + RS ↑ on the turtle no longer goes to the crucifix"],
		["GROUND_SIDECTRL", Vector2(0.7, -0.7), ["grapple_major_mod"], "GROUND_MOUNT", "L1 + RS ↗ in side control goes to full mount (HG203, 1015)"],
		["GROUND_SIDECTRL", Vector2.UP, [], "GROUND_NORTHSOUTHNORMAL", "RS ↑ in side control goes to north-south (HG200, 1001)"],
		["GROUND_MOUNT", Vector2.RIGHT, [], "GROUND_BACKMOUNTNORMAL", "RS → in mount goes to the back"],
		["CLINCH_L_SCT", Vector2.DOWN, [], "GROUND_OPENGUARDCLINCH", "RS ↓ pulls guard"],
		["CLINCH_L_SCT", Vector2.UP, ["grapple_takedown_mod"], "GROUND_SIDECTRL", "L2 + RS ↑ takes down from the collar tie"],
		["CLINCH_OVERUNDER", Vector2.UP, ["grapple_takedown_mod"], "GROUND_SIDECTRL", "L2 + RS ↑ is the hip throw"],
		["CLINCH_OVERUNDER", Vector2.RIGHT, ["grapple_takedown_mod"], "GROUND_HALFGUARD", "L2 + RS → is the inside trip"],
		["CLINCH_L_SCT", Vector2(-0.7, 0.7), [], "CLINCH_OVERUNDER", "RS ↙ pummels from the collar tie to over-under (CB501, 1008)"],
		["CLINCH_L_SCT", Vector2.UP, [], "CLINCH_MUE", "RS ↑ takes the double collar tie (CB502, 1001)"],
	]:
		_stage(case[0])
		_flick(case[1], PackedStringArray(case[2]))
		_expect(_arena.pending_state == case[3], "%s (pending '%s')" % [case[4], _arena.pending_state])
	_stage("CLINCH_OVERUNDER")
	_flick(Vector2.UP, PackedStringArray(["grapple_takedown_mod"]))
	_expect(_arena.active_clip == "12112_00", "the hip throw plays 12112, not the old 12101 (%s)" % _arena.active_clip)
	for side: int in [1, -1]:
		_stage("GROUND_OPENGUARD")
		_arena.turtle_side.side = side
		_flick(Vector2.RIGHT)
		var pass_right: String = "HA202_00" if side == 1 else "mirror/HA203_00"
		_expect(_arena.active_clip == pass_right and _arena.turtle_side.side == 1, "RS → passes to the same side of the mat from side %d (%s)" % [side, _arena.active_clip])
	_stage("NEUTRAL")
	_flick(Vector2.UP)
	_expect(not _arena.is_transitioning and not _arena.standing_entry.active(), "standing apart, RS alone does nothing")
	_flick(Vector2.RIGHT, PackedStringArray(["grapple_takedown_mod"]))
	_expect(not _arena.standing_entry.active(), "only L2 + RS ↑ shoots")
	PracticeDrills.set_distance(_arena, 1.67)
	_flick(Vector2.UP, PackedStringArray(["grapple_takedown_mod"]))
	_expect(_arena.standing_entry.active() and _arena.pending_state == "GROUND_OPENGUARDCLINCH", "L2 + RS ↑ shoots the double leg")
	var shot: Dictionary = _routes("NEUTRAL")["takedown"]
	_expect(str(shot["clip"]) == "FC000_00" and str(shot["finish"]) == "FC010_00" and _arena._has_paired_clip("FC010_00"), "the double leg is FC000 then FC010 (hands on the legs), not the 61200 waist lift")


func _test_face_buttons() -> void:
	var held: Array[bool] = [false, false, false, false]
	_stage("GROUND_SIDECTRL")
	_press("submission_cross")
	_expect(PadModifiers.submission_slot(held, true) == "", "✕ alone does nothing")
	_press("submission_cross", false)
	PadModifiers.submission_slot(held, true)
	_press("submission_square")
	var square: String = PadModifiers.submission_slot(held, true)
	ArenaControls.press_face(_arena, square, false)
	_expect(square == "grip:minor" and not _arena.is_transitioning, "□ alone does nothing on the ground")
	_press("submission_square", false)
	PadModifiers.submission_slot(held, true)
	_stage("NEUTRAL")
	ArenaControls.press_face(_arena, "grip:major", true)
	_expect(_arena.pending_state == "CLINCH_OVERUNDER", "△ standing takes the over-under")
	_stage("CLINCH_L_SCT")
	_press("submission_circle")
	_expect(PadModifiers.submission_slot(held, true) == "escape", "○ lets go")
	_press("submission_circle", false)
	PadModifiers.submission_slot(held, true)


func _finish_step() -> void:
	var length: float = _arena.fighter_a.anim_player.current_animation_length + 0.01
	_arena.fighter_b.advance_pose(length)
	_arena.fighter_a.advance_pose(length)


func _feet_travel(rig: FighterRig, clip: String) -> float:
	## Longest distance a foot is from where it started, over the clip.
	var start: Vector3 = rig.get_bone_world_position("Bip L Foot")
	var far: float = 0.0
	var length: float = rig.anim_player.get_animation(clip).length
	for frame: int in range(1, int(length * 60.0)):
		rig.advance_pose(1.0 / 60.0)
		far = maxf(far, rig.get_bone_world_position("Bip L Foot").distance_to(start))
	return far


func _test_clinch_walk_in_arena() -> void:
	## Regression (operator 04/12/2026: "andar não está movendo os pés, eles
	## ficam deslizando no tatame"): walking plays the original paired steps.
	for state: String in ["CLINCH_MUE", "CLINCH_L_SCT", "CLINCH_D_UNDER", "CLINCH_OVERUNDER", "CLINCH_BODYLOCK", "CLINCH_BACK"]:
		for number: String in ["020", "021", "022", "023", "030", "031", "032", "033"]:
			var clip: String = GrapplingArena.idle_clip(state).substr(0, 2) + number + "_00"
			_expect(_arena._has_paired_clip(clip), "%s has the stepping clip %s" % [state, clip])
	_stage("CLINCH_L_SCT")
	var before: Vector2 = IbjjfAreaExit.pair_center(_arena._pair_landmarks())
	ArenaControls.walk_clinch(_arena, Vector2(0.1, 0.1))
	_expect(not _arena.clinch_walk.stepping, "stick drift starts no step")
	var toward: Vector3 = _arena.grapple_anchor.global_basis.z
	var camera: Basis = _arena.fight_camera.global_basis
	var stick: Vector2 = Vector2(toward.dot(Vector3(camera.x.x, 0, camera.x.z).normalized()), toward.dot(Vector3(camera.z.x, 0, camera.z.z).normalized()))
	ArenaControls.walk_clinch(_arena, stick)
	_expect(_arena.clinch_walk.stepping and _arena.active_clip == "CB020_00", "LS toward the opponent plays the forward step (%s)" % _arena.active_clip)
	_expect(_arena.state_machine.current_state == "CLINCH_L_SCT" and not _arena.is_transitioning, "the grip is kept and R2 / RS stay available")
	PracticeDrills.cut_pose(_arena)
	_expect(_feet_travel(_arena.fighter_a, "CB020_00_A") > 0.4, "the feet step: the foot leaves its place during the clip")
	_finish_step()
	var after: Vector2 = IbjjfAreaExit.pair_center(_arena._pair_landmarks())
	_expect(not _arena.clinch_walk.stepping and _arena.active_clip == "CB010_00", "the step ends back in the grip")
	_expect(after.distance_to(before) > 0.8, "one step carries the pair %.2f m" % after.distance_to(before))
	ArenaControls.walk_clinch(_arena, stick)
	_arena._trigger_action("takedown")
	_expect(_arena.is_transitioning and _arena.pending_state == "GROUND_SIDECTRL", "a takedown can be thrown out of a step")
	_finish_step()
	_expect(not _arena.clinch_walk.stepping and _arena.state_machine.current_state == "GROUND_SIDECTRL", "the takedown lands; no step is left pending")
	ArenaControls.walk_clinch(_arena, stick)
	_expect(not _arena.clinch_walk.stepping, "LS does not walk a ground position")
	_stage("CLINCH_L_SCT")
	var edge: Vector3 = OctagonBoundary.clamp_inside(_arena.grapple_anchor.global_position + toward * 50.0)
	_arena.grapple_anchor.global_position += edge - _arena.grapple_anchor.global_position - toward * 0.3
	ArenaControls.walk_clinch(_arena, stick)
	_expect(not _arena.clinch_walk.stepping, "no step toward the edge without room for it")


func _test_keyboard_ignored() -> void:
	_stage("GROUND_SIDECTRL")
	for keycode: Key in [KEY_UP, KEY_W, KEY_SPACE, KEY_ENTER, KEY_X]:
		var event: InputEventKey = InputEventKey.new()
		event.keycode = keycode
		event.physical_keycode = keycode
		event.pressed = true
		Input.parse_input_event(event)
		Input.flush_buffered_events()
		ArenaControls.poll(_arena, 1.0 / 60.0)
		event.pressed = false
		Input.parse_input_event(event)
	Input.flush_buffered_events()
	_expect(not _arena.is_transitioning and _arena.state_machine.current_state == "GROUND_SIDECTRL", "keyboard keys start nothing")


func _test_position_hold_rules() -> void:
	## Operator 06/12/2026: R2 held holds the position on the ground, with the original's clip.
	_expect(PositionHold.applies_to("GROUND_HALFGUARD") and not PositionHold.applies_to("CLINCH_L_SCT"), "only ground positions are held")
	_expect(PositionHold.holding(true, "GROUND_OPENGUARD", false), "R2 held in the guard holds it")
	_expect(not PositionHold.holding(true, "GROUND_OPENGUARD", true), "not during a submission")
	_expect(PositionHold.blocks(true, "GROUND_SIDECTRL", true, true), "a held position blocks Red's move")
	_expect(not PositionHold.blocks(true, "GROUND_SIDECTRL", false, true), "never Blue's own move")
	_expect(not PositionHold.blocks(true, "GROUND_SIDECTRL", true, false), "only inside the R2 window")
	_expect(not PositionHold.blocks(true, "NEUTRAL", true, true), "standing has the sprawl on R2")
	_expect(PositionHold.hold_clip("GROUND_SIDECTRL", true) == "HG070_00" and PositionHold.hold_clip("GROUND_SIDECTRL", false) == "HG080_00", "side control: the captured hold on top and underneath")
	_expect(PositionHold.hold_clip("GROUND_OPENGUARDCLINCH", false) == "HB065_00" and PositionHold.hold_clip("NEUTRAL", true) == "", "the guard lock underneath; none standing")
	var weak: GrapplingAttributes = GrapplingAttributes.new()
	_expect(PositionHold.cost(weak, 1.0) > 0.0 and is_equal_approx(PositionHold.cost(weak, 2.0), PositionHold.cost(weak, 1.0) * 2.0), "holding costs stamina by the second")


func _test_position_hold() -> void:
	for state: String in PositionHold.HOLD_CLIPS:
		for clip: String in PositionHold.HOLD_CLIPS[state]:
			_expect(_arena.fighter_a.has_clip(clip + "_A"), "%s: hold %s is shipped" % [state, clip])
	_stage("GROUND_SIDECTRL")
	var before: float = _arena.state_machine.stamina_a.current
	_press("grapple_block")
	ArenaControls.poll(_arena, 1.0)
	_expect(_arena.state_machine.stamina_a.current < before and not _arena.is_transitioning, "holding spends stamina and starts nothing")
	_expect(_arena.fighter_a.current_clip() == "HG070_00_A" and _arena.fighter_b.current_clip() == "HG000_00_B", "on top of side control Blue holds (HG070), Red stays in the idle (%s / %s)" % [_arena.fighter_a.current_clip(), _arena.fighter_b.current_clip()])
	_arena._trigger_action("major")
	_arena.transition_by_red = true  # stands in for Red's move
	_arena.transition_frames = 4
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(_arena.pending_slot == TransitionDefense.BLOCK_SLOT, "R2 held blocks Red's move as it starts (%s)" % _arena.pending_slot)
	_stage("GROUND_OPENGUARDCLINCH", true)
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(_arena.fighter_a.current_clip().ends_with("HB065_00_A"), "under the guard clinch R2 held locks it (%s)" % _arena.fighter_a.current_clip())
	_press("grapple_block", false)
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(_arena.fighter_a.current_clip().ends_with("HB000_02_B"), "letting go of R2 goes back to the idle (%s)" % _arena.fighter_a.current_clip())


func _test_mirrored_hold_does_not_jump() -> void:
	## Regression (operator 06/12/2026, side control top: "de um lado funciona,
	## do outro fica saltando"): the mirrored hold jumped 0.72 m in one frame.
	_stage("GROUND_SIDECTRL")
	_arena.turtle_side.side = -1
	_arena._enter_idle_state("GROUND_SIDECTRL")
	for _frame: int in range(20):
		_arena.fighter_a.advance_pose(1.0 / 60.0)
	var last: Vector3 = _arena.fighter_a.get_pelvis_world_position()
	var step: float = 0.0
	_press("grapple_block")
	ArenaControls.poll(_arena, 1.0 / 60.0)
	_expect(_arena.fighter_a.current_clip() == "mirror/HG070_00_A", "the mirrored side holds with the mirrored clip (%s)" % _arena.fighter_a.current_clip())
	for _frame: int in range(30):
		_arena.fighter_a.advance_pose(1.0 / 60.0)
		var pelvis: Vector3 = _arena.fighter_a.get_pelvis_world_position()
		step = maxf(step, pelvis.distance_to(last))
		last = pelvis
	_press("grapple_block", false)
	_expect(step < 0.1, "no jump into the mirrored hold (largest pelvis step %.3f m)" % step)
