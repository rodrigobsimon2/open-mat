extends SceneTree
## ADCC timing, specific scoring, disciplinary calls, arena and career integration.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_scoring()
	_test_stabilization()
	_test_katagatame_mount()
	_test_points_survive_a_change()
	_test_back_recovery()
	_test_penalties()
	_test_guard_pull_exemption()
	_test_career()
	await _test_arena()
	_test_worlds_career()
	await _test_worlds_arena()
	print("Godot ADCC tests: %d passed, %d failed" % [_passed, _failed])
	quit(0 if _failed == 0 else 1)


func _expect(ok: bool, message: String) -> void:
	if ok:
		_passed += 1
	else:
		_failed += 1
		push_error(message)


func _sample(state: String, side: int = 0, initiator: int = 0) -> IbjjfMatch.Sample:
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = state
	sample.blue_top = side == 0
	sample.initiator = initiator
	return sample


func _test_scoring() -> void:
	var scoring: Script = AdccScoring
	var moves: Dictionary = AdccScoring.Move
	_expect(
		scoring.classify("NEUTRAL", "GROUND_BACKSIDECTRL", false, true) == moves.NONE,
		"turtle is no takedown"
	)
	_expect(scoring.points(moves.TAKEDOWN, "GROUND_HALFGUARD") == 2, "takedown into half guard")
	_expect(scoring.points(moves.TAKEDOWN, "GROUND_SIDECTRL") == 4, "clean takedown")
	_expect(
		scoring.classify("GROUND_MOUNT", "GROUND_OPENGUARD", true, true) == moves.NONE
		and scoring.classify("GROUND_SIDECTRL", "GROUND_SIDECTRL", true, true) == moves.NONE
		and scoring.classify("GROUND_HALFGUARD", "GROUND_SIDECTRL", true, true) == moves.REVERSAL,
		"only a turn from inside the guard is a sweep, not one from beneath the mount or the side"
	)
	_expect(scoring.points(moves.REVERSAL, "GROUND_SIDECTRL") == 4, "clean reversal")
	_expect(
		scoring.classify("GROUND_OPENGUARD", "GROUND_MOUNT", false, true) == moves.PASS,
		"direct pass to mount is only a pass"
	)
	_expect(
		scoring.classify("GROUND_SIDECTRL", "GROUND_KNEEONBELLY", false, true) == moves.KNEE,
		"knee on belly"
	)
	_expect(scoring.points(moves.MOUNT, "GROUND_MOUNT") == 2, "mount is two")
	_expect(scoring.points(moves.BACK, "GROUND_BACKMOUNT") == 3, "back is three")
	_expect(
		(
			scoring.division(155.0, false) == "−76.0 KG"
			and scoring.division(155.0, true) == "−76.9 KG"
		),
		"distinct divisions"
	)


func _test_stabilization() -> void:
	var bout: AdccMatch = AdccMatch.new()
	var guard: IbjjfMatch.Sample = _sample("GROUND_OPENGUARD")
	bout.observe(guard, 3.0)
	_expect(bout.cards[0].points == 0, "no takedown in the first half")
	bout.set_stage(AdccMatch.Stage.POINTS)
	var mount: IbjjfMatch.Sample = _sample("GROUND_MOUNT")
	bout.observe(mount, 2.9)
	_expect(bout.cards[0].points == 0, "before three seconds")
	var hold: IbjjfMatch.Sample = _sample("SUBMIT_ARM")
	hold.attacker = 1
	hold.progress = 0.5
	bout.observe(hold, 1.0)
	bout.observe(mount, 0.2)
	_expect(bout.cards[0].points == 0, "submission danger resets the count")
	bout.observe(mount, 3.0)
	_expect(bout.cards[0].points == 3, "pass to mount only scores three after stable")
	_expect(bout.cards[1].attempts == 1, "near finish feeds the decision, not the scoreboard")
	bout.observe(_sample("GROUND_OPENGUARD", 1, 1), 3.0)
	_expect(bout.cards[1].points == 0, "turning the mount over into the guard is no sweep")
	bout.observe(_sample("GROUND_HALFGUARD", 0, 1), 1.0)
	bout.observe(_sample("GROUND_SIDECTRL", 1, 1), 3.0)
	_expect(
		bout.cards[1].points == 4 and bout.points_winner() == 1, "clean red reversal takes the lead"
	)


func _test_katagatame_mount() -> void:
	# HG251_00 from side control, LC070_00 back to mount. The defender
	# can drive the release even though the attacker still has top control.
	for stage in [AdccMatch.Stage.POINTS, AdccMatch.Stage.OVERTIME]:
		for top in [0, 1]:
			for held in [false, true]:
				var bout := AdccMatch.new()
				bout.set_stage(stage)
				bout.observe(_sample("GROUND_HALFGUARD", 1 - top, top), 0.1)
				bout.observe(_sample("GROUND_SIDECTRL", top, top), 3.0 if held else 1.0)
				var earned := 4 if held else 0
				_expect(bout.cards[top].points == earned, "clean sweep needs three seconds in either scoring period")
				var hold := _sample("SUBMIT_KATAGATAME_MOUNT", top, top)
				hold.attacker = top
				bout.observe(hold, 4.0)
				var mount := _sample("GROUND_MOUNT", top, 1 - top)
				bout.observe(mount, 0.25)
				_expect(bout.pending_fighter == top and is_equal_approx(bout.pending_seconds, 0.25), "side to mount through katagatame opens a fresh count")
				_expect(bout.cards[top].points == earned, "no points during the attack")
				bout.observe(mount, 2.75)
				_expect(bout.cards[top].points == (6 if held else 4), "only a separately established mount adds two")
				bout.observe(hold, 1.0)
				bout.observe(mount, 3.0)
				_expect(bout.cards[top].points == (6 if held else 4), "releasing into the same mount never scores twice")
				bout.observe(hold, 1.0)
				bout.observe(_sample("GROUND_HALFGUARD", 1 - top, 1 - top), 3.0)
				_expect(bout.cards[1 - top].points == 0, "escaping an attack does not earn a sweep")


func _test_points_survive_a_change() -> void:
	## Operator 25/12/2026: "os pontos no adcc não estão sendo contabilizados".
	var bout: AdccMatch = AdccMatch.new()
	bout.set_stage(AdccMatch.Stage.POINTS)
	bout.observe(_sample("GROUND_OPENGUARD"), 2.0)
	var regrip: IbjjfMatch.Sample = _sample("GROUND_OPENGUARDCLINCH")
	regrip.initiator = 1
	regrip.serial = 7
	bout.observe(regrip, 1.5)
	_expect(bout.cards[0].points == 2, "the guard changing underneath does not restart the takedown's count (%d)" % bout.cards[0].points)
	var side: IbjjfMatch.Sample = _sample("GROUND_SIDECTRL")
	side.serial = 8
	bout.observe(side, 2.0)
	var north: IbjjfMatch.Sample = _sample("GROUND_NORTHSOUTHNORMAL")
	north.serial = 9
	bout.observe(north, 2.0)
	_expect(bout.cards[0].points == 2, "his own next move restarts the three seconds")
	bout.observe(north, 1.5)
	_expect(bout.cards[0].points == 5, "a pass carried to north-south is still a pass (%d)" % bout.cards[0].points)
	var guard: IbjjfMatch.Sample = _sample("GROUND_OPENGUARD")
	guard.serial = 10
	bout.observe(side, 0.1)
	bout.observe(guard, 5.0)
	_expect(bout.cards[0].points == 5, "nothing is owed for a position he no longer has")
	# "eu passei a guarda e depois montei, não recebi os pontos, nem abriu contagem"
	var chain: AdccMatch = AdccMatch.new()
	chain.observe(_sample("GROUND_OPENGUARD"), 1.0)
	chain.set_stage(AdccMatch.Stage.POINTS)
	side.serial = 1
	chain.observe(side, 1.0)
	var mount: IbjjfMatch.Sample = _sample("GROUND_MOUNT")
	mount.serial = 2
	chain.observe(mount, 1.0)
	var bucking: IbjjfMatch.Sample = _sample("GROUND_MOUNT", 0, 1)
	bucking.serial = 3
	bucking.transitioning = true
	chain.observe(bucking, 2.5)
	_expect(chain.cards[0].points == 5, "a pass turned into a mount pays both once the mount is held, the other bucking or not (%d)" % chain.cards[0].points)
	var lost: AdccMatch = AdccMatch.new()
	lost.observe(_sample("GROUND_OPENGUARD"), 1.0)
	lost.set_stage(AdccMatch.Stage.POINTS)
	lost.observe(side, 1.0)
	lost.observe(mount, 1.0)
	lost.observe(_sample("GROUND_HALFGUARD", 0, 1), 4.0)
	_expect(lost.cards[0].points == 0, "and neither if he is put back in guard first (%d)" % lost.cards[0].points)


func _test_back_recovery() -> void:
	var bout: AdccMatch = AdccMatch.new()
	bout.set_stage(AdccMatch.Stage.POINTS)
	var turtle: IbjjfMatch.Sample = _sample("GROUND_BACKSIDECTRL")
	var back: IbjjfMatch.Sample = _sample("GROUND_BACKMOUNT")
	bout.observe(turtle, 3.0)
	bout.observe(back, 3.0)
	bout.observe(turtle, 1.0)
	bout.observe(back, 3.0)
	_expect(bout.cards[0].points == 3, "quick rehook cannot score again")
	bout.observe(turtle, 3.0)
	bout.observe(back, 3.0)
	_expect(bout.cards[0].points == 6, "rehook after three seconds scores again")


func _test_penalties() -> void:
	var bout: AdccMatch = AdccMatch.new()
	var neutral: IbjjfMatch.Sample = _sample("NEUTRAL")
	for interval: int in range(3):
		bout.observe(neutral, AdccMatch.STALL_INTERVAL)
	_expect(
		bout.cards[0].warnings == 2 and bout.cards[0].net() == 0,
		"first-half passivity warnings accumulate"
	)
	bout.set_stage(AdccMatch.Stage.POINTS)
	_expect(bout.cards[0].net() == -1, "deferred minus as second half starts")
	bout.observe(neutral, AdccMatch.STALL_INTERVAL)
	_expect(bout.cards[0].warnings == 2 and bout.cards[0].net() == -2, "no more warnings")
	bout.observe(_sample("GROUND_OPENGUARD", 0, 1), 3.0, true)
	_expect(
		bout.cards[0].points == 0 and bout.cards[1].net() == -3,
		"voluntary red guard pull is minus one"
	)
	bout.observe_kneeling(0, true, 3.0)
	bout.observe_kneeling(0, true, 3.0)
	_expect(bout.cards[0].net() == -3, "one penalty per continuous kneel")
	bout.restart_for_exit(0, true)
	bout.restart_for_exit(0, true)
	_expect(
		bout.cards[0].net() == -4 and bout.stoppage_left > 0,
		"repeat identified escape earns minus one"
	)
	bout.report_foul(1, "slam", true)
	_expect(bout.disqualified == -1, "slam escape exception")
	bout.report_foul(1, "slam", false)
	_expect(
		bout.disqualified == 1 and not AdccScoring.legal("spike", true), "illegal move disqualifies"
	)


func _test_career() -> void:
	var trials: CareerCalendar.CareerEvent = CareerCalendar._adcc(2027, 3)
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(trials.id)
	_expect(
		event != null and event.playable() and event.ruleset == BoutRules.ADCC_TRIALS,
		"Trials reachable in career"
	)
	_expect(CareerCalendar.event_by_id("adccopen_2026_1").playable(), "Open reachable in career")
	_expect(
		CareerCalendar.event_by_id("adcc_2026_8").needs_qualification,
		"Worlds require qualification"
	)
	var cup: CareerTournament = CareerTournament.create(event, 62, "BTT")
	var state: CareerState = CareerState.new_career()
	while not cup.finished():
		CareerResults.apply_bout(state, event, cup, true, "decision", 0, "Rival")
	_expect(
		cup.placement() == 1 and state.adcc_qualified, "winning the Trials records qualification"
	)


func _test_guard_pull_exemption() -> void:
	var final := AdccMatch.new()
	final.set_stage(AdccMatch.Stage.NEGATIVES_ONLY)
	var crossing := _sample("CLINCH_L_SCT", 0, 1)
	crossing.transitioning = true
	crossing.serial = 1
	final.observe(crossing, 0.1, true)
	final.set_stage(AdccMatch.Stage.POINTS)
	crossing.state = "GROUND_OPENGUARD"
	crossing.transitioning = false
	final.observe(crossing, 3.1, true)
	_expect(final.cards[1].penalties == 0, "pull started before points can land after the horn")
	final.observe(_sample("NEUTRAL"), 0.1)
	crossing.serial = 2
	final.observe(crossing, 3.1, true)
	_expect(final.cards[1].penalties == 1, "a new pull after the horn costs one")
	for phase in [AdccMatch.Stage.SUBMISSION_ONLY, AdccMatch.Stage.NEGATIVES_ONLY, AdccMatch.Stage.POINTS, AdccMatch.Stage.OVERTIME]:
		var board := AdccMatch.new()
		board.set_stage(phase)
		var guard := _sample("GROUND_OPENGUARD", 0, 1)
		board.observe(guard, 2.0, true)
		if phase < AdccMatch.Stage.POINTS:
			board.set_stage(AdccMatch.Stage.POINTS)
		board.observe(guard, 1.1, true)
		_expect(board.cards[1].penalties == int(phase >= AdccMatch.Stage.POINTS), "guard pull uses landing phase %d" % phase)
	var match_state: AdccMatch = AdccMatch.new()
	match_state.set_stage(AdccMatch.Stage.POINTS)
	match_state.observe(_sample("CLINCH_SINGLELEG"), 3.1)
	match_state.observe(_sample("GROUND_OPENGUARD", 1, 0), 3.0, true)
	_expect(match_state.cards[0].penalties == 0, "sustained shot exempts the shooter's guard pull")
	_expect(
		AdccAreaExit.offender(Vector3(4.7, 0, 0), Vector3(3.8, 0, 0)) == 0,
		"identify obvious runner"
	)
	_expect(
		AdccAreaExit.offender(Vector3(4.4, 0, 0), Vector3(4.2, 0, 0)) == -1,
		"no blame for both outside"
	)
	var runner: Vector3 = Vector3(4.1, 0, 0)
	var inside: Vector3 = Vector3(2.0, 0, 0)
	var middle: Vector2 = Vector2(3.05, 0)
	_expect(
		AdccAreaExit.crossed(runner, inside, middle, true),
		"free-standing runner cannot camp past the line"
	)
	_expect(
		not AdccAreaExit.crossed(runner, inside, middle, false), "a paired hold crosses as a unit"
	)


func _check_call_plate(arena: GrapplingArena, bout: BoutDirector, hud: AdccScoreboardHud) -> void:
	_expect(not hud.call_plate.visible, "no call plate while nothing was called")
	bout.adcc.cards[1].points += 2
	bout.adcc._call("+2  ·  TAKEDOWN", 1)
	hud.refresh(bout, 0.0)
	_expect(
		hud.call_plate.visible and hud.call_label.text.begins_with(arena.red_name.to_upper())
		and hud.call_accent.color.r > hud.call_accent.color.b,
		"a call sits on a plate, led by the scorer's name in their corner colour"
	)
	_expect(
		hud.call_plate.position.y + hud.call_plate.size.y < hud.phase_label.position.y,
		"call plate clears the stage tab"
	)
	hud.refresh(bout, AdccScoreboardHud.CALL_SECONDS + 0.1)
	_expect(not hud.call_plate.visible, "the call plate leaves after its time")
	bout.result = {"winner": 1, "kind": "submission", "round": 1, "time": 31.0}
	bout.phase = BoutDirector.Phase.OVER
	hud.refresh(bout, 0.0)
	_expect(
		hud.call_label.text == "%s WINS BY SUBMISSION  ·  0:31" % arena.red_name.to_upper()
		and hud.phase_label.text == "FINAL",
		"result names the winner without a round number; the stage tab reads FINAL"
	)
	bout.result = {"winner": 1, "kind": "points", "round": 2}
	_expect(
		AdccScoreboardHud.result_line(bout, hud.names).ends_with("ON POINTS  ·  2–0"),
		"points result shows the winner's score first"
	)
	bout.adcc.cards[1].points -= 2
	bout.result = {}
	bout.phase = BoutDirector.Phase.ROUND


func _test_arena() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate()
	arena.ruleset = BoutRules.ADCC_TRIALS + BoutRules.ADCC_FINAL_SUFFIX
	arena.opponent_ai = false
	root.add_child(arena)
	var bout: BoutDirector = arena.bout
	var hud: AdccScoreboardHud = arena.adcc_scoreboard
	_expect(
		bout.time_left == 480.0 and bout.adcc.stage == AdccMatch.Stage.NEGATIVES_ONLY,
		"final rules are installed"
	)
	hud.refresh(bout, 0.0)
	_expect(
		hud.clock_label.text == "08:00" and hud.phase_label.text == "NEGATIVE POINTS ONLY",
		"live final strip"
	)
	_expect(
		hud.red.name_label.text == arena.red_name.to_upper() and hud.blue.flag.texture != null,
		"red on left, blue flag"
	)
	_check_call_plate(arena, bout, hud)
	var venue: AdccArenaVenue = arena.get_node("ArenaADCCTrials")
	var marks: Node = venue.get_node("Geometry_Static/MatIsland/MatDecals")
	var active: Marker3D = venue.get_node("Geometry_Static/MatIsland/ActiveMat_Marker")
	_expect(
		marks.get_child_count() == 12 and active.global_position.is_zero_approx(),
		"twelve mats with Mat 03 at origin"
	)
	_expect(
		venue.find_children("adcc_mat_side_desk*", "Node3D", true, false).size() == 12,
		"tables on both flanks"
	)
	_test_spectators(venue)
	var casting: Array[Node] = venue.get_node("Geometry_Static").find_children("*", "GeometryInstance3D", true, false).filter(
		func(node: Node) -> bool: return (node as GeometryInstance3D).cast_shadow != GeometryInstance3D.SHADOW_CASTING_SETTING_OFF and "AwardsPodium" not in str(venue.get_path_to(node))
	)
	_expect(casting.is_empty(), "the hall draws no bands on the mats (%s)" % [casting.map(func(node: Node) -> String: return str(venue.get_path_to(node)))])
	var mat: Node = marks.get_node("Mat03")
	for panel: String in ["Vinyl1m", "Vinyl2m"]:
		var tiles: MultiMeshInstance3D = mat.get_node(panel)
		var vinyl: StandardMaterial3D = tiles.multimesh.mesh.surface_get_material(0)
		_expect(is_equal_approx(vinyl.normal_scale, AdccArenaVenue.WEAVE_RELIEF), "the weave does not blink on the dark vinyl")
		for pose: Transform3D in tiles.get_meta(IbjjfPavilion.PLACEMENTS_META):
			var top: float = pose.origin.y + tiles.multimesh.mesh.get_aabb().end.y
			_expect(is_zero_approx(top) and top < ContactShade.TOP_M, "mat surface clear of decal clipping plane")
	for decal: String in ["CenterLogo", "Fuji"]:
		var plate: PlaneMesh = mat.get_node(decal).mesh
		var pixels: Vector2 = (plate.material as StandardMaterial3D).albedo_texture.get_size()
		_expect(
			is_equal_approx(plate.size.aspect(), pixels.aspect()),
			decal + " uses native proportions"
		)
	var ink: Image = (mat.get_node("Fuji").mesh.material.albedo_texture as Texture2D).get_image()
	_expect(
		(
			ink.get_pixel(36, 36).get_luminance() > 0.99
			and ink.get_pixel(36, 36).a > 0.99
			and ink.get_pixel(0, 0).a < 0.1
		),
		"white Fuji ink on transparent vinyl decal"
	)
	_expect(not mat.has_node("Flo"), "no FloGrappling floor decal")
	_expect(
		(
			mat.get_node("Vinyl1m").multimesh.instance_count == 8
			and mat.get_node("Vinyl2m").multimesh.instance_count == 28
		),
		"staggered panels cover 64 square metres"
	)
	_expect(
		venue.find_child("Mat03CrossLight", true, false) != null, "active mat has cross lighting"
	)
	_test_restart(arena)
	_test_clock(arena)
	bout.rules = BoutRules.named(BoutRules.ADCC_OPEN)
	bout.reset()
	_expect(
		bout.time_left == 360.0 and bout.adcc.stage == AdccMatch.Stage.SUBMISSION_ONLY,
		"regular Open starts at 06:00"
	)
	arena.queue_free()
	await process_frame


func _test_spectators(venue: AdccArenaVenue) -> void:
	var seats: Array[Node3D] = Crowd.seats(venue)
	_expect(seats.size() == 36, "12 officials and two seated corners per mat")
	for seat: Node3D in seats:
		if seat.name.begins_with("AssentoFixoCorner"):
			var offset: Vector2 = (
				Vector2(seat.global_position.x, seat.global_position.z)
				- Vector2(seat.get_meta("face"))
			)
			_expect(
				absf(offset.x) > 4.6 and absf(offset.y) > 4.6, "corner outside both white lines"
			)
	for model: int in AdccGrandstand.MODELS:
		var source: ArrayMesh = load("res://assets/venues/adcc/seated_%03d.res" % model)
		var detail: ArrayMesh = load("res://assets/venues/adcc/seated_detail_%03d.res" % model)
		_expect(detail.surface_get_array_index_len(0) == 4 * source.surface_get_array_index_len(0), "refined spectator silhouette %d" % model)
	var total: int = 0
	for sector: Node in venue.find_children("Seats_*", "Node3D", true, false):
		var fans: int = 0
		for batch: MultiMeshInstance3D in sector.find_children(
			"Fans*", "MultiMeshInstance3D", false, false
		):
			fans += batch.multimesh.instance_count
			_expect(
				(
					batch.multimesh.mesh.get_aabb().size.y < 1.5
					and batch.material_override.get_shader_parameter("clothing") != null
				),
				"textured seated crowd"
			)
		var capacity: int = sector.get_node("SeatPans").multimesh.instance_count
		_expect(fans >= capacity * 0.2 and fans <= capacity * 0.6, "the sector is partly taken: an Open is not a full house (operator 18/12/2026)")
		total += fans
	_expect(total > 700 and total < 1700, "both tiers and courtside seating about a third taken (%d)" % total)
	_check_prints(venue)
	_expect(
		venue.find_child("LEDDiffusers", true, false).multimesh.instance_count == 90,
		"six LED modules per ceiling fixture"
	)
	_expect(
		venue.find_child("ClerestoryGlazing", true, false).multimesh.instance_count == 36,
		"fenestration on all four walls"
	)
	_expect(
		(
			venue.find_children("ADCCGantryBanner*", "Node3D", true, false).size() == 4
			and venue.find_children("ADCCRinkBoard*", "Node3D", true, false).size() == 12
		),
		"ADCC hanging banners"
	)


func _test_restart(arena: GrapplingArena) -> void:
	arena._enter_idle_state("GROUND_MOUNT")
	arena.grapple_anchor.global_position.x += 4.7
	ArenaBoutFlow.check_area_exit(arena)
	var center: Vector2 = IbjjfAreaExit.pair_center(arena._pair_landmarks())
	_expect(
		arena.area_restarts == 1 and arena.state_machine.current_state == "GROUND_MOUNT",
		"leave mat and retain ground position"
	)
	_expect(
		center.length() < 0.05 and arena.bout.adcc.stoppage_left > 0,
		"referee recenters and stops clock"
	)


func _expect_standing_restart(arena: GrapplingArena) -> void:
	var center := IbjjfAreaExit.pair_center(arena._pair_landmarks())
	_expect(center.length() < 0.05 and arena.state_machine.current_state == "NEUTRAL" and arena.active_clip == "AA000_00", "OT starts standing at center %s" % center)
	_expect(not arena.is_transitioning and arena.pending_state.is_empty() and not arena.submission_minigame.active, "no move or submission crosses into OT")
	_expect(arena.bout.adcc.pending_fighter == -1 and arena.bout.adcc.pending_seconds == 0.0, "OT clears unfinished control")


func _test_clock(arena: GrapplingArena) -> void:
	var bout: BoutDirector = arena.bout
	bout.time_left = 240.01
	bout.advance(0.01)
	_expect(bout.adcc.stage == AdccMatch.Stage.POINTS, "second half opens points")
	arena.grapple_anchor.global_position.x += 2.0
	arena.state_machine.stamina_a.apply_drain(12.0)
	var stamina := arena.state_machine.stamina_a.current
	bout.adcc.cards[0].points = 2
	bout.adcc.cards[1].points = 2
	bout.time_left = 0.01
	bout.adcc.cards[1].penalties = 1
	_expect(arena.opponent.view().behind_late(), "the CPU sees an ADCC deficit from a penalty")
	bout.adcc.cards[1].penalties = 0
	bout.advance(0.01)
	_expect_standing_restart(arena)
	_expect(is_equal_approx(arena.opponent.view().time_left_share, 1.0), "the CPU starts overtime with a fresh clock")
	_expect(arena.area_restarts == 1 and arena.state_machine.stamina_a.current == stamina and bout.adcc.cards[0].points == 2 and bout.adcc.cards[1].points == 2, "OT keeps score and stamina without counting an exit")
	_expect(
		bout.phase == BoutDirector.Phase.ADCC_OVERTIME and bout.time_left == 240.0,
		"tied final goes to 4:00 OT"
	)
	bout.time_left = 0.01
	bout.adcc.cards[1].attempts = 1
	bout.advance(0.01)
	_expect(
		(
			bout.phase == BoutDirector.Phase.OVER
			and arena.winner_red
			and bout.result["kind"] == "referee"
		),
		"exactly one overtime then referee decision"
	)


func _test_worlds_career() -> void:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	var worlds: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("adcc_2028_8")
	_expect(session.register_block_reason(worlds) == "QUALIFICATION REQUIRED", "Worlds gate")
	session.state.adcc_qualified = true
	_expect(session.register_block_reason(worlds).is_empty(), "qualified athlete can register")
	for won: bool in [false, true]:
		var cup: CareerTournament = CareerTournament.create(worlds, 67, "BTT")
		while cup.current_round().size() > 4:
			cup.record_player(true, "points")
		cup.record_player(false, "points")
		_expect(
			not cup.finished() and cup.placement() == 0 and cup.round_title() == "THIRD PLACE",
			"bronze playoff after semifinal loss"
		)
		_expect(
			not cup.current_round().has(cup.bronze_rival) and cup.next_opponent() != null,
			"other losing semifinalist"
		)
		cup.record_player(won, "points")
		_expect(
			cup.finished() and cup.placement() == (3 if won else 0),
			"bronze medal requires winning playoff"
		)
	for rules: String in [BoutRules.ADCC_OPEN, BoutRules.ADCC_TRIALS]:
		var event := CareerCalendar.CareerEvent.new()
		event.ruleset = rules
		event.bracket_size = 4
		for won: bool in [false, true]:
			var cup := CareerTournament.create(event, 70, "Gym")
			cup.record_player(false, "points")
			var rival: int = cup.bronze_rival
			_expect(rival > 0 and not cup.is_final(), "ADCC semifinal loser fights for bronze")
			cup.record_player(won, "points")
			_expect(cup.bouts_played == 2 and cup.podium_entrants()[3] == [0 if won else rival], "exactly one bronze from playoff")
			_expect(cup.bout_tally()[0] == (Vector2i(1, 1) if won else Vector2i(0, 2)), "bronze counted in record")
	_test_worlds_spot_lapses(worlds)


func _test_worlds_spot_lapses(worlds: CareerCalendar.CareerEvent) -> void:
	var state: CareerState = CareerState.new_career()
	state.adcc_qualified = true
	var cup: CareerTournament = CareerTournament.create(worlds, 67, "BTT")
	CareerResults.apply_bout(state, worlds, cup, false, "points", 0, "Rival")
	_expect(cup.finished() and not state.adcc_qualified, "fighting the Worlds uses the Trials spot")
	var skipper: CareerState = CareerState.new_career()
	skipper.adcc_qualified = true
	skipper.year = worlds.year
	skipper.month = worlds.month - 1
	CareerWeek.expire_adcc_qualification(skipper)
	_expect(skipper.adcc_qualified, "the spot holds until the Worlds month")
	skipper.month = worlds.month
	CareerWeek.expire_adcc_qualification(skipper)
	_expect(not skipper.adcc_qualified, "skipping the Worlds forfeits the spot")


func _test_worlds_arena() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate()
	arena.ruleset = BoutRules.WORLDS_SUPERFIGHT
	root.add_child(arena)
	var director: BoutDirector = arena.bout
	var hall: Node = arena.get_node("ArenaADCCWorlds")
	var deck: Node3D = hall.get_node("Geometry_Static/MatPlatform")
	_expect(
		deck.get_node("Mat2").global_position.is_zero_approx(), "Superfight plays on center mat"
	)
	_expect(
		deck.get_node("PlatformDeck").mesh.size == Vector3(18, 0.45, 44),
		"Worlds platform dimensions"
	)
	_expect(deck.get_node("Mat2/MatSlab").mesh.size == Vector3(10, 0.05, 10), "ten metre mat")
	_expect(
		(
			not hall.has_node("LutasFundo")
			and (
				hall.find_child("Mat1Spot1", true, false).light_energy * 4
				== hall.find_child("Mat2Spot1", true, false).light_energy
			)
		),
		"isolated final on lit central mat"
	)
	_check_worlds_dressing(hall)
	_expect(
		director.time_left == 1200.0 and director.adcc.stage == AdccMatch.Stage.NEGATIVES_ONLY,
		"Worlds final opening"
	)
	director.time_left = 600.01
	director.advance(0.01)
	_expect(director.adcc.stage == AdccMatch.Stage.POINTS, "Worlds final second half")
	for extra: int in range(2):
		arena._enter_idle_state("GROUND_MOUNT")
		arena.grapple_anchor.global_position.z -= 2.5
		if extra == 1:
			arena.pending_state = "GROUND_MOUNT"
			arena.is_transitioning = true
		director.time_left = 0.01
		director.advance(0.01)
		_expect_standing_restart(arena)
		_expect(
			(
				director.phase == BoutDirector.Phase.ADCC_OVERTIME
				and director.time_left == 600
				and director.round_number == extra + 2
			),
			"Worlds final overtime"
		)
	director.time_left = 0.01
	director.advance(0.01)
	_expect(director.phase == BoutDirector.Phase.OVER, "referee after two tied overtimes")
	var qualifier: BoutRules = BoutRules.named(BoutRules.WORLDS_MAT3)
	_expect(
		(
			qualifier.mat_label == "MAT 03"
			and qualifier.round_seconds == 600
			and qualifier.championship_seconds == 300
			and qualifier.max_overtimes == 1
			and not qualifier.opening_negatives
		),
		"qualifier on side mat"
	)
	_expect(
		(
			not AdccAreaExit.crossed(
				Vector3(4.9, 0, 0), Vector3.ZERO, Vector2.ZERO, true, qualifier.mat_half_m
			)
			and AdccAreaExit.crossed(
				Vector3(5.1, 0, 0), Vector3.ZERO, Vector2.ZERO, true, qualifier.mat_half_m
			)
		),
		"Worlds 5 metre exit threshold"
	)
	arena.queue_free()
	await process_frame


func _check_worlds_dressing(hall: Node) -> void:
	var corners: Array[Node] = hall.find_children(
		"AssentoFixoCorner_*", "MeshInstance3D", true, false
	)
	var facing: bool = corners.size() == 6
	for seat: Node3D in corners:
		var mat: Vector2 = seat.get_meta("face")
		var flat: Vector2 = Vector2(seat.global_position.x, seat.global_position.z)
		var forward: Vector3 = seat.global_basis.z  # backrest sits at -Z
		facing = facing and flat.distance_to(mat) > 5.0
		facing = facing and Vector2(forward.x, forward.z).dot((mat - flat).normalized()) > 0.99
	_expect(facing, "two corners per Worlds mat, seated on the deck facing it")
	var center: MeshInstance3D = hall.find_child("Mat2Spot1Beam", true, false)
	var side: MeshInstance3D = hall.find_child("Mat1Spot1Beam", true, false)
	_expect(
		(
			center != null
			and side != null
			and is_equal_approx(
				side.mesh.material.get_shader_parameter("strength") * 4,
				center.mesh.material.get_shader_parameter("strength")
			)
		),
		"light shafts dim with the side mats in a final"
	)
	var wall: MeshInstance3D = hall.find_child("VideoWall", true, false)
	_expect(
		wall.mesh.material.shading_mode == BaseMaterial3D.SHADING_MODE_UNSHADED,
		"LED wall keeps its own colour under the red wash"
	)


func _check_prints(venue: Node3D) -> void:
	## Operator 18/12/2026: "tem textos no ar", "passando por cima de logos do evento".
	var labels: Array[Node] = venue.find_children("*", "Label3D", true, false)
	_expect(not labels.is_empty(), "the hall has prints")
	for node: Node in labels:
		var label: Label3D = node as Label3D
		_expect(label.alpha_cut != Label3D.ALPHA_CUT_DISABLED, "%s is written to depth: never drawn over a logo in front of it" % label.text)
		_expect(not label.text.begins_with("MAT ") or absf(label.rotation.x) > 1.0, "%s is printed on a mat, not standing in the air" % label.text)
	var long_title: String = "ADCC SOUTH AMERICAN TRIALS · SÃO PAULO OPEN"
	var font: Font = BroadcastStyle.font(true)
	for row: Array in [[AdccHallProps.BOARD_TITLE_M, 0.49], [AdccHallProps.BANNER_TITLE_M, 0.47], [AdccHallProps.BACKDROP_TITLE_M, 0.85]]:
		var pixel: float = AdccHallProps.fitted_pixel(font, long_title, 64, float(row[1]) / 64.0, float(row[0]))
		var width: float = font.get_string_size(long_title, HORIZONTAL_ALIGNMENT_LEFT, -1, 64).x * pixel
		_expect(width <= float(row[0]) + 0.001, "a long title stays on its surface (%.2f of %.2f m)" % [width, float(row[0])])
	_expect(is_equal_approx(AdccHallProps.fitted_pixel(font, "ADCC", 64, 0.01, 4.5), 0.01), "a short one keeps its height")
