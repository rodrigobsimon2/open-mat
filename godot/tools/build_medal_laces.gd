extends SceneTree
## The ribbons of the podium medals (MedalLace): a loop round the neck is dropped on the base
## human in his rash guard, and again in his gi, until it hangs still; then every point is tied to the skin under
## it. lace_0 carries the medal of the step, lace_1, longer, the one of the division.
## Usage: godot --headless --path godot -s tools/build_medal_laces.gd [-- gi [1]]  (one ribbon: ~1.5 min)

## What is worn on the chest -> its two laces (PodiumMedal.lace_path).
const OUT: Dictionary[String, String] = {"rash_short": PodiumMedal.LACE, "gi": PodiumMedal.GI_LACE}
## Where each ribbon ends over the breastbone (m over the floor, bind pose).
const ENDS: PackedFloat32Array = [1.315, 1.205]
const ROWS: int = 44
const WIDTH_M: float = 0.021
## Clear of the cloth at the middle of the ribbon, and the second one further out, so that
## two ribbons never share a place.
const CLEAR: PackedFloat32Array = [0.0034, 0.0016]
## The gi is quilted and folded: this much further off it.
const GI_CLEAR_M: float = 0.0035
const FALLS: int = 260
const NECK_Y: float = 1.525
## The chest behind a disc: a grid of 5 x 5 over this size.
const DISC_M: float = 0.094
const GRID: int = 5
const CUBE_M: float = 0.008

## The cloth and the neck the ribbon rests on.
var points: PackedVector3Array = []
var normals: PackedVector3Array = []
var cloth: PackedVector3Array = []
## What the ribbon is tied to (PodiumMedal.part_of).
var body: HumanPart
var morphs: Dictionary
## Triangles of the skin near the neck and the chest: slot, corners, places, normals.
var skin: Array[Dictionary] = []


func _initialize() -> void:
	morphs = HumanAppearance.new().morph_weights()
	var asked: PackedStringArray = OS.get_cmdline_user_args()
	for worn: String in OUT:
		if asked.is_empty() or worn == asked[0]:
			_lay_over(worn, asked[1].to_int() if asked.size() > 1 else -1)
	quit()


func _lay_over(worn: String, only: int) -> void:
	points.clear()
	normals.clear()
	cloth.clear()
	skin.clear()
	body = HumanAssembler.part("gi" if worn == "gi" else "body")
	_read_skin()
	_read_cloth(worn)
	var further: float = GI_CLEAR_M if worn == "gi" else 0.0
	for index: int in ENDS.size() if only < 0 else [only]:
		var line: PackedVector3Array = _hung(ENDS[index], CLEAR[index] + further)
		var lace: MedalLace = _tied(line, CLEAR[index] + further)
		var problem: Error = ResourceSaver.save(lace, OUT[worn] % index, ResourceSaver.FLAG_COMPRESS)
		print("%s: %d points, ends at %s (%s)" % [OUT[worn] % index, lace.slots.size(), line[ROWS], error_string(problem)])


func _near(place: Vector3) -> bool:
	return place.y > 1.05 and place.y < 1.62 and absf(place.x) < 0.2


## Not the inside of a collar or of a fold.
func _faces_out(place: Vector3, turn: Vector3) -> bool:
	return turn.dot(Vector3(place.x, 0.0, place.z - 0.02)) > 0.0 or turn.y > 0.5


func _read_skin() -> void:
	for slot: int in body.slots.size():
		if not body.slots[slot] in ["head", "collar", "torso", "upper", "gi", "chest"]:
			continue
		var arrays: Array = body.mixed_arrays(slot, morphs)
		var place: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
		var turn: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
		var index: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
		for first: int in range(0, index.size(), 3):
			var a: int = index[first]
			var b: int = index[first + 1]
			var c: int = index[first + 2]
			if _near(place[a]) and _faces_out(place[a], turn[a]):
				skin.append({"slot": slot, "corners": [a, b, c], "a": place[a], "b": place[b], "c": place[c], "n": [turn[a], turn[b], turn[c]]})
		if body.slots[slot] == "head":
			for vertex: int in place.size():
				if _near(place[vertex]) and place[vertex].y > 1.5:
					points.append(place[vertex])
					normals.append(turn[vertex])


func _read_cloth(worn: String) -> void:
	## The outer face of what is worn, whose normals leave the skin.
	var part: HumanPart = HumanAssembler.part(worn)
	for slot: int in part.slots.size():
		_read_slot(part.mixed_arrays(slot, morphs))
	if worn == "gi":
		_thin_out()


func _thin_out() -> void:
	## The gi's cloth is dense and folded: one place in each small cube is enough to lie on, the
	## one furthest from the body.
	var kept: Dictionary[Vector3i, int] = {}
	for vertex: int in points.size():
		var cube: Vector3i = Vector3i((points[vertex] / CUBE_M).floor())
		if not kept.has(cube) or (points[vertex] - points[kept[cube]]).dot(normals[vertex]) > 0.0:
			kept[cube] = vertex
	var before: Array = [points.duplicate(), normals.duplicate()]
	points.clear()
	normals.clear()
	for vertex: int in kept.values():
		points.append(before[0][vertex])
		normals.append(before[1][vertex])
	print("%d places to lie on, of %d" % [points.size(), before[0].size()])


func _read_slot(arrays: Array) -> void:
	var place: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var turn: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
	for vertex: int in place.size():
		if _near(place[vertex]) and _faces_out(place[vertex], turn[vertex]):
			points.append(place[vertex])
			normals.append(turn[vertex])
	var index: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	for corner: int in index:
		cloth.append(place[corner])


func _above(at: Vector3) -> Vector4:
	## The normal of what is under a place and the height over it, from the four nearest vertices.
	var best: PackedInt32Array = [-1, -1, -1, -1]
	var gaps: PackedFloat32Array = [9.0, 9.0, 9.0, 9.0]
	for vertex: int in points.size():
		var gap: float = points[vertex].distance_squared_to(at)
		if gap >= gaps[3]:
			continue
		var row: int = 3
		while row > 0 and gaps[row - 1] > gap:
			gaps[row] = gaps[row - 1]
			best[row] = best[row - 1]
			row -= 1
		gaps[row] = gap
		best[row] = vertex
	var height: float = 0.0
	var normal: Vector3 = Vector3.ZERO
	var total: float = 0.0
	for row: int in 4:
		var pull: float = 1.0 / pow(sqrt(gaps[row]) + 0.002, 2.0)
		height += (at - points[best[row]]).dot(normals[best[row]]) * pull
		normal += normals[best[row]] * pull
		total += pull
	normal = normal.normalized()
	return Vector4(normal.x, normal.y, normal.z, height / total)


func _hung(end_y: float, clear: float) -> PackedVector3Array:
	## Half of the loop, from the nape to the breastbone on his left, once it hangs still: its
	## length is found so that it ends at `end_y`.
	var line: PackedVector3Array = []
	for row: int in ROWS + 1:
		var turn: float = PI * row / ROWS
		line.append(Vector3(sin(turn) * 0.095, lerpf(NECK_Y + 0.02, end_y, pow(float(row) / ROWS, 1.6)), 0.03 - cos(turn) * 0.125))
	var length: float = 0.36 + ENDS[0] - end_y  # started too short, it catches under the lapel
	for attempt: int in 6:
		for fall: int in FALLS if attempt == 0 else FALLS / 3:
			_fall(line, length / ROWS, clear)
		if attempt == 5 or absf(line[ROWS].y - end_y) > 0.02:
			print("  attempt %d: length %.3f, ends at %.3f" % [attempt, length, line[ROWS].y])
		length += line[ROWS].y - end_y
	return line


func _fall(line: PackedVector3Array, piece: float, clear: float) -> void:
	## One step: everything sinks, the medal's end most; the ribbon does not stretch, stays on
	## the middle plane at both ends and never enters the body.
	for row: int in line.size():
		line[row] += Vector3.DOWN * (0.0035 if row == ROWS else 0.0004)
	for _pass: int in 12:
		for row: int in ROWS:
			var gap: Vector3 = line[row + 1] - line[row]
			var extra: Vector3 = gap * (0.5 * (1.0 - piece / maxf(gap.length(), 1e-6)))
			line[row] += extra
			line[row + 1] -= extra
		line[0].x = 0.0
		line[ROWS].x = 0.0
	for row: int in line.size():
		var under: Vector4 = _above(line[row])
		if under.w < clear:
			line[row] += Vector3(under.x, under.y, under.z) * (clear - under.w)
	line[0].x = 0.0
	line[ROWS].x = 0.0


func _tied(half: PackedVector3Array, clear: float) -> MedalLace:
	## Both halves as a strip three points wide, then the place the disc hangs from and the
	## chest behind it.
	var lace: MedalLace = MedalLace.new()
	for side: int in [1, -1]:
		var first: int = lace.uvs.size()
		for row: int in ROWS + 1:
			_add_row(lace, half, row, side, clear)
		for row: int in ROWS:
			for column: int in 2:
				var at: int = first + row * 3 + column
				# Mirrored, the other half shows its back: Godot lights that side as if turned away.
				lace.triangles.append_array([at, at + 1, at + 3, at + 1, at + 4, at + 3] if side > 0 else [at, at + 3, at + 1, at + 1, at + 3, at + 4])
	_tie(lace, half[ROWS])
	for row: int in GRID:
		for column: int in GRID:
			var across: float = (float(column) / (GRID - 1) - 0.5) * DISC_M
			var down: float = half[ROWS].y - 0.012 - DISC_M * float(row) / (GRID - 1)
			_tie(lace, _front(across, down))
	return lace


func _add_row(lace: MedalLace, half: PackedVector3Array, row: int, side: int, clear: float) -> void:
	var along: Vector3 = (half[mini(row + 1, ROWS)] - half[maxi(row - 1, 0)]).normalized()
	var under: Vector4 = _above(half[row])
	var across: Vector3 = Vector3(under.x, under.y, under.z).cross(along).normalized()
	for column: int in 3:
		var at: Vector3 = half[row] + across * ((column - 1) * 0.5 * WIDTH_M)
		var edge: Vector4 = _above(at)
		at += Vector3(edge.x, edge.y, edge.z) * maxf(clear * 0.8 - edge.w, 0.0)
		# His right half lies over the left one where the two meet.
		at += Vector3(edge.x, edge.y, edge.z) * (0.0012 if side < 0 else 0.0)
		_tie(lace, at if side > 0 else _off_the_cloth(Vector3(-at.x, at.y, at.z), clear * 0.8))
		lace.uvs.append(Vector2(column * 0.5, float(row) / ROWS))


## The other half is laid as the mirror of the first, and a jacket is not the same on both sides.
func _off_the_cloth(at: Vector3, clear: float) -> Vector3:
	var under: Vector4 = _above(at)
	return at + Vector3(under.x, under.y, under.z) * maxf(clear - under.w, 0.0)


func _front(x: float, y: float) -> Vector3:
	## The cloth of the chest at (x, y), seen from the front.
	var best: Vector3 = Vector3(x, y, -9.0)
	for first: int in range(0, cloth.size(), 3):
		var hit: Variant = Geometry3D.segment_intersects_triangle(Vector3(x, y, 0.5), Vector3(x, y, 0.0), cloth[first], cloth[first + 1], cloth[first + 2])
		if hit != null and (hit as Vector3).z > best.z:
			best = hit
	return best


func _tie(lace: MedalLace, at: Vector3) -> void:
	## The place of `at` on the nearest triangle of the skin.
	var best: Dictionary = {}
	var nearest: float = 9.0
	for face: Dictionary in skin:
		var share: Vector3 = _closest(at, face["a"], face["b"], face["c"])
		var on: Vector3 = face["a"] * share.x + face["b"] * share.y + face["c"] * share.z
		if on.distance_squared_to(at) < nearest:
			nearest = on.distance_squared_to(at)
			best = {"face": face, "share": share, "on": on}
	var corner: Array = best["face"]["n"]
	var share: Vector3 = best["share"]
	var normal: Vector3 = ((corner[0] as Vector3) * share.x + (corner[1] as Vector3) * share.y + (corner[2] as Vector3) * share.z).normalized()
	lace.slots.append(best["face"]["slot"])
	lace.corners.append_array(PackedInt32Array(best["face"]["corners"]))
	lace.shares.append(share)
	lace.heights.append((at - (best["on"] as Vector3)).dot(normal))


static func _closest(at: Vector3, a: Vector3, b: Vector3, c: Vector3) -> Vector3:
	## Barycentric shares of the point of the triangle nearest to `at`.
	var plane: Vector3 = (b - a).cross(c - a)
	var area: float = plane.length_squared()
	if area > 1e-16:
		var v: float = (at - a).cross(c - a).dot(plane) / area
		var w: float = (b - a).cross(at - a).dot(plane) / area
		if v >= 0.0 and w >= 0.0 and v + w <= 1.0:
			return Vector3(1.0 - v - w, v, w)
	var corners: PackedVector3Array = [a, b, c]
	var best: Vector3 = Vector3.RIGHT
	var nearest: float = INF
	for side: int in 3:
		var from: Vector3 = corners[side]
		var to: Vector3 = corners[(side + 1) % 3]
		var run: float = clampf((at - from).dot(to - from) / maxf((to - from).length_squared(), 1e-12), 0.0, 1.0)
		if from.lerp(to, run).distance_squared_to(at) < nearest:
			nearest = from.lerp(to, run).distance_squared_to(at)
			best = Vector3.ZERO
			best[side] = 1.0 - run
			best[(side + 1) % 3] = run
	return best
