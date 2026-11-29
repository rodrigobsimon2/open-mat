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
## Skill points per bout (Open Mat design): every bout pays, winning and
## finishing pay more. Upgrade cost grows at the original 70/80/90 rating badges.
const POINTS_PER_BOUT: int = 3
const POINTS_PER_WIN: int = 2
const POINTS_PER_SUBMISSION_WIN: int = 1
const UPGRADE_COST_STEPS: PackedInt32Array = [70, 80, 90]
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
## screens. Limits written from memory of the federation's table (not checked
## against the current rulebook); Ultra Heavy has no upper limit.
const IBJJF_CLASSES: Array = [
	[136, "Light Feather"],
	[149, "Feather"],
	[162, "Light"],
	[175, "Middle"],
	[188, "Medium Heavy"],
	[202, "Heavy"],
	[215, "Super Heavy"],
	[9999, "Ultra Heavy"],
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
## Career progression: points earned per bout, spent +1 at a time on a rating.
var skill_points: int = 0
var upgrades: Dictionary = {}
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
			return String(entry[1]).to_upper()
	return String(IBJJF_CLASSES[-1][1]).to_upper()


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
	if not archetype_id in CafArchetype.ids():
		archetype_id = CafArchetype.ids()[0]
	physique_cell = physique_cell.clamp(
		Vector2i.ZERO, Vector2i(CafPhysique.GRID_CELLS, CafPhysique.GRID_CELLS)
	)


func archetype() -> CafArchetype:
	return CafArchetype.named(archetype_id)


func cycle_archetype(step: int) -> void:
	if archetype_locked():
		return
	var all_ids: PackedStringArray = CafArchetype.ids()
	archetype_id = all_ids[posmod(all_ids.find(archetype_id) + step, all_ids.size())]


func ratings() -> Dictionary:
	## Archetype starting ratings + spent upgrades, capped at 99.
	var out: Dictionary = archetype().base_ratings(physique_x())
	for key: String in out:
		out[key] = mini(int(out[key]) + int(upgrades.get(key, 0)), CafArchetype.RATING_MAX)
	return out


func overall() -> int:
	return CafArchetype.overall(ratings())


func archetype_locked() -> bool:
	## The archetype is chosen once: spending a point commits the fighter to it.
	for value: Variant in upgrades.values():
		if int(value) > 0:
			return true
	return false


static func upgrade_cost(rating: int) -> int:
	## 1 point below 70, then 2/3/4 from 70, 80 and 90.
	var cost: int = 1
	for step: int in UPGRADE_COST_STEPS:
		if rating >= step:
			cost += 1
	return cost


func can_upgrade(key: String) -> bool:
	var current: int = int(ratings().get(key, CafArchetype.RATING_MAX))
	return current < CafArchetype.RATING_MAX and skill_points >= upgrade_cost(current)


func upgrade(key: String) -> bool:
	if not can_upgrade(key):
		return false
	skill_points -= upgrade_cost(int(ratings()[key]))
	upgrades[key] = int(upgrades.get(key, 0)) + 1
	return true


func refund(key: String) -> bool:
	## Undo one upgrade bought in the current editing session.
	if int(upgrades.get(key, 0)) <= 0:
		return false
	upgrades[key] = int(upgrades[key]) - 1
	skill_points += upgrade_cost(int(ratings()[key]))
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
	return CafArchetype.attributes_from(ratings())


func character() -> String:
	return "face_%02d" % face


func appearance() -> Dictionary:
	## Extra CafCharacter colours for the created fighter.
	var out: Dictionary = {"skin_tint": SKIN_SHADES[skin_shade]}
	if hair_color > 0:
		out["hair"] = HAIR_COLORS[hair_color]
	return out


func cycle_appearance(key: String, step: int) -> void:
	match key:
		"face":
			face = posmod(face + step, FACE_COUNT)
		"skin":
			skin_shade = posmod(skin_shade + step, SKIN_SHADES.size())
		"hair":
			hair_color = posmod(hair_color + step, HAIR_COLORS.size())


func apply_to(rig: FighterRig) -> int:
	return CafPhysique.apply(rig, physique_x(), physique_y(), height_cm)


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
		"face": face,
		"skin_shade": skin_shade,
		"hair_color": hair_color,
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
	profile.face = int(data.get("face", profile.face))
	profile.skin_shade = int(data.get("skin_shade", profile.skin_shade))
	profile.hair_color = int(data.get("hair_color", profile.hair_color))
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
