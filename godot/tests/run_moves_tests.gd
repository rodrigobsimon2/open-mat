extends SceneTree
## The slots of animations: what a new athlete has, what the STORE sells, what an old career keeps
## and what an event forbids whatever was bought.
## Run with: ./tools/godot_test run_moves_tests

const PROBE_SAVE: String = "user://moves_probe.cfg"
const SCISSORS: PackedStringArray = ["59000", "CE800", "CE810"]

var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	_test_new_athlete()
	_test_old_career()
	_test_purchase()
	_test_every_build_gets_there()
	_test_trade_of_holds()
	_test_forbidden_in_the_ibjjf()
	_test_player_choices()
	_test_shelf()
	_test_names_in_portuguese()
	_test_side_step()
	print("Godot moves tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: " + message)


func _ids(options: Array[MoveOption]) -> Array:
	return options.map(func(option: MoveOption) -> String: return option.id)


func _clips(entry: Dictionary) -> PackedStringArray:
	## Every clip a route may play.
	var clips: PackedStringArray = [str(entry.get("clip", ""))]
	for plays: Array in entry.get("variants", []):
		for play: Dictionary in plays:
			clips.append(str(play.get("clip", "")))
			clips.append(str(play.get("take", "")))
	return clips


func _plays(
	loadout: MoveLoadout,
	state: String,
	role: String,
	motions: PackedStringArray,
	event: String = ""
) -> bool:
	for entry: Dictionary in loadout.routes(state, role, event).values():
		for clip: String in _clips(entry):
			if clip.get_file().get_slice("_", 0) in motions:
				return true
	return false


func _test_new_athlete() -> void:
	var rookie: MoveLoadout = MoveLoadout.of_career([], {})
	var everything: MoveLoadout = MoveLoadout.new()
	for place: String in MoveTable.COMMANDS:
		var state: String = place.get_slice("|", 0)
		var role: String = place.get_slice("|", 1)
		for input: String in MoveCatalog.commands(state, role):
			if not input.begins_with("R1"):
				var his: Array[MoveOption] = rookie.options(state, role, input)
				var extra: Array = his.slice(1).map(
					func(move: MoveOption) -> String: return move.id
				)
				_expect(not his.is_empty(), "%s %s: a move from the first day" % [place, input])
				_expect(
					extra.all(func(id: String) -> bool: return id in MoveCatalog.FREE),
					"%s %s: and one only, but for the free ones" % [place, input]
				)
				_expect(
					not everything.options(state, role, input).is_empty(),
					"%s %s: out of the career too" % [place, input]
				)
			else:
				_expect(
					rookie.options(state, role, input).is_empty(),
					"%s %s: the special is not his yet" % [place, input]
				)
		for hold: MoveOption in MoveCatalog.holds(state, role):
			_expect(rookie.has(hold), "%s: every submission is basic (%s)" % [place, hold.title])
	_expect(not _plays(rookie, "NEUTRAL", "A", SCISSORS), "no kani basami without buying it")
	_expect(_plays(everything, "NEUTRAL", "A", SCISSORS), "and it is there out of the career")


func _test_old_career() -> void:
	var kept: Dictionary = CareerState.new().to_dict()
	kept.erase("moves_owned")
	kept.erase("moves_chosen")
	var old: CareerState = CareerState.from_dict(kept)
	for row: Dictionary in MoveCatalog.on_sale():
		var id: String = str(row["id"])
		var is_new: bool = (
			BejjMoves.is_own(id) or (row["special"] and id not in MoveCatalog.OLD_SPECIALS)
		)
		_expect(
			CareerMoves.owns(old, id) != is_new,
			"a career from before the STORE keeps what it had: %s" % id
		)
	_expect(
		_plays(CareerMoves.loadout(old), "NEUTRAL", "A", SCISSORS), "the kani basami among them"
	)
	_expect(
		CareerState.from_dict(CareerState.new().to_dict()).moves_owned.is_empty(),
		"a new career starts without them"
	)


func _rate(profile: CafProfile, rating: String, value: int) -> void:
	profile.catalog_athlete = true  # no ceiling of a build
	profile.upgrades[rating] = (
		int(profile.upgrades.get(rating, 0)) + value - int(profile.ratings()[rating])
	)


func _test_purchase() -> void:
	var state: CareerState = CareerState.new()
	var able: CafProfile = CafProfile.new()
	var row: Dictionary = MoveCatalog.item("kani_basami")
	state.cash = int(row["price"])
	for rating: String in row["needs"]:
		_rate(able, rating, int(row["needs"][rating]) - 1)
	_expect(
		(
			CareerMoves.missing(able, row).size() == row["needs"].size()
			and not CareerMoves.buy(state, able, "kani_basami")
		),
		"one point short of the ratings: no sale"
	)
	for rating: String in row["needs"]:
		_rate(able, rating, int(row["needs"][rating]))
	state.cash -= 1
	_expect(not CareerMoves.buy(state, able, "kani_basami"), "one coin short: no sale")
	state.cash += 1
	_expect(
		CareerMoves.buy(state, able, "kani_basami") and state.cash == 0,
		"with both it is his, for its price"
	)
	_expect(
		(
			_plays(CareerMoves.loadout(state), "NEUTRAL", "A", SCISSORS)
			and CareerMoves.in_use(state, row)
		),
		"and it is on its command"
	)
	state.cash = 99999
	_expect(not CareerMoves.buy(state, able, "kani_basami"), "nobody pays twice")
	var reloaded: CareerState = CareerState.from_dict(state.to_dict())
	_expect(
		CareerMoves.owns(reloaded, "kani_basami") and CareerMoves.in_use(reloaded, row),
		"the save keeps it"
	)


func _test_every_build_gets_there() -> void:
	## Operator 29/12/2026: "diminua os atributos para pegar as animações". No build begins with a
	## special, and all of them get to every move of the STORE within the caps they are made with.
	for build: String in CafBuild.ids():
		var caps: Dictionary = CafBuild.fitted(build)
		var start: Dictionary = CafBuild.start(caps)
		for row: Dictionary in MoveCatalog.on_sale():
			_expect(
				MoveCatalog.missing(row, caps).is_empty(),
				"%s gets to %s: %s" % [build, row["title"], row["needs"]]
			)
			if row["special"]:
				_expect(
					not MoveCatalog.missing(row, start).is_empty(),
					"%s does not begin with %s" % [build, row["title"]]
				)


func _test_trade_of_holds() -> void:
	var loadout: MoveLoadout = MoveLoadout.new()
	var holds: Array[MoveOption] = MoveCatalog.holds("GROUND_MOUNT", "A")
	_expect(holds.size() >= 2, "the mount has submissions to trade")
	var before: Array = _first_two(loadout)
	loadout.choose("GROUND_MOUNT", "A", MoveTable.HOLD_INPUTS[0], before[1])
	var after: Array = _first_two(loadout)
	_expect(
		after == [before[1], before[0]],
		"the one that was there takes the other's place: %s" % [after]
	)


func _first_two(loadout: MoveLoadout) -> Array:
	return [
		loadout.active("GROUND_MOUNT", "A", MoveTable.HOLD_INPUTS[0])[0].id,
		loadout.active("GROUND_MOUNT", "A", MoveTable.HOLD_INPUTS[1])[0].id
	]


func _positions() -> Array:
	var states: Array = GrapplingArena.STATE_TRANSITIONS.keys()
	for state: String in OriginalRoutes.data().get("states", {}):
		if state not in states:
			states.append(state)
	return states


func _test_forbidden_in_the_ibjjf() -> void:
	## Operator 29/12/2026: "meu amigo que está com um save avançado está conseguindo entrar em
	## kanibasami na ibjjf, sendo que bloqueamos essa rota". Whatever was bought, in any position.
	var all: PackedStringArray = []
	for row: Dictionary in MoveCatalog.on_sale():
		all.append(str(row["id"]))
	var states: Array = _positions()
	for event: String in BoutRules.IBJJF_RULESETS:
		for loadout: MoveLoadout in [
			MoveLoadout.new(),
			MoveLoadout.of_career(
				all,
				{
					"NEUTRAL|A|R1 + R3": "kani_basami",
					"CLINCH_OVERUNDER|A|R1 + R3": "flying_heel_hook"
				}
			)
		]:
			for state: String in states:
				for role: String in ["A", "B"]:
					_expect(
						_forbidden(loadout.routes(state, role, event), event).is_empty(),
						(
							"%s: %s %s offers no forbidden move: %s"
							% [
								event,
								state,
								role,
								_forbidden(loadout.routes(state, role, event), event)
							]
						)
					)
			_expect(
				loadout.active("NEUTRAL", "A", "R1 + R3", event).is_empty(),
				"%s: R1 + R3 does nothing on the feet" % event
			)
	_expect(
		_plays(MoveLoadout.new(), "NEUTRAL", "A", SCISSORS, BoutRules.ADCC_OPEN),
		"the ADCC allows it"
	)


func _forbidden(routes: Dictionary, event: String) -> PackedStringArray:
	var found: PackedStringArray = []
	for entry: Dictionary in routes.values():
		for clip: String in _clips(entry):
			if IbjjfScoring.prohibited(event, {"clip": clip, "label": entry.get("label", "")}):
				found.append(clip)
	return found


func _test_player_choices() -> void:
	DirAccess.remove_absolute(PROBE_SAVE)
	var loadout: MoveLoadout = MoveLoadout.of_player(PROBE_SAVE)
	var options: Array[MoveOption] = loadout.options("GROUND_HALFGUARD", "B", "L1 + RS ↓")
	_expect(options.size() > 1, "the half guard has versions to choose from: %s" % [_ids(options)])
	loadout.choose("GROUND_HALFGUARD", "B", "L1 + RS ↓", options[1].id)
	var next_time: MoveLoadout = MoveLoadout.of_player(PROBE_SAVE)
	_expect(
		_ids(next_time.active("GROUND_HALFGUARD", "B", "L1 + RS ↓")) == [options[1].id],
		"the choice made in the pause menu is there next time"
	)
	next_time.choose("GROUND_HALFGUARD", "B", "L1 + RS ↓", "")
	_expect(
		next_time.active("GROUND_HALFGUARD", "B", "L1 + RS ↓").size() == options.size(),
		"and can go back to any of them"
	)
	DirAccess.remove_absolute(PROBE_SAVE)


func _test_shelf() -> void:
	var shown: int = 0
	for category: String in CareerMovesShelf.CATEGORIES:
		shown += CareerMovesShelf.items(category).size()
	_expect(
		shown == MoveCatalog.on_sale().size(),
		"every move for sale is in one category (%d of %d)" % [shown, MoveCatalog.on_sale().size()]
	)
	for row: Dictionary in MoveCatalog.on_sale():
		_expect(CareerMovesShelf.still(row) != null, "%s has a picture" % row["id"])
		_expect(not MoveVideo.parts_for(row).is_empty(), "and a film")


func _test_side_step() -> void:
	_expect(
		is_equal_approx(GrapplingCamera.side_step(0.25, 4.0, 90.0, 2.0), 2.0),
		"the pair stands beside the card"
	)
	_expect(
		is_zero_approx(GrapplingCamera.side_step(0.0, 4.0, 90.0, 2.0)),
		"and in the middle without one"
	)


func _test_names_in_portuguese() -> void:
	## Every name of the STORE and of the slots; the judo throws keep theirs.
	var kept: PackedStringArray = [
		"Kani Basami",
		"Banana Split",
		"Uchi Mata",
		"Tai Otoshi",
		"O Goshi",
		"Ouchi Gari",
		"Kouchi Gari",
		"Berimbolo",
		"Single Leg"
	]
	var names: Array = (
		MoveCatalog.TITLES.values()
		+ MoveCatalog.SPECIALS.map(func(row: Dictionary) -> String: return row["title"])
	)
	names.append(OriginalRoutes.title(BejjMoves.DEEP_HALF))
	names.append(OriginalRoutes.title(BejjMoves.DE_LA_RIVA))
	var before: String = TranslationServer.get_locale()
	TranslationServer.set_locale("pt_BR")
	for name: String in names:
		_expect(
			name in kept or LocalText.message(name) != name, "%s has a name in Portuguese" % name
		)
	TranslationServer.set_locale(before)
