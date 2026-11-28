class_name PauseMenu
extends CanvasLayer
## Start-button pause menu: Continuar (resume), Reiniciar (restart the bout),
## Golpes (moves available in the current position). Pauses the scene tree;
## navigation with the D-pad (ui_up/ui_down), Cross/A to confirm, Circle/B back.
## Example: PauseMenu.create(arena)

const ACTION: StringName = &"pause_menu"
const ITEMS: PackedStringArray = ["RESUME", "RESTART", "MOVES"]

var arena: GrapplingArena
var buttons: Array[Button] = []
var main_page: VBoxContainer
var moves_page: VBoxContainer
var moves_label: Label
var opened: bool = false


static func create(owner_arena: GrapplingArena) -> PauseMenu:
	var menu: PauseMenu = PauseMenu.new()
	menu.name = "PauseMenu"
	menu.arena = owner_arena
	owner_arena.add_child(menu)
	return menu


static func ensure_pad_buttons() -> void:
	## Godot's default ui_accept/ui_cancel have no joypad buttons: add Cross/A
	## to confirm and Circle/B to go back, so the menu works on the DualSense.
	_ensure_button(&"ui_accept", JOY_BUTTON_A)
	_ensure_button(&"ui_cancel", JOY_BUTTON_B)


static func _ensure_button(action: StringName, button: JoyButton) -> void:
	for event: InputEvent in InputMap.action_get_events(action):
		if event is InputEventJoypadButton and event.button_index == button:
			return
	var pad: InputEventJoypadButton = InputEventJoypadButton.new()
	pad.button_index = button
	pad.device = -1
	InputMap.action_add_event(action, pad)


func _ready() -> void:
	ensure_pad_buttons()
	layer = 10
	process_mode = Node.PROCESS_MODE_ALWAYS
	var shade: ColorRect = ColorRect.new()
	shade.color = Color(0.0, 0.0, 0.0, 0.62)
	shade.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(shade)
	main_page = _page(shade)
	main_page.add_child(_header("PAUSED"))
	for index: int in range(ITEMS.size()):
		var button: Button = Button.new()
		button.text = ITEMS[index]
		button.custom_minimum_size = Vector2(380.0, 50.0)
		_style_button(button)
		button.pressed.connect(choose.bind(index))
		main_page.add_child(button)
		buttons.append(button)
	moves_page = _page(shade)
	moves_page.add_child(_header("MOVES"))
	var moves_box: PanelContainer = BroadcastStyle.panel(BroadcastStyle.PANEL)
	moves_page.add_child(moves_box)
	moves_label = BroadcastStyle.label("", 18, Color.WHITE)
	moves_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_LEFT
	moves_label.vertical_alignment = VERTICAL_ALIGNMENT_TOP
	moves_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	moves_box.add_child(moves_label)
	moves_label.custom_minimum_size = Vector2(760.0, 0.0)
	var back: Label = BroadcastStyle.label("○ BACK  ·  START RESUME", 16, Color(0.8, 0.81, 0.84))
	moves_page.add_child(back)
	visible = false


func _header(text: String) -> Control:
	## Slanted charcoal bar with the UFC BJJ logo and the page title.
	var bar: BroadcastPanel = BroadcastPanel.new()
	bar.stripe = BroadcastStyle.RED
	bar.shade = BroadcastStyle.RED_SHADE
	bar.custom_minimum_size = Vector2(380.0, 56.0)
	var logo: TextureRect = TextureRect.new()
	logo.texture = load(BroadcastStyle.LOGO) as Texture2D
	logo.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	logo.stretch_mode = TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	logo.position = Vector2(26.0, 12.0)
	logo.size = Vector2(120.0, 32.0)
	bar.add_child(logo)
	var title: Label = BroadcastStyle.label(text, 30, Color.WHITE, true)
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	title.position = Vector2(150.0, 0.0)
	title.size = Vector2(206.0, 56.0)
	bar.add_child(title)
	return bar


static func _style_button(button: Button) -> void:
	## Charcoal slanted buttons; the focused one turns broadcast red.
	button.add_theme_font_override("font", BroadcastStyle.font(true))
	button.add_theme_font_size_override("font_size", 24)
	button.add_theme_color_override("font_color", Color(0.86, 0.87, 0.9))
	button.add_theme_color_override("font_focus_color", Color.WHITE)
	button.add_theme_color_override("font_hover_color", Color.WHITE)
	button.add_theme_color_override("font_pressed_color", Color.WHITE)
	for state: String in ["normal", "hover", "pressed", "focus", "hover_pressed"]:
		var box: StyleBoxFlat = StyleBoxFlat.new()
		box.skew = Vector2(0.25, 0.0)
		box.bg_color = BroadcastStyle.RED if state != "normal" else BroadcastStyle.PANEL
		box.border_width_left = 6
		box.border_color = (
			BroadcastStyle.RED.lightened(0.2) if state != "normal" else Color(0.3, 0.3, 0.32)
		)
		button.add_theme_stylebox_override(state, box)


func _page(parent: Control) -> VBoxContainer:
	var center: CenterContainer = CenterContainer.new()
	center.set_anchors_preset(Control.PRESET_FULL_RECT)
	parent.add_child(center)
	var box: VBoxContainer = VBoxContainer.new()
	box.add_theme_constant_override("separation", 14)
	center.add_child(box)
	return box


func _unhandled_input(event: InputEvent) -> void:
	if event.is_action_pressed(ACTION):
		toggle()
		get_viewport().set_input_as_handled()
	elif opened and moves_page.get_parent().visible and event.is_action_pressed(&"ui_cancel"):
		show_main()
		get_viewport().set_input_as_handled()
	elif opened and main_page.get_parent().visible and event.is_action_pressed(&"ui_cancel"):
		close()
		get_viewport().set_input_as_handled()


func toggle() -> void:
	if opened:
		close()
	else:
		open()


func open() -> void:
	opened = true
	visible = true
	get_tree().paused = true
	show_main()


func close() -> void:
	opened = false
	visible = false
	get_tree().paused = false


func show_main() -> void:
	main_page.get_parent().visible = true
	moves_page.get_parent().visible = false
	buttons[0].grab_focus()


func choose(index: int) -> void:
	match index:
		0:
			close()
		1:
			close()
			arena.restart_bout()
		2:
			moves_label.text = ArenaStatusText.moves(arena)
			main_page.get_parent().visible = false
			moves_page.get_parent().visible = true
