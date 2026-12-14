class_name GamePreferences
extends Node
## Language and display units are shared across the title, CAF and career.

const SAVE_PATH: String = "user://options.cfg"
const BRAZILIAN: String = "pt_BR"

static var metric: bool = false
## Options → Reduce motion (Hallmark Floor 7): the focus ring snaps instead of
## gliding and screens appear without fades.
static var reduce_motion: bool = false


func _ready() -> void:
	var preferences: ConfigFile = ConfigFile.new()
	preferences.load(SAVE_PATH)
	TranslationServer.set_locale(str(preferences.get_value("display", "language", "en")))
	metric = bool(preferences.get_value("display", "metric", TranslationServer.get_locale() == BRAZILIAN))
	reduce_motion = bool(preferences.get_value("display", "reduce_motion", false))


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
	var error: Error = preferences.save(SAVE_PATH)
	if error != OK:
		push_error("Could not save display options: " + error_string(error))
