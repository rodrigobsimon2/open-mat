class_name AdccArenaVenue
extends Node3D
## Shared 46 × 72 m gym for Opens and Trials. Geometry is described in hall
## coordinates and translated so the active Mat 03 stays at world origin.

const ROW_PITCH: float = 10.16
const COLUMN_X: float = 5.6
## The fighters' limit across each corner of the mat, from its centre along the diagonal
## (operator 19/12/2026: "as cadeiras do adcc open estão atravessando"). The limit was the
## bare square of AdccMatch.HARD_LIMIT_M (5.4 m), and the corner chairs stand 4.86 m out
## on each axis, so a pair driven to a corner went through the chair and the coach. The
## corner of the combat area is 5.66 m along the diagonal and the coach's feet 6.26 m.
const CORNER_FACE_M: float = 5.9
const ACTIVE_CENTER: Vector2 = Vector2(-COLUMN_X, -ROW_PITCH * 0.5)
const ISLAND_SIZE: Vector2 = Vector2(22.8, 62.4)
const CONCRETE: Color = Color("#b8b0a4")
const MAT: Color = Color("#2b2e33")
const WHITE: Color = Color("#eceff4")
const NAVY: Color = Color("#1b3b8c")
const ADCC_MARK: String = "res://assets/presentation/adcc-logo.png"
const FUJI_MARK: String = "res://assets/venues/adcc/fuji_white.png"
const FLO_MARK: String = "res://assets/career/media/flograppling.png"
## How deep the weave is drawn on the charcoal vinyl. At the 0.75 of the coloured IBJJF mats every
## groove was a black dot that blinked as the camera moved (operator 29/12/2026: "aqueles chuviscos
## pretos ainda estão acontecendo no tatame adcc open"): 12.7% of the brightness changed between
## two frames, 2.8% now. Calibration.
const WEAVE_RELIEF: float = 0.16

var event_title: String = "ADCC TRIALS"
var simulate_background: bool = true


static func install(parent: Node3D, title: String, headless: bool) -> AdccArenaVenue:
	var venue: AdccArenaVenue = load("res://scenes/arenas/arena_adcc_trials.tscn").instantiate()
	venue.event_title = title
	venue.simulate_background = not headless
	parent.add_child(venue)
	OctagonBoundary.apothem_m = AdccMatch.HARD_LIMIT_M + CageContact.FACE_THICKNESS_M
	OctagonBoundary.diagonal_scale = CORNER_FACE_M / OctagonBoundary.apothem_m
	OctagonBoundary.camera_room_m = 2.0
	OctagonBoundary.camera_over_ramps = false
	return venue


func _ready() -> void:
	var geometry: Node3D = section(self, "Geometry_Static")
	geometry.position = Vector3(-ACTIVE_CENTER.x, 0, -ACTIVE_CENTER.y)
	_build_floor(geometry)
	AdccHallStructure.build(geometry)
	var island: Node3D = section(geometry, "MatIsland")
	_build_mats(island)
	AdccHallProps.build(geometry, centers(), event_title)
	AdccHallLighting.build(geometry)
	# The trusses drew jagged black bands across the mats, crawling with the camera: only people
	# cast shadows, as in the other arenas.
	ShadowBudget.stop_casting(geometry)
	if simulate_background:
		IbjjfBackgroundBouts.create(self, nearby_mats(), true)


static func section(parent: Node3D, label: String) -> Node3D:
	var group: Node3D = Node3D.new()
	group.name = label
	parent.add_child(group)
	return group


static func centers() -> Array[Vector2]:
	var positions: Array[Vector2] = []
	for column: float in [-COLUMN_X, COLUMN_X]:
		for row: int in range(6):
			positions.append(Vector2(column, (row - 2.5) * ROW_PITCH))
	return positions


static func nearby_mats() -> Array[Vector2]:
	return [Vector2(COLUMN_X * 2, 0), Vector2(0, -ROW_PITCH), Vector2(COLUMN_X * 2, -ROW_PITCH)]


static func _build_floor(root: Node3D) -> void:
	var concrete: StandardMaterial3D = IbjjfPavilion.material(CONCRETE, 0.55)
	var mottling: FastNoiseLite = FastNoiseLite.new()
	mottling.frequency = 0.018
	var floor_texture: NoiseTexture2D = NoiseTexture2D.new()
	floor_texture.seamless = true
	floor_texture.noise = mottling
	var gradient: Gradient = Gradient.new()
	gradient.colors = PackedColorArray([Color("#a39c90"), Color("#ccc4b9")])
	floor_texture.color_ramp = gradient
	concrete.albedo_color = Color("#c8c6c3")
	concrete.albedo_texture = floor_texture
	concrete.uv1_scale = Vector3(6, 9, 1)
	var floor_size: Vector3 = Vector3(46, 0.18, 72)
	IbjjfPavilion.box(root, "Floor_Concrete", Vector3(0, -0.14, 0), floor_size, concrete)
	_floor_collision(root, "FloorBody", Vector3(0, -0.14, 0), floor_size)


static func _floor_collision(
	root: Node3D, label: String, spot: Vector3, dimensions: Vector3
) -> void:
	var body: StaticBody3D = StaticBody3D.new()
	body.name = label
	body.position = spot
	var shape: BoxShape3D = BoxShape3D.new()
	shape.size = dimensions
	var collision: CollisionShape3D = CollisionShape3D.new()
	collision.shape = shape
	body.add_child(collision)
	root.add_child(body)


func _build_mats(root: Node3D) -> void:
	var charcoal: StandardMaterial3D = _vinyl(MAT, ISLAND_SIZE, 0.78)
	# The panels must meet MatContact at y=0. At +8 mm their entire surface
	# coincided with the upper clipping plane of each ContactShade decal.
	_build_mat_slab(root, charcoal)
	_floor_collision(
		root, "MatBody", Vector3(0, -0.025, 0), Vector3(ISLAND_SIZE.x, 0.05, ISLAND_SIZE.y)
	)
	_build_bounds(root)
	var marks: Node3D = section(root, "MatDecals")
	var surface: StandardMaterial3D = IbjjfTatamiSurface.material().duplicate()
	surface.albedo_color = MAT
	surface.normal_scale = WEAVE_RELIEF
	var panels: Array[Mesh] = []
	for length_m: float in [1.0, 2.0]:
		var panel: ArrayMesh = IbjjfMatPanels.panel_mesh(length_m, true)
		panel.surface_set_material(0, surface)
		panels.append(panel)
	var all_centers: Array[Vector2] = centers()
	for index: int in range(all_centers.size()):
		_draw_mat(marks, all_centers[index], index + 1, panels)


static func _build_mat_slab(root: Node3D, vinyl: Material) -> void:
	var slab: MeshInstance3D = MeshInstance3D.new()
	slab.name = "MatBase_Mesh"
	var tool: SurfaceTool = SurfaceTool.new()
	tool.begin(Mesh.PRIMITIVE_TRIANGLES)
	var top: PackedVector3Array = _slab_ring(ISLAND_SIZE * 0.5 - Vector2(0.025, 0.025), -IbjjfMatPanels.BEVEL_M)
	var base: PackedVector3Array = _slab_ring(ISLAND_SIZE * 0.5, -0.05)
	_slab_quad(tool, [top[0], top[1], top[2], top[3]])
	for index: int in range(4):
		var next: int = (index + 1) % 4
		_slab_quad(tool, [base[index], base[next], top[next], top[index]])
	tool.generate_normals()
	tool.generate_tangents()
	tool.set_material(vinyl)
	slab.mesh = tool.commit()
	root.add_child(slab)


static func _slab_ring(half: Vector2, height: float) -> PackedVector3Array:
	return [
		Vector3(-half.x, height, -half.y),
		Vector3(half.x, height, -half.y),
		Vector3(half.x, height, half.y),
		Vector3(-half.x, height, half.y),
	]


static func _slab_quad(tool: SurfaceTool, corners: PackedVector3Array) -> void:
	for index: int in [0, 1, 2, 0, 2, 3]:
		var spot: Vector3 = corners[index]
		tool.set_uv(Vector2(spot.x, spot.z) / ISLAND_SIZE + Vector2(0.5, 0.5))
		tool.add_vertex(spot)


static func _build_bounds(root: Node3D) -> void:
	var marker: Marker3D = Marker3D.new()
	marker.name = "ActiveMat_Marker"
	marker.position = Vector3(ACTIVE_CENTER.x, 0, ACTIVE_CENTER.y)
	root.add_child(marker)
	var boundary: Area3D = Area3D.new()
	boundary.name = "ActiveMat_Bounds"
	boundary.position = marker.position + Vector3.UP
	boundary.monitoring = false  # authoritative test uses the paired rig landmarks
	boundary.monitorable = false
	var box: BoxShape3D = BoxShape3D.new()
	box.size = Vector3(8, 2, 8)
	var collision: CollisionShape3D = CollisionShape3D.new()
	collision.shape = box
	boundary.add_child(collision)
	root.add_child(boundary)


static func _draw_mat(parent: Node3D, center: Vector2, number: int, panels: Array[Mesh]) -> void:
	var mat: Node3D = section(parent, "Mat%02d" % number)
	mat.position = Vector3(center.x, 0, center.y)
	_combat_panels(mat, panels)
	_white_borders(mat)
	mark(mat, "CenterLogo", ADCC_MARK, Vector3(0, 0.002, 0), Vector2(3.0, 1.25), true)
	mark(mat, "Fuji", FUJI_MARK, Vector3(-2.85, 0.002, 3.35), Vector2(1.28, 0.40), true)
	var placement: Vector3 = Vector3(0, 0.004, 3.45)
	var label: Label3D = AdccHallProps.venue_label(mat, "MAT %02d" % number, placement, 0.51, WHITE)
	label.rotation.x = -PI * 0.5


static func _combat_panels(mat: Node3D, meshes: Array[Mesh]) -> void:
	var cells: PackedInt32Array = PackedInt32Array()
	cells.resize(8)
	var short_panels: Array[Transform3D] = []
	var long_panels: Array[Transform3D] = []
	for row: int in range(8):
		for run: Vector2i in IbjjfMatPanels.row_runs(cells, row % 2 == 1):
			var at: Vector3 = Vector3(run.x + run.y * 0.5 - 4, 0.0, row - 3.5)
			var placements: Array[Transform3D] = short_panels if run.y == 1 else long_panels
			placements.append(Transform3D(Basis.IDENTITY, at))
	IbjjfPavilion.multi(mat, "Vinyl1m", meshes[0], short_panels)
	IbjjfPavilion.multi(mat, "Vinyl2m", meshes[1], long_panels)


static func _white_borders(mat: Node3D) -> void:
	var horizontal: Vector2 = Vector2(9.2, 0.6)
	var vertical: Vector2 = Vector2(0.6, 8.0)
	var long_vinyl: StandardMaterial3D = _vinyl(WHITE, horizontal, 0.75)
	var short_vinyl: StandardMaterial3D = _vinyl(WHITE, vertical, 0.75)
	for side: float in [-1.0, 1.0]:
		IbjjfPavilion.plane(mat, "EndStripe", Vector3(0, -0.004, side * 4.3), horizontal, long_vinyl)
		IbjjfPavilion.plane(mat, "SideStripe", Vector3(side * 4.3, -0.004, 0), vertical, short_vinyl)


static func _vinyl(color: Color, span: Vector2, roughness: float) -> StandardMaterial3D:
	var material: StandardMaterial3D = IbjjfTatamiSurface.material().duplicate()
	material.albedo_color = color
	material.roughness = roughness
	material.vertex_color_use_as_albedo = false
	material.normal_scale = WEAVE_RELIEF
	material.roughness_texture = IbjjfTatamiSurface.albedo()
	material.roughness_texture_channel = BaseMaterial3D.TEXTURE_CHANNEL_RED
	material.uv1_scale = Vector3(span.x * 2, span.y * 2, 1)
	return material


static func mark(
	parent: Node3D, label: String, asset: String, at: Vector3, span: Vector2, flat: bool = false
) -> MeshInstance3D:
	var material: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 0.82)
	material.albedo_texture = load(asset) as Texture2D
	var pixels: Vector2 = material.albedo_texture.get_size()
	span = pixels * minf(span.x / pixels.x, span.y / pixels.y)
	material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	material.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC
	if flat:
		var print_mesh: MeshInstance3D = IbjjfPavilion.plane(parent, label, at, span, material)
		print_mesh.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
		return print_mesh
	var plate: QuadMesh = QuadMesh.new()
	plate.size = span
	plate.material = material
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.name = label
	instance.mesh = plate
	instance.position = at
	parent.add_child(instance)
	return instance
