class_name AdccHallProps
extends RefCounted
## Both officiating flanks, the north LED backdrop and the south awards area.

const BLACK: Color = Color("#14171d")
const GREY: Color = Color("#59616c")
const WHITE: Color = Color("#eceff4")
const TABLE_X: float = 13.9


static func build(root: Node3D, centers: Array[Vector2], title: String) -> void:
	var props: Node3D = AdccArenaVenue.section(root, "Props_Instanced")
	_scoring_flanks(props, centers)
	_corner_chairs(props, centers)
	_boards(props, title)
	_backdrop(root, title)
	_podium(root, title)
	_concourse(root)


static func _corner_chairs(root: Node3D, centers: Array[Vector2]) -> void:
	var legs: Array[Transform3D] = []
	var backs: Array[Transform3D] = []
	var seat_surface: Material = IbjjfPavilion.material(Color("#22262b"), 0.53)
	for mat: int in range(centers.size()):
		for side: int in [-1, 1]:
			var point: Vector2 = centers[mat] + Vector2(4.86, 4.83) * side
			var angle: float = atan2(centers[mat].x - point.x, centers[mat].y - point.y)
			var foot: Transform3D = Transform3D(
				Basis(Vector3.UP, angle), Vector3(point.x, 0, point.y)
			)
			var seat: MeshInstance3D = IbjjfPavilion.box(
				root,
				"AssentoFixoCorner_%02d_%d" % [mat + 1, side],
				foot.origin + Vector3.UP * 0.43,
				Vector3(0.48, 0.09, 0.46),
				seat_surface
			)
			seat.rotation.y = angle
			seat.set_meta("face", centers[mat] - AdccArenaVenue.ACTIVE_CENTER)
			backs.append(foot.translated_local(Vector3(0, 0.72, -0.22)))
			for x: float in [-0.19, 0.19]:
				for z: float in [-0.18, 0.18]:
					legs.append(foot.translated_local(Vector3(x, 0.22, z)))
	_batch(root, "CornerChairLegs", Vector3(0.035, 0.44, 0.035), GREY, legs)
	_batch(root, "CornerBackrests", Vector3(0.48, 0.4, 0.07), BLACK, backs)


static func _boards(root: Node3D, title: String) -> void:
	var casing: Material = IbjjfPavilion.material(BLACK, 0.60)
	var accent: Material = IbjjfPavilion.material(Color("#cd2434"), 0.50)
	var cables: Array[Transform3D] = []
	for side: float in [-1.0, 1.0]:
		for z: float in [-28.75, -17.25, -5.75, 5.75, 17.25, 28.75]:
			_rink_board(root, title, side, z, casing, accent)
		for x: float in [-14.0, 14.0]:
			_banner(root, title, side, x, casing, accent, cables)
	_batch(root, "BannerSuspension", Vector3(0.027, 8.15, 0.027), GREY, cables)


static func _rink_board(
	root: Node3D, title: String, side: float, z: float, casing: Material, accent: Material
) -> void:
	var board: Node3D = AdccArenaVenue.section(root, "ADCCRinkBoard_%d_%d" % [int(side), int(z)])
	board.position = Vector3(side * 17.52, 0.43, z)
	board.rotation.y = -side * PI * 0.5
	IbjjfPavilion.box(board, "Casing", Vector3.ZERO, Vector3(8.8, 0.89, 0.12), casing)
	IbjjfPavilion.box(board, "RedTrim", Vector3(0, -0.39, 0.07), Vector3(8.65, 0.07, 0.035), accent)
	for end: float in [-3.25, 3.25]:
		AdccArenaVenue.mark(
			board, "Brand", AdccArenaVenue.ADCC_MARK, Vector3(end, 0.04, 0.076), Vector2(1.55, 0.65)
		)
	venue_label(board, title, Vector3(0, 0.04, 0.078), 0.49, WHITE)


static func _banner(
	root: Node3D,
	title: String,
	side: float,
	x: float,
	casing: Material,
	accent: Material,
	cables: Array[Transform3D]
) -> void:
	var banner: Node3D = AdccArenaVenue.section(
		root, "ADCCGantryBanner_%d_%d" % [int(side), int(x)]
	)
	banner.position = Vector3(x, 6.65, side * 35.75)
	banner.rotation.y = PI if side > 0 else 0.0
	for end: float in [-1.78, 1.78]:
		cables.append(banner.transform.translated_local(Vector3(end, 6.78, 0)))
	IbjjfPavilion.box(banner, "TopRail", Vector3(0, 2.72, 0), Vector3(3.95, 0.075, 0.085), casing)
	IbjjfPavilion.box(banner, "Fabric", Vector3.ZERO, Vector3(3.8, 5.4, 0.06), casing)
	IbjjfPavilion.box(banner, "Hem", Vector3(0, -2.47, 0.04), Vector3(3.8, 0.36, 0.025), accent)
	AdccArenaVenue.mark(
		banner, "Crest", AdccArenaVenue.ADCC_MARK, Vector3(0, 0.85, 0.05), Vector2(3.35, 2.1)
	)
	venue_label(banner, title, Vector3(0, -1, 0.05), 0.47, WHITE)


static func _scoring_flanks(root: Node3D, centers: Array[Vector2]) -> void:
	var tables: Array[Transform3D] = []
	var seats: Array[Transform3D] = []
	var monitors: Array[Transform3D] = []
	var rails: Array[Transform3D] = []
	var posts: Array[Transform3D] = []
	for index: int in range(centers.size()):
		var side: float = signf(centers[index].x)
		var z: float = centers[index].y
		var anchor: Vector3 = Vector3(side * TABLE_X, -0.05, z)
		_desk_parts(anchor, side, tables, seats, monitors, rails, posts)
		_desk_brand(root, anchor, side, index + 1)
		preload("res://arena/ringside_details.gd").scoring_kit(root, Transform3D(Basis(Vector3.UP, side * PI / 2), anchor + Vector3.UP * 0.795), 0.795)
		var cushion: Vector3 = anchor + Vector3(side * 0.83, 0.505, -0.49)
		var seat: MeshInstance3D = IbjjfPavilion.box(
			root,
			"AssentoFixoMesa%02d" % index,
			cushion,
			Vector3(0.45, 0.09, 0.45),
			IbjjfPavilion.material(BLACK)
		)
		seat.set_meta("face", centers[index] - AdccArenaVenue.ACTIVE_CENTER)
	_batch(root, "ScoringTables_MM", Vector3(0.80, 0.79, 1.80), BLACK, tables)
	_batch(root, "OfficialsChairs_MM", Vector3(0.43, 0.46, 0.44), GREY, seats)
	_batch(root, "ScoreMonitors_MM", Vector3(0.19, 0.38, 0.64), Color("#20232c"), monitors)
	_batch(root, "Stanchions_MM", Vector3(0.07, 1.04, 0.07), GREY, posts)
	_batch(root, "BeltBarriers_MM", Vector3(2.7, 0.07, 0.055), BLACK, rails)


static func _desk_parts(
	anchor: Vector3,
	side: float,
	tables: Array[Transform3D],
	seats: Array[Transform3D],
	monitors: Array[Transform3D],
	rails: Array[Transform3D],
	posts: Array[Transform3D]
) -> void:
	tables.append(Transform3D(Basis.IDENTITY, anchor + Vector3(0, 0.40, 0)))
	monitors.append(Transform3D(Basis.IDENTITY, anchor + Vector3(side * 0.04, 1.05, 0.31)))
	for z: float in [-0.49, 0.49]:
		seats.append(Transform3D(Basis.IDENTITY, anchor + Vector3(side * 0.83, 0.23, z)))
	for z: float in [-1.40, 1.40]:
		rails.append(Transform3D(Basis.IDENTITY, anchor + Vector3(side * 1.15, 0.90, z)))
		for offset: float in [-0.20, 2.50]:
			posts.append(Transform3D(Basis.IDENTITY, anchor + Vector3(offset * side, 0.49, z)))
	rails.append(Transform3D(Basis(Vector3.UP, PI * 0.5), anchor + Vector3(side * 2.50, 0.90, 0)))


static func _desk_brand(root: Node3D, anchor: Vector3, side: float, number: int) -> void:
	var facing: float = -side * PI * 0.5
	var logo: MeshInstance3D = AdccArenaVenue.mark(
		root,
		"DeskLogo",
		AdccArenaVenue.ADCC_MARK,
		anchor + Vector3(-side * 0.41, 0.41, 0),
		Vector2(0.91, 0.34)
	)
	logo.rotation.y = facing
	var id: Label3D = venue_label(
		root, "MAT %02d" % number, anchor + Vector3(-side * 0.24, 1.52, -0.10), 0.42, WHITE
	)
	id.rotation.y = facing
	var screen: MeshInstance3D = IbjjfPavilion.box(
		root,
		"MonitorGlass",
		anchor + Vector3(-side * 0.065, 1.05, 0.31),
		Vector3(0.015, 0.31, 0.57),
		IbjjfPavilion.material(Color("#4b6785"), 0.28)
	)
	screen.cast_shadow = GeometryInstance3D.SHADOW_CASTING_SETTING_OFF


static func _batch(
	root: Node3D, label: String, dimensions: Vector3, color: Color, placements: Array[Transform3D]
) -> void:
	IbjjfPavilion.multi(
		root, label, IbjjfPavilion.box_mesh(dimensions, IbjjfPavilion.material(color)), placements
	)


static func _backdrop(root: Node3D, title: String) -> void:
	var panel: Node3D = AdccArenaVenue.section(root, "MainBackdrop_North")
	panel.position.z = -34.0
	var black: StandardMaterial3D = IbjjfPavilion.material(BLACK, 0.65)
	IbjjfPavilion.box(panel, "LED", Vector3(0, 2.47, 0), Vector3(14, 4.5, 0.38), black)
	AdccArenaVenue.mark(
		panel, "MainLogo", AdccArenaVenue.ADCC_MARK, Vector3(0, 2.95, 0.203), Vector2(5.1, 1.95)
	)
	venue_label(panel, title, Vector3(0, 1.23, 0.21), 0.85, WHITE)
	_backdrop_wings(panel, black)


static func _backdrop_wings(panel: Node3D, black: Material) -> void:
	var frame: StandardMaterial3D = IbjjfPavilion.material(Color("#8b9198"), 0.43)
	for x: float in [-9.05, 9.05]:
		IbjjfPavilion.box(
			panel, "SponsorTower", Vector3(x, 2.17, 0), Vector3(2.56, 4.3, 0.34), black
		)
		AdccArenaVenue.mark(
			panel,
			"ADCCBanner",
			AdccArenaVenue.ADCC_MARK,
			Vector3(x, 3.15, 0.18),
			Vector2(1.84, 0.70)
		)
		AdccArenaVenue.mark(
			panel, "FloBanner", AdccArenaVenue.FLO_MARK, Vector3(x, 2.15, 0.18), Vector2(1.72, 0.46)
		)
		AdccArenaVenue.mark(
			panel,
			"FujiBanner",
			AdccArenaVenue.FUJI_MARK,
			Vector3(x, 1.23, 0.18),
			Vector2(1.68, 0.54)
		)
		for offset: float in [-1.41, 1.41]:
			IbjjfPavilion.box(
				panel, "TrussUpright", Vector3(x + offset, 2.45, 0), Vector3(0.16, 4.9, 0.16), frame
			)


static func _podium(root: Node3D, title: String) -> void:
	var podium: Node3D = AdccArenaVenue.section(root, "AwardsPodium")
	podium.position = Vector3(10.8, 0, 33.7)
	podium.rotation.y = PI
	var black: StandardMaterial3D = IbjjfPavilion.material(BLACK, 0.65)
	IbjjfPavilion.box(podium, "AwardsBackdrop", Vector3(0, 1.55, -0.6), Vector3(5, 3, 0.24), black)
	AdccArenaVenue.mark(
		podium, "CenterMark", AdccArenaVenue.ADCC_MARK, Vector3(0, 2.18, -0.46), Vector2(2.4, 0.89)
	)
	venue_label(podium, title, Vector3(0, 1.46, -0.45), 0.45, WHITE)
	for index: int in range(3):
		var height: float = [0.41, 0.64, 0.26][index]
		var x: float = (index - 1) * 1.1
		IbjjfPavilion.box(
			podium, "AwardStep", Vector3(x, height * 0.5, 0.43), Vector3(1.08, height, 1.05), black
		)
		venue_label(podium, ["2", "1", "3"][index], Vector3(x, height * 0.5, 0.965), 0.42, WHITE)


static func _concourse(root: Node3D) -> void:
	var concourse: Node3D = AdccArenaVenue.section(root, "AccessConcourse")
	var concrete: Material = IbjjfPavilion.material(Color("#828a94"), 0.83)
	var dark: Material = IbjjfPavilion.material(Color("#21262c"), 0.72)
	var red: Material = IbjjfPavilion.material(Color("#771d2a"), 0.72)
	IbjjfPavilion.box(
		concourse, "NorthFascia", Vector3(0, 5.2, -36.1), Vector3(49, 1.2, 0.65), concrete
	)
	IbjjfPavilion.box(
		concourse, "UpperGallery", Vector3(0, 8.0, -37.8), Vector3(66, 0.42, 2.4), concrete
	)
	for side: float in [-1.0, 1.0]:
		_access_portal(concourse, Vector3(side * 16.5, 0, -35.8), 0.0, red, dark)
		_access_portal(concourse, Vector3(side * 16.5, 0, 36.2), PI, red, dark)


static func _access_portal(
	parent: Node3D, at: Vector3, angle: float, frame: Material, door: Material
) -> void:
	var portal: Node3D = AdccArenaVenue.section(parent, "AccessPortal")
	portal.position = at
	portal.rotation.y = angle
	IbjjfPavilion.box(portal, "Frame", Vector3(0, 1.38, 0), Vector3(3.1, 2.76, 0.90), frame)
	IbjjfPavilion.box(portal, "Door", Vector3(0, 1.12, 0.46), Vector3(2.68, 2.25, 0.06), door)
	venue_label(portal, "EXIT", Vector3(0, 2.5, 0.46), 0.35, WHITE)


static func venue_label(
	root: Node3D, text: String, at: Vector3, height_m: float, color: Color
) -> Label3D:
	var label: Label3D = Label3D.new()
	label.text = text
	label.position = at
	label.font = BroadcastStyle.font(true)
	label.font_size = 64
	label.pixel_size = height_m / 64.0
	label.outline_size = 0
	label.modulate = color
	label.double_sided = false
	root.add_child(label)
	return label
