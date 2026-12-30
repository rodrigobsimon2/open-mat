extends SceneTree
## The arm raise of the IBJJF and of the ADCC seen from afar (FarRaiseView), and the referee, who stays on
## the mat in idle when a scene has no more use for him (RefereeRest); and the belt of a title (BeltHandover). See godot/arena/AGENTS.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const WIDE: float = 16.0 / 9.0
const STEP: float = 0.2
## From the ankle bone to the sole, and from the head bone to the top of the hair.
const SOLE_M: float = 0.1
const HAIR_M: float = 0.25
const ANNOUNCEMENT: int = 350100
## The original takes the referee off the stage at 5.7 s of this one.
const HE_LEAVES: int = 360100

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_view()
	_test_when_he_leaves()
	_test_a_free_spot_in_every_celebration()
	await _test_everyone_is_in_the_picture()
	await _test_he_stays_on_the_mat()
	_test_belt_strap()
	await _test_title_belt()
	print("Godot closing view tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_view() -> void:
	var first: Array = FarRaiseView.at(0.0, Vector3(1.0, 0.0, 0.0), 1.0)
	var last: Array = FarRaiseView.at(99.0, Vector3(1.0, 0.0, 0.0), 1.0)
	_expect(
		first[0].distance_to(first[1]) > 4.9 and last[0].distance_to(last[1]) > 4.5,
		"it films from the edge of the mat"
	)
	_expect(
		first[0].x > 1.0 and first[0].z > 4.0,
		"from the side of the announcement, nearer the winner (%s)" % first[0]
	)
	var right: Vector3 = Vector3(2.0, 1.0, 0.0)
	_expect(
		FarRaiseView.followed(Vector3.ZERO, right, right, INF).is_equal_approx(
			Vector3(2.0, 0.0, 0.0)
		),
		"around the two of them"
	)


func _test_when_he_leaves() -> void:
	var sec: float = RefereeRest.leaves_at(CutsceneShot.of(HE_LEAVES), CutsceneStage.REFEREE)
	_expect(sec > 5.0 and sec < 5.7, "found before he is taken up (%.2f s)" % sec)
	_expect(
		RefereeRest.leaves_at(CutsceneShot.of(ANNOUNCEMENT), CutsceneStage.REFEREE) == INF,
		"he stays through the announcement"
	)


func _test_a_free_spot_in_every_celebration() -> void:
	var tight: PackedStringArray = []
	for id: int in PostBoutScenes.ROAMS + PostBoutScenes.STAYS:
		var shot: CutsceneShot = CutsceneShot.of(id)
		var spot: Vector2 = RefereeRest.out_of_the_way(
			shot, CutsceneStage.WINNER, INF, Vector2(-0.2, -0.2)
		)
		var walk: PackedVector2Array = RefereeRest._floor_way(shot, CutsceneStage.WINNER, INF)
		for step: int in walk.size():
			if (
				walk[step].distance_to(spot) < RefereeRest.FROM_WINNER_M - 0.05
				or not Referee.inside_area(spot)
			):
				tight.append(str(id))
				break
	_expect(
		tight.is_empty(),
		"the referee waits on the mat and out of the winner's way (%s)" % ", ".join(tight)
	)
	var way: PackedVector2Array = [Vector2.ZERO]
	_expect(
		RefereeRest.crowding(Vector2(0.0, 1.5), way, [Vector2(0.0, 4.0)]) > 0.0,
		"between the winner and the lens is no place to wait"
	)


func _test_everyone_is_in_the_picture() -> void:
	## "a câmera mais afastada": the three from head to foot, the raised arm too, whatever their height.
	var rigs: Array[FighterRig] = []
	for _index: int in 3:
		var rig: FighterRig = FighterRig.new()
		root.add_child(rig)
		rig.setup(Color.BLUE)
		rigs.append(rig)
	var stage: CutsceneStage = CutsceneStage.create(root)
	await process_frame
	for heights: Vector2 in [Vector2(1.0, 1.0), Vector2(0.9, 1.12), Vector2(1.12, 0.9)]:
		rigs[CutsceneStage.LOSER].get_node("ModelRoot").scale = Vector3.ONE * heights.x
		rigs[CutsceneStage.WINNER].get_node("ModelRoot").scale = Vector3.ONE * heights.y
		var cut_off: PackedStringArray = []
		for id: int in PostBoutScenes.FAR_RAISES:
			var out: String = _out_of_picture(stage, CutsceneShot.of(id), rigs)
			if not out.is_empty():
				cut_off.append("%d %s" % [id, out])
		_expect(
			cut_off.is_empty(),
			"all in the picture at %s of the height (%s)" % [heights, ", ".join(cut_off)]
		)
	stage.free()
	for rig: FighterRig in rigs:
		rig.queue_free()


func _out_of_picture(stage: CutsceneStage, shot: CutsceneShot, rigs: Array[FighterRig]) -> String:
	## The first body part that leaves the picture, "" if none does.
	stage.play(shot, {1: rigs[1], 2: rigs[2]}, 1, BoutCeremony.LONGEST_SEC[PostBoutScenes.ARM])
	stage.film_from_afar(rigs[0], CutsceneShot.of(ANNOUNCEMENT))
	stage.set_physics_process(false)
	while not stage.over():
		if stage.done_with_referee():
			stage.let_go_of_referee()
		for rig: FighterRig in rigs:
			if rig in stage.people.values():
				rig.advance_pose(STEP)
		stage._physics_process(STEP)
		for index: int in rigs.size():
			for part: Array in [
				["Bip Head", HAIR_M],
				["Bip L Foot", -SOLE_M],
				["Bip R Foot", -SOLE_M],
				["Bip R Hand", 0.1]
			]:
				var point: Vector3 = (
					rigs[index].get_bone_world_position(part[0]) + Vector3.UP * part[1]
				)
				if not _in_picture(stage.camera, point):
					return "%s of %d at %.1f s" % [part[0], index, stage._clock]
	return ""


func _in_picture(camera: Camera3D, point: Vector3) -> bool:
	var seen: Vector3 = camera.global_transform.affine_inverse() * point
	var half: float = tan(deg_to_rad(camera.fov * 0.5)) * -seen.z
	return seen.z < 0.0 and absf(seen.y) < half and absf(seen.x) < half * WIDE


func _test_he_stays_on_the_mat() -> void:
	## Operator 30/12/2026: "o juiz não pode simplesmente sumir, ao acabar coloque ele em idle".
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.ruleset = "ufc_bjj"
	root.add_child(arena)
	for _tick: int in 5:
		await physics_frame
	arena.bout._finish(0, "points")
	await physics_frame
	var ceremony: BoutCeremony = arena.ceremony
	ceremony.playlist = [
		{"scene": HE_LEAVES, "cast": PostBoutScenes.ARM},
		{"scene": 307200, "cast": PostBoutScenes.ALONE}
	]
	for shot: Dictionary in ceremony.playlist:
		ResourceLoader.load_threaded_request(CutsceneShot.path_of(shot["scene"]))
	ceremony._begin_scenes()
	Engine.time_scale = 2.0
	var seen: Dictionary = await _follow_referee(ceremony)
	Engine.time_scale = 1.0
	_expect(
		seen["high"] < 1.2 and seen["hidden"] == 0,
		(
			"he is on the mat and in sight in every frame (hips at %.2f m, %d hidden)"
			% [seen["high"], seen["hidden"]]
		)
	)
	_expect(seen["idle"] > 60, "in idle once his part is over (%d frames)" % seen["idle"])
	_expect(
		seen["jump"] < 0.12, "and he gets there without a jump (%.2f m in a frame)" % seen["jump"]
	)
	arena.queue_free()


func _follow_referee(ceremony: BoutCeremony) -> Dictionary:
	## His hips from the arm raise through the winner's walk; the cut between the two may move him.
	var rig: FighterRig = ceremony.referee.rig
	var seen: Dictionary = {"high": 0.0, "hidden": 0, "idle": 0, "jump": 0.0}
	var before: Vector3 = rig.get_bip_world_position()
	var scene: int = 0
	while ceremony.phase == BoutCeremony.Phase.SCENES:
		await physics_frame
		var hips: Vector3 = rig.get_bip_world_position()
		seen["high"] = maxf(seen["high"], hips.y)
		seen["hidden"] += int(not rig.is_visible_in_tree())
		seen["idle"] += int(rig.current_clip() == Referee.IDLE_CLIP)
		if scene == ceremony.playing.get("scene", 0):
			seen["jump"] = maxf(seen["jump"], hips.distance_to(before))
		scene = ceremony.playing.get("scene", 0)
		before = hips
	return seen


func _test_belt_strap() -> void:
	_expect(
		(
			is_equal_approx(BeltStrapMesh.along(0.2, 0.9), 0.2)
			and is_equal_approx(BeltStrapMesh.along(-0.9, 0.9), -BeltStrapMesh.HALF_M)
		),
		"the plates keep their length and the strap ends at the original's tip"
	)
	_expect(
		(
			BeltStrapMesh.bone_weights(0.0) == {0: 1.0}
			and BeltStrapMesh.bone_weights(-0.2) == {1: 1.0}
			and BeltStrapMesh.bone_weights(0.6) == {8: 1.0}
		),
		"each stretch of the strap has its bone"
	)
	var shared: Dictionary = BeltStrapMesh.bone_weights(BeltStrapMesh.JOINTS_M[0])
	_expect(
		is_equal_approx(shared.get(0, 0.0), 0.5) and is_equal_approx(shared.get(5, 0.0), 0.5),
		"two bones share a joint"
	)
	var belt: BeltStrap = BeltStrap.create(root)
	var reach: float = belt.tip("l").distance_to(belt.tip("r"))
	_expect(
		absf(reach - 2.0 * BeltStrapMesh.HALF_M) < 0.01,
		"flat, the strap is as long as the original's (%.3f m)" % reach
	)
	var box: AABB = (belt.skeleton.get_child(0) as MeshInstance3D).mesh.get_aabb()
	_expect(
		(
			absf(box.size.y - 2.0 * BeltStrapMesh.HALF_M) < 0.03
			and box.size.x < 0.12
			and box.size.z < 0.32
		),
		"the Tripo loop was laid flat along the strap (%s)" % box.size
	)
	belt.bend(BeltStrap.turns_of(BeltHandover.shapes()["worn"]))
	var closed: float = belt.tip("l").distance_to(belt.tip("r"))
	var behind: float = (belt.global_transform.affine_inverse() * belt.tip("l")).x
	_expect(
		closed < 0.25 and behind < -0.2,
		"worn, the two ends meet behind the plate (%.2f m apart, %.2f m back)" % [closed, behind]
	)
	belt.free()


func _test_title_belt() -> void:
	## Operator 20/12/2026: "vamos recriar a cerimonia de entrega de cinturão do UFC no
	## UFC bjj", "vai sim pra cintura". Only a title bout has it, after the line.
	for ruleset: String in ["ufc_bjj_title", "ufc_bjj"]:
		var arena: GrapplingArena = (
			(load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
		)
		arena.ruleset = ruleset
		arena.opponent_ai = false
		root.add_child(arena)
		for _tick: int in 60:
			await physics_frame
		Engine.time_scale = 4.0
		arena.end_by_decision(1, "unanimous")
		for _tick: int in 60 * 45:
			await physics_frame
			if arena.ceremony.belt_handover != null or arena.ceremony.closed():
				break
		if ruleset == "ufc_bjj":
			_expect(
				arena.ceremony.belt_handover == null and arena.ceremony.closed(),
				"a normal bout has no belt"
			)
		else:
			await _belt_scene(arena)
		Engine.time_scale = 1.0
		arena.queue_free()
		await process_frame


func _belt_scene(arena: GrapplingArena) -> void:
	var ceremony: BoutCeremony = arena.ceremony
	var handover: BeltHandover = ceremony.belt_handover
	var champion: FighterRig = handover.winner
	var scene: int = ceremony.playing["scene"]
	_expect(
		champion == ceremony._winner() and PostBoutScenes.BELTS.has(scene),
		"the belt scene is the winner's (%d)" % scene
	)
	_expect(
		(
			champion.current_clip() == CutsceneShot.clip_name(scene, 1)
			and ceremony.referee.rig.current_clip() == CutsceneShot.clip_name(scene, 2)
			and handover.presenter.current_clip() == CutsceneShot.clip_name(scene, 12)
		),
		"the three play the original's scene"
	)
	_expect(
		(
			not ceremony._loser().visible
			and ceremony.stage.camera.current
			and ceremony.card.panel.visible
		),
		"by its camera, with the champion's name and nobody else on the picture"
	)
	var worst_grip: float = 0.0
	var worst_waist: float = 0.0
	while ceremony.plays_scene():
		await physics_frame
		var plate: Vector3 = handover.belt.global_position
		if handover.worn():
			worst_waist = maxf(
				worst_waist,
				plate.distance_to(champion.get_bone_world_position(BeltHandover.WAIST_BONE))
			)
		elif handover._clock < handover._wraps_at:
			var hands: Vector3 = (
				(
					handover.presenter.get_bone_world_position("Bip R Hand")
					+ handover.presenter.get_bone_world_position("Bip L Hand")
				)
				* 0.5
			)
			worst_grip = maxf(worst_grip, plate.distance_to(hands))
	_expect(
		worst_grip > 0.0 and worst_grip < 0.2,
		"the belt comes in the two hands of who brings it (%.2f m)" % worst_grip
	)
	_expect(
		worst_waist > 0.0 and worst_waist < 0.25,
		"and stays on the champion's waist (%.2f m)" % worst_waist
	)
	await physics_frame
	_expect(
		ceremony.closed() and handover.presenter == null and handover.worn(),
		"then who brought it leaves and the champion keeps it"
	)
	var kept: float = handover.belt.global_position.distance_to(
		champion.get_bone_world_position(BeltHandover.WAIST_BONE)
	)
	_expect(kept < 0.25 and handover.belt.visible, "at the line too (%.2f m)" % kept)
