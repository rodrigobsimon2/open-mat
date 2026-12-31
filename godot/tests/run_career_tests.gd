extends SceneTree
## Career mode (operator specs v1.5, "UX e fluxo", "composicao de telas",
## 29/11/2026): weekly loop, month close, calendar and registration,
## bracket, results, media, save, and the hub screens driven like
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
	_test_ufc_bjj_belts()
	_test_save_with_who_came_back()
	_test_entries_ahead_and_roster_life()
	_test_condition()
	_test_public_image()
	_test_actions()
	_test_mat_coins()
	_test_endorsement_asks()
	await _test_endorsements_screen()
	_test_five_block_camp()
	_test_month_close()
	_test_optional_coaching()
	_test_coaching_survives_reload()
	_test_stamina_ceiling()
	_test_rivals_arrive_worn()
	_test_header_fits()
	_test_run_button_fits()
	_test_calendar()
	_test_registration()
	_test_tournament()
	_test_results()
	_test_media()
	_test_circuit()
	_test_fight_style()
	_test_relations()
	_test_save_roundtrip()
	_test_capture_regressions()
	_test_icons_and_type()
	_test_forecast_and_week_total()
	_test_competition_wear()
	_test_store()
	_test_podium_gear()
	await _test_screen_polish()
	await _test_store_screen()
	await _test_hub_screens()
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
	_expect(CareerCondition.rusty(sharp) and is_equal_approx(CareerWeek.stamina_ceiling(sharp), 0.95), "a month without sparring or bouts starts the fight rusty")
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
	var leader: Dictionary = CareerRoster.in_division("MIDDLE")[0]
	var monthly: Array[int] = []
	for month: int in [1, 6, 13]:
		monthly.append(IbjjfRanking.rival_points(leader, 2026, IbjjfRanking.season_share(2026, month, 1)))
	_expect(monthly[0] < monthly[1] and monthly[1] < monthly[2], "rivals score along the calendar: %s" % str(monthly))
	var december: int = IbjjfRanking.rival_points(leader, 2026)
	var january: int = IbjjfRanking.rival_points(leader, 2027, 0.0)
	_expect(january < december and january > 0, "the new year lowers the weights, it does not zero the table")
	var results: Array[Dictionary] = [{"season": 2026, "placement": 1, "stars": 4}]
	_expect(IbjjfRanking.athlete_points(results, 2026) == 108 and IbjjfRanking.athlete_points(results, 2027) == 72, "the athlete's points follow the same rule")
	var rows: Array[Dictionary] = IbjjfRanking.leaderboard("Me", "Gym", [], 2026, 1, 1)
	_expect(IbjjfRanking.player_position(rows) == CareerRoster.in_division("MIDDLE").size() + 1 and rows.size() == CareerRoster.in_division("MIDDLE").size() + 1, "a new athlete starts last, behind the division")
	_expect(IbjjfRanking.player_position(IbjjfRanking.leaderboard("Me", "Gym", [], 2026, 1, 1, "HEAVY", null, false)) == 0, "he is not on the table of another division")
	_expect(bool(CareerRankingTab.table_rows_for(rows)[-1]["is_player"]), "the table still ends on the athlete")
	_expect("2026 ×3" in CareerRankingTab.window_text(session.state), "the tab says which seasons count and how much")


func _test_stamina_ceiling() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state), 1.0), "rested: full ceiling")
	state.monthly_fatigue = 60
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state), 0.9), "fatigue 50-79: -10%")
	state.monthly_fatigue = 85
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state), 0.75), "fatigue 80+: -25%")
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
	_expect(CareerCalendarTab.hero_photo(opens, false)[0] == CareerCalendarTab.UFC_BJJ_PHOTO and CareerCentralTab.next_event_photo(opens)[0] == CareerCalendarTab.UFC_BJJ_PHOTO, "UFC BJJ keeps its photo")
	for picture: Array in [CareerCalendarTab.hero_photo(open, false), CareerCalendarTab.hero_photo(null, true), CareerCalendarTab.hero_photo(null, false)]:
		_expect(ResourceLoader.exists(CareerFifa.PHOTO_DIR + str(picture[0])), "%s is in the project" % picture[0])
	var euros: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ibjjfslam_2026_2")
	_expect(euros.name == "IBJJF EUROPEAN NO-GI" and euros.stars == 4 and euros.stream == "flograppling", "Euros in month 2 (4 stars, Flo)")
	var worlds: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ibjjfslam_2026_11")
	_expect(worlds != null and worlds.stars == 7 and worlds.bracket_size == 16, "Worlds in month 11 (7 stars, 16-man)")
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month) + CareerCalendar.events_in(2027, month):
			_expect(event.org in CareerCalendar.ENABLED_ORGS, "only supported organizations on the calendar: %s" % event.name)
	_expect(CareerCalendar._adcc(2026, 8) != null, "ADCC Worlds builder kept")
	for month: int in range(1, 13):
		var card: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, month), "UFC BJJ")
		_expect(card != null and card.invite_only == (month % 2 == 0), "UFC BJJ: fight night in even months, Opens in odd ones (%d)" % month)
	_expect(not CareerCatalog.ORGS.has("ONE") and not "ONE" in CareerCalendar.ENABLED_ORGS, "ONE Championship is out of the game")
	_expect(CareerCalendar.art_path(open).ends_with("ibjjf_open.png") and CareerCalendar.art_path(euros).ends_with("ibjjf_euros.png"), "IBJJF events carry the operator's banners")
	_expect(ResourceLoader.exists(CareerCalendar.art_path(CareerCalendar.event_by_id("ibjjfgp_2026_12"))), "the Grand Prix has its own banner")
	_expect(CareerCalendar.art_path(worlds).ends_with("ibjjf_worlds.png") and CareerCalendar.art_path(CareerCalendar._card(2026, 4)).is_empty(), "Worlds banner; none for UFC BJJ")
	for month: int in CareerCalendar.GRAND_SLAMS:
		_expect(ResourceLoader.exists(CareerCalendar.EVENT_ART_DIR + str(CareerCalendar.GRAND_SLAMS[month]["art"]) + ".png"), "banner imported for month %d" % month)
	_expect(CareerCalendar.event_by_id(open.id).name == open.name, "events rebuild from their id")


func _test_registration() -> void:
	var session: CareerSession = _session()
	var march: Array[CareerCalendar.CareerEvent] = CareerCalendar.events_in(2026, 3)
	var away: CareerCalendar.CareerEvent = _find(march, "IBJJF")
	_expect(session.register_block_reason(away) == "", "an IBJJF Open is open to a Free Agent")
	_expect(session.register(away) and session.state.cash == 600, "no charge for early signup")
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
	_expect(session.register_block_reason(CareerCalendar.event_by_id("ufcopen_2026_5")) == "LOCKED BY CONTRACT", "exclusive UFC contract blocks UFC BJJ Opens")
	session.state.active_contract = {}
	session.state.cash = 0
	_expect(session.register_block_reason(_find(CareerCalendar.events_in(2026, 5), "IBJJF")) == "", "an empty wallet allows entries")
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	var rio_cost: int = session.entry_cost(rio)
	_expect(rio_cost == 0, "fight week is also free")
	session.state.cash = rio_cost
	session.state.weekly_energy = 0
	_expect(session.register_block_reason(rio).is_empty() and CareerWeek.planned_energy(session.state) == 0, "no energy lock on an event (operator 17/12/2026)")
	session.state.weekly_energy = CareerState.FULL_ENERGY
	_expect(session.register(rio) and session.state.cash == 0, "zero balance is enough")
	var ahead: CareerCalendar.CareerEvent = CareerCalendar._grand_slam(2026, CareerCalendar.WORLDS_MONTH)
	session.state.cash = session.entry_cost(ahead)
	var ahead_cost: int = session.state.cash
	_expect(session.register(ahead) and session.state.cash == 0 and session.unregister(ahead) and session.state.cash == ahead_cost, "and what was paid comes back while the event is ahead")
	_test_old_travel(rio)
	_test_lost_entries()
	_expect(session.fight_event() != null and session.fight_event().id == rio.id, "week 1: fight day for the Rio Open")


func _test_lost_entries() -> void:
	## Saves of 1.0.13 and 1.0.14 may hold entries of the gi events, which are gone (operator
	## 27/12/2026: "vamos remover tudo de kimono desse jogo").
	var old: CareerState = CareerState.new()
	var kept: String = CareerCalendar.events_in(2026, 3)[0].id
	var before: int = old.cash
	old.registrations = {"ibjjfgiopen2_2026_3": 0, "ibjjfgiopen_2026_4": 150, "ibjjfslam_2026_6": CareerSession.ENTERED, kept: 0}
	CareerSession.drop_lost_entries(old)
	_expect(old.registrations.keys() == [kept] and old.cash == before + 150, "entries of events that are gone leave the save, and what was paid comes back: %s" % old.registrations)


func _test_old_travel(rio: CareerCalendar.CareerEvent) -> void:
	## A save up to 0.4.0 paid $180 or $650 for the trip with the entry.
	var old: CareerState = CareerState.new_career()
	old.cash = 100
	old.registrations = {rio.id: "budget", "ufccard_2026_2": "pro", "ibjjfopen_2025_3": "pro", "local": "local"}
	old.fought_events.append("ibjjfopen_2025_3")
	CareerSession.refund_old_travel(old)
	_expect(old.cash == 280, "trips to events ahead come back, invited and fought ones do not (%d)" % old.cash)
	CareerSession.refund_old_travel(old)
	_expect(old.cash == 280 and old.registrations[rio.id] == CareerSession.ENTERED, "only once")


func _test_header_fits() -> void:
	## Operator 17/12/2026: MC, energy and followers spilled out of their plate.
	for locale: String in ["en", "pt_BR"]:
		TranslationServer.set_locale(locale)
		var session: CareerSession = _session()
		session.state.cash = 1234567
		session.state.followers = 1234567
		var hub: CareerHub = CareerHub.create(session)
		root.add_child(hub)
		var header: CareerHeader = hub.header
		header.refresh(session.state, 0)
		var inside: Rect2 = Rect2(Vector2.ZERO, header.resource_plate.size)
		var need: float = header.resource_items.get_combined_minimum_size().x
		_expect(header.resource_items.size.x >= need and inside.encloses(Rect2(header.resource_items.position, header.resource_items.size)), "%s: the resources fit their plate (%d of %d px)" % [locale, int(need), int(header.resource_items.size.x)])
		_expect(header.resource_plate.position.x + header.resource_plate.size.x <= CareerFifa.LEFT + CareerFifa.SAFE_WIDTH + 0.5, "%s: the plate stays in the safe area" % locale)
		hub.free()
	TranslationServer.set_locale("en")


func _test_run_button_fits() -> void:
	## Operator 07/12/2026: "FAZER O CAMP E AVANÇAR A SEMANA" was cut.
	var locale: String = TranslationServer.get_locale()
	TranslationServer.set_locale("pt_BR")
	var button: Button = CareerFifa.option("□  Run camp and advance week", UiTokens.INK, 390.0)
	var font: Font = button.get_theme_font("font")
	var text_width: float = font.get_string_size(button.text, HORIZONTAL_ALIGNMENT_LEFT, -1, button.get_theme_font_size("font_size")).x
	_expect(CareerTrainingTab.run_width(button) >= text_width + 40.0, "the run camp button holds its whole caption: " + button.text)
	button.free()
	# Operator 18/12/2026: the button "tá vazando para drill focus", "bater de frente com
	# o projected week gains".
	for language: String in ["en", "pt_BR"]:
		TranslationServer.set_locale(language)
		var session: CareerSession = _session()
		session.state.slots = PackedStringArray(["drill:guard", "sparring", "weights:squat+snatch+plank", "physio", "sparring"])
		var hub: CareerHub = _hub(session)
		hub.switch_tab(1)
		var tab: CareerTrainingTab = hub.tabs[1] as CareerTrainingTab
		var run: Rect2 = Rect2(tab.run_button.position, tab.run_button.size)
		var gains: Rect2 = Rect2(tab.projection.position, tab.projection.size)
		var tile: Control = tab.run_button.get_parent() as Control
		_expect(run.end.x <= tile.size.x - 23.0 and run.position.x >= tile.size.x * 0.5 - 24.0 and tile.size.x < tab.drill_tile.position.x, "%s: the run button stays inside the camp's panel, off the drill focus (%s in %s, drill at %s)" % [language, str(run), str(tile.size), str(tab.drill_tile.position)])
		_expect(gains.end.x <= run.position.x - 8.0 and gains.position.x >= 24.0 and tab.projection.get_line_count() == 1, "%s: the projected gains end before the button, on one line" % language)
		_expect(run.size.x >= CareerTrainingTab.run_width(tab.run_button) - 0.5, "%s: and the caption fits it whole: %s" % [language, tab.run_button.text])
		hub.free()
	TranslationServer.set_locale(locale)


func _test_rivals_arrive_worn() -> void:
	## Operator 07/12/2026: the other fighters arrive tired too.
	var cup: CareerTournament = _cup(16)
	var worn: int = 0
	for index: int in range(1, cup.entrants.size()):
		var rival: CareerTournament.Entrant = cup.entrants[index]
		_expect(is_equal_approx(rival.stamina_ceiling, CareerWeek.ceiling_for(rival.camp_fatigue)), "rival %d: the player's ceiling rule" % index)
		worn += 1 if rival.stamina_ceiling < 1.0 else 0
	_expect(worn > 0 and worn < cup.entrants.size() - 1, "some rivals arrive worn, not all (%d of 15)" % worn)
	_expect(is_equal_approx(_cup(16).entrants[3].stamina_ceiling, cup.entrants[3].stamina_ceiling), "arrival is seeded by the event")
	_expect(is_equal_approx(CareerWeek.ceiling_for(85, CareerInjury.CEILING_LOSS[CareerInjury.MINOR]), 0.65), "heavy camp and injury: 65%")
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


func _test_performance_meter() -> void:
	## Operator 24/12/2026: the grade read live from what he did, and the bar that shows it.
	## 24/12/2026: judged by the position ladder and by who moved, not by the route's name.
	var stats := BoutStats.new()
	stats.settled("NEUTRAL", "A")
	_expect(is_equal_approx(PerformanceMeter.score(stats, 0), PerformanceMeter.START) and PerformanceMeter.letter(PerformanceMeter.START) == "C", "the bout starts on a C")
	_expect(PerformanceMeter.letter(85.0) == "A+" and PerformanceMeter.letter(24.9) == "D", "the letters by their floors")
	_expect(PositionLadder.rung("GROUND_MOUNT", "A") == 4 and PositionLadder.rung("GROUND_MOUNT", "B") == -4 and PositionLadder.rung("GROUND_OPENGUARD", "B") == -1 and PositionLadder.rung("GROUND_BACKMOUNTNORMAL", "A") == 5 and PositionLadder.rung("NEUTRAL", "B") == 0, "the ladder: back over mount over side control, the guard one rung from even")
	# He takes blue down into side control and mounts; blue bucks him over and lands in his guard.
	_move(stats, 1, RouteTags.TAKEDOWN, "GROUND_SIDECTRL", "B")
	_move(stats, 1, RouteTags.ADVANCE, "GROUND_MOUNT", "B")
	var under: float = PerformanceMeter.score(stats, 0)
	_expect(_names(stats, 0) == ["TAKEN DOWN", "MOUNTED"] and _names(stats, 1) == ["TAKEDOWN", "MOUNT"] and under < PerformanceMeter.START, "taken down and mounted: his gains are blue's losses")
	_move(stats, 0, RouteTags.SWEEP, "GROUND_OPENGUARD", "A")
	_expect(_names(stats, 0)[-1] == "REVERSAL" and _names(stats, 1)[-1] == "LOST THE MOUNT", "bucking the mount off into his guard is a reversal, and for him the mount lost: no sweep, no guard recovery (operator 24/12/2026)")
	_expect("SWEEP" not in _names(stats, 0) and "GUARD RECOVERY" not in _names(stats, 1) and PerformanceMeter.score(stats, 0) > under + 10.0, "whatever the route was called")
	# What a fighter gives away himself is nobody's gain: a guard pull, letting the mount go.
	var pulled := BoutStats.new()
	pulled.settled("NEUTRAL", "A")
	_move(pulled, 0, RouteTags.GUARD_PULL, "GROUND_OPENGUARD", "B")
	_expect(PerformanceMeter.ledger(pulled, 0).is_empty() and PerformanceMeter.ledger(pulled, 1).is_empty(), "a guard pull moves nobody's grade")
	_move(pulled, 0, RouteTags.SWEEP, "GROUND_MOUNT", "A")
	_expect(_names(pulled, 0) == ["SWEEP"] and _names(pulled, 1) == ["SWEPT"], "from the guard to the top it is a sweep")
	var swept: float = PerformanceMeter.score(pulled, 0)
	for index: int in 12:
		_move(pulled, 0, RouteTags.RELEASE, "GROUND_OPENGUARD", "A")
		_move(pulled, 0, RouteTags.ADVANCE, "GROUND_MOUNT", "A")
	_expect(PerformanceMeter.score(pulled, 0) < swept + 12.0 * 2.5 + 0.01, "mounting and letting go twelve times is worth at most 2.5 mounts")
	# A hold that fails costs the position it was tried from; the referee's restart costs nothing.
	var held := BoutStats.new()
	held.settled("GROUND_MOUNT", "A")
	held.settled("SUBMIT_ARMBAR_MOUNT", "A")
	held.settled("GROUND_OPENGUARD", "B")
	_expect(_names(held, 0) == ["LOST THE MOUNT"] and PerformanceMeter.ledger(held, 1).is_empty() and held.path.size() == 2, "the armbar lost from the mount costs the mount; his escape is paid as an escape")
	held.settled("NEUTRAL", "A")
	_expect(_names(held, 0) == ["LOST THE MOUNT"] and PerformanceMeter.ledger(held, 1).is_empty(), "stood up by the referee: nobody's move")
	# Control, threats, defenses, penalties.
	var before: float = PerformanceMeter.score(pulled, 0)
	pulled.clock(30.0)
	_expect(is_equal_approx(pulled.control[0], 30.0) and is_equal_approx(PerformanceMeter.score(pulled, 0), before + 3.0) and is_equal_approx(PerformanceMeter.score(pulled, 1), PerformanceMeter.score(pulled, 1)), "time in the mount is control, and it pays")
	pulled.clock(600.0)
	_expect(is_equal_approx(PerformanceMeter.score(pulled, 0), before + PerformanceMeter.CONTROL_MOST), "up to a ceiling")
	before = PerformanceMeter.score(pulled, 0)
	pulled.penalties[0] = 1
	pulled.add(0, "blocks")
	_expect(is_equal_approx(PerformanceMeter.score(pulled, 0), before - PerformanceMeter.PENALTY + PerformanceMeter.BLOCK), "a penalty brings it down, a block up")
	pulled.chase_started(0, RouteTags.SUB_ARM)
	pulled.chase_tick(0.9, 1.0)
	pulled.chase_ended("escape")
	_expect(PerformanceMeter.threats(pulled, 0) == 1 and PerformanceMeter.defenses(PerformanceMeter.ledger(pulled, 0)) == 1 and _names(pulled, 0)[-2] == "SUBMISSION THREAT", "a hold that got close counts as an attack; the block is a defense")
	_expect(PerformanceMeter.final_score(BoutStats.new(), 0, false, "points") < 25.0 and PerformanceMeter.final_score(BoutStats.new(), 0, true, "submission") >= 65.0, "the result on top: a bare defeat is a D, a bare finish an A")
	var bar := PerformanceBar.new()
	root.add_child(bar)
	bar.refresh(BoutStats.new(), false, false, "")
	_expect(bar.letter == "C" and bar.figure_labels.size() == 3 and bar.get_rect().end.x <= 1920.0 - 48.0 + 0.5 and bar.position.y < 100.0 and bar.rung == 0, "the bar sits in the top-right corner, on a C, even on the ladder")
	var fresh := BoutStats.new()
	fresh.settled("NEUTRAL", "A")
	_move(fresh, 0, RouteTags.TAKEDOWN, "GROUND_HALFGUARD", "A")
	_move(fresh, 0, RouteTags.PASS, "GROUND_SIDECTRL", "A")
	_move(fresh, 0, RouteTags.BACK_TAKE, "GROUND_BACKMOUNTNORMAL", "A")
	fresh.clock(84.0)
	bar.refresh(fresh, false, false, "")
	_expect(bar.letter == "B" and bar.rung == 5 and bar.rung_label.text == "ON THE BACK" and bar.figure_labels[0].text == "1:24" and bar.move_label.text == "+ BACK TAKE", "down, past and on the back: a B before the result, the marker on the last rung, the control clock and the move named")
	var marker_x: float = bar.marker.position.x
	var width: float = bar.fill.size.x
	bar._process(0.05)
	_expect(bar.marker.position.x > marker_x and bar.marker.position.x < PerformanceBar._marker_x(5.0) and bar.fill.size.x > width and bar.fill.size.x < PerformanceBar._width(bar.value) and bar.move_label.modulate.a > 0.0, "the marker and the meter glide there frame by frame, the move fading in (operator 24/12/2026: \"não está fluido\")")
	for frame: int in 90:
		bar._process(1.0 / 60.0)
	_expect(absf(bar.marker.position.x - PerformanceBar._marker_x(5.0)) < 0.5 and absf(bar.fill.size.x - PerformanceBar._width(bar.value)) < 0.5 and bar.move_label.modulate.a > 0.9, "and settle in a second and a half, the move still named")
	for frame: int in 60:
		bar._process(1.0 / 60.0)
	_expect(is_zero_approx(bar.move_label.modulate.a), "then the name goes")
	bar.refresh(fresh, false, false, "")
	_expect(bar._move_age > 1.0, "nothing new, nothing named again")
	bar.refresh(fresh, true, true, "submission")
	_expect(bar.letter == "A+" and is_equal_approx(bar.value, PerformanceMeter.final_score(fresh, 0, true, "submission")), "the bout over, the bar shows the grade that pays")
	bar.free()


func _test_grand_prix() -> void:
	## Operator 25/12/2026: "o grand prix absolute, chave de 8, somente por convite, quartas,
	## semis e finais, com superlutas".
	var prix: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ibjjfgp_2027_12")
	var bout: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ibjjfgpsf_2027_12")
	_expect(prix != null and prix.absolute and prix.by_invitation and not prix.variable_field and CareerTournament.field_size(prix) == 8, "the Grand Prix is an open-weight bracket of eight, by invitation")
	_expect(bout != null and bout.superfight and bout.by_invitation and CareerTournament.field_size(bout) == 2 and bout.week == prix.week, "the superfight is one bout the same day")
	_expect(CareerCalendar.events_in(2027, 3).all(func(event: CareerCalendar.CareerEvent) -> bool: return not event.by_invitation), "only December has it")
	var worlds: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ibjjfslam_2027_11")
	_expect(worlds != null and worlds.stars == 7 and (worlds.month * 4 + worlds.week) < (prix.month * 4 + prix.week), "it closes the season, after the Worlds")
	var dates: Array = []
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2027, month):
			if event.org == "IBJJF" and not event.superfight:
				dates.append(month * 4 + event.week)
	_expect(range(1, dates.size()).all(func(index: int) -> bool: return dates[index] - dates[index - 1] >= 2), "IBJJF dates never fall on the same week or on back-to-back weeks")
	var state: CareerState = CareerState.new()
	state.year = 2027
	_expect(not CareerGrandPrix.invited(state, prix) and not CareerGrandPrix.invited(state, bout), "nobody is invited without a name")
	state.followers = CareerGrandPrix.SUPERFIGHT_FOLLOWERS
	_expect(CareerGrandPrix.invited(state, bout) and not CareerGrandPrix.invited(state, prix), "a following earns a superfight, not the bracket")
	state.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 7, "event": "IBJJF WORLD NO-GI"})
	_expect(not CareerGrandPrix.invited(state, prix), "a gold of another season no longer counts")
	state.ibjjf_results.append({"season": 2027, "placement": 1, "stars": 4, "event": "IBJJF PAN NO-GI"})
	_expect(CareerGrandPrix.invited(state, prix) and not CareerGrandPrix.invited(state, bout), "the season's Grand Slam gold is in the eight, and so off the superfights")
	var cup: CareerTournament = CareerTournament.create(prix, 80, "Gym", "YOU", 82.0, -1, state)
	var rivals: Array = cup.entrants.slice(1)
	var best: Array[Dictionary] = CareerRoster.circuit(state)
	best.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["overall"]) > int(b["overall"]))
	_expect(cup.entrants.size() == 8 and cup.rounds[0].size() == 8, "quarterfinals, semifinals and the final")
	_expect(rivals.all(func(rival: CareerTournament.Entrant) -> bool: return not rival.roster_id.is_empty() and rival.overall >= int(best[6]["overall"])), "the other seven are the best of the circuit")
	var single: CareerTournament = CareerTournament.create(bout, 70, "Gym", "YOU", 82.0, -1, state)
	var other_id: String = single.entrants[1].roster_id if single.entrants.size() == 2 else ""
	_expect(CareerRoster.in_division(CareerRoster.division_for(82.0), state).any(func(row: Dictionary) -> bool: return str(row["id"]) == other_id), "the superfight is against a roster athlete of his division")
	var summary: CareerResults.Summary = CareerResults.Summary.new()
	summary.won = true
	CareerResults._purse(state, bout, summary)
	_expect(summary.earnings.get("SHOW PURSE", 0) == CareerGrandPrix.SUPERFIGHT_SHOW and summary.earnings.get("WIN PURSE", 0) == CareerGrandPrix.SUPERFIGHT_WIN, "a superfight pays to show and to win")


func _test_grappler_of_the_year() -> void:
	## Operator 25/12/2026: FloGrappling's award at the close of every season, voted on the
	## season's results, the IBJJF ranking, the overall and the performances.
	var state: CareerState = CareerState.new_career()
	state.athlete = "Me"
	state.month = 12
	state.week = 4
	var first: Dictionary = CareerRoster.in_division("MIDDLE")[0]
	var plain: int = roundi(float(first["flo_base"]) * (0.85 + 0.3 * float(absi(hash("%s/flo/%d" % [first["id"], state.year])) % 100) / 100.0))
	_expect(FloRanking.rival_points(state, first) > plain + FloRanking.overall_points(int(first["overall"])) and FloRanking.overall_points(86) == 104, "a rival's ranking points: his results, half his IBJJF ranking and his overall")
	_expect(FloRanking.player_points(state, 60) == 0 and FloRanking.player_points(state, 70) == 40, "the player's row counts his overall too")
	state.ibjjf_results.append({"season": state.year, "placement": 1, "stars": 4, "absolute": false})
	state.bout_results.push_front({"season": state.year, "grade": "A", "grade_score": 80.0})
	state.bout_results.push_front({"season": state.year, "grade": "A+"})
	state.bout_results.push_front({"season": state.year - 1, "grade": "D", "grade_score": 5.0})
	_expect(is_equal_approx(FloRanking.season_grade(state), 86.0) and FloRanking.grade_points(state) == 72, "his season's grades average 86 (a letter alone has its score), 72 points")
	_expect(FloRanking.player_points(state, 60) == 54 + 72 and FloRanking.player_season_score(state, 60) == 54 + 72, "a Grand Slam gold is 108 IBJJF points, half of them here, with the grades")
	var nobody: Array[Dictionary] = FloAward.ballot(state, "Me", 60)
	var total: int = 0
	for row: Dictionary in nobody:
		total += int(row["votes"])
	_expect(nobody.size() == FloAward.CANDIDATES and total == FloAward.VOTERS * 9 and FloAward.player_place(nobody) == 0 and int(nobody[0]["votes"]) >= int(nobody[1]["votes"]) and not bool(nobody[0]["is_player"]), "fifty voters give 5, 3 and 1 to the ten best seasons; a quiet season is not a candidate")
	_expect(FloAward.ballot(state, "Me", 60)[0]["name"] == nobody[0]["name"] and int(FloAward.ballot(state, "Me", 60)[0]["votes"]) == int(nobody[0]["votes"]), "the same year votes the same way")
	var report := CareerWeek.MonthReport.new()
	var followers: int = state.followers
	var lost: Dictionary = FloAward.close_season(state, "Me", 60, report)
	_expect(int(lost["place"]) == 0 and lost["podium"].size() == 3 and not report.income.has(FloAward.LINE) and state.followers == followers and state.awards.size() == 3 and str(state.awards[0]["award"]) == FloAward.GRAPPLER and state.feed[0]["outlet"] == CareerCatalog.FLO_NEWS and str(lost["podium"][0]["name"]) in str(state.feed[0]["text"]), "somebody else's year: kept in the save and told by FloGrappling News, nothing paid")
	state.flo_season = 4000
	var won: Dictionary = FloAward.close_season(state, "Me", 86, report)
	_expect(int(won["place"]) == 1 and bool(won["podium"][0]["is_player"]) and int(report.income[FloAward.LINE]) == FloAward.PRIZE and state.followers == followers + FloAward.WINNER_FOLLOWERS + FloAward.SIDE_FOLLOWERS and "Me" in str(state.feed[0]["text"]), "the season of his life: the award, its prize and its followers, and in his first season the breakthrough too")
	var loaded: CareerState = CareerState.from_dict(state.to_dict())
	_expect(loaded.awards.size() == 6 and int(FloAward.last(loaded)["place"]) == 1 and loaded.flo_season == 4000, "awards and the season's points are saved")
	_test_side_awards(state)
	FloRanking.new_year(state)
	_expect(state.flo_season == 0, "the new year starts the season again")
	var closing: CareerState = CareerState.new_career()
	closing.month = 12
	closing.week = 4
	CareerWeek.close_month(closing, null)
	_expect(closing.awards.size() == 3 and int(closing.awards[0]["year"]) == closing.year, "the month-12 close takes the three votes")


func _test_side_awards(state: CareerState) -> void:
	## Operator 25/12/2026: "Submission of the year e Breakthrough Grappler of the Year que
	## equivale ao Rookie of the year"; the finish "tem que levar em conta a dificuldade de
	## quem foi finalizado, o tipo de evento onde ocorreu, que minuto ocorreu, como foi a
	## luta se foi de virada ou não".
	var plain: Dictionary = {"technique": "armbar", "victim": "Him", "event": "Open", "overall": 70, "subbed": 50, "stars": 1, "at": 300.0, "length": 600.0, "comeback": false}
	var base: int = FloAward.finish_score(plain)
	_expect(base == 76, "a finish at five minutes of an Open on a 70 who taps often: his rating and the event's star")
	_expect(FloAward.finish_score(plain.merged({"overall": 86}, true)) == base + 16 and FloAward.finish_score(plain.merged({"subbed": 10}, true)) == base + 12, "a better rival, and one who is rarely finished, are worth more")
	_expect(FloAward.finish_score(plain.merged({"stars": 7}, true)) == base + 36, "the Worlds is worth more than an Open")
	_expect(FloAward.finish_score(plain.merged({"at": 40.0}, true)) == base + 13 and FloAward.finish_score(plain.merged({"at": 570.0}, true)) == base + 10, "so is the first minute, and the last one")
	_expect(FloAward.finish_score(plain.merged({"comeback": true}, true)) == base + 15, "and a finish from behind on points")
	state.bout_results.clear()
	var rivals: Array[Dictionary] = FloAward.nominees(state, FloAward.SUBMISSION, "Me", 60)
	_expect(rivals.size() == FloAward.CANDIDATES and FloAward.player_place(rivals) == 0 and " on " in str(rivals[0]["gym"]) and "," in str(rivals[0]["detail"]), "the roster has its finishes of the year, each with the hold, who tapped, the minute and the event")
	_expect(str(FloAward.nominees(state, FloAward.SUBMISSION, "Me", 60)[0]["detail"]) == str(rivals[0]["detail"]), "and the same year tells the same ones")
	state.bout_results.push_front({"season": state.year, "finish": plain.merged({"overall": 60, "stars": 1}, true)})
	state.bout_results.push_front({"season": state.year, "finish": plain.merged({"overall": 99, "subbed": 0, "stars": 7, "at": 20.0, "comeback": true}, true)})
	var mine: Array[Dictionary] = FloAward.nominees(state, FloAward.SUBMISSION, "Me", 60)
	_expect(FloAward.player_place(mine) == 1 and mine.filter(func(row: Dictionary) -> bool: return bool(row["is_player"])).size() == 1 and "from behind" in str(mine[0]["detail"]), "his best finish of the season runs, once: on the best of the Worlds in 20 seconds from behind, it wins")
	var young: Array[Dictionary] = FloAward.nominees(state, FloAward.BREAKTHROUGH, "Me", 86)
	_expect(young.size() > 1 and young.all(func(row: Dictionary) -> bool: return bool(row["new"])) and FloAward.player_place(young) == 1, "the breakthrough is voted among those who arrived this season, and in his first one he runs")
	var report := CareerWeek.MonthReport.new()
	var followers: int = state.followers
	FloAward.close_season(state, "Me", 86, report)
	_expect(int(report.income[str(FloAward.LINES[FloAward.SUBMISSION])]) == FloAward.SIDE_PRIZE and int(report.income[str(FloAward.LINES[FloAward.BREAKTHROUGH])]) == FloAward.SIDE_PRIZE and state.followers == followers + FloAward.WINNER_FOLLOWERS + 2 * FloAward.SIDE_FOLLOWERS, "winning the three pays the three")
	_expect(int(FloAward.last(state, FloAward.SUBMISSION)["place"]) == 1 and "Submission of the Year" in str(state.feed[2]["text"]) and "Grappler of the Year" in str(state.feed[0]["text"]), "each one kept and told, the main one on top")
	state.year += 1
	state.circuit.get_or_add("rookies", []).append(CareerRoster.all()[10].merged({"id": "old_r%d" % state.year, "name": "Late Bloomer", "born": state.year - 35}, true))
	var next: Array[Dictionary] = FloAward.nominees(state, FloAward.BREAKTHROUGH, "Me", 86)
	_expect(FloAward.player_place(next) == 0 and next.size() == 1 and str(next[0]["name"]) == "Late Bloomer" and int(next[0]["age"]) == 35, "in his second season he is nobody's breakthrough; who arrived this year is, at any age")
	state.circuit["rookies"].pop_back()
	state.year -= 1
	var stats := BoutStats.new()
	stats.clock(95.0)
	stats.finish(0, "submission", false, PackedInt32Array([1, 0]))
	_expect(is_equal_approx(stats.elapsed, 95.0) and stats.came_back, "the bout keeps its minute and whether the winner had been behind")


func _move(stats: BoutStats, fighter: int, tag: String, state: String, blue_track: String) -> void:
	## One finished route, as the arena records it.
	stats.completed(fighter, tag, str(stats.path[-1]["state"]) if not stats.path.is_empty() else "NEUTRAL")
	stats.settled(state, blue_track)


func _names(stats: BoutStats, fighter: int) -> Array:
	return PerformanceMeter.ledger(stats, fighter).map(func(entry: Dictionary) -> String: return entry["name"])


func _test_tournament() -> void:
	var stats := BoutStats.new()
	_expect(CareerResults.performance(false, "points", stats) == "D", "baseline grade")
	stats.settled("NEUTRAL", "A")
	_move(stats, 0, RouteTags.TAKEDOWN, "GROUND_HALFGUARD", "A")
	_move(stats, 0, RouteTags.PASS, "GROUND_SIDECTRL", "A")
	stats.clock(20.0)
	stats.add(0, "blocks", 3)
	_expect(CareerResults.performance(false, "points", stats) == "B", "good performances pay even in defeat")
	_expect(CareerResults.performance(true, "submission", stats) == "A+", "and a finish on top of them is the best grade")
	_expect(CareerResults.performance(false, "forfeit", stats).is_empty(), "no grade for quitting")
	var career := CareerState.new_career()
	var cash: int = career.cash
	var result := CareerResults.apply_bout(career, CareerCalendar.events_in(2026, 1)[0], _cup(2), true, "points", 750, "Rival", null, stats)
	_expect(result.grade == "A" and result.net() == 1450 and career.cash == cash + result.net(), "grade and fight bonus paid once")
	_expect(career.bout_results[0]["grade"] == "A" and is_equal_approx(result.grade_score, PerformanceMeter.final_score(stats, 0, true, "points")), "grade recorded, with the score behind it")
	_test_performance_meter()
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
	var ufc: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufcopen_2026_3")  # purse rules kept with the builder
	var cup: CareerTournament = CareerTournament.create(ufc, 60, "NA")
	var summary: CareerResults.Summary = CareerResults.apply_bout(state, ufc, cup, true, "submission", 6, "Ryan Cole")
	_expect(summary.net() == 6 and state.cash == 606 and summary.earnings.keys() == ["FIGHT BONUS"], "UFC BJJ Open: no per-bout purse, only the fight bonus")
	_expect(summary.followers == 150 and state.season_subs == 1, "submission win followers")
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
	state.sponsors = {"tatami": CareerSponsorship.new_deal(CareerCatalog.sponsor("tatami"), 300, state.stamp())}
	var contract_cup: CareerTournament = _cup(8)
	var first: CareerResults.Summary = CareerResults.apply_bout(state, ufc, contract_cup, true, "points", 3, "A")
	var second: CareerResults.Summary = CareerResults.apply_bout(state, ufc, contract_cup, true, "points", 3, "B")
	_expect(first.earnings.get("TATAMI FIGHTWEAR QUEST") == 300 and not first.earnings.has("SPONSOR BONUS"), "the first win finishes the brand's quest, the only thing a brand pays")
	_expect(second.earnings.get("TATAMI FIGHTWEAR QUEST") == 330 and CareerImage.mood(state.sponsors["tatami"]) == 2, "the next win finishes the next one-win quest and the brand gets happier")
	var beaten: CareerState = CareerState.new_career()
	var loss: CareerResults.Summary = CareerResults.apply_bout(beaten, ufc, CareerTournament.create(ufc, 60, "NA"), false, "decision", 3, "Y")
	_expect(loss.followers == CareerResults.LOSS_FOLLOWERS, "a loss costs followers once")
	var rival: CareerTournament.Entrant = CareerTournament.Entrant.new()
	rival.overall = 75
	_expect(CareerResults.opponent_level(state, rival, 60) == 4, "a stronger opponent fights at a higher AI level")


func _check_two_rankings(session: CareerSession, ranking: CareerRankingTab) -> void:
	## Operator 19/12/2026: "o ranking é só da minha categoria, faça dois rankings também o
	## da ibjjf e o da flograppling".
	var own: String = session.profile.division_name()
	_expect(ranking.board == 0 and ranking.shown_division() == own, "it opens on the IBJJF table of the athlete's division")
	var top: Dictionary = ranking.shown_rows()[0]
	_expect(not top.has("sponsor"), "ranking rows do not load sponsorships")
	var line: Control = ranking.table_rows[0]
	var columns: Array[Node] = line.find_children("*", "Label", false, false)
	_expect(columns.size() == 8 and is_equal_approx(columns[3].position.x - columns[2].get_rect().end.x, 10.0), "academy uses the full column")
	_expect(not bool(top["is_player"]) and "-" in str(top["record"]) and int(top["overall"]) >= 62, "a roster athlete has a record and a rating: %s" % str(top))
	ranking.step(0, 1)
	_expect(ranking.shown_division() != own and IbjjfRanking.player_position(ranking.shown_rows()) == 0 and ranking.table_rows.size() == mini(CareerRankingTab.TABLE_ROWS, ranking.shown_rows().size()), "◀ ▶ shows another division, without the athlete")
	ranking.step(1, 0)
	_expect(ranking.board == 1 and ranking.shown_division() != own, "▲ ▼ changes to FloGrappling and keeps the division")
	ranking.division_index = ranking.division_names().size() - 1
	ranking.refresh()
	var everyone: Array[Dictionary] = ranking.shown_rows()
	_expect(ranking.shown_division() == CareerRankingTab.POUND_FOR_POUND and everyone.size() == CareerRoster.circuit(session.state).size() + 1 and FloRanking.leaderboard(session.state, "Me", own, own).size() == CareerRoster.in_division(own, session.state).size() + 1, "pound for pound holds every division and the athlete")
	var before: int = session.state.flo_points
	session.state.flo_points += FloRanking.win_points(80) + FloRanking.medal_points(1, 4)
	_expect(session.state.flo_points == before + 35 + 160, "a win over an 80 and a Grand Slam gold are 195 FloGrappling points")
	var state: CareerState = CareerState.new_career()
	state.flo_points = 100
	var first_middle: String = str(CareerRoster.in_division("MIDDLE")[0]["id"])
	state.roster_log[first_middle] = {"w": 1, "l": 0, "flo": 60, "ibjjf": []}
	FloRanking.new_year(state)
	_expect(state.flo_points == 50 and int(state.roster_log[first_middle]["flo"]) == 30, "the new year keeps half of everyone's points")
	_expect(CareerRoster.record_of(state, CareerRoster.in_division("MIDDLE")[0]).x == int(CareerRoster.in_division("MIDDLE")[0]["wins"]) + 1, "a bout won in the career joins his record")
	_expect(int(CareerState.from_dict(state.to_dict()).roster_log[first_middle]["flo"]) == 30, "the roster's career is saved")
	session.state.flo_points = before
	_test_grappler_of_the_year()
	_test_grand_prix()
	# Operator 25/12/2026: the nominees as a list, like the 2K's ladder and FloGrappling's.
	ranking.board = CareerRankingTab.AWARD_BOARD
	ranking.refresh()
	var nominees: Array[Dictionary] = ranking.shown_rows()
	_expect(nominees.size() == FloAward.CANDIDATES and ranking.table_rows.size() == FloAward.CANDIDATES and int(nominees[0]["points"]) == int(nominees[0]["votes"]) and nominees[0].has("record") and nominees[0].has("overall") and ranking.shown_division() == "GRAPPLER OF THE YEAR", "the fourth table lists the ten nominees with record, rating and votes")
	for award: String in ["BREAKTHROUGH GRAPPLER", "SUBMISSION OF THE YEAR"]:
		ranking.step(1, 0)
		_expect(ranking.shown_division() == award and not ranking.shown_rows().is_empty() and ranking.table_rows.size() == ranking.shown_rows().size(), "then the nominees for " + award)
	ranking.step(1, 0)
	_expect(ranking.board == 0 and ranking.shown_division() == own, "▼ past them is back on the IBJJF table of his division")
	ranking.board = 0
	_check_absolute_ranking(session, ranking)
	ranking.division_index = -1
	ranking.refresh()


func _check_absolute_ranking(session: CareerSession, ranking: CareerRankingTab) -> void:
	## Operator 19/12/2026: "tem que ter ABS no ibjjf que é o equivalente ao P4P na
	## flograppling". An Absolute medal counts there and no longer in the weight division.
	var state: CareerState = session.state
	var kept: Array[Dictionary] = state.ibjjf_results.duplicate(true)
	ranking.division_index = ranking.division_names().size() - 1
	ranking.refresh()
	var rows: Array[Dictionary] = ranking.shown_rows()
	_expect(ranking.shown_division() == IbjjfRanking.ABSOLUTE and rows.size() == CareerRoster.circuit(session.state).size() + 1 and IbjjfRanking.player_position(rows) > 0, "ABSOLUTE comes after the last division, with every athlete and the player")
	var leader: Dictionary = rows[0]
	_expect(int(leader["age"]) >= 18 and int(leader["potential"]) >= int(leader["overall"]), "a row has the age and the potential: %s" % str(leader))
	state.ibjjf_results = [{"season": state.year, "placement": 1, "stars": 4, "event": "GRAND SLAM ABSOLUTE", "absolute": true}, {"season": state.year, "placement": 3, "stars": 1, "event": "OPEN", "absolute": false}]
	_expect(IbjjfRanking.athlete_points(state.ibjjf_results, state.year) == 3 and IbjjfRanking.athlete_points(state.ibjjf_results, state.year, true) == 108, "the Absolute gold scores on its own table, the bronze on the division's")
	var old_save: Dictionary = state.to_dict()
	for result: Dictionary in old_save["ibjjf_results"]:
		result.erase("absolute")
	_expect(bool(CareerState.from_dict(old_save).ibjjf_results[0]["absolute"]) and not bool(CareerState.from_dict(old_save).ibjjf_results[1]["absolute"]), "a save from before tells the Absolute medal by the event's name")
	_expect(IbjjfRanking.open_share(60.0) < 0.05 and is_equal_approx(IbjjfRanking.open_share(110.0), 0.5), "a rooster barely scores in the open class, an ultra heavy does")
	state.ibjjf_results = kept


func _test_fight_style() -> void:
	## Operator 19/12/2026: "vamos montar um estilo com base nisso, tem que ser detalhista
	## nesse ponto", "os que estão em rankings mais altos não podem usar kits genericos".
	var roster: Array[Dictionary] = CareerRoster.all()
	_expect(roster.all(func(row: Dictionary) -> bool: return int(row["style"]["attack"][0]) + int(row["style"]["attack"][1]) + int(row["style"]["attack"][2]) == 100 and row["style"]["signature"].size() <= 2), "every athlete of the roster has a style")
	_expect(roster.filter(func(row: Dictionary) -> bool: return bool(row["style"]["profiled"])).size() >= 40, "many of them read from their own fights")
	var legs: Dictionary = {"profiled": true, "finish": 80, "attack": [5, 15, 80], "subbed": 10, "weak": [0, 100, 0], "back": 5, "signature": ["inside heel hook", "kneebar"], "temper": "provocative"}
	var points: Dictionary = {"profiled": true, "finish": 10, "attack": [34, 33, 33], "subbed": 60, "weak": [34, 33, 33], "back": 60, "signature": ["rear naked"], "temper": "respectful"}
	var plain: GamePlan = GamePlan.for_archetype("guard_player")
	var read: Dictionary = {"tendencies": {"sub_leg": 95, "pass": 20, "pace": 85}, "trust": 100}
	var hunter: GamePlan = GamePlan.for_archetype("guard_player", {}, read)
	_expect(hunter.weight("sub_leg") > plain.weight("sub_leg") * 1.5 and hunter.weight("pass") < plain.weight("pass") and hunter.pace < plain.pace and hunter.weight("sweep") == plain.weight("sweep"), "a leg finisher dives on legs, sooner, and passes less")
	_expect(GamePlan.for_archetype("guard_player", {}, legs).weight("sub_leg") == plain.weight("sub_leg"), "no tendencies read, the build's plan")
	var rival: CareerTournament.Entrant = CareerTournament.Entrant.new()
	rival.archetype = "guard_player"
	rival.overall = 78
	rival.name = "Test Rival"
	rival.style = legs
	var grown: Dictionary = rival.ratings()
	_expect(CafArchetype.overall(grown) == 78 and int(grown["bottom_offense"]) > int(grown["takedown_offense"]), "a rival is his build at his overall: %s" % str(grown))
	_expect(rival.attributes().style == legs, "the bout and the simulation get his style")
	_expect(FightStyle.signs(legs) == PackedStringArray(["leg_locker", "chain_attacker", "escape_artist"]) and FightStyle.signs(points) == PackedStringArray(["back_taker"]), "his fights point to his traits")
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	_expect(CareerTournament.rival_traits(rival, 2, rng).has("leg_locker"), "and he has the first of them at a big event")
	var scouted: String = FightStyle.scouting(legs, "guard_player")
	_expect("INSIDE HEEL HOOK" in scouted and "80%" in scouted and "SWEEPS" in FightStyle.scouting({}, "guard_player"), "the fight day screen names what he likes and his submissions: %s" % scouted)
	var kits: Dictionary = RivalSponsors.kits_of(CareerState.new_career(), "middle_21")
	_expect(EventKits.dress(kits, "ufc_bjj", true)["rashguard_kit"] != kits["rashguard_kit"] and EventKits.dress(kits, "ufc_bjj_opens", true) == kits, "at the bowl everyone wears the event's kit, at the Opens his own")


func _test_relations() -> void:
	## Operator 19/12/2026: "faça eles interagirem entre si e com nosso lutador, propondo
	## desafios, ou virando rivais ou virando amigos".
	var state: CareerState = CareerState.new_career()
	state.followers = 2000
	var roster: Array[Dictionary] = CareerRoster.in_division("MIDDLE", state)
	var loud: CareerTournament.Entrant = CareerTournament.Entrant.new()
	loud.roster_id = str(roster[0]["id"])
	loud.name = str(roster[0]["name"])
	loud.style = {"temper": "provocative"}
	var kind: CareerTournament.Entrant = CareerTournament.Entrant.new()
	kind.roster_id = str(roster[1]["id"])
	kind.name = str(roster[1]["name"])
	kind.style = {"temper": "respectful"}
	_expect(CareerRelations.after_bout(state, loud, true, "submission") == 0 and CareerRelations.of(state, loud.roster_id) == -25, "submitting a provocative athlete cools things, with no followers yet")
	CareerRelations.spoke(state, loud.name, false)
	_expect(CareerRelations.standing(CareerRelations.of(state, loud.roster_id)) == "RIVAL" and "RIVAL" in CareerRelations.tag(state, loud.roster_id), "a callout after it makes him a rival")
	for bout: int in range(3):
		CareerRelations.after_bout(state, kind, false, "points")
	_expect(CareerRelations.standing(CareerRelations.of(state, kind.roster_id)) == "FRIEND", "three hard bouts with a respectful one make a friend")
	var taunt: Dictionary = CareerRelations.taunt(state, loud, true)
	_expect(str(taunt.get("act", "")) == "taunt" and CareerRelations.taunt(state, kind, true).get("act") == "friend", "friends and rivals have distinct messages")
	for choice: String in ["shake", "clap", "rally"]:
		var result := CareerResults.Summary.new()
		result.roster_id = kind.roster_id
		var start := CareerRelations.of(state, kind.roster_id)
		CareerRelations.apply_gesture(state, result, choice)
		CareerRelations.apply_gesture(state, result, "shake")
		_expect(result.gesture == choice and result.followers == result.gesture_fans and result.followers > 0, "one gesture reward per bout")
		_expect(CareerRelations.of(state, kind.roster_id) == start + result.gesture_relation and (result.gesture_relation < 0) == (choice == "rally"), "rapport follows the gesture")
		state.relations[kind.roster_id] = start
	var invite: Dictionary = CareerRelations.weekly(state)
	_expect(str(invite.get("act", "")) == "challenge" and str(invite["outlet"]) == loud.name and CareerRelations.weekly(state).is_empty(), "the rival challenges, and no other athlete writes for three weeks")
	CareerMedia.add_invite(state, invite)
	var followers: int = state.followers
	CareerMedia.resolve_invite(state, str(invite["id"]), true)
	_expect(str(state.challenge.get("id", "")) == loud.roster_id and state.followers == followers, "accepting keeps the challenge for their next bracket")
	var slam: CareerCalendar.CareerEvent = null
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, month):
			slam = event if event.org == "IBJJF" and event.stars == 1 and slam == null else slam
	var cup: CareerTournament = CareerTournament.create(slam, 60, "BTT", "Me", 80.0, 0, state)
	_expect(cup.entrants.any(func(entrant: CareerTournament.Entrant) -> bool: return entrant.roster_id == loud.roster_id), "and he is in the player's next bracket of the division, even at an Open")
	_expect(CareerRelations.after_bout(state, loud, true, "points") == CareerRelations.RIVAL_WIN + CareerRelations.CHALLENGE_WIN and state.challenge.is_empty(), "beating the rival who challenged pays both")
	state.week += 3
	var friendly: Dictionary = CareerRelations.weekly(state)
	_expect(str(friendly.get("act", "")) == "challenge", "the rival calls again once the challenge is settled")
	state.relations[loud.roster_id] = 0
	state.athlete_message_stamp = -99
	friendly = CareerRelations.weekly(state)
	_expect(str(friendly.get("act", "")) in ["seminar", "camp"] and str(friendly["outlet"]) == kind.name, "the friend invites: %s" % str(friendly.get("act", "")))
	var slots: PackedStringArray = state.slots.duplicate()
	var cash: int = state.cash
	CareerMedia.add_invite(state, friendly)
	CareerMedia.resolve_invite(state, str(friendly["id"]), true)
	_expect(state.slots == slots and (state.cash > cash or CareerRelations.camp_bonus(state) > 0.0), "a seminar pays and a week of camp is worth more, and neither takes a block")
	_expect(CareerTraining.block_worth(state, 0) == 1.0 + CareerRelations.camp_bonus(state), "the camp bonus is on every training block of the week")
	var pair: Array[Dictionary] = CareerRelations.feud(state)
	_expect(pair.size() == 2 and pair[0]["division"] == pair[1]["division"] and pair[0]["gym"] != pair[1]["gym"], "the month's feud is between two of a division, from different academies")
	var posts: int = state.feed.size()
	CareerRelations.monthly(state)
	_expect(state.feed.size() == posts + 1 and state.feud.size() == 2, "FloGrappling News tells it")
	var again: CareerState = CareerState.from_dict(state.to_dict())
	_expect(again.relations == state.relations and again.feud == state.feud and again.partner_until == state.partner_until, "relations, feud and camp are saved")
	var plan: PackedStringArray = state.slots.duplicate()
	state.invites.clear()
	CareerMedia.weekly_invites(state)
	_expect(state.slots == plan, "no athlete's message holds the week")


func _test_circuit() -> void:
	## Operator 19/12/2026: "overall descem e sobem conforme a idade", "peak age", "a cada
	## ano vão surgindo novos lutadores no circuito, alguns se aposentam", "nosso atleta
	## envelhece também".
	_expect(CareerCircuit.peak_age("ROOSTER", "wrestler") == 26 and CareerCircuit.peak_age("ULTRA HEAVY", "guard_player") == 31, "the peak comes with the division and the style")
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	_expect(CareerCircuit.drift(22, 28, rng) > 0 and CareerCircuit.drift(31, 28, rng) == -1 and CareerCircuit.drift(36, 28, rng) == -3, "up before the peak, down faster after it")
	_expect(not CareerCircuit.retires(32, 50, rng) and CareerCircuit.retires(40, 90, rng), "nobody retires before 33 and everyone at 40")
	_expect(CareerCircuit.grade(92) == "A+" and CareerCircuit.grade(60) == "D", "the potential as a letter")
	var state: CareerState = CareerState.new_career()
	var profile: CafProfile = CafProfile.new()
	profile.career_build = true
	var first: Array[Dictionary] = CareerRoster.all(state)
	_expect(first.size() == CareerRoster.all().size() + CareerRoster.divisions().size() and state.circuit["rookies"].all(func(row: Dictionary) -> bool: return FloAward.arrived(state, row)) and first.all(func(row: Dictionary) -> bool: return int(row["age"]) >= 18 and int(row["age"]) <= 46 and int(row["potential"]) >= int(row["overall"])), "the first season is the file, each with an age and a potential")
	var young: Dictionary = first.filter(func(row: Dictionary) -> bool: return int(row["age"]) <= 23 and int(row["potential"]) > int(row["overall"]) + 3)[0]
	var before: Dictionary = profile.ratings()
	var technique: int = int(before["submission_offense"])
	for year: int in range(12):
		state.year += 1
		CareerCircuit.new_year(state, profile)
	var later: Array[Dictionary] = CareerRoster.all(state)
	var ids: Array = later.map(func(row: Dictionary) -> String: return str(row["id"]))
	var retired: Array = state.circuit["retired"]
	_expect(not retired.is_empty() and retired.all(func(id: String) -> bool: return not id in ids), "twelve years retire some, and they leave the circuit")
	_expect(state.circuit["rookies"].size() == retired.size() + CareerRoster.divisions().size() and later.all(func(row: Dictionary) -> bool: return int(row["age"]) < CareerCircuit.RETIRE_AGE), "a rookie takes each place and nobody is 40")
	for division: String in CareerRoster.divisions():
		_expect(later.filter(func(row: Dictionary) -> bool: return str(row["division"]) == division).size() == CareerRoster.all().filter(func(row: Dictionary) -> bool: return str(row["division"]) == division).size() + 1, "%s still has its roster and the newcomer of the first season" % division)
	var grown: Array[Dictionary] = later.filter(func(row: Dictionary) -> bool: return row["id"] == young["id"])
	_expect(grown.is_empty() or (int(grown[0]["overall"]) > int(young["overall"]) - 4 and int(grown[0]["overall"]) <= int(young["potential"])), "a young athlete grew towards his potential, never past it")
	var old_one: Dictionary = first.filter(func(row: Dictionary) -> bool: return int(row["age"]) >= 30)[0]
	var aged: Array[Dictionary] = later.filter(func(row: Dictionary) -> bool: return row["id"] == old_one["id"])
	_expect(aged.is_empty() or (int(aged[0]["overall"]) < int(old_one["overall"]) and int(aged[0]["ibjjf_base"]) < int(old_one["ibjjf_base"])), "one past his peak lost rating and ranking points")
	_expect(state.feed.any(func(post: Dictionary) -> bool: return "circuit" in str(post["text"]) or "circuito" in str(post["text"])), "the turn of the year tells who left and who arrived")
	var again: CareerState = CareerState.from_dict(state.to_dict())
	_expect(str(CareerRoster.all(again)) == str(later), "the circuit is saved: a reloaded career has the same athletes")
	var slam: CareerCalendar.CareerEvent = null
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, month):
			slam = event if event.org == "IBJJF" and event.stars >= 4 else slam
	var cup: CareerTournament = CareerTournament.create(slam, 80, "BTT", "Me", 80.0, 0, state)
	_expect(cup.entrants.any(func(entrant: CareerTournament.Entrant) -> bool: return not entrant.roster_id.is_empty()), "a Grand Slam of that year has roster athletes")
	_expect(cup.entrants.all(func(entrant: CareerTournament.Entrant) -> bool: return entrant.roster_id.is_empty() or entrant.roster_id in ids), "a bracket of that year only calls who is still on the circuit")
	var after: Dictionary = profile.ratings()
	var fresh: CafProfile = CafProfile.new()
	fresh.career_build = true
	_expect(state.age() == 33 and int(after["strength"]) < int(before["strength"]) and int(after["cardio"]) < int(before["cardio"]) and int(after["submission_offense"]) == technique, "the player's physical ratings fall past his peak, technique stays: %s" % str(profile.age_wear))
	_expect(profile.rating_cap("strength") == fresh.rating_cap("strength") - int(profile.age_wear["strength"]), "and their ceiling comes down with them")
	_expect(not CafProfile.from_dict(profile.to_dict()).age_wear.is_empty(), "the wear is saved with the fighter")


func _test_media() -> void:
	var state: CareerState = CareerState.new_career()
	state.followers = 450
	state.month = 2
	state.week = 2  # stamp 5: podcasts call every 5 weeks
	CareerMedia.weekly_invites(state)
	var podcast: Dictionary = {}
	for invite: Dictionary in state.invites:
		if str(invite["kind"]) == "podcast":
			podcast = invite
	_expect(not podcast.is_empty(), "400+ followers brings a podcast invite (every 5 weeks)")
	_expect(state.invites.size() == 1, "a routine podcast and sponsor offer do not pile up in the same week")
	var before: int = state.followers
	CareerMedia.resolve_invite(state, str(podcast["id"]), false)
	_expect(state.followers == before + 280 and state.rival_name != "", "trash talk: big followers and a rival")
	var sponsor: Dictionary = CareerMedia.sponsor_offer(state, "tatami")
	sponsor["id"] = "renewal_tatami_0"  # only a renewal still arrives as a message
	state.invites.append(sponsor)
	CareerMedia.resolve_invite(state, str(sponsor["id"]), true)
	_expect(state.sponsors.has("tatami") and str(state.sponsors["tatami"]["id"]) == "tatami", "signed sponsor joins the deals")
	_expect(not CareerWeek.month_forecast(state).income.has("TATAMI FIGHTWEAR") and CareerSponsorship.quest_pay(CareerCatalog.sponsor("tatami"), state.sponsors["tatami"]) == roundi(int(sponsor["monthly"]) * CareerImage.pay_factor(state.sponsors["tatami"])), "a brand pays by quest, not by month")
	_expect(not CareerMedia.sponsor_offer(state, "adidas").is_empty(), "another category is open")
	_expect(CareerMedia.sponsor_offer(state, "streetx").is_empty(), "no second FIGHTWEAR sponsor of the same tier")
	_expect(CareerMedia.contract_offers(state, 1).is_empty(), "no contracts without followers and wins")
	state.followers = CareerMedia.CONTRACT_FOLLOWERS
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
	## Operator 03/12/2026: submission wins + events fought + followers earn an
	## invitation to a UFC BJJ card.
	var state: CareerState = CareerState.new_career()
	state.month = 2
	state.week = 1
	state.career_subs = CareerUfcInvite.SUB_WINS
	for index: int in range(CareerUfcInvite.EVENTS):
		state.fought_events.append("event_%d" % index)
	state.followers = CareerUfcInvite.FOLLOWERS - 1
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.is_empty() and not CareerUfcInvite.met(state), "one mark short: no invitation")
	state.followers = CareerUfcInvite.FOLLOWERS
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.is_empty(), "submissions, followers and completed events without gold earn no fight offer")
	state.bout_results.append({"event": "ADCC TRIALS", "placement": 1, "won": true})
	_expect(CareerUfcInvite.next_card(state).id == "ufccard_2026_2", "the next card is this month's while it is still ahead")
	CareerUfcInvite.weekly_check(state)
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.size() == 1 and str(state.invites[0]["kind"]) == CareerUfcInvite.KIND, "the three marks bring one invitation")
	var stale: CareerState = CareerState.from_dict(state.to_dict())
	stale.month = 3
	var expired_id: String = str(stale.invites[0]["id"])
	var original_followers: int = stale.followers
	CareerMedia.resolve_invite(stale, expired_id, true)
	_expect(stale.invites.is_empty() and stale.ufc_invites.is_empty() and stale.followers == original_followers, "an expired fight offer cannot unlock a card or pay followers")
	var legacy: Dictionary = state.to_dict().duplicate(true)
	legacy["month"] = 3
	legacy["invites"][0].erase("expires_at")
	_expect(CareerState.from_dict(legacy).invites.is_empty(), "old saves remove fight invitations for past cards")
	var brand: Dictionary = CareerMedia.sponsor_offer(stale, "kingz")
	brand["id"] = "renewal_kingz_0"
	CareerMedia.add_invite(stale, brand)
	stale.month += 1
	CareerMedia.resolve_invite(stale, str(brand["id"]), true)
	_expect(stale.invites.is_empty() and stale.sponsors.is_empty(), "outdated sponsor offers cannot be signed")
	_expect(str(state.invites[0]["outlet"]) == "UFC BJJ" and str(brand["outlet"]) == "kingz", "the invitation is a message from the organization, the offer one from the brand")
	for sender: String in ["UFC BJJ", "kingz"]:
		var mark: Control = CareerStyle.sender_mark(sender, Vector2(80, 40))
		var textures: Array[Node] = mark.find_children("*", "TextureRect", true, false)
		var logo: TextureRect = mark as TextureRect if mark is TextureRect else textures[0] as TextureRect
		_expect(logo.texture.resource_path == str(CareerCatalog.sender(sender)["logo"]), "%s writes under its own logo" % sender)
		mark.free()
	var march_ufc_open: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufcopen_2026_3")
	state.registrations[march_ufc_open.id] = CareerSession.ENTERED
	var cash_before_accept: int = state.cash
	var followers: int = state.followers
	CareerMedia.resolve_invite(state, str(state.invites[0]["id"]), true)
	_expect(CareerUfcInvite.invited(state, "ufccard_2026_2") and state.is_free_agent() and state.followers == followers + 250, "accepting opens that card and raises followers")
	_expect(state.registrations.has(march_ufc_open.id) and state.cash == cash_before_accept, "an accepted invitation leaves the other entries alone (operator 16/12/2026)")
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.is_empty(), "a card is offered only once")
	state.week = 4
	_expect(CareerUfcInvite.next_card(state).id == "ufccard_2026_4", "in the card's own week the next one is two months on")
	var saved: CareerState = session.state
	session.state = state
	state.week = 1
	state.cash = 5000
	var booked: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufccard_2026_2")
	_expect(session.register_block_reason(booked) == "FIGHT CONFIRMED" and state.registrations.get(booked.id) == CareerSession.ENTERED, "accepted fight is automatically booked")
	_expect(not session.unregister(booked), "confirmed fight cannot be removed in the calendar")
	for open: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, 2) + CareerCalendar.events_in(state.year, 3):
		if open.id != booked.id:
			_expect(session.register_block_reason(open) != "LOCKED BY UFC BJJ FIGHT" and session.register_block_reason(open) != "LOCKED BY CONTRACT", "an invitation closes no other competition: " + open.name)
	state.week = booked.week
	_expect(session.fight_event().id == booked.id, "confirmed fight is ready for fight week")
	_expect(session.register_block_reason(CareerCalendar.event_by_id("ufccard_2026_4")).begins_with("INVITE ONLY"), "other cards still need their own invitation")
	state.fought_events.append(booked.id)
	state.registrations.erase(booked.id)
	state.month = 3
	state.week = 1
	_expect(session.register_block_reason(march_ufc_open) == "REGISTERED", "the Open entered before the invitation is still his after the card")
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
	declined.followers = CareerUfcInvite.FOLLOWERS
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
	state.slots = PackedStringArray(["drill", "", "", "", "rest"])
	state.sponsors = {"streetx": {"id": "streetx", "progress": 1}, "fuji_mats": {"id": "fuji_mats"}}
	state.sponsors["venum"] = {"id": "venum"}
	state.post("flo_news", "Old Venum partnership.", 0)
	CareerMedia.add_invite(state, {"id": "renewal_venum", "kind": "sponsor", "sponsor": "venum"})
	_expect(state.save(SAVE) == OK, "career saved")
	var loaded: CareerState = CareerState.load_saved(SAVE)
	_expect(loaded != null and loaded.cash == 1240 and loaded.date_text() == "2026 · M03 W2", "cash and date survive the save")
	_expect(loaded.slots[0] == "drill" and str(loaded.sponsors["streetx"]["id"]) == "streetx" and int(loaded.sponsors["streetx"]["quest"]["target"]) == 2, "slots and sponsors survive, and an old deal gets its first quest")
	_expect(loaded.feed.size() == 1 and loaded.feed[0] is Dictionary, "typed feed reloads")
	_expect(loaded.sponsors.size() == 1 and loaded.invites.is_empty() and loaded.unread_feed == 1, "retired sponsors (and Fuji Mats, now an event sponsor) leave with their messages, without affecting the unread tournament result")
	state.slots[1] = "seminar"
	state.save(SAVE)
	var resumed: CareerSession = CareerSession.continue_saved(SAVE, FIGHTER)
	_expect(resumed.state.slots == PackedStringArray(["drill", "", "", "", "rest"]), "loading releases an ineligible legacy job and keeps the other blocks")
	_expect(CareerSponsorship.quest_pay(CareerCatalog.sponsor("streetx"), resumed.state.sponsors["streetx"]) == 600, "legacy sponsor keeps the previously paid catalog rate")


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


func _has_text(panel: Node, wanted: String) -> bool:
	for label: Label in panel.find_children("*", "Label", true, false):
		if wanted in label.text:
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
	_expect(hub.header.cash_label.text == "600 MC" and hub.header.energy_label.text == "100" and hub.header.followers_label.text == "150", "header shows only cash, energy and followers")
	_expect("ADVANCE WEEK" in hub.footer_label.text.to_upper() and "MESSAGES" in hub.footer_label.text.to_upper(), "footer shows the DualSense prompts")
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
	_expect(session.state.slots[0].is_empty() and not picker.options.has("seminar") and picker.options.size() == CareerCatalog.ACTIONS.size() + 1, "opening shows training and recovery only")
	picker.options["drill"].pressed.emit()
	_expect(session.state.slots[0] == "drill" and hub.modals.is_empty(), "one step plans the block: nothing else is asked there (operator 17/12/2026)")
	training.slot_buttons[1].pressed.emit()
	(hub.modals[0] as CareerActivityModal).close()
	_expect(session.state.slots[1].is_empty(), "cancel preserves the block")
	training.slot_buttons[1].pressed.emit()
	(hub.modals[0] as CareerActivityModal).options["weights"].pressed.emit()
	_expect(session.state.slots[1] == "weights" and hub.modals.is_empty(), "strength is planned the same way")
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
	_expect(spent.weekly_energy == 45, "running the week spends the blocks' energy")
	# Operator 16/12/2026: nothing holds the week, neither a message nor a free block.
	_expect(session.state.invites.is_empty(), "no brand writes in the first week")
	CareerMedia.add_invite(session.state, CareerMedia._podcast(session.state, "mental_models", 100, 200))
	hub.advance_or_fight()
	var choice: CareerCampChoiceModal = hub.modals[0] as CareerCampChoiceModal
	_expect(choice != null and session.state.week == 1 and choice.play_button.has_focus(), "a camp with a block to play asks once: play it or simulate it")
	choice.simulate_button.pressed.emit()
	_expect(session.state.week == 2 and session.state.cash == 600 and session.state.invites.size() == 1, "an unanswered message and free blocks do not hold the week (weights block)")
	session.state.invites.clear()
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
	_expect((sim.counters["cash"]["value"] as Label).text == "600 MC", "the counters end on the new values")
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
	var wallet: int = 20 * CafProfile.MC_PER_POINT
	session.state.cash = wallet
	ratings.select(1)
	var key: String = ratings.selected_key()
	_expect(ratings.columns.selected == key and key == "cardio", "◀ ▶ move the cyan frame across the columns")
	_expect(ratings.selected_help.text == RatingGuide.explain("cardio") and "stamina" in ratings.selected_help.text, "the selected rating explains what it improves")
	for rating_key: String in CareerRatingsModal.keys():
		_expect(not RatingGuide.explain(rating_key).is_empty(), "rating %s has an explanation" % rating_key)
	var price: int = session.profile.next_upgrade_cost(key)
	var before: int = int(session.profile.ratings()[key])
	_expect(ratings.selected_price.text == "+1  ·  %s" % CareerStyle.money(price), "the bar quotes the next price")
	_expect(ratings.buy_selected(), "✕ adds +1")
	_expect(session.state.cash == wallet - price and int(session.profile.ratings()[key]) == before + 1, "✕ charges the quoted price from the career wallet")
	_expect(ratings.selected_value.text == "%d / %d  (+1)" % [before + 1, session.profile.rating_cap(key)], "career refreshes the rating, ceiling and pending point")
	_expect(ratings.columns.point_color(before, key) == CafRatingColumns.PENDING, "unconfirmed points are drawn cyan")
	_expect(ratings.pending_label.text == "PENDING  %s  ·  △ CONFIRM" % CareerStyle.money(price), "the corner shows the pending spend")
	_expect(not CafProfile.load_saved(session.profile_path).upgrades.has(key), "✕ alone saves nothing")
	_expect(ratings.buy_selected(), "✕ adds a second point")
	ratings.secondary()
	_expect(session.state.cash == wallet - price and session.profile.pending_upgrades(key) == 1, "□ removes the last pending point and refunds it")
	ratings.secondary()
	_expect(session.state.cash == wallet and int(session.profile.ratings()[key]) == before, "□ removes the first pending point too")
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
	_expect(session.state.cash == wallet - price and int(session.profile.upgrades[key]) == 1, "○ refunds the unconfirmed point")
	await _ratings_at_the_cap(hub)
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
	session.state.cash = 40 * CafProfile.MC_PER_POINT
	var natural_price: int = session.profile.trait_price("shot_specialist")
	_expect(shop.detail_action.text == "✕ BUY  %s" % CareerStyle.money(natural_price) and natural_price == 10 * CafProfile.MC_PER_POINT, "the bar quotes the natural price")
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
	training.followers_tile.pressed.emit()
	var directory: CareerGymModal = hub.modals[0] as CareerGymModal
	_expect(directory.teach_button != null and directory.find_children("*", "Button", true, false).size() == 1, "✕ on FOLLOWERS opens the academy: the classes, and no other gym to join")
	var music: SoundtrackPlayer = SoundtrackPlayer.find(hub.get_tree())
	_expect(music != null and not music.card_layer.visible, "an open modal hides the now-playing card")
	var teaching_quote: String = directory.teaching_forecast.text.trim_prefix("IF YOU OPT IN ").to_lower()
	_expect(directory.teaching_forecast.text.begins_with("IF YOU OPT IN THIS MONTH"), "the academy quotes the remaining month before opting in: " + directory.teaching_forecast.text)
	directory.teach_button.pressed.emit()
	_expect(session.state.teaching_at_gym, "teaching is on")
	_expect(directory.teaching_forecast.text.to_lower() == teaching_quote, "opting in applies the disclosed forecast")
	_expect(directory.teach_button.text == "STOP TEACHING" and training.slot_buttons.size() == CareerState.SLOT_COUNT, "the five blocks stay free and the same button stops the classes")
	directory.teach_button.pressed.emit()
	_expect(not session.state.teaching_at_gym, "teaching is off again")
	directory.close()
	session.state.followers = 2000
	for rating: String in session.profile.ratings():
		session.profile.upgrades[rating] = 15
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
		_expect(_contains_photo(calendar._inspector, CareerCalendarTab.UFC_BJJ_PHOTO), "UFC BJJ events show the UFC BJJ photo")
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
		if event.org == "IBJJF" and session.register_block_reason(event).is_empty():
			away = event
	calendar.show_day(CareerCalendarTab.day_of(away))
	_expect(calendar.focused_event != null and calendar.focused_event.id == away.id, "the cursor on an event fills the inspector")
	calendar._on_register(away)
	await process_frame
	_expect(hub.modals.size() == 1 and hub.modals[0] is CareerEntryModal, "an event opens the entry confirmation")
	var cash: int = session.state.cash
	var entry: CareerEntryModal = hub.modals[0] as CareerEntryModal
	_expect(root.gui_get_focus_owner() == entry.confirm_button and "FREE" in entry.confirm_button.text, "the cursor starts on CONFIRM ENTRY, with free entry")
	var adcc: CareerEntryModal = hub.open_modal(CareerEntryModal.create(hub, CareerCalendar.event_by_id("adccopen_2026_1"))) as CareerEntryModal
	await process_frame
	_press(&"ui_up")
	await process_frame
	_expect(root.gui_get_focus_owner() == adcc.absolute_button, "↑ reaches the Absolute of an ADCC Open")
	adcc.absolute_button.pressed.emit()
	_expect("FREE" in adcc.confirm_button.text, "the Absolute stays free: " + adcc.confirm_button.text)
	# Operator 19/12/2026: "em eventos do adcc deixa a escolha de lutar ou não com a rashguard".
	_expect(entry.shirt_button == null and adcc.shirt_button != null and "YES" in adcc.shirt_button.text.to_upper(), "only an ADCC entry asks about the rash guard, and it starts on (%s)" % adcc.shirt_button.text)
	adcc.shirt_button.pressed.emit()
	_expect(session.state.adcc_shirtless and "SHIRTLESS" in adcc.shirt_button.text.to_upper(), "✕ chooses to fight shirtless: " + adcc.shirt_button.text)
	var bare: GrapplingArena = GrapplingArena.new()
	bare.blue_shirtless = true
	_expect(ArenaSetup.bout_appearance(bare, {}, false, "").get(HumanClothes.SHIRTLESS, false) and not ArenaSetup.bout_appearance(bare, {}, true, "").has(HumanClothes.SHIRTLESS), "the athlete's bout look loses the shirt, the rival's keeps it")
	bare.free()
	adcc.shirt_button.pressed.emit()
	_expect(not session.state.adcc_shirtless, "and ✕ again puts it back on")
	# Operator 20/12/2026: "nos eventos de nogi da ibjjf podem usar calça legging ou não sempre nas cores permitidas".
	_expect(adcc.leggings_button != null and entry.leggings_button != null and "NO" in entry.leggings_button.text.to_upper(), "the IBJJF and the ADCC entries ask about leggings, and it starts without (%s)" % entry.leggings_button.text)
	entry.leggings_button.pressed.emit()
	_expect(session.state.ibjjf_leggings == "black" and "BLACK" in entry.leggings_button.text.to_upper(), "✕ puts black leggings on: " + entry.leggings_button.text)
	var kept: CareerState = CareerState.from_dict(session.state.to_dict())
	_expect(kept.ibjjf_leggings == "black", "and the save keeps them")
	var legged: GrapplingArena = GrapplingArena.new()
	legged.blue_leggings = "white"
	_expect(ArenaSetup.bout_appearance(legged, {}, false, "").get(HumanClothes.LEGGINGS, "") == "white" and not ArenaSetup.bout_appearance(legged, {}, true, "").has(HumanClothes.LEGGINGS), "the athlete's bout look gets the leggings, the rival's does not")
	legged.free()
	for colour: String in ["black", "white"]:
		var fabric := CompressionShorts.lycra(colour)
		_expect(fabric.specular_mode == BaseMaterial3D.SPECULAR_DISABLED and fabric.roughness > 0.9, "matte leggings")
	_expect(HumanClothes.leggings({"leggings": "pink"}) == "" and CompressionShorts.lycra("white").albedo_color.v > 0.8 and CompressionShorts.lycra("black").albedo_color.v < 0.1, "only the IBJJF's colours: black or white")
	entry.leggings_button.pressed.emit()
	entry.leggings_button.pressed.emit()
	_expect(session.state.ibjjf_leggings == "", "white, and then none again")
	adcc.close()
	await process_frame
	entry.confirm_button.pressed.emit()
	await process_frame
	_expect(session.state.registrations.has(away.id) and hub.modals.is_empty(), "✕ registers")
	var paid: int = cash - session.state.cash
	calendar._on_register(away)
	_expect(not session.state.registrations.has(away.id) and session.state.cash == cash, "✕ again unregisters and refunds %d" % paid)
	session.state.post("flo_news", "Tournament result", 80)
	session.state.invites.clear()
	var renewal: Dictionary = CareerMedia.sponsor_offer(session.state, "kingz")
	renewal["id"] = "renewal_kingz_0"
	CareerMedia.add_invite(session.state, renewal)
	hub.switch_tab(3)
	var office: CareerOfficeTab = hub.tabs[3] as CareerOfficeTab
	await process_frame
	_expect(CareerThreads.unread_count(session.state) >= 2 and hub.header.office_badge.visible, "the OFFICE badge counts unread messages and the ones to answer")
	_expect(not _contains_photo(office, "cj-post-interview.jpg") and _media_frame(office) == "", "messages are text, with no page artwork (operator 13/12/2026)")
	_expect(str(office.threads[0]["sender"]) == "kingz" and office.conversation.sender == "kingz", "the brand's offer opens first")
	office.thread_buttons[0].pressed.emit()
	office.conversation.reply_buttons[0].pressed.emit()
	_expect(session.state.sponsors.has("kingz") and session.state.invites.is_empty(), "the first ready reply signs the sponsor")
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
	_expect(said, "an empty message list says so")
	empty_hub.free()
	hub.switch_tab(4)
	var ranking: CareerRankingTab = hub.tabs[4] as CareerRankingTab
	_expect(ranking.table_rows.size() == CareerRankingTab.TABLE_ROWS, "the division table lists the top and the athlete")
	_check_two_rankings(session, ranking)
	_check_season_ranking(session)
	_expect(not CareerRankingTab.award_lines(session).is_empty(), "SEASON AWARDS replaces the real-athlete spotlights")
	hub.queue_free()
	await process_frame


func _test_podium_gear() -> void:
	## Operator 17/12/2026: sneakers and sunglasses are bought in the STORE ("os itens se
	## compram sim"), packed for the podium, and pay followers and the brand's trust.
	_expect(CareerGear.entries().is_empty() or ResourceLoader.exists(TripoVenueModel.ROOT + str(CareerGear.entries()[0]["asset"]) + ".glb"), "only gear with a model is on sale")
	var kits: int = CareerStore.items().size()
	CareerGear.extra = [
		{"id": "test_runner", "kind": "sneakers", "name": "Runner | Reebok", "brand": "reebok", "price": 2500, "asset": "props/gear-bag"},
		{"id": "test_shades", "kind": "eyewear", "name": "Shades | Oakley", "brand": "oakley", "price": 2000, "asset": "props/gear-bag"},
	]
	var session: CareerSession = _session()
	var state: CareerState = session.state
	var shoes: Dictionary = CareerStore.item("sneakers/test_runner")
	_expect(CareerStore.items().size() == kits + 2 and str(shoes["type"]) == "SNEAKERS", "the gear is on the shelves with the kits")
	_expect(CareerStore.kinds() == PackedStringArray(["rashguard", "trunks", "sneakers", "eyewear"]) and CareerStore.filtered("", "eyewear").size() == 3, "TYPE filters the four kinds")
	_expect(CareerStore.filtered("reebok", "sneakers").size() == 3 and CareerStore.filtered("oakley", "").size() == 3, "Reebok sneakers and Oakley sunglasses (operator 17/12/2026), two each and the test's")
	_expect(CareerGear.packed(session.profile, state).is_empty(), "an empty bag before the STORE")
	state.cash = 10000
	_expect(CareerStore.buy(state, shoes) and state.cash == 7500 and CareerStore.owns(state, shoes), "anyone buys the sneakers at full price")
	CareerStore.wear(session.profile, shoes)
	_expect(CareerStore.worn(session.profile, shoes) and session.profile.rashguard_kit.is_empty(), "packed in the bag, no kit touched")
	_expect(CareerGear.packed(session.profile, state).size() == 1, "the bag holds what was bought and packed")
	var reloaded: CafProfile = CafProfile.from_dict(session.profile.to_dict())
	_expect(str(reloaded.podium_gear.get("sneakers", "")) == "test_runner" and CafProfile.from_dict({}).podium_gear.is_empty(), "the bag survives a save, and an old save has none")
	var worn: Array[Dictionary] = CareerGear.packed(session.profile, state)
	var before: int = state.followers
	_expect(CareerGear.reward(state, worn, 120, CareerGear.PODIUM) == 12 and state.followers == before + 12, "no deal: 10% of the podium's followers")
	_expect(CareerGear.reward(state, [], 120, CareerGear.PODIUM) == 0, "nothing worn, nothing gained")
	state.sponsors["reebok"] = CareerSponsorship.new_deal(CareerCatalog.sponsor("reebok"), 1000, state.stamp())
	_expect(CareerGear.reward(state, worn, 120, CareerGear.PODIUM) == 30 and CareerImage.mood(state.sponsors["reebok"]) == 1, "the signed brand's sneakers: 25% and one step of trust")
	_expect(CareerGear.reward(state, worn, 100, CareerGear.INTERVIEW) == 20 and CareerImage.mood(state.sponsors["reebok"]) == 1, "the interview pays 20%, and trust grows once a month")
	state.sponsors.erase("reebok")
	state.sponsors["adidas"] = CareerSponsorship.new_deal(CareerCatalog.sponsor("adidas"), 1000, state.stamp())
	_expect(CareerGear.reward(state, worn, 120, CareerGear.PODIUM) == 0 and CareerImage.mood(state.sponsors["adidas"]) == 0, "a rival's sneakers pay nothing and cost nothing")
	state.gear_owned = PackedStringArray()
	_expect(CareerGear.packed(session.profile, state).is_empty(), "gear he does not own stays out of the bag")
	CareerGear.extra = []


func _test_store() -> void:
	## STORE (operator 02/12/2026): every kit is bought with cash; a deal with
	## the brand cuts the price by the deal level (LVL 1 -25%, LVL 2 -50%, LVL 3 free).
	var items: Array[Dictionary] = CareerStore.items()
	_expect(items.size() == CafRashKits.ids().size() + CafTrunksKits.ids().size() + CareerGear.entries().size(), "every kit, pair of sneakers and sunglasses is on sale")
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
	_expect(CareerStore.filtered("albino_and_preto", "trunks").size() == 4, "Albino & Preto: four shorts")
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
	var lxb_rashguards: Array[Dictionary] = CareerStore.filtered("levelxblack", "rashguard")
	_expect(lxb_rashguards.size() == 3 and CareerStore.filtered("levelxblack", "trunks").size() == 3, "LevelXBlack is back (operator 16/12/2026): three rash guards and three shorts")
	for entry: Dictionary in lxb_rashguards:
		_expect(CafRashKits.short_sleeves(str(entry["id"])), "%s exposes the fighter's forearms" % entry["key"])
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
	_expect(not CareerStore.buy(state, slide) and not CareerStore.owns(state, slide), "short of cash: no sale")
	state.cash = 6000
	_expect(CareerStore.buy(state, slide) and state.cash == 6000 - int(slide["price"]) and CareerStore.owns(state, slide), "buying pays the price")
	_expect(state.feed.all(func(post: Dictionary) -> bool: return str(post["outlet"]) in ["kingz", "open_mat"]), "a purchase stays out of the news")
	_expect(not CareerStore.buy(state, slide), "an owned item is not sold twice")
	CareerStore.wear(session.profile, slide)
	_expect(session.profile.rashguard_kit == "kingz_slide" and CareerStore.worn(session.profile, slide), "the bought kit is worn")
	session.profile.trunks_kit = "kingz"
	CareerStore.strip_unowned(state, session.profile)
	_expect(session.profile.trunks_kit == "" and session.profile.rashguard_kit == "kingz_slide", "kits not bought come off the career fighter")
	_expect(CareerState.from_dict(state.to_dict()).gear_owned == state.gear_owned, "owned gear saved")
	# Deal level: a quest done with the brand at its happiest raises it (16/12/2026).
	CareerSponsorship.sign(state, CareerCatalog.sponsor("kingz"), 900)
	state.sponsors["kingz"]["mood"] = CareerImage.MOOD_MAX
	var podium: CareerResults.Summary = CareerResults.Summary.new()
	podium.placement = 2
	for index: int in range(2):
		CareerSponsorship.record_bout(state, podium)
	_expect(CareerSponsorship.level(state, "kingz") == 2 and int(state.sponsors["kingz"]["monthly"]) == 1125, "two podiums with a happy brand: LVL 2 and a bigger fee")
	state.sponsors["kingz"]["level"] = 3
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
	session.state.cash = 6000  # a kit costs more than a new career holds (operator 17/12/2026)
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
	for _kind: int in range(CareerStore.kinds().size()):  # shorts, sneakers, sunglasses, then ALL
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
	_expect(hub.header.cash_label.text == CareerStyle.money(6000 - int(first["price"])), "the header shows the cash left")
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
	await _leave_fight_flow()
	CareerTournament.force_field = 0


func _leave_fight_flow() -> void:
	## Operator 18/12/2026: "remova o restart de todos os menu pause", "quit to main menu
	## não deveria existir [...] leave fight (o que faz o cara perder por desistência)".
	var session: CareerSession = _session()
	session.register(_find(CareerCalendar.events_in(2026, 1), "IBJJF"))
	session.begin_fight_day()
	var arena: GrapplingArena = (load("res://arena/grappling_arena.tscn") as PackedScene).instantiate()
	session.setup_arena(arena)
	CareerBoutExit.install(arena, session)  # as CareerHub.launch_bout does, before the tree
	root.add_child(arena)
	current_scene = arena
	arena.set_physics_process(false)
	await process_frame
	var menu: PauseMenu = arena.get_node("PauseMenu") as PauseMenu
	var losses: int = session.profile.losses
	menu.open()
	var texts: PackedStringArray = []
	for button: Button in menu.buttons:
		texts.append(button.text)
	_expect(texts == PackedStringArray(["RESUME", "MOVES", "LEAVE FIGHT"]), "a career bout pauses on RESUME, MOVES and LEAVE FIGHT (%s)" % ", ".join(texts))
	menu.choose(PauseMenu.LEAVE)
	_expect(paused and session.profile.losses == losses and menu.buttons[PauseMenu.LEAVE].text == "FORFEIT? CONFIRM", "the first ✕ only asks: leaving costs the bout")
	menu.choose(PauseMenu.LEAVE)
	await process_frame
	_expect(not paused and current_scene is CareerHub, "the second leaves for the career, unpaused")
	_expect(session.profile.losses == losses + 1 and session.last_summary != null and session.last_summary.method == "forfeit" and session.last_summary.event_over, "with a loss by forfeit, and the event over for him")
	current_scene.queue_free()
	await process_frame


func _fight_day_flow() -> void:
	var session: CareerSession = _session()
	var rio: CareerCalendar.CareerEvent = _find(CareerCalendar.events_in(2026, 1), "IBJJF")
	session.register(rio)
	session.state.invites.clear()
	var hub: CareerHub = _hub(session)
	await process_frame
	# Operator 30/11/2026: "devo ser capaz de realizar o camp, tá indo direto para as lutas".
	_expect("RUN CAMP" in hub.footer_label.text.to_upper() and session.advance_action() == "RUN CAMP", "event week: □ RUN CAMP first, not straight to the bouts")
	hub.run_week()  # the camp simulated (with a block to play, □ asks first)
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
	arena.ceremony.gesture = "clap"
	# Operator 24/12/2026: what the gesture was worth fades in with its icon as it is chosen.
	exit.say_gesture()
	var toast: GestureToast = exit.toast
	_expect(toast != null and toast.title.text == "APPLAUSE" and toast.worth.text == "+50 FOLLOWERS" and toast.rapport.text == "+10 RAPPORT" and toast.rapport.visible == (not session.cup.next_opponent().roster_id.is_empty()), "the toast names the gesture and what it moved")
	_expect(toast.find_children("*", "TextureRect", false, false).size() == 1 and CareerIcons.has("gesture_shake") and CareerIcons.has("gesture_clap") and CareerIcons.has("gesture_rally") and toast.modulate.a < 0.05 and toast.position.y > 172.0, "with its icon, starting transparent under the prompt")
	_expect(CareerRelations.gesture_worth("rally", true) == Vector2i(100, -15) and CareerRelations.gesture_worth("", true) == Vector2i.ZERO and GestureToast.show_on(exit, "", 0, 0, false) == null, "every gesture has its worth; none, no toast")
	var back: CareerHub = exit.finish()
	_expect(session.last_summary.gesture_fans == 50 and session.state.bout_results.front().get("gesture") == "clap", "the gesture reaches the official result")
	await process_frame
	_expect(back == null, "no career screen between the bout and the warm-up area (operator 13/12/2026)")
	_expect(session.last_summary.won and int(session.last_summary.earnings.get("FIGHT BONUS", 0)) == 6, "summary records the win")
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
		_expect(lobby._notice_label.text.is_empty() and (lobby.grade_bar != null) == (not session.last_summary.grade.is_empty()), "no gesture line left in the corner (operator 24/12/2026), and a graded bout brings its bar")
		if lobby.grade_bar != null:
			_expect(lobby.grade_bar.letter == session.last_summary.grade and "MC" in lobby.grade_bar.move_label.text and lobby.grade_bar.position.y > 540.0, "the bar of the bout at the bottom, with what the grade paid (operator 24/12/2026)")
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
			if lobby.activity == "sit_down":
				break
			lobby._physics_process(1.0 / 60.0)
		_expect(lobby.activity == "sit_down" and lobby.rig.current_clip() == CareerWarmupLobby.SIT_CLIP and root.get_camera_3d() == view, "he sits down on the bench, with the same camera")
		var before_seat: Vector2 = lobby._stroll.ground_point()
		lobby.rig.anim_player.seek(0.0, true)
		lobby._physics_process(0.016)
		_expect(lobby.activity == "sit" and lobby.rig.current_clip() == CareerWarmupLobby.SEAT_IDLE, "seated, he goes on in the chair idle")
		lobby.rig.advance_pose(1.0)  # past the blend into the idle
		var head_then: Vector3 = lobby.rig.get_bone_world_position("Bip Head")
		lobby.rig.advance_pose(1.0)
		_expect(lobby.rig.anim_player.is_playing() and lobby.rig.get_bone_world_position("Bip Head").distance_to(head_then) > 0.001, "he is not frozen on the bench (operator 16/12/2026)")
		var on_bench: Vector3 = WarmupArea.free_bench(lobby.way).affine_inverse() * lobby.rig.get_pelvis_world_position()
		_expect(on_bench.z > 0.0 and on_bench.z < 0.25 and absf(on_bench.x - WarmupArea.SEAT_OFFSET_M) < 0.05, "seated, his pelvis is over the seat and in front of the backrest (%s)" % str(on_bench))
		# Operator 13/12/2026: "quando eu coloco pra ver o bracket meu personagem não deveria congelar".
		lobby.see_bracket()
		_expect(lobby.bracket_open() and current_scene == lobby and not lobby.find_children("*", "CareerBracketView", true, false).is_empty(), "the board shows the bracket over the arena, with no career screen")
		_expect(lobby._stroll.is_physics_processing() and lobby.is_physics_processing() and lobby.activity == "sit", "behind the bracket he goes on as he was, not frozen")
		lobby.close_bracket()
		_expect(not lobby.bracket_open() and lobby._stroll.hold, "○ closes it and he is still seated")
		lobby.sit()
		_expect(lobby.activity == "stand_up" and lobby.rig.current_clip() == CareerWarmupLobby.SIT_CLIP, "△ again gets him up")
		lobby.rig.anim_player.seek(lobby.rig.anim_player.get_animation(CareerWarmupLobby.SIT_CLIP).length, true)
		lobby._physics_process(0.016)
		_expect(lobby.activity == "walk" and not lobby._stroll.hold, "on his feet he walks on")
		_expect(lobby._stroll.ground_point().distance_to(before_seat + Vector2(lobby._places["chair_facing"]) * CareerWarmupLobby.SEAT_TRAVEL_M) < 0.02, "and stands where he stood before sitting")
		_expect(lobby.find_children("*", "RichTextLabel", false, false).is_empty(), "no list of commands on the screen (operator 13/12/2026: \"tá sujando a tela\")")
		# Operator 15/12/2026: "se ela é pra aparecer direto pode deixar ela embaixo em todo percurso".
		for place: Vector2 in [Vector2.ZERO, WarmupArea.registrar_mark(way), mats.get_center(), way.exit_marks[0]]:
			lobby._stroll.stand_on(place)
			lobby._process(0.0)
			_expect(lobby.board.visible and lobby.board.shown()[0].act.is_valid() and lobby.board.shown()[0].text.contains(session.cup.mat_label()), "NEXT BOUT and its mat lead the board wherever he walks (%s)" % place)
		# Operator 18/12/2026: stretching and the bench are one line, WARM-UP AREA, and only
		# with a bout ahead.
		if way.shop_mark.is_finite():
			var shop := lobby.spot_at(way.shop_mark)
			_expect(shop != null and shop.prompt == "✕  STORE", "IBJJF shop prompt")
			shop.action.call()
			var store := lobby._store_layer.get_child(0) as CareerHub
			_expect(store.current_view() is CareerStoreTab and (store.current_view() as CareerStoreTab).cards[0].has_focus() and not lobby.board.visible and lobby._stroll.hold, "only the store opens over the venue")
			store._unhandled_input(_pad_press(JOY_BUTTON_B))
			_expect(lobby._store_layer == null and not lobby._stroll.hold, "back resumes the walk")
		var todo: Array = lobby.board.shown().map(func(quest: ArenaQuests.Quest) -> String: return quest.text)
		_expect(todo.has(LocalText.label("WARM-UP AREA")) and not todo.has(LocalText.label("STRETCH")) and not todo.has(LocalText.label("SIT")), "with a bout ahead the board has one WARM-UP AREA line: %s" % str(todo))
		# Operator 29/12/2026: "atalhos agora ficam no mini menu ações, não precisa mais ser no R1".
		lobby._unhandled_input(_pad_press(JOY_BUTTON_RIGHT_SHOULDER))
		_expect(not lobby.bracket_open(), "R1 is no shortcut any more")
		lobby.board.marked = 0
		lobby.board._unhandled_input(_pad_press(JOY_BUTTON_DPAD_RIGHT))
		lobby._process(0.0)
		_expect(lobby.bracket_open() and not lobby.board.visible, "▶ on NEXT BOUT opens the bracket, and the board leaves with it")
		lobby.close_bracket()
		lobby._process(0.0)
		_expect(not lobby.bracket_open() and lobby.board.visible, "○ closes it")
		_lobby_board(lobby)
		_lobby_shortcuts(lobby)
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
	final_arena.ceremony.highlight.sample(final_arena, 0.05)
	final_arena.ceremony.highlight.sample(final_arena, 0.05)
	final_exit.finish()
	var logged := CareerState.load_saved(session.save_path).bout_results[0]
	_expect(SubmissionHighlight.available(logged) and CareerRecordModal.bout_cells(logged)[-1] == "REPLAY", "the submission replay opens from the saved result")
	_expect(not session.state.bout_results[1].has("highlight"), "a result without a recording has no replay")
	if SubmissionHighlight.available(logged):
		DirAccess.remove_absolute(SubmissionHighlight.DIRECTORY + str(logged.highlight))
	await process_frame
	var awards: CareerPodiumCeremony = current_scene as CareerPodiumCeremony
	var stroll: VenueStroll = awards.get_node_or_null("VenueStroll") as VenueStroll if awards != null else null
	# The podium is where the hall lies under the mat he was called to (EventVenue.play_on).
	_expect(stroll != null and stroll.target.distance_to(VenueWalkway.for_rules(awards.official_arena.event_rules()).podium_mark) < 0.01, "the medallist walks from the mat to the podium first (operator 09/12/2026)")
	var errand: ArenaQuests = stroll.get_node_or_null("ArenaQuests") as ArenaQuests if stroll != null else null
	_expect(errand != null and errand.shown().size() == 2 and errand.current().act.is_valid() and errand.place_of(errand.current()).is_equal_approx(stroll.target), "and the board points at the podium (operator 18/12/2026: \"a hud de mini quests sumiu\")")
	if stroll != null:
		errand.step(1)
		root.push_input(_pad_press(JOY_BUTTON_DPAD_RIGHT))
		_expect(awards._bracket != null and stroll.hold and not awards._presenting, "▶ on FINAL BRACKET opens it before the medals")
		root.push_input(_pad_press(JOY_BUTTON_B))
		_expect(awards._bracket == null and not stroll.hold and not awards._presenting, "back resumes the walk")
		errand.step(1)
		root.push_input(_pad_press(JOY_BUTTON_DPAD_RIGHT))
		_expect(awards._presenting and not stroll.is_physics_processing() and stroll.is_queued_for_deletion(), "▶ on GO TO THE PODIUM goes straight there (operator 29/12/2026: \"o atalho do R1 direto para o podio não está funcionando mais\")")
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
		for medallist: FighterRig in awards.athletes:
			var rival: CareerTournament.Entrant = awards.session.cup.entrants[int(medallist.get_meta("entrant"))]
			if not rival.is_player:
				_expect(is_equal_approx((medallist.get_node("ModelRoot") as Node3D).scale.x, CafPhysique.height_scale(int(RivalBody.of(rival.name, rival.weight_kg)["height_cm"]))), "%s is on the podium with the body he fought with (operator 19/12/2026)" % rival.name)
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
		_expect(not gold_lobby.board.shown().any(func(quest: ArenaQuests.Quest) -> bool: return quest.text.begins_with(LocalText.label("NEXT BOUT"))), "with no bout left there is no NEXT BOUT to press")
		_medal_shortcuts(gold_lobby, session)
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
		var followers_before: int = session.state.followers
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
		_expect(not session.last_summary.interview_posted.is_empty() and session.state.followers > followers_before, "after the third answer the interview is posted, in the tone he took most")
		interview.next_question()
		_expect(gold_lobby.interview == null and gold_lobby.activity == "walk" and not gold_lobby.interview_open(), "the interview over, he walks on and it is not asked again")
		# Operator 18/12/2026: with everything over, LEAVE THE EVENT is the career menu, "sem
		# perder o progresso pois acabou mesmo".
		session.state.absolute_entries.append(session.division_event_id())
		var over: bool = not session.absolute_signup_open()
		session.state.absolute_entries.remove_at(session.state.absolute_entries.size() - 1)
		_expect(over, "once entered (or with nothing to enter) the Absolute desk is no errand")
		var losses_before: int = session.profile.losses
		var medals_before: int = session.state.ibjjf_results.size()
		var placement: int = session.last_summary.placement
		gold_lobby.spot_at(hall.exit_marks[1]).action.call()
		_expect(gold_lobby.left_event, "✕ at the exit door leaves the event")
		_expect(current_scene is CareerHub and session.profile.losses == losses_before and session.state.ibjjf_results.size() == medals_before and session.last_summary.placement == placement and placement == 1, "the event over, leaving is the career menu: nothing forfeited, the gold kept")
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
	asked.opponent = "Blue"
	var original_locale := TranslationServer.get_locale()
	for locale: String in ["pt_BR", "en"]:
		TranslationServer.set_locale(locale)
		var friendly := CareerInterviewScript.rounds(asked, "Open X", 0, "FRIEND").back() as Dictionary
		var hostile := CareerInterviewScript.rounds(asked, "Open X", 0, "RIVAL").back() as Dictionary
		_expect("Blue" in friendly.question and "Blue" in hostile.question and friendly.callout != hostile.callout and ("amigos" in friendly.question) == (locale == "pt_BR"), "localized callouts for friends and rivals")
	TranslationServer.set_locale(original_locale)
	var first_talk: Array[Dictionary] = CareerInterviewScript.rounds(asked, "Open X", 0)
	var other_talk: Array[Dictionary] = CareerInterviewScript.rounds(asked, "Open X", 1)
	_expect(first_talk.size() == CareerInterviewScript.ROUNDS and first_talk[1] != other_talk[1], "three questions, and two interviews in a row do not read the same")
	_expect(lines.size() >= 35 and plain == 0, "the interview has at least 35 lines, every one in Portuguese too (%d, %d missing)" % [lines.size(), plain])
	await process_frame
	back = current_scene as CareerHub
	_expect(back != null and back.fight_day.show_summary, "the way out of the arena opens the recorded summary")
	# Operator 24/12/2026: no Push Press interview in the career menu; the event summary
	# says what the event paid and how each bout went, and offers the athlete's own post.
	var day: Array[Dictionary] = CareerResults.event_bouts(session.state)
	var paid: int = 0
	for bout: Dictionary in day:
		paid += int(bout["cash"])
	_expect(day.size() >= 2 and back.fight_day.bout_rows.size() == day.size() and not str(day[0].get("grade", "x")).is_empty(), "one row per bout of the event, first to last, with its grade")
	_expect(_has_text(back.fight_day, CareerStyle.money(paid)) and paid > 0 and CareerResults.event_earnings(day).has("FIGHT BONUS"), "what the event paid, line by line")
	_expect(back.fight_day.post_buttons.size() == 3 and not _has_text(back.fight_day, "PUSH PRESS"), "three posts on offer, Open Mat's among them, and no Push Press interview in the menu")
	_expect(_contains_photo(back.fight_day, "cj-post-interview.jpg"), "the event summary keeps its photo")
	var followers: int = session.state.followers
	var image: int = session.state.public_image
	var talked: bool = not session.last_summary.interview_posted.is_empty()
	back.fight_day._post(CareerSocial.CALLOUT)
	_expect(session.state.followers > followers and str(session.state.feed[0]["outlet"]) == CareerSocial.OUTLET and bool(session.state.feed[0]["read"]), "the callout is posted to his own feed, already read")
	_expect(session.state.public_image == image + CareerImage.image_step(false, talked) and back.fight_day.post_buttons.is_empty() and not session.last_summary.social_posted.is_empty(), "one post per event; after the interview it moves the image by half")
	_expect(session.state.ibjjf_results.size() == 1, "Open gold counts for the ranking")
	back.fight_day._continue()
	await process_frame
	await process_frame
	back = current_scene as CareerHub
	_expect(back != null and not back.fight_day.visible and back.tabs[0].visible and session.cup == null, "event over: back to CENTRAL")
	_expect(session.state.week == 2 and CareerWeek.assign(session.state, 2, "drill"), "final summary opens the following week with a usable camp")
	session.state.week = 4
	session.state.cash = 5000
	var january_open: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufcopen_%d_1" % session.state.year)  # the month's last week
	_expect(session.register(january_open), "register for the last weekend of the month")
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
	original.legacy_points = 7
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
	_expect(CafEditRows.rows("CAREER BUILD") == PackedStringArray(["style", "caps", "body", "continue"]), "build rows: ready build, caps, body, continue (traits are bought in the career)")
	build.change_row(1)
	_expect(entry.draft.archetype_id == "judoka" and build.build_view.style_name.text == "JUDOKA", "◀ ▶ deal the next ready build")
	build.move_cursor(1)
	var view: CafBuildView = build.build_view
	_expect(build.selected_row() == "caps" and view.columns.selected == "strength", "then the caps, on the first column")
	build.change_row(1)
	var ready_cap: int = entry.draft.rating_cap("cardio")
	_expect(build.cap_key() == "cardio" and view.columns.selected == "cardio" and not build.change_cap(1), "◀ ▶ pick the column; a ready build has no points left to raise it")
	build.change_cap(-5)
	_expect(entry.draft.rating_cap("cardio") == ready_cap - 5 and entry.draft.budget_left() >= 5.0 and "OWN BUILD" in view.build_note.text and view.budget_fill.size.x < (view.budget_fill.get_parent() as Control).size.x, "□ lowers the cap, the points come back and the build is his own")
	build.activate_row()
	_expect(entry.draft.rating_cap("cardio") == ready_cap - 4 and entry.draft.overall() == 60, "✕ raises it; he still starts at 60")
	_expect(int(view.columns.body_max["cardio"]) >= ready_cap and view.columns.caps["cardio"] == ready_cap - 4, "the column shows the cap chosen under the body's most")
	build.move_cursor(1)
	_expect(build.selected_row() == "body" and not build.change_row(1), "◀ ▶ do not pick weight or height")
	build.move_body(Vector2(15.0, 8.0))
	await process_frame
	await process_frame
	_expect(entry.draft.weight_lbs == 170 and entry.draft.height_cm == 193, "LS: X is weight, Y is height")
	_expect(entry.draft.weight_class().begins_with("Middle"), "the division follows the weight")
	_expect(build.build_view.body_pad.active and "MIDDLE" in build.build_view.division_label.text.to_upper(), "body pad and division readout follow the stick")
	var lowest: float = build.build_view.columns.get_rect().end.y
	for section: String in build.build_view.panels:
		lowest = maxf(lowest, build.build_view.panels[section].get_rect().end.y)
	_expect(lowest <= 990.0, "build stays above the controller prompts (%.0f)" % lowest)
	var highest: Dictionary = CafBuild.body_max(170, 193)
	_expect(CafBuild.block_reason(entry.draft.build_caps(), 170, 193) == "" and entry.draft.rating_cap("strength") <= int(highest["strength"]), "the caps follow him to the new body")
	var columns: CafRatingColumns = build.build_view.columns
	_expect(columns.ratings.size() == 13 and columns.caps.size() == 13 and columns.body_max == highest, "13 rating columns with their caps and the body's most")
	_expect(columns.point_color(0, "strength") == CafRatingColumns.LEVEL, "starting level is drawn yellow")
	_expect(build.build_view.overall_label.text == str(entry.draft.overall()) and entry.draft.legacy_points == 0, "OVERALL comes from the new build, with no points carried")
	_expect(CafProfile.load_saved(FIGHTER).height_cm == original.height_cm, "draft leaves saved career untouched")
	var hints: Dictionary = build.build_view.read
	_expect(build.build_view.plan_text.text == GamePlan.summary(entry.draft.archetype_id), "BUILD READ says how the build fights")
	_expect((hints["strong"] as Label).text.split(", ").size() == 3 and (hints["weak"] as Label).text.split(", ").size() == 3 and (hints["matchup"] as Label).text != "", "its best and worst ratings and the bad matchup: %s" % (hints["strong"] as Label).text)
	_expect(FighterTraits.display_name(FighterTraits.naturals(entry.draft.archetype_id)[0]) in (hints["traits"] as Label).text, "and the natural traits")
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
	_expect(continued.state.active_gym_id == "10th_planet", "the career starts at the picked team")
	_expect(continued.profile.first_name == "Alex" and continued.profile.archetype_id == "judoka", "identity and style survive confirmation")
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
	_expect("3,000 MC" in str(CareerMedia.sponsor_offer(state, "gatorade")["desc"]), "sponsor offer money has a thousands separator")
	_expect(CareerWeek.forecast_net(CareerWeek.month_forecast(state)) == 0, "no income without classes or a sponsor")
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
	session.register(rio)
	session.state.week = 2
	_expect(session.next_registered() == null, "a past registration is not the NEXT EVENT")


func _test_icons_and_type() -> void:
	## Operator 29/11/2026: "ajuste também badges e logos geradas genericamente",
	## "ajuste ... fontes".
	for icon: String in ["act_drill", "act_sparring", "act_recovery", "act_podcast", "act_teaching", "medal_gold", "medal_silver", "medal_bronze", "local_gym", "icon_offer", "icon_invite", "icon_contract", "icon_money"]:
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
	state.instructionals_owned.append({"title": "Test", "monthly": 420})  # an old save's course
	var cash: int = state.cash
	var report: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_expect(state.cash == cash and state.month == 1, "the forecast does not touch the state")
	_expect(not report.income.has("STREETX") and not report.income.has("INSTRUCTIONAL ROYALTIES"), "forecast income: no monthly sponsor fee, no royalties (operator 18/12/2026)")
	_expect(not report.expenses.has("LIVING COST") and not report.expenses.has("GYM FEE"), "no living cost and no gym fee (operator 20/12/2026)")
	_expect(CareerWeek.forecast_net(report) == 0, "forecast uses only income the athlete actually has")
	_expect(CareerTrainingTab.week_total(state).energy == 0, "empty week: nothing planned")
	state.slots = PackedStringArray(["drill", "", "", "", "weights"])
	var total: CareerWeek.Delta = CareerTrainingTab.week_total(state)
	_expect(total.cash == 0 and total.energy == -45 and total.fatigue == 22, "week total sums the planned blocks")


func _test_screen_polish() -> void:
	## Layout fixes seen in the Windows captures (29/11/2026).
	var session: CareerSession = _session()
	var gatorade: Dictionary = CareerMedia.sponsor_offer(session.state, "gatorade")
	gatorade["id"] = "renewal_gatorade_0"
	session.state.invites.append(gatorade)
	var hub: CareerHub = _hub(session)
	await process_frame
	var soundtrack: SoundtrackPlayer = SoundtrackPlayer.ensure(self)
	_expect(soundtrack.card_compact and is_equal_approx(soundtrack.card_origin.y, CareerHub.NOW_PLAYING_ORIGIN.y), "now-playing card docked in the header row")
	_expect(soundtrack.card_origin.x + CareerHub.NOW_PLAYING_WIDTH <= CareerStyle.WIDTH - CareerStyle.MARGIN_X, "docked card inside the safe margin")
	var row: Dictionary = {"title": "Song", "artist": "Band"}
	_expect(SoundtrackPlayer.title_text(row, true) == "♪  Song — Band", "the card keeps the track's own case")
	hub.switch_tab(CareerHeader.OFFICE_TAB)
	var office: CareerOfficeTab = hub.tabs[CareerHeader.OFFICE_TAB] as CareerOfficeTab
	session.state.sponsors = {"tatami": {"id": "tatami", "monthly": 300, "progress": 0}}
	office.office_buttons[0].pressed.emit()
	_expect(hub.modals[0] is CareerPartnersModal and "300 MC" in CareerPartnersModal.deal_terms(CareerCatalog.sponsor("tatami"), session.state.sponsors["tatami"]), "partnership panel uses the signed rate")
	hub.modals[0].close()
	for index: int in range(7):  # newest first: one loss, then six wins, two of them measured
		var logged: Dictionary = {"event": "Open", "won": index > 0, "opponent": str(index), "method": "submission" if index > 4 else "points", "cash": 50, "placement": 1 if index == 1 else 0, "date": "2026"}
		if index < 2:
			logged.merge({"org": "IBJJF", "actions": {RouteTags.SWEEP: 2 + index}, "conceded": {RouteTags.SWEEP: 1}})
		session.state.bout_results.append(logged)
	var numbers: CareerRecordStats = CareerRecordStats.of(session.state.bout_results)
	_expect(numbers.bouts == 7 and numbers.wins == 6 and numbers.losses() == 1 and is_equal_approx(numbers.win_rate(), 6.0 / 7.0), "the record counts wins and losses")
	_expect(numbers.streak == -1 and numbers.best_streak == 6, "the streak is the run now, and the best is the longest winning run: %d, %d" % [numbers.streak, numbers.best_streak])
	_expect(int(numbers.win_methods["submission"]) == 2 and int(numbers.loss_methods["points"]) == 1 and is_equal_approx(numbers.finish_rate(), 2.0 / 6.0), "methods are split between wins and losses")
	_expect(numbers.medals[0] == 1 and numbers.cash == 350, "medals and purses add up")
	_expect(numbers.form.size() == 7 and not numbers.form[0] and numbers.form[1], "the form is newest first")
	_expect(numbers.by_org == {"IBJJF": [1, 2]} and numbers.measured == 2, "bouts saved before the tally count for neither the organisations nor the averages")
	_expect(is_equal_approx(numbers.average(RouteTags.SWEEP), 2.5) and is_equal_approx(numbers.average(RouteTags.SWEEP, true), 1.0) and is_zero_approx(numbers.average(RouteTags.PASS)), "a bout's average, his and the rival's")
	_expect(CareerRecordStats.of([]).win_rate() == 0.0 and CareerRecordStats.of([]).average(RouteTags.PASS) == 0.0, "an empty record divides by nothing")
	_expect(CareerRecordModal.streak_text(3) == "W3" and CareerRecordModal.streak_text(-2) == "L2" and CareerRecordModal.streak_text(0) == "–", "streaks read W3, L2 and a dash")
	_expect(CareerRecordModal.bout_cells(session.state.bout_results[1])[3] == "WIN" and CareerRecordModal.bout_cells(session.state.bout_results[1])[5] == "#1" and CareerRecordModal.bout_cells(session.state.bout_results[0])[5] == "–", "a bout's line names the result and the place")
	office.office_buttons[1].pressed.emit()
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
	_expect(session.register(rio) and session.state.cash == CareerState.START_CASH - CareerSession.paid_fee(session.state, rio), "Rio registration costs nothing")
	_expect(session.state.slots[4] == "sparring", "registering keeps the fifth camp block")
	_expect(CareerWeek.assign(session.state, 1, "rest"), "a recovery block can be planned alongside the event")
	var schedule: Array[Dictionary] = CareerWeekSim.Snapshot.plan(session.state)
	_expect(schedule.size() == 6 and schedule[4]["id"] == "sparring" and schedule[5]["id"] == "event", "competition appears after the five camp entries")
	_expect(CareerWeek.planned_energy(session.state) == 20, "three activities and the event reserve their actual energy")
	session.state.slots = PackedStringArray(["drill", "rest", "", "", "sparring"])
	session.run_camp()
	var after_camp: Dictionary = session.state.training.duplicate()
	_expect(is_equal_approx(float(after_camp["cardio"]), 1.0 / 3.0) and is_equal_approx(float(after_camp["submission_offense"]), 0.5) and session.state.week == 1, "the camp trains before the bouts, same week")
	_expect(CareerWeek.planned_energy(session.state) == session.state.weekly_energy and session.state.weekly_energy == 20, "after the camp the header shows what is left, not the blocks twice")
	_expect(not CareerWeek.block_reason(session.state, 1, CareerCatalog.action("drill")).is_empty(), "the plan is locked once the camp ran")
	var fatigue: int = session.state.monthly_fatigue
	var cup: CareerTournament = session.begin_fight_day()
	CareerResults.apply_bout(session.state, rio, cup, true, "decision", 0, "Opponent")
	_expect(session.state.monthly_fatigue == fatigue + CareerWeek.BOUT_FATIGUE, "each bout adds fatigue for the month")
	session.advance_week()
	_expect(session.state.week == 2 and session.state.training == after_camp, "advancing the event week does not run the camp twice")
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
		_expect(busy.register(pair[0]) and busy.register_block_reason(pair[1]) == "ANOTHER EVENT THAT WEEK", "one event per week: the athlete picks one")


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
		_expect(medal in [0, 1, 2, 3] and medal == session.division_medal_of(entrant), "athlete %d of the IBJJF Absolute has his division's medal (%d)" % [entrant, medal])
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


func _test_social_posts() -> void:
	## Operator 24/12/2026: the post in the career menu, "com suas penalidades e consequências".
	var state: CareerState = CareerState.new_career()
	state.followers = 500
	for id: String in ["adidas", "red_bull"]:
		state.sponsors[id] = CareerSponsorship.new_deal(CareerCatalog.sponsor(id), 1000, state.stamp())
	state.sponsors["adidas"]["mood"] = -1
	var summary: CareerResults.Summary = CareerResults.Summary.new()
	summary.opponent = "Ryan Cole"
	summary.followers = 80
	_expect(CareerSocial.kinds(state).size() == 3 and CareerSocial.brand(state) == "adidas", "with a deal signed the brand post tags the brand that trusts him least")
	CareerSocial.publish(state, summary, CareerSocial.BRAND)
	_expect(CareerImage.mood(state.sponsors["adidas"]) == 0 and state.followers == 520 and state.public_image == 0, "the brand post: one step of trust, a few followers, the image untouched")
	_expect(CareerSocial.kinds(state).size() == 2, "one brand post a month")
	_expect(CareerSocial.followers(summary, CareerSocial.CALLOUT) == CareerSocial.CALLOUT_LOSS, "calling out after a defeat costs followers")
	summary.won = true
	_expect(CareerSocial.followers(summary, CareerSocial.CALLOUT) == 160, "after a win it pays twice the bout")
	summary.interview_posted = "said at the reporter"
	CareerSocial.publish(state, summary, CareerSocial.CALLOUT)
	_expect(state.public_image == -10 and state.callout == "Ryan Cole" and CareerImage.mood(state.sponsors["red_bull"]) == 0, "after the interview the post moves the image by half and the brands not at all")
	_expect(not " ".join(CareerSocial.consequences(state, summary, CareerSocial.THANKS)).is_empty() and str(state.feed[0]["outlet"]) == CareerSocial.OUTLET, "each post says what it does, and stays in his own feed")


func _test_public_image() -> void:
	## Operator 10/12/2026: what humble and trash talk do, and who likes which.
	var state: CareerState = CareerState.new_career()
	for id: String in ["adidas", "red_bull", "braus"]:
		state.sponsors[id] = CareerSponsorship.new_deal(CareerCatalog.sponsor(id), 1000, state.stamp())
	var summary: CareerResults.Summary = CareerResults.Summary.new()
	summary.opponent = "Ryan Cole"
	summary.followers = 80
	CareerMedia.answer_interview(state, summary, false)
	_test_social_posts()
	_expect(state.public_image == -20 and state.rival_name == "Ryan Cole" and state.callout == "Ryan Cole", "trash talk names a rival and hurts the image")
	_expect(str(state.feed[0]["outlet"]) == "push_press" and bool(state.feed[0]["read"]), "the interview stays in the reporter's conversation, already read")
	_expect(CareerImage.mood(state.sponsors["adidas"]) == -1 and CareerImage.mood(state.sponsors["red_bull"]) == 1 and CareerImage.mood(state.sponsors["braus"]) == 0, "each brand reacts by its own tone")
	var budget: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_expect(CareerSponsorship.quest_pay(CareerCatalog.sponsor("adidas"), state.sponsors["adidas"]) == 900 and CareerSponsorship.quest_pay(CareerCatalog.sponsor("red_bull"), state.sponsors["red_bull"]) == 1100 and budget.income.is_empty(), "the mood moves what a quest pays")
	var rival: CareerTournament.Entrant = CareerTournament.Entrant.new()
	rival.overall = 60
	var fired: int = CareerResults.opponent_level(state, rival, 60)
	_expect(CareerImage.settle_callout(state, false) == CareerImage.ATE_WORDS_FOLLOWERS and state.callout.is_empty(), "a defeat after trash talk collects the bet")
	_expect(fired == CareerResults.opponent_level(state, rival, 60) + 1, "the next opponent comes fired up, once")
	_check_villain(state)
	var saved: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	_expect(saved.public_image == state.public_image and CareerImage.mood(saved.sponsors["adidas"]) == -2, "image and moods survive a reload")


func _check_villain(state: CareerState) -> void:
	CareerImage.speak(state, false, "Division Top 5")
	_expect(CareerImage.side(state) == CareerImage.TRASH and CareerImage.label(state) == "VILLAIN", "two trash talks make a villain")
	CareerImage.speak(state, false, "Division Top 5")
	_expect(CareerImage.mood(state.sponsors["adidas"]) == -2 and not state.sponsors["adidas"].has("strikes"), "an upset brand gets unhappier, with no strikes to count")
	state.sponsors.erase("adidas")
	_expect(CareerMedia.sponsor_offer(state, "adidas").is_empty(), "a brand that prefers humble athletes does not approach a villain")
	state.sponsors.erase("red_bull")
	var red_bull: Dictionary = CareerCatalog.sponsor("red_bull")
	_expect(CareerImage.followers_needed(state, red_bull) < int(red_bull["followers_min"]) and int(CareerMedia.sponsor_offer(state, "red_bull")["monthly"]) > int(red_bull["monthly"]), "a trash talk brand calls sooner and pays more")
	_expect(CareerImage.bout_factor(state, true) > 1.0 and CareerImage.bout_factor(state, false) > 1.0, "a villain wins and loses more followers")
	state.sponsors["adidas"] = CareerSponsorship.new_deal(CareerCatalog.sponsor("adidas"), 1000, state.stamp())
	state.sponsors["adidas"]["mood"] = -2
	var respected: CareerState = CareerState.new_career()
	for _answer: int in range(2):
		CareerImage.speak(respected, true)
	_expect(CareerImage.side(respected) == CareerImage.HUMBLE and CareerImage.bout_factor(respected, false) < 1.0 and respected.callout.is_empty(), "a respected athlete loses less followers and bets nothing")


func _test_new_career() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(state.year == 2026 and state.month == 1 and state.week == 1, "career starts 2026 M01 W1")
	_expect(state.cash == 600 and state.is_free_agent(), "$600, no contract")
	var named: CareerState = CareerState.new_career(CareerCatalog.ORIGIN_GYM, "Rodrigo Simon")
	_expect(named.feed.is_empty(), "career creation is private")
	_expect(state.active_gym_id == CareerCatalog.ORIGIN_GYM, "starts at the default origin gym")
	var picked: CareerState = CareerState.new_career("10th_planet")
	_expect(picked.active_gym_id == "10th_planet", "starts at the picked team")
	_expect(CareerCatalog.GYMS.size() == 12 and CareerCatalog.gym("local_gym").is_empty(), "12 real teams, no neighbourhood academy")
	var old_save: CareerState = CareerState.from_dict({"origin_gym_id": "local_gym", "active_gym_id": "local_gym", "creonte_flag": true})
	_expect(old_save.active_gym_id == CareerCatalog.ORIGIN_GYM and not old_save.to_dict().has("creonte_flag"), "a neighbourhood-academy save moves to the default origin, without the Creonte tag")
	# Operator 16/12/2026: "valor das mensalidades é sempre o mesmo".
	for gym: Dictionary in CareerCatalog.GYMS:
		_expect(not gym.has("cost") and not gym.has("followers_min"), "%s has no fee or entry bar of its own" % gym["name"])
	_expect(state.adcc_year(), "2026 is an ADCC Worlds year")
	_expect(state.date_text() == "2026 · M01 W1", "header date format")


func _test_actions() -> void:
	var state: CareerState = CareerState.new_career()
	var drill: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.action("drill"))
	_expect(drill.energy == -25 and drill.fatigue == 12 and drill.training == 1.0, "drill: -25 EN, +12 FAT, one block of rating work")
	state.active_gym_id = "10th_planet"
	_expect(is_equal_approx(CareerWeek.preview(state, CareerCatalog.action("drill")).training, 1.0), "no gym bonus: a 10th Planet drill is one block")
	state.monthly_fatigue = CareerWeek.HIGH_FATIGUE
	_expect(is_equal_approx(CareerWeek.preview(state, CareerCatalog.action("drill")).training, 0.5), "an overtrained camp gives half")
	state.monthly_fatigue = 0
	# Operator 16/12/2026: "no camp só recuperação e coisas relacionadas a treino".
	for retired: String in ["private_class", "content", "wrestling", "referee", "seminar", "instructional"]:
		_expect(CareerCatalog.action(retired).is_empty(), "%s left the week planner" % retired)
	_expect(Array(CareerCatalog.CATEGORIES) == ["TRAIN", "RECOVERY"], "the camp is training and recovery")
	var sparring: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.action("sparring"))
	var weights: CareerWeek.Delta = CareerWeek.preview(state, CareerCatalog.action("weights"))
	_expect(sparring.energy == -30 and sparring.fatigue == 18 and weights.energy == -20 and weights.fatigue == 10, "sparring and strength cost less than before")
	for entry: Dictionary in CareerCatalog.ACTIONS:
		_expect(not entry.has("followers"), "%s moves no followers" % entry["id"])
	for slot: int in range(3):
		_expect(CareerWeek.assign(state, slot, "sparring"), "sparring block %d fits" % slot)
	_expect(not CareerWeek.assign(state, 3, "sparring"), "a fourth one runs out of energy (100 - 90 - 30 < 0)")
	_expect(CareerWeek.assign(state, 2, "rest"), "a block can be swapped for rest")
	var rested: int = state.monthly_fatigue
	var profile: CafProfile = CafProfile.new()
	CareerWeek.run_week(state, profile)
	_expect(is_equal_approx(float(state.training["cardio"]), 2.0 / 3.0) and is_equal_approx(float(state.training["takedown_offense"]), 2.0 / 3.0) and profile.upgrades.is_empty() and state.monthly_fatigue == rested + 18 + 18 + CareerCondition.STREAK_FATIGUE - 15, "the week banks rating work and adds fatigue (two sparrings in a row cost more): %d" % state.monthly_fatigue)
	var tired: CareerState = CareerState.new_career()
	tired.monthly_fatigue = CareerWeek.HIGH_FATIGUE
	tired.slots = PackedStringArray(["drill", "", "", "", ""])
	var fractions: CafProfile = CafProfile.new()
	CareerWeek.run_week(tired, fractions)
	_expect(is_equal_approx(float(CareerState.from_dict(tired.to_dict()).training["submission_offense"]), 0.25), "an overtrained drill is half a block, split between its two ratings, and is saved")
	tired.slots = PackedStringArray(["drill", "", "", "", ""])
	CareerWeek.run_week(tired, fractions)
	_expect(is_equal_approx(float(tired.training["submission_defense"]), 0.5), "the work adds up week after week")
	tired.monthly_fatigue = 89
	CareerWeek.run_week(tired, fractions)
	_expect(tired.injured and tired.feed.is_empty(), "a camp injury stays out of the news")


func _test_mat_coins() -> void:
	## Operator 16/12/2026: one currency, and the camp works the ratings for free.
	_expect(CareerStyle.money(1250) == "1,250 MC" and CareerStyle.money(-80) == "-80 MC", "money is written in Mat Coins")
	var old: CafProfile = CafProfile.from_dict({"skill_points": 4})
	var session: CareerSession = CareerSession.start_new(old)
	_expect(session.state.cash == CareerState.START_CASH + 4 * CafProfile.MC_PER_POINT and old.legacy_points == 0, "old skill points come in as Mat Coins, once")
	_expect(old.coins == session.state.cash, "the fighter and the career share one wallet")
	var state: CareerState = CareerState.new_career()
	var profile: CafProfile = CafProfile.new()
	var start: int = int(profile.ratings()["strength"])
	var bar: float = CareerTraining.needed(profile, "strength")
	_expect(is_equal_approx(bar, CareerTraining.BLOCKS_PER_POINT * CafProfile.upgrade_points(start)), "the bar follows the rating's price")
	_expect(CareerTraining.train(state, profile, ["strength"], bar - 1.0).is_empty() and is_equal_approx(CareerTraining.progress(state, profile, "strength"), (bar - 1.0) / bar), "work short of the bar raises nothing")
	_expect(Array(CareerTraining.train(state, profile, ["strength"], 1.0)) == ["strength"] and int(profile.ratings()["strength"]) == start + 1, "the block that fills the bar gives a free point")
	_expect(is_equal_approx(float(state.training["strength"]), 0.0) and int(profile.upgrades["strength"]) == 1, "the bar starts over and the point counts as bought")
	profile.upgrades["cardio"] = 200
	# Operator 20/12/2026: past the cap, training frees cap ("faz sentido eles liberarem caps"), and the tab says what a block gives.
	var cap: int = profile.rating_cap("cardio")
	var room: int = profile.cap_room("cardio")
	_expect(CareerTraining.at_cap(profile, "cardio") and room > 0 and room <= CafProfile.CAP_TRAINING_MAX and cap + room <= int(CafBuild.body_max(profile.weight_lbs, profile.height_cm)["cardio"]), "at the cap there is room for %d more, inside the body's maximum" % room)
	var cap_bar: float = CareerTraining.needed(profile, "cardio")
	_expect(is_equal_approx(cap_bar, CareerTraining.BLOCKS_PER_POINT * CareerTraining.CAP_BLOCKS * CafProfile.upgrade_points(cap)) and ("%d → %d" % [cap, cap + 1]) in CareerTraining.gain_text(state, profile, "cardio"), "a point of cap takes twice the blocks, and the tab says so: " + CareerTraining.gain_text(state, profile, "cardio"))
	_expect(Array(CareerTraining.train(state, profile, ["cardio"], cap_bar)) == ["cardio"] and profile.rating_cap("cardio") == cap + 1 and int(profile.ratings()["cardio"]) == cap + 1 and profile.cap_room("cardio") == room - 1, "the full bar frees one point of cap")
	_expect(CafProfile.from_dict(profile.to_dict()).rating_cap("cardio") == cap + 1, "and the save keeps it")
	profile.cap_training["cardio"] = int(profile.cap_training["cardio"]) + room - 1
	_expect(profile.cap_room("cardio") == 0 and Array(CareerTraining.open_keys(profile, ["cardio", "strength"])) == ["strength"] and "MAX" in CareerTraining.gain_text(state, profile, "cardio"), "with no cap left to free the rating takes no more work, and the tab says so")
	_expect("+1" in CareerTraining.gain_text(state, profile, "strength"), "under the cap the tab says how far the next point is: " + CareerTraining.gain_text(state, profile, "strength"))
	_expect(CareerTraining.open_keys(profile, ["cardio"]).is_empty() and CareerRatingsModal.training_text(state, profile, "cardio") == LocalText.message("THE HIGHEST THIS BODY GOES"), "and the ratings screen says so too")
	CareerTraining.train(state, profile, ["cardio", "strength"], 1.0)
	_expect(is_equal_approx(float(state.training["strength"]), 1.0) and is_zero_approx(float(state.training["cardio"])), "the work goes to the ratings still open")
	_expect(CareerTraining.targets("rest").is_empty() and Array(CareerTraining.targets("weights")) == ["strength"], "recovery trains nothing")
	# Operator 16/12/2026: the drill of a technical session, three exercises of a strength one.
	_expect(Array(CareerTraining.targets("drill:guard")) == ["bottom_offense", "bottom_defense"] and Array(CareerTraining.targets("drill")) == ["submission_offense", "submission_defense"], "a drill works its own areas; an old plan the old ones")
	var gym: String = CareerTraining.block_id("weights", ["squat", "push_up", "plank"])
	_expect(gym == "weights:squat+push_up+plank" and Array(CareerTraining.targets(gym)) == ["strength", "strength", "cardio"], "three exercises, one share of the block each")
	_expect(Array(CareerTraining.chosen(gym)) == ["squat", "push_up", "plank"] and CareerTraining.chosen("rest").is_empty() and CareerTraining.choice_text("drill:guard") == "GUARD", "a block remembers what was chosen")
	_expect(CareerTraining.picks("drill") == 1 and CareerTraining.picks("weights") == 3 and CareerTraining.picks("sparring") == 0 and CareerTraining.options("drill").size() == 6 and CareerTraining.options("weights").size() == 6, "one drill of six, three exercises of six")
	var clips: AnimationLibrary = load(MixamoMotion.LIBRARY_PATH)
	for exercise: Array in CareerTraining.EXERCISES.values():
		_expect(clips.has_animation(str(exercise[2])) and clips.has_animation(str(exercise[2]) + "_START") and clips.has_animation(str(exercise[2]) + "_END"), "%s has its way in, repetition and way out" % exercise[0])
	_expect(Array(CareerTraining.game_areas(CafProfile.new())) == ["takedown_offense", "top_offense"] and Array(CareerTraining.targets("sparring", profile)).size() == 3 and CareerTraining.targets("sparring", profile)[0] == "cardio", "sparring is free training: cardio and the game of the archetype")
	var week: CareerState = CareerState.new_career()
	_expect(CareerWeek.assign(week, 0, gym) and CareerCatalog.action(gym)["id"] == "weights" and CareerCondition.is_training(gym), "a block with a choice is still its activity")
	var fresh: CafProfile = CafProfile.new()
	CareerWeek.run_week(week, fresh)
	_expect(is_equal_approx(float(week.training["strength"]), 2.0 / 3.0) and is_equal_approx(float(week.training["cardio"]), 1.0 / 3.0) and week.last_strength == week.stamp(), "the week trains what the session chose")
	_expect(Array(CareerTrainingTab.focus_keys(week, fresh)) == ["strength", "cardio"] and CareerTraining.rating_name("takedown_defense") == "TAKEDOWN · DEFENSE", "the tab names what the week trains")

func _test_endorsement_asks() -> void:
	## Operator 16/12/2026: the screen says what each brand asks and the athlete's tier.
	var state: CareerState = CareerState.new_career()
	_expect(CareerSponsorMerit.tier(state) == 1 and CareerSponsorMerit.tier_name(1) == "PROSPECT", "a new career is a prospect")
	_expect(CareerSponsorMerit.tier_name(2) == "REGIONAL" and CareerSponsorMerit.tier_name(3) == "GLOBAL", "the tiers carry the brands' names")
	var braus: Dictionary = CareerCatalog.sponsor("reebok")
	var rows: Array[Dictionary] = CareerSponsorMerit.asks(state, braus)
	_expect(rows.size() == 6 and rows[0]["label"] == "EVENTS" and int(rows[0]["need"]) == 20 and not rows[0]["met"], "a global brand asks for its record, mark by mark")
	_expect(int(rows[3]["need"]) == CareerImage.followers_needed(state, braus) and rows[4]["label"] == "GOLD AT A MAJOR EVENT" and not rows[4]["met"], "then its own followers and the gold")
	_expect(rows[5]["label"] == "TONE" and rows[5]["met"] and CareerSponsorMerit.met_count(rows) == 1, "a brand with no tone takes anyone")
	_expect(CareerSponsorMerit.asks(state, CareerCatalog.sponsor("tatami")).size() == 5, "a regional brand asks for no gold")
	# Operator 18/12/2026: "patrocínio da braus está mais difícil que o das outras, nivele isso".
	for entry: Dictionary in CareerCatalog.SPONSORS:
		if str(entry["category"]) == "FIGHTWEAR" and str(entry["id"]) != "open_mat":
			_expect(int(entry["tier"]) == 2 and int(entry["followers_min"]) <= 2500 and int(entry["monthly"]) <= 900, "%s asks and pays as the other fightwear brands" % entry["name"])
	for index: int in range(15):
		state.bout_results.append({"won": true, "placement": 1 if index < 3 else 0, "org": "IBJJF"})
		state.fought_events.append("e%d" % index)
	state.followers = 2000
	_expect(CareerSponsorMerit.tier(state) == 2, "the regional record makes a regional athlete")
	var flo: Array[Dictionary] = CareerMedia.contract_asks(state, "FLOGRAPPLING", 15)
	_expect(flo.size() == 3 and not flo[0]["met"] and flo[1]["met"] and flo[2]["met"], "FloGrappling: followers, wins and a gold of its own events")
	_expect(CareerMedia.contract_asks(state, "UFC BJJ", 15).size() == 4, "the UFC BJJ also counts fight night wins")
	_expect(Array(CareerMedia.closed_by("FLOGRAPPLING")) == ["UFC BJJ"] and CareerMedia.blocked_orgs(state).is_empty(), "a contract names what it closes; a free agent has nothing closed")


func _test_five_block_camp() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(state.slots == CareerState.empty_slots() and state.slots.size() == 5, "a new week starts with five free blocks")
	for slot: int in range(CareerState.SLOT_COUNT):
		_expect(CareerWeek.assign(state, slot, "rest" if slot < 4 else "drill"), "every camp block can be planned")
	var schedule: Array[Dictionary] = CareerWeekSim.Snapshot.plan(state)
	var slots_for_week: Array[int] = [0, 0, 1, 2, 3, 4, 4]
	for day: int in range(slots_for_week.size()):
		var span: Array = schedule[slots_for_week[day]]["days"]
		_expect(day >= int(span[0]) and day <= int(span[1]) and CareerState.slot_for_weekday(day) == slots_for_week[day], "planner and sim cover weekday %d" % day)
	var delta: CareerWeek.Delta = CareerWeek.run_week(state, null)
	_expect(delta.training == 1.0, "the final block runs exactly once")
	var legacy: CareerState = CareerState.from_dict({"slots": ["instructional", "instructional", "instructional"]})
	_expect(legacy.slots == CareerState.empty_slots(), "a plan from before the five blocks is cleared")
	var retired: CareerState = CareerState.from_dict({"slots": ["teaching", "drill", "referee", "seminar", "rest"]})
	_expect(retired.slots == PackedStringArray(["", "drill", "", "", "rest"]), "blocks of activities that left the camp open free: %s" % str(retired.slots))


func _test_month_close() -> void:
	var state: CareerState = CareerState.new_career()
	state.monthly_fatigue = 80
	var report: CareerWeek.MonthReport = null
	for week: int in range(4):
		report = CareerWeek.advance_week(state, null)
	_expect(report != null and state.month == 2 and state.week == 1, "week 4 closes the month")
	_expect(not report.expenses.has("LIVING COST") and not report.expenses.has("GYM FEE"), "nothing is debited for living or for the gym")
	_expect(not report.income.has(CareerWeek.COACHING_LINE), "an athlete who never opts in earns no teaching pay")
	_expect(state.cash == CareerState.START_CASH and state.debt == 0, "a month with no pay and no bills leaves the wallet as it was")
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
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(recovered), 0.65), "exhaustion and injury reduce starting stamina")
	var season: CareerState = CareerState.new_career()
	season.month = 12
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 7, "event": "W"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "P"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "B"})
	season.ibjjf_results.append({"season": 2026, "placement": 1, "stars": 4, "event": "E"})
	var close: CareerWeek.MonthReport = CareerWeek.close_month(season, null)
	_expect(close.ranking_position == 1 and close.season_prize == 20000, "Worlds + 3 Grand Slam golds: ranking #1 pays $20,000 at month 12")


func _test_optional_coaching() -> void:
	## Operator 16/12/2026: "as aulas não consomem mais um bloco da semana", "consomem o
	## mínimo de energia/fadiga mas também dão sp e dinheiro".
	var state: CareerState = CareerState.new_career()
	_expect(CareerTeaching.teach(state, true) and state.slots == CareerState.empty_slots(), "teaching takes no camp block")
	_expect(CareerWeek.assign(state, 0, "drill") and CareerWeek.assign(state, 0, ""), "block one stays the athlete's to plan")
	var projected: CareerWeek.MonthReport = CareerWeek.month_forecast(state)
	_expect(projected.income[CareerWeek.COACHING_LINE] == 1050, "four weeks quote $1,050 and the fee stays whole")
	_expect(CareerWeek.planned_energy(state) == 95, "classes take a little energy")
	var week: CareerWeek.Delta = CareerTrainingTab.week_total(state)
	_expect(week.fatigue == 1 and week.training == 0.0, "the planner counts the classes' fatigue; they train no rating")
	_expect(CareerWeekSim.Snapshot.plan(state).size() == CareerState.SLOT_COUNT + 1, "the week sim shows the classes beside the five blocks")
	var profile: CafProfile = CafProfile.new()
	for index: int in range(3):
		CareerWeek.advance_week(state, profile)
	_expect(state.cash == CareerState.START_CASH, "pay is held until closing")
	var report: CareerWeek.MonthReport = CareerWeek.advance_week(state, profile)
	_expect(report.income[CareerWeek.COACHING_LINE] == 1050, "four completed weeks earn the full pay")
	_expect(state.cash == CareerState.START_CASH + 1050 and state.training.is_empty(), "a month of classes pays the bills and trains no rating")
	_expect(state.coaching_weeks_by_gym.is_empty() and state.teaching_at_gym, "earned classes reset and the switch stays on")


func _test_coaching_survives_reload() -> void:
	var state: CareerState = CareerState.new_career()
	CareerTeaching.teach(state, true)
	var camp: CareerWeek.Delta = CareerWeek.run_camp(state, null)
	_expect(camp.energy == -5 and camp.fatigue == 1, "the first class applies the quoted wear")
	_expect(not CareerTeaching.teach(state, false), "completed camp cannot undo a class")
	_expect(CareerWeek.run_camp(state, null).fatigue == 0, "replaying a camp does not count the class twice")
	CareerWeek.advance_week(state, null)
	var saved: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	_expect(saved.teaching_at_gym and CareerTeaching.due(saved), "the switch survives a reload")
	_expect(CareerTeaching.teach(saved, false) and not CareerTeaching.due(saved), "stopping frees the next week")
	var forecast: CareerWeek.MonthReport = CareerWeek.month_forecast(saved)
	_expect(forecast.income[CareerWeek.COACHING_LINE] == 263, "stopping keeps the earned week's pay")
	var late: CareerState = CareerState.new_career()
	late.week = 3
	var quote: CareerWeek.MonthReport = CareerWeek.month_forecast(late, true)
	_expect(quote.income[CareerWeek.COACHING_LINE] == 525 and not late.teaching_at_gym, "joining mid-month quotes only the two remaining weeks")
	for index: int in range(2):
		CareerWeek.advance_week(saved, null)
	var report: CareerWeek.MonthReport = CareerWeek.advance_week(saved, null)
	_expect(report.income[CareerWeek.COACHING_LINE] == 263 and not saved.teaching_at_gym, "accrued wages settle and the athlete stays opted out")


func _test_endorsements_screen() -> void:
	## Operator 16/12/2026: the types by L1/R1, the brands of each, and for each brand
	## what it asks or, once signed, the quest, the trust and the deal's level.
	var session: CareerSession = _session()
	var state: CareerState = session.state
	var kingz: Dictionary = CareerCatalog.sponsor("kingz")
	state.sponsors.clear()  # Kingz in the place of Open Mat's starter deal
	state.sponsors["kingz"] = CareerSponsorship.new_deal(kingz, int(kingz["monthly"]), 0, 2)
	state.sponsors["kingz"]["mood"] = 1
	var hub: CareerHub = _hub(session)
	await process_frame
	var modal: CareerPartnersModal = hub.open_modal(CareerPartnersModal.create(hub)) as CareerPartnersModal
	modal.focus_default()
	_expect(Array(CareerPartnersModal.types()) == ["EXCLUSIVITY", "NUTRITION", "FIGHTWEAR", "SPORTSWEAR"], "four types of deal")
	_expect(CareerPartnersModal.types()[modal.type_index] == "FIGHTWEAR" and modal.ids[0] == "kingz" and modal.shown == "kingz", "it opens on the type that holds a deal, the signed brand first")
	_expect(modal.rows[0].has_focus() and modal.rows.size() == CareerPartnersModal.brands_of("FIGHTWEAR").size(), "every brand of the type is a row the pad reaches")
	_expect(CareerPartnersModal.holder_text(state, "FIGHTWEAR") == "KINGZ · LVL 2" and CareerPartnersModal.status_text(state, "kingz") == "SIGNED · LVL 2", "the signed brand shows its level")
	var ladders: Array[Node] = modal._detail.get_children().filter(func(node: Node) -> bool: return node.has_meta("current"))
	_expect(ladders.size() == 2 and int(ladders[0].get_meta("current")) == 3 and int(ladders[1].get_meta("current")) == 1, "its panel has the trust (HAPPY) and the deal level (LVL 2)")
	var other: int = Array(modal.ids).find("braus")
	modal.rows[other].grab_focus()
	var grids: Array[Node] = modal._detail.get_children().filter(func(node: Node) -> bool: return node.has_meta("asks"))
	_expect(modal.shown == "braus" and grids.size() == 1 and int(grids[0].get_meta("asks")) == CareerSponsorMerit.asks(state, CareerCatalog.sponsor("braus")).size(), "a brand not signed lists what it asks")
	_expect(CareerPartnersModal.status_text(state, "braus").ends_with("MARKS MET") and CareerPartnersModal.status_color(state, "braus") == UiTokens.WARNING, "and how many marks are met")
	var next: InputEventAction = InputEventAction.new()
	next.action = CareerHub.TAB_NEXT
	next.pressed = true
	modal._unhandled_input(next)
	_expect(CareerPartnersModal.types()[modal.type_index] == "SPORTSWEAR" and modal.rows[0].has_focus(), "R1 goes to the next type, not to the next tab")
	modal.show_type(0)
	_expect(Array(modal.ids) == ["FLOGRAPPLING", "UFC BJJ"] and CareerPartnersModal.holder_text(state, "EXCLUSIVITY") == "FREE AGENT", "the exclusivity type holds the two contracts")
	_expect(CareerPartnersModal.figure_of({"have": 3200, "need": 5000, "met": false}) == "3,200 / 5,000" and CareerPartnersModal.verdict_of({"have": 3200, "need": 5000, "met": false}) == "1,800 SHORT", "a counted mark says what is short")
	_expect(CareerPartnersModal.verdict_of({"have": -1, "need": -1, "met": false}) == "MISSING" and is_equal_approx(CareerPartnersModal.ratio_of({"have": 5, "need": 8, "met": false}), 0.625), "a mark held or not says MISSING")
	_check_signing(state, modal)
	state.active_contract = CareerMedia.FLO_OFFER.duplicate()
	_expect(CareerPartnersModal.is_signed(state, "FLOGRAPPLING") and CareerPartnersModal.status_text(state, "FLOGRAPPLING") == "SIGNED" and "UFC BJJ" in CareerPartnersModal.exclusivity_text(state), "a signed contract says what it closes")
	modal.close()
	hub.queue_free()
	await process_frame


func _check_signing(state: CareerState, modal: CareerPartnersModal) -> void:
	## Operator 19/12/2026: the athlete picks the brand whose marks he meets, "igual no
	## NBA2K"; the representatives no longer write offers.
	state.invites.clear()
	modal.show_type(Array(CareerPartnersModal.types()).find("FIGHTWEAR"))
	var braus: int = Array(modal.ids).find("braus")
	modal.rows[braus].grab_focus()
	modal.pick("braus")
	_expect(modal.armed.is_empty() and not state.sponsors.has("braus"), "a brand whose marks are not met cannot be signed")
	state.followers = 9000
	for index: int in range(40):
		state.fought_events.append("past_%d" % index)
		state.bout_results.append({"event": "IBJJF OPEN", "org": "IBJJF", "placement": 1, "won": true})
	modal.hub.session.profile.wins = 40
	# Operator 19/12/2026: "bloqueie o sign de outras marcas quando eu estou vigente em uma marca".
	_expect(not CareerPartnersModal.can_sign(state, "braus") and CareerPartnersModal.status_text(state, "braus") == "LOCKED BY YOUR DEAL", "with a deal of the category running, another brand cannot be signed")
	modal.pick("braus")
	modal.pick("braus")
	_expect(modal.armed.is_empty() and not state.sponsors.has("braus") and state.sponsors.has("kingz"), "two ✕ sign nothing and the running deal stays")
	state.sponsors.erase("kingz")
	modal.show_type(modal.type_index)
	_expect(CareerPartnersModal.can_sign(state, "braus") and CareerPartnersModal.status_text(state, "braus") == "READY TO SIGN", "once that deal is over, with every mark met it is ready to sign: %s" % str(CareerSponsorMerit.asks(state, CareerCatalog.sponsor("braus"))))
	modal.pick("braus")
	_expect(modal.armed == "braus" and not state.sponsors.has("braus"), "the first ✕ asks")
	modal.pick("braus")
	_expect(state.sponsors.has("braus") and modal.ids[0] == "braus" and modal.rows[0].has_focus(), "the second signs")
	_expect(not state.sponsors["braus"].get("quest", {}).is_empty(), "the brand writes its first quest")
	for week: int in range(1, 30):
		state.week = 1 + week % 4
		state.month = 1 + (week / 4) % 12
		CareerMedia.weekly_invites(state, 40)
	_expect(not state.invites.any(func(invite: Dictionary) -> bool: return str(invite["kind"]) in ["sponsor", "contract"]), "no brand and no contract writes an offer any more")
	var old_offer: Dictionary = {"id": "sponsor_adidas", "kind": "sponsor", "sponsor": "adidas", "outlet": "adidas", "weeks_left": 3}
	state.invites.append(old_offer)
	CareerMedia.prune_invites(state)
	_expect(not state.invites.has(old_offer), "an offer waiting in an old save goes away: the brand is on the screen")
	state.invites.clear()


func _ratings_at_the_cap(hub: CareerHub) -> void:
	## Operator 29/12/2026: "meu boneco chegou ao limite de 82 de explosão e não sei como aumentar".
	var profile: CafProfile = hub.session.profile
	var state: CareerState = hub.session.state
	var before: Dictionary = profile.upgrades.duplicate()
	profile.upgrades["explosion"] = 200
	state.slots = CareerState.empty_slots()
	var modal: CareerRatingsModal = hub.open_modal(CareerRatingsModal.create(hub)) as CareerRatingsModal
	modal.select(CareerRatingsModal.keys().find("explosion"))
	var cap: int = profile.rating_cap("explosion")
	_expect(modal.raises_cap() and modal.selected_price.text.ends_with("%d → %d" % [cap, cap + 1]), "at the cap the bar shows the next one: %s" % modal.selected_price.text)
	_expect("SNATCH, HIGH PULL" in modal.training_label.text and str(CareerTraining.blocks_left(state, profile, "explosion")) in modal.training_label.text, "and what raises it: %s" % modal.training_label.text)
	_expect("PLAN THIS TRAINING" in modal.prompt.text.to_upper(), "✕ says it plans it: %s" % modal.prompt.text)
	modal._unhandled_input(_action_press(&"ui_accept"))
	_expect(CareerTraining.chosen(state.slots[0]).has("snatch") and CareerTraining.chosen(state.slots[0]).has("high_pull"), "✕ puts the lifts in the first free block: %s" % state.slots[0])
	var work: float = float(state.training.get("explosion", 0.0))
	CareerTraining.train(state, profile, CareerTraining.targets(state.slots[0], profile), 1.0)
	_expect(float(state.training["explosion"]) > work, "which counts when simulated")
	modal.select(CareerRatingsModal.keys().find("strength"))
	_expect(not modal.raises_cap() and "SQUAT" in modal.training_label.text, "under the cap it says what gives a free point: %s" % modal.training_label.text)
	modal.close()
	_expect(CareerState.load_saved(hub.session.save_path).slots[0] == state.slots[0], "leaving keeps the plan")
	profile.upgrades = before
	state.training.clear()
	state.slots = CareerState.empty_slots()
	await process_frame


func _action_press(action: StringName) -> InputEventAction:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = true
	return event


func _lobby_board(lobby: CareerWarmupLobby) -> void:
	## Operator 18/12/2026: "às vezes não sei onde tenho que ir", a board of mini-quests "que
	## poderia ser colapsável", with an arrow to the marked place.
	var board: ArenaQuests = lobby.board
	var door: Vector2 = lobby.way.exit_marks[0]
	lobby._stroll.stand_on(door + Vector2(3.0, 4.0))
	board.marked = 0
	_expect(board.metres() == -1, "the next bout is a button, not a place")
	board._unhandled_input(_pad_press(JOY_BUTTON_DPAD_UP))
	_expect(board.current().text == LocalText.label("LEAVE THE EVENT") and board.metres() == 5, "▲ from the top marks the last line, the nearest door, 5 m away (%s, %d m)" % [board.current().text, board.metres()])
	lobby._stroll.camera_yaw = atan2(-3.0, -4.0)
	_expect(absf(board.turn()) < 0.01, "looking at the door the arrow points ahead (%.2f)" % board.turn())
	board._process(0.0)
	var lines: int = board._rows.get_child_count()
	board._unhandled_input(_pad_press(JOY_BUTTON_LEFT_STICK))
	board._process(0.0)
	_expect(board.folded and board._rows.get_child_count() == 2 and lines == board.shown().size() + 2, "L3 folds %d lines to the marked one" % lines)
	board._unhandled_input(_pad_press(JOY_BUTTON_LEFT_STICK))
	board._unhandled_input(_pad_press(JOY_BUTTON_DPAD_DOWN))
	_expect(not board.folded and board.marked == 0, "L3 opens it again and ▼ from the last line goes round to the first")


func _shortcut(lobby: CareerWarmupLobby, line: String) -> void:
	## Marks a line of the board and presses ▶ on it, by the pad.
	var texts: Array = lobby.board.shown().map(func(quest: ArenaQuests.Quest) -> String: return quest.text)
	lobby.board.marked = texts.find(LocalText.label(line))
	_expect(lobby.board.marked >= 0, "%s is on the board: %s" % [line, str(texts)])
	lobby.board._unhandled_input(_pad_press(JOY_BUTTON_DPAD_RIGHT))
	lobby._process(0.0)


func _lobby_shortcuts(lobby: CareerWarmupLobby) -> void:
	## Operator 30/12/2026: "o atalho só está funcionando para o next bout", "não tem seta ->
	## para os outros".
	var board: ArenaQuests = lobby.board
	_expect(board.shown().all(func(quest: ArenaQuests.Quest) -> bool: return quest.act.is_valid()), "every line of the board has its ▶")
	lobby._stroll.stand_on(Vector2.ZERO)
	_shortcut(lobby, "WARM-UP AREA")
	_expect(lobby.on_warmup_mats() and lobby.way.contains(lobby._stroll.ground_point()), "▶ on WARM-UP AREA puts him on its mats")
	lobby.stretch()
	var shoes: Array[Dictionary] = [{"kind": "sneakers"}]
	lobby.rig.set_meta(PodiumGear.WORN_META, shoes)
	lobby.way.blocked.append(WarmupArea.mats_rect(lobby.way))  # what the sneakers shut
	_shortcut(lobby, "WARM-UP AREA")
	var beside: Vector2 = lobby._stroll.ground_point()
	_expect(lobby.activity == "walk" and lobby.way.contains(beside) and beside.distance_to(WarmupArea.bag_mark(lobby.way)) <= PodiumGear.REACH_M, "in sneakers, to open floor beside the bag, and the stretch is over")
	lobby.way.blocked.pop_back()
	lobby.rig.remove_meta(PodiumGear.WORN_META)
	if lobby.way.shop_mark.is_finite():
		lobby.activity = "sit"
		lobby._stroll.stand_on(Vector2.ZERO)
		_shortcut(lobby, "STORE")
		_expect(lobby._store_layer != null and lobby.activity == "walk", "▶ on STORE opens it from the bench, and he is on his feet")
		(lobby._store_layer.get_child(0) as CareerHub)._unhandled_input(_pad_press(JOY_BUTTON_B))
		lobby._process(0.0)
		_expect(lobby._store_layer == null and board.visible and not lobby._stroll.hold, "back in the arena he walks on")
	_shortcut(lobby, "LEAVE THE EVENT")
	_expect(not lobby.left_event and board.title_of(board.current()) == LocalText.label("FORFEIT? CONFIRM"), "with a bout ahead, ▶ on LEAVE THE EVENT asks before the forfeit")
	board.step(1)
	_expect(board.asking == null, "marking another line takes the question back")


func _medal_shortcuts(lobby: CareerWarmupLobby, session: CareerSession) -> void:
	## The two errands of a medal, on ▶: the desk of the Absolute and the reporter.
	var entries: PackedStringArray = session.state.absolute_entries.duplicate()
	_shortcut(lobby, "ENTER THE ABSOLUTE")
	_expect(session.absolute_pending() and lobby._notice_label.text == LocalText.label("ENTERED THE ABSOLUTE") and lobby.can_continue(), "▶ on ENTER THE ABSOLUTE enters it, and NEXT BOUT comes to the board")
	session.state.absolute_entries = entries
	lobby._stroll.stand_on(lobby.way.podium_mark)
	_shortcut(lobby, "TALK TO THE PRESS")
	_expect(lobby.interview != null and lobby._stroll.ground_point().distance_to(PushPressReporter.mark(lobby.way)) < 0.01 and not lobby.board.visible, "▶ on TALK TO THE PRESS puts him in front of the reporter, the interview on")
	lobby.interview.free()
	lobby.interview = null
	lobby._walk_on()
	lobby._process(0.0)


func _test_save_with_who_came_back() -> void:
	## Two athletes left the roster on 29/12/2026 and came back on the 30th, with six others in
	## new ids. A career that had met them goes on where it was.
	var back: PackedStringArray = ["feather_20", "middle_21"]
	var ids: Array = CareerRoster.all().map(func(row: Dictionary) -> String: return str(row["id"]))
	_expect(ids.size() == 151 and Array(back).all(func(id: String) -> bool: return id in ids), "the two are in the roster (%d athletes)" % ids.size())
	_expect("feather_21" in ids and "feather_22" in ids and "middle_20" in ids, "the ids around theirs did not move")
	var known: CareerState = CareerState.new_career()
	known.relations = {"middle_21": -CareerRelations.LIMIT, "feather_20": CareerRelations.LIMIT}
	known.feud = PackedStringArray(["middle_21"])
	known.roster_log = {"middle_21": {"w": 4, "l": 0, "flo": 90, "ibjjf": [{"season": known.year, "placement": 1, "stars": 4}]}, "gone_99": {"w": 1, "l": 1, "flo": 0, "ibjjf": []}}
	known.circuit["ovr"] = {"middle_21": 91}
	var state: CareerState = CareerState.from_dict(known.to_dict())
	_expect(state.roster_log == known.roster_log and state.relations == known.relations, "the save keeps what it had written about them")
	var mica: Dictionary = CareerRoster.all(state).filter(func(row: Dictionary) -> bool: return row["id"] == "middle_21")[0]
	_expect(int(mica["overall"]) == 91 and CareerRoster.record_of(state, mica).x == int(mica["wins"]) + 4, "and his rating and record go on from there")
	CareerCircuit.new_year(state, null)
	_expect(CareerRoster.all(state).size() >= 151, "a new year goes by with an id nobody has any more in the log")


## Operator's table of 30/12/2026; Renato Canuto from Wikipedia, for the division it left out.
const CHAMPIONS: Dictionary = {
	"BANTAMWEIGHT": "Jalen Fonacier", "LIGHTWEIGHT": "Renato Canuto", "WELTERWEIGHT": "Andrew Tackett",
	"MIDDLEWEIGHT": "William Tackett", "LIGHT HEAVYWEIGHT": "Mason Fowler",
}


func _test_older_belts(kg: float) -> void:
	## A save from before the real champions: they take the belts, except the player's own.
	var saved: Dictionary = CareerState.new_career().to_dict()
	saved.erase("ufc_champions")
	var own: String = CareerUfcBjj.division_for(kg)
	saved["ufc_belts"] = {own: CareerUfcBjj.PLAYER, "MIDDLEWEIGHT": "middle_20"}
	var state: CareerState = CareerState.from_dict(saved)
	_expect(CareerUfcBjj.belt(state, own) == CareerUfcBjj.PLAYER and CareerUfcBjj.belt(state, "MIDDLEWEIGHT") == CareerUfcBjj.CHAMPIONS["MIDDLEWEIGHT"], "an older save gets the real champions and keeps the player's belt")
	state.ufc_belts["MIDDLEWEIGHT"] = "middle_20"
	_expect(CareerUfcBjj.belt(CareerState.from_dict(state.to_dict()), "MIDDLEWEIGHT") == "middle_20", "once only: later champions stay")
	var challenger: CareerState = CareerState.new_career()
	challenger.ufc_run = CareerUfcBjj.RUN_FOR_TITLE
	var andrew: Dictionary = CareerUfcBjj.opponent(challenger, kg, 60)
	_expect(andrew["name"] == "Andrew Tackett" and float(andrew["weight_kg"]) <= CareerUfcBjj.limit_kg("WELTERWEIGHT"), "the champion makes the weight of his belt (%.1f kg)" % float(andrew["weight_kg"]))


func _test_ufc_bjj_belts() -> void:
	## Operator 19/12/2026: UFC BJJ has its own men's divisions, and roster athletes hold
	## the belts.
	var state: CareerState = CareerState.new_career()
	var names: PackedStringArray = CareerUfcBjj.names()
	_expect(names.size() == 5 and CareerUfcBjj.division_for(60.0) == "BANTAMWEIGHT" and CareerUfcBjj.division_for(77.0) == "WELTERWEIGHT" and CareerUfcBjj.division_for(120.0) == "LIGHT HEAVYWEIGHT", "UFC BJJ: five divisions by weight, the heaviest open upward")
	var seen: Dictionary = {}
	for division: String in names:
		var pool: Array[Dictionary] = CareerUfcBjj.pool(state, division)
		var holder: Array[Dictionary] = pool.filter(func(row: Dictionary) -> bool: return str(row["id"]) == CareerUfcBjj.belt(state, division))
		_expect(pool.size() >= 3 and holder.size() == 1 and holder[0]["name"] == CHAMPIONS[division] and int(holder[0]["overall"]) >= 84, "UFC BJJ %s: its real champion holds the belt (%s, %d athletes)" % [division, str(holder.map(func(row: Dictionary) -> String: return row["name"])), pool.size()])
		for row: Dictionary in pool:
			_expect(CareerUfcBjj.division_of(row) == division and not seen.has(row["id"]), "UFC BJJ %s: %s is in one division" % [division, row["id"]])
			seen[row["id"]] = true
	var kg: float = 77.0
	# Operator 20/12/2026: the UFC BJJ champion led the IBJJF and the Flo rankings too.
	var open_circuit: Array[Dictionary] = CareerRoster.circuit(state)
	var away: Dictionary = CareerUfcBjj.exclusive(state)
	var taken: Callable = func(row: Dictionary) -> bool: return away.has(str(row["id"]))
	_expect(away.size() == CareerUfcBjj.EXCLUSIVE_PER_DIVISION * names.size() and open_circuit.size() == CareerRoster.all(state).size() - away.size() and not open_circuit.any(taken), "three of each UFC BJJ division are exclusive, out of the open circuit (%d)" % away.size())
	for each: String in names:
		_expect(away.has(CareerUfcBjj.belt(state, each)), "%s: the champion is one of them" % each)
	var ranked: Array = []
	for weight: String in CareerRoster.divisions():
		ranked.append_array(CareerRoster.in_division(weight, state))
	_expect(not ranked.any(taken) and ranked.size() == open_circuit.size(), "nobody exclusive is in an IBJJF division (%d ranked)" % ranked.size())
	var division: String = CareerUfcBjj.division_for(kg)
	var champion: String = CareerUfcBjj.belt(state, division)
	var card: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ufccard_%d_2" % state.year)
	var rival: Dictionary = CareerUfcBjj.opponent(state, kg, 60)
	var cup: CareerTournament = CareerTournament.create(card, 60, "Gym", "Me", kg, -1, state)
	_expect(str(rival["id"]) != champion and CareerUfcBjj.division_for(float(rival["weight_kg"])) == division, "a fight night pairs him with a contender of his division")
	_expect(cup.next_opponent().roster_id == str(rival["id"]) and not cup.title_bout, "and the card seats that athlete, with no belt on the line")
	for _win: int in range(CareerUfcBjj.RUN_FOR_TITLE):
		CareerUfcBjj.settle(state, kg, true, "", false)
	cup = CareerTournament.create(card, 60, "Gym", "Me", kg, -1, state)
	_expect(state.ufc_run == CareerUfcBjj.RUN_FOR_TITLE and cup.title_bout and cup.next_opponent().roster_id == champion, "%d fight night wins in a row: the next one is against the champion, for the belt" % CareerUfcBjj.RUN_FOR_TITLE)
	var followers: int = state.followers
	CareerUfcBjj.settle(state, kg, true, champion, true)
	var table: Array[Dictionary] = CareerUfcBjj.table(state, division, "Me", true, 60)
	_expect(CareerUfcBjj.belt(state, division) == CareerUfcBjj.PLAYER and state.followers == followers + CareerUfcBjj.TITLE_FOLLOWERS, "winning it gives him the belt and the followers")
	_expect(bool(table[0]["is_player"]) and bool(table[0]["champion"]) and table.size() == CareerUfcBjj.pool(state, division).size() + 1, "and he leads the division's table as champion")
	_expect(not bool(CareerUfcBjj.table(state, names[0], "Me", false, 60)[0]["is_player"]), "he is not on another division's table")
	var challenger: Dictionary = CareerUfcBjj.opponent(state, kg, 60)
	_expect(CareerUfcBjj.title_bout(state, kg) and str(challenger["id"]) == str(CareerUfcBjj.pool(state, division)[0]["id"]), "the champion defends against the best contender")
	_expect(CareerState.from_dict(state.to_dict()).ufc_belts.get(division) == CareerUfcBjj.PLAYER, "the belt is in the save")
	CareerUfcBjj.settle(state, kg, false, str(challenger["id"]), true)
	_expect(CareerUfcBjj.belt(state, division) == str(challenger["id"]) and state.ufc_run == 0 and not CareerUfcBjj.title_bout(state, kg), "losing hands the belt to who beat him and ends the run")
	_test_older_belts(kg)
	state.ufc_belts[division] = "gone"
	_expect(CareerUfcBjj.belt(state, division) == str(CareerUfcBjj.pool(state, division)[0]["id"]), "a belt whose holder retired goes to the best of the division")


func _test_entries_ahead_and_roster_life() -> void:
	## Operator 19/12/2026: entries made ahead were lost, UFC BJJ cards kept coming under the
	## FloGrappling contract, the roster's records never moved, the Trials began in the quarterfinals.
	var state: CareerState = CareerState.new_career()
	state.month = 2
	state.week = 1
	var card: CareerCalendar.CareerEvent = CareerUfcInvite.next_card(state)
	var open_id: String = "ibjjfopen_%d_6" % state.year
	state.active_contract = CareerMedia.FLO_OFFER.duplicate()
	state.ufc_invites.append(card.id)
	state.registrations = {open_id: 150, card.id: CareerSession.ENTERED}
	var cash: int = state.cash
	CareerUfcInvite.restore_booking(state)
	_expect(state.registrations.has(open_id) and state.cash == cash, "loading under the FloGrappling contract keeps the entries made ahead")
	_expect(not state.registrations.has(card.id) and CareerUfcInvite.booked_card(state) == null, "and books no UFC BJJ card")
	CareerUfcInvite.weekly_check(state)
	_expect(state.invites.all(func(invite: Dictionary) -> bool: return invite.get("kind") != CareerUfcInvite.KIND), "nor does the matchmaker write")
	var guest: CareerState = CareerState.new_career()
	guest.month = 2
	guest.registrations = {open_id: 150}
	CareerUfcInvite.book(guest, card)
	_expect(guest.registrations.has(open_id) and guest.registrations.has(card.id), "a free agent's accepted card closes no other entry")
	var before: int = 0
	var after: int = 0
	for athlete: Dictionary in CareerRoster.all(state):
		before += CareerRoster.record_of(state, athlete).x + CareerRoster.record_of(state, athlete).y
	for week: int in range(12):
		state.week = 1 + week % 4
		state.month = 2 + week / 4
		CareerRoster.live_week(state)
	for athlete: Dictionary in CareerRoster.all(state):
		after += CareerRoster.record_of(state, athlete).x + CareerRoster.record_of(state, athlete).y
	_expect(after > before + 100, "three months of events move the records of the roster (%d bouts)" % (after - before))
	var trials: CareerCalendar.CareerEvent = null
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(CareerState.START_YEAR + 1, month):
			if event.ruleset == BoutRules.ADCC_TRIALS:
				trials = event
	_expect(trials != null and CareerTournament.create(trials, 70, "Gym", "Me", 77.0, -1, state).entrants.size() == 16, "the ADCC Trials is a bracket of 16")
