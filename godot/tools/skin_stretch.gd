class_name SkinStretch
extends RefCounted
## How far a skinned mesh tears in the skeleton's current pose: each edge's
## posed length over its rest length (operator review 08/12/2026: the
## generated base body shot spikes from the armpit, the crotch and the
## fingers; the CAF skin stays under 1.7x in the same clips).
## Example:
##   SkinStretch.torn_edges(mesh, skin, rig.skeleton, 2.0)  # -> 0 on a sound skin

## Edges shorter than this at rest are too small to judge.
const MIN_EDGE_M: float = 0.002


static func skinned(arrays: Array, skin: Skin, skeleton: Skeleton3D) -> PackedVector3Array:
	## The surface's vertices as the skeleton's current pose deforms them.
	var rest: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var bones: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var matrices: Array[Transform3D] = _bind_matrices(skin, skeleton)
	var per_vertex: int = bones.size() / maxi(rest.size(), 1)
	var posed: PackedVector3Array = PackedVector3Array()
	posed.resize(rest.size())
	for vertex: int in range(rest.size()):
		var point: Vector3 = Vector3.ZERO
		for slot: int in range(vertex * per_vertex, (vertex + 1) * per_vertex):
			if weights[slot] > 0.0:
				point += (matrices[bones[slot]] * rest[vertex]) * weights[slot]
		posed[vertex] = point
	return posed


static func torn_edges(mesh: Mesh, skin: Skin, skeleton: Skeleton3D, limit: float) -> int:
	## Number of triangle edges stretched beyond `limit` times their rest length.
	var torn: int = 0
	for surface: int in range(mesh.get_surface_count()):
		var arrays: Array = mesh.surface_get_arrays(surface)
		torn += _torn(arrays[Mesh.ARRAY_VERTEX], skinned(arrays, skin, skeleton), arrays[Mesh.ARRAY_INDEX], limit)
	return torn


static func _torn(rest: PackedVector3Array, posed: PackedVector3Array, indices: PackedInt32Array, limit: float) -> int:
	var torn: int = 0
	for start: int in range(0, indices.size(), 3):
		for corner: int in range(3):
			var from: int = indices[start + corner]
			var to: int = indices[start + (corner + 1) % 3]
			var length: float = rest[from].distance_to(rest[to])
			torn += int(length >= MIN_EDGE_M and posed[from].distance_to(posed[to]) > limit * length)
	return torn


static func _bind_matrices(skin: Skin, skeleton: Skeleton3D) -> Array[Transform3D]:
	var matrices: Array[Transform3D] = []
	for bind: int in range(skin.get_bind_count()):
		var named: int = skeleton.find_bone(String(skin.get_bind_name(bind)))
		var bone: int = named if named >= 0 else skin.get_bind_bone(bind)
		matrices.append(skeleton.get_bone_global_pose(bone) * skin.get_bind_pose(bind))
	return matrices
