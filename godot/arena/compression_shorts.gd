class_name CompressionShorts
extends RefCounted
## Dark lycra under the fight shorts (operator, 06/12/2026: "os shorts são
## vazados, por debaixo do short é tudo transparente, pode colocar algo de
## compressão por baixo"). The CAF body has no pelvis: the legs ("pa") stop
## open at the top of the thigh and the 3001 Middle trunks ("pa_s") are a
## single-sided shell, so the camera looking up a leg opening saw through the
## fighter. Two opaque pieces, built once and with no per-frame work:
## - lining(): the inside of the trunks, drawn as their back faces;
## - wear(): the part of the thighs the trunks cover, redrawn as lycra.
## Prototype look, not read from the original (its fighters wear the trunks
## over the same open legs).
## Example: CompressionShorts.wear(legs_instance, trunks_instance)

const LYCRA_COLOR: Color = Color(0.03, 0.03, 0.035)
const LYCRA_ROUGHNESS: float = 0.35
const LINING_COLOR: Color = Color(0.012, 0.012, 0.015)
## Lifts the lycra off the skin it repeats so the two never z-fight. The legs
## sit at least 14 mm inside the trunks at rest (measured on face_04).
const SKIN_OFFSET_M: float = 0.002
## A thigh vertex is under the cloth when the trunks are this near along its normal.
const COVER_REACH_M: float = 0.2
const CENTRE_HALF_WIDTH_M: float = 0.01
const THIGHS_NAME: String = "compression_thighs"

static var _lining: StandardMaterial3D = null
static var _lycra: StandardMaterial3D = null
static var _thighs_by_legs: Dictionary[ArrayMesh, ArrayMesh] = {}


static func lining() -> StandardMaterial3D:
	## Second pass of the trunks' material: only their back faces, flat and
	## nearly black (unshaded: the inside is in shadow, and it is the cheapest
	## opaque shader). Example: trunks_material.next_pass = CompressionShorts.lining()
	if _lining == null:
		_lining = StandardMaterial3D.new()
		_lining.cull_mode = BaseMaterial3D.CULL_FRONT
		_lining.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
		_lining.albedo_color = LINING_COLOR
	return _lining


static func lycra() -> StandardMaterial3D:
	## Plain near-black, slightly glossy; no textures.
	if _lycra == null:
		_lycra = StandardMaterial3D.new()
		_lycra.albedo_color = LYCRA_COLOR
		_lycra.roughness = LYCRA_ROUGHNESS
	return _lycra


static func wear(legs: MeshInstance3D, trunks: MeshInstance3D) -> MeshInstance3D:
	## Adds the lycra thighs next to `legs`, on the same skin and skeleton.
	## Returns null when a mesh is missing or the trunks cover no leg triangle.
	var legs_mesh: ArrayMesh = legs.mesh as ArrayMesh if legs != null else null
	var trunks_mesh: ArrayMesh = trunks.mesh as ArrayMesh if trunks != null else null
	if legs_mesh == null or trunks_mesh == null:
		return null
	var thighs_mesh: ArrayMesh = thighs(legs_mesh, trunks_mesh)
	if thighs_mesh == null:
		return null
	var thighs_instance: MeshInstance3D = MeshInstance3D.new()
	thighs_instance.name = "CompressionThighs"
	thighs_instance.mesh = thighs_mesh
	thighs_instance.skin = legs.skin
	thighs_instance.skeleton = legs.skeleton
	thighs_instance.custom_aabb = legs.custom_aabb
	thighs_instance.material_override = lycra()
	legs.get_parent().add_child(thighs_instance)
	return thighs_instance


static func thighs(legs: ArrayMesh, trunks: ArrayMesh) -> ArrayMesh:
	## The leg triangles hidden by the trunks, as their own mesh (same vertices
	## and bone weights, SKIN_OFFSET_M outside the skin). Built once per legs mesh.
	if _thighs_by_legs.has(legs):
		return _thighs_by_legs[legs]
	var arrays: Array = legs.surface_get_arrays(0)
	var covered: PackedByteArray = covered_vertices(arrays, trunks)
	var kept: PackedInt32Array = _covered_triangles(arrays[Mesh.ARRAY_INDEX], covered)
	var built: ArrayMesh = null
	if not kept.is_empty():
		arrays[Mesh.ARRAY_INDEX] = kept
		arrays[Mesh.ARRAY_VERTEX] = _lifted(arrays[Mesh.ARRAY_VERTEX], arrays[Mesh.ARRAY_NORMAL])
		built = ArrayMesh.new()
		built.resource_name = THIGHS_NAME
		var eight_weights: int = legs.surface_get_format(0) & Mesh.ARRAY_FLAG_USE_8_BONE_WEIGHTS
		built.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays, [], {}, eight_weights)
	_thighs_by_legs[legs] = built
	return built


static func covered_vertices(legs_arrays: Array, trunks: ArrayMesh) -> PackedByteArray:
	## 1 per leg vertex that the trunks hide in the rest pose: the cloth is
	## within COVER_REACH_M along the vertex normal. The inner thighs above the
	## crotch seam face the other leg instead of the cloth, and count as well.
	var vertices: PackedVector3Array = legs_arrays[Mesh.ARRAY_VERTEX]
	var normals: PackedVector3Array = legs_arrays[Mesh.ARRAY_NORMAL]
	var cloth: TriangleMesh = trunks.generate_triangle_mesh()
	var crotch_y: float = _crotch_height(trunks)
	var covered: PackedByteArray = PackedByteArray()
	covered.resize(vertices.size())
	for index: int in range(vertices.size()):
		var hit: Dictionary = cloth.intersect_ray(vertices[index], normals[index])
		var near: bool = not hit.is_empty() and vertices[index].distance_to(hit["position"]) < COVER_REACH_M
		covered[index] = 1 if near or vertices[index].y > crotch_y else 0
	return covered


static func _crotch_height(trunks: ArrayMesh) -> float:
	## Lowest point of the trunks on the body's centre line (rest pose, y up).
	var lowest: float = INF
	for vertex: Vector3 in trunks.surface_get_arrays(0)[Mesh.ARRAY_VERTEX] as PackedVector3Array:
		if absf(vertex.x) < CENTRE_HALF_WIDTH_M:
			lowest = minf(lowest, vertex.y)
	return lowest


static func _covered_triangles(indices: PackedInt32Array, covered: PackedByteArray) -> PackedInt32Array:
	## Only triangles with all three corners covered: the lycra ends above the
	## hem, never below it.
	var kept: PackedInt32Array = PackedInt32Array()
	for first: int in range(0, indices.size(), 3):
		if covered[indices[first]] and covered[indices[first + 1]] and covered[indices[first + 2]]:
			kept.append_array(indices.slice(first, first + 3))
	return kept


static func _lifted(vertices: PackedVector3Array, normals: PackedVector3Array) -> PackedVector3Array:
	var lifted: PackedVector3Array = PackedVector3Array()
	lifted.resize(vertices.size())
	for index: int in range(vertices.size()):
		lifted[index] = vertices[index] + normals[index] * SKIN_OFFSET_M
	return lifted
