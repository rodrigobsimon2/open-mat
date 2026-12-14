extends SceneTree
## Builds the beards of the base human as parts (assets/humans/parts/human_beard_<style>.res)
## from the MakeHuman community meshes tools/blender/human_beards.py laid on the head
## (operator 13/12/2026: the painted ones looked "horríveis"). Each vertex is tied to the
## head vertices nearest to it and takes every morph of the head from them, the scanned
## faces included, so the beard follows the jaw of any face. The texture turns grey, like
## the haircuts', and takes the hair colour in HumanMaterials.beard.
## Usage: godot --headless --path godot -s tools/build_beards.gd -- <folder of human_beards.py>
## Run it again after tools/build_human_parts.gd or tools/build_face_scan.gd.

const SLOT: String = "head"
const TEXTURE: String = "res://assets/humans/textures/beard_strands_%s.png"
## Style -> source mesh and how far from the middle of the face it is kept (0 = all of it).
const STYLES: Dictionary = {
	"moustache": ["moustache", 0.0],
	"goatee": ["full", 0.034],
	"full": ["full", 0.0],
	"long": ["long", 0.0],
}
const NEAREST: int = 4
## Mean grey of the strands, HumanMaterials.STRAND_MEAN.
const STRAND_MEAN: float = 0.5


func _initialize() -> void:
	var folder: String = "".join(OS.get_cmdline_user_args().slice(0, 1))
	if not FileAccess.file_exists(folder.path_join("full.obj")):
		push_error("usage: build_beards.gd -- <folder with full.obj, full.png...>, got '%s'" % folder)
		quit(1)
		return
	var body: HumanPart = load(HumanAssembler.PARTS_DIR % "body") as HumanPart
	var brows: HumanPart = load(HumanAssembler.PARTS_DIR % "eyebrows") as HumanPart
	for style: String in STYLES:
		var source: String = STYLES[style][0]
		var arrays: Array = read_obj(FileAccess.get_file_as_string(folder.path_join(source + ".obj")), float(STYLES[style][1]))
		var part: HumanPart = _part(arrays, brows, style)
		part.morphs = [carried_morphs(arrays[Mesh.ARRAY_VERTEX], body, body.slot_index(SLOT))]
		var failure: Error = ResourceSaver.save(part, HumanAssembler.PARTS_DIR % ("beard_" + style), ResourceSaver.FLAG_COMPRESS)
		var strands: Image = grey_strands(Image.load_from_file(folder.path_join(source + ".png")))
		print("beard_%s: %d vertices (errors %d, %d)" % [style, (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).size(), failure, strands.save_png(TEXTURE % style)])
	quit()


func _part(arrays: Array, brows: HumanPart, style: String) -> HumanPart:
	## Glued to the skull like the brows: their skin, and all of the weight on their bone.
	var part: HumanPart = HumanPart.new()
	var bones: PackedInt32Array = []
	var weights: PackedFloat32Array = []
	var head_bone: int = (brows.surfaces[0][Mesh.ARRAY_BONES] as PackedInt32Array)[0]
	for vertex: int in (arrays[Mesh.ARRAY_VERTEX] as PackedVector3Array).size():
		bones.append_array([head_bone, 0, 0, 0])
		weights.append_array([1.0, 0.0, 0.0, 0.0])
	arrays[Mesh.ARRAY_BONES] = bones
	arrays[Mesh.ARRAY_WEIGHTS] = weights
	part.skin = brows.skin
	part.slots = ["human_beard_" + style]
	part.surfaces = [arrays]
	return part


static func read_obj(text: String, keep_m: float = 0.0) -> Array:
	## Mesh arrays of an OBJ with "v", "vt" and "f v/vt" lines: one vertex per pair, faces
	## fanned into Godot's clockwise triangles. With `keep_m`, only the faces within that
	## distance of x = 0. Example: read_obj("v 0 0 0\nv 1 0 0\nv 0 1 0\nvt 0 0\nf 1/1 2/1 3/1\n")
	var points: PackedVector3Array = []
	var uvs: PackedVector2Array = []
	var out: Array = [PackedVector3Array(), PackedVector2Array(), PackedInt32Array()]
	var seen: Dictionary = {}
	for line: String in text.split("\n", false):
		var fields: PackedStringArray = line.split(" ", false)
		if fields[0] == "v":
			points.append(Vector3(float(fields[1]), float(fields[2]), float(fields[3])))
		elif fields[0] == "vt":
			uvs.append(Vector2(float(fields[1]), 1.0 - float(fields[2])))
		elif fields[0] == "f":
			_add_face(fields.slice(1), points, uvs, keep_m, seen, out)
	var arrays: Array = []
	arrays.resize(Mesh.ARRAY_MAX)
	arrays[Mesh.ARRAY_VERTEX] = out[0]
	arrays[Mesh.ARRAY_TEX_UV] = out[1]
	arrays[Mesh.ARRAY_INDEX] = out[2]
	arrays[Mesh.ARRAY_NORMAL] = BuildFaceScan.smooth_normals(out[0], out[2])
	return arrays


static func _add_face(corners: PackedStringArray, points: PackedVector3Array, uvs: PackedVector2Array, keep_m: float, seen: Dictionary, out: Array) -> void:
	var middle: float = 0.0
	for corner: String in corners:
		middle += points[int(corner.get_slice("/", 0)) - 1].x / corners.size()
	if keep_m > 0.0 and absf(middle) > keep_m:
		return
	var row: PackedInt32Array = []
	for corner: String in corners:
		if not seen.has(corner):
			seen[corner] = (out[0] as PackedVector3Array).size()
			out[0].append(points[int(corner.get_slice("/", 0)) - 1])
			out[1].append(uvs[int(corner.get_slice("/", 1)) - 1])
		row.append(seen[corner])
	for third: int in range(2, row.size()):
		out[2].append_array([row[0], row[third], row[third - 1]])


static func ties(point: Vector3, anchors: PackedVector3Array) -> Array:
	## The NEAREST anchors of `point` and their shares, closer ones weighing more.
	## Example: ties(Vector3.ZERO, [Vector3.ZERO, Vector3.ONE]) -> [[0, 1], [~1.0, ~0.0]]
	var best: Array[Vector2] = []  # (distance, anchor index)
	for index: int in anchors.size():
		var distance: float = point.distance_squared_to(anchors[index])
		if best.size() < NEAREST or distance < best[-1].x:
			best.append(Vector2(distance, index))
			best.sort_custom(func(a: Vector2, b: Vector2) -> bool: return a.x < b.x)
			best.resize(mini(best.size(), NEAREST))
	var picked: PackedInt32Array = []
	var shares: PackedFloat32Array = []
	var total: float = 0.0
	for pick: Vector2 in best:
		picked.append(int(pick.y))
		shares.append(1.0 / (sqrt(pick.x) + 0.001))
		total += shares[-1]
	for index: int in shares.size():
		shares[index] /= total
	return [picked, shares]


static func carried_morphs(points: PackedVector3Array, body: HumanPart, surface: int) -> Dictionary:
	## Every morph of the body's surface, carried to `points` by their ties to it.
	var anchors: PackedVector3Array = body.mixed_arrays(surface, HumanAppearance.new().morph_weights())[Mesh.ARRAY_VERTEX]
	var tied: Array = []
	for point: Vector3 in points:
		tied.append(ties(point, anchors))
	var morphs: Dictionary = {}
	for morph: String in body.morphs[surface]:
		var carried: Array = carried(tied, body.morphs[surface][morph])
		if not (carried[0] as PackedInt32Array).is_empty():
			morphs[morph] = carried
	return morphs


static func carried(tied: Array, morph: Array) -> Array:
	## One morph ([indices, offsets, turns] of the anchors) as the same for the tied points.
	var moves: Dictionary = {}
	for row: int in (morph[0] as PackedInt32Array).size():
		moves[morph[0][row]] = morph[1][row]
	var moved: PackedInt32Array = []
	var offsets: PackedVector3Array = []
	for vertex: int in tied.size():
		var offset: Vector3 = Vector3.ZERO
		for pick: int in (tied[vertex][0] as PackedInt32Array).size():
			offset += (moves.get(tied[vertex][0][pick], Vector3.ZERO) as Vector3) * float(tied[vertex][1][pick])
		if offset.length() > 0.00005:
			moved.append(vertex)
			offsets.append(offset)
	var still: PackedVector3Array = []
	still.resize(moved.size())
	return [moved, offsets, still]


static func grey_strands(image: Image) -> Image:
	## The texture in grey with STRAND_MEAN as its mean where it is opaque, alpha kept: the
	## hair colour multiplies it.
	image.convert(Image.FORMAT_RGBA8)
	var total: float = 0.0
	var count: int = 0
	for y: int in image.get_height():
		for x: int in image.get_width():
			var pixel: Color = image.get_pixel(x, y)
			if pixel.a > 0.5:
				total += pixel.get_luminance()
				count += 1
	var gain: float = STRAND_MEAN * count / maxf(total, 0.0001)
	for y: int in image.get_height():
		for x: int in image.get_width():
			var pixel: Color = image.get_pixel(x, y)
			var grey: float = clampf(pixel.get_luminance() * gain, 0.0, 1.0)
			image.set_pixel(x, y, Color(grey, grey, grey, pixel.a))
	return image


const BuildFaceScan: Script = preload("res://tools/build_face_scan.gd")
