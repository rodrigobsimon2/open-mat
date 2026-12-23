class_name IbjjfTechnicalArea
extends RefCounted
## The technical and media area of the IBJJF hall (operator, 11/12/2026: coaches and
## everyone who is not crowd leave the mats for "uma parte separada para black
## belts certificados pela IBJJF", behind the yellow barricade: "um corredor que
## foi feito pra eles, a área técnica e mídia, gente que tira foto"). It is a
## corridor along the front barricade of the mats, closed by a steel barrier
## on the public side and at both ends, with a dark carpet:
## - six chairs ("AssentoFixoTecnico*") in front of the main mat, where
##   CornerCoaches seats the six black-belt coaches facing the mat;
## - black belts standing at the barricade by the mats beside it, and the press:
##   photographers with a Tripo DSLR on a strap, and a camera operator behind a
##   tripod;
## - boards on the steel barrier that say what the area is.
## Inference from the IBJJF rule book's technical area; the hall plan has no such
## corridor. The public bleacher stands back to make room (IbjjfPavilionProps).
## Example: IbjjfTechnicalArea.build(hall_root)

const X_MIN: float = -14.6
const X_MAX: float = 13.3
## Inner edge (yellow barricade) and outer line (steel barrier) of the corridor.
const Z_NEAR: float = 5.95
const Z_FAR: float = 7.6
const BARRIER_Z: float = 7.7
const CARPET_COLOR: Color = Color("#272b33")
const TAPE_COLOR: Color = Color("#facc15")
const SEAT_Z: float = 6.85
const SEAT_XS: PackedFloat32Array = [-2.75, -1.65, -0.55, 0.55, 1.65, 2.75]
## [person, x, z, prop]: all face the mats (-Z). Black belts first, then the press.
const POSTS: Array = [
	["coach_7", -10.6, 6.55, ""],
	["coach_8", -9.4, 6.65, ""],
	["coach_9", 9.3, 6.55, ""],
	["coach_10", 10.5, 6.65, ""],
	["press_1", -5.2, 6.5, "dslr"],
	["press_2", 5.4, 6.5, "dslr"],
	["press_3", -7.4, 6.6, "dslr"],
]
## The tripod stands wholly behind the barricade's feet (to z 6.1), the operator behind it.
const OPERATOR: Vector3 = Vector3(7.9, 0.0, 7.15)
const CAMERA_AT_Z: float = 6.6
## The second broadcast camera, which stood on the mat (operator 13/12/2026: "as cameras no
## tatame tem que ficar na area tecnica, aquelas grande com tripe").
const SECOND_CAMERA_X: float = -8.4
const OPERATOR_PERSON: String = "press_4"
const CAMERA_SIZE: Vector3 = Vector3(0.82, 1.65, 0.86)
const BARRIER_SIZE: Vector3 = Vector3(2.0, 1.1, 0.6)
const TITLE: String = "TECHNICAL AREA"
const SUBTITLE: String = "IBJJF CERTIFIED BLACK BELT COACHES · MEDIA"


static func build(root: Node3D) -> void:
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var holder: Node3D = Node3D.new()
	holder.name = "AreaTecnica"
	root.add_child(holder)
	_build_carpet(holder, floor_y)
	_build_barrier(holder, floor_y)
	_build_boards(holder, floor_y)
	_build_seats(holder, floor_y)
	_build_people(holder, floor_y)
	_build_rear(root, floor_y)


static func _build_rear(root: Node3D, floor_y: float) -> void:
	# Mirror only the section between the vendor gate and the side aisle.
	var rear := Node3D.new()
	rear.name = "AreaTecnicaFundo"
	rear.position = Vector3(16.0, 0, -10.5)
	rear.rotation.y = PI
	root.add_child(rear)
	_build_carpet(rear, floor_y, -8.0, 8.0)
	_build_barrier(rear, floor_y, -8.0, 8.0)
	_build_boards(rear, floor_y, [-4.0, 4.0])
	var staff := VenueStaff.create(rear)
	for index in 4:
		var press := index % 2 == 1
		staff.post(["coach_9", "press_2", "coach_7", "press_1"][index], Vector3(-6.0 + index * 4.0, floor_y, 6.65), Vector2(0, -1), "dslr" if press else "")


static func seat_spots() -> Array[Vector3]:
	## Where the six chairs stand (feet on the floor), in the hall's frame.
	var spots: Array[Vector3] = []
	for x: float in SEAT_XS:
		spots.append(Vector3(x, -IbjjfPavilion.MAT_THICKNESS_M, SEAT_Z))
	return spots


static func area() -> Rect2:
	## The corridor on the floor plan (x, z).
	return Rect2(Vector2(X_MIN, Z_NEAR), Vector2(X_MAX - X_MIN, Z_FAR - Z_NEAR))


static func _build_carpet(holder: Node3D, floor_y: float, left: float = X_MIN, right: float = X_MAX) -> void:
	var size := Vector2(right - left, Z_FAR - Z_NEAR)
	var centre := Vector2((left + right) * 0.5, (Z_NEAR + Z_FAR) * 0.5)
	var carpet: StandardMaterial3D = IbjjfPavilion.material(CARPET_COLOR, 0.95)
	IbjjfPavilion.box(holder, "Carpete", Vector3(centre.x, floor_y + 0.006, centre.y), Vector3(size.x, 0.012, size.y), carpet)
	var tape: StandardMaterial3D = IbjjfPavilion.material(TAPE_COLOR, 0.7)
	for z: float in [Z_NEAR + 0.04, Z_FAR - 0.04]:
		IbjjfPavilion.box(holder, "Fita", Vector3(centre.x, floor_y + 0.014, z), Vector3(size.x, 0.004, 0.08), tape)


static func _build_barrier(holder: Node3D, floor_y: float, left: float = X_MIN, right: float = X_MAX) -> void:
	## Steel barrier on the public side, closed by one piece across each end.
	var spots: Array[Transform3D] = []
	var x: float = left + BARRIER_SIZE.x * 0.5
	while x < right:
		spots.append(Transform3D(Basis(), Vector3(x, floor_y, BARRIER_Z)))
		x += BARRIER_SIZE.x
	var middle: float = (Z_NEAR + BARRIER_Z) * 0.5 + 0.05
	for end: float in [left, right]:
		spots.append(Transform3D(Basis(Vector3.UP, PI * 0.5), Vector3(end, floor_y, middle)))
	TripoVenueModel.batch(holder, "props/crowd-barrier", "GradesTecnica", spots, BARRIER_SIZE, PI * 0.5)


static func _build_boards(holder: Node3D, floor_y: float, positions: Array = [-7.0, 6.0]) -> void:
	## Two black boards over the barrier, readable from the stands and from the mats.
	var black: StandardMaterial3D = IbjjfPavilion.material(Color("#0d0e11"), 0.6)
	for x: float in positions:
		var board: Node3D = Node3D.new()
		board.name = "Placa"
		board.position = Vector3(x, floor_y + BARRIER_SIZE.y + 0.42, BARRIER_Z)
		holder.add_child(board)
		IbjjfPavilion.box(board, "Fundo", Vector3.ZERO, Vector3(3.6, 0.7, 0.04), black)
		for face: float in [1.0, -1.0]:
			var turn: Node3D = Node3D.new()
			turn.rotation.y = 0.0 if face > 0.0 else PI
			board.add_child(turn)
			IbjjfHallSignage._text(turn, "Titulo", TITLE, 0.2, IbjjfPavilion.YELLOW, Vector3(0.0, 0.12, 0.03), 3.4)
			IbjjfHallSignage._text(turn, "Subtitulo", SUBTITLE, 0.085, Color("#eef1f5"), Vector3(0.0, -0.17, 0.03), 3.4)


static func _build_seats(holder: Node3D, floor_y: float) -> void:
	## Chairs facing the mat; the seat node is where CornerCoaches sits a coach.
	var seat_surface: StandardMaterial3D = IbjjfPavilion.material(Color("#2c3038"), 0.7)
	var chairs: Array[Transform3D] = []
	var spots: Array[Vector3] = seat_spots()
	for index: int in range(spots.size()):
		var spot: Vector3 = spots[index]
		var seat: MeshInstance3D = IbjjfPavilion.box(
			holder, "AssentoFixoTecnico_%d" % index, spot + Vector3(0.0, FoldingChairs.SEAT_Y, 0.0), FoldingChairs.SEAT_SIZE, seat_surface
		)
		seat.set_meta("face", Vector2(spot.x, 0.0))
		chairs.append(Transform3D(Basis(Vector3.UP, PI), spot))
	FoldingChairs.build(holder, "CadeirasTecnicas", chairs, Vector2(0, 1))
	var bags: Array[Transform3D] = []
	for x: float in [-3.7, 3.7]:
		bags.append(Transform3D(Basis(Vector3.UP, PI * 0.9), Vector3(x, floor_y, SEAT_Z + 0.4)))
	TripoVenueModel.batch(holder, "props/gear-bag", "BolsasTecnicas", bags, Vector3(0.7, 0.34, 0.34), 0.0)


static func _build_people(holder: Node3D, floor_y: float) -> void:
	var staff: VenueStaff = VenueStaff.create(holder)
	staff.name = "PessoalTecnico"
	for row: Array in POSTS:
		staff.post(str(row[0]), Vector3(float(row[1]), floor_y, float(row[2])), Vector2(0.0, -1.0), str(row[3]))
	staff.post(OPERATOR_PERSON, Vector3(OPERATOR.x, floor_y, OPERATOR.z), Vector2(0.0, -1.0))
	var facing: Basis = Basis(Vector3.UP, PI)
	for x: float in [OPERATOR.x, SECOND_CAMERA_X]:
		TripoVenueModel.place(holder, "props/broadcast-tripod-camera", Transform3D(facing, Vector3(x, floor_y, CAMERA_AT_Z)), CAMERA_SIZE, -PI / 2.0)
