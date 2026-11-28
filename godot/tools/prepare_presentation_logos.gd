extends SceneTree
## Converts the operator's presentation logos into trimmed RGBA PNGs with
## transparent backgrounds and anti-aliased edges:
## - open-mat-logo.jpg -> open-mat-logo.png (strips the charcoal radial backdrop
##   outside the black-bordered emblem and wordmark);
## - ufc-bjj-logo.jpg -> ufc-bjj-logo.png (unmixes red/white logo from black);
## - adcc-logo.jpg -> adcc-logo.png (unmixes red/white emblem and lettering from black);
## - one-championship-logo.png -> one-championship-logo.png (unmixes white logo from black).
## Run: godot --headless --path godot -s tools/prepare_presentation_logos.gd

const DIR: String = "res://assets/presentation/"
const PAD_PX: int = 12


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_process_unmixed_black("ufc-bjj-logo.jpg", "ufc-bjj-logo.png", false)
	_process_unmixed_black("one-championship-logo.png", "one-championship-logo.png", true)
	_process_unmixed_black("adcc-logo.jpg", "adcc-logo.png", false)
	_process_open_mat("open-mat-logo.jpg", "open-mat-logo.png")
	print("presentation logos prepared")
	quit(0)


func _load_rgba(filename: String) -> Image:
	var global_path: String = ProjectSettings.globalize_path(DIR + filename)
	var image: Image = Image.load_from_file(global_path)
	image.convert(Image.FORMAT_RGBA8)
	return image


func _save_trimmed(image: Image, out_filename: String) -> void:
	var width: int = image.get_width()
	var height: int = image.get_height()
	var min_x: int = width
	var min_y: int = height
	var max_x: int = -1
	var max_y: int = -1
	for y: int in range(height):
		for x: int in range(width):
			if image.get_pixel(x, y).a > 0.02:
				min_x = mini(min_x, x)
				min_y = mini(min_y, y)
				max_x = maxi(max_x, x)
				max_y = maxi(max_y, y)
	if max_x < min_x or max_y < min_y:
		image.save_png(ProjectSettings.globalize_path(DIR + out_filename))
		return
	var left: int = maxi(0, min_x - PAD_PX)
	var top: int = maxi(0, min_y - PAD_PX)
	var right: int = mini(width - 1, max_x + PAD_PX)
	var bottom: int = mini(height - 1, max_y + PAD_PX)
	var cropped: Image = image.get_region(Rect2i(left, top, right - left + 1, bottom - top + 1))
	cropped.save_png(ProjectSettings.globalize_path(DIR + out_filename))


func _process_unmixed_black(src_name: String, dst_name: String, pure_white: bool) -> void:
	var image: Image = _load_rgba(src_name)
	var width: int = image.get_width()
	var height: int = image.get_height()
	for y: int in range(height):
		for x: int in range(width):
			var c: Color = image.get_pixel(x, y)
			var peak: float = maxf(c.r, maxf(c.g, c.b))
			var alpha: float = clampf((peak - 0.06) / 0.84, 0.0, 1.0)
			alpha = alpha * alpha * (3.0 - 2.0 * alpha)
			if alpha <= 0.001:
				image.set_pixel(x, y, Color(0.0, 0.0, 0.0, 0.0))
			elif pure_white:
				image.set_pixel(x, y, Color(1.0, 1.0, 1.0, alpha))
			else:
				var inv: float = 1.0 / maxf(alpha, 0.05)
				image.set_pixel(
					x,
					y,
					Color(
						clampf(c.r * inv, 0.0, 1.0),
						clampf(c.g * inv, 0.0, 1.0),
						clampf(c.b * inv, 0.0, 1.0),
						alpha
					)
				)
	_save_trimmed(image, dst_name)


func _process_open_mat(src_name: String, dst_name: String) -> void:
	var image: Image = _load_rgba(src_name)
	var width: int = image.get_width()
	var height: int = image.get_height()
	var visited: PackedByteArray = PackedByteArray()
	visited.resize(width * height)
	var queue: PackedInt32Array = PackedInt32Array()
	for x: int in range(width):
		_try_enqueue_gray_bg(image, visited, queue, x, 0, width)
		_try_enqueue_gray_bg(image, visited, queue, x, height - 1, width)
	for y: int in range(height):
		_try_enqueue_gray_bg(image, visited, queue, 0, y, width)
		_try_enqueue_gray_bg(image, visited, queue, width - 1, y, width)
	var head: int = 0
	while head < queue.size():
		var idx: int = queue[head]
		head += 1
		var cx: int = idx % width
		var cy: int = idx / width
		if cx > 0:
			_try_enqueue_gray_bg(image, visited, queue, cx - 1, cy, width)
		if cx + 1 < width:
			_try_enqueue_gray_bg(image, visited, queue, cx + 1, cy, width)
		if cy > 0:
			_try_enqueue_gray_bg(image, visited, queue, cx, cy - 1, width)
		if cy + 1 < height:
			_try_enqueue_gray_bg(image, visited, queue, cx, cy + 1, width)
	_apply_open_mat_alpha(image, visited, width, height)
	_save_trimmed(image, dst_name)


static func _try_enqueue_gray_bg(
	image: Image, visited: PackedByteArray, queue: PackedInt32Array, x: int, y: int, width: int
) -> void:
	var idx: int = y * width + x
	if visited[idx] != 0:
		return
	var c: Color = image.get_pixel(x, y)
	var peak: float = maxf(c.r, maxf(c.g, c.b))
	var trough: float = minf(c.r, minf(c.g, c.b))
	if peak >= 0.115 and peak <= 0.36 and (peak - trough) <= 0.065:
		visited[idx] = 1
		queue.append(idx)


static func _apply_open_mat_alpha(
	image: Image, visited: PackedByteArray, width: int, height: int
) -> void:
	for y: int in range(height):
		for x: int in range(width):
			var idx: int = y * width + x
			if visited[idx] == 1:
				image.set_pixel(x, y, Color(0.0, 0.0, 0.0, 0.0))
				continue
			var bg_neighbors: int = 0
			for offset: Vector2i in [
				Vector2i(-1, 0), Vector2i(1, 0), Vector2i(0, -1), Vector2i(0, 1)
			]:
				var nx: int = clampi(x + offset.x, 0, width - 1)
				var ny: int = clampi(y + offset.y, 0, height - 1)
				if visited[ny * width + nx] == 1:
					bg_neighbors += 1
			if bg_neighbors > 0:
				var c: Color = image.get_pixel(x, y)
				var peak: float = maxf(c.r, maxf(c.g, c.b))
				var alpha: float = clampf((0.16 - peak) / 0.08, 0.25, 0.92)
				image.set_pixel(x, y, Color(0.0, 0.0, 0.0, alpha))
