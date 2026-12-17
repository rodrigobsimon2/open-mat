extends SceneTree
## Standing range: measure of each entry, its bars under the opponent and its effect on the
## defender's block window.
## Run with: ./tools/godot_test run_standing_range_tests

var _arena: GrapplingArena
var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_measure()
	_test_meter_geometry()
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_meter_follows_distance()
	_test_measure_changes_block_window()
	_arena.free()
	print("Godot standing range tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


func _test_measure() -> void:
	var standing: Dictionary = GrapplingArena.STATE_TRANSITIONS["NEUTRAL"]
	var shot: Dictionary = standing["takedown"]
	var roll: Dictionary = standing["sub_alt"]
	var grip: Dictionary = standing["minor"]
	var sweet: Vector2 = StandingRange.sweet_spot("takedown", shot)
	_expect(is_equal_approx(sweet.x, 1.47) and is_equal_approx(sweet.y, 1.80), "the shot's sweet spot surrounds the clip's own distance, got %s" % sweet)
	_expect(StandingRange.quality("takedown", shot, 1.60) == StandingRange.Quality.GOOD, "1.60 m is a well-measured shot")
	_expect(StandingRange.quality("takedown", shot, 1.25) == StandingRange.Quality.EDGE, "1.25 m is a crowded shot")
	_expect(StandingRange.quality("takedown", shot, 1.90) == StandingRange.Quality.TOO_FAR, "1.90 m is out of reach")
	_expect(StandingRange.quality("takedown", shot, 0.90) == StandingRange.Quality.TOO_CLOSE, "no room to shoot at 0.90 m")
	_expect(StandingRange.quality("sub_alt", roll, 1.50) == StandingRange.Quality.GOOD, "the roll is measured for 1.5 m")
	_expect(StandingRange.quality("sub_alt", roll, 1.25) == StandingRange.Quality.EDGE, "a short roll is the edge")
	_expect(StandingRange.quality("minor", grip, 1.0) == StandingRange.Quality.GOOD, "a grip at arm's length is good")
	_expect(StandingRange.quality("minor", grip, 1.25) == StandingRange.Quality.EDGE, "a lunging grip is the edge")
	_expect(StandingRange.window_frames(StandingRange.Quality.GOOD) < 0, "a good measure shortens the block window")
	_expect(StandingRange.window_frames(StandingRange.Quality.EDGE) > 0, "a stretched entry is easier to block")
	_expect(StandingRange.window_frames(StandingRange.Quality.TOO_FAR) == 0, "out of range changes nothing")


func _test_meter_geometry() -> void:
	## Operator 17/12/2026: only the letters above the scoreboard, in the order A C T.
	_expect("".join(RangeLetters.LETTERS) == "ACT" and RangeLetters.SLOTS == PackedStringArray(["sub_alt", "minor", "takedown"]), "the chips read A C T: attack, clinch, takedown")
	_expect(RangeLetters.color_for(StandingRange.Quality.GOOD) == RangeLetters.GOOD and RangeLetters.color_for(StandingRange.Quality.EDGE) == RangeLetters.EDGE, "green at the distance, amber inside the reach")
	_expect(RangeLetters.color_for(StandingRange.Quality.TOO_FAR) == UiTokens.MUTED and RangeLetters.color_for(StandingRange.Quality.TOO_CLOSE) == UiTokens.MUTED, "grey when the entry cannot be made")
	for path: String in ["res://arena/range_bars_hud.gd", "res://arena/range_ring.gd", "res://arena/range_meter_hud.gd", "res://arena/range_arc.gd", "res://arena/range_bars.gd"]:
		_expect(not ResourceLoader.exists(path), "%s is gone" % path.get_file())


func _place(gap_m: float) -> void:
	ArenaBoutFlow.reset_positions(_arena, true)
	_arena.fighter_b.position.z += gap_m - _arena._fighter_distance_m()
	_arena.fighter_a.advance_pose(0.0)
	_arena.fighter_b.advance_pose(0.0)
	ArenaHud.refresh(_arena)


func _test_meter_follows_distance() -> void:
	_place(1.6)
	_expect(absf(_arena._fighter_distance_m() - 1.6) < 0.02, "fixture sets the pair 1.6 m apart")
	var cue: RangeLetters = _arena.range_letters
	_expect(cue.visible, "the letters show while standing")
	_expect(cue.qualities[2] == StandingRange.Quality.GOOD, "T is lit at the double leg's distance")
	_expect(cue.qualities[1] == StandingRange.Quality.TOO_FAR, "C is out of reach at 1.6 m")
	_expect(cue.qualities[0] == StandingRange.Quality.GOOD, "A is lit at 1.6 m")
	var stamina: Rect2 = _arena.stamina_hud.blue_bar.get_global_rect()
	_expect(is_equal_approx(cue.position.x, stamina.position.x) and cue.position.y + RangeLetters.CHIP < stamina.position.y, "they sit over the player's stamina bar (%s over %s)" % [cue.position, stamina.position])
	_place(1.0)
	_expect(cue.qualities[1] != StandingRange.Quality.TOO_FAR, "stepping in lights C")
	_place(1.6)
	_arena._trigger_action("takedown")
	ArenaHud.refresh(_arena)
	_expect(not cue.visible, "it hides once the entry starts")


func _test_measure_changes_block_window() -> void:
	_place(1.6)
	_arena._trigger_action("takedown")
	var good: int = TransitionDefense.window_frames(_arena)
	_expect(_arena.pending_range_frames == StandingRange.GOOD_WINDOW_FRAMES, "a measured shot carries the good bonus")
	_place(1.25)
	_arena._trigger_action("takedown")
	var stretched: int = TransitionDefense.window_frames(_arena)
	_expect(stretched - good == StandingRange.EDGE_WINDOW_FRAMES - StandingRange.GOOD_WINDOW_FRAMES, "a badly measured shot leaves %d more frames to sprawl" % (stretched - good))
	ArenaBoutFlow.reset_positions(_arena, true)
	_arena._enter_idle_state("GROUND_SIDECTRL")
	_arena._trigger_action("major")
	_expect(_arena.pending_range_frames == 0, "ground transitions have no range measure")
