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
	_test_arc_stays_above_the_mat()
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
	## Operator 04/12/2026: a half-moon under the player's feet, no glyphs.
	_expect(RangeArc.color_for(StandingRange.Quality.GOOD) == RangeArc.GOOD, "the ideal distance lights a segment green")
	var out_of_range: Color = RangeArc.color_for(StandingRange.Quality.TOO_FAR)
	_expect(out_of_range.r > out_of_range.g * 2.0 and out_of_range.r > out_of_range.b * 2.0 and out_of_range.a > 0.4, "the segment is visibly red out of reach")
	_expect(RangeArc.color_for(StandingRange.Quality.EDGE).a < RangeArc.GOOD.a, "inside the reach it is dimmer")
	var middle: Vector2 = RangeArc.segment_span(1)
	_expect(is_zero_approx(middle.x + middle.y), "the middle segment points at the opponent")
	_expect(RangeArc.segment_span(0).y > middle.x and RangeArc.segment_span(2).x < middle.y, "segments do not touch")
	_expect(is_equal_approx(RangeArc.segment_span(0).x, RangeArc.HALF_ANGLE) and RangeArc.HALF_ANGLE < PI * 0.5, "the three make a half-moon, not a ring")
	var size: Vector3 = RangeArc.sector_mesh(middle.x, middle.y).get_aabb().size
	_expect(size.y < 0.001 and size.z < 0.2 and size.x < 0.8, "a thin flat band on the mat, got %s" % size)
	_expect(RangeArc.OUTER_M - RangeArc.INNER_M < 0.1, "the band is thin")
	for path: String in ["res://arena/range_bars_hud.gd", "res://arena/range_ring.gd", "res://arena/range_meter_hud.gd"]:
		_expect(not ResourceLoader.exists(path), "%s is gone" % path.get_file())


func _test_arc_stays_above_the_mat() -> void:
	## The rig's height moves a centimetre with the feet; the band must not follow it
	## under the mat (operator 11/12/2026: the half-moon came and went).
	var arc: RangeArc = RangeArc.new()
	root.add_child(arc)
	for foot_y: float in [-0.02, -0.013, 0.0, 0.004]:
		arc.refresh(true, Vector3(1.0, foot_y, 2.0), Vector3(1.0, foot_y, 0.5), {})
		_expect(is_equal_approx(arc.global_position.y, RangeArc.LIFT_M), "feet at y %.3f: the band stays at %.3f (got %.3f)" % [foot_y, RangeArc.LIFT_M, arc.global_position.y])
	_expect(RangeArc.LIFT_M > 0.02, "the band clears the mat's bevels")
	arc.free()


func _place(gap_m: float) -> void:
	ArenaBoutFlow.reset_positions(_arena, true)
	_arena.fighter_b.position.z += gap_m - _arena._fighter_distance_m()
	_arena.fighter_a.advance_pose(0.0)
	_arena.fighter_b.advance_pose(0.0)
	ArenaHud.refresh(_arena)


func _test_meter_follows_distance() -> void:
	_place(1.6)
	_expect(absf(_arena._fighter_distance_m() - 1.6) < 0.02, "fixture sets the pair 1.6 m apart")
	var arc: RangeArc = _arena.range_arc
	_expect(arc.visible and arc.get_child_count() == 3, "the half-moon shows while standing")
	_expect(arc.qualities[1] == StandingRange.Quality.GOOD, "the double leg segment is lit at its distance")
	_expect(arc.qualities[0] == StandingRange.Quality.TOO_FAR, "the clinch segment is red at 1.6 m")
	_expect(arc.qualities[2] == StandingRange.Quality.GOOD, "the kani basami segment is lit at 1.6 m")
	var blue: Vector3 = _arena.fighter_a.get_bip_world_position()
	var red: Vector3 = _arena.fighter_b.get_bip_world_position()
	_expect(Vector2(arc.global_position.x - blue.x, arc.global_position.z - blue.z).length() < 0.01, "it sits under the player's feet")
	var facing: Vector3 = arc.global_basis.z
	var toward: Vector3 = Vector3(red.x - blue.x, 0.0, red.z - blue.z).normalized()
	_expect(facing.dot(toward) > 0.99, "it opens toward the opponent")
	_place(1.0)
	_expect(arc.qualities[0] != StandingRange.Quality.TOO_FAR, "stepping in lights the clinch segment")
	_place(1.6)
	_arena._trigger_action("takedown")
	ArenaHud.refresh(_arena)
	_expect(not arc.visible, "it hides once the entry starts")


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
