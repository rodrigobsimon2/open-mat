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
## How much of the skin a full beard hides.
const BEARD_COVER: float = 0.92
const TOOTH: Color = Color(0.86, 0.84, 0.8)


static var _loaded: Dictionary[String, Texture2D] = {}


static func texture(file: String) -> Texture2D:
	## Kept loaded: reading a 2048 px skin took 100 ms per fighter.
	return kept(DIR + file + ".png")


static func kept(path: String) -> Texture2D:
	## A texture by its full path, read once: every rig read the original fighter's skin
	## again before being dressed (150 ms a person; operator 14/12/2026, slow suites).
	## Example: kept("res://assets/humans/textures/trunks_normal.png")
	if not _loaded.has(path) and ResourceLoader.exists(path):
		_loaded[path] = load(path) as Texture2D
	return _loaded.get(path)


static func _from_disk(path: String) -> Texture2D:
	## A downloaded scan skin, decoded once; its folder changes with each scan.
	if path.is_empty():
		return null
	if not _loaded.has(path):
		var image: Image = Image.load_from_file(path) if FileAccess.file_exists(path) else null
		if image == null:
			return null
		image.generate_mipmaps()
		_loaded[path] = ImageTexture.create_from_image(image)
	return _loaded[path]


static func skin(look: HumanAppearance) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	var scanned: Texture2D = _from_disk(look.skin_file)
	material.albedo_texture = texture("skin_" + look.skin) if scanned == null else scanned
	material.albedo_color = look.skin_tint if scanned == null else Color.WHITE
	FighterRig.add_skin_response(material, SKIN_ROUGHNESS)
	if not look.beard.is_empty() and texture("beard_" + look.beard) != null:
		_grow_beard(material, look)
	return material


static func _grow_beard(material: StandardMaterial3D, look: HumanAppearance) -> void:
	## Facial hair as a second coat on the skin, in the hair colour, where the mask is white.
	var coat: Image = Image.create_empty(4, 4, false, Image.FORMAT_RGBA8)
	coat.fill(Color(look.hair_color.r, look.hair_color.g, look.hair_color.b, BEARD_COVER))
	material.detail_enabled = true
	material.detail_blend_mode = BaseMaterial3D.BLEND_MODE_MIX
	material.detail_uv_layer = BaseMaterial3D.DETAIL_UV_1
	material.detail_albedo = ImageTexture.create_from_image(coat)
	material.detail_mask = texture("beard_" + look.beard)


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


static func beard(look: HumanAppearance) -> Material:
	## A grown beard's strands in the hair colour. Example: beard(HumanLooks.for_character("face_00", {"beard": 4}))
	var material: StandardMaterial3D = _cards(texture("beard_strands_" + look.beard), _strand_tint(look.hair_color))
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
