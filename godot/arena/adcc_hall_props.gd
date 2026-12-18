class_name AdccHallProps
extends RefCounted
## Both officiating flanks, the north LED backdrop and the south awards podium.

## Awards podium on the hall floor past the last mat row (hall space).
const PODIUM_SPOT: Vector3 = Vector3(-5.6, -0.05, 32.4)
const BLACK: Color = Color("#14171d")
const GREY: Color = Color("#59616c")
const WHITE: Color = Color("#eceff4")
## How wide a title may be on each surface (operator 18/12/2026: "tem textos no ar",
## "passando por cima de logos do evento"): between the two marks of a rink board, inside
## the fabric of a gantry banner, inside the LED of the backdrop.
const BOARD_TITLE_M: float = 4.5
const BANNER_TITLE_M: float = 3.4
const BACKDROP_TITLE_M: float = 13.0
const TABLE_X: float = 13.9


static func build(root: Node3D, centers: Array[Vector2], title: String) -> void:
	var props: Node3D = AdccArenaVenue.section(root, "Props_Instanced")
	_scoring_flanks(props, centers)
	_corner_chairs(props, centers)
	_boards(props, title)
	_backdrop(root, title)
	_podium(root)
	_concourse(root)


## Corner chair of each mat, at +/- this offset from its centre.
const CHAIR_OFFSET: Vector2 = Vector2(4.86, 4.83)
## Half the floor footprint of a chair turned to the mat (seat and backrest).
const CHAIR_HALF_M: float = 0.36


static func _corner_chairs(root: Node3D, centers: Array[Vector2]) -> void:
	## Tripo folding chairs turned to their mat; the pad is where the coach sits.
	var feet: Array[Transform3D] = []
	var seat_surface: Material = IbjjfPavilion.material(Color("#22262b"), 0.53)
	for mat: int in range(centers.size()):
		for side: int in [-1, 1]:
			var point: Vector2 = centers[mat] + CHAIR_OFFSET * side
			var angle: float = atan2(centers[mat].x - point.x, centers[mat].y - point.y)
			var foot: Transform3D = Transform3D(
				Basis(Vector3.UP, angle), Vector3(point.x, 0, point.y)
			)
			var seat: MeshInstance3D = IbjjfPavilion.box(
				root,
				"AssentoFixoCorner_%02d_%d" % [mat + 1, side],
				foot.origin + Vector3.UP * FoldingChairs.SEAT_Y,
				FoldingChairs.SEAT_SIZE,
				seat_surface
			)
			seat.rotation.y = angle
			seat.set_meta("face", centers[mat] - AdccArenaVenue.ACTIVE_CENTER)
			feet.append(foot)
	FoldingChairs.build(root, "CornerChairs", feet, Vector2(0, 1))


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
	venue_label(board, title, Vector3(0, 0.04, 0.078), 0.49, WHITE, BOARD_TITLE_M)  # between the two marks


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
	venue_label(banner, title, Vector3(0, -1, 0.05), 0.47, WHITE, BANNER_TITLE_M)  # inside the fabric


static func _scoring_flanks(root: Node3D, centers: Array[Vector2]) -> void:
	var rails: Array[Transform3D] = []
	var posts: Array[Transform3D] = []
	for side: float in [-1.0, 1.0]:
		var chairs: Array[Transform3D] = []
		for index: int in range(centers.size()):
			if signf(centers[index].x) != side:
				continue
			var anchor: Vector3 = Vector3(side * TABLE_X, -0.05, centers[index].y)
			_desk_parts(anchor, side, chairs, rails, posts)
			TripoVenueModel.place(root, "props/adcc-mat-side-desk", Transform3D(Basis(Vector3.UP, PI if side > 0 else 0.0), anchor), Vector3(0.80, 1.16, 1.80))
			_desk_brand(root, anchor, side, index + 1)
			var cushion: Vector3 = anchor + Vector3(side * 0.83, FoldingChairs.SEAT_Y, -0.49)
			var seat: MeshInstance3D = IbjjfPavilion.box(
				root,
				"AssentoFixoMesa%02d" % index,
				cushion,
				FoldingChairs.SEAT_SIZE,
				IbjjfPavilion.material(BLACK)
			)
			seat.set_meta("face", centers[index] - AdccArenaVenue.ACTIVE_CENTER)
		# Tripo folding chairs, their backs to the wall.
		FoldingChairs.build(root, "OfficialsChairs%d" % int(side), chairs, Vector2(-side, 0))
	# Tripo retractable-belt posts (inputs/arena_models/warmup-stanchion.fbx).
	TripoVenueModel.batch(root, "props/warmup-stanchion", "Stanchions", posts, WarmupArea.POST_SIZE, 0.0)
	_batch(root, "BeltBarriers_MM", Vector3(2.7, 0.07, 0.055), BLACK, rails)


static func _desk_parts(
	anchor: Vector3,
	side: float,
	seats: Array[Transform3D],
	rails: Array[Transform3D],
	posts: Array[Transform3D]
) -> void:
	for z: float in [-0.49, 0.49]:
		seats.append(Transform3D(Basis.IDENTITY, anchor + Vector3(side * 0.83, 0, z)))
	for z: float in [-1.40, 1.40]:
		rails.append(Transform3D(Basis.IDENTITY, anchor + Vector3(side * 1.15, 0.90, z)))
		for offset: float in [-0.20, 2.50]:
			posts.append(Transform3D(Basis.IDENTITY, anchor + Vector3(offset * side, 0, z)))
	rails.append(Transform3D(Basis(Vector3.UP, PI * 0.5), anchor + Vector3(side * 2.50, 0.90, 0)))


static func _desk_brand(root: Node3D, anchor: Vector3, side: float, _number: int) -> void:
	var facing: float = -side * PI * 0.5
	var logo: MeshInstance3D = AdccArenaVenue.mark(
		root,
		"DeskLogo",
		AdccArenaVenue.ADCC_MARK,
		anchor + Vector3(-side * 0.41, 0.41, 0),
		Vector2(0.91, 0.34)
	)
	logo.rotation.y = facing
	# No "MAT 0n" over the desk (operator 18/12/2026: "tem textos no ar"): it stood above the
	# monitor with nothing behind it. The number is printed on the mat.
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
	venue_label(panel, title, Vector3(0, 1.23, 0.21), 0.85, WHITE, BACKDROP_TITLE_M)  # inside the LED
	_backdrop_wings(panel, black)


static func _backdrop_wings(panel: Node3D, black: Material) -> void:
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
			var foot: Vector3 = Vector3(x + offset, 0, 0)
			VenueProps.truss(panel, "TrussUpright", foot, foot + Vector3.UP * 4.9)


static func _podium(root: Node3D) -> void:
	# South floor between the mat island and the concourse, facing the mats.
	AwardsPodium.place(root, Transform3D(Basis(Vector3.UP, PI), PODIUM_SPOT))  # on Floor_Concrete


static func _concourse(root: Node3D) -> void:
	var concourse: Node3D = AdccArenaVenue.section(root, "AccessConcourse")
	var concrete: Material = IbjjfPavilion.material(Color("#828a94"), 0.83)
	IbjjfPavilion.box(
		concourse, "NorthFascia", Vector3(0, 5.2, -36.1), Vector3(49, 1.2, 0.65), concrete
	)
	IbjjfPavilion.box(
		concourse, "UpperGallery", Vector3(0, 8.0, -37.8), Vector3(66, 0.42, 2.4), concrete
	)


static func venue_label(
	root: Node3D, text: String, at: Vector3, height_m: float, color: Color, max_width_m: float = 0.0
) -> Label3D:
	## A print on a surface of the hall. It is written to depth, so nothing behind it is
	## ever drawn over it and it is never drawn over what stands in front (a transparent
	## label and a transparent logo swapped order with the camera's angle, operator
	## 18/12/2026). With `max_width_m` it shrinks to stay on its surface.
	## Example: venue_label(board, "ADCC OPEN", Vector3(0, 0.04, 0.078), 0.49, WHITE, 4.5)
	var label: Label3D = Label3D.new()
	label.text = text
	label.position = at
	label.font = BroadcastStyle.font(true)
	label.font_size = 64
	label.pixel_size = fitted_pixel(label.font, text, 64, height_m / 64.0, max_width_m)
	label.outline_size = 0
	label.modulate = color
	label.double_sided = false
	label.alpha_cut = Label3D.ALPHA_CUT_OPAQUE_PREPASS
	root.add_child(label)
	return label


static func fitted_pixel(font: Font, text: String, font_size: int, pixel_m: float, max_width_m: float) -> float:
	## The pixel size that keeps `text` within `max_width_m` (0 = any width).
	## Example: fitted_pixel(font, "ADCC OPEN", 64, 0.008, 4.5) -> 0.008
	var width_m: float = font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, font_size).x * pixel_m
	return pixel_m * max_width_m / width_m if max_width_m > 0.0 and width_m > max_width_m else pixel_m
