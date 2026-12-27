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
	_arena.ground.enabled = false  # this suite names the original's clips
	_arena.set_physics_process(false)
	_test_baked_clip_is_reflection()
	_test_sallaverry_keeps_mirrored_side()
	_test_mount_keeps_mirrored_side()
	_test_omoplata_chain_sides()
	_test_mirrored_entry_and_block()
	_test_standing_resets_side()
	_test_live_mirror_matches_the_baked_clip()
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
	var jump: float = _finish("major", "GROUND_MOUNT")  # HG203, curated (no longer merged twice as cmd1015)
	_expect(_arena.turtle_side.side == -1 and _arena.fighter_a.current_clip() == "mirror/HJ000_00_A", "mount stays on the sweep side")
	_expect(jump < 0.25, "no cut entering the mirrored mount (%.2f m)" % jump)


func _test_omoplata_chain_sides() -> void:
	for start: int in [1, -1]:
		_arena.turtle_side.side = start
		_arena.blue_track = "B"
		_arena.state_machine.stamina_a = StaminaPool.new()
		_arena._enter_idle_state("GROUND_OPENGUARD")
		_finish("sub_third", "SUBMIT_OMOPLATA")
		_expect(_arena.turtle_side.side == -start, "HA261 lands in the opposite omoplata")
		_finish("sub_fourth", "SUBMIT_ARMBAR_GUARD")
		_expect(_arena.turtle_side.side == start, "LS060 crosses back for the armbar")
		_finish("escape", "GROUND_OPENGUARD")
		_expect(_arena.blue_track == "B" and _arena.turtle_side.side == start, "release retains guard side and bottom role")


func _test_mirrored_entry_and_block() -> void:
	for start: int in [1, -1]:
		_arena.turtle_side.side = start
		_arena.blue_track = "A"
		_arena.state_machine.stamina_a = StaminaPool.new()
		_arena.state_machine.stamina_b = StaminaPool.new()
		_arena._enter_idle_state("CLINCH_OVERUNDER")
		_arena._trigger_action("minor")
		var expected: String = ("mirror/" if start == -1 else "") + "CE501_00"
		_expect(_arena.active_clip == expected, "over-under grip change starts on the grip side")
		_expect(_arena.turtle_side.side == -start, "destination reflects the grip change")
		TransitionDefense._cut_back(_arena, "Red")
		_expect(_arena.turtle_side.side == start, "a stopped grip change restores the source side")


func _test_standing_resets_side() -> void:
	_arena.turtle_side.side = -1
	_arena._enter_idle_state("NEUTRAL")
	_expect(_arena.turtle_side.side == 1, "standing footwork is canonical")


func _test_live_mirror_matches_the_baked_clip() -> void:
	## The alias played with LiveMirror shows the pose the offline baker keys.
	var rig: FighterRig = _arena.fighter_a
	_expect(MirrorBaker.is_alias(rig, "mirror/HJ201_00_A"), "route clips are aliased when the arena loads")
	_expect(not MirrorBaker.is_alias(rig, "HJ201_00_A"), "a canonical clip is not an alias")
	_expect(not MirrorBaker.is_alias(rig, "mirror/no_such_clip_A"), "an unknown clip is not an alias")
	MirrorBaker.alias_all(rig)  # picks up libraries installed after the arena's own call
	_expect(MirrorBaker.alias_all(rig) == 0, "aliasing everything twice adds nothing the second time")
	_expect(not MirrorBaker.ensure_role([rig], "mirror/HJ250_00", "B"), "aliased roles are not redone")
	var baked: Animation = MirrorBaker.bake(rig, "HJ201_00_A")
	var reference: AnimationLibrary = MirrorBaker._library(rig)
	reference.add_animation("baked_reference_A", baked)
	rig.position = Vector3.ZERO
	rig.rotation = Vector3.ZERO
	var worst: float = 0.0
	for time: float in [0.0, 0.4, 0.9, baked.length]:
		rig.pose_clip_at("mirror/baked_reference_A", false, time)
		var expected: Array[Vector3] = []
		for bone: int in rig.live_mirror.written:
			expected.append(rig.skeleton.get_bone_global_pose(bone).origin)
		rig.pose_clip_at("mirror/HJ201_00_A", false, time)
		for index: int in range(expected.size()):
			var bone: int = rig.live_mirror.written[index]
			worst = maxf(worst, rig.skeleton.get_bone_global_pose(bone).origin.distance_to(expected[index]))
	_expect(worst < 0.005, "live mirror and baked mirror agree on every keyed bone (%.4f m apart at most)" % worst)
	reference.remove_animation("baked_reference_A")
	# A pose the player does not sample again must not be mirrored twice.
	rig.pose_clip_at("mirror/HJ201_00_A", false, 0.4)
	var hand: Vector3 = rig.get_bone_world_position("Bip L Hand")
	rig.live_mirror.mark()
	_expect(not rig.live_mirror.was_sampled(), "no sampling since the mark: nothing to mirror")
	_expect(rig.get_bone_world_position("Bip L Hand").distance_to(hand) < 0.0005, "the held pose is put back as it was")
	rig.live_mirror.mark()
	rig.pose_clip_at("HJ201_00_A", false, 0.4)
	_expect(rig.live_mirror.was_sampled(), "a fresh sample is detected")
	# Regression (29/11/2026): a snapshot taken between mark() and the sampling
	# (the loop seam does that) must not see the sentinel.
	rig.pose_clip_at("mirror/HJ201_00_A", false, 0.4)
	var clean: Array[Transform3D] = rig.snapshot_world_pose()
	rig.live_mirror.mark()
	var marked: Array[Transform3D] = rig.snapshot_world_pose()
	rig.live_mirror.was_sampled()
	var apart: float = 0.0
	for index: int in range(clean.size()):
		apart = maxf(apart, clean[index].origin.distance_to(marked[index].origin))
	_expect(apart < 0.0005, "a pose captured while marked is the visible pose (%.4f m apart)" % apart)
	# In the arena loop the mirrored clip keeps moving and stays mirrored.
	rig.pose_clip_at("HJ201_00_A", false, 0.0)
	rig.play_clip("mirror/HJ201_00_A", false, 0.0)
	rig.advance_pose(0.4)
	rig.advance_pose(0.0)
	_expect(rig.plays_live_mirror(), "the rig knows it plays an alias")
	_expect(rig.get_bone_world_position("Bip L Hand").distance_to(hand) < 0.02, "advancing through the rig gives the same mirrored pose (%.3f m)" % rig.get_bone_world_position("Bip L Hand").distance_to(hand))
