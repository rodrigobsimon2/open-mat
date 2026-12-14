extends SceneTree
## Adds a scanned face to the base human's parts as the morph "face_scan_<id>": the
## offsets tools/blender/face_scan_fit.py found for the head of the body, and the same
## movement carried to the eyes, brows, lashes and teeth, which sit on it.
## Usage: godot --headless --path godot -s tools/build_face_scan.gd -- <id> <offsets.json>

const SLOT: String = "head"
const FOLLOWERS: PackedStringArray = ["eyes", "eyebrows", "eyelashes", "teeth"]
## A follower vertex takes the movement of the head vertices nearest to it, none past this.
const REACH_M: float = 0.03
const NEAREST: int = 4
## Parts that move whole, one shift for each side of the face.
const RIGID: PackedStringArray = ["eyes"]


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() < 2:
		push_error("usage: build_face_scan.gd -- <id> <offsets.json>, got %s" % [args])
		quit(1)
		return
	var morph: String = HumanAppearance.SCAN_MORPH % args[0]
	var fit: Dictionary = JSON.parse_string(FileAccess.get_file_as_string(args[1]))
	var neutral: Dictionary = HumanAppearance.new().morph_weights()
	var body: HumanPart = load(HumanAssembler.PARTS_DIR % "body") as HumanPart
	var surface: int = body.slot_index(SLOT)
	var arrays: Array = body.mixed_arrays(surface, neutral)
	var moved: PackedInt32Array = PackedInt32Array(fit["vertex"])
	var offsets: PackedVector3Array = []
	for row: Array in fit["offset"]:
		offsets.append(Vector3(row[0], row[1], row[2]))
	body.morphs[surface][morph] = [moved, offsets, _turns(arrays, moved, offsets)]
	_save(body, "body", morph)
	var anchors: PackedVector3Array = []
	for vertex: int in moved:
		anchors.append((arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array)[vertex])
	for follower: String in FOLLOWERS:
		_follow(follower, morph, neutral, anchors, offsets)
	quit()


func _save(part: HumanPart, name: String, morph: String) -> void:
	var path: String = HumanAssembler.PARTS_DIR % name
	var failure: Error = ResourceSaver.save(part, path, ResourceSaver.FLAG_COMPRESS)
	print("%s: %s (error %d)" % [path, morph, failure])


func _follow(name: String, morph: String, neutral: Dictionary, anchors: PackedVector3Array, offsets: PackedVector3Array) -> void:
	var part: HumanPart = load(HumanAssembler.PARTS_DIR % name) as HumanPart
	for surface: int in part.slots.size():
		var points: PackedVector3Array = part.mixed_arrays(surface, neutral)[Mesh.ARRAY_VERTEX]
		var moved: PackedInt32Array = []
		var carried: PackedVector3Array = []
		for vertex: int in points.size():
			var offset: Vector3 = carried_offset(points[vertex], anchors, offsets)
			if offset.length() > 0.00005:
				moved.append(vertex)
				carried.append(offset)
		if name in RIGID:
			moved = PackedInt32Array(range(points.size()))
			carried = rigid_offsets(points, anchors, offsets)
		var still: PackedVector3Array = []
		still.resize(moved.size())
		part.morphs[surface][morph] = [moved, carried, still]
	_save(part, name, morph)


static func rigid_offsets(points: PackedVector3Array, anchors: PackedVector3Array, offsets: PackedVector3Array) -> PackedVector3Array:
	## One shift for each side of the face (x below and above 0): an eyeball moves whole
	## with its socket. Carried vertex by vertex, the eyelids pulled it out of shape.
	var sums: Array[Vector3] = [Vector3.ZERO, Vector3.ZERO]
	var counts: PackedInt32Array = [0, 0]
	for point: Vector3 in points:
		var offset: Vector3 = carried_offset(point, anchors, offsets)
		if offset != Vector3.ZERO:
			sums[int(point.x > 0.0)] += offset
			counts[int(point.x > 0.0)] += 1
	var out: PackedVector3Array = []
	for point: Vector3 in points:
		var side: int = int(point.x > 0.0)
		out.append(sums[side] / maxi(counts[side], 1))
	return out


static func carried_offset(point: Vector3, anchors: PackedVector3Array, offsets: PackedVector3Array) -> Vector3:
	## The movement of the NEAREST anchors within REACH_M of `point`, weighted by closeness.
	## Example: carried_offset(Vector3.ZERO, [Vector3.ZERO], [Vector3.UP]) -> Vector3.UP
	var best: Array[Vector2] = []  # (distance, anchor index)
	for index: int in anchors.size():
		var distance: float = point.distance_to(anchors[index])
		if distance < REACH_M:
			best.append(Vector2(distance, index))
	best.sort_custom(func(a: Vector2, b: Vector2) -> bool: return a.x < b.x)
	var total: Vector3 = Vector3.ZERO
	var weight: float = 0.0
	for pick: Vector2 in best.slice(0, NEAREST):
		var share: float = 1.0 / (pick.x + 0.001)
		total += offsets[int(pick.y)] * share
		weight += share
	return total / weight if weight > 0.0 else Vector3.ZERO


static func _turns(arrays: Array, moved: PackedInt32Array, offsets: PackedVector3Array) -> PackedVector3Array:
	## How the normal of each moved vertex changes with the morph.
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var index: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var after: PackedVector3Array = points.duplicate()
	for row: int in moved.size():
		after[moved[row]] += offsets[row]
	var was: PackedVector3Array = smooth_normals(points, index)
	var now: PackedVector3Array = smooth_normals(after, index, points)
	var turns: PackedVector3Array = []
	for vertex: int in moved:
		turns.append(now[vertex] - was[vertex])
	return turns


static func smooth_normals(points: PackedVector3Array, index: PackedInt32Array, weld_by: PackedVector3Array = []) -> PackedVector3Array:
	## Area-weighted vertex normals, shared by the vertices that sit on one point of
	## `weld_by` (the UV seams split them). Godot winds its triangles clockwise.
	var key_points: PackedVector3Array = points if weld_by.is_empty() else weld_by
	var sums: Dictionary = {}
	for corner: int in range(0, index.size(), 3):
		var a: Vector3 = points[index[corner]]
		var face: Vector3 = (points[index[corner + 2]] - a).cross(points[index[corner + 1]] - a)
		for vertex: int in [index[corner], index[corner + 1], index[corner + 2]]:
			var key: Vector3i = Vector3i((key_points[vertex] * 100000.0).round())
			sums[key] = sums.get(key, Vector3.ZERO) + face
	var normals: PackedVector3Array = []
	for vertex: int in points.size():
		normals.append((sums.get(Vector3i((key_points[vertex] * 100000.0).round()), Vector3.UP) as Vector3).normalized())
	return normals
