extends SceneTree
## The complete course of Learn to Play (operator 29/12/2026: "tem que ser todas", "escolhendo por
## posição"): every command of every position done on the pad, the list that ticks them, what is kept
## of it, and the browser between the courses.
## Run with: ./tools/godot_test run_learn_positions_tests

const PRACTICE_PAD: Script = preload("res://tests/practice_pad.gd")
const SAVE_PATH: String = "user://learn_positions_test.cfg"

var _arena: GrapplingArena
var _coach: PracticeCoach
var _pad: PRACTICE_PAD
var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_test_table()
	_test_progress()
	_arena = (
		(load("res://arena/grappling_arena.tscn") as PackedScene).instantiate() as GrapplingArena
	)
	root.add_child(_arena)
	await process_frame  # a press counts as new only inside a running frame
	_arena.set_physics_process(false)
	_coach = _teacher()
	_pad = PRACTICE_PAD.new(_arena, _coach)
	_test_every_command_on_the_pad()
	_test_list()
	await _test_locked_in()
	_test_courses()
	_test_after_the_basics()
	_coach.queue_free()
	await _test_opens_where_he_stopped()
	_arena.free()
	print("Godot Learn positions tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _teacher(path: String = "") -> PracticeCoach:
	var coach: PracticeCoach = PracticeCoach.new()
	coach.arena = _arena
	coach.save_path = path
	_arena.add_child(coach)
	coach.set_physics_process(false)
	return coach


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: %s" % message)


func _start(id: String) -> void:
	_coach.select(PracticeLessons.index(id))


## Without an arena --------------------------------------------------------


func _test_table() -> void:
	## Every position with commands is there, on both sides, but the crucifix, that has no entry.
	var lessons: Array[Dictionary] = PracticeLessons.in_course(PracticeLessons.Course.POSITIONS)
	var ids: Array = lessons.map(func(lesson: Dictionary) -> String: return lesson["id"])
	for place: String in MoveTable.COMMANDS:
		var gone: bool = place.get_slice("|", 0) in OriginalRoutes.REMOVED_STATES
		_expect((place in ids) != gone, "%s is in the course" % place)
	_expect(
		lessons.size() == ids.size() and lessons.size() == MoveTable.COMMANDS.size() - 1,
		"each one once (%d)" % lessons.size()
	)
	TranslationServer.set_locale("pt_BR")
	for lesson: Dictionary in lessons:
		_check_lesson(lesson)
	_expect(
		(
			PracticeLessons.title(PracticeLessons.named("GROUND_HALFGUARD|B"))
			== "Meia-guarda · por baixo"
		),
		"the title says the side"
	)
	TranslationServer.set_locale("en")


func _check_lesson(lesson: Dictionary) -> void:
	for text: String in [lesson["title"], lesson["idea"]]:
		_expect(LocalText.message(text) != text, "'%s' is translated" % text)
	var rows: Array[Dictionary] = PracticeLessons.rows(lesson)
	var state: String = str(lesson["start"])
	var table: Dictionary = MoveTable.commands(state, "B" if lesson["bottom"] else "A")
	var keys: Array = rows.map(func(row: Dictionary) -> String: return row["keys"])
	for input: String in table:
		_expect(input in keys, "%s: %s is in the list" % [lesson["id"], input])
	_expect(keys.size() == _count_once(keys), "%s: no command twice" % lesson["id"])


func _count_once(keys: Array) -> int:
	var seen: Dictionary = {}
	for each: String in keys:
		seen[each] = true
	return seen.size()


func _test_progress() -> void:
	## A file from before the complete course goes on the same.
	var old: ConfigFile = ConfigFile.new()
	old.set_value("learn_to_play", "done_v3", ["walk", "double_leg", "a_lesson_that_is_gone"])
	old.save(SAVE_PATH)
	var progress: PracticeProgress = PracticeProgress.new(SAVE_PATH)
	_expect(
		progress.done.keys() == ["walk", "double_leg"] and progress.moves.is_empty(),
		"what was done before is still done"
	)
	progress.mark_moves("GROUND_MOUNT|A", PackedStringArray(["RS ↑"]))
	progress = PracticeProgress.new(SAVE_PATH)
	_expect(
		(
			progress.moves_of("GROUND_MOUNT|A") == PackedStringArray(["RS ↑"])
			and progress.done.size() == 2
		),
		"half a position is kept too"
	)
	progress.mark("GROUND_MOUNT|A")
	progress = PracticeProgress.new(SAVE_PATH)
	_expect(
		progress.done.has("GROUND_MOUNT|A") and progress.moves.is_empty(),
		"and then the whole of it"
	)
	DirAccess.remove_absolute(ProjectSettings.globalize_path(SAVE_PATH))


## On the mat ---------------------------------------------------------------


func _test_every_command_on_the_pad() -> void:
	var walked: int = 0
	for lesson: Dictionary in PracticeLessons.in_course(PracticeLessons.Course.POSITIONS):
		_start(lesson["id"])
		var total: int = _coach.checklist.rows.size()
		for turn: int in total:
			var row: Dictionary = _coach.checklist.next()
			_expect(
				_coach.card.pad.inputs == PackedStringArray([row["keys"]]),
				"%s: the pad plays the next one, %s" % [lesson["id"], row["keys"]]
			)
			_pad.gesture(row["keys"])
			_expect(_arena.is_transitioning, "%s: %s starts a move" % [lesson["id"], row["keys"]])
			_pad.settle()
			_expect(
				_coach.checklist.made.size() == turn + 1,
				(
					"%s: %s counts (%s)"
					% [lesson["id"], row["keys"], _arena.state_machine.current_state]
				)
			)
			walked += 1
			if turn < total - 1:
				_pad.look(PracticeCoach.AGAIN_SEC + 0.1)
		_expect(
			_coach.complete and _coach.progress.done.has(lesson["id"]),
			"%s is done with the last one" % lesson["id"]
		)
	_expect(walked > 200, "every command of the game was done (%d)" % walked)


func _test_list() -> void:
	_start("GROUND_HALFGUARD|A")
	var rows: Array[Dictionary] = _coach.checklist.rows
	_pad.gesture(rows[2]["keys"])
	_pad.settle()
	_expect(
		(
			_coach.checklist.made == PackedStringArray([rows[2]["keys"]])
			and _coach.checklist.next() == rows[0]
		),
		"in any order, and the pad stays on the first one missing"
	)
	var line: Control = _coach.card.cue.get_child(2)
	_expect(
		(
			(line.get_node(^"Tick") as Label).text == "✓"
			and _coach.card.pips.done == 1
			and _coach.card.pips.total == rows.size()
		),
		"the done one is ticked in the list"
	)
	_pad.look(PracticeCoach.AGAIN_SEC + 0.1)
	_expect(
		_arena.state_machine.current_state == "GROUND_HALFGUARD" and _arena.blue_track == "A",
		"and the pair goes back"
	)
	_pad.gesture(rows[2]["keys"])
	_pad.settle()
	_expect(
		_coach.checklist.made.size() == 1 and "done that one" in _coach.card.status.text,
		"the same one again does not count: %s" % _coach.card.status.text
	)
	_start("walk")
	_start("GROUND_HALFGUARD|A")
	_expect(_coach.checklist.made.size() == 1, "leaving in the middle keeps what is done")
	_pad.button(JOY_BUTTON_DPAD_UP)
	_expect(_coach.checklist.made.is_empty(), "▲ starts the position over")


func _test_locked_in() -> void:
	## A submission counts when it is locked in, with the octagon in sight for that moment.
	_start("GROUND_HALFGUARD|B")
	_pad.gesture("R3")
	_expect(_coach.checklist.made.is_empty(), "asking for it is not enough")
	_pad.settle()
	_expect(
		_arena.submission_minigame.active and _coach.checklist.made == PackedStringArray(["R3"]),
		"locked in, it counts, with no tap"
	)
	_pad.look()
	await process_frame
	var card: Rect2 = _coach.card.get_global_rect()
	_expect(
		not card.intersects(_arena.submission_hud.get_global_rect()) and card.end.y < 1080.0,
		"the card is under the octagon, inside the screen: %s" % card
	)
	_pad.look(PracticeCoach.AGAIN_SEC + 0.1)
	_pad.look()
	_expect(
		_coach.card.cue.visible and _coach.card.offset_top == PracticeCard.MARGIN_PX,
		"and comes back up with the list"
	)


func _test_courses() -> void:
	## Finishing a position opens the list on the next one; L1 and R1 change course.
	_start("GROUND_DEEPHALFGUARD|B")
	for row: Dictionary in _coach.checklist.rows:
		_pad.gesture(row["keys"])
		_pad.settle()
		_pad.look(PracticeCoach.NEXT_SEC + 0.1)
	var menu: PracticeMenu = _coach.card.menu
	_expect(
		_coach.list_open and menu.chosen() == PracticeLessons.index("GROUND_SIDECTRL|A"),
		"the position done, he chooses the next one in the list"
	)
	_pad.button(JOY_BUTTON_LEFT_SHOULDER)
	_expect(menu.group == 0, "L1 goes to the basic course")
	_pad.button(JOY_BUTTON_LEFT_SHOULDER)
	_expect(PracticeLessons.groups()[menu.group] == PracticeLessons.FREE_GROUP, "and round")
	_pad.button(JOY_BUTTON_RIGHT_SHOULDER)
	_pad.button(JOY_BUTTON_RIGHT_SHOULDER)
	_expect(menu.group == PracticeLessons.GROUPS.size(), "R1 the other way")
	var commands: int = PracticePositions.rows(PracticeLessons.named("NEUTRAL|A")).size()
	_expect(
		commands == 5 and menu.where(menu.chosen()) == "%d/%d" % [commands, commands],
		"a finished one is whole: %s" % menu.where(menu.chosen())
	)
	_pad.button(JOY_BUTTON_A)
	_expect(
		(
			not _coach.list_open
			and _coach.entry()["id"] == "NEUTRAL|A"
			and _coach.checklist.made.is_empty()
		),
		"✕ starts it, from nothing when it had been done"
	)


func _test_after_the_basics() -> void:
	## The last lesson of the basic course leads to the positions.
	_start(PracticeLessons.TABLE[-1]["id"])
	for _rep: int in PracticeLessons.REPS:
		_pad.gesture(PracticeLessons.rows(_coach.entry())[0]["keys"])
		_pad.settle()
		_pad.look(PracticeCoach.AGAIN_SEC + 0.1)
	_expect("basic course" in _coach.card.status.text, "it says so: %s" % _coach.card.status.text)
	_pad.look(PracticeCoach.NEXT_SEC)
	_expect(
		_coach.list_open and _coach.card.menu.chosen() == PracticeLessons.index("NEUTRAL|A"),
		"and opens the list of the positions"
	)
	_pad.button(JOY_BUTTON_B)
	_expect(
		not _coach.list_open and _coach.reps == 0 and not _coach.complete,
		"closing it without choosing starts the lesson again"
	)


func _test_opens_where_he_stopped() -> void:
	var progress: PracticeProgress = PracticeProgress.new(SAVE_PATH)
	for lesson: Dictionary in PracticeLessons.TABLE:
		progress.mark(lesson["id"])
	progress.mark("NEUTRAL|A")
	var coach: PracticeCoach = _teacher(SAVE_PATH)
	await process_frame
	_expect(
		coach.list_open and coach.entry()["id"] == "CLINCH_OVERUNDER|A",
		(
			"with the basics done it opens on the list, at the first position missing: %s"
			% coach.entry()["id"]
		)
	)
	coach.free()
	DirAccess.remove_absolute(ProjectSettings.globalize_path(SAVE_PATH))
