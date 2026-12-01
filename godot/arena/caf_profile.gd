class_name CafProfile
extends RefCounted
## The operator's created fighter, saved to user://open_mat/caf_fighter.json.
## Ranges follow the original CAF record (0x827e85b8): names of 25/25/32 characters,
## height 165..228 cm (6 bits + 165), weight 135..390 lbs (8 bits + 135), and the
## HEIGHT/PHYSIQUE grid cell 0..40 per axis (0x82a3eb50). Weight classes are the
## UFC BJJ divisions used by the bout card.
## Example: var me := CafProfile.load_saved(); if me: print(me.display_name())

const SAVE_PATH: String = "user://open_mat/caf_fighter.json"
const NAME_MAX: int = 25
const NICKNAME_MAX: int = 32
const HEIGHT_MIN_CM: int = 165
const HEIGHT_MAX_CM: int = 228
const WEIGHT_MIN_LBS: int = 135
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
const SKIN_NAMES: PackedStringArray = ["FAIR", "LIGHT", "MEDIUM", "TAN", "BROWN", "DARK"]
## GEAR (caf.ytx: TRUNKS COLOR / SHIRT COLOR edited as HUE, SATURATION,
## BRIGHTNESS; the original record keeps hue in degrees and saturation/value as
## signed bytes x 0.01, rec + (index + 0x60) * 4, tools/caf_skin.py). Stored
## here as (hue 0-359 deg, saturation 0-100, brightness 0-100). The defaults are
## the blue corner colours the fighter always wore (FighterRig.setup tint and
## the trunks 45% darker), so an unedited fighter looks the same.
const GEAR_KEYS: PackedStringArray = ["rashguard", "trunks"]
const GEAR_CHANNELS: PackedStringArray = ["hue", "saturation", "brightness"]
const DEFAULT_RASHGUARD_HSV: Vector3 = Vector3(217.5, 78.04878, 82.0)
const DEFAULT_TRUNKS_HSV: Vector3 = Vector3(217.5, 78.04878, 45.1)
## Each bout pays 1 SP, plus 2 for a win and 1 for a submission win.
## Purchase price combines the current rating tier and prior upgrades in that rating.
const POINTS_PER_BOUT: int = 1
const POINTS_PER_WIN: int = 2
const POINTS_PER_SUBMISSION_WIN: int = 1
const UPGRADE_COST_MIN: int = 2
const UPGRADE_COST_FROM: int = 55
const UPGRADE_COST_STEP: int = 5
## Divisions of the fighter card (upper limit in lbs, name). Operator
## 29/11/2026: "deixe com mais categorias de peso" (there were five, from
## 155 lbs). The lower bound stays at the original's 135 lbs.
const WEIGHT_CLASSES: Array = [
	[135, "Bantamweight / 135 lbs"],
	[145, "Featherweight / 145 lbs"],
	[155, "Lightweight / 155 lbs"],
	[170, "Welterweight / 170 lbs"],
	[185, "Middleweight / 185 lbs"],
	[205, "Light Heavyweight / 205 lbs"],
	[225, "Cruiserweight / 225 lbs"],
	[265, "Heavyweight / 265 lbs"],
	[300, "Super Heavyweight / 300 lbs"],
]
## IBJJF No-Gi adult male divisions (upper limit in lbs, name), used on IBJJF
## screens. Official IBJJF No-Gi limits: Rooster 55.5 kg (122 lbs, below CAF's
## 135 lbs floor), Light Feather 61.5 kg (135.6 lbs), Feather 67.5 kg (148.8 lbs),
## Light 73.5 kg (162.0 lbs), Middle 79.5 kg (175.3 lbs), Medium Heavy 85.5 kg
## (188.5 lbs), Heavy 91.5 kg (201.7 lbs), Super Heavy 97.5 kg (215.0 lbs),
## Ultra Heavy unlimited.
const IBJJF_CLASSES: Array = [
	[136, "Light Feather / 136 lbs"],
	[149, "Feather / 149 lbs"],
	[162, "Light / 162 lbs"],
	[175, "Middle / 175 lbs"],
	[189, "Medium Heavy / 189 lbs"],
	[202, "Heavy / 202 lbs"],
	[215, "Super Heavy / 215 lbs"],
	[9999, "Ultra Heavy / 215+ lbs"],
]

var first_name: String = "Open"
var last_name: String = "Mat"
var nickname: String = ""
var country: String = "br"
var height_cm: int = 185
var weight_lbs: int = 155
var physique_cell: Vector2i = Vector2i(20, 20)
var archetype_id: String = "wrestler"
## Appearance: generic face (original CAF opponent records, tools/export_caf_characters.py
## FACE_RECORDS), skin shade over the composed skin and hair colour (0 = the face's own).
var face: int = 0
var skin_shade: int = SKIN_SHADES.size() / 2
var hair_color: int = 0
## HAIR STYLE: 0 = the face's own haircut, 1..N = CafHairStyles.
var hair_style: int = 0
var rashguard_hsv: Vector3 = DEFAULT_RASHGUARD_HSV
var trunks_hsv: Vector3 = DEFAULT_TRUNKS_HSV
## Career progression: points earned per bout, spent +1 at a time on a rating.
var skill_points: int = 0
var upgrades: Dictionary = {}
## Catalog athletes have authored match ratings independent of CAF progression.
var catalog_athlete: bool = false
## Existing careers retain their saved balance until a new build is confirmed.
var career_build: bool = false
var badge: GrapplingAttributes.Badge = GrapplingAttributes.Badge.NONE
## Receipts belong to this visit. Loading a profile starts a fresh undo history.
var _purchase_prices: Dictionary[String, Array] = {}
var wins: int = 0
var losses: int = 0
var draws: int = 0


func physique_x() -> float:
	return CafPhysique.cell_to_value(physique_cell.x)


func physique_y() -> float:
	## Grid rows grow downwards; the original stores Y = (40 - row) * 2.5.
	return CafPhysique.cell_to_value(CafPhysique.GRID_CELLS - physique_cell.y)


func display_name() -> String:
	return ("%s %s" % [first_name, last_name]).strip_edges()


func weight_class() -> String:
	for entry: Array in WEIGHT_CLASSES:
		if weight_lbs <= int(entry[0]):
			return String(entry[1])
	return String(WEIGHT_CLASSES[-1][1])


func ibjjf_weight_class() -> String:
	## Division name on IBJJF brackets and rankings. Example: 170 lbs -> "MIDDLE"
	for entry: Array in IBJJF_CLASSES:
		if weight_lbs <= int(entry[0]):
			return String(entry[1]).get_slice(" /", 0).to_upper()
	return String(IBJJF_CLASSES[-1][1]).get_slice(" /", 0).to_upper()


func event_weight_class(org: String) -> String:
	## The division as the organization names it.
	return ibjjf_weight_class() if org == "IBJJF" else weight_class().to_upper()


func weight_class_index() -> int:
	for index: int in range(WEIGHT_CLASSES.size()):
		if weight_lbs <= int(WEIGHT_CLASSES[index][0]):
			return index
	return WEIGHT_CLASSES.size() - 1


static func class_range(index: int) -> Vector2i:
	## Lightest/heaviest weigh-in of a division (previous limit + 1 .. limit).
	var low: int = WEIGHT_MIN_LBS if index == 0 else int(WEIGHT_CLASSES[index - 1][0]) + 1
	return Vector2i(low, int(WEIGHT_CLASSES[index][0]))


func change_weight_class(step: int) -> void:
	## L2/R2: move to the next division and weigh in at its limit.
	var index: int = clampi(weight_class_index() + step, 0, WEIGHT_CLASSES.size() - 1)
	weight_lbs = class_range(index).y


func change_weight(lbs: int) -> void:
	## L1/R1: adjust inside the chosen division.
	var limits: Vector2i = class_range(weight_class_index())
	weight_lbs = clampi(weight_lbs + lbs, limits.x, limits.y)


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
	hair_color = clampi(hair_color, 0, HAIR_COLORS.size() - 1)
	hair_style = clampi(hair_style, 0, CafHairStyles.count())
	if not archetype_id in CafArchetype.ids():
		archetype_id = CafArchetype.ids()[0]
	physique_cell = physique_cell.clamp(
		Vector2i.ZERO, Vector2i(CafPhysique.GRID_CELLS, CafPhysique.GRID_CELLS)
	)


func archetype() -> CafArchetype:
	return CafArchetype.named(archetype_id)


func cycle_archetype(step: int) -> void:
	var all_ids: PackedStringArray = CafArchetype.ids()
	archetype_id = all_ids[posmod(all_ids.find(archetype_id) + step, all_ids.size())]


func build_modifiers() -> Dictionary[String, int]:
	## Open Mat trade-offs relative to 155 lb / 185 cm and a centered physique grid.
	if not career_build:
		return {}
	var mass: int = roundi(clampf((weight_lbs - 155.0) / 20.0, -3.0, 5.0))
	var reach: int = roundi((height_cm - 185.0) / 8.0)
	var distribution: int = roundi((physique_y() - 50.0) / 16.0)
	return {
		"strength": mass, "cardio": -mass, "bottom_offense": reach,
		"takedown_defense": -reach, "top_offense": distribution,
		"bottom_defense": -distribution,
	}


func ratings(neutral_body: bool = false) -> Dictionary:
	## Investments persist when editing the style. Its ceilings apply immediately.
	var style: CafArchetype = archetype()
	var out: Dictionary = style.base_ratings(50.0 if neutral_body else physique_x())
	var caps: Dictionary = {} if catalog_athlete else style.rating_caps()
	var modifiers: Dictionary[String, int] = {}
	if not neutral_body:
		modifiers = build_modifiers()
	for key: String in out:
		var modifier: int = modifiers.get(key, 0)
		var cap: int = _build_cap(int(caps.get(key, CafArchetype.RATING_MAX)), modifier)
		out[key] = clampi(int(out[key]) + modifier + int(upgrades.get(key, 0)), 1, cap)
	return out


func overall() -> int:
	return CafArchetype.overall(ratings())


func archetype_locked() -> bool:
	## Style can always be changed in Create a Fighter (upgrades apply on top).
	return false


static func upgrade_cost(rating: int) -> int:
	## 2 points below 60, then +1 every 5 rating points (60: 3 ... 95: 10).
	return UPGRADE_COST_MIN + maxi(rating - UPGRADE_COST_FROM, 0) / UPGRADE_COST_STEP


func rating_cap(key: String) -> int:
	## The highest playable rating for this style, e.g. wrestler submission offense is 69.
	if catalog_athlete:
		return CafArchetype.RATING_MAX
	var cap: int = int(archetype().rating_caps().get(key, 0))
	var modifier: int = build_modifiers().get(key, 0) if career_build else 0
	return _build_cap(cap, modifier) if cap > 0 else 0


static func _build_cap(style_cap: int, modifier: int) -> int:
	var maximum: int = 99 if style_cap == 99 else 98
	return clampi(style_cap + modifier, 1, maximum)


func next_upgrade_cost(key: String) -> int:
	## Every point already bought in this attribute adds 1 SP to its current tier price.
	return upgrade_cost(int(ratings().get(key, 0))) + maxi(int(upgrades.get(key, 0)), 0)


func can_upgrade(key: String) -> bool:
	var current: int = int(ratings().get(key, CafArchetype.RATING_MAX))
	return current < rating_cap(key) and skill_points >= next_upgrade_cost(key)


func upgrade(key: String) -> bool:
	if not can_upgrade(key):
		return false
	var price: int = next_upgrade_cost(key)
	skill_points -= price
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
	skill_points += int(_purchase_prices[key].pop_back())
	return true


func award_bout(result: int, by_submission: bool) -> int:
	## result: 1 win, 0 draw, -1 loss. Returns the skill points earned.
	var earned: int = POINTS_PER_BOUT
	if result > 0:
		wins += 1
		earned += POINTS_PER_WIN + (POINTS_PER_SUBMISSION_WIN if by_submission else 0)
	elif result < 0:
		losses += 1
	else:
		draws += 1
	skill_points += earned
	return earned


func record_text() -> String:
	return "%d-%d-%d" % [wins, losses, draws]


func build_attributes() -> GrapplingAttributes:
	## Current ratings (archetype + upgrades; heavier physique = stronger, less cardio).
	var attributes: GrapplingAttributes = CafArchetype.attributes_from(ratings())
	attributes.badge = badge if career_build else GrapplingAttributes.Badge.NONE
	return attributes


func character() -> String:
	return "face_%02d" % face


func appearance() -> Dictionary:
	## Extra CafCharacter colours for the created fighter (skin, hair, gear).
	var out: Dictionary = {
		"skin_tint": SKIN_SHADES[skin_shade],
		"rashguard": gear_color("rashguard"),
		"trunks": gear_color("trunks"),
	}
	if hair_color > 0:
		out["hair"] = HAIR_COLORS[hair_color]
	if hair_style > 0:
		out["hair_style"] = hair_style
	return out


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
		"hair":
			hair_color = posmod(hair_color + step, HAIR_COLORS.size())
		"hair_style":
			hair_style = posmod(hair_style + step, CafHairStyles.count() + 1)


func apply_to(rig: FighterRig) -> int:
	var weight_shift: float = (weight_lbs - 155.0) * 0.2 if career_build else 0.0
	return CafPhysique.apply(rig, clampf(physique_x() + weight_shift, 0.0, 100.0), physique_y(), height_cm)


func to_dict() -> Dictionary:
	return {
		"first_name": first_name,
		"last_name": last_name,
		"nickname": nickname,
		"country": country,
		"height_cm": height_cm,
		"weight_lbs": weight_lbs,
		"physique_cell": [physique_cell.x, physique_cell.y],
		"archetype": archetype_id,
		"career_build": career_build,
		"badge": badge,
		"face": face,
		"skin_shade": skin_shade,
		"hair_color": hair_color,
		"hair_style": hair_style,
		"rashguard_hsv": [rashguard_hsv.x, rashguard_hsv.y, rashguard_hsv.z],
		"trunks_hsv": [trunks_hsv.x, trunks_hsv.y, trunks_hsv.z],
		"skill_points": skill_points,
		"upgrades": upgrades,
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
	profile.career_build = bool(data.get("career_build", false))
	var saved_badge: int = int(data.get("badge", 0))
	if profile.career_build and saved_badge in GrapplingAttributes.Badge.values():
		profile.badge = saved_badge as GrapplingAttributes.Badge
	profile.face = int(data.get("face", profile.face))
	profile.skin_shade = int(data.get("skin_shade", profile.skin_shade))
	profile.hair_color = int(data.get("hair_color", profile.hair_color))
	profile.hair_style = int(data.get("hair_style", 0))
	profile.rashguard_hsv = _hsv_from(data.get("rashguard_hsv", []), DEFAULT_RASHGUARD_HSV)
	profile.trunks_hsv = _hsv_from(data.get("trunks_hsv", []), DEFAULT_TRUNKS_HSV)
	profile.skill_points = maxi(int(data.get("skill_points", 0)), 0)
	var saved_upgrades: Dictionary = data.get("upgrades", {})
	for key: String in saved_upgrades:
		profile.upgrades[key] = maxi(int(saved_upgrades[key]), 0)
	var record: Array = data.get("record", [0, 0, 0])
	if record.size() == 3:
		profile.wins = int(record[0])
		profile.losses = int(record[1])
		profile.draws = int(record[2])
	var cell: Array = data.get("physique_cell", [20, 20])
	if cell.size() == 2:
		profile.physique_cell = Vector2i(int(cell[0]), int(cell[1]))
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
