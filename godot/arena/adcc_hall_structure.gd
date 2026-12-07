class_name AdccHallStructure
extends RefCounted
## The blue rink wall, two tiers of stands, access stairs and exposed roof.

const BLUE: Color = Color("#1b3b8c")
const RED: Color = Color("#c81e2b")
const UPPER: Color = Color("#aeb4bc")
const YELLOW: Color = Color("#eab308")
const RINK: PackedVector2Array = [
	Vector2(-4, 36),
	Vector2(-17, 36),
	Vector2(-23, 30),
	Vector2(-23, -30),
	Vector2(-17, -36),
	Vector2(17, -36),
	Vector2(23, -30),
	Vector2(23, 30),
	Vector2(17, 36),
	Vector2(4, 36)
]


static func build(root: Node3D) -> void:
	_perimeter(root)
	_bleachers(root)
	_roof(root)
	AdccHallFacade.build(root)


static func _perimeter(root: Node3D) -> void:
	var group: Node3D = AdccArenaVenue.section(root, "Perimeter_BlueWall")
	var paint: StandardMaterial3D = IbjjfPavilion.material(BLUE, 0.45)
	paint.metallic = 0.05
	var rail: StandardMaterial3D = IbjjfPavilion.material(Color("#76828c"), 0.32)
	rail.metallic = 0.6
	for index: int in range(1, RINK.size()):
		beam(group, "Wall", RINK[index - 1], RINK[index], 0.525, 1.15, 0.29, paint)
		beam(group, "Handrail", RINK[index - 1], RINK[index], 1.15, 0.065, 0.12, rail)


static func beam(
	parent: Node3D,
	label: String,
	start: Vector2,
	end: Vector2,
	height: float,
	thickness: float,
	depth: float,
	material: Material
) -> void:
	var center: Vector2 = start.lerp(end, 0.5)
	var direction: Vector2 = end - start
	var part: MeshInstance3D = IbjjfPavilion.box(
		parent,
		label,
		Vector3(center.x, height, center.y),
		Vector3(direction.length() + 0.04, thickness, depth),
		material
	)
	part.rotation.y = -direction.angle()


static func _bleachers(root: Node3D) -> void:
	var lower: Node3D = AdccArenaVenue.section(root, "Bleachers_Lower_Structure")
	var upper: Node3D = AdccArenaVenue.section(root, "Bleachers_Upper_Concrete")
	var material: StandardMaterial3D = IbjjfPavilion.material(UPPER, 0.85)
	var stripes: StandardMaterial3D = IbjjfPavilion.material(YELLOW, 0.74)
	for side: float in [-1.0, 1.0]:
		_tier(lower, side, 8, 23.0, 0.0, 0.74, 0.36, material, stripes)
		_tier(upper, side, 12, 29.9, 3.29, 0.87, 0.54, material, stripes)
	for side: float in [-1.0, 1.0]:
		AdccGrandstand.sector(lower, side, 8, 23.0, 0.0, 0.74, 0.36)
		AdccGrandstand.sector(upper, side, 12, 29.9, 3.29, 0.87, 0.54)
		AdccGrandstand.sector(root, side, 3, 17.8, -0.05, 0.91, 0.0)


static func _tier(
	root: Node3D,
	side: float,
	rows: int,
	start: float,
	base: float,
	run: float,
	rise: float,
	material: Material,
	stripes: Material
) -> void:
	var stairs: Array[Transform3D] = []
	for row: int in range(rows):
		var level: float = base + (row + 1) * rise
		var x: float = side * (start + (row + 0.5) * run)
		IbjjfPavilion.box(
			root,
			"Terrace",
			Vector3(x, level - rise * 0.51, 0),
			Vector3(run + 0.025, rise, 66),
			material
		)
		for aisle: float in [-23.0, -11.5, 0.0, 11.5, 23.0]:
			stairs.append(Transform3D(Basis.IDENTITY, Vector3(x, level + 0.012, aisle)))
	IbjjfPavilion.multi(
		root,
		"YellowAccessSteps",
		IbjjfPavilion.box_mesh(Vector3(run * 0.98, 0.035, 1.32), stripes),
		stairs
	)


static func _roof(root: Node3D) -> void:
	var ceiling: Node3D = AdccArenaVenue.section(root, "Roof_Trusses")
	var concrete: StandardMaterial3D = IbjjfPavilion.material(Color("#747f8a"), 0.88)
	var steel: StandardMaterial3D = IbjjfPavilion.material(Color("#323d47"), 0.55)
	# The directional key represents indoor fixtures below this opaque roof.
	var slab: MeshInstance3D = IbjjfPavilion.box(
		ceiling, "Ceiling", Vector3(0, 17.8, 0), Vector3(86, 0.42, 80), concrete
	)
	slab.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF
	for side: float in [-1.0, 1.0]:
		IbjjfPavilion.box(
			ceiling, "SideWall", Vector3(side * 42.5, 9, 0), Vector3(0.42, 18, 80), concrete
		)
		IbjjfPavilion.box(
			ceiling, "EndWall", Vector3(0, 9, side * 39), Vector3(85, 18, 0.42), concrete
		)
	var braces: Array[Transform3D] = []
	for z: float in [-34., -25., -16., -7., 2., 11., 20., 29., 38.]:
		_truss(ceiling, z, steel, braces)
	IbjjfPavilion.multi(
		ceiling, "TrussBraces_MM", IbjjfPavilion.box_mesh(Vector3(4.37, 0.115, 0.12), steel), braces
	)
	var purlins: Array[Transform3D] = []
	for x: int in range(-40, 41, 4):
		purlins.append(Transform3D(Basis.IDENTITY, Vector3(x, 17.45, 0)))
	IbjjfPavilion.multi(
		ceiling, "RoofPurlins", IbjjfPavilion.box_mesh(Vector3(0.10, 0.22, 79), steel), purlins
	)


static func _truss(ceiling: Node3D, z: float, steel: Material, braces: Array[Transform3D]) -> void:
	IbjjfPavilion.box(ceiling, "LowerChord", Vector3(0, 16.12, z), Vector3(85, 0.14, 0.16), steel)
	IbjjfPavilion.box(ceiling, "UpperChord", Vector3(0, 17.32, z), Vector3(85, 0.14, 0.16), steel)
	for index: int in range(-10, 10):
		var tilt: float = 0.28 if index % 2 == 0 else -0.28
		braces.append(Transform3D(Basis(Vector3.BACK, tilt), Vector3(index * 4.2 + 2.1, 16.72, z)))
