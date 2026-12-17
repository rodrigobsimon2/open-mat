class_name CareerGear
extends RefCounted
## Sneakers and sunglasses of the global brands (operator 17/12/2026: "ao ir pra area do
## podio, podemos trocar de outfit colocando os oculos e tenis pra vender a marca ou sair
## melhor na foto isso é comum, só não dá pra entrar no tatame com isso"; "os itens se
## compram sim, se não iriam ficar exclusivos"). They are sold in the STORE (CareerStore),
## one of each kind goes in the athlete's bag (CafProfile.podium_gear) and he puts them on
## by the bag in the warm-up area (PodiumGear). Worn on the podium and in the interview
## they bring followers, more when the brand is his signed SPORTSWEAR sponsor, whose trust
## also grows ("Seguidores e confiança da marca"). Shares are my calibration.
## Catalog rows (assets/caf/gear/gear.json): {"id", "kind": "sneakers"|"eyewear", "name",
## "brand", "price", "asset": a GLB under TripoVenueModel.ROOT, "heading": radians that
## turn the model's front (toe, lenses) onto +Z}. A row without its GLB is not on sale.
## Example: CareerGear.reward(state, CareerGear.packed(profile, state), 120, CareerGear.PODIUM)

const PATH: String = "res://assets/caf/gear/gear.json"
const KINDS: PackedStringArray = ["sneakers", "eyewear"]
const TYPES: Dictionary = {"sneakers": "SNEAKERS", "eyewear": "SUNGLASSES"}
const CATEGORY: String = "SPORTSWEAR"
## [share of the followers with the signed brand's item, with any other item].
const PODIUM: Vector2 = Vector2(0.25, 0.10)
const INTERVIEW: Vector2 = Vector2(0.20, 0.10)
const OUTLET: String = "push_press"

## Rows added by the tests, on sale without a GLB check.
static var extra: Array[Dictionary] = []


static func entries() -> Array[Dictionary]:
	## Every item on sale, in catalog order.
	var out: Array[Dictionary] = []
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(PATH))
	var rows: Array = parsed.get("items", []) if parsed is Dictionary else []
	for row: Variant in rows:
		if str(row.get("kind", "")) in KINDS and ResourceLoader.exists(TripoVenueModel.ROOT + str(row.get("asset", "")) + ".glb"):
			out.append(row)
	out.append_array(extra)
	return out


static func entry(kind: String, id: String) -> Dictionary:
	for row: Dictionary in entries():
		if str(row["kind"]) == kind and str(row["id"]) == id:
			return row
	return {}


static func packed(profile: CafProfile, state: CareerState) -> Array[Dictionary]:
	## What is in the bag: the item of each kind he chose in the STORE and owns.
	var out: Array[Dictionary] = []
	for kind: String in KINDS:
		var id: String = str(profile.podium_gear.get(kind, ""))
		var row: Dictionary = entry(kind, id)
		if not row.is_empty() and "%s/%s" % [kind, id] in state.gear_owned:
			out.append(row)
	return out


static func share(state: CareerState, worn: Array[Dictionary], shares: Vector2) -> float:
	## The signed brand's item pays shares.x, any other shares.y, and a rival of the signed
	## brand nothing. Example: share(state, [], CareerGear.PODIUM) -> 0.0
	var signed: String = CareerSponsorship.signed_in(state, CATEGORY)
	var best: float = 0.0
	for row: Dictionary in worn:
		var brand: String = str(row.get("brand", ""))
		if brand == signed and not signed.is_empty():
			return shares.x
		var rival: bool = not signed.is_empty() and CareerSponsorship.category(CareerCatalog.sponsor(brand)) == CATEGORY
		best = maxf(best, 0.0 if rival else shares.y)
	return best


static func reward(state: CareerState, worn: Array[Dictionary], base: int, shares: Vector2) -> int:
	## Followers for showing the gear where `base` followers were won, and once a month one
	## step of trust from the signed brand. Returns the followers gained.
	var factor: float = share(state, worn, shares)
	var gain: int = roundi(maxi(base, 0) * factor)
	if gain <= 0:
		return 0
	state.followers = clampi(state.followers + gain, 0, 10000)
	var signed: String = CareerSponsorship.signed_in(state, CATEGORY)
	var brand: String = signed if is_equal_approx(factor, shares.x) else str(worn[0].get("brand", ""))
	var name: String = str(CareerCatalog.sponsor(brand).get("name", brand))
	state.post(OUTLET, LocalText.message("%s shows up in %s in front of the cameras.") % [state.athlete_label(), name], gain, {"read": true})
	if brand == signed:
		_trust(state, state.sponsors[signed])
	return gain


static func _trust(state: CareerState, deal: Dictionary) -> void:
	var month: int = state.year * 12 + state.month
	if int(deal.get("gear_month", -1)) == month:
		return
	deal["gear_month"] = month
	deal["mood"] = mini(CareerImage.mood(deal) + 1, CareerImage.MOOD_MAX)
