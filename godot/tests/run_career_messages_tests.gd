extends SceneTree
## The career's secondary systems after the operator's simplification of 16/12/2026
## ("o primário é sempre o grind de lutas e eventos de luta"): sponsor categories,
## quests and mood, the exclusivity contracts, messages, magazine covers, entry
## batches, the repeated camp and the skipped weeks.

const SAVE: String = "user://open_mat_tests/career_messages_save.json"
const FIGHTER: String = "user://open_mat_tests/career_messages_fighter.json"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_categories()
	_test_quests()
	_test_exclusivity()
	_test_side_jobs()
	_test_covers()
	_test_batches()
	_test_old_save()
	_test_repeat_camp()
	_test_skip_to_event()
	_test_threads()
	await _test_messages_tab()
	print("Godot career messages tests: %d passed, %d failed" % [_passed, _failed])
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


func _event(year: int, month: int, org: String) -> CareerCalendar.CareerEvent:
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(year, month):
		if event.org == org and not event.invite_only:
			return event
	return null


func _test_categories() -> void:
	## Operator 16/12/2026: "três categorias diferentes de patrocínio", and Fuji Mats
	## and Monster "não patrocinam o atleta e sim o evento".
	var by_category: Dictionary = {}
	for entry: Dictionary in CareerCatalog.SPONSORS:
		by_category[CareerSponsorship.category(entry)] = int(by_category.get(CareerSponsorship.category(entry), 0)) + 1
	_expect(by_category == {"NUTRITION": 4, "FIGHTWEAR": 6, "SPORTSWEAR": 3}, "thirteen brands in three categories: %s" % str(by_category))
	var state: CareerState = CareerState.new_career()
	state.followers = 10000
	for event_brand: String in ["fuji_mats", "monster"]:
		_expect(CareerCatalog.sponsor(event_brand).is_empty() and CareerMedia.sponsor_offer(state, event_brand).is_empty(), "%s never writes to the athlete" % event_brand)
	CareerSponsorship.sign(state, CareerCatalog.sponsor("tatami"), 400)
	CareerSponsorship.sign(state, CareerCatalog.sponsor("gatorade"), 3000)
	CareerSponsorship.sign(state, CareerCatalog.sponsor("oakley"), 2500)
	_expect(state.sponsors.size() == 3, "one brand of each category at the same time")
	_expect(CareerSponsorship.conflicts(state, CareerCatalog.sponsor("red_bull")) == PackedStringArray(["gatorade"]), "a second nutrition brand takes the first one's place")
	var ended: PackedStringArray = CareerSponsorship.sign(state, CareerCatalog.sponsor("braus"), 3500)
	_expect(ended == PackedStringArray(["tatami"]) and state.sponsors.size() == 3 and not state.sponsors.has("tatami"), "signing Braus ends Tatami")
	_expect(str(state.feed[0]["outlet"]) == "braus" and "1 podium" in str(state.feed[0]["text"]), "the brand writes its first goal: %s" % state.feed[0]["text"])


func _test_quests() -> void:
	## Operator 16/12/2026: "humor da marca e dinâmica tipo quests para passar de nível
	## ou perder o contrato".
	var state: CareerState = CareerState.new_career()
	CareerSponsorship.sign(state, CareerCatalog.sponsor("jocko_fuel"), 4500)
	var deal: Dictionary = state.sponsors["jocko_fuel"]
	_expect(deal["quest"] == {"kind": "subs", "target": 2, "progress": 0, "deadline": state.stamp() + 12}, "Jocko Fuel asks for two submissions in three months")
	var bout: CareerResults.Summary = CareerResults.Summary.new()
	bout.won = true
	bout.method = "points"
	CareerSponsorship.record_bout(state, bout)
	_expect(int(deal["quest"]["progress"]) == 0, "a win on points is not a submission")
	bout.method = "submission"
	CareerSponsorship.record_bout(state, bout)
	CareerSponsorship.record_bout(state, bout)
	_expect(int(bout.earnings["JOCKO FUEL QUEST"]) == 4500 and CareerImage.mood(deal) == 1 and int(deal["quest"]["progress"]) == 0, "the quest done pays the fee, cheers the brand and brings the next one")
	deal["mood"] = CareerImage.MOOD_MAX
	CareerSponsorship.record_bout(state, bout)
	CareerSponsorship.record_bout(state, bout)
	_expect(CareerSponsorship.level(state, "jocko_fuel") == 2 and int(deal["monthly"]) == 5625 and int(deal["quest"]["target"]) == 3, "with the brand at its happiest the deal levels up and asks for more")
	_check_missed_quest(state, deal)


func _check_missed_quest(state: CareerState, deal: Dictionary) -> void:
	var report: CareerWeek.MonthReport = CareerWeek.MonthReport.new()
	CareerSponsorship.close_month(state, report)
	_expect(CareerImage.mood(deal) == 0 and state.sponsors.has("jocko_fuel"), "a month inside the deadline changes nothing")
	deal["quest"]["deadline"] = state.stamp() + 1
	CareerSponsorship.close_month(state, report)
	_expect(CareerImage.mood(deal) == -1 and int(deal["quest"]["deadline"]) == state.stamp() + 13 and "missed" in str(state.feed[0]["text"]), "a missed goal upsets the brand, which sends another")
	deal["mood"] = -CareerImage.MOOD_MAX
	deal["quest"]["deadline"] = state.stamp() + 1
	CareerSponsorship.close_month(state, report)
	_expect(not state.sponsors.has("jocko_fuel") and report.notes.has("JOCKO FUEL ENDED THE DEAL"), "one more miss with the brand at the bottom ends the contract")
	_expect(str(state.feed[0]["outlet"]) == "jocko_fuel" and not deal.has("strikes"), "the brand says so in its own conversation, with no strikes")


func _test_exclusivity() -> void:
	## Operator 16/12/2026: "um contrato com a flograppling só te permite lutar eventos
	## da flograppling (ibjjf e adcc) enquanto que um contrato com o UFC BJJ só te
	## permite lutar eventos do UFC BJJ".
	var session: CareerSession = _session()
	var state: CareerState = session.state
	state.cash = 5000
	state.followers = CareerMedia.FLO_FOLLOWERS
	_expect(CareerMedia.contract_offers(state, CareerMedia.FLO_WINS).is_empty(), "followers and wins without a gold bring no contract")
	state.bout_results.append({"event": "IBJJF OPEN", "org": "IBJJF", "placement": 1, "won": true})
	_expect(CareerMedia.contract_offers(state, CareerMedia.FLO_WINS - 1).is_empty(), "one win short")
	var offers: Array[Dictionary] = CareerMedia.contract_offers(state, CareerMedia.FLO_WINS)
	_expect(offers.size() == 1 and str(offers[0]["org"]) == "FLOGRAPPLING", "an IBJJF gold, 6 wins and 3,000 followers bring FloGrappling")
	var ufc_open: CareerCalendar.CareerEvent = _event(2026, 3, "UFC BJJ")
	var ibjjf: CareerCalendar.CareerEvent = _event(2026, 3, "IBJJF")
	_expect(session.register(ufc_open) and session.register(ibjjf), "a free agent enters both")
	var cash: int = state.cash
	var paid: int = CareerSession.paid_fee(state, ufc_open)
	CareerMedia.weekly_invites(state, CareerMedia.FLO_WINS)
	_expect(not state.invites.any(func(waiting: Dictionary) -> bool: return str(waiting["kind"]) == "contract"), "the contract is picked in ENDORSEMENTS & DEALS, not offered by message")
	_expect(not CareerMedia.choose_contract(state, "UFC BJJ", CareerMedia.FLO_WINS), "a contract not earned cannot be signed")
	_expect(CareerMedia.choose_contract(state, "FLOGRAPPLING", CareerMedia.FLO_WINS) and "UFC BJJ is closed" in str(state.feed[1]["text"]), "signing it leaves a message that says which events it closes")
	_expect(not state.is_free_agent() and CareerMedia.blocked_orgs(state) == PackedStringArray(["UFC BJJ"]), "signed: the UFC BJJ is closed")
	_expect(not state.registrations.has(ufc_open.id) and state.registrations.has(ibjjf.id) and state.cash == cash + paid, "the closed event's entry comes back, the IBJJF one stays")
	_expect(session.register_block_reason(ufc_open) == "LOCKED BY CONTRACT" and session.register_block_reason(_event(2026, 4, "IBJJF")) == "", "the calendar says why")
	for card: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 4):
		if card.invite_only:
			_expect(session.register_block_reason(card) == "LOCKED BY CONTRACT", "the UFC BJJ card is closed too")
	state.followers = CareerMedia.CONTRACT_FOLLOWERS
	_expect(CareerMedia.contract_offers(state, 20).is_empty(), "one exclusivity contract at a time")
	_check_flo_quest(state, ibjjf, ufc_open)
	for month: int in range(12):
		CareerMedia.contract_month_passed(state)
	_expect(state.is_free_agent() and str(state.feed[0]["outlet"]) == CareerCatalog.FLOGRAPPLING, "after 12 months the athlete is a free agent again")
	state.active_contract = CareerMedia.UFC_OFFER.duplicate()
	_expect(CareerMedia.blocked_orgs(state) == PackedStringArray(["IBJJF", "ADCC"]) and session.register_block_reason(_event(2026, 4, "IBJJF")) == "LOCKED BY CONTRACT", "the UFC BJJ contract closes IBJJF and ADCC")


func _test_side_jobs() -> void:
	## Operator 16/12/2026: "seminário e instrucional viram mensagens também,
	## instrucional vai pela bjj fanatics [...] e o seminário vai de outras pessoas
	## fictícias".
	var state: CareerState = CareerState.new_career()
	state.followers = 4000
	var seminar: Dictionary = CareerMedia.seminar_invite(state)
	var hosts: Array = CareerCatalog.SEMINAR_HOSTS.map(func(host: Dictionary) -> String: return str(host["name"]))
	_expect(str(seminar["outlet"]) in hosts and str(CareerCatalog.sender(str(seminar["outlet"]))["name"]) == str(seminar["outlet"]), "the seminar comes from an invented academy owner")
	CareerMedia.add_invite(state, seminar)
	var cash: int = state.cash
	CareerMedia.resolve_invite(state, str(seminar["id"]), true)
	_expect(state.cash == cash + 1800 and state.followers == 4000 + CareerMedia.SEMINAR_GAIN and state.slots == CareerState.empty_slots(), "accepting pays on the spot and takes no camp block")
	var course: Dictionary = CareerMedia.instructional_invite(state)
	_expect(str(course["outlet"]) == "bjj_fanatics" and str(CareerCatalog.sender("bjj_fanatics")["name"]) == "BJJ FANATICS", "the instructional comes from BJJ Fanatics")
	CareerMedia.add_invite(state, course)
	# Operator 18/12/2026: "só paga na hora depois acaba, não paga royalties durante os
	# meses seguintes", "se repete durante grandes atos".
	var fee: int = CareerMedia.course_fee(state)
	var before_course: int = state.cash
	CareerMedia.resolve_invite(state, str(course["id"]), true)
	_expect(state.instructionals_owned.size() == 1 and state.cash == before_course + fee and fee >= 1800, "recording it pays once, on the day (%d MC)" % fee)
	_expect(not CareerWeek.month_forecast(state).income.has("INSTRUCTIONAL ROYALTIES"), "and nothing in the months after")
	_expect(not CareerMedia.instructional_due(state), "no other course is asked for with nothing new done")
	state.followers += CareerMedia.INSTRUCTIONAL_STEP_FOLLOWERS
	_expect(CareerMedia.instructional_due(state), "%d more followers bring another" % CareerMedia.INSTRUCTIONAL_STEP_FOLLOWERS)
	state.followers -= CareerMedia.INSTRUCTIONAL_STEP_FOLLOWERS
	state.ibjjf_results.append({"placement": 1, "stars": 4})
	_expect(CareerMedia.instructional_due(state), "and so does a Grand Slam gold")
	state.ibjjf_results.pop_back()
	state.cash = cash + 1800
	# Operator 18/12/2026: a person writes for each brand, outlet and organization.
	for id: String in CareerCatalog.OUTLETS.keys() + CareerCatalog.SPONSORS.map(func(entry: Dictionary) -> String: return str(entry["id"])) + CareerCatalog.ORGS.keys():
		var who: Dictionary = CareerCatalog.sender(id)
		var plain: bool = id in [CareerCatalog.FLO_NEWS, CareerCatalog.GENERAL_NEWS]
		_expect(who.has("person") != plain and (plain or CareerCatalog.sender_label(id) != str(who["name"])), "%s is written by %s" % [id, CareerCatalog.sender_label(id)])
	var podcast: Dictionary = CareerMedia._podcast(state, "mental_models", 120, 280)
	CareerMedia.add_invite(state, podcast)
	var followers: int = state.followers
	CareerMedia.resolve_invite(state, str(podcast["id"]), true)
	_expect(state.followers == followers + 120 and state.cash == cash + 1800 and state.slots == CareerState.empty_slots(), "a podcast gives followers only")
	var late: Dictionary = CareerMedia._podcast(state, "connect_cast", 120, 280)
	CareerMedia.add_invite(state, late)
	state.month += 1
	followers = state.followers
	CareerMedia.prune_invites(state)
	_expect(state.invites.is_empty() and state.followers == followers and state.public_image == CareerImage.HUMBLE_STEP, "a message left unanswered expires at no cost")
	for id: String in ["teaching", "referee", "seminar", "instructional", "podcast"]:
		_expect(CareerCatalog.action(id).is_empty(), "%s is not a camp block" % id)


func _test_covers() -> void:
	var state: CareerState = CareerState.new_career()
	state.career_subs = 4
	var start: int = state.followers
	CareerMedia.offer_cover(state, "IBJJF GRAND SLAM")
	var invite: Dictionary = state.invites[0]
	_expect(str(invite["outlet"]) == "graciemag", "GracieMag asks first")
	CareerMedia.resolve_invite(state, str(invite["id"]), true)
	_expect(state.followers == start + CareerMedia.COVER_GAIN and state.covers.size() == 1, "accepting gives followers and keeps the cover")
	var cover: Dictionary = state.covers[0]
	_expect(int(cover["issue"]) == 221 and str(cover["event"]) == "IBJJF GRAND SLAM" and (cover["lines"] as Array).size() == 3, "the cover's data: issue, title won and three facts")
	var shown: Dictionary = {}
	for post: Dictionary in state.feed:
		if post.has("cover"):
			shown = post
	_expect(str(shown.get("outlet", "")) == "graciemag" and shown["cover"] == cover, "the magazine's conversation carries the cover")
	for line: String in cover["lines"]:
		for entry: Dictionary in CareerCatalog.SPONSORS:
			_expect(str(entry["name"]).to_lower() not in line.to_lower(), "no sponsor on the cover: %s" % line)
	CareerMedia.offer_cover(state, "ADCC WORLDS")
	_expect(str(state.invites[0]["outlet"]) == "jj_magazine", "the two magazines take turns")
	CareerMedia.resolve_invite(state, str(state.invites[0]["id"]), false)
	_expect(state.covers.size() == 1 and state.followers == start + CareerMedia.COVER_GAIN, "declining keeps nothing")
	var saved: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	_expect(saved.covers.size() == 1 and int(saved.covers[0]["issue"]) == 221 and str(saved.covers[0]["outlet"]) == "graciemag", "the cover survives a reload as data")
	for outlet: String in CareerMedia.COVER_OUTLETS:
		_expect(MagazineCover.LAYOUTS.has(outlet), "%s has its own layout" % outlet)
		cover["outlet"] = outlet
		var page: MagazineCover = MagazineCover.create(cover, CafProfile.new(), 600.0)
		root.add_child(page)
		var printed: String = ""
		for label: Node in page.find_children("*", "Label", true, false):
			printed += (label as Label).text + "|"
		_expect("IBJJF GRAND SLAM" in printed.to_upper() and "221" in printed, "%s prints the title and the issue" % outlet)
		_expect(is_equal_approx(page.size.y, 600.0) and is_equal_approx(page.size.x / page.size.y, MagazineCover.BASE.x / MagazineCover.BASE.y), "%s keeps the page's proportion" % outlet)
		page.free()


func _test_batches() -> void:
	## Operator 16/12/2026: "todas essas federações tem sistemas de lotes".
	var session: CareerSession = _session()
	var open: CareerCalendar.CareerEvent = _event(2026, 3, "IBJJF")
	_expect(CareerCalendar.entry_fee(open, 4) == roundi(open.fee * 0.8) and CareerCalendar.entry_fee(open, 9) == roundi(open.fee * 0.8), "four weeks or more ahead: early batch, 20% off")
	_expect(CareerCalendar.entry_fee(open, 3) == open.fee and CareerCalendar.entry_fee(open, 2) == open.fee, "two or three weeks ahead: the full price")
	_expect(CareerCalendar.entry_fee(open, 1) == roundi(open.fee * 1.25) and CareerCalendar.entry_fee(open, 0) == roundi(open.fee * 1.25), "the event's week or the one before: 25% more")
	_expect(CareerCalendar.weeks_to_next_batch(6) == 3 and CareerCalendar.weeks_to_next_batch(4) == 1 and CareerCalendar.weeks_to_next_batch(3) == 2 and CareerCalendar.weeks_to_next_batch(1) == 0, "how long each price lasts")
	_expect(CareerCalendar.BATCHES[CareerCalendar.batch(5)] == "EARLY BATCH" and CareerCalendar.BATCHES[CareerCalendar.batch(0)] == "LATE BATCH", "the batches have names")
	session.state.cash = 1000
	session.register(open)
	var early: int = 1000 - session.state.cash
	_expect(early == roundi(open.fee * 0.8) and CareerSession.paid_fee(session.state, open) == early, "the registration keeps what was paid")
	session.state.month = open.month
	session.state.week = maxi(1, open.week - 2)
	if session.weeks_until(open) > 0:
		_expect(session.unregister(open) and session.state.cash == 1000, "leaving returns what was paid, not today's price")
	var saved: CareerState = CareerState.from_dict({"registrations": {open.id: CareerSession.ENTERED}})
	_expect(CareerSession.paid_fee(saved, open) == open.fee, "an entry from an older save counts as the full price")


func _test_old_save() -> void:
	var old: Dictionary = {
		"hype": 1234, "interview_hype": 80, "creonte_flag": true, "origin_gym_id": "atos_hq", "active_gym_id": "atos_hq",
		"sponsor_commitments": [{"sponsor": "kingz"}], "sponsor_schedule_key": "2026-1",
		"slots": ["teaching", "drill", "referee", "seminar", "rest"],
		"invites": [{"id": "pod_mental_models", "kind": "podcast", "outlet": "mental_models", "a_label": "A", "a_hype": 5, "b_label": "B", "b_hype": 9, "expires_at": 99}, {"id": "call_1", "kind": "sponsor_call", "expires_at": 99}],
		"sponsors": {"monster": {"id": "monster", "monthly": 9000}, "tatami": {"id": "tatami", "monthly": 400, "strikes": 1}, "kingz": {"id": "kingz", "monthly": 900}},
	}
	var state: CareerState = CareerState.from_dict(old)
	_expect(state.followers == 1234, "hype loads as followers")
	_expect(state.invites.size() == 1 and int(state.invites[0]["a_followers"]) == 5 and int(state.invites[0]["b_followers"]) == 9, "messages keep their numbers and a brand's call is gone")
	_expect(state.sponsors.keys() == ["kingz"] and int(state.sponsors["kingz"]["quest"]["target"]) == 2, "Monster leaves and of two fightwear deals the bigger one stays: %s" % str(state.sponsors.keys()))
	_expect(state.slots == PackedStringArray(["", "drill", "", "", "rest"]) and state.active_gym_id == "atos_hq", "the camp keeps training and recovery, and the academy stays")
	var written: Dictionary = state.to_dict()
	for gone: String in ["hype", "creonte_flag", "origin_gym_id", "sponsor_commitments", "sponsor_schedule_key"]:
		_expect(not written.has(gone), "%s is not saved any more" % gone)


func _test_repeat_camp() -> void:
	## Operator 16/12/2026, QoL: "Repetir o camp".
	var state: CareerState = CareerState.new_career()
	state.slots = PackedStringArray(["drill", "rest", "weights", "", "physio"])
	CareerWeek.advance_week(state, null)
	_expect(state.week == 2 and state.slots == PackedStringArray(["drill", "rest", "weights", "", ""]), "the next week opens with the same blocks, and never books paid recovery: %s" % str(state.slots))
	_expect(not CareerWeek.camp_done(state), "and they can still be changed")
	var worn: CareerState = CareerState.new_career()
	worn.monthly_fatigue = 95
	worn.slots = PackedStringArray(["sparring", "sparring", "sparring", "", ""])
	CareerWeek.advance_week(worn, null)
	_expect(CareerWeek.planned_energy(worn) >= 0 and Array(worn.slots).count("sparring") < 3, "a tired athlete repeats only what the energy allows: %s" % str(worn.slots))


func _test_skip_to_event() -> void:
	## Operator 16/12/2026, QoL: "Pular até o evento".
	var session: CareerSession = _session()
	_expect(session.skip_stop_reason() == "NO EVENT REGISTERED" and session.skip_to_event().weeks == 0, "nothing to skip to without a registration")
	session.state.cash = 5000
	var open: CareerCalendar.CareerEvent = _event(2026, 3, "IBJJF")
	session.register(open)
	_expect(session.skip_stop_reason().is_empty(), "with an event ahead the weeks can be skipped")
	var first: CareerSession.Skip = session.skip_to_event()
	_expect(first.weeks == 4 and first.report != null and first.reason.is_empty() and session.state.month == 2, "a month close stops the run to show its report")
	var last: CareerSession.Skip = first
	for run: int in range(4):
		if last.reason.is_empty():
			last = session.skip_to_event()
	_expect(last.reason == "EVENT THIS WEEK" and session.fight_event() != null and session.fight_event().id == open.id, "the run ends in the event's week: %s" % last.reason)
	_expect(session.skip_to_event().weeks == 0, "and goes no further")
	var waiting: CareerSession = _session()
	waiting.state.cash = 5000
	waiting.register(open)
	CareerMedia.add_invite(waiting.state, CareerMedia._podcast(waiting.state, "mental_models", 120, 280))
	_expect(waiting.skip_stop_reason() == "A MESSAGE WAITS FOR YOUR ANSWER", "a message to answer holds the skip")
	waiting.state.invites.clear()
	waiting.state.monthly_fatigue = CareerWeek.HIGH_FATIGUE
	_expect(waiting.skip_stop_reason() == "FATIGUE TOO HIGH", "so does high fatigue")
	waiting.state.monthly_fatigue = 0
	waiting.state.injured = true
	_expect(waiting.skip_stop_reason() == "INJURED", "and an injury")
	waiting.state.injured = false
	waiting.state.slots = PackedStringArray(["sparring", "sparring", "sparring", "", ""])
	var worn: CareerSession.Skip = waiting.skip_to_event()
	_expect(worn.weeks >= 1 and worn.weeks <= CareerSession.SKIP_LIMIT, "a hard camp repeated runs some weeks: %d (%s)" % [worn.weeks, worn.reason])


func _test_threads() -> void:
	var state: CareerState = CareerState.new_career()
	state.post("flo_news", "Open result", 80)
	state.month = 2
	state.post("kingz", "Quest done.", 0)
	state.post("flo_news", "Grand Slam result", 200)
	CareerMedia.add_invite(state, CareerMedia._podcast(state, "mental_models", 120, 280))
	var threads: Array[Dictionary] = CareerThreads.all(state)
	_expect(threads.map(func(thread: Dictionary) -> String: return str(thread["sender"])) == ["mental_models", "flo_news", "kingz"], "who waits for an answer first, then the newest message")
	var flo: Dictionary = threads[1]
	_expect((flo["messages"] as Array).size() == 2 and str(flo["messages"][0]["text"]) == "Open result" and int(flo["unread"]) == 2, "a conversation reads oldest first")
	_expect(CareerThreads.preview(threads[0]) == str(state.invites[0]["title"]) and CareerThreads.preview(flo) == "Grand Slam result", "the list shows what waits, or the last message")
	_expect(CareerThreads.unread_count(state) == 4 and CareerThreads.waiting_count(state) == 1, "the badge counts unread and waiting")
	CareerThreads.mark_read(state, "flo_news")
	_expect(CareerThreads.unread_count(state) == 2 and state.unread_feed == 1, "opening a conversation reads it")
	_expect(CareerThreads.stamp_text(5) == "WEEK 2 · FEB 2026" and CareerThreads.stamp_text(48 + 47) == "WEEK 4 · DEC 2027", "a stamp reads as week, month and year")
	_expect(CareerOfficeTab.waiting_text(state) != CareerOfficeTab.waiting_text(CareerState.new_career()), "the list says how many wait")


func _test_messages_tab() -> void:
	## Operator 16/12/2026: "digitação de quem contacta (...) + respostas pré prontas".
	var session: CareerSession = _session()
	var state: CareerState = session.state
	var start: int = state.followers
	state.post("flo_news", "Open result", 80)
	CareerMedia.add_invite(state, CareerMedia._podcast(state, "mental_models", 120, 280))
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	await process_frame
	hub.switch_tab(CareerHeader.OFFICE_TAB)
	await process_frame
	var office: CareerOfficeTab = hub.tabs[CareerHeader.OFFICE_TAB] as CareerOfficeTab
	_expect(office.thread_buttons.size() == 2 and office.office_buttons.size() == 2 and office.conversation.sender == "mental_models", "two conversations, the waiting one open, and the two office buttons")
	_expect(hub.header.office_badge.visible and "REPLY" in hub.footer_label.text, "the badge is on and ✕ is prompted as reply: " + hub.footer_label.text)
	office._open(0, true)
	_expect(office.conversation.sender == "mental_models" and not office.conversation.typing, "the conversation already on screen is not typed again")
	office.open_sender = ""
	office._open(0, true)
	_expect(office.conversation.typing and office.conversation.reply_buttons.all(func(button: Button) -> bool: return button.disabled), "a new message is typed first, and the replies wait")
	office.conversation.reply_buttons[0].pressed.emit()
	_expect(state.invites.size() == 1, "nothing is sent while the other side types")
	office._press(0)
	await process_frame
	_expect(not office.conversation.typing and root.gui_get_focus_owner() == office.conversation.reply_buttons[0] and "SEND" in hub.footer_label.text, "✕ skips the typing and goes to the ready replies")
	_expect(office.conversation.reply_buttons.size() == 2 and "HUMBLE" in office.conversation.reply_buttons[0].text.to_upper(), "the replies are the two written answers")
	var motion: bool = UiTokens.reduce_motion()
	if not motion:
		office.conversation._process(CareerConversation.TYPING_SEC + 0.1)
	office.conversation.reply_buttons[1].pressed.emit()
	await process_frame
	_expect(state.invites.is_empty() and state.followers == start + 280 and state.public_image < 0, "the trash talk reply is sent")
	office = hub.tabs[CareerHeader.OFFICE_TAB] as CareerOfficeTab
	var sent: Dictionary = {}
	for post: Dictionary in state.feed:
		if str(post["outlet"]) == "mental_models":
			sent = post
	_expect(str(sent.get("reply", "")) != "" and bool(sent["read"]), "the exchange stays in the conversation with the athlete's answer")
	_expect(office.thread_buttons.size() == 2 and office.conversation.reply_buttons.is_empty(), "and no reply is left to give")
	hub.run_week()
	await process_frame
	_expect(state.week == 2, "the week runs with unread messages")
	hub.queue_free()
	await process_frame


func _check_flo_quest(state: CareerState, ibjjf: CareerCalendar.CareerEvent, ufc_open: CareerCalendar.CareerEvent) -> void:
	## FloGrappling pays by quest: two podiums at its own events (operator 17/12/2026).
	var podium: CareerResults.Summary = CareerResults.Summary.new()
	podium.placement = 1
	CareerMedia.contract_bout(state, ufc_open, podium)
	_expect(int(CareerMedia.flo_quest(state)["progress"]) == 0, "a podium outside its events does not count")
	CareerMedia.contract_bout(state, ibjjf, podium)
	_expect(not podium.earnings.has("FLOGRAPPLING QUEST") and not CareerWeek.month_forecast(state).income.has("FLOGRAPPLING"), "one podium pays nothing yet, and no month does")
	CareerMedia.contract_bout(state, ibjjf, podium)
	_expect(int(podium.earnings["FLOGRAPPLING QUEST"]) == 1500 and int(CareerMedia.flo_quest(state)["progress"]) == 0, "the second podium pays the quest and brings the next")
