class_name OptionsPanel
extends Control
## Controller-only display options opened from the title screen.

signal closed

var language: Button
var units: Button


func _ready() -> void:
	set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	var center: CenterContainer = CenterContainer.new()
	center.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(center)
	var panel: PanelContainer = CareerFifa.box(Vector2(660.0, 0.0))
	center.add_child(panel)
	var rows: VBoxContainer = CareerStyle.vbox(16)
	panel.add_child(rows)
	rows.add_child(BroadcastStyle.label("OPTIONS", 34, Color.WHITE, true))
	language = _row(rows, _toggle_language)
	units = _row(rows, _toggle_units)
	rows.add_child(_row_button("BACK", closed.emit))
	_refresh()
	language.grab_focus()


func _row(rows: VBoxContainer, action: Callable) -> Button:
	var button: Button = _row_button("", action)
	rows.add_child(button)
	return button


func _row_button(caption: String, action: Callable) -> Button:
	var button: Button = Button.new()
	button.text = caption
	button.custom_minimum_size.y = 56.0
	TitlePresentation._style_menu_button(button)
	button.pressed.connect(action)
	return button


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(&"ui_cancel"):
		get_viewport().set_input_as_handled()
		closed.emit()
	elif event.is_action_pressed(&"ui_left") or event.is_action_pressed(&"ui_right"):
		var focused: Control = get_viewport().gui_get_focus_owner()
		if focused == language or focused == units:
			get_viewport().set_input_as_handled()
			(focused as Button).pressed.emit()


func _toggle_language() -> void:
	var brazilian: bool = TranslationServer.get_locale() == GamePreferences.BRAZILIAN
	GamePreferences.set_language("en" if brazilian else GamePreferences.BRAZILIAN)
	_refresh()


func _toggle_units() -> void:
	GamePreferences.set_metric(not GamePreferences.metric)
	_refresh()


func _refresh() -> void:
	var brazilian: bool = TranslationServer.get_locale() == GamePreferences.BRAZILIAN
	language.text = "%s  ·  %s" % [LocalText.message("LANGUAGE"), "Português (Brasil)" if brazilian else "English"]
	units.text = "%s  ·  %s" % [LocalText.message("MEASUREMENT UNITS"), "cm / kg" if GamePreferences.metric else "ft / lbs"]
