class_name OptionsPanel
extends Control
## Controller-only display options opened from the title screen (Hallmark
## redesign 07/12/2026): a desk panel with one row per setting, the setting
## on the left and its value on the right; ◀ ▶ or ✕ change the value.

signal closed

const WIDTH: float = 760.0

var language: Button
var units: Button
var motion: Button
var icons: Button
## OPTIONS → GRAPHICS (operator 24/12/2026): the level of GraphicsQuality.
var graphics: Button
var ui_volume: Button
var vibration: Button
const ICON_NAMES: Dictionary = {
	GamePreferences.PAD_AUTO: "Automatic", PadGlyphs.PLAYSTATION: "PlayStation", PadGlyphs.XBOX: "Xbox",
	PadGlyphs.KEYBOARD_MOUSE: "Keyboard + mouse", PadGlyphs.KEYBOARD: "Keyboard",
}
var phone: Button
var phone_panel: PhonePadPanel
## OPTIONS → KEYS: which key plays each pad button (operator 19/12/2026).
var keys: Button
var keys_panel: KeyBindingsPanel
## Only with an account service set up (AccountConfig).
var account: Button
## Only where the game updates itself (Updater).
var updates: Button
var account_panel: AccountPanel


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var shade: ColorRect = ColorRect.new()
	shade.color = UiTokens.SCRIM
	shade.mouse_filter = Control.MOUSE_FILTER_IGNORE
	shade.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(shade)
	var rows: VBoxContainer = VBoxContainer.new()
	rows.add_theme_constant_override("separation", 0)
	rows.position = Vector2(UiTokens.SAFE_X + 24.0, 96.0)
	rows.size = Vector2(WIDTH, 0.0)
	add_child(rows)
	var heading: Label = UiKit.screen_title("Options")
	heading.custom_minimum_size = Vector2(WIDTH, 96.0)
	rows.add_child(heading)
	language = _row(rows, _toggle_language)
	units = _row(rows, _toggle_units)
	motion = _row(rows, _toggle_motion)
	icons = _row(rows, _next_icons)
	graphics = _row(rows, _next_graphics)
	ui_volume = _row(rows, _step_volume.bind(1, true))
	vibration = _row(rows, _toggle_vibration)
	keys = _row(rows, open_keys)
	keys.text = LocalText.label("Keys")
	phone = _row(rows, open_phone)
	phone.text = LocalText.label("Phone controller")
	if AccountConfig.configured():
		account = _row(rows, open_account)
		account.text = LocalText.label("Account")
	if updater() != null:
		updates = _row(rows, _update)
	rows.add_child(UiTokens.rule(WIDTH))
	var back: Button = UiKit.menu_row("Back", WIDTH)
	back.pressed.connect(closed.emit)
	rows.add_child(back)
	var prompts: RichTextLabel = UiKit.prompt_bar([["◀ ▶", "Change"], ["✕", "Select"], ["○", "Back"]])
	prompts.fit_content = false
	prompts.position = Vector2(UiTokens.SAFE_X + 24.0, 1080.0 - UiTokens.SAFE_Y - 48.0)
	prompts.size = Vector2(1100.0, 48.0)
	add_child(prompts)
	_refresh()
	language.grab_focus()


func _row(rows: VBoxContainer, action: Callable) -> Button:
	rows.add_child(UiTokens.rule(WIDTH))
	var button: Button = UiKit.menu_row("", WIDTH)
	button.pressed.connect(action)
	rows.add_child(button)
	return button


func open_account() -> AccountPanel:
	get_viewport().gui_release_focus()
	account_panel = AccountPanel.new()
	account_panel.closed.connect(func() -> void:
		account_panel.queue_free()
		account_panel = null
		account.grab_focus())
	add_child(account_panel)
	return account_panel


func open_phone() -> void:
	var rows := phone.get_parent() as Control
	rows.hide()
	phone_panel = PhonePadPanel.new()
	phone_panel.closed.connect(func() -> void:
		phone_panel.queue_free()
		phone_panel = null
		rows.show()
		phone.grab_focus())
	add_child(phone_panel)


func open_keys() -> KeyBindingsPanel:
	get_viewport().gui_release_focus()
	keys_panel = KeyBindingsPanel.new()
	keys_panel.closed.connect(func() -> void:
		keys_panel.queue_free()
		keys_panel = null
		keys.grab_focus())
	add_child(keys_panel)
	return keys_panel


func updater() -> Updater:
	return get_tree().root.get_node_or_null(Updater.NODE) as Updater


func _update() -> void:
	## Operator, 15/12/2026: "deixe a opção de fetch new data em options". Asks for a newer
	## version now; once it is on this computer, the same row starts it.
	if updater().ready_to_restart():
		updater().restart()
	else:
		updater().check()


func _process(_delta: float) -> void:
	if updates != null:
		updates.text = setting_text("Check for updates", Updater.status(updater().stage, updater().share()))


func _unhandled_input(event: InputEvent) -> void:
	if account_panel != null or keys_panel != null or phone_panel != null:
		return
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		closed.emit()
	elif event.is_action_pressed(&"ui_left") or event.is_action_pressed(&"ui_right"):
		var focused: Control = get_viewport().gui_get_focus_owner()
		if focused == ui_volume:
			get_viewport().set_input_as_handled()
			_step_volume(-1 if event.is_action_pressed(&"ui_left") else 1)
		elif focused in [language, units, motion, icons, graphics, vibration]:
			get_viewport().set_input_as_handled()
			(focused as Button).pressed.emit()


func _step_volume(direction: int, cycle: bool = false) -> void:
	var volume: int = GamePreferences.ui_volume + direction * 10
	GamePreferences.set_ui_volume(0 if cycle and volume > 100 else volume)
	_refresh()
	UiAudio.cue(UiAudio.Cue.CONFIRM)


func _toggle_vibration() -> void:
	GamePreferences.set_vibration(not GamePreferences.vibration)
	_refresh()


func _toggle_language() -> void:
	var brazilian: bool = TranslationServer.get_locale() == GamePreferences.BRAZILIAN
	GamePreferences.set_language("en" if brazilian else GamePreferences.BRAZILIAN)
	_refresh()


func _toggle_units() -> void:
	GamePreferences.set_metric(not GamePreferences.metric)
	_refresh()


func _toggle_motion() -> void:
	GamePreferences.set_reduce_motion(not GamePreferences.reduce_motion)
	_refresh()


func _next_icons() -> void:
	var at: int = GamePreferences.PAD_ICONS.find(GamePreferences.pad_icons)
	GamePreferences.set_pad_icons(GamePreferences.PAD_ICONS[(at + 1) % GamePreferences.PAD_ICONS.size()], get_tree().root)
	_refresh()


func _next_graphics() -> void:
	var at: int = GraphicsQuality.CHOICES.find(GraphicsQuality.choice)
	GamePreferences.set_graphics(GraphicsQuality.CHOICES[(at + 1) % GraphicsQuality.CHOICES.size()], get_viewport())
	_refresh()


static func graphics_text() -> String:
	## "Low", or "Automatic (Low)": what AUTOMATIC picked on this machine.
	var level: String = LocalText.message(str(GraphicsQuality.NAMES[GraphicsQuality.level]))
	if GraphicsQuality.choice != GraphicsQuality.AUTO:
		return level
	return "%s (%s)" % [LocalText.message("Automatic"), level]


func _refresh() -> void:
	var brazilian: bool = TranslationServer.get_locale() == GamePreferences.BRAZILIAN
	language.text = setting_text("Language", "Português (Brasil)" if brazilian else "English")
	units.text = setting_text("Measurement units", "cm / kg" if GamePreferences.metric else "ft / lbs")
	motion.text = setting_text("Reduce motion", "On" if GamePreferences.reduce_motion else "Off")
	icons.text = setting_text("Button icons", str(ICON_NAMES[GamePreferences.pad_icons]))
	ui_volume.text = setting_text("Menu volume", "%d%%" % GamePreferences.ui_volume)
	vibration.text = setting_text("Controller vibration", "On" if GamePreferences.vibration else "Off")
	graphics.text = setting_text("Graphics", graphics_text())


static func setting_text(setting: String, value: String) -> String:
	## "Idioma: Português (Brasil)" — the setting, a colon, then its value.
	## Example: OptionsPanel.setting_text("Language", "English") -> "Language: English"
	return LocalText.label("%s: %s" % [LocalText.message(setting), LocalText.message(value)])
