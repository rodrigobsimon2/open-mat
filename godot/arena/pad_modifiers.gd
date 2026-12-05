class_name PadModifiers
extends RefCounted
## Controller-only shoulder/trigger modifiers for RS gestures (no keyboard path).
## Example: if PadModifiers.r1_held(): arena._trigger_action("r1", rs)


## Face buttons without L1 (ControlScheme): □ and △ are the two standing
## grips, ○ lets go, ✕ does nothing. Before 03/12/2026 ✕ alone attacked and □
## alone moved on the ground too, on top of the L1 and RS versions.
const GRIP_PREFIX: String = "grip:"
const QUICK_MOVES: Dictionary[String, String] = {
	"submission_square": "grip:minor",
	"submission_triangle": "grip:major",
	"submission_cross": "",
	"submission_circle": "escape",
}


static func l1_held() -> bool:
	return Input.is_action_pressed("grapple_major_mod") or _button_on_any_pad(JOY_BUTTON_LEFT_SHOULDER)


static func r1_held() -> bool:
	return Input.is_action_pressed("grapple_r1_mod") or _button_on_any_pad(JOY_BUTTON_RIGHT_SHOULDER)


static func l2_held() -> bool:
	if Input.is_action_pressed("grapple_takedown_mod"):
		return true
	for dev: int in Input.get_connected_joypads():
		var trig: float = Input.get_joy_axis(dev, JOY_AXIS_TRIGGER_LEFT)
		# Ignore uninitialized resting value -1.0; require an intentional pull > 0.55.
		if trig > 0.55 and trig <= 1.05:
			return true
	return false


static func _button_on_any_pad(button: JoyButton) -> bool:
	for dev: int in Input.get_connected_joypads():
		if Input.is_joy_button_pressed(dev, button):
			return true
	return false


static func stick(axis_x: JoyAxis, axis_y: JoyAxis) -> Vector2:
	## First known pad's stick; skips the uninitialized (-1, -1) rest and bogus reads.
	## Example: PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y)
	for dev: int in Input.get_connected_joypads():
		if not Input.is_joy_known(dev):
			continue
		var value: Vector2 = Vector2(Input.get_joy_axis(dev, axis_x), Input.get_joy_axis(dev, axis_y))
		if absf(value.x + 1.0) < 0.01 and absf(value.y + 1.0) < 0.01:
			continue
		return value.limit_length() if value.length() <= 1.45 else Vector2.ZERO
	return Vector2.ZERO


static func submission_slot(held: Array[bool], quick_moves: bool = false) -> String:
	## L1 + a newly pressed face button picks one submission slot; held buttons do not repeat.
	var actions: PackedStringArray = ["submission_cross", "submission_triangle", "submission_circle", "submission_square"]
	var page: int = ControlScheme.PAGE_SIZE if l2_held() else 0  # L1 + L2 + face: second page
	var selected: String = ""
	for index: int in range(actions.size()):
		var pressed: bool = Input.is_action_pressed(actions[index])
		if pressed and not held[index] and selected == "":
			if l1_held():
				selected = ControlScheme.SUB_SLOTS[page + index]
			elif quick_moves:
				selected = QUICK_MOVES[actions[index]]
		held[index] = pressed
	return selected
