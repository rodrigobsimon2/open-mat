class_name AwardsPodium
extends RefCounted
## The one awards podium of every career venue (operator, 09/12/2026: "um
## pódio padrão para todos, que fique bem dentro das arenas e só mudamos a
## textura"). One Tripo mesh and its neutral Tripo texture
## (inputs/podium_models/standard.fbx, rebuilt by tools/blender/podium_glb.py),
## one size; each event changes only the paint colours. The steps carry their numbers here because the generated textures
## misplace them, and the standard AwardsBackdrop stands behind. Example:
## AwardsPodium.place(root, Transform3D(Basis(Vector3.UP, PI), Vector3(-19.5, -0.05, 7.5)))

const GROUP: StringName = &"event_podium"
const ROOT: String = "res://assets/venues/tripo/podiums/"
const MODEL: String = "podiums/standard"
## Width fits two bronze medallists on the third step (IBJJF).
const SIZE: Vector3 = Vector3(4.2, 0.62, 1.2)
const BANNER_GAP_M: float = 0.35
const PAINT_SHADER: Shader = preload("res://arena/awards_podium.gdshader")
## Side and top colours of each event family (Tripo would not keep a
## two-colour layout on every block, 09/12/2026).
const PAINTS: Dictionary = {
	"ibjjf": [Color("#1d4cb0"), Color("#f2f2f0")],
	"ufc-opens": [Color("#141519"), Color("#c41f29")],
	"adcc": [Color("#25282e"), Color("#efefed")],
	"adcc-worlds": [Color("#8a1322"), Color("#151515")],
}
## Second, first, third from left to right, as the ceremony stands them.
const STEP_NUMBERS: Array[String] = ["2", "1", "3"]


## Places the bare podium; EventVenue.install dresses it for the event.
static func place(parent: Node3D, at: Transform3D) -> Node3D:
	var podium: Node3D = TripoVenueModel.place(parent, MODEL, at, SIZE)
	podium.name = "AwardsPodium"
	podium.add_to_group(GROUP)
	return podium


## Texture family of a ruleset; "" when the event has no awards ceremony.
static func skin(rules: BoutRules) -> String:
	match rules.venue:
		BoutRules.VENUE_ADCC_WORLDS:
			return "adcc-worlds"
		BoutRules.VENUE_ADCC_MAT:
			return "adcc"
		BoutRules.VENUE_IBJJF_MAT:
			return "ibjjf"
		BoutRules.VENUE_UFC_OPENS:
			return "ufc-opens"
	return ""


## Event texture, step numbers and banner on a placed podium.
static func dress(podium: Node3D, rules: BoutRules) -> void:
	_paint(podium, skin(rules))
	_number_steps(podium)
	AwardsBackdrop.build(podium, skin(rules), rules.event_title, -(SIZE.z * 0.5 + BANNER_GAP_M))


static func _paint(podium: Node3D, family: String) -> void:
	var look: Array = PAINTS.get(family, [])
	if look.is_empty():
		push_error("Unknown podium paint '%s', expected one of %s" % [family, PAINTS.keys()])
		return
	var paint: ShaderMaterial = ShaderMaterial.new()
	paint.shader = PAINT_SHADER
	paint.set_shader_parameter("neutral", load(ROOT + "skins/neutral_color.jpg") as Texture2D)
	paint.set_shader_parameter("side_color", look[0])
	paint.set_shader_parameter("top_color", look[1])
	for item: Node in podium.find_children("*", "MeshInstance3D", true, false):
		(item as MeshInstance3D).material_override = paint


static func _number_steps(podium: Node3D) -> void:
	for index: int in range(STEP_NUMBERS.size()):
		var x: float = (index - 1) * SIZE.x / 3.0
		var label: Label3D = _plate(STEP_NUMBERS[index])
		label.name = "StepNumber%s" % STEP_NUMBERS[index]
		podium.add_child(label)
		label.position = Vector3(x, step_height(podium, x) * 0.5, SIZE.z * 0.5 + 0.01)


static func _plate(text: String) -> Label3D:
	var label: Label3D = Label3D.new()
	label.text = text
	label.font = BroadcastStyle.font(true)
	label.font_size = 96
	label.pixel_size = 0.0017
	label.outline_size = 18
	label.outline_modulate = Color(0, 0, 0, 0.55)
	label.alpha_cut = Label3D.ALPHA_CUT_OPAQUE_PREPASS  # written to depth (AdccHallProps.venue_label)
	label.modulate = Color.WHITE
	return label


## Top of the step under local x, read from the imported mesh.
static func step_height(podium: Node3D, x: float) -> float:
	var highest: float = 0.0
	for item: Node in podium.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = item as MeshInstance3D
		var to_mesh: Transform3D = TripoVenueModel.relative_transform(mesh, podium).affine_inverse()
		var from: Vector3 = to_mesh * Vector3(x, SIZE.y * 2.0, 0)
		var to: Vector3 = to_mesh * Vector3(x, -1, 0)
		var arrays: Array = mesh.mesh.surface_get_arrays(0)
		var vertices: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
		var indices: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
		for index: int in range(0, indices.size(), 3):
			var hit: Variant = Geometry3D.segment_intersects_triangle(
				from, to, vertices[indices[index]], vertices[indices[index + 1]], vertices[indices[index + 2]]
			)
			if hit != null:
				highest = maxf(highest, (to_mesh.affine_inverse() * (hit as Vector3)).y)
	return highest
