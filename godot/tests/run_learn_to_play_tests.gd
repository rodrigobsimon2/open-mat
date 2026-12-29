extends SceneTree
## Learn to Play (operator 28/12/2026): every lesson done on the pad the way its card says, three
## times, and what happens when it goes wrong; the little pad's gestures; the saved progress.
## Run with: ./tools/godot_test run_learn_to_play_tests

const HOLDS: Dictionary = {
	"L1": "grapple_major_mod", "L2": "grapple_takedown_mod", "R1": "grapple_r1_mod"
}
const PRESSES: Dictionary = {
	"R3": "grapple_submission", "○": "grapple_escape", "R2": "grapple_block"
}
const FRAME: float = 1.0 / 60.0

var _arena: GrapplingArena
var _coach: PracticeCoach
var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_table()
	_test_pad_gestures()
	_arena = (
		(load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	)
	root.add_child(_arena)
	await process_frame  # a press counts as new only inside a running frame
	_arena.set_physics_process(false)
	_coach = PracticeCoach.new()
	_coach.arena = _arena
	_coach.save_path = ""
	_arena.add_child(_coach)
	_coach.set_physics_process(false)
	_test_browser()
	_test_every_move_on_the_pad()
	_test_three_repetitions()
	_test_another_move_goes_back()
	_test_walking_lessons()
	_test_double_leg()
	_test_defense()
	_test_submission_rules()
	_test_cut()
	_test_own_moves_in_free_practice()
	_arena.free()
	print("Godot Learn to Play tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


## Without an arena --------------------------------------------------------


func _test_table() -> void:
	var ids: Dictionary = {}
	var group: int = 0
	for lesson: Dictionary in PracticeLessons.TABLE:
		_expect(not ids.has(lesson["id"]), "%s is there once" % lesson["id"])
		ids[lesson["id"]] = true
		_expect(
			int(lesson["group"]) in [group, group + 1],
			"%s: the concepts follow one another" % lesson["id"]
		)
		group = int(lesson["group"])
		_expect(
			not str(lesson.get("idea", "")).is_empty(), "%s says what it is about" % lesson["id"]
		)
		_expect(
			(
				lesson.has("goal")
				or lesson.has("rule")
				or lesson.has("defense")
				or lesson["id"] == PracticeLessons.FREE
			),
			"%s can be done" % lesson["id"]
		)
		for row: Dictionary in PracticeLessons.rows(lesson):
			_expect(row["keys"] != "", "%s: a command for '%s'" % [lesson["id"], row["do"]])
		_check_texts(lesson)
	_expect(group == PracticeLessons.GROUPS.size() - 1, "every concept has a lesson")


func _check_texts(lesson: Dictionary) -> void:
	## The words say no button (the card draws the one of the pad in use) and exist in Portuguese.
	var texts: Array = (
		[lesson["title"], lesson["idea"]]
		+ (lesson["steps"] as Array).map(func(step: Dictionary) -> String: return step["do"])
	)
	TranslationServer.set_locale("pt_BR")
	for text: String in texts:
		_expect(
			LocalText.message(text) != text or text in ["Kimura", "Kani basami", "Double leg"],
			"'%s' is translated" % text
		)
		for token: String in ["R1", "R2", "R3", "L1", "L2", "L3"]:
			_expect(
				token not in text and token not in LocalText.message(text),
				"'%s' names no button" % text
			)
	TranslationServer.set_locale("en")


func _test_pad_gestures() -> void:
	var shot: Dictionary = PadDemo.parse("L2 + RS ↑")
	_expect(
		(
			shot["held"] == PackedStringArray(["L2"])
			and shot["act"] == "RS"
			and shot["way"] == Vector2.UP
		),
		"what is held, then the flick"
	)
	_expect(PadDemo.parse("L3 / ○")["act"] == "○", "of two ways, the simpler button")
	_expect(PadDemo.parse("R2 + RS")["way"] == Vector2.ZERO, "a push with no side of its own")
	_expect(
		PadDemo.says("L1 + RS ↓") == "Hold L1, then flick RS down",
		"in words: %s" % PadDemo.says("L1 + RS ↓")
	)
	_expect(
		(
			PadDemo.says("R2") == "Hold R2"
			and PadDemo.says("LS") == "Move LS"
			and PadDemo.says("R3") == "Press R3"
		),
		"held, moved and pressed"
	)
	_expect(
		(
			PadDemo.share(0.0, PadDemo.ACT) == 0.0
			and PadDemo.share(1.0, PadDemo.ACT) == 1.0
			and PadDemo.share(2.0, PadDemo.ACT) == 0.0
		),
		"the gesture comes and goes"
	)
	var demo: PadDemo = PadDemo.new()
	demo.show_inputs(PackedStringArray(["LS", "L2 + RS ↑"]))
	_expect(demo.playing() == "LS", "the first command plays first")
	demo.clock = PadDemo.LOOP_SEC * 1.5
	_expect(demo.playing() == "L2 + RS ↑", "then the second")
	demo.free()
	var card: PracticeCard = PracticeCard.new()
	card._said = "R3"
	card.notification(Node.NOTIFICATION_TRANSLATION_CHANGED)
	_expect(card._said == "", "the sentence under the pad is written again in the new language")
	card.free()
	for style: String in PadDemo.PADS:
		for file: String in [
			"base",
			"buttons",
			PadDemo.PADS[style]["sticks"],
			PadDemo.PADS[style]["L1"][0],
			PadDemo.PADS[style]["L2"][0]
		]:
			_expect(
				ResourceLoader.exists("%s%s/%s.svg" % [PadDemo.DIR, style, file]),
				"%s of the %s pad is there" % [file, style]
			)


## On the mat ---------------------------------------------------------------


func _pad(button: JoyButton) -> void:
	var event: InputEventJoypadButton = InputEventJoypadButton.new()
	event.pressed = true
	event.button_index = button
	_coach._unhandled_input(event)


func _press(action: String, pressed: bool) -> void:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = pressed
	Input.parse_input_event(event)
	Input.flush_buffered_events()


func _do(keys: String) -> void:
	## The gesture of the card, on the pad.
	var gesture: Dictionary = PadDemo.parse(keys)
	for held: String in gesture["held"]:
		_press(HOLDS[held], true)
	if gesture["act"] == "RS":
		_arena.stick_gesture.armed = true
		ArenaControls.flick_move(_arena, gesture["way"])
	else:
		_press(PRESSES[gesture["act"]], true)
		ArenaControls.poll(_arena, FRAME)
		_press(PRESSES[gesture["act"]], false)
		ArenaControls.poll(_arena, FRAME)
	for held: String in gesture["held"]:
		_press(HOLDS[held], false)


func _settle() -> void:
	## Plays what is under way to its end and lets the coach look.
	var guard: int = 0
	while _arena.standing_entry.active() and guard < 200:
		guard += 1
		_arena.fighter_b.advance_pose(FRAME)
		_arena.fighter_a.advance_pose(FRAME)
		if _arena.standing_entry.advance():
			_arena._finish_standing_entry()
	while _arena.is_transitioning and guard < 210:
		guard += 1
		var length: float = _arena.fighter_a.anim_player.current_animation_length + 0.01
		_arena.fighter_b.advance_pose(length)
		_arena.fighter_a.advance_pose(length)
	_look()


func _look(seconds: float = FRAME) -> void:
	_coach._physics_process(seconds)


func _start(id: String) -> void:
	_coach.select(PracticeLessons.index(id))


func _test_browser() -> void:
	_expect(_coach.lesson == 0 and _coach.entry()["id"] == "walk", "it begins with walking")
	_pad(JOY_BUTTON_DPAD_RIGHT)
	_expect(_coach.entry()["id"] == "grab", "▶ is the next lesson")
	_pad(JOY_BUTTON_DPAD_LEFT)
	_expect(_coach.entry()["id"] == "walk", "◀ the one before")
	_coach.mark_done("walk")
	_pad(JOY_BUTTON_DPAD_DOWN)
	var menu: PracticeMenu = _coach.card.menu
	_expect(
		_coach.list_open and menu.visible and not _coach.card.pad.visible and not paused,
		"▼ opens the list, the game goes on"
	)
	_expect(
		menu.group_progress(0).begins_with("1/") and menu.chosen() == 0,
		"on the lesson he is in, with the done ones counted"
	)
	_pad(JOY_BUTTON_DPAD_RIGHT)
	_expect(menu.group == 1 and _coach.list_open, "◀ ▶ change the concept inside it")
	_pad(JOY_BUTTON_DPAD_LEFT)
	_pad(JOY_BUTTON_DPAD_DOWN)
	_pad(JOY_BUTTON_A)
	_expect(
		not _coach.list_open and _coach.entry()["id"] == "grab" and _coach.card.pad.visible,
		"✕ starts the chosen one"
	)


func _test_every_move_on_the_pad() -> void:
	var walked: int = 0
	for index: int in PracticeLessons.TABLE.size():
		var lesson: Dictionary = PracticeLessons.TABLE[index]
		if not lesson.has("goal") or lesson.has("red_slot"):
			continue
		_coach.select(index)
		walked += 1
		for row: Dictionary in PracticeLessons.rows(lesson):
			_expect(not _coach.complete, "%s is not over before its last move" % lesson["id"])
			_expect(
				_arena.state_machine.current_state == row["at"],
				(
					"%s: '%s' starts in %s (%s)"
					% [lesson["id"], row["do"], row["at"], _arena.state_machine.current_state]
				)
			)
			_do(row["keys"])
			_expect(
				_arena.is_transitioning, "%s: %s starts something" % [lesson["id"], row["keys"]]
			)
			_settle()
		_expect(
			_coach.complete and _coach.reps == 1,
			(
				"%s counts (now %s, Blue on %s)"
				% [lesson["id"], _arena.state_machine.current_state, _arena.blue_track]
			)
		)
	_expect(walked >= 25, "most lessons are one move done on the pad (%d)" % walked)


func _test_three_repetitions() -> void:
	_start("mount")
	for rep: int in PracticeLessons.REPS:
		_expect(
			_coach.reps == rep and _arena.state_machine.current_state == "GROUND_SIDECTRL",
			"repetition %d starts in side control" % (rep + 1)
		)
		_do("RS ↓")
		_settle()
		_expect(
			_coach.reps == rep + 1 and _coach.card.pips.done == rep + 1,
			"repetition %d is marked" % (rep + 1)
		)
		_expect(
			_coach.done.has("mount") == (rep == PracticeLessons.REPS - 1),
			"the lesson is done with the last one only"
		)
		_look(PracticeCoach.AGAIN_SEC + 0.1)
	_expect(
		_coach.entry()["id"] == "mount" and "Take the back" in _coach.card.status.text,
		"it says what comes next: %s" % _coach.card.status.text
	)
	_look(PracticeCoach.NEXT_SEC)
	_expect(
		_coach.entry()["id"] == "mount_to_back" and _coach.reps == 0, "and goes there by itself"
	)
	_start("mount")
	_do("RS ↓")
	_settle()
	_pad(JOY_BUTTON_DPAD_UP)
	_expect(_coach.reps == 0 and not _coach.complete, "▲ starts the lesson over")


func _test_another_move_goes_back() -> void:
	_start("mount")
	_do("RS ↑")
	_settle()
	_expect(not _coach.complete and _coach.reps == 0, "north-south is not the mount")
	_look(PracticeCoach.STRAY_SEC + 0.1)
	_expect("another move" in _coach.card.status.text, "it says so: %s" % _coach.card.status.text)
	_look(PracticeCoach.AGAIN_SEC + 0.1)
	_expect(
		_arena.state_machine.current_state == "GROUND_SIDECTRL" and _coach.entry()["id"] == "mount",
		"and the pair goes back to side control"
	)
	_start("half_sweep")
	_look(PracticeCoach.STRAY_SEC * 2.0)
	_expect(
		_arena.state_machine.current_state == "GROUND_HALFGUARD" and not _coach.complete,
		"standing still in the first position is no mistake"
	)


func _test_walking_lessons() -> void:
	_start("walk")
	_look()
	_expect(_coach.reps == 0, "standing still is not walking")
	_arena.fighter_a.position.x += PracticeRules.WALK_M + 0.1
	_look()
	_expect(_coach.reps == 1, "a few steps count one")
	_look(PracticeCoach.AGAIN_SEC + 0.1)
	_look()
	_expect(_coach.reps == 1 and not _coach.complete, "the next one counts from where he is")
	_start("distance")
	_look()
	_expect(
		"Too far" in _coach.card.status.text,
		"far away it says to step in: %s" % _coach.card.status.text
	)
	_stand_at(1.67)
	_look(0.3)
	_expect(
		_coach.reps == 0 and "Green" in _coach.card.status.text,
		"passing by the green is not enough"
	)
	_look(0.4)
	_expect(_coach.reps == 1, "staying in it is")
	_look(PracticeCoach.AGAIN_SEC + 0.1)
	_look()
	_expect(
		"Too close" in _coach.card.status.text,
		"the second one starts too close: %s" % _coach.card.status.text
	)


func _stand_at(metres: float) -> void:
	_arena.fighter_b.position.z += metres - _arena._fighter_distance_m()
	_arena.stand_dist_m = _arena._fighter_distance_m()


func _test_double_leg() -> void:
	_start("double_leg")
	_do("L2 + RS ↑")
	_expect(not _arena.is_transitioning, "out of reach the shot waits for the step in")
	_stand_at(1.67)
	_do("L2 + RS ↑")
	_expect(_arena.active_clip == "40000_00", "in the green it goes (%s)" % _arena.active_clip)
	_settle()
	_expect(_coach.reps == 1, "a landed shot counts (%s)" % _arena.state_machine.current_state)


func _test_defense() -> void:
	for id: String in ["sprawl", "block_pass", "hold"]:
		_start(id)
		_look()
		_expect(
			not _arena.is_transitioning and "Get ready" in _coach.card.status.text,
			"%s: a moment to get ready" % id
		)
		_look(PracticeCoach.RED_SEC)
		_expect(_arena.is_transitioning and _arena.transition_by_red, "%s: Red attacks" % id)
		_arena.transition_frames = 5
		_press("grapple_block", true)
		for _frame: int in TransitionDefense.SPRAWL_WAIT_FRAMES + 2:
			ArenaControls.poll(_arena, FRAME)
		_press("grapple_block", false)
		_settle()
		_expect(
			_coach.reps == 1, "%s: the block counts (%s)" % [id, _arena.state_machine.current_state]
		)
	_start("reverse")
	_look(PracticeCoach.RED_SEC)
	_arena.transition_frames = 5
	TransitionDefense.defend(_arena, true)
	_settle()
	_expect(_coach.reps == 1 and _arena.blue_track == "A", "the reversal counts, with Blue on top")
	_start("block_pass")
	_look(PracticeCoach.RED_SEC)
	_settle()
	_look()
	_expect(
		_coach.reps == 0 and "Red got through" in _coach.card.status.text,
		"with no answer Red gets through: %s" % _coach.card.status.text
	)
	_look(PracticeCoach.AGAIN_SEC + 0.1)
	_expect(
		_arena.state_machine.current_state == "GROUND_SIDECTRL" and _arena.blue_track == "B",
		"and it starts again"
	)


func _test_submission_rules() -> void:
	_start("kimura")
	_do("R3")
	_settle()
	_expect(
		_arena.submission_minigame.active and not _coach.complete, "the lock is only half of it"
	)
	_expect(
		_coach.card.pad.inputs == PackedStringArray(["RS"]) and not _coach.card.title.visible,
		"during the chase only its gesture stays"
	)
	_arena.submission_minigame.active = false
	ArenaBoutFlow.finish_submission(_arena)
	_look()
	_expect(_coach.reps == 1, "the tap counts")
	_look(PracticeCoach.TAP_REST_SEC + 0.1)
	_expect(
		_arena.state_machine.current_state == "GROUND_SIDECTRL" and not _arena.bout_finished,
		"and the next one starts clean"
	)
	_start("survive")
	_expect(
		_arena.submission_minigame.active and not _arena.contest.player_is_attacker,
		"in the escape Red has the lock"
	)


func _test_cut() -> void:
	## Regression (operator 03/12/2026: "os modelos 3d só caem na posição"): a lesson starts as a
	## cut, in the centre, behind the black card with its name.
	_start("walk")
	ArenaControls.apply_footwork(_arena, Vector2.RIGHT, 1.5)
	ArenaControls.apply_footwork(_arena, Vector2.UP, 1.0)
	_expect(
		IbjjfAreaExit.pair_center(_arena._pair_landmarks()).length() > 0.5,
		"footwork takes the pair away from the centre"
	)
	for id: String in ["mount", "back_standing", "sweep", "double_leg"]:
		_start(id)
		var middle: Vector2 = IbjjfAreaExit.pair_center(_arena._pair_landmarks())
		_expect(
			middle.length() < 0.02,
			"%s starts at the centre of the arena (%.3f m off)" % [id, middle.length()]
		)
		_expect(
			(
				_arena.fighter_a.pose_blend.duration == 0.0
				and _arena.fighter_b.pose_blend.duration == 0.0
			),
			"%s starts without a pose blend" % id
		)
		var caption: Label = _arena.round_cut.get_node("Caption") as Label
		_expect(
			caption.text == PracticeCoach.title_of(_coach.lesson).to_upper(),
			"%s opens behind the black card with its name" % id
		)


func _test_own_moves_in_free_practice() -> void:
	var own: MoveLoadout = _coach._own_moves
	_start("mount")
	_expect(
		_arena.loadout != own and not _arena.ground.enabled,
		"a lesson shows the one clip it talks about"
	)
	_start(PracticeLessons.FREE)
	_expect(
		_arena.loadout == own and _arena.ground.enabled,
		"free practice has his own moves and every take"
	)
	_expect(
		not _coach.card.pad.visible and not _coach.card.reps_line.visible,
		"with no gesture to show nor repetitions"
	)
