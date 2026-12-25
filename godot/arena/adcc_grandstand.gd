class_name AdccGrandstand
extends RefCounted
## Seated crowd meshes are snapshots of the venue's audience rigs. Grouping by
## bank keeps distant upper seats cheap and lets the camera cull the far wall.

const MODELS: Array[int] = [0, 2, 3, 4, 6, 7, 9, 11]
const VARIANTS: int = 32
## How many seats are taken, from the first row of a bank to its last (operator
## 18/12/2026: "ADCC OPEN está com muita torcida, pode remover uma galera de lá"; it was
## 98,5% everywhere). An Open fills the front and thins out behind: about a third of the
## house. My calibration.
const FRONT_FILL: float = 0.55
const BACK_FILL: float = 0.18


static func sector(
	root: Node3D, side: float, rows: int, start_x: float, base: float, pitch: float, rise: float
) -> void:
	var sector_root: Node3D = AdccArenaVenue.section(
		root, "Seats_%d_%d" % [int(start_x), int(side)]
	)
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 1203 + int(start_x * 10 + side)
	var seats: Array[Transform3D] = []
	var people: Array[Array] = []
	for variant: int in range(VARIANTS):
		people.append([])
	for row: int in range(rows):
		var x: float = side * (start_x + (row + 0.5) * pitch)
		var y: float = base + (row + 1) * rise
		_fill_row(Vector2(x, y), rng, seats, people, lerpf(FRONT_FILL, BACK_FILL, float(row) / maxi(rows - 1, 1)))
	_furniture(sector_root, seats, rise == 0.0)
	_people(sector_root, people)


static func _fill_row(
	xy: Vector2,
	rng: RandomNumberGenerator,
	seats: Array[Transform3D],
	people: Array[Array],
	fill: float
) -> void:
	var inward: Basis = Basis(Vector3.UP, -signf(xy.x) * PI * 0.5)
	for column: int in range(-41, 42):
		var z: float = column * 0.78
		if absf(z - roundf(z / 11.5) * 11.5) < 1.03:
			continue
		var foot: Transform3D = Transform3D(inward, Vector3(xy.x, xy.y, z))
		seats.append(foot.translated_local(Vector3(0, 0.41, 0)))
		if rng.randf() < fill * float(GraphicsQuality.knob("crowd")):
			var yaw: float = rng.randf_range(-0.16, 0.16)
			var person: Transform3D = foot.rotated_local(Vector3.UP, yaw)
			people[rng.randi_range(0, VARIANTS - 1)].append(
				person.translated_local(Vector3(0, 0.04, 0))
			)


static func _furniture(root: Node3D, seats: Array[Transform3D], courtside: bool) -> void:
	## Tripo stadium seats (inputs/arena_models/stadium-seat.fbx, 13/12/2026).
	var tint: Color = Color("#6b7686") if courtside else Color("#d2283c")
	VenueProps.seats(root, "SeatPans", seats, tint)


static func _people(root: Node3D, people: Array[Array]) -> void:
	for index: int in range(VARIANTS):
		var id: int = MODELS[index % MODELS.size()]
		var mesh: Mesh = load("res://assets/venues/adcc/seated_detail_%03d.res" % id)
		var placements: Array[Transform3D] = []
		placements.assign(people[index])
		var batch: MultiMeshInstance3D = IbjjfPavilion.multi(
			root, "Fans%02d" % index, mesh, placements
		)
		var shirt: ShaderMaterial = ShaderMaterial.new()
		shirt.shader = preload("res://arena/seated_audience.gdshader")
		shirt.set_shader_parameter("clothing", load(
			"res://assets/crowd/textures/%03d_%02d.dds" % [id, (index / MODELS.size() + id) % 4]
		))
		batch.material_override = shirt
