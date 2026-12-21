class_name ArenaControls
extends RefCounted
## DualSense input of the blue fighter in GrapplingArena (ControlScheme):
## footwork, clinch steps, vertical RS flicks, R3, R2 blocks and the range
## checks of standing entries. Split from grappling_arena.gd (05/12/2026).


## RS deflection that turns an R2 block into a reversal.
const REVERSAL_STICK: float = 0.5


class FollowUp:
	var slot: String
	var expires: int
	var destination: String
	var track: String
	var transition: String
	var serial: int


static func poll(arena: GrapplingArena, delta: float) -> void:
	var submission_held: bool = Input.is_action_pressed("grapple_submission")
	var release_held: bool = Input.is_action_pressed("grapple_escape")
	var stand_up_held: bool = Input.is_action_pressed("grapple_stand_up")
	var submit: bool = submission_held and not arena.submission_button_held
	var release: bool = release_held and not arena.release_button_held
	var stand_up: bool = stand_up_held and not arena.stand_up_button_held
	arena.submission_button_held = submission_held
	arena.release_button_held = release_held
	arena.stand_up_button_held = stand_up_held
	if arena.bout_finished or arena.interval:
		return
	if arena.follow_up_ready:
		consume_follow_up(arena)
	var ls: Vector2 = PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y)
	var standing: bool = arena.state_machine.current_state == "NEUTRAL"
	if standing and not arena.is_transitioning:
		apply_footwork(arena, ls, delta)
		arena.active_clip = arena.fighter_a.current_clip().trim_suffix("_A")
	walk_clinch(arena, PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y))
	var rs: Vector2 = PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y)
	var flicked: bool = arena.stick_gesture.consume(
		rs, ls, arena.pending_state == "NEUTRAL" if arena.is_transitioning else standing, PadModifiers.l2_held()
	)
	if arena.is_transitioning:
		if Input.is_action_just_pressed("grapple_block"):
			_poll_block(arena, rs)
		elif PositionHold.blocks(
			PositionHold.pressed(), arena.pending_from, arena.transition_by_red, TransitionDefense.window_open(arena)
		):
			TransitionDefense.defend(arena)
		elif submit or release or stand_up or flicked:
			buffer_follow_up(arena, "escape" if release else "", rs if flicked else Vector2.ZERO, submit, rs, stand_up)
		if can_link(arena) and ChainWindow.reached(arena):
			# The move is settled (YATR 0xf4): land now, the buffered command
			# replaces the clip's settle into the idle.
			arena._on_fighter_a_clip_finished(arena.active_clip + "_" + arena._clip_track)
		return
	if arena.submission_minigame.active:
		_poll_hold(arena, submit, release, rs)
		return
	if stand_up:
		var state: String = arena.state_machine.current_state
		release = release or ControlScheme.can_stand_up(arena.routes_for(state), state)
	if release:
		arena._trigger_action("escape")
		return
	if PositionHold.holding(PositionHold.pressed(), arena.state_machine.current_state, false):
		_hold_position(arena, delta)
		return
	if _let_go(arena):
		return
	if submit:
		var state: String = arena.state_machine.current_state
		arena._trigger_action(_submission_slot(arena.routes_for(state), state, rs))
		return
	if flicked:
		flick_move(arena, rs)


static func _let_go(arena: GrapplingArena) -> bool:
	## R2 released: Blue goes back from his hold loop to the idle.
	return PositionHold.release(arena, false)


static func _hold_position(arena: GrapplingArena, delta: float) -> void:
	## R2 held on the ground: no move of his own (PositionHold).
	PositionHold.hold(arena, false, delta)


static func _poll_block(arena: GrapplingArena, rs: Vector2) -> void:
	# R2 defends only the red fighter's transitions; the CPU defends its own.
	# R2 with RS pushed reverses the move instead (0x82e62378 reads the RS flick).
	if (
		arena.transition_by_red
		and TransitionDefense.window_open(arena)
		and Input.is_action_just_pressed("grapple_block")
	):
		TransitionDefense.defend(arena, rs.length() >= REVERSAL_STICK)


static func _poll_hold(arena: GrapplingArena, submit: bool, release: bool, rs: Vector2) -> void:
	# RS steers the chase. Only the attacker may release or switch holds.
	if arena.contest == null or not arena.contest.player_is_attacker:
		return
	if release:
		arena._trigger_action("escape")
	elif submit:
		var state: String = arena.state_machine.current_state
		arena._trigger_action(_submission_slot(arena.routes_for(state), state, rs))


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
	var heading: Vector3 = anchor.global_basis.inverse() * toward
	heading.x *= arena.turtle_side.side
	var step: String = ClinchWalk.clip_for(GrapplingArena.idle_clip(state), arena.blue_track, heading)
	var clip: String = arena.turtle_side.oriented_finish(step)
	if not arena._has_paired_clip(clip):
		return
	arena._play_paired_aligned(clip, false, false, arena.blue_track)
	arena.clinch_walk.stepping = true


static func finish_clinch_step(arena: GrapplingArena) -> void:
	## Back to the grip, or straight into the next step while LS is held.
	arena.clinch_walk.stepping = false
	walk_clinch(arena, PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y))
	if not arena.clinch_walk.stepping:
		arena._enter_idle_state(arena.state_machine.current_state)


static func flick_move(arena: GrapplingArena, rs: Vector2) -> void:
	## Amateur flick on the selected modifier layer.
	var state: String = arena.state_machine.current_state
	var routes: Dictionary = arena.routes_for(state)
	var slot: String = flick_slot(routes, state, rs)
	if slot == "":
		return
	var command: int = int(routes[slot].get("original_cmd", 0))
	if command > 0:
		arena.input_buffer.push_command(command, arena.frame_counter)
	arena._trigger_action(slot)


static func flick_slot(routes: Dictionary, state: String, rs: Vector2) -> String:
	## Resolve a vertical gesture in the position and role where the move begins.
	var l2: bool = PadModifiers.l2_held()
	if absf(rs.y) <= absf(rs.x):
		return ""
	return ControlScheme.slot_for(
		ControlScheme.layout(routes, state),
		ControlScheme.layer_of(PadModifiers.l1_held(), l2),
		ControlScheme.UP if rs.y < 0.0 else ControlScheme.DOWN
	)


static func buffer_follow_up(
	arena: GrapplingArena, requested_slot: String, direction: Vector2,
	submit: bool = false, stick: Vector2 = Vector2.ZERO, stand_up: bool = false
) -> void:
	## Resolve the buffered gesture against the position reached by the transition.
	var state: String = arena.pending_state
	if state.is_empty() or state.begins_with("SUBMIT_"):
		return
	var track: String = "A" if state == "NEUTRAL" else arena._pending_track
	var routes: Dictionary = GrapplingArena._routes_for_track(state, track, arena.ruleset)
	var slot: String = requested_slot
	if slot.is_empty():
		if stand_up and ControlScheme.can_stand_up(routes, state):
			slot = "escape"
		elif submit:
			slot = _submission_slot(routes, state, stick)
		elif direction != Vector2.ZERO:
			slot = flick_slot(routes, state, direction)
	if not routes.has(slot):
		return
	var link: FollowUp = FollowUp.new()
	link.slot = slot
	link.expires = arena.frame_counter + arena.input_buffer.tolerance_frames
	link.destination = state
	link.track = track
	link.transition = arena.pending_slot
	link.serial = arena.transition_serial
	arena.follow_up = link


static func can_link(arena: GrapplingArena) -> bool:
	## Reject a stale request if a block, reversal or branching finish changed the landing.
	var link: FollowUp = arena.follow_up
	return (
		link != null and arena.frame_counter <= link.expires
		and link.serial == arena.transition_serial and link.transition == arena.pending_slot
		and link.destination == arena.pending_state
		and link.track == ("A" if arena.pending_state == "NEUTRAL" else arena._pending_track)
	)


static func consume_follow_up(arena: GrapplingArena) -> void:
	## The scoring tick saw the landing. Now blend from its last pose into the requested clip.
	var link: FollowUp = arena.follow_up
	arena.follow_up = null
	arena.follow_up_ready = false
	arena._trigger_action(link.slot)
	if not arena.is_transitioning:
		arena._enter_idle_state(arena.state_machine.current_state)


static func _submission_slot(routes: Dictionary, state: String, rs: Vector2) -> String:
	return ControlScheme.submission_slot(
		routes, state, ControlScheme.layer_of(PadModifiers.l1_held(), PadModifiers.l2_held()),
		rs.x > 0.6 and rs.x > absf(rs.y)
	)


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
