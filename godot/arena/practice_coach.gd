class_name PracticeCoach
extends Node
## Learn to Play: guided drills on the arena's normal movement, routes and contest. What a lesson
## asks is in PracticeLessons.TABLE, what ends a repetition in PracticeRules, the screen in
## PracticeCard. Each lesson is one move done REPS times (operator 28/12/2026: "coloque para repetir
## o mesmo movimento 3x"): the pair goes back to the start by itself, some other move is said to be
## another one, and after the last repetition the next lesson comes.
## D-pad: ◀ ▶ change lesson, ▲ starts it over, ▼ opens the browser (◀ ▶ concept, ▲ ▼ lesson, ✕
## start, ○ close). The first repetition starts as a cut at the centre of the arena
## (PracticeDrills.stage), the others with no black card.
## Example: coach.select(PracticeLessons.index("double_leg"))

## v3: the lessons are other ones since 29/12/2026 and go by name.
const SAVE_KEY: String = "done_v3"
const SAVE_PATH: String = "user://learn_to_play.cfg"
## Seconds between things, calibration: the next repetition, the next lesson, how long another
## position stands before it is called another move, and how often Red attacks in a defence drill.
const AGAIN_SEC: float = 1.3
const NEXT_SEC: float = 3.5
const STRAY_SEC: float = 1.0
const RED_SEC: float = 2.0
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
## Completed lessons (id -> true), kept in SAVE_PATH; "" disables saving.
var done: Dictionary = {}
var save_path: String = SAVE_PATH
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
	_load_done()
	select(0)


static func title_of(index: int) -> String:
	return LocalText.message(str(PracticeLessons.TABLE[index]["title"]))


func entry() -> Dictionary:
	return PracticeLessons.TABLE[lesson]


func is_free() -> bool:
	return entry()["id"] == PracticeLessons.FREE


func select(index: int) -> void:
	## Starts a lesson from its first repetition.
	if list_open:
		close_list()
	lesson = wrapi(index, 0, PracticeLessons.TABLE.size())
	reps = 0
	# A lesson shows the one clip it talks about, on the command everybody has.
	arena.ground.enabled = is_free()
	arena.loadout = _own_moves if is_free() else MoveLoadout.new()
	card.show_lesson(entry(), PracticeLessons.rows(entry(), arena.loadout), done)
	stage(true)


func stage(cut: bool) -> void:
	## Puts the pair where the lesson starts, with fresh stamina.
	PracticeDrills.stage(
		arena, PracticeLessons.start_state(entry()), bool(entry().get("bottom", false)),
		PracticeLessons.distance(entry(), reps), title_of(lesson), cut
	)
	if entry().get("rule", "") == "slip":
		arena._begin_contest(true)
	_begin_rep()
	card.light(PracticeLessons.start_state(entry()))


func _begin_rep() -> void:
	visited = {}
	start_position = arena.fighter_a.global_position
	elapsed = 0.0
	held = 0.0
	complete = false
	_wait = -1.0
	_stray = 0.0
	card.show_reps(reps)
	card.say("")


func _physics_process(delta: float) -> void:
	if list_open or get_tree().paused:
		return  # the browser takes the card; the arena itself keeps running
	card.chase(arena.submission_minigame.active)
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


func _go_on() -> void:
	## After the pause: the next lesson, or the pair back for the next repetition.
	if reps >= PracticeLessons.REPS:
		select(lesson + 1)
	elif entry().get("rule", "") == "walk":
		_begin_rep()
	else:
		stage(false)


func _roll_again(delta: float) -> void:
	elapsed = elapsed + delta if arena.bout_finished else 0.0
	if elapsed >= TAP_REST_SEC:
		stage(true)


func _watch(delta: float) -> void:
	var state: String = arena.state_machine.current_state
	if not arena.is_transitioning:
		visited[state] = true
		card.light(state)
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


func _count() -> void:
	## One more repetition done; the last one ends the lesson.
	complete = true
	reps += 1
	card.show_reps(reps)
	_wait = TAP_REST_SEC if arena.bout_finished else AGAIN_SEC
	if reps < PracticeLessons.REPS:
		card.say(LocalText.message("✓  %d of %d. Again!") % [reps, PracticeLessons.REPS], PracticeCard.DONE)
		return
	mark_done(entry()["id"])
	_wait = maxf(_wait, NEXT_SEC)
	card.say(LocalText.message("✓  You got it! Next: %s") % title_of(wrapi(lesson + 1, 0, PracticeLessons.TABLE.size())), PracticeCard.DONE)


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
		if arena.transition_by_red:
			card.say("Now!")
		return
	if state != PracticeLessons.start_state(entry()) or arena.blue_track != ("B" if entry().get("bottom", false) else "A"):
		card.say("Red got through. Watch the start of the move.")
		_wait = AGAIN_SEC
	elif elapsed >= RED_SEC:
		arena.trigger_red_action(str(entry()["red_slot"]))
		elapsed = 0.0
	else:
		card.say("Get ready…")


## Lesson browser ---------------------------------------------------------


func open_list() -> void:
	## The drill keeps running behind the list (operator 04/12/2026: "não
	## deveria travar o game"); the D-pad is not used by the fight.
	list_open = true
	card.open_menu(lesson, done)


func close_list() -> void:
	list_open = false
	card.close_menu()
	card.show_lesson(entry(), PracticeLessons.rows(entry(), arena.loadout), done)
	card.light(arena.state_machine.current_state)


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
			select(lesson)
		JOY_BUTTON_DPAD_DOWN:
			open_list()
		_:
			return false
	return true


## Progress ---------------------------------------------------------------


func mark_done(id: String) -> void:
	if done.has(id):
		return
	done[id] = true
	if save_path.is_empty():
		return
	var file: ConfigFile = ConfigFile.new()
	file.set_value("learn_to_play", SAVE_KEY, done.keys())
	file.save(save_path)


func _load_done() -> void:
	if save_path.is_empty():
		return
	var file: ConfigFile = ConfigFile.new()
	if file.load(save_path) != OK:
		return
	for id: Variant in file.get_value("learn_to_play", SAVE_KEY, []):
		if PracticeLessons.index(str(id)) >= 0:
			done[str(id)] = true
