extends SceneTree
## Turns the Blender export of the base human (tools/blender/
## build_human_base.py) into assets/humans/parts/<part>.res (HumanPart).
## The .glb holds every morph in full for every vertex; only the vertices a
## morph moves are kept here.
## Usage: godot --headless --path godot -s tools/build_human_parts.gd [-- <base_body.glb>]

const SOURCE: String = "../analysis/cache/humans/base_body.glb"
const OUT: String = "res://assets/humans/parts/"
## Exported by MPFB but never worn.
const UNUSED: Array[String] = ["human_tongue", "human_hair_short03"]
## Offsets shorter than this (metres) are dropped.
const STILL_M: float = 0.00005


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	var path: String = args[0] if not args.is_empty() else ProjectSettings.globalize_path("res://").path_join(SOURCE)
	quit(_build(path))


func _build(path: String) -> int:
	var document: GLTFDocument = GLTFDocument.new()
	var state: GLTFState = GLTFState.new()
	var failure: Error = document.append_from_file(path, state)
	if failure != OK:
		push_error("cannot read %s (error %d); run tools/blender/build_human_base.py" % [path, failure])
		return 1
	DirAccess.make_dir_recursive_absolute(OUT)
	var scene: Node = document.generate_scene(state)
	var skeleton: Skeleton3D = scene.find_children("*", "Skeleton3D", true, false)[0] as Skeleton3D
	for node: Node in scene.find_children("*", "", true, false):
		if (node is MeshInstance3D or node is ImporterMeshInstance3D) and not String(node.name) in UNUSED:
			_save(node, skeleton)
	scene.free()
	return 0


func _save(node: Node, skeleton: Skeleton3D) -> void:
	var part: HumanPart = HumanPart.new()
	part.skin = _named_skin(node.get("skin") as Skin, skeleton)
	var source: ImporterMesh = _importer_mesh(node)
	for surface: int in source.get_surface_count():
		_append(part, source, surface)
	var path: String = OUT + String(node.name) + ".res"
	var failure: Error = ResourceSaver.save(part, path, ResourceSaver.FLAG_COMPRESS)
	print("%s: %s, %d morphs (error %d)" % [path, part.slots, part.morph_names().size(), failure])


static func _importer_mesh(node: Node) -> ImporterMesh:
	if node is ImporterMeshInstance3D:
		return (node as ImporterMeshInstance3D).mesh
	return ImporterMesh.from_mesh((node as MeshInstance3D).mesh)


static func _named_skin(source: Skin, skeleton: Skeleton3D) -> Skin:
	## Binds by bone name: a skin read at run time only has this file's bone
	## indices, and the fighter rig looks its bones up by name.
	var skin: Skin = Skin.new()
	for bind: int in source.get_bind_count():
		var bone_name: String = String(source.get_bind_name(bind))
		if bone_name.is_empty():
			bone_name = skeleton.get_bone_name(source.get_bind_bone(bind))
		skin.add_named_bind(bone_name, source.get_bind_pose(bind))
	return skin


static func _append(part: HumanPart, source: ImporterMesh, surface: int) -> void:
	var arrays: Array = source.get_surface_arrays(surface)
	var material: Material = source.get_surface_material(surface)
	part.slots.append(material.resource_name.get_slice(".", 0) if material != null else "skin")
	part.surfaces.append(arrays)
	var morphs: Dictionary = {}
	for shape: int in source.get_blend_shape_count():
		var moved: Array = _sparse(arrays, source.get_surface_blend_shape_arrays(surface, shape))
		if not (moved[0] as PackedInt32Array).is_empty():
			morphs[String(source.get_blend_shape_name(shape))] = moved
	part.morphs.append(morphs)


static func _sparse(base: Array, shape: Array) -> Array:
	var points: PackedVector3Array = base[Mesh.ARRAY_VERTEX]
	var normals: PackedVector3Array = base[Mesh.ARRAY_NORMAL]
	var shape_points: PackedVector3Array = shape[Mesh.ARRAY_VERTEX]
	var shape_normals: PackedVector3Array = shape[Mesh.ARRAY_NORMAL]
	var moved: PackedInt32Array = []
	var offsets: PackedVector3Array = []
	var turns: PackedVector3Array = []
	for vertex: int in points.size():
		var offset: Vector3 = shape_points[vertex] - points[vertex]
		if offset.length() < STILL_M:
			continue
		moved.append(vertex)
		offsets.append(offset)
		turns.append(shape_normals[vertex] - normals[vertex] if shape_normals.size() == normals.size() else Vector3.ZERO)
	return [moved, offsets, turns]
