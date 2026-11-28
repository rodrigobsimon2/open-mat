extends SceneTree
## Ocular binding and diffuse contrast. Appearance remains the operator's review.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	for tint: Color in [Color.BLUE, Color.RED]:
		var rig: FighterRig = FighterRig.new()
		root.add_child(rig)
		rig.setup(tint)
		rig.pose_clip_at("AA000_00_A", true, 0.0)
		_test_ocular_surfaces(rig)
		_test_eyelash_card(rig)
		_test_contact_spheres(rig)
		_test_original_textures(rig, tint)
		rig.free()
	print("Godot eye tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_ocular_surfaces(rig: FighterRig) -> void:
	var count: int = 0
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if "yVFighterEye" not in mesh.mesh.resource_name:
			continue
		count += 1
		var material: StandardMaterial3D = mesh.get_active_material(0) as StandardMaterial3D
		_expect(material != null, "active ocular surface uses diffuse material")
		if material == null:
			continue
		_expect(material.shading_mode == BaseMaterial3D.SHADING_MODE_UNSHADED, "ocular diffuse bypasses scene lighting")
		_expect(material.specular_mode == BaseMaterial3D.SPECULAR_DISABLED, "white specular cannot obscure pupil")
		_expect(is_equal_approx(material.roughness, 0.65), "ocular roughness is stable")
		_expect(material.albedo_texture.resource_path == FighterRig.EYE_DIFFUSE_PATH, "original texture reaches active surface")
		_test_pupil_uvs(mesh, material.albedo_texture.get_image())
		_test_no_generated_lods(mesh)
	_expect(count == 1, "one original ocular mesh containing both eyes")


func _test_eyelash_card(rig: FighterRig) -> void:
	## 001_t.ymx is the eyelash card; opaque white it caused the white-eye report.
	var count: int = 0
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if FighterRig.EYELASH_MESH_TAG not in mesh.mesh.resource_name:
			continue
		count += 1
		var material: StandardMaterial3D = mesh.material_override as StandardMaterial3D
		_expect(material.transparency == BaseMaterial3D.TRANSPARENCY_ALPHA, "eyelash card is alpha blended")
		_expect(material.albedo_texture != null and material.albedo_texture.resource_path == FighterRig.EYELASH_DIFFUSE_PATH, "eyelash card samples original 001_eyelash")
		var image: Image = material.albedo_texture.get_image()
		_expect(image.get_pixel(0, 0).a < 0.1, "eyelash card is transparent between strands")
	_expect(count == 1, "exactly one eyelash card mesh, got %d" % count)


func _test_no_generated_lods(mesh: MeshInstance3D) -> void:
	## Godot's generated LODs dropped both central pupil vertices (24/11/2026).
	for surface: int in range(mesh.mesh.get_surface_count()):
		var info: Dictionary = RenderingServer.mesh_get_surface(mesh.mesh.get_rid(), surface)
		var lods: Array = info.get("lods", [])
		_expect(lods.is_empty(), "ocular surface %d has no generated LOD (got %d)" % [surface, lods.size()])


func _test_pupil_uvs(mesh: MeshInstance3D, image: Image) -> void:
	var arrays: Array = mesh.mesh.surface_get_arrays(0)
	var positions: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var uvs: PackedVector2Array = arrays[Mesh.ARRAY_TEX_UV]
	var pupils: int = 0
	for index: int in range(uvs.size()):
		if uvs[index].distance_to(Vector2(0.5, 0.5)) > 0.002:
			continue
		pupils += 1
		var point: Vector2i = Vector2i(uvs[index] * Vector2(image.get_size()))
		var pixel: Color = image.get_pixelv(point)
		_expect(pixel.r < 0.05 and pixel.g < 0.05 and pixel.b < 0.05, "front pupil UV samples recovered dark diffuse")
		_expect(positions[index].z > 0.13, "pupil belongs to front ocular cap")
	_test_front_winding(arrays, positions, uvs)
	_expect(pupils == 2, "left and right pupils have central UV vertices")


func _test_contact_spheres(rig: FighterRig) -> void:
	var spheres: Array[Vector4] = rig.get_contact_world_spheres()
	_expect(not spheres.is_empty(), "YCX world contacts exposed")
	var lowest: float = INF
	for sphere: Vector4 in spheres:
		_expect(sphere.w > 0.0 and sphere.is_finite(), "finite world sphere with positive radius")
		lowest = minf(lowest, sphere.y - sphere.w)
	_expect(is_equal_approx(lowest, rig.get_min_contact_world_y()), "cage and floor share current contact transforms")


func _test_front_winding(arrays: Array, positions: PackedVector3Array, uvs: PackedVector2Array) -> void:
	var indices: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var normals: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
	var count: int = 0
	for index: int in range(0, indices.size(), 3):
		var a: int = indices[index]
		var b: int = indices[index + 1]
		var c: int = indices[index + 2]
		if minf(uvs[a].distance_to(Vector2(0.5, 0.5)), minf(uvs[b].distance_to(Vector2(0.5, 0.5)), uvs[c].distance_to(Vector2(0.5, 0.5)))) > 0.002:
			continue
		count += 1
		var face_normal: Vector3 = (positions[b] - positions[a]).cross(positions[c] - positions[a]).normalized()
		_expect(face_normal.dot(normals[a]) < -0.95, "front pupil has Godot clockwise winding and outward vertex normal")
	_expect(count == 32, "all triangles around both pupils are present")


func _test_original_textures(rig: FighterRig, tint: Color) -> void:
	## Original 001 textures (tools/export_fighter_textures.py) replace the flat debug colours.
	var skin: int = 0
	var trunks: int = 0
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		var material: StandardMaterial3D = mesh.material_override as StandardMaterial3D
		if material == null:
			continue
		var mesh_name: String = mesh.mesh.resource_name
		if "yVFighterSkin" in mesh_name:
			skin += 1
			_expect(
				material.albedo_texture != null and material.albedo_texture.resource_path.ends_with("skin_diffuse.png"),
				"%s uses the original skin atlas" % mesh_name
			)
			_expect(material.roughness_texture != null, "%s roughness from original specular" % mesh_name)
			_expect(
				material.normal_enabled and is_equal_approx(material.normal_scale, FighterRig.SKIN_NORMAL_SCALE),
				"%s original normal map at tuned strength" % mesh_name
			)
		elif "shorts_" in mesh_name:
			trunks += 1
			_expect(material.albedo_color == tint, "%s keeps the corner colour" % mesh_name)
			_expect(material.normal_enabled, "%s original fabric normals" % mesh_name)
	_expect(skin >= 16 and trunks == 7, "all skin and trunks meshes textured")
