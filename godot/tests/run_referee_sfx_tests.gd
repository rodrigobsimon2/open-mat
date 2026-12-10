extends SceneTree
## Referee positioning (0x82e808c0 candidates, sys/refd_ufc) and animation-driven
## fight SFX (YATR 0x33 -> 0x82cf25b0 table). Evidence: AGENTS.md.

const ARENA_SCENE: String = "res://arena/grappling_arena.tscn"

var _passed: int = 0
var _failed: int = 0
var _refd: Dictionary = {}


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_refd = JSON.parse_string(FileAccess.get_file_as_string(Referee.REFD_PATH)) as Dictionary
	_test_standing_candidates()
	_test_ground_candidates()
	_test_choose_rules()
	_test_record_lookup()
	_test_walk_directions()
	_test_due_indices()
	_test_sfx_catalog()
	_test_referee_library()
	_test_sfx_follows_clip()
	_test_gesture_rules()
	await _test_referee_in_arena()
	await _test_referee_stoppage_flow()
	await _test_referee_start_gesture_in_place()
	await _test_referee_stand_steps()
	print("Godot referee/SFX tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _ufc(code: String) -> Dictionary:
	return (_refd["ufc"] as Dictionary)[code] as Dictionary


func _test_standing_candidates() -> void:
	var a: Vector2 = Vector2(-0.5, 0.0)
	var b: Vector2 = Vector2(0.5, 0.0)
	var spots: Array[RefereePositioning.RefereeSpot] = RefereePositioning.candidates(
		a, b, _ufc("A00")
	)
	_expect(spots.size() == 10, "standing A00: 8 orbit + 2 side spots (got %d)" % spots.size())
	_expect(
		is_equal_approx(spots[0].position.distance_to(a), 2.8), "orbit spots 280 cm from fighter A"
	)
	_expect(is_equal_approx(spots[0].clearance, 0.8), "orbit clearance = field 3 (80 cm)")
	_expect(spots[0].position.x < a.x, "±158° around A lands behind A")
	_expect(spots[4].position.x > b.x, "±22° around B lands beyond B")
	var side: Vector2 = spots[8].position
	_expect(
		is_equal_approx(side.distance_to(Vector2.ZERO), 3.5), "side spot 350 cm from the midpoint"
	)
	_expect(absf(side.x) < 0.001, "side spot perpendicular to the fighters' axis")


func _test_ground_candidates() -> void:
	var spots: Array[RefereePositioning.RefereeSpot] = RefereePositioning.candidates(
		Vector2.ZERO, Vector2(0.6, 0.0), _ufc("C05")
	)
	_expect(spots.size() == 8, "ground C05 has no side spots (field 0 = 0)")
	_expect(is_equal_approx(spots[0].position.length(), 1.8), "guard orbit 180 cm")


func _test_choose_rules() -> void:
	var a: Vector2 = Vector2(-0.5, 0.0)
	var b: Vector2 = Vector2(0.5, 0.0)
	var spots: Array[RefereePositioning.RefereeSpot] = RefereePositioning.candidates(
		a, b, _ufc("A00")
	)
	var everywhere: Callable = func(_spot: Vector2) -> bool: return true
	var camera: Vector2 = Vector2(0.0, -8.0)
	var chosen: Vector2 = RefereePositioning.choose(
		spots, Vector2(0.0, 4.0), [a, b], camera, everywhere
	)
	_expect(chosen.is_equal_approx(Vector2(0.0, 3.5)), "nearest valid spot wins (%s)" % chosen)
	chosen = RefereePositioning.choose(spots, Vector2(0.0, -4.0), [a, b], camera, everywhere)
	_expect(chosen.y > 0.0, "spots between the camera and the fighters are avoided (%s)" % chosen)
	var nowhere: Callable = func(_spot: Vector2) -> bool: return false
	chosen = RefereePositioning.choose(spots, Vector2(1.0, 1.0), [a, b], camera, nowhere)
	_expect(chosen == Vector2(1.0, 1.0), "no valid spot keeps the current one")
	var tight: Array[RefereePositioning.RefereeSpot] = [
		RefereePositioning.RefereeSpot.new(Vector2(0.0, 0.5), 0.8)
	]
	chosen = RefereePositioning.choose(tight, Vector2(2.0, 2.0), [a, b], camera, everywhere)
	_expect(chosen == Vector2(2.0, 2.0), "spots inside a fighter's clearance are rejected")


func _test_record_lookup() -> void:
	var table: Dictionary = _refd["ufc"] as Dictionary
	var codes: Dictionary = _refd["state_codes"] as Dictionary
	_expect(
		RefereePositioning.record_for("GROUND_MOUNT", table, codes) == _ufc("I05"),
		"GROUND_MOUNT -> I05"
	)
	_expect(RefereePositioning.record_for("NEUTRAL", table, codes) == _ufc("A00"), "NEUTRAL -> A00")
	_expect(
		RefereePositioning.record_for("SUBMIT_UNKNOWN", table, codes) == _ufc("S00"),
		"unknown submission -> S00"
	)
	_expect(
		RefereePositioning.record_for("CLINCH_UNKNOWN", table, codes) == _ufc("B04"),
		"unknown clinch -> B04"
	)


func _test_walk_directions() -> void:
	_expect(RefereePositioning.walk_direction_index(Vector3(0, 0, 1)) == 0, "forward -> JA050_00")
	_expect(RefereePositioning.walk_direction_index(Vector3(-1, 0, 0)) == 2, "-X -> JA050_02")
	_expect(RefereePositioning.walk_direction_index(Vector3(0, 0, -1)) == 4, "back -> JA050_04")
	_expect(RefereePositioning.walk_direction_index(Vector3(1, 0, 0)) == 6, "+X -> JA050_06")
	_expect(RefereePositioning.walk_direction_index(Vector3(-1, 0, 1)) == 1, "diagonal -> JA050_01")


func _test_due_indices() -> void:
	var events: Array = [
		{"kind": 0x33, "frame": 0, "a": 0},
		{"kind": 0x33, "frame": 10, "a": 7},
		{"kind": 0x32, "frame": 10, "a": 1},
		{"kind": 0x33, "frame": 20, "a": 8},
	]
	_expect(
		FightSfx.due_indices(events, -1.0, 0.0) == PackedInt32Array([0]),
		"frame-0 sound fires at clip start"
	)
	_expect(
		FightSfx.due_indices(events, 0.0, 10.0) == PackedInt32Array([7]),
		"only kind 0x33, half-open window"
	)
	_expect(FightSfx.due_indices(events, 10.0, 19.9).is_empty(), "no repeat inside the same window")
	_expect(
		FightSfx.due_indices(events, 0.0, 30.0) == PackedInt32Array([7, 8]),
		"all events crossed in one tick"
	)
	# Low fight camera (29/11/2026): the referee fades near the lens and knows when he is in the shot.
	var faded: FighterRig = FighterRig.new()
	root.add_child(faded)
	faded.setup(Color.WHITE)
	var fading: int = CameraFade.apply(faded)
	_expect(fading > 0, "the character's materials are set to fade near the camera (%d)" % fading)
	var sample: MeshInstance3D = faded.find_children("*", "MeshInstance3D", true, false)[0] as MeshInstance3D
	var fade_material: BaseMaterial3D = sample.get_active_material(0) as BaseMaterial3D
	_expect(
		fade_material.distance_fade_mode == BaseMaterial3D.DISTANCE_FADE_PIXEL_DITHER
		and is_equal_approx(fade_material.distance_fade_min_distance, CameraFade.FULLY_HIDDEN_M)
		and is_equal_approx(fade_material.distance_fade_max_distance, CameraFade.FULLY_SHOWN_M),
		"it is gone below 1.5 m and whole from 2.6 m"
	)
	faded.free()
	_expect(RefereePositioning.blocks_camera(Vector2(0.0, 1.5), Vector2.ZERO, Vector2(0.0, 3.2)), "a spot between the camera and the fight is in the shot")
	_expect(not RefereePositioning.blocks_camera(Vector2(0.0, -1.5), Vector2.ZERO, Vector2(0.0, 3.2)), "a spot behind the fight is not")
	# Regression (29/11/2026): sounds loaded on first use froze frames mid-transition.
	var files: PackedStringArray = FightSfx.catalog_files(
		{"a": [["sfx/1.wav", "sfx/2.wav"]], "b": "sfx/1.wav", "c": 3, "d": "note"}
	)
	_expect(files == PackedStringArray(["sfx/1.wav", "sfx/2.wav"]), "catalog files are listed once each")
	var sfx: FightSfx = FightSfx.new()
	root.add_child(sfx)
	_expect(sfx._requested.size() == FightSfx.catalog_files(sfx._catalog).size() and sfx._requested.size() > 50, "every catalog sound is requested when the arena starts (%d)" % sfx._requested.size())
	var first: String = FightSfx.catalog_files(sfx._catalog)[0]
	_expect(sfx._stream(first) is AudioStream, "a requested sound is delivered")
	_expect(sfx._stream(first) == sfx._stream(first), "and kept for the next use")
	sfx.free()



func _test_sfx_catalog() -> void:
	var catalog: Dictionary = (
		JSON.parse_string(FileAccess.get_file_as_string(FightSfx.CATALOG_PATH)) as Dictionary
	)
	var table: Dictionary = catalog["yatr_sound"] as Dictionary
	_expect(table.size() == 29, "29 entries, as the table in 0x82cf25b0")
	var files: int = 0
	var missing: int = 0
	for record: Dictionary in table.values():
		for layer: Array in record["layers"]:
			for file: String in layer:
				files += 1
				if not (load(FightSfx.AUDIO_ROOT + file) is AudioStream):
					missing += 1
	_expect(files > 60 and missing == 0, "%d WAVs referenced, %d unloadable" % [files, missing])
	_expect(
		((table["7"] as Dictionary)["layers"] as Array).size() == 2,
		"index 7 (medium body impact) has 2 layers"
	)
	var round_sound: Dictionary = catalog.get("round_sound", {}) as Dictionary
	_expect(
		round_sound.has(FightSfx.ROUND_START_CUE) and round_sound.has(FightSfx.ROUND_END_CUE),
		"round start bell and round end horn exported from 0xdbc20dfe"
	)
	for cue: String in [FightSfx.ROUND_START_CUE, FightSfx.ROUND_END_CUE]:
		var cue_layers: Array = (round_sound[cue] as Dictionary)["layers"] as Array
		_expect(
			(
				not cue_layers.is_empty()
				and load(FightSfx.AUDIO_ROOT + String(cue_layers[0][0])) is AudioStream
			),
			"round cue %s WAV loads" % cue
		)


func _test_referee_library() -> void:
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Referee.TINT)
	ExtraMotion.install(rig, Referee.LIBRARY_PATH)
	_expect(
		rig.has_clip(Referee.IDLE_CLIP) and rig.has_clip(Referee.WATCH_CLIP),
		"idle and watch clips installed"
	)
	for index: int in range(8):
		_expect(
			rig.has_clip(Referee.WALK_CLIP_FORMAT % index), "walk direction %d installed" % index
		)
	var idle: Animation = rig.anim_player.get_animation(Referee.IDLE_CLIP)
	_expect(
		absf(idle.length - 170.0 / 60.0) < 0.02, "JA000 lasts 170 frames (%.3f s)" % idle.length
	)
	_expect(
		idle.get_track_count() >= 23, "0x2000 channel decoded: %d tracks" % idle.get_track_count()
	)
	rig.free()


func _test_sfx_follows_clip() -> void:
	## CE501_00_A has kind 0x33 at frames 12, 45 and 50 (all index 0, 2 layers).
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	rig.setup(Color.BLUE)
	var sfx: FightSfx = FightSfx.new()
	root.add_child(sfx)
	sfx.track(rig)
	rig.play_clip("CE501_00_A", false, 0.0)
	for _i: int in range(40):
		rig.advance_pose(1.0 / 60.0)
		sfx._physics_process(1.0 / 60.0)
	_expect(
		sfx.played_total == 2, "frame 12 starts both layers of index 0 (got %d)" % sfx.played_total
	)
	for _i: int in range(15):
		rig.advance_pose(1.0 / 60.0)
		sfx._physics_process(1.0 / 60.0)
	_expect(
		sfx.played_total == 6, "frames 45 and 50 add two more events (got %d)" % sfx.played_total
	)
	_check_soft_mix(sfx)
	rig.free()
	sfx.free()


func _check_soft_mix(sfx: FightSfx) -> void:
	## Operator 10/12/2026: the fight sounds were too loud and too shrill.
	var bus: int = AudioServer.get_bus_index(sfx._round_voice.bus)
	var soft: AudioEffectLowPassFilter = AudioServer.get_bus_effect(bus, 0) as AudioEffectLowPassFilter
	_expect(AudioServer.get_bus_volume_db(bus) <= -10.0, "the fight bus plays well under full scale")
	_expect(soft != null and soft.cutoff_hz <= 4000.0, "the fight bus takes off the top end")
	var voice: AudioStreamPlayer3D = sfx._listeners[0].voices[0]
	_expect(is_equal_approx(voice.volume_db, FightSfx.layer_gain_db(2)) and voice.pitch_scale < 1.0, "a two-layer hit splits its power and drops its pitch")
	_expect(FightSfx.layer_gain_db(1) == 0.0 and FightSfx.layer_gain_db(9) < -9.0, "more layers do not play louder")
	var cue: AudioStreamPlayer = AudioStreamPlayer.new()
	sfx.soften(cue)
	_expect(cue.bus == sfx._round_voice.bus, "the submission cue goes through the same bus")
	cue.free()


func _test_referee_in_arena() -> void:
	var arena: GrapplingArena = _make_arena()
	var referee: Referee = arena.get_node_or_null("Referee") as Referee
	_expect(
		referee != null and arena.get_node_or_null("FightSfx") != null,
		"MatchPresence installed referee and SFX"
	)
	if referee == null:
		arena.free()
		return
	for _i: int in range(240):
		await physics_frame
	var here: Vector2 = Vector2(referee.global_position.x, referee.global_position.z)
	var a: Vector3 = arena.fighter_a.get_bip_world_position()
	var b: Vector3 = arena.fighter_b.get_bip_world_position()
	_expect(Referee.inside_area(here), "referee stays inside the area (%s)" % here)
	_expect(
		here.distance_to(Vector2(a.x, a.z)) > 0.7 and here.distance_to(Vector2(b.x, b.z)) > 0.7,
		"referee keeps clear of both fighters"
	)
	_expect(
		referee.rig.current_clip().begins_with("JA0"),
		"referee plays an original JA clip (%s)" % referee.rig.current_clip()
	)
	arena.free()


func _test_gesture_rules() -> void:
	_expect(
		RefereeGestures.stoppage("S07", true, false) == PackedStringArray(["JA417_00_A"]),
		"spot found: every S code -> JA417 (type 15)"
	)
	_expect(
		RefereeGestures.stoppage("S26", false, false) == PackedStringArray(["JA416_00_A"]),
		"S26 without spot -> JA416 (type 12)"
	)
	_expect(
		(
			RefereeGestures.stoppage("S07", false, false)
			== PackedStringArray(["JA404_00_A", "JA410_00_A"])
		),
		"no spot -> JA404 then JA410 (type 11)"
	)
	_expect(
		RefereeGestures.stoppage("S07", false, true)[0] == "JA412_00_A",
		"from the watch crouch -> JA412"
	)
	_expect(
		RefereeGestures.stoppage("R07", true, false)[0] == "JA404_00_A",
		"non-S code is type 11 even with a spot"
	)


func _test_referee_stoppage_flow() -> void:
	var arena: GrapplingArena = _make_arena()
	arena.opponent_ai = false
	var referee: Referee = arena.get_node("Referee") as Referee
	_expect(
		(
			referee.rig.current_clip() == RefereeGestures.START
			and referee.phase == Referee.Phase.START
		),
		"bout opens with JA400"
	)
	for _i: int in range(150):
		await physics_frame
	_expect(referee.phase == Referee.Phase.FOLLOW, "after JA400 the referee follows the fight")
	arena.state_machine.current_state = "SUBMIT_LINEAR_TRIANGLECHOKE"
	arena.submission_by_red = true
	arena.winner_red = true
	arena.finish_method = "submission"
	arena.bout_finished = true
	var seen: Dictionary = {}
	for _i: int in range(900):
		await physics_frame
		seen[referee.rig.current_clip()] = true
	_expect(
		seen.has("JA417_00_A"), "submission stoppage gesture JA417 played (%s)" % str(seen.keys())
	)
	_expect(
		referee.phase == Referee.Phase.STAND,
		"after the stoppage the referee waits in STAND (got %d)" % referee.phase
	)
	arena.reset_bout()
	await physics_frame
	await physics_frame
	_expect(referee.phase == Referee.Phase.FOLLOW, "reset returns the referee to following")
	arena.free()


func _test_referee_start_gesture_in_place() -> void:
	# Regression (operator 28/11/2026): pushed out of the fighters during JA400,
	# he slid without a step. Start him right on a fighter: he must not move.
	var arena: GrapplingArena = _make_arena()
	arena.opponent_ai = false
	var referee: Referee = arena.get_node("Referee") as Referee
	await physics_frame
	var on_fighter: Vector2 = Referee._floor(arena.fighter_a.get_bip_world_position())
	referee.begin_start_at(on_fighter, Vector2(0.0, 1.0))
	_expect(
		(
			referee.phase == Referee.Phase.START
			and referee.rig.current_clip() == RefereeGestures.START
		),
		"begin_start_at plays JA400 in the START phase"
	)
	var moved: float = 0.0
	for _i: int in range(60):
		await physics_frame
		moved = maxf(moved, Referee._floor(referee.global_position).distance_to(on_fighter))
	_expect(is_zero_approx(moved), "no push while the start gesture plays (%.3f m)" % moved)
	referee.take_position()
	var spot: Vector2 = Referee._floor(referee.global_position)
	_expect(
		referee.phase == Referee.Phase.FOLLOW and referee.target.is_equal_approx(spot),
		"take_position: already on his spot, following"
	)
	_expect(
		spot.distance_to(on_fighter) > 0.7 and Referee.inside_area(spot),
		"take_position: clear of the fighters, inside the area (%s)" % spot
	)
	var facing: Vector2 = Referee._floor(referee.global_basis.z)
	_expect(
		facing.dot((referee.fighters_middle() - spot).normalized()) > 0.99,
		"take_position: facing the fighters"
	)
	arena.free()


func _test_referee_stand_steps() -> void:
	# Regression (operator 28/11/2026, "dizzy turkey"): in STAND he swapped the
	# walk clip every frame and walked for any small distance.
	var arena: GrapplingArena = _make_arena()
	arena.opponent_ai = false
	var referee: Referee = arena.get_node("Referee") as Referee
	await physics_frame
	var start: Vector2 = Vector2(-1.5, 3.0)
	referee.place(start, Vector2(0.0, -1.0))
	referee.stand_at(start + Vector2(Referee.START_WALK_M - 0.1, 0.0), Vector2(0.0, -1.0))
	for _i: int in range(30):
		await physics_frame
	_expect(
		Referee._floor(referee.global_position).is_equal_approx(start),
		"a move shorter than START_WALK_M is not worth a step"
	)
	_expect(referee.rig.current_clip() == Referee.IDLE_CLIP, "and he stays in the idle clip")
	var goal: Vector2 = start + Vector2(3.0, 0.0)
	referee.stand_at(goal, Vector2(0.0, -1.0))
	var walked: bool = false
	var lurch: float = 0.0
	var fastest: float = 0.0
	var previous: Vector2 = Referee._floor(referee.global_position)
	for _i: int in range(300):
		await physics_frame
		walked = walked or referee.walk.moving()
		var here: Vector2 = Referee._floor(referee.global_position)
		fastest = maxf(fastest, here.distance_to(previous) * 60.0)
		previous = here
		lurch = maxf(lurch, Referee._floor(referee.rig.get_bip_world_position()).distance_to(here))
	_expect(
		Referee._floor(referee.global_position).distance_to(goal) <= Referee.ARRIVE_M + 0.01,
		"a real move: he walks to the spot"
	)
	_expect(walked and not referee.walk.moving(), "he walks with the JA050 cycles and stops at the spot")
	_expect(referee.rig.current_clip() == Referee.IDLE_CLIP, "and ends in the idle clip")
	# Regression (operator 28-29/11/2026, "dizzy turkey"): the walk clips carry
	# their own travel; played as they are while the node was also moved, the
	# body ran 1.5 m ahead of him and snapped back every cycle.
	_expect(lurch < 0.3, "his body stays over his feet while walking (%.2f m off)" % lurch)
	_expect(fastest < 1.8 * Referee.WALK_PACE + 0.2, "walks at the cycle's own pace (%.2f m/s)" % fastest)
	arena.free()


func _make_arena() -> GrapplingArena:
	var packed: PackedScene = load(ARENA_SCENE) as PackedScene
	var arena: GrapplingArena = packed.instantiate() as GrapplingArena
	root.add_child(arena)
	return arena
