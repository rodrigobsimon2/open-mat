class_name PoseFit
extends RefCounted
## Pair pose comparison shared by the route measuring tools: 8 bones per
## fighter, distance after a yaw-only rigid fit (like the arena's
## PAIR_ALIGNMENT). Example: PoseFit.distance(PoseFit.pose(rig, "HA200_01", "A", 1.0, false), idle)

const BONES: Array[String] = ["Bip Pelvis", "Bip Head", "Bip L Hand", "Bip R Hand", "Bip L Foot", "Bip R Foot", "Bip L Calf", "Bip R Calf"]


static func pose(rig: FighterRig, base: String, blue: String, time: float, mirrored: bool) -> PackedVector3Array:
	## Blue's bones then Red's in clip space.
	var points: PackedVector3Array = PackedVector3Array()
	for track: String in [blue, "B" if blue == "A" else "A"]:
		rig.pose_clip_at(base + "_" + track, false, time)
		for bone: String in BONES:
			points.append(rig.get_bone_world_position(bone))
	return mirror(points) if mirrored else points


static func mirror(points: PackedVector3Array) -> PackedVector3Array:
	## X-reflection with left/right bones swapped (BONES lists L before R).
	var out: PackedVector3Array = points.duplicate()
	for index: int in range(points.size()):
		var bone: String = BONES[index % BONES.size()]
		var source: int = index + 1 if " L " in bone else (index - 1 if " R " in bone else index)
		out[index] = Vector3(-points[source].x, points[source].y, points[source].z)
	return out


static func distance(p: PackedVector3Array, q: PackedVector3Array) -> float:
	## RMS after the best rotation about Y plus horizontal translation.
	var cp: Vector3 = _centroid(p)
	var cq: Vector3 = _centroid(q)
	var cross: float = 0.0
	var dot: float = 0.0
	for index: int in range(p.size()):
		var a: Vector3 = p[index] - cp
		var b: Vector3 = q[index] - cq
		cross += a.z * b.x - a.x * b.z
		dot += a.x * b.x + a.z * b.z
	var turn: Basis = Basis(Vector3.UP, atan2(cross, dot))
	var total: float = 0.0
	for index: int in range(p.size()):
		total += (turn * (p[index] - cp)).distance_squared_to(q[index] - cq)
	return sqrt(total / p.size())


static func _centroid(points: PackedVector3Array) -> Vector3:
	var sum: Vector3 = Vector3.ZERO
	for point: Vector3 in points:
		sum += point
	sum /= points.size()
	return Vector3(sum.x, 0.0, sum.z)
