extends SceneTree
## The strength gym played instead of simulated (operator 16/12/2026: "uma dinâmica
## parecida com a 2K", "isso não deve ser uma trava e sim um treat"): the repetitions'
## grade, the plank, what a played block is worth and the session in its room.

const SAVE: String = "user://gym_tests_career.json"
const FIGHTER: String = "user://gym_tests_fighter.json"
const BLOCK: String = "weights:squat+swing+plank"

var _passed: int = 0
var _failed: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_reps()
	_test_balance()
	_test_block_worth()
	await _test_session()
	await _test_entry()
	_test_rooms()
	await _test_dojo("sparring")
	await _test_dojo("drill:guard")
	print("Godot gym tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_reps() -> void:
	var reps: GymReps = GymReps.new(2.0, 0.5)
	_expect(is_equal_approx(reps.release(1.0), 1.0) and is_zero_approx(reps.release(1.0)), "R2 let go at the top is a full repetition, scored once")
	reps.rep_done()
	_expect(is_zero_approx(reps.release(1.0 + GymReps.WINDOW_SEC)), "a whole window away is worth nothing")
	reps.rep_done()
	reps.rep_done()
	_expect(reps.scores.size() == 3 and is_zero_approx(reps.scores[2]) and is_equal_approx(reps.grade(), 1.0 / 3.0), "a repetition nobody released is missed")
	var wrap: GymReps = GymReps.new(2.0, 0.95)
	_expect(wrap.release(0.02) > 0.6, "a top at the end of the clip is still near its start")
	for rep: int in GymReps.REPS:
		_expect(not reps.finished() or rep >= GymReps.REPS - 3, "the exercise goes on until its repetitions are done")
		reps.release(1.0)
		reps.rep_done()
	_expect(reps.finished() and reps.scores.size() == GymReps.REPS, "eight repetitions end the exercise")


func _test_balance() -> void:
	var loose: GymBalance = GymBalance.new(3)
	var held: GymBalance = GymBalance.new(3)
	while not loose.finished():
		loose.step(1.0 / 60.0, 0.0)
		held.step(1.0 / 60.0, -signf(held.offset) if absf(held.offset) > 0.1 else 0.0)
	_expect(held.finished() and held.grade() > loose.grade() and held.grade() > 0.8, "LS against the sway keeps the plank (%.2f against %.2f)" % [held.grade(), loose.grade()])


func _test_block_worth() -> void:
	var state: CareerState = CareerState.new_career()
	var profile: CafProfile = CafProfile.new()
	_expect(CareerTraining.playable(BLOCK) and CareerTraining.playable("weights") and CareerTraining.playable("drill") and CareerTraining.playable("sparring") and not CareerTraining.playable("rest"), "strength, the drill and sparring can be played, chosen or not")
	_expect(CareerWeek.assign(state, 0, BLOCK) and is_equal_approx(CareerTraining.block_worth(state, 0), 1.0) and not CareerTraining.played(state, 0), "a block nobody played is worth what the simulation gives")
	_expect(is_equal_approx(CareerTraining.grade_block(state, 0, 1.0), 1.0 + CareerTraining.PLAYED_BONUS) and CareerTraining.played(state, 0), "a perfect session is worth the whole bonus")
	CareerWeek.assign(state, 0, "rest")
	_expect(not CareerTraining.played(state, 0), "another activity in the block drops the session played")
	CareerWeek.assign(state, 0, BLOCK)
	CareerTraining.grade_block(state, 0, 1.0)
	CareerWeek.run_week(state, profile)
	_expect(is_equal_approx(float(state.training["strength"]), 1.5 / 3.0) and state.session_grades.is_empty(), "the week pays the played block and forgets the grade")


func _test_session() -> void:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = SAVE
	session.profile_path = FIGHTER
	session.state.slots[1] = BLOCK
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	current_scene = hub
	await process_frame
	hub.switch_tab(1)
	(hub.tabs[1] as CareerTrainingTab).slot_buttons[1].pressed.emit()
	var picker: CareerActivityModal = hub.modals[0] as CareerActivityModal
	_expect(picker.options.has(CareerActivityModal.PLAY), "a playable block offers TRAIN NOW")
	picker.options[CareerActivityModal.PLAY].pressed.emit()
	var gym: GymSession = current_scene as GymSession
	_expect(gym != null and gym.exercises.is_empty(), "✕ on it opens the gym, the exercises to be chosen there")
	if gym == null:
		return
	await process_frame
	await physics_frame
	for id: String in GymRoom.STATIONS:
		_expect(gym.room.way.contains(GymRoom.station(id)), "the place of %s is free floor" % id)
	_expect(gym.room.way.contains(GymRoom.START) and gym.near_exercise().is_empty() and gym.phase == "walk", "he starts on free floor, away from the exercises")
	gym._stroll.stand_on(GymRoom.station("snatch"))
	_expect(gym.near_exercise() == "snatch", "an exercise the plan did not name can be done too")
	gym._stroll.stand_on(GymRoom.station("squat"))
	gym._physics_process(0.016)
	_expect(gym.near_exercise() == "squat" and gym._stroll.prompt_text.contains("BACK SQUAT"), "at the rack the prompt names the squat")
	gym._confirmed()  # ✕
	_expect(gym.phase == "enter" and gym.rig.current_clip() == "MX_SQUAT_START" and gym._held != null and gym._stroll.hold, "✕ begins it: the way in, the barbell in his hands")
	_skip_clip(gym)
	_expect(gym.phase == "reps" and gym.rig.current_clip() == "MX_SQUAT" and gym.reps != null, "then the repetitions")
	gym._physics_process(0.016)
	var hands: Vector3 = (gym.rig.get_bone_world_position("Bip L Hand") + gym.rig.get_bone_world_position("Bip R Hand")) * 0.5
	_expect(gym._held.global_position.distance_to(hands) < 0.02, "the barbell stays between his hands")
	for rep: int in GymReps.REPS:
		gym.rig.anim_player.seek(gym.reps.peak * gym.reps.length_sec, true)
		gym._physics_process(0.0)
		gym.release()
		gym.rig.anim_player.seek(0.0, true)
		gym._physics_process(0.0)
	_expect(gym.phase == "leave" and float(gym.grades.get("squat", 0.0)) > 0.95, "eight releases at the top grade the squat (%s)" % str(gym.grades))
	_skip_clip(gym)
	_expect(gym.phase == "walk" and gym._held == null and not gym._stroll.hold and gym.near_exercise().is_empty(), "he puts the barbell down and walks on; the squat is done")
	gym.begin("plank")
	_skip_clip(gym)
	_expect(gym.balance != null and gym.reps == null, "the plank is a hold")
	gym.balance.elapsed = GymBalance.HOLD_SEC
	gym._physics_process(0.016)
	_expect(gym.phase == "leave" and gym.grades.has("plank"), "the hold ends by the clock")
	_skip_clip(gym)
	var expected: float = (float(gym.grades["squat"]) + float(gym.grades["plank"])) / 3.0
	_expect(is_equal_approx(gym.grade(), expected), "an exercise left undone grades 0")
	gym.finish()  # ○ while walking
	_expect(current_scene is CareerHub and (current_scene as CareerHub).active_tab == 1, "the session over, he is back in the camp")
	_expect(is_equal_approx(CareerTraining.block_worth(session.state, 1), 1.0 + CareerTraining.PLAYED_BONUS * expected), "and the block keeps what the session was worth")
	_expect(session.state.slots[1] == "weights:squat+plank", "the block trains what he did in the gym (%s)" % session.state.slots[1])
	current_scene.queue_free()
	await process_frame


func _skip_clip(gym: GymSession) -> void:
	## Jumps the one-shot clip under way to its end.
	gym.rig.anim_player.seek(gym.rig.anim_player.get_animation(gym.rig.current_clip()).length, true)
	gym._physics_process(0.016)


func _test_rooms() -> void:
	## Every prop stands inside its room and the athlete starts on free floor.
	for room: TrainingRoom in [GymRoom.new(), DojoRoom.new()]:
		root.add_child(room)
		var half: Vector2 = room.get("HALF")
		var label: String = room.get_script().get_global_name()
		_expect(room.way.contains(room.get("START")), "%s: he starts on free floor" % label)
		_expect(room.staff != null and room.staff.posts.size() >= 4, "%s: people train around him" % label)
		for row: Array in room.get("FURNITURE"):
			var at: Vector3 = row[1]
			_expect(absf(at.x) <= half.x and absf(at.z) <= half.y and VenueProps.SPEC.has(row[0]), "%s: %s stands inside the walls" % [label, row[0]])
			if at.y < 0.5:
				_expect(not room.way.contains(Vector2(at.x, at.z)), "%s: nobody walks through %s" % [label, row[0]])
		room.free()


func _test_dojo(block: String) -> void:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = SAVE
	session.profile_path = FIGHTER
	session.state.slots[2] = block
	var wins: int = session.profile.wins + session.profile.losses
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	current_scene = hub
	await process_frame
	var dojo: DojoSession = DojoSession.start(hub, 2)
	var arena: GrapplingArena = current_scene as GrapplingArena
	await process_frame
	await physics_frame
	_expect(arena != null and arena.get_node_or_null("DojoRoom") != null and arena.get_node_or_null("Referee") == null and arena.get_node_or_null("Crowd") == null, "%s: the roll is in the academy, with nobody officiating" % block)
	_expect(arena.event_rules().venue == BoutRules.VENUE_ACADEMY and arena.bout != null and arena.ceremony == null, "%s: the academy's rules run the bout" % block)
	if block == "sparring":
		_expect(dojo.menu == null and dojo.drill.is_empty() and arena.state_machine.current_state == "NEUTRAL" and not dojo.over, "sparring starts on the feet")
		arena.bout._finish(1, "points")  # the clock ran out with the partner ahead
		for frame: int in 3:
			await physics_frame
		_expect(dojo.over and dojo.prompt.visible and is_equal_approx(dojo.grade(), DojoSession.ROLL_ON_POINTS), "lost on points, the roll is worth half (%s)" % str(arena.bout.result))
	else:
		_expect(dojo.menu != null and dojo.options.size() == CareerTraining.DRILLS.size() and dojo.options["guard"].has_focus(), "the drill is chosen in the academy, the planned one under the cursor")
		for frame: int in 5:
			await physics_frame
		_expect(arena.process_mode == Node.PROCESS_MODE_DISABLED and not dojo.over, "the two wait for the choice")
		dojo.options["pass"].pressed.emit()
		_expect(dojo.drill == "pass" and arena.state_machine.current_state == "GROUND_OPENGUARD" and arena.blue_track == "A" and arena.process_mode == Node.PROCESS_MODE_INHERIT, "another drill can be taken: passing starts on top")
		dojo.drill = "guard"
		dojo._stage()
		_expect(dojo.drill == "guard" and arena.state_machine.current_state == "GROUND_OPENGUARD" and arena.blue_track == "B", "the guard drill starts underneath in the open guard")
		arena.bout_stats.completed(0, "sweep", "GROUND_OPENGUARD")
		dojo._physics_process(0.016)
		_expect(dojo.reps == 1 and not dojo.over, "a sweep is a repetition")
		dojo._physics_process(DojoSession.RESTAGE_SEC + 0.1)
		_expect(arena.state_machine.current_state == "GROUND_OPENGUARD" and dojo.moves_done() == 0, "then the position is set again")
		arena.bout_stats.completed(1, "pass", "GROUND_OPENGUARD")
		dojo._physics_process(0.016)
		_expect(dojo.reps == 1, "the partner's moves do not count")
		dojo.left_sec = 0.01
		dojo._physics_process(0.016)
		_expect(dojo.over and is_equal_approx(dojo.grade(), 1.0 / DojoSession.DRILL_REPS), "the clock ends the drill with what he got done")
	var back: CareerHub = dojo.finish()
	_expect(back != null and current_scene == back and back.active_tab == 1, "%s: the session over, he is back in the camp" % block)
	_expect(is_equal_approx(CareerTraining.block_worth(session.state, 2), 1.0 + CareerTraining.PLAYED_BONUS * dojo.grade()), "%s: the block keeps what the session was worth" % block)
	_expect(session.profile.wins + session.profile.losses == wins and session.state.bouts.is_empty() if "bouts" in session.state else true, "%s: nothing goes to the record" % block)
	await process_frame
	back.queue_free()
	await process_frame


func _test_entry() -> void:
	## Operator 17/12/2026: "está simulando direto eu não encontro nada para acessar gym".
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = SAVE
	session.profile_path = FIGHTER
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	current_scene = hub
	await process_frame
	hub.switch_tab(1)
	(hub.tabs[1] as CareerTrainingTab).slot_buttons[0].pressed.emit()
	var picker: CareerActivityModal = hub.modals[0] as CareerActivityModal
	picker.options["sparring"].pressed.emit()
	_expect(picker.options.keys() == [CareerActivityModal.PLAY, CareerActivityModal.SIMULATE] and picker.options[CareerActivityModal.PLAY].has_focus(), "sparring asks: play it or simulate it, the academy first")
	picker.options[CareerActivityModal.SIMULATE].pressed.emit()
	_expect(session.state.slots[0] == "sparring" and hub.modals.is_empty() and current_scene == hub, "simulating plans the block and stays in the camp")
	(hub.tabs[1] as CareerTrainingTab).slot_buttons[1].pressed.emit()
	picker = hub.modals[0] as CareerActivityModal
	picker.options["weights"].pressed.emit()
	_expect(picker.options.keys()[0] == CareerActivityModal.PLAY and picker.options.has("squat"), "strength offers the gym before the list of exercises")
	picker.options[CareerActivityModal.PLAY].pressed.emit()
	_expect(current_scene is GymSession and session.state.slots[1] == "weights", "✕ on it plans the block and opens the gym")
	(current_scene as GymSession).finish()
	_expect(current_scene is CareerHub and session.state.slots[1] == "weights" and CareerTraining.played(session.state, 1), "leaving with nothing done keeps the plain block")
	current_scene.queue_free()
	await process_frame
