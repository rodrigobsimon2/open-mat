class_name CareerSession
extends RefCounted
## The running career between scenes (title -> hub -> arena -> hub): the
## save (CareerState), the created fighter (CafProfile), the event being
## fought with its bracket, and the last bout's summary for the post-fight
## screen. `current` survives scene changes (static).
## Registration (spec "UX e fluxo" §3.2): entry fee + travel (local: none;
## BUDGET $180 economy travel + shared room, -15% starting ceiling; PRO $650 flight +
## hotel, full ceiling). Invite-only cards need a contract with that
## organization (travel paid). Debt blocks entries.
## Example: CareerSession.start_new(profile).register(event, "budget")

const BUDGET_TRAVEL: int = 180
const PRO_TRAVEL: int = 650

static var current: CareerSession = null

var state: CareerState
var profile: CafProfile
var cup: CareerTournament = null
var event_id: String = ""
var last_summary: CareerResults.Summary = null
## He walked out of the event's arena: no way back to its warm-up area (CareerWarmupLobby.due).
var left_arena: bool = false
## The medal of the division he fought before today's Absolute (0 = none): on the Absolute's
## podium he wears both (PodiumMedal).
var division_placement: int = 0
var last_report: CareerWeek.MonthReport = null
var save_path: String = CareerState.SAVE_PATH
## Tests point the fighter elsewhere so they never touch the operator's save.
var profile_path: String = CafProfile.SAVE_PATH


static func start_new(fighter: CafProfile, origin_gym: String = CareerCatalog.ORIGIN_GYM) -> CareerSession:
	var session: CareerSession = CareerSession.new()
	session.profile = fighter if fighter != null else CafProfile.new()
	session.state = CareerState.new_career(origin_gym, session.profile.display_name())
	CareerStore.strip_unowned(session.state, session.profile)  # kits come from the STORE
	CareerMedia.weekly_invites(session.state)
	current = session
	return session


static func continue_saved(path: String = CareerState.SAVE_PATH, fighter_path: String = CafProfile.SAVE_PATH) -> CareerSession:
	var saved: CareerState = CareerState.load_saved(path)
	if saved == null:
		return null
	var session: CareerSession = CareerSession.new()
	session.state = saved
	session.save_path = path
	session.profile_path = fighter_path
	session.profile = CafProfile.load_saved(fighter_path)
	if session.profile == null:
		session.profile = CafProfile.new()
	if not CareerWeek.camp_done(saved):
		for slot: int in range(saved.slots.size()):
			var entry: Dictionary = CareerCatalog.action(saved.slots[slot])
			if not CareerWeek.activity_requirement(saved, entry, session.profile).is_empty():
				saved.slots[slot] = ""
	if not session.profile.display_name().is_empty():
		session.state.athlete = session.profile.display_name()
	CareerStore.strip_unowned(saved, session.profile)
	CareerUfcInvite.restore_booking(saved)
	if session.finish_event_week() == null:
		CareerSponsorship.weekly_calls(saved)
	current = session
	return session


func save() -> void:
	state.save(save_path)
	if profile != null:
		profile.save(profile_path)


func athlete_name() -> String:
	var name: String = profile.display_name() if profile != null else ""
	return name if not name.is_empty() else state.athlete_label()


func overall() -> int:
	return profile.overall() if profile != null else 60


func advance_week() -> CareerWeek.MonthReport:
	last_report = CareerWeek.advance_week(state, profile)
	CareerMedia.weekly_invites(state)
	save()
	return last_report


func finish_event_week() -> CareerWeek.MonthReport:
	## Final summary dismissed, or an older save resumed after finishing its event.
	if CareerWeek.camp_done(state):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in_week(state.year, state.month, state.week):
			if event.id in state.fought_events:
				return advance_week()
	return null


func pending_invite() -> Dictionary:
	## The oldest unanswered invite or brand call ({} = none). Operator
	## 05/12/2026: "não me deixe avançar semana se tiver notificações de
	## convite/compromissos".
	CareerMedia.prune_invites(state)
	return {} if state.invites.is_empty() else state.invites[0]


func fight_ready() -> bool:
	## An event this week and its camp already done: □ opens FIGHT DAY.
	return fight_event() != null and CareerWeek.camp_done(state)


func advance_action() -> String:
	## What □ does now: "FIGHT DAY", "RUN CAMP" (event week, camp first) or "ADVANCE WEEK".
	if fight_ready():
		return "FIGHT DAY"
	return "RUN CAMP" if fight_event() != null else "ADVANCE WEEK"


func run_camp() -> CareerWeek.Delta:
	var total: CareerWeek.Delta = CareerWeek.run_camp(state, profile)
	save()
	return total


func fight_event() -> CareerCalendar.CareerEvent:
	## Registered, not yet fought event of the current week (null = none).
	return CareerWeek.week_event(state)


func next_registered() -> CareerCalendar.CareerEvent:
	## Earliest upcoming registration (for the hub's NEXT EVENT card).
	var best: CareerCalendar.CareerEvent = null
	for event_key: String in state.registrations:
		var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(event_key)
		if event == null or event.id in state.fought_events or weeks_until(event) < 0:
			continue
		if best == null or _week_index(event) < _week_index(best):
			best = event
	return best


func weeks_until(event: CareerCalendar.CareerEvent) -> int:
	return _week_index(event) - state.stamp()


static func _week_index(event: CareerCalendar.CareerEvent) -> int:
	return ((event.year - CareerState.START_YEAR) * 12 + event.month - 1) * 4 + event.week - 1


func is_local_event(event: CareerCalendar.CareerEvent) -> bool:
	## A venue within commuting range of the active gym, e.g. Checkmat HQ to Anaheim.
	return event.city in state.gym()["local_venues"]


func register_block_reason(event: CareerCalendar.CareerEvent) -> String:
	if event.id in state.fought_events:
		return "COMPLETED"
	if weeks_until(event) >= 0:
		var card: CareerCalendar.CareerEvent = CareerUfcInvite.booked_card(state)
		if card != null:
			if card.id == event.id:
				return "FIGHT CONFIRMED"
			# A contract books its next card as soon as a bout ends (operator
			# 05/12/2026: "mesmo após acabar o evento do ufc bjj eu ainda estou
			# locked"): the lock that remains is the contract's, below.
			if state.is_free_agent():
				return "LOCKED BY UFC BJJ FIGHT"
	if state.registrations.has(event.id):
		return "REGISTERED"
	if weeks_until(event) < 0:
		return "PAST EVENT"
	if not event.playable():
		return "RULESET IN DEVELOPMENT"
	if event.org in CareerMedia.blocked_orgs(state) or (str(state.active_contract.get("org", "")) == "UFC BJJ" and not event.invite_only):
		return "LOCKED BY CONTRACT"
	if event.invite_only and not _may_fight_card(event):
		return LocalText.message("INVITE ONLY · %s") % CareerUfcInvite.progress_text(state)
	if event.needs_qualification and not state.adcc_qualified:
		return "QUALIFICATION REQUIRED"
	if _week_taken(event):
		return "ANOTHER EVENT THAT WEEK"
	if weeks_until(event) == 0:
		if CareerWeek.camp_done(state):
			return "CAMP ALREADY RUN"
		if CareerWeek.planned_energy(state) < CareerWeek.EVENT_ENERGY:
			return "ADJUST CAMP · NEED %d ENERGY FOR EVENT" % CareerWeek.EVENT_ENERGY
	if state.cash < event.fee + (0 if is_local_event(event) or event.invite_only else BUDGET_TRAVEL):
		return "NOT ENOUGH CASH"
	return ""


func _may_fight_card(event: CareerCalendar.CareerEvent) -> bool:
	## Invite-only cards: under contract with the organization, or invited to this one.
	var signed: bool = str(state.active_contract.get("org", "")) == event.org
	return signed or CareerUfcInvite.invited(state, event.id)


func _week_taken(event: CareerCalendar.CareerEvent) -> bool:
	## One event per week: the athlete picks which one to fight.
	for event_key: String in state.registrations:
		var other: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(event_key)
		if other != null and other.id != event.id and _week_index(other) == _week_index(event):
			return true
	return false


static func travel_cost(travel: String) -> int:
	return {"budget": BUDGET_TRAVEL, "pro": PRO_TRAVEL}.get(travel, 0)


func register(event: CareerCalendar.CareerEvent, travel: String, with_absolute: bool = false) -> bool:
	## travel: "local", "budget" or "pro" (invite cards always travel paid: "pro").
	## with_absolute: ADCC Open and Worlds enter the Absolute with the registration.
	if not register_block_reason(event).is_empty():
		return false
	if with_absolute and event.absolute_kind() != "signup":
		return false
	if event.invite_only:
		travel = "pro"
	elif is_local_event(event):
		travel = "local"
	elif travel not in ["budget", "pro"]:
		return false
	var cost: int = event.fee + (0 if event.invite_only else travel_cost(travel)) + (absolute_fee(event) if with_absolute else 0)
	if state.cash < cost:
		return false
	state.cash -= cost
	state.registrations[event.id] = travel
	if with_absolute:
		state.absolute_entries.append(event.id)
	CareerSponsorAgenda.reschedule(state)
	save()
	return true


func unregister(event: CareerCalendar.CareerEvent) -> bool:
	## CALENDAR ✕ on a registered event (career UI v2: REGISTER / UNREGISTER):
	## the entry fee and the travel paid come back while the event is ahead.
	if event.invite_only or not state.registrations.has(event.id) or event.id in state.fought_events:
		return false
	if weeks_until(event) <= 0:
		return false
	var travel: String = str(state.registrations[event.id])
	state.cash += event.fee + (0 if event.invite_only else travel_cost(travel))
	if event.id in state.absolute_entries:
		state.cash += absolute_fee(event)
		state.absolute_entries.remove_at(state.absolute_entries.find(event.id))
	state.registrations.erase(event.id)
	CareerSponsorAgenda.reschedule(state)
	save()
	return true


func begin_fight_day() -> CareerTournament:
	left_arena = false
	division_placement = 0
	var event: CareerCalendar.CareerEvent = fight_event()
	if event == null:
		return null
	if cup == null or cup.event_id != event.id:
		cup = CareerTournament.create(
			event, overall(), str(state.gym()["name"]), athlete_name(),
			profile.weight_lbs * CafProfile.LBS_TO_KG, IbjjfRanking.athlete_points(state.ibjjf_results, state.year)
		)
		cup.travel = str(state.registrations.get(event.id, "local"))
		cup.stamina_ceiling = CareerWeek.stamina_ceiling(state, cup.travel)
	event_id = event.id
	return cup


## Entry to the Absolute of an ADCC Open, paid with the registration; the Worlds' is free
## (operator 13/12/2026).
const ABSOLUTE_SIGNUP_FEE: int = 80


static func absolute_fee(event: CareerCalendar.CareerEvent) -> int:
	return 0 if event.ruleset == BoutRules.ADCC_WORLDS else ABSOLUTE_SIGNUP_FEE


func division_event_id() -> String:
	## The event of the day without the Absolute prefix.
	return event_id.trim_prefix(CareerCalendar.ABSOLUTE_PREFIX)


func in_absolute() -> bool:
	return event_id.begins_with(CareerCalendar.ABSOLUTE_PREFIX)


## Medals of a division's podium: the IBJJF gives two bronzes.
const PODIUM_MEDALS: PackedInt32Array = [1, 2, 3, 3]


func division_medal_of(entrant: int) -> int:
	## The medal an athlete of the Absolute won in his own division earlier in the day (0 =
	## none). At the IBJJF only a podium enters the Absolute, so everyone there has one
	## (operator 15/12/2026: "todos que participam do absoluto já tem uma medalha"); a rival's
	## is drawn from the event, the same each time it is asked.
	if not in_absolute():
		return 0
	if entrant == 0:
		return division_placement
	var base: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(division_event_id())
	if base == null or base.absolute_kind() != "arena":
		return 0
	return PODIUM_MEDALS[absi(hash("%s/medal/%d" % [event_id, entrant])) % PODIUM_MEDALS.size()]


func absolute_pending() -> bool:
	## The division is over and the Absolute the athlete entered is still to fight.
	var base: String = division_event_id()
	return cup != null and not in_absolute() and cup.finished() and base in state.absolute_entries


func absolute_signup_open() -> bool:
	## IBJJF (operator 13/12/2026): only a podium of the division may enter the Absolute,
	## free, with the staff at the warm-up area.
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(division_event_id())
	if event == null or cup == null or in_absolute() or not cup.finished():
		return false
	return event.absolute_kind() == "arena" and cup.placement() > 0 and not event.id in state.absolute_entries


func sign_absolute_at_arena() -> bool:
	if not absolute_signup_open():
		return false
	state.absolute_entries.append(division_event_id())
	save()
	return true


func begin_absolute() -> CareerTournament:
	## From the warm-up area into the Absolute bracket of the same day.
	if not absolute_pending():
		return null
	var event: CareerCalendar.CareerEvent = CareerCalendar.absolute_of(CareerCalendar.event_by_id(division_event_id()))
	var worn: float = cup.stamina_ceiling  # the day's wear goes with him
	division_placement = cup.placement()
	var travel: String = cup.travel  # the registration is already closed with the division
	event_id = event.id
	last_summary = null
	cup = CareerTournament.create(
		event, overall(), str(state.gym()["name"]), athlete_name(),
		profile.weight_lbs * CafProfile.LBS_TO_KG, IbjjfRanking.athlete_points(state.ibjjf_results, state.year)
	)
	cup.travel = travel
	cup.stamina_ceiling = worn
	return cup


func forfeit_rest() -> CareerResults.Summary:
	## Leaving the event with bouts ahead: counts as a loss by forfeit.
	return record_bout(false, "forfeit", 0)


func setup_arena(arena: GrapplingArena) -> void:
	## Ruleset, opponent card, AI level and starting ceiling of the next bout.
	left_arena = false
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(event_id)
	var rival: CareerTournament.Entrant = cup.next_opponent()
	var final: bool = event.bracket_size > 2 and cup.current_round().size() == 2
	var adcc_final: bool = final and BoutRules.named(event.ruleset).is_adcc()
	arena.ruleset = event.ruleset + (BoutRules.ADCC_FINAL_SUFFIX if adcc_final else "")
	if final and event.ruleset == BoutRules.UFC_OPENS:
		arena.ruleset = BoutRules.UFC_OPENS_FINAL  # gold: submission only, then overtime
	arena.event_title = event.name + (" · FINAL" if adcc_final else "")
	if event.ruleset == BoutRules.ADCC_WORLDS:
		if cup.bronze_rival >= 0:
			arena.ruleset = BoutRules.WORLDS_BRONZE
		elif not final and cup.rounds.size() % 2 == 0:
			arena.ruleset = BoutRules.WORLDS_MAT3
		arena.event_title = BoutRules.named(arena.ruleset).event_title
	arena.event_art = CareerCalendar.art_path(event)
	arena.red_name = rival.name
	arena.weight_kg_b = rival.weight_kg
	arena.red_country = rival.country
	arena.blue_gym_id = state.active_gym_id
	arena.red_gym_id = str(CareerTournament.GYM_IDS.get(rival.gym, ""))
	arena.event_uniform = event.invite_only
	# The rival fights with his archetype's ratings, game plan and traits.
	arena.attributes_b = rival.attributes()
	arena.opponent_archetype = rival.archetype
	arena.opponent_level = CareerResults.opponent_level(state, rival, overall())
	arena.starting_ceiling = cup.stamina_ceiling
	arena.opponent_ceiling = rival.stamina_ceiling
	arena.caf_profile = profile
	arena.career_profile_path = profile_path


func record_bout(
	won: bool, method: String, skill_points: int, stats: BoutStats = null
) -> CareerResults.Summary:
	## `stats`: the bout's BoutStats (official bout: trait progress).
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(event_id)
	var rival: CareerTournament.Entrant = cup.next_opponent()
	last_summary = CareerResults.apply_bout(
		state, event, cup, won, method, skill_points, rival.name if rival != null else "", profile, stats
	)
	if last_summary.event_over and event.invite_only and not state.is_free_agent():
		_count_contract_fight()
		CareerUfcInvite.restore_booking(state)
	save()
	return last_summary


func _count_contract_fight() -> void:
	state.active_contract["fights_left"] = int(state.active_contract.get("fights_left", 1)) - 1
	if int(state.active_contract["fights_left"]) <= 0:
		state.active_contract = {}


func career_wins() -> int:
	return profile.wins if profile != null else 0
