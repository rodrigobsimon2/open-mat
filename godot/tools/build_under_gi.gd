extends SceneTree
## How deep the skin sinks where the gi lies over it: the morph `under_gi` of the slots a gi shows
## (assets/humans/parts/human_under_gi.res, a HumanPart with nothing else in it, which HumanAssembler.part
## adds to the body and to the gi's own piece of chest).
## The cloth follows the bones with weights evened out over it, the skin with its own: when the trunk bends
## the chest and the base of the neck came through the lapels (operator 27/12/2026: "O kimono ainda fica
## mostrando a pele embaixo em algumas posições"). Over the clips of the gi, one moment in 40, the chest and
## the neck in front of their own cloth went from 16.0 cm² a fighter to 0.7.
## Run after build_human_parts.gd made the body or the gi: godot --headless --path godot -s tools/build_under_gi.gd

const OUT: String = "res://assets/humans/parts/human_under_gi.res"
## Metres, by slot. Nobody sees this skin; what the cloth leaves in sight stays where it was.
const DEPTH_M: Dictionary = {"chest": 0.032, "collar": 0.032, "head": 0.012, "feet": 0.012, "wrists": 0.006, "hands": 0.005}
## Share of the ways off the skin that meet cloth: none of the depth at the first, all of it at the second.
const COVERED: Vector2 = Vector2(0.6, 0.85)
const WAYS: int = 40
const REACH_M: float = 0.09
## The cloth is tried in centimetres: Godot's segment test drops triangles as small as the gi's in metres
## (its determinant is under CMP_EPSILON), which left half of the chest as if it were bare.
const CM: float = 100.0
const EVEN_ROUNDS: int = 4
## Offsets shorter than this are left out.
const STILL_M: float = 0.0002

## One entry a place: vertices of two slots at the same place move as one, or the skin would tear.
var _places: Dictionary = {}
var _points: PackedVector3Array = []
var _normals: PackedVector3Array = []
var _depths: PackedFloat32Array = []
var _around: Array[Dictionary] = []


func _initialize() -> void:
	var body: HumanPart = load(HumanAssembler.PARTS_DIR % "body")
	var gi: HumanPart = load(HumanAssembler.PARTS_DIR % "gi")
	var cloth: TriangleMesh = _solid(gi.surfaces[gi.slot_index("gi")])
	for slot: String in DEPTH_M:
		_gather(_source(body, gi, slot), DEPTH_M[slot])
	var sink: PackedFloat32Array = _evened(_sunk(cloth))
	var part: HumanPart = HumanPart.new()
	for slot: String in DEPTH_M:
		part.slots.append(slot)
		part.morphs.append({HumanAssembler.UNDER_GI: _offsets(_source(body, gi, slot), sink)})
		print("%s\t%d vertices sink" % [slot, part.morphs.back()[HumanAssembler.UNDER_GI][0].size()])
	quit(ResourceSaver.save(part, OUT, ResourceSaver.FLAG_COMPRESS))


static func _source(body: HumanPart, gi: HumanPart, slot: String) -> Array:
	return gi.surfaces[gi.slot_index(slot)] if gi.slot_index(slot) >= 0 else body.surfaces[body.slot_index(slot)]


static func _solid(arrays: Array) -> TriangleMesh:
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var corners: PackedVector3Array = []
	for index: int in arrays[Mesh.ARRAY_INDEX] as PackedInt32Array:
		corners.append(points[index] * CM)
	var solid: TriangleMesh = TriangleMesh.new()
	solid.create_from_faces(corners)
	return solid


func _gather(arrays: Array, depth: float) -> void:
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	for vertex: int in points.size():
		if not _places.has(_key(points[vertex])):
			_places[_key(points[vertex])] = _points.size()
			_points.append(points[vertex])
			_normals.append((arrays[Mesh.ARRAY_NORMAL] as PackedVector3Array)[vertex])
			_depths.append(depth)
			_around.append({})
	var corners: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	for corner: int in corners.size():
		var next: int = corner + 1 if corner % 3 < 2 else corner - 2
		var ends: Array[int] = [_places[_key(points[corners[corner]])], _places[_key(points[corners[next]])]]
		_around[ends[0]][ends[1]] = true
		_around[ends[1]][ends[0]] = true


static func _key(point: Vector3) -> Vector3i:
	return Vector3i((point * 20000.0).round())


func _sunk(cloth: TriangleMesh) -> PackedFloat32Array:
	var sink: PackedFloat32Array = []
	for place: int in _points.size():
		sink.append(_depths[place] * clampf(inverse_lerp(COVERED.x, COVERED.y, _cover(cloth, place)), 0.0, 1.0))
	return sink


## The share of the ways off the skin at a place that meet cloth.
func _cover(cloth: TriangleMesh, place: int) -> float:
	var tried: int = 0
	var met: int = 0
	for way: int in WAYS:
		var rise: float = 1.0 - (way + 0.5) * 2.0 / WAYS
		var turn: float = way * PI * (3.0 - sqrt(5.0))
		var towards: Vector3 = Vector3(cos(turn) * sqrt(1.0 - rise * rise), sin(turn) * sqrt(1.0 - rise * rise), rise)
		if towards.dot(_normals[place]) <= 0.35:
			continue
		var start: Vector3 = _points[place] + _normals[place] * 0.001
		tried += 1
		met += int(not cloth.intersect_segment(start * CM, (start + towards * REACH_M) * CM).is_empty())
	return float(met) / maxi(tried, 1)


func _evened(sink: PackedFloat32Array) -> PackedFloat32Array:
	for _round: int in EVEN_ROUNDS:
		var before: PackedFloat32Array = sink.duplicate()
		for place: int in sink.size():
			var sum: float = 0.0
			for other: int in _around[place]:
				sum += before[other]
			sink[place] = lerpf(before[place], sum / maxi(_around[place].size(), 1), 0.5)
	return sink


func _offsets(arrays: Array, sink: PackedFloat32Array) -> Array:
	## As HumanPart.morphs has them: [vertex indices, position offsets, normal offsets].
	var moved: PackedInt32Array = []
	var offsets: PackedVector3Array = []
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	for vertex: int in points.size():
		var place: int = _places[_key(points[vertex])]
		if sink[place] > STILL_M:
			moved.append(vertex)
			offsets.append(_normals[place] * -sink[place])
	var turns: PackedVector3Array = []
	turns.resize(moved.size())
	return [moved, offsets, turns]
