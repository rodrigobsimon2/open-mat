class_name CafStandardUniform
extends RefCounted
## Short-sleeve rash guard and 3001 Middle fight shorts. Open Mat badges
## go on the chest and one leg, team marks on the back and opposite leg.

const DARK: Color = Color(0.10, 0.10, 0.10)
const LIGHT: Color = Color(0.94, 0.94, 0.94)
const SLEEVE_MASK: Texture2D = preload("res://assets/caf/uniform/short_sleeve_mask.png")
const OPEN_MAT_BADGE: Texture2D = preload("res://assets/caf/uniform/open-mat-badge.png")
const ATLAS_SIZE: int = 1024
const OPEN_MAT_CHEST: Rect2i = Rect2i(394, 691, 58, 52)
const OPEN_MAT_THIGH: Rect2i = Rect2i(381, 381, 42, 98)
const TEAM_BACK: Rect2i = Rect2i(-86, 672, 172, 141)
const TEAM_THIGH: Rect2i = Rect2i(573, 230, 90, 120)
## The back centerline has a six-texel UV gutter on each edge of the atlas.
const BACK_GUTTER: int = 6


static func appearance(base: Dictionary, light: bool, gym_id: String = "") -> Dictionary:
	## Fill in plain gear colours and resolve the current team's mark for a bout.
	var cloth: Color = LIGHT if light else DARK
	var out: Dictionary = {"rashguard": cloth, "trunks": cloth, "standard_uniform": true}
	out.merge(base, true)
	var path: String = CareerCatalog.gym_logo(gym_id)
	if not path.is_empty():
		out["team_logo"] = load(path) as Texture2D
	return out


static func garment_texture(team: Texture2D, fabric: Color, rash: bool) -> Texture2D:
	## Bake the marks over the selected fabric and keep the rash guard sleeve cut.
	var atlas: Image = _fabric_atlas(fabric, rash)
	_stamp(atlas, OPEN_MAT_BADGE, OPEN_MAT_CHEST if rash else OPEN_MAT_THIGH, rash)
	if team != null:
		var dark_mark: bool = CareerCatalog.is_dark_logo(team.resource_path)
		var light_fabric: bool = fabric.get_luminance() > 0.45
		var backing: Color = Color.TRANSPARENT
		if dark_mark != light_fabric:
			backing = LIGHT if dark_mark else DARK
		_stamp(atlas, team, TEAM_BACK if rash else TEAM_THIGH, rash, backing)
	atlas.generate_mipmaps()
	return ImageTexture.create_from_image(atlas)


static func _fabric_atlas(fabric: Color, rash: bool) -> Image:
	var atlas: Image = Image.create_empty(ATLAS_SIZE, ATLAS_SIZE, false, Image.FORMAT_RGBA8)
	if rash:
		var cloth: Image = Image.create_empty(ATLAS_SIZE, ATLAS_SIZE, false, Image.FORMAT_RGBA8)
		cloth.fill(fabric)
		var mask: Image = SLEEVE_MASK.get_image()
		if mask.is_compressed():
			mask.decompress()
		mask.convert(Image.FORMAT_RGBA8)
		atlas.blit_rect_mask(cloth, mask, Rect2i(Vector2i.ZERO, atlas.get_size()), Vector2i.ZERO)
	else:
		atlas.fill(fabric)
	return atlas


static func _stamp(atlas: Image, logo: Texture2D, target: Rect2i, reverse_u: bool, backing: Color = Color.TRANSPARENT) -> void:
	var mark: Image = logo.get_image()
	if mark.is_compressed():
		mark.decompress()
	mark.convert(Image.FORMAT_RGBA8)
	var bounds: Rect2i = mark.get_used_rect()
	if not bounds.has_area():
		return
	mark = mark.get_region(bounds)
	# Both rash guard islands run opposite to the viewer's horizontal axis.
	if reverse_u:
		mark.flip_x()
	var badge: Image = Image.create_empty(target.size.x, target.size.y, false, Image.FORMAT_RGBA8)
	badge.fill(backing)
	var inset: int = 10 if backing.a > 0.0 else 0
	var available: Vector2 = Vector2(target.size - Vector2i.ONE * inset)
	var scale_factor: float = minf(available.x / mark.get_width(), available.y / mark.get_height())
	var fitted: Vector2i = Vector2i(Vector2(mark.get_size()) * scale_factor).max(Vector2i.ONE)
	# The lower thigh UVs spread horizontally on the posed shorts.
	# This atlas footprint compensates for that spread in the fighter preview.
	if target == OPEN_MAT_THIGH:
		fitted = target.size
	mark.resize(fitted.x, fitted.y, Image.INTERPOLATE_LANCZOS)
	var source: Rect2i = Rect2i(Vector2i.ZERO, fitted)
	var center: Vector2i = (target.size - fitted) / 2
	if backing.a == 0.0:
		badge.blit_rect(mark, source, center)
	else:
		badge.blend_rect(mark, source, center)
	_blend_badge(atlas, badge, target.position)


static func _blend_badge(atlas: Image, badge: Image, origin: Vector2i) -> void:
	var source: Rect2i = Rect2i(Vector2i.ZERO, badge.get_size())
	if origin.x < 0:
		atlas.blend_rect(badge, source, origin + Vector2i(BACK_GUTTER, 0))
		atlas.blend_rect(badge, source, origin + Vector2i(ATLAS_SIZE - BACK_GUTTER, 0))
	else:
		atlas.blend_rect(badge, source, origin)
