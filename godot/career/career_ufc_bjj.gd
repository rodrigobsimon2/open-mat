class_name CareerUfcBjj
extends RefCounted
## UFC BJJ's own men's divisions and who holds each belt (operator 19/12/2026: "UFC BJJ só
## tem 4 categorias masculinas implemente nas regras, vamos ter que selecionar alguns do
## roster [...] para deterem os cinturões"; the table he sent lists the five below). The
## limits are the UFC's usual ones, not read from a UFC BJJ rulebook. A fight night pairs
## the athlete with someone of his UFC BJJ division, taken from the roster by body weight or by
## CUTS_TO; the belt starts with its real champion and only changes hands in a title bout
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
## Who holds each belt when a career starts (operator's table, 30/12/2026: "Ajuste os campeões
## do UFC BJJ"). LIGHTWEIGHT was not on it: Renato Canuto, from Wikipedia's UFC BJJ page that day.
const CHAMPIONS: Dictionary = {
	"BANTAMWEIGHT": "rooster_20",  # Jalen Fonacier
	"LIGHTWEIGHT": "light_11",  # Renato Canuto
	"WELTERWEIGHT": "middle_07",  # Andrew Tackett
	"MIDDLEWEIGHT": "mediumheavy_21",  # William Tackett
	"LIGHT HEAVYWEIGHT": "heavy_20",  # Mason Fowler
}
## The division of who has fought for one of those belts and weighs another on the IBJJF's
## scale: they cut to it. From the title bouts on the same page.
const CUTS_TO: Dictionary = {
	"lightfeather_09": "BANTAMWEIGHT",  # Kleber Barbosa
	"lightfeather_20": "BANTAMWEIGHT",  # Mikey Musumeci
	"light_07": "LIGHTWEIGHT",  # Lucas Valente
	"light_09": "LIGHTWEIGHT",  # Carlos Henrique
	"light_11": "LIGHTWEIGHT",
	"light_12": "LIGHTWEIGHT",  # Danilo Moreira
	"light_13": "LIGHTWEIGHT",  # Ethan Crelinsten
	"middle_06": "WELTERWEIGHT",  # Elijah Dorsey
	"middle_07": "WELTERWEIGHT",
	"mediumheavy_12": "WELTERWEIGHT",  # Jonnatas Gracie
	"heavy_13": "WELTERWEIGHT",  # Chris Wojcik
	"mediumheavy_06": "MIDDLEWEIGHT",  # Ronaldo Junior
	"mediumheavy_21": "MIDDLEWEIGHT",
	"mediumheavy_22": "MIDDLEWEIGHT",  # Jay Rodriguez
}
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


static func division_of(row: Dictionary) -> String:
	## Where a roster athlete fights: the one he cuts to, else the one of his weight.
	## Example: division_of(CareerRoster.all()[0]) -> "BANTAMWEIGHT"
	return str(CUTS_TO.get(str(row["id"]), division_for(float(row["weight_kg"]))))


static func limit_kg(division: String) -> float:
	## The most an athlete weighs in at. Example: limit_kg("WELTERWEIGHT") -> 77.1
	return float(DIVISIONS[names().find(division)][0]) * CafProfile.LBS_TO_KG


static func exclusive(state: CareerState = null) -> Dictionary:
	## {roster id: true} of who fights only in the UFC BJJ: per division the belt holder
	## and the best by overall, EXCLUSIVE_PER_DIVISION in all. Everyone else of the roster
	## fights the IBJJF and the ADCC and can still be called to a fight night. Who they
	## are follows the ratings from year to year.
	## Example: exclusive().size() -> 15
	var out: Dictionary = {}
	for division: String in names():
		var held: String = belt(state, division) if state != null else str(CHAMPIONS[division])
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
	## The roster athletes of the division, best first.
	## Example: pool(state, "WELTERWEIGHT").size()
	var rows: Array[Dictionary] = CareerRoster.all(state).filter(func(row: Dictionary) -> bool: return division_of(row) == division)
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool:
		return int(a["overall"]) > int(b["overall"]) if int(a["overall"]) != int(b["overall"]) else str(a["id"]) < str(b["id"]))
	return rows


static func belt(state: CareerState, division: String) -> String:
	## Who holds the belt: a roster id or PLAYER. A new career starts with CHAMPIONS; the
	## belt of who retired goes to the best of the division.
	var held: String = str(state.ufc_belts.get(division, CHAMPIONS[division]))
	var rows: Array[Dictionary] = pool(state, division)
	if held == PLAYER or rows.any(func(row: Dictionary) -> bool: return str(row["id"]) == held):
		return held
	held = str(rows[0]["id"]) if not rows.is_empty() else ""
	state.ufc_belts[division] = held
	return held


static func only_own(belts: Dictionary) -> Dictionary:
	## The belts of an older save without the ones it had given to other athletes.
	var out: Dictionary = {}
	for division: String in belts:
		if belts[division] == PLAYER:
			out[division] = PLAYER
	return out


static func title_bout(state: CareerState, kg: float) -> bool:
	## The next fight night is for the belt: the champion's defence, or the run is done.
	return belt(state, division_for(kg)) == PLAYER or state.ufc_run >= RUN_FOR_TITLE


static func opponent(state: CareerState, kg: float, overall: int) -> Dictionary:
	## Who the athlete meets on the next fight night: the champion in a title bout (the
	## best contender when the belt is his), else the contender nearest the overall his
	## run asks for. Nobody injured, and nobody he met in his last two
	## fight nights, when someone else can.
	var division: String = division_for(kg)
	var held: String = belt(state, division)
	var title: bool = title_bout(state, kg)
	var recent: PackedStringArray = _recent(state)
	var aim: int = 100 if title else overall + CLIMB_PER_WIN * state.ufc_run
	var pick: Dictionary = {}
	var rows: Array[Dictionary] = pool(state, division)
	for row: Dictionary in rows:
		if title and held != PLAYER and str(row["id"]) == held:
			return _on_weight(row)
	var able: Array[Dictionary] = CareerLayoffs.able(state, rows)
	for fresh: bool in [true, false]:
		for row: Dictionary in able:
			if str(row["id"]) == held or (fresh and str(row["name"]) in recent):
				continue
			if pick.is_empty() or absi(int(row["overall"]) - aim) < absi(int(pick["overall"]) - aim):
				pick = row
		if not pick.is_empty():
			break
	return _on_weight(pick)


static func _on_weight(row: Dictionary) -> Dictionary:
	## Who cuts to the division steps on the scale at its limit, not at his IBJJF weight.
	var out: Dictionary = row.duplicate()
	if CUTS_TO.has(str(row.get("id", ""))):
		out["weight_kg"] = minf(float(row["weight_kg"]), limit_kg(division_of(row)))
	return out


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
