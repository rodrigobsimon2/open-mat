class_name UfcOpensStands
extends RefCounted
## The arena bowl around the floor of the UFC BJJ Opens: four banks of dark
## seats rising from the floor, teams and families occupying about half the seats, the perimeter wall and the roof with its
## lighting grid. Seated people are the ADCC venue's crowd snapshots.
## Example: UfcOpensStands.build(venue_root)

const ROWS: int = 12
const ROW_DEPTH_M: float = 0.9
const ROW_RISE_M: float = 0.42
const SEAT_PITCH_M: float = 0.62
## Clear floor between the arena floor edge and the first row.
const SETBACK_M: float = 1.5
## Operator 13/12/2026: "tem torcida demais nos ufc bjj opens, diminua" (was 0.49), and
## 18/12/2026: "tem que diminuir a audiencia do UFC BJJ OPEN também" (was 0.2). Calibration.
const OCCUPANCY: float = 0.1
const ROOF_HEIGHT_M: float = 19.0
## The back bank stops short of both corners, the way to the exit doors in the arena wall
## (VenueLife.EXITS, 14/12/2026).
const CORNER_AISLE_M: float = 5.0
const SEAT_BLUE: Color = Color("#141a2b")
const CONCRETE: Color = Color("#202227")
const PEOPLE_MODELS: Array[int] = [0, 2, 3, 4, 6, 7, 9, 11]


class Bank:
	## One side of the bowl: where its first row starts, which way the row
	## runs and which way the bank climbs (away from the floor).
	var start: Vector3
	var along: Vector3
	var outward: Vector3
	var length_m: float

	func _init(from: Vector3, run: Vector3, climb: Vector3, length: float) -> void:
		start = from
		along = run
		outward = climb
		length_m = length

	func seat(row: int, column: int) -> Transform3D:
		## Foot of one seat, facing the floor.
		var at: Vector3 = (
			start
			+ along * (column + 0.5) * SEAT_PITCH_M
			+ outward * (row + 0.5) * ROW_DEPTH_M
			+ Vector3.UP * (row + 1) * ROW_RISE_M
		)
		return Transform3D(Basis.looking_at(outward, Vector3.UP), at)


static func banks() -> Array[Bank]:
	var low: Vector2 = UfcOpensVenue.FLOOR_MIN - Vector2(SETBACK_M, SETBACK_M)
	var high: Vector2 = UfcOpensVenue.FLOOR_MAX + Vector2(SETBACK_M, SETBACK_M)
	var size: Vector2 = high - low
	return [
		Bank.new(Vector3(low.x + CORNER_AISLE_M, 0, low.y), Vector3.RIGHT, Vector3.FORWARD, size.x - CORNER_AISLE_M * 2.0),
		Bank.new(Vector3(high.x, 0, high.y), Vector3.LEFT, Vector3.BACK, size.x),
		Bank.new(Vector3(low.x, 0, high.y), Vector3.FORWARD, Vector3.LEFT, size.y),
		Bank.new(Vector3(high.x, 0, low.y), Vector3.BACK, Vector3.RIGHT, size.y),
	]


static func build(root: Node3D) -> void:
	var stands: Node3D = Node3D.new()
	stands.name = "Stands"
	root.add_child(stands)
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 20261203
	var seats: Array[Transform3D] = []
	var people: Array[Array] = []
	for variant: int in range(PEOPLE_MODELS.size() * 4):
		people.append([])
	var all: Array[Bank] = banks()
	for index: int in range(all.size()):
		_build_steps(stands, all[index], index)
		_fill(all[index], rng, seats, people)
	_build_seats(stands, seats)
	_build_people(stands, people)
	_build_shell(stands)


static func _build_steps(stands: Node3D, bank: Bank, index: int) -> void:
	## Concrete risers: one slab per row, full length of the bank.
	var slab: BoxMesh = IbjjfPavilion.box_mesh(
		Vector3(bank.length_m, ROW_RISE_M, ROW_DEPTH_M), IbjjfPavilion.material(CONCRETE, 0.9)
	)
	var placements: Array[Transform3D] = []
	var facing: Basis = Basis.looking_at(bank.outward, Vector3.UP)
	for row: int in range(ROWS):
		var at: Vector3 = (
			bank.start
			+ bank.along * bank.length_m * 0.5
			+ bank.outward * (row + 0.5) * ROW_DEPTH_M
			+ Vector3.UP * (row + 0.5) * ROW_RISE_M
		)
		placements.append(Transform3D(facing, at))
	IbjjfPavilion.multi(stands, "Steps%d" % index, slab, placements)


static func _fill(
	bank: Bank, rng: RandomNumberGenerator, seats: Array[Transform3D], people: Array[Array]
) -> void:
	var columns: int = int(bank.length_m / SEAT_PITCH_M)
	for row: int in range(ROWS):
		for column: int in range(columns):
			if column % 22 >= 20:
				continue  # stairways
			var foot: Transform3D = bank.seat(row, column)
			seats.append(foot)
			if rng.randf() < OCCUPANCY * float(GraphicsQuality.knob("crowd")):
				people[rng.randi_range(0, people.size() - 1)].append(
					foot.rotated_local(Vector3.UP, rng.randf_range(-0.2, 0.2))
				)


static func _build_seats(stands: Node3D, seats: Array[Transform3D]) -> void:
	## Tripo stadium seats (inputs/arena_models/stadium-seat.fbx, 13/12/2026).
	var pans: Array[Transform3D] = []
	for foot: Transform3D in seats:
		pans.append(foot.translated_local(Vector3.UP * VenueProps.SEAT_PAN_M))
	VenueProps.seats(stands, "SeatPans", pans, SEAT_BLUE.lightened(0.35))


static func _build_people(stands: Node3D, people: Array[Array]) -> void:
	for index: int in range(people.size()):
		var id: int = PEOPLE_MODELS[index % PEOPLE_MODELS.size()]
		var mesh_path: String = "res://assets/venues/adcc/seated_detail_%03d.res" % id
		if not ResourceLoader.exists(mesh_path):
			continue
		var placements: Array[Transform3D] = []
		placements.assign(people[index])
		var batch: MultiMeshInstance3D = IbjjfPavilion.multi(
			stands, "Fans%02d" % index, load(mesh_path) as Mesh, placements
		)
		var shirt: ShaderMaterial = ShaderMaterial.new()
		shirt.shader = preload("res://arena/seated_audience.gdshader")
		shirt.set_shader_parameter("clothing", load("res://assets/crowd/textures/%03d_%02d.dds" % [id, index / PEOPLE_MODELS.size()]))
		batch.material_override = shirt


static func shell_bounds() -> Rect2:
	## Outer wall of the bowl on the floor plane, behind the last row.
	var depth: float = SETBACK_M + ROWS * ROW_DEPTH_M + 1.0
	return Rect2(
		UfcOpensVenue.FLOOR_MIN, UfcOpensVenue.FLOOR_MAX - UfcOpensVenue.FLOOR_MIN
	).grow(depth)


static func _build_shell(stands: Node3D) -> void:
	## Apron between floor and first row, the perimeter wall and the roof.
	var bounds: Rect2 = shell_bounds()
	var center: Vector2 = bounds.get_center()
	var dark: StandardMaterial3D = IbjjfPavilion.material(Color("#0b0c10"), 1.0)
	IbjjfPavilion.plane(
		stands, "Apron", Vector3(center.x, -UfcOpensVenue.MAT_THICKNESS_M - 0.01, center.y),
		bounds.size, IbjjfPavilion.material(CONCRETE, 0.8)
	)
	IbjjfPavilion.box(
		stands, "Roof", Vector3(center.x, ROOF_HEIGHT_M, center.y),
		Vector3(bounds.size.x, 0.3, bounds.size.y), dark
	)
	var walls: Array = [
		[Vector3(center.x, 0, bounds.position.y), Vector3(bounds.size.x, ROOF_HEIGHT_M, 0.3)],
		[Vector3(center.x, 0, bounds.end.y), Vector3(bounds.size.x, ROOF_HEIGHT_M, 0.3)],
		[Vector3(bounds.position.x, 0, center.y), Vector3(0.3, ROOF_HEIGHT_M, bounds.size.y)],
		[Vector3(bounds.end.x, 0, center.y), Vector3(0.3, ROOF_HEIGHT_M, bounds.size.y)],
	]
	for index: int in range(walls.size()):
		var at: Vector3 = walls[index][0]
		IbjjfPavilion.box(stands, "Wall%d" % index, at + Vector3.UP * ROOF_HEIGHT_M * 0.5, walls[index][1], dark)
