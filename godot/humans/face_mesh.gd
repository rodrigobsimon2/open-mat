class_name FaceMesh
extends RefCounted
## The head the Face Scan processor fits (plan v4, sections 5 and 7): neutral
## positions, UVs, triangles and the offset of every face slider, as the game
## mixes them. version() changes whenever any of those do, so a scan made for
## another head is refused.
## Example: FaceMesh.version() -> "openmat-ac32eba5c4e50e33"

const SLOT: String = "head"
const PREFIX: String = "face_"
const EYES: String = "eyes"
## Three 32-bit floats.
const BYTES_PER_POINT: int = 12

static var _cached: Dictionary = {}


static func data() -> Dictionary:
	## {"version", "vertices", "morphs", "surface", "blobs": {file name -> bytes}}
	if not _cached.is_empty():
		return _cached
	var part: HumanPart = load(HumanAssembler.PARTS_DIR % "body") as HumanPart
	var surface: int = part.slot_index(SLOT)
	var names: PackedStringArray = slider_morphs(part.morphs[surface].keys())
	var blobs: Dictionary = _blobs(part, surface, names)
	var digest: HashingContext = HashingContext.new()
	digest.start(HashingContext.HASH_SHA256)
	for file: String in blobs:
		digest.update(blobs[file])
	digest.update(",".join(names).to_utf8_buffer())
	_cached = {"version": "openmat-%s" % digest.finish().hex_encode().left(16),
		"vertices": (blobs["positions.f32"] as PackedByteArray).size() / BYTES_PER_POINT, "morphs": names, "surface": surface, "blobs": blobs}
	return _cached


static func eyes() -> Dictionary:
	## The eyeballs in the same layout, for the processor's preview: {file name -> bytes}.
	## They are not part of version(): a scan never changes them.
	## Example: FaceMesh.eyes()["eyes_positions.f32"]
	var part: HumanPart = load(HumanAssembler.PARTS_DIR % EYES) as HumanPart
	var blobs: Dictionary = _blobs(part, 0, data()["morphs"])
	var out: Dictionary = {}
	for file: String in blobs:
		out["%s_%s" % [EYES, file]] = blobs[file]
	return out


static func _blobs(part: HumanPart, surface: int, names: PackedStringArray) -> Dictionary:
	## Neutral positions, UVs, triangles and each morph's offsets of one surface.
	var neutral: Dictionary = HumanAppearance.new().morph_weights()
	var arrays: Array = part.mixed_arrays(surface, neutral)
	var positions: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var deltas: PackedVector3Array = []
	for morph: String in names:
		var weights: Dictionary = neutral.duplicate()
		weights[morph] = 1.0
		var moved: PackedVector3Array = part.mixed_arrays(surface, weights)[Mesh.ARRAY_VERTEX]
		for vertex: int in positions.size():
			deltas.append(moved[vertex] - positions[vertex])
	return {
		"positions.f32": positions.to_byte_array(), "uv.f32": (arrays[Mesh.ARRAY_TEX_UV] as PackedVector2Array).to_byte_array(),
		"triangles.i32": (arrays[Mesh.ARRAY_INDEX] as PackedInt32Array).to_byte_array(), "deltas.f32": deltas.to_byte_array(),
	}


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
