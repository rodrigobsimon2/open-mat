class_name EmptyStadium
extends Node3D
## Original venue architecture; crowd/entourage/FX pools are not instantiated.
## Material mappings and extraction provenance live beside the exported GLB.

const STADIUM_GLB: String = "res://assets/stadium/stadium.glb"
const MATERIALS_PATH: String = "res://assets/stadium/stadium_materials.json"
const MANIFEST_PATH: String = "res://assets/stadium/manifest.json"
const TEXTURES_ROOT: String = "res://assets/stadium/textures/"
var visual: Node3D
var mesh_count: int = 0
var textured_mesh_count: int = 0
var _materials: Dictionary[String, StandardMaterial3D] = {}
var _alpha_meshes: PackedStringArray = PackedStringArray()


func _ready() -> void:
	var scene: PackedScene = load(STADIUM_GLB) as PackedScene
	if scene == null:
		push_error("EmptyStadium: expected exported PackedScene at %s" % STADIUM_GLB)
		return
	visual = scene.instantiate() as Node3D
	visual.name = "VenueArchitecture"
	add_child(visual)
	var manifest: Variant = JSON.parse_string(FileAccess.get_file_as_string(MANIFEST_PATH))
	if manifest is Dictionary:
		_alpha_meshes = PackedStringArray(manifest.get("alpha_meshes", []))
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(MATERIALS_PATH))
	if not parsed is Dictionary:
		push_error("EmptyStadium: expected mesh-to-texture mapping at %s" % MATERIALS_PATH)
		return
	_bind_architecture(visual, parsed)


func _bind_architecture(node: Node, mapping: Dictionary) -> void:
	if node is MeshInstance3D:
		var mesh: MeshInstance3D = node as MeshInstance3D
		mesh_count += 1
		var texture_name: String = str(mapping.get(String(mesh.name), ""))
		mesh.material_override = _material_for(texture_name, String(mesh.name) in _alpha_meshes)
		if texture_name != "":
			textured_mesh_count += 1
	for child: Node in node.get_children():
		_bind_architecture(child, mapping)


func _material_for(texture_name: String, alpha: bool = false) -> StandardMaterial3D:
	var key: String = texture_name + (":alpha" if alpha else ":opaque")
	if _materials.has(key):
		return _materials[key]
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.roughness = 0.9
	material.cull_mode = BaseMaterial3D.CULL_DISABLED
	if alpha:
		material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR
		material.alpha_scissor_threshold = 0.35
	if texture_name != "":
		material.albedo_texture = load(TEXTURES_ROOT + texture_name) as Texture2D
	else:
		material.albedo_color = Color(0.16, 0.18, 0.21)
	_materials[key] = material
	return material
