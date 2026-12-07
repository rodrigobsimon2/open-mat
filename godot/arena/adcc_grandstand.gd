class_name AdccGrandstand
extends RefCounted
## Seated crowd meshes are snapshots of the venue's audience rigs. Grouping by
## bank keeps distant upper seats cheap and lets the camera cull the far wall.

const MODELS: Array[int] = [0, 2, 3, 4, 6, 7, 9, 11]
const VARIANTS: int = 32


static func sector(
	root: Node3D, side: float, rows: int, start_x: float, base: float, pitch: float, rise: float
) -> void:
	var sector_root: Node3D = AdccArenaVenue.section(
		root, "Seats_%d_%d" % [int(start_x), int(side)]
	)
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 1203 + int(start_x * 10 + side)
	var seats: Array[Transform3D] = []
	var backs: Array[Transform3D] = []
	var people: Array[Array] = []
	for variant: int in range(VARIANTS):
		people.append([])
	for row: int in range(rows):
		var x: float = side * (start_x + (row + 0.5) * pitch)
		var y: float = base + (row + 1) * rise
		_fill_row(Vector2(x, y), rng, seats, backs, people)
	_furniture(sector_root, seats, backs, rise == 0.0)
	_people(sector_root, people)


static func _fill_row(
	xy: Vector2,
	rng: RandomNumberGenerator,
	seats: Array[Transform3D],
	backs: Array[Transform3D],
	people: Array[Array]
) -> void:
	var inward: Basis = Basis(Vector3.UP, -signf(xy.x) * PI * 0.5)
	for column: int in range(-41, 42):
		var z: float = column * 0.78
		if absf(z - roundf(z / 11.5) * 11.5) < 1.03:
			continue
		var foot: Transform3D = Transform3D(inward, Vector3(xy.x, xy.y, z))
		seats.append(foot.translated_local(Vector3(0, 0.41, 0)))
		backs.append(foot.translated_local(Vector3(0, 0.65, -0.21)))
		if rng.randf() < 0.985:
			var yaw: float = rng.randf_range(-0.16, 0.16)
			var person: Transform3D = foot.rotated_local(Vector3.UP, yaw)
			people[rng.randi_range(0, VARIANTS - 1)].append(
				person.translated_local(Vector3(0, 0.04, 0))
			)


static func _furniture(
	root: Node3D, seats: Array[Transform3D], backs: Array[Transform3D], courtside: bool
) -> void:
	var shell: Material = IbjjfPavilion.material(
		Color("#303640") if courtside else AdccHallStructure.RED, 0.52
	)
	IbjjfPavilion.multi(
		root, "SeatPans", IbjjfPavilion.box_mesh(Vector3(0.50, 0.09, 0.44), shell), seats
	)
	IbjjfPavilion.multi(
		root, "SeatBacks", IbjjfPavilion.box_mesh(Vector3(0.5, 0.41, 0.075), shell), backs
	)
	var posts: Array[Transform3D] = []
	for seat: Transform3D in seats:
		posts.append(seat.translated_local(Vector3(0, -0.21, 0)))
	IbjjfPavilion.multi(
		root,
		"SeatSupports",
		IbjjfPavilion.box_mesh(Vector3(0.09, 0.41, 0.22), IbjjfPavilion.material(Color("#51545a"))),
		posts
	)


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
