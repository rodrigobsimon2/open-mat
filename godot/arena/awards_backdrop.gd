class_name AwardsBackdrop
extends RefCounted
## The standard panel behind the awards podium (operator, 09/12/2026: the
## stretched event banners and then the step-and-repeat looked generated;
## "tem que estar escrito atrás deles ... tem que ficar padrão"). One layout
## for every event, drawn as print textures from each organizer's own art by
## tools/awards_backdrops (HTML rendered by headless Chrome, render.sh): a
## field and one graphic, the organizer mark in the top-right slot and an
## empty title band at the top left, where this writes the event title so
## any event name fits. IBJJF hangs the Black Belt League seal in the mark
## slot (godot/tools/build_awards_seal.gd cuts its paper). Example:
## AwardsBackdrop.build(podium, "ibjjf", "IBJJF RIO NO-GI OPEN", -0.95)

const ROOT: String = "res://assets/venues/tripo/podiums/backdrops/"
const SEAL: String = "res://assets/venues/ibjjf/black_belt_league_seal.png"
## Texture layout, in metres of the 5.6 x 3.3 m print (400 px per metre).
const SIZE: Vector2 = Vector2(5.6, 3.3)
const TITLE_LEFT_M: float = 0.3
const TITLE_TOP_M: float = 0.24
const TITLE_WIDTH_M: float = 3.6
const NAME_HEIGHT_M: float = 0.3
const STAGE_HEIGHT_M: float = 0.15
const MARK_CENTER: Vector2 = Vector2(1.925, 2.71)
const MARK_SIZE: Vector2 = Vector2(1.2, 0.825)
const FONT_SIZE: int = 128
const BACK_COLOR: Color = Color("#17191d")


## Builds the panel facing +Z at local depth z behind the podium.
static func build(podium: Node3D, skin: String, title: String, z: float) -> void:
	var board: MeshInstance3D = MeshInstance3D.new()
	board.name = "EventAwardsBanner"
	var quad: QuadMesh = QuadMesh.new()
	quad.size = SIZE
	board.mesh = quad
	var print_ink: StandardMaterial3D = StandardMaterial3D.new()
	print_ink.shading_mode = BaseMaterial3D.SHADING_MODE_UNSHADED
	print_ink.albedo_texture = load(ROOT + skin + ".png") as Texture2D
	board.material_override = print_ink
	podium.add_child(board)
	board.position = Vector3(0, SIZE.y * 0.5, z)
	# A plain dark back: seen from behind, the one-sided print was not there at all
	# (operator 13/12/2026: "a placa atrás do pódio some quando vista por trás").
	var back: MeshInstance3D = MeshInstance3D.new()
	back.name = "EventAwardsBannerBack"
	back.mesh = quad
	back.material_override = IbjjfPavilion.material(BACK_COLOR, 0.8)
	board.add_child(back)
	back.rotation.y = PI
	_write_title(podium, title, z + 0.01)
	if skin == "ibjjf":
		_hang_seal(podium, z + 0.01)


## "NAME · STAGE" becomes two lines: the name, then the stage smaller.
static func _write_title(podium: Node3D, title: String, z: float) -> void:
	var parts: PackedStringArray = title.split(" · ", false, 1)
	var top: float = SIZE.y - TITLE_TOP_M
	var name: Label3D = _text(parts[0], NAME_HEIGHT_M)
	name.name = "EventAwardsTitle"
	name.set_meta("full_title", title)
	podium.add_child(name)
	name.position = Vector3(-SIZE.x * 0.5 + TITLE_LEFT_M, top, z)
	if parts.size() < 2:
		return
	var stage: Label3D = _text(parts[1], STAGE_HEIGHT_M)
	stage.name = "EventAwardsStage"
	podium.add_child(stage)
	stage.position = Vector3(-SIZE.x * 0.5 + TITLE_LEFT_M, top - NAME_HEIGHT_M * 1.45, z)


static func _hang_seal(podium: Node3D, z: float) -> void:
	var texture: Texture2D = load(SEAL) as Texture2D
	var seal: Sprite3D = Sprite3D.new()
	seal.name = "EventAwardsSeal"
	seal.texture = texture
	seal.shaded = false
	seal.pixel_size = minf(MARK_SIZE.x / texture.get_width(), MARK_SIZE.y / texture.get_height())
	seal.offset = Vector2(-texture.get_width() * 0.5, 0)  # right edge on the slot's right edge
	podium.add_child(seal)
	seal.position = Vector3(MARK_CENTER.x + MARK_SIZE.x * 0.5, MARK_CENTER.y, z)


## Top-left anchored white label with cap height height_m, shrunk to fit.
static func _text(text: String, height_m: float) -> Label3D:
	var label: Label3D = Label3D.new()
	label.text = text
	label.font = BroadcastStyle.font(true)
	label.font_size = FONT_SIZE
	label.outline_size = 0
	label.modulate = Color.WHITE
	label.double_sided = false
	label.shaded = false
	label.alpha_cut = Label3D.ALPHA_CUT_OPAQUE_PREPASS  # written to depth (AdccHallProps.venue_label)
	label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	label.vertical_alignment = VERTICAL_ALIGNMENT_TOP
	var width_px: float = label.font.get_string_size(text, HORIZONTAL_ALIGNMENT_LEFT, -1, FONT_SIZE).x
	label.pixel_size = minf(height_m / FONT_SIZE, TITLE_WIDTH_M / maxf(width_px, 1.0))
	return label
