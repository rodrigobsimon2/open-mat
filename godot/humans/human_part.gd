class_name HumanPart
extends Resource
## One piece of the base human (body, a garment, a haircut, eyes...): mesh
## arrays without blend shapes plus the morphs as sparse offsets, so the
## 110 morphs cost memory only where they move something and a fighter's
## mesh is mixed once, when it is put together (HumanAssembler).
## Written by tools/build_human_parts.gd from the Blender export.
## Example:
##   var part: HumanPart = load("res://assets/humans/parts/human_body.res")
##   var mesh: ArrayMesh = part.mixed({"male_muscle_max_weight_max": 0.5}, ["skin"])

@export var skin: Skin
## One per surface: the slot (material name in Blender) and its arrays.
@export var slots: PackedStringArray = []
@export var surfaces: Array[Array] = []
## One per surface: morph name -> [vertex indices, position offsets, normal offsets].
@export var morphs: Array[Dictionary] = []


func slot_index(slot: String) -> int:
	return slots.find(slot)


func mixed(weights: Dictionary, wanted: PackedStringArray = [], residual: PackedByteArray = []) -> ArrayMesh:
	## The slots in `wanted` (all when empty) as a mesh, one surface each, with
	## the morphs in `weights` mixed in. Unknown morph names are ignored.
	## `residual` (FaceResidual) corrects the head, and the eyes and lashes of a photo's face.
	var mesh: ArrayMesh = ArrayMesh.new()
	for index: int in slots.size():
		if not wanted.is_empty() and not slots[index] in wanted:
			continue
		var arrays: Array = mixed_arrays(index, weights)
		if FaceResidual.SURFACES.has(slots[index]) and not residual.is_empty():
			var whole: Array = FaceResidual.upper_lashes(arrays) if slots[index] == FaceResidual.LASHES else arrays
			arrays = FaceResidual.apply(whole, residual, slots[index])
		mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
		mesh.surface_set_name(mesh.get_surface_count() - 1, slots[index])
	return mesh


func mixed_arrays(surface: int, weights: Dictionary) -> Array:
	var arrays: Array = surfaces[surface].duplicate()
	var points: PackedVector3Array = (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).duplicate()
	var normals: PackedVector3Array = (arrays[Mesh.ARRAY_NORMAL] as PackedVector3Array).duplicate()
	for morph: String in weights:
		var weight: float = float(weights[morph])
		if is_zero_approx(weight) or not morphs[surface].has(morph):
			continue
		_add(points, normals, morphs[surface][morph], weight)
	for vertex: int in normals.size():
		normals[vertex] = normals[vertex].normalized()
	arrays[Mesh.ARRAY_VERTEX] = points
	arrays[Mesh.ARRAY_NORMAL] = normals
	return arrays


static func _add(points: PackedVector3Array, normals: PackedVector3Array, morph: Array, weight: float) -> void:
	var moved: PackedInt32Array = morph[0]
	var offsets: PackedVector3Array = morph[1]
	var turns: PackedVector3Array = morph[2]
	for row: int in moved.size():
		points[moved[row]] += offsets[row] * weight
		normals[moved[row]] += turns[row] * weight


func morph_names() -> PackedStringArray:
	var names: Dictionary = {}
	for surface: Dictionary in morphs:
		for morph: String in surface:
			names[morph] = true
	return PackedStringArray(names.keys())
