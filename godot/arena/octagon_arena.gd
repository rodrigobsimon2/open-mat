class_name OctagonArena
extends Node3D
## Loads octagon.glb (visual) and builds native 9-box StaticBody3D collision
## from octagon_colliders.json (octagon.ycx converted to meters / Y-up).

const CAGE_GLB_PATH: String = "res://assets/cage/octagon.glb"
const COLLIDERS_JSON_PATH: String = "res://assets/cage/octagon_colliders.json"
const MATERIALS_JSON_PATH: String = "res://assets/cage/octagon_materials.json"
const TEXTURES_DIR: String = "res://assets/cage/textures/"


func _ready() -> void:
	_spawn_visual_cage()
	_spawn_collision_boxes()


func _spawn_visual_cage() -> void:
	var packed: PackedScene = load(CAGE_GLB_PATH) as PackedScene
	if packed == null:
		push_warning("OctagonArena: could not load %s" % CAGE_GLB_PATH)
		return
	var visual: Node3D = packed.instantiate() as Node3D
	visual.name = "OctagonVisual"
	add_child(visual)
	_apply_cage_textures(visual)


func _apply_cage_textures(visual: Node3D) -> void:
	if not FileAccess.file_exists(MATERIALS_JSON_PATH):
		return
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(MATERIALS_JSON_PATH))
	if not (parsed is Dictionary):
		return
	var mat_cache: Dictionary = {}
	_bind_textures_recursive(visual, parsed as Dictionary, mat_cache)


func _bind_textures_recursive(node: Node, mapping: Dictionary, mat_cache: Dictionary) -> void:
	if node is MeshInstance3D and mapping.has(node.name):
		var mi: MeshInstance3D = node as MeshInstance3D
		var tex_file: String = str(mapping[node.name])
		var lower: String = tex_file.to_lower()
		if "shadow" in lower:
			mi.visible = false
		else:
			if not mat_cache.has(tex_file):
				mat_cache[tex_file] = _build_cage_material(tex_file)
			var mat: StandardMaterial3D = mat_cache[tex_file] as StandardMaterial3D
			if mat != null:
				mi.material_override = mat
	for child: Node in node.get_children():
		_bind_textures_recursive(child, mapping, mat_cache)


func _build_cage_material(tex_file: String) -> StandardMaterial3D:
	var lower: String = tex_file.to_lower()
	var mat: StandardMaterial3D = StandardMaterial3D.new()
	if lower == "g_a_00_blue.dds":
		mat.albedo_color = Color(0.24, 0.27, 0.32)
		mat.roughness = 0.92
		return mat
	var tex: Texture2D = load(TEXTURES_DIR + tex_file) as Texture2D
	if tex == null:
		return null
	mat.albedo_texture = tex
	mat.roughness = 0.85
	if lower.begins_with("cage_") or lower.begins_with("lattice_"):
		mat.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR
		mat.alpha_scissor_threshold = 0.4
		mat.cull_mode = BaseMaterial3D.CULL_DISABLED
	elif lower.begins_with("mat_line") or lower.begins_with("mat_nuime"):
		mat.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	return mat


func _spawn_collision_boxes() -> void:
	if not FileAccess.file_exists(COLLIDERS_JSON_PATH):
		return
	var text: String = FileAccess.get_file_as_string(COLLIDERS_JSON_PATH)
	var parsed: Variant = JSON.parse_string(text)
	if not (parsed is Dictionary):
		return
	var body: StaticBody3D = StaticBody3D.new()
	body.name = "OctagonCollision"
	add_child(body)
	var entries: Array = parsed.get("colliders", [])
	for index: int in range(entries.size()):
		var item: Dictionary = entries[index]
		body.add_child(_make_box_shape(item, index))


func _make_box_shape(item: Dictionary, index: int) -> CollisionShape3D:
	var pos: Array = item["position_m"]
	var rot: Array = item["rotation_xyzw"]
	var sz: Array = item["size_m"]
	var box: BoxShape3D = BoxShape3D.new()
	box.size = Vector3(float(sz[0]), float(sz[1]), float(sz[2]))
	var node: CollisionShape3D = CollisionShape3D.new()
	node.name = "Wall_%d" % index
	node.shape = box
	node.position = Vector3(float(pos[0]), float(pos[1]), float(pos[2]))
	node.quaternion = Quaternion(float(rot[0]), float(rot[1]), float(rot[2]), float(rot[3])).normalized()
	return node
