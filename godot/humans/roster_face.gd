class_name RosterFace
extends RefCounted
## Optional face assets of a roster id, independent of the rival's build and wardrobe.
## What no slider reproduces of a roster athlete's head, a FaceResidual written by
## tools/roster_scrape/faces.py from the head MICA rebuilt of his photos.
const ROOT: String = "res://assets/career/faces/"
const SHAPES: String = ROOT + "%s.bin"
## A whole face from one neutral photo (operator 30/12/2026): the skin and the eyes painted
## from it, beside a SHAPES file that also moves the eyeballs and the lashes.
const PHOTO_SKIN: String = ROOT + "%s.webp"
const PHOTO_EYE: String = ROOT + "%s_eye.webp"
## What a drawn face has and a photo's face brings with it.
const DRAWN: PackedStringArray = ["skin_tint", "eyes", "beard_color", "residual", "face"]

## Calibration, operator 31/12/2026. Ethan's mould moved the nape 47 mm at the collar.
## Keep neck and shoulder vertices on the body and ease into the skull by rig influence.
const NECK: float = 0.45
const SKULL: float = 0.95
static var _mask: PackedFloat32Array = []


static func apply(body: Dictionary, id: Variant) -> void:
	## Example: apply(body, "light_13"). Keep the drawn face if the shape is absent.
	if (
		not id is String
		or not str(id).is_valid_filename()
		or not FileAccess.file_exists(SHAPES % id)
	):
		return
	if not FileAccess.file_exists(PHOTO_SKIN % id):
		body["residual"] = SHAPES % id
		return
	for key: String in DRAWN:
		body.erase(key)
	body["beard"] = 0
	body["scan"] = {
		"weights": {}, "albedo": PHOTO_SKIN % id, "residual": SHAPES % id, "eye": PHOTO_EYE % id
	}


static func fitted(path: String, body: HumanPart) -> PackedByteArray:
	## Example: fitted(SHAPES % "light_13", HumanAssembler.part("body")).
	## Only the neutral mould spans the neck. Preserve scans and legacy slider corrections.
	var bytes: PackedByteArray = FileAccess.get_file_as_bytes(path)
	if not path.begins_with(ROOT) or not FileAccess.file_exists(path.get_basename() + ".webp"):
		return bytes
	if _mask.is_empty():
		_mask = _head_mask(body)
	for row: int in bytes.decode_u32(4):
		var at: int = FaceResidual.HEADER + FaceResidual.RECORD * row
		if bytes.decode_u32(at) != FaceResidual.SURFACES["head"]:
			continue
		var weight: float = _mask[bytes.decode_u32(at + 4)]
		if weight == 1.0:
			continue
		for axis: int in 3:
			var offset: int = at + 8 + axis * 4
			bytes.encode_float(offset, bytes.decode_float(offset) * weight)
	return bytes


static func _head_mask(body: HumanPart) -> PackedFloat32Array:
	var arrays: Array = body.surfaces[body.slot_index("head")]
	var bones: PackedInt32Array = arrays[Mesh.ARRAY_BONES]
	var weights: PackedFloat32Array = arrays[Mesh.ARRAY_WEIGHTS]
	var mask: PackedFloat32Array = []
	mask.resize(arrays[Mesh.ARRAY_VERTEX].size())
	for i: int in bones.size():
		if body.skin.get_bind_name(bones[i]) == &"Bip Head":
			mask[i / 4] = smoothstep(NECK, SKULL, weights[i])
	return mask
