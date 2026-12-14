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
	_test_carried_props_stay_out_of_the_body()
	_test_opens_banner_shows_whole()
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


func _test_carried_props_stay_out_of_the_body() -> void:
	## Operator 13/12/2026: "as pranchetas e cameras estão atravessando os npcs". Centred on the
	## wrist they ran through the forearm and the hip; the hand that holds them is left out.
	var floor: Node3D = Node3D.new()
	root.add_child(floor)
	var staff: VenueStaff = VenueStaff.create(floor)
	staff.post("ibjjf_registrar", Vector3.ZERO, Vector2(0, 1), "clipboard")
	staff.post("press_1", Vector3(2, 0, 0), Vector2(0, 1), "dslr", "UA_IDLE")
	staff.post("press_2", Vector3(4, 0, 0), Vector2(1, 0), "dslr", "MX_IDLE")
	for index: int in range(staff.rigs.size()):
		var rig: FighterRig = staff.rigs[index]
		var row: Dictionary = VenueStaff.CARRIED[staff.posts[index].prop]
		var worst: int = 0
		for quarter: int in range(4):
			rig.anim_player.seek(rig.anim_player.current_animation_length * quarter / 4.0, true)
			rig.advance_pose(0.0)
			worst = maxi(worst, SkinStretch.points_in_box(rig, VenueStaff.held_transform(rig, row), row["size"], ["R Hand", "R Finger"]))
		_expect(worst == 0, "%s in %s: no body vertex inside the %s (%d)" % [staff.posts[index].person, staff.posts[index].clip, staff.posts[index].prop, worst])
		var hand: Vector3 = rig.get_bone_world_position(VenueStaff.HAND_BONE)
		var top: Vector3 = VenueStaff.held_transform(rig, row) * Vector3(0.0, float((row["size"] as Vector3).y), 0.0)
		_expect(absf(top.y - hand.y) < 0.15 and Vector2(top.x - hand.x, top.z - hand.z).length() < 0.25, "the %s hangs from the hand" % staff.posts[index].prop)
	floor.queue_free()


func _test_opens_banner_shows_whole() -> void:
	## Operator 13/12/2026: "tá ufc bjj ope nas grades": the askew panel crossed its banner.
	var holder: Node3D = Node3D.new()
	root.add_child(holder)
	var size: Vector3 = Vector3(UfcOpensProps.PANEL_M - 0.04, UfcOpensProps.PANEL_HEIGHT_M, 0.7)
	var panel: Node3D = TripoVenueModel.place(holder, "props/ufc-bjj-opens-barrier", Transform3D.IDENTITY, size, UfcOpensProps.PANEL_HEADING)
	var mesh: MeshInstance3D = panel.find_children("*", "MeshInstance3D", true, false)[0] as MeshInstance3D
	var local: Transform3D = TripoVenueModel.relative_transform(mesh, panel)
	var proud: float = 0.0
	for vertex: Vector3 in mesh.mesh.get_faces():
		var point: Vector3 = local * vertex
		if point.y > 0.45 and point.y < 0.76 and absf(point.x) < 0.9:
			proud = maxf(proud, absf(point.z))
	_expect(proud < UfcOpensProps.BANNER_OFF_M, "the Opens barrier stays behind its banner print (%.3f m)" % proud)
	holder.free()
