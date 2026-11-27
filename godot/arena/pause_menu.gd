class_name PauseMenu
extends CanvasLayer
## Start-button pause menu: Continuar (resume), Reiniciar (restart the bout),
## Golpes (moves available in the current position). Pauses the scene tree;
## navigation with the D-pad (ui_up/ui_down), Cross/A to confirm, Circle/B back.
## Example: PauseMenu.create(arena)

const ACTION: StringName = &"pause_menu"
const ITEMS: PackedStringArray = ["Resume", "Restart", "Moves"]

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


func _ready() -> void:
	layer = 10
	process_mode = Node.PROCESS_MODE_ALWAYS
	var shade: ColorRect = ColorRect.new()
	shade.color = Color(0.0, 0.0, 0.0, 0.6)
	shade.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(shade)
	main_page = _page(shade)
	var title: Label = Label.new()
	title.text = "PAUSED"
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	title.add_theme_font_size_override("font_size", 32)
	main_page.add_child(title)
	for index: int in range(ITEMS.size()):
		var button: Button = Button.new()
		button.text = ITEMS[index]
		button.custom_minimum_size = Vector2(320.0, 48.0)
		button.add_theme_font_size_override("font_size", 22)
		button.pressed.connect(choose.bind(index))
		main_page.add_child(button)
		buttons.append(button)
	moves_page = _page(shade)
	moves_label = Label.new()
	moves_label.add_theme_font_size_override("font_size", 18)
	moves_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	moves_label.custom_minimum_size = Vector2(760.0, 0.0)
	moves_page.add_child(moves_label)
	var back: Label = Label.new()
	back.text = "○ back · Start resume"
	back.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	moves_page.add_child(back)
	visible = false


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
