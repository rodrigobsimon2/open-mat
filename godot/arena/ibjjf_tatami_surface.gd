class_name IbjjfTatamiSurface
extends RefCounted
## Vinyl "tatami finish" of the IBJJF competition mats (operator 29/11/2026:
## "tatames com malhas melhores"): fine parallel straw ribs, broken by
## staggered knots, embossed on the vinyl. One 0.5 m tile baked once at run
## time (about 1 mm per texel) as a light albedo modulation plus a normal map
## from the same height, so every spot over the hall draws a sheen on the mat.
## The original canvas weave (assets/cage/textures/mat_noize.dds, the bowl's
## mat) stays in as low-contrast irregularity. The panel colour comes from the
## MultiMesh instance (IbjjfMatPanels), so one material serves blue and yellow.
## Example: mesh.surface_set_material(0, IbjjfTatamiSurface.material())

const WEAVE_PATH: String = "res://assets/cage/textures/mat_noize.dds"
const TEXTURE_PX: int = 512
const TEXTURE_SPAN_M: float = 0.5
const RIB_PX: int = 8
const KNOT_PERIOD_PX: int = 96
const KNOT_PX: int = 4
const KNOT_STAGGER_PX: int = 37
const KNOT_DEPTH: float = 0.45
const WEAVE_STRENGTH: float = 0.18
const ALBEDO_FLOOR: float = 0.84
const NORMAL_STRENGTH: float = 3.2
const NORMAL_SCALE: float = 0.75
const ROUGHNESS: float = 0.58

static var _albedo: ImageTexture = null
static var _roughness: ImageTexture = null
static var _normal: ImageTexture = null
static var _material: StandardMaterial3D = null


static func material() -> StandardMaterial3D:
	## Shared by every panel; albedo = texture x instance colour.
	if _material != null:
		return _material
	_bake()
	_material = StandardMaterial3D.new()
	_material.vertex_color_use_as_albedo = true
	_material.vertex_color_is_srgb = true
	_material.albedo_texture = _albedo
	_material.normal_enabled = true
	_material.normal_texture = _normal
	_material.normal_scale = NORMAL_SCALE
	_material.roughness = ROUGHNESS
	_material.roughness_texture = _roughness
	_material.uv1_scale = Vector3(1.0 / TEXTURE_SPAN_M, 1.0 / TEXTURE_SPAN_M, 1.0)
	_material.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC
	return _material


static func albedo() -> ImageTexture:
	if _albedo == null:
		_bake()
	return _albedo


static func rib_height(x: int, y: int) -> float:
	## 0..1 height of the embossed straw at one texel: a rounded rib every
	## RIB_PX rows, cut by a knot every KNOT_PERIOD_PX, staggered row by row.
	var rib: float = 0.5 + 0.5 * cos(TAU * float(y % RIB_PX) / float(RIB_PX))
	var row: int = y / RIB_PX
	var along: int = (x + row * KNOT_STAGGER_PX) % KNOT_PERIOD_PX
	if along < KNOT_PX:
		rib *= KNOT_DEPTH
	return rib


static func _weave_bytes() -> PackedByteArray:
	## Luminance of the original weave resampled to the tile (empty = no file).
	var source: Texture2D = (
		load(WEAVE_PATH) as Texture2D if ResourceLoader.exists(WEAVE_PATH) else null
	)
	if source == null:
		return PackedByteArray()
	var image: Image = source.get_image()
	if image.is_compressed():
		image.decompress()
	image.resize(TEXTURE_PX, TEXTURE_PX, Image.INTERPOLATE_BILINEAR)
	image.convert(Image.FORMAT_L8)
	return image.get_data()


static func _bake() -> void:
	var weave: PackedByteArray = _weave_bytes()
	var heights: PackedByteArray = PackedByteArray()
	heights.resize(TEXTURE_PX * TEXTURE_PX)
	for y: int in range(TEXTURE_PX):
		for x: int in range(TEXTURE_PX):
			var index: int = y * TEXTURE_PX + x
			var value: float = rib_height(x, y)
			if not weave.is_empty():
				value += (float(weave[index]) / 255.0 - 0.5) * WEAVE_STRENGTH
			heights[index] = int(clampf(value, 0.0, 1.0) * 255.0)
	_albedo = _albedo_texture(heights)
	_normal = _normal_texture(heights)
	# Raised vinyl catches the raking light first. Grooves keep a matte finish.
	var finish: PackedByteArray = PackedByteArray()
	finish.resize(heights.size())
	for index: int in range(heights.size()):
		finish[index] = 255 - roundi(0.24 * heights[index])
	var image: Image = Image.create_from_data(TEXTURE_PX, TEXTURE_PX, false, Image.FORMAT_L8, finish)
	image.generate_mipmaps()
	_roughness = ImageTexture.create_from_image(image)


static func _albedo_texture(heights: PackedByteArray) -> ImageTexture:
	## The ribs only shade the colour a little: ALBEDO_FLOOR in the grooves.
	var shades: PackedByteArray = PackedByteArray()
	shades.resize(heights.size())
	for index: int in range(heights.size()):
		shades[index] = int(lerpf(ALBEDO_FLOOR, 1.0, float(heights[index]) / 255.0) * 255.0)
	var image: Image = Image.create_from_data(
		TEXTURE_PX, TEXTURE_PX, false, Image.FORMAT_L8, shades
	)
	image.generate_mipmaps()
	return ImageTexture.create_from_image(image)


static func _normal_texture(heights: PackedByteArray) -> ImageTexture:
	var image: Image = Image.create_from_data(
		TEXTURE_PX, TEXTURE_PX, false, Image.FORMAT_L8, heights
	)
	image.convert(Image.FORMAT_RGB8)
	image.bump_map_to_normal_map(NORMAL_STRENGTH)
	image.generate_mipmaps(true)
	return ImageTexture.create_from_image(image)
