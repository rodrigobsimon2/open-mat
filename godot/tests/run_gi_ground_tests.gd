extends "res://tests/run_ufc1_ground_tests.gd"
## The techniques of the gi (BeJJ's clips, tools/gi_ground_table.gd) through the real arena: they
## belong to gi bouts alone, their submissions follow the chase and every one has a way out.

const GI_RULES: String = BoutRules.IBJJF_GI_OPEN
const NO_GI_RULES: String = "ibjjf_open"


func _bank() -> Dictionary:
	return UfcGround.gi_data()


func _rules() -> String:
	return GI_RULES


func _run() -> void:
	_arena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	_arena.ruleset = GI_RULES
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_expect(_arena.ground.gi, "the arena knows the bout is in the gi")
	_test_only_in_the_gi()
	_test_every_input()
	_test_names()
	_test_share()
	_test_every_clip_is_there()
	for key: String in _bank()["takes"]:
		for take: Dictionary in _bank()["takes"][key]:
			_test_take(key, take, 1, false)
			_test_take(key, take, -1 if TurtleSide.keeps_side(key.get_slice("|", 0)) else 1, true)
	for hold: String in _bank()["holds"]:
		if _bank()["holds"][hold]["games_escape"]:
			_test_shared_hold(hold)
		else:
			_test_hold(hold, 1)
			_test_hold(hold, -1)
	_test_simulated()
	print("Godot gi ground tests: %d passed, %d failed" % [_passed, _failed])
	_arena.free()
	quit(1 if _failed > 0 else 0)


func _test_only_in_the_gi() -> void:
	for route: Dictionary in _bank()["routes"]:
		var state: String = str(route["state"])
		for entry: Dictionary in GrapplingArena._routes_for_track(state, str(route["role"]), NO_GI_RULES).values():
			_expect(not str(entry["clip"]).begins_with(UfcGround.GI_PREFIX), "%s has nothing of the gi without it (%s)" % [state, entry["clip"]])
	var ground: UfcGround = UfcGround.new()
	for key: String in _bank()["takes"]:
		var where: PackedStringArray = key.split("|")
		if not where[2].begins_with(UfcGround.GI_PREFIX):
			for _roll: int in 8:
				var shown: Dictionary = ground.begin(where[0], where[1], {"clip": where[2], "next": "GROUND_MOUNT"}, where[2], 1)
				_expect(not str(shown.get("clip", "")).contains(UfcGround.GI_PREFIX), key + " keeps the gi's take out of a no-gi bout")


## Every new trade of a position has buttons of its own.
func _test_every_input() -> void:
	for route: Dictionary in _bank()["routes"]:
		var state: String = str(route["state"])
		var routes: Dictionary = GrapplingArena._routes_for_track(state, str(route["role"]), GI_RULES)
		var bound: bool = ControlScheme.layout(routes, state).any(func(binding: ControlScheme.Binding) -> bool:
			return routes.has(binding.slot) and _asks_for(routes[binding.slot], str(route["clip"])) and not binding.input.is_empty())
		_expect(bound or route["kind"] == "D", "%s %s has buttons for %s" % [state, route["role"], route["clip"]])


func _asks_for(entry: Dictionary, clip: String) -> bool:
	return (entry.get("variants", [entry]) as Array).any(func(one: Dictionary) -> bool: return one["clip"] == clip)


func _test_names() -> void:
	for state: String in _bank()["states"]:
		_expect(OriginalRoutes.TITLES.has(state), state + " has a name")
		if state.begins_with("SUBMIT_"):
			_expect(RouteTags.sub_kind(state) == _kind(state), "%s is a %s" % [state, RouteTags.sub_kind(state)])


func _kind(hold: String) -> String:
	if hold.contains("LOCK_") and not hold.contains("CHOKE"):
		return RouteTags.SUB_ARM
	return RouteTags.SUB_LEG if hold.contains("BANANASPLIT") or hold.contains("ELECTRICCHAIR") else RouteTags.SUB_CHOKE


## Three in four moves that have a technique of the gi show it.
func _test_share() -> void:
	var ground: UfcGround = _new_ground()
	ground.rng.seed = 7
	var entry: Dictionary = _route_playing("GROUND_OPENGUARD", "A", "HA202_00")
	var seen: int = 0
	for _roll: int in 400:
		seen += int(str(ground.begin("GROUND_OPENGUARD", "A", entry, "HA202_00", 1).get("clip", "")).contains(UfcGround.GI_PREFIX))
	_expect(absf(seen / 400.0 - UfcGround.GI_SHARE) < 0.08, "a guard pass is the gi's in %d of 400" % seen)


func _test_every_clip_is_there() -> void:
	for hold: String in _bank()["holds"]:
		var parts: PackedStringArray = ["ATTEMPT_00", "STAGE_0", "WIN_1"]
		if not _bank()["holds"][hold]["games_escape"]:
			parts.append_array(["ATTEMPT_01", "BREAK"])
		for stage: int in range(1, StagedHold.STAGES + 1):
			parts.append_array(["ENTER_%d" % stage, "STAGE_%d" % stage])
		for part: String in parts:
			_expect(_arena._has_paired_clip("%s_%s" % [hold, part]), "%s has its %s" % [hold, part])


## The stages change only at the end of a clip: ten looks a second see them all.
func _chase_step() -> float:
	return 0.1


## A hold the game already had is locked and squeezed the gi's way and left the game's way.
func _test_shared_hold(hold: String) -> void:
	_lock(hold, 1)
	_expect(_arena.active_clip.ends_with(hold + "_STAGE_0"), hold + " starts at the first stage (%s)" % _arena.active_clip)
	_chase(1.0, 5.0)
	_expect(_arena.active_clip.ends_with(hold + "_STAGE_5"), hold + " reaches the last (%s)" % _arena.active_clip)
	_expect(_arena.ground.escape_entry(_arena.state_machine.current_state, "", 1).is_empty(), hold + " is escaped the game's way")
	_submission_off()
	ArenaActions.defender_escapes(_arena)
	_expect(_arena.is_transitioning and not _arena.active_clip.contains(UfcGround.GI_PREFIX), hold + " leaves by the game's clip (%s)" % _arena.active_clip)
	_expect(_arena.ground.parting_sec >= GrapplingArena.TRANSITION_BLEND_SEC, hold + " blends from its own pose into it")
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	_expect(not _arena.state_machine.current_state.begins_with("SUBMIT_"), hold + " is over (%s)" % _arena.state_machine.current_state)
	_lock(hold, 1)
	ArenaBoutFlow.finish_submission(_arena)
	_expect((hold + "_WIN_1") in _arena.active_clip, hold + " ends in its tap (%s)" % _arena.active_clip)


## In the gi's own holds the attacker plays track A and may come from underneath.
func _test_hold(hold: String, side: int) -> void:
	var label: String = "%s side %d" % [hold, side]
	var role: String = str(_hold_key(hold)[0]).get_slice("|", 1)
	var origin: String = _lock(hold, side)
	_expect(_arena.active_clip.ends_with(hold + "_STAGE_0") and _arena.fighter_a.current_clip().ends_with("_A"), label + " starts at the first stage (%s)" % _arena.active_clip)
	_chase(1.0, 7.0)
	_expect(_arena.active_clip.ends_with(hold + "_STAGE_5"), label + " reaches the last (%s)" % _arena.active_clip)
	_submission_off()
	ArenaActions.defender_escapes(_arena)
	_back_where_it_was(hold, origin, role, side, label + " broken")
	_lock(hold, side)
	_submission_off()
	_arena._trigger_action("escape")
	_back_where_it_was(hold, origin, role, side, label + " let go")
	_lock(hold, side)
	ArenaBoutFlow.finish_submission(_arena)
	_expect((hold + "_WIN_1") in _arena.active_clip and _arena.fighter_a.current_clip().ends_with("_A"), label + " ends in its tap (%s)" % _arena.active_clip)


func _back_where_it_was(hold: String, origin: String, role: String, side: int, label: String) -> void:
	_expect(_arena.is_transitioning and _arena.active_clip.contains(hold), "%s plays its own clip (%s)" % [label, _arena.active_clip])
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	_expect(_arena.state_machine.current_state == origin, "%s ends in %s (%s)" % [label, origin, _arena.state_machine.current_state])
	_expect(_arena.blue_track == role, label + " gives the attacker his place back")
	_expect(_arena.turtle_side.side == side, label + " ends on the side it came from")


## Simulated bouts in the gi end by the gi's submissions too, and without it never.
func _test_simulated() -> void:
	var lengths: Dictionary = JSON.parse_string(FileAccess.get_file_as_string("res://assets/clip_lengths.json")) as Dictionary
	for route: Dictionary in _bank()["routes"]:
		_expect(lengths.has(route["clip"]), str(route["clip"]) + " has its length in the simulation")
