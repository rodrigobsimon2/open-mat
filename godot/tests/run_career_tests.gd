extends SceneTree
## Career mode (operator specs v1.5, "UX e fluxo", "composicao de telas",
## 29/11/2026): weekly loop, month close, calendar and registration, loyalty
## and Creonte, bracket, results, media, save, and the hub screens driven like
## the DualSense would (focus + actions). Saves go to the test user dir
## (tools/test isolates user://) under explicit temp paths.

const SAVE: String = "user://open_mat_tests/career_save.json"
const FIGHTER: String = "user://open_mat_tests/caf_fighter.json"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_new_career()
	_test_commitments_take_blocks()
	_test_condition()
	_test_public_image()
	_test_actions()
	_test_five_block_camp()
	_test_month_close()
	_test_optional_coaching()
	_test_coaching_survives_reload()
	_test_stamina_ceiling()
	_test_rivals_arrive_worn()
	_test_run_button_fits()
	_test_calendar()
	_test_registration()
	_test_loyalty()
	_test_tournament()
	_test_results()
	_test_media()
	_test_booking_invites()
	_test_save_roundtrip()
	_test_capture_regressions()
	_test_icons_and_type()
	_test_forecast_and_week_total()
	_test_competition_wear()
	_test_sponsor_duties()
	_test_sponsor_agenda()
	_test_sponsor_call_resolution()
	_test_store()
	await _test_screen_polish()
	await _test_store_screen()
	await _test_hub_screens()
	await _test_sponsor_calendar()
	await _test_fight_day_flow()
	await _test_entry_and_title()
	await _test_first_career_build()
	print("Godot career tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _session() -> CareerSession:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = SAVE
	session.profile_path = FIGHTER
	return session


func _test_sponsor_duties() -> void:
	## Operator 01/12/2026: sponsors by tier, with bonuses, and duties that come
	## as the brand's call in a random week, answered in the inbox.
	var adidas: Dictionary = CareerCatalog.sponsor("adidas")
	_expect(CareerSponsorship.duty_text(adidas) == "3 CALLS / MONTH: POST · APPEARANCE · EVENT", "Tier 3 calls three times a month")
	_test_sponsor_merit()
	_expect(CareerSponsorship.win_bonus(adidas) == 250 and CareerSponsorship.podium_bonus(CareerCatalog.sponsor("streetx")) == 150, "win and podium bonuses by tier")
	var state: CareerState = CareerState.new_career()
	state.hype = 500
	state.sponsors = {"streetx": CareerSponsorship.new_deal(CareerCatalog.sponsor("streetx"), 700)}
	_test_sponsor_conflicts()
	var weeks: PackedInt32Array = CareerSponsorship.call_weeks(state, "adidas")
	_expect(weeks.size() == 3 and weeks[0] != weeks[1] and weeks[1] != weeks[2] and weeks[0] != weeks[2], "three calls in three different weeks")
	_expect(weeks == CareerSponsorship.call_weeks(state, "adidas"), "the call weeks survive a reload")
	var months_differ: bool = false
	for month: int in range(2, 13):
		state.month = month
		months_differ = months_differ or CareerSponsorship.call_weeks(state, "adidas") != weeks
	_expect(months_differ, "the call weeks change from month to month")
	state.month = 1
	var calls: Array[Dictionary] = _month_of_calls(state)
	_expect(calls.size() == 2, "Tier 2 calls twice in the month")
	_expect(str(calls[0]["kind"]) == "sponsor_call" and calls[0].has("sponsor"), "a call is a sponsor inbox message")
	_expect(_month_of_calls(state).size() == 0, "the same week never calls twice")
	var post: Dictionary = {"kind": "sponsor_call", "call": "post", "sponsor": "streetx"}
	var energy: int = state.weekly_energy
	var hype: int = state.hype
	CareerSponsorship.answer_call(state, post, true)
	var deal: Dictionary = state.sponsors["streetx"]
	_expect(state.weekly_energy == energy - 10 and state.hype == hype + 40 and int(deal["answered"]) == 1, "✕ ACCEPT does the post now")
	var report: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	CareerSponsorship.close_month(state, report)
	_expect(int(report.income["STREETX"]) == 700 and report.notes.is_empty(), "answered calls: full pay")
	_expect(int(deal["months_left"]) == 5 and int(deal["answered"]) == 0 and (deal["sent"] as Array).is_empty(), "the month restarts the call counters")
	CareerSponsorship.answer_call(state, post, false)
	report = CareerWeek.month_forecast(state)
	CareerSponsorship.close_month(state, report)
	_expect(int(deal["strikes"]) == 1 and int(report.income["STREETX (BREACH -50%)"]) == 350, "□ DECLINE: a strike and half pay")
	_expect(report.notes.size() == 1 and "1 MISSED CALL" in report.notes[0], "the month report names the missed call")
	CareerSponsorship.close_month(state, CareerWeek.month_forecast(state))
	_expect(int(deal["strikes"]) == 0, "a clean month clears the strike")
	state.invites.clear()
	state.invites.append({"id": "call_x", "kind": "sponsor_call", "call": "post", "sponsor": "streetx", "weeks_left": 1})
	CareerWeek._expire_invites(state)
	_expect(int(deal["missed"]) == 1 and int(deal["strikes"]) == 1, "an unanswered call that expires is a strike")
	CareerSponsorship.answer_call(state, post, false)
	hype = state.hype
	CareerSponsorship.close_month(state, CareerWeek.month_forecast(state))
	_expect(not state.sponsors.has("streetx") and state.hype == hype - 150, "two strikes drop the deal with a hype hit")
	state.sponsors = {"streetx": CareerSponsorship.new_deal(CareerCatalog.sponsor("streetx"), 700)}
	state.sponsors["streetx"]["months_left"] = 1
	state.invites.clear()
	CareerSponsorship.close_month(state, CareerWeek.month_forecast(state))
	_expect(not state.sponsors.has("streetx") and str(state.invites[-1]["title"]) == "Renewal Offer · StreetX", "a clean deal at term ends with a renewal offer")
	var legacy: Dictionary = {"sponsors": {}}
	legacy["sponsors"]["GEAR"] = {"id": "streetx", "progress": 0, "monthly": 700, "strikes": 1}
	var old: CareerState = CareerState.from_dict(legacy)
	_expect(old.sponsors.keys() == ["streetx"], "saves keyed by slot are keyed by brand")
	legacy["sponsors"] = {"hayabusa": {"id": "hayabusa", "monthly": 600}}
	_expect(CareerCatalog.sponsor("hayabusa").is_empty() and CareerState.from_dict(legacy).sponsors.is_empty(), "Hayabusa sponsors nobody; an old deal ends on load (operator 13/12/2026)")
	_expect(int(old.sponsors["streetx"]["strikes"]) == 0 and old.sponsors["streetx"].has("sent"), "saves from the duty counters lose their strikes")
	var offer: Dictionary = CareerMedia.sponsor_offer(CareerState.new_career(), "tatami")
	_expect("2 calls / month: post · event" in str(offer["desc"]), "the offer spells out the calls")
	var rows: Array[PackedStringArray] = CareerSponsorship.offer_rows(adidas, 5000)
	_expect(CareerSponsorship.duty_text(adidas) in rows[3][1] and "KIT" in rows[4][1] and "12 MONTHS" in rows[5][1], "offer rows: calls, exclusivity and term")
	_test_event_activation()


func _test_sponsor_merit() -> void:
	## Operator 15/12/2026: "remova os patrocinios genericos [...] dificulte mais pra
	## conseguir um patrocinio, não podemos ganhar um logo de cara".
	for entry: Dictionary in CareerCatalog.SPONSORS:
		_expect(int(entry["tier"]) in [2, 3] and int(entry["monthly"]) > 0 and not CareerCatalog.sponsor_logo(str(entry["id"])).is_empty(), "%s is a real brand that pays" % entry["name"])
	var state: CareerState = CareerState.new_career()
	CareerMedia.weekly_invites(state)
	_expect(state.invites.is_empty(), "a new career has no sponsor offer")
	state.hype = 10000
	_expect(CareerMedia._next_sponsor_offer(state).is_empty(), "hype without a record brings no brand")
	_add_record(state, CareerSponsorMerit.MARKS[2])
	var regional: Dictionary = CareerMedia._next_sponsor_offer(state)
	_expect(int(CareerCatalog.sponsor(str(regional.get("sponsor", "")))["tier"]) == 2, "the first brand to write is regional")
	state.last_sponsor_offer = -1
	state.hype = 1499
	_expect(CareerMedia._next_sponsor_offer(state).is_empty() and CareerSponsorMerit.next_tier(state) == 2, "the record without the hype brings no brand either")
	state.hype = 10000
	_add_record(state, CareerSponsorMerit.MARKS[3])
	_expect(CareerSponsorMerit.next_tier(state) == 3 and "GOLD AT" in CareerSponsorMerit.progress_text(state, 3), "a global brand also waits for a gold at a big event")
	state.bout_results.append({"event": "ADCC TRIALS", "placement": 1, "won": true})
	var world: Dictionary = CareerMedia._next_sponsor_offer(state)
	_expect(int(CareerCatalog.sponsor(str(world.get("sponsor", "")))["tier"]) == 3 and CareerSponsorMerit.next_tier(state) == 0, "with it, global brands write first")
	_expect(CareerMedia._next_sponsor_offer(state).is_empty(), "one brand at a time")
	var reopened: CareerState = CareerState.from_dict(state.to_dict())
	_expect(reopened.last_sponsor_offer == state.stamp(), "the wait survives a reload")
	reopened.month += 3
	_expect(not CareerMedia._next_sponsor_offer(reopened).is_empty(), "three months later another may write")
	_check_retired_local_sponsor()


func _add_record(state: CareerState, marks: Dictionary) -> void:
	## Exactly the events, wins and podiums a kind of brand asks for.
	state.fought_events.clear()
	state.bout_results.clear()
	for index: int in range(int(marks["events"])):
		state.fought_events.append("event_%d" % index)
	for index: int in range(int(marks["wins"])):
		state.bout_results.append({"event": "IBJJF OPEN", "placement": 2 if index < int(marks["podiums"]) else 0, "won": true})


func _check_retired_local_sponsor() -> void:
	## A save signed with the açaí bar opens without the deal, its work and its messages.
	var call: Dictionary = {"id": "call_acai_0_1", "sponsor": "acai", "call": "post", "status": "CONFIRMED", "year": 2026, "month": 1, "week": 1, "day": 3}
	var saved: Dictionary = {
		"sponsors": {"acai": {"id": "acai", "monthly": 0, "sent": []}},
		"sponsor_commitments": {"call_acai_0_1": call},
		"invites": [{"id": "sponsor_acai", "kind": "sponsor", "sponsor": "acai", "weeks_left": 3}],
	}
	var state: CareerState = CareerState.from_dict(saved)
	_expect(state.sponsors.is_empty() and state.invites.is_empty(), "the generic sponsor ends on load, with its offer")
	_expect(CareerSponsorAgenda.week_calls(state, "CONFIRMED").is_empty() and CareerSponsorship.pending_energy(state) == 0, "its booked work frees the block")


func _test_sponsor_conflicts() -> void:
	## Operator 01/12/2026: brands of the same niche never sign together.
	var state: CareerState = CareerState.new_career()
	state.sponsors = {"streetx": CareerSponsorship.new_deal(CareerCatalog.sponsor("streetx"), 700)}
	var adidas: Dictionary = CareerCatalog.sponsor("adidas")
	_expect(CareerSponsorship.conflicts(state, adidas) == PackedStringArray(["streetx"]), "Adidas and StreetX both want the KIT")
	_expect(CareerSponsorship.can_offer(state, adidas), "a higher tier can replace the rival")
	_expect(not CareerSponsorship.can_offer(state, CareerCatalog.sponsor("kingz")), "a same-tier KIT brand cannot")
	_expect(CareerSponsorship.can_offer(state, CareerCatalog.sponsor("gatorade")), "another niche never conflicts")
	var ended: PackedStringArray = CareerSponsorship.sign(state, adidas, 5000)
	_expect(ended == PackedStringArray(["streetx"]) and state.sponsors.keys() == ["adidas"], "signing ends the rival deal")
	CareerSponsorship.sign(state, CareerCatalog.sponsor("growth"), 2000)
	var jocko: Dictionary = CareerCatalog.sponsor("jocko_fuel")
	_expect(CareerSponsorship.conflicts(state, jocko) == PackedStringArray(["growth"]), "Jocko Fuel's supplements clash with Growth")
	CareerSponsorship.sign(state, CareerCatalog.sponsor("red_bull"), 8000)
	_expect(not CareerSponsorship.can_offer(state, jocko), "Red Bull holds the BEVERAGE at the same tier")
	_expect(not CareerSponsorship.can_offer(state, CareerCatalog.sponsor("monster")) and not CareerSponsorship.can_offer(state, CareerCatalog.sponsor("gatorade")), "no second drink brand")
	_expect("Kingz" in CareerSponsorship.rivals(adidas) and not "Oakley" in CareerSponsorship.rivals(adidas), "rivals are the brands of the same niche")
	CareerSponsorship.sign(state, CareerCatalog.sponsor("oakley"), 2500)
	_expect(state.sponsors.size() == CareerSponsorship.MAX_DEALS and not CareerSponsorship.can_offer(state, CareerCatalog.sponsor("fuji_mats")), "four deals at most")
	_expect(CareerMedia.sponsor_offer(state, "fuji_mats").is_empty(), "no offer past the deal cap")
	state.sponsors.erase("oakley")
	_expect(CareerMedia.sponsor_offer(state, "monster").is_empty(), "no offer from a blocked rival")
	var kit: Dictionary = CareerMedia.sponsor_offer(CareerState.new_career(), "kingz")
	_expect(str(kit["desc"]).begins_with("KIT · REGIONAL BRAND"), "the offer names the niche")
	_expect(CareerPartnersModal.exclusive_text(CareerCatalog.sponsor("oakley")) == "EXCLUSIVE EYEWEAR: NO RIVAL BRAND IN THE GAME", "a lone niche has no rivals")


func _test_event_activation() -> void:
	## The event call lands in the week of the registered event and names it.
	var state: CareerState = CareerState.new_career()
	state.sponsors = {"streetx": CareerSponsorship.new_deal(CareerCatalog.sponsor("streetx"), 700)}
	var event: CareerCalendar.CareerEvent = CareerCalendar.events_in(state.year, state.month)[0]
	state.registrations[event.id] = "local"
	var activation_week: int = 0
	var month_calls: Array[Dictionary] = []
	for week: int in range(1, 5):
		state.week = week
		state.invites.clear()
		CareerSponsorship.weekly_calls(state)
		for call: Dictionary in state.invites:
			month_calls.append(call)
			if str(call["call"]) == "event":
				activation_week = week
				_expect(event.name in str(call["desc"]), "the event activation names the registered event")
	_expect(activation_week == event.week, "it arrives in the event's week")
	_expect(month_calls.size() == 2, "Tier 2 still calls only twice with an event in the month")
	state.invites.clear()
	state.week = 1
	state.registrations.clear()
	state.month = 2
	var late: CareerCalendar.CareerEvent = CareerCalendar.events_in(state.year, state.month)[-1]
	var count: int = 0
	for week: int in range(1, 5):
		state.week = week
		if week == 3:
			state.registrations[late.id] = "local"  # registered after some calls went out
		state.invites.clear()
		CareerSponsorship.weekly_calls(state)
		count += state.invites.size()
	_expect(count <= 2, "a late registration never adds a third call")


func _test_sponsor_agenda() -> void:
	var state: CareerState = CareerState.new_career()
	for id: String in ["adidas", "red_bull", "growth", "oakley"]:
		var brand: Dictionary = CareerCatalog.sponsor(id)
		state.sponsors[id] = CareerSponsorship.new_deal(brand, int(brand["monthly"]))
	var fight: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufcopen_2026_1")
	state.registrations[fight.id] = "local"
	CareerSponsorship.weekly_calls(state)
	var days: Dictionary = {}
	var loads: Array[int] = [0, 0, 0, 0]
	var campaigns: int = 0
	for call: Dictionary in CareerSponsorAgenda.month_plan(state):
		var day: int = int(call["day"])
		_expect(not days.has(day) and CareerSponsorAgenda.block_of(call) in [1, 2, 3], "each sponsor commitment has its own camp block")
		days[day] = call["id"]
		loads[int(call["week"]) - 1] += 1
		if call["call"] == "event":
			campaigns += 1
			_expect(call["week"] == fight.week and call["event_name"] == fight.name, "the campaign points to the registered fight")
	_expect(days.size() == CareerSponsorAgenda.MAX_PER_MONTH and campaigns == 1 and loads.max() == 1, "four top deals ask two blocks a month, one a week, and the fight has one campaign (operator 13/12/2026: \"tem que ter menos eventos de marcas\")")
	_expect(loads.max() - loads.min() <= 2, "sponsor work is distributed across the month: %s" % str(loads))
	var saved: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	saved.week += 1
	CareerSponsorship.weekly_calls(saved)
	for call: Dictionary in CareerSponsorAgenda.month_plan(saved):
		_expect(days[int(call["day"])] == call["id"], "the issued and upcoming dates survive reload and week changes")
	state.registrations.clear()
	_expect(CareerSponsorAgenda.month_plan(state).all(func(call: Dictionary) -> bool: return call["call"] != "event"), "canceling a future fight moves the campaign off the fight card")
	_expect(CareerSponsorAgenda.month_plan(state).any(func(call: Dictionary) -> bool: return call["call"] == "brand_campaign"), "a campaign without a fight still has paid brand work")
	var onboarding: CareerState = CareerState.new_career()
	onboarding.week = 4
	CareerSponsorship.sign(onboarding, CareerCatalog.sponsor("adidas"), 5000)
	CareerSponsorship.weekly_calls(onboarding)
	_expect(onboarding.invites.is_empty(), "a contract signed in the last week starts its duties the following month")


func _test_sponsor_call_resolution() -> void:
	var state: CareerState = CareerState.new_career()
	var brand: Dictionary = CareerCatalog.sponsor("adidas")
	state.sponsors["adidas"] = CareerSponsorship.new_deal(brand, 5000)
	var fight: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufcopen_2026_1")
	state.registrations[fight.id] = "local"
	var rewards: Dictionary = {}
	for week: int in range(1, 5):
		state.week = week
		CareerSponsorship.weekly_calls(state)
		_verify_due_sponsor_calls(state, rewards)
	var disclosed: bool = rewards.size() == CareerSponsorAgenda.MAX_PER_MONTH
	for call: String in rewards:
		disclosed = disclosed and rewards[call] == int(CareerSponsorship.CALLS[call]["cash"])
	_expect(disclosed, "the month's commitments pay their disclosed fee (%s)" % rewards)
	var legacy: Dictionary = state.to_dict()
	legacy.erase("sponsor_commitments")
	legacy.erase("sponsor_schedule_key")
	legacy["invites"] = [{"id": "call_old", "kind": "sponsor_call", "sponsor": "adidas", "call": "post", "weeks_left": 1}]
	var restored: CareerState = CareerState.from_dict(legacy)
	_expect(restored.sponsor_commitments["call_old"]["status"] == "PENDING", "a legacy pending commitment appears on the calendar")
	CareerMedia.prune_invites(restored, 1)
	_expect(restored.sponsor_commitments["call_old"]["status"] == "MISSED", "an expired commitment shows its outcome")


func _verify_due_sponsor_calls(state: CareerState, rewards: Dictionary) -> void:
	for invite: Dictionary in state.invites.duplicate():
		var id: String = str(invite["id"])
		var kind: String = str(invite["call"])
		var cash: int = state.cash
		var available: int = CareerWeek.planned_energy(state)
		CareerMedia.resolve_invite(state, id, true)
		_expect(CareerWeek.planned_energy(state) == available, "a confirmed commitment keeps its reserved energy")
		_expect(state.sponsor_commitments[id]["status"] == "CONFIRMED" and state.cash == cash, "the work waits for its block of the week")
		CareerWeek.run_week(state, null)
		rewards[kind] = state.cash - cash
		_expect(state.sponsor_commitments[id]["status"] == "COMPLETED", "the completed commitment stays on the calendar")
		CareerSponsorship.answer_call(state, invite, true)
		_expect(state.cash == cash + rewards[kind], "a resolved commitment cannot pay twice")


func _month_of_calls(state: CareerState) -> Array[Dictionary]:
	## Every sponsor call of the state's month, weeks 1-4 (the week is restored).
	var found: Array[Dictionary] = []
	var week: int = state.week
	for current: int in range(1, 5):
		state.week = current
		state.invites.clear()
		CareerSponsorship.weekly_calls(state)
		found.append_array(state.invites)
	state.week = week
	state.invites.clear()
	return found


func _test_sponsor_calendar() -> void:
	var session: CareerSession = _session()
	session.state.invites.clear()
	var brand: Dictionary = CareerCatalog.sponsor("fuji_mats")
	session.state.sponsors["fuji_mats"] = CareerSponsorship.new_deal(brand, 1200)
	var plan: Array[Dictionary] = CareerSponsorAgenda.month_plan(session.state)
	session.state.week = int(plan[0]["week"])
	CareerSponsorship.weekly_calls(session.state)
	var hub: CareerHub = CareerHub.new()
	hub.session = session
	root.add_child(hub)
	await process_frame
	hub.switch_tab(2)
	var calendar: CareerCalendarTab = hub.tabs[2] as CareerCalendarTab
	var day: int = int(plan[0]["day"])
	calendar.show_day(day)
	_expect(calendar.focused_event == null and calendar._sponsors_by_day.has(day), "the calendar shows the sponsor day separately from competitions")
	calendar.day_buttons[day - 1].pressed.emit()
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerDecisionModal, "selecting the due calendar day opens the commitment")
	if not hub.modals.is_empty():
		(hub.modals[0] as CareerDecisionModal)._answer(true)
	_expect(calendar._sponsors_by_day[day]["status"] == "CONFIRMED", "the calendar refreshes after answering")
	hub.queue_free()
	await process_frame


func _test_commitments_take_blocks() -> void:
	## Operator 10/12/2026: "compromissos com marcas não estão ocupando slot
	## semanal e quando eu me inscrevo numa competição os compromissos semanais
	## acabam por sumir daquela semana em específico".
	var session: CareerSession = _session()
	var state: CareerState = session.state
	state.invites.clear()
	state.cash = 5000
	for id: String in ["adidas", "red_bull"]:
		state.sponsors[id] = CareerSponsorship.new_deal(CareerCatalog.sponsor(id), 1000)
	CareerSponsorship.weekly_calls(state)
	var before: Dictionary = _agenda_dates(state)
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, state.month):
		session.register(event, "budget")
	_expect(state.registrations.size() >= 2 and _agenda_dates(state) == before, "registering for competitions never moves a commitment")
	for event_id: String in state.registrations.keys():
		session.unregister(CareerCalendar.event_by_id(event_id))
	_expect(_agenda_dates(state) == before, "leaving them does not either")
	_check_block_is_taken(state)


func _agenda_dates(state: CareerState) -> Dictionary:
	var dates: Dictionary = {}
	for id: String in state.sponsor_commitments:
		dates[id] = int(state.sponsor_commitments[id]["day"])
	return dates


func _check_block_is_taken(state: CareerState) -> void:
	state.registrations.clear()
	while state.invites.is_empty() and state.week < 4:
		CareerWeek.advance_week(state, null)
		CareerSponsorship.weekly_calls(state)
	var invite: Dictionary = state.invites[0]
	var call: Dictionary = state.sponsor_commitments[invite["id"]]
	var slot: int = CareerSponsorAgenda.block_of(call)
	_expect(CareerWeek.reserved(state, slot) and not CareerWeek.assign(state, slot, "rest"), "a commitment holds the camp block of its day")
	state.bookings["instructional"] = state.stamp() + 4
	state.hype = 5000
	_expect(CareerWeek.block_reason(state, 0, CareerCatalog.action("instructional")) == "NEEDS ALL 5 BLOCKS", "a full-week recording does not fit around a brand")
	var second: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	CareerMedia.resolve_invite(second, str(invite["id"]), false)
	_expect(CareerSponsorAgenda.block_call(second, slot).is_empty() and CareerWeek.assign(second, slot, "rest"), "declining frees the block (and is a strike)")
	for pending: Dictionary in state.invites.duplicate():
		CareerMedia.resolve_invite(state, str(pending["id"]), true)
	var confirmed: int = CareerSponsorAgenda.week_calls(state, "CONFIRMED").size()
	var plan: Array[Dictionary] = CareerWeekSim.Snapshot.plan(state)
	_expect(plan[slot]["id"] == call["id"], "the week playback shows the brand's block")
	var cash: int = state.cash
	var projected: CareerWeek.Delta = CareerTrainingTab.week_total(state)
	CareerWeek.run_camp(state, null)
	_expect(confirmed > 0 and state.cash == cash + projected.cash and state.cash > cash, "the commitments pay when the week runs")
	_expect(CareerSponsorAgenda.week_calls(state, "COMPLETED").size() == confirmed, "every confirmed commitment is done")


func _test_condition() -> void:
	## Operator 10/12/2026: fatigue and energy as weekly strategy.
	_expect(CareerCondition.week_energy(40) == 100 and CareerCondition.week_energy(70) == 70 and CareerCondition.week_energy(100) == 40, "a tired athlete starts the week with less energy")
	_expect(CareerCondition.recovery(0) == 6 and CareerCondition.recovery(100) == 16, "unspent energy eases fatigue")
	var state: CareerState = CareerState.new_career()
	state.monthly_fatigue = 60
	state.slots = PackedStringArray(["drill", "drill", "", "drill", ""])
	var planned: CareerWeek.Delta = CareerTrainingTab.week_total(state)
	_expect(planned.fatigue == 41, "back-to-back training costs 5 more, a break saves it: %d" % planned.fatigue)
	var forecast: Vector2i = CareerCondition.projection(state, planned)
	CareerWeek.advance_week(state, null)
	_expect(forecast == Vector2i(state.monthly_fatigue, state.weekly_energy) and state.weekly_energy < 60, "the planner forecasts next week's fatigue and energy: %s" % str(forecast))
	var sharp: CareerState = CareerState.new_career()
	sharp.month = 2
	_expect(CareerCondition.rusty(sharp) and is_equal_approx(CareerWeek.stamina_ceiling(sharp, "pro"), 0.95), "a month without sparring or bouts starts the fight rusty")
	sharp.slots = PackedStringArray(["sparring", "", "weights", "", ""])
	CareerWeek.run_week(sharp, null)
	_expect(not CareerCondition.rusty(sharp) and CareerCondition.bout_fatigue(sharp) == 7, "sparring keeps sharp and strength work eases the bouts")
	sharp.week = 3
	_expect(CareerCondition.bout_fatigue(sharp) == CareerWeek.BOUT_FATIGUE, "conditioning lasts this week and the next")
	var old: Dictionary = sharp.to_dict()
	old.erase("last_bout")
	old.erase("last_sparring")
	_expect(not CareerCondition.rusty(CareerState.from_dict(old)), "a save from before the rule starts sharp")


func _check_season_ranking(session: CareerSession) -> void:
	## Operator 10/12/2026: "revise como o ranking da ibjjf é montado e se começa
	## o ano zerado ou não".
	_expect(IbjjfRanking.season_share(2026, 1, 1) == 0.0 and IbjjfRanking.season_share(2026, 13, 1) == 1.0, "nobody has points of a season that has not started")
	var monthly: Array[int] = []
	for month: int in [1, 6, 13]:
		monthly.append(IbjjfRanking.rival_points(0, 2026, IbjjfRanking.season_share(2026, month, 1)))
	_expect(monthly[0] < monthly[1] and monthly[1] < monthly[2], "rivals score along the calendar: %s" % str(monthly))
	var december: int = IbjjfRanking.rival_points(0, 2026)
	var january: int = IbjjfRanking.rival_points(0, 2027, 0.0)
	_expect(january < december and january > 0, "the new year lowers the weights, it does not zero the table")
	var results: Array[Dictionary] = [{"season": 2026, "placement": 1, "stars": 4}]
	_expect(IbjjfRanking.athlete_points(results, 2026) == 108 and IbjjfRanking.athlete_points(results, 2027) == 72, "the athlete's points follow the same rule")
	var rows: Array[Dictionary] = IbjjfRanking.leaderboard("Me", "Gym", [], 2026, 1, 1)
	_expect(IbjjfRanking.player_position(rows) == IbjjfRanking.RIVALS.size() + 1, "a new athlete starts outside the top 10")
	_expect(bool(CareerRankingTab.table_rows_for(rows)[-1]["is_player"]), "the table still ends on the athlete")
	_expect("2026 ×3" in CareerRankingTab.window_text(session.state), "the tab says which seasons count and how much")


func _test_public_image() -> void:
	## Operator 10/12/2026: what humble and trash talk do, and who likes which.
	var state: CareerState = CareerState.new_career()
	for id: String in ["adidas", "monster", "growth"]:
		state.sponsors[id] = CareerSponsorship.new_deal(CareerCatalog.sponsor(id), 1000)
	var summary: CareerResults.Summary = CareerResults.Summary.new()
	summary.opponent = "Ryan Cole"
	summary.hype = 80
	CareerMedia.answer_interview(state, summary, false)
	_expect(state.public_image == -20 and state.rival_name == "Ryan Cole" and state.callout == "Ryan Cole", "trash talk names a rival and hurts the image")
	_expect(CareerImage.mood(state.sponsors["adidas"]) == -1 and CareerImage.mood(state.sponsors["monster"]) == 1 and CareerImage.mood(state.sponsors["growth"]) == 0, "each brand reacts by its own tone")
	var budget: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_expect(int(budget.income["ADIDAS"]) == 900 and int(budget.income["MONSTER ENERGY"]) == 1100, "the mood moves the monthly fee")
	var rival: CareerTournament.Entrant = CareerTournament.Entrant.new()
	rival.overall = 60
	var fired: int = CareerResults.opponent_level(state, rival, 60)
	_expect(CareerImage.settle_callout(state, false) == CareerImage.ATE_WORDS_HYPE and state.callout.is_empty(), "a defeat after trash talk collects the bet")
	_expect(fired == CareerResults.opponent_level(state, rival, 60) + 1, "the next opponent comes fired up, once")
	_check_villain(state)
	var saved: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	_expect(saved.public_image == state.public_image and CareerImage.mood(saved.sponsors["adidas"]) == -2, "image and moods survive a reload")


func _check_villain(state: CareerState) -> void:
	CareerImage.speak(state, false, "Division Top 5")
	_expect(CareerImage.side(state) == CareerImage.TRASH and CareerImage.label(state) == "VILLAIN", "two trash talks make a villain")
	CareerImage.speak(state, false, "Division Top 5")
	_expect(int(state.sponsors["adidas"]["strikes"]) == 1, "upsetting a brand at the bottom is a strike")
	CareerSponsorship.close_month(state, CareerWeek.month_forecast(state))
	_expect(int(state.sponsors["adidas"]["strikes"]) == 1, "an unhappy brand forgives no strike at the month close")
	state.sponsors.erase("adidas")
	_expect(CareerMedia.sponsor_offer(state, "adidas").is_empty(), "a brand that prefers humble athletes does not approach a villain")
	state.sponsors.erase("monster")
	var red_bull: Dictionary = CareerCatalog.sponsor("red_bull")
	_expect(CareerImage.hype_needed(state, red_bull) < int(red_bull["hype_min"]) and int(CareerMedia.sponsor_offer(state, "red_bull")["monthly"]) > int(red_bull["monthly"]), "a trash talk brand calls sooner and pays more")
	_expect(CareerImage.bout_factor(state, true) > 1.0 and CareerImage.bout_factor(state, false) > 1.0, "a villain wins and loses more hype")
	_expect(CareerLoyalty.entry_hype(state, "atos_hq") == 2000, "a traditional team asks a villain for double the hype")
	state.sponsors["adidas"] = CareerSponsorship.new_deal(CareerCatalog.sponsor("adidas"), 1000)
	state.sponsors["adidas"]["mood"] = -2
	var respected: CareerState = CareerState.new_career()
	for _answer: int in range(2):
		CareerImage.speak(respected, true)
	_expect(CareerImage.side(respected) == CareerImage.HUMBLE and CareerImage.bout_factor(respected, false) < 1.0 and respected.callout.is_empty(), "a respected athlete loses less hype and bets nothing")


func _test_new_career() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(state.year == 2026 and state.month == 1 and state.week == 1, "career starts 2026 M01 W1")
	_expect(state.cash == 600 and state.is_free_agent(), "$600, no contract")
	var named: CareerState = CareerState.new_career(CareerCatalog.ORIGIN_GYM, "Rodrigo Simon")
	_expect(named.feed.is_empty(), "career creation is private")
	_expect(state.active_gym_id == CareerCatalog.ORIGIN_GYM and state.origin_gym_id == CareerCatalog.ORIGIN_GYM, "starts at the default origin gym")
	var picked: CareerState = CareerState.new_career("10th_planet")
	_expect(picked.active_gym_id == "10th_planet" and picked.origin_gym_id == "10th_planet", "starts at the picked team")
	_expect(CareerCatalog.GYMS.size() == 12 and CareerCatalog.gym("local_gym").is_empty(), "12 real teams, no neighbourhood academy")
	var old_save: CareerState = CareerState.from_dict({"origin_gym_id": "local_gym", "active_gym_id": "local_gym"})
	_expect(old_save.active_gym_id == CareerCatalog.ORIGIN_GYM and old_save.origin_gym_id == CareerCatalog.ORIGIN_GYM, "a neighbourhood-academy save moves to the default origin")
	_expect(state.adcc_year(), "2026 is an ADCC Worlds year")
	_expect(state.date_text() == "2026 · M01 W1", "header date format")


func _test_actions() -> void:
	var state: CareerState = CareerState.new_career()
	var drill: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.action("drill"))
	_expect(drill.energy == -25 and drill.fatigue == 12 and drill.sp == 1, "drill: -25 EN, +12 FAT, +1 SP")
	state.active_gym_id = "10th_planet"
	_expect(is_equal_approx(CareerWeek.preview(state, CareerCatalog.action("drill")).sp_exact, 1.0), "no gym bonus: a 10th Planet drill pays 1 SP")
	_expect(CareerWeek.preview(state, CareerCatalog.action("sparring")).hype == 25, "no gym bonus on hype")
	state.monthly_fatigue = CareerWeek.HIGH_FATIGUE
	_expect(is_equal_approx(CareerWeek.preview(state, CareerCatalog.action("drill")).sp_exact, 0.5), "an overtrained camp pays half")
	state.monthly_fatigue = 0
	_expect(CareerWeek.preview(state, CareerCatalog.action("referee")).cash == 40, "regional refereeing pays a $40 emergency fee")
	# Operator 05/12/2026: fewer ways to farm hype, some actions cost it.
	for retired: String in ["private_class", "content", "wrestling"]:
		_expect(CareerCatalog.action(retired).is_empty(), "%s left the week planner" % retired)
	_expect(CareerWeek.preview(state, CareerCatalog.action("rest")).hype < 0, "a week resting at home costs hype")
	_expect(CareerWeek.block_reason(state, 0, CareerCatalog.action("seminar")) == "BY INVITATION ONLY", "seminars need an invitation")
	state.bookings["seminar"] = state.stamp() + 1
	_expect(CareerWeek.block_reason(state, 0, CareerCatalog.action("referee")) == "WEEKEND ONLY (SLOT 5)", "refereeing is a weekend job")
	_expect(CareerWeek.block_reason(state, 0, CareerCatalog.action("seminar")) == "NEEDS 4000 HYPE + 79 OVR + 24 WINS + 1 GRAND SLAM TITLE", "seminar prompt lists the cumulative requirements")
	_expect(CareerWeek.assign(state, 0, "sparring") and CareerWeek.assign(state, 1, "sparring"), "two sparring blocks fit")
	_expect(not CareerWeek.assign(state, 2, "sparring"), "a third one runs out of energy (100 - 70 - 35 < 0)")
	_expect(CareerWeek.assign(state, 2, "rest") and not CareerWeek.slots_full(state), "two additional blocks remain after planning Thursday")
	var profile: CafProfile = CafProfile.new()
	var before: int = profile.skill_points
	CareerWeek.run_week(state, profile)
	_expect(profile.skill_points == before + 2 and state.monthly_fatigue == 35, "the week banks SP in the fighter and adds fatigue (two sparrings in a row cost 5 more)")
	for entry: Dictionary in CareerCatalog.ACTIONS:
		_expect(CareerWeek.preview(state, entry).sp_exact <= CafProfile.POINTS_PER_BOUT, "each activity respects fight SP")
	state.weekly_energy = 100
	state.slots = CareerState.empty_slots()
	var qualified: CafProfile = CafProfile.new()
	for key: String in qualified.ratings():
		qualified.upgrades[key] = 24
	state.hype = 0
	_expect(not CareerWeek.assign(state, CareerState.WEEKEND_SLOT, "referee", profile), "refereeing still requires 62 overall")
	_expect(CareerWeek.assign(state, CareerState.WEEKEND_SLOT, "referee", qualified), "refereeing accepts zero hype and zero wins")
	state.hype = 4000
	qualified.wins = 24
	_expect(not CareerWeek.assign(state, 2, "seminar", qualified), "seminar also needs a title")
	state.ibjjf_results.append({"placement": 1, "stars": 4})
	_expect(CareerWeek.assign(state, 2, "seminar", qualified), "all seminar requirements met")
	var tired: CareerState = CareerState.new_career()
	tired.monthly_fatigue = CareerWeek.HIGH_FATIGUE
	tired.slots = PackedStringArray(["drill", "", "", "", ""])
	var fractions: CafProfile = CafProfile.new()
	var start_sp: int = fractions.skill_points
	CareerWeek.run_week(tired, fractions)
	_expect(fractions.skill_points == start_sp and is_equal_approx(CareerState.from_dict(tired.to_dict()).sp_progress, 0.5), "overtrained half points carry to the next week")
	tired.slots = PackedStringArray(["drill", "", "", "", ""])
	CareerWeek.run_week(tired, fractions)
	_expect(fractions.skill_points == start_sp + 1, "2 x 0.5 = 1 SP")
	tired.monthly_fatigue = 89
	CareerWeek.run_week(tired, fractions)
	_expect(tired.injured and tired.feed.is_empty(), "a camp injury stays out of the news")
	var instructional: CareerState = CareerState.new_career()
	instructional.hype = 2000
	_expect(not CareerWeek.assign(instructional, 1, "instructional"), "recording needs a BJJ Fanatics invitation")
	instructional.bookings["instructional"] = instructional.stamp() + 1
	_expect(CareerWeek.assign(instructional, 1, "instructional") and instructional.slots[0] == "instructional" and instructional.slots[CareerState.WEEKEND_SLOT] == "instructional" and CareerWeek.slots_full(instructional), "an instructional takes all five blocks")
	_expect(CareerWeek.planned_energy(instructional) == 60 and CareerTrainingTab.week_total(instructional).hype == 120, "an instructional is projected once across five blocks")
	_expect(CareerWeek.assign(instructional, 1, "") and instructional.slots == CareerState.empty_slots(), "clearing a full-week course releases every block")
	CareerWeek.assign(instructional, 2, "instructional")
	CareerWeek.run_week(instructional, null)
	_expect(instructional.instructionals_owned.size() == 1, "recording one gives one course")
	_expect(not instructional.booked("instructional"), "an invitation is good for one recording")


func _test_five_block_camp() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(CareerFreeBlocksModal.free_count(state) == 5, "a new week starts with five free blocks")
	for slot: int in range(CareerState.SLOT_COUNT):
		_expect(CareerWeek.assign(state, slot, "rest" if slot < 4 else "drill"), "every camp block can be planned")
	var schedule: Array[Dictionary] = CareerWeekSim.Snapshot.plan(state)
	var slots_for_week: Array[int] = [0, 0, 1, 2, 3, 4, 4]
	for day: int in range(slots_for_week.size()):
		var span: Array = schedule[slots_for_week[day]]["days"]
		_expect(day >= int(span[0]) and day <= int(span[1]) and CareerState.slot_for_weekday(day) == slots_for_week[day], "planner and sim cover weekday %d" % day)
	_expect(CareerWeek.slots_full(state), "all five activities fill the week")
	var delta: CareerWeek.Delta = CareerWeek.run_week(state, null)
	_expect(delta.sp_exact == 1.0, "the final block runs exactly once")
	var legacy: CareerState = CareerState.from_dict({"slots": ["instructional", "instructional", "instructional"]})
	var legacy_plan: Array[Dictionary] = CareerWeekSim.Snapshot.plan(legacy)
	_expect(CareerWeek.slots_full(legacy) and legacy_plan.size() == 1 and legacy_plan[0]["days"] == [0, 6], "a legacy course takes all five blocks and plays once through Sunday")


func _test_month_close() -> void:
	var state: CareerState = CareerState.new_career()
	state.monthly_fatigue = 80
	var report: CareerWeek.MonthReport = null
	for week: int in range(4):
		report = CareerWeek.advance_week(state, null)
	_expect(report != null and state.month == 2 and state.week == 1, "week 4 closes the month")
	_expect(int(report.expenses["LIVING COST"]) == CareerCatalog.LIVING_COST and int(report.expenses["GYM FEE"]) == int(state.gym()["cost"]), "living cost and gym fee debited")
	_expect(not report.income.has(CareerWeek.COACHING_LINE), "an athlete who never opts in earns no teaching pay")
	_expect(state.cash == 0 and state.debt == 0, "expenses use the cash on hand without a hidden teaching subsidy")
	_expect(not CareerWeek.in_debt(state), "never in debt")
	var broke: CareerState = CareerState.from_dict({"cash": -400, "debt": 400})
	_expect(broke.cash == 0 and broke.debt == 0, "an old save with debt loads at $0")
	_expect(report.fatigue_carried == 21 and state.monthly_fatigue == 21, "fatigue follows the athlete and eases every week: %d" % state.monthly_fatigue)
	var recovered: CareerState = CareerState.from_dict({"monthly_fatigue": 0})
	recovered.slots = PackedStringArray(["rest", "", "", "", ""])
	CareerWeek.run_week(recovered, null)
	_expect(recovered.monthly_fatigue == 1, "recovery and legacy saves respect the fatigue floor")
	recovered.monthly_fatigue += 110
	_expect(recovered.monthly_fatigue == 100 and recovered.injured, "maximum fatigue causes injury")
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(recovered, "local"), 0.65), "exhaustion and injury reduce starting stamina")
	var season: CareerState = CareerState.new_career()
	season.month = 12
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 7, "event": "W"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "P"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "B"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "E"})
	var close: CareerWeek.MonthReport = CareerWeek.close_month(season, null)
	_expect(close.ranking_position == 1 and close.season_prize == 20000, "Worlds + 3 Grand Slam golds: ranking #1 pays $20,000 at month 12")


func _test_optional_coaching() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(CareerWeek.locked_slot(state) == -1, "teaching starts off with all camp blocks free")
	_expect(CareerLoyalty.teach(state, true), "the athlete can opt into coaching")
	_expect(CareerWeek.locked_slot(state) == 0 and state.slots[0] == CareerWeek.TEACHING_MARK, "teaching reserves block one")
	_expect(not CareerWeek.assign(state, 0, "drill"), "training cannot overwrite a scheduled class")
	var projected: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_expect(projected.income[CareerWeek.COACHING_LINE] == 1050 and not projected.expenses.has("GYM FEE"), "four weeks quote $1,050 and a full fee waiver")
	_expect(CareerWeek.planned_energy(state) == 85, "classes reserve energy")
	_expect(CareerTrainingTab.week_total(state).fatigue == 5, "the training planner includes teaching fatigue")
	for week: int in range(3):
		CareerWeek.advance_week(state, null)
	_expect(state.monthly_fatigue == 1 and state.cash == CareerState.START_CASH, "a light week of classes is slept off, with pay held until closing")
	var report: CareerWeek.MonthReport = CareerWeek.advance_week(state, null)
	_expect(report.income[CareerWeek.COACHING_LINE] == 1050 and not report.expenses.has("GYM FEE"), "four completed weeks earn the full pay and gym fee waiver")
	_expect(state.cash == 800, "a full coaching month pays the living bill and adds $200")
	_expect(state.coaching_weeks_by_gym.is_empty(), "earned classes reset for the next month")


func _test_coaching_survives_reload() -> void:
	var state: CareerState = CareerState.new_career()
	CareerLoyalty.teach(state, true)
	var camp: CareerWeek.Delta = CareerWeek.run_camp(state, null)
	_expect(camp.energy == -15 and camp.fatigue == 5, "the first class applies the quoted wear")
	_expect(not CareerLoyalty.teach(state, false), "completed camp cannot undo a class")
	_expect(CareerWeek.run_camp(state, null).fatigue == 0, "replaying a camp does not count the class twice")
	CareerWeek.advance_week(state, null)
	var saved: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	_expect(saved.slots[0] == CareerWeek.TEACHING_MARK, "the reserved teaching block survives a reload")
	_expect(CareerLoyalty.teach(saved, false) and saved.slots[0].is_empty(), "stopping frees the next camp block")
	var forecast: CareerWeek.MonthReport = CareerWeek.month_forecast(saved)
	_expect(forecast.income[CareerWeek.COACHING_LINE] == 263 and forecast.expenses["GYM FEE"] == 413, "stopping keeps the earned week's pay and fee discount")
	var late: CareerState = CareerState.new_career()
	late.week = 3
	var quote: CareerWeek.MonthReport = CareerWeek.month_forecast(late, true)
	_expect(quote.income[CareerWeek.COACHING_LINE] == 525 and quote.expenses["GYM FEE"] == 275 and not late.teaching_at_gym, "joining mid-month quotes only the two remaining weeks")

	saved.sponsors["streetx"] = CareerSponsorship.new_deal(CareerCatalog.sponsor("streetx"), 1800)
	for week: int in range(2):
		CareerWeek.advance_week(saved, null)
	var report: CareerWeek.MonthReport = CareerWeek.advance_week(saved, null)
	_expect(report.income[CareerWeek.COACHING_LINE] == 263, "sponsor income can replace teaching while accrued wages still settle")
	_expect(CareerWeek.locked_slot(saved) == -1, "the athlete stays opted out the following month")


func _test_stamina_ceiling() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state, "pro"), 1.0), "rested + pro travel: full ceiling")
	state.monthly_fatigue = 60
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state, "budget"), 0.75), "fatigue 50-79 (-10%) + bus (-15%)")
	state.monthly_fatigue = 85
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state, "local"), 0.75), "fatigue 80+: -25%")
	var pool: StaminaPool = StaminaPool.new(100.0)
	pool.start_at_ceiling(0.75)
	_expect(is_equal_approx(pool.current_max, 75.0) and is_equal_approx(pool.lost_ceiling, 0.0), "the pool starts lowered, not as lost ceiling")


func _find(events: Array[CareerCalendar.CareerEvent], org: String) -> CareerCalendar.CareerEvent:
	for event: CareerCalendar.CareerEvent in events:
		if event.org == org:
			return event
	return null


func _test_calendar() -> void:
	var march: Array[CareerCalendar.CareerEvent] = CareerCalendar.events_in(2026, 3)
	var open: CareerCalendar.CareerEvent = _find(march, "IBJJF")
	_expect(open != null and open.stars == 1 and open.stream == "youtube" and open.ruleset == "ibjjf_open", "monthly IBJJF Open on YouTube")
	# Operator 03/12/2026: the UFC BJJ Opens are in the career (odd months).
	var opens: CareerCalendar.CareerEvent = _find(march, "UFC BJJ")
	_expect(opens != null and opens.ruleset == BoutRules.UFC_OPENS and not opens.invite_only, "UFC BJJ Opens on the calendar with its own rules")
	_expect(BoutRules.named(opens.ruleset).venue == BoutRules.VENUE_UFC_OPENS, "the Opens are fought on the arena floor")
	# Operator 04/12/2026: calendar photos per organization.
	var adcc_event: CareerCalendar.CareerEvent = _find(march, "ADCC")
	_expect(CareerCalendarTab.hero_photo(open, false)[0] == "ibjjf-nogi-match.jpg", "IBJJF events show the no-gi match photo")
	_expect(CareerCalendarTab.hero_photo(adcc_event, false)[0] == "fabricio-andrey.jpg", "ADCC events show the Fabricio Andrey photo")
	_expect(CareerCalendarTab.hero_photo(opens, false)[0] == "ufc-bjj-event.jpg", "UFC BJJ keeps its photo")
	for picture: Array in [CareerCalendarTab.hero_photo(open, false), CareerCalendarTab.hero_photo(null, true), CareerCalendarTab.hero_photo(null, false)]:
		_expect(ResourceLoader.exists(CareerFifa.PHOTO_DIR + str(picture[0])), "%s is in the project" % picture[0])
	var euros: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 2), "IBJJF")
	_expect(euros.name == "IBJJF EUROPEAN NO-GI" and euros.stars == 4 and euros.stream == "flograppling", "Euros in month 2 (4 stars, Flo)")
	var worlds: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 12), "IBJJF")
	_expect(worlds.stars == 7 and worlds.bracket_size == 16, "Worlds in month 12 (7 stars, 16-man)")
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month) + CareerCalendar.events_in(2027, month):
			_expect(event.org in CareerCalendar.ENABLED_ORGS, "only supported organizations on the calendar: %s" % event.name)
	_expect(CareerCalendar._adcc(2026, 8) != null, "ADCC Worlds builder kept")
	for month: int in range(1, 13):
		var card: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, month), "UFC BJJ")
		_expect(card != null and card.invite_only == (month % 2 == 0), "UFC BJJ: fight night in even months, Opens in odd ones (%d)" % month)
	_expect(not CareerCatalog.ORGS.has("ONE") and not "ONE" in CareerCalendar.ENABLED_ORGS, "ONE Championship is out of the game")
	_expect(CareerCalendar.art_path(open).ends_with("ibjjf_open.png") and CareerCalendar.art_path(euros).ends_with("ibjjf_euros.png"), "IBJJF events carry the operator's banners")
	_expect(CareerCalendar.art_path(worlds).ends_with("ibjjf_worlds.png") and CareerCalendar.art_path(CareerCalendar._card(2026, 4)).is_empty(), "Worlds banner; none for UFC BJJ")
	for month: int in CareerCalendar.GRAND_SLAM_ART:
		_expect(ResourceLoader.exists(CareerCalendar.EVENT_ART_DIR + str(CareerCalendar.GRAND_SLAM_ART[month]) + ".png"), "banner imported for month %d" % month)
	_expect(CareerCalendar.event_by_id(open.id).name == open.name, "events rebuild from their id")


func _test_registration() -> void:
	var session: CareerSession = _session()
	var march: Array[CareerCalendar.CareerEvent] = CareerCalendar.events_in(2026, 3)
	var away: CareerCalendar.CareerEvent = _find(march, "IBJJF")
	_expect(not session.is_local_event(away) and session.register_block_reason(away) == "", "an away IBJJF Open is open to a Free Agent")
	_expect(session.register(away, "budget") and session.state.cash == 600 - away.fee - 180, "fee + $180 bus paid")
	_expect(session.register_block_reason(away) == "REGISTERED", "registered once")
	var ufc_card: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 4), "UFC BJJ")
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 4):
		if event.invite_only:
			ufc_card = event
	_expect(session.register_block_reason(ufc_card).begins_with("INVITE ONLY"), "UFC BJJ card is invite only")
	_expect(("%d SUB WINS (0)" % CareerUfcInvite.SUB_WINS) in session.register_block_reason(ufc_card), "the card says what earns the invitation: %s" % session.register_block_reason(ufc_card))
	_test_ufc_invitation(session, ufc_card)
	session.state.active_contract = CareerMedia.UFC_OFFER.duplicate()
	_expect(session.register_block_reason(ufc_card) == "", "under UFC BJJ contract the card opens")
	_expect(session.register_block_reason(CareerCalendar._adcc(2026, 8)) == "LOCKED BY CONTRACT", "exclusive UFC contract blocks Worlds registration")
	_expect(session.register_block_reason(_find(CareerCalendar.events_in(2026, 5), "IBJJF")) == "LOCKED BY CONTRACT", "exclusive UFC contract blocks IBJJF registration")
	_expect(session.register_block_reason(CareerCalendar._ufc_open(2026, 5)) == "LOCKED BY CONTRACT", "exclusive UFC contract blocks UFC BJJ Opens")
	session.state.active_contract = {}
	session.state.cash = 0
	_expect(session.register_block_reason(_find(CareerCalendar.events_in(2026, 5), "IBJJF")) == "NOT ENOUGH CASH", "an empty wallet blocks entries")
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	session.state.active_gym_id = "checkmat"
	var worlds: CareerCalendar.CareerEvent = CareerCalendar._grand_slam(2026, 12)
	session.state.cash = worlds.fee
	_expect(session.register_block_reason(rio) == "NOT ENOUGH CASH", "Checkmat to Rio requires a travel budget")
	_expect(session.register(worlds, "pro") and session.state.cash == 0 and session.state.registrations[worlds.id] == "local", "Checkmat to Anaheim charges entry only")
	session.state.active_gym_id = "atos_hq"
	_expect(not session.is_local_event(worlds), "changing gym changes the local venues")
	_expect(session.unregister(worlds) and session.state.cash == worlds.fee, "cancellation refunds the booked fare after a move")
	session.state.active_gym_id = "checkmat"
	session.state.cash = 600
	_expect(not session.register(rio, "local") and session.state.cash == 600, "Rio cannot be booked with free travel from California")
	_expect(session.register(rio, "budget") and session.state.cash == 600 - rio.fee - CareerSession.BUDGET_TRAVEL, "Checkmat to Rio charges travel plus entry")
	_expect(session.fight_event() != null and session.fight_event().id == rio.id, "week 1: fight day for the Rio Open")


func _test_loyalty() -> void:
	var state: CareerState = CareerState.new_career()
	state.hype = 5000
	state.months_at_current_gym = 7
	_expect(not CareerLoyalty.would_trigger_creonte(state, "checkmat"), "leaving the origin after 6+ months is natural")
	_expect(CareerLoyalty.switch_block_reason(state, "checkmat", 62) == "NEEDS OVR 63", "teams need overall")
	_expect(not CareerLoyalty.switch_gym(state, "checkmat", 62) and state.active_gym_id == CareerCatalog.ORIGIN_GYM, "below the overall nobody takes you")
	_expect(not CareerLoyalty.switch_gym(state, "checkmat", 70) and not state.creonte_flag and state.active_gym_id == "checkmat", "first switch: no tag")
	state.months_at_current_gym = 3
	_expect(CareerLoyalty.would_trigger_creonte(state, "atos_hq"), "leaving before 12 months tags")
	_expect(CareerLoyalty.switch_gym(state, "atos_hq", 70) and state.creonte_flag, "the move tags the athlete Creonte")
	_expect(CareerLoyalty.entry_hype(state, "gracie_barra") == 600, "traditional teams double their demand")
	_expect(is_equal_approx(CareerLoyalty.tier2_factor(state), 0.75), "Tier 2 offers -25%")
	state.months_at_current_gym = 13
	_expect(CareerLoyalty.would_trigger_creonte(state, "unity"), "2+ switches in 24 months tag even after a year")
	for month: int in range(24):
		CareerLoyalty.month_passed(state)
	_expect(state.creonte_flag, "24 months alone do not clear the tag")
	CareerLoyalty.record_big_event(state, 2)
	CareerLoyalty.month_passed(state)
	_expect(not state.creonte_flag, "24 months + 2 Grand Slams clear it")
	var low: CareerState = CareerState.new_career()
	_expect(CareerLoyalty.switch_block_reason(low, "new_wave", 75) == "NEEDS 1500 HYPE", "big teams need hype")
	_expect(CareerLoyalty.switch_block_reason(low, "checkmat", 60) == "NEEDS OVR 63 · 400 HYPE", "a new black belt can't switch yet")
	_expect(CareerLoyalty.switch_block_reason(low, CareerCatalog.ORIGIN_GYM, 60) == "CURRENT GYM", "the current team needs nothing")


func _test_run_button_fits() -> void:
	## Operator 07/12/2026: "FAZER O CAMP E AVANÇAR A SEMANA" was cut.
	var locale: String = TranslationServer.get_locale()
	TranslationServer.set_locale("pt_BR")
	var button: Button = CareerFifa.option("□  Run camp and advance week", UiTokens.INK, 390.0)
	var font: Font = button.get_theme_font("font")
	var text_width: float = font.get_string_size(button.text, HORIZONTAL_ALIGNMENT_LEFT, -1, button.get_theme_font_size("font_size")).x
	_expect(CareerTrainingTab.run_width(button) >= text_width + 40.0, "the run camp button holds its whole caption: " + button.text)
	TranslationServer.set_locale(locale)
	button.free()


func _test_rivals_arrive_worn() -> void:
	## Operator 07/12/2026: the other fighters arrive tired too.
	var cup: CareerTournament = _cup(16)
	var worn: int = 0
	for index: int in range(1, cup.entrants.size()):
		var rival: CareerTournament.Entrant = cup.entrants[index]
		_expect(is_equal_approx(rival.stamina_ceiling, CareerWeek.ceiling_for(rival.camp_fatigue, rival.travel, false)), "rival %d: the player's ceiling rule" % index)
		worn += 1 if rival.stamina_ceiling < 1.0 else 0
	_expect(worn > 0 and worn < cup.entrants.size() - 1, "some rivals arrive worn, not all (%d of 15)" % worn)
	_expect(is_equal_approx(_cup(16).entrants[3].stamina_ceiling, cup.entrants[3].stamina_ceiling), "arrival is seeded by the event")
	_expect(is_equal_approx(CareerWeek.ceiling_for(85, "budget", false), 0.6), "heavy camp and bus: 60%")
	var winner: CareerTournament.Entrant = CareerTournament.Entrant.new()
	winner.stamina_ceiling = 0.9
	CareerTournament.wear(winner)
	_expect(is_equal_approx(winner.stamina_ceiling, 0.85), "a won bout wears the winner 5%")
	var before: Dictionary = {}
	for index: int in cup.current_round():
		before[index] = cup.entrants[index].stamina_ceiling
	cup.record_player(true, "points")
	for index: int in cup.current_round().slice(1):
		_expect(is_equal_approx(cup.entrants[index].stamina_ceiling, maxf(0.4, float(before[index]) - CareerTournament.WEAR_PER_WIN)), "simulated winner %d carries the wear" % index)
	var sim: BoutSim = BoutSim.new()
	var attrs: GrapplingAttributes = GrapplingAttributes.new()
	sim.setup(attrs, "wrestler", attrs, "wrestler", 7, "ibjjf_open", 3, PackedFloat32Array([1.0, 0.75]))
	_expect(sim.pools[1].current < sim.pools[0].current, "BoutSim starts the worn rival below the fresh one")
	var line: String = CareerFightDayView.rival_condition(winner)
	_expect("85%" in line, "scouting shows the rival's stamina: " + line)


func _cup(size: int) -> CareerTournament:
	var event: CareerCalendar.CareerEvent = CareerCalendar.CareerEvent.new()
	event.id = "test_%d" % size
	event.bracket_size = size
	return CareerTournament.create(event, 64, "Checkmat", "Alex")


func _test_tournament() -> void:
	var cup: CareerTournament = _cup(8)
	_expect(cup.entrants.size() == 8 and cup.round_title() == "QUARTERFINAL", "8-man bracket starts at the quarterfinal")
	_expect(cup.next_opponent() != null and not cup.next_opponent().is_player, "a fictional opponent")
	_expect(_cup(8).next_opponent().name == cup.next_opponent().name, "same event, same bracket (seeded)")
	cup.record_player(true, "submission")
	_expect(cup.round_title() == "SEMIFINAL" and is_equal_approx(cup.stamina_ceiling, 0.95), "won: semifinal, ceiling worn 5%")
	_expect(cup.current_round().size() == 4, "the other quarterfinals were simulated")
	cup.record_player(true, "points")
	cup.record_player(false, "points")
	_expect(cup.finished() and cup.placement() == 2, "lost the final: silver")
	var bronze: CareerTournament = _cup(8)
	bronze.record_player(true, "points")
	bronze.record_player(false, "points")
	_expect(bronze.placement() == 3, "lost the semifinal: bronze")
	var medals: Dictionary = bronze.podium_entrants()
	_expect(medals[1].size() == 1 and medals[2].size() == 1 and medals[3].size() == 2 and 0 in medals[3], "IBJJF bronze presents both finalists and both semifinal losers")
	_expect(bronze.rounds.size() == 3 and bronze.podium_entrants() == medals, "the simulated podium is repeatable and leaves the played bracket intact")
	var out: CareerTournament = _cup(8)
	out.record_player(false, "points")
	_expect(out.finished() and out.placement() == 0, "lost the quarterfinal: no podium")
	var gold: CareerTournament = _cup(16)
	for round_index: int in range(4):
		gold.record_player(true, "submission")
	_expect(gold.placement() == 1 and gold.finished(), "16-man: four wins for gold")
	var card: CareerTournament = _cup(1)
	_expect(card.round_title() == "MAIN CARD BOUT", "invite card is a single bout")
	card.record_player(true, "decision")
	_expect(card.placement() == 1, "won the card")


func _test_results() -> void:
	var state: CareerState = CareerState.new_career()
	var ufc: CareerCalendar.CareerEvent = CareerCalendar._ufc_open(2026, 3)  # purse rules kept with the builder
	var cup: CareerTournament = CareerTournament.create(ufc, 60, "NA")
	var summary: CareerResults.Summary = CareerResults.apply_bout(state, ufc, cup, true, "submission", 6, "Ryan Cole")
	_expect(summary.net() == 0 and state.cash == 600, "UFC BJJ Open: no per-bout purse")
	_expect(summary.hype == 150 and state.season_subs == 1, "submission win hype")
	_expect(not state.feed.is_empty() and "Ryan Cole" in str(state.feed[0]["text"]), "headline posted to the MatFeed")
	# Operator 05/12/2026: FloGrappling breaks IBJJF and ADCC news only.
	_expect(state.feed[0]["outlet"] == "vf_comunica", "UFC BJJ news comes from the general press")
	var slam: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 9), "IBJJF")
	var slam_cup: CareerTournament = CareerTournament.create(slam, 70, "NA")
	for index: int in range(3):
		summary = CareerResults.apply_bout(state, slam, slam_cup, true, "points", 5, "X")
	_expect(summary.event_over and summary.placement == 1 and summary.ranking_points == 108, "Pan gold: 108 ranking points")
	_expect(summary.outlet == "flo_news" and state.feed[0]["outlet"] == "flo_news", "IBJJF results come from FloGrappling")
	var adcc: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 3), "ADCC")
	_expect(CareerCatalog.news_outlet(adcc.org) == "flo_news", "ADCC Opens are FloGrappling news too")
	_expect(state.ibjjf_results.size() == 1 and slam.id in state.fought_events, "result stored, event done")
	var history: Array[Dictionary] = CareerState.from_dict(state.to_dict()).bout_results
	_expect(history.size() == 4 and history[0]["placement"] == 1 and history[3]["opponent"] == "Ryan Cole", "career results survive reload in reverse order")
	while not cup.finished():
		summary = CareerResults.apply_bout(state, ufc, cup, true, "points", 3, "Finalist")
	_expect(summary.placement == 1 and summary.earnings.get("GOLD MEDAL PRIZE") == 600, "Open gold earns the tournament prize")
	var has_cover: bool = false
	for invite: Dictionary in state.invites:
		has_cover = has_cover or str(invite["kind"]) == "cover"
	_expect(has_cover, "Grand Slam gold earns a GracieMag cover invite")
	state.sponsors = {"tatami": {"id": "tatami", "monthly": 300, "progress": 0}}
	var contract_cup: CareerTournament = _cup(8)
	var first: CareerResults.Summary = CareerResults.apply_bout(state, ufc, contract_cup, true, "points", 3, "A")
	var second: CareerResults.Summary = CareerResults.apply_bout(state, ufc, contract_cup, true, "points", 3, "B")
	_expect(first.earnings.get("TATAMI FIGHTWEAR GOAL") == 300 and first.earnings["SPONSOR BONUS"] == 75, "first win pays signed goal before podium")
	_expect(not second.earnings.has("TATAMI FIGHTWEAR GOAL") and second.earnings["SPONSOR BONUS"] == 75, "goal pays once per deal")
	var tagged: CareerState = CareerState.new_career()
	tagged.creonte_flag = true
	var loss: CareerResults.Summary = CareerResults.apply_bout(tagged, ufc, CareerTournament.create(ufc, 60, "NA"), false, "decision", 3, "Y")
	_expect(loss.hype == -80, "Creonte losses drain twice the hype")
	var rival: CareerTournament.Entrant = CareerTournament.Entrant.new()
	rival.overall = 75
	_expect(CareerResults.opponent_level(state, rival, 60) == 4, "a stronger opponent fights at a higher AI level")


func _test_booking_invites() -> void:
	var state: CareerState = CareerState.new_career()
	state.hype = 2000
	var invite: Dictionary = CareerMedia.booking_invite(state, "instructional")
	CareerMedia.add_invite(state, invite)
	CareerMedia.resolve_invite(state, str(invite["id"]), true)
	_expect(state.booked("instructional") and invite["outlet"] == "bjj_fanatics", "accepting BJJ Fanatics books the recording")
	invite = CareerMedia.booking_invite(state, "seminar")
	CareerMedia.add_invite(state, invite)
	CareerMedia.resolve_invite(state, str(invite["id"]), false)
	_expect(state.hype == 2000 + CareerMedia.DECLINE_HYPE and not state.booked("seminar"), "declining a seminar costs hype")
	state.week += CareerMedia.BOOKING_WEEKS + 1
	_expect(not state.booked("instructional"), "a booking expires")
	var legacy: CareerState = CareerState.from_dict({"slots": ["content", "drill", "private_class"]})
	_expect(legacy.slots == PackedStringArray(["", "drill", "", "", ""]), "saves with retired actions free those blocks")


func _test_media() -> void:
	var state: CareerState = CareerState.new_career()
	state.hype = 450
	state.month = 2
	state.week = 2  # stamp 5: podcasts call every 5 weeks
	CareerMedia.weekly_invites(state)
	var podcast: Dictionary = {}
	for invite: Dictionary in state.invites:
		if str(invite["kind"]) == "podcast":
			podcast = invite
	_expect(not podcast.is_empty(), "400+ hype brings a podcast invite (every 5 weeks)")
	_expect(state.invites.size() == 1, "a routine podcast and sponsor offer do not pile up in the same week")
	var before: int = state.hype
	CareerMedia.resolve_invite(state, str(podcast["id"]), false)
	_expect(state.hype == before + 280 and state.rival_name != "", "trash talk: big hype and a rival")
	state.creonte_flag = true
	var sponsor: Dictionary = CareerMedia.sponsor_offer(state, "tatami")
	state.invites.append(sponsor)
	CareerMedia.resolve_invite(state, str(sponsor["id"]), true)
	_expect(state.sponsors.has("tatami") and str(state.sponsors["tatami"]["id"]) == "tatami", "signed sponsor joins the deals")
	_expect(CareerWeek.month_forecast(state).income["TATAMI FIGHTWEAR"] == 300, "payout matches the discounted signed deal")
	_expect(not CareerMedia.sponsor_offer(state, "adidas").is_empty(), "higher tier can replace signed equipment")
	_expect(CareerMedia.sponsor_offer(state, "streetx").is_empty(), "no second GEAR sponsor")
	_expect(CareerMedia.contract_offers(state, 1).is_empty(), "no contracts without hype and wins")
	state.hype = CareerMedia.CONTRACT_HYPE
	state.bout_results.append({"event": "UFC BJJ OPENS VEGAS", "placement": 1, "won": true})
	_expect(CareerMedia.contract_offers(state, 5).is_empty(), "an Open title alone cannot put the athlete on the UFC roster")
	for number: int in [12, 14]:
		state.bout_results.append({"event": "UFC BJJ FIGHT NIGHT %d" % number, "won": true})
	_expect(CareerMedia.contract_offers(state, CareerMedia.CONTRACT_WINS - 1).is_empty(), "one pro win short: no contract yet")
	var offers: Array[Dictionary] = CareerMedia.contract_offers(state, CareerMedia.CONTRACT_WINS)
	_expect(offers.size() == 1 and str(offers[0]["org"]) == "UFC BJJ", "the UFC BJJ contract is the only offer")
	CareerMedia.sign_contract(state, offers[0])
	_expect(CareerMedia.blocked_orgs(state) == PackedStringArray(["IBJJF", "ADCC"]), "the UFC BJJ contract blocks IBJJF and ADCC")
	_expect(CareerUfcInvite.booked_card(state) != null, "signing the UFC BJJ contract books the next Fight Night")
	_expect(CareerMedia.enabled_only(PackedStringArray(["ADCC", "UFC BJJ"])) == PackedStringArray(["ADCC", "UFC BJJ"]), "enabled_only keeps the calendar's organizations")


func _test_ufc_invitation(session: CareerSession, card: CareerCalendar.CareerEvent) -> void:
	## Operator 03/12/2026: submission wins + events fought + hype earn an
	## invitation to a UFC BJJ card.
	var state: CareerState = CareerState.new_career()
	state.month = 2
	state.week = 1
	state.career_subs = CareerUfcInvite.SUB_WINS
	for index: int in range(CareerUfcInvite.EVENTS):
		state.fought_events.append("event_%d" % index)
	state.hype = CareerUfcInvite.HYPE - 1
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.is_empty() and not CareerUfcInvite.met(state), "one mark short: no invitation")
	state.hype = CareerUfcInvite.HYPE
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.is_empty(), "submissions, hype and completed events without gold earn no fight offer")
	state.bout_results.append({"event": "ADCC TRIALS", "placement": 1, "won": true})
	_expect(CareerUfcInvite.next_card(state).id == "ufccard_2026_2", "the next card is this month's while it is still ahead")
	CareerUfcInvite.weekly_check(state)
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.size() == 1 and str(state.invites[0]["kind"]) == CareerUfcInvite.KIND, "the three marks bring one invitation")
	var stale: CareerState = CareerState.from_dict(state.to_dict())
	stale.month = 3
	var expired_id: String = str(stale.invites[0]["id"])
	var original_hype: int = stale.hype
	CareerMedia.resolve_invite(stale, expired_id, true)
	_expect(stale.invites.is_empty() and stale.ufc_invites.is_empty() and stale.hype == original_hype, "an expired fight offer cannot unlock a card or pay hype")
	var legacy: Dictionary = state.to_dict().duplicate(true)
	legacy["month"] = 3
	legacy["invites"][0].erase("expires_at")
	_expect(CareerState.from_dict(legacy).invites.is_empty(), "old saves remove fight invitations for past cards")
	var brand: Dictionary = CareerMedia.sponsor_offer(stale, "kingz")
	CareerMedia.add_invite(stale, brand)
	stale.month += 1
	CareerMedia.resolve_invite(stale, str(brand["id"]), true)
	_expect(stale.invites.is_empty() and stale.sponsors.is_empty(), "outdated sponsor offers cannot be signed")
	for on_light: bool in [true, false]:
		var ufc_mark: Control = CareerStyle.invite_mark(state.invites[0], Vector2(80, 40), on_light)
		var expected: String = CareerCatalog.ORGS["UFC BJJ"]["logo_light" if on_light else "logo"]
		var textures: Array[Node] = ufc_mark.find_children("*", "TextureRect", true, false)
		var logo: TextureRect = ufc_mark as TextureRect if ufc_mark is TextureRect else textures[0] as TextureRect
		_expect(logo.texture.resource_path == expected, "UFC invitation uses the UFC logo")
		ufc_mark.free()
		var sponsor_mark: Control = CareerStyle.invite_mark(brand, Vector2(80, 40), on_light)
		textures = sponsor_mark.find_children("*", "TextureRect", true, false)
		logo = sponsor_mark as TextureRect if sponsor_mark is TextureRect else textures[0] as TextureRect
		_expect(logo.texture.resource_path == CareerCatalog.sponsor_logo("kingz"), "sponsor invitation uses its brand logo")
		sponsor_mark.free()
	var march_ufc_open: CareerCalendar.CareerEvent = CareerCalendar._ufc_open(2026, 3)
	state.registrations[march_ufc_open.id] = "budget"
	var cash_before_accept: int = state.cash
	var hype: int = state.hype
	CareerMedia.resolve_invite(state, str(state.invites[0]["id"]), true)
	_expect(CareerUfcInvite.invited(state, "ufccard_2026_2") and state.is_free_agent() and state.hype == hype + 250, "accepting opens that card and raises hype")
	_expect(not state.registrations.has(march_ufc_open.id) and state.cash == cash_before_accept + march_ufc_open.fee + CareerSession.BUDGET_TRAVEL, "accepting refunds upcoming Open registrations")
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.is_empty(), "a card is offered only once")
	state.week = 4
	_expect(CareerUfcInvite.next_card(state).id == "ufccard_2026_4", "in the card's own week the next one is two months on")
	var saved: CareerState = session.state
	session.state = state
	state.week = 1
	state.cash = 5000
	var booked: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufccard_2026_2")
	_expect(session.register_block_reason(booked) == "FIGHT CONFIRMED" and state.registrations.get(booked.id) == "pro", "accepted fight is automatically booked with paid travel")
	_expect(not session.unregister(booked), "confirmed fight cannot be removed in the calendar")
	for open: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, 2) + CareerCalendar.events_in(state.year, 3):
		if open.id != booked.id:
			_expect(session.register_block_reason(open) == "LOCKED BY UFC BJJ FIGHT" and not session.register(open, "local"), "confirmed fight blocks other competitions: " + open.name)
	state.week = booked.week
	_expect(session.fight_event().id == booked.id, "confirmed fight is ready for fight week")
	_expect(session.register_block_reason(CareerCalendar.event_by_id("ufccard_2026_4")) == "LOCKED BY UFC BJJ FIGHT", "other cards stay closed")
	state.fought_events.append(booked.id)
	state.registrations.erase(booked.id)
	state.month = 3
	state.week = 1
	_expect(session.register_block_reason(march_ufc_open) == "", "once the one-fight card finishes, Opens reopen for the free agent")
	state.active_contract = CareerMedia.UFC_OFFER.duplicate()
	CareerUfcInvite.restore_booking(state)
	_expect(CareerUfcInvite.booked_card(state) != null and session.register_block_reason(march_ufc_open) == "LOCKED BY CONTRACT", "under contract the next card is booked, and the Opens show the contract lock")
	state.fought_events.remove_at(state.fought_events.find(booked.id))
	state.month = 2
	state.week = 4
	CareerUfcInvite.restore_booking(state)
	session.state = saved
	var declined: CareerState = CareerState.new_career()
	declined.ibjjf_results.append({"placement": 1, "stars": 4})
	declined.career_subs = CareerUfcInvite.SUB_WINS
	declined.fought_events = PackedStringArray(["a", "b", "c", "d", "e", "f"])
	declined.hype = CareerUfcInvite.HYPE
	CareerUfcInvite.weekly_check(declined)
	CareerMedia.resolve_invite(declined, str(declined.invites[0]["id"]), false)
	_expect(declined.ufc_invites.is_empty(), "declining keeps the card closed")
	var restored: CareerState = CareerState.from_dict(state.to_dict())
	_expect(restored.career_subs == state.career_subs and restored.ufc_invites == state.ufc_invites, "invitation state survives a save")


func _test_save_roundtrip() -> void:
	var state: CareerState = CareerState.new_career()
	state.post("flo_news", "Tournament result", 0)
	state.feed.append({"outlet": "flo_news", "text": "Athlete picks up the kit ($100).", "read": true})
	state.cash = 1240
	state.month = 3
	state.week = 2
	state.creonte_flag = true
	state.slots = PackedStringArray(["drill", "", "rest"])
	state.sponsors = {"streetx": {"id": "streetx", "progress": 1}, "kit": {"id": "levelxblack"}}
	CareerMedia.add_invite(state, {"id": "renewal_levelxblack", "kind": "sponsor", "sponsor": "levelxblack"})
	state.post("flo_news", "Old LevelXBlack partnership.", 0)
	state.sponsors["venum"] = {"id": "venum"}
	state.post("flo_news", "Old Venum partnership.", 0)
	CareerMedia.add_invite(state, {"id": "renewal_venum", "kind": "sponsor", "sponsor": "venum"})
	_expect(state.save(SAVE) == OK, "career saved")
	var loaded: CareerState = CareerState.load_saved(SAVE)
	_expect(loaded != null and loaded.cash == 1240 and loaded.date_text() == "2026 · M03 W2", "cash and date survive the save")
	_expect(loaded.creonte_flag and loaded.slots[0] == "drill" and str(loaded.sponsors["streetx"]["id"]) == "streetx", "flags, slots and sponsors survive")
	_expect(loaded.feed.size() == 1 and loaded.feed[0] is Dictionary, "typed feed reloads")
	_expect(loaded.sponsors.size() == 1 and loaded.invites.is_empty() and loaded.unread_feed == 1, "retired sponsor messages are removed without affecting the unread tournament result")
	state.slots[1] = "seminar"
	state.save(SAVE)
	var resumed: CareerSession = CareerSession.continue_saved(SAVE, FIGHTER)
	_expect(resumed.state.slots == PackedStringArray(["drill", "", "", "", "rest"]), "loading releases an ineligible legacy job and keeps the other blocks")
	_expect(CareerWeek.month_forecast(resumed.state).income["STREETX"] == 600, "legacy sponsor keeps the previously paid catalog rate")


func _press(action: StringName) -> void:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = true
	Input.parse_input_event(event)


func _trigger(axis: JoyAxis, value: float) -> InputEventJoypadMotion:
	var motion: InputEventJoypadMotion = InputEventJoypadMotion.new()
	motion.axis = axis
	motion.axis_value = value
	return motion


func _contains_photo(panel: Node, file: String) -> bool:
	for rect: TextureRect in panel.find_children("*", "TextureRect", true, false):
		if rect.texture != null and rect.texture.resource_path == CareerFifa.PHOTO_DIR + file:
			return true
	return false


func _media_frame(panel: Node) -> String:
	var frame: TextureRect = panel.find_child("MediaFrame", true, false) as TextureRect
	return frame.texture.resource_path if frame != null and frame.texture != null else ""




func _hub(session: CareerSession) -> CareerHub:
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	return hub


func _test_hub_screens() -> void:
	## Career UI v2 (operator specs, 29/11/2026): CENTRAL, TRAINING, CALENDAR,
	## OFFICE, RANKING; □ ADVANCE WEEK, △ OFFICE, ○ back to CENTRAL.
	var session: CareerSession = _session()
	var hub: CareerHub = _hub(session)
	await process_frame
	_expect(hub.tabs.size() == 6 and hub.tabs[0] is CareerCentralTab and hub.tabs[0].visible, "six tabs, CENTRAL first (MY FIGHTER went back to the main menu, operator 13/12/2026)")
	_expect(CareerHeader.TABS == PackedStringArray(["CENTRAL", "TRAINING", "CALENDAR", "OFFICE", "RANKING", "STORE"]), "the v2 tab names and the STORE")
	var owned: Dictionary = CareerStore.items()[0]
	session.state.gear_owned.append(owned["key"])
	# Kits are worn in the STORE only; MY FIGHTER has no GEAR (operator 13/12/2026).
	CareerStore.wear(session.profile, owned)
	_expect(CareerStore.worn(session.profile, owned) and not "GEAR" in CafEditRows.CATEGORIES, "an owned kit is worn from the STORE, not from the editor")
	CareerStore.wear(session.profile, owned, false)
	hub.switch_tab(0)
	_expect(hub.header.cash_label.text == "$600" and hub.header.energy_label.text == "100" and hub.header.hype_label.text == "150", "header shows only cash, energy and hype")
	_expect("ADVANCE WEEK" in hub.footer_label.text.to_upper() and "INBOX" in hub.footer_label.text.to_upper(), "footer shows the DualSense prompts")
	_expect(CareerHeader._short_name("Ana Silva") == "A. Silva" and CareerHeader._thousands(1450) == "1,450", "plate name and thousands")
	_press(CareerHub.TAB_NEXT)
	await process_frame
	_expect(hub.active_tab == 1 and hub.tabs[1].visible, "R1 moves to TRAINING")
	_press(&"ui_cancel")
	await process_frame
	_expect(hub.active_tab == 0, "○ back to CENTRAL")
	_press(CareerHub.SECONDARY)
	await process_frame
	_expect(hub.active_tab == CareerHeader.OFFICE_TAB, "△ jumps to the OFFICE")
	hub.switch_tab(0)
	var central: CareerCentralTab = hub.tabs[0] as CareerCentralTab
	central.training_tile.pressed.emit()
	_expect(hub.active_tab == 1, "✕ on the TRAINING banner opens TRAINING")
	var training: CareerTrainingTab = hub.tabs[1] as CareerTrainingTab
	_expect(training.slot_buttons.size() == 5, "five weekly blocks")
	training.slot_buttons[0].pressed.emit()
	var picker: CareerActivityModal = hub.modals[0] as CareerActivityModal
	_expect(session.state.slots[0].is_empty() and picker.options["seminar"].disabled, "opening shows choices and locked work")
	picker.options["drill"].pressed.emit()
	_expect(session.state.slots[0] == "drill" and hub.modals.is_empty(), "confirm assigns the chosen activity")
	training.slot_buttons[1].pressed.emit()
	(hub.modals[0] as CareerActivityModal).close()
	_expect(session.state.slots[1].is_empty(), "cancel preserves the block")
	training.slot_buttons[1].pressed.emit()
	(hub.modals[0] as CareerActivityModal).options["weights"].pressed.emit()
	_expect(session.state.slots[1] == "weights", "weights selectable from the modal")
	session.state.slots[0] = ""
	hub.refresh_all()
	# Operator 30/11/2026 ("a energy nunca é gasta"): planned blocks spend it.
	_expect(
		CareerWeek.planned_energy(session.state) == 80 and hub.header.energy_label.text == "80",
		"the header shows the energy the planned blocks leave (weights -20)"
	)
	var spent: CareerState = CareerState.new()
	spent.slots = PackedStringArray(["drill", "sparring", "", "", ""])
	CareerWeek.run_week(spent, null)
	_expect(spent.weekly_energy == 40, "running the week spends the blocks' energy")
	# Operator 05/12/2026: the week waits for unanswered invites and calls.
	_expect(session.state.invites.is_empty(), "no brand writes in the first week")
	CareerMedia.add_invite(session.state, CareerMedia.booking_invite(session.state, "seminar"))
	hub.advance_or_fight(true)
	_expect(session.state.week == 1 and hub.active_tab == CareerHeader.OFFICE_TAB and hub.modals.size() == 1 and hub.modals[0] is CareerDecisionModal, "a pending invite blocks the week and opens in the inbox")
	(hub.modals[0] as CareerDecisionModal).secondary()
	_expect(session.pending_invite().is_empty(), "answering the invite clears the way")
	hub.advance_or_fight()
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerFreeBlocksModal and session.state.week == 1, "advancing with free blocks warns first instead of advancing immediately")
	(hub.modals[0] as CareerFreeBlocksModal).secondary()
	_expect(session.state.week == 2 and session.state.cash == 600, "confirming in the free-blocks modal runs the week (weights block)")
	_expect(CareerState.load_saved(SAVE) != null, "advancing saves the career")
	# Operator 30/11/2026: advancing plays the week back (not a toast).
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerWeekSim, "advancing opens the week simulation")
	var sim: CareerWeekSim = hub.modals[0] as CareerWeekSim
	_expect(not sim.finished and not sim.closable and sim.before.label == "WEEK 1 · JAN 2026", "the sim plays week 1 and cannot be dismissed mid-run")
	_expect(sim.before.blocks.size() == 5 and str(sim.before.blocks[0]["name"]) == "FREE BLOCK", "five camp blocks, the free one logged as such")
	await process_frame
	sim._process(CareerWeekSim.total_sec() * 0.5)
	_expect(not sim.finished and sim.log_box.get_child_count() >= 1, "halfway through, the first blocks are logged")
	sim._process(CareerWeekSim.total_sec())
	_expect(sim.finished and sim.log_box.get_child_count() == 5 and sim.closable, "the whole week logged, then it can close")
	_expect((sim.counters["cash"]["value"] as Label).text == "$600", "the counters end on the new values")
	_expect(
		(sim.counters["energy"]["value"] as Label).text == "80"
		and session.state.weekly_energy == CareerState.FULL_ENERGY,
		"the sim drains energy to 80; the new week starts full"
	)
	sim.continue_button.pressed.emit()
	_expect(hub.modals.is_empty(), "✕ CONTINUE returns to the hub")
	training.drill_tile.pressed.emit()
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerRatingsModal, "✕ on DRILL FOCUS opens all ratings")
	var ratings: CareerRatingsModal = hub.modals[0] as CareerRatingsModal
	_expect(ratings.columns.ratings.size() == 13 and CareerRatingsModal.keys().size() == 13, "13 rating columns as in the build")
	_expect(not "signature" in ratings.body.get_children().map(func(n: Node) -> String: return n.name.to_lower()) and ratings.trait_name.text == "TRAITS  0 / 2 EQUIPPED", "no technique list; the corner counts the equipped traits")
	session.profile.skill_points = 20
	ratings.select(1)
	var key: String = ratings.selected_key()
	_expect(ratings.columns.selected == key and key == "cardio", "◀ ▶ move the cyan frame across the columns")
	_expect(ratings.selected_help.text == RatingGuide.explain("cardio") and "stamina" in ratings.selected_help.text, "the selected rating explains what it improves")
	for rating_key: String in CareerRatingsModal.keys():
		_expect(not RatingGuide.explain(rating_key).is_empty(), "rating %s has an explanation" % rating_key)
	var price: int = session.profile.next_upgrade_cost(key)
	var before: int = int(session.profile.ratings()[key])
	_expect(ratings.selected_price.text == "+1  ·  %d SP" % price, "the bar quotes the next price")
	_expect(ratings.buy_selected(), "✕ adds +1")
	_expect(session.profile.skill_points == 20 - price and int(session.profile.ratings()[key]) == before + 1, "✕ charges the quoted SP price")
	_expect(ratings.selected_value.text == "%d / %d  (+1)" % [before + 1, session.profile.rating_cap(key)], "career refreshes the rating, ceiling and pending point")
	_expect(ratings.columns.point_color(before, key) == CafRatingColumns.PENDING, "unconfirmed points are drawn cyan")
	_expect(ratings.pending_label.text == "PENDING  %d SP  ·  △ CONFIRM" % price, "the corner shows the pending spend")
	_expect(not CafProfile.load_saved(session.profile_path).upgrades.has(key), "✕ alone saves nothing")
	_expect(ratings.buy_selected(), "✕ adds a second point")
	ratings.secondary()
	_expect(session.profile.skill_points == 20 - price and session.profile.pending_upgrades(key) == 1, "□ removes the last pending point and refunds it")
	ratings.secondary()
	_expect(session.profile.skill_points == 20 and int(session.profile.ratings()[key]) == before, "□ removes the first pending point too")
	_expect(not ratings.remove_selected() and not ratings.confirm_purchases(), "nothing pending: □ and △ do nothing")
	ratings.buy_selected()
	_expect(ratings.confirm_purchases(), "△ confirms the pending point")
	_expect(ratings.columns.point_color(before, key) == CafRatingColumns.GAIN and ratings.pending_label.text == "", "confirmed points are drawn green")
	_expect(not ratings.remove_selected(), "□ cannot take back a confirmed point")
	_expect(int(CafProfile.load_saved(session.profile_path).upgrades.get(key, 0)) == 1, "△ saves the purchase")
	ratings.buy_selected()
	ratings.select(-1)
	_expect(ratings.selected_key() == "submission_defense", "◀ wraps to the last column")
	ratings.close()
	_expect(session.profile.skill_points == 20 - price and int(session.profile.upgrades[key]) == 1, "○ refunds the unconfirmed point")
	# TRAINING > TRAITS (01/12/2026, AGENTS.md).
	training = hub.tabs[1] as CareerTrainingTab
	training.traits_tile.pressed.emit()
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerTraitsModal, "✕ on TRAITS opens the trait shop")
	var shop: CareerTraitsModal = hub.modals[0] as CareerTraitsModal
	_expect(shop.cards.size() == 27 and shop.selected_id() == "pummeler", "27 cards, the cursor on the first")
	await process_frame
	var trait_panel_rect: Rect2 = shop.panel.get_rect()
	for id: String in shop.cards:
		shop.select(id)
		await process_frame
		_expect(shop.panel.get_rect() == trait_panel_rect, "Trait selection keeps the panel size and position: " + id)
	shop.select("pummeler")
	shop.move(Vector2i(0, 1))
	_expect(shop.selected_id() == "pressure_passer", "▼ goes to the next group")
	shop.select("shot_specialist")
	session.profile.skill_points = 40
	var natural_price: int = session.profile.trait_price("shot_specialist")
	_expect(shop.detail_action.text == "✕ BUY  %d SP" % natural_price and natural_price == 10, "the bar quotes the natural price")
	_expect(shop.act() and session.profile.trait_level("shot_specialist") == 1 and "shot_specialist" in session.profile.equipped, "✕ buys level I and equips it")
	_expect(shop.detail_action.text == "✕ UNEQUIP" and "LEVEL I" in shop.detail_name.text, "owned and equipped: %s / %s" % [shop.detail_action.text, shop.detail_name.text])
	_expect("RAISED BY" in shop.detail_progress.text, "the bar says how it levels up")
	await process_frame
	_expect(shop.panel.get_rect() == trait_panel_rect, "Purchasing and equipping a trait keeps the panel size and position")
	session.profile.traits["shot_specialist"]["level"] = FighterTraits.MAX_LEVEL
	shop.select("shot_specialist")
	await process_frame
	_expect(shop.panel.get_rect() == trait_panel_rect, "A Gold trait keeps the reserved effect space")
	session.profile.traits["shot_specialist"]["level"] = 1
	shop.select("guard_puller")
	_expect(shop.detail_action.text.begins_with("NEEDS BOTTOM OFF"), "a wrestler lacks the rating for GUARD PULLER")
	var locked_card: Control = shop.cards["guard_puller"]
	_expect(locked_card.find_child("Lock", true, false).visible and (locked_card.find_child("Info", true, false) as CanvasItem).modulate.a < 0.5, "a trait out of reach is dimmed with a padlock")
	_expect(not (shop.cards["shot_specialist"] as Control).find_child("Lock", true, false).visible, "an equipped trait has no padlock")
	_expect(not CareerTraitsModal.can_use(session.profile, session.state, "guard_puller") and CareerTraitsModal.can_use(session.profile, session.state, "shot_specialist"), "can_use follows the rating, SP and slots")
	shop.close()
	await process_frame
	_expect(CafProfile.load_saved(session.profile_path).owns_trait("shot_specialist"), "the purchase is saved")
	session.profile.traits.clear()
	session.profile.equipped.clear()
	training.hype_tile.pressed.emit()
	var directory: CareerGymModal = hub.modals[0] as CareerGymModal
	_expect(directory.gym_buttons.size() == 12 and directory.teach_button != null, "✕ on HYPE opens the 12 academies, with teaching")
	var music: SoundtrackPlayer = SoundtrackPlayer.find(hub.get_tree())
	_expect(music != null and not music.card_layer.visible, "an open modal hides the now-playing card")
	var teaching_quote: String = directory.teaching_forecast.text.trim_prefix("IF YOU OPT IN ").to_lower()
	_expect(directory.teaching_forecast.text.begins_with("IF YOU OPT IN THIS MONTH"), "the academy quotes the remaining month before opting in: " + directory.teaching_forecast.text)
	directory.teach_button.pressed.emit()
	_expect(session.state.teaching_at_gym and CareerWeek.locked_slot(session.state) == 0, "teaching locks block 01")
	_expect(directory.teaching_forecast.text.to_lower() == teaching_quote, "opting in applies the disclosed forecast")
	directory.close()
	training.slot_buttons[0].pressed.emit()
	directory = hub.modals[0] as CareerGymModal
	_expect(directory != null and directory.teach_button.text == "STOP TEACHING", "selecting the teaching block lets the athlete stop")
	directory.teach_button.pressed.emit()
	session.state.hype = 2000
	directory._on_pick("checkmat")
	_expect(hub.modals.size() == 1 and session.state.active_gym_id == CareerCatalog.ORIGIN_GYM, "a new black belt's overall can't switch teams")
	for rating: String in session.profile.ratings():
		session.profile.upgrades[rating] = 15
	_expect(session.overall() >= CareerLoyalty.entry_overall("checkmat"), "upgrades reach Checkmat's overall")
	directory._on_focus("checkmat")
	_expect("CREONTE" in directory.warning.text, "leaving the origin after a month warns of the Creonte tag")
	directory._on_pick("checkmat")
	_expect(hub.modals.size() == 2 and hub.modals[1] is CareerCreonteModal, "confirming asks again in red")
	(hub.modals[1] as CareerCreonteModal)._leave()
	await process_frame
	_expect(session.state.active_gym_id == "checkmat" and session.state.creonte_flag, "leave anyway: new gym, Creonte tag")
	hub.switch_tab(2)
	var calendar: CareerCalendarTab = hub.tabs[2] as CareerCalendarTab
	# Operator 30/11/2026: opening the calendar lands on the current week.
	var monday: int = (session.state.week - 1) * CareerCalendarTab.COLUMNS + 1
	_expect(
		calendar.focused_day == monday and calendar.day_buttons[monday - 1].has_focus(),
		"opening the calendar puts the cursor on this week's Monday"
	)
	_expect(
		calendar.week_frame != null
		and _tag_text(calendar.today_tag).to_upper() == "THIS WEEK, W%d" % session.state.week,
		"this week's row is framed and tagged by the month"
	)
	var ufc: CareerCalendar.CareerEvent = null
	for month: int in range(1, 13):
		for candidate: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month):
			if candidate.org == "UFC BJJ" and ufc == null:
				ufc = candidate
	if ufc != null:
		calendar.focus_event(ufc)
		_expect(_contains_photo(calendar._inspector, "ufc-bjj-event.jpg"), "UFC BJJ events show the Fuji-mat photo")
	else:
		_expect(false, "the 2026 calendar has a UFC BJJ event")
	hub.switch_tab(2)
	calendar.show_day(1)
	_expect(_contains_photo(calendar._inspector, "lachlan-giles-teaching.jpg"), "camp day shows a technical lesson")
	for day: int in calendar._events_by_day:
		var selected: CareerCalendar.CareerEvent = calendar._events_by_day[day]
		if selected.org == "ADCC":
			calendar.show_day(day)
			_expect(_contains_photo(calendar._inspector, "fabricio-andrey.jpg"), "ADCC calendar photo is Fabricio Andrey's (operator 04/12/2026)")
			session.state.registrations[selected.id] = "local"
			central.refresh()
			_expect(_contains_photo(central, "luta-adcc.jpg"), "next ADCC event shows the clinch")
			session.state.registrations.erase(selected.id)
			break
	_expect(calendar.day_buttons.size() == 28, "a 7 x 4 grid of days")
	_expect(CareerState.slot_for_weekday(6) == CareerState.WEEKEND_SLOT, "Sunday is part of the fifth camp block")
	_expect(calendar._planned_action(monday + 6).is_empty(), "Sunday starts free")
	session.state.slots[CareerState.WEEKEND_SLOT] = "rest"
	_expect(calendar._recovery_day(monday + 6), "planned weekend recovery appears on Sunday")
	session.state.slots[CareerState.WEEKEND_SLOT] = ""
	calendar.month_step(1)
	_expect(calendar.view_month == 2 and "FEBRUARY" in calendar.month_label.text.to_upper(), "R2 moves the calendar to February")
	_expect(
		calendar.week_frame == null and _tag_text(calendar.today_tag).to_upper().begins_with("TODAY, W"),
		"other months point back to today instead of framing a week"
	)
	hub.switch_tab(2)
	_expect(calendar.view_month == session.state.month, "reopening the calendar returns to the current month")
	calendar.month_step(-5)
	_expect(calendar.view_month == 1, "the calendar never goes into the past")
	calendar.month_step(40)
	_expect(calendar.view_year == 2027 and calendar.view_month == 1, "the calendar stops a season ahead (12 months)")
	calendar.month_step(-12)
	var steps: Array[int] = []
	for value: float in [0.7, 0.55, 0.68, 0.62, 0.9, 0.3]:
		hub._last_month_ms = -100000
		steps.append(hub.month_input(_trigger(JOY_AXIS_TRIGGER_RIGHT, value)))
	_expect(steps == [1, 0, 0, 0, 0, 0], "one R2 pull with a jittery axis steps one month (%s)" % str(steps))
	hub._last_month_ms = -100000
	hub.month_input(_trigger(JOY_AXIS_TRIGGER_RIGHT, 0.1))
	hub._last_month_ms = -100000
	_expect(hub.month_input(_trigger(JOY_AXIS_TRIGGER_RIGHT, 0.8)) == 1, "released below 0.25, the next pull steps again")
	hub.month_input(_trigger(JOY_AXIS_TRIGGER_LEFT, 0.0))
	_expect(hub.month_input(_trigger(JOY_AXIS_TRIGGER_LEFT, 0.9)) == 0, "a second step inside the cooldown is ignored")
	hub._last_month_ms = -100000
	hub.month_input(_trigger(JOY_AXIS_TRIGGER_LEFT, 0.0))
	_expect(hub.month_input(_trigger(JOY_AXIS_TRIGGER_LEFT, 0.9)) == -1, "L2 steps back")
	calendar.month_step(1)
	var away: CareerCalendar.CareerEvent = null
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 2):
		if not session.is_local_event(event) and not event.invite_only and session.register_block_reason(event).is_empty():
			away = event
	calendar.show_day(CareerCalendarTab.day_of(away))
	_expect(calendar.focused_event != null and calendar.focused_event.id == away.id, "the cursor on an event fills the inspector")
	calendar._on_register(away)
	await process_frame
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerTravelModal, "away event opens the travel modal")
	var cash: int = session.state.cash
	var trip: CareerTravelModal = hub.modals[0] as CareerTravelModal
	_expect(root.gui_get_focus_owner() == trip.options[0], "the travel modal opens on BUDGET")
	for month: int in range(1, 13):
		var open: CareerCalendar.CareerEvent = CareerCalendar._adcc_open(2026, month)
		if session.is_local_event(open):
			continue
		var adcc: CareerTravelModal = hub.open_modal(CareerTravelModal.create(hub, open)) as CareerTravelModal
		await process_frame
		# Operator 13/12/2026: with the Absolute button above, BUDGET was out of reach.
		var stops: Array[Control] = [adcc.options[1], adcc.options[0], adcc.absolute_button, adcc.options[0]]
		var walked: Array[Control] = []
		for action: StringName in [&"ui_right", &"ui_left", &"ui_up", &"ui_down"]:
			_press(action)
			await process_frame
			walked.append(root.gui_get_focus_owner())
		_expect(walked == stops, "ADCC Open travel: → PRO, ← BUDGET, ↑ Absolute, ↓ BUDGET")
		adcc.close()
		await process_frame
		break
	(hub.modals[0] as CareerTravelModal).options[0].pressed.emit()
	await process_frame
	_expect(session.state.registrations.has(away.id) and hub.modals.is_empty(), "budget travel registers")
	var paid: int = cash - session.state.cash
	calendar._on_register(away)
	_expect(not session.state.registrations.has(away.id) and session.state.cash == cash, "✕ again unregisters and refunds %d" % paid)
	session.state.latest_interview = {"text": "Ready for the Pan No-Gi.", "hype": 220}
	session.state.post("flo_news", "Tournament result", 80)
	session.state.invites.append(CareerMedia.sponsor_offer(session.state, "fuji_mats"))
	hub.switch_tab(3)
	var office: CareerOfficeTab = hub.tabs[3] as CareerOfficeTab
	_expect(not _contains_photo(office, "cj-post-interview.jpg"), "the interview is text only, like every story (operator 13/12/2026)")
	var unread: int = CareerOfficeTab.unread_count(session.state)
	_expect(unread >= 2 and hub.header.office_badge.visible, "the OFFICE badge counts invites and unread posts")
	_expect(CareerOfficeTab.last_interview(session.state)["text"] == "Ready for the Pan No-Gi.", "PUSH PRESS BJJ shows the last interview")
	office.post_buttons[0].pressed.emit()
	_expect(CareerOfficeTab.unread_count(session.state) == unread - 1 and bool(session.state.feed[0]["read"]), "✕ on a post marks it read")
	for news_index: int in range(12):
		session.state.post("flo_news", "Competition result %d" % news_index, 80)
	hub.refresh_all()
	await process_frame
	office.post_buttons[-1].grab_focus()
	await process_frame
	_expect(office.inbox_scroll.scroll_vertical > 0, "focus scrolls to the oldest article")
	office.post_buttons[-1].pressed.emit()
	await process_frame
	_expect(office.selected_post == session.state.feed[-1] and office.post_buttons[-1].has_focus(), "opening an older article keeps its row focused")
	var article_visible: bool = false
	for label: Node in office.find_children("*", "Label", true, false):
		if (label as Label).text == str(office.selected_post["text"]) and (label as Label).autowrap_mode == TextServer.AUTOWRAP_WORD_SMART:
			article_visible = true
	_expect(article_visible and office.inbox_scroll.scroll_vertical > 0, "full article appears above the scrolled inbox")
	_expect(_media_frame(office) == "", "a portal's article is plain text, no page artwork (operator 13/12/2026)")
	_expect(CareerOfficeTab.stamp_text(5) == "WEEK 2 · FEB 2026" and CareerOfficeTab.stamp_text(48 + 47) == "WEEK 4 · DEC 2027", "a stamp reads as week, month and year")
	office.post_buttons[0].grab_focus()
	await process_frame
	_expect(office.selected_post == session.state.feed[0] and office.position_label.text.begins_with("%d / " % (office.invite_buttons.size() + 1)), "the reader follows the focused headline and the list says where it is")
	var reader_text: String = ""
	for label: Node in office.reader.find_children("*", "Label", true, false):
		reader_text += (label as Label).text + "|"
	_expect(LocalText.label(CareerOfficeTab.stamp_text(int(office.selected_post["stamp"]))) in reader_text and office.reader.find_children("*", "TextureRect", true, false).is_empty(), "the story shows its date and no picture")
	_expect("READ" in hub.footer_label.text and "SIGN" not in hub.footer_label.text, "on a headline ✕ is prompted as mark as read")
	office.offer_buttons[0].grab_focus()
	await process_frame
	_expect(office.selected_post.is_empty(), "leaving the headlines brings the interview back")
	_expect("SIGN" in hub.footer_label.text, "on an offer ✕ opens or signs")
	var empty_hub: CareerHub = CareerHub.create(CareerSession.start_new(CafProfile.new()))
	empty_hub.session.save_path = session.save_path
	root.add_child(empty_hub)
	empty_hub.session.state.feed.clear()
	empty_hub.session.state.invites.clear()
	empty_hub.switch_tab(3)
	empty_hub.refresh_all()
	var said: bool = false
	for label: Node in empty_hub.tabs[3].find_children("*", "Label", true, false):
		said = said or "No messages yet" in (label as Label).text
	_expect(said, "an empty inbox says when it fills")
	empty_hub.free()
	office.post_buttons[-1].pressed.emit()
	await process_frame
	session.state.post("graciemag", "On the cover of GracieMag.", 600)
	hub.refresh_all()
	await process_frame
	office.post_buttons[0].pressed.emit()
	await process_frame
	_expect(_media_frame(office) == "" and office.post_buttons[0].has_focus(), "a magazine's post opens as plain text too and keeps the row focused")
	session.state.post("mental_models", "Podcast episode", 100)
	hub.refresh_all()
	await process_frame
	office.post_buttons[0].pressed.emit()
	await process_frame
	_expect(_media_frame(office).is_empty(), "an outlet without a frame keeps the plain reader")
	office.invite_buttons[0].pressed.emit()
	_expect(hub.modals[0] is CareerDecisionModal, "✕ on an invite opens the decision card")
	_expect(
		_contains_photo(hub.modals[0], "sponsor-handshake.jpg") and not _contains_photo(hub.modals[0], "modal-phone.jpg"),
		"a sponsor contract shows the handshake, not the phone"
	)
	var podcast: CareerDecisionModal = CareerDecisionModal.create(hub, CareerMedia._podcast(hub.session.state, "push_press", 10, 20))
	_expect(_contains_photo(podcast, "podcast-studio.webp"), "a podcast invite shows the studio")
	podcast.free()
	(hub.modals[0] as CareerDecisionModal)._answer(true)
	_expect(session.state.sponsors.has("fuji_mats"), "accepting signs the sponsor")
	hub.switch_tab(4)
	var ranking: CareerRankingTab = hub.tabs[4] as CareerRankingTab
	_expect(ranking.table_rows.size() == CareerRankingTab.TABLE_ROWS, "the division table lists the top and the athlete")
	_check_season_ranking(session)
	_expect(not CareerRankingTab.award_lines(session).is_empty(), "SEASON AWARDS replaces the real-athlete spotlights")
	hub.queue_free()
	await process_frame


func _test_store() -> void:
	## STORE (operator 02/12/2026): every kit is bought with cash; a deal with
	## the brand cuts the price by the deal level (LVL 1 -25%, LVL 2 -50%, LVL 3 free).
	var items: Array[Dictionary] = CareerStore.items()
	_expect(items.size() == CafRashKits.ids().size() + CafTrunksKits.ids().size(), "every rash guard and shorts kit is on sale")
	for entry: Dictionary in items:
		_expect(int(entry["price"]) > 0 and not CareerCatalog.sponsor(str(entry["brand"])).is_empty(), "%s has a price and a catalog brand" % entry["key"])
		_expect(ResourceLoader.exists(str(entry["thumb"])), "%s has a store picture" % entry["key"])
	_expect(CareerStore.filtered("", "trunks").size() == CafTrunksKits.ids().size(), "TYPE filter: shorts only")
	var by_brand: int = 0
	for brand: String in CareerStore.brands():
		for entry: Dictionary in CareerStore.filtered(brand, ""):
			by_brand += 1
			_expect(str(entry["brand"]) == brand, "BRAND filter keeps only %s" % brand)
	_expect(by_brand == items.size(), "every item is under one BRAND")
	_expect(CareerStore.filtered("albino_and_preto", "trunks").size() == 2, "Albino & Preto: two shorts")
	var tatami_rashguards: Array[Dictionary] = CareerStore.filtered("tatami", "rashguard")
	_expect(tatami_rashguards.size() == 3 and CareerStore.filtered("tatami", "trunks").size() == 3, "Tatami: three rash guards and three shorts")
	for entry: Dictionary in tatami_rashguards:
		_expect(CafRashKits.short_sleeves(str(entry["id"])), "%s exposes the fighter's forearms" % entry["key"])
	var braus_rashguards: Array[Dictionary] = CareerStore.filtered("braus", "rashguard")
	_expect(braus_rashguards.size() == 3 and CareerStore.filtered("braus", "trunks").size() == 3, "Braus: three rash guards and three shorts")
	for entry: Dictionary in braus_rashguards:
		_expect(CafRashKits.short_sleeves(str(entry["id"])), "%s exposes the fighter's forearms" % entry["key"])
	var streetx_rashguards: Array[Dictionary] = CareerStore.filtered("streetx", "rashguard")
	_expect(streetx_rashguards.size() == 3 and CareerStore.filtered("streetx", "trunks").size() == 3, "StreetX: three rash guards and three shorts")
	for entry: Dictionary in streetx_rashguards:
		_expect(CafRashKits.short_sleeves(str(entry["id"])), "%s exposes the fighter's forearms" % entry["key"])
	_expect(CareerStore.filtered("hayabusa", "").is_empty(), "a brand with nothing on sale")
	_expect("levelxblack" not in CareerStore.brands() and CareerCatalog.sponsor("levelxblack").is_empty(), "retired sponsor is out of the catalog and STORE")
	_expect(CareerStore.brands().slice(0, 1) == PackedStringArray(["kingz"]) and "streetx" in CareerStore.brands() and "braus" in CareerStore.brands(), "STORE brands: from the kits, then the store sponsors without kits")
	for brand: String in CareerStore.brands():
		_expect(not CareerCatalog.sponsor(brand).is_empty() and not CareerCatalog.sponsor_logo(brand).is_empty(), "%s is a sponsor with a logo" % brand)
	_expect(CareerStore.cycle(CareerStore.GARMENTS, "", 1) == "rashguard" and CareerStore.cycle(CareerStore.GARMENTS, "trunks", 1) == "", "filters wrap through ALL")
	var session: CareerSession = _session()
	var state: CareerState = session.state
	var slide: Dictionary = CareerStore.item("rashguard/kingz_slide")
	_expect(CareerStore.price(state, slide) == int(slide["price"]), "no deal: full price")
	CareerSponsorship.sign(state, CareerCatalog.sponsor("kingz"), 900)
	_expect(CareerSponsorship.level(state, "kingz") == 1, "a new deal starts at LVL 1")
	_expect(CareerStore.price(state, slide) == roundi(int(slide["price"]) * 0.75), "LVL 1: -25%")
	state.sponsors["kingz"]["level"] = 2
	_expect(CareerStore.price(state, slide) == roundi(int(slide["price"]) * 0.5), "LVL 2: -50%")
	state.sponsors["kingz"]["level"] = 3
	_expect(CareerStore.price(state, slide) == 0 and CareerStore.price_text(state, slide).begins_with("FREE"), "LVL 3: free")
	state.sponsors.erase("kingz")
	state.cash = 100
	_expect(not CareerStore.buy(state, slide) and state.gear_owned.is_empty(), "short of cash: no sale")
	state.cash = 600
	_expect(CareerStore.buy(state, slide) and state.cash == 600 - int(slide["price"]) and CareerStore.owns(state, slide), "buying pays the price")
	_expect(state.feed.is_empty(), "a purchase stays out of the news")
	_expect(not CareerStore.buy(state, slide), "an owned item is not sold twice")
	CareerStore.wear(session.profile, slide)
	_expect(session.profile.rashguard_kit == "kingz_slide" and CareerStore.worn(session.profile, slide), "the bought kit is worn")
	session.profile.trunks_kit = "kingz"
	CareerStore.strip_unowned(state, session.profile)
	_expect(session.profile.trunks_kit == "" and session.profile.rashguard_kit == "kingz_slide", "kits not bought come off the career fighter")
	_expect(CareerState.from_dict(state.to_dict()).gear_owned == state.gear_owned, "owned gear saved")
	# Deal level: LEVEL_UP_MONTHS clean months in a row, a missed call resets the count.
	CareerSponsorship.sign(state, CareerCatalog.sponsor("kingz"), 900)
	for month: int in range(CareerSponsorship.LEVEL_UP_MONTHS):
		CareerSponsorship.close_month(state, CareerWeek.MonthReport.new())
	_expect(CareerSponsorship.level(state, "kingz") == 2, "three clean months: LVL 2")
	state.sponsors["kingz"]["clean_months"] = 2
	state.sponsors["kingz"]["missed"] = 1
	CareerSponsorship.close_month(state, CareerWeek.MonthReport.new())
	_expect(CareerSponsorship.level(state, "kingz") == 2 and int(state.sponsors["kingz"]["clean_months"]) == 0, "a missed call restarts the count")
	state.sponsors["kingz"]["level"] = 3
	state.sponsors["kingz"]["strikes"] = 0
	state.sponsors["kingz"]["months_left"] = 1
	state.invites.clear()
	CareerSponsorship.close_month(state, CareerWeek.MonthReport.new())
	var renewal: Dictionary = {}
	for invite: Dictionary in state.invites:
		if str(invite["id"]).begins_with("renewal_kingz"):
			renewal = invite
	_expect(not state.sponsors.has("kingz") and int(renewal.get("level", 0)) == 3, "the renewal offer keeps the level")
	if not renewal.is_empty():
		CareerMedia.resolve_invite(state, str(renewal["id"]), true)
	_expect(CareerSponsorship.level(state, "kingz") == 3, "renewed at LVL 3")


func _test_store_screen() -> void:
	## STORE tab: header on the shop photo, BRAND / TYPE filters, cards, buy card.
	var session: CareerSession = _session()
	var hub: CareerHub = _hub(session)
	await process_frame
	var index: int = CareerHeader.TABS.find("STORE")
	hub.switch_tab(index)
	var store: CareerStoreTab = hub.tabs[index] as CareerStoreTab
	_expect(_contains_photo(store, CareerStoreTab.PHOTO), "the STORE header uses the shop photo")
	_expect(store.cards.size() == mini(CareerStore.items().size(), CareerStoreTab.PAGE_SIZE), "a page of cards")
	_expect(store.cards[0].has_focus(), "the first card takes the cursor")
	store.type_button.pressed.emit()
	var rashguard_ids: PackedStringArray = CafRashKits.ids()
	_expect(store.type_filter == "rashguard" and store.cards.size() == mini(rashguard_ids.size(), CareerStoreTab.PAGE_SIZE), "TYPE filter shows a page of rash guards")
	if rashguard_ids.size() > CareerStoreTab.PAGE_SIZE:
		store.month_step(1)
		_expect(store.page == 1 and store.cards[0].get_meta("key") == "rashguard/" + rashguard_ids[CareerStoreTab.PAGE_SIZE], "TYPE filter reaches the next page of rash guards")
	store.type_button.pressed.emit()
	store.type_button.pressed.emit()
	_expect(store.type_filter == "" and store.cards.size() == mini(CareerStore.items().size(), CareerStoreTab.PAGE_SIZE), "TYPE back to ALL")
	store.brand_button.pressed.emit()
	_expect(store.brand_filter == CareerStore.brands()[0], "BRAND filter: the first brand")
	for step: int in range(CareerStore.brands().size()):
		var brand: String = store.brand_filter
		_expect(store.cards.size() == mini(CareerStore.filtered(brand, "").size(), CareerStoreTab.PAGE_SIZE), "BRAND %s shows its kits" % brand)
		store.brand_button.pressed.emit()
	_expect(store.brand_filter == "", "BRAND wraps back to ALL")
	store.cards[0].pressed.emit()
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerStoreModal, "✕ on a card opens the purchase card")
	var first: Dictionary = (hub.modals[0] as CareerStoreModal).entry
	(hub.modals[0] as CareerStoreModal)._buy(true)
	await process_frame
	_expect(CareerStore.owns(session.state, first) and CareerStore.worn(session.profile, first), "BUY & WEAR: owned and worn")
	_expect(hub.header.cash_label.text == CareerStyle.money(CareerState.START_CASH - int(first["price"])), "the header shows the cash left")
	store = hub.tabs[index] as CareerStoreTab
	store.cards[0].pressed.emit()
	_expect(hub.modals.is_empty() and not CareerStore.worn(session.profile, first), "✕ on an owned card takes it off")
	hub.queue_free()
	await process_frame


static func _tag_text(tag: Control) -> String:
	var labels: Array[Node] = tag.find_children("*", "Label", true, false) if tag != null else []
	return (labels[0] as Label).text if not labels.is_empty() else ""


func _test_fight_day_flow() -> void:
	CareerTournament.force_field = 8  # this flow plays quarterfinal, semifinal, final
	await _fight_day_flow()
	CareerTournament.force_field = 0


func _fight_day_flow() -> void:
	var session: CareerSession = _session()
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	session.register(rio, "budget")
	session.state.invites.clear()  # an unanswered invite would hold the week
	var hub: CareerHub = _hub(session)
	await process_frame
	# Operator 30/11/2026: "devo ser capaz de realizar o camp, tá indo direto para as lutas".
	_expect("RUN CAMP" in hub.footer_label.text.to_upper() and session.advance_action() == "RUN CAMP", "event week: □ RUN CAMP first, not straight to the bouts")
	hub.advance_or_fight(true)
	await process_frame
	var camp: CareerWeekSim = hub.modals[0] as CareerWeekSim if not hub.modals.is_empty() else null
	_expect(camp != null and camp.camp_only and session.state.week == 1 and CareerWeek.camp_done(session.state), "the camp plays back and the date stays")
	_expect(session.advance_action() == "FIGHT DAY", "after the camp, □ is FIGHT DAY")
	camp._on_continue()
	_expect(camp.continue_button.text == "GO TO THE ARENA", "the camp ends on GO TO THE ARENA")
	camp._on_continue()
	await process_frame
	_expect(hub.fight_day.visible and hub.fight_day.step_button != null, "bracket with STEP ON THE MAT")
	_expect(session.cup != null and session.cup.round_title() == "QUARTERFINAL", "Rio Open bracket")
	hub.fight_day.step_button.grab_focus()
	hub.fight_day.step_button.pressed.emit()
	var first_loading: CareerLoading = hub.loading as CareerLoading
	hub._process(0.5)
	hub.fight_day.step_button.pressed.emit()
	var screens: int = hub.get_children().filter(func(node: Node) -> bool: return node is CareerLoading).size()
	_expect(
		first_loading != null and hub.loading == first_loading and screens == 1 and hub._loading_time >= 0.5,
		"✕ on the loading screen neither restarts the bar nor stacks a second screen"
	)
	_expect(hub.get_viewport().gui_get_focus_owner() == null, "no menu focus (or FocusRing) over the loading screen")
	var arena: GrapplingArena = hub.launch_bout()
	await process_frame
	_expect(arena.ruleset == "ibjjf_open" and arena.red_name == session.cup.next_opponent().name, "arena gets the IBJJF ruleset and the opponent")
	_expect(arena.blue_gym_id == session.state.active_gym_id and not arena.red_gym_id.is_empty(), "the bout receives both athletes' affiliations")
	var blue_style: int = int(HumanAssembler.look_of(arena.fighter_a).clothes.get("uniform_style", -1))
	var red_style: int = int(HumanAssembler.look_of(arena.fighter_b).clothes.get("uniform_style", -1))
	_expect(blue_style >= 0 and red_style >= 0 and blue_style != red_style, "the two fighters wear different standard uniforms (%d, %d)" % [blue_style, red_style])
	_expect(not HumanAssembler.look_of(arena.fighter_a).clothes.has("team_logo"), "the standard uniform carries no gym logo")
	_expect(arena.get_node_or_null("CareerBoutExit") != null, "career exit installed")
	arena.set_physics_process(false)
	arena.bout.result = {"winner": 0, "kind": "submission", "round": 1}
	arena.bout.phase = BoutDirector.Phase.OVER
	arena.caf_points_awarded = 6
	var exit: CareerBoutExit = arena.get_node("CareerBoutExit") as CareerBoutExit
	var back: CareerHub = exit.finish()
	await process_frame
	_expect(back == null, "no career screen between the bout and the warm-up area (operator 13/12/2026)")
	_expect(session.last_summary.won and session.last_summary.skill_points == 6, "summary records the win")
	_expect(session.cup.round_title() == "SEMIFINAL", "advanced in the bracket")
	await process_frame
	var lobby: CareerWarmupLobby = current_scene as CareerWarmupLobby
	_expect(lobby != null, "after a bout he waits in the warm-up area (operator 13/12/2026)")
	if lobby != null:
		_expect(lobby.can_continue() and lobby.rig != null and lobby.way != null, "the lobby has a next bout, a rig and the venue's walkway")
		_expect(lobby.arena == arena and lobby.activity == "walk" and lobby.summary_pending, "he walks off the mat of the arena he fought in")
		var frozen: int = 0
		for kind: String in CareerWarmupLobby.LIVE_CLASSES:
			for node: Node in lobby.arena.find_children("*", kind, true, false):
				frozen += 0 if node.can_process() else 1
		_expect(frozen == 0 and not lobby.arena.find_children("*", "VenueStaff", true, false).is_empty() and "CornerCoaches" in CareerWarmupLobby.LIVE_CLASSES and "ContactShade" in CareerWarmupLobby.LIVE_CLASSES, "staff, coaches, crowd and background bouts keep moving in the warm-up area (operator 13/12/2026)")
		_expect(SoundtrackPlayer.find(self) == null or SoundtrackPlayer.find(self).context != SoundtrackPlayer.CONTEXT_MENU, "no menu music in the warm-up area")
		# Operator 13/12/2026: one walk and one camera, no cut to stretch or to sit; □ stretches the arm
		# and then the neck; △ sits him on the seat, not inside the backrest; L1 opens the bracket.
		var view: Camera3D = lobby._stroll.camera
		_expect(root.get_camera_3d() == view and lobby._stroll.find_children("*", "MeshInstance3D", false, false).is_empty(), "the camera is the walk's and no ring marks the floor (operator 13/12/2026)")
		_expect(lobby._notice_label.text.is_empty() and lobby._notice_label.position.y > 540.0, "no text on top of the screen (operator 13/12/2026)")
		# Operator 13/12/2026: each prompt shows only where the thing is done.
		var way: VenueWalkway = lobby.way
		var mats: Rect2 = WarmupArea.mats_rect(way)
		var seat: Vector3 = lobby._places["chair"]
		_expect(lobby.spot_at(Vector2.ZERO) == null, "on the mat he fought on, no prompt")
		_expect(lobby.spot_at(mats.get_center()).prompt == CareerWarmupLobby.STRETCH_PROMPT, "on the warm-up mats, □ STRETCH")
		_expect(lobby.spot_at(Vector2(seat.x, seat.z)).prompt == CareerWarmupLobby.SIT_PROMPT, "by the free bench, △ SIT")
		_expect(lobby.spot_at(WarmupArea.registrar_mark(way)) == null or lobby.spot_at(WarmupArea.registrar_mark(way)).prompt != CareerWarmupLobby.SIGN_PROMPT_FREE, "the staff of the Absolute has nothing for him before a podium")
		for door: Vector2 in way.exit_marks:
			_expect(lobby.spot_at(door).prompt == CareerWarmupLobby.LEAVE_PROMPT, "at each door, ✕ LEAVE THE EVENT")
		lobby._stroll.stand_on(Vector2.ZERO)  # this bout never left the walk-in's start
		lobby.stretch()
		_expect(lobby.activity == "walk", "□ away from the warm-up mats does nothing (%s in %s)" % [lobby._stroll.ground_point(), mats])
		lobby._stroll.stand_on(mats.get_center())
		var stood: Vector3 = lobby.rig.global_position
		lobby.stretch()
		_expect(lobby.activity == "stretch" and lobby.rig.current_clip() == CareerWarmupLobby.STRETCHES[0] and lobby._stroll.hold, "□ on the warm-up mats stretches the arm where he stands")
		lobby.rig.anim_player.seek(lobby.rig.anim_player.get_animation(CareerWarmupLobby.STRETCHES[0]).length, true)
		lobby._physics_process(0.016)
		_expect(lobby.rig.current_clip() == CareerWarmupLobby.STRETCHES[1], "after the arm he stretches the neck (%s)" % lobby.rig.current_clip())
		_expect(lobby.rig.global_position.distance_to(stood) < 0.01 and root.get_camera_3d() == view, "stretching neither moves him nor changes the camera")
		_expect(lobby.near == null and lobby._stroll.prompt_text.is_empty(), "no prompt while he stretches")
		lobby._cancelled()  # ○
		lobby.sit()
		_expect(lobby.activity == "walk", "△ far from the bench does nothing")
		lobby._stroll.stand_on(Vector2(seat.x, seat.z) + Vector2(0.6, 0.6))
		lobby.sit()
		_expect(lobby.activity == "to_seat", "△ near the bench walks him the last steps")
		for step: int in 600:
			if lobby.activity == "sit":
				break
			lobby._physics_process(1.0 / 60.0)
		_expect(lobby.activity == "sit" and lobby.rig.current_clip() == CareerWarmupLobby.SIT_CLIP and root.get_camera_3d() == view, "he sits on the bench, with the same camera")
		lobby.rig.anim_player.seek(lobby.rig.anim_player.get_animation(CareerWarmupLobby.SIT_CLIP).length, true)
		lobby.rig.advance_pose(0.0)
		var on_bench: Vector3 = WarmupArea.free_bench(lobby.way).affine_inverse() * lobby.rig.get_pelvis_world_position()
		_expect(on_bench.z > 0.0 and on_bench.z < 0.25 and absf(on_bench.x - WarmupArea.SEAT_OFFSET_M) < 0.05, "seated, his pelvis is over the seat and in front of the backrest (%s)" % str(on_bench))
		# Operator 13/12/2026: "quando eu coloco pra ver o bracket meu personagem não deveria congelar".
		lobby.see_bracket()  # L1
		_expect(lobby.bracket_open() and current_scene == lobby and not lobby.find_children("*", "CareerBracketView", true, false).is_empty(), "L1 shows the bracket over the arena, with no career screen")
		_expect(lobby._stroll.is_physics_processing() and lobby.is_physics_processing() and lobby.activity == "sit", "behind the bracket he goes on as he was, not frozen")
		lobby.close_bracket()
		_expect(not lobby.bracket_open() and lobby._stroll.hold, "○ closes it and he is still seated")
		lobby.sit()
		_expect(lobby.activity == "stand_up", "△ again gets him up")
		lobby.rig.anim_player.seek(0.0, true)
		lobby._physics_process(0.016)
		_expect(lobby.activity == "walk" and not lobby._stroll.hold, "on his feet he walks on")
		_expect(lobby.find_children("*", "RichTextLabel", false, false).is_empty(), "no list of commands on the screen (operator 13/12/2026: \"tá sujando a tela\")")
		# Operator 15/12/2026: "se ela é pra aparecer direto pode deixar ela embaixo em todo percurso".
		for place: Vector2 in [Vector2.ZERO, WarmupArea.registrar_mark(way), mats.get_center(), way.exit_marks[0]]:
			lobby._stroll.stand_on(place)
			lobby._process(0.0)
			_expect(lobby._next_prompt.visible and lobby._next_prompt.position.y > 900.0, "R1 NEXT BOUT stays at the bottom wherever he walks (%s)" % place)
		lobby._unhandled_input(_pad_press(JOY_BUTTON_RIGHT_SHOULDER))
		lobby._process(0.0)
		_expect(lobby.bracket_open() and not lobby._next_prompt.visible, "R1 opens the bracket, and the prompt leaves with it")
		lobby._unhandled_input(_pad_press(JOY_BUTTON_RIGHT_SHOULDER))
		lobby._process(0.0)
		_expect(not lobby.bracket_open() and lobby._next_prompt.visible, "R1 again closes it")
		# Operator 13/12/2026: "tá sempre voltando pro menu do career, tem que continuar na arena";
		# "step on the mat, pode por uma animação de loading tipo um spinning".
		lobby.see_bracket()
		lobby.step_on_the_mat()
		_expect(lobby.loading and lobby.find_children("*", "UiSpinner", true, false).size() == 1, "✕ on the bracket shows a spinner while the next arena loads")
		lobby.close_bracket()
		_expect(lobby.bracket_open(), "○ does not close it while loading")
		var next_arena: GrapplingArena = lobby.launch_next_bout()
		await process_frame
		_expect(current_scene == next_arena and next_arena.red_name == session.cup.next_opponent().name and next_arena.get_node_or_null("CareerBoutExit") != null, "then the next bout starts straight away")
		next_arena.queue_free()
	session.record_bout(true, "submission", 6)
	var final_arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	session.setup_arena(final_arena)
	root.add_child(final_arena)
	current_scene = final_arena
	final_arena.set_physics_process(false)
	final_arena.bout.result = {"winner": 0, "kind": "submission", "round": 1}
	final_arena.bout.phase = BoutDirector.Phase.OVER
	var final_exit: CareerBoutExit = CareerBoutExit.install(final_arena, session)
	final_exit.finish()
	await process_frame
	var awards: CareerPodiumCeremony = current_scene as CareerPodiumCeremony
	var stroll: VenueStroll = awards.get_node_or_null("VenueStroll") as VenueStroll if awards != null else null
	_expect(stroll != null and stroll.target.distance_to(VenueWalkway.for_rules(BoutRules.named("ibjjf_open")).podium_mark) < 0.01, "the medallist walks from the mat to the podium first (operator 09/12/2026)")
	if stroll != null:
		var skip: InputEventJoypadButton = InputEventJoypadButton.new()
		skip.button_index = JOY_BUTTON_B
		skip.pressed = true
		stroll._unhandled_input(skip)  # ○ skips the walk
	_expect(awards != null and awards.athletes.size() == 4 and awards.skin == "ibjjf", "gold presents both finalists and both IBJJF bronze medalists in the arena")
	_expect(session.last_summary.event_over and session.last_summary.placement == 1, "three wins: gold")
	if awards != null:
		var stuck: int = 0
		for kind: String in CareerWarmupLobby.LIVE_CLASSES:
			for node: Node in awards.official_arena.find_children("*", kind, true, false):
				stuck += 0 if node.can_process() else 1
		_expect(stuck == 0 and not awards.official_arena.can_process(), "the venue's people keep moving through the podium ceremony (operator 13/12/2026)")
		_expect(awards.official_arena.get_parent() == awards and awards.official_arena.find_child("EventAwardsBanner", true, false) != null, "awards keep the event venue and banner")
		_expect(awards.athletes[0].position.y > 0.15 and awards.athletes[1].position.y > 0.35, "athletes stand on the imported steps")
		var champion: FighterRig = awards.athletes[1]
		var before: float = champion.current_position()
		awards._process(0.25)
		_expect(champion.current_clip() == PostBoutClips.IDLE_CLIP and champion.current_position() > before, "the champion waits in the Idle like the others, no celebration (operator 13/12/2026)")
		_expect(PodiumMedal.worn(champion) == 1 and PodiumMedal.worn(awards.athletes[0]) == 1 and PodiumMedal.worn(awards.athletes[3]) == 1, "every medallist has the medal on the neck (operator 13/12/2026)")
		var referee: Node3D = awards.official_arena.get_node_or_null("Referee") as Node3D
		_expect(referee == null or not referee.visible, "the bout's referee does not stand frozen on the mat (operator 13/12/2026)")
		_expect(awards.official_arena.find_child("PushPressBoard", true, false) != null, "a Push Press BJJ reporter waits by the podium (operator 10/12/2026)")
		awards._finish()
	await process_frame
	# Operator 13/12/2026: after the podium he is loose in the arena, not in the career menu; the
	# others leave the podium, the reporter and the staff of the Absolute are there, and so is a door.
	var gold_lobby: CareerWarmupLobby = current_scene as CareerWarmupLobby
	_expect(gold_lobby != null and gold_lobby.summary_pending and (awards == null or awards.is_queued_for_deletion() or not is_instance_valid(awards)), "after the podium he walks the arena, with no career screen")
	if gold_lobby != null:
		var hall: VenueWalkway = gold_lobby.way
		_expect(gold_lobby._stroll.ground_point().distance_to(hall.podium_mark) < 0.01 and PodiumMedal.worn(gold_lobby.rig) == 1, "he steps off the podium with the medal on")
		_expect(gold_lobby.find_children("*", "FighterRig", false, false).size() == 1, "the other medallists left the podium")
		var press: VenueStaff = gold_lobby.arena.find_child("PushPressReporter", true, false) as VenueStaff
		_expect(press != null and press.can_process(), "the reporter is alive while the arena is stopped")
		var press_spot: CareerWarmupLobby.Spot = gold_lobby.spot_at(PushPressReporter.mark(hall))
		_expect(press_spot != null and press_spot.prompt == PushPressReporter.PROMPT and hall.contains(PushPressReporter.mark(hall)), "by the reporter, ✕ TALK TO PUSH PRESS BJJ")
		_expect(session.absolute_signup_open() and not gold_lobby.can_continue(), "a podium at the IBJJF may enter the Absolute (free)")
		gold_lobby._process(0.0)
		_expect(not gold_lobby._next_prompt.visible, "with no bout left there is no R1 NEXT BOUT")
		for staff_mark: Vector2 in WarmupArea.registrar_marks(hall):
			var desk: CareerWarmupLobby.Spot = gold_lobby.spot_at(staff_mark)
			_expect(hall.contains(staff_mark) and desk != null and desk.prompt == CareerWarmupLobby.SIGN_PROMPT_FREE, "by the staff with the clipboard, in the warm-up area and by the podium, ✕ ENTER THE ABSOLUTE %s" % staff_mark)
		_expect(WarmupArea.podium_registrar_mark(hall).distance_to(hall.podium_mark) < 3.0, "one of them stands by the podium")
		# The interview at the reporter, with the answers round a countdown dial and the Mixamo
		# Talking clips; three questions, each with its own lines (operator 13/12/2026).
		gold_lobby._stroll.stand_on(PushPressReporter.mark(hall))
		gold_lobby._physics_process(0.016)
		gold_lobby._arrived()  # ✕
		var interview: ArenaInterview = gold_lobby.interview
		_expect(interview != null and not gold_lobby._stroll.active, "✕ there starts the interview, with the camera of the walk")
		_expect(interview.rounds.size() == 3 and interview.phase == ArenaInterview.Phase.ASK and press.rigs[0].current_clip() == ArenaInterview.ASK_CLIP and not interview.wheel.visible, "the reporter asks, talking")
		interview._process(ArenaInterview.ASK_SECONDS)
		_expect(interview.phase == ArenaInterview.Phase.CHOOSE and interview.wheel.visible and interview.wheel.options.size() == 2, "two answers round the dial")
		_expect(str(interview.rounds[0]["humble"]) in interview.wheel.notes[0] and str(interview.rounds[0]["callout"]) in interview.wheel.notes[1], "each with the line he would say and what it does")
		interview._process(ArenaInterview.ANSWER_SECONDS * 0.5)
		_expect(is_equal_approx(interview.wheel.share, 0.5) and interview.wheel.selected == 0, "the dial runs out; the humble answer is the one pointed at")
		interview.choose(false)
		_expect(interview.wheel.selected == 1 and interview.wheel.plate_rect(1).position.x > interview.wheel.plate_rect(0).end.x, "→ points at the callout, on the right plate")
		var hype_before: int = session.state.hype
		interview._process(ArenaInterview.ANSWER_SECONDS * 0.5)
		_expect(interview.phase == ArenaInterview.Phase.REPLY and session.last_summary.interview_posted.is_empty(), "time up: the answer pointed at is given; nothing is posted before the last one")
		_expect(gold_lobby.rig.current_clip() == ArenaInterview.ANSWER_CLIP, "the athlete answers, talking")
		interview._process(ArenaInterview.REPLY_SECONDS)
		_expect(interview.phase == ArenaInterview.Phase.ASK and interview.round_index == 1 and str(interview.rounds[1]["question"]) in interview._caption.text, "then the reporter asks the second question")
		for question: int in [1, 2]:
			interview.open_wheel()
			interview.choose(false)
			interview.answer()
			if question == 1:
				interview.next_question()
		_expect(not session.last_summary.interview_posted.is_empty() and session.state.hype > hype_before, "after the third answer the interview is posted, in the tone he took most")
		interview.next_question()
		_expect(gold_lobby.interview == null and gold_lobby.activity == "walk" and not gold_lobby.interview_open(), "the interview over, he walks on and it is not asked again")
		session.last_summary.interview_posted = ""  # the rest of this test answers in the summary
		gold_lobby.spot_at(hall.exit_marks[1]).action.call()
		_expect(gold_lobby.left_event, "✕ at the exit door leaves the event")
	_test_division_medals(session)
	var lines: PackedStringArray = CareerInterviewScript.lines()
	var plain: int = 0
	for line: String in lines:
		plain += 0 if TranslationServer.get_translation_object("pt_BR").get_message(line) != &"" else 1
	var asked: CareerResults.Summary = CareerResults.Summary.new()
	asked.won = true
	asked.method = "submission"
	asked.placement = 1
	_expect(CareerInterviewScript.result_key(asked) == "gold_finish" and "Open X" in CareerInterviewScript.opening(asked, "Open X"), "gold by submission is asked about the finish, with the event's name")
	asked.method = "points"
	_expect(CareerInterviewScript.result_key(asked) == "gold", "gold on points is asked about the final")
	asked.placement = 3
	asked.won = false
	_expect(CareerInterviewScript.result_key(asked) == "medal", "another medal is asked what was missing")
	asked.placement = 0
	_expect(CareerInterviewScript.result_key(asked) == "loss", "a loss is asked what happened")
	var first_talk: Array[Dictionary] = CareerInterviewScript.rounds(asked, "Open X", 0)
	var other_talk: Array[Dictionary] = CareerInterviewScript.rounds(asked, "Open X", 1)
	_expect(first_talk.size() == CareerInterviewScript.ROUNDS and first_talk[1] != other_talk[1], "three questions, and two interviews in a row do not read the same")
	_expect(lines.size() >= 35 and plain == 0, "the interview has at least 35 lines, every one in Portuguese too (%d, %d missing)" % [lines.size(), plain])
	await process_frame
	back = current_scene as CareerHub
	_expect(back != null and back.fight_day.show_summary, "the way out of the arena opens the recorded summary")
	_expect(back.fight_day.interview_buttons.size() == 2, "Push Press BJJ asks in the summary when he did not talk at the arena")
	_expect(_contains_photo(back.fight_day, "cj-post-interview.jpg"), "post-event interview uses the interview photo")
	var hype: int = session.state.hype
	back.fight_day._answer(false)
	_expect(session.state.hype > hype and not session.state.latest_interview.is_empty() and session.state.feed[0]["outlet"] != "push_press", "callout stays in the interview tile")
	_expect(session.state.ibjjf_results.size() == 1, "Open gold counts for the ranking")
	back.fight_day._continue()
	await process_frame
	await process_frame
	back = current_scene as CareerHub
	_expect(back != null and not back.fight_day.visible and back.tabs[0].visible and session.cup == null, "event over: back to CENTRAL")
	_expect(session.state.week == 2 and CareerWeek.assign(session.state, 2, "drill"), "final summary opens the following week with a usable camp")
	session.state.week = 4
	session.state.cash = 5000
	var january_open: CareerCalendar.CareerEvent = CareerCalendar._second_open(session.state.year, 1)
	_expect(session.register(january_open, "budget"), "register for the last weekend of the month")
	session.run_camp()
	session.begin_fight_day()
	session.record_bout(false, "points", 1)
	back.open_fight_day(true)
	back.fight_day._continue()
	await process_frame
	await process_frame
	var lost_lobby: CareerWarmupLobby = current_scene as CareerWarmupLobby
	_expect(lost_lobby != null and not lost_lobby.can_continue(), "a loss leaves only the way out of the warm-up area")
	if lost_lobby != null:
		var way_out: CareerWarmupLobby.Spot = lost_lobby.spot_at(lost_lobby.way.exit_marks[0])
		_expect(way_out != null and way_out.prompt == CareerWarmupLobby.LEAVE_PROMPT, "at an exit door the prompt is his way out")
		way_out.action.call()
	await process_frame
	back = current_scene as CareerHub
	_expect(session.state.month == 2 and session.state.week == 1, "first-round elimination also advances the week")
	_expect(back.modals.size() == 1 and back.modals[0] is CareerMonthReport, "event closing the month opens the financial report")
	back.queue_free()
	await process_frame


func _test_entry_and_title() -> void:
	_expect(TitlePresentation.MENU_ITEMS[TitlePresentation.MENU_CAREER] == "Career mode", "main menu has Career mode")
	var aged: CareerState = CareerState.new()
	_expect(aged.age() == 21, "every career starts at 21 (operator 13/12/2026)")
	aged.year += 2
	_expect(aged.age() == 23, "a year older each season")
	var entry: CareerEntry = CareerEntry.new()
	entry.save_path = SAVE
	entry.profile_path = FIGHTER
	root.add_child(entry)
	await process_frame
	_expect(entry.menu_buttons.size() == 3 and "CONTINUE" in entry.menu_buttons[0].text.to_upper(), "a save offers CONTINUE")
	var original: CafProfile = CafProfile.new()
	original.first_name = "Alex"
	original.skill_points = 7
	original.wins = 19
	original.upgrades["strength"] = 5
	original.save(FIGHTER)
	entry._new_career()
	entry.create_a_fighter.change_row(1)
	entry.create_a_fighter.back()
	_expect(entry.menu_page.visible and CafProfile.load_saved(FIGHTER).archetype_id == original.archetype_id, "cancel discards the build draft")
	entry._new_career()
	var build: CreateAFighter = entry.create_a_fighter
	_expect(build.build_setup and build.selected_row() == "style", "New Career opens the build with a saved CAF")
	_expect(CafEditRows.rows("CAREER BUILD") == PackedStringArray(["style", "body", "continue"]), "build rows: style, body, continue (traits are bought in the career)")
	build.change_row(1)
	_expect(entry.draft.archetype_id == "clinch", "◀ ▶ change the style")
	build.move_cursor(1)
	_expect(build.selected_row() == "body" and not build.change_row(1), "◀ ▶ do not pick weight or height")
	build.move_body(Vector2(15.0, 8.0))
	await process_frame
	await process_frame
	_expect(entry.draft.weight_lbs == 170 and entry.draft.height_cm == 193, "LS: X is weight, Y is height")
	_expect(entry.draft.weight_class().begins_with("Welterweight"), "the division follows the weight")
	_expect(build.build_view.body_pad.active and "WELTERWEIGHT" in build.build_view.division_label.text.to_upper(), "body pad and division readout follow the stick")
	var lowest: float = build.build_view.columns.get_rect().end.y
	for section: String in build.build_view.panels:
		lowest = maxf(lowest, build.build_view.panels[section].get_rect().end.y)
	_expect(lowest <= 990.0, "build stays above the controller prompts (%.0f)" % lowest)
	var mods: Dictionary = entry.draft.build_modifiers()
	_expect(mods["bottom_offense"] == 1 and mods["strength"] == 1 and not mods.has("top_offense"), "weight and height affect the chosen archetype")
	_expect(entry.draft.rating_cap("strength") == int(entry.draft.archetype().rating_caps()["strength"]) + 1, "build affects career ceilings")
	var columns: CafRatingColumns = build.build_view.columns
	_expect(columns.ratings.size() == 13 and columns.caps.size() == 13, "13 rating columns with their caps")
	var strength_gain: int = int(columns.ratings["strength"]) - int(columns.neutral["strength"])
	_expect(strength_gain > 0 and columns.point_color(int(columns.neutral["strength"]), "strength") == CafRatingColumns.GAIN, "body gain is drawn green")
	_expect(columns.point_color(0, "strength") == CafRatingColumns.LEVEL, "starting level is drawn yellow")
	_expect(build.build_view.overall_label.text == str(entry.draft.overall()) and entry.draft.skill_points == 0, "OVERALL comes from the new build, with no SP")
	_expect(CafProfile.load_saved(FIGHTER).height_cm == original.height_cm, "draft leaves saved career untouched")
	_expect(build.build_view.plan_text.text == GamePlan.summary("clinch"), "GAME PLAN says how the style fights")
	_expect(build.build_view.natural_row.get_child_count() == FighterTraits.naturals("clinch").size() and CareerIcons.has("trait_pummeler"), "the natural traits show with their icons")
	build.move_cursor(1)
	_expect(build.selected_row() == "continue", "BODY goes straight to CONTINUE")
	build.activate_row()
	_expect(entry.origin_page.visible and entry.origin_buttons.size() == 12, "origin gym select lists the 12 teams")
	_expect((entry.origin_buttons[CareerCatalog.ORIGIN_GYM] as Button).has_focus(), "the cursor starts on the default team")
	(entry.origin_buttons["10th_planet"] as Button).pressed.emit()
	_expect(entry.origin_gym_id == "10th_planet" and entry.start_button.has_focus() and "10TH PLANET" in entry.start_button.text.to_upper(), "✕ picks the team and moves to START CAREER")
	var hub: CareerHub = entry.start_career()
	await process_frame
	hub.queue_free()
	await process_frame
	var continued: CareerSession = CareerSession.continue_saved(SAVE, FIGHTER)
	_expect(continued.profile.traits.is_empty() and continued.profile.build_attributes().traits.is_empty(), "a new career starts with no traits")
	_expect(continued.profile.height_cm == 193 and continued.profile.career_build, "Continue restores confirmed build")
	_expect(continued.state.origin_gym_id == "10th_planet" and continued.state.active_gym_id == "10th_planet", "the career starts at the picked team")
	_expect(continued.profile.first_name == "Alex" and continued.profile.archetype_id == "clinch", "identity and style survive confirmation")
	_expect(continued != null and continued.state.week >= 1, "CONTINUE reloads the career")
	DirAccess.remove_absolute(ProjectSettings.globalize_path(SAVE))
	DirAccess.remove_absolute(ProjectSettings.globalize_path(FIGHTER))


func _test_first_career_build() -> void:
	var entry: CareerEntry = CareerEntry.new()
	entry.save_path = SAVE
	entry.profile_path = FIGHTER
	root.add_child(entry)
	entry._new_career()
	_expect(not entry.create_a_fighter.build_setup, "first career opens the identity editor")
	entry.create_a_fighter.first_name_edit.text = "Sam"
	entry.create_a_fighter.close(true)
	_expect(entry.create_a_fighter.build_setup and entry.draft.first_name == "Sam", "saving initial identity opens the build")
	entry.create_a_fighter.change_row(1)
	entry.create_a_fighter.back()
	_expect(not CafProfile.load_saved(FIGHTER).career_build, "cancelling keeps the identity without committing a build")
	entry.queue_free()
	await process_frame
	DirAccess.remove_absolute(ProjectSettings.globalize_path(FIGHTER))


func _test_capture_regressions() -> void:
	## Seen in the Windows captures of 29/11/2026.
	var state: CareerState = CareerState.new_career()
	state.active_gym_id = "checkmat"
	_expect(CareerWeek.fixed_cost(state) == CareerCatalog.LIVING_COST + 500, "HUB fixed cost: living and the gym")
	_expect("$3,000" in str(CareerMedia.sponsor_offer(state, "gatorade")["desc"]), "sponsor offer money has a thousands separator")
	_expect(CareerWeek.forecast_net(CareerWeek.month_forecast(state)) == -CareerWeek.fixed_cost(state), "no income without classes or a sponsor")
	var plate: Control = CareerStyle.logo(CareerCatalog.sponsor_logo("streetx"), Vector2(100, 40))
	_expect(plate is PanelContainer, "the dark StreetX mark gets a light plate")
	plate.free()
	var jocko: Dictionary = CareerCatalog.sponsor("jocko_fuel")
	_expect(int(jocko.get("tier", 0)) == 3 and CareerCatalog.is_dark_logo(CareerCatalog.sponsor_logo("jocko_fuel")), "Jocko Fuel is a Tier 3 sponsor with a dark logo plate")
	var jocko_mark: Control = CareerStyle.sponsor_mark("jocko_fuel", Vector2(120, 48))
	_expect(jocko_mark is PanelContainer, "Jocko Fuel sponsor mark renders on a light plate")
	jocko_mark.free()
	var path: String = CareerCatalog.gym_logo("atos_hq")
	_expect(CareerStyle.cached_texture(path) == CareerStyle.cached_texture(path), "logos are cached between screen rebuilds")
	var session: CareerSession = _session()
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	session.register(rio, "budget")
	session.state.week = 2
	_expect(session.next_registered() == null, "a past registration is not the NEXT EVENT")


func _test_icons_and_type() -> void:
	## Operator 29/11/2026: "ajuste também badges e logos geradas genericamente",
	## "ajuste ... fontes".
	for icon: String in ["act_drill", "act_sparring", "act_private_class", "act_referee", "act_seminar", "act_recovery", "act_podcast", "act_instructional", "act_teaching", "medal_gold", "medal_silver", "medal_bronze", "badge_creonte", "local_gym", "icon_offer", "icon_invite", "icon_contract", "icon_money"]:
		_expect(CareerIcons.has(icon), "icon file exists: " + icon)
	var texture: Texture2D = CareerIcons.texture("act_drill", 54.0)
	_expect(texture != null and texture.get_width() == 54, "icons are rasterized at the shown size")
	_expect(CareerIcons.texture("act_drill", 54.0) == texture, "rasterized icons are cached")
	_expect(CareerIcons.texture("no_such_icon", 32.0) == null, "missing icon: null, the caller falls back")
	_expect(CareerIcons.medal(1) == "medal_gold" and CareerIcons.medal(2) == "medal_silver" and CareerIcons.medal(7) == "medal_bronze", "medal by placement")
	var drill_icon: CareerBadge = CareerBadge.icon("drill", 54.0)
	_expect(drill_icon.shape == CareerBadge.Shape.PICTURE, "action icons are pictures, not lettered squares")
	drill_icon.free()
	var fallback_icon: CareerBadge = CareerBadge.icon("unknown_action", 54.0)
	_expect(fallback_icon.shape == CareerBadge.Shape.ICON, "unknown action falls back to the drawn square")
	fallback_icon.free()
	var medal: CareerBadge = CareerBadge.medal(1, 30.0)
	_expect(medal.shape == CareerBadge.Shape.PICTURE, "medals are pictures")
	medal.free()
	var gym_crest: CareerBadge = CareerBadge.crest("local_gym", "NA", Color.GRAY, 84.0)
	_expect(gym_crest.shape == CareerBadge.Shape.PICTURE, "neighbourhood gym has a crest")
	gym_crest.free()
	var fallback_crest: CareerBadge = CareerBadge.crest("sponsor_none", "XX", Color.GRAY, 84.0)
	_expect(fallback_crest.shape == CareerBadge.Shape.SHIELD, "crest falls back to the shield")
	fallback_crest.free()
	_expect(CareerBadge.picture_of("no_such_icon", 32.0) == null, "picture_of: null without a file")
	_expect(CareerStyle.readable(14) == CareerStyle.SMALLEST_PX and CareerStyle.readable(18) == 21, "small type grows")
	_expect(CareerStyle.readable(30) == 30, "titles keep their size")
	var small_label: Label = CareerStyle.label("X", 15)
	_expect(small_label.get_theme_font_size("font_size") >= CareerStyle.SMALLEST_PX, "no career label under the smallest size")
	small_label.free()


func _test_forecast_and_week_total() -> void:
	var session: CareerSession = _session()
	var state: CareerState = session.state
	state.sponsors = {"streetx": {"id": "streetx", "progress": 0}}
	state.instructionals_owned.append({"title": "Test", "monthly": 420})
	var cash: int = state.cash
	var report: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_expect(state.cash == cash and state.month == 1, "the forecast does not touch the state")
	_expect(int(report.income["STREETX"]) == 600 and int(report.income["INSTRUCTIONAL ROYALTIES"]) == 420, "forecast income: sponsors and royalties")
	_expect(int(report.expenses["LIVING COST"]) == CareerCatalog.LIVING_COST and report.expenses.has("GYM FEE"), "forecast expenses: living and gym")
	_expect(CareerWeek.forecast_net(report) == 1020 - CareerWeek.fixed_cost(state), "forecast uses only income the athlete actually has")
	_expect(CareerTrainingTab.week_total(state).energy == 0, "empty week: nothing planned")
	state.slots = PackedStringArray(["drill", "", "", "", "referee"])
	var total: CareerWeek.Delta = CareerTrainingTab.week_total(state)
	_expect(total.cash == 40 and total.energy == -50 and total.fatigue == 30, "week total sums the planned blocks")


func _test_screen_polish() -> void:
	## Layout fixes seen in the Windows captures (29/11/2026).
	var session: CareerSession = _session()
	session.state.invites.append(CareerMedia.sponsor_offer(session.state, "gatorade"))
	var hub: CareerHub = _hub(session)
	await process_frame
	session.state.active_gym_id = "checkmat"
	var rio_trip: CareerTravelModal = CareerTravelModal.create(hub, CareerCalendar._ibjjf_open(2026, 1))
	_expect(rio_trip.options.size() == 2, "Rio Open offers both travel packages from Checkmat HQ")
	rio_trip.free()
	var anaheim_trip: CareerTravelModal = CareerTravelModal.create(hub, CareerCalendar._grand_slam(2026, 12))
	_expect(anaheim_trip.options.size() == 1, "Anaheim shows local entry from Checkmat HQ")
	anaheim_trip.free()
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.ensure(self)
	_expect(soundtrack.card_compact and is_equal_approx(soundtrack.card_origin.y, CareerHub.NOW_PLAYING_ORIGIN.y), "now-playing card docked in the header row")
	_expect(soundtrack.card_origin.x + CareerHub.NOW_PLAYING_WIDTH <= CareerStyle.WIDTH - CareerStyle.MARGIN_X, "docked card inside the safe margin")
	var row: Dictionary = {"title": "Song", "artist": "Band"}
	_expect(SoundtrackPlayer.title_text(row, true) == "♪  Song — Band", "the card keeps the track's own case")
	hub.switch_tab(CareerHeader.OFFICE_TAB)
	var office: CareerOfficeTab = hub.tabs[CareerHeader.OFFICE_TAB] as CareerOfficeTab
	session.state.sponsors = {"tatami": {"id": "tatami", "monthly": 300, "progress": 0}}
	office.offer_buttons[-2].pressed.emit()
	_expect(hub.modals[0] is CareerPartnersModal and "$300" in CareerPartnersModal.deal_terms(CareerCatalog.sponsor("tatami"), session.state.sponsors["tatami"]), "partnership panel uses the signed rate")
	hub.modals[0].close()
	for index: int in range(7):  # newest first: one loss, then six wins, two of them measured
		var logged: Dictionary = {"event": "Open", "won": index > 0, "opponent": str(index), "method": "submission" if index > 4 else "points", "cash": 50, "sp": 3, "placement": 1 if index == 1 else 0, "date": "2026"}
		if index < 2:
			logged.merge({"org": "IBJJF", "actions": {RouteTags.SWEEP: 2 + index}, "conceded": {RouteTags.SWEEP: 1}})
		session.state.bout_results.append(logged)
	var numbers: CareerRecordStats = CareerRecordStats.of(session.state.bout_results)
	_expect(numbers.bouts == 7 and numbers.wins == 6 and numbers.losses() == 1 and is_equal_approx(numbers.win_rate(), 6.0 / 7.0), "the record counts wins and losses")
	_expect(numbers.streak == -1 and numbers.best_streak == 6, "the streak is the run now, and the best is the longest winning run: %d, %d" % [numbers.streak, numbers.best_streak])
	_expect(int(numbers.win_methods["submission"]) == 2 and int(numbers.loss_methods["points"]) == 1 and is_equal_approx(numbers.finish_rate(), 2.0 / 6.0), "methods are split between wins and losses")
	_expect(numbers.medals[0] == 1 and numbers.cash == 350 and numbers.skill_points == 21, "medals, purses and SP add up")
	_expect(numbers.form.size() == 7 and not numbers.form[0] and numbers.form[1], "the form is newest first")
	_expect(numbers.by_org == {"IBJJF": [1, 2]} and numbers.measured == 2, "bouts saved before the tally count for neither the organisations nor the averages")
	_expect(is_equal_approx(numbers.average(RouteTags.SWEEP), 2.5) and is_equal_approx(numbers.average(RouteTags.SWEEP, true), 1.0) and is_zero_approx(numbers.average(RouteTags.PASS)), "a bout's average, his and the rival's")
	_expect(CareerRecordStats.of([]).win_rate() == 0.0 and CareerRecordStats.of([]).average(RouteTags.PASS) == 0.0, "an empty record divides by nothing")
	_expect(CareerRecordModal.streak_text(3) == "W3" and CareerRecordModal.streak_text(-2) == "L2" and CareerRecordModal.streak_text(0) == "–", "streaks read W3, L2 and a dash")
	_expect(CareerRecordModal.bout_cells(session.state.bout_results[1])[3] == "WIN" and CareerRecordModal.bout_cells(session.state.bout_results[1])[5] == "#1" and CareerRecordModal.bout_cells(session.state.bout_results[0])[5] == "–", "a bout's line names the result and the place")
	office.offer_buttons[-1].pressed.emit()
	var record: CareerRecordModal = hub.modals[0] as CareerRecordModal
	await process_frame
	_expect(record.bout_rows.size() == 7 and record.bout_rows[0].has_focus(), "the record lists every bout and the D-pad starts on the newest")
	_expect(record.bout_rows[0].find_valid_focus_neighbor(SIDE_BOTTOM) == record.bout_rows[1], "the D-pad walks the bouts")
	record.close()
	var tallied: BoutStats = BoutStats.new()
	tallied.completed(0, RouteTags.SWEEP, "")
	tallied.completed(0, RouteTags.SWEEP, "")
	_expect(int(tallied.tally(0)[RouteTags.SWEEP]) == 2 and int(tallied.tally(1)[RouteTags.SWEEP]) == 0 and tallied.tally(0).has(BoutStats.SUBMISSIONS_TRIED), "a bout's tally names the actions of the record")
	var central: CareerCentralTab = hub.tabs[0] as CareerCentralTab
	_expect(central.shown_event() != null, "CENTRAL always shows a next event")
	_expect(CareerCentralTab.event_tier(CareerCalendar.events_in(2026, 2)[0]) == "4★ GRAND SLAM", "Grand Slam tag")
	var event: CareerCalendar.CareerEvent = CareerCalendar.events_in(2026, 3)[0]
	_expect(event.city.to_upper() in CareerCalendarTab.event_line(event), "calendar card names the city")
	hub.queue_free()
	await process_frame
	_expect(not soundtrack.card_compact and is_equal_approx(soundtrack.card_origin.y, SoundtrackPlayer.CARD_TOP), "leaving the career restores the full card")
	_expect(CareerBracketView.box_height(4, 760.0) == CareerBracketView.BOX_HEIGHT and CareerBracketView.box_height(8, 760.0) < CareerBracketView.BOX_HEIGHT, "bracket boxes shrink only for a 16-man first round")
	var slam: CareerCalendar.CareerEvent = CareerCalendar.events_in(2026, 9)[0]
	var slam_mark: Control = CareerStyle.event_mark(slam, Vector2(100.0, 100.0))
	_expect(slam_mark != null and CareerCalendar.art_path(slam).ends_with("ibjjf_pans.png"), "Pan uses its own banner")
	slam_mark.free()
	_expect(BroadcastStyle.venue_photo("ufc_bjj_opens") == BroadcastStyle.OPENS_PHOTO, "UFC BJJ Opens has the print of its venue behind it")


func _test_competition_wear() -> void:
	## Operator 30/11/2026: "lutar um campeonato gasta energia também ... o atleta
	## tem que escolher qual vai lutar, seja por desgaste físico, falta de dinheiro".
	var session: CareerSession = _session()
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	session.state.slots = PackedStringArray(["drill", "", "", "", "sparring"])
	_expect(session.register(rio, "budget") and session.state.cash == CareerState.START_CASH - rio.fee - CareerSession.BUDGET_TRAVEL, "Rio charges entry and budget travel")
	_expect(session.state.slots[4] == "sparring", "registering keeps the fifth camp block")
	_expect(CareerWeek.assign(session.state, 1, "rest"), "a recovery block can be planned alongside the event")
	var schedule: Array[Dictionary] = CareerWeekSim.Snapshot.plan(session.state)
	_expect(schedule.size() == 6 and schedule[4]["id"] == "sparring" and schedule[5]["id"] == "event", "competition appears after the five camp entries")
	_expect(CareerWeek.planned_energy(session.state) == 15, "three activities and the event reserve their actual energy")
	session.state.hype = 1500
	session.state.bookings["instructional"] = session.state.stamp() + 1
	_expect(CareerWeek.assign(session.state, 0, "instructional"), "event allows a full five-block activity")
	var full_week: Array[Dictionary] = CareerWeekSim.Snapshot.plan(session.state)
	_expect(full_week.size() == 2 and full_week[1]["id"] == "event", "instructional and event each appear once")
	session.state.slots = PackedStringArray(["drill", "rest", "", "", "sparring"])
	var points: int = session.profile.skill_points
	session.run_camp()
	var after_camp: int = session.profile.skill_points
	_expect(after_camp == points + 2 and session.state.week == 1, "the camp trains before the bouts, same week")
	_expect(CareerWeek.planned_energy(session.state) == session.state.weekly_energy and session.state.weekly_energy == 15, "after the camp the header shows what is left, not the blocks twice")
	_expect(not CareerWeek.block_reason(session.state, 1, CareerCatalog.action("drill")).is_empty(), "the plan is locked once the camp ran")
	var fatigue: int = session.state.monthly_fatigue
	var cup: CareerTournament = session.begin_fight_day()
	CareerResults.apply_bout(session.state, rio, cup, true, "decision", 3, "Opponent")
	_expect(session.state.monthly_fatigue == fatigue + CareerWeek.BOUT_FATIGUE, "each bout adds fatigue for the month")
	session.advance_week()
	_expect(session.state.week == 2 and session.profile.skill_points == after_camp, "advancing the event week does not run the camp twice")
	var old: CareerSession = _session()
	old.state.week = 4
	old.state.month = 12
	old.state.camp_stamp = old.state.stamp()
	var completed: CareerCalendar.CareerEvent = CareerCalendar.events_in_week(old.state.year, 12, 4)[0]
	old.state.fought_events.append(completed.id)
	old.save()
	var resumed: CareerSession = CareerSession.continue_saved(SAVE, FIGHTER)
	_expect(resumed.state.year == 2027 and resumed.state.month == 1 and resumed.state.week == 1 and resumed.last_report != null, "a completed event save rolls through year-end on load")
	_expect(resumed.finish_event_week() == null and resumed.state.week == 1, "reopening a completed week cannot advance twice")
	var busy: CareerSession = _session()
	busy.state.cash = 5000
	var pair: Array[CareerCalendar.CareerEvent] = []
	for month: int in range(1, 13):
		var by_week: Dictionary = {}
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month):
			if busy.register_block_reason(event).is_empty():
				if by_week.has(event.week) and pair.is_empty():
					pair = [by_week[event.week], event]
				by_week[event.week] = event
	if not pair.is_empty():
		_expect(busy.register(pair[0], "budget") and busy.register_block_reason(pair[1]) == "ANOTHER EVENT THAT WEEK", "one event per week: the athlete picks one")


func _test_division_medals(session: CareerSession) -> void:
	## Operator 15/12/2026: "na ibjjf todos que participam do absoluto já tem uma medalha".
	var was: String = session.event_id
	var placed: int = session.division_placement
	var division: String = session.division_event_id()
	_expect(session.division_medal_of(3) == 0, "nobody wears a second medal in the division itself")
	session.event_id = CareerCalendar.ABSOLUTE_PREFIX + division
	session.division_placement = 2
	_expect(session.division_medal_of(0) == 2, "the player brings the medal he won")
	for entrant: int in range(1, 9):
		var medal: int = session.division_medal_of(entrant)
		_expect(medal in [1, 2, 3] and medal == session.division_medal_of(entrant), "athlete %d of the IBJJF Absolute has his division's medal (%d)" % [entrant, medal])
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(session.state.year, 3) + CareerCalendar.events_in(session.state.year, 6):
		if event.absolute_kind() != "signup":
			continue
		session.event_id = CareerCalendar.ABSOLUTE_PREFIX + event.id
		_expect(session.division_medal_of(1) == 0, "the Absolute entered with the registration takes athletes with no medal (%s)" % event.id)
		break
	session.event_id = was
	session.division_placement = placed


func _pad_press(button: JoyButton) -> InputEventJoypadButton:
	var event: InputEventJoypadButton = InputEventJoypadButton.new()
	event.button_index = button
	event.pressed = true
	return event
