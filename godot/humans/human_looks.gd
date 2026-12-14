class_name HumanLooks
extends RefCounted
## The generic people of the game, by the character names saves and code
## already use ("face_00".."face_11", "fighter_blue", "fighter_red"), and the
## Create A Fighter choices over them. None is a real fighter.
## Example: HumanLooks.for_character("face_03", profile.appearance())

## HAIR STYLE 1..N of Create A Fighter (0 keeps the face preset's own).
const HAIR_STYLES: PackedStringArray = [
	"", "buzz", "short01", "short02", "short04", "afro01",
	"bob01", "bob02", "braid01", "long01", "ponytail01",
]
## FACIAL HAIR 1..N of Create A Fighter (0 = shaved); tools/build_facial_hair.gd.
## The stubble is painted on the skin; the others are meshes (tools/build_beards.gd).
const BEARDS: PackedStringArray = ["stubble", "moustache", "goatee", "full", "long"]
const BLACK_HAIR: Color = Color(0.035, 0.028, 0.025)
const DARK_HAIR: Color = Color(0.09, 0.055, 0.035)
const BROWN_HAIR: Color = Color(0.2, 0.12, 0.07)
const BLOND_HAIR: Color = Color(0.5, 0.37, 0.2)
const RED_HAIR: Color = Color(0.33, 0.12, 0.05)
## race = (African, Asian, Caucasian).
const TABLE: Dictionary = {
	"fighter_blue": {
		"race": Vector3(0.1, 0.1, 0.8), "skin": "young_caucasian_male", "hair": "short02", "hair_color": DARK_HAIR,
		"muscle": 0.72, "weight": 0.5, "face": {"jaw": 0.4, "nose_bridge": 0.3, "brow_depth": 0.3},
	},
	"fighter_red": {
		"race": Vector3(0.45, 0.1, 0.45), "skin": "middleage_african_male", "hair": "buzz", "hair_color": BLACK_HAIR,
		"muscle": 0.85, "weight": 0.55, "face": {"jaw": 0.5, "chin_width": 0.4, "cheekbones": 0.3},
	},
	"face_00": {
		"race": Vector3(0.0, 0.0, 1.0), "skin": "young_caucasian_male", "hair": "short02", "hair_color": BROWN_HAIR,
		"eyes": "blue", "face": {"jaw": 0.3, "nose_length": 0.3},
	},
	"face_01": {
		"race": Vector3(1.0, 0.0, 0.0), "skin": "young_african_male", "hair": "buzz", "hair_color": BLACK_HAIR,
		"muscle": 0.85, "face": {"jaw": 0.4, "cheekbones": 0.4, "head_width": 0.2},
	},
	"face_02": {
		"race": Vector3(0.0, 1.0, 0.0), "skin": "young_asian_male", "hair": "short01", "hair_color": BLACK_HAIR,
		"face": {"cheekbones": 0.4, "jaw": -0.2},
	},
	"face_03": {
		"race": Vector3(0.25, 0.15, 0.6), "skin": "middleage_caucasian_male", "hair": "buzz", "hair_color": DARK_HAIR,
		"age": 0.58, "face": {"brow_depth": 0.4, "nose_width": 0.4, "jaw": 0.3},
	},
	"face_04": {
		"race": Vector3(0.0, 0.0, 1.0), "skin": "middleage_beard_male", "hair": "short02", "hair_color": BROWN_HAIR,
		"eyes": "green", "age": 0.6, "weight": 0.6, "face": {"head_fat": 0.2, "nose_volume": 0.3},
	},
	"face_05": {
		"race": Vector3(0.7, 0.0, 0.3), "skin": "young_african_male", "hair": "short04", "hair_color": BLACK_HAIR,
		"face": {"nose_width": -0.3, "lips_lower": 0.3, "chin_prominence": 0.3},
	},
	"face_06": {
		"race": Vector3(0.0, 0.6, 0.4), "skin": "young_asian_male", "hair": "short04", "hair_color": BLACK_HAIR,
		"eyes": "brownlight", "face": {"nose_bridge": 0.4, "jaw": 0.3},
	},
	"face_07": {
		"race": Vector3(0.0, 0.0, 1.0), "skin": "young_caucasian_male", "hair": "short01", "hair_color": RED_HAIR,
		"eyes": "grey", "face": {"nose_length": -0.3, "ear_size": 0.3, "head_width": 0.3},
	},
	"face_08": {
		"race": Vector3(0.85, 0.0, 0.15), "skin": "middleage_african_male", "hair": "afro01", "hair_color": BLACK_HAIR,
		"age": 0.57, "face": {"cheeks": -0.3, "jaw": 0.2},
	},
	"face_09": {
		"race": Vector3(0.15, 0.25, 0.6), "skin": "young_caucasian_male", "hair": "", "hair_color": DARK_HAIR,
		"muscle": 0.8, "face": {"jaw": 0.6, "ear_flap": 0.3, "nose_bridge": -0.4, "neck_width": 0.4},
	},
	"face_10": {
		"race": Vector3(0.0, 0.9, 0.1), "skin": "middleage_asian_male", "hair": "", "hair_color": BLACK_HAIR,
		"age": 0.6, "weight": 0.6, "face": {"cheeks": 0.4, "brow_height": -0.3},
	},
	"face_11": {
		"race": Vector3(0.0, 0.0, 1.0), "skin": "young_caucasian_male", "hair": "short01", "hair_color": BLOND_HAIR,
		"eyes": "blue", "face": {"chin_height": 0.3, "nose_width": -0.2, "mouth_width": 0.3},
	},
	# The operator's own face, scanned (13/12/2026; inputs/face_scans/operator.glb,
	# tools/blender/face_scan_fit.py). It is the average man the scan was fitted on, bald
	# ("pode por careca mesmo"), with the scan's morph and skin.
	"face_12": {
		"race": Vector3(0.0, 0.0, 1.0), "skin": "scan_operator", "scan": "operator", "hair": "", "hair_color": BLACK_HAIR,
		"muscle": 0.75, "weight": 0.5,
	},
}


static func for_character(character: String, colors: Dictionary = {}) -> HumanAppearance:
	## The person of that name with the Create A Fighter colours over him:
	## "skin_tint", "eyes", "hair" (colour), "hair_style", "build" (muscle,
	## weight), "face" (sliders over his own), "age" and the clothes. An unknown name gets the first face.
	var scan: Dictionary = colors.get("scan", {})
	# A scan was fitted on the average man, so it replaces the preset's head.
	var look: HumanAppearance = HumanAppearance.new() if not scan.is_empty() else from_row(TABLE.get(character, TABLE["face_00"]))
	if not scan.is_empty():
		look.face = (scan["weights"] as Dictionary).duplicate()
		look.skin_file = scan["albedo"]
		look.residual_file = scan.get("residual", "")
		look.hair = ""
	look.skin_tint = colors.get("skin_tint", Color.WHITE)
	look.hair_color = colors.get("hair", look.hair_color)
	look.hair = hair_for(int(colors.get("hair_style", 0)), look.hair)
	look.eyes = colors.get("eyes", look.eyes)
	var beard: int = int(colors.get("beard", 0))
	look.beard = BEARDS[beard - 1] if beard >= 1 and beard <= BEARDS.size() else look.beard
	look.age = clampf(look.age + float(colors.get("age", 0.0)), 0.5, 1.0)
	for slider: String in colors.get("face", {}):
		look.face[slider] = clampf(float(look.face.get(slider, 0.0)) + float(colors["face"][slider]), -1.0, 1.0)
	if colors.has("build"):
		look.muscle = (colors["build"] as Vector2).x
		look.weight = (colors["build"] as Vector2).y
	look.clothes = colors.duplicate()
	return look


static func from_row(row: Dictionary) -> HumanAppearance:
	## A person from a table's fields of HumanAppearance.
	var look: HumanAppearance = HumanAppearance.new()
	for field: String in row:
		look.set(field, row[field].duplicate() if row[field] is Dictionary else row[field])
	return look


static func hair_for(style: int, own: String) -> String:
	## Example: hair_for(0, "short02") -> "short02"; hair_for(1, "short02") -> "" (shaved)
	return HAIR_STYLES[style - 1] if style >= 1 and style <= HAIR_STYLES.size() else own


static func build_for(bulk: float) -> Vector2:
	## Muscle and weight of a fighter from his bulk (CafProfile.physique_x():
	## 0..100, 50 at 155 lb and 185 cm). Athletes: heavier means mostly more
	## muscle, until the body carries fat as well.
	## Example: build_for(50.0) -> Vector2(0.775, 0.5)
	var t: float = clampf(bulk / 100.0, 0.0, 1.0)
	return Vector2(lerpf(0.6, 0.95, t), lerpf(0.15, 0.85, t))
