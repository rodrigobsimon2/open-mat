class_name MatContact
extends RefCounted
## Samples the skinned surface for mat support. Keep the extremal vertices of
## each dominant bone in several directions, then evaluate their real skin
## weights at runtime. Collision spheres deliberately extend past the skin.

const CLEARANCE_M: float = 0.002
const DIRECTIONS: Array[Vector3] = [
	Vector3.UP, Vector3.DOWN, Vector3.LEFT, Vector3.RIGHT, Vector3.FORWARD, Vector3.BACK,
	Vector3(1, 1, 1), Vector3(1, 1, -1), Vector3(1, -1, 1), Vector3(1, -1, -1),
	Vector3(-1, 1, 1), Vector3(-1, 1, -1), Vector3(-1, -1, 1), Vector3(-1, -1, -1),
]

var skeleton: Skeleton3D
var _bones: PackedInt32Array = []
var _bound: PackedVector4Array = []
var _ends: PackedInt32Array = []
var _planes: PackedVector4Array = []
var _used_bones: PackedInt32Array = []


func _init(rig: FighterRig) -> void:
	skeleton = rig.skeleton
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh.skin == null or mesh.mesh == null or not mesh.visible:
			continue
		for surface: int in range(mesh.mesh.get_surface_count()):
			_collect(mesh, surface)
	_planes.resize(skeleton.get_bone_count())
	var unique: Dictionary = {}
	for bone: int in _bones:
		unique[bone] = true
	_used_bones = PackedInt32Array(unique.keys())


func lift() -> float:
	## Signed vertical translation to put the lowest sampled skin on the mat.
	if _ends.is_empty():
		return 0.0
	var world: Transform3D = skeleton.global_transform
	for bone: int in _used_bones:
		_planes[bone] = _height_plane(world * skeleton.get_bone_global_pose(bone))
	var lowest: float = INF
	var first: int = 0
	for end: int in _ends:
		var height: float = 0.0
		for index: int in range(first, end):
			height += _planes[_bones[index]].dot(_bound[index])
		lowest = minf(lowest, height)
		first = end
	return CLEARANCE_M - lowest


static func _height_plane(pose: Transform3D) -> Vector4:
	return Vector4(pose.basis.x.y, pose.basis.y.y, pose.basis.z.y, pose.origin.y)


func _collect(mesh: MeshInstance3D, surface: int) -> void:
	var arrays: Array = mesh.mesh.surface_get_arrays(surface)
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	if points.is_empty() or not arrays[Mesh.ARRAY_WEIGHTS] is PackedFloat32Array:
		return
	var joints: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var influences: int = weights.size() / points.size()
	for vertex: int in _extremes(points, joints, weights, influences):
		_collect_vertex(mesh.skin, points[vertex], joints, weights, vertex * influences, influences)


static func _extremes(
	points: PackedVector3Array, joints: PackedInt32Array, weights: PackedFloat32Array, influences: int
) -> Array:
	var winners: Dictionary = {}
	var limits: Dictionary = {}
	for vertex: int in range(points.size()):
		var joint: int = _dominant_joint(joints, weights, vertex * influences, influences)
		for axis: int in range(DIRECTIONS.size()):
			var key: int = joint * DIRECTIONS.size() + axis
			var projection: float = points[vertex].dot(DIRECTIONS[axis])
			if projection > float(limits.get(key, -INF)):
				winners[key] = vertex
				limits[key] = projection
	var distinct: Dictionary = {}
	for vertex: int in winners.values():
		distinct[vertex] = true
	return distinct.keys()


static func _dominant_joint(
	joints: PackedInt32Array, weights: PackedFloat32Array, start: int, count: int
) -> int:
	var largest: int = start
	for index: int in range(start + 1, start + count):
		if weights[index] > weights[largest]:
			largest = index
	return joints[largest]


func _collect_vertex(
	skin: Skin, vertex: Vector3, joints: PackedInt32Array, weights: PackedFloat32Array, start: int, count: int
) -> void:
	var first: int = _bones.size()
	for index: int in range(start, start + count):
		if weights[index] <= 0.0:
			continue
		var bind: int = joints[index]
		var bone: int = skin.get_bind_bone(bind)
		if bone < 0:
			bone = skeleton.find_bone(skin.get_bind_name(bind))
		if bone < 0:
			continue
		var local: Vector3 = skin.get_bind_pose(bind) * vertex
		_bones.append(bone)
		_bound.append(Vector4(local.x, local.y, local.z, 1.0) * weights[index])
	if _bones.size() > first:
		_ends.append(_bones.size())
