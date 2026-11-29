class_name CareerIcons
extends RefCounted
## Flat icons of the career mode (assets/career/icons, written by
## tools/build_career_icons.py): action tiles, status marks, medals, the
## neighbourhood gym crest and the local sponsors. Each SVG is rasterized at
## the size it is shown, so a 30 px medal and a 160 px crest are both sharp.
## Example: CareerIcons.texture("act_drill", 54.0)

const DIR: String = "res://assets/career/icons/"
const VIEWBOX_PX: float = 96.0
const MEDALS: PackedStringArray = ["medal_gold", "medal_silver", "medal_bronze"]

static var _textures: Dictionary = {}


static func path(icon: String) -> String:
	return DIR + icon + ".svg"


static func has(icon: String) -> bool:
	return FileAccess.file_exists(path(icon))


static func medal(placement: int) -> String:
	## 1 -> gold, 2 -> silver, anything else -> bronze.
	return MEDALS[clampi(placement - 1, 0, 2)]


static func texture(icon: String, size_px: float) -> Texture2D:
	## Null when the icon does not exist (callers fall back to a drawn badge).
	var key: String = "%s@%d" % [icon, roundi(size_px)]
	if _textures.has(key):
		return _textures[key]
	var result: Texture2D = _rasterize(icon, size_px) if has(icon) else null
	_textures[key] = result
	return result


static func _rasterize(icon: String, size_px: float) -> Texture2D:
	var image: Image = Image.new()
	var bytes: PackedByteArray = FileAccess.get_file_as_bytes(path(icon))
	if image.load_svg_from_buffer(bytes, maxf(size_px, 8.0) / VIEWBOX_PX) != OK:
		push_warning("CareerIcons: could not rasterize %s (expected an SVG)" % path(icon))
		return null
	return ImageTexture.create_from_image(image)
