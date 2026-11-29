extends SceneTree
## Post-bout ceremony (BoutCeremony, ReplayRecorder), corners (CornerTeam),
## referee outfit, sparse crowd and the broadcast scoreboard.
## See docs/cerimonia_pos_luta.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_outfit_parts()
	_test_celebration_choice()
	_test_raise_weight()
	_test_recorder()
	await _test_presence()
	await _test_submission_ceremony()
	await _test_decision_and_draw()
	Engine.time_scale = 1.0
	print("Godot ceremony tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _make_arena() -> GrapplingArena:
	var arena: GrapplingArena = (load(ARENA_SCENE) as PackedScene).instantiate() as GrapplingArena
	arena.opponent_ai = false
	root.add_child(arena)
	return arena


func _wait(frames: int) -> void:
	for _i: int in range(frames):
		await physics_frame


func _test_outfit_parts() -> void:
	_expect(RefereeOutfit.part_for_bone("Bip Spine1") == RefereeOutfit.Part.SHIRT, "torso: shirt")
	_expect(
		RefereeOutfit.part_for_bone("Bip L UpperArm") == RefereeOutfit.Part.SHIRT,
		"upper arm: short sleeve"
	)
	_expect(
		RefereeOutfit.part_for_bone("Bip L Forearm") == RefereeOutfit.Part.SKIN, "forearm: skin"
	)
	_expect(
		RefereeOutfit.part_for_bone("Bip R Calf") == RefereeOutfit.Part.TROUSERS,
		"calf: trousers, not shorts"
	)
	_expect(RefereeOutfit.part_for_bone("Bip R Foot") == RefereeOutfit.Part.SOCKS, "foot: socks")
	_expect(RefereeOutfit.part_for_bone("Bip Head") == RefereeOutfit.Part.SKIN, "head: skin")


func _test_celebration_choice() -> void:
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	rng.seed = 1
	# Facing the wall from 3 m: backward-walking celebrations stay, forward ones too.
	var near_wall: Transform3D = Transform3D(Basis(Vector3.UP, PI), Vector3(0.0, 0.0, 3.2))
	for _i: int in range(20):
		var clip: String = BoutCeremony.choose_celebration(
			near_wall, Vector2(0.0, 0.0), BoutCeremony.SUBMISSION_CELEBRATIONS, rng
		)
		var travel: Vector2 = BoutCeremony.CELEBRATION_TRAVEL[clip]
		var end: Vector3 = near_wall * Vector3(travel.x, 0.0, travel.y)
		_expect(
			(
				BowlGeometry.apothem_distance(Vector2(end.x, end.z))
				<= BowlGeometry.CENTER_APOTHEM_M - BoutCeremony.WALL_MARGIN_M
			),
			"celebration %s keeps the winner inside" % clip
		)
	# Back to the wall: the long walks (JB054-056) would leave the centre.
	var back_to_wall: Transform3D = Transform3D(Basis.IDENTITY, Vector3(0.0, 0.0, -3.0))
	var picked: Dictionary = {}
	for _i: int in range(40):
		var pick: String = BoutCeremony.choose_celebration(
			back_to_wall, Vector2(5.0, 5.0), BoutCeremony.SUBMISSION_CELEBRATIONS, rng
		)
		picked[pick] = true
	_expect(not picked.has("JB056_00_A"), "3 m backward walk refused near the wall")


func _test_raise_weight() -> void:
	var window: Vector2 = Vector2(0.8, 3.6)
	_expect(is_zero_approx(BoutCeremony.raise_weight(0.5, window)), "arm down before the gesture")
	_expect(is_equal_approx(BoutCeremony.raise_weight(2.0, window), 1.0), "arm up during it")
	_expect(is_zero_approx(BoutCeremony.raise_weight(4.5, window)), "arm down after it")


func _test_recorder() -> void:
	var recorder: ReplayRecorder = ReplayRecorder.new()
	_expect(recorder.window(4.0, 1.5).y < 0, "empty recorder has no window")
	_expect(recorder.capacity() == 480, "8 s at 60 Hz")


func _test_presence() -> void:
	var arena: GrapplingArena = _make_arena()
	await _wait(2)
	var referee: Referee = arena.get_node("Referee") as Referee
	var shirt: bool = false
	var roster_mesh: bool = false
	for node: Node in referee.rig.find_children("*", "MeshInstance3D", true, false):
		var mesh_name: String = (node as MeshInstance3D).mesh.resource_name
		shirt = shirt or CafCharacter.part_of(mesh_name) == "sh_u"
		roster_mesh = roster_mesh or mesh_name.begins_with("fighter_001")
	_expect(shirt and not roster_mesh, "referee is the original CAF referee (990) with its shirt")
	var corners: CornerTeam = arena.get_node("Corners") as CornerTeam
	_expect(
		corners.red_members.size() == 3 and corners.blue_members.size() == 3,
		"three cornermen per fighter"
	)
	for member: CornerTeam.Member in corners.red_members + corners.blue_members:
		var spot: Vector2 = Vector2(member.rig.global_position.x, member.rig.global_position.z)
		_expect(
			absf(BowlGeometry.apothem_distance(spot) - CornerTeam.RIM_APOTHEM_M) < 0.05,
			"cornerman on the bowl rim"
		)
	var blue: Vector3 = arena.fighter_a.get_bip_world_position()
	var blue_coach: Vector3 = corners.blue_members[0].rig.global_position
	var red_coach: Vector3 = corners.red_members[0].rig.global_position
	_expect(blue.distance_to(blue_coach) < blue.distance_to(red_coach), "blue corner behind blue")
	var crowd: Crowd = arena.get_node("Crowd") as Crowd
	var seats: Array[Node3D] = Crowd.seats(arena)
	_expect(
		crowd.fans.size() < seats.size() * 0.5 and seats.size() <= 120,
		"small UFC BJJ audience (%d of %d seats)" % [crowd.fans.size(), seats.size()]
	)
	_expect(Crowd.BED_DB <= -30.0, "crowd bed kept low")
	var hud: ScoreboardHud = arena.scoreboard
	arena._update_hud()
	_expect(hud.red_name.text == arena.red_name.to_upper(), "red corner name on the left panel")
	_expect(hud.blue_name.text == arena.blue_name.to_upper(), "blue corner name on the right panel")
	_expect(hud.red_flag.texture != null and hud.blue_flag.texture != null, "country flags")
	_expect(hud.tag.text == arena.weight_class.to_upper(), "weight class tag under the clock")
	_expect(hud.round_label.text == "R1" and ":" in hud.headline.text, "clock and round box")
	_expect(
		(
			ScoreboardHud.name_panel_rect(true).position.x
			< ScoreboardHud.name_panel_rect(false).position.x
		),
		"red left, blue right"
	)
	arena.queue_free()
	await _wait(2)


func _test_submission_ceremony() -> void:
	var arena: GrapplingArena = _make_arena()
	await _wait(120)
	Engine.time_scale = 4.0
	var ceremony: BoutCeremony = arena.ceremony
	var referee: Referee = arena.get_node("Referee") as Referee
	arena._enter_idle_state("GROUND_MOUNT")
	await _wait(20)
	arena._enter_idle_state("SUBMIT_ARMBAR_MOUNT")
	arena.submission_by_red = false
	await _wait(30)
	arena._finish_submission()
	var phases: Array[int] = []
	# Modifiers (TwoBoneIK3D) run in the skeleton update: sample after it.
	var raised: Array[bool] = [false]
	var skeleton: Skeleton3D = arena.fighter_a.skeleton
	var check_raise: Callable = func() -> void:
		if ceremony._winner_ik == null or ceremony._winner_ik.influence < 0.99:
			return
		var hand: Vector3 = arena.fighter_a.get_bone_world_position("Bip R Hand")
		if hand.y > arena.fighter_a.get_head_world_position().y + 0.2:
			raised[0] = true
	skeleton.skeleton_updated.connect(check_raise)
	var hud_hidden_after_tap: bool = false
	for _i: int in range(60 * 30):
		await physics_frame
		var now: int = ceremony.phase
		if now != BoutCeremony.Phase.IDLE and (phases.is_empty() or phases[-1] != now):
			phases.append(now)
		if ceremony.phase == BoutCeremony.Phase.SEPARATE and not arena.submission_hud.visible:
			hud_hidden_after_tap = true
		if ceremony.phase == BoutCeremony.Phase.DONE:
			break
	var expected: Array[int] = [
		BoutCeremony.Phase.STOPPAGE,
		BoutCeremony.Phase.SEPARATE,
		BoutCeremony.Phase.CELEBRATE,
		BoutCeremony.Phase.REPLAY,
		BoutCeremony.Phase.ANNOUNCE,
		BoutCeremony.Phase.DONE,
	]
	_expect(
		phases == expected,
		"stoppage -> separate -> celebrate -> replay -> announce (%s)" % str(phases)
	)
	_expect(hud_hidden_after_tap, "submission graphic cleared once they separate")
	_expect(ceremony.celebration in BoutCeremony.SUBMISSION_CELEBRATIONS, "winner celebrated")
	_expect(
		ceremony.recorder.frozen and ceremony.recorder.finish_index >= 0,
		"finish kept for the replay"
	)
	_expect(
		ceremony.announce_clip == RefereeGestures.ANNOUNCE_LEFT,
		"winner at the referee's left: JA408"
	)
	skeleton.skeleton_updated.disconnect(check_raise)
	_expect(raised[0], "the referee raises the winner's hand above his head")
	arena.restart_bout()
	await _wait(3)
	_expect(
		ceremony.phase == BoutCeremony.Phase.IDLE and referee.phase == Referee.Phase.FOLLOW,
		"restart clears the ceremony"
	)
	_expect(arena.fight_camera.current, "restart returns to the fight camera")
	Engine.time_scale = 1.0
	arena.queue_free()
	await _wait(2)


func _test_decision_and_draw() -> void:
	for draw: bool in [false, true]:
		var arena: GrapplingArena = _make_arena()
		await _wait(60)
		Engine.time_scale = 4.0
		arena.end_by_decision(-1 if draw else 1, "draw" if draw else "unanimous")
		var phases: Array[int] = []
		for _i: int in range(60 * 25):
			await physics_frame
			var now: int = arena.ceremony.phase
			if now != BoutCeremony.Phase.IDLE and (phases.is_empty() or phases[-1] != now):
				phases.append(now)
			if arena.ceremony.phase == BoutCeremony.Phase.DONE:
				break
		_expect(not BoutCeremony.Phase.REPLAY in phases, "no replay after a decision/draw")
		_expect(phases[-1] == BoutCeremony.Phase.DONE, "ceremony completes (%s)" % str(phases))
		if draw:
			_expect(arena.ceremony.announce_clip == "", "a draw raises nobody's hand")
			_expect(not BoutCeremony.Phase.CELEBRATE in phases, "nobody celebrates a draw")
		else:
			_expect(
				arena.ceremony.celebration in BoutCeremony.DECISION_CELEBRATIONS,
				"decision winner celebrates (JB15x)"
			)
		Engine.time_scale = 1.0
		arena.queue_free()
		await _wait(2)
