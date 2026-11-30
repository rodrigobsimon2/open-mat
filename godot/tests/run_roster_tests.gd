extends SceneTree
## Career roster (operator, 30/11/2026: 66 real No-Gi athletes in 7 Nogipedia
## divisions, structured so their 3D models are plug and play): data built by
## tools/build_roster.py, divisions and their weight mapping, the CafProfile
## each athlete fields, and the asset contract (assets/athletes/<id>/model.glb
## re-bound by CafCharacter, checked by AthleteAssets.validate_model).

const TEMPLATE: String = "res://assets/caf/characters/face_00"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_data()
	_test_divisions()
	_test_profiles()
	_test_assets()
	await _test_plug_and_play()
	await _test_arena_red_corner()
	print("Godot roster tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_data() -> void:
	_expect(AthleteRoster.load_roster(), "athletes.json loads")
	var athletes: Array[RosterAthlete] = AthleteRoster.all()
	_expect(athletes.size() == 66, "66 athletes (%d)" % athletes.size())
	var ids: Dictionary = {}
	var names: Dictionary = {}
	for athlete: RosterAthlete in athletes:
		ids[athlete.id] = true
		names[athlete.name] = true
	_expect(ids.size() == 66 and names.size() == 66, "no athlete twice (ids and names unique)")
	var bad: PackedStringArray = []
	for athlete: RosterAthlete in athletes:
		if not athlete.archetype in CafArchetype.ids():
			bad.append("%s archetype %s" % [athlete.id, athlete.archetype])
		if not athlete.gym_id.is_empty() and CareerCatalog.gym(athlete.gym_id).get("id", "") != athlete.gym_id:
			bad.append("%s gym %s" % [athlete.id, athlete.gym_id])
		if AthleteRoster.division(athlete.division).is_empty():
			bad.append("%s division %s" % [athlete.id, athlete.division])
		if athlete.country.is_empty() or athlete.team.is_empty() or athlete.styles.is_empty() or athlete.signature.is_empty() or athlete.background.is_empty():
			bad.append("%s missing facts" % athlete.id)
	_expect(bad.is_empty(), "every athlete has facts, a CAF archetype, a known gym and division: %s" % ", ".join(bad))
	var gordon: RosterAthlete = AthleteRoster.by_id("gordon_ryan")
	_expect(gordon != null and gordon.nickname == "The King" and gordon.gym_id == "new_wave" and gordon.division == "heavyweight", "Gordon Ryan: The King, New Wave, heavyweight")
	_expect(AthleteRoster.by_id("nobody") == null, "unknown id -> null")


func _test_divisions() -> void:
	var expected: Dictionary = {
		"bantamweight": 6, "featherweight": 10, "lightweight": 10, "welterweight": 10,
		"middleweight": 10, "light_heavyweight": 10, "heavyweight": 10,
	}
	_expect(Array(AthleteRoster.division_ids()) == expected.keys(), "7 Nogipedia divisions, lightest first")
	for division_id: String in expected:
		_expect(AthleteRoster.in_division(division_id).size() == int(expected[division_id]), "%s has %d athletes" % [division_id, expected[division_id]])
	var welter: Array[RosterAthlete] = AthleteRoster.in_division("welterweight")
	_expect(welter[0].name == "Mica Galvão" and welter[1].name == "Kade Ruotolo", "ranking order: Mica Galvão #1, Kade Ruotolo #2")
	var light: Array[RosterAthlete] = AthleteRoster.in_division("lightweight")
	_expect(light[0].id == "fabricio_andrey" and light[0].nogipedia_rank == 3 and light[9].nogipedia_rank == 12, "lightweight skips the two featherweights: Nogipedia #3..#12")
	var limits: Array = AthleteRoster.divisions().map(func(d: Dictionary) -> int: return int(d["limit_lbs"]))
	var increasing: bool = true
	for index: int in range(1, limits.size()):
		increasing = increasing and limits[index] > limits[index - 1]
	_expect(increasing, "division limits grow with weight")
	var covered: Dictionary = {}
	for entry: Dictionary in AthleteRoster.divisions():
		for class_index: Variant in entry["caf_classes"]:
			covered[int(class_index)] = true
		var named: bool = false
		for class_index: Variant in entry["caf_classes"]:
			named = named or str(CafProfile.WEIGHT_CLASSES[int(class_index)][1]).to_lower().begins_with(str(entry["name"]).to_lower())
		_expect(named, "%s matches a CAF class name" % entry["id"])
	_expect(covered.size() == CafProfile.WEIGHT_CLASSES.size(), "every CAF weight class has a roster division")
	_expect(AthleteRoster.division_for_class_index(3) == "welterweight", "170 lbs class -> welterweight")
	_expect(AthleteRoster.division_for_class_index(6) == "heavyweight" and AthleteRoster.division_for_class_index(8) == "heavyweight", "cruiser to super heavy -> heavyweight")
	_expect(AthleteRoster.division_for_weight(150) == "lightweight" and AthleteRoster.division_for_weight(400) == "heavyweight", "weight -> division")
	var profile: CafProfile = CafProfile.new()
	profile.weight_lbs = 185
	_expect(AthleteRoster.division_for_profile(profile) == "middleweight", "a 185 lbs created fighter meets the middleweights")
	_expect(AthleteRoster.of_gym("b_team").size() >= 5, "B-Team teammates (%d)" % AthleteRoster.of_gym("b_team").size())


func _test_profiles() -> void:
	var gordon: RosterAthlete = AthleteRoster.by_id("gordon_ryan")
	var profile: CafProfile = gordon.to_profile()
	var off: PackedStringArray = []
	for athlete: RosterAthlete in AthleteRoster.all():
		if athlete.to_profile().overall() != athlete.overall:
			off.append(athlete.id)
	_expect(off.is_empty(), "every profile overall lands on the roster overall (99 caps redistributed): %s" % ", ".join(off))
	_expect(profile.overall() == 93, "Gordon Ryan fields at 93")
	_expect(profile.first_name == "Gordon" and profile.last_name == "Ryan" and profile.nickname == "The King", "names carried")
	_expect(profile.weight_lbs == 265 and profile.height_cm == 189 and profile.country == "us", "division weight, default height, flag")
	_expect(profile.weight_class_index() >= 6, "heavyweight weighs in a heavy CAF class")
	var levi: RosterAthlete = AthleteRoster.by_id("levi_jones_leary")
	_expect(levi.last_name() == "Jones-Leary" and levi.flag_code() == "au", "compound surname, flag")
	_expect(AthleteRoster.by_id("owen_jones").flag_code() == "gb-eng" and AthleteRoster.by_id("shay_montague").flag_code() == "gb-sct", "England and Scotland fly their own flags")
	var flagless: PackedStringArray = []
	for athlete: RosterAthlete in AthleteRoster.all():
		for code: String in athlete.nationalities:
			if BroadcastStyle.flag(code) == null:
				flagless.append("%s:%s" % [athlete.id, code])
	_expect(flagless.is_empty(), "every nationality has a flag: %s" % ", ".join(flagless))
	_expect(RosterAthlete.from_dict({"id": "x", "name": "X", "country": "gb-zzz"}).flag_code() == "gb", "an unknown subdivision falls back to its country")
	var tuned: RosterAthlete = RosterAthlete.from_dict({"id": "t", "name": "Test Athlete", "division": "welterweight", "overall": 80, "archetype": "leg_locker", "ratings": {"submission_offense": 97}, "weight_lbs": 168, "height_cm": 181, "appearance": {"face": 3}})
	var tuned_profile: CafProfile = tuned.to_profile()
	_expect(int(tuned_profile.ratings()["submission_offense"]) == 97, "a rating override wins over the shift")
	_expect(tuned_profile.weight_lbs == 168 and tuned_profile.height_cm == 181 and tuned_profile.face == 3, "design overrides: weight, height, face")
	_expect(tuned.generic_look() == RosterAthlete.from_dict({"id": "t", "name": "Test Athlete", "appearance": {"face": 3}}).generic_look(), "generic look is stable for an id")
	var strong: GrapplingAttributes = gordon.attributes()
	var weak: GrapplingAttributes = AthleteRoster.in_division("bantamweight")[5].attributes()
	_expect(strong.grappling_offense > weak.grappling_offense, "the #1 heavyweight out-rates the bantam #6")


func _test_assets() -> void:
	var gordon: RosterAthlete = AthleteRoster.by_id("gordon_ryan")
	_expect(AthleteAssets.folder("gordon_ryan") == "res://assets/athletes/gordon_ryan/", "one folder per athlete id")
	_expect(not AthleteAssets.has_model("gordon_ryan") and AthleteAssets.status("gordon_ryan") == {"model": false, "card": false}, "no files yet")
	var character: String = AthleteAssets.character(gordon)
	_expect(character.begins_with("face_") and CafCharacter.exists(character), "without a model: a generic CAF face (%s)" % character)
	_expect(AthleteAssets.appearance(gordon).has("skin_tint"), "generic body takes the CAF colours")
	_expect(AthleteAssets.card("gordon_ryan") == null, "missing card -> null")
	_expect(CafCharacter.base_path("face_00") == CafCharacter.ROOT + "face_00" and CafCharacter.base_path(TEMPLATE) == TEMPLATE, "CafCharacter takes a record or a full path")
	var template: Dictionary = AthleteAssets.validate_model(TEMPLATE + ".glb")
	_expect(bool(template["ok"]) and int(template["meshes"]) > 0 and (template["missing_core"] as PackedStringArray).is_empty(), "the CAF template passes the model check")
	_expect(not bool(AthleteAssets.validate_model("res://assets/athletes/nobody/model.glb")["ok"]), "a missing model fails the check")
	_expect(AthleteAssets.rig_bones().size() > 100 and "Bip Pelvis" in AthleteAssets.rig_bones(), "reference skeleton read from the fighter rig")


func _test_plug_and_play() -> void:
	## A model given as a full path is dressed like a CAF fighter; keep_materials
	## leaves its own materials (what a dropped-in athlete model gets).
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.RED, TEMPLATE, {"keep_materials": true})
	await process_frame
	var skinned: int = 0
	var overridden: int = 0
	for node: Node in rig.find_children("*", "MeshInstance3D", true, false):
		var mesh: MeshInstance3D = node as MeshInstance3D
		if mesh.skin != null and mesh.get_parent() == rig.skeleton:
			skinned += 1
			if mesh.material_override != null:
				overridden += 1
	_expect(skinned > 0, "a full-path model is re-bound to the animated skeleton (%d meshes)" % skinned)
	_expect(overridden == 0, "keep_materials keeps the model's own materials")
	rig.queue_free()
	await process_frame


func _test_arena_red_corner() -> void:
	var scene: GrapplingArena = load("res://arena/grappling_arena.tscn").instantiate() as GrapplingArena
	scene.red_athlete_id = "kade_ruotolo"
	root.add_child(scene)
	scene.set_physics_process(false)
	await process_frame
	var kade: RosterAthlete = AthleteRoster.by_id("kade_ruotolo")
	_expect(scene.red_name == "Kade Ruotolo" and scene.red_country == "us", "red corner named from the roster")
	_expect(is_equal_approx(scene.attributes_b.grappling_offense, kade.attributes().grappling_offense), "red ratings from the roster athlete")
	var dressed: int = 0
	for node: Node in scene.fighter_b.find_children("*", "MeshInstance3D", true, false):
		if (node as MeshInstance3D).mesh.resource_name.begins_with(AthleteAssets.character(kade)):
			dressed += 1
	_expect(dressed > 0, "red corner wears the athlete's generic CAF body until his model exists")
	scene.queue_free()
	await process_frame
