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
	_test_post_bout_handshake()
	_test_cinematic_lens()
	await _test_presence()
	await _test_submission_ceremony()
	await _test_decision_and_draw()
	await _test_skipping()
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
	var scenes: Array[int] = []
	var faults: PackedStringArray = []
	for _i: int in range(60 * 45):
		await physics_frame
		var now: int = ceremony.phase
		if now != BoutCeremony.Phase.IDLE and (phases.is_empty() or phases[-1] != now):
			phases.append(now)
		hud_hidden_after_tap = hud_hidden_after_tap or (ceremony.plays_scene() and not arena.submission_hud.visible)
		if ceremony.plays_scene():
			if scenes.is_empty() or scenes[-1] != int(ceremony.playing["scene"]):
				scenes.append(int(ceremony.playing["scene"]))
			elif ceremony.elapsed > 0.3:
				faults.append_array(_scene_faults(arena))
		if ceremony.phase == BoutCeremony.Phase.DONE:
			break
	var expected: Array[int] = [
		BoutCeremony.Phase.STOPPAGE,
		BoutCeremony.Phase.SCENES,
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
	_expect(phases == expected, "stoppage -> scenes -> done (%s)" % str(phases))
	_expect(hud_hidden_after_tap, "submission graphic cleared once the scenes begin")
	_expect(scenes.size() == 5 and scenes[0] in PostBoutScenes.STAYS and scenes[1] in PostBoutScenes.ROAMS and scenes[2] in PostBoutScenes.KNOWN_LINES and scenes[3] in PostBoutScenes.ARM_RAISES and scenes[4] in PostBoutScenes.ROAMS, "the joy, the mat, the line, the arm, the mat (%s)" % [scenes])
	_expect(faults.is_empty(), "in the scenes only who is in them is seen, by their camera, with no scoreboard (%s)" % ", ".join(faults.slice(0, 3)))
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
		(
			is_equal_approx(SceneCut.shade_alpha(SceneCut.FADE_IN_SEC), 1.0)
			and is_zero_approx(SceneCut.shade_alpha(0.0))
		),
		"the cut is black at first and clear at the end"
	)
	for _tick: int in 120:
		if not ceremony.cut.active():
			break
		await physics_frame
	_expect(not ceremony.cut.active(), "the picture comes back from the last cut")
	var other_way: Vector3 = WinnerCamera.spot(Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, 1.0))
	_expect(
		other_way.z < 0.0, "the winner's camera stands on the side away from the referee (%s)" % other_way
	)
	var beside: Vector3 = WinnerCamera.spot(Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, -1.0))
	_expect(
		beside.is_equal_approx(
			Vector3(WinnerCamera.TOWARDS_OTHER_M, WinnerCamera.HEIGHT_M, WinnerCamera.DISTANCE_M)
		),
		"the winner's camera stands beside the pair, towards the other fighter (%s)" % beside
	)
	await _wait(3)
	var line: Vector3 = arena.fighter_a.get_pelvis_world_position() - arena.fighter_b.get_pelvis_world_position()
	_expect(absf(line.x - 2.0 * BoutCeremony.LINE_SIDE_M) < 0.2 and absf(line.z) < 0.15 and arena.fighter_a.visible and arena.fighter_b.visible, "then the two wait side by side at the middle (%s)" % line)
	_expect(ceremony.winner_camera.current and referee.rig.get_pelvis_world_position().distance_to(referee.global_position + Vector3.UP * 0.9) < 0.3 and referee.global_position.z < -1.0, "filmed by our camera, with the referee behind them")
	_expect(ceremony.closed() and ceremony.can_shake() and arena.fighter_a.current_clip() == PostBoutClips.HAPPY_IDLE_CLIP, "the bout is closed and nobody shakes hands unasked (%s)" % arena.fighter_a.current_clip())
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
		var raised: bool = false
		var drawn: bool = false
		for _i: int in range(60 * 45):
			await physics_frame
			var now: int = arena.ceremony.phase
			raised = raised or int(arena.ceremony.playing.get("scene", 0)) in PostBoutScenes.ARM_RAISES
			drawn = drawn or int(arena.ceremony.playing.get("scene", 0)) in PostBoutScenes.DRAW_RAISE
			if now != BoutCeremony.Phase.IDLE and (phases.is_empty() or phases[-1] != now):
				phases.append(now)
			if arena.ceremony.phase == BoutCeremony.Phase.DONE:
				break
		_expect(phases[-1] == BoutCeremony.Phase.DONE, "ceremony completes (%s)" % str(phases))
		_expect(raised != draw and drawn == draw, "a winner gets his arm raised, a draw both (%s)" % [draw])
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


func _scene_faults(arena: GrapplingArena) -> PackedStringArray:
	## What is wrong in this moment of a scene.
	var ceremony: BoutCeremony = arena.ceremony
	var faults: PackedStringArray = []
	var cast: Array = ceremony.playing["cast"].values()
	for role: String in [PostBoutScenes.WINNER, PostBoutScenes.LOSER]:
		var rig: FighterRig = ceremony._winner() if role == PostBoutScenes.WINNER else ceremony._loser()
		if rig.visible != (role in cast):
			faults.append("%s in %d" % [role, ceremony.playing["scene"]])
		if rig.visible and not CutsceneShot.is_scene_clip(rig.current_clip()):
			faults.append("%s plays %s" % [role, rig.current_clip()])
	if not ceremony.stage.camera.current:
		faults.append("another camera")
	if arena.scoreboard != null and arena.scoreboard.visible:
		faults.append("scoreboard on")
	return faults


func _test_skipping() -> void:
	var arena: GrapplingArena = _make_arena()
	await _wait(60)
	arena.end_by_decision(0, "points")
	for _tick: int in 120:
		if arena.ceremony.plays_scene():
			break
		await physics_frame
	var ceremony: BoutCeremony = arena.ceremony
	var first: int = ceremony.playing["scene"]
	_press_cross()
	_expect(ceremony.playing["scene"] == first, "a press right at the cut skips nothing")
	var skipped: int = 0
	for _tick: int in 400:
		await physics_frame
		if ceremony.plays_scene() and ceremony.elapsed > BoutCeremony.SKIP_AFTER_SEC:
			_press_cross()
			skipped += 1
	_expect(skipped == 4 and ceremony.closed(), "✕ goes from shot to shot to the end (%d)" % skipped)
	_expect(arena.fighter_a.visible and arena.fighter_b.visible and not ceremony.card.skip.visible and not ceremony.card.panel.visible, "and leaves the two on the mat with a clean picture")
	arena.queue_free()
	await _wait(2)


func _press_cross() -> void:
	var press: InputEventJoypadButton = InputEventJoypadButton.new()
	press.pressed = true
	press.button_index = JOY_BUTTON_A
	root.push_input(press)
