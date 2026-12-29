class_name GamePreferences
extends Node
## Language and display units are shared across the title, CAF and career.

const SAVE_PATH: String = "user://options.cfg"
const BRAZILIAN: String = "pt_BR"

static var ui_volume: int = 100
static var vibration: bool = true
static var _active_pad: int = -1
static var _phone: PhonePad
static var metric: bool = false
## Options → Reduce motion (Hallmark Floor 7): the focus ring snaps instead of
## gliding and screens appear without fades.
static var reduce_motion: bool = false
## Options → Button icons (operator 17/12/2026: "deixe no options ou reconheça qual
## joystick está no momento"): PAD_AUTO follows the pad last used, or one fixed set.
const PAD_AUTO: String = "auto"
const PAD_ICONS: PackedStringArray = [
	PAD_AUTO, PadGlyphs.PLAYSTATION, PadGlyphs.XBOX, PadGlyphs.KEYBOARD_MOUSE, PadGlyphs.KEYBOARD,
]
static var pad_icons: String = PAD_AUTO
## The name of the pad that last pressed a button ("" before any).
static var pad_name: String = ""
## What was used last: "pad", or the keyboard set of PadGlyphs (operator 19/12/2026).
const PAD: String = "pad"
static var device: String = PAD
## A mouse nudge this long in one event is someone using it, not a bumped desk.
const MOUSE_NUDGE: float = 8.0


func _ready() -> void:
	UpdateSettings.catch_up(get_tree().root)
	_phone = PhonePad.new()
	_phone.name = "PhonePad"
	_phone.linked.connect(_phone_linked)
	add_child(_phone)
	var preferences: ConfigFile = ConfigFile.new()
	preferences.load(SAVE_PATH)
	TranslationServer.set_locale(str(preferences.get_value("display", "language", "en")))
	metric = bool(preferences.get_value("display", "metric", TranslationServer.get_locale() == BRAZILIAN))
	reduce_motion = bool(preferences.get_value("display", "reduce_motion", false))
	pad_icons = str(preferences.get_value("display", "pad_icons", PAD_AUTO))
	GraphicsQuality.choose(str(preferences.get_value("display", "graphics", GraphicsQuality.AUTO)), get_tree().root)
	_apply_ui_volume(int(preferences.get_value("audio", "ui_volume", 100)))
	vibration = bool(preferences.get_value("input", "vibration", true))
	KeyboardPad.load_from(preferences)
	PauseMenu.ensure_pad_buttons()
	# The keys also work the pause menu, where the tree is stopped.
	process_mode = Node.PROCESS_MODE_ALWAYS
	var pads: Array[int] = Input.get_connected_joypads()
	_active_pad = -1 if pads.is_empty() else pads[0]
	pad_name = "" if pads.is_empty() else Input.get_joy_name(pads[0])
	# No pad plugged in: the first screen already shows keys. Headless runs keep the pad.
	if pads.is_empty() and DisplayServer.get_name() != "headless":
		device = PadGlyphs.KEYBOARD_MOUSE
	apply_pad_icons(get_tree().root)


func _phone_linked() -> void:
	device = PAD
	pad_name = ""
	apply_pad_icons(get_tree().root)


func _input(event: InputEvent) -> void:
	KeyboardPad.read(event, get_tree())
	if event is InputEventJoypadButton and event.pressed or event is InputEventJoypadMotion and absf(event.axis_value) > 0.5:
		_active_pad = event.device
	var used: String = device_of(event, device)
	var joy_name: String = pad_name
	if event is InputEventJoypadMotion and event.device == PhonePad.DEVICE and absf(event.axis_value) > 0.2:
		used = PAD
		joy_name = ""
	if event is InputEventJoypadButton and event.pressed and event.device != KeyboardPad.DEVICE:
		joy_name = "" if event.device == PhonePad.DEVICE else Input.get_joy_name(event.device)
	if used != device or joy_name != pad_name:
		device = used
		pad_name = joy_name
		apply_pad_icons(get_tree().root)


func _process(delta: float) -> void:
	KeyboardPad.tick(delta)
	if DisplayServer.get_name() == "headless":
		return
	var wanted: Input.MouseMode = Input.MOUSE_MODE_CAPTURED if KeyboardPad.playing(get_tree()) else Input.MOUSE_MODE_VISIBLE
	if Input.mouse_mode != wanted:
		Input.mouse_mode = wanted


func _notification(what: int) -> void:
	if what == NOTIFICATION_APPLICATION_FOCUS_OUT:
		KeyboardPad.release_all()


static func device_of(event: InputEvent, before: String) -> String:
	## What this event says is in the player's hands. A right-stick key means the mouse
	## is not being used; any other key keeps the keyboard set already showing.
	## Example: device_of(mouse_click, "pad") -> "keyboard_mouse"
	if event is InputEventJoypadButton and event.pressed and event.device != KeyboardPad.DEVICE:
		return PAD
	if event is InputEventMouseButton and event.pressed:
		return PadGlyphs.KEYBOARD_MOUSE
	if event is InputEventMouseMotion and event.relative.length() >= MOUSE_NUDGE:
		return PadGlyphs.KEYBOARD_MOUSE
	if event is InputEventKey and event.pressed and not event.echo:
		var id: String = KeyboardPad.input_of_key(event.physical_keycode)
		if id.begins_with("rs_"):
			return PadGlyphs.KEYBOARD
		return PadGlyphs.KEYBOARD if before == PAD else before
	return before


static func pad_style(joy_name: String) -> String:
	## The glyph set of a pad by its name; anything not from Microsoft draws the DualSense.
	## Example: pad_style("Xbox Series X Controller") -> "xbox"
	var name: String = joy_name.to_lower()
	for mark: String in ["xbox", "x-box", "xinput", "microsoft"]:
		if mark in name:
			return PadGlyphs.XBOX
	return PadGlyphs.PLAYSTATION


static func apply_pad_icons(under: Node) -> void:
	var auto: String = pad_style(pad_name) if device == PAD else device
	PadGlyphs.restyle(auto if pad_icons == PAD_AUTO else pad_icons, under)


static func set_pad_icons(choice: String, under: Node) -> void:
	## Example: GamePreferences.set_pad_icons(PadGlyphs.XBOX, get_tree().root)
	pad_icons = choice if choice in PAD_ICONS else PAD_AUTO
	apply_pad_icons(under)
	_save()


static func _apply_ui_volume(percent: int) -> void:
	ui_volume = clampi(percent, 0, 100)
	var bus: int = AudioServer.get_bus_index(&"UI")
	AudioServer.set_bus_mute(bus, ui_volume == 0)
	if ui_volume > 0:
		AudioServer.set_bus_volume_linear(bus, ui_volume / 100.0)


static func set_ui_volume(percent: int) -> void:
	_apply_ui_volume(percent)
	_save()


static func set_graphics(choice: String, viewport: Viewport) -> void:
	## Example: GamePreferences.set_graphics(GraphicsQuality.LOW, get_viewport())
	GraphicsQuality.choose(choice, viewport)
	_save()


static func set_language(language: String) -> void:
	## Selecting a language also selects its customary units.
	TranslationServer.set_locale(language)
	set_metric(language == BRAZILIAN)


static func set_metric(enabled: bool) -> void:
	metric = enabled
	_save()


static func set_vibration(enabled: bool) -> void:
	vibration = enabled
	_save()


static func defense_feedback(reversal: bool) -> void:
	if not vibration or device != PAD or _active_pad == KeyboardPad.DEVICE:
		return
	if _active_pad == PhonePad.DEVICE:
		if is_instance_valid(_phone):
			_phone.defense_feedback(reversal)
		return
	if _active_pad in Input.get_connected_joypads():
		if reversal:
			Input.start_joy_vibration(_active_pad, 0.35, 0.45, 0.12)
		else:
			Input.start_joy_vibration(_active_pad, 0.22, 0.10, 0.06)


static func set_reduce_motion(enabled: bool) -> void:
	reduce_motion = enabled
	_save()


static func save_keys() -> void:
	## After OPTIONS → KEYS changed KeyboardPad's table. Example: GamePreferences.save_keys()
	_save()


static func _save() -> void:
	var preferences: ConfigFile = ConfigFile.new()
	# Keeps the sections written by hand ([account]).
	preferences.load(SAVE_PATH)
	preferences.set_value("display", "language", TranslationServer.get_locale())
	preferences.set_value("display", "metric", metric)
	preferences.set_value("display", "reduce_motion", reduce_motion)
	preferences.set_value("display", "pad_icons", pad_icons)
	preferences.set_value("display", "graphics", GraphicsQuality.choice)
	preferences.set_value("audio", "ui_volume", ui_volume)
	preferences.set_value("input", "vibration", vibration)
	KeyboardPad.save_to(preferences)
	var error: Error = preferences.save(SAVE_PATH)
	if error != OK:
		push_error("Could not save display options: " + error_string(error))
