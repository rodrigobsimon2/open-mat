class_name IbjjfHallSignage
extends RefCounted
## Everything in the IBJJF hall that carries a mark or a text (operator
## 29/11/2026: "tem banner da flograppling colado, a flo grappling não
## patrocina diretamente eventos da ibjjf"; "quero mais detalhismo"):
## - wall banners: the federation, the event title and Zebra (the official
##   mat supplier whose logo is printed on the mats) on the back and front
##   walls, and the grappling brands and media of the career mode (Push Press
##   BJJ, Kingz, Shoyoroll, Venum, Tatami...) on the side walls. A streaming
##   service is a broadcaster, not a hall sponsor: it stays in the HUD only;
## - a LED wall on the back wall with the event title;
## - low advertising boards along the back edge of the mats, the backdrop of
##   the default fight camera;
## - the medal podium with its step-and-repeat backdrop, back-left corner;
## - doors with lit EXIT signs.
## Text is Label3D (sharp at any distance), logos are quads with mipmaps.
## Example: IbjjfHallSignage.build(hall_root, "IBJJF PAN NO-GI CHAMPIONSHIP")

enum Kind { FEDERATION, TITLE, ZEBRA }

const NAVY: Color = Color("#0f2554")
const BLACK: Color = Color("#101114")
const WHITE: Color = Color("#f2f4f7")
const BANNER_SIZE: Vector2 = Vector2(9.0, 3.2)
const BANNER_Y: float = 6.0
const BRAND_SIZE: Vector2 = Vector2(6.2, 2.8)
const POSTER_BOX: Vector2 = Vector2(3.6, 4.4)
const POSTER_Y: float = 5.6
const BRAND_ZS: PackedFloat32Array = [-16.5, -9.0, -1.5, 6.0]
## Four per side wall: left wall first, from the back of the hall to the front.
const SIDE_BRANDS: PackedStringArray = [
	"res://assets/career/media/push_press_bjj.png",
	"res://assets/career/sponsors/kingz.png",
	"res://assets/career/sponsors/shoyoroll.png",
	"res://assets/career/sponsors/venum.png",
	"res://assets/career/sponsors/tatami.png",
	"res://assets/career/sponsors/albino_and_preto.png",
	"res://assets/career/sponsors/levelxblack.png",
	"res://assets/career/media/bjj_fanatics.png",
]
const BOARD_SIZE: Vector2 = Vector2(2.44, 0.9)
const BOARD_Z: float = -15.95
const BOARD_GAP_X: Vector2 = Vector2(-7.5, -2.5)  # warm-up entrance stays open
const LED_SIZE: Vector2 = Vector2(12.0, 3.4)
const LED_CENTER: Vector3 = Vector3(0.0, 6.0, -20.2)
const PODIUM_CENTER: Vector3 = Vector3(-21.5, 0.0, -18.6)
const BACKDROP_SIZE: Vector2 = Vector2(6.4, 2.8)
const PODIUM_STEPS: Array = [[0.0, 0.62, "1"], [-1.25, 0.42, "2"], [1.25, 0.28, "3"]]
const SUBTITLE: String = "INTERNATIONAL BRAZILIAN JIU-JITSU FEDERATION"

static var _sign_font: Font = null


static func build(root: Node3D, event_title: String, event_art: String = "") -> void:
	_build_banners(root, event_title)
	_build_posters(root, event_art)
	_build_led_wall(root, event_title)
	_build_boards(root, event_title)
	_build_podium(root)
	_build_exits(root)


static func banner_spots() -> Array:
	## [position, yaw, kind] per wall banner, facing into the hall.
	var low: Vector2 = IbjjfPavilion.HALL_MIN
	var high: Vector2 = IbjjfPavilion.HALL_MAX
	return [
		[Vector3(-16.0, BANNER_Y, low.y + 0.75), 0.0, Kind.FEDERATION],
		[Vector3(16.0, BANNER_Y, low.y + 0.75), 0.0, Kind.ZEBRA],
		[Vector3(-12.0, BANNER_Y, high.y - 0.75), PI, Kind.TITLE],
		[Vector3(12.0, BANNER_Y, high.y - 0.75), PI, Kind.FEDERATION],
	]


static func poster_spots() -> Array:
	## [position, yaw] of the event posters: two beside the LED wall and one
	## on the front wall, between its banners.
	var low: Vector2 = IbjjfPavilion.HALL_MIN
	var high: Vector2 = IbjjfPavilion.HALL_MAX
	return [
		[Vector3(-8.6, POSTER_Y, low.y + 0.75), 0.0],
		[Vector3(8.6, POSTER_Y, low.y + 0.75), 0.0],
		[Vector3(0.0, POSTER_Y, high.y - 0.75), PI],
	]


static func _build_posters(root: Node3D, event_art: String) -> void:
	## The event's own artwork (operator's IBJJF banners), unlit like a print
	## under its own light; nothing is hung when the event has no artwork.
	var texture: Texture2D = (
		IbjjfMatPrint.color_mark(event_art) if not event_art.is_empty() else null
	)
	if texture == null:
		return
	var aspect: float = float(texture.get_width()) / maxf(float(texture.get_height()), 1.0)
	var spots: Array = poster_spots()
	for index: int in range(spots.size()):
		var holder: Node3D = _holder(root, "Cartaz%d" % index, spots[index][0], spots[index][1])
		var size: Vector2 = fit(aspect, POSTER_BOX)
		IbjjfPavilion.box(
			holder,
			"Moldura",
			Vector3(0.0, 0.0, -0.02),
			Vector3(size.x + 0.16, size.y + 0.16, 0.05),
			IbjjfPavilion.material(BLACK, 0.7)
		)
		_logo(holder, texture, size, Vector3(0.0, 0.0, 0.02))


static func brand_spots() -> Array:
	## [position, yaw, logo path] of the brand banners on the two side walls
	## (operator 29/11/2026: "nos banners laterais, coloque as marcas, push
	## press bjj, kingz, etc"): the career mode's grappling brands and media.
	var spots: Array = []
	var walls: Array = [
		[IbjjfPavilion.HALL_MIN.x + 0.2, PI * 0.5], [IbjjfPavilion.HALL_MAX.x - 0.2, -PI * 0.5]
	]
	for index: int in range(SIDE_BRANDS.size()):
		var wall: Array = walls[index / BRAND_ZS.size()]
		var at: Vector3 = Vector3(wall[0], BANNER_Y, BRAND_ZS[index % BRAND_ZS.size()])
		spots.append([at, wall[1], SIDE_BRANDS[index]])
	return spots


static func _build_brand_banners(root: Node3D) -> void:
	var spots: Array = brand_spots()
	for index: int in range(spots.size()):
		var holder: Node3D = _holder(root, "FaixaMarca%d" % index, spots[index][0], spots[index][1])
		_brand_face(holder, str(spots[index][2]))


static func _brand_face(holder: Node3D, path: String) -> void:
	## The brand's own logo; dark marks hang on a light banner, light ones on black.
	var dark: bool = CareerCatalog.is_dark_logo(path)
	var cloth: StandardMaterial3D = IbjjfPavilion.material(WHITE if dark else BLACK, 0.85)
	IbjjfPavilion.box(
		holder, "Lona", Vector3.ZERO, Vector3(BRAND_SIZE.x, BRAND_SIZE.y, 0.04), cloth
	)
	var texture: Texture2D = IbjjfMatPrint.color_mark(path)
	_logo(
		holder, texture, Vector2(BRAND_SIZE.x * 0.84, BRAND_SIZE.y * 0.7), Vector3(0.0, 0.0, 0.03)
	)


static func _build_banners(root: Node3D, event_title: String) -> void:
	_build_brand_banners(root)
	var spots: Array = banner_spots()
	for index: int in range(spots.size()):
		var holder: Node3D = _holder(root, "Faixa%d" % index, spots[index][0], spots[index][1])
		_face(holder, BANNER_SIZE, int(spots[index][2]), event_title)


static func _holder(root: Node3D, node_name: String, at: Vector3, yaw: float) -> Node3D:
	var holder: Node3D = Node3D.new()
	holder.name = node_name
	holder.position = at
	holder.rotation.y = yaw
	root.add_child(holder)
	return holder


static func _face(holder: Node3D, size: Vector2, kind: int, event_title: String) -> void:
	## One printed face (banner or board) of `size`, content by kind.
	var ground: Color = BLACK if kind == Kind.ZEBRA else NAVY
	IbjjfPavilion.box(
		holder,
		"Lona",
		Vector3.ZERO,
		Vector3(size.x, size.y, 0.04),
		IbjjfPavilion.material(ground, 0.85)
	)
	IbjjfPavilion.box(
		holder,
		"Filete",
		Vector3(0.0, -size.y * 0.46, 0.005),
		Vector3(size.x, size.y * 0.05, 0.04),
		IbjjfPavilion.material(IbjjfPavilion.YELLOW, 0.8)
	)
	if kind == Kind.TITLE:
		_text(
			holder,
			"Titulo",
			event_title,
			size.y * 0.24,
			Color.WHITE,
			Vector3(0.0, size.y * 0.1, 0.03),
			size.x * 0.92
		)
		_text(
			holder,
			"Subtitulo",
			SUBTITLE,
			size.y * 0.085,
			IbjjfPavilion.YELLOW,
			Vector3(0.0, -size.y * 0.2, 0.03),
			size.x * 0.92
		)
		return
	var path: String = IbjjfMatPrint.ZEBRA_PATH if kind == Kind.ZEBRA else IbjjfMatPrint.IBJJF_PATH
	var texture: Texture2D = (
		IbjjfMatPrint.white_mark(path) if kind == Kind.ZEBRA else IbjjfMatPrint.color_mark(path)
	)
	_logo(holder, texture, Vector2(size.x * 0.9, size.y * 0.74), Vector3(0.0, size.y * 0.04, 0.03))


static func fit(aspect: float, box: Vector2) -> Vector2:
	## Largest (width, height) with `aspect` inside `box`.
	var width: float = minf(box.x, box.y * aspect)
	return Vector2(width, width / maxf(aspect, 0.01))


static func _logo(holder: Node3D, texture: Texture2D, box: Vector2, at: Vector3) -> MeshInstance3D:
	if texture == null:
		return null
	var surface: StandardMaterial3D = StandardMaterial3D.new()
	surface.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	surface.albedo_texture = texture
	surface.albedo_color = Color(0.92, 0.92, 0.92)
	surface.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	surface.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC
	var quad: QuadMesh = QuadMesh.new()
	quad.size = fit(float(texture.get_width()) / maxf(float(texture.get_height()), 1.0), box)
	quad.material = surface
	var mark: MeshInstance3D = MeshInstance3D.new()
	mark.name = "Marca"
	mark.mesh = quad
	mark.position = at
	holder.add_child(mark)
	return mark


static func _text(
	holder: Node3D,
	node_name: String,
	text: String,
	height_m: float,
	color: Color,
	at: Vector3,
	max_width_m: float
) -> Label3D:
	## Label of capital height ~`height_m`, shrunk to fit `max_width_m`.
	var label: Label3D = Label3D.new()
	label.name = node_name
	label.text = text
	label.font = sign_font()
	label.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC
	label.font_size = 96
	label.outline_size = 0
	label.modulate = color
	label.double_sided = false
	label.pixel_size = height_m / 70.0  # Barlow caps are ~70 px tall at size 96
	var width_m: float = (
		label.font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1.0, 96).x * label.pixel_size
	)
	if width_m > max_width_m:
		label.pixel_size *= max_width_m / width_m
	label.position = at
	holder.add_child(label)
	return label


static func sign_font() -> Font:
	## The broadcast face with mipmaps: far banners would shimmer without them
	## (the HUD keeps its own copy, crisp at screen size).
	if _sign_font == null:
		_sign_font = BroadcastStyle.font(true).duplicate() as Font
		if _sign_font is FontFile:
			(_sign_font as FontFile).generate_mipmaps = true
	return _sign_font


static func _build_led_wall(root: Node3D, event_title: String) -> void:
	## Emissive screen: federation mark on the left, title and tagline beside it.
	var holder: Node3D = _holder(root, "TelaLed", LED_CENTER, 0.0)
	var bezel: StandardMaterial3D = IbjjfPavilion.material(Color("#08090b"), 0.6)
	IbjjfPavilion.box(
		holder,
		"Moldura",
		Vector3(0.0, 0.0, -0.05),
		Vector3(LED_SIZE.x + 0.3, LED_SIZE.y + 0.3, 0.12),
		bezel
	)
	var screen: StandardMaterial3D = IbjjfPavilion.material(Color("#0a1c4a"), 0.4)
	screen.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	IbjjfPavilion.box(holder, "Tela", Vector3.ZERO, Vector3(LED_SIZE.x, LED_SIZE.y, 0.04), screen)
	var stripe: StandardMaterial3D = IbjjfPavilion.material(IbjjfPavilion.YELLOW, 0.4)
	stripe.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	IbjjfPavilion.box(
		holder, "Faixa", Vector3(1.4, -0.55, 0.01), Vector3(LED_SIZE.x * 0.7, 0.07, 0.04), stripe
	)
	_logo(
		holder,
		IbjjfMatPrint.color_mark(IbjjfMatPrint.IBJJF_PATH),
		Vector2(2.6, 2.6),
		Vector3(-4.3, 0.0, 0.03)
	)
	var text_width: float = LED_SIZE.x * 0.66
	_text(
		holder,
		"Titulo",
		event_title,
		0.78,
		Color(1.25, 1.25, 1.25),
		Vector3(1.4, 0.3, 0.03),
		text_width
	)
	_text(
		holder,
		"Subtitulo",
		"BLACK BELT ADULT  ·  NO-GI  ·  MAT 08 LIVE",
		0.3,
		Color(1.3, 1.1, 0.25),
		Vector3(1.4, -1.05, 0.03),
		text_width
	)


static func board_centers() -> PackedFloat32Array:
	## x of each board along the back edge of the mats, skipping the bullpen gate.
	var centers: PackedFloat32Array = PackedFloat32Array()
	var x: float = IbjjfPavilion.BLOCK_MIN.x + BOARD_SIZE.x * 0.5
	while x + BOARD_SIZE.x * 0.5 <= IbjjfPavilion.BLOCK_MAX.x + 0.01:
		if x + BOARD_SIZE.x * 0.5 < BOARD_GAP_X.x or x - BOARD_SIZE.x * 0.5 > BOARD_GAP_X.y:
			centers.append(x)
		x += BOARD_SIZE.x + 0.06
	return centers


static func _build_boards(root: Node3D, event_title: String) -> void:
	var centers: PackedFloat32Array = board_centers()
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	for index: int in range(centers.size()):
		var at: Vector3 = Vector3(centers[index], floor_y + BOARD_SIZE.y * 0.5 + 0.04, BOARD_Z)
		var holder: Node3D = _holder(root, "Placa%d" % index, at, 0.0)
		_face(holder, BOARD_SIZE, index % 3, event_title)


static func _build_podium(root: Node3D) -> void:
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	var holder: Node3D = _holder(root, "Podio", PODIUM_CENTER + Vector3(0.0, floor_y, 0.0), 0.0)
	var white: StandardMaterial3D = IbjjfPavilion.material(WHITE, 0.6)
	var blue: StandardMaterial3D = IbjjfPavilion.material(IbjjfPavilion.ROYAL_BLUE, 0.6)
	for step: Array in PODIUM_STEPS:
		var height: float = step[1]
		IbjjfPavilion.box(
			holder,
			"Degrau" + str(step[2]),
			Vector3(step[0], height * 0.5, 0.0),
			Vector3(1.25, height, 1.0),
			white
		)
		IbjjfPavilion.box(
			holder,
			"Frente" + str(step[2]),
			Vector3(step[0], height * 0.5, 0.505),
			Vector3(1.15, height - 0.08, 0.01),
			blue
		)
		_text(
			holder,
			"Lugar" + str(step[2]),
			str(step[2]),
			minf(height * 0.55, 0.3),
			Color.WHITE,
			Vector3(step[0], height * 0.5, 0.52),
			1.0
		)
	_build_backdrop(holder)


static func _build_backdrop(holder: Node3D) -> void:
	## Step-and-repeat: white wall with the federation mark in a staggered grid.
	var center: Vector3 = Vector3(0.0, BACKDROP_SIZE.y * 0.5, -1.2)
	IbjjfPavilion.box(
		holder,
		"Painel",
		center,
		Vector3(BACKDROP_SIZE.x, BACKDROP_SIZE.y, 0.06),
		IbjjfPavilion.material(WHITE, 0.8)
	)
	var texture: Texture2D = IbjjfMatPrint.color_mark(IbjjfMatPrint.IBJJF_PATH)
	if texture == null:
		return
	var first: MeshInstance3D = _logo(holder, texture, Vector2(0.62, 0.62), center)
	var placements: Array[Transform3D] = []
	for row: int in range(3):
		for column: int in range(6):
			var x: float = (column - 2.5) * 1.02 + (0.25 if row % 2 else -0.25)
			placements.append(Transform3D(Basis(), center + Vector3(x, (row - 1.0) * 0.86, 0.04)))
	IbjjfPavilion.multi(holder, "Marcas", first.mesh, placements)
	first.free()


static func exit_spots() -> Array:
	## [position on the floor, yaw] of each door, on the front and right walls.
	var high: Vector2 = IbjjfPavilion.HALL_MAX
	return [
		[Vector3(-22.0, 0.0, high.y - 0.16), PI],
		[Vector3(22.0, 0.0, high.y - 0.16), PI],
		[Vector3(high.x - 0.16, 0.0, -17.5), -PI * 0.5],
		[Vector3(high.x - 0.16, 0.0, 7.5), -PI * 0.5],
	]


static func _build_exits(root: Node3D) -> void:
	var door: StandardMaterial3D = IbjjfPavilion.material(Color("#3b3f46"), 0.5)
	door.metallic = 0.4
	var sign: StandardMaterial3D = IbjjfPavilion.material(Color("#0b3d1c"), 0.5)
	sign.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	var spots: Array = exit_spots()
	var floor_y: float = -IbjjfPavilion.MAT_THICKNESS_M
	for index: int in range(spots.size()):
		var holder: Node3D = _holder(
			root, "Saida%d" % index, spots[index][0] + Vector3(0.0, floor_y, 0.0), spots[index][1]
		)
		for leaf: float in [-0.52, 0.52]:
			IbjjfPavilion.box(
				holder,
				"Porta%d" % int(signf(leaf)),
				Vector3(leaf, 1.1, 0.0),
				Vector3(1.0, 2.2, 0.06),
				door
			)
			IbjjfPavilion.box(
				holder,
				"Barra%d" % int(signf(leaf)),
				Vector3(leaf, 1.0, 0.05),
				Vector3(0.8, 0.05, 0.04),
				IbjjfPavilion.material(Color("#b9bec6"), 0.3)
			)
		IbjjfPavilion.box(
			holder, "Placa", Vector3(0.0, 2.55, 0.03), Vector3(0.75, 0.28, 0.05), sign
		)
		_text(holder, "Texto", "EXIT", 0.17, Color(0.5, 1.6, 0.7), Vector3(0.0, 2.55, 0.06), 0.7)
