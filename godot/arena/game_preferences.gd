class_name GamePreferences
extends Node
## Language and display units are shared across the title, CAF and career.

const SAVE_PATH: String = "user://options.cfg"
const BRAZILIAN: String = "pt_BR"

static var metric: bool = false
## Options → Reduce motion (Hallmark Floor 7): the focus ring snaps instead of
## gliding and screens appear without fades.
static var reduce_motion: bool = false
## Options → Button icons (operator 17/12/2026: "deixe no options ou reconheça qual
## joystick está no momento"): PAD_AUTO follows the pad last used, or one fixed set.
const PAD_AUTO: String = "auto"
const PAD_ICONS: PackedStringArray = [PAD_AUTO, PadGlyphs.PLAYSTATION, PadGlyphs.XBOX]
static var pad_icons: String = PAD_AUTO
## The name of the pad that last pressed a button ("" before any).
static var pad_name: String = ""


func _ready() -> void:
	var preferences: ConfigFile = ConfigFile.new()
	preferences.load(SAVE_PATH)
	TranslationServer.set_locale(str(preferences.get_value("display", "language", "en")))
	metric = bool(preferences.get_value("display", "metric", TranslationServer.get_locale() == BRAZILIAN))
	reduce_motion = bool(preferences.get_value("display", "reduce_motion", false))
	pad_icons = str(preferences.get_value("display", "pad_icons", PAD_AUTO))
	var pads: Array[int] = Input.get_connected_joypads()
	pad_name = "" if pads.is_empty() else Input.get_joy_name(pads[0])
	apply_pad_icons(get_tree().root)


func _input(event: InputEvent) -> void:
	if event is InputEventJoypadButton and event.pressed and Input.get_joy_name(event.device) != pad_name:
		pad_name = Input.get_joy_name(event.device)
		apply_pad_icons(get_tree().root)


static func pad_style(joy_name: String) -> String:
	## The glyph set of a pad by its name; anything not from Microsoft draws the DualSense.
	## Example: pad_style("Xbox Series X Controller") -> "xbox"
	var name: String = joy_name.to_lower()
	for mark: String in ["xbox", "x-box", "xinput", "microsoft"]:
		if mark in name:
			return PadGlyphs.XBOX
	return PadGlyphs.PLAYSTATION


static func apply_pad_icons(under: Node) -> void:
	PadGlyphs.restyle(pad_style(pad_name) if pad_icons == PAD_AUTO else pad_icons, under)


static func set_pad_icons(choice: String, under: Node) -> void:
	## Example: GamePreferences.set_pad_icons(PadGlyphs.XBOX, get_tree().root)
	pad_icons = choice if choice in PAD_ICONS else PAD_AUTO
	apply_pad_icons(under)
	_save()


static func set_language(language: String) -> void:
	## Selecting a language also selects its customary units.
	TranslationServer.set_locale(language)
	set_metric(language == BRAZILIAN)


static func set_metric(enabled: bool) -> void:
	metric = enabled
	_save()


static func set_reduce_motion(enabled: bool) -> void:
	reduce_motion = enabled
	_save()


static func _save() -> void:
	var preferences: ConfigFile = ConfigFile.new()
	# Keeps the sections written by hand ([account]).
	preferences.load(SAVE_PATH)
	preferences.set_value("display", "language", TranslationServer.get_locale())
	preferences.set_value("display", "metric", metric)
	preferences.set_value("display", "reduce_motion", reduce_motion)
	preferences.set_value("display", "pad_icons", pad_icons)
	var error: Error = preferences.save(SAVE_PATH)
	if error != OK:
		push_error("Could not save display options: " + error_string(error))
