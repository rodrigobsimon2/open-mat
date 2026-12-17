class_name GlassesFit
extends RefCounted
## Seats a pair of sunglasses on one person's head (operator 17/12/2026: "os óculos estão
## atravessando/entrando na sobrancelha, e as pernas dos óculos também", "não encaixam no
## nariz nem atrás da orelha", "ou ele fica um pouco mais alto ou atravessa a orelha ou fica
## um pouco mais descolado do rosto"). The front is decided by the face alone: lenses at the
## height of the eyes or a little lower, brought in until the pads
## sit on the nose, at the lean that leaves it nearest brow and cheek. The temples are then bent to this head as an optician does: out to the
## width of the skull and, from the hinge, up or down to rest on the root of the ear, the
## tip following the back of it. A rigid model could only meet two of those three rests.
## Everything is measured in a space where the face looks down +Z and is centred on X.

## The frame keeps FACE_CLEAR_M off the skin (the eyebrows are hair standing on it), read on
## a grid of FACE_CELL_M; only the front FRONT_DEPTH_M of the model is the frame, the rest
## is temple.
const FACE_CLEAR_M: float = 0.003
## Within NOSE_HALF_M of the middle the frame may come NOSE_SINK_M into the nose: a rigid
## model's pads are narrower than most noses, and what sinks is then moulded onto the skin,
## PAD_OUT_M off it.
const NOSE_HALF_M: float = 0.018
const NOSE_SINK_M: float = 0.008
const PAD_OUT_M: float = 0.0005
const FACE_CELL_M: float = 0.0025
const FRONT_DEPTH_M: float = 0.03
const PUSH_LIMIT_M: float = 0.03
## The middle of the lenses goes to the height of the eyes or up to DROP_STEPS of
## DROP_STEP_M lower, leaning in at the bottom by up to TILT_MAX radians (tried in
## TILT_STEPS): the pose that leaves the frame nearest the face wins. A step down costs
## HEIGHT_COST of its size, and a bridge left in the air over the nose BRIDGE_COST of the gap.
const DROP_STEP_M: float = 0.002
const DROP_STEPS: int = 3
const HEIGHT_COST: float = 0.3
const BRIDGE_COST: float = 3.0
const TILT_MAX: float = 0.26
const TILT_STEPS: int = 8
## Skin more than EAR_OUT_M outside the skull just above the ear (SKULL_BAND_M over the
## eyes) is ear. The temple rests EAR_SINK_M into what stands under its own track; behind
## that rest it follows the ear down at most TIP_DROP_M (or up TIP_RISE_M) per slice.
const EAR_SINK_M: float = 0.002
const SKULL_BAND_M: Vector2 = Vector2(0.02, 0.045)
const EAR_OUT_M: float = 0.005
const TRACK_SPARE_M: float = 0.002
const TIP_DROP_M: float = 0.006
const TIP_RISE_M: float = 0.002
## Temples: opened, slice by slice, to stay TEMPLE_CLEAR_M off the side of the head.
const TEMPLE_CLEAR_M: float = 0.003
const TEMPLE_SLICE_M: float = 0.01
## report() counts a vertex as inside the head when it is this far under the skin.
const INSIDE_M: float = 0.001


static func seat(placed: Node3D, space: Transform3D, head: PackedVector3Array, corners: PackedInt32Array, eye: Vector3) -> void:
	## `placed` hangs on the head bone with its front near the nose; `space` takes the bone's
	## space into the face's. Example: GlassesFit.seat(model, face * bone_rest, face * head_points, head_triangles, face * eye_centre)
	var frame: PackedVector3Array = _points_of(placed, space)
	var front: float = _front(frame)
	var skin: Dictionary = relief(head, corners)
	var lens: float = _lens_height(frame, front)
	var best: Transform3D = Transform3D.IDENTITY
	var least: float = INF
	for step: int in DROP_STEPS + 1:
		for lean: int in TILT_STEPS + 1:
			var turn: Transform3D = Transform3D(Basis(Vector3.RIGHT, TILT_MAX * lean / TILT_STEPS), Vector3.ZERO)
			var pivot: Vector3 = Vector3(0.0, eye.y - step * DROP_STEP_M, front)
			var move: Transform3D = Transform3D(Basis.IDENTITY, pivot) * turn * Transform3D(Basis.IDENTITY, Vector3(0.0, -lens, -front))
			var gap: Vector3 = _gaps(move, frame, front, skin)
			var push: float = clampf(FACE_CLEAR_M - gap.x, -PUSH_LIMIT_M, PUSH_LIMIT_M)
			var cost: float = gap.y + push + maxf(gap.z + push, 0.0) * BRIDGE_COST + step * DROP_STEP_M * HEIGHT_COST
			if cost < least:
				least = cost
				best = Transform3D(Basis.IDENTITY, Vector3(0.0, 0.0, push)) * move
	placed.transform = space.affine_inverse() * best * space * placed.transform
	for entry: Array in _frame_points(placed, space):
		_mould(entry[0], entry[1], skin, (best * Vector3(0.0, lens, front)).z - FRONT_DEPTH_M)
	var hinge: float = _front(_points_of(placed, space)) - FRONT_DEPTH_M
	var bend: Dictionary = temple_bend(_points_of(placed, space), head, eye.y, hinge)
	for entry: Array in _frame_points(placed, space):
		_bend(entry[0], entry[1], hinge, bend.shift, bend.lift)


static func report(placed: Node3D, space: Transform3D, head: PackedVector3Array, corners: PackedInt32Array, eye: Vector3) -> Dictionary:
	## How a seated pair sits, in metres: `pads`, `brow` and `cheek` the least gap of the frame
	## to the nose, to the face above the eyes and below them, `mean` its mean gap, `lens` the middle of the lenses
	## over the eyes, `temple` the least gap of the temples to the side of the head as far as
	## the ear, `ear` the least height of the temple over the ear under it (the ear aside there), and `inside` the
	## vertices under the skin (the tip behind the ear aside).
	var frame: PackedVector3Array = _points_of(placed, space)
	var front: float = _front(frame)
	var hinge: float = front - FRONT_DEPTH_M
	var skin: Dictionary = relief(head, corners)
	var flank: Dictionary = relief(head, corners, true)
	var bend: Dictionary = temple_bend(frame, head, eye.y, hinge)
	var out: Dictionary = {"pads": INF, "brow": INF, "cheek": INF, "mean": 0.0, "temple": INF, "inside": 0}
	var count: int = 0
	for point: Vector3 in frame:
		var slice: int = int((hinge - point.z) / TEMPLE_SLICE_M)
		if point.z > hinge:
			var cell: Vector2i = Vector2i((Vector2(point.x, point.y) / FACE_CELL_M).floor())
			if not skin.has(cell):
				continue
			var gap: float = point.z - float(skin[cell])
			var key: String = "pads" if absf(point.x) < NOSE_HALF_M else ("brow" if point.y > eye.y else "cheek")
			out[key] = minf(out[key], gap)
			out.mean += gap
			count += 1
			out.inside += int(gap < -INSIDE_M)
		elif slice <= int(bend.rest):
			var cell: Vector2i = Vector2i((Vector2(point.z, point.y) / FACE_CELL_M).floor())
			var gap: float = absf(point.x) - minf(float(flank.get(cell, 0.0)), (bend.skull as PackedFloat32Array)[slice] + EAR_OUT_M)
			out.temple = minf(out.temple, gap)
			out.inside += int(gap < -INSIDE_M)
	out.mean /= maxf(count, 1.0)
	out.lens = _lens_height(frame, front) - eye.y
	out.ear = float(bend.over)
	return out


static func _points_of(placed: Node3D, space: Transform3D) -> PackedVector3Array:
	var frame: PackedVector3Array = []
	for entry: Array in _frame_points(placed, space):
		var mesh: Mesh = (entry[0] as MeshInstance3D).mesh
		for surface: int in mesh.get_surface_count():
			frame.append_array((entry[1] as Transform3D) * (mesh.surface_get_arrays(surface)[Mesh.ARRAY_VERTEX] as PackedVector3Array))
	return frame


static func _front(frame: PackedVector3Array) -> float:
	var front: float = -INF
	for point: Vector3 in frame:
		front = maxf(front, point.z)
	return front


static func _lens_height(frame: PackedVector3Array, front: float) -> float:
	## The middle height of the front of the frame; the temples and their hooks do not count.
	var span: Vector2 = Vector2(INF, -INF)
	for point: Vector3 in frame:
		if point.z > front - FRONT_DEPTH_M:
			span = Vector2(minf(span.x, point.y), maxf(span.y, point.y))
	return (span.x + span.y) * 0.5


static func _mould(instance: MeshInstance3D, space: Transform3D, skin: Dictionary, limit: float) -> void:
	## A copy of the mesh with what the frame (ahead of `limit`) left under the skin, the nose
	## pads above all, brought out to lie on it.
	var moulded: ArrayMesh = ArrayMesh.new()
	var back: Transform3D = space.affine_inverse()
	for surface: int in instance.mesh.get_surface_count():
		var arrays: Array = instance.mesh.surface_get_arrays(surface)
		var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
		for index: int in points.size():
			var there: Vector3 = space * points[index]
			var cell: Vector2i = Vector2i((Vector2(there.x, there.y) / FACE_CELL_M).floor())
			if there.z > limit and skin.has(cell) and there.z < float(skin[cell]) + PAD_OUT_M:
				there.z = float(skin[cell]) + PAD_OUT_M
				points[index] = back * there
		arrays[Mesh.ARRAY_VERTEX] = points
		moulded.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
		moulded.surface_set_material(surface, instance.mesh.surface_get_material(surface))
	instance.mesh = moulded


static func relief(head: PackedVector3Array, corners: PackedInt32Array, flank: bool = false) -> Dictionary:
	## The face seen from the front: the furthest forward skin of each cell of FACE_CELL_M,
	## every triangle sampled finer than a cell (its corners alone left the side of the nose
	## a cell too far forward). With `flank`, the head seen from the side instead: the
	## furthest out skin of each cell of depth and height.
	var skin: Dictionary = {}
	for corner: int in range(0, corners.size(), 3):
		var a: Vector3 = head[corners[corner]]
		var b: Vector3 = head[corners[corner + 1]]
		var c: Vector3 = head[corners[corner + 2]]
		var steps: int = ceili(maxf(a.distance_to(b), maxf(b.distance_to(c), c.distance_to(a))) / FACE_CELL_M) + 1
		for i: int in steps + 1:
			for j: int in steps + 1 - i:
				var point: Vector3 = a + (b - a) * (float(i) / steps) + (c - a) * (float(j) / steps)
				var cell: Vector2i = Vector2i((Vector2(point.z if flank else point.x, point.y) / FACE_CELL_M).floor())
				skin[cell] = maxf(skin.get(cell, -INF), absf(point.x) if flank else point.z)
	return skin


static func _gaps(move: Transform3D, frame: PackedVector3Array, front: float, skin: Dictionary) -> Vector3:
	## Of the moved frame (not its temples) to the skin right behind it: x the least distance,
	## the nose allowed NOSE_SINK_M; y the mean; z the least to the nose itself. Negative is
	## inside the face.
	var least: float = INF
	var nose: float = INF
	var sum: float = 0.0
	var count: int = 0
	for point: Vector3 in frame:
		if point.z < front - FRONT_DEPTH_M:
			continue
		var there: Vector3 = move * point
		var cell: Vector2i = Vector2i((Vector2(there.x, there.y) / FACE_CELL_M).floor())
		if not skin.has(cell):
			continue
		var gap: float = there.z - float(skin[cell])
		sum += gap
		count += 1
		if absf(there.x) < NOSE_HALF_M:
			nose = minf(nose, gap)
			gap += NOSE_SINK_M
		least = minf(least, gap)
	return Vector3(FACE_CLEAR_M, FACE_CLEAR_M, 0.0) if count == 0 else Vector3(least, sum / count, nose if nose < INF else 0.0)


static func _frame_points(placed: Node3D, space: Transform3D) -> Array:
	## [mesh instance, its transform into `space`, its vertices there] per surface owner.
	var out: Array = []
	for item: Node in placed.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		var to_space: Transform3D = space * TripoVenueModel.relative_transform(mesh, placed.get_parent())
		out.append([mesh, to_space])
	return out


static func temple_bend(frame: PackedVector3Array, head: PackedVector3Array, eye_height: float, hinge: float) -> Dictionary:
	## How the temples (what lies behind `hinge`) have to bend for this head, per
	## TEMPLE_SLICE_M of depth, each value at the far end of its slice after a 0 at the hinge:
	## `shift` sideways (operator 17/12/2026: "as pernas dos óculos também": the model's are
	## straight, and a head is wider at the ears than at the eyes) and `lift` upwards, a
	## straight line from the hinge to the rest on the ear and from there along the ear.
	## `rest` is the slice of that rest, -1 on a head without ears; `skull` is half the width
	## of the head above the ear per slice, and `over` how high the temple, as it comes, runs
	## over the ear on the way to the rest.
	var inner: PackedFloat32Array = []
	var outer: PackedFloat32Array = []
	var under: PackedFloat32Array = []
	var span: Vector2 = Vector2(INF, -INF)
	for point: Vector3 in frame:
		if point.z > hinge:
			continue
		var slice: int = int((hinge - point.z) / TEMPLE_SLICE_M)
		while inner.size() <= slice:
			inner.append(INF)
			outer.append(0.0)
			under.append(INF)
		inner[slice] = minf(inner[slice], absf(point.x))
		outer[slice] = maxf(outer[slice], absf(point.x))
		under[slice] = minf(under[slice], point.y)
		span = Vector2(minf(span.x, point.y), maxf(span.y, point.y))
	# The side of the head without the ear: skin more than EAR_OUT_M outside the skull just
	# above it is ear, and the temple passes inside that, against the head.
	var side: PackedFloat32Array = []
	var skull: PackedFloat32Array = []
	side.resize(inner.size())
	skull.resize(inner.size())
	for point: Vector3 in head:
		var slice: int = int((hinge - point.z) / TEMPLE_SLICE_M)
		if point.z <= hinge and slice < side.size() and point.y > eye_height + SKULL_BAND_M.x and point.y < eye_height + SKULL_BAND_M.y:
			skull[slice] = maxf(skull[slice], absf(point.x))
	for slice: int in range(1, skull.size()):
		if skull[slice] == 0.0:
			skull[slice] = skull[slice - 1]
	for point: Vector3 in head:
		var slice: int = int((hinge - point.z) / TEMPLE_SLICE_M)
		if point.z <= hinge and slice < side.size() and point.y > span.x and point.y < span.y and absf(point.x) < skull[slice] + EAR_OUT_M:
			side[slice] = maxf(side[slice], absf(point.x))
	var shift: PackedFloat32Array = [0.0]
	for slice: int in side.size():
		shift.append(maxf(shift[slice], side[slice] + TEMPLE_CLEAR_M - inner[slice]))
	# The ear under the temple's own track (operator 17/12/2026: "nem atrás da orelha", "ou
	# atravessa a orelha"): its root, not the rim that stands further out and higher.
	var top: PackedFloat32Array = []
	top.resize(side.size())
	top.fill(-INF)
	var rest: int = -1
	for point: Vector3 in head:
		var slice: int = int((hinge - point.z) / TEMPLE_SLICE_M)
		if point.z > hinge or slice >= side.size() or point.y > eye_height + SKULL_BAND_M.x:
			continue
		if absf(point.x) > skull[slice] + EAR_OUT_M and absf(point.x) < outer[slice] + shift[slice + 1] + TRACK_SPARE_M:
			top[slice] = maxf(top[slice], point.y)
			rest = slice if rest < 0 or top[slice] > top[rest] else rest
	var slope: float = -INF
	var over: float = INF
	for slice: int in rest + 1:
		if top[slice] > -INF:
			slope = maxf(slope, (top[slice] - EAR_SINK_M - under[slice]) / (slice + 1.0))
			over = minf(over, under[slice] - top[slice])
	var lift: PackedFloat32Array = [0.0]
	for slice: int in side.size():
		if rest < 0:
			lift.append(0.0)
		elif slice <= rest:
			lift.append(slope * (slice + 1.0))
		elif top[slice] == -INF:
			lift.append(lift[slice])
		else:
			lift.append(lift[slice] + clampf(top[slice] - EAR_SINK_M - under[slice] - lift[slice], -TIP_DROP_M, TIP_RISE_M))
	return {"shift": shift, "lift": lift, "rest": rest, "skull": skull, "over": over if over < INF else 0.0}


static func _bend(instance: MeshInstance3D, space: Transform3D, hinge: float, shift: PackedFloat32Array, lift: PackedFloat32Array) -> void:
	## A copy of the mesh with every vertex behind `hinge` moved sideways by `shift` and up by
	## `lift` (see temple_bend), blended inside each slice so the temple keeps its section.
	var bent: ArrayMesh = ArrayMesh.new()
	for surface: int in instance.mesh.get_surface_count():
		var arrays: Array = instance.mesh.surface_get_arrays(surface)
		var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
		for index: int in points.size():
			var there: Vector3 = space * points[index]
			var depth: float = (hinge - there.z) / TEMPLE_SLICE_M
			if depth <= 0.0:
				continue
			var slice: int = mini(int(depth), shift.size() - 2)
			var along: float = minf(depth - slice, 1.0)
			there.x += signf(there.x) * lerpf(shift[slice], shift[slice + 1], along)
			there.y += lerpf(lift[slice], lift[slice + 1], along)
			points[index] = space.affine_inverse() * there
		arrays[Mesh.ARRAY_VERTEX] = points
		bent.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays)
		bent.surface_set_material(surface, instance.mesh.surface_get_material(surface))
	instance.mesh = bent
