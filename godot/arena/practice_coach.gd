class_name PracticeCoach
extends Node
## Learn to Play: guided drills on the arena's normal movement, routes and contest. What a lesson
## asks is in PracticeLessons.TABLE, what ends a repetition in PracticeRules, the screen in
## PracticeCard. Each lesson is one move done REPS times (operator 28/12/2026: "coloque para repetir
## o mesmo movimento 3x"): the pair goes back to the start by itself, some other move is said to be
## another one, and after the last repetition the next lesson comes.
## The lessons of the complete course are lists (PracticeChecklist): every command of the position once,
## in any order, the pad playing the first one missing, and he chooses the next position himself.
## D-pad: ◀ ▶ change lesson, ▲ starts it over, ▼ opens the browser (L1 and R1 course, ◀ ▶ concept,
## ▲ ▼ lesson, ✕ start, ○ close). The first repetition starts as a cut at the centre of the arena
## (PracticeDrills.stage), the others with no black card.
## Example: coach.select(PracticeLessons.index("double_leg"))

## Seconds between things, calibration: the next repetition, the next lesson, how long another
## position stands before it is called another move, and how often Red attacks in a defence drill.
const AGAIN_SEC: float = 1.3
const NEXT_SEC: float = 3.5
const STRAY_SEC: float = 1.0
const RED_SEC: float = 2.0
## Red's move in the reversal lesson runs this slow while it can still be reversed. The window shuts
## 0.2 s after the move starts, sooner than anybody reacts; slowed down he has about a second (operator
## 29/12/2026: "calibre melhor essa aula"). A bout keeps the original's window. Calibration.
const SLOW: float = 0.2
## Free practice after a tap: the taps with the letting go last about 4 s, then they
## stand up again. Nothing asked for the next roll and the mat stayed frozen (operator 27/12/2026: "A finalização trava/buga o game").
const TAP_REST_SEC: float = 5.0

var arena: GrapplingArena
var card: PracticeCard
var lesson: int = 0
var reps: int = 0
var start_position: Vector3
var elapsed: float
## The repetition is over: the pair waits to be put back.
var complete: bool
## Seconds a rule has been met without a break (PracticeRules).
var held: float
## Where the progress is kept; "" disables saving.
var save_path: String = PracticeProgress.SAVE_PATH
var progress: PracticeProgress
## The commands of the position, in the complete course; null in the other lessons.
var checklist: PracticeChecklist
var list_open: bool = false
## Positions the pair went through in this repetition (a lesson's "via").
var visited: Dictionary = {}
var _wait: float = -1.0
var _stray: float = 0.0
var _own_moves: MoveLoadout


func _ready() -> void:
	process_mode = Node.PROCESS_MODE_ALWAYS
	card = PracticeCard.new()
	add_child(card)
	arena.fight_camera.covered_right = PracticeCard.covered_share()
	_own_moves = arena.loadout
	progress = PracticeProgress.new(save_path)
	select(PracticeLessons.first_missing(progress.done))
	if checklist != null:
		open_list.call_deferred()


func _exit_tree() -> void:
	Engine.time_scale = 1.0


static func title_of(index: int) -> String:
	return PracticeLessons.title(PracticeLessons.all()[index])


func entry() -> Dictionary:
	return PracticeLessons.all()[lesson]


func is_free() -> bool:
	return entry()["id"] == PracticeLessons.FREE


func select(index: int) -> void:
	## Starts a lesson from its first repetition.
	if list_open:
		list_open = false
		card.close_menu()
	lesson = wrapi(index, 0, PracticeLessons.all().size())
	reps = 0
	# A lesson shows the one clip it talks about, on the command everybody has.
	arena.ground.enabled = is_free()
	arena.loadout = _own_moves if is_free() else MoveLoadout.new()
	checklist = null
	if entry().has("every"):
		checklist = PracticeChecklist.new(entry(), progress.moves_of(entry()["id"]), arena.loadout)
	_show_card()
	stage(true)


func _show_card() -> void:
	card.show_lesson(entry(), PracticeLessons.rows(entry(), arena.loadout), progress.done)
	_show_done()


func _show_done() -> void:
	if checklist == null:
		card.show_reps(reps)
	else:
		card.show_moves(checklist)


func stage(cut: bool) -> void:
	## Puts the pair where the lesson starts, with fresh stamina.
	PracticeDrills.stage(
		arena, PracticeLessons.start_state(entry()), bool(entry().get("bottom", false)),
		_distance(), title_of(lesson), cut
	)
	if entry().get("rule", "") == "slip":
		arena._begin_contest(true)
	_begin_rep()
	_light(PracticeLessons.start_state(entry()))


func _distance() -> float:
	## Standing, the gap the next command is best from.
	if checklist == null:
		return PracticeLessons.distance(entry(), reps)
	return float(checklist.next().get("gap", StandingEntry.DEFENDER_IDLE_GAP_M))


func _light(state: String) -> void:
	if checklist == null:
		card.light(state)


func _begin_rep() -> void:
	visited = {}
	start_position = arena.fighter_a.global_position
	elapsed = 0.0
	held = 0.0
	complete = false
	_wait = -1.0
	_stray = 0.0
	if checklist != null:
		checklist.forget(arena)
	_show_done()
	card.say("")


func _physics_process(delta: float) -> void:
	Engine.time_scale = SLOW if _slowed() else 1.0
	if list_open or get_tree().paused:
		return  # the browser takes the card; the arena itself keeps running
	card.chase(arena.submission_minigame.active)
	if arena.bout_finished and arena.hold_exit != null:
		return  # still on the way to the tap (HoldExit): the rest counts from it
	if is_free():
		_roll_again(delta)
		return
	if _wait >= 0.0:
		_wait -= delta
		if _wait < 0.0:
			_go_on()
		return
	elapsed += delta
	_watch(delta)


func _slowed() -> bool:
	## Red's move from the moment the window opens until it is too late to turn it around.
	if list_open or get_tree().paused or not entry().has("slow"):
		return false
	return (
		arena.transition_by_red
		and TransitionDefense.window_open(arena)
		and TransitionDefense.reversal_open(arena)
	)


func _go_on() -> void:
	## After the pause: the next lesson, or the pair back for the next repetition.
	if complete and (checklist != null or reps >= PracticeLessons.REPS):
		_next_lesson()
	elif entry().get("rule", "") == "walk":
		_begin_rep()
	else:
		stage(false)


func _next_lesson() -> void:
	## The basic course goes on by itself; the positions, from the end of it, are his to choose.
	var following: Dictionary = PracticeLessons.all()[lesson + 1]
	if following.has("every") or checklist != null:
		open_list(lesson + 1)
	else:
		select(lesson + 1)


func _roll_again(delta: float) -> void:
	elapsed = elapsed + delta if arena.bout_finished else 0.0
	if elapsed >= TAP_REST_SEC:
		stage(true)


func _watch(delta: float) -> void:
	var state: String = arena.state_machine.current_state
	if not arena.is_transitioning:
		visited[state] = true
		_light(state)
	if checklist != null and _follow_moves():
		return
	if _met(state, delta):
		_count()
	elif _failed(state, delta):
		_wait = TAP_REST_SEC if arena.bout_finished else AGAIN_SEC
	elif entry().has("red_slot"):
		_red_attacks(state)


func _met(state: String, delta: float) -> bool:
	if entry().has("rule"):
		return PracticeRules.met(entry()["rule"], self, delta)
	if entry().get("defense", "") == "block":
		return arena.bout_stats.count(0, "blocks") > 0 and not arena.is_transitioning
	if arena.is_transitioning or arena.submission_by_red:
		return false
	return PracticeLessons.reached(entry(), state, arena.blue_track, visited)


func _follow_moves() -> bool:
	## The complete course: true when a move of his has just arrived.
	var keys: String = checklist.follow(arena)
	if keys.is_empty():
		return false
	_wait = AGAIN_SEC
	if keys in checklist.made:
		card.say("You have done that one. Look at the pad.")
		return true
	checklist.made.append(keys)
	card.show_moves(checklist)
	complete = checklist.next().is_empty()
	if complete:
		_finish_position()
	else:
		progress.mark_moves(entry()["id"], checklist.made)
		card.say(LocalText.message("✓  %d of %d. Next one!") % [checklist.made.size(), checklist.rows.size()], PracticeCard.DONE)
	return true


func _finish_position() -> void:
	progress.mark(entry()["id"])
	_wait = NEXT_SEC
	card.say("✓  That is all of this position! Choose the next one.", PracticeCard.DONE)


func _count() -> void:
	## One more repetition done; the last one ends the lesson.
	complete = true
	reps += 1
	card.show_reps(reps)
	_wait = TAP_REST_SEC if arena.bout_finished else AGAIN_SEC
	if reps < PracticeLessons.REPS:
		card.say(LocalText.message("✓  %d of %d. Again!") % [reps, PracticeLessons.REPS], PracticeCard.DONE)
		return
	progress.mark(entry()["id"])
	_wait = maxf(_wait, NEXT_SEC)
	card.say(_what_comes_next(), PracticeCard.DONE)


func _what_comes_next() -> String:
	if PracticeLessons.all()[lesson + 1].has("every"):
		return "✓  That was the basic course! Now choose a position and learn all of it."
	return LocalText.message("✓  You got it! Next: %s") % title_of(lesson + 1)


func _failed(state: String, delta: float) -> bool:
	## Red got out, he tapped, or it was some other move: says so, and the pair goes back.
	if arena.bout_finished:
		card.say("You tapped. Try again.")
		return true
	if entry().get("rule", "") != "slip" and PracticeRules.slipped_away(arena):
		card.say("Red slipped away. Try again.")
		return true
	var lost: bool = not arena.is_transitioning and PracticeLessons.strayed(entry(), state, arena.blue_track) and not entry().has("red_slot")
	_stray = _stray + delta if lost else 0.0
	if _stray < STRAY_SEC:
		return false
	card.say("That was another move. Look at the pad and try again.")
	return true


func _red_attacks(state: String) -> void:
	## Red tries the lesson's move every RED_SEC.
	if state.begins_with("SUBMIT_"):
		return  # Red's hold is on: the chase decides
	if arena.is_transitioning:
		_call_the_moment()
		return
	if state != PracticeLessons.start_state(entry()) or arena.blue_track != ("B" if entry().get("bottom", false) else "A"):
		card.say("Red got through. Watch the start of the move.")
		_wait = AGAIN_SEC
	elif elapsed >= RED_SEC:
		arena.trigger_red_action(str(entry()["red_slot"]))
		elapsed = 0.0
	else:
		card.say("Get ready…")


func _call_the_moment() -> void:
	## Red is on the way: when to answer, and with what. In the reversal lesson a mere block says so,
	## and the pair goes back with fresh stamina.
	var slow: bool = entry().has("slow")
	if arena.pending_slot == TransitionDefense.BLOCK_SLOT:
		if slow:
			card.say("That only blocked it. R2 and RS go together.")
			_wait = AGAIN_SEC
	elif slow and not TransitionDefense.reversal_open(arena):
		card.say("Too late.")
	elif arena.transition_by_red:
		var keys: String = PracticeLessons.rows(entry())[0]["keys"]
		card.say(LocalText.message("Now!") + "   " + keys)


## Lesson browser ---------------------------------------------------------


func open_list(at: int = lesson) -> void:
	## The drill keeps running behind the list (operator 04/12/2026: "não
	## deveria travar o game"); the D-pad is not used by the fight.
	list_open = true
	card.open_menu(at, progress)


func close_list() -> void:
	list_open = false
	card.close_menu()
	if complete and _wait < 0.0:
		_repeat()  # it was over when the list opened
		return
	_show_card()
	_light(arena.state_machine.current_state)


func _repeat() -> void:
	progress.forget_moves(entry()["id"])
	select(lesson)


func _unhandled_input(event: InputEvent) -> void:
	if not (event is InputEventJoypadButton and event.pressed):
		return
	var button: int = event.button_index
	if (_list_button(button) if list_open else not get_tree().paused and _lesson_button(button)):
		get_viewport().set_input_as_handled()


func _list_button(button: int) -> bool:
	match button:
		JOY_BUTTON_DPAD_UP:
			card.menu.move(-1)
		JOY_BUTTON_DPAD_DOWN:
			card.menu.move(1)
		JOY_BUTTON_DPAD_LEFT:
			card.menu.switch_group(-1)
		JOY_BUTTON_DPAD_RIGHT:
			card.menu.switch_group(1)
		JOY_BUTTON_LEFT_SHOULDER:
			card.menu.switch_course(-1)
		JOY_BUTTON_RIGHT_SHOULDER:
			card.menu.switch_course(1)
		JOY_BUTTON_A:
			select(card.menu.chosen())
		JOY_BUTTON_B:
			close_list()
		_:
			return false
	return true


func _lesson_button(button: int) -> bool:
	match button:
		JOY_BUTTON_DPAD_LEFT:
			select(lesson - 1)
		JOY_BUTTON_DPAD_RIGHT:
			select(lesson + 1)
		JOY_BUTTON_DPAD_UP:
			_repeat()
		JOY_BUTTON_DPAD_DOWN:
			open_list()
		_:
			return false
	return true
