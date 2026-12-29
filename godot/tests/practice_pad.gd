extends RefCounted
## The player's hands in the Learn to Play suites: the gesture a card asks for, done on the pad, and
## the move played to its end.
## Example: var pad = PRACTICE_PAD.new(arena, coach); pad.gesture("L2 + RS ↑"); pad.settle()

const HOLDS: Dictionary = {
	"L1": "grapple_major_mod", "L2": "grapple_takedown_mod", "R1": "grapple_r1_mod"
}
const PRESSES: Dictionary = {
	"R3": "grapple_submission", "○": "grapple_escape", "R2": "grapple_block"
}
const FRAME: float = 1.0 / 60.0

var arena: GrapplingArena
var coach: PracticeCoach


func _init(mat: GrapplingArena, teacher: PracticeCoach) -> void:
	arena = mat
	coach = teacher


func button(index: JoyButton) -> void:
	var event: InputEventJoypadButton = InputEventJoypadButton.new()
	event.pressed = true
	event.button_index = index
	coach._unhandled_input(event)


func press(action: String, pressed: bool) -> void:
	var event: InputEventAction = InputEventAction.new()
	event.action = action
	event.pressed = pressed
	Input.parse_input_event(event)
	Input.flush_buffered_events()


func gesture(keys: String) -> void:
	var asked: Dictionary = PadDemo.parse(keys)
	for held: String in asked["held"]:
		press(HOLDS[held], true)
	if asked["act"] == "RS":
		arena.stick_gesture.armed = true
		ArenaControls.flick_move(arena, asked["way"])
	else:
		press(PRESSES[asked["act"]], true)
		ArenaControls.poll(arena, FRAME)
		press(PRESSES[asked["act"]], false)
		ArenaControls.poll(arena, FRAME)
	for held: String in asked["held"]:
		press(HOLDS[held], false)


func settle() -> void:
	## Plays what is under way to its end and lets the coach look.
	var guard: int = 0
	look()
	while arena.standing_entry.active() and guard < 200:
		guard += 1
		arena.fighter_b.advance_pose(FRAME)
		arena.fighter_a.advance_pose(FRAME)
		if arena.standing_entry.advance():
			arena._finish_standing_entry()
	while arena.is_transitioning and guard < 210:
		guard += 1
		var length: float = arena.fighter_a.anim_player.current_animation_length + 0.01
		arena.fighter_b.advance_pose(length)
		arena.fighter_a.advance_pose(length)
	look()


func look(seconds: float = FRAME) -> void:
	coach._physics_process(seconds)
