extends SceneTree
## Builds assets/venues/bowl/bowl_arena.tscn from the operator's arena-bowl
## generator (ferramentas/gerar_arena.gd, 24/11/2026), ported to typed GDScript.
## Dropped on purpose: the keyboard/mouse explorer and its camera (the game is
## controller-only; GrapplingArena owns the camera). Colours and layout follow
## the package; dimensions live in BowlGeometry and the studio is enlarged by
## BowlGeometry.STUDIO_SCALE (more seats per row and one more row).
## godot --headless --path godot -s tools/build_bowl_arena.gd

const OUTPUT_PATH: String = "res://assets/venues/bowl/bowl_arena.tscn"
## UFC BJJ bowl look (operator's reference photo of the real Bowl, 27/11/2026):
## pale aqua mat, red octagon, Fight Pass centre mark, a sponsor per ramp face,
## black-curtain studio with light columns and a UFC BJJ screen over the tunnel.
const LOGO_DIR: String = "res://assets/venues/bowl/logos/"
const MAT_CENTER: Color = Color("#c6d8d9")
const MAT_RAMP: Color = Color("#cfdfe0")
const MAT_RAMP_ALT: Color = Color("#c9dbdc")
const MAT_RIM: Color = Color("#d9e5e6")
const MAT_RING: Color = Color("#d9201f")
const RING_INNER_M: float = 3.0
const RING_WIDTH_M: float = 0.24
const CENTER_LOGO_WIDTH_M: float = 3.4
const RAMP_LOGO_FILL: float = 0.55
const MONSTER_RAMP_FILL: float = 0.92
const RAMP_LOGO_MAX_WIDTH_M: float = 3.0
## Ramp face index = normal angle / 45 deg (0 = +X, 2 = +Z camera side, 6 = -Z entrance).
const RAMP_LOGOS: PackedStringArray = [
	"hayabusa", "ufc_bjj", "monster", "fuji_mats", "hayabusa", "ufc_bjj", "anthropic", "monster"
]
## Fewer, more spaced seats (operator 27/11/2026: UFC BJJ draws a small,
## tennis-like audience): 5 seats per row, 3 rows, 0.78 m apart (was 9 x 4 at 0.44 m),
## in 7 blocks around the bowl (8 face directions minus the entrance).
## Original canvas weave; the texture averages mid grey, so the colour is doubled.
const CANVAS_WEAVE_PATH: String = "res://assets/cage/textures/mat_noize.dds"
## 1.6 rather than 2.0: at 2.0 the canvas read 190-208 (8-bit luminance, median)
## against 160-165 in the original frames (DAT/mov/mode_hlr.wmv, 29/11/2026), and the
## fighters washed out on a near-white floor.
const CANVAS_WEAVE_GAIN: float = 1.6
const CANVAS_WEAVE_STRENGTH: float = 0.45
const CANVAS_WEAVE_PER_M: float = 3.0
## Lighting (prototype values tuned against original frames; the original
## per-stage light values are not decoded).
## Neutral-warm since 06/12/2026: the shadow side of the skin in the original
## captures is warm brown, not blue (analysis/graphics_gap/README.md, item 2).
const AMBIENT_COLOR: Color = Color("#d6cdc8")
const AMBIENT_ENERGY: float = 0.3
const KEY_HEIGHT_M: float = 9.0
## A tighter cone with a soft edge pools the light on the centre and lets the
## ramps fall off, as on the original canvas (brighter centre, darker edges).
const KEY_ANGLE_DEG: float = 40.0
const KEY_ANGLE_ATTENUATION: float = 1.6
const KEY_ENERGY: float = 3.0
## The key sits off the vertical (about 25 degrees): straight overhead, the
## fighters' shadows fell under their own bodies and nothing tied them to the
## mat; the original shows a soft shadow beside the bodies in every capture
## (analysis/graphics_gap/README.md, item 1). Costs about 0.6 ms of GPU on the
## operator's Iris Xe (10.1 -> 10.7 ms, interleaved, 06/12/2026).
const KEY_OFFSET_M: Vector3 = Vector3(3.2, 0.0, 2.6)
const KEY_SHADOW_BLUR: float = 1.2
## Two low shadowless lights instead of two overhead fills: a cool kicker
## opposite the key and a weak warm fill from the front, so faces and torsos
## are lit from the side (item 2). Same light count, no measurable cost.
const KICKER_POSITION_M: Vector3 = Vector3(-5.5, 3.2, -4.5)
const KICKER_ENERGY: float = 1.8
const KICKER_COLOR: Color = Color("#dfe8ff")
const FRONT_FILL_POSITION_M: Vector3 = Vector3(-4.5, 3.0, 5.0)
const FRONT_FILL_ENERGY: float = 0.9
const FRONT_FILL_COLOR: Color = Color("#ffe9d6")
## The original's colours are fuller than ours were (red mat print, skin).
const SATURATION: float = 1.1
const SEAT_COLUMNS: int = 5
const SEAT_ROWS: int = 3
const SEAT_SPACING_M: float = 0.78
const SEAT_SECTORS: int = 8
var _root: Node3D = Node3D.new()
var _materials: Dictionary = {}
var _canvas_materials: Dictionary = {}
var _weave: ImageTexture


func _init() -> void:
	call_deferred("_build")


func _build() -> void:
	_root.name = "BowlArena"
	root.add_child(_root)
	_build_bowl(_place(Node3D.new(), _root, "Bowl"))
	_build_studio(_place(Node3D.new(), _root, "Estudio"))
	_build_lighting()
	DirAccess.make_dir_recursive_absolute(
		ProjectSettings.globalize_path(OUTPUT_PATH.get_base_dir())
	)
	var scene: PackedScene = PackedScene.new()
	var packed: Error = scene.pack(_root)
	var saved: Error = ResourceSaver.save(scene, OUTPUT_PATH) if packed == OK else packed
	print("bowl arena: %s" % ("saved " + OUTPUT_PATH if saved == OK else "failed %d" % saved))
	quit(0 if saved == OK else 1)


func _place(
	node: Node3D, parent: Node3D, node_name: String, position: Vector3 = Vector3.ZERO
) -> Node3D:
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


func _box(
	parent: Node3D, node_name: String, position: Vector3, size: Vector3, color: Color
) -> MeshInstance3D:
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
	return Vector2(
		lerpf(BowlGeometry.CENTER_APOTHEM_M, BowlGeometry.RAMP_APOTHEM_M, t),
		BowlGeometry.ramp_height(t)
	)


func _strip(surface: SurfaceTool, inner: Vector2, outer: Vector2, side: int) -> void:
	var a: Vector3 = _vertex(side, inner.x, inner.y)
	var b: Vector3 = _vertex(side + 1, inner.x, inner.y)
	var c: Vector3 = _vertex(side, outer.x, outer.y)
	var d: Vector3 = _vertex(side + 1, outer.x, outer.y)
	for point: Vector3 in [a, c, d, a, d, b]:
		surface.add_vertex(point)


func _commit(surface: SurfaceTool, mesh: ArrayMesh, color: Color) -> void:
	surface.generate_normals()
	surface.set_material(_canvas_material(color))
	surface.commit(mesh)


func _canvas_weave() -> Texture2D:
	## The DDS ships a single level: without mipmaps the weave shimmers into
	## moire at the fight camera's distance.
	if _weave != null:
		return _weave
	var source: Texture2D = load(CANVAS_WEAVE_PATH) as Texture2D
	if source == null:
		return null
	var image: Image = source.get_image()
	image.decompress()
	_soften(image, CANVAS_WEAVE_STRENGTH)
	image.generate_mipmaps()
	_weave = ImageTexture.create_from_image(image)
	return _weave


static func _soften(image: Image, strength: float) -> void:
	## Pull every texel towards mid grey: at full strength the weave read as a
	## coarse grid in close shots (Windows captures, 29/11/2026).
	for y: int in range(image.get_height()):
		for x: int in range(image.get_width()):
			var texel: Color = image.get_pixel(x, y)
			image.set_pixel(x, y, Color(0.5, 0.5, 0.5, texel.a).lerp(texel, strength))


func _canvas_material(color: Color) -> StandardMaterial3D:
	## The original octagon canvas weave (stage octagon mat_noize.dds, 128 px mid
	## grey) tiled over the mat by world position: the bowl mesh has no UVs.
	if _canvas_materials.has(color):
		return _canvas_materials[color]
	var material: StandardMaterial3D = StandardMaterial3D.new()
	_canvas_materials[color] = material
	material.albedo_color = color
	var weave: Texture2D = _canvas_weave()
	if weave == null:
		push_warning("bowl arena: missing %s; the mat stays flat" % CANVAS_WEAVE_PATH)
		return material
	material.albedo_texture = weave
	material.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC
	material.albedo_color = color * CANVAS_WEAVE_GAIN
	material.uv1_triplanar = true
	material.uv1_world_triplanar = true
	material.uv1_scale = Vector3.ONE * CANVAS_WEAVE_PER_M
	material.roughness = 0.9
	return material


func _build_bowl(parent: Node3D) -> void:
	var mesh: ArrayMesh = ArrayMesh.new()
	_add_center(mesh)
	for side: int in range(8):
		var ramp: SurfaceTool = SurfaceTool.new()
		ramp.begin(Mesh.PRIMITIVE_TRIANGLES)
		for index: int in range(BowlGeometry.RAMP_STEPS):
			_strip(ramp, _profile(index), _profile(index + 1), side)
		_commit(ramp, mesh, MAT_RAMP if side % 2 == 0 else MAT_RAMP_ALT)
	for index: int in [BowlGeometry.RAMP_STEPS, BowlGeometry.RAMP_STEPS + 1]:
		var rim: SurfaceTool = SurfaceTool.new()
		rim.begin(Mesh.PRIMITIVE_TRIANGLES)
		for side: int in range(8):
			_strip(rim, _profile(index), _profile(index + 1), side)
		_commit(rim, mesh, MAT_RIM if index == BowlGeometry.RAMP_STEPS else Color("#16171c"))
	_add_body(parent, mesh)
	_add_markings(parent)


func _add_center(mesh: ArrayMesh) -> void:
	var floor_surface: SurfaceTool = SurfaceTool.new()
	floor_surface.begin(Mesh.PRIMITIVE_TRIANGLES)
	for side: int in range(8):
		floor_surface.add_vertex(Vector3.ZERO)
		floor_surface.add_vertex(_vertex(side, BowlGeometry.CENTER_APOTHEM_M, 0.0))
		floor_surface.add_vertex(_vertex(side + 1, BowlGeometry.CENTER_APOTHEM_M, 0.0))
	_commit(floor_surface, mesh, MAT_CENTER)


func _add_body(parent: Node3D, mesh: ArrayMesh) -> void:
	var body: Node3D = _place(StaticBody3D.new(), parent, "ColisaoBowl")
	var shape: CollisionShape3D = CollisionShape3D.new()
	shape.shape = mesh.create_trimesh_shape()
	_place(shape, body, "TatameERampas")
	var visual: MeshInstance3D = MeshInstance3D.new()
	visual.mesh = mesh
	_place(visual, body, "Superficie")


func _add_markings(parent: Node3D) -> void:
	## UFC BJJ look (operator's reference photo, 27/11/2026): red octagon on the
	## centre, the UFC Fight Pass mark in the middle, a sponsor on every ramp.
	_add_octagon_ring(parent)
	_add_floor_logo(parent, "fight_pass", CENTER_LOGO_WIDTH_M)
	for face: int in range(8):
		_add_ramp_logo(parent, face, RAMP_LOGOS[face])


func _add_octagon_ring(parent: Node3D) -> void:
	var surface: SurfaceTool = SurfaceTool.new()
	surface.begin(Mesh.PRIMITIVE_TRIANGLES)
	var y: float = 0.004
	for side: int in range(8):
		_strip(surface, Vector2(RING_INNER_M, y), Vector2(RING_INNER_M + RING_WIDTH_M, y), side)
	var mesh: ArrayMesh = ArrayMesh.new()
	_commit(surface, mesh, MAT_RING)
	var ring: MeshInstance3D = MeshInstance3D.new()
	ring.mesh = mesh
	_place(ring, parent, "OctogonoVermelho")


func _logo_material(logo: String) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = load(LOGO_DIR + logo + ".png") as Texture2D
	material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	material.roughness = 0.8
	material.render_priority = 1
	material.cull_mode = BaseMaterial3D.CULL_DISABLED
	return material


func _add_floor_logo(parent: Node3D, logo: String, width: float) -> void:
	## Flat on the centre, reading from the fight camera's side (+X), as the
	## reference reads from the hard camera.
	var texture: Texture2D = load(LOGO_DIR + logo + ".png") as Texture2D
	var height: float = width * texture.get_height() / texture.get_width()
	var quad: PlaneMesh = PlaneMesh.new()
	quad.size = Vector2(width, height)
	quad.material = _logo_material(logo)
	var node: MeshInstance3D = MeshInstance3D.new()
	node.mesh = quad
	_place(node, parent, "Logo_" + logo, Vector3(0.0, 0.006, 0.0))
	node.rotation.y = PI / 2.0  # top toward -X: reads from the fight camera (+X)


func _add_ramp_logo(parent: Node3D, face: int, logo: String) -> void:
	## A logo curved over ramp `face` (normal at face x 45 deg): its bottom edge
	## toward the centre, its top toward the rim, following the ramp profile.
	var texture: Texture2D = load(LOGO_DIR + logo + ".png") as Texture2D
	var aspect: float = float(texture.get_width()) / texture.get_height()
	var angle: float = face * PI / 4.0
	var normal: Vector2 = Vector2(cos(angle), sin(angle))
	var right: Vector2 = Vector2(-normal.y, normal.x)
	# Arc length along the ramp profile, sampled finely.
	var samples: int = 64
	var apothems: PackedFloat32Array = PackedFloat32Array()
	var arcs: PackedFloat32Array = PackedFloat32Array()
	var total: float = 0.0
	for i: int in range(samples + 1):
		var a: float = lerpf(
			BowlGeometry.CENTER_APOTHEM_M, BowlGeometry.RAMP_APOTHEM_M, float(i) / samples
		)
		if i > 0:
			var prev: float = apothems[i - 1]
			total += (
				Vector2(
					a - prev,
					BowlGeometry.floor_height(normal * a) - BowlGeometry.floor_height(normal * prev)
				)
				. length()
			)
		apothems.append(a)
		arcs.append(total)
	var fill: float = MONSTER_RAMP_FILL if logo == "monster" else RAMP_LOGO_FILL
	var height: float = minf(total * fill, RAMP_LOGO_MAX_WIDTH_M / aspect)
	var width: float = height * aspect
	var start: float = (total - height) * 0.5
	var surface: SurfaceTool = SurfaceTool.new()
	surface.begin(Mesh.PRIMITIVE_TRIANGLES)
	var rows: int = 20
	var columns: int = 12
	var grid: Array = []
	for row: int in range(rows + 1):
		var arc: float = start + height * float(row) / rows
		var a: float = _apothem_at_arc(arc, apothems, arcs)
		var line: Array = []
		for column: int in range(columns + 1):
			var lateral: float = (float(column) / columns - 0.5) * width
			var xz: Vector2 = normal * a + right * lateral
			var point: Vector3 = Vector3(xz.x, BowlGeometry.floor_height(normal * a) + 0.008, xz.y)
			# Image row 0 is the logo's top: the outer (rim) edge.
			line.append([point, Vector2(float(column) / columns, 1.0 - float(row) / rows)])
		grid.append(line)
	for row: int in range(rows):
		for column: int in range(columns):
			var quad: Array = [
				grid[row][column],
				grid[row + 1][column],
				grid[row + 1][column + 1],
				grid[row][column + 1]
			]
			for index: int in [0, 2, 1, 0, 3, 2]:
				surface.set_uv(quad[index][1])
				surface.add_vertex(quad[index][0])
	surface.generate_normals()
	var mesh: ArrayMesh = surface.commit()
	mesh.surface_set_material(0, _logo_material(logo))
	var node: MeshInstance3D = MeshInstance3D.new()
	node.mesh = mesh
	_place(node, parent, "Rampa%d_%s" % [face, logo])


static func _apothem_at_arc(
	arc: float, apothems: PackedFloat32Array, arcs: PackedFloat32Array
) -> float:
	for i: int in range(1, arcs.size()):
		if arcs[i] >= arc:
			var t: float = (arc - arcs[i - 1]) / maxf(arcs[i] - arcs[i - 1], 0.0001)
			return lerpf(apothems[i - 1], apothems[i], t)
	return apothems[apothems.size() - 1]


func _build_studio(parent: Node3D) -> void:
	var k: float = BowlGeometry.STUDIO_SCALE
	var floor_body: Node3D = _place(
		StaticBody3D.new(), parent, "PisoExterno", Vector3(0, -0.47 * k, 0)
	)
	var size: Vector3 = Vector3(21.0 * k, 0.3, 20.0 * k)
	_box(floor_body, "Piso", Vector3.ZERO, size, Color("#20232b"))
	var box: BoxShape3D = BoxShape3D.new()
	box.size = size
	var shape: CollisionShape3D = CollisionShape3D.new()
	shape.shape = box
	_place(shape, floor_body, "Forma")
	_build_walls(parent)
	_build_light_columns(parent)
	_build_entrance_screen(parent)
	for sector: int in range(1, SEAT_SECTORS):
		_build_seats(parent, sector)  # sector 0 faces the walkout entrance (-Z)


func _build_walls(parent: Node3D) -> void:
	var k: float = BowlGeometry.STUDIO_SCALE
	var dark: Color = Color("#0d0d11")
	var wall: Color = Color("#141418")  # black curtains (reference photo)
	_box(
		parent, "ParedeFundoE", Vector3(-5.9, 2.55, -8.6) * k, Vector3(9.1 * k, 5.8 * k, 0.35), wall
	)
	_box(
		parent, "ParedeFundoD", Vector3(5.9, 2.55, -8.6) * k, Vector3(9.1 * k, 5.8 * k, 0.35), wall
	)
	_box(parent, "Verga", Vector3(0, 4.34, -8.6) * k, Vector3(2.72 * k, 2.24 * k, 0.35), wall)
	_box(parent, "FundoEntrada", Vector3(0, 1.4, -9.52) * k, Vector3(2.84 * k, 3.4 * k, 0.18), dark)
	for side: int in [-1, 1]:
		_box(
			parent,
			"Lateral" + str(side),
			Vector3(side * 10.3, 2.55, -0.1) * k,
			Vector3(0.35, 5.8 * k, 17 * k),
			wall
		)
		for index: int in range(4):
			var x: float = side * (1.6 + index * 2.25) * k
			_box(
				parent,
				"Painel%d_%d" % [side, index],
				Vector3(x, 2.95 * k, -8.34 * k),
				Vector3(0.17, 4.35 * k, 0.22),
				Color("#5e2732")
			)
			if index % 2 == 1:
				continue  # every other panel glows: half the lights (see _build_fill_lights)
			var light: OmniLight3D = OmniLight3D.new()
			light.light_color = Color("#fa374d")
			light.light_energy = 1.6 if index == 0 else 1.2
			light.omni_range = 4.6 * k
			_place(light, parent, "Vermelho%d_%d" % [side, index], Vector3(x, 2.15 * k, -7.97 * k))


func _build_light_columns(parent: Node3D) -> void:
	## Vertical rows of small white lights on the curtains (one MultiMesh).
	var k: float = BowlGeometry.STUDIO_SCALE
	var dot: SphereMesh = SphereMesh.new()
	dot.radius = 0.045
	dot.height = 0.09
	dot.radial_segments = 8
	dot.rings = 4
	var glow: StandardMaterial3D = StandardMaterial3D.new()
	glow.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	glow.albedo_color = Color("#f4f6ff")
	dot.material = glow
	var spots: Array[Vector3] = []
	for x: float in [-7.4, -4.4, 4.4, 7.4]:
		for row: int in range(7):
			spots.append(Vector3(x * k, (0.9 + row * 0.55) * k, -8.38 * k))
	for side: int in [-1, 1]:
		for z: float in [-5.5, -1.5, 2.5, 6.0]:
			for row: int in range(7):
				spots.append(Vector3(side * 10.08 * k, (0.9 + row * 0.55) * k, z * k))
	var multi: MultiMesh = MultiMesh.new()
	multi.transform_format = MultiMesh.TRANSFORM_3D
	multi.mesh = dot
	multi.instance_count = spots.size()
	for index: int in range(spots.size()):
		multi.set_instance_transform(index, Transform3D(Basis.IDENTITY, spots[index]))
	var node: MultiMeshInstance3D = MultiMeshInstance3D.new()
	node.multimesh = multi
	_place(node, parent, "ColunasDeLuz")


func _build_entrance_screen(parent: Node3D) -> void:
	## LED screen over the walkout tunnel with the UFC BJJ mark, red tunnel glow.
	var k: float = BowlGeometry.STUDIO_SCALE
	var screen: MeshInstance3D = _box(
		parent,
		"Telao",
		Vector3(0, 4.3, -8.38) * k,
		Vector3(2.5 * k, 1.45 * k, 0.08),
		Color("#050507")
	)
	screen.material_override = _unshaded(Color("#050507"))
	var logo: PlaneMesh = PlaneMesh.new()
	logo.orientation = PlaneMesh.FACE_Z
	var texture: Texture2D = load(LOGO_DIR + "ufc_bjj_white.png") as Texture2D
	logo.size = Vector2(2.1 * k, 2.1 * k * texture.get_height() / texture.get_width())
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = texture
	material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	material.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	logo.material = material
	var node: MeshInstance3D = MeshInstance3D.new()
	node.mesh = logo
	_place(node, parent, "TelaoLogo", Vector3(0, 4.3 * k, -8.38 * k + 0.05))
	for side: int in [-1, 1]:
		var strip: MeshInstance3D = _box(
			parent,
			"LuzTunel" + str(side),
			Vector3(side * 1.25, 1.4, -9.0) * k,
			Vector3(0.06, 3.0 * k, 0.06),
			Color("#ff2a3c")
		)
		strip.material_override = _unshaded(Color("#ff2a3c"))


func _unshaded(color: Color) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	material.albedo_color = color
	return material


func _build_seats(parent: Node3D, sector: int) -> void:
	## Seats keep human size; the studio keeps a sparse, spaced seating.
	var k: float = BowlGeometry.STUDIO_SCALE
	var columns: int = SEAT_COLUMNS
	# All around the bowl, one block facing each octagon face (operator
	# 27/11/2026); sector 0 (-Z) is left open for the entrance.
	var angle: float = -PI / 2.0 + float(sector) * TAU / float(SEAT_SECTORS)
	var radius: float = 5.48 * k
	var block: Node3D = _place(
		Node3D.new(),
		parent,
		"Setor" + str(sector),
		Vector3(cos(angle) * radius, 0, sin(angle) * radius)
	)
	block.rotation.y = -angle - PI / 2.0
	var seat: Color = Color("#323844")
	for row: int in range(SEAT_ROWS):
		var y: float = float(row) * 0.24
		var z: float = -float(row) * 0.62
		_box(
			block,
			"Degrau" + str(row),
			Vector3(0, y - 0.16, z),
			Vector3(columns * SEAT_SPACING_M + 0.1, 0.32, 0.65),
			Color("#191b23")
		)
		for column: int in range(columns):
			var x: float = (float(column) - (columns - 1) / 2.0) * SEAT_SPACING_M
			_box(
				block,
				"Assento%d_%d" % [row, column],
				Vector3(x, y + 0.25, z),
				Vector3(0.37, 0.09, 0.34),
				seat
			)
			_box(
				block,
				"Encosto%d_%d" % [row, column],
				Vector3(x, y + 0.42, z - 0.14),
				Vector3(0.37, 0.31, 0.065),
				seat
			)


func _build_lighting() -> void:
	_build_environment()
	_build_key_light()
	_build_fill_lights()


func _build_environment() -> void:
	## Dark hall, tone mapping and glare as in the original post chain
	## (DAT/shader/fxl.pac: yToneMap, yGlareEtc T_HighPass/T_Bloom; docs/render_original.md).
	var environment: Environment = Environment.new()
	environment.background_mode = Environment.BG_COLOR
	environment.background_color = Color("#05060a")
	environment.ambient_light_source = Environment.AMBIENT_SOURCE_COLOR
	environment.ambient_light_color = AMBIENT_COLOR
	environment.ambient_light_energy = AMBIENT_ENERGY
	environment.tonemap_mode = Environment.TONE_MAPPER_FILMIC
	environment.tonemap_white = 4.0
	# Glare back on: with the Mobile renderer it costs nothing measurable on the
	# operator's integrated GPU (9.7 ms with and without, 29/11/2026); it had
	# been cut under Forward+.
	environment.glow_enabled = true
	environment.glow_intensity = 0.6
	environment.glow_bloom = 0.05
	environment.glow_hdr_threshold = 1.0
	environment.adjustment_enabled = true
	environment.adjustment_contrast = 1.08
	environment.adjustment_saturation = SATURATION
	var world: WorldEnvironment = WorldEnvironment.new()
	world.environment = environment
	world.name = "Ambiente"
	_root.add_child(world)
	world.owner = _root


func _build_key_light() -> void:
	## One overhead key with a blurred shadow map: the original draws the
	## fighters' shadows on the canvas (yShadowMap, T_ShadowMapBlur*) and lights
	## the mat from above with the hall left dark (reference frames from
	## DAT/mov/mode_hlr.wmv).
	var key: SpotLight3D = SpotLight3D.new()
	key.light_color = Color("#fff4e6")
	key.light_energy = KEY_ENERGY
	key.spot_range = KEY_HEIGHT_M * 2.2
	key.spot_angle = KEY_ANGLE_DEG
	key.spot_angle_attenuation = KEY_ANGLE_ATTENUATION
	key.spot_attenuation = 0.5
	key.shadow_enabled = true
	key.shadow_blur = KEY_SHADOW_BLUR
	# No light size: it turns on the penumbra search (PCSS), the costliest part of
	# the frame on the operator's integrated GPU (29/11/2026); the blur softens.
	key.light_size = 0.0
	key.shadow_bias = 0.04
	var at: Vector3 = KEY_OFFSET_M + Vector3(0.0, KEY_HEIGHT_M, 0.0)
	_place(key, _root, "LuzPrincipal", at)
	key.basis = Basis.looking_at(-at, Vector3.UP)


func _build_fill_lights() -> void:
	## Two shadowless point lights (the original skin shader takes four:
	## g_f4PointLghPos/Col); the twelve of the first venue cost 3.4 of 14.1 ms
	## per frame on the operator's integrated GPU (29/11/2026). The node names
	## are kept from the overhead fills they replaced (06/12/2026).
	var k: float = BowlGeometry.STUDIO_SCALE
	_fill_light("LuzTatame0", KICKER_POSITION_M, KICKER_ENERGY, KICKER_COLOR, 10.2 * k)
	_fill_light(
		"LuzTatame3", FRONT_FILL_POSITION_M, FRONT_FILL_ENERGY, FRONT_FILL_COLOR, 10.2 * k
	)


func _fill_light(
	node_name: String, at: Vector3, energy: float, color: Color, range_m: float
) -> void:
	var light: OmniLight3D = OmniLight3D.new()
	light.light_color = color
	light.light_energy = energy
	light.omni_range = range_m
	_place(light, _root, node_name, at)
