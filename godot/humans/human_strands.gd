class_name HumanStrands
extends Resource
## A haircut or a beard as real strands (operator 15/12/2026: "busque nas bibliotecas
## melhores cabelos e pelos faciais, os que tem disponíveis estão horríveis"). The
## strands come from the groom library of the MPFB hair editor (CC0), cut and shaped by
## tools/strands. Only the curves are stored, as a texture: strand.gdshader
## turns each into a ribbon that faces the camera and moves every point with the head
## vertex nearest to it, so one groom follows every face.
## Example: HumanStrands.named("hair_short01").grown(rig.skeleton, head_points, Color.BLACK)

const PATH: String = "res://assets/humans/strands/%s.res"
const SHADER: Shader = preload("res://humans/strand.gdshader")
## Texels per row of the point and head textures.
const ROW: int = 1024
const POINT_BYTES: int = 8
## The bone the hair rides on, and what it fills around the head in the bind pose.
const BONE: String = "Bip Head"
const BOUNDS: AABB = AABB(Vector3(-0.3, 1.2, -0.35), Vector3(0.6, 0.75, 0.65))
## Share of the strands drawn once the head is this far (mesh LOD error in metres).
const LODS: Dictionary = {0.0016: 0.5, 0.004: 0.22, 0.009: 0.1}

## Every curve point as four whole numbers of 16 bits: where it is in BOUNDS (in 65535ths, a
## hundredth of a millimetre) and the head vertex nearest to it. As floats the haircuts took
## twice the download.
@export var points: ImageTexture
## Where the skin under the hair is painted, over the head's UV: white, as opaque as the hair is dense.
@export var coat: Image
@export var strands: int = 0
@export var per_strand: int = 0
## Ribbon width at the root, in metres.
@export var width: float = 0.0003

static var _loaded: Dictionary[String, HumanStrands] = {}
static var _coats: Dictionary[String, ImageTexture] = {}
static var _ribbons: Dictionary[Vector2i, ArrayMesh] = {}
static var _rest: ImageTexture
static var _rest_normals: ImageTexture


static func named(id: String) -> HumanStrands:
	## Kept loaded; null for an unknown groom. Example: named("beard_full").strands
	if not _loaded.has(id) and ResourceLoader.exists(PATH % id):
		_loaded[id] = load(PATH % id) as HumanStrands
	return _loaded.get(id)


static func coat_of(ids: PackedStringArray) -> ImageTexture:
	## The coats of a haircut and a beard in one mask (red channel), null when neither
	## exists. Example: coat_of(["hair_buzz", "beard_full"])
	var worn: Array[String] = []
	worn.assign(Array(ids).filter(func(id: String) -> bool: return named(id) != null))
	var key: String = "+".join(worn)
	if worn.is_empty() or _coats.has(key):
		return _coats.get(key)
	var mask: Image = null
	for id: String in worn:
		var layer: Image = named(id).coat.duplicate()
		layer.convert(Image.FORMAT_RGBA8)
		if mask == null:
			mask = Image.create_empty(layer.get_width(), layer.get_height(), false, Image.FORMAT_RGBA8)
			mask.fill(Color.BLACK)
		mask.blend_rect(layer, Rect2i(Vector2i.ZERO, layer.get_size()), Vector2i.ZERO)
	mask.convert(Image.FORMAT_L8)
	mask.generate_mipmaps()
	_coats[key] = ImageTexture.create_from_image(mask)
	return _coats[key]


static func curves_from(stored: PackedByteArray) -> ImageTexture:
	## The bytes tools/strands writes, ROW points to a line. Example: curves_from(file_bytes).get_height()
	var height: int = ceili(stored.size() / float(ROW * POINT_BYTES))
	stored.resize(ROW * height * POINT_BYTES)
	return ImageTexture.create_from_image(Image.create_from_data(ROW, height, false, Image.FORMAT_RGBA16I, stored))


func curve() -> PackedVector4Array:
	## Every point in metres with its head vertex in w, `per_strand` to a strand, roots first.
	## Slow: for tools and tests. Example: named("hair_buzz").curve()[0].y -> 1.7
	var stored: PackedByteArray = points.get_image().get_data()
	var out: PackedVector4Array = []
	for point: int in strands * per_strand:
		var at: int = point * POINT_BYTES
		var share: Vector3 = Vector3(stored.decode_u16(at), stored.decode_u16(at + 2), stored.decode_u16(at + 4)) / 65535.0
		var place: Vector3 = BOUNDS.position + share * BOUNDS.size
		out.append(Vector4(place.x, place.y, place.z, stored.decode_u16(at + 6)))
	return out


func ribbons() -> ArrayMesh:
	## `strands` strips of `per_strand` rungs. The vertices carry nothing: the shader
	## reads the curve by vertex number. Fewer strands are drawn from afar.
	var key: Vector2i = Vector2i(strands, per_strand)
	if not _ribbons.has(key):
		_ribbons[key] = _strips(strands, per_strand)
	return _ribbons[key]


static func _strips(count: int, rungs: int) -> ArrayMesh:
	var quads: int = rungs - 1
	var indices: PackedInt32Array = []
	indices.resize(count * quads * 6)
	var at: int = 0
	for strand: int in count:
		for rung: int in quads:
			var first: int = (strand * rungs + rung) * 2
			for corner: int in [0, 1, 2, 2, 1, 3]:
				indices[at] = first + corner
				at += 1
	var arrays: Array = []
	arrays.resize(Mesh.ARRAY_MAX)
	var empty: PackedVector3Array = []
	empty.resize(count * rungs * 2)
	arrays[Mesh.ARRAY_VERTEX] = empty
	arrays[Mesh.ARRAY_INDEX] = indices
	var lods: Dictionary = {}
	for error: float in LODS:
		lods[error] = indices.slice(0, int(count * float(LODS[error])) * quads * 6)
	var mesh: ArrayMesh = ArrayMesh.new()
	mesh.add_surface_from_arrays(Mesh.PRIMITIVE_TRIANGLES, arrays, [], lods)
	return mesh


static func texture_of(values: PackedVector3Array) -> ImageTexture:
	## One texel per vector, ROW to a line. Example: texture_of(head_vertices)
	var height: int = ceili(values.size() / float(ROW))
	var bytes: PackedByteArray = values.to_byte_array()
	bytes.resize(ROW * height * 12)
	return ImageTexture.create_from_image(Image.create_from_data(ROW, height, false, Image.FORMAT_RGBF, bytes))


func grown(skeleton: Skeleton3D, head: PackedVector3Array, color: Color) -> BoneAttachment3D:
	## The hair on a head: a node of the skeleton that follows its head bone.
	var holder: BoneAttachment3D = BoneAttachment3D.new()
	skeleton.add_child(holder)
	holder.bone_name = BONE
	var hair: MeshInstance3D = MeshInstance3D.new()
	hair.name = "Strands"
	hair.mesh = ribbons()
	hair.custom_aabb = BOUNDS
	hair.material_override = material(head, color)
	hair.transform = skeleton.get_bone_global_rest(skeleton.find_bone(BONE)).affine_inverse()
	holder.add_child(hair)
	return holder


func material(head: PackedVector3Array, color: Color) -> ShaderMaterial:
	## `head` is the wearer's head surface (HumanPart "body", slot "head") with his morphs.
	if _rest == null:
		var body: HumanPart = HumanAssembler.part("body")
		var plain: Array = body.surfaces[body.slot_index("head")]
		_rest = texture_of(plain[Mesh.ARRAY_VERTEX])
		_rest_normals = texture_of(plain[Mesh.ARRAY_NORMAL])
	var out: ShaderMaterial = ShaderMaterial.new()
	out.shader = SHADER
	out.set_shader_parameter("curve_points", points)
	out.set_shader_parameter("box_corner", BOUNDS.position)
	out.set_shader_parameter("box_size", BOUNDS.size)
	out.set_shader_parameter("head_rest", _rest)
	out.set_shader_parameter("head_normals", _rest_normals)
	out.set_shader_parameter("head_now", texture_of(head))
	out.set_shader_parameter("rungs", per_strand)
	out.set_shader_parameter("strands", strands)
	out.set_shader_parameter("root_width", width)
	out.set_shader_parameter("hair_color", color)
	return out
