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
	_test_imanari_roll_needs_space()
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
	_arena._finish_submission()
	_expect(_arena.active_clip == "mirror/LL020_00", "mirrored kimura tapout")
	_arena.bout_finished = false
	_reset_position("GROUND_OPENGUARDCLINCH", "B")
	_arena._trigger_action("major")
	_complete_route("HB227_00", "GROUND_SIDECTRL")
	_arena._trigger_action("major")
	_complete_route("mirror/HG203_00", "GROUND_MOUNT")
	# Since runtime mirroring the mount stays on the sweep side (no cut, operator 24/11/2026).
	_expect(_arena.turtle_side.side == -1 and _arena.fighter_a.current_clip() == "mirror/HJ000_00_A", "mount keeps the mirrored side")


func _test_imanari_roll_needs_space() -> void:
	for case: Array in [[-0.15, false], [0.4, true], [0.95, false]]:
		_reset_position("NEUTRAL")
		_arena.fighter_b.position = Vector3(0.0, 0.0, float(case[0]))
		var distance: float = _arena._fighter_distance_m()
		_arena._trigger_action("sub_alt")
		_expect(_arena.is_transitioning == bool(case[1]), "Imanari roll at %.2f m accepted=%s" % [distance, case[1]])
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
	_arena._trigger_action(slot)
	_expect(_arena.is_transitioning, "%s/%s starts" % [state, slot])
	var clip: String = str(route["clip"])
	var track: String = str(route.get("blue", "A"))
	_expect(_arena.fighter_a.current_clip() == clip + "_" + track, "%s Blue plays track %s" % [clip, track])
	_expect(_arena.fighter_b.current_clip() == clip + "_" + GrapplingArena._other_track(track), "%s Red plays other track" % clip)
	_complete_route(clip, str(route["next"]))
	_expect(_arena.blue_track == str(route.get("then", "A")), "%s leaves Blue on track %s" % [clip, route.get("then", "A")])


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
	_arena._defend_active_transition()
	_expect(_arena.active_clip == "MC101_00", "takedown defense plays sprawl")
	_arena._on_fighter_a_clip_finished("61200_00_A")
	_expect(_arena.is_transitioning, "interrupted takedown cannot finish sprawl")
	_complete_route("MC101_00", "GROUND_SPRAWLNORMAL")
	_reset_position("GROUND_SIDECTRL")
	_arena._trigger_action("major")
	_arena._defend_active_transition()
	_expect(not _arena.is_transitioning, "ground defense cancels transition")
	_expect(_arena.state_machine.current_state == "GROUND_SIDECTRL", "ground defense keeps position")
	_expect(_arena.fighter_a.current_clip() == "HG000_00_A", "ground defense restores idle")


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
	## Double leg (61200) starts from 1.80 m; collar tie still needs clinch range.
	_reset_position("NEUTRAL")
	_arena.fighter_b.position = Vector3(0.0, 0.0, 0.6)
	var distance: float = _arena._fighter_distance_m()
	_expect(distance > GrapplingArena.CLINCH_RANGE_M and distance < GrapplingArena.SHOT_RANGE_M, "fixture between clinch and shot range, got %.2f" % distance)
	_arena._trigger_action("minor")
	_expect(not _arena.is_transitioning, "collar tie rejected outside clinch range")
	_arena._trigger_action("takedown")
	_expect(_arena.is_transitioning and _arena.active_clip == "61200_00", "double leg shot accepted at %.2f m" % distance)
	_complete_route("61200_00", "GROUND_OPENGUARDCLINCH")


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
	_arena._poll_controls(0.1)
	_expect(_arena.stand_dist_m == 1.0, "keyboard cannot move fighter")
	_expect(_arena.active_clip == "AA000_00", "keyboard cannot select footwork")
	_expect(not _arena.is_transitioning, "keyboard cannot attempt collar tie")
	var released: InputEventKey = key.duplicate() as InputEventKey
	released.pressed = false
	Input.parse_input_event(released)
	Input.flush_buffered_events()
	_arena._poll_controls(0.1)
	_expect(_arena.active_clip == "AA000_00", "release returns to standing idle")
	_arena._apply_footwork_motion(Vector2.DOWN, 10.0)
	_expect(_arena.stand_dist_m > 2.60, "retreat is free across arena rather than tethered to opponent")
	_arena._apply_footwork_motion(Vector2.UP, 10.0)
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
		_expect(_arena._submission_slot() == "", "face button alone cannot start submission")
		_set_test_action(action, false)
		_set_test_action("grapple_major_mod")
		_set_test_action(action)
		_expect(_arena._submission_slot() == slots[index], "%s selects independent submission slot" % action)
		_expect(_arena._submission_slot() == "", "holding face button cannot repeat submission")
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
		_arena._poll_controls(1.0 / 60.0)
		_expect(_arena.pending_state == targets[index], "L1 + face button starts intended mount submission")
		_expect(_arena.submission_minigame.active, "face-button submission initializes minigame")
		_set_test_action(actions[index], false)
		_set_test_action("grapple_major_mod", false)
	_reset_position("GROUND_MOUNT")
	_arena._update_hud()
	_expect("L1 + X" in ArenaStatusText.moves(_arena), "HUD shows primary submission chord")
	_expect("L1 + △" in ArenaStatusText.moves(_arena), "HUD shows alternate submission chord")


func _set_test_action(action: String, pressed: bool = true) -> void:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = pressed
	Input.parse_input_event(event)
	Input.flush_buffered_events()
	if not pressed:
		_arena._submission_slot()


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
	_expect(_arena.is_transitioning and _arena.pending_slot == "escape", "automatic escape animates even with no stamina")
	_expect(not _arena.submission_minigame.active, "escape stops pressure")
	_complete_route("LC070_00", "GROUND_MOUNT")
	_expect(not _arena.bout_finished, "escape continues bout")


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
	var rested_window: int = _arena._defense_window_frames()
	_arena.state_machine.stamina_b.current = 0.0
	_expect(_arena._defense_window_frames() < rested_window, "defender fatigue shortens defensive window")
	_arena._trigger_action("major")
	_arena._defend_active_transition()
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
	_arena._trigger_action("minor", Vector2.LEFT)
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
	_expect(coach.list_open and coach.get_tree().paused, "D-pad down opens the paused lesson list")
	_expect(coach.list_box.get_child(0).text.begins_with("✓"), "completed lessons carry a check mark")
	coach._unhandled_input(_pad(JOY_BUTTON_DPAD_DOWN))
	coach._unhandled_input(_pad(JOY_BUTTON_A))
	_expect(not coach.list_open and not coach.get_tree().paused and coach.lesson == PracticeCoach.GRIP, "✕ starts the chosen lesson")
	_set_test_action("submission_square")
	_arena._poll_controls(0.016)
	_expect(_arena.pending_state == "CLINCH_L_SCT", "square starts grip without a modifier")
	_set_test_action("submission_square", false)
	_arena._enter_idle_state("CLINCH_L_SCT")
	coach._physics_process(0.016)
	_expect(coach.complete, "coach recognizes completed grip")
	coach.select(PracticeCoach.SHOT)
	_set_test_action("submission_triangle")
	_arena._poll_controls(0.016)
	_set_test_action("submission_triangle", false)
	_expect(not _arena.is_transitioning, "△ alone no longer shoots")
	_arena._trigger_action("takedown")
	_expect(_arena.active_clip == "61200_00", "the shot plays the standing double leg")
	_complete_route("61200_00", "GROUND_OPENGUARDCLINCH")
	coach._physics_process(0.016)
	_expect(coach.complete, "double leg lands and completes drill")
	coach.select(PracticeCoach.EXIT)
	_set_test_action("submission_circle")
	_arena._poll_controls(0.016)
	_set_test_action("submission_circle", false)
	_expect(_arena.pending_state == "NEUTRAL", "circle breaks collar tie")
	coach.select(PracticeCoach.BLOCK)
	coach._physics_process(2.1)
	_expect(_arena.is_transitioning and _arena.transition_by_red, "partner shoots in defense drill")
	_arena.transition_frames = 5
	_set_test_action("grapple_block")
	_arena._poll_controls(0.016)
	_set_test_action("grapple_block", false)
	coach._physics_process(0.016)
	_expect(coach.complete, "timed defense completes drill")
	coach.select(PracticeCoach.SUBMIT)
	_expect(_arena.state_machine.current_state == "GROUND_SIDECTRL" and not coach.complete, "submission lesson resets to side control")
	_set_test_action("submission_cross")
	_arena._poll_controls(0.016)
	_set_test_action("submission_cross", false)
	_expect(_arena.pending_state == "SUBMIT_KIMURA_SIDE", "cross attacks from side control")
	_test_advanced_lessons(coach)
	coach.free()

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
	coach._physics_process(1.7)
	_expect(_arena.state_machine.current_state == "GROUND_MOUNT", "a wrong pick resets to mount")
	for slot: String in ["sub_alt", "sub"]:
		_arena._trigger_action(slot)
		coach._physics_process(0.016)
		if not coach.complete:
			coach._physics_process(1.7)
	_expect(coach.complete, "armbar then arm triangle completes the choice drill")
	for drill: Array in [
		[PracticeCoach.PULL, ["pull"]],
		[PracticeCoach.BACK, ["minor", "cmd1008"]],
		[PracticeCoach.SWEEP, ["minor"]],
		[PracticeCoach.RECOVER, ["cmd1006"]],
		[PracticeCoach.CHAIN, ["sub", "sub_fourth"]],
	]:
		coach.select(drill[0])
		for slot: String in drill[1]:
			_arena._trigger_action(slot)
			_expect(_arena.is_transitioning, "%s starts %s" % [coach.TITLES[coach.lesson], slot])
			var length: float = _arena.fighter_a.anim_player.current_animation_length + 0.01
			_arena.fighter_b.advance_pose(length)
			_arena.fighter_a.advance_pose(length)
			coach._physics_process(0.016)
		_expect(coach.complete, "%s recognizes the completed route" % coach.TITLES[coach.lesson])
	coach.select(PracticeCoach.STANDING_LEG)
	_arena._apply_footwork_motion(Vector2.DOWN, 0.2)
	_arena._trigger_action("sub_alt")
	_expect(_arena.pending_state == "SUBMIT_INSIDE_HEELHOOK", "standing leg lesson reaches rolling entry")
	coach.select(PracticeCoach.POSTURE)
	coach._physics_process(2.1)
	_expect(_arena.transition_by_red and _arena.pending_state == "GROUND_OPENGUARD", "partner tries to posture up")
	_arena.transition_frames = 5
	_arena._defend_active_transition()
	coach._physics_process(0.016)
	_expect(coach.complete and _arena.blue_track == "B", "denying posture keeps bottom closed guard")
