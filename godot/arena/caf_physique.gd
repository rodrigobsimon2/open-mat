class_name CafPhysique
extends RefCounted
## Create-A-Fighter body shape, ported from the original (REA, docs/criar_lutador.md):
## - 0x82a3eb50: the HEIGHT/PHYSIQUE grid is 41x41 cells, X = cell*2.5, Y = (40-cell)*2.5;
## - 0x827eb5b8: four corner weights clamp(±(X-50) ± (Y-50), 0, 100);
## - 0x827eb6a8: per slot, mean of the 4 corners + Σ weight*0.01*(corner - mean);
## - 0x82d4f948: slot i is the bone of the 27-entry Ragdoll_Bip list (c_p_b.cpb order);
## - 0x827e85b8: model scale = height_cm * 0.0054054055 (height / 185 cm).
## Each slot scales/offsets only its own skinned vertices (the parent scale does not
## carry to children, or Pelvis x1.2 would enlarge the whole body), so the result is
## baked into the Skin bind poses: bind' = M_slot * bind.
## Example: CafPhysique.apply(rig, 75.0, 50.0, 190)

const TABLE_PATH: String = "res://assets/caf/caf_physique.json"
const HEIGHT_SCALE_PER_CM: float = 0.0054054055
const GRID_CELLS: int = 40
const GRID_STEP: float = 2.5
const CM_TO_M: float = 0.01
const ORIGINAL_BINDS_META: StringName = &"caf_original_binds"
## Bone -> how much thicker this body is than the default one (grid centre,
## 185 cm), once read by the calibrated contact capsules (removed 05/12/2026; unused).
const CONTACT_SCALE_META: StringName = &"caf_contact_scale"
const REFERENCE_CELL_VALUE: float = 50.0
const REFERENCE_HEIGHT_CM: int = 185

static var _table: Dictionary = {}


static func table() -> Dictionary:
	if _table.is_empty():
		var file: FileAccess = FileAccess.open(TABLE_PATH, FileAccess.READ)
		if file != null:
			_table = JSON.parse_string(file.get_as_text())
	return _table


static func cell_to_value(cell: int) -> float:
	return clampf(cell * GRID_STEP, 0.0, 100.0)


static func corner_weights(x: float, y: float) -> PackedFloat32Array:
	## 0x827eb5b8 byte order: [+X+Y, +X-Y, -X+Y, -X-Y].
	return PackedFloat32Array(
		[
			clampf((x - 50.0) + (y - 50.0), 0.0, 100.0),
			clampf((x - 50.0) + (50.0 - y), 0.0, 100.0),
			clampf((50.0 - x) + (y - 50.0), 0.0, 100.0),
			clampf((50.0 - x) + (50.0 - y), 0.0, 100.0),
		]
	)


static func blend(x: float, y: float) -> Array[Dictionary]:
	## Per slot {"t": Vector3 cm (game axes), "s": Vector4 (w, x, y, z)}.
	var corners: Array = table().get("corners", [])
	var weights: PackedFloat32Array = corner_weights(x, y)
	var result: Array[Dictionary] = []
	if corners.size() != 4:
		return result
	for slot: int in range((corners[0] as Array).size()):
		var rows: Array[PackedFloat32Array] = []
		var mean: PackedFloat32Array = PackedFloat32Array([0, 0, 0, 0, 0, 0, 0])
		for corner: int in range(4):
			var entry: Dictionary = corners[corner][slot]
			var row: PackedFloat32Array = PackedFloat32Array(entry["t"] + entry["s"])
			rows.append(row)
			for i: int in range(7):
				mean[i] += row[i] * 0.25
		var out: PackedFloat32Array = mean.duplicate()
		for corner: int in range(4):
			var w: float = weights[corner] * 0.01
			for i: int in range(7):
				out[i] += w * (rows[corner][i] - mean[i])
		result.append(
			{
				"t": Vector3(out[0], out[1], out[2]),
				"s": Vector4(out[3], out[4], out[5], out[6]),
			}
		)
	return result


static func height_scale(height_cm: int) -> float:
	return height_cm * HEIGHT_SCALE_PER_CM


static func slot_transform(entry: Dictionary) -> Transform3D:
	## Game bone space -> Godot bone space: the exporter's basis change diag(1,-1,-1)
	## keeps a diagonal scale and maps an offset (x, y, z) cm to (x, -y, -z) m.
	var s: Vector4 = entry["s"]
	var t: Vector3 = entry["t"]
	var scale: Vector3 = Vector3(s.y, s.z, s.w) * s.x
	return Transform3D(Basis.from_scale(scale), Vector3(t.x, -t.y, -t.z) * CM_TO_M)


static func slot_transforms(x: float, y: float) -> Dictionary:
	## Bone name -> Transform3D; the head alignment slot belongs to CAF heads only.
	var names: Array = table().get("slots", [])
	var skip: int = int(table().get("head_alignment_slot", -1))
	var blended: Array[Dictionary] = blend(x, y)
	var by_bone: Dictionary = {}
	for slot: int in range(mini(names.size(), blended.size())):
		if slot != skip:
			by_bone[names[slot]] = slot_transform(blended[slot])
	return by_bone


static func apply(rig: FighterRig, x: float, y: float, height_cm: int) -> int:
	## Returns how many skin binds were reshaped (0 when the rig has no skins).
	if rig == null or rig.skeleton == null:
		return 0
	var model: Node3D = rig.get_node_or_null("ModelRoot") as Node3D
	if model != null:
		model.scale = Vector3.ONE * height_scale(height_cm)
	var by_bone: Dictionary = slot_transforms(x, y)
	rig.set_meta(CONTACT_SCALE_META, contact_scales(x, y, height_cm))
	var changed: int = 0
	for mesh: MeshInstance3D in _skinned_meshes(rig):
		changed += _reshape_skin(mesh, rig.skeleton, by_bone)
	return changed


static func contact_scales(x: float, y: float, height_cm: int) -> Dictionary:
	## Bone -> cross-section scale of this body over the default body: the
	## slot's Y/Z scale (0x827eb6a8) times the height scale (0x827e85b8).
	## Example: contact_scales(50.0, 50.0, 185)["Bip L Thigh"] -> 1.0
	var reference: Dictionary = slot_transforms(REFERENCE_CELL_VALUE, REFERENCE_CELL_VALUE)
	var height: float = height_scale(height_cm) / height_scale(REFERENCE_HEIGHT_CM)
	var shaped: Dictionary = slot_transforms(x, y)
	var scales: Dictionary = {}
	for bone: String in shaped.keys():
		var body: Vector3 = (shaped[bone] as Transform3D).basis.get_scale()
		var base: Vector3 = (reference[bone] as Transform3D).basis.get_scale()
		var across: float = absf(body.y) + absf(body.z)
		var base_across: float = absf(base.y) + absf(base.z)
		scales[bone] = (across / base_across if base_across > 0.0001 else 1.0) * height
	return scales


static func _skinned_meshes(root: Node) -> Array[MeshInstance3D]:
	var found: Array[MeshInstance3D] = []
	for child: Node in root.get_children():
		if child is MeshInstance3D and (child as MeshInstance3D).skin != null:
			found.append(child)
		found.append_array(_skinned_meshes(child))
	return found


static func _reshape_skin(mesh: MeshInstance3D, skeleton: Skeleton3D, by_bone: Dictionary) -> int:
	# Imported skins are shared by both fighters: give each mesh its own copy once.
	if not mesh.has_meta(ORIGINAL_BINDS_META):
		mesh.skin = mesh.skin.duplicate()
		var originals: Array[Transform3D] = []
		for bind: int in range(mesh.skin.get_bind_count()):
			originals.append(mesh.skin.get_bind_pose(bind))
		mesh.set_meta(ORIGINAL_BINDS_META, originals)
	var originals_meta: Array = mesh.get_meta(ORIGINAL_BINDS_META)
	var changed: int = 0
	for bind: int in range(mesh.skin.get_bind_count()):
		var bone_name: String = String(mesh.skin.get_bind_name(bind))
		if bone_name.is_empty():
			var bone: int = mesh.skin.get_bind_bone(bind)
			bone_name = skeleton.get_bone_name(bone) if bone >= 0 else ""
		var original: Transform3D = originals_meta[bind]
		if by_bone.has(bone_name):
			mesh.skin.set_bind_pose(bind, (by_bone[bone_name] as Transform3D) * original)
			changed += 1
		else:
			mesh.skin.set_bind_pose(bind, original)
	return changed
