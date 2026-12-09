class_name AdccWorldsVenue
extends Node3D
## Shift the stadium under the fight rig so the selected mat always plays at world origin.

const PITCH: float = 12.5
const DARK: Color = Color("#14161a")
const SEAL: String = "res://assets/venues/adcc/worlds_seal.svg"
var rules: BoutRules = BoutRules.named(BoutRules.ADCC_WORLDS)


static func install(parent: Node3D, format: BoutRules) -> AdccWorldsVenue:
	var hall: AdccWorldsVenue = load("res://scenes/arenas/arena_adcc_worlds.tscn").instantiate()
	hall.rules = format
	parent.add_child(hall)
	OctagonBoundary.apothem_m = format.mat_half_m + 1.4 + CageContact.FACE_THICKNESS_M
	OctagonBoundary.diagonal_scale = OctagonBoundary.SQUARE_DIAGONAL_SCALE
	OctagonBoundary.camera_room_m = 2.0
	OctagonBoundary.camera_over_ramps = false
	return hall


func _ready() -> void:
	var geometry: Node3D = AdccArenaVenue.section(self, "Geometry_Static")
	var active: int = rules.mat_label.right(2).to_int()
	geometry.position.z = (2 - active) * PITCH
	var platform: Node3D = AdccArenaVenue.section(geometry, "MatPlatform")
	_deck(platform)
	var others: Array[Vector2] = []
	for number: int in range(1, 4):
		var z: float = (number - 2) * PITCH
		_mat(platform, number, z)
		if number != active:
			others.append(Vector2(0, z + geometry.position.z))
	_bounds(platform, (active - 2) * PITCH)
	AdccWorldsCorners.build(platform, PackedFloat32Array([-PITCH, 0.0, PITCH]))
	AdccWorldsBowl.build(geometry)
	AdccWorldsProduction.build(geometry, active)
	# Arena floor beside the entrance runway, facing the deck (the old spot sat
	# 0.5 m inside the deck and runway).
	AwardsPodium.place(geometry, Transform3D(Basis(Vector3.UP, PI), Vector3(6, -0.5, -24.5)))
	if active != 2 and DisplayServer.get_name() != "headless":
		IbjjfBackgroundBouts.create(self, others, true)


static func _deck(root: Node3D) -> void:
	var black: Material = IbjjfPavilion.material(DARK, 0.78)
	IbjjfPavilion.box(
		root,
		"Floor_ArenaDark",
		Vector3(0, -0.61, 0),
		Vector3(108, 0.22, 142),
		IbjjfPavilion.material(Color("#2a2c30"), 0.60)
	)
	IbjjfPavilion.box(root, "PlatformDeck", Vector3(0, -0.275, 0), Vector3(18, 0.45, 44), black)
	AdccArenaVenue._floor_collision(root, "DeckBody", Vector3(0, -0.275, 0), Vector3(18, 0.45, 44))


static func _mat(root: Node3D, number: int, z: float) -> void:
	var mat: Node3D = AdccArenaVenue.section(root, "Mat%d" % number)
	mat.position.z = z
	var vinyl: StandardMaterial3D = IbjjfTatamiSurface.material().duplicate()
	vinyl.albedo_color = Color("#f1f4f8")
	vinyl.roughness = 0.72
	var base: Material = IbjjfPavilion.material(Color("#b6b7bc"))
	IbjjfPavilion.box(mat, "MatSlab", Vector3(0, -0.025, 0), Vector3(10, 0.05, 10), base)
	AdccArenaVenue._floor_collision(mat, "MatBody", Vector3(0, -0.025, 0), Vector3(10, 0.05, 10))
	_panels(mat, vinyl)
	if number == 2:
		AdccArenaVenue.mark(
			mat, "ChampionshipSeal", SEAL, Vector3(0, 0.004, 0), Vector2(4.6, 4.6), true
		)
		AdccArenaVenue.mark(
			mat,
			"CenterADCC",
			AdccArenaVenue.ADCC_MARK,
			Vector3(0, 0.007, 0),
			Vector2(2.9, 1.48),
			true
		)
	for side: int in [-1, 1]:
		AdccArenaVenue.mark(
			mat,
			"Fuji",
			AdccArenaVenue.FUJI_MARK,
			Vector3(side * 6.4, -0.044, 2.5),
			Vector2(1.2, 0.7),
			true
		)
		var label: Label3D = AdccHallProps.venue_label(
			mat, "MAT 0%d" % number, Vector3(side * 6.4, -0.043, -1.6), 0.53, Color.WHITE
		)
		label.rotation.x = -PI / 2


static func _panels(mat: Node3D, vinyl: Material) -> void:
	var cells: PackedInt32Array = PackedInt32Array()
	cells.resize(10)
	var singles: Array[Transform3D] = []
	var doubles: Array[Transform3D] = []
	for row: int in range(10):
		for run: Vector2i in IbjjfMatPanels.row_runs(cells, row % 2 == 1):
			var placements: Array[Transform3D] = singles if run.y == 1 else doubles
			placements.append(
				Transform3D(Basis.IDENTITY, Vector3(run.x + run.y * 0.5 - 5, 0.001, row - 4.5))
			)
	for length_m: int in [1, 2]:
		var mesh: ArrayMesh = IbjjfMatPanels.panel_mesh(float(length_m), true)
		mesh.surface_set_material(0, vinyl)
		IbjjfPavilion.multi(mat, "Vinyl%d" % length_m, mesh, singles if length_m == 1 else doubles)


static func _bounds(parent: Node3D, z: float) -> void:
	var area: Area3D = Area3D.new()
	area.name = "ActiveMat_Bounds"
	area.position = Vector3(0, 1, z)
	area.monitoring = false
	area.monitorable = false
	var shape: BoxShape3D = BoxShape3D.new()
	shape.size = Vector3(10, 2, 10)
	var collision: CollisionShape3D = CollisionShape3D.new()
	collision.shape = shape
	area.add_child(collision)
	parent.add_child(area)
