class_name AdccWorldsBowl
extends RefCounted
## Two banked rings. Radial aisles divide the stands; the north end opens onto the stage.

const SECTORS: int = 32
const INNER: Vector2 = Vector2(27, 42)


static func build(root: Node3D) -> void:
	var concrete: Material = IbjjfPavilion.material(Color("#30272c"))
	var chair: Material = IbjjfPavilion.material(Color("#271920"))
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 303
	for bank: int in range(4):
		var terraces: Array[Transform3D] = []
		var chairs: Array[Transform3D] = []
		var people: Array[Array] = []
		for variant: int in range(AdccGrandstand.VARIANTS):
			people.append([])
		for sector: int in range(bank * 8, bank * 8 + 8):
			if sector < 2 or sector >= 30:
				continue
			_sector(sector, terraces, chairs, people, rng)
		var group: Node3D = AdccArenaVenue.section(root, "BowlBank%d" % bank)
		IbjjfPavilion.multi(
			group, "TerraceTreads", IbjjfPavilion.box_mesh(Vector3.ONE, concrete), terraces
		)
		IbjjfPavilion.multi(
			group, "StadiumSeats", IbjjfPavilion.box_mesh(Vector3(0.49, 0.1, 0.46), chair), chairs
		)
		preload("res://arena/ringside_details.gd").seat_mounts(group, chairs)
		AdccGrandstand._people(group, people)


static func _sector(
	index: int,
	terraces: Array[Transform3D],
	chairs: Array[Transform3D],
	people: Array[Array],
	rng: RandomNumberGenerator
) -> void:
	var angle: float = TAU * index / SECTORS
	var left: Vector2 = Vector2(sin(angle), -cos(angle))
	var right: Vector2 = left.rotated(TAU / SECTORS)
	for row: int in range(28):
		var gap: float = 1.6 if row >= 14 else 0.0
		var radius: Vector2 = INNER + Vector2.ONE * (row * 0.83 + gap)
		var first: Vector2 = left * radius
		var last: Vector2 = right * radius
		var height: float = 0.36 + mini(row, 14) * 0.37 + maxi(0, row - 14) * 0.56
		var forward: Vector2 = (last - first).orthogonal().normalized()
		var basis: Basis = Basis(Vector3.UP, atan2(forward.x, forward.y))
		var mid: Vector2 = first.lerp(last, 0.5)
		terraces.append(
			Transform3D(
				basis.scaled_local(
					Vector3(first.distance_to(last) + 0.04, height, 0.88 + gap * int(row == 14))
				),
				Vector3(mid.x, height * 0.5 - 0.5, mid.y)
			)
		)
		_row(first, last, height - 0.5, chairs, people, rng)


static func _row(
	first: Vector2,
	last: Vector2,
	y: float,
	chairs: Array[Transform3D],
	people: Array[Array],
	rng: RandomNumberGenerator
) -> void:
	var capacity: int = floori((first.distance_to(last) - 1.2) / 0.69)
	for seat: int in range(capacity):
		var along: float = (0.6 + (seat + 0.5) * 0.69) / first.distance_to(last)
		var at: Vector2 = first.lerp(last, along)
		var basis: Basis = Basis(Vector3.UP, atan2(-at.x, -at.y))
		var foot: Transform3D = Transform3D(basis, Vector3(at.x, y, at.y))
		chairs.append(foot.translated_local(Vector3(0, 0.41, 0)))
		if rng.randf() < 0.985:
			var variant: int = rng.randi_range(0, AdccGrandstand.VARIANTS - 1)
			people[variant].append(
				foot.rotated_local(Vector3.UP, rng.randf_range(-0.16, 0.16)).translated_local(
					Vector3.UP * 0.04
				)
			)
