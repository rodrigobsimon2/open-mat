extends SceneTree
## Body lock routes. The single leg (open-mat adaptation of CLINCH_SINGLELEG_CAGE)
## was removed on 30/11/2026 at the operator's request; see docs/single_leg_cinturada.md.

var _arena: GrapplingArena
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	var packed: PackedScene = load("res://arena/grappling_arena.tscn") as PackedScene
	_arena = packed.instantiate() as GrapplingArena
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_test_r1_is_controller_modifier()
	_test_single_leg_is_gone()
	_test_r1_routes_reach_body_lock()
	_test_red_back_never_turns_after_standing_return()
	_test_kneebar_from_back_taken_standing()
	_arena.free()
	print("Godot body lock tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _enter(state: String, red_offset: Vector3 = Vector3.ZERO) -> void:
	_arena.turtle_side.side = 1
	_arena.blue_track = "A"
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena._enter_idle_state(state)
	_arena.fighter_b.position += red_offset


func _finish(slot: String, destination: String) -> float:
	## Returns the largest pelvis jump across the clip-end -> idle seam.
	_arena._trigger_action(slot)
	_expect(_arena.is_transitioning, "%s starts toward %s" % [slot, destination])
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(duration - 0.02)
	var before: Array[Vector3] = [_arena.fighter_a.get_pelvis_world_position(), _arena.fighter_b.get_pelvis_world_position()]
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(0.03)
	_expect(_arena.state_machine.current_state == destination, "%s reaches %s, got %s" % [slot, destination, _arena.state_machine.current_state])
	for rig: FighterRig in [_arena.fighter_a, _arena.fighter_b]:
		rig.advance_pose(0.25)
	return maxf(_arena.fighter_a.get_pelvis_world_position().distance_to(before[0]), _arena.fighter_b.get_pelvis_world_position().distance_to(before[1]))


func _test_r1_is_controller_modifier() -> void:
	_expect(not PadModifiers.r1_held(), "R1 released by default")
	Input.action_press("grapple_r1_mod")
	_expect(PadModifiers.r1_held(), "grapple_r1_mod (joypad button 10) reads as R1")
	Input.action_release("grapple_r1_mod")
	for event: InputEvent in InputMap.action_get_events("grapple_r1_mod"):
		_expect(event is InputEventJoypadButton and (event as InputEventJoypadButton).button_index == JOY_BUTTON_RIGHT_SHOULDER, "R1 bound only to the right shoulder button")


func _test_single_leg_is_gone() -> void:
	# Regression (operator 30/11/2026): single leg entries and takedowns removed.
	_expect(not _arena.routes_for("NEUTRAL").has("pull"), "no single leg entry from standing")
	_expect(not _arena.STATE_IDLE_CLIPS.has("CLINCH_SINGLELEG"), "single leg is not a playable state")
	for state: String in _arena.STATE_TRANSITIONS.keys():
		for slot: String in (_arena.STATE_TRANSITIONS[state] as Dictionary).keys():
			var route: Dictionary = _arena.STATE_TRANSITIONS[state][slot]
			_expect(str(route.get("next", "")) != "CLINCH_SINGLELEG", "%s/%s does not lead to single leg" % [state, slot])
			_expect(not str(route.get("clip", "")).begins_with("EL"), "%s/%s plays no single leg clip" % [state, slot])
	_enter("NEUTRAL")
	_arena._trigger_action("pull")
	_expect(not _arena.is_transitioning, "L1+L2+RS standing starts nothing")


func _test_r1_routes_reach_body_lock() -> void:
	for state: String in ["CLINCH_D_UNDER"]:
		_enter(state)
		var jump: float = _finish("r1", "CLINCH_BODYLOCK")
		_expect(jump < 0.25, "%s -> body lock seam %.2f m" % [state, jump])
	_enter("CLINCH_BODYLOCK")
	_finish("major", "GROUND_BACKSIDECTRL")
	_expect(_arena.fighter_a.get_pelvis_world_position().y > _arena.fighter_b.get_pelvis_world_position().y, "body lock takedown leaves Blue on top")


static func _facing(rig: FighterRig, other: FighterRig) -> float:
	## 1 = chest straight at the other fighter, -1 = back to him.
	var to_other: Vector3 = other.get_bip_world_position() - rig.get_bip_world_position()
	to_other.y = 0.0
	var chest: Vector3 = (
		rig.get_bone_world_position("Bip L UpperArm") - rig.get_bone_world_position("Bip R UpperArm")
	).cross(Vector3.UP)
	chest.y = 0.0
	return chest.normalized().dot(to_other.normalized())


func _advance(frames: int, footwork: bool = false) -> void:
	for _i: int in range(frames):
		if footwork:
			_arena.locomotion.advance(Vector2.ZERO, 1.0 / 60.0, _arena.fight_camera.global_basis)
		# Solo entries (StandingEntry) hand over to the paired clip as the arena does.
		if _arena.standing_entry.active() and _arena.standing_entry.advance():
			_arena._finish_standing_entry()
		_arena.fighter_b.advance_pose(1.0 / 60.0)
		_arena.fighter_a.advance_pose(1.0 / 60.0)


func _test_red_back_never_turns_after_standing_return() -> void:
	# Regression (operator 30/11/2026, single leg and then leg lock entries):
	# Red's standing roll to the inside heel hook plays Red on track A; the
	# escape KJ030 came back to standing with the tracks swapped and the
	# footwork turned Red's back to Blue (facing -0.90) before his next attack.
	_arena.restart_bout()
	_arena.opponent_ai = false
	_advance(1)
	PracticeDrills.set_distance(_arena, 1.5)  # the roll needs 1.2-1.9 m since 03/12/2026
	_arena.trigger_red_action("sub_alt")
	_expect(_arena.is_transitioning, "Red starts the standing roll")
	for _f: int in range(400):
		_advance(1)
		if not _arena.is_transitioning:
			break
	_expect(_arena.state_machine.current_state == "SUBMIT_INSIDE_HEELHOOK", "Red's roll reaches the inside heel hook")
	_arena._trigger_action("escape", Vector2.ZERO, true)
	var jump: float = 0.0
	var before: Vector3 = _arena.fighter_a.get_pelvis_world_position()
	for _f: int in range(200):
		_advance(1)
		jump = maxf(jump, _arena.fighter_a.get_pelvis_world_position().distance_to(before))
		before = _arena.fighter_a.get_pelvis_world_position()
	_expect(_arena.state_machine.current_state == "NEUTRAL" and _arena.blue_track == "A", "standing again with Blue on track A")
	_expect(jump < 0.15, "no pelvis snap returning to standing (%.3f m)" % jump)
	_advance(90, true)
	_expect(_facing(_arena.fighter_b, _arena.fighter_a) > 0.7, "after the footwork Red still faces Blue (%.2f)" % _facing(_arena.fighter_b, _arena.fighter_a))
	_expect(_facing(_arena.fighter_a, _arena.fighter_b) > 0.7, "and Blue faces Red")


func _test_kneebar_from_back_taken_standing() -> void:
	# Operator 30/11/2026: a leg lock entry from a clinch. Original 13131: the
	# fighter in front (back taken, track B) drops on a leg into the kneebar.
	for red_acts: bool in [false, true]:
		_arena.restart_bout()
		_arena.opponent_ai = false
		_arena.blue_track = "A" if red_acts else "B"
		_arena._enter_idle_state("CLINCH_BACK")
		_advance(5)
		if red_acts:
			_arena.trigger_red_action("sub_alt")
		else:
			_arena._trigger_action("sub_alt")
		_expect(_arena.is_transitioning and _arena.active_clip == "13131_00", "13131 starts (red acts: %s)" % red_acts)
		var jump: float = 0.0
		var before: Vector3 = _arena.fighter_a.get_pelvis_world_position()
		for _f: int in range(300):
			_advance(1)
			jump = maxf(jump, _arena.fighter_a.get_pelvis_world_position().distance_to(before))
			before = _arena.fighter_a.get_pelvis_world_position()
			if not _arena.is_transitioning:
				break
		_expect(_arena.state_machine.current_state == "SUBMIT_KNEEBAR", "it ends in the kneebar (red acts: %s)" % red_acts)
		_expect(_arena.submission_by_red == red_acts, "the fighter who dropped attacks (red acts: %s)" % red_acts)
		_expect(jump < 0.15, "no pelvis snap into the kneebar (%.3f m)" % jump)
