extends RefCounted
## Small equipment placed in desk coordinates. Origin is the tabletop centre.


static func scoring_kit(parent: Node3D, tabletop: Transform3D, height: float) -> Node3D:
	var kit: Node3D = Node3D.new()
	kit.name = "ScoringKit"
	parent.add_child(kit, true)
	kit.transform = tabletop
	var rubber: Material = IbjjfPavilion.material(Color("#24272a"), 0.78)
	var paper: Material = IbjjfPavilion.material(Color("#e3e0d2"), 0.94)
	var steel: Material = IbjjfPavilion.material(Color("#969b9b"), 0.34)
	IbjjfPavilion.box(
		kit, "Clipboard", Vector3(-0.53, 0.008, 0.02), Vector3(0.24, 0.016, 0.32), rubber
	)
	IbjjfPavilion.box(
		kit, "ScoreSheet", Vector3(-0.53, 0.018, 0.02), Vector3(0.215, 0.004, 0.29), paper
	)
	IbjjfPavilion.box(
		kit, "SpringClip", Vector3(-0.53, 0.024, -0.107), Vector3(0.09, 0.012, 0.024), steel
	)
	IbjjfPavilion.box(kit, "Pen", Vector3(-0.36, 0.005, 0.05), Vector3(0.009, 0.01, 0.14), rubber)
	IbjjfPavilion.box(
		kit, "TimingConsole", Vector3(0.47, 0.034, 0.04), Vector3(0.24, 0.068, 0.17), rubber
	)
	for button: int in range(3):
		var cap: Vector3 = Vector3(0.40 + button * 0.07, 0.072, 0.075)
		IbjjfPavilion.box(kit, "TimingKey%d" % button, cap, Vector3(0.043, 0.012, 0.036), steel)
	_cable_run(kit, height, rubber)
	return kit


## Fixed floor mounts under a bank of chairs. Example: seat_mounts(stand, pans).
static func seat_mounts(parent: Node3D, pans: Array[Transform3D]) -> void:
	var feet: Array[Transform3D] = []
	var uprights: Array[Transform3D] = []
	for pan: Transform3D in pans:
		feet.append(pan.translated_local(Vector3.DOWN * 0.37))
		uprights.append(pan.translated_local(Vector3.DOWN * 0.20))
	var steel: Material = IbjjfPavilion.material(Color("#55595b"), 0.48)
	IbjjfPavilion.multi(
		parent, "SeatBaseplates", IbjjfPavilion.box_mesh(Vector3(0.34, 0.035, 0.22), steel), feet
	)
	IbjjfPavilion.multi(
		parent, "SeatMounts", IbjjfPavilion.box_mesh(Vector3(0.10, 0.34, 0.09), steel), uprights
	)


static func _cable_run(desk: Node3D, height: float, rubber: Material) -> void:
	var ground: float = -height + 0.011
	var curve: Curve3D = Curve3D.new()
	for point: Vector3 in [
		Vector3(0.48, 0.027, -0.05),
		Vector3(0.51, 0.016, -0.35),
		Vector3(0.58, -0.06, -0.48),
		Vector3(0.64, ground + 0.11, -0.48),
		Vector3(0.75, ground, -0.55),
		Vector3(1.02, ground, -0.63),
		Vector3(1.30, ground, -0.58),
		Vector3(1.52, ground, -0.62)
	]:
		curve.add_point(point)
	curve.bake_interval = 0.075
	for index: int in range(1, curve.point_count - 1):
		var incoming: Vector3 = (
			curve.get_point_position(index) - curve.get_point_position(index - 1)
		)
		var outgoing: Vector3 = (
			curve.get_point_position(index + 1) - curve.get_point_position(index)
		)
		var handle: Vector3 = (
			(incoming.normalized() + outgoing.normalized()).normalized()
			* minf(incoming.length(), outgoing.length())
			* 0.18
		)
		curve.set_point_in(index, -handle)
		curve.set_point_out(index, handle)
	var points: PackedVector3Array = curve.get_baked_points()
	var sleeves: Array[Transform3D] = []
	for index: int in range(points.size() - 1):
		var start: Vector3 = points[index]
		var end: Vector3 = points[index + 1]
		var axis: Vector3 = end - start
		var rotation: Basis = Basis(Quaternion(Vector3.UP, axis.normalized()))
		sleeves.append(
			Transform3D(
				rotation.scaled_local(Vector3(1, axis.length() + 0.006, 1)), (start + end) * 0.5
			)
		)
		# The power lead follows the signal cable into the same junction.
		sleeves.append(sleeves.back().translated(Vector3(0.026, 0, 0.018)))
	var sheath: CylinderMesh = CylinderMesh.new()
	sheath.top_radius = 0.009
	sheath.bottom_radius = 0.009
	sheath.height = 1.0
	sheath.radial_segments = 8
	sheath.rings = 0
	sheath.material = rubber
	IbjjfPavilion.multi(desk, "TimingCable", sheath, sleeves)
	IbjjfPavilion.box(
		desk,
		"FloorJunction",
		Vector3(1.55, ground + 0.024, -0.62),
		Vector3(0.16, 0.065, 0.10),
		rubber
	)


## A pair of observers at the front of a team canopy, facing the nearest mat.
## Example: observer_bench(props, tent_center, mat_center).
static func observer_bench(parent: Node3D, center: Vector3, target: Vector2) -> void:
	var bench: Node3D = Node3D.new()
	bench.name = "TeamBench"
	parent.add_child(bench, true)
	bench.position = center
	var toward: Vector2 = target - Vector2(center.x, center.z)
	bench.rotation.y = atan2(toward.x, toward.y)
	var shell: Material = IbjjfPavilion.material(Color("#34383b"), 0.76)
	for side: int in [-1, 1]:
		# Operator 09/12/2026: the two coaches on 0.72 m centres passed
		# through each other; CornerCoaches.MIN_SPACING_M apart.
		var x: float = side * 0.6
		var pan: MeshInstance3D = IbjjfPavilion.box(
			bench,
			"AssentoFixoEquipe%d" % side,
			Vector3(x, 0.42, 0),
			Vector3(0.49, 0.09, 0.46),
			shell
		)
		pan.set_meta("face", target)
		IbjjfPavilion.box(
			bench, "BenchBack", Vector3(x, 0.66, -0.20), Vector3(0.49, 0.39, 0.06), shell
		)
		IbjjfPavilion.box(bench, "BenchFoot", Vector3(x, 0.19, 0), Vector3(0.10, 0.38, 0.30), shell)
