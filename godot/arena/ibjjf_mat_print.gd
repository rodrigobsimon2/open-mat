class_name IbjjfMatPrint
extends RefCounted
## Marks printed on the IBJJF tatami (operator 29/11/2026: the Zebra and the
## IBJJF logos on every mat, "cada um em uma ponta"): each logo's shape in
## white from the operator's files (the IBJJF logo's blue letters would vanish
## on the royal-blue mat). Textures are built once and shared by every mat.
## The mat surface itself is IbjjfTatamiSurface / IbjjfMatPanels.
## Example: plane.material = IbjjfMatPrint.mark_material(IbjjfMatPrint.ZEBRA_PATH)

const ZEBRA_PATH: String = "res://assets/venues/ibjjf/zebra_logo.png"
const IBJJF_PATH: String = "res://assets/presentation/ibjjf-logo.svg"
const SVG_SCALE: float = 4.0

static var _white_marks: Dictionary = {}


static func white_mark(path: String) -> Texture2D:
	## The logo's shape in white, keeping its alpha (printed on the mat).
	if _white_marks.has(path):
		return _white_marks[path]
	var image: Image = _source_image(path)
	if image == null:
		return null
	image.convert(Image.FORMAT_RGBA8)
	var bytes: PackedByteArray = image.get_data()
	for index: int in range(0, bytes.size(), 4):  # RGB to white, alpha kept
		bytes[index] = 255
		bytes[index + 1] = 255
		bytes[index + 2] = 255
	image.set_data(image.get_width(), image.get_height(), false, Image.FORMAT_RGBA8, bytes)
	image.generate_mipmaps()
	var white: ImageTexture = ImageTexture.create_from_image(image)
	_white_marks[path] = white
	return white


static func _source_image(path: String) -> Image:
	## SVG marks are rasterized at SVG_SCALE so the print stays sharp up close.
	if path.ends_with(".svg"):
		var vector: Image = Image.new()
		if vector.load_svg_from_buffer(FileAccess.get_file_as_bytes(path), SVG_SCALE) == OK:
			return vector
	var source: Texture2D = load(path) as Texture2D if ResourceLoader.exists(path) else null
	if source == null:
		return null
	var image: Image = source.get_image()
	if image.is_compressed():
		image.decompress()
	image.convert(Image.FORMAT_RGBA8)
	return image


static func mark_material(path: String, opacity: float = 0.9) -> StandardMaterial3D:
	var surface: StandardMaterial3D = StandardMaterial3D.new()
	surface.albedo_texture = white_mark(path)
	surface.albedo_color = Color(1.0, 1.0, 1.0, opacity)
	surface.transparency = BaseMaterial3D.TRANSPARENCY_ALPHA
	surface.roughness = 0.85
	surface.texture_filter = BaseMaterial3D.TEXTURE_FILTER_LINEAR_WITH_MIPMAPS_ANISOTROPIC
	return surface


static func mark_aspect(path: String) -> float:
	var texture: Texture2D = white_mark(path)
	if texture == null:
		return 1.0
	return float(texture.get_width()) / maxf(float(texture.get_height()), 1.0)


static var _color_marks: Dictionary = {}


static func color_mark(path: String) -> Texture2D:
	## The logo in its own colours with mipmaps (banners, boards, backdrop);
	## SVGs are rasterized at SVG_SCALE so they stay sharp on a 9 m banner.
	if _color_marks.has(path):
		return _color_marks[path]
	var image: Image = _source_image(path)
	if image == null:
		return null
	image.generate_mipmaps()
	var texture: ImageTexture = ImageTexture.create_from_image(image)
	_color_marks[path] = texture
	return texture
