extends SceneTree
## Makes the gi versions of the operator's IBJJF banners: the plate that says NO (SEM on the
## Brasileiro's) is painted over with what is around it, and the one that says GI stays.
## Usage: godot --headless --path godot -s tools/build_gi_banners.gd

const FOLDER: String = "res://assets/career/events/"
## The plate, in shares of the picture's size: x, y, width, height.
const PLATES: Dictionary = {
	"ibjjf_open": Rect2(0.796, 0.320, 0.176, 0.177),
	"ibjjf_euros": Rect2(0.698, 0.498, 0.110, 0.0885),
	"ibjjf_pans": Rect2(0.630, 0.539, 0.088, 0.0715),
	"ibjjf_brasileiros": Rect2(0.627, 0.537, 0.149, 0.0855),
	"ibjjf_worlds": Rect2(0.700, 0.400, 0.122, 0.098),
}

## Pixels painted around the plate: its rim and shadow go with it.
const RIM: int = 6


func _initialize() -> void:
	for banner: String in PLATES:
		var picture: Image = Image.load_from_file(ProjectSettings.globalize_path(FOLDER + banner + ".png"))
		picture.convert(Image.FORMAT_RGB8)
		var share: Rect2 = PLATES[banner]
		var size: Vector2 = Vector2(picture.get_size())
		paint_over(picture, Rect2i(Vector2i(share.position * size), Vector2i(share.size * size)))
		var failure: Error = picture.save_png(FOLDER + banner + "_gi.png")
		print("%s_gi.png (error %d)" % [banner, failure])
	quit()


static func paint_over(picture: Image, plate: Rect2i) -> void:
	## Each row runs from the colour on the left of the plate to the one on its right.
	var area: Rect2i = plate.grow(RIM).intersection(Rect2i(Vector2i.ZERO, picture.get_size()))
	for y: int in range(area.position.y, area.end.y):
		var left: Color = picture.get_pixel(maxi(area.position.x - 1, 0), y)
		var right: Color = picture.get_pixel(mini(area.end.x, picture.get_width() - 1), y)
		for x: int in range(area.position.x, area.end.x):
			picture.set_pixel(x, y, left.lerp(right, float(x - area.position.x) / float(area.size.x)))
