class_name HumanAppearance
extends Resource
## Everything that makes one person out of the base human (operator
## 09/12/2026: "uma linguagem e padrão só"): body, face, skin, hair and
## clothes. Fighters, referees and coaches are all one of these;
## HumanAssembler puts it on a FighterRig.
## Example:
##   var look := HumanAppearance.new()
##   look.muscle = 0.8
##   HumanAssembler.dress(rig, look)

const NODES: PackedStringArray = ["min", "avg", "max"]
const RACES: PackedStringArray = ["african", "asian", "caucasian"]
## Morph of a scanned face (tools/build_face_scan.gd).
const SCAN_MORPH: String = "face_scan_%s"

@export_enum("male", "female") var sex: String = "male"
## MakeHuman's muscle and weight, 0 to 1 (0.5 the average man).
@export_range(0.0, 1.0) var muscle: float = 0.75
@export_range(0.0, 1.0) var weight: float = 0.5
## 0.5 is 25 years old, 1 is 90.
@export_range(0.5, 1.0) var age: float = 0.5
## Ethnic mix in RACES order; scaled to sum to 1.
@export var race: Vector3 = Vector3(0.0, 0.0, 1.0)
## Face slider -> -1..1 (tools/blender/human_shapes.py SLIDERS).
@export var face: Dictionary = {}
## Head shape -> 0..1 ("oval", "square"...).
@export var head: Dictionary = {}
## A scanned face over the head ("" none): the morph SCAN_MORPH of that id.
@export var scan: String = ""
## Texture of assets/humans/textures/skin_<skin>.png.
@export var skin: String = "young_caucasian_male"
## The player's own scanned skin in place of it: a full path (FaceCache), "" none.
@export var skin_file: String = ""
## The scan's fine correction of the head (FaceCache), "" none.
@export var residual_file: String = ""
@export var skin_tint: Color = Color.WHITE
@export var eyes: String = "brown"
## Facial hair painted over the skin (HumanLooks.BEARDS), "" for a shaved face.
@export var beard: String = ""
## Haircut part ("short01"...), "" for a shaved head.
@export var hair: String = "short02"
@export var hair_color: Color = Color(0.06, 0.045, 0.035)
## Clothes as CafProfile.appearance() gives them: "rashguard" and "trunks"
## colours, "rashguard_kit" / "trunks_kit" ids, "standard_uniform", "uniform_style".
@export var clothes: Dictionary = {}
## Street clothes (HumanOutfits) in place of the fight uniform; "" fights.
@export var outfit: String = ""


func morph_weights() -> Dictionary:
	## Morph name -> weight, MakeHuman's own interpolation (see
	## tools/blender/human_shapes.py). Zero weights are left out.
	var out: Dictionary = {}
	_add_grid(out)
	var total: float = maxf(race.x + race.y + race.z, 0.001)
	for index: int in RACES.size():
		_put(out, "%s_race_%s" % [sex, RACES[index]], race[index] / total)
	_put(out, "%s_age_old" % sex, maxf((age - 0.5) / 0.5, 0.0))
	for slider: String in face:
		var amount: float = clampf(float(face[slider]), -1.0, 1.0)
		_put(out, "face_%s_%s" % [slider, "pos" if amount > 0.0 else "neg"], absf(amount))
	for shape: String in head:
		_put(out, "head_%s" % shape, clampf(float(head[shape]), 0.0, 1.0))
	if not scan.is_empty():
		_put(out, SCAN_MORPH % scan, 1.0)
	return out


func _add_grid(out: Dictionary) -> void:
	var muscles: PackedFloat32Array = node_weights(muscle)
	var weights: PackedFloat32Array = node_weights(weight)
	for m: int in NODES.size():
		for w: int in NODES.size():
			# The average man is the mesh itself: no shape.
			if sex == "male" and m == 1 and w == 1:
				continue
			_put(out, "%s_muscle_%s_weight_%s" % [sex, NODES[m], NODES[w]], muscles[m] * weights[w])


static func node_weights(value: float) -> PackedFloat32Array:
	## Shares of the nodes 0, 0.5 and 1 that interpolate `value`.
	## Example: node_weights(0.75) -> [0, 0.5, 0.5]
	var at: float = clampf(value, 0.0, 1.0) * 2.0
	if at <= 1.0:
		return PackedFloat32Array([1.0 - at, at, 0.0])
	return PackedFloat32Array([0.0, 2.0 - at, at - 1.0])


static func _put(out: Dictionary, morph: String, amount: float) -> void:
	if amount > 0.0001:
		out[morph] = amount
