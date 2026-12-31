class_name HumanMaterials
extends RefCounted
## Skin, eyes and hair of the base human, from the CC0 MakeHuman textures
## (tools/blender/human_textures.py).
## Example: mesh.material_override = HumanMaterials.skin(look)

const DIR: String = "res://assets/humans/textures/"
const SKIN_ROUGHNESS: float = 0.6
## The brows and lashes are cards without strand normals: a lower roughness put one
## broad plastic highlight on them.
const HAIR_ROUGHNESS: float = 0.9
const HAIR_SPECULAR: float = 0.15
## The strand textures are grey with this mean (human_textures.py GREY_MEAN).
const STRAND_MEAN: float = 0.5
## How much of the skin the roots of thick hair hide.
const ROOTS_COVER: float = 0.88
const TOOTH: Color = Color(0.86, 0.84, 0.8)


## One person's textures kept in memory, the last ones worn (a skin is 22 MB there): four faces.
const PEOPLE_KEPT: int = 8

static var _loaded: Dictionary[String, Texture2D] = {}
static var _people: Dictionary[String, Texture2D] = {}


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
	## The WebP of one person (a downloaded scan, a roster athlete's photo), null when there is
	## none. The materials hold what is being worn; this only spares the next reading.
	var texture_read: Texture2D = _people.get(path)
	if texture_read == null:
		var image: Image = Image.new()
		if not FileAccess.file_exists(path) or image.load_webp_from_buffer(FileAccess.get_file_as_bytes(path)) != OK:
			return null
		image.generate_mipmaps()
		texture_read = ImageTexture.create_from_image(image)
	_people.erase(path)
	_people[path] = texture_read
	if _people.size() > PEOPLE_KEPT:
		_people.erase(_people.keys()[0])
	return texture_read


static func skin(look: HumanAppearance) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	var scanned: Texture2D = _from_disk(look.skin_file)
	material.albedo_texture = texture("skin_" + look.skin) if scanned == null else scanned
	material.albedo_color = look.skin_tint if scanned == null else Color.WHITE
	FighterRig.add_skin_response(material, SKIN_ROUGHNESS)
	_shade_roots(material, look)
	return material


static func _shade_roots(material: StandardMaterial3D, look: HumanAppearance) -> void:
	## The skin under hair and beard as a second coat in the hair colour, where they grow.
	var roots: Texture2D = HumanStrands.coat_of(look.strands())
	if roots == null:
		return
	var coat: Image = Image.create_empty(4, 4, false, Image.FORMAT_RGBA8)
	# One coat for scalp and jaw: with a beard of its own colour, the beard's (bleached
	# hair grows from dark roots).
	var roots_colour: Color = look.beard_color if look.beard_color.a > 0.0 else look.hair_color
	coat.fill(Color(roots_colour.r, roots_colour.g, roots_colour.b, ROOTS_COVER))
	material.detail_enabled = true
	material.detail_blend_mode = BaseMaterial3D.BLEND_MODE_MIX
	material.detail_uv_layer = BaseMaterial3D.DETAIL_UV_1
	material.detail_albedo = ImageTexture.create_from_image(coat)
	material.detail_mask = roots


static func eyes(look: HumanAppearance) -> StandardMaterial3D:
	var material: StandardMaterial3D = StandardMaterial3D.new()
	var own: Texture2D = _from_disk(look.eye_file)
	material.albedo_texture = texture("eye_" + look.eyes) if own == null else own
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
