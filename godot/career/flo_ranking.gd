class_name FloRanking
extends RefCounted
## FloGrappling's ranking of the career, by division and pound for pound (operator
## 19/12/2026: "faça dois rankings também o da ibjjf e o da flograppling"). The points
## are Open Mat's own formula, not FloGrappling's: a win at an IBJJF or ADCC event is
## worth more against a better rival, a medal is worth its place times the event's stars,
## and at the turn of the year everyone keeps half. The roster starts from the order the
## scraper found (flo_base) and earns the rest of its year along the calendar.
## 25/12/2026 (operator: "revise e ajuste como funcionam os votos e ranking da
## flograppling, o ranking da flograppling e o prêmio levam em conta também o ranking da
## ibjjf, lutas no geral, eventos e performance, overall"): the points of a row are no
## longer the results alone. On top of them come IBJJF_SHARE of the athlete's IBJJF
## ranking points, OVERALL_POINTS for every point of overall above OVERALL_FROM and, for
## the player, GRADE_POINTS for every point his season's bouts average above GRADE_FROM
## (PerformanceMeter). The same parts, of the season alone, are what the panel of the
## Grappler of the Year reads (season_score, FloAward).
## One table and one set of awards for the whole season, gi and no-gi (operator
## 27/12/2026): the IBJJF part is the mean of its two rankings (IbjjfRanking.both).
## Example: FloRanking.win_points(80) -> 35

const WIN_POINTS: int = 10
const MEDAL_POINTS: Dictionary = {1: 40, 2: 20, 3: 10}
const KEPT_SHARE: float = 0.5
## "" in place of a division: every division on one table.
const POUND_FOR_POUND: String = ""
const IBJJF_SHARE: float = 0.5
const OVERALL_POINTS: int = 4
const OVERALL_FROM: int = 60
const GRADE_POINTS: float = 2.0
const GRADE_FROM: float = 50.0
## What a letter is worth where an older save kept only the letter.
const LETTER_SCORES: Dictionary = {"A+": 92.0, "A": 75.0, "B": 55.0, "C": 35.0, "D": 15.0}


static func win_points(rival_overall: int) -> int:
	return WIN_POINTS + maxi(0, rival_overall - 55)


static func medal_points(placement: int, stars: int) -> int:
	return int(MEDAL_POINTS.get(placement, 0)) * maxi(1, stars)


static func rival_points(state: CareerState, athlete: Dictionary) -> int:
	## Half of his base carried from last year, the other half earned along this one,
	## a little better or worse each year, plus what he did in the player's brackets.
	var id: String = str(athlete["id"])
	var form: float = 0.85 + 0.3 * float(absi(hash("%s/flo/%d" % [id, state.year])) % 100) / 100.0
	var share: float = IbjjfRanking.season_share(state.year, state.month, state.week)
	var results: int = roundi(float(athlete["flo_base"]) * form * (KEPT_SHARE + (1.0 - KEPT_SHARE) * share)) + int(state.roster_log.get(id, {}).get("flo", 0))
	var medals: Array[Dictionary] = _medals(state, id)
	var tables: Array[int] = []
	for gi: bool in [false, true]:
		var gone: float = IbjjfRanking.season_share(state.year, state.month, state.week, [gi])
		tables.append(IbjjfRanking.rival_points(athlete, state.year, gone, gi) + IbjjfRanking.athlete_points(medals, state.year, false, gi))
	var ibjjf: int = IbjjfRanking.both(tables[0], tables[1])
	return results + roundi(IBJJF_SHARE * ibjjf) + overall_points(int(athlete["overall"]))


static func _medals(state: CareerState, id: String) -> Array[Dictionary]:
	var medals: Array[Dictionary] = []
	medals.assign(state.roster_log.get(id, {}).get("ibjjf", []))
	return medals


static func overall_points(overall: int) -> int:
	## Example: overall_points(86) -> 104
	return OVERALL_POINTS * maxi(0, overall - OVERALL_FROM)


static func season_grade(state: CareerState) -> float:
	## The average grade (0..100) of the player's official bouts this season, 0 with none.
	var total: float = 0.0
	var bouts: int = 0
	for bout: Dictionary in state.bout_results:
		if int(bout.get("season", 0)) != state.year or not bout.has("grade"):
			continue
		total += float(bout.get("grade_score", LETTER_SCORES.get(str(bout["grade"]), 0.0)))
		bouts += 1
	return total / bouts if bouts > 0 else 0.0


static func grade_points(state: CareerState) -> int:
	return roundi(GRADE_POINTS * maxf(0.0, season_grade(state) - GRADE_FROM))


static func player_points(state: CareerState, overall: int) -> int:
	## The player's row: his results, his IBJJF ranking, his overall and his grades.
	return state.flo_points + roundi(IBJJF_SHARE * _own_ibjjf(state)) + overall_points(overall) + grade_points(state)


static func _own_ibjjf(state: CareerState) -> int:
	var results: Array[Dictionary] = state.ibjjf_results
	return IbjjfRanking.both(IbjjfRanking.athlete_points(results, state.year), IbjjfRanking.athlete_points(results, state.year, false, true))


static func season_share(state: CareerState) -> float:
	## How much of the season's calendar is behind; whole at the month-12 close.
	return IbjjfRanking.season_share(state.year, state.month, state.week) if state.month < 12 else 1.0


static func season_score(state: CareerState, athlete: Dictionary, share: float) -> int:
	## A rival's season alone, for the Grappler of the Year: what he earned this year,
	## his IBJJF season, his overall.
	# ponytail: his bracket points (roster_log) carry half of the years before; split them
	# by season if the vote ever needs it.
	var id: String = str(athlete["id"])
	var form: float = 0.85 + 0.3 * float(absi(hash("%s/flo/%d" % [id, state.year])) % 100) / 100.0
	# The whole base, not the half a ranking year adds: the player fights three or four
	# events a month, and against half a base any decent season of his won the vote.
	var results: int = roundi(float(athlete["flo_base"]) * form * share) + int(state.roster_log.get(id, {}).get("flo", 0))
	var season_medals: Array[Dictionary] = _medals(state, id).filter(func(medal: Dictionary) -> bool: return int(medal["season"]) == state.year)
	var tables: Array[int] = []
	for gi: bool in [false, true]:
		tables.append(roundi(IbjjfRanking.season_total(athlete, state.year, gi) * share) + IbjjfRanking.athlete_points(season_medals, state.year, false, gi))
	var ibjjf: int = IbjjfRanking.both(tables[0], tables[1])
	return results + roundi(IBJJF_SHARE * ibjjf) + overall_points(int(athlete["overall"]))


static func player_season_score(state: CareerState, overall: int) -> int:
	var results: Array[Dictionary] = state.ibjjf_results
	var ibjjf: int = IbjjfRanking.both(IbjjfRanking.season_points(results, state.year, state.year), IbjjfRanking.season_points(results, state.year, state.year, true))
	return state.flo_season + roundi(IBJJF_SHARE * ibjjf) + overall_points(overall) + grade_points(state)


static func leaderboard(state: CareerState, athlete_name: String, own_division: String, division: String = POUND_FOR_POUND, overall: int = OVERALL_FROM) -> Array[Dictionary]:
	## Rows like IbjjfRanking.leaderboard, for a division or pound for pound; the player
	## is on his own division's table and on the pound for pound one.
	var rows: Array[Dictionary] = []
	for athlete: Dictionary in CareerRoster.circuit(state) if division == POUND_FOR_POUND else CareerRoster.in_division(division, state):
		rows.append(IbjjfRanking.rival_row(state, athlete, rival_points(state, athlete)))
	if division == POUND_FOR_POUND or division == own_division:
		rows.append({"name": athlete_name, "gym": str(state.gym().get("name", "")), "points": player_points(state, overall), "is_player": true})
	return IbjjfRanking.placed(rows)


static func new_year(state: CareerState) -> void:
	## Everyone keeps KEPT_SHARE of the year that ended.
	state.flo_points = roundi(state.flo_points * KEPT_SHARE)
	state.flo_season = 0
	for id: String in state.roster_log:
		state.roster_log[id]["flo"] = roundi(int(state.roster_log[id].get("flo", 0)) * KEPT_SHARE)
