class_name CareerResults
extends RefCounted
## What a bout and an event give the career (spec v1.5 §4, §6, §7; screens
## "POST-FIGHT SUMMARY"): purse (UFC BJJ Opens and contract bouts), sponsor
## win/sub bonuses, hype, IBJJF ranking points at the podium, sponsor goals,
## Creonte progress and the portals' headline. Skill points come from the
## arena (CafProfile.award_bout: 1 per bout + 2 win + 1 submission).
## Proto values: purses, bonuses and hype sizes (the spec gives none for Opens).
## Example: var summary := CareerResults.apply_bout(state, event, cup, true, "submission", 6, "Ryan Cole")

const UFC_OPEN_SHOW: int = 300
const UFC_OPEN_WIN: int = 300
const T2_WIN_BONUS: int = 100
const T3_WIN_BONUS: int = 500
const WIN_HYPE: int = 80
const SUB_HYPE: int = 70
const LOSS_HYPE: int = -40
const PODIUM_HYPE: PackedInt32Array = [0, 120, 60, 30]


class Summary:
	var won: bool = false
	var method: String = ""
	var opponent: String = ""
	var earnings: Dictionary = {}  # label -> amount
	var skill_points: int = 0
	var hype: int = 0
	var headline: String = ""
	var outlet: String = "flo_news"
	var placement: int = 0
	var ranking_points: int = 0
	var event_over: bool = false

	func net() -> int:
		var total: int = 0
		for amount: int in earnings.values():
			total += amount
		return total


static func apply_bout(
	state: CareerState,
	event: CareerCalendar.CareerEvent,
	cup: CareerTournament,
	won: bool,
	method: String,
	skill_points: int,
	opponent: String
) -> Summary:
	var summary: Summary = Summary.new()
	summary.won = won
	summary.method = method
	summary.opponent = opponent
	summary.skill_points = skill_points
	_purse(state, event, summary)
	_bonuses(state, summary)
	summary.hype = _bout_hype(state, summary)
	if won:
		state.season_wins += 1
		if method == "submission":
			state.season_subs += 1
	cup.record_player(won, method)
	summary.event_over = cup.finished()
	if summary.event_over:
		_close_event(state, event, cup, summary)
	state.cash += summary.net()
	state.hype = clampi(state.hype + summary.hype, 0, 10000)
	summary.headline = headline(summary, event, state.athlete_label())
	state.post(summary.outlet, summary.headline, summary.hype)
	return summary


static func _purse(state: CareerState, event: CareerCalendar.CareerEvent, summary: Summary) -> void:
	if event.invite_only and not state.is_free_agent():
		summary.earnings["SHOW PURSE"] = int(state.active_contract.get("show", 0))
		if summary.won:
			summary.earnings["WIN PURSE"] = int(state.active_contract.get("win", 0))
		if summary.won and summary.method == "submission":
			summary.earnings["SUB BONUS"] = int(state.active_contract.get("sub_bonus", 0))
		return
	if event.org == "UFC BJJ":
		summary.earnings["SHOW PURSE"] = UFC_OPEN_SHOW
		if summary.won:
			summary.earnings["WIN PURSE"] = UFC_OPEN_WIN


static func _bonuses(state: CareerState, summary: Summary) -> void:
	if not summary.won:
		return
	var bonus: int = 0
	for slot: String in state.sponsors:
		var tier: int = int(CareerCatalog.sponsor(str(state.sponsors[slot]["id"])).get("tier", 1))
		bonus += T3_WIN_BONUS if tier == 3 else (T2_WIN_BONUS if tier == 2 else 0)
	if bonus > 0:
		summary.earnings["SPONSOR BONUS"] = bonus


static func _bout_hype(state: CareerState, summary: Summary) -> int:
	var gain: int = WIN_HYPE + (SUB_HYPE if summary.method == "submission" else 0)
	if not summary.won:
		gain = LOSS_HYPE * (2 if state.creonte_flag else 1)
	return roundi(gain * float(state.gym().get("bonus", {}).get("hype", 1.0)))


static func _close_event(
	state: CareerState, event: CareerCalendar.CareerEvent, cup: CareerTournament, summary: Summary
) -> void:
	summary.placement = cup.placement()
	state.fought_events.append(event.id)
	state.registrations.erase(event.id)
	if event.grand_slam_or_adcc():
		CareerLoyalty.record_big_event(state, 2 if event.org == "ADCC" else 1)
	if event.ruleset == BoutRules.ADCC_WORLDS:
		state.adcc_qualified = false  # a Trials win is good for one Worlds only
	if summary.placement <= 0:
		return
	if summary.placement == 1 and event.ruleset == BoutRules.ADCC_TRIALS:
		state.adcc_qualified = true
	state.season_podiums += 1
	summary.hype += PODIUM_HYPE[summary.placement] * maxi(1, event.stars)
	if event.org == "IBJJF" and event.stars > 0:
		state.ibjjf_results.append(
			{
				"season": state.year,
				"placement": summary.placement,
				"stars": event.stars,
				"event": event.name
			}
		)
		summary.ranking_points = IbjjfRanking.points(summary.placement, event.stars, 0)
	_advance_sponsor_goals(state)
	if summary.placement == 1 and event.stars >= 4:
		CareerMedia.offer_cover(state, event.name)


static func _advance_sponsor_goals(state: CareerState) -> void:
	for slot: String in state.sponsors:
		var entry: Dictionary = CareerCatalog.sponsor(str(state.sponsors[slot]["id"]))
		var goal: String = str(entry.get("goal", ""))
		var progress: int = (
			{"wins": state.season_wins, "subs": state.season_subs, "podiums": state.season_podiums}
			. get(goal, 0)
		)
		state.sponsors[slot]["progress"] = progress


static func headline(
	summary: Summary, event: CareerCalendar.CareerEvent, athlete: String = "The new black belt"
) -> String:
	var how: String = "by submission" if summary.method == "submission" else "on the scorecards"
	if summary.method == "dq":
		how = "by disqualification"
	if summary.event_over and summary.placement == 1:
		return "GOLD! %s wins %s, finishing the final %s." % [athlete, event.name, how]
	if summary.event_over and summary.placement > 1:
		return (
			"Podium at %s: %s for %s."
			% [event.name, ["", "silver", "bronze"][mini(summary.placement - 1, 2)], athlete]
		)
	if summary.won:
		return "%s beats %s %s at %s and advances." % [athlete, summary.opponent, how, event.name]
	return "%s eliminates %s at %s." % [summary.opponent, athlete, event.name]


static func opponent_level(
	state: CareerState, opponent: CareerTournament.Entrant, player_overall: int
) -> int:
	## OpponentBrain level 0-4 from the overall gap; a former teammate facing a
	## Creonte gets +1 (spec v1.5 §5). Proto mapping.
	var level: int = clampi(2 + (opponent.overall - player_overall) / 5, 0, 4)
	var origin_name: String = str(CareerCatalog.gym(state.origin_gym_id).get("name", ""))
	if state.creonte_flag and opponent.gym in origin_name:
		level += 1
	return clampi(level, 0, 4)
