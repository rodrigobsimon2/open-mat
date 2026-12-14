class_name CareerResults
extends RefCounted
## What a bout and an event give the career (spec v1.5 §4, §6, §7; screens
## "POST-FIGHT SUMMARY"): Open gold prizes, Fight Night purses, sponsor
## win/sub bonuses, hype, IBJJF ranking points at the podium, sponsor goals,
## Creonte progress and the portals' headline. Skill points come from the
## arena (CafProfile.award_bout: 1 per bout + 2 win + 1 submission).
## Proto values: purses, bonuses and hype sizes (the spec gives none for Opens).
## Example: var summary := CareerResults.apply_bout(state, event, cup, true, "submission", 6, "Ryan Cole")

const UFC_OPEN_GOLD: int = 600
## Operator 13/12/2026: "tá muito fácil ganhar dinheiro": guest purses, sponsor bonuses
## and call fees (CareerSponsorship) were halved; teaching still pays the living bill.
const UFC_GUEST_SHOW: int = 1000
const UFC_GUEST_WIN: int = 1000
const WIN_HYPE: int = 80
const SUB_HYPE: int = 70
const LOSS_HYPE: int = -40
const PODIUM_HYPE: PackedInt32Array = [0, 120, 60, 30]
## Hype that earns an ADCC Worlds invitation with a gold or silver at an ADCC Open or
## Trials (operator 13/12/2026: "bem colocado, já ganhou um trials e tem hype o suficiente").
const WORLDS_INVITE_HYPE: int = 1000


static func worlds_invite(state: CareerState, event: CareerCalendar.CareerEvent, placement: int) -> bool:
	## A first or second place at an ADCC Open or Trials with enough hype is invited to
	## the Worlds; a Trials gold already qualifies. Example: worlds_invite(state, open, 2)
	if event.org != "ADCC" or event.absolute or placement < 1 or placement > 2:
		return false
	if event.ruleset == BoutRules.ADCC_TRIALS and placement == 1:
		return true
	return event.ruleset in [BoutRules.ADCC_OPEN, BoutRules.ADCC_TRIALS] and state.hype >= WORLDS_INVITE_HYPE


class Summary:
	var won: bool = false
	var method: String = ""
	var opponent: String = ""
	var earnings: Dictionary = {}  # label -> amount
	var skill_points: int = 0
	var hype: int = 0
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
	opponent: String,
	profile: CafProfile = null,
	stats: BoutStats = null
) -> Summary:
	var summary: Summary = Summary.new()
	summary.won = won
	summary.method = method
	summary.opponent = opponent
	summary.skill_points = skill_points
	var same_day: bool = cup.bouts_played > 0 or cup.bronze_rival >= 0
	_purse(state, event, summary)
	_bonuses(state, summary)
	summary.hype = _bout_hype(state, summary)
	if won and profile != null:
		var favorite: int = equipped_level(profile, "crowd_favorite")
		summary.hype = roundi(summary.hype * FighterTraits.hype_factor(favorite))
	summary.hype += CareerImage.settle_callout(state, won)
	apply_trait_progress(profile, stats, same_day, summary)
	if won:
		state.season_wins += 1
		if method == "submission":
			state.season_subs += 1
			state.career_subs += 1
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
	_advance_sponsor_goals(state, summary)
	var logged: Dictionary = {"date": state.date_text(), "event": event.name, "org": event.org, "opponent": opponent,
		"won": won, "method": method, "placement": summary.placement, "sp": skill_points, "cash": summary.net()}
	if stats != null:  # what each one got done, for the record's averages (CareerRecordStats)
		logged["actions"] = stats.tally(0)
		logged["conceded"] = stats.tally(1)
	state.bout_results.push_front(logged)
	state.cash += summary.net()
	state.hype = clampi(state.hype + summary.hype, 0, 10000)
	summary.headline = headline(summary, event, state.athlete_label())
	summary.outlet = CareerCatalog.news_outlet(event.org)
	state.post(summary.outlet, summary.headline, summary.hype)
	return summary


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
	if event.invite_only:
		# Invited without a contract (CareerUfcInvite): a guest purse.
		summary.earnings["SHOW PURSE"] = UFC_GUEST_SHOW
		if summary.won:
			summary.earnings["WIN PURSE"] = UFC_GUEST_WIN


static func _bonuses(state: CareerState, summary: Summary) -> void:
	if not summary.won:
		return
	var bonus: int = 0
	for slot: String in state.sponsors:
		bonus += sponsor_win_bonus(CareerCatalog.sponsor(state.sponsors[slot]["id"]))
	if bonus > 0:
		summary.earnings["SPONSOR BONUS"] = bonus


static func sponsor_win_bonus(entry: Dictionary) -> int:
	## Cash per victory under a signed deal. Example: Tier 2 pays $150.
	return CareerSponsorship.win_bonus(entry)


static func _podium_bonus(state: CareerState, summary: Summary) -> void:
	var bonus: int = 0
	for slot: String in state.sponsors:
		bonus += CareerSponsorship.podium_bonus(CareerCatalog.sponsor(state.sponsors[slot]["id"]))
	if bonus > 0:
		summary.earnings["SPONSOR PODIUM BONUS"] = bonus


static func _bout_hype(state: CareerState, summary: Summary) -> int:
	var gain: int = WIN_HYPE + (SUB_HYPE if summary.method == "submission" else 0)
	if not summary.won:
		gain = LOSS_HYPE * (2 if state.creonte_flag else 1)
	return roundi(gain * CareerImage.bout_factor(state, summary.won))


static func _close_event(
	state: CareerState, event: CareerCalendar.CareerEvent, cup: CareerTournament, summary: Summary
) -> void:
	summary.placement = cup.placement()
	if event.ruleset == BoutRules.UFC_OPENS and summary.placement == 1:
		summary.earnings["GOLD MEDAL PRIZE"] = UFC_OPEN_GOLD
	state.fought_events.append(event.id)
	state.registrations.erase(event.id)
	if event.absolute:  # the entry is spent
		var entry: int = state.absolute_entries.find(event.id.trim_prefix(CareerCalendar.ABSOLUTE_PREFIX))
		if entry >= 0:
			state.absolute_entries.remove_at(entry)
	if event.grand_slam_or_adcc() and not event.absolute:
		CareerLoyalty.record_big_event(state, 2 if event.org == "ADCC" else 1)
	if event.ruleset == BoutRules.ADCC_WORLDS:
		state.adcc_qualified = false  # a Trials win is good for one Worlds only
	if summary.placement <= 0:
		return
	_podium_bonus(state, summary)
	if worlds_invite(state, event, summary.placement):
		state.adcc_qualified = true
		if summary.placement == 2 or event.ruleset == BoutRules.ADCC_OPEN:
			state.post(CareerCatalog.news_outlet(event.org), LocalText.message("%s is invited to the ADCC Worlds after %s.") % [state.athlete_label(), event.name], 0)
	state.season_podiums += 1
	if state.reach_milestone("first_podium"):
		summary.new_slots.append("first_podium")
	if event.grand_slam_or_adcc() and state.reach_milestone("grand_slam_podium"):
		summary.new_slots.append("grand_slam_podium")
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
		var rows: Array[Dictionary] = IbjjfRanking.leaderboard(
			state.athlete_label(), str(state.gym().get("name", "")), state.ibjjf_results, state.year, state.month, state.week
		)
		var position: int = IbjjfRanking.player_position(rows)
		if position > 0 and position <= 10 and state.reach_milestone("ibjjf_top10"):
			summary.new_slots.append("ibjjf_top10")
	if summary.placement == 1 and event.stars >= 4:
		CareerMedia.offer_cover(state, event.name)


static func _advance_sponsor_goals(state: CareerState, summary: Summary) -> void:
	for slot: String in state.sponsors:
		var signed: Dictionary = state.sponsors[slot]
		var entry: Dictionary = CareerCatalog.sponsor(signed["id"])
		var target: int = int(entry.get("goal_target", 0))
		var progress: int = int(signed.get("progress", 0))
		if progress >= target:
			continue
		var earned: Dictionary = {"wins": summary.won, "subs": summary.won and summary.method == "submission", "podiums": summary.placement > 0}
		if earned.get(entry.get("goal", ""), false):
			signed["progress"] = progress + 1
			if progress + 1 == target:
				summary.earnings["%s GOAL" % str(entry["name"]).to_upper()] = int(signed.get("monthly", entry["monthly"]))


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
	## OpponentBrain level 0-4 from the overall gap; a former teammate facing a
	## Creonte gets +1 (spec v1.5 §5), and so does the next one after a trash
	## talk (CareerImage). Proto mapping.
	var level: int = clampi(2 + (opponent.overall - player_overall) / 5, 0, 4)
	var origin_name: String = str(CareerCatalog.gym(state.origin_gym_id).get("name", ""))
	if state.creonte_flag and opponent.gym in origin_name:
		level += 1
	if not state.callout.is_empty():
		level += 1
	return clampi(level, 0, 4)
