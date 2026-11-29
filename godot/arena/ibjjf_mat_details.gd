class_name IbjjfMatDetails
extends RefCounted
## What makes each of the ten IBJJF mats a competition area (operator
## 29/11/2026: "todo tatame tem que ter a logo da zebra e da ibjjf numa ponta",
## "quero mais detalhes"):
## - the Zebra mark printed small in white in the two front corners of the
##   combat area, and the mat number on the front margin;
## - a scoreboard monitor on a pole at a back corner, facing the mat;
## - two coach chairs at the front corners of the mats with a bout on
##   (seats "AssentoFixo*": Crowd always fills them, facing their mat);
## - over the main mat (MAT 08) a square light truss with spot fixtures,
##   and a broadcast camera on a tripod at its front-left corner.
## Repeated pieces are MultiMeshes; nothing here casts shadows.
## Example: IbjjfMatDetails.build(hall_root)

## Largest print (width, depth) and its clearance from the yellow band.
const LOGO_BOX_M: Vector2 = Vector2(1.0, 0.7)
const LOGO_CLEARANCE_M: float = 0.3
const MAT_NAMES: Array = [
	["MAT 01", "MAT 02", "MAT 03", "MAT 04", "MAT 05"],
	["MAT 06", "MAT 07", "MAT 08", "MAT 09", "MAT 10"]
]
const CORNER_M: float = IbjjfPavilion.PLAY_HALF_M + 0.25
const MONITOR_HEIGHT_M: float = 1.7
const RIG_HEIGHT_M: float = 7.2
const RIG_HALF_M: float = 4.2


static func build(root: Node3D) -> void:
	_build_prints(root)
	_build_labels(root)
	_build_monitors(root)
	_build_coach_chairs(root)
	_build_light_rig(root)
	_build_broadcast_camera(root)


static func mat_centers() -> Array[Vector2]:
	var centers: Array[Vector2] = []
	for row: float in IbjjfPavilion.MAT_ROWS:
		for column: float in IbjjfPavilion.MAT_COLUMNS:
			centers.append(Vector2(column, row))
	return centers


static func _build_prints(root: Node3D) -> void:
	## Only the Zebra mark, small, in the two lower (front) corners of each
	## combat area (operator 29/11/2026: "remova a logo da ibjjf dos tatames,
	## deixa somente a da zebra e tem que ser num canto inferior nas pontas").
	var path: String = IbjjfMatPrint.ZEBRA_PATH
	var plane: PlaneMesh = PlaneMesh.new()
	plane.size = print_size(IbjjfMatPrint.mark_aspect(path))
	plane.material = IbjjfMatPrint.mark_material(path)
	var placements: Array[Transform3D] = []
	for center: Vector2 in mat_centers():
		for side: float in [-1.0, 1.0]:
			var spot: Vector2 = center + print_offset(side, plane.size)
			placements.append(
				Transform3D(Basis(), Vector3(spot.x, IbjjfPavilion.MAT_TOP_Y + 0.004, spot.y))
			)
	IbjjfPavilion.multi(root, "LogoZebraLogo", plane, placements)


static func print_size(aspect: float) -> Vector2:
	## Largest size with the logo's aspect that fits LOGO_BOX_M.
	var width: float = minf(LOGO_BOX_M.x, LOGO_BOX_M.y * aspect)
	return Vector2(width, width / maxf(aspect, 0.01))


static func print_offset(side: float, size_m: Vector2) -> Vector2:
	## Centre of a print from its mat centre: front corner, side -1 left / +1 right.
	var reach: float = IbjjfPavilion.COMBAT_HALF_M - LOGO_CLEARANCE_M
	return Vector2(side * (reach - size_m.x * 0.5), reach - size_m.y * 0.5)


static func _build_labels(root: Node3D) -> void:
	var font: Font = BroadcastStyle.font(true)
	var centers: Array[Vector2] = mat_centers()
	for index: int in range(centers.size()):
		var label: Label3D = Label3D.new()
		label.name = "Numero%d" % (index + 1)
		label.text = str(MAT_NAMES[index / 5][index % 5])
		label.font = font
		label.font_size = 96
		label.pixel_size = 0.004
		label.modulate = Color(1.0, 1.0, 1.0, 0.9)
		label.outline_size = 0
		label.position = Vector3(
			centers[index].x,
			IbjjfPavilion.MAT_TOP_Y + 0.008,
			centers[index].y + IbjjfPavilion.PLAY_HALF_M + 0.25
		)
		label.rotation_degrees = Vector3(-90.0, 0.0, 0.0)
		root.add_child(label)


static func _build_monitors(root: Node3D) -> void:
	var poles: Array[Transform3D] = []
	var screens: Array[Transform3D] = []
	for center: Vector2 in mat_centers():
		var foot: Vector3 = Vector3(
			center.x + CORNER_M, IbjjfPavilion.MAT_TOP_Y, center.y - CORNER_M
		)
		var facing: Basis = Basis(Vector3.UP, atan2(center.x - foot.x, center.y - foot.z))
		poles.append(Transform3D(Basis(), foot + Vector3(0.0, MONITOR_HEIGHT_M * 0.5, 0.0)))
		screens.append(Transform3D(facing, foot + Vector3(0.0, MONITOR_HEIGHT_M, 0.0)))
	var metal: StandardMaterial3D = IbjjfPavilion.material(Color("#2a2c31"), 0.4)
	IbjjfPavilion.multi(
		root,
		"MonitorPostes",
		IbjjfPavilion.box_mesh(Vector3(0.06, MONITOR_HEIGHT_M, 0.06), metal),
		poles
	)
	var screen: QuadMesh = QuadMesh.new()
	screen.size = Vector2(1.0, 0.56)
	screen.material = _scoreboard_material()
	IbjjfPavilion.multi(root, "MonitorTelas", screen, screens)
	var backs: Array[Transform3D] = []
	for transform: Transform3D in screens:
		backs.append(transform.translated_local(Vector3(0.0, 0.0, -0.035)))
	IbjjfPavilion.multi(
		root, "MonitorCaixas", IbjjfPavilion.box_mesh(Vector3(1.06, 0.62, 0.06), metal), backs
	)


static func _scoreboard_material() -> StandardMaterial3D:
	## A tiny IBJJF scoreboard (blue | points | clock | points | white) drawn once.
	var image: Image = Image.create(128, 72, false, Image.FORMAT_RGB8)
	image.fill(Color("#0d1117"))
	image.fill_rect(Rect2i(0, 40, 128, 32), Color("#151a22"))
	image.fill_rect(Rect2i(0, 40, 6, 32), Color("#1e62d0"))
	image.fill_rect(Rect2i(122, 40, 6, 32), Color.WHITE)
	image.fill_rect(Rect2i(40, 44, 14, 24), Color.WHITE)
	image.fill_rect(Rect2i(74, 44, 14, 24), Color.WHITE)
	image.fill_rect(Rect2i(26, 44, 12, 24), Color("#c89b2b"))
	image.fill_rect(Rect2i(90, 44, 12, 24), Color("#b91c1c"))
	image.fill_rect(Rect2i(30, 10, 68, 20), Color("#1b202b"))
	var surface: StandardMaterial3D = StandardMaterial3D.new()
	surface.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	surface.albedo_texture = ImageTexture.create_from_image(image)
	surface.albedo_color = Color(1.3, 1.3, 1.3)
	return surface


static func _build_coach_chairs(root: Node3D) -> void:
	var frame: StandardMaterial3D = IbjjfPavilion.material(Color("#202227"), 0.6)
	var seat_surface: StandardMaterial3D = IbjjfPavilion.material(Color("#2c3038"), 0.7)
	var backs: Array[Transform3D] = []
	var mats: Array[Vector2] = coach_mats()
	for mat: int in range(mats.size()):
		var center: Vector2 = mats[mat]
		for side: float in [-1.0, 1.0]:
			var spot: Vector3 = Vector3(
				center.x + side * CORNER_M, IbjjfPavilion.MAT_TOP_Y, center.y + CORNER_M
			)
			var seat: MeshInstance3D = IbjjfPavilion.box(
				root,
				"AssentoFixoTecnico_%d_%d" % [mat, int(side)],
				spot + Vector3(0.0, 0.42, 0.0),
				Vector3(0.44, 0.09, 0.42),
				seat_surface
			)
			seat.set_meta("face", center)
			var away: Vector2 = (Vector2(spot.x, spot.z) - center).normalized() * 0.2
			backs.append(
				Transform3D(
					Basis(Vector3.UP, atan2(-away.x, -away.y)), spot + Vector3(away.x, 0.72, away.y)
				)
			)
	IbjjfPavilion.multi(
		root, "TecnicoEncostos", IbjjfPavilion.box_mesh(Vector3(0.44, 0.5, 0.05), frame), backs
	)


static func coach_mats() -> Array[Vector2]:
	## The main mat and the ones with a simulated bout (IbjjfBackgroundBouts).
	var mats: Array[Vector2] = [Vector2.ZERO]
	mats.append_array(IbjjfBackgroundBouts.MAT_CENTERS)
	return mats


static func _build_light_rig(root: Node3D) -> void:
	## Square truss over MAT 08 with eight spot fixtures pointed at the mat.
	var steel: StandardMaterial3D = IbjjfPavilion.material(Color("#9aa0a8"), 0.4)  # aluminium truss
	steel.metallic = 0.7
	for side: int in range(4):
		var turn: Basis = Basis(Vector3.UP, PI * 0.5 * side)
		var holder: Node3D = Node3D.new()
		holder.name = "RigLado%d" % side
		holder.transform = Transform3D(turn, turn * Vector3(0.0, RIG_HEIGHT_M, RIG_HALF_M))
		root.add_child(holder)
		IbjjfPavilion.box(
			holder, "Trelica", Vector3.ZERO, Vector3(RIG_HALF_M * 2.0 + 0.3, 0.3, 0.3), steel
		)
	var fixtures: Array[Transform3D] = []
	var lenses: Array[Transform3D] = []
	for side: int in range(4):
		var turn: Basis = Basis(Vector3.UP, PI * 0.5 * side)
		for offset: float in [-2.0, 2.0]:
			var at: Vector3 = turn * Vector3(offset, RIG_HEIGHT_M - 0.35, RIG_HALF_M)
			var aim: Basis = Basis.looking_at(
				-at.normalized() + Vector3(0.0, -0.4, 0.0), Vector3.UP
			)
			fixtures.append(Transform3D(aim, at))
			lenses.append(Transform3D(aim, at + aim * Vector3(0.0, 0.0, -0.2)))
	var black: StandardMaterial3D = IbjjfPavilion.material(Color("#141518"), 0.5)
	IbjjfPavilion.multi(
		root, "RigRefletores", IbjjfPavilion.box_mesh(Vector3(0.32, 0.32, 0.38), black), fixtures
	)
	var glow: StandardMaterial3D = IbjjfPavilion.material(Color.WHITE, 1.0)
	glow.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	glow.albedo_color = Color(2.2, 2.1, 1.9)
	var lens: CylinderMesh = CylinderMesh.new()
	lens.top_radius = 0.12
	lens.bottom_radius = 0.12
	lens.height = 0.02
	lens.radial_segments = 12
	lens.material = glow
	var flat: Array[Transform3D] = []
	for transform: Transform3D in lenses:
		flat.append(Transform3D(transform.basis * Basis(Vector3.RIGHT, PI * 0.5), transform.origin))
	IbjjfPavilion.multi(root, "RigLentes", lens, flat)


static func _build_broadcast_camera(root: Node3D) -> void:
	var dark: StandardMaterial3D = IbjjfPavilion.material(Color("#16181c"), 0.45)
	var at: Vector3 = Vector3(-CORNER_M - 0.6, IbjjfPavilion.MAT_TOP_Y, CORNER_M + 0.6)
	var holder: Node3D = Node3D.new()
	holder.name = "CameraTransmissao"
	holder.position = at
	holder.rotation.y = atan2(-at.x, -at.z) + PI
	root.add_child(holder)
	for leg: int in range(3):
		var angle: float = TAU * leg / 3.0
		var foot: MeshInstance3D = IbjjfPavilion.box(
			holder,
			"Perna%d" % leg,
			Vector3(cos(angle) * 0.25, 0.7, sin(angle) * 0.25),
			Vector3(0.03, 1.45, 0.03),
			dark
		)
		foot.rotation = Vector3(sin(angle) * 0.17, 0.0, -cos(angle) * 0.17)
	IbjjfPavilion.box(holder, "Corpo", Vector3(0.0, 1.55, 0.0), Vector3(0.22, 0.26, 0.5), dark)
	IbjjfPavilion.box(holder, "Lente", Vector3(0.0, 1.57, 0.33), Vector3(0.14, 0.14, 0.2), dark)
	IbjjfPavilion.box(holder, "Visor", Vector3(0.16, 1.62, -0.12), Vector3(0.08, 0.12, 0.16), dark)
