extends SceneTree
## Bouts in the gi (operator 27/12/2026: "meia temporada de kimono e meia temporada sem kimono"):
## who wears which gi, what the rules take out, the banners and texts of the event, the entry's
## choice of colour and the two season prizes of the IBJJF. The techniques: run_gi_ground_tests.gd.

## [clip, second]: trunks bent forward, where 13 to 19 points of the chest came through the gi.
const BENT: Array[Array] = [["GI_65_B", 1.0], ["GI_65_B", 2.3], ["GI_61_A", 0.8], ["GI_4_B", 1.4]]

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_colours()
	_test_bout_looks()
	await _test_worn()
	_test_skin_stays_under()
	_test_the_hall()
	_test_medals()
	_test_rules()
	_test_texts()
	_test_banners()
	_test_prizes()
	print("Godot gi tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_colours() -> void:
	_expect(Array(GiWear.COLOURS) == ["black", "blue", "white"], "the three gis asked for")
	_expect(GiWear.valid("pink") == "black" and GiWear.valid("white") == "white", "any other colour is the black one")
	var seen: PackedStringArray = []
	var colour: String = "white"
	for _press: int in 3:
		colour = GiWear.next_colour(colour)
		seen.append(colour)
	_expect(Array(seen) == ["black", "blue", "white"], "✕ goes through the three and comes back: %s" % seen)
	var drawn: Dictionary = {}
	for number: int in 60:
		for mine: String in GiWear.COLOURS:
			var rival: String = GiWear.rival_colour("Rival %d" % number, mine)
			drawn[rival] = true
			_expect(rival != mine and rival in GiWear.COLOURS, "Rival %d never wears the player's %s" % [number, mine])
	_expect(drawn.size() == 3, "rivals wear all three")


## Over the looks of a bout, the gi goes on both and nothing of the no-gi clothes shows.
func _test_bout_looks() -> void:
	var arena: GrapplingArena = GrapplingArena.new()
	arena.blue_gi = "blue"
	arena.blue_leggings = "white"
	arena.ruleset = BoutRules.IBJJF_GI_OPEN
	var mine: Dictionary = ArenaSetup.bout_appearance(arena, {}, false, "")
	var his: Dictionary = ArenaSetup.bout_appearance(arena, {"name": "Caio Duarte"}, true, "")
	_expect(mine.get(HumanClothes.GI, "") == "blue" and his.get(HumanClothes.GI, "") == GiWear.rival_colour("Caio Duarte", "blue"), "each has his gi: %s and %s" % [mine.get("gi"), his.get("gi")])
	_expect(not mine.has(HumanClothes.LEGGINGS), "and no leggings")
	arena.ruleset = "ibjjf_open"
	_expect(not ArenaSetup.bout_appearance(arena, {}, false, "").has(HumanClothes.GI), "no gi in a no-gi event")
	arena.free()


func _test_worn() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	await process_frame
	for colour: String in GiWear.COLOURS:
		var look: HumanAppearance = HumanLooks.for_character("face_00", {HumanClothes.GI: colour})
		HumanAssembler.dress(rig, look)
		var gi: MeshInstance3D = rig.skeleton.get_node_or_null("HumanGi") as MeshInstance3D
		_expect(gi != null and rig.skeleton.get_node_or_null("HumanRashGuard") == null and rig.skeleton.get_node_or_null("HumanShorts") == null, colour + " gi in place of the rash guard and the shorts")
		if gi == null:
			continue
		var cloth: StandardMaterial3D = gi.material_override as StandardMaterial3D
		_expect(cloth != null and cloth.albedo_texture != null and cloth.albedo_texture.resource_path.ends_with("gi_%s.png" % colour), colour + " has its own cloth")
		var body: ArrayMesh = (rig.skeleton.get_node(HumanAssembler.BODY_NODE) as MeshInstance3D).mesh as ArrayMesh
		_expect(["torso", "legs", "shorts", "upper"].all(func(slot: String) -> bool: return body.surface_find_by_name(slot) < 0), "the skin under the gi is not drawn")
		_expect(["head", "hands", "feet"].all(func(slot: String) -> bool: return body.surface_find_by_name(slot) >= 0), "head, hands and feet are")
	_expect(HumanClothes.gi_colour({"gi": "pink"}) == "" and HumanClothes.gi_colour({}) == "", "no other colour is a gi")
	rig.free()


## The chest came through the lapels when the trunk bends (operator 27/12/2026: "O kimono ainda fica
## mostrando a pele embaixo em algumas posições"), until the covered skin sank (tools/build_under_gi.gd).
func _test_skin_stays_under() -> void:
	var bare: HumanAppearance = HumanLooks.for_character("face_00", {})
	_expect(not bare.morph_weights().has(HumanAssembler.UNDER_GI), "without a gi no skin sinks")
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE, "face_00", {HumanClothes.GI: "white"})
	ExtraMotion.install(rig, ExtraMotion.GI_GROUND_PATH)
	for moment: Array in BENT:
		rig.pose_clip_at(moment[0], false, moment[1])
		var through: int = _points_through(rig)
		_expect(through <= 3, "%s at %.1f s: %d points of the chest in front of the gi" % [moment[0], moment[1], through])
	rig.free()


## Points of the chest with their own cloth right behind them and none in front, in centimetres
## (Godot's segment test drops smaller triangles).
static func _points_through(rig: FighterRig) -> int:
	var cloth: Array[PackedVector3Array] = _posed(rig, "HumanGi")
	var corners: PackedVector3Array = []
	for index: int in (rig.skeleton.get_node("HumanGi") as MeshInstance3D).mesh.surface_get_arrays(0)[Mesh.ARRAY_INDEX] as PackedInt32Array:
		corners.append(cloth[0][index])
	var solid: TriangleMesh = TriangleMesh.new()
	solid.create_from_faces(corners)
	var chest: Array[PackedVector3Array] = _posed(rig, "HumanGiChest")
	var through: int = 0
	for at: int in chest[0].size():
		var point: Vector3 = chest[0][at]
		var out: Vector3 = chest[1][at]
		var behind: Dictionary = solid.intersect_segment(point, point - out * 4.5)
		var outside: bool = not behind.is_empty() and (behind["normal"] as Vector3).dot(out) > 0.0
		through += int(outside and solid.intersect_segment(point, point + out * 6.0).is_empty())
	return through


## The places, in centimetres, and the normals of a worn mesh as the skeleton stands.
static func _posed(rig: FighterRig, part: String) -> Array[PackedVector3Array]:
	var worn: MeshInstance3D = rig.skeleton.get_node(part)
	var arrays: Array = worn.mesh.surface_get_arrays(0)
	var turns: Array[Transform3D] = []
	for bind: int in worn.skin.get_bind_count():
		turns.append(rig.skeleton.get_bone_global_pose(worn.skin.get_bind_bone(bind)) * worn.skin.get_bind_pose(bind))
	var points: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var normals: PackedVector3Array = arrays[Mesh.ARRAY_NORMAL]
	var each: int = (arrays[Mesh.ARRAY_WEIGHTS] as PackedFloat32Array).size() / points.size()
	for at: int in points.size():
		var place: Vector3 = Vector3.ZERO
		var out: Vector3 = Vector3.ZERO
		for row: int in range(at * each, (at + 1) * each):
			var weight: float = arrays[Mesh.ARRAY_WEIGHTS][row]
			if weight > 0.0:
				var turn: Transform3D = turns[arrays[Mesh.ARRAY_BONES][row]]
				place += turn * points[at] * weight
				out += turn.basis * normals[at] * weight
		points[at] = place * 100.0
		normals[at] = out.normalized()
	return [points, normals]


func _test_the_hall() -> void:
	## Everybody who competes there is in the gi, not only the two of the bout.
	for id: String in HumanStaff.WARMUP_ATHLETES + HumanStaff.FLOOR_ATHLETES:
		_expect(HumanClothes.gi_colour(HumanStaff.named(id, true).clothes) in GiWear.COLOURS, "%s waits in the gi" % id)
		_expect(HumanClothes.gi_colour(HumanStaff.named(id).clothes) == "", "%s without it at a no-gi event" % id)
	_expect(HumanClothes.gi_colour(HumanStaff.named("coach_1", true).clothes) == "", "the coaches keep their clothes")
	var others: IbjjfBackgroundBouts = IbjjfBackgroundBouts.new()
	_expect(others.clothes_of(0, 0).is_empty(), "the other mats without it")
	others.in_gi = true
	for index: int in 4:
		var pair: Array = [0, 1].map(func(side: int) -> String: return HumanClothes.gi_colour(others.clothes_of(index, side)))
		_expect(pair[0] in GiWear.COLOURS and pair[1] in GiWear.COLOURS and pair[0] != pair[1], "mat %d: two gis of different colours %s" % [index, pair])
	others.free()


func _test_medals() -> void:
	## The ribbon lies on the jacket, whose lapels stand off the skin, on every build.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.WHITE)
	for build: Vector2 in [Vector2(0.45, 0.1), Vector2(0.7, 0.5), Vector2(1.0, 0.95)]:
		var look: HumanAppearance = HumanLooks.for_character("face_00", {"build": build, HumanClothes.GI: "white"})
		HumanAssembler.dress(rig, look)
		for nth: int in 2:
			var medal: PodiumMedal = PodiumMedal.hang(rig, 1, nth)
			var sunk: float = _sunk_share(medal.mesh.surface_get_arrays(0)[Mesh.ARRAY_VERTEX], look)
			_expect(sunk < 0.05, "build %s: %.0f%% of ribbon %d inside the jacket" % [build, sunk * 100.0, nth])
			medal.free()
	_expect(PodiumMedal.lace_path(HumanLooks.for_character("face_00", {}), 0) == PodiumMedal.LACE % 0, "the rash guard keeps its own ribbon")
	rig.free()


func _sunk_share(ribbon: PackedVector3Array, look: HumanAppearance) -> float:
	## Share of the ribbon's front half with cloth of the jacket in front of it.
	var arrays: Array = HumanAssembler.part("gi").mixed_arrays(0, look.morph_weights())
	var cloth: PackedVector3Array = arrays[Mesh.ARRAY_VERTEX]
	var corners: PackedInt32Array = arrays[Mesh.ARRAY_INDEX]
	var chest: Array[PackedVector3Array] = []
	for first: int in range(0, corners.size(), 3):
		var a: Vector3 = cloth[corners[first]]
		if a.y > 1.1 and a.z > 0.03 and absf(a.x) < 0.16:
			chest.append(PackedVector3Array([a, cloth[corners[first + 1]], cloth[corners[first + 2]]]))
	var front: Array = Array(ribbon).filter(func(point: Vector3) -> bool: return point.z > 0.08)
	var covered: Array = front.filter(func(point: Vector3) -> bool: return chest.any(_covers.bind(point)))
	return float(covered.size()) / front.size() if front.size() >= 60 and chest.size() >= 200 else 1.0


func _covers(face: PackedVector3Array, point: Vector3) -> bool:
	return Geometry3D.segment_intersects_triangle(point + Vector3(0, 0, 0.0005), point + Vector3(0, 0, 0.05), face[0], face[1], face[2]) != null


func _test_rules() -> void:
	for gi: String in [BoutRules.IBJJF_GI_OPEN, BoutRules.IBJJF_GI_GRAND_SLAM]:
		var no_gi: String = gi.replace("_gi", "")
		_expect(BoutRules.is_gi(gi) and not BoutRules.is_gi(no_gi), "%s is in the gi and %s is not" % [gi, no_gi])
		var rules: BoutRules = BoutRules.named(gi)
		var twin: BoutRules = BoutRules.named(no_gi)
		_expect(rules.round_seconds == twin.round_seconds and rules.rounds == twin.rounds and rules.venue == twin.venue, gi + " runs like " + no_gi)
		for hold: String in IbjjfScoring.HEEL_HOOKS:
			_expect(IbjjfScoring.prohibited(gi, {"next": hold}) and not IbjjfScoring.prohibited(no_gi, {"next": hold}), "%s only without the gi" % hold)
		for foul: String in ["59000_00", "KG031_00", "KF031_00"]:
			_expect(IbjjfScoring.prohibited(gi, {"clip": foul}) and IbjjfScoring.prohibited(no_gi, {"clip": foul}), foul + " is a foul in both")
		_expect(not _reaches_a_heel_hook(gi) and _reaches_a_heel_hook(no_gi), gi + " has no way into a heel hook")


func _reaches_a_heel_hook(ruleset: String) -> bool:
	for state: String in OriginalRoutes.TITLES:
		for role: String in ["A", "B"]:
			for entry: Dictionary in GrapplingArena._routes_for_track(state, role, ruleset).values():
				if str(entry.get("next", "")) in IbjjfScoring.HEEL_HOOKS:
					return true
	return false


func _test_texts() -> void:
	_expect(IbjjfHallSignage.sport_of("IBJJF PAN GI") == "GI" and IbjjfHallSignage.sport_of("IBJJF RIO GI OPEN") == "GI", "the hall's screen says GI at a gi event")
	_expect(IbjjfHallSignage.sport_of("IBJJF PAN NO-GI") == "NO-GI" and IbjjfHallSignage.sport_of("") == "NO-GI", "and NO-GI at the others")
	var portuguese: Translation = load("res://assets/localization/pt_BR.po") as Translation
	for text: String in ["GI: %s", "IBJJF GI", "Collar Choke", "Bow and Arrow Choke", "Ezekiel Choke", "Wrist Lock", "GI · 10:00 · OPEN SCORING · NO HEEL HOOKS"]:
		_expect(not str(portuguese.get_message(text)).is_empty(), text + " is translated")


## Each gi event has a banner without the plate that says NO.
func _test_banners() -> void:
	for month: int in range(1, 13):
		for event: CareerCalendar.CareerEvent in CareerCalendar.events_in(2026, month):
			if event.is_gi():
				var art: String = CareerCalendar.art_path(event)
				_expect(art.ends_with("_gi.png") and ResourceLoader.exists(art), "%s has its banner (%s)" % [event.name, art])


## Ten golds in the gi win its prize alone; the no-gi ranking pays its own.
func _test_prizes() -> void:
	for gi: bool in [true, false]:
		var state: CareerState = CareerState.new()
		for _gold: int in 10:
			state.ibjjf_results.append({"season": state.year, "placement": 1, "stars": 7, "absolute": false, "gi": gi})
		var report: CareerWeek.MonthReport = CareerWeek.MonthReport.new()
		CareerWeek._pay_ranking(state, "Open Mat", IbjjfRanking.DEFAULT_DIVISION, gi, report)
		var mine: String = "IBJJF GI RANKING #1 PRIZE" if gi else "IBJJF NO-GI RANKING #1 PRIZE"
		_expect(report.income.has(mine) and report.season_prize == IbjjfRanking.season_prize(1), "%s: %s" % [mine, report.income])
		CareerWeek._pay_ranking(state, "Open Mat", IbjjfRanking.DEFAULT_DIVISION, not gi, report)
		_expect(report.income.size() == 1 and report.season_prize == IbjjfRanking.season_prize(1), "nothing from the other ranking: %s" % report.income)
