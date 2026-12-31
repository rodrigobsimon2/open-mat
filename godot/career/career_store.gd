class_name CareerStore
extends RefCounted
## Career STORE (operator 02/12/2026: "remova da seleção do CAF, elas ficam
## disponíveis pra compra com dinheiro $ na loja do modo carreira"): every
## rash guard and shorts kit (CafRashKits, CafTrunksKits manifests, fields
## "brand" = a CareerCatalog sponsor id and "price" in Mat Coins) is sold here and only
## owned kits can be worn. A signed deal with the brand discounts its gear by
## the deal level (CareerSponsorship.level): LVL 1 -25%, LVL 2 -50%, LVL 3
## free. Bought gear stays owned when the deal ends.
## Sneakers and sunglasses (CareerGear, operator 17/12/2026) are sold the same way; "worn"
## for them means packed in the bag for the podium, one of each kind.
## Items: {"key": "rashguard/<id>", "garment": "rashguard"|"trunks", "id",
## "name", "brand", "price", "type", "short", "thumb"}.
## Example:
##   CareerStore.price(state, CareerStore.item("rashguard/kingz_slide"))  # -> 1400, or 700 at LVL 2
##   CareerStore.buy(state, item); CareerStore.wear(profile, item)

const DISCOUNTS: Dictionary = {1: 0.25, 2: 0.5, 3: 1.0}
const TYPES: Dictionary = {"rashguard": "RASH GUARD", "trunks": "SHORTS", "sneakers": "SNEAKERS", "eyewear": "SUNGLASSES"}
const GARMENTS: PackedStringArray = ["rashguard", "trunks"]
const THUMB_DIR: String = "res://assets/caf/shop/"
const ALL: String = ""
## Brands come from the data, never from a list here (operator 02/12/2026:
## "tem muitas mais marcas que eu vou adicionar"): every brand a kit names
## ("brand" in the kit manifests), then the CareerCatalog sponsors flagged
## "store": true that have no kit yet (shown as "coming soon").


static func catalog_of(garment: String) -> CafKitCatalog:
	return CafRashKits.catalog if garment == "rashguard" else CafTrunksKits.catalog


static func items() -> Array[Dictionary]:
	## Every kit on sale, rash guards first, in manifest order.
	var out: Array[Dictionary] = []
	for garment: String in GARMENTS:
		for entry: Dictionary in catalog_of(garment).kits():
			var id: String = str(entry["id"])
			out.append({
				"key": "%s/%s" % [garment, id], "garment": garment, "id": id,
				"name": str(entry.get("name", id)), "brand": str(entry.get("brand", "")),
				"price": int(entry.get("price", 0)), "type": TYPES[garment],
				"short": str(entry.get("sleeves", "long")) == "short",
				"thumb": THUMB_DIR + "%s_%s.png" % [garment, id],
			})
	for entry: Dictionary in CareerGear.entries():
		var kind: String = str(entry["kind"])
		out.append({
			"key": "%s/%s" % [kind, entry["id"]], "garment": kind, "id": str(entry["id"]),
			"name": str(entry.get("name", entry["id"])), "brand": str(entry.get("brand", "")),
			"price": int(entry.get("price", 0)), "type": TYPES[kind], "short": false,
			"thumb": THUMB_DIR + "%s_%s.png" % [kind, entry["id"]],
		})
	return out


static func kinds() -> PackedStringArray:
	## The TYPE filter: the two garments, then each kind of podium gear with something on sale.
	var out: PackedStringArray = GARMENTS.duplicate()
	for entry: Dictionary in CareerGear.entries():
		if not str(entry["kind"]) in out:
			out.append(str(entry["kind"]))
	return out


static func item(key: String) -> Dictionary:
	for entry: Dictionary in items():
		if str(entry["key"]) == key:
			return entry
	return {}


static func brands() -> PackedStringArray:
	## Brands with kits on sale (manifest order), then the "store" sponsors
	## still without kits. Example: ["kingz", "streetx", "braus"].
	var out: PackedStringArray = []
	for entry: Dictionary in items():
		if not str(entry["brand"]) in out:
			out.append(str(entry["brand"]))
	for sponsor: Dictionary in CareerCatalog.SPONSORS:
		if bool(sponsor.get("store", false)) and not str(sponsor["id"]) in out:
			out.append(str(sponsor["id"]))
	return out


static func brand_name(brand: String) -> String:
	if brand == ALL:
		return "ALL BRANDS"
	var sponsor: Dictionary = CareerCatalog.sponsor(brand)
	return str(sponsor.get("name", brand)).to_upper()


static func type_name(garment: String) -> String:
	return "ALL GEAR" if garment == ALL else str(TYPES.get(garment, garment))


static func filtered(brand: String, garment: String) -> Array[Dictionary]:
	## Items of `brand` and `garment` ("" = any).
	var out: Array[Dictionary] = []
	for entry: Dictionary in items():
		if (brand == ALL or str(entry["brand"]) == brand) and (garment == ALL or str(entry["garment"]) == garment):
			out.append(entry)
	return out


static func cycle(options: PackedStringArray, current: String, step: int) -> String:
	## ALL, then each option, wrapping round.
	var all: PackedStringArray = [ALL]
	all.append_array(options)
	return all[posmod(all.find(current) + step, all.size())]


static func discount(state: CareerState, entry: Dictionary) -> float:
	## Fraction off from the deal level with the item's brand (0 unsigned).
	return float(DISCOUNTS.get(CareerSponsorship.level(state, str(entry["brand"])), 0.0))


static func price(state: CareerState, entry: Dictionary) -> int:
	return roundi(int(entry["price"]) * (1.0 - discount(state, entry)))


static func owns(state: CareerState, entry: Dictionary) -> bool:
	return str(entry["key"]) in state.gear_owned


static func can_buy(state: CareerState, entry: Dictionary) -> bool:
	return not entry.is_empty() and not owns(state, entry) and state.cash >= price(state, entry)


static func buy(state: CareerState, entry: Dictionary) -> bool:
	## Pays and adds the item to the owned gear; false when owned or short of cash.
	if not can_buy(state, entry):
		return false
	var paid: int = price(state, entry)
	state.cash -= paid
	state.gear_owned.append(str(entry["key"]))
	return true


static func worn(profile: CafProfile, entry: Dictionary) -> bool:
	var garment: String = str(entry["garment"])
	if garment in CareerGear.KINDS:
		return str(profile.podium_gear.get(garment, "")) == str(entry["id"])
	var current: String = profile.rashguard_kit if garment == "rashguard" else profile.trunks_kit
	if current.is_empty():
		current = CafStandardUniform.STYLES[profile.uniform_style]
	return current == str(entry["id"])


static func wear(profile: CafProfile, entry: Dictionary, on: bool = true) -> void:
	## Puts the kit on (or back to the uniform he came with) on the career fighter.
	var id: String = str(entry["id"]) if on else ""
	if str(entry["garment"]) in CareerGear.KINDS:
		profile.podium_gear[str(entry["garment"])] = id
	elif str(entry["garment"]) == "rashguard":
		profile.rashguard_kit = id
	else:
		profile.trunks_kit = id


static func give_uniform(state: CareerState, profile: CafProfile) -> void:
	## The Open Mat uniform the fighter comes with is his; the other three are for sale.
	for garment: String in GARMENTS:
		var key: String = "%s/%s" % [garment, CafStandardUniform.STYLES[profile.uniform_style]]
		if not key in state.gear_owned:
			state.gear_owned.append(key)


static func strip_unowned(state: CareerState, profile: CafProfile) -> void:
	## Kits picked before the STORE (or never bought) come off the career fighter.
	if profile == null:
		return
	for garment: String in GARMENTS:
		var id: String = profile.rashguard_kit if garment == "rashguard" else profile.trunks_kit
		if not id.is_empty() and not "%s/%s" % [garment, id] in state.gear_owned:
			wear(profile, {"garment": garment, "id": id}, false)


static func price_text(state: CareerState, entry: Dictionary) -> String:
	## "$140", "$70 (-50% LVL 2)", "FREE (LVL 3)".
	var level: int = CareerSponsorship.level(state, str(entry["brand"]))
	var now: int = price(state, entry)
	if level == 0:
		return CareerStyle.money(now)
	if now == 0:
		return LocalText.message("FREE · SPONSOR LVL %d") % level
	return "%s · -%d%% LVL %d" % [CareerStyle.money(now), roundi(discount(state, entry) * 100.0), level]
