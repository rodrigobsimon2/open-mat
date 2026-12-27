class_name CareerRoster
extends RefCounted
## The athletes of the career (operator 19/12/2026: "os atletas do pódio não refletem quem
## eu lutei, acho que vamos precisar montar um roster", "15 de cada categoria", "hoje também
## não temos rating de atletas nem vida para eles"). 15 per IBJJF weight division, written by
## tools/roster_scrape from the public no-gi rankings: the ranking names and
## academies are kept. A row: {"id", "name", "gym", "division", "weight_kg", "archetype",
## "overall", "wins", "losses", "submissions", "country", "born", "ibjjf_base", "flo_base"}.
## That file is the first season: with a career, all() and in_division() give the circuit
## of its year (CareerCircuit: ages, ratings, retirements and rookies).
## What happens to each one during a career is in CareerState.roster_log, by id:
## {"w", "l", "flo", "ibjjf": [{"season", "placement", "stars"}]}, from the brackets the
## player was in. RivalBody draws by name, then applies optional CAF settings by roster id.
## Example: CareerRoster.in_division("MIDDLE")[0]["name"]

const PATH: String = "res://assets/career/roster.json"

static var _rows: Array[Dictionary] = []


static func all(state: CareerState = null) -> Array[Dictionary]:
	if state != null:
		return CareerCircuit.active(state)
	if _rows.is_empty():
		var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(PATH))
		_rows.assign(parsed.get("athletes", []) if parsed is Dictionary else [])
	return _rows


static func look_for(roster_id: String) -> Dictionary:
	if not roster_id.is_empty():
		for row: Dictionary in all():
			if row["id"] == roster_id:
				var look: Variant = row.get("look")
				return look if look is Dictionary else {}
	return {}


static func circuit(state: CareerState = null) -> Array[Dictionary]:
	## Who fights the IBJJF and the ADCC, and is ranked there and by the Flo: everyone but
	## the few under an exclusive UFC BJJ contract (operator 20/12/2026: "se ele é campeão
	## do UFC BJJ ele não pode competir IBJJF nem ADCC"; CareerUfcBjj.exclusive).
	var away: Dictionary = CareerUfcBjj.exclusive(state)
	return all(state).filter(func(row: Dictionary) -> bool: return not away.has(str(row["id"])))


static func in_division(division: String, state: CareerState = null) -> Array[Dictionary]:
	## A division's athletes. Example: in_division("LIGHT").size() -> 15
	return circuit(state).filter(func(row: Dictionary) -> bool: return str(row["division"]) == division)


static func division_for(kg: float) -> String:
	## The division that holds a body weight. Example: division_for(80.0) -> "MIDDLE"
	var names: PackedStringArray = divisions()
	for index: int in range(names.size()):
		if kg / CafProfile.LBS_TO_KG <= float(CafProfile.WEIGHT_CLASSES[index][0]):
			return names[index]
	return names[-1]


static func divisions() -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Array in CafProfile.WEIGHT_CLASSES:
		out.append(str(entry[1]).get_slice(" /", 0).to_upper())
	return out


static func gym_id(gym: String) -> String:
	## What picks an academy's uniform fabric (CafStandardUniform.red_style): the id of
	## one the game knows, else its own name. "CheckMat Mafra" -> "checkmat"
	for known: String in CareerTournament.GYM_IDS:
		if known.to_lower().trim_suffix(" hq") in gym.to_lower():
			return str(CareerTournament.GYM_IDS[known])
	return gym.to_lower()


## How many of each division wear a brand's kit instead of their academy's fabric.
const KIT_PLACES: int = 5
## The UFC BJJ's own uniform (EventKits), never a rival's choice.
const EVENT_BRAND: String = "hayabusa"


static func brand_kits(athlete: Dictionary, state: CareerState = null) -> Dictionary:
	## {"rashguard_kit", "trunks_kit"} of one brand for the best KIT_PLACES of a division
	## in the career's year (operator 19/12/2026: "os que estão em rankings mais altos
	## não podem usar kits genericos e sim os kits das marcas"); {} for the others. The
	## brand is his own, by id. At a UFC BJJ card EventKits still dresses everyone.
	var better: int = in_division(str(athlete["division"]), state).filter(func(row: Dictionary) -> bool: return int(row["overall"]) > int(athlete["overall"])).size()
	if better >= KIT_PLACES:
		return {}
	var shirts: Dictionary = _by_brand(CafRashKits.kits())
	var shorts: Dictionary = _by_brand(CafTrunksKits.catalog.kits())
	var brands: Array = shirts.keys().filter(func(brand: String) -> bool: return shorts.has(brand) and brand != EVENT_BRAND)
	if brands.is_empty():
		return {}
	brands.sort()
	var pick: int = absi(hash(str(athlete["id"])))
	var brand: String = brands[pick % brands.size()]
	return {"rashguard_kit": shirts[brand][pick / 7 % shirts[brand].size()], "trunks_kit": shorts[brand][pick / 7 % shorts[brand].size()]}


static func _by_brand(kits: Array) -> Dictionary:
	var out: Dictionary = {}
	for kit: Dictionary in kits:
		if not str(kit.get("brand", "")).is_empty():
			out.get_or_add(str(kit["brand"]), []).append(str(kit["id"]))
	return out


static func record_of(state: CareerState, athlete: Dictionary) -> Vector2i:
	## (wins, losses): the ones he arrived with plus the career's.
	var log: Dictionary = state.roster_log.get(str(athlete["id"]), {}) if state != null else {}
	return Vector2i(int(athlete["wins"]) + int(log.get("w", 0)), int(athlete["losses"]) + int(log.get("l", 0)))


static func record_cup(state: CareerState, event: CareerCalendar.CareerEvent, cup: CareerTournament) -> void:
	## A finished bracket in the life of its roster athletes: bouts won and lost, the
	## medal in the IBJJF ranking and the FloGrappling points.
	var tally: Dictionary = cup.bout_tally()
	var field: int = 0
	for entrant: CareerTournament.Entrant in cup.entrants:
		field += entrant.overall
	var win: int = FloRanking.win_points(field / cup.entrants.size())  # a win over the field's average
	var medals: Dictionary = {}
	var podium: Dictionary = cup.podium_entrants()
	for place: int in podium:
		for entrant: int in podium[place]:
			medals[entrant] = place
	for index: int in range(1, cup.entrants.size()):
		var rival: CareerTournament.Entrant = cup.entrants[index]
		if rival.roster_id.is_empty():
			continue
		var log: Dictionary = state.roster_log.get_or_add(rival.roster_id, {"w": 0, "l": 0, "flo": 0, "ibjjf": []})
		var bouts: Vector2i = tally.get(index, Vector2i.ZERO)
		log["w"] = int(log["w"]) + bouts.x
		log["l"] = int(log["l"]) + bouts.y
		log["last"] = event.id  # live_week leaves this event's record to the bracket
		var place: int = int(medals.get(index, 0))
		if event.org in CareerCatalog.FLO_ORGS:
			log["flo"] = int(log["flo"]) + bouts.x * win + FloRanking.medal_points(place, event.stars)
		if event.org == "IBJJF" and event.stars > 0 and place > 0:
			log["ibjjf"].append({"season": state.year, "placement": place, "stars": event.stars, "absolute": event.absolute, "gi": event.is_gi()})


## Share of the roster that fights a small event of a week (the big ones:
## CareerTournament.SLAM_SHOW and WORLDS_SHOW). Open Mat's calibration.
const OPEN_SHOW: float = 0.2


static func live_week(state: CareerState) -> void:
	## The week that just ended in the records of the roster (operator 19/12/2026: "parece
	## que o histórico/cartel do roster não está atualizando"): only who shared a bracket
	## with the athlete ever fought. Every athlete who went to an IBJJF or ADCC event of
	## that week wins bouts by his overall until he loses one; whoever was in the athlete's
	## own bracket keeps the bracket's record. Records only: the ranking points of the
	## rivals still come from their bases along the calendar.
	## Example: CareerRoster.live_week(state); CareerRoster.record_of(state, athlete)
	var before: int = state.stamp() - 1
	if before < 0:
		return
	var year: int = CareerState.START_YEAR + before / 48
	var month: int = (before / 4) % 12 + 1
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(year, month):
		if event.week != before % 4 + 1 or not event.org in CareerCatalog.FLO_ORGS:
			continue
		var big: bool = event.grand_slam_or_adcc()
		var share: float = OPEN_SHOW if not big else (CareerTournament.WORLDS_SHOW if event.stars >= 7 or event.ruleset == BoutRules.ADCC_WORLDS else CareerTournament.SLAM_SHOW)
		for athlete: Dictionary in circuit(state):
			var id: String = str(athlete["id"])
			var log: Dictionary = state.roster_log.get(id, {})
			var rng: RandomNumberGenerator = RandomNumberGenerator.new()
			rng.seed = hash("%s/life/%s" % [event.id, id])
			if str(log.get("last", "")) == event.id or rng.randf() >= share:
				continue
			log = state.roster_log.get_or_add(id, {"w": 0, "l": 0, "flo": 0, "ibjjf": []})
			var chance: float = 0.35 + 0.55 * clampf((float(athlete["overall"]) - 60.0) / 27.0, 0.0, 1.0)
			var rounds: int = 4 if big else 3
			var won: int = 0
			while won < rounds and rng.randf() < chance:
				won += 1
			log["w"] = int(log["w"]) + won
			log["l"] = int(log["l"]) + (0 if won == rounds else 1)
