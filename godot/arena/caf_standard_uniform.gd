class_name CafStandardUniform
extends RefCounted
## Short-sleeve rash guard and fight shorts. Open Mat badges go on the chest
## and one leg, team marks on the back and opposite leg. The rectangles are
## in the base human's kit UVs (assets/humans/base_body.json "kit_uv"): the
## rash guard's front over its back, the shorts' front beside their back,
## every island upright as the viewer sees it.

const DARK: Color = Color(0.10, 0.10, 0.10)
const LIGHT: Color = Color(0.94, 0.94, 0.94)
const OPEN_MAT_BADGE: Texture2D = preload("res://assets/caf/uniform/open-mat-badge.png")
const ATLAS_SIZE: int = 1024
const OPEN_MAT_CHEST: Rect2i = Rect2i(553, 123, 60, 54)
const OPEN_MAT_THIGH: Rect2i = Rect2i(366, 520, 60, 54)
const TEAM_BACK: Rect2i = Rect2i(426, 580, 172, 141)
const TEAM_THIGH: Rect2i = Rect2i(71, 480, 90, 120)

static var _baked: Dictionary[String, Texture2D] = {}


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
	## The marks over the selected fabric, baked once per team and colour.
	var key: String = "%s|%s|%s" % [team.resource_path if team != null else "", fabric.to_html(), rash]
	if not _baked.has(key):
		_baked[key] = _bake(team, fabric, rash)
	return _baked[key]


static func _bake(team: Texture2D, fabric: Color, rash: bool) -> Texture2D:
	var atlas: Image = Image.create_empty(ATLAS_SIZE, ATLAS_SIZE, false, Image.FORMAT_RGBA8)
	atlas.fill(fabric)
	_stamp(atlas, OPEN_MAT_BADGE, OPEN_MAT_CHEST if rash else OPEN_MAT_THIGH)
	if team != null:
		var dark_mark: bool = CareerCatalog.is_dark_logo(team.resource_path)
		var light_fabric: bool = fabric.get_luminance() > 0.45
		var backing: Color = Color.TRANSPARENT
		if dark_mark != light_fabric:
			backing = LIGHT if dark_mark else DARK
		_stamp(atlas, team, TEAM_BACK if rash else TEAM_THIGH, backing)
	atlas.generate_mipmaps()
	return ImageTexture.create_from_image(atlas)


static func _stamp(atlas: Image, logo: Texture2D, target: Rect2i, backing: Color = Color.TRANSPARENT) -> void:
	var mark: Image = logo.get_image()
	if mark.is_compressed():
		mark.decompress()
	mark.convert(Image.FORMAT_RGBA8)
	var bounds: Rect2i = mark.get_used_rect()
	if not bounds.has_area():
		return
	mark = mark.get_region(bounds)
	var badge: Image = Image.create_empty(target.size.x, target.size.y, false, Image.FORMAT_RGBA8)
	badge.fill(backing)
	var inset: int = 10 if backing.a > 0.0 else 0
	var available: Vector2 = Vector2(target.size - Vector2i.ONE * inset)
	var scale_factor: float = minf(available.x / mark.get_width(), available.y / mark.get_height())
	var fitted: Vector2i = Vector2i(Vector2(mark.get_size()) * scale_factor).max(Vector2i.ONE)
	mark.resize(fitted.x, fitted.y, Image.INTERPOLATE_LANCZOS)
	var source: Rect2i = Rect2i(Vector2i.ZERO, fitted)
	var center: Vector2i = (target.size - fitted) / 2
	if backing.a == 0.0:
		badge.blit_rect(mark, source, center)
	else:
		badge.blend_rect(mark, source, center)
	atlas.blend_rect(badge, Rect2i(Vector2i.ZERO, badge.get_size()), target.position)
