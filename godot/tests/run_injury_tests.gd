extends SceneTree
## Injuries of the career (operator 30/12/2026): the athlete's (CareerInjury), the rivals'
## (CareerLayoffs) and the window with the one decision about them (CareerInjuryModal).

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_healing()
	_test_clinic()
	_test_effects()
	_test_serious_withdraws()
	_test_risks()
	_test_bouts()
	_test_overtraining()
	_test_saves()
	_test_rivals()
	_test_vacant_belt()
	await _test_window()
	print("Godot injury tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, what: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: %s" % what)


func _career(athlete: String = "Test Athlete") -> CareerState:
	var state: CareerState = CareerState.new_career()
	state.athlete = athlete
	return state


func _test_healing() -> void:
	var state: CareerState = _career()
	CareerInjury.strike(state, "ribs", CareerInjury.MODERATE, 3)
	_expect(state.injured and CareerInjury.weeks(state) == 3 and CareerInjury.out_weeks(state) == 0, "a moderate injury does not keep him out")
	CareerWeek.advance_week(state, null)
	_expect(CareerInjury.weeks(state) == 2, "a week heals a week")
	state.slots[0] = "physio"
	CareerWeek.advance_week(state, null)
	_expect(not state.injured, "and a PHYSIO block one more")
	for level: int in range(3):
		var span: Vector2i = CareerInjury.WEEKS[level]
		for week: int in range(1, 5):
			state.week = week
			CareerInjury.strike(state, "knee", level)
			_expect(CareerInjury.weeks(state) >= span.x and CareerInjury.weeks(state) <= span.y, "grade %d lasts %d to %d weeks (%d)" % [level, span.x, span.y, CareerInjury.weeks(state)])


func _test_clinic() -> void:
	var state: CareerState = _career()
	CareerInjury.strike(state, "ribs", CareerInjury.MINOR, 2)
	_expect(CareerInjury.clinic_price(state) == 0 and not CareerInjury.go_to_clinic(state), "a minor one needs no clinic")
	CareerInjury.strike(state, "knee", CareerInjury.SERIOUS, 15)
	state.cash = CareerInjury.CLINIC_PRICE[CareerInjury.SERIOUS] - 1
	_expect(not CareerInjury.go_to_clinic(state) and CareerInjury.weeks(state) == 15, "nobody is treated on credit")
	state.cash += 1
	_expect(CareerInjury.go_to_clinic(state) and state.cash == 0 and CareerInjury.weeks(state) == 8, "the clinic halves what is left, for its price")
	state.cash = 5000
	_expect(not CareerInjury.go_to_clinic(state) and state.cash == 5000, "once per injury")


func _test_effects() -> void:
	var state: CareerState = _career()
	state.last_bout = state.stamp()
	var fresh: float = CareerWeek.preview(state, CareerCatalog.action("drill")).training
	CareerInjury.strike(state, "hand", CareerInjury.MINOR, 2)
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state), 0.9) and is_equal_approx(CareerWeek.preview(state, CareerCatalog.action("drill")).training, fresh), "a minor one costs stamina only")
	CareerInjury.strike(state, "hand", CareerInjury.MODERATE, 4)
	_expect(is_equal_approx(CareerWeek.stamina_ceiling(state), 0.8) and is_equal_approx(CareerWeek.preview(state, CareerCatalog.action("drill")).training, fresh * 0.5), "a moderate one also halves the training")
	state.monthly_fatigue = CareerWeek.HIGH_FATIGUE
	_expect(is_equal_approx(CareerWeek.preview(state, CareerCatalog.action("drill")).training, fresh * 0.5), "overtraining on top does not halve it twice")


func _test_serious_withdraws() -> void:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = "user://test_injury_career.json"
	session.profile_path = "user://test_injury_caf.json"
	var state: CareerState = session.state
	var near: CareerCalendar.CareerEvent = null
	var far: CareerCalendar.CareerEvent = null
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, month):
			if event.org != "IBJJF" or not session.register_block_reason(event).is_empty():
				continue
			if near == null and session.weeks_until(event) in range(1, 9):
				near = event
			elif far == null and session.weeks_until(event) >= 14:
				far = event
	_expect(near != null and far != null and session.register(near) and session.register(far), "entered in an event soon and in one far ahead")
	state.slots = PackedStringArray(["sparring", "drill", "", "", ""])
	CareerInjury.strike(state, "knee", CareerInjury.SERIOUS, 12)
	_expect(not state.registrations.has(near.id) and state.registrations.has(far.id), "out of the first, still in the second")
	_expect(state.slots[0] == "" and state.slots[1] == "drill" and CareerWeek.block_reason(state, 0, CareerCatalog.action("sparring")) == "NOT CLEARED TO SPAR", "no sparring until it heals")
	_expect(session.register_block_reason(near) == "NOT CLEARED TO COMPETE" and not session.register(near), "and the calendar says why")
	state.ufc_invites = PackedStringArray(["ufccard_%d_2" % state.year])
	CareerUfcInvite.book(state, CareerCalendar.event_by_id("ufccard_%d_2" % state.year))
	CareerInjury.strike(state, "knee", CareerInjury.SERIOUS, 12)
	_expect(CareerUfcInvite.booked_card(state) == null and state.ufc_invites.is_empty(), "a booked fight night falls through")
	var card: CareerCalendar.CareerEvent = CareerUfcInvite.next_card(state)
	_expect(card != null and session.weeks_until(card) >= 12, "the next card waits for him (%d weeks)" % (session.weeks_until(card) if card != null else -1))


func _test_risks() -> void:
	var hard: PackedStringArray = ["sparring", "sparring", "drill", "", ""]
	_expect(CareerInjury.training_risk(PackedStringArray(["rest", "physio", "", "", ""]), 90) == 0.0, "rest hurts nobody")
	_expect(is_equal_approx(CareerInjury.training_risk(hard, 85), 4.0 * CareerInjury.training_risk(hard, 10)), "a tired camp hurts four times more")
	var hurt: int = 0
	var parts: Dictionary = {}
	for number: int in range(4000):
		var state: CareerState = _career("Athlete %d" % number)
		CareerInjury.after_training(state, hard, 10)
		if state.injured:
			hurt += 1
			parts[state.injury["part"]] = int(parts.get(state.injury["part"], 0)) + 1
	var rate: float = hurt / 4000.0
	_expect(absf(rate - CareerInjury.training_risk(hard, 10)) < 0.006, "the camp hurts as often as it says (%.4f)" % rate)
	_expect(parts.keys().all(func(part: String) -> bool: return part in CareerInjury.IN_TRAINING), "in the parts a camp hurts: %s" % str(parts))


func _test_bouts() -> void:
	var clean: Array[Dictionary] = [{"won": true, "method": "points"}]
	var tapped: Array[Dictionary] = [{"won": false, "method": "submission", "tapped": RouteTags.SUB_LEG}]
	var forfeit: Array[Dictionary] = [{"won": false, "method": "forfeit"}]
	var counts: PackedInt32Array = [0, 0, 0]
	var legs: bool = true
	var worse: int = 0
	for number: int in range(4000):
		var states: Array[CareerState] = []
		for bouts: Array[Dictionary] in [clean, tapped, forfeit]:
			var state: CareerState = _career("Athlete %d" % number)
			CareerInjury.after_event(state, bouts)
			counts[states.size()] += int(state.injured)
			states.append(state)
		legs = legs and (not states[1].injured or states[1].injury["part"] in ["knee", "ankle"])
		var sore: CareerState = _career("Athlete %d" % number)
		CareerInjury.strike(sore, "knee", CareerInjury.MODERATE, 4)
		CareerInjury.after_event(sore, clean)
		worse += int(CareerInjury.grade(sore) == CareerInjury.SERIOUS)
	_expect(absf(counts[0] / 4000.0 - 0.025) < 0.008, "one bout in forty hurts (%d of 4000)" % counts[0])
	_expect(absf(counts[1] / 4000.0 - 0.145) < 0.02 and legs, "a leg lock he tapped to hurts the leg, far more often (%d)" % counts[1])
	_expect(counts[2] == 0, "a forfeit hurts nobody")
	_expect(absf(worse / 4000.0 - CareerInjury.WORSE_RISK[CareerInjury.MODERATE]) < 0.02, "fighting hurt makes it worse as often as the window says (%d)" % worse)


func _test_overtraining() -> void:
	var state: CareerState = _career()
	state.monthly_fatigue = CareerState.MAX_FATIGUE
	_expect(CareerInjury.grade(state) == CareerInjury.MINOR and CareerInjury.weeks(state) == CareerInjury.OVERUSE_WEEKS, "the maximum fatigue always ends in a minor injury")
	CareerInjury.strike(state, "knee", CareerInjury.SERIOUS, 10)
	state.monthly_fatigue = CareerState.MAX_FATIGUE
	_expect(CareerInjury.grade(state) == CareerInjury.SERIOUS, "and does not replace a worse one")


func _test_saves() -> void:
	var state: CareerState = _career()
	CareerInjury.strike(state, "elbow", CareerInjury.MODERATE, 5)
	state.injury["seen"] = true
	var loaded: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	_expect(loaded.injured and CareerInjury.grade(loaded) == CareerInjury.MODERATE and CareerInjury.weeks(loaded) == 5 and CareerInjury.title(loaded) == CareerInjury.title(state), "the save keeps the injury")
	var old: Dictionary = CareerState.new_career().to_dict()
	old.erase("injury")
	_expect(not CareerState.from_dict(old).injured, "a healthy older save stays healthy")
	old["injured"] = true
	_expect(CareerInjury.grade(CareerState.from_dict(old)) == CareerInjury.MINOR, "an injured older save carries a minor one")


func _test_rivals() -> void:
	var out: int = 0
	var seen: int = 0
	for athlete: String in ["Alex", "Bia", "Caio"]:
		var state: CareerState = _career(athlete)
		state.year += 1
		for row: Dictionary in CareerRoster.all():
			seen += 1
			out += int(CareerLayoffs.weeks_out(state, str(row["id"])) > 0)
	_expect(float(out) / seen > 0.04 and float(out) / seen < 0.2, "about one rival in ten is out (%d of %d)" % [out, seen])
	var state: CareerState = _career()
	state.year += 1
	var hurt: Array[Dictionary] = CareerRoster.all().filter(func(row: Dictionary) -> bool: return CareerLayoffs.weeks_out(state, str(row["id"])) > 1)
	var first: String = str(hurt[0]["id"])
	var left: int = CareerLayoffs.weeks_out(state, first)
	_expect(CareerLayoffs.weeks_out(state, first) == left, "the same week gives the same answer")
	CareerWeek.advance_week(state, null)
	_expect(CareerLayoffs.weeks_out(state, first) == left - 1, "and the next one a week less")
	var there: bool = false
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, month):
			var came: Array[Dictionary] = CareerTournament.attending(event, 80.0, state)
			there = there or came.any(func(row: Dictionary) -> bool: return CareerLayoffs.weeks_out(state, str(row["id"])) > 0)
	_expect(not there, "nobody injured comes to a big event")
	_expect(CareerLayoffs.able(null, hurt).size() == hurt.size(), "outside a career everyone can fight")


func _test_vacant_belt() -> void:
	## Looks for a career whose champion is out for long, and runs the week.
	for number: int in range(3000):
		var state: CareerState = _career("Career %d" % number)
		var held: String = CareerUfcBjj.belt(state, "MIDDLEWEIGHT")
		if CareerLayoffs.weeks_out(state, held) < CareerLayoffs.VACATES_WEEKS:
			continue
		CareerLayoffs.vacate_belts(state)
		var next: String = CareerUfcBjj.belt(state, "MIDDLEWEIGHT")
		_expect(next != held and CareerLayoffs.weeks_out(state, next) == 0, "a champion out for months leaves the belt to one who can fight")
		_expect("UFC BJJ" in str(state.feed[0]["text"]), "and the news says so: %s" % state.feed[0]["text"])
		state.ufc_belts["MIDDLEWEIGHT"] = CareerUfcBjj.PLAYER
		CareerLayoffs.vacate_belts(state)
		_expect(CareerUfcBjj.belt(state, "MIDDLEWEIGHT") == CareerUfcBjj.PLAYER, "the player's belt is his")
		return
	_expect(false, "no career in 3000 has the champion out for long")


func _test_window() -> void:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = "user://test_injury_career.json"
	session.profile_path = "user://test_injury_caf.json"
	session.state.cash = 2000
	CareerInjury.strike(session.state, "knee", CareerInjury.SERIOUS, 14)
	_expect(session.skip_stop_reason() == "INJURED", "a new injury stops the skipped weeks")
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	await process_frame
	await process_frame
	var modal: CareerInjuryModal = hub.modals[0] as CareerInjuryModal if not hub.modals.is_empty() else null
	_expect(modal != null and modal.clinic_button.has_focus(), "the hub opens on the injury, focused on the clinic")
	if modal == null:
		return
	modal.clinic_button.pressed.emit()
	await process_frame
	await process_frame
	_expect(hub.modals.is_empty() and session.state.cash == 500 and CareerInjury.weeks(session.state) == 7, "✕ pays the clinic and the window does not come back")
	_expect(session.skip_stop_reason() != "INJURED", "decided, the weeks can be skipped")
	CareerInjury.strike(session.state, "knee", CareerInjury.SERIOUS, 14)
	hub.announce_injury()
	modal = hub.modals[0] as CareerInjuryModal
	_expect(modal.clinic_button.disabled and modal.rest_button.has_focus(), "without the money, resting is the answer")
	hub.free()
