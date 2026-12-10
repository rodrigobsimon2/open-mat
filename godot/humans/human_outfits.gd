class_name HumanOutfits
extends RefCounted
## Street clothes of officials and coaches: MakeHuman's CC0 suits and shoes
## fitted to the base human (tools/blender/human_outfits.py).
## Example: HumanOutfits.parts("suit") -> ["suit", "shoes_black"]

const CLOTH_ROUGHNESS: float = 0.85
const SHOE_ROUGHNESS: float = 0.5
const LONG_SLEEVES: PackedStringArray = ["head", "hands", "wrists"]
const OPEN_COLLAR: PackedStringArray = ["head", "hands", "wrists", "collar"]
const SHORT_SLEEVES: PackedStringArray = ["head", "hands", "wrists", "sleeves", "upper"]
## part = the clothes' mesh, texture = assets/humans/textures/outfit_<texture>,
## shown = the body slots left bare.
const TABLE: Dictionary = {
	"suit": {"part": "suit", "texture": "suit", "shoes": "shoes_black", "shown": LONG_SLEEVES},
	"official": {"part": "tee", "texture": "tee_black", "shoes": "shoes_black", "shown": SHORT_SLEEVES},
	"corner_blue": {"part": "tee", "texture": "tee_blue", "shoes": "shoes_white", "shown": SHORT_SLEEVES},
	"corner_red": {"part": "tee", "texture": "tee_red", "shoes": "shoes_white", "shown": SHORT_SLEEVES},
	"shirt": {"part": "shirt", "texture": "shirt", "shoes": "shoes_brown", "shown": OPEN_COLLAR},
	"striped": {"part": "striped", "texture": "striped", "shoes": "shoes_brown", "shown": OPEN_COLLAR},
	"jacket": {"part": "jacket", "texture": "jacket", "shoes": "shoes_brown", "shown": OPEN_COLLAR},
	"white_tee": {"part": "white_tee", "texture": "white_tee", "shoes": "shoes_blue", "shown": SHORT_SLEEVES},
	"woman_tee": {"part": "woman_tee", "texture": "woman_tee", "shoes": "shoes_white", "shown": SHORT_SLEEVES},
}


static func exists(outfit: String) -> bool:
	return TABLE.has(outfit)


static func parts(outfit: String) -> PackedStringArray:
	return PackedStringArray([TABLE[outfit]["part"], TABLE[outfit]["shoes"]])


static func shown(outfit: String) -> PackedStringArray:
	return TABLE[outfit]["shown"]


static func cloth(outfit: String) -> StandardMaterial3D:
	var row: Dictionary = TABLE[outfit]
	var material: StandardMaterial3D = _textured(String(row["texture"]), CLOTH_ROUGHNESS)
	# Collars, cuffs and hems show their inside.
	material.cull_mode = BaseMaterial3D.CULL_DISABLED
	var folds: Texture2D = HumanMaterials.texture("outfit_%s_normal" % row["part"])
	if folds != null:
		material.normal_enabled = true
		material.normal_texture = folds
	return material


static func shoes(outfit: String) -> StandardMaterial3D:
	return _textured(String(TABLE[outfit]["shoes"]), SHOE_ROUGHNESS)


static func _textured(file: String, roughness: float) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = HumanMaterials.texture("outfit_" + file)
	material.roughness = roughness
	return material
