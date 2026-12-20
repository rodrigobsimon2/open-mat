class_name CareerUfcBjj
extends RefCounted
## UFC BJJ's own men's divisions and who holds each belt (operator 19/12/2026: "UFC BJJ só
## tem 4 categorias masculinas implemente nas regras, vamos ter que selecionar alguns do
## roster [...] para deterem os cinturões"; the table he sent lists the five below). The
## limits are the UFC's usual ones, not read from a UFC BJJ rulebook. A fight night pairs
## the athlete with someone of his UFC BJJ division, taken from the roster by body weight;
## the belt starts with the best of each division and only changes hands in a title bout
## with the player, or when its holder retires. RUN_FOR_TITLE and TITLE_FOLLOWERS are Open
## Mat's own calibration.
## Example: CareerUfcBjj.division_for(77.0) -> "WELTERWEIGHT"

const DIVISIONS: Array = [
	[135.0, "BANTAMWEIGHT"],
	[155.0, "LIGHTWEIGHT"],
	[170.0, "WELTERWEIGHT"],
	[185.0, "MIDDLEWEIGHT"],
	[205.0, "LIGHT HEAVYWEIGHT"],
]
const PLAYER: String = "player"
const TITLE_RULESET: String = "ufc_bjj_title"
## Fight night wins in a row that earn the title bout.
const RUN_FOR_TITLE: int = 3
const TITLE_FOLLOWERS: int = 500
## A contender aims this far above the athlete's overall per win of the run.
const CLIMB_PER_WIN: int = 2
## Athletes of each division under an exclusive contract: the champion and the best of
## the rest (operator 20/12/2026: "acho que só o campeão tem contrato exclusivo vamos fazer
## 3 por categoria", "só atletas de ponta recebem esses contratos").
const EXCLUSIVE_PER_DIVISION: int = 3


static func names() -> PackedStringArray:
	var out: PackedStringArray = []
	for entry: Array in DIVISIONS:
		out.append(str(entry[1]))
	return out


static func division_for(kg: float) -> String:
	## The lightest division that holds the weight; above the last limit, the last one
	## (nobody is shut out of the organization for his weight).
	for entry: Array in DIVISIONS:
		if kg / CafProfile.LBS_TO_KG <= float(entry[0]):
			return str(entry[1])
	return str(DIVISIONS[-1][1])


static func exclusive(state: CareerState = null) -> Dictionary:
	## {roster id: true} of who fights only in the UFC BJJ: per division the belt holder
	## and the best by overall, EXCLUSIVE_PER_DIVISION in all. Everyone else of the roster
	## fights the IBJJF and the ADCC and can still be called to a fight night. Who they
	## are follows the ratings from year to year.
	## Example: exclusive().size() -> 15
	var out: Dictionary = {}
	for division: String in names():
		var held: String = belt(state, division) if state != null else ""
		var taken: int = 0
		if held != "" and held != PLAYER:
			out[held] = true
			taken = 1
		for row: Dictionary in pool(state, division):
			if taken >= EXCLUSIVE_PER_DIVISION:
				break
			if not out.has(str(row["id"])):
				out[str(row["id"])] = true
				taken += 1
	return out


static func pool(state: CareerState, division: String) -> Array[Dictionary]:
	## The roster athletes whose weight falls in the division, best first.
	## Example: pool(state, "WELTERWEIGHT")[0] is who starts with that belt
	var index: int = names().find(division)
	var low: float = float(DIVISIONS[index - 1][0]) if index > 0 else 0.0
	var high: float = float(DIVISIONS[index][0]) if index < DIVISIONS.size() - 1 else INF  # as division_for()
	var rows: Array[Dictionary] = CareerRoster.all(state).filter(func(row: Dictionary) -> bool:
		var lbs: float = float(row["weight_kg"]) / CafProfile.LBS_TO_KG
		return lbs > low and lbs <= high)
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool:
		return int(a["overall"]) > int(b["overall"]) if int(a["overall"]) != int(b["overall"]) else str(a["id"]) < str(b["id"]))
	return rows


static func belt(state: CareerState, division: String) -> String:
	## Who holds the belt: a roster id or PLAYER. A vacant belt (a new career, a holder
	## who retired or left the division) goes to the best of the division.
	var held: String = str(state.ufc_belts.get(division, ""))
	var rows: Array[Dictionary] = pool(state, division)
	if held == PLAYER or rows.any(func(row: Dictionary) -> bool: return str(row["id"]) == held):
		return held
	held = str(rows[0]["id"]) if not rows.is_empty() else ""
	state.ufc_belts[division] = held
	return held


static func title_bout(state: CareerState, kg: float) -> bool:
	## The next fight night is for the belt: the champion's defence, or the run is done.
	return belt(state, division_for(kg)) == PLAYER or state.ufc_run >= RUN_FOR_TITLE


static func opponent(state: CareerState, kg: float, overall: int) -> Dictionary:
	## Who the athlete meets on the next fight night: the champion in a title bout (the
	## best contender when the belt is his), else the contender nearest the overall his
	## run asks for. Nobody he met in his last two fight nights, when someone else can.
	var division: String = division_for(kg)
	var held: String = belt(state, division)
	var title: bool = title_bout(state, kg)
	var recent: PackedStringArray = _recent(state)
	var aim: int = 100 if title else overall + CLIMB_PER_WIN * state.ufc_run
	var pick: Dictionary = {}
	for fresh: bool in [true, false]:
		for row: Dictionary in pool(state, division):
			if title and held != PLAYER and str(row["id"]) == held:
				return row
			if str(row["id"]) == held or (fresh and str(row["name"]) in recent):
				continue
			if pick.is_empty() or absi(int(row["overall"]) - aim) < absi(int(pick["overall"]) - aim):
				pick = row
		if not pick.is_empty():
			break
	return pick


static func _recent(state: CareerState) -> PackedStringArray:
	var out: PackedStringArray = []
	for result: Dictionary in state.bout_results:
		if str(result.get("event", "")).begins_with("UFC BJJ FIGHT NIGHT") and out.size() < 2:
			out.append(str(result.get("opponent", "")))
	return out


static func settle(state: CareerState, kg: float, won: bool, rival_id: String, title: bool) -> void:
	## After a fight night: the run, and the belt when it was on the line.
	var division: String = division_for(kg)
	var held: String = belt(state, division)
	state.ufc_run = state.ufc_run + 1 if won else 0
	if not title:
		return
	if won and held != PLAYER:
		state.ufc_belts[division] = PLAYER
		state.followers += TITLE_FOLLOWERS
		state.post(CareerCatalog.news_outlet("UFC BJJ"), LocalText.message("%s is the new UFC BJJ %s champion.") % [state.athlete_label(), LocalText.message(division)], TITLE_FOLLOWERS)
	elif not won and held == PLAYER:
		state.ufc_belts.erase(division)
		if rival_id != "":
			state.ufc_belts[division] = rival_id
		state.post(CareerCatalog.news_outlet("UFC BJJ"), LocalText.message("The UFC BJJ %s belt changes hands: %s loses it.") % [LocalText.message(division), state.athlete_label()], 0)


static func table(state: CareerState, division: String, athlete_name: String, own: bool, overall: int) -> Array[Dictionary]:
	## Rows for the RANKING tab: the champion first, then the contenders by overall; the
	## athlete is on his own division's table.
	var held: String = belt(state, division)
	var rows: Array[Dictionary] = []
	for athlete: Dictionary in pool(state, division):
		var row: Dictionary = IbjjfRanking.rival_row(state, athlete, 0)
		row["points"] = ""
		row["champion"] = str(athlete["id"]) == held
		rows.append(row)
	if own:
		rows.append({"name": athlete_name, "gym": str(state.gym().get("name", "")), "points": "", "is_player": true, "overall": overall, "champion": held == PLAYER})
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool:
		return bool(a["champion"]) if bool(a["champion"]) != bool(b["champion"]) else int(a["overall"]) > int(b["overall"]))
	for index: int in range(rows.size()):
		rows[index]["position"] = index + 1
	return rows
