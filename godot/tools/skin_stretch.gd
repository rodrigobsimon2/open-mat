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


static func points_in_box(rig: FighterRig, box: Transform3D, size: Vector3, skip: PackedStringArray = []) -> int:
	## Skin vertices of a posed rig inside a box (bottom centre at `box`, `size` wide, tall and
	## deep), leaving out those that follow a bone whose name has one of `skip`: how much of a
	## body a held prop runs through.
	## Example: points_in_box(rig, VenueStaff.held_transform(rig, row), row["size"], ["R Hand", "R Finger"])
	var to_box: Transform3D = box.affine_inverse() * rig.skeleton.global_transform
	var inside: int = 0
	for item: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		if mesh.skin == null or not mesh.visible:
			continue
		for surface: int in range(mesh.mesh.get_surface_count()):
			inside += _in_box(mesh.mesh.surface_get_arrays(surface), mesh.skin, rig.skeleton, to_box, size, skip)
	return inside


static func _in_box(arrays: Array, skin: Skin, skeleton: Skeleton3D, to_box: Transform3D, size: Vector3, skip: PackedStringArray) -> int:
	var posed: PackedVector3Array = skinned(arrays, skin, skeleton)
	var bones: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var per_vertex: int = bones.size() / maxi(posed.size(), 1)
	var inside: int = 0
	for vertex: int in range(posed.size()):
		var at: Vector3 = to_box * posed[vertex]
		if absf(at.x) > size.x * 0.5 or at.y < 0.0 or at.y > size.y or absf(at.z) > size.z * 0.5:
			continue
		var lead: int = vertex * per_vertex
		for slot: int in range(vertex * per_vertex, (vertex + 1) * per_vertex):
			lead = slot if weights[slot] > weights[lead] else lead
		var bone: String = str(skin.get_bind_name(bones[lead]))
		var skipped: bool = false
		for part: String in skip:
			skipped = skipped or part in bone
		inside += 0 if skipped else 1
	return inside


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
