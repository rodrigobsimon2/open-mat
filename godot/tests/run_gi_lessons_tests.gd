extends SceneTree
## The gi course of Learn to Play (operator 27/12/2026: "Tem que ter um aprenda a jogar de kimono
## também"): every lesson is done the way its card says, each step shows the technique the text
## talks about, and the two courses keep their own progress.

const PROGRESS: String = "user://gi_lessons_test.cfg"

var _passed: int = 0
var _failed: int = 0
var _arena: GrapplingArena
var _coach: PracticeCoach


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_texts()
	_test_progress()
	await _test_menu()
	var title: TitlePresentation = TitlePresentation.new()
	_arena = title.launch_practice(true)
	title.free()
	root.add_child(_arena)
	_arena.set_physics_process(false)
	_coach = _arena.coach
	_coach.save_path = ""
	_test_course()
	for index: int in GiLessons.TABLE.size():
		_test_lesson(index)
	_test_tap()
	_test_defense()
	_test_free_practice_goes_on()
	_arena.free()
	print("Godot gi lesson tests: %d passed, %d failed" % [_passed, _failed])
	quit(1 if _failed > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failed += 1
	push_error("FAIL: " + message)


func _texts() -> PackedStringArray:
	var out: PackedStringArray = ["No-gi", "Gi"]
	for lesson: Dictionary in GiLessons.TABLE:
		out.append(lesson["title"])
		for field: String in ["intro", "outro"]:
			if lesson.has(field):
				out.append(lesson[field])
		for step: Dictionary in lesson["steps"]:
			out.append(step["do"])
	return out


func _test_texts() -> void:
	var portuguese: Translation = load("res://assets/localization/pt_BR.po")
	for text: String in _texts():
		_expect(portuguese.get_message(text) != "", "in Portuguese: %s" % text)


func _test_progress() -> void:
	var coach: PracticeCoach = PracticeCoach.new()
	coach.save_path = PROGRESS
	coach.mark_done(3)
	coach.done = {}
	coach.in_gi = true
	coach.mark_done(5)
	coach.free()
	_expect(PracticeCoach.saved_progress(false, PROGRESS) == {3: true}, "the no-gi progress stays when a gi lesson is saved")
	_expect(PracticeCoach.saved_progress(true, PROGRESS) == {5: true}, "the gi course has its own")
	_expect(CourseMenu.progress_text(true, PROGRESS).begins_with("1 "), "the menu counts it: %s" % CourseMenu.progress_text(true, PROGRESS))
	DirAccess.remove_absolute(PROGRESS)


func _test_menu() -> void:
	var title: TitlePresentation = TitlePresentation.new()
	title.skip_to_main_menu = true
	root.add_child(title)
	await process_frame
	title.choose(TitlePresentation.MENU_LEARN)
	_expect(title.course_menu != null and not title.main_menu_layer.visible, "LEARN TO PLAY asks which course")
	_expect(title.course_menu.buttons.size() == 2 and title.course_menu.buttons[0].has_focus(), "two rows, the first under the pad")
	var picks: Array[bool] = []
	title.course_menu.picked.disconnect(title.launch_practice)
	title.course_menu.picked.connect(func(in_gi: bool) -> void: picks.append(in_gi))
	for button: Button in title.course_menu.buttons:
		button.pressed.emit()
	_expect(picks == [false, true], "no-gi, then gi (%s)" % [picks])
	var back: InputEventAction = InputEventAction.new()
	back.action = &"ui_cancel"
	back.pressed = true
	root.push_input(back)  # the title behind must not hear it
	_expect(title.course_menu == null and title.phase == TitlePresentation.Phase.MAIN_MENU and title.main_menu_layer.visible and title.buttons[TitlePresentation.MENU_LEARN].has_focus(), "○ goes back to the same row")
	title.free()


func _test_course() -> void:
	_expect(_coach.in_gi and _coach.course == GiLessons.TABLE, "the arena of the gi teaches the gi")
	for rig: FighterRig in [_arena.fighter_a, _arena.fighter_b]:
		_expect(rig.skeleton.has_node("HumanGi"), "both wear it")
	_expect(PracticeLessons.order(GiLessons.TABLE).size() == GiLessons.TABLE.size(), "every lesson sits in one category")
	_expect(GiWear.valid(_arena.blue_gi) == "blue", "Blue is the one in the blue gi")
	var clock: float = _arena.bout.time_left
	for tick: int in 30:
		_arena._physics_process(1.0 / 60.0)
	_expect(_arena.bout.time_left == clock and not _arena.ibjjf_scoreboard.visible, "no clock and no scoreboard in the hall of the IBJJF")
	_coach.open_list()
	for group: int in PracticeLessons.GROUPS.size():
		_expect(not PracticeLessons.in_group(group, GiLessons.TABLE).is_empty(), "%s has lessons" % PracticeLessons.GROUPS[group])
	_expect(_coach.list_box.lessons == GiLessons.TABLE, "the browser lists the same course")
	_coach.close_list()


func _test_lesson(index: int) -> void:
	## Once for each way the card offers.
	var entry: Dictionary = GiLessons.TABLE[index]
	_coach.select(index)
	_expect(_arena.state_machine.current_state == PracticeLessons.start_state(entry), "%s starts in %s" % [entry["title"], _arena.state_machine.current_state])
	_expect(_arena.blue_track == ("B" if entry.get("bottom", false) else "A"), "%s: Blue's side" % entry["title"])
	for row: Dictionary in PracticeLessons.rows(entry, _arena.ruleset):
		_expect(row["keys"] != "", "%s names an input for: %s" % [entry["title"], row["do"]])
	if not entry.has("goal") or entry.has("red_slot"):
		return
	var steps: Array = (entry["steps"] as Array).filter(func(step: Dictionary) -> bool: return not step.has("keys"))
	var ways: Array = steps.filter(func(step: Dictionary) -> bool: return step.get("alt", false)).map(func(step: Dictionary) -> Array: return [step])
	ways.push_front(steps.filter(func(step: Dictionary) -> bool: return not step.get("alt", false)))
	for way: Array in ways:
		_coach.select(index)
		for step: Dictionary in way:
			_expect(not _coach.complete, "%s is not complete before %s" % [entry["title"], step["do"]])
			_do(entry, step)
		_expect(_coach.complete, "%s completes by %s (now %s, Blue on %s)" % [entry["title"], way.back()["do"], _arena.state_machine.current_state, _arena.blue_track])


func _do(entry: Dictionary, step: Dictionary) -> void:
	var slot: String = PracticeLessons.slot_of(entry, step, _arena.ruleset)
	_arena._trigger_action(slot)
	_expect(_arena.is_transitioning, "%s starts %s (%s)" % [entry["title"], step["do"], slot])
	if step.has("clip"):
		var shown: String = _arena.active_clip.trim_prefix(MirrorBaker.PREFIX).trim_suffix("_ATTEMPT_00")
		_expect(shown == step["clip"], "%s shows %s for %s (%s)" % [entry["title"], step["clip"], slot, shown])
	_settle()


func _settle() -> void:
	var length: float = _arena.fighter_a.anim_player.current_animation_length + 0.01
	_arena.fighter_b.advance_pose(length)
	_arena.fighter_a.advance_pose(length)
	_coach._physics_process(0.016)


func _find(title: String) -> int:
	return GiLessons.TABLE.find_custom(func(entry: Dictionary) -> bool: return entry["title"] == title)


func _test_tap() -> void:
	_coach.select(_find("Finish a collar choke"))
	_do(_coach.course[_coach.lesson], _coach.course[_coach.lesson]["steps"][0])
	_expect(not _coach.complete and _arena.submission_minigame.active, "the hold is on, the lesson is not over")
	ArenaBoutFlow.finish_submission(_arena)
	_coach._physics_process(0.016)
	_expect(_coach.complete, "Red's tap completes it")


## After a tap nothing asked for the next roll and the mat stayed frozen (operator 27/12/2026: "A
## finalização trava/buga o game").
func _test_free_practice_goes_on() -> void:
	_coach.select(_find("Free practice"))
	_arena._enter_idle_state("GROUND_MOUNT")
	_arena._trigger_action("sub_third")
	_settle()
	ArenaBoutFlow.finish_submission(_arena)
	_expect(_arena.bout_finished, "the tap ends the roll")
	_coach._physics_process(PracticeCoach.TAP_REST_SEC - 0.1)
	_expect(_arena.bout_finished, "both stay in the hold for a moment")
	_coach._physics_process(0.2)
	_expect(not _arena.bout_finished and _arena.state_machine.current_state == "NEUTRAL" and not _arena.submission_minigame.active, "then they stand up again (%s)" % _arena.state_machine.current_state)
	_arena._trigger_action("minor")
	_expect(_arena.is_transitioning, "and the commands work")


func _test_defense() -> void:
	for title: String in ["Break the grips", "Defend the collar choke"]:
		_coach.select(_find(title))
		_coach._physics_process(2.1)
		_expect(_arena.is_transitioning and _arena.transition_by_red, "%s: Red attacks" % title)
		_expect(str(_coach.course[_coach.lesson]["clip"]) in _arena.active_clip, "%s: with the technique of the text (%s)" % [title, _arena.active_clip])
		_arena.transition_frames = 5
		TransitionDefense.defend(_arena)
		_coach._physics_process(0.016)
		_expect(_coach.complete, "%s: R2 in time completes it" % title)
	_coach.select(_coach.lesson)
	_coach._physics_process(2.1)
	_settle()
	_expect(_arena.contest != null and not _arena.contest.player_is_attacker and not _coach.complete, "the choke closes: Blue defends")
	_coach._physics_process(4.0)
	_expect(_arena.state_machine.current_state.begins_with("SUBMIT_"), "the lesson does not start over during the chase (%s)" % _arena.state_machine.current_state)
	_arena.contest.outcome = "escape"
	_coach._physics_process(0.016)
	_expect(_coach.complete, "winning the chase completes it too")
	_coach.select(_coach.lesson)
	_coach._physics_process(0.016)
	_expect(not _coach.complete, "repeated, it starts from nothing")
