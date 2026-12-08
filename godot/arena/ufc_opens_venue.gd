class_name UfcOpensVenue
extends RefCounted
## UFC BJJ Opens venue (operator 03/12/2026, photos "ufc-bjj-open-1..4" and the
## "UFC BJJ Opens Rulebook" V4): an arena floor with the stands dark and the
## competition areas bright. Built at run time from primitives, like the IBJJF
## hall:
## - one white mat field of six 12 m modules (3 x 2); each module has its
##   competition area drawn on it as a red octagon line ("each competition
##   area is defined by an octagon-shaped boundary marked on the mat");
## - origin at the centre of OCTAGON 2 (front row, middle), where the game
##   plays; the other five are background (UfcOpensProps, simulated bouts);
## - leaving the octagon is logical (IbjjfAreaExit, octagonal): the referee
##   restarts in the centre. The hard limit only keeps bodies and camera off
##   the neighbouring octagons.
## The octagon is 8 m across (apothem 4 m): a prototype size read off the
## photos (two athletes lying end to end across it), not a rulebook number.
## Example: UfcOpensVenue.install(arena, "UFC BJJ OPENS", true)

const MODULE_M: float = 12.0
const COLUMNS: PackedFloat32Array = [-12.0, 0.0, 12.0]
const ROWS: PackedFloat32Array = [0.0, -12.0]
const OCTAGON_APOTHEM_M: float = 4.0
const LINE_WIDTH_M: float = 0.10
## Bodies cannot go past this (the next octagon's line is 4 m further).
const HARD_LIMIT_M: float = 5.2
const CAMERA_ROOM_M: float = 1.5
const MAT_THICKNESS_M: float = 0.05
const FLOOR_MIN: Vector2 = Vector2(-32.0, -28.0)
const FLOOR_MAX: Vector2 = Vector2(32.0, 16.0)
const MAT_WHITE: Color = Color("#d6d8dc")
const LINE_RED: Color = Color("#c8102e")
const FLOOR_GREY: Color = Color("#2a2d33")


static func install(parent: Node3D, event_title: String, headless: bool) -> Node3D:
	var venue: Node3D = build(event_title)
	parent.add_child(venue)
	if not headless:
		IbjjfBackgroundBouts.create(venue, neighbour_centers(), true)
	OctagonBoundary.apothem_m = HARD_LIMIT_M + CageContact.FACE_THICKNESS_M
	OctagonBoundary.diagonal_scale = 1.0
	OctagonBoundary.camera_room_m = CAMERA_ROOM_M
	OctagonBoundary.camera_over_ramps = false
	IbjjfAreaExit.use_area(OCTAGON_APOTHEM_M, true)
	return venue


static func build(event_title: String) -> Node3D:
	var root: Node3D = Node3D.new()
	root.name = "UfcOpensVenue"
	_build_floor(root)
	_build_mats(root)
	_build_lines(root)
	_build_numbers(root)
	UfcOpensProps.build(root, event_title)
	TripoVenueModel.place(root, "podiums/ufc-bjj-open", Transform3D(Basis(Vector3.UP, PI), Vector3(24, -MAT_THICKNESS_M, 5)), Vector3(3.6, 0.64, 1.0), -PI / 2.0)
	UfcOpensStands.build(root)
	UfcOpensLighting.build(root)
	return root


static func centers() -> Array[Vector2]:
	## Octagon centres, OCTAGON 1 first: front row left to right, then the back.
	var out: Array[Vector2] = []
	for row: float in ROWS:
		for column: float in COLUMNS:
			out.append(Vector2(column, row))
	return out


static func neighbour_centers() -> Array[Vector2]:
	## Octagons beside and behind the one in play (simulated bouts).
	return [Vector2(-12.0, 0.0), Vector2(12.0, 0.0), Vector2(0.0, -12.0)]


static func number_of(center: Vector2) -> int:
	## number_of(Vector2.ZERO) -> 2
	return centers().find(center) + 1


static func mat_field() -> Rect2:
	## The white mat on the floor plane (x, z).
	var half: float = MODULE_M * 0.5
	return Rect2(
		Vector2(COLUMNS[0] - half, ROWS[1] - half),
		Vector2(MODULE_M * COLUMNS.size(), MODULE_M * ROWS.size())
	)


static func _build_floor(root: Node3D) -> void:
	## Dark sealed concrete of the arena floor, under and around the mats.
	var concrete: StandardMaterial3D = IbjjfPavilion.material(FLOOR_GREY, 0.45)
	concrete.metallic_specular = 0.55
	var size: Vector2 = FLOOR_MAX - FLOOR_MIN
	var center: Vector2 = (FLOOR_MAX + FLOOR_MIN) * 0.5
	IbjjfPavilion.plane(
		root, "ArenaFloor", Vector3(center.x, -MAT_THICKNESS_M, center.y), size, concrete
	)


static func _build_mats(root: Node3D) -> void:
	## One plane per module, so each is lit by its own pool of light (the
	## Mobile renderer caps the spots per mesh), and a dark skirt around all.
	var vinyl: StandardMaterial3D = IbjjfTatamiSurface.material().duplicate() as StandardMaterial3D
	vinyl.albedo_color = MAT_WHITE
	var tiles: float = MODULE_M / IbjjfTatamiSurface.TEXTURE_SPAN_M
	vinyl.uv1_scale = Vector3(tiles, tiles, 1.0)
	for center: Vector2 in centers():
		IbjjfPavilion.plane(
			root,
			"Mat%d" % number_of(center),
			Vector3(center.x, 0.0, center.y),
			Vector2(MODULE_M, MODULE_M),
			vinyl
		)
	var field: Rect2 = mat_field()
	var middle: Vector2 = field.get_center()
	IbjjfPavilion.box(
		root,
		"MatSkirt",
		Vector3(middle.x, -MAT_THICKNESS_M * 0.5 - 0.002, middle.y),
		Vector3(field.size.x + 0.04, MAT_THICKNESS_M, field.size.y + 0.04),
		IbjjfPavilion.material(Color("#9a9ca1"), 0.9)
	)


static func line_segments(center: Vector2) -> Array[Transform3D]:
	## The eight sides of one octagon line, as placements of a 1 m long strip
	## (scaled to the side length). line_segments(Vector2.ZERO).size() -> 8
	var side: float = 2.0 * OCTAGON_APOTHEM_M * tan(PI / 8.0) + LINE_WIDTH_M * tan(PI / 8.0)
	var out: Array[Transform3D] = []
	for index: int in range(8):
		var turn: Basis = Basis(Vector3.UP, index * PI / 4.0)
		var at: Vector3 = turn * Vector3(0.0, 0.0, OCTAGON_APOTHEM_M - LINE_WIDTH_M * 0.5)
		out.append(
			Transform3D(turn.scaled_local(Vector3(side, 1.0, 1.0)), at + Vector3(center.x, 0.004, center.y))
		)
	return out


static func _build_lines(root: Node3D) -> void:
	## Red boundary of the six octagons in one draw call; unshaded like tape
	## under the key light, so it never burns out to pink.
	var tape: StandardMaterial3D = IbjjfPavilion.material(LINE_RED, 0.7)
	var strip: PlaneMesh = PlaneMesh.new()
	strip.size = Vector2(1.0, LINE_WIDTH_M)
	strip.material = tape
	var placements: Array[Transform3D] = []
	for center: Vector2 in centers():
		placements.append_array(line_segments(center))
	IbjjfPavilion.multi(root, "OctagonLines", strip, placements)


static func _build_numbers(root: Node3D) -> void:
	## "OCTAGON n" printed on the mat outside each boundary, read from the front.
	for center: Vector2 in centers():
		var label: Label3D = AdccHallProps.venue_label(
			root,
			"OCTAGON %d" % number_of(center),
			Vector3(center.x, 0.006, center.y + OCTAGON_APOTHEM_M + 1.0),
			0.34,
			Color("#1b1d22")
		)
		label.name = "OctagonNumber%d" % number_of(center)
		label.rotation.x = -PI * 0.5
