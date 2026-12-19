class_name KeyboardPad
extends RefCounted
## Keyboard and mouse played as a controller (operator 19/12/2026: "adicione controles
## para teclado + mouse ou só teclado, eu quero que o teclado tenha uma experiência
## maneira também"). Every key and mouse button stands for one pad input and is sent on
## as a controller event from DEVICE, so the rest of the game still only reads a pad;
## the sticks and triggers are also kept here for PadModifiers. GamePreferences feeds
## read() and tick(). The table can be changed in OPTIONS → KEYS (KeyBindingsPanel).
## Example: KeyboardPad.stick(true) -> Vector2(0, -1) while W is held

## The pad the keys play; no real pad gets this number.
const DEVICE: int = 14
## Every pad input, in the order OPTIONS → KEYS lists them. The names are PadGlyphs'.
const INPUTS: PackedStringArray = [
	"cross", "circle", "square", "triangle", "l1", "r1", "l2", "r2", "l3", "r3", "options",
	"ls_up", "ls_left", "ls_down", "ls_right", "rs_up", "rs_left", "rs_down", "rs_right",
	"dpad_up", "dpad_left", "dpad_down", "dpad_right",
]
const BUTTONS: Dictionary = {
	"cross": JOY_BUTTON_A, "circle": JOY_BUTTON_B, "square": JOY_BUTTON_X, "triangle": JOY_BUTTON_Y,
	"l1": JOY_BUTTON_LEFT_SHOULDER, "r1": JOY_BUTTON_RIGHT_SHOULDER,
	"l3": JOY_BUTTON_LEFT_STICK, "r3": JOY_BUTTON_RIGHT_STICK, "options": JOY_BUTTON_START,
	"dpad_up": JOY_BUTTON_DPAD_UP, "dpad_down": JOY_BUTTON_DPAD_DOWN,
	"dpad_left": JOY_BUTTON_DPAD_LEFT, "dpad_right": JOY_BUTTON_DPAD_RIGHT,
}
const TRIGGERS: Dictionary = {"l2": JOY_AXIS_TRIGGER_LEFT, "r2": JOY_AXIS_TRIGGER_RIGHT}
## Stick half-axes: the axis, then the input that pulls it the other way.
const STICKS: Dictionary = {
	"ls_up": [JOY_AXIS_LEFT_Y, "ls_down"], "ls_down": [JOY_AXIS_LEFT_Y, "ls_up"],
	"ls_left": [JOY_AXIS_LEFT_X, "ls_right"], "ls_right": [JOY_AXIS_LEFT_X, "ls_left"],
	"rs_up": [JOY_AXIS_RIGHT_Y, "rs_down"], "rs_down": [JOY_AXIS_RIGHT_Y, "rs_up"],
	"rs_left": [JOY_AXIS_RIGHT_X, "rs_right"], "rs_right": [JOY_AXIS_RIGHT_X, "rs_left"],
}
## Calibração minha (19/12/2026): WASD walks, IJKL is the right stick, the arrows are the
## D-pad of the menus; Q and E are the modifiers under the walking hand.
const DEFAULT_KEYS: Dictionary = {
	"cross": KEY_SPACE, "circle": KEY_BACKSPACE, "square": KEY_R, "triangle": KEY_T,
	"l1": KEY_Q, "r1": KEY_U, "l2": KEY_E, "r2": KEY_SHIFT, "l3": KEY_F, "r3": KEY_G,
	"options": KEY_ESCAPE,
	"ls_up": KEY_W, "ls_left": KEY_A, "ls_down": KEY_S, "ls_right": KEY_D,
	"rs_up": KEY_I, "rs_left": KEY_J, "rs_down": KEY_K, "rs_right": KEY_L,
	"dpad_up": KEY_UP, "dpad_left": KEY_LEFT, "dpad_down": KEY_DOWN, "dpad_right": KEY_RIGHT,
}
## The mouse is the right hand: the wheel flicks RS, the buttons finish and defend.
const DEFAULT_MOUSE: Dictionary = {
	"r3": MOUSE_BUTTON_LEFT, "r2": MOUSE_BUTTON_RIGHT,
	"rs_up": MOUSE_BUTTON_WHEEL_UP, "rs_down": MOUSE_BUTTON_WHEEL_DOWN,
}
## Enter confirms too while no input owns it.
const CONFIRM_KEYS: PackedInt32Array = [KEY_ENTER, KEY_KP_ENTER]
const WHEEL: PackedInt32Array = [
	MOUSE_BUTTON_WHEEL_UP, MOUSE_BUTTON_WHEEL_DOWN, MOUSE_BUTTON_WHEEL_LEFT, MOUSE_BUTTON_WHEEL_RIGHT,
]
## How long a wheel notch or a menu right-click holds its input.
const PULSE_SEC: float = 0.1
## Mouse travel that is a full tilt of RS, in screen units of 1080p (calibração minha).
const MOUSE_RADIUS: float = 110.0
## A still mouse lets RS go back to rest: after this long, at this speed.
const MOUSE_REST_SEC: float = 0.06
const MOUSE_RETURN_PER_SEC: float = 9.0
const GROUP_PLAY: StringName = &"pause_menu"
const GROUP_TYPING: StringName = &"typing"
const SECTION_KEYS: String = "keys"
const SECTION_MOUSE: String = "mouse"

## Input → physical key code, and input → mouse button (only some have one).
static var keys: Dictionary = DEFAULT_KEYS.duplicate()
static var mouse: Dictionary = DEFAULT_MOUSE.duplicate()
## The input OPTIONS → KEYS is waiting a key or mouse button for ("" none).
static var capture_for: String = ""
static var _held: Dictionary = {}
static var _pulses: Dictionary = {}
static var _mouse_stick: Vector2 = Vector2.ZERO
static var _mouse_quiet: float = 0.0
static var _hold_until_msec: int = 0


static func read(event: InputEvent, tree: SceneTree) -> void:
	## One event from the window. Example: KeyboardPad.read(event, get_tree())
	if event is InputEventKey:
		_read_key(event as InputEventKey, tree)
	elif event is InputEventMouseButton:
		_read_button(event as InputEventMouseButton, tree)
	elif event is InputEventMouseMotion:
		_read_motion(event as InputEventMouseMotion, tree)


static func playing(tree: SceneTree) -> bool:
	## A fight, a walk or a gym is on (each has a PauseMenu) and not paused: the mouse is
	## the right hand there, and a pointer everywhere else.
	return not tree.paused and tree.get_first_node_in_group(GROUP_PLAY) != null


static func typing(tree: SceneTree) -> bool:
	return tree.get_first_node_in_group(GROUP_TYPING) != null


static func stick(left: bool) -> Vector2:
	## The stick the keys (and, on the right, the mouse) hold. Example: stick(false)
	var side: String = "ls" if left else "rs"
	var value: Vector2 = Vector2(
		float(_held.has(side + "_right")) - float(_held.has(side + "_left")),
		float(_held.has(side + "_down")) - float(_held.has(side + "_up"))
	)
	return (value if left else value + _mouse_stick).limit_length()


static func trigger(right: bool) -> bool:
	return _held.has("r2" if right else "l2")


static func hold_mouse() -> void:
	## Called every tick of a submission chase: the mouse keeps RS where it was pushed
	## instead of letting it go back to rest, as a thumb holds a stick.
	_hold_until_msec = Time.get_ticks_msec() + 200


static func tick(delta: float) -> void:
	for id: String in _pulses.keys():
		_pulses[id] -= delta
		if _pulses[id] <= 0.0:
			_pulses.erase(id)
			_hold(id, false)
	_mouse_quiet += delta
	if _mouse_quiet > MOUSE_REST_SEC and Time.get_ticks_msec() > _hold_until_msec:
		_mouse_stick = _mouse_stick.move_toward(Vector2.ZERO, MOUSE_RETURN_PER_SEC * delta)


static func release_all() -> void:
	## The window lost the keyboard: no key stays down.
	for id: String in _held.keys():
		_hold(id, false)
	_pulses.clear()
	_mouse_stick = Vector2.ZERO


static func input_of_key(code: int) -> String:
	## Example: input_of_key(KEY_W) -> "ls_up"
	var id: Variant = keys.find_key(code)
	if id != null:
		return str(id)
	return "cross" if code in CONFIRM_KEYS else ""


static func bind_key(id: String, code: int) -> void:
	## `id` takes the key; the input that had it gets the one `id` leaves.
	## Example: KeyboardPad.bind_key("r3", KEY_H)
	_trade(keys, id, code)


static func bind_mouse(id: String, button: int) -> void:
	_trade(mouse, id, button)


static func _trade(table: Dictionary, id: String, value: int) -> void:
	if not id in INPUTS:
		push_error("Unknown pad input '%s'; expected one of KeyboardPad.INPUTS" % id)
		return
	var other: Variant = table.find_key(value)
	if other != null and other != id:
		if table.has(id):
			table[other] = table[id]
		else:
			table.erase(other)
	table[id] = value
	release_all()


static func reset() -> void:
	keys = DEFAULT_KEYS.duplicate()
	mouse = DEFAULT_MOUSE.duplicate()
	release_all()


static func load_from(preferences: ConfigFile) -> void:
	reset()
	for id: String in INPUTS:
		if preferences.has_section_key(SECTION_KEYS, id):
			keys[id] = int(preferences.get_value(SECTION_KEYS, id))
	if not preferences.has_section(SECTION_MOUSE):
		return
	mouse.clear()
	for id: String in preferences.get_section_keys(SECTION_MOUSE):
		if id in INPUTS:
			mouse[id] = int(preferences.get_value(SECTION_MOUSE, id))


static func save_to(preferences: ConfigFile) -> void:
	for section: String in [SECTION_KEYS, SECTION_MOUSE]:
		if preferences.has_section(section):
			preferences.erase_section(section)
	for id: String in keys:
		preferences.set_value(SECTION_KEYS, id, keys[id])
	# An empty section is not written: the mark keeps "no mouse button" from reading as
	# "never saved".
	preferences.set_value(SECTION_MOUSE, "saved", true)
	for id: String in mouse:
		preferences.set_value(SECTION_MOUSE, id, mouse[id])


static func _read_key(event: InputEventKey, tree: SceneTree) -> void:
	if event.echo or typing(tree):
		return
	var code: int = event.physical_keycode if event.physical_keycode != KEY_NONE else event.keycode
	if not capture_for.is_empty():
		if event.pressed:
			bind_key(capture_for, code)
			capture_for = ""
		tree.root.set_input_as_handled()
		return
	var id: String = input_of_key(code)
	if id.is_empty():
		return
	_hold(id, event.pressed)
	tree.root.set_input_as_handled()


static func _read_button(event: InputEventMouseButton, tree: SceneTree) -> void:
	if not capture_for.is_empty():
		if event.pressed:
			bind_mouse(capture_for, event.button_index)
			capture_for = ""
		tree.root.set_input_as_handled()
		return
	if not playing(tree):
		_point(event)
		return
	var id: Variant = mouse.find_key(event.button_index)
	if id == null:
		return
	if event.button_index in WHEEL:
		_pulse(str(id))
	else:
		_hold(str(id), event.pressed)


static func _point(event: InputEventMouseButton) -> void:
	## In a menu the left button presses what it is over (the Button itself does that),
	## the right one goes back and the wheel walks the list.
	if not event.pressed:
		var id: Variant = mouse.find_key(event.button_index)
		if id != null:
			_hold(str(id), false)  # pressed in play, let go after the pause opened
		return
	match event.button_index:
		MOUSE_BUTTON_RIGHT:
			_pulse("circle")
		MOUSE_BUTTON_WHEEL_UP:
			_pulse("dpad_up")
		MOUSE_BUTTON_WHEEL_DOWN:
			_pulse("dpad_down")


static func _read_motion(event: InputEventMouseMotion, tree: SceneTree) -> void:
	if playing(tree):
		_mouse_stick = (_mouse_stick + event.relative / MOUSE_RADIUS).limit_length()
		_mouse_quiet = 0.0
		return
	var over: Control = tree.root.gui_get_hovered_control()
	var button: BaseButton = over as BaseButton
	if button != null and button.focus_mode == Control.FOCUS_ALL and not button.disabled and not button.has_focus():
		button.grab_focus()


static func _pulse(id: String) -> void:
	_hold(id, true)
	_pulses[id] = PULSE_SEC


static func _hold(id: String, on: bool) -> void:
	if on == _held.has(id):
		return
	if on:
		_held[id] = true
	else:
		_held.erase(id)
	if BUTTONS.has(id):
		var press: InputEventJoypadButton = InputEventJoypadButton.new()
		press.device = DEVICE
		press.button_index = BUTTONS[id]
		press.pressed = on
		press.pressure = 1.0 if on else 0.0
		Input.parse_input_event(press)
	elif TRIGGERS.has(id):
		_send_axis(TRIGGERS[id], 1.0 if on else 0.0)
	else:
		var other: String = STICKS[id][1]
		var sign: float = -1.0 if id.ends_with("_up") or id.ends_with("_left") else 1.0
		_send_axis(STICKS[id][0], sign * (float(_held.has(id)) - float(_held.has(other))))


static func _send_axis(axis: JoyAxis, value: float) -> void:
	var motion: InputEventJoypadMotion = InputEventJoypadMotion.new()
	motion.device = DEVICE
	motion.axis = axis
	motion.axis_value = value
	Input.parse_input_event(motion)
