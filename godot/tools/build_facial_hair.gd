extends SceneTree
## Paints the facial hair masks of the base human (operator 13/12/2026: "no nosso editor
## temos que deixar pelos faciais, tem lutadores que tem barba"): one grey image per
## style of HumanLooks.BEARDS in the skin's UVs, white where the hair grows, which
## HumanMaterials lays over the skin in the hair colour. The regions are measured on the
## average man's head from the tip of his nose; drawn by eye, not from a reference.
## Usage: godot --headless --path godot -s tools/build_facial_hair.gd

const SIZE: int = 2048
const OUT: String = "res://assets/humans/textures/beard_%s.png"
## Style -> strength of the moustache, the chin and the jaw with the cheeks, and how
## thick the hair is (1 = a full beard, lower = stubble).
## Only the stubble is painted: the grown beards are meshes (tools/build_beards.gd).
const STYLES: Dictionary = {"stubble": [1.0, 1.0, 1.0, 0.4]}


func _initialize() -> void:
	var part: HumanPart = load(HumanAssembler.PARTS_DIR % "body") as HumanPart
	var arrays: Array = part.mixed_arrays(part.slot_index("head"), HumanAppearance.new().morph_weights())
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var nose: Vector3 = points[0]
	for point: Vector3 in points:
		if point.z > nose.z:
			nose = point
	for style: String in STYLES:
		var weights: PackedFloat32Array = []
		for point: Vector3 in points:
			weights.append(growth(point - nose, STYLES[style]))
		var image: Image = _paint(arrays, weights, float(STYLES[style][3]))
		print("%s (error %d)" % [OUT % style, image.save_png(OUT % style)])
	quit()


static func growth(at: Vector3, style: Array) -> float:
	## How much hair grows at a point measured from the tip of the nose (x to the side, y
	## up, z forward), 0 to 1. Example: growth(Vector3(0, -0.07, -0.02), [1, 1, 1, 1]) -> 1.0
	var side: float = absf(at.x)
	var lips: float = _band(at.y, -0.050, -0.030, 0.004) * smoothstep(0.030, 0.022, side)
	var moustache: float = _band(at.y, -0.030, -0.011, 0.004) * smoothstep(0.036, 0.026, side)
	var chin: float = smoothstep(-0.048, -0.056, at.y) * smoothstep(0.036, 0.024, side)
	var line: float = -0.028 + 0.05 * smoothstep(0.03, 0.075, side)  # the beard climbs to the ear
	var jaw: float = smoothstep(line, line - 0.012, at.y) * smoothstep(-0.115, -0.095, at.z)
	var under: float = smoothstep(-0.115, -0.090, at.y)  # fades under the chin
	var grown: float = maxf(moustache * float(style[0]), maxf(chin * float(style[1]), jaw * float(style[2])))
	return grown * under * (1.0 - lips)


static func _band(value: float, low: float, high: float, edge: float) -> float:
	return smoothstep(low - edge, low + edge, value) * smoothstep(high + edge, high - edge, value)


func _paint(arrays: Array, weights: PackedFloat32Array, thickness: float) -> Image:
	var image: Image = Image.create_empty(SIZE, SIZE, false, Image.FORMAT_L8)
	var uvs: PackedVector2Array = arrays[Mesh.ARRAY_TEX_UV]
	var index: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	for corner: int in range(0, index.size(), 3):
		var a: int = index[corner]
		var b: int = index[corner + 1]
		var c: int = index[corner + 2]
		if weights[a] + weights[b] + weights[c] > 0.0:
			_fill(image, [uvs[a] * SIZE, uvs[b] * SIZE, uvs[c] * SIZE], [weights[a], weights[b], weights[c]], thickness)
	return image


func _fill(image: Image, corners: Array, weights: Array, thickness: float) -> void:
	var low: Vector2 = (corners[0] as Vector2).min(corners[1]).min(corners[2]).floor()
	var high: Vector2 = (corners[0] as Vector2).max(corners[1]).max(corners[2]).ceil()
	for y: int in range(maxi(int(low.y), 0), mini(int(high.y), SIZE - 1) + 1):
		for x: int in range(maxi(int(low.x), 0), mini(int(high.x), SIZE - 1) + 1):
			var share: Vector3 = shares(Vector2(x + 0.5, y + 0.5), corners[0], corners[1], corners[2])
			if minf(share.x, minf(share.y, share.z)) < -0.02:
				continue
			var grown: float = share.x * weights[0] + share.y * weights[1] + share.z * weights[2]
			image.set_pixel(x, y, Color.from_hsv(0.0, 0.0, clampf(grown * strand(x, y, thickness), 0.0, 1.0)))


static func shares(point: Vector2, a: Vector2, b: Vector2, c: Vector2) -> Vector3:
	## Barycentric shares of the corners at `point`. Example: shares(a, a, b, c) -> (1, 0, 0)
	var area: float = (b - a).cross(c - a)
	if is_zero_approx(area):
		return Vector3(-1, -1, -1)
	var second: float = (point - a).cross(c - a) / area
	var third: float = (b - a).cross(point - a) / area
	return Vector3(1.0 - second - third, second, third)


static func strand(x: int, y: int, thickness: float) -> float:
	## A fine grain over the shade; dots of single hairs read as dirt at game distance.
	var noise: float = float(hash(Vector2i(x, y)) % 1000) / 1000.0
	return lerpf(0.75, 1.0, noise) * thickness
