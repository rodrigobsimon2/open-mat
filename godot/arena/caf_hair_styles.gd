class_name CafHairStyles
extends RefCounted
## The Create A Fighter haircuts exported by tools/export_caf_hair_styles.py:
## each face record with only its hair item (category 3, slot 0) replaced and
## its skin atlas recomposed, as the original builds a fighter from his record.
## Style 0 is the face's own haircut (the character as exported); styles 1..N
## are the list of assets/caf/hair/hair_styles.json, shown as STYLE 01..N.
## Example:
##   CafHairStyles.count()                     # -> 12
##   CafHairStyles.skin_path("face_03", 2)     # -> res://assets/caf/hair/face_03_hair_00005_skin.png

const ROOT: String = "res://assets/caf/hair/"
const MANIFEST: String = ROOT + "hair_styles.json"

static var _styles: Array = []
static var _loaded: bool = false


static func styles() -> Array:
	if not _loaded:
		_loaded = true
		var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(MANIFEST))
		if parsed is Dictionary:
			_styles = (parsed as Dictionary).get("styles", [])
		else:
			push_warning("CafHairStyles: unreadable %s; run tools/export_caf_hair_styles.py" % MANIFEST)
	return _styles


static func count() -> int:
	return styles().size()


static func _entry(style: int) -> Dictionary:
	if style < 1 or style > count():
		return {}
	return styles()[style - 1]


static func skin_path(character: String, style: int) -> String:
	## The face's atlas with that haircut, "" when it was not exported.
	var skins: Dictionary = _entry(style).get("skins", {})
	return ROOT + String(skins[character]) if skins.has(character) else ""


static func available(character: String, style: int) -> bool:
	## A style can be worn when its meshes and the face's atlas exist.
	var entry: Dictionary = _entry(style)
	return (
		not entry.is_empty()
		and ResourceLoader.exists(ROOT + String(entry.get("glb", "")))
		and skin_path(character, style) != ""
		and ResourceLoader.exists(skin_path(character, style))
	)


static func scene(style: int) -> PackedScene:
	return load(ROOT + String(_entry(style)["glb"])) as PackedScene


static func strands(style: int) -> Texture2D:
	var file: String = String(_entry(style).get("hair", ""))
	return load(ROOT + file) as Texture2D if not file.is_empty() else null
