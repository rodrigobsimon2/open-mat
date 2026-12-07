class_name UfcOpensProps
extends RefCounted
## What stands on the floor of the UFC BJJ Opens (photos "ufc-bjj-open-1..4",
## operator 03/12/2026): black barricades around the mat field with white
## "UFC BJJ OPENS" banners, a row of black pop-up tents behind it (check-in,
## medical, teams), one scoring table with a monitor per octagon and the
## arena's big screen over the far stand.
## Example: UfcOpensProps.build(venue_root, "UFC BJJ OPENS")

const BARRICADE_GAP_M: float = 2.5
const PANEL_M: float = 2.4
const PANEL_HEIGHT_M: float = 1.05
const TENT_M: float = 3.0
const TENT_EAVE_M: float = 2.3
const TENT_ROW_Z: float = -23.5
const SCREEN_CENTER: Vector3 = Vector3(0.0, 10.2, -38.4)
const SCREEN_SIZE: Vector2 = Vector2(15.0, 6.4)
const BLACK: Color = Color("#0c0d10")
const WHITE: Color = Color("#eef0f4")
const LOGO_PATH: String = "res://assets/presentation/ufc-bjj-logo.png"
const BANNER_TEXT: String = "UFC BJJ OPENS"


static func build(root: Node3D, event_title: String) -> void:
	var props: Node3D = Node3D.new()
	props.name = "Props"
	root.add_child(props)
	_build_barricades(props)
	_build_tents(props)
	_build_tables(props)
	_build_screen(props, event_title)


static func barricade_line() -> Rect2:
	## Rectangle the barricades follow, BARRICADE_GAP_M outside the mat field.
	return UfcOpensVenue.mat_field().grow(BARRICADE_GAP_M)


static func barricade_spots() -> Array[Transform3D]:
	## Panels on the front and both sides; the back stays open to the tents.
	var line: Rect2 = barricade_line()
	var out: Array[Transform3D] = []
	var x: float = line.position.x + PANEL_M * 0.5
	while x < line.end.x:
		out.append(Transform3D(Basis(), Vector3(x, PANEL_HEIGHT_M * 0.5, line.end.y)))
		x += PANEL_M
	var quarter: Basis = Basis(Vector3.UP, PI * 0.5)
	var z: float = line.position.y + PANEL_M * 0.5
	while z < line.end.y:
		for side_x: float in [line.position.x, line.end.x]:
			out.append(Transform3D(quarter, Vector3(side_x, PANEL_HEIGHT_M * 0.5, z)))
		z += PANEL_M
	return out


static func _build_barricades(props: Node3D) -> void:
	var panel: BoxMesh = IbjjfPavilion.box_mesh(
		Vector3(PANEL_M - 0.04, PANEL_HEIGHT_M, 0.06), IbjjfPavilion.material(BLACK, 0.6)
	)
	var spots: Array[Transform3D] = barricade_spots()
	IbjjfPavilion.multi(props, "Barricades", panel, spots)
	var feet: Array[Transform3D] = []
	for spot: Transform3D in spots:
		feet.append(spot.translated_local(Vector3(0.0, -PANEL_HEIGHT_M * 0.5 + 0.02, 0.0)))
	var foot: BoxMesh = IbjjfPavilion.box_mesh(
		Vector3(0.08, 0.04, 0.7), IbjjfPavilion.material(Color("#3b3e45"), 0.5)
	)
	IbjjfPavilion.multi(props, "BarricadeFeet", foot, feet)
	for index: int in range(0, spots.size(), 2):
		_banner(props, spots[index], index)


static func _banner(props: Node3D, spot: Transform3D, index: int) -> void:
	## The same print on both faces of a panel.
	for face: float in [-1.0, 1.0]:
		var label: Label3D = AdccHallProps.venue_label(
			props, BANNER_TEXT, Vector3.ZERO, 0.26, WHITE
		)
		label.name = "Banner%d_%d" % [index, int(face)]
		label.transform = spot.translated_local(Vector3(0.0, 0.08, face * 0.035))
		if face < 0.0:
			label.rotate_object_local(Vector3.UP, PI)


static func tent_spots() -> Array[Vector3]:
	## Seven canopies in a row behind the back octagons.
	var out: Array[Vector3] = []
	for index: int in range(-3, 4):
		out.append(Vector3(index * (TENT_M + 2.2), 0.0, TENT_ROW_Z))
	return out


static func _build_tents(props: Node3D) -> void:
	var cloth: StandardMaterial3D = IbjjfPavilion.material(BLACK, 0.85)
	var roof: CylinderMesh = CylinderMesh.new()  # four sides: a canopy pyramid
	roof.radial_segments = 4
	roof.top_radius = 0.05
	roof.bottom_radius = TENT_M * 0.5 * sqrt(2.0)
	roof.height = 0.9
	roof.material = cloth
	var roofs: Array[Transform3D] = []
	var valances: Array[Transform3D] = []
	var legs: Array[Transform3D] = []
	for spot: Vector3 in tent_spots():
		preload("res://arena/ringside_details.gd").observer_bench(props, spot - Vector3.UP * UfcOpensVenue.MAT_THICKNESS_M, Vector2(spot.x, 0))
		var eave: Vector3 = spot + Vector3.UP * TENT_EAVE_M
		roofs.append(Transform3D(Basis(Vector3.UP, PI * 0.25), eave + Vector3.UP * 0.45))
		valances.append(Transform3D(Basis(), eave - Vector3.UP * 0.12))
		for corner: Vector2 in [Vector2(-1, -1), Vector2(1, -1), Vector2(-1, 1), Vector2(1, 1)]:
			var reach: float = TENT_M * 0.5 - 0.05
			legs.append(Transform3D(Basis(), spot + Vector3(corner.x * reach, TENT_EAVE_M * 0.5, corner.y * reach)))
		_tent_print(props, eave)
	IbjjfPavilion.multi(props, "TentRoofs", roof, roofs)
	IbjjfPavilion.multi(
		props, "TentValances", IbjjfPavilion.box_mesh(Vector3(TENT_M, 0.24, TENT_M), cloth), valances
	)
	var pole: BoxMesh = IbjjfPavilion.box_mesh(
		Vector3(0.05, TENT_EAVE_M, 0.05), IbjjfPavilion.material(Color("#b9bcc2"), 0.35)
	)
	IbjjfPavilion.multi(props, "TentLegs", pole, legs)


static func _tent_print(props: Node3D, eave: Vector3) -> void:
	var label: Label3D = AdccHallProps.venue_label(
		props, "UFC BJJ", eave + Vector3(0.0, -0.12, TENT_M * 0.5 + 0.01), 0.15, WHITE
	)
	label.name = "TentPrint_%d" % int(eave.x)


static func table_spots() -> Array[Transform3D]:
	## One scoring table per octagon, on the mat's outer edge, facing it.
	var out: Array[Transform3D] = []
	for center: Vector2 in UfcOpensVenue.centers():
		var front: bool = is_zero_approx(center.y)
		var z: float = center.y + (7.2 if front else -7.2)
		out.append(Transform3D(Basis(Vector3.UP, 0.0 if front else PI), Vector3(center.x + 3.0, 0.0, z)))
	return out


static func _build_tables(props: Node3D) -> void:
	var tops: Array[Transform3D] = []
	var screens: Array[Transform3D] = []
	for spot: Transform3D in table_spots():
		preload("res://arena/ringside_details.gd").scoring_kit(props, spot.translated_local(Vector3.UP * 0.74), 0.74)
		tops.append(spot.translated_local(Vector3(0.0, 0.37, 0.0)))
		screens.append(spot.translated_local(Vector3(0.0, 1.0, 0.0)))
	var cloth: BoxMesh = IbjjfPavilion.box_mesh(
		Vector3(1.8, 0.74, 0.75), IbjjfPavilion.material(BLACK, 0.9)
	)
	IbjjfPavilion.multi(props, "ScoringTables", cloth, tops)
	var glass: StandardMaterial3D = IbjjfPavilion.material(Color("#101623"), 0.3)
	glass.emission_enabled = true
	glass.emission = Color("#2b4f9c")
	glass.emission_energy_multiplier = 0.9
	IbjjfPavilion.multi(
		props, "ScoringMonitors", IbjjfPavilion.box_mesh(Vector3(0.62, 0.38, 0.04), glass), screens
	)


static func _build_screen(props: Node3D, event_title: String) -> void:
	## The arena's video board: black bezel, lit panel, the UFC BJJ mark and
	## the event line under it.
	var board: Node3D = Node3D.new()
	board.name = "BigScreen"
	board.position = SCREEN_CENTER
	props.add_child(board)
	IbjjfPavilion.box(
		board, "Bezel", Vector3(0.0, 0.0, -0.12),
		Vector3(SCREEN_SIZE.x + 0.6, SCREEN_SIZE.y + 0.6, 0.2), IbjjfPavilion.material(BLACK, 0.5)
	)
	var lit: StandardMaterial3D = IbjjfPavilion.material(Color("#0d0f14"), 1.0)
	lit.emission_enabled = true
	lit.emission = Color("#1a1d26")
	lit.emission_energy_multiplier = 1.0
	IbjjfPavilion.box(board, "Panel", Vector3.ZERO, Vector3(SCREEN_SIZE.x, SCREEN_SIZE.y, 0.04), lit)
	_screen_logo(board)
	var line: Label3D = AdccHallProps.venue_label(
		board, event_title.to_upper(), Vector3(0.0, -SCREEN_SIZE.y * 0.32, 0.04), 0.62, WHITE
	)
	line.name = "EventLine"
	line.shaded = false


static func _screen_logo(board: Node3D) -> void:
	if not ResourceLoader.exists(LOGO_PATH):
		return
	var logo: Sprite3D = Sprite3D.new()
	logo.name = "Logo"
	logo.texture = load(LOGO_PATH) as Texture2D
	logo.shaded = false
	logo.double_sided = false
	logo.pixel_size = SCREEN_SIZE.y * 0.5 / float(logo.texture.get_height())
	logo.position = Vector3(0.0, SCREEN_SIZE.y * 0.12, 0.04)
	board.add_child(logo)
