class_name ArenaBoutFlow
extends RefCounted
## Round, result and restart flow of GrapplingArena: intervals, decisions,
## the submission finish, out-of-bounds restarts and resets. Split from
## grappling_arena.gd (05/12/2026) without behaviour changes.


static func restart_bout(arena: GrapplingArena) -> void:
	## Start menu "Restart": a new bout from round 1 with fresh stamina.
	if arena.coach != null:
		arena.coach.select(arena.coach.lesson)
		return
	reset_bout(arena)
	if arena.bout != null:
		arena.bout.reset()


static func start_bout_after_intro(arena: GrapplingArena) -> void:
	## Called by BoutIntro when the pre-bout fighter presentation finishes or is skipped.
	reset_positions(arena, false)
	var referee: Referee = arena.get_node_or_null("Referee") as Referee
	if referee != null:
		referee.take_position()
	arena._clamp_fighters_above_tatame()
	ArenaHud.refresh(arena)
	ring_round(arena, FightSfx.ROUND_START_CUE)


static func begin_interval(arena: GrapplingArena) -> void:
	## Round over: sound the horn, send both fighters to their corners and referee to centre.
	reset_positions(arena, false)
	arena.interval = true
	ArenaHud.round_cut(
		arena, LocalText.message("END OF ROUND %d") % (arena.bout.round_number if arena.bout != null else 1)
	)
	var corners: CornerTeam = arena.get_node_or_null("Corners") as CornerTeam
	if corners != null:
		corners.send_fighters_to_corners()
	arena._clamp_fighters_above_tatame()
	ArenaHud.refresh(arena)
	ring_round(arena, FightSfx.ROUND_END_CUE)


static func start_round(arena: GrapplingArena) -> void:
	## Original round start (0x82c7c128 -> 0x82c7b668): fighters return from their
	## corners to centre mat, recover between-round stamina and hear the bell.
	arena.interval = false
	reset_positions(arena, false)
	_center_pair(arena)
	ArenaHud.round_cut(arena, LocalText.message("ROUND %d") % (arena.bout.round_number if arena.bout != null else 1))
	if arena.opponent != null:
		arena.opponent.reset()
	var referee: Referee = arena.get_node_or_null("Referee") as Referee
	if referee != null:
		referee.release()
	var rounds_done: int = arena.bout.round_number - 1 if arena.bout != null else 0
	arena.state_machine.stamina_a.round_break(arena.attributes_a.cardio, rounds_done)
	arena.state_machine.stamina_b.round_break(arena.attributes_b.cardio, rounds_done)
	ArenaHud.refresh(arena)
	ring_round(arena, FightSfx.ROUND_START_CUE)


static func finish_submission(arena: GrapplingArena) -> void:
	## Play both completion roles once; keep their final pose until Menu restarts.
	arena.bout_finished = true
	arena.winner_red = arena.submission_by_red
	arena.finish_method = "submission"
	arena.pending_state = ""
	arena.pending_slot = ""
	var clip: String = arena.turtle_side.oriented_finish(
		SubmissionFinish.clip_for_state(arena.state_machine.current_state)
	)
	var blend: float = GrapplingArena.TRANSITION_BLEND_SEC
	var hold: StagedHold = arena.ground.hold
	if hold != null:
		clip = hold.win_clip(arena.ground.rng)
		blend = hold.skipped_blend(clip)
	if clip != "" and arena._has_paired_clip(clip):
		HoldExit.play(
			arena, hold, clip,
			arena._play_paired_aligned.bind(clip, false, false, arena.ground.blue_plays(arena.blue_track), blend)
		)
	arena.last_defense_msg = (
		"TAPOUT! %s won by submission." % ("Red" if arena.submission_by_red else "Blue")
	)
	close_bout_stats(arena, 1 if arena.winner_red else 0, "submission")
	award_caf_points(arena)


static func end_by_decision(arena: GrapplingArena, winner: int, kind: String) -> void:
	## Judges' decision (winner 0 = blue, 1 = red, -1 = draw) ends the bout.
	if arena.contest != null:
		arena.contest.cancel()
	arena.submission_minigame.active = false
	arena.interval = false
	arena.bout_finished = true
	arena.winner_red = winner == 1
	arena.finish_method = "draw" if winner < 0 else "decision"
	if arena.bout != null and arena.bout.adcc != null and kind == "dq":
		arena.finish_method = "dq"
	close_bout_stats(arena, winner, kind)
	award_caf_points(arena)
	ArenaHud.refresh(arena)
	ring_round(arena, FightSfx.ROUND_END_CUE)


static func close_bout_stats(arena: GrapplingArena, winner: int, kind: String) -> void:
	## Result counters (BoutStats.finish) and the IBJJF positions banked.
	var stats: BoutStats = arena.bout_stats
	if arena.bout != null and arena.bout.points != null:
		for fighter: int in range(2):
			stats.add(fighter, "positions_scored", arena.bout.points.banked[fighter])
	else:
		for fighter: int in range(2):
			for tag: String in [RouteTags.TAKEDOWN, RouteTags.SWEEP, RouteTags.BACK_TAKE, RouteTags.PASS]:
				stats.add(fighter, "positions_scored", int(stats.done[fighter].get(tag, 0)))
	var distance: bool = kind not in ["submission", "dq"]
	stats.finish(winner, kind, distance, arena.trailed)


static func track_penalties(arena: GrapplingArena) -> void:
	## The penalties of each card, where the grade reads them (PerformanceMeter).
	if arena.bout == null:
		return
	for fighter: int in range(2):
		if arena.bout.adcc != null:
			arena.bout_stats.penalties[fighter] = arena.bout.adcc.cards[fighter].penalties
		elif arena.bout.points != null:
			arena.bout_stats.penalties[fighter] = arena.bout.points.cards[fighter].penalties


static func update_clutch(arena: GrapplingArena) -> void:
	## CLUTCH: behind on the IBJJF scoreboard with a minute or less on the clock.
	## Also remembers who trailed (comeback wins).
	arena.attributes_a.clutch_active = false
	arena.attributes_b.clutch_active = false
	if arena.bout == null or arena.bout.points == null or not arena.bout.is_fighting():
		return
	var cards: Array[IbjjfScoring.Card] = arena.bout.points.cards
	for fighter: int in range(2):
		if IbjjfScoring.behind(cards[fighter], cards[1 - fighter]):
			arena.trailed[fighter] = 1
			if arena.bout.time_left <= FighterTraits.CLUTCH_SECONDS:
				(arena.attributes_a if fighter == 0 else arena.attributes_b).clutch_active = true


static func award_caf_points(arena: GrapplingArena) -> void:
	## Career progression: the blue (created) fighter banks skill points once per bout.
	if (
		arena.career_profile_path.is_empty()
		or arena.caf_profile == null
		or arena.caf_points_awarded >= 0
	):
		return
	var result: int = 0
	if arena.finish_method != "draw":
		result = -1 if arena.winner_red else 1
	arena.caf_points_awarded = arena.caf_profile.award_bout(
		result, arena.finish_method == "submission"
	)
	arena.caf_profile.save(arena.career_profile_path)


static func check_area_exit(arena: GrapplingArena) -> void:
	## In the square-mat venues, the referee can restart a bout at the centre.
	if arena.bout_finished or arena.interval or not arena.bout.is_fighting():
		return
	if arena.bout.adcc != null:
		AdccAreaExit.check(arena)
		return
	var points: IbjjfMatch = arena.bout.points
	if points == null:
		return
	if points.restart_standing and not arena.is_transitioning:
		points.restart_standing = false
		restart_in_center(arena, false)
		return
	var center: Vector2 = IbjjfAreaExit.pair_center(arena._pair_landmarks())
	var restart: IbjjfAreaExit.Restart = IbjjfAreaExit.restart_for(
		arena.state_machine.current_state, arena.is_transitioning, center, arena.state_seconds
	)
	if restart == IbjjfAreaExit.Restart.SUBMISSION_EXIT:
		points.award_submission_exit(1 if arena.submission_by_red else 0)
		if arena.contest != null:
			arena.contest.cancel()
		arena.bout_stats.chase_ended("cancelled")
		arena.submission_minigame.active = false
		restart_in_center(arena, false)
	elif restart != IbjjfAreaExit.Restart.NONE:
		restart_in_center(arena, restart == IbjjfAreaExit.Restart.KEEP_POSITION)


static func restart_in_center(arena: GrapplingArena, keep_position: bool) -> void:
	## Same position on the ground, or both standing apart; behind a short cut
	## (the walk back to the centre is not played).
	if not keep_position:
		reset_positions(arena, false)
	_center_pair(arena)
	arena.area_restarts += 1
	ArenaHud.round_cut(arena, IbjjfAreaExit.CAPTION)


static func _center_pair(arena: GrapplingArena) -> void:
	var center := IbjjfAreaExit.pair_center(arena._pair_landmarks())
	arena.grapple_anchor.global_position -= Vector3(center.x, 0.0, center.y)


static func start_adcc_overtime(arena: GrapplingArena) -> void:
	# No corner break or stamina refill. Drop the last ground pose before the clock pauses.
	arena.bout_stats.chase_ended("cancelled")
	arena.skin_separation.restore()
	RagdollBodies.restore_all(arena.ragdolls)
	arena.limb_contact.restore()
	arena._mat_display_lift = 0.0
	arena._mat_lift_running = false
	reset_positions(arena, false)
	arena.state_seconds = 0.0
	_center_pair(arena)
	arena._clamp_fighters_above_tatame()
	var referee := arena.get_node_or_null("Referee") as Referee
	if referee != null:
		referee.take_position()
	ArenaHud.round_cut(arena, "OVERTIME")


static func reset_bout(arena: GrapplingArena) -> void:
	## Restart training with the configured profiles and fresh two-tier stamina.
	arena.caf_points_awarded = -1
	if arena.intro != null:
		arena.intro.reset()
	if arena.ceremony != null:
		arena.ceremony.reset()
	reset_positions(arena, true)
	arena.bout_stats = BoutStats.new()
	arena.trailed = PackedInt32Array([0, 0])
	arena.bout_finished = false
	arena.area_restarts = 0
	arena.interval = false
	arena.finish_method = ""
	arena.winner_red = false
	arena.last_defense_msg = "New training bout."
	ArenaHud.refresh(arena)
	ring_round(arena, FightSfx.ROUND_START_CUE)


static func ring_round(arena: GrapplingArena, cue: String) -> void:
	var sfx: FightSfx = arena.get_node_or_null("FightSfx") as FightSfx
	# No bell in the academy: a drill sets the position again every repetition.
	if sfx != null and not arena.training:
		sfx.play_round_cue(cue)


static func reset_positions(arena: GrapplingArena, fresh_stamina: bool) -> void:
	if arena.submission_cue != null:
		arena.submission_cue.stop()
	if arena.contest != null:
		arena.contest.cancel()
	arena.transition_by_red = false
	arena.adcc_guard_pull = false
	arena.submission_by_red = false
	if arena.opponent != null:
		arena.opponent.reset()
	arena.turtle_side.side = 1
	arena.blue_track = "A"
	arena.submission_minigame.active = false
	if fresh_stamina:
		arena.fill_stamina()
	arena.pending_state = ""
	arena.pending_slot = ""
	arena.pending_tag = ""
	arena._enter_idle_state("NEUTRAL")
	# A reset is a cut, not a motion: blending from a ground pose to the standing
	# start dragged one body through the other for 0.3 s (27/11/2026).
	for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
		fighter.pose_blend.duration = 0.0
		fighter.advance_pose(0.0)
