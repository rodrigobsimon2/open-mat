class_name HumanMaterials
extends RefCounted
## Skin, eyes and hair of the base human, from the CC0 MakeHuman textures
## (tools/blender/human_textures.py).
## Example: mesh.material_override = HumanMaterials.skin(look)

const DIR: String = "res://assets/humans/textures/"
const SKIN_ROUGHNESS: float = 0.6
## Dull strands: the cards have no strand normals, and a lower roughness put
## one broad plastic highlight on the whole haircut.
const HAIR_ROUGHNESS: float = 0.9
const HAIR_SPECULAR: float = 0.15
const BUZZ: String = "buzz"
const BUZZ_SHADER: Shader = preload("res://humans/buzz_cut.gdshader")
const HAIR_ALPHA_CUT: float = 0.4
## The strand textures are grey with this mean (human_textures.py GREY_MEAN).
const STRAND_MEAN: float = 0.5
const TOOTH: Color = Color(0.86, 0.84, 0.8)


static var _loaded: Dictionary[String, Texture2D] = {}


static func texture(file: String) -> Texture2D:
	## Kept loaded: reading a 2048 px skin took 100 ms per fighter.
	var path: String = DIR + file + ".png"
	if not _loaded.has(path) and ResourceLoader.exists(path):
		_loaded[path] = load(path) as Texture2D
	return _loaded.get(path)


static func skin(look: HumanAppearance) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = texture("skin_" + look.skin)
	material.albedo_color = look.skin_tint
	FighterRig.add_skin_response(material, SKIN_ROUGHNESS)
	return material


static func eyes(look: HumanAppearance) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = texture("eye_" + look.eyes)
	# The mesh wraps the iris in a cornea whose texels are transparent.
	material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR
	material.alpha_scissor_threshold = 0.5
	material.roughness = 0.25
	return material


static func teeth() -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = texture("teeth")
	material.albedo_color = TOOTH
	material.roughness = 0.35
	return material


static func eyelashes() -> StandardMaterial3D:
	return _cards(texture("eyelashes"), Color(0.05, 0.04, 0.04))


static func eyebrows(look: HumanAppearance) -> StandardMaterial3D:
	return _cards(texture("eyebrows"), _strand_tint(look.hair_color))


static func hair(look: HumanAppearance) -> Material:
	if look.hair == BUZZ:
		return buzz(look.hair_color)
	var material: StandardMaterial3D = _cards(texture("hair_" + look.hair), _strand_tint(look.hair_color))
	material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA_SCISSOR
	material.alpha_scissor_threshold = HAIR_ALPHA_CUT
	return material


static func buzz(color: Color) -> ShaderMaterial:
	## Clipped hair on the scalp. Example: buzz(Color.BLACK)
	var material: ShaderMaterial = ShaderMaterial.new()
	material.shader = BUZZ_SHADER
	material.set_shader_parameter("hair_color", color)
	return material


static func _strand_tint(color: Color) -> Color:
	return Color(color.r / STRAND_MEAN, color.g / STRAND_MEAN, color.b / STRAND_MEAN)


static func _cards(strands: Texture2D, tint: Color) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	material.albedo_texture = strands
	material.albedo_color = tint
	material.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	material.cull_mode = BaseMaterial3D.CULL_DISABLED
	material.roughness = HAIR_ROUGHNESS
	material.metallic_specular = HAIR_SPECULAR
	return material
