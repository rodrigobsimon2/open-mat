class_name IbjjfHallDressing
extends RefCounted
## Unbranded detail of the IBJJF hall (operator 29/11/2026: "quero mais
## detalhismo"): what a convention centre and a tournament day leave around
## the mats.
## - ceiling: purlins over the trusses, two air ducts along the hall and
##   speaker clusters hanging over the mat block;
## - floor: expansion joints in the concrete and cable ramps (yellow and
##   black) where the broadcast cables cross the public walkway;
## - a fixture with a glowing lens over each mat, under its pool of light
##   (IbjjfLighting), hanging from a bar;
## - tournament clutter: athletes' gear bags by the warm-up zone, stacks of
##   spare mat panels, a water table, bins.
## Repeated pieces are MultiMeshes; nothing casts shadows (ShadowBudget).
## Example: IbjjfHallDressing.build(hall_root)

const DUCT_RADIUS_M: float = 0.45
const DUCT_ZS: PackedFloat32Array = [-19.2, 9.4]
const PURLIN_STEP_M: float = 4.0
const JOINT_STEP_M: float = 6.0
const SPEAKER_SPOTS: Array[Vector3] = [
	Vector3(-15.0, 8.3, -5.0),
	Vector3(-5.0, 8.3, -5.0),
	Vector3(5.0, 8.3, -5.0),
	Vector3(15.0, 8.3, -5.0)
]
const RAMP_XS: PackedFloat32Array = [-13.5, 13.5]
const BAG_COLORS: Array[Color] = [
	Color("#1c1d21"), Color("#243a66"), Color("#6b1f24"), Color("#2c4a36"), Color("#55585f")
]
const BAG_COUNT: int = 16
const STACK_SPOTS: Array[Vector3] = [Vector3(-16.5, 0.0, -19.6), Vector3(-17.9, 0.0, -19.6)]
const STACK_PANELS: int = 9


static func build(root: Node3D) -> void:
	_build_purlins(root)
	_build_ducts(root)
	_build_speakers(root)
	_build_joints(root)
	_build_ramps(root)
	_build_pool_fixtures(root)
	_build_bags(root)
	_build_mat_stacks(root)
	_build_water_table(root)


static func _build_purlins(root: Node3D) -> void:
	var size: Vector2 = IbjjfPavilion.HALL_MAX - IbjjfPavilion.HALL_MIN
	var center: Vector2 = (IbjjfPavilion.HALL_MAX + IbjjfPavilion.HALL_MIN) * 0.5
	var steel: StandardMaterial3D = IbjjfPavilion.material(Color("#4a4f57"), 0.6)
	var placements: Array[Transform3D] = []
	var z: float = IbjjfPavilion.HALL_MIN.y + PURLIN_STEP_M * 0.5
	while z < IbjjfPavilion.HALL_MAX.y:
		placements.append(
			Transform3D(Basis(), Vector3(center.x, IbjjfPavilion.HALL_HEIGHT_M + 1.1, z))
		)
		z += PURLIN_STEP_M
	IbjjfPavilion.multi(
		root, "Tercas", IbjjfPavilion.box_mesh(Vector3(size.x - 0.6, 0.3, 0.16), steel), placements
	)


static func _build_ducts(root: Node3D) -> void:
	## Round galvanized air ducts along the hall, with a collar every 3 m.
	var zinc: StandardMaterial3D = IbjjfPavilion.material(Color("#8f959d"), 0.35)
	zinc.metallic = 0.7
	var length: float = IbjjfPavilion.HALL_MAX.x - IbjjfPavilion.HALL_MIN.x - 4.0
	var center_x: float = (IbjjfPavilion.HALL_MAX.x + IbjjfPavilion.HALL_MIN.x) * 0.5
	var duct: CylinderMesh = CylinderMesh.new()
	duct.top_radius = DUCT_RADIUS_M
	duct.bottom_radius = DUCT_RADIUS_M
	duct.height = length
	duct.radial_segments = 14
	duct.material = zinc
	var lying: Basis = Basis(Vector3.BACK, PI * 0.5)
	var ducts: Array[Transform3D] = []
	var collars: Array[Transform3D] = []
	for z: float in DUCT_ZS:
		ducts.append(Transform3D(lying, Vector3(center_x, IbjjfPavilion.HALL_HEIGHT_M - 0.7, z)))
		var x: float = center_x - length * 0.5 + 1.5
		while x < center_x + length * 0.5:
			collars.append(Transform3D(lying, Vector3(x, IbjjfPavilion.HALL_HEIGHT_M - 0.7, z)))
			x += 3.0
	IbjjfPavilion.multi(root, "Dutos", duct, ducts)
	var collar: CylinderMesh = duct.duplicate() as CylinderMesh
	collar.top_radius = DUCT_RADIUS_M + 0.03
	collar.bottom_radius = DUCT_RADIUS_M + 0.03
	collar.height = 0.08
	IbjjfPavilion.multi(root, "DutoColares", collar, collars)


static func _build_speakers(root: Node3D) -> void:
	var black: StandardMaterial3D = IbjjfPavilion.material(Color("#141518"), 0.7)
	var cabinets: Array[Transform3D] = []
	var cables: Array[Transform3D] = []
	for spot: Vector3 in SPEAKER_SPOTS:
		cabinets.append(Transform3D(Basis(Vector3.RIGHT, 0.25), spot))
		var drop: float = IbjjfPavilion.HALL_HEIGHT_M - spot.y
		cables.append(
			Transform3D(
				Basis().scaled(Vector3(1.0, drop, 1.0)), spot + Vector3(0.0, drop * 0.5 + 0.3, 0.0)
			)
		)
	IbjjfPavilion.multi(
		root, "CaixasSom", IbjjfPavilion.box_mesh(Vector3(0.9, 0.6, 0.5), black), cabinets
	)
	IbjjfPavilion.multi(
		root, "CaixasSomCabos", IbjjfPavilion.box_mesh(Vector3(0.02, 1.0, 0.02), black), cables
	)


static func joint_lines() -> Array[Transform3D]:
	## Expansion joints across each floor strip, every JOINT_STEP_M along its
	## long side; the basis scales a 1 m line to the strip's short side.
	var lines: Array[Transform3D] = []
	var y: float = -IbjjfPavilion.MAT_THICKNESS_M + 0.002
	for strip: Rect2 in IbjjfPavilion.floor_strips():
		var along_x: bool = strip.size.x >= strip.size.y
		var long_side: float = strip.size.x if along_x else strip.size.y
		var steps: int = int(long_side / JOINT_STEP_M)
		for step: int in range(1, steps + 1):
			var offset: float = step * long_side / float(steps + 1)
			var at: Vector2 = (
				strip.position
				+ (
					Vector2(offset, strip.size.y * 0.5)
					if along_x
					else Vector2(strip.size.x * 0.5, offset)
				)
			)
			var stretch: Vector3 = (
				Vector3(1.0, 1.0, strip.size.y) if along_x else Vector3(strip.size.x, 1.0, 1.0)
			)
			lines.append(Transform3D(Basis().scaled(stretch), Vector3(at.x, y, at.y)))
	return lines


static func _build_joints(root: Node3D) -> void:
	var dark: StandardMaterial3D = IbjjfPavilion.material(
		IbjjfPavilion.CONCRETE.darkened(0.45), 0.9
	)
	var line: PlaneMesh = PlaneMesh.new()
	line.size = Vector2(1.0, 1.0)
	line.material = dark
	var placements: Array[Transform3D] = []
	for joint: Transform3D in joint_lines():
		var thin: Vector3 = joint.basis.get_scale()
		thin = Vector3(0.02, 1.0, thin.z) if thin.z > thin.x else Vector3(thin.x, 1.0, 0.02)
		placements.append(Transform3D(Basis().scaled(thin), joint.origin))
	IbjjfPavilion.multi(root, "JuntasPiso", line, placements)


static func _build_ramps(root: Node3D) -> void:
	## Cable protectors across the front walkway: black ramp, yellow lid.
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var length: float = (
		IbjjfPavilionProps.METAL_BARRICADE_Z - IbjjfPavilionProps.FRONT_BARRICADE_Z - 0.4
	)
	var z: float = (
		(IbjjfPavilionProps.METAL_BARRICADE_Z + IbjjfPavilionProps.FRONT_BARRICADE_Z) * 0.5
	)
	var bases: Array[Transform3D] = []
	var lids: Array[Transform3D] = []
	for x: float in RAMP_XS:
		bases.append(Transform3D(Basis(), Vector3(x, floor_y + 0.025, z)))
		lids.append(Transform3D(Basis(), Vector3(x, floor_y + 0.055, z)))
	IbjjfPavilion.multi(
		root,
		"RampasCabo",
		IbjjfPavilion.box_mesh(
			Vector3(0.5, 0.05, length), IbjjfPavilion.material(Color("#17181b"), 0.8)
		),
		bases
	)
	IbjjfPavilion.multi(
		root,
		"RampasCaboTampa",
		IbjjfPavilion.box_mesh(
			Vector3(0.22, 0.02, length), IbjjfPavilion.material(IbjjfPavilion.YELLOW, 0.6)
		),
		lids
	)


static func _build_pool_fixtures(root: Node3D) -> void:
	## The lamp that "makes" each mat's pool: a bar, a housing and a lit lens.
	var black: StandardMaterial3D = IbjjfPavilion.material(Color("#141518"), 0.5)
	var bars: Array[Transform3D] = []
	var housings: Array[Transform3D] = []
	var lenses: Array[Transform3D] = []
	for center: Vector2 in IbjjfLighting.pool_centers():
		var at: Vector3 = Vector3(center.x, IbjjfLighting.POOL_HEIGHT_M, center.y)
		var drop: float = IbjjfPavilion.HALL_HEIGHT_M - at.y
		bars.append(
			Transform3D(
				Basis().scaled(Vector3(1.0, drop, 1.0)), at + Vector3(0.0, drop * 0.5 + 0.2, 0.0)
			)
		)
		housings.append(Transform3D(Basis(), at))
		lenses.append(Transform3D(Basis(), at + Vector3(0.0, -0.21, 0.0)))
	IbjjfPavilion.multi(
		root, "PocaHastes", IbjjfPavilion.box_mesh(Vector3(0.05, 1.0, 0.05), black), bars
	)
	IbjjfPavilion.multi(
		root, "PocaRefletores", IbjjfPavilion.box_mesh(Vector3(0.5, 0.4, 0.5), black), housings
	)
	var glow: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 1.0)
	glow.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	glow.albedo_color = Color(2.4, 2.25, 2.0)
	IbjjfPavilion.multi(
		root, "PocaLentes", IbjjfPavilion.box_mesh(Vector3(0.38, 0.02, 0.38), glow), lenses
	)


static func bag_spots() -> Array[Transform3D]:
	## Gear bags dropped along the inside of the warm-up partitions (back row).
	var spots: Array[Transform3D] = []
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	for index: int in range(BAG_COUNT):
		var x: float = -13.6 + index * 1.13 + 0.3 * sin(index * 2.4)
		var z: float = -19.9 + 0.25 * cos(index * 1.7)
		spots.append(Transform3D(Basis(Vector3.UP, index * 0.9), Vector3(x, floor_y + 0.15, z)))
	return spots


static func _build_bags(root: Node3D) -> void:
	var cloth: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 0.9)
	cloth.vertex_color_use_as_albedo = true
	var spots: Array[Transform3D] = bag_spots()
	var bags: MultiMeshInstance3D = IbjjfPavilion.multi(
		root, "Mochilas", IbjjfPavilion.box_mesh(Vector3(0.62, 0.3, 0.3), cloth), []
	)
	bags.multimesh.use_colors = true
	bags.multimesh.instance_count = spots.size()
	for index: int in range(spots.size()):
		bags.multimesh.set_instance_transform(index, spots[index])
		bags.multimesh.set_instance_color(index, BAG_COLORS[index % BAG_COLORS.size()])


static func _build_mat_stacks(root: Node3D) -> void:
	## Spare 1 x 2 m panels piled against the back wall, blue and yellow.
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var panel: BoxMesh = IbjjfPavilion.box_mesh(
		Vector3(1.0, 0.04, 2.0), IbjjfTatamiSurface.material()
	)
	var stack: MultiMeshInstance3D = IbjjfPavilion.multi(root, "PilhaTatames", panel, [])
	stack.multimesh.use_colors = true
	stack.multimesh.instance_count = STACK_SPOTS.size() * STACK_PANELS
	for index: int in range(stack.multimesh.instance_count):
		var base: Vector3 = STACK_SPOTS[index / STACK_PANELS]
		var level: int = index % STACK_PANELS
		var skew: Vector3 = Vector3(0.015 * sin(index * 3.1), 0.0, 0.02 * cos(index * 2.3))
		stack.multimesh.set_instance_transform(
			index,
			Transform3D(Basis(), base + skew + Vector3(0.0, floor_y + 0.02 + level * 0.041, 0.0))
		)
		var yellow: bool = (index / STACK_PANELS + level / 3) % 2 == 1
		stack.multimesh.set_instance_color(
			index, IbjjfPavilion.YELLOW if yellow else IbjjfPavilion.ROYAL_BLUE
		)


static func _build_water_table(root: Node3D) -> void:
	## Folding table with water jugs between the bullpen and the tents.
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var holder: Node3D = Node3D.new()
	holder.name = "MesaAgua"
	holder.position = Vector3(6.0, floor_y, -19.6)
	root.add_child(holder)
	IbjjfPavilion.box(
		holder,
		"Tampo",
		Vector3(0.0, 0.74, 0.0),
		Vector3(1.8, 0.04, 0.75),
		IbjjfPavilion.material(Color("#d9dce1"), 0.6)
	)
	var legs: Array[Transform3D] = []
	for corner: Vector2 in [
		Vector2(-0.8, -0.3), Vector2(0.8, -0.3), Vector2(-0.8, 0.3), Vector2(0.8, 0.3)
	]:
		legs.append(Transform3D(Basis(), Vector3(corner.x, 0.36, corner.y)))
	IbjjfPavilion.multi(
		holder,
		"Pernas",
		IbjjfPavilion.box_mesh(
			Vector3(0.03, 0.72, 0.03), IbjjfPavilion.material(Color("#2a2c30"), 0.5)
		),
		legs
	)
	var jug: CylinderMesh = CylinderMesh.new()
	jug.top_radius = 0.12
	jug.bottom_radius = 0.14
	jug.height = 0.42
	jug.radial_segments = 10
	jug.material = IbjjfPavilion.material(Color("#7fb6e8"), 0.25)
	var jugs: Array[Transform3D] = []
	for x: float in [-0.6, -0.2, 0.2, 0.6]:
		jugs.append(Transform3D(Basis(), Vector3(x, 0.97, 0.0)))
	IbjjfPavilion.multi(holder, "Galoes", jug, jugs)
