extends SceneTree
## UFC BJJ Opens event (operator 03/12/2026): rules (OpensMatch on the
## "UFC BJJ Opens Rulebook" V4), the gold medal final's submission-only
## regulation and overtime, the octagon drawn on the mat (out of bounds), the
## arena-floor venue and the event card. Look is the operator's call.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const DT: float = 1.0 / 60.0

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_rulesets()
	_test_positive_points()
	_test_no_advantages()
	_test_negative_points()
	_test_decision_order()
	_test_octagon_bounds()
	_test_venue_layout()
	await _test_arena_bout()
	await _test_gold_medal_final()
	print("Godot UFC BJJ Opens tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _sample(state: String, blue_top: bool, initiator: int, serial: int) -> IbjjfMatch.Sample:
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = state
	sample.blue_top = blue_top
	sample.initiator = initiator
	sample.serial = serial
	return sample


func _hold(board: IbjjfMatch, sample: IbjjfMatch.Sample, seconds: float) -> void:
	for frame: int in range(roundi(seconds / DT)):
		board.observe(sample, DT)


func _test_rulesets() -> void:
	var opens: BoutRules = BoutRules.named(BoutRules.UFC_OPENS)
	_expect(opens.uses_points() and opens.is_opens() and opens.rounds == 1 and is_equal_approx(opens.round_seconds, 360.0), "black belt adult: one 6-minute round on points")
	_expect(opens.venue == BoutRules.VENUE_UFC_OPENS and not opens.submission_only_regulation, "bracket matches score from the start, on the arena floor")
	var final_rules: BoutRules = BoutRules.named(BoutRules.UFC_OPENS_FINAL)
	_expect(final_rules.submission_only_regulation and is_equal_approx(final_rules.championship_rest_seconds, 60.0) and is_equal_approx(final_rules.championship_seconds, 240.0), "gold medal final: sub-only 6 min, 1 min rest, 4 min overtime")
	_expect(not BoutRules.named("ibjjf_open").is_opens() and not BoutRules.named("ufc_bjj").is_opens(), "other events keep their boards")
	_expect(OpensMatch.for_rules(opens) is OpensMatch and not (OpensMatch.for_rules(BoutRules.named("ibjjf_open")) is OpensMatch), "each ruleset gets its own points board")
	_expect(OpensMatch.for_rules(opens).scoring_open and not OpensMatch.for_rules(final_rules).scoring_open, "the final starts with positive points closed")
	_expect(EventKits.event_of(BoutRules.UFC_OPENS).is_empty(), "athletes wear their own kit at the Opens")


func _test_positive_points() -> void:
	var board: OpensMatch = OpensMatch.new()
	board.observe(_sample("GROUND_OPENGUARD", true, 0, 1), DT)
	_hold(board, _sample("GROUND_OPENGUARD", true, 0, 1), 2.5)
	_expect(board.cards[0].points == 0, "no points before 3 s of control")
	_hold(board, _sample("GROUND_OPENGUARD", true, 0, 1), 0.6)
	_expect(board.cards[0].points == 2 and "TAKEDOWN" in board.last_call, "takedown: 2 after 3 s")
	board.observe(_sample("GROUND_SIDECTRL", true, 0, 2), DT)
	_hold(board, _sample("GROUND_SIDECTRL", true, 0, 2), 3.1)
	_expect(board.cards[0].points == 4 and "GUARD PASS" in board.last_call, "guard pass: 2, not the IBJJF 3 (%d)" % board.cards[0].points)
	board.observe(_sample("GROUND_MOUNT", true, 0, 3), DT)
	_hold(board, _sample("GROUND_MOUNT", true, 0, 3), 3.1)
	_expect(board.cards[0].points == 8 and "MOUNT" in board.last_call, "mount: 4")
	var direct: OpensMatch = OpensMatch.new()
	direct.observe(_sample("GROUND_MOUNT", true, 0, 1), DT)
	_hold(direct, _sample("GROUND_MOUNT", true, 0, 1), 3.1)
	_expect(direct.cards[0].points == 6 and direct.last_call == "+6  ·  TAKEDOWN + MOUNT", "a takedown straight into the mount is 6: %s" % direct.last_call)
	var sweep: OpensMatch = OpensMatch.new()
	sweep.reset("GROUND_OPENGUARD", true, 0)
	sweep.observe(_sample("GROUND_OPENGUARD", false, 1, 1), DT)
	_hold(sweep, _sample("GROUND_OPENGUARD", false, 1, 1), 3.1)
	_expect(sweep.cards[1].points == 2 and "SWEEP" in sweep.last_call, "sweep: 2 to the fighter who came on top")
	var back: OpensMatch = OpensMatch.new()
	back.reset("GROUND_BACKSIDECTRL", true, 0)
	back.observe(_sample("GROUND_BACKMOUNTNORMAL", true, 0, 1), DT)
	_hold(back, _sample("GROUND_BACKMOUNTNORMAL", true, 0, 1), 3.1)
	_expect(back.cards[0].points == 4 and "BACK CONTROL" in back.last_call, "back control: 4")
	var pull: OpensMatch = OpensMatch.new()
	pull.observe(_sample("GROUND_OPENGUARD", false, 0, 1), DT)
	_hold(pull, _sample("GROUND_OPENGUARD", false, 0, 1), 3.1)
	_expect(pull.cards[0].points == 0 and pull.cards[1].points == 0, "a guard pull scores for nobody")
	_expect(is_equal_approx(IbjjfMatch.new().stall_share(), 0.0) and IbjjfScoring.position_points("GROUND_OPENGUARD", "GROUND_SIDECTRL") == 3, "the IBJJF board keeps its 3-point pass")


func _test_no_advantages() -> void:
	var board: OpensMatch = OpensMatch.new()
	board.observe(_sample("GROUND_OPENGUARD", true, 0, 1), DT)
	_hold(board, _sample("GROUND_OPENGUARD", true, 0, 1), 1.0)
	board.observe(_sample("NEUTRAL", true, 1, 2), DT)
	_expect(board.cards[0].advantages == 0 and board.cards[0].points == 0 and board.pending_fighter < 0, "a near-score is worth nothing")
	var attack: IbjjfMatch.Sample = _sample("SUBMIT_ARMBAR_GUARD", true, 0, 3)
	attack.attacker = 0
	attack.progress = 0.5
	board.observe(attack, DT)
	_expect(board.cards[0].advantages == 0 and board.cards[0].attacks == 1, "a submission attempt is remembered by the referee, not the board")
	var interrupted: OpensMatch = OpensMatch.new()
	interrupted.observe(_sample("GROUND_OPENGUARD", true, 0, 1), DT)
	var counter: IbjjfMatch.Sample = _sample("SUBMIT_ARMBAR_GUARD", true, 1, 2)
	counter.attacker = 1
	interrupted.observe(counter, DT)
	_expect(interrupted.pending_fighter < 0 and interrupted.cards[0].advantages == 0, "a submission during the count cancels the points")


func _test_negative_points() -> void:
	var board: OpensMatch = OpensMatch.new()
	_hold(board, _sample("NEUTRAL", true, 0, 0), OpensMatch.STALL_WARNING_SECONDS + 0.1)
	_expect(board.stall_warned and board.last_call == "STALLING WARNING" and board.cards[0].penalties == 0, "10 s without progress: the warning first")
	_hold(board, _sample("NEUTRAL", true, 0, 0), OpensMatch.NEGATIVE_SECONDS - OpensMatch.STALL_WARNING_SECONDS)
	_expect(board.cards[0].points == -1 and board.cards[1].points == -1, "double stalling: a negative point each, taken off the score")
	_expect(board.cards[0].penalties == 1 and "NEGATIVE POINT" in board.last_call, "the negative point is counted and called")
	var busy: OpensMatch = OpensMatch.new()
	busy.observe(_sample("NEUTRAL", true, 0, 1), DT)
	_hold(busy, _sample("NEUTRAL", true, 0, 1), OpensMatch.NEGATIVE_SECONDS + 0.1)
	_expect(busy.cards[0].penalties == 0 and busy.cards[1].penalties == 1, "only the fighter who did not act is penalized")
	var mounted: OpensMatch = OpensMatch.new()
	mounted.reset("GROUND_MOUNT", true, 0)
	_hold(mounted, _sample("GROUND_MOUNT", true, 0, 0), OpensMatch.NEGATIVE_SECONDS + 0.1)
	_expect(mounted.cards[0].penalties == 0 and mounted.cards[1].penalties == 0, "no stalling count in the mount (operator 13/12/2026)")
	var on_back: OpensMatch = OpensMatch.new()
	on_back.reset("GROUND_BACKMOUNT", true, 0)
	_hold(on_back, _sample("GROUND_BACKMOUNT", true, 0, 0), OpensMatch.NEGATIVE_SECONDS + 0.1)
	_expect(on_back.cards[0].penalties == 0 and on_back.cards[1].penalties == 0, "nor for who took the back")
	board.negative_point(1, "ILLEGAL GUARD PULL")
	_expect(board.last_negative == 1 and "ILLEGAL GUARD PULL" in board.last_call, "other infractions use the same negative point")
	for count: int in range(3):
		board.negative_point(1, "STALLING")
	_expect(board.cards[1].penalties == 5 and board.disqualified == 1, "five negative points disqualify")
	var closed: OpensMatch = OpensMatch.new()
	closed.scoring_open = false
	closed.observe(_sample("GROUND_MOUNT", true, 0, 1), DT)
	_hold(closed, _sample("GROUND_MOUNT", true, 0, 1), 3.5)
	closed.award_submission_exit(0)
	_expect(closed.cards[0].points == 0, "submission-only regulation: no positive points at all")
	closed.observe(_sample("GROUND_SIDECTRL", true, 0, 2), DT)
	_hold(closed, _sample("GROUND_SIDECTRL", true, 0, 2), OpensMatch.NEGATIVE_SECONDS + 0.1)
	_expect(closed.cards[0].points == -1, "but negative points still count there (%d)" % closed.cards[0].points)
	closed.open_scoring_period()
	_expect(closed.scoring_open and closed.cards[0].points == -1 and "OVERTIME" in closed.last_call, "overtime opens the points and keeps the negative ones")


func _test_decision_order() -> void:
	var board: OpensMatch = OpensMatch.new()
	board.cards[0].points = 4
	board.cards[1].points = 2
	_expect(board.decision() == {"winner": 0, "kind": "points"}, "higher score wins")
	board.cards[1].points = 4
	board.history = [[0, 4, "MOUNT"], [1, 4, "BACK CONTROL"]]
	_expect(board.last_scorer() == 1 and board.decision() == {"winner": 1, "kind": "last_point"}, "tied: whoever scored the last point wins")
	board.negative_point(0, "STALLING")
	board.negative_point(1, "STALLING")
	_expect(board.decision() == {"winner": 0, "kind": "last_negative"}, "both on negative points: the most recent one loses")
	var blank: OpensMatch = OpensMatch.new()
	blank.cards[1].attacks = 1
	_expect(blank.decision() == {"winner": 1, "kind": "referee"}, "0-0: referee decision, submission attempts first")
	blank.cards[0].attacks = 1
	blank.cards[0].initiative = 3
	_expect(blank.referee_pick() == 0, "then action")
	blank.cards[1].initiative = 3
	_hold(blank, _sample("GROUND_SIDECTRL", false, 1, 0), 1.0)
	_expect(blank.control_seconds[1] > 0.9 and blank.referee_pick() == 1, "then control")
	_expect(BoutDirector.KIND_TITLES.has("last_point") and BoutDirector.KIND_TITLES.has("last_negative"), "the result line names both tie-breaks")


func _test_octagon_bounds() -> void:
	IbjjfAreaExit.use_area(UfcOpensVenue.OCTAGON_APOTHEM_M, true)
	_expect(is_equal_approx(IbjjfAreaExit.reach(Vector2(3.0, 0.5)), 3.0), "straight faces measure like the square")
	_expect(IbjjfAreaExit.reach(Vector2(3.0, 3.0)) > 4.0, "the corner of the square is outside the octagon")
	_expect(IbjjfAreaExit.restart_for("NEUTRAL", false, Vector2(3.0, 3.0)) == IbjjfAreaExit.Restart.STANDING, "out standing: restart standing in the centre")
	_expect(IbjjfAreaExit.restart_for("GROUND_MOUNT", false, Vector2(0.0, 4.2)) == IbjjfAreaExit.Restart.KEEP_POSITION, "out on the ground: same position in the centre")
	_expect(IbjjfAreaExit.restart_for("GROUND_MOUNT", false, Vector2(0.0, 4.2), 1.0) == IbjjfAreaExit.Restart.STANDING, "a scramble restarts standing")
	_expect(IbjjfAreaExit.restart_for("SUBMIT_RNC", false, Vector2(4.2, 0.0)) == IbjjfAreaExit.Restart.SUBMISSION_EXIT, "a submission taken out of bounds: 2 points and a standing restart")
	_expect(IbjjfAreaExit.restart_for("NEUTRAL", false, Vector2(3.9, 0.0)) == IbjjfAreaExit.Restart.NONE, "inside the line the bout goes on")
	IbjjfAreaExit.use_area(IbjjfAreaExit.EXIT_REACH_M, false)
	_expect(IbjjfAreaExit.restart_for("NEUTRAL", false, Vector2(3.0, 3.0)) == IbjjfAreaExit.Restart.NONE, "the IBJJF square is back")


func _test_venue_layout() -> void:
	_expect(UfcOpensVenue.centers().size() == 6 and UfcOpensVenue.number_of(Vector2.ZERO) == 2, "six octagons, the game plays on OCTAGON 2")
	var segments: Array[Transform3D] = UfcOpensVenue.line_segments(Vector2(12.0, 0.0))
	var radius_ok: bool = segments.size() == 8
	for segment: Transform3D in segments:
		var from_center: Vector3 = segment.origin - Vector3(12.0, segment.origin.y, 0.0)
		radius_ok = radius_ok and absf(from_center.length() - (UfcOpensVenue.OCTAGON_APOTHEM_M - UfcOpensVenue.LINE_WIDTH_M * 0.5)) < 0.001
	_expect(radius_ok, "eight line segments on the octagon's apothem")
	_expect(UfcOpensVenue.mat_field().has_point(Vector2(17.9, -17.9)) and not UfcOpensVenue.mat_field().has_point(Vector2(0.0, 6.5)), "white mat field 36 x 24 m")
	_expect(UfcOpensVenue.neighbour_centers().size() == 3 and not UfcOpensVenue.neighbour_centers().has(Vector2.ZERO), "simulated bouts on the neighbouring octagons only")
	var line: Rect2 = UfcOpensProps.barricade_line()
	var clear: bool = true
	for spot: Transform3D in UfcOpensProps.barricade_spots():
		clear = clear and not UfcOpensVenue.mat_field().has_point(Vector2(spot.origin.x, spot.origin.z))
		clear = clear and spot.origin.z > line.position.y  # the back stays open to the tents
	_expect(clear and UfcOpensProps.barricade_spots().size() > 30, "barricades stand off the mats, front and sides")
	_expect(UfcOpensProps.tent_spots().size() == 7 and UfcOpensProps.tent_spots()[0].z < UfcOpensVenue.mat_field().position.y, "tents in a row behind the mats")
	_expect(UfcOpensProps.table_spots().size() == 6, "one scoring table per octagon")
	_expect(UfcOpensLighting.pool_centers().size() == 5 and UfcOpensLighting.fixture_spots().size() == 24, "a pool of light on each other octagon")
	var banks: Array[UfcOpensStands.Bank] = UfcOpensStands.banks()
	var seat: Transform3D = banks[0].seat(0, 0)
	var top_seat: Transform3D = banks[0].seat(UfcOpensStands.ROWS - 1, 0)
	_expect(banks.size() == 4 and seat.origin.z < UfcOpensVenue.FLOOR_MIN.y and top_seat.origin.y > seat.origin.y + 4.0, "four banks of seats rising away from the floor")
	_expect((seat.basis * Vector3.BACK).dot(Vector3.BACK) > 0.99, "seats face the floor")
	_expect(UfcOpensStands.shell_bounds().encloses(Rect2(UfcOpensVenue.FLOOR_MIN, UfcOpensVenue.FLOOR_MAX - UfcOpensVenue.FLOOR_MIN)), "the bowl encloses the floor")


func _test_arena_bout() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = BoutRules.UFC_OPENS
	arena.opponent_ai = false
	root.add_child(arena)
	await process_frame
	var venue: Node = arena.get_node_or_null("UfcOpensVenue")
	_expect(venue != null and arena.get_node_or_null("BowlArena") == null and arena.get_node_or_null("IbjjfPavilion") == null, "the Opens floor is installed, alone")
	_expect(venue.get_node_or_null("OctagonLines") != null and (venue.get_node("OctagonLines") as MultiMeshInstance3D).multimesh.instance_count == 48, "six red octagons drawn on the mat")
	_expect(venue.find_children("Mat?", "MeshInstance3D", true, false).size() == 6 and venue.find_children("OctagonNumber*", "Label3D", true, false).size() == 6, "six numbered mats")
	_expect(venue.find_child("BigScreen", true, false) != null and venue.find_child("TentRoofs", true, false) != null and venue.find_child("Barricades", true, false) != null, "big screen, tents and barricades")
	_expect("UFC BJJ OPENS" in (venue.find_child("EventLine", true, false) as Label3D).text, "the screen names the event")
	var pans: MultiMeshInstance3D = venue.find_child("SeatPans", true, false)
	var seat_mesh: Mesh = pans.multimesh.mesh
	_expect(pans.multimesh.instance_count > 3000 and seat_mesh is ArrayMesh, "Tripo stadium seats in the stands")
	_expect(venue.find_children("AssentoFixoEquipe*", "MeshInstance3D", true, false).size() == 2 * (UfcOpensProps.tent_spots().size() - UfcOpensProps.VENDOR_TENTS.size()), "two team observers per team canopy")
	var vendors: VenueStaff = venue.find_child("TentVendors", true, false) as VenueStaff
	_expect(vendors != null and vendors.get_child_count() == UfcOpensProps.VENDOR_TENTS.size() and venue.find_child("VendorTables", true, false) != null, "the first and last canopies sell gear, each with a seller (operator 10/12/2026)")
	var spectators: int = 0
	for batch: MultiMeshInstance3D in venue.find_children("Fans*", "MultiMeshInstance3D", true, false):
		spectators += batch.multimesh.instance_count
	var share: float = float(spectators) / pans.multimesh.instance_count
	_expect(share > 0.06 and share < 0.14, "a thin Opens crowd, about a tenth of the seats (operator 13/12/2026: \"tem torcida demais\", 18/12/2026: \"tem que diminuir\"; %.2f)" % share)
	var on_mat: int = 0
	for person: Array in VenueLife.PEOPLE[BoutRules.VENUE_UFC_OPENS]:
		on_mat += int(UfcOpensVenue.mat_field().has_point(Vector2(person[1], person[2])))
	_expect(on_mat == 0, "nobody of the venue's people stands on the mat (%d)" % on_mat)
	_expect((venue.find_child("ScoringTables", true, false) as MultiMeshInstance3D).multimesh.instance_count == 6, "a scoring table with its monitor at each of the six mats")
	var shadows: int = 0
	for light: Node in venue.find_children("*", "Light3D", true, false):
		shadows += 1 if (light as Light3D).shadow_enabled else 0
	_expect(shadows == 1 and venue.find_children("Pool*", "SpotLight3D", true, false).size() == 5, "one shadow-casting key, five pools")
	var world: WorldEnvironment = venue.find_child("Environment", true, false) as WorldEnvironment
	_expect(world != null and world.environment.background_color.get_luminance() > 0.45 and world.environment.ambient_light_energy >= 1.0, "house lighting reaches the stands")
	_expect(is_equal_approx(OctagonBoundary.apothem_m, UfcOpensVenue.HARD_LIMIT_M + CageContact.FACE_THICKNESS_M) and is_equal_approx(OctagonBoundary.diagonal_scale, 1.0), "octagonal hard limit past the line")
	_expect(IbjjfAreaExit.octagonal and is_equal_approx(IbjjfAreaExit.exit_reach_m, UfcOpensVenue.OCTAGON_APOTHEM_M), "out of bounds is the drawn octagon")
	_expect(arena.bout.points is OpensMatch and arena.scoreboard == null, "the Opens board keeps the score")
	var board: IbjjfScoreboardHud = arena.ibjjf_scoreboard
	_expect(board != null and not board.advantage_boxes[0].visible and board.penalty_captions[0].text == "NEG", "scoreboard without advantages, with negative points")
	_expect("OCTAGON 2" in board.banner_label.text and board.stream_label.text == "UFC FIGHT PASS", "event banner and stream")
	arena.grapple_anchor.global_position = Vector3(3.2, 0.0, 3.2)
	ArenaBoutFlow.check_area_exit(arena)
	_expect(arena.area_restarts == 1 and arena.state_machine.current_state == "NEUTRAL", "crossing a diagonal of the octagon restarts in the centre")
	(arena.bout.points as OpensMatch).negative_point(1, "STALLING")
	arena.bout.points.cards[0].points = 2
	board.refresh(arena.bout)
	_expect(board.points_labels[1].text == "-1" and board.penalty_labels[1].text == "1", "a negative point shows on the score and the NEG box")
	arena.bout.time_left = 0.01
	arena.bout.advance(DT)
	_expect(arena.bout.phase == BoutDirector.Phase.OVER and arena.bout.result["kind"] == "points", "time up after one round: the score decides")
	_expect("2--1 PTS" in arena.bout.result_text(), "result line reads the score: %s" % arena.bout.result_text())
	arena.free()
	await process_frame


func _test_gold_medal_final() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = BoutRules.UFC_OPENS_FINAL
	arena.opponent_ai = false
	root.add_child(arena)
	await process_frame
	var bout: BoutDirector = arena.bout
	var board: OpensMatch = bout.points as OpensMatch
	_expect(board != null and not board.scoring_open, "regulation is submission-only")
	_expect(IbjjfScoreboardHud.period_line(bout) == "REGULATION · SUBMISSION ONLY", "the banner says so")
	board.negative_point(0, "STALLING")
	bout.time_left = 0.01
	bout.advance(DT)
	_expect(bout.phase == BoutDirector.Phase.CHAMPIONSHIP_REST and arena.interval, "nobody tapped: rest before overtime, even with a negative point")
	_expect(is_equal_approx(bout.time_left, 60.0) and "OVERTIME" in IbjjfScoreboardHud.period_line(bout), "one minute of rest")
	bout.time_left = 0.01
	bout.advance(DT)
	_expect(bout.phase == BoutDirector.Phase.CHAMPIONSHIP and is_equal_approx(bout.time_left, 240.0) and not arena.interval, "four minutes of overtime")
	_expect(arena.state_machine.current_state == "NEUTRAL" and IbjjfAreaExit.pair_center(arena._pair_landmarks()).length() < 0.05, "overtime starts standing in the center")
	_expect(board.scoring_open and board.cards[0].points == -1, "overtime scores points; the negative point carried over")
	board.cards[1].points = 2
	bout.time_left = 0.01
	bout.advance(DT)
	_expect(bout.phase == BoutDirector.Phase.OVER and int(bout.result["winner"]) == 1 and bout.result["kind"] == "points", "the higher score at the end of overtime wins")
	arena.free()
	await process_frame
