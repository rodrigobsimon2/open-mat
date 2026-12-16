class_name FaceManifest
extends RefCounted
## Checks a published face.json and its files before anything is decoded or
## applied (plan v4, section 7). Every method answers "" or what is wrong.
## Example: FaceManifest.error(manifest, scan_id, FaceMesh.version(), FaceMesh.sliders())

const ALBEDO: String = "face_albedo.webp"
const PREVIEW: String = "face_preview.webp"
const RESIDUAL: String = "face_residual.bin"
const MAX_BYTES: int = 8 * 1024 * 1024


static func error(manifest: Variant, scan_id: String, mesh_version: String, sliders: PackedStringArray) -> String:
	if not manifest is Dictionary or int(manifest.get("schema", 0)) != 1:
		return "schema must be 1"
	if str(manifest.get("scan_id", "")) != scan_id:
		return "scan_id %s is not the capture %s" % [manifest.get("scan_id"), scan_id]
	if str(manifest.get("mesh_version", "")) != mesh_version:
		return "made for head %s, this game has %s" % [manifest.get("mesh_version"), mesh_version]
	var fine: Variant = manifest.get("residual")
	if fine != null and not (fine is Dictionary and str(fine.get("file", "")) == RESIDUAL and int(fine.get("count", 0)) > 0):
		return "residual must be null or the file %s with its count" % RESIDUAL
	var weights: String = _weights_error(manifest.get("weights"), sliders)
	if not weights.is_empty():
		return weights
	for entry: Array in [["albedo", ALBEDO], ["preview", PREVIEW]]:
		var file: Variant = manifest.get(entry[0])
		if not file is Dictionary or str(file.get("file", "")) != entry[1]:
			return "%s must be the file %s" % [entry[0], entry[1]]
	return ""


static func _weights_error(weights: Variant, sliders: PackedStringArray) -> String:
	## Every authorised slider, zeros included, so an older scan leaves nothing behind.
	if not weights is Dictionary or weights.size() != sliders.size():
		return "weights must list the %d face sliders" % sliders.size()
	for slider: String in sliders:
		var value: Variant = weights.get(slider)
		if not (value is float or value is int) or not is_finite(float(value)) or absf(float(value)) > 1.0:
			return "weight %s must be a number from -1 to 1, got %s" % [slider, value]
	return ""


static func weights_of(manifest: Dictionary) -> Dictionary:
	## The sliders to wear: his features and how wide his head is for its height, on a head of
	## the usual size. A photo does not tell how large a head is (a near small one and a far
	## large one look alike), and the fit leaves what it cannot explain in those sliders, so
	## two scans of the same man came out 11% and 5% small (operator 15/12/2026: "o rosto
	## escaneado ainda é desproporcional em relação ao corpo, é menor"). Against a metric
	## scan of him this takes the second one from 2.9 to 1.9 mm.
	## Example: width -0.35 and height -0.27 -> width -0.04 and height 0.04
	var weights: Dictionary = (manifest["weights"] as Dictionary).duplicate()
	var wider: float = (float(weights["head_width"]) - float(weights["head_height"])) * 0.5
	weights["head_width"] = wider
	weights["head_height"] = -wider
	weights["head_depth"] = 0.0
	return weights


static func files_of(manifest: Dictionary) -> PackedStringArray:
	## The manifest keys that name a file to download.
	return ["albedo", "preview"] if manifest.get("residual") == null else ["albedo", "preview", "residual"]


static func file_error(manifest: Dictionary, key: String, bytes: PackedByteArray) -> String:
	## `key` is one of files_of().
	if bytes.is_empty() or bytes.size() > MAX_BYTES:
		return "%s has %d bytes" % [key, bytes.size()]
	var context: HashingContext = HashingContext.new()
	context.start(HashingContext.HASH_SHA256)
	context.update(bytes)
	if context.finish().hex_encode() != str(manifest[key].get("sha256", "")):
		return "%s does not match its SHA-256" % key
	if key == "residual":
		var head: Dictionary = FaceMesh.data()
		return FaceResidual.error(bytes, int(manifest[key]["count"]), head["surface"], head["vertices"])
	return ""
