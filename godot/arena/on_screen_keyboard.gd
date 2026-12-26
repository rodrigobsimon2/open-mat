class_name OnScreenKeyboard
extends PanelContainer
## Controller QWERTY keyboard for the Create A Fighter name fields.
## D-pad / left stick move, ✕ types the key, □ deletes, △ space, L1/R1 switch field,
## START or the DONE key closes (○ closes too). Typing goes straight into the LineEdit.
## Example: OnScreenKeyboard.open(self, [first_edit, last_edit], 0)

signal closed

const ROWS: Array = [
	["1", "2", "3", "4", "5", "6", "7", "8", "9", "0"],
	["Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P"],
	["A", "S", "D", "F", "G", "H", "J", "K", "L", "-"],
	["Z", "X", "C", "V", "B", "N", "M", "'", ".", "DEL"],
	["SHIFT", "SPACE", NEXT_FIELD, "DONE"],
]
## Key that moves to the next field (operator 29/11/2026: last name and
## nickname could not be reached; L1 / R1 alone was easy to miss).
const NEXT_FIELD: String = "NEXT FIELD"
const FIELD_CAPTIONS: PackedStringArray = ["FIRST NAME", "LAST NAME", "NICKNAME"]
const KEY_SIZE: Vector2 = Vector2(64.0, 56.0)
const WIDE_KEYS: Dictionary = {"SHIFT": 2, "SPACE": 3, "NEXT FIELD": 3, "DONE": 2}

var fields: Array[LineEdit] = []
var field_index: int = 0
var cursor: Vector2i = Vector2i(0, 1)
var lowercase: bool = false
var title_label: Label
var _keys: Array = []  # rows of Button


static func open(parent: Control, edits: Array[LineEdit], start: int = 0) -> OnScreenKeyboard:
	var keyboard: OnScreenKeyboard = OnScreenKeyboard.new()
	keyboard.fields = edits
	keyboard.field_index = clampi(start, 0, edits.size() - 1)
	parent.add_child(keyboard)
	return keyboard


func _ready() -> void:
	# While it is open the real keyboard types (KeyboardPad stands aside).
	add_to_group(KeyboardPad.GROUP_TYPING)
	## Hallmark redesign (07/12/2026): a desk panel, keys on PAPER_3 and the
	## key under the cursor on the cream plate; captions in sentence case.
	add_theme_stylebox_override("panel", UiTokens.box(UiTokens.PAPER_2, UiTokens.RULE, UiTokens.RULE_WIDTH, UiTokens.SPACE_LG))
	var stack: VBoxContainer = VBoxContainer.new()
	stack.add_theme_constant_override("separation", 8)
	add_child(stack)
	title_label = UiTokens.text("", UiTokens.BODY, UiTokens.INK, 500)
	title_label.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
	stack.add_child(title_label)
	for row: Array in ROWS:
		var line: HBoxContainer = HBoxContainer.new()
		line.alignment = BoxContainer.ALIGNMENT_CENTER
		line.add_theme_constant_override("separation", 6)
		stack.add_child(line)
		var buttons: Array = []
		for key: String in row:
			var button: Button = Button.new()
			button.text = key if key.length() == 1 else LocalText.label(key)
			button.auto_translate_mode = Node.AUTO_TRANSLATE_MODE_DISABLED
			button.focus_mode = Control.FOCUS_NONE
			button.custom_minimum_size = Vector2(KEY_SIZE.x * WIDE_KEYS.get(key, 1), KEY_SIZE.y)
			button.add_theme_font_override("font", UiTokens.body_font(600))
			button.add_theme_font_size_override("font_size", UiTokens.BODY if key.length() == 1 or WIDE_KEYS.has(key) else UiTokens.CAPTION)
			button.pressed.connect(press.bind(key))
			line.add_child(button)
			buttons.append(button)
		_keys.append(buttons)
	var hint: RichTextLabel = UiKit.prompt_bar([["✕", "Type"], ["□", "Delete"], ["△", "Space"], ["L1 R1", "Change field"], ["OPTIONS", "Done"], ["○", "Done"]], UiTokens.CAPTION)
	stack.add_child(hint)
	reset_size()
	position = (Vector2(1920.0, 1080.0) - size) * 0.5 + Vector2(0.0, 120.0)
	_refresh()


func fields_text() -> String:
	## Every field with its text; the one being typed is marked and has the caret.
	var lines: PackedStringArray = PackedStringArray()
	for index: int in range(fields.size()):
		var caption: String = FIELD_CAPTIONS[index] if index < FIELD_CAPTIONS.size() else "NAME"
		var active: bool = index == field_index
		lines.append("%s %s:  %s%s" % ["▶" if active else "   ", LocalText.label(caption), fields[index].text, "_" if active else ""])
	return "\n".join(lines)


func current_field() -> LineEdit:
	return fields[field_index] if not fields.is_empty() else null


func move(step: Vector2i) -> void:
	cursor.y = posmod(cursor.y + step.y, ROWS.size())
	var width: int = ROWS[cursor.y].size()
	if step.y != 0:
		cursor.x = mini(cursor.x, width - 1) if width == ROWS[0].size() else clampi(cursor.x * width / ROWS[0].size(), 0, width - 1)
	cursor.x = posmod(cursor.x + step.x, width)
	UiAudio.cue(UiAudio.Cue.FOCUS)
	_refresh()


func press(key: String) -> void:
	var edit: LineEdit = current_field()
	if edit == null:
		return
	UiAudio.cue(UiAudio.Cue.CONFIRM)
	match key:
		"DEL":
			edit.text = edit.text.left(maxi(edit.text.length() - 1, 0))
		"SPACE":
			_type(" ")
		"SHIFT":
			lowercase = not lowercase
		NEXT_FIELD:
			switch_field(1)
			return
		"DONE":
			close()
			return
		_:
			_type(key.to_lower() if lowercase else key)
	_refresh()


func _type(text: String) -> void:
	var edit: LineEdit = current_field()
	if edit.max_length > 0 and edit.text.length() >= edit.max_length:
		UiAudio.cue(UiAudio.Cue.LOCKED)
		return
	edit.text += text
	edit.caret_column = edit.text.length()


func switch_field(step: int) -> void:
	UiAudio.cue(UiAudio.Cue.SWITCH)
	field_index = posmod(field_index + step, fields.size())
	_refresh()


func close() -> void:
	for field: LineEdit in fields:
		field.modulate = Color.WHITE
	closed.emit()
	queue_free()


func type_key(event: InputEventKey) -> void:
	## A real keyboard writes straight into the field (operator 19/12/2026): letters as
	## typed, Backspace deletes, Tab changes field, Enter or Esc closes.
	## Example: board.type_key(key_event_of_a)
	match event.keycode:
		KEY_BACKSPACE:
			press("DEL")
		KEY_TAB:
			switch_field(-1 if event.shift_pressed else 1)
		KEY_ENTER, KEY_KP_ENTER, KEY_ESCAPE:
			UiAudio.cue(UiAudio.Cue.BACK if event.keycode == KEY_ESCAPE else UiAudio.Cue.CONFIRM)
			close()
		_:
			if event.unicode >= 32:
				UiAudio.cue(UiAudio.Cue.FOCUS)
				_type(char(event.unicode))
				_refresh()


func _input(event: InputEvent) -> void:
	if event is InputEventKey:
		if event.pressed:
			type_key(event as InputEventKey)
		get_viewport().set_input_as_handled()
		return
	if not (event is InputEventJoypadButton or event is InputEventJoypadMotion):
		return
	var handled: bool = true
	if event.is_action_pressed(&"ui_up", true):
		move(Vector2i(0, -1))
	elif event.is_action_pressed(&"ui_down", true):
		move(Vector2i(0, 1))
	elif event.is_action_pressed(&"ui_left", true):
		move(Vector2i(-1, 0))
	elif event.is_action_pressed(&"ui_right", true):
		move(Vector2i(1, 0))
	elif _pad(event, JOY_BUTTON_X):
		press("DEL")
	elif _pad(event, JOY_BUTTON_Y):
		press("SPACE")
	elif _pad(event, JOY_BUTTON_LEFT_SHOULDER):
		switch_field(-1)
	elif _pad(event, JOY_BUTTON_RIGHT_SHOULDER):
		switch_field(1)
	elif _pad(event, JOY_BUTTON_START) or event.is_action_pressed(&"ui_cancel"):
		UiAudio.cue(UiAudio.Cue.BACK if event.is_action_pressed(&"ui_cancel") else UiAudio.Cue.CONFIRM)
		close()
	elif event.is_action_pressed(&"ui_accept"):
		press(ROWS[cursor.y][cursor.x])
	elif event is InputEventJoypadMotion or event is InputEventMouseMotion:
		handled = false
	else:
		handled = event is InputEventJoypadButton
	if handled:
		get_viewport().set_input_as_handled()


static func _pad(event: InputEvent, button: JoyButton) -> bool:
	return event is InputEventJoypadButton and event.pressed and (event as InputEventJoypadButton).button_index == button


func _refresh() -> void:
	if title_label == null:
		return
	title_label.text = fields_text()
	for row: int in range(_keys.size()):
		for column: int in range(_keys[row].size()):
			var button: Button = _keys[row][column]
			var key: String = ROWS[row][column]
			if key.length() == 1:
				button.text = key.to_lower() if lowercase else key
			_paint_key(button, Vector2i(column, row) == cursor)
	for index: int in range(fields.size()):
		fields[index].modulate = Color.WHITE


static func _paint_key(button: Button, on: bool) -> void:
	## Cream plate and dark ink on the key under the cursor; PAPER_3 otherwise.
	var look: StyleBoxFlat = UiTokens.box(UiTokens.ACCENT if on else UiTokens.PAPER_3)
	for state: String in ["normal", "hover", "pressed", "focus", "disabled"]:
		button.add_theme_stylebox_override(state, look)
	var ink: Color = UiTokens.ACCENT_INK if on else UiTokens.INK
	for role: String in ["font_color", "font_hover_color", "font_pressed_color", "font_focus_color"]:
		button.add_theme_color_override(role, ink)
