extends SceneTree
## Post-bout ceremony (BoutCeremony), corners (CornerTeam),
## referee outfit, sparse crowd and the broadcast scoreboard.
## See AGENTS.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_celebration_choice()
	_test_post_bout_handshake()
	_test_winner_arm_raise()
	_test_announcement_clips()
	_test_aside_spot()
	_test_cinematic_lens()
	await _test_presence()
	await _test_submission_ceremony()
	await _test_decision_and_draw()
	await _test_title_belt()
	Engine.time_scale = 1.0
	print("Godot ceremony tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _make_arena() -> GrapplingArena:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.opponent_ai = false
	root.add_child(arena)
	return arena


func _wait(frames: int) -> void:
	for _i: int in range(frames):
		await physics_frame


func _test_celebration_choice() -> void:
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 1
	var pool: PackedStringArray = PostBoutClips.SUBMISSION_CELEBRATIONS
	_expect(pool.size() == 6 and pool[0] == "JB051_00_A", "finish pool = actions 908-913")
	_expect(
		(
			PostBoutClips.DECISION_CELEBRATIONS.size() == 5
			and not "JB152_00_A" in PostBoutClips.DECISION_CELEBRATIONS
		),
		"decision pool = actions 914, 915, 917-919 (JB152 never picked)"
	)
	# Facing the wall from 3 m: backward-walking celebrations stay, forward ones too.
	var near_wall: Transform3D = Transform3D(Basis(Vector3.UP, PI), Vector3(0.0, 0.0, 3.2))
	for _i: int in range(20):
		var clip: String = PostBoutClips.choose_clear(near_wall, Vector2.ZERO, pool, pool[0], rng)
		var travel: Vector2 = PostBoutClips.CLIP_TRAVEL[clip]
		var end: Vector3 = near_wall * Vector3(travel.x, 0.0, travel.y)
		_expect(
			(
				BowlGeometry.apothem_distance(Vector2(end.x, end.z))
				<= BowlGeometry.CENTER_APOTHEM_M - PostBoutClips.WALL_MARGIN_M
			),
			"celebration %s keeps the winner inside" % clip
		)
	# Back to the wall: the long walks (JB054-056) would leave the centre.
	var back_to_wall: Transform3D = Transform3D(Basis.IDENTITY, Vector3(0.0, 0.0, -3.0))
	var picked: Dictionary = {}
	for _i: int in range(40):
		picked[PostBoutClips.choose_clear(back_to_wall, Vector2(5.0, 5.0), pool, pool[0], rng)] = true
	_expect(not picked.has("JB056_00_A"), "3 m backward walk refused near the wall")
	var cornered: String = PostBoutClips.choose_clear(
		back_to_wall, Vector2(5.0, 5.0), PostBoutClips.WALK_AWAY_CLIPS, PostBoutClips.WAIT_CLIPS[0], rng
	)
	_expect(cornered == "JB050_00_A", "no room to walk away: wait in place (%s)" % cornered)
	_expect(
		PostBoutSpots.clear_spot(Vector2(0.3, 0.0), Vector2.ZERO).is_equal_approx(
			Vector2(PostBoutSpots.STAND_CLEAR_M, 0.0)
		),
		"the winner gets up clear of the fighter on the ground"
	)
	_expect(
		PostBoutSpots.clear_spot(Vector2(2.0, 0.0), Vector2.ZERO).is_equal_approx(Vector2(2.0, 0.0)),
		"already clear: he gets up where he is"
	)


func _test_aside_spot() -> void:
	var a: Vector2 = Vector2(-1.0, 0.0)
	var b: Vector2 = Vector2(1.0, 0.0)
	var near: Vector2 = PostBoutSpots.aside_spot(a, b, Vector2(0.3, 2.0))
	_expect(
		near.is_equal_approx(Vector2(0.0, PostBoutSpots.REFEREE_ASIDE_M)),
		"referee waits beside the fighters' line (%s)" % near
	)
	var other: Vector2 = PostBoutSpots.aside_spot(a, b, Vector2(0.0, -0.5))
	_expect(other.y < 0.0, "on the side he already is: never across the line")
	_expect(
		PostBoutSpots.aside_spot(a, a, Vector2(0.0, 1.0)).is_finite(),
		"fighters on the same point still give a spot"
	)


func _test_cinematic_lens() -> void:
	var camera: Camera3D = Camera3D.new()
	var lens: CameraAttributesPractical = CinematicLens.apply(camera, 4.4)
	_expect(lens.dof_blur_far_enabled, "the lens blurs the far background")
	_expect(
		(camera.attributes == lens) == CinematicLens.ENABLED and not CinematicLens.ENABLED,
		"lens kept off the cameras: it cost 10 ms and halved the 3D resolution (29/11/2026)"
	)
	_expect(
		is_equal_approx(lens.dof_blur_far_distance, 4.4 + CinematicLens.FAR_START_BEYOND_FOCUS_M),
		"the subjects at the focus distance stay sharp"
	)
	_expect(not lens.dof_blur_near_enabled, "nothing in front is blurred")
	camera.free()


func _test_presence() -> void:
	var arena: GrapplingArena = _make_arena()
	await _wait(2)
	var referee: Referee = arena.get_node("Referee") as Referee
	var roster_mesh: bool = false
	for node: Node in referee.rig.find_children("*", "MeshInstance3D", true, false):
		var mesh_name: String = (node as MeshInstance3D).mesh.resource_name
		roster_mesh = roster_mesh or mesh_name.begins_with("fighter_001")
	_expect(
		HumanAssembler.look_of(referee.rig) != null and HumanAssembler.look_of(referee.rig).outfit == "official" and not roster_mesh,
		"the referee is a base human in the official's clothes"
	)
	var corners: CornerTeam = arena.get_node("Corners") as CornerTeam
	_expect(
		corners.red_members.size() == 3 and corners.blue_members.size() == 3, "three cornermen per fighter"
	)
	for member: CornerTeam.Member in corners.red_members + corners.blue_members:
		var spot: Vector2 = Vector2(member.rig.global_position.x, member.rig.global_position.z)
		_expect(
			absf(BowlGeometry.apothem_distance(spot) - CornerTeam.RIM_APOTHEM_M) < 0.05,
			"cornerman on the bowl rim"
		)
	var blue: Vector3 = arena.fighter_a.get_bip_world_position()
	var blue_coach: Vector3 = corners.blue_members[0].rig.global_position
	var red_coach: Vector3 = corners.red_members[0].rig.global_position
	_expect(blue.distance_to(blue_coach) < blue.distance_to(red_coach), "blue corner behind blue")
	var crowd: Crowd = arena.get_node("Crowd") as Crowd
	var seats: Array[Node3D] = Crowd.seats(arena)
	_expect(
		crowd.fans.size() >= seats.size() * 0.5 and crowd.fans.size() < seats.size() and seats.size() <= 120,
		"occupied UFC BJJ seats (%d of %d seats)" % [crowd.fans.size(), seats.size()]
	)
	_expect(Crowd.BED_DB <= -30.0, "crowd bed kept low")
	var hud: ScoreboardHud = arena.scoreboard
	ArenaHud.refresh(arena)
	_expect(hud.red_name.text == arena.red_name.to_upper(), "red corner name on the left panel")
	_expect(hud.blue_name.text == arena.blue_name.to_upper(), "blue corner name on the right panel")
	_expect(hud.red_flag.texture != null and hud.blue_flag.texture != null, "country flags")
	_expect(hud.tag.text == LocalText.division(arena.weight_class), "weight class tag under the clock")
	_expect(hud.round_label.text == "R1" and ":" in hud.headline.text, "clock and round box")
	var prior_locale: String = TranslationServer.get_locale()
	TranslationServer.set_locale("pt_BR")
	arena.bout.phase = BoutDirector.Phase.REST
	arena.bout.time_left = 60.0
	hud.refresh(arena.bout)
	_expect(hud.headline.text == "1:00" and hud.phase_label.text == "Intervalo", "localized interval and clock have independent labels")
	var word_end: float = hud.phase_label.position.y + maxf(hud.phase_label.size.y, hud.phase_label.get_minimum_size().y)
	_expect(word_end <= ScoreboardHud.HEIGHT, "the word under the clock stays inside the plate (%.0f px)" % word_end)
	_expect(not hud.headline.get_global_rect().intersects(hud.round_label.get_global_rect()), "round box leaves the full interval clock readable")
	TranslationServer.set_locale(prior_locale)
	_expect(
		ScoreboardHud.name_panel_rect(true).position.x < ScoreboardHud.name_panel_rect(false).position.x,
		"red left, blue right"
	)
	arena.queue_free()
	await _wait(2)


func _test_submission_ceremony() -> void:
	var arena: GrapplingArena = _make_arena()
	await _wait(120)
	Engine.time_scale = 4.0
	var ceremony: BoutCeremony = arena.ceremony
	var referee: Referee = arena.get_node("Referee") as Referee
	arena._enter_idle_state("GROUND_MOUNT")
	await _wait(20)
	arena._enter_idle_state("SUBMIT_ARMBAR_MOUNT")
	arena.submission_by_red = false
	await _wait(30)
	ArenaBoutFlow.finish_submission(arena)
	var phases: Array[int] = []
	var hud_hidden_after_tap: bool = false
	var minimum_gap := INF
	var saw_rise := false
	var loser_top_during_recovery: float = 0.0
	var winner_top_during_recovery: float = 0.0
	for _i: int in range(60 * 30):
		await physics_frame
		var now: int = ceremony.phase
		if now != BoutCeremony.Phase.IDLE and (phases.is_empty() or phases[-1] != now):
			phases.append(now)
		if ceremony.phase == BoutCeremony.Phase.SEPARATE and not arena.submission_hud.visible:
			hud_hidden_after_tap = true
			minimum_gap = minf(minimum_gap, arena._fighter_distance_m())
			saw_rise = saw_rise or arena.fighter_b.current_clip() in ["MX_PUSH_UP_END", "MX_SITUP_END"]
		if ceremony.phase == BoutCeremony.Phase.SEPARATE and ceremony.elapsed > 1.0:
			loser_top_during_recovery = maxf(
				loser_top_during_recovery, arena.fighter_b.get_head_world_position().y
			)
			winner_top_during_recovery = maxf(
				winner_top_during_recovery, arena.fighter_a.get_head_world_position().y
			)
		if ceremony.phase == BoutCeremony.Phase.DONE:
			break
	var expected: Array[int] = [
		BoutCeremony.Phase.STOPPAGE,
		BoutCeremony.Phase.SEPARATE,
		BoutCeremony.Phase.DONE,
	]
	var id := ceremony.highlight.save()
	var bout := {"won": true, "method": "submission", "highlight": id}
	var saved := SubmissionHighlight.read(bout)
	_expect(saved != null and saved.frames.size() == ceremony.highlight.frames.size(), "submission replay survives compressed storage")
	_expect(not SubmissionHighlight.available({"won": true, "method": "points", "highlight": id}), "no replay on points")
	var loss := {"won": false, "method": "submission", "highlight": id}
	_expect(not SubmissionHighlight.eligible(false, "submission"), "no automatic replay or save on defeat")
	_expect(SubmissionHighlight.read(loss) == null and CareerRecordModal.bout_cells(loss)[-1].is_empty(), "old losses hide even an existing replay")
	if saved != null:
		_expect(saved.venue == ceremony.highlight.venue and saved.event_rules().id == arena.ruleset, "venue survives highlight storage")
		SubmissionReplay.play(ceremony, saved)
		var replay := ceremony.get_child(-1) as SubmissionReplay
		_expect(replay.camera.get_world_3d() == arena.get_world_3d() and not arena.grapple_anchor.visible, "instant replay uses the live venue without duplicate fighters")
		_expect(paused and replay != null and replay.rigs.size() == 2, "replay isolates both fighters")
		replay._process(0.025)
		_expect(replay.cursor > 0 and replay.camera.fov > 0, "replay advances")
		replay.free()
		_expect(not paused and arena.grapple_anchor.visible, "closing the replay resumes the ceremony")
		var old := FileAccess.open_compressed(SubmissionHighlight.DIRECTORY + id, FileAccess.WRITE, FileAccess.COMPRESSION_ZSTD)
		old.store_var([saved.fighters, saved.frames])
		old.close()
		bout["org"] = "ADCC"
		bout["event"] = "ADCC OPEN"
		var legacy := SubmissionHighlight.read(bout)
		_expect(legacy.event_rules().venue == BoutRules.VENUE_ADCC_MAT, "old replays use the career organization")
		legacy.venue["mat"] = "MAT 01"
		var limit := OctagonBoundary.apothem_m
		SubmissionReplay.play(root, legacy)
		var history := root.get_child(-1) as SubmissionReplay
		var view := history.camera.get_viewport()
		var venue := view.get_child(0).get_child(0) as AdccArenaVenue
		var center := EventVenue.mat_center(legacy.event_rules())
		_expect(view.find_world_3d() != arena.get_world_3d() and venue != null and venue.position == Vector3(-center.x, 0, -center.y), "history reconstructs the selected ADCC mat in a separate world")
		_expect(OctagonBoundary.apothem_m == limit, "history preserves the live mat limits")
		history.free()
	if not id.is_empty():
		DirAccess.remove_absolute(SubmissionHighlight.DIRECTORY + id)
	_expect(phases == expected, "stoppage -> separate -> done (%s)" % str(phases))
	_expect(hud_hidden_after_tap, "submission graphic cleared once they separate")
	_expect(saw_rise and minimum_gap > 2.0, "separate get-ups after the tap (%.2f m)" % minimum_gap)
	_expect(
		loser_top_during_recovery > 1.4,
		"the loser is standing after recovery (head %.2f m)" % loser_top_during_recovery
	)
	_expect(is_equal_approx(BoutCeremony.stop_seconds(2.6), 2.6), "the tap plays to its end before the cut")
	_expect(
		is_equal_approx(BoutCeremony.stop_seconds(9.0), BoutCeremony.STOP_SECONDS_MAX),
		"a long tap clip is capped"
	)
	_expect(
		is_equal_approx(BoutCeremony.stop_seconds(0.2), BoutCeremony.STOP_SECONDS_MIN),
		"a short one still gives the referee time"
	)
	_expect(
		PostBoutSpots.loser_spot(Vector2(1.0, 0.0), Vector2.ZERO).is_equal_approx(
			Vector2(1.0 - PostBoutSpots.LOSER_APART_M, 0.0)
		),
		"the loser stands on his own side of the winner"
	)
	_expect(
		(
			is_equal_approx(SceneCut.shade_alpha(SceneCut.FADE_IN_SEC), 1.0)
			and is_zero_approx(SceneCut.shade_alpha(0.0))
		),
		"the cut is black at first and clear at the end"
	)
	_expect(not ceremony.cut.active(), "the cut has faded in by the end of the ceremony")
	var other_way: Vector3 = WinnerCamera.spot(Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, 1.0))
	_expect(
		other_way.z < 0.0, "the winner's camera stands on the side away from the referee (%s)" % other_way
	)
	_expect(
		PostBoutClips.without(PackedStringArray(["A", "B"]), "A") == PackedStringArray(["B"]),
		"the two fighters never draw the same clip"
	)
	_expect(ceremony.arm_raise.middle == Vector2.ZERO, "announcement at mat center")
	var beside: Vector3 = WinnerCamera.spot(Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, -1.0))
	_expect(
		beside.is_equal_approx(
			Vector3(WinnerCamera.TOWARDS_OTHER_M, WinnerCamera.HEIGHT_M, WinnerCamera.DISTANCE_M)
		),
		"the winner's camera stands beside the pair, towards the other fighter (%s)" % beside
	)
	_expect(
		winner_top_during_recovery > 1.4,
		"the winner is on his feet (head %.2f m)" % winner_top_during_recovery
	)
	# Operator 20/12/2026: the referee lifts the winner's arm, and the handshake is optional.
	_expect(ceremony.arm_raise != null and ceremony.arm_raise.walking and ceremony.handshake == null and referee.in_line, "after recovery the two line up beside the referee")
	_expect(not ceremony.closed() and not ceremony.can_shake(), "the bout is not closed while the arm is on its way")
	var raised: float = 0.0
	# The referee's body is the original's announce gesture (operator 20/12/2026: "a mão do
	# juiz tem que estar no pulso do lutador, não tem essa animação no original?").
	var gesture: String = ""
	var off_wrist: float = 9.0
	var off_other: float = 9.0
	var behind: float = 0.0
	var aside: float = 9.0
	for _frame: int in range(20 * Engine.physics_ticks_per_second):
		if ceremony.arm_raise.over:
			break
		raised = maxf(raised, ceremony.arm_raise.lift)
		var raise: WinnerArmRaise = ceremony.arm_raise
		if raise.lift > 0.99:
			gesture = referee.rig.current_clip()
			var hips: Vector2 = Vector2(referee.rig.get_pelvis_world_position().x, referee.rig.get_pelvis_world_position().z) - raise.middle
			behind = -hips.dot(raise.facing)
			aside = minf(aside, absf(hips.dot(raise._left())))
			var other: String = "R" if raise.official_side == "L" else "L"
			off_wrist = minf(off_wrist, GymGrip.palm(referee.rig, raise.official_side).distance_to(raise.winner.get_bone_world_position(GymGrip.ARM_CHAINS[raise.winner_side][2])))
			off_other = minf(off_other, GymGrip.palm(referee.rig, other).distance_to(raise.loser.get_bone_world_position(GymGrip.ARM_CHAINS[raise.loser_side][2])))
		await physics_frame
	var line_up: float = arena.fighter_a.get_pelvis_world_position().distance_to(arena.fighter_b.get_pelvis_world_position())
	_expect(ceremony.arm_raise.over and raised > 0.99 and line_up < WinnerArmRaise.SPACING_M * 2.0 + 0.2, "the arm goes all the way up in the arena (lift %.2f, %.2f m apart)" % [raised, line_up])
	_expect(gesture == ceremony.arm_raise.announce_clip() and gesture in [WinnerArmRaise.ANNOUNCE_LEFT, WinnerArmRaise.ANNOUNCE_RIGHT], "the referee plays the original announce gesture (%s)" % gesture)
	_expect(aside < 0.15 and behind > 0.15 and behind < 0.8, "he stands behind the middle of the line (%.2f m aside, %.2f m behind)" % [aside, behind])
	_expect(off_wrist < 0.09 and off_other < 0.12, "with a wrist in each hand (%.2f m and %.2f m off)" % [off_wrist, off_other])
	_expect(ceremony.closed() and ceremony.can_shake() and not referee.in_line and arena.fighter_a.current_clip() == PostBoutClips.HAPPY_IDLE_CLIP, "then the bout is closed, the referee steps back and nobody shakes hands unasked (%s)" % arena.fighter_a.current_clip())
	_test_reactions(arena)
	ceremony.shake_hands()
	_expect(ceremony.gesture == "shake" and ceremony.handshake != null and ceremony.handshake.walking and not ceremony.closed() and arena.fighter_a.current_clip() == PostBoutHandshake.WALK_CLIP, "asked for, the two walk to each other (%s)" % arena.fighter_a.current_clip())
	for _frame: int in range(10 * Engine.physics_ticks_per_second):
		if not ceremony.handshake.walking:
			break
		await physics_frame
	_expect(arena.fighter_a.current_clip() == PostBoutHandshake.CLIPS[0], "then the winner shakes hands (%s)" % arena.fighter_a.current_clip())
	var hands: float = arena.fighter_a.get_pelvis_world_position().distance_to(arena.fighter_b.get_pelvis_world_position())
	_expect(hands > 1.2 and hands < 1.7, "they stand a handshake apart in the arena (%.2f m)" % hands)
	var worst_gap := 0.0
	var samples := 0
	for frame: int in range(5 * Engine.physics_ticks_per_second):
		await physics_frame
		var t := arena.fighter_a.current_position()
		if arena.fighter_a.current_clip() == PostBoutHandshake.CLIPS[0] and t >= 1.5 and t <= 2.1:
			samples += 1
			worst_gap = maxf(worst_gap, PostBoutHandshake.palm(arena.fighter_a).distance_to(PostBoutHandshake.palm(arena.fighter_b)))
	_expect(samples > 0 and worst_gap < 0.055, "palms stay in contact in the arena (%.3f m)" % worst_gap)
	var relaxed_position: float = arena.fighter_a.current_position()
	await _wait(3)
	_expect(arena.fighter_a.current_clip() == PostBoutClips.HAPPY_IDLE_CLIP and arena.fighter_a.current_position() > relaxed_position, "then waits in the Happy Idle (%s)" % arena.fighter_a.current_clip())
	arena.restart_bout()
	await _wait(3)
	_expect(
		ceremony.phase == BoutCeremony.Phase.IDLE and referee.phase == Referee.Phase.FOLLOW,
		"restart clears the ceremony"
	)
	_expect(arena.fight_camera.current, "restart returns to the fight camera")
	Engine.time_scale = 1.0
	arena.queue_free()
	await _wait(2)


func _test_decision_and_draw() -> void:
	for draw: bool in [false, true]:
		var arena: GrapplingArena = _make_arena()
		await _wait(60)
		Engine.time_scale = 4.0
		if not draw:
			arena._enter_idle_state("GROUND_MOUNT")
			arena.grapple_anchor.position.x += 2.0
			await _wait(30)
		arena.end_by_decision(-1 if draw else 1, "draw" if draw else "unanimous")
		var phases: Array[int] = []
		for _i: int in range(60 * 25):
			await physics_frame
			var now: int = arena.ceremony.phase
			if now != BoutCeremony.Phase.IDLE and (phases.is_empty() or phases[-1] != now):
				phases.append(now)
			if arena.ceremony.phase == BoutCeremony.Phase.DONE:
				break
		_expect(phases[-1] == BoutCeremony.Phase.DONE, "ceremony completes (%s)" % str(phases))
		_expect((arena.ceremony.arm_raise == null) == draw, "only a winner gets an arm raise")
		if not draw:
			for tick in 900:
				if arena.ceremony.closed():
					break
				await physics_frame
			_test_reactions(arena)
		var midpoint := (arena.fighter_a.get_pelvis_world_position() + arena.fighter_b.get_pelvis_world_position()) * 0.5
		_expect(Vector2(midpoint.x, midpoint.z).length() < 0.25, "both fighters return to center after time expires")
		Engine.time_scale = 1.0
		arena.queue_free()
		await _wait(2)


func _test_title_belt() -> void:
	## Operator 20/12/2026: "vamos recriar a cerimonia de entrega de cinturão do UFC no
	## UFC bjj", "vai sim pra cintura". A title bout cuts from the line-up to the
	## original's belt scene, and the belt ends closed around the champion's waist.
	_test_belt_strap()
	for ruleset: String in ["ufc_bjj_title", "ufc_bjj"]:
		var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
		arena.ruleset = ruleset
		arena.opponent_ai = false
		root.add_child(arena)
		await _wait(60)
		Engine.time_scale = 4.0
		arena.end_by_decision(1, "unanimous")
		var stood: Vector3 = Vector3.ZERO
		for _i: int in range(60 * 25):
			await physics_frame
			if arena.ceremony.belt_handover != null or arena.ceremony.closed():
				break
			stood = (arena.fighter_b if arena.winner_red else arena.fighter_a).get_pelvis_world_position()
		var handover: BeltHandover = arena.ceremony.belt_handover
		if ruleset == "ufc_bjj":
			_expect(handover == null, "a normal bout has no belt scene")
		else:
			_expect(handover != null and not arena.ceremony.closed(), "the title bout goes from the line-up to the belt scene")
			await _belt_scene(arena, handover, stood)
		Engine.time_scale = 1.0
		arena.queue_free()
		await _wait(2)


func _test_belt_strap() -> void:
	_expect(is_equal_approx(BeltStrapMesh.along(0.2, 0.9), 0.2) and is_equal_approx(BeltStrapMesh.along(-0.9, 0.9), -BeltStrapMesh.HALF_M), "the plates keep their length and the strap ends at the original's tip")
	_expect(BeltStrapMesh.bone_weights(0.0) == {0: 1.0} and BeltStrapMesh.bone_weights(-0.2) == {1: 1.0} and BeltStrapMesh.bone_weights(0.6) == {8: 1.0}, "each stretch of the strap has its bone")
	var shared: Dictionary = BeltStrapMesh.bone_weights(BeltStrapMesh.JOINTS_M[0])
	_expect(is_equal_approx(shared.get(0, 0.0), 0.5) and is_equal_approx(shared.get(5, 0.0), 0.5), "two bones share a joint")
	_expect(BeltHandover.rows_before([[0, 1.0, 1.0, 0.0], [81, 1.0, -0.9, 0.0], [300, 1.0, 1.0, 0.0]], 219.0) == [[0, 1.0, 1.0, 0.0]], "keys under the floor and after the handoff are dropped")
	_expect(is_equal_approx(BeltHandover.row_at([[0, 0.0], [10, 1.0]], 5.0)[2], 0.5), "a frame is found between its two keys")
	var belt: BeltStrap = BeltStrap.create(root)
	var reach: float = belt.tip("l").distance_to(belt.tip("r"))
	_expect(absf(reach - 2.0 * BeltStrapMesh.HALF_M) < 0.01, "flat, the strap is as long as the original's (%.3f m)" % reach)
	var box: AABB = (belt.skeleton.get_child(0) as MeshInstance3D).mesh.get_aabb()
	_expect(absf(box.size.y - 2.0 * BeltStrapMesh.HALF_M) < 0.03 and box.size.x < 0.12 and box.size.z < 0.32, "the Tripo loop was laid flat along the strap (%s)" % box.size)
	belt.bend(BeltStrap.turns_of(BeltHandover.worn_shapes()[BeltHandover.WORN_SHAPE]))
	var closed: float = belt.tip("l").distance_to(belt.tip("r"))
	var behind: float = (belt.global_transform.affine_inverse() * belt.tip("l")).x
	_expect(closed < 0.25 and behind < -0.2, "worn, the two ends meet behind the plate (%.2f m apart, %.2f m back)" % [closed, behind])
	belt.free()


func _belt_scene(arena: GrapplingArena, handover: BeltHandover, stood: Vector3) -> void:
	var champion: FighterRig = handover.winner
	var jump: Vector3 = champion.get_pelvis_world_position() - stood
	_expect(Vector2(jump.x, jump.z).length() < 0.15, "the scene opens with the champion where he stood (%.2f m)" % Vector2(jump.x, jump.z).length())
	_expect(champion.current_clip() == BeltHandover.clip("WINNER") and arena.ceremony.referee.rig.current_clip() == BeltHandover.clip("REFEREE"), "champion and referee play the original scene")
	var nearest_loser: float = 99.0
	var worst_grip: float = 0.0
	var worst_waist: float = 0.0
	var seen_worn: bool = false
	for _i: int in range(60 * 30):
		await physics_frame
		var presenter: Vector3 = handover.presenter.get_pelvis_world_position()
		var loser: Vector3 = (arena.fighter_a if arena.winner_red else arena.fighter_b).get_pelvis_world_position()
		nearest_loser = minf(nearest_loser, Vector2(presenter.x - loser.x, presenter.z - loser.z).length())
		var plate: Vector3 = handover.belt.global_position
		if handover._clock * 60.0 < BeltHandover.HANDOFF_FRAME:
			var hands: Vector3 = (handover.presenter.get_bone_world_position("Bip R Hand") + handover.presenter.get_bone_world_position("Bip L Hand")) * 0.5
			worst_grip = maxf(worst_grip, plate.distance_to(hands))
		elif handover.worn():
			seen_worn = true
			worst_waist = maxf(worst_waist, plate.distance_to(champion.get_bone_world_position(BeltHandover.WAIST_BONE)))
		if handover.over():
			break
	_expect(handover.over() and arena.ceremony.closed(), "the scene closes the bout")
	_expect(worst_grip < 0.45, "the presenter carries the belt in his hands (%.2f m)" % worst_grip)
	_expect(seen_worn and worst_waist < 0.25, "the belt ends on the champion's waist and stays there (%.2f m)" % worst_waist)
	_expect(nearest_loser > 0.45, "the presenter does not stand in the loser (%.2f m)" % nearest_loser)
	var behind: Vector3 = handover.presenter.get_pelvis_world_position() - champion.get_pelvis_world_position()
	_expect(Vector2(behind.x, behind.z).length() < 0.9, "the presenter is within reach of the champion (%.2f m)" % Vector2(behind.x, behind.z).length())


func _test_post_bout_handshake() -> void:


	## Operator 09/12/2026: only at the end of the bout do they shake hands; the
	## loser stays on his feet in Idle, the winner in Happy Idle.
	var winner: FighterRig = FighterRig.new()
	var loser: FighterRig = FighterRig.new()
	for rig: FighterRig in [winner, loser]:
		root.add_child(rig)
		rig.setup(Color.BLUE)
	winner.global_position = Vector3(-1.4, 0.0, 0.3)
	loser.global_position = Vector3(1.2, 0.0, -0.5)
	var shake: PostBoutHandshake = PostBoutHandshake.begin(winner, loser, false)
	# Operator 13/12/2026: they walk to each other; they were dragged to the spot.
	_expect(shake.walking and winner.current_clip() == PostBoutHandshake.WALK_CLIP and loser.current_clip() == PostBoutHandshake.WALK_CLIP, "the fighters walk to each other")
	var farthest_step: float = 0.0
	for frame: int in range(600):
		if not shake.walking:
			break
		var before: Vector3 = winner.global_position
		shake.advance(1.0 / 60.0)
		farthest_step = maxf(farthest_step, winner.global_position.distance_to(before))
	_expect(not shake.walking and farthest_step < 0.05, "they get there step by step, at walking speed (%.3f m in a frame)" % farthest_step)
	_expect(winner.current_clip() == PostBoutHandshake.CLIPS[0] and loser.current_clip() == PostBoutHandshake.CLIPS[1], "the fighters shake hands")
	var palm_gap := 0.0
	var grip: Vector2 = Vector2(INF, 0.0)
	var palms: float = INF
	var right_of_winner: Vector3 = winner.global_basis * Vector3.LEFT
	for second: float in [1.5, 1.8, 2.1]:
		winner.pose_clip_at(PostBoutHandshake.CLIPS[0], false, second)
		loser.pose_clip_at(PostBoutHandshake.CLIPS[1], false, second)
		shake.advance()
		palm_gap = maxf(palm_gap, PostBoutHandshake.palm(winner).distance_to(PostBoutHandshake.palm(loser)))
		var between: Vector3 = winner.get_bone_world_position("Bip R Hand") - loser.get_bone_world_position("Bip R Hand")
		grip = Vector2(minf(grip.x, between.length()), maxf(grip.y, between.length()))
		palms = minf(palms, between.dot(right_of_winner))
	_expect(palm_gap < 0.055, "right palms meet throughout the grip (%.3f m)" % palm_gap)
	_expect(grip.x > 0.10 and grip.y < 0.20, "their right hands meet a palm apart, wrist to wrist (%.2f to %.2f m)" % [grip.x, grip.y])
	_expect(palms > 0.01, "palm against palm: each hand on its own side of the other (%.3f m)" % palms)
	shake.advance()
	_expect(shake.shaking, "they keep shaking until both clips end")
	for rig: FighterRig in [winner, loser]:
		rig.anim_player.seek(rig.anim_player.current_animation_length, true)
	shake.advance()
	_expect(not shake.shaking and winner.current_clip() == PostBoutClips.HAPPY_IDLE_CLIP and loser.current_clip() == PostBoutClips.IDLE_CLIP, "then the winner waits in Happy Idle and the other in Idle, on his feet")
	winner.queue_free()
	loser.queue_free()


func _test_winner_arm_raise() -> void:
	## Operator 20/12/2026: the arm raise is back, "mas dessa vez sem aqueles erros
	## grotescos de braços torcendo".
	var rigs: Array[FighterRig] = []
	for _index: int in range(3):
		var rig: FighterRig = FighterRig.new()
		root.add_child(rig)
		rig.setup(Color.BLUE)
		rigs.append(rig)
	var winner: FighterRig = rigs[0]
	var loser: FighterRig = rigs[1]
	var official: FighterRig = rigs[2]
	winner.global_position = Vector3(-1.4, 0.0, 0.3)
	loser.global_position = Vector3(1.2, 0.0, -0.5)
	var raise: WinnerArmRaise = WinnerArmRaise.begin(winner, loser, official, Vector3(0.0, 1.5, 6.0))
	_expect(raise.walking and raise.facing.dot(Vector2(0.0, 6.0) - raise.middle) > 0.0, "the line faces the camera")
	MixamoMotion.install(official)
	official.global_transform = Transform3D(Basis(Vector3.UP, atan2(raise.facing.x, raise.facing.y)), Vector3(raise.middle.x, 0.0, raise.middle.y))
	official.play_clip(WinnerArmRaise.LINE_CLIP, true, 0.0)
	var step: float = 1.0 / 60.0
	var side: String = ""
	var worst_turn: float = 0.0
	var worst_elbow: float = 0.0
	var worst_roll: float = 0.0
	var roll: Vector3 = Vector3.ZERO
	var across: Vector3 = Vector3.ZERO
	var top: Dictionary = {}
	var forearm: Vector3 = Vector3.ZERO
	var elbow: Vector3 = Vector3.ZERO
	for _frame: int in range(1500):
		for rig: FighterRig in rigs:
			rig.advance_pose(step)
		raise.advance(step)
		if raise.over:
			break
		if raise.walking:
			continue
		side = raise.winner_side
		if side == "":
			continue
		var chain: Array = GymGrip.ARM_CHAINS[side]
		var official_side: String = raise.official_side
		var now: Vector3 = (winner.get_bone_world_position(chain[2]) - winner.get_bone_world_position(chain[1])).normalized()
		var joint: Vector3 = official.get_bone_world_position(GymGrip.ARM_CHAINS[official_side][1])
		var hand_axes: Basis = winner.skeleton.global_basis * winner.skeleton.get_bone_global_pose(winner.skeleton.find_bone(chain[2])).basis
		if roll != Vector3.ZERO:
			worst_roll = maxf(worst_roll, rad_to_deg(maxf(roll.angle_to(hand_axes.x), across.angle_to(hand_axes.z))))
		roll = hand_axes.x
		across = hand_axes.z
		if forearm != Vector3.ZERO:
			worst_turn = maxf(worst_turn, rad_to_deg(forearm.angle_to(now)))
			worst_elbow = maxf(worst_elbow, elbow.distance_to(joint))
		forearm = now
		elbow = joint
		if raise.lift >= 0.999 and top.is_empty():
			var upper: Vector3 = winner.get_bone_world_position(chain[1]) - winner.get_bone_world_position(chain[0])
			top = {
				"hand": winner.get_bone_world_position(chain[2]).y - winner.get_bone_world_position("Bip Head").y,
				"feet": absf((loser.global_basis.inverse() * (loser.get_bone_world_position("Bip L Foot") - loser.get_bone_world_position("Bip R Foot"))).z),
				"clip": loser.current_clip(),
				"bent": rad_to_deg(upper.angle_to(now)),
				"gap": GymGrip.palm(official, official_side).distance_to(winner.get_bone_world_position(chain[2])),
			}
	_expect(not raise.walking and winner.get_pelvis_world_position().distance_to(loser.get_pelvis_world_position()) < WinnerArmRaise.SPACING_M * 2.0 + 0.1, "the two stand in line beside the referee")
	# Operator 20/12/2026: "tá tudo torto": the three stand square, feet level and shoulders to the camera.
	_expect(str(top.get("clip", "")) == WinnerArmRaise.LINE_CLIP and float(top.get("feet", 1.0)) < 0.06, "standing square, one foot %.2f m ahead of the other" % float(top.get("feet", 1.0)))
	_expect(not top.is_empty() and float(top["hand"]) > 0.15, "the winner's hand goes up over his head (%.2f m)" % float(top.get("hand", 0.0)))
	_expect(float(top.get("bent", 90.0)) < 25.0, "on an arm as straight as it hangs (elbow %.1f degrees)" % float(top.get("bent", 90.0)))
	# Operator 20/12/2026: "o movimento não pode ter torções". Half a turn in 0.7 s is 6.4 degrees a frame at its fastest.
	_expect(worst_roll < 8.0, "the hand never rolls faster than the arm turns (%.1f degrees in a frame)" % worst_roll)
	_expect(float(top.get("gap", 1.0)) < 0.09, "with the referee's hand on his wrist (%.3f m from the palm)" % float(top.get("gap", 1.0)))
	_expect(worst_turn < 8.0 and worst_elbow < 0.05, "and no arm jumps or flips on the way (%.1f degrees and %.3f m in a frame)" % [worst_turn, worst_elbow])
	_expect(raise.over and winner.current_clip() == PostBoutClips.HAPPY_IDLE_CLIP and loser.current_clip() == PostBoutClips.IDLE_CLIP, "then the winner waits in Happy Idle and the other in Idle")
	_expect(is_zero_approx(WinnerArmRaise.lift_at(0.3)) and is_equal_approx(WinnerArmRaise.lift_at(2.0), 1.0) and is_zero_approx(WinnerArmRaise.lift_at(60.0)), "the arm waits, goes up, stays and comes down")
	for rig: FighterRig in rigs:
		rig.queue_free()


func _test_announcement_clips() -> void:
	# The static official above cannot reproduce the step and shoulder roll
	# in JA408/409. Exercise both grips from take to release at 60 Hz.
	var rigs: Array[FighterRig] = []
	for i in 3:
		var rig := FighterRig.new()
		root.add_child(rig)
		rig.setup(Color.BLUE)
		MixamoMotion.install(rig)
		rigs.append(rig)
	ExtraMotion.install(rigs[2], Referee.LIBRARY_PATH)
	for side in [-1, 1]:
		for height in [0.89, 1.0, 1.12]:
			_check_announcement(rigs, side, height)
	for rig in rigs:
		rig.queue_free()


func _check_announcement(rigs: Array[FighterRig], side: int, height: float) -> void:
	var official := rigs[2]
	for i in 2:
		rigs[i].global_transform = Transform3D(Basis.IDENTITY, Vector3(side * (1 - 2 * i), 0, 0))
		rigs[i].skeleton.scale = Vector3.ONE * height
		rigs[i].pose_clip_at(WinnerArmRaise.LINE_CLIP, true, 0.0)
	var raise := WinnerArmRaise.begin(rigs[0], rigs[1], official, Vector3(0, 1, 5))
	var spot := raise.official_spot()
	official.global_transform = Transform3D(Basis.IDENTITY, Vector3(spot.x, 0, spot.y))
	official.pose_clip_at(raise.announce_clip(), false, 0.0)
	raise.walking = false
	for i in 2:
		rigs[i].pose_clip_at(WinnerArmRaise.LINE_CLIP, true, 0.0)
	var last: Dictionary = {}
	var peak := 0.0
	var gaps := Vector2.ZERO
	var samples := 0
	for frame in range(1, 310):
		for rig in rigs:
			rig.advance_pose(1.0 / 60.0)
		raise.advance(1.0 / 60.0)
		if raise.over:
			break
		for rig in rigs:
			var skeleton := rig.skeleton
			for arm in ["L", "R"]:
				for part in ["UpperArm", "UpArmTwis", "Forearm", "ForeTwist", "Hand"]:
					var index := skeleton.find_bone("Bip %s %s" % [arm, part])
					var key := Vector2i(rigs.find(rig), index)
					var q := skeleton.get_bone_global_pose(index).basis.get_rotation_quaternion()
					if last.has(key):
						peak = maxf(peak, rad_to_deg((last[key] as Quaternion).angle_to(q)))
					last[key] = q
		if frame >= 48 and frame <= 216:
			samples += 1
			for i in 2:
				var arm := raise.winner_side if i == 0 else raise.loser_side
				var palm := GymGrip.palm(official, "R" if arm == "L" else "L")
				gaps[i] = maxf(gaps[i], palm.distance_to(rigs[i].get_bone_world_position("Bip %s Hand" % arm)))
	var label := "%s at %.2f scale" % [raise.announce_clip(), height]
	_expect(raise.over and samples == 169, label + " completes both grips")
	_expect(peak < 8.0, "%s peak rotation %.2f degrees/frame" % [label, peak])
	_expect(gaps.x < 0.09 and gaps.y < 0.12, "%s maximum wrist gaps %s" % [label, gaps])


func _test_reactions(arena: GrapplingArena) -> void:
	var ceremony := arena.ceremony
	var actions := CareerBoutExit.install(arena, CareerSession.new())
	actions.prompt.show()
	actions._layout_commands()
	_expect(actions.clap_caption.visible and actions.rally_caption.visible and actions.shake_caption.visible, "three optional gestures")
	var menu := arena.get_node("PauseMenu") as PauseMenu
	var circle := InputEventJoypadButton.new()
	circle.pressed = true
	circle.button_index = JOY_BUTTON_B
	menu.open()
	root.push_input(circle)
	_expect(not menu.opened and ceremony.closed() and actions.prompt.visible, "circle in pause only closes the menu")
	var shoulder := InputEventJoypadButton.new()
	shoulder.pressed = true
	shoulder.button_index = JOY_BUTTON_RIGHT_SHOULDER
	root.push_input(shoulder)
	_expect(ceremony.closed() and actions.prompt.visible, "R1 no longer starts a reaction")
	for button: int in [JOY_BUTTON_Y, JOY_BUTTON_B]:
		var press := InputEventJoypadButton.new()
		press.pressed = true
		press.button_index = button
		root.push_input(press)
		var clip := "MX_CLAPPING" if button == JOY_BUTTON_Y else "MX_RALLYING"
		_expect(not actions.prompt.visible and not ceremony.closed() and arena.fighter_a.current_clip() == clip, clip + " plays on the player's rig")
		ceremony.shake_hands()
		_expect(ceremony.handshake == null, "gestures cannot overlap")
		for frame in 300:
			arena.fighter_a.advance_pose(1.0 / 60.0)
			ceremony._advance_close(1.0 / 60.0)
			if ceremony.closed():
				break
		_expect(ceremony.closed() and arena.fighter_a.current_clip() == (PostBoutClips.IDLE_CLIP if arena.winner_red else PostBoutClips.HAPPY_IDLE_CLIP), "back to the correct result pose")
		actions.prompt.show()
		actions._layout_commands()
		_expect(not actions.shake_caption.visible and not actions.clap_caption.visible and not actions.rally_caption.visible, "only continue remains")
		ceremony.shake_hands()
		ceremony.react(button)
		_expect(ceremony.closed() and ceremony.handshake == null and not ceremony.can_react(), "a second gesture is blocked")
		ceremony.gesture = ""  # independent fixture for the next choice
	actions.free()
