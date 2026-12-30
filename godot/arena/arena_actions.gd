class_name ArenaActions
extends RefCounted
## What a route does once pressed in GrapplingArena, for the player and the
## CPU alike: range, clips, ADCC fouls, stamina, the submission chase and the
## paired or solo-entry transition that follows, and the defender's winning
## escape of a hold. Split from grappling_arena.gd (05/12/2026).


static func trigger(arena: GrapplingArena, slot: String, by_red: bool = false) -> void:
	if arena.is_transitioning or arena.bout_finished:
		return
	var cur: String = arena.state_machine.current_state
	var table: Dictionary = arena.routes_for_red(cur) if by_red else arena.routes_for(cur)
	if not table.has(slot):
		return
	var entry: Dictionary = DoubleLegFinish.opening(arena, MoveLoadout.drawn(table[slot], arena.ground))
	if slot == "escape" and cur.begins_with("SUBMIT_"):
		entry = arena.ground.release_entry(entry, arena.turtle_side.side)
	perform(arena, slot, entry, by_red)


static func perform(arena: GrapplingArena, slot: String, entry: Dictionary, by_red: bool) -> void:
	if IbjjfScoring.prohibited(arena.ruleset, entry):
		return
	## Plays one route entry for either fighter; trigger() looks it up by slot.
	var cur: String = arena.state_machine.current_state
	if cur == "NEUTRAL" and not ArenaControls.explain_range(arena, slot, entry):
		return
	var previous_side: int = arena.turtle_side.side
	arena.turtle_side.side *= arena.ground.side_to_leave(entry)
	var clip: String = arena.turtle_side.select_clip(
		str(entry.get("clip", "")), int(entry.get("clip_side", 1)), ControlScheme.end_side(entry)
	)
	var tag: String = RouteTags.tag_of(cur, entry, arena.actor_track(by_red))
	if not _route_allowed(arena, entry, clip, by_red) or not _pay_route(arena, slot, clip, tag, by_red):
		arena.turtle_side.side = previous_side
		return
	arena.last_defense_msg = "Red: %s" % str(entry.get("label", slot)) if by_red else ""
	arena.bout_stats.attempted(1 if by_red else 0, tag)
	var next_st: String = str(entry.get("next", cur))
	_carry_submission(arena, slot, next_st, by_red)
	if clip == "":
		arena.bout_stats.completed(1 if by_red else 0, tag, cur)
		arena._enter_idle_state(next_st)
		return
	_start_transition(arena, slot, entry, clip, tag, by_red, previous_side)


static func _route_allowed(arena: GrapplingArena, entry: Dictionary, clip: String, by_red: bool) -> bool:
	## Both clips exist as A/B pairs and, under ADCC, the move is not a foul.
	var cur: String = arena.state_machine.current_state
	var next_st: String = str(entry.get("next", cur))
	var idle: String = arena.turtle_side.idle_for(next_st, GrapplingArena.idle_clip(next_st))
	if not arena._has_paired_clip(clip) or not arena._has_paired_clip(idle):
		arena.last_defense_msg = "Animation unavailable: %s -> %s (expected an A/B pair)." % [clip, idle]
		return false
	if arena.bout == null or arena.bout.adcc == null:
		return true
	var foul: String = str(entry.get("adcc_foul", ""))
	if foul.is_empty() and "slam" in str(entry.get("label", "")).to_lower():
		foul = "slam"
	var escaping: bool = cur.begins_with("SUBMIT_") and by_red != arena.submission_by_red
	if AdccScoring.legal(foul, escaping):
		return true
	arena.bout.adcc.report_foul(int(by_red), foul, escaping)
	return false


static func _pay_route(arena: GrapplingArena, slot: String, clip: String, tag: String, by_red: bool) -> bool:
	## The acting fighter pays the route's stamina, eroded by the original ratio.
	var cur: String = arena.state_machine.current_state
	var actor: GrapplingAttributes = arena.attributes_b if by_red else arena.attributes_a
	var pool: StaminaPool = arena.state_machine.stamina_b if by_red else arena.state_machine.stamina_a
	var cost: float = GrapplingEffort.transition_cost(
		actor, 5.0, tag, arena.attributes_a if by_red else arena.attributes_b
	)
	if cur.begins_with("SUBMIT_") and slot in ["escape", OriginalRoutes.COUNTER_SLOT]:
		cost = 0.0  # An exhausted defender must still be able to leave the hold.
	if pool.current < cost:
		if not by_red:
			arena.last_defense_msg = "Not enough stamina: %.1f; needs %.1f." % [pool.current, cost]
		return false
	var erosion: float = StaminaErosion.ratio_for(clip, cur)  # original wdat+0x28 ratio
	pool.apply_drain(cost, GrapplingEffort.max_stamina_drain_ratio(actor, erosion))
	return true


static func _carry_submission(arena: GrapplingArena, slot: String, next_st: String, by_red: bool) -> void:
	## A new hold starts (or chains) the chase; leaving a hold ends it.
	var cur: String = arena.state_machine.current_state
	var holding: bool = cur.begins_with("SUBMIT_")
	if slot.begins_with("sub") and next_st.begins_with("SUBMIT_"):
		var carry: float = 0.0
		if holding and arena.submission_minigame.active:
			var actor: GrapplingAttributes = arena.attributes_b if by_red else arena.attributes_a
			carry = maxf(arena.submission_minigame.meter, 0.0) * FighterTraits.chain_carry(actor)
		var origin: String = arena.contest.from_state if holding and arena.contest != null else cur
		if by_red and arena.opponent != null:
			arena.opponent.brain.start_hold(holding)
		begin_contest(arena, by_red, RouteTags.sub_kind(next_st), carry, origin)
	elif holding:
		if arena.contest != null and arena.submission_minigame.active:
			arena.contest.cancel()
		arena.bout_stats.chase_ended("cancelled")
		arena.submission_minigame.active = false


static func _start_transition(
	arena: GrapplingArena,
	slot: String, entry: Dictionary, clip: String, tag: String, by_red: bool, previous_side: int
) -> void:
	var cur: String = arena.state_machine.current_state
	var next_st: String = str(entry.get("next", cur))
	arena.is_transitioning = true
	arena.transition_frames = 0
	arena.transition_by_red = by_red
	arena.adcc_guard_pull = (
		IbjjfScoring.is_guard(next_st)
		and not cur.begins_with("GROUND_")
		and str(entry.get("then", "A")) == "B"
	)
	arena.transition_serial += 1
	arena.pending_state = next_st
	arena.pending_slot = slot
	arena.pending_tag = tag
	arena.pending_from = cur
	arena.pending_range_frames = 0
	arena._chain_after = clip
	arena._chain_clip = str(entry.get("finish", ""))
	arena.pending_route = {
		"clip": str(entry.get("answered_as", clip.trim_prefix(MirrorBaker.PREFIX))),
		"start_side": previous_side,
		"clip_side": previous_side if entry.has("answered_as") else (-1 if clip.begins_with(MirrorBaker.PREFIX) else 1),
		"actor_track": arena.actor_track(by_red),
	}
	var leaving: StagedHold = arena.ground.hold
	var shown: Dictionary = arena.ground.begin(cur, arena.actor_track(by_red), entry, clip, previous_side)
	arena.pending_route["shown"] = str(shown.get("clip", clip)).trim_prefix(MirrorBaker.PREFIX)
	arena.sprawl_wait = 0
	if cur == "NEUTRAL":
		arena.pending_range_frames = StandingRange.window_frames(
			StandingRange.quality(slot, entry, arena._fighter_distance_m())
		)
	# Entry tracks belong to whoever acts; Blue takes the other one when Red acts.
	var actor_track: String = str(entry.get("blue", "A"))
	var then_track: String = str(entry.get("then", "A"))
	arena._pending_track = GrapplingArena._other_track(then_track) if by_red else then_track
	var blue_plays: String = GrapplingArena._other_track(actor_track) if by_red else actor_track
	arena.pending_route["blue_plays"] = blue_plays
	if not shown.is_empty():
		HoldExit.play(arena, leaving, str(shown["clip"]), _play_take.bind(arena, shown, by_red))
		return
	if StandingEntry.has_entry(entry) and _has_entry_clip(arena, entry["entry"] as Dictionary):
		_play_standing_entry(arena, entry, by_red, blue_plays)
		return
	arena.settle_sec = float(entry.get("settle_sec", GrapplingArena.TRANSITION_BLEND_SEC))
	var blend: float = maxf(float(entry.get("blend_sec", GrapplingArena.TRANSITION_BLEND_SEC)), arena.ground.parting_sec)
	HoldExit.play(
		arena, leaving, clip, arena._play_paired_aligned.bind(clip, false, bool(entry.get("reverse", false)), blue_plays, blend)
	)


static func _play_take(arena: GrapplingArena, shown: Dictionary, by_red: bool) -> void:
	## A clip of UFC (mobile) in place of the route's own (UfcGround.begin).
	var actor_track: String = str(shown["blue"])
	arena.settle_sec = float(shown["settle"])
	arena._play_paired_aligned(
		str(shown["clip"]), false, false, GrapplingArena._other_track(actor_track) if by_red else actor_track, float(shown["blend"])
	)


static func _has_entry_clip(arena: GrapplingArena, solo: Dictionary) -> bool:
	return arena.fighter_a.has_clip(str(solo.get("clip", "")) + "_A")


static func _play_standing_entry(arena: GrapplingArena, route: Dictionary, by_red: bool, blue_plays: String) -> void:
	## The attacker plays the solo entry on track A while the defender keeps the
	## stance where he stands; the paired clip takes over at the junction frame.
	var solo: Dictionary = route["entry"]
	var attacker: FighterRig = arena.fighter_b if by_red else arena.fighter_a
	var defender: FighterRig = arena.fighter_a if by_red else arena.fighter_b
	var distance: float = arena._fighter_distance_m()
	var old_a: Array[Transform3D] = arena.fighter_a.snapshot_world_pose()
	var old_b: Array[Transform3D] = arena.fighter_b.snapshot_world_pose()
	var target_points: PackedVector3Array = arena._pair_landmarks()
	for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
		fighter.position = Vector3.ZERO
		fighter.rotation = Vector3.ZERO
	arena.active_clip = str(solo["clip"])
	arena._clip_track = "B" if by_red else "A"
	attacker.pose_clip_at(arena.active_clip + "_A", false, 0.0)
	defender.pose_clip_at(StandingEntry.DEFENDER_IDLE, true, 0.0)
	defender.position.z = distance - StandingEntry.DEFENDER_IDLE_GAP_M
	arena.grapple_anchor.global_transform = (
		GrapplingArena.PAIR_ALIGNMENT.fit(arena._pair_landmarks(), target_points) * arena.grapple_anchor.global_transform
	)
	attacker.crossfade_to(arena.active_clip + "_A", false, 0.0)
	defender.crossfade_to(StandingEntry.DEFENDER_IDLE, true, 0.0)
	arena.fighter_a.blend_from_world(old_a, GrapplingArena.TRANSITION_BLEND_SEC)
	arena.fighter_b.blend_from_world(old_b, GrapplingArena.TRANSITION_BLEND_SEC)
	arena._entry_route = route
	arena._entry_blue_track = blue_plays
	arena.standing_entry.begin(attacker, solo, distance)


static func finish_standing_entry(arena: GrapplingArena) -> void:
	## Junction frame: the paired clip starts from the pose the entry reached.
	arena.standing_entry.cancel()
	arena._play_paired_aligned(
		str(arena._entry_route.get("clip", "")),
		false,
		bool(arena._entry_route.get("reverse", false)),
		arena._entry_blue_track
	)


static func begin_contest(
	arena: GrapplingArena,
	by_red: bool, kind: String = RouteTags.SUB_ARM, carry: float = 0.0, origin: String = ""
) -> void:
	## The attacker's ratings and pool drive the chase; the player plays their side.
	## `carry`: meter kept from the previous hold (CHAIN ATTACKER); `origin`: the
	## position the first hold of the chain was locked from.
	arena.submission_by_red = by_red
	arena.bout_stats.chase_started(1 if by_red else 0, kind)
	var pools: Array = (
		[arena.state_machine.stamina_b, arena.state_machine.stamina_a]
		if by_red
		else [arena.state_machine.stamina_a, arena.state_machine.stamina_b]
	)
	arena.contest = SubmissionContest.new(
		arena.submission_minigame,
		arena.attributes_b if by_red else arena.attributes_a,
		arena.attributes_a if by_red else arena.attributes_b,
		pools[0],
		pools[1],
		kind
	)
	arena.contest.guided = arena.practice and arena.coach != null and not arena.coach.is_free()
	arena.contest.from_state = origin
	arena.contest.begin(false if by_red else not arena.train_submission_defense, carry)
	if arena.submission_cue != null:
		arena.submission_cue.play()


static func play_chained_finish(arena: GrapplingArena) -> bool:
	## A route's "finish" clip follows its "clip" in the same transition (the
	## double leg: FC000 legs caught and driven, then FC010 the finish). A
	## defended move plays another clip, so nothing chains after it.
	var finish: String = arena._chain_clip
	if finish == "" or arena.active_clip != arena._chain_after or not arena._has_paired_clip(finish):
		return false
	arena._chain_clip = ""
	if finish == DoubleLegFinish.DEFAULT_FINISH:
		finish = DoubleLegFinish.choose(arena)
	arena._play_paired_aligned(finish, false, false, arena._clip_track)
	return true


static func defender_escapes(arena: GrapplingArena) -> void:
	## 0x82e32af8: the defender who wins the chase plays his own escape
	## (L?031/030/032/070/072, often ending on top); the attacker's release
	## (○, L?040) is only the fallback when the hold has none.
	var defender_red: bool = not arena.submission_by_red
	var state: String = arena.state_machine.current_state
	var origin: String = arena.contest.from_state if arena.contest != null else ""
	var counter: Dictionary = arena.ground.escape_entry(state, origin, arena.turtle_side.side)
	if counter.is_empty():
		counter = OriginalRoutes.counter(state, arena.actor_track(defender_red), arena.ruleset)
	if not counter.is_empty():
		perform(arena, OriginalRoutes.COUNTER_SLOT, counter, defender_red)
	if not arena.is_transitioning:
		trigger(arena, "escape", arena.submission_by_red)


static func advance_submission(arena: GrapplingArena, delta: float) -> void:
	var in_hold: bool = arena.state_machine.current_state.begins_with("SUBMIT_") and not arena.is_transitioning
	if in_hold and arena.submission_minigame.active and arena.contest != null:
		KeyboardPad.hold_mouse()
		var result: String = arena.contest.advance(
			PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y), delta
		)
		var progress: float = clampf(arena.submission_minigame.meter / SubmissionOctagon.METER_LIMIT, 0.0, 1.0)
		arena.bout_stats.chase_tick(progress, delta)
		if result == "tapout":
			arena.bout_stats.chase_ended("tapout")
			ArenaBoutFlow.finish_submission(arena)
		elif result == "escape":
			arena.bout_stats.chase_ended("escape")
			defender_escapes(arena)
			arena.last_defense_msg = (
				"ESCAPE! %s escaped the submission." % ("You" if arena.submission_by_red else "Red")
			)
		else:
			arena.ground.advance_hold(arena, progress)
	if arena.submission_hud != null:
		var player_attacks: bool = arena.contest.player_is_attacker if arena.contest != null else true
		var ceremony_clear: bool = arena.ceremony == null or arena.ceremony.shows_submission_hud()
		arena.submission_hud.refresh(
			(in_hold or arena.bout_finished) and ceremony_clear,
			player_attacks,
			"TAPOUT" if arena.bout_finished else ""
		)
