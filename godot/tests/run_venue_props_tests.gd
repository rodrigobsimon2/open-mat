extends SceneTree
## Tripo furniture of the arenas (VenueProps, operator 13/12/2026: "gere modelos
## 3d para tudo que é montado lá"): every listed prop has its model, stands on
## its bottom centre at its real size, and the runs (truss, bleacher, drape,
## seats) cover the span they are given.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_every_prop_has_its_model()
	_test_put_fits_the_size_on_the_floor()
	_test_runs_cover_their_span()
	_test_bleacher_planks_climb_backwards()
	print("Godot venue props tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_every_prop_has_its_model() -> void:
	for asset: String in VenueProps.SPEC:
		_expect(ResourceLoader.exists(TripoVenueModel.ROOT + "props/" + asset + ".glb"), "%s has a model" % asset)
		var size: Vector3 = VenueProps.size(asset)
		_expect(size.x > 0.05 and size.y > 0.05 and size.z > 0.05 and size.length() < 8.0, "%s has a real size: %s" % [asset, size])


func _test_put_fits_the_size_on_the_floor() -> void:
	var holder: Node3D = Node3D.new()
	root.add_child(holder)
	var prop: Node3D = VenueProps.put(holder, "flight-case", Vector3(2, 0.5, -3), PI * 0.5)
	var box: AABB = _bounds(prop)
	var size: Vector3 = VenueProps.size("flight-case")
	_expect(absf(box.position.y - 0.5) < 0.01 and absf(box.size.y - size.y) < 0.01, "a prop stands on its floor at its height: %s" % box)
	_expect(absf(box.size.x - size.z) < 0.02 and absf(box.size.z - size.x) < 0.02, "a quarter turn swaps its footprint: %s" % box.size)
	_expect(absf(box.get_center().x - 2.0) < 0.02 and absf(box.get_center().z + 3.0) < 0.02, "it is centred on its spot: %s" % box.get_center())
	holder.queue_free()


func _test_runs_cover_their_span() -> void:
	var holder: Node3D = Node3D.new()
	root.add_child(holder)
	VenueProps.truss(holder, "Truss", Vector3(-5, 6, 0), Vector3(5, 6, 0))
	VenueProps.drape(holder, "Drape", Vector3(0, 0, 0), Vector3(0, 0, 9), 2.6)
	VenueProps.bleacher(holder, "Bleacher", VenueProps.spot(Vector3.ZERO), 12.0, 3.0, 1.45)
	var pans: Array[Transform3D] = [Transform3D(Basis(), Vector3(0, 1, 0)), Transform3D(Basis(), Vector3(1, 1, 0))]
	VenueProps.seats(holder, "Seats", pans, Color.RED)
	_expect(_count(holder, "Truss") == 5, "10 m of truss is five 2 m segments")
	_expect(_count(holder, "Drape") == 3, "9 m of drape is three sections")
	_expect(_count(holder, "Bleacher") == 3, "12 m of bleacher is three units")
	_expect(_count(holder, "Seats") == 2, "one seat per pan")
	var seat: Transform3D = (holder.get_node("Seats").get_meta(IbjjfPavilion.PLACEMENTS_META) as Array)[0]
	_expect((holder.get_node("Seats") as MultiMeshInstance3D).material_override != null, "the seats take the stand's colour")
	_expect(seat.origin.y < 1.0, "a seat's foot is below its pan: %s" % seat.origin)
	holder.queue_free()


func _test_bleacher_planks_climb_backwards() -> void:
	var front: Vector2 = VenueProps.bleacher_plank(0, 3.0, 1.45)
	var back: Vector2 = VenueProps.bleacher_plank(3, 3.0, 1.45)
	_expect(front.x > back.x and front.y < back.y and absf(back.y - 1.45) < 0.001, "planks rise toward the back: %s -> %s" % [front, back])


func _count(holder: Node3D, label: String) -> int:
	return (holder.get_node(label).get_meta(IbjjfPavilion.PLACEMENTS_META, []) as Array).size()


func _bounds(node: Node3D) -> AABB:
	var box: AABB = AABB()
	var first: bool = true
	for item: Node in node.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		var world: AABB = mesh.global_transform * mesh.get_aabb()
		box = world if first else box.merge(world)
		first = false
	return box
