class_name IbjjfPavilionProps
extends RefCounted
## Zones of the IBJJF hall plan (IbjjfPavilion), relative to the mat block:
## - scoring tables: 5 black tables with 2 chairs, a laptop and a TV on a
##   tripod, left of MAT 01 / MAT 06, in front of the pipe-and-drape;
## - pipe-and-drape: 2.2 m black curtain behind the tables;
## - warm-up zone (bullpen): black U partitions behind MAT 02 / MAT 03;
## - vendor tents: 4 black 3 x 3 m pop-ups behind MAT 04 / MAT 05 carrying
##   sponsor logos (assets/career/sponsors, the career mode's Tier 2 brands);
## - open yellow barricades (1.1 m: rails, posts, bars) along the front and the right side, the
##   spectator walkway outside them and grey metal barricades on its edge;
## - a 3-row bleacher in the front walkway: its seats are named "Assento*" so
##   Crowd seats the original audience there (AGENTS.md). The plan shows
##   a standing crowd; seated fans reuse the existing crowd states. A second
##   bleacher stands in the right walkway; one official sits at each table.
## Banners, boards, the LED wall and the podium are IbjjfHallSignage.
## Repeated pieces are MultiMeshes (few draw calls); nothing casts shadows
## (ShadowBudget in IbjjfArenaVenue).
## Example: IbjjfPavilionProps.build(hall_root)

const TABLE_X: float = -26.8
const TABLE_ZS: PackedFloat32Array = [-12.5, -9.0, -5.5, -2.0, 1.5]
const DRAPE_X: float = -28.6
const DRAPE_HEIGHT_M: float = 2.2
const BARRICADE_HEIGHT_M: float = 1.1
const BARRICADE_SEGMENT_M: float = 2.0
const BARRICADE_BARS: int = 7
const FRONT_BARRICADE_Z: float = 5.8
const SIDE_BARRICADE_X: float = 25.8
const METAL_BARRICADE_Z: float = 10.3
const METAL_BARRICADE_X: float = 29.8
const BLEACHER_ROWS: int = 3
const BLEACHER_SEATS: int = 16
const BLEACHER_FRONT_Z: float = 7.2
const BLEACHER_ROW_DEPTH_M: float = 0.85
const BLEACHER_ROW_RISE_M: float = 0.42
const SEAT_SPACING_M: float = 1.5
const SIDE_SEATS: int = 10
const SIDE_BLEACHER_X: float = 26.6
const SIDE_BLEACHER_Z: float = -5.0
const TENT_XS: PackedFloat32Array = [8.5, 12.5, 16.5, 20.5]
const TENT_Z: float = -18.8
const TENT_LOGOS: PackedStringArray = ["shoyoroll", "braus", "kingz", "tatami"]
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
	var cloth: StandardMaterial3D = IbjjfPavilion.material(BLACK, 0.95)
	var grey: StandardMaterial3D = IbjjfPavilion.material(Color("#4a4e55"), 0.5)
	var screen: StandardMaterial3D = IbjjfPavilion.material(Color("#1b2a44"), 0.2)
	screen.emission_enabled = true
	screen.emission = Color("#2f5fb0")
	screen.emission_energy_multiplier = 0.8
	var tables: Array[Transform3D] = []
	var chairs: Array[Transform3D] = []
	var laptops: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	for z: float in TABLE_ZS:
		preload("res://arena/ringside_details.gd").scoring_kit(root, Transform3D(Basis(Vector3.UP, PI / 2), Vector3(TABLE_X, floor_y + 0.75, z)), 0.75)
		tables.append(Transform3D(Basis(), Vector3(TABLE_X, floor_y + 0.375, z)))
		laptops.append(Transform3D(Basis(), Vector3(TABLE_X + 0.1, floor_y + 0.77, z)))
		for offset: float in [-0.45, 0.45]:
			chairs.append(Transform3D(Basis(), Vector3(TABLE_X - 0.75, floor_y, z + offset)))
	var table_mesh: BoxMesh = IbjjfPavilion.box_mesh(Vector3(0.75, 0.75, 1.8), cloth)
	IbjjfPavilion.multi(root, "MesasArbitragem", table_mesh, tables)
	IbjjfPavilion.multi(root, "Notebooks", IbjjfPavilion.box_mesh(Vector3(0.3, 0.03, 0.4), grey), laptops)
	_build_chairs(root, chairs, grey)
	_build_tv(root, screen, grey)


static func _build_chairs(root: Node3D, spots: Array[Transform3D], surface: Material) -> void:
	## The first chair of each table seats an official (AssentoFixo: Crowd fills
	## it, facing the mats); the second stays free.
	var seats: Array[Transform3D] = []
	var backs: Array[Transform3D] = []
	for index: int in range(spots.size()):
		var spot: Transform3D = spots[index]
		backs.append(spot.translated(Vector3(-0.22, 0.75, 0.0)))
		if index % 2 == 1:
			seats.append(spot.translated(Vector3(0.0, 0.46, 0.0)))
			continue
		var seat: MeshInstance3D = IbjjfPavilion.box(root, "AssentoFixoMesa%d" % (index / 2), spot.origin + Vector3(0.0, 0.42, 0.0), Vector3(0.45, 0.09, 0.45), surface)
		seat.set_meta("face", Vector2(spot.origin.x + 6.0, spot.origin.z))
	IbjjfPavilion.multi(root, "CadeirasAssento", IbjjfPavilion.box_mesh(Vector3(0.45, 0.06, 0.45), surface), seats)
	IbjjfPavilion.multi(root, "CadeirasEncosto", IbjjfPavilion.box_mesh(Vector3(0.05, 0.55, 0.45), surface), backs)


static func _build_tv(root: Node3D, screen: Material, metal: Material) -> void:
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var at: Vector3 = Vector3(TABLE_X + 0.3, floor_y, 4.0)
	IbjjfPavilion.box(root, "TvTripe", at + Vector3(0, 0.75, 0), Vector3(0.06, 1.5, 0.06), metal)
	var tv: MeshInstance3D = IbjjfPavilion.box(
		root, "TvPlacar", at + Vector3(0, 1.75, 0), Vector3(0.08, 0.62, 1.05), screen
	)
	tv.rotation.y = 0.35


static func _build_drapes(root: Node3D) -> void:
	var drape: StandardMaterial3D = IbjjfPavilion.material(Color("#0c0c0e"), 1.0)
	var height: float = DRAPE_HEIGHT_M
	var y: float = height * 0.5 - IbjjfPavilion.MAT_THICKNESS_M
	IbjjfPavilion.box(root, "CortinaMesas", Vector3(DRAPE_X, y, -5.5), Vector3(0.08, height, 21.0), drape)
	IbjjfPavilion.box(root, "CortinaFrente", Vector3(-27.0, y, 6.2), Vector3(3.2, height, 0.08), drape)


static func _build_warm_up(root: Node3D) -> void:
	## U-shaped bullpen behind MAT 02 / MAT 03, opening toward the mats.
	var drape: StandardMaterial3D = IbjjfPavilion.material(Color("#0c0c0e"), 1.0)
	var y: float = DRAPE_HEIGHT_M * 0.5 - IbjjfPavilion.MAT_THICKNESS_M
	var size: Vector3 = Vector3(0.08, DRAPE_HEIGHT_M, 0.08)
	IbjjfPavilion.box(root, "AquecimentoFundo", Vector3(-5.0, y, -20.5), size + Vector3(19.0, 0, 0), drape)
	IbjjfPavilion.box(root, "AquecimentoEsq", Vector3(-14.5, y, -18.4), size + Vector3(0, 0, 4.2), drape)
	IbjjfPavilion.box(root, "AquecimentoDir", Vector3(4.5, y, -18.4), size + Vector3(0, 0, 4.2), drape)
	for x: float in [-11.0, 1.0]:
		IbjjfPavilion.box(root, "AquecimentoFrente%d" % int(x), Vector3(x, y, -16.3), size + Vector3(7.0, 0, 0), drape)


static func _build_tents(root: Node3D) -> void:
	var canvas: StandardMaterial3D = IbjjfPavilion.material(BLACK, 0.9)
	var legs: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	for index: int in range(TENT_XS.size()):
		var center: Vector3 = Vector3(TENT_XS[index], floor_y, TENT_Z)
		preload("res://arena/ringside_details.gd").observer_bench(root, center, Vector2(center.x, 0))
		var roof: CylinderMesh = CylinderMesh.new()
		roof.top_radius = 0.0
		roof.bottom_radius = 2.12  # square pyramid over 3 x 3 m
		roof.height = 0.9
		roof.radial_segments = 4
		roof.rings = 1
		roof.material = canvas
		var top: MeshInstance3D = MeshInstance3D.new()
		top.name = "TendaTeto%d" % index
		top.mesh = roof
		top.position = center + Vector3(0, 2.75, 0)
		top.rotation.y = PI * 0.25
		root.add_child(top)
		IbjjfPavilion.box(root, "TendaSaia%d" % index, center + Vector3(0, 2.2, 1.5), Vector3(3.0, 0.32, 0.03), canvas)
		_tent_logo(root, center + Vector3(0, 2.2, 1.52), TENT_LOGOS[index])
		for corner: Vector2 in [Vector2(-1.45, -1.45), Vector2(1.45, -1.45), Vector2(-1.45, 1.45), Vector2(1.45, 1.45)]:
			legs.append(Transform3D(Basis(), center + Vector3(corner.x, 1.15, corner.y)))
	var steel: StandardMaterial3D = IbjjfPavilion.material(Color("#2a2c30"), 0.5)
	IbjjfPavilion.multi(root, "TendaPernas", IbjjfPavilion.box_mesh(Vector3(0.05, 2.3, 0.05), steel), legs)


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
	## ser vazadas"): rails, end posts and vertical bars, feet on the floor.
	var segments: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var x: float = IbjjfPavilion.BLOCK_MIN.x + 1.0
	while x < IbjjfPavilion.BLOCK_MAX.x:
		segments.append(Transform3D(Basis(), Vector3(x, floor_y, FRONT_BARRICADE_Z)))
		x += BARRICADE_SEGMENT_M
	var z: float = IbjjfPavilion.BLOCK_MIN.y + 1.0
	var turn: Basis = Basis(Vector3.UP, PI * 0.5)
	while z < FRONT_BARRICADE_Z:
		segments.append(Transform3D(turn, Vector3(SIDE_BARRICADE_X, floor_y, z)))
		z += BARRICADE_SEGMENT_M
	var yellow: StandardMaterial3D = IbjjfPavilion.material(Color("#f2c418"), 0.5)
	var length: float = BARRICADE_SEGMENT_M - 0.1
	for part: Array in barricade_parts(length):
		var placements: Array[Transform3D] = []
		for segment: Transform3D in segments:
			for offset: Vector3 in part[1]:
				placements.append(segment.translated_local(offset))
		IbjjfPavilion.multi(root, "Barricada" + str(part[0]), IbjjfPavilion.box_mesh(part[2], yellow), placements)
	_build_metal_barricades(root)


static func barricade_parts(length: float) -> Array:
	## [name, local offsets, box size] of one segment's pieces.
	var top: float = BARRICADE_HEIGHT_M - 0.06
	var bars: Array[Vector3] = []
	for index: int in range(BARRICADE_BARS):
		bars.append(Vector3(lerpf(-length * 0.5 + 0.2, length * 0.5 - 0.2, float(index) / (BARRICADE_BARS - 1)), 0.64, 0.0))
	return [
		["Trilhos", [Vector3(0.0, top, 0.0), Vector3(0.0, 0.24, 0.0)], Vector3(length, 0.07, 0.06)],
		["Postes", [Vector3(-length * 0.5 + 0.04, 0.58, 0.0), Vector3(length * 0.5 - 0.04, 0.58, 0.0)], Vector3(0.07, top - 0.1, 0.07)],
		["Barras", bars, Vector3(0.028, top - 0.3, 0.028)],
		["Pes", [Vector3(-length * 0.5 + 0.04, 0.04, 0.0), Vector3(length * 0.5 - 0.04, 0.04, 0.0)], Vector3(0.12, 0.08, 0.55)],
	]


static func _build_metal_barricades(root: Node3D) -> void:
	var metal: StandardMaterial3D = IbjjfPavilion.material(Color("#9aa0a8"), 0.35)
	metal.metallic = 0.8
	var bars: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var x: float = IbjjfPavilion.BLOCK_MIN.x
	while x < METAL_BARRICADE_X:
		bars.append(Transform3D(Basis(), Vector3(x, floor_y + 0.55, METAL_BARRICADE_Z)))
		x += 0.25
	var z: float = IbjjfPavilion.BLOCK_MIN.y
	while z < METAL_BARRICADE_Z:
		bars.append(Transform3D(Basis(), Vector3(METAL_BARRICADE_X, floor_y + 0.55, z)))
		z += 0.25
	IbjjfPavilion.multi(root, "GradesMetal", IbjjfPavilion.box_mesh(Vector3(0.025, 1.1, 0.025), metal), bars)
	var length_x: float = METAL_BARRICADE_X - IbjjfPavilion.BLOCK_MIN.x
	var length_z: float = METAL_BARRICADE_Z - IbjjfPavilion.BLOCK_MIN.y
	for height: float in [0.1, 1.08]:
		IbjjfPavilion.box(root, "GradeTrilhoX%d" % int(height * 10), Vector3(IbjjfPavilion.BLOCK_MIN.x + length_x * 0.5, floor_y + height, METAL_BARRICADE_Z), Vector3(length_x, 0.04, 0.04), metal)
		IbjjfPavilion.box(root, "GradeTrilhoZ%d" % int(height * 10), Vector3(METAL_BARRICADE_X, floor_y + height, IbjjfPavilion.BLOCK_MIN.y + length_z * 0.5), Vector3(0.04, 0.04, length_z), metal)


static func _build_bleacher(root: Node3D) -> void:
	## Low aluminium bleacher in the front walkway; seat boxes 9 cm thick (Crowd).
	var metal: StandardMaterial3D = IbjjfPavilion.material(Color("#8d939b"), 0.4)
	metal.metallic = 0.7
	var seat_surface: StandardMaterial3D = IbjjfPavilion.material(Color("#2e3440"), 0.7)
	var width: float = SEAT_SPACING_M * BLEACHER_SEATS
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	for row: int in range(BLEACHER_ROWS):
		var z: float = BLEACHER_FRONT_Z + row * BLEACHER_ROW_DEPTH_M
		var top: float = floor_y + 0.42 + row * BLEACHER_ROW_RISE_M
		IbjjfPavilion.box(root, "Arquibancada%d" % row, Vector3(0.0, (top + floor_y) * 0.5 - 0.05, z + 0.05), Vector3(width, top - floor_y - 0.1, BLEACHER_ROW_DEPTH_M), metal)
		IbjjfPavilion.box(root, "StepEdge%d" % row, Vector3(0, top - 0.10, z - BLEACHER_ROW_DEPTH_M * 0.5 + 0.07), Vector3(width, 0.018, 0.05), seat_surface)
		for seat: int in range(BLEACHER_SEATS):
			var x: float = (seat - (BLEACHER_SEATS - 1) * 0.5) * SEAT_SPACING_M + (0.35 if row % 2 else 0.0)
			IbjjfPavilion.box(root, "Assento%d_%d" % [row, seat], Vector3(x, top - 0.045, z), Vector3(0.5, 0.09, 0.42), seat_surface)
	_build_side_bleacher(root, metal, seat_surface)


static func _build_side_bleacher(root: Node3D, metal: Material, seat_surface: Material) -> void:
	## Second bleacher in the right walkway, along the mats' short side.
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var length: float = SEAT_SPACING_M * SIDE_SEATS
	for row: int in range(BLEACHER_ROWS):
		var x: float = SIDE_BLEACHER_X + row * BLEACHER_ROW_DEPTH_M
		var top: float = floor_y + 0.42 + row * BLEACHER_ROW_RISE_M
		IbjjfPavilion.box(root, "ArquibancadaLado%d" % row, Vector3(x + 0.05, (top + floor_y) * 0.5 - 0.05, SIDE_BLEACHER_Z), Vector3(BLEACHER_ROW_DEPTH_M, top - floor_y - 0.1, length), metal)
		IbjjfPavilion.box(root, "SideStepEdge%d" % row, Vector3(x - BLEACHER_ROW_DEPTH_M * 0.5 + 0.07, top - 0.10, SIDE_BLEACHER_Z), Vector3(0.05, 0.018, length), seat_surface)
		for seat: int in range(SIDE_SEATS):
			var z: float = SIDE_BLEACHER_Z + (seat - (SIDE_SEATS - 1) * 0.5) * SEAT_SPACING_M + (0.35 if row % 2 else 0.0)
			IbjjfPavilion.box(root, "AssentoLado%d_%d" % [row, seat], Vector3(x, top - 0.045, z), Vector3(0.42, 0.09, 0.5), seat_surface)
