class_name CafRashKits
extends RefCounted
## Rash guard kits (docs/kits_rashguard.md): full-colour textures baked by
## tools/rashguard_kit from a front | back sheet onto the rash guard UVs of
## rashguard_01 (the rg mesh every CAF face wears). Listed in
## assets/caf/rash_kits/rash_kits.json; a fighter without a kit ("") wears the
## plain HUE / SATURATION / BRIGHTNESS colour.
## A kit with "sleeves": "short" is the same mesh cut at the texture's alpha
## (tools/rashguard_kit `sleeves short`); the fighter then shows the body's
## arms (part "ba", tools/export_caf_characters.py).
## Example:
##   CafRashKits.ids()                   # -> ["kingz_brasil", "kingz_brasil_short"]
##   CafRashKits.short_sleeves("kingz_brasil_short")  # -> true
##   CafRashKits.texture("kingz_brasil") # -> Texture2D, null when missing

const ROOT: String = "res://assets/caf/rash_kits/"
const MANIFEST: String = ROOT + "rash_kits.json"
const PLAIN_NAME: String = CafKitCatalog.PLAIN_NAME

static var catalog: CafKitCatalog = CafKitCatalog.new(ROOT, "rash_kits.json")


static func kits() -> Array:
	return catalog.kits()


static func ids() -> PackedStringArray:
	return catalog.ids()


static func exists(id: String) -> bool:
	return catalog.exists(id)


static func display_name(id: String) -> String:
	return catalog.display_name(id)


static func texture(id: String) -> Texture2D:
	return catalog.texture(id)


static func short_sleeves(id: String) -> bool:
	return String(catalog.value(id, "sleeves", "long")) == "short"


static func cycle(id: String, step: int) -> String:
	return catalog.cycle(id, step)
