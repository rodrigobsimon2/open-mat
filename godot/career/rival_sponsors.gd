class_name RivalSponsors
extends RefCounted
## Who sponsors each rival, and the kit he wears for it (operator 30/12/2026: "coloque os 10
## primeiros do ranking para usar kits da loja", "ou seja, serem patrocinados por marcas").
## - The first PLACES of a division on the FloGrappling table, which counts results, the
##   IBJJF ranking and the overall, have a deal with a STORE brand. The brands are spread:
##   each new deal goes to the one with the fewest athletes in the division, and two
##   athletes of a brand get different kits.
## - Whoever arrived on the circuit in the last STARTER_SEASONS and has no brand yet is
##   helped by Open Mat (same day: "deixe a open mat brand patrocinando novos atletas que
##   entram no circuito").
## - The others wear the standard uniform of their academy (CafStandardUniform).
## Deals live in CareerState.rival_sponsors, {roster id: {"brand", "kit"}}, and are reviewed
## at each month's close: who stays in the ten keeps his, who drops out loses it. At a UFC
## BJJ card EventKits still dresses everyone. The sizes are ours, not measured.
## Example: RivalSponsors.brand_of(state, "middle_01") -> "kingz"

const PLACES: int = 10
const STARTER_SEASONS: int = 2
const STARTER: String = CafStandardUniform.BRAND
## The UFC BJJ's own uniform (EventKits), never a rival's choice.
const EVENT_BRAND: String = "hayabusa"


static func brand_of(state: CareerState, roster_id: String) -> String:
	## "" when nobody sponsors him. The first question of a career, new or saved before
	## 30/12/2026, draws the deals.
	if state == null:
		return ""
	if state.rival_sponsors.is_empty():
		review(state)
	return str(state.rival_sponsors.get(roster_id, {}).get("brand", ""))


static func kits_of(state: CareerState, roster_id: String) -> Dictionary:
	## {"rashguard_kit", "trunks_kit"} of his sponsor; {} leaves him in his academy's uniform.
	var brand: String = brand_of(state, roster_id)
	if brand.is_empty():
		return {}
	var index: int = _saved_index(brand, state.rival_sponsors[roster_id]["kit"])
	return _set_of(brand, index if index >= 0 else absi(hash(roster_id)))


static func _saved_index(brand: String, kit: Variant) -> int:
	## Before 31/12/2026 deals stored an index. New top-ten deals follow the shirt across catalog edits.
	var shirts: PackedStringArray = _ids(CafRashKits.kits(), brand)
	if kit is String:
		return shirts.find(kit)
	return posmod(int(kit), shirts.size()) if not shirts.is_empty() else -1


static func _deal(brand: String, index: int) -> Dictionary:
	return {"brand": brand, "kit": _ids(CafRashKits.kits(), brand)[index]}


static func another(kits: Dictionary) -> Dictionary:
	## The sponsor's next kit, for a rival whose own is the one the player has on.
	var shirt: String = str(kits.get("rashguard_kit", ""))
	var brand: String = CafRashKits.catalog.value(shirt, "brand", "")
	return _set_of(brand, _ids(CafRashKits.kits(), brand).find(shirt) + 1)


static func brands() -> PackedStringArray:
	## The brands a top athlete can have: those with a rash guard and shorts on sale.
	var out: PackedStringArray = []
	for kit: Dictionary in CafRashKits.kits():
		var brand: String = str(kit.get("brand", ""))
		if not brand in out and not brand in ["", STARTER, EVENT_BRAND] and not _ids(CafTrunksKits.catalog.kits(), brand).is_empty():
			out.append(brand)
	return out


static func review(state: CareerState) -> void:
	## Signs and ends the deals by today's ranking.
	var deals: Dictionary = {}
	var everyone: Array[Dictionary] = _ranked(state)
	for division: String in CareerRoster.divisions():
		var ranked: Array[Dictionary] = everyone.filter(func(row: Dictionary) -> bool: return str(row["division"]) == division)
		_sign_top(state, ranked.slice(0, PLACES), deals)
		for athlete: Dictionary in ranked.slice(PLACES):
			if state.year - arrived(str(athlete["id"])) < STARTER_SEASONS:
				deals[str(athlete["id"])] = {"brand": STARTER, "kit": absi(hash(str(athlete["id"]))) % CafStandardUniform.STYLES.size()}
	state.rival_sponsors = deals


static func arrived(roster_id: String) -> int:
	## The season a rookie came in (CareerCircuit marks his id), 0 for the first roster.
	## Example: arrived("middle_01_r2027") -> 2027
	var mark: int = roster_id.rfind("_r")
	return int(roster_id.substr(mark + 2)) if mark >= 0 else 0


static func _ranked(state: CareerState) -> Array[Dictionary]:
	## The whole circuit, best first on the FloGrappling table.
	var points: Dictionary = {}
	var rows: Array[Dictionary] = CareerRoster.circuit(state)
	var share: float = IbjjfRanking.season_share(state.year, state.month, state.week)
	for athlete: Dictionary in rows:
		points[athlete["id"]] = FloRanking.rival_points(state, athlete, share)
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return points[a["id"]] > points[b["id"]])
	return rows


static func _sign_top(state: CareerState, top: Array[Dictionary], deals: Dictionary) -> void:
	var held: Dictionary = {}  # brand -> kits already given in this division
	var free: Array[String] = []
	var signing: PackedStringArray = brands()
	if signing.is_empty():
		return
	for athlete: Dictionary in top:
		var id: String = str(athlete["id"])
		var brand: String = str(state.rival_sponsors.get(id, {}).get("brand", ""))
		var index: int = _saved_index(brand, state.rival_sponsors[id]["kit"]) if brand in signing else -1
		if index >= 0:
			deals[id] = _deal(brand, index)
			held.get_or_add(brand, []).append(index)
		else:
			free.append(id)
	for id: String in free:
		var brand: String = _next_brand(signing, held, id)
		var given: Array = held.get_or_add(brand, [])
		var index: int = _next_kit(brand, given, id)
		deals[id] = _deal(brand, index)
		given.append(index)


static func _next_brand(signing: PackedStringArray, held: Dictionary, id: String) -> String:
	## The brand with the fewest athletes in the division; his own id breaks the tie (hash of the
	## pair: joined texts of neighbours in the ranking give neighbour numbers).
	var order: Array = Array(signing)
	order.sort_custom(func(a: String, b: String) -> bool:
		var few: int = held.get(a, []).size() - held.get(b, []).size()
		return few < 0 if few != 0 else hash([id, a]) < hash([id, b]))
	return order[0]


static func _next_kit(brand: String, given: Array, id: String) -> int:
	var total: int = _ids(CafRashKits.kits(), brand).size()
	var first: int = absi(hash(id)) % total
	for step: int in range(total):
		if not (first + step) % total in given:
			return (first + step) % total
	return first


static func _set_of(brand: String, index: int) -> Dictionary:
	## A rash guard of the brand and the shorts drawn to go with it: the ids share a start.
	var shirts: PackedStringArray = _ids(CafRashKits.kits(), brand)
	var shorts: PackedStringArray = _ids(CafTrunksKits.catalog.kits(), brand)
	if shirts.is_empty() or shorts.is_empty():
		return {}
	var shirt: String = shirts[posmod(index, shirts.size())]
	var paired: String = str(CafRashKits.catalog.value(shirt, "trunks", ""))
	if paired in shorts:
		return {"rashguard_kit": shirt, "trunks_kit": paired}
	var pair: String = shorts[posmod(index, shorts.size())]
	for id: String in shorts:
		if _shared(shirt, id) > maxi(_shared(shirt, pair), brand.length()):
			pair = id
	return {"rashguard_kit": shirt, "trunks_kit": pair}


static func _shared(a: String, b: String) -> int:
	## How many letters two ids have in common from the start.
	var count: int = 0
	while count < mini(a.length(), b.length()) and a[count] == b[count]:
		count += 1
	return count


static func _ids(kits: Array, brand: String) -> PackedStringArray:
	var out: PackedStringArray = []
	for kit: Dictionary in kits:
		if str(kit.get("brand", "")) == brand:
			out.append(str(kit["id"]))
	return out
