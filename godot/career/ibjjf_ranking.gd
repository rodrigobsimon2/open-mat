class_name IbjjfRanking
extends RefCounted
## IBJJF No-Gi ranking, weight division only (operator spec
## "regras_ranking_e_hud_ibjjf_no_gi" §1, 29/11/2026):
##   points = placement (1st 9, 2nd 3, 3rd 1) x event stars (Worlds 7, Grand
##   Slam 4, Open 1) x season weight (current 3, last 2, the one before 1, older 0).
## Points belong to the athlete (a team switch, even as Creonte, keeps them).
## Season prizes paid at month-12 close: 1st $20,000, 2nd $6,000, 3rd $3,000.
## Rivals are fictional (generic CAF-built fighters, no real athletes): their
## season totals are a seeded prototype table that grows each season.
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
]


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


static func rival_points(rival_index: int, season: int) -> int:
	## Same rolling window as the athlete: base per season, a little higher each year.
	var base: int = int(RIVALS[rival_index]["base"])
	var total: int = 0
	for seasons_ago: int in range(SEASON_WEIGHTS.size()):
		var year: int = season - seasons_ago
		if year < CareerState.START_YEAR - 2:
			continue
		var grown: int = base + ((year * 37 + rival_index * 11) % 23)
		total += grown * SEASON_WEIGHTS[seasons_ago] / 3
	return total


static func leaderboard(athlete_name: String, gym_name: String, results: Array[Dictionary], season: int) -> Array[Dictionary]:
	## Sorted rows {"position", "name", "gym", "points", "is_player"}.
	var rows: Array[Dictionary] = []
	for index: int in range(RIVALS.size()):
		rows.append({"name": RIVALS[index]["name"], "gym": RIVALS[index]["gym"], "points": rival_points(index, season), "is_player": false})
	rows.append({"name": athlete_name, "gym": gym_name, "points": athlete_points(results, season), "is_player": true})
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["points"]) > int(b["points"]))
	for index: int in range(rows.size()):
		rows[index]["position"] = index + 1
	return rows


static func player_position(rows: Array[Dictionary]) -> int:
	for row: Dictionary in rows:
		if bool(row["is_player"]):
			return int(row["position"])
	return rows.size()


static func season_prize(position: int) -> int:
	return SEASON_PRIZES[position - 1] if position >= 1 and position <= SEASON_PRIZES.size() else 0
