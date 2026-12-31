class_name CareerResults
extends RefCounted
## What a bout and an event give the career (spec v1.5 §4, §6, §7; screens
## "POST-FIGHT SUMMARY"): Open gold prizes, Fight Night purses,
## followers, IBJJF ranking points at the podium, the
## sponsors' quests and the portals' headline. Every bout also pays a FIGHT BONUS in Mat Coins
## (CafProfile.award_bout: 1 per bout + 2 win + 1 submission, times MC_PER_POINT).
## Proto values: purses, bonuses and followers sizes (the spec gives none for Opens).
## Example: var summary := CareerResults.apply_bout(state, event, cup, true, "submission", 1000, "Ryan Cole")

const UFC_OPEN_GOLD: int = 600
## Operator 13/12/2026: "tá muito fácil ganhar dinheiro": guest purses, sponsor bonuses
## and call fees (CareerSponsorship) were halved; teaching still pays the living bill.
const UFC_GUEST_SHOW: int = 1000
const UFC_GUEST_WIN: int = 1000
const WIN_FOLLOWERS: int = 80
const SUB_FOLLOWERS: int = 70
const LOSS_FOLLOWERS: int = -40
const PODIUM_FOLLOWERS: PackedInt32Array = [0, 120, 60, 30]
## Followers that earns an ADCC Worlds invitation with a gold or silver at an ADCC Open or
## Trials (operator 13/12/2026: "bem colocado, já ganhou um trials e tem hype o suficiente").
const WORLDS_INVITE_FOLLOWERS: int = 1000


static func worlds_invite(state: CareerState, event: CareerCalendar.CareerEvent, placement: int) -> bool:
	## A first or second place at an ADCC Open or Trials with enough followers is invited to
	## the Worlds; a Trials gold already qualifies. Example: worlds_invite(state, open, 2)
	if event.org != "ADCC" or event.absolute or placement < 1 or placement > 2:
		return false
	if event.ruleset == BoutRules.ADCC_TRIALS and placement == 1:
		return true
	return event.ruleset in [BoutRules.ADCC_OPEN, BoutRules.ADCC_TRIALS] and state.followers >= WORLDS_INVITE_FOLLOWERS


class Summary:
	var grade: String = ""
	## The 0..100 behind the letter (PerformanceMeter.final_score).
	var grade_score: float = 0.0
	var gesture := ""
	var gesture_fans := 0
	var gesture_relation := 0
	var roster_id := ""

	func gesture_line() -> String:
		if gesture.is_empty():
			return ""
		var line := LocalText.message("%s fans") % CareerStyle.signed(gesture_fans)
		if not roster_id.is_empty():
			line += " · " + LocalText.message("%s rapport") % CareerStyle.signed(gesture_relation)
		return line

	var won: bool = false
	var method: String = ""
	var opponent: String = ""
	var earnings: Dictionary = {}  # label -> amount
	var followers: int = 0
	var headline: String = ""
	var outlet: String = CareerCatalog.GENERAL_NEWS
	var placement: int = 0
	var ranking_points: int = 0
	var event_over: bool = false
	## Trait progress of this bout (CafProfile.add_trait_progress rows) and
	## the trait slots it opened (CareerState milestones).
	var trait_lines: Array[Dictionary] = []
	var new_slots: PackedStringArray = PackedStringArray()
	## The bout's action lines for the summary (BoutStats.lines).
	var action_lines: Array[String] = []
	## The interview answered in the arena (ArenaInterview): what was posted.
	var interview_posted: String = ""
	## The athlete's own post in the career menu (CareerSocial): what was posted.
	var social_posted: String = ""

	func net() -> int:
		var total: int = 0
		for amount: int in earnings.values():
			total += amount
		return total


## Paid once with the bout, by the letter of PerformanceMeter.
const GRADE_BONUS: Dictionary = {"D": 100, "C": 250, "B": 450, "A": 700, "A+": 1000}


static func performance(won: bool, method: String, stats: BoutStats) -> String:
	## The letter of the player's bout, "" where none is given: the same reading the bar
	## showed as he fought (PerformanceMeter), with the result on top.
	if stats == null or method == "forfeit" or (method == "dq" and not won):
		return ""
	return PerformanceMeter.letter(PerformanceMeter.final_score(stats, 0, won, method))


static func apply_bout(
	state: CareerState,
	event: CareerCalendar.CareerEvent,
	cup: CareerTournament,
	won: bool,
	method: String,
	fight_bonus: int,
	opponent: String,
	profile: CafProfile = null,
	stats: BoutStats = null,
	gesture: String = ""
) -> Summary:
	var summary: Summary = Summary.new()
	summary.won = won
	summary.method = method
	summary.opponent = opponent
	summary.grade = performance(won, method, stats)
	if not summary.grade.is_empty():
		summary.grade_score = PerformanceMeter.final_score(stats, 0, won, method)
		summary.earnings["PERFORMANCE"] = GRADE_BONUS[summary.grade]
	if fight_bonus > 0:  # what the bout used to pay in skill points (CafProfile.award_bout)
		summary.earnings["FIGHT BONUS"] = fight_bonus
	var same_day: bool = cup.bouts_played > 0 or cup.bronze_rival >= 0
	_purse(state, event, summary)
	summary.followers = _bout_followers(state, summary)
	if won and profile != null:
		var favorite: int = equipped_level(profile, "crowd_favorite")
		summary.followers = roundi(summary.followers * FighterTraits.followers_factor(favorite))
	summary.followers += CareerImage.settle_callout(state, won)
	apply_trait_progress(profile, stats, same_day, summary)
	if won:
		state.season_wins += 1
		if method == "submission":
			state.season_subs += 1
			state.career_subs += 1
	var beaten: CareerTournament.Entrant = cup.next_opponent()
	if won and beaten != null and event.org in CareerCatalog.FLO_ORGS:
		state.flo_points += FloRanking.win_points(beaten.overall)
		state.flo_season += FloRanking.win_points(beaten.overall)
	summary.followers += CareerRelations.after_bout(state, beaten, won, method)
	if beaten != null:
		summary.roster_id = beaten.roster_id
		if method != "forfeit":
			CareerRelations.apply_gesture(state, summary, gesture)
			CareerMedia.add_invite(state, CareerRelations.taunt(state, beaten, won))
	cup.record_player(won, method)
	# Every bout adds persistent fatigue (CareerWeek.BOUT_FATIGUE),
	# less with TOURNAMENT GRINDER.
	var grinder: int = equipped_level(profile, "tournament_grinder") if profile != null else 0
	state.monthly_fatigue = mini(
		100, state.monthly_fatigue + FighterTraits.bout_fatigue(CareerCondition.bout_fatigue(state), grinder)
	)
	state.last_bout = state.stamp()
	summary.event_over = cup.finished()
	if summary.event_over:
		_close_event(state, event, cup, summary)
	CareerSponsorship.record_bout(state, summary)
	CareerMedia.contract_bout(state, event, summary)
	var logged: Dictionary = {"date": state.date_text(), "event": event.name, "org": event.org, "opponent": opponent,
		"won": won, "method": method, "placement": summary.placement, "cash": summary.net(),
		"earnings": summary.earnings.duplicate(), "followers": summary.followers, "season": state.year}
	if not summary.gesture.is_empty():
		logged.merge({"gesture": summary.gesture, "gesture_fans": summary.gesture_fans,
			"gesture_relation": summary.gesture_relation, "roster_id": summary.roster_id})
	if stats != null:  # what each one got done, for the record's averages (CareerRecordStats)
		if not won and method == "submission":
			logged["tapped"] = _tapped_to(stats)
		logged["grade"] = summary.grade
		logged["grade_score"] = summary.grade_score
		if won and method == "submission" and beaten != null:
			logged["finish"] = FloAward.finish_of(state, event, beaten, stats)
		logged["actions"] = stats.tally(0)
		logged["conceded"] = stats.tally(1)
	state.bout_results.push_front(logged)
	state.cash += summary.net()
	state.followers = maxi(0, state.followers + summary.followers)
	summary.headline = headline(summary, event, state.athlete_label())
	summary.outlet = CareerCatalog.news_outlet(event.org)
	state.post(summary.outlet, summary.headline, summary.followers)
	return summary


static func _tapped_to(stats: BoutStats) -> String:
	## The kind of submission the rival finished with (RouteTags.SUB_*), "" if unknown.
	for chase: Dictionary in stats.chases[1]:
		if chase["result"] == "tapout":
			return str(chase["kind"])
	return ""


static func event_bouts(state: CareerState) -> Array[Dictionary]:
	## The bouts of the event just fought, first to last: the newest rows of the record
	## with one date (the division and its Absolute are the same day).
	var rows: Array[Dictionary] = []
	for row: Dictionary in state.bout_results:
		if row.get("date") != state.bout_results[0].get("date"):
			break
		rows.push_front(row)
	return rows


static func event_earnings(rows: Array[Dictionary]) -> Dictionary:
	## What those bouts paid, line by line. Example: {"FIGHT BONUS": 1500, "PERFORMANCE": 950}
	var lines: Dictionary = {}
	for row: Dictionary in rows:
		var paid: Dictionary = row.get("earnings", {})
		for key: String in paid:
			lines[key] = int(lines.get(key, 0)) + int(paid[key])
	return lines


static func equipped_level(profile: CafProfile, id: String) -> int:
	return profile.trait_level(id) if profile != null and id in profile.equipped else 0


static func apply_trait_progress(
	profile: CafProfile, stats: BoutStats, same_day: bool, summary: Summary
) -> void:
	## Official bout: the player's BoutStats counters (fighter 0) raise every
	## owned trait (CafProfile.add_trait_progress), equipped or not.
	if profile == null or stats == null:
		return
	var counters: Dictionary = stats.counters[0].duplicate()
	if same_day:
		counters["same_day_bouts"] = 1
	summary.trait_lines = profile.add_trait_progress(counters)
	summary.action_lines = stats.lines(0)


static func _purse(state: CareerState, event: CareerCalendar.CareerEvent, summary: Summary) -> void:
	if event.invite_only and not state.is_free_agent():
		summary.earnings["SHOW PURSE"] = int(state.active_contract.get("show", 0))
		if summary.won:
			summary.earnings["WIN PURSE"] = int(state.active_contract.get("win", 0))
		if summary.won and summary.method == "submission":
			summary.earnings["SUB BONUS"] = int(state.active_contract.get("sub_bonus", 0))
		return
	if event.superfight:
		summary.earnings["SHOW PURSE"] = CareerGrandPrix.SUPERFIGHT_SHOW
		if summary.won:
			summary.earnings["WIN PURSE"] = CareerGrandPrix.SUPERFIGHT_WIN
	if event.invite_only:
		# Invited without a contract (CareerUfcInvite): a guest purse.
		summary.earnings["SHOW PURSE"] = UFC_GUEST_SHOW
		if summary.won:
			summary.earnings["WIN PURSE"] = UFC_GUEST_WIN


static func _bout_followers(state: CareerState, summary: Summary) -> int:
	var gain: int = WIN_FOLLOWERS + (SUB_FOLLOWERS if summary.method == "submission" else 0)
	if not summary.won:
		gain = LOSS_FOLLOWERS
	return roundi(gain * CareerImage.bout_factor(state, summary.won))


static func _close_event(
	state: CareerState, event: CareerCalendar.CareerEvent, cup: CareerTournament, summary: Summary
) -> void:
	summary.placement = 0 if event.superfight else cup.placement()  # a superfight has no podium
	CareerRoster.record_cup(state, event, cup)
	CareerRelations.settle_feud(state, cup)
	if event.by_invitation and summary.placement == 1:
		summary.earnings["GRAND PRIX PRIZE"] = CareerGrandPrix.PRIZE
	if event.ruleset == BoutRules.UFC_OPENS and summary.placement == 1:
		summary.earnings["GOLD MEDAL PRIZE"] = UFC_OPEN_GOLD
	state.fought_events.append(event.id)
	state.registrations.erase(event.id)
	if event.absolute:  # the entry is spent
		var entry: int = state.absolute_entries.find(event.id.trim_prefix(CareerCalendar.ABSOLUTE_PREFIX))
		if entry >= 0:
			state.absolute_entries.remove_at(entry)
	if event.ruleset == BoutRules.ADCC_WORLDS:
		state.adcc_qualified = false  # a Trials win is good for one Worlds only
	if summary.placement <= 0:
		return
	if worlds_invite(state, event, summary.placement):
		state.adcc_qualified = true
		if summary.placement == 2 or event.ruleset == BoutRules.ADCC_OPEN:
			state.post(CareerCatalog.news_outlet(event.org), LocalText.message("%s is invited to the ADCC Worlds after %s.") % [state.athlete_label(), event.name], 0)
	state.season_podiums += 1
	if state.reach_milestone("first_podium"):
		summary.new_slots.append("first_podium")
	if event.grand_slam_or_adcc() and state.reach_milestone("grand_slam_podium"):
		summary.new_slots.append("grand_slam_podium")
	summary.followers += PODIUM_FOLLOWERS[summary.placement] * maxi(1, event.stars)
	if event.org == "IBJJF" and event.stars > 0:
		state.ibjjf_results.append(
			{
				"season": state.year,
				"placement": summary.placement,
				"stars": event.stars,
				"event": event.name,
				"absolute": event.absolute
			}
		)
		summary.ranking_points = IbjjfRanking.points(summary.placement, event.stars, 0)
	if event.org in CareerCatalog.FLO_ORGS:
		state.flo_points += FloRanking.medal_points(summary.placement, event.stars)
		state.flo_season += FloRanking.medal_points(summary.placement, event.stars)
	if event.org == "IBJJF" and event.stars > 0:
		var rows: Array[Dictionary] = IbjjfRanking.leaderboard(
			state.athlete_label(), str(state.gym().get("name", "")), state.ibjjf_results, state.year, state.month, state.week,
			CareerRoster.division_for(cup.entrants[0].weight_kg) if cup.entrants[0].weight_kg > 0.0 else IbjjfRanking.DEFAULT_DIVISION, state
		)
		var position: int = IbjjfRanking.player_position(rows)
		if position > 0 and position <= 10 and state.reach_milestone("ibjjf_top10"):
			summary.new_slots.append("ibjjf_top10")
	if summary.placement == 1 and event.stars >= 4:
		CareerMedia.offer_cover(state, event.name)


static func headline(
	summary: Summary, event: CareerCalendar.CareerEvent, athlete: String = "The new black belt"
) -> String:
	var how: String = LocalText.message("by submission" if summary.method == "submission" else "on the scorecards")
	if summary.method == "dq":
		how = LocalText.message("by disqualification")
	if summary.event_over and summary.placement == 1:
		return LocalText.message("GOLD! %s wins %s, finishing the final %s.") % [athlete, event.name, how]
	if summary.event_over and summary.placement > 1:
		return (
			LocalText.message("Podium at %s: %s for %s.")
			% [event.name, LocalText.message(["", "silver", "bronze"][mini(summary.placement - 1, 2)]), athlete]
		)
	if summary.won:
		return LocalText.message("%s beats %s %s at %s and advances.") % [athlete, summary.opponent, how, event.name]
	return LocalText.message("%s eliminates %s at %s.") % [summary.opponent, athlete, event.name]


static func opponent_level(
	state: CareerState, opponent: CareerTournament.Entrant, player_overall: int
) -> int:
	## OpponentBrain level 0-4 from the overall gap; the next one after a trash
	## talk gets +1 (CareerImage). Proto mapping.
	var level: int = clampi(2 + (opponent.overall - player_overall) / 5, 0, 4)
	if not state.callout.is_empty():
		level += 1
	return clampi(level, 0, 4)
