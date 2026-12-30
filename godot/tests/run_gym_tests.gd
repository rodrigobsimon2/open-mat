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
	await _test_walks_away()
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
	## Operator 17/12/2026: "o usuário fica congelado nos movimentos" -> rhythm, as in 2K.
	var idle: GymReps = GymReps.new(GymReps.TRIGGER, 1.5, 0.5)
	var before: float = idle.clip_position()
	idle.step(0.5, {})
	_expect(idle.clip_position() > before, "the body moves with nobody touching the pad")
	for tick: int in 2000:
		idle.step(0.01, {})
	_expect(idle.finished() and is_zero_approx(idle.grade()), "repetitions nobody timed end the exercise with nothing")
	_expect(idle.scores.is_empty() and idle.attempts == GymReps.ATTEMPTS, "a repetition with no command fills no mark: the commands are what counts")
	for row: Array in [[GymReps.STICK, {"stick": 1.0}], [GymReps.TRIGGER, {"r2": true}], [GymReps.BOTH, {"l2": true, "r2": true}], [GymReps.CROSS, {"cross": true}]]:
		var good: GymReps = GymReps.new(row[0], 2.0, 0.5)
		while not good.finished():
			good.step(0.01, row[1] if absf(good.clip_position() - 1.0) < 0.02 else {})
		_expect(good.grade() > 0.95, "%s on the mark is a full repetition (%.2f)" % [row[0], good.grade()])
	var early: GymReps = GymReps.new(GymReps.CROSS, 2.0, 0.5)
	early.step(0.01, {"cross": true})
	_expect(early.marks == PackedInt32Array([-1]) and not early.flash_hit, "early input shows a miss immediately")
	_expect(is_zero_approx(early.score_at(0.73)) and early.score_at(0.85) > 0.0, "two-second rep has a tighter timing window")
	early.step(0.01, {})
	for tick: int in 99:
		early.step(0.01, {"cross": true})  # at the peak too, but the repetition was spent
	early.step(1.1, {})
	_expect(early.scores.is_empty() and early.attempts == 1 and not early.flash_hit and is_equal_approx(early.pace(), GymReps.MISS_PACE), "one press a repetition: out of the zone it is the miss, and the next goes slower")
	var half: GymReps = GymReps.new(GymReps.BOTH, 2.0, 0.5)
	half.step(1.0, {"l2": true})
	half.step(1.1, {"l2": true})
	_expect(half.scores.is_empty() and half.attempts == 1, "one trigger alone is not the snatch's command")
	_expect(is_equal_approx(GymReps.new(GymReps.STICK, 2.0, 0.5).score_at(1.0), 1.0) and is_zero_approx(GymReps.new(GymReps.STICK, 2.0, 0.5).score_at(0.2)), "the grade is how near the peak")
	# Operator 18/12/2026 (third batch): "tem que contabilizar execuções boas e execuções
	# ruins para os comandos valerem de fato".
	var mixed: GymReps = GymReps.new(GymReps.CROSS, 2.0, 0.5)
	var rep: int = 0
	while not mixed.finished():
		var on_mark: bool = absf(mixed.clip_position() - 1.0) < 0.02 and mixed.attempts == rep
		mixed.step(0.01, {"cross": true} if on_mark and rep % 3 != 2 else {})
		rep = mixed.attempts if not on_mark else rep
	_expect(mixed.scores.size() == GymReps.REPS and Array(mixed.marks).count(-1) >= 2 and Array(mixed.marks).count(1) == GymReps.REPS, "good and bad repetitions are both kept, in order: %s" % str(mixed.marks))
	_expect(mixed.grade() < 0.8, "a miss costs grade: six on the mark with %d misses is %.2f" % [Array(mixed.marks).count(-1), mixed.grade()])
	var pips: TrainingPips = TrainingPips.new()
	pips.show_marks(mixed.marks)
	_expect(pips.done == mixed.marks.size() and pips.marks == mixed.marks, "the marks over the bar are those, good and bad")
	pips.free()
	var plank: GymBalance = GymBalance.new(3)
	while not plank.finished():
		plank.step(1.0 / 60.0, 0.0)
	_expect(plank.marks.size() == int(GymBalance.HOLD_SEC / GymBalance.MARK_SEC) and Array(plank.marks).has(-1), "the plank is read in stretches, good or bad: %s" % str(plank.marks))
	for id: String in CareerTraining.EXERCISES:
		var command: String = CareerTraining.EXERCISES[id][5]
		_expect(command.is_empty() or GymSession.COMMAND_PROMPTS.has(command), "%s has a prompt for its command" % id)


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
	_expect(root.get_node_or_null("CampLoading") != null and current_scene == hub, "playing shows LOADING before the room is built (no frozen cut)")
	_expect(root.gui_get_focus_owner() == null, "nothing keeps the focus under the loading cover")
	for frame: int in 3:
		await process_frame
	var gym: GymSession = current_scene as GymSession
	_expect(gym != null and gym.exercises.is_empty(), "playing opens the gym, the exercises to be chosen there")
	if gym == null:
		return
	await process_frame
	await physics_frame
	for id: String in GymRoom.STATIONS:
		_expect(gym.room.way.contains(GymRoom.station(id)), "the place of %s is free floor" % id)
	_expect(gym.room.way.contains(GymRoom.START) and gym.near_exercise().is_empty() and gym.phase == "walk", "he starts on free floor, away from the exercises")
	_expect(gym._stroll.entering() and gym.room.inside.has_point(Vector2(gym._stroll.camera.global_position.x, gym._stroll.camera.global_position.z)), "the camera starts inside the room, in front of him (no black screen)")
	gym._stroll._swing = 0.0
	gym._stroll._finish(gym._stroll.skipped)  # ○ walking
	gym._physics_process(0.016)
	_expect(current_scene == gym and gym.phase == "walk" and not gym._stroll._done, "○ while walking does nothing")
	# Operator 18/12/2026: "kettlebells afundando no chão".
	for id: String in GymRoom.RESTS:
		var lying: Transform3D = (gym.room.weights[id] as Node3D).global_transform
		var ground: float = gym.room.way.floor_y(Vector2(lying.origin.x, lying.origin.z))
		var under: float = GymGrip.lowest(lying, GymRoom.RESTS[id][0] == "kettlebell") - ground
		_expect(absf(under) < 0.005, "the weight of %s lies on its floor, platform included (%.1f cm off)" % [id, under * 100.0])
	_expect(gym.room.way.floor_y(GymRoom.station("high_pull")) > 0.04, "he stands on the lifting platform, not inside it")
	var bar: Node3D = gym.room.weights["squat"]
	var rest: Transform3D = bar.global_transform
	_expect(bar.global_position.distance_to(Vector3(GymRoom.station("squat").x, bar.global_position.y, GymRoom.station("squat").y)) < 0.4 and gym.room.get_node_or_null("GymSession") == null, "the squat's barbell lies at its place, not across the room")
	gym._stroll.stand_on(GymRoom.station("squat") + Vector2(0.0, 0.8))
	gym._physics_process(0.016)
	_expect(gym.near_exercise() == "squat" and gym._stroll.prompt_text.contains("BACK SQUAT"), "by the bar the prompt names the squat")
	gym._confirmed()  # ✕
	_expect(gym.phase == "approach" and gym._stroll.hold, "✕ begins it: he walks to his place himself")
	for tick: int in 240:
		if gym.phase != "approach":
			break
		gym._physics_process(1.0 / 60.0)
	_expect(gym.phase == "enter" and gym.rig.current_clip() == "MX_SQUAT_START" and gym._stroll.ground_point().distance_to(GymRoom.station("squat")) < 0.05, "at his place, facing the mirror, the way in")
	_expect(gym.weight == bar and bar.global_transform.is_equal_approx(rest) and is_zero_approx(gym.lifted), "the barbell is still on the floor")
	_skip_clip(gym)
	_expect(gym.phase == "reps" and gym.rig.current_clip() == "MX_SQUAT" and gym.reps != null and gym.reps.kind == GymReps.STICK and gym._stroll.prompt_text.begins_with("RS"), "then the repetitions, with the squat's own command")
	for tick: int in 40:
		gym._physics_process(1.0 / 60.0)
		gym._stroll._physics_process(1.0 / 60.0)
	gym._process(0.016)
	var pose: Transform3D = bar.global_transform
	_expect(is_equal_approx(gym.lifted, 1.0) and GymGrip.gap(gym.rig, pose, false) < 0.01 and GymGrip.sink(gym.rig, pose, false) <= 0.001, "the barbell is in his palms and out of his body (gap %.3f, in %.3f)" % [GymGrip.gap(gym.rig, pose, false), GymGrip.sink(gym.rig, pose, false)])
	_expect(gym.rig.hand_poses.held_pose == HandPoses.FIST_POSE, "and both hands close on it with the original's fist")
	var standing: float = gym.rig.get_bone_world_position("Bip Pelvis").y
	gym.reps._time = gym.reps.peak * gym.reps.length_sec
	gym._physics_process(1.0 / 60.0)
	gym._stroll._physics_process(1.0 / 60.0)
	_expect(gym.rig.anim_player.speed_scale > 0.5 and gym.rig.get_bone_world_position("Bip Pelvis").y < standing - 0.3, "the repetition runs by itself and the body moves with it: he is never still (pelvis %.2f -> %.2f)" % [standing, gym.rig.get_bone_world_position("Bip Pelvis").y])
	while gym.phase == "reps":
		var at: float = gym.reps.clip_position() / gym.reps.length_sec
		gym.work(1.0 / 60.0, {"stick": 1.0} if absf(at - gym.reps.peak) < 0.01 else {})
	_expect(gym.phase == "leave" and gym.rig.current_clip() == "MX_SQUAT_END" and float(gym.grades.get("squat", 0.0)) > 0.9, "six repetitions on the mark grade the squat (%s)" % str(gym.grades))
	_skip_clip(gym)
	_expect(gym.phase == "reaction" and gym.rig.current_clip() == "MX_FIST_PUMP" and gym.weight == null, "fist pump after putting down the weight")
	_skip_clip(gym)
	_expect(gym.phase == "walk" and gym.weight == null and not gym._stroll.hold and gym.near_exercise().is_empty(), "he puts the barbell down and walks on; the squat is done")
	_expect(bar.global_transform.is_equal_approx(rest) and gym.rig.hand_poses.held_pose == HandPoses.NO_POSE, "the barbell is back where it lay, his hands open")
	# ○ during an exercise: its own way out, and what was done counts.
	_begin(gym, "swing")
	_skip_clip(gym)
	gym.work(gym.reps.length_sec * 0.5, {})
	gym.work(0.01, {"cross": true})
	_expect(gym.reps.scores.size() == 1 and gym.reps.flash_hit and gym.hud.bar.flash == 1, "✕ on the mark counts at once and the bar shows it")
	gym._stroll._finish(gym._stroll.arrived)  # the same ✕ reaches the walk
	_expect(gym.phase == "reps" and gym.reps.scores.size() == 1 and not gym._stroll._done, "✕ in the swing is its command: the exercise does not begin again")
	gym.work(gym.reps.length_sec * 0.6, {})
	for tick: int in 300:
		gym._physics_process(1.0 / 60.0)
		gym._stroll._physics_process(1.0 / 60.0)
		gym._process(0.016)
		if gym.phase != "reps":
			break
	var bell_gap: float = GymGrip.gap(gym.rig, gym.weight.global_transform, true)
	_expect(gym.holds_bell() and bell_gap < 0.03 and GymGrip.palm(gym.rig, "L").distance_to(GymGrip.palm(gym.rig, "R")) < 0.2, "both fists are on the kettlebell's handle in the swing (gap %.3f)" % bell_gap)
	gym._grip.restore()
	var arms: float = absf(GymGrip.arm_reach(gym.rig, "L") - GymGrip.arm_reach(gym.rig, "R"))
	_expect(arms < 0.005, "hundreds of frames of holding leave both arms their length (%.3f m apart)" % arms)
	gym._stroll._finish(gym._stroll.skipped)  # ○
	_expect(gym.phase == "leave" and gym.rig.current_clip() == "MX_SWING_END" and gym.grades.has("swing") and float(gym.grades["swing"]) < 0.5, "○ stops the swing with its end clip, one repetition of six done (%s)" % str(gym.grades))
	_skip_clip(gym)
	_expect(gym.phase == "reaction" and gym.rig.current_clip() == "MX_DISAPPOINTED", "unfinished repetitions play disappointment")
	gym.drop()
	# Operator 18/12/2026 (third batch): "coloque a hud de mini quests nos gyms também",
	# "eu não vi o do plank disponivel".
	# Fourth batch: "não precisa falar onde todos os exercícios estão na hud de miniquests,
	# só passar por cima deles já avisa".
	var lines: Array = gym.board.shown().map(func(quest: ArenaQuests.Quest) -> String: return quest.text)
	_expect(lines == [LocalText.label("LEAVE THE GYM")] and gym.board.place_of(gym.board.shown()[0]).is_equal_approx(GymRoom.DOOR), "the board only shows the way out: %s" % str(lines))
	_expect(gym.board.current().act == gym.leave, "with ▶ to leave from anywhere (operator 30/12/2026)")
	var plank_at: Vector2 = GymRoom.station("plank")
	_expect(gym.room.way.walks_to(GymRoom.START, plank_at, 0.5), "he can walk from the door to the plank's mat")
	gym._stroll.stand_on(plank_at + Vector2(0.4, 0.3))
	gym._physics_process(1.0 / 60.0)
	_expect(gym.near_exercise() == "plank" and gym._stroll.prompt_text.contains(LocalText.label("PLANK")) and gym.board.visible, "at the plank's mat the prompt is the plank's, the board up")
	_begin(gym, "plank")
	gym._physics_process(1.0 / 60.0)
	_expect(not gym.board.visible, "the board is gone while he trains")
	gym._stroll._finish(gym._stroll.skipped)  # ○ on the way in
	_expect(gym.phase == "leave" and not gym.grades.has("plank"), "stopped before doing anything, the plank is still his to do")
	_skip_clip(gym)
	_begin(gym, "plank")
	_skip_clip(gym)
	_expect(gym.balance != null and gym.reps == null and is_equal_approx(gym.rig.anim_player.speed_scale, 1.0), "the plank is a hold, the clip playing")
	gym.balance.elapsed = GymBalance.HOLD_SEC
	gym.work(0.016, {})
	_expect(gym.phase == "leave" and gym.grades.has("plank"), "the plank ends and is graded")
	_skip_clip(gym)
	_skip_clip(gym)
	_expect(current_scene == gym and gym.phase == "walk" and gym.near_exercise().is_empty(), "the three done, he stays loose in the gym: nothing cuts away")
	gym._physics_process(0.016)
	_expect(gym._stroll.prompt_text == GymSession.DOOR_PROMPT, "and the prompt is the door's")
	var expected: float = gym.grade()
	gym.finish()  # ✕ at the door, without the loading cover
	var back: CareerHub = current_scene as CareerHub
	# Operator 18/12/2026: "tem que voltar pro career menu [...] daí eu escolho se vou pro
	# outro gym ou simulo".
	_expect(back != null and back.active_tab == 1 and back.modals.is_empty() and session.state.week == week, "leaving goes back to the camp's tab, the week not run")
	_expect(CareerTraining.played(session.state, 1) and CampPlay.pending(session.state) == -1, "the block is played, and there is no other to play")
	(back.tabs[1] as CareerTrainingTab).slot_buttons[1].pressed.emit()
	_expect(back.modals.is_empty(), "a played block is not planned again")
	session.state.slots[3] = "sparring"
	back.advance_or_fight()
	var again: CareerCampChoiceModal = back.modals[0] as CareerCampChoiceModal
	_expect(again != null and again.simulate_button.text == LocalText.label("Simulate the rest"), "with another block to play, □ asks again: play it or simulate the rest")
	again.simulate_button.pressed.emit()
	_expect(session.state.week == week + 1 and not back.modals.is_empty() and back.modals[0] is CareerWeekSim, "simulating the rest runs the week, played back as always")
	_expect(expected > 0.3 and session.state.training.size() >= 2, "the played block trained what he did there (%s)" % str(session.state.training))
	current_scene.queue_free()
	await process_frame
	_test_grips()
	_test_weight_motion()


func _begin(gym: GymSession, id: String) -> void:
	## ✕ by an exercise, and the walk to its place.
	gym.begin(id)
	for tick: int in 600:
		if gym.phase != "approach":
			return
		gym._physics_process(1.0 / 60.0)


func _test_grips() -> void:
	## Operator 17/12/2026: "não tá pegando no kettlebell direito, as barras estão
	## atravessando a perna do personagem", "muitos atravessamentos e gaps".
	var rig: FighterRig = FighterRig.new()
	root.add_child(rig)
	var profile: CafProfile = CafProfile.new()
	rig.setup(Color.BLACK, profile.character(), profile.appearance())
	MixamoMotion.install(rig)
	var grip: GymGrip = GymGrip.new()
	for id: String in GymRoom.RESTS:
		var bell: bool = GymRoom.RESTS[id][0] == "kettlebell"
		var base: String = str(CareerTraining.EXERCISES[id][2])
		var gap: float = 0.0
		var sink: float = 0.0
		var low: float = 9.0
		var wrung: float = 0.0
		var folded: float = 0.0
		for clip: String in [base + "_START", base, base + "_END"]:
			_expect(rig.has_clip(clip), "%s exists" % clip)
			var length: float = rig.anim_player.get_animation(clip).length
			var times: Array = GymSession.GRAB_SEC[id]
			var from: float = float(times[0]) + GymSession.EASE_SEC if clip.ends_with("_START") else 0.0
			var to: float = float(times[1]) - GymSession.EASE_SEC if clip.ends_with("_END") else length
			for step: int in 12 if to > from else 0:
				rig.pose_clip_at(clip, false, lerpf(from, to, step / 12.0))
				var pose: Transform3D = GymSession.hold(rig, grip, Transform3D.IDENTITY, bell, 1.0, 1.0)
				low = minf(low, GymGrip.lowest(pose, bell))
				wrung = maxf(wrung, _wrist_bend(rig))
				if clip == "MX_SWING":
					folded = maxf(folded, _elbow_bend(rig))
				gap = maxf(gap, GymGrip.gap(rig, pose, bell))
				sink = maxf(sink, GymGrip.sink(rig, pose, bell))
				grip.restore()
		_expect(folded < 0.6, "%s: the swing's straight arms stay straight, not folded to the chest (elbow %.0f degrees)" % [id, rad_to_deg(folded)])
		_expect(gap <= 0.015 and sink <= 0.002, "%s: the palms on the weight and the weight out of the body (gap %.1f cm, in %.1f cm)" % [id, gap * 100.0, sink * 100.0])
		_expect(low >= -0.001, "%s: held, the weight never goes under the floor (lowest %.1f cm)" % [id, low * 100.0])
		_expect(wrung < 1.75, "%s: no wrist is wrung onto the weight (%.0f degrees at most)" % [id, rad_to_deg(wrung)])
		var jump: Vector3 = GymGrip.root_at(rig, base + "_START", rig.anim_player.get_animation(base + "_START").length) - GymGrip.root_at(rig, base, 0.0)
		rig.pose_clip_at(base, false, 0.0)
		var seen: Vector3 = rig.get_bone_world_position("Bip Pelvis") - rig.global_position
		_expect(GymGrip.root_at(rig, base, 0.0).distance_to(seen) < 0.01, "%s: the pelvis read from the clip is where the rig puts it (so no jump of %.0f cm between clips)" % [id, Vector2(jump.x, jump.z).length() * 100.0])
	rig.free()


func _elbow_bend(rig: FighterRig) -> float:
	## The larger angle between an upper arm and its forearm, radians (0 = straight).
	var worst: float = 0.0
	for side: String in GymGrip.ARM_CHAINS:
		var elbow: Vector3 = rig.get_bone_world_position("Bip %s Forearm" % side)
		worst = maxf(worst, (elbow - rig.get_bone_world_position("Bip %s UpperArm" % side)).angle_to(rig.get_bone_world_position("Bip %s Hand" % side) - elbow))
	return worst


func _wrist_bend(rig: FighterRig) -> float:
	## The larger angle between a forearm and its hand, radians (0 = straight).
	var worst: float = 0.0
	for side: String in GymGrip.ARM_CHAINS:
		var wrist: Vector3 = rig.get_bone_world_position("Bip %s Hand" % side)
		var forearm: Vector3 = wrist - rig.get_bone_world_position("Bip %s Forearm" % side)
		worst = maxf(worst, forearm.angle_to(rig.get_bone_world_position("Bip %s Finger2" % side) - wrist))
	return worst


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
	_expect(room.arena_way().contains(dojo.stroll.ground_point()) and dojo.stroll.ground_point().distance_to(dojo._partner_at) > 3.0 and not dojo.near_partner(), "%s: on free floor, away from the partner" % block)
	_expect(not dojo.stroll.way.contains(dojo._partner_at) and not (arena.get_node("CanvasLayer") as CanvasLayer).visible, "%s: nobody walks through the partner, and no scoreboard shows on the way" % block)
	dojo._physics_process(0.016)
	_expect(dojo.stroll.prompt_text == DojoSession.DOOR_PROMPT, "%s: away from him the prompt is the door's" % block)
	dojo.stroll.stand_on(dojo._partner_at + Vector2(1.0, 0.0))
	_expect(dojo.near_partner(), "%s: beside the partner" % block)
	_expect(dojo._room_inside.has_point(Vector2(dojo.stroll.camera.global_position.x, dojo.stroll.camera.global_position.z)), "%s: the camera is inside the academy" % block)
	dojo.stroll._swing = 0.0
	dojo._physics_process(0.016)
	_expect(dojo.stroll.prompt_text == (DojoSession.ROLL_PROMPT if block == "sparring" else DojoSession.PARTNER_PROMPT), "%s: beside him the prompt is to train" % block)
	var met: Vector2 = dojo.stroll.ground_point()
	_expect(dojo.board.shown().size() == 2 and dojo.board.shown()[1].act == dojo.leave, "%s: the board trains or leaves on ▶ (operator 30/12/2026)" % block)
	_expect(dojo.board.go(), "%s: ▶ on the first line is the ✕ beside the partner" % block)
	if block == "sparring":
		# Operator 18/12/2026: "é só roll mesmo não tenho que escolher nada lá, são 2 rolls".
		_expect(dojo.panel == null and dojo.phase == "train" and dojo.stroll == null and arena.fighter_a.mode == FighterRig.Mode.GRAPPLE, "✕ beside the partner rolls at once, nothing to choose")
		_expect(arena.state_machine.current_state == "NEUTRAL" and not dojo.over, "sparring starts on the feet")
		_expect((arena.get_node("FightSfx") as FightSfx).last_round_cue.is_empty(), "no bell rings in the academy")
		arena.bout._finish(1, "points")  # the clock ran out with the partner ahead
		for frame: int in 3:
			await physics_frame
		_expect(dojo.phase == "over" and dojo.result != null and not dojo.over and dojo.roll_grades.size() == 1, "the first roll ends on its card, the block not over")
		dojo.carry_on()  # ✕
		_expect(dojo.phase == "train" and dojo.result == null and arena.bout.phase != BoutDirector.Phase.OVER and arena.state_machine.current_state == "NEUTRAL", "✕ starts the second roll")
		arena.bout._finish(0, "points")
		for frame: int in 3:
			await physics_frame
		_expect(dojo.over and is_equal_approx(dojo.grade(), (DojoSession.ROLL_ON_POINTS + DojoSession.ROLL_WON) / DojoSession.ROLLS), "two rolls, and the block is worth their mean (%.2f)" % dojo.grade())
	else:
		# Operator 18/12/2026: "tá congelando nas escolhas", "abrir uma hud lateral".
		_expect(dojo.phase == "choose" and dojo.panel != null and dojo.panel.chosen == "guard", "✕ opens the side panel on the planned drill")
		_expect(dojo.stroll != null and dojo.stroll.hold and arena.fighter_a.mode == FighterRig.Mode.WALK and arena.state_machine.current_state == "NEUTRAL", "with nobody posed behind it: he waits where he stood")
		for frame: int in 6:
			await physics_frame
		_expect(arena.process_mode == Node.PROCESS_MODE_INHERIT and dojo.process_mode == Node.PROCESS_MODE_INHERIT and dojo.layer < 10, "nothing is frozen, and the session pauses under the pause menu")
		dojo.notification(Node.NOTIFICATION_PAUSED)
		_expect(not dojo.visible, "the panel is gone while the game is paused")
		dojo.notification(Node.NOTIFICATION_UNPAUSED)
		_expect(dojo.visible, "and back with the game")
		_expect(DojoChoicePanel.drills().size() == CareerTraining.DRILLS.size(), "the panel lists the six drills, by category")
		# Fourth batch: "ajuste para parecer menu e sub menu, tipo como é na learn to play".
		_expect(dojo.panel.group() == 2, "it opens on the category of the planned drill")
		dojo.panel.step(-1)
		_expect(dojo.panel.chosen == "escape", "↑ ↓ go round the drills of the category open")
		dojo.panel.switch_group(1)
		_expect(dojo.panel.chosen == "takedown" and dojo.panel.group() == 0, "▶ is the next category, on its first drill")
		dojo.panel.switch_group(-1)
		var titles: Array = dojo.panel.find_children("*", "Label", true, false).filter(func(label: Label) -> bool: return label.text == LocalText.label("GUARD") or label.text == LocalText.label("TAKEDOWNS"))
		_expect(dojo.panel.chosen == "guard" and titles.size() == 1, "◀ comes back, and only the open category.s drills are listed")
		dojo.back_to_the_room()  # ○
		_expect(dojo.phase == "walk" and dojo.panel == null and not dojo.stroll.hold and dojo.stroll.ground_point().is_equal_approx(met), "○ closes it and he walks on from where he stood")
		_expect(dojo.stroll.way.contains(dojo.stroll.ground_point()), "on free floor, not inside the partner")
		dojo._physics_process(0.016)
		dojo.meet()
		dojo.begin()  # ✕
		_expect(dojo.phase == "train" and dojo.panel == null and dojo.card != null and arena.round_cut != null, "✕ starts it: the one cut, and the card with the commands")
		_expect(arena.state_machine.current_state == "GROUND_OPENGUARDCLINCH" and arena.blue_track == "B", "the guard drill starts underneath")
		# Operator 20/12/2026: "o tempo é corrido e tem contagem de pontos no drill tecnico, fora que o CPU ataca".
		var thinking: int = arena.opponent._think_left
		for _tick: int in range(600):
			arena.opponent.tick(1.0 / 60.0)
		_expect(arena.practice and arena.opponent.defend_only and arena.opponent._think_left == thinking and arena.opponent.holding_frames == 0, "a drill has no bout clock and no score, and the partner starts nothing")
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
	# Operator 17/12/2026: the ✕ CONTINUE sat over the scoreboard, "totalmente aleatorio".
	_expect(dojo.phase == "over" and dojo.result != null and not (arena.get_node("CanvasLayer") as CanvasLayer).visible and dojo.card == null, "%s: the end is its own card, the scoreboard gone" % block)
	var worth: float = 1.0 + CareerTraining.PLAYED_BONUS * dojo.grade()
	dojo.carry_on()  # ✕
	_expect(dojo.phase == "walk" and dojo.trained and dojo.stroll != null and current_scene == arena, "%s: then he is loose in the academy" % block)
	_expect(dojo.stroll.way.contains(dojo.stroll.ground_point()) and dojo.stroll.ground_point().distance_to(dojo._partner_at) > 0.9, "%s: on free floor, out of the partner (operator: 'fico dentro do outro personagem preso')" % block)
	dojo.stroll.stand_on(dojo._partner_at + Vector2(1.0, 0.0))
	dojo._physics_process(0.016)
	_expect(dojo.stroll.prompt_text == DojoSession.DOOR_PROMPT and CareerTraining.played(session.state, 2), "%s: only the door is left, the block already graded" % block)
	var back: CareerHub = dojo.finish() as CareerHub
	_expect(back != null and current_scene == back and session.state.week == week and is_equal_approx(CareerTraining.block_worth(session.state, 2), worth), "%s: the session over, he is back in the camp with the block's worth kept" % block)
	_expect(worth > 1.0, "%s: and the block was worth more than simulated (%.2f)" % [block, worth])
	_expect(session.profile.wins + session.profile.losses == wins, "%s: nothing goes to the record" % block)
	await process_frame
	back.queue_free()
	await process_frame


func _test_partner_level() -> void:
	## Operator 17/12/2026: the drill "tem que ter certa dificuldade mas não tão difícil".
	_expect(DojoSession.DRILL_PARTNER_EDGE < 0 and DojoSession.DRILL_PARTNER_EDGE >= -12, "the drill's partner is a little under the athlete")
	for id: String in CareerTraining.DRILLS:
		_expect(DojoSession.DRILL_STAGE.has(id) and not PracticeLessons.rows(PracticeLessons.named(DojoSession.DRILL_STAGE[id][0])).is_empty(), "%s has a position and commands to show" % id)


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
	gym.finish()  # the door with nothing done
	(current_scene as CareerHub).advance_or_fight()
	_expect(current_scene is CareerHub and session.state.week == week + 1 and is_equal_approx(float(session.state.training.get("strength", 0.0)), 1.0), "leaving with nothing done is the simulated block, and □ runs the week")
	current_scene.queue_free()
	await process_frame


func _test_walks_away() -> void:
	## Operator 18/12/2026 (fourth batch): "quando acabou tudo, fiquei preso na barra num
	## quadrado invisivel". After each weighted exercise he is on floor he can leave, a
	## small step at a time in every direction, and the door is reachable.
	var session: CareerSession = CareerSession.start_new(CafProfile.new())
	session.save_path = SAVE
	session.profile_path = FIGHTER
	var gym: GymSession = GymSession.new()
	gym.session = session
	root.add_child(gym)
	await process_frame
	await physics_frame
	gym._stroll._swing = 0.0
	_test_fourth_batch(gym)
	for id: String in GymRoom.RESTS:
		gym.grades.clear()
		gym._stroll.stand_on(GymRoom.station(id) + Vector2(0.0, 0.8))
		_begin(gym, id)
		_skip_clip(gym)
		for tick: int in 120:  # the high pull has no clip in: he bends to the bell
			if gym.phase == "reps":
				break
			gym._physics_process(1.0 / 60.0)
		while gym.phase == "reps":  # every repetition on the mark, as played
			var share: float = gym.reps.clip_position() / gym.reps.length_sec
			var hit: bool = absf(share - gym.reps.peak) < 0.02
			gym.work(1.0 / 60.0, {"stick": 1.0, "l2": true, "r2": true, "cross": true} if hit else {})
		_skip_clip(gym)
		_expect(gym.phase == "reaction" and gym.rig.current_clip() == "MX_FIST_PUMP", id + " successful reaction")
		_skip_clip(gym)
		for tick: int in 60:
			gym._physics_process(1.0 / 60.0)
		var at: Vector2 = gym._stroll.ground_point()
		var free: int = 0
		for way_out: Vector2 in [Vector2.UP, Vector2.DOWN, Vector2.LEFT, Vector2.RIGHT]:
			var spot: Vector2 = at
			for tick: int in 60:
				spot = gym.room.way.step(spot, spot + way_out * 0.026)
			free += int(spot.distance_to(at) > 0.5)
		_expect(gym.phase == "walk" and free >= 3 and at.distance_to(GymRoom.station(id)) < 0.05, "after the %s he is back at his place and walks away (%d of 4 ways open, %.2f m from his place)" % [id, free, at.distance_to(GymRoom.station(id))])
	gym.queue_free()
	await process_frame


func _test_fourth_batch(gym: GymSession) -> void:
	## Operator 18/12/2026, fourth batch: the footprint he can leave, the pause the gym
	## did not have, six marks, and people who do more than one thing.
	var bar: Rect2 = Rect2()
	for rect: Rect2 in gym.room.way.blocked:
		if rect.has_point(GymRoom.station("snatch") + Vector2(0.0, -0.18)):
			bar = rect
	var spot: Vector2 = bar.get_center() + Vector2(0.3, 0.01)
	_expect(bar.has_area() and not gym.room.way.contains(spot), "the snatch's bar blocks its strip of floor")
	for tick: int in 20:
		spot = gym.room.way.step(spot, spot + Vector2(0.0, 0.026))
	_expect(gym.room.way.contains(spot), "standing inside a footprint, he walks out of it")
	var outside: Vector2 = bar.get_center() + Vector2(0.3, 0.3)
	_expect(gym.room.way.step(outside, outside + Vector2(0.0, -0.25)).y > bar.end.y, "and from outside nobody walks into it")
	var menu: PauseMenu = gym.get_node_or_null("PauseMenu") as PauseMenu
	_expect(menu != null and not menu.buttons[PauseMenu.MOVES].visible and menu.buttons[PauseMenu.LEAVE].text == LocalText.label("LEAVE THE GYM"), "the gym has a pause menu: resume and the way out, no moves")
	var start: InputEventJoypadButton = InputEventJoypadButton.new()
	start.button_index = JOY_BUTTON_START
	start.pressed = true
	menu._unhandled_input(start)
	_expect(paused and menu.opened, "OPTIONS pauses the gym")
	menu.close()
	var reps: GymReps = GymReps.new(GymReps.TRIGGER, 1.5, 0.5)
	reps.step(0.75, {})
	reps.step(0.01, {"r2": true})
	reps.step(1.6, {})
	reps.step(1.6, {})
	gym.hud.show_reps(reps)
	_expect(gym.hud.rep_pips.total == GymReps.REPS + 1 and gym.hud.rep_pips.marks == PackedInt32Array([1, -1]), "both outcomes remain visible, six hits still required")
	gym.hud.show_done(0)
	var routines: Array = gym.room.find_children("*", "StaffRoutine", false, false)
	_expect(routines.size() == GymRoom.ROUTINES.size(), "the people of the gym have routines")
	for node: StaffRoutine in routines:
		var home: Vector3 = node.rig.position
		var seen: Dictionary = {}
		var far: float = 0.0
		for tick: int in 90 * 30:
			node.advance(1.0 / 30.0)
			node.rig.advance_pose(1.0 / 30.0)
			seen[node.rig.current_clip()] = true
			far = maxf(far, node.rig.position.distance_to(home))
		_expect(seen.size() >= 4 and node.steps.size() >= 6 and far < 1.3, "%s goes through his routine in 90 s near his place (%s, %.2f m)" % [node.rig.name, str(seen.keys()), far])


func _test_weight_motion() -> void:
	var rig := preload("res://tools/measure_gym_grip.gd").athlete(root)
	var grip := GymGrip.new()
	for id: String in GymRoom.RESTS:
		var clip: String = CareerTraining.EXERCISES[id][2]
		var bell: bool = GymRoom.RESTS[id][0] == "kettlebell"
		var last := {}
		var peak := 0.0
		var gap := 0.0
		for frame in int(rig.anim_player.get_animation(clip).length * 60.0):
			rig.pose_clip_at(clip, false, frame / 60.0)
			var pose := GymSession.hold(rig, grip, Transform3D.IDENTITY, bell, 1.0, 1.0)
			gap = maxf(gap, GymGrip.gap(rig, pose, bell))
			for chain: Array in GymGrip.ARM_CHAINS.values():
				for bone: String in chain:
					var index := rig.skeleton.find_bone(bone)
					var rotation := rig.skeleton.get_bone_global_pose(index).basis.get_rotation_quaternion()
					if last.has(index):
						peak = maxf(peak, rad_to_deg((last[index] as Quaternion).angle_to(rotation)))
					last[index] = rotation
			grip.restore()
		_expect(peak < (10.0 if bell else 16.0), "%s peak arm rotation %.1f degrees/frame" % [id, peak])
		_expect(gap < 0.015, "%s maximum palm gap %.3f m" % [id, gap])
	rig.free()
