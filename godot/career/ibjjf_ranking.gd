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
## Rivals are fictional (generic CAF-built fighters, no real athletes): their
## season totals are a seeded prototype table, earned event by event along the
## IBJJF calendar (operator 10/12/2026: until then they had the whole year's
## points in the first week of January).
## Example: IbjjfRanking.points(1, 7, 0) -> 189

const PLACEMENT_POINTS: Dictionary = {1: 9, 2: 3, 3: 1}
const SEASON_WEIGHTS: PackedInt32Array = [3, 2, 1]
const SEASON_PRIZES: PackedInt32Array = [20000, 6000, 3000]
const RIVALS: Array[Dictionary] = [
	{"name": "Lucas Mendes", "gym": "Atos HQ", "base": 210},
	{"name": "Rafael Costa", "gym": "New Wave / Kingsway", "base": 175},
	{"name": "Dante Oliveira", "gym": "AOJ", "base": 160},
	{"name": "Victor Almeida", "gym": "Fight Sports", "base": 132},
	{"name": "Matheus Rocha", "gym": "Gracie Barra HQ", "base": 114},
	{"name": "Marcos Tavares", "gym": "BTT", "base": 80},
	{"name": "Kevin Brooks", "gym": "10th Planet HQ", "base": 63},
	{"name": "Theo Miller", "gym": "Unity Jiu-Jitsu", "base": 45},
	{"name": "Kenji Sato", "gym": "Six Blades", "base": 27},
	{"name": "Caio Bittar", "gym": "Checkmat HQ", "base": 20},
	{"name": "Owen Harlan", "gym": "B-Team", "base": 16},
	{"name": "Tomas Arruda", "gym": "Cobrinha BJJ", "base": 12},
	{"name": "Emil Sandqvist", "gym": "AOJ", "base": 8},
	{"name": "Jake Rowley", "gym": "10th Planet HQ", "base": 5},
]
## Most a rival's total swings from one season to the next.
const SEASON_SWING: int = 23


static func points(placement: int, stars: int, seasons_ago: int) -> int:
	if seasons_ago < 0 or seasons_ago >= SEASON_WEIGHTS.size():
		return 0
	return int(PLACEMENT_POINTS.get(placement, 0)) * stars * SEASON_WEIGHTS[seasons_ago]


static func athlete_points(results: Array[Dictionary], current_season: int) -> int:
	var total: int = 0
	for result: Dictionary in results:
		total += points(
			int(result["placement"]), int(result["stars"]), current_season - int(result["season"])
		)
	return total


static func season_total(rival_index: int, year: int) -> int:
	## What a rival earns in a whole season, at the current season's weight.
	var base: int = int(RIVALS[rival_index]["base"])
	var swing: int = mini(SEASON_SWING, base)
	return base + (year * 37 + rival_index * 11) % swing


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


static func rival_points(rival_index: int, season: int, share: float = 1.0) -> int:
	## Same rolling window as the athlete: `share` of the current season and the
	## two before it at their lower weights.
	var total: int = roundi(season_total(rival_index, season) * share)
	for seasons_ago: int in range(1, SEASON_WEIGHTS.size()):
		total += season_total(rival_index, season - seasons_ago) * SEASON_WEIGHTS[seasons_ago] / SEASON_WEIGHTS[0]
	return total


static func leaderboard(
	athlete_name: String, gym_name: String, results: Array[Dictionary], season: int, month: int = 13, week: int = 1
) -> Array[Dictionary]:
	## Sorted rows {"position", "name", "gym", "points", "is_player"} on a date of
	## the season (by default its end).
	var rows: Array[Dictionary] = []
	var share: float = season_share(season, month, week)
	for index: int in range(RIVALS.size()):
		rows.append({"name": RIVALS[index]["name"], "gym": RIVALS[index]["gym"], "points": rival_points(index, season, share), "is_player": false})
	rows.append({"name": athlete_name, "gym": gym_name, "points": athlete_points(results, season), "is_player": true})
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["points"]) > int(b["points"]))
	for index: int in range(rows.size()):
		rows[index]["position"] = index + 1
	return rows


static func season_points(results: Array[Dictionary], season: int, current: int) -> int:
	## What one season is worth today. Example: last year's results at weight 2.
	var of_season: Array[Dictionary] = results.filter(
		func(result: Dictionary) -> bool: return int(result["season"]) == season
	)
	return athlete_points(of_season, current)


static func player_position(rows: Array[Dictionary]) -> int:
	for row: Dictionary in rows:
		if bool(row["is_player"]):
			return int(row["position"])
	return rows.size()


static func season_prize(position: int) -> int:
	return SEASON_PRIZES[position - 1] if position >= 1 and position <= SEASON_PRIZES.size() else 0
