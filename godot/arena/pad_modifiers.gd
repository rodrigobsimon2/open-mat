class_name PadModifiers
extends RefCounted
## Shoulder/trigger modifiers and sticks of any pad, and of the keys that play one
## (KeyboardPad, operator 19/12/2026).
## Example: if PadModifiers.r1_held(): arena._trigger_action("r1")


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


static func r2_held() -> bool:
	## The right trigger pulled on any pad (the strength gym's repetitions, GymSession).
	if KeyboardPad.trigger(true) or PhonePad.pressed("r2"):
		return true
	for dev: int in Input.get_connected_joypads():
		var trig: float = Input.get_joy_axis(dev, JOY_AXIS_TRIGGER_RIGHT)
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
	var phone := PhonePad.left if axis_x == JOY_AXIS_LEFT_X else PhonePad.right
	if phone != Vector2.ZERO:
		return phone
	var keys: Vector2 = KeyboardPad.stick(axis_x == JOY_AXIS_LEFT_X)
	if keys != Vector2.ZERO:
		return keys
	for dev: int in Input.get_connected_joypads():
		if not Input.is_joy_known(dev):
			continue
		var value: Vector2 = Vector2(Input.get_joy_axis(dev, axis_x), Input.get_joy_axis(dev, axis_y))
		if absf(value.x + 1.0) < 0.01 and absf(value.y + 1.0) < 0.01:
			continue
		return value.limit_length() if value.length() <= 1.45 else Vector2.ZERO
	return Vector2.ZERO
