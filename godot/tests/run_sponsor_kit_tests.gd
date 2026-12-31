extends SceneTree
## Open Mat's four kits as the standard uniform (CafStandardUniform), the brands that
## sponsor the rivals (RivalSponsors), the help Open Mat gives to whoever starts
## (CareerSponsorship.welcome) and the call for a title bout (TitlePoster), 30/12/2026.

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_uniforms()
	_test_store()
	_test_top_ten()
	_test_reviews()
	_test_catalog_changes()
	_test_rookies()
	_test_rival_never_matches()
	_test_starter_deal()
	_test_starter_gives_way()
	_test_old_save()
	_test_poster_facts()
	await _test_poster_modal()
	print("Godot sponsor and kit tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, what: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: %s" % what)


func _session(lbs: float = 168.0) -> CareerSession:
	var fighter: CafProfile = CafProfile.new()
	fighter.first_name = "Rafael"
	fighter.last_name = "Teste"
	fighter.weight_lbs = lbs
	var session: CareerSession = CareerSession.start_new(fighter)
	session.save_path = "user://sponsor_tests/career.json"
	session.profile_path = "user://sponsor_tests/fighter.json"
	return session


func _test_uniforms() -> void:
	_expect(CafStandardUniform.STYLES.size() == 4 and CafStandardUniform.NAMES.size() == 4, "four uniforms, each with a name")
	for index: int in range(4):
		var id: String = CafStandardUniform.STYLES[index]
		_expect(CafRashKits.exists(id) and CafTrunksKits.exists(id) and CafRashKits.short_sleeves(id), "%s is a short-sleeve kit with its shorts" % id)
		var worn: Dictionary = CafStandardUniform.appearance({}, index)
		_expect(HumanClothes.rash_guard(worn).albedo_texture == CafRashKits.texture(id) and HumanClothes.shorts(worn).albedo_texture == CafTrunksKits.texture(id), "whoever has no kit wears %s, each garment with its own print" % id)
	for gym: String in ["atos", "checkmat", "alliance", "unity"]:
		for blue: int in range(4):
			_expect(CafStandardUniform.red_style(blue, gym) != blue, "%s never wears the player's uniform" % gym)


func _test_store() -> void:
	var session: CareerSession = _session()
	var sold: Array[Dictionary] = CareerStore.filtered("open_mat", "")
	_expect(sold.size() == 8, "the STORE sells the four rash guards and the four shorts: %d" % sold.size())
	var raglan: Dictionary = CareerStore.item("rashguard/open_mat_raglan")
	var camo: Dictionary = CareerStore.item("rashguard/open_mat_camo")
	_expect(CareerStore.owns(session.state, raglan) and CareerStore.owns(session.state, CareerStore.item("trunks/open_mat_raglan")) and CareerStore.worn(session.profile, raglan), "the one he comes with is his and is on")
	_expect(not CareerStore.owns(session.state, camo) and CareerStore.price(session.state, camo) == roundi(int(camo["price"]) * 0.75), "the others are for sale, 25% off with the deal")
	_expect(CareerStore.buy(session.state, camo), "and he can pay for one from the start")
	CareerStore.wear(session.profile, camo)
	_expect(CareerStore.worn(session.profile, camo) and not CareerStore.worn(session.profile, raglan) and CafStandardUniform.worn_style(session.profile) == 2, "he chooses which one to wear")
	CareerStore.wear(session.profile, camo, false)
	_expect(CareerStore.worn(session.profile, raglan), "and goes back to the first")


func _top(state: CareerState, division: String) -> Array[Dictionary]:
	var rows: Array[Dictionary] = CareerRoster.in_division(division, state)
	rows.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return FloRanking.rival_points(state, a) > FloRanking.rival_points(state, b))
	return rows


func _test_top_ten() -> void:
	var state: CareerState = CareerState.new_career()
	var brands: PackedStringArray = RivalSponsors.brands()
	_expect(brands.size() == 7 and not "open_mat" in brands and not "hayabusa" in brands, "seven brands, neither the house's nor the UFC BJJ's: %s" % brands)
	for division: String in CareerRoster.divisions():
		var count: Dictionary = {}
		var outfits: Dictionary = {}
		var rows: Array[Dictionary] = _top(state, division)
		for index: int in range(rows.size()):
			var id: String = str(rows[index]["id"])
			var brand: String = RivalSponsors.brand_of(state, id)
			if index >= RivalSponsors.PLACES:
				_expect(not brand in brands, "%s is out of the ten of %s and has no brand" % [id, division])
				continue
			var kits: Dictionary = RivalSponsors.kits_of(state, id)
			count[brand] = int(count.get(brand, 0)) + 1
			outfits[kits["rashguard_kit"]] = true
			_expect(brand in brands and CafRashKits.catalog.value(kits["rashguard_kit"], "brand") == brand and CafTrunksKits.catalog.value(kits["trunks_kit"], "brand") == brand, "%s wears his sponsor's shirt and shorts" % id)
		_expect(count.values().max() <= 2, "no brand has more than two of the ten of %s: %s" % [division, str(count)])
		_expect(outfits.size() == mini(rows.size(), RivalSponsors.PLACES), "nobody repeats a rash guard among the ten of %s" % division)
	var chess: int = Array(CafRashKits.kits().filter(func(kit: Dictionary) -> bool: return kit["brand"] == "braus").map(func(kit: Dictionary) -> String: return kit["id"])).find("braus_chess")
	_expect(RivalSponsors._set_of("braus", chess) == {"rashguard_kit": "braus_chess", "trunks_kit": "braus_chess"}, "the shorts are the ones drawn for the shirt")


func _test_catalog_changes() -> void:
	var state: CareerState = CareerState.new_career()
	var shirt: String = "kingz_mik_onca"
	var index: int = RivalSponsors._saved_index("kingz", shirt)
	_expect(index >= 0, "sponsor can find the shirt by id")
	state.rival_sponsors = {"test": {"brand": "kingz", "kit": index}}
	var original: Dictionary = RivalSponsors.kits_of(state, "test")
	_expect(original == {"rashguard_kit": shirt, "trunks_kit": "kingz_mik_roots"}, "legacy index and explicit shorts")
	state.rival_sponsors.test.kit = shirt
	var shirts: Array = CafRashKits.kits()
	shirts.reverse()
	var reordered: Dictionary = RivalSponsors.kits_of(state, "test")
	shirts.reverse()
	_expect(reordered == original, "reordering kits preserves the saved outfit")
	state.rival_sponsors.test.kit = "removed"
	_expect(not RivalSponsors.kits_of(state, "test").is_empty(), "retired shirt falls back within brand")


func _test_reviews() -> void:
	var state: CareerState = CareerState.new_career()
	RivalSponsors.review(state)
	var rows: Array[Dictionary] = _top(state, "MIDDLE")
	var first: String = str(rows[0]["id"])
	var last: String = str(rows[-1]["id"])
	var before: Dictionary = state.rival_sponsors.duplicate(true)
	RivalSponsors.review(state)
	_expect(state.rival_sponsors == before, "a review with the same ranking changes nobody")
	state.roster_log[last] = {"w": 0, "l": 0, "flo": 90000, "ibjjf": []}
	RivalSponsors.review(state)
	_expect(RivalSponsors.brand_of(state, last) in RivalSponsors.brands(), "who climbs into the ten gets a brand")
	_expect(RivalSponsors.brand_of(state, str(rows[9]["id"])).is_empty(), "who drops out loses his")
	_expect(state.rival_sponsors[first] == before[first], "who stays keeps his")
	var saved: CareerState = CareerState.from_dict(JSON.parse_string(JSON.stringify(state.to_dict())))
	_expect(RivalSponsors.kits_of(saved, first) == RivalSponsors.kits_of(state, first), "and a save keeps the deals")
	state.rival_sponsors = {}
	state.week = CareerWeek.WEEKS_PER_MONTH
	CareerWeek.advance_week(state, null)
	_expect(not state.rival_sponsors.is_empty(), "the month's close reviews them")


func _test_rookies() -> void:
	var state: CareerState = CareerState.new_career()
	_expect(RivalSponsors.arrived("middle_01_r2027") == 2027 and RivalSponsors.arrived("rooster_12") == 0, "a rookie's id says when he arrived")
	var helped: int = 0
	for rookie: Dictionary in state.circuit["rookies"]:
		var brand: String = RivalSponsors.brand_of(state, str(rookie["id"]))
		_expect(not brand.is_empty(), "%s arrives with a sponsor" % rookie["id"])
		helped += int(brand == "open_mat")
	_expect(helped > 0, "Open Mat backs those out of the ten: %d" % helped)
	state.year += RivalSponsors.STARTER_SEASONS
	RivalSponsors.review(state)
	_expect(not "open_mat" in state.rival_sponsors.values().map(func(deal: Dictionary) -> String: return deal["brand"]), "for their first seasons only")


func _test_rival_never_matches() -> void:
	for brand: String in RivalSponsors.brands() + PackedStringArray(["open_mat"]):
		var kits: Dictionary = RivalSponsors._set_of(brand, 0)
		var other: Dictionary = RivalSponsors.another(kits)
		_expect(other["rashguard_kit"] != kits["rashguard_kit"] and CafRashKits.catalog.value(other["rashguard_kit"], "brand") == brand, "%s has a second kit for when the player wears the first" % brand)


func _test_starter_deal() -> void:
	var state: CareerState = _session().state
	var entry: Dictionary = CareerCatalog.sponsor("open_mat")
	_expect(state.sponsors.has("open_mat") and CareerSponsorship.signed_in(state, "FIGHTWEAR") == "open_mat", "a new career starts backed by Open Mat")
	var lowest: int = 1 << 30
	for other: Dictionary in CareerCatalog.SPONSORS:
		if other["id"] != "open_mat":
			lowest = mini(lowest, int(other["monthly"]))
	_expect(int(entry["monthly"]) * 2 < lowest, "it pays far below the others: %d against %d" % [int(entry["monthly"]), lowest])
	_expect(state.feed.any(func(post: Dictionary) -> bool: return str(post["outlet"]) == "open_mat"), "and writes to him")
	var cash: int = 0
	for event: int in range(2):
		var lost: CareerResults.Summary = CareerResults.Summary.new()
		CareerSponsorship.record_bout(state, lost)
		lost.event_over = true
		CareerSponsorship.record_bout(state, lost)
		cash += int(lost.earnings.get("OPEN MAT QUEST", 0))
	_expect(cash == int(entry["monthly"]), "two events fought pay the help, won or lost: %d" % cash)
	_expect(CareerSponsorMerit.tier(CareerState.new_career()) == 1 and CareerSponsorMerit.asks(state, entry).size() == 1, "it asks for no record, and he is still a prospect")


func _test_starter_gives_way() -> void:
	var state: CareerState = _session().state
	var braus: Dictionary = CareerCatalog.sponsor("braus")
	_expect(CareerSponsorship.can_offer(state, braus) and CareerSponsorship.locked_by(state, braus).is_empty(), "Open Mat's deal closes no door")
	state.followers = 5000
	for index: int in range(15):
		state.bout_results.append({"won": true, "placement": 1 if index < 3 else 0, "org": "IBJJF"})
		state.fought_events.append("e%d" % index)
	_expect(CareerSponsorship.can_sign(state, braus) and CareerSponsorship.choose(state, "braus"), "a brand he earned signs over it")
	_expect(state.sponsors.has("braus") and not state.sponsors.has("open_mat"), "and takes its place")
	_expect(not CareerSponsorship.can_sign(state, CareerCatalog.sponsor("open_mat")), "the help does not come back while a brand pays")
	_expect(CareerSponsorship.locked_by(state, CareerCatalog.sponsor("streetx")) == PackedStringArray(["braus"]), "between real brands a running deal still locks")


func _test_old_save() -> void:
	## Saves from before 30/12/2026: no deals for the rivals, no uniform in the wardrobe.
	var session: CareerSession = _session()
	session.state.rival_sponsors = {}
	session.state.gear_owned = PackedStringArray()
	session.state.sponsors = {}
	session.save()
	var back: CareerSession = CareerSession.continue_saved(session.save_path, session.profile_path)
	_expect(back != null and back.state.rival_sponsors.is_empty() and not RivalSponsors.brand_of(back.state, "middle_21").is_empty(), "the rivals get their sponsors when first asked")
	_expect("rashguard/open_mat_raglan" in back.state.gear_owned and back.state.sponsors.is_empty(), "the uniform is his; the deal waits in ENDORSEMENTS")
	_expect(CareerSponsorship.choose(back.state, "open_mat"), "where he can sign it")


func _fight_night(session: CareerSession) -> CareerCalendar.CareerEvent:
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(session.state.year, month):
			if event.invite_only:
				return event
	return null


func _test_poster_facts() -> void:
	var session: CareerSession = _session()
	var division: String = CareerUfcBjj.division_for(session.profile.weight_lbs * CafProfile.LBS_TO_KG)
	var event: CareerCalendar.CareerEvent = CareerCalendar.CareerEvent.new()
	event.name = "UFC BJJ 14"
	event.city = "Las Vegas"
	event.month = 10
	event.week = 4
	var said: Dictionary = TitlePoster.facts(session, event)
	_expect(bool(said["challenger"]["own"]) and not bool(said["champion"]["own"]) and not str(said["champion"]["name"]).is_empty(), "he challenges the champion: %s" % str(said))
	_expect(str(said["number"]) == "14" and str(said["division"]) == division, "with the card's number and the division")
	session.state.ufc_belts[division] = CareerUfcBjj.PLAYER
	said = TitlePoster.facts(session, event)
	_expect(bool(said["champion"]["own"]) and not bool(said["challenger"]["own"]), "with the belt, he is the champion on it")
	_expect(TitlePoster.surname("Andrew Tackett") == "TACKETT", "the poster prints surnames: %s" % TitlePoster.surname("Andrew Tackett"))
	var kept: String = TranslationServer.get_locale()
	TranslationServer.set_locale("en")
	var english: String = TitlePoster.date_line(event)
	TranslationServer.set_locale("pt_BR")
	var portuguese: String = TitlePoster.date_line(event)
	TranslationServer.set_locale(kept)
	_expect(english.begins_with("OCT ") and " OUT " in portuguese, "the date in each language's order: %s / %s" % [english, portuguese])


func _test_poster_modal() -> void:
	var session: CareerSession = _session()
	var event: CareerCalendar.CareerEvent = _fight_night(session)
	_expect(not CareerTitleBoutModal.calls(session, event), "a common fight night has no poster")
	session.state.ufc_run = CareerUfcBjj.RUN_FOR_TITLE
	_expect(CareerTitleBoutModal.calls(session, event), "the run for the title calls it")
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	var modal: CareerTitleBoutModal = CareerTitleBoutModal.create(hub, event)
	hub.open_modal(modal)
	await process_frame
	await process_frame
	_expect(modal.poster != null and modal.poster.rigs.size() == 2, "both fighters stand on the poster")
	_expect(root.gui_get_focus_owner() == modal.confirm_button, "the pad starts on the button that takes the bout")
	hub.queue_free()
	await process_frame
