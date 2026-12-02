class_name CafTrunksKits
extends RefCounted
## Fight shorts kits (docs/kits_rashguard.md, "Short"): textures baked by
## `tools/rashguard_kit --garment shorts` onto the pa_s UVs of the 3001 Middle
## trunks every CAF fighter wears. Listed in
## assets/caf/trunks_kits/trunks_kits.json; "" = plain trunks colour.
## Example:
##   CafTrunksKits.ids()            # -> ["kingz"]
##   CafTrunksKits.texture("kingz") # -> Texture2D, null when missing

const ROOT: String = "res://assets/caf/trunks_kits/"

static var catalog: CafKitCatalog = CafKitCatalog.new(ROOT, "trunks_kits.json")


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
