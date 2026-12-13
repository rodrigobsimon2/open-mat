class_name IbjjfPavilion
extends RefCounted
## IBJJF convention hall blockout (operator spec "planta_e_blockout_3d_arena_ibjjf"
## with the 2D plan and the 3D cutaway, 29/11/2026), built at run time from
## primitives so the repository carries no generated scene:
## - hall 60 x 32 m (x long, z across), 9.5 m to the trusses, polished concrete
##   (#B8BDC4) and two-tone walls (darker band up to 3.2 m), pillars every 8 m;
## - 10 mats in two rows of five (MAT 01-05 at the back, MAT 06-10 at the front),
##   each a 10 m module: 7 x 7 royal-blue (#1E50A2) combat area inside a 1 m
##   yellow (#FACC15) band, blue safety margin between mats; 1 m tatami tiles;
## - origin (0, 0, 0) at the centre of MAT 08 (front row, middle), the mat the
##   game plays on; the other nine are background (no logic moves);
## - props (IbjjfPavilionProps), the coaches' technical and media corridor
##   (IbjjfTechnicalArea), per-mat prints, monitors and the main mat's light rig
##   (IbjjfMatDetails), LED rows on the trusses (5500 K) and the
##   event lighting (IbjjfLighting: dark hall, key spot on the main mat).
## The hall is 1 m longer than 60 m (tables 4.5 m on the left, walkway 5.5 m
## on the right) so the scoring tables and the barricade walkway both fit.
## Example: var hall: Node3D = IbjjfPavilion.build()

const MAT_TOP_Y: float = 0.0
const MAT_THICKNESS_M: float = 0.05
const MODULE_M: float = 10.0
const COMBAT_HALF_M: float = 3.5
const BAND_M: float = 1.0
## Outer edge of the yellow band (4.5 m from the centre).
const PLAY_HALF_M: float = COMBAT_HALF_M + BAND_M
const MAT_COLUMNS: PackedFloat32Array = [-20.0, -10.0, 0.0, 10.0, 20.0]
const MAT_ROWS: PackedFloat32Array = [-10.0, 0.0]
const BLOCK_MIN: Vector2 = Vector2(-25.0, -15.0)
const BLOCK_MAX: Vector2 = Vector2(25.0, 5.0)
const HALL_MIN: Vector2 = Vector2(-29.5, -21.0)
const HALL_MAX: Vector2 = Vector2(30.5, 11.0)
const HALL_HEIGHT_M: float = 9.5
const WALL_BAND_M: float = 3.2
const PILLAR_STEP_M: float = 8.0
const ROYAL_BLUE: Color = Color("#1e50a2")
const YELLOW: Color = Color("#facc15")
const CONCRETE: Color = Color("#b8bdc4")
const WALL_LOW: Color = Color("#5d626b")
const WALL_HIGH: Color = Color("#8c919a")
const DEFAULT_EVENT_TITLE: String = "IBJJF NO-GI CHAMPIONSHIP"
const LED_COLOR: Color = Color(1.0, 0.97, 0.92)  # ~5500 K


static func build(event_title: String = DEFAULT_EVENT_TITLE, event_art: String = "") -> Node3D:
	var root: Node3D = Node3D.new()
	root.name = "IbjjfPavilion"
	_build_floor(root)
	_build_mats(root)
	_build_walls(root)
	_build_ceiling(root)
	IbjjfPavilionProps.build(root)
	IbjjfTechnicalArea.build(root)
	IbjjfHallSignage.build(root, event_title, event_art)
	IbjjfHallDressing.build(root)
	IbjjfMatDetails.build(root)
	IbjjfLighting.build(root)
	return root


static func material(color: Color, roughness: float = 0.8) -> StandardMaterial3D:
	var result: StandardMaterial3D = StandardMaterial3D.new()
	result.albedo_color = color
	result.roughness = roughness
	return result


static func box(
	parent: Node3D, node_name: String, center: Vector3, size: Vector3, surface: Material
) -> MeshInstance3D:
	var mesh: BoxMesh = BoxMesh.new()
	mesh.size = size
	mesh.material = surface
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.name = node_name
	instance.mesh = mesh
	instance.position = center
	parent.add_child(instance)
	return instance


static func plane(
	parent: Node3D, node_name: String, center: Vector3, size: Vector2, surface: Material
) -> MeshInstance3D:
	var mesh: PlaneMesh = PlaneMesh.new()
	mesh.size = size
	mesh.material = surface
	var instance: MeshInstance3D = MeshInstance3D.new()
	instance.name = node_name
	instance.mesh = mesh
	instance.position = center
	parent.add_child(instance)
	return instance


const PLACEMENTS_META: StringName = &"placements"


static func multi(
	parent: Node3D, node_name: String, mesh: Mesh, placements: Array[Transform3D]
) -> MultiMeshInstance3D:
	## One draw call for many copies (barricades, chairs, lights, pillars).
	var batch: MultiMesh = MultiMesh.new()
	batch.transform_format = MultiMesh.TRANSFORM_3D
	batch.mesh = mesh
	batch.instance_count = placements.size()
	for index: int in range(placements.size()):
		batch.set_instance_transform(index, placements[index])
	var instance: MultiMeshInstance3D = MultiMeshInstance3D.new()
	instance.name = node_name
	instance.multimesh = batch
	# Headless servers drop MultiMesh instance data; layout tests read this copy.
	instance.set_meta(PLACEMENTS_META, placements)
	parent.add_child(instance)
	return instance


static func box_mesh(size: Vector3, surface: Material) -> BoxMesh:
	var mesh: BoxMesh = BoxMesh.new()
	mesh.size = size
	mesh.material = surface
	return mesh


static func _build_floor(root: Node3D) -> void:
	## Polished concrete around the mat block, in four strips (front, back,
	## left, right): each strip is lit by the few spots above it (the Mobile
	## renderer caps the lights per mesh, IbjjfLighting).
	var concrete: StandardMaterial3D = material(CONCRETE, 0.5)
	concrete.metallic_specular = 0.6
	var strips: Array[Rect2] = floor_strips()
	for index: int in range(strips.size()):
		var strip: Rect2 = strips[index]
		var center: Vector2 = strip.get_center()
		plane(root, "Piso%d" % index, Vector3(center.x, -MAT_THICKNESS_M, center.y), strip.size, concrete)


static func floor_strips() -> Array[Rect2]:
	## The hall floor minus the mat block (x, z rectangles).
	var mats: Rect2 = Rect2(IbjjfMatPanels.GRID_MIN, Vector2(IbjjfMatPanels.GRID_COLUMNS, IbjjfMatPanels.GRID_ROWS))
	var hall: Rect2 = Rect2(HALL_MIN, HALL_MAX - HALL_MIN)
	return [
		Rect2(hall.position, Vector2(hall.size.x, mats.position.y - hall.position.y)),
		Rect2(Vector2(hall.position.x, mats.end.y), Vector2(hall.size.x, hall.end.y - mats.end.y)),
		Rect2(Vector2(hall.position.x, mats.position.y), Vector2(mats.position.x - hall.position.x, mats.size.y)),
		Rect2(Vector2(mats.end.x, mats.position.y), Vector2(hall.end.x - mats.end.x, mats.size.y)),
	]


static func _build_mats(root: Node3D) -> void:
	## Dark underlay (what shows in the seams) and skirt; the mat itself is
	## IbjjfMatPanels: 1 x 2 m panels with chamfered edges, coloured per cell.
	var size: Vector2 = Vector2(IbjjfMatPanels.GRID_COLUMNS, IbjjfMatPanels.GRID_ROWS)
	var center: Vector2 = IbjjfMatPanels.GRID_MIN + size * 0.5
	var underlay: StandardMaterial3D = material(ROYAL_BLUE.darkened(0.75), 0.9)
	box(
		root,
		"TatameBorda",
		Vector3(center.x, MAT_TOP_Y - MAT_THICKNESS_M * 0.5 - IbjjfMatPanels.BEVEL_M, center.y),
		Vector3(size.x + 0.02, MAT_THICKNESS_M, size.y + 0.02),
		underlay
	)
	IbjjfMatPanels.build(root)


static func _build_walls(root: Node3D) -> void:
	var low: StandardMaterial3D = material(WALL_LOW, 0.9)
	var high: StandardMaterial3D = material(WALL_HIGH, 0.9)
	var size: Vector2 = HALL_MAX - HALL_MIN
	var center: Vector2 = (HALL_MAX + HALL_MIN) * 0.5
	var walls: Array = [
		[Vector3(center.x, 0.0, HALL_MIN.y), Vector3(size.x, 0.0, 0.3)],
		[Vector3(center.x, 0.0, HALL_MAX.y), Vector3(size.x, 0.0, 0.3)],
		[Vector3(HALL_MIN.x, 0.0, center.y), Vector3(0.3, 0.0, size.y)],
		[Vector3(HALL_MAX.x, 0.0, center.y), Vector3(0.3, 0.0, size.y)],
	]
	for index: int in range(walls.size()):
		var at: Vector3 = walls[index][0]
		var extent: Vector3 = walls[index][1]
		var upper: float = HALL_HEIGHT_M - WALL_BAND_M
		box(root, "ParedeBaixa%d" % index, at + Vector3(0, WALL_BAND_M * 0.5, 0), extent + Vector3(0, WALL_BAND_M, 0), low)
		box(root, "ParedeAlta%d" % index, at + Vector3(0, WALL_BAND_M + upper * 0.5, 0), extent + Vector3(0, upper, 0), high)
	_build_pillars(root, high)


static func _build_pillars(root: Node3D, surface: Material) -> void:
	var pillar: BoxMesh = box_mesh(Vector3(0.6, HALL_HEIGHT_M, 0.5), surface)
	var placements: Array[Transform3D] = []
	var x: float = HALL_MIN.x + PILLAR_STEP_M * 0.5
	while x < HALL_MAX.x:
		for z: float in [HALL_MIN.y + 0.35, HALL_MAX.y - 0.35]:
			placements.append(Transform3D(Basis(), Vector3(x, HALL_HEIGHT_M * 0.5, z)))
		x += PILLAR_STEP_M
	multi(root, "Pilares", pillar, placements)


static func _build_ceiling(root: Node3D) -> void:
	## Dark roof, steel trusses every 8 m across the hall and LED rows under them.
	var size: Vector2 = HALL_MAX - HALL_MIN
	var center: Vector2 = (HALL_MAX + HALL_MIN) * 0.5
	var roof: StandardMaterial3D = material(Color("#3a3e45"), 1.0)
	box(root, "Teto", Vector3(center.x, HALL_HEIGHT_M + 1.6, center.y), Vector3(size.x, 0.2, size.y), roof)
	var steel: StandardMaterial3D = material(Color("#7d838c"), 0.45)
	steel.metallic = 0.6
	var truss: BoxMesh = box_mesh(Vector3(0.4, 0.9, size.y - 0.6), steel)
	var beams: Array[Transform3D] = []
	var leds: Array[Transform3D] = []
	var x: float = HALL_MIN.x + PILLAR_STEP_M * 0.5
	while x < HALL_MAX.x:
		beams.append(Transform3D(Basis(), Vector3(x, HALL_HEIGHT_M + 0.45, center.y)))
		var z: float = HALL_MIN.y + 3.0
		while z < HALL_MAX.y - 2.0:
			leds.append(Transform3D(Basis(), Vector3(x, HALL_HEIGHT_M - 0.15, z)))
			z += 4.0
		x += PILLAR_STEP_M
	multi(root, "Trelicas", truss, beams)
	var glow: StandardMaterial3D = material(LED_COLOR, 1.0)
	glow.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	glow.albedo_color = LED_COLOR * 1.6
	multi(root, "Luminarias", box_mesh(Vector3(1.2, 0.12, 0.6), glow), leds)
