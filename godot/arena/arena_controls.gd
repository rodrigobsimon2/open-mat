class_name ArenaControls
extends RefCounted
## DualSense input of the blue fighter in GrapplingArena (ControlScheme):
## footwork, clinch steps, RS flicks, face buttons, R2 blocks and the range
## checks of standing entries. Split from grappling_arena.gd (05/12/2026).


## RS deflection that turns an R2 block into a reversal.
const REVERSAL_STICK: float = 0.5


static func poll(arena: GrapplingArena, delta: float) -> void:
	if arena.bout_finished or arena.interval:
		return
	var ls: Vector2 = PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y)
	var standing: bool = arena.state_machine.current_state == "NEUTRAL"
	if standing and not arena.is_transitioning:
		apply_footwork(arena, ls, delta)
		arena.active_clip = arena.fighter_a.current_clip().trim_suffix("_A")
	walk_clinch(arena, PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y))
	var rs: Vector2 = PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y)
	var flicked: bool = arena.stick_gesture.consume(
		rs, PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y), standing, PadModifiers.l2_held()
	)
	var face_slot: String = PadModifiers.submission_slot(arena._submission_buttons_held, true)
	if arena.is_transitioning:
		_poll_block(arena, rs)
		return
	if arena.submission_minigame.active:
		_poll_hold(arena, face_slot)
		return
	if Input.is_action_just_pressed("grapple_escape") and not arena.submission_by_red:
		arena._trigger_action("escape")
		return
	if face_slot != "":
		press_face(arena, face_slot, standing)
		return
	if flicked:
		flick_move(arena, rs, standing)


static func _poll_block(arena: GrapplingArena, rs: Vector2) -> void:
	# R2 defends only the red fighter's transitions; the CPU defends its own.
	# R2 with RS pushed reverses the move instead (0x82e62378 reads the RS flick).
	if (
		arena.transition_by_red
		and TransitionDefense.window_open(arena)
		and Input.is_action_just_pressed("grapple_block")
	):
		TransitionDefense.defend(arena, rs.length() >= REVERSAL_STICK)


static func _poll_hold(arena: GrapplingArena, face_slot: String) -> void:
	# RS steers the chase. Only the attacker may release or switch holds.
	if arena.contest == null or not arena.contest.player_is_attacker:
		return
	if face_slot.begins_with("sub") or face_slot == "escape":
		arena._trigger_action(face_slot)
	elif Input.is_action_just_pressed("grapple_escape"):
		arena._trigger_action("escape")


static func apply_footwork(arena: GrapplingArena, ls: Vector2, delta: float) -> void:
	arena.locomotion.advance(ls, delta, arena.fight_camera.global_basis)
	CageContact.constrain(arena.fighter_a, arena.fighter_b, arena.grapple_anchor, true)
	arena.stand_dist_m = arena._fighter_distance_m()


static func walk_clinch(arena: GrapplingArena, ls: Vector2) -> void:
	## LS in a grip starts one of the original's paired steps (ClinchWalk).
	var busy: bool = (
		arena.is_transitioning or arena.submission_minigame.active or arena.clinch_walk.stepping
	)
	var toward: Vector3 = ClinchWalk.heading(ls, arena.fight_camera.global_basis)
	var state: String = arena.state_machine.current_state
	if toward == Vector3.ZERO or not ClinchWalk.allowed(state, busy):
		return
	var anchor: Node3D = arena.grapple_anchor
	var ahead: Vector3 = anchor.global_position + toward * ClinchWalk.CLEARANCE_M
	if not OctagonBoundary.clamp_inside(ahead).is_equal_approx(ahead):
		return  # no room for a whole step: the pair stays inside the area
	var clip: String = ClinchWalk.clip_for(
		GrapplingArena.idle_clip(state), arena.blue_track, anchor.global_basis.inverse() * toward
	)
	if not arena._has_paired_clip(clip):
		return
	arena._play_paired_aligned(clip, false, false, arena.blue_track)
	arena.clinch_walk.stepping = true


static func finish_clinch_step(arena: GrapplingArena) -> void:
	## Back to the grip, or straight into the next step while LS is held.
	arena._enter_idle_state(arena.state_machine.current_state)
	walk_clinch(arena, PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y))


static func press_face(arena: GrapplingArena, face_slot: String, standing: bool) -> void:
	## L1 + face is a submission anywhere; alone, □ and △ only take the two
	## standing grips and ○ lets go (ControlScheme).
	if not face_slot.begins_with(PadModifiers.GRIP_PREFIX):
		arena._trigger_action(face_slot)
	elif standing:
		arena._trigger_action(face_slot.trim_prefix(PadModifiers.GRIP_PREFIX))


static func flick_move(arena: GrapplingArena, rs: Vector2, standing: bool) -> void:
	## RS moves the position, L2 + RS takes down, L1 + RS is the second page.
	var l2: bool = PadModifiers.l2_held()
	if standing and not (l2 and rs.y < -absf(rs.x)):
		return  # standing apart, RS only shoots (operator 03/12/2026)
	var state: String = arena.state_machine.current_state
	var slot: String = ControlScheme.slot_for(
		ControlScheme.layout(arena.routes_for(state), state),
		ControlScheme.TAKEDOWN if l2 else ControlScheme.MOVE,
		1 if PadModifiers.l1_held() else 0,  # L1 + L2 + RS: second takedown page
		ControlScheme.quantize(rs)
	)
	if slot == "":
		return
	arena.input_buffer.push_command(
		OriginalRoutes.flick_command(rs, PadModifiers.l1_held(), l2, false), arena.frame_counter
	)
	arena._trigger_action(slot, rs)


static func submission_slot(arena: GrapplingArena) -> String:
	return PadModifiers.submission_slot(arena._submission_buttons_held)


static func entry_in_range(arena: GrapplingArena, slot: String, entry: Dictionary) -> bool:
	## Pure range check shared by the player and the CPU.
	var distance: float = arena._fighter_distance_m()
	return (
		distance <= StandingRange.reach(slot, entry)
		and distance >= float(entry.get("min_range_m", 0.0))
	)


static func explain_range(arena: GrapplingArena, slot: String, entry: Dictionary) -> bool:
	## Shots reach farther; the kani basami also needs space to dive (min_range_m).
	var distance: float = arena._fighter_distance_m()
	var reach: float = StandingRange.reach(slot, entry)
	var minimum: float = float(entry.get("min_range_m", 0.0))
	if distance > reach:
		arena.last_defense_msg = (
			"Out of range (%.2f m > %.2f m) — close the distance with the Left Stick (LS)!"
			% [distance, reach]
		)
		return false
	if distance < minimum:
		arena.last_defense_msg = (
			"Too close (%.2f m < %.2f m) — back off with the LS to make space."
			% [distance, minimum]
		)
		return false
	return true
