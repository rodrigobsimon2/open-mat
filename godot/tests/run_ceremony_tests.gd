extends SceneTree
## Post-bout ceremony (BoutCeremony), corners (CornerTeam),
## referee outfit, sparse crowd and the broadcast scoreboard.
## See AGENTS.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_outfit_parts()
	_test_celebration_choice()
	_test_post_bout_rest()
	_test_aside_spot()
	_test_cinematic_lens()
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


func _test_presence() -> void:
	var arena: GrapplingArena = _make_arena()
	await _wait(2)
	var referee: Referee = arena.get_node("Referee") as Referee
	var tripo_uniform: bool = false
	var roster_mesh: bool = false
	for node: Node in referee.rig.find_children("*", "MeshInstance3D", true, false):
		var mesh_name: String = (node as MeshInstance3D).mesh.resource_name
		tripo_uniform = tripo_uniform or str(node.get_meta(CafCharacter.EXTRA_META, "")).ends_with("/referees/ufc-bjj-1.glb")
		roster_mesh = roster_mesh or mesh_name.begins_with("fighter_001")
	_expect(
		tripo_uniform and not roster_mesh, "referee uses the Tripo uniform on the CAF rig"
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
		if ceremony.phase == BoutCeremony.Phase.CELEBRATE and ceremony.elapsed > 1.0:
			loser_top_while_celebrating = maxf(
				loser_top_while_celebrating, arena.fighter_b.get_head_world_position().y
			)
			winner_top_while_celebrating = maxf(
				winner_top_while_celebrating, arena.fighter_a.get_head_world_position().y
			)
		if ceremony.phase == BoutCeremony.Phase.DONE:
			break
	var expected: Array[int] = [
		BoutCeremony.Phase.STOPPAGE,
		BoutCeremony.Phase.SEPARATE,
		BoutCeremony.Phase.CELEBRATE,
		BoutCeremony.Phase.DONE,
	]
	_expect(phases == expected, "stoppage -> separate -> celebrate -> done (%s)" % str(phases))
	_expect(hud_hidden_after_tap, "submission graphic cleared once they separate")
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
	var relaxed_position: float = arena.fighter_a.current_position()
	await _wait(3)
	_expect(arena.fighter_a.current_clip() == PostBoutClips.HAPPY_IDLE_CLIP and arena.fighter_a.current_position() > relaxed_position, "winner waits in the Happy Idle after the celebration")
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
		_expect(phases[-1] == BoutCeremony.Phase.DONE, "ceremony completes (%s)" % str(phases))
		if draw:
			_expect(not BoutCeremony.Phase.CELEBRATE in phases, "nobody celebrates a draw")
		else:
			_expect(BoutCeremony.Phase.CELEBRATE in phases, "decision winner celebrates without a line-up")
			_expect(
				arena.ceremony.loser_clip == PostBoutClips.DECISION_LOSER_CLIP,
				"the other fighter plays JB100"
			)
		Engine.time_scale = 1.0
		arena.queue_free()
		await _wait(2)


func _test_post_bout_rest() -> void:
	## Operator 09/12/2026: after the bout a fighter sometimes sits on the mat
	## and gets up again; the winner waits in Happy Idle, the other in Idle.
	_expect(PostBoutRest.sit_chance(true, false) == 0.0 and PostBoutRest.sit_chance(false, false) > 0.0 and PostBoutRest.sit_chance(false, false) < 1.0, "only sometimes, and never the winner, sits on the mat")
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE)
	var rng: RandomNumberGenerator = RandomNumberGenerator.new()
	var winner: PostBoutRest = PostBoutRest.begin(rig, true, false, rng)
	_expect(rig.current_clip() == PostBoutClips.HAPPY_IDLE_CLIP, "the winner waits in Happy Idle")
	var rest: PostBoutRest = PostBoutRest.begin(rig, false, true, rng)
	_expect(rig.current_clip() == PostBoutClips.IDLE_CLIP and winner.step == PostBoutRest.Step.STANDING, "the other waits in Idle")
	var spot: Vector3 = rig.get_bip_world_position()
	rest.advance(PostBoutRest.SIT_DELAY_SEC + 0.1)
	_expect(rest.step == PostBoutRest.Step.SITTING_DOWN and rig.current_clip() == PostBoutRest.STAND_UP_CLIP and rig.anim_player.get_playing_speed() < 0.0, "he sits down by playing Standing Up backwards")
	_expect(Vector2(rig.get_bip_world_position().x - spot.x, rig.get_bip_world_position().z - spot.z).length() < 0.02, "sitting down starts where he stood")
	rig.anim_player.seek(0.0, true)
	rest.advance(0.0)
	_expect(rest.step == PostBoutRest.Step.SITTING and rig.current_clip() == PostBoutRest.SIT_CLIP, "he sits on the mat (Male Sitting Pose)")
	rig.advance_pose(0.0)
	_expect(rig.get_pelvis_world_position().y < 0.3, "seated on the floor (pelvis %.2f m)" % rig.get_pelvis_world_position().y)
	rest.advance(PostBoutRest.SIT_SECONDS.y + 0.1)
	_expect(rest.step == PostBoutRest.Step.GETTING_UP and rig.current_clip() == PostBoutRest.STAND_UP_CLIP, "he gets up (Standing Up)")
	rig.anim_player.seek(rig.anim_player.current_animation_length, true)
	rest.advance(0.0)
	_expect(rest.step == PostBoutRest.Step.STANDING and rig.current_clip() == PostBoutClips.IDLE_CLIP, "and waits in Idle again")
	rig.queue_free()
