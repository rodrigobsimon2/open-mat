class_name IbjjfRanking
extends RefCounted
## IBJJF No-Gi ranking, weight division only (operator spec
## "regras_ranking_e_hud_ibjjf_no_gi" §1, 29/11/2026):
##   points = placement (1st 9, 2nd 3, 3rd 1) x event stars (Worlds 7, Grand
##   Slam 4, Open 1) x season weight (current 3, last 2, the one before 1, older 0).
## Points belong to the athlete (a team switch, even as Creonte, keeps them).
## Season prizes paid at month-12 close: 1st $20,000, 2nd $6,000, 3rd $3,000.
## The year does not start at zero: on January 1 the last season drops from
## weight 3 to 2 and the one before from 2 to 1, for everyone; the new season's
## part starts empty.
## The rivals are the roster of the division (CareerRoster, operator 19/12/2026: one
## table per division): each one's season total starts from his place in the real ranking
## (ibjjf_base) and is earned event by event along the IBJJF calendar (operator
## 10/12/2026: until then they had the whole year's points in the first week of January),
## plus the medals he won in the brackets the player was in (CareerState.roster_log).
## Example: IbjjfRanking.points(1, 7, 0) -> 189

const PLACEMENT_POINTS: Dictionary = {1: 9, 2: 3, 3: 1}
const SEASON_WEIGHTS: PackedInt32Array = [3, 2, 1]
const SEASON_PRIZES: PackedInt32Array = [20000, 6000, 3000]
## Most a rival's total swings from one season to the next.
const SEASON_SWING: int = 23
const DEFAULT_DIVISION: String = "MIDDLE"
## The open class as a table of its own (operator 19/12/2026: "tem que ter ABS no ibjjf
## que é o equivalente ao P4P na flograppling"): the medals of the Absolutes, which no
## longer count for the weight division. Every division is on it, and a rival's season
## there is his division's by the share of his weight (Open Mat's calibration).
const ABSOLUTE: String = "ABSOLUTE"


static func points(placement: int, stars: int, seasons_ago: int) -> int:
	if seasons_ago < 0 or seasons_ago >= SEASON_WEIGHTS.size():
		return 0
	return int(PLACEMENT_POINTS.get(placement, 0)) * stars * SEASON_WEIGHTS[seasons_ago]


static func athlete_points(results: Array[Dictionary], current_season: int, absolute: bool = false) -> int:
	## The medals of the weight division, or the ones of the Absolutes.
	var total: int = 0
	for result: Dictionary in results:
		if bool(result.get("absolute", false)) != absolute:
			continue
		total += points(
			int(result["placement"]), int(result["stars"]), current_season - int(result["season"])
		)
	return total


static func season_total(athlete: Dictionary, year: int) -> int:
	## What a rival earns in a whole season, at the current season's weight.
	var base: int = int(athlete["ibjjf_base"])
	var swing: int = maxi(1, mini(SEASON_SWING, base))
	return base + absi(hash("%s/%d" % [athlete["id"], year])) % swing


static func season_share(season: int, month: int, week: int) -> float:
	## Part of the season's ranking stars already fought before this week.
	## Example: season_share(2026, 1, 1) -> 0.0; season_share(2026, 13, 1) -> 1.0
	var fought: int = 0
	var total: int = 0
	for event_month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(season, event_month):
			total += event.stars
			if event_month < month or (event_month == month and event.week < week):
				fought += event.stars
	return float(fought) / float(maxi(1, total))


static func rival_points(athlete: Dictionary, season: int, share: float = 1.0) -> int:
	## Same rolling window as the athlete: `share` of the current season and the
	## two before it at their lower weights.
	var total: int = roundi(season_total(athlete, season) * share)
	for seasons_ago: int in range(1, SEASON_WEIGHTS.size()):
		total += season_total(athlete, season - seasons_ago) * SEASON_WEIGHTS[seasons_ago] / SEASON_WEIGHTS[0]
	return total


static func open_share(weight_kg: float) -> float:
	## How much of a rival's season is won in the open class: the light ones barely
	## place there. Example: open_share(60.0) -> 0.03; open_share(104.0) -> 0.5
	return 0.5 * clampf((weight_kg - 64.0) / 40.0, 0.06, 1.0)


static func rival_row(state: CareerState, athlete: Dictionary, points: int) -> Dictionary:
	## A roster athlete on a ranking table, with his record and rating.
	var record: Vector2i = CareerRoster.record_of(state, athlete)
	return {"name": athlete["name"], "gym": athlete["gym"], "points": points, "is_player": false, "record": "%d-%d" % [record.x, record.y], "overall": int(athlete["overall"]),
		"relation": CareerRelations.tag(state, str(athlete["id"])) if state != null else "",
		"sponsor": RivalSponsors.brand_of(state, str(athlete["id"])),
		"age": int(athlete.get("age", 0)), "potential": int(athlete.get("potential", 0))}


static func placed(rows: Array[Dictionary]) -> Array[Dictionary]:
	## The rows by points, each with its "position".
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["points"]) > int(b["points"]))
	for index: int in range(rows.size()):
		rows[index]["position"] = index + 1
	return rows


static func leaderboard(
	athlete_name: String, gym_name: String, results: Array[Dictionary], season: int, month: int = 13, week: int = 1,
	division: String = DEFAULT_DIVISION, state: CareerState = null, on_table: bool = true
) -> Array[Dictionary]:
	## Sorted rows {"position", "name", "gym", "points", "is_player", "record", "overall"}
	## of a division, or of ABSOLUTE, on a date of the season (by default its end).
	## `on_table` false leaves the athlete out: the table of a division that is not his.
	var rows: Array[Dictionary] = []
	var share: float = season_share(season, month, week)
	var open: bool = division == ABSOLUTE
	for athlete: Dictionary in CareerRoster.circuit(state) if open else CareerRoster.in_division(division, state):
		var medals: Array[Dictionary] = []
		if state != null:
			medals.assign(state.roster_log.get(str(athlete["id"]), {}).get("ibjjf", []))
		var earned: float = rival_points(athlete, season, share) * (open_share(float(athlete["weight_kg"])) if open else 1.0)
		rows.append(rival_row(state, athlete, roundi(earned) + athlete_points(medals, season, open)))
	if on_table:
		rows.append({"name": athlete_name, "gym": gym_name, "points": athlete_points(results, season, open), "is_player": true})
	return placed(rows)


static func season_points(results: Array[Dictionary], season: int, current: int) -> int:
	## What one season is worth today. Example: last year's results at weight 2.
	var of_season: Array[Dictionary] = results.filter(
		func(result: Dictionary) -> bool: return int(result["season"]) == season
	)
	return athlete_points(of_season, current)


static func player_position(rows: Array[Dictionary]) -> int:
	## 0 when the athlete is not on this table (another division's).
	for row: Dictionary in rows:
		if bool(row["is_player"]):
			return int(row["position"])
	return 0


static func season_prize(position: int) -> int:
	return SEASON_PRIZES[position - 1] if position >= 1 and position <= SEASON_PRIZES.size() else 0
