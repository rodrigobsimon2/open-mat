extends SceneTree
## Brackets of the career day: seeded by ranking, any field size, byes for the best
## seeds (operator 13/12/2026), and what weight does in a bout (WeightEdge).

## Athletes seen with the face of a photo (_expect_look).
var _photos: int = 0
var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_tops_come_to_the_slams()
	_test_seed_positions()
	_test_field_sizes_vary()
	_test_byes_go_to_the_best_seeds()
	_test_player_walks_through_a_bye()
	_test_every_field_reaches_a_champion()
	_test_absolute_weights()
	_test_weight_edge()
	_test_weight_changes_a_simulated_bout()
	_test_absolute_rules()
	_test_worlds_invite()
	_test_mat_of_each_round()
	_test_roster_in_the_bracket()
	_test_rival_look()
	print("Godot bracket tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _event(field: int, absolute: bool = false) -> CareerCalendar.CareerEvent:
	var event: CareerCalendar.CareerEvent = CareerCalendar.CareerEvent.new()
	event.id = "test_bracket_%d" % field
	event.bracket_size = field
	event.absolute = absolute
	return event


func _cup(field: int, points: int = -1, absolute: bool = false) -> CareerTournament:
	return CareerTournament.create(_event(field, absolute), 64, "Test Gym", "Alex", 80.0, points)


func _test_rival_look() -> void:
	var original := RivalBody.of("Test", 82.0)
	var look: Dictionary = JSON.parse_string('{"face":3,"beard":0,"skin_shade":1,"hair_color":2,"shape":{"jaw":2,"muscle":1,"neck_width":1,"bad":5}}')
	var body := RivalBody.of("Test", 82.0, look)
	_expect(body.character == "face_03" and body.beard == 0 and body.face == {"jaw": 1.0}, "only face sliders over the preset")
	_expect(body.skin_tint == CafProfile.SKIN_SHADES[1] and body.hair == CafProfile.HAIR_COLORS[2], "CAF colour indices")
	_expect(not body.has("eyes") and RivalBody.of("Test", 82.0, {"eyes": "green"}).eyes == "green", "eye colour only when the look names one")
	_expect(not RivalBody.of("Test", 82.0, {"eyes": "purple", "face": 3}).has("eyes"), "unknown eye colour keeps the face's own")
	_expect(not body.has("beard_color") and RivalBody.of("Test", 82.0, {"beard_color": 1}).beard_color == CafProfile.HAIR_COLORS[1], "a beard of its own colour only when the look names one")
	var bleached: HumanAppearance = HumanLooks.for_character("face_00", {"hair": CafProfile.HAIR_COLORS[4], "beard": 3, "beard_color": CafProfile.HAIR_COLORS[1]})
	_expect(bleached.strand_color("beard_goatee") == CafProfile.HAIR_COLORS[1] and bleached.strand_color("hair_buzz") == CafProfile.HAIR_COLORS[4], "bleached hair keeps a dark beard")
	_expect(HumanLooks.for_character("face_00", {"beard": 3}).strand_color("beard_goatee") == HumanLooks.for_character("face_00").hair_color, "without one the beard takes the hair colour")
	for key: String in ["build", "height_cm", "hair_style"]:
		_expect(body[key] == original[key], "partial look preserves " + key)
	_expect(RivalBody.of("Test", 82.0, {"face": 99, "hair_style": -1, "beard": "bad", "shape": {"jaw": []}}) == original, "invalid look preserves the draw")
	# An old save only has results by ID. Names and faces are read from the current roster.
	var row: Dictionary = CareerRoster.all()[0]
	var old := CareerState.from_dict({"roster_log": {row.id: {"w": 3, "l": 1, "flo": 0, "ibjjf": []}}})
	var active: Dictionary = CareerRoster.all(old)[0]
	_expect(active.name == row.name and old.roster_log[active.id].w == 3, "old results stay attached to the current name")
	for athlete: Dictionary in CareerRoster.all():
		if athlete.has("look"):
			_expect_look(athlete)
	_expect(not RivalBody.of("Test", 82.0, {"residual": "../x"}).has("residual") and not RivalBody.of("Test", 82.0, {"residual": "nobody"}).has("residual"), "a shape file only when it exists in the roster folder")
	_expect(_photos == 151, "151 athletes wear the face of their photo (%d)" % _photos)
	var chen := CareerRoster.look_for("heavy_07")
	_expect(RivalBody.of("Jozef Chen", 93.0, chen).hair_style == Haircuts.number_of("long03"), "a look may name the long hair no rival draws")
	_expect(CareerRoster.look_for("").is_empty() and CareerRoster.look_for("rookie_1").is_empty(), "generated rivals keep the draw")


func _expect_look(athlete: Dictionary) -> void:
	## A face from a photo brings its own brows, beard, eyes and skin; the others are drawn.
	var saved := CareerRoster.look_for(athlete.id)
	var applied := RivalBody.of(athlete.name, athlete.weight_kg, saved)
	if saved.has("residual") and FileAccess.file_exists(RosterFace.PHOTO_SKIN % saved.residual):
		_photos += 1
		var scan: Dictionary = applied.get("scan", {})
		_expect(scan.get("residual", "") == RosterFace.SHAPES % saved.residual and FileAccess.file_exists(scan.get("eye", "")), "the photo's head, skin and eyes of " + athlete.id)
		_expect(applied.hair_style == saved.hair_style and applied.beard == 0 and not Array(RosterFace.DRAWN).any(func(key: String) -> bool: return key in applied), "and nothing drawn over them: " + athlete.id)
		return
	_expect(applied.character == "face_%02d" % int(saved.face) and applied.hair_style == saved.hair_style and applied.beard == saved.beard and applied.get("face", {}) == saved.get("shape", {}), "valid CAF settings for " + athlete.id)
	_expect(not saved.has("residual") or applied.get("residual", "") == RosterFace.SHAPES % saved.residual, "the head shape file of " + athlete.id)


## Operator 26/12/2026: "deixe só ele [João Gabriel]", and João Pedro with his own photo.
func _test_two_joaos(roster: Array[Dictionary]) -> void:
	var by_id: Dictionary = {}
	for athlete: Dictionary in roster:
		by_id[athlete["id"]] = athlete
	var gabriel: Dictionary = by_id.get("superheavy_03", {})
	var pedro: Dictionary = by_id.get("superheavy_20", {})
	_expect(gabriel.get("name") == "João Rocha" and gabriel.get("gym") == "Soul Fighters" and int(gabriel.get("born", 0)) == 1991, "João Gabriel Rocha keeps his entry with his own data")
	_expect(pedro.get("name") == "João Nicolite" and int(pedro.get("born", 0)) == 2002, "João Pedro Nicolite Rocha has an entry of his own")
	_expect(CareerRoster.look_for("superheavy_03").get("residual") == "superheavy_03" and CareerRoster.look_for("superheavy_20").get("residual") == "superheavy_20", "each João wears the head built from his own photo")


func _test_roster_in_the_bracket() -> void:
	## Operator 19/12/2026: a roster of 15 per division, with rating, record and a life.
	var roster: Array[Dictionary] = CareerRoster.all()
	## Operator 25/12/2026: seven athletes he named come on top of the ranked fifteen, and
	## João Pedro on 26/12/2026, once the ranked João Rocha turned out to be João Gabriel. On
	## 30/12/2026 he sent photos of eight more, and of Diogo and Mica, who came back.
	## Ids 20 to 29 are theirs; from 30 on are who took the ranked place of an athlete without
	## a photo (31/12/2026, tools/roster_scrape/src/given.rs).
	var number: Callable = func(row: Dictionary) -> int: return int(str(row["id"]).get_slice("_", 1))
	var asked: Array[Dictionary] = roster.filter(func(row: Dictionary) -> bool: return number.call(row) >= 20 and number.call(row) < 30)
	_expect(roster.size() - asked.size() == 15 * CareerRoster.divisions().size() and asked.size() == 16, "15 ranked athletes in each of the 9 divisions and the 16 asked for: %d" % roster.size())
	_expect(roster.filter(func(row: Dictionary) -> bool: return number.call(row) >= 30).size() == 20, "20 places went to athletes with a photo")
	_test_two_joaos(roster)
	var names: Dictionary = {}
	for athlete: Dictionary in roster:
		names[athlete["name"]] = true
		_expect(str(athlete["division"]) == CareerRoster.division_for(float(athlete["weight_kg"])) and not CafArchetype.named(str(athlete["archetype"])).display_name().is_empty(), "%s weighs what his division allows and has a style of the game" % athlete["name"])
	_expect(names.size() == roster.size(), "no two athletes share a name")
	_expect(CareerRoster.division_for(80.0) == "MIDDLE" and CareerRoster.gym_id("CheckMat Mafra") == "checkmat" and CareerRoster.gym_id("Somewhere Else") == "somewhere else", "the division of a weight and the uniform of a known academy")
	var slam: CareerCalendar.CareerEvent = _event(16)
	slam.id = "test_roster_slam"
	slam.stars = 7
	slam.org = "IBJJF"
	var cup: CareerTournament = CareerTournament.create(slam, 70, "Test Gym", "Alex", 80.0)
	var ids: Dictionary = {}
	for index: int in range(1, cup.entrants.size()):
		var rival: CareerTournament.Entrant = cup.entrants[index]
		if rival.roster_id.is_empty():
			continue
		ids[rival.roster_id] = true
		_expect(rival.roster_id.begins_with("middle_") and rival.weight_kg <= 82.3, "%s comes from the player's division" % rival.name)
	_expect(ids.size() >= 6, "a big event is mostly roster athletes, each one once: %d" % ids.size())
	while not cup.finished():
		cup.record_player(true, "points")
	var tally: Dictionary = cup.bout_tally()
	var won: int = 0
	var lost: int = 0
	for entrant: int in tally:
		won += tally[entrant].x
		lost += tally[entrant].y
	_expect(won == 15 and lost == 15 and tally[0] == Vector2i(4, 0), "a bracket of 16 is 15 bouts, four of them the champion's")
	var state: CareerState = CareerState.new_career()
	CareerRoster.record_cup(state, slam, cup)
	var silver: CareerTournament.Entrant = cup.entrants[int(cup.podium_entrants()[2][0])]
	if not silver.roster_id.is_empty():
		var log: Dictionary = state.roster_log[silver.roster_id]
		_expect(int(log["w"]) == 3 and int(log["l"]) == 1 and int(log["flo"]) > 0 and log["ibjjf"] == [{"season": state.year, "placement": 2, "stars": 7, "absolute": false}], "the finalist's day is in his record and in both rankings: %s" % str(log))
	var open_event: CareerCalendar.CareerEvent = _event(8)
	open_event.id = "test_roster_open"
	var small: CareerTournament = CareerTournament.create(open_event, 60, "Test Gym", "Alex", 80.0)
	for index: int in range(1, small.entrants.size()):
		_expect(small.entrants[index].roster_id.is_empty() or small.entrants[index].overall <= 62 + CareerTournament.ROSTER_REACH + 6, "an Open does not bring the best of the world: %d" % small.entrants[index].overall)


func _test_seed_positions() -> void:
	_expect(CareerTournament.seed_positions(4) == PackedInt32Array([1, 4, 2, 3]), "4 slots: 1v4 and 2v3")
	var eight: PackedInt32Array = CareerTournament.seed_positions(8)
	_expect(eight == PackedInt32Array([1, 8, 4, 5, 2, 7, 3, 6]), "8 slots: the top two meet only in the final")


func _test_field_sizes_vary() -> void:
	var sizes: Dictionary = {}
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month):
			if event.variable_field:
				sizes[CareerTournament.field_size(event)] = true
	_expect(sizes.size() >= 5, "the open events draw many field sizes (%d different)" % sizes.size())
	var smallest: int = 99
	var biggest: int = 0
	for size: int in sizes:
		smallest = mini(smallest, size)
		biggest = maxi(biggest, size)
	_expect(smallest < 8 and biggest > 8, "some fields are smaller and some bigger than a quarterfinal (%d to %d)" % [smallest, biggest])
	var event: CareerCalendar.CareerEvent = CareerCalendar.events_in(2026, 1)[0]
	_expect(CareerTournament.field_size(event) == CareerTournament.field_size(event), "a reloaded save draws the same field")
	var fixed: CareerCalendar.CareerEvent = _event(8)
	_expect(CareerTournament.field_size(fixed) == 8, "a fixed bracket keeps its size")


func _test_byes_go_to_the_best_seeds() -> void:
	var cup: CareerTournament = _cup(11)
	var slots: PackedInt32Array = cup.rounds[0]
	var byes: Array[int] = []
	for slot: int in range(slots.size()):
		if slots[slot] < 0:
			byes.append(slot)
	_expect(slots.size() == 16 and byes.size() == 5, "11 athletes sit in 16 slots with 5 byes (%d slots, %d byes)" % [slots.size(), byes.size()])
	var seeded: bool = true
	for slot: int in byes:
		var partner: int = slots[slot ^ 1]
		seeded = seeded and partner >= 0 and cup.seed_of(partner) <= 5
	_expect(seeded, "only the five best seeds meet a bye")


func _test_player_walks_through_a_bye() -> void:
	var cup: CareerTournament = _cup(11, 100000)  # the top of the ranking
	_expect(cup.seed_of(0) == 1 and cup.has_bye() and cup.bouts_played == 0, "the best-ranked player skips the first round")
	_expect(cup.rounds.size() == 2 and cup.round_title() == "QUARTERFINAL", "and his first bout is the quarterfinal of 16 slots")
	var last: CareerTournament = _cup(11, 0)
	_expect(last.seed_of(0) == 11 and not last.has_bye() and last.round_title() == "ROUND OF 16", "the lowest seed fights from the round of 16")
	var small: CareerTournament = _cup(3, 100000)
	_expect(not small.has_bye() and small.round_title() == "FIRST BOUT" and not small.is_final(), "first bout starts the three-athlete bracket")
	var first: CareerTournament.Entrant = small.next_opponent()
	small.record_player(false, "points")
	_expect(not small.finished() and small.next_opponent() != first, "one loss still leaves a second match")
	small.record_player(false, "submission")
	_expect(small.finished() and small.placement() == 3 and small.bouts_played == 2, "0-2 finishes third")
	_expect(small.podium_entrants()[3] == [0] and small.bout_tally()[0] == Vector2i(0, 2), "bronze after losing the second bout")
	var top: CareerTournament = _cup(3, 0)
	top.record_player(true, "points")
	_expect(top.is_final() and top.bouts_played == 1 and top.placement() == 0, "A goes straight to the final")
	top.record_player(false, "points")
	_expect(top.placement() == 2 and top.bout_tally()[0] == Vector2i(1, 1), "the final decides gold")
	for beats_c: bool in [false, true]:
		var b := _cup(3, 0)
		var a: int = b.rounds[0][0]
		var c: int = b.waiting
		b.record_player(false, "points")
		_expect(b.rounds[1] == PackedInt32Array([0, c]) and not b.is_final(), "B fights C after losing to A")
		b.record_player(beats_c, "points")
		_expect(b.rounds[2] == PackedInt32Array([a, 0 if beats_c else c]), "the second winner faces A")
		if beats_c:
			_expect(b.next_opponent() == b.entrants[a], "B rematches A")
			b.record_player(true, "submission")
		_expect(b.finished() and b.placement() == (1 if beats_c else 3), "the second loser gets bronze")
		_expect(b.rounds.size() == 4 and b.bout_tally()[0] == Vector2i(2 if beats_c else 0, 1 if beats_c else 2), "exactly three bouts")
	var played: CareerTournament = _cup(11, 100000)
	var second_seed: int = maxi(small.entrants[1].points, small.entrants[2].points) - 1
	var waiting := _cup(3, second_seed)
	_expect(waiting.waiting == 0 and waiting.round_title() == "SECOND BOUT" and waiting.bouts_played == 0, "C starts against the first loser")
	var finalist: int = waiting.winner_of(0, 0)
	_expect(waiting.next_opponent() != waiting.entrants[finalist], "C cannot fight A before the final")
	waiting.record_player(true, "points")
	_expect(waiting.is_final() and waiting.next_opponent() == waiting.entrants[finalist], "C wins and faces A")
	waiting.record_player(true, "submission")
	_expect(waiting.placement() == 1 and waiting.bout_tally()[0] == Vector2i(2, 0), "C takes gold with two fights")
	played.record_player(true, "points")
	_expect(played.bouts_played == 1 and played.round_title() == "SEMIFINAL", "winning moves on and counts one bout")


func _test_every_field_reaches_a_champion() -> void:
	var broken: PackedStringArray = []
	for field: int in range(2, 17):
		for points: int in [0, 100000]:
			var cup: CareerTournament = _cup(field, points)
			var guard: int = 0
			while not cup.finished() and guard < 8:
				cup.record_player(true, "points")
				guard += 1
			if not (cup.finished() and cup.placement() == 1 and cup.current_round().size() == 1):
				broken.append("%d/%d" % [field, points])
	_expect(broken.is_empty(), "winning every bout wins the gold in every field size (%s)" % ",".join(broken))
	var loser: CareerTournament = _cup(13, 0)
	loser.record_player(false, "points")
	_expect(loser.finished() and loser.placement() == 0, "a first-round loss places nobody")


func _test_absolute_weights() -> void:
	var division: CareerTournament = _cup(16)
	var open: CareerTournament = _cup(16, -1, true)
	var spread_division: float = _weight_spread(division)
	var spread_open: float = _weight_spread(open)
	_expect(spread_division < 12.0, "a division's rivals weigh about the same (spread %.1f kg)" % spread_division)
	_expect(spread_open > 30.0, "the absolute brings every weight together (spread %.1f kg)" % spread_open)
	_expect(CareerTournament.rival_kg(0.0, true, RandomNumberGenerator.new()) == 0.0, "unknown player weight: no weights, no edge")
	# Operator 13/12/2026: "todos os meus adversários parecem ser iguais em tamanho e peso".
	var faces: Dictionary = {}
	var heights: Dictionary = {}
	var muscle: Vector2 = Vector2(INF, -INF)
	for index: int in range(40):
		var body: Dictionary = RivalBody.of("Rival %d" % index, 82.0)
		faces[body["character"]] = true
		heights[body["height_cm"]] = true
		muscle = Vector2(minf(muscle.x, (body["build"] as Vector2).x), maxf(muscle.y, (body["build"] as Vector2).x))
	_expect(faces.size() >= 8 and heights.size() >= 10 and muscle.y - muscle.x > 0.2, "rivals of one weight differ in face, height and build (%d, %d, %.2f)" % [faces.size(), heights.size(), muscle.y - muscle.x])
	_expect(RivalBody.of("Rival 3", 82.0) == RivalBody.of("Rival 3", 82.0), "the same rival keeps his body")
	_expect(int(RivalBody.of("Rival 3", 120.0)["height_cm"]) > int(RivalBody.of("Rival 3", 62.0)["height_cm"]), "a heavier rival is taller")
	# Operator 13/12/2026: a small Absolute, without the light divisions.
	var draw: RandomNumberGenerator = RandomNumberGenerator.new()
	draw.seed = 7
	var lightest: float = INF
	for rival: int in range(200):
		lightest = minf(lightest, CareerTournament.rival_kg(70.0, true, draw))
	_expect(lightest >= CareerTournament.ABSOLUTE_MIN_KG, "nobody under %d kg enters the Absolute (%.1f)" % [CareerTournament.ABSOLUTE_MIN_KG, lightest])
	var largest: int = 0
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month):
			if event.absolute_kind() != "" and not event.grand_slam_or_adcc():  # the big ones: _test_tops_come_to_the_slams
				largest = maxi(largest, CareerTournament.field_size(CareerCalendar.absolute_of(event)))
	_expect(largest <= CareerTournament.ABSOLUTE_FIELD_MAX and largest >= 3, "the Absolute draws 3 to %d athletes (%d)" % [CareerTournament.ABSOLUTE_FIELD_MAX, largest])


func _weight_spread(cup: CareerTournament) -> float:
	var low: float = 999.0
	var high: float = 0.0
	for entrant: CareerTournament.Entrant in cup.entrants:
		low = minf(low, entrant.weight_kg)
		high = maxf(high, entrant.weight_kg)
	return high - low


func _test_weight_edge() -> void:
	_expect(is_zero_approx(WeightEdge.edge(80.0, 80.0)) and is_zero_approx(WeightEdge.edge(0.0, 80.0)), "equal or unknown weights give no edge")
	_expect(WeightEdge.edge(100.0, 70.0) > 0.9 and WeightEdge.edge(70.0, 100.0) < -0.9, "30 kg decides a lot, for the heavier")
	_expect(WeightEdge.edge(75.0, 70.0) < 0.3, "5 kg barely counts")
	_expect(WeightEdge.edge(70.0, 60.0) > WeightEdge.edge(110.0, 100.0), "10 kg weighs more on the lighter pair (the ratio counts)")
	var heavy: GrapplingAttributes = CafArchetype.attributes_from(CafArchetype.named("wrestler").base_ratings(50.0))
	var light: GrapplingAttributes = CafArchetype.attributes_from(CafArchetype.named("wrestler").base_ratings(50.0))
	var base_strength: float = heavy.strength
	var base_cardio: float = heavy.cardio
	WeightEdge.apply(heavy, 105.0, 65.0)
	WeightEdge.apply(light, 65.0, 105.0)
	_expect(heavy.strength > base_strength and light.strength < base_strength, "the heavier is stronger")
	_expect(heavy.cardio < base_cardio and light.cardio > base_cardio, "the lighter keeps his wind")
	_expect(heavy.rating("top_offense") > light.rating("top_offense") and heavy.rating("bottom_offense") < light.rating("bottom_offense"), "the heavier passes, the lighter works from the bottom")
	_expect(WeightEdge.stamina_scale(105.0, 65.0) > 1.0 and WeightEdge.stamina_scale(65.0, 105.0) < 1.0, "the heavier spends more stamina")
	var pool: StaminaPool = StaminaPool.new(100.0)
	pool.drain_scale = 1.5
	var before: float = pool.current
	pool.apply_drain(10.0)
	_expect(is_equal_approx(before - pool.current, 15.0), "the pool pays the scaled cost")


func _test_weight_changes_a_simulated_bout() -> void:
	var heavy_wins: int = 0
	var rounds: int = 60
	for seed_value: int in range(rounds):
		var heavy: GrapplingAttributes = CafArchetype.attributes_from(CafArchetype.named("wrestler").base_ratings(50.0))
		var light: GrapplingAttributes = CafArchetype.attributes_from(CafArchetype.named("wrestler").base_ratings(50.0))
		var sim: BoutSim = BoutSim.run(heavy, "wrestler", light, "wrestler", seed_value, "ibjjf_open", 3, PackedFloat32Array(), PackedFloat32Array([110.0, 65.0]))
		heavy_wins += 1 if sim.winner == 0 else 0
	var even_wins: int = 0
	for seed_value: int in range(rounds):
		var first: GrapplingAttributes = CafArchetype.attributes_from(CafArchetype.named("wrestler").base_ratings(50.0))
		var second: GrapplingAttributes = CafArchetype.attributes_from(CafArchetype.named("wrestler").base_ratings(50.0))
		even_wins += 1 if BoutSim.run(first, "wrestler", second, "wrestler", seed_value).winner == 0 else 0
	_expect(heavy_wins > even_wins + 6, "a fighter 45 kg heavier wins clearly more often (%d vs %d of %d)" % [heavy_wins, even_wins, rounds])


func _session() -> CareerSession:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = "user://test_bracket_career.json"
	session.profile_path = "user://test_bracket_fighter.json"
	return session


func _test_absolute_rules() -> void:
	## Operator 13/12/2026: IBJJF = podium only and free (staff at the warm-up); ADCC Open
	## and Worlds = with the registration; Trials and UFC BJJ have none.
	var kinds: Dictionary = {}
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 8):
		kinds[event.ruleset] = event.absolute_kind()
	_expect(kinds.get(BoutRules.ADCC_WORLDS, "") == "signup", "the Worlds enter the Absolute at registration")
	_expect(kinds.get(BoutRules.ADCC_OPEN, "") == "signup", "the ADCC Open too")
	_expect(kinds.get(BoutRules.ADCC_TRIALS, "none") in ["", "none"], "the Trials have no Absolute")
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 3):
		_expect(event.absolute_kind() != "arena" or event.org == "IBJJF", "only the IBJJF uses the arena sign-up")
		_expect(event.org != "UFC BJJ" or event.absolute_kind() == "", "UFC BJJ has no Absolute")
	var slam: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ibjjfslam_2026_2")
	var absolute: CareerCalendar.CareerEvent = CareerCalendar.absolute_of(slam)
	_expect(absolute.absolute and absolute.fee == 0 and absolute.absolute_kind() == "" and CareerCalendar.event_by_id(absolute.id) != null, "the Absolute is a free bracket the event id resolves")
	_expect(absolute.division(CafProfile.new()) == "ABSOLUTE", "its division is ABSOLUTE")
	var adcc: CareerCalendar.CareerEvent = null
	for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, 1):
		if event.ruleset == BoutRules.ADCC_OPEN:
			adcc = event
	var session: CareerSession = _session()
	session.state.cash = 5000
	var before: int = session.state.cash
	_expect(adcc != null and not session.register(slam, true), "the IBJJF cannot add the Absolute at registration")
	_expect(session.register(adcc, true) and session.state.absolute_entries.has(adcc.id), "an ADCC Open registration can include the Absolute")
	_expect(before == session.state.cash and CareerSession.paid_fee(session.state, adcc) == 0, "free division and Absolute")
	_expect(session.unregister(adcc) and session.state.cash == before and session.state.absolute_entries.is_empty(), "unregistering refunds it")
	session.state.registrations[adcc.id] = 96
	session.state.absolute_entries.append(adcc.id)
	_expect(session.unregister(adcc) and session.state.cash == before + 96 + 80, "old ADCC entries retain both refunds")
	# IBJJF: a podium enters at the warm-up area, free.
	var open: CareerCalendar.CareerEvent = CareerCalendar.events_in(2026, 1)[0]
	session.event_id = open.id
	session.cup = CareerTournament.create(open, 64, "Gym", "Alex", 80.0, 100000)
	_expect(not session.absolute_signup_open(), "no sign-up while the division is on")
	var guard: int = 0
	while not session.cup.finished() and guard < 8:
		session.cup.record_player(true, "points")
		guard += 1
	var cash: int = session.state.cash
	_expect(session.absolute_signup_open() and session.sign_absolute_at_arena() and session.state.cash == cash, "a gold at the IBJJF signs up for free")
	_expect(session.absolute_pending() and not session.absolute_signup_open(), "and then the Absolute waits")
	var carried: float = session.cup.stamina_ceiling
	_expect(session.begin_absolute() != null and session.in_absolute() and session.cup.stamina_ceiling == carried, "the Absolute begins with the day's wear")
	var spread: float = 0.0
	for entrant: CareerTournament.Entrant in session.cup.entrants:
		spread = maxf(spread, absf(entrant.weight_kg - 80.0))
	_expect(spread > 8.0, "its rivals come from every weight")
	session.record_bout(false, "points", 0)
	_expect(session.state.absolute_entries.is_empty(), "a fought Absolute leaves the save")
	var loser: CareerSession = _session()
	loser.event_id = open.id
	loser.cup = CareerTournament.create(open, 64, "Gym", "Alex", 80.0, 0)
	loser.cup.record_player(false, "points")
	_expect(loser.absolute_signup_open() and loser.sign_absolute_at_arena() and not loser.sign_absolute_at_arena(), "one IBJJF entry without a medal")


func _test_worlds_invite() -> void:
	## Operator 13/12/2026: the Worlds are entered by the Trials or by invitation (a gold or
	## silver at an ADCC event with enough followers).
	var state: CareerState = CareerState.new()
	var events: Array[CareerCalendar.CareerEvent] = []
	for year: int in [2026, 2027]:  # Trials fall in odd years, the Worlds in even ones
		for month: int in range(1, 13):
			events.append_array(CareerCalendar.events_in(year, month))
	var open: CareerCalendar.CareerEvent = null
	var trials: CareerCalendar.CareerEvent = null
	for event: CareerCalendar.CareerEvent in events:
		if event.ruleset == BoutRules.ADCC_OPEN:
			open = event
		elif event.ruleset == BoutRules.ADCC_TRIALS:
			trials = event
	state.followers = 0
	_expect(open != null and trials != null, "the year has an ADCC Open and a Trials")
	_expect(CareerResults.worlds_invite(state, trials, 1), "a Trials gold qualifies at any followers")
	_expect(not CareerResults.worlds_invite(state, open, 1) and not CareerResults.worlds_invite(state, trials, 2), "a gold at the Open or a Trials silver needs followers")
	state.followers = CareerResults.WORLDS_INVITE_FOLLOWERS
	_expect(CareerResults.worlds_invite(state, open, 1) and CareerResults.worlds_invite(state, open, 2) and CareerResults.worlds_invite(state, trials, 2), "with the followers, first or second place is invited")
	_expect(not CareerResults.worlds_invite(state, open, 3) and not CareerResults.worlds_invite(state, CareerCalendar.absolute_of(open), 1), "a bronze or the Absolute does not invite")


func _test_mat_of_each_round() -> void:
	## Operator 18/12/2026: "às vezes eu não sei nem em qual mat lutar isso tem que ficar na
	## bracket, mude os mats que eu tenho que lutar também, tá sempre no mesmo".
	var first_mats: Dictionary[String, bool] = {}
	for field: int in [4, 8, 16]:
		var cup: CareerTournament = _cup(field)
		var mats: PackedStringArray = []
		for round_index: int in range(4):
			mats.append(cup.mat_label(round_index))
			_expect(mats[round_index] in BoutRules.mat_labels(BoutRules.VENUE_IBJJF_MAT), "round %d is called to a mat of the hall: %s" % [round_index, mats[round_index]])
			_expect(mats[round_index] == mats[0], "same mat through the final (%s)" % mats)
		_expect(cup.mat_label() == mats[cup.rounds.size() - 1] and cup.mat_label() == _cup(field).mat_label(), "the same event calls the same mats (%s)" % cup.mat_label())
		first_mats[mats[0]] = true
	_expect(first_mats.size() > 1, "events do not all start on the same mat (%s)" % [first_mats.keys()])
	var opens: CareerTournament = _cup(8)
	opens.ruleset = BoutRules.UFC_OPENS
	_expect(opens.mat_label().begins_with("OCTAGON "), "the UFC BJJ Opens call an octagon: %s" % opens.mat_label())
	opens.ruleset = BoutRules.ADCC_WORLDS
	_expect(opens.mat_label() in BoutRules.mat_labels(BoutRules.VENUE_ADCC_WORLDS), "Worlds bracket draws a stadium mat")
	_expect(BoutRules.mat_labels(BoutRules.VENUE_ADCC_MAT).size() == 12 and BoutRules.mat_labels(BoutRules.VENUE_BOWL).is_empty(), "twelve mats at the ADCC, one bowl")


func _test_tops_come_to_the_slams() -> void:
	## Operator 19/12/2026: the tops of the rankings were not at the Grand Slams, and few
	## entered their Absolute.
	var state: CareerState = CareerState.new_career()
	var kg: float = 75.0
	var best: Array[Dictionary] = CareerRoster.in_division(CareerRoster.division_for(kg), state)
	best.sort_custom(func(a: Dictionary, b: Dictionary) -> bool: return int(a["overall"]) > int(b["overall"]))
	var top5: Array = best.slice(0, 5).map(func(row: Dictionary) -> String: return str(row["id"]))
	var slams: Array[CareerCalendar.CareerEvent] = []
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(state.year, month):
			if event.org == "IBJJF" and event.stars >= 4 and not event.by_invitation:
				slams.append(event)
	_expect(slams.size() >= 3, "the calendar has Grand Slams (%d)" % slams.size())
	for event: CareerCalendar.CareerEvent in slams:
		var cup: CareerTournament = CareerTournament.create(event, 70, "Gym", "Me", kg, -1, state)
		var ids: Array = cup.entrants.map(func(entrant: CareerTournament.Entrant) -> String: return entrant.roster_id)
		var tops: int = top5.filter(func(id: String) -> bool: return id in ids).size()
		_expect(tops >= 3, "%s: the division's best are in the bracket (%d of the top 5, field of %d)" % [event.name, tops, cup.entrants.size()])
		var open_class: CareerCalendar.CareerEvent = CareerCalendar.absolute_of(event)
		var absolute: CareerTournament = CareerTournament.create(open_class, 70, "Gym", "Me", kg, -1, state)
		var named: int = absolute.entrants.filter(func(entrant: CareerTournament.Entrant) -> bool: return entrant.roster_id != "").size()
		_expect(absolute.entrants.size() >= CareerTournament.MAJOR_ABSOLUTE_FIELD.x and named >= absolute.entrants.size() - 2, "%s: a full bracket of roster athletes (%d, %d from the roster)" % [open_class.name, absolute.entrants.size(), named])
	var open_event: CareerCalendar.CareerEvent = CareerCalendar.event_by_id("ibjjfopen_%d_3" % state.year)
	_expect(CareerTournament.attending(open_event, kg, state).is_empty() and CareerTournament.field_size(CareerCalendar.absolute_of(open_event)) <= CareerTournament.ABSOLUTE_FIELD_MAX, "an Open keeps its small field")
