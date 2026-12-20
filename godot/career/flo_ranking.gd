class_name FloRanking
extends RefCounted
## FloGrappling no-gi ranking of the career, by division and pound for pound (operator
## 19/12/2026: "faça dois rankings também o da ibjjf e o da flograppling"). The points
## are Open Mat's own formula, not FloGrappling's: a win at an IBJJF or ADCC event is
## worth more against a better rival, a medal is worth its place times the event's stars,
## and at the turn of the year everyone keeps half. The roster starts from the order the
## scraper found (flo_base) and earns the rest of its year along the calendar.
## Example: FloRanking.win_points(80) -> 35

const WIN_POINTS: int = 10
const MEDAL_POINTS: Dictionary = {1: 40, 2: 20, 3: 10}
const KEPT_SHARE: float = 0.5
## "" in place of a division: every division on one table.
const POUND_FOR_POUND: String = ""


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
	return roundi(float(athlete["flo_base"]) * form * (KEPT_SHARE + (1.0 - KEPT_SHARE) * share)) + int(state.roster_log.get(id, {}).get("flo", 0))


static func leaderboard(state: CareerState, athlete_name: String, own_division: String, division: String = POUND_FOR_POUND) -> Array[Dictionary]:
	## Rows like IbjjfRanking.leaderboard, for a division or pound for pound; the player
	## is on his own division's table and on the pound for pound one.
	var rows: Array[Dictionary] = []
	for athlete: Dictionary in CareerRoster.circuit(state) if division == POUND_FOR_POUND else CareerRoster.in_division(division, state):
		rows.append(IbjjfRanking.rival_row(state, athlete, rival_points(state, athlete)))
	if division == POUND_FOR_POUND or division == own_division:
		rows.append({"name": athlete_name, "gym": str(state.gym().get("name", "")), "points": state.flo_points, "is_player": true})
	return IbjjfRanking.placed(rows)


static func new_year(state: CareerState) -> void:
	## Everyone keeps KEPT_SHARE of the year that ended.
	state.flo_points = roundi(state.flo_points * KEPT_SHARE)
	for id: String in state.roster_log:
		state.roster_log[id]["flo"] = roundi(int(state.roster_log[id].get("flo", 0)) * KEPT_SHARE)
