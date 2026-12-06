extends SceneTree
## Compression shorts under the fight shorts (CompressionShorts): the inside of
## the trunks and the thighs they cover are opaque from every side. How it
## looks stays the operator's review.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_fighter("fighter_blue", {})
	_test_fighter("face_04", {"trunks_kit": CafTrunksKits.ids()[0]})
	_test_fighter("face_00", {"standard_uniform": true})
	_test_thighs_mesh()
	_test_officials()
	await _test_redress_and_physique()
	await _test_background()
	print("Godot compression tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _dressed(character: String, appearance: Dictionary) -> FighterRig:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, character, appearance)
	return rig


func _part(rig: FighterRig, part: String) -> MeshInstance3D:
	for node: Node in rig.skeleton.get_children():
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh != null and CafCharacter.part_of(mesh.mesh.resource_name) == part:
			return mesh
	return null


func _thighs(rig: FighterRig) -> Array[MeshInstance3D]:
	var found: Array[MeshInstance3D] = []
	for node: Node in rig.skeleton.get_children():
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh != null and mesh.mesh.resource_name == CompressionShorts.THIGHS_NAME:
			found.append(mesh)
	return found


func _opaque_and_dark(material: StandardMaterial3D) -> bool:
	return (
		material != null
		and material.transparency == BaseMaterial3D.TRANSPARENCY_DISABLED
		and material.albedo_texture == null
		and material.albedo_color.v < 0.08
		and is_equal_approx(material.albedo_color.a, 1.0)
	)


func _test_fighter(character: String, appearance: Dictionary) -> void:
	var rig: FighterRig = _dressed(character, appearance)
	var trunks: MeshInstance3D = _part(rig, CafCharacter.TRUNKS_PART)
	var outside: StandardMaterial3D = trunks.material_override as StandardMaterial3D
	var inside: StandardMaterial3D = outside.next_pass as StandardMaterial3D
	_expect(outside.cull_mode == BaseMaterial3D.CULL_BACK, "%s: the trunks' print stays on the outside" % character)
	_expect(_opaque_and_dark(inside), "%s: the trunks have an opaque dark inside" % character)
	_expect(inside != null and inside.cull_mode == BaseMaterial3D.CULL_FRONT, "%s: the inside is the trunks' back faces" % character)
	var thighs: Array[MeshInstance3D] = _thighs(rig)
	_expect(thighs.size() == 1, "%s: one lycra mesh under the trunks (%d)" % [character, thighs.size()])
	if thighs.size() == 1:
		var legs: MeshInstance3D = _part(rig, CafCharacter.LEGS_PART)
		var lycra: StandardMaterial3D = thighs[0].material_override as StandardMaterial3D
		_expect(_opaque_and_dark(lycra) and lycra.roughness < 0.5, "%s: plain dark glossy lycra" % character)
		_expect(lycra.cull_mode == BaseMaterial3D.CULL_BACK, "%s: lycra drawn once" % character)
		_expect(thighs[0].skin == legs.skin and thighs[0].get_parent() == rig.skeleton, "%s: lycra follows the legs' bones" % character)
	rig.free()


func _used_vertices(mesh: ArrayMesh) -> PackedVector3Array:
	var arrays: Array = mesh.surface_get_arrays(0)
	var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var used: PackedVector3Array = PackedVector3Array()
	for index: int in arrays[Mesh.ARRAY_INDEX] as PackedInt32Array:
		used.append(vertices[index])
	return used


func _test_thighs_mesh() -> void:
	## Geometry: from the open top of the legs down to just above the hem, on
	## both legs, and clear of the cloth.
	var rig: FighterRig = _dressed("face_04", {})
	var legs: ArrayMesh = _part(rig, CafCharacter.LEGS_PART).mesh as ArrayMesh
	var trunks: ArrayMesh = _part(rig, CafCharacter.TRUNKS_PART).mesh as ArrayMesh
	var lycra: ArrayMesh = CompressionShorts.thighs(legs, trunks)
	_expect(lycra == _thighs(rig)[0].mesh, "the lycra mesh is built once per legs mesh")
	var used: PackedVector3Array = _used_vertices(lycra)
	var cloth: TriangleMesh = trunks.generate_triangle_mesh()
	var hem_y: float = trunks.get_aabb().position.y
	var lowest: float = INF
	var highest: float = -INF
	var sides: Vector2i = Vector2i.ZERO
	for vertex: Vector3 in used:
		lowest = minf(lowest, vertex.y)
		highest = maxf(highest, vertex.y)
		sides += Vector2i(1, 0) if vertex.x < 0.0 else Vector2i(0, 1)
	_expect(used.size() >= 300 and sides.x == sides.y, "both thighs are covered (%d corners)" % used.size())
	_expect(lowest > hem_y and lowest < hem_y + 0.08, "lycra ends just above the hem (%.3f, hem %.3f)" % [lowest, hem_y])
	_expect(highest > legs.get_aabb().end.y - 0.005, "lycra reaches the open top of the legs (%.3f)" % highest)
	var clearance: float = INF
	var arrays: Array = legs.surface_get_arrays(0)
	var covered: PackedByteArray = CompressionShorts.covered_vertices(arrays, trunks)
	var skin: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var normals: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
	var hidden_all: bool = true
	for index: int in range(skin.size()):
		if skin[index].y > hem_y + 0.09:
			hidden_all = hidden_all and covered[index] == 1
		var hit: Dictionary = cloth.intersect_ray(skin[index], normals[index])
		if covered[index] == 1 and not hit.is_empty():
			clearance = minf(clearance, skin[index].distance_to(hit["position"]))
	_expect(hidden_all, "every leg vertex well above the hem counts as covered (crotch included)")
	_expect(clearance > CompressionShorts.SKIN_OFFSET_M * 4.0, "lycra stays inside the trunks at rest (%.4f m)" % clearance)
	_expect(covered[_lowest_index(skin)] == 0, "the shins stay skin")
	rig.free()


func _lowest_index(vertices: PackedVector3Array) -> int:
	var lowest: int = 0
	for index: int in range(vertices.size()):
		if vertices[index].y < vertices[lowest].y:
			lowest = index
	return lowest


func _test_officials() -> void:
	## Trousers cover the legs: no lycra, and no second pass to fade (CameraFade).
	var black: Color = Referee.OFFICIAL_BLACK
	var rig: FighterRig = _dressed(Referee.CHARACTER, {"shirt": black, "trunks": black, "trousers": black, "socks": black})
	var trunks: MeshInstance3D = _part(rig, CafCharacter.TRUNKS_PART)
	_expect(_thighs(rig).is_empty(), "officials wear no lycra")
	_expect(trunks == null or (trunks.material_override as StandardMaterial3D).next_pass == null, "officials' spats keep one pass")
	_expect(CompressionShorts.wear(null, null) == null, "missing legs or trunks: nothing worn")
	rig.free()


func _test_redress_and_physique() -> void:
	var rig: FighterRig = _dressed("fighter_blue", {})
	CafCharacter.dress(rig, "face_03", {"trunks_kit": CafTrunksKits.ids()[0]})
	await process_frame
	_expect(_thighs(rig).size() == 1, "dressing again leaves one lycra mesh")
	var before: Skin = _thighs(rig)[0].skin
	_expect(CafPhysique.apply(rig, 100, 100, 190) > 0, "physique still reshapes")
	_expect(_thighs(rig)[0].skin != before, "the lycra is reshaped with the body (own skin copy)")
	rig.free()


func _test_background() -> void:
	## Background bouts (IbjjfBackgroundBouts.simplify) drop both pieces.
	var rig: FighterRig = _dressed("fighter_red", {})
	IbjjfBackgroundBouts.simplify(rig)
	await process_frame
	_expect(_thighs(rig).is_empty(), "background fighters wear no lycra mesh")
	var trunks: StandardMaterial3D = _part(rig, CafCharacter.TRUNKS_PART).material_override as StandardMaterial3D
	_expect(trunks.next_pass == null, "background trunks keep one pass")
	rig.free()
