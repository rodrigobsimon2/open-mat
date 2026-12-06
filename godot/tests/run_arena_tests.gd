extends SceneTree
## Exercises the real scene and imported paired clips without visual approval.

var _arena: GrapplingArena
var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_all_routes()
	_test_guard_pull_bottom_roles()
	_test_mirrored_sweep_keeps_side()
	_test_kani_basami_needs_space()
	_test_standing_entries()
	_test_stale_completion()
	_test_missing_partner_clip()
	_test_missing_destination_idle()
	_test_duplicate_action()
	_test_rejected_turtle_side()
	_test_defense_paths()
	_test_walking_gesture()
	_test_shot_range()
	_test_planar_alignment()
	_test_shared_grounding()
	_test_north_south_roundtrip()
	_test_keyboard_cannot_control_fighter()
	_test_submission_face_buttons()
	_test_mount_submission_inputs()
	_test_submission_entry_and_fatigue()
	_test_submission_escape_at_zero_stamina()
	_test_submission_escape_without_counter()
	await _test_submission_tapout_and_reset()
	_test_submission_controller_and_training()
	_test_grappling_stamina_limits()
	_test_controller_only_bindings()
	_test_empty_stadium()
	_test_practice_controls()
	_test_real_camera_framing()
	_arena.free()
	print("Godot arena tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


func _reset_position(state: String, blue: String = "A") -> void:
	_arena.turtle_side.side = 1
	_arena.blue_track = blue
	_arena.grapple_anchor.position = Vector3.ZERO
	_arena.grapple_anchor.rotation = Vector3.ZERO
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena.pending_state = ""
	_arena.pending_slot = ""
	_arena.state_machine.stamina_a = StaminaPool.new()
	_arena.state_machine.stamina_b = StaminaPool.new()
	_arena.submission_minigame.active = false
	_arena._enter_idle_state(state)
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	var idle: String = GrapplingArena.idle_clip(state)
	_arena.fighter_a.pose_clip_at(idle + "_" + blue, true, 0.0)
	_arena.fighter_b.pose_clip_at(idle + "_" + GrapplingArena._other_track(blue), true, 0.0)


func _test_all_routes() -> void:
	for state: String in GrapplingArena.STATE_TRANSITIONS:
		var routes: Dictionary = GrapplingArena.STATE_TRANSITIONS[state]
		for slot: String in routes:
			_check_route(state, slot, routes[slot])
	for state: String in GrapplingArena.BOTTOM_TRANSITIONS:
		var bottom: Dictionary = GrapplingArena.BOTTOM_TRANSITIONS[state]
		for slot: String in bottom:
			_check_route(state, slot, bottom[slot], "B")


func _handedness() -> float:
	## Sign of the top fighter's side relative to the bottom fighter's spine.
	var blue_top: bool = _arena.fighter_a.get_pelvis_world_position().y > _arena.fighter_b.get_pelvis_world_position().y
	var top: FighterRig = _arena.fighter_a if blue_top else _arena.fighter_b
	var bottom: FighterRig = _arena.fighter_b if blue_top else _arena.fighter_a
	var pelvis: Vector3 = bottom.get_pelvis_world_position()
	var spine: Vector3 = bottom.get_head_world_position() - pelvis
	var offset: Vector3 = top.get_pelvis_world_position() - pelvis
	return signf(spine.x * offset.z - spine.z * offset.x)


func _test_mirrored_sweep_keeps_side() -> void:
	## HB227 mirrors HB226; side control must stay on the sweep's side.
	_reset_position("GROUND_OPENGUARDCLINCH", "B")
	var length: float = _arena.fighter_a.anim_player.get_animation("HB227_00_B").length
	_arena.fighter_a.pose_clip_at("HB227_00_B", false, length)
	_arena.fighter_b.pose_clip_at("HB227_00_A", false, length)
	var sweep_side: float = _handedness()
	_reset_position("GROUND_OPENGUARDCLINCH", "B")
	_arena._trigger_action("major")
	_complete_route("HB227_00", "GROUND_SIDECTRL")
	_expect(_arena.fighter_a.current_clip() == "mirror/HG000_00_A", "left sweep enters mirrored side control")
	_arena.fighter_a.advance_pose(1.0)
	_arena.fighter_b.advance_pose(1.0)
	_expect(_handedness() == sweep_side, "side control keeps the sweep side")
	_arena._trigger_action("sub")
	_expect(_arena.active_clip == "mirror/HG250_00", "kimura from mirrored side control is mirrored")
	_complete_route("mirror/HG250_00", "SUBMIT_KIMURA_SIDE")
	_expect(_arena.fighter_a.current_clip() == "mirror/LL000_00_A", "mirrored kimura hold")
	ArenaBoutFlow.finish_submission(_arena)
	_expect(_arena.active_clip == "mirror/LL020_00", "mirrored kimura tapout")
	_arena.bout_finished = false
	_reset_position("GROUND_OPENGUARDCLINCH", "B")
	_arena._trigger_action("major")
	_complete_route("HB227_00", "GROUND_SIDECTRL")
	_arena._trigger_action("major")
	_complete_route("mirror/HG203_00", "GROUND_MOUNT")
	# Since runtime mirroring the mount stays on the sweep side (no cut, operator 24/11/2026).
	_expect(_arena.turtle_side.side == -1 and _arena.fighter_a.current_clip() == "mirror/HJ000_00_A", "mount keeps the mirrored side")


func _test_kani_basami_needs_space() -> void:
	for case: Array in [[-0.15, false], [0.4, true], [0.95, false]]:
		_reset_position("NEUTRAL")
		_arena.fighter_b.position = Vector3(0.0, 0.0, float(case[0]))
		var distance: float = _arena._fighter_distance_m()
		_arena._trigger_action("sub_alt")
		_expect(_arena.is_transitioning == bool(case[1]), "kani basami at %.2f m accepted=%s" % [distance, case[1]])
	_expect(_arena.active_clip != "59000_00" or _arena.is_transitioning, "rejection keeps the stance")


func _test_guard_pull_bottom_roles() -> void:
	## After pulling guard Blue is underneath; top routes must not leak.
	_reset_position("CLINCH_L_SCT")
	_arena._trigger_action("pull")
	_complete_route("10600_00", "GROUND_OPENGUARDCLINCH")
	_expect(_arena.blue_track == "B", "guard pull leaves Blue underneath")
	var blue_pelvis: float = _arena.fighter_a.get_pelvis_world_position().y
	var red_pelvis: float = _arena.fighter_b.get_pelvis_world_position().y
	_expect(blue_pelvis + 0.15 < red_pelvis, "Blue pelvis below Red after pulling guard (%.2f vs %.2f)" % [blue_pelvis, red_pelvis])
	_expect(not _arena.routes_for("GROUND_OPENGUARDCLINCH").has("escape"), "bottom fighter cannot use top posture routes")
	_arena._trigger_action("minor")
	_complete_route("HB226_00", "GROUND_SIDECTRL")
	_expect(_arena.blue_track == "A", "sweep puts Blue back on top")
	_expect(_arena.fighter_a.get_pelvis_world_position().y > _arena.fighter_b.get_pelvis_world_position().y, "Blue on top after sweep")


func _check_route(state: String, slot: String, route: Dictionary, blue: String = "A") -> void:
	_reset_position(state, blue)
	if route.has("min_range_m"):
		_arena.fighter_b.position.z = float(route["min_range_m"]) - 0.9
	_arena._trigger_action(slot)
	_expect(_arena.is_transitioning, "%s/%s starts" % [state, slot])
	_run_standing_entry()
	var clip: String = str(route["clip"])
	var track: String = str(route.get("blue", "A"))
	_expect(_arena.fighter_a.current_clip() == clip + "_" + track, "%s Blue plays track %s" % [clip, track])
	_expect(_arena.fighter_b.current_clip() == clip + "_" + GrapplingArena._other_track(track), "%s Red plays other track" % clip)
	if route.has("finish"):
		# Two paired clips in one transition: play the first to its end.
		var first: float = _arena.fighter_a.anim_player.current_animation_length + 0.01
		_arena.fighter_b.advance_pose(first)
		_arena.fighter_a.advance_pose(first)
		clip = str(route["finish"])
	_complete_route(clip, str(route["next"]))
	_expect(_arena.blue_track == str(route.get("then", "A")), "%s leaves Blue on track %s" % [clip, route.get("then", "A")])


func _finish_double_leg() -> void:
	## FC000 (legs caught) chains into FC010 (the finish), then the closed guard.
	_expect(_arena.active_clip == "FC000_00", "the shot hands over to the legs-caught clip, not the waist lift")
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	_arena.fighter_b.advance_pose(duration + 0.01)
	_arena.fighter_a.advance_pose(duration + 0.01)
	_expect(_arena.active_clip == "FC010_00" and _arena.is_transitioning, "the drive chains into the finish in the same transition (%s)" % _arena.active_clip)
	_complete_route("FC010_00", "GROUND_OPENGUARDCLINCH")
	_expect(DoubleLegFinish.pick(0.9, 0.3) == ["FC013_00", "GROUND_SIDECTRL"], "a clean shot lands in side control")
	_expect(DoubleLegFinish.pick(0.3, 0.6) == ["FC011_00", "GROUND_HALFGUARDCLINCH"], "a scrambled shot lands in half guard")
	_expect(DoubleLegFinish.pick(0.5, 0.5)[0] == "FC010_00", "an even shot lands in the closed guard")


func _complete_route(clip: String, destination: String) -> void:
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	_arena.fighter_b.advance_pose(duration + 0.01)
	_arena.fighter_a.advance_pose(duration + 0.01)
	_expect(not _arena.is_transitioning, "%s completes via animation signal" % clip)
	_expect(_arena.state_machine.current_state == destination, "%s reaches destination" % clip)
	var idle: String = _arena.turtle_side.idle_for(destination, GrapplingArena.idle_clip(destination))
	var blue: String = _arena.blue_track
	_expect(_arena.fighter_a.current_clip() == idle + "_" + blue, "%s enters idle as Blue %s" % [clip, blue])
	_expect(_arena.fighter_b.current_clip() == idle + "_" + GrapplingArena._other_track(blue), "%s enters idle as Red" % clip)


func _test_stale_completion() -> void:
	_reset_position("GROUND_SIDECTRL")
	_arena._trigger_action("major")
	_arena._on_fighter_a_clip_finished("HG200_00_A")
	_expect(_arena.is_transitioning, "stale completion keeps current transition running")
	_expect(_arena.state_machine.current_state == "GROUND_SIDECTRL", "stale completion preserves state")
	_arena._on_fighter_a_clip_finished("HG203_00_A")
	_expect(_arena.state_machine.current_state == "GROUND_MOUNT", "active completion commits destination")


func _test_missing_partner_clip() -> void:
	_reset_position("GROUND_SIDECTRL")
	var player: AnimationPlayer = _arena.fighter_b.anim_player
	var library: AnimationLibrary = player.get_animation_library("")
	var saved: Animation = library.get_animation("HG250_00_B")
	library.remove_animation("HG250_00_B")
	var stamina_before: float = _arena.state_machine.stamina_a.current
	_arena._trigger_action("sub")
	_expect(not _arena.is_transitioning, "missing B clip rejects transition")
	_expect(_arena.state_machine.stamina_a.current == stamina_before, "rejected action costs no stamina")
	_expect(not _arena.submission_minigame.active, "rejected action does not start submission")
	_expect(_arena.fighter_a.current_clip() == "HG000_00_A", "rejected action preserves A idle")
	library.add_animation("HG250_00_B", saved)


func _test_missing_destination_idle() -> void:
	_reset_position("GROUND_SIDECTRL")
	var library: AnimationLibrary = _arena.fighter_a.anim_player.get_animation_library("")
	var saved: Animation = library.get_animation("HJ000_00_A")
	library.remove_animation("HJ000_00_A")
	_arena._trigger_action("major")
	_expect(not _arena.is_transitioning, "missing destination idle rejects action")
	_expect(_arena.state_machine.stamina_a.current == 100.0, "missing idle costs no stamina")
	_expect(_arena.fighter_a.current_clip() == "HG000_00_A", "missing idle preserves source pose")
	library.add_animation("HJ000_00_A", saved)


func _test_duplicate_action() -> void:
	_reset_position("GROUND_SIDECTRL")
	_arena._trigger_action("major")
	var stamina_before: float = _arena.state_machine.stamina_a.current
	_arena._trigger_action("sub")
	_expect(_arena.pending_state == "GROUND_MOUNT", "duplicate action preserves destination")
	_expect(_arena.active_clip == "HG203_00", "duplicate action preserves clip")
	_expect(_arena.state_machine.stamina_a.current == stamina_before, "duplicate action costs no stamina")


func _test_defense_paths() -> void:
	_reset_position("NEUTRAL")
	_arena._trigger_action("takedown")
	TransitionDefense.defend(_arena)
	_expect(_arena.active_clip == "MC101_00" and not _arena.standing_entry.active(), "takedown defense plays sprawl")
	_arena._on_fighter_a_clip_finished("FC000_00_A")
	_expect(_arena.is_transitioning, "interrupted takedown cannot finish sprawl")
	_complete_route("MC101_00", "GROUND_SPRAWLNORMAL")
	_reset_position("GROUND_SIDECTRL")
	_arena._trigger_action("major")
	var block: String = str(TransitionDefense.measured(_arena).get("block", ""))
	TransitionDefense.defend(_arena)
	# The original's paired block (_01) plays back into the start (0x82dc9680).
	_expect(block != "" and _arena.active_clip.ends_with(block) and _arena.pending_slot == "block", "ground defense plays the paired block %s" % block)
	_expect(not TransitionDefense.window_open(_arena), "the block cannot be blocked")
	_complete_route(_arena.active_clip, "GROUND_SIDECTRL")
	_expect(_arena.blue_track == "A", "ground defense keeps Blue on top")
	_test_reversal()


func _test_reversal() -> void:
	## R2 + RS early in the window: the defender plays _02 and ends where it measured.
	_reset_position("GROUND_SIDECTRL")
	_arena._trigger_action("major")
	var answer: Dictionary = TransitionDefense.measured(_arena)
	_arena.transition_frames = 5
	_expect(TransitionDefense.reversal_open(_arena), "the reversal window is open early")
	TransitionDefense.defend(_arena, true)
	_expect(_arena.pending_slot == "reversal" and _arena.transition_by_red, "Red takes the transition over")
	_expect(_arena.active_clip.ends_with(str(answer["reverse"])), "the reversal plays %s" % answer["reverse"])
	_complete_route(_arena.active_clip, str(answer["reverse_next"]))
	_expect(_arena.blue_track == str(answer["reverse_then"]), "Blue ends on the measured track %s" % answer["reverse_then"])
	_reset_position("GROUND_SIDECTRL")
	_arena._trigger_action("major")
	_arena.transition_frames = TransitionDefense.window_frames(_arena)
	TransitionDefense.defend(_arena, true)
	_expect(_arena.pending_slot == "block", "late R2 + RS only blocks")


func _test_walking_gesture() -> void:
	var gesture: StickGesture = StickGesture.new()
	_expect(not gesture.consume(Vector2.ZERO, Vector2.ZERO, true), "rest arms without action")
	_expect(not gesture.consume(Vector2.RIGHT, Vector2.UP, true), "walking suppresses collar tie")
	_expect(not gesture.consume(Vector2.RIGHT, Vector2.ZERO, true), "walking cannot leave a queued grapple")
	gesture.consume(Vector2.ZERO, Vector2.ZERO, true)
	_expect(gesture.consume(Vector2.RIGHT, Vector2.ZERO, true), "fresh RS flick starts deliberate grapple")
	_expect(not gesture.consume(Vector2.RIGHT, Vector2.ZERO, true), "held stick cannot repeat action")
	gesture.consume(Vector2.ZERO, Vector2.ZERO, false)
	_expect(gesture.consume(Vector2.RIGHT, Vector2.UP, false), "ground transitions remain available")
	var shot: StickGesture = StickGesture.new()
	_expect(not shot.consume(Vector2.ZERO, Vector2.UP, true, true), "L2 held while walking arms the shot")
	_expect(shot.consume(Vector2.UP, Vector2.UP, true, true), "L2+RS double leg fires while stepping in")
	_expect(not shot.consume(Vector2.ZERO, Vector2.UP, true, false), "releasing L2 while walking disarms again")
	_expect(not shot.consume(Vector2.UP, Vector2.UP, true, false), "plain RS while walking stays suppressed")


func _test_shot_range() -> void:
	## Double leg (40000, FC000, FC010) starts from 1.80 m; collar tie still needs clinch range.
	_reset_position("NEUTRAL")
	_arena.fighter_b.position = Vector3(0.0, 0.0, 0.6)
	var distance: float = _arena._fighter_distance_m()
	_expect(distance > GrapplingArena.CLINCH_RANGE_M and distance < GrapplingArena.SHOT_RANGE_M, "fixture between clinch and shot range, got %.2f" % distance)
	_arena._trigger_action("minor")
	_expect(not _arena.is_transitioning, "collar tie rejected outside clinch range")
	_arena._trigger_action("takedown")
	_expect(_arena.is_transitioning and _arena.active_clip == "40000_00", "double leg shot accepted at %.2f m" % distance)
	_run_standing_entry()
	_finish_double_leg()
	_reset_position("NEUTRAL")
	_arena.fighter_b.position = Vector3(0.0, 0.0, -0.12)
	_arena._trigger_action("takedown")
	_expect(not _arena.is_transitioning, "no room to shoot from inside the clinch")


func _run_standing_entry() -> void:
	## Plays the solo entry to its junction frame, as _physics_process does.
	var guard: int = 0
	while _arena.standing_entry.active() and guard < 200:
		guard += 1
		_arena.fighter_b.advance_pose(1.0 / 60.0)
		_arena.fighter_a.advance_pose(1.0 / 60.0)
		if _arena.standing_entry.advance():
			_arena._finish_standing_entry()


func _test_standing_entries() -> void:
	## The shot and the kani basami start standing (operator 03/12/2026: both
	## looked cut) and reach the paired clip's first frame from any range.
	_expect(is_equal_approx(StandingEntry.slide_for(1.6, 1.3), 0.3), "the attacker covers the extra ground")
	for case: Array in [["takedown", "40000_00", "FC000_00", 0.2], ["takedown", "40000_00", "FC000_00", 0.7], ["sub_alt", "59000_10", "59000_00", 0.5]]:
		_reset_position("NEUTRAL")
		_arena.fighter_b.position = Vector3(0.0, 0.0, float(case[3]))
		var defender_start: Vector3 = _arena.fighter_b.get_pelvis_world_position()
		_arena._trigger_action(str(case[0]))
		_expect(_arena.active_clip == case[1] and _arena.standing_entry.active(), "%s starts with the solo entry %s" % [case[0], case[1]])
		_expect(_arena.fighter_a.current_clip() == str(case[1]) + "_A", "the attacker plays the entry")
		_expect(_arena.fighter_b.current_clip() == StandingEntry.DEFENDER_IDLE, "the defender keeps the stance")
		_expect(_arena.fighter_a.get_pelvis_world_position().y > 0.7 and _arena.fighter_b.get_pelvis_world_position().y > 0.7, "both start on their feet")
		_expect(_arena.fighter_b.get_pelvis_world_position().distance_to(defender_start) < 0.05, "the defender does not slide when the entry starts")
		_run_standing_entry()
		_expect(_arena.active_clip == case[2] and _arena.is_transitioning, "%s hands over to %s" % [case[1], case[2]])
		var gap: float = _arena._fighter_distance_m()
		_arena.fighter_a.pose_blend.duration = 0.0
		_arena.fighter_b.pose_blend.duration = 0.0
		_arena.fighter_a.advance_pose(0.0)
		_arena.fighter_b.advance_pose(0.0)
		_expect(absf(_arena._fighter_distance_m() - gap) < 0.12, "%s: the pair is already at the paired clip's distance (%.2f -> %.2f m)" % [case[1], gap, _arena._fighter_distance_m()])
	_reset_position("NEUTRAL")
	_arena._trigger_action("takedown", true)
	_expect(_arena.fighter_b.current_clip() == "40000_00_A" and _arena.fighter_a.current_clip() == StandingEntry.DEFENDER_IDLE, "Red shoots with the same entry")
	TransitionDefense.defend(_arena)
	_expect(not _arena.standing_entry.active() and _arena.active_clip == "MC101_00", "a sprawl interrupts the entry")


func _test_planar_alignment() -> void:
	var source: PackedVector3Array = PackedVector3Array([Vector3(1, 0, 0), Vector3(0, 1, 2), Vector3(-1, 0, 0)])
	var expected: Transform3D = Transform3D(Basis(Vector3.UP, 2.8), Vector3(3, 0, -4))
	var target: PackedVector3Array = PackedVector3Array()
	for point: Vector3 in source:
		target.append(expected * point)
	var fit: Transform3D = _arena.PAIR_ALIGNMENT.fit(source, target)
	for index: int in range(source.size()):
		_expect((fit * source[index]).distance_to(target[index]) < 0.0001, "pair fit recovers translation and large yaw")
	_expect(_arena.PAIR_ALIGNMENT.centroid(source).is_equal_approx(Vector3(0, 1.0 / 3.0, 2.0 / 3.0)), "landmark centroid")


func _test_shared_grounding() -> void:
	for state: String in GrapplingArena.STATE_IDLE_CLIPS:
		_reset_position(state)
		var relative_before: Vector3 = _arena.fighter_b.get_pelvis_world_position() - _arena.fighter_a.get_pelvis_world_position()
		_arena.grapple_anchor.position.y = 0.5
		_arena._clamp_fighters_above_tatame()
		var lowest: float = minf(_arena.fighter_a.get_min_contact_world_y(), _arena.fighter_b.get_min_contact_world_y())
		_expect(absf(lowest - 0.002) < 0.001, "%s rests on mat using skin-radius probes" % state)
		var relative_after: Vector3 = _arena.fighter_b.get_pelvis_world_position() - _arena.fighter_a.get_pelvis_world_position()
		_expect(relative_after.distance_to(relative_before) < 0.001, "%s preserves paired height" % state)
		var anchor_y: float = _arena.grapple_anchor.position.y
		_arena._clamp_fighters_above_tatame()
		_expect(absf(_arena.grapple_anchor.position.y - anchor_y) < 0.001, "%s grounding is stable" % state)


func _test_north_south_roundtrip() -> void:
	_reset_position("GROUND_SIDECTRL")
	for _cycle: int in range(3):
		_run_sampled_action("minor")
		_expect(_arena.state_machine.current_state == "GROUND_NORTHSOUTHNORMAL", "side control reaches north-south")
		_run_sampled_action("minor")
		_expect(_arena.state_machine.current_state == "GROUND_SIDECTRL", "north-south returns to side control")


func _run_sampled_action(slot: String) -> void:
	var previous: PackedVector3Array = _arena._pair_landmarks()
	_arena._trigger_action(slot)
	var started: PackedVector3Array = _arena._pair_landmarks()
	for index: int in range(previous.size()):
		_expect(previous[index].distance_to(started[index]) < 0.001, "clip start preserves world pose")
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	var largest_step: float = 0.0
	for _frame: int in range(ceili((duration + 0.5) * 60.0)):
		var before: PackedVector3Array = _arena._pair_landmarks()
		_arena.fighter_b.advance_pose(1.0 / 60.0)
		_arena.fighter_a.advance_pose(1.0 / 60.0)
		_arena._clamp_fighters_above_tatame()
		var after: PackedVector3Array = _arena._pair_landmarks()
		for index: int in range(before.size()):
			largest_step = maxf(largest_step, before[index].distance_to(after[index]))
	_expect(largest_step < 0.15, "paired transitions avoid per-frame torso teleports (%.3f m)" % largest_step)


func _test_keyboard_cannot_control_fighter() -> void:
	_reset_position("NEUTRAL")
	var key: InputEventKey = InputEventKey.new()
	key.physical_keycode = KEY_W
	key.keycode = KEY_W
	key.pressed = true
	Input.parse_input_event(key)
	Input.flush_buffered_events()
	ArenaControls.poll(_arena, 0.1)
	_expect(_arena.stand_dist_m == 1.0, "keyboard cannot move fighter")
	_expect(_arena.active_clip == "AA000_00", "keyboard cannot select footwork")
	_expect(not _arena.is_transitioning, "keyboard cannot attempt collar tie")
	var released: InputEventKey = key.duplicate() as InputEventKey
	released.pressed = false
	Input.parse_input_event(released)
	Input.flush_buffered_events()
	ArenaControls.poll(_arena, 0.1)
	_expect(_arena.active_clip == "AA000_00", "release returns to standing idle")
	ArenaControls.apply_footwork(_arena, Vector2.DOWN, 10.0)
	_expect(_arena.stand_dist_m > 2.60, "retreat is free across arena rather than tethered to opponent")
	ArenaControls.apply_footwork(_arena, Vector2.UP, 10.0)
	_expect(_arena.stand_dist_m >= _arena.MIN_BODY_SEPARATION_M - 0.01, "approach cannot overlap bodies")


func _test_submission_face_buttons() -> void:
	var names: PackedStringArray = ["cross", "triangle", "circle", "square"]
	var buttons: PackedInt32Array = [JOY_BUTTON_A, JOY_BUTTON_Y, JOY_BUTTON_B, JOY_BUTTON_X]
	var slots: PackedStringArray = ["sub", "sub_alt", "sub_third", "sub_fourth"]
	for index: int in range(names.size()):
		var action: String = "submission_" + names[index]
		var event: InputEventJoypadButton = InputMap.action_get_events(action)[0] as InputEventJoypadButton
		_expect(event.button_index == buttons[index], "%s maps to correct DualSense button" % action)
		_set_test_action(action)
		_expect(ArenaControls.submission_slot(_arena) == "", "face button alone cannot start submission")
		_set_test_action(action, false)
		_set_test_action("grapple_major_mod")
		_set_test_action(action)
		_expect(ArenaControls.submission_slot(_arena) == slots[index], "%s selects independent submission slot" % action)
		_expect(ArenaControls.submission_slot(_arena) == "", "holding face button cannot repeat submission")
		_set_test_action(action, false)
		_set_test_action("grapple_major_mod", false)
	_expect(not InputMap.has_action("grapple_submission"), "R3 submission binding removed")


func _test_mount_submission_inputs() -> void:
	var actions: PackedStringArray = ["submission_cross", "submission_triangle"]
	var targets: PackedStringArray = ["SUBMIT_KATAGATAME_MOUNT", "SUBMIT_ARMBAR_MOUNT"]
	for index: int in range(actions.size()):
		_reset_position("GROUND_MOUNT")
		_set_test_action("grapple_major_mod")
		_set_test_action(actions[index])
		ArenaControls.poll(_arena, 1.0 / 60.0)
		_expect(_arena.pending_state == targets[index], "L1 + face button starts intended mount submission")
		_expect(_arena.submission_minigame.active, "face-button submission initializes minigame")
		_set_test_action(actions[index], false)
		_set_test_action("grapple_major_mod", false)
	_reset_position("GROUND_MOUNT")
	ArenaHud.refresh(_arena)
	_expect("L1 + ✕" in ArenaStatusText.moves(_arena), "HUD shows primary submission chord")
	_expect("L1 + △" in ArenaStatusText.moves(_arena), "HUD shows alternate submission chord")


func _set_test_action(action: String, pressed: bool = true) -> void:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = pressed
	Input.parse_input_event(event)
	Input.flush_buffered_events()
	if not pressed:
		ArenaControls.submission_slot(_arena)


func _enter_submission_hold() -> void:
	_reset_position("GROUND_MOUNT")
	_arena._trigger_action("sub")
	_complete_route("HJ250_00", "SUBMIT_KATAGATAME_MOUNT")


func _test_submission_entry_and_fatigue() -> void:
	_reset_position("GROUND_MOUNT")
	_arena._trigger_action("sub")
	_arena._advance_submission(0.5)
	_expect(_arena.submission_minigame.elapsed_seconds == 0.0, "entry animation suspends chase timer")
	_complete_route("HJ250_00", "SUBMIT_KATAGATAME_MOUNT")
	var stamina: float = _arena.state_machine.stamina_a.current
	_arena._physics_process(1.0 / 60.0)
	_expect(_arena.submission_minigame.elapsed_seconds > 0.0, "hold advances real contest")
	_expect(_arena.state_machine.stamina_a.current < stamina, "holding submission drains without simultaneous regeneration")
	_expect(_arena.submission_hud.visible, "octagon displayed during hold")
	_expect("Força" not in ArenaStatusText.moves(_arena) and "Cardio" not in ArenaStatusText.moves(_arena), "gameplay HUD hides ratings")
	_arena._trigger_action("escape")
	_expect(not _arena.submission_minigame.active, "voluntary release stops chase")


func _test_submission_escape_at_zero_stamina() -> void:
	_enter_submission_hold()
	_arena.state_machine.stamina_a.current = 0.0
	_arena.state_machine.stamina_b.current = 0.0
	_arena.submission_minigame.defense_total = 99.9  # meter = int(attack - defense totals)
	_arena.submission_minigame.defender_angle_deg = fposmod(_arena.submission_minigame.attacker_angle_deg + 180.0, 360.0)
	_arena._advance_submission(0.1)
	# The defender's own escape of the original (0x82e32af8), not the attacker's release.
	_expect(_arena.is_transitioning and _arena.pending_slot == OriginalRoutes.COUNTER_SLOT, "automatic escape animates even with no stamina")
	_expect(not _arena.submission_minigame.active, "escape stops pressure")
	_complete_route("LC031_00", "GROUND_HALFGUARD")
	_expect(not _arena.bout_finished, "escape continues bout")


func _test_submission_escape_without_counter() -> void:
	## Leg locks have no original L?03x/07x: the attacker's release plays instead.
	_reset_position("SUBMIT_KNEEBAR")
	_arena.submission_by_red = false
	_expect(OriginalRoutes.counter("SUBMIT_KNEEBAR", _arena.actor_track(true)).is_empty(), "the kneebar has no defender escape")
	ArenaActions.defender_escapes(_arena)
	_expect(_arena.is_transitioning and _arena.pending_slot == "escape" and not _arena.transition_by_red, "the attacker lets go instead")


func _test_submission_tapout_and_reset() -> void:
	_enter_submission_hold()
	_arena.submission_minigame.attack_total = 99.9  # meter = int(attack - defense totals)
	_arena.submission_minigame.attacker_angle_deg = 0.0
	_arena.submission_minigame.defender_angle_deg = 0.0
	_arena._advance_submission(0.1)
	_expect(_arena.bout_finished, "tapout ends bout")
	_expect("TAPOUT" in _arena.submission_hud.state_tag.text, "tapout displayed")
	await process_frame
	_expect(_arena.submission_hud.progress.value == 200.0, "meter reaches tapout endpoint")
	_arena._trigger_action("escape")
	_expect(not _arena.is_transitioning, "finished bout cannot start new actions")
	_arena.reset_bout()
	_expect(_arena.state_machine.current_state == "NEUTRAL", "reset returns to standing")
	_expect(not _arena.bout_finished and not _arena.submission_minigame.active, "reset clears terminal state")
	_expect(is_equal_approx(_arena.state_machine.stamina_a.current, _arena.attributes_a.stamina_capacity()), "reset uses fighter cardio capacity")


func _test_submission_controller_and_training() -> void:
	_enter_submission_hold()
	var key: InputEventKey = InputEventKey.new()
	key.keycode = KEY_UP
	key.physical_keycode = KEY_UP
	key.pressed = true
	Input.parse_input_event(key)
	Input.flush_buffered_events()
	_arena._advance_submission(0.1)
	_expect(_arena.submission_minigame.attacker_angle_deg == SubmissionOctagon.ATTACKER_START_DEG, "keyboard cannot control octagon attacker")
	_expect("setas" not in _arena.submission_hud.instructions.text, "HUD only advertises controller")
	var release: InputEventKey = key.duplicate() as InputEventKey
	release.pressed = false
	Input.parse_input_event(release)
	Input.flush_buffered_events()
	_arena.train_submission_defense = true
	_enter_submission_hold()
	_arena._advance_submission(0.1)
	_expect(not _arena.contest.player_is_attacker, "defense training gives the player the defending arc")
	_expect("DEFENDING" in _arena.submission_hud.instructions.text, "training role visible")
	_expect("YOU: RED" not in _arena.submission_hud.instructions.text, "the player's arc is called blue, as drawn")
	_arena.train_submission_defense = false


func _test_grappling_stamina_limits() -> void:
	_reset_position("GROUND_SIDECTRL")
	_arena.state_machine.stamina_a.current = 0.0
	_arena._trigger_action("major")
	_expect(not _arena.is_transitioning, "exhausted fighter cannot start a costly transition")
	_arena.state_machine.stamina_a.current = 100.0
	var rested_window: int = TransitionDefense.window_frames(_arena)
	_arena.state_machine.stamina_b.current = 0.0
	_expect(TransitionDefense.window_frames(_arena) < rested_window, "defender fatigue shortens defensive window")
	_arena._trigger_action("major")
	TransitionDefense.defend(_arena)
	_expect(_arena.is_transitioning, "defender without stamina cannot cancel the transition")


func _test_controller_only_bindings() -> void:
	for action: StringName in InputMap.get_actions():
		if String(action).begins_with("ui_"):
			continue
		for event: InputEvent in InputMap.action_get_events(action):
			_expect(event is InputEventJoypadButton or event is InputEventJoypadMotion, "%s accepts only gamepad events" % action)
	var key: InputEventKey = InputEventKey.new()
	key.keycode = KEY_CTRL
	key.physical_keycode = KEY_CTRL
	key.pressed = true
	Input.parse_input_event(key)
	Input.flush_buffered_events()
	_expect(not PadModifiers.l2_held(), "Ctrl cannot substitute controller trigger")
	var release: InputEventKey = key.duplicate() as InputEventKey
	release.pressed = false
	Input.parse_input_event(release)
	Input.flush_buffered_events()


func _test_empty_stadium() -> void:
	## Operator's bowl replaced the original octagon and stadium (24/11/2026).
	_expect(_arena.get_node_or_null("BowlArena/Bowl/ColisaoBowl") is StaticBody3D, "bowl floor and ramps installed")
	_expect(_arena.get_node_or_null("BowlArena/Ambiente") is WorldEnvironment, "bowl studio lighting installed")
	_expect(_arena.find_children("*", "WorldEnvironment", true, false).size() == 1, "single world environment")
	_expect(_arena.get_node_or_null("Octagon") == null and _arena.get_node_or_null("EmptyStadium") == null, "octagon and original stadium removed")
	_expect(_arena.find_children("Explorar", "", true, false).is_empty(), "package keyboard explorer not imported (controller-only)")
	_expect(is_equal_approx(OctagonBoundary.apothem_m, BowlGeometry.CENTER_APOTHEM_M + CageContact.FACE_THICKNESS_M), "fighters stop at the foot of the bowl walls")
	_expect(_arena.fight_camera.fighter_a == _arena.fighter_a and _arena.fight_camera.fighter_b == _arena.fighter_b, "camera receives both real subjects")


func _test_real_camera_framing() -> void:
	for state: String in GrapplingArena.STATE_IDLE_CLIPS:
		_reset_position(state)
		_arena.fight_camera.setup(_arena.fighter_a, _arena.fighter_b)
		for _frame: int in range(90):
			_arena.fight_camera.advance(1.0 / 60.0, state, false, false)
		_check_camera_contains_bodies(state)


func _check_camera_contains_bodies(state: String) -> void:
	var camera: GrapplingCamera = _arena.fight_camera
	var inverse: Transform3D = camera.global_transform.affine_inverse()
	var tangent: float = tan(deg_to_rad(camera.fov * 0.5))
	var aspect: float = camera.get_viewport().get_visible_rect().size.aspect()
	_expect(camera.global_transform.is_finite(), "%s camera transform finite" % state)
	for point: Vector3 in camera.framing_points():
		var local: Vector3 = inverse * point
		var depth: float = -local.z
		_expect(depth > camera.near, "%s body stays in front of camera" % state)
		_expect(absf(local.y) < depth * tangent and absf(local.x) < depth * tangent * aspect, "%s both fighters fit frame" % state)


func _test_rejected_turtle_side() -> void:
	_reset_position("GROUND_BACKMOUNTNORMAL")
	_arena.state_machine.stamina_a.current = 0.0
	_arena._trigger_action("major")
	_expect(_arena.turtle_side.side == 1, "rejected left release cannot change persistent side")
	_expect(not _arena.is_transitioning and _arena.fighter_a.current_clip() == "HM000_00_A", "rejected release preserves current pose")

func _test_practice_controls() -> void:
	var coach: PracticeCoach = PracticeCoach.new()
	coach.arena = _arena
	coach.save_path = ""
	_arena.add_child(coach)
	_expect(coach.lesson == PracticeCoach.WALK, "practice starts with movement")
	coach._unhandled_input(_pad(JOY_BUTTON_DPAD_RIGHT))
	_expect(coach.lesson == PracticeCoach.GRIP, "D-pad right advances to grip drill")
	coach._unhandled_input(_pad(JOY_BUTTON_DPAD_LEFT))
	_expect(coach.lesson == PracticeCoach.WALK, "D-pad left goes back a lesson")
	coach.mark_done(PracticeCoach.WALK)
	coach._unhandled_input(_pad(JOY_BUTTON_DPAD_DOWN))
	_expect(coach.list_open and not coach.get_tree().paused, "D-pad down opens the lesson list without pausing the game")
	_expect(coach.list_box.group_progress(0).begins_with("1/"), "completed lessons count in their category")
	_expect(coach.list_box.group == 0 and coach.list_box.chosen() == PracticeCoach.WALK, "the browser opens on the current lesson")
	coach._unhandled_input(_pad(JOY_BUTTON_DPAD_RIGHT))
	_expect(coach.list_box.group == 1 and coach.list_open, "◀ ▶ switch category inside the browser")
	coach._unhandled_input(_pad(JOY_BUTTON_DPAD_LEFT))
	coach._unhandled_input(_pad(JOY_BUTTON_DPAD_DOWN))
	coach._unhandled_input(_pad(JOY_BUTTON_A))
	_expect(not coach.list_open and not coach.get_tree().paused and coach.lesson == PracticeCoach.GRIP, "✕ starts the chosen lesson")
	_set_test_action("submission_square")
	ArenaControls.poll(_arena, 0.016)
	_expect(_arena.pending_state == "CLINCH_L_SCT", "square starts grip without a modifier")
	_set_test_action("submission_square", false)
	_arena._enter_idle_state("CLINCH_L_SCT")
	coach._physics_process(0.016)
	_expect(coach.complete, "coach recognizes completed grip")
	coach.select(PracticeCoach.SHOT)
	_set_test_action("submission_triangle")
	ArenaControls.poll(_arena, 0.016)
	_set_test_action("submission_triangle", false)
	_expect(not _arena.is_transitioning, "△ alone no longer shoots")
	_arena._trigger_action("takedown")
	_expect(not _arena.is_transitioning, "the lesson starts out of range: the shot waits for the step in")
	PracticeDrills.set_distance(_arena, 1.67 - _arena._fighter_distance_m() + StandingEntry.DEFENDER_IDLE_GAP_M)
	_arena.stand_dist_m = _arena._fighter_distance_m()
	_expect(is_equal_approx(_arena.stand_dist_m, 1.67), "stepped into the green band: %.2f m" % _arena.stand_dist_m)
	_arena._trigger_action("takedown")
	_expect(_arena.active_clip == "40000_00", "the shot starts with the standing entry")
	_run_standing_entry()
	_finish_double_leg()
	coach._physics_process(0.016)
	_expect(coach.complete, "double leg lands and completes drill")
	coach.select(PracticeCoach.EXIT)
	_set_test_action("submission_circle")
	ArenaControls.poll(_arena, 0.016)
	_set_test_action("submission_circle", false)
	_expect(_arena.pending_state == "NEUTRAL", "circle breaks collar tie")
	coach.select(PracticeCoach.BLOCK)
	coach._physics_process(2.1)
	_expect(_arena.is_transitioning and _arena.transition_by_red, "partner shoots in defense drill")
	_arena.transition_frames = 5
	_set_test_action("grapple_block")
	ArenaControls.poll(_arena, 0.016)
	_set_test_action("grapple_block", false)
	coach._physics_process(0.016)
	_expect(coach.complete, "timed defense completes drill")
	coach.select(PracticeCoach.SUBMIT)
	_expect(_arena.state_machine.current_state == "GROUND_SIDECTRL" and not coach.complete, "submission lesson resets to side control")
	_set_test_action("submission_cross")
	ArenaControls.poll(_arena, 0.016)
	_set_test_action("submission_cross", false)
	_expect(not _arena.is_transitioning, "✕ alone does nothing: submissions are always L1 + face")
	_set_test_action("grapple_major_mod")
	_set_test_action("submission_cross")
	ArenaControls.poll(_arena, 0.016)
	_set_test_action("submission_cross", false)
	_set_test_action("grapple_major_mod", false)
	_expect(_arena.pending_state == "SUBMIT_KIMURA_SIDE", "L1 + ✕ attacks from side control")
	_test_advanced_lessons(coach)
	coach.free()

func _finish_move(coach: PracticeCoach) -> void:
	## Plays the transition in progress to its end and lets the coach look.
	if _arena.standing_entry.active():
		_run_standing_entry()
	var length: float = _arena.fighter_a.anim_player.current_animation_length + 0.01
	_arena.fighter_b.advance_pose(length)
	_arena.fighter_a.advance_pose(length)
	coach._physics_process(0.016)


func _walk_lesson(coach: PracticeCoach, index: int) -> void:
	## Does a table lesson the way its card says and expects it to complete.
	var entry: Dictionary = PracticeLessons.TABLE[index]
	var title: String = str(entry["title"])
	coach.select(index)
	_expect(_arena.state_machine.current_state == PracticeLessons.start_state(entry), "%s starts in %s" % [title, PracticeLessons.start_state(entry)])
	for step: Dictionary in entry["steps"]:
		if not step.has("slot"):
			continue
		_expect(PracticeLessons.keys_for(entry, step) != "", "%s: the card names an input for %s" % [title, step["slot"]])
		if step.get("alt", false):
			continue
		_expect(not coach.complete, "%s is not complete before %s" % [title, step["slot"]])
		_arena._trigger_action(str(step["slot"]))
		_expect(_arena.is_transitioning, "%s starts %s" % [title, step["slot"]])
		_finish_move(coach)
	_expect(coach.complete, "%s completes (now %s, Blue on %s)" % [title, _arena.state_machine.current_state, _arena.blue_track])


func _test_new_lessons(coach: PracticeCoach) -> void:
	## Operator 03/12/2026: lessons teach concepts (takedowns, throws, passes,
	## back takes, sweeps, escapes and reversals) and the card always names the
	## input the arena reads.
	_expect(PracticeLessons.TABLE.size() == PracticeCoach.FRONT_HEADLOCK + 1, "one table row per lesson")
	_expect(PracticeLessons.order().size() == PracticeLessons.TABLE.size(), "every lesson sits in one category")
	var walked: int = 0
	for index: int in range(PracticeLessons.TABLE.size()):
		var entry: Dictionary = PracticeLessons.TABLE[index]
		if entry.has("goal") and index != PracticeCoach.GRIP and not entry.has("red_slot"):
			_walk_lesson(coach, index)
			walked += 1
	_expect(walked >= 16, "most lessons are plain routes checked end to end (%d)" % walked)
	for check: Array in [
		[PracticeCoach.TURTLE_BACK, "GROUND_BACKMOUNTNORMAL", "A"],
		[PracticeCoach.MOUNT, "GROUND_MOUNT", "A"],
		[PracticeCoach.MOUNT_TO_BACK, "GROUND_BACKMOUNTNORMAL", "A"],
		[PracticeCoach.HALF_SWEEP, "GROUND_HALFGUARD", "A"],
		[PracticeCoach.TURTLE_ESCAPE, "GROUND_SIDECTRL", "A"],
		[PracticeCoach.MOUNT_ESCAPE, "GROUND_HALFGUARD", "B"],
		[PracticeCoach.THROW, "GROUND_SIDECTRL", "A"],
	]:
		_walk_lesson(coach, check[0])
		_expect(_arena.state_machine.current_state == check[1] and _arena.blue_track == check[2], "%s ends in %s with Blue on %s" % [PracticeCoach.title_of(check[0]), check[1], check[2]])
	_test_lesson_inputs(coach)
	_test_defense_lessons(coach)
	coach.select(PracticeCoach.SHOT)
	_expect(is_equal_approx(_arena._fighter_distance_m(), 2.4), "the shot lesson starts out of range")
	coach._physics_process(0.016)
	_expect("Step closer" in coach.status.text, "out of range the coach says to step in: %s" % coach.status.text)


func _test_defense_lessons(coach: PracticeCoach) -> void:
	## R2 drills on the ground (05/12/2026): Red mounts every two seconds;
	## R2 blocks it, R2 + RS early reverses it and Blue ends on top.
	coach.select(PracticeCoach.GUARD_BLOCK)
	coach._physics_process(2.1)
	_expect(_arena.is_transitioning and _arena.transition_by_red, "Red tries to mount in the block drill")
	_arena.transition_frames = 5
	TransitionDefense.defend(_arena)
	coach._physics_process(0.016)
	_expect(coach.complete, "a block completes Block a pass")
	coach.select(PracticeCoach.REVERSE)
	coach._physics_process(2.1)
	_arena.transition_frames = 5
	TransitionDefense.defend(_arena, true)
	_expect(_arena.pending_slot == TransitionDefense.REVERSAL_SLOT, "R2 + RS reverses Red's move")
	_finish_move(coach)
	_expect(coach.complete and _arena.blue_track == "A", "the reversal completes the lesson with Blue on top")
	_expect(PracticeLessons.keys_for(PracticeLessons.TABLE[PracticeCoach.LEG_LOCKS], {"slot": "sub_page2"}) == "L1 + L2 + ✕", "the leg lock lesson shows the second page")
	_expect(PracticeLessons.keys_for(PracticeLessons.TABLE[PracticeCoach.STAND_UP], {"slot": "escape"}) == "○", "standing up from underneath is ○")


func _flick(direction: Vector2, action: String = "") -> void:
	## One RS flick through the arena's real input path, with an optional modifier.
	if action != "":
		_set_test_action(action)
	_arena.stick_gesture.armed = true
	ArenaControls.flick_move(_arena, direction, _arena.state_machine.current_state == "NEUTRAL")
	if action != "":
		_set_test_action(action, false)


func _test_lesson_inputs(coach: PracticeCoach) -> void:
	## Regressions (operator 03/12/2026): the three lessons whose gesture was
	## read as another move, played through the stick instead of the slot.
	for case: Array in [
		# Commands of the original (06/12/2026, 8 directions): HT203 = 1006,
		# HG203 = 1015, the curated back take from mount on the first free axis.
		[PracticeCoach.TURTLE_BACK, "GROUND_BACKMOUNTNORMAL", "the turtle lesson takes the back, not the crucifix", "RS ↘", Vector2(0.7, 0.7), ""],
		[PracticeCoach.MOUNT, "GROUND_MOUNT", "side control goes to full mount, not the S-mount", "L1 + RS ↗", Vector2(0.7, -0.7), "grapple_major_mod"],
		[PracticeCoach.MOUNT_TO_BACK, "GROUND_BACKMOUNTNORMAL", "mount goes to the back, not to side control", "RS →", Vector2.RIGHT, ""],
	]:
		coach.select(case[0])
		var entry: Dictionary = PracticeLessons.TABLE[case[0]]
		var keys: String = PracticeLessons.keys_for(entry, entry["steps"][0])
		_expect(keys == case[3], "%s: the card asks for %s (%s)" % [entry["title"], case[3], keys])
		_flick(case[4], case[5])
		_expect(_arena.pending_state == case[1], "%s (pending %s)" % [case[2], _arena.pending_state])
		_flick(Vector2.UP, "grapple_major_mod")
	for state: String in ["GROUND_BACKSIDECTRL", "GROUND_SIDECTRL", "GROUND_MOUNT", "GROUND_BACKMOUNTNORMAL"]:
		for track: String in ["A", "B"]:
			for slot: String in GrapplingArena._routes_for_track(state, track):
				var next: String = str(GrapplingArena._routes_for_track(state, track)[slot]["next"])
				_expect(next != "GROUND_CRUCIFIX", "%s/%s %s no longer leads to the crucifix" % [state, track, slot])
	coach.select(PracticeCoach.SUBMIT)
	ArenaBoutFlow.finish_submission(_arena)
	coach.select(PracticeCoach.COLLAR_TAKEDOWN)
	_expect(_arena.state_machine.current_state == "CLINCH_L_SCT" and not _arena.bout_finished and not _arena.submission_minigame.active, "a lesson after a tapout starts clean in its own position")


func _test_lesson_cut(coach: PracticeCoach) -> void:
	## Regression (operator 03/12/2026: "os modelos 3d só caem na posição"):
	## a lesson starts as a cut, in the centre, behind the black caption card.
	coach.select(PracticeCoach.WALK)
	ArenaControls.apply_footwork(_arena, Vector2.RIGHT, 1.5)
	ArenaControls.apply_footwork(_arena, Vector2.UP, 1.0)
	var wandered: Vector2 = IbjjfAreaExit.pair_center(_arena._pair_landmarks())
	_expect(wandered.length() > 0.5, "footwork takes the pair away from the centre (%.2f m)" % wandered.length())
	for lesson: int in [PracticeCoach.MOUNT, PracticeCoach.BACK, PracticeCoach.SWEEP, PracticeCoach.SHOT]:
		coach.select(lesson)
		var name: String = PracticeCoach.title_of(lesson)
		var middle: Vector2 = IbjjfAreaExit.pair_center(_arena._pair_landmarks())
		_expect(middle.length() < 0.02, "%s starts at the centre of the arena (%.3f m off)" % [name, middle.length()])
		var blending: bool = _arena.fighter_a.pose_blend.duration > 0.0 or _arena.fighter_b.pose_blend.duration > 0.0
		_expect(not blending, "%s starts without a pose blend" % name)
		var before: Vector3 = _arena.fighter_a.get_bip_world_position()
		_arena.fighter_a.advance_pose(0.1)
		_arena.fighter_b.advance_pose(0.1)
		_expect(_arena.fighter_a.get_bip_world_position().distance_to(before) < 0.05, "%s: the body is already in place, it does not travel there" % name)
		var card: ColorRect = _arena.round_cut.get_node("Black") as ColorRect
		var caption: Label = _arena.round_cut.get_node("Caption") as Label
		_expect(is_equal_approx(card.modulate.a, 1.0) and caption.text == name.to_upper(), "%s opens behind the black card with its name" % name)
	_expect(_arena.blue_track == "A", "after the cuts the last standing lesson has Blue on track A")


func _pad(button: JoyButton) -> InputEventJoypadButton:
	var event: InputEventJoypadButton = InputEventJoypadButton.new()
	event.pressed = true
	event.button_index = button
	return event


func _test_advanced_lessons(coach: PracticeCoach) -> void:
	coach.select(PracticeCoach.CHOOSE)
	_arena._trigger_action("sub")
	coach._physics_process(0.016)
	_expect(not coach.complete and coach.choose_step == 0, "the wrong finish does not count")
	_expect("triangle.svg" in coach.status.text, "the hint names the input from the control scheme: %s" % coach.status.text)
	coach._physics_process(1.7)
	_expect(_arena.state_machine.current_state == "GROUND_MOUNT", "a wrong pick resets to mount")
	for slot: String in ["sub_alt", "sub"]:
		_arena._trigger_action(slot)
		coach._physics_process(0.016)
		if not coach.complete:
			coach._physics_process(1.7)
	_expect(coach.complete, "armbar then arm triangle completes the choice drill")
	coach.select(PracticeCoach.CHAIN)
	for slot: String in ["sub", "sub_fourth"]:
		_arena._trigger_action(slot)
		_expect(_arena.is_transitioning, "chain lesson starts %s" % slot)
		_finish_move(coach)
	_expect(coach.complete, "triangle then armbar completes the chain drill")
	coach.select(PracticeCoach.STANDING_LEG)
	_expect(is_equal_approx(_arena._fighter_distance_m(), 1.5), "the roll lesson starts inside its range: %.2f m" % _arena._fighter_distance_m())
	coach._physics_process(0.016)
	_expect("Go now" in coach.status.text, "the coach reads the range: %s" % coach.status.text)
	_arena._trigger_action("sub_alt")
	_expect(_arena.pending_state == "SUBMIT_INSIDE_HEELHOOK", "standing leg lesson reaches rolling entry")
	_test_new_lessons(coach)
	_test_lesson_cut(coach)
