extends SceneTree
## Real native release trajectories and mirrored turtle/headlock continuation.

var _passed: int = 0
var _failed: int = 0
var _first: FighterRig
var _second: FighterRig


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_first = FighterRig.new()
	_second = FighterRig.new()
	root.add_child(_first)
	root.add_child(_second)
	_first.setup(Color.BLUE)
	_second.setup(Color.RED)
	TurtleSide.install(_first)
	TurtleSide.install(_second)
	SubmissionFinish.install(_first)  # LL020 source for the mirrored kimura tapout.
	SubmissionFinish.install(_second)
	_test_selection()
	_test_native_sides()
	_test_mirrored_poses()
	_test_headlock_routes()
	_test_double_reflection()
	_test_bind_pose_reflection()
	_test_skinned_vertices()
	_test_live_roundtrip()
	_first.free()
	_second.free()
	print("Godot turtle side tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_selection() -> void:
	var selection: TurtleSide = TurtleSide.new()
	_expect(selection.select_clip("GROUND_BACKMOUNTNORMAL", "minor", Vector2.LEFT, "HM200_00") == "HM201_00", "left RS uses native left release")
	_expect(selection.idle_for("GROUND_BACKSIDECTRL", "HT000_00") == "mirror/HT000_00", "left turtle idle persists")
	_expect(selection.select_clip("GROUND_BACKSIDECTRL", "escape", Vector2.ZERO, "HT200_00") == "mirror/HT200_00", "headlock entry keeps left side")
	_expect(selection.idle_for("GROUND_SPRAWLNORMAL", "HR000_00") == "mirror/HR000_00", "headlock idle keeps side")
	_expect(selection.select_clip("GROUND_SPRAWLNORMAL", "escape", Vector2.ZERO, "HT200_00") == "mirror/HT200_00", "reverse headlock return keeps side")
	# Sides are relative since runtime mirroring: from the left (mirrored) back
	# mount the right release is the mirror of HM200 and stays on the left.
	_expect(selection.select_clip("GROUND_BACKMOUNTNORMAL", "minor", Vector2.RIGHT, "HM200_00") == "mirror/HM200_00", "right RS from mirrored back mount mirrors HM200")
	_expect(selection.idle_for("GROUND_BACKSIDECTRL", "HT000_00") == "mirror/HT000_00", "side persists after mirrored release")
	_expect(selection.select_clip("GROUND_BACKMOUNTNORMAL", "minor", Vector2.LEFT, "HM200_00") == "mirror/HM201_00", "left RS from mirrored back mount mirrors HM201")
	_expect(selection.idle_for("GROUND_BACKSIDECTRL", "HT000_00") == "HT000_00", "two left releases return to the native side")
	_expect(PairedMotionMirror.opposite_bone("Bip L Hand") == "Bip R Hand", "anatomical side swap")
	_expect(PairedMotionMirror.opposite_bone("Bip Spine") == "Bip Spine", "central bones unchanged")


func _sample(base: String, time: float) -> void:
	_first.pose_clip_at(base + "_A", false, time)
	_second.pose_clip_at(base + "_B", false, time)


func _relative_side() -> float:
	var forward: Vector3 = _second.get_head_world_position() - _second.get_pelvis_world_position()
	var relative: Vector3 = _first.get_pelvis_world_position() - _second.get_pelvis_world_position()
	return Vector2(forward.z, -forward.x).normalized().dot(Vector2(relative.x, relative.z))


func _test_native_sides() -> void:
	for base: String in ["HM200_00", "HM201_00"]:
		_sample(base, _first.anim_player.get_animation(base + "_A").length)
		var sign: float = _relative_side()
		_expect(sign > 0.25 if base == "HM200_00" else sign < -0.25, "native releases land on opposite defender sides")
		_expect(_first.get_head_world_position().y > _second.get_head_world_position().y + 0.25, "attacker stays on top in both releases")
		_sample("HT000_00" if base == "HM200_00" else "mirror/HT000_00", 0.0)
		_expect(_relative_side() * sign > 0.05, "destination turtle preserves native release side")


func _test_mirrored_poses() -> void:
	for base: String in TurtleSide.REFLECTED_CLIPS:
		for role: String in ["A", "B"]:
			var rig: FighterRig = _first if role == "A" else _second
			var native: String = base + "_" + role
			var duration: float = rig.anim_player.get_animation(native).length
			for time: float in [0.0, duration * 0.5, duration]:
				rig.pose_clip_at(native, false, time)
				var poses: Array[Transform3D] = []
				for index: int in range(rig.skeleton.get_bone_count()):
					poses.append(rig.skeleton.get_bone_global_pose(index))
				rig.pose_clip_at("mirror/" + native, false, time)
				_expect(rig.global_basis.determinant() > 0.99, "reflection never changes fighter node parity")
				for bone: String in ["Bip Pelvis", "Bip Head", "Bip L Hand", "Bip R Hand"]:
					var target: int = rig.skeleton.find_bone(bone)
					var opposite: int = rig.skeleton.find_bone(PairedMotionMirror.opposite_bone(bone))
					var reflection: Transform3D = Transform3D(Basis(Vector3(-1, 0, 0), Vector3.UP, Vector3.BACK), Vector3.ZERO)
					var expected: Transform3D = reflection * poses[opposite] * rig.skeleton.get_bone_global_rest(opposite).affine_inverse() * reflection * rig.skeleton.get_bone_global_rest(target)
					var mirrored: Transform3D = rig.skeleton.get_bone_global_pose(target)
					_expect(mirrored.origin.distance_to(expected.origin) < 0.001, "mirrored deformation preserves joint geometry")
					_expect(mirrored.basis.get_rotation_quaternion().angle_to(expected.basis.get_rotation_quaternion()) < 0.002, "mirrored deformation restores target bone bind axes")
					_expect(mirrored.basis.determinant() > 0.99, "bone rotation remains proper")


func _test_headlock_routes() -> void:
	var routes: Dictionary = GrapplingArena.STATE_TRANSITIONS["GROUND_SPRAWLNORMAL"]
	_expect(routes["minor"]["next"] == "GROUND_BACKSIDECTRL", "native HR201 returns turtle, not side control")
	_expect(routes["escape"]["next"] == "GROUND_BACKSIDECTRL" and routes["escape"]["reverse"], "L3 reverses headlock entry to turtle")


func _test_double_reflection() -> void:
	_first.skeleton.reset_bone_poses()
	_first.pose_clip_at("HT000_00_A", false, 0.5)
	var original: Array[Transform3D] = []
	for index: int in range(_first.skeleton.get_bone_count()):
		original.append(_first.skeleton.get_bone_global_pose(index))
	PairedMotionMirror.apply(_first.skeleton)
	PairedMotionMirror.apply(_first.skeleton)
	for index: int in range(original.size()):
		var recovered: Transform3D = _first.skeleton.get_bone_global_pose(index)
		_expect(recovered.origin.distance_to(original[index].origin) < 0.001, "double reflection restores skeletal position")
		_expect(recovered.basis.is_equal_approx(original[index].basis), "double reflection restores proper rotation")


func _test_live_roundtrip() -> void:
	var arena: GrapplingArena = load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	root.add_child(arena)
	arena.set_physics_process(false)
	for direction: Vector2 in [Vector2.LEFT, Vector2.RIGHT]:
		arena.reset_bout()
		arena._enter_idle_state("GROUND_BACKMOUNTNORMAL")
		arena._trigger_action("minor", direction)
		_complete(arena)
		_expect(arena.state_machine.current_state == "GROUND_BACKSIDECTRL", "hook release reaches turtle")
		_check_live_side(arena, direction.x)
		arena._trigger_action("escape")
		_complete(arena)
		_expect(arena.state_machine.current_state == "GROUND_SPRAWLNORMAL", "L3 enters headlock")
		arena._trigger_action("escape")
		_complete(arena)
		_expect(arena.state_machine.current_state == "GROUND_BACKSIDECTRL", "headlock L3 returns turtle")
		_check_live_side(arena, direction.x)
		arena._trigger_action("escape")
		_complete(arena)
		arena._trigger_action("minor")
		_complete(arena)
		_expect(arena.state_machine.current_state == "GROUND_BACKSIDECTRL", "headlock RS returns turtle too")
		_check_live_side(arena, direction.x)
	arena.reset_bout()
	arena._enter_idle_state("GROUND_BACKMOUNTNORMAL")
	arena.state_machine.stamina_a.current = 0.0
	arena._trigger_action("minor", Vector2.LEFT)
	_expect(not arena.is_transitioning and arena.turtle_side.side == 1, "rejected effort does not commit new side")
	arena.state_machine.stamina_a.current = 100.0
	# MirrorBaker would rebuild a missing mirror, so drop its source too.
	var libraries: Array[AnimationLibrary] = [arena.fighter_a.anim_player.get_animation_library("mirror"), arena.fighter_a.anim_player.get_animation_library("")]
	var missing: Array[Animation] = []
	for library: AnimationLibrary in libraries:
		missing.append(library.get_animation("HT000_00_A"))
		library.remove_animation("HT000_00_A")
	arena._trigger_action("minor", Vector2.LEFT)
	_expect(not arena.is_transitioning and arena.turtle_side.side == 1, "unavailable destination does not commit side")
	for index: int in range(libraries.size()):
		libraries[index].add_animation("HT000_00_A", missing[index])
	arena.free()


func _complete(arena: GrapplingArena) -> void:
	var duration: float = arena.fighter_a.anim_player.current_animation_length
	arena.fighter_b.advance_pose(duration + 0.01)
	arena.fighter_a.advance_pose(duration + 0.01)


func _check_live_side(arena: GrapplingArena, wanted: float) -> void:
	for _frame: int in range(200):
		arena.fighter_b.advance_pose(1.0 / 60.0)
		arena.fighter_a.advance_pose(1.0 / 60.0)
		arena._clamp_fighters_above_tatame()
	var forward: Vector3 = arena.fighter_b.get_head_world_position() - arena.fighter_b.get_pelvis_world_position()
	var relative: Vector3 = arena.fighter_a.get_pelvis_world_position() - arena.fighter_b.get_pelvis_world_position()
	var sign: float = Vector2(forward.z, -forward.x).normalized().dot(Vector2(relative.x, relative.z))
	_expect(sign * wanted > 0.20, "side relative to defender persists beyond blend and idle loop")


func _test_bind_pose_reflection() -> void:
	_first.skeleton.reset_bone_poses()
	PairedMotionMirror.apply(_first.skeleton)
	for index: int in range(_first.skeleton.get_bone_count()):
		var actual: Transform3D = _first.skeleton.get_bone_global_pose(index)
		var expected: Transform3D = _first.skeleton.get_bone_global_rest(index)
		_expect(actual.origin.distance_to(expected.origin) < 0.001, "bind pose remains unchanged after anatomical reflection")
		_expect(actual.basis.get_rotation_quaternion().angle_to(expected.basis.get_rotation_quaternion()) < 0.002, "bind axes do not twist by PI")


func _test_skinned_vertices() -> void:
	_first.pose_clip_at("HT000_00_A", false, 0.75)
	for child: Node in _first.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = child as MeshInstance3D
		if mesh.skin == null:
			continue
		var original: PackedVector3Array = _skinned_vertices(mesh, _first.skeleton)
		PairedMotionMirror.apply(_first.skeleton)
		PairedMotionMirror.apply(_first.skeleton)
		var recovered: PackedVector3Array = _skinned_vertices(mesh, _first.skeleton)
		_expect(original.size() > 0, "real mesh has sampled skin deformation")
		for index: int in range(original.size()):
			_expect(original[index].distance_to(recovered[index]) < 0.001, "double reflection restores skinned vertex: " + mesh.mesh.resource_name)


func _skinned_vertices(mesh: MeshInstance3D, skeleton: Skeleton3D) -> PackedVector3Array:
	var arrays: Array = mesh.mesh.surface_get_arrays(0)
	var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var joints: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var result: PackedVector3Array = PackedVector3Array()
	for index: int in range(0, vertices.size(), maxi(1, vertices.size() / 12)):
		var position: Vector3 = Vector3.ZERO
		for slot: int in range(4):
			var joint: int = joints[index * 4 + slot]
			var bone: int = mesh.skin.get_bind_bone(joint)
			if bone < 0:
				bone = skeleton.find_bone(String(mesh.skin.get_bind_name(joint)))
			if bone >= 0:
				position += (skeleton.get_bone_global_pose(bone) * mesh.skin.get_bind_pose(joint) * vertices[index]) * weights[index * 4 + slot]
		result.append(position)
	return result
