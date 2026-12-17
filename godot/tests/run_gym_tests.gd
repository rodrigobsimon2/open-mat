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
	_test_partner_level()
	print("Godot gym tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _test_reps() -> void:
	var tick: float = 1.0 / 60.0
	var squat: GymReps = GymReps.new(GymReps.STICK, 2.0, 0.95)
	for frame: int in 120:
		squat.step(tick, {})
	_expect(squat.scores.is_empty() and is_equal_approx(squat.clip_position(), 0.95 * 2.0), "with the pad at rest nothing moves and nothing counts")
	_ride(squat, 1.0, 0.9)
	_expect(squat.scores.is_empty() and is_equal_approx(squat.clip_position(), fposmod(0.95 + 0.5, 1.0) * 2.0), "RS down takes him to the bottom of the squat")
	_ride(squat, 0.0, 0.9)
	_expect(squat.scores.size() == 1 and squat.scores[0] > 0.99, "RS back up is a repetition, full at a steady pace (%s)" % str(squat.scores))
	_ride(squat, 1.0, 0.2)
	_ride(squat, 0.0, 0.2)
	_expect(squat.scores.size() == 2 and squat.scores[1] < 0.5, "a rushed one is worth less (%s)" % str(squat.scores))
	var push: GymReps = GymReps.new(GymReps.TRIGGERS, 1.0, 0.5)
	_hold(push, {"r2": true}, 1.0)
	_expect(push.scores.is_empty() and is_zero_approx(push._phase), "R2 at the top does nothing: L2 goes down first")
	_hold(push, {"l2": true}, 1.0)
	_hold(push, {"r2": true}, 1.0)
	_expect(push.scores.size() == 1 and push.scores[0] > 0.6, "L2 then R2 is a push-up (%s)" % str(push.scores))
	var snatch: GymReps = GymReps.new(GymReps.BOTH, 1.0, 0.52)
	_hold(snatch, {"l2": true}, 1.0)
	_expect(not snatch._playing, "one trigger alone lifts nothing")
	_hold(snatch, {}, 0.1)
	while absf(snatch.marker - 0.5) > 0.03:
		snatch.step(tick, {})
	_hold(snatch, {"l2": true, "r2": true}, 1.1)
	_expect(snatch.scores.size() == 1 and snatch.scores[0] > 0.95, "both triggers on the mark are a full lift (%s)" % str(snatch.scores))
	var swing: GymReps = GymReps.new(GymReps.BEAT, 1.0, 0.5)
	_hold(swing, {}, 1.5)
	_expect(not swing._playing and swing.scores.is_empty(), "the kettlebell hangs until the first ✕")
	swing.step(tick, {"cross": true})
	_hold(swing, {}, 0.5 - tick)
	swing.step(tick, {"cross": true})  # at the top
	_hold(swing, {}, 0.6)
	_expect(swing.scores.size() == 1 and swing.scores[0] > 0.9 and swing._playing, "✕ at the top keeps the swing going (%s)" % str(swing.scores))
	_hold(swing, {}, 1.2)
	_expect(swing.scores.size() == 1 and not swing._playing, "with no ✕ the swing dies and counts nothing")
	while not squat.finished():
		_ride(squat, 1.0, 0.9)
		_ride(squat, 0.0, 0.9)
	_expect(squat.scores.size() == GymReps.REPS, "six repetitions end the exercise")


func _ride(reps: GymReps, to: float, sec: float) -> void:
	## Moves RS smoothly to `to` in `sec`.
	var from: float = reps.marker
	var frames: int = roundi(sec * 60.0)
	for frame: int in frames:
		reps.step(1.0 / 60.0, {"stick": lerpf(from, to, float(frame + 1) / frames)})


func _hold(reps: GymReps, pad: Dictionary, sec: float) -> void:
	for frame: int in roundi(sec * 60.0):
		reps.step(1.0 / 60.0, pad)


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
	## Operator 17/12/2026: "ele escolhe se vamos simular ou jogar", "assim que eu termino
	## ainda fica no dia".
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = SAVE
	session.profile_path = FIGHTER
	session.state.slots[1] = "weights"
	var week: int = session.state.week
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	current_scene = hub
	await process_frame
	_expect(CampPlay.pending(session.state) == 1, "the strength block can be played")
	hub.advance_or_fight()
	var choice: CareerCampChoiceModal = hub.modals[0] as CareerCampChoiceModal
	_expect(choice != null and session.state.week == week, "running the camp asks: play it or simulate it")
	choice.play_button.pressed.emit()
	var gym: GymSession = current_scene as GymSession
	_expect(gym != null and gym.exercises.is_empty(), "playing opens the gym, the exercises to be chosen there")
	if gym == null:
		return
	await process_frame
	await physics_frame
	for id: String in GymRoom.STATIONS:
		_expect(gym.room.way.contains(GymRoom.station(id)), "the place of %s is free floor" % id)
	_expect(gym.room.way.contains(GymRoom.START) and gym.near_exercise().is_empty() and gym.phase == "walk", "he starts on free floor, away from the exercises")
	gym._stroll.stand_on(GymRoom.station("squat"))
	gym._physics_process(0.016)
	_expect(gym.near_exercise() == "squat" and gym._stroll.prompt_text.contains("BACK SQUAT"), "at the rack the prompt names the squat")
	gym._confirmed()  # ✕
	_expect(gym.phase == "enter" and gym.rig.current_clip() == "MX_SQUAT_START" and gym._held != null and gym._stroll.hold, "✕ begins it: the way in, the barbell in his hands")
	_skip_clip(gym)
	_expect(gym.phase == "reps" and gym.rig.current_clip() == "MX_SQUAT" and gym.reps != null and gym.reps.kind == GymReps.STICK and gym._stroll.prompt_text.begins_with("RS"), "then the repetitions, with the squat's own command")
	gym.rig.advance_pose(0.0)
	gym._process(0.016)
	var palms: Vector3 = (GymSession.palm(gym.rig, "L") + GymSession.palm(gym.rig, "R")) * 0.5
	_expect(gym._held.global_position.distance_to(palms) < 0.02, "the barbell sits in his palms")
	_expect(gym.rig.hand_poses.held_pose == HandPoses.FIST_POSE and gym.rig.hand_poses.left.pose_id == HandPoses.FIST_POSE and _fist(gym.rig, "L") and _fist(gym.rig, "R"), "and both hands close on it with the original's fist")
	gym.work(0.0, {})
	var before: float = gym.rig.current_position()
	gym.work(1.0, {})
	_expect(is_equal_approx(gym.rig.current_position(), before) and gym.reps.scores.is_empty(), "the clip does not run by itself")
	while gym.phase == "reps":
		for depth: float in [0.5, 1.0, 0.5, 0.0]:
			gym.work(0.5, {"stick": depth})
	_expect(gym.phase == "leave" and float(gym.grades.get("squat", 0.0)) > 0.95, "six steady repetitions grade the squat (%s)" % str(gym.grades))
	_skip_clip(gym)
	_expect(gym.phase == "walk" and gym._held == null and not gym._stroll.hold and gym.near_exercise().is_empty(), "he puts the barbell down and walks on; the squat is done")
	_expect(gym.rig.hand_poses.held_pose == HandPoses.NO_POSE, "with his hands open again")
	for id: String in ["plank", "push_up"]:
		gym.begin(id)
		_skip_clip(gym)
		if id == "plank":
			_expect(gym.balance != null and gym.reps == null, "the plank is a hold")
			gym.balance.elapsed = GymBalance.HOLD_SEC
			gym.work(0.016, {})
		else:
			while gym.phase == "reps":
				for frame: int in 80:
					gym.work(1.0 / 60.0, {"l2": true})
				for frame: int in 80:
					gym.work(1.0 / 60.0, {"r2": true})
		_expect(gym.phase == "leave" and gym.grades.has(id), "%s ends and is graded" % id)
		_skip_clip(gym)
	_expect(current_scene == gym and gym.phase == "walk" and gym.near_exercise().is_empty(), "the three done, he stays loose in the gym: nothing cuts away")
	gym._physics_process(0.016)
	_expect(gym._stroll.prompt_text == GymSession.DOOR_PROMPT, "and the prompt is the door's")
	var expected: float = gym.grade()
	gym.finish()  # ✕ at the door
	var back: CareerHub = current_scene as CareerHub
	_expect(back != null and session.state.week == week + 1, "leaving runs the week: the day passes")
	_expect(back != null and not back.modals.is_empty() and back.modals[0] is CareerWeekSim, "and the week plays back as always")
	_expect(expected > 0.3 and is_equal_approx(float(session.state.training.get("strength", 0.0)), (1.0 + CareerTraining.PLAYED_BONUS * expected) * 2.0 / 3.0), "the played block paid its bonus (%s)" % str(session.state.training))
	current_scene.queue_free()
	await process_frame


func _fist(rig: FighterRig, side: String) -> bool:
	## The tip of the middle finger is nearer the wrist than its knuckle: the hand is shut.
	var wrist: Vector3 = rig.get_bone_world_position("Bip %s Hand" % side)
	return rig.get_bone_world_position("Bip %s Finger22" % side).distance_to(wrist) < rig.get_bone_world_position("Bip %s Finger2" % side).distance_to(wrist) + 0.04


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
		for post: VenueStaff.Post in room.staff.posts:
			# Operator 17/12/2026: "ninguem pode usar tenis ou estar de calça jeans".
			var look: HumanAppearance = HumanStaff.named(post.person)
			_expect(not HumanOutfits.exists(look.outfit), "%s: %s wears training clothes, barefoot" % [label, post.person])
		for row: Array in room.get("FURNITURE"):
			var at: Vector3 = row[1]
			_expect(absf(at.x) <= half.x and absf(at.z) <= half.y and VenueProps.SPEC.has(row[0]), "%s: %s stands inside the walls" % [label, row[0]])
			if at.y < 0.5:
				_expect(not room.way.contains(Vector2(at.x, at.z)), "%s: nobody walks through %s" % [label, row[0]])
			# Operator 17/12/2026: "no tatame só tem tatame e pessoas mesmo".
			if room is DojoRoom and at.y < 2.0:
				_expect(at.x > DojoRoom.MAT_EDGE_X, "DojoRoom: %s stands off the mats" % row[0])
		room.free()


func _test_dojo(block: String) -> void:
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = SAVE
	session.profile_path = FIGHTER
	session.state.slots[2] = block
	var week: int = session.state.week
	var wins: int = session.profile.wins + session.profile.losses
	var hub: CareerHub = CareerHub.create(session)
	root.add_child(hub)
	current_scene = hub
	await process_frame
	var dojo: DojoSession = DojoSession.start(session, 2, hub)
	var arena: GrapplingArena = current_scene as GrapplingArena
	await process_frame
	await physics_frame
	_expect(arena != null and arena.get_node_or_null("DojoRoom") != null and arena.get_node_or_null("Referee") == null and arena.get_node_or_null("Crowd") == null, "%s: the roll is in the academy, with nobody officiating" % block)
	_expect(arena.event_rules().venue == BoutRules.VENUE_ACADEMY and arena.bout != null and arena.ceremony == null, "%s: the academy's rules run the bout" % block)
	# Operator 17/12/2026: "deixe eu chegar até o parceiro de treino".
	var room: DojoRoom = arena.get_node("DojoRoom") as DojoRoom
	_expect(dojo.phase == "walk" and dojo.stroll != null and arena.fighter_a.mode == FighterRig.Mode.WALK, "%s: he comes in by the door, loose" % block)
	_expect(room.arena_way().contains(dojo.stroll.ground_point()) and dojo.stroll.ground_point().distance_to(dojo.stroll.target) > 3.0 and not dojo.stroll.at_target(), "%s: on free floor, away from the partner" % block)
	_expect(not dojo.stroll.way.contains(dojo.stroll.target) and not (arena.get_node("CanvasLayer") as CanvasLayer).visible, "%s: nobody walks through the partner, and no scoreboard shows on the way" % block)
	dojo.stroll.stand_on(dojo.stroll.target + Vector2(1.0, 0.0))
	_expect(dojo.stroll.at_target(), "%s: beside the partner the prompt shows" % block)
	dojo.meet()  # ✕
	_expect(arena.fighter_a.mode == FighterRig.Mode.GRAPPLE and dojo.stroll == null, "%s: ✕ there starts the training" % block)
	if block == "sparring":
		_expect(dojo.strip == null and dojo.phase == "train" and arena.state_machine.current_state == "NEUTRAL" and not dojo.over, "sparring starts on the feet")
		_expect((arena.get_node("FightSfx") as FightSfx).last_round_cue.is_empty(), "no bell rings in the academy")
		arena.bout._finish(1, "points")  # the clock ran out with the partner ahead
		for frame: int in 3:
			await physics_frame
		_expect(dojo.over and dojo.prompt.visible and is_equal_approx(dojo.grade(), DojoSession.ROLL_ON_POINTS), "lost on points, the roll is worth half (%s)" % str(arena.bout.result))
	else:
		_expect(dojo.phase == "choose" and dojo.strip != null and dojo.drill == "guard" and dojo.strip_name.text == "GUARD", "the drill is chosen on one strip, the planned one first")
		_expect(arena.state_machine.current_state == "GROUND_OPENGUARDCLINCH" and arena.blue_track == "B", "with the pair already in its position")
		for frame: int in DojoSession.POSED_FRAMES + 1:
			await physics_frame
		_expect(arena.process_mode == Node.PROCESS_MODE_DISABLED and not dojo.over, "the two wait for the choice")
		dojo.step_choice(-1)
		_expect(dojo.drill == "pass" and arena.blue_track == "A" and arena.process_mode == Node.PROCESS_MODE_INHERIT and dojo.strip_pips.done == 1, "◀ shows the passing drill, on top")
		dojo.step_choice(1)
		dojo.choose()  # ✕
		_expect(dojo.phase == "train" and dojo.strip == null and dojo.card != null and arena.round_cut != null, "✕ starts it: the one cut, and the card with the commands")
		_expect(arena.state_machine.current_state == "GROUND_OPENGUARDCLINCH" and arena.blue_track == "B", "the guard drill starts underneath")
		var cut: Tween = arena.round_cut_tween
		arena.bout_stats.completed(0, "sweep", "GROUND_OPENGUARDCLINCH")
		dojo._physics_process(0.016)
		_expect(dojo.reps == 1 and not dojo.over and dojo.card_pips.done == 1, "a sweep is a repetition")
		dojo._physics_process(DojoSession.RESTAGE_SEC + 0.1)
		_expect(arena.state_machine.current_state == "GROUND_OPENGUARDCLINCH" and dojo.moves_done() == 0, "then the position is set again")
		_expect(arena.round_cut_tween == cut, "with no black card (operator: 'não entre em tela preta dizendo rep 1/3')")
		arena.bout_stats.completed(1, "pass", "GROUND_OPENGUARD")
		dojo._physics_process(0.016)
		_expect(dojo.reps == 1, "the partner's moves do not count")
		dojo.left_sec = 0.01
		dojo._physics_process(0.016)
		_expect(dojo.over and is_equal_approx(dojo.grade(), 1.0 / DojoSession.DRILL_REPS), "the clock ends the drill with what he got done")
	var worth: float = 1.0 + CareerTraining.PLAYED_BONUS * dojo.grade()
	var back: CareerHub = dojo.finish() as CareerHub
	_expect(back != null and current_scene == back and session.state.week == week + 1, "%s: the session over, the week runs" % block)
	_expect(worth > 1.0, "%s: and the block was worth more than simulated (%.2f)" % [block, worth])
	_expect(session.profile.wins + session.profile.losses == wins, "%s: nothing goes to the record" % block)
	await process_frame
	back.queue_free()
	await process_frame


func _test_partner_level() -> void:
	## Operator 17/12/2026: the drill "tem que ter certa dificuldade mas não tão difícil".
	_expect(DojoSession.DRILL_PARTNER_EDGE < 0 and DojoSession.DRILL_PARTNER_EDGE >= -12, "the drill's partner is a little under the athlete")
	for id: String in CareerTraining.DRILLS:
		_expect(DojoSession.DRILL_STAGE.has(id) and not PracticeLessons.rows(PracticeLessons.TABLE[DojoSession.DRILL_STAGE[id][0]]).is_empty(), "%s has a position and commands to show" % id)


func _test_entry() -> void:
	## Operator 17/12/2026: "muitas escolhas... sistema bancário": one step plans a block.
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
	_expect(picker.options.size() == CareerCatalog.ACTIONS.size() + 1, "the block's modal lists the activities and nothing else")
	picker.options["sparring"].pressed.emit()
	_expect(session.state.slots[0] == "sparring" and hub.modals.is_empty() and current_scene == hub, "✕ plans the block and stays in the camp")
	session.state.slots[0] = "rest"
	_expect(CampPlay.pending(session.state) == -1, "a camp with nothing to play asks nothing")
	session.state.slots[3] = "weights"
	var gym: GymSession = CampPlay.next(session, hub) as GymSession
	_expect(gym != null and current_scene == gym, "playing the camp opens the first block's room")
	var week: int = session.state.week
	gym.finish()  # ○ with nothing done
	_expect(current_scene is CareerHub and session.state.week == week + 1 and is_equal_approx(float(session.state.training.get("strength", 0.0)), 1.0), "leaving with nothing done is the simulated block, and the week runs")
	current_scene.queue_free()
	await process_frame
