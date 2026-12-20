class_name CafProfile
extends RefCounted
## The operator's created fighter, saved to user://open_mat/caf_fighter.json.
## Ranges follow the original CAF record (0x827e85b8): names of 25/25/32 characters,
## height 165..228 cm (6 bits + 165), weight 135..390 lbs (8 bits + 135). The body
## is the New Career composition (operator 30/11/2026): X = weight, Y = height, and
## the division follows the weight. The original HEIGHT/PHYSIQUE shape (0x82a3eb50)
## comes from how heavy the fighter is for his height (body mass index).
## Weight classes are the IBJJF's adult male ones (operator 15/12/2026).
## Example: var me := CafProfile.load_saved(); if me: print(me.display_name())

const SAVE_PATH: String = "user://open_mat/caf_fighter.json"
const NAME_MAX: int = 25
const NICKNAME_MAX: int = 32
const HEIGHT_MIN_CM: int = 165
const HEIGHT_MAX_CM: int = 228
## Under the original's 135 lbs, so the Rooster division has athletes.
const WEIGHT_MIN_LBS: int = 115
const WEIGHT_MAX_LBS: int = 300
const COUNTRIES: PackedStringArray = ["br", "us", "ca", "gb", "jp"]
const FACE_COUNT: int = 12
## Multipliers over the composed skin atlas, lightest to darkest.
const SKIN_SHADES: Array[Color] = [
	Color(1.12, 1.10, 1.08), Color(1.05, 1.03, 1.02), Color(1.0, 1.0, 1.0),
	Color(0.86, 0.82, 0.80), Color(0.70, 0.64, 0.60), Color(0.54, 0.47, 0.43),
]
const HAIR_COLORS: Array[Color] = [
	Color(0, 0, 0, 0), Color(0.05, 0.04, 0.035), Color(0.16, 0.10, 0.06),
	Color(0.32, 0.20, 0.11), Color(0.55, 0.40, 0.22), Color(0.42, 0.14, 0.06), Color(0.55, 0.55, 0.55),
]
const HAIR_NAMES: PackedStringArray = ["ORIGINAL", "BLACK", "DARK BROWN", "BROWN", "BLOND", "RED", "GRAY"]
const EYE_NAMES: Dictionary = {"brown": "BROWN", "brownlight": "HAZEL", "green": "GREEN", "blue": "BLUE", "grey": "GRAY"}
const SKIN_NAMES: PackedStringArray = ["FAIR", "LIGHT", "MEDIUM", "TAN", "BROWN", "DARK"]
## GEAR (caf.ytx: TRUNKS COLOR / SHIRT COLOR edited as HUE, SATURATION,
## BRIGHTNESS; the original record keeps hue in degrees and saturation/value as
## signed bytes x 0.01, rec + (index + 0x60) * 4, tools/caf_skin.py). Stored
## here as (hue 0-359 deg, saturation 0-100, brightness 0-100).
const GEAR_KEYS: PackedStringArray = ["rashguard", "trunks"]
const GEAR_CHANNELS: PackedStringArray = ["hue", "saturation", "brightness"]
const DEFAULT_RASHGUARD_HSV: Vector3 = Vector3(0.0, 0.0, 10.0)
const DEFAULT_TRUNKS_HSV: Vector3 = DEFAULT_RASHGUARD_HSV
const WHITE_UNIFORM_HSV: Vector3 = Vector3(0.0, 0.0, 94.0)
const LEGACY_RASHGUARD_HSV: Vector3 = Vector3(217.5, 78.04878, 82.0)
const LEGACY_TRUNKS_HSV: Vector3 = Vector3(217.5, 78.04878, 45.1)
## Each bout pays 1 SP, plus 2 for a win and 1 for a submission win.
## Purchase price combines the current rating tier and prior upgrades in that rating.
## Mat Coins (operator 16/12/2026: "unir sp com money", "MAT COINS (MC)"): one
## currency pays ratings, traits, gear and entries. A rating point or a trait costs its
## old skill-point price times MC_PER_POINT, and a bout pays the same way. The 250 is
## calibration.
const MC_PER_POINT: int = 250
## Training frees at most this many points over each cap of the build (operator 20/12/2026).
const CAP_TRAINING_MAX: int = 5
const POINTS_PER_BOUT: int = 1
const POINTS_PER_WIN: int = 2
const POINTS_PER_SUBMISSION_WIN: int = 1
const UPGRADE_COST_MIN: int = 2
const UPGRADE_COST_FROM: int = 55
const UPGRADE_COST_STEP: int = 5
## Shape X of the original physique grid from the body mass index: the reference
## 155 lb / 185 cm build (BMI 20.5) is the grid centre; each BMI point adds 5.
const LBS_TO_KG: float = 0.45359237
const REFERENCE_WEIGHT_LBS: int = 155
const REFERENCE_HEIGHT_CM: int = 185
const BULK_PER_BMI: float = 5.0
## Divisions (upper limit in lbs, name): the IBJJF's adult male table the operator sent on
## 15/12/2026 ("os weight classes tem que seguir isso"), one for every event but the
## ADCC, which has its own (AdccScoring.division). The kilos are the IBJJF's own limits.
const WEIGHT_CLASSES: Array = [
	[127.0, "Rooster / 127.0 lbs / 57.5 kg"],
	[141.6, "Light Feather / 141.6 lbs / 64.0 kg"],
	[154.6, "Feather / 154.6 lbs / 70.0 kg"],
	[168.0, "Light / 168.0 lbs / 76.0 kg"],
	[181.6, "Middle / 181.6 lbs / 82.3 kg"],
	[195.0, "Medium Heavy / 195.0 lbs / 88.3 kg"],
	[208.0, "Heavy / 208.0 lbs / 94.3 kg"],
	[222.0, "Super Heavy / 222.0 lbs / 100.5 kg"],
	[INF, "Ultra Heavy / 222.0+ lbs / 100.5+ kg"],
]

var first_name: String = "Open"
var last_name: String = "Mat"
var nickname: String = ""
var country: String = "br"
var height_cm: int = 185
var weight_lbs: int = 155
var archetype_id: String = "wrestler"
## The ceilings chosen in the build (CafBuild), rating -> cap. Empty: the ready build
## `archetype_id` fitted to this body.
var caps: Dictionary = {}
## Appearance: generic face (original CAF opponent records, tools/export_caf_characters.py
## FACE_RECORDS), skin shade over the composed skin and hair colour (0 = the face's own).
var face: int = 0
var skin_shade: int = SKIN_SHADES.size() / 2
var hair_color: int = 0
## HAIR STYLE: 0 = the face's own haircut, 1..N = HumanLooks.HAIR_STYLES.
var hair_style: int = 0
## Facial hair: 0 shaved, then HumanLooks.BEARDS (operator 13/12/2026).
var beard: int = 0
## EYE COLOR of EYE_NAMES, "" = the face's own.
var eyes: String = ""
## BODY and FACE sliders (CafShapeRows), slider -> -1..1.
var shape: Dictionary = {}
## Identity of this fighter in the player's account, the scan applied to the
## face (FaceCache) and the server revision it was saved at (plan v4, section 7).
var fighter_id: String = ""
var scan_id: String = ""
var sync_revision: int = 0
var scan_account: String = ""
## AppearanceSync.key() of what the account last saw.
var synced_appearance: String = ""
var _scan_read: String = ""
var _scan_face: Dictionary = {}
## STANDARD UNIFORM: index of CafStandardUniform.STYLES.
var uniform_style: int = 0
var rashguard_hsv: Vector3 = DEFAULT_RASHGUARD_HSV
## RASH GUARD KIT (CafRashKits id); "" wears the plain rashguard_hsv colour.
var rashguard_kit: String = ""
## TRUNKS KIT (CafTrunksKits id); "" wears the plain trunks_hsv colour.
var trunks_kit: String = ""
## Sneakers and sunglasses in the bag for the podium (CareerGear): kind -> id. Only the
## career STORE writes it, and nothing of it is worn in a bout.
var podium_gear: Dictionary = {}
## Points each physical rating lost to age, past the athlete's peak (CareerCircuit).
var age_wear: Dictionary = {}
## Cap points freed by training past the build's cap, by rating (CareerTraining).
var cap_training: Dictionary = {}
var trunks_hsv: Vector3 = DEFAULT_TRUNKS_HSV
## The career wallet (CareerState.cash, set by CareerSession): ratings and traits are
## paid from it. Without a career there is nothing to spend.
var purse: CareerState = null
var coins: int:
	get:
		return purse.cash if purse != null else 0
	set(value):
		if purse != null:
			purse.cash = value
## Skill points of a save from before Mat Coins; CareerSession turns them into MC.
var legacy_points: int = 0
var upgrades: Dictionary = {}
## Catalog athletes have authored match ratings independent of CAF progression.
var catalog_athlete: bool = false
## Existing careers retain their saved balance until a new build is confirmed.
var career_build: bool = false
## Career traits (FighterTraits, AGENTS.md): id -> {"level", "progress"}.
## Bought at level I with skill points, raised by actions in official bouts.
var traits: Dictionary = {}
## Traits taken into bouts (at most the career's unlocked slots, 5 max).
var equipped: PackedStringArray = PackedStringArray()
## Receipts belong to this visit. Loading a profile starts a fresh undo history.
var _purchase_prices: Dictionary[String, Array] = {}
var wins: int = 0
var losses: int = 0
var draws: int = 0


static func body_mass_index(lbs: float, cm: float) -> float:
	var metres: float = cm * 0.01
	return lbs * LBS_TO_KG / (metres * metres)


func physique_x() -> float:
	## Original grid X (0..100, centre 50): heavier for the height = bulkier body,
	## more strength, less cardio and explosion (CafArchetype.physical).
	var reference: float = body_mass_index(REFERENCE_WEIGHT_LBS, REFERENCE_HEIGHT_CM)
	var bmi: float = body_mass_index(weight_lbs, height_cm)
	return clampf(50.0 + (bmi - reference) * BULK_PER_BMI, 0.0, 100.0)


func physique_y() -> float:
	## Y of the grid is height now; the shape keeps the centre row.
	return 50.0


func change_body(lbs: int, cm: int) -> bool:
	## Composition stick: X adds weight, Y adds height. Returns true on a change.
	var weight: int = clampi(weight_lbs + lbs, WEIGHT_MIN_LBS, WEIGHT_MAX_LBS)
	var height: int = clampi(height_cm + cm, HEIGHT_MIN_CM, HEIGHT_MAX_CM)
	if weight == weight_lbs and height == height_cm:
		return false
	weight_lbs = weight
	height_cm = height
	return true


func body_point() -> Vector2:
	## Where the body sits on the composition pad, 0..1 each way (Y up = taller).
	return Vector2(
		inverse_lerp(WEIGHT_MIN_LBS, WEIGHT_MAX_LBS, weight_lbs),
		inverse_lerp(HEIGHT_MIN_CM, HEIGHT_MAX_CM, height_cm)
	)


func reset_progression() -> void:
	## A new career starts from the build: no points, purchases or record.
	legacy_points = 0
	upgrades.clear()
	_purchase_prices.clear()
	traits.clear()
	equipped.clear()
	wins = 0
	losses = 0
	draws = 0


func display_name() -> String:
	return ("%s %s" % [first_name, last_name]).strip_edges()


func weight_class() -> String:
	## Name and limits, for LocalText.division. Example: 170 lbs -> "Middle / 181.6 lbs / 82.3 kg"
	return String(WEIGHT_CLASSES[weight_class_index()][1])


func division_name() -> String:
	## Division on brackets and rankings. Example: 170 lbs -> "MIDDLE"
	return weight_class().get_slice(" /", 0).to_upper()


func weight_class_index() -> int:
	for index: int in range(WEIGHT_CLASSES.size()):
		if weight_lbs <= float(WEIGHT_CLASSES[index][0]):
			return index
	return WEIGHT_CLASSES.size() - 1


static func class_range(index: int) -> Vector2:
	## Limits of a division in lbs, within what the editor allows.
	var low: float = WEIGHT_MIN_LBS if index == 0 else float(WEIGHT_CLASSES[index - 1][0])
	return Vector2(low, minf(float(WEIGHT_CLASSES[index][0]), WEIGHT_MAX_LBS))


func height_feet_inches() -> String:
	var inches: int = roundi(height_cm * 0.39370078)
	return "%d'%d\"" % [inches / 12, inches % 12]


func clamp_values() -> void:
	first_name = first_name.left(NAME_MAX)
	last_name = last_name.left(NAME_MAX)
	nickname = nickname.left(NICKNAME_MAX)
	if not country in COUNTRIES:
		country = COUNTRIES[0]
	height_cm = clampi(height_cm, HEIGHT_MIN_CM, HEIGHT_MAX_CM)
	weight_lbs = clampi(weight_lbs, WEIGHT_MIN_LBS, WEIGHT_MAX_LBS)
	face = posmod(face, FACE_COUNT)
	skin_shade = clampi(skin_shade, 0, SKIN_SHADES.size() - 1)
	if not EYE_NAMES.has(eyes):
		eyes = ""
	hair_color = clampi(hair_color, 0, HAIR_COLORS.size() - 1)
	hair_style = clampi(hair_style, 0, Haircuts.ids().size())
	beard = clampi(beard, 0, HumanLooks.BEARDS.size())
	if not CafRashKits.exists(rashguard_kit):
		rashguard_kit = ""
	if not CafTrunksKits.exists(trunks_kit):
		trunks_kit = ""
	if not archetype_id in CafArchetype.ids():
		archetype_id = CafArchetype.ids()[0]


func archetype() -> CafArchetype:
	return CafArchetype.named(archetype_id)


func cycle_archetype(step: int) -> void:
	## The next ready build, in place of whatever was chosen by hand.
	var all_ids: PackedStringArray = CafArchetype.ids()
	archetype_id = all_ids[posmod(all_ids.find(archetype_id) + step, all_ids.size())]
	caps = {}


func build_caps() -> Dictionary:
	## The ceilings of this build on this body (CafBuild), before age takes its share.
	if caps.is_empty():
		return CafBuild.fitted(archetype_id, weight_lbs, height_cm)
	return CafBuild.settled(caps, weight_lbs, height_cm)


func change_cap(key: String, change: int) -> bool:
	## One point of ceiling up or down in the build screen. The build becomes his own, and
	## its style the ready build it is closest to.
	var mine: Dictionary = build_caps()
	if not CafBuild.step(mine, key, change, weight_lbs, height_cm):
		return false
	caps = mine
	archetype_id = CafBuild.closest(mine)
	return true


func budget_left() -> float:
	return CafBuild.BUDGET - CafBuild.cost(build_caps())


func ratings(_neutral_body: bool = false) -> Dictionary:
	## Where he started (CafBuild.start) plus what he bought and trained, inside his caps.
	var mine: Dictionary = build_caps()
	var out: Dictionary = CafBuild.start(mine)
	for key: String in out:
		# Age lowers the rating and its ceiling alike (CareerCircuit).
		out[key] = clampi(int(out[key]) + int(upgrades.get(key, 0)) - int(age_wear.get(key, 0)), 1, rating_cap(key))
	return out


func overall() -> int:
	return CafArchetype.overall(ratings())


func archetype_locked() -> bool:
	## Style can always be changed in Create a Fighter (upgrades apply on top).
	return false


static func upgrade_cost(rating: int) -> int:
	## In MC: 2 points below 60, then +1 every 5 rating points (60: 3 ... 95: 10), each
	## worth MC_PER_POINT. Example: upgrade_cost(60) -> 750.
	return upgrade_points(rating) * MC_PER_POINT


static func upgrade_points(rating: int) -> int:
	return UPGRADE_COST_MIN + maxi(rating - UPGRADE_COST_FROM, 0) / UPGRADE_COST_STEP


func rating_cap(key: String) -> int:
	## The highest this rating goes: the build's cap, plus what training freed, less what
	## age took (CareerCircuit).
	if catalog_athlete:
		return CafArchetype.RATING_MAX
	return maxi(int(build_caps().get(key, 0)) + int(cap_training.get(key, 0)) - int(age_wear.get(key, 0)), 1)


func cap_room(key: String) -> int:
	## Cap points training can still free on this rating: CAP_TRAINING_MAX over the build's
	## cap, never past the body's own maximum. Example: a cap of 85 on a body that allows 88 -> 3
	if catalog_athlete:
		return 0
	var freed: int = int(cap_training.get(key, 0))
	var body: int = int(CafBuild.body_max(weight_lbs, height_cm).get(key, 0))
	return maxi(mini(CAP_TRAINING_MAX - freed, body - int(build_caps().get(key, 0)) - freed), 0)


func next_upgrade_cost(key: String) -> int:
	## The price of the rating's tier, and nothing else. Until 20/12/2026 every point
	## already bought or trained in the rating added MC_PER_POINT: 60 to 85 cost 106,000 MC
	## a rating, 1.4 million for the 13, and the operator, with about 50,000 MC a season,
	## rose 4 to 6 of overall ("o pico tem que ser em média 4 a 6 temporadas"). Now 60 to
	## 85 costs 31,250 MC a rating, about 400,000 for the 13.
	return upgrade_cost(int(ratings().get(key, 0)))


func can_upgrade(key: String) -> bool:
	var current: int = int(ratings().get(key, CafArchetype.RATING_MAX))
	return current < rating_cap(key) and coins >= next_upgrade_cost(key)


func upgrade(key: String) -> bool:
	if not can_upgrade(key):
		return false
	var price: int = next_upgrade_cost(key)
	coins -= price
	if not _purchase_prices.has(key):
		_purchase_prices[key] = []
	_purchase_prices[key].append(price)
	upgrades[key] = int(upgrades.get(key, 0)) + 1
	return true


func refund(key: String) -> bool:
	## Undo one upgrade bought in the current editing session.
	if not _purchase_prices.has(key) or _purchase_prices[key].is_empty():
		return false
	upgrades[key] = int(upgrades[key]) - 1
	coins += int(_purchase_prices[key].pop_back())
	return true


func pending_upgrades(key: String) -> int:
	## Points bought since the last commit_purchases(): still refundable.
	## Example: upgrade("cardio") twice -> pending_upgrades("cardio") == 2.
	var receipts: Array = _purchase_prices.get(key, [])
	return receipts.size()


func pending_cost() -> int:
	## SP held by the pending purchases of every rating.
	var total: int = 0
	for key: String in _purchase_prices:
		for price: int in _purchase_prices[key]:
			total += price
	return total


func commit_purchases() -> void:
	## Confirm the pending purchases (career spend screen △): no more refunds.
	_purchase_prices.clear()


func discard_purchases() -> void:
	## Refund every pending purchase (career spend screen ○ with nothing confirmed).
	for key: String in _purchase_prices.keys():
		while refund(key):
			pass
	_purchase_prices.clear()


func award_bout(result: int, by_submission: bool) -> int:
	## result: 1 win, 0 draw, -1 loss. Returns the bout bonus in MC; the career pays it
	## in the summary (CareerResults "FIGHT BONUS").
	var earned: int = POINTS_PER_BOUT
	if result > 0:
		wins += 1
		earned += POINTS_PER_WIN + (POINTS_PER_SUBMISSION_WIN if by_submission else 0)
	elif result < 0:
		losses += 1
	else:
		draws += 1
	return earned * MC_PER_POINT


func record_text() -> String:
	return "%d-%d-%d" % [wins, losses, draws]


func build_attributes() -> GrapplingAttributes:
	## Current ratings (archetype + upgrades; heavier physique = stronger, less cardio).
	var attributes: GrapplingAttributes = CafArchetype.attributes_from(ratings())
	if career_build:
		attributes.traits = equipped_levels()
	return attributes


# --- Traits (career only) ---------------------------------------------------


func fight_iq() -> int:
	## FIGHT IQ shown for trait requirements: the mean of the ten skills, like
	## the simulation's fight_iq (CafArchetype.attributes_from).
	var values: Dictionary = ratings()
	var total: float = 0.0
	for area: String in CafArchetype.SKILL_AREAS:
		total += float(values[area + "_offense"]) + float(values[area + "_defense"])
	return roundi(total / (CafArchetype.SKILL_AREAS.size() * 2))


func trait_rating(id: String) -> int:
	## The rating a trait's levels require (100 when it has none).
	var key: String = str(FighterTraits.definition(id).get("rating", ""))
	if key.is_empty():
		return 100
	if key == "fight_iq":
		return fight_iq()
	return int(ratings().get(key, 0))


func owns_trait(id: String) -> bool:
	return traits.has(id)


func trait_level(id: String) -> int:
	return int((traits.get(id, {}) as Dictionary).get("level", 0))


func trait_progress(id: String) -> int:
	return int((traits.get(id, {}) as Dictionary).get("progress", 0))


func trait_price(id: String) -> int:
	## In MC: 15 points for the first trait, +5 per trait owned, natural traits 2/3,
	## each point worth MC_PER_POINT. Example: the first trait -> 3750.
	var price: float = FighterTraits.BASE_PRICE + FighterTraits.PRICE_STEP * traits.size()
	if FighterTraits.natural_to(id, archetype_id):
		price *= FighterTraits.NATURAL_SCALE
	return roundi(price) * MC_PER_POINT


func trait_block_reason(id: String) -> String:
	## Why the trait cannot be bought now ("" = it can).
	if FighterTraits.definition(id).is_empty():
		return "UNKNOWN TRAIT"
	if owns_trait(id):
		return "OWNED"
	var key: String = str(FighterTraits.definition(id)["rating"])
	if not key.is_empty() and trait_rating(id) < FighterTraits.REQUIREMENT[1]:
		return LocalText.message("NEEDS %s %d") % [FighterTraits.RATING_TITLES.get(key, key.to_upper()), FighterTraits.REQUIREMENT[1]]
	if coins < trait_price(id):
		return LocalText.message("NEEDS %s") % CareerStyle.money(trait_price(id))
	return ""


func buy_trait(id: String) -> bool:
	if trait_block_reason(id) != "":
		return false
	coins -= trait_price(id)
	traits[id] = {"level": 1, "progress": 0}
	return true


func equip_trait(id: String, slot_limit: int) -> bool:
	## Takes an owned trait into bouts while a slot is free.
	if not owns_trait(id) or id in equipped or equipped.size() >= mini(slot_limit, FighterTraits.MAX_SLOTS):
		return false
	equipped.append(id)
	return true


func unequip_trait(id: String) -> bool:
	var index: int = equipped.find(id)
	if index < 0:
		return false
	equipped.remove_at(index)
	return true


func equipped_levels() -> Dictionary:
	## id -> level of the equipped traits (GrapplingAttributes.traits).
	var out: Dictionary = {}
	for id: String in equipped:
		if owns_trait(id):
			out[id] = trait_level(id)
	return out


func add_trait_progress(counters: Dictionary) -> Array[Dictionary]:
	## Official bout: every owned trait adds its counter (BoutStats). Returns
	## [{"id", "gained", "progress", "level", "leveled"}] for traits that moved.
	var out: Array[Dictionary] = []
	for id: String in traits:
		var key: String = str(FighterTraits.definition(id).get("counter", ""))
		var gained: int = int(counters.get(key, 0))
		var entry: Dictionary = traits[id]
		var before: int = int(entry["level"])
		entry["progress"] = int(entry["progress"]) + maxi(gained, 0)
		entry["level"] = maxi(before, FighterTraits.level_for(id, int(entry["progress"]), trait_rating(id)))
		if gained > 0 or int(entry["level"]) > before:
			out.append({
				"id": id, "gained": gained, "progress": int(entry["progress"]),
				"level": int(entry["level"]), "leveled": int(entry["level"]) > before,
			})
	return out


func refresh_trait_levels() -> PackedStringArray:
	## After a rating purchase: levels whose actions were already done but
	## waited for the rating. Returns the ids that went up.
	var raised: PackedStringArray = []
	for id: String in traits:
		var entry: Dictionary = traits[id]
		var reached: int = FighterTraits.level_for(id, int(entry["progress"]), trait_rating(id))
		if reached > int(entry["level"]):
			entry["level"] = reached
			raised.append(id)
	return raised


func character() -> String:
	return "face_%02d" % face


func appearance() -> Dictionary:
	## Build, skin, hair and gear of the created fighter (HumanLooks.for_character).
	var out: Dictionary = {
		"skin_tint": SKIN_SHADES[skin_shade],
		"rashguard": gear_color("rashguard"),
		"trunks": gear_color("trunks"),
		"standard_uniform": true,
		"uniform_style": uniform_style,
		"build": build(),
		"face": CafShapeRows.face(shape),
	}
	var scan: Dictionary = scanned_face()
	if not scan.is_empty():
		out["scan"] = scan
	if CafRashKits.exists(rashguard_kit):
		out["rashguard_kit"] = rashguard_kit
	if CafTrunksKits.exists(trunks_kit):
		out["trunks_kit"] = trunks_kit
	if not eyes.is_empty():
		out["eyes"] = eyes
	if hair_color > 0:
		out["hair"] = HAIR_COLORS[hair_color]
	if hair_style > 0:
		out["hair_style"] = hair_style
	if beard > 0:
		out["beard"] = beard
	return out


func scanned_face() -> Dictionary:
	## The applied scan from this computer's cache, {} without one or when it was
	## made for another head. Read once per download: the editor asks every frame.
	if scan_id.is_empty():
		return {}
	var reading: String = "%s/%d" % [scan_id, FaceCache.stored]
	if _scan_read != reading:
		_scan_read = reading
		_scan_face = FaceCache.read(FaceCache.folder(scan_account, scan_id), scan_id, FaceMesh.version(), FaceMesh.sliders())
	return _scan_face


func ensure_fighter_id() -> String:
	## A UUID v4, made the first time the fighter goes to the account.
	if fighter_id.is_empty():
		fighter_id = AccountIds.uuid()
	return fighter_id


func gear_hsv(key: String) -> Vector3:
	return trunks_hsv if key == "trunks" else rashguard_hsv


func gear_color(key: String) -> Color:
	## Example: gear_color("rashguard") -> the rash guard colour (Color.from_hsv).
	var hsv: Vector3 = gear_hsv(key)
	return Color.from_hsv(hsv.x / 360.0, hsv.y / 100.0, hsv.z / 100.0)


func change_gear(key: String, channel: int, step: float) -> void:
	## Hue wraps round the wheel; saturation and brightness stop at 0 and 100.
	## Example: change_gear("trunks", 0, 10.0) turns the trunks' hue by 10 degrees.
	var hsv: Vector3 = gear_hsv(key)
	if channel == 0:
		hsv.x = fposmod(hsv.x + step, 360.0)
	else:
		hsv[channel] = clampf(hsv[channel] + step, 0.0, 100.0)
	if key == "trunks":
		trunks_hsv = hsv
	else:
		rashguard_hsv = hsv


func cycle_appearance(key: String, step: int) -> void:
	match key:
		"face":
			face = posmod(face + step, FACE_COUNT)
		"skin":
			skin_shade = posmod(skin_shade + step, SKIN_SHADES.size())
		"eyes":
			var colors: Array = [""] + EYE_NAMES.keys()
			eyes = colors[posmod(colors.find(eyes) + step, colors.size())]
		"hair":
			hair_color = posmod(hair_color + step, HAIR_COLORS.size())
		"hair_style":
			hair_style = posmod(hair_style + step, Haircuts.ids().size() + 1)
		"beard":
			beard = posmod(beard + step, HumanLooks.BEARDS.size() + 1)
		"rashguard_kit":
			rashguard_kit = CafRashKits.cycle(rashguard_kit, step)
		"trunks_kit":
			trunks_kit = CafTrunksKits.cycle(trunks_kit, step)


func build() -> Vector2:
	## Muscle and weight of the base human at this weight and height.
	return CafShapeRows.build(HumanLooks.build_for(physique_x()), shape)


func apply_to(rig: FighterRig) -> void:
	## Height (the original's uniform scale, 0x827e85b8) and build on a rig
	## already dressed as this fighter.
	var model: Node3D = rig.get_node_or_null("ModelRoot") as Node3D if rig != null else null
	if model == null:
		return
	model.scale = Vector3.ONE * CafPhysique.height_scale(height_cm)
	HumanAssembler.reshape(rig, build().x, build().y)


func to_dict() -> Dictionary:
	return {
		"first_name": first_name,
		"last_name": last_name,
		"nickname": nickname,
		"country": country,
		"height_cm": height_cm,
		"weight_lbs": weight_lbs,
		"archetype": archetype_id,
		"caps": caps,
		"cap_training": cap_training,
		"career_build": career_build,
		"traits": traits,
		"equipped": Array(equipped),
		"face": face,
		"skin_shade": skin_shade,
		"hair_color": hair_color,
		"haircut": Haircuts.saved(hair_style),
		"beard": beard,
		"eyes": eyes,
		"shape": shape,
		"fighter_id": fighter_id,
		"scan_id": scan_id,
		"scan_account": scan_account,
		"sync_revision": sync_revision,
		"synced_appearance": synced_appearance,
		"uniform_style": uniform_style,
		"rashguard_hsv": [rashguard_hsv.x, rashguard_hsv.y, rashguard_hsv.z],
		"rashguard_kit": rashguard_kit,
		"trunks_hsv": [trunks_hsv.x, trunks_hsv.y, trunks_hsv.z],
		"trunks_kit": trunks_kit,
		"podium_gear": podium_gear,
		"skill_points": legacy_points,  # kept until a career turns them into Mat Coins
		"upgrades": upgrades,
		"age_wear": age_wear,
		"record": [wins, losses, draws],
	}


static func from_dict(data: Dictionary) -> CafProfile:
	var profile: CafProfile = CafProfile.new()
	profile.first_name = String(data.get("first_name", profile.first_name))
	profile.last_name = String(data.get("last_name", profile.last_name))
	profile.nickname = String(data.get("nickname", profile.nickname))
	profile.country = String(data.get("country", profile.country))
	profile.height_cm = int(data.get("height_cm", profile.height_cm))
	profile.weight_lbs = int(data.get("weight_lbs", profile.weight_lbs))
	profile.archetype_id = String(data.get("archetype", profile.archetype_id))
	var saved_caps: Variant = data.get("caps", {})
	if saved_caps is Dictionary and (saved_caps as Dictionary).has_all(Array(CafBuild.KEYS)):
		for key: String in CafBuild.KEYS:
			profile.caps[key] = int(saved_caps[key])
	profile.career_build = bool(data.get("career_build", false))
	var saved_traits: Variant = data.get("traits", {})
	if saved_traits is Dictionary:
		for id: String in saved_traits:
			var entry: Variant = saved_traits[id]
			if FighterTraits.definition(id).is_empty() or not entry is Dictionary:
				continue
			profile.traits[id] = {
				"level": clampi(int(entry.get("level", 1)), 1, FighterTraits.MAX_LEVEL),
				"progress": maxi(int(entry.get("progress", 0)), 0),
			}
	for id: Variant in data.get("equipped", []):
		if profile.traits.has(str(id)) and profile.equipped.size() < FighterTraits.MAX_SLOTS:
			profile.equipped.append(str(id))
	# Before 01/12/2026 the build chose one trait (int "badge" 1..3): it stays
	# owned at level I and equipped.
	var old_badge: String = str({1: "scrambler", 2: "framer", 3: "finisher"}.get(int(data.get("badge", 0)), ""))
	if profile.career_build and old_badge != "" and not profile.traits.has(old_badge):
		profile.traits[old_badge] = {"level": 1, "progress": 0}
		if profile.equipped.size() < FighterTraits.START_SLOTS:
			profile.equipped.append(old_badge)
	profile.face = int(data.get("face", profile.face))
	profile.skin_shade = int(data.get("skin_shade", profile.skin_shade))
	profile.hair_color = int(data.get("hair_color", profile.hair_color))
	profile.hair_style = Haircuts.loaded(data)
	profile.beard = int(data.get("beard", 0))
	profile.eyes = str(data.get("eyes", ""))
	profile.shape = CafShapeRows.clean(data.get("shape", {}))
	# Until 15/12/2026 a 13th face held the operator's first scan. It is gone ("pode
	# remove-la também"), and so are the sliders tuned over it.
	if profile.face >= FACE_COUNT:
		profile.face = 0
		profile.shape = CafShapeRows.without_face(profile.shape)
	profile.fighter_id = str(data.get("fighter_id", ""))
	profile.scan_id = str(data.get("scan_id", ""))
	profile.scan_account = str(data.get("scan_account", ""))
	profile.synced_appearance = str(data.get("synced_appearance", ""))
	profile.sync_revision = maxi(int(data.get("sync_revision", 0)), 0)
	profile.rashguard_hsv = _hsv_from(data.get("rashguard_hsv", []), DEFAULT_RASHGUARD_HSV)
	profile.trunks_hsv = _hsv_from(data.get("trunks_hsv", []), DEFAULT_TRUNKS_HSV)
	if profile.rashguard_hsv.is_equal_approx(LEGACY_RASHGUARD_HSV) and profile.trunks_hsv.is_equal_approx(LEGACY_TRUNKS_HSV):
		profile.rashguard_hsv = DEFAULT_RASHGUARD_HSV
		profile.trunks_hsv = DEFAULT_TRUNKS_HSV
	profile.uniform_style = posmod(int(data.get("uniform_style", 0)), CafStandardUniform.STYLES.size())
	profile.rashguard_kit = str(data.get("rashguard_kit", ""))
	profile.trunks_kit = str(data.get("trunks_kit", ""))
	var gear: Variant = data.get("podium_gear", {})
	profile.podium_gear = gear if gear is Dictionary else {}
	profile.legacy_points = maxi(int(data.get("skill_points", 0)), 0)
	var wear: Variant = data.get("age_wear", {})
	profile.age_wear = wear if wear is Dictionary else {}
	var freed: Variant = data.get("cap_training", {})
	profile.cap_training = freed if freed is Dictionary else {}
	var saved_upgrades: Dictionary = data.get("upgrades", {})
	for key: String in saved_upgrades:
		profile.upgrades[key] = maxi(int(saved_upgrades[key]), 0)
	var record: Array = data.get("record", [0, 0, 0])
	if record.size() == 3:
		profile.wins = int(record[0])
		profile.losses = int(record[1])
		profile.draws = int(record[2])
	profile.clamp_values()
	return profile


static func _hsv_from(values: Variant, fallback: Vector3) -> Vector3:
	## Saved [hue, saturation, brightness]; the fallback for older saves.
	if not values is Array or (values as Array).size() != 3:
		return fallback
	var list: Array = values
	return Vector3(
		fposmod(float(list[0]), 360.0), clampf(float(list[1]), 0.0, 100.0),
		clampf(float(list[2]), 0.0, 100.0)
	)


func save(path: String = SAVE_PATH) -> Error:
	clamp_values()
	DirAccess.make_dir_recursive_absolute(path.get_base_dir())
	var file: FileAccess = FileAccess.open(path, FileAccess.WRITE)
	if file == null:
		return FileAccess.get_open_error()
	file.store_string(JSON.stringify(to_dict(), "\t"))
	return OK


static func load_saved(path: String = SAVE_PATH) -> CafProfile:
	if not FileAccess.file_exists(path):
		return null
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(path))
	return from_dict(parsed) if parsed is Dictionary else null
