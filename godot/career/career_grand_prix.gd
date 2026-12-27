class_name CareerGrandPrix
extends RefCounted
## The IBJJF Absolute No-Gi Grand Prix (operator 25/12/2026: "uma nova competição da ibjjf
## o grand prix absolute, chave de 8, somente por convite, quartas, semis e finais, com
## superlutas"). The real one (ibjjf.com, 26/02/2026, Costa Mesa): eight invited men in an
## open-weight bracket, the winner takes the title and US$ 50,000, with a card of
## superfights around it. Here it closes the season, in December's third week, after the
## Worlds (operator, same day: "o grand prix pode ficar após o mundial"), with the seven best of the
## circuit; whoever is not in the eight may be called to a superfight, one bout against a
## roster athlete of his division. Who is invited and what it pays are Open Mat's own
## calibration; the bout time was not read and stays the Grand Slam's.
## Example: CareerGrandPrix.invited(state, CareerCalendar.event_by_id("ibjjfgp_2027_12"))

const MONTH: int = 12
const WEEK: int = 3
## Mat Coins of the champion (winner takes all), and of a superfight.
const PRIZE: int = 20000
const SUPERFIGHT_SHOW: int = 1500
const SUPERFIGHT_WIN: int = 1500
const SUPERFIGHT_FOLLOWERS: int = 3000


static func in_the_eight(state: CareerState, year: int) -> bool:
	## A gold of the season at a Grand Slam or the Worlds, in the division or the Absolute.
	return _no_gi_podiums(state, year).any(func(podium: Dictionary) -> bool:
		var stars: int = int(podium.get("stars", 0))
		var big: bool = stars >= 4 or (stars >= 2 and bool(podium.get("absolute", false)))
		return int(podium.get("placement", 0)) == 1 and big)


static func _no_gi_podiums(state: CareerState, year: int) -> Array[Dictionary]:
	## The Grand Prix is no-gi: the gi half of the season (27/12/2026) opens no door to it.
	return state.ibjjf_results.filter(func(podium: Dictionary) -> bool:
		return int(podium.get("season", 0)) == year and not bool(podium.get("gi", false)))


static func on_the_card(state: CareerState, year: int) -> bool:
	## A superfight: a Grand Slam podium of the season, or a following worth the card.
	if in_the_eight(state, year):
		return false
	return state.followers >= SUPERFIGHT_FOLLOWERS or _no_gi_podiums(state, year).any(func(podium: Dictionary) -> bool:
		return int(podium.get("stars", 0)) >= 4)


static func invited(state: CareerState, event: CareerCalendar.CareerEvent) -> bool:
	return on_the_card(state, event.year) if event.superfight else in_the_eight(state, event.year)


static func asks(event: CareerCalendar.CareerEvent) -> String:
	if event.superfight:
		return LocalText.message("INVITE ONLY · NO-GI GRAND SLAM PODIUM THIS SEASON OR %d FOLLOWERS") % SUPERFIGHT_FOLLOWERS
	return LocalText.message("INVITE ONLY · NO-GI GRAND SLAM OR WORLDS GOLD THIS SEASON")


static func weekly_check(state: CareerState) -> void:
	## The invitation is news in December's first week, with the Worlds behind: the
	## calendar opens the entry.
	if state.month != MONTH or state.week != 1:
		return
	var text: String = ""
	if in_the_eight(state, state.year):
		text = LocalText.message("%s is one of the eight invited to the IBJJF Absolute No-Gi Grand Prix. Confirm the entry in the calendar.")
	elif on_the_card(state, state.year):
		text = LocalText.message("%s is offered a superfight on the IBJJF Absolute No-Gi Grand Prix card. Confirm the entry in the calendar.")
	if not text.is_empty():
		state.post(CareerCatalog.news_outlet("IBJJF"), text % state.athlete_label(), 0)


static func opponent(career: CareerState, player_kg: float, player_overall: int) -> Dictionary:
	## The superfight's other corner: the athlete of his division nearest in overall.
	var pool: Array[Dictionary] = CareerRoster.in_division(CareerRoster.division_for(player_kg), career)
	pool.sort_custom(func(a: Dictionary, b: Dictionary) -> bool:
		var far_a: int = absi(int(a["overall"]) - player_overall)
		var far_b: int = absi(int(b["overall"]) - player_overall)
		return far_a < far_b if far_a != far_b else str(a["id"]) < str(b["id"]))
	return pool[0] if not pool.is_empty() else {}
