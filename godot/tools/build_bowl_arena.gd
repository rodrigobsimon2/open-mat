extends SceneTree
## Builds assets/venues/bowl/bowl_arena.tscn from the operator's arena-bowl
## generator (ferramentas/gerar_arena.gd, 24/11/2026), ported to typed GDScript.
## Dropped on purpose: the keyboard/mouse explorer and its camera (the game is
## controller-only; GrapplingArena owns the camera). Colours and layout follow
## the package; dimensions live in BowlGeometry and the studio is enlarged by
## BowlGeometry.STUDIO_SCALE (more seats per row and one more row).
## godot --headless --path godot -s tools/build_bowl_arena.gd

const OUTPUT_PATH: String = "res://assets/venues/bowl/bowl_arena.tscn"
var _root: Node3D = Node3D.new()
var _materials: Dictionary = {}


func _init() -> void:
	call_deferred("_build")


func _build() -> void:
	_root.name = "BowlArena"
	root.add_child(_root)
	_build_bowl(_place(Node3D.new(), _root, "Bowl"))
	_build_studio(_place(Node3D.new(), _root, "Estudio"))
	_build_lighting()
	DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(OUTPUT_PATH.get_base_dir()))
	var scene: PackedScene = PackedScene.new()
	var packed: Error = scene.pack(_root)
	var saved: Error = ResourceSaver.save(scene, OUTPUT_PATH) if packed == OK else packed
	print("bowl arena: %s" % ("saved " + OUTPUT_PATH if saved == OK else "failed %d" % saved))
	quit(0 if saved == OK else 1)


func _place(node: Node3D, parent: Node3D, node_name: String, position: Vector3 = Vector3.ZERO) -> Node3D:
	node.name = node_name
	parent.add_child(node)
	node.owner = _root
	node.position = position
	return node


func _material(color: Color) -> StandardMaterial3D:
	if not _materials.has(color):
		var material: StandardMaterial3D = StandardMaterial3D.new()
		material.albedo_color = color
		material.roughness = 0.83
		_materials[color] = material
	return _materials[color]


func _box(parent: Node3D, node_name: String, position: Vector3, size: Vector3, color: Color) -> MeshInstance3D:
	var mesh: BoxMesh = BoxMesh.new()
	mesh.size = size
	mesh.material = _material(color)
	var node: MeshInstance3D = MeshInstance3D.new()
	node.mesh = mesh
	return _place(node, parent, node_name, position) as MeshInstance3D


func _vertex(side: int, apothem: float, y: float) -> Vector3:
	var angle: float = PI / 8.0 + side * TAU / 8.0
	var radius: float = apothem / cos(PI / 8.0)
	return Vector3(cos(angle) * radius, y, sin(angle) * radius)


func _profile(index: int) -> Vector2:
	## (apothem, height) along a ramp; the last two rows are the rim top and outer face.
	if index == BowlGeometry.RAMP_STEPS + 1:
		return Vector2(BowlGeometry.HALF_WIDTH_M, BowlGeometry.RAMP_HEIGHT_M)
	if index == BowlGeometry.RAMP_STEPS + 2:
		return Vector2(BowlGeometry.HALF_WIDTH_M, -0.31 * BowlGeometry.STUDIO_SCALE)
	var t: float = float(index) / BowlGeometry.RAMP_STEPS
	return Vector2(lerpf(BowlGeometry.CENTER_APOTHEM_M, BowlGeometry.RAMP_APOTHEM_M, t), BowlGeometry.ramp_height(t))


func _strip(surface: SurfaceTool, inner: Vector2, outer: Vector2, side: int) -> void:
	var a: Vector3 = _vertex(side, inner.x, inner.y)
	var b: Vector3 = _vertex(side + 1, inner.x, inner.y)
	var c: Vector3 = _vertex(side, outer.x, outer.y)
	var d: Vector3 = _vertex(side + 1, outer.x, outer.y)
	for point: Vector3 in [a, c, d, a, d, b]:
		surface.add_vertex(point)


func _commit(surface: SurfaceTool, mesh: ArrayMesh, color: Color) -> void:
	surface.generate_normals()
	surface.set_material(_material(color))
	surface.commit(mesh)


func _build_bowl(parent: Node3D) -> void:
	var mesh: ArrayMesh = ArrayMesh.new()
	_add_center(mesh)
	for side: int in range(8):
		var ramp: SurfaceTool = SurfaceTool.new()
		ramp.begin(Mesh.PRIMITIVE_TRIANGLES)
		for index: int in range(BowlGeometry.RAMP_STEPS):
			_strip(ramp, _profile(index), _profile(index + 1), side)
		_commit(ramp, mesh, Color("#b5bac4") if side % 2 == 0 else Color("#adb3be"))
	for index: int in [BowlGeometry.RAMP_STEPS, BowlGeometry.RAMP_STEPS + 1]:
		var rim: SurfaceTool = SurfaceTool.new()
		rim.begin(Mesh.PRIMITIVE_TRIANGLES)
		for side: int in range(8):
			_strip(rim, _profile(index), _profile(index + 1), side)
		_commit(rim, mesh, Color("#cad0d8") if index == BowlGeometry.RAMP_STEPS else Color("#222632"))
	_add_body(parent, mesh)
	_add_markings(parent)


func _add_center(mesh: ArrayMesh) -> void:
	var floor_surface: SurfaceTool = SurfaceTool.new()
	floor_surface.begin(Mesh.PRIMITIVE_TRIANGLES)
	for side: int in range(8):
		floor_surface.add_vertex(Vector3.ZERO)
		floor_surface.add_vertex(_vertex(side, BowlGeometry.CENTER_APOTHEM_M, 0.0))
		floor_surface.add_vertex(_vertex(side + 1, BowlGeometry.CENTER_APOTHEM_M, 0.0))
	_commit(floor_surface, mesh, Color("#989ca6"))


func _add_body(parent: Node3D, mesh: ArrayMesh) -> void:
	var body: Node3D = _place(StaticBody3D.new(), parent, "ColisaoBowl")
	var shape: CollisionShape3D = CollisionShape3D.new()
	shape.shape = mesh.create_trimesh_shape()
	_place(shape, body, "TatameERampas")
	var visual: MeshInstance3D = MeshInstance3D.new()
	visual.mesh = mesh
	_place(visual, body, "Superficie")


func _add_markings(parent: Node3D) -> void:
	var k: float = BowlGeometry.STUDIO_SCALE
	var center_mark: MeshInstance3D = _box(parent, "MarcaCentral", Vector3(0, 0.003, 0), Vector3(1.12 * k, 0.004, 0.037), Color("#81353a"))
	center_mark.rotation.y = PI / 4.0
	for side: int in [-1, 1]:
		_box(parent, "MarcaInicial" + str(side), Vector3(side * 1.35 * k, 0.003, 0), Vector3(0.035, 0.004, 0.40), Color("#565e6b"))


func _build_studio(parent: Node3D) -> void:
	var k: float = BowlGeometry.STUDIO_SCALE
	var floor_body: Node3D = _place(StaticBody3D.new(), parent, "PisoExterno", Vector3(0, -0.47 * k, 0))
	var size: Vector3 = Vector3(21.0 * k, 0.3, 20.0 * k)
	_box(floor_body, "Piso", Vector3.ZERO, size, Color("#20232b"))
	var box: BoxShape3D = BoxShape3D.new()
	box.size = size
	var shape: CollisionShape3D = CollisionShape3D.new()
	shape.shape = box
	_place(shape, floor_body, "Forma")
	_build_walls(parent)
	for sector: int in range(6):
		_build_seats(parent, sector)


func _build_walls(parent: Node3D) -> void:
	var k: float = BowlGeometry.STUDIO_SCALE
	var dark: Color = Color("#191b23")
	var wall: Color = Color("#2a2029")
	_box(parent, "ParedeFundoE", Vector3(-5.9, 2.55, -8.6) * k, Vector3(9.1 * k, 5.8 * k, 0.35), wall)
	_box(parent, "ParedeFundoD", Vector3(5.9, 2.55, -8.6) * k, Vector3(9.1 * k, 5.8 * k, 0.35), wall)
	_box(parent, "Verga", Vector3(0, 4.34, -8.6) * k, Vector3(2.72 * k, 2.24 * k, 0.35), wall)
	_box(parent, "FundoEntrada", Vector3(0, 1.4, -9.52) * k, Vector3(2.84 * k, 3.4 * k, 0.18), dark)
	for side: int in [-1, 1]:
		_box(parent, "Lateral" + str(side), Vector3(side * 10.3, 2.55, -0.1) * k, Vector3(0.35, 5.8 * k, 17 * k), wall)
		for index: int in range(4):
			var x: float = side * (1.6 + index * 2.25) * k
			_box(parent, "Painel%d_%d" % [side, index], Vector3(x, 2.95 * k, -8.34 * k), Vector3(0.17, 4.35 * k, 0.22), Color("#5e2732"))
			var light: OmniLight3D = OmniLight3D.new()
			light.light_color = Color("#fa374d")
			light.light_energy = 1.35 if index == 0 else 0.8
			light.omni_range = 3.7 * k
			_place(light, parent, "Vermelho%d_%d" % [side, index], Vector3(x, 2.15 * k, -7.97 * k))


func _build_seats(parent: Node3D, sector: int) -> void:
	## Seats keep human size; a larger venue gets more seats per row and more rows.
	var k: float = BowlGeometry.STUDIO_SCALE
	var columns: int = roundi(6 * k)
	var angle: float = -PI / 2.0 + (float(sector) - 2.5) * 0.57
	if sector == 2 or sector == 3:
		angle += -0.05 if sector == 2 else 0.05
	var radius: float = 5.48 * k
	var block: Node3D = _place(Node3D.new(), parent, "Setor" + str(sector), Vector3(cos(angle) * radius, 0, sin(angle) * radius))
	block.rotation.y = -angle - PI / 2.0
	var seat: Color = Color("#323844")
	for row: int in range(4):
		var y: float = float(row) * 0.24
		var z: float = -float(row) * 0.62
		_box(block, "Degrau" + str(row), Vector3(0, y - 0.16, z), Vector3(columns * 0.44 + 0.1, 0.32, 0.65), Color("#191b23"))
		for column: int in range(columns):
			var x: float = (float(column) - (columns - 1) / 2.0) * 0.44
			_box(block, "Assento%d_%d" % [row, column], Vector3(x, y + 0.25, z), Vector3(0.37, 0.09, 0.34), seat)
			_box(block, "Encosto%d_%d" % [row, column], Vector3(x, y + 0.42, z - 0.14), Vector3(0.37, 0.31, 0.065), seat)


func _build_lighting() -> void:
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = Color("#12131c")
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = Color("#d2def5")
	environment.ambient_light_energy = 0.46
	var world: WorldEnvironment = WorldEnvironment.new()
	world.environment = environment
	world.name = "Ambiente"
	_root.add_child(world)
	world.owner = _root
	var k: float = BowlGeometry.STUDIO_SCALE
	for index: int in range(4):
		var light: OmniLight3D = OmniLight3D.new()
		light.light_color = Color("#edf2ff")
		light.light_energy = 2.15
		light.omni_range = 10.2 * k
		_place(light, _root, "LuzTatame" + str(index), Vector3(-3.0 if index % 2 == 0 else 3.0, 5.0, -2.0 if index < 2 else 2.0) * k)
