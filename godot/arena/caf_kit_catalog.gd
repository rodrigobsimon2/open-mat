class_name CafKitCatalog
extends RefCounted
## One garment's kits (docs/kits_rashguard.md): full-colour textures baked by
## tools/rashguard_kit, listed in a manifest {"kits": [{"id", "name",
## "texture"}]} next to them. Entries whose texture is missing are skipped.
## A fighter without a kit ("") wears the plain HUE / SATURATION / BRIGHTNESS
## colour. Used by CafRashKits and CafTrunksKits.
## An entry with "event" (e.g. "ufc_bjj") and "corner" ("blue" / "red") is an
## event uniform (EventKits): never sold in the STORE nor cycled in the CAF,
## worn by both fighters at that event (operator 03/12/2026).
## Example:
##   var kits := CafKitCatalog.new("res://assets/caf/trunks_kits/", "trunks_kits.json")
##   kits.cycle("", 1)  # -> first kit id

const PLAIN_NAME: String = "PLAIN COLOR"

var _root: String
var _manifest: String
var _kits: Array = []
var _all: Array = []
var _loaded: bool = false


func _init(root: String, manifest: String) -> void:
	_root = root
	_manifest = root + manifest


func kits() -> Array:
	## Kits a fighter can own (STORE, CAF); event uniforms left out.
	_load()
	return _kits


func _load() -> void:
	if _loaded:
		return
	_loaded = true
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(_manifest))
	if not parsed is Dictionary:
		push_warning("CafKitCatalog: unreadable %s" % _manifest)
		return
	for entry: Variant in (parsed as Dictionary).get("kits", []):
		if entry is Dictionary and ResourceLoader.exists(_root + String(entry.get("texture", ""))):
			_all.append(entry)
			if String(entry.get("event", "")).is_empty():
				_kits.append(entry)


func event_kit(event: String, corner: String) -> String:
	## The uniform of `event` for that corner, "" when it has none.
	## Example: event_kit("ufc_bjj", "red") -> "ufc_bjj_red"
	_load()
	for entry: Dictionary in _all:
		if String(entry.get("event", "")) == event and String(entry.get("corner", "")) == corner:
			return String(entry["id"])
	return ""


func ids() -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Dictionary in kits():
		out.append(String(entry["id"]))
	return out


func _entry(id: String) -> Dictionary:
	_load()
	for entry: Dictionary in _all:
		if String(entry["id"]) == id:
			return entry
	return {}


func exists(id: String) -> bool:
	return not _entry(id).is_empty()


func display_name(id: String) -> String:
	return String(_entry(id).get("name", PLAIN_NAME))


func texture(id: String) -> Texture2D:
	var entry: Dictionary = _entry(id)
	return null if entry.is_empty() else load(_root + String(entry["texture"])) as Texture2D


func value(id: String, key: String, default: Variant = null) -> Variant:
	## Another field of a kit's entry, e.g. value("kingz_brasil_short", "sleeves") -> "short".
	return _entry(id).get(key, default)


func cycle(id: String, step: int) -> String:
	## Plain colour, then each kit in manifest order, wrapping round.
	var options: PackedStringArray = [""]
	options.append_array(ids())
	return options[posmod(options.find(id) + step, options.size())]
