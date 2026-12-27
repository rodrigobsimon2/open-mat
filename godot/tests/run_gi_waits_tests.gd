extends "res://tests/run_ufc1_ground_tests.gd"
## A gi bout between its techniques (operator 27/12/2026: "Temos que usar todas as animações do BEJJ, tem
## varias de bloquear pegada, collar tie ainda é o collar tie do nogi, não tem algumas guardas"): the pair
## waits in BeJJ's grips and fights for them, R2 answers with its defence cards, and no position asks for
## a submission the no-gi game would not have an input for ("precisamos deixar os controles parelhos").

const GI_RULES: String = BoutRules.IBJJF_GI_OPEN
const NEW_GUARDS: PackedStringArray = ["GROUND_SPIDERGUARD", "GROUND_RIVASPIDERGUARD", "GROUND_DEEPHALFGUARD"]


func _bank() -> Dictionary:
	return UfcGround.gi_data()


func _rules() -> String:
	return GI_RULES


func _run() -> void:
	_arena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	_arena.ruleset = GI_RULES
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_inputs()
	_test_turns()
	_test_portuguese()
	for state: String in _bank()["waits"]:
		for side: int in [1, -1]:
			_test_wait(state, side)
	_test_no_gi_keeps_its_idles()
	for state: String in _bank()["blocks"]:
		for track: String in _bank()["blocks"][state]:
			_test_defence(state, track)
	for route: String in _bank()["answers"]:
		_test_counter(route)
	print("Godot gi wait tests: %d passed, %d failed" % [_passed, _failed])
	_arena.free()
	quit(1 if _failed > 0 else 0)


func _states() -> Dictionary:
	var states: Dictionary = {}
	for route: Dictionary in OriginalRoutes.data()["routes"] + UfcGround.routes(true):
		states[str(route["state"])] = true
	return states


## Four inputs at most, the same four of the no-gi game, each command with its buttons.
func _test_inputs() -> void:
	var asked: Dictionary = {}
	for state: String in _states():
		for track: String in ["A", "B"]:
			var routes: Dictionary = GrapplingArena._routes_for_track(state, track, GI_RULES)
			for binding: ControlScheme.Binding in ControlScheme.layout(routes, state):
				_expect(binding.input != "", "%s %s: %s has buttons" % [state, track, binding.label])
				_expect(not (binding.input.contains("RS") and binding.input.contains("R3")), "%s %s: %s needs no stick" % [state, track, binding.label])
			for slot: String in routes:
				for entry: Dictionary in routes[slot].get("variants", [routes[slot]]):
					asked["%s|%s|%s" % [state, track, entry["clip"]]] = true
	for key: String in _bank()["takes"]:
		_expect(asked.has(key), key + " is asked for by some input")


## Holds that share an input take turns, and a lesson gets the one it teaches.
func _test_turns() -> void:
	var ground: UfcGround = _new_ground()
	var shared: Dictionary = GrapplingArena._routes_for_track("GROUND_MOUNT", "A", GI_RULES)["sub_fourth"]
	var before: String = ""
	var seen: Dictionary = {}
	for _roll: int in 12:
		var drawn: String = str(ground.variant(shared)["next"])
		_expect(drawn != before, "the same hold does not come twice in a row (%s)" % drawn)
		before = drawn
		seen[drawn] = true
	_expect(seen.size() == (shared["variants"] as Array).size(), "every one has its turn: %s" % [seen.keys()])
	ground.taught = {str(shared["variants"][1]["clip"]): "GI_148"}
	_expect(ground.variant(shared) == shared["variants"][1], "a lesson has its own")


func _test_portuguese() -> void:
	TranslationServer.set_locale("pt_BR")
	var english: RegEx = RegEx.create_from_string("\\b(Guard|Grip|Grips|Reverse|Pass the|Underneath|Side|Mount|Choke|Back|Pull|Hip|Trip)\\b")
	for state: String in _bank()["waits"]:
		for track: String in ["A", "B"]:
			for binding: ControlScheme.Binding in ControlScheme.layout(GrapplingArena._routes_for_track(state, track, GI_RULES), state):
				var shown: String = LocalText.message(binding.label)
				_expect(english.search(shown) == null, "%s %s in Portuguese: %s" % [state, track, shown])
			var title: String = LocalText.message(ArenaStatusText.role_title(state, track, true))
			_expect(english.search(title) == null, "%s %s has a name in Portuguese: %s" % [state, track, title])
	TranslationServer.set_locale("en")


func _pair_clip() -> String:
	return _arena.active_clip.trim_prefix(MirrorBaker.PREFIX)


## Still, then a fight for the grips, then still again; where the cameras look.
func _test_wait(state: String, side: int) -> void:
	var label: String = "%s side %d" % [state, side]
	var row: Dictionary = GiWaits.row(state)
	_place(state, "A", side, false)
	_arena.ground.gi = true
	_arena.ground.waits.settle()
	_arena._enter_idle_state(state)
	_expect(_pair_clip() == row["clip"], "%s waits in the gi's grips (%s)" % [label, _arena.active_clip])
	_expect(_arena.active_clip.begins_with(MirrorBaker.PREFIX) == (_arena.turtle_side.side * int(row["side"]) < 0), label + " on its side")
	var filmed: Transform3D = _arena.camera_space.transform
	_expect(filmed != Transform3D.IDENTITY, label + " has its place in front of the original's cameras")
	_arena.ground.waits.fight(_arena)
	if (row["busy"] as Array).is_empty():
		_expect(not _arena.ground.waits.busy, label + " has one wait only")
		return
	_expect(_pair_clip() in row["busy"] and _arena.ground.waits.busy, "%s fights for the grips (%s)" % [label, _arena.active_clip])
	_expect(_arena.camera_space.transform == filmed, label + " keeps the camera still meanwhile")
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	_expect(_pair_clip() == row["clip"] and not _arena.ground.waits.busy, "%s settles again (%s)" % [label, _arena.active_clip])


func _test_no_gi_keeps_its_idles() -> void:
	for state: String in _bank()["waits"]:
		if state in NEW_GUARDS:
			_expect(GrapplingArena._routes_for_track(state, "A", "ibjjf_open").is_empty(), state + " is only of the gi")
			continue
		_place(state, "A", 1, false)
		_arena.ground.gi = false
		_arena._enter_idle_state(state)
		_expect(not _pair_clip().begins_with(UfcGround.GI_PREFIX), "%s without the gi keeps the game's idle (%s)" % [state, _arena.active_clip])
		_arena.ground.waits.advance(_arena, 60.0)
		_arena.ground.wait(_arena, 60.0)
	_arena.ground.gi = true


## R2 held breaks the grips, and stops a move of the other with the same card.
func _test_defence(state: String, track: String) -> void:
	var cards: Array = GiWaits.defences(state, track).map(func(card: Dictionary) -> String: return str(card["clip"]))
	for by_red: bool in [false, true]:
		var label: String = "%s %s%s" % [state, track, " by Red" if by_red else ""]
		_place(state, track, 1, by_red)
		_arena.ground.gi = true
		_expect(_arena.ground.waits.hold(_arena, by_red) and _pair_clip() in cards, "%s breaks the grips (%s)" % [label, _arena.active_clip])
		_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
		_expect(not _arena.ground.waits.busy and _arena.state_machine.current_state == state, label + " and stays")
	var attack: Array = _attack_on(state, GrapplingArena._other_track(track))
	if attack.is_empty():
		return
	_start(attack[0], attack[1], 1, false)
	_arena.transition_frames = 6
	TransitionDefense.defend(_arena)
	_expect(_pair_clip() in cards, "%s stops %s with the card (%s)" % [state, attack[1]["clip"], _arena.active_clip])
	_expect(_arena._clip_track == GrapplingArena._other_track(track), "%s: who attacked keeps his place in it" % state)
	_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
	_expect(_arena.state_machine.current_state == state, "%s is kept (%s)" % [state, _arena.state_machine.current_state])


func _attack_on(state: String, track: String) -> Array:
	## [key, take] of a technique of the gi that a card of the defender's would stop.
	for key: String in _bank()["takes"]:
		if key.begins_with("%s|%s|%s" % [state, track, UfcGround.GI_PREFIX]) and not _bank()["takes"][key][0].has("hold"):
			return [key, _bank()["takes"][key][0]]
	return []


## A throw reversed in time: the one attacked throws, and lands on top.
func _test_counter(route: String) -> void:
	var answer: Dictionary = _bank()["answers"][route]
	for by_red: bool in [false, true]:
		_start(route, _bank()["takes"][route][0], 1, by_red)
		_arena.transition_frames = 5
		TransitionDefense.defend(_arena, true)
		var defender: FighterRig = _arena.fighter_a if by_red else _arena.fighter_b
		_expect(_pair_clip() == answer["reverse"] and defender.current_clip().ends_with("_A"), "%s is countered (%s)" % [route, _arena.active_clip])
		_advance(_arena.fighter_a.anim_player.current_animation_length + 0.01)
		_expect(_arena.state_machine.current_state == answer["reverse_next"] and _arena.blue_track == ("A" if by_red else "B"), "%s ends with the counter on top" % route)
