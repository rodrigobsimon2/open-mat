extends SceneTree
## The De La Riva as the open guard, who can use it, and the call for whoever stays on his knees in an
## open guard without passing or standing up (operator 29/12/2026).

const DT: float = 1.0 / 60.0
const KNEELING: String = "GROUND_OPENGUARD"
## Each pull that came loose: where from, its command, the option, its clip, the bone of the other the
## hand is on, and how far from it at most (the wrist is behind the hand, the ribs under the skin).
const PULLS: Array[Array] = [
	["CLINCH_L_SCT|A", "L1 + RS ↓", "BJ_16", "BJ_16", "Bip Neck", 0.22],
	["CLINCH_OVERUNDER|A", "L1 + RS ↓", "BJ_19", "BJ_19", "Bip Spine2", 0.32],
	["CLINCH_OVERUNDER|A", "R1 + RS ↓", "deep_half_pull", "BJ_18", "Bip Spine2", 0.32],
]

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_ways_in()
	_test_no_guard_is_pulled_without_a_grip()
	_test_the_grip_is_held()
	_test_basic_and_bought()
	_test_only_the_arena_has_them()
	_test_getting_up_is_no_pass()
	_test_who_refuses_is_called()
	_test_held_there()
	_test_whoever_tried_is_not_refusing()
	_test_adcc()
	_test_crown()
	await _test_in_the_arena()
	print("Godot open guard tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _options(place: String, input: String) -> Array:
	var state: String = place.get_slice("|", 0)
	var table: Dictionary = MoveCatalog.commands(state, place.get_slice("|", 1))
	return (table.get(input, []) as Array).map(func(option: MoveOption) -> String: return option.id)


func _test_ways_in() -> void:
	for way: Array in [
		["CLINCH_L_SCT|A", "L1 + RS ↓", "B"],
		["GROUND_OPENGUARDCLINCH|A", "RS ↑", "A"],
		["GROUND_OPENGUARD|A", "L2 + RS ↑", "A"]
	]:
		var goal: String = MoveTable.COMMANDS[way[0]][way[1]]
		_expect(goal == "%s>%s" % [BejjMoves.DE_LA_RIVA, way[2]], "%s leads there" % way[0])
		_expect(not _options(way[0], way[1]).is_empty(), "%s has a clip for it" % way[0])
	_expect(IbjjfScoring.is_guard(BejjMoves.DE_LA_RIVA), "it is a guard for the rules")
	_expect(RouteTags.position(BejjMoves.DE_LA_RIVA) == "open_guard", "an open one")
	_expect(BejjMoves.like(BejjMoves.DE_LA_RIVA) == KNEELING, "with the open guard's cameras")


func _test_no_guard_is_pulled_without_a_grip() -> void:
	## Operator 30/12/2026: "elas tem que vir collar tie ou do underhook", "no momento estão soltas".
	for input: String in MoveCatalog.commands("NEUTRAL", "A"):
		for option: MoveOption in MoveCatalog.commands("NEUTRAL", "A")[input]:
			for play: Dictionary in option.plays:
				_expect(str(play.get("then", "A")) == "A", "%s pulls nothing loose" % input)
	for pull: Array in PULLS:
		_expect(pull[2] in _options(pull[0], pull[1]), "%s is pulled from %s" % [pull[2], pull[0]])
	var chosen: Dictionary = {"NEUTRAL|A|R1 + RS ↓": "deep_half_pull"}
	var loadout: MoveLoadout = MoveLoadout.of_career(["deep_half_pull"], chosen)
	var now: Array[MoveOption] = loadout.active("CLINCH_OVERUNDER", "A", "R1 + RS ↓")
	_expect(now.size() == 1 and now[0].id == "deep_half_pull", "who had bought it still has it")


func _test_the_grip_is_held() -> void:
	## From the first frame until he is on his way down.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	ExtraMotion.install(rig, ExtraMotion.BEJJ_PATH)
	for pull: Array in PULLS:
		for second: float in [0.0, 0.15, 0.3]:
			rig.pose_clip_at(pull[3] + "_B", false, second)
			var held: Vector3 = rig.get_bone_world_position(pull[4])
			rig.pose_clip_at(pull[3] + "_A", false, second)
			var off: float = rig.get_bone_world_position("Bip R Hand").distance_to(held)
			_expect(off < pull[5], "%s holds at %.2f s (%.2f m)" % [pull[3], second, off])
	rig.free()


func _test_basic_and_bought() -> void:
	## "Acho que podemos deixar padrão as simples, as outras vão ser animações adicionais".
	var free: MoveLoadout = MoveLoadout.of_career([], {})
	var under: Dictionary = free.routes(BejjMoves.DE_LA_RIVA, "B")
	var inputs: Array = under.values().map(
		func(entry: Dictionary) -> String: return str(entry.get("input", ""))
	)
	for input: String in ["RS ↑", "RS ↓", "L1 + RS ↑", "L1 + RS ↓"]:
		_expect(input in inputs, "everyone sweeps with %s" % input)
	_expect("R1 + RS ↑" not in inputs, "the berimbolo is bought")
	_expect(MoveCatalog.item("berimbolo")["special"], "as a special")
	for id: String in ["BJ_54", "BJ_49", "BJ_50", "BJ_51"]:
		_expect(MoveCatalog.item(id)["price"] == MoveCatalog.VERSION_PRICE, "%s is a version" % id)
	_expect(_options("GROUND_DEEPHALFGUARD|B", "L2 + RS ↑") == ["BJ_92"], "deep half to the back")


func _test_only_the_arena_has_them() -> void:
	## BoutSim plays what it always did; in the arena the CPU stands up too.
	for state: String in [KNEELING, "GROUND_OPENGUARDCLINCH"]:
		var simulated: Dictionary = GrapplingArena._routes_for_track(state, "A")
		_expect(not _reaches_it(simulated), "BoutSim does not stand up in %s" % state)
		var rival: Dictionary = BejjMoves.with_rival_moves(simulated.duplicate(), state, "A")
		_expect(_reaches_it(rival), "the CPU does")
		_expect(rival.size() == simulated.size() + 1, "and has nothing else that is the player's")
	for level: int in 5:
		_test_rival_at(level)
	for role: String in ["A", "B"]:
		var there: Dictionary = GrapplingArena._routes_for_track(BejjMoves.DE_LA_RIVA, role)
		_expect(there.has("escape") and there.size() > 1, "both leave and attack there")


func _test_rival_at(level: int) -> void:
	var brain: OpponentBrain = OpponentBrain.new()
	brain.level = level
	var kneeling: Dictionary = GrapplingArena._routes_for_track(KNEELING, "A")
	kneeling = BejjMoves.with_rival_moves(kneeling, KNEELING, "A")
	var stands: bool = brain.known_slots(kneeling, KNEELING, "A").any(
		func(slot: String) -> bool: return kneeling[slot]["next"] == BejjMoves.DE_LA_RIVA
	)
	_expect(stands, "level %d knows how to stand up" % level)
	var under: Dictionary = GrapplingArena._routes_for_track(BejjMoves.DE_LA_RIVA, "B")
	var clips: Array = brain.known_slots(under, BejjMoves.DE_LA_RIVA, "B").map(
		func(slot: String) -> String: return under[slot]["clip"]
	)
	_expect("BJ_28" in clips and "BJ_31" in clips, "level %d sweeps from it" % level)
	_expect(
		("BJ_53" in clips) == (level >= OpponentBrain.SPECIALS_LEVEL),
		"berimbolo at level %d" % level
	)


func _reaches_it(table: Dictionary) -> bool:
	return table.values().any(
		func(entry: Dictionary) -> bool: return entry["next"] == BejjMoves.DE_LA_RIVA
	)


func _test_getting_up_is_no_pass() -> void:
	var up: Dictionary = {"next": BejjMoves.DE_LA_RIVA, "then": "A"}
	_expect(RouteTags.tag_of(KNEELING, up, "A") == RouteTags.RESET, "standing up passes nothing")
	_expect(
		RouteTags.tag_of("GROUND_OPENGUARDCLINCH", up, "A") == RouteTags.PASS,
		"opening does, as before"
	)
	_expect(
		RouteTags.tag_of(BejjMoves.DE_LA_RIVA, up, "B") == RouteTags.SWEEP, "from below, a sweep"
	)


func _sample(waits: bool, initiator: int = 0, serial: int = 0) -> IbjjfMatch.Sample:
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = KNEELING
	sample.initiator = initiator
	sample.serial = serial
	sample.guard_waits = waits
	return sample


func _watch(board: IbjjfMatch, sample: IbjjfMatch.Sample, seconds: float) -> void:
	for frame: int in roundi(seconds / DT):
		board.observe(sample, DT)


func _penalties(board: IbjjfMatch) -> Array:
	return [board.cards[0].penalties, board.cards[1].penalties]


func _test_who_refuses_is_called() -> void:
	for board: IbjjfMatch in [IbjjfMatch.new(), OpensMatch.new()]:
		board.reset(KNEELING)
		_watch(board, _sample(true), board.stall_warning_seconds + 0.2)
		_expect(board.last_call == IbjjfMatch.PASS_CALL, "the referee says what he wants")
		_expect(board.last_call_fighter == 0, "to whoever is on top")
		_watch(board, _sample(true), board.stall_penalty_seconds - board.stall_warning_seconds)
		_expect(_penalties(board) == [1, 0], "only the one on his knees is penalized")


func _test_held_there() -> void:
	## With R2 held underneath nobody can pass: both are called, as before.
	var board: IbjjfMatch = IbjjfMatch.new()
	board.reset(KNEELING)
	_watch(board, _sample(false), board.stall_penalty_seconds + 0.2)
	_expect(_penalties(board) == [1, 1], "held in the guard, both")
	board.reset(KNEELING)
	_watch(board, _sample(false), board.stall_penalty_seconds * 0.8)
	_watch(board, _sample(true), board.stall_penalty_seconds * 0.2 + 0.2)
	_expect(_penalties(board) == [1, 1], "letting go at the end changes nothing")


func _test_whoever_tried_is_not_refusing() -> void:
	var board: IbjjfMatch = IbjjfMatch.new()
	board.reset(KNEELING)
	board.observe(_sample(true, 0, 1), DT)
	_watch(board, _sample(true, 0, 1), board.stall_penalty_seconds + 0.2)
	_expect(_penalties(board) == [0, 1], "he tried to pass and the other did nothing")


func _test_adcc() -> void:
	var board: AdccMatch = AdccMatch.new()
	board.set_stage(AdccMatch.Stage.POINTS)
	var sample: IbjjfMatch.Sample = _sample(true)
	board.observe(sample, DT)
	board.observe(sample, AdccMatch.STALL_INTERVAL)
	_expect(board.cards[0].warnings == 1, "the ADCC warns the one on top")
	_expect(board.cards[1].warnings == 0, "and not who waits for the pass")


func _test_crown() -> void:
	_expect(is_zero_approx(GrapplingCamera.crown_m(0.4)), "nobody standing: the same shot")
	_expect(
		is_equal_approx(GrapplingCamera.crown_m(1.5), 0.2), "room for the top of a head up there"
	)


func _test_in_the_arena() -> void:
	var arena: GrapplingArena = (
		(load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	)
	arena.practice = true
	arena.opponent_ai = false
	root.add_child(arena)
	await process_frame
	arena.blue_track = "A"
	arena._enter_idle_state(KNEELING)
	_expect(PositionHold.leaves_guard_open(arena), "blue on his knees in an open guard")
	PositionHold.hold(arena, true, DT)
	_expect(not PositionHold.leaves_guard_open(arena), "red holds him there")
	PositionHold.release(arena, true)
	PositionHold.hold(arena, false, DT)
	_expect(PositionHold.leaves_guard_open(arena), "blue holding is no excuse")
	PositionHold.release(arena, false)
	arena._enter_idle_state(BejjMoves.DE_LA_RIVA)
	_expect(not PositionHold.leaves_guard_open(arena), "on his feet he may take his time")
	_expect("DELARIVA" in arena.active_clip, "and they wait in the De La Riva")
	arena.queue_free()
	await process_frame
