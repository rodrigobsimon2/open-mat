class_name PhonePadPanel
extends ColorRect

signal closed

const WIDTH := 680.0
var pad: PhonePad
var networks: PackedStringArray
var picture := TextureRect.new()
var code: Label
var status: Label
var instructions: Label
var network: Button
var back: Button
var disconnect: Button
var _last := ""
var _sticks := [Vector2.ZERO, Vector2.ZERO]


func _ready() -> void:
	add_to_group(PhonePad.FULL_CONTROLS)
	color = UiTokens.PAPER
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	pad = get_node("/root/Preferences/PhonePad") as PhonePad
	networks = PhonePad.addresses()
	var column := VBoxContainer.new()
	column.position = Vector2(280, 246)
	column.size.x = WIDTH
	column.add_theme_constant_override("separation", 16)
	add_child(column)
	column.add_child(UiKit.screen_title("Phone controller"))
	status = UiTokens.text("", UiTokens.LEAD, UiTokens.MUTED, 700)
	column.add_child(status)
	instructions = UiTokens.wrapped("", UiTokens.BODY, UiTokens.INK_2, WIDTH)
	instructions.custom_minimum_size.y = 142
	column.add_child(instructions)
	column.add_child(UiTokens.rule(WIDTH))
	network = UiKit.menu_row("", WIDTH, UiTokens.BODY)
	network.pressed.connect(_switch_network)
	column.add_child(network)
	back = UiKit.menu_row("Back", WIDTH)
	back.pressed.connect(_close)
	column.add_child(back)
	disconnect = UiKit.menu_row("Disconnect phone", WIDTH)
	disconnect.pressed.connect(_disconnect)
	column.add_child(disconnect)
	picture.position = Vector2(1130, 304)
	picture.size = Vector2(492, 492)
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.texture_filter = CanvasItem.TEXTURE_FILTER_NEAREST
	add_child(picture)
	code = UiTokens.text("", UiTokens.LEAD, UiTokens.INK_2, 700)
	code.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	code.position = Vector2(1130, 812)
	code.size.x = 492
	add_child(code)
	var prompts := UiKit.prompt_bar([["✕", "Select"], ["○", "Back"]])
	prompts.position = Vector2(280, 928)
	prompts.size = Vector2(1000, 64)
	add_child(prompts)
	if pad.address == "":
		_switch_network()
	else:
		_refresh()
	back.grab_focus()


func _switch_network() -> void:
	networks = PhonePad.addresses()
	if not networks.is_empty():
		var index := (networks.find(pad.address) + 1) % networks.size()
		pad.start(networks[index])
	_last = ""
	_refresh()


func _process(_delta: float) -> void:
	_refresh()
	if code.visible:
		code.text = LocalText.label("Pairing code") + "   " + pad.pairing_code
	if _sticks[0] != PhonePad.left or _sticks[1] != PhonePad.right:
		_sticks = [PhonePad.left, PhonePad.right]
		queue_redraw()


func _draw() -> void:
	if _last != "connected":
		return
	for i in 2:
		var center := Vector2(1228 + 296 * i, 520)
		draw_circle(center, 112, UiTokens.PAPER_2)
		draw_circle(center, 112, UiTokens.RULE, false, 3, true)
		draw_line(center - Vector2(96, 0), center + Vector2(96, 0), UiTokens.RULE, 2)
		draw_line(center - Vector2(0, 96), center + Vector2(0, 96), UiTokens.RULE, 2)
		var axis: Vector2 = _sticks[i]
		var tint := UiTokens.MUTED if axis.is_zero_approx() else UiTokens.ACCENT
		draw_circle(center + axis * 72, 38, tint, true, -1, true)
		var icon := PadGlyphs.texture("LS" if i == 0 else "RS")
		if icon != null:
			draw_texture_rect(icon, Rect2(center + Vector2(-32, 136), Vector2(64, 64)), false)


func _refresh() -> void:
	var state := "connected" if pad.connected() else ("offline" if pad.address == "" else "waiting")
	if state == _last:
		return
	_last = state
	queue_redraw()
	status.add_theme_color_override("font_color", UiTokens.SUCCESS if pad.connected() else UiTokens.WARNING)
	picture.visible = state == "waiting"
	code.visible = picture.visible
	pad.show_code(code.visible)
	network.visible = state == "offline" or (state == "waiting" and networks.size() > 1 and not pad.paired)
	disconnect.visible = pad.paired
	network.text = LocalText.label("Try again") if state == "offline" else LocalText.label("Switch network") + "    " + pad.address
	if state == "offline":
		status.text = LocalText.label("Network unavailable")
		instructions.text = LocalText.message("Connect the computer to a private network and try again.")
	elif state == "waiting":
		picture.texture = PhoneQr.new().render(pad.url())
		status.text = LocalText.label("Reconnecting" if pad.paired else "Waiting for the phone.")
		instructions.text = LocalText.message("On the same trusted Wi-Fi, scan the QR code and open it in Chrome on Android or Safari on iPhone. Keep the page open.")
	else:
		picture.texture = null
		status.text = LocalText.label("Phone connected")
		instructions.text = LocalText.message("Turn the phone sideways and try both sticks. Use the D-pad to navigate and select Back to play.")
		back.grab_focus()


func _disconnect() -> void:
	pad.stop()
	_close()


func _close() -> void:
	pad.show_code(false)
	if not pad.paired:
		pad.stop()
	closed.emit()


func _exit_tree() -> void:
	if is_instance_valid(pad):
		pad.show_code(false)


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		_close()
