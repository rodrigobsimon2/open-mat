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
const WEIGHT_MAX_LBS: int = 390
const COUNTRIES: PackedStringArray = ["br", "us", "ca", "gb", "jp"]
## Skill points per bout (Open Mat design): every bout pays, winning and
## finishing pay more. Upgrade cost grows at the original 70/80/90 rating badges.
const POINTS_PER_BOUT: int = 3
const POINTS_PER_WIN: int = 2
const POINTS_PER_SUBMISSION_WIN: int = 1
const UPGRADE_COST_STEPS: PackedInt32Array = [70, 80, 90]
## Upper limit (lbs) and label of each division, lightest first.
const WEIGHT_CLASSES: Array = [
	[155, "Lightweight / 155 lbs"],
	[170, "Welterweight / 170 lbs"],
	[185, "Middleweight / 185 lbs"],
	[205, "Light Heavyweight / 205 lbs"],
	[265, "Heavyweight / 265 lbs"],
	[390, "Super Heavyweight / 265+ lbs"],
]

var first_name: String = "Open"
var last_name: String = "Mat"
var nickname: String = ""
var country: String = "br"
var height_cm: int = 185
var weight_lbs: int = 155
var physique_cell: Vector2i = Vector2i(20, 20)
var archetype_id: String = "wrestler"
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
