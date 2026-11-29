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
	_test_grip_geometry()
	_test_aside_spot()
	_test_cinematic_lens()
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
	var pool: PackedStringArray = PostBoutClips.SUBMISSION_CELEBRATIONS
	_expect(pool.size() == 6 and pool[0] == "JB051_00_A", "finish pool = actions 908-913")
	_expect(
		(
			PostBoutClips.DECISION_CELEBRATIONS.size() == 5
			and not "JB152_00_A" in PostBoutClips.DECISION_CELEBRATIONS
		),
		"decision pool = actions 914, 915, 917-919 (JB152 never picked)"
	)
	# Facing the wall from 3 m: backward-walking celebrations stay, forward ones too.
	var near_wall: Transform3D = Transform3D(Basis(Vector3.UP, PI), Vector3(0.0, 0.0, 3.2))
	for _i: int in range(20):
		var clip: String = PostBoutClips.choose_clear(near_wall, Vector2.ZERO, pool, pool[0], rng)
		var travel: Vector2 = PostBoutClips.CLIP_TRAVEL[clip]
		var end: Vector3 = near_wall * Vector3(travel.x, 0.0, travel.y)
		_expect(
			(
				BowlGeometry.apothem_distance(Vector2(end.x, end.z))
				<= BowlGeometry.CENTER_APOTHEM_M - PostBoutClips.WALL_MARGIN_M
			),
			"celebration %s keeps the winner inside" % clip
		)
	# Back to the wall: the long walks (JB054-056) would leave the centre.
	var back_to_wall: Transform3D = Transform3D(Basis.IDENTITY, Vector3(0.0, 0.0, -3.0))
	var picked: Dictionary = {}
	for _i: int in range(40):
		picked[PostBoutClips.choose_clear(back_to_wall, Vector2(5.0, 5.0), pool, pool[0], rng)] = true
	_expect(not picked.has("JB056_00_A"), "3 m backward walk refused near the wall")
	var cornered: String = PostBoutClips.choose_clear(
		back_to_wall,
		Vector2(5.0, 5.0),
		PostBoutClips.WALK_AWAY_CLIPS,
		PostBoutClips.WAIT_CLIPS[0],
		rng
	)
	_expect(cornered == "JB050_00_A", "no room to walk away: wait in place (%s)" % cornered)
	_expect(
		PostBoutSpots.clear_spot(Vector2(0.3, 0.0), Vector2.ZERO).is_equal_approx(
			Vector2(PostBoutSpots.STAND_CLEAR_M, 0.0)
		),
		"the winner gets up clear of the fighter on the ground"
	)
	_expect(
		PostBoutSpots.clear_spot(Vector2(2.0, 0.0), Vector2.ZERO).is_equal_approx(
			Vector2(2.0, 0.0)
		),
		"already clear: he gets up where he is"
	)


func _test_raise_weight() -> void:
	var window: Vector2 = Vector2(0.8, 3.6)
	_expect(
		is_zero_approx(WinnerHandRaise.raise_weight(0.5, window)), "arm down before the gesture"
	)
	_expect(is_equal_approx(WinnerHandRaise.raise_weight(2.0, window), 1.0), "arm up during it")
	_expect(is_zero_approx(WinnerHandRaise.raise_weight(4.5, window)), "arm down after it")
	_expect(is_zero_approx(WinnerHandRaise.grip_weight(0.4, window)), "no grip before he reaches")
	_expect(
		is_equal_approx(WinnerHandRaise.grip_weight(0.8, window), 1.0),
		"wrist taken before the lift starts"
	)
	_expect(
		WinnerHandRaise.grip_weight(0.8, window) > WinnerHandRaise.raise_weight(0.8, window),
		"he grips first, then lifts"
	)
	_expect(is_zero_approx(WinnerHandRaise.grip_weight(4.5, window)), "wrist released at the end")


func _test_grip_geometry() -> void:
	var referee_shoulder: Vector3 = Vector3(0.2, 1.45, 0.0)
	var fighter_shoulder: Vector3 = Vector3(0.5, 1.47, 0.1)
	var point: Vector3 = WinnerHandRaise.raised_grip_point(referee_shoulder, fighter_shoulder, 0.51)
	_expect(
		point.distance_to(referee_shoulder) <= 0.5101,
		"the grip stays within the referee's reach (%s)" % point
	)
	var close: Vector3 = WinnerHandRaise.raised_grip_point(
		referee_shoulder, Vector3(0.34, 1.45, 0.0), 0.56
	)
	_expect(
		(
			is_equal_approx(close.x, 0.34 - WinnerHandRaise.RAISED_TOWARDS_REFEREE_M)
			and is_equal_approx(close.y, 1.45 + WinnerHandRaise.RAISED_ABOVE_SHOULDERS_M)
		),
		(
			"shoulder to shoulder: the wrist goes straight above the fighter's own shoulder (%s)"
			% close
		)
	)
	var far: Vector3 = WinnerHandRaise.raised_grip_point(
		referee_shoulder, Vector3(1.6, 1.47, 0.0), 0.51
	)
	_expect(
		is_equal_approx(far.distance_to(referee_shoulder), 0.51),
		"a far fighter: grip pulled in to the referee's reach"
	)
	_expect(WinnerHandRaise.other_side("L") == "R", "his left hand takes the fighter's right wrist")


func _test_aside_spot() -> void:
	var a: Vector2 = Vector2(-1.0, 0.0)
	var b: Vector2 = Vector2(1.0, 0.0)
	var near: Vector2 = PostBoutSpots.aside_spot(a, b, Vector2(0.3, 2.0))
	_expect(
		near.is_equal_approx(Vector2(0.0, PostBoutSpots.REFEREE_ASIDE_M)),
		"referee waits beside the fighters' line (%s)" % near
	)
	var other: Vector2 = PostBoutSpots.aside_spot(a, b, Vector2(0.0, -0.5))
	_expect(other.y < 0.0, "on the side he already is: never across the line")
	_expect(
		PostBoutSpots.aside_spot(a, a, Vector2(0.0, 1.0)).is_finite(),
		"fighters on the same point still give a spot"
	)


func _test_cinematic_lens() -> void:
	var camera: Camera3D = Camera3D.new()
	var lens: CameraAttributesPractical = CinematicLens.apply(camera, 4.4)
	_expect(lens.dof_blur_far_enabled, "the lens blurs the far background")
	_expect(
		(camera.attributes == lens) == CinematicLens.ENABLED and not CinematicLens.ENABLED,
		"lens kept off the cameras: it cost 10 ms and halved the 3D resolution (29/11/2026)"
	)
	_expect(
		is_equal_approx(lens.dof_blur_far_distance, 4.4 + CinematicLens.FAR_START_BEYOND_FOCUS_M),
		"the subjects at the focus distance stay sharp"
	)
	_expect(not lens.dof_blur_near_enabled, "nothing in front is blurred")
	camera.free()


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
	# Modifiers (TwoBoneIK3D) run in each skeleton's update and are rolled back
	# afterwards: every rig is sampled inside its own skeleton_updated.
	var held: HeldRaiseSample = HeldRaiseSample.new()
	held.watch(arena.fighter_a, arena.fighter_b, referee.rig)
	var hud_hidden_after_tap: bool = false
	var loser_top_while_celebrating: float = 0.0
	var winner_top_while_celebrating: float = 0.0
	for _i: int in range(60 * 30):
		await physics_frame
		var now: int = ceremony.phase
		if now != BoutCeremony.Phase.IDLE and (phases.is_empty() or phases[-1] != now):
			phases.append(now)
		if ceremony.phase == BoutCeremony.Phase.SEPARATE and not arena.submission_hud.visible:
			hud_hidden_after_tap = true
		if ceremony.hand_raise.lift >= 0.99:
			held.take()
		if ceremony.phase == BoutCeremony.Phase.CELEBRATE and ceremony.elapsed > 1.0:
			loser_top_while_celebrating = maxf(
				loser_top_while_celebrating, arena.fighter_b.get_head_world_position().y
			)
			winner_top_while_celebrating = maxf(
				winner_top_while_celebrating, arena.fighter_a.get_head_world_position().y
			)
		if ceremony.phase == BoutCeremony.Phase.DONE:
			break
	held.unwatch()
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
	_expect(ceremony.celebration in PostBoutClips.SUBMISSION_CELEBRATIONS, "winner celebrated")
	# As in the original (0x82e41f80, 0x82b9e800): after the cut both stand, and
	# the fighter who did not win backs away or waits (operator 29/11/2026: the
	# loser "fica no chão jogado").
	_expect(
		(
			ceremony.loser_clip in PostBoutClips.WALK_AWAY_CLIPS
			or ceremony.loser_clip in PostBoutClips.WAIT_CLIPS
		),
		"after the cut the loser backs away or waits on his feet (%s)" % ceremony.loser_clip
	)
	_expect(
		loser_top_while_celebrating > 1.4,
		(
			"the loser is standing while the winner celebrates (head %.2f m)"
			% loser_top_while_celebrating
		)
	)
	_expect(
		is_equal_approx(BoutCeremony.stop_seconds(2.6), 2.6),
		"the tap plays to its end before the cut"
	)
	_expect(
		is_equal_approx(BoutCeremony.stop_seconds(9.0), BoutCeremony.STOP_SECONDS_MAX),
		"a long tap clip is capped"
	)
	_expect(
		is_equal_approx(BoutCeremony.stop_seconds(0.2), BoutCeremony.STOP_SECONDS_MIN),
		"a short one still gives the referee time"
	)
	_expect(
		PostBoutSpots.loser_spot(Vector2(1.0, 0.0), Vector2.ZERO).is_equal_approx(
			Vector2(1.0 - PostBoutSpots.LOSER_APART_M, 0.0)
		),
		"the loser stands on his own side of the winner"
	)
	_expect(
		(
			is_equal_approx(SceneCut.shade_alpha(SceneCut.FADE_IN_SEC), 1.0)
			and is_zero_approx(SceneCut.shade_alpha(0.0))
		),
		"the cut is black at first and clear at the end"
	)
	_expect(not ceremony.cut.active(), "the cut has faded in by the end of the ceremony")
	var other_way: Vector3 = WinnerCamera.spot(
		Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, 1.0)
	)
	_expect(
		other_way.z < 0.0,
		"the winner's camera stands on the side away from the referee (%s)" % other_way
	)
	_expect(
		PostBoutClips.without(PackedStringArray(["A", "B"]), "A") == PackedStringArray(["B"]),
		"the two fighters never draw the same clip"
	)
	_expect(
		ceremony.celebration != ceremony.loser_clip,
		"winner and loser play different clips (%s)" % ceremony.celebration
	)
	var beside: Vector3 = WinnerCamera.spot(
		Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, -1.0)
	)
	_expect(
		beside.is_equal_approx(
			Vector3(WinnerCamera.TOWARDS_OTHER_M, WinnerCamera.HEIGHT_M, WinnerCamera.DISTANCE_M)
		),
		"the winner's camera stands beside the pair, towards the other fighter (%s)" % beside
	)
	_expect(
		winner_top_while_celebrating > 1.4,
		"the winner is on his feet (head %.2f m)" % winner_top_while_celebrating
	)
	_expect(
		ceremony.recorder.frozen and ceremony.recorder.finish_index >= 0,
		"finish kept for the replay"
	)
	_expect(
		ceremony.announce_clip == RefereeGestures.ANNOUNCE_LEFT,
		"winner at the referee's left: JA408"
	)
	_expect(held.samples > 30, "the arm stays up for a while (%d frames)" % held.samples)
	_expect(
		held.lowest_wrist_above_head > 0.2,
		"the winner's wrist goes above his head (%.2f m)" % held.lowest_wrist_above_head
	)
	_expect(
		held.widest_winner_grip < 0.08,
		"the winner's wrist stays in the referee's palm (%.3f m)" % held.widest_winner_grip
	)
	_expect(
		held.widest_loser_grip < 0.08,
		"the loser's wrist stays in his other palm (%.3f m)" % held.widest_loser_grip
	)
	_expect(
		held.closest_bodies > 0.42,
		(
			"referee and winner stand shoulder to shoulder, not inside each other (%.2f m)"
			% held.closest_bodies
		)
	)
	_expect(not ceremony.hand_raise.active(), "the wrists are released when the gesture ends")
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
				arena.ceremony.celebration in PostBoutClips.DECISION_CELEBRATIONS,
				"decision winner celebrates (JB15x)"
			)
			_expect(
				(
					phases.find(BoutCeremony.Phase.ANNOUNCE)
					< phases.find(BoutCeremony.Phase.CELEBRATE)
				),
				"he celebrates after the announcement (%s)" % str(phases)
			)
			_expect(
				arena.ceremony.loser_clip == PostBoutClips.DECISION_LOSER_CLIP,
				"the other fighter plays JB100"
			)
		Engine.time_scale = 1.0
		arena.queue_free()
		await _wait(2)


class HeldRaiseSample:
	extends RefCounted
	## Worst case over the frames with the arm fully up (winner blue at the
	## referee's left: JA408 holds the winner's right and the loser's left wrist).
	var samples: int = 0
	var lowest_wrist_above_head: float = INF
	var widest_winner_grip: float = 0.0
	var widest_loser_grip: float = 0.0
	var closest_bodies: float = INF
	var _rigs: Array[FighterRig] = []
	var _seen: Dictionary = {}

	func watch(winner: FighterRig, loser: FighterRig, referee_rig: FighterRig) -> void:
		_rigs = [winner, loser, referee_rig]
		winner.skeleton.skeleton_updated.connect(_see.bind(winner, ["Bip R Hand", "Bip Head"]))
		loser.skeleton.skeleton_updated.connect(_see.bind(loser, ["Bip L Hand"]))
		referee_rig.skeleton.skeleton_updated.connect(
			_see.bind(referee_rig, ["Bip L Hand", "Bip R Hand", "Bip L Finger2", "Bip R Finger2"])
		)

	func unwatch() -> void:
		for rig: FighterRig in _rigs:
			for connection: Dictionary in rig.skeleton.skeleton_updated.get_connections():
				if (connection["callable"] as Callable).get_object() == self:
					rig.skeleton.skeleton_updated.disconnect(connection["callable"])

	func _see(rig: FighterRig, bones: Array) -> void:
		for bone: String in bones:
			_seen[[rig, bone]] = rig.get_bone_world_position(bone)

	func _at(rig: FighterRig, bone: String) -> Vector3:
		return _seen.get([rig, bone], Vector3.INF)

	func _palm(side: String) -> Vector3:
		return _at(_rigs[2], "Bip %s Hand" % side).lerp(
			_at(_rigs[2], "Bip %s Finger2" % side), WinnerHandRaise.PALM_ALONG_HAND
		)

	func take() -> void:
		var winner: FighterRig = _rigs[0]
		var referee_rig: FighterRig = _rigs[2]
		samples += 1
		var wrist: Vector3 = _at(winner, "Bip R Hand")
		lowest_wrist_above_head = minf(lowest_wrist_above_head, wrist.y - _at(winner, "Bip Head").y)
		widest_winner_grip = maxf(widest_winner_grip, wrist.distance_to(_palm("L")))
		widest_loser_grip = maxf(
			widest_loser_grip, _at(_rigs[1], "Bip L Hand").distance_to(_palm("R"))
		)
		closest_bodies = minf(
			closest_bodies,
			winner.get_pelvis_world_position().distance_to(referee_rig.get_pelvis_world_position())
		)
