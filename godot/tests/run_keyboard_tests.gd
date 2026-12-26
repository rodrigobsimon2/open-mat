extends SceneTree
## Keyboard and mouse played as a controller (operator 19/12/2026: "adicione controles
## para teclado + mouse ou só teclado [...] adicione os glyphs e mais"): the keys reach
## the game as pad input, the mouse is the right hand in play and a pointer in menus,
## the prompts draw keys, and OPTIONS → KEYS changes the table.
## Run with: ./tools/godot_test run_keyboard_tests

var _passed: int = 0
var _failures: int = 0


func _init() -> void:
	call_deferred("_run")


func _run() -> void:
	_expect(root.get_node_or_null("Preferences") != null, "the preferences autoload reads the keyboard")
	_test_keys_are_pad_buttons()
	_test_keys_are_sticks()
	_test_mouse_in_menus()
	_test_mouse_in_play()
	_test_device_in_hand()
	_test_glyphs()
	_test_remapping()
	_test_keys_screen()
	_test_typing()
	await _test_phone()
	print("Godot keyboard tests: %d passed, %d failed" % [_passed, _failures])
	quit(1 if _failures > 0 else 0)


func _expect(condition: bool, message: String) -> void:
	if condition:
		_passed += 1
		return
	_failures += 1
	push_error("FAIL: " + message)


func _key(code: Key, pressed: bool, unicode: int = 0) -> void:
	var event: InputEventKey = InputEventKey.new()
	event.keycode = code
	event.physical_keycode = code
	event.unicode = unicode
	event.pressed = pressed
	Input.parse_input_event(event)
	Input.flush_buffered_events()


func _tick(seconds: float) -> void:
	KeyboardPad.tick(seconds)
	Input.flush_buffered_events()


func _click(button: MouseButton, pressed: bool) -> void:
	var event: InputEventMouseButton = InputEventMouseButton.new()
	event.button_index = button
	event.pressed = pressed
	Input.parse_input_event(event)
	Input.flush_buffered_events()


func _move(by: Vector2) -> void:
	var event: InputEventMouseMotion = InputEventMouseMotion.new()
	event.relative = by
	Input.parse_input_event(event)
	Input.flush_buffered_events()


func _test_keys_are_pad_buttons() -> void:
	var pairs: Array = [
		[KEY_SPACE, &"ui_accept"], [KEY_ENTER, &"ui_accept"], [KEY_BACKSPACE, &"ui_cancel"],
		[KEY_UP, &"ui_up"], [KEY_RIGHT, &"ui_right"], [KEY_ESCAPE, PauseMenu.ACTION],
		[KEY_G, &"grapple_submission"], [KEY_F, &"grapple_stand_up"], [KEY_Q, &"grapple_major_mod"],
		[KEY_E, &"grapple_takedown_mod"], [KEY_SHIFT, &"grapple_block"],
	]
	for pair: Array in pairs:
		_key(pair[0], true)
		var down: bool = Input.is_action_pressed(pair[1])
		_key(pair[0], false)
		_expect(down and not Input.is_action_pressed(pair[1]), "%s holds and lets go of %s" % [OS.get_keycode_string(pair[0]), pair[1]])
	_key(KEY_E, true)
	_key(KEY_SHIFT, true)
	_expect(PadModifiers.l2_held() and PadModifiers.r2_held(), "E and Shift are the two triggers (the gym's snatch)")
	_key(KEY_E, false)
	_key(KEY_SHIFT, false)
	_expect(not PadModifiers.l2_held() and not PadModifiers.r2_held(), "and they come back up")
	_expect(KeyboardPad.input_of_key(KEY_P).is_empty(), "a key with no input is no pad button")


func _test_keys_are_sticks() -> void:
	_key(KEY_W, true)
	_expect(PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y) == Vector2.UP, "W pushes the left stick up")
	_key(KEY_D, true)
	var diagonal: Vector2 = PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y)
	_expect(is_equal_approx(diagonal.length(), 1.0) and diagonal.x > 0.6 and diagonal.y < -0.6, "W + D is a full diagonal, not longer than the stick goes")
	_key(KEY_W, false)
	_key(KEY_D, false)
	_expect(PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y) == Vector2.ZERO, "released keys rest the stick")
	var gesture: StickGesture = StickGesture.new()
	gesture.consume(PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y), Vector2.ZERO, false)
	_key(KEY_K, true)
	var rs: Vector2 = PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y)
	_expect(rs == Vector2.DOWN and gesture.consume(rs, Vector2.ZERO, false), "K is RS ↓ and reads as a flick after rest")
	_key(KEY_K, false)


func _test_mouse_in_menus() -> void:
	_expect(not KeyboardPad.playing(self), "a menu is not play")
	_click(MOUSE_BUTTON_LEFT, true)
	_expect(not Input.is_action_pressed(&"grapple_submission"), "in a menu the left button is only a pointer")
	_click(MOUSE_BUTTON_LEFT, false)
	_click(MOUSE_BUTTON_RIGHT, true)
	_expect(Input.is_action_pressed(&"ui_cancel"), "the right button goes back")
	_tick(KeyboardPad.PULSE_SEC + 0.01)
	_expect(not Input.is_action_pressed(&"ui_cancel"), "and lets go by itself")
	_click(MOUSE_BUTTON_RIGHT, false)
	_click(MOUSE_BUTTON_WHEEL_DOWN, true)
	_expect(Input.is_action_pressed(&"ui_down"), "the wheel walks a list")
	_tick(1.0)
	_move(Vector2(0.0, -300.0))
	_expect(KeyboardPad.stick(false) == Vector2.ZERO, "moving the pointer is not the right stick")


func _test_mouse_in_play() -> void:
	var place: Node = Node.new()
	root.add_child(place)
	var pause: PauseMenu = PauseMenu.install(place, "LEAVE THE GYM", Callable())
	_expect(KeyboardPad.playing(self), "a place with a pause menu is play")
	_click(MOUSE_BUTTON_LEFT, true)
	_expect(Input.is_action_pressed(&"grapple_submission"), "left click is R3")
	_click(MOUSE_BUTTON_LEFT, false)
	_expect(not Input.is_action_pressed(&"grapple_submission"), "until it is let go")
	_click(MOUSE_BUTTON_RIGHT, true)
	_expect(PadModifiers.r2_held() and Input.is_action_pressed(&"grapple_block") and not Input.is_action_pressed(&"ui_cancel"), "right click is R2, not back")
	_click(MOUSE_BUTTON_RIGHT, false)
	_click(MOUSE_BUTTON_WHEEL_UP, true)
	_expect(KeyboardPad.stick(false) == Vector2.UP, "a wheel notch up is RS ↑")
	_tick(KeyboardPad.PULSE_SEC + 0.01)
	_expect(KeyboardPad.stick(false) == Vector2.ZERO, "for a moment")
	_move(Vector2(0.0, -KeyboardPad.MOUSE_RADIUS * 2.0))
	_expect(KeyboardPad.stick(false).is_equal_approx(Vector2.UP), "pushing the mouse up tilts RS all the way, and no further")
	_tick(0.5)
	_expect(KeyboardPad.stick(false) == Vector2.ZERO, "a still mouse lets RS rest, so the next flick counts")
	_move(Vector2(KeyboardPad.MOUSE_RADIUS, 0.0))
	KeyboardPad.hold_mouse()
	_tick(0.1)
	_expect(KeyboardPad.stick(false).is_equal_approx(Vector2.RIGHT), "in a submission chase the mouse holds RS where it was pushed")
	KeyboardPad.release_all()
	pause.open()
	_expect(not KeyboardPad.playing(self), "paused, the mouse is a pointer again")
	pause.close()
	place.free()


func _test_device_in_hand() -> void:
	var key: InputEventKey = InputEventKey.new()
	key.physical_keycode = KEY_W
	key.pressed = true
	_expect(GamePreferences.device_of(key, GamePreferences.PAD) == PadGlyphs.KEYBOARD, "a key after the pad shows the keyboard")
	_expect(GamePreferences.device_of(key, PadGlyphs.KEYBOARD_MOUSE) == PadGlyphs.KEYBOARD_MOUSE, "a walking key keeps the mouse set")
	key.physical_keycode = KEY_I
	_expect(GamePreferences.device_of(key, PadGlyphs.KEYBOARD_MOUSE) == PadGlyphs.KEYBOARD, "a right-stick key means no mouse")
	var click: InputEventMouseButton = InputEventMouseButton.new()
	click.pressed = true
	_expect(GamePreferences.device_of(click, PadGlyphs.KEYBOARD) == PadGlyphs.KEYBOARD_MOUSE, "a click shows the mouse set")
	var nudge: InputEventMouseMotion = InputEventMouseMotion.new()
	nudge.relative = Vector2(2.0, 0.0)
	_expect(GamePreferences.device_of(nudge, GamePreferences.PAD) == GamePreferences.PAD, "a bumped mouse changes nothing")
	var pad: InputEventJoypadButton = InputEventJoypadButton.new()
	pad.pressed = true
	_expect(GamePreferences.device_of(pad, PadGlyphs.KEYBOARD) == GamePreferences.PAD, "a pad button shows the pad")
	pad.device = KeyboardPad.DEVICE
	_expect(GamePreferences.device_of(pad, PadGlyphs.KEYBOARD) == PadGlyphs.KEYBOARD, "but not the pad the keys play")
	GamePreferences.device = GamePreferences.PAD
	GamePreferences.apply_pad_icons(root)
	_key(KEY_I, true)
	_key(KEY_I, false)
	_expect(PadGlyphs.style == PadGlyphs.KEYBOARD, "pressing a key redraws the prompts with keys (%s)" % PadGlyphs.style)
	_click(MOUSE_BUTTON_LEFT, true)
	_click(MOUSE_BUTTON_LEFT, false)
	_expect(PadGlyphs.style == PadGlyphs.KEYBOARD_MOUSE, "and a click with the mouse")


func _test_glyphs() -> void:
	var prompts: RichTextLabel = UiKit.prompt_bar([["✕", "Select"], ["RS", "Move"]])
	var button: Button = Button.new()
	button.text = "✕  CONTINUE"
	PadGlyphs.decorate_button(button)
	root.add_child(prompts)
	root.add_child(button)
	_expect("pad_keyboard_mouse/cross.svg" in prompts.text and button.icon.resource_path.ends_with("pad_keyboard_mouse/cross.svg"), "new prompts are drawn in the set in use")
	for style: String in [PadGlyphs.KEYBOARD, PadGlyphs.KEYBOARD_MOUSE]:
		for token: String in PadGlyphs.TOKENS:
			var file: String = str(PadGlyphs.DIRS[style]) + str(PadGlyphs.TOKENS[token]) + ".svg"
			_expect(ResourceLoader.exists(file) and load(file) is Texture2D, "the %s set has %s" % [style, file])
	PadGlyphs.restyle(PadGlyphs.KEYBOARD, root)
	_expect("pad_keyboard/cross.svg" in prompts.text and "pad_keyboard_mouse" not in prompts.text and button.icon.resource_path.ends_with("pad_keyboard/cross.svg"), "the keyboard set redraws what is on screen")
	var keys: Texture2D = PadGlyphs.texture("RS")
	var walk: Texture2D = PadGlyphs.texture("LS")
	_expect(keys.get_width() > keys.get_height() * 3 and walk.get_width() == keys.get_width(), "LS and RS are four keycaps in a row (%d x %d)" % [keys.get_width(), keys.get_height()])
	PadGlyphs.restyle(PadGlyphs.KEYBOARD_MOUSE, root)
	_expect(PadGlyphs.texture("RS").get_width() < keys.get_width(), "with the mouse, RS is one mouse")
	_expect(PadGlyphs.texture("R3").get_width() < PadGlyphs.texture("L3").get_width() + 40, "and R3 its left button")
	_expect(KeyGlyphs.key_name(KEY_SPACE) == "SPACE" and KeyGlyphs.key_name(KEY_W) == "W" and KeyGlyphs.key_name(KEY_UP) == "↑", "key_name(): what a keycap reads")
	for letter: String in "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789":
		_expect(KeyGlyphs.LETTERS.has(letter), "the stroked alphabet has %s" % letter)
	prompts.free()
	button.free()


func _test_remapping() -> void:
	KeyboardPad.bind_key("r3", KEY_H)
	_key(KEY_H, true)
	_expect(Input.is_action_pressed(&"grapple_submission"), "bind_key(): H is R3 now")
	_key(KEY_H, false)
	_key(KEY_G, true)
	_expect(not Input.is_action_pressed(&"grapple_submission"), "and G no longer")
	_key(KEY_G, false)
	KeyboardPad.bind_key("r3", KEY_Q)
	_expect(KeyboardPad.keys["r3"] == KEY_Q and KeyboardPad.keys["l1"] == KEY_H, "a key in use trades places with the one it replaces")
	KeyboardPad.bind_mouse("cross", MOUSE_BUTTON_LEFT)
	_expect(KeyboardPad.mouse["cross"] == MOUSE_BUTTON_LEFT and not KeyboardPad.mouse.has("r3"), "a mouse button moves to the input that takes it")
	var saved: ConfigFile = ConfigFile.new()
	KeyboardPad.save_to(saved)
	KeyboardPad.reset()
	_expect(KeyboardPad.keys["r3"] == KEY_G and KeyboardPad.mouse["r3"] == MOUSE_BUTTON_LEFT, "reset(): the default keys")
	KeyboardPad.load_from(saved)
	_expect(KeyboardPad.keys["r3"] == KEY_Q and KeyboardPad.mouse.get("cross") == MOUSE_BUTTON_LEFT and not KeyboardPad.mouse.has("r3"), "the table comes back from the options file")
	KeyboardPad.reset()
	KeyboardPad.capture_for = "square"
	_key(KEY_P, true)
	_key(KEY_P, false)
	_expect(KeyboardPad.keys["square"] == KEY_P and KeyboardPad.capture_for.is_empty(), "a waiting input takes the next key")
	KeyboardPad.capture_for = "square"
	_click(MOUSE_BUTTON_MIDDLE, true)
	_click(MOUSE_BUTTON_MIDDLE, false)
	_expect(KeyboardPad.mouse.get("square") == MOUSE_BUTTON_MIDDLE, "or the next mouse button")
	KeyboardPad.reset()


func _test_keys_screen() -> void:
	var panel: KeyBindingsPanel = KeyBindingsPanel.new()
	root.add_child(panel)
	_expect(panel.rows.size() == KeyboardPad.INPUTS.size() and KeyBindingsPanel.TITLES.size() == KeyboardPad.INPUTS.size(), "OPTIONS → KEYS lists every pad input")
	var row: Button = panel.rows["r3"]
	_expect("G" in row.text and "LEFT CLICK" in row.text.to_upper() and row.has_focus() == false, "a row reads its key and its mouse button (%s)" % row.text)
	for language: String in ["pt_BR", "en"]:
		TranslationServer.set_locale(language)
		panel.refresh()
		for id: String in panel.rows:
			_expect(not (panel.rows[id] as Button).text.is_empty(), "%s has a row in %s" % [id, language])
	row.pressed.emit()
	_expect(KeyboardPad.capture_for == "r3" and "PRESS" in row.text.to_upper(), "✕ on a row waits for a key (%s)" % row.text)
	_key(KEY_H, true)
	_key(KEY_H, false)
	panel._process(0.0)
	_expect(KeyboardPad.keys["r3"] == KEY_H and "H" in row.text and "PRESS" not in row.text.to_upper(), "the key pressed is written on the row (%s)" % row.text)
	var stored: ConfigFile = ConfigFile.new()
	_expect(stored.load(GamePreferences.SAVE_PATH) == OK and int(stored.get_value(KeyboardPad.SECTION_KEYS, "r3")) == KEY_H, "and saved")
	_key(KEY_T, true)  # △
	_key(KEY_T, false)
	_expect(KeyboardPad.keys["r3"] == KEY_G, "△ brings the default keys back")
	var closed: Array[bool] = [false]
	panel.closed.connect(func() -> void: closed[0] = true)
	_key(KEY_BACKSPACE, true)
	_key(KEY_BACKSPACE, false)
	_expect(closed[0], "○ closes the screen")
	panel.free()


func _test_typing() -> void:
	var holder: Control = Control.new()
	root.add_child(holder)
	var first: LineEdit = LineEdit.new()
	var second: LineEdit = LineEdit.new()
	holder.add_child(first)
	holder.add_child(second)
	var edits: Array[LineEdit] = [first, second]
	var board: OnScreenKeyboard = OnScreenKeyboard.open(holder, edits, 0)
	_expect(KeyboardPad.typing(self), "an open name keyboard takes the keys")
	_key(KEY_W, true, "w".unicode_at(0))
	_key(KEY_W, false)
	_key(KEY_A, true, "A".unicode_at(0))
	_key(KEY_A, false)
	_expect(first.text == "wA" and KeyboardPad.stick(true) == Vector2.ZERO, "typed letters go into the field, not into the left stick (%s)" % first.text)
	_key(KEY_BACKSPACE, true)
	_key(KEY_BACKSPACE, false)
	_expect(first.text == "w" and is_instance_valid(board) and not board.is_queued_for_deletion(), "Backspace deletes and does not close")
	_key(KEY_TAB, true)
	_key(KEY_TAB, false)
	_key(KEY_Z, true, "z".unicode_at(0))
	_key(KEY_Z, false)
	_expect(second.text == "z", "Tab goes to the next field")
	_key(KEY_ENTER, true)
	_key(KEY_ENTER, false)
	_expect(board.is_queued_for_deletion(), "Enter closes it")
	holder.free()


func _phone_client(pad: PhonePad, key: String) -> WebSocketPeer:
	var ws := WebSocketPeer.new()
	ws.connect_to_url("ws://127.0.0.1:%d/" % pad._socket.get_local_port())
	var sent := false
	for step in 100:
		await physics_frame
		ws.poll()
		if ws.get_ready_state() == WebSocketPeer.STATE_CLOSED:
			break
		if ws.get_ready_state() == WebSocketPeer.STATE_OPEN and not sent:
			ws.send_text(key)
			sent = true
		if ws.get_available_packet_count() > 0:
			break
	return ws


func _phone_messages(client: WebSocketPeer) -> Array[String]:
	var messages: Array[String] = []
	for tick in 5:
		await physics_frame
		client.poll()
		while client.get_available_packet_count():
			var message := client.get_packet().get_string_from_ascii()
			if message != "alive":
				messages.append(message)
	return messages


func _test_phone() -> void:
	var pad := root.get_node("Preferences/PhonePad") as PhonePad
	_expect(pad.address.is_empty() and not pad.is_physics_processing(), "no LAN listener before pairing")
	if not pad.start("127.0.0.1"):
		_expect(false, "phone controller listens on loopback")
		return
	var key := pad.url().get_slice("#", 1)
	_expect(key.length() == 32 and not pad._response.get_string_from_utf8().contains(key), "only the QR fragment carries the pairing key")
	var qr := PhoneQr.new().render(pad.url()).get_image()
	_expect(qr.get_pixel(0, 0) == Color.WHITE and qr.get_pixel(40, 40) == Color.BLACK, "QR quiet zone and finder")
	var invalid := await _phone_client(pad, "wrong")
	_expect(not pad.connected() and not pad.paired, "wrong key rejected")
	invalid.close(-1)
	var client := await _phone_client(pad, key)
	_expect(pad.connected() and pad.paired, "phone paired")
	var second := await _phone_client(pad, key)
	_expect(pad.connected() and second.get_ready_state() != WebSocketPeer.STATE_OPEN, "another tab cannot take control")
	second.close(-1)
	var saved := GamePreferences.vibration
	var messages := await _phone_messages(client)
	_expect("ready" in messages and "layout:menu" in messages and "vibration:" + str(int(saved)) in messages, "paired phone receives the menu and vibration preference")
	var arena := GrapplingArena.new()
	var pause := PauseMenu.new()
	pause.arena = arena
	root.add_child(pause)
	_expect(await _phone_messages(client) == ["layout:fight"], "one layout update for a fight")
	arena.practice = true
	_expect(await _phone_messages(client) == ["layout:practice"], "practice keeps lesson controls")
	arena.practice = false
	arena.bout_finished = true
	_expect(await _phone_messages(client) == ["layout:menu"], "ceremony restores face buttons")
	arena.bout_finished = false
	_expect(await _phone_messages(client) == ["layout:fight"], "restart restores fight controls")
	paused = true
	_expect(await _phone_messages(client) == ["layout:menu"], "pause restores navigation")
	pause.free()
	arena.free()
	client.send(PackedByteArray([0xc0, 2, 127, 0, 0, 129]))
	for step in 6:
		await physics_frame
	_expect(PadModifiers.stick(JOY_AXIS_LEFT_X, JOY_AXIS_LEFT_Y) == Vector2.RIGHT and PadModifiers.stick(JOY_AXIS_RIGHT_X, JOY_AXIS_RIGHT_Y) == Vector2.UP, "both sticks in one packet")
	_expect(PadModifiers.l2_held() and PadModifiers.r2_held() and Input.is_action_pressed("grapple_submission") and Input.is_action_pressed("grapple_block"), "triggers and stick click together while paused")
	GamePreferences.vibration = true
	await _phone_messages(client)
	GamePreferences.defense_feedback(false)
	GamePreferences.defense_feedback(true)
	_expect(await _phone_messages(client) == ["block", "reversal"], "active phone receives distinct defense feedback")
	GamePreferences.vibration = false
	GamePreferences.defense_feedback(true)
	_expect(await _phone_messages(client) == ["vibration:0"], "disabled vibration suppresses defense feedback")
	GamePreferences.vibration = saved
	if pad.connected():
		pad._player.expires = 0
	for step in 4:
		await physics_frame
	paused = false
	_expect(not pad.connected() and PhonePad.mask == 0 and PhonePad.left == Vector2.ZERO and PhonePad.right == Vector2.ZERO and not Input.is_action_pressed("grapple_block"), "a stale connection releases every input")
	client.close(-1)
	client = await _phone_client(pad, key)
	_expect(pad.connected(), "phone reconnects with its session")
	for lang in ["pt_BR", "en"]:
		TranslationServer.set_locale(lang)
		var options := OptionsPanel.new()
		root.add_child(options)
		options.open_phone()
		_expect(options.phone_panel.back.has_focus() and options.phone_panel.disconnect.visible, "paired menu has focus in " + lang)
		_expect(pad._layout() == "full", "pairing keeps both sticks in " + lang)
		options.phone_panel.back.pressed.emit()
		_expect(options.phone.has_focus() and pad.connected(), "back keeps the session in " + lang)
		options.free()
	pad.stop()
	client.close(-1)
	_expect(not pad.paired and not pad._http.is_listening() and not pad._socket.is_listening(), "disconnect closes both listeners")
	pad.start("127.0.0.1")
	_expect(not pad.url().ends_with(key), "new pairing invalidates previous key")
	pad.show_code(true)
	var pin := pad.pairing_code
	_expect(pin.length() == 6 and pin.is_valid_int(), "Home Screen pairing code has six digits")
	pad.show_code(false)
	var expired := await _phone_client(pad, pin)
	_expect(not pad.connected(), "code disabled outside pairing screen")
	expired.close(-1)
	pad.show_code(true)
	var shortcut := await _phone_client(pad, pad.pairing_code)
	_expect(pad.connected() and pad.pairing_code.is_empty(), "shortcut consumes a single-use pairing code")
	_expect(shortcut.get_available_packet_count() > 0 and shortcut.get_packet().get_string_from_ascii() == "key:" + pad.url().get_slice("#", 1), "shortcut can reconnect with the session key")
	shortcut.close(-1)
	pad.stop()
