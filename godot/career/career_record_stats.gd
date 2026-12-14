class_name CareerRecordStats
extends RefCounted
## The numbers of the fight record (operator 14/12/2026: "eu quero tipo estatísticas,
## quero que fique mais analítico"), read from CareerState.bout_results (newest first).
## Bouts saved before 14/12/2026 have no organisation and no actions: they count for the
## record, the methods, the streaks and the medals only.
## Example: CareerRecordStats.of(state.bout_results).win_rate() -> 0.75

const FORM_BOUTS: int = 10
## The actions averaged a bout, in the order shown (BoutStats.tally).
const ACTIONS: PackedStringArray = [RouteTags.TAKEDOWN, RouteTags.PASS, RouteTags.SWEEP, RouteTags.BACK_TAKE, BoutStats.SUBMISSIONS_TRIED]

var bouts: int = 0
var wins: int = 0
## method -> bouts, of the wins and of the losses.
var win_methods: Dictionary = {}
var loss_methods: Dictionary = {}
## Wins in a row now (negative: losses in a row) and the longest winning run.
var streak: int = 0
var best_streak: int = 0
## Gold, silver and bronze.
var medals: PackedInt32Array = [0, 0, 0]
## The last FORM_BOUTS, newest first: true = won.
var form: Array[bool] = []
## organisation -> [wins, bouts], in the order first fought.
var by_org: Dictionary = {}
## How many bouts carry actions, and their totals: action -> [his, the rival's].
var measured: int = 0
var actions: Dictionary = {}
var cash: int = 0
var skill_points: int = 0


static func of(results: Array[Dictionary]) -> CareerRecordStats:
	var stats: CareerRecordStats = CareerRecordStats.new()
	var run: int = 0
	for index: int in range(results.size() - 1, -1, -1):  # oldest first, for the streaks
		var bout: Dictionary = results[index]
		var won: bool = bool(bout.get("won", false))
		stats._count(bout, won)
		run = maxi(run, 0) + 1 if won else mini(run, 0) - 1
		stats.best_streak = maxi(stats.best_streak, run)
	stats.streak = run
	for bout: Dictionary in results.slice(0, FORM_BOUTS):
		stats.form.append(bool(bout.get("won", false)))
	return stats


func _count(bout: Dictionary, won: bool) -> void:
	bouts += 1
	wins += 1 if won else 0
	var methods: Dictionary = win_methods if won else loss_methods
	var method: String = str(bout.get("method", ""))
	methods[method] = int(methods.get(method, 0)) + 1
	var placement: int = int(bout.get("placement", 0))
	if placement >= 1 and placement <= 3:
		medals[placement - 1] += 1
	cash += int(bout.get("cash", 0))
	skill_points += int(bout.get("sp", 0))
	var org: String = str(bout.get("org", ""))
	if not org.is_empty():
		var row: Array = by_org.get(org, [0, 0])
		by_org[org] = [int(row[0]) + (1 if won else 0), int(row[1]) + 1]
	if bout.has("actions"):
		_count_actions(bout)


func _count_actions(bout: Dictionary) -> void:
	measured += 1
	var his: Dictionary = bout["actions"]
	var rivals: Dictionary = bout.get("conceded", {})
	for action: String in ACTIONS:
		var row: Array = actions.get(action, [0, 0])
		actions[action] = [int(row[0]) + int(his.get(action, 0)), int(row[1]) + int(rivals.get(action, 0))]


func losses() -> int:
	return bouts - wins


func win_rate() -> float:
	return float(wins) / bouts if bouts > 0 else 0.0


func finish_rate() -> float:
	## The share of the wins that were submissions.
	return float(int(win_methods.get("submission", 0))) / wins if wins > 0 else 0.0


func average(action: String, rival: bool = false) -> float:
	## That action a measured bout, his or the rival's. Example: average("sweep") -> 1.5
	if measured == 0:
		return 0.0
	var row: Array = actions.get(action, [0, 0])
	return float(int(row[1 if rival else 0])) / measured
