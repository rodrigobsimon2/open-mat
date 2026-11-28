extends SceneTree
## Original cylinder collision (`0x82d6bc68`, `0x82d691a8`), paired link disable
## (`0x82ba8618` -> `0x82754e60`), 16-frame link blend window (`+0x6c40`), and
## pose-blend cost.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_cylinder_collision()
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


func _test_cylinder_collision() -> void:
	var push: Vector3 = FighterSeparation.cylinder_push(
		Vector3(0.0, 1.0, 0.0), Vector3(0.5, 1.0, 0.0), 0.8
	)
	_expect(
		is_equal_approx(push.length(), 0.3) and push.x < 0.0,
		"overlapping cylinders push apart on the floor plane (0x82d6bc68)"
	)
	_expect(
		(
			FighterSeparation.cylinder_push(Vector3(0.0, 1.0, 0.0), Vector3(0.85, 1.0, 0.0), 0.8)
			== Vector3.ZERO
		),
		"cylinders outside combined radius do not push"
	)
	_expect(
		(
			FighterSeparation.cylinder_push(Vector3(0.0, 2.1, 0.0), Vector3(0.1, 1.0, 0.0), 0.8)
			== Vector3.ZERO
		),
		"vertical gate of 1.0 m (100 cm in 0x82d6bc68) ignores separated heights"
	)
	_expect(
		is_equal_approx(GrapplingArena.TRANSITION_BLEND_SEC, 16.0 / 60.0),
		"original 16-frame link blend window (+0x6c40 = 16.0f at 60 fps)"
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
	# Standing apart (unlinked): cylinder collision enforces 2 * BODY_RADIUS_M (0.80 m).
	arena.fighter_b.global_position = arena.fighter_a.global_position + Vector3(0.2, 0.0, 0.0)
	for _i: int in range(5):
		await physics_frame
	var stand_dist: float = FighterSeparation.center_for(arena.fighter_a).distance_to(
		FighterSeparation.center_for(arena.fighter_b)
	)
	_expect(
		stand_dist >= FighterSeparation.BODY_RADIUS_M * 2.0 - 0.02,
		"unlinked standing cylinders separate to >= 0.80 m (got %.3f m)" % stand_dist
	)
	# Linked in a paired grappling move: 0x82ba8618 disables body push (+0xd4 = 0).
	var moved_linked: float = FighterSeparation.resolve(arena.fighter_a, arena.fighter_b, false)
	_expect(
		is_zero_approx(moved_linked),
		"linked fighters never push each other apart during paired moves (0x82ba8618)"
	)
	arena.restart_bout()
	_expect(not arena.fighter_a.pose_blend.active(), "a reset snaps instead of morphing through")
	var referee: Referee = arena.get_node("Referee") as Referee
	referee.global_position = arena.fighter_a.global_position
	for _i: int in range(5):
		await physics_frame
	var ref_dist: float = FighterSeparation.center_for(referee.rig).distance_to(
		FighterSeparation.center_for(arena.fighter_a)
	)
	_expect(
		ref_dist >= FighterSeparation.BODY_RADIUS_M * 2.0 - 0.02,
		"the referee is pushed out of a fighter's cylinder (%.3f m)" % ref_dist
	)
	arena.queue_free()
	await physics_frame
