class_name GenericBaseBody
extends RefCounted
## The generated generic body (operator 07/12/2026: "um corpo generico mesmo
## que vai servir de base para nossos modelos") worn in place of the CAF skin
## parts. tools/blender/rig_generic_body.py rigs it on the CAF skeleton and
## splits it into five surfaces by what covers it in the reference fighter:
## "skin" always shows; "torso" and "sleeves" hide under the rash guard (the
## sleeves only under long sleeves); "shorts" hides under the fight shorts;
## "scalp" hides under the haircut's skin cap.
## The CAF garments and haircut stay on top, the rash guard and shorts pushed
## out where the generated skin bulges over them (garment_fit); the CAF skin,
## face and eyes hide.
## Example: CafCharacter.dress(rig, "fighter_blue", {"base_body": true})

const GLB_PATH: String = "res://assets/caf/base/generic_body.glb"
const REPORT_PATH: String = "res://assets/caf/base/generic_body.json"
const MESH_NAME: String = "GenericBaseBody"
## CAF parts the base body replaces: every skin-shaded piece and the eyes.
const SKIN_SHADERS: PackedStringArray = ["yVFighterSkin", "yVFighterEye", "yVFighterEasy"]
## Parts whose skin-shaded mesh is the haircut's scalp: kept with the hair,
## and laid on the generated skull (hair_fit).
const KEPT_KINDS: PackedStringArray = ["ha", "be", "mu"]
## CAF garments laid over the generated skin by the report's "garment_fit"
## (rash guard and fight shorts; tools/blender/rig_generic_body.py).
const GARMENT_PARTS: PackedStringArray = ["rg", "pa_s"]
## Garment vertices are matched to the report by rest position: grid cells of
## 1 mm, and a match within MATCH_M.
const CELLS_PER_M: float = 1000.0
const MATCH_M: float = 0.0001
const SKIN_ROUGHNESS: float = 0.6
const NORMAL_SCALE: float = 0.6

static var _report_cache: Dictionary = {}


static func available() -> bool:
	return ResourceLoader.exists(GLB_PATH)


static func replaces(mesh_name: String, part: String) -> bool:
	## True for the CAF meshes the base body takes the place of.
	## Example: replaces("..._mesh_0_bo_yVFighterSkin", "bo") -> true
	if part.get_slice("_", 0) in KEPT_KINDS:
		return false
	for shader: String in SKIN_SHADERS:
		if shader in mesh_name:
			return true
	return false


static func visible_slots(long_sleeves: bool, haircut: bool) -> PackedStringArray:
	## Surfaces left uncovered by the CAF uniform (rash guard + shorts) and
	## the haircut.
	## Example: visible_slots(false, true) -> ["skin", "sleeves"]
	var slots: PackedStringArray = ["skin"]
	if not long_sleeves:
		slots.append("sleeves")
	if not haircut:
		slots.append("scalp")
	return slots


static func tint_for(skin: Color) -> Color:
	## Albedo multiplier that turns the texture's mean skin into `skin`.
	var mean: Color = _mean_skin()
	return Color(skin.r / maxf(mean.r, 0.01), skin.g / maxf(mean.g, 0.01), skin.b / maxf(mean.b, 0.01))


static func wear(rig: FighterRig, colors: Dictionary, long_sleeves: bool) -> MeshInstance3D:
	## Hides the CAF skin parts on `rig` and adds the base body. Null when
	## the body is missing.
	if rig == null or rig.skeleton == null or not available():
		return null
	var haircut: bool = false
	var cells: Dictionary = garment_fit()
	for mesh: Node in rig.skeleton.get_children():
		if mesh is MeshInstance3D and (mesh as MeshInstance3D).mesh != null:
			var part: String = CafCharacter.part_of((mesh as MeshInstance3D).mesh.resource_name)
			haircut = haircut or part.begins_with("ha")
			_adapt(mesh as MeshInstance3D, part, cells)
	var material: StandardMaterial3D = skin_material(colors)
	if CafCharacter.attach_extra(rig, GLB_PATH, material, false) == 0:
		return null
	var body: MeshInstance3D = rig.skeleton.get_child(rig.skeleton.get_child_count() - 1) as MeshInstance3D
	body.name = MESH_NAME
	body.material_override = null
	_show_slots(body, material, visible_slots(long_sleeves, haircut))
	return body


static func _adapt(mesh: MeshInstance3D, part: String, cells: Dictionary) -> void:
	## One CAF part under the base body: skin hidden, garments fitted over the
	## generated skin, haircut laid on the generated skull.
	if replaces(mesh.mesh.resource_name, part):
		mesh.visible = false
	elif part in GARMENT_PARTS:
		fit_garment(mesh, cells)
	elif part.get_slice("_", 0) in KEPT_KINDS:
		_refit(mesh, hair_fit())
		if part == "ha":
			_drop_below(mesh, hair_fit(), hair_floor())


static func hair_fit() -> Transform3D:
	## Rest-space transform that lays the CAF haircut on the generated skull:
	## per-axis scale about the CAF head centre, then the shift between the
	## head centres (tools/blender/rig_generic_body.py, "hair_fit").
	var fit: Dictionary = _report().get("hair_fit", {})
	if fit.is_empty():
		return Transform3D.IDENTITY
	var center: Vector3 = _vector(fit["center"])
	var basis: Basis = Basis.from_scale(_vector(fit["scale"]))
	return Transform3D(basis, center + _vector(fit["offset"]) - basis * center)


static func _refit(mesh: MeshInstance3D, fit: Transform3D) -> void:
	## Moves the mesh in rest space before skinning: bind' = bind * fit.
	var skin: Skin = mesh.skin.duplicate() as Skin
	for bind: int in range(skin.get_bind_count()):
		skin.set_bind_pose(bind, skin.get_bind_pose(bind) * fit)
	mesh.skin = skin


static func hair_floor() -> float:
	## Rest height below which the fitted skin cap is only painted stubble.
	return float(_report().get("hair_fit", {}).get("floor", -INF))


static func _drop_below(mesh: MeshInstance3D, fit: Transform3D, floor_y: float) -> void:
	## Drops the cap triangles lying wholly below `floor_y` once fitted.
	var source: ArrayMesh = mesh.mesh as ArrayMesh
	var kept: ArrayMesh = ArrayMesh.new()
	for surface: int in range(source.get_surface_count()):
		var arrays: Array = source.surface_get_arrays(surface)
		arrays[Mesh.ARRAY_INDEX] = keep_above(arrays[Mesh.ARRAY_VERTEX], arrays[Mesh.ARRAY_INDEX], fit, floor_y)
		kept.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
		kept.surface_set_material(surface, source.surface_get_material(surface))
	kept.resource_name = source.resource_name
	mesh.mesh = kept


static func keep_above(points: PackedVector3Array, indices: PackedInt32Array, fit: Transform3D, floor_y: float) -> PackedInt32Array:
	## Triangle indices with at least one corner at or above `floor_y`.
	## Example: a triangle at y 1.5 with floor_y 1.6 is dropped.
	var kept: PackedInt32Array = []
	for start: int in range(0, indices.size(), 3):
		var highest: float = -INF
		for corner: int in range(3):
			highest = maxf(highest, (fit * points[indices[start + corner]]).y)
		if highest >= floor_y:
			kept.append_array(indices.slice(start, start + 3))
	return kept


static func garment_fit() -> Dictionary:
	## The report's garment offsets by 1 mm cell: Vector3i -> [[rest, offset], ...].
	var cells: Dictionary = {}
	for row: Array in _report().get("garment_fit", []):
		var point: Vector3 = Vector3(float(row[0]), float(row[1]), float(row[2]))
		var cell: Vector3i = Vector3i((point * CELLS_PER_M).floor())
		if not cells.has(cell):
			cells[cell] = []
		(cells[cell] as Array).append([point, Vector3(float(row[3]), float(row[4]), float(row[5]))])
	return cells


static func offset_at(cells: Dictionary, point: Vector3) -> Vector3:
	## Offset recorded for the garment vertex resting at `point` (ZERO if none).
	## Example: offset_at({Vector3i(0, 1600, 80): [[Vector3(0, 1.6, 0.08), Vector3(0, 0, 0.01)]]}, Vector3(0, 1.6, 0.08)) -> Vector3(0, 0, 0.01)
	var home: Vector3i = Vector3i((point * CELLS_PER_M).floor())
	for x: int in [0, -1, 1]:
		for y: int in [0, -1, 1]:
			for z: int in [0, -1, 1]:
				for entry: Array in cells.get(home + Vector3i(x, y, z), []):
					if (entry[0] as Vector3).distance_to(point) < MATCH_M:
						return entry[1]
	return Vector3.ZERO


static func fit_garment(mesh: MeshInstance3D, cells: Dictionary) -> void:
	## Moves the garment's rest vertices by their recorded offsets.
	if cells.is_empty() or not (mesh.mesh is ArrayMesh):
		return
	var source: ArrayMesh = mesh.mesh as ArrayMesh
	var fitted: ArrayMesh = ArrayMesh.new()
	for surface: int in range(source.get_surface_count()):
		var arrays: Array = source.surface_get_arrays(surface)
		var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
		for index: int in range(points.size()):
			points[index] += offset_at(cells, points[index])
		arrays[Mesh.ARRAY_VERTEX] = points
		fitted.add_surface_from_arrays(source.surface_get_primitive_type(surface), arrays)
		fitted.surface_set_material(surface, source.surface_get_material(surface))
	fitted.resource_name = source.resource_name
	mesh.mesh = fitted


static func _vector(values: Array) -> Vector3:
	return Vector3(float(values[0]), float(values[1]), float(values[2]))


static func skin_material(colors: Dictionary) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	var report: Dictionary = _report()
	var dir: String = REPORT_PATH.get_base_dir() + "/"
	if report.has("albedo"):
		material.albedo_texture = load(dir + String(report["albedo"])) as Texture2D
	if report.has("normal"):
		material.normal_enabled = true
		material.normal_texture = load(dir + String(report["normal"])) as Texture2D
		material.normal_scale = NORMAL_SCALE
	# Same tone as the CAF face atlas the haircut's cap is painted with (record
	# skin_tone), shaded like it by the CAF skin shade ("skin_tint").
	var tint: Color = colors.get("skin_tint", Color.WHITE)
	if colors.get("skin") is Color:
		material.albedo_color = tint_for(colors["skin"])
	elif colors.get("skin_tone") is Color:
		material.albedo_color = tint_for(colors["skin_tone"]) * tint
	else:
		material.albedo_color = tint
	FighterRig.add_skin_response(material, SKIN_ROUGHNESS)
	return material


static func _show_slots(body: MeshInstance3D, material: Material, slots: PackedStringArray) -> void:
	## Keeps only the uncovered surfaces, so covered skin is never drawn nor
	## shadowed under the cloth.
	var source: ArrayMesh = body.mesh as ArrayMesh
	var kept: ArrayMesh = ArrayMesh.new()
	for surface: int in range(source.get_surface_count()):
		if _slot_name(source, surface) in slots:
			kept.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, source.surface_get_arrays(surface))
			kept.surface_set_material(kept.get_surface_count() - 1, material)
	body.mesh = kept


static func _slot_name(mesh: Mesh, surface: int) -> String:
	var surface_material: Material = mesh.surface_get_material(surface)
	var slot: String = surface_material.resource_name if surface_material != null else ""
	return slot.get_slice(".", 0)


static func _report() -> Dictionary:
	# Parsed once: the garment offsets make the report large.
	if _report_cache.is_empty() and FileAccess.file_exists(REPORT_PATH):
		var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(REPORT_PATH))
		_report_cache = parsed if parsed is Dictionary else {}
	return _report_cache


static func _mean_skin() -> Color:
	var rgb: Array = _report().get("skin_average", [0.6, 0.48, 0.42])
	return Color(float(rgb[0]), float(rgb[1]), float(rgb[2]))
