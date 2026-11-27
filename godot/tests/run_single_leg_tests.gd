extends SceneTree
## Single leg (open-mat adaptation of CLINCH_SINGLELEG_CAGE) and body lock routes.
## Pose fits measured 24/11/2026; see docs/single_leg_cinturada.md.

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
	_test_single_leg_entry_and_range()
	_test_single_leg_takedown_keeps_mirrored_side()
	_test_r1_routes_reach_body_lock()
	_test_single_leg_release_stands_up()
	_arena.free()
	print("Godot single leg tests: %d passed, %d failed" % [_passed, _failed])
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


func _test_single_leg_entry_and_range() -> void:
	_enter("NEUTRAL", Vector3(0.0, 0.0, 2.5))
	_arena._trigger_action("pull")
	_expect(not _arena.is_transitioning, "single leg rejected beyond 1.8 m")
	_enter("NEUTRAL")
	_finish("pull", "CLINCH_SINGLELEG")
	_expect(_arena.fighter_a.current_clip() == "EL010_00_A", "single leg hold loops EL010 for Blue")


func _test_single_leg_takedown_keeps_mirrored_side() -> void:
	_enter("CLINCH_SINGLELEG")
	var jump: float = _finish("minor", "GROUND_SIDECTRL")
	_expect(_arena.turtle_side.side == -1, "63102 lands on the mirrored side")
	var mirrored: String = _arena.turtle_side.idle_for("GROUND_SIDECTRL", "HG000_00")
	_expect(mirrored != "HG000_00" and _arena.fighter_a.current_clip() == mirrored + "_A", "side control idle is the mirrored HG000")
	_expect(jump < 0.15, "no pelvis snap entering mirrored side control, moved %.2f m" % jump)
	_enter("CLINCH_SINGLELEG")
	jump = _finish("major", "GROUND_OPENGUARDCLINCH")
	_expect(jump < 0.15, "63100 lands in closed guard without snap, moved %.2f m" % jump)


func _test_r1_routes_reach_body_lock() -> void:
	for state: String in ["CLINCH_SINGLELEG", "CLINCH_D_UNDER"]:
		_enter(state)
		var jump: float = _finish("r1", "CLINCH_BODYLOCK")
		_expect(jump < 0.25, "%s -> body lock seam %.2f m" % [state, jump])
	_enter("CLINCH_BODYLOCK")
	_finish("major", "GROUND_BACKSIDECTRL")
	_expect(_arena.fighter_a.get_pelvis_world_position().y > _arena.fighter_b.get_pelvis_world_position().y, "body lock takedown leaves Blue on top")


func _test_single_leg_release_stands_up() -> void:
	_enter("CLINCH_SINGLELEG")
	_finish("escape", "NEUTRAL")
	_expect(_arena.fighter_a.get_pelvis_world_position().y > 0.7, "Blue stands after releasing the leg")
