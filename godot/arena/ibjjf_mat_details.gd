class_name IbjjfMatDetails
extends RefCounted
## What makes each of the ten IBJJF mats a competition area (operator
## 29/11/2026: "todo tatame tem que ter a logo da zebra e da ibjjf numa ponta",
## "quero mais detalhes"):
## - the Zebra mark printed small in white in the two front corners of the
##   combat area, and the mat number on the front margin;
## - a scoreboard monitor on a pole at a back corner, facing the mat;
## - (no coach chairs here since 11/12/2026: the coaches sit in the technical area
##   behind the yellow barricade, IbjjfTechnicalArea);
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
const CAMERA_Z: float = 5.0
## The stand's footprint (width, height, depth) and its screen's centre.
const MONITOR_SIZE: Vector3 = Vector3(1.15, 1.12, 0.37)
const SCREEN_CENTER: Vector3 = Vector3(0.0, 0.75, 0.09)
const RIG_HEIGHT_M: float = 7.2
const RIG_HALF_M: float = 4.2


static func build(root: Node3D) -> void:
	_build_prints(root)
	_build_labels(root)
	_build_monitors(root)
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
	## A Tripo television on a floor stand per mat
	## (inputs/arena_models/scoreboard-stand.fbx) with the scoreboard on it.
	var stands: Array[Transform3D] = []
	var screens: Array[Transform3D] = []
	for center: Vector2 in mat_centers():
		var foot: Vector3 = Vector3(
			center.x + CORNER_M, IbjjfPavilion.MAT_TOP_Y, center.y - CORNER_M
		)
		var facing: Basis = Basis(Vector3.UP, atan2(center.x - foot.x, center.y - foot.z))
		stands.append(Transform3D(facing, foot))
		screens.append(Transform3D(facing, foot).translated_local(SCREEN_CENTER))
	TripoVenueModel.batch(root, "props/scoreboard-stand", "MonitorPostes", stands, MONITOR_SIZE, -PI * 0.5)
	var screen: QuadMesh = QuadMesh.new()
	screen.size = Vector2(1.0, 0.56)
	screen.material = _scoreboard_material()
	IbjjfPavilion.multi(root, "MonitorTelas", screen, screens)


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


static func _build_light_rig(root: Node3D) -> void:
	## Square Tripo truss over MAT 08 (inputs/arena_models/box-truss.fbx) with
	## eight moving heads (moving-head.fbx) turned to the mat.
	var half: float = RIG_HALF_M + 0.15
	var heads: Array[Transform3D] = []
	var hang: float = RIG_HEIGHT_M - 0.05 - VenueProps.size("moving-head").y
	for side: int in range(4):
		var turn: Basis = Basis(Vector3.UP, PI * 0.5 * side)
		var holder: Node3D = Node3D.new()
		holder.name = "RigLado%d" % side
		holder.transform = Transform3D(turn, turn * Vector3(0.0, RIG_HEIGHT_M, RIG_HALF_M))
		root.add_child(holder)
		VenueProps.truss(holder, "Trelica", Vector3.LEFT * half, Vector3.RIGHT * half)
		for offset: float in [-2.0, 2.0]:
			var at: Vector3 = turn * Vector3(offset, hang, RIG_HALF_M)
			heads.append(VenueProps.spot(at, atan2(-at.x, -at.z)))
	VenueProps.scatter(root, "moving-head", "RigRefletores", heads)


static func _build_broadcast_camera(root: Node3D) -> void:
	## Its footprint (0.86 m deep) ends 0.1 m short of the front barricade's feet
	## (z 5.5-6.1): at z 5.35 the tripod crossed the yellow rails (operator 11/12/2026).
	var at: Vector3 = Vector3(-CORNER_M - 0.6, IbjjfPavilion.MAT_TOP_Y, CAMERA_Z)
	var facing: Basis = Basis(Vector3.UP, atan2(-at.x, -at.z))
	TripoVenueModel.place(root, "props/broadcast-tripod-camera", Transform3D(facing, at), Vector3(0.82, 1.65, 0.86), -PI / 2.0)
