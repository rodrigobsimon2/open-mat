extends SceneTree
## The original's scenes that close a bout: which ones, what they carry and the referee's hand on the
## winner's wrist (WristGrip). See godot/arena/AGENTS.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const FINGERTIPS: PackedStringArray = ["Finger12", "Finger22", "Finger32", "Finger42", "Finger02"]
## The original's cage stood 4.6 m from the middle, and whoever leans on it has his hips this far.
const AT_THE_CAGE_M: float = 4.3
const ON_THE_CAGE: PackedInt32Array = [
	300600,
	300601,
	300700,
	300701,
	301000,
	302000,
	302001,
	304500,
	305200,
	305900,
	306000,
	306300,
	306700,
	307700,
	307800,
	308000,
	310600,
	311200,
	311800,
	316800,
	316900,
	317100,
	317200,
	317300,
	317500,
]
const STEP: float = 2.0 / CutsceneShot.FPS

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_playlists()
	_test_scene_files()
	_test_nobody_uses_the_cage()
	_test_the_winner_goes_about_the_mat()
	_test_shot_camera()
	_test_firmness()
	_test_finger_on_skin()
	await _test_wrist_is_held()
	await _test_a_walk_stays_in_sight()
	await _test_a_disqualification_is_not_celebrated()
	_test_plain_events()
	Engine.time_scale = 1.0
	print("Godot cutscene tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_playlists() -> void:
	## Operator 29/12/2026: "não mostre a camera focando em quem perdeu" and "aproveitar todo tatame/espaço".
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 4
	var last: int = 0
	var repeated: bool = false
	for _bout: int in 60:
		var shots: Array[Dictionary] = PostBoutScenes.playlist("submission", false, false, rng)
		repeated = repeated or shots[0]["scene"] == last
		last = shots[0]["scene"]
	_expect(not repeated, "two bouts in a row never have the same celebration")
	var finish: Array = PostBoutScenes.playlist("submission", false, false, rng).map(_kind_of)
	_expect(
		finish == ["stays", "roams", "line", "arm", "roams"],
		"a finish: the joy, the mat, the line, the arm, the mat (%s)" % [finish]
	)
	var points: Array = PostBoutScenes.playlist("decision", false, false, rng).map(_kind_of)
	_expect(
		points == ["horn", "line", "arm", "roams"],
		"the distance: the horn, the line, the arm, the mat (%s)" % [points]
	)
	var judged: Array[Dictionary] = PostBoutScenes.playlist("decision", true, false, rng)
	_expect(
		judged[1]["scene"] in PostBoutScenes.JUDGED_LINES, "with judges nobody knows the result yet"
	)
	var dq: Array = PostBoutScenes.playlist("dq", false, false, rng).map(_kind_of)
	_expect(dq == ["line", "arm"], "a disqualification has nothing to celebrate (%s)" % [dq])
	var title: Array = PostBoutScenes.playlist("submission", false, true, rng).map(_kind_of)
	_expect(
		title == ["stays", "roams", "line", "belt"],
		"a title goes from the line to the belt (%s)" % [title]
	)
	var draw: Array[Dictionary] = PostBoutScenes.playlist("draw", true, false, rng)
	_expect(draw[-2]["scene"] == 369500 and draw[-1]["scene"] == 369501, "a draw raises both arms")
	for method: String in ["submission", "decision", "dq"]:
		for shot: Dictionary in PostBoutScenes.playlist(method, false, false, rng):
			var cast: Array = shot["cast"].values()
			_expect(
				PostBoutScenes.WINNER in cast,
				"nobody films who lost alone (%s, %d)" % [method, shot["scene"]]
			)


func _kind_of(shot: Dictionary) -> String:
	if shot["cast"] == PostBoutScenes.LINED_UP:
		return "line"
	if shot["cast"] == PostBoutScenes.ARM:
		return "arm"
	if shot["cast"] == PostBoutScenes.BELT:
		return "belt"
	if PostBoutScenes.SURE_AT_HORN.has(shot["scene"]):
		return "horn"
	return "roams" if shot["scene"] in PostBoutScenes.ROAMS else "stays"


func _test_scene_files() -> void:
	var broken: PackedStringArray = []
	var unheld: PackedStringArray = []
	for id: int in PostBoutScenes.all():
		var shot: CutsceneShot = (
			CutsceneShot.of(id) if ResourceLoader.exists(CutsceneShot.path_of(id)) else null
		)
		if (
			shot == null
			or shot.scene != id
			or shot.targets.size() != shot.positions.size()
			or shot.lenses.size() != shot.positions.size()
		):
			broken.append(str(id))
			continue
		for clip: StringName in shot.clips.get_animation_list():
			if (
				shot.clips.get_animation(clip).find_track(
					NodePath("Skeleton3D:null"), Animation.TYPE_ROTATION_3D
				)
				< 0
			):
				broken.append(clip)  # the bout leaves that bone turned
		if (
			id in PostBoutScenes.ARM_RAISES
			and not shot.grips.any(func(grip: Dictionary) -> bool: return grip["cast"] == 1)
		):
			unheld.append(str(id))
	_expect(broken.is_empty(), "every scene is there, whole (%s)" % ", ".join(broken))
	_expect(
		unheld.is_empty(),
		"the referee holds the winner's wrist in every arm raise (%s)" % ", ".join(unheld)
	)
	_expect(
		(
			ClipFingers.keyed(CutsceneShot.clip_name(360000, 1))
			and not ClipFingers.keyed("AA000_00_A")
		),
		"and the scenes key the fingers"
	)


func _way_of(id: int) -> PackedVector2Array:
	## Where the hips of the one a celebration films are, on the floor, five times a second.
	var shot: CutsceneShot = CutsceneShot.of(id)
	var clip: Animation = shot.clips.get_animation(shot.clip(1 if shot.has_cast(1) else 0))
	var track: int = clip.find_track(NodePath("Skeleton3D:Bip"), Animation.TYPE_POSITION_3D)
	var way: PackedVector2Array = []
	for key: int in range(0, clip.track_get_key_count(track), 6):
		var at: Vector3 = clip.track_get_key_value(track, key)
		way.append(Vector2(at.x, at.z))
	return way


func _test_nobody_uses_the_cage() -> void:
	## Operator 29/12/2026: "remova todos os clipes que tiverem grade envolvida".
	var all: PackedInt32Array = PostBoutScenes.all()
	var kept: Array = Array(ON_THE_CAGE).filter(
		func(id: int) -> bool: return id in all or ResourceLoader.exists(CutsceneShot.path_of(id))
	)
	_expect(kept.is_empty(), "no scene that uses the cage is left (%s)" % [kept])
	var near: Array = Array(all).filter(
		func(id: int) -> bool:
			return Array(_way_of(id)).any(
				func(at: Vector2) -> bool: return at.length() > AT_THE_CAGE_M
			)
	)
	_expect(near.is_empty(), "and nobody goes where the cage stood (%s)" % [near])


func _test_the_winner_goes_about_the_mat() -> void:
	## The steps of the original were read as places, and everybody stayed within 8 cm (29/12/2026).
	var short: PackedInt32Array = []
	for id: int in PostBoutScenes.ROAMS:
		var way: PackedVector2Array = _way_of(id)
		var widest: float = 0.0
		for from: Vector2 in way:
			for to: Vector2 in way:
				widest = maxf(widest, from.distance_to(to))
		if widest < 2.5:
			short.append(id)
	_expect(short.is_empty(), "the winner crosses the mat in each of these (%s)" % [short])


func _test_shot_camera() -> void:
	var shot: CutsceneShot = CutsceneShot.of(310500)
	var cut: int = shot.cuts()[0]
	var before: Vector3 = shot.camera_at((cut - 1) / CutsceneShot.FPS)[0]
	var between: Vector3 = shot.camera_at((cut - 0.5) / CutsceneShot.FPS)[0]
	_expect(
		(
			between.is_equal_approx(before)
			and shot.camera_at(cut / CutsceneShot.FPS)[0].distance_to(before) > CutsceneShot.CUT_M
		),
		"the picture jumps at a cut instead of flying there"
	)
	_expect(shot.camera_at(99.0)[0] == shot.positions[-1], "and stays on its last frame")
	_expect(
		CutsceneStage.grown(Vector3(2.0, 1.5, 0.0), Vector3(1.0, 0.0, 0.0), 1.1).is_equal_approx(
			Vector3(2.1, 1.65, 0.0)
		),
		"the shot grows around who it is about"
	)


func _test_firmness() -> void:
	var holds: PackedFloat32Array = [1.0, 0.0]
	_expect(
		is_equal_approx(CutsceneStage.firmness(holds, 0.5 / CutsceneShot.FPS), 0.5),
		"a hold comes and goes between frames"
	)
	_expect(is_zero_approx(CutsceneStage.firmness(holds, 9.0)), "and its last frame stays")


func _test_finger_on_skin() -> void:
	var next: Vector3 = WristGrip.on_skin(
		Vector3(0.0, 6.0, 0.0), Vector3(4.0, 6.0, 0.0), Vector3.ZERO, Vector3.FORWARD, 3.0
	)
	_expect(
		is_equal_approx(next.distance_to(Vector3(0.0, 6.0, 0.0)), 4.0),
		"a stretch of finger keeps its length"
	)
	var joint: Vector3 = Vector3(0.0, 6.0, 0.0)
	var nearest: Vector3 = Geometry3D.get_closest_point_to_segment_uncapped(
		Vector3.ZERO, joint, next
	)
	_expect(is_equal_approx(nearest.length(), 3.0), "and lies on the skin, not in it (%s)" % next)


func _test_wrist_is_held() -> void:
	## Operator 29/12/2026: "fica atravessando, escapando e saindo, temos que ajustar para que durante
	## os clipe fique tudo encaixado".
	var rigs: Array[FighterRig] = []
	for _index: int in 2:
		var rig: FighterRig = FighterRig.new()
		root.add_child(rig)
		rig.setup(Color.BLUE)
		rigs.append(rig)
	var stage: CutsceneStage = CutsceneStage.create(root)
	await process_frame
	for height: float in [0.9, 1.0, 1.12]:
		rigs[0].get_node("ModelRoot").scale = Vector3.ONE * height
		var worst: Dictionary = {"palm": 0.0, "inside": 0.0, "open": 0.0, "turn": 0.0}
		var low: PackedStringArray = []
		var every: int = 1 if height == 1.0 else 2  # the odd heights on half of them, for the time it takes
		for index: int in range(0, PostBoutScenes.ARM_RAISES.size(), every):
			var id: int = PostBoutScenes.ARM_RAISES[index]
			var seen: Dictionary = _held_through(stage, CutsceneShot.of(id), rigs)
			for fault: String in worst:
				worst[fault] = maxf(worst[fault], seen[fault])
			if seen["over"] < 0.0:
				low.append(str(id))
		_expect(
			worst["palm"] < 0.008,
			(
				"at %.2f of the height the palm stays on the skin (%.3f m off)"
				% [height, worst["palm"]]
			)
		)
		_expect(
			worst["inside"] < 0.004 and worst["open"] < 0.03,
			(
				"the fingers close on the wrist and not in it (%.3f m in, %.3f m off)"
				% [worst["inside"], worst["open"]]
			)
		)
		_expect(
			worst["turn"] < 60.0,
			(
				"and the hand does not jump round it (%.0f degrees more than in the clip)"
				% worst["turn"]
			)
		)
		_expect(low.is_empty(), "the arm goes up over the head (%s)" % ", ".join(low))
	stage.free()
	for rig: FighterRig in rigs:
		rig.queue_free()


func _test_a_walk_stays_in_sight() -> void:
	## The camera drops a body whose box is out of the picture: the box goes with him.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE, ArenaSetup.BLUE_CHARACTER, CafStandardUniform.appearance({}, 0))
	var stage: CutsceneStage = CutsceneStage.create(root)
	await process_frame
	stage.play(CutsceneShot.of(307200), {1: rig}, 1)
	stage.set_physics_process(false)
	var parts: Array = rig.skeleton.get_children().filter(
		func(child: Node) -> bool: return child is MeshInstance3D
	)
	var farthest: float = 0.0
	var out: int = 0
	while not stage.over():
		rig.advance_pose(STEP)
		stage._physics_process(STEP)
		var head: Vector3 = (
			rig.skeleton.get_bone_global_pose(rig.skeleton.find_bone("Bip Head")).origin
		)
		farthest = maxf(farthest, Vector2(head.x, head.z).length())
		out += (
			parts
			. filter(
				func(part: MeshInstance3D) -> bool: return not part.custom_aabb.has_point(head)
			)
			. size()
		)
	_expect(
		farthest > 2.0 and parts.size() > 1 and out == 0,
		"he walks %.1f m and his body is never dropped (%d times)" % [farthest, out]
	)
	stage.stop()
	_expect(
		parts[0].custom_aabb == HumanAssembler.BODY_AABB,
		"after the scene the box is around his node again"
	)
	stage.free()
	rig.queue_free()


func _held_through(stage: CutsceneStage, shot: CutsceneShot, rigs: Array[FighterRig]) -> Dictionary:
	## The worst of the hold on the winner's wrist: how far the palm is off the skin, how deep and how far
	## off it the fingertips are, how much more the hand turns than in the clip, and how high he gets it.
	var seen: Dictionary = {"palm": 0.0, "inside": 0.0, "open": 0.0, "turn": 0.0, "over": -9.0}
	stage.play(shot, {1: rigs[0], 2: rigs[1]}, 1, BoutCeremony.LONGEST_SEC[PostBoutScenes.ARM])
	stage.set_physics_process(false)
	var grip: Dictionary = shot.grips.filter(func(one: Dictionary) -> bool: return one["cast"] == 1)[0]
	var hand: String = "Bip %s Hand" % grip["hand"]
	var was: Array[Basis] = []
	while not stage.over():
		for rig: FighterRig in rigs:
			rig.advance_pose(STEP)
		var clip: Basis = WristGrip._bone(rigs[1], hand).basis.orthonormalized()
		stage._physics_process(STEP)
		seen["over"] = maxf(
			seen["over"],
			(
				rigs[0].get_bone_world_position("Bip %s Hand" % grip["side"]).y
				- rigs[0].get_bone_world_position("Bip Head").y
			)
		)
		if CutsceneStage.firmness(grip["holds"], stage._clock) < 0.98:
			was = []
			continue
		_measure_hold(seen, rigs, grip)
		var held: Basis = WristGrip._bone(rigs[1], hand).basis.orthonormalized()
		if not was.is_empty():
			seen["turn"] = maxf(seen["turn"], _degrees(was[1], held) - _degrees(was[0], clip))
		was = [clip, held]
	return seen


func _measure_hold(seen: Dictionary, rigs: Array[FighterRig], grip: Dictionary) -> void:
	var hold: WristGrip = WristGrip.new(rigs[1], grip["hand"], rigs[0], grip["side"])
	var palm: Vector3 = (
		WristGrip._bone(rigs[1], "Bip %s Hand" % grip["hand"])
		* Vector3(WristGrip.PALM_X_M, 0.0, -WristGrip.PALM_SKIN_M)
	)
	seen["palm"] = maxf(seen["palm"], absf(_off_axis(hold, palm) - hold.radius()))
	for finger: String in FINGERTIPS:
		var tip: Vector3 = (
			WristGrip._bone(rigs[1], "Bip %s %s" % [grip["hand"], finger])
			* Vector3(WristGrip.TIP_M, 0.0, 0.0)
		)
		var off: float = _off_axis(hold, tip) - hold.radius()
		seen["inside"] = maxf(seen["inside"], -off)
		seen["open"] = maxf(seen["open"], off)


func _off_axis(hold: WristGrip, point: Vector3) -> float:
	## How far from the middle line of the held forearm.
	var from: Vector3 = point - hold._middle()
	return (from - hold._axis() * from.dot(hold._axis())).length()


func _degrees(from: Basis, to: Basis) -> float:
	return rad_to_deg(from.get_rotation_quaternion().angle_to(to.get_rotation_quaternion()))


func _test_a_disqualification_is_not_celebrated() -> void:
	for ruleset: String in ["ibjjf_open", "ufc_bjj"]:
		var arena: GrapplingArena = (
			(load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
		)
		arena.ruleset = ruleset
		root.add_child(arena)
		await physics_frame
		arena.bout._finish(0, "dq")
		arena.ceremony._choose_scenes()
		var shots: Array = arena.ceremony.playlist.map(_kind_of)
		_expect(
			shots == ["line", "arm"],
			"%s: a disqualification goes straight to the announcement (%s)" % [ruleset, shots]
		)
		arena.queue_free()
		await process_frame


func _test_plain_events() -> void:
	## Operator 30/12/2026, of the IBJJF and the ADCC: "nesses dois eventos não precisa ter comemoração".
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	for ruleset: String in [
		"ibjjf_open", "ibjjf_grand_slam", "adcc_open", "adcc_trials_final", "adcc_worlds"
	]:
		_expect(PostBoutScenes.closes_plainly(ruleset), "%s closes without a celebration" % ruleset)
	for ruleset: String in ["ufc_bjj", "ufc_bjj_title", "ufc_bjj_opens", "academy_roll"]:
		_expect(not PostBoutScenes.closes_plainly(ruleset), "%s keeps the celebrations" % ruleset)
	for method: String in ["submission", "decision", "dq"]:
		var shots: Array[Dictionary] = PostBoutScenes.plain_playlist(method, false, rng)
		_expect(
			shots.map(_kind_of) == ["line", "arm"],
			"%s: the line and the arm (%s)" % [method, shots]
		)
		_expect(
			shots[1]["line"] != shots[0]["scene"], "who lost does not wait twice in the same way"
		)
