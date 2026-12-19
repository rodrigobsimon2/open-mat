class_name WarmupArea
extends RefCounted
## Dresses the warm-up area of a walkable venue (VenueWalkway) with Tripo
## props (operator, 09/12/2026: "pode gerar os modelos 3D que você não tiver
## no Tripo para adicionar ainda mais detalhismo e realismo às arenas"):
## roll-out mats on the floor, benches along the back (every other one free, its bag on the floor),
## a hydration table, stanchions around the open sides and a work light.
## Example: WarmupArea.build(venue, VenueWalkway.for_rules(rules))

const MAT_SIZE: Vector3 = Vector3(2.0, 0.04, 1.0)
const BENCH_SIZE: Vector3 = Vector3(2.0, 0.75, 0.55)
const TABLE_SIZE: Vector3 = Vector3(1.2, 1.15, 0.6)
const POST_SIZE: Vector3 = Vector3(0.36, 1.0, 0.36)
const POST_STEP_M: float = 2.4
const MARGIN_M: float = 0.35
## The bag on the floor by a free bench: where from the bench's centre, and its size.
const BAG_BESIDE: Vector3 = Vector3(0.85, 0.0, 0.05)
const BAG_SIZE: Vector3 = Vector3(0.62, 0.36, 0.4)
## The free bench has two seats side by side: he takes the one this far from its centre.
const SEAT_OFFSET_M: float = -0.27
## The free bench a little taller than VenueProps' team bench, its seat 0.45 m up: the old Mixamo
## Sitting clip sat 0.45 m high (pelvis 0.57 m). Chair Sitting Idle (16/12/2026) rests the
## pelvis at 0.52 m, on the 0.40 m seat.
const FREE_BENCH_SIZE: Vector3 = Vector3(1.06, 1.13, 0.64)
## Where he stands to sit down, from the bench's centre (+Z its front): the chair clip
## (CareerWarmupLobby.SIT_CLIP) has the pelvis 0.44 m behind where he stands, so it rests
## 0.10 m in front of the bench's centre, his back at the backrest. Standing 6 cm in front
## of the centre he sat inside the backrest (operator 13/12/2026: "atravessa a cadeira").
const SIT_START: Vector3 = Vector3(SEAT_OFFSET_M, 0.0, 0.54)
## The staff by the podium stands this far past where the athlete stops to sign up.
## (1.7 + 1.6 m from the podium's middle: outside the 2.8 m the ceremony's stage takes).
const STAFF_AWAY_M: float = 1.6


static func build(venue: Node3D, way: VenueWalkway) -> Node3D:
	var root: Node3D = Node3D.new()
	root.name = "WarmupArea"
	venue.add_child(root)
	var area: Rect2 = way.areas[VenueWalkway.WARMUP]
	var y: float = way.floor_y(area.get_center())
	var along_x: bool = area.size.x >= area.size.y
	_mats(root, area, y, along_x)
	_benches(root, bench_spots(way))
	# The generated table is long along its own Z.
	TripoVenueModel.place(root, "props/warmup-hydration", table_spot(way), TABLE_SIZE, PI * 0.5)
	_stanchions(root, area, y, way)
	_light(root, area, y)
	_stretchers(root, area, along_x, way)
	return root


static func _benches(root: Node3D, spots: Array[Transform3D]) -> void:
	## Every other bench is free to sit on, its owner's bag on the floor beside it (operator
	## 13/12/2026: "nao tem bancos disponiveis pra sentar, todos estao ocupados com bolsas,
	## coloque algumas no chao"); the others keep the bag and towel of the Tripo model.
	var bags: Array[Transform3D] = []
	for index: int in range(spots.size()):
		if index % 2 == 1:
			TripoVenueModel.place(root, "props/warmup-bench", spots[index], BENCH_SIZE)
			continue
		TripoVenueModel.place(root, "props/team-bench", spots[index], FREE_BENCH_SIZE, VenueProps.FROM_X)
		bags.append(spots[index] * Transform3D(Basis(Vector3.UP, 0.3), BAG_BESIDE))
	TripoVenueModel.batch(root, "props/gear-bag", "WarmupBags", bags, BAG_SIZE, PI * 0.5)


static func bag_mark(way: VenueWalkway) -> Vector2:
	## The athlete's bag on the floor beside the free bench (PodiumGear).
	var bag: Vector3 = free_bench(way) * BAG_BESIDE
	return Vector2(bag.x, bag.z)


static func free_bench(way: VenueWalkway) -> Transform3D:
	## The bench the athlete sits on: its floor spot, +Z toward the mats.
	## Example: WarmupArea.free_bench(way).origin
	return bench_spots(way)[0]


## Long axis, short axis and the frame turning +X onto the long axis.
static func _frame(along_x: bool) -> Basis:
	return Basis() if along_x else Basis(Vector3.UP, PI * 0.5)


static func _mat_grid(area: Rect2, along_x: bool) -> Vector2i:
	## Columns (along the area) and rows of roll-out mats that fit before the benches.
	var inner: Rect2 = area.grow(-MARGIN_M - 0.2)
	var length: float = inner.size.x if along_x else inner.size.y
	var depth: float = (inner.size.y if along_x else inner.size.x) - BENCH_SIZE.z - 0.3
	return Vector2i(maxi(1, int(length / MAT_SIZE.x)), maxi(1, int(depth / MAT_SIZE.z)))


static func mats_rect(way: VenueWalkway) -> Rect2:
	## The floor the roll-out mats cover, where the athlete stretches (CareerWarmupLobby).
	## Example: WarmupArea.mats_rect(way).has_point(Vector2(21.0, 8.4))
	var area: Rect2 = way.areas[VenueWalkway.WARMUP]
	var along_x: bool = area.size.x >= area.size.y
	var grid: Vector2i = _mat_grid(area, along_x)
	var half: Vector2 = Vector2(grid.x * MAT_SIZE.x, grid.y * MAT_SIZE.z) * 0.5
	var centre: Vector3 = _on_floor(area, along_x, 0.0, BENCH_SIZE.z * 0.5, 0.0)
	if not along_x:
		half = Vector2(half.y, half.x)
	return Rect2(Vector2(centre.x, centre.z) - half, half * 2.0)


static func _mats(root: Node3D, area: Rect2, y: float, along_x: bool) -> void:
	var grid: Vector2i = _mat_grid(area, along_x)
	var columns: int = grid.x
	var rows: int = grid.y
	var spots: Array[Transform3D] = []
	for column: int in range(columns):
		for row: int in range(rows):
			var u: float = (column - (columns - 1) * 0.5) * MAT_SIZE.x
			var v: float = (row - (rows - 1) * 0.5) * MAT_SIZE.z + BENCH_SIZE.z * 0.5
			spots.append(Transform3D(_frame(along_x), _on_floor(area, along_x, u, v, y)))
	TripoVenueModel.batch(root, "props/warmup-mat", "WarmupMats", spots, MAT_SIZE, 0.0)


static func bench_spots(way: VenueWalkway) -> Array[Transform3D]:
	## Benches along the long side away from the field of play (the side
	## whose outside is not walkable), facing the mats.
	var area: Rect2 = way.areas[VenueWalkway.WARMUP]
	var along_x: bool = area.size.x >= area.size.y
	var y: float = way.floor_y(area.get_center())
	var back: float = _back_side(area, along_x, way)
	var length: float = area.size.x if along_x else area.size.y
	var count: int = maxi(1, int((length - 2.0 * MARGIN_M - TABLE_SIZE.x) / (BENCH_SIZE.x + 0.6)))
	var v: float = back * ((area.size.y if along_x else area.size.x) * 0.5 - MARGIN_M - BENCH_SIZE.z * 0.5)
	var facing: Basis = _frame(along_x) * Basis(Vector3.UP, PI if back > 0 else 0.0)
	var spots: Array[Transform3D] = []
	for index: int in range(count):
		var u: float = -length * 0.5 + MARGIN_M + TABLE_SIZE.x + 0.6 + (index + 0.5) * (BENCH_SIZE.x + 0.6)
		spots.append(Transform3D(facing, _on_floor(area, along_x, u, v, y)))
	return spots


static func table_spot(way: VenueWalkway) -> Transform3D:
	## The hydration table in the back corner, before the benches.
	var area: Rect2 = way.areas[VenueWalkway.WARMUP]
	var along_x: bool = area.size.x >= area.size.y
	var back: float = _back_side(area, along_x, way)
	var length: float = area.size.x if along_x else area.size.y
	var depth: float = area.size.y if along_x else area.size.x
	var u: float = -length * 0.5 + MARGIN_M + TABLE_SIZE.x * 0.5
	var v: float = back * (depth * 0.5 - MARGIN_M - TABLE_SIZE.z * 0.5)
	return Transform3D(_frame(along_x), _on_floor(area, along_x, u, v, way.floor_y(area.get_center())))


static func footprints(way: VenueWalkway) -> Array[Rect2]:
	## Floor rectangles of the benches and the table, grown by a step: the
	## walker goes round them (VenueWalkway.blocked).
	var out: Array[Rect2] = []
	for spot: Transform3D in bench_spots(way):
		out.append(_footprint(spot, BENCH_SIZE))
	out.append(_footprint(table_spot(way), TABLE_SIZE))
	return out


static func _footprint(spot: Transform3D, size: Vector3) -> Rect2:
	var half: Vector3 = (spot.basis * Vector3(size.x, 0, size.z)).abs() * 0.5
	return Rect2(Vector2(spot.origin.x - half.x, spot.origin.z - half.z), Vector2(half.x, half.z) * 2.0).grow(0.25)


static func _back_side(area: Rect2, along_x: bool, way: VenueWalkway) -> float:
	var center: Vector2 = area.get_center()
	var reach: float = (area.size.y if along_x else area.size.x) * 0.5 + 0.4
	var probe: Vector2 = center + (Vector2(0, reach) if along_x else Vector2(reach, 0))
	return -1.0 if way.in_areas(probe) or way.in_areas(probe + (Vector2(0, 0.6) if along_x else Vector2(0.6, 0))) else 1.0


static func _stanchions(root: Node3D, area: Rect2, y: float, way: VenueWalkway) -> void:
	## Posts just outside the edge, leaving out the openings to the lanes.
	var spots: Array[Transform3D] = []
	var ring: Rect2 = area.grow(0.2)
	var corners: Array[Vector2] = [ring.position, Vector2(ring.end.x, ring.position.y), ring.end, Vector2(ring.position.x, ring.end.y)]
	for side: int in range(4):
		var from: Vector2 = corners[side]
		var to: Vector2 = corners[(side + 1) % 4]
		var count: int = maxi(1, int(from.distance_to(to) / POST_STEP_M))
		for index: int in range(count + 1):
			var at: Vector2 = from.lerp(to, float(index) / count)
			if index == count or _opening(way, area, at):
				continue
			spots.append(Transform3D(Basis(), Vector3(at.x, y, at.y)))
	TripoVenueModel.batch(root, "props/warmup-stanchion", "WarmupStanchions", spots, POST_SIZE, 0.0)


static func _opening(way: VenueWalkway, area: Rect2, at: Vector2) -> bool:
	var outward: Vector2 = (at - area.get_center()).normalized()
	for reach: float in [0.0, 0.6, 1.2]:
		var probe: Vector2 = at + outward * reach
		if not area.has_point(probe) and way.in_areas(probe):
			return true
	return false


static func _light(root: Node3D, area: Rect2, y: float) -> void:
	var lamp: SpotLight3D = SpotLight3D.new()
	lamp.name = "WarmupLight"
	root.add_child(lamp)
	var center: Vector2 = area.get_center()
	lamp.position = Vector3(center.x, y + 6.0, center.y)
	lamp.rotation = Vector3(-PI * 0.5, 0, 0)
	lamp.spot_range = 12.0
	lamp.spot_angle = rad_to_deg(atan2(area.size.length() * 0.5, 6.0))
	lamp.light_energy = 2.0
	lamp.light_color = Color("#fff4e2")
	# Fill: behind the Worlds stage the hall light never reaches the floor.
	var fill: OmniLight3D = OmniLight3D.new()
	fill.name = "WarmupFill"
	root.add_child(fill)
	fill.position = Vector3(center.x, y + 3.2, center.y)
	fill.omni_range = area.size.length() * 0.75
	fill.light_energy = 1.2
	fill.light_color = lamp.light_color


## Clip of each warm-up athlete (operator 13/12/2026: Mixamo Arm Stretching and Neck Stretching).
const STRETCHES: PackedStringArray = ["MX_ARM_STRETCH", "MX_NECK_STRETCH", "MX_ARM_STRETCH"]


static func stretch_spots(way: VenueWalkway) -> Array[Vector3]:
	## Where the warm-up athletes stand: spread along the mats, on the side opposite the benches.
	var area: Rect2 = way.areas[VenueWalkway.WARMUP]
	var along_x: bool = area.size.x >= area.size.y
	var back: float = _back_side(area, along_x, way)
	var length: float = area.size.x if along_x else area.size.y
	var depth: float = area.size.y if along_x else area.size.x
	var y: float = way.floor_y(area.get_center())
	var spots: Array[Vector3] = []
	for index: int in range(HumanStaff.WARMUP_ATHLETES.size()):
		var u: float = (float(index) / (HumanStaff.WARMUP_ATHLETES.size() - 1) - 0.5) * length * 0.55
		spots.append(_on_floor(area, along_x, u, -back * depth * 0.18, y))
	return spots


static func registrar_spot(way: VenueWalkway) -> Vector3:
	## The IBJJF staff with the clipboard, at the end of the area, in front of the benches.
	var area: Rect2 = way.areas[VenueWalkway.WARMUP]
	var along_x: bool = area.size.x >= area.size.y
	var back: float = _back_side(area, along_x, way)
	var length: float = area.size.x if along_x else area.size.y
	var depth: float = area.size.y if along_x else area.size.x
	return _on_floor(area, along_x, -length * 0.5 + 0.9, -back * depth * 0.1, way.floor_y(area.get_center()))


static func registrar_mark(way: VenueWalkway) -> Vector2:
	## Where the athlete stops to sign up: a step toward the middle of the area from the staff.
	var staff: Vector3 = registrar_spot(way)
	var center: Vector2 = way.areas[VenueWalkway.WARMUP].get_center()
	var toward: Vector2 = (center - Vector2(staff.x, staff.z)).normalized()
	return Vector2(staff.x, staff.z) + toward * 1.3


static func podium_registrar_mark(way: VenueWalkway) -> Vector2:
	## Where the athlete signs up by the podium: beside its mark, on the side the Push Press
	## BJJ reporter does not take (operator 13/12/2026: "eu devo ser capaz de falar com um
	## prancheta que fica ali também pra me inscrever no absoluto").
	return way.podium_mark * 2.0 - PushPressReporter.beside_podium(way)


static func podium_registrar_spot(way: VenueWalkway) -> Vector3:
	var mark: Vector2 = podium_registrar_mark(way)
	var at: Vector2 = mark + (mark - way.podium_mark).normalized() * STAFF_AWAY_M
	return Vector3(at.x, way.floor_y(mark), at.y)


static func registrar_marks(way: VenueWalkway) -> Array[Vector2]:
	## Every place where the Absolute is entered: the warm-up area and the podium.
	return [registrar_mark(way), podium_registrar_mark(way)]


static func registrar_footprints(way: VenueWalkway) -> Array[Rect2]:
	## The floor the two staff stand on (VenueWalkway.blocked).
	var out: Array[Rect2] = []
	for at: Vector3 in [registrar_spot(way), podium_registrar_spot(way)]:
		out.append(Rect2(Vector2(at.x, at.z), Vector2.ZERO).grow(VenueLife.PERSON_HALF_M))
	return out


static func add_registrar(venue: Node3D, way: VenueWalkway) -> void:
	## IBJJF only (EventVenue): two staff with a clipboard who enter podium athletes in the
	## Absolute, one in the warm-up area and one by the podium. Women (operator 13/12/2026:
	## "faça o npc da prancheta ser uma mulher").
	var staff: VenueStaff = VenueStaff.create(venue)
	staff.name = "AbsoluteRegistrar"
	var marks: Array[Vector2] = registrar_marks(way)
	var spots: Array[Vector3] = [registrar_spot(way), podium_registrar_spot(way)]
	for index: int in range(spots.size()):
		var facing: Vector2 = marks[index] - Vector2(spots[index].x, spots[index].z)
		staff.post(HumanStaff.REGISTRARS[index], spots[index], facing.normalized(), "clipboard")


static func player_spots(way: VenueWalkway) -> Dictionary:
	## Where the athlete waits between bouts (operator 13/12/2026): {"stretch": Vector3 (between
	## the athletes), "chair": Vector3 (where he stands to sit on the free bench),
	## "chair_facing": Vector2 (the bench's front)}.
	var area: Rect2 = way.areas[VenueWalkway.WARMUP]
	var along_x: bool = area.size.x >= area.size.y
	var back: float = _back_side(area, along_x, way)
	var length: float = area.size.x if along_x else area.size.y
	var depth: float = area.size.y if along_x else area.size.x
	var y: float = way.floor_y(area.get_center())
	var facing: Vector2 = Vector2(0.0, -back) if along_x else Vector2(-back, 0.0)
	return {
		"stretch": _on_floor(area, along_x, length * 0.14, -back * depth * 0.18, y),
		"chair": free_bench(way) * SIT_START,
		"chair_facing": facing,
	}


static func _stretchers(root: Node3D, area: Rect2, along_x: bool, way: VenueWalkway) -> void:
	## Three athletes loosening up on the mats, facing the benches' side of the area.
	var staff: VenueStaff = VenueStaff.create(root)
	staff.name = "WarmupAthletes"
	var back: float = _back_side(area, along_x, way)
	var facing: Vector2 = Vector2(0.0, back) if along_x else Vector2(back, 0.0)
	var spots: Array[Vector3] = stretch_spots(way)
	for index: int in range(spots.size()):
		staff.post(HumanStaff.WARMUP_ATHLETES[index], spots[index], facing, "", STRETCHES[index])


static func _on_floor(area: Rect2, along_x: bool, u: float, v: float, y: float) -> Vector3:
	## (u, v) in the area's long/short axes from its centre -> arena point.
	var center: Vector2 = area.get_center()
	return Vector3(center.x + u, y, center.y + v) if along_x else Vector3(center.x + v, y, center.y + u)
