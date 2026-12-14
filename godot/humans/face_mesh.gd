class_name FaceMesh
extends RefCounted
## The head the Face Scan processor fits (plan v4, sections 5 and 7): neutral
## positions, UVs, triangles and the offset of every face slider, as the game
## mixes them. version() changes whenever any of those do, so a scan made for
## another head is refused.
## Example: FaceMesh.version() -> "openmat-ac32eba5c4e50e33"

const SLOT: String = "head"
const PREFIX: String = "face_"

static var _cached: Dictionary = {}


static func data() -> Dictionary:
	## {"version", "vertices", "morphs", "surface", "blobs": {file name -> bytes}}
	if not _cached.is_empty():
		return _cached
	var part: HumanPart = load(HumanAssembler.PARTS_DIR % "body") as HumanPart
	var surface: int = part.slot_index(SLOT)
	var neutral: Dictionary = HumanAppearance.new().morph_weights()
	var arrays: Array = part.mixed_arrays(surface, neutral)
	var positions: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var names: PackedStringArray = slider_morphs(part.morphs[surface].keys())
	var deltas: PackedVector3Array = []
	for morph: String in names:
		var weights: Dictionary = neutral.duplicate()
		weights[morph] = 1.0
		var moved: PackedVector3Array = part.mixed_arrays(surface, weights)[Mesh.ARRAY_VERTEX]
		for vertex: int in positions.size():
			deltas.append(moved[vertex] - positions[vertex])
	var uvs: PackedVector2Array = arrays[Mesh.ARRAY_TEX_UV]
	var index: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var blobs: Dictionary = {
		"positions.f32": positions.to_byte_array(), "uv.f32": uvs.to_byte_array(),
		"triangles.i32": index.to_byte_array(), "deltas.f32": deltas.to_byte_array(),
	}
	var digest: HashingContext = HashingContext.new()
	digest.start(HashingContext.HASH_SHA256)
	for file: String in blobs:
		digest.update(blobs[file])
	digest.update(",".join(names).to_utf8_buffer())
	_cached = {"version": "openmat-%s" % digest.finish().hex_encode().left(16),
		"vertices": positions.size(), "morphs": names, "surface": surface, "blobs": blobs}
	return _cached


static func version() -> String:
	return data()["version"]


static func sliders() -> PackedStringArray:
	## The slider names a scan may set: "nose_width" for "face_nose_width_pos".
	var out: PackedStringArray = []
	for morph: String in data()["morphs"]:
		var slider: String = morph.trim_prefix(PREFIX).trim_suffix("_neg").trim_suffix("_pos")
		if not out.has(slider):
			out.append(slider)
	return out


static func slider_morphs(all: Array) -> PackedStringArray:
	## The "_neg"/"_pos" morphs of the face sliders; ears and scans are left out
	## (the face points never see the ears).
	var out: PackedStringArray = []
	for name: String in all:
		var slider: bool = name.begins_with(PREFIX) and (name.ends_with("_neg") or name.ends_with("_pos"))
		if slider and not name.begins_with("face_scan_") and not name.begins_with("face_ear_"):
			out.append(name)
	out.sort()
	return out
