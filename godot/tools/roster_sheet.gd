extends "res://tools/render_scan_views.gd"
## Offscreen contact sheet. Pass an absolute output PNG path after --.
## One row per division. Gold labels identify photo fits, white labels the draw.
##   ... -- out.png <roster cache> each head beside the athlete's photo: the neutral one of
##                                photos/neutras/ (operator 31/12/2026), or crops/<id>.png, cut
##                                from an old photo by tools/roster_scrape/faces.py
##   ... -- out.png calibration   every face preset in every skin shade, bald, for
##                                faces.py --calibrate

const CELL := Vector2i(192, 224)
const PHOTO_WIDTH := 168
## What a neutral portrait shows of the head, hair to chin, as a share of its square.
const PORTRAIT := Rect2(0.22, 0.0, 0.56, 0.747)
var columns := 15
var photos := ""
## One per cell: "body" for HumanLooks, "text", "gold" and the roster "id".
var tiles: Array[Dictionary] = []
var sheet: Image
var caption: Label


func _initialize() -> void:
	var args := OS.get_cmdline_user_args()
	out_dir = args[0]
	if args.size() > 1 and args[1] == "calibration":
		columns = CafProfile.SKIN_SHADES.size()
		_list_presets()
	else:
		photos = args[1] if args.size() > 1 else ""
		columns = 8 if not photos.is_empty() else 15
		_list_roster()
	var rows := ceili(float(tiles.size()) / columns)
	sheet = Image.create_empty(columns * _pitch(), rows * CELL.y, false, Image.FORMAT_RGBA8)
	look = HumanAppearance.new()
	_build_scene()
	view.size = CELL
	camera.fov = 26
	camera.position.y += 0.012
	caption = Label.new()
	caption.size = Vector2(CELL.x, 26)
	caption.position.y = CELL.y - 26
	caption.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	caption.add_theme_stylebox_override("normal", _background())
	view.add_child(caption)
	_show_tile(0)


func _pitch() -> int:
	return CELL.x + (PHOTO_WIDTH if not photos.is_empty() else 0)


func _list_roster() -> void:
	for row: Dictionary in CareerRoster.all():
		var overrides := CareerRoster.look_for(row.id)
		tiles.append({"body": RivalBody.of(row.name, row.weight_kg, overrides), "text": row.name,
				"gold": not overrides.is_empty(), "id": row.id})


func _list_presets() -> void:
	for preset in CafProfile.FACE_COUNT:
		for shade in CafProfile.SKIN_SHADES.size():
			tiles.append({"body": {"character": "face_%02d" % preset, "skin_tint": CafProfile.SKIN_SHADES[shade],
					"hair_style": 1, "beard": 0}, "text": "%d / %d" % [preset, shade], "gold": false, "id": ""})


func _background() -> StyleBoxFlat:
	var style := StyleBoxFlat.new()
	style.bg_color = Color("17212e")
	return style


func _show_tile(index: int) -> void:
	var tile := tiles[index]
	var body: Dictionary = tile.body
	look = HumanLooks.for_character(body.character, body)
	var weights := look.morph_weights()
	_wear(weights)
	var points := HumanAssembler.head_points(look, weights)
	for id: String in look.strands():
		var groom := HumanStrands.named(id)
		var hair := MeshInstance3D.new()
		hair.mesh = groom.ribbons()
		hair.custom_aabb = HumanStrands.BOUNDS
		hair.material_override = groom.material(points, look.strand_color(id))
		hair.position = -HEAD_CENTRE
		head.add_child(hair)
		skin.append(hair)
	caption.text = tile.text
	caption.modulate = Color("ffcc66") if tile.gold else Color.WHITE
	caption.add_theme_font_size_override("font_size", 12 if caption.text.length() > 19 else 15)


func _process(_delta: float) -> bool:
	if frame >= 0:
		var image := view.get_texture().get_image()
		var corner := Vector2i(frame % columns * _pitch(), floori(float(frame) / columns) * CELL.y)
		_blit_photo(str(tiles[frame].id), corner)
		sheet.blit_rect(image, Rect2i(Vector2i.ZERO, CELL), corner + Vector2i(_pitch() - CELL.x, 0))
		if frame + 1 == tiles.size():
			quit(0 if sheet.save_png(out_dir) == OK else 1)
			return false
		_show_tile(frame + 1)
	frame += 1
	return false


func _blit_photo(id: String, corner: Vector2i) -> void:
	var photo := photo_of(photos, id) if not photos.is_empty() else null
	if photo == null:
		return
	photo.convert(Image.FORMAT_RGBA8)
	sheet.blit_rect(photo, Rect2i(0, 0, PHOTO_WIDTH, CELL.y), corner)


static func photo_of(cache: String, id: String) -> Image:
	## The athlete's photo at the size of a cell, null when there is none.
	## Example: photo_of("/repo/analysis/cache/roster", "middle_07").get_size() -> (168, 224)
	for kind: String in ["png", "jpg"]:
		var path := cache.path_join("photos/neutras/%s.%s" % [id, kind])
		if FileAccess.file_exists(path):
			var whole := Image.load_from_file(path)
			var side := Vector2(whole.get_size())
			var head_only := whole.get_region(Rect2i(PORTRAIT.position * side, PORTRAIT.size * side))
			head_only.resize(PHOTO_WIDTH, CELL.y, Image.INTERPOLATE_LANCZOS)
			return head_only
	var cut := cache.path_join("crops/%s.png" % id)
	return Image.load_from_file(cut) if FileAccess.file_exists(cut) else null
