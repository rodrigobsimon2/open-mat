class_name HumanClothes
extends RefCounted
## Cloth of the base human's rash guard and fight shorts: a kit, the
## standard uniform (Open Mat and team badges) or a plain colour.
## `clothes` is CafProfile.appearance() with CafStandardUniform.appearance().
## Example: mesh.material_override = HumanClothes.rash_guard({"rashguard_kit": "kingz_brasil"})

## Lycra: lower values left shiny blotches on black (analysis/graphics_gap item 5).
const RASH_ROUGHNESS: float = 0.7
const SHORTS_ROUGHNESS: float = 0.8
## Seams, hems and folds sculpted in the Tripo (operator 10/12/2026: the plain
## uniform read as one smooth mass): `rashguard_kit relief` writes the pair
## from inputs/garment_models on the garments' own UVs, so every kit has them.
const RELIEF_PATH: String = "res://assets/humans/textures/%s_%s.png"
## How much a fold also dims the direct light, not only the ambient.
const FOLD_SHADE: float = 0.5
## Lycra lies flatter on the body than the sculpture's shirt did.
const RELIEF_DEPTH: Dictionary[String, float] = {"rashguard": 0.7, "trunks": 1.0}


## Clothes key: no rash guard, only the shorts (the ADCC allows it).
const SHIRTLESS: String = "shirtless"


static func shirtless(clothes: Dictionary) -> bool:
	## Example: HumanClothes.shirtless({"shirtless": true}) -> true
	return bool(clothes.get(SHIRTLESS, false))


## Clothes key: leggings under the shorts, "black" or "white" (the IBJJF's no-gi uniform
## allows compression shorts or leggings under the shorts in the colours of the shorts:
## black, white, black with white or the rank's colour; ibjjf.com/rule-changes-2027/no-gi-uniform,
## read through a search on 20/12/2026).
const LEGGINGS: String = "leggings"
const LEGGING_COLOURS: PackedStringArray = ["", "black", "white"]


static func leggings(clothes: Dictionary) -> String:
	## Example: HumanClothes.leggings({"leggings": "black"}) -> "black"
	var colour: String = str(clothes.get(LEGGINGS, ""))
	return colour if colour in LEGGING_COLOURS else ""


## Clothes key: the gi in place of the rash guard and the shorts, a colour of GiWear.COLOURS.
const GI: String = "gi"
## Tripo sculpture, laid on the base human and coloured by tools/blender (human_gi.py, gi_textures.py).
const GI_PATH: String = "res://assets/humans/textures/gi_%s.png"
const GI_ROUGHNESS: float = 0.88
const GI_DEPTH: float = 1.0


static func gi_colour(clothes: Dictionary) -> String:
	## "" without a gi. Example: HumanClothes.gi_colour({"gi": "blue"}) -> "blue"
	var colour: String = str(clothes.get(GI, ""))
	return colour if colour in GiWear.COLOURS else ""


static func gi(clothes: Dictionary) -> StandardMaterial3D:
	## Jacket, trousers and black belt, one texture for each colour.
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = HumanMaterials.kept(GI_PATH % gi_colour(clothes))
	material.normal_enabled = true
	material.normal_texture = HumanMaterials.kept(GI_PATH % "normal")
	material.normal_scale = GI_DEPTH
	material.roughness = GI_ROUGHNESS
	# Cotton: no sheen, and the inside of the skirt and the cuffs shows.
	material.metallic_specular = 0.2
	material.cull_mode = BaseMaterial3D.CULL_DISABLED
	return material


static func short_sleeves(clothes: Dictionary) -> bool:
	## The plain rash guard and the kits marked "short".
	var kit: String = String(clothes.get("rashguard_kit", ""))
	return not CafRashKits.exists(kit) or CafRashKits.short_sleeves(kit)


static func rash_guard(clothes: Dictionary) -> StandardMaterial3D:
	var kit: Texture2D = CafRashKits.texture(String(clothes.get("rashguard_kit", "")))
	var material: StandardMaterial3D = _cloth(clothes, kit, "rashguard", RASH_ROUGHNESS)
	# The inside of the collar and cuffs shows.
	material.cull_mode = BaseMaterial3D.CULL_DISABLED
	return material


static func shorts(clothes: Dictionary) -> StandardMaterial3D:
	var kit: Texture2D = CafTrunksKits.texture(String(clothes.get("trunks_kit", "")))
	var material: StandardMaterial3D = _cloth(clothes, kit, "trunks", SHORTS_ROUGHNESS)
	material.next_pass = CompressionShorts.lining()
	return material


static func _cloth(clothes: Dictionary, kit: Texture2D, garment: String, roughness: float) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.roughness = roughness
	var fabric: Color = clothes.get(garment, CafStandardUniform.DARK)
	if kit != null:
		material.albedo_texture = kit
	elif bool(clothes.get("standard_uniform", false)):
		material.albedo_texture = CafStandardUniform.garment_texture(int(clothes.get("uniform_style", 0)))
	else:
		material.albedo_color = fabric
	_add_relief(material, garment)
	return material


static func _add_relief(material: StandardMaterial3D, garment: String) -> void:
	material.normal_enabled = true
	material.normal_texture = HumanMaterials.kept(RELIEF_PATH % [garment, "normal"])
	material.normal_scale = RELIEF_DEPTH[garment]
	material.ao_enabled = true
	material.ao_texture = HumanMaterials.kept(RELIEF_PATH % [garment, "cavity"])
	material.ao_light_affect = FOLD_SHADE
