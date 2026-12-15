class_name ScanHead
extends Control
## The head of the base human as points beside ScanProgress. As the scan advances it turns
## from one side to the other, as the phone asked, and lights up from the neck to the crown.
## Example: head.progress = 0.4

const COUNT: int = 5200
## The head and the neck without the shoulders, in the mesh's metres.
const LOWEST: float = 1.525
const NECK: float = 0.085
const CENTRE: Vector3 = Vector3(0.0, 1.675, 0.02)
const REACH: float = 0.155
const DOT: float = 2.5
## Degrees to each side.
const TURN_DEG: float = 38.0

static var _points: PackedVector3Array = []
static var _normals: PackedVector3Array = []

var progress: float = 0.0:
	set(value):
		if not is_equal_approx(progress, value):
			progress = value
			queue_redraw()


func _init() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE


static func cloud() -> PackedVector3Array:
	## COUNT places spread over the skin, the same on every visit.
	if _points.is_empty():
		_sample()
	return _points


static func _sample() -> void:
	var body: HumanPart = HumanAssembler.part("body")
	var arrays: Array = body.surfaces[body.slot_index(FaceMesh.SLOT)]
	var at: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var turned: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
	var corners: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var total: PackedFloat32Array = []
	var area: float = 0.0
	for first: int in range(0, corners.size(), 3):
		var a: Vector3 = at[corners[first]]
		area += (at[corners[first + 1]] - a).cross(at[corners[first + 2]] - a).length() if _seen(a) else 0.0
		total.append(area)
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 4
	for index: int in COUNT:
		var first: int = total.bsearch(rng.randf() * area) * 3
		var u: float = sqrt(rng.randf())
		var v: float = rng.randf() * u
		var share: Vector3 = Vector3(1.0 - u, u - v, v)
		_points.append(at[corners[first]] * share.x + at[corners[first + 1]] * share.y + at[corners[first + 2]] * share.z)
		_normals.append(turned[corners[first]])


static func _seen(point: Vector3) -> bool:
	return point.y > LOWEST and (point.y > LOWEST + 0.05 or absf(point.x) < NECK)


func _draw() -> void:
	var turn: Basis = Basis(Vector3.UP, deg_to_rad(lerpf(-TURN_DEG, TURN_DEG, progress)))
	var points: PackedVector3Array = cloud()
	var scale_px: float = minf(size.x, size.y) * 0.5 / REACH
	var line: float = lerpf(LOWEST, CENTRE.y + REACH, clampf(progress, 0.0, 1.0))
	for index: int in points.size():
		var facing: float = (turn * _normals[index]).z
		if facing < 0.05:
			continue
		var place: Vector3 = turn * (points[index] - CENTRE)
		var lit: bool = points[index].y <= line
		var ink: Color = Color(UiTokens.INK if lit else UiTokens.MUTED, (0.35 + 0.65 * facing) * (1.0 if lit else 0.4))
		draw_rect(Rect2(size * 0.5 + Vector2(place.x, -place.y) * scale_px, Vector2(DOT, DOT)), ink)
