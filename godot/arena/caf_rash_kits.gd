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


static func cycle(id: String, step: int) -> String:
	return catalog.cycle(id, step)
