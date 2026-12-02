class_name CafRashKits
extends RefCounted
## Rash guard kits (docs/kits_rashguard.md): full-colour textures baked by
## tools/rashguard_kit from a front | back sheet onto the rash guard UVs of
## rashguard_01 (the rg mesh every CAF face wears). Listed in
## assets/caf/rash_kits/rash_kits.json; a fighter without a kit ("") wears the
## plain HUE / SATURATION / BRIGHTNESS colour.
## Example:
##   CafRashKits.ids()                   # -> ["kingz_brasil"]
##   CafRashKits.texture("kingz_brasil") # -> Texture2D, null when missing

const ROOT: String = "res://assets/caf/rash_kits/"
const MANIFEST: String = ROOT + "rash_kits.json"
const PLAIN_NAME: String = "PLAIN COLOR"

static var _kits: Array = []
static var _loaded: bool = false


static func kits() -> Array:
	if not _loaded:
		_loaded = true
		var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(MANIFEST))
		if parsed is Dictionary:
			for entry: Variant in (parsed as Dictionary).get("kits", []):
				if entry is Dictionary and ResourceLoader.exists(ROOT + String(entry.get("texture", ""))):
					_kits.append(entry)
		else:
			push_warning("CafRashKits: unreadable %s" % MANIFEST)
	return _kits


static func ids() -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Dictionary in kits():
		out.append(String(entry["id"]))
	return out


static func _entry(id: String) -> Dictionary:
	for entry: Dictionary in kits():
		if String(entry["id"]) == id:
			return entry
	return {}


static func exists(id: String) -> bool:
	return not _entry(id).is_empty()


static func display_name(id: String) -> String:
	return String(_entry(id).get("name", PLAIN_NAME))


static func texture(id: String) -> Texture2D:
	var entry: Dictionary = _entry(id)
	return null if entry.is_empty() else load(ROOT + String(entry["texture"])) as Texture2D


static func cycle(id: String, step: int) -> String:
	## Plain colour, then each kit in manifest order, wrapping round.
	var options: PackedStringArray = [""]
	options.append_array(ids())
	return options[posmod(options.find(id) + step, options.size())]
