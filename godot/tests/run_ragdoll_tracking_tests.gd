extends SceneTree
## RagdollTracking (bodies against the clip target, as measured on the running
## original, docs/desempenho_corpos.md "Quinta passada") and the helpers the
## measuring tool tools/measure_ragdoll_tracking.gd relies on.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_offset()
	_test_percentile()
	_test_groups()
	_test_capsules_at()
	_test_tool_helpers()
	print("Godot ragdoll tracking tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_offset() -> void:
	var root: Transform3D = Transform3D(Basis(Vector3.UP, 0.7), Vector3(1.0, 2.0, 3.0))
	var target: Transform3D = Transform3D(Basis.IDENTITY, Vector3(0.0, 1.0, 0.0))
	var near: Vector2 = RagdollTracking.offset(Transform3D.IDENTITY, target, Transform3D.IDENTITY, target.translated(Vector3(0.03, 0.0, 0.0)))
	_expect(is_equal_approx(near.x, 3.0) and is_zero_approx(near.y), "3 cm off a target that shares its root (%s)" % near)
	var carried: Vector2 = RagdollTracking.offset(Transform3D.IDENTITY, target, root, root * target)
	_expect(carried.length() < 0.001, "a ragdoll moved whole with its root is on target (%s)" % carried)
	var turned: Transform3D = Transform3D(Basis(Vector3.RIGHT, PI * 0.5), target.origin)
	var quarter: Vector2 = RagdollTracking.offset(Transform3D.IDENTITY, target, Transform3D.IDENTITY, turned)
	_expect(is_zero_approx(quarter.x) and absf(quarter.y - 90.0) < 0.01, "a quarter turn in place is 90 degrees (%s)" % quarter)


func _test_percentile() -> void:
	_expect(RagdollTracking.percentile(PackedFloat32Array([3.0, 1.0, 2.0]), 0.5) == 2.0, "median of 1, 2, 3 is 2")
	_expect(RagdollTracking.percentile(PackedFloat32Array(range(11)), 0.9) == 9.0, "p90 of 0..10 is 9")
	_expect(RagdollTracking.percentile(PackedFloat32Array(), 0.5) == 0.0, "no values give 0")


func _test_groups() -> void:
	_expect(RagdollTracking.PART_GROUPS.size() == RagdollShapes.PART_COUNT, "every part has a group")
	var head: int = RagdollTracking.GROUP_NAMES.find("head")
	_expect(RagdollTracking.PART_GROUPS[RagdollShapes.PART_BONES.find("Bip Head")] == head, "the head counts with the neck")
	var hand: int = RagdollTracking.GROUP_NAMES.find("hand")
	var tracking: RagdollTracking = RagdollTracking.new()
	var targets: Array[Transform3D] = [Transform3D.IDENTITY, Transform3D(Basis.IDENTITY, Vector3.UP)]
	var bodies: Array[Transform3D] = [Transform3D.IDENTITY, Transform3D(Basis.IDENTITY, Vector3(0.0, 1.05, 0.0))]
	tracking.add(PackedInt32Array([0, 21]), targets, bodies)
	var row: PackedFloat32Array = tracking.row(hand)
	_expect(is_equal_approx(row[0], 5.0) and is_equal_approx(row[1], 5.0) and is_zero_approx(row[2]), "a hand 5 cm off lands in the hand row (%s)" % row)
	_expect(tracking.row(head) == PackedFloat32Array([0.0, 0.0, 0.0, 0.0]), "the root itself is not counted in any group")


func _test_capsules_at() -> void:
	var head: int = RagdollShapes.PART_BONES.find("Bip Head")
	var own: Array = RagdollShapes.local_capsules().filter(func(capsule: Array) -> bool: return capsule[0] == head)
	var poses: Array[Transform3D] = [Transform3D(Basis.IDENTITY, Vector3(1.0, 0.0, 0.0))]
	var placed: Array = RagdollShapes.capsules_at(PackedInt32Array([head]), poses, 2.0)
	_expect(placed.size() == own.size() and own.size() > 0, "only the parts given are placed (%d of %d)" % [placed.size(), own.size()])
	_expect((placed[0][1] as Vector3).is_equal_approx((own[0][1] as Vector3) * 2.0 + Vector3(1.0, 0.0, 0.0)), "capsules scale about the body, then take its pose")
	_expect(is_equal_approx(placed[0][3], float(own[0][3]) * 2.0), "radii scale with the fighter")


func _test_tool_helpers() -> void:
	var tool: GDScript = load("res://tools/measure_ragdoll_tracking.gd")
	var slots: PackedStringArray = tool.transition_slots({"a": {"clip": "X"}, "sub1": {"clip": "Y"}, "b": {}, "c": {"clip": "Z"}, "d": {"clip": "W"}}, 2)
	_expect(slots == PackedStringArray(["a", "c"]), "transition_slots: the first routes with a clip, no submissions (%s)" % str(slots))
	var cm: PackedFloat32Array = PackedFloat32Array()
	cm.resize(2 * RagdollShapes.PART_COUNT)
	var deg: PackedFloat32Array = cm.duplicate()
	var hand: int = RagdollShapes.PART_BONES.find("Bip L Hand")
	cm[RagdollShapes.PART_COUNT + hand] = 20.0
	deg[RagdollShapes.PART_COUNT + hand] = 900.0
	deg[1] = 100.0
	var worst: String = tool.worst_parts(cm, deg, 10, 2)
	_expect(worst == "1:L Hand 2.0/90, 0:Pelvis 0.0/10", "worst_parts: largest mean turn first, as fighter:bone cm/deg (%s)" % worst)
