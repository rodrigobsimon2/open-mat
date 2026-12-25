class_name CareerCircuit
extends RefCounted
## The roster along the years, as in NBA 2K (operator 19/12/2026: "overall descem e sobem
## conforme a idade", "tem um potential em cada lutador e seu estilo de luta, categoria de
## peso", "tem um peak age para o potential e depois disso é descendente, a cada ano vão
## surgindo novos lutadores no circuito, alguns se aposentam", "nosso atleta envelhece
## também"). The file of the roster is the first season. What changed since is in
## CareerState.circuit: {"ovr": {id: overall}, "retired": [id], "rookies": [athlete]}.
## Every draw is seeded by the athlete and the year, so a reloaded save is the same.
## Every number here is Open Mat's calibration.
## Example: CareerCircuit.peak_age("ULTRA HEAVY", "guard_player") -> 31

const EARLY_STYLES: PackedStringArray = ["wrestler", "judoka"]
const LATE_STYLES: PackedStringArray = ["guard_player", "pressure_passer"]
const RETIRE_FROM: int = 33
const RETIRE_AGE: int = 40
const OVERALL_FLOOR: int = 50
const POTENTIAL_MAX: int = 95
## Ranking places a point of overall is worth (the scraper rates 86 to 62 over 15 places).
const PLACES_PER_POINT: float = 14.0 / 24.0
## Most a physical rating of the player's loses to age, and what a year takes.
const WEAR_MAX: int = 25
const GRADES: Array[Array] = [[90, "A+"], [85, "A"], [80, "B+"], [75, "B"], [70, "C+"], [65, "C"]]


static func peak_age(division: String, archetype: String) -> int:
	## Light divisions peak earlier (27) than heavy ones (30); wrestlers and judokas a
	## year sooner, guard players and passers a year later.
	var place: int = CareerRoster.divisions().find(division)
	var peak: int = 27 + (place if place >= 0 else 4) * 3 / 8
	return peak - int(archetype in EARLY_STYLES) + int(archetype in LATE_STYLES)


static func potential(athlete: Dictionary) -> int:
	## The best overall he can reach: his own when he arrived at his peak, above it the
	## younger he arrived. Example: a 22-year-old rated 62 -> 63 to 74
	if athlete.has("potential"):
		return int(athlete["potential"])
	var room: int = peak_age(str(athlete["division"]), str(athlete["archetype"])) - (CareerState.START_YEAR - int(athlete["born"]))
	var overall: int = int(athlete["overall"])
	return overall if room <= 0 else mini(POTENTIAL_MAX, overall + 1 + absi(hash("%s/potential" % athlete["id"])) % (room * 2))


static func grade(points: int) -> String:
	## The potential as the letter the table shows. Example: grade(86) -> "A"
	for step: Array in GRADES:
		if points >= int(step[0]):
			return str(step[1])
	return "D"


static func active(state: CareerState) -> Array[Dictionary]:
	## The circuit of the career's year: who has not retired and who arrived since, each
	## with "age", "potential" and today's "overall"; the ranking bases follow the overall.
	var out: Array[Dictionary] = []
	var retired: Array = state.circuit.get("retired", [])
	var rows: Array = []
	rows.append_array(CareerRoster.all())
	rows.append_array(state.circuit.get("rookies", []))
	for base: Dictionary in rows:
		if not base["id"] in retired:
			out.append(_today(state, base))
	return out


static func _today(state: CareerState, base: Dictionary) -> Dictionary:
	var row: Dictionary = base.duplicate()
	row["age"] = state.year - int(base["born"])
	row["potential"] = potential(base)
	var now: int = int(state.circuit.get("ovr", {}).get(base["id"], base["overall"]))
	var places: float = float(int(base["overall"]) - now) * PLACES_PER_POINT
	row["overall"] = now
	row["ibjjf_base"] = roundi(float(base["ibjjf_base"]) * pow(0.8, places))
	row["flo_base"] = roundi(float(base["flo_base"]) * pow(0.85, places))
	return row


static func drift(age: int, peak: int, rng: RandomNumberGenerator) -> int:
	## What a year does to an overall: +1 to +3 on the way up, -1 to +1 around the peak,
	## then -1, -2 and -3 the further past it. Example: drift(36, 28, rng) -> -3
	if age < peak - 1:
		return rng.randi_range(1, 3)
	if age <= peak + 1:
		return rng.randi_range(-1, 1)
	return -clampi(1 + (age - peak - 2) / 2, 1, 3)


static func retires(age: int, overall: int, rng: RandomNumberGenerator) -> bool:
	## From 33 the chance grows with age and with a rating under 70; at 40 he is out.
	if age < RETIRE_FROM:
		return false
	return age >= RETIRE_AGE or rng.randf() < 0.08 * (age - RETIRE_FROM + 1) + 0.02 * maxi(0, 70 - overall)


static func new_year(state: CareerState, profile: CafProfile) -> void:
	## The turn of the year, after CareerState.year moved: every athlete a year older,
	## the retired out, a rookie in each open place, and the player's own wear. Posts who
	## left and who arrived.
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	var left: PackedStringArray = []
	var arrived: PackedStringArray = []
	var field: Array[Dictionary] = active(state)
	var ratings: Dictionary = state.circuit.get_or_add("ovr", {})
	for athlete: Dictionary in field:
		rng.seed = hash("%s/%d" % [athlete["id"], state.year])
		var age: int = int(athlete["age"])
		var overall: int = int(athlete["overall"])
		if retires(age, overall, rng):
			state.circuit.get_or_add("retired", []).append(athlete["id"])
			var rookie: Dictionary = _rookie(state, athlete, field[rng.randi() % field.size()], rng)
			state.circuit.get_or_add("rookies", []).append(rookie)
			left.append(str(athlete["name"]))
			arrived.append(str(rookie["name"]))
			continue
		var step: int = drift(age, peak_age(str(athlete["division"]), str(athlete["archetype"])), rng)
		ratings[athlete["id"]] = clampi(overall + step, OVERALL_FLOOR, maxi(overall, int(athlete["potential"])))
	if not left.is_empty():
		state.post(CareerCatalog.FLO_NEWS, LocalText.message("Retired from competition: %s. New on the circuit: %s.") % [", ".join(left), ", ".join(arrived)], 0)
	_age_player(state, profile)


static func first_season(state: CareerState) -> void:
	## A new career's first season already has who is arriving (operator 25/12/2026:
	## "no new career primeira temporada já gere alguns para compor o roster"): one rookie
	## in each division, beside the roster, nobody retired for him. They are this year's
	## candidates to FloAward's breakthrough, with the player.
	## ponytail: generated like every later rookie, not read from the rankings; the
	## scraper (tools/roster_scrape) is the place if they must come from real newcomers.
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	var field: Array[Dictionary] = CareerRoster.all()
	for division: String in CareerRoster.divisions():
		var peers: Array[Dictionary] = field.filter(func(row: Dictionary) -> bool: return str(row["division"]) == division)
		rng.seed = hash("%s/first season" % division)
		state.circuit.get_or_add("rookies", []).append(_rookie(state, peers[-1], field[rng.randi() % field.size()], rng))


static func _rookie(state: CareerState, gone: Dictionary, like: Dictionary, rng: RandomNumberGenerator) -> Dictionary:
	## Who takes the place of a retired athlete: 20 to 23 years old, rated 58 to 66 with
	## a potential of 70 to 92, in the academy and with the style of someone on the circuit.
	var overall: int = rng.randi_range(58, 66)
	var places: float = float(86 - overall) * PLACES_PER_POINT
	var wins: int = rng.randi_range(8, 20)
	return {
		"id": "%s_r%d" % [gone["id"], state.year],
		"name": "%s %s" % [CareerTournament.FIRST_NAMES[rng.randi() % CareerTournament.FIRST_NAMES.size()], CareerTournament.LAST_NAMES[rng.randi() % CareerTournament.LAST_NAMES.size()]],
		"gym": like["gym"], "division": gone["division"], "weight_kg": gone["weight_kg"], "archetype": like["archetype"],
		"overall": overall, "potential": rng.randi_range(70, 92), "born": state.year - rng.randi_range(20, 23),
		"wins": wins, "losses": rng.randi_range(1, 6), "submissions": wins / 3, "country": gone["country"],
		"ibjjf_base": roundi(210.0 * pow(0.8, places)), "flo_base": roundi(1000.0 * pow(0.85, 15.0 + places / 2.0)),
		"style": Tendencies.drawn(rng),  # nobody has seen him fight: a small lean of his own
	}


static func player_peak(state: CareerState, profile: CafProfile) -> int:
	return peak_age(profile.division_name(), profile.archetype_id)


static func _age_player(state: CareerState, profile: CafProfile) -> void:
	## Past his peak the player loses 1 or 2 points of each physical rating a year, and
	## their ceilings with them (CafProfile.age_wear); technique stays.
	if profile == null or state.age() <= player_peak(state, profile):
		return
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = hash("player/%d" % state.year)
	var lost: PackedStringArray = []
	for key: String in CafArchetype.PHYSICAL:
		var wear: int = mini(WEAR_MAX - int(profile.age_wear.get(key, 0)), rng.randi_range(1, 2))
		profile.age_wear[key] = int(profile.age_wear.get(key, 0)) + wear
		lost.append("%s -%d" % [LocalText.label(str(CafArchetype.PHYSICAL_LABELS[key])), wear])
	state.post(CareerCatalog.GENERAL_NEWS, LocalText.message("%d years old, past the peak: %s.") % [state.age(), ", ".join(lost)], 0)
