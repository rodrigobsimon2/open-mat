extends SceneTree
## Cuts the paper around an event seal (operator, 09/12/2026: IBJJF Black
## Belt League seal on the IBJJF podiums, "deixe o fundo transparente").
## Only the white connected to the image border becomes transparent, so the
## white lettering inside the seal stays; the anti-aliased rim fades by how
## light it is. Example:
## godot --headless --path godot -s tools/build_awards_seal.gd -- \
##     ../inputs/event_seals/ibjjf_black_belt_league.png assets/venues/ibjjf/black_belt_league_seal.png

const PAPER_MIN: float = 0.9
const RIM_MIN: float = 0.55


func _initialize() -> void:
	var args: PackedStringArray = OS.get_cmdline_user_args()
	if args.size() != 2:
		push_error("Expected <source.png> <output.png>, got %s" % [args])
		quit(1)
		return
	var image: Image = Image.load_from_file(ProjectSettings.globalize_path("res://").path_join(args[0]))
	image.convert(Image.FORMAT_RGBA8)
	var paper: PackedByteArray = _paper(image)
	_cut(image, paper)
	var output: String = ProjectSettings.globalize_path("res://").path_join(args[1])
	DirAccess.make_dir_recursive_absolute(output.get_base_dir())
	image.save_png(output)
	print("seal %dx%d -> %s" % [image.get_width(), image.get_height(), args[1]])
	quit()


static func _light(color: Color) -> float:
	return minf(color.r, minf(color.g, color.b))


static func _paper(image: Image) -> PackedByteArray:
	# Flood fill of light pixels from every border pixel (4-connected).
	var width: int = image.get_width()
	var height: int = image.get_height()
	var seen: PackedByteArray = PackedByteArray()
	seen.resize(width * height)
	var stack: PackedInt32Array = PackedInt32Array()
	for x: int in range(width):
		stack.append_array([x, (height - 1) * width + x])
	for y: int in range(height):
		stack.append_array([y * width, y * width + width - 1])
	while not stack.is_empty():
		var index: int = stack[stack.size() - 1]
		stack.resize(stack.size() - 1)
		if seen[index] != 0 or _light(image.get_pixel(index % width, index / width)) < PAPER_MIN:
			continue
		seen[index] = 1
		var x: int = index % width
		if x > 0: stack.append(index - 1)
		if x < width - 1: stack.append(index + 1)
		if index >= width: stack.append(index - width)
		if index < width * (height - 1): stack.append(index + width)
	return seen


static func _cut(image: Image, paper: PackedByteArray) -> void:
	var width: int = image.get_width()
	for index: int in range(paper.size()):
		var x: int = index % width
		var y: int = index / width
		var color: Color = image.get_pixel(x, y)
		if paper[index] != 0:
			image.set_pixel(x, y, Color(color, 0.0))
		elif _touches(paper, index, width) and _light(color) > RIM_MIN:
			# Rim between paper and ink: keep the ink share of the pixel.
			color.a = clampf((1.0 - _light(color)) / (1.0 - RIM_MIN), 0.0, 1.0)
			image.set_pixel(x, y, color)


static func _touches(paper: PackedByteArray, index: int, width: int) -> bool:
	for step: int in [-1, 1, -width, width]:
		var other: int = index + step
		if other >= 0 and other < paper.size() and paper[other] != 0:
			return true
	return false
