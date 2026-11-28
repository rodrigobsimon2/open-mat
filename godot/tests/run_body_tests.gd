extends SceneTree
## Fighter bodies (FighterSeparation, detailed YCX hull) and the pose-blend cost.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_deepest()
	_test_referee_paths()
	await _test_arena()
	print("Godot body tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_deepest() -> void:
	var a: Array[Vector4] = [Vector4(0.0, 1.0, 0.0, 0.15)]
	var b: Array[Vector4] = [Vector4(0.2, 1.0, 0.0, 0.15)]
	var push: Vector3 = FighterSeparation.deepest(a, b, 0.0)
	_expect(
		is_equal_approx(push.length(), 0.1) and push.x < 0.0, "overlap pushes apart on the floor"
	)
	_expect(FighterSeparation.deepest(a, b, 0.2) == Vector3.ZERO, "tolerance keeps light contact")
	var stacked: Array[Vector4] = [Vector4(0.0, 1.25, 0.0, 0.15)]
	var under: Array[Vector4] = [Vector4(0.02, 1.0, 0.0, 0.15)]
	_expect(
		FighterSeparation.deepest(stacked, under, 0.0) == Vector3.ZERO,
		"one body on top of the other is left to the paired clip"
	)


func _test_referee_paths() -> void:
	var a: Vector2 = Vector2(-0.5, 0.0)
	var b: Vector2 = Vector2(0.5, 0.0)
	_expect(
		RefereePositioning.crosses_axis(Vector2(0.0, 2.0), Vector2(0.0, -2.0), a, b),
		"a spot across the fighters' axis is a crossing"
	)
	_expect(
		not RefereePositioning.crosses_axis(Vector2(0.0, 2.0), Vector2(1.5, 1.0), a, b),
		"a spot on the same side is not"
	)
	var heading: Vector2 = RefereePositioning.steer(
		Vector2(-3.0, 0.1), Vector2(3.0, 0.1), [Vector2(0.0, 0.0)], 0.75
	)
	_expect(absf(heading.y) > 0.15, "walking through a fighter detours around him (%s)" % heading)
	var clear: Vector2 = RefereePositioning.steer(
		Vector2(-3.0, 2.0), Vector2(3.0, 2.0), [Vector2(0.0, 0.0)], 0.75
	)
	_expect(clear.is_equal_approx(Vector2(1.0, 0.0)), "a clear path goes straight")


func _test_arena() -> void:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.opponent_ai = false
	root.add_child(arena)
	for _i: int in range(30):
		await physics_frame
	_expect(arena.fighter_a.pose_blend.bones.size() < 40, "pose blend limited to keyed bones")
	_expect(
		arena.fighter_a.find_children("*", "Area3D", true, false).is_empty(),
		"no physics sensors per bone (contact spheres are bone-space data)"
	)
	# Push them into each other standing: the hull separates them.
	arena.fighter_b.global_position = arena.fighter_a.global_position + Vector3(0.1, 0.0, 0.0)
	for _i: int in range(10):
		await physics_frame
	var hull_a: Array[Vector4] = FighterSeparation.spheres(arena.fighter_a, false)
	var hull_b: Array[Vector4] = FighterSeparation.spheres(arena.fighter_b, false)
	var worst: float = 0.0
	for x: Vector4 in hull_a:
		for y: Vector4 in hull_b:
			worst = maxf(
				worst, x.w + y.w - Vector3(x.x, x.y, x.z).distance_to(Vector3(y.x, y.y, y.z))
			)
	_expect(worst < 0.05, "standing bodies do not pass through each other (%.3f m)" % worst)
	arena.restart_bout()
	_expect(not arena.fighter_a.pose_blend.active(), "a reset snaps instead of morphing through")
	var referee: Referee = arena.get_node("Referee") as Referee
	referee.global_position = arena.fighter_a.global_position
	for _i: int in range(5):
		await physics_frame
	var overlap: float = 0.0
	for x: Vector4 in FighterSeparation.spheres(referee.rig, false):
		for fighter: FighterRig in [arena.fighter_a, arena.fighter_b]:
			for y: Vector4 in FighterSeparation.spheres(fighter, false):
				overlap = maxf(
					overlap, x.w + y.w - Vector3(x.x, x.y, x.z).distance_to(Vector3(y.x, y.y, y.z))
				)
	_expect(overlap < 0.02, "the referee is pushed out of a fighter (%.3f m)" % overlap)
	arena.queue_free()
	await physics_frame
