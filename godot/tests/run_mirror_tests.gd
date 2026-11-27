extends SceneTree
## Runtime mirroring (MirrorBaker) and persistent side across positions.
## Operator report 24/11/2026: Sallaverry from the mirrored side control cut to the other side.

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
	_test_baked_clip_is_reflection()
	_test_sallaverry_keeps_mirrored_side()
	_test_mount_keeps_mirrored_side()
	_test_standing_resets_side()
	_test_prebake_reachable_mirrors()
	print("Godot mirror tests: %d passed, %d failed" % [_passed, _failed])
	_arena.free()
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_baked_clip_is_reflection() -> void:
	var rigs: Array[FighterRig] = [_arena.fighter_a, _arena.fighter_b]
	MirrorBaker.ensure(rigs, "mirror/HX000_00")
	_expect(_arena.fighter_a.has_clip("mirror/HX000_00_A") and _arena.fighter_b.has_clip("mirror/HX000_00_B"), "Sallaverry idle mirrored on demand for both rigs")
	var rig: FighterRig = _arena.fighter_a
	rig.position = Vector3.ZERO
	rig.rotation = Vector3.ZERO
	rig.pose_clip_at("HX000_00_A", false, 0.5)
	var right: Vector3 = rig.get_bone_world_position("Bip R Hand") - rig.global_position
	rig.pose_clip_at("mirror/HX000_00_A", false, 0.5)
	var left: Vector3 = rig.get_bone_world_position("Bip L Hand") - rig.global_position
	_expect(left.distance_to(Vector3(-right.x, right.y, right.z)) < 0.02, "mirrored left hand = reflected right hand (%.3f m)" % left.distance_to(Vector3(-right.x, right.y, right.z)))


func _enter_mirrored_side_control() -> void:
	_arena.turtle_side.side = 1
	_arena.blue_track = "B"
	_arena.grapple_anchor.transform = Transform3D.IDENTITY
	_arena.fighter_a.position = Vector3.ZERO
	_arena.fighter_b.position = Vector3.ZERO
	_arena.state_machine.stamina_a = StaminaPool.new()
	_arena._enter_idle_state("GROUND_OPENGUARDCLINCH")
	_finish("major", "GROUND_SIDECTRL")  # HB227: sweep to the mirrored side


func _finish(slot: String, destination: String) -> float:
	_arena._trigger_action(slot)
	_expect(_arena.is_transitioning, "%s starts" % slot)
	var duration: float = _arena.fighter_a.anim_player.current_animation_length
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(duration - 0.02)
	var before: Vector3 = _arena.fighter_a.get_pelvis_world_position()
	for rig: FighterRig in [_arena.fighter_b, _arena.fighter_a]:
		rig.advance_pose(0.03)
	_expect(_arena.state_machine.current_state == destination, "%s reaches %s" % [slot, destination])
	for rig: FighterRig in [_arena.fighter_a, _arena.fighter_b]:
		rig.advance_pose(0.25)
	return _arena.fighter_a.get_pelvis_world_position().distance_to(before)


func _test_sallaverry_keeps_mirrored_side() -> void:
	_enter_mirrored_side_control()
	_expect(_arena.turtle_side.side == -1, "HB227 leaves the mirrored side control")
	var slot: String = ""
	var routes: Dictionary = _arena.routes_for("GROUND_SIDECTRL")
	for key: String in routes:
		if str(routes[key]["next"]) == "GROUND_SALLAVERYCLINCH":
			slot = key
	_expect(slot != "", "side control offers the original Sallaverry entry")
	var jump: float = _finish(slot, "GROUND_SALLAVERYCLINCH")
	_expect(_arena.turtle_side.side == -1, "Sallaverry keeps the mirrored side")
	_expect(_arena.fighter_a.current_clip() == "mirror/HX000_00_A", "mirrored Sallaverry idle")
	_expect(jump < 0.25, "no cut to the other side entering Sallaverry (%.2f m)" % jump)


func _test_mount_keeps_mirrored_side() -> void:
	_enter_mirrored_side_control()
	var jump: float = _finish("cmd1015", "GROUND_MOUNT")  # L1 + RS up-right: original HG203
	_expect(_arena.turtle_side.side == -1 and _arena.fighter_a.current_clip() == "mirror/HJ000_00_A", "mount stays on the sweep side")
	_expect(jump < 0.25, "no cut entering the mirrored mount (%.2f m)" % jump)


func _test_standing_resets_side() -> void:
	_arena.turtle_side.side = -1
	_arena._enter_idle_state("NEUTRAL")
	_expect(_arena.turtle_side.side == 1, "standing footwork is canonical")


func _test_prebake_reachable_mirrors() -> void:
	## Both fighters' next mirrored clips are baked one role per frame while settled.
	var prebake: MirrorPrebake = MirrorPrebake.new()
	var side: TurtleSide = TurtleSide.new()
	var routes: Dictionary = {"minor": {"clip": "HJ201_00"}, "sub": {"clip": "HJ250_00"}}
	prebake.plan([routes], side)
	_expect(prebake.pending() == 0, "canonical side needs no mirrors")
	side.side = -1
	prebake.plan([routes, {"minor": {"clip": "HJ201_00"}}], side)
	_expect(prebake.pending() == 4, "two clips x two roles, duplicates merged")
	var rigs: Array[FighterRig] = [_arena.fighter_a, _arena.fighter_b]
	prebake.step(rigs)
	_expect(prebake.pending() == 3 and _arena.fighter_b.has_clip("mirror/HJ201_00_A"), "one role baked per step for both rigs")
	for _frame: int in range(3):
		prebake.step(rigs)
	_expect(prebake.pending() == 0 and _arena.fighter_a.has_clip("mirror/HJ250_00_B"), "queue drains in four frames")
	_expect(not MirrorBaker.ensure_role(rigs, "mirror/HJ250_00", "B"), "baked roles are not redone")
