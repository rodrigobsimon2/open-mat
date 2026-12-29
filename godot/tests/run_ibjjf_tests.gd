extends SceneTree
## IBJJF No-Gi event: rules (IbjjfScoring), live scoreboard (IbjjfMatch),
## BoutDirector points path, broadcast HUD and the convention hall.
## Source: operator specs "regras_ranking_e_hud_ibjjf_no_gi" and
## "planta_e_blockout_3d_arena_ibjjf" (29/11/2026). Look is the operator's call.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const DT: float = 1.0 / 60.0

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_rulesets()
	_test_prohibited_moves()
	_test_position_points()
	_test_penalty_ladder()
	_test_decision_order()
	_test_stabilization()
	_test_near_score_and_attack()
	_test_progressive_chain()
	_test_count_runs_during_attempts()
	_test_rulebook_review()
	_test_stalling()
	_test_stalling_exceptions()
	_test_area_exit_rule()
	_test_ranking_points()
	await _test_arena_bout()
	print("Godot IBJJF tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_rulesets() -> void:
	var open: BoutRules = BoutRules.named("ibjjf_open")
	_expect(open.uses_points() and open.rounds == 1 and is_equal_approx(open.round_seconds, 600.0), "IBJJF Open: one 10-minute bout on points")
	_expect(open.open_scoring and open.venue == BoutRules.VENUE_IBJJF_MAT, "open scoring in the IBJJF hall")
	_expect(open.broadcast == "youtube", "Opens stream on YouTube")
	_expect(BoutRules.named("ibjjf_grand_slam").broadcast == "flograppling", "Grand Slams stream on FloGrappling")
	_expect(not BoutRules.named("ufc_bjj").uses_points() and BoutRules.named("ufc_bjj").venue == BoutRules.VENUE_BOWL, "UFC BJJ keeps judges and the bowl")


func _test_position_points() -> void:
	_expect(IbjjfScoring.score_for("NEUTRAL", "GROUND_OPENGUARD", true) == 2, "takedown into guard scores 2")
	_expect(IbjjfScoring.score_for("CLINCH_BODYLOCK", "GROUND_SIDECTRL", true) == 2, "takedown from the clinch scores 2")
	_expect(IbjjfScoring.score_for("NEUTRAL", "GROUND_OPENGUARD", false) == 0, "guard pull scores nothing")
	_expect(IbjjfScoring.position_points("GROUND_HALFGUARD", "GROUND_SIDECTRL") == 3, "half guard to side control is a pass (3)")
	_expect(IbjjfScoring.position_points("GROUND_OPENGUARD", "GROUND_NORTHSOUTHNORMAL") == 3, "guard to north-south is a pass (3)")
	_expect(IbjjfScoring.position_points("GROUND_SIDECTRL", "GROUND_NORTHSOUTHNORMAL") == 0, "side to north-south is not a new pass")
	_expect(IbjjfScoring.position_points("GROUND_SIDECTRL", "GROUND_MOUNT") == 4, "mount scores 4")
	_expect(IbjjfScoring.position_points("GROUND_MOUNT", "GROUND_MOUNTCLINCH") == 0, "mount to mount clinch is the same mount")
	_expect(IbjjfScoring.position_points("GROUND_BACKSIDECTRL", "GROUND_BACKMOUNTNORMAL") == 4, "back take scores 4")
	_expect(IbjjfScoring.position_points("GROUND_HALFGUARD", "GROUND_MOUNT") == 7, "guard passed straight into the mount: 3 + 4")
	_expect(IbjjfScoring.position_points("GROUND_OPENGUARD", "GROUND_BACKMOUNTNORMAL") == 4, "back take from the guard is not a pass")
	var direct: IbjjfMatch = IbjjfMatch.new()
	direct.reset("GROUND_HALFGUARD")
	_hold(direct, _sample("GROUND_MOUNT", true, 0, 1), 3.2)
	_expect(direct.cards[0].points == 7 and "GUARD PASS + MOUNT" in direct.last_call, "the call names pass and mount")


func _test_penalty_ladder() -> void:
	var offender: IbjjfScoring.Card = IbjjfScoring.Card.new()
	var opponent: IbjjfScoring.Card = IbjjfScoring.Card.new()
	_expect(not IbjjfScoring.apply_penalty(offender, opponent) and opponent.advantages == 0 and opponent.points == 0, "1st penalty is a warning")
	IbjjfScoring.apply_penalty(offender, opponent)
	_expect(opponent.advantages == 1, "2nd penalty: +1 advantage to the opponent")
	IbjjfScoring.apply_penalty(offender, opponent)
	_expect(opponent.points == 2, "3rd penalty: +2 points to the opponent")
	_expect(IbjjfScoring.apply_penalty(offender, opponent) and offender.disqualified(), "4th penalty disqualifies")


func _cards(blue: Array, red: Array) -> Array[IbjjfScoring.Card]:
	var out: Array[IbjjfScoring.Card] = []
	for values: Array in [blue, red]:
		var card: IbjjfScoring.Card = IbjjfScoring.Card.new()
		card.points = values[0]
		card.advantages = values[1]
		card.penalties = values[2]
		if values.size() > 3:
			card.attacks = values[3]
		out.append(card)
	return out


func _test_decision_order() -> void:
	var cards: Array[IbjjfScoring.Card] = _cards([2, 0, 0], [0, 5, 0])
	_expect(IbjjfScoring.decision(cards[0], cards[1]) == {"winner": 0, "kind": "points"}, "points beat advantages")
	cards = _cards([2, 1, 0], [2, 2, 0])
	_expect(IbjjfScoring.decision(cards[0], cards[1]) == {"winner": 1, "kind": "advantages"}, "tied points: advantages decide")
	cards = _cards([2, 1, 2], [2, 1, 1])
	_expect(IbjjfScoring.decision(cards[0], cards[1]) == {"winner": 1, "kind": "penalties"}, "then fewer penalties")
	cards = _cards([0, 0, 0, 1], [0, 0, 0, 3])
	_expect(IbjjfScoring.decision(cards[0], cards[1]) == {"winner": 1, "kind": "referee"}, "total tie: referee picks the attacker")


func _sample(state: String, blue_top: bool, initiator: int, serial: int) -> IbjjfMatch.Sample:
	var sample: IbjjfMatch.Sample = IbjjfMatch.Sample.new()
	sample.state = state
	sample.blue_top = blue_top
	sample.initiator = initiator
	sample.serial = serial
	return sample


func _hold(match_state: IbjjfMatch, sample: IbjjfMatch.Sample, seconds: float) -> void:
	for frame: int in range(roundi(seconds / DT)):
		match_state.observe(sample, DT)


func _test_rulebook_review() -> void:
	## IBJJF Rules Book v6.1 (June 2024), reviewed 01/12/2026.
	_expect(IbjjfScoring.position_points("GROUND_BACKMOUNTFACEUP", "GROUND_BACKMOUNTFACEUPBODYTRIANGLE") == 0, "body triangle scores nothing (4.5: advantage only)")
	_expect(IbjjfScoring.position_points("GROUND_BACKMOUNTFACEUPBODYTRIANGLE", "GROUND_BACKMOUNTNORMAL") == 0, "body triangle back to hooks is the same back, no new points")
	_expect(not IbjjfScoring.is_guard("GROUND_SALLAVERYCLINCH") and IbjjfScoring.is_mount("GROUND_SALLAVERYCLINCH"), "the S-mount posture is a mount, not a guard")
	_expect(IbjjfScoring.position_points("GROUND_SALLAVERYCLINCH", "GROUND_MOUNT") == 0, "S-mount back to mount scores nothing (was a phantom 3 + 4)")
	_expect(IbjjfScoring.score_for("CLINCH_L_SCT", "GROUND_SPRAWLNORMAL", true) == 0, "a snapdown to the front headlock is not yet a takedown (4.1.2)")
	_expect(IbjjfScoring.score_for("CLINCH_BODYLOCK", "GROUND_BACKSIDECTRL", true) == 2, "a takedown riding the back with a knee down scores 2")
	var headlock: IbjjfMatch = IbjjfMatch.new()
	headlock.reset()
	_hold(headlock, _sample("GROUND_SPRAWLNORMAL", true, 0, 1), 3.2)
	_expect(headlock.cards[0].points == 0, "holding the front headlock: no points yet")
	_hold(headlock, _sample("GROUND_BACKSIDECTRL", true, 0, 2), 3.2)
	_expect(headlock.cards[0].points == 2 and "TAKEDOWN" in headlock.last_call, "taking the back from it completes the takedown: 2")
	var relinquish: IbjjfMatch = IbjjfMatch.new()
	relinquish.reset("GROUND_SIDECTRL", true, 0)
	_hold(relinquish, _sample("GROUND_MOUNT", true, 0, 1), 3.2)
	_hold(relinquish, _sample("GROUND_SIDECTRL", true, 0, 2), 1.0)
	_hold(relinquish, _sample("GROUND_MOUNT", true, 0, 3), 3.2)
	_expect(relinquish.cards[0].points == 4, "a mount given up and taken again does not score twice (3.2)")
	_hold(relinquish, _sample("GROUND_BACKMOUNTNORMAL", true, 0, 4), 3.2)
	_expect(relinquish.cards[0].points == 8, "mount straight to the back: another 4 (4.4)")
	var interrupted: IbjjfMatch = IbjjfMatch.new()
	interrupted.reset("GROUND_HALFGUARD", true, 0)
	_hold(interrupted, _sample("GROUND_MOUNT", true, 0, 1), 1.0)
	var attack: IbjjfMatch.Sample = _sample("SUBMIT_KIMURA_HALF", true, 1, 2)
	attack.attacker = 1
	attack.progress = 0.1
	_hold(interrupted, attack, 0.5)
	_expect(interrupted.cards[0].advantages == 2 and interrupted.cards[0].points == 0, "a submission during the count: one advantage per position reached (3.3.2)")
	var exit: IbjjfMatch = IbjjfMatch.new()
	exit.reset()
	exit.award_submission_exit(1)
	_expect(exit.cards[1].points == 2, "fleeing a locked hold out of bounds gives the attacker 2 (3.1.1)")


func _test_stabilization() -> void:
	var match_state: IbjjfMatch = IbjjfMatch.new()
	match_state.reset()
	_hold(match_state, _sample("GROUND_OPENGUARD", true, 0, 1), 2.0)
	_expect(match_state.cards[0].points == 0 and match_state.pending_points == 2, "takedown waits for the 3-second count")
	_hold(match_state, _sample("GROUND_OPENGUARD", true, 0, 1), 1.2)
	_expect(match_state.cards[0].points == 2 and "+2" in match_state.last_call, "held 3 s: +2 takedown for blue")
	_hold(match_state, _sample("GROUND_SIDECTRL", true, 0, 2), 3.2)
	_expect(match_state.cards[0].points == 5, "guard pass held 3 s: +3")
	_hold(match_state, _sample("GROUND_MOUNT", false, 1, 3), 3.2)
	_expect(match_state.cards[1].points == 4, "red reverses from under side control into mount: mount 4, no sweep")
	_hold(match_state, _sample("GROUND_OPENGUARD", true, 0, 4), 3.2)
	_hold(match_state, _sample("GROUND_OPENGUARD", false, 1, 5), 3.2)
	_expect(match_state.cards[1].points == 6, "bottom guard player comes on top: sweep 2")
	var mounted: IbjjfMatch = IbjjfMatch.new()
	mounted.reset("GROUND_OPENGUARD", true, 0)
	_hold(mounted, _sample("GROUND_MOUNT", false, 1, 1), 3.2)
	_expect(mounted.cards[1].points == 6, "sweep straight into the mount: 2 + 4, no guard pass (%d)" % mounted.cards[1].points)
	var swept: IbjjfMatch = IbjjfMatch.new()
	swept.reset("GROUND_OPENGUARDCLINCH", true, 0)
	_hold(swept, _sample("GROUND_SIDECTRL", false, 1, 1), 3.2)
	_expect(swept.cards[1].points == 2, "sweep straight into side control: the sweep only, no guard pass")
	# Operator 13/12/2026: the sweep is the inversion. A guard recovered under him inside the 3 s
	# does not take it away; only coming back on top does, and that is then worth 2.
	var reguarded: IbjjfMatch = IbjjfMatch.new()
	reguarded.reset("GROUND_OPENGUARDCLINCH", true, 0)
	_hold(reguarded, _sample("GROUND_SIDECTRL", false, 1, 1), 1.5)
	_hold(reguarded, _sample("GROUND_HALFGUARD", false, 0, 2), 1.0)
	_expect(reguarded.cards[1].points == 0 and reguarded.pending_points == 2 and reguarded.cards[1].advantages == 0, "blue recovers half guard under the sweeper: the sweep still counts down")
	_hold(reguarded, _sample("GROUND_HALFGUARD", false, 0, 2), 0.7)
	_expect(reguarded.cards[1].points == 2 and reguarded.cards[0].points == 0, "3 s on top in all: +2 sweep (%d)" % reguarded.cards[1].points)
	var reversed: IbjjfMatch = IbjjfMatch.new()
	reversed.reset("GROUND_OPENGUARDCLINCH", true, 0)
	_hold(reversed, _sample("GROUND_SIDECTRL", false, 1, 1), 1.5)
	_hold(reversed, _sample("GROUND_SIDECTRL", true, 0, 2), 3.2)
	_expect(reversed.cards[1].points == 0 and reversed.cards[0].points == 2, "blue comes back on top inside the 3 s: no sweep for red, 2 for blue (%d, %d)" % [reversed.cards[0].points, reversed.cards[1].points])
	var late: IbjjfMatch = IbjjfMatch.new()
	late.reset("GROUND_OPENGUARDCLINCH", true, 0)
	_hold(late, _sample("GROUND_SIDECTRL", false, 1, 1), 3.2)
	_hold(late, _sample("GROUND_SIDECTRL", true, 0, 2), 3.2)
	_expect(late.cards[1].points == 2 and late.cards[0].points == 0, "after the 3 s the sweep is scored and a reversal from under side control is worth nothing")


func _test_near_score_and_attack() -> void:
	var match_state: IbjjfMatch = IbjjfMatch.new()
	match_state.reset()
	_hold(match_state, _sample("GROUND_OPENGUARD", false, 1, 1), 1.0)
	_hold(match_state, _sample("NEUTRAL", true, 0, 2), 0.5)
	_expect(match_state.cards[1].advantages == 1 and match_state.cards[1].points == 0, "takedown lost before 3 s: advantage")
	var attack: IbjjfMatch.Sample = _sample("SUBMIT_ARMBAR_GUARD", true, 0, 3)
	attack.attacker = 0
	attack.progress = 0.1
	_hold(match_state, attack, 0.5)
	_expect(match_state.cards[0].advantages == 0, "a shallow attempt is no advantage")
	attack.progress = 0.35
	_hold(match_state, attack, 0.5)
	_expect(match_state.cards[0].advantages == 1 and match_state.cards[0].attacks == 1, "attempt past 20%: one advantage")
	_hold(match_state, attack, 1.0)
	_expect(match_state.cards[0].advantages == 1, "one advantage per attempt")


func _test_stalling() -> void:
	var match_state: IbjjfMatch = IbjjfMatch.new()
	match_state.reset()
	_hold(match_state, _sample("NEUTRAL", true, 0, 0), IbjjfScoring.STALL_SECONDS + 0.2)
	_expect(match_state.cards[0].penalties == 1 and match_state.cards[1].penalties == 1, "both stall standing: double penalty")
	_hold(match_state, _sample("NEUTRAL", true, 0, 1), 1.0)  # blue tries something
	_hold(match_state, _sample("NEUTRAL", true, 0, 1), IbjjfScoring.STALL_SECONDS)
	_expect(match_state.cards[1].penalties == 2 and match_state.cards[0].penalties == 1, "the passive fighter is penalized")
	_expect(match_state.cards[0].advantages == 1, "2nd penalty gave the opponent an advantage")
	for index: int in range(2):
		_hold(match_state, _sample("NEUTRAL", true, 0, 2 + index), IbjjfScoring.STALL_SECONDS + 0.1)
	_expect(match_state.disqualified == 1, "4th penalty disqualifies red")


func _test_ranking_points() -> void:
	_expect(IbjjfRanking.points(1, 7, 0) == 189, "Worlds gold this season: 189")
	_expect(IbjjfRanking.points(1, 4, 0) == 108, "Pan gold this season: 108")
	_expect(IbjjfRanking.points(2, 1, 0) == 9, "Open silver this season: 9")
	_expect(IbjjfRanking.points(1, 4, 1) == 72 and IbjjfRanking.points(1, 4, 3) == 0, "season weights x2, then expiry")


func _test_arena_bout() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = "ibjjf_grand_slam"
	arena.opponent_ai = false
	root.add_child(arena)
	await process_frame
	_expect(not arena.routes_for("NEUTRAL").has("sub_alt") and not arena.routes_for_red("NEUTRAL").has("sub_alt"), "no scissor entry for either fighter")
	for red: bool in [false, true]:
		ArenaActions.perform(arena, "sub_alt", GrapplingArena.STATE_TRANSITIONS["NEUTRAL"]["sub_alt"], red)
		_expect(not arena.is_transitioning and not arena.bout_finished and not arena.standing_entry.active(), "a stale forbidden command does not start or disqualify")
	_expect(arena.get_node_or_null("IbjjfPavilion") != null, "IBJJF hall installed")
	_expect(arena.get_node_or_null("BowlArena") == null and arena.scoreboard == null, "no bowl, no UFC graphic")
	_expect(arena.get_node_or_null("Corners") == null, "no corner teams on the IBJJF mat")
	var hall: Node = arena.get_node("IbjjfPavilion")
	_expect(hall.find_children("Assento*", "MeshInstance3D", true, false).size() == 32 + 40 + 4 + 6, "two bleachers (two rows in front, four at the side), officials and the six technical-area coaches")
	var vendors: VenueStaff = hall.find_child("TentVendors", true, false) as VenueStaff
	_expect(vendors != null and vendors.get_child_count() == IbjjfPavilionProps.TENT_XS.size(), "a seller stands in every vendor tent (operator 10/12/2026)")
	_expect(hall.find_child("VendorTables", true, false) != null and hall.find_child("TendaTetos", true, false) != null, "each tent is a Tripo canopy over a sales table")
	_expect(hall.find_children("AssentoFixoMesa*", "MeshInstance3D", true, false).size() == 4 and hall.find_children("AssentoFixoTecnico*", "MeshInstance3D", true, false).size() == 6, "4 officials; the six coaches sit in the technical area, not on the mats")
	_check_technical_area(hall)
	await _check_hall_details(arena, hall)
	_expect(is_equal_approx(OctagonBoundary.apothem_m, IbjjfAreaExit.HARD_LIMIT_M + CageContact.FACE_THICKNESS_M), "hard limit past the yellow band")
	_check_square_area()
	await _check_center_restart(arena)
	var named: GrapplingArena = GrapplingArena.new()
	named.ruleset = "ibjjf_grand_slam"
	named.event_title = "IBJJF EUROPEAN NO-GI"
	named.event_art = "res://assets/career/events/ibjjf_euros.png"
	_expect(named.event_rules().event_title == "IBJJF EUROPEAN NO-GI" and named.event_rules().event_art.ends_with("ibjjf_euros.png"), "a career event names the bout and brings its poster")
	_expect(arena.event_rules().event_title == BoutRules.named("ibjjf_grand_slam").event_title, "without a career event the ruleset's title stays")
	named.free()
	var board: IbjjfScoreboardHud = arena.ibjjf_scoreboard
	_expect(board != null and "PAN NO-GI" in board.banner_label.text and "MAT 08" in board.banner_label.text, "event banner with the mat")
	_expect(board.stream_label.text == "FLO | GRAPPLING" and board.find_children("*", "TextureRect", true, false).is_empty(), "the pill names the stream; no watermark in the corner (operator 24/12/2026)")
	_expect(arena.performance_bar == null, "no grade bar outside the career")
	board.configure("youtube", "IBJJF NO-GI OPEN", "MAT 01")
	_expect("YOUTUBE" in board.stream_label.text, "another stream, another pill")
	board.configure("flograppling", "IBJJF NO-GI OPEN", "MAT 01")
	var red_bar: Rect2 = Rect2(arena.stamina_hud.red_bar.position, arena.stamina_hud.red_bar.size)
	var blue_bar: Rect2 = Rect2(arena.stamina_hud.blue_bar.position, arena.stamina_hud.blue_bar.size)
	_expect(blue_bar.position.x < 960.0 and red_bar.position.x > 960.0, "blue stamina left, red right (IBJJF layout)")
	arena.bout.points.cards[0].points = 4
	arena.bout.points.cards[1].advantages = 2
	arena.ibjjf_scoreboard.refresh(arena.bout)
	_expect(board.points_labels[0].text == "4" and board.advantage_labels[1].text == "2", "board shows points and advantages")
	arena.bout.time_left = 0.01
	arena.bout.advance(DT)
	_expect(arena.bout.phase == BoutDirector.Phase.OVER and arena.bout.result["kind"] == "points", "time up: points decide")
	_expect("WINS BY POINTS" in arena.bout.result_text() and "4-0 PTS" in arena.bout.result_text(), "result line reads the points")
	arena.free()
	await process_frame
	var dq_arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	dq_arena.ruleset = "ibjjf_open"
	dq_arena.opponent_ai = false
	root.add_child(dq_arena)
	await process_frame
	for red: bool in [false, true]:
		_check_standing_escape(dq_arena, red, "SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE", "KG040_00", "CLINCH_OVERUNDER")
		_check_standing_escape(dq_arena, red, "SUBMIT_LINEAR_PIGGYBACKCHOKE", "KF030_00", "CLINCH_D_UNDER")
	dq_arena.bout.points.disqualified = 1
	dq_arena.bout.advance(DT)
	_expect(dq_arena.bout.result.get("kind", "") == "dq" and int(dq_arena.bout.result["winner"]) == 0, "red DQ: blue wins by disqualification")
	_expect(dq_arena.ibjjf_scoreboard.stream_label.text == "▶ YOUTUBE LIVE", "Opens show the YouTube pill")
	dq_arena.free()
	await process_frame


func _test_progressive_chain() -> void:
	## IBJJF: every position of a chain counts once the last one is held 3 s.
	var match_state: IbjjfMatch = IbjjfMatch.new()
	match_state.reset("CLINCH_BODYLOCK")
	_hold(match_state, _sample("GROUND_OPENGUARD", true, 0, 1), 1.0)
	_hold(match_state, _sample("GROUND_SIDECTRL", true, 0, 2), 1.0)
	_hold(match_state, _sample("GROUND_MOUNT", true, 0, 3), 1.0)
	_expect(match_state.pending_points == 9 and match_state.cards[0].advantages == 0, "takedown + pass + mount chain pending, no advantages")
	_expect(is_equal_approx(match_state.stabilizing_share(), 1.0 / 3.0) or match_state.stabilizing_share() > 0.3, "count restarted on the mount")
	_hold(match_state, _sample("GROUND_MOUNT", true, 0, 3), 2.2)
	_expect(match_state.cards[0].points == 9, "held 3 s on the mount: 2 + 3 + 4")
	_expect("TAKEDOWN + GUARD PASS + MOUNT" in match_state.last_call, "the call names the whole chain")
	var broken: IbjjfMatch = IbjjfMatch.new()
	broken.reset("CLINCH_BODYLOCK")
	_hold(broken, _sample("GROUND_SIDECTRL", true, 0, 1), 1.0)
	_hold(broken, _sample("GROUND_NORTHSOUTHNORMAL", true, 0, 2), 1.0)
	_expect(broken.pending_points == 2 and broken.pending_state == "GROUND_NORTHSOUTHNORMAL", "a non-scoring move by the top keeps the count")
	_hold(broken, _sample("GROUND_NORTHSOUTHNORMAL", true, 0, 2), 2.1)
	_expect(broken.cards[0].points == 2, "the count kept running through the move")
	var recovered: IbjjfMatch = IbjjfMatch.new()
	recovered.reset("GROUND_HALFGUARD")
	_hold(recovered, _sample("GROUND_SIDECTRL", true, 0, 1), 1.0)
	_hold(recovered, _sample("GROUND_OPENGUARD", true, 1, 2), 1.0)
	_expect(recovered.cards[0].advantages == 1 and recovered.pending_fighter < 0, "guard recovered by the bottom: the pass is an advantage")


func _check_hall_details(arena: GrapplingArena, hall: Node) -> void:
	## Operator 29/11/2026: logos on every mat, open barricades, UFC-BJJ-style light,
	## more people and simulated bouts.
	var zebra: MultiMeshInstance3D = hall.get_node_or_null("LogoZebraLogo") as MultiMeshInstance3D
	_expect(zebra != null and zebra.multimesh.instance_count == 20, "Zebra mark in two corners of all 10 mats")
	_expect(hall.get_node_or_null("LogoIbjjfLogo") == null, "no IBJJF print on the mats")
	_expect(hall.find_children("Numero*", "Label3D", true, false).size() == 10, "mat numbers")
	for label: Label3D in hall.find_children("Numero*", "Label3D", true, false):
		_expect(label.shaded and label.modulate.r < 0.8 and label.alpha_cut == Label3D.ALPHA_CUT_DISABLED, "mat number receives venue lighting without opaque prepass")
		_expect(label.position.y - IbjjfPavilion.MAT_TOP_Y < ContactShade.TOP_M * 0.75, "and lies inside the contact shade: it stayed lit under an athlete (operator 29/12/2026)")
	_expect(hall.get_node_or_null(IbjjfPavilionProps.YELLOW_BARRICADES) != null, "yellow barricades are the open steel frames")
	var key: SpotLight3D = hall.get_node_or_null("LuzPrincipal") as SpotLight3D
	_expect(key != null and key.shadow_enabled and hall.find_children("*", "DirectionalLight3D", true, false).is_empty(), "key spot with shadow over the main mat")
	var world: WorldEnvironment = hall.get_node("Ambiente") as WorldEnvironment
	_expect(world.environment.ambient_light_energy < 0.4 and world.environment.glow_enabled, "dim hall, glow on")
	_check_lights(hall)
	_check_signage(hall)
	_check_mat_panels(hall)
	var bouts: IbjjfBackgroundBouts = hall.get_node_or_null("LutasFundo") as IbjjfBackgroundBouts
	_expect(bouts != null and bouts.pairs.size() == 4, "four simulated bouts")
	var cheap: int = 0
	var meshes: Array[Node] = bouts.find_children("*", "MeshInstance3D", true, false)
	for mesh: Node in meshes:
		var surface: StandardMaterial3D = (mesh as MeshInstance3D).material_override as StandardMaterial3D
		cheap += 1 if surface != null and surface.shading_mode == BaseMaterial3D.SHADING_MODE_PER_VERTEX and not surface.normal_enabled else 0
	_expect(cheap > 20 and is_equal_approx((meshes[0] as MeshInstance3D).lod_bias, IbjjfBackgroundBouts.BACKGROUND_LOD_BIAS), "background fighters and referees drawn with cheap materials")
	var main_skin: StandardMaterial3D = null
	for mesh: Node in arena.fighter_a.find_children("*", "MeshInstance3D", true, false):
		if (mesh as MeshInstance3D).material_override is StandardMaterial3D:
			main_skin = (mesh as MeshInstance3D).material_override as StandardMaterial3D
	_expect(main_skin != null and main_skin.shading_mode == BaseMaterial3D.SHADING_MODE_PER_PIXEL, "the main fighters keep the full material")
	var pricey: StandardMaterial3D = StandardMaterial3D.new()
	pricey.normal_enabled = true
	pricey.rim_enabled = true
	pricey.albedo_color = Color.RED
	var copy: StandardMaterial3D = IbjjfBackgroundBouts.cheap_copy(pricey)
	_expect(copy != pricey and copy.albedo_color == Color.RED and not copy.rim_enabled and pricey.normal_enabled, "cheap_copy keeps the colour and leaves the source alone")
	var moved: bool = false
	for frame: int in range(900):
		bouts._process(1.0 / 30.0)
		for pair: IbjjfBackgroundBouts.Pair in bouts.pairs:
			moved = moved or pair.state != "NEUTRAL"
	_expect(moved, "the simulated bouts move on from standing")
	for pair: IbjjfBackgroundBouts.Pair in bouts.pairs:
		var offset: Vector2 = Vector2(pair.anchor.position.x, pair.anchor.position.z) - pair.center
		_expect(offset.length() <= IbjjfBackgroundBouts.MAT_RADIUS_M + 0.01, "simulated pair stays on its mat")
	await process_frame


func _test_count_runs_during_attempts() -> void:
	var match_state: IbjjfMatch = IbjjfMatch.new()
	match_state.reset("CLINCH_BODYLOCK")
	_hold(match_state, _sample("GROUND_SIDECTRL", true, 0, 1), 1.0)
	var attempt: IbjjfMatch.Sample = _sample("GROUND_SIDECTRL", true, 1, 2)
	attempt.transitioning = true  # the bottom fighter tries to escape
	_hold(match_state, attempt, 2.2)
	_expect(match_state.cards[0].points == 2, "the 3-s count runs through an escape attempt still in progress")


func _check_mat_panels(hall: Node) -> void:
	## Operator 29/11/2026: "tatames com malhas melhores" - real 1 x 2 m panels.
	var panels: Array[IbjjfMatPanels.MatPanel] = IbjjfMatPanels.layout()
	var area: int = 0
	var doubles: int = 0
	for panel: IbjjfMatPanels.MatPanel in panels:
		area += panel.length_m
		doubles += 1 if panel.length_m == 2 else 0
	_expect(area == IbjjfMatPanels.GRID_COLUMNS * IbjjfMatPanels.GRID_ROWS, "panels cover the whole grid once")
	_expect(doubles > panels.size() / 2, "most panels are 1 x 2 m")
	_expect(IbjjfMatPanels.cell_color(Vector2(0.0, 4.0)) == IbjjfMatPanels.YELLOW, "warning band is yellow")
	_expect(IbjjfMatPanels.cell_color(Vector2(0.0, 3.0)) == IbjjfMatPanels.BLUE and IbjjfMatPanels.cell_color(Vector2(5.0, 0.0)) == IbjjfMatPanels.BLUE, "combat area and margin are blue")
	_expect(IbjjfMatPanels.cell_color(Vector2(-20.0, -14.0)) == IbjjfMatPanels.YELLOW, "back-row mats have their band too")
	_expect(IbjjfMatPanels.mat_index(Vector2.ZERO) == 7 and IbjjfMatPanels.mat_index(Vector2(-20.0, -10.0)) == 0, "panels grouped per mat (MAT 08 at the origin)")
	var runs: Array[Vector2i] = IbjjfMatPanels.row_runs(PackedInt32Array([0, 0, 0, 1, 1, 0]), false)
	_expect(runs == [Vector2i(0, 2), Vector2i(2, 1), Vector2i(3, 2), Vector2i(5, 1)], "same-colour neighbours pair into 2 m panels")
	_expect(IbjjfMatPanels.row_runs(PackedInt32Array([0, 0, 0]), true)[0] == Vector2i(0, 1), "staggered rows open with a 1 m piece")
	var mesh: ArrayMesh = IbjjfMatPanels.panel_mesh(2.0)
	_expect(is_equal_approx(mesh.get_aabb().size.x, 2.0) and is_equal_approx(mesh.get_aabb().size.y, IbjjfMatPanels.BEVEL_M), "2 m panel with a chamfered edge")
	_expect(hall.find_children("ibjjf_mat_side_desk*", "Node3D", true, false).size() == 4, "imported desk at each judging station")
	var surface: StandardMaterial3D = mesh.surface_get_material(0) as StandardMaterial3D
	_expect(surface.roughness_texture != null and mesh.surface_get_array_len(0) == 54, "embossed finish and rounded panel shoulder")
	_expect(surface.normal_enabled and surface.albedo_texture == IbjjfTatamiSurface.albedo() and surface.vertex_color_use_as_albedo, "tatami finish with relief, colour per panel")
	_expect(IbjjfTatamiSurface.rib_height(10, 0) > IbjjfTatamiSurface.rib_height(10, IbjjfTatamiSurface.RIB_PX / 2), "ribs: crest and groove")
	_expect(hall.find_children("Tatame??_?m", "MultiMeshInstance3D", true, false).size() == 20, "one batch per mat and panel length")
	var main_mat: MultiMeshInstance3D = hall.get_node("Tatame08_2m") as MultiMeshInstance3D
	_expect(main_mat.multimesh.use_colors and main_mat.multimesh.instance_count > 30, "main mat panels carry their colour")
	_expect(IbjjfPavilion.floor_strips().size() == 4 and hall.get_node_or_null("Piso0") != null, "concrete floor in four strips around the mats")


func _check_lights(hall: Node) -> void:
	## Operator 29/11/2026: "quero mais detalhismo e luzes".
	_expect(IbjjfLighting.pool_centers().size() == 9 and hall.find_children("LuzPoca_*", "SpotLight3D", true, false).size() == 9, "a pool of light over each of the other nine mats")
	var rim: SpotLight3D = hall.get_node_or_null("LuzContra") as SpotLight3D
	_expect(rim != null and not rim.shadow_enabled and rim.position.z < 0.0, "rim light from the back of the hall")
	_expect(hall.find_children("LuzParede*", "SpotLight3D", true, false).size() == IbjjfLighting.WASHERS.size(), "wall washers")
	var shadows: int = 0
	for light: Node in hall.find_children("*", "Light3D", true, false):
		shadows += 1 if (light as Light3D).shadow_enabled else 0
	_expect(shadows == 1, "only the key casts shadows")
	var pool: SpotLight3D = hall.get_node("LuzPoca_10_0") as SpotLight3D
	_expect((pool.transform.basis * Vector3.FORWARD).y < -0.99, "pools point straight down at their mat")


func _test_stalling_exceptions() -> void:
	## Rulebook: no stalling call in the mount or on the back; the bottom of
	## side control is defending. The count shows before the referee's "Lute!" penalty.
	_expect(not IbjjfScoring.can_stall("GROUND_MOUNT", true) and not IbjjfScoring.can_stall("GROUND_BACKMOUNTNORMAL", false), "mount and back: no stalling")
	_expect(not IbjjfScoring.can_stall("GROUND_BACKMOUNTFACEUPBODYTRIANGLE", true), "body triangle on the back: no stalling either")
	_expect(IbjjfScoring.can_stall("GROUND_SIDECTRL", true) and not IbjjfScoring.can_stall("GROUND_SIDECTRL", false), "side control: only the top must progress")
	_expect(IbjjfScoring.can_stall("GROUND_OPENGUARD", false) and IbjjfScoring.can_stall("NEUTRAL", true), "guard and standing: both can stall")
	var mounted: IbjjfMatch = IbjjfMatch.new()
	mounted.reset("GROUND_MOUNT")
	_hold(mounted, _sample("GROUND_MOUNT", true, 0, 0), IbjjfScoring.STALL_SECONDS * 2.0)
	_expect(mounted.cards[0].penalties == 0 and mounted.cards[1].penalties == 0, "holding the mount is never stalling")
	var pinned: IbjjfMatch = IbjjfMatch.new()
	pinned.reset("GROUND_SIDECTRL")
	_hold(pinned, _sample("GROUND_SIDECTRL", true, 0, 0), IbjjfScoring.STALL_WARNING_SECONDS + 0.2)
	_expect(pinned.stall_warned and "STALLING COUNT" in pinned.last_call and pinned.last_call_fighter == 0, "the stalling count is shown on the top fighter first")
	_expect(pinned.cards[0].penalties == 0, "the warning is not a penalty")
	_hold(pinned, _sample("GROUND_SIDECTRL", true, 0, 0), IbjjfScoring.STALL_SECONDS - IbjjfScoring.STALL_WARNING_SECONDS)
	_expect(pinned.cards[0].penalties == 1 and pinned.cards[1].penalties == 0, "side control: the top is penalized, the bottom is not")
	_expect(not pinned.stall_warned, "a new window starts after the penalty")


func _test_area_exit_rule() -> void:
	_expect(is_equal_approx(IbjjfAreaExit.reach(Vector2(-4.7, 2.0)), 4.7), "square distance from the mat centre")
	var middle: Vector2 = IbjjfAreaExit.pair_center(PackedVector3Array([Vector3(4.0, 1.0, 0.0), Vector3(5.0, 0.2, 2.0)]))
	_expect(middle.is_equal_approx(Vector2(4.5, 1.0)), "pair centre on the floor plane")
	_expect(IbjjfAreaExit.restart_for("GROUND_MOUNT", false, Vector2(4.4, 0.0)) == IbjjfAreaExit.Restart.NONE, "on the yellow band is still in")
	_expect(IbjjfAreaExit.restart_for("GROUND_MOUNT", false, Vector2(4.6, 0.0)) == IbjjfAreaExit.Restart.KEEP_POSITION, "out on the ground: same position in the centre")
	_expect(IbjjfAreaExit.restart_for("NEUTRAL", false, Vector2(0.0, -4.6)) == IbjjfAreaExit.Restart.STANDING, "out standing: restart standing")
	_expect(IbjjfAreaExit.restart_for("CLINCH_BODYLOCK", false, Vector2(4.6, 4.6)) == IbjjfAreaExit.Restart.STANDING, "out in the clinch: restart standing")
	_expect(IbjjfAreaExit.restart_for("SUBMIT_ARMBAR_GUARD", false, Vector2(4.4, 0.0)) == IbjjfAreaExit.Restart.NONE, "a locked submission on the safety band goes on")
	_expect(IbjjfAreaExit.restart_for("SUBMIT_ARMBAR_GUARD", false, Vector2(5.0, 0.0)) == IbjjfAreaExit.Restart.SUBMISSION_EXIT, "escaping a hold past the band: standing restart and 2 points (1.3.7)")
	_expect(IbjjfAreaExit.restart_for("GROUND_MOUNT", false, Vector2(4.6, 0.0), 1.0) == IbjjfAreaExit.Restart.STANDING, "ground fighting not yet stabilized restarts standing (1.3.7)")
	_expect(IbjjfAreaExit.restart_for("GROUND_MOUNT", true, Vector2(5.0, 0.0)) == IbjjfAreaExit.Restart.NONE, "the referee waits for the move to end")


func _check_square_area() -> void:
	## IBJJF mat: square limit (the octagon's diagonal faces are out of reach).
	var corner: Vector3 = OctagonBoundary.clamp_inside(Vector3(5.0, 0.0, 5.0), 0.3)
	_expect(is_equal_approx(corner.x, 5.0) and is_equal_approx(corner.z, 5.0), "the corner of the mat is reachable")
	var past: Vector3 = OctagonBoundary.clamp_inside(Vector3(9.0, 0.0, 0.0), 0.0)
	_expect(is_equal_approx(past.x, OctagonBoundary.apothem_m), "straight faces still stop the bodies")
	_expect(OctagonBoundary.face_limit(Vector2(0.7, 0.7)) > OctagonBoundary.face_limit(Vector2(1.0, 0.0)), "diagonal faces pushed out")


func _check_center_restart(arena: GrapplingArena) -> void:
	## Out of bounds: the referee restarts in the centre (operator spec 2.5).
	arena.grapple_anchor.global_position += Vector3(4.9, 0.0, 0.0)
	ArenaBoutFlow.check_area_exit(arena)
	var center: Vector2 = IbjjfAreaExit.pair_center(arena._pair_landmarks())
	_expect(arena.area_restarts == 1 and center.length() < 0.05, "standing pair out of the area restarts in the centre")
	_expect(arena.state_machine.current_state == "NEUTRAL" and arena.round_cut != null, "restart standing, behind a cut")
	arena._enter_idle_state("GROUND_MOUNT")
	arena.state_seconds = 4.0  # held: a stabilized position
	arena.grapple_anchor.global_position += Vector3(0.0, 0.0, -5.0)
	ArenaBoutFlow.check_area_exit(arena)
	center = IbjjfAreaExit.pair_center(arena._pair_landmarks())
	_expect(arena.area_restarts == 2 and arena.state_machine.current_state == "GROUND_MOUNT" and center.length() < 0.05, "stabilized ground pair keeps the position in the centre")
	arena._enter_idle_state("NEUTRAL")
	await process_frame


func _check_signage(hall: Node) -> void:
	## Operator 29/11/2026: no FloGrappling banners in the hall (broadcaster,
	## not sponsor); brands on the side walls; LED wall, boards, podium, exits.
	var flo: int = 0
	for mesh: Node in hall.find_children("Marca", "MeshInstance3D", true, false):
		var surface: StandardMaterial3D = (mesh as MeshInstance3D).mesh.surface_get_material(0) as StandardMaterial3D
		flo += 1 if surface.albedo_texture == IbjjfMatPrint.color_mark("res://assets/career/media/flograppling.png") else 0
	_expect(flo == 0, "no FloGrappling mark anywhere in the hall")
	var brands: Array = IbjjfHallSignage.brand_spots()
	_expect(brands.size() == IbjjfHallSignage.SIDE_BRANDS.size() and hall.find_children("FaixaMarca*", "Node3D", false, false).size() == brands.size(), "a brand banner per listed brand on the side walls")
	_expect(str(brands[0][2]).ends_with("push_press_bjj.png") and str(brands[1][2]).ends_with("kingz.png"), "Push Press BJJ and Kingz lead the left wall")
	for spot: Array in brands:
		_expect(ResourceLoader.exists(str(spot[2])), "brand logo exists: " + str(spot[2]).get_file())
		_expect(absf((spot[0] as Vector3).x) > 29.0, "brand banner hangs on a side wall")
	_expect(hall.find_children("Cartaz*", "Node3D", false, false).size() == IbjjfHallSignage.poster_spots().size(), "event posters (operator's IBJJF banner) on the back and front walls")
	_expect(BoutRules.named("ibjjf_open").event_art.ends_with("ibjjf_open.png") and ResourceLoader.exists(BoutRules.named("ibjjf_grand_slam").event_art), "IBJJF rulesets carry their event artwork")
	_expect(BoutRules.named("ufc_bjj").event_art.is_empty(), "no IBJJF poster for UFC BJJ")
	var bare: Node3D = Node3D.new()
	IbjjfHallSignage._build_posters(bare, "")
	_expect(bare.get_child_count() == 0, "no poster hung without artwork")
	bare.free()
	_expect(IbjjfHallSignage.banner_spots().size() == 4, "federation, title and Zebra banners on the back and front walls")
	_expect(hall.get_node_or_null("TelaLed") != null and hall.get_node_or_null("AwardsPodium") != null, "LED wall and podium")
	var boards: PackedFloat32Array = IbjjfHallSignage.board_centers()
	_expect(hall.find_children("Placa*", "Node3D", false, false).size() == boards.size() and boards.size() > 12, "advertising boards behind the mats")
	for x: float in boards:
		_expect(x + IbjjfHallSignage.BOARD_SIZE.x * 0.5 < IbjjfHallSignage.BOARD_GAP_X.x or x - IbjjfHallSignage.BOARD_SIZE.x * 0.5 > IbjjfHallSignage.BOARD_GAP_X.y, "warm-up gate stays open")
		_expect(absf(x - 6.1) > IbjjfHallSignage.BOARD_SIZE.x * 0.5 + 1.2, "the way to the vendor tents stays open (operator 10/12/2026)")
	_expect(IbjjfHallSignage.fit(2.0, Vector2(4.0, 1.0)).is_equal_approx(Vector2(2.0, 1.0)), "logos keep their aspect inside the banner")
	_expect(IbjjfHallSignage.sign_font() != BroadcastStyle.font(true), "signs use their own mipmapped font")
	_expect(hall.get_node_or_null("Tercas") != null and hall.get_node_or_null("PocaLentes") != null and hall.get_node_or_null("PilhaTatames") != null, "ceiling, fixtures and clutter dressing")
	_expect(IbjjfHallDressing.joint_lines().size() >= 8 and IbjjfHallDressing.bag_spots().size() == IbjjfHallDressing.BAG_COUNT, "floor joints and gear bags")
	var size: Vector2 = IbjjfMatDetails.print_size(1.0)
	var left: Vector2 = IbjjfMatDetails.print_offset(-1.0, size)
	var right: Vector2 = IbjjfMatDetails.print_offset(1.0, size)
	_expect(left.x < -2.5 and right.x > 2.5 and left.y > 2.5 and is_equal_approx(left.y, right.y), "Zebra prints in the two front corners")
	_expect(absf(right.x) + size.x * 0.5 < IbjjfPavilion.COMBAT_HALF_M and size.y <= IbjjfMatDetails.LOGO_BOX_M.y + 0.001, "prints small and inside the combat area")


func _check_technical_area(hall: Node) -> void:
	## Coaches and press stand in a corridor behind the yellow barricade (operator
	## 11/12/2026), the public bleacher beyond its steel barrier.
	var area: Rect2 = IbjjfTechnicalArea.area()
	_expect(area.position.y > IbjjfPavilionProps.FRONT_BARRICADE_Z and area.end.y < IbjjfTechnicalArea.BARRIER_Z, "the corridor lies between the yellow barricade and its steel barrier")
	for seat: Node in hall.find_children("AssentoFixoTecnico*", "MeshInstance3D", true, false):
		var at: Vector3 = (seat as Node3D).global_position
		_expect(area.has_point(Vector2(at.x, at.z)), "%s is in the technical area (%s)" % [seat.name, at])
		_expect(seat.get_meta("face") == Vector2(at.x, 0.0), "%s faces the mat" % seat.name)
	for seat: Node in hall.find_children("Assento?_*", "MeshInstance3D", true, false):
		_expect((seat as Node3D).global_position.z > IbjjfTechnicalArea.BARRIER_Z + 0.3, "%s stays behind the steel barrier" % seat.name)
	var staff: VenueStaff = hall.find_child("PessoalTecnico", true, false) as VenueStaff
	_expect(staff != null and staff.posts.size() == IbjjfTechnicalArea.POSTS.size() + 1, "black belts, photographers and the camera operator stand there")
	for post: VenueStaff.Post in staff.posts:
		_expect(area.has_point(Vector2(post.at.x, post.at.z)), "%s stands in the corridor" % post.person)
	_expect(hall.find_child("GradesTecnica", true, false) != null, "the corridor is closed by a Tripo steel barrier")
	var cameras: int = 0
	for post: VenueStaff.Post in staff.posts:
		cameras += 1 if post.prop == "dslr" else 0
	_expect(cameras >= 2, "photographers carry a camera (%d)" % cameras)


func _leads_to(routes: Dictionary, state: String) -> bool:
	for entry: Dictionary in routes.values():
		if str(entry.get("next", "")) == state:
			return true
	return false


func _check_standing_escape(arena: GrapplingArena, red: bool, hold: String, clip: String, next: String) -> void:
	## The defender wins the chase of a standing hold and nobody is slammed.
	arena.blue_track = "B" if red else "A"
	arena._enter_idle_state(hold)
	arena.submission_by_red = red
	ArenaActions.defender_escapes(arena)
	_expect(arena.is_transitioning and arena.active_clip == clip, "%s ends without a slam (%s)" % [hold, arena.active_clip])
	var duration := arena.fighter_a.anim_player.current_animation_length
	arena.fighter_b.advance_pose(duration + 0.01)
	arena.fighter_a.advance_pose(duration + 0.01)
	_expect(not arena.is_transitioning and arena.state_machine.current_state == next and not arena.bout_finished, "both fighters stay standing after " + clip)


func _test_prohibited_moves() -> void:
	var choke := "SUBMIT_LINEAR_PIGGYBACKCHOKE"
	var fall := OriginalRoutes.counter(choke, "B", BoutRules.ADCC_OPEN)
	_expect(fall.get("clip") == "KF031_00", "ADCC keeps its standing choke counter")
	var hold := "SUBMIT_LINEAR_HUGGINGGUILLOTINECHOKE"
	var slam := OriginalRoutes.counter(hold, "B", BoutRules.ADCC_OPEN)
	_expect(slam.get("clip") == "KG031_00", "ADCC keeps its standing guillotine counter")
	for event: String in ["ibjjf_open", "ibjjf_grand_slam"]:
		var standing := GrapplingArena._routes_for_track("NEUTRAL", "A", event)
		var sim := BoutSim.new()
		sim.setup(GrapplingAttributes.new(), "wrestler", GrapplingAttributes.new(), "guard_player", 42, event)
		_expect(OriginalRoutes.counter(hold, "B", event).is_empty(), event + " removes the standing guillotine slam")
		_expect(IbjjfScoring.prohibited(event, {"clip": "mirror/KG031_00"}), "no mirrored guillotine slam")
		_expect(_leads_to(GrapplingArena._routes_for_track("CLINCH_MUE", "A", event), hold), "standing guillotine entry remains legal")
		_expect(OriginalRoutes.counter(choke, "B", event).get("clip") == "KF030_00", event + " escapes the standing choke on the feet")
		_expect(IbjjfScoring.prohibited(event, {"clip": "mirror/KF031_00"}), "no mirrored fall on the choke")
		_expect(_leads_to(GrapplingArena._routes_for_track("CLINCH_BACK", "A", event), choke), "standing choke entry remains legal")
		var release: Dictionary = GrapplingArena._routes_for_track(hold, "A", event).get("escape", {})
		_expect(release.get("clip") == "KG040_00" and release.get("next") == "CLINCH_OVERUNDER", "standing release remains available")
		for fighter: int in range(2):
			_expect(not sim.trigger(fighter, OriginalRoutes.COUNTER_SLOT, slam), "simulation also rejects the guillotine slam")
			_expect(not sim.trigger(fighter, OriginalRoutes.COUNTER_SLOT, fall), "simulation also rejects the choke slam")
			_expect(not sim._routes(fighter).has("sub_alt") and not sim.trigger(fighter, "counter", {"clip": "LF032_00"}), "sim rejects scissors and counter slams")
		_expect(not standing.has("sub_alt") and standing.has("takedown"), event + " removes scissors only")
		for state: String in ["CLINCH_BACK", "CLINCH_OVERUNDER", "GROUND_SPRAWLNORMAL"]:
			for track: String in ["A", "B"]:
				var routes := GrapplingArena._routes_for_track(state, track, event)
				for entry: Dictionary in routes.values():
					_expect(entry.clip not in ["13100_00", "13101_00", "HR223_00", "12101_00"], "no high dump " + entry.clip)
		for state: String in ["SUBMIT_ARMBAR_GUARD", "SUBMIT_TRIANGLE_GUARD", "SUBMIT_LINEAR_GUILLOTINECHOKE"]:
			var counter := OriginalRoutes.counter(state, "B", event)
			_expect(str(counter.get("clip", "")).ends_with("031_00"), "legal escape from " + state)
		_expect(IbjjfScoring.prohibited(event, {"clip": "mirror/LH032_00"}), "mirrored slam")
		# Operator 24/12/2026: the scissor jump from the clinch was still there.
		for state: String in ["CLINCH_OVERUNDER", "CLINCH_BACK", "CLINCH_BODYLOCK", "CLINCH_D_UNDER", "CLINCH_L_SCT", "CLINCH_MUE"]:
			for track: String in ["A", "B"]:
				for entry: Dictionary in GrapplingArena._routes_for_track(state, track, event).values():
					_expect(str(entry.get("next", "")) != "SUBMIT_INSIDE_HEELHOOK" and "CE8" not in str(entry.get("clip", "")), "no scissor jump from %s %s" % [state, track])
	_expect(_leads_to(GrapplingArena._routes_for_track("CLINCH_OVERUNDER", "A", "adcc"), "SUBMIT_INSIDE_HEELHOOK"), "the ADCC keeps the jump from the clinch")
	_expect(GrapplingArena._routes_for_track("NEUTRAL", "A", "adcc").has("sub_alt"), "other events retain the entry")
