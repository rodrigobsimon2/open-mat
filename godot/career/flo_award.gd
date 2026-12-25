class_name FloAward
extends RefCounted
## FloGrappling's Grappler of the Year, voted at the close of every season (operator
## 25/12/2026: "o prêmio de grappler do ano pela flograppling (equivalente ao mvp da
## NBA)", "o ranking da flograppling e o prêmio levam em conta também o ranking da
## ibjjf, lutas no geral, eventos e performance, overall"). A panel of VOTERS reads the
## season of the best CANDIDATES (FloRanking.season_score: bouts and medals of the year,
## the IBJJF season, the overall and, for the player, the grades of his bouts), each
## voter a little differently (NOISE), and gives 5, 3 and 1 to his three best, as the
## NBA's panel does with more places. The same year always votes the same way. The
## panel, the noise and the prizes are Open Mat's calibration, not FloGrappling's.
## Example: FloAward.ballot(state, "Me", 78)[0] -> {"name", "gym", "votes", "firsts", ...}

const VOTERS: int = 50
const CANDIDATES: int = 10
const PLACE_VOTES: PackedInt32Array = [5, 3, 1]
const NOISE: float = 0.12
const PRIZE: int = 15000
const WINNER_FOLLOWERS: int = 2000
const FINALIST_FOLLOWERS: int = 500
const LINE: String = "FLOGRAPPLING GRAPPLER OF THE YEAR"
## The three awards of the season's close.
const GRAPPLER: String = "grappler"
const BREAKTHROUGH: String = "breakthrough"
const SUBMISSION: String = "submission"
const AWARDS: PackedStringArray = [GRAPPLER, BREAKTHROUGH, SUBMISSION]
const TITLES: Dictionary = {GRAPPLER: "Grappler of the Year", BREAKTHROUGH: "Breakthrough Grappler of the Year", SUBMISSION: "Submission of the Year"}
const LINES: Dictionary = {GRAPPLER: LINE, BREAKTHROUGH: "FLOGRAPPLING BREAKTHROUGH GRAPPLER", SUBMISSION: "FLOGRAPPLING SUBMISSION OF THE YEAR"}
const SIDE_PRIZE: int = 5000
const SIDE_FOLLOWERS: int = 800
## What a newcomer's first season adds to his score for each point of potential above
## BREAKOUT_FROM: 200 to 640 for the 70 to 92 of a rookie, so that the player's first
## season has to be a good one to be the breakthrough.
const BREAKOUT_POINTS: int = 20
const BREAKOUT_FROM: int = 60
## Parts of finish_score.
const HARD_TO_FINISH: float = 0.3
const STAR_POINTS: float = 6.0
const EARLY_POINTS: float = 15.0
const EARLY_PER_MINUTE: float = 3.0
const LATE_POINTS: float = 10.0
const COMEBACK_POINTS: float = 15.0
const COMEBACK_SHARE: float = 0.2
const DEFAULT_SUBBED: int = 35
## The player's hold by the family of the chase that ended the bout (BoutStats).
const TECHNIQUES: Dictionary = {RouteTags.SUB_ARM: "arm lock", RouteTags.SUB_CHOKE: "choke", RouteTags.SUB_LEG: "leg lock"}


static func candidates(state: CareerState, athlete_name: String, overall: int) -> Array[Dictionary]:
	## The season of everyone on the circuit and the player's, best first: the rows of a
	## ranking table (IbjjfRanking.rival_row) with the season's "score".
	var rows: Array[Dictionary] = []
	var share: float = FloRanking.season_share(state)
	for athlete: Dictionary in CareerRoster.circuit(state):
		var score: int = FloRanking.season_score(state, athlete, share)
		if arrived(state, athlete):  # no ranking behind him yet: his first season is his promise
			score += BREAKOUT_POINTS * maxi(0, int(athlete.get("potential", 0)) - BREAKOUT_FROM)
		rows.append(IbjjfRanking.rival_row(state, athlete, score).merged({"score": score, "new": arrived(state, athlete)}))
	rows.append({"name": athlete_name, "gym": str(state.gym().get("name", "")), "score": FloRanking.player_season_score(state, overall), "is_player": true, "age": state.age(), "new": state.year == CareerState.START_YEAR})
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["score"]) > int(b["score"]))
	return rows


static func ballot(state: CareerState, athlete_name: String, overall: int) -> Array[Dictionary]:
	## The vote for Grappler of the Year as it would go today, the list of nominees
	## (operator 25/12/2026: "tem que fechar uma lista igual no 2K e no site da flo").
	return vote(candidates(state, athlete_name, overall), "grappler of the year/%d" % state.year)


static func breakthrough(state: CareerState, athlete_name: String, overall: int) -> Array[Dictionary]:
	## Breakthrough Grappler of the Year, the rookie's award (operator 25/12/2026:
	## "Breakthrough Grappler of the Year que equivale ao Rookie of the year", "qualquer
	## um que chegue no circuito 'pro no-gi', independente da idade"): the same season,
	## among those who arrived on the circuit this year (arrived). The player runs in his
	## first season.
	var new: Array[Dictionary] = candidates(state, athlete_name, overall).filter(func(row: Dictionary) -> bool: return bool(row["new"]))
	return vote(new, "breakthrough/%d" % state.year)


static func arrived(state: CareerState, athlete: Dictionary) -> bool:
	## Whether he came to the circuit this season: a rookie of this year's turn
	## (CareerCircuit._rookie ids end in "_r<year>"; a new career has its own,
	## CareerCircuit.first_season), at any age.
	return str(athlete["id"]).ends_with("_r%d" % state.year)


static func nominees(state: CareerState, award: String, athlete_name: String, overall: int) -> Array[Dictionary]:
	## The list of one of AWARDS. Example: nominees(state, SUBMISSION, "Me", 70)
	match award:
		BREAKTHROUGH:
			return breakthrough(state, athlete_name, overall)
		SUBMISSION:
			return vote(finishes(state, athlete_name), "submission of the year/%d" % state.year)
	return ballot(state, athlete_name, overall)


static func vote(field: Array[Dictionary], seed_text: String) -> Array[Dictionary]:
	## The panel on the CANDIDATES best "score" of `field`: each row gets "votes" (also
	## its "points", for the ranking table), "firsts" and its "position", most voted first.
	field = field.slice(0, CANDIDATES)
	for row: Dictionary in field:
		row.merge({"votes": 0, "firsts": 0})
	var rng := RandomNumberGenerator.new()
	rng.seed = hash(seed_text)
	for voter: int in VOTERS:
		var read: Array = []
		for index: int in field.size():
			read.append([float(field[index]["score"]) * (1.0 + rng.randf_range(-NOISE, NOISE)), index])
		read.sort_custom(func(a: Array, b: Array) -> bool: return a[0] > b[0])
		for place: int in mini(PLACE_VOTES.size(), read.size()):
			var row: Dictionary = field[int(read[place][1])]
			row["votes"] = int(row["votes"]) + PLACE_VOTES[place]
			row["firsts"] = int(row["firsts"]) + int(place == 0)
	field.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["votes"]) > int(b["votes"]))
	for index: int in field.size():
		field[index]["position"] = index + 1
		field[index]["points"] = field[index]["votes"]
	return field


# --- Submission of the Year ----------------------------------------------------


static func finish_score(finish: Dictionary) -> int:
	## What a finish is worth to the panel (operator 25/12/2026: "tem que levar em conta a
	## dificuldade de quem foi finalizado, o tipo de evento onde ocorreu, que minuto
	## ocorreu, como foi a luta se foi de virada ou não"): the rating of who tapped and how
	## rarely he is finished, the event's stars, a finish in the first minutes or in the
	## last one, and a finish from behind on points.
	## `finish`: {"overall", "subbed" (his losses by submission in 100), "stars", "at"
	## (bout-clock seconds), "length" (the bout's), "comeback"}.
	## Example: an 86 who is finished 15% of the time, Worlds, 0:40, from behind -> 86 + 10 + 42 + 13 + 15
	var at: float = float(finish["at"])
	var early: float = maxf(0.0, EARLY_POINTS - EARLY_PER_MINUTE * at / 60.0)
	var late: float = LATE_POINTS if at >= float(finish["length"]) - 60.0 else 0.0
	return roundi(
		float(finish["overall"]) + HARD_TO_FINISH * maxf(0.0, 50.0 - float(finish["subbed"]))
		+ STAR_POINTS * maxi(1, int(finish["stars"])) + maxf(early, late) + (COMEBACK_POINTS if bool(finish["comeback"]) else 0.0)
	)


static func finish_of(state: CareerState, event: CareerCalendar.CareerEvent, beaten: CareerTournament.Entrant, stats: BoutStats) -> Dictionary:
	## The player's finish, as the bout's record keeps it.
	var style: Dictionary = {}
	for athlete: Dictionary in CareerRoster.all(state):
		if str(athlete["id"]) == beaten.roster_id:
			style = athlete.get("style", {})
	var rules: BoutRules = BoutRules.named(event.ruleset)
	var kind: String = ""
	for chase: Dictionary in stats.chases[0]:
		if chase["result"] == "tapout":
			kind = str(chase["kind"])
	return {"technique": str(TECHNIQUES.get(kind, "submission")), "victim": beaten.name, "event": event.name, "overall": beaten.overall,
		"subbed": int(style.get("subbed", DEFAULT_SUBBED)), "stars": event.stars, "at": stats.elapsed, "length": rules.round_seconds * rules.rounds, "comeback": stats.came_back}


static func finishes(state: CareerState, athlete_name: String) -> Array[Dictionary]:
	## The finishes of the season in the running, best first: one of each roster athlete
	## who had one (rival_finish) and the player's best.
	var rows: Array[Dictionary] = []
	var events: Array[CareerCalendar.CareerEvent] = _fought(state)
	for athlete: Dictionary in CareerRoster.circuit(state):
		var finish: Dictionary = rival_finish(state, athlete, events)
		if not finish.is_empty():
			rows.append(_finish_row(IbjjfRanking.rival_row(state, athlete, 0), finish))
	var best: Dictionary = {}
	for bout: Dictionary in state.bout_results:
		if int(bout.get("season", 0)) == state.year and bout.has("finish") and (best.is_empty() or finish_score(bout["finish"]) > finish_score(best)):
			best = bout["finish"]
	if not best.is_empty():
		rows.append(_finish_row({"name": athlete_name, "gym": str(state.gym().get("name", "")), "is_player": true}, best))
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["score"]) > int(b["score"]))
	return rows


static func _finish_row(row: Dictionary, finish: Dictionary) -> Dictionary:
	## The table shows the finish where the academy goes.
	var at: int = int(finish["at"])
	@warning_ignore("integer_division")
	var detail: String = LocalText.message("%s on %s") % [LocalText.message(str(finish["technique"]).capitalize()), finish["victim"]]
	@warning_ignore("integer_division")
	var when: String = "%d:%02d · %s" % [at / 60, at % 60, LocalText.message(str(finish["event"]))]
	if bool(finish["comeback"]):
		when += " · " + LocalText.message("from behind")
	return row.merged({"gym": detail, "when": when, "detail": "%s, %s" % [detail, when.replace(" · ", ", ")], "score": finish_score(finish)}, true)


static func _fought(state: CareerState) -> Array[CareerCalendar.CareerEvent]:
	## The season's IBJJF and ADCC events already behind (all of them at the close).
	var events: Array[CareerCalendar.CareerEvent] = []
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, month):
			var past: bool = month < state.month or (month == state.month and (event.week < state.week or state.month == 12))
			if past and event.org in CareerCatalog.FLO_ORGS and not event.absolute:
				events.append(event)
	return events


static func rival_finish(state: CareerState, athlete: Dictionary, events: Array[CareerCalendar.CareerEvent]) -> Dictionary:
	## The finish of the year of a roster athlete, {} for one who had none worth telling:
	## drawn from his own style (how often he finishes, his signature hold), against
	## somebody of his division, at an event already fought. The same year draws the same.
	var rng := RandomNumberGenerator.new()
	rng.seed = hash("%s/finish/%d" % [athlete["id"], state.year])
	var style: Dictionary = athlete.get("style", {})
	var division: Array[Dictionary] = CareerRoster.in_division(str(athlete["division"]), state)
	if events.is_empty() or division.size() < 2 or rng.randf() * 100.0 >= float(style.get("finish", 30)):
		return {}
	var victim: Dictionary = division[rng.randi() % division.size()]
	if victim["id"] == athlete["id"]:
		return {}
	var event: CareerCalendar.CareerEvent = events[rng.randi() % events.size()]
	var rules: BoutRules = BoutRules.named(event.ruleset)
	var length: float = rules.round_seconds * rules.rounds
	var holds: Array = style.get("signature", [])
	return {"technique": str(holds[rng.randi() % holds.size()]) if not holds.is_empty() else "submission", "victim": victim["name"], "event": event.name,
		"overall": int(victim["overall"]), "subbed": int(victim.get("style", {}).get("subbed", DEFAULT_SUBBED)), "stars": event.stars,
		"at": rng.randf_range(20.0, length - 1.0), "length": length, "comeback": rng.randf() < COMEBACK_SHARE}


# --- The close of the season ---------------------------------------------------


static func player_place(rows: Array[Dictionary]) -> int:
	## 0 when the athlete is not among the candidates.
	for row: Dictionary in rows:
		if bool(row["is_player"]):
			return int(row["position"])
	return 0


static func close_season(state: CareerState, athlete_name: String, overall: int, report: CareerWeek.MonthReport) -> Dictionary:
	## The month-12 close: the three votes are taken, kept in the save
	## (CareerState.awards), told by FloGrappling News and paid. Returns the Grappler of
	## the Year kept.
	var kept: Dictionary = {}
	for award: String in [SUBMISSION, BREAKTHROUGH, GRAPPLER]:  # the main one last: it tops the thread
		var rows: Array[Dictionary] = nominees(state, award, athlete_name, overall)
		if rows.is_empty():
			continue
		var place: int = player_place(rows)
		var podium: Array[Dictionary] = []
		for row: Dictionary in rows.slice(0, 3):
			podium.append({"name": row["name"], "gym": row["gym"], "detail": row.get("detail", ""), "votes": row["votes"], "firsts": row["firsts"], "is_player": row["is_player"]})
		kept = {"award": award, "year": state.year, "podium": podium, "place": place, "votes": int(rows[place - 1]["votes"]) if place > 0 else 0}
		state.awards.push_front(kept)
		var main: bool = award == GRAPPLER
		var followers: int = 0
		if place == 1:
			report.income[str(LINES[award])] = PRIZE if main else SIDE_PRIZE
			followers = WINNER_FOLLOWERS if main else SIDE_FOLLOWERS
		elif main and place in [2, 3]:
			followers = FINALIST_FOLLOWERS
		state.post(CareerCatalog.FLO_NEWS, headline(kept), followers)
		state.followers += followers
	return kept


static func last(state: CareerState, award: String = GRAPPLER) -> Dictionary:
	## The newest award of that kind kept, {} for none.
	for kept: Dictionary in state.awards:
		if str(kept.get("award", GRAPPLER)) == award:
			return kept
	return {}


static func headline(award: Dictionary) -> String:
	## Example: "Grappler of the Year 2026: Ana Lima (212 votes, 38 first places). ..."
	var podium: Array = award["podium"]
	var winner: String = str(podium[0]["name"])
	if not str(podium[0].get("detail", "")).is_empty():
		winner += ", " + str(podium[0]["detail"])
	var text: String = LocalText.message("%s %d: %s (%d votes, %d first places).") % [
		LocalText.message(str(TITLES[str(award.get("award", GRAPPLER))])), int(award["year"]), winner, int(podium[0]["votes"]), int(podium[0]["firsts"])
	]
	for index: int in range(1, podium.size()):
		text += " " + LocalText.message("#%d %s, %d votes.") % [index + 1, podium[index]["name"], int(podium[index]["votes"])]
	return text
