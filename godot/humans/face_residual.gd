class_name FaceResidual
extends RefCounted
## The fine correction of a scanned face (plan v4, section 7): face_residual.bin
## is "OMF1", a count and 20-byte records (surface, vertex, dx, dy, dz in metres),
## added to the head after the sliders are mixed.
## Example: arrays = FaceResidual.apply(arrays, FileAccess.get_file_as_bytes(path))

const MAGIC: String = "OMF1"
const HEADER: int = 8
const RECORD: int = 20
## Records of the parts around a head rebuilt from a photo (tools/build_roster_faces.gd), by
## the slot they move; a scan only has the head's, surface 0 of the body.
const SURFACES: Dictionary = {"head": 0, "human_eyes": 100, "human_eyelashes": 101}
const LASHES: String = "human_eyelashes"
## The processor's ceiling is 3 mm (processor/residual_mesh.py).
const MAXIMUM_M: float = 0.0031


static func error(bytes: PackedByteArray, count: int, surface: int, vertices: int) -> String:
	## "" or what is wrong with the file.
	if bytes.size() < HEADER or bytes.slice(0, 4).get_string_from_ascii() != MAGIC:
		return "residual is not an OMF1 file"
	if bytes.decode_u32(4) != count or bytes.size() != HEADER + RECORD * count:
		return "residual of %d bytes does not hold %d records" % [bytes.size(), count]
	var seen: Dictionary = {}
	for row: int in count:
		var at: int = HEADER + RECORD * row
		var vertex: int = bytes.decode_u32(at + 4)
		if bytes.decode_u32(at) != surface or vertex >= vertices or seen.has(vertex):
			return "residual record %d names a wrong or repeated vertex" % row
		seen[vertex] = true
		var move: Vector3 = _move(bytes, at)
		if not move.is_finite() or move.length() > MAXIMUM_M:
			return "residual record %d moves more than %.0f mm" % [row, MAXIMUM_M * 1000.0]
	return ""


static func apply(arrays: Array, bytes: PackedByteArray, slot: String = "head") -> Array:
	## The surface of that slot with its offsets added and its normals and tangents
	## turned with it. Indices, UVs and weights stay.
	var out: Array = arrays.duplicate()
	var before: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var after: PackedVector3Array = before.duplicate()
	for row: int in bytes.decode_u32(4):
		var at: int = HEADER + RECORD * row
		if bytes.decode_u32(at) != SURFACES[slot]:
			continue
		after[bytes.decode_u32(at + 4)] += _move(bytes, at)
	var index: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var old_faces: PackedVector3Array = _vertex_normals(before, index)
	var new_faces: PackedVector3Array = _vertex_normals(after, index)
	var normals: PackedVector3Array = (arrays[Mesh.ARRAY_NORMAL] as PackedVector3Array).duplicate()
	for vertex: int in normals.size():
		normals[vertex] = (normals[vertex] + new_faces[vertex] - old_faces[vertex]).normalized()
	out[Mesh.ARRAY_VERTEX] = after
	out[Mesh.ARRAY_NORMAL] = normals
	_turn_tangents(out, normals)
	return out


static func upper_lashes(arrays: Array) -> Array:
	## The lashes without the lower ones, which a photo's skin already has painted.
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var bounds: AABB = AABB(points[0], Vector3.ZERO)
	for point: Vector3 in points:
		bounds = bounds.expand(point)
	var middle: float = bounds.get_center().y
	var triangles: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var kept: PackedInt32Array = []
	for first: int in range(0, triangles.size(), 3):
		var corners: PackedInt32Array = triangles.slice(first, first + 3)
		if (points[corners[0]].y + points[corners[1]].y + points[corners[2]].y) / 3.0 > middle:
			kept.append_array(corners)
	var out: Array = arrays.duplicate()
	out[Mesh.ARRAY_INDEX] = kept
	return out


static func _move(bytes: PackedByteArray, at: int) -> Vector3:
	return Vector3(bytes.decode_float(at + 8), bytes.decode_float(at + 12), bytes.decode_float(at + 16))


static func _vertex_normals(points: PackedVector3Array, index: PackedInt32Array) -> PackedVector3Array:
	var sums: PackedVector3Array = []
	sums.resize(points.size())
	for first: int in range(0, index.size(), 3):
		var a: Vector3 = points[index[first]]
		# Godot's front faces are clockwise.
		var face: Vector3 = (points[index[first + 2]] - a).cross(points[index[first + 1]] - a)
		for corner: int in 3:
			sums[index[first + corner]] += face
	for vertex: int in sums.size():
		sums[vertex] = sums[vertex].normalized()
	return sums


static func _turn_tangents(arrays: Array, normals: PackedVector3Array) -> void:
	## Keeps each tangent square to its new normal (Gram-Schmidt).
	if not arrays[Mesh.ARRAY_TANGENT] is PackedFloat32Array:
		return
	var tangents: PackedFloat32Array = (arrays[Mesh.ARRAY_TANGENT] as PackedFloat32Array).duplicate()
	for vertex: int in normals.size():
		var old: Vector3 = Vector3(tangents[vertex * 4], tangents[vertex * 4 + 1], tangents[vertex * 4 + 2])
		var turned: Vector3 = (old - normals[vertex] * normals[vertex].dot(old)).normalized()
		for axis: int in 3:
			tangents[vertex * 4 + axis] = turned[axis]
	arrays[Mesh.ARRAY_TANGENT] = tangents
