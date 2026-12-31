class_name CareerSession
extends RefCounted
## The running career between scenes (title -> hub -> arena -> hub): the
## save (CareerState), the created fighter (CafProfile), the event being
## fought with its bracket, and the last bout's summary for the post-fight
## screen. `current` survives scene changes (static).
## Registration is free since 23/12/2026 and there is no travel (operator 15/12/2026); an
## older save's fee is given back on unregistering. Invite-only cards need a contract with that organization.
## Example: CareerSession.start_new(profile).register(event)

## What a registration without a known price holds (invited cards, saves up to 0.5.0);
## the others hold the fee paid, which is what unregistering gives back.
const ENTERED: String = "entered"
## What a save up to 0.4.0 wrote for a registration, and the trip it had paid for.
const OLD_TRAVEL: Dictionary = {"local": 0, "budget": 180, "pro": 650}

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
	session.open_wallet()
	CareerStore.give_uniform(session.state, session.profile)
	CareerStore.strip_unowned(session.state, session.profile)  # kits come from the STORE
	CareerSponsorship.welcome(session.state)
	CareerMedia.weekly_invites(session.state, session.career_wins())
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
	if not session.profile.display_name().is_empty():
		session.state.athlete = session.profile.display_name()
	session.open_wallet()
	CareerStore.give_uniform(saved, session.profile)
	CareerStore.strip_unowned(saved, session.profile)
	refund_old_travel(saved)
	drop_lost_entries(saved)
	CareerUfcInvite.restore_booking(saved)
	session.finish_event_week()
	current = session
	return session


func open_wallet() -> void:
	## The fighter pays ratings and traits from the career's Mat Coins; skill points of a
	## save from before them come in at CafProfile.MC_PER_POINT each.
	profile.purse = state
	state.cash += profile.legacy_points * CafProfile.MC_PER_POINT
	profile.legacy_points = 0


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
	CareerMedia.weekly_invites(state, career_wins())
	save()
	return last_report


func finish_event_week() -> CareerWeek.MonthReport:
	## Final summary dismissed, or an older save resumed after finishing its event. The
	## bouts of the day can leave an injury (CareerInjury.after_event).
	if not CareerWeek.camp_done(state):
		return null
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in_week(state.year, state.month, state.week):
		if event.id in state.fought_events:
			var bouts: Array[Dictionary] = CareerResults.event_bouts(state)
			var report: CareerWeek.MonthReport = advance_week()
			CareerInjury.after_event(state, bouts)
			save()
			return report
	return null


func pending_invite() -> Dictionary:
	## The oldest message waiting for an answer ({} = none). It no longer holds the
	## week (operator 16/12/2026); skipping weeks stops at one (skip_to_event).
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


static func refund_old_travel(saved: CareerState) -> void:
	## The trips a save had paid for, to events still ahead. Invited cards were paid by
	## the organization.
	for id: String in saved.registrations:
		if not saved.registrations[id] is String or saved.registrations[id] == ENTERED:
			continue
		var paid: int = OLD_TRAVEL.get(str(saved.registrations[id]), 0)
		if not id in saved.fought_events and not id.begins_with(CareerUfcInvite.CARD_PREFIX):
			saved.cash += paid
		saved.registrations[id] = ENTERED


static func drop_lost_entries(saved: CareerState) -> void:
	## Entries to events that left the calendar: the gi half of the season was in 1.0.13 and
	## 1.0.14 only. Whatever was paid comes back.
	for id: String in saved.registrations.keys():
		if CareerCalendar.event_by_id(id) != null:
			continue
		if not id in saved.fought_events and not saved.registrations[id] is String:
			saved.cash += int(saved.registrations[id])
		saved.registrations.erase(id)


func register_block_reason(event: CareerCalendar.CareerEvent) -> String:
	if event.id in state.fought_events:
		return "COMPLETED"
	if weeks_until(event) >= 0:
		var card: CareerCalendar.CareerEvent = CareerUfcInvite.booked_card(state)
		if card != null:
			if card.id == event.id:
				return "FIGHT CONFIRMED"
			# An accepted invitation closes nothing (operator 16/12/2026: "ser convidado
			# para um evento do ufc bjj não trava você, mas aceitar o contrato com uma das
			# duas sim"): the only lock is the contract's, below.
	if state.registrations.has(event.id):
		return "REGISTERED"
	if weeks_until(event) < 0:
		return "PAST EVENT"
	if not event.playable():
		return "RULESET IN DEVELOPMENT"
	if weeks_until(event) < CareerInjury.out_weeks(state):
		return "NOT CLEARED TO COMPETE"
	if event.org in CareerMedia.blocked_orgs(state) or (str(state.active_contract.get("org", "")) == "UFC BJJ" and not event.invite_only):
		return "LOCKED BY CONTRACT"
	if event.invite_only and not _may_fight_card(event):
		return LocalText.message("INVITE ONLY · %s") % CareerUfcInvite.progress_text(state)
	if event.needs_qualification and not state.adcc_qualified:
		return "QUALIFICATION REQUIRED"
	if event.by_invitation and not CareerGrandPrix.invited(state, event):
		return CareerGrandPrix.asks(event)
	if _week_taken(event):
		return "ANOTHER EVENT THAT WEEK"
	if weeks_until(event) == 0:
		if CareerWeek.camp_done(state):
			return "CAMP ALREADY RUN"
		# No energy lock (operator 17/12/2026: "não quero essa trava"): the week's energy
		# just bottoms out at 0 (CareerWeek.run_week).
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


func entry_cost(event: CareerCalendar.CareerEvent, with_absolute: bool = false) -> int:
	return CareerCalendar.entry_fee(event, weeks_until(event)) + (absolute_fee(event) if with_absolute else 0)


static func paid_fee(state: CareerState, event: CareerCalendar.CareerEvent) -> int:
	## What the registration cost (the regular fee when the save does not say).
	var paid: Variant = state.registrations.get(event.id, ENTERED)
	return event.fee if paid is String else int(paid)


func register(event: CareerCalendar.CareerEvent, with_absolute: bool = false) -> bool:
	## with_absolute: ADCC Open and Worlds enter the Absolute with the registration.
	if not register_block_reason(event).is_empty():
		return false
	if with_absolute and event.absolute_kind() != "signup":
		return false
	state.registrations[event.id] = 0
	if with_absolute:
		state.absolute_entries.append(event.id)
	save()
	return true


func unregister(event: CareerCalendar.CareerEvent) -> bool:
	## CALENDAR ✕ on a registered event (career UI v2: REGISTER / UNREGISTER):
	## the entry fee comes back while the event is ahead.
	if event.invite_only or not state.registrations.has(event.id) or event.id in state.fought_events:
		return false
	if weeks_until(event) <= 0:
		return false
	state.cash += paid_fee(state, event)
	if event.id in state.absolute_entries:
		if event.ruleset == BoutRules.ADCC_OPEN and paid_fee(state, event) > 0:
			state.cash += LEGACY_ABSOLUTE_FEE
		state.absolute_entries.remove_at(state.absolute_entries.find(event.id))
	state.registrations.erase(event.id)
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
			profile.weight_lbs * CafProfile.LBS_TO_KG, IbjjfRanking.athlete_points(state.ibjjf_results, state.year), state
		)
		cup.stamina_ceiling = CareerWeek.stamina_ceiling(state)
	event_id = event.id
	return cup


## Previously paid separately in ADCC Open saves.
const LEGACY_ABSOLUTE_FEE: int = 80


static func absolute_fee(_event: CareerCalendar.CareerEvent) -> int:
	return 0


func division_event_id() -> String:
	## The event of the day without the Absolute prefix.
	return event_id.trim_prefix(CareerCalendar.ABSOLUTE_PREFIX)


func in_absolute() -> bool:
	return event_id.begins_with(CareerCalendar.ABSOLUTE_PREFIX)


## Medals of a division's podium: the IBJJF gives two bronzes.
const PODIUM_MEDALS: PackedInt32Array = [1, 2, 3, 3, 0, 0, 0, 0]


func division_medal_of(entrant: int) -> int:
	## The medal an athlete of the Absolute won in his own division earlier in the day (0 =
	## none). Rival medals are seeded, including unplaced entrants.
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
	## Registration opens in the warm-up area after the division, regardless of medal.
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(division_event_id())
	if event == null or cup == null or in_absolute() or not cup.finished():
		return false
	return event.absolute_kind() == "arena" and cup.last_method != "forfeit" and not event.id in state.absolute_entries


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
	event_id = event.id
	last_summary = null
	cup = CareerTournament.create(
		event, overall(), str(state.gym()["name"]), athlete_name(),
		profile.weight_lbs * CafProfile.LBS_TO_KG, IbjjfRanking.athlete_points(state.ibjjf_results, state.year), state
	)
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
	var final: bool = cup.is_final()
	var adcc_final: bool = final and BoutRules.named(event.ruleset).is_adcc()
	arena.ruleset = event.ruleset + (BoutRules.ADCC_FINAL_SUFFIX if adcc_final else "")
	if final and event.ruleset == BoutRules.UFC_OPENS:
		arena.ruleset = BoutRules.UFC_OPENS_FINAL  # gold: submission only, then overtime
	arena.event_title = event.name + (" · FINAL" if adcc_final else "")
	if cup.title_bout:  # five rounds' worth of belt: the draw goes to a championship round
		arena.ruleset = CareerUfcBjj.TITLE_RULESET
		arena.event_title = "%s · %s TITLE" % [event.name, CareerUfcBjj.division_for(profile.weight_lbs * CafProfile.LBS_TO_KG)]
	if event.ruleset == BoutRules.ADCC_WORLDS:
		if cup.bronze_rival >= 0:
			arena.ruleset = BoutRules.WORLDS_BRONZE
		arena.event_title = BoutRules.named(arena.ruleset).event_title
	arena.event_art = CareerCalendar.art_path(event)
	arena.mat_label = cup.mat_label()
	arena.red_name = rival.name
	arena.weight_kg_b = rival.weight_kg
	arena.red_country = rival.country
	arena.blue_gym_id = state.active_gym_id
	arena.red_gym_id = CareerRoster.gym_id(rival.gym)
	arena.event_uniform = event.invite_only
	arena.blue_shirtless = state.adcc_shirtless and event.org == "ADCC"
	# IBJJF, ADCC and UFC BJJ Opens (operator 20/12/2026: "ufc bjj open, e adcc tambem pode usar legging"): leggings
	# are the athlete's choice, and one rival in three wears black ones. A UFC BJJ card wears the event's kit.
	arena.blue_leggings = state.ibjjf_leggings if not event.invite_only else ""
	arena.red_leggings = "black" if not event.invite_only and rival.name.hash() % 3 == 0 else ""
	arena.red_roster_id = rival.roster_id
	arena.red_kits = rival.kits
	# The rival fights with his archetype's ratings, game plan and traits.
	arena.attributes_b = rival.attributes()
	arena.opponent_archetype = rival.archetype
	arena.opponent_level = CareerResults.opponent_level(state, rival, overall())
	arena.starting_ceiling = cup.stamina_ceiling
	arena.opponent_ceiling = rival.stamina_ceiling
	arena.caf_profile = profile
	arena.career_profile_path = profile_path
	arena.loadout = CareerMoves.loadout(state)


func record_bout(
	won: bool, method: String, fight_bonus: int, stats: BoutStats = null, gesture: String = "",
	highlight: SubmissionHighlight = null
) -> CareerResults.Summary:
	## `stats`: the bout's BoutStats (official bout: trait progress).
	var event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id(event_id)
	var rival: CareerTournament.Entrant = cup.next_opponent()
	last_summary = CareerResults.apply_bout(
		state, event, cup, won, method, fight_bonus, rival.name if rival != null else "", profile, stats, gesture
	)
	if highlight != null and SubmissionHighlight.eligible(won, method):
		var id := highlight.save()
		if not id.is_empty():
			state.bout_results[0]["highlight"] = id
	if last_summary.event_over and event.invite_only:
		CareerUfcBjj.settle(state, profile.weight_lbs * CafProfile.LBS_TO_KG, won, rival.roster_id if rival != null else "", cup.title_bout)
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


## Weeks skip_to_event runs at most in one go (a quarter of the season).
const SKIP_LIMIT: int = 12


class Skip:
	var weeks: int = 0
	## Why it stopped ("" = a month closed: `report`).
	var reason: String = ""
	var report: CareerWeek.MonthReport = null


func skip_stop_reason() -> String:
	## Why the weeks cannot be skipped from here ("" = they can): the athlete has
	## something to decide. Example: an event this week -> "EVENT THIS WEEK"
	if fight_event() != null:
		return "EVENT THIS WEEK"
	if not state.invites.is_empty():
		return "A MESSAGE WAITS FOR YOUR ANSWER"
	if state.injured and not bool(state.injury.get("seen", false)):
		return "INJURED"
	if state.monthly_fatigue >= CareerWeek.HIGH_FATIGUE:
		return "FATIGUE TOO HIGH"
	return "" if next_registered() != null else "NO EVENT REGISTERED"


func skip_to_event() -> Skip:
	## Runs the weeks with the repeated camp until the registered event's week, a
	## message to answer, a new injury, high fatigue or a month close (operator
	## 16/12/2026: "pular até o evento").
	var skip: Skip = Skip.new()
	while skip.weeks < SKIP_LIMIT and skip.report == null and skip_stop_reason().is_empty():
		skip.report = advance_week()
		skip.weeks += 1
	skip.reason = skip_stop_reason()
	return skip
