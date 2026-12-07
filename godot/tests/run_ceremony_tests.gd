extends SceneTree
## Post-bout ceremony (BoutCeremony, ReplayRecorder), corners (CornerTeam),
## referee outfit, sparse crowd and the broadcast scoreboard.
## See AGENTS.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"
const HeldRaiseSample = preload("res://tests/held_raise_sample.gd")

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
		RefereeOutfit.part_for_bone("Bip L UpperArm") == RefereeOutfit.Part.SHIRT, "upper arm: short sleeve"
	)
	_expect(RefereeOutfit.part_for_bone("Bip L Forearm") == RefereeOutfit.Part.SKIN, "forearm: skin")
	_expect(
		RefereeOutfit.part_for_bone("Bip R Calf") == RefereeOutfit.Part.TROUSERS, "calf: trousers, not shorts"
	)
	_expect(RefereeOutfit.part_for_bone("Bip R Foot") == RefereeOutfit.Part.SOCKS, "foot: socks")
	_expect(RefereeOutfit.part_for_bone("Bip Head") == RefereeOutfit.Part.SKIN, "head: skin")
	# Uniform of the original UFC referee (operator 30/11/2026): generic CAF
	# head in the polo, trousers, shoes and grey gloves of chara/501.
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Referee.TINT)
	var attached: int = RefereeOutfit.dress_uniform(rig)
	var uniform_meshes: int = 0
	var bound_to_body: bool = true
	for node: Node in rig.skeleton.get_children():
		if (
			node is MeshInstance3D
			and (node as MeshInstance3D).material_override == RefereeOutfit.uniform_material()
		):
			uniform_meshes += 1
			var skin: Skin = (node as MeshInstance3D).skin
			for bind: int in range(skin.get_bind_count()):
				if (
					String(skin.get_bind_name(bind)) == "Bip L Thigh"
					and skin.get_bind_bone(bind) != rig.skeleton.find_bone("Bip L Thigh")
				):
					bound_to_body = false
	_expect(
		attached > 0 and uniform_meshes == 2,
		"the referee wears the polo/trousers halves, no gloves (%d)" % uniform_meshes
	)
	var wrists: int = 0
	for node: Node in rig.skeleton.get_children():
		if str(node.get_meta(CafCharacter.EXTRA_META, "")) == RefereeOutfit.WRISTS_GLB:
			wrists += 1
	_expect(wrists == 1, "the skin ring closes the gap between forearm and hand")
	_expect(bound_to_body, "the uniform is re-bound to the rig's bones by name")
	var face_texels: Image = (load(RefereeOutfit.UNIFORM_COLOR) as Texture2D).get_image()
	_expect(
		face_texels.get_pixel(512, 120).v < 0.06, "no face in the uniform texture (masked to the clothing)"
	)
	rig.queue_free()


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
		back_to_wall, Vector2(5.0, 5.0), PostBoutClips.WALK_AWAY_CLIPS, PostBoutClips.WAIT_CLIPS[0], rng
	)
	_expect(cornered == "JB050_00_A", "no room to walk away: wait in place (%s)" % cornered)
	_expect(
		PostBoutSpots.clear_spot(Vector2(0.3, 0.0), Vector2.ZERO).is_equal_approx(
			Vector2(PostBoutSpots.STAND_CLEAR_M, 0.0)
		),
		"the winner gets up clear of the fighter on the ground"
	)
	_expect(
		PostBoutSpots.clear_spot(Vector2(2.0, 0.0), Vector2.ZERO).is_equal_approx(Vector2(2.0, 0.0)),
		"already clear: he gets up where he is"
	)


func _test_raise_weight() -> void:
	var window: Vector2 = Vector2(0.8, 3.6)
	_expect(is_zero_approx(WinnerHandRaise.raise_weight(0.5, window)), "arm down before the gesture")
	_expect(is_equal_approx(WinnerHandRaise.raise_weight(2.0, window), 1.0), "arm up during it")
	_expect(is_zero_approx(WinnerHandRaise.raise_weight(4.5, window)), "arm down after it")
	_expect(is_zero_approx(WinnerHandRaise.grip_weight(0.4, window)), "no grip before he reaches")
	_expect(
		is_equal_approx(WinnerHandRaise.grip_weight(0.8, window), 1.0), "wrist taken before the lift starts"
	)
	_expect(
		WinnerHandRaise.grip_weight(0.8, window) > WinnerHandRaise.raise_weight(0.8, window),
		"he grips first, then lifts"
	)
	_expect(is_zero_approx(WinnerHandRaise.grip_weight(4.5, window)), "wrist released at the end")


func _test_grip_geometry() -> void:
	# The winner's straight arm, leaning towards the referee (original spacing).
	var referee_shoulder: Vector3 = Vector3(0.19, 1.45, 0.0)
	var fighter_shoulder: Vector3 = Vector3(0.53, 1.45, 0.0)
	var point: Vector3 = WinnerHandRaise.raised_grip_point(referee_shoulder, fighter_shoulder, 0.53)
	_expect(is_equal_approx(point.distance_to(fighter_shoulder), 0.53), "the raised arm is straight")
	_expect(
		point.x < fighter_shoulder.x and point.x > referee_shoulder.x,
		"it leans towards the referee, not past him"
	)
	_expect(point.y > 1.85, "the wrist ends above the head (%.2f m)" % point.y)
	_expect(
		point.distance_to(referee_shoulder) < 0.53,
		"within the referee's reach (%.2f m)" % point.distance_to(referee_shoulder)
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
		shirt = (shirt or str(node.get_meta(CafCharacter.EXTRA_META, "")) == RefereeOutfit.UNIFORM_GLB)
		roster_mesh = roster_mesh or mesh_name.begins_with("fighter_001")
	_expect(
		shirt and not roster_mesh, "referee: generic CAF head (990) in the original referee's polo uniform"
	)
	var corners: CornerTeam = arena.get_node("Corners") as CornerTeam
	_expect(
		corners.red_members.size() == 3 and corners.blue_members.size() == 3, "three cornermen per fighter"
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
		crowd.fans.size() >= seats.size() * 0.5 and crowd.fans.size() < seats.size() and seats.size() <= 120,
		"occupied UFC BJJ seats (%d of %d seats)" % [crowd.fans.size(), seats.size()]
	)
	_expect(Crowd.BED_DB <= -30.0, "crowd bed kept low")
	var hud: ScoreboardHud = arena.scoreboard
	ArenaHud.refresh(arena)
	_expect(hud.red_name.text == arena.red_name.to_upper(), "red corner name on the left panel")
	_expect(hud.blue_name.text == arena.blue_name.to_upper(), "blue corner name on the right panel")
	_expect(hud.red_flag.texture != null and hud.blue_flag.texture != null, "country flags")
	_expect(hud.tag.text == LocalText.division(arena.weight_class), "weight class tag under the clock")
	_expect(hud.round_label.text == "R1" and ":" in hud.headline.text, "clock and round box")
	var prior_locale: String = TranslationServer.get_locale()
	TranslationServer.set_locale("pt_BR")
	arena.bout.phase = BoutDirector.Phase.REST
	arena.bout.time_left = 60.0
	hud.refresh(arena.bout)
	_expect(hud.headline.text == "1:00" and hud.phase_label.text == "Intervalo", "localized interval and clock have independent labels")
	_expect(not hud.headline.get_global_rect().intersects(hud.round_label.get_global_rect()), "round box leaves the full interval clock readable")
	TranslationServer.set_locale(prior_locale)
	_expect(
		ScoreboardHud.name_panel_rect(true).position.x < ScoreboardHud.name_panel_rect(false).position.x,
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
	ArenaBoutFlow.finish_submission(arena)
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
		if ceremony.hand_raise.holding() and ceremony.hand_raise.grip >= 0.99:
			held.take_open_grip(ceremony.hand_raise)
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
	_expect(phases == expected, "stoppage -> separate -> celebrate -> replay -> announce (%s)" % str(phases))
	_expect(hud_hidden_after_tap, "submission graphic cleared once they separate")
	# After the hand raise the winner celebrates arms up and the other walks off
	# (CeremonyFinale; before, both stood still once the arm came down).
	_expect(ceremony.celebration in CeremonyFinale.CHEER_CLIPS, "winner celebrates after the hand raise")
	_expect(
		ceremony.loser_clip == PostBoutClips.DECISION_LOSER_CLIP,
		"the loser walks off after the hand raise (%s)" % ceremony.loser_clip
	)
	_expect(
		loser_top_while_celebrating > 1.4,
		"the loser is standing while the winner celebrates (head %.2f m)" % loser_top_while_celebrating
	)
	_expect(is_equal_approx(BoutCeremony.stop_seconds(2.6), 2.6), "the tap plays to its end before the cut")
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
	var other_way: Vector3 = WinnerCamera.spot(Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, 1.0))
	_expect(
		other_way.z < 0.0, "the winner's camera stands on the side away from the referee (%s)" % other_way
	)
	_expect(
		PostBoutClips.without(PackedStringArray(["A", "B"]), "A") == PackedStringArray(["B"]),
		"the two fighters never draw the same clip"
	)
	_expect(
		ceremony.celebration != ceremony.loser_clip,
		"winner and loser play different clips (%s)" % ceremony.celebration
	)
	var beside: Vector3 = WinnerCamera.spot(Vector3.ZERO, Vector3(2.0, 0.0, 0.0), Vector3(1.0, 0.0, -1.0))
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
	_expect(ceremony.recorder.frozen and ceremony.recorder.finish_index >= 0, "finish kept for the replay")
	_expect(ceremony.announce_clip == RefereeGestures.ANNOUNCE_LEFT, "winner at the referee's left: JA408")
	_expect(held.open_samples > 30, "the referee holds both wrists before lifting")
	_expect(
		held.widest_open_grip < 0.08,
		"both wrists stay in the referee's palms before the lift (%.3f m)" % held.widest_open_grip
	)
	_expect(
		held.closest_body_gap >= 0.4,
		"held fighters stand clear of the referee's 40 cm cylinder (0x82d6bc68): %.2f m" % held.closest_body_gap
	)
	_expect(held.samples > 30, "the arm stays up for a while (%d frames)" % held.samples)
	_expect(
		held.lowest_wrist_above_head > 0.1,
		"the winner's wrist goes above his head (%.2f m)" % held.lowest_wrist_above_head
	)
	_expect(
		held.widest_winner_grip < 0.08,
		"the winner's wrist stays in the referee's palm (%.3f m)" % held.widest_winner_grip
	)
	# Regression (operator 29/11/2026: "o braço sobe todo torto"): the raised
	# arm goes up nearly straight over his own shoulder.
	_expect(
		held.most_bent_elbow_deg > 150.0,
		"the raised arm is nearly straight (elbow %.0f deg)" % held.most_bent_elbow_deg
	)
	# Original (operator's screenshot, 30/11/2026): straight, on the diagonal
	# towards the referee (45 deg off the vertical: ~0.37 m off the shoulder).
	_expect(
		held.widest_lean_m > 0.25 and held.widest_lean_m < 0.45,
		"the raised arm leans on the diagonal towards the referee (%.2f m off)" % held.widest_lean_m
	)
	_expect(
		held.widest_loser_grip < 0.08,
		"the loser's wrist stays in his other palm (%.3f m)" % held.widest_loser_grip
	)
	_expect(
		held.closest_bodies > 0.5,
		"referee and winner keep the original spacing, never inside each other (%.2f m)" % held.closest_bodies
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
				arena.ceremony.celebration in CeremonyFinale.CHEER_CLIPS,
				"decision winner celebrates arms up after the announcement"
			)
			_expect(
				phases.find(BoutCeremony.Phase.ANNOUNCE) < phases.find(BoutCeremony.Phase.DONE),
				"he celebrates once the result is announced (%s)" % str(phases)
			)
			_expect(
				arena.ceremony.loser_clip == PostBoutClips.DECISION_LOSER_CLIP,
				"the other fighter plays JB100"
			)
		Engine.time_scale = 1.0
		arena.queue_free()
		await _wait(2)
