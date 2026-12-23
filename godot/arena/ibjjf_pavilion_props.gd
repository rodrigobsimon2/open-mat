class_name IbjjfPavilionProps
extends RefCounted
## Zones of the IBJJF hall plan (IbjjfPavilion), relative to the mat block:
## - scoring tables: 4 black tables with 2 chairs, a laptop and a TV on a
##   tripod, left of MAT 01 / MAT 06, in front of the pipe-and-drape;
## - pipe-and-drape: 2.2 m black curtain behind the tables;
## - warm-up zone (bullpen): black U partitions behind MAT 02 / MAT 03;
## - vendor tents: 4 black 3 x 3 m pop-ups behind MAT 04 / MAT 05 carrying
##   sponsor logos (assets/career/sponsors, the career mode's Tier 2 brands);
## - open yellow barricades (1.1 m: rails, posts, bars) along the front and the right side, the
##   spectator walkway outside them and grey metal barricades on its edge;
## - the technical and media area right behind the front barricade (IbjjfTechnicalArea)
##   and, beyond its steel barrier, a 2-row bleacher in the front walkway: its seats are named "Assento*" so
##   Crowd seats the original audience there (AGENTS.md). The plan shows
##   a standing crowd; seated fans reuse the existing crowd states. A second
##   bleacher stands in the right walkway; one official sits at each table.
## Banners, boards, the LED wall and the podium are IbjjfHallSignage.
## Repeated pieces are MultiMeshes (few draw calls); nothing casts shadows
## (ShadowBudget in IbjjfArenaVenue).
## Example: IbjjfPavilionProps.build(hall_root)

const TABLE_X: float = -26.8
## The third of five left the row for the exit door in the wall behind it (operator 14/12/2026:
## "pode remover uma mesa de arbitragem").
const TABLE_ZS: PackedFloat32Array = [-12.5, -9.0, -2.0, 1.5]
## Half the opening of the black curtain at that door (VenueLife.EXITS).
const DOOR_GAP_Z: float = -5.5
const DOOR_GAP_HALF_M: float = 2.5
const DRAPE_X: float = -28.6
const DRAPE_HEIGHT_M: float = 2.2
const BARRICADE_HEIGHT_M: float = 1.1
const BARRICADE_SEGMENT_M: float = 2.0
const FRONT_BARRICADE_Z: float = 5.8
## Awards entrance: the front barricade opens in front of the podium so the
## ceremony camera sees it from the mat block (09/12/2026).
const AWARDS_GAP_HALF_M: float = 4.0
## Warm-up entrance: athletes walk from the warm-up area to the mats through
## this opening (VenueWalkway, 09/12/2026).
const WARMUP_GAP_X: float = 18.0
const WARMUP_GAP_HALF_M: float = 1.5
const SIDE_BARRICADE_X: float = 25.8
const METAL_BARRICADE_Z: float = 10.3
const METAL_BARRICADE_X: float = 29.8
const METAL_BARRIER_M: float = 2.0
const EXIT_GAP_HALF_M: float = 1.6
const BLEACHER_SEATS: int = 16
## First row of fans: the bleacher stands behind the technical area
## (IbjjfTechnicalArea, 11/12/2026).
const BLEACHER_FRONT_Z: float = 8.4
const FRONT_DEPTH_M: float = 1.7
const FRONT_HEIGHT_M: float = 0.75
const SIDE_DEPTH_M: float = 3.0
const SIDE_HEIGHT_M: float = 1.45
const YELLOW_BARRICADES: String = "GradesAmarelas"
const SEAT_SPACING_M: float = 1.5
const SIDE_SEATS: int = 10
const SIDE_BLEACHER_X: float = 26.6
const SIDE_BLEACHER_Z: float = -5.0
const TENT_XS: PackedFloat32Array = [6.1, 12.0, 18.0, 24.0]
const TENT_Z: float = -25.0
const SHOP_INDEX: int = 0
const TENT_LOGOS: PackedStringArray = ["albino_and_preto", "braus", "kingz", "tatami"]
const SPONSOR_DIR: String = "res://assets/career/sponsors/"
const BLACK: Color = Color("#141518")


static func build(root: Node3D) -> void:
	_build_tables(root)
	_build_drapes(root)
	_build_warm_up(root)
	_build_tents(root)
	_build_barricades(root)
	_build_bleacher(root)


static func _build_tables(root: Node3D) -> void:
	var grey: StandardMaterial3D = IbjjfPavilion.material(Color("#4a4e55"), 0.5)
	var screen: StandardMaterial3D = IbjjfPavilion.material(Color("#1b2a44"), 0.2)
	screen.emission_enabled = true
	screen.emission = Color("#2f5fb0")
	screen.emission_energy_multiplier = 0.8
	var chairs: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	for z: float in TABLE_ZS:
		TripoVenueModel.place(root, "props/ibjjf-mat-side-desk", Transform3D(Basis(), Vector3(TABLE_X, floor_y, z)), Vector3(0.75, 1.12, 1.8))
		for offset: float in [-0.45, 0.45]:
			chairs.append(Transform3D(Basis(), Vector3(TABLE_X - 0.75, floor_y, z + offset)))
	_build_chairs(root, chairs, grey)
	_build_tv(root, screen)


static func _build_chairs(root: Node3D, spots: Array[Transform3D], surface: Material) -> void:
	## Tripo folding chairs. The first chair of each table seats an official
	## (AssentoFixo: Crowd fills it, facing the mats); the second stays free.
	for index: int in range(0, spots.size(), 2):
		var spot: Transform3D = spots[index]
		var seat: MeshInstance3D = IbjjfPavilion.box(root, "AssentoFixoMesa%d" % (index / 2), spot.origin + Vector3(0.0, FoldingChairs.SEAT_Y, 0.0), FoldingChairs.SEAT_SIZE, surface)
		seat.set_meta("face", Vector2(spot.origin.x + 6.0, spot.origin.z))
	FoldingChairs.build(root, "CadeirasMesa", spots, Vector2.RIGHT)


static func _build_tv(root: Node3D, screen: Material) -> void:
	## Tripo display on a wheeled stand (inputs/arena_models/tv-stand.fbx)
	## turned to the mats; the lit picture stays a plane over its glass.
	var at: Vector3 = Vector3(TABLE_X + 0.3, -IbjjfPavilion.MAT_THICKNESS_M, 4.0)
	var stand: Node3D = VenueProps.put(root, "tv-stand", at, PI * 0.5 + 0.35)
	stand.name = "TvPlacar"
	IbjjfPavilion.box(stand, "Tela", Vector3(0, 1.27, 0.115), Vector3(1.4, 0.76, 0.01), screen)


static func _build_drapes(root: Node3D) -> void:
	## Tripo pipe and drape (inputs/arena_models/pipe-drape.fbx) behind the tables.
	var y: float = -IbjjfPavilion.MAT_THICKNESS_M
	VenueProps.drape(root, "CortinaMesasFundo", Vector3(DRAPE_X, y, -16.0), Vector3(DRAPE_X, y, DOOR_GAP_Z - DOOR_GAP_HALF_M), DRAPE_HEIGHT_M)
	VenueProps.drape(root, "CortinaMesas", Vector3(DRAPE_X, y, DOOR_GAP_Z + DOOR_GAP_HALF_M), Vector3(DRAPE_X, y, 5.0), DRAPE_HEIGHT_M)
	VenueProps.drape(root, "CortinaFrente", Vector3(-28.6, y, 6.2), Vector3(-25.4, y, 6.2), DRAPE_HEIGHT_M)


static func _build_warm_up(root: Node3D) -> void:
	## U-shaped bullpen behind MAT 02 / MAT 03, opening toward the mats.
	var y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var runs: Array[PackedVector2Array] = [
		[Vector2(-14.5, -20.5), Vector2(4.5, -20.5)],
		[Vector2(-14.5, -20.5), Vector2(-14.5, -16.3)],
		[Vector2(4.5, -20.5), Vector2(4.5, -16.3)],
		[Vector2(-14.5, -16.3), Vector2(-7.5, -16.3)],
		[Vector2(-2.5, -16.3), Vector2(4.5, -16.3)],
	]
	for index: int in runs.size():
		var run: PackedVector2Array = runs[index]
		VenueProps.drape(root, "Aquecimento%d" % index, Vector3(run[0].x, y, run[0].y), Vector3(run[1].x, y, run[1].y), DRAPE_HEIGHT_M)


static func _build_tents(root: Node3D) -> void:
	## Vendor row: Tripo pop-up canopies with a sales table and a seller each
	## (operator 10/12/2026: "tem de haver pessoas nessas tendas vendendo").
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var spots: Array[Transform3D] = []
	for index: int in range(TENT_XS.size()):
		var center: Vector3 = Vector3(TENT_XS[index], floor_y, TENT_Z)
		spots.append(Transform3D(Basis(), center))
		if index == SHOP_INDEX:
			IbjjfPavilion.box(root, "Loja", center + Vector3(0, 2.2, 1.54), Vector3(3.0, 0.54, 0.04), IbjjfPavilion.material(Color("#101620"), 0.95))
			IbjjfHallSignage._text(root, "LojaTitulo", LocalText.label("STORE"), 0.32, IbjjfPavilion.YELLOW, center + Vector3(0, 2.2, 1.58), 2.8)
		else:
			_tent_logo(root, center + Vector3(0, 2.2, 1.54), TENT_LOGOS[index])
	TripoVenueModel.batch(root, "props/popup-tent", "TendaTetos", spots, UfcOpensProps.TENT_SIZE, 0.0)
	VendorStalls.build(root, spots)


static func _tent_logo(root: Node3D, at: Vector3, logo: String) -> void:
	var path: String = SPONSOR_DIR + logo + ".png"
	if not ResourceLoader.exists(path):
		return
	var texture: Texture2D = load(path) as Texture2D
	var surface: StandardMaterial3D = StandardMaterial3D.new()
	surface.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	surface.albedo_texture = texture
	surface.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	## Dark brand marks would vanish on the black valance: white plate behind.
	var plate: StandardMaterial3D = IbjjfPavilion.material(Color("#eef1f5"), 0.9)
	IbjjfPavilion.box(root, "TendaPlaca" + logo, at, Vector3(1.6, 0.28, 0.01), plate)
	var quad: QuadMesh = QuadMesh.new()
	var aspect: float = float(texture.get_width()) / maxf(float(texture.get_height()), 1.0)
	quad.size = Vector2(minf(1.5, 0.24 * aspect), minf(0.24, 1.5 / aspect))
	quad.material = surface
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.name = "TendaLogo" + logo
	instance.mesh = quad
	instance.position = at + Vector3(0, 0, 0.01)
	root.add_child(instance)


static func _build_barricades(root: Node3D) -> void:
	## Open yellow barricades (operator 29/11/2026: "as grades em amarelo tem que
	## ser vazadas"): the Tripo steel frame with vertical bars, feet on the floor.
	var segments: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var x: float = IbjjfPavilion.BLOCK_MIN.x + 1.0
	while x < IbjjfPavilion.BLOCK_MAX.x:
		var awards: bool = absf(x - IbjjfHallSignage.PODIUM_SPOT.x) <= AWARDS_GAP_HALF_M
		if not awards and absf(x - WARMUP_GAP_X) > WARMUP_GAP_HALF_M:
			segments.append(Transform3D(Basis(), Vector3(x, floor_y, FRONT_BARRICADE_Z)))
		x += BARRICADE_SEGMENT_M
	var z: float = IbjjfPavilion.BLOCK_MIN.y + 1.0
	var turn: Basis = Basis(Vector3.UP, PI * 0.5)
	while z < FRONT_BARRICADE_Z:
		segments.append(Transform3D(turn, Vector3(SIDE_BARRICADE_X, floor_y, z)))
		z += BARRICADE_SEGMENT_M
	var fit: Vector3 = Vector3(BARRICADE_SEGMENT_M - 0.1, BARRICADE_HEIGHT_M, 0.55)
	VenueProps.scatter(
		root, "yellow-barricade", YELLOW_BARRICADES, segments, fit / VenueProps.size("yellow-barricade")
	)
	_build_metal_barricades(root)


static func metal_barricade_spots() -> Array[Transform3D]:
	## Crowd barriers end to end along the outer edge of the public walkway.
	var spots: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var x: float = IbjjfPavilion.BLOCK_MIN.x + METAL_BARRIER_M * 0.5
	while x < METAL_BARRICADE_X:
		spots.append(Transform3D(Basis(), Vector3(x, floor_y, METAL_BARRICADE_Z)))
		x += METAL_BARRIER_M
	var z: float = IbjjfPavilion.BLOCK_MIN.y + METAL_BARRIER_M * 0.5
	while z < METAL_BARRICADE_Z:
		# The way to the exit door stays open (operator 13/12/2026: "bloqueadas com grade preta").
		if absf(z - IbjjfHallSignage.EXIT_Z) > EXIT_GAP_HALF_M:
			spots.append(Transform3D(Basis(Vector3.UP, PI * 0.5), Vector3(METAL_BARRICADE_X, floor_y, z)))
		z += METAL_BARRIER_M
	return spots


static func _build_metal_barricades(root: Node3D) -> void:
	## Tripo steel barriers (inputs/arena_models/crowd-barrier.fbx).
	TripoVenueModel.batch(root, "props/crowd-barrier", "GradesMetal", metal_barricade_spots(), Vector3(METAL_BARRIER_M, BARRICADE_HEIGHT_M, 0.6), PI * 0.5)


static func _build_bleacher(root: Node3D) -> void:
	## Tripo aluminium bleachers (inputs/arena_models/bleacher.fbx, 13/12/2026).
	## Front walkway: every other plank is a footrest, so two rows of fans face
	## the mats. Right walkway: fans on all four planks.
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var front: Transform3D = VenueProps.spot(Vector3(0, floor_y, BLEACHER_FRONT_Z + 0.21), PI)
	var width: float = SEAT_SPACING_M * BLEACHER_SEATS
	VenueProps.bleacher(root, "Arquibancada", front, width, FRONT_DEPTH_M, FRONT_HEIGHT_M)
	_seats(root, "Assento%d_%d", front, [1, 3], BLEACHER_SEATS, Vector2(FRONT_DEPTH_M, FRONT_HEIGHT_M))
	var side: Transform3D = VenueProps.spot(Vector3(SIDE_BLEACHER_X + 1.15, floor_y, SIDE_BLEACHER_Z), -PI * 0.5)
	var length: float = SEAT_SPACING_M * SIDE_SEATS
	VenueProps.bleacher(root, "ArquibancadaLado", side, length, SIDE_DEPTH_M, SIDE_HEIGHT_M)
	_seats(root, "AssentoLado%d_%d", side, [0, 1, 2, 3], SIDE_SEATS, Vector2(SIDE_DEPTH_M, SIDE_HEIGHT_M))


static func _seats(
	root: Node3D, label: String, bleacher: Transform3D, planks: Array, count: int, profile: Vector2
) -> void:
	## Cushions where Crowd seats the fans ("Assento*"), one row per seat plank.
	var cushion: StandardMaterial3D = IbjjfPavilion.material(Color("#2e3440"), 0.7)
	for row: int in planks.size():
		var plank: Vector2 = VenueProps.bleacher_plank(planks[row], profile.x, profile.y)
		for seat: int in count:
			var along: float = (seat - (count - 1) * 0.5) * SEAT_SPACING_M + (0.35 if row % 2 else 0.0)
			var pad: MeshInstance3D = IbjjfPavilion.box(root, label % [row, seat], Vector3.ZERO, Vector3(0.5, 0.09, 0.3), cushion)
			pad.transform = bleacher.translated_local(Vector3(along, plank.y + 0.045, plank.x))
