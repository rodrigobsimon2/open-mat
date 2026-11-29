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
	_test_actions()
	_test_month_close()
	_test_stamina_ceiling()
	_test_calendar()
	_test_registration()
	_test_loyalty()
	_test_tournament()
	_test_results()
	_test_media()
	_test_save_roundtrip()
	_test_capture_regressions()
	_test_icons_and_type()
	_test_forecast_and_week_total()
	await _test_screen_polish()
	await _test_hub_screens()
	await _test_fight_day_flow()
	await _test_entry_and_title()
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


func _test_new_career() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(state.year == 2026 and state.month == 1 and state.week == 1, "career starts 2026 M01 W1")
	_expect(state.cash == 600 and state.is_free_agent(), "$600, Free Agent")
	_expect(state.active_gym_id == "local_gym" and state.origin_gym_id == "local_gym", "starts at the neighborhood academy")
	_expect(state.adcc_year(), "2026 is an ADCC Worlds year")
	_expect(state.date_text() == "2026 · M01 W1", "header date format")


func _test_actions() -> void:
	var state: CareerState = CareerState.new_career()
	var drill: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.action("drill"))
	_expect(drill.energy == -25 and drill.fatigue == 12 and drill.sp == 2, "drill: -25 EN, +12 FAT, +2 SP")
	state.active_gym_id = "10th_planet"
	_expect(CareerWeek.preview(state, CareerCatalog.action("drill")).sp == 3, "10th Planet +30% submission drills")
	_expect(CareerWeek.preview(state, CareerCatalog.action("private_class")).cash == 120, "private class pays $120")
	_expect(CareerWeek.block_reason(state, 0, CareerCatalog.action("referee")) == "WEEKEND ONLY (SLOT 3)", "refereeing is a weekend job")
	_expect(CareerWeek.block_reason(state, 0, CareerCatalog.action("seminar")) == "NEEDS 500 HYPE", "seminars need 500 hype")
	_expect(CareerWeek.assign(state, 0, "sparring") and CareerWeek.assign(state, 1, "sparring"), "two sparring blocks fit")
	_expect(not CareerWeek.assign(state, 2, "sparring"), "a third one runs out of energy (100 - 70 - 35 < 0)")
	_expect(CareerWeek.assign(state, 2, "rest") and CareerWeek.slots_full(state), "rest fills slot 3")
	var profile: CafProfile = CafProfile.new()
	var before: int = profile.skill_points
	CareerWeek.run_week(state, profile)
	_expect(profile.skill_points == before + 6 and state.monthly_fatigue == 29, "the week banks SP in the fighter and adds fatigue")
	var instructional: CareerState = CareerState.new_career()
	instructional.hype = 2000
	_expect(CareerWeek.assign(instructional, 1, "instructional") and instructional.slots[0] == "instructional" and instructional.slots[2] == "instructional", "an instructional takes all 3 blocks")
	CareerWeek.run_week(instructional, null)
	_expect(instructional.instructionals_owned.size() == 1, "recording one gives one course")


func _test_month_close() -> void:
	var state: CareerState = CareerState.new_career()
	state.monthly_fatigue = 80
	var report: CareerWeek.MonthReport = null
	for week: int in range(4):
		report = CareerWeek.advance_week(state, null)
	_expect(report != null and state.month == 2 and state.week == 1, "week 4 closes the month")
	_expect(int(report.expenses["LIVING COST"]) == CareerCatalog.LIVING_COST and int(report.expenses["GYM FEE"]) == 100, "living cost and gym fee debited")
	_expect(state.cash == 600 - CareerCatalog.LIVING_COST - 100 and state.debt == 350, "negative balance becomes debt")
	_expect(CareerWeek.in_debt(state), "in debt")
	_expect(report.fatigue_carried == 20 and state.monthly_fatigue == 20, "fatigue above 60 carries over")
	var teacher: CareerState = CareerState.new_career()
	CareerLoyalty.teach(teacher, true)
	_expect(CareerWeek.locked_slot(teacher) == 0 and teacher.slots[0] == CareerWeek.TEACHING_MARK, "teaching locks slot 1")
	_expect(not CareerWeek.block_reason(teacher, 0, CareerCatalog.action("drill")).is_empty(), "slot 1 refuses actions while teaching")
	var teacher_report: CareerWeek.MonthReport = CareerWeek.close_month(teacher, null)
	_expect(not teacher_report.expenses.has("GYM FEE"), "teaching waives the gym fee")
	var season: CareerState = CareerState.new_career()
	season.month = 12
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 7, "event": "W"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "P"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "B"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "E"})
	var close: CareerWeek.MonthReport = CareerWeek.close_month(season, null)
	_expect(close.ranking_position == 1 and close.season_prize == 20000, "Worlds + 3 Grand Slam golds: ranking #1 pays $20,000 at month 12")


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
	_expect(_find(march, "UFC BJJ") != null, "monthly UFC BJJ Open")
	var euros: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 2), "IBJJF")
	_expect(euros.name == "IBJJF EUROPEAN NO-GI" and euros.stars == 4 and euros.stream == "flograppling", "Euros in month 2 (4 stars, Flo)")
	var worlds: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 12), "IBJJF")
	_expect(worlds.stars == 7 and worlds.bracket_size == 16, "Worlds in month 12 (7 stars, 16-man)")
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month) + CareerCalendar.events_in(2027, month):
			_expect(event.org in CareerCalendar.ENABLED_ORGS, "only IBJJF and UFC BJJ on the calendar: %s" % event.name)
	_expect(CareerCalendar._adcc(2026, 8) != null and CareerCalendar._card(2026, 3, "ONE").org == "ONE", "ADCC and ONE builders kept for later")
	_expect(CareerCalendar.art_path(open).ends_with("ibjjf_open.png") and CareerCalendar.art_path(euros).ends_with("ibjjf_euros.png"), "IBJJF events carry the operator's banners")
	_expect(CareerCalendar.art_path(worlds).ends_with("ibjjf_worlds.png") and CareerCalendar.art_path(_find(march, "UFC BJJ")).is_empty(), "Worlds banner; none for UFC BJJ")
	for month: int in CareerCalendar.GRAND_SLAM_ART:
		_expect(ResourceLoader.exists(CareerCalendar.EVENT_ART_DIR + str(CareerCalendar.GRAND_SLAM_ART[month]) + ".png"), "banner imported for month %d" % month)
	_expect(CareerCalendar.event_by_id(open.id).name == open.name, "events rebuild from their id")


func _test_registration() -> void:
	var session: CareerSession = _session()
	var march: Array[CareerCalendar.CareerEvent] = CareerCalendar.events_in(2026, 3)
	var away: CareerCalendar.CareerEvent = _find(march, "UFC BJJ")
	_expect(session.register_block_reason(away) == "", "UFC BJJ Open is open to a Free Agent")
	_expect(session.register(away, "budget") and session.state.cash == 600 - away.fee - 180, "fee + $180 bus paid")
	_expect(session.register_block_reason(away) == "REGISTERED", "registered once")
	_expect(session.register_block_reason(CareerCalendar._card(2026, 3, "ONE")) == "RULESET IN DEVELOPMENT", "a ONE card would not be playable")
	var ufc_card: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 4), "UFC BJJ")
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 4):
		if event.invite_only:
			ufc_card = event
	_expect(session.register_block_reason(ufc_card) == "INVITE ONLY", "UFC BJJ card is invite only")
	session.state.active_contract = CareerMedia.UFC_OFFER.duplicate()
	_expect(session.register_block_reason(ufc_card) == "", "under UFC BJJ contract the card opens")
	_expect(session.register_block_reason(CareerCalendar._adcc(2026, 8)) == "RULESET IN DEVELOPMENT", "ADCC would not be playable")
	session.state.active_contract = {}
	session.state.cash = -50
	_expect(session.register_block_reason(_find(CareerCalendar.events_in(2026, 5), "IBJJF")) == "CLEAR YOUR DEBT FIRST", "debt blocks entries")
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	_expect(rio.local(), "the Rio Open is local")
	session.state.cash = 600
	_expect(session.register(rio, "pro") and str(session.state.registrations[rio.id]) == "local", "local events cost no travel")
	_expect(session.fight_event() != null and session.fight_event().id == rio.id, "week 1: fight day for the Rio Open")


func _test_loyalty() -> void:
	var state: CareerState = CareerState.new_career()
	state.hype = 5000
	state.months_at_current_gym = 7
	_expect(not CareerLoyalty.would_trigger_creonte(state, "checkmat"), "leaving the origin after 6+ months is natural")
	_expect(not CareerLoyalty.switch_gym(state, "checkmat") and not state.creonte_flag, "first switch: no tag")
	state.months_at_current_gym = 3
	_expect(CareerLoyalty.would_trigger_creonte(state, "atos_hq"), "leaving before 12 months tags")
	_expect(CareerLoyalty.switch_gym(state, "atos_hq") and state.creonte_flag, "the move tags the athlete Creonte")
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
	_expect(CareerLoyalty.switch_block_reason(low, "new_wave") == "NEEDS 1500 HYPE", "big teams need hype")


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
	var ufc: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 3), "UFC BJJ")
	var cup: CareerTournament = CareerTournament.create(ufc, 60, "NA")
	var summary: CareerResults.Summary = CareerResults.apply_bout(state, ufc, cup, true, "submission", 6, "Ryan Cole")
	_expect(summary.net() == 600 and state.cash == 1200, "UFC BJJ Open: show + win purse")
	_expect(summary.hype == 150 and state.season_subs == 1, "submission win hype")
	_expect(not state.feed.is_empty() and "Ryan Cole" in str(state.feed[0]["text"]), "headline posted to the MatFeed")
	var slam: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 9), "IBJJF")
	var slam_cup: CareerTournament = CareerTournament.create(slam, 70, "NA")
	for index: int in range(3):
		summary = CareerResults.apply_bout(state, slam, slam_cup, true, "points", 5, "X")
	_expect(summary.event_over and summary.placement == 1 and summary.ranking_points == 108, "Pan gold: 108 ranking points")
	_expect(state.ibjjf_results.size() == 1 and slam.id in state.fought_events, "result stored, event done")
	var has_cover: bool = false
	for invite: Dictionary in state.invites:
		has_cover = has_cover or str(invite["kind"]) == "cover"
	_expect(has_cover, "Grand Slam gold earns a GracieMag cover invite")
	var tagged: CareerState = CareerState.new_career()
	tagged.creonte_flag = true
	var loss: CareerResults.Summary = CareerResults.apply_bout(tagged, ufc, CareerTournament.create(ufc, 60, "NA"), false, "decision", 3, "Y")
	_expect(loss.hype == -80, "Creonte losses drain twice the hype")
	var rival: CareerTournament.Entrant = CareerTournament.Entrant.new()
	rival.overall = 75
	_expect(CareerResults.opponent_level(state, rival, 60) == 4, "a stronger opponent fights at a higher AI level")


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
	var before: int = state.hype
	CareerMedia.resolve_invite(state, str(podcast["id"]), false)
	_expect(state.hype == before + 280 and state.rival_name != "", "trash talk: big hype and a rival")
	var sponsor: Dictionary = CareerMedia.sponsor_offer(state, "tatami")
	state.invites.append(sponsor)
	CareerMedia.resolve_invite(state, str(sponsor["id"]), true)
	_expect(state.sponsors.has("GEAR") and str(state.sponsors["GEAR"]["id"]) == "tatami", "signed sponsor takes its slot")
	_expect(CareerMedia.sponsor_offer(state, "venum").is_empty(), "no second GEAR sponsor")
	_expect(CareerMedia.contract_offers(state, 1).is_empty(), "no contracts without hype and wins")
	state.hype = 3000
	var offers: Array[Dictionary] = CareerMedia.contract_offers(state, 5)
	_expect(offers.size() == 1 and str(offers[0]["org"]) == "UFC BJJ", "only the UFC BJJ offer while ONE is out")
	CareerMedia.sign_contract(state, offers[0])
	_expect(CareerMedia.blocked_orgs(state).is_empty(), "nothing on the calendar is blocked by the UFC BJJ contract")
	_expect(CareerMedia.enabled_only(PackedStringArray(["ADCC", "UFC BJJ"])) == PackedStringArray(["UFC BJJ"]), "enabled_only keeps the calendar's organizations")


func _test_save_roundtrip() -> void:
	var state: CareerState = CareerState.new_career("local_gym")
	state.cash = 1240
	state.month = 3
	state.week = 2
	state.creonte_flag = true
	state.slots = PackedStringArray(["drill", "", "rest"])
	state.sponsors = {"GEAR": {"id": "venum", "progress": 1}}
	_expect(state.save(SAVE) == OK, "career saved")
	var loaded: CareerState = CareerState.load_saved(SAVE)
	_expect(loaded != null and loaded.cash == 1240 and loaded.date_text() == "2026 · M03 W2", "cash and date survive the save")
	_expect(loaded.creonte_flag and loaded.slots[0] == "drill" and str(loaded.sponsors["GEAR"]["id"]) == "venum", "flags, slots and sponsors survive")
	_expect(loaded.feed.size() == 1 and loaded.feed[0] is Dictionary, "typed feed reloads")


func _press(action: StringName) -> void:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = true
	Input.parse_input_event(event)


func _hub(session: CareerSession) -> CareerHub:
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	return hub


func _test_hub_screens() -> void:
	var session: CareerSession = _session()
	var hub: CareerHub = _hub(session)
	await process_frame
	_expect(hub.tabs.size() == 5 and hub.tabs[0].visible, "five tabs, HUB first")
	_expect(hub.header.date_label.text == "2026 · M01 W1" and hub.header.cash_label.text == "$600", "header date and cash")
	_expect("ADVANCE WEEK" in hub.footer_label.text, "footer shows the DualSense prompts")
	_press(CareerHub.TAB_NEXT)
	await process_frame
	_expect(hub.active_tab == 1 and hub.tabs[1].visible, "R1 moves to CALENDAR")
	_press(CareerHub.TAB_PREV)
	await process_frame
	_expect(hub.active_tab == 0, "L1 back to HUB")
	var hub_tab: CareerHubTab = hub.tabs[0] as CareerHubTab
	hub_tab.slot_buttons[0].pressed.emit()
	await process_frame
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerActionModal, "✕ on a slot opens the action modal")
	var modal: CareerActionModal = hub.modals[0] as CareerActionModal
	_expect(modal.action_buttons[0].has_focus(), "first action focused")
	modal.action_buttons[0].focus_entered.emit()
	_expect(is_equal_approx(hub.header.energy_meter.ghost, -25.0), "focus previews -25 energy on the header bar")
	_press(CareerHub.TAB_NEXT)
	await process_frame
	_expect(modal.category == 1, "R1 inside the modal: SIDE HUSTLE")
	modal.action_buttons[0].pressed.emit()
	await process_frame
	_expect(hub.modals.is_empty() and session.state.slots[0] == "private_class", "picking assigns the slot and closes")
	_expect(is_zero_approx(hub.header.energy_meter.ghost), "preview cleared")
	hub.advance_or_fight()
	_expect(session.state.week == 2 and session.state.cash == 720, "△ runs the week ($120 private class)")
	_expect(CareerState.load_saved(SAVE) != null, "advancing saves the career")
	hub.switch_tab(1)
	var calendar: CareerCalendarTab = hub.tabs[1] as CareerCalendarTab
	calendar.month_step(1)
	_expect(calendar.view_month == 2 and "FEB" in calendar.month_label.text, "R2 moves the calendar to February")
	calendar.month_step(-5)
	_expect(calendar.view_month == 1, "the calendar never goes into the past")
	calendar.month_step(1)
	calendar.event_buttons[0].focus_entered.emit()
	_expect(calendar.focused_event != null, "focusing a card fills the inspector")
	var away: CareerCalendar.CareerEvent = null
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 2):
		if not event.local() and not event.invite_only and session.register_block_reason(event).is_empty():
			away = event
	calendar._on_register(away)
	await process_frame
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerTravelModal, "away event opens the travel modal")
	(hub.modals[0] as CareerTravelModal).options[0].pressed.emit()
	await process_frame
	_expect(session.state.registrations.has(away.id) and hub.modals.is_empty(), "budget travel registers")
	calendar.secondary()
	_expect(hub.modals[0] is CareerRankingModal, "□ opens the IBJJF ranking")
	hub.modals[0].close()
	hub.switch_tab(2)
	var gym_tab: CareerGymTab = hub.tabs[2] as CareerGymTab
	_expect(gym_tab.rating_buttons.size() == 13, "13 ratings as in Create a Fighter")
	session.profile.skill_points = 5
	hub.refresh_all()
	gym_tab.rating_buttons[0].pressed.emit()
	_expect(session.profile.skill_points < 5, "✕ on a rating spends skill points")
	gym_tab.secondary()
	var directory: CareerGymModal = hub.modals[0] as CareerGymModal
	_expect(directory.gym_buttons.size() == 13, "13 gyms in the directory")
	session.state.hype = 2000
	directory._on_focus("checkmat")
	_expect("CREONTE" in directory.warning.text, "leaving the origin after a month warns of the Creonte tag")
	directory._on_pick("checkmat")
	_expect(hub.modals.size() == 2 and hub.modals[1] is CareerCreonteModal, "confirming asks again in red")
	(hub.modals[1] as CareerCreonteModal)._leave()
	await process_frame
	_expect(session.state.active_gym_id == "checkmat" and session.state.creonte_flag, "leave anyway: new gym, Creonte tag")
	hub.switch_tab(3)
	_expect(hub.tabs[3].visible, "BUSINESS tab")
	hub.switch_tab(4)
	var feed: CareerFeedTab = hub.tabs[4] as CareerFeedTab
	_expect(feed.post_buttons.size() == session.state.feed.size() and feed.post_buttons.size() >= 2, "MatFeed lists the posts")
	session.state.invites.append(CareerMedia.sponsor_offer(session.state, "acai"))
	hub.refresh_all()
	feed.invite_buttons[0].pressed.emit()
	_expect(hub.modals[0] is CareerDecisionModal, "✕ on an invite opens the decision card")
	(hub.modals[0] as CareerDecisionModal)._answer(true)
	_expect(session.state.sponsors.has("LOCAL"), "accepting signs the barter sponsor")
	hub.queue_free()
	await process_frame


func _test_fight_day_flow() -> void:
	var session: CareerSession = _session()
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	session.register(rio, "local")
	var hub: CareerHub = _hub(session)
	await process_frame
	_expect("FIGHT DAY" in hub.footer_label.text, "event week: △ FIGHT DAY")
	hub.advance_or_fight()
	await process_frame
	_expect(hub.fight_day.visible and hub.fight_day.step_button != null, "bracket with STEP ON THE MAT")
	_expect(session.cup != null and session.cup.round_title() == "QUARTERFINAL", "Rio Open bracket")
	var arena: GrapplingArena = hub.launch_bout()
	await process_frame
	_expect(arena.ruleset == "ibjjf_open" and arena.red_name == session.cup.next_opponent().name, "arena gets the IBJJF ruleset and the opponent")
	_expect(arena.get_node_or_null("CareerBoutExit") != null, "career exit installed")
	arena.set_physics_process(false)
	arena.bout.result = {"winner": 0, "kind": "submission", "round": 1}
	arena.bout.phase = BoutDirector.Phase.OVER
	arena.caf_points_awarded = 6
	var exit: CareerBoutExit = arena.get_node("CareerBoutExit") as CareerBoutExit
	var back: CareerHub = exit.finish()
	await process_frame
	_expect(back != null and back.fight_day.visible and back.fight_day.show_summary, "back on the post-fight summary")
	_expect(session.last_summary.won and session.last_summary.skill_points == 6, "summary records the win")
	_expect(session.cup.round_title() == "SEMIFINAL", "advanced in the bracket")
	_expect(back.fight_day.interview_buttons.is_empty(), "no interview mid-event")
	back.fight_day._continue()
	await process_frame
	_expect(back.fight_day.visible and not back.fight_day.show_summary, "continue: next bout bracket")
	for index: int in range(2):
		session.record_bout(true, "submission", 6)
	back.open_fight_day(true)
	await process_frame
	_expect(session.last_summary.event_over and session.last_summary.placement == 1, "three wins: gold")
	_expect(back.fight_day.interview_buttons.size() == 2, "Push Press BJJ interview after the podium")
	var hype: int = session.state.hype
	back.fight_day._answer(false)
	_expect(session.state.hype > hype and str(session.state.feed[0]["outlet"]) == "push_press", "callout posts on the MatFeed")
	_expect(session.state.ibjjf_results.size() == 1, "Open gold counts for the ranking")
	back.fight_day._continue()
	await process_frame
	_expect(not back.fight_day.visible and back.tabs[0].visible and session.cup == null, "event over: back to the HUB")
	back.queue_free()
	await process_frame


func _test_entry_and_title() -> void:
	_expect(TitlePresentation.MENU_ITEMS[TitlePresentation.MENU_CAREER] == "CAREER MODE", "main menu has CAREER MODE")
	var entry: CareerEntry = CareerEntry.new()
	entry.save_path = SAVE
	root.add_child(entry)
	await process_frame
	_expect(entry.menu_buttons.size() == 3 and entry.menu_buttons[0].text == "CONTINUE", "a save offers CONTINUE")
	entry.show_origin()
	_expect(entry.origin_page.visible and entry.start_button.has_focus(), "origin gym select")
	entry.queue_free()
	await process_frame
	var continued: CareerSession = CareerSession.continue_saved(SAVE)
	_expect(continued != null and continued.state.week >= 1, "CONTINUE reloads the career")
	DirAccess.remove_absolute(ProjectSettings.globalize_path(SAVE))
	DirAccess.remove_absolute(ProjectSettings.globalize_path(FIGHTER))


func _test_capture_regressions() -> void:
	## Seen in the Windows captures of 29/11/2026.
	var state: CareerState = CareerState.new_career()
	state.active_gym_id = "checkmat"
	state.sponsors = {"LOCAL": {"id": "acai", "progress": 0}}
	_expect(CareerWeek.fixed_cost(state) == roundi(CareerCatalog.LIVING_COST * 0.75) + 500, "HUB fixed cost includes the barter perk")
	_expect("$3,000" in str(CareerMedia.sponsor_offer(state, "gatorade")["desc"]), "sponsor offer money has a thousands separator")
	var plate: Control = CareerStyle.logo(CareerCatalog.sponsor_logo("hayabusa"), Vector2(100, 40))
	_expect(plate is PanelContainer, "the dark Hayabusa mark gets a light plate")
	plate.free()
	var path: String = CareerCatalog.gym_logo("atos_hq")
	_expect(CareerStyle.cached_texture(path) == CareerStyle.cached_texture(path), "logos are cached between screen rebuilds")
	var session: CareerSession = _session()
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	session.register(rio, "local")
	session.state.week = 2
	_expect(session.next_registered() == null, "a past registration is not the NEXT EVENT")


func _test_icons_and_type() -> void:
	## Operator 29/11/2026: "ajuste também badges e logos geradas genericamente",
	## "ajuste ... fontes".
	for icon: String in ["act_drill", "act_sparring", "act_private_class", "act_referee", "act_seminar", "act_recovery", "act_podcast", "act_instructional", "act_teaching", "medal_gold", "medal_silver", "medal_bronze", "badge_creonte", "local_gym", "sponsor_acai", "sponsor_pharmacy", "sponsor_barber", "icon_offer", "icon_invite", "icon_contract", "icon_money"]:
		_expect(CareerIcons.has(icon), "icon file exists: " + icon)
	var texture: Texture2D = CareerIcons.texture("act_drill", 54.0)
	_expect(texture != null and texture.get_width() == 54, "icons are rasterized at the shown size")
	_expect(CareerIcons.texture("act_drill", 54.0) == texture, "rasterized icons are cached")
	_expect(CareerIcons.texture("no_such_icon", 32.0) == null, "missing icon: null, the caller falls back")
	_expect(CareerIcons.medal(1) == "medal_gold" and CareerIcons.medal(2) == "medal_silver" and CareerIcons.medal(7) == "medal_bronze", "medal by placement")
	_expect(CareerBadge.icon("drill", 54.0).shape == CareerBadge.Shape.PICTURE, "action icons are pictures, not lettered squares")
	_expect(CareerBadge.icon("unknown_action", 54.0).shape == CareerBadge.Shape.ICON, "unknown action falls back to the drawn square")
	_expect(CareerBadge.medal(1, 30.0).shape == CareerBadge.Shape.PICTURE, "medals are pictures")
	_expect(CareerBadge.crest("local_gym", "NA", Color.GRAY, 84.0).shape == CareerBadge.Shape.PICTURE, "neighbourhood gym has a crest")
	_expect(CareerBadge.crest("sponsor_none", "XX", Color.GRAY, 84.0).shape == CareerBadge.Shape.SHIELD, "crest falls back to the shield")
	_expect(CareerBadge.picture_of("no_such_icon", 32.0) == null, "picture_of: null without a file")
	_expect(CareerStyle.readable(14) == CareerStyle.SMALLEST_PX and CareerStyle.readable(18) == 21, "small type grows")
	_expect(CareerStyle.readable(30) == 30, "titles keep their size")
	_expect(CareerStyle.label("X", 15).get_theme_font_size("font_size") >= CareerStyle.SMALLEST_PX, "no career label under the smallest size")


func _test_forecast_and_week_total() -> void:
	var session: CareerSession = _session()
	var state: CareerState = session.state
	state.sponsors = {"GEAR": {"id": "hayabusa", "progress": 0}}
	state.instructionals_owned.append({"title": "Test", "monthly": 420})
	var cash: int = state.cash
	var report: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_expect(state.cash == cash and state.month == 1, "the forecast does not touch the state")
	_expect(int(report.income["HAYABUSA"]) == 600 and int(report.income["INSTRUCTIONAL ROYALTIES"]) == 420, "forecast income: sponsors and royalties")
	_expect(int(report.expenses["LIVING COST"]) == CareerWeek.living_cost(state) and report.expenses.has("GYM FEE"), "forecast expenses: living and gym")
	_expect(CareerWeek.forecast_net(report) == 1020 - CareerWeek.fixed_cost(state), "net = income - expenses")
	_expect(CareerHubTab.week_total(state).energy == 0, "empty week: nothing planned")
	state.slots = PackedStringArray(["drill", "private_class", ""])
	var total: CareerWeek.Delta = CareerHubTab.week_total(state)
	_expect(total.cash == 120 and total.energy == -45 and total.fatigue == 27, "week total sums the planned blocks")


func _test_screen_polish() -> void:
	## Layout fixes seen in the Windows captures (29/11/2026).
	var session: CareerSession = _session()
	session.state.invites.append(CareerMedia.sponsor_offer(session.state, "gatorade"))
	var hub: CareerHub = _hub(session)
	await process_frame
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.ensure(self)
	_expect(soundtrack.card_compact and is_equal_approx(soundtrack.card_origin.y, CareerHub.NOW_PLAYING_ORIGIN.y), "now-playing card docked in the header row")
	_expect(soundtrack.card_origin.x + CareerHub.NOW_PLAYING_WIDTH <= CareerStyle.WIDTH - CareerStyle.MARGIN_X, "docked card inside the safe margin")
	var row: Dictionary = {"title": "song", "artist": "band"}
	_expect(SoundtrackPlayer.title_text(row, true) == "♪  SONG — BAND" and SoundtrackPlayer.title_text(row, false) == "SONG — BAND", "one-line card carries the note")
	var hub_tab: CareerHubTab = hub.tabs[0] as CareerHubTab
	var alerts: Array = hub_tab._alerts()
	_expect(not alerts.is_empty() and str(alerts[0][3]) == "icon_offer" and not str(alerts[0][0]).begins_with("[!]"), "alerts carry an icon instead of [!]")
	var calendar: CareerCalendarTab = hub.tabs[1] as CareerCalendarTab
	_expect(calendar.card_width(1) > 900.0 and is_equal_approx(calendar.card_width(2) * 2.0 + 10.0, calendar.card_width(1)), "calendar cards share the whole week row")
	var event: CareerCalendar.CareerEvent = CareerCalendar.events_in(2026, 3)[0]
	_expect(event.city.to_upper() in CareerCalendarTab.event_line(event), "calendar card names the city")
	hub.queue_free()
	await process_frame
	_expect(not soundtrack.card_compact and is_equal_approx(soundtrack.card_origin.y, SoundtrackPlayer.CARD_TOP), "leaving the career restores the full card")
	_expect(EventShowcase.venue_art("ibjjf_open").ends_with("ibjjf_hall.jpg") and EventShowcase.venue_art("adcc").is_empty(), "showcase venue pictures")
	_expect(CareerBracketView.box_height(4, 760.0) == CareerBracketView.BOX_HEIGHT and CareerBracketView.box_height(8, 760.0) < CareerBracketView.BOX_HEIGHT, "bracket boxes shrink only for a 16-man first round")
	var slam: CareerCalendar.CareerEvent = CareerCalendar.events_in(2026, 9)[0]
	_expect(CareerStyle.event_mark(slam, Vector2(100.0, 100.0)) != null and CareerCalendar.art_path(slam).ends_with("ibjjf_pans.png"), "Pan uses its own banner")
	_expect(EventShowcase.EVENTS.size() == 2 and str(EventShowcase.EVENTS[0]["ruleset"]) == "ufc_bjj" and str(EventShowcase.EVENTS[1]["ruleset"]) == "ibjjf_open", "showcase: one UFC BJJ bout and one IBJJF Open")
	_expect(ResourceLoader.exists(EventShowcase.venue_art("ufc_bjj")), "bowl picture imported")
	var picker: EventShowcase = EventShowcase.new()
	root.add_child(picker)
	await process_frame
	picker.show_detail(EventShowcase.index_of("ibjjf_open"))
	_expect(picker.picture.texture != null and picker.focused == 1, "focused event shows its venue")
	_expect(EventShowcase.event_mark(EventShowcase.EVENTS[1], Vector2(200.0, 100.0)) != null and EventShowcase.EVENTS[1].has("art"), "the Open card uses the IBJJF banner")
	picker.queue_free()
	await process_frame
