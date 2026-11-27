class_name PairedPoseAlignment
extends RefCounted
## Least-squares yaw/translation over both torsos avoids the spine-heading flip
## when moving between side control and north-south.


static func centroid(points: PackedVector3Array) -> Vector3:
	var center: Vector3 = Vector3.ZERO
	for point: Vector3 in points:
		center += point
	return center / float(points.size())


static func fit(source: PackedVector3Array, target: PackedVector3Array) -> Transform3D:
	var source_center: Vector3 = centroid(source)
	var target_center: Vector3 = centroid(target)
	var dot_sum: float = 0.0
	var cross_sum: float = 0.0
	for index: int in range(source.size()):
		var a: Vector3 = source[index] - source_center
		var b: Vector3 = target[index] - target_center
		dot_sum += a.x * b.x + a.z * b.z
		cross_sum += a.z * b.x - a.x * b.z
	var rotation_basis: Basis = Basis(Vector3.UP, atan2(cross_sum, dot_sum))
	var offset: Vector3 = target_center - rotation_basis * source_center
	offset.y = 0.0
	return Transform3D(rotation_basis, offset)
