class_name BeltStrapMesh
extends RefCounted
## Turns the Tripo belt, a closed loop, into a flat strap skinned to the bones of the
## original belt (`DAT/object/020.pac`: `root`, `l_belt_00..03`, `r_belt_00..03`), so it
## can take the shapes the original gives its belt: open in the presenter's hands and
## closed around the champion's waist (operator, 20/12/2026: "ele tá parecendo um
## troféu"; the loop was drawn rigid).
## The loop is cut at the back and laid along the strap axis by arc length from the
## middle of the plate; the plates keep their length and the leather behind them is
## shortened to the length of the original strap.
## Strap frame (the original root's, in Godot axes): +X out of the plate, Y along the
## strap (the `l_` side is -Y), -Z up.
## Example: var mesh: ArrayMesh = BeltStrapMesh.unrolled(loop_arrays)

## The plate at 28 cm wide, the original's.
const SCALE: float = 0.8
## Arc from the middle of the plate to each joint and to the tip (m), the bone lengths
## of caf/belt.pac: 12.96, 13.44, 11.99 and 12 cm, and a last segment of 12 cm.
const JOINTS_M: PackedFloat32Array = [0.12962, 0.26406, 0.384, 0.504]
const HALF_M: float = 0.624
## The plate and the side plates keep their length up to here (m).
const PLATES_M: float = 0.36
## Half the stretch around a joint where two bones share a vertex (m).
const BLEND_M: float = 0.025
const BINS: int = 144
## Bones in the order of the skin: root, then the four of each side.
const BONES: PackedStringArray = ["root", "l_belt_00", "l_belt_01", "l_belt_02", "l_belt_03", "r_belt_00", "r_belt_01", "r_belt_02", "r_belt_03"]


static func inner_line(points: PackedVector3Array) -> PackedVector2Array:
	## The inside of the loop seen from above, one point per angle around its middle
	## (x, z), starting at the back (-180 degrees) and going round through the plate.
	var nearest: PackedFloat32Array = []
	nearest.resize(BINS)
	nearest.fill(INF)
	for point: Vector3 in points:
		var bin: int = _bin(point)
		nearest[bin] = minf(nearest[bin], Vector2(point.x, point.z).length())
	var line: PackedVector2Array = []
	for bin: int in range(BINS):
		var radius: float = 0.0
		for near: int in range(-2, 3):
			radius += nearest[posmod(bin + near, BINS)] / 5.0
		line.append(Vector2.from_angle(-PI + (bin + 0.5) * TAU / BINS) * radius)
	return line


static func _bin(point: Vector3) -> int:
	return clampi(int((atan2(point.z, point.x) + PI) / TAU * BINS), 0, BINS - 1)


static func arc_marks(line: PackedVector2Array) -> PackedFloat32Array:
	## Arc length at each point of the line, zero at the middle of the plate (angle 0).
	var marks: PackedFloat32Array = [0.0]
	for index: int in range(1, line.size()):
		marks.append(marks[index - 1] + line[index].distance_to(line[index - 1]))
	var middle: float = (marks[BINS / 2 - 1] + marks[BINS / 2]) * 0.5
	for index: int in range(marks.size()):
		marks[index] -= middle
	return marks


static func along(arc_m: float, half_loop_m: float) -> float:
	## Where a point of the loop lands along the strap: the plates keep their length,
	## the leather behind them is shortened so the tip is at HALF_M.
	## Example: along(0.2, 0.9) -> 0.2; along(0.9, 0.9) -> 0.624
	var length: float = absf(arc_m)
	if length > PLATES_M:
		length = PLATES_M + (length - PLATES_M) * (HALF_M - PLATES_M) / maxf(half_loop_m - PLATES_M, 0.001)
	return signf(arc_m) * length


static func bone_weights(strap_m: float) -> Dictionary:
	## The one or two bones that carry a point of the strap. Example: bone_weights(0.0) -> {0: 1.0}
	var first: int = 0 if strap_m < 0.0 else 4
	var length: float = absf(strap_m)
	for joint: int in range(JOINTS_M.size()):
		var before: int = 0 if joint == 0 else first + joint
		var share: float = clampf(0.5 - (length - JOINTS_M[joint]) / (2.0 * BLEND_M), 0.0, 1.0)
		if share >= 1.0:
			return {before: 1.0}
		if share > 0.0:
			return {before: share, first + joint + 1: 1.0 - share}
	return {first + JOINTS_M.size(): 1.0}


static func unrolled(loop: Array) -> ArrayMesh:
	## The strap mesh from the surface arrays of the loop (plate to +X, up +Y).
	var points: PackedVector3Array = loop[Mesh.ARRAY_VERTEX]
	var line: PackedVector2Array = inner_line(points)
	var marks: PackedFloat32Array = arc_marks(line)
	var half_loop: float = -marks[0] * SCALE
	var height: AABB = AABB(points[0], Vector3.ZERO)
	for point: Vector3 in points:
		height = height.expand(point)
	var middle_y: float = height.get_center().y
	var normals: PackedVector3Array = loop[Mesh.ARRAY_NORMAL]
	var tangents: PackedFloat32Array = loop[Mesh.ARRAY_TANGENT]
	var arcs: PackedFloat32Array = []
	var bones: PackedInt32Array = []
	var weights: PackedFloat32Array = []
	for index: int in range(points.size()):
		var foot: Array = _foot(points[index], line, marks)
		var across: Vector3 = Vector3(foot[1].y, 0.0, -foot[1].x)
		var forward: Vector3 = Vector3(foot[1].x, 0.0, foot[1].y)
		var frame: Basis = Basis(across, Vector3.UP, forward)
		var strap: float = along(foot[0] * SCALE, half_loop)
		arcs.append(foot[0])
		points[index] = Vector3(foot[2] * SCALE, strap, -(points[index].y - middle_y) * SCALE)
		normals[index] = _laid(normals[index] * frame)
		var grain: Vector3 = _laid(Vector3(tangents[index * 4], tangents[index * 4 + 1], tangents[index * 4 + 2]) * frame)
		for axis: int in range(3):
			tangents[index * 4 + axis] = grain[axis]
		var carried: Dictionary = bone_weights(strap)
		for slot: int in range(4):
			bones.append(carried.keys()[slot] if slot < carried.size() else 0)
			weights.append(carried.values()[slot] if slot < carried.size() else 0.0)
	var arrays: Array = loop.duplicate()
	arrays[Mesh.ARRAY_VERTEX] = points
	arrays[Mesh.ARRAY_NORMAL] = normals
	arrays[Mesh.ARRAY_TANGENT] = tangents
	arrays[Mesh.ARRAY_BONES] = bones
	arrays[Mesh.ARRAY_WEIGHTS] = weights
	arrays[Mesh.ARRAY_INDEX] = _without_the_cut(loop[Mesh.ARRAY_INDEX], arcs, -marks[0])
	var mesh: ArrayMesh = ArrayMesh.new()
	mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
	return mesh


static func _laid(across_up_forward: Vector3) -> Vector3:
	## A direction given across the strap, up and along it, in the strap frame.
	return Vector3(across_up_forward.x, across_up_forward.z, -across_up_forward.y).normalized()


static func _foot(point: Vector3, line: PackedVector2Array, marks: PackedFloat32Array) -> Array:
	## [arc at the nearest point of the line, the line's direction there, distance outward].
	var flat: Vector2 = Vector2(point.x, point.z)
	var bin: int = _bin(point)
	var best: Array = [0.0, Vector2.DOWN, 0.0]
	var nearest: float = INF
	for near: int in range(maxi(bin - 12, 0), mini(bin + 12, BINS - 1)):
		var from: Vector2 = line[near]
		var span: Vector2 = line[near + 1] - from
		var share: float = clampf((flat - from).dot(span) / span.length_squared(), 0.0, 1.0)
		var away: Vector2 = flat - (from + span * share)
		if away.length() < nearest:
			nearest = away.length()
			var heading: Vector2 = span.normalized()
			best = [lerpf(marks[near], marks[near + 1], share), heading, away.dot(Vector2(heading.y, -heading.x))]
	return best


static func _without_the_cut(indices: PackedInt32Array, arcs: PackedFloat32Array, half_loop: float) -> PackedInt32Array:
	## Drops the triangles that span the cut at the back of the loop.
	var kept: PackedInt32Array = []
	for corner: int in range(0, indices.size(), 3):
		var a: float = arcs[indices[corner]]
		var b: float = arcs[indices[corner + 1]]
		var c: float = arcs[indices[corner + 2]]
		if maxf(a, maxf(b, c)) - minf(a, minf(b, c)) < half_loop:
			kept.append_array([indices[corner], indices[corner + 1], indices[corner + 2]])
	return kept
