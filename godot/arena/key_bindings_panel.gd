class_name KeyBindingsPanel
extends Control
## OPTIONS → KEYS (operator 19/12/2026, remapping "entra agora"): one row per pad input
## with the key and the mouse button that play it. ✕ on a row waits for the next key or
## mouse button, which takes that input (the input that had it gets the one this row
## leaves); △ puts every key back; ○ closes.
## Example: var panel: KeyBindingsPanel = KeyBindingsPanel.new(); add_child(panel)

signal closed

const WIDTH: float = 900.0
const LIST_HEIGHT: float = 640.0
## What each pad input is called on its row, by its PlayStation and Xbox names.
const TITLES: Dictionary = {
	"cross": "Cross / A", "circle": "Circle / B", "square": "Square / X", "triangle": "Triangle / Y",
	"l1": "L1 / LB", "r1": "R1 / RB", "l2": "L2 / LT", "r2": "R2 / RT",
	"l3": "L3 / left stick click", "r3": "R3 / right stick click", "options": "Options / Menu",
	"ls_up": "Left stick up", "ls_left": "Left stick left", "ls_down": "Left stick down", "ls_right": "Left stick right",
	"rs_up": "Right stick up", "rs_left": "Right stick left", "rs_down": "Right stick down", "rs_right": "Right stick right",
	"dpad_up": "D-pad up", "dpad_left": "D-pad left", "dpad_down": "D-pad down", "dpad_right": "D-pad right",
}

var rows: Dictionary = {}
var _waiting: String = ""


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var desk: ColorRect = ColorRect.new()
	desk.color = UiTokens.PAPER
	desk.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(desk)
	var heading: Label = UiKit.screen_title("Keys")
	heading.position = Vector2(UiTokens.SAFE_X + 24.0, UiTokens.SAFE_Y + 40.0)
	add_child(heading)
	var scroll: ScrollContainer = ScrollContainer.new()
	scroll.follow_focus = true
	scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	scroll.position = Vector2(UiTokens.SAFE_X + 24.0, UiTokens.SAFE_Y + 170.0)
	scroll.size = Vector2(WIDTH + 24.0, LIST_HEIGHT)
	add_child(scroll)
	var list: VBoxContainer = VBoxContainer.new()
	list.add_theme_constant_override("separation", 0)
	scroll.add_child(list)
	for id: String in KeyboardPad.INPUTS:
		list.add_child(UiTokens.rule(WIDTH))
		var row: Button = UiKit.menu_row("", WIDTH, UiTokens.BODY)
		row.custom_minimum_size.y = 52.0
		row.pressed.connect(wait_for.bind(id))
		list.add_child(row)
		rows[id] = row
	var prompts: RichTextLabel = UiKit.prompt_bar([["✕", "Change"], ["△", "Default keys"], ["○", "Back"]])
	prompts.fit_content = false
	prompts.position = Vector2(UiTokens.SAFE_X + 24.0, 1080.0 - UiTokens.SAFE_Y - 48.0)
	prompts.size = Vector2(1100.0, 48.0)
	add_child(prompts)
	refresh()
	(rows[KeyboardPad.INPUTS[0]] as Button).grab_focus()


func _exit_tree() -> void:
	KeyboardPad.capture_for = ""


static func value_text(id: String) -> String:
	## "G + LEFT CLICK": the key of an input and, when it has one, its mouse button.
	## Example: KeyBindingsPanel.value_text("r3")
	var text: String = KeyGlyphs.key_name(KeyboardPad.keys[id])
	if KeyboardPad.mouse.has(id):
		text += " + " + LocalText.message(KeyGlyphs.mouse_name(KeyboardPad.mouse[id]))
	return text


func refresh() -> void:
	for id: String in rows:
		var value: String = LocalText.message("Press a key or a mouse button") if id == _waiting else value_text(id)
		(rows[id] as Button).text = LocalText.label("%s: %s" % [LocalText.message(TITLES[id]), value])


func wait_for(id: String) -> void:
	_waiting = id
	KeyboardPad.capture_for = id
	refresh()


func _process(_delta: float) -> void:
	if not _waiting.is_empty() and KeyboardPad.capture_for.is_empty():
		_waiting = ""
		_changed()


func _changed() -> void:
	## The table is new: saved, drawn again on every glyph, shown on the rows.
	GamePreferences.save_keys()
	KeyGlyphs.build()
	PadGlyphs.redraw(get_tree().root)
	refresh()


func _unhandled_input(event: InputEvent) -> void:
	var button: InputEventJoypadButton = event as InputEventJoypadButton
	if button == null or not button.pressed:
		return
	get_viewport().set_input_as_handled()
	if not _waiting.is_empty():
		# A pad button gives the wait up; only a key or the mouse answers it.
		_waiting = ""
		KeyboardPad.capture_for = ""
		refresh()
	elif button.button_index == JOY_BUTTON_Y:
		KeyboardPad.reset()
		_changed()
	elif button.button_index == JOY_BUTTON_B:
		closed.emit()
