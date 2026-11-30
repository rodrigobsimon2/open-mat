class_name AthleteRoster
extends RefCounted
## The career's real-athlete roster and its divisions (operator's plan,
## docs/roster/plano_de_roster.md: Nogipedia men's top 10 per division, no
## athlete in two divisions, 66 in all). Data: data/roster/athletes.json
## (tools/build_roster.py). Divisions carry the game limit in lbs, the
## CafProfile.WEIGHT_CLASSES they cover (Heavyweight takes Cruiserweight,
## Heavyweight and Super Heavyweight) and the IBJJF No-Gi division name, so a
## created fighter of any weight finds his roster division.
## Example: AthleteRoster.in_division("welterweight")[0].name -> "Mica Galvão"

const PATH: String = "res://data/roster/athletes.json"

static var _loaded_path: String = ""
static var _athletes: Array[RosterAthlete] = []
static var _by_id: Dictionary = {}
static var _divisions: Array[Dictionary] = []


static func load_roster(path: String = PATH) -> bool:
	## (Re)reads the JSON; false when it is missing or malformed.
	_loaded_path = path
	_athletes.clear()
	_by_id.clear()
	_divisions.clear()
	if not FileAccess.file_exists(path):
		push_warning("AthleteRoster: %s not found" % path)
		return false
	var data: Variant = JSON.parse_string(FileAccess.get_file_as_string(path))
	if not data is Dictionary:
		push_warning("AthleteRoster: %s is not a roster" % path)
		return false
	for entry: Variant in (data as Dictionary).get("divisions", []):
		_divisions.append(entry as Dictionary)
	for entry: Variant in (data as Dictionary).get("athletes", []):
		var athlete: RosterAthlete = RosterAthlete.from_dict(entry as Dictionary)
		if athlete.id.is_empty() or _by_id.has(athlete.id):
			push_warning("AthleteRoster: skipped athlete without a unique id (%s)" % athlete.name)
			continue
		_athletes.append(athlete)
		_by_id[athlete.id] = athlete
	return true


static func _ensure() -> void:
	if _loaded_path.is_empty():
		load_roster()


static func all() -> Array[RosterAthlete]:
	_ensure()
	return _athletes


static func by_id(athlete_id: String) -> RosterAthlete:
	_ensure()
	return _by_id.get(athlete_id) as RosterAthlete


static func divisions() -> Array[Dictionary]:
	## Lightest first: {"id", "name", "nogipedia", "limit_lbs", "caf_classes", "ibjjf", "default_height_cm"}.
	_ensure()
	return _divisions


static func division(division_id: String) -> Dictionary:
	for entry: Dictionary in divisions():
		if str(entry["id"]) == division_id:
			return entry
	return {}


static func division_ids() -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Dictionary in divisions():
		out.append(str(entry["id"]))
	return out


static func in_division(division_id: String) -> Array[RosterAthlete]:
	## The division's athletes in ranking order (#1 first).
	var out: Array[RosterAthlete] = []
	for athlete: RosterAthlete in all():
		if athlete.division == division_id:
			out.append(athlete)
	out.sort_custom(func(a: RosterAthlete, b: RosterAthlete) -> bool: return a.division_rank < b.division_rank)
	return out


static func division_for_class_index(class_index: int) -> String:
	## CafProfile.WEIGHT_CLASSES index -> roster division id.
	for entry: Dictionary in divisions():
		if class_index in Array(entry.get("caf_classes", [])).map(func(v: Variant) -> int: return int(v)):
			return str(entry["id"])
	return str(divisions()[-1]["id"]) if not divisions().is_empty() else ""


static func division_for_weight(lbs: int) -> String:
	## The lightest division whose limit holds `lbs` (heavier: the last one).
	for entry: Dictionary in divisions():
		if lbs <= int(entry["limit_lbs"]):
			return str(entry["id"])
	return str(divisions()[-1]["id"]) if not divisions().is_empty() else ""


static func division_for_profile(profile: CafProfile) -> String:
	return division_for_class_index(profile.weight_class_index())


static func of_gym(gym_id: String) -> Array[RosterAthlete]:
	## Teammates at a career academy (CareerCatalog.GYMS id).
	var out: Array[RosterAthlete] = []
	for athlete: RosterAthlete in all():
		if athlete.gym_id == gym_id:
			out.append(athlete)
	return out
